/// @file YieldStatus.h
/// @brief The scheduler may or may not find another runnable thread.
#pragma once

#include <cstdint>
#include <string_view>

namespace CbNt::Native::Tests
{
[[nodiscard]] constexpr bool IsYieldRequest(std::string_view name) noexcept
{
    return name == "NtYieldExecution" || name == "ZwYieldExecution";
}

[[nodiscard]] constexpr bool IsYieldOutcome(std::uint64_t value) noexcept
{
    // STATUS_SUCCESS and STATUS_NO_YIELD_PERFORMED (SDK ntstatus.h).
    return value == 0U || value == 0x40000024U;
}

static_assert(IsYieldRequest("NtYieldExecution") && IsYieldRequest("ZwYieldExecution"));
static_assert(!IsYieldRequest("NtDelayExecution") && !IsYieldRequest("OtherYieldExecution"));
static_assert(IsYieldOutcome(0U) && IsYieldOutcome(0x40000024U));
static_assert(!IsYieldOutcome(1U) && !IsYieldOutcome(0x40000023U) && !IsYieldOutcome(0xC000000DU));
} // namespace CbNt::Native::Tests
