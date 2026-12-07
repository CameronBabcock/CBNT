#pragma once

/// @file ntdll.h
/// @brief Verified C++23 declarations, ABI-checked structures, and dynamic resolvers
///        for ntdll.dll user-mode Native APIs.
/// @note Designed to coexist cleanly with <Windows.h> and <winternl.h>.
///       Historical earliest-version comments marked "Pulled from Build 26340 binary ABI."
///       verified directly against Microsoft Windows 11 Build 26340 binary ABI.

#include "CBNT/Common.h"

#include <cstddef>
#include <cstdint>

namespace CbNt::NtDll
{
    inline constexpr const wchar_t* ModuleName = L"ntdll.dll";

    // Pseudo-handles verified across all NT builds
    inline const HANDLE CurrentProcessHandle = reinterpret_cast<HANDLE>(static_cast<std::intptr_t>(-1));
    inline const HANDLE CurrentThreadHandle = reinterpret_cast<HANDLE>(static_cast<std::intptr_t>(-2));

    // =========================================================================
    // Core Native Structures (ABI-verified with static_assert)
    // =========================================================================

    /// @brief ABI-exact mirror of UNICODE_STRING.
    struct UnicodeString
    {
        std::uint16_t length{ 0 };
        std::uint16_t maximumLength{ 0 };
        wchar_t* buffer{ nullptr };
    };

    /// @brief ABI-exact mirror of OBJECT_ATTRIBUTES.
    struct ObjectAttributes
    {
        std::uint32_t length{ sizeof(ObjectAttributes) };
        HANDLE rootDirectory{ nullptr };
        UnicodeString* objectName{ nullptr };
        std::uint32_t attributes{ 0 };
        void* securityDescriptor{ nullptr };
        void* securityQualityOfService{ nullptr };
    };

    /// @brief ABI-exact mirror of CLIENT_ID.
    struct ClientId
    {
        HANDLE uniqueProcess{ nullptr };
        HANDLE uniqueThread{ nullptr };
    };

    /// @brief ABI-exact mirror of IO_STATUS_BLOCK.
    struct IoStatusBlock
    {
        union
        {
            NtStatus status;
            void* pointer;
        };
        std::uintptr_t information{ 0 };
    };

    /// @brief ABI-exact mirror of SYSTEM_BASIC_INFORMATION (SystemBasicInformation = 0).
    struct SystemBasicInformation
    {
        std::uint32_t reserved{ 0 };
        std::uint32_t timerResolution{ 0 };
        std::uint32_t pageSize{ 0 };
        std::uint32_t numberOfPhysicalPages{ 0 };
        std::uint32_t lowestPhysicalPageNumber{ 0 };
        std::uint32_t highestPhysicalPageNumber{ 0 };
        std::uint32_t allocationGranularity{ 0 };
        std::uintptr_t minimumUserModeAddress{ 0 };
        std::uintptr_t maximumUserModeAddress{ 0 };
        std::uintptr_t activeProcessorsAffinityMask{ 0 };
        std::int8_t numberOfProcessors{ 0 };
    };

    /// @brief ABI-exact mirror of PROCESS_BASIC_INFORMATION (ProcessBasicInformation = 0).
    struct ProcessBasicInformation
    {
        NtStatus exitStatus{ 0 };
        void* pebBaseAddress{ nullptr };
        std::uintptr_t affinityMask{ 0 };
        std::int32_t basePriority{ 0 };
        std::uintptr_t uniqueProcessId{ 0 };
        std::uintptr_t inheritedFromUniqueProcessId{ 0 };
    };

    /// @brief ABI-exact mirror of THREAD_BASIC_INFORMATION (ThreadBasicInformation = 0).
    struct ThreadBasicInformation
    {
        NtStatus exitStatus{ 0 };
        void* tebBaseAddress{ nullptr };
        ClientId clientId{};
        std::uintptr_t affinityMask{ 0 };
        std::int32_t priority{ 0 };
        std::int32_t basePriority{ 0 };
    };

    /// @brief ABI-exact mirror of MEMORY_BASIC_INFORMATION (MemoryBasicInformation = 0).
    struct MemoryBasicInformation
    {
        void* baseAddress{ nullptr };
        void* allocationBase{ nullptr };
        std::uint32_t allocationProtect{ 0 };
#if CBNT_TARGET_64BIT
        std::uint16_t partitionId{ 0 };
#endif
        std::size_t regionSize{ 0 };
        std::uint32_t state{ 0 };
        std::uint32_t protect{ 0 };
        std::uint32_t type{ 0 };
    };

    /// @brief ABI-exact mirror of OBJECT_BASIC_INFORMATION (ObjectBasicInformation = 0).
    struct ObjectBasicInformation
    {
        std::uint32_t attributes{ 0 };
        std::uint32_t grantedAccess{ 0 };
        std::uint32_t handleCount{ 0 };
        std::uint32_t pointerCount{ 0 };
        std::uint32_t pagedPoolCharge{ 0 };
        std::uint32_t nonPagedPoolCharge{ 0 };
        std::uint32_t reserved[3]{};
        std::uint32_t nameInfoSize{ 0 };
        std::uint32_t typeInfoSize{ 0 };
        std::uint32_t securityDescriptorSize{ 0 };
        LARGE_INTEGER creationTime{};
    };

    /// @brief ABI-exact mirror of EVENT_BASIC_INFORMATION (EventBasicInformation = 0).
    struct EventBasicInformation
    {
        std::int32_t eventType{ 0 };
        std::int32_t eventState{ 0 };
    };

    /// @brief ABI-exact mirror of MUTANT_BASIC_INFORMATION (MutantBasicInformation = 0).
    struct MutantBasicInformation
    {
        std::int32_t currentCount{ 0 };
        std::uint8_t ownedByCaller{ 0 };
        std::uint8_t abandonedState{ 0 };
    };

    /// @brief ABI-exact mirror of SEMAPHORE_BASIC_INFORMATION (SemaphoreBasicInformation = 0).
    struct SemaphoreBasicInformation
    {
        std::int32_t currentCount{ 0 };
        std::int32_t maximumCount{ 0 };
    };

    /// @brief ABI-exact mirror of SECTION_BASIC_INFORMATION (SectionBasicInformation = 0).
    struct SectionBasicInformation
    {
        void* baseAddress{ nullptr };
        std::uint32_t allocationAttributes{ 0 };
        LARGE_INTEGER maximumSize{};
    };

    /// @brief ABI-exact mirror of TIME_FIELDS.
    struct TimeFields
    {
        std::int16_t year{ 0 };
        std::int16_t month{ 0 };
        std::int16_t day{ 0 };
        std::int16_t hour{ 0 };
        std::int16_t minute{ 0 };
        std::int16_t second{ 0 };
        std::int16_t milliseconds{ 0 };
        std::int16_t weekday{ 0 };
    };

    /// @brief ABI-exact mirror of RTL_OSVERSIONINFOEXW.
    struct RtlOsVersionInfoExW
    {
        std::uint32_t osVersionInfoSize{ sizeof(RtlOsVersionInfoExW) };
        std::uint32_t majorVersion{ 0 };
        std::uint32_t minorVersion{ 0 };
        std::uint32_t buildNumber{ 0 };
        std::uint32_t platformId{ 0 };
        wchar_t csdVersion[128]{};
        std::uint16_t servicePackMajor{ 0 };
        std::uint16_t servicePackMinor{ 0 };
        std::uint16_t suiteMask{ 0 };
        std::uint8_t productType{ 0 };
        std::uint8_t reserved{ 0 };
    };

    /// @brief ABI-exact mirror of SYSTEM_TIMEOFDAY_INFORMATION (SystemTimeOfDayInformation = 3).
    struct SystemTimeOfDayInformation
    {
        LARGE_INTEGER bootTime{};
        LARGE_INTEGER currentTime{};
        LARGE_INTEGER timeZoneBias{};
        std::uint32_t timeZoneId{ 0 };
        std::uint32_t reserved{ 0 };
        std::uint64_t bootTimeBias{ 0 };
        std::uint64_t sleepTimeBias{ 0 };
    };

    // Compile-time ABI layout verification (x64 & Win32)
#if CBNT_TARGET_64BIT
    static_assert(sizeof(UnicodeString) == 16, "UnicodeString x64 ABI size mismatch");
    static_assert(offsetof(UnicodeString, buffer) == 8, "UnicodeString::buffer x64 offset mismatch");
    static_assert(sizeof(ObjectAttributes) == 48, "ObjectAttributes x64 ABI size mismatch");
    static_assert(sizeof(ClientId) == 16, "ClientId x64 ABI size mismatch");
    static_assert(sizeof(IoStatusBlock) == 16, "IoStatusBlock x64 ABI size mismatch");
    static_assert(sizeof(SystemBasicInformation) == 64, "SystemBasicInformation x64 ABI size mismatch");
    static_assert(sizeof(ProcessBasicInformation) == 48, "ProcessBasicInformation x64 ABI size mismatch");
    static_assert(sizeof(ThreadBasicInformation) == 48, "ThreadBasicInformation x64 ABI size mismatch");
    static_assert(sizeof(MemoryBasicInformation) == 48, "MemoryBasicInformation x64 ABI size mismatch");
    static_assert(sizeof(SectionBasicInformation) == 24, "SectionBasicInformation x64 ABI size mismatch");
#else
    static_assert(sizeof(UnicodeString) == 8, "UnicodeString x86 ABI size mismatch");
    static_assert(sizeof(ObjectAttributes) == 24, "ObjectAttributes x86 ABI size mismatch");
    static_assert(sizeof(ClientId) == 8, "ClientId x86 ABI size mismatch");
    static_assert(sizeof(IoStatusBlock) == 8, "IoStatusBlock x86 ABI size mismatch");
    static_assert(sizeof(SystemBasicInformation) == 44, "SystemBasicInformation x86 ABI size mismatch");
    static_assert(sizeof(ProcessBasicInformation) == 24, "ProcessBasicInformation x86 ABI size mismatch");
    static_assert(sizeof(ThreadBasicInformation) == 28, "ThreadBasicInformation x86 ABI size mismatch");
    static_assert(sizeof(MemoryBasicInformation) == 28, "MemoryBasicInformation x86 ABI size mismatch");
#endif
    static_assert(sizeof(ObjectBasicInformation) == 56, "ObjectBasicInformation ABI size mismatch");
    static_assert(sizeof(EventBasicInformation) == 8, "EventBasicInformation ABI size mismatch");
    static_assert(sizeof(MutantBasicInformation) == 8, "MutantBasicInformation ABI size mismatch");
    static_assert(sizeof(SemaphoreBasicInformation) == 8, "SemaphoreBasicInformation ABI size mismatch");
    static_assert(sizeof(TimeFields) == 16, "TimeFields ABI size mismatch");
    static_assert(sizeof(RtlOsVersionInfoExW) == 284, "RtlOsVersionInfoExW ABI size mismatch");
    static_assert(sizeof(SystemTimeOfDayInformation) == 48, "SystemTimeOfDayInformation ABI size mismatch");

    // =========================================================================
    // Native Enumerations
    // =========================================================================

    enum class SystemInformationClass : std::uint32_t
    {
        SystemBasicInformation = 0,
        SystemProcessorInformation = 1,
        SystemPerformanceInformation = 2,
        SystemTimeOfDayInformation = 3,
        SystemProcessInformation = 5,
        SystemCodeIntegrityInformation = 103,
    };

    enum class ProcessInformationClass : std::uint32_t
    {
        ProcessBasicInformation = 0,
        ProcessTimes = 4,
        ProcessDebugPort = 7,
        ProcessWow64Information = 26,
        ProcessImageFileName = 27,
        ProcessHandleCount = 20,
    };

    enum class ThreadInformationClass : std::uint32_t
    {
        ThreadBasicInformation = 0,
        ThreadTimes = 1,
        ThreadQuerySetWin32StartAddress = 9,
        ThreadIsIoPending = 16,
    };

    enum class MemoryInformationClass : std::uint32_t
    {
        MemoryBasicInformation = 0,
        MemoryWorkingSetInformation = 1,
        MemoryMappedFilenameInformation = 2,
        MemoryRegionInformation = 3,
    };

    enum class ObjectInformationClass : std::uint32_t
    {
        ObjectBasicInformation = 0,
        ObjectNameInformation = 1,
        ObjectTypeInformation = 2,
    };

    enum class EventType : std::int32_t
    {
        NotificationEvent = 0,
        SynchronizationEvent = 1,
    };

    enum class EventInformationClass : std::uint32_t
    {
        EventBasicInformation = 0,
    };

    enum class MutantInformationClass : std::uint32_t
    {
        MutantBasicInformation = 0,
    };

    enum class SemaphoreInformationClass : std::uint32_t
    {
        SemaphoreBasicInformation = 0,
    };

    enum class SectionInformationClass : std::uint32_t
    {
        SectionBasicInformation = 0,
    };

    enum class SectionInherit : std::uint32_t
    {
        ViewShare = 1,
        ViewUnmap = 2,
    };

    enum class WaitType : std::uint32_t
    {
        WaitAll = 0,
        WaitAny = 1,
    };

    enum class RtlHashAlgorithm : std::uint32_t
    {
        Default = 0,
        X65599 = 1,
        Invalid = 0xFFFFFFFFU,
    };

    // =========================================================================
    // Function Type Aliases (TFn<ExactName>) — Organized by Family
    // =========================================================================

    // --- Family: Memory ---
    /// @brief Allocates or commits virtual memory within a specified process.
    using TFnNtAllocateVirtualMemory = NtStatus(CBNT_NTAPI*)(
        HANDLE processHandle,
        void** baseAddress,
        std::uintptr_t zeroBits,
        std::size_t* regionSize,
        std::uint32_t allocationType,
        std::uint32_t protect);

    /// @brief Releases or decommits virtual memory within a specified process.
    using TFnNtFreeVirtualMemory = NtStatus(CBNT_NTAPI*)(
        HANDLE processHandle,
        void** baseAddress,
        std::size_t* regionSize,
        std::uint32_t freeType);

    /// @brief Changes protection flags on committed virtual pages.
    using TFnNtProtectVirtualMemory = NtStatus(CBNT_NTAPI*)(
        HANDLE processHandle,
        void** baseAddress,
        std::size_t* regionSize,
        std::uint32_t newProtect,
        std::uint32_t* oldProtect);

    /// @brief Queries metadata about a virtual memory region.
    using TFnNtQueryVirtualMemory = NtStatus(CBNT_NTAPI*)(
        HANDLE processHandle,
        void* baseAddress,
        MemoryInformationClass memoryInformationClass,
        void* memoryInformation,
        std::size_t memoryInformationLength,
        std::size_t* returnLength);

    /// @brief Creates a section object backed by the pagefile or a file handle.
    using TFnNtCreateSection = NtStatus(CBNT_NTAPI*)(
        HANDLE* sectionHandle,
        ACCESS_MASK desiredAccess,
        ObjectAttributes* objectAttributes,
        LARGE_INTEGER* maximumSize,
        std::uint32_t sectionPageProtection,
        std::uint32_t allocationAttributes,
        HANDLE fileHandle);

    /// @brief Maps a view of a section object into a process virtual address space.
    using TFnNtMapViewOfSection = NtStatus(CBNT_NTAPI*)(
        HANDLE sectionHandle,
        HANDLE processHandle,
        void** baseAddress,
        std::uintptr_t zeroBits,
        std::size_t commitSize,
        LARGE_INTEGER* sectionOffset,
        std::size_t* viewSize,
        SectionInherit inheritDisposition,
        std::uint32_t allocationType,
        std::uint32_t win32Protect);

    /// @brief Unmaps a mapped section view from a process virtual address space.
    using TFnNtUnmapViewOfSection = NtStatus(CBNT_NTAPI*)(
        HANDLE processHandle,
        void* baseAddress);

    /// @brief Queries properties of a section object.
    using TFnNtQuerySection = NtStatus(CBNT_NTAPI*)(
        HANDLE sectionHandle,
        SectionInformationClass sectionInformationClass,
        void* sectionInformation,
        std::size_t sectionInformationLength,
        std::size_t* returnLength);

    /// @brief Allocates a block from an NT process heap.
    using TFnRtlAllocateHeap = void*(CBNT_NTAPI*)(
        void* heapHandle,
        std::uint32_t flags,
        std::size_t size);

    /// @brief Frees a block allocated from an NT process heap.
    using TFnRtlFreeHeap = std::uint8_t(CBNT_NTAPI*)(
        void* heapHandle,
        std::uint32_t flags,
        void* baseAddress);

    /// @brief Queries the usable byte size of an NT heap block.
    using TFnRtlSizeHeap = std::size_t(CBNT_NTAPI*)(
        void* heapHandle,
        std::uint32_t flags,
        void* baseAddress);

    // --- Family: Process & SystemInfo ---
    /// @brief Queries system-wide kernel and executive information structures.
    using TFnNtQuerySystemInformation = NtStatus(CBNT_NTAPI*)(
        SystemInformationClass systemInformationClass,
        void* systemInformation,
        std::uint32_t systemInformationLength,
        std::uint32_t* returnLength);

    /// @brief Queries per-process information structures.
    using TFnNtQueryInformationProcess = NtStatus(CBNT_NTAPI*)(
        HANDLE processHandle,
        ProcessInformationClass processInformationClass,
        void* processInformation,
        std::uint32_t processInformationLength,
        std::uint32_t* returnLength);

    /// @brief Opens a handle to a process identified by ClientId.
    using TFnNtOpenProcess = NtStatus(CBNT_NTAPI*)(
        HANDLE* processHandle,
        ACCESS_MASK desiredAccess,
        ObjectAttributes* objectAttributes,
        ClientId* clientId);

    /// @brief Returns the Process Environment Block pointer of the calling process.
    using TFnRtlGetCurrentPeb = void*(CBNT_NTAPI*)();

    /// @brief Retrieves true unshimmed Windows OS version information.
    using TFnRtlGetVersion = NtStatus(CBNT_NTAPI*)(RtlOsVersionInfoExW* versionInformation);

    /// @brief Retrieves true NT major, minor, and build numbers directly from PEB.
    using TFnRtlGetNtVersionNumbers = void(CBNT_NTAPI*)(
        std::uint32_t* ntMajorVersion,
        std::uint32_t* ntMinorVersion,
        std::uint32_t* ntBuildNumber);

    // --- Family: Thread ---
    /// @brief Queries per-thread executive information structures.
    using TFnNtQueryInformationThread = NtStatus(CBNT_NTAPI*)(
        HANDLE threadHandle,
        ThreadInformationClass threadInformationClass,
        void* threadInformation,
        std::uint32_t threadInformationLength,
        std::uint32_t* returnLength);

    /// @brief Suspends execution of the calling thread for a relative or absolute interval.
    using TFnNtDelayExecution = NtStatus(CBNT_NTAPI*)(
        std::uint8_t alertable,
        const LARGE_INTEGER* delayInterval);

    /// @brief Yields the remainder of the calling thread's scheduler quantum.
    using TFnNtYieldExecution = NtStatus(CBNT_NTAPI*)();

    /// @brief Tests and clears the calling thread's alerted flag and delivers pending user APCs.
    using TFnNtTestAlert = NtStatus(CBNT_NTAPI*)();

    /// @brief Returns the current logical processor number (group 0).
    using TFnNtGetCurrentProcessorNumber = std::uint32_t(CBNT_NTAPI*)();

    // --- Family: Synchronization ---
    /// @brief Creates an NT event object (notification or synchronization).
    using TFnNtCreateEvent = NtStatus(CBNT_NTAPI*)(
        HANDLE* eventHandle,
        ACCESS_MASK desiredAccess,
        ObjectAttributes* objectAttributes,
        EventType eventType,
        std::uint8_t initialState);

    /// @brief Signals an NT event object and optionally returns its previous state.
    using TFnNtSetEvent = NtStatus(CBNT_NTAPI*)(HANDLE eventHandle, std::int32_t* previousState);

    /// @brief Resets an NT event object to the non-signaled state and optionally returns its previous state.
    using TFnNtResetEvent = NtStatus(CBNT_NTAPI*)(HANDLE eventHandle, std::int32_t* previousState);

    /// @brief Queries the type and current signaled state of an NT event object.
    using TFnNtQueryEvent = NtStatus(CBNT_NTAPI*)(
        HANDLE eventHandle,
        EventInformationClass eventInformationClass,
        void* eventInformation,
        std::uint32_t eventInformationLength,
        std::uint32_t* returnLength);

    /// @brief Creates an NT mutant (mutex) object.
    using TFnNtCreateMutant = NtStatus(CBNT_NTAPI*)(
        HANDLE* mutantHandle,
        ACCESS_MASK desiredAccess,
        ObjectAttributes* objectAttributes,
        std::uint8_t initialOwner);

    /// @brief Releases ownership of an NT mutant object.
    using TFnNtReleaseMutant = NtStatus(CBNT_NTAPI*)(HANDLE mutantHandle, std::int32_t* previousCount);

    /// @brief Queries ownership and count state of an NT mutant object.
    using TFnNtQueryMutant = NtStatus(CBNT_NTAPI*)(
        HANDLE mutantHandle,
        MutantInformationClass mutantInformationClass,
        void* mutantInformation,
        std::uint32_t mutantInformationLength,
        std::uint32_t* returnLength);

    /// @brief Creates an NT semaphore object.
    using TFnNtCreateSemaphore = NtStatus(CBNT_NTAPI*)(
        HANDLE* semaphoreHandle,
        ACCESS_MASK desiredAccess,
        ObjectAttributes* objectAttributes,
        std::int32_t initialCount,
        std::int32_t maximumCount);

    /// @brief Increments an NT semaphore count and optionally returns the previous count.
    using TFnNtReleaseSemaphore = NtStatus(CBNT_NTAPI*)(
        HANDLE semaphoreHandle,
        std::int32_t releaseCount,
        std::int32_t* previousCount);

    /// @brief Queries current and maximum counts of an NT semaphore object.
    using TFnNtQuerySemaphore = NtStatus(CBNT_NTAPI*)(
        HANDLE semaphoreHandle,
        SemaphoreInformationClass semaphoreInformationClass,
        void* semaphoreInformation,
        std::uint32_t semaphoreInformationLength,
        std::uint32_t* returnLength);

    /// @brief Waits until a single dispatcher object enters the signaled state or a timeout elapses.
    using TFnNtWaitForSingleObject = NtStatus(CBNT_NTAPI*)(
        HANDLE handle,
        std::uint8_t alertable,
        const LARGE_INTEGER* timeout);

    /// @brief Waits for one or all handles in an array to enter the signaled state.
    using TFnNtWaitForMultipleObjects = NtStatus(CBNT_NTAPI*)(
        std::uint32_t count,
        const HANDLE* handles,
        WaitType waitType,
        std::uint8_t alertable,
        const LARGE_INTEGER* timeout);

    // --- Family: Object ---
    /// @brief Closes an NT kernel object handle.
    using TFnNtClose = NtStatus(CBNT_NTAPI*)(HANDLE handle);

    /// @brief Duplicates an NT kernel object handle within or across processes.
    using TFnNtDuplicateObject = NtStatus(CBNT_NTAPI*)(
        HANDLE sourceProcessHandle,
        HANDLE sourceHandle,
        HANDLE targetProcessHandle,
        HANDLE* targetHandle,
        ACCESS_MASK desiredAccess,
        std::uint32_t handleAttributes,
        std::uint32_t options);

    /// @brief Queries metadata (basic, name, type) about an NT kernel object handle.
    using TFnNtQueryObject = NtStatus(CBNT_NTAPI*)(
        HANDLE handle,
        ObjectInformationClass objectInformationClass,
        void* objectInformation,
        std::uint32_t objectInformationLength,
        std::uint32_t* returnLength);

    // --- Family: Time & Runtime Utilities ---
    /// @brief Retrieves current UTC system time in 100-nanosecond intervals since 1601-01-01.
    using TFnNtQuerySystemTime = NtStatus(CBNT_NTAPI*)(LARGE_INTEGER* systemTime);

    /// @brief Retrieves high-resolution performance counter and optional frequency.
    using TFnNtQueryPerformanceCounter = NtStatus(CBNT_NTAPI*)(
        LARGE_INTEGER* performanceCounter,
        LARGE_INTEGER* performanceFrequency);

    /// @brief Retrieves minimum, maximum, and current kernel timer resolution in 100ns units.
    using TFnNtQueryTimerResolution = NtStatus(CBNT_NTAPI*)(
        std::uint32_t* maximumTime,
        std::uint32_t* minimumTime,
        std::uint32_t* currentTime);

    /// @brief Converts 64-bit NT system time into calendar TimeFields.
    using TFnRtlTimeToTimeFields = void(CBNT_NTAPI*)(const LARGE_INTEGER* time, TimeFields* timeFields);

    /// @brief Converts calendar TimeFields into 64-bit NT system time.
    using TFnRtlTimeFieldsToTime = std::uint8_t(CBNT_NTAPI*)(const TimeFields* timeFields, LARGE_INTEGER* time);

    /// @brief Converts an NTSTATUS code into its corresponding Win32 error code.
    using TFnRtlNtStatusToDosError = std::uint32_t(CBNT_NTAPI*)(NtStatus status);

    /// @brief Initializes a UnicodeString descriptor referencing a NUL-terminated wide string.
    using TFnRtlInitUnicodeString = void(CBNT_NTAPI*)(UnicodeString* destinationString, const wchar_t* sourceString);

    /// @brief Compares two UnicodeString values with optional case-insensitivity.
    using TFnRtlEqualUnicodeString = std::uint8_t(CBNT_NTAPI*)(
        const UnicodeString* string1,
        const UnicodeString* string2,
        std::uint8_t caseInSensitive);

    /// @brief Computes a hash of a UnicodeString using the specified RTL hash algorithm.
    using TFnRtlHashUnicodeString = NtStatus(CBNT_NTAPI*)(
        const UnicodeString* string,
        std::uint8_t caseInSensitive,
        RtlHashAlgorithm hashAlgorithm,
        std::uint32_t* hashValue);

    /// @brief Computes an IEEE 802.3 CRC-32 checksum over a byte buffer.
    using TFnRtlComputeCrc32 = std::uint32_t(CBNT_NTAPI*)(
        std::uint32_t partialCrc,
        const void* buffer,
        std::uint32_t length);

    /// @brief Convenience helper to resolve any ntdll export by exact symbol name.
    template <typename TFn>
    [[nodiscard]] std::expected<TFn, LoadError> Resolve(const char* exportName)
    {
        return ResolveExport<TFn>(ModuleName, exportName);
    }
} // namespace CbNt::NtDll
