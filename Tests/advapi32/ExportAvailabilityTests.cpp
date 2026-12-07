#include "TestHelpers.h"

#include <array>

namespace
{
    constexpr std::array kAdvApi32Exports{
        "RegOpenKeyExW",
        "RegQueryValueExW",
        "RegCloseKey",
        "GetUserNameW",
        "CreateWellKnownSid",
        "IsValidSid",
        "EqualSid",
        "GetLengthSid",
        "ConvertSidToStringSidW",
        "OpenProcessToken",
        "GetTokenInformation",
        "LookupPrivilegeValueW",
        "SystemFunction036",
    };
} // namespace

TEST(AdvApi32ExportAvailability, CoreTrackedExportsResolve)
{
    for (const char* name : kAdvApi32Exports)
    {
        EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::AdvApi32::ModuleName, name))
            << "Missing advapi32 export: " << name;
    }
}
