#include "TestHelpers.h"

#include <array>
#include <cmath>

namespace
{
    int __cdecl CompareIntAsc(const void* lhs, const void* rhs) noexcept
    {
        const int a = *static_cast<const int*>(lhs);
        const int b = *static_cast<const int*>(rhs);
        return (a > b) - (a < b);
    }
} // namespace

TEST(UcrtBaseRuntime, StringMemorySortAllocAndMathPrimitives)
{
    auto fnStrlen = CbNt::UcrtBase::Resolve<CbNt::UcrtBase::TFnstrlen>("strlen");
    auto fnWcslen = CbNt::UcrtBase::Resolve<CbNt::UcrtBase::TFnwcslen>("wcslen");
    auto fnMemcpy = CbNt::UcrtBase::Resolve<CbNt::UcrtBase::TFnmemcpy>("memcpy");
    auto fnMemcmp = CbNt::UcrtBase::Resolve<CbNt::UcrtBase::TFnmemcmp>("memcmp");
    auto fnWcsicmp = CbNt::UcrtBase::Resolve<CbNt::UcrtBase::TFn_wcsicmp>("_wcsicmp");
    auto fnStrtol = CbNt::UcrtBase::Resolve<CbNt::UcrtBase::TFnstrtol>("strtol");
    auto fnMalloc = CbNt::UcrtBase::Resolve<CbNt::UcrtBase::TFnmalloc>("malloc");
    auto fnFree = CbNt::UcrtBase::Resolve<CbNt::UcrtBase::TFnfree>("free");
    auto fnQsort = CbNt::UcrtBase::Resolve<CbNt::UcrtBase::TFnqsort>("qsort");
    auto fnSqrt = CbNt::UcrtBase::Resolve<CbNt::UcrtBase::TFnsqrt>("sqrt");
    auto fnCos = CbNt::UcrtBase::Resolve<CbNt::UcrtBase::TFncos>("cos");
    auto fnSin = CbNt::UcrtBase::Resolve<CbNt::UcrtBase::TFnsin>("sin");

    ASSERT_TRUE(fnStrlen.has_value());
    ASSERT_TRUE(fnWcslen.has_value());
    ASSERT_TRUE(fnMemcpy.has_value());
    ASSERT_TRUE(fnMemcmp.has_value());
    ASSERT_TRUE(fnWcsicmp.has_value());
    ASSERT_TRUE(fnStrtol.has_value());
    ASSERT_TRUE(fnMalloc.has_value());
    ASSERT_TRUE(fnFree.has_value());
    ASSERT_TRUE(fnQsort.has_value());
    ASSERT_TRUE(fnSqrt.has_value());
    ASSERT_TRUE(fnCos.has_value());
    ASSERT_TRUE(fnSin.has_value());

    EXPECT_EQ((*fnStrlen)("Windows11-26340"), 15U);
    EXPECT_EQ((*fnWcslen)(L"CBNT"), 4U);
    EXPECT_EQ((*fnWcsicmp)(L"KernelBase", L"kernelbase"), 0);
    EXPECT_EQ((*fnStrtol)("0x55", nullptr, 16), 85L);

    void* block = (*fnMalloc)(64U);
    ASSERT_NE(block, nullptr);
    struct ScopedUcrtBlock
    {
        CbNt::UcrtBase::TFnfree freeFn;
        void* ptr;
        ~ScopedUcrtBlock() noexcept
        {
            freeFn(ptr);
        }
    } memGuard{ *fnFree, block };

    constexpr std::array<std::uint8_t, 8> pat{ 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U };
    (*fnMemcpy)(block, pat.data(), pat.size());
    EXPECT_EQ((*fnMemcmp)(block, pat.data(), pat.size()), 0);

    std::array<int, 5> nums{ 42, 7, 99, 1, 18 };
    (*fnQsort)(nums.data(), nums.size(), sizeof(int), &CompareIntAsc);
    EXPECT_EQ(nums[0], 1);
    EXPECT_EQ(nums[4], 99);

    EXPECT_DOUBLE_EQ((*fnSqrt)(144.0), 12.0);
    EXPECT_NEAR((*fnSin)(0.0), 0.0, 1e-12);
    EXPECT_NEAR((*fnCos)(0.0), 1.0, 1e-12);
}

TEST(UcrtBaseExportAvailability, CoreCrtExportsPresent)
{
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::UcrtBase::ModuleName, "strlen"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::UcrtBase::ModuleName, "malloc"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::UcrtBase::ModuleName, "qsort"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::UcrtBase::ModuleName, "sqrt"));
}
