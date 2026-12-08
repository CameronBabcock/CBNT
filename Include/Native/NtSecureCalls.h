#pragma once

/// @file NtSecureCalls.h
/// @brief Macro-free ISO C++23 VTL1 `securekernel.exe` Secure Call catalog (`IumInvokeSecureService`)
///        and VTL1 trustlet syscall table (`IumpCompactServiceTable`) for Windows 11 Build 10.0.26340.10032 (x64).
/// @note Cross-VTL transition path:
///       `ntoskrnl!Vsl*` -> `ntoskrnl!VslpEnterIumSecureMode` -> `ntoskrnl!HvlSwitchToVsmVtl1`
///       -> `HvCallVtlCall` (`0x0011`) -> `securekernel!IumInvokeSecureService` (RVA `0x137F0`).
///       - 164 total VTL1 secure call IDs (162 `IumInvokeSecureService` switch cases + 2 VTL0 caller edge-only IDs)
///       - 161 named via RSDS-matched `ntoskrnl!Vsl*` / `securekernel!Sk*` symbols (3 empty uncalled dispatcher cases honestly labeled `SecureCallCase_0xXXXX`)
///       - 62 VTL1 syscalls (62/62 verified in RSDS-matched `securekernel.pdb`, aligned 1-to-1 with `KiServiceTable` SSNs)
/// @warning VTL1 / Ring 0 cross-trust-level interface reference. NOT directly callable from VTL0
///          Ring 3 user mode. Secure call IDs and `securekernel.exe` RVAs shift across Windows builds.

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

#include "NtMacroGuardPush.inc"

namespace CbNt::Native
{
/// @brief Clean-room provenance tag documenting how a VTL1 secure call name was derived.
enum class SecureCallProvenance : std::uint8_t
{
    NtKernelCallerAndSkHandlerPdb = 0U,
    NtKernelCallerPdb = 1U,
    SecureKernelHandlerPdb = 2U,
    DispatcherCaseOnly = 3U,
};

/// @brief Read-only metadata descriptor for one VTL1 `IumInvokeSecureService` secure call ID.
struct SecureCallDescriptor
{
    std::uint16_t id{ 0U };
    std::string_view name{};
    std::uint32_t dispatcherRva{ 0U };
    std::string_view primaryHandler{};
    std::uint32_t primaryHandlerRva{ 0U };
    std::uint8_t handlerCount{ 0U };
    std::string_view primaryCaller{};
    std::uint32_t primaryCallerRva{ 0U };
    std::uint8_t callerCount{ 0U };
    std::uint8_t vslOp{ 2U };
    bool inDispatcherSwitch{ true };
    SecureCallProvenance provenance{ SecureCallProvenance::NtKernelCallerAndSkHandlerPdb };
};

/// @brief Read-only metadata descriptor for one VTL1 `IumpCompactServiceTable` syscall entry.
struct Vtl1SyscallDescriptor
{
    std::uint16_t ssn{ 0U };
    std::string_view name{};
    std::string_view secureKernelSymbol{};
    std::uint32_t secureKernelRva{ 0U };
    bool isPdbVerified{ false };
    bool isIcfStub{ false };
};

// ---------------------------------------------------------------------------
// Verified VTL0 <-> VTL1 Secure Call Frame & PDB-Backed Secure Kernel Structs
// ---------------------------------------------------------------------------

/// @brief Cross-VTL invocation operation kind passed as arg0 to `ntoskrnl!VslpEnterIumSecureMode`.
enum class VslOperationType : std::uint8_t
{
    DispatchInterrupt = 0U,
    ResumeSecureThread = 1U,
    SecureService = 2U,
    CreateSecureThread = 3U,
    FlushTlb = 4U,
};

/// @brief 104-byte (`0x68`) cross-VTL secure call parameter packet marshaled through
///        `ntoskrnl!VslpEnterIumSecureMode` into `securekernel!IumInvokeSecureService`
///        (verified from `memset_0(&packet, 0, 0x68u)` across `ntoskrnl!Vsl*` callers).
struct alignas(8) VslSecureCallPacket
{
    std::uint64_t statusOrHeader{ 0ULL };
    std::array<std::uint64_t, 12U> args{};
};

/// @brief 104-byte (`0x68`) typed secure process invocation packet (`VslCreateSecureProcess` etc.).
struct alignas(8) VslSecureProcessPacket
{
    std::uint64_t statusOrHeader{ 0ULL };
    std::uint64_t secureProcessHandle{ 0ULL };
    std::uint64_t processSectionOrFlags{ 0ULL };
    std::uint64_t trustletIdentityVa{ 0ULL };
    std::uint64_t trustletIdentitySize{ 0ULL };
    std::array<std::uint64_t, 8U> extendedArgs{};
};

/// @brief 104-byte (`0x68`) typed secure thread invocation packet (`VslTerminateSecureThread` etc.).
struct alignas(8) VslSecureThreadPacket
{
    std::uint64_t statusOrHeader{ 0ULL };
    std::uint64_t secureThreadHandle{ 0ULL };
    std::uint64_t secureProcessHandle{ 0ULL };
    std::uint64_t flagsOrExitStatus{ 0ULL };
    std::array<std::uint64_t, 9U> extendedArgs{};
};

/// @brief 104-byte (`0x68`) typed secure address-space flush packet (`VslFlushSecureAddressSpace`).
struct alignas(8) VslSecureAddressSpacePacket
{
    std::uint64_t statusOrHeader{ 0ULL };
    std::uint64_t secureProcessHandle{ 0ULL };
    std::uint64_t baseAddress{ 0ULL };
    std::uint64_t numberOfBytes{ 0ULL };
    std::uint64_t flushFlags{ 0ULL };
    std::array<std::uint64_t, 8U> extendedArgs{};
};

/// @brief 104-byte (`0x68`) typed secure image / page protection packet (`VslMakeProtectedPageExecutable` / `VslVerifyPage`).
struct alignas(8) VslSecureImagePacket
{
    std::uint64_t statusOrHeader{ 0ULL };
    std::uint64_t secureImageOrProcessHandle{ 0ULL };
    std::uint64_t pageFrameOrVa{ 0ULL };
    std::uint64_t pageCountOrSize{ 0ULL };
    std::uint64_t protectionOrFlags{ 0ULL };
    std::array<std::uint64_t, 8U> extendedArgs{};
};

/// @brief PDB-verified mirror of `nt!_KSECURE_FAULT_INFORMATION` (sizeof = 0x18 / 24 bytes).
struct alignas(8) KsecureFaultInformation
{
    std::uint64_t faultCode{ 0ULL };
    std::uint64_t faultVa{ 0ULL };
    std::uint64_t faultPa{ 0ULL };
};

/// @brief PDB-verified mirror of `nt!_SK_CRASH_MODULE` (sizeof = 0x48 / 72 bytes).
struct SkCrashModule
{
    std::array<wchar_t, 32U> imageName{};
    std::uint32_t sizeOfImage{ 0U };
    std::uint32_t timeDateStamp{ 0U };
};

/// @brief Resolved module+RVA pair inside `nt!_SK_CRASH_STACK_FRAME`.
struct SkCrashStackFrameResolved
{
    std::uint32_t moduleId{ 0U };
    std::uint32_t rva{ 0U };
};

/// @brief PDB-verified mirror of `nt!_SK_CRASH_STACK_FRAME` (sizeof = 0x08 / 8 bytes).
union SkCrashStackFrame
{
    SkCrashStackFrameResolved resolved;
    std::uint64_t pc{ 0ULL };
};

static_assert(sizeof(VslSecureCallPacket) == 0x68U);
static_assert(sizeof(VslSecureProcessPacket) == sizeof(VslSecureCallPacket));
static_assert(sizeof(VslSecureThreadPacket) == sizeof(VslSecureCallPacket));
static_assert(sizeof(VslSecureAddressSpacePacket) == sizeof(VslSecureCallPacket));
static_assert(sizeof(VslSecureImagePacket) == sizeof(VslSecureCallPacket));
static_assert(sizeof(KsecureFaultInformation) == 24U);
static_assert(offsetof(KsecureFaultInformation, faultVa) == 8U);
static_assert(offsetof(KsecureFaultInformation, faultPa) == 16U);
static_assert(sizeof(SkCrashModule) == 72U);
static_assert(offsetof(SkCrashModule, sizeOfImage) == 64U);
static_assert(offsetof(SkCrashModule, timeDateStamp) == 68U);
static_assert(sizeof(SkCrashStackFrameResolved) == 8U);
static_assert(sizeof(SkCrashStackFrame) == 8U);
} // namespace CbNt::Native

namespace CbNt::Native::Builds::Win11_26340_10032
{
/// @brief Summary counts for the Build 10.0.26340.10032 x64 `securekernel.exe` VTL1 catalogs.
struct SecureCallsSummary
{
    constexpr static std::uint32_t DispatcherRva = 0x137F0U;
    constexpr static std::uint16_t VtlCallHypercallCode = 0x0011U;
    constexpr static std::size_t TotalSecureCalls = 164U;
    constexpr static std::size_t DispatcherCases = 162U;
    constexpr static std::size_t EdgeOnlySecureCalls = 2U;
    constexpr static std::size_t NamedSecureCalls = 161U;
    constexpr static std::size_t EmptyDispatcherCases = 3U;
    constexpr static std::size_t Vtl0CallerEdges = 159U;
    constexpr static std::size_t Vtl1SyscallCount = 62U;
    constexpr static std::size_t Vtl1SyscallsPdbVerified = 62U;
};

/// @brief Strongly-typed enum of all 164 VTL1 secure call identifiers (Build 10.0.26340.10032).
enum class SecureCallId : std::uint16_t
{
    SecureCallInitSystem = 0x0001U,
    SecureCallStartSecureProcessor = 0x0002U,
    SecureCallFinishStartSecureProcessor = 0x0003U,
    SecureCallPatchGuardConnect = 0x0004U,
    SecureCallRegisterSecureSystemProcess = 0x0005U,
    SecureCallCreateSecureProcess = 0x0006U,
    SecureCallInitializeSecureProcess = 0x0007U,
    SecureCallCreateSecureThread = 0x0008U,
    SecureCallRequestSecureThreadExit = 0x0009U,
    SecureCallTerminateSecureThread = 0x000AU,
    SecureCallRundownSecureProcess = 0x000BU,
    SecureCallDebugActiveProcess = 0x000CU,
    SecureCallQueryInformationThread = 0x000DU,
    SecureCallGetSecureContext = 0x000EU,
    SecureCallValidateExtendedContext = 0x000FU,
    SecureCallSendDebugAttachNotifications = 0x0010U,
    SecureCallGetEtwDebugId = 0x0011U,
    SecureCallGetOnDemandDebugChallenge = 0x0012U,
    SecureCallEnableOnDemandDebugWithResponse = 0x0013U,
    SecureCallRetrieveMailbox = 0x0014U,
    SecureCallIsTrustletRunning = 0x0015U,
    SecureCallCreateSecureAllocation = 0x0016U,
    SecureCallFillSecureAllocation = 0x0017U,
    SecureCallMakeCodeCatalog = 0x0018U,
    SecureCallCreateSecureImageSection = 0x0019U,
    SecureCallFinalizeSecureImageHash = 0x001AU,
    SecureCallFinishSecureImageValidation = 0x001BU,
    SecureCallCaptureImageHotPatchMetadata = 0x001CU,
    SecureCallPrepareSecureImageRelocations = 0x001DU,
    SecureCallRelocateImage = 0x001EU,
    SecureCallCloseSecureHandle = 0x001FU,
    SecureCallValidateDynamicCodePages = 0x0020U,
    SecureCallTransferSecureImageVersionResource = 0x0021U,
    SecureCallSetCodeIntegrityPolicy = 0x0022U,
    SecureCallExchangeEntropy = 0x0023U,
    SecureCallIsEncryptionKeyAvailable = 0x0024U,
    SecureCallAllocateSecureHibernateResources = 0x0025U,
    SecureCallFreeSecureHibernateResources = 0x0026U,
    SecureCallConfigureDynamicMemory = 0x0027U,
    SecureCallDebugProtectSecureProcessMemory = 0x0028U,
    SecureCallDebugReadWriteSecureProcess = 0x0029U,
    SecureCallQueryVirtualMemory = 0x002AU,
    SecureCallCaptureSecureImageIat = 0x002BU,
    SecureCallFreeSecureImageIat = 0x002CU,
    SecureCallApplySecureImageFixups = 0x002DU,
    SecureCallProtectDriverSection = 0x002EU,
    SecureCallCreateEnclave = 0x002FU,
    SecureCallLoadEnclaveData = 0x0030U,
    SecureCallLoadEnclaveModule = 0x0031U,
    SecureCallInitializeEnclave = 0x0032U,
    SecureCallPsTerminateVsmEnclave = 0x0033U,
    SecureCallPsRundownVsmEnclave = 0x0034U,
    SecureCallQueryTrustedAppRuntimeInformation = 0x0035U,
    SecureCallCase_0x0036 = 0x0036U,
    SecureCallConnectSwInterrupt = 0x0037U,
    SecureCallRelaxQuotas = 0x0038U,
    SecureCallRegisterBootDrivers = 0x0039U,
    SecureCallLiveDumpQuerySecondaryDataSize = 0x003AU,
    SecureCallLiveDumpStart = 0x003BU,
    SecureCallAddLiveDumpBufferChunk = 0x003CU,
    SecureCallSetupLiveDumpBuffer = 0x003DU,
    SecureCallFinalizeLiveDumpInSk = 0x003EU,
    SecureCallAbortLiveDump = 0x003FU,
    SecureCallLiveDumpCaptureProcess = 0x0040U,
    SecureCallConnectedStandbyPoCallback = 0x0041U,
    SecureCallQuerySecureKernelProfileInformation = 0x0042U,
    SecureCallUpdateFreezeTimeBias = 0x0043U,
    SecureCallCreateSecureSection = 0x0044U,
    SecureCallDeleteSecureSection = 0x0045U,
    SecureCallQuerySecureDevice = 0x0046U,
    SecureCallPipUnprotectDevice = 0x0047U,
    SecureCallRegisterSecurePatch = 0x0048U,
    SecureCallQueryActiveSecurePatches = 0x0049U,
    SecureCallDetermineHotPatchType = 0x004AU,
    SecureCallMiApplyDriverHotPatch = 0x004BU,
    SecureCallObtainHotPatchUndoTable = 0x004CU,
    SecureCallApplyHotPatch = 0x004DU,
    SecureCallPrepareDriverForPatch = 0x004EU,
    SecureCallProvisionDumpEncryption = 0x004FU,
    SecureCallCapturePgoData = 0x0050U,
    SecureCallCase_0x0051 = 0x0051U,
    SecureCallCase_0x0052 = 0x0052U,
    SecureCallCreateSecurePool = 0x0053U,
    SecureCallCloseHandleEx = 0x0054U,
    SecureCallSecurePoolAllocate = 0x0055U,
    SecureCallSecurePoolFree = 0x0056U,
    SecureCallSecurePoolEnvFatalFailure = 0x0057U,
    SecureCallWriteSystemImageTracepoint = 0x0058U,
    SecureCallTransformDumpKey = 0x0059U,
    SecureCallPsRegisterSyscallProvider = 0x005AU,
    SecureCallRevokeSyscallProviderServiceTables = 0x005BU,
    SecureCallGetSecurePebAddress = 0x00C0U,
    SecureCallValidateSecureImagePages = 0x00C1U,
    SecureCallIumPhase0Initialize = 0x00D0U,
    SecureCallSecureKernelPeriodicTick = 0x00D1U,
    SecureCallExecuteWorkItems = 0x00D2U,
    SecureCallReserveProtectedPages = 0x00D3U,
    SecureCallApplyDynamicRelocations = 0x00D4U,
    SecureCallIumEtwEnableCallback = 0x00D5U,
    SecureCallInitializeSecurePool = 0x00D6U,
    SecureCallInitializeSecureKernelCfg = 0x00D7U,
    SecureCallMiInitializeLoadedModuleList = 0x00D8U,
    SecureCallCompleteSecureDriverLoad = 0x00D9U,
    SecureCallUnloadSecureDriver = 0x00DAU,
    SecureCallMapKernelScpPages = 0x00DBU,
    SecureCallEnableKernelCfgTarget = 0x00DCU,
    SecureCallMiCreateSlabAllocationsFromLoaderBlock = 0x00DDU,
    SecureCallReapplyBootIndirectPatches = 0x00DEU,
    SecureCallMiApplyDynamicFixupsToKernelAndHal = 0x00DFU,
    SecureCallMiApplyRetpolineToBootDriver = 0x00E0U,
    SecureCallMiApplyImportOptimizationToBootDriver = 0x00E1U,
    SecureCallReapplyImportOptimizationForDriverVerifier = 0x00E2U,
    SecureCallInitFunctionOverrideCapabilities = 0x00E3U,
    SecureCallMiApplyFunctionOverrideToBootDriver = 0x00E4U,
    SecureCallSynchronizeXSave = 0x00E5U,
    SecureCallAllocateKernelShadowStack = 0x00E6U,
    SecureCallFreeKernelShadowStack = 0x00E7U,
    SecureCallResetKernelShadowStack = 0x00E8U,
    SecureCallRegisterSyscallProviderServiceTableMetadata = 0x00E9U,
    SecureCallInitializeSyscallProviders = 0x00EAU,
    SecureCallFlushSecureAddressSpace = 0x00F0U,
    SecureCallFastFlushSecureRangeList = 0x00F1U,
    SecureCallSlowFlushSecureRangeList = 0x00F2U,
    SecureCallRemoveProtectedPage = 0x00F3U,
    SecureCallCopyProtectedPage = 0x00F4U,
    SecureCallWriteProtectedPage = 0x00F5U,
    SecureCallRegisterProtectedPage = 0x00F6U,
    SecureCallSetPrivilegedPte = 0x00F7U,
    SecureCallQueryPrivilegedAccessedState = 0x00F8U,
    SecureCallValidateProtectedPageTables = 0x00F9U,
    SecureCallMakeProtectedPageExecutable = 0x00FAU,
    SecureCallGetNestedPageProtectionFlags = 0x00FBU,
    SecureCallIumEfiRuntimeService = 0x00FCU,
    SecureCallCollectLivedump = 0x00FDU,
    SecureCallRegisterLogPages = 0x00FEU,
    SecureCallReclaimPartitionPages = 0x00FFU,
    SecureCallBindNtIum = 0x0100U,
    SecureCallSetPlaceholderPages = 0x0101U,
    SecureCallQuerySecureSpeculationInformation = 0x0102U,
    SecureCallMiProtectDriverSectionPte = 0x0103U,
    SecureCallExemptSecurePteRange = 0x0104U,
    SecureCallVerifyPage = 0x0105U,
    SecureCallPrepareForSecureHibernate = 0x0106U,
    SecureCallPrepareForRootCrashdump = 0x0107U,
    SecureCallReportBugCheckProgress = 0x0108U,
    SecureCallSwapHiberShadowStacks = 0x0109U,
    SecureCallQueryTscAdjustment = 0x010AU,
    SecureCallNotifyShutdown = 0x010BU,
    SecureCallGetSecurePciEnabled = 0x010CU,
    SecureCallAccessPciDevice = 0x010DU,
    SecureCallGetSecurePciDeviceBootConfiguration = 0x010EU,
    SecureCallNotifyDebugDeviceAvailable = 0x010FU,
    SecureCallKsrEnterIumSecureMode = 0x0110U,
    SecureCallSvcEnterIumSecureMode = 0x0111U,
    SecureCallKernelShadowStackAssist = 0x0113U,
    SecureCallRequestSecureKernelDebuggerBreakIn = 0x0114U,
    SecureCallConfigureSecureAtsDevice = 0x0115U,
    SecureCallTerminateSecureServices = 0x0116U,
    SecureCallQueryRuntimeAttestationReport = 0x0117U,
    SecureCallTestRoutine = 0x0700U,
    SecureCallStartSecurePageIteration = 0x0800U,
    SecureCallEndSecurePageListIteration = 0x0801U,
    SecureCallGetSecurePageList = 0x0802U,
    SecureCallResumeFromRootCrashdump = 0x0803U,
};

/// @brief Scoped `constexpr` uint16_t VTL1 secure call code constants (Build 10.0.26340.10032, 164 entries).
struct SecureCallCode
{
    constexpr static std::uint16_t SecureCallInitSystem = 0x0001U;
    constexpr static std::uint16_t SecureCallStartSecureProcessor = 0x0002U;
    constexpr static std::uint16_t SecureCallFinishStartSecureProcessor = 0x0003U;
    constexpr static std::uint16_t SecureCallPatchGuardConnect = 0x0004U;
    constexpr static std::uint16_t SecureCallRegisterSecureSystemProcess = 0x0005U;
    constexpr static std::uint16_t SecureCallCreateSecureProcess = 0x0006U;
    constexpr static std::uint16_t SecureCallInitializeSecureProcess = 0x0007U;
    constexpr static std::uint16_t SecureCallCreateSecureThread = 0x0008U;
    constexpr static std::uint16_t SecureCallRequestSecureThreadExit = 0x0009U;
    constexpr static std::uint16_t SecureCallTerminateSecureThread = 0x000AU;
    constexpr static std::uint16_t SecureCallRundownSecureProcess = 0x000BU;
    constexpr static std::uint16_t SecureCallDebugActiveProcess = 0x000CU;
    constexpr static std::uint16_t SecureCallQueryInformationThread = 0x000DU;
    constexpr static std::uint16_t SecureCallGetSecureContext = 0x000EU;
    constexpr static std::uint16_t SecureCallValidateExtendedContext = 0x000FU;
    constexpr static std::uint16_t SecureCallSendDebugAttachNotifications = 0x0010U;
    constexpr static std::uint16_t SecureCallGetEtwDebugId = 0x0011U;
    constexpr static std::uint16_t SecureCallGetOnDemandDebugChallenge = 0x0012U;
    constexpr static std::uint16_t SecureCallEnableOnDemandDebugWithResponse = 0x0013U;
    constexpr static std::uint16_t SecureCallRetrieveMailbox = 0x0014U;
    constexpr static std::uint16_t SecureCallIsTrustletRunning = 0x0015U;
    constexpr static std::uint16_t SecureCallCreateSecureAllocation = 0x0016U;
    constexpr static std::uint16_t SecureCallFillSecureAllocation = 0x0017U;
    constexpr static std::uint16_t SecureCallMakeCodeCatalog = 0x0018U;
    constexpr static std::uint16_t SecureCallCreateSecureImageSection = 0x0019U;
    constexpr static std::uint16_t SecureCallFinalizeSecureImageHash = 0x001AU;
    constexpr static std::uint16_t SecureCallFinishSecureImageValidation = 0x001BU;
    constexpr static std::uint16_t SecureCallCaptureImageHotPatchMetadata = 0x001CU;
    constexpr static std::uint16_t SecureCallPrepareSecureImageRelocations = 0x001DU;
    constexpr static std::uint16_t SecureCallRelocateImage = 0x001EU;
    constexpr static std::uint16_t SecureCallCloseSecureHandle = 0x001FU;
    constexpr static std::uint16_t SecureCallValidateDynamicCodePages = 0x0020U;
    constexpr static std::uint16_t SecureCallTransferSecureImageVersionResource = 0x0021U;
    constexpr static std::uint16_t SecureCallSetCodeIntegrityPolicy = 0x0022U;
    constexpr static std::uint16_t SecureCallExchangeEntropy = 0x0023U;
    constexpr static std::uint16_t SecureCallIsEncryptionKeyAvailable = 0x0024U;
    constexpr static std::uint16_t SecureCallAllocateSecureHibernateResources = 0x0025U;
    constexpr static std::uint16_t SecureCallFreeSecureHibernateResources = 0x0026U;
    constexpr static std::uint16_t SecureCallConfigureDynamicMemory = 0x0027U;
    constexpr static std::uint16_t SecureCallDebugProtectSecureProcessMemory = 0x0028U;
    constexpr static std::uint16_t SecureCallDebugReadWriteSecureProcess = 0x0029U;
    constexpr static std::uint16_t SecureCallQueryVirtualMemory = 0x002AU;
    constexpr static std::uint16_t SecureCallCaptureSecureImageIat = 0x002BU;
    constexpr static std::uint16_t SecureCallFreeSecureImageIat = 0x002CU;
    constexpr static std::uint16_t SecureCallApplySecureImageFixups = 0x002DU;
    constexpr static std::uint16_t SecureCallProtectDriverSection = 0x002EU;
    constexpr static std::uint16_t SecureCallCreateEnclave = 0x002FU;
    constexpr static std::uint16_t SecureCallLoadEnclaveData = 0x0030U;
    constexpr static std::uint16_t SecureCallLoadEnclaveModule = 0x0031U;
    constexpr static std::uint16_t SecureCallInitializeEnclave = 0x0032U;
    constexpr static std::uint16_t SecureCallPsTerminateVsmEnclave = 0x0033U;
    constexpr static std::uint16_t SecureCallPsRundownVsmEnclave = 0x0034U;
    constexpr static std::uint16_t SecureCallQueryTrustedAppRuntimeInformation = 0x0035U;
    constexpr static std::uint16_t SecureCallCase_0x0036 = 0x0036U;
    constexpr static std::uint16_t SecureCallConnectSwInterrupt = 0x0037U;
    constexpr static std::uint16_t SecureCallRelaxQuotas = 0x0038U;
    constexpr static std::uint16_t SecureCallRegisterBootDrivers = 0x0039U;
    constexpr static std::uint16_t SecureCallLiveDumpQuerySecondaryDataSize = 0x003AU;
    constexpr static std::uint16_t SecureCallLiveDumpStart = 0x003BU;
    constexpr static std::uint16_t SecureCallAddLiveDumpBufferChunk = 0x003CU;
    constexpr static std::uint16_t SecureCallSetupLiveDumpBuffer = 0x003DU;
    constexpr static std::uint16_t SecureCallFinalizeLiveDumpInSk = 0x003EU;
    constexpr static std::uint16_t SecureCallAbortLiveDump = 0x003FU;
    constexpr static std::uint16_t SecureCallLiveDumpCaptureProcess = 0x0040U;
    constexpr static std::uint16_t SecureCallConnectedStandbyPoCallback = 0x0041U;
    constexpr static std::uint16_t SecureCallQuerySecureKernelProfileInformation = 0x0042U;
    constexpr static std::uint16_t SecureCallUpdateFreezeTimeBias = 0x0043U;
    constexpr static std::uint16_t SecureCallCreateSecureSection = 0x0044U;
    constexpr static std::uint16_t SecureCallDeleteSecureSection = 0x0045U;
    constexpr static std::uint16_t SecureCallQuerySecureDevice = 0x0046U;
    constexpr static std::uint16_t SecureCallPipUnprotectDevice = 0x0047U;
    constexpr static std::uint16_t SecureCallRegisterSecurePatch = 0x0048U;
    constexpr static std::uint16_t SecureCallQueryActiveSecurePatches = 0x0049U;
    constexpr static std::uint16_t SecureCallDetermineHotPatchType = 0x004AU;
    constexpr static std::uint16_t SecureCallMiApplyDriverHotPatch = 0x004BU;
    constexpr static std::uint16_t SecureCallObtainHotPatchUndoTable = 0x004CU;
    constexpr static std::uint16_t SecureCallApplyHotPatch = 0x004DU;
    constexpr static std::uint16_t SecureCallPrepareDriverForPatch = 0x004EU;
    constexpr static std::uint16_t SecureCallProvisionDumpEncryption = 0x004FU;
    constexpr static std::uint16_t SecureCallCapturePgoData = 0x0050U;
    constexpr static std::uint16_t SecureCallCase_0x0051 = 0x0051U;
    constexpr static std::uint16_t SecureCallCase_0x0052 = 0x0052U;
    constexpr static std::uint16_t SecureCallCreateSecurePool = 0x0053U;
    constexpr static std::uint16_t SecureCallCloseHandleEx = 0x0054U;
    constexpr static std::uint16_t SecureCallSecurePoolAllocate = 0x0055U;
    constexpr static std::uint16_t SecureCallSecurePoolFree = 0x0056U;
    constexpr static std::uint16_t SecureCallSecurePoolEnvFatalFailure = 0x0057U;
    constexpr static std::uint16_t SecureCallWriteSystemImageTracepoint = 0x0058U;
    constexpr static std::uint16_t SecureCallTransformDumpKey = 0x0059U;
    constexpr static std::uint16_t SecureCallPsRegisterSyscallProvider = 0x005AU;
    constexpr static std::uint16_t SecureCallRevokeSyscallProviderServiceTables = 0x005BU;
    constexpr static std::uint16_t SecureCallGetSecurePebAddress = 0x00C0U;
    constexpr static std::uint16_t SecureCallValidateSecureImagePages = 0x00C1U;
    constexpr static std::uint16_t SecureCallIumPhase0Initialize = 0x00D0U;
    constexpr static std::uint16_t SecureCallSecureKernelPeriodicTick = 0x00D1U;
    constexpr static std::uint16_t SecureCallExecuteWorkItems = 0x00D2U;
    constexpr static std::uint16_t SecureCallReserveProtectedPages = 0x00D3U;
    constexpr static std::uint16_t SecureCallApplyDynamicRelocations = 0x00D4U;
    constexpr static std::uint16_t SecureCallIumEtwEnableCallback = 0x00D5U;
    constexpr static std::uint16_t SecureCallInitializeSecurePool = 0x00D6U;
    constexpr static std::uint16_t SecureCallInitializeSecureKernelCfg = 0x00D7U;
    constexpr static std::uint16_t SecureCallMiInitializeLoadedModuleList = 0x00D8U;
    constexpr static std::uint16_t SecureCallCompleteSecureDriverLoad = 0x00D9U;
    constexpr static std::uint16_t SecureCallUnloadSecureDriver = 0x00DAU;
    constexpr static std::uint16_t SecureCallMapKernelScpPages = 0x00DBU;
    constexpr static std::uint16_t SecureCallEnableKernelCfgTarget = 0x00DCU;
    constexpr static std::uint16_t SecureCallMiCreateSlabAllocationsFromLoaderBlock = 0x00DDU;
    constexpr static std::uint16_t SecureCallReapplyBootIndirectPatches = 0x00DEU;
    constexpr static std::uint16_t SecureCallMiApplyDynamicFixupsToKernelAndHal = 0x00DFU;
    constexpr static std::uint16_t SecureCallMiApplyRetpolineToBootDriver = 0x00E0U;
    constexpr static std::uint16_t SecureCallMiApplyImportOptimizationToBootDriver = 0x00E1U;
    constexpr static std::uint16_t SecureCallReapplyImportOptimizationForDriverVerifier = 0x00E2U;
    constexpr static std::uint16_t SecureCallInitFunctionOverrideCapabilities = 0x00E3U;
    constexpr static std::uint16_t SecureCallMiApplyFunctionOverrideToBootDriver = 0x00E4U;
    constexpr static std::uint16_t SecureCallSynchronizeXSave = 0x00E5U;
    constexpr static std::uint16_t SecureCallAllocateKernelShadowStack = 0x00E6U;
    constexpr static std::uint16_t SecureCallFreeKernelShadowStack = 0x00E7U;
    constexpr static std::uint16_t SecureCallResetKernelShadowStack = 0x00E8U;
    constexpr static std::uint16_t SecureCallRegisterSyscallProviderServiceTableMetadata = 0x00E9U;
    constexpr static std::uint16_t SecureCallInitializeSyscallProviders = 0x00EAU;
    constexpr static std::uint16_t SecureCallFlushSecureAddressSpace = 0x00F0U;
    constexpr static std::uint16_t SecureCallFastFlushSecureRangeList = 0x00F1U;
    constexpr static std::uint16_t SecureCallSlowFlushSecureRangeList = 0x00F2U;
    constexpr static std::uint16_t SecureCallRemoveProtectedPage = 0x00F3U;
    constexpr static std::uint16_t SecureCallCopyProtectedPage = 0x00F4U;
    constexpr static std::uint16_t SecureCallWriteProtectedPage = 0x00F5U;
    constexpr static std::uint16_t SecureCallRegisterProtectedPage = 0x00F6U;
    constexpr static std::uint16_t SecureCallSetPrivilegedPte = 0x00F7U;
    constexpr static std::uint16_t SecureCallQueryPrivilegedAccessedState = 0x00F8U;
    constexpr static std::uint16_t SecureCallValidateProtectedPageTables = 0x00F9U;
    constexpr static std::uint16_t SecureCallMakeProtectedPageExecutable = 0x00FAU;
    constexpr static std::uint16_t SecureCallGetNestedPageProtectionFlags = 0x00FBU;
    constexpr static std::uint16_t SecureCallIumEfiRuntimeService = 0x00FCU;
    constexpr static std::uint16_t SecureCallCollectLivedump = 0x00FDU;
    constexpr static std::uint16_t SecureCallRegisterLogPages = 0x00FEU;
    constexpr static std::uint16_t SecureCallReclaimPartitionPages = 0x00FFU;
    constexpr static std::uint16_t SecureCallBindNtIum = 0x0100U;
    constexpr static std::uint16_t SecureCallSetPlaceholderPages = 0x0101U;
    constexpr static std::uint16_t SecureCallQuerySecureSpeculationInformation = 0x0102U;
    constexpr static std::uint16_t SecureCallMiProtectDriverSectionPte = 0x0103U;
    constexpr static std::uint16_t SecureCallExemptSecurePteRange = 0x0104U;
    constexpr static std::uint16_t SecureCallVerifyPage = 0x0105U;
    constexpr static std::uint16_t SecureCallPrepareForSecureHibernate = 0x0106U;
    constexpr static std::uint16_t SecureCallPrepareForRootCrashdump = 0x0107U;
    constexpr static std::uint16_t SecureCallReportBugCheckProgress = 0x0108U;
    constexpr static std::uint16_t SecureCallSwapHiberShadowStacks = 0x0109U;
    constexpr static std::uint16_t SecureCallQueryTscAdjustment = 0x010AU;
    constexpr static std::uint16_t SecureCallNotifyShutdown = 0x010BU;
    constexpr static std::uint16_t SecureCallGetSecurePciEnabled = 0x010CU;
    constexpr static std::uint16_t SecureCallAccessPciDevice = 0x010DU;
    constexpr static std::uint16_t SecureCallGetSecurePciDeviceBootConfiguration = 0x010EU;
    constexpr static std::uint16_t SecureCallNotifyDebugDeviceAvailable = 0x010FU;
    constexpr static std::uint16_t SecureCallKsrEnterIumSecureMode = 0x0110U;
    constexpr static std::uint16_t SecureCallSvcEnterIumSecureMode = 0x0111U;
    constexpr static std::uint16_t SecureCallKernelShadowStackAssist = 0x0113U;
    constexpr static std::uint16_t SecureCallRequestSecureKernelDebuggerBreakIn = 0x0114U;
    constexpr static std::uint16_t SecureCallConfigureSecureAtsDevice = 0x0115U;
    constexpr static std::uint16_t SecureCallTerminateSecureServices = 0x0116U;
    constexpr static std::uint16_t SecureCallQueryRuntimeAttestationReport = 0x0117U;
    constexpr static std::uint16_t SecureCallTestRoutine = 0x0700U;
    constexpr static std::uint16_t SecureCallStartSecurePageIteration = 0x0800U;
    constexpr static std::uint16_t SecureCallEndSecurePageListIteration = 0x0801U;
    constexpr static std::uint16_t SecureCallGetSecurePageList = 0x0802U;
    constexpr static std::uint16_t SecureCallResumeFromRootCrashdump = 0x0803U;
};

/// @brief Reference VTL1 `IumpCompactServiceTable` SSNs (Build 10.0.26340.10032, 62 entries).
struct Vtl1Ssn
{
    constexpr static std::uint16_t NtWorkerFactoryWorkerReady = 0x0001U;
    constexpr static std::uint16_t NtWaitForSingleObject = 0x0004U;
    constexpr static std::uint16_t NtReleaseSemaphore = 0x000AU;
    constexpr static std::uint16_t NtSetInformationThread = 0x000DU;
    constexpr static std::uint16_t NtSetEvent = 0x000EU;
    constexpr static std::uint16_t NtClose = 0x000FU;
    constexpr static std::uint16_t NtOpenKey = 0x0012U;
    constexpr static std::uint16_t NtAllocateVirtualMemory = 0x0018U;
    constexpr static std::uint16_t NtQueryInformationProcess = 0x0019U;
    constexpr static std::uint16_t NtSetInformationProcess = 0x001CU;
    constexpr static std::uint16_t NtFreeVirtualMemory = 0x001EU;
    constexpr static std::uint16_t NtQueryInformationToken = 0x0021U;
    constexpr static std::uint16_t NtQueryVirtualMemory = 0x0023U;
    constexpr static std::uint16_t NtOpenThreadToken = 0x0024U;
    constexpr static std::uint16_t NtQueryInformationThread = 0x0025U;
    constexpr static std::uint16_t NtMapViewOfSection = 0x0028U;
    constexpr static std::uint16_t NtUnmapViewOfSection = 0x002AU;
    constexpr static std::uint16_t NtTerminateProcess = 0x002CU;
    constexpr static std::uint16_t NtQueryPerformanceCounter = 0x0031U;
    constexpr static std::uint16_t NtQuerySystemInformation = 0x0036U;
    constexpr static std::uint16_t NtDuplicateObject = 0x003CU;
    constexpr static std::uint16_t NtClearEvent = 0x003EU;
    constexpr static std::uint16_t NtContinue = 0x0043U;
    constexpr static std::uint16_t NtCreateEvent = 0x0048U;
    constexpr static std::uint16_t NtQueryVolumeInformationFile = 0x0049U;
    constexpr static std::uint16_t NtCreateSection = 0x004AU;
    constexpr static std::uint16_t NtProtectVirtualMemory = 0x0050U;
    constexpr static std::uint16_t NtTerminateThread = 0x0053U;
    constexpr static std::uint16_t NtAlertMultipleThreadByThreadId = 0x006EU;
    constexpr static std::uint16_t NtAlertThreadByThreadId = 0x0071U;
    constexpr static std::uint16_t NtAlertThreadByThreadIdEx = 0x0072U;
    constexpr static std::uint16_t NtAllocateVirtualMemoryEx = 0x0078U;
    constexpr static std::uint16_t NtAlpcAcceptConnectPort = 0x0079U;
    constexpr static std::uint16_t NtAlpcConnectPort = 0x007BU;
    constexpr static std::uint16_t NtAlpcQueryInformation = 0x008BU;
    constexpr static std::uint16_t NtAlpcSendWaitReceivePort = 0x008EU;
    constexpr static std::uint16_t NtAlpcSetInformation = 0x008FU;
    constexpr static std::uint16_t NtAreMappedFilesTheSame = 0x0090U;
    constexpr static std::uint16_t NtAssociateWaitCompletionPacket = 0x0092U;
    constexpr static std::uint16_t NtCallEnclave = 0x0093U;
    constexpr static std::uint16_t NtContinueEx = 0x00A5U;
    constexpr static std::uint16_t NtCreateSemaphore = 0x00C7U;
    constexpr static std::uint16_t NtCreateThreadEx = 0x00C9U;
    constexpr static std::uint16_t NtCreateWorkerFactory = 0x00D5U;
    constexpr static std::uint16_t NtGetCurrentProcessorNumber = 0x00FCU;
    constexpr static std::uint16_t NtGetCurrentProcessorNumberEx = 0x00FDU;
    constexpr static std::uint16_t NtGetNlsSectionPtr = 0x0102U;
    constexpr static std::uint16_t NtManageHotPatch = 0x011AU;
    constexpr static std::uint16_t NtOpenKeyEx = 0x012CU;
    constexpr static std::uint16_t NtQueryDebugFilterState = 0x014DU;
    constexpr static std::uint16_t NtQuerySecurityObject = 0x0169U;
    constexpr static std::uint16_t NtQuerySystemInformationEx = 0x016FU;
    constexpr static std::uint16_t NtRaiseException = 0x0175U;
    constexpr static std::uint16_t NtReleaseWorkerFactoryWorker = 0x017FU;
    constexpr static std::uint16_t NtSetEventEx = 0x01A2U;
    constexpr static std::uint16_t NtSetInformationWorkerFactory = 0x01B2U;
    constexpr static std::uint16_t NtSystemDebugControl = 0x01D1U;
    constexpr static std::uint16_t NtTerminateEnclave = 0x01D2U;
    constexpr static std::uint16_t NtTraceControl = 0x01D7U;
    constexpr static std::uint16_t NtUnmapViewOfSectionEx = 0x01E0U;
    constexpr static std::uint16_t NtWaitForAlertByThreadId = 0x01E4U;
    constexpr static std::uint16_t NtWaitForWorkViaWorkerFactory = 0x01E7U;
};

/// @brief Complete sorted catalog of all 164 VTL1 secure calls (ascending by `id`).
inline constexpr std::array<SecureCallDescriptor, SecureCallsSummary::TotalSecureCalls> SecureCalls = {{
    SecureCallDescriptor{ 0x0001U, "SecureCallInitSystem", 0x137F0U, "securekernel!SkInitSystem", 0xAF6F4U, 3U, "ntoskrnl!VslpIumPhase4Initialize", 0x589C30U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0002U, "SecureCallStartSecureProcessor", 0x137F0U, "securekernel!SkeStartProcessor", 0x871F8U, 2U, "ntoskrnl!VslStartSecureProcessor", 0x7205E4U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0003U, "SecureCallFinishStartSecureProcessor", 0x137F0U, "securekernel!SkiProtectProcessorStructure", 0x8A8D4U, 4U, "ntoskrnl!VslFinishStartSecureProcessor", 0x5883ACU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0004U, "SecureCallPatchGuardConnect", 0x137F0U, "securekernel!SkpgRegisterTraceLog", 0x9AFA4U, 4U, "ntoskrnl!PspInitPhase3", 0xC42658U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0005U, "SecureCallRegisterSecureSystemProcess", 0x137F0U, "securekernel!SkobCreateHandle", 0x96D10U, 1U, "ntoskrnl!VslRegisterSecureSystemProcess", 0x5892E0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0006U, "SecureCallCreateSecureProcess", 0x137F0U, "securekernel!SkmmCreateProcessAddressSpace", 0x45C3CU, 2U, "ntoskrnl!VslCreateSecureProcess", 0xA978A8U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0007U, "SecureCallInitializeSecureProcess", 0x137F0U, "securekernel!SkmmUnmapMdl", 0x1E05CU, 4U, "ntoskrnl!VslInitializeSecureProcess", 0x588B50U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0008U, "SecureCallCreateSecureThread", 0x137F0U, "securekernel!SkpsCreateThread", 0xA4228U, 1U, "ntoskrnl!VslCreateSecureThread", 0xA97C24U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0009U, "SecureCallRequestSecureThreadExit", 0x137F0U, "securekernel!SkiTerminateAllThreads", 0x8F224U, 2U, "ntoskrnl!VslRequestSecureThreadExit", 0x589588U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x000AU, "SecureCallTerminateSecureThread", 0x137F0U, "securekernel!SkpsTerminateThread", 0xA5288U, 1U, "ntoskrnl!VslTerminateSecureThread", 0x720844U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x000BU, "SecureCallRundownSecureProcess", 0x137F0U, "securekernel!SkpsRundownProcess", 0xA4EC0U, 1U, "ntoskrnl!VslRundownSecureProcess", 0x7204E8U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x000CU, "SecureCallDebugActiveProcess", 0x137F0U, "securekernel!SkeAlertThreadByThreadId", 0x8D5D0U, 4U, "ntoskrnl!NtDebugActiveProcess", 0x9D9DF0U, 3U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x000DU, "SecureCallQueryInformationThread", 0x137F0U, "securekernel!SkeAlertThreadByThreadId", 0x8D5D0U, 1U, "ntoskrnl!NtQueryInformationThread", 0xAE6800U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x000EU, "SecureCallGetSecureContext", 0x137F0U, "securekernel!SkpsGetSetContext", 0xAA060U, 2U, "ntoskrnl!VslGetSetSecureContext", 0x71FB5CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x000FU, "SecureCallValidateExtendedContext", 0x137F0U, "securekernel!SkpsValidateExtendedContext", 0xA5340U, 4U, "", 0x0U, 0U, 2U, true, SecureCallProvenance::SecureKernelHandlerPdb },
    SecureCallDescriptor{ 0x0010U, "SecureCallSendDebugAttachNotifications", 0x137F0U, "securekernel!SkeAlertThreadByThreadId", 0x8D5D0U, 2U, "ntoskrnl!VslSendDebugAttachNotifications", 0x720550U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0011U, "SecureCallGetEtwDebugId", 0x137F0U, "securekernel!SkmiObtainLockedImageVad", 0x4B7E4U, 4U, "ntoskrnl!VslGetEtwDebugId", 0x588504U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0012U, "SecureCallGetOnDemandDebugChallenge", 0x137F0U, "securekernel!SkpsGetTrustletCrashdumpKey", 0xA90A0U, 3U, "ntoskrnl!VslGetOnDemandDebugChallenge", 0x71FA28U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0013U, "SecureCallEnableOnDemandDebugWithResponse", 0x137F0U, "securekernel!SkpsReferenceProcessByHandle", 0xA4E24U, 2U, "ntoskrnl!VslEnableOnDemandDebugWithResponse", 0x71F918U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0014U, "SecureCallRetrieveMailbox", 0x137F0U, "securekernel!SkpsQueryProcessAttribute", 0xA92C8U, 4U, "ntoskrnl!VslRetrieveMailbox", 0x589600U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0015U, "SecureCallIsTrustletRunning", 0x137F0U, "securekernel!SkeLowerIrql", 0xEE8F0U, 1U, "ntoskrnl!VslIsTrustletRunning", 0x4B5BDCU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0016U, "SecureCallCreateSecureAllocation", 0x137F0U, "securekernel!SkmmCreateSecureAllocation", 0x37E30U, 1U, "ntoskrnl!VslCreateSecureAllocation", 0x4B57B0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0017U, "SecureCallFillSecureAllocation", 0x137F0U, "securekernel!SkiCheckForKernelApcDelivery", 0x8B374U, 1U, "ntoskrnl!VslFillSecureAllocation", 0x4B1CF0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0018U, "SecureCallMakeCodeCatalog", 0x137F0U, "securekernel!SkobCloseHandleEx", 0x96B18U, 2U, "ntoskrnl!VslMakeCodeCatalog", 0x58A1C0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0019U, "SecureCallCreateSecureImageSection", 0x137F0U, "securekernel!SkmmCreateSecureImageSection", 0x4D3A4U, 1U, "ntoskrnl!VslCreateSecureImageSection", 0x4ADC60U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x001AU, "SecureCallFinalizeSecureImageHash", 0x137F0U, "securekernel!SkmmInitializeShortMdl", 0x3837CU, 4U, "ntoskrnl!VslFinalizeSecureImageHash", 0x4A17D0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x001BU, "SecureCallFinishSecureImageValidation", 0x137F0U, "securekernel!SkmmFinishSecureImageValidation", 0x4DB8CU, 1U, "ntoskrnl!VslFinishSecureImageValidation", 0x58A000U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x001CU, "SecureCallCaptureImageHotPatchMetadata", 0x137F0U, "securekernel!SKMI_IMAGE_SECURITY", 0x1ECD0U, 4U, "ntoskrnl!VslCaptureImageHotPatchMetadata", 0x589EE0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x001DU, "SecureCallPrepareSecureImageRelocations", 0x137F0U, "securekernel!SkmmPrepareImageRelocations", 0x4E7E4U, 1U, "ntoskrnl!VslPrepareSecureImageRelocations", 0x4C6E30U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x001EU, "SecureCallRelocateImage", 0x137F0U, "securekernel!SkmmRelocateImage", 0x4EA30U, 1U, "ntoskrnl!VslRelocateImage", 0x4B1C70U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x001FU, "SecureCallCloseSecureHandle", 0x137F0U, "securekernel!SkobCloseHandle", 0x96AF4U, 1U, "ntoskrnl!VslCloseSecureHandle", 0x4B3900U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0020U, "SecureCallValidateDynamicCodePages", 0x137F0U, "securekernel!SkmiOperateOnLockedNar", 0xA740U, 1U, "ntoskrnl!VslValidateDynamicCodePages", 0xA447BCU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0021U, "SecureCallTransferSecureImageVersionResource", 0x137F0U, "securekernel!SkobReferenceObjectByHandle", 0xE4F0U, 3U, "ntoskrnl!VslTransferSecureImageVersionResource", 0x4BBBB0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0022U, "SecureCallSetCodeIntegrityPolicy", 0x137F0U, "securekernel!SkiCheckForKernelApcDelivery", 0x8B374U, 1U, "ntoskrnl!VslSetCodeIntegrityPolicy", 0x720BC0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0023U, "SecureCallExchangeEntropy", 0x137F0U, "", 0x0U, 0U, "ntoskrnl!VslExchangeEntropy", 0x588220U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerPdb },
    SecureCallDescriptor{ 0x0024U, "SecureCallIsEncryptionKeyAvailable", 0x137F0U, "", 0x0U, 0U, "ntoskrnl!VslIsEncryptionKeyAvailable", 0xA9D824U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerPdb },
    SecureCallDescriptor{ 0x0025U, "SecureCallAllocateSecureHibernateResources", 0x137F0U, "securekernel!SkCheckHibernationSupport", 0xAFDF0U, 4U, "ntoskrnl!VslAllocateSecureHibernateResources", 0x71F658U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0026U, "SecureCallFreeSecureHibernateResources", 0x137F0U, "securekernel!SkpSetHiberCrashState", 0xB20D8U, 4U, "ntoskrnl!VslFreeSecureHibernateResources", 0x71F9C4U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0027U, "SecureCallConfigureDynamicMemory", 0x137F0U, "securekernel!SkmmConfigureDynamicMemory", 0x333E4U, 1U, "ntoskrnl!VslConfigureDynamicMemory", 0x5880F8U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0028U, "SecureCallDebugProtectSecureProcessMemory", 0x137F0U, "securekernel!SkmmProtectVirtualMemory", 0x54E1CU, 1U, "ntoskrnl!VslDebugProtectSecureProcessMemory", 0xAD9510U, 2U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0029U, "SecureCallDebugReadWriteSecureProcess", 0x137F0U, "securekernel!SkmmDebugReadWriteMemory", 0x547FCU, 1U, "ntoskrnl!VslDebugReadWriteSecureProcess", 0x9B6E80U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x002AU, "SecureCallQueryVirtualMemory", 0x137F0U, "securekernel!SkmmQueryVirtualMemory", 0x5559CU, 1U, "ntoskrnl!VslQueryVirtualMemory", 0x4B3998U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x002BU, "SecureCallCaptureSecureImageIat", 0x137F0U, "securekernel!SkmiOperateOnLockedNar", 0xA740U, 1U, "ntoskrnl!VslCaptureSecureImageIat", 0xAB44A4U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x002CU, "SecureCallFreeSecureImageIat", 0x137F0U, "securekernel!SkmiChangeCapturedIat", 0x49C0CU, 1U, "ntoskrnl!VslFreeSecureImageIat", 0x4B4884U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x002DU, "SecureCallApplySecureImageFixups", 0x137F0U, "securekernel!SkmmApplySecureFixups", 0xCEE0U, 1U, "ntoskrnl!VslApplySecureImageFixups", 0x47B470U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x002EU, "SecureCallProtectDriverSection", 0x137F0U, "securekernel!SkmiLocateNar", 0xCE90U, 1U, "ntoskrnl!MmProtectDriverSection", 0x679A00U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x002FU, "SecureCallCreateEnclave", 0x137F0U, "securekernel!SkmmCreateEnclave", 0x59CC4U, 1U, "ntoskrnl!VslCreateEnclave", 0xA9772CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0030U, "SecureCallLoadEnclaveData", 0x137F0U, "securekernel!SkmmLoadEnclaveData", 0x5A430U, 1U, "ntoskrnl!VslLoadEnclaveData", 0x71FD24U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0031U, "SecureCallLoadEnclaveModule", 0x137F0U, "securekernel!SkmmLoadEnclaveModule", 0x5A830U, 1U, "ntoskrnl!VslLoadEnclaveModule", 0x8C7A04U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0032U, "SecureCallInitializeEnclave", 0x137F0U, "securekernel!SkiAttachProcess", 0xF3D0U, 4U, "ntoskrnl!VslInitializeEnclave", 0x71FC34U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0033U, "SecureCallPsTerminateVsmEnclave", 0x137F0U, "securekernel!SkmmTerminateEnclaveByPointer", 0x5BE7CU, 1U, "ntoskrnl!PsTerminateVsmEnclave", 0x790CE8U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0034U, "SecureCallPsRundownVsmEnclave", 0x137F0U, "securekernel!SkmiWaitForEnclaveDeletion", 0x599ACU, 4U, "ntoskrnl!PsRundownVsmEnclave", 0x790C7CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0035U, "SecureCallQueryTrustedAppRuntimeInformation", 0x137F0U, "", 0x0U, 0U, "ntoskrnl!VslQueryTrustedAppRuntimeInformation", 0x720294U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerPdb },
    SecureCallDescriptor{ 0x0036U, "SecureCallCase_0x0036", 0x137F0U, "", 0x0U, 0U, "", 0x0U, 0U, 2U, true, SecureCallProvenance::DispatcherCaseOnly },
    SecureCallDescriptor{ 0x0037U, "SecureCallConnectSwInterrupt", 0x137F0U, "securekernel!IumpConnectSwInterrupt", 0x27ABCU, 1U, "ntoskrnl!VslConnectSwInterrupt", 0xC72E04U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0038U, "SecureCallRelaxQuotas", 0x137F0U, "", 0x0U, 0U, "ntoskrnl!VslRelaxQuotas", 0x720400U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerPdb },
    SecureCallDescriptor{ 0x0039U, "SecureCallRegisterBootDrivers", 0x137F0U, "securekernel!SkiCheckForKernelApcDelivery", 0x8B374U, 2U, "ntoskrnl!VslRegisterBootDrivers", 0xC716D0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x003AU, "SecureCallLiveDumpQuerySecondaryDataSize", 0x137F0U, "securekernel!SkmmEstimateSecurePageCount", 0x40650U, 1U, "ntoskrnl!VslLiveDumpQuerySecondaryDataSize", 0x588C70U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x003BU, "SecureCallLiveDumpStart", 0x137F0U, "securekernel!SkLiveDumpStart", 0xB47CCU, 1U, "ntoskrnl!VslpLiveDumpStart", 0x589DA8U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x003CU, "SecureCallAddLiveDumpBufferChunk", 0x137F0U, "securekernel!SkpAcquireLiveDumpLock", 0xB4964U, 2U, "ntoskrnl!VslpAddLiveDumpBufferChunk", 0x589B80U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x003DU, "SecureCallSetupLiveDumpBuffer", 0x137F0U, "securekernel!SkLiveDumpSetupBuffer", 0xB4550U, 1U, "ntoskrnl!VslpSetupLiveDumpBuffer", 0x589E34U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x003EU, "SecureCallFinalizeLiveDumpInSk", 0x137F0U, "securekernel!SkLiveDumpFinalize", 0xB4018U, 1U, "ntoskrnl!VslFinalizeLiveDumpInSk", 0x5882BCU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x003FU, "SecureCallAbortLiveDump", 0x137F0U, "securekernel!SkpAcquireLiveDumpLock", 0xB4964U, 3U, "ntoskrnl!VslAbortLiveDump", 0x587FB4U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0040U, "SecureCallLiveDumpCaptureProcess", 0x137F0U, "securekernel!SkeAttachProcess", 0x11740U, 3U, "ntoskrnl!VslLiveDumpCaptureProcess", 0xAA1238U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0041U, "SecureCallConnectedStandbyPoCallback", 0x137F0U, "securekernel!SkiUpdateSyntheticTimer", 0x90800U, 2U, "ntoskrnl!VslpConnectedStandbyPoCallback", 0xA98FE0U, 2U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0042U, "SecureCallQuerySecureKernelProfileInformation", 0x137F0U, "securekernel!IumpQueryProfileInformation", 0x28014U, 1U, "ntoskrnl!VslQuerySecureKernelProfileInformation", 0x589028U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0043U, "SecureCallUpdateFreezeTimeBias", 0x137F0U, "securekernel!SkeAlertThreadByThreadId", 0x8D5D0U, 2U, "ntoskrnl!VslUpdateFreezeTimeBias", 0xAA4788U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0044U, "SecureCallCreateSecureSection", 0x137F0U, "securekernel!SkmmCreateExposedSecureSection", 0x484FCU, 1U, "ntoskrnl!VslCreateSecureSection", 0xA69B70U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0045U, "SecureCallDeleteSecureSection", 0x137F0U, "securekernel!SkobCloseHandleEx", 0x96B18U, 1U, "ntoskrnl!VslDeleteSecureSection", 0xA87D80U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0046U, "SecureCallQuerySecureDevice", 0x137F0U, "securekernel!SkpnppFindDeviceByLocation", 0xAC230U, 2U, "ntoskrnl!VslQuerySecureDevice", 0x7201F0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0047U, "SecureCallPipUnprotectDevice", 0x137F0U, "securekernel!SkpnppFindDeviceByToken", 0xAC2A4U, 3U, "ntoskrnl!PipUnprotectDevice", 0x747A9CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0048U, "SecureCallRegisterSecurePatch", 0x137F0U, "securekernel!RtlAvlRemoveNode", 0xC6D0U, 4U, "ntoskrnl!VslRegisterSecurePatch", 0x58920CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0049U, "SecureCallQueryActiveSecurePatches", 0x137F0U, "securekernel!SkmmQueryActiveSecurePatch", 0x2F9B4U, 1U, "ntoskrnl!VslQueryActiveSecurePatches", 0x588E64U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x004AU, "SecureCallDetermineHotPatchType", 0x137F0U, "securekernel!SkmmDetermineHotPatchType", 0x2F420U, 1U, "ntoskrnl!VslDetermineHotPatchType", 0x71F86CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x004BU, "SecureCallMiApplyDriverHotPatch", 0x137F0U, "securekernel!SkmiLocateNar", 0xCE90U, 1U, "ntoskrnl!MiApplyDriverHotPatch", 0x80AAA0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x004CU, "SecureCallObtainHotPatchUndoTable", 0x137F0U, "securekernel!SkmmObtainHotPatchUndoTable", 0x2F644U, 1U, "ntoskrnl!VslObtainHotPatchUndoTable", 0x71FE20U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x004DU, "SecureCallApplyHotPatch", 0x137F0U, "securekernel!SkmmApplyHotPatch", 0x2E59CU, 1U, "ntoskrnl!VslApplyHotPatch", 0x588010U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x004EU, "SecureCallPrepareDriverForPatch", 0x137F0U, "securekernel!SkmiLocateNar", 0xCE90U, 3U, "ntoskrnl!VslPrepareDriverForPatch", 0x588D80U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x004FU, "SecureCallProvisionDumpEncryption", 0x137F0U, "securekernel!SkProvisionDumpKeys", 0xB6B4CU, 1U, "ntoskrnl!VslProvisionDumpEncryption", 0x588E08U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0050U, "SecureCallCapturePgoData", 0x137F0U, "", 0x0U, 0U, "ntoskrnl!VslCapturePgoData", 0x71F730U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerPdb },
    SecureCallDescriptor{ 0x0051U, "SecureCallCase_0x0051", 0x137F0U, "", 0x0U, 0U, "", 0x0U, 0U, 2U, true, SecureCallProvenance::DispatcherCaseOnly },
    SecureCallDescriptor{ 0x0052U, "SecureCallCase_0x0052", 0x137F0U, "", 0x0U, 0U, "", 0x0U, 0U, 2U, true, SecureCallProvenance::DispatcherCaseOnly },
    SecureCallDescriptor{ 0x0053U, "SecureCallCreateSecurePool", 0x137F0U, "securekernel!SkSpCreateSecurePool", 0x27340U, 1U, "", 0x0U, 0U, 2U, true, SecureCallProvenance::SecureKernelHandlerPdb },
    SecureCallDescriptor{ 0x0054U, "SecureCallCloseHandleEx", 0x137F0U, "securekernel!SkobCloseHandleEx", 0x96B18U, 1U, "", 0x0U, 0U, 2U, true, SecureCallProvenance::SecureKernelHandlerPdb },
    SecureCallDescriptor{ 0x0055U, "SecureCallSecurePoolAllocate", 0x137F0U, "securekernel!SecurePoolAllocate", 0xDA790U, 1U, "", 0x0U, 0U, 2U, true, SecureCallProvenance::SecureKernelHandlerPdb },
    SecureCallDescriptor{ 0x0056U, "SecureCallSecurePoolFree", 0x137F0U, "securekernel!SecurePoolFree", 0xDA870U, 1U, "", 0x0U, 0U, 2U, true, SecureCallProvenance::SecureKernelHandlerPdb },
    SecureCallDescriptor{ 0x0057U, "SecureCallSecurePoolEnvFatalFailure", 0x137F0U, "securekernel!SecurePoolEnvFatalFailure", 0x272DCU, 4U, "", 0x0U, 0U, 2U, true, SecureCallProvenance::SecureKernelHandlerPdb },
    SecureCallDescriptor{ 0x0058U, "SecureCallWriteSystemImageTracepoint", 0x137F0U, "securekernel!SkmiOperateOnLockedNar", 0xA740U, 1U, "ntoskrnl!MmWriteSystemImageTracepoint", 0x68D160U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0059U, "SecureCallTransformDumpKey", 0x137F0U, "securekernel!SkTransformDumpKey", 0xB7AE0U, 1U, "ntoskrnl!VslTransformDumpKey", 0x7208D8U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x005AU, "SecureCallPsRegisterSyscallProvider", 0x137F0U, "securekernel!SkmiOperateOnLockedNar", 0xA740U, 1U, "ntoskrnl!PsRegisterSyscallProvider", 0x786220U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x005BU, "SecureCallRevokeSyscallProviderServiceTables", 0x137F0U, "securekernel!SkmiOperateOnLockedNar", 0xA740U, 1U, "ntoskrnl!VslRevokeSyscallProviderServiceTables", 0x720480U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00C0U, "SecureCallGetSecurePebAddress", 0x137F0U, "securekernel!SkeAlertThreadByThreadId", 0x8D5D0U, 1U, "ntoskrnl!VslGetSecurePebAddress", 0xA6916CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00C1U, "SecureCallValidateSecureImagePages", 0x137F0U, "securekernel!SkmmValidateSecureImagePages", 0x4EE00U, 1U, "ntoskrnl!VslValidateSecureImagePages", 0x296090U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00D0U, "SecureCallIumPhase0Initialize", 0x137F0U, "securekernel!SkmmInitSystem", 0x447F4U, 4U, "ntoskrnl!VslpIumPhase0Initialize", 0xC27024U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00D1U, "SecureCallSecureKernelPeriodicTick", 0x137F0U, "securekernel!SkeLowerIrql", 0xEE8F0U, 4U, "ntoskrnl!VslpSecureKernelPeriodicTick", 0x4803A0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00D2U, "SecureCallExecuteWorkItems", 0x137F0U, "securekernel!SkeLowerIrql", 0xEE8F0U, 1U, "ntoskrnl!VslExecuteWorkItems", 0x4C0DD8U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00D3U, "SecureCallReserveProtectedPages", 0x137F0U, "securekernel!SkmmReserveProtectedPages", 0xF460U, 1U, "ntoskrnl!VslReserveProtectedPages", 0xA8D54CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00D4U, "SecureCallApplyDynamicRelocations", 0x137F0U, "securekernel!SkmiOperateOnLockedNar", 0xA740U, 1U, "ntoskrnl!VslApplyDynamicRelocations", 0xC26A68U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00D5U, "SecureCallIumEtwEnableCallback", 0x137F0U, "securekernel!SkAcquireSpinLockSharedAtDpcLevel", 0x2C30U, 3U, "ntoskrnl!VslIumEtwEnableCallback", 0xAB5980U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00D6U, "SecureCallInitializeSecurePool", 0x137F0U, "securekernel!SkmiReserveNar", 0x9B80U, 4U, "ntoskrnl!VslInitializeSecurePool", 0x588AC0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00D7U, "SecureCallInitializeSecureKernelCfg", 0x137F0U, "securekernel!SkmmInitializeNtKernelCfg", 0x61760U, 1U, "ntoskrnl!VslInitializeSecureKernelCfg", 0x5889F8U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00D8U, "SecureCallMiInitializeLoadedModuleList", 0x137F0U, "securekernel!SkmmInitializeKscpFunctions", 0x61504U, 1U, "ntoskrnl!MiInitializeLoadedModuleList", 0xC68EDCU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00D9U, "SecureCallCompleteSecureDriverLoad", 0x137F0U, "securekernel!SkmiOperateOnLockedNar", 0xA740U, 1U, "ntoskrnl!VslCompleteSecureDriverLoad", 0xA3BC3CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00DAU, "SecureCallUnloadSecureDriver", 0x137F0U, "securekernel!SkmiOperateOnLockedNar", 0xA740U, 1U, "ntoskrnl!VslUnloadSecureDriver", 0xA3BB28U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00DBU, "SecureCallMapKernelScpPages", 0x137F0U, "securekernel!SkmiOperateOnLockedNar", 0xA740U, 1U, "ntoskrnl!VslMapKernelScpPages", 0x4BF9E4U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00DCU, "SecureCallEnableKernelCfgTarget", 0x137F0U, "securekernel!SkmiOperateOnLockedNar", 0xA740U, 1U, "ntoskrnl!VslEnableKernelCfgTarget", 0xA33B38U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00DDU, "SecureCallMiCreateSlabAllocationsFromLoaderBlock", 0x137F0U, "securekernel!SkCallNormalMode", 0xEA290U, 2U, "ntoskrnl!MiCreateSlabAllocationsFromLoaderBlock", 0xC6703CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00DEU, "SecureCallReapplyBootIndirectPatches", 0x137F0U, "securekernel!SkmmReapplyBootDriverHotPatch", 0x30024U, 1U, "ntoskrnl!VslReapplyBootIndirectPatches", 0xC26CE8U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00DFU, "SecureCallMiApplyDynamicFixupsToKernelAndHal", 0x137F0U, "securekernel!SkmmInitializeNtDynamicFixups", 0x71910U, 1U, "ntoskrnl!MiApplyDynamicFixupsToKernelAndHal", 0xC630ACU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00E0U, "SecureCallMiApplyRetpolineToBootDriver", 0x137F0U, "securekernel!SkmiOperateOnLockedNar", 0xA740U, 1U, "ntoskrnl!MiApplyRetpolineToBootDriver", 0xC63454U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00E1U, "SecureCallMiApplyImportOptimizationToBootDriver", 0x137F0U, "securekernel!SkmiOperateOnLockedNar", 0xA740U, 1U, "ntoskrnl!MiApplyImportOptimizationToBootDriver", 0xC632F8U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00E2U, "SecureCallReapplyImportOptimizationForDriverVerifier", 0x137F0U, "securekernel!SkmiOperateOnLockedNar", 0xA740U, 1U, "ntoskrnl!VslReapplyImportOptimizationForDriverVerifier", 0x720AA4U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00E3U, "SecureCallInitFunctionOverrideCapabilities", 0x137F0U, "securekernel!SkmmMapDataTransfer", 0x38408U, 2U, "ntoskrnl!VslInitFunctionOverrideCapabilities", 0x58A0F8U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00E4U, "SecureCallMiApplyFunctionOverrideToBootDriver", 0x137F0U, "securekernel!SkmiOperateOnLockedNar", 0xA740U, 1U, "ntoskrnl!MiApplyFunctionOverrideToBootDriver", 0xC6839CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00E5U, "SecureCallSynchronizeXSave", 0x137F0U, "securekernel!RtlUpdateXSaveSizeAndVolatileFeatures", 0xC03D0U, 2U, "ntoskrnl!VslSynchronizeXSave", 0x589910U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00E6U, "SecureCallAllocateKernelShadowStack", 0x137F0U, "securekernel!SkmmTranslateKernelShadowStackType", 0x11DE0U, 2U, "ntoskrnl!VslAllocateKernelShadowStack", 0xA42A6CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00E7U, "SecureCallFreeKernelShadowStack", 0x137F0U, "securekernel!SkmiOperateOnLockedNar", 0xA740U, 3U, "ntoskrnl!VslFreeKernelShadowStack", 0xA51CCCU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00E8U, "SecureCallResetKernelShadowStack", 0x137F0U, "securekernel!SkmmTranslateKernelShadowStackType", 0x11DE0U, 2U, "ntoskrnl!VslResetKernelShadowStack", 0xA53E70U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00E9U, "SecureCallRegisterSyscallProviderServiceTableMetadata", 0x137F0U, "securekernel!RtlpHpFreeHeap", 0xDBA84U, 1U, "ntoskrnl!VslRegisterSyscallProviderServiceTableMetadata", 0x720320U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00EAU, "SecureCallInitializeSyscallProviders", 0x137F0U, "securekernel!SkSpCreateSecurePool", 0x27340U, 1U, "ntoskrnl!VslInitializeSyscallProviders", 0xC26C74U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00F0U, "SecureCallFlushSecureAddressSpace", 0x137F0U, "securekernel!SkmmFlushAddressSpace", 0x6228CU, 1U, "ntoskrnl!VslFlushSecureAddressSpace", 0x4B41FCU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00F1U, "SecureCallFastFlushSecureRangeList", 0x137F0U, "securekernel!SkmiFlushRangeList", 0x41D0U, 2U, "ntoskrnl!VslFastFlushSecureRangeList", 0x3BA1E4U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00F2U, "SecureCallSlowFlushSecureRangeList", 0x137F0U, "securekernel!SkmmSlowFlushRangeList", 0x62648U, 1U, "ntoskrnl!VslSlowFlushSecureRangeList", 0x22F6C4U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00F3U, "SecureCallRemoveProtectedPage", 0x137F0U, "securekernel!SkmmRemoveProtectedPage", 0x1BFA8U, 1U, "ntoskrnl!VslRemoveProtectedPage", 0x2BBEF0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00F4U, "SecureCallCopyProtectedPage", 0x137F0U, "securekernel!SkmmCopyProtectedPage", 0x65FC4U, 1U, "ntoskrnl!VslCopyProtectedPage", 0x48D3F4U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00F5U, "SecureCallWriteProtectedPage", 0x137F0U, "securekernel!SkmmWriteProtectedPage", 0x66ADCU, 1U, "ntoskrnl!VslWriteProtectedPage", 0x589AECU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00F6U, "SecureCallRegisterProtectedPage", 0x137F0U, "securekernel!SkmmRegisterProtectedPage", 0x66488U, 1U, "ntoskrnl!VslRegisterProtectedPage", 0x4F5EB4U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00F7U, "SecureCallSetPrivilegedPte", 0x137F0U, "securekernel!SkmmSetProtectedPte", 0x6662CU, 1U, "ntoskrnl!VslSetPrivilegedPte", 0x2BC22CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00F8U, "SecureCallQueryPrivilegedAccessedState", 0x137F0U, "securekernel!SkmmQueryPrivilegedAccessState", 0x6245CU, 1U, "ntoskrnl!VslQueryPrivilegedAccessedState", 0x3B3D8CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00F9U, "SecureCallValidateProtectedPageTables", 0x137F0U, "securekernel!SkmmValidateProtectedPageTables", 0x6A034U, 1U, "", 0x0U, 0U, 2U, true, SecureCallProvenance::SecureKernelHandlerPdb },
    SecureCallDescriptor{ 0x00FAU, "SecureCallMakeProtectedPageExecutable", 0x137F0U, "securekernel!SkmiDemandFillNormalKernelPage", 0x64794U, 1U, "ntoskrnl!VslMakeProtectedPageExecutable", 0x2BBF70U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00FBU, "SecureCallGetNestedPageProtectionFlags", 0x137F0U, "securekernel!SkmmQueryStrongCodeFeatures", 0x45360U, 1U, "ntoskrnl!VslGetNestedPageProtectionFlags", 0x29BA84U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00FCU, "SecureCallIumEfiRuntimeService", 0x137F0U, "securekernel!SkhalEfiInvokeRuntimeService", 0x7CCA8U, 1U, "ntoskrnl!VslIumEfiRuntimeService", 0x491720U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00FDU, "SecureCallCollectLivedump", 0x137F0U, "securekernel!SkLiveDumpCollect", 0xB3E58U, 1U, "ntoskrnl!HvlCollectLivedump", 0x5855A0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00FEU, "SecureCallRegisterLogPages", 0x137F0U, "securekernel!SkmmRegisterFailureLog", 0x63330U, 1U, "ntoskrnl!VslRegisterLogPages", 0x4CA224U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x00FFU, "SecureCallReclaimPartitionPages", 0x137F0U, "securekernel!SkmiObtainPartition", 0x62D90U, 3U, "ntoskrnl!VslReclaimPartitionPages", 0x5891A4U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0100U, "SecureCallBindNtIum", 0x137F0U, "", 0x0U, 0U, "ntoskrnl!VslBindNtIum", 0xC26AF4U, 1U, 2U, false, SecureCallProvenance::NtKernelCallerPdb },
    SecureCallDescriptor{ 0x0101U, "SecureCallSetPlaceholderPages", 0x137F0U, "securekernel!SKMI_SECURITY", 0x1EC90U, 4U, "ntoskrnl!VslSetPlaceholderPages", 0x33F290U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0102U, "SecureCallQuerySecureSpeculationInformation", 0x137F0U, "securekernel!SkeQuerySpeculationFeaturesInformation", 0x8F834U, 1U, "ntoskrnl!KeQuerySecureSpeculationInformation", 0x5B966CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0103U, "SecureCallMiProtectDriverSectionPte", 0x137F0U, "securekernel!SkmmProtectKernelDataPage", 0x66180U, 1U, "ntoskrnl!MiProtectDriverSectionPte", 0x679640U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0104U, "SecureCallExemptSecurePteRange", 0x137F0U, "securekernel!SkeLowerIrql", 0xEE8F0U, 1U, "ntoskrnl!VslExemptSecurePteRange", 0x4F4FBCU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0105U, "SecureCallVerifyPage", 0x137F0U, "securekernel!SkpgVerifyPage", 0x9DAE4U, 1U, "ntoskrnl!VslVerifyPage", 0x589A50U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0106U, "SecureCallPrepareForSecureHibernate", 0x137F0U, "securekernel!SkPrepareForHibernate", 0xB0DB8U, 1U, "ntoskrnl!HvlPrepareForSecureHibernate", 0x5848DCU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0107U, "SecureCallPrepareForRootCrashdump", 0x137F0U, "securekernel!SkPrepareForCrashDump", 0xB0C54U, 1U, "ntoskrnl!HvlPrepareForRootCrashdump", 0x583074U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0108U, "SecureCallReportBugCheckProgress", 0x137F0U, "securekernel!SkhalReportBugCheckProgress", 0x7CF38U, 1U, "ntoskrnl!VslReportBugCheckProgress", 0x589380U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0109U, "SecureCallSwapHiberShadowStacks", 0x137F0U, "securekernel!SkeSwapHiberShadowStacks", 0x909A0U, 1U, "ntoskrnl!VslSwapHiberShadowStacks", 0x5898A0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x010AU, "SecureCallQueryTscAdjustment", 0x137F0U, "", 0x0U, 0U, "ntoskrnl!VslQueryTscAdjustment", 0x589138U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerPdb },
    SecureCallDescriptor{ 0x010BU, "SecureCallNotifyShutdown", 0x137F0U, "securekernel!RtlpAcquireSRWLockSharedContended", 0x1A740U, 1U, "ntoskrnl!VslNotifyShutdown", 0x588D18U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x010CU, "SecureCallGetSecurePciEnabled", 0x137F0U, "securekernel!SkhalPciEnabled", 0x7DB74U, 4U, "ntoskrnl!VslGetSecurePciEnabled", 0x5888C0U, 2U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x010DU, "SecureCallAccessPciDevice", 0x137F0U, "securekernel!SkhalAccessPciDevice", 0x7D924U, 1U, "ntoskrnl!VslAccessPciDevice", 0x34BF20U, 2U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x010EU, "SecureCallGetSecurePciDeviceBootConfiguration", 0x137F0U, "securekernel!SkhalpPciAcquireSegmentFunctionTreeLock", 0x7F9B4U, 3U, "ntoskrnl!VslGetSecurePciDeviceBootConfiguration", 0x5887A0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x010FU, "SecureCallNotifyDebugDeviceAvailable", 0x137F0U, "", 0x0U, 0U, "ntoskrnl!HvlNotifyDebugDeviceAvailable", 0x582E70U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerPdb },
    SecureCallDescriptor{ 0x0110U, "SecureCallKsrEnterIumSecureMode", 0x137F0U, "", 0x0U, 0U, "ntoskrnl!VslpKsrEnterIumSecureMode", 0x589CE0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerPdb },
    SecureCallDescriptor{ 0x0111U, "SecureCallSvcEnterIumSecureMode", 0x137F0U, "", 0x0U, 0U, "ntoskrnl!VslSvcEnterIumSecureMode", 0x5897D8U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerPdb },
    SecureCallDescriptor{ 0x0113U, "SecureCallKernelShadowStackAssist", 0x137F0U, "securekernel!SkmmNtKernelShadowStackAssist", 0x61934U, 1U, "ntoskrnl!VslKernelShadowStackAssist", 0x3F7DF0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0114U, "SecureCallRequestSecureKernelDebuggerBreakIn", 0x137F0U, "securekernel!SkpnppSwdValidateTrustlet", 0x27D84U, 1U, "ntoskrnl!VslRequestSecureKernelDebuggerBreakIn", 0x5894D0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0115U, "SecureCallConfigureSecureAtsDevice", 0x137F0U, "securekernel!SkhalConfigureSecureAtsDevice", 0x7D9E8U, 1U, "ntoskrnl!VslConfigureSecureAtsDevice", 0x588194U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0116U, "SecureCallTerminateSecureServices", 0x137F0U, "securekernel!SkTerminate", 0xB3168U, 1U, "ntoskrnl!VslTerminateSecureServices", 0x58998CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0117U, "SecureCallQueryRuntimeAttestationReport", 0x137F0U, "securekernel!SkProduceRuntimeSignedReport", 0xAD054U, 1U, "ntoskrnl!VslQueryRuntimeAttestationReport", 0x71FFD0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0700U, "SecureCallTestRoutine", 0x137F0U, "", 0x0U, 0U, "ntoskrnl!VslTestRoutine", 0x5899F0U, 1U, 2U, false, SecureCallProvenance::NtKernelCallerPdb },
    SecureCallDescriptor{ 0x0800U, "SecureCallStartSecurePageIteration", 0x27D90U, "securekernel!SkStartSecurePageIteration", 0xB10F4U, 1U, "ntoskrnl!VslStartSecurePageIteration", 0x58972CU, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0801U, "SecureCallEndSecurePageListIteration", 0x27D90U, "securekernel!SkEndSecurePageIteration", 0xAFE50U, 1U, "ntoskrnl!HvlpEndSecurePageListIteration", 0x587760U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0802U, "SecureCallGetSecurePageList", 0x27D90U, "securekernel!SkGetSecurePageList", 0xB023CU, 1U, "ntoskrnl!VslGetSecurePageList", 0x588654U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
    SecureCallDescriptor{ 0x0803U, "SecureCallResumeFromRootCrashdump", 0x27D90U, "securekernel!ShvlExitMinimalDispatchLoop", 0x92C18U, 3U, "ntoskrnl!HvlResumeFromRootCrashdump", 0x5834D0U, 1U, 2U, true, SecureCallProvenance::NtKernelCallerAndSkHandlerPdb },
}};

/// @brief Secondary index array into `SecureCalls`, sorted ascending by `name` for O(log N) binary search.
inline constexpr std::array<std::uint16_t, SecureCallsSummary::TotalSecureCalls> SecureCallsNameOrder = {{
    62U, 149U, 59U, 115U, 36U, 97U, 76U, 44U, 136U, 27U, 79U, 42U, 53U, 80U, 81U, 83U,
    30U, 133U, 102U, 38U, 156U, 54U, 64U, 124U, 46U, 21U, 24U, 82U, 5U, 67U, 7U, 11U,
    39U, 40U, 68U, 73U, 105U, 18U, 161U, 34U, 95U, 140U, 121U, 22U, 61U, 25U, 26U, 2U,
    120U, 116U, 37U, 43U, 16U, 131U, 17U, 13U, 162U, 150U, 148U, 91U, 112U, 0U, 49U, 100U,
    99U, 6U, 119U, 35U, 20U, 132U, 98U, 93U, 154U, 152U, 63U, 57U, 58U, 47U, 48U, 23U,
    130U, 104U, 74U, 108U, 113U, 110U, 109U, 106U, 101U, 139U, 151U, 147U, 75U, 3U, 70U, 77U,
    143U, 142U, 28U, 45U, 78U, 89U, 51U, 50U, 72U, 12U, 128U, 158U, 69U, 65U, 138U, 52U,
    146U, 41U, 107U, 111U, 135U, 56U, 134U, 126U, 71U, 4U, 118U, 55U, 29U, 123U, 144U, 155U,
    8U, 96U, 117U, 163U, 19U, 90U, 10U, 94U, 84U, 86U, 85U, 15U, 33U, 137U, 127U, 60U,
    122U, 160U, 1U, 153U, 145U, 114U, 157U, 9U, 159U, 32U, 88U, 103U, 66U, 31U, 14U, 129U,
    92U, 141U, 125U, 87U,
}};

/// @brief Complete sorted catalog of all 62 VTL1 syscalls (ascending by `ssn`).
inline constexpr std::array<Vtl1SyscallDescriptor, SecureCallsSummary::Vtl1SyscallCount> Vtl1Syscalls = {{
    Vtl1SyscallDescriptor{ 0x0001U, "NtWorkerFactoryWorkerReady", "NtWorkerFactoryWorkerReady", 0xA349CU, true, false },
    Vtl1SyscallDescriptor{ 0x0004U, "NtWaitForSingleObject", "NtWaitForSingleObject", 0x8D290U, true, false },
    Vtl1SyscallDescriptor{ 0x000AU, "NtReleaseSemaphore", "NtReleaseSemaphore", 0x8D07CU, true, false },
    Vtl1SyscallDescriptor{ 0x000DU, "NtSetInformationThread", "NtSetInformationThread", 0xA4190U, true, false },
    Vtl1SyscallDescriptor{ 0x000EU, "NtSetEvent", "NtSetEvent", 0x8D134U, true, false },
    Vtl1SyscallDescriptor{ 0x000FU, "NtClose", "NtClose", 0x96830U, true, false },
    Vtl1SyscallDescriptor{ 0x0012U, "NtOpenKey", "NtOpenKey", 0x2640CU, true, false },
    Vtl1SyscallDescriptor{ 0x0018U, "NtAllocateVirtualMemory", "NtAllocateVirtualMemory", 0x50014U, true, false },
    Vtl1SyscallDescriptor{ 0x0019U, "NtQueryInformationProcess", "NtQueryInformationProcess", 0xA3C08U, true, false },
    Vtl1SyscallDescriptor{ 0x001CU, "NtSetInformationProcess", "NtSetInformationProcess", 0xA3FE8U, true, false },
    Vtl1SyscallDescriptor{ 0x001EU, "NtFreeVirtualMemory", "NtFreeVirtualMemory", 0x502FCU, true, false },
    Vtl1SyscallDescriptor{ 0x0021U, "NtQueryInformationToken", "NtQueryInformationToken", 0x26600U, true, false },
    Vtl1SyscallDescriptor{ 0x0023U, "NtQueryVirtualMemory", "NtQueryVirtualMemory", 0x507E0U, true, false },
    Vtl1SyscallDescriptor{ 0x0024U, "NtOpenThreadToken", "NtOpenThreadToken", 0x2641CU, true, false },
    Vtl1SyscallDescriptor{ 0x0025U, "NtQueryInformationThread", "NtQueryInformationThread", 0xA3E24U, true, false },
    Vtl1SyscallDescriptor{ 0x0028U, "NtMapViewOfSection", "NtMapViewOfSection", 0x47918U, true, false },
    Vtl1SyscallDescriptor{ 0x002AU, "NtUnmapViewOfSection", "NtUnmapViewOfSection", 0x47CA8U, true, false },
    Vtl1SyscallDescriptor{ 0x002CU, "NtTerminateProcess", "NtTerminateProcess", 0x8ECD8U, true, false },
    Vtl1SyscallDescriptor{ 0x0031U, "NtQueryPerformanceCounter", "NtQueryPerformanceCounter", 0xAE118U, true, false },
    Vtl1SyscallDescriptor{ 0x0036U, "NtQuerySystemInformation", "NtQuerySystemInformation", 0x2676CU, true, false },
    Vtl1SyscallDescriptor{ 0x003CU, "NtDuplicateObject", "NtDuplicateObject", 0x968A0U, true, false },
    Vtl1SyscallDescriptor{ 0x003EU, "NtClearEvent", "NtClearEvent", 0x8CB74U, true, false },
    Vtl1SyscallDescriptor{ 0x0043U, "NtContinue", "NtContinue", 0xEC220U, true, false },
    Vtl1SyscallDescriptor{ 0x0048U, "NtCreateEvent", "NtCreateEvent", 0x8CC4CU, true, false },
    Vtl1SyscallDescriptor{ 0x0049U, "NtQueryVolumeInformationFile", "NtQueryVolumeInformationFile", 0x26E00U, true, false },
    Vtl1SyscallDescriptor{ 0x004AU, "NtCreateSection", "NtCreateSection", 0x477E0U, true, false },
    Vtl1SyscallDescriptor{ 0x0050U, "NtProtectVirtualMemory", "NtProtectVirtualMemory", 0x506F4U, true, false },
    Vtl1SyscallDescriptor{ 0x0053U, "NtTerminateThread", "NtTerminateThread", 0x8DB3CU, true, false },
    Vtl1SyscallDescriptor{ 0x006EU, "NtAlertMultipleThreadByThreadId", "NtAlertMultipleThreadByThreadId", 0x8C90CU, true, false },
    Vtl1SyscallDescriptor{ 0x0071U, "NtAlertThreadByThreadId", "NtAlertThreadByThreadId", 0x8CAF0U, true, false },
    Vtl1SyscallDescriptor{ 0x0072U, "NtAlertThreadByThreadIdEx", "NtAlertThreadByThreadIdEx", 0x8CB5CU, true, false },
    Vtl1SyscallDescriptor{ 0x0078U, "NtAllocateVirtualMemoryEx", "NtAllocateVirtualMemoryEx", 0x50054U, true, false },
    Vtl1SyscallDescriptor{ 0x0079U, "NtAlpcAcceptConnectPort", "NtAlpcAcceptConnectPort", 0x27478U, true, false },
    Vtl1SyscallDescriptor{ 0x007BU, "NtAlpcConnectPort", "NtAlpcConnectPort", 0x27544U, true, false },
    Vtl1SyscallDescriptor{ 0x008BU, "NtAlpcQueryInformation", "NtAlpcQueryInformation", 0x276F4U, true, false },
    Vtl1SyscallDescriptor{ 0x008EU, "NtAlpcSendWaitReceivePort", "NtAlpcSendWaitReceivePort", 0x27748U, true, false },
    Vtl1SyscallDescriptor{ 0x008FU, "NtAlpcSetInformation", "NtAlpcSetInformation", 0x278CCU, true, false },
    Vtl1SyscallDescriptor{ 0x0090U, "NtAreMappedFilesTheSame", "NtAreMappedFilesTheSame", 0x476DCU, true, false },
    Vtl1SyscallDescriptor{ 0x0092U, "NtAssociateWaitCompletionPacket", "NtAssociateWaitCompletionPacket", 0xA3020U, true, false },
    Vtl1SyscallDescriptor{ 0x0093U, "NtCallEnclave", "NtCallEnclave", 0xEF2C0U, true, false },
    Vtl1SyscallDescriptor{ 0x00A5U, "NtContinueEx", "NtContinueEx", 0xEC230U, true, false },
    Vtl1SyscallDescriptor{ 0x00C7U, "NtCreateSemaphore", "NtCreateSemaphore", 0x8CE5CU, true, false },
    Vtl1SyscallDescriptor{ 0x00C9U, "NtCreateThreadEx", "NtCreateThreadEx", 0xA3750U, true, false },
    Vtl1SyscallDescriptor{ 0x00D5U, "NtCreateWorkerFactory", "NtCreateWorkerFactory", 0xA30ACU, true, false },
    Vtl1SyscallDescriptor{ 0x00FCU, "NtGetCurrentProcessorNumber", "NtGetCurrentProcessorNumber", 0x25F84U, true, false },
    Vtl1SyscallDescriptor{ 0x00FDU, "NtGetCurrentProcessorNumberEx", "NtGetCurrentProcessorNumberEx", 0x25F9CU, true, false },
    Vtl1SyscallDescriptor{ 0x0102U, "NtGetNlsSectionPtr", "NtGetNlsSectionPtr", 0x25FF8U, true, false },
    Vtl1SyscallDescriptor{ 0x011AU, "NtManageHotPatch", "NtManageHotPatch", 0x26104U, true, false },
    Vtl1SyscallDescriptor{ 0x012CU, "NtOpenKeyEx", "NtOpenKeyEx", 0x2640CU, true, false },
    Vtl1SyscallDescriptor{ 0x014DU, "NtQueryDebugFilterState", "NtQueryDebugFilterState", 0x8F534U, true, false },
    Vtl1SyscallDescriptor{ 0x0169U, "NtQuerySecurityObject", "NtQuerySecurityObject", 0x26728U, true, false },
    Vtl1SyscallDescriptor{ 0x016FU, "NtQuerySystemInformationEx", "NtQuerySystemInformationEx", 0x26CF4U, true, false },
    Vtl1SyscallDescriptor{ 0x0175U, "NtRaiseException", "NtRaiseException", 0xEC520U, true, false },
    Vtl1SyscallDescriptor{ 0x017FU, "NtReleaseWorkerFactoryWorker", "NtReleaseWorkerFactoryWorker", 0xA32E0U, true, false },
    Vtl1SyscallDescriptor{ 0x01A2U, "NtSetEventEx", "NtSetEventEx", 0x8D208U, true, false },
    Vtl1SyscallDescriptor{ 0x01B2U, "NtSetInformationWorkerFactory", "NtSetInformationWorkerFactory", 0xA3340U, true, false },
    Vtl1SyscallDescriptor{ 0x01D1U, "NtSystemDebugControl", "NtSystemDebugControl", 0xAE1A4U, true, false },
    Vtl1SyscallDescriptor{ 0x01D2U, "NtTerminateEnclave", "NtTerminateEnclave", 0xA6974U, true, false },
    Vtl1SyscallDescriptor{ 0x01D7U, "NtTraceControl", "NtTraceControl", 0x234CCU, true, false },
    Vtl1SyscallDescriptor{ 0x01E0U, "NtUnmapViewOfSectionEx", "NtUnmapViewOfSectionEx", 0x47CC0U, true, false },
    Vtl1SyscallDescriptor{ 0x01E4U, "NtWaitForAlertByThreadId", "NtWaitForAlertByThreadId", 0x8D220U, true, false },
    Vtl1SyscallDescriptor{ 0x01E7U, "NtWaitForWorkViaWorkerFactory", "NtWaitForWorkViaWorkerFactory", 0xA33F0U, true, false },
}};

/// @brief Secondary index array into `Vtl1Syscalls`, sorted ascending by `name` for O(log N) binary search.
inline constexpr std::array<std::uint16_t, SecureCallsSummary::Vtl1SyscallCount> Vtl1SyscallsNameOrder = {{
    28U, 29U, 30U, 7U, 31U, 32U, 33U, 34U, 35U, 36U, 37U, 38U, 39U, 21U, 5U, 22U,
    40U, 23U, 25U, 41U, 42U, 43U, 20U, 10U, 44U, 45U, 46U, 47U, 15U, 6U, 48U, 13U,
    26U, 49U, 8U, 14U, 11U, 18U, 50U, 19U, 51U, 12U, 24U, 52U, 2U, 53U, 4U, 54U,
    9U, 3U, 55U, 56U, 57U, 17U, 27U, 58U, 16U, 59U, 60U, 1U, 61U, 0U,
}};

static_assert(SecureCalls.size() == SecureCallsSummary::TotalSecureCalls);
static_assert(SecureCallsNameOrder.size() == SecureCalls.size());
static_assert(Vtl1Syscalls.size() == SecureCallsSummary::Vtl1SyscallCount);
static_assert(Vtl1SyscallsNameOrder.size() == Vtl1Syscalls.size());

/// @brief O(log N) compile-time/runtime binary search for a VTL1 secure call descriptor by ID.
[[nodiscard]] constexpr const SecureCallDescriptor* FindSecureCallById(const std::uint16_t id) noexcept
{
    std::size_t low = 0U;
    std::size_t high = SecureCalls.size();
    while (low < high)
    {
        const std::size_t mid = low + ((high - low) / 2U);
        const std::uint16_t cur = SecureCalls[mid].id;
        if (cur == id)
        {
            return &SecureCalls[mid];
        }
        if (cur < id)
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

/// @brief O(log N) compile-time/runtime binary search for a VTL1 secure call descriptor by `SecureCallId`.
[[nodiscard]] constexpr const SecureCallDescriptor* FindSecureCallById(const SecureCallId id) noexcept
{
    return FindSecureCallById(static_cast<std::uint16_t>(id));
}

/// @brief O(log N) compile-time/runtime binary search for a VTL1 secure call descriptor by exact name.
[[nodiscard]] constexpr const SecureCallDescriptor* FindSecureCallByName(const std::string_view name) noexcept
{
    std::size_t low = 0U;
    std::size_t high = SecureCallsNameOrder.size();
    while (low < high)
    {
        const std::size_t mid = low + ((high - low) / 2U);
        const SecureCallDescriptor& entry = SecureCalls[SecureCallsNameOrder[mid]];
        if (entry.name == name)
        {
            return &entry;
        }
        if (entry.name < name)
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

/// @brief O(log N) compile-time/runtime binary search for a VTL1 syscall descriptor by SSN.
[[nodiscard]] constexpr const Vtl1SyscallDescriptor* FindVtl1SyscallBySsn(const std::uint16_t ssn) noexcept
{
    std::size_t low = 0U;
    std::size_t high = Vtl1Syscalls.size();
    while (low < high)
    {
        const std::size_t mid = low + ((high - low) / 2U);
        const std::uint16_t cur = Vtl1Syscalls[mid].ssn;
        if (cur == ssn)
        {
            return &Vtl1Syscalls[mid];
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

/// @brief O(log N) compile-time/runtime binary search for a VTL1 syscall descriptor by exact `Nt*` name.
[[nodiscard]] constexpr const Vtl1SyscallDescriptor* FindVtl1SyscallByName(const std::string_view name) noexcept
{
    std::size_t low = 0U;
    std::size_t high = Vtl1SyscallsNameOrder.size();
    while (low < high)
    {
        const std::size_t mid = low + ((high - low) / 2U);
        const Vtl1SyscallDescriptor& entry = Vtl1Syscalls[Vtl1SyscallsNameOrder[mid]];
        if (entry.name == name)
        {
            return &entry;
        }
        if (entry.name < name)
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
} // namespace CbNt::Native::Builds::Win11_26340_10032

#include "NtMacroGuardPop.inc"
