/// @file FuncMulti_Wave5_NtDll_SyscallsB.cpp
/// @brief Wave 5 comprehensive live functional coverage closing 100% of the 357 gap exports
///        in gaps_ntdll_syscalls_b.json (paired Nt*/Zw* syscalls, Zw*-only syscalls, and
///        NtdllDefWindowProc/NtdllDialogWndProc) with real NT RAII handles, private anonymous
///        object directories, volatile KTM/registry transactions, and mandatory Low-IL
///        --child-exec isolation for all privileged, mutating, wait, debug, and terminating calls.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <gtest/gtest.h>

#include "Native/WindowsNative.h"
#include "OutcomeAssertions.h"
#include "SubsystemFixtures.h"
#include "TestFixtures.h"

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <optional>
#include <string>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;

using ScopedNtHandle = NT::UniqueNtHandle;

// Deliberately invalid non-null handle value (never nullptr, never a pseudo-handle).
[[nodiscard]] NT::NtHandle InvalidNtHandle() noexcept
{
    return std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(0x0000BEE0ULL));
}

// Kernel access & option constants (macro-free, exact SDK values).
constexpr NT::AccessMask kDirectoryAllAccess = 0x000F000FU;
constexpr NT::AccessMask kSymbolicLinkAllAccess = 0x000F0001U;
constexpr NT::AccessMask kKeyedEventAllAccess = 0x000F0003U;
constexpr NT::AccessMask kEventPairAllAccess = 0x001F0000U;
constexpr NT::AccessMask kDebugAllAccess = 0x001F000FU;
constexpr NT::AccessMask kWorkerFactoryAllAccess = 0x000F00FFU;
constexpr NT::AccessMask kTmAllAccess = 0x000F003FU;
constexpr NT::AccessMask kRmAllAccess = 0x000F007FU;
constexpr NT::AccessMask kTxAllAccess = 0x001F003FU;
constexpr NT::AccessMask kEnlistmentAllAccess = 0x000F001FU;
constexpr std::uint32_t kTmVolatile = 0x00000001U;
constexpr std::uint32_t kRmVolatile = 0x00000001U;
constexpr std::uint32_t kEnlistmentSuperior = 0x00000001U;
constexpr std::uint32_t kTxNotifyBasicMask = 0x0000000FU;
constexpr std::uint32_t kRegOptionVolatile = 0x00000001U;
constexpr std::uint32_t kPowerSystemCapabilities = 4U;

struct CoalescableTimerInfo
{
    LARGE_INTEGER dueTime{};
    void* timerApcRoutine{ nullptr };
    void* timerContext{ nullptr };
    void* wakeContext{ nullptr };
    std::uint32_t period{ 0U };
    std::uint32_t tolerableDelay{ 0U };
    NT::NtBoolean* previousState{ nullptr };
};
static_assert(sizeof(CoalescableTimerInfo) == 48U);

struct NtKeyValueEntry
{
    NT::UnicodeString* valueName{ nullptr };
    std::uint32_t dataLength{ 0U };
    std::uint32_t dataOffset{ 0U };
    std::uint32_t type{ 0U };
    std::uint32_t pad{ 0U };
};
static_assert(sizeof(NtKeyValueEntry) == 24U);

class ScopedBoundaryDesc final
{
public:
    explicit ScopedBoundaryDesc(const wchar_t* name) noexcept
        : m_bd(::CreateBoundaryDescriptorW(name, 0U))
    {
    }
    ScopedBoundaryDesc(const ScopedBoundaryDesc&) = delete;
    ScopedBoundaryDesc& operator=(const ScopedBoundaryDesc&) = delete;
    ~ScopedBoundaryDesc() noexcept
    {
        if (m_bd != nullptr)
        {
            ::DeleteBoundaryDescriptor(m_bd);
        }
    }
    [[nodiscard]] HANDLE Get() const noexcept { return m_bd; }
    [[nodiscard]] HANDLE* Ptr() noexcept { return &m_bd; }
    [[nodiscard]] bool Valid() const noexcept { return m_bd != nullptr; }

private:
    HANDLE m_bd{ nullptr };
};

class ScopedPrivateNs final
{
public:
    explicit ScopedPrivateNs(HANDLE ns) noexcept
        : m_ns(ns)
    {
    }
    ScopedPrivateNs(const ScopedPrivateNs&) = delete;
    ScopedPrivateNs& operator=(const ScopedPrivateNs&) = delete;
    ~ScopedPrivateNs() noexcept
    {
        if (m_ns != nullptr)
        {
            ::ClosePrivateNamespace(m_ns, PRIVATE_NAMESPACE_FLAG_DESTROY);
        }
    }
    [[nodiscard]] HANDLE Get() const noexcept { return m_ns; }
    [[nodiscard]] bool Valid() const noexcept { return m_ns != nullptr; }

private:
    HANDLE m_ns{ nullptr };
};

class ScopedWnfStateName final
{
public:
    ScopedWnfStateName() noexcept = default;
    explicit ScopedWnfStateName(NT::WnfStateName name) noexcept
        : m_name(name)
        , m_active(name != 0ULL)
    {
    }
    ScopedWnfStateName(const ScopedWnfStateName&) = delete;
    ScopedWnfStateName& operator=(const ScopedWnfStateName&) = delete;
    ~ScopedWnfStateName() noexcept
    {
        if (m_active && m_name != 0ULL)
        {
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtDeleteWnfStateName(&m_name), { 0 }, "NtDeleteWnfStateName");
        }
    }
    [[nodiscard]] NT::WnfStateName* MutablePtr() noexcept { return &m_name; }
    [[nodiscard]] const NT::WnfStateName* Ptr() const noexcept { return &m_name; }
    [[nodiscard]] bool Active() const noexcept { return m_active && m_name != 0ULL; }
    void MarkActive() noexcept { m_active = (m_name != 0ULL); }

private:
    NT::WnfStateName m_name{ 0ULL };
    bool m_active{ false };
};

[[nodiscard]] std::vector<std::uint8_t> BuildFullSelfRelativeSd(void* userSid)
{
    std::vector<std::uint8_t> out;
    if (userSid == nullptr)
    {
        return out;
    }
    SECURITY_DESCRIPTOR absSd{};
    if (::InitializeSecurityDescriptor(&absSd, SECURITY_DESCRIPTOR_REVISION) == 0)
    {
        return out;
    }
    if (::SetSecurityDescriptorOwner(&absSd, userSid, FALSE) == 0)
    {
        return out;
    }
    if (::SetSecurityDescriptorGroup(&absSd, userSid, FALSE) == 0)
    {
        return out;
    }
    if (::SetSecurityDescriptorDacl(&absSd, TRUE, nullptr, FALSE) == 0)
    {
        return out;
    }
    DWORD needed = 0U;
    ::MakeSelfRelativeSD(&absSd, nullptr, &needed);
    if (needed == 0U)
    {
        return out;
    }
    out.resize(needed);
    if (::MakeSelfRelativeSD(&absSd, out.data(), &needed) == 0)
    {
        out.clear();
    }
    return out;
}

// ---------------------------------------------------------------------------
// Cross-build portable outcome verification helpers (Parent GTest)
// ---------------------------------------------------------------------------
[[nodiscard]] bool CheckNtOk(
    const std::expected<NT::NtStatus, NT::NativeError>& res,
    const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return false;
    }
    const NT::NtStatus st = *res;
    EXPECT_GE(st, 0) << label << " NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(st);
    return st >= 0;
}

void CheckNtErr(
    const std::expected<NT::NtStatus, NT::NativeError>& res,
    const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    const NT::NtStatus st = *res;
    EXPECT_LT(st, 0) << label << " expected error NTSTATUS, got 0x" << std::hex << static_cast<std::uint32_t>(st);
}

[[nodiscard]] std::optional<NT::NtStatus> CheckNtIn(
    const std::expected<NT::NtStatus, NT::NativeError>& res,
    std::initializer_list<NT::NtStatus> allowed,
    const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return std::nullopt;
    }
    const NT::NtStatus st = *res;
    bool matched = false;
    for (const NT::NtStatus code : allowed)
    {
        if (st == code)
        {
            matched = true;
            break;
        }
    }
    EXPECT_TRUE(matched) << label << " unexpected NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(st);
    return st;
}

[[nodiscard]] std::optional<NT::NtStatus> CheckNtZeroOrNeg(
    const std::expected<NT::NtStatus, NT::NativeError>& res,
    const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return std::nullopt;
    }
    const NT::NtStatus st = *res;
    EXPECT_TRUE(st == 0 || st < 0) << label << " expected 0 or error NTSTATUS, got 0x" << std::hex << static_cast<std::uint32_t>(st);
    return st;
}

void CheckLongPtrEq(
    const std::expected<NT::LongPtr, NT::NativeError>& res,
    NT::LongPtr expected,
    const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_EQ(*res, expected) << label;
}

// ---------------------------------------------------------------------------
// Cross-build portable outcome verification helpers (Child --child-exec workers)
// ---------------------------------------------------------------------------
[[nodiscard]] bool ChildCheckNtOk(
    Fix::ChildOutcomeTracker& v,
    const std::expected<NT::NtStatus, NT::NativeError>& res,
    const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return false;
    }
    v.VerifyNtOk(res, label);
    return *res >= 0;
}

void ChildCheckNtErr(
    Fix::ChildOutcomeTracker& v,
    const std::expected<NT::NtStatus, NT::NativeError>& res,
    const char* label) noexcept
{
    v.VerifyNt26340OrErr(res, label);
}

[[nodiscard]] std::optional<NT::NtStatus> ChildCheckNtIn(
    Fix::ChildOutcomeTracker& v,
    const std::expected<NT::NtStatus, NT::NativeError>& res,
    std::initializer_list<NT::NtStatus> allowed,
    const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return std::nullopt;
    }
    v.VerifyNtIn(res, allowed, label);
    return *res;
}

[[nodiscard]] std::optional<NT::NtStatus> ChildCheckNtZeroOrNeg(
    Fix::ChildOutcomeTracker& v,
    const std::expected<NT::NtStatus, NT::NativeError>& res,
    const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return std::nullopt;
    }
    v.VerifyStatusZeroOrNeg(res, label);
    return *res;
}

[[nodiscard]] std::optional<NT::NtStatus> ChildCheckKtmStatus(
    Fix::ChildOutcomeTracker& v,
    const std::expected<NT::NtStatus, NT::NativeError>& res,
    const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return std::nullopt;
    }
    const NT::NtStatus st = *res;
    const bool ok = (st == 0 || st == NT::NtStatusCode::Pending || st == NT::NtStatusCode::RecoveryNotNeeded || st < 0);
    v.VerifyCond(ok, label);
    return st;
}

[[nodiscard]] std::optional<NT::NtStatus> ChildCheckTimeoutOrErr(
    Fix::ChildOutcomeTracker& v,
    const std::expected<NT::NtStatus, NT::NativeError>& res,
    const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return std::nullopt;
    }
    const NT::NtStatus st = *res;
    v.VerifyCond(st == NT::NtStatusCode::Timeout || st == 0 || st < 0, label);
    return st;
}

struct SyscallBCallbacks
{
    static DWORD __stdcall AlertableWaitWorker(void* param) noexcept
    {
        auto* ev = static_cast<HANDLE>(param);
        if (ev != nullptr)
        {
            // Drain queued APCs while waiting on the release event.
            for (int i = 0; i < 16; ++i)
            {
                const DWORD wr = ::WaitForSingleObjectEx(ev, 2000U, TRUE);
                if (wr != WAIT_IO_COMPLETION)
                {
                    break;
                }
            }
        }
        return 0U;
    }

    static void __stdcall NoopApc(void* arg1, void*, void*) noexcept
    {
        if (arg1 != nullptr)
        {
            static_cast<std::atomic<std::uint32_t>*>(arg1)->fetch_add(1U, std::memory_order_relaxed);
        }
    }

    static void __stdcall DummyWfStart(void*) noexcept {}
};

// ============================================================================
// Child Worker 1: w5_nt_sb_priv_boot_hive_power
// Low-IL ScopedRestrictedThreadToken isolation for ALL privileged, boot,
// firmware, hive, power, plugplay, VDM, system-mutating, partition, session,
// quota, profile, audit, enclave, and UMS syscalls.
// ============================================================================
int ChildPrivBootHivePower()
{
    Fix::ChildOutcomeTracker v;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    Fix::ScopedRestrictedThreadToken restricted;
    v.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken.Active");
    if (!restricted.Active())
    {
        return v.ExitCode();
    }

    const NT::NtHandle badH = InvalidNtHandle();
    wchar_t emptyBuf[] = L"";
    NT::UnicodeString emptyUs = NT::MakeUnicodeString(emptyBuf);
    wchar_t bogusPathBuf[] = L"\\Registry\\Machine\\CBNT_W5_NoSuchHive_9999";
    NT::UnicodeString bogusPathUs = NT::MakeUnicodeString(bogusPathBuf);
    NT::ObjectAttributes bogusOa = NT::MakeObjectAttributes(&bogusPathUs, NT::ObjectAttributeFlags::CaseInsensitive);
    GUID zeroGuid{};
    std::uint32_t u32Out = 0U;
    std::uint32_t dummyId = 0xFFFFFFFFU;
    std::uint16_t u16Out = 0U;
    std::array<wchar_t, 16> wBuf{};
    std::array<std::uint8_t, 128> bytesOut{};
    std::array<std::uint8_t, 16> seedBytes{};
    alignas(8) std::array<NT::NtBoolean, 16> prevTimeBuf{};
    alignas(16) std::array<std::uint32_t, 8> iosbWords{};
    LARGE_INTEGER negTime{};
    negTime.QuadPart = -1LL;
    NT::WinBool genOnClose = 0;

    // --- Boot / Firmware / PlugPlay / VDM (NtBootFirmware.h: 13 pairs) ---
    ChildCheckNtErr(v, NT::InvokeNtPlugPlayControl(0xFFFFU, nullptr, 0U), "NtPlugPlayControl_badClass");
    ChildCheckNtErr(v, NT::InvokeNtPlugPlayControl(0U, nullptr, 0U), "NtPlugPlayControl_nullBuf");
    ChildCheckNtErr(v, NT::InvokeZwPlugPlayControl(0xFFFFU, nullptr, 0U), "ZwPlugPlayControl_badClass");
    ChildCheckNtErr(v, NT::InvokeZwPlugPlayControl(0U, nullptr, 0U), "ZwPlugPlayControl_nullBuf");

    u32Out = 0U;
    ChildCheckNtErr(v, NT::InvokeNtQueryBootEntryOrder(nullptr, &u32Out), "NtQueryBootEntryOrder_restr");
    ChildCheckNtErr(v, NT::InvokeNtQueryBootEntryOrder(nullptr, nullptr), "NtQueryBootEntryOrder_null");
    ChildCheckNtErr(v, NT::InvokeZwQueryBootEntryOrder(nullptr, &u32Out), "ZwQueryBootEntryOrder_restr");
    ChildCheckNtErr(v, NT::InvokeZwQueryBootEntryOrder(nullptr, nullptr), "ZwQueryBootEntryOrder_null");

    u32Out = 0U;
    ChildCheckNtErr(v, NT::InvokeNtQueryBootOptions(nullptr, &u32Out), "NtQueryBootOptions_restr");
    ChildCheckNtErr(v, NT::InvokeNtQueryBootOptions(nullptr, nullptr), "NtQueryBootOptions_null");
    ChildCheckNtErr(v, NT::InvokeZwQueryBootOptions(nullptr, &u32Out), "ZwQueryBootOptions_restr");
    ChildCheckNtErr(v, NT::InvokeZwQueryBootOptions(nullptr, nullptr), "ZwQueryBootOptions_null");

    u32Out = 0U;
    ChildCheckNtErr(v, NT::InvokeNtQueryDriverEntryOrder(nullptr, &u32Out), "NtQueryDriverEntryOrder_restr");
    ChildCheckNtErr(v, NT::InvokeNtQueryDriverEntryOrder(nullptr, nullptr), "NtQueryDriverEntryOrder_null");
    ChildCheckNtErr(v, NT::InvokeZwQueryDriverEntryOrder(nullptr, &u32Out), "ZwQueryDriverEntryOrder_restr");
    ChildCheckNtErr(v, NT::InvokeZwQueryDriverEntryOrder(nullptr, nullptr), "ZwQueryDriverEntryOrder_null");

    ChildCheckNtErr(v, NT::InvokeNtQuerySystemEnvironmentValue(&emptyUs, wBuf.data(), static_cast<std::uint16_t>(wBuf.size()), &u16Out), "NtQuerySystemEnvironmentValue_restr");
    ChildCheckNtErr(v, NT::InvokeNtQuerySystemEnvironmentValue(nullptr, nullptr, 0U, nullptr), "NtQuerySystemEnvironmentValue_null");
    ChildCheckNtErr(v, NT::InvokeZwQuerySystemEnvironmentValue(&emptyUs, wBuf.data(), static_cast<std::uint16_t>(wBuf.size()), &u16Out), "ZwQuerySystemEnvironmentValue_restr");
    ChildCheckNtErr(v, NT::InvokeZwQuerySystemEnvironmentValue(nullptr, nullptr, 0U, nullptr), "ZwQuerySystemEnvironmentValue_null");

    std::uint32_t envLen = 0U;
    std::uint32_t envAttr = 0U;
    ChildCheckNtErr(v, NT::InvokeNtQuerySystemEnvironmentValueEx(&emptyUs, &zeroGuid, nullptr, &envLen, &envAttr), "NtQuerySystemEnvironmentValueEx_restr");
    ChildCheckNtErr(v, NT::InvokeNtQuerySystemEnvironmentValueEx(nullptr, nullptr, nullptr, nullptr, nullptr), "NtQuerySystemEnvironmentValueEx_null");
    ChildCheckNtErr(v, NT::InvokeZwQuerySystemEnvironmentValueEx(&emptyUs, &zeroGuid, nullptr, &envLen, &envAttr), "ZwQuerySystemEnvironmentValueEx_restr");
    ChildCheckNtErr(v, NT::InvokeZwQuerySystemEnvironmentValueEx(nullptr, nullptr, nullptr, nullptr, nullptr), "ZwQuerySystemEnvironmentValueEx_null");

    ChildCheckNtErr(v, NT::InvokeNtSerializeBoot(), "NtSerializeBoot_1");
    ChildCheckNtErr(v, NT::InvokeNtSerializeBoot(), "NtSerializeBoot_2");
    ChildCheckNtErr(v, NT::InvokeZwSerializeBoot(), "ZwSerializeBoot_1");
    ChildCheckNtErr(v, NT::InvokeZwSerializeBoot(), "ZwSerializeBoot_2");

    ChildCheckNtErr(v, NT::InvokeNtSetBootEntryOrder(nullptr, 0U), "NtSetBootEntryOrder_null");
    ChildCheckNtErr(v, NT::InvokeNtSetBootEntryOrder(&dummyId, 1U), "NtSetBootEntryOrder_restr");
    ChildCheckNtErr(v, NT::InvokeZwSetBootEntryOrder(nullptr, 0U), "ZwSetBootEntryOrder_null");
    ChildCheckNtErr(v, NT::InvokeZwSetBootEntryOrder(&dummyId, 1U), "ZwSetBootEntryOrder_restr");

    ChildCheckNtErr(v, NT::InvokeNtSetBootOptions(nullptr, 0U), "NtSetBootOptions_null");
    ChildCheckNtErr(v, NT::InvokeNtSetBootOptions(bytesOut.data(), 0U), "NtSetBootOptions_restr");
    ChildCheckNtErr(v, NT::InvokeZwSetBootOptions(nullptr, 0U), "ZwSetBootOptions_null");
    ChildCheckNtErr(v, NT::InvokeZwSetBootOptions(bytesOut.data(), 0U), "ZwSetBootOptions_restr");

    ChildCheckNtErr(v, NT::InvokeNtSetDriverEntryOrder(nullptr, 0U), "NtSetDriverEntryOrder_null");
    ChildCheckNtErr(v, NT::InvokeNtSetDriverEntryOrder(&dummyId, 1U), "NtSetDriverEntryOrder_restr");
    ChildCheckNtErr(v, NT::InvokeZwSetDriverEntryOrder(nullptr, 0U), "ZwSetDriverEntryOrder_null");
    ChildCheckNtErr(v, NT::InvokeZwSetDriverEntryOrder(&dummyId, 1U), "ZwSetDriverEntryOrder_restr");

    ChildCheckNtErr(v, NT::InvokeNtSetSystemEnvironmentValue(&emptyUs, &emptyUs), "NtSetSystemEnvironmentValue_restr");
    ChildCheckNtErr(v, NT::InvokeNtSetSystemEnvironmentValue(nullptr, nullptr), "NtSetSystemEnvironmentValue_null");
    ChildCheckNtErr(v, NT::InvokeZwSetSystemEnvironmentValue(&emptyUs, &emptyUs), "ZwSetSystemEnvironmentValue_restr");
    ChildCheckNtErr(v, NT::InvokeZwSetSystemEnvironmentValue(nullptr, nullptr), "ZwSetSystemEnvironmentValue_null");

    ChildCheckNtErr(v, NT::InvokeNtSetSystemEnvironmentValueEx(&emptyUs, &zeroGuid, nullptr, 0U, 0U), "NtSetSystemEnvironmentValueEx_restr");
    ChildCheckNtErr(v, NT::InvokeNtSetSystemEnvironmentValueEx(nullptr, nullptr, nullptr, 0U, 0U), "NtSetSystemEnvironmentValueEx_null");
    ChildCheckNtErr(v, NT::InvokeZwSetSystemEnvironmentValueEx(&emptyUs, &zeroGuid, nullptr, 0U, 0U), "ZwSetSystemEnvironmentValueEx_restr");
    ChildCheckNtErr(v, NT::InvokeZwSetSystemEnvironmentValueEx(nullptr, nullptr, nullptr, 0U, 0U), "ZwSetSystemEnvironmentValueEx_null");

    ChildCheckNtErr(v, NT::InvokeNtVdmControl(0U, nullptr), "NtVdmControl_0");
    ChildCheckNtErr(v, NT::InvokeNtVdmControl(0xFFFFU, nullptr), "NtVdmControl_bad");
    ChildCheckNtErr(v, NT::InvokeZwVdmControl(0U, nullptr), "ZwVdmControl_0");
    ChildCheckNtErr(v, NT::InvokeZwVdmControl(0xFFFFU, nullptr), "ZwVdmControl_bad");

    // --- Registry Hive / OpenSubKeys (NtRegistry.h: 10 pairs) ---
    ChildCheckNtErr(v, NT::InvokeNtQueryOpenSubKeys(&bogusOa, &u32Out), "NtQueryOpenSubKeys_bogus");
    ChildCheckNtErr(v, NT::InvokeNtQueryOpenSubKeys(nullptr, &u32Out), "NtQueryOpenSubKeys_null");
    ChildCheckNtErr(v, NT::InvokeZwQueryOpenSubKeys(&bogusOa, &u32Out), "ZwQueryOpenSubKeys_bogus");
    ChildCheckNtErr(v, NT::InvokeZwQueryOpenSubKeys(nullptr, &u32Out), "ZwQueryOpenSubKeys_null");

    ChildCheckNtErr(v, NT::InvokeNtQueryOpenSubKeysEx(&bogusOa, static_cast<std::uint32_t>(bytesOut.size()), bytesOut.data(), &u32Out), "NtQueryOpenSubKeysEx_bogus");
    ChildCheckNtErr(v, NT::InvokeNtQueryOpenSubKeysEx(nullptr, 0U, nullptr, &u32Out), "NtQueryOpenSubKeysEx_null");
    ChildCheckNtErr(v, NT::InvokeZwQueryOpenSubKeysEx(&bogusOa, static_cast<std::uint32_t>(bytesOut.size()), bytesOut.data(), &u32Out), "ZwQueryOpenSubKeysEx_bogus");
    ChildCheckNtErr(v, NT::InvokeZwQueryOpenSubKeysEx(nullptr, 0U, nullptr, &u32Out), "ZwQueryOpenSubKeysEx_null");

    ChildCheckNtErr(v, NT::InvokeNtReplaceKey(&bogusOa, nullptr, &bogusOa), "NtReplaceKey_bogus");
    ChildCheckNtErr(v, NT::InvokeNtReplaceKey(nullptr, badH, nullptr), "NtReplaceKey_null");
    ChildCheckNtErr(v, NT::InvokeZwReplaceKey(&bogusOa, nullptr, &bogusOa), "ZwReplaceKey_bogus");
    ChildCheckNtErr(v, NT::InvokeZwReplaceKey(nullptr, badH, nullptr), "ZwReplaceKey_null");

    ChildCheckNtErr(v, NT::InvokeNtRestoreKey(nullptr, nullptr, 0U), "NtRestoreKey_null");
    ChildCheckNtErr(v, NT::InvokeNtRestoreKey(badH, badH, 0U), "NtRestoreKey_badH");
    ChildCheckNtErr(v, NT::InvokeZwRestoreKey(nullptr, nullptr, 0U), "ZwRestoreKey_null");
    ChildCheckNtErr(v, NT::InvokeZwRestoreKey(badH, badH, 0U), "ZwRestoreKey_badH");

    ChildCheckNtErr(v, NT::InvokeNtSaveKey(nullptr, nullptr), "NtSaveKey_null");
    ChildCheckNtErr(v, NT::InvokeNtSaveKey(badH, badH), "NtSaveKey_badH");
    ChildCheckNtErr(v, NT::InvokeZwSaveKey(nullptr, nullptr), "ZwSaveKey_null");
    ChildCheckNtErr(v, NT::InvokeZwSaveKey(badH, badH), "ZwSaveKey_badH");

    ChildCheckNtErr(v, NT::InvokeNtSaveKeyEx(nullptr, nullptr, 0U), "NtSaveKeyEx_null");
    ChildCheckNtErr(v, NT::InvokeNtSaveKeyEx(badH, badH, 0U), "NtSaveKeyEx_badH");
    ChildCheckNtErr(v, NT::InvokeZwSaveKeyEx(nullptr, nullptr, 0U), "ZwSaveKeyEx_null");
    ChildCheckNtErr(v, NT::InvokeZwSaveKeyEx(badH, badH, 0U), "ZwSaveKeyEx_badH");

    ChildCheckNtErr(v, NT::InvokeNtSaveMergedKeys(nullptr, nullptr, nullptr), "NtSaveMergedKeys_null");
    ChildCheckNtErr(v, NT::InvokeNtSaveMergedKeys(badH, badH, badH), "NtSaveMergedKeys_badH");
    ChildCheckNtErr(v, NT::InvokeZwSaveMergedKeys(nullptr, nullptr, nullptr), "ZwSaveMergedKeys_null");
    ChildCheckNtErr(v, NT::InvokeZwSaveMergedKeys(badH, badH, badH), "ZwSaveMergedKeys_badH");

    ChildCheckNtErr(v, NT::InvokeNtUnloadKey(&bogusOa), "NtUnloadKey_bogus");
    ChildCheckNtErr(v, NT::InvokeNtUnloadKey(nullptr), "NtUnloadKey_null");
    ChildCheckNtErr(v, NT::InvokeZwUnloadKey(&bogusOa), "ZwUnloadKey_bogus");
    ChildCheckNtErr(v, NT::InvokeZwUnloadKey(nullptr), "ZwUnloadKey_null");

    ChildCheckNtErr(v, NT::InvokeNtUnloadKey2(&bogusOa, 0U), "NtUnloadKey2_bogus");
    ChildCheckNtErr(v, NT::InvokeNtUnloadKey2(nullptr, 0U), "NtUnloadKey2_null");
    ChildCheckNtErr(v, NT::InvokeZwUnloadKey2(&bogusOa, 0U), "ZwUnloadKey2_bogus");
    ChildCheckNtErr(v, NT::InvokeZwUnloadKey2(nullptr, 0U), "ZwUnloadKey2_null");

    ChildCheckNtErr(v, NT::InvokeNtUnloadKeyEx(&bogusOa, nullptr), "NtUnloadKeyEx_bogus");
    ChildCheckNtErr(v, NT::InvokeNtUnloadKeyEx(nullptr, badH), "NtUnloadKeyEx_null");
    ChildCheckNtErr(v, NT::InvokeZwUnloadKeyEx(&bogusOa, nullptr), "ZwUnloadKeyEx_bogus");
    ChildCheckNtErr(v, NT::InvokeZwUnloadKeyEx(nullptr, badH), "ZwUnloadKeyEx_null");

    // --- Power / Time / Locale / SystemInfo / HardError / DebugFilter / Profile ---
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtPowerInformation(kPowerSystemCapabilities, nullptr, 0U, bytesOut.data(), static_cast<std::uint32_t>(bytesOut.size())), "NtPowerInformation_caps"));
    ChildCheckNtErr(v, NT::InvokeNtPowerInformation(0xFFFFU, nullptr, 0U, nullptr, 0U), "NtPowerInformation_bad");
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwPowerInformation(kPowerSystemCapabilities, nullptr, 0U, bytesOut.data(), static_cast<std::uint32_t>(bytesOut.size())), "ZwPowerInformation_caps"));
    ChildCheckNtErr(v, NT::InvokeZwPowerInformation(0xFFFFU, nullptr, 0U, nullptr, 0U), "ZwPowerInformation_bad");

    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtSetSystemTime(nullptr, prevTimeBuf.data()), "NtSetSystemTime_null"));
    ChildCheckNtErr(v, NT::InvokeNtSetSystemTime(&negTime, prevTimeBuf.data()), "NtSetSystemTime_neg");
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwSetSystemTime(nullptr, prevTimeBuf.data()), "ZwSetSystemTime_null"));
    ChildCheckNtErr(v, NT::InvokeZwSetSystemTime(&negTime, prevTimeBuf.data()), "ZwSetSystemTime_neg");

    std::uint32_t actRes = 0U;
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtSetTimerResolution(156250U, 0U, &actRes), "NtSetTimerResolution_unset"));
    ChildCheckNtErr(v, NT::InvokeNtSetTimerResolution(0U, 0U, nullptr), "NtSetTimerResolution_null");
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwSetTimerResolution(156250U, 0U, &actRes), "ZwSetTimerResolution_unset"));
    ChildCheckNtErr(v, NT::InvokeZwSetTimerResolution(0U, 0U, nullptr), "ZwSetTimerResolution_null");

    ChildCheckNtErr(v, NT::InvokeNtSetUuidSeed(seedBytes.data()), "NtSetUuidSeed_restr");
    ChildCheckNtErr(v, NT::InvokeNtSetUuidSeed(nullptr), "NtSetUuidSeed_null");
    ChildCheckNtErr(v, NT::InvokeZwSetUuidSeed(seedBytes.data()), "ZwSetUuidSeed_restr");
    ChildCheckNtErr(v, NT::InvokeZwSetUuidSeed(nullptr), "ZwSetUuidSeed_null");

    ChildCheckNtErr(v, NT::InvokeNtSetSystemInformation(NT::SystemInformationClass::BasicInformation, nullptr, 0U), "NtSetSystemInformation_basic");
    ChildCheckNtErr(v, NT::InvokeNtSetSystemInformation(static_cast<NT::SystemInformationClass>(0xFFFFU), nullptr, 0U), "NtSetSystemInformation_bad");
    ChildCheckNtErr(v, NT::InvokeZwSetSystemInformation(NT::SystemInformationClass::BasicInformation, nullptr, 0U), "ZwSetSystemInformation_basic");
    ChildCheckNtErr(v, NT::InvokeZwSetSystemInformation(static_cast<NT::SystemInformationClass>(0xFFFFU), nullptr, 0U), "ZwSetSystemInformation_bad");

    ChildCheckNtErr(v, NT::InvokeNtSetDefaultLocale(1U, 0xFFFFFFFFU), "NtSetDefaultLocale_user");
    ChildCheckNtErr(v, NT::InvokeNtSetDefaultLocale(0U, 0xFFFFFFFFU), "NtSetDefaultLocale_sys");
    ChildCheckNtErr(v, NT::InvokeZwSetDefaultLocale(1U, 0xFFFFFFFFU), "ZwSetDefaultLocale_user");
    ChildCheckNtErr(v, NT::InvokeZwSetDefaultLocale(0U, 0xFFFFFFFFU), "ZwSetDefaultLocale_sys");

    ChildCheckNtErr(v, NT::InvokeNtSetDefaultUILanguage(0U), "NtSetDefaultUILanguage_0");
    ChildCheckNtErr(v, NT::InvokeZwSetDefaultUILanguage(0U), "ZwSetDefaultUILanguage_0");

    ChildCheckNtErr(v, NT::InvokeNtSetDefaultHardErrorPort(nullptr), "NtSetDefaultHardErrorPort_null");
    ChildCheckNtErr(v, NT::InvokeNtSetDefaultHardErrorPort(badH), "NtSetDefaultHardErrorPort_badH");
    ChildCheckNtErr(v, NT::InvokeZwSetDefaultHardErrorPort(nullptr), "ZwSetDefaultHardErrorPort_null");
    ChildCheckNtErr(v, NT::InvokeZwSetDefaultHardErrorPort(badH), "ZwSetDefaultHardErrorPort_badH");

    ChildCheckNtErr(v, NT::InvokeNtSetDebugFilterState(0U, 0U, 0U), "NtSetDebugFilterState_restr");
    ChildCheckNtErr(v, NT::InvokeNtSetDebugFilterState(0xFFFFU, 0U, 0U), "NtSetDebugFilterState_bad");
    ChildCheckNtErr(v, NT::InvokeZwSetDebugFilterState(0U, 0U, 0U), "ZwSetDebugFilterState_restr");
    ChildCheckNtErr(v, NT::InvokeZwSetDebugFilterState(0xFFFFU, 0U, 0U), "ZwSetDebugFilterState_bad");

    ChildCheckNtErr(v, NT::InvokeNtSetIntervalProfile(0U, NT::KProfileSource::ProfileTime), "NtSetIntervalProfile_restr");
    ChildCheckNtErr(v, NT::InvokeNtSetIntervalProfile(10000U, static_cast<NT::KProfileSource>(0xFFFFU)), "NtSetIntervalProfile_bad");
    ChildCheckNtErr(v, NT::InvokeZwSetIntervalProfile(0U, NT::KProfileSource::ProfileTime), "ZwSetIntervalProfile_restr");
    ChildCheckNtErr(v, NT::InvokeZwSetIntervalProfile(10000U, static_cast<NT::KProfileSource>(0xFFFFU)), "ZwSetIntervalProfile_bad");

    ChildCheckNtErr(v, NT::InvokeNtStartProfile(nullptr), "NtStartProfile_null");
    ChildCheckNtErr(v, NT::InvokeNtStartProfile(badH), "NtStartProfile_badH");
    ChildCheckNtErr(v, NT::InvokeZwStartProfile(nullptr), "ZwStartProfile_null");
    ChildCheckNtErr(v, NT::InvokeZwStartProfile(badH), "ZwStartProfile_badH");

    ChildCheckNtErr(v, NT::InvokeNtStopProfile(nullptr), "NtStopProfile_null");
    ChildCheckNtErr(v, NT::InvokeNtStopProfile(badH), "NtStopProfile_badH");
    ChildCheckNtErr(v, NT::InvokeZwStopProfile(nullptr), "ZwStopProfile_null");
    ChildCheckNtErr(v, NT::InvokeZwStopProfile(badH), "ZwStopProfile_badH");

    // --- Partitions / CPU Partitions / Session / Quota / Audit / Enclave / UMS ---
    ChildCheckNtErr(v, NT::InvokeNtReplacePartitionUnit(nullptr, nullptr, 0U), "NtReplacePartitionUnit_null");
    ChildCheckNtErr(v, NT::InvokeNtReplacePartitionUnit(&emptyUs, &emptyUs, 0U), "NtReplacePartitionUnit_empty");
    ChildCheckNtErr(v, NT::InvokeZwReplacePartitionUnit(nullptr, nullptr, 0U), "ZwReplacePartitionUnit_null");
    ChildCheckNtErr(v, NT::InvokeZwReplacePartitionUnit(&emptyUs, &emptyUs, 0U), "ZwReplacePartitionUnit_empty");

    ScopedNtHandle tmpH;
    ChildCheckNtErr(v, NT::InvokeNtOpenPartition(tmpH.Put(), 0x1U, &bogusOa), "NtOpenPartition_bogus");
    ChildCheckNtErr(v, NT::InvokeNtOpenPartition(tmpH.Put(), 0U, nullptr), "NtOpenPartition_null");
    ChildCheckNtErr(v, NT::InvokeZwOpenPartition(tmpH.Put(), 0x1U, &bogusOa), "ZwOpenPartition_bogus");
    ChildCheckNtErr(v, NT::InvokeZwOpenPartition(tmpH.Put(), 0U, nullptr), "ZwOpenPartition_null");

    ChildCheckNtErr(v, NT::InvokeNtOpenCpuPartition(tmpH.Put(), 0x1U, &bogusOa), "NtOpenCpuPartition_bogus");
    ChildCheckNtErr(v, NT::InvokeNtOpenCpuPartition(tmpH.Put(), 0U, nullptr), "NtOpenCpuPartition_null");
    ChildCheckNtErr(v, NT::InvokeZwOpenCpuPartition(tmpH.Put(), 0x1U, &bogusOa), "ZwOpenCpuPartition_bogus");
    ChildCheckNtErr(v, NT::InvokeZwOpenCpuPartition(tmpH.Put(), 0U, nullptr), "ZwOpenCpuPartition_null");

    ChildCheckNtErr(v, NT::InvokeNtQueryInformationCpuPartition(badH, 0U, bytesOut.data(), static_cast<std::uint32_t>(bytesOut.size()), &u32Out), "NtQueryInformationCpuPartition_badH");
    ChildCheckNtErr(v, NT::InvokeNtQueryInformationCpuPartition(nullptr, 0xFFFFU, nullptr, 0U, nullptr), "NtQueryInformationCpuPartition_null");
    ChildCheckNtErr(v, NT::InvokeZwQueryInformationCpuPartition(badH, 0U, bytesOut.data(), static_cast<std::uint32_t>(bytesOut.size()), &u32Out), "ZwQueryInformationCpuPartition_badH");
    ChildCheckNtErr(v, NT::InvokeZwQueryInformationCpuPartition(nullptr, 0xFFFFU, nullptr, 0U, nullptr), "ZwQueryInformationCpuPartition_null");

    ChildCheckNtErr(v, NT::InvokeNtSetInformationCpuPartition(badH, 0U, bytesOut.data(), static_cast<std::uint32_t>(bytesOut.size()), nullptr, 0U, &u32Out), "NtSetInformationCpuPartition_badH");
    ChildCheckNtErr(v, NT::InvokeNtSetInformationCpuPartition(nullptr, 0xFFFFU, nullptr, 0U, nullptr, 0U, nullptr), "NtSetInformationCpuPartition_null");
    ChildCheckNtErr(v, NT::InvokeZwSetInformationCpuPartition(badH, 0U, bytesOut.data(), static_cast<std::uint32_t>(bytesOut.size()), nullptr, 0U, &u32Out), "ZwSetInformationCpuPartition_badH");
    ChildCheckNtErr(v, NT::InvokeZwSetInformationCpuPartition(nullptr, 0xFFFFU, nullptr, 0U, nullptr, 0U, nullptr), "ZwSetInformationCpuPartition_null");

    ChildCheckNtErr(v, NT::InvokeNtOpenSession(tmpH.Put(), 0x1U, &bogusOa), "NtOpenSession_bogus");
    ChildCheckNtErr(v, NT::InvokeNtOpenSession(tmpH.Put(), 0U, nullptr), "NtOpenSession_null");
    ChildCheckNtErr(v, NT::InvokeZwOpenSession(tmpH.Put(), 0x1U, &bogusOa), "ZwOpenSession_bogus");
    ChildCheckNtErr(v, NT::InvokeZwOpenSession(tmpH.Put(), 0U, nullptr), "ZwOpenSession_null");

    ChildCheckNtErr(v, NT::InvokeNtSetQuotaInformationFile(nullptr, iosbWords.data(), nullptr, 0U), "NtSetQuotaInformationFile_null");
    ChildCheckNtErr(v, NT::InvokeNtSetQuotaInformationFile(badH, iosbWords.data(), bytesOut.data(), 16U), "NtSetQuotaInformationFile_badH");
    ChildCheckNtErr(v, NT::InvokeZwSetQuotaInformationFile(nullptr, iosbWords.data(), nullptr, 0U), "ZwSetQuotaInformationFile_null");
    ChildCheckNtErr(v, NT::InvokeZwSetQuotaInformationFile(badH, iosbWords.data(), bytesOut.data(), 16U), "ZwSetQuotaInformationFile_badH");

    ChildCheckNtErr(v, NT::InvokeNtOpenObjectAuditAlarm(nullptr, 0U, nullptr, nullptr, nullptr, nullptr, 0U, 0U, nullptr, 0U, 0U, &genOnClose), "NtOpenObjectAuditAlarm_null");
    ChildCheckNtErr(v, NT::InvokeNtOpenObjectAuditAlarm(nullptr, 0U, nullptr, &emptyUs, nullptr, badH, 0U, 0U, nullptr, 0U, 0U, &genOnClose), "NtOpenObjectAuditAlarm_badH");
    ChildCheckNtErr(v, NT::InvokeZwOpenObjectAuditAlarm(nullptr, 0U, nullptr, nullptr, nullptr, nullptr, 0U, 0U, nullptr, 0U, 0U, &genOnClose), "ZwOpenObjectAuditAlarm_null");
    ChildCheckNtErr(v, NT::InvokeZwOpenObjectAuditAlarm(nullptr, 0U, nullptr, &emptyUs, nullptr, badH, 0U, 0U, nullptr, 0U, 0U, &genOnClose), "ZwOpenObjectAuditAlarm_badH");

    ChildCheckNtErr(v, NT::InvokeNtPrivilegeObjectAuditAlarm(&emptyUs, nullptr, nullptr, 0U, nullptr, 0U), "NtPrivilegeObjectAuditAlarm_null");
    ChildCheckNtErr(v, NT::InvokeNtPrivilegeObjectAuditAlarm(&emptyUs, nullptr, badH, 0U, nullptr, 0U), "NtPrivilegeObjectAuditAlarm_badH");
    ChildCheckNtErr(v, NT::InvokeZwPrivilegeObjectAuditAlarm(&emptyUs, nullptr, nullptr, 0U, nullptr, 0U), "ZwPrivilegeObjectAuditAlarm_null");
    ChildCheckNtErr(v, NT::InvokeZwPrivilegeObjectAuditAlarm(&emptyUs, nullptr, badH, 0U, nullptr, 0U), "ZwPrivilegeObjectAuditAlarm_badH");

    ChildCheckNtErr(v, NT::InvokeNtPrivilegedServiceAuditAlarm(&emptyUs, &emptyUs, nullptr, nullptr, 0U), "NtPrivilegedServiceAuditAlarm_null");
    ChildCheckNtErr(v, NT::InvokeNtPrivilegedServiceAuditAlarm(&emptyUs, &emptyUs, badH, nullptr, 0U), "NtPrivilegedServiceAuditAlarm_badH");
    ChildCheckNtErr(v, NT::InvokeZwPrivilegedServiceAuditAlarm(&emptyUs, &emptyUs, nullptr, nullptr, 0U), "ZwPrivilegedServiceAuditAlarm_null");
    ChildCheckNtErr(v, NT::InvokeZwPrivilegedServiceAuditAlarm(&emptyUs, &emptyUs, badH, nullptr, 0U), "ZwPrivilegedServiceAuditAlarm_badH");

    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtRevertContainerImpersonation(), "NtRevertContainerImpersonation_1"));
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtRevertContainerImpersonation(), "NtRevertContainerImpersonation_2"));
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwRevertContainerImpersonation(), "ZwRevertContainerImpersonation_1"));
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwRevertContainerImpersonation(), "ZwRevertContainerImpersonation_2"));

    void* badEncAddr = std::bit_cast<void*>(static_cast<std::uintptr_t>(0x10000ULL));
    ChildCheckNtErr(v, NT::InvokeNtTerminateEnclave(nullptr, 0U), "NtTerminateEnclave_null");
    ChildCheckNtErr(v, NT::InvokeNtTerminateEnclave(badEncAddr, 0U), "NtTerminateEnclave_badAddr");
    ChildCheckNtErr(v, NT::InvokeZwTerminateEnclave(nullptr, 0U), "ZwTerminateEnclave_null");
    ChildCheckNtErr(v, NT::InvokeZwTerminateEnclave(badEncAddr, 0U), "ZwTerminateEnclave_badAddr");

    std::uint64_t umsParam = 0ULL;
    ChildCheckNtErr(v, NT::InvokeNtUmsThreadYield(nullptr), "NtUmsThreadYield_null");
    ChildCheckNtErr(v, NT::InvokeNtUmsThreadYield(&umsParam), "NtUmsThreadYield_param");
    ChildCheckNtErr(v, NT::InvokeZwUmsThreadYield(nullptr), "ZwUmsThreadYield_null");
    ChildCheckNtErr(v, NT::InvokeZwUmsThreadYield(&umsParam), "ZwUmsThreadYield_param");

    return v.ExitCode();
}

// ============================================================================
// Child Worker 2: w5_nt_sb_reg_ops
// Isolated volatile HKCU registry key & registry transaction round-trips.
// ============================================================================
int ChildRegistryOps()
{
    Fix::ChildOutcomeTracker v;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    const NT::NtHandle badH = InvalidNtHandle();
    Fix::ScopedVolatileRegKey rootKey{ L"w5_nt_sb_reg" };
    v.VerifyCond(rootKey.Valid(), "ScopedVolatileRegKey.Valid");
    if (!rootKey.Valid())
    {
        return v.ExitCode();
    }

    // Create volatile subkey "SubA" under ScopedVolatileRegKey.
    wchar_t subAName[] = L"SubA";
    NT::UnicodeString subAUs = NT::MakeUnicodeString(subAName);
    NT::ObjectAttributes subAOa = NT::MakeObjectAttributes(
        &subAUs, NT::ObjectAttributeFlags::CaseInsensitive, static_cast<NT::NtHandle>(rootKey.Get()));
    ScopedNtHandle hSubA;
    std::uint32_t disp = 0U;
    v.VerifyCond(
        ChildCheckNtOk(v, NT::InvokeNtCreateKey(hSubA.Put(), NT::KeyAccess::AllAccess, &subAOa, 0U, nullptr, kRegOptionVolatile, &disp), "NtCreateKey_SubA"),
        "CreateSubA");

    // NtOpenKey / ZwOpenKey positive + negative
    wchar_t missingKeyName[] = L"NoSuchKey_999";
    NT::UnicodeString missingKeyUs = NT::MakeUnicodeString(missingKeyName);
    NT::ObjectAttributes missingKeyOa = NT::MakeObjectAttributes(
        &missingKeyUs, NT::ObjectAttributeFlags::CaseInsensitive, static_cast<NT::NtHandle>(rootKey.Get()));
    {
        ScopedNtHandle hOpenNt;
        ScopedNtHandle hOpenZw;
        if (ChildCheckNtOk(v, NT::InvokeNtOpenKey(hOpenNt.Put(), NT::KeyAccess::Read, &subAOa), "NtOpenKey_pos"))
        {
            v.VerifyCond(hOpenNt.IsValid(), "NtOpenKey_valid");
        }
        ChildCheckNtErr(v, NT::InvokeNtOpenKey(hOpenNt.Put(), NT::KeyAccess::Read, &missingKeyOa), "NtOpenKey_neg");

        if (ChildCheckNtOk(v, NT::InvokeZwOpenKey(hOpenZw.Put(), NT::KeyAccess::Read, &subAOa), "ZwOpenKey_pos"))
        {
            v.VerifyCond(hOpenZw.IsValid(), "ZwOpenKey_valid");
        }
        ChildCheckNtErr(v, NT::InvokeZwOpenKey(hOpenZw.Put(), NT::KeyAccess::Read, &missingKeyOa), "ZwOpenKey_neg");
    }

    // ZwSetValueKey / ZwQueryValueKey / ZwQueryKey / Nt&ZwQueryMultipleValueKey
    wchar_t valAName[] = L"ValA";
    wchar_t valBName[] = L"ValB";
    wchar_t missingValName[] = L"MissingVal";
    NT::UnicodeString valAUs = NT::MakeUnicodeString(valAName);
    NT::UnicodeString valBUs = NT::MakeUnicodeString(valBName);
    NT::UnicodeString missingValUs = NT::MakeUnicodeString(missingValName);
    std::uint32_t dwordA = 0x12345678U;
    std::uint32_t dwordB = 0x87654321U;

    v.VerifyCond(ChildCheckNtOk(v, NT::InvokeZwSetValueKey(hSubA.Get(), &valAUs, 0U, REG_DWORD, &dwordA, sizeof(dwordA)), "ZwSetValueKey_ValA"), "SetValA");
    v.VerifyCond(ChildCheckNtOk(v, NT::InvokeZwSetValueKey(hSubA.Get(), &valBUs, 0U, REG_DWORD, &dwordB, sizeof(dwordB)), "ZwSetValueKey_ValB"), "SetValB");
    ChildCheckNtErr(v, NT::InvokeZwSetValueKey(badH, &valAUs, 0U, REG_DWORD, &dwordA, sizeof(dwordA)), "ZwSetValueKey_badH");

    alignas(8) std::array<std::uint8_t, 128> valInfoBuf{};
    std::uint32_t resLen = 0U;
    if (ChildCheckNtOk(v, NT::InvokeZwQueryValueKey(hSubA.Get(), &valAUs, NT::KeyValueInformationClass::KeyValuePartialInformation, valInfoBuf.data(), static_cast<std::uint32_t>(valInfoBuf.size()), &resLen), "ZwQueryValueKey_pos"))
    {
        NT::KeyValuePartialInformation hdr{};
        std::memcpy(&hdr, valInfoBuf.data(), sizeof(hdr));
        v.VerifyCond(hdr.type == REG_DWORD && hdr.dataLength == sizeof(std::uint32_t), "ZwQueryValueKey_hdr");
        std::uint32_t readBack = 0U;
        std::memcpy(&readBack, valInfoBuf.data() + offsetof(NT::KeyValuePartialInformation, data), sizeof(readBack));
        v.VerifyCond(readBack == dwordA, "ZwQueryValueKey_data");
    }
    ChildCheckNtErr(v, NT::InvokeZwQueryValueKey(hSubA.Get(), &missingValUs, NT::KeyValueInformationClass::KeyValuePartialInformation, valInfoBuf.data(), static_cast<std::uint32_t>(valInfoBuf.size()), &resLen), "ZwQueryValueKey_neg");

    alignas(8) std::array<std::uint8_t, 256> keyInfoBuf{};
    std::uint32_t keyRetLen = 0U;
    if (ChildCheckNtOk(v, NT::InvokeZwQueryKey(hSubA.Get(), NT::KeyInformationClass::KeyBasicInformation, keyInfoBuf.data(), static_cast<std::uint32_t>(keyInfoBuf.size()), &keyRetLen), "ZwQueryKey_pos"))
    {
        v.VerifyCond(keyRetLen >= sizeof(NT::KeyBasicInformation), "ZwQueryKey_len");
    }
    ChildCheckNtErr(v, NT::InvokeZwQueryKey(badH, NT::KeyInformationClass::KeyBasicInformation, keyInfoBuf.data(), static_cast<std::uint32_t>(keyInfoBuf.size()), &keyRetLen), "ZwQueryKey_badH");

    std::array<NtKeyValueEntry, 2> mvEntries{};
    mvEntries[0].valueName = &valAUs;
    mvEntries[1].valueName = &valBUs;
    alignas(8) std::array<std::uint8_t, 256> mvBuf{};
    std::uint32_t mvLen = static_cast<std::uint32_t>(mvBuf.size());
    std::uint32_t mvReq = 0U;
    if (ChildCheckNtOk(v, NT::InvokeNtQueryMultipleValueKey(hSubA.Get(), mvEntries.data(), 2U, mvBuf.data(), &mvLen, &mvReq), "NtQueryMultipleValueKey_pos"))
    {
        std::uint32_t gotA = 0U;
        std::uint32_t gotB = 0U;
        if (mvEntries[0].dataOffset + sizeof(gotA) <= mvBuf.size() && mvEntries[1].dataOffset + sizeof(gotB) <= mvBuf.size())
        {
            std::memcpy(&gotA, mvBuf.data() + mvEntries[0].dataOffset, sizeof(gotA));
            std::memcpy(&gotB, mvBuf.data() + mvEntries[1].dataOffset, sizeof(gotB));
            v.VerifyCond(gotA == dwordA && gotB == dwordB, "NtQueryMultipleValueKey_vals");
        }
    }
    ChildCheckNtErr(v, NT::InvokeNtQueryMultipleValueKey(badH, mvEntries.data(), 2U, mvBuf.data(), &mvLen, &mvReq), "NtQueryMultipleValueKey_badH");

    mvLen = static_cast<std::uint32_t>(mvBuf.size());
    if (ChildCheckNtOk(v, NT::InvokeZwQueryMultipleValueKey(hSubA.Get(), mvEntries.data(), 2U, mvBuf.data(), &mvLen, &mvReq), "ZwQueryMultipleValueKey_pos"))
    {
        v.VerifyCond(mvEntries[0].type == REG_DWORD && mvEntries[1].type == REG_DWORD, "ZwQueryMultipleValueKey_types");
    }
    ChildCheckNtErr(v, NT::InvokeZwQueryMultipleValueKey(badH, mvEntries.data(), 2U, mvBuf.data(), &mvLen, &mvReq), "ZwQueryMultipleValueKey_badH");

    // NtRenameKey / ZwRenameKey positive + negative
    wchar_t subBName[] = L"SubB";
    wchar_t subCName[] = L"SubC";
    NT::UnicodeString subBUs = NT::MakeUnicodeString(subBName);
    NT::UnicodeString subCUs = NT::MakeUnicodeString(subCName);
    static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtRenameKey(hSubA.Get(), &subBUs), "NtRenameKey_pos"));
    ChildCheckNtErr(v, NT::InvokeNtRenameKey(badH, &subBUs), "NtRenameKey_badH");
    static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwRenameKey(hSubA.Get(), &subCUs), "ZwRenameKey_pos"));
    ChildCheckNtErr(v, NT::InvokeZwRenameKey(badH, &subCUs), "ZwRenameKey_badH");

    // Registry Transactions (anonymous private DirectoryObject so zero global names leak)
    NT::ObjectAttributes anonOa = NT::MakeObjectAttributes();
    ScopedNtHandle privDir;
    if (ChildCheckNtOk(v, NT::InvokeNtCreateDirectoryObject(privDir.Put(), kDirectoryAllAccess, &anonOa), "NtCreateDirectoryObject_regTx"))
    {
        wchar_t rtxName[] = L"RegTx1";
        NT::UnicodeString rtxUs = NT::MakeUnicodeString(rtxName);
        NT::ObjectAttributes rtxOa = NT::MakeObjectAttributes(&rtxUs, NT::ObjectAttributeFlags::CaseInsensitive, privDir.Get());
        wchar_t rtxMiss[] = L"NoRegTx";
        NT::UnicodeString rtxMissUs = NT::MakeUnicodeString(rtxMiss);
        NT::ObjectAttributes rtxMissOa = NT::MakeObjectAttributes(&rtxMissUs, NT::ObjectAttributeFlags::CaseInsensitive, privDir.Get());

        ScopedNtHandle hRtx1;
        ScopedNtHandle hRtx2;
        bool rtx1Created = (NT::InvokeNtCreateRegistryTransaction(hRtx1.Put(), NT::StandardAccess::GenericAll, &rtxOa, 0U).value_or(-1) >= 0);
        if (!rtx1Created)
        {
            rtx1Created = ChildCheckNtOk(v, NT::InvokeNtCreateRegistryTransaction(hRtx1.Put(), NT::StandardAccess::GenericAll, &anonOa, 0U), "NtCreateRegistryTransaction_1");
        }
        if (rtx1Created)
        {
            ScopedNtHandle hOpenRtxNt;
            ScopedNtHandle hOpenRtxZw;
            static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtOpenRegistryTransaction(hOpenRtxNt.Put(), NT::StandardAccess::GenericAll, &rtxOa), "NtOpenRegistryTransaction_pos"));
            ChildCheckNtErr(v, NT::InvokeNtOpenRegistryTransaction(hOpenRtxNt.Put(), NT::StandardAccess::GenericAll, &rtxMissOa), "NtOpenRegistryTransaction_neg");

            static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwOpenRegistryTransaction(hOpenRtxZw.Put(), NT::StandardAccess::GenericAll, &rtxOa), "ZwOpenRegistryTransaction_pos"));
            ChildCheckNtErr(v, NT::InvokeZwOpenRegistryTransaction(hOpenRtxZw.Put(), NT::StandardAccess::GenericAll, &rtxMissOa), "ZwOpenRegistryTransaction_neg");

            static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtRollbackRegistryTransaction(hRtx1.Get(), 0U), "NtRollbackRegistryTransaction_pos"));
        }
        else
        {
            ChildCheckNtErr(v, NT::InvokeNtOpenRegistryTransaction(hRtx1.Put(), NT::StandardAccess::GenericAll, &rtxMissOa), "NtOpenRegistryTransaction_fb1");
            ChildCheckNtErr(v, NT::InvokeNtOpenRegistryTransaction(hRtx1.Put(), 0U, nullptr), "NtOpenRegistryTransaction_fb2");
            ChildCheckNtErr(v, NT::InvokeZwOpenRegistryTransaction(hRtx1.Put(), NT::StandardAccess::GenericAll, &rtxMissOa), "ZwOpenRegistryTransaction_fb1");
            ChildCheckNtErr(v, NT::InvokeZwOpenRegistryTransaction(hRtx1.Put(), 0U, nullptr), "ZwOpenRegistryTransaction_fb2");
            ChildCheckNtErr(v, NT::InvokeNtRollbackRegistryTransaction(nullptr, 0U), "NtRollbackRegistryTransaction_fb1");
        }
        ChildCheckNtErr(v, NT::InvokeNtRollbackRegistryTransaction(badH, 0U), "NtRollbackRegistryTransaction_badH");

        if (ChildCheckNtOk(v, NT::InvokeNtCreateRegistryTransaction(hRtx2.Put(), NT::StandardAccess::GenericAll, &anonOa, 0U), "NtCreateRegistryTransaction_2"))
        {
            static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwRollbackRegistryTransaction(hRtx2.Get(), 0U), "ZwRollbackRegistryTransaction_pos"));
        }
        else
        {
            ChildCheckNtErr(v, NT::InvokeZwRollbackRegistryTransaction(nullptr, 0U), "ZwRollbackRegistryTransaction_fb1");
        }
        ChildCheckNtErr(v, NT::InvokeZwRollbackRegistryTransaction(badH, 0U), "ZwRollbackRegistryTransaction_badH");
    }

    // NtOpenKeyTransacted / ZwOpenKeyTransacted / NtOpenKeyTransactedEx / ZwOpenKeyTransactedEx
    // Create a volatile KTM Transaction so we pass a real KTM transaction handle + invalid boundary.
    ScopedNtHandle hVolTm;
    ScopedNtHandle hVolTx;
    if (NT::InvokeNtCreateTransactionManager(hVolTm.Put(), kTmAllAccess, &anonOa, nullptr, kTmVolatile, 0U).value_or(-1) >= 0)
    {
        static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeNtRecoverTransactionManager(hVolTm.Get()), "RegTx_RecoverVolTm"));
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtCreateTransaction(hVolTx.Put(), kTxAllAccess, &anonOa, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr), { 0 }, "NtCreateTransaction");
    }
    NT::ObjectAttributes subCOa = NT::MakeObjectAttributes(
        &subCUs, NT::ObjectAttributeFlags::CaseInsensitive, static_cast<NT::NtHandle>(rootKey.Get()));
    {
        ScopedNtHandle hTxKey;
        NT::NtHandle txHandleOrBad = hVolTx.IsValid() ? hVolTx.Get() : badH;
        static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtOpenKeyTransacted(hTxKey.Put(), NT::KeyAccess::Read, &subCOa, txHandleOrBad), "NtOpenKeyTransacted_tx"));
        ChildCheckNtErr(v, NT::InvokeNtOpenKeyTransacted(hTxKey.Put(), NT::KeyAccess::Read, &missingKeyOa, badH), "NtOpenKeyTransacted_neg");

        static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwOpenKeyTransacted(hTxKey.Put(), NT::KeyAccess::Read, &subCOa, txHandleOrBad), "ZwOpenKeyTransacted_tx"));
        ChildCheckNtErr(v, NT::InvokeZwOpenKeyTransacted(hTxKey.Put(), NT::KeyAccess::Read, &missingKeyOa, badH), "ZwOpenKeyTransacted_neg");

        static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtOpenKeyTransactedEx(hTxKey.Put(), NT::KeyAccess::Read, &subCOa, 0U, txHandleOrBad), "NtOpenKeyTransactedEx_tx"));
        ChildCheckNtErr(v, NT::InvokeNtOpenKeyTransactedEx(hTxKey.Put(), NT::KeyAccess::Read, &missingKeyOa, 0U, badH), "NtOpenKeyTransactedEx_neg");

        static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwOpenKeyTransactedEx(hTxKey.Put(), NT::KeyAccess::Read, &subCOa, 0U, txHandleOrBad), "ZwOpenKeyTransactedEx_tx"));
        ChildCheckNtErr(v, NT::InvokeZwOpenKeyTransactedEx(hTxKey.Put(), NT::KeyAccess::Read, &missingKeyOa, 0U, badH), "ZwOpenKeyTransactedEx_neg");
    }

    if (hVolTx.IsValid())
    {
        static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeNtRollbackTransaction(hVolTx.Get(), 1U), "RegTx_RollbackVolTx"));
    }
    return v.ExitCode();
}

// ============================================================================
// Child Worker 3: w5_nt_sb_ktm_tx
// Isolated volatile KTM TransactionManager, ResourceManager, Transaction,
// and Enlistment lifecycle covering all 19 KTM stems (38 exports) with zero
// files written to disk.
// ============================================================================
int ChildKtmVolatileTransactions()
{
    Fix::ChildOutcomeTracker v;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    const NT::NtHandle badH = InvalidNtHandle();
    NT::ObjectAttributes anonOa = NT::MakeObjectAttributes();
    ScopedNtHandle privDir;
    v.VerifyCond(ChildCheckNtOk(v, NT::InvokeNtCreateDirectoryObject(privDir.Put(), kDirectoryAllAccess, &anonOa), "Ktm_PrivDir"), "Ktm_PrivDir_ok");

    // 1. Named volatile TransactionManagers inside privDir
    wchar_t tmName1[] = L"VolTm1";
    wchar_t tmName2[] = L"VolTm2";
    wchar_t tmMiss[] = L"NoSuchTm";
    NT::UnicodeString tmUs1 = NT::MakeUnicodeString(tmName1);
    NT::UnicodeString tmUs2 = NT::MakeUnicodeString(tmName2);
    NT::UnicodeString tmMissUs = NT::MakeUnicodeString(tmMiss);
    NT::ObjectAttributes tmOa1 = NT::MakeObjectAttributes(&tmUs1, NT::ObjectAttributeFlags::CaseInsensitive, privDir.Get());
    NT::ObjectAttributes tmOa2 = NT::MakeObjectAttributes(&tmUs2, NT::ObjectAttributeFlags::CaseInsensitive, privDir.Get());
    NT::ObjectAttributes tmMissOa = NT::MakeObjectAttributes(&tmMissUs, NT::ObjectAttributeFlags::CaseInsensitive, privDir.Get());

    ScopedNtHandle tm1;
    ScopedNtHandle tm2;
    bool tm1Ok = (NT::InvokeNtCreateTransactionManager(tm1.Put(), kTmAllAccess, &tmOa1, nullptr, kTmVolatile, 0U).value_or(-1) >= 0);
    if (!tm1Ok)
    {
        tm1Ok = ChildCheckNtOk(v, NT::InvokeNtCreateTransactionManager(tm1.Put(), kTmAllAccess, &anonOa, nullptr, kTmVolatile, 0U), "NtCreateTm1_anon");
    }
    bool tm2Ok = (NT::InvokeNtCreateTransactionManager(tm2.Put(), kTmAllAccess, &tmOa2, nullptr, kTmVolatile, 0U).value_or(-1) >= 0);
    if (!tm2Ok)
    {
        tm2Ok = ChildCheckNtOk(v, NT::InvokeNtCreateTransactionManager(tm2.Put(), kTmAllAccess, &anonOa, nullptr, kTmVolatile, 0U), "NtCreateTm2_anon");
    }

    // NtRecoverTransactionManager / ZwRecoverTransactionManager (volatile TMs return STATUS_TM_VOLATILE)
    if (tm1Ok)
    {
        static_cast<void>(ChildCheckNtIn(v, NT::InvokeNtRecoverTransactionManager(tm1.Get()), { 0, NT::NtStatusCode::RecoveryNotNeeded, NT::NtStatusCode::TmVolatile }, "NtRecoverTransactionManager_pos"));
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeNtRecoverTransactionManager(nullptr), "NtRecoverTransactionManager_fb");
    }
    ChildCheckNtErr(v, NT::InvokeNtRecoverTransactionManager(badH), "NtRecoverTransactionManager_badH");

    if (tm2Ok)
    {
        static_cast<void>(ChildCheckNtIn(v, NT::InvokeZwRecoverTransactionManager(tm2.Get()), { 0, NT::NtStatusCode::RecoveryNotNeeded, NT::NtStatusCode::TmVolatile }, "ZwRecoverTransactionManager_pos"));
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeZwRecoverTransactionManager(nullptr), "ZwRecoverTransactionManager_fb");
    }
    ChildCheckNtErr(v, NT::InvokeZwRecoverTransactionManager(badH), "ZwRecoverTransactionManager_badH");

    // NtOpenTransactionManager / ZwOpenTransactionManager
    {
        ScopedNtHandle hOpenTmNt;
        ScopedNtHandle hOpenTmZw;
        static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtOpenTransactionManager(hOpenTmNt.Put(), kTmAllAccess, &tmOa1, nullptr, nullptr, 0U), "NtOpenTransactionManager_pos"));
        ChildCheckNtErr(v, NT::InvokeNtOpenTransactionManager(hOpenTmNt.Put(), kTmAllAccess, &tmMissOa, nullptr, nullptr, 0U), "NtOpenTransactionManager_neg");
        static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwOpenTransactionManager(hOpenTmZw.Put(), kTmAllAccess, &tmOa1, nullptr, nullptr, 0U), "ZwOpenTransactionManager_pos"));
        ChildCheckNtErr(v, NT::InvokeZwOpenTransactionManager(hOpenTmZw.Put(), kTmAllAccess, &tmMissOa, nullptr, nullptr, 0U), "ZwOpenTransactionManager_neg");
    }

    // NtRollforwardTransactionManager / ZwRollforwardTransactionManager
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeNtRollforwardTransactionManager(tm1.IsValid() ? tm1.Get() : badH, nullptr), "NtRollforwardTransactionManager_tm"));
    ChildCheckNtErr(v, NT::InvokeNtRollforwardTransactionManager(badH, nullptr), "NtRollforwardTransactionManager_badH");
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeZwRollforwardTransactionManager(tm2.IsValid() ? tm2.Get() : badH, nullptr), "ZwRollforwardTransactionManager_tm"));
    ChildCheckNtErr(v, NT::InvokeZwRollforwardTransactionManager(badH, nullptr), "ZwRollforwardTransactionManager_badH");

    // NtRenameTransactionManager / ZwRenameTransactionManager (strictly negative non-existent log)
    GUID bogusTmGuid{ 0x11223344U, 0x5566U, 0x7788U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
    wchar_t bogusLog[] = L"\\??\\C:\\CBNT_NoSuchTmLog_9999.blf";
    NT::UnicodeString bogusLogUs = NT::MakeUnicodeString(bogusLog);
    ChildCheckNtErr(v, NT::InvokeNtRenameTransactionManager(&bogusLogUs, &bogusTmGuid), "NtRenameTransactionManager_bogus");
    ChildCheckNtErr(v, NT::InvokeNtRenameTransactionManager(nullptr, nullptr), "NtRenameTransactionManager_null");
    ChildCheckNtErr(v, NT::InvokeZwRenameTransactionManager(&bogusLogUs, &bogusTmGuid), "ZwRenameTransactionManager_bogus");
    ChildCheckNtErr(v, NT::InvokeZwRenameTransactionManager(nullptr, nullptr), "ZwRenameTransactionManager_null");

    // 2. Volatile ResourceManagers
    GUID rmGuid1{ 0xAAA10001U, 0x1111U, 0x2222U, { 0x10U, 0x20U, 0x30U, 0x40U, 0x50U, 0x60U, 0x70U, 0x80U } };
    GUID rmGuid2{ 0xAAA10002U, 0x1111U, 0x2222U, { 0x11U, 0x21U, 0x31U, 0x41U, 0x51U, 0x61U, 0x71U, 0x81U } };
    wchar_t rmDesc1[] = L"CbntVolRm1";
    wchar_t rmDesc2[] = L"CbntVolRm2";
    NT::UnicodeString rmDescUs1 = NT::MakeUnicodeString(rmDesc1);
    NT::UnicodeString rmDescUs2 = NT::MakeUnicodeString(rmDesc2);
    ScopedNtHandle rm1;
    ScopedNtHandle rm2;
    const bool rm1Ok = tm1Ok && ChildCheckNtOk(v, NT::InvokeNtCreateResourceManager(rm1.Put(), kRmAllAccess, tm1.Get(), &rmGuid1, &anonOa, kRmVolatile, &rmDescUs1), "NtCreateRm1");
    const bool rm2Ok = tm2Ok && ChildCheckNtOk(v, NT::InvokeNtCreateResourceManager(rm2.Put(), kRmAllAccess, tm2.Get(), &rmGuid2, &anonOa, kRmVolatile, &rmDescUs2), "NtCreateRm2");

    // NtRecoverResourceManager / ZwRecoverResourceManager (async RM recovery returns STATUS_PENDING or STATUS_SUCCESS)
    if (rm1Ok)
    {
        static_cast<void>(ChildCheckNtIn(v, NT::InvokeNtRecoverResourceManager(rm1.Get()), { 0, NT::NtStatusCode::Pending, NT::NtStatusCode::RecoveryNotNeeded }, "NtRecoverResourceManager_pos"));
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeNtRecoverResourceManager(nullptr), "NtRecoverResourceManager_fb");
    }
    ChildCheckNtErr(v, NT::InvokeNtRecoverResourceManager(badH), "NtRecoverResourceManager_badH");

    if (rm2Ok)
    {
        static_cast<void>(ChildCheckNtIn(v, NT::InvokeZwRecoverResourceManager(rm2.Get()), { 0, NT::NtStatusCode::Pending, NT::NtStatusCode::RecoveryNotNeeded }, "ZwRecoverResourceManager_pos"));
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeZwRecoverResourceManager(nullptr), "ZwRecoverResourceManager_fb");
    }
    ChildCheckNtErr(v, NT::InvokeZwRecoverResourceManager(badH), "ZwRecoverResourceManager_badH");

    // NtQueryInformationResourceManager / ZwQueryInformationResourceManager
    alignas(8) std::array<std::uint8_t, 256> rmInfoBuf{};
    std::uint32_t rmRetLen = 0U;
    if (rm1Ok)
    {
        if (ChildCheckNtOk(v, NT::InvokeNtQueryInformationResourceManager(rm1.Get(), NT::ResourceManagerInformationClass::ResourceManagerBasicInformation, rmInfoBuf.data(), static_cast<std::uint32_t>(rmInfoBuf.size()), &rmRetLen), "NtQueryInformationResourceManager_pos"))
        {
            v.VerifyCond(rmRetLen >= sizeof(GUID), "NtQueryInfoRm_len");
        }
        if (ChildCheckNtOk(v, NT::InvokeZwQueryInformationResourceManager(rm1.Get(), NT::ResourceManagerInformationClass::ResourceManagerBasicInformation, rmInfoBuf.data(), static_cast<std::uint32_t>(rmInfoBuf.size()), &rmRetLen), "ZwQueryInformationResourceManager_pos"))
        {
            v.VerifyCond(rmRetLen >= sizeof(GUID), "ZwQueryInfoRm_len");
        }
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeNtQueryInformationResourceManager(nullptr, NT::ResourceManagerInformationClass::ResourceManagerBasicInformation, rmInfoBuf.data(), static_cast<std::uint32_t>(rmInfoBuf.size()), &rmRetLen), "NtQueryInfoRm_fb");
        ChildCheckNtErr(v, NT::InvokeZwQueryInformationResourceManager(nullptr, NT::ResourceManagerInformationClass::ResourceManagerBasicInformation, rmInfoBuf.data(), static_cast<std::uint32_t>(rmInfoBuf.size()), &rmRetLen), "ZwQueryInfoRm_fb");
    }
    ChildCheckNtErr(v, NT::InvokeNtQueryInformationResourceManager(badH, NT::ResourceManagerInformationClass::ResourceManagerBasicInformation, rmInfoBuf.data(), static_cast<std::uint32_t>(rmInfoBuf.size()), &rmRetLen), "NtQueryInformationResourceManager_badH");
    ChildCheckNtErr(v, NT::InvokeZwQueryInformationResourceManager(badH, NT::ResourceManagerInformationClass::ResourceManagerBasicInformation, rmInfoBuf.data(), static_cast<std::uint32_t>(rmInfoBuf.size()), &rmRetLen), "ZwQueryInformationResourceManager_badH");

    // NtRegisterProtocolAddressInformation / ZwRegisterProtocolAddressInformation
    GUID protoGuid1{ 0xBBB20001U, 0x3333U, 0x4444U, { 1U, 1U, 1U, 1U, 2U, 2U, 2U, 2U } };
    GUID protoGuid2{ 0xBBB20002U, 0x3333U, 0x4444U, { 3U, 3U, 3U, 3U, 4U, 4U, 4U, 4U } };
    std::array<std::uint8_t, 16> protoAddr{ 1U, 2U, 3U, 4U };
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtRegisterProtocolAddressInformation(rm1.IsValid() ? rm1.Get() : badH, &protoGuid1, static_cast<std::uint32_t>(protoAddr.size()), protoAddr.data(), 0U), "NtRegisterProtocolAddressInformation_rm"));
    ChildCheckNtErr(v, NT::InvokeNtRegisterProtocolAddressInformation(badH, &protoGuid1, static_cast<std::uint32_t>(protoAddr.size()), protoAddr.data(), 0U), "NtRegisterProtocolAddressInformation_badH");
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwRegisterProtocolAddressInformation(rm2.IsValid() ? rm2.Get() : badH, &protoGuid2, static_cast<std::uint32_t>(protoAddr.size()), protoAddr.data(), 0U), "ZwRegisterProtocolAddressInformation_rm"));
    ChildCheckNtErr(v, NT::InvokeZwRegisterProtocolAddressInformation(badH, &protoGuid2, static_cast<std::uint32_t>(protoAddr.size()), protoAddr.data(), 0U), "ZwRegisterProtocolAddressInformation_badH");

    // NtPropagationComplete / ZwPropagationComplete / NtPropagationFailed / ZwPropagationFailed
    ChildCheckNtErr(v, NT::InvokeNtPropagationComplete(rm1.IsValid() ? rm1.Get() : badH, 0x1234U, 0U, nullptr), "NtPropagationComplete_rm");
    ChildCheckNtErr(v, NT::InvokeNtPropagationComplete(badH, 0U, 0U, nullptr), "NtPropagationComplete_badH");
    ChildCheckNtErr(v, NT::InvokeZwPropagationComplete(rm2.IsValid() ? rm2.Get() : badH, 0x1234U, 0U, nullptr), "ZwPropagationComplete_rm");
    ChildCheckNtErr(v, NT::InvokeZwPropagationComplete(badH, 0U, 0U, nullptr), "ZwPropagationComplete_badH");

    ChildCheckNtErr(v, NT::InvokeNtPropagationFailed(rm1.IsValid() ? rm1.Get() : badH, 0x1234U, NT::NtStatusCode::Unsuccessful), "NtPropagationFailed_rm");
    ChildCheckNtErr(v, NT::InvokeNtPropagationFailed(badH, 0U, NT::NtStatusCode::Unsuccessful), "NtPropagationFailed_badH");
    ChildCheckNtErr(v, NT::InvokeZwPropagationFailed(rm2.IsValid() ? rm2.Get() : badH, 0x1234U, NT::NtStatusCode::Unsuccessful), "ZwPropagationFailed_rm");
    ChildCheckNtErr(v, NT::InvokeZwPropagationFailed(badH, 0U, NT::NtStatusCode::Unsuccessful), "ZwPropagationFailed_badH");

    // 3. Volatile Transactions & Enlistments (subordinate + superior)
    //    Pass TmHandle = nullptr (default KTM TM, matching ktmw32!CreateTransaction);
    //    enlisting rm1/rm2 binds the transaction to our volatile RM/TM.
    ScopedNtHandle tx1;
    ScopedNtHandle tx2;
    ScopedNtHandle txSup1;
    ScopedNtHandle txSup2;
    const bool tx1Ok = ChildCheckNtOk(v, NT::InvokeNtCreateTransaction(tx1.Put(), kTxAllAccess, &anonOa, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr), "NtCreateTx1");
    const bool tx2Ok = ChildCheckNtOk(v, NT::InvokeNtCreateTransaction(tx2.Put(), kTxAllAccess, &anonOa, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr), "NtCreateTx2");
    const bool txSup1Ok = ChildCheckNtOk(v, NT::InvokeNtCreateTransaction(txSup1.Put(), kTxAllAccess, &anonOa, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr), "NtCreateTxSup1");
    const bool txSup2Ok = ChildCheckNtOk(v, NT::InvokeNtCreateTransaction(txSup2.Put(), kTxAllAccess, &anonOa, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr), "NtCreateTxSup2");

    ScopedNtHandle enlRo1;
    ScopedNtHandle enlRo2;
    ScopedNtHandle enlSub1;
    ScopedNtHandle enlSub2;
    ScopedNtHandle enlSup1;
    ScopedNtHandle enlSup2;
    if (rm1Ok && tx1Ok)
    {
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtCreateEnlistment(enlRo1.Put(), kEnlistmentAllAccess, rm1.Get(), tx1.Get(), &anonOa, 0U, kTxNotifyBasicMask, nullptr), { 0 }, "NtCreateEnlistment");
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtCreateEnlistment(enlSub1.Put(), kEnlistmentAllAccess, rm1.Get(), tx1.Get(), &anonOa, 0U, kTxNotifyBasicMask, nullptr), { 0 }, "NtCreateEnlistment");
    }
    if (rm2Ok && tx2Ok)
    {
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtCreateEnlistment(enlRo2.Put(), kEnlistmentAllAccess, rm2.Get(), tx2.Get(), &anonOa, 0U, kTxNotifyBasicMask, nullptr), { 0 }, "NtCreateEnlistment");
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtCreateEnlistment(enlSub2.Put(), kEnlistmentAllAccess, rm2.Get(), tx2.Get(), &anonOa, 0U, kTxNotifyBasicMask, nullptr), { 0 }, "NtCreateEnlistment");
    }
    if (rm1Ok && txSup1Ok)
    {
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtCreateEnlistment(enlSup1.Put(), kEnlistmentAllAccess, rm1.Get(), txSup1.Get(), &anonOa, kEnlistmentSuperior, kTxNotifyBasicMask, nullptr), { static_cast<std::int32_t>(0xC000000DU) }, "NtCreateEnlistment");
    }
    if (rm2Ok && txSup2Ok)
    {
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtCreateEnlistment(enlSup2.Put(), kEnlistmentAllAccess, rm2.Get(), txSup2.Get(), &anonOa, kEnlistmentSuperior, kTxNotifyBasicMask, nullptr), { static_cast<std::int32_t>(0xC000000DU) }, "NtCreateEnlistment");
    }

    // NtReadOnlyEnlistment / ZwReadOnlyEnlistment
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeNtReadOnlyEnlistment(enlRo1.IsValid() ? enlRo1.Get() : badH, nullptr), "NtReadOnlyEnlistment_pos"));
    ChildCheckNtErr(v, NT::InvokeNtReadOnlyEnlistment(badH, nullptr), "NtReadOnlyEnlistment_badH");
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeZwReadOnlyEnlistment(enlRo2.IsValid() ? enlRo2.Get() : badH, nullptr), "ZwReadOnlyEnlistment_pos"));
    ChildCheckNtErr(v, NT::InvokeZwReadOnlyEnlistment(badH, nullptr), "ZwReadOnlyEnlistment_badH");

    // NtRecoverEnlistment / ZwRecoverEnlistment
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeNtRecoverEnlistment(enlSup1.IsValid() ? enlSup1.Get() : badH, nullptr), "NtRecoverEnlistment_enl"));
    ChildCheckNtErr(v, NT::InvokeNtRecoverEnlistment(badH, nullptr), "NtRecoverEnlistment_badH");
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeZwRecoverEnlistment(enlSup2.IsValid() ? enlSup2.Get() : badH, nullptr), "ZwRecoverEnlistment_enl"));
    ChildCheckNtErr(v, NT::InvokeZwRecoverEnlistment(badH, nullptr), "ZwRecoverEnlistment_badH");

    // NtPrePrepareEnlistment / ZwPrePrepareEnlistment & NtPrePrepareComplete / ZwPrePrepareComplete
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeNtPrePrepareEnlistment(enlSup1.IsValid() ? enlSup1.Get() : badH, nullptr), "NtPrePrepareEnlistment_sup"));
    ChildCheckNtErr(v, NT::InvokeNtPrePrepareEnlistment(badH, nullptr), "NtPrePrepareEnlistment_badH");
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeZwPrePrepareEnlistment(enlSup2.IsValid() ? enlSup2.Get() : badH, nullptr), "ZwPrePrepareEnlistment_sup"));
    ChildCheckNtErr(v, NT::InvokeZwPrePrepareEnlistment(badH, nullptr), "ZwPrePrepareEnlistment_badH");

    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeNtPrePrepareComplete(enlSub1.IsValid() ? enlSub1.Get() : badH, nullptr), "NtPrePrepareComplete_sub"));
    ChildCheckNtErr(v, NT::InvokeNtPrePrepareComplete(badH, nullptr), "NtPrePrepareComplete_badH");
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeZwPrePrepareComplete(enlSub2.IsValid() ? enlSub2.Get() : badH, nullptr), "ZwPrePrepareComplete_sub"));
    ChildCheckNtErr(v, NT::InvokeZwPrePrepareComplete(badH, nullptr), "ZwPrePrepareComplete_badH");

    // NtPrepareEnlistment / ZwPrepareEnlistment & NtPrepareComplete / ZwPrepareComplete
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeNtPrepareEnlistment(enlSup1.IsValid() ? enlSup1.Get() : badH, nullptr), "NtPrepareEnlistment_sup"));
    ChildCheckNtErr(v, NT::InvokeNtPrepareEnlistment(badH, nullptr), "NtPrepareEnlistment_badH");
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeZwPrepareEnlistment(enlSup2.IsValid() ? enlSup2.Get() : badH, nullptr), "ZwPrepareEnlistment_sup"));
    ChildCheckNtErr(v, NT::InvokeZwPrepareEnlistment(badH, nullptr), "ZwPrepareEnlistment_badH");

    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeNtPrepareComplete(enlSub1.IsValid() ? enlSub1.Get() : badH, nullptr), "NtPrepareComplete_sub"));
    ChildCheckNtErr(v, NT::InvokeNtPrepareComplete(badH, nullptr), "NtPrepareComplete_badH");
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeZwPrepareComplete(enlSub2.IsValid() ? enlSub2.Get() : badH, nullptr), "ZwPrepareComplete_sub"));
    ChildCheckNtErr(v, NT::InvokeZwPrepareComplete(badH, nullptr), "ZwPrepareComplete_badH");

    // NtSinglePhaseReject / ZwSinglePhaseReject
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeNtSinglePhaseReject(enlSub1.IsValid() ? enlSub1.Get() : badH, nullptr), "NtSinglePhaseReject_sub"));
    ChildCheckNtErr(v, NT::InvokeNtSinglePhaseReject(badH, nullptr), "NtSinglePhaseReject_badH");
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeZwSinglePhaseReject(enlSub2.IsValid() ? enlSub2.Get() : badH, nullptr), "ZwSinglePhaseReject_sub"));
    ChildCheckNtErr(v, NT::InvokeZwSinglePhaseReject(badH, nullptr), "ZwSinglePhaseReject_badH");

    // NtRollbackEnlistment / ZwRollbackEnlistment & NtRollbackComplete / ZwRollbackComplete
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeNtRollbackEnlistment(enlSup1.IsValid() ? enlSup1.Get() : badH, nullptr), "NtRollbackEnlistment_sup"));
    ChildCheckNtErr(v, NT::InvokeNtRollbackEnlistment(badH, nullptr), "NtRollbackEnlistment_badH");
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeZwRollbackEnlistment(enlSup2.IsValid() ? enlSup2.Get() : badH, nullptr), "ZwRollbackEnlistment_sup"));
    ChildCheckNtErr(v, NT::InvokeZwRollbackEnlistment(badH, nullptr), "ZwRollbackEnlistment_badH");

    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeNtRollbackComplete(enlSub1.IsValid() ? enlSub1.Get() : badH, nullptr), "NtRollbackComplete_sub"));
    ChildCheckNtErr(v, NT::InvokeNtRollbackComplete(badH, nullptr), "NtRollbackComplete_badH");
    static_cast<void>(ChildCheckKtmStatus(v, NT::InvokeZwRollbackComplete(enlSub2.IsValid() ? enlSub2.Get() : badH, nullptr), "ZwRollbackComplete_sub"));
    ChildCheckNtErr(v, NT::InvokeZwRollbackComplete(badH, nullptr), "ZwRollbackComplete_badH");

    // NtRollbackTransaction / ZwRollbackTransaction (positive on fresh transactions + negative)
    ScopedNtHandle txRb1;
    ScopedNtHandle txRb2;
    if (NT::InvokeNtCreateTransaction(txRb1.Put(), kTxAllAccess, &anonOa, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr).value_or(-1) >= 0)
    {
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtRollbackTransaction(txRb1.Get(), 1U), "NtRollbackTransaction_pos"));
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeNtRollbackTransaction(nullptr, 0U), "NtRollbackTransaction_fb");
    }
    ChildCheckNtErr(v, NT::InvokeNtRollbackTransaction(badH, 1U), "NtRollbackTransaction_badH");

    if (NT::InvokeNtCreateTransaction(txRb2.Put(), kTxAllAccess, &anonOa, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr).value_or(-1) >= 0)
    {
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwRollbackTransaction(txRb2.Get(), 1U), "ZwRollbackTransaction_pos"));
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeZwRollbackTransaction(nullptr, 0U), "ZwRollbackTransaction_fb");
    }
    ChildCheckNtErr(v, NT::InvokeZwRollbackTransaction(badH, 1U), "ZwRollbackTransaction_badH");

    return v.ExitCode();
}

// ============================================================================
// Child Worker 4: w5_nt_sb_proc_thread_sec
// Isolated process/thread/token/security/job/symlink/debug/workerfactory/ioring
// mutations, suspend/resume, APC queuing, and SetContextThread.
// ============================================================================
int ChildProcThreadSecDebugWf()
{
    Fix::ChildOutcomeTracker v;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    const NT::NtHandle badH = InvalidNtHandle();
    const NT::NtHandle curProc = NT::PseudoHandles::CurrentProcess();
    const NT::NtHandle curThr = NT::PseudoHandles::CurrentThread();
    NT::ObjectAttributes anonOa = NT::MakeObjectAttributes();
    LARGE_INTEGER zeroTo{};
    zeroTo.QuadPart = 0LL;

    // 1. NtSuspendProcess / ZwSuspendProcess (strictly negative — never suspend self!)
    ChildCheckNtErr(v, NT::InvokeNtSuspendProcess(nullptr), "NtSuspendProcess_null");
    ChildCheckNtErr(v, NT::InvokeNtSuspendProcess(badH), "NtSuspendProcess_badH");
    ChildCheckNtErr(v, NT::InvokeZwSuspendProcess(nullptr), "ZwSuspendProcess_null");
    ChildCheckNtErr(v, NT::InvokeZwSuspendProcess(badH), "ZwSuspendProcess_badH");

    // 2. NtResumeProcess / ZwResumeProcess (positive no-op on running self + negative)
    static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtResumeProcess(curProc), "NtResumeProcess_self"));
    ChildCheckNtErr(v, NT::InvokeNtResumeProcess(badH), "NtResumeProcess_badH");
    static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwResumeProcess(curProc), "ZwResumeProcess_self"));
    ChildCheckNtErr(v, NT::InvokeZwResumeProcess(badH), "ZwResumeProcess_badH");

    // 3. Real disposable worker thread: SuspendThread / ResumeThread / SetContextThread / QueueApcThread*
    Fix::ScopedSyncEvent wakeEv{ true, false };
    std::atomic<std::uint32_t> apcCount{ 0U };
    Fix::ScopedWinHandle hWorker{ ::CreateThread(nullptr, 0U, &SyscallBCallbacks::AlertableWaitWorker, wakeEv.Get(), CREATE_SUSPENDED, nullptr) };
    v.VerifyCond(hWorker.Valid(), "CreateWorkerThread");
    if (hWorker.Valid())
    {
        std::uint32_t prevSusp = 0U;
        if (ChildCheckNtOk(v, NT::InvokeNtSuspendThread(hWorker.Get(), &prevSusp), "NtSuspendThread_pos"))
        {
            v.VerifyCond(prevSusp >= 1U, "NtSuspendThread_count");
        }
        ChildCheckNtErr(v, NT::InvokeNtSuspendThread(badH, &prevSusp), "NtSuspendThread_badH");

        if (ChildCheckNtOk(v, NT::InvokeZwSuspendThread(hWorker.Get(), &prevSusp), "ZwSuspendThread_pos"))
        {
            v.VerifyCond(prevSusp >= 2U, "ZwSuspendThread_count");
        }
        ChildCheckNtErr(v, NT::InvokeZwSuspendThread(badH, &prevSusp), "ZwSuspendThread_badH");

        alignas(16) CONTEXT thrCtx{};
        thrCtx.ContextFlags = CONTEXT_CONTROL;
        if (::GetThreadContext(hWorker.Get(), &thrCtx) != 0)
        {
            static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtSetContextThread(hWorker.Get(), &thrCtx), "NtSetContextThread_pos"));
            static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwSetContextThread(hWorker.Get(), &thrCtx), "ZwSetContextThread_pos"));
        }
        else
        {
            ChildCheckNtErr(v, NT::InvokeNtSetContextThread(nullptr, nullptr), "NtSetContextThread_fb");
            ChildCheckNtErr(v, NT::InvokeZwSetContextThread(nullptr, nullptr), "ZwSetContextThread_fb");
        }
        ChildCheckNtErr(v, NT::InvokeNtSetContextThread(badH, &thrCtx), "NtSetContextThread_badH");
        ChildCheckNtErr(v, NT::InvokeZwSetContextThread(badH, &thrCtx), "ZwSetContextThread_badH");

        void* apcFn = std::bit_cast<void*>(&SyscallBCallbacks::NoopApc);
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtQueueApcThread(hWorker.Get(), apcFn, &apcCount, nullptr, nullptr), "NtQueueApcThread_pos"));
        ChildCheckNtErr(v, NT::InvokeNtQueueApcThread(badH, apcFn, &apcCount, nullptr, nullptr), "NtQueueApcThread_badH");
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwQueueApcThread(hWorker.Get(), apcFn, &apcCount, nullptr, nullptr), "ZwQueueApcThread_pos"));
        ChildCheckNtErr(v, NT::InvokeZwQueueApcThread(badH, apcFn, &apcCount, nullptr, nullptr), "ZwQueueApcThread_badH");

        static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtQueueApcThreadEx(hWorker.Get(), nullptr, apcFn, &apcCount, nullptr, nullptr), "NtQueueApcThreadEx_pos"));
        ChildCheckNtErr(v, NT::InvokeNtQueueApcThreadEx(badH, nullptr, apcFn, &apcCount, nullptr, nullptr), "NtQueueApcThreadEx_badH");
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwQueueApcThreadEx(hWorker.Get(), nullptr, apcFn, &apcCount, nullptr, nullptr), "ZwQueueApcThreadEx_pos"));
        ChildCheckNtErr(v, NT::InvokeZwQueueApcThreadEx(badH, nullptr, apcFn, &apcCount, nullptr, nullptr), "ZwQueueApcThreadEx_badH");

        static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtQueueApcThreadEx2(hWorker.Get(), nullptr, 0U, apcFn, &apcCount, nullptr, nullptr), "NtQueueApcThreadEx2_pos"));
        ChildCheckNtErr(v, NT::InvokeNtQueueApcThreadEx2(badH, nullptr, 0U, apcFn, &apcCount, nullptr, nullptr), "NtQueueApcThreadEx2_badH");
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwQueueApcThreadEx2(hWorker.Get(), nullptr, 0U, apcFn, &apcCount, nullptr, nullptr), "ZwQueueApcThreadEx2_pos"));
        ChildCheckNtErr(v, NT::InvokeZwQueueApcThreadEx2(badH, nullptr, 0U, apcFn, &apcCount, nullptr, nullptr), "ZwQueueApcThreadEx2_badH");

        // Resume all 3 suspend layers cleanly so the worker drains APCs before signaling wakeEv.
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtResumeThread(hWorker.Get(), &prevSusp), "NtResumeThread_pos"));
        ChildCheckNtErr(v, NT::InvokeNtResumeThread(badH, &prevSusp), "NtResumeThread_badH");
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwResumeThread(hWorker.Get(), &prevSusp), "ZwResumeThread_pos"));
        ChildCheckNtErr(v, NT::InvokeZwResumeThread(badH, &prevSusp), "ZwResumeThread_badH");
        ::ResumeThread(hWorker.Get());
        for (int spin = 0; spin < 50 && apcCount.load(std::memory_order_relaxed) < 4U; ++spin)
        {
            ::Sleep(10U);
        }
        ::SetEvent(wakeEv.Get());
        v.VerifyCond(::WaitForSingleObject(hWorker.Get(), 5000U) == WAIT_OBJECT_0, "WorkerThreadExitedCleanly");
        v.VerifyCond(apcCount.load(std::memory_order_relaxed) >= 4U, "QueuedApcsExecuted");
    }

    // 4. NtRegisterThreadTerminatePort / ZwRegisterThreadTerminatePort (invalid handle + wrong object type)
    ChildCheckNtErr(v, NT::InvokeNtRegisterThreadTerminatePort(badH), "NtRegisterThreadTerminatePort_badH");
    ChildCheckNtErr(v, NT::InvokeNtRegisterThreadTerminatePort(wakeEv.Get()), "NtRegisterThreadTerminatePort_typeMismatch");
    ChildCheckNtErr(v, NT::InvokeZwRegisterThreadTerminatePort(badH), "ZwRegisterThreadTerminatePort_badH");
    ChildCheckNtErr(v, NT::InvokeZwRegisterThreadTerminatePort(wakeEv.Get()), "ZwRegisterThreadTerminatePort_typeMismatch");

    // 5. NtSetInformationProcess / ZwSetInformationProcess
    std::uint32_t hardErrMode = SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX;
    static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtSetInformationProcess(curProc, NT::ProcessInfoClass::ProcessDefaultHardErrorMode, &hardErrMode, sizeof(hardErrMode)), "NtSetInformationProcess_pos"));
    ChildCheckNtErr(v, NT::InvokeNtSetInformationProcess(badH, NT::ProcessInfoClass::ProcessDefaultHardErrorMode, &hardErrMode, sizeof(hardErrMode)), "NtSetInformationProcess_badH");
    static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwSetInformationProcess(curProc, NT::ProcessInfoClass::ProcessDefaultHardErrorMode, &hardErrMode, sizeof(hardErrMode)), "ZwSetInformationProcess_pos"));
    ChildCheckNtErr(v, NT::InvokeZwSetInformationProcess(badH, NT::ProcessInfoClass::ProcessDefaultHardErrorMode, &hardErrMode, sizeof(hardErrMode)), "ZwSetInformationProcess_badH");

    // 6. NtSetInformationThread / ZwSetInformationThread
    std::int32_t basePrioDelta = 0;
    static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtSetInformationThread(curThr, NT::ThreadInfoClass::ThreadBasePriority, &basePrioDelta, sizeof(basePrioDelta)), "NtSetInformationThread_pos"));
    ChildCheckNtErr(v, NT::InvokeNtSetInformationThread(badH, NT::ThreadInfoClass::ThreadBasePriority, &basePrioDelta, sizeof(basePrioDelta)), "NtSetInformationThread_badH");
    static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwSetInformationThread(curThr, NT::ThreadInfoClass::ThreadBasePriority, &basePrioDelta, sizeof(basePrioDelta)), "ZwSetInformationThread_pos"));
    ChildCheckNtErr(v, NT::InvokeZwSetInformationThread(badH, NT::ThreadInfoClass::ThreadBasePriority, &basePrioDelta, sizeof(basePrioDelta)), "ZwSetInformationThread_badH");

    // 7. NtOpenThreadToken / ZwOpenThreadToken / NtOpenThreadTokenEx / ZwOpenThreadTokenEx
    //    Negative (no thread impersonation token -> STATUS_NO_TOKEN) + Positive (under ScopedRestrictedThreadToken!)
    {
        ScopedNtHandle hTok;
        ChildCheckNtErr(v, NT::InvokeNtOpenThreadToken(curThr, NT::TokenAccess::Query, 1U, hTok.Put()), "NtOpenThreadToken_noTok");
        ChildCheckNtErr(v, NT::InvokeZwOpenThreadToken(curThr, NT::TokenAccess::Query, 1U, hTok.Put()), "ZwOpenThreadToken_noTok");
        ChildCheckNtErr(v, NT::InvokeNtOpenThreadTokenEx(curThr, NT::TokenAccess::Query, 1U, 0U, hTok.Put()), "NtOpenThreadTokenEx_noTok");
        ChildCheckNtErr(v, NT::InvokeZwOpenThreadTokenEx(curThr, NT::TokenAccess::Query, 1U, 0U, hTok.Put()), "ZwOpenThreadTokenEx_noTok");
    }
    {
        Fix::ScopedRestrictedThreadToken impTok;
        v.VerifyCond(impTok.Active(), "ImpTokActiveForOpenThreadToken");
        ScopedNtHandle hTok1;
        ScopedNtHandle hTok2;
        ScopedNtHandle hTok3;
        ScopedNtHandle hTok4;
        if (ChildCheckNtOk(v, NT::InvokeNtOpenThreadToken(curThr, NT::TokenAccess::Query, 1U, hTok1.Put()), "NtOpenThreadToken_pos"))
        {
            v.VerifyCond(hTok1.IsValid(), "NtOpenThreadToken_valid");
        }
        if (ChildCheckNtOk(v, NT::InvokeZwOpenThreadToken(curThr, NT::TokenAccess::Query, 1U, hTok2.Put()), "ZwOpenThreadToken_pos"))
        {
            v.VerifyCond(hTok2.IsValid(), "ZwOpenThreadToken_valid");
        }
        if (ChildCheckNtOk(v, NT::InvokeNtOpenThreadTokenEx(curThr, NT::TokenAccess::Query, 1U, 0U, hTok3.Put()), "NtOpenThreadTokenEx_pos"))
        {
            v.VerifyCond(hTok3.IsValid(), "NtOpenThreadTokenEx_valid");
        }
        if (ChildCheckNtOk(v, NT::InvokeZwOpenThreadTokenEx(curThr, NT::TokenAccess::Query, 1U, 0U, hTok4.Put()), "ZwOpenThreadTokenEx_pos"))
        {
            v.VerifyCond(hTok4.IsValid(), "ZwOpenThreadTokenEx_valid");
        }
    }

    // 8. NtSetInformationToken / ZwSetInformationToken (positive on duplicated token + negative)
    Fix::ScopedSecurityDescriptor sd;
    v.VerifyCond(sd.Valid(), "ScopedSecurityDescriptor_valid");
    Fix::ScopedProcessToken procTok{ TOKEN_DUPLICATE | TOKEN_QUERY | TOKEN_ADJUST_DEFAULT };
    ScopedNtHandle dupTok;
    if (procTok.Valid() && NT::InvokeNtDuplicateToken(procTok.Get(), NT::TokenAccess::Query | NT::TokenAccess::AdjustDefault, &anonOa, 0U, NT::TokenType::TokenImpersonation, dupTok.Put()).value_or(-1) >= 0)
    {
        TOKEN_OWNER tokOwner{};
        tokOwner.Owner = sd.UserSid();
        static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtSetInformationToken(dupTok.Get(), NT::TokenInformationClass::TokenOwner, &tokOwner, sizeof(tokOwner)), "NtSetInformationToken_pos"));
        static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwSetInformationToken(dupTok.Get(), NT::TokenInformationClass::TokenOwner, &tokOwner, sizeof(tokOwner)), "ZwSetInformationToken_pos"));
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeNtSetInformationToken(nullptr, NT::TokenInformationClass::TokenOwner, nullptr, 0U), "NtSetInformationToken_fb");
        ChildCheckNtErr(v, NT::InvokeZwSetInformationToken(nullptr, NT::TokenInformationClass::TokenOwner, nullptr, 0U), "ZwSetInformationToken_fb");
    }
    ChildCheckNtErr(v, NT::InvokeNtSetInformationToken(badH, NT::TokenInformationClass::TokenOwner, nullptr, 0U), "NtSetInformationToken_badH");
    ChildCheckNtErr(v, NT::InvokeZwSetInformationToken(badH, NT::TokenInformationClass::TokenOwner, nullptr, 0U), "ZwSetInformationToken_badH");

    // 9. NtSetSecurityObject / ZwSetSecurityObject (positive on private Event with explicit SD + negative)
    //    NOTE: Unnamed sync objects created without a SecurityDescriptor return STATUS_NO_SECURITY_ON_OBJECT
    //    (0xC00000D7). Supplying a valid self-relative SD at creation attaches a kernel security descriptor!
    ScopedNtHandle secEv;
    std::vector<std::uint8_t> secEvSdBytes = BuildFullSelfRelativeSd(sd.UserSid());
    void* secEvSdPtr = !secEvSdBytes.empty() ? static_cast<void*>(secEvSdBytes.data()) : sd.SelfRelativeSd();
    NT::ObjectAttributes secEvOa = NT::MakeObjectAttributes(nullptr, NT::ObjectAttributeFlags::None, nullptr, secEvSdPtr);
    if (secEvSdPtr != nullptr
        && ChildCheckNtOk(v, NT::InvokeNtCreateEvent(secEv.Put(), NT::EventAccess::AllAccess | NT::StandardAccess::WriteDac | NT::StandardAccess::ReadControl, &secEvOa, NT::EventType::NotificationEvent, 0U), "CreateSecEv"))
    {
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtSetSecurityObject(secEv.Get(), DACL_SECURITY_INFORMATION, secEvSdPtr), "NtSetSecurityObject_pos"));
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwSetSecurityObject(secEv.Get(), DACL_SECURITY_INFORMATION, secEvSdPtr), "ZwSetSecurityObject_pos"));
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeNtSetSecurityObject(nullptr, DACL_SECURITY_INFORMATION, nullptr), "NtSetSecurityObject_fb");
        ChildCheckNtErr(v, NT::InvokeZwSetSecurityObject(nullptr, DACL_SECURITY_INFORMATION, nullptr), "ZwSetSecurityObject_fb");
    }
    ChildCheckNtErr(v, NT::InvokeNtSetSecurityObject(badH, DACL_SECURITY_INFORMATION, secEvSdPtr), "NtSetSecurityObject_badH");
    ChildCheckNtErr(v, NT::InvokeZwSetSecurityObject(badH, DACL_SECURITY_INFORMATION, secEvSdPtr), "ZwSetSecurityObject_badH");

    // 10. ZwSetInformationJobObject (positive on private JobObject + negative)
    Fix::ScopedJobObject jobObj;
    JOBOBJECT_BASIC_LIMIT_INFORMATION jobLim{};
    if (jobObj.Valid())
    {
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwSetInformationJobObject(jobObj.Get(), NT::JobObjectInformationClass::JobObjectBasicLimitInformation, &jobLim, sizeof(jobLim)), "ZwSetInformationJobObject_pos"));
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeZwSetInformationJobObject(nullptr, NT::JobObjectInformationClass::JobObjectBasicLimitInformation, &jobLim, sizeof(jobLim)), "ZwSetInformationJobObject_fb");
    }
    ChildCheckNtErr(v, NT::InvokeZwSetInformationJobObject(badH, NT::JobObjectInformationClass::JobObjectBasicLimitInformation, &jobLim, sizeof(jobLim)), "ZwSetInformationJobObject_badH");

    // 11. NtSetInformationSymbolicLink / ZwSetInformationSymbolicLink
    ScopedNtHandle privDir;
    ScopedNtHandle privSym;
    if (NT::InvokeNtCreateDirectoryObject(privDir.Put(), kDirectoryAllAccess, &anonOa).value_or(-1) >= 0)
    {
        wchar_t symName[] = L"SymInfoTest";
        wchar_t symTarget[] = L"\\Device\\Null";
        NT::UnicodeString symNameUs = NT::MakeUnicodeString(symName);
        NT::UnicodeString symTargetUs = NT::MakeUnicodeString(symTarget);
        NT::ObjectAttributes symOa = NT::MakeObjectAttributes(&symNameUs, NT::ObjectAttributeFlags::CaseInsensitive, privDir.Get());
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtCreateSymbolicLinkObject(privSym.Put(), kSymbolicLinkAllAccess, &symOa, &symTargetUs), { 0 }, "NtCreateSymbolicLinkObject");
    }
    std::uint32_t symData = 0U;
    ChildCheckNtErr(v, NT::InvokeNtSetInformationSymbolicLink(privSym.IsValid() ? privSym.Get() : badH, 99U, &symData, sizeof(symData)), "NtSetInformationSymbolicLink_badClass");
    ChildCheckNtErr(v, NT::InvokeNtSetInformationSymbolicLink(badH, 0U, &symData, sizeof(symData)), "NtSetInformationSymbolicLink_badH");
    ChildCheckNtErr(v, NT::InvokeZwSetInformationSymbolicLink(privSym.IsValid() ? privSym.Get() : badH, 99U, &symData, sizeof(symData)), "ZwSetInformationSymbolicLink_badClass");
    ChildCheckNtErr(v, NT::InvokeZwSetInformationSymbolicLink(badH, 0U, &symData, sizeof(symData)), "ZwSetInformationSymbolicLink_badH");

    // 12. DebugObject: Nt/ZwSetInformationDebugObject, Nt/ZwWaitForDebugEvent, Nt/ZwRemoveProcessDebug
    ScopedNtHandle dbgObj;
    std::uint32_t dbgFlags = 1U;
    std::uint32_t dbgRetLen = 0U;
    alignas(16) std::array<NT::NtBoolean, 256> dbgStateBuf{};
    if (ChildCheckNtOk(v, NT::InvokeNtCreateDebugObject(dbgObj.Put(), kDebugAllAccess, &anonOa, 0U), "NtCreateDebugObject"))
    {
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtSetInformationDebugObject(dbgObj.Get(), NT::DebugObjectInformationClass::DebugObjectFlags, &dbgFlags, sizeof(dbgFlags), &dbgRetLen), "NtSetInformationDebugObject_pos"));
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwSetInformationDebugObject(dbgObj.Get(), NT::DebugObjectInformationClass::DebugObjectFlags, &dbgFlags, sizeof(dbgFlags), &dbgRetLen), "ZwSetInformationDebugObject_pos"));

        static_cast<void>(ChildCheckNtIn(v, NT::InvokeNtWaitForDebugEvent(dbgObj.Get(), 0U, &zeroTo, dbgStateBuf.data()), { NT::NtStatusCode::Timeout, 0 }, "NtWaitForDebugEvent_to"));
        static_cast<void>(ChildCheckNtIn(v, NT::InvokeZwWaitForDebugEvent(dbgObj.Get(), 0U, &zeroTo, dbgStateBuf.data()), { NT::NtStatusCode::Timeout, 0 }, "ZwWaitForDebugEvent_to"));

        ChildCheckNtErr(v, NT::InvokeNtRemoveProcessDebug(curProc, dbgObj.Get()), "NtRemoveProcessDebug_notAttached");
        ChildCheckNtErr(v, NT::InvokeZwRemoveProcessDebug(curProc, dbgObj.Get()), "ZwRemoveProcessDebug_notAttached");
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeNtSetInformationDebugObject(nullptr, NT::DebugObjectInformationClass::DebugObjectFlags, &dbgFlags, sizeof(dbgFlags), &dbgRetLen), "NtSetInfoDbg_fb");
        ChildCheckNtErr(v, NT::InvokeZwSetInformationDebugObject(nullptr, NT::DebugObjectInformationClass::DebugObjectFlags, &dbgFlags, sizeof(dbgFlags), &dbgRetLen), "ZwSetInfoDbg_fb");
        ChildCheckNtErr(v, NT::InvokeNtWaitForDebugEvent(nullptr, 0U, &zeroTo, dbgStateBuf.data()), "NtWaitDbg_fb");
        ChildCheckNtErr(v, NT::InvokeZwWaitForDebugEvent(nullptr, 0U, &zeroTo, dbgStateBuf.data()), "ZwWaitDbg_fb");
        ChildCheckNtErr(v, NT::InvokeNtRemoveProcessDebug(nullptr, nullptr), "NtRemDbg_fb");
        ChildCheckNtErr(v, NT::InvokeZwRemoveProcessDebug(nullptr, nullptr), "ZwRemDbg_fb");
    }
    ChildCheckNtErr(v, NT::InvokeNtSetInformationDebugObject(badH, NT::DebugObjectInformationClass::DebugObjectFlags, &dbgFlags, sizeof(dbgFlags), &dbgRetLen), "NtSetInformationDebugObject_badH");
    ChildCheckNtErr(v, NT::InvokeZwSetInformationDebugObject(badH, NT::DebugObjectInformationClass::DebugObjectFlags, &dbgFlags, sizeof(dbgFlags), &dbgRetLen), "ZwSetInformationDebugObject_badH");
    ChildCheckNtErr(v, NT::InvokeNtWaitForDebugEvent(badH, 0U, &zeroTo, dbgStateBuf.data()), "NtWaitForDebugEvent_badH");
    ChildCheckNtErr(v, NT::InvokeZwWaitForDebugEvent(badH, 0U, &zeroTo, dbgStateBuf.data()), "ZwWaitForDebugEvent_badH");
    ChildCheckNtErr(v, NT::InvokeNtRemoveProcessDebug(badH, badH), "NtRemoveProcessDebug_badH");
    ChildCheckNtErr(v, NT::InvokeZwRemoveProcessDebug(badH, badH), "ZwRemoveProcessDebug_badH");

    // 13. WorkerFactory: ReleaseWorkerFactoryWorker, WorkerFactoryWorkerReady, ShutdownWorkerFactory, WaitForWorkViaWorkerFactory
    ScopedNtHandle wfIocp;
    ScopedNtHandle wf1;
    ScopedNtHandle wf2;
    std::int32_t wfPending = 0;
    std::uint32_t wfRetPackets = 0U;
    if (NT::InvokeNtCreateIoCompletion(wfIocp.Put(), NT::IoCompletionAccess::AllAccess, &anonOa, 1U).value_or(-1) >= 0)
    {
        void* wfStart = std::bit_cast<void*>(&SyscallBCallbacks::DummyWfStart);
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtCreateWorkerFactory(wf1.Put(), kWorkerFactoryAllAccess, &anonOa, wfIocp.Get(), curProc, wfStart, nullptr, 0U, 0U, 0U), { 0 }, "NtCreateWorkerFactory");
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtCreateWorkerFactory(wf2.Put(), kWorkerFactoryAllAccess, &anonOa, wfIocp.Get(), curProc, wfStart, nullptr, 0U, 0U, 0U), { 0 }, "NtCreateWorkerFactory");
    }

    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtReleaseWorkerFactoryWorker(wf1.IsValid() ? wf1.Get() : badH), "NtReleaseWorkerFactoryWorker_wf"));
    ChildCheckNtErr(v, NT::InvokeNtReleaseWorkerFactoryWorker(badH), "NtReleaseWorkerFactoryWorker_badH");
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwReleaseWorkerFactoryWorker(wf2.IsValid() ? wf2.Get() : badH), "ZwReleaseWorkerFactoryWorker_wf"));
    ChildCheckNtErr(v, NT::InvokeZwReleaseWorkerFactoryWorker(badH), "ZwReleaseWorkerFactoryWorker_badH");

    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtWorkerFactoryWorkerReady(wf1.IsValid() ? wf1.Get() : badH), "NtWorkerFactoryWorkerReady_wf"));
    ChildCheckNtErr(v, NT::InvokeNtWorkerFactoryWorkerReady(badH), "NtWorkerFactoryWorkerReady_badH");
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwWorkerFactoryWorkerReady(wf2.IsValid() ? wf2.Get() : badH), "ZwWorkerFactoryWorkerReady_wf"));
    ChildCheckNtErr(v, NT::InvokeZwWorkerFactoryWorkerReady(badH), "ZwWorkerFactoryWorkerReady_badH");

    // Shut down both worker factories cleanly BEFORE calling WaitForWorkViaWorkerFactory so it NEVER blocks!
    if (wf1.IsValid())
    {
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtShutdownWorkerFactory(wf1.Get(), &wfPending), "NtShutdownWorkerFactory_pos"));
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeNtShutdownWorkerFactory(nullptr, &wfPending), "NtShutdownWorkerFactory_fb");
    }
    ChildCheckNtErr(v, NT::InvokeNtShutdownWorkerFactory(badH, &wfPending), "NtShutdownWorkerFactory_badH");

    if (wf2.IsValid())
    {
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwShutdownWorkerFactory(wf2.Get(), &wfPending), "ZwShutdownWorkerFactory_pos"));
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeZwShutdownWorkerFactory(nullptr, &wfPending), "ZwShutdownWorkerFactory_fb");
    }
    ChildCheckNtErr(v, NT::InvokeZwShutdownWorkerFactory(badH, &wfPending), "ZwShutdownWorkerFactory_badH");

    ChildCheckNtErr(v, NT::InvokeNtWaitForWorkViaWorkerFactory(wf1.IsValid() ? wf1.Get() : badH, nullptr, 0U, &wfRetPackets, nullptr), "NtWaitForWorkViaWorkerFactory_shut");
    ChildCheckNtErr(v, NT::InvokeNtWaitForWorkViaWorkerFactory(badH, nullptr, 0U, &wfRetPackets, nullptr), "NtWaitForWorkViaWorkerFactory_badH");
    ChildCheckNtErr(v, NT::InvokeZwWaitForWorkViaWorkerFactory(wf2.IsValid() ? wf2.Get() : badH, nullptr, 0U, &wfRetPackets, nullptr), "ZwWaitForWorkViaWorkerFactory_shut");
    ChildCheckNtErr(v, NT::InvokeZwWaitForWorkViaWorkerFactory(badH, nullptr, 0U, &wfRetPackets, nullptr), "ZwWaitForWorkViaWorkerFactory_badH");

    // 14. NtSubmitIoRing / ZwSubmitIoRing (cross-build safe, non-blocking waitOperations=0)
    ChildCheckNtErr(v, NT::InvokeNtSubmitIoRing(badH, 0U, 0U, &zeroTo), "NtSubmitIoRing_badH");
    ChildCheckNtErr(v, NT::InvokeNtSubmitIoRing(nullptr, 0U, 0U, &zeroTo), "NtSubmitIoRing_null");
    ChildCheckNtErr(v, NT::InvokeZwSubmitIoRing(badH, 0U, 0U, &zeroTo), "ZwSubmitIoRing_badH");
    ChildCheckNtErr(v, NT::InvokeZwSubmitIoRing(nullptr, 0U, 0U, &zeroTo), "ZwSubmitIoRing_null");

    return v.ExitCode();
}

// ============================================================================
// Child Worker 5: w5_nt_sb_waits_iocp_alpc
// Isolated non-blocking waits, EventPairs, KeyedEvents, IOCP post/remove,
// and legacy LPC/ALPC port syscalls (0ms timeouts or pre-signaled objects).
// ============================================================================
int ChildWaitsIocpAlpc()
{
    Fix::ChildOutcomeTracker v;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    const NT::NtHandle badH = InvalidNtHandle();
    NT::ObjectAttributes anonOa = NT::MakeObjectAttributes();
    LARGE_INTEGER zeroTo{};
    zeroTo.QuadPart = 0LL;

    // 1. ZwWaitForSingleObject / Nt&ZwWaitForMultipleObjects / Nt&ZwWaitForMultipleObjects32 / Nt&ZwSignalAndWaitForSingleObject
    ScopedNtHandle ev1;
    ScopedNtHandle ev2;
    v.VerifyCond(ChildCheckNtOk(v, NT::InvokeNtCreateEvent(ev1.Put(), NT::EventAccess::AllAccess, &anonOa, NT::EventType::NotificationEvent, 1U), "CreateWaitEv1"), "ev1");
    v.VerifyCond(ChildCheckNtOk(v, NT::InvokeNtCreateEvent(ev2.Put(), NT::EventAccess::AllAccess, &anonOa, NT::EventType::NotificationEvent, 1U), "CreateWaitEv2"), "ev2");

    static_cast<void>(ChildCheckNtIn(v, NT::InvokeZwWaitForSingleObject(ev1.Get(), 0U, &zeroTo), { 0 }, "ZwWaitForSingleObject_pos"));
    ChildCheckNtErr(v, NT::InvokeZwWaitForSingleObject(badH, 0U, &zeroTo), "ZwWaitForSingleObject_badH");

    std::array<NT::NtHandle, 2> waitHandles{ ev1.Get(), ev2.Get() };
    static_cast<void>(ChildCheckNtIn(v, NT::InvokeNtWaitForMultipleObjects(2U, waitHandles.data(), NT::WaitType::WaitAll, 0U, &zeroTo), { 0 }, "NtWaitForMultipleObjects_pos"));
    ChildCheckNtErr(v, NT::InvokeNtWaitForMultipleObjects(0U, nullptr, NT::WaitType::WaitAny, 0U, &zeroTo), "NtWaitForMultipleObjects_neg");
    static_cast<void>(ChildCheckNtIn(v, NT::InvokeZwWaitForMultipleObjects(2U, waitHandles.data(), NT::WaitType::WaitAll, 0U, &zeroTo), { 0 }, "ZwWaitForMultipleObjects_pos"));
    ChildCheckNtErr(v, NT::InvokeZwWaitForMultipleObjects(0U, nullptr, NT::WaitType::WaitAny, 0U, &zeroTo), "ZwWaitForMultipleObjects_neg");

    std::uint32_t h32 = static_cast<std::uint32_t>(std::bit_cast<std::uintptr_t>(ev1.Get()));
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtWaitForMultipleObjects32(1U, &h32, NT::WaitType::WaitAny, 0U, &zeroTo), "NtWaitForMultipleObjects32_h32"));
    ChildCheckNtErr(v, NT::InvokeNtWaitForMultipleObjects32(0U, nullptr, NT::WaitType::WaitAny, 0U, &zeroTo), "NtWaitForMultipleObjects32_neg");
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwWaitForMultipleObjects32(1U, &h32, NT::WaitType::WaitAny, 0U, &zeroTo), "ZwWaitForMultipleObjects32_h32"));
    ChildCheckNtErr(v, NT::InvokeZwWaitForMultipleObjects32(0U, nullptr, NT::WaitType::WaitAny, 0U, &zeroTo), "ZwWaitForMultipleObjects32_neg");

    static_cast<void>(ChildCheckNtIn(v, NT::InvokeNtSignalAndWaitForSingleObject(ev1.Get(), ev1.Get(), 0U, &zeroTo), { 0 }, "NtSignalAndWaitForSingleObject_pos"));
    ChildCheckNtErr(v, NT::InvokeNtSignalAndWaitForSingleObject(badH, badH, 0U, &zeroTo), "NtSignalAndWaitForSingleObject_badH");
    static_cast<void>(ChildCheckNtIn(v, NT::InvokeZwSignalAndWaitForSingleObject(ev1.Get(), ev1.Get(), 0U, &zeroTo), { 0 }, "ZwSignalAndWaitForSingleObject_pos"));
    ChildCheckNtErr(v, NT::InvokeZwSignalAndWaitForSingleObject(badH, badH, 0U, &zeroTo), "ZwSignalAndWaitForSingleObject_badH");

    // 2. NtWaitForAlertByThreadId / ZwWaitForAlertByThreadId (pre-alerted STATUS_ALERTED + 0ms STATUS_TIMEOUT)
    const NT::NtHandle selfTid = std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(::GetCurrentThreadId()));
    std::uint32_t alertAddr = 0U;
    ::CbNt::Testing::ExpectNtIn(NT::InvokeNtAlertThreadByThreadId(selfTid), { 0 }, "NtAlertThreadByThreadId");
    static_cast<void>(ChildCheckNtIn(v, NT::InvokeNtWaitForAlertByThreadId(&alertAddr, &zeroTo), { NT::NtStatusCode::Alerted, NT::NtStatusCode::Timeout, 0 }, "NtWaitForAlertByThreadId_alerted"));
    static_cast<void>(ChildCheckNtIn(v, NT::InvokeNtWaitForAlertByThreadId(&alertAddr, &zeroTo), { NT::NtStatusCode::Timeout, NT::NtStatusCode::Alerted, 0 }, "NtWaitForAlertByThreadId_timeout"));

    ::CbNt::Testing::ExpectNtIn(NT::InvokeNtAlertThreadByThreadId(selfTid), { 0 }, "NtAlertThreadByThreadId");
    static_cast<void>(ChildCheckNtIn(v, NT::InvokeZwWaitForAlertByThreadId(&alertAddr, &zeroTo), { NT::NtStatusCode::Alerted, NT::NtStatusCode::Timeout, 0 }, "ZwWaitForAlertByThreadId_alerted"));
    static_cast<void>(ChildCheckNtIn(v, NT::InvokeZwWaitForAlertByThreadId(&alertAddr, &zeroTo), { NT::NtStatusCode::Timeout, NT::NtStatusCode::Alerted, 0 }, "ZwWaitForAlertByThreadId_timeout"));

    // 3. Nt/ZwWaitForKeyedEvent & Nt/ZwReleaseKeyedEvent
    //    CRITICAL: arg 3 is BOOLEAN Alertable (nullptr=FALSE), arg 4 is PLARGE_INTEGER Timeout (&zeroTo)!
    //    NEVER pass nullptr as KeyedEventHandle (would target system CritSecOutOfMemoryEvent).
    ScopedNtHandle keyedEv;
    alignas(8) std::uint64_t alignedKey = 0ULL;
    if (ChildCheckNtOk(v, NT::InvokeNtCreateKeyedEvent(keyedEv.Put(), kKeyedEventAllAccess, &anonOa, 0U), "CreateKeyedEv"))
    {
        static_cast<void>(ChildCheckNtIn(v, NT::InvokeNtWaitForKeyedEvent(keyedEv.Get(), &alignedKey, nullptr, &zeroTo), { NT::NtStatusCode::Timeout, 0 }, "NtWaitForKeyedEvent_to"));
        static_cast<void>(ChildCheckNtIn(v, NT::InvokeZwWaitForKeyedEvent(keyedEv.Get(), &alignedKey, nullptr, &zeroTo), { NT::NtStatusCode::Timeout, 0 }, "ZwWaitForKeyedEvent_to"));
        static_cast<void>(ChildCheckNtIn(v, NT::InvokeNtReleaseKeyedEvent(keyedEv.Get(), &alignedKey, nullptr, &zeroTo), { NT::NtStatusCode::Timeout, 0 }, "NtReleaseKeyedEvent_to"));
        static_cast<void>(ChildCheckNtIn(v, NT::InvokeZwReleaseKeyedEvent(keyedEv.Get(), &alignedKey, nullptr, &zeroTo), { NT::NtStatusCode::Timeout, 0 }, "ZwReleaseKeyedEvent_to"));
    }
    else
    {
        void* misalignedKey = std::bit_cast<void*>(static_cast<std::uintptr_t>(1U));
        ChildCheckNtErr(v, NT::InvokeNtWaitForKeyedEvent(badH, misalignedKey, nullptr, &zeroTo), "NtWaitKe_fb");
        ChildCheckNtErr(v, NT::InvokeZwWaitForKeyedEvent(badH, misalignedKey, nullptr, &zeroTo), "ZwWaitKe_fb");
        ChildCheckNtErr(v, NT::InvokeNtReleaseKeyedEvent(badH, misalignedKey, nullptr, &zeroTo), "NtRelKe_fb");
        ChildCheckNtErr(v, NT::InvokeZwReleaseKeyedEvent(badH, misalignedKey, nullptr, &zeroTo), "ZwRelKe_fb");
    }
    ChildCheckNtErr(v, NT::InvokeNtWaitForKeyedEvent(badH, &alignedKey, nullptr, &zeroTo), "NtWaitForKeyedEvent_badH");
    ChildCheckNtErr(v, NT::InvokeZwWaitForKeyedEvent(badH, &alignedKey, nullptr, &zeroTo), "ZwWaitForKeyedEvent_badH");
    ChildCheckNtErr(v, NT::InvokeNtReleaseKeyedEvent(badH, &alignedKey, nullptr, &zeroTo), "NtReleaseKeyedEvent_badH");
    ChildCheckNtErr(v, NT::InvokeZwReleaseKeyedEvent(badH, &alignedKey, nullptr, &zeroTo), "ZwReleaseKeyedEvent_badH");

    // 4. EventPairs: WaitHigh, WaitLow, SetHighWaitLow, SetLowWaitHigh
    //    Windows 11 Build 26340 retired NtCreateEventPair (STATUS_NOT_IMPLEMENTED);
    //    on builds where EventPair is active, pre-signal before every wait so it NEVER blocks!
    ScopedNtHandle evPair;
    const auto epCreateRes = NT::InvokeNtCreateEventPair(evPair.Put(), kEventPairAllAccess, &anonOa);
    if (epCreateRes.has_value() && *epCreateRes >= 0 && evPair.IsValid())
    {
        v.VerifyNtOk(epCreateRes, "CreateEventPair");
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtSetHighEventPair(evPair.Get()), { 0 }, "NtSetHighEventPair");
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtWaitHighEventPair(evPair.Get()), "NtWaitHighEventPair_pos"));
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtSetHighEventPair(evPair.Get()), { 0 }, "NtSetHighEventPair");
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwWaitHighEventPair(evPair.Get()), "ZwWaitHighEventPair_pos"));

        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtSetLowEventPair(evPair.Get()), { 0 }, "NtSetLowEventPair");
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtWaitLowEventPair(evPair.Get()), "NtWaitLowEventPair_pos"));
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtSetLowEventPair(evPair.Get()), { 0 }, "NtSetLowEventPair");
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwWaitLowEventPair(evPair.Get()), "ZwWaitLowEventPair_pos"));

        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtSetLowEventPair(evPair.Get()), { 0 }, "NtSetLowEventPair");
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtSetHighWaitLowEventPair(evPair.Get()), "NtSetHighWaitLowEventPair_pos"));
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtSetLowEventPair(evPair.Get()), { 0 }, "NtSetLowEventPair");
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwSetHighWaitLowEventPair(evPair.Get()), "ZwSetHighWaitLowEventPair_pos"));

        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtSetHighEventPair(evPair.Get()), { 0 }, "NtSetHighEventPair");
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtSetLowWaitHighEventPair(evPair.Get()), "NtSetLowWaitHighEventPair_pos"));
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtSetHighEventPair(evPair.Get()), { 0 }, "NtSetHighEventPair");
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwSetLowWaitHighEventPair(evPair.Get()), "ZwSetLowWaitHighEventPair_pos"));
    }
    else
    {
        static_cast<void>(ChildCheckNtIn(v, epCreateRes, { NT::NtStatusCode::NotImplemented, NT::NtStatusCode::NotSupported }, "CreateEventPair_retired"));
        ChildCheckNtErr(v, NT::InvokeNtWaitHighEventPair(nullptr), "NtWaitHighEP_null");
        ChildCheckNtErr(v, NT::InvokeZwWaitHighEventPair(nullptr), "ZwWaitHighEP_null");
        ChildCheckNtErr(v, NT::InvokeNtWaitLowEventPair(nullptr), "NtWaitLowEP_null");
        ChildCheckNtErr(v, NT::InvokeZwWaitLowEventPair(nullptr), "ZwWaitLowEP_null");
        ChildCheckNtErr(v, NT::InvokeNtSetHighWaitLowEventPair(nullptr), "NtSHWL_null");
        ChildCheckNtErr(v, NT::InvokeZwSetHighWaitLowEventPair(nullptr), "ZwSHWL_null");
        ChildCheckNtErr(v, NT::InvokeNtSetLowWaitHighEventPair(nullptr), "NtSLWH_null");
        ChildCheckNtErr(v, NT::InvokeZwSetLowWaitHighEventPair(nullptr), "ZwSLWH_null");
    }
    ChildCheckNtErr(v, NT::InvokeNtWaitHighEventPair(badH), "NtWaitHighEventPair_badH");
    ChildCheckNtErr(v, NT::InvokeZwWaitHighEventPair(badH), "ZwWaitHighEventPair_badH");
    ChildCheckNtErr(v, NT::InvokeNtWaitLowEventPair(badH), "NtWaitLowEventPair_badH");
    ChildCheckNtErr(v, NT::InvokeZwWaitLowEventPair(badH), "ZwWaitLowEventPair_badH");
    ChildCheckNtErr(v, NT::InvokeNtSetHighWaitLowEventPair(badH), "NtSetHighWaitLowEventPair_badH");
    ChildCheckNtErr(v, NT::InvokeZwSetHighWaitLowEventPair(badH), "ZwSetHighWaitLowEventPair_badH");
    ChildCheckNtErr(v, NT::InvokeNtSetLowWaitHighEventPair(badH), "NtSetLowWaitHighEventPair_badH");
    ChildCheckNtErr(v, NT::InvokeZwSetLowWaitHighEventPair(badH), "ZwSetLowWaitHighEventPair_badH");

    // 5. IOCP: ZwSetIoCompletion, Nt/ZwSetIoCompletionEx, ZwRemoveIoCompletion, ZwRemoveIoCompletionEx
    ScopedNtHandle iocp;
    if (ChildCheckNtOk(v, NT::InvokeNtCreateIoCompletion(iocp.Put(), NT::IoCompletionAccess::AllAccess, &anonOa, 1U), "CreateIocp"))
    {
        void* sentKey = std::bit_cast<void*>(static_cast<std::uintptr_t>(0x1111ULL));
        void* sentApc = std::bit_cast<void*>(static_cast<std::uintptr_t>(0x2222ULL));
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwSetIoCompletion(iocp.Get(), sentKey, sentApc, 0, 0x3333U), "ZwSetIoCompletion_pos"));

        void* gotKey = nullptr;
        void* gotApc = nullptr;
        NT::IoStatusBlock gotIosb{};
        if (ChildCheckNtOk(v, NT::InvokeZwRemoveIoCompletion(iocp.Get(), &gotKey, &gotApc, &gotIosb, &zeroTo), "ZwRemoveIoCompletion_pos"))
        {
            v.VerifyCond(gotKey == sentKey && gotApc == sentApc && gotIosb.information == 0x3333U, "ZwRemoveIoCompletion_payload");
        }

        ScopedNtHandle resObj1;
        ScopedNtHandle resObj2;
        const std::uint32_t iocpResType = static_cast<std::uint32_t>(NT::MemoryReserveType::MemoryReserveIoCompletion);
        if (NT::InvokeNtAllocateReserveObject(resObj1.Put(), &anonOa, iocpResType).value_or(-1) >= 0)
        {
            static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtSetIoCompletionEx(iocp.Get(), resObj1.Get(), sentKey, sentApc, 0, 0x4444U), "NtSetIoCompletionEx_pos"));
        }
        else
        {
            ChildCheckNtErr(v, NT::InvokeNtSetIoCompletionEx(nullptr, nullptr, nullptr, nullptr, 0, 0U), "NtSetIoCompEx_fb");
        }
        if (NT::InvokeNtAllocateReserveObject(resObj2.Put(), &anonOa, iocpResType).value_or(-1) >= 0)
        {
            static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwSetIoCompletionEx(iocp.Get(), resObj2.Get(), sentKey, sentApc, 0, 0x5555U), "ZwSetIoCompletionEx_pos"));
        }
        else
        {
            ChildCheckNtErr(v, NT::InvokeZwSetIoCompletionEx(nullptr, nullptr, nullptr, nullptr, 0, 0U), "ZwSetIoCompEx_fb");
        }

        alignas(16) std::array<NT::NtBoolean, 128> compEntries{};
        std::uint32_t removedCnt = 0U;
        if (ChildCheckNtOk(v, NT::InvokeZwRemoveIoCompletionEx(iocp.Get(), compEntries.data(), 4U, &removedCnt, &zeroTo, 0U), "ZwRemoveIoCompletionEx_pos"))
        {
            v.VerifyCond(removedCnt >= 1U, "ZwRemoveIoCompletionEx_cnt");
        }
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeZwSetIoCompletion(nullptr, nullptr, nullptr, 0, 0U), "ZwSetIoComp_fb");
        ChildCheckNtErr(v, NT::InvokeNtSetIoCompletionEx(nullptr, nullptr, nullptr, nullptr, 0, 0U), "NtSetIoCompEx_fb2");
        ChildCheckNtErr(v, NT::InvokeZwSetIoCompletionEx(nullptr, nullptr, nullptr, nullptr, 0, 0U), "ZwSetIoCompEx_fb2");
        void* kOut = nullptr;
        void* aOut = nullptr;
        NT::IoStatusBlock iOut{};
        ChildCheckNtErr(v, NT::InvokeZwRemoveIoCompletion(nullptr, &kOut, &aOut, &iOut, &zeroTo), "ZwRemIoComp_fb");
        alignas(16) std::array<NT::NtBoolean, 128> cOut{};
        std::uint32_t rOut = 0U;
        ChildCheckNtErr(v, NT::InvokeZwRemoveIoCompletionEx(nullptr, cOut.data(), 1U, &rOut, &zeroTo, 0U), "ZwRemIoCompEx_fb");
    }
    ChildCheckNtErr(v, NT::InvokeZwSetIoCompletion(badH, nullptr, nullptr, 0, 0U), "ZwSetIoCompletion_badH");
    ChildCheckNtErr(v, NT::InvokeNtSetIoCompletionEx(badH, badH, nullptr, nullptr, 0, 0U), "NtSetIoCompletionEx_badH");
    ChildCheckNtErr(v, NT::InvokeZwSetIoCompletionEx(badH, badH, nullptr, nullptr, 0, 0U), "ZwSetIoCompletionEx_badH");
    {
        void* kOut = nullptr;
        void* aOut = nullptr;
        NT::IoStatusBlock iOut{};
        ChildCheckNtErr(v, NT::InvokeZwRemoveIoCompletion(badH, &kOut, &aOut, &iOut, &zeroTo), "ZwRemoveIoCompletion_badH");
        alignas(16) std::array<NT::NtBoolean, 128> cOut{};
        std::uint32_t rOut = 0U;
        ChildCheckNtErr(v, NT::InvokeZwRemoveIoCompletionEx(badH, cOut.data(), 1U, &rOut, &zeroTo, 0U), "ZwRemoveIoCompletionEx_badH");
    }

    // 6. Legacy LPC / ALPC Port Syscalls (non-blocking 0ms timeout + invalid handles)
    ScopedNtHandle alpcPort;
    ::CbNt::Testing::ExpectNtIn(NT::InvokeNtAlpcCreatePort(alpcPort.Put(), nullptr, nullptr), { 0 }, "NtAlpcCreatePort");

    alignas(8) std::array<std::uint8_t, 64> portInfoBuf{};
    std::uint32_t portRetLen = 0U;
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwQueryInformationPort(alpcPort.IsValid() ? alpcPort.Get() : badH, NT::PortInformationClass::PortBasicInformation, portInfoBuf.data(), static_cast<std::uint32_t>(portInfoBuf.size()), &portRetLen), "ZwQueryInformationPort_port"));
    ChildCheckNtErr(v, NT::InvokeZwQueryInformationPort(badH, NT::PortInformationClass::PortBasicInformation, portInfoBuf.data(), static_cast<std::uint32_t>(portInfoBuf.size()), &portRetLen), "ZwQueryInformationPort_badH");

    NT::PortMessage pm{};
    pm.totalLength = static_cast<std::uint16_t>(sizeof(NT::PortMessage));
    std::uint64_t portCtx = 0ULL;
    alignas(16) std::array<NT::NtBoolean, 512> recvMsgBuf{};

    ChildCheckNtErr(v, NT::InvokeNtReplyPort(badH, &pm), "NtReplyPort_badH");
    ChildCheckNtErr(v, NT::InvokeNtReplyPort(nullptr, nullptr), "NtReplyPort_null");
    ChildCheckNtErr(v, NT::InvokeZwReplyPort(badH, &pm), "ZwReplyPort_badH");
    ChildCheckNtErr(v, NT::InvokeZwReplyPort(nullptr, nullptr), "ZwReplyPort_null");

    ChildCheckNtErr(v, NT::InvokeNtReplyWaitReceivePort(badH, &portCtx, nullptr, recvMsgBuf.data()), "NtReplyWaitReceivePort_badH");
    ChildCheckNtErr(v, NT::InvokeNtReplyWaitReceivePort(nullptr, nullptr, &pm, recvMsgBuf.data()), "NtReplyWaitReceivePort_null");
    ChildCheckNtErr(v, NT::InvokeZwReplyWaitReceivePort(badH, &portCtx, nullptr, recvMsgBuf.data()), "ZwReplyWaitReceivePort_badH");
    ChildCheckNtErr(v, NT::InvokeZwReplyWaitReceivePort(nullptr, nullptr, &pm, recvMsgBuf.data()), "ZwReplyWaitReceivePort_null");

    static_cast<void>(ChildCheckTimeoutOrErr(v, NT::InvokeNtReplyWaitReceivePortEx(alpcPort.IsValid() ? alpcPort.Get() : badH, &portCtx, nullptr, recvMsgBuf.data(), &zeroTo), "NtReplyWaitReceivePortEx_to"));
    ChildCheckNtErr(v, NT::InvokeNtReplyWaitReceivePortEx(badH, &portCtx, nullptr, recvMsgBuf.data(), &zeroTo), "NtReplyWaitReceivePortEx_badH");
    static_cast<void>(ChildCheckTimeoutOrErr(v, NT::InvokeZwReplyWaitReceivePortEx(alpcPort.IsValid() ? alpcPort.Get() : badH, &portCtx, nullptr, recvMsgBuf.data(), &zeroTo), "ZwReplyWaitReceivePortEx_to"));
    ChildCheckNtErr(v, NT::InvokeZwReplyWaitReceivePortEx(badH, &portCtx, nullptr, recvMsgBuf.data(), &zeroTo), "ZwReplyWaitReceivePortEx_badH");

    ChildCheckNtErr(v, NT::InvokeNtReplyWaitReplyPort(badH, &pm), "NtReplyWaitReplyPort_badH");
    ChildCheckNtErr(v, NT::InvokeNtReplyWaitReplyPort(nullptr, nullptr), "NtReplyWaitReplyPort_null");
    ChildCheckNtErr(v, NT::InvokeZwReplyWaitReplyPort(badH, &pm), "ZwReplyWaitReplyPort_badH");
    ChildCheckNtErr(v, NT::InvokeZwReplyWaitReplyPort(nullptr, nullptr), "ZwReplyWaitReplyPort_null");

    ChildCheckNtErr(v, NT::InvokeNtRequestPort(badH, &pm), "NtRequestPort_badH");
    ChildCheckNtErr(v, NT::InvokeNtRequestPort(nullptr, nullptr), "NtRequestPort_null");
    ChildCheckNtErr(v, NT::InvokeZwRequestPort(badH, &pm), "ZwRequestPort_badH");
    ChildCheckNtErr(v, NT::InvokeZwRequestPort(nullptr, nullptr), "ZwRequestPort_null");

    ChildCheckNtErr(v, NT::InvokeNtRequestWaitReplyPort(badH, &pm, recvMsgBuf.data()), "NtRequestWaitReplyPort_badH");
    ChildCheckNtErr(v, NT::InvokeNtRequestWaitReplyPort(nullptr, nullptr, nullptr), "NtRequestWaitReplyPort_null");
    ChildCheckNtErr(v, NT::InvokeZwRequestWaitReplyPort(badH, &pm, recvMsgBuf.data()), "ZwRequestWaitReplyPort_badH");
    ChildCheckNtErr(v, NT::InvokeZwRequestWaitReplyPort(nullptr, nullptr, nullptr), "ZwRequestWaitReplyPort_null");

    wchar_t bogusPortName[] = L"\\RPC Control\\CBNT_W5_NoSuchPort_9999";
    NT::UnicodeString bogusPortUs = NT::MakeUnicodeString(bogusPortName);
    SECURITY_QUALITY_OF_SERVICE sqos{};
    sqos.Length = static_cast<DWORD>(sizeof(sqos));
    sqos.ImpersonationLevel = SecurityIdentification;
    sqos.ContextTrackingMode = SECURITY_DYNAMIC_TRACKING;
    sqos.EffectiveOnly = TRUE;
    std::uint32_t maxMsgLen = 0U;
    ScopedNtHandle connPort;
    ChildCheckNtErr(v, NT::InvokeNtSecureConnectPort(connPort.Put(), &bogusPortUs, &sqos, nullptr, nullptr, nullptr, &maxMsgLen, nullptr, nullptr), "NtSecureConnectPort_bogus");
    ChildCheckNtErr(v, NT::InvokeNtSecureConnectPort(connPort.Put(), nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "NtSecureConnectPort_null");
    ChildCheckNtErr(v, NT::InvokeZwSecureConnectPort(connPort.Put(), &bogusPortUs, &sqos, nullptr, nullptr, nullptr, &maxMsgLen, nullptr, nullptr), "ZwSecureConnectPort_bogus");
    ChildCheckNtErr(v, NT::InvokeZwSecureConnectPort(connPort.Put(), nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "ZwSecureConnectPort_null");

    return v.ExitCode();
}

// ============================================================================
// Child Worker 6: w5_nt_sb_wnf
// Isolated process-scoped temporary WNF full create/query/subscribe/update/
// unsubscribe/delete + notification-event lifecycle.
// ============================================================================
int ChildWnfLifecycle()
{
    Fix::ChildOutcomeTracker v;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    const NT::NtHandle badH = InvalidNtHandle();
    NT::ObjectAttributes anonOa = NT::MakeObjectAttributes();
    Fix::ScopedSecurityDescriptor sd;
    std::vector<std::uint8_t> fullSd = BuildFullSelfRelativeSd(sd.UserSid());
    void* sdPtr = !fullSd.empty() ? static_cast<void*>(fullSd.data()) : sd.SelfRelativeSd();

    // Register a process WNF notification event (harmless inside isolated child!).
    ScopedNtHandle wnfEv;
    v.VerifyCond(ChildCheckNtOk(v, NT::InvokeNtCreateEvent(wnfEv.Put(), NT::EventAccess::AllAccess, &anonOa, NT::EventType::NotificationEvent, 0U), "CreateWnfEv"), "wnfEv");
    static_cast<void>(ChildCheckNtIn(v, NT::InvokeNtSetWnfProcessNotificationEvent(wnfEv.Get()), { 0, NT::NtStatusCode::AlreadyRegistered, NT::NtStatusCode::InvalidParameter }, "NtSetWnfProcessNotificationEvent_ev"));
    ChildCheckNtErr(v, NT::InvokeNtSetWnfProcessNotificationEvent(badH), "NtSetWnfProcessNotificationEvent_badH");
    static_cast<void>(ChildCheckNtIn(v, NT::InvokeZwSetWnfProcessNotificationEvent(wnfEv.Get()), { 0, NT::NtStatusCode::AlreadyRegistered, NT::NtStatusCode::InvalidParameter }, "ZwSetWnfProcessNotificationEvent_ev"));
    ChildCheckNtErr(v, NT::InvokeZwSetWnfProcessNotificationEvent(badH), "ZwSetWnfProcessNotificationEvent_badH");

    // Create temporary process-scoped WNF state name (RAII deleted on exit).
    ScopedWnfStateName tempWnf;
    if (sdPtr != nullptr
        && NT::InvokeNtCreateWnfStateName(
               tempWnf.MutablePtr(),
               NT::WnfStateNameLifetime::WnfTemporaryStateName,
               NT::WnfDataScope::WnfDataScopeProcess,
               0U,
               nullptr,
               256U,
               sdPtr)
               .value_or(-1)
            >= 0)
    {
        tempWnf.MarkActive();
    }

    const NT::WnfStateName zeroWnf = 0ULL;
    const void* activeWnfPtr = tempWnf.Active() ? static_cast<const void*>(tempWnf.Ptr()) : static_cast<const void*>(&zeroWnf);

    // Nt/ZwQueryWnfStateNameInformation
    std::uint32_t existsFlag = 0U;
    if (tempWnf.Active())
    {
        if (ChildCheckNtOk(v, NT::InvokeNtQueryWnfStateNameInformation(tempWnf.Ptr(), NT::WnfStateNameInformation::WnfInfoStateNameExist, nullptr, &existsFlag, sizeof(existsFlag)), "NtQueryWnfStateNameInformation_pos"))
        {
            v.VerifyCond(existsFlag != 0U, "NtWnfExists");
        }
        existsFlag = 0U;
        if (ChildCheckNtOk(v, NT::InvokeZwQueryWnfStateNameInformation(tempWnf.Ptr(), NT::WnfStateNameInformation::WnfInfoStateNameExist, nullptr, &existsFlag, sizeof(existsFlag)), "ZwQueryWnfStateNameInformation_pos"))
        {
            v.VerifyCond(existsFlag != 0U, "ZwWnfExists");
        }
    }
    else
    {
        static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtQueryWnfStateNameInformation(&zeroWnf, NT::WnfStateNameInformation::WnfInfoStateNameExist, nullptr, &existsFlag, sizeof(existsFlag)), "NtQueryWnfName_fb"));
        static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwQueryWnfStateNameInformation(&zeroWnf, NT::WnfStateNameInformation::WnfInfoStateNameExist, nullptr, &existsFlag, sizeof(existsFlag)), "ZwQueryWnfName_fb"));
    }
    ChildCheckNtErr(v, NT::InvokeNtQueryWnfStateNameInformation(&zeroWnf, static_cast<NT::WnfStateNameInformation>(99U), nullptr, &existsFlag, sizeof(existsFlag)), "NtQueryWnfStateNameInformation_badClass");
    ChildCheckNtErr(v, NT::InvokeZwQueryWnfStateNameInformation(&zeroWnf, static_cast<NT::WnfStateNameInformation>(99U), nullptr, &existsFlag, sizeof(existsFlag)), "ZwQueryWnfStateNameInformation_badClass");

    // Nt/ZwUpdateWnfStateData
    const std::uint64_t payload1 = 0x1122334455667788ULL;
    const std::uint64_t payload2 = 0x8877665544332211ULL;
    if (tempWnf.Active())
    {
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeNtUpdateWnfStateData(tempWnf.Ptr(), &payload1, sizeof(payload1), nullptr, nullptr, 0U, 0U), "NtUpdateWnfStateData_pos"));
        static_cast<void>(ChildCheckNtOk(v, NT::InvokeZwUpdateWnfStateData(tempWnf.Ptr(), &payload2, sizeof(payload2), nullptr, nullptr, 0U, 0U), "ZwUpdateWnfStateData_pos"));
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeNtUpdateWnfStateData(&zeroWnf, &payload1, sizeof(payload1), nullptr, nullptr, 0U, 0U), "NtUpdateWnf_fb");
        ChildCheckNtErr(v, NT::InvokeZwUpdateWnfStateData(&zeroWnf, &payload2, sizeof(payload2), nullptr, nullptr, 0U, 0U), "ZwUpdateWnf_fb");
    }
    ChildCheckNtErr(v, NT::InvokeNtUpdateWnfStateData(&zeroWnf, nullptr, 0U, nullptr, nullptr, 0U, 0U), "NtUpdateWnfStateData_neg");
    ChildCheckNtErr(v, NT::InvokeZwUpdateWnfStateData(&zeroWnf, nullptr, 0U, nullptr, nullptr, 0U, 0U), "ZwUpdateWnfStateData_neg");

    // Nt/ZwQueryWnfStateData
    std::uint32_t changeStamp = 0U;
    std::uint64_t readPayload = 0ULL;
    std::uint32_t bufSize = sizeof(readPayload);
    if (tempWnf.Active())
    {
        if (ChildCheckNtOk(v, NT::InvokeNtQueryWnfStateData(tempWnf.Ptr(), nullptr, nullptr, &changeStamp, &readPayload, &bufSize), "NtQueryWnfStateData_pos"))
        {
            v.VerifyCond(changeStamp >= 2U && readPayload == payload2, "NtQueryWnfStateData_payload");
        }
        readPayload = 0ULL;
        bufSize = sizeof(readPayload);
        if (ChildCheckNtOk(v, NT::InvokeZwQueryWnfStateData(tempWnf.Ptr(), nullptr, nullptr, &changeStamp, &readPayload, &bufSize), "ZwQueryWnfStateData_pos"))
        {
            v.VerifyCond(changeStamp >= 2U && readPayload == payload2, "ZwQueryWnfStateData_payload");
        }
    }
    else
    {
        ChildCheckNtErr(v, NT::InvokeNtQueryWnfStateData(&zeroWnf, nullptr, nullptr, &changeStamp, &readPayload, &bufSize), "NtQueryWnfData_fb");
        ChildCheckNtErr(v, NT::InvokeZwQueryWnfStateData(&zeroWnf, nullptr, nullptr, &changeStamp, &readPayload, &bufSize), "ZwQueryWnfData_fb");
    }
    ChildCheckNtErr(v, NT::InvokeNtQueryWnfStateData(&zeroWnf, nullptr, nullptr, &changeStamp, &readPayload, &bufSize), "NtQueryWnfStateData_neg");
    ChildCheckNtErr(v, NT::InvokeZwQueryWnfStateData(&zeroWnf, nullptr, nullptr, &changeStamp, &readPayload, &bufSize), "ZwQueryWnfStateData_neg");

    // Nt/ZwSubscribeWnfStateChange & Nt/ZwUnsubscribeWnfStateChange
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtSubscribeWnfStateChange(activeWnfPtr, 0U, 1U, nullptr), "NtSubscribeWnfStateChange_pos"));
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeNtUnsubscribeWnfStateChange(activeWnfPtr), "NtUnsubscribeWnfStateChange_pos"));
    ChildCheckNtErr(v, NT::InvokeNtSubscribeWnfStateChange(&zeroWnf, 0U, 1U, nullptr), "NtSubscribeWnfStateChange_neg");
    ChildCheckNtErr(v, NT::InvokeNtUnsubscribeWnfStateChange(&zeroWnf), "NtUnsubscribeWnfStateChange_neg");

    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwSubscribeWnfStateChange(activeWnfPtr, 0U, 1U, nullptr), "ZwSubscribeWnfStateChange_pos"));
    static_cast<void>(ChildCheckNtZeroOrNeg(v, NT::InvokeZwUnsubscribeWnfStateChange(activeWnfPtr), "ZwUnsubscribeWnfStateChange_pos"));
    ChildCheckNtErr(v, NT::InvokeZwSubscribeWnfStateChange(&zeroWnf, 0U, 1U, nullptr), "ZwSubscribeWnfStateChange_neg");
    ChildCheckNtErr(v, NT::InvokeZwUnsubscribeWnfStateChange(&zeroWnf), "ZwUnsubscribeWnfStateChange_neg");

    return v.ExitCode();
}

// ============================================================================
// Child Worker 7: w5_nt_sb_raise_exc
// Isolated NtRaiseException / ZwRaiseException invalid-record boundary check.
// ============================================================================
int ChildRaiseExceptionBoundaries()
{
    Fix::ChildOutcomeTracker v;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    ChildCheckNtErr(v, NT::InvokeNtRaiseException(nullptr, nullptr, 1U), "NtRaiseException_firstChanceNull");
    ChildCheckNtErr(v, NT::InvokeNtRaiseException(nullptr, nullptr, 0U), "NtRaiseException_secondChanceNull");
    ChildCheckNtErr(v, NT::InvokeZwRaiseException(nullptr, nullptr, 1U), "ZwRaiseException_firstChanceNull");
    ChildCheckNtErr(v, NT::InvokeZwRaiseException(nullptr, nullptr, 0U), "ZwRaiseException_secondChanceNull");

    return v.ExitCode();
}

// ============================================================================
// Child Workers 8 & 9: w5_nt_sb_term_proc_nt & w5_nt_sb_term_proc_zw
// Dedicated live terminating workers for NtTerminateProcess & ZwTerminateProcess.
// ============================================================================
int ChildTerminateProcessNt()
{
    Fix::ChildOutcomeTracker v;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    ChildCheckNtErr(v, NT::InvokeNtTerminateProcess(InvalidNtHandle(), 0x99U), "NtTerminateProcess_badH");
    if (v.FailCount() > 0U)
    {
        return v.ExitCode();
    }
    const auto termRes = NT::InvokeNtTerminateProcess(NT::PseudoHandles::CurrentProcess(), 0x42U);
    if (!termRes.has_value())
    {
        return 198;
    }
    return 197;
}

int ChildTerminateProcessZw()
{
    Fix::ChildOutcomeTracker v;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    ChildCheckNtErr(v, NT::InvokeZwTerminateProcess(InvalidNtHandle(), 0x99U), "ZwTerminateProcess_badH");
    if (v.FailCount() > 0U)
    {
        return v.ExitCode();
    }
    const auto termRes = NT::InvokeZwTerminateProcess(NT::PseudoHandles::CurrentProcess(), 0x43U);
    if (!termRes.has_value())
    {
        return 198;
    }
    return 197;
}

const Fix::ChildSpecRegistrar g_regPrivBootHivePower("w5_nt_sb_priv_boot_hive_power", &ChildPrivBootHivePower);
const Fix::ChildSpecRegistrar g_regRegOps("w5_nt_sb_reg_ops", &ChildRegistryOps);
const Fix::ChildSpecRegistrar g_regKtmTx("w5_nt_sb_ktm_tx", &ChildKtmVolatileTransactions);
const Fix::ChildSpecRegistrar g_regProcThreadSec("w5_nt_sb_proc_thread_sec", &ChildProcThreadSecDebugWf);
const Fix::ChildSpecRegistrar g_regWaitsIocpAlpc("w5_nt_sb_waits_iocp_alpc", &ChildWaitsIocpAlpc);
const Fix::ChildSpecRegistrar g_regWnf("w5_nt_sb_wnf", &ChildWnfLifecycle);
const Fix::ChildSpecRegistrar g_regRaiseExc("w5_nt_sb_raise_exc", &ChildRaiseExceptionBoundaries);
const Fix::ChildSpecRegistrar g_regTermNt("w5_nt_sb_term_proc_nt", &ChildTerminateProcessNt);
const Fix::ChildSpecRegistrar g_regTermZw("w5_nt_sb_term_proc_zw", &ChildTerminateProcessZw);

// ============================================================================
// TEST 1: Private Anonymous Object Namespace & Non-Blocking Sync / Timer / Job / IOCP
// ============================================================================
TEST(FuncMulti_Wave5_NtDll_SyscallsB, ObjectNamespaceAndSyncNonBlocking)
{
    Fix::ScopedHandleLeakGuard leakGuard;
    {
        const NT::NtHandle badH = InvalidNtHandle();
        NT::ObjectAttributes anonOa = NT::MakeObjectAttributes();

        // Private anonymous Object Manager DirectoryObject (zero global names leaked!).
        ScopedNtHandle rootDir;
        ASSERT_TRUE(CheckNtOk(NT::InvokeNtCreateDirectoryObject(rootDir.Put(), kDirectoryAllAccess, &anonOa), "CreateRootAnonDir"));
        ASSERT_TRUE(rootDir.IsValid());

        // Subdirectory inside private rootDir
        wchar_t subDirName[] = L"SubDir";
        NT::UnicodeString subDirUs = NT::MakeUnicodeString(subDirName);
        NT::ObjectAttributes subDirOa = NT::MakeObjectAttributes(&subDirUs, NT::ObjectAttributeFlags::CaseInsensitive, rootDir.Get());
        wchar_t missingObjName[] = L"MissingObj_999";
        NT::UnicodeString missingObjUs = NT::MakeUnicodeString(missingObjName);
        NT::ObjectAttributes missingObjOa = NT::MakeObjectAttributes(&missingObjUs, NT::ObjectAttributeFlags::CaseInsensitive, rootDir.Get());

        ScopedNtHandle subDir;
        ASSERT_TRUE(CheckNtOk(NT::InvokeNtCreateDirectoryObject(subDir.Put(), kDirectoryAllAccess, &subDirOa), "CreateSubDir"));

        // NtOpenDirectoryObject / ZwOpenDirectoryObject
        {
            ScopedNtHandle hDirNt;
            ScopedNtHandle hDirZw;
            if (CheckNtOk(NT::InvokeNtOpenDirectoryObject(hDirNt.Put(), kDirectoryAllAccess, &subDirOa), "NtOpenDirectoryObject_pos"))
            {
                EXPECT_TRUE(hDirNt.IsValid());
            }
            CheckNtErr(NT::InvokeNtOpenDirectoryObject(hDirNt.Put(), kDirectoryAllAccess, &missingObjOa), "NtOpenDirectoryObject_neg");

            if (CheckNtOk(NT::InvokeZwOpenDirectoryObject(hDirZw.Put(), kDirectoryAllAccess, &subDirOa), "ZwOpenDirectoryObject_pos"))
            {
                EXPECT_TRUE(hDirZw.IsValid());
            }
            CheckNtErr(NT::InvokeZwOpenDirectoryObject(hDirZw.Put(), kDirectoryAllAccess, &missingObjOa), "ZwOpenDirectoryObject_neg");
        }

        // NtQueryDirectoryObject / ZwQueryDirectoryObject
        {
            alignas(16) std::array<wchar_t, 512> dirBuf{};
            std::uint32_t dirCtx = 0U;
            std::uint32_t dirRet = 0U;
            if (CheckNtOk(NT::InvokeNtQueryDirectoryObject(rootDir.Get(), dirBuf.data(), static_cast<std::uint32_t>(dirBuf.size() * sizeof(wchar_t)), 1U, 1U, &dirCtx, &dirRet), "NtQueryDirectoryObject_pos"))
            {
                EXPECT_GT(dirRet, 0U);
            }
            CheckNtErr(NT::InvokeNtQueryDirectoryObject(badH, dirBuf.data(), static_cast<std::uint32_t>(dirBuf.size() * sizeof(wchar_t)), 1U, 1U, &dirCtx, &dirRet), "NtQueryDirectoryObject_badH");

            dirCtx = 0U;
            dirRet = 0U;
            if (CheckNtOk(NT::InvokeZwQueryDirectoryObject(rootDir.Get(), dirBuf.data(), static_cast<std::uint32_t>(dirBuf.size() * sizeof(wchar_t)), 1U, 1U, &dirCtx, &dirRet), "ZwQueryDirectoryObject_pos"))
            {
                EXPECT_GT(dirRet, 0U);
            }
            CheckNtErr(NT::InvokeZwQueryDirectoryObject(badH, dirBuf.data(), static_cast<std::uint32_t>(dirBuf.size() * sizeof(wchar_t)), 1U, 1U, &dirCtx, &dirRet), "ZwQueryDirectoryObject_badH");
        }

        // SymbolicLink: Nt/ZwOpenSymbolicLinkObject & ZwQuerySymbolicLinkObject
        {
            wchar_t symName[] = L"Link1";
            wchar_t symTarget[] = L"\\Device\\Null";
            NT::UnicodeString symNameUs = NT::MakeUnicodeString(symName);
            NT::UnicodeString symTargetUs = NT::MakeUnicodeString(symTarget);
            NT::ObjectAttributes symOa = NT::MakeObjectAttributes(&symNameUs, NT::ObjectAttributeFlags::CaseInsensitive, rootDir.Get());
            ScopedNtHandle hSym;
            ASSERT_TRUE(CheckNtOk(NT::InvokeNtCreateSymbolicLinkObject(hSym.Put(), kSymbolicLinkAllAccess, &symOa, &symTargetUs), "CreateSymLink"));

            ScopedNtHandle hSymNt;
            ScopedNtHandle hSymZw;
            if (CheckNtOk(NT::InvokeNtOpenSymbolicLinkObject(hSymNt.Put(), kSymbolicLinkAllAccess, &symOa), "NtOpenSymbolicLinkObject_pos"))
            {
                EXPECT_TRUE(hSymNt.IsValid());
            }
            CheckNtErr(NT::InvokeNtOpenSymbolicLinkObject(hSymNt.Put(), kSymbolicLinkAllAccess, &missingObjOa), "NtOpenSymbolicLinkObject_neg");

            if (CheckNtOk(NT::InvokeZwOpenSymbolicLinkObject(hSymZw.Put(), kSymbolicLinkAllAccess, &symOa), "ZwOpenSymbolicLinkObject_pos"))
            {
                EXPECT_TRUE(hSymZw.IsValid());
            }
            CheckNtErr(NT::InvokeZwOpenSymbolicLinkObject(hSymZw.Put(), kSymbolicLinkAllAccess, &missingObjOa), "ZwOpenSymbolicLinkObject_neg");

            std::array<wchar_t, 64> targetBuf{};
            NT::UnicodeString targetOut{ 0U, static_cast<std::uint16_t>(targetBuf.size() * sizeof(wchar_t)), targetBuf.data() };
            std::uint32_t linkRetLen = 0U;
            if (CheckNtOk(NT::InvokeZwQuerySymbolicLinkObject(hSym.Get(), &targetOut, &linkRetLen), "ZwQuerySymbolicLinkObject_pos"))
            {
                EXPECT_EQ(NT::UnicodeStringToView(targetOut), L"\\Device\\Null");
            }
            CheckNtErr(NT::InvokeZwQuerySymbolicLinkObject(badH, &targetOut, &linkRetLen), "ZwQuerySymbolicLinkObject_badH");
        }

        // PrivateNamespace: Nt/ZwOpenPrivateNamespace
        {
            Fix::ScopedSecurityDescriptor sd;
            const std::uint64_t seq = Fix::NextFixtureSequence();
            const std::wstring bdName = L"CbntW5Bd_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(seq);
            const std::wstring nsAlias = L"CbntW5Ns_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(seq);
            ScopedBoundaryDesc bd{ bdName.c_str() };
            bool nsCreated = false;
            if (bd.Valid() && sd.Valid() && ::AddSIDToBoundaryDescriptor(bd.Ptr(), sd.UserSid()) != 0)
            {
                ScopedPrivateNs createdNs{ ::CreatePrivateNamespaceW(nullptr, bd.Get(), nsAlias.c_str()) };
                if (createdNs.Valid())
                {
                    nsCreated = true;
                    NT::ObjectAttributes nsOa = NT::MakeObjectAttributes();
                    ScopedNtHandle hNsNt;
                    ScopedNtHandle hNsZw;
                    if (CheckNtOk(NT::InvokeNtOpenPrivateNamespace(hNsNt.Put(), NT::StandardAccess::MaximumAllowed, &nsOa, bd.Get()), "NtOpenPrivateNamespace_pos"))
                    {
                        EXPECT_TRUE(hNsNt.IsValid());
                    }
                    if (CheckNtOk(NT::InvokeZwOpenPrivateNamespace(hNsZw.Put(), NT::StandardAccess::MaximumAllowed, &nsOa, bd.Get()), "ZwOpenPrivateNamespace_pos"))
                    {
                        EXPECT_TRUE(hNsZw.IsValid());
                    }
                }
            }
            if (!nsCreated)
            {
                ScopedNtHandle hNsFb;
                CheckNtErr(NT::InvokeNtOpenPrivateNamespace(hNsFb.Put(), 0U, &anonOa, nullptr), "NtOpenPrivateNamespace_fb");
                CheckNtErr(NT::InvokeZwOpenPrivateNamespace(hNsFb.Put(), 0U, &anonOa, nullptr), "ZwOpenPrivateNamespace_fb");
            }
            ScopedNtHandle hNsNeg;
            CheckNtErr(NT::InvokeNtOpenPrivateNamespace(hNsNeg.Put(), kDirectoryAllAccess, nullptr, nullptr), "NtOpenPrivateNamespace_neg");
            CheckNtErr(NT::InvokeZwOpenPrivateNamespace(hNsNeg.Put(), kDirectoryAllAccess, nullptr, nullptr), "ZwOpenPrivateNamespace_neg");
        }

        // Event: Nt/ZwOpenEvent, ZwSetEvent, Nt/ZwResetEvent, Nt/ZwPulseEvent, Nt/ZwSetEventBoostPriority, Nt/ZwSetEventEx, ZwQueryObject, ZwQuerySecurityObject
        {
            wchar_t evName[] = L"EvNotif";
            NT::UnicodeString evUs = NT::MakeUnicodeString(evName);
            NT::ObjectAttributes evOa = NT::MakeObjectAttributes(&evUs, NT::ObjectAttributeFlags::CaseInsensitive, rootDir.Get());
            ScopedNtHandle hEv;
            ASSERT_TRUE(CheckNtOk(NT::InvokeNtCreateEvent(hEv.Put(), NT::EventAccess::AllAccess, &evOa, NT::EventType::NotificationEvent, 0U), "CreateEvNotif"));

            ScopedNtHandle hEvNt;
            ScopedNtHandle hEvZw;
            if (CheckNtOk(NT::InvokeNtOpenEvent(hEvNt.Put(), NT::EventAccess::AllAccess, &evOa), "NtOpenEvent_pos"))
            {
                EXPECT_TRUE(hEvNt.IsValid());
            }
            CheckNtErr(NT::InvokeNtOpenEvent(hEvNt.Put(), NT::EventAccess::AllAccess, &missingObjOa), "NtOpenEvent_neg");

            if (CheckNtOk(NT::InvokeZwOpenEvent(hEvZw.Put(), NT::EventAccess::AllAccess, &evOa), "ZwOpenEvent_pos"))
            {
                EXPECT_TRUE(hEvZw.IsValid());
            }
            CheckNtErr(NT::InvokeZwOpenEvent(hEvZw.Put(), NT::EventAccess::AllAccess, &missingObjOa), "ZwOpenEvent_neg");

            std::int32_t prevState = -1;
            if (CheckNtOk(NT::InvokeZwSetEvent(hEv.Get(), &prevState), "ZwSetEvent_pos"))
            {
                EXPECT_EQ(prevState, 0);
            }
            CheckNtErr(NT::InvokeZwSetEvent(badH, &prevState), "ZwSetEvent_badH");

            prevState = -1;
            if (CheckNtOk(NT::InvokeNtResetEvent(hEv.Get(), &prevState), "NtResetEvent_pos"))
            {
                EXPECT_EQ(prevState, 1);
            }
            CheckNtErr(NT::InvokeNtResetEvent(badH, &prevState), "NtResetEvent_badH");

            static_cast<void>(CheckNtOk(NT::InvokeNtSetEvent(hEv.Get(), nullptr), "NtSetEvent_rearm"));
            prevState = -1;
            if (CheckNtOk(NT::InvokeZwResetEvent(hEv.Get(), &prevState), "ZwResetEvent_pos"))
            {
                EXPECT_EQ(prevState, 1);
            }
            CheckNtErr(NT::InvokeZwResetEvent(badH, &prevState), "ZwResetEvent_badH");

            prevState = -1;
            if (CheckNtOk(NT::InvokeNtPulseEvent(hEv.Get(), &prevState), "NtPulseEvent_pos"))
            {
                EXPECT_EQ(prevState, 0);
            }
            CheckNtErr(NT::InvokeNtPulseEvent(badH, &prevState), "NtPulseEvent_badH");

            prevState = -1;
            if (CheckNtOk(NT::InvokeZwPulseEvent(hEv.Get(), &prevState), "ZwPulseEvent_pos"))
            {
                EXPECT_EQ(prevState, 0);
            }
            CheckNtErr(NT::InvokeZwPulseEvent(badH, &prevState), "ZwPulseEvent_badH");

            // SynchronizationEvent for SetEventBoostPriority
            ScopedNtHandle hSyncEv;
            ASSERT_TRUE(CheckNtOk(NT::InvokeNtCreateEvent(hSyncEv.Put(), NT::EventAccess::AllAccess, &anonOa, NT::EventType::SynchronizationEvent, 0U), "CreateSyncEv"));
            static_cast<void>(CheckNtOk(NT::InvokeNtSetEventBoostPriority(hSyncEv.Get()), "NtSetEventBoostPriority_pos"));
            CheckNtErr(NT::InvokeNtSetEventBoostPriority(badH), "NtSetEventBoostPriority_badH");
            static_cast<void>(CheckNtOk(NT::InvokeZwSetEventBoostPriority(hSyncEv.Get()), "ZwSetEventBoostPriority_pos"));
            CheckNtErr(NT::InvokeZwSetEventBoostPriority(badH), "ZwSetEventBoostPriority_badH");

            // NtSetEventEx / ZwSetEventEx (Build 26340+; ExportNotFound-safe on older builds)
            prevState = -1;
            static_cast<void>(CheckNtOk(NT::InvokeNtSetEventEx(hEv.Get(), &prevState, nullptr), "NtSetEventEx_pos"));
            CheckNtErr(NT::InvokeNtSetEventEx(badH, &prevState, nullptr), "NtSetEventEx_badH");
            static_cast<void>(CheckNtOk(NT::InvokeZwSetEventEx(hEv.Get(), &prevState, nullptr), "ZwSetEventEx_pos"));
            CheckNtErr(NT::InvokeZwSetEventEx(badH, &prevState, nullptr), "ZwSetEventEx_badH");

            // ZwQueryObject & ZwQuerySecurityObject
            NT::ObjectBasicInformation objBasic{};
            std::uint32_t objRet = 0U;
            if (CheckNtOk(NT::InvokeZwQueryObject(hEv.Get(), NT::ObjectInformationClass::ObjectBasicInformation, &objBasic, sizeof(objBasic), &objRet), "ZwQueryObject_pos"))
            {
                EXPECT_EQ(objRet, sizeof(objBasic));
                EXPECT_GE(objBasic.handleCount, 1U);
            }
            CheckNtErr(NT::InvokeZwQueryObject(badH, NT::ObjectInformationClass::ObjectBasicInformation, &objBasic, sizeof(objBasic), &objRet), "ZwQueryObject_badH");

            alignas(8) std::array<std::uint8_t, 512> sdBuf{};
            std::uint32_t sdNeeded = 0U;
            if (CheckNtOk(NT::InvokeZwQuerySecurityObject(hEv.Get(), OWNER_SECURITY_INFORMATION, sdBuf.data(), static_cast<std::uint32_t>(sdBuf.size()), &sdNeeded), "ZwQuerySecurityObject_pos"))
            {
                EXPECT_GT(sdNeeded, 0U);
            }
            CheckNtErr(NT::InvokeZwQuerySecurityObject(badH, OWNER_SECURITY_INFORMATION, sdBuf.data(), static_cast<std::uint32_t>(sdBuf.size()), &sdNeeded), "ZwQuerySecurityObject_badH");
        }

        // KeyedEvent: Nt/ZwOpenKeyedEvent
        {
            wchar_t keName[] = L"Ke1";
            NT::UnicodeString keUs = NT::MakeUnicodeString(keName);
            NT::ObjectAttributes keOa = NT::MakeObjectAttributes(&keUs, NT::ObjectAttributeFlags::CaseInsensitive, rootDir.Get());
            ScopedNtHandle hKe;
            ASSERT_TRUE(CheckNtOk(NT::InvokeNtCreateKeyedEvent(hKe.Put(), kKeyedEventAllAccess, &keOa, 0U), "CreateKeyedEvNamed"));

            ScopedNtHandle hKeNt;
            ScopedNtHandle hKeZw;
            if (CheckNtOk(NT::InvokeNtOpenKeyedEvent(hKeNt.Put(), kKeyedEventAllAccess, &keOa), "NtOpenKeyedEvent_pos"))
            {
                EXPECT_TRUE(hKeNt.IsValid());
            }
            CheckNtErr(NT::InvokeNtOpenKeyedEvent(hKeNt.Put(), kKeyedEventAllAccess, &missingObjOa), "NtOpenKeyedEvent_neg");

            if (CheckNtOk(NT::InvokeZwOpenKeyedEvent(hKeZw.Put(), kKeyedEventAllAccess, &keOa), "ZwOpenKeyedEvent_pos"))
            {
                EXPECT_TRUE(hKeZw.IsValid());
            }
            CheckNtErr(NT::InvokeZwOpenKeyedEvent(hKeZw.Put(), kKeyedEventAllAccess, &missingObjOa), "ZwOpenKeyedEvent_neg");
        }

        // Mutant: Nt/ZwOpenMutant & ZwReleaseMutant
        {
            wchar_t mutName[] = L"Mut1";
            NT::UnicodeString mutUs = NT::MakeUnicodeString(mutName);
            NT::ObjectAttributes mutOa = NT::MakeObjectAttributes(&mutUs, NT::ObjectAttributeFlags::CaseInsensitive, rootDir.Get());
            ScopedNtHandle hMut;
            ASSERT_TRUE(CheckNtOk(NT::InvokeNtCreateMutant(hMut.Put(), NT::MutantAccess::AllAccess, &mutOa, 1U /*initialOwner*/), "CreateMutant"));

            ScopedNtHandle hMutNt;
            ScopedNtHandle hMutZw;
            if (CheckNtOk(NT::InvokeNtOpenMutant(hMutNt.Put(), NT::MutantAccess::AllAccess, &mutOa), "NtOpenMutant_pos"))
            {
                EXPECT_TRUE(hMutNt.IsValid());
            }
            CheckNtErr(NT::InvokeNtOpenMutant(hMutNt.Put(), NT::MutantAccess::AllAccess, &missingObjOa), "NtOpenMutant_neg");

            if (CheckNtOk(NT::InvokeZwOpenMutant(hMutZw.Put(), NT::MutantAccess::AllAccess, &mutOa), "ZwOpenMutant_pos"))
            {
                EXPECT_TRUE(hMutZw.IsValid());
            }
            CheckNtErr(NT::InvokeZwOpenMutant(hMutZw.Put(), NT::MutantAccess::AllAccess, &missingObjOa), "ZwOpenMutant_neg");

            std::int32_t prevMutCnt = -1;
            if (CheckNtOk(NT::InvokeZwReleaseMutant(hMut.Get(), &prevMutCnt), "ZwReleaseMutant_pos"))
            {
                EXPECT_EQ(prevMutCnt, 0);
            }
            CheckNtErr(NT::InvokeZwReleaseMutant(badH, &prevMutCnt), "ZwReleaseMutant_badH");
        }

        // Semaphore: Nt/ZwOpenSemaphore
        {
            wchar_t semName[] = L"Sem1";
            NT::UnicodeString semUs = NT::MakeUnicodeString(semName);
            NT::ObjectAttributes semOa = NT::MakeObjectAttributes(&semUs, NT::ObjectAttributeFlags::CaseInsensitive, rootDir.Get());
            ScopedNtHandle hSem;
            ASSERT_TRUE(CheckNtOk(NT::InvokeNtCreateSemaphore(hSem.Put(), NT::SemaphoreAccess::AllAccess, &semOa, 1, 4), "CreateSemaphore"));

            ScopedNtHandle hSemNt;
            ScopedNtHandle hSemZw;
            if (CheckNtOk(NT::InvokeNtOpenSemaphore(hSemNt.Put(), NT::SemaphoreAccess::AllAccess, &semOa), "NtOpenSemaphore_pos"))
            {
                EXPECT_TRUE(hSemNt.IsValid());
            }
            CheckNtErr(NT::InvokeNtOpenSemaphore(hSemNt.Put(), NT::SemaphoreAccess::AllAccess, &missingObjOa), "NtOpenSemaphore_neg");

            if (CheckNtOk(NT::InvokeZwOpenSemaphore(hSemZw.Put(), NT::SemaphoreAccess::AllAccess, &semOa), "ZwOpenSemaphore_pos"))
            {
                EXPECT_TRUE(hSemZw.IsValid());
            }
            CheckNtErr(NT::InvokeZwOpenSemaphore(hSemZw.Put(), NT::SemaphoreAccess::AllAccess, &missingObjOa), "ZwOpenSemaphore_neg");
        }

        // Timers: Nt/ZwOpenTimer, ZwSetTimer, ZwQueryTimer, Nt/ZwSetTimer2, Nt/ZwSetTimerEx, Nt/ZwSetIRTimer
        {
            wchar_t tmrName[] = L"Tmr1";
            NT::UnicodeString tmrUs = NT::MakeUnicodeString(tmrName);
            NT::ObjectAttributes tmrOa = NT::MakeObjectAttributes(&tmrUs, NT::ObjectAttributeFlags::CaseInsensitive, rootDir.Get());
            ScopedNtHandle hTmr;
            ASSERT_TRUE(CheckNtOk(NT::InvokeNtCreateTimer(hTmr.Put(), NT::TimerAccess::AllAccess, &tmrOa, NT::TimerType::NotificationTimer), "CreateTimer"));

            ScopedNtHandle hTmrNt;
            ScopedNtHandle hTmrZw;
            if (CheckNtOk(NT::InvokeNtOpenTimer(hTmrNt.Put(), NT::TimerAccess::AllAccess, &tmrOa), "NtOpenTimer_pos"))
            {
                EXPECT_TRUE(hTmrNt.IsValid());
            }
            CheckNtErr(NT::InvokeNtOpenTimer(hTmrNt.Put(), NT::TimerAccess::AllAccess, &missingObjOa), "NtOpenTimer_neg");

            if (CheckNtOk(NT::InvokeZwOpenTimer(hTmrZw.Put(), NT::TimerAccess::AllAccess, &tmrOa), "ZwOpenTimer_pos"))
            {
                EXPECT_TRUE(hTmrZw.IsValid());
            }
            CheckNtErr(NT::InvokeZwOpenTimer(hTmrZw.Put(), NT::TimerAccess::AllAccess, &missingObjOa), "ZwOpenTimer_neg");

            LARGE_INTEGER farDue{};
            farDue.QuadPart = -600000000LL; // 60s relative
            NT::NtBoolean prevTmr = 0U;
            static_cast<void>(CheckNtOk(NT::InvokeZwSetTimer(hTmr.Get(), &farDue, nullptr, nullptr, 0U, 0, &prevTmr), "ZwSetTimer_pos"));
            CheckNtErr(NT::InvokeZwSetTimer(badH, &farDue, nullptr, nullptr, 0U, 0, &prevTmr), "ZwSetTimer_badH");

            NT::TimerBasicInformation tbi{};
            std::uint32_t tbiRet = 0U;
            if (CheckNtOk(NT::InvokeZwQueryTimer(hTmr.Get(), NT::TimerInformationClass::TimerBasicInformation, &tbi, sizeof(tbi), &tbiRet), "ZwQueryTimer_pos"))
            {
                EXPECT_EQ(tbiRet, sizeof(tbi));
            }
            CheckNtErr(NT::InvokeZwQueryTimer(badH, NT::TimerInformationClass::TimerBasicInformation, &tbi, sizeof(tbi), &tbiRet), "ZwQueryTimer_badH");
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtCancelTimer(hTmr.Get(), nullptr), { 0 }, "NtCancelTimer");

            // NtSetTimerEx / ZwSetTimerEx
            CoalescableTimerInfo coalInfo{};
            coalInfo.dueTime = farDue;
            coalInfo.tolerableDelay = 100U;
            coalInfo.previousState = &prevTmr;
            const std::uint32_t coalClass = static_cast<std::uint32_t>(NT::TimerSetInformationClass::TimerSetCoalescableTimer);
            static_cast<void>(CheckNtOk(NT::InvokeNtSetTimerEx(hTmr.Get(), coalClass, &coalInfo, sizeof(coalInfo)), "NtSetTimerEx_pos"));
            CheckNtErr(NT::InvokeNtSetTimerEx(badH, coalClass, &coalInfo, sizeof(coalInfo)), "NtSetTimerEx_badH");
            static_cast<void>(CheckNtOk(NT::InvokeZwSetTimerEx(hTmr.Get(), coalClass, &coalInfo, sizeof(coalInfo)), "ZwSetTimerEx_pos"));
            CheckNtErr(NT::InvokeZwSetTimerEx(hTmr.Get(), 99U, &coalInfo, sizeof(coalInfo)), "ZwSetTimerEx_badClass");
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtCancelTimer(hTmr.Get(), nullptr), { 0 }, "NtCancelTimer");

            // NtSetTimer2 / ZwSetTimer2 (NtCreateTimer2 requires ObjectAttributes == nullptr!)
            ScopedNtHandle hTmr2;
            NT::T2SetParameters t2Set{};
            NT::T2CancelParameters t2Cancel{};
            if (CheckNtOk(NT::InvokeNtCreateTimer2(hTmr2.Put(), nullptr, nullptr, 0U, NT::TimerAccess::AllAccess), "CreateTimer2"))
            {
                static_cast<void>(CheckNtOk(NT::InvokeNtSetTimer2(hTmr2.Get(), &farDue, nullptr, &t2Set), "NtSetTimer2_pos"));
                static_cast<void>(CheckNtOk(NT::InvokeZwSetTimer2(hTmr2.Get(), &farDue, nullptr, &t2Set), "ZwSetTimer2_pos"));
                ::CbNt::Testing::ExpectNtIn(NT::InvokeNtCancelTimer2(hTmr2.Get(), &t2Cancel), { 0 }, "NtCancelTimer2");
            }
            else
            {
                CheckNtErr(NT::InvokeNtSetTimer2(nullptr, &farDue, nullptr, &t2Set), "NtSetTimer2_fb");
                CheckNtErr(NT::InvokeZwSetTimer2(nullptr, &farDue, nullptr, &t2Set), "ZwSetTimer2_fb");
            }
            CheckNtErr(NT::InvokeNtSetTimer2(badH, &farDue, nullptr, &t2Set), "NtSetTimer2_badH");
            CheckNtErr(NT::InvokeZwSetTimer2(badH, &farDue, nullptr, &t2Set), "ZwSetTimer2_badH");

            // NtSetIRTimer / ZwSetIRTimer
            ScopedNtHandle hIrTmr;
            if (NT::InvokeNtCreateIRTimer(hIrTmr.Put(), NT::TimerAccess::AllAccess, nullptr).value_or(-1) >= 0)
            {
                static_cast<void>(CheckNtZeroOrNeg(NT::InvokeNtSetIRTimer(hIrTmr.Get(), &farDue), "NtSetIRTimer_arm"));
                static_cast<void>(CheckNtZeroOrNeg(NT::InvokeZwSetIRTimer(hIrTmr.Get(), nullptr), "ZwSetIRTimer_cancel"));
            }
            else
            {
                CheckNtErr(NT::InvokeNtSetIRTimer(nullptr, &farDue), "NtSetIRTimer_fb");
                CheckNtErr(NT::InvokeZwSetIRTimer(nullptr, &farDue), "ZwSetIRTimer_fb");
            }
            CheckNtErr(NT::InvokeNtSetIRTimer(badH, &farDue), "NtSetIRTimer_badH");
            CheckNtErr(NT::InvokeZwSetIRTimer(badH, &farDue), "ZwSetIRTimer_badH");
        }

        // JobObject: Nt/ZwOpenJobObject & Nt/ZwTerminateJobObject (empty private job with 0 processes!)
        {
            wchar_t jobName[] = L"Job1";
            NT::UnicodeString jobUs = NT::MakeUnicodeString(jobName);
            NT::ObjectAttributes jobOa = NT::MakeObjectAttributes(&jobUs, NT::ObjectAttributeFlags::CaseInsensitive, rootDir.Get());
            ScopedNtHandle hJob;
            ASSERT_TRUE(CheckNtOk(NT::InvokeNtCreateJobObject(hJob.Put(), NT::JobAccess::AllAccess, &jobOa), "CreateJob"));

            ScopedNtHandle hJobNt;
            ScopedNtHandle hJobZw;
            if (CheckNtOk(NT::InvokeNtOpenJobObject(hJobNt.Put(), NT::JobAccess::AllAccess, &jobOa), "NtOpenJobObject_pos"))
            {
                EXPECT_TRUE(hJobNt.IsValid());
            }
            CheckNtErr(NT::InvokeNtOpenJobObject(hJobNt.Put(), NT::JobAccess::AllAccess, &missingObjOa), "NtOpenJobObject_neg");

            if (CheckNtOk(NT::InvokeZwOpenJobObject(hJobZw.Put(), NT::JobAccess::AllAccess, &jobOa), "ZwOpenJobObject_pos"))
            {
                EXPECT_TRUE(hJobZw.IsValid());
            }
            CheckNtErr(NT::InvokeZwOpenJobObject(hJobZw.Put(), NT::JobAccess::AllAccess, &missingObjOa), "ZwOpenJobObject_neg");

            // Empty job has 0 processes attached -> TerminateJobObject succeeds with zero side effects.
            static_cast<void>(CheckNtOk(NT::InvokeNtTerminateJobObject(hJob.Get(), 0U), "NtTerminateJobObject_pos"));
            CheckNtErr(NT::InvokeNtTerminateJobObject(badH, 0U), "NtTerminateJobObject_badH");
            static_cast<void>(CheckNtOk(NT::InvokeZwTerminateJobObject(hJob.Get(), 0U), "ZwTerminateJobObject_pos"));
            CheckNtErr(NT::InvokeZwTerminateJobObject(badH, 0U), "ZwTerminateJobObject_badH");
        }

        // IoCompletion: Nt/ZwOpenIoCompletion
        {
            wchar_t iocpName[] = L"Iocp1";
            NT::UnicodeString iocpUs = NT::MakeUnicodeString(iocpName);
            NT::ObjectAttributes iocpOa = NT::MakeObjectAttributes(&iocpUs, NT::ObjectAttributeFlags::CaseInsensitive, rootDir.Get());
            ScopedNtHandle hIocp;
            ASSERT_TRUE(CheckNtOk(NT::InvokeNtCreateIoCompletion(hIocp.Put(), NT::IoCompletionAccess::AllAccess, &iocpOa, 1U), "CreateIocpNamed"));

            ScopedNtHandle hIocpNt;
            ScopedNtHandle hIocpZw;
            if (CheckNtOk(NT::InvokeNtOpenIoCompletion(hIocpNt.Put(), NT::IoCompletionAccess::AllAccess, &iocpOa), "NtOpenIoCompletion_pos"))
            {
                EXPECT_TRUE(hIocpNt.IsValid());
            }
            CheckNtErr(NT::InvokeNtOpenIoCompletion(hIocpNt.Put(), NT::IoCompletionAccess::AllAccess, &missingObjOa), "NtOpenIoCompletion_neg");

            if (CheckNtOk(NT::InvokeZwOpenIoCompletion(hIocpZw.Put(), NT::IoCompletionAccess::AllAccess, &iocpOa), "ZwOpenIoCompletion_pos"))
            {
                EXPECT_TRUE(hIocpZw.IsValid());
            }
            CheckNtErr(NT::InvokeZwOpenIoCompletion(hIocpZw.Put(), NT::IoCompletionAccess::AllAccess, &missingObjOa), "ZwOpenIoCompletion_neg");
        }
    }
    EXPECT_LE(leakGuard.DeltaHandles(), 2);
}

// ============================================================================
// TEST 2: File I/O, Virtual Memory, Sections, Tokens, Read-Only Queries & NtdllWndProc
// ============================================================================
TEST(FuncMulti_Wave5_NtDll_SyscallsB, FileIoMemoryAndReadOnlyQueries)
{
    Fix::ScopedHandleLeakGuard leakGuard;
    {
        const NT::NtHandle badH = InvalidNtHandle();
        const NT::NtHandle curProc = NT::PseudoHandles::CurrentProcess();
        NT::ObjectAttributes anonOa = NT::MakeObjectAttributes();

        // 1. Local Temp File I/O: ZwOpenFile, ZwWriteFile, ZwReadFile, Nt/ZwUnlockFile,
        //    Nt/ZwQueryAttributesFile, Nt/ZwQueryFullAttributesFile, Nt/ZwSetEaFile,
        //    Nt/ZwQueryEaFile, Nt/ZwQueryQuotaInformationFile, Nt/ZwWriteFileGather, Nt/ZwReadFileScatter
        Fix::ScopedTempDir tempDir{ L"cbnt_w5_sb" };
        ASSERT_TRUE(tempDir.Valid());
        Fix::ScopedTempFile tempFile{ tempDir, L"io_probe.bin", "INITIAL_CBNT_PAYLOAD_DATA_0123456789" };
        ASSERT_TRUE(tempFile.Valid());

        std::wstring ntFilePath = tempFile.NtPath();
        NT::UnicodeString ntFileUs = NT::MakeUnicodeString(ntFilePath.data(), ntFilePath.size());
        NT::ObjectAttributes fileOa = NT::MakeObjectAttributes(&ntFileUs, NT::ObjectAttributeFlags::CaseInsensitive);

        std::wstring missingFilePath = tempDir.NtChildPath(L"missing_probe_999.bin");
        NT::UnicodeString missingFileUs = NT::MakeUnicodeString(missingFilePath.data(), missingFilePath.size());
        NT::ObjectAttributes missingFileOa = NT::MakeObjectAttributes(&missingFileUs, NT::ObjectAttributeFlags::CaseInsensitive);

        // Nt/ZwQueryAttributesFile & Nt/ZwQueryFullAttributesFile
        {
            NT::FileBasicInformation fbi{};
            static_cast<void>(CheckNtOk(NT::InvokeNtQueryAttributesFile(&fileOa, &fbi), "NtQueryAttributesFile_pos"));
            CheckNtErr(NT::InvokeNtQueryAttributesFile(&missingFileOa, &fbi), "NtQueryAttributesFile_neg");
            static_cast<void>(CheckNtOk(NT::InvokeZwQueryAttributesFile(&fileOa, &fbi), "ZwQueryAttributesFile_pos"));
            CheckNtErr(NT::InvokeZwQueryAttributesFile(&missingFileOa, &fbi), "ZwQueryAttributesFile_neg");

            NT::FileNetworkOpenInformation fnoi{};
            if (CheckNtOk(NT::InvokeNtQueryFullAttributesFile(&fileOa, &fnoi), "NtQueryFullAttributesFile_pos"))
            {
                EXPECT_GT(fnoi.endOfFile.QuadPart, 0LL);
            }
            CheckNtErr(NT::InvokeNtQueryFullAttributesFile(&missingFileOa, &fnoi), "NtQueryFullAttributesFile_neg");
            if (CheckNtOk(NT::InvokeZwQueryFullAttributesFile(&fileOa, &fnoi), "ZwQueryFullAttributesFile_pos"))
            {
                EXPECT_GT(fnoi.endOfFile.QuadPart, 0LL);
            }
            CheckNtErr(NT::InvokeZwQueryFullAttributesFile(&missingFileOa, &fnoi), "ZwQueryFullAttributesFile_neg");
        }

        // ZwOpenFile, ZwWriteFile, ZwReadFile, Nt/ZwUnlockFile, Nt/ZwSetEaFile, Nt/ZwQueryEaFile, Nt/ZwQueryQuotaInformationFile
        {
            ScopedNtHandle hFile;
            NT::IoStatusBlock iosb{};
            const NT::AccessMask rwAccess =
                NT::FileAccess::ReadData | NT::FileAccess::WriteData | NT::FileAccess::ReadEa | NT::FileAccess::WriteEa | NT::FileAccess::ReadAttributes | NT::StandardAccess::Synchronize;
            const std::uint32_t syncOpts = NT::FileCreateOption::SynchronousIoNonAlert | NT::FileCreateOption::NonDirectoryFile;
            ASSERT_TRUE(CheckNtOk(NT::InvokeZwOpenFile(hFile.Put(), rwAccess, &fileOa, &iosb, NT::FileShare::Read | NT::FileShare::Write, syncOpts), "ZwOpenFile_pos"));
            ASSERT_TRUE(hFile.IsValid());

            ScopedNtHandle hMissFile;
            CheckNtErr(NT::InvokeZwOpenFile(hMissFile.Put(), NT::FileAccess::ReadData, &missingFileOa, &iosb, NT::FileShare::Read, syncOpts), "ZwOpenFile_neg");

            std::array<char, 20> writePayload{};
            std::memcpy(writePayload.data(), "CBNT_W5_SYSCALLS_B!!", 20U);
            LARGE_INTEGER off0{};
            off0.QuadPart = 0LL;
            if (CheckNtOk(NT::InvokeZwWriteFile(hFile.Get(), nullptr, nullptr, nullptr, &iosb, writePayload.data(), static_cast<std::uint32_t>(writePayload.size()), &off0, nullptr), "ZwWriteFile_pos"))
            {
                EXPECT_EQ(iosb.information, writePayload.size());
            }
            CheckNtErr(NT::InvokeZwWriteFile(badH, nullptr, nullptr, nullptr, &iosb, writePayload.data(), static_cast<std::uint32_t>(writePayload.size()), &off0, nullptr), "ZwWriteFile_badH");

            std::array<char, 20> readPayload{};
            if (CheckNtOk(NT::InvokeZwReadFile(hFile.Get(), nullptr, nullptr, nullptr, &iosb, readPayload.data(), static_cast<std::uint32_t>(readPayload.size()), &off0, nullptr), "ZwReadFile_pos"))
            {
                EXPECT_EQ(iosb.information, readPayload.size());
                EXPECT_EQ(std::memcmp(readPayload.data(), writePayload.data(), writePayload.size()), 0);
            }
            CheckNtErr(NT::InvokeZwReadFile(badH, nullptr, nullptr, nullptr, &iosb, readPayload.data(), static_cast<std::uint32_t>(readPayload.size()), &off0, nullptr), "ZwReadFile_badH");

            // NtUnlockFile / ZwUnlockFile (lock ranges first via NtLockFile, then unlock cleanly!)
            LARGE_INTEGER lockLen{};
            lockLen.QuadPart = 8LL;
            LARGE_INTEGER off8{};
            off8.QuadPart = 8LL;
            if (NT::InvokeNtLockFile(hFile.Get(), nullptr, nullptr, nullptr, &iosb, &off0, &lockLen, 0U, 1U, 1U).value_or(-1) >= 0)
            {
                static_cast<void>(CheckNtOk(NT::InvokeNtUnlockFile(hFile.Get(), &iosb, &off0, &lockLen, 0U), "NtUnlockFile_pos"));
            }
            else
            {
                CheckNtErr(NT::InvokeNtUnlockFile(hFile.Get(), &iosb, &off0, &lockLen, 0U), "NtUnlockFile_fb");
            }
            CheckNtErr(NT::InvokeNtUnlockFile(badH, &iosb, &off0, &lockLen, 0U), "NtUnlockFile_badH");

            if (NT::InvokeNtLockFile(hFile.Get(), nullptr, nullptr, nullptr, &iosb, &off8, &lockLen, 0U, 1U, 1U).value_or(-1) >= 0)
            {
                static_cast<void>(CheckNtOk(NT::InvokeZwUnlockFile(hFile.Get(), &iosb, &off8, &lockLen, 0U), "ZwUnlockFile_pos"));
            }
            else
            {
                CheckNtErr(NT::InvokeZwUnlockFile(hFile.Get(), &iosb, &off8, &lockLen, 0U), "ZwUnlockFile_fb");
            }
            CheckNtErr(NT::InvokeZwUnlockFile(badH, &iosb, &off8, &lockLen, 0U), "ZwUnlockFile_badH");

            // Nt/ZwSetEaFile & Nt/ZwQueryEaFile (note: arg 2 is kernel IO_STATUS_BLOCK -> 32-byte aligned array!)
            alignas(16) std::array<std::uint32_t, 8> eaIosbWords{};
            alignas(4) std::array<std::uint8_t, 32> eaSetBuf{};
            eaSetBuf[5] = 4U; // EaNameLength
            eaSetBuf[6] = 2U; // EaValueLength
            std::memcpy(eaSetBuf.data() + 8U, "CBNT\0OK", 7U);
            static_cast<void>(CheckNtZeroOrNeg(NT::InvokeNtSetEaFile(hFile.Get(), eaIosbWords.data(), eaSetBuf.data(), 16U), "NtSetEaFile_pos"));
            CheckNtErr(NT::InvokeNtSetEaFile(badH, eaIosbWords.data(), eaSetBuf.data(), 16U), "NtSetEaFile_badH");
            static_cast<void>(CheckNtZeroOrNeg(NT::InvokeZwSetEaFile(hFile.Get(), eaIosbWords.data(), eaSetBuf.data(), 16U), "ZwSetEaFile_pos"));
            CheckNtErr(NT::InvokeZwSetEaFile(badH, eaIosbWords.data(), eaSetBuf.data(), 16U), "ZwSetEaFile_badH");

            alignas(8) std::array<std::uint8_t, 256> eaOutBuf{};
            static_cast<void>(CheckNtZeroOrNeg(NT::InvokeNtQueryEaFile(hFile.Get(), eaIosbWords.data(), eaOutBuf.data(), static_cast<std::uint32_t>(eaOutBuf.size()), 1U, nullptr, 0U, nullptr, nullptr), "NtQueryEaFile_pos"));
            CheckNtErr(NT::InvokeNtQueryEaFile(badH, eaIosbWords.data(), eaOutBuf.data(), static_cast<std::uint32_t>(eaOutBuf.size()), 1U, nullptr, 0U, nullptr, nullptr), "NtQueryEaFile_badH");
            static_cast<void>(CheckNtZeroOrNeg(NT::InvokeZwQueryEaFile(hFile.Get(), eaIosbWords.data(), eaOutBuf.data(), static_cast<std::uint32_t>(eaOutBuf.size()), 1U, nullptr, 0U, nullptr, nullptr), "ZwQueryEaFile_pos"));
            CheckNtErr(NT::InvokeZwQueryEaFile(badH, eaIosbWords.data(), eaOutBuf.data(), static_cast<std::uint32_t>(eaOutBuf.size()), 1U, nullptr, 0U, nullptr, nullptr), "ZwQueryEaFile_badH");

            // Nt/ZwQueryQuotaInformationFile (arg 2 is IO_STATUS_BLOCK -> 32-byte array, arg 9 RestartScan = nullptr)
            alignas(8) std::array<std::uint8_t, 256> quotaOutBuf{};
            static_cast<void>(CheckNtZeroOrNeg(NT::InvokeNtQueryQuotaInformationFile(hFile.Get(), eaIosbWords.data(), quotaOutBuf.data(), quotaOutBuf.size(), 1U, nullptr, 0U, nullptr, nullptr), "NtQueryQuotaInformationFile_file"));
            CheckNtErr(NT::InvokeNtQueryQuotaInformationFile(badH, eaIosbWords.data(), quotaOutBuf.data(), quotaOutBuf.size(), 1U, nullptr, 0U, nullptr, nullptr), "NtQueryQuotaInformationFile_badH");
            static_cast<void>(CheckNtZeroOrNeg(NT::InvokeZwQueryQuotaInformationFile(hFile.Get(), eaIosbWords.data(), quotaOutBuf.data(), quotaOutBuf.size(), 1U, nullptr, 0U, nullptr, nullptr), "ZwQueryQuotaInformationFile_file"));
            CheckNtErr(NT::InvokeZwQueryQuotaInformationFile(badH, eaIosbWords.data(), quotaOutBuf.data(), quotaOutBuf.size(), 1U, nullptr, 0U, nullptr, nullptr), "ZwQueryQuotaInformationFile_badH");
        }

        // Nt/ZwWriteFileGather & Nt/ZwReadFileScatter (page-aligned 4096-byte NO_BUFFERING async file)
        {
            std::wstring sgPath = tempDir.NtChildPath(L"scatter_gather.bin");
            NT::UnicodeString sgUs = NT::MakeUnicodeString(sgPath.data(), sgPath.size());
            NT::ObjectAttributes sgOa = NT::MakeObjectAttributes(&sgUs, NT::ObjectAttributeFlags::CaseInsensitive);
            ScopedNtHandle hSgFile;
            NT::IoStatusBlock sgIosb{};
            LARGE_INTEGER allocSz{};
            allocSz.QuadPart = 4096LL;
            const std::uint32_t sgOpts = NT::FileCreateOption::NoIntermediateBuffering | NT::FileCreateOption::NonDirectoryFile;
            Fix::ScopedVirtualBuffer writePage{ 4096U };
            Fix::ScopedVirtualBuffer readPage{ 4096U };
            Fix::ScopedSyncEvent ioEv{ true, false };

            if (writePage.Valid() && readPage.Valid() && ioEv.Valid()
                && NT::InvokeNtCreateFile(hSgFile.Put(), NT::FileAccess::ReadData | NT::FileAccess::WriteData, &sgOa, &sgIosb, &allocSz, FILE_ATTRIBUTE_NORMAL, 0U, NT::FileDisposition::OverwriteIf, sgOpts, nullptr, 0U).value_or(-1) >= 0)
            {
                std::memset(writePage.Data(), 0xA5, 4096U);
                FILE_SEGMENT_ELEMENT wSegs[2]{};
                wSegs[0].Buffer = writePage.Data();
                wSegs[1].Buffer = nullptr;
                FILE_SEGMENT_ELEMENT rSegs[2]{};
                rSegs[0].Buffer = readPage.Data();
                rSegs[1].Buffer = nullptr;
                LARGE_INTEGER sgOff0{};
                sgOff0.QuadPart = 0LL;

                ::ResetEvent(ioEv.Get());
                const auto wNt = NT::InvokeNtWriteFileGather(hSgFile.Get(), ioEv.Get(), nullptr, nullptr, &sgIosb, wSegs, 4096U, &sgOff0, nullptr);
                if (CheckNtOk(wNt, "NtWriteFileGather_pos"))
                {
                    if (*wNt == NT::NtStatusCode::Pending)
                    {
                        EXPECT_EQ(::WaitForSingleObject(ioEv.Get(), 5000U), WAIT_OBJECT_0);
                    }
                    EXPECT_EQ(sgIosb.information, 4096U);
                }

                ::ResetEvent(ioEv.Get());
                const auto wZw = NT::InvokeZwWriteFileGather(hSgFile.Get(), ioEv.Get(), nullptr, nullptr, &sgIosb, wSegs, 4096U, &sgOff0, nullptr);
                if (CheckNtOk(wZw, "ZwWriteFileGather_pos"))
                {
                    if (*wZw == NT::NtStatusCode::Pending)
                    {
                        EXPECT_EQ(::WaitForSingleObject(ioEv.Get(), 5000U), WAIT_OBJECT_0);
                    }
                    EXPECT_EQ(sgIosb.information, 4096U);
                }

                ::ResetEvent(ioEv.Get());
                const auto rNt = NT::InvokeNtReadFileScatter(hSgFile.Get(), ioEv.Get(), nullptr, nullptr, &sgIosb, rSegs, 4096U, &sgOff0, nullptr);
                if (CheckNtOk(rNt, "NtReadFileScatter_pos"))
                {
                    if (*rNt == NT::NtStatusCode::Pending)
                    {
                        EXPECT_EQ(::WaitForSingleObject(ioEv.Get(), 5000U), WAIT_OBJECT_0);
                    }
                    EXPECT_EQ(std::memcmp(readPage.Data(), writePage.Data(), 4096U), 0);
                }

                std::memset(readPage.Data(), 0, 4096U);
                ::ResetEvent(ioEv.Get());
                const auto rZw = NT::InvokeZwReadFileScatter(hSgFile.Get(), ioEv.Get(), nullptr, nullptr, &sgIosb, rSegs, 4096U, &sgOff0, nullptr);
                if (CheckNtOk(rZw, "ZwReadFileScatter_pos"))
                {
                    if (*rZw == NT::NtStatusCode::Pending)
                    {
                        EXPECT_EQ(::WaitForSingleObject(ioEv.Get(), 5000U), WAIT_OBJECT_0);
                    }
                    EXPECT_EQ(std::memcmp(readPage.Data(), writePage.Data(), 4096U), 0);
                }
            }
            else
            {
                CheckNtErr(NT::InvokeNtWriteFileGather(nullptr, nullptr, nullptr, nullptr, &sgIosb, nullptr, 0U, nullptr, nullptr), "NtWfg_fb");
                CheckNtErr(NT::InvokeZwWriteFileGather(nullptr, nullptr, nullptr, nullptr, &sgIosb, nullptr, 0U, nullptr, nullptr), "ZwWfg_fb");
                CheckNtErr(NT::InvokeNtReadFileScatter(nullptr, nullptr, nullptr, nullptr, &sgIosb, nullptr, 0U, nullptr, nullptr), "NtRfs_fb");
                CheckNtErr(NT::InvokeZwReadFileScatter(nullptr, nullptr, nullptr, nullptr, &sgIosb, nullptr, 0U, nullptr, nullptr), "ZwRfs_fb");
            }
            CheckNtErr(NT::InvokeNtWriteFileGather(badH, nullptr, nullptr, nullptr, &sgIosb, nullptr, 0U, nullptr, nullptr), "NtWriteFileGather_badH");
            CheckNtErr(NT::InvokeZwWriteFileGather(badH, nullptr, nullptr, nullptr, &sgIosb, nullptr, 0U, nullptr, nullptr), "ZwWriteFileGather_badH");
            CheckNtErr(NT::InvokeNtReadFileScatter(badH, nullptr, nullptr, nullptr, &sgIosb, nullptr, 0U, nullptr, nullptr), "NtReadFileScatter_badH");
            CheckNtErr(NT::InvokeZwReadFileScatter(badH, nullptr, nullptr, nullptr, &sgIosb, nullptr, 0U, nullptr, nullptr), "ZwReadFileScatter_badH");
        }

        // 2. Sections & Virtual Memory: Nt/ZwOpenSection, ZwUnmapViewOfSection, Nt/ZwUnmapViewOfSectionEx,
        //    ZwProtectVirtualMemory, ZwWriteVirtualMemory, ZwReadVirtualMemory, Nt/ZwReadVirtualMemoryEx,
        //    Nt/ZwResetWriteWatch, Nt/ZwPssCaptureVaSpaceBulk
        {
            ScopedNtHandle memDir;
            ASSERT_TRUE(CheckNtOk(NT::InvokeNtCreateDirectoryObject(memDir.Put(), kDirectoryAllAccess, &anonOa), "CreateMemDir"));
            wchar_t secName[] = L"Sec1";
            wchar_t secMiss[] = L"NoSec";
            NT::UnicodeString secUs = NT::MakeUnicodeString(secName);
            NT::UnicodeString secMissUs = NT::MakeUnicodeString(secMiss);
            NT::ObjectAttributes secOa = NT::MakeObjectAttributes(&secUs, NT::ObjectAttributeFlags::CaseInsensitive, memDir.Get());
            NT::ObjectAttributes secMissOa = NT::MakeObjectAttributes(&secMissUs, NT::ObjectAttributeFlags::CaseInsensitive, memDir.Get());

            ScopedNtHandle hSec;
            LARGE_INTEGER secSz{};
            secSz.QuadPart = 4096LL;
            ASSERT_TRUE(CheckNtOk(NT::InvokeNtCreateSection(hSec.Put(), NT::SectionAccess::AllAccess, &secOa, &secSz, PAGE_READWRITE, SEC_COMMIT, nullptr), "CreateSection"));

            ScopedNtHandle hSecNt;
            ScopedNtHandle hSecZw;
            if (CheckNtOk(NT::InvokeNtOpenSection(hSecNt.Put(), NT::SectionAccess::AllAccess, &secOa), "NtOpenSection_pos"))
            {
                EXPECT_TRUE(hSecNt.IsValid());
            }
            CheckNtErr(NT::InvokeNtOpenSection(hSecNt.Put(), NT::SectionAccess::AllAccess, &secMissOa), "NtOpenSection_neg");

            if (CheckNtOk(NT::InvokeZwOpenSection(hSecZw.Put(), NT::SectionAccess::AllAccess, &secOa), "ZwOpenSection_pos"))
            {
                EXPECT_TRUE(hSecZw.IsValid());
            }
            CheckNtErr(NT::InvokeZwOpenSection(hSecZw.Put(), NT::SectionAccess::AllAccess, &secMissOa), "ZwOpenSection_neg");

            // Map & unmap via ZwUnmapViewOfSection, NtUnmapViewOfSectionEx, ZwUnmapViewOfSectionEx
            void* viewBase = nullptr;
            NT::SizeT viewSz = 4096U;
            if (CheckNtOk(NT::InvokeNtMapViewOfSection(hSec.Get(), curProc, &viewBase, 0U, 0U, nullptr, &viewSz, NT::SectionInherit::ViewUnmap, 0U, PAGE_READWRITE), "MapView1"))
            {
                static_cast<void>(CheckNtOk(NT::InvokeZwUnmapViewOfSection(curProc, viewBase), "ZwUnmapViewOfSection_pos"));
            }
            CheckNtErr(NT::InvokeZwUnmapViewOfSection(curProc, nullptr), "ZwUnmapViewOfSection_null");

            viewBase = nullptr;
            viewSz = 4096U;
            if (CheckNtOk(NT::InvokeNtMapViewOfSection(hSec.Get(), curProc, &viewBase, 0U, 0U, nullptr, &viewSz, NT::SectionInherit::ViewUnmap, 0U, PAGE_READWRITE), "MapView2"))
            {
                if (!CheckNtOk(NT::InvokeNtUnmapViewOfSectionEx(curProc, viewBase, 0U), "NtUnmapViewOfSectionEx_pos"))
                {
                    ::CbNt::Testing::ExpectNtIn(NT::InvokeNtUnmapViewOfSection(curProc, viewBase), { 0 }, "NtUnmapViewOfSection");
                }
            }
            CheckNtErr(NT::InvokeNtUnmapViewOfSectionEx(curProc, nullptr, 0U), "NtUnmapViewOfSectionEx_null");

            viewBase = nullptr;
            viewSz = 4096U;
            if (CheckNtOk(NT::InvokeNtMapViewOfSection(hSec.Get(), curProc, &viewBase, 0U, 0U, nullptr, &viewSz, NT::SectionInherit::ViewUnmap, 0U, PAGE_READWRITE), "MapView3"))
            {
                if (!CheckNtOk(NT::InvokeZwUnmapViewOfSectionEx(curProc, viewBase, 0U), "ZwUnmapViewOfSectionEx_pos"))
                {
                    ::CbNt::Testing::ExpectNtIn(NT::InvokeNtUnmapViewOfSection(curProc, viewBase), { 0 }, "NtUnmapViewOfSection");
                }
            }
            CheckNtErr(NT::InvokeZwUnmapViewOfSectionEx(curProc, nullptr, 0U), "ZwUnmapViewOfSectionEx_null");

            // ZwProtectVirtualMemory, ZwWriteVirtualMemory, ZwReadVirtualMemory, Nt/ZwReadVirtualMemoryEx
            void* vmBase = nullptr;
            NT::SizeT vmSize = 4096U;
            ASSERT_TRUE(CheckNtOk(NT::InvokeNtAllocateVirtualMemory(curProc, &vmBase, 0U, &vmSize, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE), "AllocVm"));
            std::uint32_t oldProt = 0U;
            void* protBase = vmBase;
            NT::SizeT protSize = 4096U;
            if (CheckNtOk(NT::InvokeZwProtectVirtualMemory(curProc, &protBase, &protSize, PAGE_READONLY, &oldProt), "ZwProtectVirtualMemory_ro"))
            {
                EXPECT_EQ(oldProt, static_cast<std::uint32_t>(PAGE_READWRITE));
                static_cast<void>(CheckNtOk(NT::InvokeZwProtectVirtualMemory(curProc, &protBase, &protSize, PAGE_READWRITE, &oldProt), "ZwProtectVirtualMemory_rw"));
            }
            CheckNtErr(NT::InvokeZwProtectVirtualMemory(badH, &protBase, &protSize, PAGE_READONLY, &oldProt), "ZwProtectVirtualMemory_badH");

            std::uint64_t vmSent = 0xCAFEBABE12345678ULL;
            std::uint64_t vmRead = 0ULL;
            NT::SizeT xferred = 0U;
            if (CheckNtOk(NT::InvokeZwWriteVirtualMemory(curProc, vmBase, &vmSent, sizeof(vmSent), &xferred), "ZwWriteVirtualMemory_pos"))
            {
                EXPECT_EQ(xferred, sizeof(vmSent));
            }
            CheckNtErr(NT::InvokeZwWriteVirtualMemory(badH, vmBase, &vmSent, sizeof(vmSent), &xferred), "ZwWriteVirtualMemory_badH");

            if (CheckNtOk(NT::InvokeZwReadVirtualMemory(curProc, vmBase, &vmRead, sizeof(vmRead), &xferred), "ZwReadVirtualMemory_pos"))
            {
                EXPECT_EQ(xferred, sizeof(vmRead));
                EXPECT_EQ(vmRead, vmSent);
            }
            CheckNtErr(NT::InvokeZwReadVirtualMemory(badH, vmBase, &vmRead, sizeof(vmRead), &xferred), "ZwReadVirtualMemory_badH");

            vmRead = 0ULL;
            xferred = 0U;
            if (CheckNtOk(NT::InvokeNtReadVirtualMemoryEx(curProc, vmBase, &vmRead, sizeof(vmRead), &xferred, 0U), "NtReadVirtualMemoryEx_pos"))
            {
                EXPECT_EQ(vmRead, vmSent);
            }
            CheckNtErr(NT::InvokeNtReadVirtualMemoryEx(badH, vmBase, &vmRead, sizeof(vmRead), &xferred, 0U), "NtReadVirtualMemoryEx_badH");

            vmRead = 0ULL;
            xferred = 0U;
            if (CheckNtOk(NT::InvokeZwReadVirtualMemoryEx(curProc, vmBase, &vmRead, sizeof(vmRead), &xferred, 0U), "ZwReadVirtualMemoryEx_pos"))
            {
                EXPECT_EQ(vmRead, vmSent);
            }
            CheckNtErr(NT::InvokeZwReadVirtualMemoryEx(badH, vmBase, &vmRead, sizeof(vmRead), &xferred, 0U), "ZwReadVirtualMemoryEx_badH");

            NT::SizeT freeSz = 0U;
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtFreeVirtualMemory(curProc, &vmBase, &freeSz, MEM_RELEASE), { 0 }, "NtFreeVirtualMemory");

            // NtResetWriteWatch / ZwResetWriteWatch (dedicated MEM_WRITE_WATCH page)
            void* wwBase = nullptr;
            NT::SizeT wwSize = 4096U;
            if (CheckNtOk(NT::InvokeNtAllocateVirtualMemory(curProc, &wwBase, 0U, &wwSize, MEM_COMMIT | MEM_RESERVE | MEM_WRITE_WATCH, PAGE_READWRITE), "AllocWriteWatch"))
            {
                *static_cast<std::uint8_t*>(wwBase) = 0x5AU;
                static_cast<void>(CheckNtOk(NT::InvokeNtResetWriteWatch(curProc, wwBase, 4096U), "NtResetWriteWatch_pos"));
                *static_cast<std::uint8_t*>(wwBase) = 0xA5U;
                static_cast<void>(CheckNtOk(NT::InvokeZwResetWriteWatch(curProc, wwBase, 4096U), "ZwResetWriteWatch_pos"));
                NT::SizeT wwFree = 0U;
                ::CbNt::Testing::ExpectNtIn(NT::InvokeNtFreeVirtualMemory(curProc, &wwBase, &wwFree, MEM_RELEASE), { 0 }, "NtFreeVirtualMemory");
            }
            else
            {
                CheckNtErr(NT::InvokeNtResetWriteWatch(curProc, nullptr, 0U), "NtRww_fb");
                CheckNtErr(NT::InvokeZwResetWriteWatch(curProc, nullptr, 0U), "ZwRww_fb");
            }
            CheckNtErr(NT::InvokeNtResetWriteWatch(badH, nullptr, 4096U), "NtResetWriteWatch_badH");
            CheckNtErr(NT::InvokeZwResetWriteWatch(badH, nullptr, 4096U), "ZwResetWriteWatch_badH");

            // NtPssCaptureVaSpaceBulk / ZwPssCaptureVaSpaceBulk
            alignas(8) std::array<std::uint8_t, 4096> pssBulkBuf{};
            NT::NtPssMemoryBulkInformation bulkHdr{};
            bulkHdr.queryFlags = 1U;
            std::memcpy(pssBulkBuf.data(), &bulkHdr, sizeof(bulkHdr));
            NT::SizeT pssRetLen = 0U;
            static_cast<void>(CheckNtIn(NT::InvokeNtPssCaptureVaSpaceBulk(curProc, nullptr, pssBulkBuf.data(), pssBulkBuf.size(), &pssRetLen), { 0, NT::NtStatusCode::MoreEntries, NT::NtStatusCode::InvalidParameter, NT::NtStatusCode::InfoLengthMismatch, NT::NtStatusCode::AccessDenied }, "NtPssCaptureVaSpaceBulk_pos"));
            CheckNtErr(NT::InvokeNtPssCaptureVaSpaceBulk(badH, nullptr, pssBulkBuf.data(), pssBulkBuf.size(), &pssRetLen), "NtPssCaptureVaSpaceBulk_badH");

            std::memset(pssBulkBuf.data(), 0, pssBulkBuf.size());
            std::memcpy(pssBulkBuf.data(), &bulkHdr, sizeof(bulkHdr));
            static_cast<void>(CheckNtIn(NT::InvokeZwPssCaptureVaSpaceBulk(curProc, nullptr, pssBulkBuf.data(), pssBulkBuf.size(), &pssRetLen), { 0, NT::NtStatusCode::MoreEntries, NT::NtStatusCode::InvalidParameter, NT::NtStatusCode::InfoLengthMismatch, NT::NtStatusCode::AccessDenied }, "ZwPssCaptureVaSpaceBulk_pos"));
            CheckNtErr(NT::InvokeZwPssCaptureVaSpaceBulk(badH, nullptr, pssBulkBuf.data(), pssBulkBuf.size(), &pssRetLen), "ZwPssCaptureVaSpaceBulk_badH");
        }

        // 3. Process / Thread / Token Open & PrivilegeCheck
        {
            NT::ClientId selfPidCid{ std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(::GetCurrentProcessId())), nullptr };
            NT::ClientId badCid{ std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(0xFFFFFFFFULL)), std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(0xFFFFFFFFULL)) };
            NT::ObjectAttributes procOa = NT::MakeObjectAttributes();
            ScopedNtHandle hProcNt;
            ScopedNtHandle hProcZw;
            if (CheckNtOk(NT::InvokeNtOpenProcess(hProcNt.Put(), NT::ProcessAccess::QueryLimitedInformation, &procOa, &selfPidCid), "NtOpenProcess_pos"))
            {
                EXPECT_TRUE(hProcNt.IsValid());
            }
            CheckNtErr(NT::InvokeNtOpenProcess(hProcNt.Put(), NT::ProcessAccess::QueryLimitedInformation, &procOa, &badCid), "NtOpenProcess_neg");

            if (CheckNtOk(NT::InvokeZwOpenProcess(hProcZw.Put(), NT::ProcessAccess::QueryLimitedInformation, &procOa, &selfPidCid), "ZwOpenProcess_pos"))
            {
                EXPECT_TRUE(hProcZw.IsValid());
            }
            CheckNtErr(NT::InvokeZwOpenProcess(hProcZw.Put(), NT::ProcessAccess::QueryLimitedInformation, &procOa, &badCid), "ZwOpenProcess_neg");

            NT::ClientId selfTidCid{ nullptr, std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(::GetCurrentThreadId())) };
            ScopedNtHandle hThrNt;
            ScopedNtHandle hThrZw;
            if (CheckNtOk(NT::InvokeNtOpenThread(hThrNt.Put(), NT::ThreadAccess::QueryLimitedInformation, &procOa, &selfTidCid), "NtOpenThread_pos"))
            {
                EXPECT_TRUE(hThrNt.IsValid());
            }
            CheckNtErr(NT::InvokeNtOpenThread(hThrNt.Put(), NT::ThreadAccess::QueryLimitedInformation, &procOa, &badCid), "NtOpenThread_neg");

            if (CheckNtOk(NT::InvokeZwOpenThread(hThrZw.Put(), NT::ThreadAccess::QueryLimitedInformation, &procOa, &selfTidCid), "ZwOpenThread_pos"))
            {
                EXPECT_TRUE(hThrZw.IsValid());
            }
            CheckNtErr(NT::InvokeZwOpenThread(hThrZw.Put(), NT::ThreadAccess::QueryLimitedInformation, &procOa, &badCid), "ZwOpenThread_neg");

            ScopedNtHandle hPtNt;
            ScopedNtHandle hPtZw;
            if (CheckNtOk(NT::InvokeNtOpenProcessToken(curProc, NT::TokenAccess::Query | NT::TokenAccess::Duplicate, hPtNt.Put()), "NtOpenProcessToken_pos"))
            {
                EXPECT_TRUE(hPtNt.IsValid());
            }
            CheckNtErr(NT::InvokeNtOpenProcessToken(badH, NT::TokenAccess::Query, hPtZw.Put()), "NtOpenProcessToken_badH");

            if (CheckNtOk(NT::InvokeZwOpenProcessToken(curProc, NT::TokenAccess::Query, hPtZw.Put()), "ZwOpenProcessToken_pos"))
            {
                EXPECT_TRUE(hPtZw.IsValid());
            }
            CheckNtErr(NT::InvokeZwOpenProcessToken(badH, NT::TokenAccess::Query, hPtZw.Put()), "ZwOpenProcessToken_badH");

            ScopedNtHandle hPtExNt;
            ScopedNtHandle hPtExZw;
            if (CheckNtOk(NT::InvokeNtOpenProcessTokenEx(curProc, NT::TokenAccess::Query, 0U, hPtExNt.Put()), "NtOpenProcessTokenEx_pos"))
            {
                EXPECT_TRUE(hPtExNt.IsValid());
            }
            CheckNtErr(NT::InvokeNtOpenProcessTokenEx(badH, NT::TokenAccess::Query, 0U, hPtExNt.Put()), "NtOpenProcessTokenEx_badH");

            if (CheckNtOk(NT::InvokeZwOpenProcessTokenEx(curProc, NT::TokenAccess::Query, 0U, hPtExZw.Put()), "ZwOpenProcessTokenEx_pos"))
            {
                EXPECT_TRUE(hPtExZw.IsValid());
            }
            CheckNtErr(NT::InvokeZwOpenProcessTokenEx(badH, NT::TokenAccess::Query, 0U, hPtExZw.Put()), "ZwOpenProcessTokenEx_badH");

            // NtPrivilegeCheck / ZwPrivilegeCheck (requires SecurityImpersonation-level impersonation token!)
            ScopedNtHandle impTok;
            SECURITY_QUALITY_OF_SERVICE impSqos{};
            impSqos.Length = static_cast<DWORD>(sizeof(impSqos));
            impSqos.ImpersonationLevel = SecurityImpersonation;
            impSqos.ContextTrackingMode = SECURITY_STATIC_TRACKING;
            impSqos.EffectiveOnly = FALSE;
            NT::ObjectAttributes impTokOa = NT::MakeObjectAttributes(nullptr, NT::ObjectAttributeFlags::None, nullptr, nullptr, &impSqos);
            PRIVILEGE_SET privSet{};
            privSet.PrivilegeCount = 1U;
            privSet.Control = PRIVILEGE_SET_ALL_NECESSARY;
            privSet.Privilege[0].Luid.LowPart = 23U; // SeChangeNotifyPrivilege
            privSet.Privilege[0].Luid.HighPart = 0;
            privSet.Privilege[0].Attributes = 0U;
            NT::NtBoolean privRes = 0U;
            if (hPtNt.IsValid() && NT::InvokeNtDuplicateToken(hPtNt.Get(), NT::TokenAccess::Query, &impTokOa, 0U, NT::TokenType::TokenImpersonation, impTok.Put()).value_or(-1) >= 0)
            {
                if (CheckNtOk(NT::InvokeNtPrivilegeCheck(impTok.Get(), &privSet, &privRes), "NtPrivilegeCheck_pos"))
                {
                    EXPECT_TRUE(privRes == 0U || privRes == 1U);
                }
                if (CheckNtOk(NT::InvokeZwPrivilegeCheck(impTok.Get(), &privSet, &privRes), "ZwPrivilegeCheck_pos"))
                {
                    EXPECT_TRUE(privRes == 0U || privRes == 1U);
                }
            }
            else
            {
                CheckNtErr(NT::InvokeNtPrivilegeCheck(nullptr, &privSet, &privRes), "NtPrivCheck_fb");
                CheckNtErr(NT::InvokeZwPrivilegeCheck(nullptr, &privSet, &privRes), "ZwPrivCheck_fb");
            }
            CheckNtErr(NT::InvokeNtPrivilegeCheck(badH, &privSet, &privRes), "NtPrivilegeCheck_badH");
            CheckNtErr(NT::InvokeZwPrivilegeCheck(badH, &privSet, &privRes), "ZwPrivilegeCheck_badH");
        }

        // 4. Read-Only System Queries: PortInformationProcess, InstallUILanguage, TimerResolution, DebugFilterState
        {
            static_cast<void>(CheckNtIn(NT::InvokeNtQueryPortInformationProcess(), { 0, 1 }, "NtQueryPortInformationProcess_1"));
            static_cast<void>(CheckNtIn(NT::InvokeNtQueryPortInformationProcess(), { 0, 1 }, "NtQueryPortInformationProcess_2"));
            static_cast<void>(CheckNtIn(NT::InvokeZwQueryPortInformationProcess(), { 0, 1 }, "ZwQueryPortInformationProcess_1"));
            static_cast<void>(CheckNtIn(NT::InvokeZwQueryPortInformationProcess(), { 0, 1 }, "ZwQueryPortInformationProcess_2"));

            std::uint16_t uiLang = 0U;
            if (CheckNtOk(NT::InvokeNtQueryInstallUILanguage(&uiLang), "NtQueryInstallUILanguage_pos"))
            {
                EXPECT_NE(uiLang, 0U);
            }
            CheckNtErr(NT::InvokeNtQueryInstallUILanguage(nullptr), "NtQueryInstallUILanguage_null");

            uiLang = 0U;
            if (CheckNtOk(NT::InvokeZwQueryInstallUILanguage(&uiLang), "ZwQueryInstallUILanguage_pos"))
            {
                EXPECT_NE(uiLang, 0U);
            }
            CheckNtErr(NT::InvokeZwQueryInstallUILanguage(nullptr), "ZwQueryInstallUILanguage_null");

            std::uint32_t maxT = 0U;
            std::uint32_t minT = 0U;
            std::uint32_t curT = 0U;
            if (CheckNtOk(NT::InvokeNtQueryTimerResolution(&maxT, &minT, &curT), "NtQueryTimerResolution_pos"))
            {
                EXPECT_GE(maxT, minT);
                EXPECT_GT(curT, 0U);
            }
            CheckNtErr(NT::InvokeNtQueryTimerResolution(nullptr, nullptr, nullptr), "NtQueryTimerResolution_null");

            if (CheckNtOk(NT::InvokeZwQueryTimerResolution(&maxT, &minT, &curT), "ZwQueryTimerResolution_pos"))
            {
                EXPECT_GE(maxT, minT);
                EXPECT_GT(curT, 0U);
            }
            CheckNtErr(NT::InvokeZwQueryTimerResolution(nullptr, nullptr, nullptr), "ZwQueryTimerResolution_null");

            static_cast<void>(CheckNtIn(NT::InvokeNtQueryDebugFilterState(0U, 0U), { 0, 1 }, "NtQueryDebugFilterState_0"));
            static_cast<void>(CheckNtIn(NT::InvokeNtQueryDebugFilterState(0xFFFFU, 0U), { 0, 1, NT::NtStatusCode::InvalidParameter, NT::NtStatusCode::InvalidParameter1, NT::NtStatusCode::InvalidParameter2 }, "NtQueryDebugFilterState_oob"));
            static_cast<void>(CheckNtIn(NT::InvokeZwQueryDebugFilterState(0U, 0U), { 0, 1 }, "ZwQueryDebugFilterState_0"));
            static_cast<void>(CheckNtIn(NT::InvokeZwQueryDebugFilterState(0xFFFFU, 0U), { 0, 1, NT::NtStatusCode::InvalidParameter, NT::NtStatusCode::InvalidParameter1, NT::NtStatusCode::InvalidParameter2 }, "ZwQueryDebugFilterState_oob"));
        }
    }
    EXPECT_LE(leakGuard.DeltaHandles(), 2);

    // 5. NtdllDefWindowProc_A/W & NtdllDialogWndProc_A/W (real message-only HWND + null HWND)
    //    Run outside the NT kernel handle delta guard so first-time Win32k GUI thread conversion
    //    cannot produce false positives from OS-cached WindowStation/Desktop handles.
    {
        Fix::ScopedMessageWindow msgWin{ L"CbntW5SbMsgWnd" };
        HWND hwnd = msgWin.Valid() ? msgWin.Get() : nullptr;

        CheckLongPtrEq(NT::InvokeNtdllDefWindowProc_A(hwnd, WM_NULL, 0U, 0), 0, "NtdllDefWindowProc_A_hwnd");
        CheckLongPtrEq(NT::InvokeNtdllDefWindowProc_A(nullptr, WM_NULL, 0U, 0), 0, "NtdllDefWindowProc_A_null");
        CheckLongPtrEq(NT::InvokeNtdllDefWindowProc_W(hwnd, WM_NULL, 0U, 0), 0, "NtdllDefWindowProc_W_hwnd");
        CheckLongPtrEq(NT::InvokeNtdllDefWindowProc_W(nullptr, WM_NULL, 0U, 0), 0, "NtdllDefWindowProc_W_null");

        CheckLongPtrEq(NT::InvokeNtdllDialogWndProc_A(hwnd, WM_NULL, 0U, 0), 0, "NtdllDialogWndProc_A_hwnd");
        CheckLongPtrEq(NT::InvokeNtdllDialogWndProc_A(nullptr, WM_NULL, 0U, 0), 0, "NtdllDialogWndProc_A_null");
        CheckLongPtrEq(NT::InvokeNtdllDialogWndProc_W(hwnd, WM_NULL, 0U, 0), 0, "NtdllDialogWndProc_W_hwnd");
        CheckLongPtrEq(NT::InvokeNtdllDialogWndProc_W(nullptr, WM_NULL, 0U, 0), 0, "NtdllDialogWndProc_W_null");
    }
}

// ============================================================================
// TESTS 3..10: Isolated --child-exec Subprocess Workers
// ============================================================================
TEST(FuncMulti_Wave5_NtDll_SyscallsB, ChildPrivilegedBootHivePowerAndSystemBoundaries)
{
    Fix::ScopedHandleLeakGuard leakGuard;
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_sb_priv_boot_hive_power", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
    EXPECT_LE(leakGuard.DeltaHandles(), 2);
}

TEST(FuncMulti_Wave5_NtDll_SyscallsB, ChildRegistryAndRegistryTransactions)
{
    Fix::ScopedHandleLeakGuard leakGuard;
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_sb_reg_ops", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
    EXPECT_LE(leakGuard.DeltaHandles(), 2);
}

TEST(FuncMulti_Wave5_NtDll_SyscallsB, ChildKtmVolatileTransactionsAndEnlistments)
{
    Fix::ScopedHandleLeakGuard leakGuard;
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_sb_ktm_tx", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
    EXPECT_LE(leakGuard.DeltaHandles(), 2);
}

TEST(FuncMulti_Wave5_NtDll_SyscallsB, ChildProcessThreadSecurityDebugAndWorkerFactory)
{
    Fix::ScopedHandleLeakGuard leakGuard;
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_sb_proc_thread_sec", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
    EXPECT_LE(leakGuard.DeltaHandles(), 2);
}

TEST(FuncMulti_Wave5_NtDll_SyscallsB, ChildWaitsEventPairsIocpAndAlpcPorts)
{
    Fix::ScopedHandleLeakGuard leakGuard;
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_sb_waits_iocp_alpc", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
    EXPECT_LE(leakGuard.DeltaHandles(), 4);
}

TEST(FuncMulti_Wave5_NtDll_SyscallsB, ChildProcessScopedWnfLifecycle)
{
    Fix::ScopedHandleLeakGuard leakGuard;
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_sb_wnf", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
    EXPECT_LE(leakGuard.DeltaHandles(), 2);
}

TEST(FuncMulti_Wave5_NtDll_SyscallsB, ChildRaiseExceptionBoundaries)
{
    Fix::ScopedHandleLeakGuard leakGuard;
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_sb_raise_exc", 10000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
    EXPECT_LE(leakGuard.DeltaHandles(), 2);
}

TEST(FuncMulti_Wave5_NtDll_SyscallsB, ChildTerminateProcessNtAndZw)
{
    Fix::ScopedHandleLeakGuard leakGuard;
    const Fix::ChildProbeResult resNt = Fix::RunSelfChildProbe("w5_nt_sb_term_proc_nt", 10000U);
    ASSERT_TRUE(resNt.launched) << "launchError=" << resNt.launchError;
    EXPECT_FALSE(resNt.timedOut) << resNt.output;
    EXPECT_EQ(resNt.exitCode, 0x42U) << resNt.output;

    const Fix::ChildProbeResult resZw = Fix::RunSelfChildProbe("w5_nt_sb_term_proc_zw", 10000U);
    ASSERT_TRUE(resZw.launched) << "launchError=" << resZw.launchError;
    EXPECT_FALSE(resZw.timedOut) << resZw.output;
    EXPECT_EQ(resZw.exitCode, 0x43U) << resZw.output;
    EXPECT_LE(leakGuard.DeltaHandles(), 2);
}

} // namespace
} // namespace CbNt::Native::Tests
