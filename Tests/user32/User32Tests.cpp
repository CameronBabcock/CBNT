#include "TestHelpers.h"

#include <array>
#include <string>

namespace
{
    struct User32TestConfig
    {
        static constexpr UINT StandardDpi = 96U;
        static constexpr UINT MinRegisteredWindowMessage = 0xC000U;
        static constexpr UINT MaxRegisteredWindowMessage = 0xFFFFU;
    };
} // namespace

TEST(User32MetricsAndWindow, DpiMetricsDesktopWindowAndRegisteredMessage)
{
    auto fnMetrics = CbNt::User32::Resolve<CbNt::User32::TFnGetSystemMetrics>("GetSystemMetrics");
    auto fnMetricsDpi = CbNt::User32::Resolve<CbNt::User32::TFnGetSystemMetricsForDpi>(
        "GetSystemMetricsForDpi");
    auto fnDpi = CbNt::User32::Resolve<CbNt::User32::TFnGetDpiForSystem>("GetDpiForSystem");
    auto fnRegMsg = CbNt::User32::Resolve<CbNt::User32::TFnRegisterWindowMessageW>(
        "RegisterWindowMessageW");
    auto fnDesktop = CbNt::User32::Resolve<CbNt::User32::TFnGetDesktopWindow>("GetDesktopWindow");
    auto fnIsWin = CbNt::User32::Resolve<CbNt::User32::TFnIsWindow>("IsWindow");

    ASSERT_TRUE(fnMetrics.has_value());
    ASSERT_TRUE(fnMetricsDpi.has_value());
    ASSERT_TRUE(fnDpi.has_value());
    ASSERT_TRUE(fnRegMsg.has_value());
    ASSERT_TRUE(fnDesktop.has_value());
    ASSERT_TRUE(fnIsWin.has_value());

    EXPECT_GT((*fnMetrics)(SM_CXICON), 0);
    EXPECT_GT((*fnMetricsDpi)(SM_CXICON, User32TestConfig::StandardDpi), 0);
    EXPECT_GE((*fnDpi)(), User32TestConfig::StandardDpi);

    const UINT msg1 = (*fnRegMsg)(L"CBNT.Compat.TestMessage");
    const UINT msg2 = (*fnRegMsg)(L"CBNT.Compat.TestMessage");
    EXPECT_GE(msg1, User32TestConfig::MinRegisteredWindowMessage);
    EXPECT_LE(msg1, User32TestConfig::MaxRegisteredWindowMessage);
    EXPECT_EQ(msg1, msg2);

    HWND desktop = (*fnDesktop)();
    EXPECT_NE(desktop, nullptr);
    EXPECT_NE((*fnIsWin)(desktop), 0);
    EXPECT_EQ((*fnIsWin)(nullptr), 0);
}

TEST(User32GeometryAndStrings, RectOperationsAndCharCaseBuffers)
{
    auto fnSet = CbNt::User32::Resolve<CbNt::User32::TFnSetRect>("SetRect");
    auto fnOffset = CbNt::User32::Resolve<CbNt::User32::TFnOffsetRect>("OffsetRect");
    auto fnInflate = CbNt::User32::Resolve<CbNt::User32::TFnInflateRect>("InflateRect");
    auto fnIntersect = CbNt::User32::Resolve<CbNt::User32::TFnIntersectRect>("IntersectRect");
    auto fnUnion = CbNt::User32::Resolve<CbNt::User32::TFnUnionRect>("UnionRect");
    auto fnEqual = CbNt::User32::Resolve<CbNt::User32::TFnEqualRect>("EqualRect");
    auto fnEmpty = CbNt::User32::Resolve<CbNt::User32::TFnIsRectEmpty>("IsRectEmpty");
    auto fnPt = CbNt::User32::Resolve<CbNt::User32::TFnPtInRect>("PtInRect");
    auto fnUpper = CbNt::User32::Resolve<CbNt::User32::TFnCharUpperBuffW>("CharUpperBuffW");
    auto fnLower = CbNt::User32::Resolve<CbNt::User32::TFnCharLowerBuffW>("CharLowerBuffW");

    ASSERT_TRUE(fnSet.has_value());
    ASSERT_TRUE(fnOffset.has_value());
    ASSERT_TRUE(fnInflate.has_value());
    ASSERT_TRUE(fnIntersect.has_value());
    ASSERT_TRUE(fnUnion.has_value());
    ASSERT_TRUE(fnEqual.has_value());
    ASSERT_TRUE(fnEmpty.has_value());
    ASSERT_TRUE(fnPt.has_value());
    ASSERT_TRUE(fnUpper.has_value());
    ASSERT_TRUE(fnLower.has_value());

    RECT r1{};
    RECT r2{};
    ASSERT_NE((*fnSet)(&r1, 10, 20, 110, 120), 0);
    ASSERT_NE((*fnSet)(&r2, 50, 60, 150, 160), 0);
    EXPECT_EQ((*fnEmpty)(&r1), 0);
    EXPECT_NE((*fnPt)(&r1, POINT{ 50, 50 }), 0);
    EXPECT_EQ((*fnPt)(&r1, POINT{ 110, 120 }), 0); // Bottom-right edge is exclusive in Win32 RECT

    RECT inter{};
    ASSERT_NE((*fnIntersect)(&inter, &r1, &r2), 0);
    RECT expectedInter{ 50, 60, 110, 120 };
    EXPECT_NE((*fnEqual)(&inter, &expectedInter), 0);

    RECT uni{};
    ASSERT_NE((*fnUnion)(&uni, &r1, &r2), 0);
    RECT expectedUnion{ 10, 20, 150, 160 };
    EXPECT_NE((*fnEqual)(&uni, &expectedUnion), 0);

    ASSERT_NE((*fnOffset)(&r1, 5, -5), 0);
    EXPECT_EQ(r1.left, 15);
    EXPECT_EQ(r1.top, 15);
    ASSERT_NE((*fnInflate)(&r1, 2, 3), 0);
    EXPECT_EQ(r1.left, 13);
    EXPECT_EQ(r1.top, 12);

    std::array<wchar_t, 16> text{ L"WinApiTest" };
    EXPECT_EQ((*fnUpper)(text.data(), 10U), 10U);
    EXPECT_EQ(std::wstring{ text.data() }, L"WINAPITEST");
    EXPECT_EQ((*fnLower)(text.data(), 10U), 10U);
    EXPECT_EQ(std::wstring{ text.data() }, L"winapitest");
}
