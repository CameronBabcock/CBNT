#include "TestHelpers.h"

#include <array>

namespace
{
    constexpr std::array kUser32Exports{
        "GetSystemMetrics",
        "GetSystemMetricsForDpi",
        "GetDpiForSystem",
        "GetDoubleClickTime",
        "RegisterWindowMessageW",
        "GetDesktopWindow",
        "IsWindow",
        "SetRect",
        "OffsetRect",
        "InflateRect",
        "IntersectRect",
        "UnionRect",
        "EqualRect",
        "IsRectEmpty",
        "PtInRect",
        "CharUpperBuffW",
        "CharLowerBuffW",
    };
} // namespace

TEST(User32ExportAvailability, CoreTrackedExportsResolve)
{
    for (const char* name : kUser32Exports)
    {
        EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::User32::ModuleName, name))
            << "Missing user32 export: " << name;
    }
}
