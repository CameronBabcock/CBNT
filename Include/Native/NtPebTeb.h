#pragma once

/// @file NtPebTeb.h
/// @brief Byte-exact x64 PEB, TEB, loader, process-parameters, and KUSER_SHARED_DATA layouts
///        synthesized directly from Microsoft Windows 11 Build 10.0.26340.10032 PDB symbols (`ntdll.pdb`).
/// @note Every field offset and total structure size is compile-time verified with static_assert on x64.

#include "NtCommon.h"
#include "NtStructs.h"

#include <array>
#include <cstddef>
#include <cstdint>

namespace CbNt::Native
{
#if CBNT_TARGET_64BIT

/// @brief Thread Information Block header at offset 0 of TEB.
/// @note Authoritative x64 layout extracted from Build 10.0.26340.10032 PDB (`ntdll!_NT_TIB`, sizeof = 0x38).
struct NtTib
{
    void* exceptionList{ nullptr }; // +0x000
    void* stackBase{ nullptr }; // +0x008
    void* stackLimit{ nullptr }; // +0x010
    void* subSystemTib{ nullptr }; // +0x018
    void* fiberData{ nullptr }; // +0x020
    void* arbitraryUserPointer{ nullptr }; // +0x028
    void* self{ nullptr }; // +0x030
};

/// @brief Activation frame context descriptor.
/// @note Authoritative x64 layout extracted from Build 10.0.26340.10032 PDB (`ntdll!_TEB_ACTIVE_FRAME_CONTEXT`, sizeof = 0x10).
struct TebActiveFrameContext
{
    std::uint32_t flags{}; // +0x000
    void* frameName{ nullptr }; // +0x008
};

/// @brief Chained TEB active frame node.
/// @note Authoritative x64 layout extracted from Build 10.0.26340.10032 PDB (`ntdll!_TEB_ACTIVE_FRAME`, sizeof = 0x18).
struct TebActiveFrame
{
    std::uint32_t flags{}; // +0x000
    void* previous{ nullptr }; // +0x008
    void* context{ nullptr }; // +0x010
};

/// @brief Per-thread SxS activation context stack.
/// @note Authoritative x64 layout extracted from Build 10.0.26340.10032 PDB (`ntdll!_ACTIVATION_CONTEXT_STACK`, sizeof = 0x28).
struct ActivationContextStack
{
    void* activeFrame{ nullptr }; // +0x000
    ListEntry frameListCache{}; // +0x008
    std::uint32_t flags{}; // +0x018
    std::uint32_t nextCookieSequenceNumber{}; // +0x01C
    std::uint32_t stackId{}; // +0x020
    std::array<std::byte, 0x4U> reservedTail{}; // +0x024
};

/// @brief Per-thread GDI batched command buffer inside TEB.
/// @note Authoritative x64 layout extracted from Build 10.0.26340.10032 PDB (`ntdll!_GDI_TEB_BATCH`, sizeof = 0x4E8).
struct GdiTebBatch
{
    std::array<std::byte, 0x8U> reservedPad0{};
    std::uint64_t hdc{}; // +0x008
    std::array<std::uint32_t, 310U> buffer{}; // +0x010
};

/// @brief Process loader module list root referenced by Peb::ldr.
/// @note Authoritative x64 layout extracted from Build 10.0.26340.10032 PDB (`ntdll!_PEB_LDR_DATA`, sizeof = 0x58).
struct PebLdrData
{
    std::uint32_t length{}; // +0x000
    std::uint8_t initialized{}; // +0x004
    void* ssHandle{ nullptr }; // +0x008
    ListEntry inLoadOrderModuleList{}; // +0x010
    ListEntry inMemoryOrderModuleList{}; // +0x020
    ListEntry inInitializationOrderModuleList{}; // +0x030
    void* entryInProgress{ nullptr }; // +0x040
    std::uint8_t shutdownInProgress{}; // +0x048
    void* shutdownThreadId{ nullptr }; // +0x050
};

/// @brief Loaded module entry linked into PebLdrData lists.
/// @note Authoritative x64 layout extracted from Build 10.0.26340.10032 PDB (`ntdll!_LDR_DATA_TABLE_ENTRY`, sizeof = 0x138).
struct LdrDataTableEntry
{
    ListEntry inLoadOrderLinks{}; // +0x000
    ListEntry inMemoryOrderLinks{}; // +0x010
    ListEntry inInitializationOrderLinks{}; // +0x020
    void* dllBase{ nullptr }; // +0x030
    void* entryPoint{ nullptr }; // +0x038
    std::uint32_t sizeOfImage{}; // +0x040
    UnicodeString fullDllName{}; // +0x048
    UnicodeString baseDllName{}; // +0x058
    std::uint32_t flags{}; // +0x068
    std::uint16_t obsoleteLoadCount{}; // +0x06C
    std::uint16_t tlsIndex{}; // +0x06E
    ListEntry hashLinks{}; // +0x070
    std::uint32_t timeDateStamp{}; // +0x080
    void* entryPointActivationContext{ nullptr }; // +0x088
    void* lock{ nullptr }; // +0x090
    void* ddagNode{ nullptr }; // +0x098
    ListEntry nodeModuleLink{}; // +0x0A0
    void* loadContext{ nullptr }; // +0x0B0
    void* parentDllBase{ nullptr }; // +0x0B8
    void* switchBackContext{ nullptr }; // +0x0C0
    RtlBalancedNode baseAddressIndexNode{}; // +0x0C8
    RtlBalancedNode mappingInfoIndexNode{}; // +0x0E0
    std::uint64_t originalBase{}; // +0x0F8
    LARGE_INTEGER loadTime{}; // +0x100
    std::uint32_t baseNameHashValue{}; // +0x108
    std::int32_t loadReason{}; // +0x10C
    std::uint32_t implicitPathOptions{}; // +0x110
    std::uint32_t referenceCount{}; // +0x114
    std::uint32_t dependentLoadFlags{}; // +0x118
    std::uint8_t signingLevel{}; // +0x11C
    std::uint32_t checkSum{}; // +0x120
    void* activePatchImageBase{ nullptr }; // +0x128
    std::int32_t hotPatchState{}; // +0x130
    std::array<std::byte, 0x4U> reservedTail{}; // +0x134
};

/// @brief Normalized process startup parameters referenced by Peb::processParameters.
/// @note Authoritative x64 layout extracted from Build 10.0.26340.10032 PDB (`ntdll!_RTL_USER_PROCESS_PARAMETERS`, sizeof = 0x450).
struct RtlUserProcessParameters
{
    std::uint32_t maximumLength{}; // +0x000
    std::uint32_t length{}; // +0x004
    std::uint32_t flags{}; // +0x008
    std::uint32_t debugFlags{}; // +0x00C
    void* consoleHandle{ nullptr }; // +0x010
    std::uint32_t consoleFlags{}; // +0x018
    void* standardInput{ nullptr }; // +0x020
    void* standardOutput{ nullptr }; // +0x028
    void* standardError{ nullptr }; // +0x030
    CurDir currentDirectory{}; // +0x038
    UnicodeString dllPath{}; // +0x050
    UnicodeString imagePathName{}; // +0x060
    UnicodeString commandLine{}; // +0x070
    void* environment{ nullptr }; // +0x080
    std::uint32_t startingX{}; // +0x088
    std::uint32_t startingY{}; // +0x08C
    std::uint32_t countX{}; // +0x090
    std::uint32_t countY{}; // +0x094
    std::uint32_t countCharsX{}; // +0x098
    std::uint32_t countCharsY{}; // +0x09C
    std::uint32_t fillAttribute{}; // +0x0A0
    std::uint32_t windowFlags{}; // +0x0A4
    std::uint32_t showWindowFlags{}; // +0x0A8
    UnicodeString windowTitle{}; // +0x0B0
    UnicodeString desktopInfo{}; // +0x0C0
    UnicodeString shellInfo{}; // +0x0D0
    UnicodeString runtimeData{}; // +0x0E0
    std::array<RtlDriveLetterCurDir, 32U> currentDirectores{}; // +0x0F0
    std::uint64_t environmentSize{}; // +0x3F0
    std::uint64_t environmentVersion{}; // +0x3F8
    void* packageDependencyData{ nullptr }; // +0x400
    std::uint32_t processGroupId{}; // +0x408
    std::uint32_t loaderThreads{}; // +0x40C
    UnicodeString redirectionDllName{}; // +0x410
    UnicodeString heapPartitionName{}; // +0x420
    void* defaultThreadpoolCpuSetMasks{ nullptr }; // +0x430
    std::uint32_t defaultThreadpoolCpuSetMaskCount{}; // +0x438
    std::uint32_t defaultThreadpoolThreadMaximum{}; // +0x43C
    std::uint32_t heapMemoryTypeMask{}; // +0x440
    void* attributeList{ nullptr }; // +0x448
};

/// @brief Process Environment Block (PEB) exact layout for Windows 11 x64 Build 26340.10032.
/// @note Authoritative x64 layout extracted from Build 10.0.26340.10032 PDB (`ntdll!_PEB`, sizeof = 0x7D8).
struct Peb
{
    std::uint8_t inheritedAddressSpace{}; // +0x000
    std::uint8_t readImageFileExecOptions{}; // +0x001
    std::uint8_t beingDebugged{}; // +0x002
    std::uint8_t bitField{}; // +0x003
    std::array<std::uint8_t, 4U> padding0{}; // +0x004
    void* mutant{ nullptr }; // +0x008
    void* imageBaseAddress{ nullptr }; // +0x010
    void* ldr{ nullptr }; // +0x018
    void* processParameters{ nullptr }; // +0x020
    void* subSystemData{ nullptr }; // +0x028
    void* processHeap{ nullptr }; // +0x030
    void* fastPebLock{ nullptr }; // +0x038
    void* atlThunkSListPtr{ nullptr }; // +0x040
    void* ifeoKey{ nullptr }; // +0x048
    std::uint32_t crossProcessFlags{}; // +0x050
    std::array<std::uint8_t, 4U> padding1{}; // +0x054
    void* kernelCallbackTable{ nullptr }; // +0x058
    std::uint32_t systemReserved{}; // +0x060
    std::uint32_t atlThunkSListPtr32{}; // +0x064
    void* apiSetMap{ nullptr }; // +0x068
    std::uint32_t tlsExpansionCounter{}; // +0x070
    std::array<std::uint8_t, 4U> padding2{}; // +0x074
    void* tlsBitmap{ nullptr }; // +0x078
    std::array<std::uint32_t, 2U> tlsBitmapBits{}; // +0x080
    void* readOnlySharedMemoryBase{ nullptr }; // +0x088
    void* sharedData{ nullptr }; // +0x090
    void* readOnlyStaticServerData{ nullptr }; // +0x098
    void* ansiCodePageData{ nullptr }; // +0x0A0
    void* oemCodePageData{ nullptr }; // +0x0A8
    void* unicodeCaseTableData{ nullptr }; // +0x0B0
    std::uint32_t numberOfProcessors{}; // +0x0B8
    std::uint32_t ntGlobalFlag{}; // +0x0BC
    LARGE_INTEGER criticalSectionTimeout{}; // +0x0C0
    std::uint64_t heapSegmentReserve{}; // +0x0C8
    std::uint64_t heapSegmentCommit{}; // +0x0D0
    std::uint64_t heapDeCommitTotalFreeThreshold{}; // +0x0D8
    std::uint64_t heapDeCommitFreeBlockThreshold{}; // +0x0E0
    std::uint32_t numberOfHeaps{}; // +0x0E8
    std::uint32_t maximumNumberOfHeaps{}; // +0x0EC
    void* processHeaps{ nullptr }; // +0x0F0
    void* gdiSharedHandleTable{ nullptr }; // +0x0F8
    void* processStarterHelper{ nullptr }; // +0x100
    std::uint32_t gdiDCAttributeList{}; // +0x108
    std::array<std::uint8_t, 4U> padding3{}; // +0x10C
    void* loaderLock{ nullptr }; // +0x110
    std::uint32_t osMajorVersion{}; // +0x118
    std::uint32_t osMinorVersion{}; // +0x11C
    std::uint16_t osBuildNumber{}; // +0x120
    std::uint16_t oscsdVersion{}; // +0x122
    std::uint32_t osPlatformId{}; // +0x124
    std::uint32_t imageSubsystem{}; // +0x128
    std::uint32_t imageSubsystemMajorVersion{}; // +0x12C
    std::uint32_t imageSubsystemMinorVersion{}; // +0x130
    std::array<std::uint8_t, 4U> padding4{}; // +0x134
    std::uint64_t activeProcessAffinityMask{}; // +0x138
    std::array<std::uint32_t, 60U> gdiHandleBuffer{}; // +0x140
    void* postProcessInitRoutine{ nullptr }; // +0x230
    void* tlsExpansionBitmap{ nullptr }; // +0x238
    std::array<std::uint32_t, 32U> tlsExpansionBitmapBits{}; // +0x240
    std::uint32_t sessionId{}; // +0x2C0
    std::array<std::uint8_t, 4U> padding5{}; // +0x2C4
    ULARGE_INTEGER appCompatFlags{}; // +0x2C8
    ULARGE_INTEGER appCompatFlagsUser{}; // +0x2D0
    void* pShimData{ nullptr }; // +0x2D8
    void* appCompatInfo{ nullptr }; // +0x2E0
    UnicodeString csdVersion{}; // +0x2E8
    void* activationContextData{ nullptr }; // +0x2F8
    void* processAssemblyStorageMap{ nullptr }; // +0x300
    void* systemDefaultActivationContextData{ nullptr }; // +0x308
    void* systemAssemblyStorageMap{ nullptr }; // +0x310
    std::uint64_t minimumStackCommit{}; // +0x318
    std::array<void*, 2U> sparePointers{}; // +0x320
    void* patchLoaderData{ nullptr }; // +0x330
    void* chpeV2ProcessInfo{ nullptr }; // +0x338
    std::uint32_t appModelFeatureState{}; // +0x340
    std::array<std::uint32_t, 2U> spareUlongs{}; // +0x344
    std::uint16_t activeCodePage{}; // +0x34C
    std::uint16_t oemCodePage{}; // +0x34E
    std::uint16_t useCaseMapping{}; // +0x350
    std::uint16_t unusedNlsField{}; // +0x352
    void* werRegistrationData{ nullptr }; // +0x358
    void* werShipAssertPtr{ nullptr }; // +0x360
    void* ecCodeBitMap{ nullptr }; // +0x368
    void* pImageHeaderHash{ nullptr }; // +0x370
    std::uint32_t tracingFlags{}; // +0x378
    std::array<std::uint8_t, 4U> padding6{}; // +0x37C
    std::uint64_t csrServerReadOnlySharedMemoryBase{}; // +0x380
    std::uint64_t tppWorkerpListLock{}; // +0x388
    ListEntry tppWorkerpList{}; // +0x390
    std::array<void*, 128U> waitOnAddressHashTable{}; // +0x3A0
    void* telemetryCoverageHeader{ nullptr }; // +0x7A0
    std::uint32_t cloudFileFlags{}; // +0x7A8
    std::uint32_t cloudFileDiagFlags{}; // +0x7AC
    std::int8_t placeholderCompatibilityMode{}; // +0x7B0
    std::array<std::int8_t, 7U> placeholderCompatibilityModeReserved{}; // +0x7B1
    void* leapSecondData{ nullptr }; // +0x7B8
    std::uint32_t leapSecondFlags{}; // +0x7C0
    std::uint32_t ntGlobalFlag2{}; // +0x7C4
    std::uint64_t extendedFeatureDisableMask{}; // +0x7C8
    void* win32ClientProcInfo{ nullptr }; // +0x7D0
};

/// @brief Thread Environment Block (TEB) exact layout for Windows 11 x64 Build 26340.10032.
/// @note Authoritative x64 layout extracted from Build 10.0.26340.10032 PDB (`ntdll!_TEB`, sizeof = 0x1878).
struct Teb
{
    NtTib ntTib{}; // +0x000
    void* environmentPointer{ nullptr }; // +0x038
    ClientId clientId{}; // +0x040
    void* activeRpcHandle{ nullptr }; // +0x050
    void* threadLocalStoragePointer{ nullptr }; // +0x058
    void* processEnvironmentBlock{ nullptr }; // +0x060
    std::uint32_t lastErrorValue{}; // +0x068
    std::uint32_t countOfOwnedCriticalSections{}; // +0x06C
    void* csrClientThread{ nullptr }; // +0x070
    void* win32ThreadInfo{ nullptr }; // +0x078
    std::array<std::uint32_t, 26U> user32Reserved{}; // +0x080
    std::array<std::uint32_t, 5U> userReserved{}; // +0x0E8
    void* wOW32Reserved{ nullptr }; // +0x100
    std::uint32_t currentLocale{}; // +0x108
    std::uint32_t fpSoftwareStatusRegister{}; // +0x10C
    std::array<void*, 16U> reservedForDebuggerInstrumentation{}; // +0x110
    std::array<void*, 25U> systemReserved1{}; // +0x190
    void* heapFlsData{ nullptr }; // +0x258
    std::array<std::uint64_t, 4U> rngState{}; // +0x260
    std::int8_t placeholderCompatibilityMode{}; // +0x280
    std::uint8_t placeholderHydrationAlwaysExplicit{}; // +0x281
    std::array<std::int8_t, 10U> placeholderReserved{}; // +0x282
    std::uint32_t proxiedProcessId{}; // +0x28C
    ActivationContextStack activationStack{}; // +0x290
    std::array<std::uint8_t, 8U> workingOnBehalfTicket{}; // +0x2B8
    std::int32_t exceptionCode{}; // +0x2C0
    std::array<std::uint8_t, 4U> padding0{}; // +0x2C4
    void* activationContextStackPointer{ nullptr }; // +0x2C8
    std::uint64_t instrumentationCallbackSp{}; // +0x2D0
    std::uint64_t instrumentationCallbackPreviousPc{}; // +0x2D8
    std::uint64_t instrumentationCallbackPreviousSp{}; // +0x2E0
    std::uint32_t txFsContext{}; // +0x2E8
    std::uint8_t instrumentationCallbackDisabled{}; // +0x2EC
    std::uint8_t unalignedLoadStoreExceptions{}; // +0x2ED
    std::array<std::uint8_t, 2U> padding1{}; // +0x2EE
    GdiTebBatch gdiTebBatch{}; // +0x2F0
    ClientId realClientId{}; // +0x7D8
    void* gdiCachedProcessHandle{ nullptr }; // +0x7E8
    std::uint32_t gdiClientPID{}; // +0x7F0
    std::uint32_t gdiClientTID{}; // +0x7F4
    void* gdiThreadLocalInfo{ nullptr }; // +0x7F8
    std::array<std::uint64_t, 62U> win32ClientInfo{}; // +0x800
    std::array<void*, 233U> glDispatchTable{}; // +0x9F0
    std::array<std::uint64_t, 29U> glReserved1{}; // +0x1138
    void* glReserved2{ nullptr }; // +0x1220
    void* glSectionInfo{ nullptr }; // +0x1228
    void* glSection{ nullptr }; // +0x1230
    void* glTable{ nullptr }; // +0x1238
    void* glCurrentRC{ nullptr }; // +0x1240
    void* glContext{ nullptr }; // +0x1248
    std::uint32_t lastStatusValue{}; // +0x1250
    std::array<std::uint8_t, 4U> padding2{}; // +0x1254
    UnicodeString staticUnicodeString{}; // +0x1258
    std::array<wchar_t, 261U> staticUnicodeBuffer{}; // +0x1268
    std::array<std::uint8_t, 6U> padding3{}; // +0x1472
    void* deallocationStack{ nullptr }; // +0x1478
    std::array<void*, 64U> tlsSlots{}; // +0x1480
    ListEntry tlsLinks{}; // +0x1680
    void* vdm{ nullptr }; // +0x1690
    void* reservedForNtRpc{ nullptr }; // +0x1698
    std::array<void*, 2U> dbgSsReserved{}; // +0x16A0
    std::uint32_t hardErrorMode{}; // +0x16B0
    std::array<std::uint8_t, 4U> padding4{}; // +0x16B4
    std::array<void*, 11U> instrumentation{}; // +0x16B8
    GUID activityId{}; // +0x1710
    void* subProcessTag{ nullptr }; // +0x1720
    void* perflibData{ nullptr }; // +0x1728
    void* etwTraceData{ nullptr }; // +0x1730
    void* winSockData{ nullptr }; // +0x1738
    std::uint32_t gdiBatchCount{}; // +0x1740
    std::uint32_t currentIdealProcessor{}; // +0x1744
    std::uint32_t guaranteedStackBytes{}; // +0x1748
    std::array<std::uint8_t, 4U> padding5{}; // +0x174C
    void* reservedForPerf{ nullptr }; // +0x1750
    void* reservedForOle{ nullptr }; // +0x1758
    std::uint32_t waitingOnLoaderLock{}; // +0x1760
    std::array<std::uint8_t, 4U> padding6{}; // +0x1764
    void* savedPriorityState{ nullptr }; // +0x1768
    std::uint64_t reservedForCodeCoverage{}; // +0x1770
    void* threadPoolData{ nullptr }; // +0x1778
    void* tlsExpansionSlots{ nullptr }; // +0x1780
    void* chpeV2CpuAreaInfo{ nullptr }; // +0x1788
    void* unused{ nullptr }; // +0x1790
    std::uint32_t muiGeneration{}; // +0x1798
    std::uint32_t isImpersonating{}; // +0x179C
    void* nlsCache{ nullptr }; // +0x17A0
    void* pShimData{ nullptr }; // +0x17A8
    std::uint32_t heapData{}; // +0x17B0
    std::array<std::uint8_t, 4U> padding7{}; // +0x17B4
    void* currentTransactionHandle{ nullptr }; // +0x17B8
    void* activeFrame{ nullptr }; // +0x17C0
    void* flsData{ nullptr }; // +0x17C8
    void* preferredLanguages{ nullptr }; // +0x17D0
    void* userPrefLanguages{ nullptr }; // +0x17D8
    void* mergedPrefLanguages{ nullptr }; // +0x17E0
    std::uint32_t muiImpersonation{}; // +0x17E8
    std::uint16_t crossTebFlags{}; // +0x17EC
    std::uint16_t sameTebFlags{}; // +0x17EE
    void* txnScopeEnterCallback{ nullptr }; // +0x17F0
    void* txnScopeExitCallback{ nullptr }; // +0x17F8
    void* txnScopeContext{ nullptr }; // +0x1800
    std::uint32_t lockCount{}; // +0x1808
    std::int32_t wowTebOffset{}; // +0x180C
    void* resourceRetValue{ nullptr }; // +0x1810
    void* reservedForWdf{ nullptr }; // +0x1818
    std::uint64_t reservedForCrt{}; // +0x1820
    GUID effectiveContainerId{}; // +0x1828
    std::uint64_t lastSleepCounter{}; // +0x1838
    std::uint32_t spinCallCount{}; // +0x1840
    std::array<std::uint8_t, 4U> padding8{}; // +0x1844
    std::uint64_t extendedFeatureDisableMask{}; // +0x1848
    void* schedulerSharedDataSlot{ nullptr }; // +0x1850
    void* heapWalkContext{ nullptr }; // +0x1858
    std::array<std::uint64_t, 2> primaryGroupAffinity{}; // +0x1860
    std::array<std::uint32_t, 2U> rcu{}; // +0x1870
};

/// @brief Read-only kernel/user shared page mapped at 0x7FFE0000.
/// @note Authoritative x64 layout extracted from Build 10.0.26340.10032 PDB (`ntdll!_KUSER_SHARED_DATA`, sizeof = 0xA80).
struct KuserSharedData
{
    std::uint32_t tickCountLowDeprecated{}; // +0x000
    std::uint32_t tickCountMultiplier{}; // +0x004
    KsystemTime interruptTime{}; // +0x008
    KsystemTime systemTime{}; // +0x014
    KsystemTime timeZoneBias{}; // +0x020
    std::uint16_t imageNumberLow{}; // +0x02C
    std::uint16_t imageNumberHigh{}; // +0x02E
    std::array<wchar_t, 260U> ntSystemRoot{}; // +0x030
    std::uint32_t maxStackTraceDepth{}; // +0x238
    std::uint32_t cryptoExponent{}; // +0x23C
    std::uint32_t timeZoneId{}; // +0x240
    std::uint32_t largePageMinimum{}; // +0x244
    std::uint32_t aitSamplingValue{}; // +0x248
    std::uint32_t appCompatFlag{}; // +0x24C
    std::uint64_t rngSeedVersion{}; // +0x250
    std::uint32_t globalValidationRunlevel{}; // +0x258
    std::int32_t timeZoneBiasStamp{}; // +0x25C
    std::uint32_t ntBuildNumber{}; // +0x260
    std::int32_t ntProductType{}; // +0x264
    std::uint8_t productTypeIsValid{}; // +0x268
    std::array<std::uint8_t, 1U> reserved0{}; // +0x269
    std::uint16_t nativeProcessorArchitecture{}; // +0x26A
    std::uint32_t ntMajorVersion{}; // +0x26C
    std::uint32_t ntMinorVersion{}; // +0x270
    std::array<std::uint8_t, 64U> processorFeatures{}; // +0x274
    std::uint32_t reserved1{}; // +0x2B4
    std::uint32_t reserved3{}; // +0x2B8
    std::uint32_t timeSlip{}; // +0x2BC
    std::int32_t alternativeArchitecture{}; // +0x2C0
    std::uint32_t bootId{}; // +0x2C4
    LARGE_INTEGER systemExpirationDate{}; // +0x2C8
    std::uint32_t suiteMask{}; // +0x2D0
    std::uint8_t kdDebuggerEnabled{}; // +0x2D4
    std::uint8_t mitigationPolicies{}; // +0x2D5
    std::uint16_t cyclesPerYield{}; // +0x2D6
    std::uint32_t activeConsoleId{}; // +0x2D8
    std::uint32_t dismountCount{}; // +0x2DC
    std::uint32_t comPlusPackage{}; // +0x2E0
    std::uint32_t lastSystemRITEventTickCount{}; // +0x2E4
    std::uint32_t numberOfPhysicalPages{}; // +0x2E8
    std::uint8_t safeBootMode{}; // +0x2EC
    std::uint8_t virtualizationFlags{}; // +0x2ED
    std::array<std::uint8_t, 2U> reserved12{}; // +0x2EE
    std::uint32_t sharedDataFlags{}; // +0x2F0
    std::array<std::uint32_t, 1U> dataFlagsPad{}; // +0x2F4
    std::uint64_t testRetInstruction{}; // +0x2F8
    std::int64_t qpcFrequency{}; // +0x300
    std::uint32_t systemCall{}; // +0x308
    std::uint32_t reserved2{}; // +0x30C
    std::uint64_t fullNumberOfPhysicalPages{}; // +0x310
    std::array<std::uint64_t, 1U> systemCallPad{}; // +0x318
    KsystemTime tickCount{}; // +0x320
    std::array<std::uint32_t, 1U> tickCountPad{}; // +0x32C
    std::uint32_t cookie{}; // +0x330
    std::array<std::uint32_t, 1U> cookiePad{}; // +0x334
    std::int64_t consoleSessionForegroundProcessId{}; // +0x338
    std::uint64_t timeUpdateLock{}; // +0x340
    std::uint64_t baselineSystemTimeQpc{}; // +0x348
    std::uint64_t baselineInterruptTimeQpc{}; // +0x350
    std::uint64_t qpcSystemTimeIncrement{}; // +0x358
    std::uint64_t qpcInterruptTimeIncrement{}; // +0x360
    std::uint8_t qpcSystemTimeIncrementShift{}; // +0x368
    std::uint8_t qpcInterruptTimeIncrementShift{}; // +0x369
    std::uint16_t unparkedProcessorCount{}; // +0x36A
    std::array<std::uint32_t, 4U> enclaveFeatureMask{}; // +0x36C
    std::uint32_t telemetryCoverageRound{}; // +0x37C
    std::array<std::uint16_t, 16U> userModeGlobalLogger{}; // +0x380
    std::uint32_t imageFileExecutionOptions{}; // +0x3A0
    std::uint32_t langGenerationCount{}; // +0x3A4
    std::uint64_t reserved4{}; // +0x3A8
    std::uint64_t interruptTimeBias{}; // +0x3B0
    std::uint64_t qpcBias{}; // +0x3B8
    std::uint32_t activeProcessorCount{}; // +0x3C0
    std::uint8_t activeGroupCount{}; // +0x3C4
    std::uint8_t reserved9{}; // +0x3C5
    std::uint16_t qpcData{}; // +0x3C6
    LARGE_INTEGER timeZoneBiasEffectiveStart{}; // +0x3C8
    LARGE_INTEGER timeZoneBiasEffectiveEnd{}; // +0x3D0
    std::array<std::byte, 0x348U> xState{}; // +0x3D8
    KsystemTime featureConfigurationChangeStamp{}; // +0x720
    std::uint32_t spare{}; // +0x72C
    std::uint64_t userPointerAuthMask{}; // +0x730
    std::array<std::uint32_t, 210U> reserved10{}; // +0x738
};


/// @brief Named GS-segment offsets for fast lock-free TEB/PEB reads on x64.
struct TebGsOffsets
{
    constexpr static std::uint32_t Self = 0x30U;
    constexpr static std::uint32_t ProcessEnvironmentBlock = 0x60U;
};

/// @brief Returns the calling thread's TEB pointer via x64 GS:[0x30].
[[nodiscard]] inline Teb* CurrentTeb() noexcept
{
#if CBNT_TARGET_X64
    return std::bit_cast<Teb*>(__readgsqword(TebGsOffsets::Self));
#else
    return nullptr;
#endif
}

/// @brief Returns the current process's PEB pointer via x64 GS:[0x60].
[[nodiscard]] inline Peb* CurrentPeb() noexcept
{
#if CBNT_TARGET_X64
    return std::bit_cast<Peb*>(__readgsqword(TebGsOffsets::ProcessEnvironmentBlock));
#else
    return nullptr;
#endif
}

/// @brief Returns a read-only pointer to the fixed KUSER_SHARED_DATA mapping at 0x7FFE0000.
[[nodiscard]] inline const KuserSharedData* CurrentKuserSharedData() noexcept
{
    return std::bit_cast<const KuserSharedData*>(KuserSharedOffsets::BaseAddress);
}

// Compile-time PDB layout verification (size + every emitted field offset)
static_assert(sizeof(NtTib) == 0x38U);
static_assert(offsetof(NtTib, exceptionList) == 0x0U);
static_assert(offsetof(NtTib, stackBase) == 0x8U);
static_assert(offsetof(NtTib, stackLimit) == 0x10U);
static_assert(offsetof(NtTib, subSystemTib) == 0x18U);
static_assert(offsetof(NtTib, fiberData) == 0x20U);
static_assert(offsetof(NtTib, arbitraryUserPointer) == 0x28U);
static_assert(offsetof(NtTib, self) == 0x30U);
static_assert(sizeof(TebActiveFrameContext) == 0x10U);
static_assert(offsetof(TebActiveFrameContext, flags) == 0x0U);
static_assert(offsetof(TebActiveFrameContext, frameName) == 0x8U);
static_assert(sizeof(TebActiveFrame) == 0x18U);
static_assert(offsetof(TebActiveFrame, flags) == 0x0U);
static_assert(offsetof(TebActiveFrame, previous) == 0x8U);
static_assert(offsetof(TebActiveFrame, context) == 0x10U);
static_assert(sizeof(ActivationContextStack) == 0x28U);
static_assert(offsetof(ActivationContextStack, activeFrame) == 0x0U);
static_assert(offsetof(ActivationContextStack, frameListCache) == 0x8U);
static_assert(offsetof(ActivationContextStack, flags) == 0x18U);
static_assert(offsetof(ActivationContextStack, nextCookieSequenceNumber) == 0x1CU);
static_assert(offsetof(ActivationContextStack, stackId) == 0x20U);
static_assert(sizeof(GdiTebBatch) == 0x4E8U);
static_assert(offsetof(GdiTebBatch, hdc) == 0x8U);
static_assert(offsetof(GdiTebBatch, buffer) == 0x10U);
static_assert(sizeof(PebLdrData) == 0x58U);
static_assert(offsetof(PebLdrData, length) == 0x0U);
static_assert(offsetof(PebLdrData, initialized) == 0x4U);
static_assert(offsetof(PebLdrData, ssHandle) == 0x8U);
static_assert(offsetof(PebLdrData, inLoadOrderModuleList) == 0x10U);
static_assert(offsetof(PebLdrData, inMemoryOrderModuleList) == 0x20U);
static_assert(offsetof(PebLdrData, inInitializationOrderModuleList) == 0x30U);
static_assert(offsetof(PebLdrData, entryInProgress) == 0x40U);
static_assert(offsetof(PebLdrData, shutdownInProgress) == 0x48U);
static_assert(offsetof(PebLdrData, shutdownThreadId) == 0x50U);
static_assert(sizeof(LdrDataTableEntry) == 0x138U);
static_assert(offsetof(LdrDataTableEntry, inLoadOrderLinks) == 0x0U);
static_assert(offsetof(LdrDataTableEntry, inMemoryOrderLinks) == 0x10U);
static_assert(offsetof(LdrDataTableEntry, inInitializationOrderLinks) == 0x20U);
static_assert(offsetof(LdrDataTableEntry, dllBase) == 0x30U);
static_assert(offsetof(LdrDataTableEntry, entryPoint) == 0x38U);
static_assert(offsetof(LdrDataTableEntry, sizeOfImage) == 0x40U);
static_assert(offsetof(LdrDataTableEntry, fullDllName) == 0x48U);
static_assert(offsetof(LdrDataTableEntry, baseDllName) == 0x58U);
static_assert(offsetof(LdrDataTableEntry, flags) == 0x68U);
static_assert(offsetof(LdrDataTableEntry, obsoleteLoadCount) == 0x6CU);
static_assert(offsetof(LdrDataTableEntry, tlsIndex) == 0x6EU);
static_assert(offsetof(LdrDataTableEntry, hashLinks) == 0x70U);
static_assert(offsetof(LdrDataTableEntry, timeDateStamp) == 0x80U);
static_assert(offsetof(LdrDataTableEntry, entryPointActivationContext) == 0x88U);
static_assert(offsetof(LdrDataTableEntry, lock) == 0x90U);
static_assert(offsetof(LdrDataTableEntry, ddagNode) == 0x98U);
static_assert(offsetof(LdrDataTableEntry, nodeModuleLink) == 0xA0U);
static_assert(offsetof(LdrDataTableEntry, loadContext) == 0xB0U);
static_assert(offsetof(LdrDataTableEntry, parentDllBase) == 0xB8U);
static_assert(offsetof(LdrDataTableEntry, switchBackContext) == 0xC0U);
static_assert(offsetof(LdrDataTableEntry, baseAddressIndexNode) == 0xC8U);
static_assert(offsetof(LdrDataTableEntry, mappingInfoIndexNode) == 0xE0U);
static_assert(offsetof(LdrDataTableEntry, originalBase) == 0xF8U);
static_assert(offsetof(LdrDataTableEntry, loadTime) == 0x100U);
static_assert(offsetof(LdrDataTableEntry, baseNameHashValue) == 0x108U);
static_assert(offsetof(LdrDataTableEntry, loadReason) == 0x10CU);
static_assert(offsetof(LdrDataTableEntry, implicitPathOptions) == 0x110U);
static_assert(offsetof(LdrDataTableEntry, referenceCount) == 0x114U);
static_assert(offsetof(LdrDataTableEntry, dependentLoadFlags) == 0x118U);
static_assert(offsetof(LdrDataTableEntry, signingLevel) == 0x11CU);
static_assert(offsetof(LdrDataTableEntry, checkSum) == 0x120U);
static_assert(offsetof(LdrDataTableEntry, activePatchImageBase) == 0x128U);
static_assert(offsetof(LdrDataTableEntry, hotPatchState) == 0x130U);
static_assert(sizeof(RtlUserProcessParameters) == 0x450U);
static_assert(offsetof(RtlUserProcessParameters, maximumLength) == 0x0U);
static_assert(offsetof(RtlUserProcessParameters, length) == 0x4U);
static_assert(offsetof(RtlUserProcessParameters, flags) == 0x8U);
static_assert(offsetof(RtlUserProcessParameters, debugFlags) == 0xCU);
static_assert(offsetof(RtlUserProcessParameters, consoleHandle) == 0x10U);
static_assert(offsetof(RtlUserProcessParameters, consoleFlags) == 0x18U);
static_assert(offsetof(RtlUserProcessParameters, standardInput) == 0x20U);
static_assert(offsetof(RtlUserProcessParameters, standardOutput) == 0x28U);
static_assert(offsetof(RtlUserProcessParameters, standardError) == 0x30U);
static_assert(offsetof(RtlUserProcessParameters, currentDirectory) == 0x38U);
static_assert(offsetof(RtlUserProcessParameters, dllPath) == 0x50U);
static_assert(offsetof(RtlUserProcessParameters, imagePathName) == 0x60U);
static_assert(offsetof(RtlUserProcessParameters, commandLine) == 0x70U);
static_assert(offsetof(RtlUserProcessParameters, environment) == 0x80U);
static_assert(offsetof(RtlUserProcessParameters, startingX) == 0x88U);
static_assert(offsetof(RtlUserProcessParameters, startingY) == 0x8CU);
static_assert(offsetof(RtlUserProcessParameters, countX) == 0x90U);
static_assert(offsetof(RtlUserProcessParameters, countY) == 0x94U);
static_assert(offsetof(RtlUserProcessParameters, countCharsX) == 0x98U);
static_assert(offsetof(RtlUserProcessParameters, countCharsY) == 0x9CU);
static_assert(offsetof(RtlUserProcessParameters, fillAttribute) == 0xA0U);
static_assert(offsetof(RtlUserProcessParameters, windowFlags) == 0xA4U);
static_assert(offsetof(RtlUserProcessParameters, showWindowFlags) == 0xA8U);
static_assert(offsetof(RtlUserProcessParameters, windowTitle) == 0xB0U);
static_assert(offsetof(RtlUserProcessParameters, desktopInfo) == 0xC0U);
static_assert(offsetof(RtlUserProcessParameters, shellInfo) == 0xD0U);
static_assert(offsetof(RtlUserProcessParameters, runtimeData) == 0xE0U);
static_assert(offsetof(RtlUserProcessParameters, currentDirectores) == 0xF0U);
static_assert(offsetof(RtlUserProcessParameters, environmentSize) == 0x3F0U);
static_assert(offsetof(RtlUserProcessParameters, environmentVersion) == 0x3F8U);
static_assert(offsetof(RtlUserProcessParameters, packageDependencyData) == 0x400U);
static_assert(offsetof(RtlUserProcessParameters, processGroupId) == 0x408U);
static_assert(offsetof(RtlUserProcessParameters, loaderThreads) == 0x40CU);
static_assert(offsetof(RtlUserProcessParameters, redirectionDllName) == 0x410U);
static_assert(offsetof(RtlUserProcessParameters, heapPartitionName) == 0x420U);
static_assert(offsetof(RtlUserProcessParameters, defaultThreadpoolCpuSetMasks) == 0x430U);
static_assert(offsetof(RtlUserProcessParameters, defaultThreadpoolCpuSetMaskCount) == 0x438U);
static_assert(offsetof(RtlUserProcessParameters, defaultThreadpoolThreadMaximum) == 0x43CU);
static_assert(offsetof(RtlUserProcessParameters, heapMemoryTypeMask) == 0x440U);
static_assert(offsetof(RtlUserProcessParameters, attributeList) == 0x448U);
static_assert(sizeof(Peb) == 0x7D8U);
static_assert(offsetof(Peb, inheritedAddressSpace) == 0x0U);
static_assert(offsetof(Peb, readImageFileExecOptions) == 0x1U);
static_assert(offsetof(Peb, beingDebugged) == 0x2U);
static_assert(offsetof(Peb, bitField) == 0x3U);
static_assert(offsetof(Peb, padding0) == 0x4U);
static_assert(offsetof(Peb, mutant) == 0x8U);
static_assert(offsetof(Peb, imageBaseAddress) == 0x10U);
static_assert(offsetof(Peb, ldr) == 0x18U);
static_assert(offsetof(Peb, processParameters) == 0x20U);
static_assert(offsetof(Peb, subSystemData) == 0x28U);
static_assert(offsetof(Peb, processHeap) == 0x30U);
static_assert(offsetof(Peb, fastPebLock) == 0x38U);
static_assert(offsetof(Peb, atlThunkSListPtr) == 0x40U);
static_assert(offsetof(Peb, ifeoKey) == 0x48U);
static_assert(offsetof(Peb, crossProcessFlags) == 0x50U);
static_assert(offsetof(Peb, padding1) == 0x54U);
static_assert(offsetof(Peb, kernelCallbackTable) == 0x58U);
static_assert(offsetof(Peb, systemReserved) == 0x60U);
static_assert(offsetof(Peb, atlThunkSListPtr32) == 0x64U);
static_assert(offsetof(Peb, apiSetMap) == 0x68U);
static_assert(offsetof(Peb, tlsExpansionCounter) == 0x70U);
static_assert(offsetof(Peb, padding2) == 0x74U);
static_assert(offsetof(Peb, tlsBitmap) == 0x78U);
static_assert(offsetof(Peb, tlsBitmapBits) == 0x80U);
static_assert(offsetof(Peb, readOnlySharedMemoryBase) == 0x88U);
static_assert(offsetof(Peb, sharedData) == 0x90U);
static_assert(offsetof(Peb, readOnlyStaticServerData) == 0x98U);
static_assert(offsetof(Peb, ansiCodePageData) == 0xA0U);
static_assert(offsetof(Peb, oemCodePageData) == 0xA8U);
static_assert(offsetof(Peb, unicodeCaseTableData) == 0xB0U);
static_assert(offsetof(Peb, numberOfProcessors) == 0xB8U);
static_assert(offsetof(Peb, ntGlobalFlag) == 0xBCU);
static_assert(offsetof(Peb, criticalSectionTimeout) == 0xC0U);
static_assert(offsetof(Peb, heapSegmentReserve) == 0xC8U);
static_assert(offsetof(Peb, heapSegmentCommit) == 0xD0U);
static_assert(offsetof(Peb, heapDeCommitTotalFreeThreshold) == 0xD8U);
static_assert(offsetof(Peb, heapDeCommitFreeBlockThreshold) == 0xE0U);
static_assert(offsetof(Peb, numberOfHeaps) == 0xE8U);
static_assert(offsetof(Peb, maximumNumberOfHeaps) == 0xECU);
static_assert(offsetof(Peb, processHeaps) == 0xF0U);
static_assert(offsetof(Peb, gdiSharedHandleTable) == 0xF8U);
static_assert(offsetof(Peb, processStarterHelper) == 0x100U);
static_assert(offsetof(Peb, gdiDCAttributeList) == 0x108U);
static_assert(offsetof(Peb, padding3) == 0x10CU);
static_assert(offsetof(Peb, loaderLock) == 0x110U);
static_assert(offsetof(Peb, osMajorVersion) == 0x118U);
static_assert(offsetof(Peb, osMinorVersion) == 0x11CU);
static_assert(offsetof(Peb, osBuildNumber) == 0x120U);
static_assert(offsetof(Peb, oscsdVersion) == 0x122U);
static_assert(offsetof(Peb, osPlatformId) == 0x124U);
static_assert(offsetof(Peb, imageSubsystem) == 0x128U);
static_assert(offsetof(Peb, imageSubsystemMajorVersion) == 0x12CU);
static_assert(offsetof(Peb, imageSubsystemMinorVersion) == 0x130U);
static_assert(offsetof(Peb, padding4) == 0x134U);
static_assert(offsetof(Peb, activeProcessAffinityMask) == 0x138U);
static_assert(offsetof(Peb, gdiHandleBuffer) == 0x140U);
static_assert(offsetof(Peb, postProcessInitRoutine) == 0x230U);
static_assert(offsetof(Peb, tlsExpansionBitmap) == 0x238U);
static_assert(offsetof(Peb, tlsExpansionBitmapBits) == 0x240U);
static_assert(offsetof(Peb, sessionId) == 0x2C0U);
static_assert(offsetof(Peb, padding5) == 0x2C4U);
static_assert(offsetof(Peb, appCompatFlags) == 0x2C8U);
static_assert(offsetof(Peb, appCompatFlagsUser) == 0x2D0U);
static_assert(offsetof(Peb, pShimData) == 0x2D8U);
static_assert(offsetof(Peb, appCompatInfo) == 0x2E0U);
static_assert(offsetof(Peb, csdVersion) == 0x2E8U);
static_assert(offsetof(Peb, activationContextData) == 0x2F8U);
static_assert(offsetof(Peb, processAssemblyStorageMap) == 0x300U);
static_assert(offsetof(Peb, systemDefaultActivationContextData) == 0x308U);
static_assert(offsetof(Peb, systemAssemblyStorageMap) == 0x310U);
static_assert(offsetof(Peb, minimumStackCommit) == 0x318U);
static_assert(offsetof(Peb, sparePointers) == 0x320U);
static_assert(offsetof(Peb, patchLoaderData) == 0x330U);
static_assert(offsetof(Peb, chpeV2ProcessInfo) == 0x338U);
static_assert(offsetof(Peb, appModelFeatureState) == 0x340U);
static_assert(offsetof(Peb, spareUlongs) == 0x344U);
static_assert(offsetof(Peb, activeCodePage) == 0x34CU);
static_assert(offsetof(Peb, oemCodePage) == 0x34EU);
static_assert(offsetof(Peb, useCaseMapping) == 0x350U);
static_assert(offsetof(Peb, unusedNlsField) == 0x352U);
static_assert(offsetof(Peb, werRegistrationData) == 0x358U);
static_assert(offsetof(Peb, werShipAssertPtr) == 0x360U);
static_assert(offsetof(Peb, ecCodeBitMap) == 0x368U);
static_assert(offsetof(Peb, pImageHeaderHash) == 0x370U);
static_assert(offsetof(Peb, tracingFlags) == 0x378U);
static_assert(offsetof(Peb, padding6) == 0x37CU);
static_assert(offsetof(Peb, csrServerReadOnlySharedMemoryBase) == 0x380U);
static_assert(offsetof(Peb, tppWorkerpListLock) == 0x388U);
static_assert(offsetof(Peb, tppWorkerpList) == 0x390U);
static_assert(offsetof(Peb, waitOnAddressHashTable) == 0x3A0U);
static_assert(offsetof(Peb, telemetryCoverageHeader) == 0x7A0U);
static_assert(offsetof(Peb, cloudFileFlags) == 0x7A8U);
static_assert(offsetof(Peb, cloudFileDiagFlags) == 0x7ACU);
static_assert(offsetof(Peb, placeholderCompatibilityMode) == 0x7B0U);
static_assert(offsetof(Peb, placeholderCompatibilityModeReserved) == 0x7B1U);
static_assert(offsetof(Peb, leapSecondData) == 0x7B8U);
static_assert(offsetof(Peb, leapSecondFlags) == 0x7C0U);
static_assert(offsetof(Peb, ntGlobalFlag2) == 0x7C4U);
static_assert(offsetof(Peb, extendedFeatureDisableMask) == 0x7C8U);
static_assert(offsetof(Peb, win32ClientProcInfo) == 0x7D0U);
static_assert(sizeof(Teb) == 0x1878U);
static_assert(offsetof(Teb, ntTib) == 0x0U);
static_assert(offsetof(Teb, environmentPointer) == 0x38U);
static_assert(offsetof(Teb, clientId) == 0x40U);
static_assert(offsetof(Teb, activeRpcHandle) == 0x50U);
static_assert(offsetof(Teb, threadLocalStoragePointer) == 0x58U);
static_assert(offsetof(Teb, processEnvironmentBlock) == 0x60U);
static_assert(offsetof(Teb, lastErrorValue) == 0x68U);
static_assert(offsetof(Teb, countOfOwnedCriticalSections) == 0x6CU);
static_assert(offsetof(Teb, csrClientThread) == 0x70U);
static_assert(offsetof(Teb, win32ThreadInfo) == 0x78U);
static_assert(offsetof(Teb, user32Reserved) == 0x80U);
static_assert(offsetof(Teb, userReserved) == 0xE8U);
static_assert(offsetof(Teb, wOW32Reserved) == 0x100U);
static_assert(offsetof(Teb, currentLocale) == 0x108U);
static_assert(offsetof(Teb, fpSoftwareStatusRegister) == 0x10CU);
static_assert(offsetof(Teb, reservedForDebuggerInstrumentation) == 0x110U);
static_assert(offsetof(Teb, systemReserved1) == 0x190U);
static_assert(offsetof(Teb, heapFlsData) == 0x258U);
static_assert(offsetof(Teb, rngState) == 0x260U);
static_assert(offsetof(Teb, placeholderCompatibilityMode) == 0x280U);
static_assert(offsetof(Teb, placeholderHydrationAlwaysExplicit) == 0x281U);
static_assert(offsetof(Teb, placeholderReserved) == 0x282U);
static_assert(offsetof(Teb, proxiedProcessId) == 0x28CU);
static_assert(offsetof(Teb, activationStack) == 0x290U);
static_assert(offsetof(Teb, workingOnBehalfTicket) == 0x2B8U);
static_assert(offsetof(Teb, exceptionCode) == 0x2C0U);
static_assert(offsetof(Teb, padding0) == 0x2C4U);
static_assert(offsetof(Teb, activationContextStackPointer) == 0x2C8U);
static_assert(offsetof(Teb, instrumentationCallbackSp) == 0x2D0U);
static_assert(offsetof(Teb, instrumentationCallbackPreviousPc) == 0x2D8U);
static_assert(offsetof(Teb, instrumentationCallbackPreviousSp) == 0x2E0U);
static_assert(offsetof(Teb, txFsContext) == 0x2E8U);
static_assert(offsetof(Teb, instrumentationCallbackDisabled) == 0x2ECU);
static_assert(offsetof(Teb, unalignedLoadStoreExceptions) == 0x2EDU);
static_assert(offsetof(Teb, padding1) == 0x2EEU);
static_assert(offsetof(Teb, gdiTebBatch) == 0x2F0U);
static_assert(offsetof(Teb, realClientId) == 0x7D8U);
static_assert(offsetof(Teb, gdiCachedProcessHandle) == 0x7E8U);
static_assert(offsetof(Teb, gdiClientPID) == 0x7F0U);
static_assert(offsetof(Teb, gdiClientTID) == 0x7F4U);
static_assert(offsetof(Teb, gdiThreadLocalInfo) == 0x7F8U);
static_assert(offsetof(Teb, win32ClientInfo) == 0x800U);
static_assert(offsetof(Teb, glDispatchTable) == 0x9F0U);
static_assert(offsetof(Teb, glReserved1) == 0x1138U);
static_assert(offsetof(Teb, glReserved2) == 0x1220U);
static_assert(offsetof(Teb, glSectionInfo) == 0x1228U);
static_assert(offsetof(Teb, glSection) == 0x1230U);
static_assert(offsetof(Teb, glTable) == 0x1238U);
static_assert(offsetof(Teb, glCurrentRC) == 0x1240U);
static_assert(offsetof(Teb, glContext) == 0x1248U);
static_assert(offsetof(Teb, lastStatusValue) == 0x1250U);
static_assert(offsetof(Teb, padding2) == 0x1254U);
static_assert(offsetof(Teb, staticUnicodeString) == 0x1258U);
static_assert(offsetof(Teb, staticUnicodeBuffer) == 0x1268U);
static_assert(offsetof(Teb, padding3) == 0x1472U);
static_assert(offsetof(Teb, deallocationStack) == 0x1478U);
static_assert(offsetof(Teb, tlsSlots) == 0x1480U);
static_assert(offsetof(Teb, tlsLinks) == 0x1680U);
static_assert(offsetof(Teb, vdm) == 0x1690U);
static_assert(offsetof(Teb, reservedForNtRpc) == 0x1698U);
static_assert(offsetof(Teb, dbgSsReserved) == 0x16A0U);
static_assert(offsetof(Teb, hardErrorMode) == 0x16B0U);
static_assert(offsetof(Teb, padding4) == 0x16B4U);
static_assert(offsetof(Teb, instrumentation) == 0x16B8U);
static_assert(offsetof(Teb, activityId) == 0x1710U);
static_assert(offsetof(Teb, subProcessTag) == 0x1720U);
static_assert(offsetof(Teb, perflibData) == 0x1728U);
static_assert(offsetof(Teb, etwTraceData) == 0x1730U);
static_assert(offsetof(Teb, winSockData) == 0x1738U);
static_assert(offsetof(Teb, gdiBatchCount) == 0x1740U);
static_assert(offsetof(Teb, currentIdealProcessor) == 0x1744U);
static_assert(offsetof(Teb, guaranteedStackBytes) == 0x1748U);
static_assert(offsetof(Teb, padding5) == 0x174CU);
static_assert(offsetof(Teb, reservedForPerf) == 0x1750U);
static_assert(offsetof(Teb, reservedForOle) == 0x1758U);
static_assert(offsetof(Teb, waitingOnLoaderLock) == 0x1760U);
static_assert(offsetof(Teb, padding6) == 0x1764U);
static_assert(offsetof(Teb, savedPriorityState) == 0x1768U);
static_assert(offsetof(Teb, reservedForCodeCoverage) == 0x1770U);
static_assert(offsetof(Teb, threadPoolData) == 0x1778U);
static_assert(offsetof(Teb, tlsExpansionSlots) == 0x1780U);
static_assert(offsetof(Teb, chpeV2CpuAreaInfo) == 0x1788U);
static_assert(offsetof(Teb, unused) == 0x1790U);
static_assert(offsetof(Teb, muiGeneration) == 0x1798U);
static_assert(offsetof(Teb, isImpersonating) == 0x179CU);
static_assert(offsetof(Teb, nlsCache) == 0x17A0U);
static_assert(offsetof(Teb, pShimData) == 0x17A8U);
static_assert(offsetof(Teb, heapData) == 0x17B0U);
static_assert(offsetof(Teb, padding7) == 0x17B4U);
static_assert(offsetof(Teb, currentTransactionHandle) == 0x17B8U);
static_assert(offsetof(Teb, activeFrame) == 0x17C0U);
static_assert(offsetof(Teb, flsData) == 0x17C8U);
static_assert(offsetof(Teb, preferredLanguages) == 0x17D0U);
static_assert(offsetof(Teb, userPrefLanguages) == 0x17D8U);
static_assert(offsetof(Teb, mergedPrefLanguages) == 0x17E0U);
static_assert(offsetof(Teb, muiImpersonation) == 0x17E8U);
static_assert(offsetof(Teb, crossTebFlags) == 0x17ECU);
static_assert(offsetof(Teb, sameTebFlags) == 0x17EEU);
static_assert(offsetof(Teb, txnScopeEnterCallback) == 0x17F0U);
static_assert(offsetof(Teb, txnScopeExitCallback) == 0x17F8U);
static_assert(offsetof(Teb, txnScopeContext) == 0x1800U);
static_assert(offsetof(Teb, lockCount) == 0x1808U);
static_assert(offsetof(Teb, wowTebOffset) == 0x180CU);
static_assert(offsetof(Teb, resourceRetValue) == 0x1810U);
static_assert(offsetof(Teb, reservedForWdf) == 0x1818U);
static_assert(offsetof(Teb, reservedForCrt) == 0x1820U);
static_assert(offsetof(Teb, effectiveContainerId) == 0x1828U);
static_assert(offsetof(Teb, lastSleepCounter) == 0x1838U);
static_assert(offsetof(Teb, spinCallCount) == 0x1840U);
static_assert(offsetof(Teb, padding8) == 0x1844U);
static_assert(offsetof(Teb, extendedFeatureDisableMask) == 0x1848U);
static_assert(offsetof(Teb, schedulerSharedDataSlot) == 0x1850U);
static_assert(offsetof(Teb, heapWalkContext) == 0x1858U);
static_assert(offsetof(Teb, primaryGroupAffinity) == 0x1860U);
static_assert(offsetof(Teb, rcu) == 0x1870U);
static_assert(sizeof(KuserSharedData) == 0xA80U);
static_assert(offsetof(KuserSharedData, tickCountLowDeprecated) == 0x0U);
static_assert(offsetof(KuserSharedData, tickCountMultiplier) == 0x4U);
static_assert(offsetof(KuserSharedData, interruptTime) == 0x8U);
static_assert(offsetof(KuserSharedData, systemTime) == 0x14U);
static_assert(offsetof(KuserSharedData, timeZoneBias) == 0x20U);
static_assert(offsetof(KuserSharedData, imageNumberLow) == 0x2CU);
static_assert(offsetof(KuserSharedData, imageNumberHigh) == 0x2EU);
static_assert(offsetof(KuserSharedData, ntSystemRoot) == 0x30U);
static_assert(offsetof(KuserSharedData, maxStackTraceDepth) == 0x238U);
static_assert(offsetof(KuserSharedData, cryptoExponent) == 0x23CU);
static_assert(offsetof(KuserSharedData, timeZoneId) == 0x240U);
static_assert(offsetof(KuserSharedData, largePageMinimum) == 0x244U);
static_assert(offsetof(KuserSharedData, aitSamplingValue) == 0x248U);
static_assert(offsetof(KuserSharedData, appCompatFlag) == 0x24CU);
static_assert(offsetof(KuserSharedData, rngSeedVersion) == 0x250U);
static_assert(offsetof(KuserSharedData, globalValidationRunlevel) == 0x258U);
static_assert(offsetof(KuserSharedData, timeZoneBiasStamp) == 0x25CU);
static_assert(offsetof(KuserSharedData, ntBuildNumber) == 0x260U);
static_assert(offsetof(KuserSharedData, ntProductType) == 0x264U);
static_assert(offsetof(KuserSharedData, productTypeIsValid) == 0x268U);
static_assert(offsetof(KuserSharedData, reserved0) == 0x269U);
static_assert(offsetof(KuserSharedData, nativeProcessorArchitecture) == 0x26AU);
static_assert(offsetof(KuserSharedData, ntMajorVersion) == 0x26CU);
static_assert(offsetof(KuserSharedData, ntMinorVersion) == 0x270U);
static_assert(offsetof(KuserSharedData, processorFeatures) == 0x274U);
static_assert(offsetof(KuserSharedData, reserved1) == 0x2B4U);
static_assert(offsetof(KuserSharedData, reserved3) == 0x2B8U);
static_assert(offsetof(KuserSharedData, timeSlip) == 0x2BCU);
static_assert(offsetof(KuserSharedData, alternativeArchitecture) == 0x2C0U);
static_assert(offsetof(KuserSharedData, bootId) == 0x2C4U);
static_assert(offsetof(KuserSharedData, systemExpirationDate) == 0x2C8U);
static_assert(offsetof(KuserSharedData, suiteMask) == 0x2D0U);
static_assert(offsetof(KuserSharedData, kdDebuggerEnabled) == 0x2D4U);
static_assert(offsetof(KuserSharedData, mitigationPolicies) == 0x2D5U);
static_assert(offsetof(KuserSharedData, cyclesPerYield) == 0x2D6U);
static_assert(offsetof(KuserSharedData, activeConsoleId) == 0x2D8U);
static_assert(offsetof(KuserSharedData, dismountCount) == 0x2DCU);
static_assert(offsetof(KuserSharedData, comPlusPackage) == 0x2E0U);
static_assert(offsetof(KuserSharedData, lastSystemRITEventTickCount) == 0x2E4U);
static_assert(offsetof(KuserSharedData, numberOfPhysicalPages) == 0x2E8U);
static_assert(offsetof(KuserSharedData, safeBootMode) == 0x2ECU);
static_assert(offsetof(KuserSharedData, virtualizationFlags) == 0x2EDU);
static_assert(offsetof(KuserSharedData, reserved12) == 0x2EEU);
static_assert(offsetof(KuserSharedData, sharedDataFlags) == 0x2F0U);
static_assert(offsetof(KuserSharedData, dataFlagsPad) == 0x2F4U);
static_assert(offsetof(KuserSharedData, testRetInstruction) == 0x2F8U);
static_assert(offsetof(KuserSharedData, qpcFrequency) == 0x300U);
static_assert(offsetof(KuserSharedData, systemCall) == 0x308U);
static_assert(offsetof(KuserSharedData, reserved2) == 0x30CU);
static_assert(offsetof(KuserSharedData, fullNumberOfPhysicalPages) == 0x310U);
static_assert(offsetof(KuserSharedData, systemCallPad) == 0x318U);
static_assert(offsetof(KuserSharedData, tickCount) == 0x320U);
static_assert(offsetof(KuserSharedData, tickCountPad) == 0x32CU);
static_assert(offsetof(KuserSharedData, cookie) == 0x330U);
static_assert(offsetof(KuserSharedData, cookiePad) == 0x334U);
static_assert(offsetof(KuserSharedData, consoleSessionForegroundProcessId) == 0x338U);
static_assert(offsetof(KuserSharedData, timeUpdateLock) == 0x340U);
static_assert(offsetof(KuserSharedData, baselineSystemTimeQpc) == 0x348U);
static_assert(offsetof(KuserSharedData, baselineInterruptTimeQpc) == 0x350U);
static_assert(offsetof(KuserSharedData, qpcSystemTimeIncrement) == 0x358U);
static_assert(offsetof(KuserSharedData, qpcInterruptTimeIncrement) == 0x360U);
static_assert(offsetof(KuserSharedData, qpcSystemTimeIncrementShift) == 0x368U);
static_assert(offsetof(KuserSharedData, qpcInterruptTimeIncrementShift) == 0x369U);
static_assert(offsetof(KuserSharedData, unparkedProcessorCount) == 0x36AU);
static_assert(offsetof(KuserSharedData, enclaveFeatureMask) == 0x36CU);
static_assert(offsetof(KuserSharedData, telemetryCoverageRound) == 0x37CU);
static_assert(offsetof(KuserSharedData, userModeGlobalLogger) == 0x380U);
static_assert(offsetof(KuserSharedData, imageFileExecutionOptions) == 0x3A0U);
static_assert(offsetof(KuserSharedData, langGenerationCount) == 0x3A4U);
static_assert(offsetof(KuserSharedData, reserved4) == 0x3A8U);
static_assert(offsetof(KuserSharedData, interruptTimeBias) == 0x3B0U);
static_assert(offsetof(KuserSharedData, qpcBias) == 0x3B8U);
static_assert(offsetof(KuserSharedData, activeProcessorCount) == 0x3C0U);
static_assert(offsetof(KuserSharedData, activeGroupCount) == 0x3C4U);
static_assert(offsetof(KuserSharedData, reserved9) == 0x3C5U);
static_assert(offsetof(KuserSharedData, qpcData) == 0x3C6U);
static_assert(offsetof(KuserSharedData, timeZoneBiasEffectiveStart) == 0x3C8U);
static_assert(offsetof(KuserSharedData, timeZoneBiasEffectiveEnd) == 0x3D0U);
static_assert(offsetof(KuserSharedData, xState) == 0x3D8U);
static_assert(offsetof(KuserSharedData, featureConfigurationChangeStamp) == 0x720U);
static_assert(offsetof(KuserSharedData, spare) == 0x72CU);
static_assert(offsetof(KuserSharedData, userPointerAuthMask) == 0x730U);
static_assert(offsetof(KuserSharedData, reserved10) == 0x738U);

#else
// Opaque forward declarations for non-64-bit targets (32-bit layouts differ and are not 26340 x64 native).
struct NtTib;
struct PebLdrData;
struct LdrDataTableEntry;
struct RtlUserProcessParameters;
struct Peb;
struct Teb;
struct KuserSharedData;
#endif
} // namespace CbNt::Native
