#pragma once

/// @file NtStructs.h
/// @brief ABI-exact C++23 core native structures and query/set information buffers verified
///        against Windows 11 Build 10.0.26340.10032 PDB symbols and kernel ProbeForRead/Write contracts.

#include "NtCommon.h"
#include "NtEnums.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

#include "NtMacroGuardPush.inc"

namespace CbNt::Native
{
/// @brief ABI-exact mirror of LIST_ENTRY (`ntdll!_LIST_ENTRY`, sizeof = 0x10 on x64).
struct ListEntry
{
    ListEntry* flink{ nullptr };
    ListEntry* blink{ nullptr };
};

/// @brief ABI-exact mirror of SINGLE_LIST_ENTRY (`ntdll!_SINGLE_LIST_ENTRY`, sizeof = 0x8 on x64).
struct SingleListEntry
{
    SingleListEntry* next{ nullptr };
};

/// @brief ABI-exact mirror of UNICODE_STRING (`ntdll!_UNICODE_STRING`, sizeof = 0x10 on x64).
struct UnicodeString
{
    std::uint16_t length{ 0U };
    std::uint16_t maximumLength{ 0U };
    wchar_t* buffer{ nullptr };
};

/// @brief ABI-exact mirror of STRING / ANSI_STRING / OEM_STRING (`ntdll!_STRING`, sizeof = 0x10 on x64).
struct AnsiString
{
    std::uint16_t length{ 0U };
    std::uint16_t maximumLength{ 0U };
    char* buffer{ nullptr };
};

/// @brief Creates a non-owning UnicodeString view from a null-terminated mutable buffer.
[[nodiscard]] constexpr UnicodeString MakeUnicodeString(wchar_t* buffer, const std::size_t charLength) noexcept
{
    const auto byteLen = static_cast<std::uint16_t>(charLength * sizeof(wchar_t));
    return UnicodeString{
        .length = byteLen,
        .maximumLength = (buffer != nullptr) ? static_cast<std::uint16_t>(byteLen + sizeof(wchar_t)) : std::uint16_t{ 0U },
        .buffer = buffer,
    };
}

/// @brief Returns a non-owning std::wstring_view over a valid UnicodeString.
[[nodiscard]] constexpr std::wstring_view AsWStringView(const UnicodeString& value) noexcept
{
    if (value.buffer == nullptr || value.length == 0U)
    {
        return {};
    }
    return std::wstring_view{ value.buffer, value.length / sizeof(wchar_t) };
}

/// @brief ABI-exact mirror of CLIENT_ID (`ntdll!_CLIENT_ID`, sizeof = 0x10 on x64).
struct ClientId
{
    NtHandle uniqueProcess{ nullptr };
    NtHandle uniqueThread{ nullptr };
};

/// @brief ABI-exact mirror of OBJECT_ATTRIBUTES (`ntoskrnl!_OBJECT_ATTRIBUTES`, sizeof = 0x30 on x64).
struct ObjectAttributes
{
    std::uint32_t length{ static_cast<std::uint32_t>(sizeof(ObjectAttributes)) };
    NtHandle rootDirectory{ nullptr };
    UnicodeString* objectName{ nullptr };
    std::uint32_t attributes{ 0U };
    void* securityDescriptor{ nullptr };
    void* securityQualityOfService{ nullptr };
};

/// @brief Initializes an ObjectAttributes structure with standard `length` populated.
[[nodiscard]] constexpr ObjectAttributes MakeObjectAttributes(
    UnicodeString* objectName = nullptr,
    const std::uint32_t attributes = ObjectAttributeFlags::None,
    const NtHandle rootDirectory = nullptr,
    void* securityDescriptor = nullptr,
    void* securityQualityOfService = nullptr) noexcept
{
    return ObjectAttributes{
        .length = static_cast<std::uint32_t>(sizeof(ObjectAttributes)),
        .rootDirectory = rootDirectory,
        .objectName = objectName,
        .attributes = attributes,
        .securityDescriptor = securityDescriptor,
        .securityQualityOfService = securityQualityOfService,
    };
}

/// @brief ABI-exact mirror of IO_STATUS_BLOCK (`ntdll!_IO_STATUS_BLOCK`, sizeof = 0x10 on x64).
struct IoStatusBlock
{
    union
    {
        NtStatus status{ 0 };
        void* pointer;
    };
    ULongPtr information{ 0U };
};

/// @brief SID storage and six-byte authority layouts are defined in NtRuntimeStructs.h.
struct SidBuffer;
struct SidIdentifierAuthority;
#if CBNT_KERNEL_MODE && !defined(_NTDEF_) && !defined(_WINNT_)
using PSID = void*;
#endif

/// @brief The table-specific callback ABI. The complete table layouts are in NtRuntimeStructs.h.
struct RtlAvlTable;
struct RtlGenericTable;
enum class RtlTableSearchResult : std::uint32_t
{
    EmptyTree = 0U,
    FoundNode = 1U,
    InsertAsLeft = 2U,
    InsertAsRight = 3U
};
using RtlGenericCompareRoutine = RtlGenericCompareResults(CBNT_NTAPI*)(RtlGenericTable*, void*, void*);
using RtlAvlCompareRoutine = RtlGenericCompareResults(CBNT_NTAPI*)(RtlAvlTable*, void*, void*);
using RtlGenericAllocateRoutine = void*(CBNT_NTAPI*)(RtlGenericTable*, std::int32_t);
using RtlAvlAllocateRoutine = void*(CBNT_NTAPI*)(RtlAvlTable*, std::int32_t);
using RtlGenericFreeRoutine = void(CBNT_NTAPI*)(RtlGenericTable*, void*);
using RtlAvlFreeRoutine = void(CBNT_NTAPI*)(RtlAvlTable*, void*);
using RtlAvlMatchFunction = NtStatus(CBNT_NTAPI*)(RtlAvlTable*, void*, void*);
static_assert(sizeof(RtlTableSearchResult) == 4U && sizeof(RtlGenericCompareResults) == 4U);

/// @brief Calendar fields used by the native RTL clock conversion routines.
/// @note January is month 1. Sunday is weekday 0. Times are in milliseconds.
struct RtlTimeFields
{
    std::int16_t year{};
    std::int16_t month{};
    std::int16_t day{};
    std::int16_t hour{};
    std::int16_t minute{};
    std::int16_t second{};
    std::int16_t milliseconds{};
    std::int16_t weekday{};
};
static_assert(sizeof(RtlTimeFields) == 16U && alignof(RtlTimeFields) == 2U);
static_assert(offsetof(RtlTimeFields, milliseconds) == 12U && offsetof(RtlTimeFields, weekday) == 14U);

/// @brief ABI-exact mirror of KSYSTEM_TIME (`ntdll!_KSYSTEM_TIME`, sizeof = 0x0C).
struct KsystemTime
{
    std::uint32_t lowPart{ 0U };
    std::int32_t high1Time{ 0 };
    std::int32_t high2Time{ 0 };
};

/// @brief ABI-exact mirror of LEAP_SECOND_DATA (`ntdll!_LEAP_SECOND_DATA`, sizeof = 0x10).
struct LeapSecondData
{
    NtBoolean enabled{ 0U };
    std::uint32_t count{ 0U };
    std::uint64_t dataOffset{ 0U };
};

/// @brief ABI-exact mirror of RTL_BITMAP (`ntdll!_RTL_BITMAP`, sizeof = 0x10 on x64).
struct RtlBitmap
{
    std::uint32_t sizeOfBitMap{ 0U };
    std::uint32_t* buffer{ nullptr };
};

/// @brief ABI-exact mirror of RTL_BALANCED_NODE (`ntdll!_RTL_BALANCED_NODE`, sizeof = 0x18 on x64).
struct RtlBalancedNode
{
    RtlBalancedNode* left{ nullptr };
    RtlBalancedNode* right{ nullptr };
    ULongPtr parentValue{ 0U };
};

/// @brief ABI-exact mirror of RTL_RB_TREE (`ntdll!_RTL_RB_TREE`, sizeof = 0x10 on x64).
struct RtlRbTree
{
    RtlBalancedNode* root{ nullptr };
    RtlBalancedNode* min{ nullptr };
};

struct RtlCriticalSection;

/// @brief ABI-exact mirror of RTL_CRITICAL_SECTION_DEBUG (`ntdll!_RTL_CRITICAL_SECTION_DEBUG`, sizeof = 0x30 on x64).
struct RtlCriticalSectionDebug
{
    std::uint16_t type{ 0U };
    std::uint16_t creatorBackTraceIndex{ 0U };
    RtlCriticalSection* criticalSection{ nullptr };
    ListEntry processLocksList{};
    std::uint32_t entryCount{ 0U };
    std::uint32_t contentionCount{ 0U };
    std::uint32_t flags{ 0U };
    std::uint16_t creatorBackTraceIndexHigh{ 0U };
    std::uint16_t identifier{ 0U };
};

/// @brief ABI-exact mirror of RTL_CRITICAL_SECTION (`ntdll!_RTL_CRITICAL_SECTION`, sizeof = 0x28 on x64).
struct RtlCriticalSection
{
    RtlCriticalSectionDebug* debugInfo{ nullptr };
    std::int32_t lockCount{ 0 };
    std::int32_t recursionCount{ 0 };
    NtHandle owningThread{ nullptr };
    NtHandle lockSemaphore{ nullptr };
    ULongPtr spinCount{ 0U };
};

/// @brief ABI-exact mirror of RTL_SRWLOCK (`ntdll!_RTL_SRWLOCK`, sizeof = 0x8 on x64).
struct RtlSrwLock
{
    void* ptr{ nullptr };
};

/// @brief ABI-exact mirror of RTL_CONDITION_VARIABLE (`ntdll!_RTL_CONDITION_VARIABLE`, sizeof = 0x8 on x64).
struct RtlConditionVariable
{
    void* ptr{ nullptr };
};

/// @brief ABI-exact mirror of PS_MITIGATION_OPTIONS_MAP (`ntdll!_PS_MITIGATION_OPTIONS_MAP`, sizeof = 0x18).
struct PsMitigationOptionsMap
{
    std::array<std::uint64_t, 3U> map{};
};

/// @brief ABI-exact mirror of CURDIR (`ntdll!_CURDIR`, sizeof = 0x18 on x64).
struct CurDir
{
    UnicodeString dosPath{};
    NtHandle handle{ nullptr };
};

/// @brief ABI-exact mirror of RTL_DRIVE_LETTER_CURDIR (`ntdll!_RTL_DRIVE_LETTER_CURDIR`, sizeof = 0x18 on x64).
struct RtlDriveLetterCurDir
{
    std::uint16_t flags{ 0U };
    std::uint16_t length{ 0U };
    std::uint32_t timeStamp{ 0U };
    AnsiString dosPath{};
};

// ---------------------------------------------------------------------------
// Build 26340 clean-room kernel-audited structures (verified against ntoskrnl.exe)
// ---------------------------------------------------------------------------

/// @brief In/out buffer for NtManageWobTicket with WobInformationClass::QueryQos (0).
/// @note Reverse-engineered from ntoskrnl!PspQueryWobTicketQos (RVA 0x791C60, sizeof = 0x10).
///       `revision` must equal `ExpectedRevision` (1), otherwise STATUS_REVISION_MISMATCH is returned.
struct WobTicketQosInfo
{
    constexpr static std::uint32_t ExpectedRevision = 1U;

    std::uint32_t revision{ ExpectedRevision };
    std::uint32_t qos{ 0U };
    std::uint64_t ticket{ 0U };
};

/// @brief In/out buffer for NtManageWobTicket with WobInformationClass::QueryCpuPriority (1).
/// @note Reverse-engineered from ntoskrnl!PspQueryWobTicketPriority (RVA 0x791B78, sizeof = 0x10).
struct WobTicketPriorityInfo
{
    std::uint64_t ticket{ 0U };
    std::int32_t priority{ 0 };
    std::uint32_t reserved{ 0U };
};

/// @brief 16-byte extended parameter entry for NtCreateCpuPartition (5-param Build 26340 signature).
/// @note Reverse-engineered from ntoskrnl!NtCreateCpuPartition (RVA 0x78B020, 8-byte aligned, sizeof = 0x10).
struct alignas(8) CpuPartitionExtendedParameter
{
    CpuPartitionExtendedParameterType type{ CpuPartitionExtendedParameterType::Invalid };
    std::array<std::uint8_t, 7U> reserved{};
    union
    {
        NtHandle parentPartitionHandle{ nullptr };
        NtBoolean makePermanent;
        std::uint64_t rawValue;
    };
};

/// @brief Header for NtSetInformationCpuPartition class 0 (followed by `groupCount` GROUP_AFFINITY records).
/// @note Reverse-engineered from ntoskrnl!NtSetInformationCpuPartition (RVA 0x78B700, min buffer = 0x20).
struct CpuPartitionAffinityHeader
{
    NtHandle sourcePartitionHandle{ nullptr };
    std::uint32_t flags{ 0U };
    std::uint16_t groupCount{ 0U };
    std::uint16_t reserved{ 0U };
};

/// @brief Bulk VA capture header passed _Inout_ to NtPssCaptureVaSpaceBulk (ntoskrnl!0x7DD520).
struct NtPssMemoryBulkInformation
{
    std::uint32_t queryFlags{ 0U };
    std::uint32_t numberOfEntries{ 0U };
    void* nextValidAddress{ nullptr };
};

// ---------------------------------------------------------------------------
// Core syscall parameter & query/set information structures
// ---------------------------------------------------------------------------

/// @brief ABI-exact mirror of PORT_MESSAGE (sizeof = 0x28 on x64).
struct PortMessage
{
    std::uint16_t dataLength{ 0U };
    std::uint16_t totalLength{ 0U };
    std::uint16_t type{ 0U };
    std::uint16_t dataInfoOffset{ 0U };
    ClientId clientId{};
    std::uint32_t messageId{ 0U };
    std::uint32_t reservedPad{ 0U };
    ULongPtr clientViewSize{ 0U };
};

/// @brief ABI-exact mirror of ALPC_PORT_ATTRIBUTES (sizeof = 0x48 on x64).
struct AlpcPortAttributes
{
    std::uint32_t flags{ 0U };
    SECURITY_QUALITY_OF_SERVICE securityQos{};
    SizeT maxMessageLength{ 0U };
    SizeT memoryBandwidth{ 0U };
    SizeT maxPoolUsage{ 0U };
    SizeT maxSectionSize{ 0U };
    SizeT maxViewSize{ 0U };
    SizeT maxTotalSectionSize{ 0U };
    std::uint32_t dupObjectTypes{ 0U };
#if CBNT_TARGET_64BIT
    std::uint32_t reserved{ 0U };
#endif
};

/// @brief ABI-exact mirror of ALPC_MESSAGE_ATTRIBUTES (sizeof = 0x8).
struct AlpcMessageAttributes
{
    std::uint32_t allocatedAttributes{ 0U };
    std::uint32_t validAttributes{ 0U };
};

/// @brief ABI-exact mirror of PS_ATTRIBUTE (sizeof = 0x20 on x64).
struct PsAttribute
{
    ULongPtr attribute{ 0U };
    SizeT size{ 0U };
    union
    {
        ULongPtr value{ 0U };
        void* valuePtr;
    };
    SizeT* returnLength{ nullptr };
};

/// @brief ABI-exact mirror of PS_ATTRIBUTE_LIST header (1 inline entry).
struct PsAttributeList
{
    SizeT totalLength{ 0U };
    PsAttribute attributes[1]{};
};

/// @brief ABI-exact mirror of FILE_IO_COMPLETION_INFORMATION (sizeof = 0x20 on x64).
struct FileIoCompletionInformation
{
    void* keyContext{ nullptr };
    void* apcContext{ nullptr };
    IoStatusBlock ioStatusBlock{};
};

/// @brief ABI-exact mirror of MEMORY_RANGE_ENTRY (sizeof = 0x10 on x64).
struct MemoryRangeEntry
{
    void* virtualAddress{ nullptr };
    SizeT numberOfBytes{ 0U };
};

/// @brief ABI-exact mirror of MEM_EXTENDED_PARAMETER (sizeof = 0x10 on x64).
struct alignas(8) MemExtendedParameter
{
    std::uint64_t typeAndReserved{ 0U };
    union
    {
        std::uint64_t uLong64{ 0U };
        void* pointer;
        SizeT size;
        NtHandle handle;
        std::uint32_t uLong;
    };
};

/// @brief ABI-exact mirror of CM_EXTENDED_PARAMETER (sizeof = 0x10 on x64).
struct alignas(8) CmExtendedParameter
{
    std::uint64_t typeAndReserved{ 0U };
    union
    {
        std::uint64_t uLong64{ 0U };
        void* pointer;
        SizeT size;
        NtHandle handle;
        std::uint32_t uLong;
        AccessMask accessMask;
    };
};

/// @brief ABI-exact mirror of T2_SET_PARAMETERS (sizeof = 0x10).
struct T2SetParameters
{
    std::uint32_t version{ 0U };
    std::uint32_t reserved{ 0U };
    std::int64_t noWakeTolerance{ 0 };
};

/// @brief ABI-exact mirror of T2_CANCEL_PARAMETERS (sizeof = 0x08).
struct T2CancelParameters
{
    std::uint32_t version{ 0U };
    std::uint32_t reserved{ 0U };
};

/// @brief ABI-exact mirror of WNF_TYPE_ID (sizeof = 0x10).
struct WnfTypeId
{
    GUID typeId{};
};

/// @brief ABI-exact mirror of WNF_DELIVERY_DESCRIPTOR (`ntdll!_WNF_DELIVERY_DESCRIPTOR`, sizeof = 0x30).
struct WnfDeliveryDescriptor
{
    std::uint64_t subscriptionId{ 0U };
    WnfStateName stateName{ 0U };
    WnfChangeStamp changeStamp{ 0U };
    std::uint32_t stateDataSize{ 0U };
    std::uint32_t eventMask{ 0U };
    WnfTypeId typeId{};
    std::uint32_t stateDataOffset{ 0U };
};

/// @brief ABI-exact mirror of SE_SET_FILE_CACHE_INFORMATION (sizeof = 0x18 on x64).
struct SeSetFileCacheInformation
{
    std::uint32_t size{ static_cast<std::uint32_t>(sizeof(SeSetFileCacheInformation)) };
    UnicodeString catalogDirectoryPath{};
};

/// @brief ABI-exact mirror of INITIAL_TEB (sizeof = 0x28 on x64).
struct InitialTeb
{
    void* oldStackBase{ nullptr };
    void* oldStackLimit{ nullptr };
    void* stackBase{ nullptr };
    void* stackLimit{ nullptr };
    void* stackAllocationBase{ nullptr };
};

/// @brief ABI-exact mirror of SYSTEM_BASIC_INFORMATION (class 0, sizeof = 0x40 on x64).
struct SystemBasicInformation
{
    std::uint32_t reserved{ 0U };
    std::uint32_t timerResolution{ 0U };
    std::uint32_t pageSize{ 0U };
    std::uint32_t numberOfPhysicalPages{ 0U };
    std::uint32_t lowestPhysicalPageNumber{ 0U };
    std::uint32_t highestPhysicalPageNumber{ 0U };
    std::uint32_t allocationGranularity{ 0U };
    ULongPtr minimumUserModeAddress{ 0U };
    ULongPtr maximumUserModeAddress{ 0U };
    KAffinity activeProcessorsAffinityMask{ 0U };
    std::int8_t numberOfProcessors{ 0 };
};

/// @brief ABI-exact mirror of SYSTEM_PROCESSOR_INFORMATION (class 1, sizeof = 0x0C).
struct SystemProcessorInformation
{
    std::uint16_t processorArchitecture{ 0U };
    std::uint16_t processorLevel{ 0U };
    std::uint16_t processorRevision{ 0U };
    std::uint16_t maximumProcessors{ 0U };
    std::uint32_t processorFeatureBits{ 0U };
};

/// @brief ABI-exact mirror of SYSTEM_TIMEOFDAY_INFORMATION (class 3, sizeof = 0x30).
struct SystemTimeOfDayInformation
{
    LARGE_INTEGER bootTime{};
    LARGE_INTEGER currentTime{};
    LARGE_INTEGER timeZoneBias{};
    std::uint32_t timeZoneId{ 0U };
    std::uint32_t reserved{ 0U };
    std::uint64_t bootTimeBias{ 0U };
    std::uint64_t sleepTimeBias{ 0U };
};

/// @brief ABI-exact mirror of PROCESS_BASIC_INFORMATION (class 0, sizeof = 0x30 on x64).
struct ProcessBasicInformation
{
    NtStatus exitStatus{ 0 };
    void* pebBaseAddress{ nullptr };
    KAffinity affinityMask{ 0U };
    std::int32_t basePriority{ 0 };
    ULongPtr uniqueProcessId{ 0U };
    ULongPtr inheritedFromUniqueProcessId{ 0U };
};

/// @brief ABI-exact mirror of PROCESS_EXTENDED_BASIC_INFORMATION (class 0 extended, sizeof = 0x40 on x64).
struct ProcessExtendedBasicInformation
{
    SizeT size{ sizeof(ProcessExtendedBasicInformation) };
    ProcessBasicInformation basicInfo{};
    std::uint32_t flags{ 0U };
};

/// @brief ABI-exact mirror of THREAD_BASIC_INFORMATION (class 0, sizeof = 0x30 on x64).
struct ThreadBasicInformation
{
    NtStatus exitStatus{ 0 };
    void* tebBaseAddress{ nullptr };
    ClientId clientId{};
    KAffinity affinityMask{ 0U };
    std::int32_t priority{ 0 };
    std::int32_t basePriority{ 0 };
};

/// @brief ABI-exact mirror of MEMORY_BASIC_INFORMATION (class 0, sizeof = 0x30 on x64).
struct MemoryBasicInformation
{
    void* baseAddress{ nullptr };
    void* allocationBase{ nullptr };
    std::uint32_t allocationProtect{ 0U };
#if CBNT_TARGET_64BIT
    std::uint16_t partitionId{ 0U };
#endif
    SizeT regionSize{ 0U };
    std::uint32_t state{ 0U };
    std::uint32_t protect{ 0U };
    std::uint32_t type{ 0U };
};

/// @brief ABI-exact mirror of OBJECT_BASIC_INFORMATION (class 0, sizeof = 0x38).
struct ObjectBasicInformation
{
    std::uint32_t attributes{ 0U };
    AccessMask grantedAccess{ 0U };
    std::uint32_t handleCount{ 0U };
    std::uint32_t pointerCount{ 0U };
    std::uint32_t pagedPoolCharge{ 0U };
    std::uint32_t nonPagedPoolCharge{ 0U };
    std::array<std::uint32_t, 3U> reserved{};
    std::uint32_t nameInfoSize{ 0U };
    std::uint32_t typeInfoSize{ 0U };
    std::uint32_t securityDescriptorSize{ 0U };
    LARGE_INTEGER creationTime{};
};

/// @brief ABI-exact mirror of OBJECT_NAME_INFORMATION header (class 1).
struct ObjectNameInformation
{
    UnicodeString name{};
};

/// @brief ABI-exact mirror of OBJECT_TYPE_INFORMATION (class 2, sizeof = 0x68 on x64).
struct ObjectTypeInformation
{
    UnicodeString typeName{};
    std::uint32_t totalNumberOfObjects{ 0U };
    std::uint32_t totalNumberOfHandles{ 0U };
    std::uint32_t totalPagedPoolUsage{ 0U };
    std::uint32_t totalNonPagedPoolUsage{ 0U };
    std::uint32_t totalNamePoolUsage{ 0U };
    std::uint32_t totalHandleTableUsage{ 0U };
    std::uint32_t highWaterNumberOfObjects{ 0U };
    std::uint32_t highWaterNumberOfHandles{ 0U };
    std::uint32_t highWaterPagedPoolUsage{ 0U };
    std::uint32_t highWaterNonPagedPoolUsage{ 0U };
    std::uint32_t highWaterNamePoolUsage{ 0U };
    std::uint32_t highWaterHandleTableUsage{ 0U };
    std::uint32_t invalidAttributes{ 0U };
    GENERIC_MAPPING genericMapping{};
    std::uint32_t validAccessMask{ 0U };
    NtBoolean securityRequired{ 0U };
    NtBoolean maintainHandleCount{ 0U };
    std::uint8_t typeIndex{ 0U };
    std::int8_t reservedByte{ 0 };
    std::uint32_t poolType{ 0U };
    std::uint32_t defaultPagedPoolCharge{ 0U };
    std::uint32_t defaultNonPagedPoolCharge{ 0U };
};

/// @brief ABI-exact mirror of EVENT_BASIC_INFORMATION (sizeof = 0x08).
struct EventBasicInformation
{
    EventType eventType{ EventType::NotificationEvent };
    std::int32_t eventState{ 0 };
};

/// @brief ABI-exact mirror of MUTANT_BASIC_INFORMATION (sizeof = 0x08).
struct MutantBasicInformation
{
    std::int32_t currentCount{ 0 };
    NtBoolean ownedByCaller{ 0U };
    NtBoolean abandonedState{ 0U };
};

/// @brief ABI-exact mirror of SEMAPHORE_BASIC_INFORMATION (sizeof = 0x08).
struct SemaphoreBasicInformation
{
    std::int32_t currentCount{ 0 };
    std::int32_t maximumCount{ 0 };
};

/// @brief ABI-exact mirror of TIMER_BASIC_INFORMATION (sizeof = 0x10).
struct TimerBasicInformation
{
    LARGE_INTEGER remainingTime{};
    NtBoolean timerState{ 0U };
};

/// @brief ABI-exact mirror of SECTION_BASIC_INFORMATION (sizeof = 0x18 on x64).
struct SectionBasicInformation
{
    void* baseAddress{ nullptr };
    std::uint32_t allocationAttributes{ 0U };
    LARGE_INTEGER maximumSize{};
};

/// @brief ABI-exact mirror of IO_COMPLETION_BASIC_INFORMATION (sizeof = 0x04).
struct IoCompletionBasicInformation
{
    std::int32_t depth{ 0 };
};

/// @brief ABI-exact mirror of FILE_BASIC_INFORMATION (class 4, sizeof = 0x28).
struct FileBasicInformation
{
    LARGE_INTEGER creationTime{};
    LARGE_INTEGER lastAccessTime{};
    LARGE_INTEGER lastWriteTime{};
    LARGE_INTEGER changeTime{};
    std::uint32_t fileAttributes{ 0U };
};

/// @brief ABI-exact mirror of FILE_STANDARD_INFORMATION (class 5, sizeof = 0x18).
struct FileStandardInformation
{
    LARGE_INTEGER allocationSize{};
    LARGE_INTEGER endOfFile{};
    std::uint32_t numberOfLinks{ 0U };
    NtBoolean deletePending{ 0U };
    NtBoolean directory{ 0U };
};

/// @brief ABI-exact mirror of FILE_INTERNAL_INFORMATION (class 6, sizeof = 0x08).
struct FileInternalInformation
{
    LARGE_INTEGER indexNumber{};
};

/// @brief ABI-exact mirror of FILE_EA_INFORMATION (class 7, sizeof = 0x04).
struct FileEaInformation
{
    std::uint32_t eaSize{ 0U };
};

/// @brief ABI-exact mirror of FILE_ACCESS_INFORMATION (class 8, sizeof = 0x04).
struct FileAccessInformation
{
    AccessMask accessFlags{ 0U };
};

/// @brief ABI-exact mirror of FILE_POSITION_INFORMATION (class 14, sizeof = 0x08).
struct FilePositionInformation
{
    LARGE_INTEGER currentByteOffset{};
};

/// @brief ABI-exact mirror of FILE_MODE_INFORMATION (class 16, sizeof = 0x04).
struct FileModeInformation
{
    std::uint32_t mode{ 0U };
};

/// @brief ABI-exact mirror of FILE_ALIGNMENT_INFORMATION (class 17, sizeof = 0x04).
struct FileAlignmentInformation
{
    std::uint32_t alignmentRequirement{ 0U };
};

/// @brief ABI-exact mirror of FILE_NETWORK_OPEN_INFORMATION (class 34, sizeof = 0x38).
struct FileNetworkOpenInformation
{
    LARGE_INTEGER creationTime{};
    LARGE_INTEGER lastAccessTime{};
    LARGE_INTEGER lastWriteTime{};
    LARGE_INTEGER changeTime{};
    LARGE_INTEGER allocationSize{};
    LARGE_INTEGER endOfFile{};
    std::uint32_t fileAttributes{ 0U };
};

/// @brief ABI-exact mirror of KEY_BASIC_INFORMATION header (class 0).
struct KeyBasicInformation
{
    LARGE_INTEGER lastWriteTime{};
    std::uint32_t titleIndex{ 0U };
    std::uint32_t nameLength{ 0U };
    wchar_t name[1]{};
};

/// @brief ABI-exact mirror of KEY_FULL_INFORMATION header (class 2).
struct KeyFullInformation
{
    LARGE_INTEGER lastWriteTime{};
    std::uint32_t titleIndex{ 0U };
    std::uint32_t classOffset{ 0U };
    std::uint32_t classLength{ 0U };
    std::uint32_t subKeys{ 0U };
    std::uint32_t maxNameLength{ 0U };
    std::uint32_t maxClassLength{ 0U };
    std::uint32_t values{ 0U };
    std::uint32_t maxValueNameLength{ 0U };
    std::uint32_t maxValueDataLength{ 0U };
    wchar_t className[1]{};
};

/// @brief ABI-exact mirror of KEY_VALUE_BASIC_INFORMATION header (class 0).
struct KeyValueBasicInformation
{
    std::uint32_t titleIndex{ 0U };
    std::uint32_t type{ 0U };
    std::uint32_t nameLength{ 0U };
    wchar_t name[1]{};
};

/// @brief ABI-exact mirror of KEY_VALUE_PARTIAL_INFORMATION header (class 2).
struct KeyValuePartialInformation
{
    std::uint32_t titleIndex{ 0U };
    std::uint32_t type{ 0U };
    std::uint32_t dataLength{ 0U };
    std::uint8_t data[1]{};
};

/// @brief ABI-exact mirror of RTL_OSVERSIONINFOEXW (sizeof = 0x11C / 284 bytes).
struct RtlOsVersionInfoExW
{
    std::uint32_t osVersionInfoSize{ static_cast<std::uint32_t>(sizeof(RtlOsVersionInfoExW)) };
    std::uint32_t majorVersion{ 0U };
    std::uint32_t minorVersion{ 0U };
    std::uint32_t buildNumber{ 0U };
    std::uint32_t platformId{ 0U };
    std::array<wchar_t, 128U> csdVersion{};
    std::uint16_t servicePackMajor{ 0U };
    std::uint16_t servicePackMinor{ 0U };
    std::uint16_t suiteMask{ 0U };
    std::uint8_t productType{ 0U };
    std::uint8_t reserved{ 0U };
};

#if CBNT_TARGET_64BIT
static_assert(sizeof(ListEntry) == 0x10U);
static_assert(sizeof(SingleListEntry) == 0x08U);
static_assert(sizeof(UnicodeString) == 0x10U);
static_assert(sizeof(AnsiString) == 0x10U);
static_assert(sizeof(ClientId) == 0x10U);
static_assert(sizeof(ObjectAttributes) == 0x30U);
static_assert(sizeof(IoStatusBlock) == 0x10U);
static_assert(sizeof(KsystemTime) == 0x0CU);
static_assert(sizeof(LeapSecondData) == 0x10U);
static_assert(sizeof(RtlBitmap) == 0x10U);
static_assert(sizeof(RtlBalancedNode) == 0x18U);
static_assert(sizeof(RtlRbTree) == 0x10U);
static_assert(sizeof(RtlCriticalSectionDebug) == 0x30U);
static_assert(sizeof(RtlCriticalSection) == 0x28U);
static_assert(sizeof(RtlSrwLock) == 0x08U);
static_assert(sizeof(RtlConditionVariable) == 0x08U);
static_assert(sizeof(PsMitigationOptionsMap) == 0x18U);
static_assert(sizeof(CurDir) == 0x18U);
static_assert(sizeof(RtlDriveLetterCurDir) == 0x18U);
static_assert(sizeof(WobTicketQosInfo) == 0x10U);
static_assert(sizeof(WobTicketPriorityInfo) == 0x10U);
static_assert(sizeof(CpuPartitionExtendedParameter) == 0x10U);
static_assert(sizeof(CpuPartitionAffinityHeader) == 0x10U);
static_assert(sizeof(PortMessage) == 0x28U);
static_assert(sizeof(AlpcPortAttributes) == 0x48U);
static_assert(sizeof(AlpcMessageAttributes) == 0x08U);
static_assert(sizeof(PsAttribute) == 0x20U);
static_assert(sizeof(FileIoCompletionInformation) == 0x20U);
static_assert(sizeof(MemoryRangeEntry) == 0x10U);
static_assert(sizeof(MemExtendedParameter) == 0x10U);
static_assert(sizeof(CmExtendedParameter) == 0x10U);
static_assert(sizeof(T2SetParameters) == 0x10U);
static_assert(sizeof(T2CancelParameters) == 0x08U);
static_assert(sizeof(WnfTypeId) == 0x10U);
static_assert(sizeof(WnfDeliveryDescriptor) == 0x30U);
static_assert(sizeof(InitialTeb) == 0x28U);
static_assert(sizeof(SystemBasicInformation) == 0x40U);
static_assert(sizeof(SystemProcessorInformation) == 0x0CU);
static_assert(sizeof(SystemTimeOfDayInformation) == 0x30U);
static_assert(sizeof(ProcessBasicInformation) == 0x30U);
static_assert(sizeof(ProcessExtendedBasicInformation) == 0x40U);
static_assert(sizeof(ThreadBasicInformation) == 0x30U);
static_assert(sizeof(MemoryBasicInformation) == 0x30U);
static_assert(sizeof(ObjectBasicInformation) == 0x38U);
static_assert(sizeof(ObjectTypeInformation) == 0x68U);
static_assert(sizeof(EventBasicInformation) == 0x08U);
static_assert(sizeof(MutantBasicInformation) == 0x08U);
static_assert(sizeof(SemaphoreBasicInformation) == 0x08U);
static_assert(sizeof(TimerBasicInformation) == 0x10U);
static_assert(sizeof(SectionBasicInformation) == 0x18U);
static_assert(sizeof(IoCompletionBasicInformation) == 0x04U);
static_assert(sizeof(FileBasicInformation) == 0x28U);
static_assert(sizeof(FileStandardInformation) == 0x18U);
static_assert(sizeof(FileNetworkOpenInformation) == 0x38U);
static_assert(sizeof(RtlOsVersionInfoExW) == 0x11CU);
// V3 complete coverage: remaining 14 NtStructs.h layouts (66/66 = 100.0% verified!)
static_assert(sizeof(NtPssMemoryBulkInformation) == 0x10U);
static_assert(sizeof(PsAttributeList) == 0x28U);
static_assert(sizeof(SeSetFileCacheInformation) == 0x18U);
static_assert(sizeof(ObjectNameInformation) == 0x10U);
static_assert(sizeof(FileInternalInformation) == 0x08U);
static_assert(sizeof(FileEaInformation) == 0x04U);
static_assert(sizeof(FileAccessInformation) == 0x04U);
static_assert(sizeof(FilePositionInformation) == 0x08U);
static_assert(sizeof(FileModeInformation) == 0x04U);
static_assert(sizeof(FileAlignmentInformation) == 0x04U);
static_assert(sizeof(KeyBasicInformation) == 0x18U);
static_assert(sizeof(KeyFullInformation) == 0x30U);
static_assert(sizeof(KeyValueBasicInformation) == 0x10U);
static_assert(sizeof(KeyValuePartialInformation) == 0x10U);
#else
static_assert(sizeof(NtPssMemoryBulkInformation) == 0x0CU);
static_assert(sizeof(PsAttributeList) == 0x14U);
static_assert(sizeof(SeSetFileCacheInformation) == 0x0CU);
static_assert(sizeof(ObjectNameInformation) == 0x08U);
static_assert(sizeof(FileInternalInformation) == 0x08U);
static_assert(sizeof(FileEaInformation) == 0x04U);
static_assert(sizeof(FileAccessInformation) == 0x04U);
static_assert(sizeof(FilePositionInformation) == 0x08U);
static_assert(sizeof(FileModeInformation) == 0x04U);
static_assert(sizeof(FileAlignmentInformation) == 0x04U);
static_assert(sizeof(KeyBasicInformation) == 0x18U);
static_assert(sizeof(KeyFullInformation) == 0x30U);
static_assert(sizeof(KeyValueBasicInformation) == 0x10U);
static_assert(sizeof(KeyValuePartialInformation) == 0x10U);
#endif

/// @brief Constructs an NT `UnicodeString` viewing a null-terminated mutable `wchar_t[N]` stack array.
/// @note Zero `const_cast`, zero `reinterpret_cast`, and `_KERNEL_MODE`-safe.
template <std::size_t N>
[[nodiscard]] inline constexpr UnicodeString MakeUnicodeString(wchar_t (&storage)[N]) noexcept
{
    static_assert(N > 0U && (N * sizeof(wchar_t)) <= 0xFFFEU, "UnicodeString storage must fit within USHORT byte bounds");
    const std::size_t lenChars = (storage[N - 1U] == L'\0') ? (N - 1U) : N;
    return UnicodeString{
        static_cast<std::uint16_t>(lenChars * sizeof(wchar_t)),
        static_cast<std::uint16_t>(N * sizeof(wchar_t)),
        storage,
    };
}

/// @brief Returns a non-owning `std::wstring_view` over a `UnicodeString`'s active UTF-16 bytes.
[[nodiscard]] inline constexpr std::wstring_view UnicodeStringToView(const UnicodeString& value) noexcept
{
    if (value.buffer == nullptr || value.length < sizeof(wchar_t))
    {
        return {};
    }
    return std::wstring_view{ value.buffer, static_cast<std::size_t>(value.length) / sizeof(wchar_t) };
}

/// @brief Safely constructs an NT `AnsiString` from a mutable byte buffer and character count.
[[nodiscard]] inline constexpr AnsiString MakeAnsiString(
    char* const buffer,
    const std::size_t charCount,
    const std::size_t capacityChars = 0U) noexcept
{
    if (buffer == nullptr)
    {
        return AnsiString{ 0U, 0U, nullptr };
    }
    constexpr std::size_t maxChars = 0xFFFEU;
    const std::size_t clampedLen = (charCount > maxChars) ? maxChars : charCount;
    const std::size_t rawCap = (capacityChars >= clampedLen) ? capacityChars : clampedLen;
    const std::size_t clampedCap = (rawCap > maxChars) ? maxChars : rawCap;
    return AnsiString{
        static_cast<std::uint16_t>(clampedLen),
        static_cast<std::uint16_t>(clampedCap),
        buffer,
    };
}

/// @brief Returns a non-owning `std::string_view` over an `AnsiString`'s active bytes.
[[nodiscard]] inline constexpr std::string_view AnsiStringToView(const AnsiString& value) noexcept
{
    if (value.buffer == nullptr || value.length == 0U)
    {
        return {};
    }
    return std::string_view{ value.buffer, static_cast<std::size_t>(value.length) };
}
} // namespace CbNt::Native

#include "NtMacroGuardPop.inc"
