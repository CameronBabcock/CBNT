#pragma once

#include <gtest/gtest.h>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string_view>

namespace CbNt::Testing
{
// Only read the extent established for this export. A volatile read is a
// second observable access, including for zero-initialized process state.
template<std::size_t Count, class Resolution>
void CheckExportData(const Resolution& resolved, const char* name)
{
    static_assert(Count > 0);
    SCOPED_TRACE(name);
    ASSERT_TRUE(resolved.has_value());
    ASSERT_NE(*resolved, nullptr);
    std::array<std::uint8_t, Count> copy{};
    std::memcpy(copy.data(), *resolved, copy.size());
    const auto* live = std::bit_cast<const volatile std::uint8_t*>(*resolved);
    for (std::size_t offset = 0; offset < Count; ++offset)
    {
        const std::uint8_t observed = live[offset];
        ASSERT_EQ(copy[offset], observed) << "Offset " << offset;
    }
}
} // namespace CbNt::Testing
