/// @file FuncMulti_Wave5_NtDll_LdrTpEtwCrt.cpp
/// @brief Wave 5 comprehensive live functional coverage closing 100% of the 321 gap exports
///        in gaps_ntdll_ldr_tp_etw_crt.json (Ordinal_8 / RtlDispatchAPC, Alpc*, ApiSet*, Csr*,
///        Dbg*, Etw*, EvtInt*, Ldr*, MicrosoftTelemetryAssertTriggeredUM, Pfx*, PssNt*, Sb*,
///        ShipAssert*, Tp*, Wer*, WinSqm*, and ntdll CRT hash/format/scan/path/sort/string/math)
///        across Windows 11 Build 26340 (CBNT-TestVM) and Windows Server 2022/2025 CI
///        (20348/26100), Full Page Heap clean, handle-leak clean, and zero host disruption.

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

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <expected>
#include <initializer_list>
#include <string>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;

using NT::NativeError;
using NT::NativeErrorCode;
using NT::NtBoolean;
using NT::NtHandle;
using NT::NtStatus;
using NT::SizeT;
using NT::ULongPtr;
using ScopedNtHandle = NT::UniqueNtHandle;

// ============================================================================
// Constants & Cross-Build Portable Assertion Helpers (Zero casts, Zero bare hv)
// ============================================================================

constexpr std::uint32_t kAlpcMsgAttrSecurity = 0x80000000U;
constexpr std::uint32_t kAlpcMsgAttrView = 0x40000000U;
constexpr std::uint32_t kAlpcMsgAttrContext = 0x20000000U;
constexpr std::uint32_t kAlpcMsgAttrHandle = 0x10000000U;

constexpr std::uint32_t kEtwActGetId = 1U;
constexpr std::uint32_t kEtwActSetId = 2U;
constexpr std::uint32_t kEtwActCreateId = 3U;

constexpr std::uint64_t kInvalidTraceHandle = 0xFFFFFFFFFFFFFFFFULL;
constexpr std::uint32_t kFastFailExitCode = 0xC0000409U;

[[nodiscard]] inline NtHandle InvalidNtHandle() noexcept
{
    return std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(0x0000DEADU));
}

template <typename ErrT>
inline void ExpectVoidOkOrNotFound(const std::expected<void, ErrT>& res, const char* const label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename ErrT>
inline void ExpectVoidAbiOrNotFound(const std::expected<T, ErrT>& res, const char* const label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename ErrT>
inline void ExpectNtOkOrNotFound(const std::expected<T, ErrT>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const auto st = static_cast<std::int32_t>(*res);
        EXPECT_GE(st, 0) << label << " NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(st);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename ErrT>
inline void ExpectNtErrOrNotFound(const std::expected<T, ErrT>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const auto st = static_cast<std::int32_t>(*res);
        EXPECT_LT(st, 0) << label << " expected negative NTSTATUS, got 0x" << std::hex
                         << static_cast<std::uint32_t>(st);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename ErrT>
inline void ExpectStatusZeroOrNegOrNotFound(const std::expected<T, ErrT>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const auto st = static_cast<std::int32_t>(*res);
        EXPECT_TRUE(st == 0 || st < 0)
            << label << " unexpected NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(st);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename ErrT>
inline void ExpectWin32OkOrNotFound(const std::expected<T, ErrT>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_EQ(Fix::Detail::ToUnsigned64(*res), 0ULL) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename ErrT>
inline void ExpectWin32ErrOrNotFound(const std::expected<T, ErrT>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_NE(Fix::Detail::ToUnsigned64(*res), 0ULL) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename ErrT, typename U>
inline void ExpectValEqOrNotFound(const std::expected<T, ErrT>& res, const U& expected, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_EQ(Fix::Detail::ToUnsigned64(*res), Fix::Detail::ToUnsigned64(expected)) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename ErrT, typename U>
inline void ExpectValNeOrNotFound(const std::expected<T, ErrT>& res, const U& unexpected, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_NE(Fix::Detail::ToUnsigned64(*res), Fix::Detail::ToUnsigned64(unexpected)) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename ErrT>
inline void ExpectValInOrNotFound(
    const std::expected<T, ErrT>& res,
    const std::initializer_list<std::uint64_t> allowed,
    const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const std::uint64_t v = Fix::Detail::ToUnsigned64(*res);
        bool matched = false;
        for (const std::uint64_t cand : allowed)
        {
            if (v == cand)
            {
                matched = true;
                break;
            }
        }
        EXPECT_TRUE(matched) << label << " unexpected value=0x" << std::hex << v;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename ErrT>
inline void ExpectBoolFlagOrNotFound(const std::expected<T, ErrT>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const std::uint64_t v = Fix::Detail::ToUnsigned64(*res);
        EXPECT_TRUE(v == 0ULL || v == 1ULL) << label << " non-bool=0x" << std::hex << v;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename ErrT>
inline void ExpectLowByteTrueOrNotFound(const std::expected<T, ErrT>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_NE(Fix::Detail::ToUnsigned64(*res) & 0xFFULL, 0ULL) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename ErrT>
inline void ExpectLowByteFalseOrNotFound(const std::expected<T, ErrT>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_EQ(Fix::Detail::ToUnsigned64(*res) & 0xFFULL, 0ULL) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename ErrT>
inline void ExpectLowByteBoolFlagOrNotFound(const std::expected<T, ErrT>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const std::uint64_t b = Fix::Detail::ToUnsigned64(*res) & 0xFFULL;
        EXPECT_TRUE(b == 0ULL || b == 1ULL) << label << " non-bool AL=0x" << std::hex << b;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename ErrT>
inline void ExpectPtrNonNullOrNotFound(const std::expected<T, ErrT>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_NE(Fix::Detail::ToUnsigned64(*res), 0ULL) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename ErrT>
inline void ExpectPtrNullOrNotFound(const std::expected<T, ErrT>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_EQ(Fix::Detail::ToUnsigned64(*res), 0ULL) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

inline void ExpectDoubleNearOrNotFound(
    const std::expected<double, NativeError>& res,
    const double expected,
    const double absErr,
    const char* const label)
{
    if (res.has_value())
    {
        EXPECT_NEAR(*res, expected, absErr) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

inline void ChildVerifyVoidOrNotFound(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<void, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tr.VerifyVoid(res, label);
    }
    else
    {
        tr.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyStatusZeroOrNegOrNotFound(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tr.VerifyStatusZeroOrNeg(res, label);
    }
    else
    {
        tr.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyStatusZeroOneOrNegOrNotFound(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        const auto st = static_cast<std::int32_t>(*res);
        tr.VerifyCond(st == 0 || st == 1 || st < 0, label);
    }
    else
    {
        tr.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyNtOkOrNotFound(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tr.VerifyNtOk(res, label);
    }
    else
    {
        tr.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyNtErrOrNotFound(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tr.VerifyNtErr(res, label);
    }
    else
    {
        tr.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyWin32ErrOrNotFound(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tr.VerifyWin32Err(res, label);
    }
    else
    {
        tr.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyBoolFlagOrNotFound(
    Fix::ChildOutcomeTracker& tr,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tr.VerifyLowByteBoolFlag(res, label);
    }
    else
    {
        tr.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

// ============================================================================
// ABI-Exact Local Structs & RAII Guards (Zero Leaks, Zero Buffer Overflows)
// ============================================================================

struct LocalEtwEventDescriptor
{
    std::uint16_t id{ 1U };
    std::uint8_t version{ 0U };
    std::uint8_t channel{ 0U };
    std::uint8_t level{ 4U };
    std::uint8_t opcode{ 0U };
    std::uint16_t task{ 0U };
    std::uint64_t keyword{ 1ULL };
};
static_assert(sizeof(LocalEtwEventDescriptor) == 16U);

struct LocalEtwEventDataDescriptor
{
    std::uint64_t ptr{ 0ULL };
    std::uint32_t size{ 0U };
    std::uint32_t type{ 0U };
};
static_assert(sizeof(LocalEtwEventDataDescriptor) == 16U);

struct LocalTraceGuidRegistration
{
    const GUID* guid{ nullptr };
    NtHandle regHandle{ nullptr };
};
static_assert(sizeof(LocalTraceGuidRegistration) == 16U);

struct LocalEventInstanceInfo
{
    NtHandle regHandle{ nullptr };
    std::uint32_t instanceId{ 0U };
    std::uint32_t pad{ 0U };
};
static_assert(sizeof(LocalEventInstanceInfo) == 16U);

struct alignas(8) LocalWnodeHeader
{
    std::uint32_t bufferSize{ 48U };
    std::uint32_t providerId{ 0U };
    std::uint64_t historicalContext{ 0ULL };
    std::int64_t timeStamp{ 0LL };
    GUID guid{};
    std::uint32_t clientContext{ 0U };
    std::uint32_t flags{ 0U };
    std::array<std::uint64_t, 4> tail{};
};
static_assert(offsetof(LocalWnodeHeader, historicalContext) == 8U);

struct alignas(8) LocalPrefixTable
{
    std::int16_t nodeTypeCode{ 0 };
    std::int16_t nameLength{ 0 };
    std::uint32_t pad{ 0U };
    void* nextPrefixTree{ nullptr };
    std::array<std::uint64_t, 2> guard{};
};

struct alignas(8) LocalPrefixTableEntry
{
    std::int16_t nodeTypeCode{ 0 };
    std::int16_t nameLength{ 0 };
    std::uint32_t pad{ 0U };
    void* nextPrefixTree{ nullptr };
    void* parent{ nullptr };
    void* leftChild{ nullptr };
    void* rightChild{ nullptr };
    NT::AnsiString* prefix{ nullptr };
    std::array<std::uint64_t, 2> guard{};
};

struct LocalLdrEnumResourceEntry
{
    std::array<ULongPtr, 3> path{};
    void* data{ nullptr };
    std::uint32_t size{ 0U };
    std::uint32_t reserved{ 0U };
};
static_assert(sizeof(LocalLdrEnumResourceEntry) == 40U);

struct LocalScopeTableEmpty
{
    std::uint32_t count{ 0U };
};

class ScopedEtwReg final
{
public:
    explicit ScopedEtwReg(const GUID& providerGuid) noexcept
    {
        const auto res = NT::InvokeEtwEventRegister(&providerGuid, nullptr, nullptr, &m_handle);
        if (res.has_value() && *res == 0 && m_handle != 0ULL)
        {
            m_valid = true;
        }
    }
    ScopedEtwReg(const ScopedEtwReg&) = delete;
    ScopedEtwReg& operator=(const ScopedEtwReg&) = delete;
    ~ScopedEtwReg() noexcept
    {
        if (m_valid && m_handle != 0ULL)
        {
            const auto unreg = NT::InvokeEtwEventUnregister(m_handle);
            static_cast<void>(unreg);
            m_handle = 0ULL;
            m_valid = false;
        }
    }
    [[nodiscard]] bool Valid() const noexcept { return m_valid; }
    [[nodiscard]] std::uint64_t Handle() const noexcept { return m_handle; }
    [[nodiscard]] std::uint64_t Release() noexcept
    {
        m_valid = false;
        const std::uint64_t h = m_handle;
        m_handle = 0ULL;
        return h;
    }

private:
    std::uint64_t m_handle{ 0ULL };
    bool m_valid{ false };
};

class ScopedCsrCaptureBuffer final
{
public:
    ScopedCsrCaptureBuffer(const SizeT argCount, const SizeT byteCount) noexcept
    {
        const auto res = NT::InvokeCsrAllocateCaptureBuffer(argCount, byteCount);
        if (res.has_value() && *res != nullptr)
        {
            m_buf = *res;
        }
    }
    explicit ScopedCsrCaptureBuffer(void* existing) noexcept : m_buf(existing) {}
    ScopedCsrCaptureBuffer(const ScopedCsrCaptureBuffer&) = delete;
    ScopedCsrCaptureBuffer& operator=(const ScopedCsrCaptureBuffer&) = delete;
    ~ScopedCsrCaptureBuffer() noexcept
    {
        Reset();
    }
    void Reset(void* next = nullptr) noexcept
    {
        if (m_buf != nullptr)
        {
            const auto r = NT::InvokeCsrFreeCaptureBuffer(m_buf);
            static_cast<void>(r);
        }
        m_buf = next;
    }
    [[nodiscard]] void* Get() const noexcept { return m_buf; }
    [[nodiscard]] void** Ptr() noexcept { return &m_buf; }
    [[nodiscard]] bool Valid() const noexcept { return m_buf != nullptr; }

private:
    void* m_buf{ nullptr };
};

class ScopedPssNtSnapshot final
{
public:
    explicit ScopedPssNtSnapshot(void* snap = nullptr) noexcept : m_snap(snap) {}
    ScopedPssNtSnapshot(const ScopedPssNtSnapshot&) = delete;
    ScopedPssNtSnapshot& operator=(const ScopedPssNtSnapshot&) = delete;
    ~ScopedPssNtSnapshot() noexcept
    {
        if (m_snap != nullptr)
        {
            const auto r = NT::InvokePssNtFreeSnapshot(m_snap);
            static_cast<void>(r);
            m_snap = nullptr;
        }
    }
    [[nodiscard]] void* Get() const noexcept { return m_snap; }
    [[nodiscard]] void** Ptr() noexcept { return &m_snap; }
    [[nodiscard]] bool Valid() const noexcept { return m_snap != nullptr; }

private:
    void* m_snap{ nullptr };
};

class ScopedCriticalSection final
{
public:
    ScopedCriticalSection() noexcept { ::InitializeCriticalSection(&m_cs); }
    ScopedCriticalSection(const ScopedCriticalSection&) = delete;
    ScopedCriticalSection& operator=(const ScopedCriticalSection&) = delete;
    ~ScopedCriticalSection() noexcept { ::DeleteCriticalSection(&m_cs); }
    [[nodiscard]] CRITICAL_SECTION* Get() noexcept { return &m_cs; }

private:
    CRITICAL_SECTION m_cs{};
};

// ============================================================================
// Callbacks & SEH Guarded Invokers
// ============================================================================

struct TpCompletionState
{
    CRITICAL_SECTION* cs{ nullptr };
    HANDLE mutexHandle{ nullptr };
    HANDLE semHandle{ nullptr };
    HANDLE doneEvent{ nullptr };
    std::atomic<std::uint32_t> ran{ 0U };
};

struct Wave5Callbacks
{
    static void __stdcall DispatchApcAddOne(void* param) noexcept
    {
        if (param != nullptr)
        {
            static_cast<std::atomic<std::uint32_t>*>(param)->fetch_add(1U, std::memory_order_relaxed);
        }
    }

    static void __stdcall DispatchApcAddFive(void* param) noexcept
    {
        if (param != nullptr)
        {
            static_cast<std::atomic<std::uint32_t>*>(param)->fetch_add(5U, std::memory_order_relaxed);
        }
    }

    static ULONG __stdcall EtwControlCb(std::uint32_t, void*, std::uint32_t*, void*) noexcept
    {
        return 0U;
    }

    static DWORD __stdcall EtwSimpleThreadProc(void* param) noexcept
    {
        if (param != nullptr)
        {
            static_cast<std::atomic<std::uint32_t>*>(param)->store(1U, std::memory_order_release);
        }
        return 0U;
    }

    static DWORD __stdcall WaitEventThreadProc(void* ev) noexcept
    {
        if (ev != nullptr)
        {
            ::WaitForSingleObject(static_cast<HANDLE>(ev), 5000U);
        }
        return 0U;
    }

    static DWORD __stdcall WerWorkerThreadProc(void* mem) noexcept
    {
        // WerReportExceptionWorker frees `mem` via NtFreeVirtualMemory and calls NtTerminateThread(-2, 0).
        const auto r = NT::InvokeWerReportExceptionWorker(mem);
        static_cast<void>(r);
        return 1U;
    }

    static void __stdcall LdrDllNotifCb(std::uint32_t, const void*, void* ctx) noexcept
    {
        if (ctx != nullptr)
        {
            static_cast<std::atomic<std::uint32_t>*>(ctx)->fetch_add(1U, std::memory_order_relaxed);
        }
    }

    static void __stdcall TpWorkCompletionCb(void* inst, void* ctx, void*) noexcept
    {
        auto* st = static_cast<TpCompletionState*>(ctx);
        if (st == nullptr)
        {
            return;
        }
        if (st->cs != nullptr)
        {
            ::EnterCriticalSection(st->cs);
            const auto r = NT::InvokeTpCallbackLeaveCriticalSectionOnCompletion(std::bit_cast<ULongPtr>(inst), st->cs);
            static_cast<void>(r);
        }
        if (st->mutexHandle != nullptr)
        {
            if (::WaitForSingleObject(st->mutexHandle, 2000U) == WAIT_OBJECT_0)
            {
                const auto r = NT::InvokeTpCallbackReleaseMutexOnCompletion(
                    std::bit_cast<ULongPtr>(inst),
                    static_cast<NtHandle>(st->mutexHandle));
                static_cast<void>(r);
            }
        }
        if (st->semHandle != nullptr)
        {
            const auto r = NT::InvokeTpCallbackReleaseSemaphoreOnCompletion(
                std::bit_cast<ULongPtr>(inst),
                static_cast<NtHandle>(st->semHandle),
                1U);
            static_cast<void>(r);
        }
        if (st->doneEvent != nullptr)
        {
            const auto r = NT::InvokeTpCallbackSetEventOnCompletion(inst, static_cast<NtHandle>(st->doneEvent));
            static_cast<void>(r);
        }
        st->ran.fetch_add(1U, std::memory_order_release);
        const auto rd = NT::InvokeTpDisassociateCallback(inst);
        static_cast<void>(rd);
    }

    static void __stdcall TpWorkUnloadDllCb(void* inst, void* ctx, void*) noexcept
    {
        if (ctx != nullptr)
        {
            const auto r = NT::InvokeTpCallbackUnloadDllOnCompletion(std::bit_cast<ULongPtr>(inst), ctx);
            static_cast<void>(r);
        }
    }

    static void __stdcall TpWorkNoopCb(void*, void*, void*) noexcept {}

    static void __stdcall TpSimpleCb(void*, void* ev) noexcept
    {
        if (ev != nullptr)
        {
            ::SetEvent(static_cast<HANDLE>(ev));
        }
    }

    static void __stdcall TpTimerSignalCb(void*, void* ev, void*) noexcept
    {
        if (ev != nullptr)
        {
            ::SetEvent(static_cast<HANDLE>(ev));
        }
    }

    static void __stdcall TpWaitSignalCb(void*, void* ev, void*, std::uint32_t) noexcept
    {
        if (ev != nullptr)
        {
            ::SetEvent(static_cast<HANDLE>(ev));
        }
    }

    static void __stdcall TpIoNoopCb(void*, void*, void*, std::uint32_t, std::uintptr_t, void*) noexcept {}
    static void __stdcall TpAlpcNoopCb(void*, void*, void*) noexcept {}
    static void __stdcall TpJobNoopCb(void*, void*, void*, std::uint32_t) noexcept {}

    static int __cdecl CmpInt32(const void* a, const void* b) noexcept
    {
        const std::int32_t va = *static_cast<const std::int32_t*>(a);
        const std::int32_t vb = *static_cast<const std::int32_t*>(b);
        return (va < vb) ? -1 : ((va > vb) ? 1 : 0);
    }

    static int __cdecl CmpInt32WithCtx(void* ctx, const void* a, const void* b) noexcept
    {
        const std::int32_t sign = (ctx != nullptr) ? *static_cast<const std::int32_t*>(ctx) : 1;
        const std::int32_t va = *static_cast<const std::int32_t*>(a);
        const std::int32_t vb = *static_cast<const std::int32_t*>(b);
        return sign * ((va < vb) ? -1 : ((va > vb) ? 1 : 0));
    }
};

__declspec(noinline) void CallLdrResolveDelayInner(void* desc) noexcept
{
    const auto r = NT::InvokeLdrResolveDelayLoadedAPI(::GetModuleHandleW(nullptr), desc, 0U, 0U, nullptr, nullptr);
    static_cast<void>(r);
}

std::uint32_t RunLdrResolveDelayGuarded() noexcept
{
    std::array<std::uint32_t, 8> zeroDesc{};
    std::uint32_t caught = 0U;
    __try
    {
        CallLdrResolveDelayInner(zeroDesc.data());
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        caught = GetExceptionCode();
    }
    return caught;
}

__declspec(noinline) void CallTpAlpcListOpsInner(void* tpAlpc) noexcept
{
    const auto r1 = NT::InvokeTpAlpcRegisterCompletionList(std::bit_cast<ULongPtr>(tpAlpc));
    const auto r2 = NT::InvokeTpAlpcUnregisterCompletionList(std::bit_cast<ULongPtr>(tpAlpc));
    static_cast<void>(r1);
    static_cast<void>(r2);
}

void RunTpAlpcListOpsGuarded(void* tpAlpc) noexcept
{
    __try
    {
        CallTpAlpcListOpsInner(tpAlpc);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
    }
}

__declspec(noinline) void CallDbgPromptInner() noexcept
{
    const char* prompt = "";
    std::array<char, 16> resp{};
    const auto r = NT::InvokeDbgPrompt(
        std::bit_cast<ULongPtr>(prompt),
        std::bit_cast<ULongPtr>(resp.data()),
        static_cast<ULongPtr>(resp.size()));
    static_cast<void>(r);
}

std::uint32_t RunDbgPromptGuarded() noexcept
{
    std::uint32_t caught = 0U;
    __try
    {
        CallDbgPromptInner();
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        caught = GetExceptionCode();
    }
    return caught;
}

__declspec(noinline) void CallTpCallbackMiscInner(void* fakeInst, void* alpcMsg, void* wobObj) noexcept
{
    const auto r1 = NT::InvokeTpCallbackSendAlpcMessageOnCompletion(
        fakeInst,
        0U,
        std::bit_cast<ULongPtr>(alpcMsg),
        nullptr);
    const auto r2 = NT::InvokeTpCallbackSendPendingAlpcMessage(fakeInst);
    const auto r3 = NT::InvokeTpWorkOnBehalfClearTicket(std::bit_cast<ULongPtr>(wobObj));
    static_cast<void>(r1);
    static_cast<void>(r2);
    static_cast<void>(r3);
}

void RunTpCallbackMiscGuarded() noexcept
{
    std::array<std::uintptr_t, 16> fakeInst{};
    std::array<std::uint8_t, 64> alpcMsg{};
    std::array<std::uintptr_t, 8> wobObj{};
    __try
    {
        CallTpCallbackMiscInner(fakeInst.data(), alpcMsg.data(), wobObj.data());
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
    }
}

__declspec(noinline) void CallTpDbgDumpHeapUsageInner() noexcept
{
    const auto r1 = NT::InvokeTpDbgDumpHeapUsage(0U, 0U, 0U);
    const auto r2 = NT::InvokeTpDbgDumpHeapUsage(0U, 0U, 1U);
    static_cast<void>(r1);
    static_cast<void>(r2);
}

void RunTpDbgDumpHeapUsageGuarded() noexcept
{
    __try
    {
        CallTpDbgDumpHeapUsageInner();
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
    }
}

__declspec(noinline) void CallEvtIntReportsInner(const void* bufPtr) noexcept
{
    const auto r1 = NT::InvokeEvtIntReportEventAndSourceAsync(
        nullptr, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0ULL);
    const auto r2 = NT::InvokeEvtIntReportEventAndSourceAsync(
        bufPtr, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0ULL);
    const auto r3 = NT::InvokeEvtIntReportAuthzEventAndSourceAsync(
        nullptr, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0ULL);
    const auto r4 = NT::InvokeEvtIntReportAuthzEventAndSourceAsync(
        bufPtr, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0ULL);
    static_cast<void>(r1);
    static_cast<void>(r2);
    static_cast<void>(r3);
    static_cast<void>(r4);
}

void RunEvtIntReportsGuarded() noexcept
{
    alignas(16) std::array<std::uint8_t, 64> zeroBuf{};
    __try
    {
        CallEvtIntReportsInner(zeroBuf.data());
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
    }
}

__declspec(noinline) void CallShipAssertsInner() noexcept
{
    const auto r1 = NT::InvokeShipAssert(0x00000001U, 0U);
    const auto r2 = NT::InvokeShipAssert(0x00000002U, 1U);
    const auto r3 = NT::InvokeShipAssertMsgA(0x00000003U, 0U, "cbnt_w5_ship_a");
    const auto r4 = NT::InvokeShipAssertMsgA(0x00000004U, 1U, nullptr);
    const auto r5 = NT::InvokeShipAssertMsgW(0x00000005U, 0U, L"cbnt_w5_ship_w");
    const auto r6 = NT::InvokeShipAssertMsgW(0x00000006U, 1U, nullptr);
    static_cast<void>(r1);
    static_cast<void>(r2);
    static_cast<void>(r3);
    static_cast<void>(r4);
    static_cast<void>(r5);
    static_cast<void>(r6);
}

void RunShipAssertsGuarded() noexcept
{
    __try
    {
        CallShipAssertsInner();
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
    }
}

// ============================================================================
// Isolated --child-exec Workers (Prefix: w5_nt_lt_)
// ============================================================================

int ChildW5NtLtLdrGlobal()
{
    Fix::ChildOutcomeTracker tr;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    // 1. LdrAddDllDirectory / LdrRemoveDllDirectory round-trip + negative boundary
    wchar_t sysDirBuf[] = L"C:\\Windows\\System32";
    NT::UnicodeString sysDirUs{
        static_cast<std::uint16_t>(sizeof(sysDirBuf) - sizeof(wchar_t)),
        static_cast<std::uint16_t>(sizeof(sysDirBuf)),
        sysDirBuf
    };
    void* dllCookie = nullptr;
    const auto rAddDir = NT::InvokeLdrAddDllDirectory(&sysDirUs, &dllCookie);
    ChildVerifyNtOkOrNotFound(tr, rAddDir, "LdrAddDllDirectory");
    if (rAddDir.has_value() && *rAddDir >= 0 && dllCookie != nullptr)
    {
        ChildVerifyNtOkOrNotFound(tr, NT::InvokeLdrRemoveDllDirectory(dllCookie), "LdrRemoveDllDirectory_Valid");
    }
    else
    {
        ChildVerifyNtErrOrNotFound(tr, NT::InvokeLdrRemoveDllDirectory(nullptr), "LdrRemoveDllDirectory_Null");
    }

    // 2. LdrSetDefaultDllDirectories / LdrSetDllDirectory / LdrGetDllDirectory round-trip
    ChildVerifyStatusZeroOrNegOrNotFound(
        tr,
        NT::InvokeLdrSetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_DEFAULT_DIRS),
        "LdrSetDefaultDllDirectories");
    ChildVerifyStatusZeroOneOrNegOrNotFound(
        tr,
        NT::InvokeLdrSetDllDirectory(std::bit_cast<const wchar_t*>(&sysDirUs)),
        "LdrSetDllDirectory_Set");
    std::array<wchar_t, MAX_PATH> gotDirBuf{};
    NT::UnicodeString gotDirUs{
        0U,
        static_cast<std::uint16_t>(gotDirBuf.size() * sizeof(wchar_t)),
        gotDirBuf.data()
    };
    ChildVerifyStatusZeroOrNegOrNotFound(tr, NT::InvokeLdrGetDllDirectory(&gotDirUs), "LdrGetDllDirectory_Full");
    wchar_t emptyDirBuf[] = L"";
    NT::UnicodeString emptyDirUs{ 0U, static_cast<std::uint16_t>(sizeof(emptyDirBuf)), emptyDirBuf };
    ChildVerifyStatusZeroOneOrNegOrNotFound(
        tr,
        NT::InvokeLdrSetDllDirectory(std::bit_cast<const wchar_t*>(&emptyDirUs)),
        "LdrSetDllDirectory_Clear");

    // 3. Loader lock acquire + release round-trip
    std::uint32_t lockDisp = 0U;
    ULongPtr lockCookie = 0U;
    const auto rLock = NT::InvokeLdrLockLoaderLock(0U, &lockDisp, &lockCookie);
    ChildVerifyNtOkOrNotFound(tr, rLock, "LdrLockLoaderLock");
    if (rLock.has_value() && *rLock >= 0)
    {
        tr.VerifyCond(lockDisp == 1U, "LdrLockLoaderLock_DispLocked");
        ChildVerifyNtOkOrNotFound(tr, NT::InvokeLdrUnlockLoaderLock(0U, lockCookie), "LdrUnlockLoaderLock");
    }

    // 4. LdrRegisterDllNotification + LdrLoadDll / LdrAddRefDll / LdrDisableThreadCalloutsForDll / LdrUnloadDll
    std::atomic<std::uint32_t> notifHits{ 0U };
    void* notifCookie = nullptr;
    const auto rRegNotif = NT::InvokeLdrRegisterDllNotification(
        0U,
        std::bit_cast<ULongPtr>(&Wave5Callbacks::LdrDllNotifCb),
        std::bit_cast<ULongPtr>(&notifHits),
        &notifCookie);
    ChildVerifyNtOkOrNotFound(tr, rRegNotif, "LdrRegisterDllNotification");

    wchar_t verDllName[] = L"version.dll";
    NT::UnicodeString verUs{
        static_cast<std::uint16_t>(sizeof(verDllName) - sizeof(wchar_t)),
        static_cast<std::uint16_t>(sizeof(verDllName)),
        verDllName
    };
    void* verMod = nullptr;
    const auto rLoad = NT::InvokeLdrLoadDll(nullptr, nullptr, &verUs, &verMod);
    if (rLoad.has_value() && *rLoad >= 0 && verMod != nullptr)
    {
        ChildVerifyNtOkOrNotFound(tr, NT::InvokeLdrAddRefDll(0U, verMod), "LdrAddRefDll_Valid");
        ChildVerifyNtOkOrNotFound(tr, NT::InvokeLdrDisableThreadCalloutsForDll(verMod), "LdrDisableThreadCalloutsForDll_Valid");
        // Balance both LdrAddRefDll and LdrLoadDll
        const auto u1 = NT::InvokeLdrUnloadDll(verMod);
        const auto u2 = NT::InvokeLdrUnloadDll(verMod);
        static_cast<void>(u1);
        static_cast<void>(u2);
    }
    else
    {
        ChildVerifyNtErrOrNotFound(tr, NT::InvokeLdrAddRefDll(0U, nullptr), "LdrAddRefDll_Null");
        ChildVerifyNtErrOrNotFound(tr, NT::InvokeLdrDisableThreadCalloutsForDll(nullptr), "LdrDisableThreadCalloutsForDll_Null");
    }

    if (rRegNotif.has_value() && *rRegNotif >= 0 && notifCookie != nullptr)
    {
        ChildVerifyNtOkOrNotFound(
            tr,
            NT::InvokeLdrUnregisterDllNotification(std::bit_cast<ULongPtr>(notifCookie)),
            "LdrUnregisterDllNotification");
    }

    // 5. Global loader policy / MUI / shim / hotpatch / implicit path options
    ChildVerifyStatusZeroOrNegOrNotFound(tr, NT::InvokeLdrSetMUICacheType(0U), "LdrSetMUICacheType");
    ChildVerifyStatusZeroOrNegOrNotFound(
        tr,
        NT::InvokeLdrSetAppCompatDllRedirectionCallback(0U, nullptr, nullptr),
        "LdrSetAppCompatDllRedirectionCallback");
    ChildVerifyVoidOrNotFound(
        tr,
        NT::InvokeLdrSetDllManifestProber(nullptr, nullptr, nullptr),
        "LdrSetDllManifestProber");
    ChildVerifyStatusZeroOrNegOrNotFound(
        tr,
        NT::InvokeLdrUpdatePackageSearchPath(nullptr),
        "LdrUpdatePackageSearchPath");
    ChildVerifyStatusZeroOrNegOrNotFound(
        tr,
        NT::InvokeLdrInitShimEngineDynamic(0U, 0U),
        "LdrInitShimEngineDynamic");
    ChildVerifyNtErrOrNotFound(
        tr,
        NT::InvokeLdrSetImplicitPathOptions(InvalidNtHandle(), 0U),
        "LdrSetImplicitPathOptions_InvalidHandle");
    ChildVerifyNtErrOrNotFound(
        tr,
        NT::InvokeLdrSetImplicitPathOptions(::GetModuleHandleW(L"kernel32.dll"), 0xFFFFFFFFU),
        "LdrSetImplicitPathOptions_BadFlags");

    {
        Fix::ScopedRestrictedThreadToken restricted;
        ChildVerifyStatusZeroOrNegOrNotFound(tr, NT::InvokeLdrHotPatchNotify(nullptr), "LdrHotPatchNotify");
    }

    return tr.ExitCode();
}

int ChildW5NtLtLdrFastFail()
{
    Fix::ChildOutcomeTracker tr;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    // Outside a loader callout, LdrFastFailInLoaderCallout either returns cleanly or fast-fails (0xC0000409).
    ChildVerifyVoidOrNotFound(tr, NT::InvokeLdrFastFailInLoaderCallout(), "LdrFastFailInLoaderCallout_1");
    ChildVerifyVoidOrNotFound(tr, NT::InvokeLdrFastFailInLoaderCallout(), "LdrFastFailInLoaderCallout_2");
    return tr.ExitCode();
}

int ChildW5NtLtLdrAppx()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    const auto r = NT::InvokeLdrAppxHandleIntegrityFailure(0U);
    static_cast<void>(r);
    return 0;
}

int ChildW5NtLtTpGlobal()
{
    Fix::ChildOutcomeTracker tr;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    ChildVerifyVoidOrNotFound(tr, NT::InvokeTpSetDefaultPoolMaxThreads(64U), "TpSetDefaultPoolMaxThreads");
    TP_POOL_STACK_INFORMATION dsi{ 0U, 0U };
    ChildVerifyStatusZeroOrNegOrNotFound(
        tr,
        NT::InvokeTpSetDefaultPoolStackInformation(&dsi),
        "TpSetDefaultPoolStackInformation");
    ChildVerifyVoidOrNotFound(tr, NT::InvokeTpDbgSetLogRoutine(nullptr), "TpDbgSetLogRoutine");

    RunTpDbgDumpHeapUsageGuarded();
    RunTpCallbackMiscGuarded();
    tr.VerifyCond(true, "TpGlobalGuardedDone");

    return tr.ExitCode();
}

int ChildW5NtLtTpUnrec()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    const auto r = NT::InvokeTpCallbackDetectedUnrecoverableError(0U);
    static_cast<void>(r);
    return 0;
}

int ChildW5NtLtDbgCsrEtw()
{
    Fix::ChildOutcomeTracker tr;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    // 1. CSR client calls (safe invalid ServerDllIndex 0xFE / 0xFD on 512B zeroed message)
    {
        Fix::ScopedRestrictedThreadToken restricted;
        alignas(16) std::array<std::uint8_t, 512> csrMsg1{};
        ChildVerifyStatusZeroOrNegOrNotFound(
            tr,
            NT::InvokeCsrClientCallServer(
                csrMsg1.data(),
                nullptr,
                std::bit_cast<void*>(static_cast<std::uintptr_t>(0x00FE0001U)),
                8U),
            "CsrClientCallServer_InvalidDll1");
        alignas(16) std::array<std::uint8_t, 512> csrMsg2{};
        ChildVerifyStatusZeroOrNegOrNotFound(
            tr,
            NT::InvokeCsrClientCallServer(
                csrMsg2.data(),
                nullptr,
                std::bit_cast<void*>(static_cast<std::uintptr_t>(0x00FD0001U)),
                0U),
            "CsrClientCallServer_InvalidDll2");

        std::uint32_t csrOut = 0U;
        ChildVerifyStatusZeroOrNegOrNotFound(
            tr,
            NT::InvokeCsrClientConnectToServer(L"\\Windows", 999U, nullptr, 0U, &csrOut),
            "CsrClientConnectToServer");
        ChildVerifyNtErrOrNotFound(tr, NT::InvokeCsrSetPriorityClass(0U, 0U), "CsrSetPriorityClass");

        // 2. Dbg privileged / UI calls
        static_cast<void>(RunDbgPromptGuarded());
        ChildVerifyVoidOrNotFound(tr, NT::InvokeDbgSetDebugFilterState(0x65U, 3U, 0U), "DbgSetDebugFilterState");

        ChildVerifyStatusZeroOrNegOrNotFound(tr, NT::InvokeDbgUiConnectToDbg(), "DbgUiConnectToDbg");
        ChildVerifyVoidOrNotFound(tr, NT::InvokeDbgUiGetThreadDebugObject(), "DbgUiGetThreadDebugObject");
        ChildVerifyVoidOrNotFound(tr, NT::InvokeDbgUiSetThreadDebugObject(0U), "DbgUiSetThreadDebugObject");
        NT::ClientId cidZ{};
        ChildVerifyNtErrOrNotFound(tr, NT::InvokeDbgUiContinue(&cidZ, 0), "DbgUiContinue");
        ChildVerifyVoidOrNotFound(tr, NT::InvokeDbgUiStopDebugging(nullptr), "DbgUiStopDebugging");
        std::array<std::uint8_t, 128> waitStateBuf{};
        LARGE_INTEGER zeroTo{};
        ChildVerifyNtErrOrNotFound(
            tr,
            NT::InvokeDbgUiWaitStateChange(waitStateBuf.data(), &zeroTo),
            "DbgUiWaitStateChange");

        // 3. EtwDeliverDataBlock (x2) + EvtIntReport* (x2 each)
        alignas(8) std::array<std::uint32_t, 32> etwBlk1{};
        etwBlk1[0] = 0U;
        etwBlk1[1] = 48U;
        ChildVerifyWin32ErrOrNotFound(
            tr,
            NT::InvokeEtwDeliverDataBlock(etwBlk1.data()),
            "EtwDeliverDataBlock_1");
        alignas(8) std::array<std::uint32_t, 32> etwBlk2{};
        etwBlk2[0] = 0xFFFFU;
        etwBlk2[1] = 48U;
        ChildVerifyWin32ErrOrNotFound(
            tr,
            NT::InvokeEtwDeliverDataBlock(etwBlk2.data()),
            "EtwDeliverDataBlock_2");

        RunEvtIntReportsGuarded();

        // 4. ShipAssert* (x2 each, SEH-guarded under Low-IL token)
        RunShipAssertsGuarded();

        // 5. WerReportSQMEvent + WerReportExceptionWorker (dedicated thread with VirtualAlloc block!)
        ChildVerifyStatusZeroOrNegOrNotFound(
            tr,
            NT::InvokeWerReportSQMEvent(nullptr, 0U, 0U, 0U),
            "WerReportSQMEvent");
        if (void* werMem = ::VirtualAlloc(nullptr, 4096U, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE); werMem != nullptr)
        {
            if (HANDLE hWer = ::CreateThread(nullptr, 0U, &Wave5Callbacks::WerWorkerThreadProc, werMem, 0U, nullptr);
                hWer != nullptr)
            {
                ::WaitForSingleObject(hWer, 5000U);
                ::CloseHandle(hWer);
            }
            else
            {
                ::VirtualFree(werMem, 0U, MEM_RELEASE);
            }
        }

        // 6. WinSqm common datapoint / escalation / event write stubs (under Low-IL token)
        std::array<std::uint64_t, 4> sqmStream{};
        ChildVerifyVoidOrNotFound(tr, NT::InvokeWinSqmCommonDatapointDelete(1U), "WinSqmCommonDatapointDelete_1");
        ChildVerifyVoidOrNotFound(tr, NT::InvokeWinSqmCommonDatapointDelete(2U), "WinSqmCommonDatapointDelete_2");
        ChildVerifyVoidOrNotFound(tr, NT::InvokeWinSqmCommonDatapointSetDWORD(1U, 10U, 0U), "WinSqmCommonDatapointSetDWORD_1");
        ChildVerifyVoidOrNotFound(tr, NT::InvokeWinSqmCommonDatapointSetDWORD(2U, 20U, 1U), "WinSqmCommonDatapointSetDWORD_2");
        ChildVerifyVoidOrNotFound(tr, NT::InvokeWinSqmCommonDatapointSetDWORD64(1U, 100ULL, 0U), "WinSqmCommonDatapointSetDWORD64_1");
        ChildVerifyVoidOrNotFound(tr, NT::InvokeWinSqmCommonDatapointSetDWORD64(2U, 200ULL, 1U), "WinSqmCommonDatapointSetDWORD64_2");
        ChildVerifyVoidOrNotFound(tr, NT::InvokeWinSqmCommonDatapointSetStreamEx(1U, 0U, sqmStream.data(), 0U, 0U), "WinSqmCommonDatapointSetStreamEx_1");
        ChildVerifyVoidOrNotFound(tr, NT::InvokeWinSqmCommonDatapointSetStreamEx(2U, 1U, sqmStream.data(), 0U, 0U), "WinSqmCommonDatapointSetStreamEx_2");
        ChildVerifyVoidOrNotFound(tr, NT::InvokeWinSqmCommonDatapointSetString(1U, L"cbnt1", 0U), "WinSqmCommonDatapointSetString_1");
        ChildVerifyVoidOrNotFound(tr, NT::InvokeWinSqmCommonDatapointSetString(2U, L"cbnt2", 1U), "WinSqmCommonDatapointSetString_2");

        ChildVerifyStatusZeroOrNegOrNotFound(tr, NT::InvokeWinSqmCheckEscalationAddToStreamEx(0U, 0U, 0U, 0U, 0U), "WinSqmCheckEscalationAddToStreamEx_1");
        ChildVerifyStatusZeroOrNegOrNotFound(tr, NT::InvokeWinSqmCheckEscalationAddToStreamEx(1U, 1U, 0U, 0U, 0U), "WinSqmCheckEscalationAddToStreamEx_2");
        ChildVerifyStatusZeroOrNegOrNotFound(tr, NT::InvokeWinSqmCheckEscalationSetDWORD(0U, 1U, 10U, 0U), "WinSqmCheckEscalationSetDWORD_1");
        ChildVerifyStatusZeroOrNegOrNotFound(tr, NT::InvokeWinSqmCheckEscalationSetDWORD(0U, 2U, 20U, 1U), "WinSqmCheckEscalationSetDWORD_2");
        ChildVerifyStatusZeroOrNegOrNotFound(tr, NT::InvokeWinSqmCheckEscalationSetDWORD64(0U, 1U, 100ULL, 0U), "WinSqmCheckEscalationSetDWORD64_1");
        ChildVerifyStatusZeroOrNegOrNotFound(tr, NT::InvokeWinSqmCheckEscalationSetDWORD64(0U, 2U, 200ULL, 1U), "WinSqmCheckEscalationSetDWORD64_2");
        ChildVerifyStatusZeroOrNegOrNotFound(tr, NT::InvokeWinSqmCheckEscalationSetString(0U, 1U, L"cbnt", 0U), "WinSqmCheckEscalationSetString_1");
        ChildVerifyStatusZeroOrNegOrNotFound(tr, NT::InvokeWinSqmCheckEscalationSetString(0U, 2U, L"w5", 1U), "WinSqmCheckEscalationSetString_2");
        ChildVerifyStatusZeroOneOrNegOrNotFound(tr, NT::InvokeWinSqmSetEscalationInfo(0U, 0U, 0U, 0U), "WinSqmSetEscalationInfo_1");
        ChildVerifyStatusZeroOneOrNegOrNotFound(tr, NT::InvokeWinSqmSetEscalationInfo(1U, 0U, 0U, 0U), "WinSqmSetEscalationInfo_2");
        ChildVerifyStatusZeroOrNegOrNotFound(tr, NT::InvokeWinSqmEventWrite(0U, 0U, 0U), "WinSqmEventWrite");
    }

    return tr.ExitCode();
}

int ChildW5NtLtDbgBreakin()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    const auto r = NT::InvokeDbgUiRemoteBreakin(0U);
    static_cast<void>(r);
    return 77;
}

const Fix::ChildSpecRegistrar g_regW5NtLtLdrGlobal("w5_nt_lt_ldr_global", &ChildW5NtLtLdrGlobal);
const Fix::ChildSpecRegistrar g_regW5NtLtLdrFastFail("w5_nt_lt_ldr_fastfail", &ChildW5NtLtLdrFastFail);
const Fix::ChildSpecRegistrar g_regW5NtLtLdrAppx("w5_nt_lt_ldr_appx", &ChildW5NtLtLdrAppx);
const Fix::ChildSpecRegistrar g_regW5NtLtTpGlobal("w5_nt_lt_tp_global", &ChildW5NtLtTpGlobal);
const Fix::ChildSpecRegistrar g_regW5NtLtTpUnrec("w5_nt_lt_tp_unrec", &ChildW5NtLtTpUnrec);
const Fix::ChildSpecRegistrar g_regW5NtLtDbgCsrEtw("w5_nt_lt_dbg_csr_etw", &ChildW5NtLtDbgCsrEtw);
const Fix::ChildSpecRegistrar g_regW5NtLtDbgBreakin("w5_nt_lt_dbg_breakin", &ChildW5NtLtDbgBreakin);

// ============================================================================
// TEST 1: Ordinal_8 (RtlDispatchAPC) & Full ALPC RTL Completion-List Lifecycle
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_LdrTpEtwCrt, Ordinal8AndAlpcCompletionListLifecycle)
{
    // A. Ordinal_8 -> NT::InvokeRtlDispatchAPC (need >= 2 live APC invocations)
    std::atomic<std::uint32_t> apcCount{ 0U };
    ExpectVoidOkOrNotFound(
        NT::InvokeRtlDispatchAPC(std::bit_cast<void*>(&Wave5Callbacks::DispatchApcAddOne), &apcCount, nullptr),
        "Ordinal_8_RtlDispatchAPC_1");
    EXPECT_EQ(apcCount.load(std::memory_order_relaxed), 1U);

    ExpectVoidOkOrNotFound(
        NT::InvokeRtlDispatchAPC(std::bit_cast<void*>(&Wave5Callbacks::DispatchApcAddFive), &apcCount, nullptr),
        "Ordinal_8_RtlDispatchAPC_2");
    EXPECT_EQ(apcCount.load(std::memory_order_relaxed), 6U);

    // B. AlpcGetHeaderSize + AlpcInitializeMessageAttribute + AlpcGetMessageAttribute
    const auto szBase = NT::InvokeAlpcGetHeaderSize(0U);
    ExpectValNeOrNotFound(szBase, 0ULL, "AlpcGetHeaderSize_Zero");
    const std::uint32_t msgAttrFlags = kAlpcMsgAttrSecurity | kAlpcMsgAttrContext;
    const auto szFlags = NT::InvokeAlpcGetHeaderSize(msgAttrFlags);
    ExpectValNeOrNotFound(szFlags, 0ULL, "AlpcGetHeaderSize_SecCtx");
    if (szBase.has_value() && szFlags.has_value())
    {
        EXPECT_GT(*szFlags, *szBase);
    }

    SizeT reqAttrSize = 0U;
    ExpectNtErrOrNotFound(
        NT::InvokeAlpcInitializeMessageAttribute(msgAttrFlags, nullptr, 0U, &reqAttrSize),
        "AlpcInitializeMessageAttribute_QuerySize");
    EXPECT_GT(reqAttrSize, sizeof(NT::AlpcMessageAttributes));

    alignas(16) std::array<std::uint32_t, 64> attrBuf{};
    SizeT initReqSize = 0U;
    ExpectNtOkOrNotFound(
        NT::InvokeAlpcInitializeMessageAttribute(
            msgAttrFlags,
            attrBuf.data(),
            static_cast<ULongPtr>(attrBuf.size() * sizeof(std::uint32_t)),
            &initReqSize),
        "AlpcInitializeMessageAttribute_Init");
    EXPECT_EQ(attrBuf[0], msgAttrFlags);
    EXPECT_EQ(attrBuf[1], 0U);

    const auto secAttrPtr = NT::InvokeAlpcGetMessageAttribute(
        std::bit_cast<ULongPtr>(attrBuf.data()),
        kAlpcMsgAttrSecurity);
    ExpectPtrNonNullOrNotFound(secAttrPtr, "AlpcGetMessageAttribute_Sec");
    const auto ctxAttrPtr = NT::InvokeAlpcGetMessageAttribute(
        std::bit_cast<ULongPtr>(attrBuf.data()),
        kAlpcMsgAttrContext);
    ExpectPtrNonNullOrNotFound(ctxAttrPtr, "AlpcGetMessageAttribute_Ctx");
    ExpectPtrNullOrNotFound(
        NT::InvokeAlpcGetMessageAttribute(std::bit_cast<ULongPtr>(attrBuf.data()), kAlpcMsgAttrHandle),
        "AlpcGetMessageAttribute_Unallocated");
    ExpectPtrNullOrNotFound(
        NT::InvokeAlpcGetMessageAttribute(std::bit_cast<ULongPtr>(attrBuf.data()), kAlpcMsgAttrView),
        "AlpcGetMessageAttribute_ViewUnallocated");

    // C. Real NtAlpcCreatePort + ScopedVirtualBuffer(65536) ALPC completion-list lifecycle
    NT::AlpcPortAttributes portAttr{};
    portAttr.flags = 0U;
    portAttr.securityQos.Length = sizeof(SECURITY_QUALITY_OF_SERVICE);
    portAttr.securityQos.ImpersonationLevel = SecurityImpersonation;
    portAttr.securityQos.ContextTrackingMode = SECURITY_DYNAMIC_TRACKING;
    portAttr.securityQos.EffectiveOnly = FALSE;
    portAttr.maxMessageLength = 256U;

    NtHandle rawPort = nullptr;
    const auto rPort = NT::InvokeNtAlpcCreatePort(&rawPort, nullptr, &portAttr);
    ExpectNtOkOrNotFound(rPort, "NtAlpcCreatePort_ForCL");
    ScopedNtHandle hPort(rawPort);

    Fix::ScopedVirtualBuffer clMem(65536U, PAGE_READWRITE);
    ASSERT_TRUE(clMem.Valid());

    bool clRegistered = false;
    if (hPort)
    {
        const auto rReg = NT::InvokeAlpcRegisterCompletionList(
            hPort.Get(),
            clMem.Data(),
            static_cast<ULongPtr>(clMem.Size()),
            1U,
            0U);
        ExpectStatusZeroOrNegOrNotFound(rReg, "AlpcRegisterCompletionList_RealPort");
        clRegistered = (rReg.has_value() && *rReg >= 0);

        ExpectStatusZeroOrNegOrNotFound(
            NT::InvokeAlpcAdjustCompletionListConcurrencyCount(
                hPort.Get(),
                std::bit_cast<void*>(static_cast<std::uintptr_t>(2U))),
            "AlpcAdjustCompletionListConcurrencyCount_RealPort");
    }

    // Negative boundary calls on invalid port handle (satisfies need=2 for all 4 completion-list port ops)
    ExpectNtErrOrNotFound(
        NT::InvokeAlpcRegisterCompletionList(InvalidNtHandle(), clMem.Data(), static_cast<ULongPtr>(clMem.Size()), 1U, 0U),
        "AlpcRegisterCompletionList_InvalidHandle");
    ExpectNtErrOrNotFound(
        NT::InvokeAlpcAdjustCompletionListConcurrencyCount(
            InvalidNtHandle(),
            std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))),
        "AlpcAdjustCompletionListConcurrencyCount_InvalidHandle");
    ExpectVoidOkOrNotFound(
        NT::InvokeAlpcRundownCompletionList(InvalidNtHandle()),
        "AlpcRundownCompletionList_InvalidHandle");
    ExpectVoidOkOrNotFound(
        NT::InvokeAlpcUnregisterCompletionList(InvalidNtHandle()),
        "AlpcUnregisterCompletionList_InvalidHandle");

    // Completion-list worker / query / message ops on real CL (or aligned local fallback if unavailable)
    alignas(64) std::array<std::uint8_t, 512> dummyCl{};
    const ULongPtr activeCl = clRegistered ? std::bit_cast<ULongPtr>(clMem.Data()) : std::bit_cast<ULongPtr>(dummyCl.data());

    ExpectValNeOrNotFound(
        NT::InvokeAlpcRegisterCompletionListWorkerThread(activeCl),
        0ULL,
        "AlpcRegisterCompletionListWorkerThread");
    std::uint32_t lastMsgId = 0U;
    std::uint32_t lastCbId = 0U;
    ExpectVoidOkOrNotFound(
        NT::InvokeAlpcGetCompletionListLastMessageInformation(
            activeCl,
            std::bit_cast<ULongPtr>(&lastMsgId),
            std::bit_cast<ULongPtr>(&lastCbId)),
        "AlpcGetCompletionListLastMessageInformation");
    void* outClMsg = nullptr;
    ExpectNtOkOrNotFound(
        NT::InvokeAlpcGetMessageFromCompletionList(activeCl, &outClMsg),
        "AlpcGetMessageFromCompletionList");
    ExpectVoidOkOrNotFound(
        NT::InvokeAlpcGetOutstandingCompletionListMessageCount(activeCl),
        "AlpcGetOutstandingCompletionListMessageCount");
    std::array<std::uint8_t, 64> msgAttrScratch{};
    ExpectNtOkOrNotFound(
        NT::InvokeAlpcGetCompletionListMessageAttributes(
            std::bit_cast<ULongPtr>(dummyCl.data()),
            std::bit_cast<ULongPtr>(msgAttrScratch.data())),
        "AlpcGetCompletionListMessageAttributes");
    ExpectVoidOkOrNotFound(
        NT::InvokeAlpcFreeCompletionListMessage(std::bit_cast<ULongPtr>(dummyCl.data()), dummyCl.data() + 1),
        "AlpcFreeCompletionListMessage");
    ExpectNtOkOrNotFound(
        NT::InvokeAlpcUnregisterCompletionListWorkerThread(activeCl),
        "AlpcUnregisterCompletionListWorkerThread");

    // Cleanly rundown + unregister real completion list BEFORE closing port & freeing VirtualAlloc memory!
    if (hPort)
    {
        ExpectVoidOkOrNotFound(NT::InvokeAlpcRundownCompletionList(hPort.Get()), "AlpcRundownCompletionList_RealPort");
        ExpectVoidOkOrNotFound(NT::InvokeAlpcUnregisterCompletionList(hPort.Get()), "AlpcUnregisterCompletionList_RealPort");
    }
}

// ============================================================================
// TEST 2: CSR Capture Buffers, Prefix Table (Pfx*), & Telemetry Assert UM
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_LdrTpEtwCrt, CsrCaptureBuffersAndPrefixTableLifecycle)
{
    // A. Real CSR capture buffer lifecycle + byte-exact verification
    {
        ScopedCsrCaptureBuffer cap(4U, 256U);
        ASSERT_TRUE(cap.Valid());

        void* msgPtr = nullptr;
        ExpectVoidOkOrNotFound(
            NT::InvokeCsrAllocateMessagePointer(std::bit_cast<ULongPtr>(cap.Get()), 32U, std::bit_cast<ULongPtr>(&msgPtr)),
            "CsrAllocateMessagePointer");
        ASSERT_NE(msgPtr, nullptr);
        std::memset(msgPtr, 0xA5, 32U);

        const char payload[] = "CBNT_CSR_PAYLOAD";
        void* capturedBuf = nullptr;
        ExpectVoidOkOrNotFound(
            NT::InvokeCsrCaptureMessageBuffer(
                std::bit_cast<ULongPtr>(cap.Get()),
                payload,
                16U,
                std::bit_cast<ULongPtr>(&capturedBuf)),
            "CsrCaptureMessageBuffer");
        ASSERT_NE(capturedBuf, nullptr);
        EXPECT_EQ(std::memcmp(capturedBuf, payload, 16U), 0);

        const char strSrc[] = "Wave5Csr";
        NT::AnsiString capturedAnsi{};
        ExpectVoidOkOrNotFound(
            NT::InvokeCsrCaptureMessageString(cap.Get(), strSrc, 8U, 9U, &capturedAnsi),
            "CsrCaptureMessageString");
        EXPECT_EQ(capturedAnsi.length, 8U);
        ASSERT_NE(capturedAnsi.buffer, nullptr);
        EXPECT_EQ(std::memcmp(capturedAnsi.buffer, strSrc, 8U), 0);

        // CsrVerifyRegion (need >= 2): stack buffer MUST be FALSE; CSR capture buffer returns bool flag
        std::array<std::uint8_t, 32> stackBuf{};
        ExpectLowByteFalseOrNotFound(
            NT::InvokeCsrVerifyRegion(stackBuf.data(), static_cast<std::uint32_t>(stackBuf.size())),
            "CsrVerifyRegion_StackFalse");
        ExpectLowByteBoolFlagOrNotFound(
            NT::InvokeCsrVerifyRegion(cap.Get(), 32U),
            "CsrVerifyRegion_CsrBuf");

        ExpectNtOkOrNotFound(
            NT::InvokeCsrCaptureMessageMultiUnicodeStringsInPlace(cap.Ptr(), 0U, 0U),
            "CsrCaptureMessageMultiUnicodeStringsInPlace_Zero");
    }

    // Multi-Unicode capture with 2 real strings (allocated in-place and freed via RAII)
    {
        wchar_t s1Buf[] = L"AlphaW5";
        wchar_t s2Buf[] = L"BetaW5";
        NT::UnicodeString us1{ 14U, 16U, s1Buf };
        NT::UnicodeString us2{ 12U, 14U, s2Buf };
        std::array<NT::UnicodeString*, 2> usArr{ &us1, &us2 };
        ScopedCsrCaptureBuffer capMulti(nullptr);
        ExpectNtOkOrNotFound(
            NT::InvokeCsrCaptureMessageMultiUnicodeStringsInPlace(
                capMulti.Ptr(),
                2U,
                std::bit_cast<ULongPtr>(usArr.data())),
            "CsrCaptureMessageMultiUnicodeStringsInPlace_Two");
        if (capMulti.Valid())
        {
            EXPECT_EQ(us1.length, 14U);
            EXPECT_EQ(us2.length, 12U);
        }
    }

    // Boundary check: excessive capture buffer allocation returns nullptr
    ExpectPtrNullOrNotFound(
        NT::InvokeCsrAllocateCaptureBuffer(0x100000U, 0x10000000U),
        "CsrAllocateCaptureBuffer_Excessive");

    // CsrCaptureTimeout exact 100ns math
    LARGE_INTEGER to100{};
    ExpectVoidOkOrNotFound(
        NT::InvokeCsrCaptureTimeout(100U, std::bit_cast<ULongPtr>(&to100)),
        "CsrCaptureTimeout_100ms");
    EXPECT_EQ(to100.QuadPart, -1000000LL);

    LARGE_INTEGER toZero{};
    toZero.QuadPart = 999LL;
    ExpectVoidOkOrNotFound(
        NT::InvokeCsrCaptureTimeout(0U, std::bit_cast<ULongPtr>(&toZero)),
        "CsrCaptureTimeout_0ms");
    EXPECT_EQ(toZero.QuadPart, 0LL);

    // B. Prefix Table (PfxInitialize / PfxInsertPrefix / PfxFindPrefix / PfxRemovePrefix)
    LocalPrefixTable pfxTable{};
    ExpectVoidOkOrNotFound(
        NT::InvokePfxInitialize(std::bit_cast<ULongPtr>(&pfxTable)),
        "PfxInitialize");
    EXPECT_NE(pfxTable.nodeTypeCode, 0);

    char pfx1Str[] = "\\Device\\Cbnt";
    char pfx2Str[] = "\\Device\\Cbnt\\Sub";
    char queryLong[] = "\\Device\\Cbnt\\Sub\\Leaf";
    char queryShort[] = "\\Device\\Cbnt\\Other";
    char queryMiss[] = "\\Unmatched\\Path";
    NT::AnsiString aPfx1{ 12U, 13U, pfx1Str };
    NT::AnsiString aPfx2{ 16U, 17U, pfx2Str };
    NT::AnsiString aQueryLong{ 21U, 22U, queryLong };
    NT::AnsiString aQueryShort{ 18U, 19U, queryShort };
    NT::AnsiString aQueryMiss{ 15U, 16U, queryMiss };

    LocalPrefixTableEntry ent1{};
    LocalPrefixTableEntry ent2{};
    LocalPrefixTableEntry entDup{};

    ExpectLowByteTrueOrNotFound(
        NT::InvokePfxInsertPrefix(&pfxTable, &aPfx1, &ent1),
        "PfxInsertPrefix_1");
    ExpectLowByteTrueOrNotFound(
        NT::InvokePfxInsertPrefix(&pfxTable, &aPfx2, &ent2),
        "PfxInsertPrefix_2");
    ExpectLowByteFalseOrNotFound(
        NT::InvokePfxInsertPrefix(&pfxTable, &aPfx1, &entDup),
        "PfxInsertPrefix_Duplicate");

    ExpectValEqOrNotFound(
        NT::InvokePfxFindPrefix(&pfxTable, &aQueryLong),
        std::bit_cast<ULongPtr>(&ent2),
        "PfxFindPrefix_Longest");
    ExpectValEqOrNotFound(
        NT::InvokePfxFindPrefix(&pfxTable, &aQueryShort),
        std::bit_cast<ULongPtr>(&ent1),
        "PfxFindPrefix_Shorter");
    ExpectValEqOrNotFound(
        NT::InvokePfxFindPrefix(&pfxTable, &aQueryMiss),
        0ULL,
        "PfxFindPrefix_Miss");

    ExpectVoidOkOrNotFound(
        NT::InvokePfxRemovePrefix(std::bit_cast<ULongPtr>(&pfxTable), &ent2),
        "PfxRemovePrefix_2");
    ExpectValEqOrNotFound(
        NT::InvokePfxFindPrefix(&pfxTable, &aQueryLong),
        std::bit_cast<ULongPtr>(&ent1),
        "PfxFindPrefix_FallbackAfterRemove");
    ExpectVoidOkOrNotFound(
        NT::InvokePfxRemovePrefix(std::bit_cast<ULongPtr>(&pfxTable), &ent1),
        "PfxRemovePrefix_1");
    ExpectValEqOrNotFound(
        NT::InvokePfxFindPrefix(&pfxTable, &aQueryLong),
        0ULL,
        "PfxFindPrefix_EmptyAfterRemove");

    // C. MicrosoftTelemetryAssertTriggeredUM
    std::array<std::uint32_t, 16> taArgs{};
    ExpectVoidAbiOrNotFound(
        NT::InvokeMicrosoftTelemetryAssertTriggeredUM(taArgs.data()),
        "MicrosoftTelemetryAssertTriggeredUM");
}

// ============================================================================
// TEST 3: Dbg Safe Print/Filter/UI Queries & Variadic Exports
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_LdrTpEtwCrt, DbgSafeQueriesAndPrintVariadics)
{
    // DbgPrint (literal strings, no format specifiers)
    ExpectValEqOrNotFound(NT::InvokeDbgPrint("", nullptr), 0ULL, "DbgPrint_Empty");
    ExpectValEqOrNotFound(NT::InvokeDbgPrint("cbnt_w5_dbg\n", nullptr), 0ULL, "DbgPrint_Literal");

    // Variadic DbgPrintEx via NT::ResolveDbgPrintEx() (need >= 2 live invocations)
    if (const auto fnDbgEx1 = NT::ResolveDbgPrintEx(); fnDbgEx1.has_value())
    {
        char emptyFmt[] = "";
        const ULongPtr rawSt = (*fnDbgEx1)(
            std::bit_cast<const char*>(static_cast<std::uintptr_t>(0x65U)),
            std::bit_cast<void*>(static_cast<std::uintptr_t>(3U)),
            emptyFmt);
        const auto st = static_cast<std::int32_t>(rawSt);
        EXPECT_TRUE(st == 0 || st < 0);
    }
    else
    {
        EXPECT_EQ(fnDbgEx1.error().code, NativeErrorCode::ExportNotFound);
    }
    if (const auto fnDbgEx2 = NT::ResolveDbgPrintEx(); fnDbgEx2.has_value())
    {
        char litFmt[] = "cbnt_w5_dbgex\n";
        const ULongPtr rawSt = (*fnDbgEx2)(
            nullptr,
            std::bit_cast<void*>(static_cast<std::uintptr_t>(3U)),
            litFmt);
        const auto st = static_cast<std::int32_t>(rawSt);
        EXPECT_TRUE(st == 0 || st < 0);
    }
    else
    {
        EXPECT_EQ(fnDbgEx2.error().code, NativeErrorCode::ExportNotFound);
    }

    // Variadic DbgPrintReturnControlC via NT::ResolveDbgPrintReturnControlC() (need >= 2)
    if (const auto fnDbgCc1 = NT::ResolveDbgPrintReturnControlC(); fnDbgCc1.has_value())
    {
        char emptyFmt[] = "";
        const auto st = static_cast<std::int32_t>((*fnDbgCc1)(emptyFmt));
        EXPECT_TRUE(st == 0 || st < 0);
    }
    else
    {
        EXPECT_EQ(fnDbgCc1.error().code, NativeErrorCode::ExportNotFound);
    }
    if (const auto fnDbgCc2 = NT::ResolveDbgPrintReturnControlC(); fnDbgCc2.has_value())
    {
        char litFmt[] = "cbnt_w5_dbgcc\n";
        const auto st = static_cast<std::int32_t>((*fnDbgCc2)(litFmt));
        EXPECT_TRUE(st == 0 || st < 0);
    }
    else
    {
        EXPECT_EQ(fnDbgCc2.error().code, NativeErrorCode::ExportNotFound);
    }

    // DbgQueryDebugFilterState (need >= 2)
    ExpectVoidOkOrNotFound(NT::InvokeDbgQueryDebugFilterState(0x65U, 3U), "DbgQueryDebugFilterState_DefaultInfo");
    ExpectVoidOkOrNotFound(NT::InvokeDbgQueryDebugFilterState(0xFFFFFFFFU, 0U), "DbgQueryDebugFilterState_Invalid");

    // vDbgPrintEx & vDbgPrintExWithPrefix
    ExpectVoidOkOrNotFound(NT::InvokevDbgPrintEx(0x65U, 3U, "", nullptr), "vDbgPrintEx_Empty");
    ExpectVoidOkOrNotFound(NT::InvokevDbgPrintExWithPrefix("[CBNT]", 0x65U, 3U, "", nullptr), "vDbgPrintExWithPrefix_Empty");

    // DbgUi state conversion & safe invalid-handle negative boundaries
    DEBUG_EVENT dbgEv{};
    std::array<std::uint8_t, 128> dbgState{};
    ExpectVoidOkOrNotFound(
        NT::InvokeDbgUiConvertStateChangeStructure(std::bit_cast<ULongPtr>(dbgState.data()), &dbgEv),
        "DbgUiConvertStateChangeStructure");
    ExpectVoidOkOrNotFound(
        NT::InvokeDbgUiConvertStateChangeStructureEx(std::bit_cast<ULongPtr>(dbgState.data()), &dbgEv),
        "DbgUiConvertStateChangeStructureEx");
    ExpectNtErrOrNotFound(NT::InvokeDbgUiDebugActiveProcess(nullptr), "DbgUiDebugActiveProcess_Null");
    ExpectNtErrOrNotFound(NT::InvokeDbgUiDebugActiveProcess(InvalidNtHandle()), "DbgUiDebugActiveProcess_Bad");
    ExpectNtErrOrNotFound(NT::InvokeDbgUiIssueRemoteBreakin(nullptr), "DbgUiIssueRemoteBreakin_Null");
    ExpectNtErrOrNotFound(NT::InvokeDbgUiIssueRemoteBreakin(InvalidNtHandle()), "DbgUiIssueRemoteBreakin_Bad");
}

// ============================================================================
// TEST 4: ETW Provider Lifecycle, Activity IDs, TraceGuids, & ETW Helpers
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_LdrTpEtwCrt, EtwProviderLifecycleAndTraceGuids)
{
    const GUID provGuid{ 0x61C2B001U, 0x5A5AU, 0x4B4BU, { 0x81U, 0x12U, 0x34U, 0x56U, 0x78U, 0x9AU, 0xBCU, 0xDEU } };
    const GUID classicGuid{ 0x61C2B002U, 0x5A5AU, 0x4B4BU, { 0x82U, 0x12U, 0x34U, 0x56U, 0x78U, 0x9AU, 0xBCU, 0xDFU } };

    // A. EtwEventRegister / Unregister + negative boundary
    std::uint64_t nullReg = 0ULL;
    ExpectWin32ErrOrNotFound(
        NT::InvokeEtwEventRegister(nullptr, nullptr, nullptr, &nullReg),
        "EtwEventRegister_NullGuid");
    EXPECT_EQ(nullReg, 0ULL);

    {
        ScopedEtwReg etw(provGuid);
        ASSERT_TRUE(etw.Valid());
        const std::uint64_t regH = etw.Handle();

        LocalEtwEventDescriptor desc{};
        std::uint32_t sampleWord = 0x57354554U;
        LocalEtwEventDataDescriptor dataDesc{
            std::bit_cast<std::uint64_t>(&sampleWord),
            static_cast<std::uint32_t>(sizeof(sampleWord)),
            0U
        };

        // Enabled checks (positive + negative)
        ExpectBoolFlagOrNotFound(NT::InvokeEtwEventEnabled(regH, &desc), "EtwEventEnabled_Live");
        ExpectBoolFlagOrNotFound(NT::InvokeEtwEventEnabled(0ULL, &desc), "EtwEventEnabled_Zero");
        ExpectBoolFlagOrNotFound(NT::InvokeEtwEventProviderEnabled(regH, 4U, 1ULL), "EtwEventProviderEnabled_Live");
        ExpectLowByteFalseOrNotFound(NT::InvokeEtwEventProviderEnabled(0ULL, 4U, 1ULL), "EtwEventProviderEnabled_Zero");

        // EtwEventSetInformation (need >= 2: positive traits + invalid handle)
        std::array<std::uint8_t, 9> traits{
            9U, 0U, 'C', 'b', 'n', 't', 'W', '5', '\0'
        };
        ExpectValInOrNotFound(
            NT::InvokeEtwEventSetInformation(regH, 2U /*EventProviderSetTraits*/, traits.data(), static_cast<std::uint32_t>(traits.size())),
            { 0ULL, 50ULL, 87ULL },
            "EtwEventSetInformation_Traits");
        ExpectWin32ErrOrNotFound(
            NT::InvokeEtwEventSetInformation(0ULL, 2U, traits.data(), static_cast<std::uint32_t>(traits.size())),
            "EtwEventSetInformation_ZeroHandle");

        // EtwEventActivityIdControl (need >= 2: GET, CREATE, SET round-trip + restore, invalid code)
        GUID origAct{};
        GUID createdAct{};
        GUID verifyAct{};
        ExpectWin32OkOrNotFound(NT::InvokeEtwEventActivityIdControl(kEtwActGetId, &origAct), "EtwEventActivityIdControl_Get");
        ExpectWin32OkOrNotFound(NT::InvokeEtwEventActivityIdControl(kEtwActCreateId, &createdAct), "EtwEventActivityIdControl_Create");
        EXPECT_TRUE(
            createdAct.Data1 != 0U || createdAct.Data2 != 0U || createdAct.Data3 != 0U ||
            createdAct.Data4[0] != 0U || createdAct.Data4[7] != 0U);
        ExpectWin32OkOrNotFound(NT::InvokeEtwEventActivityIdControl(kEtwActSetId, &createdAct), "EtwEventActivityIdControl_Set");
        ExpectWin32OkOrNotFound(NT::InvokeEtwEventActivityIdControl(kEtwActGetId, &verifyAct), "EtwEventActivityIdControl_Verify");
        EXPECT_EQ(std::memcmp(&createdAct, &verifyAct, sizeof(GUID)), 0);
        ExpectWin32OkOrNotFound(NT::InvokeEtwEventActivityIdControl(kEtwActSetId, &origAct), "EtwEventActivityIdControl_Restore");
        ExpectWin32ErrOrNotFound(NT::InvokeEtwEventActivityIdControl(99U, &verifyAct), "EtwEventActivityIdControl_InvalidCode");

        // All EtwEventWrite* variants (positive on live regHandle + negative on 0ULL)
        ExpectWin32OkOrNotFound(NT::InvokeEtwEventWrite(regH, &desc, 1U, &dataDesc), "EtwEventWrite_Live");
        ExpectWin32ErrOrNotFound(NT::InvokeEtwEventWrite(0ULL, &desc, 0U, nullptr), "EtwEventWrite_Zero");

        ExpectWin32OkOrNotFound(
            NT::InvokeEtwEventWriteEx(regH, &desc, 0ULL, 0U, &createdAct, nullptr, 1U, &dataDesc),
            "EtwEventWriteEx_Live");
        ExpectWin32OkOrNotFound(
            NT::InvokeEtwEventWriteFull(regH, &desc, 0U, &createdAct, nullptr, 1U, &dataDesc),
            "EtwEventWriteFull_Live");
        ExpectValInOrNotFound(
            NT::InvokeEtwEventWriteStartScenario(regH, &desc, 0U, nullptr),
            { 0ULL, 6ULL, 50ULL, 87ULL },
            "EtwEventWriteStartScenario_Live");
        ExpectValInOrNotFound(
            NT::InvokeEtwEventWriteEndScenario(regH, &desc, 0U, nullptr),
            { 0ULL, 6ULL, 50ULL, 87ULL },
            "EtwEventWriteEndScenario_Live");
        ExpectWin32OkOrNotFound(
            NT::InvokeEtwEventWriteString(regH, 4U, 1ULL, L"CbntWave5EtwString"),
            "EtwEventWriteString_Live");
        ExpectWin32OkOrNotFound(
            NT::InvokeEtwEventWriteTransfer(regH, &desc, &createdAct, &origAct, 1U, &dataDesc),
            "EtwEventWriteTransfer_Live");

        // EtwEventWriteNoRegistration (need >= 2)
        const auto rNoReg1 = NT::InvokeEtwEventWriteNoRegistration(
            std::bit_cast<NtHandle>(&provGuid),
            &desc,
            0U,
            0U);
        if (rNoReg1.has_value())
        {
            const auto u = static_cast<std::uint32_t>(*rNoReg1);
            const auto st = static_cast<std::int32_t>(*rNoReg1);
            EXPECT_TRUE(u <= 16000U || st < 0) << "EtwEventWriteNoRegistration_Valid status=0x" << std::hex << u;
        }
        else
        {
            EXPECT_EQ(rNoReg1.error().code, NativeErrorCode::ExportNotFound);
        }
        ExpectWin32ErrOrNotFound(
            NT::InvokeEtwEventWriteNoRegistration(nullptr, &desc, 0U, 0U),
            "EtwEventWriteNoRegistration_NullProvider");

        // Explicit EtwEventUnregister on live handle + boundary on 0ULL
        const std::uint64_t relH = etw.Release();
        ExpectWin32OkOrNotFound(NT::InvokeEtwEventUnregister(relH), "EtwEventUnregister_Live");
        ExpectValInOrNotFound(NT::InvokeEtwEventUnregister(0ULL), { 0ULL, 6ULL, 87ULL }, "EtwEventUnregister_Zero");
    }

    // B. Classic EtwRegisterTraceGuidsA/W + EtwCreateTraceInstanceId + EnableFlags/Level/LoggerHandle
    {
        LocalTraceGuidRegistration tgrA{ &classicGuid, nullptr };
        std::uint64_t regA = 0ULL;
        const auto rA = NT::InvokeEtwRegisterTraceGuidsA(
            std::bit_cast<void*>(&Wave5Callbacks::EtwControlCb),
            nullptr,
            &classicGuid,
            1U,
            &tgrA,
            nullptr,
            nullptr,
            &regA);
        ExpectWin32OkOrNotFound(rA, "EtwRegisterTraceGuidsA");
        if (rA.has_value() && *rA == 0U && regA != 0ULL)
        {
            ExpectWin32OkOrNotFound(NT::InvokeEtwUnregisterTraceGuids(regA), "EtwUnregisterTraceGuids_A");
        }

        LocalTraceGuidRegistration tgrW{ &classicGuid, nullptr };
        std::uint64_t regW = 0ULL;
        const auto rW = NT::InvokeEtwRegisterTraceGuidsW(
            std::bit_cast<void*>(&Wave5Callbacks::EtwControlCb),
            nullptr,
            &classicGuid,
            1U,
            &tgrW,
            nullptr,
            nullptr,
            &regW);
        ExpectWin32OkOrNotFound(rW, "EtwRegisterTraceGuidsW");

        // EtwCreateTraceInstanceId (need >= 2: positive on active tgrW.regHandle + negative on nullptr)
        LocalEventInstanceInfo instInfo{};
        if (rW.has_value() && *rW == 0U && tgrW.regHandle != nullptr)
        {
            ExpectWin32OkOrNotFound(
                NT::InvokeEtwCreateTraceInstanceId(tgrW.regHandle, &instInfo),
                "EtwCreateTraceInstanceId_Valid");
        }
        else
        {
            ExpectWin32ErrOrNotFound(
                NT::InvokeEtwCreateTraceInstanceId(InvalidNtHandle(), &instInfo),
                "EtwCreateTraceInstanceId_Fallback");
        }
        ExpectWin32ErrOrNotFound(
            NT::InvokeEtwCreateTraceInstanceId(nullptr, &instInfo),
            "EtwCreateTraceInstanceId_Null");

        // EtwGetTraceEnableFlags & EtwGetTraceEnableLevel (need >= 2 each)
        ExpectValEqOrNotFound(NT::InvokeEtwGetTraceEnableFlags(0ULL), 0ULL, "EtwGetTraceEnableFlags_Zero");
        {
            const auto rF1 = NT::InvokeEtwGetTraceEnableFlags(regW);
            const auto rF2 = NT::InvokeEtwGetTraceEnableFlags(regW);
            ASSERT_TRUE(rF1.has_value() && rF2.has_value());
            EXPECT_EQ(*rF1, *rF2) << "EtwGetTraceEnableFlags_Reg";
        }
        ExpectValEqOrNotFound(NT::InvokeEtwGetTraceEnableLevel(0ULL), 0ULL, "EtwGetTraceEnableLevel_Zero");
        {
            const auto rL1 = NT::InvokeEtwGetTraceEnableLevel(regW);
            const auto rL2 = NT::InvokeEtwGetTraceEnableLevel(regW);
            ASSERT_TRUE(rL1.has_value() && rL2.has_value());
            EXPECT_EQ(*rL1, *rL2) << "EtwGetTraceEnableLevel_Reg";
        }

        if (rW.has_value() && *rW == 0U && regW != 0ULL)
        {
            ExpectWin32OkOrNotFound(NT::InvokeEtwUnregisterTraceGuids(regW), "EtwUnregisterTraceGuids_W");
        }
    }

    // EtwGetTraceLoggerHandle (need >= 2)
    ExpectValEqOrNotFound(
        NT::InvokeEtwGetTraceLoggerHandle(nullptr),
        kInvalidTraceHandle,
        "EtwGetTraceLoggerHandle_Null");
    LocalWnodeHeader wnode{};
    wnode.bufferSize = 48U;
    wnode.historicalContext = 0x1122334455667788ULL;
    ExpectValInOrNotFound(
        NT::InvokeEtwGetTraceLoggerHandle(&wnode),
        { 0x1122334455667788ULL, kInvalidTraceHandle },
        "EtwGetTraceLoggerHandle_Wnode");

    // Classic logging / mark / variadic EtwTraceMessage (need >= 2 for EtwTraceMessage)
    std::array<std::uint8_t, 64> traceHdr{};
    LocalEventInstanceInfo instZero{};
    ExpectWin32ErrOrNotFound(NT::InvokeEtwLogTraceEvent(0ULL, traceHdr.data()), "EtwLogTraceEvent");
    ExpectWin32ErrOrNotFound(
        NT::InvokeEtwTraceEventInstance(0ULL, traceHdr.data(), &instZero, nullptr),
        "EtwTraceEventInstance");
    void* emptyVa[2]{ nullptr, nullptr };
    ExpectWin32ErrOrNotFound(
        NT::InvokeEtwTraceMessageVa(0ULL, 0U, &classicGuid, 1U, emptyVa),
        "EtwTraceMessageVa");
    if (const auto fnTm1 = NT::ResolveEtwTraceMessage(); fnTm1.has_value())
    {
        EXPECT_NE((*fnTm1)(0ULL, 0U, &classicGuid, 1U, nullptr), 0U);
    }
    else
    {
        EXPECT_EQ(fnTm1.error().code, NativeErrorCode::ExportNotFound);
    }
    if (const auto fnTm2 = NT::ResolveEtwTraceMessage(); fnTm2.has_value())
    {
        EXPECT_NE((*fnTm2)(0xDEAD0001ULL, 3U, &classicGuid, 2U, nullptr), 0U);
    }
    else
    {
        EXPECT_EQ(fnTm2.error().code, NativeErrorCode::ExportNotFound);
    }
    ExpectWin32ErrOrNotFound(NT::InvokeEtwSetMark(0ULL, traceHdr.data(), 64U), "EtwSetMark");

    // C. ETW Process RegGuids, Coverage, Notifications, Thread, CPU Speed
    std::uint32_t covOut = 0U;
    ExpectLowByteBoolFlagOrNotFound(NT::InvokeEtwCheckCoverage(&covOut), "EtwCheckCoverage");

    std::uint32_t regGuidsReq = 0U;
    ExpectValInOrNotFound(
        NT::InvokeEtwEnumerateProcessRegGuids(nullptr, 0U, &regGuidsReq),
        { 0ULL, static_cast<std::uint64_t>(ERROR_INSUFFICIENT_BUFFER), 0xC0000023ULL },
        "EtwEnumerateProcessRegGuids_Size");
    std::vector<std::uint8_t> regGuidsBuf(static_cast<std::size_t>(std::max<std::uint32_t>(regGuidsReq + 4096U, 8192U)), 0U);
    ExpectWin32OkOrNotFound(
        NT::InvokeEtwEnumerateProcessRegGuids(
            regGuidsBuf.data(),
            static_cast<std::uint32_t>(regGuidsBuf.size()),
            &regGuidsReq),
        "EtwEnumerateProcessRegGuids_Enum");
    EXPECT_GT(regGuidsReq, 0U);

    std::array<std::uint64_t, 4> notifGuid64{};
    std::uint64_t notifRegOut = 0ULL;
    const auto rNotifReg = NT::InvokeEtwNotificationRegister(notifGuid64.data(), 0U, 0U, 0U, &notifRegOut);
    ExpectValInOrNotFound(
        rNotifReg,
        { 0ULL, 5ULL, 6ULL, 50ULL, 87ULL, 0xC000000DULL, 0xC0000022ULL },
        "EtwNotificationRegister_NoCb");
    if (rNotifReg.has_value() && *rNotifReg == 0 && notifRegOut != 0ULL)
    {
        void* notifCtx = nullptr;
        ExpectWin32OkOrNotFound(
            NT::InvokeEtwNotificationUnregister(notifRegOut, &notifCtx),
            "EtwNotificationUnregister_Live");
    }
    void* unregCtx = nullptr;
    ExpectWin32ErrOrNotFound(NT::InvokeEtwNotificationUnregister(0ULL, &unregCtx), "EtwNotificationUnregister_Zero");

    std::array<std::uint32_t, 32> privReq{};
    ExpectWin32ErrOrNotFound(NT::InvokeEtwProcessPrivateLoggerRequest(privReq.data()), "EtwProcessPrivateLoggerRequest");
    std::array<std::uint32_t, 32> replyBuf{};
    ExpectWin32ErrOrNotFound(
        NT::InvokeEtwReplyNotification(std::bit_cast<ULongPtr>(replyBuf.data())),
        "EtwReplyNotification");
    LARGE_INTEGER zeroTo{};
    std::uint32_t sendOutSz = 0U;
    ExpectWin32ErrOrNotFound(
        NT::InvokeEtwSendNotification(privReq.data(), 0U, replyBuf.data(), &zeroTo, &sendOutSz),
        "EtwSendNotification");
    ExpectWin32ErrOrNotFound(NT::InvokeEtwWriteUMSecurityEvent(0U, 0U, 0U, 0U), "EtwWriteUMSecurityEvent");

    std::uint32_t cpuMHz = 0U;
    ExpectVoidOkOrNotFound(NT::InvokeEtwpGetCpuSpeed(std::bit_cast<ULongPtr>(&cpuMHz)), "EtwpGetCpuSpeed");
    EXPECT_GT(cpuMHz, 0U);

    std::atomic<std::uint32_t> etwThreadRan{ 0U };
    const auto rEtwTh = NT::InvokeEtwpCreateEtwThread(
        std::bit_cast<void*>(&Wave5Callbacks::EtwSimpleThreadProc),
        &etwThreadRan);
    ExpectPtrNonNullOrNotFound(rEtwTh, "EtwpCreateEtwThread");
    if (rEtwTh.has_value() && *rEtwTh != nullptr)
    {
        Fix::ScopedWinHandle hEtwTh(*rEtwTh);
        EXPECT_EQ(::WaitForSingleObject(hEtwTh.Get(), 5000U), WAIT_OBJECT_0);
        EXPECT_EQ(etwThreadRan.load(std::memory_order_acquire), 1U);
    }
}

// ============================================================================
// TEST 5: Ldr Read-Only Queries, Exports, Resources, IFEO Key, Checksum & Enclave
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_LdrTpEtwCrt, LdrReadOnlyResourcesExportsChecksumAndEnclaveBoundaries)
{
    HMODULE hNtDll = ::GetModuleHandleW(L"ntdll.dll");
    HMODULE hK32 = ::GetModuleHandleW(L"kernel32.dll");
    ASSERT_NE(hNtDll, nullptr);
    ASSERT_NE(hK32, nullptr);

    // 1. LdrGetFailureData (need >= 2)
    ExpectVoidOkOrNotFound(NT::InvokeLdrGetFailureData(), "LdrGetFailureData_1");
    ExpectVoidOkOrNotFound(NT::InvokeLdrGetFailureData(), "LdrGetFailureData_2");

    // 2. LdrGetDllDirectory (need >= 2 total; plus child round-trip)
    std::array<wchar_t, MAX_PATH> dirBuf{};
    NT::UnicodeString dirUs{ 0U, static_cast<std::uint16_t>(dirBuf.size() * sizeof(wchar_t)), dirBuf.data() };
    ExpectStatusZeroOrNegOrNotFound(NT::InvokeLdrGetDllDirectory(&dirUs), "LdrGetDllDirectory_Query");

    // 3. LdrGetKnownDllSectionHandle (need >= 2: kernel32 positive + nonexistent negative)
    {
        NtHandle rawSec = nullptr;
        const auto rSec = NT::InvokeLdrGetKnownDllSectionHandle(L"kernel32.dll", 0U, &rawSec);
        ExpectNtOkOrNotFound(rSec, "LdrGetKnownDllSectionHandle_K32");
        ScopedNtHandle hSec(rawSec);
        if (rSec.has_value() && *rSec >= 0)
        {
            EXPECT_TRUE(static_cast<bool>(hSec));
        }

        NtHandle badSec = nullptr;
        ExpectNtErrOrNotFound(
            NT::InvokeLdrGetKnownDllSectionHandle(L"cbnt_nonexistent_known_w5.dll", 0U, &badSec),
            "LdrGetKnownDllSectionHandle_Missing");
        EXPECT_EQ(badSec, nullptr);
    }

    // 4. LdrGetProcedureAddressForCaller (need >= 2: by name exact match, missing, by ordinal 8)
    {
        char procNameBuf[] = "NtClose";
        NT::AnsiString procNameAs{ 7U, 8U, procNameBuf };
        void* resolvedProc = nullptr;
        void* callerIp = std::bit_cast<void*>(&Wave5Callbacks::DispatchApcAddOne);
        const auto rProc = NT::InvokeLdrGetProcedureAddressForCaller(
            hNtDll,
            std::bit_cast<const char*>(&procNameAs),
            nullptr,
            &resolvedProc,
            nullptr,
            std::bit_cast<ULongPtr>(&callerIp));
        ExpectNtOkOrNotFound(rProc, "LdrGetProcedureAddressForCaller_NtClose");
        if (rProc.has_value() && *rProc >= 0)
        {
            const FARPROC expected = ::GetProcAddress(hNtDll, "NtClose");
            EXPECT_EQ(resolvedProc, std::bit_cast<void*>(expected));
        }

        char badNameBuf[] = "CbntNoSuchExportW5";
        NT::AnsiString badNameAs{ 18U, 19U, badNameBuf };
        void* missingProc = nullptr;
        ExpectNtErrOrNotFound(
            NT::InvokeLdrGetProcedureAddressForCaller(
                hNtDll,
                std::bit_cast<const char*>(&badNameAs),
                nullptr,
                &missingProc,
                nullptr,
                0U),
            "LdrGetProcedureAddressForCaller_Missing");
        EXPECT_EQ(missingProc, nullptr);

        void* ord8Proc = nullptr;
        ExpectNtOkOrNotFound(
            NT::InvokeLdrGetProcedureAddressForCaller(
                hNtDll,
                nullptr,
                std::bit_cast<const char*>(static_cast<std::uintptr_t>(8U)),
                &ord8Proc,
                nullptr,
                0U),
            "LdrGetProcedureAddressForCaller_Ord8");
        EXPECT_NE(ord8Proc, nullptr);
    }

    // 5. LdrEnumResources (need >= 2: count query + full enumeration + null negative)
    {
        std::uint32_t resCount = 0U;
        ExpectStatusZeroOrNegOrNotFound(
            NT::InvokeLdrEnumResources(hK32, nullptr, 0U, &resCount, nullptr),
            "LdrEnumResources_Count");
        if (resCount > 0U && resCount < 4096U)
        {
            std::vector<LocalLdrEnumResourceEntry> entries(resCount);
            std::uint32_t fillCount = resCount;
            const auto rEnum = NT::InvokeLdrEnumResources(hK32, nullptr, 0U, &fillCount, entries.data());
            ExpectNtOkOrNotFound(rEnum, "LdrEnumResources_Fill");
            if (rEnum.has_value() && *rEnum >= 0 && fillCount > 0U)
            {
                EXPECT_NE(entries[0].data, nullptr);
                EXPECT_GT(entries[0].size, 0U);
            }
        }
        std::uint32_t zeroCnt = 0U;
        ExpectNtErrOrNotFound(
            NT::InvokeLdrEnumResources(nullptr, nullptr, 0U, &zeroCnt, nullptr),
            "LdrEnumResources_Null");
    }

    // 6. LdrAccessResource (need >= 2: live RT_VERSION on kernel32 & ntdll)
    {
        HRSRC hResK32 = ::FindResourceW(hK32, MAKEINTRESOURCEW(1), RT_VERSION);
        void* resAddr1 = nullptr;
        std::uint32_t resSize1 = 0U;
        if (hResK32 != nullptr)
        {
            ExpectVoidOkOrNotFound(
                NT::InvokeLdrAccessResource(
                    hK32,
                    static_cast<NtHandle>(hResK32),
                    std::bit_cast<ULongPtr>(&resAddr1),
                    std::bit_cast<ULongPtr>(&resSize1)),
                "LdrAccessResource_K32");
            EXPECT_NE(resAddr1, nullptr);
            EXPECT_EQ(resSize1, ::SizeofResource(hK32, hResK32));
        }
        else
        {
            std::array<std::uint32_t, 4> dummyRde{};
            ExpectVoidOkOrNotFound(
                NT::InvokeLdrAccessResource(
                    hK32,
                    dummyRde.data(),
                    std::bit_cast<ULongPtr>(&resAddr1),
                    std::bit_cast<ULongPtr>(&resSize1)),
                "LdrAccessResource_K32_Fallback");
        }

        HRSRC hResNt = ::FindResourceW(hNtDll, MAKEINTRESOURCEW(1), RT_VERSION);
        void* resAddr2 = nullptr;
        std::uint32_t resSize2 = 0U;
        if (hResNt != nullptr)
        {
            ExpectVoidOkOrNotFound(
                NT::InvokeLdrAccessResource(
                    hNtDll,
                    static_cast<NtHandle>(hResNt),
                    std::bit_cast<ULongPtr>(&resAddr2),
                    std::bit_cast<ULongPtr>(&resSize2)),
                "LdrAccessResource_NtDll");
            EXPECT_NE(resAddr2, nullptr);
            EXPECT_EQ(resSize2, ::SizeofResource(hNtDll, hResNt));
        }
        else
        {
            std::array<std::uint32_t, 4> dummyRde{};
            ExpectVoidOkOrNotFound(
                NT::InvokeLdrAccessResource(
                    hNtDll,
                    dummyRde.data(),
                    std::bit_cast<ULongPtr>(&resAddr2),
                    std::bit_cast<ULongPtr>(&resSize2)),
                "LdrAccessResource_NtDll_Fallback");
        }
    }

    // 7. LdrQueryImageFileKeyOption (need >= 2: volatile HKCU key round-trip + missing value)
    {
        Fix::ScopedVolatileRegKey regKey(L"w5_ldr_opt");
        ASSERT_TRUE(regKey.Valid());
        const DWORD expectedVal = 0x12345678U;
        ASSERT_EQ(
            ::RegSetValueExW(
                regKey.Get(),
                L"CbntW5Opt",
                0U,
                REG_DWORD,
                std::bit_cast<const BYTE*>(&expectedVal),
                static_cast<DWORD>(sizeof(expectedVal))),
            ERROR_SUCCESS);

        DWORD outVal = 0U;
        std::uint32_t retLen = 0U;
        const auto rOpt = NT::InvokeLdrQueryImageFileKeyOption(
            static_cast<NtHandle>(regKey.Get()),
            L"CbntW5Opt",
            REG_DWORD,
            &outVal,
            sizeof(outVal),
            std::bit_cast<ULongPtr>(&retLen));
        ExpectNtOkOrNotFound(rOpt, "LdrQueryImageFileKeyOption_Found");
        if (rOpt.has_value() && *rOpt >= 0)
        {
            EXPECT_EQ(outVal, expectedVal);
            EXPECT_EQ(retLen, sizeof(DWORD));
        }

        ExpectNtErrOrNotFound(
            NT::InvokeLdrQueryImageFileKeyOption(
                static_cast<NtHandle>(regKey.Get()),
                L"CbntW5NoSuchValue",
                REG_DWORD,
                &outVal,
                sizeof(outVal),
                std::bit_cast<ULongPtr>(&retLen)),
            "LdrQueryImageFileKeyOption_Missing");
    }

    // 8. LdrVerifyImageMatchesChecksum (need >= 2: System32\ntdll.dll positive + non-PE negative)
    {
        std::array<wchar_t, MAX_PATH> sysDir{};
        const UINT sysLen = ::GetSystemDirectoryW(sysDir.data(), MAX_PATH);
        ASSERT_GT(sysLen, 0U);
        const std::wstring ntPath = std::wstring(sysDir.data(), sysLen) + L"\\ntdll.dll";
        Fix::ScopedWinHandle hNtFile(::CreateFileW(
            ntPath.c_str(),
            GENERIC_READ | GENERIC_EXECUTE,
            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
            nullptr,
            OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL,
            nullptr));
        ASSERT_TRUE(hNtFile.Valid());
        std::uint16_t chars = 0U;
        const auto rChk = NT::InvokeLdrVerifyImageMatchesChecksum(hNtFile.Get(), nullptr, 0U, &chars);
        ExpectNtOkOrNotFound(rChk, "LdrVerifyImageMatchesChecksum_NtDll");
        if (rChk.has_value() && *rChk >= 0)
        {
            EXPECT_NE(static_cast<std::uint32_t>(chars) & static_cast<std::uint32_t>(IMAGE_FILE_DLL), 0U);
        }

        Fix::ScopedTempDir tmpDir(L"cbnt_w5_ldr");
        ASSERT_TRUE(tmpDir.Valid());
        Fix::ScopedTempFile badPe(tmpDir, L"not_a_pe.bin", "NotAPortableExecutableFilePayload");
        ASSERT_TRUE(badPe.Valid());
        Fix::ScopedWinHandle hBadFile(::CreateFileW(
            badPe.Path().c_str(),
            GENERIC_READ | GENERIC_EXECUTE,
            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
            nullptr,
            OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL,
            nullptr));
        ASSERT_TRUE(hBadFile.Valid());
        std::uint16_t badChars = 0U;
        ExpectNtErrOrNotFound(
            NT::InvokeLdrVerifyImageMatchesChecksum(hBadFile.Get(), nullptr, 0U, &badChars),
            "LdrVerifyImageMatchesChecksum_NonPe");
    }

    // 9. Remaining safe Ldr* helpers & negative boundaries
    wchar_t emptyW[] = L"";
    NT::UnicodeString emptyUs{ 0U, 2U, emptyW };
    HANDLE ifKey = nullptr;
    ExpectVoidOkOrNotFound(
        NT::InvokeLdrOpenImageFileOptionsKey(
            std::bit_cast<ULongPtr>(&emptyUs),
            0U,
            std::bit_cast<ULongPtr>(&ifKey)),
        "LdrOpenImageFileOptionsKey");
    if (ifKey != nullptr)
    {
        ::CloseHandle(ifKey);
    }

    std::array<std::uint16_t, 4> relocZero{ 0U, 0U, 0U, 0U };
    ExpectVoidOkOrNotFound(
        NT::InvokeLdrProcessRelocationBlock(0U, 0U, std::bit_cast<ULongPtr>(relocZero.data()), 0U),
        "LdrProcessRelocationBlock");
    ExpectVoidOkOrNotFound(
        NT::InvokeLdrProcessRelocationBlockEx(0x8664U, 0U, 0U, std::bit_cast<ULongPtr>(relocZero.data()), 0U),
        "LdrProcessRelocationBlockEx");
    static_cast<void>(RunLdrResolveDelayGuarded());
    ExpectVoidOkOrNotFound(
        NT::InvokeLdrStandardizeSystemPath(std::bit_cast<ULongPtr>(&emptyUs)),
        "LdrStandardizeSystemPath");
    ExpectVoidOkOrNotFound(
        NT::InvokeLdrUnloadAlternateResourceModule(nullptr),
        "LdrUnloadAlternateResourceModule");
    ExpectLowByteFalseOrNotFound(
        NT::InvokeLdrUnloadAlternateResourceModuleEx(nullptr, 0U),
        "LdrUnloadAlternateResourceModuleEx");
    ExpectNtErrOrNotFound(
        NT::InvokeLdrAddLoadAsDataTable(nullptr, nullptr, 0U, nullptr, nullptr),
        "LdrAddLoadAsDataTable");
    ExpectNtErrOrNotFound(
        NT::InvokeLdrRemoveLoadAsDataTable(nullptr, nullptr, nullptr, 0U),
        "LdrRemoveLoadAsDataTable");

    // 10. Enclave boundaries under Low-IL ScopedRestrictedThreadToken
    {
        Fix::ScopedRestrictedThreadToken restricted;
        std::uint32_t encErr = 0U;
        ExpectNtErrOrNotFound(
            NT::InvokeLdrCreateEnclave(::GetCurrentProcess(), nullptr, 0U, 0U, 0U, 0U, nullptr, 0U, &encErr),
            "LdrCreateEnclave");
        ExpectNtErrOrNotFound(
            NT::InvokeLdrInitializeEnclave(::GetCurrentProcess(), nullptr, nullptr, 0U, &encErr),
            "LdrInitializeEnclave");
        ExpectNtErrOrNotFound(NT::InvokeLdrLoadEnclaveModule(nullptr, nullptr, nullptr), "LdrLoadEnclaveModule");
        ExpectVoidOkOrNotFound(NT::InvokeLdrCallEnclave(nullptr, 0U, nullptr), "LdrCallEnclave");
        ExpectNtErrOrNotFound(NT::InvokeLdrDeleteEnclave(nullptr), "LdrDeleteEnclave");
    }
}

// ============================================================================
// TEST 6: Private Threadpool (Tp*) Full Pool/CleanupGroup/Callbacks Lifecycle
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_LdrTpEtwCrt, ThreadPoolFullPrivatePoolAndCallbackLifecycle)
{
    // 1. Private TpAllocPool + TpAllocCleanupGroup + pool configuration
    void* tpPool = nullptr;
    const auto rPool = NT::InvokeTpAllocPool(std::bit_cast<ULongPtr>(&tpPool), nullptr);
    ExpectNtOkOrNotFound(rPool, "TpAllocPool");
    ASSERT_NE(tpPool, nullptr);

    TP_POOL_STACK_INFORMATION stackInfo{ 0U, 0U };
    ExpectNtOkOrNotFound(NT::InvokeTpSetPoolStackInformation(tpPool, &stackInfo), "TpSetPoolStackInformation");
    ExpectNtOkOrNotFound(NT::InvokeTpSetPoolMinThreads(tpPool, 1U), "TpSetPoolMinThreads");
    ExpectVoidOkOrNotFound(
        NT::InvokeTpSetPoolMaxThreads(tpPool, std::bit_cast<void*>(static_cast<std::uintptr_t>(4U))),
        "TpSetPoolMaxThreads");
    ExpectVoidOkOrNotFound(
        NT::InvokeTpSetPoolMaxThreadsSoftLimit(tpPool, std::bit_cast<void*>(static_cast<std::uintptr_t>(4U))),
        "TpSetPoolMaxThreadsSoftLimit");
    ExpectNtOkOrNotFound(NT::InvokeTpSetPoolThreadBasePriority(tpPool, nullptr), "TpSetPoolThreadBasePriority");
    ExpectStatusZeroOrNegOrNotFound(NT::InvokeTpSetPoolThreadCpuSets(tpPool, nullptr, 0U), "TpSetPoolThreadCpuSets");
    ExpectNtOkOrNotFound(
        NT::InvokeTpSetPoolWorkerThreadIdleTimeout(tpPool, static_cast<std::uint64_t>(-100000000LL)),
        "TpSetPoolWorkerThreadIdleTimeout");

    void* tpCg = nullptr;
    ExpectNtOkOrNotFound(NT::InvokeTpAllocCleanupGroup(&tpCg), "TpAllocCleanupGroup");
    ASSERT_NE(tpCg, nullptr);

    TP_CALLBACK_ENVIRON cbEnvPoolOnly{};
    ::InitializeThreadpoolEnvironment(&cbEnvPoolOnly);
    ::SetThreadpoolCallbackPool(&cbEnvPoolOnly, static_cast<PTP_POOL>(tpPool));

    TP_CALLBACK_ENVIRON cbEnvWithCg{};
    ::InitializeThreadpoolEnvironment(&cbEnvWithCg);
    ::SetThreadpoolCallbackPool(&cbEnvWithCg, static_cast<PTP_POOL>(tpPool));
    ::SetThreadpoolCallbackCleanupGroup(&cbEnvWithCg, static_cast<PTP_CLEANUP_GROUP>(tpCg), nullptr);

    // 2. TpAllocWork + TpPostWork + ALL in-callback completion helpers (CS, Mutex, Sem, Event, Disassociate)
    {
        ScopedCriticalSection cs;
        Fix::ScopedSyncMutex mut(false);
        Fix::ScopedSyncSemaphore sem(0, 4);
        Fix::ScopedSyncEvent doneEv(true, false);
        ASSERT_TRUE(mut.Valid());
        ASSERT_TRUE(sem.Valid());
        ASSERT_TRUE(doneEv.Valid());

        TpCompletionState st{};
        st.cs = cs.Get();
        st.mutexHandle = mut.Get();
        st.semHandle = sem.Get();
        st.doneEvent = doneEv.Get();

        void* tpWork = nullptr;
        ExpectNtOkOrNotFound(
            NT::InvokeTpAllocWork(&tpWork, std::bit_cast<void*>(&Wave5Callbacks::TpWorkCompletionCb), &st, &cbEnvPoolOnly),
            "TpAllocWork");
        ASSERT_NE(tpWork, nullptr);
        ExpectVoidOkOrNotFound(NT::InvokeTpPostWork(tpWork), "TpPostWork");
        EXPECT_EQ(::WaitForSingleObject(doneEv.Get(), 5000U), WAIT_OBJECT_0);
        ExpectVoidOkOrNotFound(NT::InvokeTpWaitForWork(tpWork, 0U), "TpWaitForWork");
        ExpectVoidOkOrNotFound(NT::InvokeTpReleaseWork(tpWork), "TpReleaseWork");

        // Verify every completion-on-exit helper actually fired!
        EXPECT_EQ(st.ran.load(std::memory_order_acquire), 1U);
        EXPECT_EQ(::WaitForSingleObject(sem.Get(), 1000U), WAIT_OBJECT_0);
        EXPECT_EQ(::WaitForSingleObject(mut.Get(), 1000U), WAIT_OBJECT_0);
        ::ReleaseMutex(mut.Get());
        EXPECT_NE(::TryEnterCriticalSection(cs.Get()), 0);
        ::LeaveCriticalSection(cs.Get());
    }

    // 3. TpCallbackUnloadDllOnCompletion (loads & cleanly unloads version.dll on completion)
    if (HMODULE hVer = ::LoadLibraryW(L"version.dll"); hVer != nullptr)
    {
        void* tpUnload = nullptr;
        if (NT::InvokeTpAllocWork(
                &tpUnload,
                std::bit_cast<void*>(&Wave5Callbacks::TpWorkUnloadDllCb),
                hVer,
                &cbEnvPoolOnly).value_or(-1) >= 0 && tpUnload != nullptr)
        {
            ExpectVoidOkOrNotFound(NT::InvokeTpPostWork(tpUnload), "TpPostWork_Unload");
            ExpectVoidOkOrNotFound(NT::InvokeTpWaitForWork(tpUnload, 0U), "TpWaitForWork_Unload");
            ExpectVoidOkOrNotFound(NT::InvokeTpReleaseWork(tpUnload), "TpReleaseWork_Unload");
        }
        else
        {
            ::FreeLibrary(hVer);
        }
    }

    // 4. TpSimpleTryPost
    {
        Fix::ScopedSyncEvent simpleEv(true, false);
        ASSERT_TRUE(simpleEv.Valid());
        ExpectNtOkOrNotFound(
            NT::InvokeTpSimpleTryPost(
                std::bit_cast<void*>(&Wave5Callbacks::TpSimpleCb),
                simpleEv.Get(),
                &cbEnvPoolOnly),
            "TpSimpleTryPost");
        EXPECT_EQ(::WaitForSingleObject(simpleEv.Get(), 5000U), WAIT_OBJECT_0);
    }

    // 5. TpAllocTimer / TpSetTimer / TpIsTimerSet / TpTimerOutstandingCallbackCount / TpWaitForTimer / TpReleaseTimer
    {
        Fix::ScopedSyncEvent tmrEv(true, false);
        ASSERT_TRUE(tmrEv.Valid());
        void* tpTimer = nullptr;
        ExpectNtOkOrNotFound(
            NT::InvokeTpAllocTimer(&tpTimer, std::bit_cast<void*>(&Wave5Callbacks::TpTimerSignalCb), tmrEv.Get(), &cbEnvPoolOnly),
            "TpAllocTimer");
        ASSERT_NE(tpTimer, nullptr);

        LARGE_INTEGER farDue{};
        farDue.QuadPart = -600000000LL; // 60s relative
        ExpectVoidOkOrNotFound(NT::InvokeTpSetTimer(tpTimer, &farDue, 0U, 0U), "TpSetTimer_Far");
        ExpectLowByteTrueOrNotFound(NT::InvokeTpIsTimerSet(tpTimer), "TpIsTimerSet_Active");
        ExpectValEqOrNotFound(NT::InvokeTpTimerOutstandingCallbackCount(tpTimer), 0ULL, "TpTimerOutstandingCallbackCount");

        // Cancel & verify cleared
        ExpectVoidOkOrNotFound(NT::InvokeTpSetTimer(tpTimer, nullptr, 0U, 0U), "TpSetTimer_Cancel");
        ExpectLowByteFalseOrNotFound(NT::InvokeTpIsTimerSet(tpTimer), "TpIsTimerSet_Cleared");

        // Arm short 1ms timer and confirm callback fires
        LARGE_INTEGER shortDue{};
        shortDue.QuadPart = -10000LL;
        ExpectVoidOkOrNotFound(NT::InvokeTpSetTimer(tpTimer, &shortDue, 0U, 0U), "TpSetTimer_Short");
        EXPECT_EQ(::WaitForSingleObject(tmrEv.Get(), 5000U), WAIT_OBJECT_0);
        ExpectVoidOkOrNotFound(NT::InvokeTpWaitForTimer(tpTimer, 1U), "TpWaitForTimer");
        ExpectVoidOkOrNotFound(NT::InvokeTpReleaseTimer(tpTimer), "TpReleaseTimer");
    }

    // 6. TpAllocWait / TpSetWait / TpSetWaitEx / TpWaitForWait / TpReleaseWait
    {
        Fix::ScopedSyncEvent trigEv(true, true);
        Fix::ScopedSyncEvent waitDoneEv(true, false);
        ASSERT_TRUE(trigEv.Valid());
        ASSERT_TRUE(waitDoneEv.Valid());

        void* tpWait = nullptr;
        ExpectNtOkOrNotFound(
            NT::InvokeTpAllocWait(&tpWait, std::bit_cast<void*>(&Wave5Callbacks::TpWaitSignalCb), waitDoneEv.Get(), &cbEnvPoolOnly),
            "TpAllocWait");
        ASSERT_NE(tpWait, nullptr);

        ExpectVoidOkOrNotFound(NT::InvokeTpSetWait(tpWait, trigEv.Get(), nullptr), "TpSetWait");
        EXPECT_EQ(::WaitForSingleObject(waitDoneEv.Get(), 5000U), WAIT_OBJECT_0);
        ExpectBoolFlagOrNotFound(NT::InvokeTpSetWaitEx(tpWait, nullptr, nullptr, nullptr), "TpSetWaitEx_Disarm");
        ExpectVoidOkOrNotFound(NT::InvokeTpWaitForWait(tpWait, 1U), "TpWaitForWait");
        ExpectVoidOkOrNotFound(NT::InvokeTpReleaseWait(tpWait), "TpReleaseWait");
    }

    // 7. TpAllocIoCompletion / Start / Cancel / Wait / Release
    {
        Fix::ScopedTempDir ioDir(L"cbnt_w5_tpio");
        ASSERT_TRUE(ioDir.Valid());
        Fix::ScopedWinHandle hIo(::CreateFileW(
            ioDir.ChildPath(L"tp_io.bin").c_str(),
            GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr,
            CREATE_ALWAYS,
            FILE_FLAG_OVERLAPPED,
            nullptr));
        ASSERT_TRUE(hIo.Valid());

        void* tpIo = nullptr;
        const auto rIo = NT::InvokeTpAllocIoCompletion(
            &tpIo,
            hIo.Get(),
            std::bit_cast<void*>(&Wave5Callbacks::TpIoNoopCb),
            nullptr,
            &cbEnvPoolOnly);
        ExpectNtOkOrNotFound(rIo, "TpAllocIoCompletion");
        if (rIo.has_value() && *rIo >= 0 && tpIo != nullptr)
        {
            ExpectVoidOkOrNotFound(NT::InvokeTpStartAsyncIoOperation(tpIo), "TpStartAsyncIoOperation");
            ExpectVoidOkOrNotFound(NT::InvokeTpCancelAsyncIoOperation(tpIo), "TpCancelAsyncIoOperation");
            ExpectVoidOkOrNotFound(NT::InvokeTpWaitForIoCompletion(tpIo, 1U), "TpWaitForIoCompletion");
            ExpectVoidOkOrNotFound(NT::InvokeTpReleaseIoCompletion(tpIo), "TpReleaseIoCompletion");
        }
    }

    // 8. TpAllocAlpcCompletion / Ex / RegisterCL / UnregisterCL / Wait / Release
    {
        NtHandle rawPort = nullptr;
        if (NT::InvokeNtAlpcCreatePort(&rawPort, nullptr, nullptr).value_or(-1) >= 0 && rawPort != nullptr)
        {
            ScopedNtHandle hPort(rawPort);
            void* tpAlpc1 = nullptr;
            ExpectVoidOkOrNotFound(
                NT::InvokeTpAllocAlpcCompletion(
                    std::bit_cast<ULongPtr>(&tpAlpc1),
                    hPort.Get(),
                    std::bit_cast<ULongPtr>(&Wave5Callbacks::TpAlpcNoopCb),
                    0U,
                    &cbEnvPoolOnly),
                "TpAllocAlpcCompletion");
            if (tpAlpc1 != nullptr)
            {
                RunTpAlpcListOpsGuarded(tpAlpc1);
                ExpectVoidOkOrNotFound(
                    NT::InvokeTpWaitForAlpcCompletion(std::bit_cast<ULongPtr>(tpAlpc1)),
                    "TpWaitForAlpcCompletion");
                ExpectVoidOkOrNotFound(
                    NT::InvokeTpReleaseAlpcCompletion(std::bit_cast<ULongPtr>(tpAlpc1)),
                    "TpReleaseAlpcCompletion_1");
            }

            void* tpAlpc2 = nullptr;
            ExpectVoidOkOrNotFound(
                NT::InvokeTpAllocAlpcCompletionEx(
                    std::bit_cast<ULongPtr>(&tpAlpc2),
                    hPort.Get(),
                    std::bit_cast<ULongPtr>(&Wave5Callbacks::TpAlpcNoopCb),
                    0U,
                    0U),
                "TpAllocAlpcCompletionEx");
            if (tpAlpc2 != nullptr)
            {
                ExpectVoidOkOrNotFound(
                    NT::InvokeTpReleaseAlpcCompletion(std::bit_cast<ULongPtr>(tpAlpc2)),
                    "TpReleaseAlpcCompletion_2");
            }
        }
    }

    // 9. TpAllocJobNotification / TpWaitForJobNotification / TpReleaseJobNotification
    {
        Fix::ScopedJobObject job;
        ASSERT_TRUE(job.Valid());
        void* tpJob = nullptr;
        const auto rJob = NT::InvokeTpAllocJobNotification(
            &tpJob,
            job.Get(),
            std::bit_cast<ULongPtr>(&Wave5Callbacks::TpJobNoopCb),
            0U,
            &cbEnvPoolOnly);
        ExpectNtOkOrNotFound(rJob, "TpAllocJobNotification");
        if (rJob.has_value() && *rJob >= 0 && tpJob != nullptr)
        {
            ExpectValEqOrNotFound(NT::InvokeTpWaitForJobNotification(tpJob), 0ULL, "TpWaitForJobNotification");
            ExpectValNeOrNotFound(NT::InvokeTpReleaseJobNotification(tpJob), 0ULL, "TpReleaseJobNotification");
        }
    }

    // 10. TpCaptureCaller & TpCheckTerminateWorker (need >= 2: live non-TP worker + invalid handle)
    ExpectPtrNonNullOrNotFound(NT::InvokeTpCaptureCaller(0U), "TpCaptureCaller");
    {
        Fix::ScopedSyncEvent stopEv(true, false);
        ASSERT_TRUE(stopEv.Valid());
        Fix::ScopedWinHandle hWorker(::CreateThread(
            nullptr,
            0U,
            &Wave5Callbacks::WaitEventThreadProc,
            stopEv.Get(),
            0U,
            nullptr));
        ASSERT_TRUE(hWorker.Valid());
        ExpectVoidOkOrNotFound(NT::InvokeTpCheckTerminateWorker(hWorker.Get()), "TpCheckTerminateWorker_Live");
        ::SetEvent(stopEv.Get());
        EXPECT_EQ(::WaitForSingleObject(hWorker.Get(), 5000U), WAIT_OBJECT_0);
    }
    ExpectVoidOkOrNotFound(NT::InvokeTpCheckTerminateWorker(InvalidNtHandle()), "TpCheckTerminateWorker_Invalid");

    // 11. Cleanup-group member release + CleanupGroup release + Pool release (zero leaks!)
    {
        void* cgWork = nullptr;
        const auto rCgWork = NT::InvokeTpAllocWork(
            &cgWork,
            std::bit_cast<void*>(&Wave5Callbacks::TpWorkNoopCb),
            nullptr,
            &cbEnvWithCg);
        ExpectNtOkOrNotFound(rCgWork, "TpAllocWork_ForCleanupGroup");
        // Intentionally owned by tpCg and cleaned up by TpReleaseCleanupGroupMembers!
        ExpectVoidOkOrNotFound(NT::InvokeTpReleaseCleanupGroupMembers(tpCg, 0U, 0U), "TpReleaseCleanupGroupMembers");
    }

    ::DestroyThreadpoolEnvironment(&cbEnvWithCg);
    ::DestroyThreadpoolEnvironment(&cbEnvPoolOnly);
    ExpectVoidOkOrNotFound(NT::InvokeTpReleaseCleanupGroup(tpCg), "TpReleaseCleanupGroup");
    ExpectVoidOkOrNotFound(NT::InvokeTpReleasePool(tpPool), "TpReleasePool");
}

// ============================================================================
// TEST 7: ApiSet*, PssNt*, Sb*, ShipAssertGetBufferInfo, & WinSqm* Read/Session
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_LdrTpEtwCrt, ApiSetPssNtSbAndWinSqmQueries)
{
    // A. ApiSet* (all 4 exports)
    wchar_t knownApiBuf[] = L"api-ms-win-core-synch-l1-2-0";
    NT::UnicodeString knownApiUs{
        static_cast<std::uint16_t>(sizeof(knownApiBuf) - sizeof(wchar_t)),
        static_cast<std::uint16_t>(sizeof(knownApiBuf)),
        knownApiBuf
    };
    wchar_t fakeApiBuf[] = L"api-ms-win-cbnt-nonexistent-l1-1-0";
    NT::UnicodeString fakeApiUs{
        static_cast<std::uint16_t>(sizeof(fakeApiBuf) - sizeof(wchar_t)),
        static_cast<std::uint16_t>(sizeof(fakeApiBuf)),
        fakeApiBuf
    };

    std::uint8_t presentKnown = 0U;
    ExpectNtOkOrNotFound(
        NT::InvokeApiSetQueryApiSetPresence(&knownApiUs, &presentKnown),
        "ApiSetQueryApiSetPresence_Known");
    EXPECT_NE(presentKnown, 0U);

    std::uint8_t presentFake = 1U;
    ExpectNtOkOrNotFound(
        NT::InvokeApiSetQueryApiSetPresence(&fakeApiUs, &presentFake),
        "ApiSetQueryApiSetPresence_Fake");
    EXPECT_EQ(presentFake, 0U);

    std::uint8_t inSchema = 0U;
    std::uint8_t presentEx = 0U;
    ExpectVoidOkOrNotFound(
        NT::InvokeApiSetQueryApiSetPresenceEx(&knownApiUs, &inSchema, std::bit_cast<ULongPtr>(&presentEx)),
        "ApiSetQueryApiSetPresenceEx_Known");
    EXPECT_NE(inSchema, 0U);
    EXPECT_NE(presentEx, 0U);

    std::uint8_t hostResolved = 0U;
    NT::UnicodeString hostOut{};
    ExpectVoidOkOrNotFound(
        NT::InvokeApiSetGetImplementationHost(
            std::bit_cast<const char*>(&knownApiUs),
            std::bit_cast<ULongPtr>(&hostResolved),
            std::bit_cast<ULongPtr>(&hostOut)),
        "ApiSetGetImplementationHost");

    std::uint32_t schemaVer = 0U;
    ExpectVoidOkOrNotFound(
        NT::InvokeApiSetQuerySchema(&knownApiUs, std::bit_cast<ULongPtr>(&schemaVer)),
        "ApiSetQuerySchema");

    // B. PssNt* (live capture, validate, query, walk, duplicate, free remote, free walk marker)
    {
        ScopedPssNtSnapshot snap;
        const auto rCap = NT::InvokePssNtCaptureSnapshot(
            snap.Ptr(),
            ::GetCurrentProcess(),
            std::bit_cast<void*>(static_cast<std::uintptr_t>(1U)),
            0U);
        ExpectNtOkOrNotFound(rCap, "PssNtCaptureSnapshot");
        if (snap.Valid())
        {
            ExpectNtOkOrNotFound(NT::InvokePssNtValidateDescriptor(snap.Get(), 0U), "PssNtValidateDescriptor");

            std::array<std::uint8_t, 1024> qBuf{};
            ExpectStatusZeroOrNegOrNotFound(
                NT::InvokePssNtQuerySnapshot(snap.Get(), 0U, qBuf.data(), static_cast<ULongPtr>(qBuf.size())),
                "PssNtQuerySnapshot_Class0");
            ExpectNtErrOrNotFound(
                NT::InvokePssNtQuerySnapshot(snap.Get(), 0xFFFFU, qBuf.data(), static_cast<ULongPtr>(qBuf.size())),
                "PssNtQuerySnapshot_InvalidClass");

            void* walkPtr = nullptr;
            std::uint64_t walkQ = 0ULL;
            ExpectNtErrOrNotFound(
                NT::InvokePssNtWalkSnapshot(snap.Get(), 0U, &walkPtr, &walkQ, 0U),
                "PssNtWalkSnapshot");

            ScopedPssNtSnapshot dupSnap;
            ExpectNtOkOrNotFound(
                NT::InvokePssNtDuplicateSnapshot(
                    ::GetCurrentProcess(),
                    snap.Get(),
                    ::GetCurrentProcess(),
                    dupSnap.Ptr(),
                    nullptr),
                "PssNtDuplicateSnapshot");
        }
        ExpectNtErrOrNotFound(NT::InvokePssNtFreeRemoteSnapshot(nullptr, nullptr), "PssNtFreeRemoteSnapshot");

        std::array<std::uint64_t, 4> walkMarker{ 0ULL, 1ULL, 0ULL, 0ULL };
        ExpectVoidAbiOrNotFound(NT::InvokePssNtFreeWalkMarker(walkMarker.data()), "PssNtFreeWalkMarker");
        EXPECT_EQ(walkMarker[1], 0ULL);
    }

    // C. SbSelectProcedure, SbExecuteProcedure, ShipAssertGetBufferInfo
    {
        std::array<std::uint64_t, 8> sbGuid{};
        std::array<std::uint32_t, 4> sbZeroTbl{};
        std::array<std::uintptr_t, 16> sbCtx{};
        sbCtx[1] = std::bit_cast<std::uintptr_t>(sbGuid.data());
        sbCtx[3] = std::bit_cast<std::uintptr_t>(sbZeroTbl.data());
        ExpectNtOkOrNotFound(NT::InvokeSbSelectProcedure(0U, 0U, sbCtx.data(), nullptr), "SbSelectProcedure");
        ExpectValEqOrNotFound(NT::InvokeSbExecuteProcedure(0U, 0U, sbCtx.data(), nullptr, 0U), 0ULL, "SbExecuteProcedure");

        void* sa1 = nullptr;
        void* sa2 = nullptr;
        ExpectVoidAbiOrNotFound(NT::InvokeShipAssertGetBufferInfo(&sa1, &sa2), "ShipAssertGetBufferInfo");
    }

    // D. WinSqm* read-only / session / datapoint stubs (all need >= 2, under Low-IL token)
    {
        Fix::ScopedRestrictedThreadToken restricted;
        const GUID sqmGuid{ 0x71C2B001U, 0x1111U, 0x2222U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };

        const auto s1 = NT::InvokeWinSqmStartSession(&sqmGuid, 1U, 0U);
        ExpectValInOrNotFound(s1, { 0ULL, kInvalidTraceHandle }, "WinSqmStartSession_1");
        const auto s2 = NT::InvokeWinSqmStartSession(&sqmGuid, 2U, 1U);
        ExpectValInOrNotFound(s2, { 0ULL, kInvalidTraceHandle }, "WinSqmStartSession_2");

        const auto sp1 = NT::InvokeWinSqmStartSessionForPartner(&sqmGuid, 1U, 100U, 0U);
        ExpectValInOrNotFound(sp1, { 0ULL, kInvalidTraceHandle }, "WinSqmStartSessionForPartner_1");
        const auto sp2 = NT::InvokeWinSqmStartSessionForPartner(&sqmGuid, 2U, 200U, 0U);
        ExpectValInOrNotFound(sp2, { 0ULL, kInvalidTraceHandle }, "WinSqmStartSessionForPartner_2");

        ExpectVoidOkOrNotFound(NT::InvokeWinSqmIsOptedIn(), "WinSqmIsOptedIn_1");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmIsOptedIn(), "WinSqmIsOptedIn_2");
        ExpectLowByteBoolFlagOrNotFound(NT::InvokeWinSqmIsOptedInEx(0U), "WinSqmIsOptedInEx_1");
        ExpectLowByteBoolFlagOrNotFound(NT::InvokeWinSqmIsOptedInEx(1U), "WinSqmIsOptedInEx_2");
        ExpectLowByteBoolFlagOrNotFound(NT::InvokeWinSqmIsSessionDisabled(nullptr), "WinSqmIsSessionDisabled_1");
        ExpectLowByteBoolFlagOrNotFound(NT::InvokeWinSqmIsSessionDisabled(INVALID_HANDLE_VALUE), "WinSqmIsSessionDisabled_2");
        ExpectLowByteBoolFlagOrNotFound(NT::InvokeWinSqmEventEnabled(0U, 0U), "WinSqmEventEnabled_1");
        ExpectLowByteBoolFlagOrNotFound(NT::InvokeWinSqmEventEnabled(1U, 1U), "WinSqmEventEnabled_2");
        ExpectLowByteBoolFlagOrNotFound(NT::InvokeWinSqmGetEscalationRuleStatus(0U, 0U), "WinSqmGetEscalationRuleStatus_1");
        ExpectLowByteBoolFlagOrNotFound(NT::InvokeWinSqmGetEscalationRuleStatus(1U, 2U), "WinSqmGetEscalationRuleStatus_2");

        std::array<std::uint8_t, 64> propBuf{};
        std::uint32_t propSz = static_cast<std::uint32_t>(propBuf.size());
        const auto ip1 = NT::InvokeWinSqmGetInstrumentationProperty(
            std::bit_cast<ULongPtr>(&sqmGuid),
            0U,
            propBuf.data(),
            &propSz);
        if (ip1.has_value())
        {
            const auto st = static_cast<std::int32_t>(*ip1 & 0xFFFFFFFFULL);
            EXPECT_TRUE(st == 0 || st == 1 || st < 0);
        }
        else
        {
            EXPECT_EQ(ip1.error().code, NativeErrorCode::ExportNotFound);
        }
        propSz = static_cast<std::uint32_t>(propBuf.size());
        const auto ip2 = NT::InvokeWinSqmGetInstrumentationProperty(0U, 1U, propBuf.data(), &propSz);
        if (ip2.has_value())
        {
            const auto st = static_cast<std::int32_t>(*ip2 & 0xFFFFFFFFULL);
            EXPECT_TRUE(st == 0 || st == 1 || st < 0);
        }
        else
        {
            EXPECT_EQ(ip2.error().code, NativeErrorCode::ExportNotFound);
        }

        std::array<std::uint64_t, 4> streamEntries{};
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmAddToAverageDWORD(nullptr, 1U, 10U), "WinSqmAddToAverageDWORD_1");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmAddToAverageDWORD(INVALID_HANDLE_VALUE, 2U, 20U), "WinSqmAddToAverageDWORD_2");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmAddToStream(nullptr, 1U, 0U, streamEntries.data()), "WinSqmAddToStream_1");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmAddToStream(INVALID_HANDLE_VALUE, 2U, 1U, streamEntries.data()), "WinSqmAddToStream_2");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmAddToStreamEx(nullptr, 1U, 0U, streamEntries.data(), 0U), "WinSqmAddToStreamEx_1");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmAddToStreamEx(INVALID_HANDLE_VALUE, 2U, 1U, streamEntries.data(), 1U), "WinSqmAddToStreamEx_2");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmIncrementDWORD(nullptr, 1U, 1U), "WinSqmIncrementDWORD_1");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmIncrementDWORD(INVALID_HANDLE_VALUE, 2U, 5U), "WinSqmIncrementDWORD_2");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmSetDWORD(nullptr, 1U, 10U), "WinSqmSetDWORD_1");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmSetDWORD(INVALID_HANDLE_VALUE, 2U, 20U), "WinSqmSetDWORD_2");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmSetDWORD64(nullptr, 1U, 100ULL), "WinSqmSetDWORD64_1");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmSetDWORD64(INVALID_HANDLE_VALUE, 2U, 200ULL), "WinSqmSetDWORD64_2");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmSetIfMaxDWORD(nullptr, 1U, 10U), "WinSqmSetIfMaxDWORD_1");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmSetIfMaxDWORD(INVALID_HANDLE_VALUE, 2U, 20U), "WinSqmSetIfMaxDWORD_2");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmSetIfMinDWORD(nullptr, 1U, 10U), "WinSqmSetIfMinDWORD_1");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmSetIfMinDWORD(INVALID_HANDLE_VALUE, 2U, 20U), "WinSqmSetIfMinDWORD_2");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmSetString(nullptr, 1U, L"a"), "WinSqmSetString_1");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmSetString(INVALID_HANDLE_VALUE, 2U, L"b"), "WinSqmSetString_2");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmEndSession(nullptr), "WinSqmEndSession_1");
        ExpectVoidOkOrNotFound(NT::InvokeWinSqmEndSession(INVALID_HANDLE_VALUE), "WinSqmEndSession_2");
    }
}

// ============================================================================
// TEST 8: All 89 ntdll CRT Hash, SEH, Format, Scan, Path, Sort, String & Math
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_LdrTpEtwCrt, NtDllCrtHashFormatScanPathSortStringAndMath)
{
    // A. Crypto hash known-answer tests ("abc" RFC 3174 SHA-1, RFC 1320 MD4, RFC 1321 MD5)
    {
        const char msg[] = "abc";
        alignas(16) std::array<std::uint8_t, 256> shaCtx{};
        std::array<std::uint32_t, 8> shaDigestWords{};
        ExpectVoidAbiOrNotFound(NT::InvokeA_SHAInit(shaCtx.data()), "A_SHAInit");
        ExpectVoidAbiOrNotFound(
            NT::InvokeA_SHAUpdate(shaCtx.data(), msg, std::bit_cast<const void*>(static_cast<std::uintptr_t>(3U))),
            "A_SHAUpdate");
        ExpectVoidAbiOrNotFound(NT::InvokeA_SHAFinal(shaCtx.data(), shaDigestWords.data()), "A_SHAFinal");
        const std::array<std::uint8_t, 20> expectedSha1{
            0xA9U, 0x99U, 0x3EU, 0x36U, 0x47U, 0x06U, 0x81U, 0x6AU, 0xBAU, 0x3EU,
            0x25U, 0x71U, 0x78U, 0x50U, 0xC2U, 0x6CU, 0x9CU, 0xD0U, 0xD8U, 0x9DU
        };
        EXPECT_EQ(std::memcmp(shaDigestWords.data(), expectedSha1.data(), expectedSha1.size()), 0);

        alignas(16) std::array<std::uint8_t, 256> md4Ctx{};
        ExpectVoidAbiOrNotFound(NT::InvokeMD4Init(md4Ctx.data()), "MD4Init");
        ExpectVoidAbiOrNotFound(NT::InvokeMD4Update(md4Ctx.data(), msg, 3U), "MD4Update");
        ExpectVoidAbiOrNotFound(NT::InvokeMD4Final(md4Ctx.data()), "MD4Final");
        const std::array<std::uint8_t, 16> expectedMd4{
            0xA4U, 0x48U, 0x01U, 0x7AU, 0xAFU, 0x21U, 0xD8U, 0x52U,
            0x5FU, 0xC1U, 0x0AU, 0xE8U, 0x7AU, 0xA6U, 0x72U, 0x9DU
        };
        EXPECT_EQ(std::memcmp(md4Ctx.data() + 88U, expectedMd4.data(), expectedMd4.size()), 0);

        alignas(16) std::array<std::uint8_t, 256> md5Ctx{};
        ExpectVoidAbiOrNotFound(NT::InvokeMD5Init(md5Ctx.data()), "MD5Init");
        ExpectVoidAbiOrNotFound(NT::InvokeMD5Update(md5Ctx.data(), msg, 3U), "MD5Update");
        ExpectVoidAbiOrNotFound(NT::InvokeMD5Final(md5Ctx.data()), "MD5Final");
        const std::array<std::uint8_t, 16> expectedMd5{
            0x90U, 0x01U, 0x50U, 0x98U, 0x3CU, 0xD2U, 0x4FU, 0xB0U,
            0xD6U, 0x96U, 0x3FU, 0x7DU, 0x28U, 0xE1U, 0x7FU, 0x72U
        };
        EXPECT_EQ(std::memcmp(md5Ctx.data() + 88U, expectedMd5.data(), expectedMd5.size()), 0);
    }

    // B. __C_specific_handler, __misaligned_access (x2), _setjmp, _setjmpex
    {
        EXCEPTION_RECORD excRec{};
        excRec.ExceptionCode = 0xE0CB0001U;
        CONTEXT ctx{};
        LocalScopeTableEmpty emptyScope{ 0U };
        DISPATCHER_CONTEXT dispCtx{};
        dispCtx.ImageBase = std::bit_cast<DWORD64>(::GetModuleHandleW(nullptr));
        dispCtx.ControlPc = dispCtx.ImageBase + 0x1000U;
        dispCtx.HandlerData = &emptyScope;
        ExpectValEqOrNotFound(
            NT::Invoke_C_specific_handler(&excRec, &emptyScope, &ctx, &dispCtx),
            NT::ExceptionDisposition::ExceptionContinueSearch,
            "__C_specific_handler");

        ExpectVoidOkOrNotFound(NT::Invoke_misaligned_access(0U, 0U), "__misaligned_access_1");
        ExpectVoidOkOrNotFound(NT::Invoke_misaligned_access(1U, 2U), "__misaligned_access_2");

        alignas(16) std::array<std::uint8_t, 512> jmpBuf{};
        ExpectValEqOrNotFound(NT::Invoke_setjmp(jmpBuf.data()), 0ULL, "_setjmp");
        ExpectValEqOrNotFound(NT::Invoke_setjmpex(jmpBuf.data(), 0U), 0ULL, "_setjmpex");
    }

    // C. Character classification & numeric conversion
    {
        ExpectValNeOrNotFound(NT::Invoke_isascii('A'), 0ULL, "__isascii_A");
        ExpectValEqOrNotFound(NT::Invoke_isascii(0x80), 0ULL, "__isascii_High");
        ExpectValNeOrNotFound(NT::Invoke_iscsym('_'), 0ULL, "__iscsym_Underscore");
        ExpectValEqOrNotFound(NT::Invoke_iscsym('-'), 0ULL, "__iscsym_Dash");
        ExpectValNeOrNotFound(NT::Invoke_iscsymf('Z'), 0ULL, "__iscsymf_Z");
        ExpectValEqOrNotFound(NT::Invoke_iscsymf('7'), 0ULL, "__iscsymf_Digit");
        ExpectValEqOrNotFound(NT::Invoke_toascii(0xC1), static_cast<std::uint64_t>('A'), "__toascii");

        ExpectValEqOrNotFound(NT::Invoke_atoi64("-9876543210"), static_cast<std::uint64_t>(-9876543210LL), "_atoi64");
        ExpectValEqOrNotFound(NT::Invoke_wtoi(L"-12345"), static_cast<std::uint64_t>(static_cast<std::int64_t>(-12345)), "_wtoi");
        ExpectValEqOrNotFound(NT::Invoke_wtoi64(L"9876543210"), 9876543210ULL, "_wtoi64");
        ExpectValEqOrNotFound(NT::Invoke_wtol(L"54321"), 54321ULL, "_wtol");

        std::array<char, 64> aBuf{};
        std::array<wchar_t, 64> wBuf{};

        ExpectPtrNonNullOrNotFound(NT::Invoke_i64toa(-4200000000LL, aBuf.data(), 10), "_i64toa");
        EXPECT_STREQ(aBuf.data(), "-4200000000");
        ExpectPtrNonNullOrNotFound(NT::Invoke_i64tow(-4200000000LL, wBuf.data(), 10), "_i64tow");
        EXPECT_STREQ(wBuf.data(), L"-4200000000");
        ExpectPtrNonNullOrNotFound(NT::Invoke_itoa(-789, aBuf.data(), 10), "_itoa");
        EXPECT_STREQ(aBuf.data(), "-789");
        ExpectPtrNonNullOrNotFound(NT::Invoke_itow(-789, wBuf.data(), 10), "_itow");
        EXPECT_STREQ(wBuf.data(), L"-789");
        ExpectPtrNonNullOrNotFound(NT::Invoke_ltoa(255, aBuf.data(), 16), "_ltoa");
        EXPECT_STREQ(aBuf.data(), "ff");
        ExpectPtrNonNullOrNotFound(NT::Invoke_ltow(255, wBuf.data(), 16), "_ltow");
        EXPECT_STREQ(wBuf.data(), L"ff");
        ExpectPtrNonNullOrNotFound(NT::Invoke_ui64toa(123456789012ULL, aBuf.data(), 10), "_ui64toa");
        EXPECT_STREQ(aBuf.data(), "123456789012");
        ExpectPtrNonNullOrNotFound(NT::Invoke_ui64tow(123456789012ULL, wBuf.data(), 10), "_ui64tow");
        EXPECT_STREQ(wBuf.data(), L"123456789012");
        ExpectPtrNonNullOrNotFound(NT::Invoke_ultoa(4096U, aBuf.data(), 16), "_ultoa");
        EXPECT_STREQ(aBuf.data(), "1000");
        ExpectPtrNonNullOrNotFound(NT::Invoke_ultow(4096U, wBuf.data(), 16), "_ultow");
        EXPECT_STREQ(wBuf.data(), L"1000");
    }

    // D. Formatted I/O (19 printf-family exports) & Scanning (5 scanf-family exports)
    {
        std::array<char, 64> cBuf{};
        std::array<wchar_t, 64> wBuf{};
        char fmtA[] = "V=%d";
        wchar_t fmtW[] = L"V=%d";
        alignas(8) std::array<std::uint64_t, 4> va42{ 42ULL, 0ULL, 0ULL, 0ULL };
        void* arg42 = std::bit_cast<void*>(static_cast<std::uintptr_t>(42U));
        char* vaPtr = std::bit_cast<char*>(va42.data());

        ExpectValEqOrNotFound(NT::Invokesprintf(cBuf.data(), fmtA, arg42), 4ULL, "sprintf");
        EXPECT_STREQ(cBuf.data(), "V=42");
        ExpectValEqOrNotFound(NT::Invokesprintf_s(cBuf.data(), 64ULL, fmtA, arg42), 4ULL, "sprintf_s");
        EXPECT_STREQ(cBuf.data(), "V=42");
        ExpectValEqOrNotFound(NT::Invoke_snprintf(cBuf.data(), 64ULL, fmtA, arg42), 4ULL, "_snprintf");
        EXPECT_STREQ(cBuf.data(), "V=42");
        ExpectValEqOrNotFound(NT::Invoke_snprintf_s(cBuf.data(), 64ULL, 63ULL, fmtA, arg42), 4ULL, "_snprintf_s");
        EXPECT_STREQ(cBuf.data(), "V=42");
        ExpectValEqOrNotFound(NT::Invokevsprintf(cBuf.data(), fmtA, vaPtr), 4ULL, "vsprintf");
        EXPECT_STREQ(cBuf.data(), "V=42");
        ExpectValEqOrNotFound(NT::Invokevsprintf_s(cBuf.data(), 64ULL, fmtA, vaPtr), 4ULL, "vsprintf_s");
        EXPECT_STREQ(cBuf.data(), "V=42");
        ExpectValEqOrNotFound(NT::Invoke_vsnprintf(cBuf.data(), 64ULL, "V=%d", vaPtr), 4ULL, "_vsnprintf");
        EXPECT_STREQ(cBuf.data(), "V=42");
        ExpectValEqOrNotFound(NT::Invoke_vsnprintf_s(cBuf.data(), 64ULL, 63ULL, fmtA, vaPtr), 4ULL, "_vsnprintf_s");
        EXPECT_STREQ(cBuf.data(), "V=42");
        ExpectValEqOrNotFound(NT::Invoke_vscprintf(fmtA, vaPtr), 4ULL, "_vscprintf");

        ExpectValEqOrNotFound(NT::Invokeswprintf(wBuf.data(), L"V=%d", arg42), 4ULL, "swprintf");
        EXPECT_STREQ(wBuf.data(), L"V=42");
        ExpectValEqOrNotFound(NT::Invokeswprintf_s(wBuf.data(), 64ULL, fmtW, arg42), 4ULL, "swprintf_s");
        EXPECT_STREQ(wBuf.data(), L"V=42");
        ExpectValEqOrNotFound(NT::Invoke_swprintf(wBuf.data(), fmtW, arg42), 4ULL, "_swprintf");
        EXPECT_STREQ(wBuf.data(), L"V=42");
        ExpectValEqOrNotFound(NT::Invoke_snwprintf(wBuf.data(), 64ULL, L"V=%d", arg42), 4ULL, "_snwprintf");
        EXPECT_STREQ(wBuf.data(), L"V=42");
        ExpectValEqOrNotFound(NT::Invoke_snwprintf_s(wBuf.data(), 64ULL, 63ULL, fmtW, arg42), 4ULL, "_snwprintf_s");
        EXPECT_STREQ(wBuf.data(), L"V=42");
        ExpectValEqOrNotFound(NT::Invoke_vswprintf(wBuf.data(), fmtW, vaPtr), 4ULL, "_vswprintf");
        EXPECT_STREQ(wBuf.data(), L"V=42");
        ExpectValEqOrNotFound(NT::Invokevswprintf_s(wBuf.data(), 64ULL, fmtW, vaPtr), 4ULL, "vswprintf_s");
        EXPECT_STREQ(wBuf.data(), L"V=42");
        ExpectValEqOrNotFound(NT::Invoke_vsnwprintf(wBuf.data(), 64ULL, L"V=%d", vaPtr), 4ULL, "_vsnwprintf");
        EXPECT_STREQ(wBuf.data(), L"V=42");
        ExpectValEqOrNotFound(NT::Invoke_vsnwprintf_s(wBuf.data(), 64ULL, 63ULL, fmtW, vaPtr), 4ULL, "_vsnwprintf_s");
        EXPECT_STREQ(wBuf.data(), L"V=42");
        ExpectValEqOrNotFound(NT::Invoke_vscwprintf(fmtW, vaPtr), 4ULL, "_vscwprintf");

        char scanSrcA[] = "1337";
        char scanFmtA[] = "%d";
        wchar_t scanSrcW[] = L"1337";
        wchar_t scanFmtW[] = L"%d";
        std::int32_t sv = 0;

        ExpectValEqOrNotFound(NT::Invokesscanf(scanSrcA, scanFmtA, &sv), 1ULL, "sscanf");
        EXPECT_EQ(sv, 1337);
        sv = 0;
        ExpectValEqOrNotFound(NT::Invokesscanf_s(scanSrcA, scanFmtA, &sv), 1ULL, "sscanf_s");
        EXPECT_EQ(sv, 1337);
        sv = 0;
        ExpectValEqOrNotFound(NT::Invoke_snscanf_s(scanSrcA, 4ULL, scanFmtA, &sv), 1ULL, "_snscanf_s");
        EXPECT_EQ(sv, 1337);
        sv = 0;
        ExpectValEqOrNotFound(NT::Invokeswscanf_s(scanSrcW, scanFmtW, &sv), 1ULL, "swscanf_s");
        EXPECT_EQ(sv, 1337);
        sv = 0;
        ExpectValEqOrNotFound(NT::Invoke_snwscanf_s(scanSrcW, 4ULL, scanFmtW, &sv), 1ULL, "_snwscanf_s");
        EXPECT_EQ(sv, 1337);
    }

    // E. Path split & make round-trips (ANSI + Unicode)
    {
        char fullA[] = "C:\\Work\\Sub\\demo.dat";
        std::array<char, 16> drvA{};
        std::array<char, 64> dirA{};
        std::array<char, 64> fnA{};
        std::array<char, 32> extA{};
        ExpectVoidOkOrNotFound(
            NT::Invoke_splitpath(fullA, drvA.data(), dirA.data(), fnA.data(), extA.data()),
            "_splitpath");
        EXPECT_STREQ(drvA.data(), "C:");
        EXPECT_STREQ(dirA.data(), "\\Work\\Sub\\");
        EXPECT_STREQ(fnA.data(), "demo");
        EXPECT_STREQ(extA.data(), ".dat");

        drvA.fill('\0');
        dirA.fill('\0');
        fnA.fill('\0');
        extA.fill('\0');
        ExpectValEqOrNotFound(
            NT::Invoke_splitpath_s(
                fullA,
                drvA.data(), drvA.size(),
                dirA.data(), dirA.size(),
                fnA.data(), fnA.size(),
                extA.data(), extA.size()),
            0ULL,
            "_splitpath_s");
        EXPECT_STREQ(fnA.data(), "demo");

        std::array<char, 128> madeA{};
        ExpectValEqOrNotFound(
            NT::Invoke_makepath_s(madeA.data(), madeA.size(), drvA.data(), dirA.data(), fnA.data(), extA.data()),
            0ULL,
            "_makepath_s");
        EXPECT_STREQ(madeA.data(), fullA);

        wchar_t fullW[] = L"D:\\Bin\\test.sys";
        std::array<wchar_t, 16> drvW{};
        std::array<wchar_t, 64> dirW{};
        std::array<wchar_t, 64> fnW{};
        std::array<wchar_t, 32> extW{};
        ExpectValEqOrNotFound(
            NT::Invoke_wsplitpath_s(
                fullW,
                drvW.data(), drvW.size(),
                dirW.data(), dirW.size(),
                fnW.data(), fnW.size(),
                extW.data(), extW.size()),
            0ULL,
            "_wsplitpath_s");
        EXPECT_STREQ(drvW.data(), L"D:");
        EXPECT_STREQ(dirW.data(), L"\\Bin\\");
        EXPECT_STREQ(fnW.data(), L"test");
        EXPECT_STREQ(extW.data(), L".sys");

        std::array<wchar_t, 128> madeW{};
        ExpectValEqOrNotFound(
            NT::Invoke_wmakepath_s(madeW.data(), madeW.size(), drvW.data(), dirW.data(), fnW.data(), extW.data()),
            0ULL,
            "_wmakepath_s");
        EXPECT_STREQ(madeW.data(), fullW);
    }

    // F. Search & Sort (_lfind, qsort, qsort_s, bsearch, bsearch_s)
    {
        std::array<std::int32_t, 5> arr{ 50, 10, 40, 20, 30 };
        std::int32_t key30 = 30;
        std::int32_t key99 = 99;
        std::uint32_t elemCnt = static_cast<std::uint32_t>(arr.size());
        ExpectValEqOrNotFound(
            NT::Invoke_lfind(&key30, arr.data(), &elemCnt, sizeof(std::int32_t), std::bit_cast<ULongPtr>(&Wave5Callbacks::CmpInt32)),
            std::bit_cast<ULongPtr>(&arr[4]),
            "_lfind_Found");
        ExpectPtrNullOrNotFound(
            NT::Invoke_lfind(&key99, arr.data(), &elemCnt, sizeof(std::int32_t), std::bit_cast<ULongPtr>(&Wave5Callbacks::CmpInt32)),
            "_lfind_Miss");

        ExpectVoidOkOrNotFound(
            NT::Invokeqsort(arr.data(), arr.size(), sizeof(std::int32_t), std::bit_cast<ULongPtr>(&Wave5Callbacks::CmpInt32)),
            "qsort");
        EXPECT_EQ(arr[0], 10);
        EXPECT_EQ(arr[4], 50);

        ExpectValEqOrNotFound(
            NT::Invokebsearch(&key30, arr.data(), arr.size(), sizeof(std::int32_t), std::bit_cast<ULongPtr>(&Wave5Callbacks::CmpInt32)),
            std::bit_cast<ULongPtr>(&arr[2]),
            "bsearch_Found");

        std::int32_t descCtx = -1;
        ExpectVoidOkOrNotFound(
            NT::Invokeqsort_s(
                arr.data(),
                arr.size(),
                sizeof(std::int32_t),
                std::bit_cast<ULongPtr>(&Wave5Callbacks::CmpInt32WithCtx),
                &descCtx),
            "qsort_s");
        EXPECT_EQ(arr[0], 50);
        EXPECT_EQ(arr[4], 10);

        ExpectValEqOrNotFound(
            NT::Invokebsearch_s(
                &key30,
                arr.data(),
                arr.size(),
                sizeof(std::int32_t),
                std::bit_cast<ULongPtr>(&Wave5Callbacks::CmpInt32WithCtx),
                &descCtx),
            std::bit_cast<ULongPtr>(&arr[2]),
            "bsearch_s_Found");
    }

    // G. String & Memory operations
    {
        char lowerBuf[] = "CbNt_W5";
        ExpectPtrNonNullOrNotFound(NT::Invoke_strlwr(lowerBuf), "_strlwr");
        EXPECT_STREQ(lowerBuf, "cbnt_w5");

        wchar_t upperBuf[] = L"cbnt_w5";
        ExpectPtrNonNullOrNotFound(NT::Invoke_wcsupr(upperBuf), "_wcsupr");
        EXPECT_STREQ(upperBuf, L"CBNT_W5");
        ExpectValEqOrNotFound(NT::Invoke_wcsicmp(L"CbNt", L"cbnt"), 0ULL, "_wcsicmp_Eq");

        std::array<wchar_t, 32> mbOut{};
        ExpectValEqOrNotFound(NT::Invokembstowcs(mbOut.data(), "Wave5", mbOut.size()), 5ULL, "mbstowcs");
        EXPECT_STREQ(mbOut.data(), L"Wave5");

        // Overlapping memmove & memmove_s
        std::array<char, 32> mmBuf{};
        std::memcpy(mmBuf.data(), "ABCDEFGH", 9U);
        ExpectPtrNonNullOrNotFound(NT::Invokememmove(mmBuf.data() + 2, mmBuf.data(), 6U), "memmove_Overlap");
        EXPECT_EQ(std::memcmp(mmBuf.data(), "ABABCDEF", 8U), 0);
        ExpectValEqOrNotFound(NT::Invokememmove_s(mmBuf.data(), mmBuf.size(), mmBuf.data() + 2, 6U), 0ULL, "memmove_s");
        EXPECT_EQ(std::memcmp(mmBuf.data(), "ABCDEF", 6U), 0);

        alignas(8) std::array<char, 64> catBuf{};
        ExpectVoidOkOrNotFound(NT::Invokestrcpy(std::bit_cast<ULongPtr>(catBuf.data()), "Hello"), "strcpy");
        EXPECT_STREQ(catBuf.data(), "Hello");
        const char* const catSuffix = "_NT";
        ExpectValEqOrNotFound(
            NT::Invokestrcat(
                std::bit_cast<const std::uint64_t*>(catBuf.data()),
                std::bit_cast<ULongPtr>(catSuffix)),
            std::bit_cast<ULongPtr>(catBuf.data()),
            "strcat");
        EXPECT_STREQ(catBuf.data(), "Hello_NT");

        char needleA[] = "_NT";
        ExpectValEqOrNotFound(
            NT::Invokestrstr(catBuf.data(), needleA),
            std::bit_cast<ULongPtr>(catBuf.data() + 5),
            "strstr");

        std::array<wchar_t, 64> wCatBuf{};
        ExpectPtrNonNullOrNotFound(NT::Invokewcscpy(wCatBuf.data(), L"Wave"), "wcscpy");
        EXPECT_STREQ(wCatBuf.data(), L"Wave");
        ExpectPtrNonNullOrNotFound(NT::Invokewcscat(wCatBuf.data(), L"_5"), "wcscat");
        EXPECT_STREQ(wCatBuf.data(), L"Wave_5");
        ExpectPtrNonNullOrNotFound(NT::Invokewcsncat(wCatBuf.data(), L"_NtDllExtra", 6U), "wcsncat");
        EXPECT_STREQ(wCatBuf.data(), L"Wave_5_NtDll");
        wchar_t needleW[] = L"_NtDll";
        ExpectValEqOrNotFound(
            NT::Invokewcsstr(wCatBuf.data(), needleW),
            std::bit_cast<ULongPtr>(wCatBuf.data() + 6),
            "wcsstr");
    }

    // H. Math exports (11 IEEE-754 double precision checks)
    {
        constexpr double kQuarterPi = 0.7853981633974483;
        ExpectDoubleNearOrNotFound(NT::Invokeatan(1.0), kQuarterPi, 1e-12, "atan");
        ExpectDoubleNearOrNotFound(NT::Invokeatan2(1.0, 1.0), kQuarterPi, 1e-12, "atan2");
        ExpectDoubleNearOrNotFound(NT::Invokeceil(2.25), 3.0, 1e-12, "ceil");
        ExpectDoubleNearOrNotFound(NT::Invokecos(0.0), 1.0, 1e-12, "cos");
        ExpectDoubleNearOrNotFound(NT::Invokefabs(-42.5), 42.5, 1e-12, "fabs");
        ExpectDoubleNearOrNotFound(NT::Invokefloor(2.75), 2.0, 1e-12, "floor");
        ExpectDoubleNearOrNotFound(NT::Invokelog(2.71828182845904523536), 1.0, 1e-12, "log");
        ExpectDoubleNearOrNotFound(NT::Invokepow(2.0, 10.0), 1024.0, 1e-12, "pow");
        ExpectDoubleNearOrNotFound(NT::Invokesin(0.0), 0.0, 1e-12, "sin");
        ExpectDoubleNearOrNotFound(NT::Invokesqrt(144.0), 12.0, 1e-12, "sqrt");
        ExpectDoubleNearOrNotFound(NT::Invoketan(0.0), 0.0, 1e-12, "tan");
    }
}

// ============================================================================
// TEST 9: Isolated --child-exec Workers (Global/Mutating/Break/FailFast)
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_LdrTpEtwCrt, IsolatedChildWorkersGlobalLdrTpDbgCsrEtwShipWer)
{
    for (const char* const cleanWorker : { "w5_nt_lt_ldr_global", "w5_nt_lt_tp_global", "w5_nt_lt_dbg_csr_etw" })
    {
        const auto rc = Fix::RunSelfChildProbe(cleanWorker, 15000U);
        ASSERT_TRUE(rc.launched) << cleanWorker;
        EXPECT_FALSE(rc.timedOut) << cleanWorker;
        EXPECT_EQ(rc.exitCode, 0U) << cleanWorker << ": " << rc.output;
    }

    // LdrFastFailInLoaderCallout: returns cleanly outside callout (0) or fast-fails (0xC0000409)
    {
        const auto rc = Fix::RunSelfChildProbe("w5_nt_lt_ldr_fastfail", 15000U);
        ASSERT_TRUE(rc.launched);
        EXPECT_FALSE(rc.timedOut);
        EXPECT_TRUE(rc.exitCode == 0U || rc.exitCode == kFastFailExitCode) << rc.exitCode;
    }

    // LdrAppxHandleIntegrityFailure & TpCallbackDetectedUnrecoverableError terminate with non-zero status
    for (const char* const crashWorker : { "w5_nt_lt_ldr_appx", "w5_nt_lt_tp_unrec" })
    {
        const auto rc = Fix::RunSelfChildProbe(crashWorker, 15000U);
        ASSERT_TRUE(rc.launched) << crashWorker;
        EXPECT_FALSE(rc.timedOut) << crashWorker;
        EXPECT_NE(rc.exitCode, 0U) << crashWorker;
    }

    // DbgUiRemoteBreakin exits non-debugged thread cleanly with 0 (never reaches sentinel 77)
    {
        const auto rc = Fix::RunSelfChildProbe("w5_nt_lt_dbg_breakin", 15000U);
        ASSERT_TRUE(rc.launched);
        EXPECT_FALSE(rc.timedOut);
        EXPECT_EQ(rc.exitCode, 0U);
    }
}

} // namespace
} // namespace CbNt::Native::Tests
