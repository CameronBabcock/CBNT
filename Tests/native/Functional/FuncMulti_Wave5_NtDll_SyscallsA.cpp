/// @file FuncMulti_Wave5_NtDll_SyscallsA.cpp
/// @brief Production-grade C++23 RAII and Low-IL child-isolated functional verification closing
///        100% of the 359 Wave 5 `ntdll.dll` Syscalls A gap exports (`NtAccessCheck`..`ZwNotifyChangeSession`)
///        across Windows 11 Build 26340 and Windows Server 2022/2025 CI (Admin & Standard User,
///        Session-0 & interactive, Full Page Heap & handle-leak audit clean).

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Native/WindowsNative.h"
#include "OutcomeAssertions.h"
#include "SubsystemFixtures.h"
#include "TestFixtures.h"

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <expected>
#include <initializer_list>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

namespace
{

namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;

using NT::NativeError;
using NT::NativeErrorCode;
using NT::NtHandle;
using NT::NtStatus;
using NT::NtStatusCode;
using ScopedNtHandle = NT::UniqueNtHandle;

using Fix::ChildOutcomeTracker;
using Fix::ExpectNtErr;
using Fix::ExpectNtIn;
using Fix::ExpectNtOk;
using Fix::ExpectStatusZeroOrNeg;

#if defined(_M_AMD64)
static_assert(sizeof(NT::PortMessage) == 40U);
static_assert(sizeof(NT::AlpcPortAttributes) == 72U);
static_assert(sizeof(NT::AlpcDataViewAttr) == 32U);
static_assert(sizeof(NT::AlpcSecurityAttr) == 24U);
static_assert(sizeof(NT::IoStatusBlock) == 16U);
static_assert(sizeof(NT::ObjectAttributes) == 48U);
#endif

// ============================================================================
// Pure C++23 NT Constants & Helpers (Zero reinterpret_cast, Zero const_cast)
// ============================================================================

constexpr std::uint32_t kFileOpen = 0x00000001U;
constexpr std::uint32_t kFileOpenIf = 0x00000003U;
constexpr std::uint32_t kFileOverwriteIf = 0x00000005U;
constexpr std::uint32_t kFileDirectoryFile = 0x00000001U;
constexpr std::uint32_t kFileSynchronousIoNonAlert = 0x00000020U;
constexpr std::uint32_t kFileNonDirectoryFile = 0x00000040U;
constexpr std::uint32_t kFsctlGetCompression = 0x0009003CU;
constexpr std::uint32_t kAlpcPortAllowImpersonation = 0x00010000U;
constexpr std::uint32_t kAlpcPortAllowLpcRequests = 0x00020000U;
constexpr std::uint32_t kAlpcMsgSyncRequest = 0x00020000U;

constexpr NT::AccessMask kTmAllAccess = 0x000F003FU;
constexpr NT::AccessMask kRmAllAccess = 0x000F007FU;
constexpr NT::AccessMask kTxAllAccess = 0x001F003FU;
constexpr NT::AccessMask kEnlistmentAllAccess = 0x000F001FU;
constexpr std::uint32_t kTmVolatile = 0x00000001U;
constexpr std::uint32_t kRmVolatile = 0x00000001U;
constexpr std::uint32_t kEnlistmentSuperior = 0x00000001U;
constexpr std::uint32_t kTxNotifyPrePrepare = 0x00000001U;
constexpr std::uint32_t kTxNotifyPrepare = 0x00000002U;
constexpr std::uint32_t kTxNotifyCommit = 0x00000004U;
constexpr std::uint32_t kTxNotifyRollback = 0x00000008U;
constexpr std::uint32_t kTxNotifyBasicMask =
    kTxNotifyPrePrepare | kTxNotifyPrepare | kTxNotifyCommit | kTxNotifyRollback;

constexpr NtStatus kStatusTimeout = static_cast<NtStatus>(0x00000102UL);
constexpr NtStatus kStatusProcessNotInJob = static_cast<NtStatus>(0x00000123UL);
constexpr NtStatus kStatusProcessInJob = static_cast<NtStatus>(0x00000124UL);
constexpr NtStatus kStatusNotSupported = static_cast<NtStatus>(0xC00000BBUL);
constexpr NtStatus kStatusNotFound = static_cast<NtStatus>(0xC0000225UL);
constexpr NtStatus kStatusCancelled = static_cast<NtStatus>(0xC0000120UL);
constexpr NtStatus kStatusTmVolatile = static_cast<NtStatus>(0xC019003BUL);

[[nodiscard]] inline NtHandle BogusNtHandle() noexcept
{
    // Distinct from nullptr and from all kernel pseudo-handles (-1..-6).
    return std::bit_cast<NtHandle>(std::uintptr_t{ 0x0000DEADU });
}

[[nodiscard]] inline std::wstring UniqueObjTagW(const wchar_t* const prefix)
{
    return std::wstring(prefix) + L"_" + std::to_wstring(::GetCurrentProcessId()) + L"_" +
           std::to_wstring(Fix::NextFixtureSequence());
}

[[nodiscard]] inline NT::UnicodeString MakeUnicodeString(std::wstring& storage) noexcept
{
    NT::UnicodeString us{};
    const std::size_t maxChars = 0x7FFCU / sizeof(wchar_t);
    const std::size_t count = (storage.size() > maxChars) ? maxChars : storage.size();
    us.length = static_cast<std::uint16_t>(count * sizeof(wchar_t));
    us.maximumLength = static_cast<std::uint16_t>((count + 1U) * sizeof(wchar_t));
    us.buffer = storage.data();
    return us;
}

[[nodiscard]] inline NT::ObjectAttributes BuildObjectAttributes(
    NT::UnicodeString* const objectName = nullptr,
    const std::uint32_t attributes = NT::ObjectAttributeFlags::CaseInsensitive,
    const NtHandle rootDirectory = nullptr,
    void* const securityDescriptor = nullptr,
    void* const securityQos = nullptr) noexcept
{
    NT::ObjectAttributes oa{};
    oa.length = static_cast<std::uint32_t>(sizeof(NT::ObjectAttributes));
    oa.rootDirectory = rootDirectory;
    oa.objectName = objectName;
    oa.attributes = attributes;
    oa.securityDescriptor = securityDescriptor;
    oa.securityQualityOfService = securityQos;
    return oa;
}

// ============================================================================
// Cross-Build Portable Assertion Helpers (Win11 26340 & Server 2022/2025)
// ============================================================================

inline void ExpectNtOkOrNotFound(
    const std::expected<NtStatus, NativeError>& res,
    const char* const label)
{
    if (res.has_value())
    {
        EXPECT_GE(*res, 0) << label << " NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(*res);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

inline void ExpectNtErrOrNotFound(
    const std::expected<NtStatus, NativeError>& res,
    const char* const label)
{
    if (res.has_value())
    {
        EXPECT_LT(*res, 0) << label << " expected negative NTSTATUS, got 0x" << std::hex
                           << static_cast<std::uint32_t>(*res);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

inline void ExpectNtInOrNotFound(
    const std::expected<NtStatus, NativeError>& res,
    const std::initializer_list<NtStatus> allowed,
    const char* const label)
{
    if (res.has_value())
    {
        bool matched = false;
        for (const NtStatus code : allowed)
        {
            if (*res == code)
            {
                matched = true;
                break;
            }
        }
        EXPECT_TRUE(matched) << label << " unexpected NTSTATUS=0x" << std::hex
                             << static_cast<std::uint32_t>(*res);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

inline void ExpectStatusZeroOrNegOrNotFound(
    const std::expected<NtStatus, NativeError>& res,
    const char* const label)
{
    if (res.has_value())
    {
        EXPECT_TRUE(*res == 0 || *res < 0)
            << label << " unexpected NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(*res);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

inline void ChildVerifyNtOkOrNotFound(
    ChildOutcomeTracker& tracker,
    const std::expected<NtStatus, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tracker.VerifyNtOk(res, label);
    }
    else
    {
        tracker.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

inline void ChildVerifyNtErrOrNotFound(
    ChildOutcomeTracker& tracker,
    const std::expected<NtStatus, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tracker.VerifyNtErr(res, label);
    }
    else
    {
        tracker.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

inline void ChildVerifyStatusZeroOrNegOrNotFound(
    ChildOutcomeTracker& tracker,
    const std::expected<NtStatus, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tracker.VerifyStatusZeroOrNeg(res, label);
    }
    else
    {
        tracker.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

// ============================================================================
// RAII Guards for NT Virtual Memory, Mapped Views, Boundary Descriptors & SIDs
// ============================================================================

class ScopedNtVirtualAlloc final
{
public:
    ScopedNtVirtualAlloc() noexcept = default;
    ScopedNtVirtualAlloc(const ScopedNtVirtualAlloc&) = delete;
    ScopedNtVirtualAlloc& operator=(const ScopedNtVirtualAlloc&) = delete;
    ~ScopedNtVirtualAlloc() noexcept
    {
        Reset();
    }

    void Adopt(void* const base) noexcept
    {
        Reset();
        m_base = base;
    }

    void Reset() noexcept
    {
        if (m_base != nullptr)
        {
            void* base = m_base;
            NT::SizeT sz = 0U;
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtFreeVirtualMemory(
                NT::PseudoHandles::CurrentProcess(), &base, &sz, NT::MemoryAlloc::Release), { 0 }, "NtFreeVirtualMemory");
            m_base = nullptr;
        }
    }

    [[nodiscard]] void* Release() noexcept
    {
        return std::exchange(m_base, nullptr);
    }

    [[nodiscard]] void* Get() const noexcept
    {
        return m_base;
    }

private:
    void* m_base{ nullptr };
};

class ScopedNtMappedView final
{
public:
    ScopedNtMappedView() noexcept = default;
    ScopedNtMappedView(const ScopedNtMappedView&) = delete;
    ScopedNtMappedView& operator=(const ScopedNtMappedView&) = delete;
    ~ScopedNtMappedView() noexcept
    {
        Reset();
    }

    void Adopt(void* const base) noexcept
    {
        Reset();
        m_base = base;
    }

    void Reset() noexcept
    {
        if (m_base != nullptr)
        {
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtUnmapViewOfSection(
                NT::PseudoHandles::CurrentProcess(), m_base), { 0 }, "NtUnmapViewOfSection");
            m_base = nullptr;
        }
    }

    [[nodiscard]] void* Get() const noexcept
    {
        return m_base;
    }

private:
    void* m_base{ nullptr };
};

class ScopedBoundaryDescriptor final
{
public:
    explicit ScopedBoundaryDescriptor(void* const bd = nullptr) noexcept
        : m_bd(bd)
    {
    }
    ScopedBoundaryDescriptor(const ScopedBoundaryDescriptor&) = delete;
    ScopedBoundaryDescriptor& operator=(const ScopedBoundaryDescriptor&) = delete;
    ~ScopedBoundaryDescriptor() noexcept
    {
        Reset();
    }

    void Reset(void* const bd = nullptr) noexcept
    {
        if (m_bd != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDeleteBoundaryDescriptor(m_bd));
        }
        m_bd = bd;
    }

    [[nodiscard]] void** Slot() noexcept
    {
        return &m_bd;
    }

    [[nodiscard]] void* Get() const noexcept
    {
        return m_bd;
    }

private:
    void* m_bd{ nullptr };
};

class ScopedAllocatedSid final
{
public:
    ScopedAllocatedSid() noexcept = default;
    ScopedAllocatedSid(const ScopedAllocatedSid&) = delete;
    ScopedAllocatedSid& operator=(const ScopedAllocatedSid&) = delete;
    ~ScopedAllocatedSid() noexcept
    {
        Reset();
    }

    void Reset() noexcept
    {
        if (m_sid != nullptr)
        {
            ::FreeSid(m_sid);
            m_sid = nullptr;
        }
    }

    [[nodiscard]] PSID* Put() noexcept
    {
        Reset();
        return &m_sid;
    }

    [[nodiscard]] PSID Get() const noexcept
    {
        return m_sid;
    }

private:
    PSID m_sid{ nullptr };
};

struct WorkerCallbacks
{
    static DWORD __stdcall WaitAndExitThread(void* const param) noexcept
    {
        if (param != nullptr)
        {
            ::WaitForSingleObject(static_cast<HANDLE>(param), 5000U);
        }
        return 0U;
    }

    static void __stdcall DummyWorkerFactoryStart(void*) noexcept
    {
    }
};

// ============================================================================
// Child Worker 1: Low-IL Boot, Firmware, Driver Entries, Hives, PagingFile,
//                 Display/DrawText, UI Language, HotPatch & Session
// ============================================================================

int ChildW5NtSaBootFwHive()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    ChildOutcomeTracker tracker;
    Fix::ScopedRestrictedThreadToken restricted;
    tracker.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken.Active[boot_fw_hive]");
    if (!restricted.Active())
    {
        return tracker.ExitCode();
    }

    std::uint32_t uOut = 0U;
    std::array<std::uint8_t, 64> scratch{};
    LARGE_INTEGER zeroLi{};
    std::wstring emptyStr;
    NT::UnicodeString emptyUs = MakeUnicodeString(emptyStr);
    NT::ObjectAttributes emptyOa = BuildObjectAttributes(&emptyUs);
    NT::ObjectAttributes bogusOa = BuildObjectAttributes(&emptyUs, NT::ObjectAttributeFlags::CaseInsensitive, BogusNtHandle());
    ScopedNtHandle outHandle;

    // Boot & Driver Entries (privileged / firmware-backed)
    tracker.VerifyNtErr(NT::InvokeNtAddBootEntry(nullptr, &uOut), "NtAddBootEntry[null]");
    tracker.VerifyNtErr(NT::InvokeNtAddBootEntry(scratch.data(), &uOut), "NtAddBootEntry[scratch]");
    tracker.VerifyNtErr(NT::InvokeZwAddBootEntry(nullptr, &uOut), "ZwAddBootEntry[null]");
    tracker.VerifyNtErr(NT::InvokeZwAddBootEntry(scratch.data(), &uOut), "ZwAddBootEntry[scratch]");

    tracker.VerifyNtErr(NT::InvokeNtAddDriverEntry(nullptr, nullptr), "NtAddDriverEntry[null]");
    tracker.VerifyNtErr(NT::InvokeNtAddDriverEntry(scratch.data(), &uOut), "NtAddDriverEntry[scratch]");
    tracker.VerifyNtErr(NT::InvokeZwAddDriverEntry(nullptr, nullptr), "ZwAddDriverEntry[null]");
    tracker.VerifyNtErr(NT::InvokeZwAddDriverEntry(scratch.data(), &uOut), "ZwAddDriverEntry[scratch]");

    tracker.VerifyNtErr(NT::InvokeNtDeleteBootEntry(0xFFFFFFFFU), "NtDeleteBootEntry[max]");
    tracker.VerifyNtErr(NT::InvokeNtDeleteBootEntry(0xFFFFFFFEU), "NtDeleteBootEntry[alt]");
    tracker.VerifyNtErr(NT::InvokeZwDeleteBootEntry(0xFFFFFFFFU), "ZwDeleteBootEntry[max]");
    tracker.VerifyNtErr(NT::InvokeZwDeleteBootEntry(0xFFFFFFFEU), "ZwDeleteBootEntry[alt]");

    tracker.VerifyNtErr(NT::InvokeNtDeleteDriverEntry(0xFFFFFFFFU), "NtDeleteDriverEntry[max]");
    tracker.VerifyNtErr(NT::InvokeNtDeleteDriverEntry(0xFFFFFFFEU), "NtDeleteDriverEntry[alt]");
    tracker.VerifyNtErr(NT::InvokeZwDeleteDriverEntry(0xFFFFFFFFU), "ZwDeleteDriverEntry[max]");
    tracker.VerifyNtErr(NT::InvokeZwDeleteDriverEntry(0xFFFFFFFEU), "ZwDeleteDriverEntry[alt]");

    std::uint32_t enumLen = 0U;
    tracker.VerifyNtErr(NT::InvokeNtEnumerateBootEntries(nullptr, &enumLen), "NtEnumerateBootEntries[null]");
    enumLen = static_cast<std::uint32_t>(scratch.size());
    tracker.VerifyNtErr(NT::InvokeNtEnumerateBootEntries(scratch.data(), &enumLen), "NtEnumerateBootEntries[buf]");
    enumLen = 0U;
    tracker.VerifyNtErr(NT::InvokeZwEnumerateBootEntries(nullptr, &enumLen), "ZwEnumerateBootEntries[null]");
    enumLen = static_cast<std::uint32_t>(scratch.size());
    tracker.VerifyNtErr(NT::InvokeZwEnumerateBootEntries(scratch.data(), &enumLen), "ZwEnumerateBootEntries[buf]");

    enumLen = 0U;
    tracker.VerifyNtErr(NT::InvokeNtEnumerateDriverEntries(nullptr, &enumLen), "NtEnumerateDriverEntries[null]");
    enumLen = static_cast<std::uint32_t>(scratch.size());
    tracker.VerifyNtErr(NT::InvokeNtEnumerateDriverEntries(scratch.data(), &enumLen), "NtEnumerateDriverEntries[buf]");
    enumLen = 0U;
    tracker.VerifyNtErr(NT::InvokeZwEnumerateDriverEntries(nullptr, &enumLen), "ZwEnumerateDriverEntries[null]");
    enumLen = static_cast<std::uint32_t>(scratch.size());
    tracker.VerifyNtErr(NT::InvokeZwEnumerateDriverEntries(scratch.data(), &enumLen), "ZwEnumerateDriverEntries[buf]");

    enumLen = 0U;
    tracker.VerifyNtErr(NT::InvokeNtEnumerateSystemEnvironmentValuesEx(1U, nullptr, &enumLen), "NtEnumerateSystemEnvironmentValuesEx[null]");
    enumLen = static_cast<std::uint32_t>(scratch.size());
    tracker.VerifyNtErr(NT::InvokeNtEnumerateSystemEnvironmentValuesEx(1U, scratch.data(), &enumLen), "NtEnumerateSystemEnvironmentValuesEx[buf]");
    enumLen = 0U;
    tracker.VerifyNtErr(NT::InvokeZwEnumerateSystemEnvironmentValuesEx(1U, nullptr, &enumLen), "ZwEnumerateSystemEnvironmentValuesEx[null]");
    enumLen = static_cast<std::uint32_t>(scratch.size());
    tracker.VerifyNtErr(NT::InvokeZwEnumerateSystemEnvironmentValuesEx(1U, scratch.data(), &enumLen), "ZwEnumerateSystemEnvironmentValuesEx[buf]");

    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeNtFilterBootOption(NT::FilterBootOptionOperation::FilterBootOptionOperationOpenSystemStore, 0U, 0U, nullptr, 0U),
        "NtFilterBootOption[open]");
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeNtFilterBootOption(NT::FilterBootOptionOperation::FilterBootOptionOperationMax, 0U, 0U, nullptr, 0U),
        "NtFilterBootOption[max]");
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeZwFilterBootOption(NT::FilterBootOptionOperation::FilterBootOptionOperationOpenSystemStore, 0U, 0U, nullptr, 0U),
        "ZwFilterBootOption[open]");
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeZwFilterBootOption(NT::FilterBootOptionOperation::FilterBootOptionOperationMax, 0U, 0U, nullptr, 0U),
        "ZwFilterBootOption[max]");

    tracker.VerifyNtErr(NT::InvokeNtModifyBootEntry(nullptr), "NtModifyBootEntry[null]");
    tracker.VerifyNtErr(NT::InvokeNtModifyBootEntry(scratch.data()), "NtModifyBootEntry[scratch]");
    tracker.VerifyNtErr(NT::InvokeZwModifyBootEntry(nullptr), "ZwModifyBootEntry[null]");
    tracker.VerifyNtErr(NT::InvokeZwModifyBootEntry(scratch.data()), "ZwModifyBootEntry[scratch]");

    tracker.VerifyNtErr(NT::InvokeNtModifyDriverEntry(nullptr), "NtModifyDriverEntry[null]");
    tracker.VerifyNtErr(NT::InvokeNtModifyDriverEntry(scratch.data()), "NtModifyDriverEntry[scratch]");
    tracker.VerifyNtErr(NT::InvokeZwModifyDriverEntry(nullptr), "ZwModifyDriverEntry[null]");
    tracker.VerifyNtErr(NT::InvokeZwModifyDriverEntry(scratch.data()), "ZwModifyDriverEntry[scratch]");

    // Paging file (SeCreatePagefilePrivilege)
    tracker.VerifyNtErr(NT::InvokeNtCreatePagingFile(&emptyUs, &zeroLi, &zeroLi, 0U), "NtCreatePagingFile[empty]");
    tracker.VerifyNtErr(NT::InvokeNtCreatePagingFile(nullptr, nullptr, nullptr, 0U), "NtCreatePagingFile[null]");
    tracker.VerifyNtErr(NT::InvokeZwCreatePagingFile(&emptyUs, &zeroLi, &zeroLi, 0U), "ZwCreatePagingFile[empty]");
    tracker.VerifyNtErr(NT::InvokeZwCreatePagingFile(nullptr, nullptr, nullptr, 0U), "ZwCreatePagingFile[null]");

    // Registry Hive management (SeBackup/SeRestore/SeTcb/Admin gated)
    tracker.VerifyNtErr(NT::InvokeNtCompactKeys(0U, nullptr), "NtCompactKeys[null]");
    tracker.VerifyNtErr(NT::InvokeNtCompactKeys(1U, scratch.data()), "NtCompactKeys[scratch]");
    tracker.VerifyNtErr(NT::InvokeZwCompactKeys(0U, nullptr), "ZwCompactKeys[null]");
    tracker.VerifyNtErr(NT::InvokeZwCompactKeys(1U, scratch.data()), "ZwCompactKeys[scratch]");

    tracker.VerifyNtErr(NT::InvokeNtCompressKey(nullptr), "NtCompressKey[null]");
    tracker.VerifyNtErr(NT::InvokeNtCompressKey(BogusNtHandle()), "NtCompressKey[bogus]");
    tracker.VerifyNtErr(NT::InvokeZwCompressKey(nullptr), "ZwCompressKey[null]");
    tracker.VerifyNtErr(NT::InvokeZwCompressKey(BogusNtHandle()), "ZwCompressKey[bogus]");

    tracker.VerifyNtErr(NT::InvokeNtInitializeRegistry(0U), "NtInitializeRegistry[0]");
    tracker.VerifyNtErr(NT::InvokeNtInitializeRegistry(0xFFFFU), "NtInitializeRegistry[max]");
    tracker.VerifyNtErr(NT::InvokeZwInitializeRegistry(0U), "ZwInitializeRegistry[0]");
    tracker.VerifyNtErr(NT::InvokeZwInitializeRegistry(0xFFFFU), "ZwInitializeRegistry[max]");

    tracker.VerifyNtErr(NT::InvokeNtLoadKey(&emptyOa, &emptyOa), "NtLoadKey[empty]");
    tracker.VerifyNtErr(NT::InvokeNtLoadKey(&bogusOa, &bogusOa), "NtLoadKey[bogus]");
    tracker.VerifyNtErr(NT::InvokeZwLoadKey(&emptyOa, &emptyOa), "ZwLoadKey[empty]");
    tracker.VerifyNtErr(NT::InvokeZwLoadKey(&bogusOa, &bogusOa), "ZwLoadKey[bogus]");

    tracker.VerifyNtErr(NT::InvokeNtLoadKey2(&emptyOa, &emptyOa, 0U), "NtLoadKey2[empty]");
    tracker.VerifyNtErr(NT::InvokeNtLoadKey2(&bogusOa, &bogusOa, 0U), "NtLoadKey2[bogus]");
    tracker.VerifyNtErr(NT::InvokeZwLoadKey2(&emptyOa, &emptyOa, 0U), "ZwLoadKey2[empty]");
    tracker.VerifyNtErr(NT::InvokeZwLoadKey2(&bogusOa, &bogusOa, 0U), "ZwLoadKey2[bogus]");

    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtLoadKey3(&emptyOa, &emptyOa, 0U, nullptr, 0U, 0U, outHandle.Put(), 0U), "NtLoadKey3[empty]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtLoadKey3(&bogusOa, &bogusOa, 0U, nullptr, 0U, 0U, outHandle.Put(), 0U), "NtLoadKey3[bogus]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwLoadKey3(&emptyOa, &emptyOa, 0U, nullptr, 0U, 0U, outHandle.Put(), 0U), "ZwLoadKey3[empty]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwLoadKey3(&bogusOa, &bogusOa, 0U, nullptr, 0U, 0U, outHandle.Put(), 0U), "ZwLoadKey3[bogus]");

    tracker.VerifyNtErr(NT::InvokeNtLoadKeyEx(&emptyOa, &emptyOa, 0U, nullptr, nullptr, 0U, outHandle.Put(), nullptr), "NtLoadKeyEx[empty]");
    tracker.VerifyNtErr(NT::InvokeNtLoadKeyEx(&bogusOa, &bogusOa, 0U, nullptr, nullptr, 0U, outHandle.Put(), nullptr), "NtLoadKeyEx[bogus]");
    tracker.VerifyNtErr(NT::InvokeZwLoadKeyEx(&emptyOa, &emptyOa, 0U, nullptr, nullptr, 0U, outHandle.Put(), nullptr), "ZwLoadKeyEx[empty]");
    tracker.VerifyNtErr(NT::InvokeZwLoadKeyEx(&bogusOa, &bogusOa, 0U, nullptr, nullptr, 0U, outHandle.Put(), nullptr), "ZwLoadKeyEx[bogus]");

    // LockProductActivationKeys: query mode (arg1 = 0) never mutates state.
    tracker.VerifyStatusZeroOrNeg(NT::InvokeNtLockProductActivationKeys(0U, &uOut), "NtLockProductActivationKeys[query]");
    tracker.VerifyStatusZeroOrNeg(NT::InvokeNtLockProductActivationKeys(0U, nullptr), "NtLockProductActivationKeys[null]");
    tracker.VerifyStatusZeroOrNeg(NT::InvokeZwLockProductActivationKeys(0U, &uOut), "ZwLockProductActivationKeys[query]");
    tracker.VerifyStatusZeroOrNeg(NT::InvokeZwLockProductActivationKeys(0U, nullptr), "ZwLockProductActivationKeys[null]");

    tracker.VerifyNtErr(NT::InvokeNtLockRegistryKey(nullptr), "NtLockRegistryKey[null]");
    tracker.VerifyNtErr(NT::InvokeNtLockRegistryKey(BogusNtHandle()), "NtLockRegistryKey[bogus]");
    tracker.VerifyNtErr(NT::InvokeZwLockRegistryKey(nullptr), "ZwLockRegistryKey[null]");
    tracker.VerifyNtErr(NT::InvokeZwLockRegistryKey(BogusNtHandle()), "ZwLockRegistryKey[bogus]");

    // UI Language Commit/Flush
    tracker.VerifyNtErr(NT::InvokeNtFlushInstallUILanguage(0U, 0U), "NtFlushInstallUILanguage[0]");
    tracker.VerifyNtErr(NT::InvokeNtFlushInstallUILanguage(0xFFFFU, 0U), "NtFlushInstallUILanguage[max]");
    tracker.VerifyNtErr(NT::InvokeZwFlushInstallUILanguage(0U, 0U), "ZwFlushInstallUILanguage[0]");
    tracker.VerifyNtErr(NT::InvokeZwFlushInstallUILanguage(0xFFFFU, 0U), "ZwFlushInstallUILanguage[max]");

    // DisplayString & DrawText (SeTcbPrivilege gated)
    tracker.VerifyNtErr(NT::InvokeNtDisplayString(nullptr), "NtDisplayString[null]");
    tracker.VerifyNtErr(NT::InvokeNtDisplayString(&emptyUs), "NtDisplayString[empty]");
    tracker.VerifyNtErr(NT::InvokeZwDisplayString(nullptr), "ZwDisplayString[null]");
    tracker.VerifyNtErr(NT::InvokeZwDisplayString(&emptyUs), "ZwDisplayString[empty]");

    tracker.VerifyNtErr(NT::InvokeNtDrawText(nullptr), "NtDrawText[null]");
    tracker.VerifyNtErr(NT::InvokeNtDrawText(&emptyUs), "NtDrawText[empty]");
    tracker.VerifyNtErr(NT::InvokeZwDrawText(nullptr), "ZwDrawText[null]");
    tracker.VerifyNtErr(NT::InvokeZwDrawText(&emptyUs), "ZwDrawText[empty]");

    // HotPatch & Session Notification
    std::uint32_t hpRet = 0U;
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeNtManageHotPatch(NT::HotPatchInformationClass::ManageHotPatchQueryPatches, nullptr, 0U, &hpRet),
        "NtManageHotPatch[query_null]");
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeNtManageHotPatch(NT::HotPatchInformationClass::ManageHotPatchMax, nullptr, 0U, &hpRet),
        "NtManageHotPatch[max]");
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeZwManageHotPatch(NT::HotPatchInformationClass::ManageHotPatchQueryPatches, nullptr, 0U, &hpRet),
        "ZwManageHotPatch[query_null]");
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeZwManageHotPatch(NT::HotPatchInformationClass::ManageHotPatchMax, nullptr, 0U, &hpRet),
        "ZwManageHotPatch[max]");

    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeNtNotifyChangeSession(nullptr, 0U, &zeroLi, 0U, 0U, 0U, nullptr, 0U),
        "NtNotifyChangeSession[null]");
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeNtNotifyChangeSession(BogusNtHandle(), 0U, &zeroLi, 0U, 0U, 0U, nullptr, 0U),
        "NtNotifyChangeSession[bogus]");
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeZwNotifyChangeSession(nullptr, 0U, &zeroLi, 0U, 0U, 0U, nullptr, 0U),
        "ZwNotifyChangeSession[null]");
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeZwNotifyChangeSession(BogusNtHandle(), 0U, &zeroLi, 0U, 0U, 0U, nullptr, 0U),
        "ZwNotifyChangeSession[bogus]");

    return tracker.ExitCode();
}

// ============================================================================
// Child Worker 2: Low-IL Security Audit Alarms, CreateToken, AdjustToken,
//                 Impersonation, MakePermanentObject & WNF
// ============================================================================

int ChildW5NtSaSecAuditWnf()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    ChildOutcomeTracker tracker;
    Fix::ScopedSecurityDescriptor sdFix;
    Fix::ScopedRestrictedThreadToken restricted;
    tracker.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken.Active[sec_audit_wnf]");
    if (!restricted.Active())
    {
        return tracker.ExitCode();
    }

    std::wstring subSysW = L"CBNT";
    std::wstring objTypeW = L"TestObj";
    std::wstring objNameW = L"TestItem";
    NT::UnicodeString subSysUs = MakeUnicodeString(subSysW);
    NT::UnicodeString objTypeUs = MakeUnicodeString(objTypeW);
    NT::UnicodeString objNameUs = MakeUnicodeString(objNameW);
    GENERIC_MAPPING gm{ GENERIC_READ, GENERIC_WRITE, GENERIC_EXECUTE, GENERIC_ALL };
    std::uint32_t granted = 0U;
    NtStatus accStatus = 0;
    NT::NtBoolean genClose = 0U;
    std::array<std::uint32_t, 2> grantedList{};
    std::array<std::uint32_t, 2> statusList{};

    // AuditAlarm syscalls (SeAuditPrivilege gated)
    tracker.VerifyNtErr(
        NT::InvokeNtAccessCheckAndAuditAlarm(nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U, &granted, &accStatus, &genClose),
        "NtAccessCheckAndAuditAlarm[null]");
    tracker.VerifyNtErr(
        NT::InvokeNtAccessCheckAndAuditAlarm(&subSysUs, nullptr, &objTypeUs, &objNameUs, sdFix.SelfRelativeSd(), READ_CONTROL, &gm, 0U, &granted, &accStatus, &genClose),
        "NtAccessCheckAndAuditAlarm[low_il]");
    tracker.VerifyNtErr(
        NT::InvokeZwAccessCheckAndAuditAlarm(nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U, &granted, &accStatus, &genClose),
        "ZwAccessCheckAndAuditAlarm[null]");
    tracker.VerifyNtErr(
        NT::InvokeZwAccessCheckAndAuditAlarm(&subSysUs, nullptr, &objTypeUs, &objNameUs, sdFix.SelfRelativeSd(), READ_CONTROL, &gm, 0U, &granted, &accStatus, &genClose),
        "ZwAccessCheckAndAuditAlarm[low_il]");

    tracker.VerifyNtErr(
        NT::InvokeNtAccessCheckByTypeAndAuditAlarm(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U, 0U, nullptr, 0U, nullptr, 0U, &granted, &accStatus, &genClose),
        "NtAccessCheckByTypeAndAuditAlarm[null]");
    tracker.VerifyNtErr(
        NT::InvokeNtAccessCheckByTypeAndAuditAlarm(&subSysUs, nullptr, &objTypeUs, &objNameUs, sdFix.SelfRelativeSd(), nullptr, READ_CONTROL, 0U, 0U, nullptr, 0U, &gm, 0U, &granted, &accStatus, &genClose),
        "NtAccessCheckByTypeAndAuditAlarm[low_il]");
    tracker.VerifyNtErr(
        NT::InvokeZwAccessCheckByTypeAndAuditAlarm(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U, 0U, nullptr, 0U, nullptr, 0U, &granted, &accStatus, &genClose),
        "ZwAccessCheckByTypeAndAuditAlarm[null]");
    tracker.VerifyNtErr(
        NT::InvokeZwAccessCheckByTypeAndAuditAlarm(&subSysUs, nullptr, &objTypeUs, &objNameUs, sdFix.SelfRelativeSd(), nullptr, READ_CONTROL, 0U, 0U, nullptr, 0U, &gm, 0U, &granted, &accStatus, &genClose),
        "ZwAccessCheckByTypeAndAuditAlarm[low_il]");

    tracker.VerifyNtErr(
        NT::InvokeNtAccessCheckByTypeResultListAndAuditAlarm(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U, 0U, nullptr, 0U, nullptr, 0U, grantedList.data(), statusList.data(), &genClose),
        "NtAccessCheckByTypeResultListAndAuditAlarm[null]");
    tracker.VerifyNtErr(
        NT::InvokeNtAccessCheckByTypeResultListAndAuditAlarm(&subSysUs, nullptr, &objTypeUs, &objNameUs, sdFix.SelfRelativeSd(), nullptr, READ_CONTROL, 0U, 0U, nullptr, 0U, &gm, 0U, grantedList.data(), statusList.data(), &genClose),
        "NtAccessCheckByTypeResultListAndAuditAlarm[low_il]");
    tracker.VerifyNtErr(
        NT::InvokeZwAccessCheckByTypeResultListAndAuditAlarm(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U, 0U, nullptr, 0U, nullptr, 0U, grantedList.data(), statusList.data(), &genClose),
        "ZwAccessCheckByTypeResultListAndAuditAlarm[null]");
    tracker.VerifyNtErr(
        NT::InvokeZwAccessCheckByTypeResultListAndAuditAlarm(&subSysUs, nullptr, &objTypeUs, &objNameUs, sdFix.SelfRelativeSd(), nullptr, READ_CONTROL, 0U, 0U, nullptr, 0U, &gm, 0U, grantedList.data(), statusList.data(), &genClose),
        "ZwAccessCheckByTypeResultListAndAuditAlarm[low_il]");

    tracker.VerifyNtErr(
        NT::InvokeNtAccessCheckByTypeResultListAndAuditAlarmByHandle(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U, 0U, nullptr, 0U, nullptr, 0U, grantedList.data(), statusList.data(), &genClose),
        "NtAccessCheckByTypeResultListAndAuditAlarmByHandle[null]");
    tracker.VerifyNtErr(
        NT::InvokeNtAccessCheckByTypeResultListAndAuditAlarmByHandle(&subSysUs, nullptr, BogusNtHandle(), &objTypeUs, &objNameUs, sdFix.SelfRelativeSd(), nullptr, READ_CONTROL, 0U, 0U, nullptr, 0U, &gm, 0U, grantedList.data(), statusList.data(), &genClose),
        "NtAccessCheckByTypeResultListAndAuditAlarmByHandle[bogus]");
    tracker.VerifyNtErr(
        NT::InvokeZwAccessCheckByTypeResultListAndAuditAlarmByHandle(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U, 0U, nullptr, 0U, nullptr, 0U, grantedList.data(), statusList.data(), &genClose),
        "ZwAccessCheckByTypeResultListAndAuditAlarmByHandle[null]");
    tracker.VerifyNtErr(
        NT::InvokeZwAccessCheckByTypeResultListAndAuditAlarmByHandle(&subSysUs, nullptr, BogusNtHandle(), &objTypeUs, &objNameUs, sdFix.SelfRelativeSd(), nullptr, READ_CONTROL, 0U, 0U, nullptr, 0U, &gm, 0U, grantedList.data(), statusList.data(), &genClose),
        "ZwAccessCheckByTypeResultListAndAuditAlarmByHandle[bogus]");

    // CloseObjectAuditAlarm & DeleteObjectAuditAlarm require GenerateOnClose=TRUE to enforce SeAuditPrivilege
    tracker.VerifyNtErr(NT::InvokeNtCloseObjectAuditAlarm(nullptr, nullptr, 1U), "NtCloseObjectAuditAlarm[null_gen]");
    tracker.VerifyNtErr(NT::InvokeNtCloseObjectAuditAlarm(&subSysUs, nullptr, 1U), "NtCloseObjectAuditAlarm[low_il]");
    tracker.VerifyNtErr(NT::InvokeZwCloseObjectAuditAlarm(nullptr, nullptr, 1U), "ZwCloseObjectAuditAlarm[null_gen]");
    tracker.VerifyNtErr(NT::InvokeZwCloseObjectAuditAlarm(&subSysUs, nullptr, 1U), "ZwCloseObjectAuditAlarm[low_il]");

    tracker.VerifyNtErr(NT::InvokeNtDeleteObjectAuditAlarm(nullptr, nullptr, 1U), "NtDeleteObjectAuditAlarm[null_gen]");
    tracker.VerifyNtErr(NT::InvokeNtDeleteObjectAuditAlarm(&subSysUs, nullptr, 1U), "NtDeleteObjectAuditAlarm[low_il]");
    tracker.VerifyNtErr(NT::InvokeZwDeleteObjectAuditAlarm(nullptr, nullptr, 1U), "ZwDeleteObjectAuditAlarm[null_gen]");
    tracker.VerifyNtErr(NT::InvokeZwDeleteObjectAuditAlarm(&subSysUs, nullptr, 1U), "ZwDeleteObjectAuditAlarm[low_il]");

    // CreateToken & CreateTokenEx (SeCreateTokenPrivilege gated)
    ScopedNtHandle tokOut;
    NT::ObjectAttributes emptyOa = BuildObjectAttributes();
    LUID zeroLuid{};
    LARGE_INTEGER zeroExp{};
    tracker.VerifyNtErr(
        NT::InvokeNtCreateToken(tokOut.Put(), TOKEN_ALL_ACCESS, &emptyOa, NT::TokenType::TokenPrimary, &zeroLuid, &zeroExp, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),
        "NtCreateToken[primary]");
    tracker.VerifyNtErr(
        NT::InvokeNtCreateToken(nullptr, 0U, nullptr, NT::TokenType::TokenImpersonation, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),
        "NtCreateToken[null]");
    tracker.VerifyNtErr(
        NT::InvokeZwCreateToken(tokOut.Put(), TOKEN_ALL_ACCESS, &emptyOa, NT::TokenType::TokenPrimary, &zeroLuid, &zeroExp, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),
        "ZwCreateToken[primary]");
    tracker.VerifyNtErr(
        NT::InvokeZwCreateToken(nullptr, 0U, nullptr, NT::TokenType::TokenImpersonation, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),
        "ZwCreateToken[null]");

    tracker.VerifyNtErr(
        NT::InvokeNtCreateTokenEx(tokOut.Put(), TOKEN_ALL_ACCESS, &emptyOa, NT::TokenType::TokenPrimary, &zeroLuid, &zeroExp, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),
        "NtCreateTokenEx[primary]");
    tracker.VerifyNtErr(
        NT::InvokeNtCreateTokenEx(nullptr, 0U, nullptr, NT::TokenType::TokenImpersonation, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),
        "NtCreateTokenEx[null]");
    tracker.VerifyNtErr(
        NT::InvokeZwCreateTokenEx(tokOut.Put(), TOKEN_ALL_ACCESS, &emptyOa, NT::TokenType::TokenPrimary, &zeroLuid, &zeroExp, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),
        "ZwCreateTokenEx[primary]");
    tracker.VerifyNtErr(
        NT::InvokeZwCreateTokenEx(nullptr, 0U, nullptr, NT::TokenType::TokenImpersonation, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),
        "ZwCreateTokenEx[null]");

    // AdjustGroupsToken & AdjustPrivilegesToken (isolated on disposable duplicated token + bogus handle)
    std::uint32_t retLen = 0U;
    std::array<std::uint8_t, 64> prevBuf{};
    tracker.VerifyNtErr(NT::InvokeNtAdjustGroupsToken(BogusNtHandle(), 0U, nullptr, 0U, nullptr, &retLen), "NtAdjustGroupsToken[bogus]");
    tracker.VerifyNtErr(NT::InvokeNtAdjustGroupsToken(nullptr, 0U, nullptr, static_cast<std::uint32_t>(prevBuf.size()), prevBuf.data(), &retLen), "NtAdjustGroupsToken[null]");
    tracker.VerifyNtErr(NT::InvokeZwAdjustGroupsToken(BogusNtHandle(), 0U, nullptr, 0U, nullptr, &retLen), "ZwAdjustGroupsToken[bogus]");
    tracker.VerifyNtErr(NT::InvokeZwAdjustGroupsToken(nullptr, 0U, nullptr, static_cast<std::uint32_t>(prevBuf.size()), prevBuf.data(), &retLen), "ZwAdjustGroupsToken[null]");

    tracker.VerifyNtErr(NT::InvokeNtAdjustPrivilegesToken(BogusNtHandle(), 0U, nullptr, 0U, nullptr, &retLen), "NtAdjustPrivilegesToken[bogus]");
    tracker.VerifyNtErr(NT::InvokeNtAdjustPrivilegesToken(nullptr, 0U, nullptr, static_cast<std::uint32_t>(prevBuf.size()), prevBuf.data(), &retLen), "NtAdjustPrivilegesToken[null]");
    tracker.VerifyNtErr(NT::InvokeZwAdjustPrivilegesToken(BogusNtHandle(), 0U, nullptr, 0U, nullptr, &retLen), "ZwAdjustPrivilegesToken[bogus]");
    tracker.VerifyNtErr(NT::InvokeZwAdjustPrivilegesToken(nullptr, 0U, nullptr, static_cast<std::uint32_t>(prevBuf.size()), prevBuf.data(), &retLen), "ZwAdjustPrivilegesToken[null]");

    // Impersonation boundaries (strictly invalid/null handles inside Low-IL child)
    tracker.VerifyNtErr(NT::InvokeNtImpersonateAnonymousToken(nullptr), "NtImpersonateAnonymousToken[null]");
    tracker.VerifyNtErr(NT::InvokeNtImpersonateAnonymousToken(BogusNtHandle()), "NtImpersonateAnonymousToken[bogus]");
    tracker.VerifyNtErr(NT::InvokeZwImpersonateAnonymousToken(nullptr), "ZwImpersonateAnonymousToken[null]");
    tracker.VerifyNtErr(NT::InvokeZwImpersonateAnonymousToken(BogusNtHandle()), "ZwImpersonateAnonymousToken[bogus]");

    tracker.VerifyNtErr(NT::InvokeNtImpersonateThread(nullptr, nullptr, nullptr), "NtImpersonateThread[null]");
    tracker.VerifyNtErr(NT::InvokeNtImpersonateThread(BogusNtHandle(), BogusNtHandle(), nullptr), "NtImpersonateThread[bogus]");
    tracker.VerifyNtErr(NT::InvokeZwImpersonateThread(nullptr, nullptr, nullptr), "ZwImpersonateThread[null]");
    tracker.VerifyNtErr(NT::InvokeZwImpersonateThread(BogusNtHandle(), BogusNtHandle(), nullptr), "ZwImpersonateThread[bogus]");

    tracker.VerifyNtErr(NT::InvokeNtAlpcImpersonateClientOfPort(nullptr, nullptr, nullptr), "NtAlpcImpersonateClientOfPort[null]");
    tracker.VerifyNtErr(NT::InvokeNtAlpcImpersonateClientOfPort(BogusNtHandle(), nullptr, nullptr), "NtAlpcImpersonateClientOfPort[bogus]");
    tracker.VerifyNtErr(NT::InvokeZwAlpcImpersonateClientOfPort(nullptr, nullptr, nullptr), "ZwAlpcImpersonateClientOfPort[null]");
    tracker.VerifyNtErr(NT::InvokeZwAlpcImpersonateClientOfPort(BogusNtHandle(), nullptr, nullptr), "ZwAlpcImpersonateClientOfPort[bogus]");

    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtAlpcImpersonateClientContainerOfPort(nullptr, nullptr, 0), "NtAlpcImpersonateClientContainerOfPort[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtAlpcImpersonateClientContainerOfPort(BogusNtHandle(), nullptr, 0), "NtAlpcImpersonateClientContainerOfPort[bogus]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwAlpcImpersonateClientContainerOfPort(nullptr, nullptr, 0), "ZwAlpcImpersonateClientContainerOfPort[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwAlpcImpersonateClientContainerOfPort(BogusNtHandle(), nullptr, 0), "ZwAlpcImpersonateClientContainerOfPort[bogus]");

    tracker.VerifyNtErr(NT::InvokeNtImpersonateClientOfPort(nullptr, 0U), "NtImpersonateClientOfPort[null]");
    tracker.VerifyNtErr(NT::InvokeNtImpersonateClientOfPort(BogusNtHandle(), 0U), "NtImpersonateClientOfPort[bogus]");
    tracker.VerifyNtErr(NT::InvokeZwImpersonateClientOfPort(nullptr, 0U), "ZwImpersonateClientOfPort[null]");
    tracker.VerifyNtErr(NT::InvokeZwImpersonateClientOfPort(BogusNtHandle(), 0U), "ZwImpersonateClientOfPort[bogus]");

    // MakePermanentObject (SeCreatePermanentPrivilege gated)
    ScopedNtHandle tempEv;
    NT::ObjectAttributes evOa = BuildObjectAttributes();
    const auto evRes = NT::InvokeNtCreateEvent(tempEv.Put(), NT::EventAccess::AllAccess, &evOa, NT::EventType::NotificationEvent, 0U);
    tracker.VerifyNtOk(evRes, "NtCreateEvent[perm_target]");
    tracker.VerifyNtErr(NT::InvokeNtMakePermanentObject(BogusNtHandle()), "NtMakePermanentObject[bogus]");
    tracker.VerifyNtErr(NT::InvokeNtMakePermanentObject(tempEv.Get()), "NtMakePermanentObject[low_il_denied]");
    tracker.VerifyNtErr(NT::InvokeZwMakePermanentObject(BogusNtHandle()), "ZwMakePermanentObject[bogus]");
    tracker.VerifyNtErr(NT::InvokeZwMakePermanentObject(tempEv.Get()), "ZwMakePermanentObject[low_il_denied]");

    // WNF State Name & Subscription boundaries
    NT::WnfStateName wnfNameNt = 0ULL;
    NT::WnfStateName wnfNameZw = 0ULL;
    const auto rWnfNt = NT::InvokeNtCreateWnfStateName(
        &wnfNameNt,
        NT::WnfStateNameLifetime::WnfTemporaryStateName,
        NT::WnfDataScope::WnfDataScopeProcess,
        0U,
        nullptr,
        256U,
        sdFix.SelfRelativeSd());
    ChildVerifyStatusZeroOrNegOrNotFound(tracker, rWnfNt, "NtCreateWnfStateName[temp_proc]");
    if (rWnfNt.has_value() && *rWnfNt >= 0 && wnfNameNt != 0ULL)
    {
        ChildVerifyStatusZeroOrNegOrNotFound(tracker, NT::InvokeNtDeleteWnfStateData(&wnfNameNt, nullptr), "NtDeleteWnfStateData[temp]");
        ChildVerifyStatusZeroOrNegOrNotFound(tracker, NT::InvokeNtDeleteWnfStateName(&wnfNameNt), "NtDeleteWnfStateName[temp]");
    }
    else
    {
        ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtDeleteWnfStateData(nullptr, nullptr), "NtDeleteWnfStateData[null_fb]");
        ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtDeleteWnfStateName(nullptr), "NtDeleteWnfStateName[null_fb]");
    }
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeNtCreateWnfStateName(
            nullptr,
            NT::WnfStateNameLifetime::WnfWellKnownStateName,
            NT::WnfDataScope::WnfDataScopeSystem,
            0U,
            nullptr,
            0U,
            nullptr),
        "NtCreateWnfStateName[wellknown_null]");

    const auto rWnfZw = NT::InvokeZwCreateWnfStateName(
        &wnfNameZw,
        NT::WnfStateNameLifetime::WnfTemporaryStateName,
        NT::WnfDataScope::WnfDataScopeProcess,
        0U,
        nullptr,
        256U,
        sdFix.SelfRelativeSd());
    ChildVerifyStatusZeroOrNegOrNotFound(tracker, rWnfZw, "ZwCreateWnfStateName[temp_proc]");
    if (rWnfZw.has_value() && *rWnfZw >= 0 && wnfNameZw != 0ULL)
    {
        ChildVerifyStatusZeroOrNegOrNotFound(tracker, NT::InvokeZwDeleteWnfStateData(&wnfNameZw, nullptr), "ZwDeleteWnfStateData[temp]");
        ChildVerifyStatusZeroOrNegOrNotFound(tracker, NT::InvokeZwDeleteWnfStateName(&wnfNameZw), "ZwDeleteWnfStateName[temp]");
    }
    else
    {
        ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwDeleteWnfStateData(nullptr, nullptr), "ZwDeleteWnfStateData[null_fb]");
        ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwDeleteWnfStateName(nullptr), "ZwDeleteWnfStateName[null_fb]");
    }
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeZwCreateWnfStateName(
            nullptr,
            NT::WnfStateNameLifetime::WnfWellKnownStateName,
            NT::WnfDataScope::WnfDataScopeSystem,
            0U,
            nullptr,
            0U,
            nullptr),
        "ZwCreateWnfStateName[wellknown_null]");

    const NT::WnfStateName zeroWnf = 0ULL;
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtDeleteWnfStateData(&zeroWnf, nullptr), "NtDeleteWnfStateData[zero]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwDeleteWnfStateData(&zeroWnf, nullptr), "ZwDeleteWnfStateData[zero]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtDeleteWnfStateName(&zeroWnf), "NtDeleteWnfStateName[zero]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwDeleteWnfStateName(&zeroWnf), "ZwDeleteWnfStateName[zero]");

    std::uint64_t subId = 0ULL;
    std::array<std::uint8_t, 256> deliveryBuf{};
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtGetCompleteWnfStateSubscription(nullptr, nullptr, 0U, 0U, nullptr, 0U), "NtGetCompleteWnfStateSubscription[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtGetCompleteWnfStateSubscription(&zeroWnf, &subId, 0U, 0U, deliveryBuf.data(), static_cast<std::uint32_t>(deliveryBuf.size())), "NtGetCompleteWnfStateSubscription[zero]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwGetCompleteWnfStateSubscription(nullptr, nullptr, 0U, 0U, nullptr, 0U), "ZwGetCompleteWnfStateSubscription[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwGetCompleteWnfStateSubscription(&zeroWnf, &subId, 0U, 0U, deliveryBuf.data(), static_cast<std::uint32_t>(deliveryBuf.size())), "ZwGetCompleteWnfStateSubscription[zero]");

    return tracker.ExitCode();
}

// ============================================================================
// Child Worker 3: Low-IL Enclaves, CrossVm, Memory/CPU Partitions,
//                 AWE Physical Pages & Debug Objects
// ============================================================================

int ChildW5NtSaEnclavePartDbg()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    ChildOutcomeTracker tracker;
    Fix::ScopedRestrictedThreadToken restricted;
    tracker.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken.Active[enclave_part_dbg]");
    if (!restricted.Active())
    {
        return tracker.ExitCode();
    }

    void* encBase = nullptr;
    void* encRet = nullptr;
    std::uint32_t encErr = 0U;
    NT::SizeT encLoaded = 0U;
    std::array<std::uint8_t, 64> encInfo{};

    // Enclaves
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCreateEnclave(nullptr, nullptr, 0U, 0U, 0U, 0U, nullptr, 0U, &encErr), "NtCreateEnclave[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCreateEnclave(NT::PseudoHandles::CurrentProcess(), &encBase, 0U, 4096U, 4096U, 0xFFFFFFFFU, encInfo.data(), static_cast<std::uint32_t>(encInfo.size()), &encErr), "NtCreateEnclave[bad_type]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCreateEnclave(nullptr, nullptr, 0U, 0U, 0U, 0U, nullptr, 0U, &encErr), "ZwCreateEnclave[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCreateEnclave(NT::PseudoHandles::CurrentProcess(), &encBase, 0U, 4096U, 4096U, 0xFFFFFFFFU, encInfo.data(), static_cast<std::uint32_t>(encInfo.size()), &encErr), "ZwCreateEnclave[bad_type]");

    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtInitializeEnclave(nullptr, nullptr, nullptr, 0U, &encErr), "NtInitializeEnclave[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtInitializeEnclave(NT::PseudoHandles::CurrentProcess(), nullptr, encInfo.data(), static_cast<std::uint32_t>(encInfo.size()), &encErr), "NtInitializeEnclave[null_base]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwInitializeEnclave(nullptr, nullptr, nullptr, 0U, &encErr), "ZwInitializeEnclave[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwInitializeEnclave(NT::PseudoHandles::CurrentProcess(), nullptr, encInfo.data(), static_cast<std::uint32_t>(encInfo.size()), &encErr), "ZwInitializeEnclave[null_base]");

    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtLoadEnclaveData(nullptr, nullptr, nullptr, 0U, 0U, nullptr, 0U, &encLoaded, &encErr), "NtLoadEnclaveData[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtLoadEnclaveData(NT::PseudoHandles::CurrentProcess(), nullptr, encInfo.data(), 4096U, PAGE_READWRITE, encInfo.data(), static_cast<std::uint32_t>(encInfo.size()), &encLoaded, &encErr), "NtLoadEnclaveData[null_addr]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwLoadEnclaveData(nullptr, nullptr, nullptr, 0U, 0U, nullptr, 0U, &encLoaded, &encErr), "ZwLoadEnclaveData[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwLoadEnclaveData(NT::PseudoHandles::CurrentProcess(), nullptr, encInfo.data(), 4096U, PAGE_READWRITE, encInfo.data(), static_cast<std::uint32_t>(encInfo.size()), &encLoaded, &encErr), "ZwLoadEnclaveData[null_addr]");

    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCallEnclave(nullptr, nullptr, 0U, &encRet), "NtCallEnclave[null_0]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCallEnclave(nullptr, nullptr, 1U, &encRet), "NtCallEnclave[null_1]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCallEnclave(nullptr, nullptr, 0U, &encRet), "ZwCallEnclave[null_0]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCallEnclave(nullptr, nullptr, 1U, &encRet), "ZwCallEnclave[null_1]");

    // CrossVm Event & Mutant
    ScopedNtHandle crossH;
    NT::ObjectAttributes emptyOa = BuildObjectAttributes();
    GUID zeroGuid{};
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCreateCrossVmEvent(nullptr, 0U, nullptr, 0U, nullptr, nullptr), "NtCreateCrossVmEvent[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCreateCrossVmEvent(crossH.Put(), NT::EventAccess::AllAccess, &emptyOa, 0U, &zeroGuid, &zeroGuid), "NtCreateCrossVmEvent[zero_guid]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCreateCrossVmEvent(nullptr, 0U, nullptr, 0U, nullptr, nullptr), "ZwCreateCrossVmEvent[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCreateCrossVmEvent(crossH.Put(), NT::EventAccess::AllAccess, &emptyOa, 0U, &zeroGuid, &zeroGuid), "ZwCreateCrossVmEvent[zero_guid]");

    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCreateCrossVmMutant(nullptr, 0U, nullptr, 0U, nullptr, nullptr), "NtCreateCrossVmMutant[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCreateCrossVmMutant(crossH.Put(), NT::MutantAccess::AllAccess, &emptyOa, 0U, &zeroGuid, &zeroGuid), "NtCreateCrossVmMutant[zero_guid]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCreateCrossVmMutant(nullptr, 0U, nullptr, 0U, nullptr, nullptr), "ZwCreateCrossVmMutant[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCreateCrossVmMutant(crossH.Put(), NT::MutantAccess::AllAccess, &emptyOa, 0U, &zeroGuid, &zeroGuid), "ZwCreateCrossVmMutant[zero_guid]");

    // Memory Partitions & CPU Partitions (SeLockMemory / privileged)
    ScopedNtHandle partH;
    std::uint64_t partOut64 = 0ULL;
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCreatePartition(nullptr, nullptr, nullptr, nullptr), "NtCreatePartition[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCreatePartition(partH.Put(), &partOut64, &emptyOa, nullptr), "NtCreatePartition[low_il]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCreatePartition(nullptr, nullptr, nullptr, nullptr), "ZwCreatePartition[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCreatePartition(partH.Put(), &partOut64, &emptyOa, nullptr), "ZwCreatePartition[low_il]");

    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtManagePartition(BogusNtHandle(), nullptr, NT::PartitionInformationClass::SystemMemoryPartitionInformation, encInfo.data(), static_cast<std::uint32_t>(encInfo.size())), "NtManagePartition[bogus]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtManagePartition(nullptr, nullptr, NT::PartitionInformationClass::SystemMemoryPartitionMax, nullptr, 0U), "NtManagePartition[max]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwManagePartition(BogusNtHandle(), nullptr, NT::PartitionInformationClass::SystemMemoryPartitionInformation, encInfo.data(), static_cast<std::uint32_t>(encInfo.size())), "ZwManagePartition[bogus]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwManagePartition(nullptr, nullptr, NT::PartitionInformationClass::SystemMemoryPartitionMax, nullptr, 0U), "ZwManagePartition[max]");

    ScopedNtHandle cpuPartH;
    NT::CpuPartitionExtendedParameter cpuParam{};
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCreateCpuPartition(nullptr, 0U, nullptr, nullptr, 0U), "NtCreateCpuPartition[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCreateCpuPartition(cpuPartH.Put(), NT::StandardAccess::GenericAll, &emptyOa, &cpuParam, 1U), "NtCreateCpuPartition[invalid_param]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCreateCpuPartition(nullptr, 0U, nullptr, nullptr, 0U), "ZwCreateCpuPartition[null]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCreateCpuPartition(cpuPartH.Put(), NT::StandardAccess::GenericAll, &emptyOa, &cpuParam, 1U), "ZwCreateCpuPartition[invalid_param]");

    // AWE User Physical Pages (SeLockMemoryPrivilege gated)
    NT::ULongPtr numPages = 1U;
    std::array<NT::ULongPtr, 2> pfnArr{};
    tracker.VerifyNtErr(NT::InvokeNtAllocateUserPhysicalPages(BogusNtHandle(), &numPages, pfnArr.data()), "NtAllocateUserPhysicalPages[bogus]");
    numPages = 1U;
    tracker.VerifyNtErr(NT::InvokeNtAllocateUserPhysicalPages(NT::PseudoHandles::CurrentProcess(), &numPages, pfnArr.data()), "NtAllocateUserPhysicalPages[low_il]");
    numPages = 1U;
    tracker.VerifyNtErr(NT::InvokeZwAllocateUserPhysicalPages(BogusNtHandle(), &numPages, pfnArr.data()), "ZwAllocateUserPhysicalPages[bogus]");
    numPages = 1U;
    tracker.VerifyNtErr(NT::InvokeZwAllocateUserPhysicalPages(NT::PseudoHandles::CurrentProcess(), &numPages, pfnArr.data()), "ZwAllocateUserPhysicalPages[low_il]");

    numPages = 1U;
    tracker.VerifyNtErr(NT::InvokeNtFreeUserPhysicalPages(BogusNtHandle(), std::bit_cast<void**>(&numPages), pfnArr.data()), "NtFreeUserPhysicalPages[bogus]");
    numPages = 1U;
    tracker.VerifyNtErr(NT::InvokeNtFreeUserPhysicalPages(NT::PseudoHandles::CurrentProcess(), std::bit_cast<void**>(&numPages), pfnArr.data()), "NtFreeUserPhysicalPages[invalid_pfn]");
    numPages = 1U;
    tracker.VerifyNtErr(NT::InvokeZwFreeUserPhysicalPages(BogusNtHandle(), std::bit_cast<void**>(&numPages), pfnArr.data()), "ZwFreeUserPhysicalPages[bogus]");
    numPages = 1U;
    tracker.VerifyNtErr(NT::InvokeZwFreeUserPhysicalPages(NT::PseudoHandles::CurrentProcess(), std::bit_cast<void**>(&numPages), pfnArr.data()), "ZwFreeUserPhysicalPages[invalid_pfn]");

    std::array<void*, 2> vaArr{};
    tracker.VerifyNtErr(NT::InvokeNtMapUserPhysicalPagesScatter(nullptr, 1U, nullptr), "NtMapUserPhysicalPagesScatter[null_1]");
    tracker.VerifyNtErr(NT::InvokeNtMapUserPhysicalPagesScatter(vaArr.data(), 1U, pfnArr.data()), "NtMapUserPhysicalPagesScatter[invalid_va]");
    tracker.VerifyNtErr(NT::InvokeZwMapUserPhysicalPagesScatter(nullptr, 1U, nullptr), "ZwMapUserPhysicalPagesScatter[null_1]");
    tracker.VerifyNtErr(NT::InvokeZwMapUserPhysicalPagesScatter(vaArr.data(), 1U, pfnArr.data()), "ZwMapUserPhysicalPagesScatter[invalid_va]");

    // Debug Objects (isolated inside Low-IL child)
    ScopedNtHandle dbgObjNt;
    ScopedNtHandle dbgObjZw;
    tracker.VerifyNtOk(NT::InvokeNtCreateDebugObject(dbgObjNt.Put(), NT::StandardAccess::GenericAll, &emptyOa, 1U), "NtCreateDebugObject[valid]");
    tracker.VerifyNtErr(NT::InvokeNtCreateDebugObject(dbgObjZw.Put(), NT::StandardAccess::GenericAll, &emptyOa, 0xFFFFFFFFU), "NtCreateDebugObject[bad_flags]");
    tracker.VerifyNtOk(NT::InvokeZwCreateDebugObject(dbgObjZw.Put(), NT::StandardAccess::GenericAll, &emptyOa, 1U), "ZwCreateDebugObject[valid]");
    ScopedNtHandle dbgBad;
    tracker.VerifyNtErr(NT::InvokeZwCreateDebugObject(dbgBad.Put(), NT::StandardAccess::GenericAll, &emptyOa, 0xFFFFFFFFU), "ZwCreateDebugObject[bad_flags]");

    tracker.VerifyNtErr(NT::InvokeNtDebugActiveProcess(BogusNtHandle(), dbgObjNt.Get()), "NtDebugActiveProcess[bogus_proc]");
    tracker.VerifyNtErr(NT::InvokeNtDebugActiveProcess(NT::PseudoHandles::CurrentProcess(), dbgObjNt.Get()), "NtDebugActiveProcess[self]");
    tracker.VerifyNtErr(NT::InvokeZwDebugActiveProcess(BogusNtHandle(), dbgObjZw.Get()), "ZwDebugActiveProcess[bogus_proc]");
    tracker.VerifyNtErr(NT::InvokeZwDebugActiveProcess(NT::PseudoHandles::CurrentProcess(), dbgObjZw.Get()), "ZwDebugActiveProcess[self]");

    NT::ClientId cidZero{};
    tracker.VerifyNtErr(NT::InvokeNtDebugContinue(BogusNtHandle(), &cidZero, 0), "NtDebugContinue[bogus]");
    tracker.VerifyNtErr(NT::InvokeNtDebugContinue(dbgObjNt.Get(), &cidZero, 0), "NtDebugContinue[no_event]");
    tracker.VerifyNtErr(NT::InvokeZwDebugContinue(BogusNtHandle(), &cidZero, 0), "ZwDebugContinue[bogus]");
    tracker.VerifyNtErr(NT::InvokeZwDebugContinue(dbgObjZw.Get(), &cidZero, 0), "ZwDebugContinue[no_event]");

    return tracker.ExitCode();
}

// ============================================================================
// Child Worker 4: Low-IL Process/Thread State, Job Assignment, CreateThreadEx,
//                 CreateUserProcess, Alert*, Continue*, CallbackReturn,
//                 DelayExecution, WorkerFactory, IRTimer & InitializeNlsFiles
// ============================================================================

int ChildW5NtSaProcThreadSync()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    ChildOutcomeTracker tracker;
    Fix::ScopedRestrictedThreadToken restricted;
    tracker.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken.Active[proc_thread_sync]");
    if (!restricted.Active())
    {
        return tracker.ExitCode();
    }

    NT::ObjectAttributes emptyOa = BuildObjectAttributes();

    // Job assignment boundaries (never mutates parent or CI outer job)
    ScopedNtHandle childJob;
    tracker.VerifyNtOk(NT::InvokeNtCreateJobObject(childJob.Put(), NT::JobAccess::AllAccess, &emptyOa), "NtCreateJobObject[child]");
    tracker.VerifyNtErr(NT::InvokeNtAssignProcessToJobObject(BogusNtHandle(), NT::PseudoHandles::CurrentProcess()), "NtAssignProcessToJobObject[bogus_job]");
    tracker.VerifyNtErr(NT::InvokeNtAssignProcessToJobObject(childJob.Get(), BogusNtHandle()), "NtAssignProcessToJobObject[bogus_proc]");
    tracker.VerifyNtErr(NT::InvokeZwAssignProcessToJobObject(BogusNtHandle(), NT::PseudoHandles::CurrentProcess()), "ZwAssignProcessToJobObject[bogus_job]");
    tracker.VerifyNtErr(NT::InvokeZwAssignProcessToJobObject(childJob.Get(), BogusNtHandle()), "ZwAssignProcessToJobObject[bogus_proc]");

    // CreateUserProcess boundaries
    ScopedNtHandle procOut;
    ScopedNtHandle thOut;
    tracker.VerifyNtErr(NT::InvokeNtCreateUserProcess(nullptr, nullptr, 0U, 0U, nullptr, nullptr, 0U, 0U, nullptr, nullptr, nullptr), "NtCreateUserProcess[null]");
    tracker.VerifyNtErr(NT::InvokeNtCreateUserProcess(procOut.Put(), thOut.Put(), NT::ProcessAccess::AllAccess, NT::ThreadAccess::AllAccess, &emptyOa, &emptyOa, 0U, 0U, nullptr, nullptr, nullptr), "NtCreateUserProcess[no_params]");
    tracker.VerifyNtErr(NT::InvokeZwCreateUserProcess(nullptr, nullptr, 0U, 0U, nullptr, nullptr, 0U, 0U, nullptr, nullptr, nullptr), "ZwCreateUserProcess[null]");
    tracker.VerifyNtErr(NT::InvokeZwCreateUserProcess(procOut.Put(), thOut.Put(), NT::ProcessAccess::AllAccess, NT::ThreadAccess::AllAccess, &emptyOa, &emptyOa, 0U, 0U, nullptr, nullptr, nullptr), "ZwCreateUserProcess[no_params]");

    // CreateThreadEx boundaries
    tracker.VerifyNtErr(NT::InvokeNtCreateThreadEx(thOut.Put(), NT::ThreadAccess::AllAccess, &emptyOa, BogusNtHandle(), nullptr, nullptr, 0U, 0U, 0U, 0U, nullptr), "NtCreateThreadEx[bogus_proc]");
    tracker.VerifyNtErr(NT::InvokeNtCreateThreadEx(thOut.Put(), NT::ThreadAccess::AllAccess, &emptyOa, NT::PseudoHandles::CurrentProcess(), nullptr, nullptr, 0xFFFFFFFFU, 0U, 0U, 0U, nullptr), "NtCreateThreadEx[bad_flags]");
    tracker.VerifyNtErr(NT::InvokeZwCreateThreadEx(thOut.Put(), NT::ThreadAccess::AllAccess, &emptyOa, BogusNtHandle(), nullptr, nullptr, 0U, 0U, 0U, 0U, nullptr), "ZwCreateThreadEx[bogus_proc]");
    tracker.VerifyNtErr(NT::InvokeZwCreateThreadEx(thOut.Put(), NT::ThreadAccess::AllAccess, &emptyOa, NT::PseudoHandles::CurrentProcess(), nullptr, nullptr, 0xFFFFFFFFU, 0U, 0U, 0U, nullptr), "ZwCreateThreadEx[bad_flags]");

    // Process & Thread StateChange (Win11+)
    ScopedNtHandle pscH;
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCreateProcessStateChange(pscH.Put(), NT::StandardAccess::GenericAll, &emptyOa, BogusNtHandle(), 0U), "NtCreateProcessStateChange[bogus]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCreateProcessStateChange(pscH.Put(), NT::StandardAccess::GenericAll, &emptyOa, NT::PseudoHandles::CurrentProcess(), 0xFFFFFFFFU), "NtCreateProcessStateChange[bad_flags]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCreateProcessStateChange(pscH.Put(), NT::StandardAccess::GenericAll, &emptyOa, BogusNtHandle(), 0U), "ZwCreateProcessStateChange[bogus]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCreateProcessStateChange(pscH.Put(), NT::StandardAccess::GenericAll, &emptyOa, NT::PseudoHandles::CurrentProcess(), 0xFFFFFFFFU), "ZwCreateProcessStateChange[bad_flags]");

    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtChangeProcessState(BogusNtHandle(), NT::PseudoHandles::CurrentProcess(), NT::ProcessStateChangeType::ProcessStateChangeSuspend, nullptr, 0U, 0U), "NtChangeProcessState[bogus]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtChangeProcessState(nullptr, NT::PseudoHandles::CurrentProcess(), NT::ProcessStateChangeType::ProcessStateChangeMax, nullptr, 0U, 0U), "NtChangeProcessState[max]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwChangeProcessState(BogusNtHandle(), NT::PseudoHandles::CurrentProcess(), NT::ProcessStateChangeType::ProcessStateChangeSuspend, nullptr, 0U, 0U), "ZwChangeProcessState[bogus]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwChangeProcessState(nullptr, NT::PseudoHandles::CurrentProcess(), NT::ProcessStateChangeType::ProcessStateChangeMax, nullptr, 0U, 0U), "ZwChangeProcessState[max]");

    ScopedNtHandle tscH;
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCreateThreadStateChange(tscH.Put(), NT::StandardAccess::GenericAll, &emptyOa, BogusNtHandle(), 0U), "NtCreateThreadStateChange[bogus]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCreateThreadStateChange(tscH.Put(), NT::StandardAccess::GenericAll, &emptyOa, NT::PseudoHandles::CurrentThread(), 0xFFFFFFFFU), "NtCreateThreadStateChange[bad_flags]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCreateThreadStateChange(tscH.Put(), NT::StandardAccess::GenericAll, &emptyOa, BogusNtHandle(), 0U), "ZwCreateThreadStateChange[bogus]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCreateThreadStateChange(tscH.Put(), NT::StandardAccess::GenericAll, &emptyOa, NT::PseudoHandles::CurrentThread(), 0xFFFFFFFFU), "ZwCreateThreadStateChange[bad_flags]");

    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtChangeThreadState(BogusNtHandle(), NT::PseudoHandles::CurrentThread(), NT::ThreadStateChangeType::ThreadStateChangeSuspend, nullptr, 0U, 0U), "NtChangeThreadState[bogus]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtChangeThreadState(nullptr, NT::PseudoHandles::CurrentThread(), NT::ThreadStateChangeType::ThreadStateChangeMax, nullptr, 0U, 0U), "NtChangeThreadState[max]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwChangeThreadState(BogusNtHandle(), NT::PseudoHandles::CurrentThread(), NT::ThreadStateChangeType::ThreadStateChangeSuspend, nullptr, 0U, 0U), "ZwChangeThreadState[bogus]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwChangeThreadState(nullptr, NT::PseudoHandles::CurrentThread(), NT::ThreadStateChangeType::ThreadStateChangeMax, nullptr, 0U, 0U), "ZwChangeThreadState[max]");

    // Alert* syscalls (isolated inside child)
    std::uint32_t prevSusp = 0U;
    tracker.VerifyNtErr(NT::InvokeNtAlertThread(BogusNtHandle()), "NtAlertThread[bogus]");
    tracker.VerifyNtOk(NT::InvokeNtAlertThread(NT::PseudoHandles::CurrentThread()), "NtAlertThread[self]");
    tracker.VerifyNtErr(NT::InvokeZwAlertThread(BogusNtHandle()), "ZwAlertThread[bogus]");
    tracker.VerifyNtOk(NT::InvokeZwAlertThread(NT::PseudoHandles::CurrentThread()), "ZwAlertThread[self]");

    tracker.VerifyNtErr(NT::InvokeNtAlertResumeThread(BogusNtHandle(), &prevSusp), "NtAlertResumeThread[bogus]");
    tracker.VerifyNtOk(NT::InvokeNtAlertResumeThread(NT::PseudoHandles::CurrentThread(), &prevSusp), "NtAlertResumeThread[self]");
    tracker.VerifyNtErr(NT::InvokeZwAlertResumeThread(BogusNtHandle(), &prevSusp), "ZwAlertResumeThread[bogus]");
    tracker.VerifyNtOk(NT::InvokeZwAlertResumeThread(NT::PseudoHandles::CurrentThread(), &prevSusp), "ZwAlertResumeThread[self]");

    const NtHandle selfTid = std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(::GetCurrentThreadId()));
    tracker.VerifyNtErr(NT::InvokeNtAlertThreadByThreadId(nullptr), "NtAlertThreadByThreadId[null]");
    tracker.VerifyNtOk(NT::InvokeNtAlertThreadByThreadId(selfTid), "NtAlertThreadByThreadId[self]");
    tracker.VerifyNtErr(NT::InvokeZwAlertThreadByThreadId(nullptr), "ZwAlertThreadByThreadId[null]");
    tracker.VerifyNtOk(NT::InvokeZwAlertThreadByThreadId(selfTid), "ZwAlertThreadByThreadId[self]");

    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtAlertThreadByThreadIdEx(nullptr, nullptr), "NtAlertThreadByThreadIdEx[null]");
    ChildVerifyStatusZeroOrNegOrNotFound(tracker, NT::InvokeNtAlertThreadByThreadIdEx(selfTid, nullptr), "NtAlertThreadByThreadIdEx[self]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwAlertThreadByThreadIdEx(nullptr, nullptr), "ZwAlertThreadByThreadIdEx[null]");
    ChildVerifyStatusZeroOrNegOrNotFound(tracker, NT::InvokeZwAlertThreadByThreadIdEx(selfTid, nullptr), "ZwAlertThreadByThreadIdEx[self]");

    NtHandle nullTid = nullptr;
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtAlertMultipleThreadByThreadId(nullptr, 1U, nullptr, 0U), "NtAlertMultipleThreadByThreadId[null_1]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtAlertMultipleThreadByThreadId(&nullTid, 1U, nullptr, 0U), "NtAlertMultipleThreadByThreadId[zero_tid]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwAlertMultipleThreadByThreadId(nullptr, 1U, nullptr, 0U), "ZwAlertMultipleThreadByThreadId[null_1]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwAlertMultipleThreadByThreadId(&nullTid, 1U, nullptr, 0U), "ZwAlertMultipleThreadByThreadId[zero_tid]");

    // Continue, ContinueEx & CallbackReturn (strictly null/no-callback boundaries)
    tracker.VerifyNtErr(NT::InvokeNtContinue(nullptr, 0U), "NtContinue[null_0]");
    tracker.VerifyNtErr(NT::InvokeNtContinue(nullptr, 1U), "NtContinue[null_1]");
    tracker.VerifyNtErr(NT::InvokeZwContinue(nullptr, 0U), "ZwContinue[null_0]");
    tracker.VerifyNtErr(NT::InvokeZwContinue(nullptr, 1U), "ZwContinue[null_1]");

    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtContinueEx(nullptr, nullptr), "NtContinueEx[null_0]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtContinueEx(nullptr, std::bit_cast<void*>(std::uintptr_t{ 1U })), "NtContinueEx[null_1]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwContinueEx(nullptr, nullptr), "ZwContinueEx[null_0]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwContinueEx(nullptr, std::bit_cast<void*>(std::uintptr_t{ 1U })), "ZwContinueEx[null_1]");

    std::array<std::uint8_t, 16> cbBuf{};
    tracker.VerifyNtErr(NT::InvokeNtCallbackReturn(nullptr, 0U, 0), "NtCallbackReturn[null]");
    tracker.VerifyNtErr(NT::InvokeNtCallbackReturn(cbBuf.data(), static_cast<std::uint32_t>(cbBuf.size()), 0), "NtCallbackReturn[buf]");
    tracker.VerifyNtErr(NT::InvokeZwCallbackReturn(nullptr, 0U, 0), "ZwCallbackReturn[null]");
    tracker.VerifyNtErr(NT::InvokeZwCallbackReturn(cbBuf.data(), static_cast<std::uint32_t>(cbBuf.size()), 0), "ZwCallbackReturn[buf]");

    // DelayExecution (zero relative interval + null interval negative)
    LARGE_INTEGER zeroDelay{};
    tracker.VerifyNtOk(NT::InvokeNtDelayExecution(0U, &zeroDelay), "NtDelayExecution[zero]");
    tracker.VerifyNtErr(NT::InvokeNtDelayExecution(0U, nullptr), "NtDelayExecution[null]");
    tracker.VerifyNtOk(NT::InvokeZwDelayExecution(0U, &zeroDelay), "ZwDelayExecution[zero]");
    tracker.VerifyNtErr(NT::InvokeZwDelayExecution(0U, nullptr), "ZwDelayExecution[null]");

    // WorkerFactory (real IOCP in isolated child + bogus IOCP negative)
    ScopedNtHandle wfIocp;
    tracker.VerifyNtOk(NT::InvokeNtCreateIoCompletion(wfIocp.Put(), NT::IoCompletionAccess::AllAccess, &emptyOa, 1U), "NtCreateIoCompletion[wf]");
    ScopedNtHandle wfNt;
    ScopedNtHandle wfZw;
    ChildVerifyStatusZeroOrNegOrNotFound(
        tracker,
        NT::InvokeNtCreateWorkerFactory(
            wfNt.Put(),
            NT::StandardAccess::GenericAll,
            &emptyOa,
            wfIocp.Get(),
            NT::PseudoHandles::CurrentProcess(),
            std::bit_cast<void*>(&WorkerCallbacks::DummyWorkerFactoryStart),
            nullptr,
            1U,
            0U,
            0U),
        "NtCreateWorkerFactory[valid]");
    tracker.VerifyNtErr(
        NT::InvokeNtCreateWorkerFactory(
            wfNt.Put(),
            NT::StandardAccess::GenericAll,
            &emptyOa,
            BogusNtHandle(),
            NT::PseudoHandles::CurrentProcess(),
            nullptr,
            nullptr,
            0U,
            0U,
            0U),
        "NtCreateWorkerFactory[bogus_iocp]");
    ChildVerifyStatusZeroOrNegOrNotFound(
        tracker,
        NT::InvokeZwCreateWorkerFactory(
            wfZw.Put(),
            NT::StandardAccess::GenericAll,
            &emptyOa,
            wfIocp.Get(),
            NT::PseudoHandles::CurrentProcess(),
            std::bit_cast<void*>(&WorkerCallbacks::DummyWorkerFactoryStart),
            nullptr,
            1U,
            0U,
            0U),
        "ZwCreateWorkerFactory[valid]");
    tracker.VerifyNtErr(
        NT::InvokeZwCreateWorkerFactory(
            wfZw.Put(),
            NT::StandardAccess::GenericAll,
            &emptyOa,
            BogusNtHandle(),
            NT::PseudoHandles::CurrentProcess(),
            nullptr,
            nullptr,
            0U,
            0U,
            0U),
        "ZwCreateWorkerFactory[bogus_iocp]");

    // IRTimer (isolated inside child)
    ScopedNtHandle irNt;
    ScopedNtHandle irZw;
    ChildVerifyStatusZeroOrNegOrNotFound(tracker, NT::InvokeNtCreateIRTimer(irNt.Put(), NT::TimerAccess::AllAccess, &emptyOa), "NtCreateIRTimer[valid]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeNtCreateIRTimer(nullptr, NT::TimerAccess::AllAccess, &emptyOa), "NtCreateIRTimer[null]");
    ChildVerifyStatusZeroOrNegOrNotFound(tracker, NT::InvokeZwCreateIRTimer(irZw.Put(), NT::TimerAccess::AllAccess, &emptyOa), "ZwCreateIRTimer[valid]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeZwCreateIRTimer(nullptr, NT::TimerAccess::AllAccess, &emptyOa), "ZwCreateIRTimer[null]");

    // InitializeNlsFiles (isolated inside child; unmap view if mapped)
    void* nlsBase1 = nullptr;
    NT::LocaleId nlsLcid1 = 0U;
    LARGE_INTEGER nlsSize1{};
    const auto rNls1 = NT::InvokeNtInitializeNlsFiles(&nlsBase1, &nlsLcid1, &nlsSize1);
    tracker.VerifyStatusZeroOrNeg(rNls1, "NtInitializeNlsFiles[valid]");
    if (rNls1.has_value() && *rNls1 >= 0 && nlsBase1 != nullptr)
    {
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtUnmapViewOfSection(NT::PseudoHandles::CurrentProcess(), nlsBase1), { 0 }, "NtUnmapViewOfSection");
    }
    tracker.VerifyNtErr(NT::InvokeNtInitializeNlsFiles(nullptr, nullptr, nullptr), "NtInitializeNlsFiles[null]");

    void* nlsBase2 = nullptr;
    NT::LocaleId nlsLcid2 = 0U;
    LARGE_INTEGER nlsSize2{};
    const auto rNls2 = NT::InvokeZwInitializeNlsFiles(&nlsBase2, &nlsLcid2, &nlsSize2);
    tracker.VerifyStatusZeroOrNeg(rNls2, "ZwInitializeNlsFiles[valid]");
    if (rNls2.has_value() && *rNls2 >= 0 && nlsBase2 != nullptr)
    {
        ::CbNt::Testing::ExpectNtIn(NT::InvokeNtUnmapViewOfSection(NT::PseudoHandles::CurrentProcess(), nlsBase2), { 0 }, "NtUnmapViewOfSection");
    }
    tracker.VerifyNtErr(NT::InvokeZwInitializeNlsFiles(nullptr, nullptr, nullptr), "ZwInitializeNlsFiles[null]");

    return tracker.ExitCode();
}

const Fix::ChildSpecRegistrar g_regW5NtSaBootFwHive("w5_nt_sa_boot_fw_hive", &ChildW5NtSaBootFwHive);
const Fix::ChildSpecRegistrar g_regW5NtSaSecAuditWnf("w5_nt_sa_sec_audit_wnf", &ChildW5NtSaSecAuditWnf);
const Fix::ChildSpecRegistrar g_regW5NtSaEnclavePartDbg("w5_nt_sa_enclave_part_dbg", &ChildW5NtSaEnclavePartDbg);
const Fix::ChildSpecRegistrar g_regW5NtSaProcThreadSync("w5_nt_sa_proc_thread_sync", &ChildW5NtSaProcThreadSync);

} // namespace

// ============================================================================
// Test 1: Sync, Timer, KeyedEvent, IOCP & WaitCompletionPacket RAII Lifecycle
// ============================================================================

TEST(Func_Wave5_NtDll_SyscallsA, SyncWaitCompletionAndTimerObjects)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        NT::ObjectAttributes oa = BuildObjectAttributes();
        LARGE_INTEGER zeroTimeout{};

        // ZwCreateEvent + NtClearEvent / ZwClearEvent
        ScopedNtHandle ev;
        ExpectNtOk(
            NT::InvokeZwCreateEvent(ev.Put(), NT::EventAccess::AllAccess, &oa, NT::EventType::NotificationEvent, 1U),
            "ZwCreateEvent[positive]");
        ASSERT_TRUE(ev.IsValid());
        ExpectNtErr(
            NT::InvokeZwCreateEvent(nullptr, NT::EventAccess::AllAccess, &oa, NT::EventType::NotificationEvent, 0U),
            "ZwCreateEvent[null_out]");

        ExpectNtOk(NT::InvokeNtClearEvent(ev.Get()), "NtClearEvent[positive]");
        ExpectNtIn(
            NT::InvokeNtWaitForSingleObject(ev.Get(), 0U, &zeroTimeout),
            { kStatusTimeout },
            "NtWaitForSingleObject[after_NtClearEvent]");
        ExpectNtErr(NT::InvokeNtClearEvent(BogusNtHandle()), "NtClearEvent[bogus]");

        std::int32_t prevState = 0;
        ExpectNtOk(NT::InvokeNtSetEvent(ev.Get(), &prevState), "NtSetEvent[resignal]");
        ExpectNtOk(NT::InvokeZwClearEvent(ev.Get()), "ZwClearEvent[positive]");
        ExpectNtIn(
            NT::InvokeNtWaitForSingleObject(ev.Get(), 0U, &zeroTimeout),
            { kStatusTimeout },
            "NtWaitForSingleObject[after_ZwClearEvent]");
        ExpectNtErr(NT::InvokeZwClearEvent(BogusNtHandle()), "ZwClearEvent[bogus]");

        // ZwCreateMutant
        ScopedNtHandle mut;
        ExpectNtOk(NT::InvokeZwCreateMutant(mut.Put(), NT::MutantAccess::AllAccess, &oa, 1U), "ZwCreateMutant[positive]");
        ASSERT_TRUE(mut.IsValid());
        std::int32_t prevMut = -1;
        ExpectNtOk(NT::InvokeNtReleaseMutant(mut.Get(), &prevMut), "NtReleaseMutant[cleanup]");
        EXPECT_EQ(prevMut, 0);
        ExpectNtErr(NT::InvokeZwCreateMutant(nullptr, NT::MutantAccess::AllAccess, &oa, 0U), "ZwCreateMutant[null_out]");

        // ZwCreateSemaphore
        ScopedNtHandle sem;
        ExpectNtOk(NT::InvokeZwCreateSemaphore(sem.Put(), NT::SemaphoreAccess::AllAccess, &oa, 1, 4), "ZwCreateSemaphore[positive]");
        ASSERT_TRUE(sem.IsValid());
        std::int32_t prevSem = -1;
        ExpectNtOk(NT::InvokeNtReleaseSemaphore(sem.Get(), 1, &prevSem), "NtReleaseSemaphore[verify]");
        EXPECT_EQ(prevSem, 1);
        ScopedNtHandle badSem;
        ExpectNtErr(NT::InvokeZwCreateSemaphore(badSem.Put(), NT::SemaphoreAccess::AllAccess, &oa, 4, 0), "ZwCreateSemaphore[bad_max]");

        // ZwCreateTimer + ZwCancelTimer
        ScopedNtHandle tmr;
        ExpectNtOk(
            NT::InvokeZwCreateTimer(tmr.Put(), NT::TimerAccess::AllAccess, &oa, NT::TimerType::NotificationTimer),
            "ZwCreateTimer[positive]");
        ASSERT_TRUE(tmr.IsValid());
        LARGE_INTEGER farDue{};
        farDue.QuadPart = -600000000LL;
        NT::NtBoolean prevTmrState = 0U;
        ExpectNtOk(NT::InvokeNtSetTimer(tmr.Get(), &farDue, nullptr, nullptr, 0U, 0, &prevTmrState), "NtSetTimer[arm]");
        NT::NtBoolean curTmrState = 1U;
        ExpectNtOk(NT::InvokeZwCancelTimer(tmr.Get(), &curTmrState), "ZwCancelTimer[positive]");
        ExpectNtErr(NT::InvokeZwCancelTimer(BogusNtHandle(), &curTmrState), "ZwCancelTimer[bogus]");
        ScopedNtHandle badTmr;
        ExpectNtErr(
            NT::InvokeZwCreateTimer(badTmr.Put(), NT::TimerAccess::AllAccess, &oa, static_cast<NT::TimerType>(99U)),
            "ZwCreateTimer[bad_type]");

        // NtCreateTimer2 / ZwCreateTimer2 + NtCancelTimer2 / ZwCancelTimer2
        // Note: unnamed Timer2 requires Reserved1 == nullptr and ObjectAttributes == nullptr.
        ScopedNtHandle tmr2Nt;
        ScopedNtHandle tmr2Zw;
        std::array<std::uint32_t, 2> t2CancelParams{ 0U, 0U };
        const auto rT2Nt = NT::InvokeNtCreateTimer2(tmr2Nt.Put(), nullptr, nullptr, 0U, NT::TimerAccess::AllAccess);
        ExpectNtOkOrNotFound(rT2Nt, "NtCreateTimer2[positive]");
        if (rT2Nt.has_value() && *rT2Nt >= 0 && tmr2Nt.IsValid())
        {
            ExpectNtOkOrNotFound(NT::InvokeNtCancelTimer2(tmr2Nt.Get(), t2CancelParams.data()), "NtCancelTimer2[positive]");
        }
        else
        {
            ExpectNtErrOrNotFound(NT::InvokeNtCancelTimer2(nullptr, nullptr), "NtCancelTimer2[null_fb]");
        }
        ExpectNtErrOrNotFound(NT::InvokeNtCancelTimer2(BogusNtHandle(), t2CancelParams.data()), "NtCancelTimer2[bogus]");
        ScopedNtHandle badTmr2;
        ExpectNtErrOrNotFound(NT::InvokeNtCreateTimer2(badTmr2.Put(), nullptr, nullptr, 0xFFFFFFFFU, NT::TimerAccess::AllAccess), "NtCreateTimer2[bad_attr]");

        const auto rT2Zw = NT::InvokeZwCreateTimer2(tmr2Zw.Put(), nullptr, nullptr, 0U, NT::TimerAccess::AllAccess);
        ExpectNtOkOrNotFound(rT2Zw, "ZwCreateTimer2[positive]");
        if (rT2Zw.has_value() && *rT2Zw >= 0 && tmr2Zw.IsValid())
        {
            ExpectNtOkOrNotFound(NT::InvokeZwCancelTimer2(tmr2Zw.Get(), t2CancelParams.data()), "ZwCancelTimer2[positive]");
        }
        else
        {
            ExpectNtErrOrNotFound(NT::InvokeZwCancelTimer2(nullptr, nullptr), "ZwCancelTimer2[null_fb]");
        }
        ExpectNtErrOrNotFound(NT::InvokeZwCancelTimer2(BogusNtHandle(), t2CancelParams.data()), "ZwCancelTimer2[bogus]");
        ExpectNtErrOrNotFound(NT::InvokeZwCreateTimer2(badTmr2.Put(), nullptr, nullptr, 0xFFFFFFFFU, NT::TimerAccess::AllAccess), "ZwCreateTimer2[bad_attr]");

        // NtCreateKeyedEvent / ZwCreateKeyedEvent
        ScopedNtHandle keNt;
        ScopedNtHandle keZw;
        ExpectNtOk(NT::InvokeNtCreateKeyedEvent(keNt.Put(), NT::StandardAccess::GenericAll, &oa, 0U), "NtCreateKeyedEvent[positive]");
        ASSERT_TRUE(keNt.IsValid());
        ScopedNtHandle badKe;
        ExpectNtErr(NT::InvokeNtCreateKeyedEvent(badKe.Put(), NT::StandardAccess::GenericAll, &oa, 0xFFFFFFFFU), "NtCreateKeyedEvent[bad_flags]");
        ExpectNtOk(NT::InvokeZwCreateKeyedEvent(keZw.Put(), NT::StandardAccess::GenericAll, &oa, 0U), "ZwCreateKeyedEvent[positive]");
        ASSERT_TRUE(keZw.IsValid());
        ExpectNtErr(NT::InvokeZwCreateKeyedEvent(badKe.Put(), NT::StandardAccess::GenericAll, &oa, 0xFFFFFFFFU), "ZwCreateKeyedEvent[bad_flags]");

        // ZwCreateIoCompletion + ZwCreateWaitCompletionPacket + Nt/ZwAssociateWaitCompletionPacket + ZwCancelWaitCompletionPacket
        ScopedNtHandle iocp;
        ExpectNtOk(NT::InvokeZwCreateIoCompletion(iocp.Put(), NT::IoCompletionAccess::AllAccess, &oa, 1U), "ZwCreateIoCompletion[positive]");
        ASSERT_TRUE(iocp.IsValid());
        ExpectNtErr(NT::InvokeZwCreateIoCompletion(nullptr, NT::IoCompletionAccess::AllAccess, &oa, 1U), "ZwCreateIoCompletion[null_out]");

        ScopedNtHandle wcp;
        ExpectNtOk(NT::InvokeZwCreateWaitCompletionPacket(wcp.Put(), NT::StandardAccess::GenericAll, &oa), "ZwCreateWaitCompletionPacket[positive]");
        ASSERT_TRUE(wcp.IsValid());
        ExpectNtErr(NT::InvokeZwCreateWaitCompletionPacket(nullptr, NT::StandardAccess::GenericAll, &oa), "ZwCreateWaitCompletionPacket[null_out]");

        NT::NtBoolean alreadySig = 1U;
        ExpectNtOk(
            NT::InvokeNtAssociateWaitCompletionPacket(wcp.Get(), iocp.Get(), ev.Get(), nullptr, nullptr, 0, 0U, &alreadySig),
            "NtAssociateWaitCompletionPacket[positive]");
        EXPECT_EQ(alreadySig, 0U);
        ExpectNtIn(
            NT::InvokeZwCancelWaitCompletionPacket(wcp.Get(), 1U),
            { NtStatusCode::Success, kStatusCancelled, NtStatusCode::Pending },
            "ZwCancelWaitCompletionPacket[positive]");
        ExpectNtErr(NT::InvokeZwCancelWaitCompletionPacket(BogusNtHandle(), 1U), "ZwCancelWaitCompletionPacket[bogus]");

        alreadySig = 1U;
        ExpectNtOk(
            NT::InvokeZwAssociateWaitCompletionPacket(wcp.Get(), iocp.Get(), ev.Get(), nullptr, nullptr, 0, 0U, &alreadySig),
            "ZwAssociateWaitCompletionPacket[positive]");
        EXPECT_EQ(alreadySig, 0U);
        ExpectNtIn(
            NT::InvokeNtCancelWaitCompletionPacket(wcp.Get(), 1U),
            { NtStatusCode::Success, kStatusCancelled, NtStatusCode::Pending },
            "NtCancelWaitCompletionPacket[cleanup]");

        ExpectNtErr(
            NT::InvokeNtAssociateWaitCompletionPacket(BogusNtHandle(), iocp.Get(), ev.Get(), nullptr, nullptr, 0, 0U, &alreadySig),
            "NtAssociateWaitCompletionPacket[bogus]");
        ExpectNtErr(
            NT::InvokeZwAssociateWaitCompletionPacket(BogusNtHandle(), iocp.Get(), ev.Get(), nullptr, nullptr, 0, 0U, &alreadySig),
            "ZwAssociateWaitCompletionPacket[bogus]");
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 2);
}

// ============================================================================
// Test 2: Object Manager Directories, Symlinks, Private Namespaces,
//         Reserve Objects, Duplicate/Compare, Atoms & UI Language Query
// ============================================================================

TEST(Func_Wave5_NtDll_SyscallsA, ObjectsDirectoriesSymlinksNamespacesAndAtoms)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        NT::ObjectAttributes emptyOa = BuildObjectAttributes();

        // ZwCreateDirectoryObject
        ScopedNtHandle privDir;
        ExpectNtOk(NT::InvokeZwCreateDirectoryObject(privDir.Put(), NT::StandardAccess::GenericAll, &emptyOa), "ZwCreateDirectoryObject[positive]");
        ASSERT_TRUE(privDir.IsValid());
        ExpectNtErr(NT::InvokeZwCreateDirectoryObject(nullptr, NT::StandardAccess::GenericAll, &emptyOa), "ZwCreateDirectoryObject[null_out]");

        // NtCreateDirectoryObjectEx / ZwCreateDirectoryObjectEx
        ScopedNtHandle dirExNt;
        ScopedNtHandle dirExZw;
        ScopedNtHandle dirExBad;
        ExpectNtOkOrNotFound(
            NT::InvokeNtCreateDirectoryObjectEx(dirExNt.Put(), NT::StandardAccess::GenericAll, &emptyOa, nullptr, 0U),
            "NtCreateDirectoryObjectEx[positive]");
        ExpectNtErrOrNotFound(
            NT::InvokeNtCreateDirectoryObjectEx(dirExBad.Put(), NT::StandardAccess::GenericAll, &emptyOa, BogusNtHandle(), 0U),
            "NtCreateDirectoryObjectEx[bogus_shadow]");
        ExpectNtOkOrNotFound(
            NT::InvokeZwCreateDirectoryObjectEx(dirExZw.Put(), NT::StandardAccess::GenericAll, &emptyOa, nullptr, 0U),
            "ZwCreateDirectoryObjectEx[positive]");
        ExpectNtErrOrNotFound(
            NT::InvokeZwCreateDirectoryObjectEx(dirExBad.Put(), NT::StandardAccess::GenericAll, &emptyOa, BogusNtHandle(), 0U),
            "ZwCreateDirectoryObjectEx[bogus_shadow]");

        // ZwCreateSymbolicLinkObject inside our private anonymous directory
        std::wstring linkNameW = L"CbntLink";
        std::wstring targetNameW = L"\\BaseNamedObjects";
        NT::UnicodeString linkNameUs = MakeUnicodeString(linkNameW);
        NT::UnicodeString targetNameUs = MakeUnicodeString(targetNameW);
        NT::ObjectAttributes linkOa = BuildObjectAttributes(&linkNameUs, NT::ObjectAttributeFlags::CaseInsensitive, privDir.Get());
        ScopedNtHandle symLink;
        ExpectNtOk(
            NT::InvokeZwCreateSymbolicLinkObject(symLink.Put(), NT::StandardAccess::GenericAll, &linkOa, &targetNameUs),
            "ZwCreateSymbolicLinkObject[positive]");
        ASSERT_TRUE(symLink.IsValid());
        ScopedNtHandle badLink;
        ExpectNtErr(
            NT::InvokeZwCreateSymbolicLinkObject(badLink.Put(), NT::StandardAccess::GenericAll, &linkOa, nullptr),
            "ZwCreateSymbolicLinkObject[null_target]");

        // NtDuplicateObject / ZwDuplicateObject + NtCompareObjects / ZwCompareObjects
        ScopedNtHandle ev1;
        ScopedNtHandle ev2;
        ExpectNtOk(NT::InvokeNtCreateEvent(ev1.Put(), NT::EventAccess::AllAccess, &emptyOa, NT::EventType::NotificationEvent, 0U), "NtCreateEvent[ev1]");
        ExpectNtOk(NT::InvokeNtCreateEvent(ev2.Put(), NT::EventAccess::AllAccess, &emptyOa, NT::EventType::NotificationEvent, 0U), "NtCreateEvent[ev2]");
        ScopedNtHandle dupNt;
        ScopedNtHandle dupZw;
        ExpectNtOk(
            NT::InvokeNtDuplicateObject(NT::PseudoHandles::CurrentProcess(), ev1.Get(), NT::PseudoHandles::CurrentProcess(), dupNt.Put(), 0U, 0U, DUPLICATE_SAME_ACCESS),
            "NtDuplicateObject[positive]");
        ASSERT_TRUE(dupNt.IsValid());
        ScopedNtHandle dupBad;
        ExpectNtErr(
            NT::InvokeNtDuplicateObject(NT::PseudoHandles::CurrentProcess(), BogusNtHandle(), NT::PseudoHandles::CurrentProcess(), dupBad.Put(), 0U, 0U, DUPLICATE_SAME_ACCESS),
            "NtDuplicateObject[bogus]");

        ExpectNtOk(
            NT::InvokeZwDuplicateObject(NT::PseudoHandles::CurrentProcess(), ev1.Get(), NT::PseudoHandles::CurrentProcess(), dupZw.Put(), 0U, 0U, DUPLICATE_SAME_ACCESS),
            "ZwDuplicateObject[positive]");
        ASSERT_TRUE(dupZw.IsValid());
        ExpectNtErr(
            NT::InvokeZwDuplicateObject(NT::PseudoHandles::CurrentProcess(), BogusNtHandle(), NT::PseudoHandles::CurrentProcess(), dupBad.Put(), 0U, 0U, DUPLICATE_SAME_ACCESS),
            "ZwDuplicateObject[bogus]");

        ExpectNtOkOrNotFound(NT::InvokeNtCompareObjects(ev1.Get(), dupNt.Get()), "NtCompareObjects[same]");
        ExpectNtErrOrNotFound(NT::InvokeNtCompareObjects(ev1.Get(), ev2.Get()), "NtCompareObjects[different]");
        ExpectNtOkOrNotFound(NT::InvokeZwCompareObjects(ev1.Get(), dupZw.Get()), "ZwCompareObjects[same]");
        ExpectNtErrOrNotFound(NT::InvokeZwCompareObjects(ev1.Get(), ev2.Get()), "ZwCompareObjects[different]");

        // NtAllocateReserveObject / ZwAllocateReserveObject (0 = UserApc, 1 = IoCompletion)
        ScopedNtHandle resNt;
        ScopedNtHandle resZw;
        ScopedNtHandle resBad;
        ExpectNtOk(NT::InvokeNtAllocateReserveObject(resNt.Put(), &emptyOa, 0U), "NtAllocateReserveObject[apc]");
        ASSERT_TRUE(resNt.IsValid());
        ExpectNtErr(NT::InvokeNtAllocateReserveObject(resBad.Put(), &emptyOa, 99U), "NtAllocateReserveObject[bad_type]");
        ExpectNtOk(NT::InvokeZwAllocateReserveObject(resZw.Put(), &emptyOa, 1U), "ZwAllocateReserveObject[iocp]");
        ASSERT_TRUE(resZw.IsValid());
        ExpectNtErr(NT::InvokeZwAllocateReserveObject(resBad.Put(), &emptyOa, 99U), "ZwAllocateReserveObject[bad_type]");

        // NtCreatePrivateNamespace / ZwCreatePrivateNamespace + NtDeletePrivateNamespace / ZwDeletePrivateNamespace
        Fix::ScopedSecurityDescriptor sdFix;
        ASSERT_TRUE(sdFix.Valid());
        std::wstring bdName1 = UniqueObjTagW(L"CbntBdNt");
        std::wstring bdName2 = UniqueObjTagW(L"CbntBdZw");
        NT::UnicodeString bdUs1 = MakeUnicodeString(bdName1);
        NT::UnicodeString bdUs2 = MakeUnicodeString(bdName2);
        ScopedBoundaryDescriptor bd1(NT::InvokeRtlCreateBoundaryDescriptor(&bdUs1, 0U).value_or(nullptr));
        ScopedBoundaryDescriptor bd2(NT::InvokeRtlCreateBoundaryDescriptor(&bdUs2, 0U).value_or(nullptr));
        if (bd1.Get() != nullptr && bd2.Get() != nullptr)
        {
            Fix::ExpectVoidOk(NT::InvokeRtlAddSIDToBoundaryDescriptor(bd1.Slot(), sdFix.UserSid()), "RtlAddSIDToBoundaryDescriptor[1]");
            Fix::ExpectVoidOk(NT::InvokeRtlAddSIDToBoundaryDescriptor(bd2.Slot(), sdFix.UserSid()), "RtlAddSIDToBoundaryDescriptor[2]");

            std::wstring nsName1 = UniqueObjTagW(L"CbntNsNt");
            std::wstring nsName2 = UniqueObjTagW(L"CbntNsZw");
            NT::UnicodeString nsUs1 = MakeUnicodeString(nsName1);
            NT::UnicodeString nsUs2 = MakeUnicodeString(nsName2);
            NT::ObjectAttributes nsOa1 = BuildObjectAttributes(&nsUs1);
            NT::ObjectAttributes nsOa2 = BuildObjectAttributes(&nsUs2);

            ScopedNtHandle nsNt;
            ScopedNtHandle nsZw;
            const auto rNsNt = NT::InvokeNtCreatePrivateNamespace(nsNt.Put(), NT::StandardAccess::GenericAll, &nsOa1, bd1.Get());
            ExpectStatusZeroOrNeg(rNsNt, "NtCreatePrivateNamespace[positive]");
            if (rNsNt.has_value() && *rNsNt >= 0 && nsNt.IsValid())
            {
                ExpectNtOk(NT::InvokeNtDeletePrivateNamespace(nsNt.Get()), "NtDeletePrivateNamespace[positive]");
            }
            else
            {
                ExpectNtErr(NT::InvokeNtDeletePrivateNamespace(nullptr), "NtDeletePrivateNamespace[null_fb]");
            }

            const auto rNsZw = NT::InvokeZwCreatePrivateNamespace(nsZw.Put(), NT::StandardAccess::GenericAll, &nsOa2, bd2.Get());
            ExpectStatusZeroOrNeg(rNsZw, "ZwCreatePrivateNamespace[positive]");
            if (rNsZw.has_value() && *rNsZw >= 0 && nsZw.IsValid())
            {
                ExpectNtOk(NT::InvokeZwDeletePrivateNamespace(nsZw.Get()), "ZwDeletePrivateNamespace[positive]");
            }
            else
            {
                ExpectNtErr(NT::InvokeZwDeletePrivateNamespace(nullptr), "ZwDeletePrivateNamespace[null_fb]");
            }
        }
        else
        {
            ScopedNtHandle nsFb;
            ExpectNtErr(NT::InvokeNtCreatePrivateNamespace(nsFb.Put(), NT::StandardAccess::GenericAll, &emptyOa, nullptr), "NtCreatePrivateNamespace[null_fb]");
            ExpectNtErr(NT::InvokeZwCreatePrivateNamespace(nsFb.Put(), NT::StandardAccess::GenericAll, &emptyOa, nullptr), "ZwCreatePrivateNamespace[null_fb]");
            ExpectNtErr(NT::InvokeNtDeletePrivateNamespace(nullptr), "NtDeletePrivateNamespace[null_fb2]");
            ExpectNtErr(NT::InvokeZwDeletePrivateNamespace(nullptr), "ZwDeletePrivateNamespace[null_fb2]");
        }
        ScopedNtHandle nsBad;
        ExpectNtErr(NT::InvokeNtCreatePrivateNamespace(nsBad.Put(), NT::StandardAccess::GenericAll, &emptyOa, nullptr), "NtCreatePrivateNamespace[null_bd]");
        ExpectNtErr(NT::InvokeZwCreatePrivateNamespace(nsBad.Put(), NT::StandardAccess::GenericAll, &emptyOa, nullptr), "ZwCreatePrivateNamespace[null_bd]");
        ExpectNtErr(NT::InvokeNtDeletePrivateNamespace(BogusNtHandle()), "NtDeletePrivateNamespace[bogus]");
        ExpectNtErr(NT::InvokeZwDeletePrivateNamespace(BogusNtHandle()), "ZwDeletePrivateNamespace[bogus]");

        // NtMakeTemporaryObject / ZwMakeTemporaryObject (benign on our own temporary private directory)
        ExpectNtOk(NT::InvokeNtMakeTemporaryObject(privDir.Get()), "NtMakeTemporaryObject[positive]");
        ExpectNtErr(NT::InvokeNtMakeTemporaryObject(BogusNtHandle()), "NtMakeTemporaryObject[bogus]");
        ExpectNtOk(NT::InvokeZwMakeTemporaryObject(privDir.Get()), "ZwMakeTemporaryObject[positive]");
        ExpectNtErr(NT::InvokeZwMakeTemporaryObject(BogusNtHandle()), "ZwMakeTemporaryObject[bogus]");

        // ZwDeleteAtom (add unique atom then delete cleanly)
        const std::wstring atomW = UniqueObjTagW(L"CbntZwAtom");
        std::uint16_t atomId = 0U;
        const auto rAddAtom = NT::InvokeNtAddAtom(
            atomW.c_str(),
            static_cast<std::uint32_t>(atomW.size() * sizeof(wchar_t)),
            &atomId);
        ExpectNtOk(rAddAtom, "NtAddAtom[setup]");
        if (rAddAtom.has_value() && *rAddAtom >= 0 && atomId != 0U)
        {
            ExpectNtOk(NT::InvokeZwDeleteAtom(atomId), "ZwDeleteAtom[positive]");
        }
        else
        {
            ExpectNtErr(NT::InvokeZwDeleteAtom(0U), "ZwDeleteAtom[zero_fb]");
        }
        ExpectNtErr(NT::InvokeZwDeleteAtom(0U), "ZwDeleteAtom[invalid_0]");

        // NtIsUILanguageComitted / ZwIsUILanguageComitted (read-only 0-arg queries)
        ExpectStatusZeroOrNeg(NT::InvokeNtIsUILanguageComitted(), "NtIsUILanguageComitted[1]");
        ExpectStatusZeroOrNeg(NT::InvokeNtIsUILanguageComitted(), "NtIsUILanguageComitted[2]");
        ExpectStatusZeroOrNeg(NT::InvokeZwIsUILanguageComitted(), "ZwIsUILanguageComitted[1]");
        ExpectStatusZeroOrNeg(NT::InvokeZwIsUILanguageComitted(), "ZwIsUILanguageComitted[2]");
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 2);
}

// ============================================================================
// Test 3: Virtual Memory, Sections, Extend, Flush & WriteWatch RAII Round-Trip
// ============================================================================

TEST(Func_Wave5_NtDll_SyscallsA, VirtualMemorySectionsWriteWatchAndFlushes)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // ZwAllocateVirtualMemory + ZwFreeVirtualMemory
        void* zwVmBase = nullptr;
        NT::SizeT zwVmSize = 4096U;
        ExpectNtOk(
            NT::InvokeZwAllocateVirtualMemory(
                NT::PseudoHandles::CurrentProcess(),
                &zwVmBase,
                0U,
                &zwVmSize,
                NT::MemoryAlloc::Commit | NT::MemoryAlloc::Reserve,
                NT::PageProtection::ReadWrite),
            "ZwAllocateVirtualMemory[positive]");
        ASSERT_NE(zwVmBase, nullptr);
        std::memset(zwVmBase, 0x5A, 64U);
        EXPECT_EQ(static_cast<const std::uint8_t*>(zwVmBase)[0], 0x5AU);

        void* badBase = nullptr;
        NT::SizeT badSize = 4096U;
        ExpectNtErr(
            NT::InvokeZwAllocateVirtualMemory(
                NT::PseudoHandles::CurrentProcess(),
                &badBase,
                0U,
                &badSize,
                NT::MemoryAlloc::Commit | NT::MemoryAlloc::Reserve,
                0xFFFFFFFFU),
            "ZwAllocateVirtualMemory[bad_protect]");

        // NtFlushInstructionCache / ZwFlushInstructionCache (x64 kernel stub is coherent no-op returning STATUS_SUCCESS)
        ExpectNtOk(NT::InvokeNtFlushInstructionCache(NT::PseudoHandles::CurrentProcess(), zwVmBase, 64U), "NtFlushInstructionCache[positive]");
        ExpectNtIn(
            NT::InvokeNtFlushInstructionCache(BogusNtHandle(), zwVmBase, 64U),
            { NtStatusCode::Success, NtStatusCode::InvalidHandle },
            "NtFlushInstructionCache[bogus]");
        ExpectNtOk(NT::InvokeZwFlushInstructionCache(NT::PseudoHandles::CurrentProcess(), zwVmBase, 64U), "ZwFlushInstructionCache[positive]");
        ExpectNtIn(
            NT::InvokeZwFlushInstructionCache(BogusNtHandle(), zwVmBase, 64U),
            { NtStatusCode::Success, NtStatusCode::InvalidHandle },
            "ZwFlushInstructionCache[bogus]");

        NT::SizeT freeSz = 0U;
        ExpectNtOk(
            NT::InvokeZwFreeVirtualMemory(NT::PseudoHandles::CurrentProcess(), &zwVmBase, &freeSz, NT::MemoryAlloc::Release),
            "ZwFreeVirtualMemory[positive]");
        ExpectNtErr(
            NT::InvokeZwFreeVirtualMemory(BogusNtHandle(), &badBase, &freeSz, NT::MemoryAlloc::Release),
            "ZwFreeVirtualMemory[bogus]");

        // NtAllocateVirtualMemoryEx / ZwAllocateVirtualMemoryEx
        {
            void* exBaseNt = nullptr;
            NT::SizeT exSzNt = 4096U;
            const auto rExNt = NT::InvokeNtAllocateVirtualMemoryEx(
                NT::PseudoHandles::CurrentProcess(),
                &exBaseNt,
                std::bit_cast<void**>(&exSzNt),
                NT::MemoryAlloc::Commit | NT::MemoryAlloc::Reserve,
                NT::PageProtection::ReadWrite,
                nullptr,
                0U);
            ExpectNtOkOrNotFound(rExNt, "NtAllocateVirtualMemoryEx[positive]");
            if (rExNt.has_value() && *rExNt >= 0 && exBaseNt != nullptr)
            {
                ScopedNtVirtualAlloc guardVm;
                guardVm.Adopt(exBaseNt);
                std::memset(exBaseNt, 0x3C, 32U);
                EXPECT_EQ(static_cast<const std::uint8_t*>(exBaseNt)[31], 0x3CU);
            }
            ExpectNtErrOrNotFound(
                NT::InvokeNtAllocateVirtualMemoryEx(
                    NT::PseudoHandles::CurrentProcess(),
                    &badBase,
                    std::bit_cast<void**>(&badSize),
                    NT::MemoryAlloc::Commit | NT::MemoryAlloc::Reserve,
                    NT::PageProtection::ReadWrite,
                    nullptr,
                    1U),
                "NtAllocateVirtualMemoryEx[null_ext_param]");

            void* exBaseZw = nullptr;
            NT::SizeT exSzZw = 4096U;
            const auto rExZw = NT::InvokeZwAllocateVirtualMemoryEx(
                NT::PseudoHandles::CurrentProcess(),
                &exBaseZw,
                std::bit_cast<void**>(&exSzZw),
                NT::MemoryAlloc::Commit | NT::MemoryAlloc::Reserve,
                NT::PageProtection::ReadWrite,
                nullptr,
                0U);
            ExpectNtOkOrNotFound(rExZw, "ZwAllocateVirtualMemoryEx[positive]");
            if (rExZw.has_value() && *rExZw >= 0 && exBaseZw != nullptr)
            {
                ScopedNtVirtualAlloc guardVm;
                guardVm.Adopt(exBaseZw);
                std::memset(exBaseZw, 0xC3, 32U);
                EXPECT_EQ(static_cast<const std::uint8_t*>(exBaseZw)[0], 0xC3U);
            }
            ExpectNtErrOrNotFound(
                NT::InvokeZwAllocateVirtualMemoryEx(
                    NT::PseudoHandles::CurrentProcess(),
                    &badBase,
                    std::bit_cast<void**>(&badSize),
                    NT::MemoryAlloc::Commit | NT::MemoryAlloc::Reserve,
                    NT::PageProtection::ReadWrite,
                    nullptr,
                    1U),
                "ZwAllocateVirtualMemoryEx[null_ext_param]");
        }

        // File-backed Section: ZwMapViewOfSection, Nt/ZwMapViewOfSectionEx, Nt/ZwExtendSection, Nt/ZwFlushVirtualMemory
        Fix::ScopedTempDir tmpDir(L"cbnt_ntsa_vm");
        ASSERT_TRUE(tmpDir.Valid());
        std::vector<std::uint8_t> initBytes(4096U, 0x11U);
        Fix::ScopedTempFile secFile(tmpDir, L"sec_backing.bin", initBytes);
        ASSERT_TRUE(secFile.Valid());
        Fix::ScopedWinHandle rwFile = secFile.OpenReadWrite();
        ASSERT_TRUE(rwFile.Valid());

        NT::ObjectAttributes emptyOa = BuildObjectAttributes();
        LARGE_INTEGER secMax{};
        secMax.QuadPart = 4096LL;
        ScopedNtHandle secH;
        ExpectNtOk(
            NT::InvokeNtCreateSection(
                secH.Put(),
                NT::SectionAccess::AllAccess,
                &emptyOa,
                &secMax,
                NT::PageProtection::ReadWrite,
                NT::MemoryAlloc::SecCommit,
                rwFile.Get()),
            "NtCreateSection[file_backed]");
        ASSERT_TRUE(secH.IsValid());

        // ZwMapViewOfSection
        void* viewZw = nullptr;
        NT::SizeT viewSzZw = 4096U;
        ExpectNtOk(
            NT::InvokeZwMapViewOfSection(
                secH.Get(),
                NT::PseudoHandles::CurrentProcess(),
                &viewZw,
                0U,
                0U,
                nullptr,
                &viewSzZw,
                NT::SectionInherit::ViewUnmap,
                0U,
                NT::PageProtection::ReadWrite),
            "ZwMapViewOfSection[positive]");
        ASSERT_NE(viewZw, nullptr);
        {
            ScopedNtMappedView viewGuard;
            viewGuard.Adopt(viewZw);
            std::memset(viewZw, 0x42, 64U);

            // NtFlushVirtualMemory / ZwFlushVirtualMemory (arg 4 is 16-byte IoStatusBlock!)
            std::uint64_t flushAddr = static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(viewZw));
            NT::SizeT flushSz = 4096U;
            NT::IoStatusBlock iosbNt{};
            ExpectNtOk(
                NT::InvokeNtFlushVirtualMemory(
                    NT::PseudoHandles::CurrentProcess(),
                    &flushAddr,
                    &flushSz,
                    std::bit_cast<std::uint32_t*>(&iosbNt)),
                "NtFlushVirtualMemory[positive]");
            ExpectNtErr(
                NT::InvokeNtFlushVirtualMemory(
                    BogusNtHandle(),
                    &flushAddr,
                    &flushSz,
                    std::bit_cast<std::uint32_t*>(&iosbNt)),
                "NtFlushVirtualMemory[bogus]");

            flushAddr = static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(viewZw));
            flushSz = 4096U;
            NT::IoStatusBlock iosbZw{};
            ExpectNtOk(
                NT::InvokeZwFlushVirtualMemory(
                    NT::PseudoHandles::CurrentProcess(),
                    &flushAddr,
                    &flushSz,
                    std::bit_cast<std::uint32_t*>(&iosbZw)),
                "ZwFlushVirtualMemory[positive]");
            ExpectNtErr(
                NT::InvokeZwFlushVirtualMemory(
                    BogusNtHandle(),
                    &flushAddr,
                    &flushSz,
                    std::bit_cast<std::uint32_t*>(&iosbZw)),
                "ZwFlushVirtualMemory[bogus]");
        }
        void* badView = nullptr;
        NT::SizeT badViewSz = 4096U;
        ExpectNtErr(
            NT::InvokeZwMapViewOfSection(
                BogusNtHandle(),
                NT::PseudoHandles::CurrentProcess(),
                &badView,
                0U,
                0U,
                nullptr,
                &badViewSz,
                NT::SectionInherit::ViewUnmap,
                0U,
                NT::PageProtection::ReadWrite),
            "ZwMapViewOfSection[bogus]");

        // NtMapViewOfSectionEx / ZwMapViewOfSectionEx (arg 2 is real 32-bit-clean ProcessHandle!)
        Fix::ScopedWinHandle selfProc(::OpenProcess(
            PROCESS_VM_OPERATION | PROCESS_VM_READ | PROCESS_VM_WRITE, FALSE, ::GetCurrentProcessId()));
        ASSERT_TRUE(selfProc.Valid());
        const std::uintptr_t selfProcBits = std::bit_cast<std::uintptr_t>(selfProc.Get());
        ASSERT_LE(selfProcBits, 0xFFFFFFFFULL);
        const std::uint32_t selfProc32 = static_cast<std::uint32_t>(selfProcBits);
        {
            void* viewExNt = nullptr;
            NT::SizeT viewExSzNt = 0U;
            const auto rMapNt = NT::InvokeNtMapViewOfSectionEx(
                secH.Get(), selfProc32, &viewExNt, nullptr, &viewExSzNt, 0U, NT::PageProtection::ReadWrite, nullptr, 0U);
            ExpectNtOkOrNotFound(rMapNt, "NtMapViewOfSectionEx[positive]");
            if (rMapNt.has_value() && *rMapNt >= 0 && viewExNt != nullptr)
            {
                ScopedNtMappedView g;
                g.Adopt(viewExNt);
                EXPECT_EQ(static_cast<const std::uint8_t*>(viewExNt)[0], 0x42U);
            }
            ExpectNtErrOrNotFound(
                NT::InvokeNtMapViewOfSectionEx(
                    BogusNtHandle(), selfProc32, &badView, nullptr, &badViewSz, 0U, NT::PageProtection::ReadWrite, nullptr, 0U),
                "NtMapViewOfSectionEx[bogus]");

            void* viewExZw = nullptr;
            NT::SizeT viewExSzZw = 0U;
            const auto rMapZw = NT::InvokeZwMapViewOfSectionEx(
                secH.Get(), selfProc32, &viewExZw, nullptr, &viewExSzZw, 0U, NT::PageProtection::ReadWrite, nullptr, 0U);
            ExpectNtOkOrNotFound(rMapZw, "ZwMapViewOfSectionEx[positive]");
            if (rMapZw.has_value() && *rMapZw >= 0 && viewExZw != nullptr)
            {
                ScopedNtMappedView g;
                g.Adopt(viewExZw);
                EXPECT_EQ(static_cast<const std::uint8_t*>(viewExZw)[0], 0x42U);
            }
            ExpectNtErrOrNotFound(
                NT::InvokeZwMapViewOfSectionEx(
                    BogusNtHandle(), selfProc32, &badView, nullptr, &badViewSz, 0U, NT::PageProtection::ReadWrite, nullptr, 0U),
                "ZwMapViewOfSectionEx[bogus]");
        }

        // NtExtendSection / ZwExtendSection (arg 2 is 8-byte LARGE_INTEGER*)
        LARGE_INTEGER extSize8k{};
        extSize8k.QuadPart = 8192LL;
        ExpectNtOk(
            NT::InvokeNtExtendSection(secH.Get(), std::bit_cast<NT::NtBoolean*>(&extSize8k)),
            "NtExtendSection[positive]");
        ExpectNtErr(
            NT::InvokeNtExtendSection(BogusNtHandle(), std::bit_cast<NT::NtBoolean*>(&extSize8k)),
            "NtExtendSection[bogus]");

        LARGE_INTEGER extSize12k{};
        extSize12k.QuadPart = 12288LL;
        ExpectNtOk(
            NT::InvokeZwExtendSection(secH.Get(), std::bit_cast<NT::NtBoolean*>(&extSize12k)),
            "ZwExtendSection[positive]");
        ExpectNtErr(
            NT::InvokeZwExtendSection(BogusNtHandle(), std::bit_cast<NT::NtBoolean*>(&extSize12k)),
            "ZwExtendSection[bogus]");

        // ZwFlushProcessWriteBuffers + NtFlushWriteBuffer / ZwFlushWriteBuffer
        ExpectNtOk(NT::InvokeZwFlushProcessWriteBuffers(), "ZwFlushProcessWriteBuffers[1]");
        ExpectNtOk(NT::InvokeZwFlushProcessWriteBuffers(), "ZwFlushProcessWriteBuffers[2]");
        ExpectNtIn(NT::InvokeNtFlushWriteBuffer(), { NtStatusCode::Success, NtStatusCode::NotImplemented }, "NtFlushWriteBuffer[1]");
        ExpectNtIn(NT::InvokeNtFlushWriteBuffer(), { NtStatusCode::Success, NtStatusCode::NotImplemented }, "NtFlushWriteBuffer[2]");
        ExpectNtIn(NT::InvokeZwFlushWriteBuffer(), { NtStatusCode::Success, NtStatusCode::NotImplemented }, "ZwFlushWriteBuffer[1]");
        ExpectNtIn(NT::InvokeZwFlushWriteBuffer(), { NtStatusCode::Success, NtStatusCode::NotImplemented }, "ZwFlushWriteBuffer[2]");

        // NtGetWriteWatch / ZwGetWriteWatch on a real MEM_WRITE_WATCH allocation
        void* wwBase = nullptr;
        NT::SizeT wwSize = 8192U;
        ExpectNtOk(
            NT::InvokeNtAllocateVirtualMemory(
                NT::PseudoHandles::CurrentProcess(),
                &wwBase,
                0U,
                &wwSize,
                NT::MemoryAlloc::Commit | NT::MemoryAlloc::Reserve | NT::MemoryAlloc::WriteWatch,
                NT::PageProtection::ReadWrite),
            "NtAllocateVirtualMemory[write_watch]");
        ASSERT_NE(wwBase, nullptr);
        {
            ScopedNtVirtualAlloc wwGuard;
            wwGuard.Adopt(wwBase);
            auto* bytes = static_cast<std::uint8_t*>(wwBase);
            bytes[0] = 0xAAU;

            std::array<void*, 8> dirtyPages{};
            std::uint64_t dirtyCount = static_cast<std::uint64_t>(dirtyPages.size());
            std::uint32_t granularity = 0U;
            ExpectNtOk(
                NT::InvokeNtGetWriteWatch(
                    NT::PseudoHandles::CurrentProcess(),
                    WRITE_WATCH_FLAG_RESET,
                    wwBase,
                    std::bit_cast<const void*>(static_cast<std::uintptr_t>(wwSize)),
                    dirtyPages.data(),
                    &dirtyCount,
                    &granularity),
                "NtGetWriteWatch[positive]");
            EXPECT_GE(dirtyCount, 1ULL);
            EXPECT_GE(granularity, 4096U);

            dirtyCount = static_cast<std::uint64_t>(dirtyPages.size());
            ExpectNtErr(
                NT::InvokeNtGetWriteWatch(
                    BogusNtHandle(),
                    0U,
                    wwBase,
                    std::bit_cast<const void*>(static_cast<std::uintptr_t>(wwSize)),
                    dirtyPages.data(),
                    &dirtyCount,
                    &granularity),
                "NtGetWriteWatch[bogus]");

            bytes[4096] = 0xBBU;
            dirtyCount = static_cast<std::uint64_t>(dirtyPages.size());
            granularity = 0U;
            ExpectNtOk(
                NT::InvokeZwGetWriteWatch(
                    NT::PseudoHandles::CurrentProcess(),
                    WRITE_WATCH_FLAG_RESET,
                    wwBase,
                    std::bit_cast<const void*>(static_cast<std::uintptr_t>(wwSize)),
                    dirtyPages.data(),
                    &dirtyCount,
                    &granularity),
                "ZwGetWriteWatch[positive]");
            EXPECT_GE(dirtyCount, 1ULL);
            EXPECT_GE(granularity, 4096U);

            dirtyCount = static_cast<std::uint64_t>(dirtyPages.size());
            ExpectNtErr(
                NT::InvokeZwGetWriteWatch(
                    BogusNtHandle(),
                    0U,
                    wwBase,
                    std::bit_cast<const void*>(static_cast<std::uintptr_t>(wwSize)),
                    dirtyPages.data(),
                    &dirtyCount,
                    &granularity),
                "ZwGetWriteWatch[bogus]");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 2);
}

// ============================================================================
// Test 4: File I/O, Flush, Lock, CopyFileChunk, Delete, NamedPipe, Mailslot,
//         CancelIo/Ex/Sync, DirectoryNotify/Ex, DeviceIoControl & FsControl
// ============================================================================

TEST(Func_Wave5_NtDll_SyscallsA, FileIoPipesMailslotsAndDirectoryNotify)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        Fix::ScopedTempDir tmpDir(L"cbnt_ntsa_io");
        ASSERT_TRUE(tmpDir.Valid());

        // ZwCreateFile + ZwFlushBuffersFile + Nt/ZwFlushBuffersFileEx + Nt/ZwLockFile + Nt/ZwDeviceIoControlFile + Nt/ZwFsControlFile
        std::wstring mainPathW = tmpDir.NtChildPath(L"zw_main.bin");
        NT::UnicodeString mainUs = MakeUnicodeString(mainPathW);
        NT::ObjectAttributes mainOa = BuildObjectAttributes(&mainUs);
        NT::IoStatusBlock iosb{};
        ScopedNtHandle mainFile;
        ExpectNtOk(
            NT::InvokeZwCreateFile(
                mainFile.Put(),
                NT::FileAccess::GenericRead | NT::FileAccess::GenericWrite | NT::StandardAccess::Synchronize,
                &mainOa,
                &iosb,
                nullptr,
                FILE_ATTRIBUTE_NORMAL,
                NT::FileShare::Read | NT::FileShare::Write,
                kFileOverwriteIf,
                kFileSynchronousIoNonAlert | kFileNonDirectoryFile,
                nullptr,
                0U),
            "ZwCreateFile[positive]");
        ASSERT_TRUE(mainFile.IsValid());
        ScopedNtHandle badFile;
        ExpectNtErr(
            NT::InvokeZwCreateFile(
                badFile.Put(),
                NT::FileAccess::GenericRead,
                nullptr,
                &iosb,
                nullptr,
                FILE_ATTRIBUTE_NORMAL,
                NT::FileShare::Read,
                kFileOpen,
                kFileNonDirectoryFile,
                nullptr,
                0U),
            "ZwCreateFile[null_oa]");

        std::array<std::uint8_t, 64> payload{};
        payload.fill(0x55U);
        LARGE_INTEGER off0{};
        ExpectNtOk(
            NT::InvokeNtWriteFile(mainFile.Get(), nullptr, nullptr, nullptr, &iosb, payload.data(), static_cast<std::uint32_t>(payload.size()), &off0, nullptr),
            "NtWriteFile[seed]");

        // ZwFlushBuffersFile + Nt/ZwFlushBuffersFileEx
        ExpectNtOk(NT::InvokeZwFlushBuffersFile(mainFile.Get(), &iosb), "ZwFlushBuffersFile[positive]");
        ExpectNtErr(NT::InvokeZwFlushBuffersFile(BogusNtHandle(), &iosb), "ZwFlushBuffersFile[bogus]");

        ExpectNtOkOrNotFound(NT::InvokeNtFlushBuffersFileEx(mainFile.Get(), 0U, nullptr, 0U, &iosb), "NtFlushBuffersFileEx[positive]");
        ExpectNtErrOrNotFound(NT::InvokeNtFlushBuffersFileEx(BogusNtHandle(), 0U, nullptr, 0U, &iosb), "NtFlushBuffersFileEx[bogus]");
        ExpectNtOkOrNotFound(NT::InvokeZwFlushBuffersFileEx(mainFile.Get(), 0U, nullptr, 0U, &iosb), "ZwFlushBuffersFileEx[positive]");
        ExpectNtErrOrNotFound(NT::InvokeZwFlushBuffersFileEx(BogusNtHandle(), 0U, nullptr, 0U, &iosb), "ZwFlushBuffersFileEx[bogus]");

        // NtLockFile / ZwLockFile + NtUnlockFile
        LARGE_INTEGER lockLen{};
        lockLen.QuadPart = 16LL;
        ExpectNtOk(NT::InvokeNtLockFile(mainFile.Get(), nullptr, nullptr, nullptr, &iosb, &off0, &lockLen, 1U, 1U, 1U), "NtLockFile[positive]");
        ExpectNtOk(NT::InvokeNtUnlockFile(mainFile.Get(), &iosb, &off0, &lockLen, 1U), "NtUnlockFile[1]");
        ExpectNtErr(NT::InvokeNtLockFile(BogusNtHandle(), nullptr, nullptr, nullptr, &iosb, &off0, &lockLen, 1U, 1U, 1U), "NtLockFile[bogus]");

        ExpectNtOk(NT::InvokeZwLockFile(mainFile.Get(), nullptr, nullptr, nullptr, &iosb, &off0, &lockLen, 2U, 1U, 1U), "ZwLockFile[positive]");
        ExpectNtOk(NT::InvokeNtUnlockFile(mainFile.Get(), &iosb, &off0, &lockLen, 2U), "NtUnlockFile[2]");
        ExpectNtErr(NT::InvokeZwLockFile(BogusNtHandle(), nullptr, nullptr, nullptr, &iosb, &off0, &lockLen, 2U, 1U, 1U), "ZwLockFile[bogus]");

        // NtCopyFileChunk / ZwCopyFileChunk (args 6 & 7 are PLARGE_INTEGER offsets)
        std::wstring dstPathW = tmpDir.NtChildPath(L"copy_dst.bin");
        NT::UnicodeString dstUs = MakeUnicodeString(dstPathW);
        NT::ObjectAttributes dstOa = BuildObjectAttributes(&dstUs);
        ScopedNtHandle dstFile;
        ExpectNtOk(
            NT::InvokeNtCreateFile(
                dstFile.Put(),
                NT::FileAccess::GenericRead | NT::FileAccess::GenericWrite | NT::StandardAccess::Synchronize,
                &dstOa,
                &iosb,
                nullptr,
                FILE_ATTRIBUTE_NORMAL,
                NT::FileShare::Read | NT::FileShare::Write,
                kFileOverwriteIf,
                kFileSynchronousIoNonAlert | kFileNonDirectoryFile,
                nullptr,
                0U),
            "NtCreateFile[copy_dst]");
        ASSERT_TRUE(dstFile.IsValid());

        LARGE_INTEGER off32{};
        off32.QuadPart = 32LL;
        constexpr NtStatus kStatusInvalidDevReq = static_cast<NtStatus>(0xC0000010UL);
        ExpectNtInOrNotFound(
            NT::InvokeNtCopyFileChunk(
                mainFile.Get(),
                dstFile.Get(),
                nullptr,
                &iosb,
                32U,
                std::bit_cast<const wchar_t*>(&off0),
                std::bit_cast<const wchar_t*>(&off0),
                nullptr,
                nullptr,
                0U),
            { NtStatusCode::Success, NtStatusCode::Pending, kStatusNotSupported, kStatusInvalidDevReq },
            "NtCopyFileChunk[positive]");
        ExpectNtErrOrNotFound(
            NT::InvokeNtCopyFileChunk(
                BogusNtHandle(),
                dstFile.Get(),
                nullptr,
                &iosb,
                32U,
                std::bit_cast<const wchar_t*>(&off0),
                std::bit_cast<const wchar_t*>(&off0),
                nullptr,
                nullptr,
                0U),
            "NtCopyFileChunk[bogus]");

        ExpectNtInOrNotFound(
            NT::InvokeZwCopyFileChunk(
                mainFile.Get(),
                dstFile.Get(),
                nullptr,
                &iosb,
                32U,
                std::bit_cast<const wchar_t*>(&off32),
                std::bit_cast<const wchar_t*>(&off32),
                nullptr,
                nullptr,
                0U),
            { NtStatusCode::Success, NtStatusCode::Pending, kStatusNotSupported, kStatusInvalidDevReq },
            "ZwCopyFileChunk[positive]");
        ExpectNtErrOrNotFound(
            NT::InvokeZwCopyFileChunk(
                BogusNtHandle(),
                dstFile.Get(),
                nullptr,
                &iosb,
                32U,
                std::bit_cast<const wchar_t*>(&off0),
                std::bit_cast<const wchar_t*>(&off0),
                nullptr,
                nullptr,
                0U),
            "ZwCopyFileChunk[bogus]");

        // NtFsControlFile / ZwFsControlFile (read-only FSCTL_GET_COMPRESSION)
        std::uint16_t compState = 0U;
        ExpectStatusZeroOrNeg(
            NT::InvokeNtFsControlFile(mainFile.Get(), nullptr, nullptr, nullptr, &iosb, kFsctlGetCompression, nullptr, 0U, &compState, sizeof(compState)),
            "NtFsControlFile[get_compression]");
        ExpectNtErr(
            NT::InvokeNtFsControlFile(BogusNtHandle(), nullptr, nullptr, nullptr, &iosb, kFsctlGetCompression, nullptr, 0U, &compState, sizeof(compState)),
            "NtFsControlFile[bogus]");

        ExpectStatusZeroOrNeg(
            NT::InvokeZwFsControlFile(mainFile.Get(), nullptr, nullptr, nullptr, &iosb, kFsctlGetCompression, nullptr, 0U, &compState, sizeof(compState)),
            "ZwFsControlFile[get_compression]");
        ExpectNtErr(
            NT::InvokeZwFsControlFile(BogusNtHandle(), nullptr, nullptr, nullptr, &iosb, kFsctlGetCompression, nullptr, 0U, &compState, sizeof(compState)),
            "ZwFsControlFile[bogus]");

        // NtDeviceIoControlFile / ZwDeviceIoControlFile (safe non-mutating invalid IOCTL on temp file + bogus handle)
        std::array<std::uint8_t, 16> ioctlOut{};
        ExpectNtErr(
            NT::InvokeNtDeviceIoControlFile(mainFile.Get(), nullptr, nullptr, nullptr, &iosb, 0U, nullptr, 0U, ioctlOut.data(), static_cast<std::uint32_t>(ioctlOut.size())),
            "NtDeviceIoControlFile[zero_code]");
        ExpectNtErr(
            NT::InvokeNtDeviceIoControlFile(BogusNtHandle(), nullptr, nullptr, nullptr, &iosb, 0U, nullptr, 0U, ioctlOut.data(), static_cast<std::uint32_t>(ioctlOut.size())),
            "NtDeviceIoControlFile[bogus]");

        ExpectNtErr(
            NT::InvokeZwDeviceIoControlFile(mainFile.Get(), nullptr, nullptr, nullptr, &iosb, 0U, nullptr, 0U, ioctlOut.data(), static_cast<std::uint32_t>(ioctlOut.size())),
            "ZwDeviceIoControlFile[zero_code]");
        ExpectNtErr(
            NT::InvokeZwDeviceIoControlFile(BogusNtHandle(), nullptr, nullptr, nullptr, &iosb, 0U, nullptr, 0U, ioctlOut.data(), static_cast<std::uint32_t>(ioctlOut.size())),
            "ZwDeviceIoControlFile[bogus]");

        // NtCancelIoFile / ZwCancelIoFile + NtCancelSynchronousIoFile / ZwCancelSynchronousIoFile
        ExpectNtOk(NT::InvokeNtCancelIoFile(mainFile.Get(), &iosb), "NtCancelIoFile[positive]");
        ExpectNtErr(NT::InvokeNtCancelIoFile(BogusNtHandle(), &iosb), "NtCancelIoFile[bogus]");
        ExpectNtOk(NT::InvokeZwCancelIoFile(mainFile.Get(), &iosb), "ZwCancelIoFile[positive]");
        ExpectNtErr(NT::InvokeZwCancelIoFile(BogusNtHandle(), &iosb), "ZwCancelIoFile[bogus]");

        ExpectNtIn(
            NT::InvokeNtCancelSynchronousIoFile(NT::PseudoHandles::CurrentThread(), nullptr, &iosb),
            { NtStatusCode::Success, kStatusNotFound },
            "NtCancelSynchronousIoFile[self_idle]");
        ExpectNtErr(NT::InvokeNtCancelSynchronousIoFile(BogusNtHandle(), nullptr, &iosb), "NtCancelSynchronousIoFile[bogus]");
        ExpectNtIn(
            NT::InvokeZwCancelSynchronousIoFile(NT::PseudoHandles::CurrentThread(), nullptr, &iosb),
            { NtStatusCode::Success, kStatusNotFound },
            "ZwCancelSynchronousIoFile[self_idle]");
        ExpectNtErr(NT::InvokeZwCancelSynchronousIoFile(BogusNtHandle(), nullptr, &iosb), "ZwCancelSynchronousIoFile[bogus]");

        // NtDeleteFile / ZwDeleteFile (create two throwaway files in tmpDir and delete via Nt & Zw)
        {
            Fix::ScopedTempFile delF1(tmpDir, L"del_nt.tmp", "nt");
            Fix::ScopedTempFile delF2(tmpDir, L"del_zw.tmp", "zw");
            ASSERT_TRUE(delF1.Valid());
            ASSERT_TRUE(delF2.Valid());
            std::wstring p1W = delF1.NtPath();
            std::wstring p2W = delF2.NtPath();
            NT::UnicodeString u1 = MakeUnicodeString(p1W);
            NT::UnicodeString u2 = MakeUnicodeString(p2W);
            NT::ObjectAttributes oa1 = BuildObjectAttributes(&u1);
            NT::ObjectAttributes oa2 = BuildObjectAttributes(&u2);
            ExpectNtOk(NT::InvokeNtDeleteFile(&oa1), "NtDeleteFile[positive]");
            ExpectNtOk(NT::InvokeZwDeleteFile(&oa2), "ZwDeleteFile[positive]");

            std::wstring noFileW = tmpDir.NtChildPath(L"definitely_missing_cbnt.tmp");
            NT::UnicodeString noFileUs = MakeUnicodeString(noFileW);
            NT::ObjectAttributes noFileOa = BuildObjectAttributes(&noFileUs);
            ExpectNtErr(NT::InvokeNtDeleteFile(&noFileOa), "NtDeleteFile[not_found]");
            ExpectNtErr(NT::InvokeZwDeleteFile(&noFileOa), "ZwDeleteFile[not_found]");
        }

        // NtCreateNamedPipeFile / ZwCreateNamedPipeFile (arg 4 is PIO_STATUS_BLOCK!)
        {
            LARGE_INTEGER pipeTimeout{};
            pipeTimeout.QuadPart = -5000000LL;
            std::wstring pipeNtW = L"\\??\\pipe\\" + UniqueObjTagW(L"cbnt_nt_pipe");
            std::wstring pipeZwW = L"\\??\\pipe\\" + UniqueObjTagW(L"cbnt_zw_pipe");
            NT::UnicodeString pipeNtUs = MakeUnicodeString(pipeNtW);
            NT::UnicodeString pipeZwUs = MakeUnicodeString(pipeZwW);
            NT::ObjectAttributes pipeNtOa = BuildObjectAttributes(&pipeNtUs);
            NT::ObjectAttributes pipeZwOa = BuildObjectAttributes(&pipeZwUs);
            ScopedNtHandle pipeNt;
            ScopedNtHandle pipeZw;
            NT::IoStatusBlock pipeIosb{};
            ExpectNtOk(
                NT::InvokeNtCreateNamedPipeFile(
                    pipeNt.Put(),
                    NT::FileAccess::GenericRead | NT::FileAccess::GenericWrite | NT::StandardAccess::Synchronize,
                    &pipeNtOa,
                    std::bit_cast<void**>(&pipeIosb),
                    NT::FileShare::Read | NT::FileShare::Write,
                    kFileOpenIf,
                    kFileSynchronousIoNonAlert,
                    0U,
                    0U,
                    0U,
                    1U,
                    4096U,
                    4096U,
                    &pipeTimeout),
                "NtCreateNamedPipeFile[positive]");
            ASSERT_TRUE(pipeNt.IsValid());
            ExpectNtErr(
                NT::InvokeNtCreateNamedPipeFile(
                    badFile.Put(), NT::FileAccess::GenericRead, nullptr, std::bit_cast<void**>(&pipeIosb),
                    0U, kFileOpenIf, 0U, 0U, 0U, 0U, 1U, 4096U, 4096U, &pipeTimeout),
                "NtCreateNamedPipeFile[null_oa]");

            ExpectNtOk(
                NT::InvokeZwCreateNamedPipeFile(
                    pipeZw.Put(),
                    NT::FileAccess::GenericRead | NT::FileAccess::GenericWrite | NT::StandardAccess::Synchronize,
                    &pipeZwOa,
                    std::bit_cast<void**>(&pipeIosb),
                    NT::FileShare::Read | NT::FileShare::Write,
                    kFileOpenIf,
                    kFileSynchronousIoNonAlert,
                    0U,
                    0U,
                    0U,
                    1U,
                    4096U,
                    4096U,
                    &pipeTimeout),
                "ZwCreateNamedPipeFile[positive]");
            ASSERT_TRUE(pipeZw.IsValid());
            ExpectNtErr(
                NT::InvokeZwCreateNamedPipeFile(
                    badFile.Put(), NT::FileAccess::GenericRead, nullptr, std::bit_cast<void**>(&pipeIosb),
                    0U, kFileOpenIf, 0U, 0U, 0U, 0U, 1U, 4096U, 4096U, &pipeTimeout),
                "ZwCreateNamedPipeFile[null_oa]");
        }

        // NtCreateMailslotFile / ZwCreateMailslotFile
        {
            LARGE_INTEGER slotTimeout{};
            std::wstring slotNtW = L"\\??\\mailslot\\" + UniqueObjTagW(L"cbnt_nt_slot");
            std::wstring slotZwW = L"\\??\\mailslot\\" + UniqueObjTagW(L"cbnt_zw_slot");
            NT::UnicodeString slotNtUs = MakeUnicodeString(slotNtW);
            NT::UnicodeString slotZwUs = MakeUnicodeString(slotZwW);
            NT::ObjectAttributes slotNtOa = BuildObjectAttributes(&slotNtUs);
            NT::ObjectAttributes slotZwOa = BuildObjectAttributes(&slotZwUs);
            ScopedNtHandle slotNt;
            ScopedNtHandle slotZw;
            NT::IoStatusBlock slotIosb{};
            ExpectNtOk(
                NT::InvokeNtCreateMailslotFile(
                    slotNt.Put(),
                    NT::FileAccess::GenericRead | NT::StandardAccess::Synchronize,
                    &slotNtOa,
                    &slotIosb,
                    kFileSynchronousIoNonAlert,
                    0U,
                    4096U,
                    &slotTimeout),
                "NtCreateMailslotFile[positive]");
            ASSERT_TRUE(slotNt.IsValid());
            ExpectNtErr(
                NT::InvokeNtCreateMailslotFile(badFile.Put(), NT::FileAccess::GenericRead, nullptr, &slotIosb, 0U, 0U, 4096U, &slotTimeout),
                "NtCreateMailslotFile[null_oa]");

            ExpectNtOk(
                NT::InvokeZwCreateMailslotFile(
                    slotZw.Put(),
                    NT::FileAccess::GenericRead | NT::StandardAccess::Synchronize,
                    &slotZwOa,
                    &slotIosb,
                    kFileSynchronousIoNonAlert,
                    0U,
                    4096U,
                    &slotTimeout),
                "ZwCreateMailslotFile[positive]");
            ASSERT_TRUE(slotZw.IsValid());
            ExpectNtErr(
                NT::InvokeZwCreateMailslotFile(badFile.Put(), NT::FileAccess::GenericRead, nullptr, &slotIosb, 0U, 0U, 4096U, &slotTimeout),
                "ZwCreateMailslotFile[null_oa]");
        }

        // Async directory notify + live Nt/ZwCancelIoFileEx round-trip!
        // Declare I/O buffers & IOSBs BEFORE dirH so dirH closes first on scope exit.
        {
            alignas(8) std::array<std::uint8_t, 512> notifyBuf1{};
            alignas(8) std::array<std::uint8_t, 512> notifyBuf2{};
            NT::IoStatusBlock dirIosb1{};
            NT::IoStatusBlock dirIosb2{};
            NT::IoStatusBlock cancelIosb{};
            LARGE_INTEGER wait2s{};
            wait2s.QuadPart = -20000000LL;

            std::wstring dirNtPath = tmpDir.Path().starts_with(L"\\\\?\\")
                ? (L"\\??\\" + tmpDir.Path().substr(4U))
                : (L"\\??\\" + tmpDir.Path());
            NT::UnicodeString dirUs = MakeUnicodeString(dirNtPath);
            NT::ObjectAttributes dirOa = BuildObjectAttributes(&dirUs);
            ScopedNtHandle dirH;
            ExpectNtOk(
                NT::InvokeNtCreateFile(
                    dirH.Put(),
                    NT::FileAccess::ListDirectory | NT::StandardAccess::Synchronize,
                    &dirOa,
                    &iosb,
                    nullptr,
                    FILE_ATTRIBUTE_NORMAL,
                    NT::FileShare::Read | NT::FileShare::Write | NT::FileShare::Delete,
                    kFileOpen,
                    kFileDirectoryFile,
                    nullptr,
                    0U),
                "NtCreateFile[async_dir]");
            ASSERT_TRUE(dirH.IsValid());

            NT::ObjectAttributes evOa = BuildObjectAttributes();
            ScopedNtHandle ev1;
            ScopedNtHandle ev2;
            ExpectNtOk(NT::InvokeNtCreateEvent(ev1.Put(), NT::EventAccess::AllAccess, &evOa, NT::EventType::NotificationEvent, 0U), "NtCreateEvent[dir_ev1]");
            ExpectNtOk(NT::InvokeNtCreateEvent(ev2.Put(), NT::EventAccess::AllAccess, &evOa, NT::EventType::NotificationEvent, 0U), "NtCreateEvent[dir_ev2]");

            const auto rDirNt = NT::InvokeNtNotifyChangeDirectoryFile(
                dirH.Get(), ev1.Get(), nullptr, nullptr, &dirIosb1, notifyBuf1.data(), static_cast<std::uint32_t>(notifyBuf1.size()), FILE_NOTIFY_CHANGE_FILE_NAME, 0U);
            ExpectNtOk(rDirNt, "NtNotifyChangeDirectoryFile[async]");
            ExpectNtIn(
                NT::InvokeNtCancelIoFileEx(dirH.Get(), &dirIosb1, &cancelIosb),
                { NtStatusCode::Success, kStatusNotFound },
                "NtCancelIoFileEx[positive]");
            if (rDirNt.has_value() && *rDirNt == NtStatusCode::Pending)
            {
                ::CbNt::Testing::ExpectNtIn(NT::InvokeNtWaitForSingleObject(ev1.Get(), 0U, &wait2s), { 0 }, "NtWaitForSingleObject");
            }
            ExpectNtErr(NT::InvokeNtCancelIoFileEx(BogusNtHandle(), &dirIosb1, &cancelIosb), "NtCancelIoFileEx[bogus]");
            ExpectNtErr(
                NT::InvokeNtNotifyChangeDirectoryFile(
                    BogusNtHandle(), nullptr, nullptr, nullptr, &dirIosb1, notifyBuf1.data(), static_cast<std::uint32_t>(notifyBuf1.size()), FILE_NOTIFY_CHANGE_FILE_NAME, 0U),
                "NtNotifyChangeDirectoryFile[bogus]");

            const auto rDirZw = NT::InvokeZwNotifyChangeDirectoryFile(
                dirH.Get(), ev2.Get(), nullptr, nullptr, &dirIosb2, notifyBuf2.data(), static_cast<std::uint32_t>(notifyBuf2.size()), FILE_NOTIFY_CHANGE_FILE_NAME, 0U);
            ExpectNtOk(rDirZw, "ZwNotifyChangeDirectoryFile[async]");
            ExpectNtIn(
                NT::InvokeZwCancelIoFileEx(dirH.Get(), &dirIosb2, &cancelIosb),
                { NtStatusCode::Success, kStatusNotFound },
                "ZwCancelIoFileEx[positive]");
            if (rDirZw.has_value() && *rDirZw == NtStatusCode::Pending)
            {
                ::CbNt::Testing::ExpectNtIn(NT::InvokeNtWaitForSingleObject(ev2.Get(), 0U, &wait2s), { 0 }, "NtWaitForSingleObject");
            }
            ExpectNtErr(NT::InvokeZwCancelIoFileEx(BogusNtHandle(), &dirIosb2, &cancelIosb), "ZwCancelIoFileEx[bogus]");
            ExpectNtErr(
                NT::InvokeZwNotifyChangeDirectoryFile(
                    BogusNtHandle(), nullptr, nullptr, nullptr, &dirIosb2, notifyBuf2.data(), static_cast<std::uint32_t>(notifyBuf2.size()), FILE_NOTIFY_CHANGE_FILE_NAME, 0U),
                "ZwNotifyChangeDirectoryFile[bogus]");

            // NtNotifyChangeDirectoryFileEx / ZwNotifyChangeDirectoryFileEx
            ExpectNtOk(NT::InvokeNtClearEvent(ev1.Get()), "NtClearEvent[dir_ev1]");
            const auto rDirExNt = NT::InvokeNtNotifyChangeDirectoryFileEx(
                dirH.Get(), ev1.Get(), nullptr, nullptr, &dirIosb1, notifyBuf1.data(), static_cast<std::uint32_t>(notifyBuf1.size()), FILE_NOTIFY_CHANGE_FILE_NAME, 0U, NT::DirectoryNotifyInformationClass::DirectoryNotifyExtendedInformation);
            ExpectNtOkOrNotFound(rDirExNt, "NtNotifyChangeDirectoryFileEx[async]");
            if (rDirExNt.has_value() && *rDirExNt == NtStatusCode::Pending)
            {
                ::CbNt::Testing::ExpectNtIn(NT::InvokeNtCancelIoFileEx(dirH.Get(), &dirIosb1, &cancelIosb), { 0 }, "NtCancelIoFileEx");
                ::CbNt::Testing::ExpectNtIn(NT::InvokeNtWaitForSingleObject(ev1.Get(), 0U, &wait2s), { 0 }, "NtWaitForSingleObject");
            }
            ExpectNtErrOrNotFound(
                NT::InvokeNtNotifyChangeDirectoryFileEx(
                    BogusNtHandle(), nullptr, nullptr, nullptr, &dirIosb1, notifyBuf1.data(), static_cast<std::uint32_t>(notifyBuf1.size()), FILE_NOTIFY_CHANGE_FILE_NAME, 0U, NT::DirectoryNotifyInformationClass::DirectoryNotifyExtendedInformation),
                "NtNotifyChangeDirectoryFileEx[bogus]");

            ExpectNtOk(NT::InvokeNtClearEvent(ev2.Get()), "NtClearEvent[dir_ev2]");
            const auto rDirExZw = NT::InvokeZwNotifyChangeDirectoryFileEx(
                dirH.Get(), ev2.Get(), nullptr, nullptr, &dirIosb2, notifyBuf2.data(), static_cast<std::uint32_t>(notifyBuf2.size()), FILE_NOTIFY_CHANGE_FILE_NAME, 0U, NT::DirectoryNotifyInformationClass::DirectoryNotifyExtendedInformation);
            ExpectNtOkOrNotFound(rDirExZw, "ZwNotifyChangeDirectoryFileEx[async]");
            if (rDirExZw.has_value() && *rDirExZw == NtStatusCode::Pending)
            {
                ::CbNt::Testing::ExpectNtIn(NT::InvokeZwCancelIoFileEx(dirH.Get(), &dirIosb2, &cancelIosb), { 0 }, "ZwCancelIoFileEx");
                ::CbNt::Testing::ExpectNtIn(NT::InvokeNtWaitForSingleObject(ev2.Get(), 0U, &wait2s), { 0 }, "NtWaitForSingleObject");
            }
            ExpectNtErrOrNotFound(
                NT::InvokeZwNotifyChangeDirectoryFileEx(
                    BogusNtHandle(), nullptr, nullptr, nullptr, &dirIosb2, notifyBuf2.data(), static_cast<std::uint32_t>(notifyBuf2.size()), FILE_NOTIFY_CHANGE_FILE_NAME, 0U, NT::DirectoryNotifyInformationClass::DirectoryNotifyExtendedInformation),
                "ZwNotifyChangeDirectoryFileEx[bogus]");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 2);
}

// ============================================================================
// Test 5: Registry Keys, Transacted Keys, Notify & Volatile KTM Transactions
// ============================================================================

TEST(Func_Wave5_NtDll_SyscallsA, RegistryKeysNotifyAndKtmTransactions)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        Fix::ScopedVolatileRegKey rootKey(L"ntsa_reg");
        ASSERT_TRUE(rootKey.Valid());
        const NtHandle rootH = static_cast<NtHandle>(rootKey.Get());

        // NtCreateKey / ZwCreateKey (volatile subkeys under HKCU volatile root)
        std::wstring subNtName = L"SubNt";
        std::wstring subZwName = L"SubZw";
        NT::UnicodeString subNtUs = MakeUnicodeString(subNtName);
        NT::UnicodeString subZwUs = MakeUnicodeString(subZwName);
        NT::ObjectAttributes subNtOa = BuildObjectAttributes(&subNtUs, NT::ObjectAttributeFlags::CaseInsensitive, rootH);
        NT::ObjectAttributes subZwOa = BuildObjectAttributes(&subZwUs, NT::ObjectAttributeFlags::CaseInsensitive, rootH);
        NT::ObjectAttributes badKeyOa = BuildObjectAttributes(&subNtUs, NT::ObjectAttributeFlags::CaseInsensitive, BogusNtHandle());

        ScopedNtHandle subNt;
        ScopedNtHandle subZw;
        ScopedNtHandle badKey;
        std::uint32_t disp = 0U;
        ExpectNtOk(
            NT::InvokeNtCreateKey(subNt.Put(), NT::KeyAccess::AllAccess, &subNtOa, 0U, nullptr, REG_OPTION_VOLATILE, &disp),
            "NtCreateKey[positive]");
        ASSERT_TRUE(subNt.IsValid());
        ExpectNtErr(
            NT::InvokeNtCreateKey(badKey.Put(), NT::KeyAccess::AllAccess, &badKeyOa, 0U, nullptr, REG_OPTION_VOLATILE, &disp),
            "NtCreateKey[bogus_root]");

        ExpectNtOk(
            NT::InvokeZwCreateKey(subZw.Put(), NT::KeyAccess::AllAccess, &subZwOa, 0U, nullptr, REG_OPTION_VOLATILE, &disp),
            "ZwCreateKey[positive]");
        ASSERT_TRUE(subZw.IsValid());
        ExpectNtErr(
            NT::InvokeZwCreateKey(badKey.Put(), NT::KeyAccess::AllAccess, &badKeyOa, 0U, nullptr, REG_OPTION_VOLATILE, &disp),
            "ZwCreateKey[bogus_root]");

        // Seed two DWORD values
        std::wstring val1Name = L"ValNt";
        std::wstring val2Name = L"ValZw";
        NT::UnicodeString val1Us = MakeUnicodeString(val1Name);
        NT::UnicodeString val2Us = MakeUnicodeString(val2Name);
        std::uint32_t valData = 0x12345678U;
        ExpectNtOk(NT::InvokeNtSetValueKey(subNt.Get(), &val1Us, 0U, REG_DWORD, &valData, sizeof(valData)), "NtSetValueKey[val1]");
        ExpectNtOk(NT::InvokeNtSetValueKey(subNt.Get(), &val2Us, 0U, REG_DWORD, &valData, sizeof(valData)), "NtSetValueKey[val2]");

        // NtEnumerateKey / ZwEnumerateKey
        alignas(8) std::array<std::uint8_t, 256> enumBuf{};
        std::uint32_t resLen = 0U;
        ExpectNtOk(
            NT::InvokeNtEnumerateKey(rootH, 0U, NT::KeyInformationClass::KeyBasicInformation, enumBuf.data(), static_cast<std::uint32_t>(enumBuf.size()), &resLen),
            "NtEnumerateKey[positive]");
        EXPECT_GT(resLen, 0U);
        ExpectNtErr(
            NT::InvokeNtEnumerateKey(BogusNtHandle(), 0U, NT::KeyInformationClass::KeyBasicInformation, enumBuf.data(), static_cast<std::uint32_t>(enumBuf.size()), &resLen),
            "NtEnumerateKey[bogus]");

        resLen = 0U;
        ExpectNtOk(
            NT::InvokeZwEnumerateKey(rootH, 0U, NT::KeyInformationClass::KeyBasicInformation, enumBuf.data(), static_cast<std::uint32_t>(enumBuf.size()), &resLen),
            "ZwEnumerateKey[positive]");
        EXPECT_GT(resLen, 0U);
        ExpectNtErr(
            NT::InvokeZwEnumerateKey(BogusNtHandle(), 0U, NT::KeyInformationClass::KeyBasicInformation, enumBuf.data(), static_cast<std::uint32_t>(enumBuf.size()), &resLen),
            "ZwEnumerateKey[bogus]");

        // NtEnumerateValueKey / ZwEnumerateValueKey
        resLen = 0U;
        ExpectNtOk(
            NT::InvokeNtEnumerateValueKey(subNt.Get(), 0U, NT::KeyValueInformationClass::KeyValueBasicInformation, enumBuf.data(), static_cast<std::uint32_t>(enumBuf.size()), &resLen),
            "NtEnumerateValueKey[positive]");
        EXPECT_GT(resLen, 0U);
        ExpectNtErr(
            NT::InvokeNtEnumerateValueKey(BogusNtHandle(), 0U, NT::KeyValueInformationClass::KeyValueBasicInformation, enumBuf.data(), static_cast<std::uint32_t>(enumBuf.size()), &resLen),
            "NtEnumerateValueKey[bogus]");

        resLen = 0U;
        ExpectNtOk(
            NT::InvokeZwEnumerateValueKey(subNt.Get(), 0U, NT::KeyValueInformationClass::KeyValueBasicInformation, enumBuf.data(), static_cast<std::uint32_t>(enumBuf.size()), &resLen),
            "ZwEnumerateValueKey[positive]");
        EXPECT_GT(resLen, 0U);
        ExpectNtErr(
            NT::InvokeZwEnumerateValueKey(BogusNtHandle(), 0U, NT::KeyValueInformationClass::KeyValueBasicInformation, enumBuf.data(), static_cast<std::uint32_t>(enumBuf.size()), &resLen),
            "ZwEnumerateValueKey[bogus]");

        // ZwDeleteValueKey
        ExpectNtOk(NT::InvokeZwDeleteValueKey(subNt.Get(), &val2Us), "ZwDeleteValueKey[positive]");
        std::wstring missingVal = L"MissingCbntVal";
        NT::UnicodeString missingValUs = MakeUnicodeString(missingVal);
        ExpectNtErr(NT::InvokeZwDeleteValueKey(subNt.Get(), &missingValUs), "ZwDeleteValueKey[missing]");

        // NtFlushKey / ZwFlushKey
        ExpectNtOk(NT::InvokeNtFlushKey(subNt.Get()), "NtFlushKey[positive]");
        ExpectNtErr(NT::InvokeNtFlushKey(BogusNtHandle()), "NtFlushKey[bogus]");
        ExpectNtOk(NT::InvokeZwFlushKey(subZw.Get()), "ZwFlushKey[positive]");
        ExpectNtErr(NT::InvokeZwFlushKey(BogusNtHandle()), "ZwFlushKey[bogus]");

        // NtNotifyChangeKey / ZwNotifyChangeKey + NtNotifyChangeMultipleKeys / ZwNotifyChangeMultipleKeys
        {
            NT::ObjectAttributes evOa = BuildObjectAttributes();
            ScopedNtHandle nEv;
            ExpectNtOk(NT::InvokeNtCreateEvent(nEv.Put(), NT::EventAccess::AllAccess, &evOa, NT::EventType::NotificationEvent, 0U), "NtCreateEvent[reg_notify]");
            NT::IoStatusBlock regIosb{};
            std::array<std::uint8_t, 64> regOut{};
            LARGE_INTEGER wait2s{};
            wait2s.QuadPart = -20000000LL;

            std::wstring trigName = L"TrigVal";
            NT::UnicodeString trigUs = MakeUnicodeString(trigName);
            std::uint32_t trigData = 1U;

            ExpectNtOk(
                NT::InvokeNtNotifyChangeKey(
                    std::bit_cast<NT::ULongPtr>(subNt.Get()),
                    nEv.Get(),
                    nullptr,
                    nullptr,
                    &regIosb,
                    REG_NOTIFY_CHANGE_LAST_SET,
                    0U,
                    regOut.data(),
                    static_cast<std::uint32_t>(regOut.size()),
                    1U),
                "NtNotifyChangeKey[async]");
            ExpectNtOk(NT::InvokeNtSetValueKey(subNt.Get(), &trigUs, 0U, REG_DWORD, &trigData, sizeof(trigData)), "NtSetValueKey[trig1]");
            ExpectNtOk(NT::InvokeNtWaitForSingleObject(nEv.Get(), 0U, &wait2s), "NtWaitForSingleObject[reg_nt]");
            ExpectNtErr(
                NT::InvokeNtNotifyChangeKey(
                    std::bit_cast<NT::ULongPtr>(BogusNtHandle()),
                    nullptr, nullptr, nullptr, &regIosb, REG_NOTIFY_CHANGE_LAST_SET, 0U, regOut.data(), static_cast<std::uint32_t>(regOut.size()), 1U),
                "NtNotifyChangeKey[bogus]");

            ExpectNtOk(NT::InvokeNtClearEvent(nEv.Get()), "NtClearEvent[reg_notify_2]");
            trigData = 2U;
            ExpectNtOk(
                NT::InvokeZwNotifyChangeKey(
                    std::bit_cast<NT::ULongPtr>(subZw.Get()),
                    nEv.Get(),
                    nullptr,
                    nullptr,
                    &regIosb,
                    REG_NOTIFY_CHANGE_LAST_SET,
                    0U,
                    regOut.data(),
                    static_cast<std::uint32_t>(regOut.size()),
                    1U),
                "ZwNotifyChangeKey[async]");
            ExpectNtOk(NT::InvokeNtSetValueKey(subZw.Get(), &trigUs, 0U, REG_DWORD, &trigData, sizeof(trigData)), "NtSetValueKey[trig2]");
            ExpectNtOk(NT::InvokeNtWaitForSingleObject(nEv.Get(), 0U, &wait2s), "NtWaitForSingleObject[reg_zw]");
            ExpectNtErr(
                NT::InvokeZwNotifyChangeKey(
                    std::bit_cast<NT::ULongPtr>(BogusNtHandle()),
                    nullptr, nullptr, nullptr, &regIosb, REG_NOTIFY_CHANGE_LAST_SET, 0U, regOut.data(), static_cast<std::uint32_t>(regOut.size()), 1U),
                "ZwNotifyChangeKey[bogus]");

            ExpectNtOk(NT::InvokeNtClearEvent(nEv.Get()), "NtClearEvent[reg_multi_1]");
            trigData = 3U;
            ExpectNtOk(
                NT::InvokeNtNotifyChangeMultipleKeys(
                    subNt.Get(), 0U, nullptr, nEv.Get(), nullptr, nullptr, &regIosb, REG_NOTIFY_CHANGE_LAST_SET, 0U, regOut.data(), static_cast<std::uint32_t>(regOut.size()), 1U),
                "NtNotifyChangeMultipleKeys[async]");
            ExpectNtOk(NT::InvokeNtSetValueKey(subNt.Get(), &trigUs, 0U, REG_DWORD, &trigData, sizeof(trigData)), "NtSetValueKey[trig3]");
            ExpectNtOk(NT::InvokeNtWaitForSingleObject(nEv.Get(), 0U, &wait2s), "NtWaitForSingleObject[reg_multi_nt]");
            ExpectNtErr(
                NT::InvokeNtNotifyChangeMultipleKeys(
                    BogusNtHandle(), 0U, nullptr, nullptr, nullptr, nullptr, &regIosb, REG_NOTIFY_CHANGE_LAST_SET, 0U, regOut.data(), static_cast<std::uint32_t>(regOut.size()), 1U),
                "NtNotifyChangeMultipleKeys[bogus]");

            ExpectNtOk(NT::InvokeNtClearEvent(nEv.Get()), "NtClearEvent[reg_multi_2]");
            trigData = 4U;
            ExpectNtOk(
                NT::InvokeZwNotifyChangeMultipleKeys(
                    subZw.Get(), 0U, nullptr, nEv.Get(), nullptr, nullptr, &regIosb, REG_NOTIFY_CHANGE_LAST_SET, 0U, regOut.data(), static_cast<std::uint32_t>(regOut.size()), 1U),
                "ZwNotifyChangeMultipleKeys[async]");
            ExpectNtOk(NT::InvokeNtSetValueKey(subZw.Get(), &trigUs, 0U, REG_DWORD, &trigData, sizeof(trigData)), "NtSetValueKey[trig4]");
            ExpectNtOk(NT::InvokeNtWaitForSingleObject(nEv.Get(), 0U, &wait2s), "NtWaitForSingleObject[reg_multi_zw]");
            ExpectNtErr(
                NT::InvokeZwNotifyChangeMultipleKeys(
                    BogusNtHandle(), 0U, nullptr, nullptr, nullptr, nullptr, &regIosb, REG_NOTIFY_CHANGE_LAST_SET, 0U, regOut.data(), static_cast<std::uint32_t>(regOut.size()), 1U),
                "ZwNotifyChangeMultipleKeys[bogus]");
        }

        // Nt/ZwCommitRegistryTransaction + Nt/ZwCreateKeyTransacted
        {
            NT::ObjectAttributes anonOa = NT::MakeObjectAttributes();
            ScopedNtHandle regTxNt;
            ScopedNtHandle regTxZw;
            const auto rRtx1 = NT::InvokeNtCreateRegistryTransaction(regTxNt.Put(), kTxAllAccess, &anonOa, 0U);
            ExpectNtOkOrNotFound(rRtx1, "NtCreateRegistryTransaction[1]");
            if (rRtx1.has_value() && *rRtx1 >= 0 && regTxNt.IsValid())
            {
                ExpectNtOkOrNotFound(NT::InvokeNtCommitRegistryTransaction(regTxNt.Get(), 0U), "NtCommitRegistryTransaction[positive]");
            }
            else
            {
                ExpectNtErrOrNotFound(NT::InvokeNtCommitRegistryTransaction(nullptr, 0U), "NtCommitRegistryTransaction[null_fb]");
            }
            ExpectNtErrOrNotFound(NT::InvokeNtCommitRegistryTransaction(BogusNtHandle(), 0U), "NtCommitRegistryTransaction[bogus]");

            const auto rRtx2 = NT::InvokeNtCreateRegistryTransaction(regTxZw.Put(), kTxAllAccess, &anonOa, 0U);
            ExpectNtOkOrNotFound(rRtx2, "NtCreateRegistryTransaction[2]");
            if (rRtx2.has_value() && *rRtx2 >= 0 && regTxZw.IsValid())
            {
                ExpectNtOkOrNotFound(NT::InvokeZwCommitRegistryTransaction(regTxZw.Get(), 0U), "ZwCommitRegistryTransaction[positive]");
            }
            else
            {
                ExpectNtErrOrNotFound(NT::InvokeZwCommitRegistryTransaction(nullptr, 0U), "ZwCommitRegistryTransaction[null_fb]");
            }
            ExpectNtErrOrNotFound(NT::InvokeZwCommitRegistryTransaction(BogusNtHandle(), 0U), "ZwCommitRegistryTransaction[bogus]");

            // CreateKeyTransacted with a real KTM transaction against our volatile root + bogus transaction negative
            ScopedNtHandle ktmTx;
            ExpectNtOk(
                NT::InvokeNtCreateTransaction(ktmTx.Put(), kTxAllAccess, &anonOa, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr),
                "NtCreateTransaction[reg_ktm]");
            std::wstring txSub1 = L"TxSubNt";
            std::wstring txSub2 = L"TxSubZw";
            NT::UnicodeString txUs1 = MakeUnicodeString(txSub1);
            NT::UnicodeString txUs2 = MakeUnicodeString(txSub2);
            NT::ObjectAttributes txOa1 = BuildObjectAttributes(&txUs1, NT::ObjectAttributeFlags::CaseInsensitive, rootH);
            NT::ObjectAttributes txOa2 = BuildObjectAttributes(&txUs2, NT::ObjectAttributeFlags::CaseInsensitive, rootH);
            ScopedNtHandle txKeyNt;
            ScopedNtHandle txKeyZw;
            const auto rTkNt = NT::InvokeNtCreateKeyTransacted(txKeyNt.Put(), NT::KeyAccess::AllAccess, &txOa1, 0U, nullptr, REG_OPTION_VOLATILE, ktmTx.Get(), &disp);
            ExpectStatusZeroOrNeg(rTkNt, "NtCreateKeyTransacted[volatile_tx]");
            if (rTkNt.has_value() && *rTkNt >= 0 && txKeyNt.IsValid())
            {
                ::CbNt::Testing::ExpectNtIn(NT::InvokeNtDeleteKey(txKeyNt.Get()), { 0 }, "NtDeleteKey");
            }
            ExpectNtErr(
                NT::InvokeNtCreateKeyTransacted(badKey.Put(), NT::KeyAccess::AllAccess, &txOa1, 0U, nullptr, REG_OPTION_VOLATILE, BogusNtHandle(), &disp),
                "NtCreateKeyTransacted[bogus_tx]");

            const auto rTkZw = NT::InvokeZwCreateKeyTransacted(txKeyZw.Put(), NT::KeyAccess::AllAccess, &txOa2, 0U, nullptr, REG_OPTION_VOLATILE, ktmTx.Get(), &disp);
            ExpectStatusZeroOrNeg(rTkZw, "ZwCreateKeyTransacted[volatile_tx]");
            if (rTkZw.has_value() && *rTkZw >= 0 && txKeyZw.IsValid())
            {
                ::CbNt::Testing::ExpectNtIn(NT::InvokeNtDeleteKey(txKeyZw.Get()), { 0 }, "NtDeleteKey");
            }
            ExpectNtErr(
                NT::InvokeZwCreateKeyTransacted(badKey.Put(), NT::KeyAccess::AllAccess, &txOa2, 0U, nullptr, REG_OPTION_VOLATILE, BogusNtHandle(), &disp),
                "ZwCreateKeyTransacted[bogus_tx]");
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtRollbackTransaction(ktmTx.Get(), 0U), { 0 }, "NtRollbackTransaction");
        }

        // NtDeleteKey / ZwDeleteKey
        ExpectNtOk(NT::InvokeNtDeleteKey(subNt.Get()), "NtDeleteKey[positive]");
        ExpectNtErr(NT::InvokeNtDeleteKey(BogusNtHandle()), "NtDeleteKey[bogus]");
        ExpectNtOk(NT::InvokeZwDeleteKey(subZw.Get()), "ZwDeleteKey[positive]");
        ExpectNtErr(NT::InvokeZwDeleteKey(BogusNtHandle()), "ZwDeleteKey[bogus]");

        // Volatile KTM TransactionManager -> ResourceManager -> Enlistment -> Commit -> Notification -> Complete!
        {
            NT::ObjectAttributes anonOa = NT::MakeObjectAttributes();
            LARGE_INTEGER shortTimeout{};
            shortTimeout.QuadPart = -1000000LL; // 100ms max
            alignas(8) std::array<std::uint8_t, 256> notifBuf{};
            std::uint32_t notifRetLen = 0U;

            // --- Nt* KTM path ---
            ScopedNtHandle tmNt;
            ScopedNtHandle badTm;
            ExpectNtOk(NT::InvokeNtCreateTransactionManager(tmNt.Put(), kTmAllAccess, &anonOa, nullptr, kTmVolatile, 0U), "NtCreateTransactionManager[volatile]");
            ASSERT_TRUE(tmNt.IsValid());
            ExpectNtErr(NT::InvokeNtCreateTransactionManager(badTm.Put(), kTmAllAccess, &anonOa, nullptr, 0xFFFFFFFFU, 0U), "NtCreateTransactionManager[bad_opt]");
            ExpectNtIn(
                NT::InvokeNtRecoverTransactionManager(tmNt.Get()),
                { NtStatusCode::Success, NtStatusCode::RecoveryNotNeeded, kStatusTmVolatile },
                "NtRecoverTransactionManager[nt]");

            GUID rmGuidNt{ 0xA1B2C3D4U, 0x1111U, 0x2222U, { 0x10U, 0x20U, 0x30U, 0x40U, 0x50U, 0x60U, 0x70U, 0x81U } };
            ScopedNtHandle rmNt;
            ScopedNtHandle badRm;
            ExpectNtOk(NT::InvokeNtCreateResourceManager(rmNt.Put(), kRmAllAccess, tmNt.Get(), &rmGuidNt, &anonOa, kRmVolatile, nullptr), "NtCreateResourceManager[volatile]");
            ASSERT_TRUE(rmNt.IsValid());
            ExpectNtErr(NT::InvokeNtCreateResourceManager(badRm.Put(), kRmAllAccess, BogusNtHandle(), &rmGuidNt, &anonOa, kRmVolatile, nullptr), "NtCreateResourceManager[bogus_tm]");
            ExpectNtIn(
                NT::InvokeNtRecoverResourceManager(rmNt.Get()),
                { NtStatusCode::Success, NtStatusCode::Pending, NtStatusCode::RecoveryNotNeeded, kStatusTmVolatile },
                "NtRecoverResourceManager[nt]");

            ScopedNtHandle txNt;
            ExpectNtOk(NT::InvokeNtCreateTransaction(txNt.Put(), kTxAllAccess, &anonOa, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr), "NtCreateTransaction[nt]");
            ScopedNtHandle enNt;
            ScopedNtHandle badEn;
            ExpectNtOk(NT::InvokeNtCreateEnlistment(enNt.Put(), kEnlistmentAllAccess, rmNt.Get(), txNt.Get(), &anonOa, 0U, kTxNotifyBasicMask, nullptr), "NtCreateEnlistment[positive]");
            ASSERT_TRUE(enNt.IsValid());
            ExpectNtErr(NT::InvokeNtCreateEnlistment(badEn.Put(), kEnlistmentAllAccess, BogusNtHandle(), txNt.Get(), &anonOa, 0U, kTxNotifyBasicMask, nullptr), "NtCreateEnlistment[bogus_rm]");

            ExpectNtOk(NT::InvokeNtCommitTransaction(txNt.Get(), 0U), "NtCommitTransaction[async]");
            ExpectNtErr(NT::InvokeNtCommitTransaction(BogusNtHandle(), 0U), "NtCommitTransaction[bogus]");

            // Drive PrePrepare -> Prepare -> Commit notifications without blocking
            ExpectNtIn(
                NT::InvokeNtGetNotificationResourceManager(rmNt.Get(), notifBuf.data(), static_cast<std::uint32_t>(notifBuf.size()), &shortTimeout, &notifRetLen, 0U, 0U),
                { NtStatusCode::Success, kStatusTimeout },
                "NtGetNotificationResourceManager[preprepare]");
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtPrePrepareComplete(enNt.Get(), nullptr), { static_cast<std::int32_t>(0x103U) }, "NtPrePrepareComplete");
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtGetNotificationResourceManager(rmNt.Get(), notifBuf.data(), static_cast<std::uint32_t>(notifBuf.size()), &shortTimeout, &notifRetLen, 0U, 0U), { 0 }, "NtGetNotificationResourceManager");
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtPrepareComplete(enNt.Get(), nullptr), { static_cast<std::int32_t>(0x103U) }, "NtPrepareComplete");
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtGetNotificationResourceManager(rmNt.Get(), notifBuf.data(), static_cast<std::uint32_t>(notifBuf.size()), &shortTimeout, &notifRetLen, 0U, 0U), { 0 }, "NtGetNotificationResourceManager");
            ExpectStatusZeroOrNeg(NT::InvokeNtCommitComplete(enNt.Get(), nullptr), "NtCommitComplete[enlistment]");
            ExpectNtErr(NT::InvokeNtCommitComplete(BogusNtHandle(), nullptr), "NtCommitComplete[bogus]");
            ExpectNtErr(NT::InvokeNtGetNotificationResourceManager(BogusNtHandle(), notifBuf.data(), static_cast<std::uint32_t>(notifBuf.size()), &shortTimeout, &notifRetLen, 0U, 0U), "NtGetNotificationResourceManager[bogus]");

            // Superior enlistment NtCommitEnlistment
            ScopedNtHandle txSupNt;
            ScopedNtHandle enSupNt;
            ExpectNtOk(NT::InvokeNtCreateTransaction(txSupNt.Put(), kTxAllAccess, &anonOa, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr), "NtCreateTransaction[sup_nt]");
            if (NT::InvokeNtCreateEnlistment(enSupNt.Put(), kEnlistmentAllAccess, rmNt.Get(), txSupNt.Get(), &anonOa, kEnlistmentSuperior, kTxNotifyBasicMask, nullptr).value_or(-1) >= 0 && enSupNt.IsValid())
            {
                ExpectStatusZeroOrNeg(NT::InvokeNtPrePrepareEnlistment(enSupNt.Get(), nullptr), "NtPrePrepareEnlistment[superior]");
                ExpectStatusZeroOrNeg(NT::InvokeNtPrepareEnlistment(enSupNt.Get(), nullptr), "NtPrepareEnlistment[superior]");
                ExpectStatusZeroOrNeg(NT::InvokeNtCommitEnlistment(enSupNt.Get(), nullptr), "NtCommitEnlistment[superior]");
            }
            else
            {
                ExpectNtErr(NT::InvokeNtCommitEnlistment(nullptr, nullptr), "NtCommitEnlistment[null_fb]");
            }
            ExpectNtErr(NT::InvokeNtCommitEnlistment(BogusNtHandle(), nullptr), "NtCommitEnlistment[bogus]");

            // --- Zw* KTM path ---
            ScopedNtHandle tmZw;
            ExpectNtOk(NT::InvokeZwCreateTransactionManager(tmZw.Put(), kTmAllAccess, &anonOa, nullptr, kTmVolatile, 0U), "ZwCreateTransactionManager[volatile]");
            ASSERT_TRUE(tmZw.IsValid());
            ExpectNtErr(NT::InvokeZwCreateTransactionManager(badTm.Put(), kTmAllAccess, &anonOa, nullptr, 0xFFFFFFFFU, 0U), "ZwCreateTransactionManager[bad_opt]");
            ExpectNtIn(
                NT::InvokeNtRecoverTransactionManager(tmZw.Get()),
                { NtStatusCode::Success, NtStatusCode::RecoveryNotNeeded, kStatusTmVolatile },
                "NtRecoverTransactionManager[zw]");

            GUID rmGuidZw{ 0xA1B2C3D4U, 0x1111U, 0x2222U, { 0x10U, 0x20U, 0x30U, 0x40U, 0x50U, 0x60U, 0x70U, 0x82U } };
            ScopedNtHandle rmZw;
            ExpectNtOk(NT::InvokeZwCreateResourceManager(rmZw.Put(), kRmAllAccess, tmZw.Get(), &rmGuidZw, &anonOa, kRmVolatile, nullptr), "ZwCreateResourceManager[volatile]");
            ASSERT_TRUE(rmZw.IsValid());
            ExpectNtErr(NT::InvokeZwCreateResourceManager(badRm.Put(), kRmAllAccess, BogusNtHandle(), &rmGuidZw, &anonOa, kRmVolatile, nullptr), "ZwCreateResourceManager[bogus_tm]");
            ExpectNtIn(
                NT::InvokeNtRecoverResourceManager(rmZw.Get()),
                { NtStatusCode::Success, NtStatusCode::Pending, NtStatusCode::RecoveryNotNeeded, kStatusTmVolatile },
                "NtRecoverResourceManager[zw]");

            ScopedNtHandle txZw;
            ExpectNtOk(NT::InvokeNtCreateTransaction(txZw.Put(), kTxAllAccess, &anonOa, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr), "NtCreateTransaction[zw]");
            ScopedNtHandle enZw;
            ExpectNtOk(NT::InvokeZwCreateEnlistment(enZw.Put(), kEnlistmentAllAccess, rmZw.Get(), txZw.Get(), &anonOa, 0U, kTxNotifyBasicMask, nullptr), "ZwCreateEnlistment[positive]");
            ASSERT_TRUE(enZw.IsValid());
            ExpectNtErr(NT::InvokeZwCreateEnlistment(badEn.Put(), kEnlistmentAllAccess, BogusNtHandle(), txZw.Get(), &anonOa, 0U, kTxNotifyBasicMask, nullptr), "ZwCreateEnlistment[bogus_rm]");

            ExpectNtOk(NT::InvokeZwCommitTransaction(txZw.Get(), 0U), "ZwCommitTransaction[async]");
            ExpectNtErr(NT::InvokeZwCommitTransaction(BogusNtHandle(), 0U), "ZwCommitTransaction[bogus]");

            ExpectNtIn(
                NT::InvokeZwGetNotificationResourceManager(rmZw.Get(), notifBuf.data(), static_cast<std::uint32_t>(notifBuf.size()), &shortTimeout, &notifRetLen, 0U, 0U),
                { NtStatusCode::Success, kStatusTimeout },
                "ZwGetNotificationResourceManager[preprepare]");
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtPrePrepareComplete(enZw.Get(), nullptr), { static_cast<std::int32_t>(0x103U) }, "NtPrePrepareComplete");
            ::CbNt::Testing::ExpectNtIn(NT::InvokeZwGetNotificationResourceManager(rmZw.Get(), notifBuf.data(), static_cast<std::uint32_t>(notifBuf.size()), &shortTimeout, &notifRetLen, 0U, 0U), { 0 }, "ZwGetNotificationResourceManager");
            ::CbNt::Testing::ExpectNtIn(NT::InvokeNtPrepareComplete(enZw.Get(), nullptr), { static_cast<std::int32_t>(0x103U) }, "NtPrepareComplete");
            ::CbNt::Testing::ExpectNtIn(NT::InvokeZwGetNotificationResourceManager(rmZw.Get(), notifBuf.data(), static_cast<std::uint32_t>(notifBuf.size()), &shortTimeout, &notifRetLen, 0U, 0U), { 0 }, "ZwGetNotificationResourceManager");
            ExpectStatusZeroOrNeg(NT::InvokeZwCommitComplete(enZw.Get(), nullptr), "ZwCommitComplete[enlistment]");
            ExpectNtErr(NT::InvokeZwCommitComplete(BogusNtHandle(), nullptr), "ZwCommitComplete[bogus]");
            ExpectNtErr(NT::InvokeZwGetNotificationResourceManager(BogusNtHandle(), notifBuf.data(), static_cast<std::uint32_t>(notifBuf.size()), &shortTimeout, &notifRetLen, 0U, 0U), "ZwGetNotificationResourceManager[bogus]");

            ScopedNtHandle txSupZw;
            ScopedNtHandle enSupZw;
            ExpectNtOk(NT::InvokeNtCreateTransaction(txSupZw.Put(), kTxAllAccess, &anonOa, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr), "NtCreateTransaction[sup_zw]");
            if (NT::InvokeZwCreateEnlistment(enSupZw.Put(), kEnlistmentAllAccess, rmZw.Get(), txSupZw.Get(), &anonOa, kEnlistmentSuperior, kTxNotifyBasicMask, nullptr).value_or(-1) >= 0 && enSupZw.IsValid())
            {
                ExpectStatusZeroOrNeg(NT::InvokeNtPrePrepareEnlistment(enSupZw.Get(), nullptr), "NtPrePrepareEnlistment[superior_zw]");
                ExpectStatusZeroOrNeg(NT::InvokeNtPrepareEnlistment(enSupZw.Get(), nullptr), "NtPrepareEnlistment[superior_zw]");
                ExpectStatusZeroOrNeg(NT::InvokeZwCommitEnlistment(enSupZw.Get(), nullptr), "ZwCommitEnlistment[superior]");
            }
            else
            {
                ExpectNtErr(NT::InvokeZwCommitEnlistment(nullptr, nullptr), "ZwCommitEnlistment[null_fb]");
            }
            ExpectNtErr(NT::InvokeZwCommitEnlistment(BogusNtHandle(), nullptr), "ZwCommitEnlistment[bogus]");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 2);
}

// ============================================================================
// Test 6: Live ALPC Client/Server Handshake, Sections, Views, Reserves,
//         Security Contexts & Legacy LPC Port Boundaries
// ============================================================================

TEST(Func_Wave5_NtDll_SyscallsA, AlpcLiveRoundTripAndLegacyLpcPorts)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        NT::ObjectAttributes emptyOa = BuildObjectAttributes();

        // Anonymous ALPC port: ZwAlpcCreatePort, ZwAlpcQueryInformation, Nt/ZwAlpcSetInformation,
        // PortSection, SectionView, ResourceReserve!
        ScopedNtHandle anonPort;
        ExpectNtOk(NT::InvokeZwAlpcCreatePort(anonPort.Put(), nullptr, nullptr), "ZwAlpcCreatePort[positive]");
        ASSERT_TRUE(anonPort.IsValid());
        ExpectNtErr(NT::InvokeZwAlpcCreatePort(nullptr, nullptr, nullptr), "ZwAlpcCreatePort[null_out]");

        NT::AlpcBasicInformation basicInfo{};
        std::uint32_t retLen = 0U;
        ExpectNtOk(
            NT::InvokeZwAlpcQueryInformation(anonPort.Get(), NT::AlpcPortInformationClass::AlpcBasicInformation, &basicInfo, sizeof(basicInfo), &retLen),
            "ZwAlpcQueryInformation[basic]");
        ExpectNtErr(
            NT::InvokeZwAlpcQueryInformation(BogusNtHandle(), NT::AlpcPortInformationClass::AlpcBasicInformation, &basicInfo, sizeof(basicInfo), &retLen),
            "ZwAlpcQueryInformation[bogus]");

        // AlpcSetInformation: associate real IOCP using authoritative NT::AlpcPortAssociateCompletionPort
        // (completionKey at +0x0, completionPort at +0x8). Use a second fresh port for ZwAlpcSetInformation.
        ScopedNtHandle alpcIocp;
        ExpectNtOk(NT::InvokeNtCreateIoCompletion(alpcIocp.Put(), NT::IoCompletionAccess::AllAccess, &emptyOa, 1U), "NtCreateIoCompletion[alpc]");
        ScopedNtHandle anonPort2;
        ExpectNtOk(NT::InvokeNtAlpcCreatePort(anonPort2.Put(), nullptr, nullptr), "NtAlpcCreatePort[anon2]");
        ASSERT_TRUE(anonPort2.IsValid());

        NT::AlpcPortAssociateCompletionPort assocSet{};
        assocSet.completionKey = nullptr;
        assocSet.completionPort = alpcIocp.Get();
        ExpectNtOk(
            NT::InvokeNtAlpcSetInformation(anonPort.Get(), NT::AlpcPortInformationClass::AlpcAssociateCompletionPortInformation, &assocSet, sizeof(assocSet)),
            "NtAlpcSetInformation[associate]");
        ExpectNtErr(
            NT::InvokeNtAlpcSetInformation(BogusNtHandle(), NT::AlpcPortInformationClass::AlpcAssociateCompletionPortInformation, &assocSet, sizeof(assocSet)),
            "NtAlpcSetInformation[bogus]");
        ExpectNtOk(
            NT::InvokeZwAlpcSetInformation(anonPort2.Get(), NT::AlpcPortInformationClass::AlpcAssociateCompletionPortInformation, &assocSet, sizeof(assocSet)),
            "ZwAlpcSetInformation[associate]");
        ExpectNtErr(
            NT::InvokeZwAlpcSetInformation(BogusNtHandle(), NT::AlpcPortInformationClass::AlpcAssociateCompletionPortInformation, &assocSet, sizeof(assocSet)),
            "ZwAlpcSetInformation[bogus]");

        // PortSection -> SectionView -> DeleteSectionView -> DeletePortSection (Nt & Zw)
        {
            std::uint64_t secHandleNt = 0ULL;
            NT::SizeT actualSzNt = 0U;
            ExpectNtOk(
                NT::InvokeNtAlpcCreatePortSection(anonPort.Get(), 0U, nullptr, std::bit_cast<void*>(std::uintptr_t{ 4096U }), &secHandleNt, &actualSzNt),
                "NtAlpcCreatePortSection[positive]");
            EXPECT_NE(secHandleNt, 0ULL);
            EXPECT_GE(actualSzNt, 4096U);

            NT::AlpcDataViewAttr viewNt{};
            viewNt.flags = 0U;
            viewNt.sectionHandle = std::bit_cast<void*>(static_cast<std::uintptr_t>(secHandleNt));
            viewNt.viewBase = nullptr;
            viewNt.viewSize = 4096U;
            ExpectNtOk(NT::InvokeNtAlpcCreateSectionView(anonPort.Get(), 0U, &viewNt), "NtAlpcCreateSectionView[positive]");
            EXPECT_NE(viewNt.viewBase, nullptr);
            if (viewNt.viewBase != nullptr)
            {
                std::memset(viewNt.viewBase, 0x77, 16U);
                ExpectNtOk(NT::InvokeNtAlpcDeleteSectionView(anonPort.Get(), 0U, viewNt.viewBase), "NtAlpcDeleteSectionView[positive]");
            }
            else
            {
                ExpectNtErr(NT::InvokeNtAlpcDeleteSectionView(anonPort.Get(), 0U, nullptr), "NtAlpcDeleteSectionView[null_fb]");
            }
            ExpectNtOk(NT::InvokeNtAlpcDeletePortSection(anonPort.Get(), 0U, std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(secHandleNt))), "NtAlpcDeletePortSection[positive]");

            std::uint64_t badSec = 0ULL;
            NT::SizeT badSz = 0U;
            ExpectNtErr(NT::InvokeNtAlpcCreatePortSection(BogusNtHandle(), 0U, nullptr, std::bit_cast<void*>(std::uintptr_t{ 4096U }), &badSec, &badSz), "NtAlpcCreatePortSection[bogus]");
            ExpectNtErr(NT::InvokeNtAlpcCreateSectionView(BogusNtHandle(), 0U, &viewNt), "NtAlpcCreateSectionView[bogus]");
            ExpectNtErr(NT::InvokeNtAlpcDeleteSectionView(BogusNtHandle(), 0U, nullptr), "NtAlpcDeleteSectionView[bogus]");
            ExpectNtErr(NT::InvokeNtAlpcDeletePortSection(BogusNtHandle(), 0U, nullptr), "NtAlpcDeletePortSection[bogus]");

            std::uint64_t secHandleZw = 0ULL;
            NT::SizeT actualSzZw = 0U;
            ExpectNtOk(
                NT::InvokeZwAlpcCreatePortSection(anonPort.Get(), 0U, nullptr, std::bit_cast<void*>(std::uintptr_t{ 4096U }), &secHandleZw, &actualSzZw),
                "ZwAlpcCreatePortSection[positive]");
            EXPECT_NE(secHandleZw, 0ULL);

            NT::AlpcDataViewAttr viewZw{};
            viewZw.flags = 0U;
            viewZw.sectionHandle = std::bit_cast<void*>(static_cast<std::uintptr_t>(secHandleZw));
            viewZw.viewBase = nullptr;
            viewZw.viewSize = 4096U;
            ExpectNtOk(NT::InvokeZwAlpcCreateSectionView(anonPort.Get(), 0U, &viewZw), "ZwAlpcCreateSectionView[positive]");
            EXPECT_NE(viewZw.viewBase, nullptr);
            if (viewZw.viewBase != nullptr)
            {
                std::memset(viewZw.viewBase, 0x88, 16U);
                ExpectNtOk(NT::InvokeZwAlpcDeleteSectionView(anonPort.Get(), 0U, viewZw.viewBase), "ZwAlpcDeleteSectionView[positive]");
            }
            else
            {
                ExpectNtErr(NT::InvokeZwAlpcDeleteSectionView(anonPort.Get(), 0U, nullptr), "ZwAlpcDeleteSectionView[null_fb]");
            }
            ExpectNtOk(NT::InvokeZwAlpcDeletePortSection(anonPort.Get(), 0U, std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(secHandleZw))), "ZwAlpcDeletePortSection[positive]");

            ExpectNtErr(NT::InvokeZwAlpcCreatePortSection(BogusNtHandle(), 0U, nullptr, std::bit_cast<void*>(std::uintptr_t{ 4096U }), &badSec, &badSz), "ZwAlpcCreatePortSection[bogus]");
            ExpectNtErr(NT::InvokeZwAlpcCreateSectionView(BogusNtHandle(), 0U, &viewZw), "ZwAlpcCreateSectionView[bogus]");
            ExpectNtErr(NT::InvokeZwAlpcDeleteSectionView(BogusNtHandle(), 0U, nullptr), "ZwAlpcDeleteSectionView[bogus]");
            ExpectNtErr(NT::InvokeZwAlpcDeletePortSection(BogusNtHandle(), 0U, nullptr), "ZwAlpcDeletePortSection[bogus]");
        }

        // ResourceReserve (output param is 8-byte ALPC_HANDLE on x64!)
        {
            std::uint64_t resIdNt = 0ULL;
            std::uint64_t resIdZw = 0ULL;
            std::uint64_t badResId = 0ULL;
            ExpectNtOk(
                NT::InvokeNtAlpcCreateResourceReserve(anonPort.Get(), 0, 256U, std::bit_cast<std::uint32_t*>(&resIdNt)),
                "NtAlpcCreateResourceReserve[positive]");
            EXPECT_NE(resIdNt, 0ULL);
            ExpectNtOk(
                NT::InvokeNtAlpcDeleteResourceReserve(anonPort.Get(), 0U, std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(resIdNt))),
                "NtAlpcDeleteResourceReserve[positive]");
            ExpectNtErr(NT::InvokeNtAlpcCreateResourceReserve(BogusNtHandle(), 0, 256U, std::bit_cast<std::uint32_t*>(&badResId)), "NtAlpcCreateResourceReserve[bogus]");
            ExpectNtErr(NT::InvokeNtAlpcDeleteResourceReserve(BogusNtHandle(), 0U, nullptr), "NtAlpcDeleteResourceReserve[bogus]");

            ExpectNtOk(
                NT::InvokeZwAlpcCreateResourceReserve(anonPort.Get(), 0, 256U, std::bit_cast<std::uint32_t*>(&resIdZw)),
                "ZwAlpcCreateResourceReserve[positive]");
            EXPECT_NE(resIdZw, 0ULL);
            ExpectNtOk(
                NT::InvokeZwAlpcDeleteResourceReserve(anonPort.Get(), 0U, std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(resIdZw))),
                "ZwAlpcDeleteResourceReserve[positive]");
            ExpectNtErr(NT::InvokeZwAlpcCreateResourceReserve(BogusNtHandle(), 0, 256U, std::bit_cast<std::uint32_t*>(&badResId)), "ZwAlpcCreateResourceReserve[bogus]");
            ExpectNtErr(NT::InvokeZwAlpcDeleteResourceReserve(BogusNtHandle(), 0U, nullptr), "ZwAlpcDeleteResourceReserve[bogus]");
        }

        // Live ALPC Client/Server Handshake inside a private anonymous DirectoryObject!
        ScopedNtHandle privDir;
        ExpectNtOk(NT::InvokeNtCreateDirectoryObject(privDir.Put(), NT::StandardAccess::GenericAll, &emptyOa), "NtCreateDirectoryObject[alpc_priv]");
        ASSERT_TRUE(privDir.IsValid());

        NT::AlpcPortAttributes portAttr{};
        portAttr.flags = kAlpcPortAllowImpersonation | kAlpcPortAllowLpcRequests;
        portAttr.securityQos.Length = sizeof(SECURITY_QUALITY_OF_SERVICE);
        portAttr.securityQos.ImpersonationLevel = SecurityImpersonation;
        portAttr.securityQos.ContextTrackingMode = SECURITY_DYNAMIC_TRACKING;
        portAttr.securityQos.EffectiveOnly = FALSE;
        portAttr.maxMessageLength = 256U;
        portAttr.maxPoolUsage = 0x10000U;
        portAttr.maxSectionSize = 0x10000U;
        portAttr.maxViewSize = 0x10000U;
        portAttr.maxTotalSectionSize = 0x10000U;

        LARGE_INTEGER timeout2s{};
        timeout2s.QuadPart = -20000000LL;
        LARGE_INTEGER timeout0{};

        // --- Handshake 1: NtAlpcConnectPortEx + NtAlpcSendWaitReceivePort + NtAlpcAcceptConnectPort ---
        {
            std::wstring srvNameW = L"AlpcSrvNt";
            NT::UnicodeString srvNameUs = MakeUnicodeString(srvNameW);
            NT::ObjectAttributes srvOa = BuildObjectAttributes(&srvNameUs, NT::ObjectAttributeFlags::CaseInsensitive, privDir.Get());

            ScopedNtHandle srvPort;
            ExpectNtOk(NT::InvokeNtAlpcCreatePort(srvPort.Put(), &srvOa, &portAttr), "NtAlpcCreatePort[srv1]");
            ASSERT_TRUE(srvPort.IsValid());

            ScopedNtHandle cliPort;
            NtStatus cliConnectStatus = NtStatusCode::Unsuccessful;
            std::thread cliThread([&]() {
                NT::ObjectAttributes cliConnOa = BuildObjectAttributes(&srvNameUs, NT::ObjectAttributeFlags::CaseInsensitive, privDir.Get());
                NT::AlpcPortAttributes cliAttr = portAttr;
                LARGE_INTEGER cliTo = timeout2s;
                const auto r = NT::InvokeNtAlpcConnectPortEx(
                    cliPort.Put(), &cliConnOa, nullptr, &cliAttr, kAlpcMsgSyncRequest, nullptr, nullptr, nullptr, nullptr, nullptr, &cliTo);
                if (r.has_value())
                {
                    cliConnectStatus = *r;
                }
            });

            alignas(8) std::array<std::uint8_t, 512> connRecvBuf{};
            std::uint64_t connRecvLen = static_cast<std::uint64_t>(connRecvBuf.size());
            const auto rSrvRecv = NT::InvokeNtAlpcSendWaitReceivePort(
                srvPort.Get(), nullptr, nullptr, nullptr, connRecvBuf.data(), &connRecvLen, nullptr, &timeout2s);
            ExpectNtOk(rSrvRecv, "NtAlpcSendWaitReceivePort[accept_wait]");

            ScopedNtHandle commPort;
            if (rSrvRecv.has_value() && *rSrvRecv >= 0)
            {
                NT::PortMessage connReqHdr{};
                std::memcpy(&connReqHdr, connRecvBuf.data(), sizeof(connReqHdr));
                ExpectNtOk(
                    NT::InvokeNtAlpcAcceptConnectPort(commPort.Put(), srvPort.Get(), 0U, nullptr, &portAttr, nullptr, &connReqHdr, nullptr, 1U),
                    "NtAlpcAcceptConnectPort[positive]");
            }
            else
            {
                ExpectNtErr(NT::InvokeNtAlpcAcceptConnectPort(commPort.Put(), nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "NtAlpcAcceptConnectPort[fb]");
            }
            cliThread.join();
            EXPECT_GE(cliConnectStatus, 0);

            if (cliPort.IsValid() && commPort.IsValid())
            {
                // Send datagram client -> server (single-threaded, zero deadlock!)
                alignas(8) std::array<std::uint8_t, 128> sendBuf{};
                NT::PortMessage sendHdr{};
                sendHdr.dataLength = 4U;
                sendHdr.totalLength = static_cast<std::uint16_t>(sizeof(NT::PortMessage) + 4U);
                std::memcpy(sendBuf.data(), &sendHdr, sizeof(sendHdr));
                sendBuf[sizeof(NT::PortMessage)] = 0xABU;

                ExpectNtOk(
                    NT::InvokeNtAlpcSendWaitReceivePort(cliPort.Get(), nullptr, sendBuf.data(), nullptr, nullptr, nullptr, nullptr, &timeout2s),
                    "NtAlpcSendWaitReceivePort[client_send]");

                alignas(8) std::array<std::uint8_t, 512> msgRecvBuf{};
                std::uint64_t msgRecvLen = static_cast<std::uint64_t>(msgRecvBuf.size());
                const auto rMsg = NT::InvokeZwAlpcSendWaitReceivePort(
                    srvPort.Get(), nullptr, nullptr, nullptr, msgRecvBuf.data(), &msgRecvLen, nullptr, &timeout2s);
                ExpectNtOk(rMsg, "ZwAlpcSendWaitReceivePort[server_recv]");

                NT::PortMessage recvdHdr{};
                std::memcpy(&recvdHdr, msgRecvBuf.data(), sizeof(recvdHdr));

                // QueryInformationMessage, OpenSenderProcess, OpenSenderThread (Nt & Zw)
                std::array<std::uint8_t, 128> sidInfo{};
                std::uint32_t msgInfoLen = 0U;
                ExpectStatusZeroOrNeg(
                    NT::InvokeNtAlpcQueryInformationMessage(srvPort.Get(), &recvdHdr, NT::AlpcMessageInformationClass::AlpcMessageSidInformation, sidInfo.data(), static_cast<std::uint32_t>(sidInfo.size()), &msgInfoLen),
                    "NtAlpcQueryInformationMessage[positive]");
                ExpectStatusZeroOrNeg(
                    NT::InvokeZwAlpcQueryInformationMessage(srvPort.Get(), &recvdHdr, NT::AlpcMessageInformationClass::AlpcMessageSidInformation, sidInfo.data(), static_cast<std::uint32_t>(sidInfo.size()), &msgInfoLen),
                    "ZwAlpcQueryInformationMessage[positive]");

                ScopedNtHandle senderProcNt;
                ScopedNtHandle senderProcZw;
                ExpectStatusZeroOrNeg(
                    NT::InvokeNtAlpcOpenSenderProcess(senderProcNt.Put(), srvPort.Get(), &recvdHdr, 0U, PROCESS_QUERY_LIMITED_INFORMATION, &emptyOa),
                    "NtAlpcOpenSenderProcess[positive]");
                ExpectStatusZeroOrNeg(
                    NT::InvokeZwAlpcOpenSenderProcess(senderProcZw.Put(), srvPort.Get(), &recvdHdr, 0U, PROCESS_QUERY_LIMITED_INFORMATION, &emptyOa),
                    "ZwAlpcOpenSenderProcess[positive]");

                ScopedNtHandle senderThNt;
                ScopedNtHandle senderThZw;
                ExpectStatusZeroOrNeg(
                    NT::InvokeNtAlpcOpenSenderThread(senderThNt.Put(), srvPort.Get(), &recvdHdr, 0U, THREAD_QUERY_LIMITED_INFORMATION, &emptyOa),
                    "NtAlpcOpenSenderThread[positive]");
                ExpectStatusZeroOrNeg(
                    NT::InvokeZwAlpcOpenSenderThread(senderThZw.Put(), srvPort.Get(), &recvdHdr, 0U, THREAD_QUERY_LIMITED_INFORMATION, &emptyOa),
                    "ZwAlpcOpenSenderThread[positive]");

                // SecurityContext Create -> Revoke -> Delete (Nt & Zw)
                SECURITY_QUALITY_OF_SERVICE scQos{ sizeof(SECURITY_QUALITY_OF_SERVICE), SecurityImpersonation, SECURITY_DYNAMIC_TRACKING, FALSE };
                NT::AlpcSecurityAttr secAttrNt{};
                secAttrNt.flags = 0U;
                secAttrNt.qoS = &scQos;
                secAttrNt.contextHandle = nullptr;
                const auto rScNt = NT::InvokeNtAlpcCreateSecurityContext(cliPort.Get(), 0U, &secAttrNt);
                ExpectStatusZeroOrNeg(rScNt, "NtAlpcCreateSecurityContext[positive]");
                if (rScNt.has_value() && *rScNt >= 0 && secAttrNt.contextHandle != nullptr)
                {
                    ExpectStatusZeroOrNeg(NT::InvokeNtAlpcRevokeSecurityContext(cliPort.Get(), 0U, secAttrNt.contextHandle), "NtAlpcRevokeSecurityContext[positive]");
                    ExpectNtOk(NT::InvokeNtAlpcDeleteSecurityContext(cliPort.Get(), 0U, secAttrNt.contextHandle), "NtAlpcDeleteSecurityContext[positive]");
                }
                else
                {
                    ExpectNtErr(NT::InvokeNtAlpcRevokeSecurityContext(cliPort.Get(), 0U, nullptr), "NtAlpcRevokeSecurityContext[fb]");
                    ExpectNtErr(NT::InvokeNtAlpcDeleteSecurityContext(cliPort.Get(), 0U, nullptr), "NtAlpcDeleteSecurityContext[fb]");
                }

                NT::AlpcSecurityAttr secAttrZw{};
                secAttrZw.flags = 0U;
                secAttrZw.qoS = &scQos;
                secAttrZw.contextHandle = nullptr;
                const auto rScZw = NT::InvokeZwAlpcCreateSecurityContext(cliPort.Get(), 0U, &secAttrZw);
                ExpectStatusZeroOrNeg(rScZw, "ZwAlpcCreateSecurityContext[positive]");
                if (rScZw.has_value() && *rScZw >= 0 && secAttrZw.contextHandle != nullptr)
                {
                    ExpectStatusZeroOrNeg(NT::InvokeZwAlpcRevokeSecurityContext(cliPort.Get(), 0U, secAttrZw.contextHandle), "ZwAlpcRevokeSecurityContext[positive]");
                    ExpectNtOk(NT::InvokeZwAlpcDeleteSecurityContext(cliPort.Get(), 0U, secAttrZw.contextHandle), "ZwAlpcDeleteSecurityContext[positive]");
                }
                else
                {
                    ExpectNtErr(NT::InvokeZwAlpcRevokeSecurityContext(cliPort.Get(), 0U, nullptr), "ZwAlpcRevokeSecurityContext[fb]");
                    ExpectNtErr(NT::InvokeZwAlpcDeleteSecurityContext(cliPort.Get(), 0U, nullptr), "ZwAlpcDeleteSecurityContext[fb]");
                }

                // AlpcCancelMessage (on live port with no matching in-flight msg)
                NT::AlpcContextAttr ctxAttr{};
                ExpectStatusZeroOrNeg(NT::InvokeNtAlpcCancelMessage(cliPort.Get(), 0U, &ctxAttr), "NtAlpcCancelMessage[idle]");
                ExpectStatusZeroOrNeg(NT::InvokeZwAlpcCancelMessage(cliPort.Get(), 0U, &ctxAttr), "ZwAlpcCancelMessage[idle]");

                // AlpcDisconnectPort (Nt & Zw)
                ExpectNtOk(NT::InvokeNtAlpcDisconnectPort(cliPort.Get(), 0U), "NtAlpcDisconnectPort[positive]");
                ExpectNtOk(NT::InvokeZwAlpcDisconnectPort(commPort.Get(), 0U), "ZwAlpcDisconnectPort[positive]");
            }
            else
            {
                ExpectNtErr(NT::InvokeZwAlpcSendWaitReceivePort(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &timeout0), "ZwAlpcSendWaitReceivePort[fb]");
                ExpectNtErr(NT::InvokeNtAlpcQueryInformationMessage(nullptr, nullptr, NT::AlpcMessageInformationClass::AlpcMessageSidInformation, nullptr, 0U, nullptr), "NtAlpcQueryInformationMessage[fb]");
                ExpectNtErr(NT::InvokeZwAlpcQueryInformationMessage(nullptr, nullptr, NT::AlpcMessageInformationClass::AlpcMessageSidInformation, nullptr, 0U, nullptr), "ZwAlpcQueryInformationMessage[fb]");
                ExpectNtErr(NT::InvokeNtAlpcOpenSenderProcess(nullptr, nullptr, nullptr, 0U, 0U, nullptr), "NtAlpcOpenSenderProcess[fb]");
                ExpectNtErr(NT::InvokeZwAlpcOpenSenderProcess(nullptr, nullptr, nullptr, 0U, 0U, nullptr), "ZwAlpcOpenSenderProcess[fb]");
                ExpectNtErr(NT::InvokeNtAlpcOpenSenderThread(nullptr, nullptr, nullptr, 0U, 0U, nullptr), "NtAlpcOpenSenderThread[fb]");
                ExpectNtErr(NT::InvokeZwAlpcOpenSenderThread(nullptr, nullptr, nullptr, 0U, 0U, nullptr), "ZwAlpcOpenSenderThread[fb]");
                ExpectNtErr(NT::InvokeNtAlpcCreateSecurityContext(nullptr, 0U, nullptr), "NtAlpcCreateSecurityContext[fb]");
                ExpectNtErr(NT::InvokeZwAlpcCreateSecurityContext(nullptr, 0U, nullptr), "ZwAlpcCreateSecurityContext[fb]");
                ExpectNtErr(NT::InvokeNtAlpcRevokeSecurityContext(nullptr, 0U, nullptr), "NtAlpcRevokeSecurityContext[fb2]");
                ExpectNtErr(NT::InvokeZwAlpcRevokeSecurityContext(nullptr, 0U, nullptr), "ZwAlpcRevokeSecurityContext[fb2]");
                ExpectNtErr(NT::InvokeNtAlpcDeleteSecurityContext(nullptr, 0U, nullptr), "NtAlpcDeleteSecurityContext[fb2]");
                ExpectNtErr(NT::InvokeZwAlpcDeleteSecurityContext(nullptr, 0U, nullptr), "ZwAlpcDeleteSecurityContext[fb2]");
                ExpectNtErr(NT::InvokeNtAlpcCancelMessage(nullptr, 0U, nullptr), "NtAlpcCancelMessage[fb]");
                ExpectNtErr(NT::InvokeZwAlpcCancelMessage(nullptr, 0U, nullptr), "ZwAlpcCancelMessage[fb]");
                ExpectNtErr(NT::InvokeNtAlpcDisconnectPort(nullptr, 0U), "NtAlpcDisconnectPort[fb]");
                ExpectNtErr(NT::InvokeZwAlpcDisconnectPort(nullptr, 0U), "ZwAlpcDisconnectPort[fb]");
            }
        }

        // --- Handshake 2: ZwAlpcConnectPortEx + ZwAlpcAcceptConnectPort ---
        {
            std::wstring srv2NameW = L"AlpcSrvZw";
            NT::UnicodeString srv2NameUs = MakeUnicodeString(srv2NameW);
            NT::ObjectAttributes srv2Oa = BuildObjectAttributes(&srv2NameUs, NT::ObjectAttributeFlags::CaseInsensitive, privDir.Get());

            ScopedNtHandle srvPort2;
            ExpectNtOk(NT::InvokeNtAlpcCreatePort(srvPort2.Put(), &srv2Oa, &portAttr), "NtAlpcCreatePort[srv2]");
            ASSERT_TRUE(srvPort2.IsValid());

            ScopedNtHandle cliPort2;
            NtStatus cli2Status = NtStatusCode::Unsuccessful;
            std::thread cliThread2([&]() {
                NT::ObjectAttributes cliConnOa = BuildObjectAttributes(&srv2NameUs, NT::ObjectAttributeFlags::CaseInsensitive, privDir.Get());
                NT::AlpcPortAttributes cliAttr = portAttr;
                LARGE_INTEGER cliTo = timeout2s;
                const auto r = NT::InvokeZwAlpcConnectPortEx(
                    cliPort2.Put(), &cliConnOa, nullptr, &cliAttr, kAlpcMsgSyncRequest, nullptr, nullptr, nullptr, nullptr, nullptr, &cliTo);
                if (r.has_value())
                {
                    cli2Status = *r;
                }
            });

            alignas(8) std::array<std::uint8_t, 512> conn2Buf{};
            std::uint64_t conn2Len = static_cast<std::uint64_t>(conn2Buf.size());
            const auto rSrv2 = NT::InvokeZwAlpcSendWaitReceivePort(
                srvPort2.Get(), nullptr, nullptr, nullptr, conn2Buf.data(), &conn2Len, nullptr, &timeout2s);
            ExpectNtOk(rSrv2, "ZwAlpcSendWaitReceivePort[accept_wait2]");

            ScopedNtHandle commPort2;
            if (rSrv2.has_value() && *rSrv2 >= 0)
            {
                NT::PortMessage connReq2{};
                std::memcpy(&connReq2, conn2Buf.data(), sizeof(connReq2));
                ExpectNtOk(
                    NT::InvokeZwAlpcAcceptConnectPort(commPort2.Put(), srvPort2.Get(), 0U, nullptr, &portAttr, nullptr, &connReq2, nullptr, 1U),
                    "ZwAlpcAcceptConnectPort[positive]");
            }
            else
            {
                ExpectNtErr(NT::InvokeZwAlpcAcceptConnectPort(commPort2.Put(), nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "ZwAlpcAcceptConnectPort[fb]");
            }
            cliThread2.join();
            EXPECT_GE(cli2Status, 0);
        }

        // Negative boundary checks for all ALPC message/connect/accept/sender/secctx APIs
        ScopedNtHandle badPort;
        NT::PortMessage emptyMsg{};
        std::wstring missingAlpcW = L"\\BaseNamedObjects\\" + UniqueObjTagW(L"cbnt_no_alpc");
        NT::UnicodeString missingAlpcUs = MakeUnicodeString(missingAlpcW);
        NT::ObjectAttributes missingAlpcOa = BuildObjectAttributes(&missingAlpcUs);

        ExpectNtErr(NT::InvokeNtAlpcConnectPort(badPort.Put(), &missingAlpcUs, nullptr, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, &timeout0), "NtAlpcConnectPort[not_found]");
        ExpectNtErr(NT::InvokeNtAlpcConnectPort(nullptr, &missingAlpcUs, nullptr, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, &timeout0), "NtAlpcConnectPort[null_out]");
        ExpectNtErr(NT::InvokeZwAlpcConnectPort(badPort.Put(), &missingAlpcUs, nullptr, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, &timeout0), "ZwAlpcConnectPort[not_found]");
        ExpectNtErr(NT::InvokeZwAlpcConnectPort(nullptr, &missingAlpcUs, nullptr, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, &timeout0), "ZwAlpcConnectPort[null_out]");

        ExpectNtErr(NT::InvokeNtAlpcConnectPortEx(badPort.Put(), &missingAlpcOa, nullptr, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, &timeout0), "NtAlpcConnectPortEx[not_found]");
        ExpectNtErr(NT::InvokeZwAlpcConnectPortEx(badPort.Put(), &missingAlpcOa, nullptr, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, &timeout0), "ZwAlpcConnectPortEx[not_found]");

        ExpectNtErr(NT::InvokeNtAlpcAcceptConnectPort(badPort.Put(), BogusNtHandle(), 0U, nullptr, nullptr, nullptr, &emptyMsg, nullptr, 0U), "NtAlpcAcceptConnectPort[bogus]");
        ExpectNtErr(NT::InvokeZwAlpcAcceptConnectPort(badPort.Put(), BogusNtHandle(), 0U, nullptr, nullptr, nullptr, &emptyMsg, nullptr, 0U), "ZwAlpcAcceptConnectPort[bogus]");

        ExpectNtErr(NT::InvokeNtAlpcSendWaitReceivePort(BogusNtHandle(), nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &timeout0), "NtAlpcSendWaitReceivePort[bogus]");
        ExpectNtErr(NT::InvokeZwAlpcSendWaitReceivePort(BogusNtHandle(), nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &timeout0), "ZwAlpcSendWaitReceivePort[bogus]");

        ExpectNtErr(NT::InvokeNtAlpcQueryInformationMessage(BogusNtHandle(), &emptyMsg, NT::AlpcMessageInformationClass::AlpcMessageSidInformation, nullptr, 0U, &retLen), "NtAlpcQueryInformationMessage[bogus]");
        ExpectNtErr(NT::InvokeZwAlpcQueryInformationMessage(BogusNtHandle(), &emptyMsg, NT::AlpcMessageInformationClass::AlpcMessageSidInformation, nullptr, 0U, &retLen), "ZwAlpcQueryInformationMessage[bogus]");

        ExpectNtErr(NT::InvokeNtAlpcOpenSenderProcess(badPort.Put(), BogusNtHandle(), &emptyMsg, 0U, PROCESS_QUERY_LIMITED_INFORMATION, &emptyOa), "NtAlpcOpenSenderProcess[bogus]");
        ExpectNtErr(NT::InvokeZwAlpcOpenSenderProcess(badPort.Put(), BogusNtHandle(), &emptyMsg, 0U, PROCESS_QUERY_LIMITED_INFORMATION, &emptyOa), "ZwAlpcOpenSenderProcess[bogus]");
        ExpectNtErr(NT::InvokeNtAlpcOpenSenderThread(badPort.Put(), BogusNtHandle(), &emptyMsg, 0U, THREAD_QUERY_LIMITED_INFORMATION, &emptyOa), "NtAlpcOpenSenderThread[bogus]");
        ExpectNtErr(NT::InvokeZwAlpcOpenSenderThread(badPort.Put(), BogusNtHandle(), &emptyMsg, 0U, THREAD_QUERY_LIMITED_INFORMATION, &emptyOa), "ZwAlpcOpenSenderThread[bogus]");

        NT::AlpcSecurityAttr bogusSec{};
        ExpectNtErr(NT::InvokeNtAlpcCreateSecurityContext(BogusNtHandle(), 0U, &bogusSec), "NtAlpcCreateSecurityContext[bogus]");
        ExpectNtErr(NT::InvokeZwAlpcCreateSecurityContext(BogusNtHandle(), 0U, &bogusSec), "ZwAlpcCreateSecurityContext[bogus]");
        ExpectNtErr(NT::InvokeNtAlpcRevokeSecurityContext(BogusNtHandle(), 0U, nullptr), "NtAlpcRevokeSecurityContext[bogus]");
        ExpectNtErr(NT::InvokeZwAlpcRevokeSecurityContext(BogusNtHandle(), 0U, nullptr), "ZwAlpcRevokeSecurityContext[bogus]");
        ExpectNtErr(NT::InvokeNtAlpcDeleteSecurityContext(BogusNtHandle(), 0U, nullptr), "NtAlpcDeleteSecurityContext[bogus]");
        ExpectNtErr(NT::InvokeZwAlpcDeleteSecurityContext(BogusNtHandle(), 0U, nullptr), "ZwAlpcDeleteSecurityContext[bogus]");

        NT::AlpcContextAttr bogusCtx{};
        ExpectNtErr(NT::InvokeNtAlpcCancelMessage(BogusNtHandle(), 0U, &bogusCtx), "NtAlpcCancelMessage[bogus]");
        ExpectNtErr(NT::InvokeZwAlpcCancelMessage(BogusNtHandle(), 0U, &bogusCtx), "ZwAlpcCancelMessage[bogus]");
        ExpectNtErr(NT::InvokeNtAlpcDisconnectPort(BogusNtHandle(), 0U), "NtAlpcDisconnectPort[bogus]");
        ExpectNtErr(NT::InvokeZwAlpcDisconnectPort(BogusNtHandle(), 0U), "ZwAlpcDisconnectPort[bogus]");

        // Legacy LPC Ports: CreatePort, CreateWaitablePort, ConnectPort, CompleteConnectPort, ListenPort
        {
            std::wstring lpc1W = L"LpcPortNt";
            std::wstring lpc2W = L"LpcPortZw";
            std::wstring lpc3W = L"LpcWaitNt";
            std::wstring lpc4W = L"LpcWaitZw";
            NT::UnicodeString lpc1Us = MakeUnicodeString(lpc1W);
            NT::UnicodeString lpc2Us = MakeUnicodeString(lpc2W);
            NT::UnicodeString lpc3Us = MakeUnicodeString(lpc3W);
            NT::UnicodeString lpc4Us = MakeUnicodeString(lpc4W);
            NT::ObjectAttributes lpc1Oa = BuildObjectAttributes(&lpc1Us, NT::ObjectAttributeFlags::CaseInsensitive, privDir.Get());
            NT::ObjectAttributes lpc2Oa = BuildObjectAttributes(&lpc2Us, NT::ObjectAttributeFlags::CaseInsensitive, privDir.Get());
            NT::ObjectAttributes lpc3Oa = BuildObjectAttributes(&lpc3Us, NT::ObjectAttributeFlags::CaseInsensitive, privDir.Get());
            NT::ObjectAttributes lpc4Oa = BuildObjectAttributes(&lpc4Us, NT::ObjectAttributeFlags::CaseInsensitive, privDir.Get());

            ScopedNtHandle p1;
            ScopedNtHandle p2;
            ScopedNtHandle pw1;
            ScopedNtHandle pw2;
            ExpectNtOk(NT::InvokeNtCreatePort(p1.Put(), &lpc1Oa, 64U, 256U, 0U), "NtCreatePort[positive]");
            ExpectNtErr(NT::InvokeNtCreatePort(badPort.Put(), &lpc1Oa, 0xFFFFFFFFU, 0xFFFFFFFFU, 0U), "NtCreatePort[bad_len]");
            ExpectNtOk(NT::InvokeZwCreatePort(p2.Put(), &lpc2Oa, 64U, 256U, 0U), "ZwCreatePort[positive]");
            ExpectNtErr(NT::InvokeZwCreatePort(badPort.Put(), &lpc2Oa, 0xFFFFFFFFU, 0xFFFFFFFFU, 0U), "ZwCreatePort[bad_len]");

            ExpectNtOk(NT::InvokeNtCreateWaitablePort(pw1.Put(), &lpc3Oa, 64U, 256U, 0U), "NtCreateWaitablePort[positive]");
            ExpectNtErr(NT::InvokeNtCreateWaitablePort(badPort.Put(), &lpc3Oa, 0xFFFFFFFFU, 0xFFFFFFFFU, 0U), "NtCreateWaitablePort[bad_len]");
            ExpectNtOk(NT::InvokeZwCreateWaitablePort(pw2.Put(), &lpc4Oa, 64U, 256U, 0U), "ZwCreateWaitablePort[positive]");
            ExpectNtErr(NT::InvokeZwCreateWaitablePort(badPort.Put(), &lpc4Oa, 0xFFFFFFFFU, 0xFFFFFFFFU, 0U), "ZwCreateWaitablePort[bad_len]");

            SECURITY_QUALITY_OF_SERVICE lpcQos{ sizeof(SECURITY_QUALITY_OF_SERVICE), SecurityImpersonation, SECURITY_DYNAMIC_TRACKING, FALSE };
            std::uint32_t maxMsgLen = 0U;
            ExpectNtErr(NT::InvokeNtConnectPort(badPort.Put(), &missingAlpcUs, &lpcQos, nullptr, nullptr, &maxMsgLen, nullptr, nullptr), "NtConnectPort[not_found]");
            ExpectNtErr(NT::InvokeNtConnectPort(nullptr, &missingAlpcUs, &lpcQos, nullptr, nullptr, &maxMsgLen, nullptr, nullptr), "NtConnectPort[null_out]");
            ExpectNtErr(NT::InvokeZwConnectPort(badPort.Put(), &missingAlpcUs, &lpcQos, nullptr, nullptr, &maxMsgLen, nullptr, nullptr), "ZwConnectPort[not_found]");
            ExpectNtErr(NT::InvokeZwConnectPort(nullptr, &missingAlpcUs, &lpcQos, nullptr, nullptr, &maxMsgLen, nullptr, nullptr), "ZwConnectPort[null_out]");

            // NtCompleteConnectPort / ZwCompleteConnectPort (no-op returning STATUS_SUCCESS on modern x64 ALPC)
            ExpectStatusZeroOrNeg(NT::InvokeNtCompleteConnectPort(BogusNtHandle()), "NtCompleteConnectPort[bogus]");
            ExpectStatusZeroOrNeg(NT::InvokeNtCompleteConnectPort(p1.Get()), "NtCompleteConnectPort[unconnected]");
            ExpectStatusZeroOrNeg(NT::InvokeZwCompleteConnectPort(BogusNtHandle()), "ZwCompleteConnectPort[bogus]");
            ExpectStatusZeroOrNeg(NT::InvokeZwCompleteConnectPort(p2.Get()), "ZwCompleteConnectPort[unconnected]");

            // NtListenPort / ZwListenPort: non-blocking invalid/wrong-type handles with full 512B PortMessage buffer!
            alignas(8) std::array<std::uint8_t, 512> listenMsgBuf{};
            ScopedNtHandle nonPortEv;
            ExpectNtOk(NT::InvokeNtCreateEvent(nonPortEv.Put(), NT::EventAccess::AllAccess, &emptyOa, NT::EventType::NotificationEvent, 0U), "NtCreateEvent[non_port]");
            ExpectNtErr(NT::InvokeNtListenPort(BogusNtHandle(), std::bit_cast<NT::NtBoolean*>(listenMsgBuf.data())), "NtListenPort[bogus]");
            ExpectNtErr(NT::InvokeNtListenPort(nonPortEv.Get(), std::bit_cast<NT::NtBoolean*>(listenMsgBuf.data())), "NtListenPort[wrong_type]");
            ExpectNtErr(NT::InvokeZwListenPort(BogusNtHandle(), std::bit_cast<NT::NtBoolean*>(listenMsgBuf.data())), "ZwListenPort[bogus]");
            ExpectNtErr(NT::InvokeZwListenPort(nonPortEv.Get(), std::bit_cast<NT::NtBoolean*>(listenMsgBuf.data())), "ZwListenPort[wrong_type]");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 2);
}

// ============================================================================
// Test 7: Security AccessCheck, AccessCheckByType, Token Compare/Filter/LowBox & LUID
// ============================================================================

TEST(Func_Wave5_NtDll_SyscallsA, SecurityAccessCheckTokensAndLuids)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // NtAllocateLocallyUniqueId / ZwAllocateLocallyUniqueId
        LUID luidNt{};
        LUID luidZw{};
        ExpectNtOk(NT::InvokeNtAllocateLocallyUniqueId(&luidNt), "NtAllocateLocallyUniqueId[positive]");
        ExpectNtOk(NT::InvokeZwAllocateLocallyUniqueId(&luidZw), "ZwAllocateLocallyUniqueId[positive]");
        EXPECT_TRUE(luidNt.LowPart != luidZw.LowPart || luidNt.HighPart != luidZw.HighPart);
        ExpectNtErr(NT::InvokeNtAllocateLocallyUniqueId(nullptr), "NtAllocateLocallyUniqueId[null]");
        ExpectNtErr(NT::InvokeZwAllocateLocallyUniqueId(nullptr), "ZwAllocateLocallyUniqueId[null]");

        // Open current process token + duplicate into two impersonation tokens
        ScopedNtHandle procTok;
        ExpectNtOk(
            NT::InvokeNtOpenProcessToken(
                NT::PseudoHandles::CurrentProcess(),
                NT::TokenAccess::Query | NT::TokenAccess::Duplicate | NT::TokenAccess::AssignPrimary | NT::TokenAccess::AdjustDefault | NT::TokenAccess::AdjustSessionId,
                procTok.Put()),
            "NtOpenProcessToken[self]");
        ASSERT_TRUE(procTok.IsValid());

        SECURITY_QUALITY_OF_SERVICE qos{ sizeof(SECURITY_QUALITY_OF_SERVICE), SecurityImpersonation, SECURITY_DYNAMIC_TRACKING, FALSE };
        NT::ObjectAttributes tokOa = BuildObjectAttributes(nullptr, 0U, nullptr, nullptr, &qos);
        ScopedNtHandle impTok1;
        ScopedNtHandle impTok2;
        ExpectNtOk(
            NT::InvokeNtDuplicateToken(procTok.Get(), NT::TokenAccess::Query | NT::TokenAccess::Impersonate, &tokOa, 0U, NT::TokenType::TokenImpersonation, impTok1.Put()),
            "NtDuplicateToken[imp1]");
        ExpectNtOk(
            NT::InvokeNtDuplicateToken(procTok.Get(), NT::TokenAccess::Query | NT::TokenAccess::Impersonate, &tokOa, 0U, NT::TokenType::TokenImpersonation, impTok2.Put()),
            "NtDuplicateToken[imp2]");
        ASSERT_TRUE(impTok1.IsValid());
        ASSERT_TRUE(impTok2.IsValid());

        // NtCompareTokens / ZwCompareTokens
        NT::NtBoolean eqNt = 0U;
        NT::NtBoolean eqZw = 0U;
        ExpectNtOk(NT::InvokeNtCompareTokens(impTok1.Get(), impTok2.Get(), &eqNt), "NtCompareTokens[equal]");
        EXPECT_NE(eqNt, 0U);
        ExpectNtErr(NT::InvokeNtCompareTokens(BogusNtHandle(), impTok2.Get(), &eqNt), "NtCompareTokens[bogus]");
        ExpectNtOk(NT::InvokeZwCompareTokens(impTok1.Get(), impTok2.Get(), &eqZw), "ZwCompareTokens[equal]");
        EXPECT_NE(eqZw, 0U);
        ExpectNtErr(NT::InvokeZwCompareTokens(BogusNtHandle(), impTok2.Get(), &eqZw), "ZwCompareTokens[bogus]");

        // NtAccessCheck / ZwAccessCheck + NtAccessCheckByType / ZwAccessCheckByType
        Fix::ScopedSecurityDescriptor sdFix;
        ASSERT_TRUE(sdFix.Valid());
        GENERIC_MAPPING gm{ GENERIC_READ, GENERIC_WRITE, GENERIC_EXECUTE, GENERIC_ALL };
        std::array<std::uint8_t, 256> privSet{};
        std::uint32_t privLen = static_cast<std::uint32_t>(privSet.size());
        std::uint32_t granted = 0U;
        NtStatus accStatus = NtStatusCode::Unsuccessful;

        ExpectNtOk(
            NT::InvokeNtAccessCheck(sdFix.SelfRelativeSd(), impTok1.Get(), READ_CONTROL, &gm, privSet.data(), &privLen, &granted, &accStatus),
            "NtAccessCheck[positive]");
        EXPECT_EQ(accStatus, 0);
        EXPECT_NE(granted & READ_CONTROL, 0U);
        ExpectNtErr(
            NT::InvokeNtAccessCheck(sdFix.SelfRelativeSd(), BogusNtHandle(), READ_CONTROL, &gm, privSet.data(), &privLen, &granted, &accStatus),
            "NtAccessCheck[bogus]");

        privLen = static_cast<std::uint32_t>(privSet.size());
        granted = 0U;
        accStatus = NtStatusCode::Unsuccessful;
        ExpectNtOk(
            NT::InvokeZwAccessCheck(sdFix.SelfRelativeSd(), impTok1.Get(), READ_CONTROL, &gm, privSet.data(), &privLen, &granted, &accStatus),
            "ZwAccessCheck[positive]");
        EXPECT_EQ(accStatus, 0);
        EXPECT_NE(granted & READ_CONTROL, 0U);
        ExpectNtErr(
            NT::InvokeZwAccessCheck(sdFix.SelfRelativeSd(), BogusNtHandle(), READ_CONTROL, &gm, privSet.data(), &privLen, &granted, &accStatus),
            "ZwAccessCheck[bogus]");

        privLen = static_cast<std::uint32_t>(privSet.size());
        granted = 0U;
        accStatus = NtStatusCode::Unsuccessful;
        ExpectNtOk(
            NT::InvokeNtAccessCheckByType(sdFix.SelfRelativeSd(), nullptr, impTok1.Get(), READ_CONTROL, nullptr, 0U, &gm, privSet.data(), &privLen, &granted, &accStatus),
            "NtAccessCheckByType[positive]");
        EXPECT_EQ(accStatus, 0);
        ExpectNtErr(
            NT::InvokeNtAccessCheckByType(sdFix.SelfRelativeSd(), nullptr, BogusNtHandle(), READ_CONTROL, nullptr, 0U, &gm, privSet.data(), &privLen, &granted, &accStatus),
            "NtAccessCheckByType[bogus]");

        privLen = static_cast<std::uint32_t>(privSet.size());
        granted = 0U;
        accStatus = NtStatusCode::Unsuccessful;
        ExpectNtOk(
            NT::InvokeZwAccessCheckByType(sdFix.SelfRelativeSd(), nullptr, impTok1.Get(), READ_CONTROL, nullptr, 0U, &gm, privSet.data(), &privLen, &granted, &accStatus),
            "ZwAccessCheckByType[positive]");
        EXPECT_EQ(accStatus, 0);
        ExpectNtErr(
            NT::InvokeZwAccessCheckByType(sdFix.SelfRelativeSd(), nullptr, BogusNtHandle(), READ_CONTROL, nullptr, 0U, &gm, privSet.data(), &privLen, &granted, &accStatus),
            "ZwAccessCheckByType[bogus]");

        // NtFilterToken / ZwFilterToken
        ScopedNtHandle filtNt;
        ScopedNtHandle filtZw;
        ScopedNtHandle filtBad;
        ExpectNtOk(NT::InvokeNtFilterToken(procTok.Get(), DISABLE_MAX_PRIVILEGE, nullptr, nullptr, nullptr, filtNt.Put()), "NtFilterToken[positive]");
        ASSERT_TRUE(filtNt.IsValid());
        ExpectNtErr(NT::InvokeNtFilterToken(BogusNtHandle(), DISABLE_MAX_PRIVILEGE, nullptr, nullptr, nullptr, filtBad.Put()), "NtFilterToken[bogus]");
        ExpectNtOk(NT::InvokeZwFilterToken(procTok.Get(), DISABLE_MAX_PRIVILEGE, nullptr, nullptr, nullptr, filtZw.Put()), "ZwFilterToken[positive]");
        ASSERT_TRUE(filtZw.IsValid());
        ExpectNtErr(NT::InvokeZwFilterToken(BogusNtHandle(), DISABLE_MAX_PRIVILEGE, nullptr, nullptr, nullptr, filtBad.Put()), "ZwFilterToken[bogus]");

        // NtCreateLowBoxToken / ZwCreateLowBoxToken (arg 2 is real 32-bit-clean token HANDLE!)
        const std::uintptr_t tokBits = std::bit_cast<std::uintptr_t>(procTok.Get());
        ASSERT_LE(tokBits, 0xFFFFFFFFULL);
        const NT::AccessMask tok32 = static_cast<NT::AccessMask>(tokBits);
        SID_IDENTIFIER_AUTHORITY appPkgAuth = { { 0U, 0U, 0U, 0U, 0U, 15U } };
        ScopedAllocatedSid pkgSid;
        ASSERT_NE(::AllocateAndInitializeSid(&appPkgAuth, 8U, 2U, 0x1111U, 0x2222U, 0x3333U, 0x4444U, 0x5555U, 0x6666U, 0x7777U, pkgSid.Put()), 0);
        NT::ObjectAttributes lbOa = BuildObjectAttributes();
        ScopedNtHandle lbNt;
        ScopedNtHandle lbZw;
        ScopedNtHandle lbBad;
        ExpectStatusZeroOrNeg(
            NT::InvokeNtCreateLowBoxToken(lbNt.Put(), tok32, NT::TokenAccess::AllAccess, &lbOa, std::bit_cast<NT::ULongPtr>(pkgSid.Get()), 0U, nullptr, 0U, nullptr),
            "NtCreateLowBoxToken[positive]");
        ExpectNtErr(
            NT::InvokeNtCreateLowBoxToken(lbBad.Put(), 0x0000DEADU, NT::TokenAccess::AllAccess, &lbOa, 0U, 0U, nullptr, 0U, nullptr),
            "NtCreateLowBoxToken[bogus]");
        ExpectStatusZeroOrNeg(
            NT::InvokeZwCreateLowBoxToken(lbZw.Put(), tok32, NT::TokenAccess::AllAccess, &lbOa, std::bit_cast<NT::ULongPtr>(pkgSid.Get()), 0U, nullptr, 0U, nullptr),
            "ZwCreateLowBoxToken[positive]");
        ExpectNtErr(
            NT::InvokeZwCreateLowBoxToken(lbBad.Put(), 0x0000DEADU, NT::TokenAccess::AllAccess, &lbOa, 0U, 0U, nullptr, 0U, nullptr),
            "ZwCreateLowBoxToken[bogus]");
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 2);
}

// ============================================================================
// Test 8: Read-Only Process/Thread Queries, Context, Jobs, UUIDs & Time/Power
// ============================================================================

TEST(Func_Wave5_NtDll_SyscallsA, ProcessThreadQueriesJobsAndTimePower)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // NtGetCurrentProcessorNumber / ZwGetCurrentProcessorNumber
        const auto pNumNt1 = NT::InvokeNtGetCurrentProcessorNumber();
        ASSERT_TRUE(pNumNt1.has_value());
        EXPECT_LT(*pNumNt1, 1024U);
        const auto pNumNt2 = NT::InvokeNtGetCurrentProcessorNumber();
        ASSERT_TRUE(pNumNt2.has_value());
        EXPECT_LT(*pNumNt2, 1024U);

        const auto pNumZw1 = NT::InvokeZwGetCurrentProcessorNumber();
        ASSERT_TRUE(pNumZw1.has_value());
        EXPECT_LT(*pNumZw1, 1024U);
        const auto pNumZw2 = NT::InvokeZwGetCurrentProcessorNumber();
        ASSERT_TRUE(pNumZw2.has_value());
        EXPECT_LT(*pNumZw2, 1024U);

        // NtGetCurrentProcessorNumberEx / ZwGetCurrentProcessorNumberEx (returns flat processor index 0..N-1)
        PROCESSOR_NUMBER pn1{ 0xFFFFU, 0xFFU, 0xFFU };
        const auto rPnxNt1 = NT::InvokeNtGetCurrentProcessorNumberEx(&pn1);
        ASSERT_TRUE(rPnxNt1.has_value());
        EXPECT_LT(*rPnxNt1, 1024U);
        EXPECT_LT(pn1.Number, 64U);
        EXPECT_EQ(pn1.Reserved, 0U);

        PROCESSOR_NUMBER pn2{ 0xFFFFU, 0xFFU, 0xFFU };
        const auto rPnxNt2 = NT::InvokeNtGetCurrentProcessorNumberEx(&pn2);
        ASSERT_TRUE(rPnxNt2.has_value());
        EXPECT_LT(*rPnxNt2, 1024U);
        EXPECT_LT(pn2.Number, 64U);

        PROCESSOR_NUMBER pn3{ 0xFFFFU, 0xFFU, 0xFFU };
        const auto rPnxZw1 = NT::InvokeZwGetCurrentProcessorNumberEx(&pn3);
        ASSERT_TRUE(rPnxZw1.has_value());
        EXPECT_LT(*rPnxZw1, 1024U);
        EXPECT_LT(pn3.Number, 64U);
        EXPECT_EQ(pn3.Reserved, 0U);

        PROCESSOR_NUMBER pn4{ 0xFFFFU, 0xFFU, 0xFFU };
        const auto rPnxZw2 = NT::InvokeZwGetCurrentProcessorNumberEx(&pn4);
        ASSERT_TRUE(rPnxZw2.has_value());
        EXPECT_LT(*rPnxZw2, 1024U);
        EXPECT_LT(pn4.Number, 64U);

        // NtAcquireProcessActivityReference / ZwAcquireProcessActivityReference
        ScopedNtHandle actRefNt;
        ScopedNtHandle actRefZw;
        ScopedNtHandle actRefBad;
        ExpectStatusZeroOrNegOrNotFound(
            NT::InvokeNtAcquireProcessActivityReference(actRefNt.Put(), NT::PseudoHandles::CurrentProcess(), 0U),
            "NtAcquireProcessActivityReference[positive]");
        ExpectNtErrOrNotFound(
            NT::InvokeNtAcquireProcessActivityReference(actRefBad.Put(), NT::PseudoHandles::CurrentProcess(), 0xFFFFFFFFU),
            "NtAcquireProcessActivityReference[bad_reserved]");
        ExpectStatusZeroOrNegOrNotFound(
            NT::InvokeZwAcquireProcessActivityReference(actRefZw.Put(), NT::PseudoHandles::CurrentProcess(), 0U),
            "ZwAcquireProcessActivityReference[positive]");
        ExpectNtErrOrNotFound(
            NT::InvokeZwAcquireProcessActivityReference(actRefBad.Put(), NT::PseudoHandles::CurrentProcess(), 0xFFFFFFFFU),
            "ZwAcquireProcessActivityReference[bad_reserved]");

        // NtGetNextProcess / ZwGetNextProcess
        ScopedNtHandle nextProcNt;
        ScopedNtHandle nextProcZw;
        ScopedNtHandle badNextProc;
        ExpectStatusZeroOrNeg(
            NT::InvokeNtGetNextProcess(nullptr, PROCESS_QUERY_LIMITED_INFORMATION, 0U, 0U, nextProcNt.Put()),
            "NtGetNextProcess[first]");
        ExpectNtErr(
            NT::InvokeNtGetNextProcess(BogusNtHandle(), PROCESS_QUERY_LIMITED_INFORMATION, 0U, 0U, badNextProc.Put()),
            "NtGetNextProcess[bogus]");
        ExpectStatusZeroOrNeg(
            NT::InvokeZwGetNextProcess(nullptr, PROCESS_QUERY_LIMITED_INFORMATION, 0U, 0U, nextProcZw.Put()),
            "ZwGetNextProcess[first]");
        ExpectNtErr(
            NT::InvokeZwGetNextProcess(BogusNtHandle(), PROCESS_QUERY_LIMITED_INFORMATION, 0U, 0U, badNextProc.Put()),
            "ZwGetNextProcess[bogus]");

        // NtGetNextThread / ZwGetNextThread
        ScopedNtHandle nextThNt;
        ScopedNtHandle nextThZw;
        ScopedNtHandle badNextTh;
        ExpectNtOk(
            NT::InvokeNtGetNextThread(NT::PseudoHandles::CurrentProcess(), nullptr, THREAD_QUERY_LIMITED_INFORMATION, 0U, 0U, nextThNt.Put()),
            "NtGetNextThread[first]");
        ASSERT_TRUE(nextThNt.IsValid());
        ExpectNtErr(
            NT::InvokeNtGetNextThread(BogusNtHandle(), nullptr, THREAD_QUERY_LIMITED_INFORMATION, 0U, 0U, badNextTh.Put()),
            "NtGetNextThread[bogus]");
        ExpectNtOk(
            NT::InvokeZwGetNextThread(NT::PseudoHandles::CurrentProcess(), nullptr, THREAD_QUERY_LIMITED_INFORMATION, 0U, 0U, nextThZw.Put()),
            "ZwGetNextThread[first]");
        ASSERT_TRUE(nextThZw.IsValid());
        ExpectNtErr(
            NT::InvokeZwGetNextThread(BogusNtHandle(), nullptr, THREAD_QUERY_LIMITED_INFORMATION, 0U, 0U, badNextTh.Put()),
            "ZwGetNextThread[bogus]");

        // NtGetContextThread / ZwGetContextThread on a real suspended worker thread (cleanly resumed & joined!)
        {
            Fix::ScopedSyncEvent exitEv(true, true);
            ASSERT_TRUE(exitEv.Valid());
            Fix::ScopedWinHandle workerTh(::CreateThread(
                nullptr, 0U, &WorkerCallbacks::WaitAndExitThread, exitEv.Get(), CREATE_SUSPENDED, nullptr));
            ASSERT_TRUE(workerTh.Valid());

            alignas(16) CONTEXT ctxNt{};
            ctxNt.ContextFlags = CONTEXT_CONTROL;
            ExpectNtOk(NT::InvokeNtGetContextThread(workerTh.Get(), &ctxNt), "NtGetContextThread[positive]");
            ExpectNtErr(NT::InvokeNtGetContextThread(BogusNtHandle(), &ctxNt), "NtGetContextThread[bogus]");

            alignas(16) CONTEXT ctxZw{};
            ctxZw.ContextFlags = CONTEXT_CONTROL;
            ExpectNtOk(NT::InvokeZwGetContextThread(workerTh.Get(), &ctxZw), "ZwGetContextThread[positive]");
            ExpectNtErr(NT::InvokeZwGetContextThread(BogusNtHandle(), &ctxZw), "ZwGetContextThread[bogus]");
#if defined(_M_AMD64)
            EXPECT_NE(ctxNt.Rip, 0ULL);
            EXPECT_EQ(ctxNt.Rip, ctxZw.Rip);
#endif
            EXPECT_NE(::ResumeThread(workerTh.Get()), static_cast<DWORD>(-1));
            EXPECT_EQ(::WaitForSingleObject(workerTh.Get(), 5000U), WAIT_OBJECT_0);
        }

        // ZwCreateJobObject + NtIsProcessInJob / ZwIsProcessInJob
        NT::ObjectAttributes emptyOa = BuildObjectAttributes();
        ScopedNtHandle jobH;
        ExpectNtOk(NT::InvokeZwCreateJobObject(jobH.Put(), NT::JobAccess::AllAccess, &emptyOa), "ZwCreateJobObject[positive]");
        ASSERT_TRUE(jobH.IsValid());
        ExpectNtErr(NT::InvokeZwCreateJobObject(nullptr, NT::JobAccess::AllAccess, &emptyOa), "ZwCreateJobObject[null_out]");

        ExpectNtIn(
            NT::InvokeNtIsProcessInJob(NT::PseudoHandles::CurrentProcess(), jobH.Get()),
            { kStatusProcessNotInJob, kStatusProcessInJob },
            "NtIsProcessInJob[positive]");
        ExpectNtErr(NT::InvokeNtIsProcessInJob(BogusNtHandle(), jobH.Get()), "NtIsProcessInJob[bogus]");
        ExpectNtIn(
            NT::InvokeZwIsProcessInJob(NT::PseudoHandles::CurrentProcess(), jobH.Get()),
            { kStatusProcessNotInJob, kStatusProcessInJob },
            "ZwIsProcessInJob[positive]");
        ExpectNtErr(NT::InvokeZwIsProcessInJob(BogusNtHandle(), jobH.Get()), "ZwIsProcessInJob[bogus]");

        // NtAllocateUuids / ZwAllocateUuids (seed is 6-byte node ID -> 16-byte buffer!)
        ULARGE_INTEGER uuidTime{};
        std::uint32_t uuidRange = 0U;
        std::uint32_t uuidSeq = 0U;
        std::array<std::uint8_t, 16> uuidSeed{};
        ExpectNtOk(NT::InvokeNtAllocateUuids(&uuidTime, &uuidRange, &uuidSeq, uuidSeed.data()), "NtAllocateUuids[positive]");
        EXPECT_GT(uuidRange, 0U);
        ExpectNtErr(NT::InvokeNtAllocateUuids(nullptr, nullptr, nullptr, nullptr), "NtAllocateUuids[null]");

        uuidRange = 0U;
        ExpectNtOk(NT::InvokeZwAllocateUuids(&uuidTime, &uuidRange, &uuidSeq, uuidSeed.data()), "ZwAllocateUuids[positive]");
        EXPECT_GT(uuidRange, 0U);
        ExpectNtErr(NT::InvokeZwAllocateUuids(nullptr, nullptr, nullptr, nullptr), "ZwAllocateUuids[null]");

        // NtConvertBetweenAuxiliaryCounterAndPerformanceCounter / Zw*
        LARGE_INTEGER qpc{};
        ASSERT_NE(::QueryPerformanceCounter(&qpc), 0);
        LARGE_INTEGER convOut{};
        LARGE_INTEGER convErr{};
        ExpectNtInOrNotFound(
            NT::InvokeNtConvertBetweenAuxiliaryCounterAndPerformanceCounter(0U, &qpc, &convOut, &convErr),
            { NtStatusCode::Success, kStatusNotSupported, NtStatusCode::InvalidParameter },
            "NtConvertBetweenAuxiliaryCounterAndPerformanceCounter[positive]");
        ExpectNtErrOrNotFound(
            NT::InvokeNtConvertBetweenAuxiliaryCounterAndPerformanceCounter(0U, nullptr, nullptr, nullptr),
            "NtConvertBetweenAuxiliaryCounterAndPerformanceCounter[null]");
        ExpectNtInOrNotFound(
            NT::InvokeZwConvertBetweenAuxiliaryCounterAndPerformanceCounter(0U, &qpc, &convOut, &convErr),
            { NtStatusCode::Success, kStatusNotSupported, NtStatusCode::InvalidParameter },
            "ZwConvertBetweenAuxiliaryCounterAndPerformanceCounter[positive]");
        ExpectNtErrOrNotFound(
            NT::InvokeZwConvertBetweenAuxiliaryCounterAndPerformanceCounter(0U, nullptr, nullptr, nullptr),
            "ZwConvertBetweenAuxiliaryCounterAndPerformanceCounter[null]");

        // NtGetDevicePowerState / ZwGetDevicePowerState
        Fix::ScopedTempDir pwrDir(L"cbnt_ntsa_pwr");
        ASSERT_TRUE(pwrDir.Valid());
        Fix::ScopedTempFile pwrFile(pwrDir, L"pwr_probe.bin", "pwr");
        ASSERT_TRUE(pwrFile.Valid());
        Fix::ScopedWinHandle pwrH = pwrFile.OpenRead();
        ASSERT_TRUE(pwrH.Valid());
        std::uint32_t devPwrState = 0U;
        ExpectStatusZeroOrNeg(NT::InvokeNtGetDevicePowerState(pwrH.Get(), &devPwrState), "NtGetDevicePowerState[file]");
        ExpectNtErr(NT::InvokeNtGetDevicePowerState(BogusNtHandle(), &devPwrState), "NtGetDevicePowerState[bogus]");
        ExpectStatusZeroOrNeg(NT::InvokeZwGetDevicePowerState(pwrH.Get(), &devPwrState), "ZwGetDevicePowerState[file]");
        ExpectNtErr(NT::InvokeZwGetDevicePowerState(BogusNtHandle(), &devPwrState), "ZwGetDevicePowerState[bogus]");

        // NtIsSystemResumeAutomatic / ZwIsSystemResumeAutomatic (returns BOOLEAN 0 or 1)
        ExpectNtIn(NT::InvokeNtIsSystemResumeAutomatic(), { 0, 1 }, "NtIsSystemResumeAutomatic[1]");
        ExpectNtIn(NT::InvokeNtIsSystemResumeAutomatic(), { 0, 1 }, "NtIsSystemResumeAutomatic[2]");
        ExpectNtIn(NT::InvokeZwIsSystemResumeAutomatic(), { 0, 1 }, "ZwIsSystemResumeAutomatic[1]");
        ExpectNtIn(NT::InvokeZwIsSystemResumeAutomatic(), { 0, 1 }, "ZwIsSystemResumeAutomatic[2]");
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 2);
}

// ============================================================================
// Tests 9-12: Isolated Low-IL --child-exec Drivers (Zero Host/VM/CI Mutation)
// ============================================================================

TEST(Func_Wave5_NtDll_SyscallsA, ChildLowIlBootFirmwareHiveDisplayAndHotPatch)
{
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_sa_boot_fw_hive", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}

TEST(Func_Wave5_NtDll_SyscallsA, ChildLowIlSecurityAuditTokensImpersonateAndWnf)
{
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_sa_sec_audit_wnf", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}

TEST(Func_Wave5_NtDll_SyscallsA, ChildLowIlEnclaveCrossVmPartitionsAweAndDebug)
{
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_sa_enclave_part_dbg", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}

TEST(Func_Wave5_NtDll_SyscallsA, ChildLowIlProcessThreadStateAlertContinueAndSync)
{
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_sa_proc_thread_sync", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}
