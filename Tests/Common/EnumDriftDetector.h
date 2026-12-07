#pragma once

/// @file EnumDriftDetector.h
/// @brief Live Windows enum upper-bound discovery & cross-build probable-enum-shift classifier.
///        Alerts whenever an OS build accepts a new information-class enum value beyond the
///        cataloged `NtEnums.h` maximum, or when cross-build behavioral drift resembles an
///        internal enum renumbering / structure-size change.

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace CbNt::Testing
{

/// @brief Recorded alert when a live Windows API accepts an enum value above our cataloged max.
struct EnumBoundAlert
{
    std::string enumName;
    std::string apiName;
    std::uint32_t value{ 0U };
    std::uint32_t maxKnown{ 0U };
    std::uint32_t statusCode{ 0U };
    std::uint32_t requiredBytes{ 0U };
    bool isWin32Error{ false };
    std::string note;
};

/// @brief Summary of running a single upper-bound enum sweep.
struct EnumSweepResult
{
    std::uint32_t probedCount{ 0U };
    std::uint32_t alertsRaised{ 0U };
    std::uint32_t highestAccepted{ 0U };
    bool anyAcceptedAboveMax{ false };
};

/// @brief Returns true if an NTSTATUS indicates the kernel recognized/accepted an info class
///        (even when buffer size or caller privilege is insufficient).
[[nodiscard]] bool IsAcceptedNtInfoClassStatus(std::uint32_t status) noexcept;

/// @brief Returns true if a Win32 GetLastError() code indicates the API recognized an info class.
[[nodiscard]] bool IsAcceptedWin32InfoClassError(bool callSucceeded, std::uint32_t lastError) noexcept;

/// @brief Returns true when a cross-build status change suggests an internal enum renumbering
///        or struct-size shift on a newer Windows build.
[[nodiscard]] bool IsProbableEnumShift(
    std::uint64_t expectedCode,
    std::uint64_t actualCode,
    bool isWin32Error) noexcept;

/// @brief Thread-safely records a newly discovered enum-bound alert for reporting & JSON export.
void RecordEnumBoundAlert(EnumBoundAlert alert);

/// @brief Returns a snapshot copy of all recorded enum-bound alerts in the current process.
[[nodiscard]] std::vector<EnumBoundAlert> SnapshotEnumBoundAlerts();

/// @brief Clears recorded alerts (primarily for deterministic self-tests).
void ClearEnumBoundAlerts();

/// @brief Formats the recorded enum-bound alerts as a JSON array string (including `[` and `]`).
[[nodiscard]] std::string FormatEnumBoundAlertsJson();

/// @brief Runs a live SEH-guarded upper-bound sweep over `maxKnown + 1 .. maxKnown + margin`
///        for an NT query callback returning NTSTATUS and optional `outReturnLength`.
using NtInfoProbeFn = std::uint32_t (*)(std::uint32_t infoClass, void* buffer, std::uint32_t bufferBytes, std::uint32_t* outReturnLength, void* userCtx) noexcept;

[[nodiscard]] EnumSweepResult SweepNtEnumUpperBound(
    std::string_view enumName,
    std::string_view apiName,
    std::uint32_t maxKnown,
    std::uint32_t margin,
    NtInfoProbeFn probeFn,
    void* userCtx);

/// @brief Runs a live SEH-guarded upper-bound sweep over `maxKnown + 1 .. maxKnown + margin`
///        for a Win32 query callback returning true on success or false with `*outLastError`.
using Win32InfoProbeFn = bool (*)(std::uint32_t infoClass, void* buffer, std::uint32_t bufferBytes, std::uint32_t* outLastError, void* userCtx) noexcept;

[[nodiscard]] EnumSweepResult SweepWin32EnumUpperBound(
    std::string_view enumName,
    std::string_view apiName,
    std::uint32_t maxKnown,
    std::uint32_t margin,
    Win32InfoProbeFn probeFn,
    void* userCtx);

} // namespace CbNt::Testing
