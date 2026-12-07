#include "TestHelpers.h"

#include <array>

namespace
{
    constexpr std::array kKernelBaseExports{
        "GetTickCount64",
        "QueryPerformanceCounter",
        "QueryPerformanceFrequency",
        "GetSystemTimePreciseAsFileTime",
        "VirtualAlloc",
        "VirtualFree",
        "VirtualProtect",
        "VirtualQuery",
        "GetProcessHeap",
        "CreateEventExW",
        "SetEvent",
        "ResetEvent",
        "WaitForSingleObjectEx",
        "CreateMutexExW",
        "ReleaseMutex",
        "CloseHandle",
        "GetCurrentProcessId",
        "GetCurrentThreadId",
        "GetSystemInfo",
        "GetNativeSystemInfo",
        "GetLastError",
        "SetLastError",
        "CompareStringOrdinal",
        "MultiByteToWideChar",
        "WideCharToMultiByte",
        "PathCchCanonicalizeEx",
    };
} // namespace

TEST(KernelBaseExportAvailability, CoreTrackedExportsResolve)
{
    for (const char* name : kKernelBaseExports)
    {
        EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::KernelBase::ModuleName, name))
            << "Missing kernelbase export: " << name;
    }
}
