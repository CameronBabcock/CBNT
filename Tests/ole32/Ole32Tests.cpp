#include "TestHelpers.h"

#include <array>
#include <cstring>

TEST(Ole32ComCore, CoInitGuidRoundTripAndTaskMemAllocator)
{
    auto fnInit = CbNt::Ole32::Resolve<CbNt::Ole32::TFnCoInitializeEx>("CoInitializeEx");
    auto fnUninit = CbNt::Ole32::Resolve<CbNt::Ole32::TFnCoUninitialize>("CoUninitialize");
    auto fnProc = CbNt::Ole32::Resolve<CbNt::Ole32::TFnCoGetCurrentProcess>("CoGetCurrentProcess");
    auto fnGuid = CbNt::Ole32::Resolve<CbNt::Ole32::TFnCoCreateGuid>("CoCreateGuid");
    auto fnToStr = CbNt::Ole32::Resolve<CbNt::Ole32::TFnStringFromGUID2>("StringFromGUID2");
    auto fnFromStr = CbNt::Ole32::Resolve<CbNt::Ole32::TFnCLSIDFromString>("CLSIDFromString");
    auto fnAlloc = CbNt::Ole32::Resolve<CbNt::Ole32::TFnCoTaskMemAlloc>("CoTaskMemAlloc");
    auto fnFree = CbNt::Ole32::Resolve<CbNt::Ole32::TFnCoTaskMemFree>("CoTaskMemFree");

    ASSERT_TRUE(fnInit.has_value());
    ASSERT_TRUE(fnUninit.has_value());
    ASSERT_TRUE(fnProc.has_value());
    ASSERT_TRUE(fnGuid.has_value());
    ASSERT_TRUE(fnToStr.has_value());
    ASSERT_TRUE(fnFromStr.has_value());
    ASSERT_TRUE(fnAlloc.has_value());
    ASSERT_TRUE(fnFree.has_value());

    const HRESULT hrInit = (*fnInit)(nullptr, CbNt::Ole32::CoInitMultiThreaded);
    ASSERT_TRUE(SUCCEEDED(hrInit));
    struct ScopedComInit
    {
        CbNt::Ole32::TFnCoUninitialize uninitFn;
        ~ScopedComInit() noexcept
        {
            uninitFn();
        }
    } comGuard{ *fnUninit };

    EXPECT_NE((*fnProc)(), 0U);

    CbNt::Ole32::ComGuid g1{};
    ASSERT_EQ((*fnGuid)(&g1), S_OK);
    std::array<wchar_t, 64> strBuf{};
    const std::int32_t chars = (*fnToStr)(&g1, strBuf.data(), static_cast<std::int32_t>(strBuf.size()));
    ASSERT_EQ(chars, 39); // "{xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx}\0"

    CbNt::Ole32::ComGuid g2{};
    ASSERT_EQ((*fnFromStr)(strBuf.data(), &g2), S_OK);
    EXPECT_EQ(std::memcmp(&g1, &g2, sizeof(CbNt::Ole32::ComGuid)), 0);

    void* taskBuf = (*fnAlloc)(128U);
    ASSERT_NE(taskBuf, nullptr);
    std::memset(taskBuf, 0x5A, 128U);
    (*fnFree)(taskBuf);
}

TEST(Ole32ExportAvailability, CoreComExportsPresent)
{
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Ole32::ModuleName, "CoInitializeEx"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Ole32::ModuleName, "CoCreateGuid"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Ole32::ModuleName, "StringFromGUID2"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Ole32::ModuleName, "CoTaskMemAlloc"));
}
