#include "TestHelpers.h"

#include <array>

namespace
{
    constexpr std::array kKernel32Exports{
        "GlobalMemoryStatusEx",
        "GetSystemTimes",
        "GetComputerNameExW",
        "IsProcessorFeaturePresent",
        "GetLogicalProcessorInformationEx",
        "GetModuleFileNameW",
        "GetEnvironmentVariableW",
        "SetEnvironmentVariableW",
        "GetTempPathW",
        "GetCurrentDirectoryW",
        "GetProcessTimes",
        "QueryFullProcessImageNameW",
        "CreateFileMappingW",
        "MapViewOfFile",
        "UnmapViewOfFile",
    };
} // namespace

TEST(Kernel32ExportAvailability, CoreTrackedExportsResolve)
{
    for (const char* name : kKernel32Exports)
    {
        EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Kernel32::ModuleName, name))
            << "Missing kernel32 export: " << name;
    }
}
