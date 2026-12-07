#pragma once

/// @file NtStatusCodes.h
/// @brief Typed C++23 constexpr NTSTATUS constants (2974 values) & `O(log N)` name lookup for Windows 11 Build 10.0.26340.10032.
/// @note Access constants fully qualified, e.g. `NtStatusCode::InfoLengthMismatch`. `_KERNEL_MODE`-safe.

#include "NtCommon.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace CbNt::Native
{
/// @brief Scoped collection of verified Windows NTSTATUS constants.
struct NtStatusCode
{
    constexpr static NtStatus Success = static_cast<NtStatus>(0x00000000UL);
    constexpr static NtStatus Pending = static_cast<NtStatus>(0x00000103UL);
    constexpr static NtStatus BufferOverflow = static_cast<NtStatus>(0x80000005UL);
    constexpr static NtStatus NoMoreFiles = static_cast<NtStatus>(0x80000006UL);
    constexpr static NtStatus NoMoreEntries = static_cast<NtStatus>(0x8000001AUL);
    constexpr static NtStatus Unsuccessful = static_cast<NtStatus>(0xC0000001UL);
    constexpr static NtStatus NotImplemented = static_cast<NtStatus>(0xC0000002UL);
    constexpr static NtStatus InvalidInfoClass = static_cast<NtStatus>(0xC0000003UL);
    constexpr static NtStatus InfoLengthMismatch = static_cast<NtStatus>(0xC0000004UL);
    constexpr static NtStatus AccessViolation = static_cast<NtStatus>(0xC0000005UL);
    constexpr static NtStatus InvalidHandle = static_cast<NtStatus>(0xC0000008UL);
    constexpr static NtStatus InvalidParameter = static_cast<NtStatus>(0xC000000DUL);
    constexpr static NtStatus NoSuchFile = static_cast<NtStatus>(0xC000000FUL);
    constexpr static NtStatus EndOfFile = static_cast<NtStatus>(0xC0000011UL);
    constexpr static NtStatus NoMemory = static_cast<NtStatus>(0xC0000017UL);
    constexpr static NtStatus ConflictingAddresses = static_cast<NtStatus>(0xC0000018UL);
    constexpr static NtStatus AccessDenied = static_cast<NtStatus>(0xC0000022UL);
    constexpr static NtStatus BufferTooSmall = static_cast<NtStatus>(0xC0000023UL);
    constexpr static NtStatus ObjectTypeMismatch = static_cast<NtStatus>(0xC0000024UL);
    constexpr static NtStatus ObjectNameInvalid = static_cast<NtStatus>(0xC0000033UL);
    constexpr static NtStatus ObjectNameNotFound = static_cast<NtStatus>(0xC0000034UL);
    constexpr static NtStatus ObjectNameCollision = static_cast<NtStatus>(0xC0000035UL);
    constexpr static NtStatus ObjectPathInvalid = static_cast<NtStatus>(0xC0000039UL);
    constexpr static NtStatus ObjectPathNotFound = static_cast<NtStatus>(0xC000003AUL);
    constexpr static NtStatus ObjectPathSyntaxBad = static_cast<NtStatus>(0xC000003BUL);
    constexpr static NtStatus SharingViolation = static_cast<NtStatus>(0xC0000043UL);
    constexpr static NtStatus PrivilegeNotHeld = static_cast<NtStatus>(0xC0000061UL);
    constexpr static NtStatus InsufficientResources = static_cast<NtStatus>(0xC000009AUL);
    constexpr static NtStatus NotSupported = static_cast<NtStatus>(0xC00000BBUL);
    constexpr static NtStatus NameTooLong = static_cast<NtStatus>(0xC0000106UL);
    constexpr static NtStatus ReparsePointEncountered = static_cast<NtStatus>(0xC000050BUL);
    constexpr static NtStatus Wait1 = static_cast<NtStatus>(0x00000001UL);
    constexpr static NtStatus Wait2 = static_cast<NtStatus>(0x00000002UL);
    constexpr static NtStatus Wait3 = static_cast<NtStatus>(0x00000003UL);
    constexpr static NtStatus Wait63 = static_cast<NtStatus>(0x0000003FUL);
    constexpr static NtStatus Abandoned = static_cast<NtStatus>(0x00000080UL);
    constexpr static NtStatus AbandonedWait63 = static_cast<NtStatus>(0x000000BFUL);
    constexpr static NtStatus UserApc = static_cast<NtStatus>(0x000000C0UL);
    constexpr static NtStatus AlreadyComplete = static_cast<NtStatus>(0x000000FFUL);
    constexpr static NtStatus KernelApc = static_cast<NtStatus>(0x00000100UL);
    constexpr static NtStatus Alerted = static_cast<NtStatus>(0x00000101UL);
    constexpr static NtStatus Timeout = static_cast<NtStatus>(0x00000102UL);
    constexpr static NtStatus Reparse = static_cast<NtStatus>(0x00000104UL);
    constexpr static NtStatus MoreEntries = static_cast<NtStatus>(0x00000105UL);
    constexpr static NtStatus NotAllAssigned = static_cast<NtStatus>(0x00000106UL);
    constexpr static NtStatus SomeNotMapped = static_cast<NtStatus>(0x00000107UL);
    constexpr static NtStatus OplockBreakInProgress = static_cast<NtStatus>(0x00000108UL);
    constexpr static NtStatus VolumeMounted = static_cast<NtStatus>(0x00000109UL);
    constexpr static NtStatus RxactCommitted = static_cast<NtStatus>(0x0000010AUL);
    constexpr static NtStatus NotifyCleanup = static_cast<NtStatus>(0x0000010BUL);
    constexpr static NtStatus NotifyEnumDir = static_cast<NtStatus>(0x0000010CUL);
    constexpr static NtStatus NoQuotasForAccount = static_cast<NtStatus>(0x0000010DUL);
    constexpr static NtStatus PrimaryTransportConnectFailed = static_cast<NtStatus>(0x0000010EUL);
    constexpr static NtStatus PageFaultTransition = static_cast<NtStatus>(0x00000110UL);
    constexpr static NtStatus PageFaultDemandZero = static_cast<NtStatus>(0x00000111UL);
    constexpr static NtStatus PageFaultCopyOnWrite = static_cast<NtStatus>(0x00000112UL);
    constexpr static NtStatus PageFaultGuardPage = static_cast<NtStatus>(0x00000113UL);
    constexpr static NtStatus PageFaultPagingFile = static_cast<NtStatus>(0x00000114UL);
    constexpr static NtStatus CachePageLocked = static_cast<NtStatus>(0x00000115UL);
    constexpr static NtStatus CrashDump = static_cast<NtStatus>(0x00000116UL);
    constexpr static NtStatus BufferAllZeros = static_cast<NtStatus>(0x00000117UL);
    constexpr static NtStatus ReparseObject = static_cast<NtStatus>(0x00000118UL);
    constexpr static NtStatus ResourceRequirementsChanged = static_cast<NtStatus>(0x00000119UL);
    constexpr static NtStatus TranslationComplete = static_cast<NtStatus>(0x00000120UL);
    constexpr static NtStatus DsMembershipEvaluatedLocally = static_cast<NtStatus>(0x00000121UL);
    constexpr static NtStatus NothingToTerminate = static_cast<NtStatus>(0x00000122UL);
    constexpr static NtStatus ProcessNotInJob = static_cast<NtStatus>(0x00000123UL);
    constexpr static NtStatus ProcessInJob = static_cast<NtStatus>(0x00000124UL);
    constexpr static NtStatus VolsnapHibernateReady = static_cast<NtStatus>(0x00000125UL);
    constexpr static NtStatus FsfilterOpCompletedSuccessfully = static_cast<NtStatus>(0x00000126UL);
    constexpr static NtStatus InterruptVectorAlreadyConnected = static_cast<NtStatus>(0x00000127UL);
    constexpr static NtStatus InterruptStillConnected = static_cast<NtStatus>(0x00000128UL);
    constexpr static NtStatus ProcessCloned = static_cast<NtStatus>(0x00000129UL);
    constexpr static NtStatus FileLockedWithOnlyReaders = static_cast<NtStatus>(0x0000012AUL);
    constexpr static NtStatus FileLockedWithWriters = static_cast<NtStatus>(0x0000012BUL);
    constexpr static NtStatus ValidImageHash = static_cast<NtStatus>(0x0000012CUL);
    constexpr static NtStatus ValidCatalogHash = static_cast<NtStatus>(0x0000012DUL);
    constexpr static NtStatus ValidStrongCodeHash = static_cast<NtStatus>(0x0000012EUL);
    constexpr static NtStatus Ghosted = static_cast<NtStatus>(0x0000012FUL);
    constexpr static NtStatus DataOverwritten = static_cast<NtStatus>(0x00000130UL);
    constexpr static NtStatus ResourcemanagerReadOnly = static_cast<NtStatus>(0x00000202UL);
    constexpr static NtStatus RingPreviouslyEmpty = static_cast<NtStatus>(0x00000210UL);
    constexpr static NtStatus RingPreviouslyFull = static_cast<NtStatus>(0x00000211UL);
    constexpr static NtStatus RingPreviouslyAboveQuota = static_cast<NtStatus>(0x00000212UL);
    constexpr static NtStatus RingNewlyEmpty = static_cast<NtStatus>(0x00000213UL);
    constexpr static NtStatus RingSignalOppositeEndpoint = static_cast<NtStatus>(0x00000214UL);
    constexpr static NtStatus OplockSwitchedToNewHandle = static_cast<NtStatus>(0x00000215UL);
    constexpr static NtStatus OplockHandleClosed = static_cast<NtStatus>(0x00000216UL);
    constexpr static NtStatus WaitForOplock = static_cast<NtStatus>(0x00000367UL);
    constexpr static NtStatus ReparseGlobal = static_cast<NtStatus>(0x00000368UL);
    constexpr static NtStatus PageFaultRetry = static_cast<NtStatus>(0x00000369UL);
    constexpr static NtStatus DbgExceptionHandled = static_cast<NtStatus>(0x00010001UL);
    constexpr static NtStatus DbgContinue = static_cast<NtStatus>(0x00010002UL);
    constexpr static NtStatus FltIoComplete = static_cast<NtStatus>(0x001C0001UL);
    constexpr static NtStatus ObjectNameExists = static_cast<NtStatus>(0x40000000UL);
    constexpr static NtStatus ThreadWasSuspended = static_cast<NtStatus>(0x40000001UL);
    constexpr static NtStatus WorkingSetLimitRange = static_cast<NtStatus>(0x40000002UL);
    constexpr static NtStatus ImageNotAtBase = static_cast<NtStatus>(0x40000003UL);
    constexpr static NtStatus RxactStateCreated = static_cast<NtStatus>(0x40000004UL);
    constexpr static NtStatus SegmentNotification = static_cast<NtStatus>(0x40000005UL);
    constexpr static NtStatus LocalUserSessionKey = static_cast<NtStatus>(0x40000006UL);
    constexpr static NtStatus BadCurrentDirectory = static_cast<NtStatus>(0x40000007UL);
    constexpr static NtStatus SerialMoreWrites = static_cast<NtStatus>(0x40000008UL);
    constexpr static NtStatus RegistryRecovered = static_cast<NtStatus>(0x40000009UL);
    constexpr static NtStatus FtReadRecoveryFromBackup = static_cast<NtStatus>(0x4000000AUL);
    constexpr static NtStatus FtWriteRecovery = static_cast<NtStatus>(0x4000000BUL);
    constexpr static NtStatus SerialCounterTimeout = static_cast<NtStatus>(0x4000000CUL);
    constexpr static NtStatus NullLmPassword = static_cast<NtStatus>(0x4000000DUL);
    constexpr static NtStatus ImageMachineTypeMismatch = static_cast<NtStatus>(0x4000000EUL);
    constexpr static NtStatus ReceivePartial = static_cast<NtStatus>(0x4000000FUL);
    constexpr static NtStatus ReceiveExpedited = static_cast<NtStatus>(0x40000010UL);
    constexpr static NtStatus ReceivePartialExpedited = static_cast<NtStatus>(0x40000011UL);
    constexpr static NtStatus EventDone = static_cast<NtStatus>(0x40000012UL);
    constexpr static NtStatus EventPending = static_cast<NtStatus>(0x40000013UL);
    constexpr static NtStatus CheckingFileSystem = static_cast<NtStatus>(0x40000014UL);
    constexpr static NtStatus FatalAppExit = static_cast<NtStatus>(0x40000015UL);
    constexpr static NtStatus PredefinedHandle = static_cast<NtStatus>(0x40000016UL);
    constexpr static NtStatus WasUnlocked = static_cast<NtStatus>(0x40000017UL);
    constexpr static NtStatus ServiceNotification = static_cast<NtStatus>(0x40000018UL);
    constexpr static NtStatus WasLocked = static_cast<NtStatus>(0x40000019UL);
    constexpr static NtStatus LogHardError = static_cast<NtStatus>(0x4000001AUL);
    constexpr static NtStatus AlreadyWin32 = static_cast<NtStatus>(0x4000001BUL);
    constexpr static NtStatus Wx86Unsimulate = static_cast<NtStatus>(0x4000001CUL);
    constexpr static NtStatus Wx86Continue = static_cast<NtStatus>(0x4000001DUL);
    constexpr static NtStatus Wx86SingleStep = static_cast<NtStatus>(0x4000001EUL);
    constexpr static NtStatus Wx86Breakpoint = static_cast<NtStatus>(0x4000001FUL);
    constexpr static NtStatus Wx86ExceptionContinue = static_cast<NtStatus>(0x40000020UL);
    constexpr static NtStatus Wx86ExceptionLastchance = static_cast<NtStatus>(0x40000021UL);
    constexpr static NtStatus Wx86ExceptionChain = static_cast<NtStatus>(0x40000022UL);
    constexpr static NtStatus ImageMachineTypeMismatchExe = static_cast<NtStatus>(0x40000023UL);
    constexpr static NtStatus NoYieldPerformed = static_cast<NtStatus>(0x40000024UL);
    constexpr static NtStatus TimerResumeIgnored = static_cast<NtStatus>(0x40000025UL);
    constexpr static NtStatus ArbitrationUnhandled = static_cast<NtStatus>(0x40000026UL);
    constexpr static NtStatus CardbusNotSupported = static_cast<NtStatus>(0x40000027UL);
    constexpr static NtStatus Wx86Createwx86tib = static_cast<NtStatus>(0x40000028UL);
    constexpr static NtStatus MpProcessorMismatch = static_cast<NtStatus>(0x40000029UL);
    constexpr static NtStatus Hibernated = static_cast<NtStatus>(0x4000002AUL);
    constexpr static NtStatus ResumeHibernation = static_cast<NtStatus>(0x4000002BUL);
    constexpr static NtStatus FirmwareUpdated = static_cast<NtStatus>(0x4000002CUL);
    constexpr static NtStatus DriversLeakingLockedPages = static_cast<NtStatus>(0x4000002DUL);
    constexpr static NtStatus MessageRetrieved = static_cast<NtStatus>(0x4000002EUL);
    constexpr static NtStatus SystemPowerstateTransition = static_cast<NtStatus>(0x4000002FUL);
    constexpr static NtStatus AlpcCheckCompletionList = static_cast<NtStatus>(0x40000030UL);
    constexpr static NtStatus SystemPowerstateComplexTransition = static_cast<NtStatus>(0x40000031UL);
    constexpr static NtStatus AccessAuditByPolicy = static_cast<NtStatus>(0x40000032UL);
    constexpr static NtStatus AbandonHiberfile = static_cast<NtStatus>(0x40000033UL);
    constexpr static NtStatus BizrulesNotEnabled = static_cast<NtStatus>(0x40000034UL);
    constexpr static NtStatus FtReadFromCopy = static_cast<NtStatus>(0x40000035UL);
    constexpr static NtStatus ImageAtDifferentBase = static_cast<NtStatus>(0x40000036UL);
    constexpr static NtStatus PatchDeferred = static_cast<NtStatus>(0x40000037UL);
    constexpr static NtStatus EmulationBreakpoint = static_cast<NtStatus>(0x40000038UL);
    constexpr static NtStatus EmulationSyscall = static_cast<NtStatus>(0x40000039UL);
    constexpr static NtStatus EmulationFloatException = static_cast<NtStatus>(0x4000003AUL);
    constexpr static NtStatus DbgReplyLater = static_cast<NtStatus>(0x40010001UL);
    constexpr static NtStatus DbgUnableToProvideHandle = static_cast<NtStatus>(0x40010002UL);
    constexpr static NtStatus DbgTerminateThread = static_cast<NtStatus>(0x40010003UL);
    constexpr static NtStatus DbgTerminateProcess = static_cast<NtStatus>(0x40010004UL);
    constexpr static NtStatus DbgControlC = static_cast<NtStatus>(0x40010005UL);
    constexpr static NtStatus DbgPrintexceptionC = static_cast<NtStatus>(0x40010006UL);
    constexpr static NtStatus DbgRipexception = static_cast<NtStatus>(0x40010007UL);
    constexpr static NtStatus DbgControlBreak = static_cast<NtStatus>(0x40010008UL);
    constexpr static NtStatus DbgCommandException = static_cast<NtStatus>(0x40010009UL);
    constexpr static NtStatus DbgPrintexceptionWideC = static_cast<NtStatus>(0x4001000AUL);
    constexpr static NtStatus HeuristicDamagePossible = static_cast<NtStatus>(0x40190001UL);
    constexpr static NtStatus GuardPageViolation = static_cast<NtStatus>(0x80000001UL);
    constexpr static NtStatus DatatypeMisalignment = static_cast<NtStatus>(0x80000002UL);
    constexpr static NtStatus Breakpoint = static_cast<NtStatus>(0x80000003UL);
    constexpr static NtStatus SingleStep = static_cast<NtStatus>(0x80000004UL);
    constexpr static NtStatus WakeSystemDebugger = static_cast<NtStatus>(0x80000007UL);
    constexpr static NtStatus HandlesClosed = static_cast<NtStatus>(0x8000000AUL);
    constexpr static NtStatus NoInheritance = static_cast<NtStatus>(0x8000000BUL);
    constexpr static NtStatus GuidSubstitutionMade = static_cast<NtStatus>(0x8000000CUL);
    constexpr static NtStatus PartialCopy = static_cast<NtStatus>(0x8000000DUL);
    constexpr static NtStatus DevicePaperEmpty = static_cast<NtStatus>(0x8000000EUL);
    constexpr static NtStatus DevicePoweredOff = static_cast<NtStatus>(0x8000000FUL);
    constexpr static NtStatus DeviceOffLine = static_cast<NtStatus>(0x80000010UL);
    constexpr static NtStatus DeviceBusy = static_cast<NtStatus>(0x80000011UL);
    constexpr static NtStatus NoMoreEas = static_cast<NtStatus>(0x80000012UL);
    constexpr static NtStatus InvalidEaName = static_cast<NtStatus>(0x80000013UL);
    constexpr static NtStatus EaListInconsistent = static_cast<NtStatus>(0x80000014UL);
    constexpr static NtStatus InvalidEaFlag = static_cast<NtStatus>(0x80000015UL);
    constexpr static NtStatus VerifyRequired = static_cast<NtStatus>(0x80000016UL);
    constexpr static NtStatus ExtraneousInformation = static_cast<NtStatus>(0x80000017UL);
    constexpr static NtStatus RxactCommitNecessary = static_cast<NtStatus>(0x80000018UL);
    constexpr static NtStatus FilemarkDetected = static_cast<NtStatus>(0x8000001BUL);
    constexpr static NtStatus MediaChanged = static_cast<NtStatus>(0x8000001CUL);
    constexpr static NtStatus BusReset = static_cast<NtStatus>(0x8000001DUL);
    constexpr static NtStatus EndOfMedia = static_cast<NtStatus>(0x8000001EUL);
    constexpr static NtStatus BeginningOfMedia = static_cast<NtStatus>(0x8000001FUL);
    constexpr static NtStatus MediaCheck = static_cast<NtStatus>(0x80000020UL);
    constexpr static NtStatus SetmarkDetected = static_cast<NtStatus>(0x80000021UL);
    constexpr static NtStatus NoDataDetected = static_cast<NtStatus>(0x80000022UL);
    constexpr static NtStatus RedirectorHasOpenHandles = static_cast<NtStatus>(0x80000023UL);
    constexpr static NtStatus ServerHasOpenHandles = static_cast<NtStatus>(0x80000024UL);
    constexpr static NtStatus AlreadyDisconnected = static_cast<NtStatus>(0x80000025UL);
    constexpr static NtStatus Longjump = static_cast<NtStatus>(0x80000026UL);
    constexpr static NtStatus CleanerCartridgeInstalled = static_cast<NtStatus>(0x80000027UL);
    constexpr static NtStatus PlugplayQueryVetoed = static_cast<NtStatus>(0x80000028UL);
    constexpr static NtStatus UnwindConsolidate = static_cast<NtStatus>(0x80000029UL);
    constexpr static NtStatus RegistryHiveRecovered = static_cast<NtStatus>(0x8000002AUL);
    constexpr static NtStatus DllMightBeInsecure = static_cast<NtStatus>(0x8000002BUL);
    constexpr static NtStatus DllMightBeIncompatible = static_cast<NtStatus>(0x8000002CUL);
    constexpr static NtStatus StoppedOnSymlink = static_cast<NtStatus>(0x8000002DUL);
    constexpr static NtStatus CannotGrantRequestedOplock = static_cast<NtStatus>(0x8000002EUL);
    constexpr static NtStatus NoAceCondition = static_cast<NtStatus>(0x8000002FUL);
    constexpr static NtStatus DeviceSupportInProgress = static_cast<NtStatus>(0x80000030UL);
    constexpr static NtStatus DevicePowerCycleRequired = static_cast<NtStatus>(0x80000031UL);
    constexpr static NtStatus NoWorkDone = static_cast<NtStatus>(0x80000032UL);
    constexpr static NtStatus ReturnAddressHijackAttempt = static_cast<NtStatus>(0x80000033UL);
    constexpr static NtStatus RecoverableBugcheck = static_cast<NtStatus>(0x80000034UL);
    constexpr static NtStatus PteChangeNotCompleted = static_cast<NtStatus>(0x80000035UL);
    constexpr static NtStatus DbgExceptionNotHandled = static_cast<NtStatus>(0x80010001UL);
    constexpr static NtStatus ClusterNodeAlreadyUp = static_cast<NtStatus>(0x80130001UL);
    constexpr static NtStatus ClusterNodeAlreadyDown = static_cast<NtStatus>(0x80130002UL);
    constexpr static NtStatus ClusterNetworkAlreadyOnline = static_cast<NtStatus>(0x80130003UL);
    constexpr static NtStatus ClusterNetworkAlreadyOffline = static_cast<NtStatus>(0x80130004UL);
    constexpr static NtStatus ClusterNodeAlreadyMember = static_cast<NtStatus>(0x80130005UL);
    constexpr static NtStatus FltBufferTooSmall = static_cast<NtStatus>(0x801C0001UL);
    constexpr static NtStatus GraphicsLinkConfigurationInProgress = static_cast<NtStatus>(0x801E0000UL);
    constexpr static NtStatus FvePartialMetadata = static_cast<NtStatus>(0x80210001UL);
    constexpr static NtStatus FveTransientState = static_cast<NtStatus>(0x80210002UL);
    constexpr static NtStatus CloudFilePropertyBlobChecksumMismatch = static_cast<NtStatus>(0x8000CF00UL);
    constexpr static NtStatus InPageError = static_cast<NtStatus>(0xC0000006UL);
    constexpr static NtStatus PagefileQuota = static_cast<NtStatus>(0xC0000007UL);
    constexpr static NtStatus BadInitialStack = static_cast<NtStatus>(0xC0000009UL);
    constexpr static NtStatus BadInitialPc = static_cast<NtStatus>(0xC000000AUL);
    constexpr static NtStatus InvalidCid = static_cast<NtStatus>(0xC000000BUL);
    constexpr static NtStatus TimerNotCanceled = static_cast<NtStatus>(0xC000000CUL);
    constexpr static NtStatus NoSuchDevice = static_cast<NtStatus>(0xC000000EUL);
    constexpr static NtStatus InvalidDeviceRequest = static_cast<NtStatus>(0xC0000010UL);
    constexpr static NtStatus WrongVolume = static_cast<NtStatus>(0xC0000012UL);
    constexpr static NtStatus NoMediaInDevice = static_cast<NtStatus>(0xC0000013UL);
    constexpr static NtStatus UnrecognizedMedia = static_cast<NtStatus>(0xC0000014UL);
    constexpr static NtStatus NonexistentSector = static_cast<NtStatus>(0xC0000015UL);
    constexpr static NtStatus MoreProcessingRequired = static_cast<NtStatus>(0xC0000016UL);
    constexpr static NtStatus NotMappedView = static_cast<NtStatus>(0xC0000019UL);
    constexpr static NtStatus UnableToFreeVm = static_cast<NtStatus>(0xC000001AUL);
    constexpr static NtStatus UnableToDeleteSection = static_cast<NtStatus>(0xC000001BUL);
    constexpr static NtStatus InvalidSystemService = static_cast<NtStatus>(0xC000001CUL);
    constexpr static NtStatus IllegalInstruction = static_cast<NtStatus>(0xC000001DUL);
    constexpr static NtStatus InvalidLockSequence = static_cast<NtStatus>(0xC000001EUL);
    constexpr static NtStatus InvalidViewSize = static_cast<NtStatus>(0xC000001FUL);
    constexpr static NtStatus InvalidFileForSection = static_cast<NtStatus>(0xC0000020UL);
    constexpr static NtStatus AlreadyCommitted = static_cast<NtStatus>(0xC0000021UL);
    constexpr static NtStatus NoncontinuableException = static_cast<NtStatus>(0xC0000025UL);
    constexpr static NtStatus InvalidDisposition = static_cast<NtStatus>(0xC0000026UL);
    constexpr static NtStatus Unwind = static_cast<NtStatus>(0xC0000027UL);
    constexpr static NtStatus BadStack = static_cast<NtStatus>(0xC0000028UL);
    constexpr static NtStatus InvalidUnwindTarget = static_cast<NtStatus>(0xC0000029UL);
    constexpr static NtStatus NotLocked = static_cast<NtStatus>(0xC000002AUL);
    constexpr static NtStatus ParityError = static_cast<NtStatus>(0xC000002BUL);
    constexpr static NtStatus UnableToDecommitVm = static_cast<NtStatus>(0xC000002CUL);
    constexpr static NtStatus NotCommitted = static_cast<NtStatus>(0xC000002DUL);
    constexpr static NtStatus InvalidPortAttributes = static_cast<NtStatus>(0xC000002EUL);
    constexpr static NtStatus PortMessageTooLong = static_cast<NtStatus>(0xC000002FUL);
    constexpr static NtStatus InvalidParameterMix = static_cast<NtStatus>(0xC0000030UL);
    constexpr static NtStatus InvalidQuotaLower = static_cast<NtStatus>(0xC0000031UL);
    constexpr static NtStatus DiskCorruptError = static_cast<NtStatus>(0xC0000032UL);
    constexpr static NtStatus PortDoNotDisturb = static_cast<NtStatus>(0xC0000036UL);
    constexpr static NtStatus PortDisconnected = static_cast<NtStatus>(0xC0000037UL);
    constexpr static NtStatus DeviceAlreadyAttached = static_cast<NtStatus>(0xC0000038UL);
    constexpr static NtStatus DataOverrun = static_cast<NtStatus>(0xC000003CUL);
    constexpr static NtStatus DataLateError = static_cast<NtStatus>(0xC000003DUL);
    constexpr static NtStatus DataError = static_cast<NtStatus>(0xC000003EUL);
    constexpr static NtStatus CrcError = static_cast<NtStatus>(0xC000003FUL);
    constexpr static NtStatus SectionTooBig = static_cast<NtStatus>(0xC0000040UL);
    constexpr static NtStatus PortConnectionRefused = static_cast<NtStatus>(0xC0000041UL);
    constexpr static NtStatus InvalidPortHandle = static_cast<NtStatus>(0xC0000042UL);
    constexpr static NtStatus QuotaExceeded = static_cast<NtStatus>(0xC0000044UL);
    constexpr static NtStatus InvalidPageProtection = static_cast<NtStatus>(0xC0000045UL);
    constexpr static NtStatus MutantNotOwned = static_cast<NtStatus>(0xC0000046UL);
    constexpr static NtStatus SemaphoreLimitExceeded = static_cast<NtStatus>(0xC0000047UL);
    constexpr static NtStatus PortAlreadySet = static_cast<NtStatus>(0xC0000048UL);
    constexpr static NtStatus SectionNotImage = static_cast<NtStatus>(0xC0000049UL);
    constexpr static NtStatus SuspendCountExceeded = static_cast<NtStatus>(0xC000004AUL);
    constexpr static NtStatus ThreadIsTerminating = static_cast<NtStatus>(0xC000004BUL);
    constexpr static NtStatus BadWorkingSetLimit = static_cast<NtStatus>(0xC000004CUL);
    constexpr static NtStatus IncompatibleFileMap = static_cast<NtStatus>(0xC000004DUL);
    constexpr static NtStatus SectionProtection = static_cast<NtStatus>(0xC000004EUL);
    constexpr static NtStatus EasNotSupported = static_cast<NtStatus>(0xC000004FUL);
    constexpr static NtStatus EaTooLarge = static_cast<NtStatus>(0xC0000050UL);
    constexpr static NtStatus NonexistentEaEntry = static_cast<NtStatus>(0xC0000051UL);
    constexpr static NtStatus NoEasOnFile = static_cast<NtStatus>(0xC0000052UL);
    constexpr static NtStatus EaCorruptError = static_cast<NtStatus>(0xC0000053UL);
    constexpr static NtStatus FileLockConflict = static_cast<NtStatus>(0xC0000054UL);
    constexpr static NtStatus LockNotGranted = static_cast<NtStatus>(0xC0000055UL);
    constexpr static NtStatus DeletePending = static_cast<NtStatus>(0xC0000056UL);
    constexpr static NtStatus CtlFileNotSupported = static_cast<NtStatus>(0xC0000057UL);
    constexpr static NtStatus UnknownRevision = static_cast<NtStatus>(0xC0000058UL);
    constexpr static NtStatus RevisionMismatch = static_cast<NtStatus>(0xC0000059UL);
    constexpr static NtStatus InvalidOwner = static_cast<NtStatus>(0xC000005AUL);
    constexpr static NtStatus InvalidPrimaryGroup = static_cast<NtStatus>(0xC000005BUL);
    constexpr static NtStatus NoImpersonationToken = static_cast<NtStatus>(0xC000005CUL);
    constexpr static NtStatus CantDisableMandatory = static_cast<NtStatus>(0xC000005DUL);
    constexpr static NtStatus NoLogonServers = static_cast<NtStatus>(0xC000005EUL);
    constexpr static NtStatus NoSuchLogonSession = static_cast<NtStatus>(0xC000005FUL);
    constexpr static NtStatus NoSuchPrivilege = static_cast<NtStatus>(0xC0000060UL);
    constexpr static NtStatus InvalidAccountName = static_cast<NtStatus>(0xC0000062UL);
    constexpr static NtStatus UserExists = static_cast<NtStatus>(0xC0000063UL);
    constexpr static NtStatus NoSuchUser = static_cast<NtStatus>(0xC0000064UL);
    constexpr static NtStatus GroupExists = static_cast<NtStatus>(0xC0000065UL);
    constexpr static NtStatus NoSuchGroup = static_cast<NtStatus>(0xC0000066UL);
    constexpr static NtStatus MemberInGroup = static_cast<NtStatus>(0xC0000067UL);
    constexpr static NtStatus MemberNotInGroup = static_cast<NtStatus>(0xC0000068UL);
    constexpr static NtStatus LastAdmin = static_cast<NtStatus>(0xC0000069UL);
    constexpr static NtStatus WrongPassword = static_cast<NtStatus>(0xC000006AUL);
    constexpr static NtStatus IllFormedPassword = static_cast<NtStatus>(0xC000006BUL);
    constexpr static NtStatus PasswordRestriction = static_cast<NtStatus>(0xC000006CUL);
    constexpr static NtStatus LogonFailure = static_cast<NtStatus>(0xC000006DUL);
    constexpr static NtStatus AccountRestriction = static_cast<NtStatus>(0xC000006EUL);
    constexpr static NtStatus InvalidLogonHours = static_cast<NtStatus>(0xC000006FUL);
    constexpr static NtStatus InvalidWorkstation = static_cast<NtStatus>(0xC0000070UL);
    constexpr static NtStatus PasswordExpired = static_cast<NtStatus>(0xC0000071UL);
    constexpr static NtStatus AccountDisabled = static_cast<NtStatus>(0xC0000072UL);
    constexpr static NtStatus NoneMapped = static_cast<NtStatus>(0xC0000073UL);
    constexpr static NtStatus TooManyLuidsRequested = static_cast<NtStatus>(0xC0000074UL);
    constexpr static NtStatus LuidsExhausted = static_cast<NtStatus>(0xC0000075UL);
    constexpr static NtStatus InvalidSubAuthority = static_cast<NtStatus>(0xC0000076UL);
    constexpr static NtStatus InvalidAcl = static_cast<NtStatus>(0xC0000077UL);
    constexpr static NtStatus InvalidSid = static_cast<NtStatus>(0xC0000078UL);
    constexpr static NtStatus InvalidSecurityDescr = static_cast<NtStatus>(0xC0000079UL);
    constexpr static NtStatus ProcedureNotFound = static_cast<NtStatus>(0xC000007AUL);
    constexpr static NtStatus InvalidImageFormat = static_cast<NtStatus>(0xC000007BUL);
    constexpr static NtStatus NoToken = static_cast<NtStatus>(0xC000007CUL);
    constexpr static NtStatus BadInheritanceAcl = static_cast<NtStatus>(0xC000007DUL);
    constexpr static NtStatus RangeNotLocked = static_cast<NtStatus>(0xC000007EUL);
    constexpr static NtStatus DiskFull = static_cast<NtStatus>(0xC000007FUL);
    constexpr static NtStatus ServerDisabled = static_cast<NtStatus>(0xC0000080UL);
    constexpr static NtStatus ServerNotDisabled = static_cast<NtStatus>(0xC0000081UL);
    constexpr static NtStatus TooManyGuidsRequested = static_cast<NtStatus>(0xC0000082UL);
    constexpr static NtStatus GuidsExhausted = static_cast<NtStatus>(0xC0000083UL);
    constexpr static NtStatus InvalidIdAuthority = static_cast<NtStatus>(0xC0000084UL);
    constexpr static NtStatus AgentsExhausted = static_cast<NtStatus>(0xC0000085UL);
    constexpr static NtStatus InvalidVolumeLabel = static_cast<NtStatus>(0xC0000086UL);
    constexpr static NtStatus SectionNotExtended = static_cast<NtStatus>(0xC0000087UL);
    constexpr static NtStatus NotMappedData = static_cast<NtStatus>(0xC0000088UL);
    constexpr static NtStatus ResourceDataNotFound = static_cast<NtStatus>(0xC0000089UL);
    constexpr static NtStatus ResourceTypeNotFound = static_cast<NtStatus>(0xC000008AUL);
    constexpr static NtStatus ResourceNameNotFound = static_cast<NtStatus>(0xC000008BUL);
    constexpr static NtStatus ArrayBoundsExceeded = static_cast<NtStatus>(0xC000008CUL);
    constexpr static NtStatus FloatDenormalOperand = static_cast<NtStatus>(0xC000008DUL);
    constexpr static NtStatus FloatDivideByZero = static_cast<NtStatus>(0xC000008EUL);
    constexpr static NtStatus FloatInexactResult = static_cast<NtStatus>(0xC000008FUL);
    constexpr static NtStatus FloatInvalidOperation = static_cast<NtStatus>(0xC0000090UL);
    constexpr static NtStatus FloatOverflow = static_cast<NtStatus>(0xC0000091UL);
    constexpr static NtStatus FloatStackCheck = static_cast<NtStatus>(0xC0000092UL);
    constexpr static NtStatus FloatUnderflow = static_cast<NtStatus>(0xC0000093UL);
    constexpr static NtStatus IntegerDivideByZero = static_cast<NtStatus>(0xC0000094UL);
    constexpr static NtStatus IntegerOverflow = static_cast<NtStatus>(0xC0000095UL);
    constexpr static NtStatus PrivilegedInstruction = static_cast<NtStatus>(0xC0000096UL);
    constexpr static NtStatus TooManyPagingFiles = static_cast<NtStatus>(0xC0000097UL);
    constexpr static NtStatus FileInvalid = static_cast<NtStatus>(0xC0000098UL);
    constexpr static NtStatus AllottedSpaceExceeded = static_cast<NtStatus>(0xC0000099UL);
    constexpr static NtStatus DfsExitPathFound = static_cast<NtStatus>(0xC000009BUL);
    constexpr static NtStatus DeviceDataError = static_cast<NtStatus>(0xC000009CUL);
    constexpr static NtStatus DeviceNotConnected = static_cast<NtStatus>(0xC000009DUL);
    constexpr static NtStatus DevicePowerFailure = static_cast<NtStatus>(0xC000009EUL);
    constexpr static NtStatus FreeVmNotAtBase = static_cast<NtStatus>(0xC000009FUL);
    constexpr static NtStatus MemoryNotAllocated = static_cast<NtStatus>(0xC00000A0UL);
    constexpr static NtStatus WorkingSetQuota = static_cast<NtStatus>(0xC00000A1UL);
    constexpr static NtStatus MediaWriteProtected = static_cast<NtStatus>(0xC00000A2UL);
    constexpr static NtStatus DeviceNotReady = static_cast<NtStatus>(0xC00000A3UL);
    constexpr static NtStatus InvalidGroupAttributes = static_cast<NtStatus>(0xC00000A4UL);
    constexpr static NtStatus BadImpersonationLevel = static_cast<NtStatus>(0xC00000A5UL);
    constexpr static NtStatus CantOpenAnonymous = static_cast<NtStatus>(0xC00000A6UL);
    constexpr static NtStatus BadValidationClass = static_cast<NtStatus>(0xC00000A7UL);
    constexpr static NtStatus BadTokenType = static_cast<NtStatus>(0xC00000A8UL);
    constexpr static NtStatus BadMasterBootRecord = static_cast<NtStatus>(0xC00000A9UL);
    constexpr static NtStatus InstructionMisalignment = static_cast<NtStatus>(0xC00000AAUL);
    constexpr static NtStatus InstanceNotAvailable = static_cast<NtStatus>(0xC00000ABUL);
    constexpr static NtStatus PipeNotAvailable = static_cast<NtStatus>(0xC00000ACUL);
    constexpr static NtStatus InvalidPipeState = static_cast<NtStatus>(0xC00000ADUL);
    constexpr static NtStatus PipeBusy = static_cast<NtStatus>(0xC00000AEUL);
    constexpr static NtStatus IllegalFunction = static_cast<NtStatus>(0xC00000AFUL);
    constexpr static NtStatus PipeDisconnected = static_cast<NtStatus>(0xC00000B0UL);
    constexpr static NtStatus PipeClosing = static_cast<NtStatus>(0xC00000B1UL);
    constexpr static NtStatus PipeConnected = static_cast<NtStatus>(0xC00000B2UL);
    constexpr static NtStatus PipeListening = static_cast<NtStatus>(0xC00000B3UL);
    constexpr static NtStatus InvalidReadMode = static_cast<NtStatus>(0xC00000B4UL);
    constexpr static NtStatus IoTimeout = static_cast<NtStatus>(0xC00000B5UL);
    constexpr static NtStatus FileForcedClosed = static_cast<NtStatus>(0xC00000B6UL);
    constexpr static NtStatus ProfilingNotStarted = static_cast<NtStatus>(0xC00000B7UL);
    constexpr static NtStatus ProfilingNotStopped = static_cast<NtStatus>(0xC00000B8UL);
    constexpr static NtStatus CouldNotInterpret = static_cast<NtStatus>(0xC00000B9UL);
    constexpr static NtStatus FileIsADirectory = static_cast<NtStatus>(0xC00000BAUL);
    constexpr static NtStatus RemoteNotListening = static_cast<NtStatus>(0xC00000BCUL);
    constexpr static NtStatus DuplicateName = static_cast<NtStatus>(0xC00000BDUL);
    constexpr static NtStatus BadNetworkPath = static_cast<NtStatus>(0xC00000BEUL);
    constexpr static NtStatus NetworkBusy = static_cast<NtStatus>(0xC00000BFUL);
    constexpr static NtStatus DeviceDoesNotExist = static_cast<NtStatus>(0xC00000C0UL);
    constexpr static NtStatus TooManyCommands = static_cast<NtStatus>(0xC00000C1UL);
    constexpr static NtStatus AdapterHardwareError = static_cast<NtStatus>(0xC00000C2UL);
    constexpr static NtStatus InvalidNetworkResponse = static_cast<NtStatus>(0xC00000C3UL);
    constexpr static NtStatus UnexpectedNetworkError = static_cast<NtStatus>(0xC00000C4UL);
    constexpr static NtStatus BadRemoteAdapter = static_cast<NtStatus>(0xC00000C5UL);
    constexpr static NtStatus PrintQueueFull = static_cast<NtStatus>(0xC00000C6UL);
    constexpr static NtStatus NoSpoolSpace = static_cast<NtStatus>(0xC00000C7UL);
    constexpr static NtStatus PrintCancelled = static_cast<NtStatus>(0xC00000C8UL);
    constexpr static NtStatus NetworkNameDeleted = static_cast<NtStatus>(0xC00000C9UL);
    constexpr static NtStatus NetworkAccessDenied = static_cast<NtStatus>(0xC00000CAUL);
    constexpr static NtStatus BadDeviceType = static_cast<NtStatus>(0xC00000CBUL);
    constexpr static NtStatus BadNetworkName = static_cast<NtStatus>(0xC00000CCUL);
    constexpr static NtStatus TooManyNames = static_cast<NtStatus>(0xC00000CDUL);
    constexpr static NtStatus TooManySessions = static_cast<NtStatus>(0xC00000CEUL);
    constexpr static NtStatus SharingPaused = static_cast<NtStatus>(0xC00000CFUL);
    constexpr static NtStatus RequestNotAccepted = static_cast<NtStatus>(0xC00000D0UL);
    constexpr static NtStatus RedirectorPaused = static_cast<NtStatus>(0xC00000D1UL);
    constexpr static NtStatus NetWriteFault = static_cast<NtStatus>(0xC00000D2UL);
    constexpr static NtStatus ProfilingAtLimit = static_cast<NtStatus>(0xC00000D3UL);
    constexpr static NtStatus NotSameDevice = static_cast<NtStatus>(0xC00000D4UL);
    constexpr static NtStatus FileRenamed = static_cast<NtStatus>(0xC00000D5UL);
    constexpr static NtStatus VirtualCircuitClosed = static_cast<NtStatus>(0xC00000D6UL);
    constexpr static NtStatus NoSecurityOnObject = static_cast<NtStatus>(0xC00000D7UL);
    constexpr static NtStatus CantWait = static_cast<NtStatus>(0xC00000D8UL);
    constexpr static NtStatus PipeEmpty = static_cast<NtStatus>(0xC00000D9UL);
    constexpr static NtStatus CantAccessDomainInfo = static_cast<NtStatus>(0xC00000DAUL);
    constexpr static NtStatus CantTerminateSelf = static_cast<NtStatus>(0xC00000DBUL);
    constexpr static NtStatus InvalidServerState = static_cast<NtStatus>(0xC00000DCUL);
    constexpr static NtStatus InvalidDomainState = static_cast<NtStatus>(0xC00000DDUL);
    constexpr static NtStatus InvalidDomainRole = static_cast<NtStatus>(0xC00000DEUL);
    constexpr static NtStatus NoSuchDomain = static_cast<NtStatus>(0xC00000DFUL);
    constexpr static NtStatus DomainExists = static_cast<NtStatus>(0xC00000E0UL);
    constexpr static NtStatus DomainLimitExceeded = static_cast<NtStatus>(0xC00000E1UL);
    constexpr static NtStatus OplockNotGranted = static_cast<NtStatus>(0xC00000E2UL);
    constexpr static NtStatus InvalidOplockProtocol = static_cast<NtStatus>(0xC00000E3UL);
    constexpr static NtStatus InternalDbCorruption = static_cast<NtStatus>(0xC00000E4UL);
    constexpr static NtStatus InternalError = static_cast<NtStatus>(0xC00000E5UL);
    constexpr static NtStatus GenericNotMapped = static_cast<NtStatus>(0xC00000E6UL);
    constexpr static NtStatus BadDescriptorFormat = static_cast<NtStatus>(0xC00000E7UL);
    constexpr static NtStatus InvalidUserBuffer = static_cast<NtStatus>(0xC00000E8UL);
    constexpr static NtStatus UnexpectedIoError = static_cast<NtStatus>(0xC00000E9UL);
    constexpr static NtStatus UnexpectedMmCreateErr = static_cast<NtStatus>(0xC00000EAUL);
    constexpr static NtStatus UnexpectedMmMapError = static_cast<NtStatus>(0xC00000EBUL);
    constexpr static NtStatus UnexpectedMmExtendErr = static_cast<NtStatus>(0xC00000ECUL);
    constexpr static NtStatus NotLogonProcess = static_cast<NtStatus>(0xC00000EDUL);
    constexpr static NtStatus LogonSessionExists = static_cast<NtStatus>(0xC00000EEUL);
    constexpr static NtStatus InvalidParameter1 = static_cast<NtStatus>(0xC00000EFUL);
    constexpr static NtStatus InvalidParameter2 = static_cast<NtStatus>(0xC00000F0UL);
    constexpr static NtStatus InvalidParameter3 = static_cast<NtStatus>(0xC00000F1UL);
    constexpr static NtStatus InvalidParameter4 = static_cast<NtStatus>(0xC00000F2UL);
    constexpr static NtStatus InvalidParameter5 = static_cast<NtStatus>(0xC00000F3UL);
    constexpr static NtStatus InvalidParameter6 = static_cast<NtStatus>(0xC00000F4UL);
    constexpr static NtStatus InvalidParameter7 = static_cast<NtStatus>(0xC00000F5UL);
    constexpr static NtStatus InvalidParameter8 = static_cast<NtStatus>(0xC00000F6UL);
    constexpr static NtStatus InvalidParameter9 = static_cast<NtStatus>(0xC00000F7UL);
    constexpr static NtStatus InvalidParameter10 = static_cast<NtStatus>(0xC00000F8UL);
    constexpr static NtStatus InvalidParameter11 = static_cast<NtStatus>(0xC00000F9UL);
    constexpr static NtStatus InvalidParameter12 = static_cast<NtStatus>(0xC00000FAUL);
    constexpr static NtStatus RedirectorNotStarted = static_cast<NtStatus>(0xC00000FBUL);
    constexpr static NtStatus RedirectorStarted = static_cast<NtStatus>(0xC00000FCUL);
    constexpr static NtStatus StackOverflow = static_cast<NtStatus>(0xC00000FDUL);
    constexpr static NtStatus NoSuchPackage = static_cast<NtStatus>(0xC00000FEUL);
    constexpr static NtStatus BadFunctionTable = static_cast<NtStatus>(0xC00000FFUL);
    constexpr static NtStatus VariableNotFound = static_cast<NtStatus>(0xC0000100UL);
    constexpr static NtStatus DirectoryNotEmpty = static_cast<NtStatus>(0xC0000101UL);
    constexpr static NtStatus FileCorruptError = static_cast<NtStatus>(0xC0000102UL);
    constexpr static NtStatus NotADirectory = static_cast<NtStatus>(0xC0000103UL);
    constexpr static NtStatus BadLogonSessionState = static_cast<NtStatus>(0xC0000104UL);
    constexpr static NtStatus LogonSessionCollision = static_cast<NtStatus>(0xC0000105UL);
    constexpr static NtStatus FilesOpen = static_cast<NtStatus>(0xC0000107UL);
    constexpr static NtStatus ConnectionInUse = static_cast<NtStatus>(0xC0000108UL);
    constexpr static NtStatus MessageNotFound = static_cast<NtStatus>(0xC0000109UL);
    constexpr static NtStatus ProcessIsTerminating = static_cast<NtStatus>(0xC000010AUL);
    constexpr static NtStatus InvalidLogonType = static_cast<NtStatus>(0xC000010BUL);
    constexpr static NtStatus NoGuidTranslation = static_cast<NtStatus>(0xC000010CUL);
    constexpr static NtStatus CannotImpersonate = static_cast<NtStatus>(0xC000010DUL);
    constexpr static NtStatus ImageAlreadyLoaded = static_cast<NtStatus>(0xC000010EUL);
    constexpr static NtStatus AbiosNotPresent = static_cast<NtStatus>(0xC000010FUL);
    constexpr static NtStatus AbiosLidNotExist = static_cast<NtStatus>(0xC0000110UL);
    constexpr static NtStatus AbiosLidAlreadyOwned = static_cast<NtStatus>(0xC0000111UL);
    constexpr static NtStatus AbiosNotLidOwner = static_cast<NtStatus>(0xC0000112UL);
    constexpr static NtStatus AbiosInvalidCommand = static_cast<NtStatus>(0xC0000113UL);
    constexpr static NtStatus AbiosInvalidLid = static_cast<NtStatus>(0xC0000114UL);
    constexpr static NtStatus AbiosSelectorNotAvailable = static_cast<NtStatus>(0xC0000115UL);
    constexpr static NtStatus AbiosInvalidSelector = static_cast<NtStatus>(0xC0000116UL);
    constexpr static NtStatus NoLdt = static_cast<NtStatus>(0xC0000117UL);
    constexpr static NtStatus InvalidLdtSize = static_cast<NtStatus>(0xC0000118UL);
    constexpr static NtStatus InvalidLdtOffset = static_cast<NtStatus>(0xC0000119UL);
    constexpr static NtStatus InvalidLdtDescriptor = static_cast<NtStatus>(0xC000011AUL);
    constexpr static NtStatus InvalidImageNeFormat = static_cast<NtStatus>(0xC000011BUL);
    constexpr static NtStatus RxactInvalidState = static_cast<NtStatus>(0xC000011CUL);
    constexpr static NtStatus RxactCommitFailure = static_cast<NtStatus>(0xC000011DUL);
    constexpr static NtStatus MappedFileSizeZero = static_cast<NtStatus>(0xC000011EUL);
    constexpr static NtStatus TooManyOpenedFiles = static_cast<NtStatus>(0xC000011FUL);
    constexpr static NtStatus Cancelled = static_cast<NtStatus>(0xC0000120UL);
    constexpr static NtStatus CannotDelete = static_cast<NtStatus>(0xC0000121UL);
    constexpr static NtStatus InvalidComputerName = static_cast<NtStatus>(0xC0000122UL);
    constexpr static NtStatus FileDeleted = static_cast<NtStatus>(0xC0000123UL);
    constexpr static NtStatus SpecialAccount = static_cast<NtStatus>(0xC0000124UL);
    constexpr static NtStatus SpecialGroup = static_cast<NtStatus>(0xC0000125UL);
    constexpr static NtStatus SpecialUser = static_cast<NtStatus>(0xC0000126UL);
    constexpr static NtStatus MembersPrimaryGroup = static_cast<NtStatus>(0xC0000127UL);
    constexpr static NtStatus FileClosed = static_cast<NtStatus>(0xC0000128UL);
    constexpr static NtStatus TooManyThreads = static_cast<NtStatus>(0xC0000129UL);
    constexpr static NtStatus ThreadNotInProcess = static_cast<NtStatus>(0xC000012AUL);
    constexpr static NtStatus TokenAlreadyInUse = static_cast<NtStatus>(0xC000012BUL);
    constexpr static NtStatus PagefileQuotaExceeded = static_cast<NtStatus>(0xC000012CUL);
    constexpr static NtStatus CommitmentLimit = static_cast<NtStatus>(0xC000012DUL);
    constexpr static NtStatus InvalidImageLeFormat = static_cast<NtStatus>(0xC000012EUL);
    constexpr static NtStatus InvalidImageNotMz = static_cast<NtStatus>(0xC000012FUL);
    constexpr static NtStatus InvalidImageProtect = static_cast<NtStatus>(0xC0000130UL);
    constexpr static NtStatus InvalidImageWin16 = static_cast<NtStatus>(0xC0000131UL);
    constexpr static NtStatus LogonServerConflict = static_cast<NtStatus>(0xC0000132UL);
    constexpr static NtStatus TimeDifferenceAtDc = static_cast<NtStatus>(0xC0000133UL);
    constexpr static NtStatus SynchronizationRequired = static_cast<NtStatus>(0xC0000134UL);
    constexpr static NtStatus DllNotFound = static_cast<NtStatus>(0xC0000135UL);
    constexpr static NtStatus OpenFailed = static_cast<NtStatus>(0xC0000136UL);
    constexpr static NtStatus IoPrivilegeFailed = static_cast<NtStatus>(0xC0000137UL);
    constexpr static NtStatus OrdinalNotFound = static_cast<NtStatus>(0xC0000138UL);
    constexpr static NtStatus EntrypointNotFound = static_cast<NtStatus>(0xC0000139UL);
    constexpr static NtStatus ControlCExit = static_cast<NtStatus>(0xC000013AUL);
    constexpr static NtStatus LocalDisconnect = static_cast<NtStatus>(0xC000013BUL);
    constexpr static NtStatus RemoteDisconnect = static_cast<NtStatus>(0xC000013CUL);
    constexpr static NtStatus RemoteResources = static_cast<NtStatus>(0xC000013DUL);
    constexpr static NtStatus LinkFailed = static_cast<NtStatus>(0xC000013EUL);
    constexpr static NtStatus LinkTimeout = static_cast<NtStatus>(0xC000013FUL);
    constexpr static NtStatus InvalidConnection = static_cast<NtStatus>(0xC0000140UL);
    constexpr static NtStatus InvalidAddress = static_cast<NtStatus>(0xC0000141UL);
    constexpr static NtStatus DllInitFailed = static_cast<NtStatus>(0xC0000142UL);
    constexpr static NtStatus MissingSystemfile = static_cast<NtStatus>(0xC0000143UL);
    constexpr static NtStatus UnhandledException = static_cast<NtStatus>(0xC0000144UL);
    constexpr static NtStatus AppInitFailure = static_cast<NtStatus>(0xC0000145UL);
    constexpr static NtStatus PagefileCreateFailed = static_cast<NtStatus>(0xC0000146UL);
    constexpr static NtStatus NoPagefile = static_cast<NtStatus>(0xC0000147UL);
    constexpr static NtStatus InvalidLevel = static_cast<NtStatus>(0xC0000148UL);
    constexpr static NtStatus WrongPasswordCore = static_cast<NtStatus>(0xC0000149UL);
    constexpr static NtStatus IllegalFloatContext = static_cast<NtStatus>(0xC000014AUL);
    constexpr static NtStatus PipeBroken = static_cast<NtStatus>(0xC000014BUL);
    constexpr static NtStatus RegistryCorrupt = static_cast<NtStatus>(0xC000014CUL);
    constexpr static NtStatus RegistryIoFailed = static_cast<NtStatus>(0xC000014DUL);
    constexpr static NtStatus NoEventPair = static_cast<NtStatus>(0xC000014EUL);
    constexpr static NtStatus UnrecognizedVolume = static_cast<NtStatus>(0xC000014FUL);
    constexpr static NtStatus SerialNoDeviceInited = static_cast<NtStatus>(0xC0000150UL);
    constexpr static NtStatus NoSuchAlias = static_cast<NtStatus>(0xC0000151UL);
    constexpr static NtStatus MemberNotInAlias = static_cast<NtStatus>(0xC0000152UL);
    constexpr static NtStatus MemberInAlias = static_cast<NtStatus>(0xC0000153UL);
    constexpr static NtStatus AliasExists = static_cast<NtStatus>(0xC0000154UL);
    constexpr static NtStatus LogonNotGranted = static_cast<NtStatus>(0xC0000155UL);
    constexpr static NtStatus TooManySecrets = static_cast<NtStatus>(0xC0000156UL);
    constexpr static NtStatus SecretTooLong = static_cast<NtStatus>(0xC0000157UL);
    constexpr static NtStatus InternalDbError = static_cast<NtStatus>(0xC0000158UL);
    constexpr static NtStatus FullscreenMode = static_cast<NtStatus>(0xC0000159UL);
    constexpr static NtStatus TooManyContextIds = static_cast<NtStatus>(0xC000015AUL);
    constexpr static NtStatus LogonTypeNotGranted = static_cast<NtStatus>(0xC000015BUL);
    constexpr static NtStatus NotRegistryFile = static_cast<NtStatus>(0xC000015CUL);
    constexpr static NtStatus NtCrossEncryptionRequired = static_cast<NtStatus>(0xC000015DUL);
    constexpr static NtStatus DomainCtrlrConfigError = static_cast<NtStatus>(0xC000015EUL);
    constexpr static NtStatus FtMissingMember = static_cast<NtStatus>(0xC000015FUL);
    constexpr static NtStatus IllFormedServiceEntry = static_cast<NtStatus>(0xC0000160UL);
    constexpr static NtStatus IllegalCharacter = static_cast<NtStatus>(0xC0000161UL);
    constexpr static NtStatus UnmappableCharacter = static_cast<NtStatus>(0xC0000162UL);
    constexpr static NtStatus UndefinedCharacter = static_cast<NtStatus>(0xC0000163UL);
    constexpr static NtStatus FloppyVolume = static_cast<NtStatus>(0xC0000164UL);
    constexpr static NtStatus FloppyIdMarkNotFound = static_cast<NtStatus>(0xC0000165UL);
    constexpr static NtStatus FloppyWrongCylinder = static_cast<NtStatus>(0xC0000166UL);
    constexpr static NtStatus FloppyUnknownError = static_cast<NtStatus>(0xC0000167UL);
    constexpr static NtStatus FloppyBadRegisters = static_cast<NtStatus>(0xC0000168UL);
    constexpr static NtStatus DiskRecalibrateFailed = static_cast<NtStatus>(0xC0000169UL);
    constexpr static NtStatus DiskOperationFailed = static_cast<NtStatus>(0xC000016AUL);
    constexpr static NtStatus DiskResetFailed = static_cast<NtStatus>(0xC000016BUL);
    constexpr static NtStatus SharedIrqBusy = static_cast<NtStatus>(0xC000016CUL);
    constexpr static NtStatus FtOrphaning = static_cast<NtStatus>(0xC000016DUL);
    constexpr static NtStatus BiosFailedToConnectInterrupt = static_cast<NtStatus>(0xC000016EUL);
    constexpr static NtStatus PartitionFailure = static_cast<NtStatus>(0xC0000172UL);
    constexpr static NtStatus InvalidBlockLength = static_cast<NtStatus>(0xC0000173UL);
    constexpr static NtStatus DeviceNotPartitioned = static_cast<NtStatus>(0xC0000174UL);
    constexpr static NtStatus UnableToLockMedia = static_cast<NtStatus>(0xC0000175UL);
    constexpr static NtStatus UnableToUnloadMedia = static_cast<NtStatus>(0xC0000176UL);
    constexpr static NtStatus EomOverflow = static_cast<NtStatus>(0xC0000177UL);
    constexpr static NtStatus NoMedia = static_cast<NtStatus>(0xC0000178UL);
    constexpr static NtStatus NoSuchMember = static_cast<NtStatus>(0xC000017AUL);
    constexpr static NtStatus InvalidMember = static_cast<NtStatus>(0xC000017BUL);
    constexpr static NtStatus KeyDeleted = static_cast<NtStatus>(0xC000017CUL);
    constexpr static NtStatus NoLogSpace = static_cast<NtStatus>(0xC000017DUL);
    constexpr static NtStatus TooManySids = static_cast<NtStatus>(0xC000017EUL);
    constexpr static NtStatus LmCrossEncryptionRequired = static_cast<NtStatus>(0xC000017FUL);
    constexpr static NtStatus KeyHasChildren = static_cast<NtStatus>(0xC0000180UL);
    constexpr static NtStatus ChildMustBeVolatile = static_cast<NtStatus>(0xC0000181UL);
    constexpr static NtStatus DeviceConfigurationError = static_cast<NtStatus>(0xC0000182UL);
    constexpr static NtStatus DriverInternalError = static_cast<NtStatus>(0xC0000183UL);
    constexpr static NtStatus InvalidDeviceState = static_cast<NtStatus>(0xC0000184UL);
    constexpr static NtStatus IoDeviceError = static_cast<NtStatus>(0xC0000185UL);
    constexpr static NtStatus DeviceProtocolError = static_cast<NtStatus>(0xC0000186UL);
    constexpr static NtStatus BackupController = static_cast<NtStatus>(0xC0000187UL);
    constexpr static NtStatus LogFileFull = static_cast<NtStatus>(0xC0000188UL);
    constexpr static NtStatus TooLate = static_cast<NtStatus>(0xC0000189UL);
    constexpr static NtStatus NoTrustLsaSecret = static_cast<NtStatus>(0xC000018AUL);
    constexpr static NtStatus NoTrustSamAccount = static_cast<NtStatus>(0xC000018BUL);
    constexpr static NtStatus TrustedDomainFailure = static_cast<NtStatus>(0xC000018CUL);
    constexpr static NtStatus TrustedRelationshipFailure = static_cast<NtStatus>(0xC000018DUL);
    constexpr static NtStatus EventlogFileCorrupt = static_cast<NtStatus>(0xC000018EUL);
    constexpr static NtStatus EventlogCantStart = static_cast<NtStatus>(0xC000018FUL);
    constexpr static NtStatus TrustFailure = static_cast<NtStatus>(0xC0000190UL);
    constexpr static NtStatus MutantLimitExceeded = static_cast<NtStatus>(0xC0000191UL);
    constexpr static NtStatus NetlogonNotStarted = static_cast<NtStatus>(0xC0000192UL);
    constexpr static NtStatus AccountExpired = static_cast<NtStatus>(0xC0000193UL);
    constexpr static NtStatus PossibleDeadlock = static_cast<NtStatus>(0xC0000194UL);
    constexpr static NtStatus NetworkCredentialConflict = static_cast<NtStatus>(0xC0000195UL);
    constexpr static NtStatus RemoteSessionLimit = static_cast<NtStatus>(0xC0000196UL);
    constexpr static NtStatus EventlogFileChanged = static_cast<NtStatus>(0xC0000197UL);
    constexpr static NtStatus NologonInterdomainTrustAccount = static_cast<NtStatus>(0xC0000198UL);
    constexpr static NtStatus NologonWorkstationTrustAccount = static_cast<NtStatus>(0xC0000199UL);
    constexpr static NtStatus NologonServerTrustAccount = static_cast<NtStatus>(0xC000019AUL);
    constexpr static NtStatus DomainTrustInconsistent = static_cast<NtStatus>(0xC000019BUL);
    constexpr static NtStatus FsDriverRequired = static_cast<NtStatus>(0xC000019CUL);
    constexpr static NtStatus ImageAlreadyLoadedAsDll = static_cast<NtStatus>(0xC000019DUL);
    constexpr static NtStatus IncompatibleWithGlobalShortNameRegistrySetting = static_cast<NtStatus>(0xC000019EUL);
    constexpr static NtStatus ShortNamesNotEnabledOnVolume = static_cast<NtStatus>(0xC000019FUL);
    constexpr static NtStatus SecurityStreamIsInconsistent = static_cast<NtStatus>(0xC00001A0UL);
    constexpr static NtStatus InvalidLockRange = static_cast<NtStatus>(0xC00001A1UL);
    constexpr static NtStatus InvalidAceCondition = static_cast<NtStatus>(0xC00001A2UL);
    constexpr static NtStatus ImageSubsystemNotPresent = static_cast<NtStatus>(0xC00001A3UL);
    constexpr static NtStatus NotificationGuidAlreadyDefined = static_cast<NtStatus>(0xC00001A4UL);
    constexpr static NtStatus InvalidExceptionHandler = static_cast<NtStatus>(0xC00001A5UL);
    constexpr static NtStatus DuplicatePrivileges = static_cast<NtStatus>(0xC00001A6UL);
    constexpr static NtStatus NotAllowedOnSystemFile = static_cast<NtStatus>(0xC00001A7UL);
    constexpr static NtStatus RepairNeeded = static_cast<NtStatus>(0xC00001A8UL);
    constexpr static NtStatus QuotaNotEnabled = static_cast<NtStatus>(0xC00001A9UL);
    constexpr static NtStatus NoApplicationPackage = static_cast<NtStatus>(0xC00001AAUL);
    constexpr static NtStatus FileMetadataOptimizationInProgress = static_cast<NtStatus>(0xC00001ABUL);
    constexpr static NtStatus NotSameObject = static_cast<NtStatus>(0xC00001ACUL);
    constexpr static NtStatus FatalMemoryExhaustion = static_cast<NtStatus>(0xC00001ADUL);
    constexpr static NtStatus ErrorProcessNotInJob = static_cast<NtStatus>(0xC00001AEUL);
    constexpr static NtStatus CpuSetInvalid = static_cast<NtStatus>(0xC00001AFUL);
    constexpr static NtStatus IoDeviceInvalidData = static_cast<NtStatus>(0xC00001B0UL);
    constexpr static NtStatus IoUnalignedWrite = static_cast<NtStatus>(0xC00001B1UL);
    constexpr static NtStatus ControlStackViolation = static_cast<NtStatus>(0xC00001B2UL);
    constexpr static NtStatus WeakWhfbkeyBlocked = static_cast<NtStatus>(0xC00001B3UL);
    constexpr static NtStatus ServerTransportConflict = static_cast<NtStatus>(0xC00001B4UL);
    constexpr static NtStatus CertificateValidationPreferenceConflict = static_cast<NtStatus>(0xC00001B5UL);
    constexpr static NtStatus DeviceResetRequired = static_cast<NtStatus>(0x800001B6UL);
    constexpr static NtStatus NetworkOpenRestriction = static_cast<NtStatus>(0xC0000201UL);
    constexpr static NtStatus NoUserSessionKey = static_cast<NtStatus>(0xC0000202UL);
    constexpr static NtStatus UserSessionDeleted = static_cast<NtStatus>(0xC0000203UL);
    constexpr static NtStatus ResourceLangNotFound = static_cast<NtStatus>(0xC0000204UL);
    constexpr static NtStatus InsuffServerResources = static_cast<NtStatus>(0xC0000205UL);
    constexpr static NtStatus InvalidBufferSize = static_cast<NtStatus>(0xC0000206UL);
    constexpr static NtStatus InvalidAddressComponent = static_cast<NtStatus>(0xC0000207UL);
    constexpr static NtStatus InvalidAddressWildcard = static_cast<NtStatus>(0xC0000208UL);
    constexpr static NtStatus TooManyAddresses = static_cast<NtStatus>(0xC0000209UL);
    constexpr static NtStatus AddressAlreadyExists = static_cast<NtStatus>(0xC000020AUL);
    constexpr static NtStatus AddressClosed = static_cast<NtStatus>(0xC000020BUL);
    constexpr static NtStatus ConnectionDisconnected = static_cast<NtStatus>(0xC000020CUL);
    constexpr static NtStatus ConnectionReset = static_cast<NtStatus>(0xC000020DUL);
    constexpr static NtStatus TooManyNodes = static_cast<NtStatus>(0xC000020EUL);
    constexpr static NtStatus TransactionAborted = static_cast<NtStatus>(0xC000020FUL);
    constexpr static NtStatus TransactionTimedOut = static_cast<NtStatus>(0xC0000210UL);
    constexpr static NtStatus TransactionNoRelease = static_cast<NtStatus>(0xC0000211UL);
    constexpr static NtStatus TransactionNoMatch = static_cast<NtStatus>(0xC0000212UL);
    constexpr static NtStatus TransactionResponded = static_cast<NtStatus>(0xC0000213UL);
    constexpr static NtStatus TransactionInvalidId = static_cast<NtStatus>(0xC0000214UL);
    constexpr static NtStatus TransactionInvalidType = static_cast<NtStatus>(0xC0000215UL);
    constexpr static NtStatus NotServerSession = static_cast<NtStatus>(0xC0000216UL);
    constexpr static NtStatus NotClientSession = static_cast<NtStatus>(0xC0000217UL);
    constexpr static NtStatus CannotLoadRegistryFile = static_cast<NtStatus>(0xC0000218UL);
    constexpr static NtStatus DebugAttachFailed = static_cast<NtStatus>(0xC0000219UL);
    constexpr static NtStatus SystemProcessTerminated = static_cast<NtStatus>(0xC000021AUL);
    constexpr static NtStatus DataNotAccepted = static_cast<NtStatus>(0xC000021BUL);
    constexpr static NtStatus NoBrowserServersFound = static_cast<NtStatus>(0xC000021CUL);
    constexpr static NtStatus VdmHardError = static_cast<NtStatus>(0xC000021DUL);
    constexpr static NtStatus DriverCancelTimeout = static_cast<NtStatus>(0xC000021EUL);
    constexpr static NtStatus ReplyMessageMismatch = static_cast<NtStatus>(0xC000021FUL);
    constexpr static NtStatus MappedAlignment = static_cast<NtStatus>(0xC0000220UL);
    constexpr static NtStatus ImageChecksumMismatch = static_cast<NtStatus>(0xC0000221UL);
    constexpr static NtStatus LostWritebehindData = static_cast<NtStatus>(0xC0000222UL);
    constexpr static NtStatus ClientServerParametersInvalid = static_cast<NtStatus>(0xC0000223UL);
    constexpr static NtStatus PasswordMustChange = static_cast<NtStatus>(0xC0000224UL);
    constexpr static NtStatus NotFound = static_cast<NtStatus>(0xC0000225UL);
    constexpr static NtStatus NotTinyStream = static_cast<NtStatus>(0xC0000226UL);
    constexpr static NtStatus RecoveryFailure = static_cast<NtStatus>(0xC0000227UL);
    constexpr static NtStatus StackOverflowRead = static_cast<NtStatus>(0xC0000228UL);
    constexpr static NtStatus FailCheck = static_cast<NtStatus>(0xC0000229UL);
    constexpr static NtStatus DuplicateObjectid = static_cast<NtStatus>(0xC000022AUL);
    constexpr static NtStatus ObjectidExists = static_cast<NtStatus>(0xC000022BUL);
    constexpr static NtStatus ConvertToLarge = static_cast<NtStatus>(0xC000022CUL);
    constexpr static NtStatus Retry = static_cast<NtStatus>(0xC000022DUL);
    constexpr static NtStatus FoundOutOfScope = static_cast<NtStatus>(0xC000022EUL);
    constexpr static NtStatus AllocateBucket = static_cast<NtStatus>(0xC000022FUL);
    constexpr static NtStatus PropsetNotFound = static_cast<NtStatus>(0xC0000230UL);
    constexpr static NtStatus MarshallOverflow = static_cast<NtStatus>(0xC0000231UL);
    constexpr static NtStatus InvalidVariant = static_cast<NtStatus>(0xC0000232UL);
    constexpr static NtStatus DomainControllerNotFound = static_cast<NtStatus>(0xC0000233UL);
    constexpr static NtStatus AccountLockedOut = static_cast<NtStatus>(0xC0000234UL);
    constexpr static NtStatus HandleNotClosable = static_cast<NtStatus>(0xC0000235UL);
    constexpr static NtStatus ConnectionRefused = static_cast<NtStatus>(0xC0000236UL);
    constexpr static NtStatus GracefulDisconnect = static_cast<NtStatus>(0xC0000237UL);
    constexpr static NtStatus AddressAlreadyAssociated = static_cast<NtStatus>(0xC0000238UL);
    constexpr static NtStatus AddressNotAssociated = static_cast<NtStatus>(0xC0000239UL);
    constexpr static NtStatus ConnectionInvalid = static_cast<NtStatus>(0xC000023AUL);
    constexpr static NtStatus ConnectionActive = static_cast<NtStatus>(0xC000023BUL);
    constexpr static NtStatus NetworkUnreachable = static_cast<NtStatus>(0xC000023CUL);
    constexpr static NtStatus HostUnreachable = static_cast<NtStatus>(0xC000023DUL);
    constexpr static NtStatus ProtocolUnreachable = static_cast<NtStatus>(0xC000023EUL);
    constexpr static NtStatus PortUnreachable = static_cast<NtStatus>(0xC000023FUL);
    constexpr static NtStatus RequestAborted = static_cast<NtStatus>(0xC0000240UL);
    constexpr static NtStatus ConnectionAborted = static_cast<NtStatus>(0xC0000241UL);
    constexpr static NtStatus BadCompressionBuffer = static_cast<NtStatus>(0xC0000242UL);
    constexpr static NtStatus UserMappedFile = static_cast<NtStatus>(0xC0000243UL);
    constexpr static NtStatus AuditFailed = static_cast<NtStatus>(0xC0000244UL);
    constexpr static NtStatus TimerResolutionNotSet = static_cast<NtStatus>(0xC0000245UL);
    constexpr static NtStatus ConnectionCountLimit = static_cast<NtStatus>(0xC0000246UL);
    constexpr static NtStatus LoginTimeRestriction = static_cast<NtStatus>(0xC0000247UL);
    constexpr static NtStatus LoginWkstaRestriction = static_cast<NtStatus>(0xC0000248UL);
    constexpr static NtStatus ImageMpUpMismatch = static_cast<NtStatus>(0xC0000249UL);
    constexpr static NtStatus InsufficientLogonInfo = static_cast<NtStatus>(0xC0000250UL);
    constexpr static NtStatus BadDllEntrypoint = static_cast<NtStatus>(0xC0000251UL);
    constexpr static NtStatus BadServiceEntrypoint = static_cast<NtStatus>(0xC0000252UL);
    constexpr static NtStatus LpcReplyLost = static_cast<NtStatus>(0xC0000253UL);
    constexpr static NtStatus IpAddressConflict1 = static_cast<NtStatus>(0xC0000254UL);
    constexpr static NtStatus IpAddressConflict2 = static_cast<NtStatus>(0xC0000255UL);
    constexpr static NtStatus RegistryQuotaLimit = static_cast<NtStatus>(0xC0000256UL);
    constexpr static NtStatus PathNotCovered = static_cast<NtStatus>(0xC0000257UL);
    constexpr static NtStatus NoCallbackActive = static_cast<NtStatus>(0xC0000258UL);
    constexpr static NtStatus LicenseQuotaExceeded = static_cast<NtStatus>(0xC0000259UL);
    constexpr static NtStatus PwdTooShort = static_cast<NtStatus>(0xC000025AUL);
    constexpr static NtStatus PwdTooRecent = static_cast<NtStatus>(0xC000025BUL);
    constexpr static NtStatus PwdHistoryConflict = static_cast<NtStatus>(0xC000025CUL);
    constexpr static NtStatus PlugplayNoDevice = static_cast<NtStatus>(0xC000025EUL);
    constexpr static NtStatus UnsupportedCompression = static_cast<NtStatus>(0xC000025FUL);
    constexpr static NtStatus InvalidHwProfile = static_cast<NtStatus>(0xC0000260UL);
    constexpr static NtStatus InvalidPlugplayDevicePath = static_cast<NtStatus>(0xC0000261UL);
    constexpr static NtStatus DriverOrdinalNotFound = static_cast<NtStatus>(0xC0000262UL);
    constexpr static NtStatus DriverEntrypointNotFound = static_cast<NtStatus>(0xC0000263UL);
    constexpr static NtStatus ResourceNotOwned = static_cast<NtStatus>(0xC0000264UL);
    constexpr static NtStatus TooManyLinks = static_cast<NtStatus>(0xC0000265UL);
    constexpr static NtStatus QuotaListInconsistent = static_cast<NtStatus>(0xC0000266UL);
    constexpr static NtStatus FileIsOffline = static_cast<NtStatus>(0xC0000267UL);
    constexpr static NtStatus EvaluationExpiration = static_cast<NtStatus>(0xC0000268UL);
    constexpr static NtStatus IllegalDllRelocation = static_cast<NtStatus>(0xC0000269UL);
    constexpr static NtStatus LicenseViolation = static_cast<NtStatus>(0xC000026AUL);
    constexpr static NtStatus DllInitFailedLogoff = static_cast<NtStatus>(0xC000026BUL);
    constexpr static NtStatus DriverUnableToLoad = static_cast<NtStatus>(0xC000026CUL);
    constexpr static NtStatus DfsUnavailable = static_cast<NtStatus>(0xC000026DUL);
    constexpr static NtStatus VolumeDismounted = static_cast<NtStatus>(0xC000026EUL);
    constexpr static NtStatus Wx86InternalError = static_cast<NtStatus>(0xC000026FUL);
    constexpr static NtStatus Wx86FloatStackCheck = static_cast<NtStatus>(0xC0000270UL);
    constexpr static NtStatus ValidateContinue = static_cast<NtStatus>(0xC0000271UL);
    constexpr static NtStatus NoMatch = static_cast<NtStatus>(0xC0000272UL);
    constexpr static NtStatus NoMoreMatches = static_cast<NtStatus>(0xC0000273UL);
    constexpr static NtStatus NotAReparsePoint = static_cast<NtStatus>(0xC0000275UL);
    constexpr static NtStatus IoReparseTagInvalid = static_cast<NtStatus>(0xC0000276UL);
    constexpr static NtStatus IoReparseTagMismatch = static_cast<NtStatus>(0xC0000277UL);
    constexpr static NtStatus IoReparseDataInvalid = static_cast<NtStatus>(0xC0000278UL);
    constexpr static NtStatus IoReparseTagNotHandled = static_cast<NtStatus>(0xC0000279UL);
    constexpr static NtStatus PwdTooLong = static_cast<NtStatus>(0xC000027AUL);
    constexpr static NtStatus StowedException = static_cast<NtStatus>(0xC000027BUL);
    constexpr static NtStatus ContextStowedException = static_cast<NtStatus>(0xC000027CUL);
    constexpr static NtStatus ReparsePointNotResolved = static_cast<NtStatus>(0xC0000280UL);
    constexpr static NtStatus DirectoryIsAReparsePoint = static_cast<NtStatus>(0xC0000281UL);
    constexpr static NtStatus RangeListConflict = static_cast<NtStatus>(0xC0000282UL);
    constexpr static NtStatus SourceElementEmpty = static_cast<NtStatus>(0xC0000283UL);
    constexpr static NtStatus DestinationElementFull = static_cast<NtStatus>(0xC0000284UL);
    constexpr static NtStatus IllegalElementAddress = static_cast<NtStatus>(0xC0000285UL);
    constexpr static NtStatus MagazineNotPresent = static_cast<NtStatus>(0xC0000286UL);
    constexpr static NtStatus ReinitializationNeeded = static_cast<NtStatus>(0xC0000287UL);
    constexpr static NtStatus DeviceRequiresCleaning = static_cast<NtStatus>(0x80000288UL);
    constexpr static NtStatus DeviceDoorOpen = static_cast<NtStatus>(0x80000289UL);
    constexpr static NtStatus EncryptionFailed = static_cast<NtStatus>(0xC000028AUL);
    constexpr static NtStatus DecryptionFailed = static_cast<NtStatus>(0xC000028BUL);
    constexpr static NtStatus RangeNotFound = static_cast<NtStatus>(0xC000028CUL);
    constexpr static NtStatus NoRecoveryPolicy = static_cast<NtStatus>(0xC000028DUL);
    constexpr static NtStatus NoEfs = static_cast<NtStatus>(0xC000028EUL);
    constexpr static NtStatus WrongEfs = static_cast<NtStatus>(0xC000028FUL);
    constexpr static NtStatus NoUserKeys = static_cast<NtStatus>(0xC0000290UL);
    constexpr static NtStatus FileNotEncrypted = static_cast<NtStatus>(0xC0000291UL);
    constexpr static NtStatus NotExportFormat = static_cast<NtStatus>(0xC0000292UL);
    constexpr static NtStatus FileEncrypted = static_cast<NtStatus>(0xC0000293UL);
    constexpr static NtStatus WakeSystem = static_cast<NtStatus>(0x40000294UL);
    constexpr static NtStatus WmiGuidNotFound = static_cast<NtStatus>(0xC0000295UL);
    constexpr static NtStatus WmiInstanceNotFound = static_cast<NtStatus>(0xC0000296UL);
    constexpr static NtStatus WmiItemidNotFound = static_cast<NtStatus>(0xC0000297UL);
    constexpr static NtStatus WmiTryAgain = static_cast<NtStatus>(0xC0000298UL);
    constexpr static NtStatus SharedPolicy = static_cast<NtStatus>(0xC0000299UL);
    constexpr static NtStatus PolicyObjectNotFound = static_cast<NtStatus>(0xC000029AUL);
    constexpr static NtStatus PolicyOnlyInDs = static_cast<NtStatus>(0xC000029BUL);
    constexpr static NtStatus VolumeNotUpgraded = static_cast<NtStatus>(0xC000029CUL);
    constexpr static NtStatus RemoteStorageNotActive = static_cast<NtStatus>(0xC000029DUL);
    constexpr static NtStatus RemoteStorageMediaError = static_cast<NtStatus>(0xC000029EUL);
    constexpr static NtStatus NoTrackingService = static_cast<NtStatus>(0xC000029FUL);
    constexpr static NtStatus ServerSidMismatch = static_cast<NtStatus>(0xC00002A0UL);
    constexpr static NtStatus DsNoAttributeOrValue = static_cast<NtStatus>(0xC00002A1UL);
    constexpr static NtStatus DsInvalidAttributeSyntax = static_cast<NtStatus>(0xC00002A2UL);
    constexpr static NtStatus DsAttributeTypeUndefined = static_cast<NtStatus>(0xC00002A3UL);
    constexpr static NtStatus DsAttributeOrValueExists = static_cast<NtStatus>(0xC00002A4UL);
    constexpr static NtStatus DsBusy = static_cast<NtStatus>(0xC00002A5UL);
    constexpr static NtStatus DsUnavailable = static_cast<NtStatus>(0xC00002A6UL);
    constexpr static NtStatus DsNoRidsAllocated = static_cast<NtStatus>(0xC00002A7UL);
    constexpr static NtStatus DsNoMoreRids = static_cast<NtStatus>(0xC00002A8UL);
    constexpr static NtStatus DsIncorrectRoleOwner = static_cast<NtStatus>(0xC00002A9UL);
    constexpr static NtStatus DsRidmgrInitError = static_cast<NtStatus>(0xC00002AAUL);
    constexpr static NtStatus DsObjClassViolation = static_cast<NtStatus>(0xC00002ABUL);
    constexpr static NtStatus DsCantOnNonLeaf = static_cast<NtStatus>(0xC00002ACUL);
    constexpr static NtStatus DsCantOnRdn = static_cast<NtStatus>(0xC00002ADUL);
    constexpr static NtStatus DsCantModObjClass = static_cast<NtStatus>(0xC00002AEUL);
    constexpr static NtStatus DsCrossDomMoveFailed = static_cast<NtStatus>(0xC00002AFUL);
    constexpr static NtStatus DsGcNotAvailable = static_cast<NtStatus>(0xC00002B0UL);
    constexpr static NtStatus DirectoryServiceRequired = static_cast<NtStatus>(0xC00002B1UL);
    constexpr static NtStatus ReparseAttributeConflict = static_cast<NtStatus>(0xC00002B2UL);
    constexpr static NtStatus CantEnableDenyOnly = static_cast<NtStatus>(0xC00002B3UL);
    constexpr static NtStatus FloatMultipleFaults = static_cast<NtStatus>(0xC00002B4UL);
    constexpr static NtStatus FloatMultipleTraps = static_cast<NtStatus>(0xC00002B5UL);
    constexpr static NtStatus DeviceRemoved = static_cast<NtStatus>(0xC00002B6UL);
    constexpr static NtStatus JournalDeleteInProgress = static_cast<NtStatus>(0xC00002B7UL);
    constexpr static NtStatus JournalNotActive = static_cast<NtStatus>(0xC00002B8UL);
    constexpr static NtStatus Nointerface = static_cast<NtStatus>(0xC00002B9UL);
    constexpr static NtStatus DsRidmgrDisabled = static_cast<NtStatus>(0xC00002BAUL);
    constexpr static NtStatus DsAdminLimitExceeded = static_cast<NtStatus>(0xC00002C1UL);
    constexpr static NtStatus DriverFailedSleep = static_cast<NtStatus>(0xC00002C2UL);
    constexpr static NtStatus MutualAuthenticationFailed = static_cast<NtStatus>(0xC00002C3UL);
    constexpr static NtStatus CorruptSystemFile = static_cast<NtStatus>(0xC00002C4UL);
    constexpr static NtStatus DatatypeMisalignmentError = static_cast<NtStatus>(0xC00002C5UL);
    constexpr static NtStatus WmiReadOnly = static_cast<NtStatus>(0xC00002C6UL);
    constexpr static NtStatus WmiSetFailure = static_cast<NtStatus>(0xC00002C7UL);
    constexpr static NtStatus CommitmentMinimum = static_cast<NtStatus>(0xC00002C8UL);
    constexpr static NtStatus RegNatConsumption = static_cast<NtStatus>(0xC00002C9UL);
    constexpr static NtStatus TransportFull = static_cast<NtStatus>(0xC00002CAUL);
    constexpr static NtStatus DsSamInitFailure = static_cast<NtStatus>(0xC00002CBUL);
    constexpr static NtStatus OnlyIfConnected = static_cast<NtStatus>(0xC00002CCUL);
    constexpr static NtStatus DsSensitiveGroupViolation = static_cast<NtStatus>(0xC00002CDUL);
    constexpr static NtStatus PnpRestartEnumeration = static_cast<NtStatus>(0xC00002CEUL);
    constexpr static NtStatus JournalEntryDeleted = static_cast<NtStatus>(0xC00002CFUL);
    constexpr static NtStatus DsCantModPrimarygroupid = static_cast<NtStatus>(0xC00002D0UL);
    constexpr static NtStatus SystemImageBadSignature = static_cast<NtStatus>(0xC00002D1UL);
    constexpr static NtStatus PnpRebootRequired = static_cast<NtStatus>(0xC00002D2UL);
    constexpr static NtStatus PowerStateInvalid = static_cast<NtStatus>(0xC00002D3UL);
    constexpr static NtStatus DsInvalidGroupType = static_cast<NtStatus>(0xC00002D4UL);
    constexpr static NtStatus DsNoNestGlobalgroupInMixeddomain = static_cast<NtStatus>(0xC00002D5UL);
    constexpr static NtStatus DsNoNestLocalgroupInMixeddomain = static_cast<NtStatus>(0xC00002D6UL);
    constexpr static NtStatus DsGlobalCantHaveLocalMember = static_cast<NtStatus>(0xC00002D7UL);
    constexpr static NtStatus DsGlobalCantHaveUniversalMember = static_cast<NtStatus>(0xC00002D8UL);
    constexpr static NtStatus DsUniversalCantHaveLocalMember = static_cast<NtStatus>(0xC00002D9UL);
    constexpr static NtStatus DsGlobalCantHaveCrossdomainMember = static_cast<NtStatus>(0xC00002DAUL);
    constexpr static NtStatus DsLocalCantHaveCrossdomainLocalMember = static_cast<NtStatus>(0xC00002DBUL);
    constexpr static NtStatus DsHavePrimaryMembers = static_cast<NtStatus>(0xC00002DCUL);
    constexpr static NtStatus WmiNotSupported = static_cast<NtStatus>(0xC00002DDUL);
    constexpr static NtStatus InsufficientPower = static_cast<NtStatus>(0xC00002DEUL);
    constexpr static NtStatus SamNeedBootkeyPassword = static_cast<NtStatus>(0xC00002DFUL);
    constexpr static NtStatus SamNeedBootkeyFloppy = static_cast<NtStatus>(0xC00002E0UL);
    constexpr static NtStatus DsCantStart = static_cast<NtStatus>(0xC00002E1UL);
    constexpr static NtStatus DsInitFailure = static_cast<NtStatus>(0xC00002E2UL);
    constexpr static NtStatus SamInitFailure = static_cast<NtStatus>(0xC00002E3UL);
    constexpr static NtStatus DsGcRequired = static_cast<NtStatus>(0xC00002E4UL);
    constexpr static NtStatus DsLocalMemberOfLocalOnly = static_cast<NtStatus>(0xC00002E5UL);
    constexpr static NtStatus DsNoFpoInUniversalGroups = static_cast<NtStatus>(0xC00002E6UL);
    constexpr static NtStatus DsMachineAccountQuotaExceeded = static_cast<NtStatus>(0xC00002E7UL);
    constexpr static NtStatus MultipleFaultViolation = static_cast<NtStatus>(0xC00002E8UL);
    constexpr static NtStatus CurrentDomainNotAllowed = static_cast<NtStatus>(0xC00002E9UL);
    constexpr static NtStatus CannotMake = static_cast<NtStatus>(0xC00002EAUL);
    constexpr static NtStatus SystemShutdown = static_cast<NtStatus>(0xC00002EBUL);
    constexpr static NtStatus DsInitFailureConsole = static_cast<NtStatus>(0xC00002ECUL);
    constexpr static NtStatus DsSamInitFailureConsole = static_cast<NtStatus>(0xC00002EDUL);
    constexpr static NtStatus UnfinishedContextDeleted = static_cast<NtStatus>(0xC00002EEUL);
    constexpr static NtStatus NoTgtReply = static_cast<NtStatus>(0xC00002EFUL);
    constexpr static NtStatus ObjectidNotFound = static_cast<NtStatus>(0xC00002F0UL);
    constexpr static NtStatus NoIpAddresses = static_cast<NtStatus>(0xC00002F1UL);
    constexpr static NtStatus WrongCredentialHandle = static_cast<NtStatus>(0xC00002F2UL);
    constexpr static NtStatus CryptoSystemInvalid = static_cast<NtStatus>(0xC00002F3UL);
    constexpr static NtStatus MaxReferralsExceeded = static_cast<NtStatus>(0xC00002F4UL);
    constexpr static NtStatus MustBeKdc = static_cast<NtStatus>(0xC00002F5UL);
    constexpr static NtStatus StrongCryptoNotSupported = static_cast<NtStatus>(0xC00002F6UL);
    constexpr static NtStatus TooManyPrincipals = static_cast<NtStatus>(0xC00002F7UL);
    constexpr static NtStatus NoPaData = static_cast<NtStatus>(0xC00002F8UL);
    constexpr static NtStatus PkinitNameMismatch = static_cast<NtStatus>(0xC00002F9UL);
    constexpr static NtStatus SmartcardLogonRequired = static_cast<NtStatus>(0xC00002FAUL);
    constexpr static NtStatus KdcInvalidRequest = static_cast<NtStatus>(0xC00002FBUL);
    constexpr static NtStatus KdcUnableToRefer = static_cast<NtStatus>(0xC00002FCUL);
    constexpr static NtStatus KdcUnknownEtype = static_cast<NtStatus>(0xC00002FDUL);
    constexpr static NtStatus ShutdownInProgress = static_cast<NtStatus>(0xC00002FEUL);
    constexpr static NtStatus ServerShutdownInProgress = static_cast<NtStatus>(0xC00002FFUL);
    constexpr static NtStatus NotSupportedOnSbs = static_cast<NtStatus>(0xC0000300UL);
    constexpr static NtStatus WmiGuidDisconnected = static_cast<NtStatus>(0xC0000301UL);
    constexpr static NtStatus WmiAlreadyDisabled = static_cast<NtStatus>(0xC0000302UL);
    constexpr static NtStatus WmiAlreadyEnabled = static_cast<NtStatus>(0xC0000303UL);
    constexpr static NtStatus MftTooFragmented = static_cast<NtStatus>(0xC0000304UL);
    constexpr static NtStatus CopyProtectionFailure = static_cast<NtStatus>(0xC0000305UL);
    constexpr static NtStatus CssAuthenticationFailure = static_cast<NtStatus>(0xC0000306UL);
    constexpr static NtStatus CssKeyNotPresent = static_cast<NtStatus>(0xC0000307UL);
    constexpr static NtStatus CssKeyNotEstablished = static_cast<NtStatus>(0xC0000308UL);
    constexpr static NtStatus CssScrambledSector = static_cast<NtStatus>(0xC0000309UL);
    constexpr static NtStatus CssRegionMismatch = static_cast<NtStatus>(0xC000030AUL);
    constexpr static NtStatus CssResetsExhausted = static_cast<NtStatus>(0xC000030BUL);
    constexpr static NtStatus PasswordChangeRequired = static_cast<NtStatus>(0xC000030CUL);
    constexpr static NtStatus LostModeLogonRestriction = static_cast<NtStatus>(0xC000030DUL);
    constexpr static NtStatus PkinitFailure = static_cast<NtStatus>(0xC0000320UL);
    constexpr static NtStatus SmartcardSubsystemFailure = static_cast<NtStatus>(0xC0000321UL);
    constexpr static NtStatus NoKerbKey = static_cast<NtStatus>(0xC0000322UL);
    constexpr static NtStatus HostDown = static_cast<NtStatus>(0xC0000350UL);
    constexpr static NtStatus UnsupportedPreauth = static_cast<NtStatus>(0xC0000351UL);
    constexpr static NtStatus EfsAlgBlobTooBig = static_cast<NtStatus>(0xC0000352UL);
    constexpr static NtStatus PortNotSet = static_cast<NtStatus>(0xC0000353UL);
    constexpr static NtStatus DebuggerInactive = static_cast<NtStatus>(0xC0000354UL);
    constexpr static NtStatus DsVersionCheckFailure = static_cast<NtStatus>(0xC0000355UL);
    constexpr static NtStatus AuditingDisabled = static_cast<NtStatus>(0xC0000356UL);
    constexpr static NtStatus Prent4MachineAccount = static_cast<NtStatus>(0xC0000357UL);
    constexpr static NtStatus DsAgCantHaveUniversalMember = static_cast<NtStatus>(0xC0000358UL);
    constexpr static NtStatus InvalidImageWin32 = static_cast<NtStatus>(0xC0000359UL);
    constexpr static NtStatus InvalidImageWin64 = static_cast<NtStatus>(0xC000035AUL);
    constexpr static NtStatus BadBindings = static_cast<NtStatus>(0xC000035BUL);
    constexpr static NtStatus NetworkSessionExpired = static_cast<NtStatus>(0xC000035CUL);
    constexpr static NtStatus ApphelpBlock = static_cast<NtStatus>(0xC000035DUL);
    constexpr static NtStatus AllSidsFiltered = static_cast<NtStatus>(0xC000035EUL);
    constexpr static NtStatus NotSafeModeDriver = static_cast<NtStatus>(0xC000035FUL);
    constexpr static NtStatus AccessDisabledByPolicyDefault = static_cast<NtStatus>(0xC0000361UL);
    constexpr static NtStatus AccessDisabledByPolicyPath = static_cast<NtStatus>(0xC0000362UL);
    constexpr static NtStatus AccessDisabledByPolicyPublisher = static_cast<NtStatus>(0xC0000363UL);
    constexpr static NtStatus AccessDisabledByPolicyOther = static_cast<NtStatus>(0xC0000364UL);
    constexpr static NtStatus FailedDriverEntry = static_cast<NtStatus>(0xC0000365UL);
    constexpr static NtStatus DeviceEnumerationError = static_cast<NtStatus>(0xC0000366UL);
    constexpr static NtStatus MountPointNotResolved = static_cast<NtStatus>(0xC0000368UL);
    constexpr static NtStatus InvalidDeviceObjectParameter = static_cast<NtStatus>(0xC0000369UL);
    constexpr static NtStatus McaOccured = static_cast<NtStatus>(0xC000036AUL);
    constexpr static NtStatus DriverBlockedCritical = static_cast<NtStatus>(0xC000036BUL);
    constexpr static NtStatus DriverBlocked = static_cast<NtStatus>(0xC000036CUL);
    constexpr static NtStatus DriverDatabaseError = static_cast<NtStatus>(0xC000036DUL);
    constexpr static NtStatus SystemHiveTooLarge = static_cast<NtStatus>(0xC000036EUL);
    constexpr static NtStatus InvalidImportOfNonDll = static_cast<NtStatus>(0xC000036FUL);
    constexpr static NtStatus DsShuttingDown = static_cast<NtStatus>(0x40000370UL);
    constexpr static NtStatus NoSecrets = static_cast<NtStatus>(0xC0000371UL);
    constexpr static NtStatus AccessDisabledNoSaferUiByPolicy = static_cast<NtStatus>(0xC0000372UL);
    constexpr static NtStatus FailedStackSwitch = static_cast<NtStatus>(0xC0000373UL);
    constexpr static NtStatus HeapCorruption = static_cast<NtStatus>(0xC0000374UL);
    constexpr static NtStatus SmartcardWrongPin = static_cast<NtStatus>(0xC0000380UL);
    constexpr static NtStatus SmartcardCardBlocked = static_cast<NtStatus>(0xC0000381UL);
    constexpr static NtStatus SmartcardCardNotAuthenticated = static_cast<NtStatus>(0xC0000382UL);
    constexpr static NtStatus SmartcardNoCard = static_cast<NtStatus>(0xC0000383UL);
    constexpr static NtStatus SmartcardNoKeyContainer = static_cast<NtStatus>(0xC0000384UL);
    constexpr static NtStatus SmartcardNoCertificate = static_cast<NtStatus>(0xC0000385UL);
    constexpr static NtStatus SmartcardNoKeyset = static_cast<NtStatus>(0xC0000386UL);
    constexpr static NtStatus SmartcardIoError = static_cast<NtStatus>(0xC0000387UL);
    constexpr static NtStatus DowngradeDetected = static_cast<NtStatus>(0xC0000388UL);
    constexpr static NtStatus SmartcardCertRevoked = static_cast<NtStatus>(0xC0000389UL);
    constexpr static NtStatus IssuingCaUntrusted = static_cast<NtStatus>(0xC000038AUL);
    constexpr static NtStatus RevocationOfflineC = static_cast<NtStatus>(0xC000038BUL);
    constexpr static NtStatus PkinitClientFailure = static_cast<NtStatus>(0xC000038CUL);
    constexpr static NtStatus SmartcardCertExpired = static_cast<NtStatus>(0xC000038DUL);
    constexpr static NtStatus DriverFailedPriorUnload = static_cast<NtStatus>(0xC000038EUL);
    constexpr static NtStatus SmartcardSilentContext = static_cast<NtStatus>(0xC000038FUL);
    constexpr static NtStatus PerUserTrustQuotaExceeded = static_cast<NtStatus>(0xC0000401UL);
    constexpr static NtStatus AllUserTrustQuotaExceeded = static_cast<NtStatus>(0xC0000402UL);
    constexpr static NtStatus UserDeleteTrustQuotaExceeded = static_cast<NtStatus>(0xC0000403UL);
    constexpr static NtStatus DsNameNotUnique = static_cast<NtStatus>(0xC0000404UL);
    constexpr static NtStatus DsDuplicateIdFound = static_cast<NtStatus>(0xC0000405UL);
    constexpr static NtStatus DsGroupConversionError = static_cast<NtStatus>(0xC0000406UL);
    constexpr static NtStatus VolsnapPrepareHibernate = static_cast<NtStatus>(0xC0000407UL);
    constexpr static NtStatus User2userRequired = static_cast<NtStatus>(0xC0000408UL);
    constexpr static NtStatus StackBufferOverrun = static_cast<NtStatus>(0xC0000409UL);
    constexpr static NtStatus NoS4uProtSupport = static_cast<NtStatus>(0xC000040AUL);
    constexpr static NtStatus CrossrealmDelegationFailure = static_cast<NtStatus>(0xC000040BUL);
    constexpr static NtStatus RevocationOfflineKdc = static_cast<NtStatus>(0xC000040CUL);
    constexpr static NtStatus IssuingCaUntrustedKdc = static_cast<NtStatus>(0xC000040DUL);
    constexpr static NtStatus KdcCertExpired = static_cast<NtStatus>(0xC000040EUL);
    constexpr static NtStatus KdcCertRevoked = static_cast<NtStatus>(0xC000040FUL);
    constexpr static NtStatus ParameterQuotaExceeded = static_cast<NtStatus>(0xC0000410UL);
    constexpr static NtStatus HibernationFailure = static_cast<NtStatus>(0xC0000411UL);
    constexpr static NtStatus DelayLoadFailed = static_cast<NtStatus>(0xC0000412UL);
    constexpr static NtStatus AuthenticationFirewallFailed = static_cast<NtStatus>(0xC0000413UL);
    constexpr static NtStatus VdmDisallowed = static_cast<NtStatus>(0xC0000414UL);
    constexpr static NtStatus HungDisplayDriverThread = static_cast<NtStatus>(0xC0000415UL);
    constexpr static NtStatus InsufficientResourceForSpecifiedSharedSectionSize = static_cast<NtStatus>(0xC0000416UL);
    constexpr static NtStatus InvalidCruntimeParameter = static_cast<NtStatus>(0xC0000417UL);
    constexpr static NtStatus NtlmBlocked = static_cast<NtStatus>(0xC0000418UL);
    constexpr static NtStatus DsSrcSidExistsInForest = static_cast<NtStatus>(0xC0000419UL);
    constexpr static NtStatus DsDomainNameExistsInForest = static_cast<NtStatus>(0xC000041AUL);
    constexpr static NtStatus DsFlatNameExistsInForest = static_cast<NtStatus>(0xC000041BUL);
    constexpr static NtStatus InvalidUserPrincipalName = static_cast<NtStatus>(0xC000041CUL);
    constexpr static NtStatus FatalUserCallbackException = static_cast<NtStatus>(0xC000041DUL);
    constexpr static NtStatus AssertionFailure = static_cast<NtStatus>(0xC0000420UL);
    constexpr static NtStatus VerifierStop = static_cast<NtStatus>(0xC0000421UL);
    constexpr static NtStatus CallbackPopStack = static_cast<NtStatus>(0xC0000423UL);
    constexpr static NtStatus IncompatibleDriverBlocked = static_cast<NtStatus>(0xC0000424UL);
    constexpr static NtStatus HiveUnloaded = static_cast<NtStatus>(0xC0000425UL);
    constexpr static NtStatus CompressionDisabled = static_cast<NtStatus>(0xC0000426UL);
    constexpr static NtStatus FileSystemLimitation = static_cast<NtStatus>(0xC0000427UL);
    constexpr static NtStatus InvalidImageHash = static_cast<NtStatus>(0xC0000428UL);
    constexpr static NtStatus NotCapable = static_cast<NtStatus>(0xC0000429UL);
    constexpr static NtStatus RequestOutOfSequence = static_cast<NtStatus>(0xC000042AUL);
    constexpr static NtStatus ImplementationLimit = static_cast<NtStatus>(0xC000042BUL);
    constexpr static NtStatus ElevationRequired = static_cast<NtStatus>(0xC000042CUL);
    constexpr static NtStatus NoSecurityContext = static_cast<NtStatus>(0xC000042DUL);
    constexpr static NtStatus Pku2uCertFailure = static_cast<NtStatus>(0xC000042FUL);
    constexpr static NtStatus BeyondVdl = static_cast<NtStatus>(0xC0000432UL);
    constexpr static NtStatus EncounteredWriteInProgress = static_cast<NtStatus>(0xC0000433UL);
    constexpr static NtStatus PteChanged = static_cast<NtStatus>(0xC0000434UL);
    constexpr static NtStatus PurgeFailed = static_cast<NtStatus>(0xC0000435UL);
    constexpr static NtStatus CredRequiresConfirmation = static_cast<NtStatus>(0xC0000440UL);
    constexpr static NtStatus CsEncryptionInvalidServerResponse = static_cast<NtStatus>(0xC0000441UL);
    constexpr static NtStatus CsEncryptionUnsupportedServer = static_cast<NtStatus>(0xC0000442UL);
    constexpr static NtStatus CsEncryptionExistingEncryptedFile = static_cast<NtStatus>(0xC0000443UL);
    constexpr static NtStatus CsEncryptionNewEncryptedFile = static_cast<NtStatus>(0xC0000444UL);
    constexpr static NtStatus CsEncryptionFileNotCse = static_cast<NtStatus>(0xC0000445UL);
    constexpr static NtStatus InvalidLabel = static_cast<NtStatus>(0xC0000446UL);
    constexpr static NtStatus DriverProcessTerminated = static_cast<NtStatus>(0xC0000450UL);
    constexpr static NtStatus AmbiguousSystemDevice = static_cast<NtStatus>(0xC0000451UL);
    constexpr static NtStatus SystemDeviceNotFound = static_cast<NtStatus>(0xC0000452UL);
    constexpr static NtStatus RestartBootApplication = static_cast<NtStatus>(0xC0000453UL);
    constexpr static NtStatus InsufficientNvramResources = static_cast<NtStatus>(0xC0000454UL);
    constexpr static NtStatus InvalidSession = static_cast<NtStatus>(0xC0000455UL);
    constexpr static NtStatus ThreadAlreadyInSession = static_cast<NtStatus>(0xC0000456UL);
    constexpr static NtStatus ThreadNotInSession = static_cast<NtStatus>(0xC0000457UL);
    constexpr static NtStatus InvalidWeight = static_cast<NtStatus>(0xC0000458UL);
    constexpr static NtStatus RequestPaused = static_cast<NtStatus>(0xC0000459UL);
    constexpr static NtStatus NoRangesProcessed = static_cast<NtStatus>(0xC0000460UL);
    constexpr static NtStatus DiskResourcesExhausted = static_cast<NtStatus>(0xC0000461UL);
    constexpr static NtStatus NeedsRemediation = static_cast<NtStatus>(0xC0000462UL);
    constexpr static NtStatus DeviceFeatureNotSupported = static_cast<NtStatus>(0xC0000463UL);
    constexpr static NtStatus DeviceUnreachable = static_cast<NtStatus>(0xC0000464UL);
    constexpr static NtStatus InvalidToken = static_cast<NtStatus>(0xC0000465UL);
    constexpr static NtStatus ServerUnavailable = static_cast<NtStatus>(0xC0000466UL);
    constexpr static NtStatus FileNotAvailable = static_cast<NtStatus>(0xC0000467UL);
    constexpr static NtStatus DeviceInsufficientResources = static_cast<NtStatus>(0xC0000468UL);
    constexpr static NtStatus PackageUpdating = static_cast<NtStatus>(0xC0000469UL);
    constexpr static NtStatus NotReadFromCopy = static_cast<NtStatus>(0xC000046AUL);
    constexpr static NtStatus FtWriteFailure = static_cast<NtStatus>(0xC000046BUL);
    constexpr static NtStatus FtDiScanRequired = static_cast<NtStatus>(0xC000046CUL);
    constexpr static NtStatus ObjectNotExternallyBacked = static_cast<NtStatus>(0xC000046DUL);
    constexpr static NtStatus ExternalBackingProviderUnknown = static_cast<NtStatus>(0xC000046EUL);
    constexpr static NtStatus CompressionNotBeneficial = static_cast<NtStatus>(0xC000046FUL);
    constexpr static NtStatus DataChecksumError = static_cast<NtStatus>(0xC0000470UL);
    constexpr static NtStatus IntermixedKernelEaOperation = static_cast<NtStatus>(0xC0000471UL);
    constexpr static NtStatus TrimReadZeroNotSupported = static_cast<NtStatus>(0xC0000472UL);
    constexpr static NtStatus TooManySegmentDescriptors = static_cast<NtStatus>(0xC0000473UL);
    constexpr static NtStatus InvalidOffsetAlignment = static_cast<NtStatus>(0xC0000474UL);
    constexpr static NtStatus InvalidFieldInParameterList = static_cast<NtStatus>(0xC0000475UL);
    constexpr static NtStatus OperationInProgress = static_cast<NtStatus>(0xC0000476UL);
    constexpr static NtStatus InvalidInitiatorTargetPath = static_cast<NtStatus>(0xC0000477UL);
    constexpr static NtStatus ScrubDataDisabled = static_cast<NtStatus>(0xC0000478UL);
    constexpr static NtStatus NotRedundantStorage = static_cast<NtStatus>(0xC0000479UL);
    constexpr static NtStatus ResidentFileNotSupported = static_cast<NtStatus>(0xC000047AUL);
    constexpr static NtStatus CompressedFileNotSupported = static_cast<NtStatus>(0xC000047BUL);
    constexpr static NtStatus DirectoryNotSupported = static_cast<NtStatus>(0xC000047CUL);
    constexpr static NtStatus IoOperationTimeout = static_cast<NtStatus>(0xC000047DUL);
    constexpr static NtStatus SystemNeedsRemediation = static_cast<NtStatus>(0xC000047EUL);
    constexpr static NtStatus AppxIntegrityFailureClrNgen = static_cast<NtStatus>(0xC000047FUL);
    constexpr static NtStatus ShareUnavailable = static_cast<NtStatus>(0xC0000480UL);
    constexpr static NtStatus ApisetNotHosted = static_cast<NtStatus>(0xC0000481UL);
    constexpr static NtStatus ApisetNotPresent = static_cast<NtStatus>(0xC0000482UL);
    constexpr static NtStatus DeviceHardwareError = static_cast<NtStatus>(0xC0000483UL);
    constexpr static NtStatus FirmwareSlotInvalid = static_cast<NtStatus>(0xC0000484UL);
    constexpr static NtStatus FirmwareImageInvalid = static_cast<NtStatus>(0xC0000485UL);
    constexpr static NtStatus StorageTopologyIdMismatch = static_cast<NtStatus>(0xC0000486UL);
    constexpr static NtStatus WimNotBootable = static_cast<NtStatus>(0xC0000487UL);
    constexpr static NtStatus BlockedByParentalControls = static_cast<NtStatus>(0xC0000488UL);
    constexpr static NtStatus NeedsRegistration = static_cast<NtStatus>(0xC0000489UL);
    constexpr static NtStatus QuotaActivity = static_cast<NtStatus>(0xC000048AUL);
    constexpr static NtStatus CallbackInvokeInline = static_cast<NtStatus>(0xC000048BUL);
    constexpr static NtStatus BlockTooManyReferences = static_cast<NtStatus>(0xC000048CUL);
    constexpr static NtStatus MarkedToDisallowWrites = static_cast<NtStatus>(0xC000048DUL);
    constexpr static NtStatus NetworkAccessDeniedEdp = static_cast<NtStatus>(0xC000048EUL);
    constexpr static NtStatus EnclaveFailure = static_cast<NtStatus>(0xC000048FUL);
    constexpr static NtStatus PnpNoCompatDrivers = static_cast<NtStatus>(0xC0000490UL);
    constexpr static NtStatus PnpDriverPackageNotFound = static_cast<NtStatus>(0xC0000491UL);
    constexpr static NtStatus PnpDriverConfigurationNotFound = static_cast<NtStatus>(0xC0000492UL);
    constexpr static NtStatus PnpDriverConfigurationIncomplete = static_cast<NtStatus>(0xC0000493UL);
    constexpr static NtStatus PnpFunctionDriverRequired = static_cast<NtStatus>(0xC0000494UL);
    constexpr static NtStatus PnpDeviceConfigurationPending = static_cast<NtStatus>(0xC0000495UL);
    constexpr static NtStatus DeviceHintNameBufferTooSmall = static_cast<NtStatus>(0xC0000496UL);
    constexpr static NtStatus PackageNotAvailable = static_cast<NtStatus>(0xC0000497UL);
    constexpr static NtStatus DeviceInMaintenance = static_cast<NtStatus>(0xC0000499UL);
    constexpr static NtStatus NotSupportedOnDax = static_cast<NtStatus>(0xC000049AUL);
    constexpr static NtStatus FreeSpaceTooFragmented = static_cast<NtStatus>(0xC000049BUL);
    constexpr static NtStatus DaxMappingExists = static_cast<NtStatus>(0xC000049CUL);
    constexpr static NtStatus ChildProcessBlocked = static_cast<NtStatus>(0xC000049DUL);
    constexpr static NtStatus StorageLostDataPersistence = static_cast<NtStatus>(0xC000049EUL);
    constexpr static NtStatus PartitionTerminating = static_cast<NtStatus>(0xC00004A0UL);
    constexpr static NtStatus ExternalSyskeyNotSupported = static_cast<NtStatus>(0xC00004A1UL);
    constexpr static NtStatus EnclaveViolation = static_cast<NtStatus>(0xC00004A2UL);
    constexpr static NtStatus FileProtectedUnderDpl = static_cast<NtStatus>(0xC00004A3UL);
    constexpr static NtStatus VolumeNotClusterAligned = static_cast<NtStatus>(0xC00004A4UL);
    constexpr static NtStatus NoPhysicallyAlignedFreeSpaceFound = static_cast<NtStatus>(0xC00004A5UL);
    constexpr static NtStatus AppxFileNotEncrypted = static_cast<NtStatus>(0xC00004A6UL);
    constexpr static NtStatus RwrawEncryptedFileNotEncrypted = static_cast<NtStatus>(0xC00004A7UL);
    constexpr static NtStatus RwrawEncryptedInvalidEdatainfoFileoffset = static_cast<NtStatus>(0xC00004A8UL);
    constexpr static NtStatus RwrawEncryptedInvalidEdatainfoFilerange = static_cast<NtStatus>(0xC00004A9UL);
    constexpr static NtStatus RwrawEncryptedInvalidEdatainfoParameter = static_cast<NtStatus>(0xC00004AAUL);
    constexpr static NtStatus FtReadFailure = static_cast<NtStatus>(0xC00004ABUL);
    constexpr static NtStatus PatchConflict = static_cast<NtStatus>(0xC00004ACUL);
    constexpr static NtStatus StorageReserveIdInvalid = static_cast<NtStatus>(0xC00004ADUL);
    constexpr static NtStatus StorageReserveDoesNotExist = static_cast<NtStatus>(0xC00004AEUL);
    constexpr static NtStatus StorageReserveAlreadyExists = static_cast<NtStatus>(0xC00004AFUL);
    constexpr static NtStatus StorageReserveNotEmpty = static_cast<NtStatus>(0xC00004B0UL);
    constexpr static NtStatus NotADaxVolume = static_cast<NtStatus>(0xC00004B1UL);
    constexpr static NtStatus NotDaxMappable = static_cast<NtStatus>(0xC00004B2UL);
    constexpr static NtStatus CaseDifferingNamesInDir = static_cast<NtStatus>(0xC00004B3UL);
    constexpr static NtStatus FileNotSupported = static_cast<NtStatus>(0xC00004B4UL);
    constexpr static NtStatus NotSupportedWithBtt = static_cast<NtStatus>(0xC00004B5UL);
    constexpr static NtStatus EncryptionDisabled = static_cast<NtStatus>(0xC00004B6UL);
    constexpr static NtStatus EncryptingMetadataDisallowed = static_cast<NtStatus>(0xC00004B7UL);
    constexpr static NtStatus CantClearEncryptionFlag = static_cast<NtStatus>(0xC00004B8UL);
    constexpr static NtStatus UnsatisfiedDependencies = static_cast<NtStatus>(0xC00004B9UL);
    constexpr static NtStatus CaseSensitivePath = static_cast<NtStatus>(0xC00004BAUL);
    constexpr static NtStatus UnsupportedPagingMode = static_cast<NtStatus>(0xC00004BBUL);
    constexpr static NtStatus UntrustedMountPoint = static_cast<NtStatus>(0xC00004BCUL);
    constexpr static NtStatus HasSystemCriticalFiles = static_cast<NtStatus>(0xC00004BDUL);
    constexpr static NtStatus ObjectIsImmutable = static_cast<NtStatus>(0xC00004BEUL);
    constexpr static NtStatus FtReadFromCopyFailure = static_cast<NtStatus>(0xC00004BFUL);
    constexpr static NtStatus ImageLoadedAsPatchImage = static_cast<NtStatus>(0xC00004C0UL);
    constexpr static NtStatus StorageStackAccessDenied = static_cast<NtStatus>(0xC00004C1UL);
    constexpr static NtStatus InsufficientVirtualAddrResources = static_cast<NtStatus>(0xC00004C2UL);
    constexpr static NtStatus EncryptedFileNotSupported = static_cast<NtStatus>(0xC00004C3UL);
    constexpr static NtStatus SparseFileNotSupported = static_cast<NtStatus>(0xC00004C4UL);
    constexpr static NtStatus PagefileNotSupported = static_cast<NtStatus>(0xC00004C5UL);
    constexpr static NtStatus VolumeNotSupported = static_cast<NtStatus>(0xC00004C6UL);
    constexpr static NtStatus NotSupportedWithBypassio = static_cast<NtStatus>(0xC00004C7UL);
    constexpr static NtStatus NoBypassioDriverSupport = static_cast<NtStatus>(0xC00004C8UL);
    constexpr static NtStatus NotSupportedWithEncryption = static_cast<NtStatus>(0xC00004C9UL);
    constexpr static NtStatus NotSupportedWithCompression = static_cast<NtStatus>(0xC00004CAUL);
    constexpr static NtStatus NotSupportedWithReplication = static_cast<NtStatus>(0xC00004CBUL);
    constexpr static NtStatus NotSupportedWithDeduplication = static_cast<NtStatus>(0xC00004CCUL);
    constexpr static NtStatus NotSupportedWithAuditing = static_cast<NtStatus>(0xC00004CDUL);
    constexpr static NtStatus NotSupportedWithMonitoring = static_cast<NtStatus>(0xC00004CEUL);
    constexpr static NtStatus NotSupportedWithSnapshot = static_cast<NtStatus>(0xC00004CFUL);
    constexpr static NtStatus NotSupportedWithVirtualization = static_cast<NtStatus>(0xC00004D0UL);
    constexpr static NtStatus IndexOutOfBounds = static_cast<NtStatus>(0xC00004D1UL);
    constexpr static NtStatus BypassioFltNotSupported = static_cast<NtStatus>(0xC00004D2UL);
    constexpr static NtStatus VolumeWriteAccessDenied = static_cast<NtStatus>(0xC00004D3UL);
    constexpr static NtStatus PatchNotRegistered = static_cast<NtStatus>(0xC00004D4UL);
    constexpr static NtStatus NotSupportedWithCachedHandle = static_cast<NtStatus>(0xC00004D5UL);
    constexpr static NtStatus PdeEncryptionUnavailableFailure = static_cast<NtStatus>(0xC00004D6UL);
    constexpr static NtStatus PdeDecryptionUnavailableFailure = static_cast<NtStatus>(0xC00004D7UL);
    constexpr static NtStatus PdeDecryptionUnavailable = static_cast<NtStatus>(0xC00004D8UL);
    constexpr static NtStatus VolumeUpgradeNotNeeded = static_cast<NtStatus>(0x400004D9UL);
    constexpr static NtStatus VolumeUpgradePending = static_cast<NtStatus>(0x400004DAUL);
    constexpr static NtStatus VolumeUpgradeDisabled = static_cast<NtStatus>(0xC00004DBUL);
    constexpr static NtStatus VolumeUpgradeDisabledTillOsDowngradeExpired = static_cast<NtStatus>(0xC00004DCUL);
    constexpr static NtStatus NotADevVolume = static_cast<NtStatus>(0xC00004DDUL);
    constexpr static NtStatus FsGuidMismatch = static_cast<NtStatus>(0xC00004DEUL);
    constexpr static NtStatus CantAttachToDevVolume = static_cast<NtStatus>(0xC00004DFUL);
    constexpr static NtStatus MemoryDecompressionFailure = static_cast<NtStatus>(0xC00004E0UL);
    constexpr static NtStatus InvalidConfigValue = static_cast<NtStatus>(0xC00004E1UL);
    constexpr static NtStatus MemoryDecompressionHwError = static_cast<NtStatus>(0xC00004E2UL);
    constexpr static NtStatus VolumeRollbackDetected = static_cast<NtStatus>(0xC00004E3UL);
    constexpr static NtStatus DeviceNacked = static_cast<NtStatus>(0xC00004E5UL);
    constexpr static NtStatus InvalidTaskName = static_cast<NtStatus>(0xC0000500UL);
    constexpr static NtStatus InvalidTaskIndex = static_cast<NtStatus>(0xC0000501UL);
    constexpr static NtStatus ThreadAlreadyInTask = static_cast<NtStatus>(0xC0000502UL);
    constexpr static NtStatus CallbackBypass = static_cast<NtStatus>(0xC0000503UL);
    constexpr static NtStatus UndefinedScope = static_cast<NtStatus>(0xC0000504UL);
    constexpr static NtStatus InvalidCap = static_cast<NtStatus>(0xC0000505UL);
    constexpr static NtStatus NotGuiProcess = static_cast<NtStatus>(0xC0000506UL);
    constexpr static NtStatus DeviceHung = static_cast<NtStatus>(0xC0000507UL);
    constexpr static NtStatus ContainerAssigned = static_cast<NtStatus>(0xC0000508UL);
    constexpr static NtStatus JobNoContainer = static_cast<NtStatus>(0xC0000509UL);
    constexpr static NtStatus DeviceUnresponsive = static_cast<NtStatus>(0xC000050AUL);
    constexpr static NtStatus AttributeNotPresent = static_cast<NtStatus>(0xC000050CUL);
    constexpr static NtStatus NotATieredVolume = static_cast<NtStatus>(0xC000050DUL);
    constexpr static NtStatus AlreadyHasStreamId = static_cast<NtStatus>(0xC000050EUL);
    constexpr static NtStatus JobNotEmpty = static_cast<NtStatus>(0xC000050FUL);
    constexpr static NtStatus AlreadyInitialized = static_cast<NtStatus>(0xC0000510UL);
    constexpr static NtStatus EnclaveNotTerminated = static_cast<NtStatus>(0xC0000511UL);
    constexpr static NtStatus EnclaveIsTerminating = static_cast<NtStatus>(0xC0000512UL);
    constexpr static NtStatus Smb1NotAvailable = static_cast<NtStatus>(0xC0000513UL);
    constexpr static NtStatus SmrGarbageCollectionRequired = static_cast<NtStatus>(0xC0000514UL);
    constexpr static NtStatus Interrupted = static_cast<NtStatus>(0xC0000515UL);
    constexpr static NtStatus ThreadNotRunning = static_cast<NtStatus>(0xC0000516UL);
    constexpr static NtStatus SessionKeyTooShort = static_cast<NtStatus>(0xC0000517UL);
    constexpr static NtStatus FsMetadataInconsistent = static_cast<NtStatus>(0xC0000518UL);
    constexpr static NtStatus FailFastException = static_cast<NtStatus>(0xC0000602UL);
    constexpr static NtStatus ImageCertRevoked = static_cast<NtStatus>(0xC0000603UL);
    constexpr static NtStatus DynamicCodeBlocked = static_cast<NtStatus>(0xC0000604UL);
    constexpr static NtStatus ImageCertExpired = static_cast<NtStatus>(0xC0000605UL);
    constexpr static NtStatus StrictCfgViolation = static_cast<NtStatus>(0xC0000606UL);
    constexpr static NtStatus SetContextDenied = static_cast<NtStatus>(0xC000060AUL);
    constexpr static NtStatus CrossPartitionViolation = static_cast<NtStatus>(0xC000060BUL);
    constexpr static NtStatus PortClosed = static_cast<NtStatus>(0xC0000700UL);
    constexpr static NtStatus MessageLost = static_cast<NtStatus>(0xC0000701UL);
    constexpr static NtStatus InvalidMessage = static_cast<NtStatus>(0xC0000702UL);
    constexpr static NtStatus RequestCanceled = static_cast<NtStatus>(0xC0000703UL);
    constexpr static NtStatus RecursiveDispatch = static_cast<NtStatus>(0xC0000704UL);
    constexpr static NtStatus LpcReceiveBufferExpected = static_cast<NtStatus>(0xC0000705UL);
    constexpr static NtStatus LpcInvalidConnectionUsage = static_cast<NtStatus>(0xC0000706UL);
    constexpr static NtStatus LpcRequestsNotAllowed = static_cast<NtStatus>(0xC0000707UL);
    constexpr static NtStatus ResourceInUse = static_cast<NtStatus>(0xC0000708UL);
    constexpr static NtStatus HardwareMemoryError = static_cast<NtStatus>(0xC0000709UL);
    constexpr static NtStatus ThreadpoolHandleException = static_cast<NtStatus>(0xC000070AUL);
    constexpr static NtStatus ThreadpoolSetEventOnCompletionFailed = static_cast<NtStatus>(0xC000070BUL);
    constexpr static NtStatus ThreadpoolReleaseSemaphoreOnCompletionFailed = static_cast<NtStatus>(0xC000070CUL);
    constexpr static NtStatus ThreadpoolReleaseMutexOnCompletionFailed = static_cast<NtStatus>(0xC000070DUL);
    constexpr static NtStatus ThreadpoolFreeLibraryOnCompletionFailed = static_cast<NtStatus>(0xC000070EUL);
    constexpr static NtStatus ThreadpoolReleasedDuringOperation = static_cast<NtStatus>(0xC000070FUL);
    constexpr static NtStatus CallbackReturnedWhileImpersonating = static_cast<NtStatus>(0xC0000710UL);
    constexpr static NtStatus ApcReturnedWhileImpersonating = static_cast<NtStatus>(0xC0000711UL);
    constexpr static NtStatus ProcessIsProtected = static_cast<NtStatus>(0xC0000712UL);
    constexpr static NtStatus McaException = static_cast<NtStatus>(0xC0000713UL);
    constexpr static NtStatus CertificateMappingNotUnique = static_cast<NtStatus>(0xC0000714UL);
    constexpr static NtStatus SymlinkClassDisabled = static_cast<NtStatus>(0xC0000715UL);
    constexpr static NtStatus InvalidIdnNormalization = static_cast<NtStatus>(0xC0000716UL);
    constexpr static NtStatus NoUnicodeTranslation = static_cast<NtStatus>(0xC0000717UL);
    constexpr static NtStatus AlreadyRegistered = static_cast<NtStatus>(0xC0000718UL);
    constexpr static NtStatus ContextMismatch = static_cast<NtStatus>(0xC0000719UL);
    constexpr static NtStatus PortAlreadyHasCompletionList = static_cast<NtStatus>(0xC000071AUL);
    constexpr static NtStatus CallbackReturnedThreadPriority = static_cast<NtStatus>(0xC000071BUL);
    constexpr static NtStatus InvalidThread = static_cast<NtStatus>(0xC000071CUL);
    constexpr static NtStatus CallbackReturnedTransaction = static_cast<NtStatus>(0xC000071DUL);
    constexpr static NtStatus CallbackReturnedLdrLock = static_cast<NtStatus>(0xC000071EUL);
    constexpr static NtStatus CallbackReturnedLang = static_cast<NtStatus>(0xC000071FUL);
    constexpr static NtStatus CallbackReturnedPriBack = static_cast<NtStatus>(0xC0000720UL);
    constexpr static NtStatus CallbackReturnedThreadAffinity = static_cast<NtStatus>(0xC0000721UL);
    constexpr static NtStatus LpcHandleCountExceeded = static_cast<NtStatus>(0xC0000722UL);
    constexpr static NtStatus ExecutableMemoryWrite = static_cast<NtStatus>(0xC0000723UL);
    constexpr static NtStatus KernelExecutableMemoryWrite = static_cast<NtStatus>(0xC0000724UL);
    constexpr static NtStatus AttachedExecutableMemoryWrite = static_cast<NtStatus>(0xC0000725UL);
    constexpr static NtStatus TriggeredExecutableMemoryWrite = static_cast<NtStatus>(0xC0000726UL);
    constexpr static NtStatus DiskRepairDisabled = static_cast<NtStatus>(0xC0000800UL);
    constexpr static NtStatus DsDomainRenameInProgress = static_cast<NtStatus>(0xC0000801UL);
    constexpr static NtStatus DiskQuotaExceeded = static_cast<NtStatus>(0xC0000802UL);
    constexpr static NtStatus DataLostRepair = static_cast<NtStatus>(0x80000803UL);
    constexpr static NtStatus ContentBlocked = static_cast<NtStatus>(0xC0000804UL);
    constexpr static NtStatus BadClusters = static_cast<NtStatus>(0xC0000805UL);
    constexpr static NtStatus VolumeDirty = static_cast<NtStatus>(0xC0000806UL);
    constexpr static NtStatus DiskRepairRedirected = static_cast<NtStatus>(0x40000807UL);
    constexpr static NtStatus DiskRepairUnsuccessful = static_cast<NtStatus>(0xC0000808UL);
    constexpr static NtStatus CorruptLogOverfull = static_cast<NtStatus>(0xC0000809UL);
    constexpr static NtStatus CorruptLogCorrupted = static_cast<NtStatus>(0xC000080AUL);
    constexpr static NtStatus CorruptLogUnavailable = static_cast<NtStatus>(0xC000080BUL);
    constexpr static NtStatus CorruptLogDeletedFull = static_cast<NtStatus>(0xC000080CUL);
    constexpr static NtStatus CorruptLogCleared = static_cast<NtStatus>(0xC000080DUL);
    constexpr static NtStatus OrphanNameExhausted = static_cast<NtStatus>(0xC000080EUL);
    constexpr static NtStatus ProactiveScanInProgress = static_cast<NtStatus>(0xC000080FUL);
    constexpr static NtStatus EncryptedIoNotPossible = static_cast<NtStatus>(0xC0000810UL);
    constexpr static NtStatus CorruptLogUplevelRecords = static_cast<NtStatus>(0xC0000811UL);
    constexpr static NtStatus FileCheckedOut = static_cast<NtStatus>(0xC0000901UL);
    constexpr static NtStatus CheckoutRequired = static_cast<NtStatus>(0xC0000902UL);
    constexpr static NtStatus BadFileType = static_cast<NtStatus>(0xC0000903UL);
    constexpr static NtStatus FileTooLarge = static_cast<NtStatus>(0xC0000904UL);
    constexpr static NtStatus FormsAuthRequired = static_cast<NtStatus>(0xC0000905UL);
    constexpr static NtStatus VirusInfected = static_cast<NtStatus>(0xC0000906UL);
    constexpr static NtStatus VirusDeleted = static_cast<NtStatus>(0xC0000907UL);
    constexpr static NtStatus BadMcfgTable = static_cast<NtStatus>(0xC0000908UL);
    constexpr static NtStatus CannotBreakOplock = static_cast<NtStatus>(0xC0000909UL);
    constexpr static NtStatus BadKey = static_cast<NtStatus>(0xC000090AUL);
    constexpr static NtStatus BadData = static_cast<NtStatus>(0xC000090BUL);
    constexpr static NtStatus NoKey = static_cast<NtStatus>(0xC000090CUL);
    constexpr static NtStatus FileHandleRevoked = static_cast<NtStatus>(0xC0000910UL);
    constexpr static NtStatus SectionDirectMapOnly = static_cast<NtStatus>(0xC0000911UL);
    constexpr static NtStatus BlockWeakReferenceInvalid = static_cast<NtStatus>(0xC0000912UL);
    constexpr static NtStatus BlockSourceWeakReferenceInvalid = static_cast<NtStatus>(0xC0000913UL);
    constexpr static NtStatus BlockTargetWeakReferenceInvalid = static_cast<NtStatus>(0xC0000914UL);
    constexpr static NtStatus BlockShared = static_cast<NtStatus>(0xC0000915UL);
    constexpr static NtStatus SystemFileNotSupported = static_cast<NtStatus>(0xC0000916UL);
    constexpr static NtStatus VrfVolatileCfgAndIoEnabled = static_cast<NtStatus>(0xC0000C08UL);
    constexpr static NtStatus VrfVolatileNotStoppable = static_cast<NtStatus>(0xC0000C09UL);
    constexpr static NtStatus VrfVolatileSafeMode = static_cast<NtStatus>(0xC0000C0AUL);
    constexpr static NtStatus VrfVolatileNotRunnableSystem = static_cast<NtStatus>(0xC0000C0BUL);
    constexpr static NtStatus VrfVolatileNotSupportedRuleclass = static_cast<NtStatus>(0xC0000C0CUL);
    constexpr static NtStatus VrfVolatileProtectedDriver = static_cast<NtStatus>(0xC0000C0DUL);
    constexpr static NtStatus VrfVolatileNmiRegistered = static_cast<NtStatus>(0xC0000C0EUL);
    constexpr static NtStatus VrfVolatileSettingsConflict = static_cast<NtStatus>(0xC0000C0FUL);
    constexpr static NtStatus CarLkdInProgress = static_cast<NtStatus>(0xC0000C10UL);
    constexpr static NtStatus DifZeroSizeInformation = static_cast<NtStatus>(0xC0000C73UL);
    constexpr static NtStatus DifDriverPluginMismatch = static_cast<NtStatus>(0xC0000C74UL);
    constexpr static NtStatus DifDriverThunksNotAllowed = static_cast<NtStatus>(0xC0000C75UL);
    constexpr static NtStatus DifIocallbackNotReplaced = static_cast<NtStatus>(0xC0000C76UL);
    constexpr static NtStatus DifLivedumpLimitExceeded = static_cast<NtStatus>(0xC0000C77UL);
    constexpr static NtStatus DifVolatileSectionNotLocked = static_cast<NtStatus>(0xC0000C78UL);
    constexpr static NtStatus DifVolatileDriverHotpatched = static_cast<NtStatus>(0xC0000C79UL);
    constexpr static NtStatus DifVolatileInvalidInfo = static_cast<NtStatus>(0xC0000C7AUL);
    constexpr static NtStatus DifVolatileDriverIsNotRunning = static_cast<NtStatus>(0xC0000C7BUL);
    constexpr static NtStatus DifVolatilePluginIsNotRunning = static_cast<NtStatus>(0xC0000C7CUL);
    constexpr static NtStatus DifVolatilePluginChangeNotAllowed = static_cast<NtStatus>(0xC0000C7DUL);
    constexpr static NtStatus DifVolatileNotAllowed = static_cast<NtStatus>(0xC0000C7EUL);
    constexpr static NtStatus DifBindingApiNotFound = static_cast<NtStatus>(0xC0000C7FUL);
    constexpr static NtStatus WowAssertion = static_cast<NtStatus>(0xC0009898UL);
    constexpr static NtStatus InvalidSignature = static_cast<NtStatus>(0xC000A000UL);
    constexpr static NtStatus HmacNotSupported = static_cast<NtStatus>(0xC000A001UL);
    constexpr static NtStatus AuthTagMismatch = static_cast<NtStatus>(0xC000A002UL);
    constexpr static NtStatus InvalidStateTransition = static_cast<NtStatus>(0xC000A003UL);
    constexpr static NtStatus InvalidKernelInfoVersion = static_cast<NtStatus>(0xC000A004UL);
    constexpr static NtStatus InvalidPepInfoVersion = static_cast<NtStatus>(0xC000A005UL);
    constexpr static NtStatus HandleRevoked = static_cast<NtStatus>(0xC000A006UL);
    constexpr static NtStatus EofOnGhostedRange = static_cast<NtStatus>(0xC000A007UL);
    constexpr static NtStatus CcNeedsCallbackSectionDrain = static_cast<NtStatus>(0xC000A008UL);
    constexpr static NtStatus FipsFailure = static_cast<NtStatus>(0xC000A009UL);
    constexpr static NtStatus IpsecQueueOverflow = static_cast<NtStatus>(0xC000A010UL);
    constexpr static NtStatus NdQueueOverflow = static_cast<NtStatus>(0xC000A011UL);
    constexpr static NtStatus HoplimitExceeded = static_cast<NtStatus>(0xC000A012UL);
    constexpr static NtStatus ProtocolNotSupported = static_cast<NtStatus>(0xC000A013UL);
    constexpr static NtStatus FastpathRejected = static_cast<NtStatus>(0xC000A014UL);
    constexpr static NtStatus LostWritebehindDataNetworkDisconnected = static_cast<NtStatus>(0xC000A080UL);
    constexpr static NtStatus LostWritebehindDataNetworkServerError = static_cast<NtStatus>(0xC000A081UL);
    constexpr static NtStatus LostWritebehindDataLocalDiskError = static_cast<NtStatus>(0xC000A082UL);
    constexpr static NtStatus XmlParseError = static_cast<NtStatus>(0xC000A083UL);
    constexpr static NtStatus XmldsigError = static_cast<NtStatus>(0xC000A084UL);
    constexpr static NtStatus WrongCompartment = static_cast<NtStatus>(0xC000A085UL);
    constexpr static NtStatus AuthipFailure = static_cast<NtStatus>(0xC000A086UL);
    constexpr static NtStatus DsOidMappedGroupCantHaveMembers = static_cast<NtStatus>(0xC000A087UL);
    constexpr static NtStatus DsOidNotFound = static_cast<NtStatus>(0xC000A088UL);
    constexpr static NtStatus IncorrectAccountType = static_cast<NtStatus>(0xC000A089UL);
    constexpr static NtStatus LocalPolicyModificationNotSupported = static_cast<NtStatus>(0xC000A08AUL);
    constexpr static NtStatus PolicyControlledAccount = static_cast<NtStatus>(0xC000A08BUL);
    constexpr static NtStatus LapsLegacySchemaMissing = static_cast<NtStatus>(0xC000A08CUL);
    constexpr static NtStatus LapsSchemaMissing = static_cast<NtStatus>(0xC000A08DUL);
    constexpr static NtStatus LapsEncryptionRequires2016Dfl = static_cast<NtStatus>(0xC000A08EUL);
    constexpr static NtStatus LapsProcessTerminated = static_cast<NtStatus>(0x8000A08FUL);
    constexpr static NtStatus DsJetRecordTooBig = static_cast<NtStatus>(0xC000A090UL);
    constexpr static NtStatus DsReplicaPageSizeMismatch = static_cast<NtStatus>(0xC000A091UL);
    constexpr static NtStatus HashNotSupported = static_cast<NtStatus>(0xC000A100UL);
    constexpr static NtStatus HashNotPresent = static_cast<NtStatus>(0xC000A101UL);
    constexpr static NtStatus SecondaryIcProviderNotRegistered = static_cast<NtStatus>(0xC000A121UL);
    constexpr static NtStatus GpioClientInformationInvalid = static_cast<NtStatus>(0xC000A122UL);
    constexpr static NtStatus GpioVersionNotSupported = static_cast<NtStatus>(0xC000A123UL);
    constexpr static NtStatus GpioInvalidRegistrationPacket = static_cast<NtStatus>(0xC000A124UL);
    constexpr static NtStatus GpioOperationDenied = static_cast<NtStatus>(0xC000A125UL);
    constexpr static NtStatus GpioIncompatibleConnectMode = static_cast<NtStatus>(0xC000A126UL);
    constexpr static NtStatus GpioInterruptAlreadyUnmasked = static_cast<NtStatus>(0x8000A127UL);
    constexpr static NtStatus CannotSwitchRunlevel = static_cast<NtStatus>(0xC000A141UL);
    constexpr static NtStatus InvalidRunlevelSetting = static_cast<NtStatus>(0xC000A142UL);
    constexpr static NtStatus RunlevelSwitchTimeout = static_cast<NtStatus>(0xC000A143UL);
    constexpr static NtStatus ServicesFailedAutostart = static_cast<NtStatus>(0x4000A144UL);
    constexpr static NtStatus RunlevelSwitchAgentTimeout = static_cast<NtStatus>(0xC000A145UL);
    constexpr static NtStatus RunlevelSwitchInProgress = static_cast<NtStatus>(0xC000A146UL);
    constexpr static NtStatus ApisetComposeFailure = static_cast<NtStatus>(0xC000A161UL);
    constexpr static NtStatus ApisetSchemaVersionNotSupported = static_cast<NtStatus>(0xC000A162UL);
    constexpr static NtStatus NotAppcontainer = static_cast<NtStatus>(0xC000A200UL);
    constexpr static NtStatus NotSupportedInAppcontainer = static_cast<NtStatus>(0xC000A201UL);
    constexpr static NtStatus InvalidPackageSidLength = static_cast<NtStatus>(0xC000A202UL);
    constexpr static NtStatus LpacAccessDenied = static_cast<NtStatus>(0xC000A203UL);
    constexpr static NtStatus AdminlessAccessDenied = static_cast<NtStatus>(0xC000A204UL);
    constexpr static NtStatus AppDataNotFound = static_cast<NtStatus>(0xC000A281UL);
    constexpr static NtStatus AppDataExpired = static_cast<NtStatus>(0xC000A282UL);
    constexpr static NtStatus AppDataCorrupt = static_cast<NtStatus>(0xC000A283UL);
    constexpr static NtStatus AppDataLimitExceeded = static_cast<NtStatus>(0xC000A284UL);
    constexpr static NtStatus AppDataRebootRequired = static_cast<NtStatus>(0xC000A285UL);
    constexpr static NtStatus OffloadReadFltNotSupported = static_cast<NtStatus>(0xC000A2A1UL);
    constexpr static NtStatus OffloadWriteFltNotSupported = static_cast<NtStatus>(0xC000A2A2UL);
    constexpr static NtStatus OffloadReadFileNotSupported = static_cast<NtStatus>(0xC000A2A3UL);
    constexpr static NtStatus OffloadWriteFileNotSupported = static_cast<NtStatus>(0xC000A2A4UL);
    constexpr static NtStatus WofWimHeaderCorrupt = static_cast<NtStatus>(0xC000A2A5UL);
    constexpr static NtStatus WofWimResourceTableCorrupt = static_cast<NtStatus>(0xC000A2A6UL);
    constexpr static NtStatus WofFileResourceTableCorrupt = static_cast<NtStatus>(0xC000A2A7UL);
    constexpr static NtStatus CimfsImageCorrupt = static_cast<NtStatus>(0xC000C001UL);
    constexpr static NtStatus CimfsImageVersionNotSupported = static_cast<NtStatus>(0xC000C002UL);
    constexpr static NtStatus FileSystemVirtualizationUnavailable = static_cast<NtStatus>(0xC000CE01UL);
    constexpr static NtStatus FileSystemVirtualizationMetadataCorrupt = static_cast<NtStatus>(0xC000CE02UL);
    constexpr static NtStatus FileSystemVirtualizationBusy = static_cast<NtStatus>(0xC000CE03UL);
    constexpr static NtStatus FileSystemVirtualizationProviderUnknown = static_cast<NtStatus>(0xC000CE04UL);
    constexpr static NtStatus FileSystemVirtualizationInvalidOperation = static_cast<NtStatus>(0xC000CE05UL);
    constexpr static NtStatus CloudFileSyncRootMetadataCorrupt = static_cast<NtStatus>(0xC000CF00UL);
    constexpr static NtStatus CloudFileProviderNotRunning = static_cast<NtStatus>(0xC000CF01UL);
    constexpr static NtStatus CloudFileMetadataCorrupt = static_cast<NtStatus>(0xC000CF02UL);
    constexpr static NtStatus CloudFileMetadataTooLarge = static_cast<NtStatus>(0xC000CF03UL);
    constexpr static NtStatus CloudFilePropertyBlobTooLarge = static_cast<NtStatus>(0x8000CF04UL);
    constexpr static NtStatus CloudFileTooManyPropertyBlobs = static_cast<NtStatus>(0x8000CF05UL);
    constexpr static NtStatus CloudFilePropertyVersionNotSupported = static_cast<NtStatus>(0xC000CF06UL);
    constexpr static NtStatus NotACloudFile = static_cast<NtStatus>(0xC000CF07UL);
    constexpr static NtStatus CloudFileNotInSync = static_cast<NtStatus>(0xC000CF08UL);
    constexpr static NtStatus CloudFileAlreadyConnected = static_cast<NtStatus>(0xC000CF09UL);
    constexpr static NtStatus CloudFileNotSupported = static_cast<NtStatus>(0xC000CF0AUL);
    constexpr static NtStatus CloudFileInvalidRequest = static_cast<NtStatus>(0xC000CF0BUL);
    constexpr static NtStatus CloudFileReadOnlyVolume = static_cast<NtStatus>(0xC000CF0CUL);
    constexpr static NtStatus CloudFileConnectedProviderOnly = static_cast<NtStatus>(0xC000CF0DUL);
    constexpr static NtStatus CloudFileValidationFailed = static_cast<NtStatus>(0xC000CF0EUL);
    constexpr static NtStatus CloudFileAuthenticationFailed = static_cast<NtStatus>(0xC000CF0FUL);
    constexpr static NtStatus CloudFileInsufficientResources = static_cast<NtStatus>(0xC000CF10UL);
    constexpr static NtStatus CloudFileNetworkUnavailable = static_cast<NtStatus>(0xC000CF11UL);
    constexpr static NtStatus CloudFileUnsuccessful = static_cast<NtStatus>(0xC000CF12UL);
    constexpr static NtStatus CloudFileNotUnderSyncRoot = static_cast<NtStatus>(0xC000CF13UL);
    constexpr static NtStatus CloudFileInUse = static_cast<NtStatus>(0xC000CF14UL);
    constexpr static NtStatus CloudFilePinned = static_cast<NtStatus>(0xC000CF15UL);
    constexpr static NtStatus CloudFileRequestAborted = static_cast<NtStatus>(0xC000CF16UL);
    constexpr static NtStatus CloudFilePropertyCorrupt = static_cast<NtStatus>(0xC000CF17UL);
    constexpr static NtStatus CloudFileAccessDenied = static_cast<NtStatus>(0xC000CF18UL);
    constexpr static NtStatus CloudFileIncompatibleHardlinks = static_cast<NtStatus>(0xC000CF19UL);
    constexpr static NtStatus CloudFilePropertyLockConflict = static_cast<NtStatus>(0xC000CF1AUL);
    constexpr static NtStatus CloudFileRequestCanceled = static_cast<NtStatus>(0xC000CF1BUL);
    constexpr static NtStatus CloudFileProviderTerminated = static_cast<NtStatus>(0xC000CF1DUL);
    constexpr static NtStatus NotACloudSyncRoot = static_cast<NtStatus>(0xC000CF1EUL);
    constexpr static NtStatus CloudFileRequestTimeout = static_cast<NtStatus>(0xC000CF1FUL);
    constexpr static NtStatus CloudFileDehydrationDisallowed = static_cast<NtStatus>(0xC000CF20UL);
    constexpr static NtStatus CloudFileUsMessageTimeout = static_cast<NtStatus>(0xC000CF21UL);
    constexpr static NtStatus CloudFileHydrationNotAvailable = static_cast<NtStatus>(0xC000CF22UL);
    constexpr static NtStatus FileSnapInProgress = static_cast<NtStatus>(0xC000F500UL);
    constexpr static NtStatus FileSnapUserSectionNotSupported = static_cast<NtStatus>(0xC000F501UL);
    constexpr static NtStatus FileSnapModifyNotSupported = static_cast<NtStatus>(0xC000F502UL);
    constexpr static NtStatus FileSnapIoNotCoordinated = static_cast<NtStatus>(0xC000F503UL);
    constexpr static NtStatus FileSnapUnexpectedError = static_cast<NtStatus>(0xC000F504UL);
    constexpr static NtStatus FileSnapInvalidParameter = static_cast<NtStatus>(0xC000F505UL);
    constexpr static NtStatus UnionfsCannotCrossUnion = static_cast<NtStatus>(0xC0ED0001UL);
    constexpr static NtStatus UnionfsCannotExitUnion = static_cast<NtStatus>(0xC0ED0002UL);
    constexpr static NtStatus UnionfsCannotPreserveLink = static_cast<NtStatus>(0xC0ED0003UL);
    constexpr static NtStatus UnionfsInvalidTombstoneState = static_cast<NtStatus>(0xC0ED0004UL);
    constexpr static NtStatus UnionfsLayersPresent = static_cast<NtStatus>(0xC0ED0005UL);
    constexpr static NtStatus UnionfsNestedLayer = static_cast<NtStatus>(0xC0ED0006UL);
    constexpr static NtStatus UnionfsUnionDuplicateId = static_cast<NtStatus>(0xC0ED0007UL);
    constexpr static NtStatus UnionfsInactiveUnion = static_cast<NtStatus>(0xC0ED0008UL);
    constexpr static NtStatus UnionfsTooManyLayers = static_cast<NtStatus>(0xC0ED0009UL);
    constexpr static NtStatus UnionfsTooLate = static_cast<NtStatus>(0xC0ED000AUL);
    constexpr static NtStatus UnionfsNestedUnion = static_cast<NtStatus>(0xC0ED000BUL);
    constexpr static NtStatus UnionfsNestedUnionNotAllowed = static_cast<NtStatus>(0xC0ED000CUL);
    constexpr static NtStatus DbgNoStateChange = static_cast<NtStatus>(0xC0010001UL);
    constexpr static NtStatus DbgAppNotIdle = static_cast<NtStatus>(0xC0010002UL);
    constexpr static NtStatus RpcNtInvalidStringBinding = static_cast<NtStatus>(0xC0020001UL);
    constexpr static NtStatus RpcNtWrongKindOfBinding = static_cast<NtStatus>(0xC0020002UL);
    constexpr static NtStatus RpcNtInvalidBinding = static_cast<NtStatus>(0xC0020003UL);
    constexpr static NtStatus RpcNtProtseqNotSupported = static_cast<NtStatus>(0xC0020004UL);
    constexpr static NtStatus RpcNtInvalidRpcProtseq = static_cast<NtStatus>(0xC0020005UL);
    constexpr static NtStatus RpcNtInvalidStringUuid = static_cast<NtStatus>(0xC0020006UL);
    constexpr static NtStatus RpcNtInvalidEndpointFormat = static_cast<NtStatus>(0xC0020007UL);
    constexpr static NtStatus RpcNtInvalidNetAddr = static_cast<NtStatus>(0xC0020008UL);
    constexpr static NtStatus RpcNtNoEndpointFound = static_cast<NtStatus>(0xC0020009UL);
    constexpr static NtStatus RpcNtInvalidTimeout = static_cast<NtStatus>(0xC002000AUL);
    constexpr static NtStatus RpcNtObjectNotFound = static_cast<NtStatus>(0xC002000BUL);
    constexpr static NtStatus RpcNtAlreadyRegistered = static_cast<NtStatus>(0xC002000CUL);
    constexpr static NtStatus RpcNtTypeAlreadyRegistered = static_cast<NtStatus>(0xC002000DUL);
    constexpr static NtStatus RpcNtAlreadyListening = static_cast<NtStatus>(0xC002000EUL);
    constexpr static NtStatus RpcNtNoProtseqsRegistered = static_cast<NtStatus>(0xC002000FUL);
    constexpr static NtStatus RpcNtNotListening = static_cast<NtStatus>(0xC0020010UL);
    constexpr static NtStatus RpcNtUnknownMgrType = static_cast<NtStatus>(0xC0020011UL);
    constexpr static NtStatus RpcNtUnknownIf = static_cast<NtStatus>(0xC0020012UL);
    constexpr static NtStatus RpcNtNoBindings = static_cast<NtStatus>(0xC0020013UL);
    constexpr static NtStatus RpcNtNoProtseqs = static_cast<NtStatus>(0xC0020014UL);
    constexpr static NtStatus RpcNtCantCreateEndpoint = static_cast<NtStatus>(0xC0020015UL);
    constexpr static NtStatus RpcNtOutOfResources = static_cast<NtStatus>(0xC0020016UL);
    constexpr static NtStatus RpcNtServerUnavailable = static_cast<NtStatus>(0xC0020017UL);
    constexpr static NtStatus RpcNtServerTooBusy = static_cast<NtStatus>(0xC0020018UL);
    constexpr static NtStatus RpcNtInvalidNetworkOptions = static_cast<NtStatus>(0xC0020019UL);
    constexpr static NtStatus RpcNtNoCallActive = static_cast<NtStatus>(0xC002001AUL);
    constexpr static NtStatus RpcNtCallFailed = static_cast<NtStatus>(0xC002001BUL);
    constexpr static NtStatus RpcNtCallFailedDne = static_cast<NtStatus>(0xC002001CUL);
    constexpr static NtStatus RpcNtProtocolError = static_cast<NtStatus>(0xC002001DUL);
    constexpr static NtStatus RpcNtUnsupportedTransSyn = static_cast<NtStatus>(0xC002001FUL);
    constexpr static NtStatus RpcNtUnsupportedType = static_cast<NtStatus>(0xC0020021UL);
    constexpr static NtStatus RpcNtInvalidTag = static_cast<NtStatus>(0xC0020022UL);
    constexpr static NtStatus RpcNtInvalidBound = static_cast<NtStatus>(0xC0020023UL);
    constexpr static NtStatus RpcNtNoEntryName = static_cast<NtStatus>(0xC0020024UL);
    constexpr static NtStatus RpcNtInvalidNameSyntax = static_cast<NtStatus>(0xC0020025UL);
    constexpr static NtStatus RpcNtUnsupportedNameSyntax = static_cast<NtStatus>(0xC0020026UL);
    constexpr static NtStatus RpcNtUuidNoAddress = static_cast<NtStatus>(0xC0020028UL);
    constexpr static NtStatus RpcNtDuplicateEndpoint = static_cast<NtStatus>(0xC0020029UL);
    constexpr static NtStatus RpcNtUnknownAuthnType = static_cast<NtStatus>(0xC002002AUL);
    constexpr static NtStatus RpcNtMaxCallsTooSmall = static_cast<NtStatus>(0xC002002BUL);
    constexpr static NtStatus RpcNtStringTooLong = static_cast<NtStatus>(0xC002002CUL);
    constexpr static NtStatus RpcNtProtseqNotFound = static_cast<NtStatus>(0xC002002DUL);
    constexpr static NtStatus RpcNtProcnumOutOfRange = static_cast<NtStatus>(0xC002002EUL);
    constexpr static NtStatus RpcNtBindingHasNoAuth = static_cast<NtStatus>(0xC002002FUL);
    constexpr static NtStatus RpcNtUnknownAuthnService = static_cast<NtStatus>(0xC0020030UL);
    constexpr static NtStatus RpcNtUnknownAuthnLevel = static_cast<NtStatus>(0xC0020031UL);
    constexpr static NtStatus RpcNtInvalidAuthIdentity = static_cast<NtStatus>(0xC0020032UL);
    constexpr static NtStatus RpcNtUnknownAuthzService = static_cast<NtStatus>(0xC0020033UL);
    constexpr static NtStatus EptNtInvalidEntry = static_cast<NtStatus>(0xC0020034UL);
    constexpr static NtStatus EptNtCantPerformOp = static_cast<NtStatus>(0xC0020035UL);
    constexpr static NtStatus EptNtNotRegistered = static_cast<NtStatus>(0xC0020036UL);
    constexpr static NtStatus RpcNtNothingToExport = static_cast<NtStatus>(0xC0020037UL);
    constexpr static NtStatus RpcNtIncompleteName = static_cast<NtStatus>(0xC0020038UL);
    constexpr static NtStatus RpcNtInvalidVersOption = static_cast<NtStatus>(0xC0020039UL);
    constexpr static NtStatus RpcNtNoMoreMembers = static_cast<NtStatus>(0xC002003AUL);
    constexpr static NtStatus RpcNtNotAllObjsUnexported = static_cast<NtStatus>(0xC002003BUL);
    constexpr static NtStatus RpcNtInterfaceNotFound = static_cast<NtStatus>(0xC002003CUL);
    constexpr static NtStatus RpcNtEntryAlreadyExists = static_cast<NtStatus>(0xC002003DUL);
    constexpr static NtStatus RpcNtEntryNotFound = static_cast<NtStatus>(0xC002003EUL);
    constexpr static NtStatus RpcNtNameServiceUnavailable = static_cast<NtStatus>(0xC002003FUL);
    constexpr static NtStatus RpcNtInvalidNafId = static_cast<NtStatus>(0xC0020040UL);
    constexpr static NtStatus RpcNtCannotSupport = static_cast<NtStatus>(0xC0020041UL);
    constexpr static NtStatus RpcNtNoContextAvailable = static_cast<NtStatus>(0xC0020042UL);
    constexpr static NtStatus RpcNtInternalError = static_cast<NtStatus>(0xC0020043UL);
    constexpr static NtStatus RpcNtZeroDivide = static_cast<NtStatus>(0xC0020044UL);
    constexpr static NtStatus RpcNtAddressError = static_cast<NtStatus>(0xC0020045UL);
    constexpr static NtStatus RpcNtFpDivZero = static_cast<NtStatus>(0xC0020046UL);
    constexpr static NtStatus RpcNtFpUnderflow = static_cast<NtStatus>(0xC0020047UL);
    constexpr static NtStatus RpcNtFpOverflow = static_cast<NtStatus>(0xC0020048UL);
    constexpr static NtStatus RpcNtNoMoreEntries = static_cast<NtStatus>(0xC0030001UL);
    constexpr static NtStatus RpcNtSsCharTransOpenFail = static_cast<NtStatus>(0xC0030002UL);
    constexpr static NtStatus RpcNtSsCharTransShortFile = static_cast<NtStatus>(0xC0030003UL);
    constexpr static NtStatus RpcNtSsInNullContext = static_cast<NtStatus>(0xC0030004UL);
    constexpr static NtStatus RpcNtSsContextMismatch = static_cast<NtStatus>(0xC0030005UL);
    constexpr static NtStatus RpcNtSsContextDamaged = static_cast<NtStatus>(0xC0030006UL);
    constexpr static NtStatus RpcNtSsHandlesMismatch = static_cast<NtStatus>(0xC0030007UL);
    constexpr static NtStatus RpcNtSsCannotGetCallHandle = static_cast<NtStatus>(0xC0030008UL);
    constexpr static NtStatus RpcNtNullRefPointer = static_cast<NtStatus>(0xC0030009UL);
    constexpr static NtStatus RpcNtEnumValueOutOfRange = static_cast<NtStatus>(0xC003000AUL);
    constexpr static NtStatus RpcNtByteCountTooSmall = static_cast<NtStatus>(0xC003000BUL);
    constexpr static NtStatus RpcNtBadStubData = static_cast<NtStatus>(0xC003000CUL);
    constexpr static NtStatus RpcNtCallInProgress = static_cast<NtStatus>(0xC0020049UL);
    constexpr static NtStatus RpcNtNoMoreBindings = static_cast<NtStatus>(0xC002004AUL);
    constexpr static NtStatus RpcNtGroupMemberNotFound = static_cast<NtStatus>(0xC002004BUL);
    constexpr static NtStatus EptNtCantCreate = static_cast<NtStatus>(0xC002004CUL);
    constexpr static NtStatus RpcNtInvalidObject = static_cast<NtStatus>(0xC002004DUL);
    constexpr static NtStatus RpcNtNoInterfaces = static_cast<NtStatus>(0xC002004FUL);
    constexpr static NtStatus RpcNtCallCancelled = static_cast<NtStatus>(0xC0020050UL);
    constexpr static NtStatus RpcNtBindingIncomplete = static_cast<NtStatus>(0xC0020051UL);
    constexpr static NtStatus RpcNtCommFailure = static_cast<NtStatus>(0xC0020052UL);
    constexpr static NtStatus RpcNtUnsupportedAuthnLevel = static_cast<NtStatus>(0xC0020053UL);
    constexpr static NtStatus RpcNtNoPrincName = static_cast<NtStatus>(0xC0020054UL);
    constexpr static NtStatus RpcNtNotRpcError = static_cast<NtStatus>(0xC0020055UL);
    constexpr static NtStatus RpcNtUuidLocalOnly = static_cast<NtStatus>(0x40020056UL);
    constexpr static NtStatus RpcNtSecPkgError = static_cast<NtStatus>(0xC0020057UL);
    constexpr static NtStatus RpcNtNotCancelled = static_cast<NtStatus>(0xC0020058UL);
    constexpr static NtStatus RpcNtInvalidEsAction = static_cast<NtStatus>(0xC0030059UL);
    constexpr static NtStatus RpcNtWrongEsVersion = static_cast<NtStatus>(0xC003005AUL);
    constexpr static NtStatus RpcNtWrongStubVersion = static_cast<NtStatus>(0xC003005BUL);
    constexpr static NtStatus RpcNtInvalidPipeObject = static_cast<NtStatus>(0xC003005CUL);
    constexpr static NtStatus RpcNtInvalidPipeOperation = static_cast<NtStatus>(0xC003005DUL);
    constexpr static NtStatus RpcNtWrongPipeVersion = static_cast<NtStatus>(0xC003005EUL);
    constexpr static NtStatus RpcNtPipeClosed = static_cast<NtStatus>(0xC003005FUL);
    constexpr static NtStatus RpcNtPipeDisciplineError = static_cast<NtStatus>(0xC0030060UL);
    constexpr static NtStatus RpcNtPipeEmpty = static_cast<NtStatus>(0xC0030061UL);
    constexpr static NtStatus RpcNtInvalidAsyncHandle = static_cast<NtStatus>(0xC0020062UL);
    constexpr static NtStatus RpcNtInvalidAsyncCall = static_cast<NtStatus>(0xC0020063UL);
    constexpr static NtStatus RpcNtProxyAccessDenied = static_cast<NtStatus>(0xC0020064UL);
    constexpr static NtStatus RpcNtCookieAuthFailed = static_cast<NtStatus>(0xC0020065UL);
    constexpr static NtStatus RpcNtSendIncomplete = static_cast<NtStatus>(0x400200AFUL);
    constexpr static NtStatus AcpiInvalidOpcode = static_cast<NtStatus>(0xC0140001UL);
    constexpr static NtStatus AcpiStackOverflow = static_cast<NtStatus>(0xC0140002UL);
    constexpr static NtStatus AcpiAssertFailed = static_cast<NtStatus>(0xC0140003UL);
    constexpr static NtStatus AcpiInvalidIndex = static_cast<NtStatus>(0xC0140004UL);
    constexpr static NtStatus AcpiInvalidArgument = static_cast<NtStatus>(0xC0140005UL);
    constexpr static NtStatus AcpiFatal = static_cast<NtStatus>(0xC0140006UL);
    constexpr static NtStatus AcpiInvalidSupername = static_cast<NtStatus>(0xC0140007UL);
    constexpr static NtStatus AcpiInvalidArgtype = static_cast<NtStatus>(0xC0140008UL);
    constexpr static NtStatus AcpiInvalidObjtype = static_cast<NtStatus>(0xC0140009UL);
    constexpr static NtStatus AcpiInvalidTargettype = static_cast<NtStatus>(0xC014000AUL);
    constexpr static NtStatus AcpiIncorrectArgumentCount = static_cast<NtStatus>(0xC014000BUL);
    constexpr static NtStatus AcpiAddressNotMapped = static_cast<NtStatus>(0xC014000CUL);
    constexpr static NtStatus AcpiInvalidEventtype = static_cast<NtStatus>(0xC014000DUL);
    constexpr static NtStatus AcpiHandlerCollision = static_cast<NtStatus>(0xC014000EUL);
    constexpr static NtStatus AcpiInvalidData = static_cast<NtStatus>(0xC014000FUL);
    constexpr static NtStatus AcpiInvalidRegion = static_cast<NtStatus>(0xC0140010UL);
    constexpr static NtStatus AcpiInvalidAccessSize = static_cast<NtStatus>(0xC0140011UL);
    constexpr static NtStatus AcpiAcquireGlobalLock = static_cast<NtStatus>(0xC0140012UL);
    constexpr static NtStatus AcpiAlreadyInitialized = static_cast<NtStatus>(0xC0140013UL);
    constexpr static NtStatus AcpiNotInitialized = static_cast<NtStatus>(0xC0140014UL);
    constexpr static NtStatus AcpiInvalidMutexLevel = static_cast<NtStatus>(0xC0140015UL);
    constexpr static NtStatus AcpiMutexNotOwned = static_cast<NtStatus>(0xC0140016UL);
    constexpr static NtStatus AcpiMutexNotOwner = static_cast<NtStatus>(0xC0140017UL);
    constexpr static NtStatus AcpiRsAccess = static_cast<NtStatus>(0xC0140018UL);
    constexpr static NtStatus AcpiInvalidTable = static_cast<NtStatus>(0xC0140019UL);
    constexpr static NtStatus AcpiRegHandlerFailed = static_cast<NtStatus>(0xC0140020UL);
    constexpr static NtStatus AcpiPowerRequestFailed = static_cast<NtStatus>(0xC0140021UL);
    constexpr static NtStatus CtxWinstationNameInvalid = static_cast<NtStatus>(0xC00A0001UL);
    constexpr static NtStatus CtxInvalidPd = static_cast<NtStatus>(0xC00A0002UL);
    constexpr static NtStatus CtxPdNotFound = static_cast<NtStatus>(0xC00A0003UL);
    constexpr static NtStatus CtxCdmConnect = static_cast<NtStatus>(0x400A0004UL);
    constexpr static NtStatus CtxCdmDisconnect = static_cast<NtStatus>(0x400A0005UL);
    constexpr static NtStatus CtxClosePending = static_cast<NtStatus>(0xC00A0006UL);
    constexpr static NtStatus CtxNoOutbuf = static_cast<NtStatus>(0xC00A0007UL);
    constexpr static NtStatus CtxModemInfNotFound = static_cast<NtStatus>(0xC00A0008UL);
    constexpr static NtStatus CtxInvalidModemname = static_cast<NtStatus>(0xC00A0009UL);
    constexpr static NtStatus CtxResponseError = static_cast<NtStatus>(0xC00A000AUL);
    constexpr static NtStatus CtxModemResponseTimeout = static_cast<NtStatus>(0xC00A000BUL);
    constexpr static NtStatus CtxModemResponseNoCarrier = static_cast<NtStatus>(0xC00A000CUL);
    constexpr static NtStatus CtxModemResponseNoDialtone = static_cast<NtStatus>(0xC00A000DUL);
    constexpr static NtStatus CtxModemResponseBusy = static_cast<NtStatus>(0xC00A000EUL);
    constexpr static NtStatus CtxModemResponseVoice = static_cast<NtStatus>(0xC00A000FUL);
    constexpr static NtStatus CtxTdError = static_cast<NtStatus>(0xC00A0010UL);
    constexpr static NtStatus CtxLicenseClientInvalid = static_cast<NtStatus>(0xC00A0012UL);
    constexpr static NtStatus CtxLicenseNotAvailable = static_cast<NtStatus>(0xC00A0013UL);
    constexpr static NtStatus CtxLicenseExpired = static_cast<NtStatus>(0xC00A0014UL);
    constexpr static NtStatus CtxWinstationNotFound = static_cast<NtStatus>(0xC00A0015UL);
    constexpr static NtStatus CtxWinstationNameCollision = static_cast<NtStatus>(0xC00A0016UL);
    constexpr static NtStatus CtxWinstationBusy = static_cast<NtStatus>(0xC00A0017UL);
    constexpr static NtStatus CtxBadVideoMode = static_cast<NtStatus>(0xC00A0018UL);
    constexpr static NtStatus CtxGraphicsInvalid = static_cast<NtStatus>(0xC00A0022UL);
    constexpr static NtStatus CtxNotConsole = static_cast<NtStatus>(0xC00A0024UL);
    constexpr static NtStatus CtxClientQueryTimeout = static_cast<NtStatus>(0xC00A0026UL);
    constexpr static NtStatus CtxConsoleDisconnect = static_cast<NtStatus>(0xC00A0027UL);
    constexpr static NtStatus CtxConsoleConnect = static_cast<NtStatus>(0xC00A0028UL);
    constexpr static NtStatus CtxShadowDenied = static_cast<NtStatus>(0xC00A002AUL);
    constexpr static NtStatus CtxWinstationAccessDenied = static_cast<NtStatus>(0xC00A002BUL);
    constexpr static NtStatus CtxInvalidWd = static_cast<NtStatus>(0xC00A002EUL);
    constexpr static NtStatus CtxWdNotFound = static_cast<NtStatus>(0xC00A002FUL);
    constexpr static NtStatus CtxShadowInvalid = static_cast<NtStatus>(0xC00A0030UL);
    constexpr static NtStatus CtxShadowDisabled = static_cast<NtStatus>(0xC00A0031UL);
    constexpr static NtStatus RdpProtocolError = static_cast<NtStatus>(0xC00A0032UL);
    constexpr static NtStatus CtxClientLicenseNotSet = static_cast<NtStatus>(0xC00A0033UL);
    constexpr static NtStatus CtxClientLicenseInUse = static_cast<NtStatus>(0xC00A0034UL);
    constexpr static NtStatus CtxShadowEndedByModeChange = static_cast<NtStatus>(0xC00A0035UL);
    constexpr static NtStatus CtxShadowNotRunning = static_cast<NtStatus>(0xC00A0036UL);
    constexpr static NtStatus CtxLogonDisabled = static_cast<NtStatus>(0xC00A0037UL);
    constexpr static NtStatus CtxSecurityLayerError = static_cast<NtStatus>(0xC00A0038UL);
    constexpr static NtStatus TsIncompatibleSessions = static_cast<NtStatus>(0xC00A0039UL);
    constexpr static NtStatus TsVideoSubsystemError = static_cast<NtStatus>(0xC00A003AUL);
    constexpr static NtStatus PnpBadMpsTable = static_cast<NtStatus>(0xC0040035UL);
    constexpr static NtStatus PnpTranslationFailed = static_cast<NtStatus>(0xC0040036UL);
    constexpr static NtStatus PnpIrqTranslationFailed = static_cast<NtStatus>(0xC0040037UL);
    constexpr static NtStatus PnpInvalidId = static_cast<NtStatus>(0xC0040038UL);
    constexpr static NtStatus IoReissueAsCached = static_cast<NtStatus>(0xC0040039UL);
    constexpr static NtStatus MuiFileNotFound = static_cast<NtStatus>(0xC00B0001UL);
    constexpr static NtStatus MuiInvalidFile = static_cast<NtStatus>(0xC00B0002UL);
    constexpr static NtStatus MuiInvalidRcConfig = static_cast<NtStatus>(0xC00B0003UL);
    constexpr static NtStatus MuiInvalidLocaleName = static_cast<NtStatus>(0xC00B0004UL);
    constexpr static NtStatus MuiInvalidUltimatefallbackName = static_cast<NtStatus>(0xC00B0005UL);
    constexpr static NtStatus MuiFileNotLoaded = static_cast<NtStatus>(0xC00B0006UL);
    constexpr static NtStatus ResourceEnumUserStop = static_cast<NtStatus>(0xC00B0007UL);
    constexpr static NtStatus FltNoHandlerDefined = static_cast<NtStatus>(0xC01C0001UL);
    constexpr static NtStatus FltContextAlreadyDefined = static_cast<NtStatus>(0xC01C0002UL);
    constexpr static NtStatus FltInvalidAsynchronousRequest = static_cast<NtStatus>(0xC01C0003UL);
    constexpr static NtStatus FltDisallowFastIo = static_cast<NtStatus>(0xC01C0004UL);
    constexpr static NtStatus FltInvalidNameRequest = static_cast<NtStatus>(0xC01C0005UL);
    constexpr static NtStatus FltNotSafeToPostOperation = static_cast<NtStatus>(0xC01C0006UL);
    constexpr static NtStatus FltNotInitialized = static_cast<NtStatus>(0xC01C0007UL);
    constexpr static NtStatus FltFilterNotReady = static_cast<NtStatus>(0xC01C0008UL);
    constexpr static NtStatus FltPostOperationCleanup = static_cast<NtStatus>(0xC01C0009UL);
    constexpr static NtStatus FltInternalError = static_cast<NtStatus>(0xC01C000AUL);
    constexpr static NtStatus FltDeletingObject = static_cast<NtStatus>(0xC01C000BUL);
    constexpr static NtStatus FltMustBeNonpagedPool = static_cast<NtStatus>(0xC01C000CUL);
    constexpr static NtStatus FltDuplicateEntry = static_cast<NtStatus>(0xC01C000DUL);
    constexpr static NtStatus FltCbdqDisabled = static_cast<NtStatus>(0xC01C000EUL);
    constexpr static NtStatus FltDoNotAttach = static_cast<NtStatus>(0xC01C000FUL);
    constexpr static NtStatus FltDoNotDetach = static_cast<NtStatus>(0xC01C0010UL);
    constexpr static NtStatus FltInstanceAltitudeCollision = static_cast<NtStatus>(0xC01C0011UL);
    constexpr static NtStatus FltInstanceNameCollision = static_cast<NtStatus>(0xC01C0012UL);
    constexpr static NtStatus FltFilterNotFound = static_cast<NtStatus>(0xC01C0013UL);
    constexpr static NtStatus FltVolumeNotFound = static_cast<NtStatus>(0xC01C0014UL);
    constexpr static NtStatus FltInstanceNotFound = static_cast<NtStatus>(0xC01C0015UL);
    constexpr static NtStatus FltContextAllocationNotFound = static_cast<NtStatus>(0xC01C0016UL);
    constexpr static NtStatus FltInvalidContextRegistration = static_cast<NtStatus>(0xC01C0017UL);
    constexpr static NtStatus FltNameCacheMiss = static_cast<NtStatus>(0xC01C0018UL);
    constexpr static NtStatus FltNoDeviceObject = static_cast<NtStatus>(0xC01C0019UL);
    constexpr static NtStatus FltVolumeAlreadyMounted = static_cast<NtStatus>(0xC01C001AUL);
    constexpr static NtStatus FltAlreadyEnlisted = static_cast<NtStatus>(0xC01C001BUL);
    constexpr static NtStatus FltContextAlreadyLinked = static_cast<NtStatus>(0xC01C001CUL);
    constexpr static NtStatus FltNoWaiterForReply = static_cast<NtStatus>(0xC01C0020UL);
    constexpr static NtStatus FltRegistrationBusy = static_cast<NtStatus>(0xC01C0023UL);
    constexpr static NtStatus FltWcosNotSupported = static_cast<NtStatus>(0xC01C0024UL);
    constexpr static NtStatus SxsSectionNotFound = static_cast<NtStatus>(0xC0150001UL);
    constexpr static NtStatus SxsCantGenActctx = static_cast<NtStatus>(0xC0150002UL);
    constexpr static NtStatus SxsInvalidActctxdataFormat = static_cast<NtStatus>(0xC0150003UL);
    constexpr static NtStatus SxsAssemblyNotFound = static_cast<NtStatus>(0xC0150004UL);
    constexpr static NtStatus SxsManifestFormatError = static_cast<NtStatus>(0xC0150005UL);
    constexpr static NtStatus SxsManifestParseError = static_cast<NtStatus>(0xC0150006UL);
    constexpr static NtStatus SxsActivationContextDisabled = static_cast<NtStatus>(0xC0150007UL);
    constexpr static NtStatus SxsKeyNotFound = static_cast<NtStatus>(0xC0150008UL);
    constexpr static NtStatus SxsVersionConflict = static_cast<NtStatus>(0xC0150009UL);
    constexpr static NtStatus SxsWrongSectionType = static_cast<NtStatus>(0xC015000AUL);
    constexpr static NtStatus SxsThreadQueriesDisabled = static_cast<NtStatus>(0xC015000BUL);
    constexpr static NtStatus SxsAssemblyMissing = static_cast<NtStatus>(0xC015000CUL);
    constexpr static NtStatus SxsReleaseActivationContext = static_cast<NtStatus>(0x4015000DUL);
    constexpr static NtStatus SxsProcessDefaultAlreadySet = static_cast<NtStatus>(0xC015000EUL);
    constexpr static NtStatus SxsEarlyDeactivation = static_cast<NtStatus>(0xC015000FUL);
    constexpr static NtStatus SxsInvalidDeactivation = static_cast<NtStatus>(0xC0150010UL);
    constexpr static NtStatus SxsMultipleDeactivation = static_cast<NtStatus>(0xC0150011UL);
    constexpr static NtStatus SxsSystemDefaultActivationContextEmpty = static_cast<NtStatus>(0xC0150012UL);
    constexpr static NtStatus SxsProcessTerminationRequested = static_cast<NtStatus>(0xC0150013UL);
    constexpr static NtStatus SxsCorruptActivationStack = static_cast<NtStatus>(0xC0150014UL);
    constexpr static NtStatus SxsCorruption = static_cast<NtStatus>(0xC0150015UL);
    constexpr static NtStatus SxsInvalidIdentityAttributeValue = static_cast<NtStatus>(0xC0150016UL);
    constexpr static NtStatus SxsInvalidIdentityAttributeName = static_cast<NtStatus>(0xC0150017UL);
    constexpr static NtStatus SxsIdentityDuplicateAttribute = static_cast<NtStatus>(0xC0150018UL);
    constexpr static NtStatus SxsIdentityParseError = static_cast<NtStatus>(0xC0150019UL);
    constexpr static NtStatus SxsComponentStoreCorrupt = static_cast<NtStatus>(0xC015001AUL);
    constexpr static NtStatus SxsFileHashMismatch = static_cast<NtStatus>(0xC015001BUL);
    constexpr static NtStatus SxsManifestIdentitySameButContentsDifferent = static_cast<NtStatus>(0xC015001CUL);
    constexpr static NtStatus SxsIdentitiesDifferent = static_cast<NtStatus>(0xC015001DUL);
    constexpr static NtStatus SxsAssemblyIsNotADeployment = static_cast<NtStatus>(0xC015001EUL);
    constexpr static NtStatus SxsFileNotPartOfAssembly = static_cast<NtStatus>(0xC015001FUL);
    constexpr static NtStatus AdvancedInstallerFailed = static_cast<NtStatus>(0xC0150020UL);
    constexpr static NtStatus XmlEncodingMismatch = static_cast<NtStatus>(0xC0150021UL);
    constexpr static NtStatus SxsManifestTooBig = static_cast<NtStatus>(0xC0150022UL);
    constexpr static NtStatus SxsSettingNotRegistered = static_cast<NtStatus>(0xC0150023UL);
    constexpr static NtStatus SxsTransactionClosureIncomplete = static_cast<NtStatus>(0xC0150024UL);
    constexpr static NtStatus SmiPrimitiveInstallerFailed = static_cast<NtStatus>(0xC0150025UL);
    constexpr static NtStatus GenericCommandFailed = static_cast<NtStatus>(0xC0150026UL);
    constexpr static NtStatus SxsFileHashMissing = static_cast<NtStatus>(0xC0150027UL);
    constexpr static NtStatus ClusterInvalidNode = static_cast<NtStatus>(0xC0130001UL);
    constexpr static NtStatus ClusterNodeExists = static_cast<NtStatus>(0xC0130002UL);
    constexpr static NtStatus ClusterJoinInProgress = static_cast<NtStatus>(0xC0130003UL);
    constexpr static NtStatus ClusterNodeNotFound = static_cast<NtStatus>(0xC0130004UL);
    constexpr static NtStatus ClusterLocalNodeNotFound = static_cast<NtStatus>(0xC0130005UL);
    constexpr static NtStatus ClusterNetworkExists = static_cast<NtStatus>(0xC0130006UL);
    constexpr static NtStatus ClusterNetworkNotFound = static_cast<NtStatus>(0xC0130007UL);
    constexpr static NtStatus ClusterNetinterfaceExists = static_cast<NtStatus>(0xC0130008UL);
    constexpr static NtStatus ClusterNetinterfaceNotFound = static_cast<NtStatus>(0xC0130009UL);
    constexpr static NtStatus ClusterInvalidRequest = static_cast<NtStatus>(0xC013000AUL);
    constexpr static NtStatus ClusterInvalidNetworkProvider = static_cast<NtStatus>(0xC013000BUL);
    constexpr static NtStatus ClusterNodeDown = static_cast<NtStatus>(0xC013000CUL);
    constexpr static NtStatus ClusterNodeUnreachable = static_cast<NtStatus>(0xC013000DUL);
    constexpr static NtStatus ClusterNodeNotMember = static_cast<NtStatus>(0xC013000EUL);
    constexpr static NtStatus ClusterJoinNotInProgress = static_cast<NtStatus>(0xC013000FUL);
    constexpr static NtStatus ClusterInvalidNetwork = static_cast<NtStatus>(0xC0130010UL);
    constexpr static NtStatus ClusterNoNetAdapters = static_cast<NtStatus>(0xC0130011UL);
    constexpr static NtStatus ClusterNodeUp = static_cast<NtStatus>(0xC0130012UL);
    constexpr static NtStatus ClusterNodePaused = static_cast<NtStatus>(0xC0130013UL);
    constexpr static NtStatus ClusterNodeNotPaused = static_cast<NtStatus>(0xC0130014UL);
    constexpr static NtStatus ClusterNoSecurityContext = static_cast<NtStatus>(0xC0130015UL);
    constexpr static NtStatus ClusterNetworkNotInternal = static_cast<NtStatus>(0xC0130016UL);
    constexpr static NtStatus ClusterPoisoned = static_cast<NtStatus>(0xC0130017UL);
    constexpr static NtStatus ClusterNonCsvPath = static_cast<NtStatus>(0xC0130018UL);
    constexpr static NtStatus ClusterCsvVolumeNotLocal = static_cast<NtStatus>(0xC0130019UL);
    constexpr static NtStatus ClusterCsvReadOplockBreakInProgress = static_cast<NtStatus>(0xC0130020UL);
    constexpr static NtStatus ClusterCsvAutoPauseError = static_cast<NtStatus>(0xC0130021UL);
    constexpr static NtStatus ClusterCsvRedirected = static_cast<NtStatus>(0xC0130022UL);
    constexpr static NtStatus ClusterCsvNotRedirected = static_cast<NtStatus>(0xC0130023UL);
    constexpr static NtStatus ClusterCsvVolumeDraining = static_cast<NtStatus>(0xC0130024UL);
    constexpr static NtStatus ClusterCsvSnapshotCreationInProgress = static_cast<NtStatus>(0xC0130025UL);
    constexpr static NtStatus ClusterCsvVolumeDrainingSucceededDownlevel = static_cast<NtStatus>(0xC0130026UL);
    constexpr static NtStatus ClusterCsvNoSnapshots = static_cast<NtStatus>(0xC0130027UL);
    constexpr static NtStatus CsvIoPauseTimeout = static_cast<NtStatus>(0xC0130028UL);
    constexpr static NtStatus ClusterCsvInvalidHandle = static_cast<NtStatus>(0xC0130029UL);
    constexpr static NtStatus ClusterCsvSupportedOnlyOnCoordinator = static_cast<NtStatus>(0xC0130030UL);
    constexpr static NtStatus ClusterCamTicketReplayDetected = static_cast<NtStatus>(0xC0130031UL);
    constexpr static NtStatus TransactionalConflict = static_cast<NtStatus>(0xC0190001UL);
    constexpr static NtStatus InvalidTransaction = static_cast<NtStatus>(0xC0190002UL);
    constexpr static NtStatus TransactionNotActive = static_cast<NtStatus>(0xC0190003UL);
    constexpr static NtStatus TmInitializationFailed = static_cast<NtStatus>(0xC0190004UL);
    constexpr static NtStatus RmNotActive = static_cast<NtStatus>(0xC0190005UL);
    constexpr static NtStatus RmMetadataCorrupt = static_cast<NtStatus>(0xC0190006UL);
    constexpr static NtStatus TransactionNotJoined = static_cast<NtStatus>(0xC0190007UL);
    constexpr static NtStatus DirectoryNotRm = static_cast<NtStatus>(0xC0190008UL);
    constexpr static NtStatus CouldNotResizeLog = static_cast<NtStatus>(0x80190009UL);
    constexpr static NtStatus TransactionsUnsupportedRemote = static_cast<NtStatus>(0xC019000AUL);
    constexpr static NtStatus LogResizeInvalidSize = static_cast<NtStatus>(0xC019000BUL);
    constexpr static NtStatus RemoteFileVersionMismatch = static_cast<NtStatus>(0xC019000CUL);
    constexpr static NtStatus CrmProtocolAlreadyExists = static_cast<NtStatus>(0xC019000FUL);
    constexpr static NtStatus TransactionPropagationFailed = static_cast<NtStatus>(0xC0190010UL);
    constexpr static NtStatus CrmProtocolNotFound = static_cast<NtStatus>(0xC0190011UL);
    constexpr static NtStatus TransactionSuperiorExists = static_cast<NtStatus>(0xC0190012UL);
    constexpr static NtStatus TransactionRequestNotValid = static_cast<NtStatus>(0xC0190013UL);
    constexpr static NtStatus TransactionNotRequested = static_cast<NtStatus>(0xC0190014UL);
    constexpr static NtStatus TransactionAlreadyAborted = static_cast<NtStatus>(0xC0190015UL);
    constexpr static NtStatus TransactionAlreadyCommitted = static_cast<NtStatus>(0xC0190016UL);
    constexpr static NtStatus TransactionInvalidMarshallBuffer = static_cast<NtStatus>(0xC0190017UL);
    constexpr static NtStatus CurrentTransactionNotValid = static_cast<NtStatus>(0xC0190018UL);
    constexpr static NtStatus LogGrowthFailed = static_cast<NtStatus>(0xC0190019UL);
    constexpr static NtStatus ObjectNoLongerExists = static_cast<NtStatus>(0xC0190021UL);
    constexpr static NtStatus StreamMiniversionNotFound = static_cast<NtStatus>(0xC0190022UL);
    constexpr static NtStatus StreamMiniversionNotValid = static_cast<NtStatus>(0xC0190023UL);
    constexpr static NtStatus MiniversionInaccessibleFromSpecifiedTransaction = static_cast<NtStatus>(0xC0190024UL);
    constexpr static NtStatus CantOpenMiniversionWithModifyIntent = static_cast<NtStatus>(0xC0190025UL);
    constexpr static NtStatus CantCreateMoreStreamMiniversions = static_cast<NtStatus>(0xC0190026UL);
    constexpr static NtStatus HandleNoLongerValid = static_cast<NtStatus>(0xC0190028UL);
    constexpr static NtStatus NoTxfMetadata = static_cast<NtStatus>(0x80190029UL);
    constexpr static NtStatus LogCorruptionDetected = static_cast<NtStatus>(0xC0190030UL);
    constexpr static NtStatus CantRecoverWithHandleOpen = static_cast<NtStatus>(0x80190031UL);
    constexpr static NtStatus RmDisconnected = static_cast<NtStatus>(0xC0190032UL);
    constexpr static NtStatus EnlistmentNotSuperior = static_cast<NtStatus>(0xC0190033UL);
    constexpr static NtStatus RecoveryNotNeeded = static_cast<NtStatus>(0x40190034UL);
    constexpr static NtStatus RmAlreadyStarted = static_cast<NtStatus>(0x40190035UL);
    constexpr static NtStatus FileIdentityNotPersistent = static_cast<NtStatus>(0xC0190036UL);
    constexpr static NtStatus CantBreakTransactionalDependency = static_cast<NtStatus>(0xC0190037UL);
    constexpr static NtStatus CantCrossRmBoundary = static_cast<NtStatus>(0xC0190038UL);
    constexpr static NtStatus TxfDirNotEmpty = static_cast<NtStatus>(0xC0190039UL);
    constexpr static NtStatus IndoubtTransactionsExist = static_cast<NtStatus>(0xC019003AUL);
    constexpr static NtStatus TmVolatile = static_cast<NtStatus>(0xC019003BUL);
    constexpr static NtStatus RollbackTimerExpired = static_cast<NtStatus>(0xC019003CUL);
    constexpr static NtStatus TxfAttributeCorrupt = static_cast<NtStatus>(0xC019003DUL);
    constexpr static NtStatus EfsNotAllowedInTransaction = static_cast<NtStatus>(0xC019003EUL);
    constexpr static NtStatus TransactionalOpenNotAllowed = static_cast<NtStatus>(0xC019003FUL);
    constexpr static NtStatus TransactedMappingUnsupportedRemote = static_cast<NtStatus>(0xC0190040UL);
    constexpr static NtStatus TxfMetadataAlreadyPresent = static_cast<NtStatus>(0x80190041UL);
    constexpr static NtStatus TransactionScopeCallbacksNotSet = static_cast<NtStatus>(0x80190042UL);
    constexpr static NtStatus TransactionRequiredPromotion = static_cast<NtStatus>(0xC0190043UL);
    constexpr static NtStatus CannotExecuteFileInTransaction = static_cast<NtStatus>(0xC0190044UL);
    constexpr static NtStatus TransactionsNotFrozen = static_cast<NtStatus>(0xC0190045UL);
    constexpr static NtStatus TransactionFreezeInProgress = static_cast<NtStatus>(0xC0190046UL);
    constexpr static NtStatus NotSnapshotVolume = static_cast<NtStatus>(0xC0190047UL);
    constexpr static NtStatus NoSavepointWithOpenFiles = static_cast<NtStatus>(0xC0190048UL);
    constexpr static NtStatus SparseNotAllowedInTransaction = static_cast<NtStatus>(0xC0190049UL);
    constexpr static NtStatus TmIdentityMismatch = static_cast<NtStatus>(0xC019004AUL);
    constexpr static NtStatus FloatedSection = static_cast<NtStatus>(0xC019004BUL);
    constexpr static NtStatus CannotAcceptTransactedWork = static_cast<NtStatus>(0xC019004CUL);
    constexpr static NtStatus CannotAbortTransactions = static_cast<NtStatus>(0xC019004DUL);
    constexpr static NtStatus TransactionNotFound = static_cast<NtStatus>(0xC019004EUL);
    constexpr static NtStatus ResourcemanagerNotFound = static_cast<NtStatus>(0xC019004FUL);
    constexpr static NtStatus EnlistmentNotFound = static_cast<NtStatus>(0xC0190050UL);
    constexpr static NtStatus TransactionmanagerNotFound = static_cast<NtStatus>(0xC0190051UL);
    constexpr static NtStatus TransactionmanagerNotOnline = static_cast<NtStatus>(0xC0190052UL);
    constexpr static NtStatus TransactionmanagerRecoveryNameCollision = static_cast<NtStatus>(0xC0190053UL);
    constexpr static NtStatus TransactionNotRoot = static_cast<NtStatus>(0xC0190054UL);
    constexpr static NtStatus TransactionObjectExpired = static_cast<NtStatus>(0xC0190055UL);
    constexpr static NtStatus CompressionNotAllowedInTransaction = static_cast<NtStatus>(0xC0190056UL);
    constexpr static NtStatus TransactionResponseNotEnlisted = static_cast<NtStatus>(0xC0190057UL);
    constexpr static NtStatus TransactionRecordTooLong = static_cast<NtStatus>(0xC0190058UL);
    constexpr static NtStatus NoLinkTrackingInTransaction = static_cast<NtStatus>(0xC0190059UL);
    constexpr static NtStatus OperationNotSupportedInTransaction = static_cast<NtStatus>(0xC019005AUL);
    constexpr static NtStatus TransactionIntegrityViolated = static_cast<NtStatus>(0xC019005BUL);
    constexpr static NtStatus TransactionmanagerIdentityMismatch = static_cast<NtStatus>(0xC019005CUL);
    constexpr static NtStatus RmCannotBeFrozenForSnapshot = static_cast<NtStatus>(0xC019005DUL);
    constexpr static NtStatus TransactionMustWritethrough = static_cast<NtStatus>(0xC019005EUL);
    constexpr static NtStatus TransactionNoSuperior = static_cast<NtStatus>(0xC019005FUL);
    constexpr static NtStatus ExpiredHandle = static_cast<NtStatus>(0xC0190060UL);
    constexpr static NtStatus TransactionNotEnlisted = static_cast<NtStatus>(0xC0190061UL);
    constexpr static NtStatus EnlistmentNotInitialized = static_cast<NtStatus>(0xC0190062UL);
    constexpr static NtStatus LogSectorInvalid = static_cast<NtStatus>(0xC01A0001UL);
    constexpr static NtStatus LogSectorParityInvalid = static_cast<NtStatus>(0xC01A0002UL);
    constexpr static NtStatus LogSectorRemapped = static_cast<NtStatus>(0xC01A0003UL);
    constexpr static NtStatus LogBlockIncomplete = static_cast<NtStatus>(0xC01A0004UL);
    constexpr static NtStatus LogInvalidRange = static_cast<NtStatus>(0xC01A0005UL);
    constexpr static NtStatus LogBlocksExhausted = static_cast<NtStatus>(0xC01A0006UL);
    constexpr static NtStatus LogReadContextInvalid = static_cast<NtStatus>(0xC01A0007UL);
    constexpr static NtStatus LogRestartInvalid = static_cast<NtStatus>(0xC01A0008UL);
    constexpr static NtStatus LogBlockVersion = static_cast<NtStatus>(0xC01A0009UL);
    constexpr static NtStatus LogBlockInvalid = static_cast<NtStatus>(0xC01A000AUL);
    constexpr static NtStatus LogReadModeInvalid = static_cast<NtStatus>(0xC01A000BUL);
    constexpr static NtStatus LogNoRestart = static_cast<NtStatus>(0x401A000CUL);
    constexpr static NtStatus LogMetadataCorrupt = static_cast<NtStatus>(0xC01A000DUL);
    constexpr static NtStatus LogMetadataInvalid = static_cast<NtStatus>(0xC01A000EUL);
    constexpr static NtStatus LogMetadataInconsistent = static_cast<NtStatus>(0xC01A000FUL);
    constexpr static NtStatus LogReservationInvalid = static_cast<NtStatus>(0xC01A0010UL);
    constexpr static NtStatus LogCantDelete = static_cast<NtStatus>(0xC01A0011UL);
    constexpr static NtStatus LogContainerLimitExceeded = static_cast<NtStatus>(0xC01A0012UL);
    constexpr static NtStatus LogStartOfLog = static_cast<NtStatus>(0xC01A0013UL);
    constexpr static NtStatus LogPolicyAlreadyInstalled = static_cast<NtStatus>(0xC01A0014UL);
    constexpr static NtStatus LogPolicyNotInstalled = static_cast<NtStatus>(0xC01A0015UL);
    constexpr static NtStatus LogPolicyInvalid = static_cast<NtStatus>(0xC01A0016UL);
    constexpr static NtStatus LogPolicyConflict = static_cast<NtStatus>(0xC01A0017UL);
    constexpr static NtStatus LogPinnedArchiveTail = static_cast<NtStatus>(0xC01A0018UL);
    constexpr static NtStatus LogRecordNonexistent = static_cast<NtStatus>(0xC01A0019UL);
    constexpr static NtStatus LogRecordsReservedInvalid = static_cast<NtStatus>(0xC01A001AUL);
    constexpr static NtStatus LogSpaceReservedInvalid = static_cast<NtStatus>(0xC01A001BUL);
    constexpr static NtStatus LogTailInvalid = static_cast<NtStatus>(0xC01A001CUL);
    constexpr static NtStatus LogFull = static_cast<NtStatus>(0xC01A001DUL);
    constexpr static NtStatus LogMultiplexed = static_cast<NtStatus>(0xC01A001EUL);
    constexpr static NtStatus LogDedicated = static_cast<NtStatus>(0xC01A001FUL);
    constexpr static NtStatus LogArchiveNotInProgress = static_cast<NtStatus>(0xC01A0020UL);
    constexpr static NtStatus LogArchiveInProgress = static_cast<NtStatus>(0xC01A0021UL);
    constexpr static NtStatus LogEphemeral = static_cast<NtStatus>(0xC01A0022UL);
    constexpr static NtStatus LogNotEnoughContainers = static_cast<NtStatus>(0xC01A0023UL);
    constexpr static NtStatus LogClientAlreadyRegistered = static_cast<NtStatus>(0xC01A0024UL);
    constexpr static NtStatus LogClientNotRegistered = static_cast<NtStatus>(0xC01A0025UL);
    constexpr static NtStatus LogFullHandlerInProgress = static_cast<NtStatus>(0xC01A0026UL);
    constexpr static NtStatus LogContainerReadFailed = static_cast<NtStatus>(0xC01A0027UL);
    constexpr static NtStatus LogContainerWriteFailed = static_cast<NtStatus>(0xC01A0028UL);
    constexpr static NtStatus LogContainerOpenFailed = static_cast<NtStatus>(0xC01A0029UL);
    constexpr static NtStatus LogContainerStateInvalid = static_cast<NtStatus>(0xC01A002AUL);
    constexpr static NtStatus LogStateInvalid = static_cast<NtStatus>(0xC01A002BUL);
    constexpr static NtStatus LogPinned = static_cast<NtStatus>(0xC01A002CUL);
    constexpr static NtStatus LogMetadataFlushFailed = static_cast<NtStatus>(0xC01A002DUL);
    constexpr static NtStatus LogInconsistentSecurity = static_cast<NtStatus>(0xC01A002EUL);
    constexpr static NtStatus LogAppendedFlushFailed = static_cast<NtStatus>(0xC01A002FUL);
    constexpr static NtStatus LogPinnedReservation = static_cast<NtStatus>(0xC01A0030UL);
    constexpr static NtStatus VideoHungDisplayDriverThread = static_cast<NtStatus>(0xC01B00EAUL);
    constexpr static NtStatus VideoHungDisplayDriverThreadRecovered = static_cast<NtStatus>(0x801B00EBUL);
    constexpr static NtStatus VideoDriverDebugReportRequest = static_cast<NtStatus>(0x401B00ECUL);
    constexpr static NtStatus MonitorNoDescriptor = static_cast<NtStatus>(0xC01D0001UL);
    constexpr static NtStatus MonitorUnknownDescriptorFormat = static_cast<NtStatus>(0xC01D0002UL);
    constexpr static NtStatus MonitorInvalidDescriptorChecksum = static_cast<NtStatus>(0xC01D0003UL);
    constexpr static NtStatus MonitorInvalidStandardTimingBlock = static_cast<NtStatus>(0xC01D0004UL);
    constexpr static NtStatus MonitorWmiDatablockRegistrationFailed = static_cast<NtStatus>(0xC01D0005UL);
    constexpr static NtStatus MonitorInvalidSerialNumberMondscBlock = static_cast<NtStatus>(0xC01D0006UL);
    constexpr static NtStatus MonitorInvalidUserFriendlyMondscBlock = static_cast<NtStatus>(0xC01D0007UL);
    constexpr static NtStatus MonitorNoMoreDescriptorData = static_cast<NtStatus>(0xC01D0008UL);
    constexpr static NtStatus MonitorInvalidDetailedTimingBlock = static_cast<NtStatus>(0xC01D0009UL);
    constexpr static NtStatus MonitorInvalidManufactureDate = static_cast<NtStatus>(0xC01D000AUL);
    constexpr static NtStatus GraphicsNotExclusiveModeOwner = static_cast<NtStatus>(0xC01E0000UL);
    constexpr static NtStatus GraphicsInsufficientDmaBuffer = static_cast<NtStatus>(0xC01E0001UL);
    constexpr static NtStatus GraphicsInvalidDisplayAdapter = static_cast<NtStatus>(0xC01E0002UL);
    constexpr static NtStatus GraphicsAdapterWasReset = static_cast<NtStatus>(0xC01E0003UL);
    constexpr static NtStatus GraphicsInvalidDriverModel = static_cast<NtStatus>(0xC01E0004UL);
    constexpr static NtStatus GraphicsPresentModeChanged = static_cast<NtStatus>(0xC01E0005UL);
    constexpr static NtStatus GraphicsPresentOccluded = static_cast<NtStatus>(0xC01E0006UL);
    constexpr static NtStatus GraphicsPresentDenied = static_cast<NtStatus>(0xC01E0007UL);
    constexpr static NtStatus GraphicsCannotcolorconvert = static_cast<NtStatus>(0xC01E0008UL);
    constexpr static NtStatus GraphicsDriverMismatch = static_cast<NtStatus>(0xC01E0009UL);
    constexpr static NtStatus GraphicsPartialDataPopulated = static_cast<NtStatus>(0x401E000AUL);
    constexpr static NtStatus GraphicsPresentRedirectionDisabled = static_cast<NtStatus>(0xC01E000BUL);
    constexpr static NtStatus GraphicsPresentUnoccluded = static_cast<NtStatus>(0xC01E000CUL);
    constexpr static NtStatus GraphicsWindowdcNotAvailable = static_cast<NtStatus>(0xC01E000DUL);
    constexpr static NtStatus GraphicsWindowlessPresentDisabled = static_cast<NtStatus>(0xC01E000EUL);
    constexpr static NtStatus GraphicsPresentInvalidWindow = static_cast<NtStatus>(0xC01E000FUL);
    constexpr static NtStatus GraphicsPresentBufferNotBound = static_cast<NtStatus>(0xC01E0010UL);
    constexpr static NtStatus GraphicsVailStateChanged = static_cast<NtStatus>(0xC01E0011UL);
    constexpr static NtStatus GraphicsIndirectDisplayAbandonSwapchain = static_cast<NtStatus>(0xC01E0012UL);
    constexpr static NtStatus GraphicsIndirectDisplayDeviceStopped = static_cast<NtStatus>(0xC01E0013UL);
    constexpr static NtStatus GraphicsMpoAllocationUnpinned = static_cast<NtStatus>(0xC01E0018UL);
    constexpr static NtStatus GraphicsSetdisplaymodeRequired = static_cast<NtStatus>(0xC01E0019UL);
    constexpr static NtStatus GraphicsNoVideoMemory = static_cast<NtStatus>(0xC01E0100UL);
    constexpr static NtStatus GraphicsCantLockMemory = static_cast<NtStatus>(0xC01E0101UL);
    constexpr static NtStatus GraphicsAllocationBusy = static_cast<NtStatus>(0xC01E0102UL);
    constexpr static NtStatus GraphicsTooManyReferences = static_cast<NtStatus>(0xC01E0103UL);
    constexpr static NtStatus GraphicsTryAgainLater = static_cast<NtStatus>(0xC01E0104UL);
    constexpr static NtStatus GraphicsTryAgainNow = static_cast<NtStatus>(0xC01E0105UL);
    constexpr static NtStatus GraphicsAllocationInvalid = static_cast<NtStatus>(0xC01E0106UL);
    constexpr static NtStatus GraphicsUnswizzlingApertureUnavailable = static_cast<NtStatus>(0xC01E0107UL);
    constexpr static NtStatus GraphicsUnswizzlingApertureUnsupported = static_cast<NtStatus>(0xC01E0108UL);
    constexpr static NtStatus GraphicsCantEvictPinnedAllocation = static_cast<NtStatus>(0xC01E0109UL);
    constexpr static NtStatus GraphicsInvalidAllocationUsage = static_cast<NtStatus>(0xC01E0110UL);
    constexpr static NtStatus GraphicsCantRenderLockedAllocation = static_cast<NtStatus>(0xC01E0111UL);
    constexpr static NtStatus GraphicsAllocationClosed = static_cast<NtStatus>(0xC01E0112UL);
    constexpr static NtStatus GraphicsInvalidAllocationInstance = static_cast<NtStatus>(0xC01E0113UL);
    constexpr static NtStatus GraphicsInvalidAllocationHandle = static_cast<NtStatus>(0xC01E0114UL);
    constexpr static NtStatus GraphicsWrongAllocationDevice = static_cast<NtStatus>(0xC01E0115UL);
    constexpr static NtStatus GraphicsAllocationContentLost = static_cast<NtStatus>(0xC01E0116UL);
    constexpr static NtStatus GraphicsGpuExceptionOnDevice = static_cast<NtStatus>(0xC01E0200UL);
    constexpr static NtStatus GraphicsSkipAllocationPreparation = static_cast<NtStatus>(0x401E0201UL);
    constexpr static NtStatus GraphicsInvalidVidpnTopology = static_cast<NtStatus>(0xC01E0300UL);
    constexpr static NtStatus GraphicsVidpnTopologyNotSupported = static_cast<NtStatus>(0xC01E0301UL);
    constexpr static NtStatus GraphicsVidpnTopologyCurrentlyNotSupported = static_cast<NtStatus>(0xC01E0302UL);
    constexpr static NtStatus GraphicsInvalidVidpn = static_cast<NtStatus>(0xC01E0303UL);
    constexpr static NtStatus GraphicsInvalidVideoPresentSource = static_cast<NtStatus>(0xC01E0304UL);
    constexpr static NtStatus GraphicsInvalidVideoPresentTarget = static_cast<NtStatus>(0xC01E0305UL);
    constexpr static NtStatus GraphicsVidpnModalityNotSupported = static_cast<NtStatus>(0xC01E0306UL);
    constexpr static NtStatus GraphicsModeNotPinned = static_cast<NtStatus>(0x401E0307UL);
    constexpr static NtStatus GraphicsInvalidVidpnSourcemodeset = static_cast<NtStatus>(0xC01E0308UL);
    constexpr static NtStatus GraphicsInvalidVidpnTargetmodeset = static_cast<NtStatus>(0xC01E0309UL);
    constexpr static NtStatus GraphicsInvalidFrequency = static_cast<NtStatus>(0xC01E030AUL);
    constexpr static NtStatus GraphicsInvalidActiveRegion = static_cast<NtStatus>(0xC01E030BUL);
    constexpr static NtStatus GraphicsInvalidTotalRegion = static_cast<NtStatus>(0xC01E030CUL);
    constexpr static NtStatus GraphicsInvalidVideoPresentSourceMode = static_cast<NtStatus>(0xC01E0310UL);
    constexpr static NtStatus GraphicsInvalidVideoPresentTargetMode = static_cast<NtStatus>(0xC01E0311UL);
    constexpr static NtStatus GraphicsPinnedModeMustRemainInSet = static_cast<NtStatus>(0xC01E0312UL);
    constexpr static NtStatus GraphicsPathAlreadyInTopology = static_cast<NtStatus>(0xC01E0313UL);
    constexpr static NtStatus GraphicsModeAlreadyInModeset = static_cast<NtStatus>(0xC01E0314UL);
    constexpr static NtStatus GraphicsInvalidVideopresentsourceset = static_cast<NtStatus>(0xC01E0315UL);
    constexpr static NtStatus GraphicsInvalidVideopresenttargetset = static_cast<NtStatus>(0xC01E0316UL);
    constexpr static NtStatus GraphicsSourceAlreadyInSet = static_cast<NtStatus>(0xC01E0317UL);
    constexpr static NtStatus GraphicsTargetAlreadyInSet = static_cast<NtStatus>(0xC01E0318UL);
    constexpr static NtStatus GraphicsInvalidVidpnPresentPath = static_cast<NtStatus>(0xC01E0319UL);
    constexpr static NtStatus GraphicsNoRecommendedVidpnTopology = static_cast<NtStatus>(0xC01E031AUL);
    constexpr static NtStatus GraphicsInvalidMonitorFrequencyrangeset = static_cast<NtStatus>(0xC01E031BUL);
    constexpr static NtStatus GraphicsInvalidMonitorFrequencyrange = static_cast<NtStatus>(0xC01E031CUL);
    constexpr static NtStatus GraphicsFrequencyrangeNotInSet = static_cast<NtStatus>(0xC01E031DUL);
    constexpr static NtStatus GraphicsNoPreferredMode = static_cast<NtStatus>(0x401E031EUL);
    constexpr static NtStatus GraphicsFrequencyrangeAlreadyInSet = static_cast<NtStatus>(0xC01E031FUL);
    constexpr static NtStatus GraphicsStaleModeset = static_cast<NtStatus>(0xC01E0320UL);
    constexpr static NtStatus GraphicsInvalidMonitorSourcemodeset = static_cast<NtStatus>(0xC01E0321UL);
    constexpr static NtStatus GraphicsInvalidMonitorSourceMode = static_cast<NtStatus>(0xC01E0322UL);
    constexpr static NtStatus GraphicsNoRecommendedFunctionalVidpn = static_cast<NtStatus>(0xC01E0323UL);
    constexpr static NtStatus GraphicsModeIdMustBeUnique = static_cast<NtStatus>(0xC01E0324UL);
    constexpr static NtStatus GraphicsEmptyAdapterMonitorModeSupportIntersection = static_cast<NtStatus>(0xC01E0325UL);
    constexpr static NtStatus GraphicsVideoPresentTargetsLessThanSources = static_cast<NtStatus>(0xC01E0326UL);
    constexpr static NtStatus GraphicsPathNotInTopology = static_cast<NtStatus>(0xC01E0327UL);
    constexpr static NtStatus GraphicsAdapterMustHaveAtLeastOneSource = static_cast<NtStatus>(0xC01E0328UL);
    constexpr static NtStatus GraphicsAdapterMustHaveAtLeastOneTarget = static_cast<NtStatus>(0xC01E0329UL);
    constexpr static NtStatus GraphicsInvalidMonitordescriptorset = static_cast<NtStatus>(0xC01E032AUL);
    constexpr static NtStatus GraphicsInvalidMonitordescriptor = static_cast<NtStatus>(0xC01E032BUL);
    constexpr static NtStatus GraphicsMonitordescriptorNotInSet = static_cast<NtStatus>(0xC01E032CUL);
    constexpr static NtStatus GraphicsMonitordescriptorAlreadyInSet = static_cast<NtStatus>(0xC01E032DUL);
    constexpr static NtStatus GraphicsMonitordescriptorIdMustBeUnique = static_cast<NtStatus>(0xC01E032EUL);
    constexpr static NtStatus GraphicsInvalidVidpnTargetSubsetType = static_cast<NtStatus>(0xC01E032FUL);
    constexpr static NtStatus GraphicsResourcesNotRelated = static_cast<NtStatus>(0xC01E0330UL);
    constexpr static NtStatus GraphicsSourceIdMustBeUnique = static_cast<NtStatus>(0xC01E0331UL);
    constexpr static NtStatus GraphicsTargetIdMustBeUnique = static_cast<NtStatus>(0xC01E0332UL);
    constexpr static NtStatus GraphicsNoAvailableVidpnTarget = static_cast<NtStatus>(0xC01E0333UL);
    constexpr static NtStatus GraphicsMonitorCouldNotBeAssociatedWithAdapter = static_cast<NtStatus>(0xC01E0334UL);
    constexpr static NtStatus GraphicsNoVidpnmgr = static_cast<NtStatus>(0xC01E0335UL);
    constexpr static NtStatus GraphicsNoActiveVidpn = static_cast<NtStatus>(0xC01E0336UL);
    constexpr static NtStatus GraphicsStaleVidpnTopology = static_cast<NtStatus>(0xC01E0337UL);
    constexpr static NtStatus GraphicsMonitorNotConnected = static_cast<NtStatus>(0xC01E0338UL);
    constexpr static NtStatus GraphicsSourceNotInTopology = static_cast<NtStatus>(0xC01E0339UL);
    constexpr static NtStatus GraphicsInvalidPrimarysurfaceSize = static_cast<NtStatus>(0xC01E033AUL);
    constexpr static NtStatus GraphicsInvalidVisibleregionSize = static_cast<NtStatus>(0xC01E033BUL);
    constexpr static NtStatus GraphicsInvalidStride = static_cast<NtStatus>(0xC01E033CUL);
    constexpr static NtStatus GraphicsInvalidPixelformat = static_cast<NtStatus>(0xC01E033DUL);
    constexpr static NtStatus GraphicsInvalidColorbasis = static_cast<NtStatus>(0xC01E033EUL);
    constexpr static NtStatus GraphicsInvalidPixelvalueaccessmode = static_cast<NtStatus>(0xC01E033FUL);
    constexpr static NtStatus GraphicsTargetNotInTopology = static_cast<NtStatus>(0xC01E0340UL);
    constexpr static NtStatus GraphicsNoDisplayModeManagementSupport = static_cast<NtStatus>(0xC01E0341UL);
    constexpr static NtStatus GraphicsVidpnSourceInUse = static_cast<NtStatus>(0xC01E0342UL);
    constexpr static NtStatus GraphicsCantAccessActiveVidpn = static_cast<NtStatus>(0xC01E0343UL);
    constexpr static NtStatus GraphicsInvalidPathImportanceOrdinal = static_cast<NtStatus>(0xC01E0344UL);
    constexpr static NtStatus GraphicsInvalidPathContentGeometryTransformation = static_cast<NtStatus>(0xC01E0345UL);
    constexpr static NtStatus GraphicsPathContentGeometryTransformationNotSupported = static_cast<NtStatus>(0xC01E0346UL);
    constexpr static NtStatus GraphicsInvalidGammaRamp = static_cast<NtStatus>(0xC01E0347UL);
    constexpr static NtStatus GraphicsGammaRampNotSupported = static_cast<NtStatus>(0xC01E0348UL);
    constexpr static NtStatus GraphicsMultisamplingNotSupported = static_cast<NtStatus>(0xC01E0349UL);
    constexpr static NtStatus GraphicsModeNotInModeset = static_cast<NtStatus>(0xC01E034AUL);
    constexpr static NtStatus GraphicsDatasetIsEmpty = static_cast<NtStatus>(0x401E034BUL);
    constexpr static NtStatus GraphicsNoMoreElementsInDataset = static_cast<NtStatus>(0x401E034CUL);
    constexpr static NtStatus GraphicsInvalidVidpnTopologyRecommendationReason = static_cast<NtStatus>(0xC01E034DUL);
    constexpr static NtStatus GraphicsInvalidPathContentType = static_cast<NtStatus>(0xC01E034EUL);
    constexpr static NtStatus GraphicsInvalidCopyprotectionType = static_cast<NtStatus>(0xC01E034FUL);
    constexpr static NtStatus GraphicsUnassignedModesetAlreadyExists = static_cast<NtStatus>(0xC01E0350UL);
    constexpr static NtStatus GraphicsPathContentGeometryTransformationNotPinned = static_cast<NtStatus>(0x401E0351UL);
    constexpr static NtStatus GraphicsInvalidScanlineOrdering = static_cast<NtStatus>(0xC01E0352UL);
    constexpr static NtStatus GraphicsTopologyChangesNotAllowed = static_cast<NtStatus>(0xC01E0353UL);
    constexpr static NtStatus GraphicsNoAvailableImportanceOrdinals = static_cast<NtStatus>(0xC01E0354UL);
    constexpr static NtStatus GraphicsIncompatiblePrivateFormat = static_cast<NtStatus>(0xC01E0355UL);
    constexpr static NtStatus GraphicsInvalidModePruningAlgorithm = static_cast<NtStatus>(0xC01E0356UL);
    constexpr static NtStatus GraphicsInvalidMonitorCapabilityOrigin = static_cast<NtStatus>(0xC01E0357UL);
    constexpr static NtStatus GraphicsInvalidMonitorFrequencyrangeConstraint = static_cast<NtStatus>(0xC01E0358UL);
    constexpr static NtStatus GraphicsMaxNumPathsReached = static_cast<NtStatus>(0xC01E0359UL);
    constexpr static NtStatus GraphicsCancelVidpnTopologyAugmentation = static_cast<NtStatus>(0xC01E035AUL);
    constexpr static NtStatus GraphicsInvalidClientType = static_cast<NtStatus>(0xC01E035BUL);
    constexpr static NtStatus GraphicsClientvidpnNotSet = static_cast<NtStatus>(0xC01E035CUL);
    constexpr static NtStatus GraphicsSpecifiedChildAlreadyConnected = static_cast<NtStatus>(0xC01E0400UL);
    constexpr static NtStatus GraphicsChildDescriptorNotSupported = static_cast<NtStatus>(0xC01E0401UL);
    constexpr static NtStatus GraphicsUnknownChildStatus = static_cast<NtStatus>(0x401E042FUL);
    constexpr static NtStatus GraphicsNotALinkedAdapter = static_cast<NtStatus>(0xC01E0430UL);
    constexpr static NtStatus GraphicsLeadlinkNotEnumerated = static_cast<NtStatus>(0xC01E0431UL);
    constexpr static NtStatus GraphicsChainlinksNotEnumerated = static_cast<NtStatus>(0xC01E0432UL);
    constexpr static NtStatus GraphicsAdapterChainNotReady = static_cast<NtStatus>(0xC01E0433UL);
    constexpr static NtStatus GraphicsChainlinksNotStarted = static_cast<NtStatus>(0xC01E0434UL);
    constexpr static NtStatus GraphicsChainlinksNotPoweredOn = static_cast<NtStatus>(0xC01E0435UL);
    constexpr static NtStatus GraphicsInconsistentDeviceLinkState = static_cast<NtStatus>(0xC01E0436UL);
    constexpr static NtStatus GraphicsLeadlinkStartDeferred = static_cast<NtStatus>(0x401E0437UL);
    constexpr static NtStatus GraphicsNotPostDeviceDriver = static_cast<NtStatus>(0xC01E0438UL);
    constexpr static NtStatus GraphicsPollingTooFrequently = static_cast<NtStatus>(0x401E0439UL);
    constexpr static NtStatus GraphicsStartDeferred = static_cast<NtStatus>(0x401E043AUL);
    constexpr static NtStatus GraphicsAdapterAccessNotExcluded = static_cast<NtStatus>(0xC01E043BUL);
    constexpr static NtStatus GraphicsDependableChildStatus = static_cast<NtStatus>(0x401E043CUL);
    constexpr static NtStatus GraphicsOpmNotSupported = static_cast<NtStatus>(0xC01E0500UL);
    constexpr static NtStatus GraphicsCoppNotSupported = static_cast<NtStatus>(0xC01E0501UL);
    constexpr static NtStatus GraphicsUabNotSupported = static_cast<NtStatus>(0xC01E0502UL);
    constexpr static NtStatus GraphicsOpmInvalidEncryptedParameters = static_cast<NtStatus>(0xC01E0503UL);
    constexpr static NtStatus GraphicsOpmNoProtectedOutputsExist = static_cast<NtStatus>(0xC01E0505UL);
    constexpr static NtStatus GraphicsOpmInternalError = static_cast<NtStatus>(0xC01E050BUL);
    constexpr static NtStatus GraphicsOpmInvalidHandle = static_cast<NtStatus>(0xC01E050CUL);
    constexpr static NtStatus GraphicsPvpInvalidCertificateLength = static_cast<NtStatus>(0xC01E050EUL);
    constexpr static NtStatus GraphicsOpmSpanningModeEnabled = static_cast<NtStatus>(0xC01E050FUL);
    constexpr static NtStatus GraphicsOpmTheaterModeEnabled = static_cast<NtStatus>(0xC01E0510UL);
    constexpr static NtStatus GraphicsPvpHfsFailed = static_cast<NtStatus>(0xC01E0511UL);
    constexpr static NtStatus GraphicsOpmInvalidSrm = static_cast<NtStatus>(0xC01E0512UL);
    constexpr static NtStatus GraphicsOpmOutputDoesNotSupportHdcp = static_cast<NtStatus>(0xC01E0513UL);
    constexpr static NtStatus GraphicsOpmOutputDoesNotSupportAcp = static_cast<NtStatus>(0xC01E0514UL);
    constexpr static NtStatus GraphicsOpmOutputDoesNotSupportCgmsa = static_cast<NtStatus>(0xC01E0515UL);
    constexpr static NtStatus GraphicsOpmHdcpSrmNeverSet = static_cast<NtStatus>(0xC01E0516UL);
    constexpr static NtStatus GraphicsOpmResolutionTooHigh = static_cast<NtStatus>(0xC01E0517UL);
    constexpr static NtStatus GraphicsOpmAllHdcpHardwareAlreadyInUse = static_cast<NtStatus>(0xC01E0518UL);
    constexpr static NtStatus GraphicsOpmProtectedOutputNoLongerExists = static_cast<NtStatus>(0xC01E051AUL);
    constexpr static NtStatus GraphicsOpmProtectedOutputDoesNotHaveCoppSemantics = static_cast<NtStatus>(0xC01E051CUL);
    constexpr static NtStatus GraphicsOpmInvalidInformationRequest = static_cast<NtStatus>(0xC01E051DUL);
    constexpr static NtStatus GraphicsOpmDriverInternalError = static_cast<NtStatus>(0xC01E051EUL);
    constexpr static NtStatus GraphicsOpmProtectedOutputDoesNotHaveOpmSemantics = static_cast<NtStatus>(0xC01E051FUL);
    constexpr static NtStatus GraphicsOpmSignalingNotSupported = static_cast<NtStatus>(0xC01E0520UL);
    constexpr static NtStatus GraphicsOpmInvalidConfigurationRequest = static_cast<NtStatus>(0xC01E0521UL);
    constexpr static NtStatus GraphicsI2cNotSupported = static_cast<NtStatus>(0xC01E0580UL);
    constexpr static NtStatus GraphicsI2cDeviceDoesNotExist = static_cast<NtStatus>(0xC01E0581UL);
    constexpr static NtStatus GraphicsI2cErrorTransmittingData = static_cast<NtStatus>(0xC01E0582UL);
    constexpr static NtStatus GraphicsI2cErrorReceivingData = static_cast<NtStatus>(0xC01E0583UL);
    constexpr static NtStatus GraphicsDdcciVcpNotSupported = static_cast<NtStatus>(0xC01E0584UL);
    constexpr static NtStatus GraphicsDdcciInvalidData = static_cast<NtStatus>(0xC01E0585UL);
    constexpr static NtStatus GraphicsDdcciMonitorReturnedInvalidTimingStatusByte = static_cast<NtStatus>(0xC01E0586UL);
    constexpr static NtStatus GraphicsDdcciInvalidCapabilitiesString = static_cast<NtStatus>(0xC01E0587UL);
    constexpr static NtStatus GraphicsMcaInternalError = static_cast<NtStatus>(0xC01E0588UL);
    constexpr static NtStatus GraphicsDdcciInvalidMessageCommand = static_cast<NtStatus>(0xC01E0589UL);
    constexpr static NtStatus GraphicsDdcciInvalidMessageLength = static_cast<NtStatus>(0xC01E058AUL);
    constexpr static NtStatus GraphicsDdcciInvalidMessageChecksum = static_cast<NtStatus>(0xC01E058BUL);
    constexpr static NtStatus GraphicsInvalidPhysicalMonitorHandle = static_cast<NtStatus>(0xC01E058CUL);
    constexpr static NtStatus GraphicsMonitorNoLongerExists = static_cast<NtStatus>(0xC01E058DUL);
    constexpr static NtStatus GraphicsOnlyConsoleSessionSupported = static_cast<NtStatus>(0xC01E05E0UL);
    constexpr static NtStatus GraphicsNoDisplayDeviceCorrespondsToName = static_cast<NtStatus>(0xC01E05E1UL);
    constexpr static NtStatus GraphicsDisplayDeviceNotAttachedToDesktop = static_cast<NtStatus>(0xC01E05E2UL);
    constexpr static NtStatus GraphicsMirroringDevicesNotSupported = static_cast<NtStatus>(0xC01E05E3UL);
    constexpr static NtStatus GraphicsInvalidPointer = static_cast<NtStatus>(0xC01E05E4UL);
    constexpr static NtStatus GraphicsNoMonitorsCorrespondToDisplayDevice = static_cast<NtStatus>(0xC01E05E5UL);
    constexpr static NtStatus GraphicsParameterArrayTooSmall = static_cast<NtStatus>(0xC01E05E6UL);
    constexpr static NtStatus GraphicsInternalError = static_cast<NtStatus>(0xC01E05E7UL);
    constexpr static NtStatus GraphicsSessionTypeChangeInProgress = static_cast<NtStatus>(0xC01E05E8UL);
    constexpr static NtStatus GraphicsUnknownBiosFrameBufferNotFound = static_cast<NtStatus>(0xC01E0600UL);
    constexpr static NtStatus GraphicsUefiFrameBufferNotFound = static_cast<NtStatus>(0xC01E0601UL);
    constexpr static NtStatus CameraInvalidConfiguration = static_cast<NtStatus>(0xC01F0000UL);
    constexpr static NtStatus CameraInsufficientBandwidth = static_cast<NtStatus>(0xC01F0001UL);
    constexpr static NtStatus FveLockedVolume = static_cast<NtStatus>(0xC0210000UL);
    constexpr static NtStatus FveNotEncrypted = static_cast<NtStatus>(0xC0210001UL);
    constexpr static NtStatus FveBadInformation = static_cast<NtStatus>(0xC0210002UL);
    constexpr static NtStatus FveTooSmall = static_cast<NtStatus>(0xC0210003UL);
    constexpr static NtStatus FveFailedWrongFs = static_cast<NtStatus>(0xC0210004UL);
    constexpr static NtStatus FveBadPartitionSize = static_cast<NtStatus>(0xC0210005UL);
    constexpr static NtStatus FveFsNotExtended = static_cast<NtStatus>(0xC0210006UL);
    constexpr static NtStatus FveFsMounted = static_cast<NtStatus>(0xC0210007UL);
    constexpr static NtStatus FveNoLicense = static_cast<NtStatus>(0xC0210008UL);
    constexpr static NtStatus FveActionNotAllowed = static_cast<NtStatus>(0xC0210009UL);
    constexpr static NtStatus FveBadData = static_cast<NtStatus>(0xC021000AUL);
    constexpr static NtStatus FveVolumeNotBound = static_cast<NtStatus>(0xC021000BUL);
    constexpr static NtStatus FveNotDataVolume = static_cast<NtStatus>(0xC021000CUL);
    constexpr static NtStatus FveConvReadError = static_cast<NtStatus>(0xC021000DUL);
    constexpr static NtStatus FveConvWriteError = static_cast<NtStatus>(0xC021000EUL);
    constexpr static NtStatus FveOverlappedUpdate = static_cast<NtStatus>(0xC021000FUL);
    constexpr static NtStatus FveFailedSectorSize = static_cast<NtStatus>(0xC0210010UL);
    constexpr static NtStatus FveFailedAuthentication = static_cast<NtStatus>(0xC0210011UL);
    constexpr static NtStatus FveNotOsVolume = static_cast<NtStatus>(0xC0210012UL);
    constexpr static NtStatus FveKeyfileNotFound = static_cast<NtStatus>(0xC0210013UL);
    constexpr static NtStatus FveKeyfileInvalid = static_cast<NtStatus>(0xC0210014UL);
    constexpr static NtStatus FveKeyfileNoVmk = static_cast<NtStatus>(0xC0210015UL);
    constexpr static NtStatus FveTpmDisabled = static_cast<NtStatus>(0xC0210016UL);
    constexpr static NtStatus FveTpmSrkAuthNotZero = static_cast<NtStatus>(0xC0210017UL);
    constexpr static NtStatus FveTpmInvalidPcr = static_cast<NtStatus>(0xC0210018UL);
    constexpr static NtStatus FveTpmNoVmk = static_cast<NtStatus>(0xC0210019UL);
    constexpr static NtStatus FvePinInvalid = static_cast<NtStatus>(0xC021001AUL);
    constexpr static NtStatus FveAuthInvalidApplication = static_cast<NtStatus>(0xC021001BUL);
    constexpr static NtStatus FveAuthInvalidConfig = static_cast<NtStatus>(0xC021001CUL);
    constexpr static NtStatus FveDebuggerEnabled = static_cast<NtStatus>(0xC021001DUL);
    constexpr static NtStatus FveDryRunFailed = static_cast<NtStatus>(0xC021001EUL);
    constexpr static NtStatus FveBadMetadataPointer = static_cast<NtStatus>(0xC021001FUL);
    constexpr static NtStatus FveOldMetadataCopy = static_cast<NtStatus>(0xC0210020UL);
    constexpr static NtStatus FveRebootRequired = static_cast<NtStatus>(0xC0210021UL);
    constexpr static NtStatus FveRawAccess = static_cast<NtStatus>(0xC0210022UL);
    constexpr static NtStatus FveRawBlocked = static_cast<NtStatus>(0xC0210023UL);
    constexpr static NtStatus FveNoAutounlockMasterKey = static_cast<NtStatus>(0xC0210024UL);
    constexpr static NtStatus FveMorFailed = static_cast<NtStatus>(0xC0210025UL);
    constexpr static NtStatus FveNoFeatureLicense = static_cast<NtStatus>(0xC0210026UL);
    constexpr static NtStatus FvePolicyUserDisableRdvNotAllowed = static_cast<NtStatus>(0xC0210027UL);
    constexpr static NtStatus FveConvRecoveryFailed = static_cast<NtStatus>(0xC0210028UL);
    constexpr static NtStatus FveVirtualizedSpaceTooBig = static_cast<NtStatus>(0xC0210029UL);
    constexpr static NtStatus FveInvalidDatumType = static_cast<NtStatus>(0xC021002AUL);
    constexpr static NtStatus FveVolumeTooSmall = static_cast<NtStatus>(0xC0210030UL);
    constexpr static NtStatus FveEnhPinInvalid = static_cast<NtStatus>(0xC0210031UL);
    constexpr static NtStatus FveFullEncryptionNotAllowedOnTpStorage = static_cast<NtStatus>(0xC0210032UL);
    constexpr static NtStatus FveWipeNotAllowedOnTpStorage = static_cast<NtStatus>(0xC0210033UL);
    constexpr static NtStatus FveNotAllowedOnCsvStack = static_cast<NtStatus>(0xC0210034UL);
    constexpr static NtStatus FveNotAllowedOnCluster = static_cast<NtStatus>(0xC0210035UL);
    constexpr static NtStatus FveNotAllowedToUpgradeWhileConverting = static_cast<NtStatus>(0xC0210036UL);
    constexpr static NtStatus FveWipeCancelNotApplicable = static_cast<NtStatus>(0xC0210037UL);
    constexpr static NtStatus FveEdriveDryRunFailed = static_cast<NtStatus>(0xC0210038UL);
    constexpr static NtStatus FveSecurebootDisabled = static_cast<NtStatus>(0xC0210039UL);
    constexpr static NtStatus FveSecurebootConfigChange = static_cast<NtStatus>(0xC021003AUL);
    constexpr static NtStatus FveDeviceLockedout = static_cast<NtStatus>(0xC021003BUL);
    constexpr static NtStatus FveVolumeExtendPreventsEowDecrypt = static_cast<NtStatus>(0xC021003CUL);
    constexpr static NtStatus FveNotDeVolume = static_cast<NtStatus>(0xC021003DUL);
    constexpr static NtStatus FveProtectionDisabled = static_cast<NtStatus>(0xC021003EUL);
    constexpr static NtStatus FveProtectionCannotBeDisabled = static_cast<NtStatus>(0xC021003FUL);
    constexpr static NtStatus FveOsvKsrNotAllowed = static_cast<NtStatus>(0xC0210040UL);
    constexpr static NtStatus FveEdriveBandEnumerationFailed = static_cast<NtStatus>(0xC0210041UL);
    constexpr static NtStatus FvePolicyOnRdvExclusionList = static_cast<NtStatus>(0xC0210042UL);
    constexpr static NtStatus FveDatasetFull = static_cast<NtStatus>(0xC0210043UL);
    constexpr static NtStatus FveMetadataFull = static_cast<NtStatus>(0xC0210044UL);
    constexpr static NtStatus FveSuspendProtectionNotAllowed = static_cast<NtStatus>(0xC0210045UL);
    constexpr static NtStatus FveDatumPartiallyInvalid = static_cast<NtStatus>(0xC0210046UL);
    constexpr static NtStatus FveDatasetTpmDatumsInconsistent = static_cast<NtStatus>(0xC0210047UL);
    constexpr static NtStatus FveSecureBootBindingsOutOfSync = static_cast<NtStatus>(0xC0210048UL);
    constexpr static NtStatus FveSecureBootBindingDataOutOfSync = static_cast<NtStatus>(0xC0210049UL);
    constexpr static NtStatus FveOrphanedTpmBindingDatum = static_cast<NtStatus>(0xC021004AUL);
    constexpr static NtStatus FveBadTpmDatumAssociation = static_cast<NtStatus>(0xC021004BUL);
    constexpr static NtStatus FveFinalTpmPcrValuesMatch = static_cast<NtStatus>(0xC021004CUL);
    constexpr static NtStatus FveMatchingPcrsTpmFailure = static_cast<NtStatus>(0xC021004DUL);
    constexpr static NtStatus FveGeneralTpmFailure = static_cast<NtStatus>(0xC021004EUL);
    constexpr static NtStatus FveTpmNonexistent = static_cast<NtStatus>(0xC021004FUL);
    constexpr static NtStatus FveNoPcrBootLockBoundary = static_cast<NtStatus>(0xC0210050UL);
    constexpr static NtStatus FvePcrBootLockBoundary = static_cast<NtStatus>(0xC0210051UL);
    constexpr static NtStatus FveFwUpdateTpmBindingsNotRefreshed = static_cast<NtStatus>(0xC0210052UL);
    constexpr static NtStatus FveInvalidTpmBindingConfiguration = static_cast<NtStatus>(0xC0210053UL);
    constexpr static NtStatus FveTooManyTpmBindings = static_cast<NtStatus>(0xC0210054UL);
    constexpr static NtStatus FveTpmBindingAssociationFailure = static_cast<NtStatus>(0xC0210055UL);
    constexpr static NtStatus FveOrphanedPcrDigestDatum = static_cast<NtStatus>(0xC0210056UL);
    constexpr static NtStatus FveHwAcceleratedEncryptionNotAllowed = static_cast<NtStatus>(0xC0210057UL);
    constexpr static NtStatus FveNoMatchingTpmBindings = static_cast<NtStatus>(0xC0210058UL);
    constexpr static NtStatus FveTpmpv2UsedFailure = static_cast<NtStatus>(0xC0210059UL);
    constexpr static NtStatus FveNoTpmBindings = static_cast<NtStatus>(0xC021005AUL);
    constexpr static NtStatus FveFwUpdatePcrsBlock = static_cast<NtStatus>(0xC021005CUL);
    constexpr static NtStatus FveFwUpdatePcrsNotExcluded = static_cast<NtStatus>(0xC021005DUL);
    constexpr static NtStatus FveFailedToUnwrapHwWrappedKey = static_cast<NtStatus>(0xC021005EUL);
    constexpr static NtStatus FveHardwareCryptoAcceleratorNotFipsCompliant = static_cast<NtStatus>(0xC021005FUL);
    constexpr static NtStatus FveHardwareCryptoKeyManagerNotFipsCompliant = static_cast<NtStatus>(0xC0210060UL);
    constexpr static NtStatus FveTpmPcrsDoNotMatchLog = static_cast<NtStatus>(0xC0210061UL);
    constexpr static NtStatus FwpCalloutNotFound = static_cast<NtStatus>(0xC0220001UL);
    constexpr static NtStatus FwpConditionNotFound = static_cast<NtStatus>(0xC0220002UL);
    constexpr static NtStatus FwpFilterNotFound = static_cast<NtStatus>(0xC0220003UL);
    constexpr static NtStatus FwpLayerNotFound = static_cast<NtStatus>(0xC0220004UL);
    constexpr static NtStatus FwpProviderNotFound = static_cast<NtStatus>(0xC0220005UL);
    constexpr static NtStatus FwpProviderContextNotFound = static_cast<NtStatus>(0xC0220006UL);
    constexpr static NtStatus FwpSublayerNotFound = static_cast<NtStatus>(0xC0220007UL);
    constexpr static NtStatus FwpNotFound = static_cast<NtStatus>(0xC0220008UL);
    constexpr static NtStatus FwpAlreadyExists = static_cast<NtStatus>(0xC0220009UL);
    constexpr static NtStatus FwpInUse = static_cast<NtStatus>(0xC022000AUL);
    constexpr static NtStatus FwpDynamicSessionInProgress = static_cast<NtStatus>(0xC022000BUL);
    constexpr static NtStatus FwpWrongSession = static_cast<NtStatus>(0xC022000CUL);
    constexpr static NtStatus FwpNoTxnInProgress = static_cast<NtStatus>(0xC022000DUL);
    constexpr static NtStatus FwpTxnInProgress = static_cast<NtStatus>(0xC022000EUL);
    constexpr static NtStatus FwpTxnAborted = static_cast<NtStatus>(0xC022000FUL);
    constexpr static NtStatus FwpSessionAborted = static_cast<NtStatus>(0xC0220010UL);
    constexpr static NtStatus FwpIncompatibleTxn = static_cast<NtStatus>(0xC0220011UL);
    constexpr static NtStatus FwpTimeout = static_cast<NtStatus>(0xC0220012UL);
    constexpr static NtStatus FwpNetEventsDisabled = static_cast<NtStatus>(0xC0220013UL);
    constexpr static NtStatus FwpIncompatibleLayer = static_cast<NtStatus>(0xC0220014UL);
    constexpr static NtStatus FwpKmClientsOnly = static_cast<NtStatus>(0xC0220015UL);
    constexpr static NtStatus FwpLifetimeMismatch = static_cast<NtStatus>(0xC0220016UL);
    constexpr static NtStatus FwpBuiltinObject = static_cast<NtStatus>(0xC0220017UL);
    constexpr static NtStatus FwpTooManyCallouts = static_cast<NtStatus>(0xC0220018UL);
    constexpr static NtStatus FwpNotificationDropped = static_cast<NtStatus>(0xC0220019UL);
    constexpr static NtStatus FwpTrafficMismatch = static_cast<NtStatus>(0xC022001AUL);
    constexpr static NtStatus FwpIncompatibleSaState = static_cast<NtStatus>(0xC022001BUL);
    constexpr static NtStatus FwpNullPointer = static_cast<NtStatus>(0xC022001CUL);
    constexpr static NtStatus FwpInvalidEnumerator = static_cast<NtStatus>(0xC022001DUL);
    constexpr static NtStatus FwpInvalidFlags = static_cast<NtStatus>(0xC022001EUL);
    constexpr static NtStatus FwpInvalidNetMask = static_cast<NtStatus>(0xC022001FUL);
    constexpr static NtStatus FwpInvalidRange = static_cast<NtStatus>(0xC0220020UL);
    constexpr static NtStatus FwpInvalidInterval = static_cast<NtStatus>(0xC0220021UL);
    constexpr static NtStatus FwpZeroLengthArray = static_cast<NtStatus>(0xC0220022UL);
    constexpr static NtStatus FwpNullDisplayName = static_cast<NtStatus>(0xC0220023UL);
    constexpr static NtStatus FwpInvalidActionType = static_cast<NtStatus>(0xC0220024UL);
    constexpr static NtStatus FwpInvalidWeight = static_cast<NtStatus>(0xC0220025UL);
    constexpr static NtStatus FwpMatchTypeMismatch = static_cast<NtStatus>(0xC0220026UL);
    constexpr static NtStatus FwpTypeMismatch = static_cast<NtStatus>(0xC0220027UL);
    constexpr static NtStatus FwpOutOfBounds = static_cast<NtStatus>(0xC0220028UL);
    constexpr static NtStatus FwpReserved = static_cast<NtStatus>(0xC0220029UL);
    constexpr static NtStatus FwpDuplicateCondition = static_cast<NtStatus>(0xC022002AUL);
    constexpr static NtStatus FwpDuplicateKeymod = static_cast<NtStatus>(0xC022002BUL);
    constexpr static NtStatus FwpActionIncompatibleWithLayer = static_cast<NtStatus>(0xC022002CUL);
    constexpr static NtStatus FwpActionIncompatibleWithSublayer = static_cast<NtStatus>(0xC022002DUL);
    constexpr static NtStatus FwpContextIncompatibleWithLayer = static_cast<NtStatus>(0xC022002EUL);
    constexpr static NtStatus FwpContextIncompatibleWithCallout = static_cast<NtStatus>(0xC022002FUL);
    constexpr static NtStatus FwpIncompatibleAuthMethod = static_cast<NtStatus>(0xC0220030UL);
    constexpr static NtStatus FwpIncompatibleDhGroup = static_cast<NtStatus>(0xC0220031UL);
    constexpr static NtStatus FwpEmNotSupported = static_cast<NtStatus>(0xC0220032UL);
    constexpr static NtStatus FwpNeverMatch = static_cast<NtStatus>(0xC0220033UL);
    constexpr static NtStatus FwpProviderContextMismatch = static_cast<NtStatus>(0xC0220034UL);
    constexpr static NtStatus FwpInvalidParameter = static_cast<NtStatus>(0xC0220035UL);
    constexpr static NtStatus FwpTooManySublayers = static_cast<NtStatus>(0xC0220036UL);
    constexpr static NtStatus FwpCalloutNotificationFailed = static_cast<NtStatus>(0xC0220037UL);
    constexpr static NtStatus FwpInvalidAuthTransform = static_cast<NtStatus>(0xC0220038UL);
    constexpr static NtStatus FwpInvalidCipherTransform = static_cast<NtStatus>(0xC0220039UL);
    constexpr static NtStatus FwpIncompatibleCipherTransform = static_cast<NtStatus>(0xC022003AUL);
    constexpr static NtStatus FwpInvalidTransformCombination = static_cast<NtStatus>(0xC022003BUL);
    constexpr static NtStatus FwpDuplicateAuthMethod = static_cast<NtStatus>(0xC022003CUL);
    constexpr static NtStatus FwpInvalidTunnelEndpoint = static_cast<NtStatus>(0xC022003DUL);
    constexpr static NtStatus FwpL2DriverNotReady = static_cast<NtStatus>(0xC022003EUL);
    constexpr static NtStatus FwpKeyDictatorAlreadyRegistered = static_cast<NtStatus>(0xC022003FUL);
    constexpr static NtStatus FwpKeyDictationInvalidKeyingMaterial = static_cast<NtStatus>(0xC0220040UL);
    constexpr static NtStatus FwpConnectionsDisabled = static_cast<NtStatus>(0xC0220041UL);
    constexpr static NtStatus FwpInvalidDnsName = static_cast<NtStatus>(0xC0220042UL);
    constexpr static NtStatus FwpStillOn = static_cast<NtStatus>(0xC0220043UL);
    constexpr static NtStatus FwpIkeextNotRunning = static_cast<NtStatus>(0xC0220044UL);
    constexpr static NtStatus FwpTcpipNotReady = static_cast<NtStatus>(0xC0220100UL);
    constexpr static NtStatus FwpInjectHandleClosing = static_cast<NtStatus>(0xC0220101UL);
    constexpr static NtStatus FwpInjectHandleStale = static_cast<NtStatus>(0xC0220102UL);
    constexpr static NtStatus FwpCannotPend = static_cast<NtStatus>(0xC0220103UL);
    constexpr static NtStatus FwpDropNoicmp = static_cast<NtStatus>(0xC0220104UL);
    constexpr static NtStatus NdisClosing = static_cast<NtStatus>(0xC0230002UL);
    constexpr static NtStatus NdisBadVersion = static_cast<NtStatus>(0xC0230004UL);
    constexpr static NtStatus NdisBadCharacteristics = static_cast<NtStatus>(0xC0230005UL);
    constexpr static NtStatus NdisAdapterNotFound = static_cast<NtStatus>(0xC0230006UL);
    constexpr static NtStatus NdisOpenFailed = static_cast<NtStatus>(0xC0230007UL);
    constexpr static NtStatus NdisDeviceFailed = static_cast<NtStatus>(0xC0230008UL);
    constexpr static NtStatus NdisMulticastFull = static_cast<NtStatus>(0xC0230009UL);
    constexpr static NtStatus NdisMulticastExists = static_cast<NtStatus>(0xC023000AUL);
    constexpr static NtStatus NdisMulticastNotFound = static_cast<NtStatus>(0xC023000BUL);
    constexpr static NtStatus NdisRequestAborted = static_cast<NtStatus>(0xC023000CUL);
    constexpr static NtStatus NdisResetInProgress = static_cast<NtStatus>(0xC023000DUL);
    constexpr static NtStatus NdisNotSupported = static_cast<NtStatus>(0xC02300BBUL);
    constexpr static NtStatus NdisInvalidPacket = static_cast<NtStatus>(0xC023000FUL);
    constexpr static NtStatus NdisAdapterNotReady = static_cast<NtStatus>(0xC0230011UL);
    constexpr static NtStatus NdisInvalidLength = static_cast<NtStatus>(0xC0230014UL);
    constexpr static NtStatus NdisInvalidData = static_cast<NtStatus>(0xC0230015UL);
    constexpr static NtStatus NdisBufferTooShort = static_cast<NtStatus>(0xC0230016UL);
    constexpr static NtStatus NdisInvalidOid = static_cast<NtStatus>(0xC0230017UL);
    constexpr static NtStatus NdisAdapterRemoved = static_cast<NtStatus>(0xC0230018UL);
    constexpr static NtStatus NdisUnsupportedMedia = static_cast<NtStatus>(0xC0230019UL);
    constexpr static NtStatus NdisGroupAddressInUse = static_cast<NtStatus>(0xC023001AUL);
    constexpr static NtStatus NdisFileNotFound = static_cast<NtStatus>(0xC023001BUL);
    constexpr static NtStatus NdisErrorReadingFile = static_cast<NtStatus>(0xC023001CUL);
    constexpr static NtStatus NdisAlreadyMapped = static_cast<NtStatus>(0xC023001DUL);
    constexpr static NtStatus NdisResourceConflict = static_cast<NtStatus>(0xC023001EUL);
    constexpr static NtStatus NdisMediaDisconnected = static_cast<NtStatus>(0xC023001FUL);
    constexpr static NtStatus NdisInvalidAddress = static_cast<NtStatus>(0xC0230022UL);
    constexpr static NtStatus NdisInvalidDeviceRequest = static_cast<NtStatus>(0xC0230010UL);
    constexpr static NtStatus NdisPaused = static_cast<NtStatus>(0xC023002AUL);
    constexpr static NtStatus NdisInterfaceNotFound = static_cast<NtStatus>(0xC023002BUL);
    constexpr static NtStatus NdisUnsupportedRevision = static_cast<NtStatus>(0xC023002CUL);
    constexpr static NtStatus NdisInvalidPort = static_cast<NtStatus>(0xC023002DUL);
    constexpr static NtStatus NdisInvalidPortState = static_cast<NtStatus>(0xC023002EUL);
    constexpr static NtStatus NdisLowPowerState = static_cast<NtStatus>(0xC023002FUL);
    constexpr static NtStatus NdisReinitRequired = static_cast<NtStatus>(0xC0230030UL);
    constexpr static NtStatus NdisNoQueues = static_cast<NtStatus>(0xC0230031UL);
    constexpr static NtStatus NdisDot11AutoConfigEnabled = static_cast<NtStatus>(0xC0232000UL);
    constexpr static NtStatus NdisDot11MediaInUse = static_cast<NtStatus>(0xC0232001UL);
    constexpr static NtStatus NdisDot11PowerStateInvalid = static_cast<NtStatus>(0xC0232002UL);
    constexpr static NtStatus NdisPmWolPatternListFull = static_cast<NtStatus>(0xC0232003UL);
    constexpr static NtStatus NdisPmProtocolOffloadListFull = static_cast<NtStatus>(0xC0232004UL);
    constexpr static NtStatus NdisDot11ApChannelCurrentlyNotAvailable = static_cast<NtStatus>(0xC0232005UL);
    constexpr static NtStatus NdisDot11ApBandCurrentlyNotAvailable = static_cast<NtStatus>(0xC0232006UL);
    constexpr static NtStatus NdisDot11ApChannelNotAllowed = static_cast<NtStatus>(0xC0232007UL);
    constexpr static NtStatus NdisDot11ApBandNotAllowed = static_cast<NtStatus>(0xC0232008UL);
    constexpr static NtStatus NdisDot11ApRadioRestriction = static_cast<NtStatus>(0xC0232009UL);
    constexpr static NtStatus NdisIndicationRequired = static_cast<NtStatus>(0x40230001UL);
    constexpr static NtStatus NdisOffloadPolicy = static_cast<NtStatus>(0xC023100FUL);
    constexpr static NtStatus NdisOffloadConnectionRejected = static_cast<NtStatus>(0xC0231012UL);
    constexpr static NtStatus NdisOffloadPathRejected = static_cast<NtStatus>(0xC0231013UL);
    constexpr static NtStatus TpmErrorMask = static_cast<NtStatus>(0xC0290000UL);
    constexpr static NtStatus TpmAuthfail = static_cast<NtStatus>(0xC0290001UL);
    constexpr static NtStatus TpmBadindex = static_cast<NtStatus>(0xC0290002UL);
    constexpr static NtStatus TpmBadParameter = static_cast<NtStatus>(0xC0290003UL);
    constexpr static NtStatus TpmAuditfailure = static_cast<NtStatus>(0xC0290004UL);
    constexpr static NtStatus TpmClearDisabled = static_cast<NtStatus>(0xC0290005UL);
    constexpr static NtStatus TpmDeactivated = static_cast<NtStatus>(0xC0290006UL);
    constexpr static NtStatus TpmDisabled = static_cast<NtStatus>(0xC0290007UL);
    constexpr static NtStatus TpmDisabledCmd = static_cast<NtStatus>(0xC0290008UL);
    constexpr static NtStatus TpmFail = static_cast<NtStatus>(0xC0290009UL);
    constexpr static NtStatus TpmBadOrdinal = static_cast<NtStatus>(0xC029000AUL);
    constexpr static NtStatus TpmInstallDisabled = static_cast<NtStatus>(0xC029000BUL);
    constexpr static NtStatus TpmInvalidKeyhandle = static_cast<NtStatus>(0xC029000CUL);
    constexpr static NtStatus TpmKeynotfound = static_cast<NtStatus>(0xC029000DUL);
    constexpr static NtStatus TpmInappropriateEnc = static_cast<NtStatus>(0xC029000EUL);
    constexpr static NtStatus TpmMigratefail = static_cast<NtStatus>(0xC029000FUL);
    constexpr static NtStatus TpmInvalidPcrInfo = static_cast<NtStatus>(0xC0290010UL);
    constexpr static NtStatus TpmNospace = static_cast<NtStatus>(0xC0290011UL);
    constexpr static NtStatus TpmNosrk = static_cast<NtStatus>(0xC0290012UL);
    constexpr static NtStatus TpmNotsealedBlob = static_cast<NtStatus>(0xC0290013UL);
    constexpr static NtStatus TpmOwnerSet = static_cast<NtStatus>(0xC0290014UL);
    constexpr static NtStatus TpmResources = static_cast<NtStatus>(0xC0290015UL);
    constexpr static NtStatus TpmShortrandom = static_cast<NtStatus>(0xC0290016UL);
    constexpr static NtStatus TpmSize = static_cast<NtStatus>(0xC0290017UL);
    constexpr static NtStatus TpmWrongpcrval = static_cast<NtStatus>(0xC0290018UL);
    constexpr static NtStatus TpmBadParamSize = static_cast<NtStatus>(0xC0290019UL);
    constexpr static NtStatus TpmShaThread = static_cast<NtStatus>(0xC029001AUL);
    constexpr static NtStatus TpmShaError = static_cast<NtStatus>(0xC029001BUL);
    constexpr static NtStatus TpmFailedselftest = static_cast<NtStatus>(0xC029001CUL);
    constexpr static NtStatus TpmAuth2fail = static_cast<NtStatus>(0xC029001DUL);
    constexpr static NtStatus TpmBadtag = static_cast<NtStatus>(0xC029001EUL);
    constexpr static NtStatus TpmIoerror = static_cast<NtStatus>(0xC029001FUL);
    constexpr static NtStatus TpmEncryptError = static_cast<NtStatus>(0xC0290020UL);
    constexpr static NtStatus TpmDecryptError = static_cast<NtStatus>(0xC0290021UL);
    constexpr static NtStatus TpmInvalidAuthhandle = static_cast<NtStatus>(0xC0290022UL);
    constexpr static NtStatus TpmNoEndorsement = static_cast<NtStatus>(0xC0290023UL);
    constexpr static NtStatus TpmInvalidKeyusage = static_cast<NtStatus>(0xC0290024UL);
    constexpr static NtStatus TpmWrongEntitytype = static_cast<NtStatus>(0xC0290025UL);
    constexpr static NtStatus TpmInvalidPostinit = static_cast<NtStatus>(0xC0290026UL);
    constexpr static NtStatus TpmInappropriateSig = static_cast<NtStatus>(0xC0290027UL);
    constexpr static NtStatus TpmBadKeyProperty = static_cast<NtStatus>(0xC0290028UL);
    constexpr static NtStatus TpmBadMigration = static_cast<NtStatus>(0xC0290029UL);
    constexpr static NtStatus TpmBadScheme = static_cast<NtStatus>(0xC029002AUL);
    constexpr static NtStatus TpmBadDatasize = static_cast<NtStatus>(0xC029002BUL);
    constexpr static NtStatus TpmBadMode = static_cast<NtStatus>(0xC029002CUL);
    constexpr static NtStatus TpmBadPresence = static_cast<NtStatus>(0xC029002DUL);
    constexpr static NtStatus TpmBadVersion = static_cast<NtStatus>(0xC029002EUL);
    constexpr static NtStatus TpmNoWrapTransport = static_cast<NtStatus>(0xC029002FUL);
    constexpr static NtStatus TpmAuditfailUnsuccessful = static_cast<NtStatus>(0xC0290030UL);
    constexpr static NtStatus TpmAuditfailSuccessful = static_cast<NtStatus>(0xC0290031UL);
    constexpr static NtStatus TpmNotresetable = static_cast<NtStatus>(0xC0290032UL);
    constexpr static NtStatus TpmNotlocal = static_cast<NtStatus>(0xC0290033UL);
    constexpr static NtStatus TpmBadType = static_cast<NtStatus>(0xC0290034UL);
    constexpr static NtStatus TpmInvalidResource = static_cast<NtStatus>(0xC0290035UL);
    constexpr static NtStatus TpmNotfips = static_cast<NtStatus>(0xC0290036UL);
    constexpr static NtStatus TpmInvalidFamily = static_cast<NtStatus>(0xC0290037UL);
    constexpr static NtStatus TpmNoNvPermission = static_cast<NtStatus>(0xC0290038UL);
    constexpr static NtStatus TpmRequiresSign = static_cast<NtStatus>(0xC0290039UL);
    constexpr static NtStatus TpmKeyNotsupported = static_cast<NtStatus>(0xC029003AUL);
    constexpr static NtStatus TpmAuthConflict = static_cast<NtStatus>(0xC029003BUL);
    constexpr static NtStatus TpmAreaLocked = static_cast<NtStatus>(0xC029003CUL);
    constexpr static NtStatus TpmBadLocality = static_cast<NtStatus>(0xC029003DUL);
    constexpr static NtStatus TpmReadOnly = static_cast<NtStatus>(0xC029003EUL);
    constexpr static NtStatus TpmPerNowrite = static_cast<NtStatus>(0xC029003FUL);
    constexpr static NtStatus TpmFamilycount = static_cast<NtStatus>(0xC0290040UL);
    constexpr static NtStatus TpmWriteLocked = static_cast<NtStatus>(0xC0290041UL);
    constexpr static NtStatus TpmBadAttributes = static_cast<NtStatus>(0xC0290042UL);
    constexpr static NtStatus TpmInvalidStructure = static_cast<NtStatus>(0xC0290043UL);
    constexpr static NtStatus TpmKeyOwnerControl = static_cast<NtStatus>(0xC0290044UL);
    constexpr static NtStatus TpmBadCounter = static_cast<NtStatus>(0xC0290045UL);
    constexpr static NtStatus TpmNotFullwrite = static_cast<NtStatus>(0xC0290046UL);
    constexpr static NtStatus TpmContextGap = static_cast<NtStatus>(0xC0290047UL);
    constexpr static NtStatus TpmMaxnvwrites = static_cast<NtStatus>(0xC0290048UL);
    constexpr static NtStatus TpmNooperator = static_cast<NtStatus>(0xC0290049UL);
    constexpr static NtStatus TpmResourcemissing = static_cast<NtStatus>(0xC029004AUL);
    constexpr static NtStatus TpmDelegateLock = static_cast<NtStatus>(0xC029004BUL);
    constexpr static NtStatus TpmDelegateFamily = static_cast<NtStatus>(0xC029004CUL);
    constexpr static NtStatus TpmDelegateAdmin = static_cast<NtStatus>(0xC029004DUL);
    constexpr static NtStatus TpmTransportNotexclusive = static_cast<NtStatus>(0xC029004EUL);
    constexpr static NtStatus TpmOwnerControl = static_cast<NtStatus>(0xC029004FUL);
    constexpr static NtStatus TpmDaaResources = static_cast<NtStatus>(0xC0290050UL);
    constexpr static NtStatus TpmDaaInputData0 = static_cast<NtStatus>(0xC0290051UL);
    constexpr static NtStatus TpmDaaInputData1 = static_cast<NtStatus>(0xC0290052UL);
    constexpr static NtStatus TpmDaaIssuerSettings = static_cast<NtStatus>(0xC0290053UL);
    constexpr static NtStatus TpmDaaTpmSettings = static_cast<NtStatus>(0xC0290054UL);
    constexpr static NtStatus TpmDaaStage = static_cast<NtStatus>(0xC0290055UL);
    constexpr static NtStatus TpmDaaIssuerValidity = static_cast<NtStatus>(0xC0290056UL);
    constexpr static NtStatus TpmDaaWrongW = static_cast<NtStatus>(0xC0290057UL);
    constexpr static NtStatus TpmBadHandle = static_cast<NtStatus>(0xC0290058UL);
    constexpr static NtStatus TpmBadDelegate = static_cast<NtStatus>(0xC0290059UL);
    constexpr static NtStatus TpmBadcontext = static_cast<NtStatus>(0xC029005AUL);
    constexpr static NtStatus TpmToomanycontexts = static_cast<NtStatus>(0xC029005BUL);
    constexpr static NtStatus TpmMaTicketSignature = static_cast<NtStatus>(0xC029005CUL);
    constexpr static NtStatus TpmMaDestination = static_cast<NtStatus>(0xC029005DUL);
    constexpr static NtStatus TpmMaSource = static_cast<NtStatus>(0xC029005EUL);
    constexpr static NtStatus TpmMaAuthority = static_cast<NtStatus>(0xC029005FUL);
    constexpr static NtStatus TpmPermanentek = static_cast<NtStatus>(0xC0290061UL);
    constexpr static NtStatus TpmBadSignature = static_cast<NtStatus>(0xC0290062UL);
    constexpr static NtStatus TpmNocontextspace = static_cast<NtStatus>(0xC0290063UL);
    constexpr static NtStatus Tpm20EAsymmetric = static_cast<NtStatus>(0xC0290081UL);
    constexpr static NtStatus Tpm20EAttributes = static_cast<NtStatus>(0xC0290082UL);
    constexpr static NtStatus Tpm20EHash = static_cast<NtStatus>(0xC0290083UL);
    constexpr static NtStatus Tpm20EValue = static_cast<NtStatus>(0xC0290084UL);
    constexpr static NtStatus Tpm20EHierarchy = static_cast<NtStatus>(0xC0290085UL);
    constexpr static NtStatus Tpm20EKeySize = static_cast<NtStatus>(0xC0290087UL);
    constexpr static NtStatus Tpm20EMgf = static_cast<NtStatus>(0xC0290088UL);
    constexpr static NtStatus Tpm20EMode = static_cast<NtStatus>(0xC0290089UL);
    constexpr static NtStatus Tpm20EType = static_cast<NtStatus>(0xC029008AUL);
    constexpr static NtStatus Tpm20EHandle = static_cast<NtStatus>(0xC029008BUL);
    constexpr static NtStatus Tpm20EKdf = static_cast<NtStatus>(0xC029008CUL);
    constexpr static NtStatus Tpm20ERange = static_cast<NtStatus>(0xC029008DUL);
    constexpr static NtStatus Tpm20EAuthFail = static_cast<NtStatus>(0xC029008EUL);
    constexpr static NtStatus Tpm20ENonce = static_cast<NtStatus>(0xC029008FUL);
    constexpr static NtStatus Tpm20EPp = static_cast<NtStatus>(0xC0290090UL);
    constexpr static NtStatus Tpm20EScheme = static_cast<NtStatus>(0xC0290092UL);
    constexpr static NtStatus Tpm20ESize = static_cast<NtStatus>(0xC0290095UL);
    constexpr static NtStatus Tpm20ESymmetric = static_cast<NtStatus>(0xC0290096UL);
    constexpr static NtStatus Tpm20ETag = static_cast<NtStatus>(0xC0290097UL);
    constexpr static NtStatus Tpm20ESelector = static_cast<NtStatus>(0xC0290098UL);
    constexpr static NtStatus Tpm20EInsufficient = static_cast<NtStatus>(0xC029009AUL);
    constexpr static NtStatus Tpm20ESignature = static_cast<NtStatus>(0xC029009BUL);
    constexpr static NtStatus Tpm20EKey = static_cast<NtStatus>(0xC029009CUL);
    constexpr static NtStatus Tpm20EPolicyFail = static_cast<NtStatus>(0xC029009DUL);
    constexpr static NtStatus Tpm20EIntegrity = static_cast<NtStatus>(0xC029009FUL);
    constexpr static NtStatus Tpm20ETicket = static_cast<NtStatus>(0xC02900A0UL);
    constexpr static NtStatus Tpm20EReservedBits = static_cast<NtStatus>(0xC02900A1UL);
    constexpr static NtStatus Tpm20EBadAuth = static_cast<NtStatus>(0xC02900A2UL);
    constexpr static NtStatus Tpm20EExpired = static_cast<NtStatus>(0xC02900A3UL);
    constexpr static NtStatus Tpm20EPolicyCc = static_cast<NtStatus>(0xC02900A4UL);
    constexpr static NtStatus Tpm20EBinding = static_cast<NtStatus>(0xC02900A5UL);
    constexpr static NtStatus Tpm20ECurve = static_cast<NtStatus>(0xC02900A6UL);
    constexpr static NtStatus Tpm20EEccPoint = static_cast<NtStatus>(0xC02900A7UL);
    constexpr static NtStatus Tpm20EInitialize = static_cast<NtStatus>(0xC0290100UL);
    constexpr static NtStatus Tpm20EFailure = static_cast<NtStatus>(0xC0290101UL);
    constexpr static NtStatus Tpm20ESequence = static_cast<NtStatus>(0xC0290103UL);
    constexpr static NtStatus Tpm20EPrivate = static_cast<NtStatus>(0xC029010BUL);
    constexpr static NtStatus Tpm20EHmac = static_cast<NtStatus>(0xC0290119UL);
    constexpr static NtStatus Tpm20EDisabled = static_cast<NtStatus>(0xC0290120UL);
    constexpr static NtStatus Tpm20EExclusive = static_cast<NtStatus>(0xC0290121UL);
    constexpr static NtStatus Tpm20EEccCurve = static_cast<NtStatus>(0xC0290123UL);
    constexpr static NtStatus Tpm20EAuthType = static_cast<NtStatus>(0xC0290124UL);
    constexpr static NtStatus Tpm20EAuthMissing = static_cast<NtStatus>(0xC0290125UL);
    constexpr static NtStatus Tpm20EPolicy = static_cast<NtStatus>(0xC0290126UL);
    constexpr static NtStatus Tpm20EPcr = static_cast<NtStatus>(0xC0290127UL);
    constexpr static NtStatus Tpm20EPcrChanged = static_cast<NtStatus>(0xC0290128UL);
    constexpr static NtStatus Tpm20EUpgrade = static_cast<NtStatus>(0xC029012DUL);
    constexpr static NtStatus Tpm20ETooManyContexts = static_cast<NtStatus>(0xC029012EUL);
    constexpr static NtStatus Tpm20EAuthUnavailable = static_cast<NtStatus>(0xC029012FUL);
    constexpr static NtStatus Tpm20EReboot = static_cast<NtStatus>(0xC0290130UL);
    constexpr static NtStatus Tpm20EUnbalanced = static_cast<NtStatus>(0xC0290131UL);
    constexpr static NtStatus Tpm20ECommandSize = static_cast<NtStatus>(0xC0290142UL);
    constexpr static NtStatus Tpm20ECommandCode = static_cast<NtStatus>(0xC0290143UL);
    constexpr static NtStatus Tpm20EAuthsize = static_cast<NtStatus>(0xC0290144UL);
    constexpr static NtStatus Tpm20EAuthContext = static_cast<NtStatus>(0xC0290145UL);
    constexpr static NtStatus Tpm20ENvRange = static_cast<NtStatus>(0xC0290146UL);
    constexpr static NtStatus Tpm20ENvSize = static_cast<NtStatus>(0xC0290147UL);
    constexpr static NtStatus Tpm20ENvLocked = static_cast<NtStatus>(0xC0290148UL);
    constexpr static NtStatus Tpm20ENvAuthorization = static_cast<NtStatus>(0xC0290149UL);
    constexpr static NtStatus Tpm20ENvUninitialized = static_cast<NtStatus>(0xC029014AUL);
    constexpr static NtStatus Tpm20ENvSpace = static_cast<NtStatus>(0xC029014BUL);
    constexpr static NtStatus Tpm20ENvDefined = static_cast<NtStatus>(0xC029014CUL);
    constexpr static NtStatus Tpm20EBadContext = static_cast<NtStatus>(0xC0290150UL);
    constexpr static NtStatus Tpm20ECphash = static_cast<NtStatus>(0xC0290151UL);
    constexpr static NtStatus Tpm20EParent = static_cast<NtStatus>(0xC0290152UL);
    constexpr static NtStatus Tpm20ENeedsTest = static_cast<NtStatus>(0xC0290153UL);
    constexpr static NtStatus Tpm20ENoResult = static_cast<NtStatus>(0xC0290154UL);
    constexpr static NtStatus Tpm20ESensitive = static_cast<NtStatus>(0xC0290155UL);
    constexpr static NtStatus TpmCommandBlocked = static_cast<NtStatus>(0xC0290400UL);
    constexpr static NtStatus TpmInvalidHandle = static_cast<NtStatus>(0xC0290401UL);
    constexpr static NtStatus TpmDuplicateVhandle = static_cast<NtStatus>(0xC0290402UL);
    constexpr static NtStatus TpmEmbeddedCommandBlocked = static_cast<NtStatus>(0xC0290403UL);
    constexpr static NtStatus TpmEmbeddedCommandUnsupported = static_cast<NtStatus>(0xC0290404UL);
    constexpr static NtStatus TpmRetry = static_cast<NtStatus>(0xC0290800UL);
    constexpr static NtStatus TpmNeedsSelftest = static_cast<NtStatus>(0xC0290801UL);
    constexpr static NtStatus TpmDoingSelftest = static_cast<NtStatus>(0xC0290802UL);
    constexpr static NtStatus TpmDefendLockRunning = static_cast<NtStatus>(0xC0290803UL);
    constexpr static NtStatus TpmCommandCanceled = static_cast<NtStatus>(0xC0291001UL);
    constexpr static NtStatus TpmTooManyContexts = static_cast<NtStatus>(0xC0291002UL);
    constexpr static NtStatus TpmNotFound = static_cast<NtStatus>(0xC0291003UL);
    constexpr static NtStatus TpmAccessDenied = static_cast<NtStatus>(0xC0291004UL);
    constexpr static NtStatus TpmInsufficientBuffer = static_cast<NtStatus>(0xC0291005UL);
    constexpr static NtStatus TpmPpiFunctionUnsupported = static_cast<NtStatus>(0xC0291006UL);
    constexpr static NtStatus TpmInExclusiveMode = static_cast<NtStatus>(0xC0291007UL);
    constexpr static NtStatus TpmRebootRequired = static_cast<NtStatus>(0xC0291008UL);
    constexpr static NtStatus PcpErrorMask = static_cast<NtStatus>(0xC0292000UL);
    constexpr static NtStatus PcpDeviceNotReady = static_cast<NtStatus>(0xC0292001UL);
    constexpr static NtStatus PcpInvalidHandle = static_cast<NtStatus>(0xC0292002UL);
    constexpr static NtStatus PcpInvalidParameter = static_cast<NtStatus>(0xC0292003UL);
    constexpr static NtStatus PcpFlagNotSupported = static_cast<NtStatus>(0xC0292004UL);
    constexpr static NtStatus PcpNotSupported = static_cast<NtStatus>(0xC0292005UL);
    constexpr static NtStatus PcpBufferTooSmall = static_cast<NtStatus>(0xC0292006UL);
    constexpr static NtStatus PcpInternalError = static_cast<NtStatus>(0xC0292007UL);
    constexpr static NtStatus PcpAuthenticationFailed = static_cast<NtStatus>(0xC0292008UL);
    constexpr static NtStatus PcpAuthenticationIgnored = static_cast<NtStatus>(0xC0292009UL);
    constexpr static NtStatus PcpPolicyNotFound = static_cast<NtStatus>(0xC029200AUL);
    constexpr static NtStatus PcpProfileNotFound = static_cast<NtStatus>(0xC029200BUL);
    constexpr static NtStatus PcpValidationFailed = static_cast<NtStatus>(0xC029200CUL);
    constexpr static NtStatus PcpDeviceNotFound = static_cast<NtStatus>(0xC029200DUL);
    constexpr static NtStatus PcpWrongParent = static_cast<NtStatus>(0xC029200EUL);
    constexpr static NtStatus PcpKeyNotLoaded = static_cast<NtStatus>(0xC029200FUL);
    constexpr static NtStatus PcpNoKeyCertification = static_cast<NtStatus>(0xC0292010UL);
    constexpr static NtStatus PcpKeyNotFinalized = static_cast<NtStatus>(0xC0292011UL);
    constexpr static NtStatus PcpAttestationChallengeNotSet = static_cast<NtStatus>(0xC0292012UL);
    constexpr static NtStatus PcpNotPcrBound = static_cast<NtStatus>(0xC0292013UL);
    constexpr static NtStatus PcpKeyAlreadyFinalized = static_cast<NtStatus>(0xC0292014UL);
    constexpr static NtStatus PcpKeyUsagePolicyNotSupported = static_cast<NtStatus>(0xC0292015UL);
    constexpr static NtStatus PcpKeyUsagePolicyInvalid = static_cast<NtStatus>(0xC0292016UL);
    constexpr static NtStatus PcpSoftKeyError = static_cast<NtStatus>(0xC0292017UL);
    constexpr static NtStatus PcpKeyNotAuthenticated = static_cast<NtStatus>(0xC0292018UL);
    constexpr static NtStatus PcpKeyNotAik = static_cast<NtStatus>(0xC0292019UL);
    constexpr static NtStatus PcpKeyNotSigningKey = static_cast<NtStatus>(0xC029201AUL);
    constexpr static NtStatus PcpLockedOut = static_cast<NtStatus>(0xC029201BUL);
    constexpr static NtStatus PcpClaimTypeNotSupported = static_cast<NtStatus>(0xC029201CUL);
    constexpr static NtStatus PcpTpmVersionNotSupported = static_cast<NtStatus>(0xC029201DUL);
    constexpr static NtStatus PcpBufferLengthMismatch = static_cast<NtStatus>(0xC029201EUL);
    constexpr static NtStatus PcpIfxRsaKeyCreationBlocked = static_cast<NtStatus>(0xC029201FUL);
    constexpr static NtStatus PcpTicketMissing = static_cast<NtStatus>(0xC0292020UL);
    constexpr static NtStatus PcpRawPolicyNotSupported = static_cast<NtStatus>(0xC0292021UL);
    constexpr static NtStatus PcpKeyHandleInvalidated = static_cast<NtStatus>(0xC0292022UL);
    constexpr static NtStatus PcpUnsupportedPssSalt = static_cast<NtStatus>(0x40292023UL);
    constexpr static NtStatus RtpmContextContinue = static_cast<NtStatus>(0x00293000UL);
    constexpr static NtStatus RtpmContextComplete = static_cast<NtStatus>(0x00293001UL);
    constexpr static NtStatus RtpmNoResult = static_cast<NtStatus>(0xC0293002UL);
    constexpr static NtStatus RtpmPcrReadIncomplete = static_cast<NtStatus>(0xC0293003UL);
    constexpr static NtStatus RtpmInvalidContext = static_cast<NtStatus>(0xC0293004UL);
    constexpr static NtStatus RtpmUnsupportedCmd = static_cast<NtStatus>(0xC0293005UL);
    constexpr static NtStatus TpmZeroExhaustEnabled = static_cast<NtStatus>(0xC0294000UL);
    constexpr static NtStatus DrtmEnvironmentUnsafe = static_cast<NtStatus>(0xC0295000UL);
    constexpr static NtStatus DrtmNoDirectAuthForCurrentMle = static_cast<NtStatus>(0xC0295001UL);
    constexpr static NtStatus HvInvalidHypercallCode = static_cast<NtStatus>(0xC0350002UL);
    constexpr static NtStatus HvInvalidHypercallInput = static_cast<NtStatus>(0xC0350003UL);
    constexpr static NtStatus HvInvalidAlignment = static_cast<NtStatus>(0xC0350004UL);
    constexpr static NtStatus HvInvalidParameter = static_cast<NtStatus>(0xC0350005UL);
    constexpr static NtStatus HvAccessDenied = static_cast<NtStatus>(0xC0350006UL);
    constexpr static NtStatus HvInvalidPartitionState = static_cast<NtStatus>(0xC0350007UL);
    constexpr static NtStatus HvOperationDenied = static_cast<NtStatus>(0xC0350008UL);
    constexpr static NtStatus HvUnknownProperty = static_cast<NtStatus>(0xC0350009UL);
    constexpr static NtStatus HvPropertyValueOutOfRange = static_cast<NtStatus>(0xC035000AUL);
    constexpr static NtStatus HvInsufficientMemory = static_cast<NtStatus>(0xC035000BUL);
    constexpr static NtStatus HvPartitionTooDeep = static_cast<NtStatus>(0xC035000CUL);
    constexpr static NtStatus HvInvalidPartitionId = static_cast<NtStatus>(0xC035000DUL);
    constexpr static NtStatus HvInvalidVpIndex = static_cast<NtStatus>(0xC035000EUL);
    constexpr static NtStatus HvInvalidPortId = static_cast<NtStatus>(0xC0350011UL);
    constexpr static NtStatus HvInvalidConnectionId = static_cast<NtStatus>(0xC0350012UL);
    constexpr static NtStatus HvInsufficientBuffers = static_cast<NtStatus>(0xC0350013UL);
    constexpr static NtStatus HvNotAcknowledged = static_cast<NtStatus>(0xC0350014UL);
    constexpr static NtStatus HvInvalidVpState = static_cast<NtStatus>(0xC0350015UL);
    constexpr static NtStatus HvAcknowledged = static_cast<NtStatus>(0xC0350016UL);
    constexpr static NtStatus HvInvalidSaveRestoreState = static_cast<NtStatus>(0xC0350017UL);
    constexpr static NtStatus HvInvalidSynicState = static_cast<NtStatus>(0xC0350018UL);
    constexpr static NtStatus HvObjectInUse = static_cast<NtStatus>(0xC0350019UL);
    constexpr static NtStatus HvInvalidProximityDomainInfo = static_cast<NtStatus>(0xC035001AUL);
    constexpr static NtStatus HvNoData = static_cast<NtStatus>(0xC035001BUL);
    constexpr static NtStatus HvInactive = static_cast<NtStatus>(0xC035001CUL);
    constexpr static NtStatus HvNoResources = static_cast<NtStatus>(0xC035001DUL);
    constexpr static NtStatus HvFeatureUnavailable = static_cast<NtStatus>(0xC035001EUL);
    constexpr static NtStatus HvInsufficientBuffer = static_cast<NtStatus>(0xC0350033UL);
    constexpr static NtStatus HvInsufficientDeviceDomains = static_cast<NtStatus>(0xC0350038UL);
    constexpr static NtStatus HvCpuidFeatureValidationError = static_cast<NtStatus>(0xC035003CUL);
    constexpr static NtStatus HvCpuidXsaveFeatureValidationError = static_cast<NtStatus>(0xC035003DUL);
    constexpr static NtStatus HvProcessorStartupTimeout = static_cast<NtStatus>(0xC035003EUL);
    constexpr static NtStatus HvSmxEnabled = static_cast<NtStatus>(0xC035003FUL);
    constexpr static NtStatus HvInvalidLpIndex = static_cast<NtStatus>(0xC0350041UL);
    constexpr static NtStatus HvInvalidRegisterValue = static_cast<NtStatus>(0xC0350050UL);
    constexpr static NtStatus HvInvalidVtlState = static_cast<NtStatus>(0xC0350051UL);
    constexpr static NtStatus HvNxNotDetected = static_cast<NtStatus>(0xC0350055UL);
    constexpr static NtStatus HvInvalidDeviceId = static_cast<NtStatus>(0xC0350057UL);
    constexpr static NtStatus HvInvalidDeviceState = static_cast<NtStatus>(0xC0350058UL);
    constexpr static NtStatus HvPendingPageRequests = static_cast<NtStatus>(0x00350059UL);
    constexpr static NtStatus HvPageRequestInvalid = static_cast<NtStatus>(0xC0350060UL);
    constexpr static NtStatus HvInvalidCpuGroupId = static_cast<NtStatus>(0xC035006FUL);
    constexpr static NtStatus HvInvalidCpuGroupState = static_cast<NtStatus>(0xC0350070UL);
    constexpr static NtStatus HvOperationFailed = static_cast<NtStatus>(0xC0350071UL);
    constexpr static NtStatus HvNotAllowedWithNestedVirtActive = static_cast<NtStatus>(0xC0350072UL);
    constexpr static NtStatus HvInsufficientRootMemory = static_cast<NtStatus>(0xC0350073UL);
    constexpr static NtStatus HvEventBufferAlreadyFreed = static_cast<NtStatus>(0xC0350074UL);
    constexpr static NtStatus HvInsufficientContiguousMemory = static_cast<NtStatus>(0xC0350075UL);
    constexpr static NtStatus HvDeviceNotInDomain = static_cast<NtStatus>(0xC0350076UL);
    constexpr static NtStatus HvNestedVmExit = static_cast<NtStatus>(0xC0350077UL);
    constexpr static NtStatus HvCallPending = static_cast<NtStatus>(0xC0350079UL);
    constexpr static NtStatus HvMsrAccessFailed = static_cast<NtStatus>(0xC0350080UL);
    constexpr static NtStatus HvInsufficientMemoryMirroring = static_cast<NtStatus>(0xC0350081UL);
    constexpr static NtStatus HvInsufficientContiguousMemoryMirroring = static_cast<NtStatus>(0xC0350082UL);
    constexpr static NtStatus HvInsufficientContiguousRootMemory = static_cast<NtStatus>(0xC0350083UL);
    constexpr static NtStatus HvInsufficientRootMemoryMirroring = static_cast<NtStatus>(0xC0350084UL);
    constexpr static NtStatus HvInsufficientContiguousRootMemoryMirroring = static_cast<NtStatus>(0xC0350085UL);
    constexpr static NtStatus HvVtlAlreadyEnabled = static_cast<NtStatus>(0xC0350086UL);
    constexpr static NtStatus HvSpdmRequest = static_cast<NtStatus>(0xC0350088UL);
    constexpr static NtStatus HvNotPresent = static_cast<NtStatus>(0xC0351000UL);
    constexpr static NtStatus VidDuplicateHandler = static_cast<NtStatus>(0xC0370001UL);
    constexpr static NtStatus VidTooManyHandlers = static_cast<NtStatus>(0xC0370002UL);
    constexpr static NtStatus VidQueueFull = static_cast<NtStatus>(0xC0370003UL);
    constexpr static NtStatus VidHandlerNotPresent = static_cast<NtStatus>(0xC0370004UL);
    constexpr static NtStatus VidInvalidObjectName = static_cast<NtStatus>(0xC0370005UL);
    constexpr static NtStatus VidPartitionNameTooLong = static_cast<NtStatus>(0xC0370006UL);
    constexpr static NtStatus VidMessageQueueNameTooLong = static_cast<NtStatus>(0xC0370007UL);
    constexpr static NtStatus VidPartitionAlreadyExists = static_cast<NtStatus>(0xC0370008UL);
    constexpr static NtStatus VidPartitionDoesNotExist = static_cast<NtStatus>(0xC0370009UL);
    constexpr static NtStatus VidPartitionNameNotFound = static_cast<NtStatus>(0xC037000AUL);
    constexpr static NtStatus VidMessageQueueAlreadyExists = static_cast<NtStatus>(0xC037000BUL);
    constexpr static NtStatus VidExceededMbpEntryMapLimit = static_cast<NtStatus>(0xC037000CUL);
    constexpr static NtStatus VidMbStillReferenced = static_cast<NtStatus>(0xC037000DUL);
    constexpr static NtStatus VidChildGpaPageSetCorrupted = static_cast<NtStatus>(0xC037000EUL);
    constexpr static NtStatus VidInvalidNumaSettings = static_cast<NtStatus>(0xC037000FUL);
    constexpr static NtStatus VidInvalidNumaNodeIndex = static_cast<NtStatus>(0xC0370010UL);
    constexpr static NtStatus VidNotificationQueueAlreadyAssociated = static_cast<NtStatus>(0xC0370011UL);
    constexpr static NtStatus VidInvalidMemoryBlockHandle = static_cast<NtStatus>(0xC0370012UL);
    constexpr static NtStatus VidPageRangeOverflow = static_cast<NtStatus>(0xC0370013UL);
    constexpr static NtStatus VidInvalidMessageQueueHandle = static_cast<NtStatus>(0xC0370014UL);
    constexpr static NtStatus VidInvalidGpaRangeHandle = static_cast<NtStatus>(0xC0370015UL);
    constexpr static NtStatus VidNoMemoryBlockNotificationQueue = static_cast<NtStatus>(0xC0370016UL);
    constexpr static NtStatus VidMemoryBlockLockCountExceeded = static_cast<NtStatus>(0xC0370017UL);
    constexpr static NtStatus VidInvalidPpmHandle = static_cast<NtStatus>(0xC0370018UL);
    constexpr static NtStatus VidMbpsAreLocked = static_cast<NtStatus>(0xC0370019UL);
    constexpr static NtStatus VidMessageQueueClosed = static_cast<NtStatus>(0xC037001AUL);
    constexpr static NtStatus VidVirtualProcessorLimitExceeded = static_cast<NtStatus>(0xC037001BUL);
    constexpr static NtStatus VidStopPending = static_cast<NtStatus>(0xC037001CUL);
    constexpr static NtStatus VidInvalidProcessorState = static_cast<NtStatus>(0xC037001DUL);
    constexpr static NtStatus VidExceededKmContextCountLimit = static_cast<NtStatus>(0xC037001EUL);
    constexpr static NtStatus VidKmInterfaceAlreadyInitialized = static_cast<NtStatus>(0xC037001FUL);
    constexpr static NtStatus VidMbPropertyAlreadySetReset = static_cast<NtStatus>(0xC0370020UL);
    constexpr static NtStatus VidMmioRangeDestroyed = static_cast<NtStatus>(0xC0370021UL);
    constexpr static NtStatus VidInvalidChildGpaPageSet = static_cast<NtStatus>(0xC0370022UL);
    constexpr static NtStatus VidReservePageSetIsBeingUsed = static_cast<NtStatus>(0xC0370023UL);
    constexpr static NtStatus VidReservePageSetTooSmall = static_cast<NtStatus>(0xC0370024UL);
    constexpr static NtStatus VidMbpAlreadyLockedUsingReservedPage = static_cast<NtStatus>(0xC0370025UL);
    constexpr static NtStatus VidMbpCountExceededLimit = static_cast<NtStatus>(0xC0370026UL);
    constexpr static NtStatus VidSavedStateCorrupt = static_cast<NtStatus>(0xC0370027UL);
    constexpr static NtStatus VidSavedStateUnrecognizedItem = static_cast<NtStatus>(0xC0370028UL);
    constexpr static NtStatus VidSavedStateIncompatible = static_cast<NtStatus>(0xC0370029UL);
    constexpr static NtStatus VidVtlAccessDenied = static_cast<NtStatus>(0xC037002AUL);
    constexpr static NtStatus VidInsufficientResourcesReserve = static_cast<NtStatus>(0xC037002BUL);
    constexpr static NtStatus VidInsufficientResourcesPhysicalBuffer = static_cast<NtStatus>(0xC037002CUL);
    constexpr static NtStatus VidInsufficientResourcesHvDeposit = static_cast<NtStatus>(0xC037002DUL);
    constexpr static NtStatus VidMemoryTypeNotSupported = static_cast<NtStatus>(0xC037002EUL);
    constexpr static NtStatus VidInsufficientResourcesWithdraw = static_cast<NtStatus>(0xC037002FUL);
    constexpr static NtStatus VidProcessAlreadySet = static_cast<NtStatus>(0xC0370030UL);
    constexpr static NtStatus DmOperationLimitExceeded = static_cast<NtStatus>(0xC0370600UL);
    constexpr static NtStatus VidRemoteNodeParentGpaPagesUsed = static_cast<NtStatus>(0x80370001UL);
    constexpr static NtStatus IpsecBadSpi = static_cast<NtStatus>(0xC0360001UL);
    constexpr static NtStatus IpsecSaLifetimeExpired = static_cast<NtStatus>(0xC0360002UL);
    constexpr static NtStatus IpsecWrongSa = static_cast<NtStatus>(0xC0360003UL);
    constexpr static NtStatus IpsecReplayCheckFailed = static_cast<NtStatus>(0xC0360004UL);
    constexpr static NtStatus IpsecInvalidPacket = static_cast<NtStatus>(0xC0360005UL);
    constexpr static NtStatus IpsecIntegrityCheckFailed = static_cast<NtStatus>(0xC0360006UL);
    constexpr static NtStatus IpsecClearTextDrop = static_cast<NtStatus>(0xC0360007UL);
    constexpr static NtStatus IpsecAuthFirewallDrop = static_cast<NtStatus>(0xC0360008UL);
    constexpr static NtStatus IpsecThrottleDrop = static_cast<NtStatus>(0xC0360009UL);
    constexpr static NtStatus IpsecDospBlock = static_cast<NtStatus>(0xC0368000UL);
    constexpr static NtStatus IpsecDospReceivedMulticast = static_cast<NtStatus>(0xC0368001UL);
    constexpr static NtStatus IpsecDospInvalidPacket = static_cast<NtStatus>(0xC0368002UL);
    constexpr static NtStatus IpsecDospStateLookupFailed = static_cast<NtStatus>(0xC0368003UL);
    constexpr static NtStatus IpsecDospMaxEntries = static_cast<NtStatus>(0xC0368004UL);
    constexpr static NtStatus IpsecDospKeymodNotAllowed = static_cast<NtStatus>(0xC0368005UL);
    constexpr static NtStatus IpsecDospMaxPerIpRatelimitQueues = static_cast<NtStatus>(0xC0368006UL);
    constexpr static NtStatus VolmgrIncompleteRegeneration = static_cast<NtStatus>(0x80380001UL);
    constexpr static NtStatus VolmgrIncompleteDiskMigration = static_cast<NtStatus>(0x80380002UL);
    constexpr static NtStatus VolmgrDatabaseFull = static_cast<NtStatus>(0xC0380001UL);
    constexpr static NtStatus VolmgrDiskConfigurationCorrupted = static_cast<NtStatus>(0xC0380002UL);
    constexpr static NtStatus VolmgrDiskConfigurationNotInSync = static_cast<NtStatus>(0xC0380003UL);
    constexpr static NtStatus VolmgrPackConfigUpdateFailed = static_cast<NtStatus>(0xC0380004UL);
    constexpr static NtStatus VolmgrDiskContainsNonSimpleVolume = static_cast<NtStatus>(0xC0380005UL);
    constexpr static NtStatus VolmgrDiskDuplicate = static_cast<NtStatus>(0xC0380006UL);
    constexpr static NtStatus VolmgrDiskDynamic = static_cast<NtStatus>(0xC0380007UL);
    constexpr static NtStatus VolmgrDiskIdInvalid = static_cast<NtStatus>(0xC0380008UL);
    constexpr static NtStatus VolmgrDiskInvalid = static_cast<NtStatus>(0xC0380009UL);
    constexpr static NtStatus VolmgrDiskLastVoter = static_cast<NtStatus>(0xC038000AUL);
    constexpr static NtStatus VolmgrDiskLayoutInvalid = static_cast<NtStatus>(0xC038000BUL);
    constexpr static NtStatus VolmgrDiskLayoutNonBasicBetweenBasicPartitions = static_cast<NtStatus>(0xC038000CUL);
    constexpr static NtStatus VolmgrDiskLayoutNotCylinderAligned = static_cast<NtStatus>(0xC038000DUL);
    constexpr static NtStatus VolmgrDiskLayoutPartitionsTooSmall = static_cast<NtStatus>(0xC038000EUL);
    constexpr static NtStatus VolmgrDiskLayoutPrimaryBetweenLogicalPartitions = static_cast<NtStatus>(0xC038000FUL);
    constexpr static NtStatus VolmgrDiskLayoutTooManyPartitions = static_cast<NtStatus>(0xC0380010UL);
    constexpr static NtStatus VolmgrDiskMissing = static_cast<NtStatus>(0xC0380011UL);
    constexpr static NtStatus VolmgrDiskNotEmpty = static_cast<NtStatus>(0xC0380012UL);
    constexpr static NtStatus VolmgrDiskNotEnoughSpace = static_cast<NtStatus>(0xC0380013UL);
    constexpr static NtStatus VolmgrDiskRevectoringFailed = static_cast<NtStatus>(0xC0380014UL);
    constexpr static NtStatus VolmgrDiskSectorSizeInvalid = static_cast<NtStatus>(0xC0380015UL);
    constexpr static NtStatus VolmgrDiskSetNotContained = static_cast<NtStatus>(0xC0380016UL);
    constexpr static NtStatus VolmgrDiskUsedByMultipleMembers = static_cast<NtStatus>(0xC0380017UL);
    constexpr static NtStatus VolmgrDiskUsedByMultiplePlexes = static_cast<NtStatus>(0xC0380018UL);
    constexpr static NtStatus VolmgrDynamicDiskNotSupported = static_cast<NtStatus>(0xC0380019UL);
    constexpr static NtStatus VolmgrExtentAlreadyUsed = static_cast<NtStatus>(0xC038001AUL);
    constexpr static NtStatus VolmgrExtentNotContiguous = static_cast<NtStatus>(0xC038001BUL);
    constexpr static NtStatus VolmgrExtentNotInPublicRegion = static_cast<NtStatus>(0xC038001CUL);
    constexpr static NtStatus VolmgrExtentNotSectorAligned = static_cast<NtStatus>(0xC038001DUL);
    constexpr static NtStatus VolmgrExtentOverlapsEbrPartition = static_cast<NtStatus>(0xC038001EUL);
    constexpr static NtStatus VolmgrExtentVolumeLengthsDoNotMatch = static_cast<NtStatus>(0xC038001FUL);
    constexpr static NtStatus VolmgrFaultTolerantNotSupported = static_cast<NtStatus>(0xC0380020UL);
    constexpr static NtStatus VolmgrInterleaveLengthInvalid = static_cast<NtStatus>(0xC0380021UL);
    constexpr static NtStatus VolmgrMaximumRegisteredUsers = static_cast<NtStatus>(0xC0380022UL);
    constexpr static NtStatus VolmgrMemberInSync = static_cast<NtStatus>(0xC0380023UL);
    constexpr static NtStatus VolmgrMemberIndexDuplicate = static_cast<NtStatus>(0xC0380024UL);
    constexpr static NtStatus VolmgrMemberIndexInvalid = static_cast<NtStatus>(0xC0380025UL);
    constexpr static NtStatus VolmgrMemberMissing = static_cast<NtStatus>(0xC0380026UL);
    constexpr static NtStatus VolmgrMemberNotDetached = static_cast<NtStatus>(0xC0380027UL);
    constexpr static NtStatus VolmgrMemberRegenerating = static_cast<NtStatus>(0xC0380028UL);
    constexpr static NtStatus VolmgrAllDisksFailed = static_cast<NtStatus>(0xC0380029UL);
    constexpr static NtStatus VolmgrNoRegisteredUsers = static_cast<NtStatus>(0xC038002AUL);
    constexpr static NtStatus VolmgrNoSuchUser = static_cast<NtStatus>(0xC038002BUL);
    constexpr static NtStatus VolmgrNotificationReset = static_cast<NtStatus>(0xC038002CUL);
    constexpr static NtStatus VolmgrNumberOfMembersInvalid = static_cast<NtStatus>(0xC038002DUL);
    constexpr static NtStatus VolmgrNumberOfPlexesInvalid = static_cast<NtStatus>(0xC038002EUL);
    constexpr static NtStatus VolmgrPackDuplicate = static_cast<NtStatus>(0xC038002FUL);
    constexpr static NtStatus VolmgrPackIdInvalid = static_cast<NtStatus>(0xC0380030UL);
    constexpr static NtStatus VolmgrPackInvalid = static_cast<NtStatus>(0xC0380031UL);
    constexpr static NtStatus VolmgrPackNameInvalid = static_cast<NtStatus>(0xC0380032UL);
    constexpr static NtStatus VolmgrPackOffline = static_cast<NtStatus>(0xC0380033UL);
    constexpr static NtStatus VolmgrPackHasQuorum = static_cast<NtStatus>(0xC0380034UL);
    constexpr static NtStatus VolmgrPackWithoutQuorum = static_cast<NtStatus>(0xC0380035UL);
    constexpr static NtStatus VolmgrPartitionStyleInvalid = static_cast<NtStatus>(0xC0380036UL);
    constexpr static NtStatus VolmgrPartitionUpdateFailed = static_cast<NtStatus>(0xC0380037UL);
    constexpr static NtStatus VolmgrPlexInSync = static_cast<NtStatus>(0xC0380038UL);
    constexpr static NtStatus VolmgrPlexIndexDuplicate = static_cast<NtStatus>(0xC0380039UL);
    constexpr static NtStatus VolmgrPlexIndexInvalid = static_cast<NtStatus>(0xC038003AUL);
    constexpr static NtStatus VolmgrPlexLastActive = static_cast<NtStatus>(0xC038003BUL);
    constexpr static NtStatus VolmgrPlexMissing = static_cast<NtStatus>(0xC038003CUL);
    constexpr static NtStatus VolmgrPlexRegenerating = static_cast<NtStatus>(0xC038003DUL);
    constexpr static NtStatus VolmgrPlexTypeInvalid = static_cast<NtStatus>(0xC038003EUL);
    constexpr static NtStatus VolmgrPlexNotRaid5 = static_cast<NtStatus>(0xC038003FUL);
    constexpr static NtStatus VolmgrPlexNotSimple = static_cast<NtStatus>(0xC0380040UL);
    constexpr static NtStatus VolmgrStructureSizeInvalid = static_cast<NtStatus>(0xC0380041UL);
    constexpr static NtStatus VolmgrTooManyNotificationRequests = static_cast<NtStatus>(0xC0380042UL);
    constexpr static NtStatus VolmgrTransactionInProgress = static_cast<NtStatus>(0xC0380043UL);
    constexpr static NtStatus VolmgrUnexpectedDiskLayoutChange = static_cast<NtStatus>(0xC0380044UL);
    constexpr static NtStatus VolmgrVolumeContainsMissingDisk = static_cast<NtStatus>(0xC0380045UL);
    constexpr static NtStatus VolmgrVolumeIdInvalid = static_cast<NtStatus>(0xC0380046UL);
    constexpr static NtStatus VolmgrVolumeLengthInvalid = static_cast<NtStatus>(0xC0380047UL);
    constexpr static NtStatus VolmgrVolumeLengthNotSectorSizeMultiple = static_cast<NtStatus>(0xC0380048UL);
    constexpr static NtStatus VolmgrVolumeNotMirrored = static_cast<NtStatus>(0xC0380049UL);
    constexpr static NtStatus VolmgrVolumeNotRetained = static_cast<NtStatus>(0xC038004AUL);
    constexpr static NtStatus VolmgrVolumeOffline = static_cast<NtStatus>(0xC038004BUL);
    constexpr static NtStatus VolmgrVolumeRetained = static_cast<NtStatus>(0xC038004CUL);
    constexpr static NtStatus VolmgrNumberOfExtentsInvalid = static_cast<NtStatus>(0xC038004DUL);
    constexpr static NtStatus VolmgrDifferentSectorSize = static_cast<NtStatus>(0xC038004EUL);
    constexpr static NtStatus VolmgrBadBootDisk = static_cast<NtStatus>(0xC038004FUL);
    constexpr static NtStatus VolmgrPackConfigOffline = static_cast<NtStatus>(0xC0380050UL);
    constexpr static NtStatus VolmgrPackConfigOnline = static_cast<NtStatus>(0xC0380051UL);
    constexpr static NtStatus VolmgrNotPrimaryPack = static_cast<NtStatus>(0xC0380052UL);
    constexpr static NtStatus VolmgrPackLogUpdateFailed = static_cast<NtStatus>(0xC0380053UL);
    constexpr static NtStatus VolmgrNumberOfDisksInPlexInvalid = static_cast<NtStatus>(0xC0380054UL);
    constexpr static NtStatus VolmgrNumberOfDisksInMemberInvalid = static_cast<NtStatus>(0xC0380055UL);
    constexpr static NtStatus VolmgrVolumeMirrored = static_cast<NtStatus>(0xC0380056UL);
    constexpr static NtStatus VolmgrPlexNotSimpleSpanned = static_cast<NtStatus>(0xC0380057UL);
    constexpr static NtStatus VolmgrNoValidLogCopies = static_cast<NtStatus>(0xC0380058UL);
    constexpr static NtStatus VolmgrPrimaryPackPresent = static_cast<NtStatus>(0xC0380059UL);
    constexpr static NtStatus VolmgrNumberOfDisksInvalid = static_cast<NtStatus>(0xC038005AUL);
    constexpr static NtStatus VolmgrMirrorNotSupported = static_cast<NtStatus>(0xC038005BUL);
    constexpr static NtStatus VolmgrRaid5NotSupported = static_cast<NtStatus>(0xC038005CUL);
    constexpr static NtStatus BcdNotAllEntriesImported = static_cast<NtStatus>(0x80390001UL);
    constexpr static NtStatus BcdTooManyElements = static_cast<NtStatus>(0xC0390002UL);
    constexpr static NtStatus BcdNotAllEntriesSynchronized = static_cast<NtStatus>(0x80390003UL);
    constexpr static NtStatus VhdDriveFooterMissing = static_cast<NtStatus>(0xC03A0001UL);
    constexpr static NtStatus VhdDriveFooterChecksumMismatch = static_cast<NtStatus>(0xC03A0002UL);
    constexpr static NtStatus VhdDriveFooterCorrupt = static_cast<NtStatus>(0xC03A0003UL);
    constexpr static NtStatus VhdFormatUnknown = static_cast<NtStatus>(0xC03A0004UL);
    constexpr static NtStatus VhdFormatUnsupportedVersion = static_cast<NtStatus>(0xC03A0005UL);
    constexpr static NtStatus VhdSparseHeaderChecksumMismatch = static_cast<NtStatus>(0xC03A0006UL);
    constexpr static NtStatus VhdSparseHeaderUnsupportedVersion = static_cast<NtStatus>(0xC03A0007UL);
    constexpr static NtStatus VhdSparseHeaderCorrupt = static_cast<NtStatus>(0xC03A0008UL);
    constexpr static NtStatus VhdBlockAllocationFailure = static_cast<NtStatus>(0xC03A0009UL);
    constexpr static NtStatus VhdBlockAllocationTableCorrupt = static_cast<NtStatus>(0xC03A000AUL);
    constexpr static NtStatus VhdInvalidBlockSize = static_cast<NtStatus>(0xC03A000BUL);
    constexpr static NtStatus VhdBitmapMismatch = static_cast<NtStatus>(0xC03A000CUL);
    constexpr static NtStatus VhdParentVhdNotFound = static_cast<NtStatus>(0xC03A000DUL);
    constexpr static NtStatus VhdChildParentIdMismatch = static_cast<NtStatus>(0xC03A000EUL);
    constexpr static NtStatus VhdChildParentTimestampMismatch = static_cast<NtStatus>(0xC03A000FUL);
    constexpr static NtStatus VhdMetadataReadFailure = static_cast<NtStatus>(0xC03A0010UL);
    constexpr static NtStatus VhdMetadataWriteFailure = static_cast<NtStatus>(0xC03A0011UL);
    constexpr static NtStatus VhdInvalidSize = static_cast<NtStatus>(0xC03A0012UL);
    constexpr static NtStatus VhdInvalidFileSize = static_cast<NtStatus>(0xC03A0013UL);
    constexpr static NtStatus VirtdiskProviderNotFound = static_cast<NtStatus>(0xC03A0014UL);
    constexpr static NtStatus VirtdiskNotVirtualDisk = static_cast<NtStatus>(0xC03A0015UL);
    constexpr static NtStatus VhdParentVhdAccessDenied = static_cast<NtStatus>(0xC03A0016UL);
    constexpr static NtStatus VhdChildParentSizeMismatch = static_cast<NtStatus>(0xC03A0017UL);
    constexpr static NtStatus VhdDifferencingChainCycleDetected = static_cast<NtStatus>(0xC03A0018UL);
    constexpr static NtStatus VhdDifferencingChainErrorInParent = static_cast<NtStatus>(0xC03A0019UL);
    constexpr static NtStatus VirtualDiskLimitation = static_cast<NtStatus>(0xC03A001AUL);
    constexpr static NtStatus VhdInvalidType = static_cast<NtStatus>(0xC03A001BUL);
    constexpr static NtStatus VhdInvalidState = static_cast<NtStatus>(0xC03A001CUL);
    constexpr static NtStatus VirtdiskUnsupportedDiskSectorSize = static_cast<NtStatus>(0xC03A001DUL);
    constexpr static NtStatus VirtdiskDiskAlreadyOwned = static_cast<NtStatus>(0xC03A001EUL);
    constexpr static NtStatus VirtdiskDiskOnlineAndWritable = static_cast<NtStatus>(0xC03A001FUL);
    constexpr static NtStatus CtlogTrackingNotInitialized = static_cast<NtStatus>(0xC03A0020UL);
    constexpr static NtStatus CtlogLogfileSizeExceededMaxsize = static_cast<NtStatus>(0xC03A0021UL);
    constexpr static NtStatus CtlogVhdChangedOffline = static_cast<NtStatus>(0xC03A0022UL);
    constexpr static NtStatus CtlogInvalidTrackingState = static_cast<NtStatus>(0xC03A0023UL);
    constexpr static NtStatus CtlogInconsistentTrackingFile = static_cast<NtStatus>(0xC03A0024UL);
    constexpr static NtStatus VhdMetadataFull = static_cast<NtStatus>(0xC03A0028UL);
    constexpr static NtStatus VhdInvalidChangeTrackingId = static_cast<NtStatus>(0xC03A0029UL);
    constexpr static NtStatus VhdChangeTrackingDisabled = static_cast<NtStatus>(0xC03A002AUL);
    constexpr static NtStatus VhdMissingChangeTrackingInformation = static_cast<NtStatus>(0xC03A0030UL);
    constexpr static NtStatus VhdResizeWouldTruncateData = static_cast<NtStatus>(0xC03A0031UL);
    constexpr static NtStatus VhdCouldNotComputeMinimumVirtualSize = static_cast<NtStatus>(0xC03A0032UL);
    constexpr static NtStatus VhdAlreadyAtOrBelowMinimumVirtualSize = static_cast<NtStatus>(0xC03A0033UL);
    constexpr static NtStatus VhdUnexpectedId = static_cast<NtStatus>(0xC03A0034UL);
    constexpr static NtStatus QueryStorageError = static_cast<NtStatus>(0x803A0001UL);
    constexpr static NtStatus GdiHandleLeak = static_cast<NtStatus>(0x803F0001UL);
    constexpr static NtStatus RkfKeyNotFound = static_cast<NtStatus>(0xC0400001UL);
    constexpr static NtStatus RkfDuplicateKey = static_cast<NtStatus>(0xC0400002UL);
    constexpr static NtStatus RkfBlobFull = static_cast<NtStatus>(0xC0400003UL);
    constexpr static NtStatus RkfStoreFull = static_cast<NtStatus>(0xC0400004UL);
    constexpr static NtStatus RkfFileBlocked = static_cast<NtStatus>(0xC0400005UL);
    constexpr static NtStatus RkfActiveKey = static_cast<NtStatus>(0xC0400006UL);
    constexpr static NtStatus RdbssRestartOperation = static_cast<NtStatus>(0xC0410001UL);
    constexpr static NtStatus RdbssContinueOperation = static_cast<NtStatus>(0xC0410002UL);
    constexpr static NtStatus RdbssPostOperation = static_cast<NtStatus>(0xC0410003UL);
    constexpr static NtStatus RdbssRetryLookup = static_cast<NtStatus>(0xC0410004UL);
    constexpr static NtStatus BthAttInvalidHandle = static_cast<NtStatus>(0xC0420001UL);
    constexpr static NtStatus BthAttReadNotPermitted = static_cast<NtStatus>(0xC0420002UL);
    constexpr static NtStatus BthAttWriteNotPermitted = static_cast<NtStatus>(0xC0420003UL);
    constexpr static NtStatus BthAttInvalidPdu = static_cast<NtStatus>(0xC0420004UL);
    constexpr static NtStatus BthAttInsufficientAuthentication = static_cast<NtStatus>(0xC0420005UL);
    constexpr static NtStatus BthAttRequestNotSupported = static_cast<NtStatus>(0xC0420006UL);
    constexpr static NtStatus BthAttInvalidOffset = static_cast<NtStatus>(0xC0420007UL);
    constexpr static NtStatus BthAttInsufficientAuthorization = static_cast<NtStatus>(0xC0420008UL);
    constexpr static NtStatus BthAttPrepareQueueFull = static_cast<NtStatus>(0xC0420009UL);
    constexpr static NtStatus BthAttAttributeNotFound = static_cast<NtStatus>(0xC042000AUL);
    constexpr static NtStatus BthAttAttributeNotLong = static_cast<NtStatus>(0xC042000BUL);
    constexpr static NtStatus BthAttInsufficientEncryptionKeySize = static_cast<NtStatus>(0xC042000CUL);
    constexpr static NtStatus BthAttInvalidAttributeValueLength = static_cast<NtStatus>(0xC042000DUL);
    constexpr static NtStatus BthAttUnlikely = static_cast<NtStatus>(0xC042000EUL);
    constexpr static NtStatus BthAttInsufficientEncryption = static_cast<NtStatus>(0xC042000FUL);
    constexpr static NtStatus BthAttUnsupportedGroupType = static_cast<NtStatus>(0xC0420010UL);
    constexpr static NtStatus BthAttInsufficientResources = static_cast<NtStatus>(0xC0420011UL);
    constexpr static NtStatus BthAttUnknownError = static_cast<NtStatus>(0xC0421000UL);
    constexpr static NtStatus SecurebootRollbackDetected = static_cast<NtStatus>(0xC0430001UL);
    constexpr static NtStatus SecurebootPolicyViolation = static_cast<NtStatus>(0xC0430002UL);
    constexpr static NtStatus SecurebootInvalidPolicy = static_cast<NtStatus>(0xC0430003UL);
    constexpr static NtStatus SecurebootPolicyPublisherNotFound = static_cast<NtStatus>(0xC0430004UL);
    constexpr static NtStatus SecurebootPolicyNotSigned = static_cast<NtStatus>(0xC0430005UL);
    constexpr static NtStatus SecurebootNotEnabled = static_cast<NtStatus>(0x80430006UL);
    constexpr static NtStatus SecurebootFileReplaced = static_cast<NtStatus>(0xC0430007UL);
    constexpr static NtStatus SecurebootPolicyNotAuthorized = static_cast<NtStatus>(0xC0430008UL);
    constexpr static NtStatus SecurebootPolicyUnknown = static_cast<NtStatus>(0xC0430009UL);
    constexpr static NtStatus SecurebootPolicyMissingAntirollbackversion = static_cast<NtStatus>(0xC043000AUL);
    constexpr static NtStatus SecurebootPlatformIdMismatch = static_cast<NtStatus>(0xC043000BUL);
    constexpr static NtStatus SecurebootPolicyRollbackDetected = static_cast<NtStatus>(0xC043000CUL);
    constexpr static NtStatus SecurebootPolicyUpgradeMismatch = static_cast<NtStatus>(0xC043000DUL);
    constexpr static NtStatus SecurebootRequiredPolicyFileMissing = static_cast<NtStatus>(0xC043000EUL);
    constexpr static NtStatus SecurebootNotBasePolicy = static_cast<NtStatus>(0xC043000FUL);
    constexpr static NtStatus SecurebootNotSupplementalPolicy = static_cast<NtStatus>(0xC0430010UL);
    constexpr static NtStatus PlatformManifestNotAuthorized = static_cast<NtStatus>(0xC0EB0001UL);
    constexpr static NtStatus PlatformManifestInvalid = static_cast<NtStatus>(0xC0EB0002UL);
    constexpr static NtStatus PlatformManifestFileNotAuthorized = static_cast<NtStatus>(0xC0EB0003UL);
    constexpr static NtStatus PlatformManifestCatalogNotAuthorized = static_cast<NtStatus>(0xC0EB0004UL);
    constexpr static NtStatus PlatformManifestBinaryIdNotFound = static_cast<NtStatus>(0xC0EB0005UL);
    constexpr static NtStatus PlatformManifestNotActive = static_cast<NtStatus>(0xC0EB0006UL);
    constexpr static NtStatus PlatformManifestNotSigned = static_cast<NtStatus>(0xC0EB0007UL);
    constexpr static NtStatus SystemIntegrityRollbackDetected = static_cast<NtStatus>(0xC0E90001UL);
    constexpr static NtStatus SystemIntegrityPolicyViolation = static_cast<NtStatus>(0xC0E90002UL);
    constexpr static NtStatus SystemIntegrityInvalidPolicy = static_cast<NtStatus>(0xC0E90003UL);
    constexpr static NtStatus SystemIntegrityPolicyNotSigned = static_cast<NtStatus>(0xC0E90004UL);
    constexpr static NtStatus SystemIntegrityTooManyPolicies = static_cast<NtStatus>(0xC0E90005UL);
    constexpr static NtStatus SystemIntegritySupplementalPolicyNotAuthorized = static_cast<NtStatus>(0xC0E90006UL);
    constexpr static NtStatus SystemIntegrityReputationMalicious = static_cast<NtStatus>(0xC0E90007UL);
    constexpr static NtStatus SystemIntegrityReputationPua = static_cast<NtStatus>(0xC0E90008UL);
    constexpr static NtStatus SystemIntegrityReputationDangerousExt = static_cast<NtStatus>(0xC0E90009UL);
    constexpr static NtStatus SystemIntegrityReputationOffline = static_cast<NtStatus>(0xC0E9000AUL);
    constexpr static NtStatus SystemIntegrityReputationUnfriendlyFile = static_cast<NtStatus>(0xC0E9000BUL);
    constexpr static NtStatus SystemIntegrityReputationUnattainable = static_cast<NtStatus>(0xC0E9000CUL);
    constexpr static NtStatus SystemIntegrityReputationExplicitDenyFile = static_cast<NtStatus>(0xC0E9000DUL);
    constexpr static NtStatus SystemIntegrityWhqlNotSatisfied = static_cast<NtStatus>(0xC0E9000EUL);
    constexpr static NtStatus NoApplicableAppLicensesFound = static_cast<NtStatus>(0xC0EA0001UL);
    constexpr static NtStatus ClipLicenseNotFound = static_cast<NtStatus>(0xC0EA0002UL);
    constexpr static NtStatus ClipDeviceLicenseMissing = static_cast<NtStatus>(0xC0EA0003UL);
    constexpr static NtStatus ClipLicenseInvalidSignature = static_cast<NtStatus>(0xC0EA0004UL);
    constexpr static NtStatus ClipKeyholderLicenseMissingOrInvalid = static_cast<NtStatus>(0xC0EA0005UL);
    constexpr static NtStatus ClipLicenseExpired = static_cast<NtStatus>(0xC0EA0006UL);
    constexpr static NtStatus ClipLicenseSignedByUnknownSource = static_cast<NtStatus>(0xC0EA0007UL);
    constexpr static NtStatus ClipLicenseNotSigned = static_cast<NtStatus>(0xC0EA0008UL);
    constexpr static NtStatus ClipLicenseHardwareIdOutOfTolerance = static_cast<NtStatus>(0xC0EA0009UL);
    constexpr static NtStatus ClipLicenseDeviceIdMismatch = static_cast<NtStatus>(0xC0EA000AUL);
    constexpr static NtStatus AudioEngineNodeNotFound = static_cast<NtStatus>(0xC0440001UL);
    constexpr static NtStatus HdaudioEmptyConnectionList = static_cast<NtStatus>(0xC0440002UL);
    constexpr static NtStatus HdaudioConnectionListNotSupported = static_cast<NtStatus>(0xC0440003UL);
    constexpr static NtStatus HdaudioNoLogicalDevicesCreated = static_cast<NtStatus>(0xC0440004UL);
    constexpr static NtStatus HdaudioNullLinkedListEntry = static_cast<NtStatus>(0xC0440005UL);
    constexpr static NtStatus SoundwireCommandAborted = static_cast<NtStatus>(0xC0440006UL);
    constexpr static NtStatus SoundwireCommandIgnored = static_cast<NtStatus>(0xC0440007UL);
    constexpr static NtStatus SoundwireCommandFailed = static_cast<NtStatus>(0xC0440008UL);
    constexpr static NtStatus SpacesRepaired = static_cast<NtStatus>(0x00E70000UL);
    constexpr static NtStatus SpacesPause = static_cast<NtStatus>(0x00E70001UL);
    constexpr static NtStatus SpacesComplete = static_cast<NtStatus>(0x00E70002UL);
    constexpr static NtStatus SpacesRedirect = static_cast<NtStatus>(0x00E70003UL);
    constexpr static NtStatus SpacesFaultDomainTypeInvalid = static_cast<NtStatus>(0xC0E70001UL);
    constexpr static NtStatus SpacesResiliencyTypeInvalid = static_cast<NtStatus>(0xC0E70003UL);
    constexpr static NtStatus SpacesDriveSectorSizeInvalid = static_cast<NtStatus>(0xC0E70004UL);
    constexpr static NtStatus SpacesDriveRedundancyInvalid = static_cast<NtStatus>(0xC0E70006UL);
    constexpr static NtStatus SpacesNumberOfDataCopiesInvalid = static_cast<NtStatus>(0xC0E70007UL);
    constexpr static NtStatus SpacesInterleaveLengthInvalid = static_cast<NtStatus>(0xC0E70009UL);
    constexpr static NtStatus SpacesNumberOfColumnsInvalid = static_cast<NtStatus>(0xC0E7000AUL);
    constexpr static NtStatus SpacesNotEnoughDrives = static_cast<NtStatus>(0xC0E7000BUL);
    constexpr static NtStatus SpacesExtendedError = static_cast<NtStatus>(0xC0E7000CUL);
    constexpr static NtStatus SpacesProvisioningTypeInvalid = static_cast<NtStatus>(0xC0E7000DUL);
    constexpr static NtStatus SpacesAllocationSizeInvalid = static_cast<NtStatus>(0xC0E7000EUL);
    constexpr static NtStatus SpacesEnclosureAwareInvalid = static_cast<NtStatus>(0xC0E7000FUL);
    constexpr static NtStatus SpacesWriteCacheSizeInvalid = static_cast<NtStatus>(0xC0E70010UL);
    constexpr static NtStatus SpacesNumberOfGroupsInvalid = static_cast<NtStatus>(0xC0E70011UL);
    constexpr static NtStatus SpacesDriveOperationalStateInvalid = static_cast<NtStatus>(0xC0E70012UL);
    constexpr static NtStatus SpacesUpdateColumnState = static_cast<NtStatus>(0xC0E70013UL);
    constexpr static NtStatus SpacesMapRequired = static_cast<NtStatus>(0xC0E70014UL);
    constexpr static NtStatus SpacesUnsupportedVersion = static_cast<NtStatus>(0xC0E70015UL);
    constexpr static NtStatus SpacesCorruptMetadata = static_cast<NtStatus>(0xC0E70016UL);
    constexpr static NtStatus SpacesDrtFull = static_cast<NtStatus>(0xC0E70017UL);
    constexpr static NtStatus SpacesInconsistency = static_cast<NtStatus>(0xC0E70018UL);
    constexpr static NtStatus SpacesLogNotReady = static_cast<NtStatus>(0xC0E70019UL);
    constexpr static NtStatus SpacesNoRedundancy = static_cast<NtStatus>(0xC0E7001AUL);
    constexpr static NtStatus SpacesDriveNotReady = static_cast<NtStatus>(0xC0E7001BUL);
    constexpr static NtStatus SpacesDriveSplit = static_cast<NtStatus>(0xC0E7001CUL);
    constexpr static NtStatus SpacesDriveLostData = static_cast<NtStatus>(0xC0E7001DUL);
    constexpr static NtStatus SpacesEntryIncomplete = static_cast<NtStatus>(0xC0E7001EUL);
    constexpr static NtStatus SpacesEntryInvalid = static_cast<NtStatus>(0xC0E7001FUL);
    constexpr static NtStatus SpacesMarkDirty = static_cast<NtStatus>(0xC0E70020UL);
    constexpr static NtStatus SpacesPdNotFound = static_cast<NtStatus>(0xC0E70021UL);
    constexpr static NtStatus SpacesPdLengthMismatch = static_cast<NtStatus>(0xC0E70022UL);
    constexpr static NtStatus SpacesPdUnsupportedVersion = static_cast<NtStatus>(0xC0E70023UL);
    constexpr static NtStatus SpacesPdInvalidData = static_cast<NtStatus>(0xC0E70024UL);
    constexpr static NtStatus SpacesFlushMetadata = static_cast<NtStatus>(0xC0E70025UL);
    constexpr static NtStatus SpacesCacheFull = static_cast<NtStatus>(0xC0E70026UL);
    constexpr static NtStatus SpacesRepairInProgress = static_cast<NtStatus>(0xC0E70027UL);
    constexpr static NtStatus SpacesApiVersionMismatch = static_cast<NtStatus>(0xC0E70028UL);
    constexpr static NtStatus SpacesMetadataSizeInvalid = static_cast<NtStatus>(0xC0E70029UL);
    constexpr static NtStatus VolsnapBootfileNotValid = static_cast<NtStatus>(0xC0500003UL);
    constexpr static NtStatus VolsnapActivationTimeout = static_cast<NtStatus>(0xC0500004UL);
    constexpr static NtStatus VolsnapNoBypassioWithSnapshot = static_cast<NtStatus>(0xC0500005UL);
    constexpr static NtStatus IoPreempted = static_cast<NtStatus>(0xC0510001UL);
    constexpr static NtStatus SvhdxErrorStored = static_cast<NtStatus>(0xC05C0000UL);
    constexpr static NtStatus SvhdxErrorNotAvailable = static_cast<NtStatus>(0xC05CFF00UL);
    constexpr static NtStatus SvhdxUnitAttentionAvailable = static_cast<NtStatus>(0xC05CFF01UL);
    constexpr static NtStatus SvhdxUnitAttentionCapacityDataChanged = static_cast<NtStatus>(0xC05CFF02UL);
    constexpr static NtStatus SvhdxUnitAttentionReservationsPreempted = static_cast<NtStatus>(0xC05CFF03UL);
    constexpr static NtStatus SvhdxUnitAttentionReservationsReleased = static_cast<NtStatus>(0xC05CFF04UL);
    constexpr static NtStatus SvhdxUnitAttentionRegistrationsPreempted = static_cast<NtStatus>(0xC05CFF05UL);
    constexpr static NtStatus SvhdxUnitAttentionOperatingDefinitionChanged = static_cast<NtStatus>(0xC05CFF06UL);
    constexpr static NtStatus SvhdxReservationConflict = static_cast<NtStatus>(0xC05CFF07UL);
    constexpr static NtStatus SvhdxWrongFileType = static_cast<NtStatus>(0xC05CFF08UL);
    constexpr static NtStatus SvhdxVersionMismatch = static_cast<NtStatus>(0xC05CFF09UL);
    constexpr static NtStatus VhdShared = static_cast<NtStatus>(0xC05CFF0AUL);
    constexpr static NtStatus SvhdxNoInitiator = static_cast<NtStatus>(0xC05CFF0BUL);
    constexpr static NtStatus VhdsetBackingStorageNotFound = static_cast<NtStatus>(0xC05CFF0CUL);
    constexpr static NtStatus SmbNoPreauthIntegrityHashOverlap = static_cast<NtStatus>(0xC05D0000UL);
    constexpr static NtStatus SmbBadClusterDialect = static_cast<NtStatus>(0xC05D0001UL);
    constexpr static NtStatus SmbGuestLogonBlocked = static_cast<NtStatus>(0xC05D0002UL);
    constexpr static NtStatus SmbNoSigningAlgorithmOverlap = static_cast<NtStatus>(0xC05D0003UL);
    constexpr static NtStatus NetworkAuthenticationPromptCanceled = static_cast<NtStatus>(0xC05D0004UL);
    constexpr static NtStatus RemoteMailslotsDeprecated = static_cast<NtStatus>(0xC05D0005UL);
    constexpr static NtStatus SmbGuestLogonBlockedSigningRequired = static_cast<NtStatus>(0xC05D0006UL);
    constexpr static NtStatus SmbGuestEncryptionNotSupported = static_cast<NtStatus>(0xC05D0007UL);
    constexpr static NtStatus SmbEncryptionNotSupportedByPeer = static_cast<NtStatus>(0xC05D0008UL);
    constexpr static NtStatus SmbTlsAccessDenied = static_cast<NtStatus>(0xC05D0009UL);
    constexpr static NtStatus SmbAlternativePortConflict = static_cast<NtStatus>(0xC05D000DUL);
    constexpr static NtStatus SeccoreInvalidCommand = static_cast<NtStatus>(0xC0E80000UL);
    constexpr static NtStatus VsmNotInitialized = static_cast<NtStatus>(0xC0450000UL);
    constexpr static NtStatus VsmDmaProtectionNotInUse = static_cast<NtStatus>(0xC0450001UL);
    constexpr static NtStatus VsmKeyCiPolicyRollbackDetected = static_cast<NtStatus>(0xC0450002UL);
    constexpr static NtStatus VsmidkKeygenFailure = static_cast<NtStatus>(0xC0450003UL);
    constexpr static NtStatus VsmidkExportFailure = static_cast<NtStatus>(0xC0450004UL);
    constexpr static NtStatus VsmidkModulusMismatch = static_cast<NtStatus>(0xC0450005UL);
    constexpr static NtStatus VsmFwMeasurementsSealFailure = static_cast<NtStatus>(0xC0450006UL);
    constexpr static NtStatus AppexecConditionNotSatisfied = static_cast<NtStatus>(0xC0EC0000UL);
    constexpr static NtStatus AppexecHandleInvalidated = static_cast<NtStatus>(0xC0EC0001UL);
    constexpr static NtStatus AppexecInvalidHostGeneration = static_cast<NtStatus>(0xC0EC0002UL);
    constexpr static NtStatus AppexecUnexpectedProcessRegistration = static_cast<NtStatus>(0xC0EC0003UL);
    constexpr static NtStatus AppexecInvalidHostState = static_cast<NtStatus>(0xC0EC0004UL);
    constexpr static NtStatus AppexecNoDonor = static_cast<NtStatus>(0xC0EC0005UL);
    constexpr static NtStatus AppexecHostIdMismatch = static_cast<NtStatus>(0xC0EC0006UL);
    constexpr static NtStatus AppexecUnknownUser = static_cast<NtStatus>(0xC0EC0007UL);
    constexpr static NtStatus AppexecAppCompatBlock = static_cast<NtStatus>(0xC0EC0008UL);
    constexpr static NtStatus AppexecCallerWaitTimeout = static_cast<NtStatus>(0xC0EC0009UL);
    constexpr static NtStatus AppexecCallerWaitTimeoutTermination = static_cast<NtStatus>(0xC0EC000AUL);
    constexpr static NtStatus AppexecCallerWaitTimeoutLicensing = static_cast<NtStatus>(0xC0EC000BUL);
    constexpr static NtStatus AppexecCallerWaitTimeoutResources = static_cast<NtStatus>(0xC0EC000CUL);
    constexpr static NtStatus QuicHandshakeFailure = static_cast<NtStatus>(0xC0240000UL);
    constexpr static NtStatus QuicVerNegFailure = static_cast<NtStatus>(0xC0240001UL);
    constexpr static NtStatus QuicUserCanceled = static_cast<NtStatus>(0xC0240002UL);
    constexpr static NtStatus QuicInternalError = static_cast<NtStatus>(0xC0240003UL);
    constexpr static NtStatus QuicProtocolViolation = static_cast<NtStatus>(0xC0240004UL);
    constexpr static NtStatus QuicConnectionIdle = static_cast<NtStatus>(0xC0240005UL);
    constexpr static NtStatus QuicConnectionTimeout = static_cast<NtStatus>(0xC0240006UL);
    constexpr static NtStatus QuicAlpnNegFailure = static_cast<NtStatus>(0xC0240007UL);
    constexpr static NtStatus QuicStreamLimitReached = static_cast<NtStatus>(0xC0240008UL);
    constexpr static NtStatus QuicAlpnInUse = static_cast<NtStatus>(0xC0240009UL);
    constexpr static NtStatus QuicTlsUnexpectedMessage = static_cast<NtStatus>(0xC024010AUL);
    constexpr static NtStatus QuicTlsBadCertificate = static_cast<NtStatus>(0xC024012AUL);
    constexpr static NtStatus QuicTlsUnsupportedCertificate = static_cast<NtStatus>(0xC024012BUL);
    constexpr static NtStatus QuicTlsCertificateRevoked = static_cast<NtStatus>(0xC024012CUL);
    constexpr static NtStatus QuicTlsCertificateExpired = static_cast<NtStatus>(0xC024012DUL);
    constexpr static NtStatus QuicTlsCertificateUnknown = static_cast<NtStatus>(0xC024012EUL);
    constexpr static NtStatus QuicTlsIllegalParameter = static_cast<NtStatus>(0xC024012FUL);
    constexpr static NtStatus QuicTlsUnknownCa = static_cast<NtStatus>(0xC0240130UL);
    constexpr static NtStatus QuicTlsAccessDenied = static_cast<NtStatus>(0xC0240131UL);
    constexpr static NtStatus QuicTlsInsufficientSecurity = static_cast<NtStatus>(0xC0240147UL);
    constexpr static NtStatus QuicTlsInternalError = static_cast<NtStatus>(0xC0240150UL);
    constexpr static NtStatus QuicTlsUserCanceled = static_cast<NtStatus>(0xC024015AUL);
    constexpr static NtStatus QuicTlsCertificateRequired = static_cast<NtStatus>(0xC0240174UL);
    constexpr static NtStatus IoringRequiredFlagNotSupported = static_cast<NtStatus>(0xC0460001UL);
    constexpr static NtStatus IoringSubmissionQueueFull = static_cast<NtStatus>(0xC0460002UL);
    constexpr static NtStatus IoringVersionNotSupported = static_cast<NtStatus>(0xC0460003UL);
    constexpr static NtStatus IoringSubmissionQueueTooBig = static_cast<NtStatus>(0xC0460004UL);
    constexpr static NtStatus IoringCompletionQueueTooBig = static_cast<NtStatus>(0xC0460005UL);
    constexpr static NtStatus IoringSubmitInProgress = static_cast<NtStatus>(0xC0460006UL);
    constexpr static NtStatus IoringCorrupt = static_cast<NtStatus>(0xC0460007UL);
    constexpr static NtStatus IoringCompletionQueueTooFull = static_cast<NtStatus>(0xC0460008UL);
    constexpr static NtStatus PrmHandlerNotFound = static_cast<NtStatus>(0xC0EE0200UL);
    constexpr static NtStatus PrmConcurrentOperation = static_cast<NtStatus>(0xC0EE0202UL);
    constexpr static NtStatus PrmModuleUpdatePending = static_cast<NtStatus>(0xC0EE0203UL);
    constexpr static NtStatus PrmModuleLocked = static_cast<NtStatus>(0xC0EE0204UL);
    constexpr static NtStatus PrmUpdateIncompatibleVersion = static_cast<NtStatus>(0xC0EE0205UL);
    constexpr static NtStatus PrmUpdateModuleMismatch = static_cast<NtStatus>(0xC0EE0206UL);
    constexpr static NtStatus PrmUpdateModuleNotFound = static_cast<NtStatus>(0xC0EE0207UL);
    constexpr static NtStatus PrmUpdateMissingExport = static_cast<NtStatus>(0xC0EE0208UL);
    constexpr static NtStatus PrmUpdateModuleLocked = static_cast<NtStatus>(0xC0EE0209UL);
    constexpr static NtStatus PrmUpdateBadSignature = static_cast<NtStatus>(0xC0EE020AUL);
    constexpr static NtStatus PrmUpdateVersionMismatch = static_cast<NtStatus>(0xC0EE020BUL);
    constexpr static NtStatus PrmModuleUnlocked = static_cast<NtStatus>(0xC0EE020CUL);
    constexpr static NtStatus PrmInterfaceInaccessible = static_cast<NtStatus>(0xC0EE020DUL);
    constexpr static NtStatus AcceleratorSubmissionQueueFull = static_cast<NtStatus>(0xC0EF0001UL);
    constexpr static NtStatus AadCloudapEApnonceInvalid = static_cast<NtStatus>(0xC0048550UL);
    constexpr static NtStatus AadCloudapEBadDeviceAccessTokenFormat = static_cast<NtStatus>(0xC0048551UL);
    constexpr static NtStatus AadCloudapEAssertionMalformed = static_cast<NtStatus>(0xC0048552UL);
    constexpr static NtStatus AadCloudapEInvalidTenant = static_cast<NtStatus>(0xC0048553UL);
    constexpr static NtStatus AadCloudapEInvalidDevice = static_cast<NtStatus>(0xC0048554UL);
    constexpr static NtStatus AadCloudapEInvalidAccessToken = static_cast<NtStatus>(0xC0048556UL);
    constexpr static NtStatus AadCloudapEInvalidBindingKeyId = static_cast<NtStatus>(0xC0048557UL);
    constexpr static NtStatus AadCloudapECantFindRootCert = static_cast<NtStatus>(0xC0048559UL);
    constexpr static NtStatus AadCloudapEAssertionInvalid = static_cast<NtStatus>(0xC004855AUL);
    constexpr static NtStatus AadCloudapECallerMismatch = static_cast<NtStatus>(0xC004855BUL);
};

/// @brief Returns true when `status` has success or informational severity (`>= 0`, macro-free `NT_SUCCESS`).
[[nodiscard]] constexpr bool IsNtSuccess(const NtStatus status) noexcept
{
    return status >= 0;
}

/// @brief Extracts the 2-bit NTSTATUS severity field (`0=Success, 1=Informational, 2=Warning, 3=Error`).
[[nodiscard]] constexpr std::uint8_t NtStatusSeverity(const NtStatus status) noexcept
{
    return static_cast<std::uint8_t>((static_cast<std::uint32_t>(status) >> 30U) & 0x3U);
}

/// @brief Extracts the 12-bit NTSTATUS facility field (bits 16..27).
[[nodiscard]] constexpr std::uint16_t NtStatusFacility(const NtStatus status) noexcept
{
    return static_cast<std::uint16_t>((static_cast<std::uint32_t>(status) >> 16U) & 0x0FFFU);
}

/// @brief Extracts the 16-bit NTSTATUS code field (bits 0..15).
[[nodiscard]] constexpr std::uint16_t NtStatusCodePart(const NtStatus status) noexcept
{
    return static_cast<std::uint16_t>(static_cast<std::uint32_t>(status) & 0xFFFFU);
}

/// @brief Returns true for informational NTSTATUS values (severity == 1).
[[nodiscard]] constexpr bool IsNtInformational(const NtStatus status) noexcept
{
    return NtStatusSeverity(status) == 1U;
}

/// @brief Returns true for warning NTSTATUS values (severity == 2).
[[nodiscard]] constexpr bool IsNtWarning(const NtStatus status) noexcept
{
    return NtStatusSeverity(status) == 2U;
}

/// @brief Returns true for error NTSTATUS values (severity == 3).
[[nodiscard]] constexpr bool IsNtError(const NtStatus status) noexcept
{
    return NtStatusSeverity(status) == 3U;
}

/// @brief Canonical mapping row linking a numeric `NTSTATUS` to its PascalCase symbolic name.
struct NtStatusEntry
{
    NtStatus code{ 0 };
    std::string_view name{};
};

/// @brief Sorted unique table of 2974 official `NTSTATUS` codes (ascending unsigned bit order).
inline constexpr std::array<NtStatusEntry, 2974U> kNtStatusNames{{
    NtStatusEntry{ static_cast<NtStatus>(0x00000000UL), "Success" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000001UL), "Wait1" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000002UL), "Wait2" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000003UL), "Wait3" },
    NtStatusEntry{ static_cast<NtStatus>(0x0000003FUL), "Wait63" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000080UL), "Abandoned" },
    NtStatusEntry{ static_cast<NtStatus>(0x000000BFUL), "AbandonedWait63" },
    NtStatusEntry{ static_cast<NtStatus>(0x000000C0UL), "UserApc" },
    NtStatusEntry{ static_cast<NtStatus>(0x000000FFUL), "AlreadyComplete" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000100UL), "KernelApc" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000101UL), "Alerted" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000102UL), "Timeout" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000103UL), "Pending" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000104UL), "Reparse" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000105UL), "MoreEntries" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000106UL), "NotAllAssigned" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000107UL), "SomeNotMapped" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000108UL), "OplockBreakInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000109UL), "VolumeMounted" },
    NtStatusEntry{ static_cast<NtStatus>(0x0000010AUL), "RxactCommitted" },
    NtStatusEntry{ static_cast<NtStatus>(0x0000010BUL), "NotifyCleanup" },
    NtStatusEntry{ static_cast<NtStatus>(0x0000010CUL), "NotifyEnumDir" },
    NtStatusEntry{ static_cast<NtStatus>(0x0000010DUL), "NoQuotasForAccount" },
    NtStatusEntry{ static_cast<NtStatus>(0x0000010EUL), "PrimaryTransportConnectFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000110UL), "PageFaultTransition" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000111UL), "PageFaultDemandZero" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000112UL), "PageFaultCopyOnWrite" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000113UL), "PageFaultGuardPage" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000114UL), "PageFaultPagingFile" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000115UL), "CachePageLocked" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000116UL), "CrashDump" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000117UL), "BufferAllZeros" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000118UL), "ReparseObject" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000119UL), "ResourceRequirementsChanged" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000120UL), "TranslationComplete" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000121UL), "DsMembershipEvaluatedLocally" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000122UL), "NothingToTerminate" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000123UL), "ProcessNotInJob" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000124UL), "ProcessInJob" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000125UL), "VolsnapHibernateReady" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000126UL), "FsfilterOpCompletedSuccessfully" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000127UL), "InterruptVectorAlreadyConnected" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000128UL), "InterruptStillConnected" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000129UL), "ProcessCloned" },
    NtStatusEntry{ static_cast<NtStatus>(0x0000012AUL), "FileLockedWithOnlyReaders" },
    NtStatusEntry{ static_cast<NtStatus>(0x0000012BUL), "FileLockedWithWriters" },
    NtStatusEntry{ static_cast<NtStatus>(0x0000012CUL), "ValidImageHash" },
    NtStatusEntry{ static_cast<NtStatus>(0x0000012DUL), "ValidCatalogHash" },
    NtStatusEntry{ static_cast<NtStatus>(0x0000012EUL), "ValidStrongCodeHash" },
    NtStatusEntry{ static_cast<NtStatus>(0x0000012FUL), "Ghosted" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000130UL), "DataOverwritten" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000202UL), "ResourcemanagerReadOnly" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000210UL), "RingPreviouslyEmpty" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000211UL), "RingPreviouslyFull" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000212UL), "RingPreviouslyAboveQuota" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000213UL), "RingNewlyEmpty" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000214UL), "RingSignalOppositeEndpoint" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000215UL), "OplockSwitchedToNewHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000216UL), "OplockHandleClosed" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000367UL), "WaitForOplock" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000368UL), "ReparseGlobal" },
    NtStatusEntry{ static_cast<NtStatus>(0x00000369UL), "PageFaultRetry" },
    NtStatusEntry{ static_cast<NtStatus>(0x00010001UL), "DbgExceptionHandled" },
    NtStatusEntry{ static_cast<NtStatus>(0x00010002UL), "DbgContinue" },
    NtStatusEntry{ static_cast<NtStatus>(0x001C0001UL), "FltIoComplete" },
    NtStatusEntry{ static_cast<NtStatus>(0x00293000UL), "RtpmContextContinue" },
    NtStatusEntry{ static_cast<NtStatus>(0x00293001UL), "RtpmContextComplete" },
    NtStatusEntry{ static_cast<NtStatus>(0x00350059UL), "HvPendingPageRequests" },
    NtStatusEntry{ static_cast<NtStatus>(0x00E70000UL), "SpacesRepaired" },
    NtStatusEntry{ static_cast<NtStatus>(0x00E70001UL), "SpacesPause" },
    NtStatusEntry{ static_cast<NtStatus>(0x00E70002UL), "SpacesComplete" },
    NtStatusEntry{ static_cast<NtStatus>(0x00E70003UL), "SpacesRedirect" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000000UL), "ObjectNameExists" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000001UL), "ThreadWasSuspended" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000002UL), "WorkingSetLimitRange" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000003UL), "ImageNotAtBase" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000004UL), "RxactStateCreated" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000005UL), "SegmentNotification" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000006UL), "LocalUserSessionKey" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000007UL), "BadCurrentDirectory" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000008UL), "SerialMoreWrites" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000009UL), "RegistryRecovered" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000000AUL), "FtReadRecoveryFromBackup" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000000BUL), "FtWriteRecovery" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000000CUL), "SerialCounterTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000000DUL), "NullLmPassword" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000000EUL), "ImageMachineTypeMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000000FUL), "ReceivePartial" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000010UL), "ReceiveExpedited" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000011UL), "ReceivePartialExpedited" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000012UL), "EventDone" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000013UL), "EventPending" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000014UL), "CheckingFileSystem" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000015UL), "FatalAppExit" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000016UL), "PredefinedHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000017UL), "WasUnlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000018UL), "ServiceNotification" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000019UL), "WasLocked" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000001AUL), "LogHardError" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000001BUL), "AlreadyWin32" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000001CUL), "Wx86Unsimulate" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000001DUL), "Wx86Continue" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000001EUL), "Wx86SingleStep" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000001FUL), "Wx86Breakpoint" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000020UL), "Wx86ExceptionContinue" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000021UL), "Wx86ExceptionLastchance" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000022UL), "Wx86ExceptionChain" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000023UL), "ImageMachineTypeMismatchExe" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000024UL), "NoYieldPerformed" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000025UL), "TimerResumeIgnored" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000026UL), "ArbitrationUnhandled" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000027UL), "CardbusNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000028UL), "Wx86Createwx86tib" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000029UL), "MpProcessorMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000002AUL), "Hibernated" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000002BUL), "ResumeHibernation" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000002CUL), "FirmwareUpdated" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000002DUL), "DriversLeakingLockedPages" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000002EUL), "MessageRetrieved" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000002FUL), "SystemPowerstateTransition" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000030UL), "AlpcCheckCompletionList" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000031UL), "SystemPowerstateComplexTransition" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000032UL), "AccessAuditByPolicy" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000033UL), "AbandonHiberfile" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000034UL), "BizrulesNotEnabled" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000035UL), "FtReadFromCopy" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000036UL), "ImageAtDifferentBase" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000037UL), "PatchDeferred" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000038UL), "EmulationBreakpoint" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000039UL), "EmulationSyscall" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000003AUL), "EmulationFloatException" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000294UL), "WakeSystem" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000370UL), "DsShuttingDown" },
    NtStatusEntry{ static_cast<NtStatus>(0x400004D9UL), "VolumeUpgradeNotNeeded" },
    NtStatusEntry{ static_cast<NtStatus>(0x400004DAUL), "VolumeUpgradePending" },
    NtStatusEntry{ static_cast<NtStatus>(0x40000807UL), "DiskRepairRedirected" },
    NtStatusEntry{ static_cast<NtStatus>(0x4000A144UL), "ServicesFailedAutostart" },
    NtStatusEntry{ static_cast<NtStatus>(0x40010001UL), "DbgReplyLater" },
    NtStatusEntry{ static_cast<NtStatus>(0x40010002UL), "DbgUnableToProvideHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0x40010003UL), "DbgTerminateThread" },
    NtStatusEntry{ static_cast<NtStatus>(0x40010004UL), "DbgTerminateProcess" },
    NtStatusEntry{ static_cast<NtStatus>(0x40010005UL), "DbgControlC" },
    NtStatusEntry{ static_cast<NtStatus>(0x40010006UL), "DbgPrintexceptionC" },
    NtStatusEntry{ static_cast<NtStatus>(0x40010007UL), "DbgRipexception" },
    NtStatusEntry{ static_cast<NtStatus>(0x40010008UL), "DbgControlBreak" },
    NtStatusEntry{ static_cast<NtStatus>(0x40010009UL), "DbgCommandException" },
    NtStatusEntry{ static_cast<NtStatus>(0x4001000AUL), "DbgPrintexceptionWideC" },
    NtStatusEntry{ static_cast<NtStatus>(0x40020056UL), "RpcNtUuidLocalOnly" },
    NtStatusEntry{ static_cast<NtStatus>(0x400200AFUL), "RpcNtSendIncomplete" },
    NtStatusEntry{ static_cast<NtStatus>(0x400A0004UL), "CtxCdmConnect" },
    NtStatusEntry{ static_cast<NtStatus>(0x400A0005UL), "CtxCdmDisconnect" },
    NtStatusEntry{ static_cast<NtStatus>(0x4015000DUL), "SxsReleaseActivationContext" },
    NtStatusEntry{ static_cast<NtStatus>(0x40190001UL), "HeuristicDamagePossible" },
    NtStatusEntry{ static_cast<NtStatus>(0x40190034UL), "RecoveryNotNeeded" },
    NtStatusEntry{ static_cast<NtStatus>(0x40190035UL), "RmAlreadyStarted" },
    NtStatusEntry{ static_cast<NtStatus>(0x401A000CUL), "LogNoRestart" },
    NtStatusEntry{ static_cast<NtStatus>(0x401B00ECUL), "VideoDriverDebugReportRequest" },
    NtStatusEntry{ static_cast<NtStatus>(0x401E000AUL), "GraphicsPartialDataPopulated" },
    NtStatusEntry{ static_cast<NtStatus>(0x401E0201UL), "GraphicsSkipAllocationPreparation" },
    NtStatusEntry{ static_cast<NtStatus>(0x401E0307UL), "GraphicsModeNotPinned" },
    NtStatusEntry{ static_cast<NtStatus>(0x401E031EUL), "GraphicsNoPreferredMode" },
    NtStatusEntry{ static_cast<NtStatus>(0x401E034BUL), "GraphicsDatasetIsEmpty" },
    NtStatusEntry{ static_cast<NtStatus>(0x401E034CUL), "GraphicsNoMoreElementsInDataset" },
    NtStatusEntry{ static_cast<NtStatus>(0x401E0351UL), "GraphicsPathContentGeometryTransformationNotPinned" },
    NtStatusEntry{ static_cast<NtStatus>(0x401E042FUL), "GraphicsUnknownChildStatus" },
    NtStatusEntry{ static_cast<NtStatus>(0x401E0437UL), "GraphicsLeadlinkStartDeferred" },
    NtStatusEntry{ static_cast<NtStatus>(0x401E0439UL), "GraphicsPollingTooFrequently" },
    NtStatusEntry{ static_cast<NtStatus>(0x401E043AUL), "GraphicsStartDeferred" },
    NtStatusEntry{ static_cast<NtStatus>(0x401E043CUL), "GraphicsDependableChildStatus" },
    NtStatusEntry{ static_cast<NtStatus>(0x40230001UL), "NdisIndicationRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0x40292023UL), "PcpUnsupportedPssSalt" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000001UL), "GuardPageViolation" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000002UL), "DatatypeMisalignment" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000003UL), "Breakpoint" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000004UL), "SingleStep" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000005UL), "BufferOverflow" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000006UL), "NoMoreFiles" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000007UL), "WakeSystemDebugger" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000000AUL), "HandlesClosed" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000000BUL), "NoInheritance" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000000CUL), "GuidSubstitutionMade" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000000DUL), "PartialCopy" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000000EUL), "DevicePaperEmpty" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000000FUL), "DevicePoweredOff" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000010UL), "DeviceOffLine" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000011UL), "DeviceBusy" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000012UL), "NoMoreEas" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000013UL), "InvalidEaName" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000014UL), "EaListInconsistent" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000015UL), "InvalidEaFlag" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000016UL), "VerifyRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000017UL), "ExtraneousInformation" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000018UL), "RxactCommitNecessary" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000001AUL), "NoMoreEntries" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000001BUL), "FilemarkDetected" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000001CUL), "MediaChanged" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000001DUL), "BusReset" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000001EUL), "EndOfMedia" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000001FUL), "BeginningOfMedia" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000020UL), "MediaCheck" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000021UL), "SetmarkDetected" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000022UL), "NoDataDetected" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000023UL), "RedirectorHasOpenHandles" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000024UL), "ServerHasOpenHandles" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000025UL), "AlreadyDisconnected" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000026UL), "Longjump" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000027UL), "CleanerCartridgeInstalled" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000028UL), "PlugplayQueryVetoed" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000029UL), "UnwindConsolidate" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000002AUL), "RegistryHiveRecovered" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000002BUL), "DllMightBeInsecure" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000002CUL), "DllMightBeIncompatible" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000002DUL), "StoppedOnSymlink" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000002EUL), "CannotGrantRequestedOplock" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000002FUL), "NoAceCondition" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000030UL), "DeviceSupportInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000031UL), "DevicePowerCycleRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000032UL), "NoWorkDone" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000033UL), "ReturnAddressHijackAttempt" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000034UL), "RecoverableBugcheck" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000035UL), "PteChangeNotCompleted" },
    NtStatusEntry{ static_cast<NtStatus>(0x800001B6UL), "DeviceResetRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000288UL), "DeviceRequiresCleaning" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000289UL), "DeviceDoorOpen" },
    NtStatusEntry{ static_cast<NtStatus>(0x80000803UL), "DataLostRepair" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000A08FUL), "LapsProcessTerminated" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000A127UL), "GpioInterruptAlreadyUnmasked" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000CF00UL), "CloudFilePropertyBlobChecksumMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000CF04UL), "CloudFilePropertyBlobTooLarge" },
    NtStatusEntry{ static_cast<NtStatus>(0x8000CF05UL), "CloudFileTooManyPropertyBlobs" },
    NtStatusEntry{ static_cast<NtStatus>(0x80010001UL), "DbgExceptionNotHandled" },
    NtStatusEntry{ static_cast<NtStatus>(0x80130001UL), "ClusterNodeAlreadyUp" },
    NtStatusEntry{ static_cast<NtStatus>(0x80130002UL), "ClusterNodeAlreadyDown" },
    NtStatusEntry{ static_cast<NtStatus>(0x80130003UL), "ClusterNetworkAlreadyOnline" },
    NtStatusEntry{ static_cast<NtStatus>(0x80130004UL), "ClusterNetworkAlreadyOffline" },
    NtStatusEntry{ static_cast<NtStatus>(0x80130005UL), "ClusterNodeAlreadyMember" },
    NtStatusEntry{ static_cast<NtStatus>(0x80190009UL), "CouldNotResizeLog" },
    NtStatusEntry{ static_cast<NtStatus>(0x80190029UL), "NoTxfMetadata" },
    NtStatusEntry{ static_cast<NtStatus>(0x80190031UL), "CantRecoverWithHandleOpen" },
    NtStatusEntry{ static_cast<NtStatus>(0x80190041UL), "TxfMetadataAlreadyPresent" },
    NtStatusEntry{ static_cast<NtStatus>(0x80190042UL), "TransactionScopeCallbacksNotSet" },
    NtStatusEntry{ static_cast<NtStatus>(0x801B00EBUL), "VideoHungDisplayDriverThreadRecovered" },
    NtStatusEntry{ static_cast<NtStatus>(0x801C0001UL), "FltBufferTooSmall" },
    NtStatusEntry{ static_cast<NtStatus>(0x801E0000UL), "GraphicsLinkConfigurationInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0x80210001UL), "FvePartialMetadata" },
    NtStatusEntry{ static_cast<NtStatus>(0x80210002UL), "FveTransientState" },
    NtStatusEntry{ static_cast<NtStatus>(0x80370001UL), "VidRemoteNodeParentGpaPagesUsed" },
    NtStatusEntry{ static_cast<NtStatus>(0x80380001UL), "VolmgrIncompleteRegeneration" },
    NtStatusEntry{ static_cast<NtStatus>(0x80380002UL), "VolmgrIncompleteDiskMigration" },
    NtStatusEntry{ static_cast<NtStatus>(0x80390001UL), "BcdNotAllEntriesImported" },
    NtStatusEntry{ static_cast<NtStatus>(0x80390003UL), "BcdNotAllEntriesSynchronized" },
    NtStatusEntry{ static_cast<NtStatus>(0x803A0001UL), "QueryStorageError" },
    NtStatusEntry{ static_cast<NtStatus>(0x803F0001UL), "GdiHandleLeak" },
    NtStatusEntry{ static_cast<NtStatus>(0x80430006UL), "SecurebootNotEnabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000001UL), "Unsuccessful" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000002UL), "NotImplemented" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000003UL), "InvalidInfoClass" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000004UL), "InfoLengthMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000005UL), "AccessViolation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000006UL), "InPageError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000007UL), "PagefileQuota" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000008UL), "InvalidHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000009UL), "BadInitialStack" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000000AUL), "BadInitialPc" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000000BUL), "InvalidCid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000000CUL), "TimerNotCanceled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000000DUL), "InvalidParameter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000000EUL), "NoSuchDevice" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000000FUL), "NoSuchFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000010UL), "InvalidDeviceRequest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000011UL), "EndOfFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000012UL), "WrongVolume" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000013UL), "NoMediaInDevice" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000014UL), "UnrecognizedMedia" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000015UL), "NonexistentSector" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000016UL), "MoreProcessingRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000017UL), "NoMemory" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000018UL), "ConflictingAddresses" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000019UL), "NotMappedView" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000001AUL), "UnableToFreeVm" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000001BUL), "UnableToDeleteSection" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000001CUL), "InvalidSystemService" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000001DUL), "IllegalInstruction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000001EUL), "InvalidLockSequence" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000001FUL), "InvalidViewSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000020UL), "InvalidFileForSection" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000021UL), "AlreadyCommitted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000022UL), "AccessDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000023UL), "BufferTooSmall" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000024UL), "ObjectTypeMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000025UL), "NoncontinuableException" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000026UL), "InvalidDisposition" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000027UL), "Unwind" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000028UL), "BadStack" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000029UL), "InvalidUnwindTarget" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000002AUL), "NotLocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000002BUL), "ParityError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000002CUL), "UnableToDecommitVm" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000002DUL), "NotCommitted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000002EUL), "InvalidPortAttributes" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000002FUL), "PortMessageTooLong" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000030UL), "InvalidParameterMix" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000031UL), "InvalidQuotaLower" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000032UL), "DiskCorruptError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000033UL), "ObjectNameInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000034UL), "ObjectNameNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000035UL), "ObjectNameCollision" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000036UL), "PortDoNotDisturb" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000037UL), "PortDisconnected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000038UL), "DeviceAlreadyAttached" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000039UL), "ObjectPathInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000003AUL), "ObjectPathNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000003BUL), "ObjectPathSyntaxBad" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000003CUL), "DataOverrun" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000003DUL), "DataLateError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000003EUL), "DataError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000003FUL), "CrcError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000040UL), "SectionTooBig" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000041UL), "PortConnectionRefused" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000042UL), "InvalidPortHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000043UL), "SharingViolation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000044UL), "QuotaExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000045UL), "InvalidPageProtection" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000046UL), "MutantNotOwned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000047UL), "SemaphoreLimitExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000048UL), "PortAlreadySet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000049UL), "SectionNotImage" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000004AUL), "SuspendCountExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000004BUL), "ThreadIsTerminating" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000004CUL), "BadWorkingSetLimit" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000004DUL), "IncompatibleFileMap" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000004EUL), "SectionProtection" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000004FUL), "EasNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000050UL), "EaTooLarge" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000051UL), "NonexistentEaEntry" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000052UL), "NoEasOnFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000053UL), "EaCorruptError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000054UL), "FileLockConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000055UL), "LockNotGranted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000056UL), "DeletePending" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000057UL), "CtlFileNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000058UL), "UnknownRevision" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000059UL), "RevisionMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000005AUL), "InvalidOwner" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000005BUL), "InvalidPrimaryGroup" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000005CUL), "NoImpersonationToken" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000005DUL), "CantDisableMandatory" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000005EUL), "NoLogonServers" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000005FUL), "NoSuchLogonSession" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000060UL), "NoSuchPrivilege" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000061UL), "PrivilegeNotHeld" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000062UL), "InvalidAccountName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000063UL), "UserExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000064UL), "NoSuchUser" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000065UL), "GroupExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000066UL), "NoSuchGroup" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000067UL), "MemberInGroup" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000068UL), "MemberNotInGroup" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000069UL), "LastAdmin" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000006AUL), "WrongPassword" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000006BUL), "IllFormedPassword" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000006CUL), "PasswordRestriction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000006DUL), "LogonFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000006EUL), "AccountRestriction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000006FUL), "InvalidLogonHours" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000070UL), "InvalidWorkstation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000071UL), "PasswordExpired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000072UL), "AccountDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000073UL), "NoneMapped" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000074UL), "TooManyLuidsRequested" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000075UL), "LuidsExhausted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000076UL), "InvalidSubAuthority" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000077UL), "InvalidAcl" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000078UL), "InvalidSid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000079UL), "InvalidSecurityDescr" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000007AUL), "ProcedureNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000007BUL), "InvalidImageFormat" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000007CUL), "NoToken" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000007DUL), "BadInheritanceAcl" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000007EUL), "RangeNotLocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000007FUL), "DiskFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000080UL), "ServerDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000081UL), "ServerNotDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000082UL), "TooManyGuidsRequested" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000083UL), "GuidsExhausted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000084UL), "InvalidIdAuthority" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000085UL), "AgentsExhausted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000086UL), "InvalidVolumeLabel" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000087UL), "SectionNotExtended" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000088UL), "NotMappedData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000089UL), "ResourceDataNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000008AUL), "ResourceTypeNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000008BUL), "ResourceNameNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000008CUL), "ArrayBoundsExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000008DUL), "FloatDenormalOperand" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000008EUL), "FloatDivideByZero" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000008FUL), "FloatInexactResult" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000090UL), "FloatInvalidOperation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000091UL), "FloatOverflow" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000092UL), "FloatStackCheck" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000093UL), "FloatUnderflow" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000094UL), "IntegerDivideByZero" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000095UL), "IntegerOverflow" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000096UL), "PrivilegedInstruction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000097UL), "TooManyPagingFiles" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000098UL), "FileInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000099UL), "AllottedSpaceExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000009AUL), "InsufficientResources" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000009BUL), "DfsExitPathFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000009CUL), "DeviceDataError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000009DUL), "DeviceNotConnected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000009EUL), "DevicePowerFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000009FUL), "FreeVmNotAtBase" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000A0UL), "MemoryNotAllocated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000A1UL), "WorkingSetQuota" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000A2UL), "MediaWriteProtected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000A3UL), "DeviceNotReady" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000A4UL), "InvalidGroupAttributes" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000A5UL), "BadImpersonationLevel" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000A6UL), "CantOpenAnonymous" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000A7UL), "BadValidationClass" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000A8UL), "BadTokenType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000A9UL), "BadMasterBootRecord" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000AAUL), "InstructionMisalignment" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000ABUL), "InstanceNotAvailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000ACUL), "PipeNotAvailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000ADUL), "InvalidPipeState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000AEUL), "PipeBusy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000AFUL), "IllegalFunction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000B0UL), "PipeDisconnected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000B1UL), "PipeClosing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000B2UL), "PipeConnected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000B3UL), "PipeListening" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000B4UL), "InvalidReadMode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000B5UL), "IoTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000B6UL), "FileForcedClosed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000B7UL), "ProfilingNotStarted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000B8UL), "ProfilingNotStopped" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000B9UL), "CouldNotInterpret" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000BAUL), "FileIsADirectory" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000BBUL), "NotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000BCUL), "RemoteNotListening" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000BDUL), "DuplicateName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000BEUL), "BadNetworkPath" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000BFUL), "NetworkBusy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000C0UL), "DeviceDoesNotExist" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000C1UL), "TooManyCommands" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000C2UL), "AdapterHardwareError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000C3UL), "InvalidNetworkResponse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000C4UL), "UnexpectedNetworkError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000C5UL), "BadRemoteAdapter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000C6UL), "PrintQueueFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000C7UL), "NoSpoolSpace" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000C8UL), "PrintCancelled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000C9UL), "NetworkNameDeleted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000CAUL), "NetworkAccessDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000CBUL), "BadDeviceType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000CCUL), "BadNetworkName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000CDUL), "TooManyNames" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000CEUL), "TooManySessions" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000CFUL), "SharingPaused" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000D0UL), "RequestNotAccepted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000D1UL), "RedirectorPaused" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000D2UL), "NetWriteFault" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000D3UL), "ProfilingAtLimit" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000D4UL), "NotSameDevice" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000D5UL), "FileRenamed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000D6UL), "VirtualCircuitClosed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000D7UL), "NoSecurityOnObject" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000D8UL), "CantWait" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000D9UL), "PipeEmpty" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000DAUL), "CantAccessDomainInfo" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000DBUL), "CantTerminateSelf" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000DCUL), "InvalidServerState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000DDUL), "InvalidDomainState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000DEUL), "InvalidDomainRole" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000DFUL), "NoSuchDomain" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000E0UL), "DomainExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000E1UL), "DomainLimitExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000E2UL), "OplockNotGranted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000E3UL), "InvalidOplockProtocol" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000E4UL), "InternalDbCorruption" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000E5UL), "InternalError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000E6UL), "GenericNotMapped" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000E7UL), "BadDescriptorFormat" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000E8UL), "InvalidUserBuffer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000E9UL), "UnexpectedIoError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000EAUL), "UnexpectedMmCreateErr" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000EBUL), "UnexpectedMmMapError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000ECUL), "UnexpectedMmExtendErr" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000EDUL), "NotLogonProcess" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000EEUL), "LogonSessionExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000EFUL), "InvalidParameter1" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000F0UL), "InvalidParameter2" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000F1UL), "InvalidParameter3" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000F2UL), "InvalidParameter4" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000F3UL), "InvalidParameter5" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000F4UL), "InvalidParameter6" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000F5UL), "InvalidParameter7" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000F6UL), "InvalidParameter8" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000F7UL), "InvalidParameter9" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000F8UL), "InvalidParameter10" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000F9UL), "InvalidParameter11" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000FAUL), "InvalidParameter12" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000FBUL), "RedirectorNotStarted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000FCUL), "RedirectorStarted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000FDUL), "StackOverflow" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000FEUL), "NoSuchPackage" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00000FFUL), "BadFunctionTable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000100UL), "VariableNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000101UL), "DirectoryNotEmpty" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000102UL), "FileCorruptError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000103UL), "NotADirectory" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000104UL), "BadLogonSessionState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000105UL), "LogonSessionCollision" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000106UL), "NameTooLong" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000107UL), "FilesOpen" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000108UL), "ConnectionInUse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000109UL), "MessageNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000010AUL), "ProcessIsTerminating" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000010BUL), "InvalidLogonType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000010CUL), "NoGuidTranslation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000010DUL), "CannotImpersonate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000010EUL), "ImageAlreadyLoaded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000010FUL), "AbiosNotPresent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000110UL), "AbiosLidNotExist" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000111UL), "AbiosLidAlreadyOwned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000112UL), "AbiosNotLidOwner" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000113UL), "AbiosInvalidCommand" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000114UL), "AbiosInvalidLid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000115UL), "AbiosSelectorNotAvailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000116UL), "AbiosInvalidSelector" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000117UL), "NoLdt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000118UL), "InvalidLdtSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000119UL), "InvalidLdtOffset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000011AUL), "InvalidLdtDescriptor" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000011BUL), "InvalidImageNeFormat" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000011CUL), "RxactInvalidState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000011DUL), "RxactCommitFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000011EUL), "MappedFileSizeZero" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000011FUL), "TooManyOpenedFiles" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000120UL), "Cancelled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000121UL), "CannotDelete" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000122UL), "InvalidComputerName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000123UL), "FileDeleted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000124UL), "SpecialAccount" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000125UL), "SpecialGroup" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000126UL), "SpecialUser" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000127UL), "MembersPrimaryGroup" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000128UL), "FileClosed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000129UL), "TooManyThreads" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000012AUL), "ThreadNotInProcess" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000012BUL), "TokenAlreadyInUse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000012CUL), "PagefileQuotaExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000012DUL), "CommitmentLimit" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000012EUL), "InvalidImageLeFormat" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000012FUL), "InvalidImageNotMz" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000130UL), "InvalidImageProtect" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000131UL), "InvalidImageWin16" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000132UL), "LogonServerConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000133UL), "TimeDifferenceAtDc" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000134UL), "SynchronizationRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000135UL), "DllNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000136UL), "OpenFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000137UL), "IoPrivilegeFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000138UL), "OrdinalNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000139UL), "EntrypointNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000013AUL), "ControlCExit" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000013BUL), "LocalDisconnect" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000013CUL), "RemoteDisconnect" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000013DUL), "RemoteResources" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000013EUL), "LinkFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000013FUL), "LinkTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000140UL), "InvalidConnection" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000141UL), "InvalidAddress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000142UL), "DllInitFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000143UL), "MissingSystemfile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000144UL), "UnhandledException" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000145UL), "AppInitFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000146UL), "PagefileCreateFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000147UL), "NoPagefile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000148UL), "InvalidLevel" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000149UL), "WrongPasswordCore" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000014AUL), "IllegalFloatContext" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000014BUL), "PipeBroken" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000014CUL), "RegistryCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000014DUL), "RegistryIoFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000014EUL), "NoEventPair" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000014FUL), "UnrecognizedVolume" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000150UL), "SerialNoDeviceInited" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000151UL), "NoSuchAlias" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000152UL), "MemberNotInAlias" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000153UL), "MemberInAlias" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000154UL), "AliasExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000155UL), "LogonNotGranted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000156UL), "TooManySecrets" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000157UL), "SecretTooLong" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000158UL), "InternalDbError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000159UL), "FullscreenMode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000015AUL), "TooManyContextIds" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000015BUL), "LogonTypeNotGranted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000015CUL), "NotRegistryFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000015DUL), "NtCrossEncryptionRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000015EUL), "DomainCtrlrConfigError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000015FUL), "FtMissingMember" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000160UL), "IllFormedServiceEntry" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000161UL), "IllegalCharacter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000162UL), "UnmappableCharacter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000163UL), "UndefinedCharacter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000164UL), "FloppyVolume" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000165UL), "FloppyIdMarkNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000166UL), "FloppyWrongCylinder" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000167UL), "FloppyUnknownError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000168UL), "FloppyBadRegisters" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000169UL), "DiskRecalibrateFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000016AUL), "DiskOperationFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000016BUL), "DiskResetFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000016CUL), "SharedIrqBusy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000016DUL), "FtOrphaning" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000016EUL), "BiosFailedToConnectInterrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000172UL), "PartitionFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000173UL), "InvalidBlockLength" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000174UL), "DeviceNotPartitioned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000175UL), "UnableToLockMedia" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000176UL), "UnableToUnloadMedia" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000177UL), "EomOverflow" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000178UL), "NoMedia" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000017AUL), "NoSuchMember" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000017BUL), "InvalidMember" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000017CUL), "KeyDeleted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000017DUL), "NoLogSpace" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000017EUL), "TooManySids" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000017FUL), "LmCrossEncryptionRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000180UL), "KeyHasChildren" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000181UL), "ChildMustBeVolatile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000182UL), "DeviceConfigurationError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000183UL), "DriverInternalError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000184UL), "InvalidDeviceState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000185UL), "IoDeviceError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000186UL), "DeviceProtocolError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000187UL), "BackupController" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000188UL), "LogFileFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000189UL), "TooLate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000018AUL), "NoTrustLsaSecret" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000018BUL), "NoTrustSamAccount" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000018CUL), "TrustedDomainFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000018DUL), "TrustedRelationshipFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000018EUL), "EventlogFileCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000018FUL), "EventlogCantStart" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000190UL), "TrustFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000191UL), "MutantLimitExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000192UL), "NetlogonNotStarted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000193UL), "AccountExpired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000194UL), "PossibleDeadlock" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000195UL), "NetworkCredentialConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000196UL), "RemoteSessionLimit" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000197UL), "EventlogFileChanged" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000198UL), "NologonInterdomainTrustAccount" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000199UL), "NologonWorkstationTrustAccount" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000019AUL), "NologonServerTrustAccount" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000019BUL), "DomainTrustInconsistent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000019CUL), "FsDriverRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000019DUL), "ImageAlreadyLoadedAsDll" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000019EUL), "IncompatibleWithGlobalShortNameRegistrySetting" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000019FUL), "ShortNamesNotEnabledOnVolume" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001A0UL), "SecurityStreamIsInconsistent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001A1UL), "InvalidLockRange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001A2UL), "InvalidAceCondition" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001A3UL), "ImageSubsystemNotPresent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001A4UL), "NotificationGuidAlreadyDefined" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001A5UL), "InvalidExceptionHandler" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001A6UL), "DuplicatePrivileges" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001A7UL), "NotAllowedOnSystemFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001A8UL), "RepairNeeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001A9UL), "QuotaNotEnabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001AAUL), "NoApplicationPackage" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001ABUL), "FileMetadataOptimizationInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001ACUL), "NotSameObject" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001ADUL), "FatalMemoryExhaustion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001AEUL), "ErrorProcessNotInJob" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001AFUL), "CpuSetInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001B0UL), "IoDeviceInvalidData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001B1UL), "IoUnalignedWrite" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001B2UL), "ControlStackViolation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001B3UL), "WeakWhfbkeyBlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001B4UL), "ServerTransportConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00001B5UL), "CertificateValidationPreferenceConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000201UL), "NetworkOpenRestriction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000202UL), "NoUserSessionKey" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000203UL), "UserSessionDeleted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000204UL), "ResourceLangNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000205UL), "InsuffServerResources" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000206UL), "InvalidBufferSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000207UL), "InvalidAddressComponent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000208UL), "InvalidAddressWildcard" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000209UL), "TooManyAddresses" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000020AUL), "AddressAlreadyExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000020BUL), "AddressClosed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000020CUL), "ConnectionDisconnected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000020DUL), "ConnectionReset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000020EUL), "TooManyNodes" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000020FUL), "TransactionAborted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000210UL), "TransactionTimedOut" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000211UL), "TransactionNoRelease" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000212UL), "TransactionNoMatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000213UL), "TransactionResponded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000214UL), "TransactionInvalidId" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000215UL), "TransactionInvalidType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000216UL), "NotServerSession" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000217UL), "NotClientSession" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000218UL), "CannotLoadRegistryFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000219UL), "DebugAttachFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000021AUL), "SystemProcessTerminated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000021BUL), "DataNotAccepted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000021CUL), "NoBrowserServersFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000021DUL), "VdmHardError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000021EUL), "DriverCancelTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000021FUL), "ReplyMessageMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000220UL), "MappedAlignment" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000221UL), "ImageChecksumMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000222UL), "LostWritebehindData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000223UL), "ClientServerParametersInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000224UL), "PasswordMustChange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000225UL), "NotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000226UL), "NotTinyStream" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000227UL), "RecoveryFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000228UL), "StackOverflowRead" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000229UL), "FailCheck" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000022AUL), "DuplicateObjectid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000022BUL), "ObjectidExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000022CUL), "ConvertToLarge" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000022DUL), "Retry" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000022EUL), "FoundOutOfScope" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000022FUL), "AllocateBucket" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000230UL), "PropsetNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000231UL), "MarshallOverflow" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000232UL), "InvalidVariant" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000233UL), "DomainControllerNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000234UL), "AccountLockedOut" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000235UL), "HandleNotClosable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000236UL), "ConnectionRefused" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000237UL), "GracefulDisconnect" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000238UL), "AddressAlreadyAssociated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000239UL), "AddressNotAssociated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000023AUL), "ConnectionInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000023BUL), "ConnectionActive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000023CUL), "NetworkUnreachable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000023DUL), "HostUnreachable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000023EUL), "ProtocolUnreachable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000023FUL), "PortUnreachable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000240UL), "RequestAborted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000241UL), "ConnectionAborted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000242UL), "BadCompressionBuffer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000243UL), "UserMappedFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000244UL), "AuditFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000245UL), "TimerResolutionNotSet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000246UL), "ConnectionCountLimit" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000247UL), "LoginTimeRestriction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000248UL), "LoginWkstaRestriction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000249UL), "ImageMpUpMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000250UL), "InsufficientLogonInfo" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000251UL), "BadDllEntrypoint" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000252UL), "BadServiceEntrypoint" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000253UL), "LpcReplyLost" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000254UL), "IpAddressConflict1" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000255UL), "IpAddressConflict2" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000256UL), "RegistryQuotaLimit" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000257UL), "PathNotCovered" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000258UL), "NoCallbackActive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000259UL), "LicenseQuotaExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000025AUL), "PwdTooShort" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000025BUL), "PwdTooRecent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000025CUL), "PwdHistoryConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000025EUL), "PlugplayNoDevice" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000025FUL), "UnsupportedCompression" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000260UL), "InvalidHwProfile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000261UL), "InvalidPlugplayDevicePath" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000262UL), "DriverOrdinalNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000263UL), "DriverEntrypointNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000264UL), "ResourceNotOwned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000265UL), "TooManyLinks" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000266UL), "QuotaListInconsistent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000267UL), "FileIsOffline" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000268UL), "EvaluationExpiration" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000269UL), "IllegalDllRelocation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000026AUL), "LicenseViolation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000026BUL), "DllInitFailedLogoff" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000026CUL), "DriverUnableToLoad" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000026DUL), "DfsUnavailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000026EUL), "VolumeDismounted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000026FUL), "Wx86InternalError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000270UL), "Wx86FloatStackCheck" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000271UL), "ValidateContinue" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000272UL), "NoMatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000273UL), "NoMoreMatches" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000275UL), "NotAReparsePoint" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000276UL), "IoReparseTagInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000277UL), "IoReparseTagMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000278UL), "IoReparseDataInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000279UL), "IoReparseTagNotHandled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000027AUL), "PwdTooLong" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000027BUL), "StowedException" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000027CUL), "ContextStowedException" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000280UL), "ReparsePointNotResolved" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000281UL), "DirectoryIsAReparsePoint" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000282UL), "RangeListConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000283UL), "SourceElementEmpty" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000284UL), "DestinationElementFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000285UL), "IllegalElementAddress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000286UL), "MagazineNotPresent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000287UL), "ReinitializationNeeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000028AUL), "EncryptionFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000028BUL), "DecryptionFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000028CUL), "RangeNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000028DUL), "NoRecoveryPolicy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000028EUL), "NoEfs" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000028FUL), "WrongEfs" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000290UL), "NoUserKeys" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000291UL), "FileNotEncrypted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000292UL), "NotExportFormat" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000293UL), "FileEncrypted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000295UL), "WmiGuidNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000296UL), "WmiInstanceNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000297UL), "WmiItemidNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000298UL), "WmiTryAgain" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000299UL), "SharedPolicy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000029AUL), "PolicyObjectNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000029BUL), "PolicyOnlyInDs" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000029CUL), "VolumeNotUpgraded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000029DUL), "RemoteStorageNotActive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000029EUL), "RemoteStorageMediaError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000029FUL), "NoTrackingService" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002A0UL), "ServerSidMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002A1UL), "DsNoAttributeOrValue" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002A2UL), "DsInvalidAttributeSyntax" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002A3UL), "DsAttributeTypeUndefined" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002A4UL), "DsAttributeOrValueExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002A5UL), "DsBusy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002A6UL), "DsUnavailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002A7UL), "DsNoRidsAllocated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002A8UL), "DsNoMoreRids" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002A9UL), "DsIncorrectRoleOwner" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002AAUL), "DsRidmgrInitError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002ABUL), "DsObjClassViolation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002ACUL), "DsCantOnNonLeaf" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002ADUL), "DsCantOnRdn" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002AEUL), "DsCantModObjClass" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002AFUL), "DsCrossDomMoveFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002B0UL), "DsGcNotAvailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002B1UL), "DirectoryServiceRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002B2UL), "ReparseAttributeConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002B3UL), "CantEnableDenyOnly" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002B4UL), "FloatMultipleFaults" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002B5UL), "FloatMultipleTraps" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002B6UL), "DeviceRemoved" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002B7UL), "JournalDeleteInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002B8UL), "JournalNotActive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002B9UL), "Nointerface" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002BAUL), "DsRidmgrDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002C1UL), "DsAdminLimitExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002C2UL), "DriverFailedSleep" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002C3UL), "MutualAuthenticationFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002C4UL), "CorruptSystemFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002C5UL), "DatatypeMisalignmentError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002C6UL), "WmiReadOnly" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002C7UL), "WmiSetFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002C8UL), "CommitmentMinimum" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002C9UL), "RegNatConsumption" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002CAUL), "TransportFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002CBUL), "DsSamInitFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002CCUL), "OnlyIfConnected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002CDUL), "DsSensitiveGroupViolation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002CEUL), "PnpRestartEnumeration" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002CFUL), "JournalEntryDeleted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002D0UL), "DsCantModPrimarygroupid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002D1UL), "SystemImageBadSignature" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002D2UL), "PnpRebootRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002D3UL), "PowerStateInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002D4UL), "DsInvalidGroupType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002D5UL), "DsNoNestGlobalgroupInMixeddomain" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002D6UL), "DsNoNestLocalgroupInMixeddomain" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002D7UL), "DsGlobalCantHaveLocalMember" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002D8UL), "DsGlobalCantHaveUniversalMember" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002D9UL), "DsUniversalCantHaveLocalMember" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002DAUL), "DsGlobalCantHaveCrossdomainMember" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002DBUL), "DsLocalCantHaveCrossdomainLocalMember" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002DCUL), "DsHavePrimaryMembers" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002DDUL), "WmiNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002DEUL), "InsufficientPower" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002DFUL), "SamNeedBootkeyPassword" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002E0UL), "SamNeedBootkeyFloppy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002E1UL), "DsCantStart" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002E2UL), "DsInitFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002E3UL), "SamInitFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002E4UL), "DsGcRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002E5UL), "DsLocalMemberOfLocalOnly" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002E6UL), "DsNoFpoInUniversalGroups" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002E7UL), "DsMachineAccountQuotaExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002E8UL), "MultipleFaultViolation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002E9UL), "CurrentDomainNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002EAUL), "CannotMake" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002EBUL), "SystemShutdown" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002ECUL), "DsInitFailureConsole" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002EDUL), "DsSamInitFailureConsole" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002EEUL), "UnfinishedContextDeleted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002EFUL), "NoTgtReply" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002F0UL), "ObjectidNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002F1UL), "NoIpAddresses" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002F2UL), "WrongCredentialHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002F3UL), "CryptoSystemInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002F4UL), "MaxReferralsExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002F5UL), "MustBeKdc" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002F6UL), "StrongCryptoNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002F7UL), "TooManyPrincipals" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002F8UL), "NoPaData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002F9UL), "PkinitNameMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002FAUL), "SmartcardLogonRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002FBUL), "KdcInvalidRequest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002FCUL), "KdcUnableToRefer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002FDUL), "KdcUnknownEtype" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002FEUL), "ShutdownInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00002FFUL), "ServerShutdownInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000300UL), "NotSupportedOnSbs" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000301UL), "WmiGuidDisconnected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000302UL), "WmiAlreadyDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000303UL), "WmiAlreadyEnabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000304UL), "MftTooFragmented" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000305UL), "CopyProtectionFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000306UL), "CssAuthenticationFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000307UL), "CssKeyNotPresent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000308UL), "CssKeyNotEstablished" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000309UL), "CssScrambledSector" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000030AUL), "CssRegionMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000030BUL), "CssResetsExhausted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000030CUL), "PasswordChangeRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000030DUL), "LostModeLogonRestriction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000320UL), "PkinitFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000321UL), "SmartcardSubsystemFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000322UL), "NoKerbKey" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000350UL), "HostDown" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000351UL), "UnsupportedPreauth" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000352UL), "EfsAlgBlobTooBig" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000353UL), "PortNotSet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000354UL), "DebuggerInactive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000355UL), "DsVersionCheckFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000356UL), "AuditingDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000357UL), "Prent4MachineAccount" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000358UL), "DsAgCantHaveUniversalMember" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000359UL), "InvalidImageWin32" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000035AUL), "InvalidImageWin64" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000035BUL), "BadBindings" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000035CUL), "NetworkSessionExpired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000035DUL), "ApphelpBlock" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000035EUL), "AllSidsFiltered" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000035FUL), "NotSafeModeDriver" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000361UL), "AccessDisabledByPolicyDefault" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000362UL), "AccessDisabledByPolicyPath" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000363UL), "AccessDisabledByPolicyPublisher" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000364UL), "AccessDisabledByPolicyOther" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000365UL), "FailedDriverEntry" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000366UL), "DeviceEnumerationError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000368UL), "MountPointNotResolved" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000369UL), "InvalidDeviceObjectParameter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000036AUL), "McaOccured" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000036BUL), "DriverBlockedCritical" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000036CUL), "DriverBlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000036DUL), "DriverDatabaseError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000036EUL), "SystemHiveTooLarge" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000036FUL), "InvalidImportOfNonDll" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000371UL), "NoSecrets" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000372UL), "AccessDisabledNoSaferUiByPolicy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000373UL), "FailedStackSwitch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000374UL), "HeapCorruption" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000380UL), "SmartcardWrongPin" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000381UL), "SmartcardCardBlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000382UL), "SmartcardCardNotAuthenticated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000383UL), "SmartcardNoCard" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000384UL), "SmartcardNoKeyContainer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000385UL), "SmartcardNoCertificate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000386UL), "SmartcardNoKeyset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000387UL), "SmartcardIoError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000388UL), "DowngradeDetected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000389UL), "SmartcardCertRevoked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000038AUL), "IssuingCaUntrusted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000038BUL), "RevocationOfflineC" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000038CUL), "PkinitClientFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000038DUL), "SmartcardCertExpired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000038EUL), "DriverFailedPriorUnload" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000038FUL), "SmartcardSilentContext" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000401UL), "PerUserTrustQuotaExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000402UL), "AllUserTrustQuotaExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000403UL), "UserDeleteTrustQuotaExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000404UL), "DsNameNotUnique" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000405UL), "DsDuplicateIdFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000406UL), "DsGroupConversionError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000407UL), "VolsnapPrepareHibernate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000408UL), "User2userRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000409UL), "StackBufferOverrun" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000040AUL), "NoS4uProtSupport" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000040BUL), "CrossrealmDelegationFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000040CUL), "RevocationOfflineKdc" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000040DUL), "IssuingCaUntrustedKdc" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000040EUL), "KdcCertExpired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000040FUL), "KdcCertRevoked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000410UL), "ParameterQuotaExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000411UL), "HibernationFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000412UL), "DelayLoadFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000413UL), "AuthenticationFirewallFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000414UL), "VdmDisallowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000415UL), "HungDisplayDriverThread" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000416UL), "InsufficientResourceForSpecifiedSharedSectionSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000417UL), "InvalidCruntimeParameter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000418UL), "NtlmBlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000419UL), "DsSrcSidExistsInForest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000041AUL), "DsDomainNameExistsInForest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000041BUL), "DsFlatNameExistsInForest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000041CUL), "InvalidUserPrincipalName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000041DUL), "FatalUserCallbackException" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000420UL), "AssertionFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000421UL), "VerifierStop" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000423UL), "CallbackPopStack" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000424UL), "IncompatibleDriverBlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000425UL), "HiveUnloaded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000426UL), "CompressionDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000427UL), "FileSystemLimitation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000428UL), "InvalidImageHash" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000429UL), "NotCapable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000042AUL), "RequestOutOfSequence" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000042BUL), "ImplementationLimit" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000042CUL), "ElevationRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000042DUL), "NoSecurityContext" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000042FUL), "Pku2uCertFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000432UL), "BeyondVdl" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000433UL), "EncounteredWriteInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000434UL), "PteChanged" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000435UL), "PurgeFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000440UL), "CredRequiresConfirmation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000441UL), "CsEncryptionInvalidServerResponse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000442UL), "CsEncryptionUnsupportedServer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000443UL), "CsEncryptionExistingEncryptedFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000444UL), "CsEncryptionNewEncryptedFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000445UL), "CsEncryptionFileNotCse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000446UL), "InvalidLabel" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000450UL), "DriverProcessTerminated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000451UL), "AmbiguousSystemDevice" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000452UL), "SystemDeviceNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000453UL), "RestartBootApplication" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000454UL), "InsufficientNvramResources" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000455UL), "InvalidSession" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000456UL), "ThreadAlreadyInSession" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000457UL), "ThreadNotInSession" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000458UL), "InvalidWeight" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000459UL), "RequestPaused" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000460UL), "NoRangesProcessed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000461UL), "DiskResourcesExhausted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000462UL), "NeedsRemediation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000463UL), "DeviceFeatureNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000464UL), "DeviceUnreachable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000465UL), "InvalidToken" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000466UL), "ServerUnavailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000467UL), "FileNotAvailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000468UL), "DeviceInsufficientResources" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000469UL), "PackageUpdating" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000046AUL), "NotReadFromCopy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000046BUL), "FtWriteFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000046CUL), "FtDiScanRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000046DUL), "ObjectNotExternallyBacked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000046EUL), "ExternalBackingProviderUnknown" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000046FUL), "CompressionNotBeneficial" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000470UL), "DataChecksumError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000471UL), "IntermixedKernelEaOperation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000472UL), "TrimReadZeroNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000473UL), "TooManySegmentDescriptors" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000474UL), "InvalidOffsetAlignment" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000475UL), "InvalidFieldInParameterList" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000476UL), "OperationInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000477UL), "InvalidInitiatorTargetPath" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000478UL), "ScrubDataDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000479UL), "NotRedundantStorage" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000047AUL), "ResidentFileNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000047BUL), "CompressedFileNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000047CUL), "DirectoryNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000047DUL), "IoOperationTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000047EUL), "SystemNeedsRemediation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000047FUL), "AppxIntegrityFailureClrNgen" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000480UL), "ShareUnavailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000481UL), "ApisetNotHosted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000482UL), "ApisetNotPresent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000483UL), "DeviceHardwareError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000484UL), "FirmwareSlotInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000485UL), "FirmwareImageInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000486UL), "StorageTopologyIdMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000487UL), "WimNotBootable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000488UL), "BlockedByParentalControls" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000489UL), "NeedsRegistration" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000048AUL), "QuotaActivity" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000048BUL), "CallbackInvokeInline" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000048CUL), "BlockTooManyReferences" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000048DUL), "MarkedToDisallowWrites" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000048EUL), "NetworkAccessDeniedEdp" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000048FUL), "EnclaveFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000490UL), "PnpNoCompatDrivers" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000491UL), "PnpDriverPackageNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000492UL), "PnpDriverConfigurationNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000493UL), "PnpDriverConfigurationIncomplete" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000494UL), "PnpFunctionDriverRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000495UL), "PnpDeviceConfigurationPending" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000496UL), "DeviceHintNameBufferTooSmall" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000497UL), "PackageNotAvailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000499UL), "DeviceInMaintenance" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000049AUL), "NotSupportedOnDax" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000049BUL), "FreeSpaceTooFragmented" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000049CUL), "DaxMappingExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000049DUL), "ChildProcessBlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000049EUL), "StorageLostDataPersistence" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004A0UL), "PartitionTerminating" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004A1UL), "ExternalSyskeyNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004A2UL), "EnclaveViolation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004A3UL), "FileProtectedUnderDpl" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004A4UL), "VolumeNotClusterAligned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004A5UL), "NoPhysicallyAlignedFreeSpaceFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004A6UL), "AppxFileNotEncrypted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004A7UL), "RwrawEncryptedFileNotEncrypted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004A8UL), "RwrawEncryptedInvalidEdatainfoFileoffset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004A9UL), "RwrawEncryptedInvalidEdatainfoFilerange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004AAUL), "RwrawEncryptedInvalidEdatainfoParameter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004ABUL), "FtReadFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004ACUL), "PatchConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004ADUL), "StorageReserveIdInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004AEUL), "StorageReserveDoesNotExist" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004AFUL), "StorageReserveAlreadyExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004B0UL), "StorageReserveNotEmpty" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004B1UL), "NotADaxVolume" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004B2UL), "NotDaxMappable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004B3UL), "CaseDifferingNamesInDir" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004B4UL), "FileNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004B5UL), "NotSupportedWithBtt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004B6UL), "EncryptionDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004B7UL), "EncryptingMetadataDisallowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004B8UL), "CantClearEncryptionFlag" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004B9UL), "UnsatisfiedDependencies" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004BAUL), "CaseSensitivePath" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004BBUL), "UnsupportedPagingMode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004BCUL), "UntrustedMountPoint" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004BDUL), "HasSystemCriticalFiles" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004BEUL), "ObjectIsImmutable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004BFUL), "FtReadFromCopyFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004C0UL), "ImageLoadedAsPatchImage" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004C1UL), "StorageStackAccessDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004C2UL), "InsufficientVirtualAddrResources" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004C3UL), "EncryptedFileNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004C4UL), "SparseFileNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004C5UL), "PagefileNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004C6UL), "VolumeNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004C7UL), "NotSupportedWithBypassio" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004C8UL), "NoBypassioDriverSupport" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004C9UL), "NotSupportedWithEncryption" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004CAUL), "NotSupportedWithCompression" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004CBUL), "NotSupportedWithReplication" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004CCUL), "NotSupportedWithDeduplication" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004CDUL), "NotSupportedWithAuditing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004CEUL), "NotSupportedWithMonitoring" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004CFUL), "NotSupportedWithSnapshot" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004D0UL), "NotSupportedWithVirtualization" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004D1UL), "IndexOutOfBounds" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004D2UL), "BypassioFltNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004D3UL), "VolumeWriteAccessDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004D4UL), "PatchNotRegistered" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004D5UL), "NotSupportedWithCachedHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004D6UL), "PdeEncryptionUnavailableFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004D7UL), "PdeDecryptionUnavailableFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004D8UL), "PdeDecryptionUnavailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004DBUL), "VolumeUpgradeDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004DCUL), "VolumeUpgradeDisabledTillOsDowngradeExpired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004DDUL), "NotADevVolume" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004DEUL), "FsGuidMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004DFUL), "CantAttachToDevVolume" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004E0UL), "MemoryDecompressionFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004E1UL), "InvalidConfigValue" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004E2UL), "MemoryDecompressionHwError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004E3UL), "VolumeRollbackDetected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00004E5UL), "DeviceNacked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000500UL), "InvalidTaskName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000501UL), "InvalidTaskIndex" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000502UL), "ThreadAlreadyInTask" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000503UL), "CallbackBypass" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000504UL), "UndefinedScope" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000505UL), "InvalidCap" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000506UL), "NotGuiProcess" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000507UL), "DeviceHung" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000508UL), "ContainerAssigned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000509UL), "JobNoContainer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000050AUL), "DeviceUnresponsive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000050BUL), "ReparsePointEncountered" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000050CUL), "AttributeNotPresent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000050DUL), "NotATieredVolume" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000050EUL), "AlreadyHasStreamId" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000050FUL), "JobNotEmpty" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000510UL), "AlreadyInitialized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000511UL), "EnclaveNotTerminated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000512UL), "EnclaveIsTerminating" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000513UL), "Smb1NotAvailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000514UL), "SmrGarbageCollectionRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000515UL), "Interrupted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000516UL), "ThreadNotRunning" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000517UL), "SessionKeyTooShort" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000518UL), "FsMetadataInconsistent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000602UL), "FailFastException" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000603UL), "ImageCertRevoked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000604UL), "DynamicCodeBlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000605UL), "ImageCertExpired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000606UL), "StrictCfgViolation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000060AUL), "SetContextDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000060BUL), "CrossPartitionViolation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000700UL), "PortClosed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000701UL), "MessageLost" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000702UL), "InvalidMessage" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000703UL), "RequestCanceled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000704UL), "RecursiveDispatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000705UL), "LpcReceiveBufferExpected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000706UL), "LpcInvalidConnectionUsage" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000707UL), "LpcRequestsNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000708UL), "ResourceInUse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000709UL), "HardwareMemoryError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000070AUL), "ThreadpoolHandleException" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000070BUL), "ThreadpoolSetEventOnCompletionFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000070CUL), "ThreadpoolReleaseSemaphoreOnCompletionFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000070DUL), "ThreadpoolReleaseMutexOnCompletionFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000070EUL), "ThreadpoolFreeLibraryOnCompletionFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000070FUL), "ThreadpoolReleasedDuringOperation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000710UL), "CallbackReturnedWhileImpersonating" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000711UL), "ApcReturnedWhileImpersonating" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000712UL), "ProcessIsProtected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000713UL), "McaException" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000714UL), "CertificateMappingNotUnique" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000715UL), "SymlinkClassDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000716UL), "InvalidIdnNormalization" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000717UL), "NoUnicodeTranslation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000718UL), "AlreadyRegistered" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000719UL), "ContextMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000071AUL), "PortAlreadyHasCompletionList" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000071BUL), "CallbackReturnedThreadPriority" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000071CUL), "InvalidThread" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000071DUL), "CallbackReturnedTransaction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000071EUL), "CallbackReturnedLdrLock" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000071FUL), "CallbackReturnedLang" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000720UL), "CallbackReturnedPriBack" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000721UL), "CallbackReturnedThreadAffinity" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000722UL), "LpcHandleCountExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000723UL), "ExecutableMemoryWrite" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000724UL), "KernelExecutableMemoryWrite" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000725UL), "AttachedExecutableMemoryWrite" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000726UL), "TriggeredExecutableMemoryWrite" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000800UL), "DiskRepairDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000801UL), "DsDomainRenameInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000802UL), "DiskQuotaExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000804UL), "ContentBlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000805UL), "BadClusters" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000806UL), "VolumeDirty" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000808UL), "DiskRepairUnsuccessful" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000809UL), "CorruptLogOverfull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000080AUL), "CorruptLogCorrupted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000080BUL), "CorruptLogUnavailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000080CUL), "CorruptLogDeletedFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000080DUL), "CorruptLogCleared" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000080EUL), "OrphanNameExhausted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000080FUL), "ProactiveScanInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000810UL), "EncryptedIoNotPossible" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000811UL), "CorruptLogUplevelRecords" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000901UL), "FileCheckedOut" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000902UL), "CheckoutRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000903UL), "BadFileType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000904UL), "FileTooLarge" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000905UL), "FormsAuthRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000906UL), "VirusInfected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000907UL), "VirusDeleted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000908UL), "BadMcfgTable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000909UL), "CannotBreakOplock" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000090AUL), "BadKey" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000090BUL), "BadData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000090CUL), "NoKey" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000910UL), "FileHandleRevoked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000911UL), "SectionDirectMapOnly" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000912UL), "BlockWeakReferenceInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000913UL), "BlockSourceWeakReferenceInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000914UL), "BlockTargetWeakReferenceInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000915UL), "BlockShared" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000916UL), "SystemFileNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C08UL), "VrfVolatileCfgAndIoEnabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C09UL), "VrfVolatileNotStoppable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C0AUL), "VrfVolatileSafeMode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C0BUL), "VrfVolatileNotRunnableSystem" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C0CUL), "VrfVolatileNotSupportedRuleclass" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C0DUL), "VrfVolatileProtectedDriver" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C0EUL), "VrfVolatileNmiRegistered" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C0FUL), "VrfVolatileSettingsConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C10UL), "CarLkdInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C73UL), "DifZeroSizeInformation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C74UL), "DifDriverPluginMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C75UL), "DifDriverThunksNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C76UL), "DifIocallbackNotReplaced" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C77UL), "DifLivedumpLimitExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C78UL), "DifVolatileSectionNotLocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C79UL), "DifVolatileDriverHotpatched" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C7AUL), "DifVolatileInvalidInfo" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C7BUL), "DifVolatileDriverIsNotRunning" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C7CUL), "DifVolatilePluginIsNotRunning" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C7DUL), "DifVolatilePluginChangeNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C7EUL), "DifVolatileNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0000C7FUL), "DifBindingApiNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0009898UL), "WowAssertion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A000UL), "InvalidSignature" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A001UL), "HmacNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A002UL), "AuthTagMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A003UL), "InvalidStateTransition" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A004UL), "InvalidKernelInfoVersion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A005UL), "InvalidPepInfoVersion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A006UL), "HandleRevoked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A007UL), "EofOnGhostedRange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A008UL), "CcNeedsCallbackSectionDrain" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A009UL), "FipsFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A010UL), "IpsecQueueOverflow" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A011UL), "NdQueueOverflow" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A012UL), "HoplimitExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A013UL), "ProtocolNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A014UL), "FastpathRejected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A080UL), "LostWritebehindDataNetworkDisconnected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A081UL), "LostWritebehindDataNetworkServerError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A082UL), "LostWritebehindDataLocalDiskError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A083UL), "XmlParseError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A084UL), "XmldsigError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A085UL), "WrongCompartment" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A086UL), "AuthipFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A087UL), "DsOidMappedGroupCantHaveMembers" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A088UL), "DsOidNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A089UL), "IncorrectAccountType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A08AUL), "LocalPolicyModificationNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A08BUL), "PolicyControlledAccount" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A08CUL), "LapsLegacySchemaMissing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A08DUL), "LapsSchemaMissing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A08EUL), "LapsEncryptionRequires2016Dfl" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A090UL), "DsJetRecordTooBig" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A091UL), "DsReplicaPageSizeMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A100UL), "HashNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A101UL), "HashNotPresent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A121UL), "SecondaryIcProviderNotRegistered" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A122UL), "GpioClientInformationInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A123UL), "GpioVersionNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A124UL), "GpioInvalidRegistrationPacket" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A125UL), "GpioOperationDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A126UL), "GpioIncompatibleConnectMode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A141UL), "CannotSwitchRunlevel" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A142UL), "InvalidRunlevelSetting" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A143UL), "RunlevelSwitchTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A145UL), "RunlevelSwitchAgentTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A146UL), "RunlevelSwitchInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A161UL), "ApisetComposeFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A162UL), "ApisetSchemaVersionNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A200UL), "NotAppcontainer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A201UL), "NotSupportedInAppcontainer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A202UL), "InvalidPackageSidLength" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A203UL), "LpacAccessDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A204UL), "AdminlessAccessDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A281UL), "AppDataNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A282UL), "AppDataExpired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A283UL), "AppDataCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A284UL), "AppDataLimitExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A285UL), "AppDataRebootRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A2A1UL), "OffloadReadFltNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A2A2UL), "OffloadWriteFltNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A2A3UL), "OffloadReadFileNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A2A4UL), "OffloadWriteFileNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A2A5UL), "WofWimHeaderCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A2A6UL), "WofWimResourceTableCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000A2A7UL), "WofFileResourceTableCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000C001UL), "CimfsImageCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000C002UL), "CimfsImageVersionNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CE01UL), "FileSystemVirtualizationUnavailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CE02UL), "FileSystemVirtualizationMetadataCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CE03UL), "FileSystemVirtualizationBusy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CE04UL), "FileSystemVirtualizationProviderUnknown" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CE05UL), "FileSystemVirtualizationInvalidOperation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF00UL), "CloudFileSyncRootMetadataCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF01UL), "CloudFileProviderNotRunning" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF02UL), "CloudFileMetadataCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF03UL), "CloudFileMetadataTooLarge" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF06UL), "CloudFilePropertyVersionNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF07UL), "NotACloudFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF08UL), "CloudFileNotInSync" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF09UL), "CloudFileAlreadyConnected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF0AUL), "CloudFileNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF0BUL), "CloudFileInvalidRequest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF0CUL), "CloudFileReadOnlyVolume" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF0DUL), "CloudFileConnectedProviderOnly" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF0EUL), "CloudFileValidationFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF0FUL), "CloudFileAuthenticationFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF10UL), "CloudFileInsufficientResources" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF11UL), "CloudFileNetworkUnavailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF12UL), "CloudFileUnsuccessful" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF13UL), "CloudFileNotUnderSyncRoot" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF14UL), "CloudFileInUse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF15UL), "CloudFilePinned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF16UL), "CloudFileRequestAborted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF17UL), "CloudFilePropertyCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF18UL), "CloudFileAccessDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF19UL), "CloudFileIncompatibleHardlinks" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF1AUL), "CloudFilePropertyLockConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF1BUL), "CloudFileRequestCanceled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF1DUL), "CloudFileProviderTerminated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF1EUL), "NotACloudSyncRoot" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF1FUL), "CloudFileRequestTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF20UL), "CloudFileDehydrationDisallowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF21UL), "CloudFileUsMessageTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000CF22UL), "CloudFileHydrationNotAvailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000F500UL), "FileSnapInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000F501UL), "FileSnapUserSectionNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000F502UL), "FileSnapModifyNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000F503UL), "FileSnapIoNotCoordinated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000F504UL), "FileSnapUnexpectedError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC000F505UL), "FileSnapInvalidParameter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0010001UL), "DbgNoStateChange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0010002UL), "DbgAppNotIdle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020001UL), "RpcNtInvalidStringBinding" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020002UL), "RpcNtWrongKindOfBinding" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020003UL), "RpcNtInvalidBinding" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020004UL), "RpcNtProtseqNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020005UL), "RpcNtInvalidRpcProtseq" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020006UL), "RpcNtInvalidStringUuid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020007UL), "RpcNtInvalidEndpointFormat" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020008UL), "RpcNtInvalidNetAddr" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020009UL), "RpcNtNoEndpointFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002000AUL), "RpcNtInvalidTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002000BUL), "RpcNtObjectNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002000CUL), "RpcNtAlreadyRegistered" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002000DUL), "RpcNtTypeAlreadyRegistered" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002000EUL), "RpcNtAlreadyListening" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002000FUL), "RpcNtNoProtseqsRegistered" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020010UL), "RpcNtNotListening" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020011UL), "RpcNtUnknownMgrType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020012UL), "RpcNtUnknownIf" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020013UL), "RpcNtNoBindings" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020014UL), "RpcNtNoProtseqs" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020015UL), "RpcNtCantCreateEndpoint" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020016UL), "RpcNtOutOfResources" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020017UL), "RpcNtServerUnavailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020018UL), "RpcNtServerTooBusy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020019UL), "RpcNtInvalidNetworkOptions" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002001AUL), "RpcNtNoCallActive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002001BUL), "RpcNtCallFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002001CUL), "RpcNtCallFailedDne" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002001DUL), "RpcNtProtocolError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002001FUL), "RpcNtUnsupportedTransSyn" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020021UL), "RpcNtUnsupportedType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020022UL), "RpcNtInvalidTag" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020023UL), "RpcNtInvalidBound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020024UL), "RpcNtNoEntryName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020025UL), "RpcNtInvalidNameSyntax" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020026UL), "RpcNtUnsupportedNameSyntax" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020028UL), "RpcNtUuidNoAddress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020029UL), "RpcNtDuplicateEndpoint" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002002AUL), "RpcNtUnknownAuthnType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002002BUL), "RpcNtMaxCallsTooSmall" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002002CUL), "RpcNtStringTooLong" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002002DUL), "RpcNtProtseqNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002002EUL), "RpcNtProcnumOutOfRange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002002FUL), "RpcNtBindingHasNoAuth" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020030UL), "RpcNtUnknownAuthnService" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020031UL), "RpcNtUnknownAuthnLevel" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020032UL), "RpcNtInvalidAuthIdentity" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020033UL), "RpcNtUnknownAuthzService" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020034UL), "EptNtInvalidEntry" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020035UL), "EptNtCantPerformOp" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020036UL), "EptNtNotRegistered" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020037UL), "RpcNtNothingToExport" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020038UL), "RpcNtIncompleteName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020039UL), "RpcNtInvalidVersOption" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002003AUL), "RpcNtNoMoreMembers" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002003BUL), "RpcNtNotAllObjsUnexported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002003CUL), "RpcNtInterfaceNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002003DUL), "RpcNtEntryAlreadyExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002003EUL), "RpcNtEntryNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002003FUL), "RpcNtNameServiceUnavailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020040UL), "RpcNtInvalidNafId" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020041UL), "RpcNtCannotSupport" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020042UL), "RpcNtNoContextAvailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020043UL), "RpcNtInternalError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020044UL), "RpcNtZeroDivide" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020045UL), "RpcNtAddressError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020046UL), "RpcNtFpDivZero" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020047UL), "RpcNtFpUnderflow" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020048UL), "RpcNtFpOverflow" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020049UL), "RpcNtCallInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002004AUL), "RpcNtNoMoreBindings" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002004BUL), "RpcNtGroupMemberNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002004CUL), "EptNtCantCreate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002004DUL), "RpcNtInvalidObject" },
    NtStatusEntry{ static_cast<NtStatus>(0xC002004FUL), "RpcNtNoInterfaces" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020050UL), "RpcNtCallCancelled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020051UL), "RpcNtBindingIncomplete" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020052UL), "RpcNtCommFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020053UL), "RpcNtUnsupportedAuthnLevel" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020054UL), "RpcNtNoPrincName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020055UL), "RpcNtNotRpcError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020057UL), "RpcNtSecPkgError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020058UL), "RpcNtNotCancelled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020062UL), "RpcNtInvalidAsyncHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020063UL), "RpcNtInvalidAsyncCall" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020064UL), "RpcNtProxyAccessDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0020065UL), "RpcNtCookieAuthFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0030001UL), "RpcNtNoMoreEntries" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0030002UL), "RpcNtSsCharTransOpenFail" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0030003UL), "RpcNtSsCharTransShortFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0030004UL), "RpcNtSsInNullContext" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0030005UL), "RpcNtSsContextMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0030006UL), "RpcNtSsContextDamaged" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0030007UL), "RpcNtSsHandlesMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0030008UL), "RpcNtSsCannotGetCallHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0030009UL), "RpcNtNullRefPointer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC003000AUL), "RpcNtEnumValueOutOfRange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC003000BUL), "RpcNtByteCountTooSmall" },
    NtStatusEntry{ static_cast<NtStatus>(0xC003000CUL), "RpcNtBadStubData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0030059UL), "RpcNtInvalidEsAction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC003005AUL), "RpcNtWrongEsVersion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC003005BUL), "RpcNtWrongStubVersion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC003005CUL), "RpcNtInvalidPipeObject" },
    NtStatusEntry{ static_cast<NtStatus>(0xC003005DUL), "RpcNtInvalidPipeOperation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC003005EUL), "RpcNtWrongPipeVersion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC003005FUL), "RpcNtPipeClosed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0030060UL), "RpcNtPipeDisciplineError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0030061UL), "RpcNtPipeEmpty" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0040035UL), "PnpBadMpsTable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0040036UL), "PnpTranslationFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0040037UL), "PnpIrqTranslationFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0040038UL), "PnpInvalidId" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0040039UL), "IoReissueAsCached" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0048550UL), "AadCloudapEApnonceInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0048551UL), "AadCloudapEBadDeviceAccessTokenFormat" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0048552UL), "AadCloudapEAssertionMalformed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0048553UL), "AadCloudapEInvalidTenant" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0048554UL), "AadCloudapEInvalidDevice" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0048556UL), "AadCloudapEInvalidAccessToken" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0048557UL), "AadCloudapEInvalidBindingKeyId" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0048559UL), "AadCloudapECantFindRootCert" },
    NtStatusEntry{ static_cast<NtStatus>(0xC004855AUL), "AadCloudapEAssertionInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC004855BUL), "AadCloudapECallerMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0001UL), "CtxWinstationNameInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0002UL), "CtxInvalidPd" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0003UL), "CtxPdNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0006UL), "CtxClosePending" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0007UL), "CtxNoOutbuf" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0008UL), "CtxModemInfNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0009UL), "CtxInvalidModemname" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A000AUL), "CtxResponseError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A000BUL), "CtxModemResponseTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A000CUL), "CtxModemResponseNoCarrier" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A000DUL), "CtxModemResponseNoDialtone" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A000EUL), "CtxModemResponseBusy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A000FUL), "CtxModemResponseVoice" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0010UL), "CtxTdError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0012UL), "CtxLicenseClientInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0013UL), "CtxLicenseNotAvailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0014UL), "CtxLicenseExpired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0015UL), "CtxWinstationNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0016UL), "CtxWinstationNameCollision" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0017UL), "CtxWinstationBusy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0018UL), "CtxBadVideoMode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0022UL), "CtxGraphicsInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0024UL), "CtxNotConsole" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0026UL), "CtxClientQueryTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0027UL), "CtxConsoleDisconnect" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0028UL), "CtxConsoleConnect" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A002AUL), "CtxShadowDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A002BUL), "CtxWinstationAccessDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A002EUL), "CtxInvalidWd" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A002FUL), "CtxWdNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0030UL), "CtxShadowInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0031UL), "CtxShadowDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0032UL), "RdpProtocolError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0033UL), "CtxClientLicenseNotSet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0034UL), "CtxClientLicenseInUse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0035UL), "CtxShadowEndedByModeChange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0036UL), "CtxShadowNotRunning" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0037UL), "CtxLogonDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0038UL), "CtxSecurityLayerError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A0039UL), "TsIncompatibleSessions" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00A003AUL), "TsVideoSubsystemError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00B0001UL), "MuiFileNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00B0002UL), "MuiInvalidFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00B0003UL), "MuiInvalidRcConfig" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00B0004UL), "MuiInvalidLocaleName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00B0005UL), "MuiInvalidUltimatefallbackName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00B0006UL), "MuiFileNotLoaded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC00B0007UL), "ResourceEnumUserStop" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130001UL), "ClusterInvalidNode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130002UL), "ClusterNodeExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130003UL), "ClusterJoinInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130004UL), "ClusterNodeNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130005UL), "ClusterLocalNodeNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130006UL), "ClusterNetworkExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130007UL), "ClusterNetworkNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130008UL), "ClusterNetinterfaceExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130009UL), "ClusterNetinterfaceNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC013000AUL), "ClusterInvalidRequest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC013000BUL), "ClusterInvalidNetworkProvider" },
    NtStatusEntry{ static_cast<NtStatus>(0xC013000CUL), "ClusterNodeDown" },
    NtStatusEntry{ static_cast<NtStatus>(0xC013000DUL), "ClusterNodeUnreachable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC013000EUL), "ClusterNodeNotMember" },
    NtStatusEntry{ static_cast<NtStatus>(0xC013000FUL), "ClusterJoinNotInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130010UL), "ClusterInvalidNetwork" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130011UL), "ClusterNoNetAdapters" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130012UL), "ClusterNodeUp" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130013UL), "ClusterNodePaused" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130014UL), "ClusterNodeNotPaused" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130015UL), "ClusterNoSecurityContext" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130016UL), "ClusterNetworkNotInternal" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130017UL), "ClusterPoisoned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130018UL), "ClusterNonCsvPath" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130019UL), "ClusterCsvVolumeNotLocal" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130020UL), "ClusterCsvReadOplockBreakInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130021UL), "ClusterCsvAutoPauseError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130022UL), "ClusterCsvRedirected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130023UL), "ClusterCsvNotRedirected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130024UL), "ClusterCsvVolumeDraining" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130025UL), "ClusterCsvSnapshotCreationInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130026UL), "ClusterCsvVolumeDrainingSucceededDownlevel" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130027UL), "ClusterCsvNoSnapshots" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130028UL), "CsvIoPauseTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130029UL), "ClusterCsvInvalidHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130030UL), "ClusterCsvSupportedOnlyOnCoordinator" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0130031UL), "ClusterCamTicketReplayDetected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140001UL), "AcpiInvalidOpcode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140002UL), "AcpiStackOverflow" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140003UL), "AcpiAssertFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140004UL), "AcpiInvalidIndex" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140005UL), "AcpiInvalidArgument" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140006UL), "AcpiFatal" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140007UL), "AcpiInvalidSupername" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140008UL), "AcpiInvalidArgtype" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140009UL), "AcpiInvalidObjtype" },
    NtStatusEntry{ static_cast<NtStatus>(0xC014000AUL), "AcpiInvalidTargettype" },
    NtStatusEntry{ static_cast<NtStatus>(0xC014000BUL), "AcpiIncorrectArgumentCount" },
    NtStatusEntry{ static_cast<NtStatus>(0xC014000CUL), "AcpiAddressNotMapped" },
    NtStatusEntry{ static_cast<NtStatus>(0xC014000DUL), "AcpiInvalidEventtype" },
    NtStatusEntry{ static_cast<NtStatus>(0xC014000EUL), "AcpiHandlerCollision" },
    NtStatusEntry{ static_cast<NtStatus>(0xC014000FUL), "AcpiInvalidData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140010UL), "AcpiInvalidRegion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140011UL), "AcpiInvalidAccessSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140012UL), "AcpiAcquireGlobalLock" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140013UL), "AcpiAlreadyInitialized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140014UL), "AcpiNotInitialized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140015UL), "AcpiInvalidMutexLevel" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140016UL), "AcpiMutexNotOwned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140017UL), "AcpiMutexNotOwner" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140018UL), "AcpiRsAccess" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140019UL), "AcpiInvalidTable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140020UL), "AcpiRegHandlerFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0140021UL), "AcpiPowerRequestFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150001UL), "SxsSectionNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150002UL), "SxsCantGenActctx" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150003UL), "SxsInvalidActctxdataFormat" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150004UL), "SxsAssemblyNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150005UL), "SxsManifestFormatError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150006UL), "SxsManifestParseError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150007UL), "SxsActivationContextDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150008UL), "SxsKeyNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150009UL), "SxsVersionConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC015000AUL), "SxsWrongSectionType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC015000BUL), "SxsThreadQueriesDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC015000CUL), "SxsAssemblyMissing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC015000EUL), "SxsProcessDefaultAlreadySet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC015000FUL), "SxsEarlyDeactivation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150010UL), "SxsInvalidDeactivation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150011UL), "SxsMultipleDeactivation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150012UL), "SxsSystemDefaultActivationContextEmpty" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150013UL), "SxsProcessTerminationRequested" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150014UL), "SxsCorruptActivationStack" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150015UL), "SxsCorruption" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150016UL), "SxsInvalidIdentityAttributeValue" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150017UL), "SxsInvalidIdentityAttributeName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150018UL), "SxsIdentityDuplicateAttribute" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150019UL), "SxsIdentityParseError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC015001AUL), "SxsComponentStoreCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC015001BUL), "SxsFileHashMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC015001CUL), "SxsManifestIdentitySameButContentsDifferent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC015001DUL), "SxsIdentitiesDifferent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC015001EUL), "SxsAssemblyIsNotADeployment" },
    NtStatusEntry{ static_cast<NtStatus>(0xC015001FUL), "SxsFileNotPartOfAssembly" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150020UL), "AdvancedInstallerFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150021UL), "XmlEncodingMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150022UL), "SxsManifestTooBig" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150023UL), "SxsSettingNotRegistered" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150024UL), "SxsTransactionClosureIncomplete" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150025UL), "SmiPrimitiveInstallerFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150026UL), "GenericCommandFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0150027UL), "SxsFileHashMissing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190001UL), "TransactionalConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190002UL), "InvalidTransaction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190003UL), "TransactionNotActive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190004UL), "TmInitializationFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190005UL), "RmNotActive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190006UL), "RmMetadataCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190007UL), "TransactionNotJoined" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190008UL), "DirectoryNotRm" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019000AUL), "TransactionsUnsupportedRemote" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019000BUL), "LogResizeInvalidSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019000CUL), "RemoteFileVersionMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019000FUL), "CrmProtocolAlreadyExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190010UL), "TransactionPropagationFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190011UL), "CrmProtocolNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190012UL), "TransactionSuperiorExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190013UL), "TransactionRequestNotValid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190014UL), "TransactionNotRequested" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190015UL), "TransactionAlreadyAborted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190016UL), "TransactionAlreadyCommitted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190017UL), "TransactionInvalidMarshallBuffer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190018UL), "CurrentTransactionNotValid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190019UL), "LogGrowthFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190021UL), "ObjectNoLongerExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190022UL), "StreamMiniversionNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190023UL), "StreamMiniversionNotValid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190024UL), "MiniversionInaccessibleFromSpecifiedTransaction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190025UL), "CantOpenMiniversionWithModifyIntent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190026UL), "CantCreateMoreStreamMiniversions" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190028UL), "HandleNoLongerValid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190030UL), "LogCorruptionDetected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190032UL), "RmDisconnected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190033UL), "EnlistmentNotSuperior" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190036UL), "FileIdentityNotPersistent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190037UL), "CantBreakTransactionalDependency" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190038UL), "CantCrossRmBoundary" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190039UL), "TxfDirNotEmpty" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019003AUL), "IndoubtTransactionsExist" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019003BUL), "TmVolatile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019003CUL), "RollbackTimerExpired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019003DUL), "TxfAttributeCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019003EUL), "EfsNotAllowedInTransaction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019003FUL), "TransactionalOpenNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190040UL), "TransactedMappingUnsupportedRemote" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190043UL), "TransactionRequiredPromotion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190044UL), "CannotExecuteFileInTransaction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190045UL), "TransactionsNotFrozen" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190046UL), "TransactionFreezeInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190047UL), "NotSnapshotVolume" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190048UL), "NoSavepointWithOpenFiles" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190049UL), "SparseNotAllowedInTransaction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019004AUL), "TmIdentityMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019004BUL), "FloatedSection" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019004CUL), "CannotAcceptTransactedWork" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019004DUL), "CannotAbortTransactions" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019004EUL), "TransactionNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019004FUL), "ResourcemanagerNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190050UL), "EnlistmentNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190051UL), "TransactionmanagerNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190052UL), "TransactionmanagerNotOnline" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190053UL), "TransactionmanagerRecoveryNameCollision" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190054UL), "TransactionNotRoot" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190055UL), "TransactionObjectExpired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190056UL), "CompressionNotAllowedInTransaction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190057UL), "TransactionResponseNotEnlisted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190058UL), "TransactionRecordTooLong" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190059UL), "NoLinkTrackingInTransaction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019005AUL), "OperationNotSupportedInTransaction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019005BUL), "TransactionIntegrityViolated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019005CUL), "TransactionmanagerIdentityMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019005DUL), "RmCannotBeFrozenForSnapshot" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019005EUL), "TransactionMustWritethrough" },
    NtStatusEntry{ static_cast<NtStatus>(0xC019005FUL), "TransactionNoSuperior" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190060UL), "ExpiredHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190061UL), "TransactionNotEnlisted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0190062UL), "EnlistmentNotInitialized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0001UL), "LogSectorInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0002UL), "LogSectorParityInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0003UL), "LogSectorRemapped" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0004UL), "LogBlockIncomplete" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0005UL), "LogInvalidRange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0006UL), "LogBlocksExhausted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0007UL), "LogReadContextInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0008UL), "LogRestartInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0009UL), "LogBlockVersion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A000AUL), "LogBlockInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A000BUL), "LogReadModeInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A000DUL), "LogMetadataCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A000EUL), "LogMetadataInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A000FUL), "LogMetadataInconsistent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0010UL), "LogReservationInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0011UL), "LogCantDelete" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0012UL), "LogContainerLimitExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0013UL), "LogStartOfLog" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0014UL), "LogPolicyAlreadyInstalled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0015UL), "LogPolicyNotInstalled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0016UL), "LogPolicyInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0017UL), "LogPolicyConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0018UL), "LogPinnedArchiveTail" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0019UL), "LogRecordNonexistent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A001AUL), "LogRecordsReservedInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A001BUL), "LogSpaceReservedInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A001CUL), "LogTailInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A001DUL), "LogFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A001EUL), "LogMultiplexed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A001FUL), "LogDedicated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0020UL), "LogArchiveNotInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0021UL), "LogArchiveInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0022UL), "LogEphemeral" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0023UL), "LogNotEnoughContainers" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0024UL), "LogClientAlreadyRegistered" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0025UL), "LogClientNotRegistered" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0026UL), "LogFullHandlerInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0027UL), "LogContainerReadFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0028UL), "LogContainerWriteFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0029UL), "LogContainerOpenFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A002AUL), "LogContainerStateInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A002BUL), "LogStateInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A002CUL), "LogPinned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A002DUL), "LogMetadataFlushFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A002EUL), "LogInconsistentSecurity" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A002FUL), "LogAppendedFlushFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01A0030UL), "LogPinnedReservation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01B00EAUL), "VideoHungDisplayDriverThread" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0001UL), "FltNoHandlerDefined" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0002UL), "FltContextAlreadyDefined" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0003UL), "FltInvalidAsynchronousRequest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0004UL), "FltDisallowFastIo" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0005UL), "FltInvalidNameRequest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0006UL), "FltNotSafeToPostOperation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0007UL), "FltNotInitialized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0008UL), "FltFilterNotReady" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0009UL), "FltPostOperationCleanup" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C000AUL), "FltInternalError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C000BUL), "FltDeletingObject" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C000CUL), "FltMustBeNonpagedPool" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C000DUL), "FltDuplicateEntry" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C000EUL), "FltCbdqDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C000FUL), "FltDoNotAttach" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0010UL), "FltDoNotDetach" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0011UL), "FltInstanceAltitudeCollision" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0012UL), "FltInstanceNameCollision" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0013UL), "FltFilterNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0014UL), "FltVolumeNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0015UL), "FltInstanceNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0016UL), "FltContextAllocationNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0017UL), "FltInvalidContextRegistration" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0018UL), "FltNameCacheMiss" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0019UL), "FltNoDeviceObject" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C001AUL), "FltVolumeAlreadyMounted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C001BUL), "FltAlreadyEnlisted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C001CUL), "FltContextAlreadyLinked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0020UL), "FltNoWaiterForReply" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0023UL), "FltRegistrationBusy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01C0024UL), "FltWcosNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01D0001UL), "MonitorNoDescriptor" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01D0002UL), "MonitorUnknownDescriptorFormat" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01D0003UL), "MonitorInvalidDescriptorChecksum" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01D0004UL), "MonitorInvalidStandardTimingBlock" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01D0005UL), "MonitorWmiDatablockRegistrationFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01D0006UL), "MonitorInvalidSerialNumberMondscBlock" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01D0007UL), "MonitorInvalidUserFriendlyMondscBlock" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01D0008UL), "MonitorNoMoreDescriptorData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01D0009UL), "MonitorInvalidDetailedTimingBlock" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01D000AUL), "MonitorInvalidManufactureDate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0000UL), "GraphicsNotExclusiveModeOwner" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0001UL), "GraphicsInsufficientDmaBuffer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0002UL), "GraphicsInvalidDisplayAdapter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0003UL), "GraphicsAdapterWasReset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0004UL), "GraphicsInvalidDriverModel" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0005UL), "GraphicsPresentModeChanged" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0006UL), "GraphicsPresentOccluded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0007UL), "GraphicsPresentDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0008UL), "GraphicsCannotcolorconvert" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0009UL), "GraphicsDriverMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E000BUL), "GraphicsPresentRedirectionDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E000CUL), "GraphicsPresentUnoccluded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E000DUL), "GraphicsWindowdcNotAvailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E000EUL), "GraphicsWindowlessPresentDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E000FUL), "GraphicsPresentInvalidWindow" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0010UL), "GraphicsPresentBufferNotBound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0011UL), "GraphicsVailStateChanged" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0012UL), "GraphicsIndirectDisplayAbandonSwapchain" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0013UL), "GraphicsIndirectDisplayDeviceStopped" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0018UL), "GraphicsMpoAllocationUnpinned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0019UL), "GraphicsSetdisplaymodeRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0100UL), "GraphicsNoVideoMemory" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0101UL), "GraphicsCantLockMemory" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0102UL), "GraphicsAllocationBusy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0103UL), "GraphicsTooManyReferences" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0104UL), "GraphicsTryAgainLater" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0105UL), "GraphicsTryAgainNow" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0106UL), "GraphicsAllocationInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0107UL), "GraphicsUnswizzlingApertureUnavailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0108UL), "GraphicsUnswizzlingApertureUnsupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0109UL), "GraphicsCantEvictPinnedAllocation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0110UL), "GraphicsInvalidAllocationUsage" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0111UL), "GraphicsCantRenderLockedAllocation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0112UL), "GraphicsAllocationClosed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0113UL), "GraphicsInvalidAllocationInstance" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0114UL), "GraphicsInvalidAllocationHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0115UL), "GraphicsWrongAllocationDevice" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0116UL), "GraphicsAllocationContentLost" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0200UL), "GraphicsGpuExceptionOnDevice" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0300UL), "GraphicsInvalidVidpnTopology" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0301UL), "GraphicsVidpnTopologyNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0302UL), "GraphicsVidpnTopologyCurrentlyNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0303UL), "GraphicsInvalidVidpn" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0304UL), "GraphicsInvalidVideoPresentSource" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0305UL), "GraphicsInvalidVideoPresentTarget" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0306UL), "GraphicsVidpnModalityNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0308UL), "GraphicsInvalidVidpnSourcemodeset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0309UL), "GraphicsInvalidVidpnTargetmodeset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E030AUL), "GraphicsInvalidFrequency" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E030BUL), "GraphicsInvalidActiveRegion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E030CUL), "GraphicsInvalidTotalRegion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0310UL), "GraphicsInvalidVideoPresentSourceMode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0311UL), "GraphicsInvalidVideoPresentTargetMode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0312UL), "GraphicsPinnedModeMustRemainInSet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0313UL), "GraphicsPathAlreadyInTopology" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0314UL), "GraphicsModeAlreadyInModeset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0315UL), "GraphicsInvalidVideopresentsourceset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0316UL), "GraphicsInvalidVideopresenttargetset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0317UL), "GraphicsSourceAlreadyInSet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0318UL), "GraphicsTargetAlreadyInSet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0319UL), "GraphicsInvalidVidpnPresentPath" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E031AUL), "GraphicsNoRecommendedVidpnTopology" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E031BUL), "GraphicsInvalidMonitorFrequencyrangeset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E031CUL), "GraphicsInvalidMonitorFrequencyrange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E031DUL), "GraphicsFrequencyrangeNotInSet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E031FUL), "GraphicsFrequencyrangeAlreadyInSet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0320UL), "GraphicsStaleModeset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0321UL), "GraphicsInvalidMonitorSourcemodeset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0322UL), "GraphicsInvalidMonitorSourceMode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0323UL), "GraphicsNoRecommendedFunctionalVidpn" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0324UL), "GraphicsModeIdMustBeUnique" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0325UL), "GraphicsEmptyAdapterMonitorModeSupportIntersection" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0326UL), "GraphicsVideoPresentTargetsLessThanSources" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0327UL), "GraphicsPathNotInTopology" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0328UL), "GraphicsAdapterMustHaveAtLeastOneSource" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0329UL), "GraphicsAdapterMustHaveAtLeastOneTarget" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E032AUL), "GraphicsInvalidMonitordescriptorset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E032BUL), "GraphicsInvalidMonitordescriptor" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E032CUL), "GraphicsMonitordescriptorNotInSet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E032DUL), "GraphicsMonitordescriptorAlreadyInSet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E032EUL), "GraphicsMonitordescriptorIdMustBeUnique" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E032FUL), "GraphicsInvalidVidpnTargetSubsetType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0330UL), "GraphicsResourcesNotRelated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0331UL), "GraphicsSourceIdMustBeUnique" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0332UL), "GraphicsTargetIdMustBeUnique" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0333UL), "GraphicsNoAvailableVidpnTarget" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0334UL), "GraphicsMonitorCouldNotBeAssociatedWithAdapter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0335UL), "GraphicsNoVidpnmgr" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0336UL), "GraphicsNoActiveVidpn" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0337UL), "GraphicsStaleVidpnTopology" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0338UL), "GraphicsMonitorNotConnected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0339UL), "GraphicsSourceNotInTopology" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E033AUL), "GraphicsInvalidPrimarysurfaceSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E033BUL), "GraphicsInvalidVisibleregionSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E033CUL), "GraphicsInvalidStride" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E033DUL), "GraphicsInvalidPixelformat" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E033EUL), "GraphicsInvalidColorbasis" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E033FUL), "GraphicsInvalidPixelvalueaccessmode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0340UL), "GraphicsTargetNotInTopology" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0341UL), "GraphicsNoDisplayModeManagementSupport" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0342UL), "GraphicsVidpnSourceInUse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0343UL), "GraphicsCantAccessActiveVidpn" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0344UL), "GraphicsInvalidPathImportanceOrdinal" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0345UL), "GraphicsInvalidPathContentGeometryTransformation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0346UL), "GraphicsPathContentGeometryTransformationNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0347UL), "GraphicsInvalidGammaRamp" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0348UL), "GraphicsGammaRampNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0349UL), "GraphicsMultisamplingNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E034AUL), "GraphicsModeNotInModeset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E034DUL), "GraphicsInvalidVidpnTopologyRecommendationReason" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E034EUL), "GraphicsInvalidPathContentType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E034FUL), "GraphicsInvalidCopyprotectionType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0350UL), "GraphicsUnassignedModesetAlreadyExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0352UL), "GraphicsInvalidScanlineOrdering" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0353UL), "GraphicsTopologyChangesNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0354UL), "GraphicsNoAvailableImportanceOrdinals" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0355UL), "GraphicsIncompatiblePrivateFormat" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0356UL), "GraphicsInvalidModePruningAlgorithm" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0357UL), "GraphicsInvalidMonitorCapabilityOrigin" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0358UL), "GraphicsInvalidMonitorFrequencyrangeConstraint" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0359UL), "GraphicsMaxNumPathsReached" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E035AUL), "GraphicsCancelVidpnTopologyAugmentation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E035BUL), "GraphicsInvalidClientType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E035CUL), "GraphicsClientvidpnNotSet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0400UL), "GraphicsSpecifiedChildAlreadyConnected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0401UL), "GraphicsChildDescriptorNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0430UL), "GraphicsNotALinkedAdapter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0431UL), "GraphicsLeadlinkNotEnumerated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0432UL), "GraphicsChainlinksNotEnumerated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0433UL), "GraphicsAdapterChainNotReady" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0434UL), "GraphicsChainlinksNotStarted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0435UL), "GraphicsChainlinksNotPoweredOn" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0436UL), "GraphicsInconsistentDeviceLinkState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0438UL), "GraphicsNotPostDeviceDriver" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E043BUL), "GraphicsAdapterAccessNotExcluded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0500UL), "GraphicsOpmNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0501UL), "GraphicsCoppNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0502UL), "GraphicsUabNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0503UL), "GraphicsOpmInvalidEncryptedParameters" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0505UL), "GraphicsOpmNoProtectedOutputsExist" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E050BUL), "GraphicsOpmInternalError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E050CUL), "GraphicsOpmInvalidHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E050EUL), "GraphicsPvpInvalidCertificateLength" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E050FUL), "GraphicsOpmSpanningModeEnabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0510UL), "GraphicsOpmTheaterModeEnabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0511UL), "GraphicsPvpHfsFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0512UL), "GraphicsOpmInvalidSrm" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0513UL), "GraphicsOpmOutputDoesNotSupportHdcp" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0514UL), "GraphicsOpmOutputDoesNotSupportAcp" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0515UL), "GraphicsOpmOutputDoesNotSupportCgmsa" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0516UL), "GraphicsOpmHdcpSrmNeverSet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0517UL), "GraphicsOpmResolutionTooHigh" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0518UL), "GraphicsOpmAllHdcpHardwareAlreadyInUse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E051AUL), "GraphicsOpmProtectedOutputNoLongerExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E051CUL), "GraphicsOpmProtectedOutputDoesNotHaveCoppSemantics" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E051DUL), "GraphicsOpmInvalidInformationRequest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E051EUL), "GraphicsOpmDriverInternalError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E051FUL), "GraphicsOpmProtectedOutputDoesNotHaveOpmSemantics" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0520UL), "GraphicsOpmSignalingNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0521UL), "GraphicsOpmInvalidConfigurationRequest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0580UL), "GraphicsI2cNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0581UL), "GraphicsI2cDeviceDoesNotExist" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0582UL), "GraphicsI2cErrorTransmittingData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0583UL), "GraphicsI2cErrorReceivingData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0584UL), "GraphicsDdcciVcpNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0585UL), "GraphicsDdcciInvalidData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0586UL), "GraphicsDdcciMonitorReturnedInvalidTimingStatusByte" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0587UL), "GraphicsDdcciInvalidCapabilitiesString" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0588UL), "GraphicsMcaInternalError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0589UL), "GraphicsDdcciInvalidMessageCommand" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E058AUL), "GraphicsDdcciInvalidMessageLength" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E058BUL), "GraphicsDdcciInvalidMessageChecksum" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E058CUL), "GraphicsInvalidPhysicalMonitorHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E058DUL), "GraphicsMonitorNoLongerExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E05E0UL), "GraphicsOnlyConsoleSessionSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E05E1UL), "GraphicsNoDisplayDeviceCorrespondsToName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E05E2UL), "GraphicsDisplayDeviceNotAttachedToDesktop" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E05E3UL), "GraphicsMirroringDevicesNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E05E4UL), "GraphicsInvalidPointer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E05E5UL), "GraphicsNoMonitorsCorrespondToDisplayDevice" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E05E6UL), "GraphicsParameterArrayTooSmall" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E05E7UL), "GraphicsInternalError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E05E8UL), "GraphicsSessionTypeChangeInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0600UL), "GraphicsUnknownBiosFrameBufferNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01E0601UL), "GraphicsUefiFrameBufferNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01F0000UL), "CameraInvalidConfiguration" },
    NtStatusEntry{ static_cast<NtStatus>(0xC01F0001UL), "CameraInsufficientBandwidth" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210000UL), "FveLockedVolume" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210001UL), "FveNotEncrypted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210002UL), "FveBadInformation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210003UL), "FveTooSmall" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210004UL), "FveFailedWrongFs" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210005UL), "FveBadPartitionSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210006UL), "FveFsNotExtended" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210007UL), "FveFsMounted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210008UL), "FveNoLicense" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210009UL), "FveActionNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021000AUL), "FveBadData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021000BUL), "FveVolumeNotBound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021000CUL), "FveNotDataVolume" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021000DUL), "FveConvReadError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021000EUL), "FveConvWriteError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021000FUL), "FveOverlappedUpdate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210010UL), "FveFailedSectorSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210011UL), "FveFailedAuthentication" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210012UL), "FveNotOsVolume" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210013UL), "FveKeyfileNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210014UL), "FveKeyfileInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210015UL), "FveKeyfileNoVmk" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210016UL), "FveTpmDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210017UL), "FveTpmSrkAuthNotZero" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210018UL), "FveTpmInvalidPcr" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210019UL), "FveTpmNoVmk" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021001AUL), "FvePinInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021001BUL), "FveAuthInvalidApplication" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021001CUL), "FveAuthInvalidConfig" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021001DUL), "FveDebuggerEnabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021001EUL), "FveDryRunFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021001FUL), "FveBadMetadataPointer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210020UL), "FveOldMetadataCopy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210021UL), "FveRebootRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210022UL), "FveRawAccess" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210023UL), "FveRawBlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210024UL), "FveNoAutounlockMasterKey" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210025UL), "FveMorFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210026UL), "FveNoFeatureLicense" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210027UL), "FvePolicyUserDisableRdvNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210028UL), "FveConvRecoveryFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210029UL), "FveVirtualizedSpaceTooBig" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021002AUL), "FveInvalidDatumType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210030UL), "FveVolumeTooSmall" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210031UL), "FveEnhPinInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210032UL), "FveFullEncryptionNotAllowedOnTpStorage" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210033UL), "FveWipeNotAllowedOnTpStorage" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210034UL), "FveNotAllowedOnCsvStack" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210035UL), "FveNotAllowedOnCluster" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210036UL), "FveNotAllowedToUpgradeWhileConverting" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210037UL), "FveWipeCancelNotApplicable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210038UL), "FveEdriveDryRunFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210039UL), "FveSecurebootDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021003AUL), "FveSecurebootConfigChange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021003BUL), "FveDeviceLockedout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021003CUL), "FveVolumeExtendPreventsEowDecrypt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021003DUL), "FveNotDeVolume" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021003EUL), "FveProtectionDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021003FUL), "FveProtectionCannotBeDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210040UL), "FveOsvKsrNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210041UL), "FveEdriveBandEnumerationFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210042UL), "FvePolicyOnRdvExclusionList" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210043UL), "FveDatasetFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210044UL), "FveMetadataFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210045UL), "FveSuspendProtectionNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210046UL), "FveDatumPartiallyInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210047UL), "FveDatasetTpmDatumsInconsistent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210048UL), "FveSecureBootBindingsOutOfSync" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210049UL), "FveSecureBootBindingDataOutOfSync" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021004AUL), "FveOrphanedTpmBindingDatum" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021004BUL), "FveBadTpmDatumAssociation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021004CUL), "FveFinalTpmPcrValuesMatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021004DUL), "FveMatchingPcrsTpmFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021004EUL), "FveGeneralTpmFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021004FUL), "FveTpmNonexistent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210050UL), "FveNoPcrBootLockBoundary" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210051UL), "FvePcrBootLockBoundary" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210052UL), "FveFwUpdateTpmBindingsNotRefreshed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210053UL), "FveInvalidTpmBindingConfiguration" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210054UL), "FveTooManyTpmBindings" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210055UL), "FveTpmBindingAssociationFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210056UL), "FveOrphanedPcrDigestDatum" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210057UL), "FveHwAcceleratedEncryptionNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210058UL), "FveNoMatchingTpmBindings" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210059UL), "FveTpmpv2UsedFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021005AUL), "FveNoTpmBindings" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021005CUL), "FveFwUpdatePcrsBlock" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021005DUL), "FveFwUpdatePcrsNotExcluded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021005EUL), "FveFailedToUnwrapHwWrappedKey" },
    NtStatusEntry{ static_cast<NtStatus>(0xC021005FUL), "FveHardwareCryptoAcceleratorNotFipsCompliant" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210060UL), "FveHardwareCryptoKeyManagerNotFipsCompliant" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0210061UL), "FveTpmPcrsDoNotMatchLog" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220001UL), "FwpCalloutNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220002UL), "FwpConditionNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220003UL), "FwpFilterNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220004UL), "FwpLayerNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220005UL), "FwpProviderNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220006UL), "FwpProviderContextNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220007UL), "FwpSublayerNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220008UL), "FwpNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220009UL), "FwpAlreadyExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022000AUL), "FwpInUse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022000BUL), "FwpDynamicSessionInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022000CUL), "FwpWrongSession" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022000DUL), "FwpNoTxnInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022000EUL), "FwpTxnInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022000FUL), "FwpTxnAborted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220010UL), "FwpSessionAborted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220011UL), "FwpIncompatibleTxn" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220012UL), "FwpTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220013UL), "FwpNetEventsDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220014UL), "FwpIncompatibleLayer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220015UL), "FwpKmClientsOnly" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220016UL), "FwpLifetimeMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220017UL), "FwpBuiltinObject" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220018UL), "FwpTooManyCallouts" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220019UL), "FwpNotificationDropped" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022001AUL), "FwpTrafficMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022001BUL), "FwpIncompatibleSaState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022001CUL), "FwpNullPointer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022001DUL), "FwpInvalidEnumerator" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022001EUL), "FwpInvalidFlags" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022001FUL), "FwpInvalidNetMask" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220020UL), "FwpInvalidRange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220021UL), "FwpInvalidInterval" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220022UL), "FwpZeroLengthArray" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220023UL), "FwpNullDisplayName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220024UL), "FwpInvalidActionType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220025UL), "FwpInvalidWeight" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220026UL), "FwpMatchTypeMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220027UL), "FwpTypeMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220028UL), "FwpOutOfBounds" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220029UL), "FwpReserved" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022002AUL), "FwpDuplicateCondition" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022002BUL), "FwpDuplicateKeymod" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022002CUL), "FwpActionIncompatibleWithLayer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022002DUL), "FwpActionIncompatibleWithSublayer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022002EUL), "FwpContextIncompatibleWithLayer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022002FUL), "FwpContextIncompatibleWithCallout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220030UL), "FwpIncompatibleAuthMethod" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220031UL), "FwpIncompatibleDhGroup" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220032UL), "FwpEmNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220033UL), "FwpNeverMatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220034UL), "FwpProviderContextMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220035UL), "FwpInvalidParameter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220036UL), "FwpTooManySublayers" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220037UL), "FwpCalloutNotificationFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220038UL), "FwpInvalidAuthTransform" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220039UL), "FwpInvalidCipherTransform" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022003AUL), "FwpIncompatibleCipherTransform" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022003BUL), "FwpInvalidTransformCombination" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022003CUL), "FwpDuplicateAuthMethod" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022003DUL), "FwpInvalidTunnelEndpoint" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022003EUL), "FwpL2DriverNotReady" },
    NtStatusEntry{ static_cast<NtStatus>(0xC022003FUL), "FwpKeyDictatorAlreadyRegistered" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220040UL), "FwpKeyDictationInvalidKeyingMaterial" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220041UL), "FwpConnectionsDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220042UL), "FwpInvalidDnsName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220043UL), "FwpStillOn" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220044UL), "FwpIkeextNotRunning" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220100UL), "FwpTcpipNotReady" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220101UL), "FwpInjectHandleClosing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220102UL), "FwpInjectHandleStale" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220103UL), "FwpCannotPend" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0220104UL), "FwpDropNoicmp" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230002UL), "NdisClosing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230004UL), "NdisBadVersion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230005UL), "NdisBadCharacteristics" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230006UL), "NdisAdapterNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230007UL), "NdisOpenFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230008UL), "NdisDeviceFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230009UL), "NdisMulticastFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023000AUL), "NdisMulticastExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023000BUL), "NdisMulticastNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023000CUL), "NdisRequestAborted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023000DUL), "NdisResetInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023000FUL), "NdisInvalidPacket" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230010UL), "NdisInvalidDeviceRequest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230011UL), "NdisAdapterNotReady" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230014UL), "NdisInvalidLength" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230015UL), "NdisInvalidData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230016UL), "NdisBufferTooShort" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230017UL), "NdisInvalidOid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230018UL), "NdisAdapterRemoved" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230019UL), "NdisUnsupportedMedia" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023001AUL), "NdisGroupAddressInUse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023001BUL), "NdisFileNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023001CUL), "NdisErrorReadingFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023001DUL), "NdisAlreadyMapped" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023001EUL), "NdisResourceConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023001FUL), "NdisMediaDisconnected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230022UL), "NdisInvalidAddress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023002AUL), "NdisPaused" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023002BUL), "NdisInterfaceNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023002CUL), "NdisUnsupportedRevision" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023002DUL), "NdisInvalidPort" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023002EUL), "NdisInvalidPortState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023002FUL), "NdisLowPowerState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230030UL), "NdisReinitRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0230031UL), "NdisNoQueues" },
    NtStatusEntry{ static_cast<NtStatus>(0xC02300BBUL), "NdisNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC023100FUL), "NdisOffloadPolicy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0231012UL), "NdisOffloadConnectionRejected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0231013UL), "NdisOffloadPathRejected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0232000UL), "NdisDot11AutoConfigEnabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0232001UL), "NdisDot11MediaInUse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0232002UL), "NdisDot11PowerStateInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0232003UL), "NdisPmWolPatternListFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0232004UL), "NdisPmProtocolOffloadListFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0232005UL), "NdisDot11ApChannelCurrentlyNotAvailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0232006UL), "NdisDot11ApBandCurrentlyNotAvailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0232007UL), "NdisDot11ApChannelNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0232008UL), "NdisDot11ApBandNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0232009UL), "NdisDot11ApRadioRestriction" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0240000UL), "QuicHandshakeFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0240001UL), "QuicVerNegFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0240002UL), "QuicUserCanceled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0240003UL), "QuicInternalError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0240004UL), "QuicProtocolViolation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0240005UL), "QuicConnectionIdle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0240006UL), "QuicConnectionTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0240007UL), "QuicAlpnNegFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0240008UL), "QuicStreamLimitReached" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0240009UL), "QuicAlpnInUse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC024010AUL), "QuicTlsUnexpectedMessage" },
    NtStatusEntry{ static_cast<NtStatus>(0xC024012AUL), "QuicTlsBadCertificate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC024012BUL), "QuicTlsUnsupportedCertificate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC024012CUL), "QuicTlsCertificateRevoked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC024012DUL), "QuicTlsCertificateExpired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC024012EUL), "QuicTlsCertificateUnknown" },
    NtStatusEntry{ static_cast<NtStatus>(0xC024012FUL), "QuicTlsIllegalParameter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0240130UL), "QuicTlsUnknownCa" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0240131UL), "QuicTlsAccessDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0240147UL), "QuicTlsInsufficientSecurity" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0240150UL), "QuicTlsInternalError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC024015AUL), "QuicTlsUserCanceled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0240174UL), "QuicTlsCertificateRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290000UL), "TpmErrorMask" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290001UL), "TpmAuthfail" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290002UL), "TpmBadindex" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290003UL), "TpmBadParameter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290004UL), "TpmAuditfailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290005UL), "TpmClearDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290006UL), "TpmDeactivated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290007UL), "TpmDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290008UL), "TpmDisabledCmd" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290009UL), "TpmFail" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029000AUL), "TpmBadOrdinal" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029000BUL), "TpmInstallDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029000CUL), "TpmInvalidKeyhandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029000DUL), "TpmKeynotfound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029000EUL), "TpmInappropriateEnc" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029000FUL), "TpmMigratefail" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290010UL), "TpmInvalidPcrInfo" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290011UL), "TpmNospace" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290012UL), "TpmNosrk" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290013UL), "TpmNotsealedBlob" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290014UL), "TpmOwnerSet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290015UL), "TpmResources" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290016UL), "TpmShortrandom" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290017UL), "TpmSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290018UL), "TpmWrongpcrval" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290019UL), "TpmBadParamSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029001AUL), "TpmShaThread" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029001BUL), "TpmShaError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029001CUL), "TpmFailedselftest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029001DUL), "TpmAuth2fail" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029001EUL), "TpmBadtag" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029001FUL), "TpmIoerror" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290020UL), "TpmEncryptError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290021UL), "TpmDecryptError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290022UL), "TpmInvalidAuthhandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290023UL), "TpmNoEndorsement" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290024UL), "TpmInvalidKeyusage" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290025UL), "TpmWrongEntitytype" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290026UL), "TpmInvalidPostinit" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290027UL), "TpmInappropriateSig" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290028UL), "TpmBadKeyProperty" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290029UL), "TpmBadMigration" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029002AUL), "TpmBadScheme" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029002BUL), "TpmBadDatasize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029002CUL), "TpmBadMode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029002DUL), "TpmBadPresence" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029002EUL), "TpmBadVersion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029002FUL), "TpmNoWrapTransport" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290030UL), "TpmAuditfailUnsuccessful" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290031UL), "TpmAuditfailSuccessful" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290032UL), "TpmNotresetable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290033UL), "TpmNotlocal" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290034UL), "TpmBadType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290035UL), "TpmInvalidResource" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290036UL), "TpmNotfips" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290037UL), "TpmInvalidFamily" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290038UL), "TpmNoNvPermission" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290039UL), "TpmRequiresSign" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029003AUL), "TpmKeyNotsupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029003BUL), "TpmAuthConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029003CUL), "TpmAreaLocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029003DUL), "TpmBadLocality" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029003EUL), "TpmReadOnly" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029003FUL), "TpmPerNowrite" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290040UL), "TpmFamilycount" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290041UL), "TpmWriteLocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290042UL), "TpmBadAttributes" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290043UL), "TpmInvalidStructure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290044UL), "TpmKeyOwnerControl" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290045UL), "TpmBadCounter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290046UL), "TpmNotFullwrite" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290047UL), "TpmContextGap" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290048UL), "TpmMaxnvwrites" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290049UL), "TpmNooperator" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029004AUL), "TpmResourcemissing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029004BUL), "TpmDelegateLock" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029004CUL), "TpmDelegateFamily" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029004DUL), "TpmDelegateAdmin" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029004EUL), "TpmTransportNotexclusive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029004FUL), "TpmOwnerControl" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290050UL), "TpmDaaResources" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290051UL), "TpmDaaInputData0" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290052UL), "TpmDaaInputData1" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290053UL), "TpmDaaIssuerSettings" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290054UL), "TpmDaaTpmSettings" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290055UL), "TpmDaaStage" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290056UL), "TpmDaaIssuerValidity" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290057UL), "TpmDaaWrongW" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290058UL), "TpmBadHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290059UL), "TpmBadDelegate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029005AUL), "TpmBadcontext" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029005BUL), "TpmToomanycontexts" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029005CUL), "TpmMaTicketSignature" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029005DUL), "TpmMaDestination" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029005EUL), "TpmMaSource" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029005FUL), "TpmMaAuthority" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290061UL), "TpmPermanentek" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290062UL), "TpmBadSignature" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290063UL), "TpmNocontextspace" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290081UL), "Tpm20EAsymmetric" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290082UL), "Tpm20EAttributes" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290083UL), "Tpm20EHash" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290084UL), "Tpm20EValue" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290085UL), "Tpm20EHierarchy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290087UL), "Tpm20EKeySize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290088UL), "Tpm20EMgf" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290089UL), "Tpm20EMode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029008AUL), "Tpm20EType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029008BUL), "Tpm20EHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029008CUL), "Tpm20EKdf" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029008DUL), "Tpm20ERange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029008EUL), "Tpm20EAuthFail" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029008FUL), "Tpm20ENonce" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290090UL), "Tpm20EPp" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290092UL), "Tpm20EScheme" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290095UL), "Tpm20ESize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290096UL), "Tpm20ESymmetric" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290097UL), "Tpm20ETag" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290098UL), "Tpm20ESelector" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029009AUL), "Tpm20EInsufficient" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029009BUL), "Tpm20ESignature" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029009CUL), "Tpm20EKey" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029009DUL), "Tpm20EPolicyFail" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029009FUL), "Tpm20EIntegrity" },
    NtStatusEntry{ static_cast<NtStatus>(0xC02900A0UL), "Tpm20ETicket" },
    NtStatusEntry{ static_cast<NtStatus>(0xC02900A1UL), "Tpm20EReservedBits" },
    NtStatusEntry{ static_cast<NtStatus>(0xC02900A2UL), "Tpm20EBadAuth" },
    NtStatusEntry{ static_cast<NtStatus>(0xC02900A3UL), "Tpm20EExpired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC02900A4UL), "Tpm20EPolicyCc" },
    NtStatusEntry{ static_cast<NtStatus>(0xC02900A5UL), "Tpm20EBinding" },
    NtStatusEntry{ static_cast<NtStatus>(0xC02900A6UL), "Tpm20ECurve" },
    NtStatusEntry{ static_cast<NtStatus>(0xC02900A7UL), "Tpm20EEccPoint" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290100UL), "Tpm20EInitialize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290101UL), "Tpm20EFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290103UL), "Tpm20ESequence" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029010BUL), "Tpm20EPrivate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290119UL), "Tpm20EHmac" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290120UL), "Tpm20EDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290121UL), "Tpm20EExclusive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290123UL), "Tpm20EEccCurve" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290124UL), "Tpm20EAuthType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290125UL), "Tpm20EAuthMissing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290126UL), "Tpm20EPolicy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290127UL), "Tpm20EPcr" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290128UL), "Tpm20EPcrChanged" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029012DUL), "Tpm20EUpgrade" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029012EUL), "Tpm20ETooManyContexts" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029012FUL), "Tpm20EAuthUnavailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290130UL), "Tpm20EReboot" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290131UL), "Tpm20EUnbalanced" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290142UL), "Tpm20ECommandSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290143UL), "Tpm20ECommandCode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290144UL), "Tpm20EAuthsize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290145UL), "Tpm20EAuthContext" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290146UL), "Tpm20ENvRange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290147UL), "Tpm20ENvSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290148UL), "Tpm20ENvLocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290149UL), "Tpm20ENvAuthorization" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029014AUL), "Tpm20ENvUninitialized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029014BUL), "Tpm20ENvSpace" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029014CUL), "Tpm20ENvDefined" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290150UL), "Tpm20EBadContext" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290151UL), "Tpm20ECphash" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290152UL), "Tpm20EParent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290153UL), "Tpm20ENeedsTest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290154UL), "Tpm20ENoResult" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290155UL), "Tpm20ESensitive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290400UL), "TpmCommandBlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290401UL), "TpmInvalidHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290402UL), "TpmDuplicateVhandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290403UL), "TpmEmbeddedCommandBlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290404UL), "TpmEmbeddedCommandUnsupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290800UL), "TpmRetry" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290801UL), "TpmNeedsSelftest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290802UL), "TpmDoingSelftest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0290803UL), "TpmDefendLockRunning" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0291001UL), "TpmCommandCanceled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0291002UL), "TpmTooManyContexts" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0291003UL), "TpmNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0291004UL), "TpmAccessDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0291005UL), "TpmInsufficientBuffer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0291006UL), "TpmPpiFunctionUnsupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0291007UL), "TpmInExclusiveMode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0291008UL), "TpmRebootRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292000UL), "PcpErrorMask" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292001UL), "PcpDeviceNotReady" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292002UL), "PcpInvalidHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292003UL), "PcpInvalidParameter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292004UL), "PcpFlagNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292005UL), "PcpNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292006UL), "PcpBufferTooSmall" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292007UL), "PcpInternalError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292008UL), "PcpAuthenticationFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292009UL), "PcpAuthenticationIgnored" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029200AUL), "PcpPolicyNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029200BUL), "PcpProfileNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029200CUL), "PcpValidationFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029200DUL), "PcpDeviceNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029200EUL), "PcpWrongParent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029200FUL), "PcpKeyNotLoaded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292010UL), "PcpNoKeyCertification" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292011UL), "PcpKeyNotFinalized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292012UL), "PcpAttestationChallengeNotSet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292013UL), "PcpNotPcrBound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292014UL), "PcpKeyAlreadyFinalized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292015UL), "PcpKeyUsagePolicyNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292016UL), "PcpKeyUsagePolicyInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292017UL), "PcpSoftKeyError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292018UL), "PcpKeyNotAuthenticated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292019UL), "PcpKeyNotAik" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029201AUL), "PcpKeyNotSigningKey" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029201BUL), "PcpLockedOut" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029201CUL), "PcpClaimTypeNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029201DUL), "PcpTpmVersionNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029201EUL), "PcpBufferLengthMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC029201FUL), "PcpIfxRsaKeyCreationBlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292020UL), "PcpTicketMissing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292021UL), "PcpRawPolicyNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0292022UL), "PcpKeyHandleInvalidated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0293002UL), "RtpmNoResult" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0293003UL), "RtpmPcrReadIncomplete" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0293004UL), "RtpmInvalidContext" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0293005UL), "RtpmUnsupportedCmd" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0294000UL), "TpmZeroExhaustEnabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0295000UL), "DrtmEnvironmentUnsafe" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0295001UL), "DrtmNoDirectAuthForCurrentMle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350002UL), "HvInvalidHypercallCode" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350003UL), "HvInvalidHypercallInput" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350004UL), "HvInvalidAlignment" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350005UL), "HvInvalidParameter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350006UL), "HvAccessDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350007UL), "HvInvalidPartitionState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350008UL), "HvOperationDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350009UL), "HvUnknownProperty" },
    NtStatusEntry{ static_cast<NtStatus>(0xC035000AUL), "HvPropertyValueOutOfRange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC035000BUL), "HvInsufficientMemory" },
    NtStatusEntry{ static_cast<NtStatus>(0xC035000CUL), "HvPartitionTooDeep" },
    NtStatusEntry{ static_cast<NtStatus>(0xC035000DUL), "HvInvalidPartitionId" },
    NtStatusEntry{ static_cast<NtStatus>(0xC035000EUL), "HvInvalidVpIndex" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350011UL), "HvInvalidPortId" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350012UL), "HvInvalidConnectionId" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350013UL), "HvInsufficientBuffers" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350014UL), "HvNotAcknowledged" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350015UL), "HvInvalidVpState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350016UL), "HvAcknowledged" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350017UL), "HvInvalidSaveRestoreState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350018UL), "HvInvalidSynicState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350019UL), "HvObjectInUse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC035001AUL), "HvInvalidProximityDomainInfo" },
    NtStatusEntry{ static_cast<NtStatus>(0xC035001BUL), "HvNoData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC035001CUL), "HvInactive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC035001DUL), "HvNoResources" },
    NtStatusEntry{ static_cast<NtStatus>(0xC035001EUL), "HvFeatureUnavailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350033UL), "HvInsufficientBuffer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350038UL), "HvInsufficientDeviceDomains" },
    NtStatusEntry{ static_cast<NtStatus>(0xC035003CUL), "HvCpuidFeatureValidationError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC035003DUL), "HvCpuidXsaveFeatureValidationError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC035003EUL), "HvProcessorStartupTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC035003FUL), "HvSmxEnabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350041UL), "HvInvalidLpIndex" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350050UL), "HvInvalidRegisterValue" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350051UL), "HvInvalidVtlState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350055UL), "HvNxNotDetected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350057UL), "HvInvalidDeviceId" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350058UL), "HvInvalidDeviceState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350060UL), "HvPageRequestInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC035006FUL), "HvInvalidCpuGroupId" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350070UL), "HvInvalidCpuGroupState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350071UL), "HvOperationFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350072UL), "HvNotAllowedWithNestedVirtActive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350073UL), "HvInsufficientRootMemory" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350074UL), "HvEventBufferAlreadyFreed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350075UL), "HvInsufficientContiguousMemory" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350076UL), "HvDeviceNotInDomain" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350077UL), "HvNestedVmExit" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350079UL), "HvCallPending" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350080UL), "HvMsrAccessFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350081UL), "HvInsufficientMemoryMirroring" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350082UL), "HvInsufficientContiguousMemoryMirroring" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350083UL), "HvInsufficientContiguousRootMemory" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350084UL), "HvInsufficientRootMemoryMirroring" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350085UL), "HvInsufficientContiguousRootMemoryMirroring" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350086UL), "HvVtlAlreadyEnabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0350088UL), "HvSpdmRequest" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0351000UL), "HvNotPresent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0360001UL), "IpsecBadSpi" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0360002UL), "IpsecSaLifetimeExpired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0360003UL), "IpsecWrongSa" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0360004UL), "IpsecReplayCheckFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0360005UL), "IpsecInvalidPacket" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0360006UL), "IpsecIntegrityCheckFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0360007UL), "IpsecClearTextDrop" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0360008UL), "IpsecAuthFirewallDrop" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0360009UL), "IpsecThrottleDrop" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0368000UL), "IpsecDospBlock" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0368001UL), "IpsecDospReceivedMulticast" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0368002UL), "IpsecDospInvalidPacket" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0368003UL), "IpsecDospStateLookupFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0368004UL), "IpsecDospMaxEntries" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0368005UL), "IpsecDospKeymodNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0368006UL), "IpsecDospMaxPerIpRatelimitQueues" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370001UL), "VidDuplicateHandler" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370002UL), "VidTooManyHandlers" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370003UL), "VidQueueFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370004UL), "VidHandlerNotPresent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370005UL), "VidInvalidObjectName" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370006UL), "VidPartitionNameTooLong" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370007UL), "VidMessageQueueNameTooLong" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370008UL), "VidPartitionAlreadyExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370009UL), "VidPartitionDoesNotExist" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037000AUL), "VidPartitionNameNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037000BUL), "VidMessageQueueAlreadyExists" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037000CUL), "VidExceededMbpEntryMapLimit" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037000DUL), "VidMbStillReferenced" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037000EUL), "VidChildGpaPageSetCorrupted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037000FUL), "VidInvalidNumaSettings" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370010UL), "VidInvalidNumaNodeIndex" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370011UL), "VidNotificationQueueAlreadyAssociated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370012UL), "VidInvalidMemoryBlockHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370013UL), "VidPageRangeOverflow" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370014UL), "VidInvalidMessageQueueHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370015UL), "VidInvalidGpaRangeHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370016UL), "VidNoMemoryBlockNotificationQueue" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370017UL), "VidMemoryBlockLockCountExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370018UL), "VidInvalidPpmHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370019UL), "VidMbpsAreLocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037001AUL), "VidMessageQueueClosed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037001BUL), "VidVirtualProcessorLimitExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037001CUL), "VidStopPending" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037001DUL), "VidInvalidProcessorState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037001EUL), "VidExceededKmContextCountLimit" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037001FUL), "VidKmInterfaceAlreadyInitialized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370020UL), "VidMbPropertyAlreadySetReset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370021UL), "VidMmioRangeDestroyed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370022UL), "VidInvalidChildGpaPageSet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370023UL), "VidReservePageSetIsBeingUsed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370024UL), "VidReservePageSetTooSmall" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370025UL), "VidMbpAlreadyLockedUsingReservedPage" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370026UL), "VidMbpCountExceededLimit" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370027UL), "VidSavedStateCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370028UL), "VidSavedStateUnrecognizedItem" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370029UL), "VidSavedStateIncompatible" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037002AUL), "VidVtlAccessDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037002BUL), "VidInsufficientResourcesReserve" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037002CUL), "VidInsufficientResourcesPhysicalBuffer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037002DUL), "VidInsufficientResourcesHvDeposit" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037002EUL), "VidMemoryTypeNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC037002FUL), "VidInsufficientResourcesWithdraw" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370030UL), "VidProcessAlreadySet" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0370600UL), "DmOperationLimitExceeded" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380001UL), "VolmgrDatabaseFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380002UL), "VolmgrDiskConfigurationCorrupted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380003UL), "VolmgrDiskConfigurationNotInSync" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380004UL), "VolmgrPackConfigUpdateFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380005UL), "VolmgrDiskContainsNonSimpleVolume" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380006UL), "VolmgrDiskDuplicate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380007UL), "VolmgrDiskDynamic" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380008UL), "VolmgrDiskIdInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380009UL), "VolmgrDiskInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038000AUL), "VolmgrDiskLastVoter" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038000BUL), "VolmgrDiskLayoutInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038000CUL), "VolmgrDiskLayoutNonBasicBetweenBasicPartitions" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038000DUL), "VolmgrDiskLayoutNotCylinderAligned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038000EUL), "VolmgrDiskLayoutPartitionsTooSmall" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038000FUL), "VolmgrDiskLayoutPrimaryBetweenLogicalPartitions" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380010UL), "VolmgrDiskLayoutTooManyPartitions" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380011UL), "VolmgrDiskMissing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380012UL), "VolmgrDiskNotEmpty" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380013UL), "VolmgrDiskNotEnoughSpace" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380014UL), "VolmgrDiskRevectoringFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380015UL), "VolmgrDiskSectorSizeInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380016UL), "VolmgrDiskSetNotContained" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380017UL), "VolmgrDiskUsedByMultipleMembers" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380018UL), "VolmgrDiskUsedByMultiplePlexes" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380019UL), "VolmgrDynamicDiskNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038001AUL), "VolmgrExtentAlreadyUsed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038001BUL), "VolmgrExtentNotContiguous" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038001CUL), "VolmgrExtentNotInPublicRegion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038001DUL), "VolmgrExtentNotSectorAligned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038001EUL), "VolmgrExtentOverlapsEbrPartition" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038001FUL), "VolmgrExtentVolumeLengthsDoNotMatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380020UL), "VolmgrFaultTolerantNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380021UL), "VolmgrInterleaveLengthInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380022UL), "VolmgrMaximumRegisteredUsers" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380023UL), "VolmgrMemberInSync" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380024UL), "VolmgrMemberIndexDuplicate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380025UL), "VolmgrMemberIndexInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380026UL), "VolmgrMemberMissing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380027UL), "VolmgrMemberNotDetached" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380028UL), "VolmgrMemberRegenerating" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380029UL), "VolmgrAllDisksFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038002AUL), "VolmgrNoRegisteredUsers" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038002BUL), "VolmgrNoSuchUser" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038002CUL), "VolmgrNotificationReset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038002DUL), "VolmgrNumberOfMembersInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038002EUL), "VolmgrNumberOfPlexesInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038002FUL), "VolmgrPackDuplicate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380030UL), "VolmgrPackIdInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380031UL), "VolmgrPackInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380032UL), "VolmgrPackNameInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380033UL), "VolmgrPackOffline" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380034UL), "VolmgrPackHasQuorum" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380035UL), "VolmgrPackWithoutQuorum" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380036UL), "VolmgrPartitionStyleInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380037UL), "VolmgrPartitionUpdateFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380038UL), "VolmgrPlexInSync" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380039UL), "VolmgrPlexIndexDuplicate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038003AUL), "VolmgrPlexIndexInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038003BUL), "VolmgrPlexLastActive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038003CUL), "VolmgrPlexMissing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038003DUL), "VolmgrPlexRegenerating" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038003EUL), "VolmgrPlexTypeInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038003FUL), "VolmgrPlexNotRaid5" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380040UL), "VolmgrPlexNotSimple" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380041UL), "VolmgrStructureSizeInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380042UL), "VolmgrTooManyNotificationRequests" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380043UL), "VolmgrTransactionInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380044UL), "VolmgrUnexpectedDiskLayoutChange" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380045UL), "VolmgrVolumeContainsMissingDisk" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380046UL), "VolmgrVolumeIdInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380047UL), "VolmgrVolumeLengthInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380048UL), "VolmgrVolumeLengthNotSectorSizeMultiple" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380049UL), "VolmgrVolumeNotMirrored" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038004AUL), "VolmgrVolumeNotRetained" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038004BUL), "VolmgrVolumeOffline" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038004CUL), "VolmgrVolumeRetained" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038004DUL), "VolmgrNumberOfExtentsInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038004EUL), "VolmgrDifferentSectorSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038004FUL), "VolmgrBadBootDisk" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380050UL), "VolmgrPackConfigOffline" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380051UL), "VolmgrPackConfigOnline" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380052UL), "VolmgrNotPrimaryPack" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380053UL), "VolmgrPackLogUpdateFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380054UL), "VolmgrNumberOfDisksInPlexInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380055UL), "VolmgrNumberOfDisksInMemberInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380056UL), "VolmgrVolumeMirrored" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380057UL), "VolmgrPlexNotSimpleSpanned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380058UL), "VolmgrNoValidLogCopies" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0380059UL), "VolmgrPrimaryPackPresent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038005AUL), "VolmgrNumberOfDisksInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038005BUL), "VolmgrMirrorNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC038005CUL), "VolmgrRaid5NotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0390002UL), "BcdTooManyElements" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0001UL), "VhdDriveFooterMissing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0002UL), "VhdDriveFooterChecksumMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0003UL), "VhdDriveFooterCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0004UL), "VhdFormatUnknown" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0005UL), "VhdFormatUnsupportedVersion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0006UL), "VhdSparseHeaderChecksumMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0007UL), "VhdSparseHeaderUnsupportedVersion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0008UL), "VhdSparseHeaderCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0009UL), "VhdBlockAllocationFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A000AUL), "VhdBlockAllocationTableCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A000BUL), "VhdInvalidBlockSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A000CUL), "VhdBitmapMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A000DUL), "VhdParentVhdNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A000EUL), "VhdChildParentIdMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A000FUL), "VhdChildParentTimestampMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0010UL), "VhdMetadataReadFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0011UL), "VhdMetadataWriteFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0012UL), "VhdInvalidSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0013UL), "VhdInvalidFileSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0014UL), "VirtdiskProviderNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0015UL), "VirtdiskNotVirtualDisk" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0016UL), "VhdParentVhdAccessDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0017UL), "VhdChildParentSizeMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0018UL), "VhdDifferencingChainCycleDetected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0019UL), "VhdDifferencingChainErrorInParent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A001AUL), "VirtualDiskLimitation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A001BUL), "VhdInvalidType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A001CUL), "VhdInvalidState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A001DUL), "VirtdiskUnsupportedDiskSectorSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A001EUL), "VirtdiskDiskAlreadyOwned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A001FUL), "VirtdiskDiskOnlineAndWritable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0020UL), "CtlogTrackingNotInitialized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0021UL), "CtlogLogfileSizeExceededMaxsize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0022UL), "CtlogVhdChangedOffline" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0023UL), "CtlogInvalidTrackingState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0024UL), "CtlogInconsistentTrackingFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0028UL), "VhdMetadataFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0029UL), "VhdInvalidChangeTrackingId" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A002AUL), "VhdChangeTrackingDisabled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0030UL), "VhdMissingChangeTrackingInformation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0031UL), "VhdResizeWouldTruncateData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0032UL), "VhdCouldNotComputeMinimumVirtualSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0033UL), "VhdAlreadyAtOrBelowMinimumVirtualSize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC03A0034UL), "VhdUnexpectedId" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0400001UL), "RkfKeyNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0400002UL), "RkfDuplicateKey" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0400003UL), "RkfBlobFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0400004UL), "RkfStoreFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0400005UL), "RkfFileBlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0400006UL), "RkfActiveKey" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0410001UL), "RdbssRestartOperation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0410002UL), "RdbssContinueOperation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0410003UL), "RdbssPostOperation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0410004UL), "RdbssRetryLookup" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0420001UL), "BthAttInvalidHandle" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0420002UL), "BthAttReadNotPermitted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0420003UL), "BthAttWriteNotPermitted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0420004UL), "BthAttInvalidPdu" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0420005UL), "BthAttInsufficientAuthentication" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0420006UL), "BthAttRequestNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0420007UL), "BthAttInvalidOffset" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0420008UL), "BthAttInsufficientAuthorization" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0420009UL), "BthAttPrepareQueueFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC042000AUL), "BthAttAttributeNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC042000BUL), "BthAttAttributeNotLong" },
    NtStatusEntry{ static_cast<NtStatus>(0xC042000CUL), "BthAttInsufficientEncryptionKeySize" },
    NtStatusEntry{ static_cast<NtStatus>(0xC042000DUL), "BthAttInvalidAttributeValueLength" },
    NtStatusEntry{ static_cast<NtStatus>(0xC042000EUL), "BthAttUnlikely" },
    NtStatusEntry{ static_cast<NtStatus>(0xC042000FUL), "BthAttInsufficientEncryption" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0420010UL), "BthAttUnsupportedGroupType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0420011UL), "BthAttInsufficientResources" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0421000UL), "BthAttUnknownError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0430001UL), "SecurebootRollbackDetected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0430002UL), "SecurebootPolicyViolation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0430003UL), "SecurebootInvalidPolicy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0430004UL), "SecurebootPolicyPublisherNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0430005UL), "SecurebootPolicyNotSigned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0430007UL), "SecurebootFileReplaced" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0430008UL), "SecurebootPolicyNotAuthorized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0430009UL), "SecurebootPolicyUnknown" },
    NtStatusEntry{ static_cast<NtStatus>(0xC043000AUL), "SecurebootPolicyMissingAntirollbackversion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC043000BUL), "SecurebootPlatformIdMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC043000CUL), "SecurebootPolicyRollbackDetected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC043000DUL), "SecurebootPolicyUpgradeMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC043000EUL), "SecurebootRequiredPolicyFileMissing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC043000FUL), "SecurebootNotBasePolicy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0430010UL), "SecurebootNotSupplementalPolicy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0440001UL), "AudioEngineNodeNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0440002UL), "HdaudioEmptyConnectionList" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0440003UL), "HdaudioConnectionListNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0440004UL), "HdaudioNoLogicalDevicesCreated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0440005UL), "HdaudioNullLinkedListEntry" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0440006UL), "SoundwireCommandAborted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0440007UL), "SoundwireCommandIgnored" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0440008UL), "SoundwireCommandFailed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0450000UL), "VsmNotInitialized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0450001UL), "VsmDmaProtectionNotInUse" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0450002UL), "VsmKeyCiPolicyRollbackDetected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0450003UL), "VsmidkKeygenFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0450004UL), "VsmidkExportFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0450005UL), "VsmidkModulusMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0450006UL), "VsmFwMeasurementsSealFailure" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0460001UL), "IoringRequiredFlagNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0460002UL), "IoringSubmissionQueueFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0460003UL), "IoringVersionNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0460004UL), "IoringSubmissionQueueTooBig" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0460005UL), "IoringCompletionQueueTooBig" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0460006UL), "IoringSubmitInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0460007UL), "IoringCorrupt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0460008UL), "IoringCompletionQueueTooFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0500003UL), "VolsnapBootfileNotValid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0500004UL), "VolsnapActivationTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0500005UL), "VolsnapNoBypassioWithSnapshot" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0510001UL), "IoPreempted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05C0000UL), "SvhdxErrorStored" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05CFF00UL), "SvhdxErrorNotAvailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05CFF01UL), "SvhdxUnitAttentionAvailable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05CFF02UL), "SvhdxUnitAttentionCapacityDataChanged" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05CFF03UL), "SvhdxUnitAttentionReservationsPreempted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05CFF04UL), "SvhdxUnitAttentionReservationsReleased" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05CFF05UL), "SvhdxUnitAttentionRegistrationsPreempted" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05CFF06UL), "SvhdxUnitAttentionOperatingDefinitionChanged" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05CFF07UL), "SvhdxReservationConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05CFF08UL), "SvhdxWrongFileType" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05CFF09UL), "SvhdxVersionMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05CFF0AUL), "VhdShared" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05CFF0BUL), "SvhdxNoInitiator" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05CFF0CUL), "VhdsetBackingStorageNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05D0000UL), "SmbNoPreauthIntegrityHashOverlap" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05D0001UL), "SmbBadClusterDialect" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05D0002UL), "SmbGuestLogonBlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05D0003UL), "SmbNoSigningAlgorithmOverlap" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05D0004UL), "NetworkAuthenticationPromptCanceled" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05D0005UL), "RemoteMailslotsDeprecated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05D0006UL), "SmbGuestLogonBlockedSigningRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05D0007UL), "SmbGuestEncryptionNotSupported" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05D0008UL), "SmbEncryptionNotSupportedByPeer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05D0009UL), "SmbTlsAccessDenied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC05D000DUL), "SmbAlternativePortConflict" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70001UL), "SpacesFaultDomainTypeInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70003UL), "SpacesResiliencyTypeInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70004UL), "SpacesDriveSectorSizeInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70006UL), "SpacesDriveRedundancyInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70007UL), "SpacesNumberOfDataCopiesInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70009UL), "SpacesInterleaveLengthInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E7000AUL), "SpacesNumberOfColumnsInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E7000BUL), "SpacesNotEnoughDrives" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E7000CUL), "SpacesExtendedError" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E7000DUL), "SpacesProvisioningTypeInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E7000EUL), "SpacesAllocationSizeInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E7000FUL), "SpacesEnclosureAwareInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70010UL), "SpacesWriteCacheSizeInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70011UL), "SpacesNumberOfGroupsInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70012UL), "SpacesDriveOperationalStateInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70013UL), "SpacesUpdateColumnState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70014UL), "SpacesMapRequired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70015UL), "SpacesUnsupportedVersion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70016UL), "SpacesCorruptMetadata" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70017UL), "SpacesDrtFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70018UL), "SpacesInconsistency" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70019UL), "SpacesLogNotReady" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E7001AUL), "SpacesNoRedundancy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E7001BUL), "SpacesDriveNotReady" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E7001CUL), "SpacesDriveSplit" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E7001DUL), "SpacesDriveLostData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E7001EUL), "SpacesEntryIncomplete" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E7001FUL), "SpacesEntryInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70020UL), "SpacesMarkDirty" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70021UL), "SpacesPdNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70022UL), "SpacesPdLengthMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70023UL), "SpacesPdUnsupportedVersion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70024UL), "SpacesPdInvalidData" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70025UL), "SpacesFlushMetadata" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70026UL), "SpacesCacheFull" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70027UL), "SpacesRepairInProgress" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70028UL), "SpacesApiVersionMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E70029UL), "SpacesMetadataSizeInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E80000UL), "SeccoreInvalidCommand" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E90001UL), "SystemIntegrityRollbackDetected" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E90002UL), "SystemIntegrityPolicyViolation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E90003UL), "SystemIntegrityInvalidPolicy" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E90004UL), "SystemIntegrityPolicyNotSigned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E90005UL), "SystemIntegrityTooManyPolicies" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E90006UL), "SystemIntegritySupplementalPolicyNotAuthorized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E90007UL), "SystemIntegrityReputationMalicious" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E90008UL), "SystemIntegrityReputationPua" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E90009UL), "SystemIntegrityReputationDangerousExt" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E9000AUL), "SystemIntegrityReputationOffline" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E9000BUL), "SystemIntegrityReputationUnfriendlyFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E9000CUL), "SystemIntegrityReputationUnattainable" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E9000DUL), "SystemIntegrityReputationExplicitDenyFile" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0E9000EUL), "SystemIntegrityWhqlNotSatisfied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EA0001UL), "NoApplicableAppLicensesFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EA0002UL), "ClipLicenseNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EA0003UL), "ClipDeviceLicenseMissing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EA0004UL), "ClipLicenseInvalidSignature" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EA0005UL), "ClipKeyholderLicenseMissingOrInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EA0006UL), "ClipLicenseExpired" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EA0007UL), "ClipLicenseSignedByUnknownSource" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EA0008UL), "ClipLicenseNotSigned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EA0009UL), "ClipLicenseHardwareIdOutOfTolerance" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EA000AUL), "ClipLicenseDeviceIdMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EB0001UL), "PlatformManifestNotAuthorized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EB0002UL), "PlatformManifestInvalid" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EB0003UL), "PlatformManifestFileNotAuthorized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EB0004UL), "PlatformManifestCatalogNotAuthorized" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EB0005UL), "PlatformManifestBinaryIdNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EB0006UL), "PlatformManifestNotActive" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EB0007UL), "PlatformManifestNotSigned" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EC0000UL), "AppexecConditionNotSatisfied" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EC0001UL), "AppexecHandleInvalidated" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EC0002UL), "AppexecInvalidHostGeneration" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EC0003UL), "AppexecUnexpectedProcessRegistration" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EC0004UL), "AppexecInvalidHostState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EC0005UL), "AppexecNoDonor" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EC0006UL), "AppexecHostIdMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EC0007UL), "AppexecUnknownUser" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EC0008UL), "AppexecAppCompatBlock" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EC0009UL), "AppexecCallerWaitTimeout" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EC000AUL), "AppexecCallerWaitTimeoutTermination" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EC000BUL), "AppexecCallerWaitTimeoutLicensing" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EC000CUL), "AppexecCallerWaitTimeoutResources" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0ED0001UL), "UnionfsCannotCrossUnion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0ED0002UL), "UnionfsCannotExitUnion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0ED0003UL), "UnionfsCannotPreserveLink" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0ED0004UL), "UnionfsInvalidTombstoneState" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0ED0005UL), "UnionfsLayersPresent" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0ED0006UL), "UnionfsNestedLayer" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0ED0007UL), "UnionfsUnionDuplicateId" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0ED0008UL), "UnionfsInactiveUnion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0ED0009UL), "UnionfsTooManyLayers" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0ED000AUL), "UnionfsTooLate" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0ED000BUL), "UnionfsNestedUnion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0ED000CUL), "UnionfsNestedUnionNotAllowed" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EE0200UL), "PrmHandlerNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EE0202UL), "PrmConcurrentOperation" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EE0203UL), "PrmModuleUpdatePending" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EE0204UL), "PrmModuleLocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EE0205UL), "PrmUpdateIncompatibleVersion" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EE0206UL), "PrmUpdateModuleMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EE0207UL), "PrmUpdateModuleNotFound" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EE0208UL), "PrmUpdateMissingExport" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EE0209UL), "PrmUpdateModuleLocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EE020AUL), "PrmUpdateBadSignature" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EE020BUL), "PrmUpdateVersionMismatch" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EE020CUL), "PrmModuleUnlocked" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EE020DUL), "PrmInterfaceInaccessible" },
    NtStatusEntry{ static_cast<NtStatus>(0xC0EF0001UL), "AcceleratorSubmissionQueueFull" },
}};

/// @brief Performs `O(log N)` compile-time or runtime lookup returning the canonical name for `status`, or `"Unknown"`.
[[nodiscard]] constexpr std::string_view NtStatusToString(const NtStatus status) noexcept
{
    const std::uint32_t target = static_cast<std::uint32_t>(status);
    std::size_t lo = 0U;
    std::size_t hi = kNtStatusNames.size();
    while (lo < hi)
    {
        const std::size_t mid = lo + ((hi - lo) / 2U);
        const std::uint32_t cur = static_cast<std::uint32_t>(kNtStatusNames[mid].code);
        if (cur == target)
        {
            return kNtStatusNames[mid].name;
        }
        if (cur < target)
        {
            lo = mid + 1U;
        }
        else
        {
            hi = mid;
        }
    }
    return "Unknown";
}

static_assert(NtStatusToString(NtStatusCode::Success) == "Success");
static_assert(NtStatusToString(NtStatusCode::AccessDenied) == "AccessDenied");
static_assert(IsNtSuccess(NtStatusCode::Success) && !IsNtSuccess(NtStatusCode::AccessDenied));
static_assert(IsNtError(NtStatusCode::AccessDenied) && NtStatusSeverity(NtStatusCode::AccessDenied) == 3U);
} // namespace CbNt::Native
