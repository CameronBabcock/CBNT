/// @file Func_Arguments_DesktopFields.cpp
/// @brief Read-only Win32u accessor contracts using independent bounded records.
#include <gtest/gtest.h>

#include <Windows.h>
#include <Native/Win32uExports.h>
#include <Native/Win32uTypes.h>
#include <TestHelpers.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace CbNt::Native::Tests
{
namespace
{
using Offset = CbNt::Native::Win32u::AbiAccessorOffsets26340;
using Image = std::array<std::uint8_t, 0x2500U>;

template <typename T>
void Fill(Image& record, const T& value)
{
    static_assert(sizeof(Image) % sizeof(T) == 0);
    for (std::size_t index = 0; index < record.size(); index += sizeof(T))
        std::memcpy(record.data() + index, &value, sizeof(T));
}

template <typename T, typename Read>
void CheckRead(Read read, std::size_t offset, const T& first, const T& second)
{
    alignas(16) Image left{};
    alignas(16) Image right{};
    ASSERT_LE(offset + sizeof(T), left.size());
    ASSERT_NE(first, second);
    // Other builds can place the field elsewhere. Give every aligned
    // location the same value in that case. No private OS memory is read.
    if (sizeof(void*) == 8U && CbNt::Testing::GetVerifiedWindowsBuildNumber() == 26340U)
    {
        left.fill(0x8BU);
        right.fill(0x9DU);
        std::memcpy(left.data() + offset, &first, sizeof(first));
        std::memcpy(right.data() + offset, &second, sizeof(second));
    }
    else
    {
        Fill(left, first);
        Fill(right, second);
    }
    const auto originalLeft = left;
    const auto originalRight = right;
    EXPECT_EQ(read(left.data()).value(), first);
    EXPECT_EQ(read(right.data()).value(), second);
    EXPECT_EQ(left, originalLeft);
    EXPECT_EQ(right, originalRight);
    left.fill(0U);
    EXPECT_EQ(read(left.data()).value(), T{});
    EXPECT_EQ(left, Image{});
}

template <typename Query>
void CheckAddress(Query query, std::size_t expected)
{
    alignas(16) Image left{};
    alignas(16) Image right{};
    left.fill(0x19U);
    right.fill(0xD3U);
    const auto originalLeft = left;
    const auto originalRight = right;
    const auto* first = query(left.data()).value();
    const auto* second = query(right.data()).value();
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    const auto firstOffset = std::bit_cast<std::uintptr_t>(first) - std::bit_cast<std::uintptr_t>(left.data());
    const auto secondOffset = std::bit_cast<std::uintptr_t>(second) - std::bit_cast<std::uintptr_t>(right.data());
    ASSERT_GT(firstOffset, 0U);
    ASSERT_LT(firstOffset, left.size());
    ASSERT_EQ(firstOffset, secondOffset);
    if (sizeof(void*) == 8U && CbNt::Testing::GetVerifiedWindowsBuildNumber() == 26340U)
        EXPECT_EQ(firstOffset, expected);
    EXPECT_EQ(first, left.data() + firstOffset);
    EXPECT_EQ(second, right.data() + firstOffset);
    EXPECT_EQ(left, originalLeft);
    EXPECT_EQ(right, originalRight);
    left[firstOffset] = 0x77U;
    EXPECT_EQ(query(left.data()).value(), first);
    EXPECT_EQ(left[firstOffset], 0x77U);
    EXPECT_EQ(right[secondOffset], 0xD3U);
}

TEST(Func_Arguments_DesktopFields, Scalars)
{
    CheckRead(InvokeABI_Get_cbwndExtraInternal, Offset::CbwndExtraInternal, 0x1234ABCDU, 0xF1200085U);
    CheckRead(InvokeABI_Get_currentMonitorTopologyId, Offset::CurrentMonitorTopologyId, 0x87654321U, 0x12CDABEFU);
    const HWND desktop = ::GetDesktopWindow();
    ASSERT_NE(desktop, nullptr);
    CheckRead(InvokeABI_Get_ForegroundWindow, Offset::ForegroundWindow, desktop, HWND{});
}

TEST(Func_Arguments_DesktopFields, Tables)
{
    CheckAddress(InvokeABI_Get_tooltipStrings, Offset::TooltipStrings);
    CheckAddress(InvokeABI_Get_apfnClientWorkerNtDll, Offset::ApfnClientWorkerNtDll);
}

TEST(Func_Arguments_DesktopFields, AdditionalTables)
{
    const auto build = CbNt::Testing::GetVerifiedWindowsBuildNumber();
    const auto dpi = ResolveABI_Get_DpiMetricsArray();
    if (!dpi)
    {
        EXPECT_EQ(build, 26100U);
        EXPECT_EQ(dpi.error().code, NativeErrorCode::ExportNotFound);
    }
    else
    {
        CheckAddress(InvokeABI_Get_DpiMetricsArray, Offset::DpiMetricsArray);
    }
    const auto bitmap = ResolveABI_Get_OemBitmapSetArray();
    if (!bitmap)
    {
        EXPECT_EQ(build, 26100U);
        EXPECT_EQ(bitmap.error().code, NativeErrorCode::ExportNotFound);
    }
    else
    {
        CheckAddress(InvokeABI_Get_OemBitmapSetArray, Offset::OemBitmapSetArray);
    }
}
} // namespace
} // namespace CbNt::Native::Tests
