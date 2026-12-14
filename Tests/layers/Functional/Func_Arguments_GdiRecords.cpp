/// @file Func_Arguments_GdiRecords.cpp
/// @brief Observe one-record WMF playback and missing printer-driver context in isolation.
#include <gtest/gtest.h>
#include <Layers/Gdi32FullExports.h>
#include <TestFixtures.h>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <type_traits>

namespace
{
namespace Gdi = CbNt::Layers::Gdi32Full;
namespace Fix = CbNt::Testing;

static_assert(std::is_same_v<Gdi::TFnPlayMetaFileRecord, decltype(&::PlayMetaFileRecord)>);
using PrinterCall = std::uint32_t(WINAPI*)(std::byte*, std::uint32_t, std::byte*, std::uint32_t);
static_assert(std::is_same_v<Gdi::TFnGdiPrinterThunk, PrinterCall>);

struct OwnedMemoryDc final
{
    HDC dc{ ::CreateCompatibleDC(nullptr) };
    OwnedMemoryDc() = default;
    OwnedMemoryDc(const OwnedMemoryDc&) = delete;
    OwnedMemoryDc& operator=(const OwnedMemoryDc&) = delete;
    ~OwnedMemoryDc()
    {
        if (dc != nullptr)
        {
            EXPECT_NE(::DeleteDC(dc), FALSE);
        }
    }
};

TEST(Func_Arguments_GdiRecords, PlayOneRecord)
{
    OwnedMemoryDc owned;
    const HDC dc = owned.dc;
    ASSERT_NE(dc, nullptr);
    HANDLETABLE table{};
    METARECORD record{};
    static_assert(sizeof(record) == 4U * sizeof(WORD));
    record.rdSize = 4;
    record.rdFunction = META_SETBKMODE;
    record.rdParm[0] = TRANSPARENT;
    ASSERT_EQ(::GetBkMode(dc), OPAQUE);
    EXPECT_NE(Gdi::InvokePlayMetaFileRecord(dc, &table, &record, 1U).value(), FALSE);
    EXPECT_EQ(::GetBkMode(dc), TRANSPARENT);
    record.rdParm[0] = OPAQUE;
    EXPECT_NE(Gdi::InvokePlayMetaFileRecord(dc, &table, &record, 1U).value(), FALSE);
    EXPECT_EQ(::GetBkMode(dc), OPAQUE);
    record.rdFunction = META_SETROP2;
    record.rdParm[0] = R2_XORPEN;
    ASSERT_EQ(::GetROP2(dc), R2_COPYPEN);
    EXPECT_NE(Gdi::InvokePlayMetaFileRecord(dc, &table, &record, 1U).value(), FALSE);
    EXPECT_EQ(::GetROP2(dc), R2_XORPEN);
    EXPECT_EQ(::GetBkMode(dc), OPAQUE);
    record.rdParm[0] = R2_COPYPEN;
    ::SetLastError(ERROR_SUCCESS);
    const auto rejected = Gdi::InvokePlayMetaFileRecord(nullptr, &table, &record, 1U).value();
    const auto code = ::GetLastError();
    EXPECT_EQ(rejected, FALSE);
    EXPECT_EQ(code, ERROR_INVALID_HANDLE);
    EXPECT_EQ(::GetROP2(dc), R2_XORPEN);
    EXPECT_EQ(table.objectHandle[0], nullptr);
}

template<std::size_t In, std::size_t Out>
void NoDriverContext()
{
    // No device is opened. The complete packet is zero-initialized and has
    // no driver context. Both lengths reflect real allocations.
    alignas(16) std::array<std::byte, In> request{};
    alignas(16) std::array<std::byte, Out> reply{};
    reply.fill(std::byte{ 0x56 });
    const auto original = request;
    const auto expected = reply;
    ::SetLastError(ERROR_SUCCESS);
    const auto result = Gdi::InvokeGdiPrinterThunk(request.data(), static_cast<std::uint32_t>(request.size()),
        reply.data(), static_cast<std::uint32_t>(reply.size())).value();
    const auto code = ::GetLastError();
    EXPECT_EQ(code, ERROR_SUCCESS);
    EXPECT_EQ(result, std::numeric_limits<std::uint32_t>::max());
    EXPECT_EQ(request, original);
    EXPECT_EQ(reply, expected);
}

int NoPrinter()
{
    NoDriverContext<256, 16>();
    NoDriverContext<512, 256>();
    return ::testing::Test::HasFailure() ? 98 : 0;
}
const Fix::ChildSpecRegistrar RegisterNoPrinter("NoPrinterContext", &NoPrinter);

TEST(Func_Arguments_GdiRecords, UnboundPrinter)
{
    const auto child = Fix::RunSelfChildProbe("NoPrinterContext", 30000U);
    ASSERT_TRUE(child.launched) << child.launchError;
    ASSERT_FALSE(child.timedOut);
    EXPECT_EQ(child.exitCode, 0U) << child.output;
}
} // namespace
