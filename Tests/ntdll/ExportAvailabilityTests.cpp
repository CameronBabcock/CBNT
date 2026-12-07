#include "TestHelpers.h"

#include <array>

namespace
{
    constexpr std::array kVerifiedNtDllExports{
        "NtAllocateVirtualMemory",
        "NtFreeVirtualMemory",
        "NtProtectVirtualMemory",
        "NtQueryVirtualMemory",
        "NtCreateSection",
        "NtMapViewOfSection",
        "NtUnmapViewOfSection",
        "NtQuerySection",
        "RtlAllocateHeap",
        "RtlFreeHeap",
        "RtlSizeHeap",
        "NtQuerySystemInformation",
        "NtQueryInformationProcess",
        "NtOpenProcess",
        "RtlGetCurrentPeb",
        "RtlGetVersion",
        "RtlGetNtVersionNumbers",
        "NtQueryInformationThread",
        "NtDelayExecution",
        "NtYieldExecution",
        "NtTestAlert",
        "NtGetCurrentProcessorNumber",
        "NtCreateEvent",
        "NtSetEvent",
        "NtResetEvent",
        "NtQueryEvent",
        "NtCreateMutant",
        "NtReleaseMutant",
        "NtQueryMutant",
        "NtCreateSemaphore",
        "NtReleaseSemaphore",
        "NtQuerySemaphore",
        "NtWaitForSingleObject",
        "NtWaitForMultipleObjects",
        "NtClose",
        "NtDuplicateObject",
        "NtQueryObject",
        "NtQuerySystemTime",
        "NtQueryPerformanceCounter",
        "NtQueryTimerResolution",
        "RtlTimeToTimeFields",
        "RtlTimeFieldsToTime",
        "RtlNtStatusToDosError",
        "RtlInitUnicodeString",
        "RtlEqualUnicodeString",
        "RtlHashUnicodeString",
        "RtlComputeCrc32",
    };
} // namespace

TEST(NtDllExportAvailability, CoreTrackedExportsResolve)
{
    for (const char* exportName : kVerifiedNtDllExports)
    {
        EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::NtDll::ModuleName, exportName))
            << "Missing ntdll export: " << exportName;
    }
}
