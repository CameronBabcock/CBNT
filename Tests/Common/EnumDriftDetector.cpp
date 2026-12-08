/// @file EnumDriftDetector.cpp
/// @brief Implementation of live enum upper-bound discovery & probable-enum-shift diagnostics.

#include "EnumDriftDetector.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <cstdio>
#include <cstring>
#include <format>
#include <mutex>
#include <utility>

namespace CbNt::Testing
{
namespace
{
std::mutex g_alertMutex;
std::vector<EnumBoundAlert> g_alerts;

std::string EscapeJson(const std::string_view text)
{
    std::string out;
    out.reserve(text.size() + 8U);
    for (const char ch : text)
    {
        switch (ch)
        {
        case '"':
            out += "\\\"";
            break;
        case '\\':
            out += "\\\\";
            break;
        case '\n':
            out += "\\n";
            break;
        case '\r':
            out += "\\r";
            break;
        case '\t':
            out += "\\t";
            break;
        default:
            if (static_cast<unsigned char>(ch) < 0x20U)
            {
                out += std::format("\\u{:04X}", static_cast<unsigned char>(ch));
            }
            else
            {
                out.push_back(ch);
            }
            break;
        }
    }
    return out;
}

bool InvokeNtProbeSeh(
    const NtInfoProbeFn fn,
    const std::uint32_t infoClass,
    void* const buffer,
    const std::uint32_t bufferBytes,
    std::uint32_t* const outRetLen,
    void* const userCtx,
    std::uint32_t* const outStatus) noexcept
{
    __try
    {
        *outStatus = fn(infoClass, buffer, bufferBytes, outRetLen, userCtx);
        return true;
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        *outStatus = static_cast<std::uint32_t>(::GetExceptionCode());
        return false;
    }
}

bool InvokeWin32ProbeSeh(
    const Win32InfoProbeFn fn,
    const std::uint32_t infoClass,
    void* const buffer,
    const std::uint32_t bufferBytes,
    std::uint32_t* const outLastError,
    void* const userCtx,
    bool* const outOk) noexcept
{
    __try
    {
        *outOk = fn(infoClass, buffer, bufferBytes, outLastError, userCtx);
        return true;
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        *outOk = false;
        *outLastError = static_cast<std::uint32_t>(::GetExceptionCode());
        return false;
    }
}
} // namespace

bool IsAcceptedNtInfoClassStatus(const std::uint32_t status) noexcept
{
    // NTSTATUS codes that prove the kernel switch recognized the enum slot rather than rejecting it:
    switch (status)
    {
    case 0x00000000UL: // STATUS_SUCCESS
    case 0x00000105UL: // STATUS_MORE_ENTRIES
    case 0x80000002UL: // STATUS_DATATYPE_MISALIGNMENT
    case 0x80000005UL: // STATUS_BUFFER_OVERFLOW
    case 0x8000000DUL: // STATUS_PARTIAL_COPY
    case 0xC0000004UL: // STATUS_INFO_LENGTH_MISMATCH
    case 0xC0000022UL: // STATUS_ACCESS_DENIED
    case 0xC0000023UL: // STATUS_BUFFER_TOO_SMALL
    case 0xC0000061UL: // STATUS_PRIVILEGE_NOT_HELD
    case 0xC00000F1UL: // STATUS_INVALID_PARAMETER_3 (info class passed, buffer arg checked!)
    case 0xC00000F2UL: // STATUS_INVALID_PARAMETER_4
        return true;
    default:
        return false;
    }
}

bool IsAcceptedWin32InfoClassError(const bool callSucceeded, const std::uint32_t lastError) noexcept
{
    if (callSucceeded)
    {
        return true;
    }
    switch (lastError)
    {
    case ERROR_ACCESS_DENIED:        // 5
    case ERROR_BAD_LENGTH:           // 24
    case ERROR_INSUFFICIENT_BUFFER:  // 122
    case ERROR_MORE_DATA:            // 234
    case ERROR_PRIVILEGE_NOT_HELD:   // 1314
        return true;
    default:
        return false;
    }
}

bool IsProbableEnumShift(
    const std::uint64_t expectedCode,
    const std::uint64_t actualCode,
    const bool isWin32Error) noexcept
{
    if (expectedCode == actualCode)
    {
        return false;
    }
    if (isWin32Error)
    {
        const auto isEnumWin32 = [](const std::uint64_t c) noexcept -> bool
        {
            return c == ERROR_INVALID_PARAMETER ||
                   c == ERROR_BAD_LENGTH ||
                   c == ERROR_INSUFFICIENT_BUFFER ||
                   c == ERROR_CALL_NOT_IMPLEMENTED ||
                   c == ERROR_NOT_SUPPORTED ||
                   c == ERROR_MORE_DATA ||
                   c == ERROR_INVALID_FLAGS;
        };
        return isEnumWin32(expectedCode) || isEnumWin32(actualCode);
    }
    const auto isEnumNt = [](const std::uint64_t c) noexcept -> bool
    {
        const std::uint32_t s = static_cast<std::uint32_t>(c & 0xFFFFFFFFULL);
        return s == 0xC0000002UL || // STATUS_NOT_IMPLEMENTED
               s == 0xC0000003UL || // STATUS_INVALID_INFO_CLASS
               s == 0xC0000004UL || // STATUS_INFO_LENGTH_MISMATCH
               s == 0xC000000DUL || // STATUS_INVALID_PARAMETER
               s == 0xC0000023UL || // STATUS_BUFFER_TOO_SMALL
               s == 0xC00000BBUL || // STATUS_NOT_SUPPORTED
               s == 0x80000002UL || // STATUS_DATATYPE_MISALIGNMENT
               s == 0x80000005UL;   // STATUS_BUFFER_OVERFLOW
    };
    return isEnumNt(expectedCode) || isEnumNt(actualCode);
}

void RecordEnumBoundAlert(EnumBoundAlert alert)
{
    const std::scoped_lock lock{ g_alertMutex };
    for (const auto& existing : g_alerts)
    {
        if (existing.enumName == alert.enumName &&
            existing.apiName == alert.apiName &&
            existing.value == alert.value)
        {
            return;
        }
    }
    std::fprintf(
        stderr,
        "[ENUM_BOUND_ALERT] %s value=%u (> maxKnown=%u) accepted by %s (%s=0x%08X, reqBytes=%u) — update NtEnums.h / SDK catalog!\n",
        alert.enumName.c_str(),
        alert.value,
        alert.maxKnown,
        alert.apiName.c_str(),
        alert.isWin32Error ? "gle" : "ntstatus",
        alert.statusCode,
        alert.requiredBytes);
    g_alerts.push_back(std::move(alert));
}

std::vector<EnumBoundAlert> SnapshotEnumBoundAlerts()
{
    const std::scoped_lock lock{ g_alertMutex };
    return g_alerts;
}

void ClearEnumBoundAlerts()
{
    const std::scoped_lock lock{ g_alertMutex };
    g_alerts.clear();
}

std::string FormatEnumBoundAlertsJson()
{
    const auto alerts = SnapshotEnumBoundAlerts();
    if (alerts.empty())
    {
        return "[]";
    }
    std::string out = "[\n";
    for (std::size_t i = 0U; i < alerts.size(); ++i)
    {
        const auto& a = alerts[i];
        out += std::format(
            "    {{ \"enum\": \"{}\", \"api\": \"{}\", \"value\": {}, \"max_known\": {}, "
            "\"status_hex\": \"0x{:08X}\", \"required_bytes\": {}, \"is_win32_error\": {}, \"note\": \"{}\" }}{}\n",
            EscapeJson(a.enumName),
            EscapeJson(a.apiName),
            a.value,
            a.maxKnown,
            a.statusCode,
            a.requiredBytes,
            a.isWin32Error ? "true" : "false",
            EscapeJson(a.note),
            (i + 1U < alerts.size()) ? "," : "");
    }
    out += "  ]";
    return out;
}

EnumSweepResult SweepNtEnumUpperBound(
    const std::string_view enumName,
    const std::string_view apiName,
    const std::uint32_t maxKnown,
    const std::uint32_t margin,
    const NtInfoProbeFn probeFn,
    void* const userCtx)
{
    EnumSweepResult result{};
    alignas(16) std::array<std::uint8_t, 64U> scratch{};
    for (std::uint32_t offset = 1U; offset <= margin; ++offset)
    {
        const std::uint32_t val = maxKnown + offset;
        scratch.fill(0U);
        std::uint32_t retLen = 0U;
        std::uint32_t status = 0U;
        ++result.probedCount;
        if (!InvokeNtProbeSeh(probeFn, val, scratch.data(), static_cast<std::uint32_t>(scratch.size()), &retLen, userCtx, &status))
        {
            continue;
        }
        if (IsAcceptedNtInfoClassStatus(status))
        {
            result.anyAcceptedAboveMax = true;
            result.highestAccepted = val;
            ++result.alertsRaised;
            RecordEnumBoundAlert(EnumBoundAlert{
                .enumName = std::string{ enumName },
                .apiName = std::string{ apiName },
                .value = val,
                .maxKnown = maxKnown,
                .statusCode = status,
                .requiredBytes = retLen,
                .isWin32Error = false,
                .note = "New undocumented enum value accepted above cataloged NtEnums.h bound; inspect kernel switch table.",
            });
        }
    }
    return result;
}

EnumSweepResult SweepWin32EnumUpperBound(
    const std::string_view enumName,
    const std::string_view apiName,
    const std::uint32_t maxKnown,
    const std::uint32_t margin,
    const Win32InfoProbeFn probeFn,
    void* const userCtx)
{
    EnumSweepResult result{};
    alignas(16) std::array<std::uint8_t, 64U> scratch{};
    for (std::uint32_t offset = 1U; offset <= margin; ++offset)
    {
        const std::uint32_t val = maxKnown + offset;
        scratch.fill(0U);
        std::uint32_t lastErr = 0U;
        bool ok = false;
        ++result.probedCount;
        if (!InvokeWin32ProbeSeh(probeFn, val, scratch.data(), static_cast<std::uint32_t>(scratch.size()), &lastErr, userCtx, &ok))
        {
            continue;
        }
        if (IsAcceptedWin32InfoClassError(ok, lastErr))
        {
            result.anyAcceptedAboveMax = true;
            result.highestAccepted = val;
            ++result.alertsRaised;
            RecordEnumBoundAlert(EnumBoundAlert{
                .enumName = std::string{ enumName },
                .apiName = std::string{ apiName },
                .value = val,
                .maxKnown = maxKnown,
                .statusCode = ok ? 0U : lastErr,
                .requiredBytes = 0U,
                .isWin32Error = true,
                .note = "New Win32 enum value accepted above cataloged SDK bound; update enum catalog and tests.",
            });
        }
    }
    return result;
}

} // namespace CbNt::Testing
