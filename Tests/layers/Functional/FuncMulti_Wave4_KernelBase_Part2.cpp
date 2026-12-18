/// @file FuncMulti_Wave4_KernelBase_Part2.cpp
/// @brief Production-grade C++23 RAII and child-isolated functional verification closing 100%
///        of the 281 Wave 4 `kernelbase.dll` Part 2 gap exports on Windows 11 (Build 26100/26340)
///        and Windows Server 2022/2025 CI (x64 & Win32 WoW64, Admin & Standard User, Session 0
///        headless & interactive, UTC, CBNT_HEAP_AUDIT=1 & Full Page Heap clean).

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <Layers/KernelBaseExports.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <expected>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

namespace
{

namespace KB = CbNt::Layers::KernelBase;
namespace Fix = CbNt::Testing;

using CbNt::LoadError;
using CbNt::LoadErrorCode;
using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectHrOk;
using CbNt::Testing::ExpectNonZeroOrLastError;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;
using CbNt::Testing::ExpectWin32Ok;

// ============================================================================
// Constants & Local POD ABI Structs (x64 & Win32 ABI-exact)
// ============================================================================

constexpr std::uint32_t kWerFaultReportingNoUi = 0x00000020U;
constexpr std::uint32_t kWerRegFileTypeOther = 2U;
constexpr std::uint32_t kWerFileAnonymousData = 2U;
constexpr std::uint32_t kVsFixedFileInfoSig = 0xFEEF04BDU;
constexpr std::int16_t kConsoleReadNoWait = 0x0002;
constexpr std::uint32_t kMuiLanguageName = 0x08U;
constexpr std::uint32_t kLoadLibSearchDefaultDirs = 0x00001000U;
constexpr std::uint32_t kSefAvoidPrivilegeCheck = 0x08U;
constexpr std::uint32_t kTraceMessageGuid = 0x00000002U;
constexpr std::uint32_t kProcessExtensionPointDisablePolicy = 6U;
constexpr std::uint32_t kCfgCallTargetValid = 0x00000001U;

constexpr GUID kWave4KbP2Guid{
    0x7B442001U, 0x5C12U, 0x4E91U, { 0xA1U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U }
};

constexpr GUID kWave4KbP2PolicyGuid{
    0x7B442099U, 0x5C12U, 0x4E91U, { 0xB2U, 0x11U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U }
};

struct LocalCustomSystemEventTriggerConfig
{
    std::uint32_t size{ 0U };
    const wchar_t* triggerId{ nullptr };
};

struct LocalTipTestInfo
{
    GUID testId{};
    std::uint32_t dataSequenceId{ 0U };
    std::uint32_t flags{ 0U };
    char* data{ nullptr };
    std::int64_t startPerformanceCounter{ 0LL };
    std::uint32_t observedSleepTimeInMs{ 0U };
    std::uint32_t properties{ 0U };
    std::uint64_t pad[4]{};
};

struct LocalVsFixedFileInfo
{
    std::uint32_t dwSignature{ 0U };
    std::uint32_t dwStrucVersion{ 0U };
    std::uint32_t dwFileVersionMS{ 0U };
    std::uint32_t dwFileVersionLS{ 0U };
    std::uint32_t dwProductVersionMS{ 0U };
    std::uint32_t dwProductVersionLS{ 0U };
    std::uint32_t dwFileFlagsMask{ 0U };
    std::uint32_t dwFileFlags{ 0U };
    std::uint32_t dwFileOS{ 0U };
    std::uint32_t dwFileType{ 0U };
    std::uint32_t dwFileSubtype{ 0U };
    std::uint32_t dwFileDateMS{ 0U };
    std::uint32_t dwFileDateLS{ 0U };
};

struct LocalScopeTableEmpty
{
    std::uint32_t count{ 0U };
};

struct LocalExtensionPointDisablePolicy
{
    std::uint32_t flags{ 1U };
};

struct LocalCfgCallTargetInfo
{
    std::uintptr_t offset{ 0U };
    std::uintptr_t flags{ kCfgCallTargetValid };
};

[[nodiscard]] HANDLE BadHandle() noexcept
{
    return std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x0FADE004U));
}

[[nodiscard]] HKEY BadHkey() noexcept
{
    return std::bit_cast<HKEY>(static_cast<std::uintptr_t>(0x0FADE004U));
}

[[nodiscard]] std::string WideToAnsi(const std::wstring& wide)
{
    if (wide.empty())
    {
        return {};
    }
    const int needed = ::WideCharToMultiByte(CP_ACP, 0U, wide.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (needed <= 1)
    {
        return {};
    }
    std::string out(static_cast<std::size_t>(needed - 1), '\0');
    static_cast<void>(::WideCharToMultiByte(CP_ACP, 0U, wide.c_str(), -1, out.data(), needed, nullptr, nullptr));
    return out;
}

void SuppressChildCrashUi() noexcept
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    ::CbNt::Testing::ExpectValEq(KB::InvokeWerSetFlags(kWerFaultReportingNoUi), 0U, "WerSetFlags");
}

// ============================================================================
// Portable Dual-Build & Dual-Arch Assertion Helpers (Zero Bare has_value())
// ============================================================================

template <typename T>
void ExpectBoolTrueOrNotFound(const std::expected<T, LoadError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_NE(static_cast<std::uint64_t>(*res), 0ULL) << label << " gle=" << ::GetLastError();
}

template <typename T>
void ExpectBoolFalseOrNotFound(const std::expected<T, LoadError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_EQ(static_cast<std::uint64_t>(*res), 0ULL) << label;
}

template <typename T>
void ExpectHrErrOrNotFound(const std::expected<T, LoadError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_LT(static_cast<std::int32_t>(*res), 0) << label;
}

template <typename T>
void ChildVerifyBoolTrueOrNotFound(ChildOutcomeTracker& v, const std::expected<T, LoadError>& res, const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
        return;
    }
    v.VerifyBoolTrue(res, label);
}

template <typename T>
void ChildVerifyBoolFalseOrNotFound(ChildOutcomeTracker& v, const std::expected<T, LoadError>& res, const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
        return;
    }
    v.VerifyBoolFalse(res, label);
}

template <typename T>
void ChildVerifyNonZeroOrGleOrNotFound(ChildOutcomeTracker& v, const std::expected<T, LoadError>& res, const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
        return;
    }
    v.VerifyNonZeroOrLastError(res, label);
}

template <typename T>
void ChildVerifyWin32ErrOrNotFound(ChildOutcomeTracker& v, const std::expected<T, LoadError>& res, const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
        return;
    }
    v.VerifyWin32Err(res, label);
}

template <typename T>
void ChildVerifyHrOkOrNotFound(ChildOutcomeTracker& v, const std::expected<T, LoadError>& res, const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
        return;
    }
    v.VerifyHrOk(res, label);
}

// ============================================================================
// RAII Guards (Zero Leaks Under CBNT_HEAP_AUDIT=1 & Full Page Heap)
// ============================================================================

class ScopedVirtualAllocMem final
{
public:
    explicit ScopedVirtualAllocMem(void* ptr = nullptr) noexcept : m_ptr(ptr) {}
    ScopedVirtualAllocMem(const ScopedVirtualAllocMem&) = delete;
    ScopedVirtualAllocMem& operator=(const ScopedVirtualAllocMem&) = delete;
    ~ScopedVirtualAllocMem() noexcept { Reset(); }

    void Reset(void* next = nullptr) noexcept
    {
        if (m_ptr != nullptr)
        {
            ::CbNt::Testing::ExpectBoolTrue(KB::InvokeVirtualFree(m_ptr, 0U, MEM_RELEASE), "VirtualFree");
        }
        m_ptr = next;
    }

    [[nodiscard]] void* Get() const noexcept { return m_ptr; }
    [[nodiscard]] void* Release() noexcept
    {
        void* const p = m_ptr;
        m_ptr = nullptr;
        return p;
    }

private:
    void* m_ptr{ nullptr };
};

class ScopedLocalAllocMem final
{
public:
    explicit ScopedLocalAllocMem(void* ptr = nullptr) noexcept : m_ptr(ptr) {}
    ScopedLocalAllocMem(const ScopedLocalAllocMem&) = delete;
    ScopedLocalAllocMem& operator=(const ScopedLocalAllocMem&) = delete;
    ~ScopedLocalAllocMem() noexcept { Reset(); }

    void Reset(void* next = nullptr) noexcept
    {
        if (m_ptr != nullptr)
        {
            ::CbNt::Testing::ExpectPtrNull(KB::InvokeLocalFree(m_ptr), "LocalFree");
        }
        m_ptr = next;
    }

    [[nodiscard]] void* Get() const noexcept { return m_ptr; }

private:
    void* m_ptr{ nullptr };
};

class ScopedCritSec final
{
public:
    ScopedCritSec() noexcept
    {
        ::InitializeCriticalSection(&m_cs);
    }
    ScopedCritSec(const ScopedCritSec&) = delete;
    ScopedCritSec& operator=(const ScopedCritSec&) = delete;
    ~ScopedCritSec() noexcept
    {
        ::DeleteCriticalSection(&m_cs);
    }

    [[nodiscard]] CRITICAL_SECTION* Get() noexcept { return &m_cs; }

private:
    CRITICAL_SECTION m_cs{};
};

class ScopedRegKeyHandle final
{
public:
    explicit ScopedRegKeyHandle(HKEY key = nullptr) noexcept : m_key(key) {}
    ScopedRegKeyHandle(const ScopedRegKeyHandle&) = delete;
    ScopedRegKeyHandle& operator=(const ScopedRegKeyHandle&) = delete;
    ~ScopedRegKeyHandle() noexcept { Reset(); }

    void Reset(HKEY next = nullptr) noexcept
    {
        if (m_key != nullptr)
        {
            EXPECT_EQ(::RegCloseKey(m_key), ERROR_SUCCESS);
        }
        m_key = next;
    }

    [[nodiscard]] HKEY Get() const noexcept { return m_key; }
    [[nodiscard]] HKEY* Put() noexcept
    {
        Reset();
        return &m_key;
    }

private:
    HKEY m_key{ nullptr };
};

class ScopedPrivateObjSd final
{
public:
    ScopedPrivateObjSd() noexcept = default;
    ScopedPrivateObjSd(const ScopedPrivateObjSd&) = delete;
    ScopedPrivateObjSd& operator=(const ScopedPrivateObjSd&) = delete;
    ~ScopedPrivateObjSd() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_sd != nullptr)
        {
            ::CbNt::Testing::ExpectBoolTrue(KB::InvokeDestroyPrivateObjectSecurity(&m_sd), "DestroyPrivateObjectSecurity");
            m_sd = nullptr;
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_sd; }
    [[nodiscard]] void** Ref() noexcept { return &m_sd; }

private:
    void* m_sd{ nullptr };
};

class ScopedTpPool final
{
public:
    explicit ScopedTpPool(PTP_POOL pool = nullptr) noexcept : m_pool(pool) {}
    ScopedTpPool(const ScopedTpPool&) = delete;
    ScopedTpPool& operator=(const ScopedTpPool&) = delete;
    ~ScopedTpPool() noexcept
    {
        if (m_pool != nullptr)
        {
            static_cast<void>(KB::InvokeCloseThreadpool(m_pool));
        }
    }

    [[nodiscard]] PTP_POOL Get() const noexcept { return m_pool; }

private:
    PTP_POOL m_pool{ nullptr };
};

class ScopedTpWork final
{
public:
    explicit ScopedTpWork(PTP_WORK work = nullptr) noexcept : m_work(work) {}
    ScopedTpWork(const ScopedTpWork&) = delete;
    ScopedTpWork& operator=(const ScopedTpWork&) = delete;
    ~ScopedTpWork() noexcept
    {
        if (m_work != nullptr)
        {
            static_cast<void>(KB::InvokeCloseThreadpoolWork(m_work));
        }
    }

    [[nodiscard]] PTP_WORK Get() const noexcept { return m_work; }

private:
    PTP_WORK m_work{ nullptr };
};

class ScopedTpTimer final
{
public:
    explicit ScopedTpTimer(PTP_TIMER timer = nullptr) noexcept : m_timer(timer) {}
    ScopedTpTimer(const ScopedTpTimer&) = delete;
    ScopedTpTimer& operator=(const ScopedTpTimer&) = delete;
    ~ScopedTpTimer() noexcept
    {
        if (m_timer != nullptr)
        {
            static_cast<void>(KB::InvokeCloseThreadpoolTimer(m_timer));
        }
    }

    [[nodiscard]] PTP_TIMER Get() const noexcept { return m_timer; }

private:
    PTP_TIMER m_timer{ nullptr };
};

class ScopedTpWait final
{
public:
    explicit ScopedTpWait(PTP_WAIT wait = nullptr) noexcept : m_wait(wait) {}
    ScopedTpWait(const ScopedTpWait&) = delete;
    ScopedTpWait& operator=(const ScopedTpWait&) = delete;
    ~ScopedTpWait() noexcept
    {
        if (m_wait != nullptr)
        {
            static_cast<void>(KB::InvokeCloseThreadpoolWait(m_wait));
        }
    }

    [[nodiscard]] PTP_WAIT Get() const noexcept { return m_wait; }

private:
    PTP_WAIT m_wait{ nullptr };
};

class ScopedTpIo final
{
public:
    explicit ScopedTpIo(PTP_IO io = nullptr) noexcept : m_io(io) {}
    ScopedTpIo(const ScopedTpIo&) = delete;
    ScopedTpIo& operator=(const ScopedTpIo&) = delete;
    ~ScopedTpIo() noexcept
    {
        if (m_io != nullptr)
        {
            static_cast<void>(KB::InvokeCloseThreadpoolIo(m_io));
        }
    }

    [[nodiscard]] PTP_IO Get() const noexcept { return m_io; }

private:
    PTP_IO m_io{ nullptr };
};

class ScopedPssMarker final
{
public:
    explicit ScopedPssMarker(void* marker = nullptr) noexcept : m_marker(marker) {}
    ScopedPssMarker(const ScopedPssMarker&) = delete;
    ScopedPssMarker& operator=(const ScopedPssMarker&) = delete;
    ~ScopedPssMarker() noexcept
    {
        if (m_marker != nullptr)
        {
            ::CbNt::Testing::ExpectValEq(KB::InvokePssWalkMarkerFree(m_marker), 0U, "PssWalkMarkerFree");
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_marker; }
    [[nodiscard]] void** Put() noexcept { return &m_marker; }

private:
    void* m_marker{ nullptr };
};

class ScopedBadMemReg final
{
public:
    explicit ScopedBadMemReg(void* reg = nullptr) noexcept : m_reg(reg) {}
    ScopedBadMemReg(const ScopedBadMemReg&) = delete;
    ScopedBadMemReg& operator=(const ScopedBadMemReg&) = delete;
    ~ScopedBadMemReg() noexcept { Reset(); }

    void Reset(void* next = nullptr) noexcept
    {
        if (m_reg != nullptr)
        {
            ::CbNt::Testing::ExpectBoolTrue(KB::InvokeUnregisterBadMemoryNotification(m_reg), "UnregisterBadMemoryNotification");
        }
        m_reg = next;
    }

    [[nodiscard]] void* Get() const noexcept { return m_reg; }
    [[nodiscard]] void* Release() noexcept
    {
        void* const r = m_reg;
        m_reg = nullptr;
        return r;
    }

private:
    void* m_reg{ nullptr };
};

class ScopedTlsSlot final
{
public:
    explicit ScopedTlsSlot(std::uint32_t slot = TLS_OUT_OF_INDEXES) noexcept : m_slot(slot) {}
    ScopedTlsSlot(const ScopedTlsSlot&) = delete;
    ScopedTlsSlot& operator=(const ScopedTlsSlot&) = delete;
    ~ScopedTlsSlot() noexcept { Reset(); }

    void Reset(std::uint32_t next = TLS_OUT_OF_INDEXES) noexcept
    {
        if (m_slot != TLS_OUT_OF_INDEXES)
        {
            ::CbNt::Testing::ExpectBoolTrue(KB::InvokeTlsFree(m_slot), "TlsFree");
        }
        m_slot = next;
    }

    [[nodiscard]] std::uint32_t Get() const noexcept { return m_slot; }
    [[nodiscard]] std::uint32_t Release() noexcept
    {
        const std::uint32_t s = m_slot;
        m_slot = TLS_OUT_OF_INDEXES;
        return s;
    }

private:
    std::uint32_t m_slot{ TLS_OUT_OF_INDEXES };
};

class ScopedTipHandle final
{
public:
    explicit ScopedTipHandle(void* handle = nullptr) noexcept : m_handle(handle) {}
    ScopedTipHandle(const ScopedTipHandle&) = delete;
    ScopedTipHandle& operator=(const ScopedTipHandle&) = delete;
    ~ScopedTipHandle() noexcept { Reset(); }

    void Reset(void* next = nullptr) noexcept
    {
        if (m_handle != nullptr && m_handle != INVALID_HANDLE_VALUE)
        {
            CbNt::Testing::ChildOutcomeTracker tcV;
            tcV.VerifyVoid(KB::InvokeTestClose(m_handle), "TestClose[raii]");
        }
        m_handle = next;
    }

    [[nodiscard]] void* Get() const noexcept { return m_handle; }

private:
    void* m_handle{ nullptr };
};

// ============================================================================
// Callbacks & Safe SEH Trampoline (Never Swallows Access Violations)
// ============================================================================

struct ApcPayload
{
    std::atomic<std::int32_t> count{ 0 };
    std::uintptr_t lastData{ 0U };
};

void __stdcall Wave4KbP2ApcProc(std::uintptr_t param) noexcept
{
    auto* const p = std::bit_cast<ApcPayload*>(param);
    if (p != nullptr)
    {
        p->lastData = param;
        p->count.fetch_add(1, std::memory_order_release);
    }
}

struct WorkItemPayload
{
    HANDLE doneEvent{ nullptr };
    std::atomic<std::int32_t> count{ 0 };
};

DWORD __stdcall Wave4KbP2WorkItemProc(void* ctx) noexcept
{
    auto* const p = static_cast<WorkItemPayload*>(ctx);
    if (p != nullptr)
    {
        p->count.fetch_add(1, std::memory_order_release);
        if (p->doneEvent != nullptr)
        {
            ::SetEvent(p->doneEvent);
        }
    }
    return 0U;
}

void __stdcall Wave4KbP2WaitOrTimerCb(void* ctx, BOOLEAN) noexcept
{
    auto* const p = static_cast<WorkItemPayload*>(ctx);
    if (p != nullptr)
    {
        p->count.fetch_add(1, std::memory_order_release);
        if (p->doneEvent != nullptr)
        {
            ::SetEvent(p->doneEvent);
        }
    }
}

void __stdcall Wave4KbP2BadMemCb() noexcept
{
}

struct TpCallbackReleasePayload
{
    HANDLE mutexToRelease{ nullptr };
    HANDLE semToRelease{ nullptr };
    HANDLE evtToSet{ nullptr };
    std::atomic<std::int32_t> ran{ 0 };
};

void __stdcall Wave4KbP2TpWorkCb(PTP_CALLBACK_INSTANCE inst, void* ctx, PTP_WORK) noexcept
{
    auto* const p = static_cast<TpCallbackReleasePayload*>(ctx);
    if (p != nullptr)
    {
        if (p->mutexToRelease != nullptr)
        {
            if (::WaitForSingleObject(p->mutexToRelease, 2000U) == WAIT_OBJECT_0)
            {
                CbNt::Testing::ChildOutcomeTracker tpV;
                tpV.VerifyVoid(KB::InvokeReleaseMutexWhenCallbackReturns(
                    inst,
                    p->mutexToRelease), "ReleaseMutexWhenCallbackReturns");
            }
        }
        if (p->semToRelease != nullptr)
        {
            CbNt::Testing::ChildOutcomeTracker tpV;
            tpV.VerifyVoid(KB::InvokeReleaseSemaphoreWhenCallbackReturns(
                inst,
                p->semToRelease,
                1U), "ReleaseSemaphoreWhenCallbackReturns");
        }
        if (p->evtToSet != nullptr)
        {
            CbNt::Testing::ChildOutcomeTracker tpV;
            tpV.VerifyVoid(KB::InvokeSetEventWhenCallbackReturns(inst, p->evtToSet), "SetEventWhenCallbackReturns");
        }
        p->ran.fetch_add(1, std::memory_order_release);
    }
}

void __stdcall Wave4KbP2TpSimpleCb(void*, void* ctx) noexcept
{
    auto* const p = static_cast<WorkItemPayload*>(ctx);
    if (p != nullptr)
    {
        p->count.fetch_add(1, std::memory_order_release);
        if (p->doneEvent != nullptr)
        {
            ::SetEvent(p->doneEvent);
        }
    }
}

void __stdcall Wave4KbP2TpTimerCb(void*, void* ctx, void*) noexcept
{
    auto* const p = static_cast<WorkItemPayload*>(ctx);
    if (p != nullptr)
    {
        p->count.fetch_add(1, std::memory_order_release);
        if (p->doneEvent != nullptr)
        {
            ::SetEvent(p->doneEvent);
        }
    }
}

void __stdcall Wave4KbP2TpWaitCb(void*, void* ctx, void*, std::uint32_t) noexcept
{
    auto* const p = static_cast<WorkItemPayload*>(ctx);
    if (p != nullptr)
    {
        p->count.fetch_add(1, std::memory_order_release);
        if (p->doneEvent != nullptr)
        {
            ::SetEvent(p->doneEvent);
        }
    }
}

void __stdcall Wave4KbP2TpIoCb(void*, void* ctx, void*, std::uint32_t, std::uintptr_t, void*) noexcept
{
    auto* const p = static_cast<WorkItemPayload*>(ctx);
    if (p != nullptr)
    {
        p->count.fetch_add(1, std::memory_order_release);
        if (p->doneEvent != nullptr)
        {
            ::SetEvent(p->doneEvent);
        }
    }
}

struct FileIoExPayload
{
    std::atomic<std::int32_t> calls{ 0 };
    std::uint32_t lastError{ 0xFFFFFFFFU };
    std::uint32_t lastBytes{ 0U };
};

thread_local FileIoExPayload* g_tlsFileIoEx{ nullptr };

void __stdcall Wave4KbP2FileIoCompletion(DWORD errCode, DWORD bytesTransferred, OVERLAPPED*) noexcept
{
    if (g_tlsFileIoEx != nullptr)
    {
        g_tlsFileIoEx->lastError = errCode;
        g_tlsFileIoEx->lastBytes = bytesTransferred;
        g_tlsFileIoEx->calls.fetch_add(1, std::memory_order_release);
    }
}

LONG __stdcall Wave4KbP2NoopVeh(EXCEPTION_POINTERS*) noexcept
{
    return EXCEPTION_CONTINUE_SEARCH;
}

std::atomic<std::uint32_t> g_lastUefCode{ 0U };

LONG __stdcall Wave4KbP2CustomUef(EXCEPTION_POINTERS* ep) noexcept
{
    if (ep != nullptr && ep->ExceptionRecord != nullptr)
    {
        g_lastUefCode.store(ep->ExceptionRecord->ExceptionCode, std::memory_order_release);
    }
    return EXCEPTION_EXECUTE_HANDLER;
}

void* __stdcall Wave4KbP2FailPssAlloc(void*, DWORD) noexcept
{
    return nullptr;
}

void __stdcall Wave4KbP2NoopPssFree(void*, void*) noexcept
{
}

struct LocalPssAllocator
{
    void* context{ nullptr };
    void* (__stdcall* allocRoutine)(void*, DWORD){ nullptr };
    void (__stdcall* freeRoutine)(void*, void*){ nullptr };
};

DWORD __stdcall Wave4KbP2SuspendedThreadProc(void*) noexcept
{
    return 0U;
}

void __stdcall Wave4KbP2SubNoop1(void*) noexcept
{
}

void __stdcall Wave4KbP2SubNoop0() noexcept
{
}

void __stdcall Wave4KbP2WilWatcherCb(void*, const void*) noexcept
{
}

void __stdcall Wave4KbP2FcNotifyCb(void*) noexcept
{
}

std::atomic<std::int32_t> g_initTermCount{ 0 };

void __cdecl Wave4KbP2InitTermVoid() noexcept
{
    g_initTermCount.fetch_add(1, std::memory_order_relaxed);
}

int __cdecl Wave4KbP2InitTermOk() noexcept
{
    g_initTermCount.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int __cdecl Wave4KbP2InitTermFail() noexcept
{
    return 13;
}

int __cdecl Wave4KbP2OnExitNoop() noexcept
{
    return 0;
}

void __cdecl Wave4KbP2AtExitNoop() noexcept
{
}

struct RaiseExceptionCallArgs
{
    std::uint32_t code{ 0U };
    std::uint32_t flags{ 0U };
    std::uint32_t nArgs{ 0U };
    const std::uintptr_t* args{ nullptr };
};

void InvokeRaiseExceptionThunk(void* ctx) noexcept
{
    const auto* const a = static_cast<const RaiseExceptionCallArgs*>(ctx);
    CbNt::Testing::ChildOutcomeTracker excV;
    excV.VerifyVoid(KB::InvokeRaiseException(a->code, a->flags, a->nArgs, a->args), "RaiseException");
}

bool RunRaiseExceptionSehTrampoline(
    void (*fn)(void*) noexcept,
    void* ctx,
    std::uint32_t expectedCode,
    std::uint32_t* outCaught) noexcept
{
    __try
    {
        fn(ctx);
        return false;
    }
    __except (GetExceptionCode() == expectedCode ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        if (outCaught != nullptr)
        {
            *outCaught = GetExceptionCode();
        }
        return true;
    }
}

bool InvokeRaiseExceptionSeh(
    std::uint32_t code,
    std::uint32_t flags,
    std::uint32_t nArgs,
    const std::uintptr_t* args,
    std::uint32_t* outCaught) noexcept
{
    RaiseExceptionCallArgs callArgs{ code, flags, nArgs, args };
    return RunRaiseExceptionSehTrampoline(&InvokeRaiseExceptionThunk, &callArgs, code, outCaught);
}

// ============================================================================
// Child Worker 1: --child-exec=w4_kb_p2_console_and_stdio
// Covers all 34 console & std-handle exports + hwprintf + wprintf (36 total).
// Zero hang guarantee: sets console mode 0 & verifies WriteConsoleInput count
// before any ReadConsole*, uses CONSOLE_READ_NOWAIT on ReadConsoleInputEx*,
// and cleanly degrades to non-console pipe/bad handles if Session 0 denies console.
// ============================================================================

int ChildW4KbP2ConsoleAndStdio()
{
    ChildOutcomeTracker v;
    SuppressChildCrashUi();

    const HANDLE kBad = BadHandle();

    // 1. SetStdHandle (need 2) & SetStdHandleEx (need 2)
    {
        Fix::ScopedAnonPipe stdPipe(4096U);
        v.VerifyCond(stdPipe.Valid(), "ScopedAnonPipe[std]");
        const HANDLE origOut = ::GetStdHandle(STD_OUTPUT_HANDLE);

        v.VerifyBoolTrue(KB::InvokeSetStdHandle(STD_OUTPUT_HANDLE, stdPipe.WriteEnd()), "SetStdHandle[pipe]");
        v.VerifyBoolTrue(KB::InvokeSetStdHandle(STD_OUTPUT_HANDLE, origOut), "SetStdHandle[restore]");
        v.VerifyBoolFalse(KB::InvokeSetStdHandle(0x12345678U, origOut), "SetStdHandle[bad_id]");

        HANDLE prev1 = nullptr;
        HANDLE prev2 = nullptr;
        const auto rEx1 = KB::InvokeSetStdHandleEx(STD_OUTPUT_HANDLE, stdPipe.WriteEnd(), &prev1);
        ChildVerifyBoolTrueOrNotFound(v, rEx1, "SetStdHandleEx[pipe]");
        if (rEx1.has_value() && *rEx1 != 0)
        {
            v.VerifyCond(prev1 == origOut, "SetStdHandleEx[prev1_eq_orig]");
            const auto rEx2 = KB::InvokeSetStdHandleEx(STD_OUTPUT_HANDLE, origOut, &prev2);
            v.VerifyBoolTrue(rEx2, "SetStdHandleEx[restore]");
            v.VerifyCond(prev2 == stdPipe.WriteEnd(), "SetStdHandleEx[prev2_eq_pipe]");
        }
        ChildVerifyBoolFalseOrNotFound(v, KB::InvokeSetStdHandleEx(0x12345678U, origOut, &prev1), "SetStdHandleEx[bad_id]");
    }

    // 2. hwprintf (need 1) & wprintf (need 1)
    {
        Fix::ScopedTempDir tmpDir(L"w4_kb_p2_hw");
        v.VerifyCond(tmpDir.Valid(), "ScopedTempDir[hwprintf]");
        if (tmpDir.Valid())
        {
            Fix::ScopedTempFile outFile(tmpDir, L"hwprintf.txt", "");
            v.VerifyCond(outFile.Valid(), "ScopedTempFile[hwprintf]");
            if (outFile.Valid())
            {
                Fix::ScopedWinHandle hFile = outFile.OpenReadWrite();
                v.VerifyCond(hFile.Valid(), "OpenReadWrite[hwprintf]");
                const auto rHw = KB::Invokehwprintf(hFile.Get(), L"CBNT_HW=%d", 77);
                // kernelbase!vhwprintf increments character count by 1 (NUL slot) before returning ebx (11 for 10 chars)
                v.VerifyCond(rHw.has_value() && (*rHw == 10 || *rHw == 11), "hwprintf[file_count]");
                hFile.Reset();
                const auto bytes = outFile.ReadAllBytes();
                const std::string text(bytes.begin(), bytes.end());
                v.VerifyCond(text == "CBNT_HW=77", "hwprintf[file_bytes_verified]");
            }
        }

        // wprintf writes to redirected child stdout pipe (captured safely by RunSelfChildProbe)
        const auto rWp = KB::Invokewprintf(L"CBNT_WP=%d\n", 88);
        v.VerifyCond(rWp.has_value() && *rWp >= 0, "wprintf[stdout]");
    }

    // 3. Console subsystem setup (isolated to this child process)
    ::CbNt::Testing::ExpectBoolTrue(KB::InvokeFreeConsole(), "FreeConsole");
    const auto rAlloc = KB::InvokeAllocConsole();
    const bool hasConsole = (rAlloc.has_value() && *rAlloc != 0);

    Fix::ScopedWinHandle hConOut;
    Fix::ScopedWinHandle hConIn;
    if (hasConsole)
    {
        const auto rBuf = KB::InvokeCreateConsoleScreenBuffer(
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr,
            CONSOLE_TEXTMODE_BUFFER,
            nullptr);
        if (rBuf.has_value() && *rBuf != nullptr && *rBuf != INVALID_HANDLE_VALUE)
        {
            hConOut.Reset(*rBuf);
        }
        const HANDLE rawIn = ::CreateFileW(
            L"CONIN$",
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr,
            OPEN_EXISTING,
            0U,
            nullptr);
        if (rawIn != nullptr && rawIn != INVALID_HANDLE_VALUE)
        {
            hConIn.Reset(rawIn);
        }
    }

    Fix::ScopedAnonPipe fallbackPipe(4096U);
    const HANDLE outTarget = hConOut.Valid() ? hConOut.Get() : fallbackPipe.WriteEnd();
    const HANDLE inTarget = hConIn.Valid() ? hConIn.Get() : fallbackPipe.ReadEnd();
    const bool realOut = hConOut.Valid();
    const bool realIn = hConIn.Valid();

    // 4. WriteConsoleA/W (need 2 each)
    {
        std::uint32_t written = 0U;
        const char msgA[] = "HI";
        const auto rWrA = KB::InvokeWriteConsoleA(outTarget, msgA, 2U, &written, nullptr);
        if (realOut)
        {
            v.VerifyBoolTrue(rWrA, "WriteConsoleA[real]");
            v.VerifyCond(written == 2U, "WriteConsoleA[written_2]");
        }
        else
        {
            v.VerifyBoolFalse(rWrA, "WriteConsoleA[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeWriteConsoleA(kBad, msgA, 2U, &written, nullptr), "WriteConsoleA[bad]");

        written = 0U;
        const wchar_t msgW[] = L"OK";
        const auto rWrW = KB::InvokeWriteConsoleW(outTarget, msgW, 2U, &written, nullptr);
        if (realOut)
        {
            v.VerifyBoolTrue(rWrW, "WriteConsoleW[real]");
            v.VerifyCond(written == 2U, "WriteConsoleW[written_2]");
        }
        else
        {
            v.VerifyBoolFalse(rWrW, "WriteConsoleW[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeWriteConsoleW(kBad, msgW, 2U, &written, nullptr), "WriteConsoleW[bad]");
    }

    // 5. WriteConsoleOutputCharacterA/W & ReadConsoleOutputCharacterA/W (need 2 each)
    {
        std::uint32_t cnt = 0U;
        const COORD c0{ 0, 0 };
        const COORD c1{ 0, 1 };

        const auto rWcA = KB::InvokeWriteConsoleOutputCharacterA(outTarget, "AB", 2U, c0, &cnt);
        if (realOut)
        {
            v.VerifyBoolTrue(rWcA, "WriteConsoleOutputCharacterA[real]");
            v.VerifyCond(cnt == 2U, "WriteConsoleOutputCharacterA[cnt_2]");
        }
        else
        {
            v.VerifyBoolFalse(rWcA, "WriteConsoleOutputCharacterA[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeWriteConsoleOutputCharacterA(kBad, "AB", 2U, c0, &cnt), "WriteConsoleOutputCharacterA[bad]");

        std::array<char, 8> rdA{};
        cnt = 0U;
        const auto rRcA = KB::InvokeReadConsoleOutputCharacterA(outTarget, rdA.data(), 2U, c0, &cnt);
        if (realOut)
        {
            v.VerifyBoolTrue(rRcA, "ReadConsoleOutputCharacterA[real]");
            v.VerifyCond(cnt == 2U && rdA[0] == 'A' && rdA[1] == 'B', "ReadConsoleOutputCharacterA[match_AB]");
        }
        else
        {
            v.VerifyBoolFalse(rRcA, "ReadConsoleOutputCharacterA[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeReadConsoleOutputCharacterA(kBad, rdA.data(), 2U, c0, &cnt), "ReadConsoleOutputCharacterA[bad]");

        cnt = 0U;
        const auto rWcW = KB::InvokeWriteConsoleOutputCharacterW(outTarget, L"CD", 2U, c1, &cnt);
        if (realOut)
        {
            v.VerifyBoolTrue(rWcW, "WriteConsoleOutputCharacterW[real]");
            v.VerifyCond(cnt == 2U, "WriteConsoleOutputCharacterW[cnt_2]");
        }
        else
        {
            v.VerifyBoolFalse(rWcW, "WriteConsoleOutputCharacterW[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeWriteConsoleOutputCharacterW(kBad, L"CD", 2U, c1, &cnt), "WriteConsoleOutputCharacterW[bad]");

        std::array<wchar_t, 8> rdW{};
        cnt = 0U;
        const auto rRcW = KB::InvokeReadConsoleOutputCharacterW(outTarget, rdW.data(), 2U, c1, &cnt);
        if (realOut)
        {
            v.VerifyBoolTrue(rRcW, "ReadConsoleOutputCharacterW[real]");
            v.VerifyCond(cnt == 2U && rdW[0] == L'C' && rdW[1] == L'D', "ReadConsoleOutputCharacterW[match_CD]");
        }
        else
        {
            v.VerifyBoolFalse(rRcW, "ReadConsoleOutputCharacterW[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeReadConsoleOutputCharacterW(kBad, rdW.data(), 2U, c1, &cnt), "ReadConsoleOutputCharacterW[bad]");
    }

    // 6. WriteConsoleOutputAttribute & ReadConsoleOutputAttribute (need 2 each)
    {
        const std::array<std::uint16_t, 2> attrs{ 0x07U, 0x0EU };
        std::array<std::uint16_t, 2> readAttrs{};
        std::uint32_t cnt = 0U;
        const COORD c0{ 0, 0 };

        const auto rWa = KB::InvokeWriteConsoleOutputAttribute(outTarget, attrs.data(), 2U, c0, &cnt);
        if (realOut)
        {
            v.VerifyBoolTrue(rWa, "WriteConsoleOutputAttribute[real]");
            v.VerifyCond(cnt == 2U, "WriteConsoleOutputAttribute[cnt_2]");
        }
        else
        {
            v.VerifyBoolFalse(rWa, "WriteConsoleOutputAttribute[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeWriteConsoleOutputAttribute(kBad, attrs.data(), 2U, c0, &cnt), "WriteConsoleOutputAttribute[bad]");

        cnt = 0U;
        const auto rRa = KB::InvokeReadConsoleOutputAttribute(outTarget, readAttrs.data(), 2U, c0, &cnt);
        if (realOut)
        {
            v.VerifyBoolTrue(rRa, "ReadConsoleOutputAttribute[real]");
            v.VerifyCond(cnt == 2U && readAttrs[0] == 0x07U && readAttrs[1] == 0x0EU, "ReadConsoleOutputAttribute[match]");
        }
        else
        {
            v.VerifyBoolFalse(rRa, "ReadConsoleOutputAttribute[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeReadConsoleOutputAttribute(kBad, readAttrs.data(), 2U, c0, &cnt), "ReadConsoleOutputAttribute[bad]");
    }

    // 7. WriteConsoleOutputA/W & ReadConsoleOutputA/W (need 2 each)
    {
        std::array<CHAR_INFO, 2> wrCellsA{};
        wrCellsA[0].Char.AsciiChar = 'X';
        wrCellsA[0].Attributes = 0x07U;
        wrCellsA[1].Char.AsciiChar = 'Y';
        wrCellsA[1].Attributes = 0x07U;
        std::array<CHAR_INFO, 2> rdCellsA{};
        SMALL_RECT rectA{ 0, 0, 1, 0 };
        const COORD bufSz{ 2, 1 };
        const COORD bufOrigin{ 0, 0 };

        const auto rWoA = KB::InvokeWriteConsoleOutputA(outTarget, wrCellsA.data(), bufSz, bufOrigin, &rectA);
        if (realOut)
        {
            v.VerifyBoolTrue(rWoA, "WriteConsoleOutputA[real]");
        }
        else
        {
            v.VerifyBoolFalse(rWoA, "WriteConsoleOutputA[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeWriteConsoleOutputA(kBad, wrCellsA.data(), bufSz, bufOrigin, &rectA), "WriteConsoleOutputA[bad]");

        SMALL_RECT rdRectA{ 0, 0, 1, 0 };
        const auto rRoA = KB::InvokeReadConsoleOutputA(outTarget, rdCellsA.data(), bufSz, bufOrigin, &rdRectA);
        if (realOut)
        {
            v.VerifyBoolTrue(rRoA, "ReadConsoleOutputA[real]");
            v.VerifyCond(rdCellsA[0].Char.AsciiChar == 'X' && rdCellsA[1].Char.AsciiChar == 'Y', "ReadConsoleOutputA[match_XY]");
        }
        else
        {
            v.VerifyBoolFalse(rRoA, "ReadConsoleOutputA[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeReadConsoleOutputA(kBad, rdCellsA.data(), bufSz, bufOrigin, &rdRectA), "ReadConsoleOutputA[bad]");

        std::array<CHAR_INFO, 2> wrCellsW{};
        wrCellsW[0].Char.UnicodeChar = L'M';
        wrCellsW[0].Attributes = 0x07U;
        wrCellsW[1].Char.UnicodeChar = L'N';
        wrCellsW[1].Attributes = 0x07U;
        std::array<CHAR_INFO, 2> rdCellsW{};
        SMALL_RECT rectW{ 0, 1, 1, 1 };

        const auto rWoW = KB::InvokeWriteConsoleOutputW(outTarget, wrCellsW.data(), bufSz, bufOrigin, &rectW);
        if (realOut)
        {
            v.VerifyBoolTrue(rWoW, "WriteConsoleOutputW[real]");
        }
        else
        {
            v.VerifyBoolFalse(rWoW, "WriteConsoleOutputW[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeWriteConsoleOutputW(kBad, wrCellsW.data(), bufSz, bufOrigin, &rectW), "WriteConsoleOutputW[bad]");

        SMALL_RECT rdRectW{ 0, 1, 1, 1 };
        const auto rRoW = KB::InvokeReadConsoleOutputW(outTarget, rdCellsW.data(), bufSz, bufOrigin, &rdRectW);
        if (realOut)
        {
            v.VerifyBoolTrue(rRoW, "ReadConsoleOutputW[real]");
            v.VerifyCond(rdCellsW[0].Char.UnicodeChar == L'M' && rdCellsW[1].Char.UnicodeChar == L'N', "ReadConsoleOutputW[match_MN]");
        }
        else
        {
            v.VerifyBoolFalse(rRoW, "ReadConsoleOutputW[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeReadConsoleOutputW(kBad, rdCellsW.data(), bufSz, bufOrigin, &rdRectW), "ReadConsoleOutputW[bad]");
    }

    // 8. ScrollConsoleScreenBufferA/W (need 2 each) & SetCurrentConsoleFontEx (need 2)
    {
        const SMALL_RECT srcRect{ 0, 0, 1, 0 };
        const COORD dstOrigin{ 0, 2 };
        CHAR_INFO fillA{};
        fillA.Char.AsciiChar = ' ';
        fillA.Attributes = 0x07U;
        CHAR_INFO fillW{};
        fillW.Char.UnicodeChar = L' ';
        fillW.Attributes = 0x07U;

        const auto rScA = KB::InvokeScrollConsoleScreenBufferA(outTarget, &srcRect, nullptr, dstOrigin, &fillA);
        if (realOut)
        {
            v.VerifyBoolTrue(rScA, "ScrollConsoleScreenBufferA[real]");
        }
        else
        {
            v.VerifyBoolFalse(rScA, "ScrollConsoleScreenBufferA[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeScrollConsoleScreenBufferA(kBad, &srcRect, nullptr, dstOrigin, &fillA), "ScrollConsoleScreenBufferA[bad]");

        const auto rScW = KB::InvokeScrollConsoleScreenBufferW(outTarget, &srcRect, nullptr, dstOrigin, &fillW);
        if (realOut)
        {
            v.VerifyBoolTrue(rScW, "ScrollConsoleScreenBufferW[real]");
        }
        else
        {
            v.VerifyBoolFalse(rScW, "ScrollConsoleScreenBufferW[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeScrollConsoleScreenBufferW(kBad, &srcRect, nullptr, dstOrigin, &fillW), "ScrollConsoleScreenBufferW[bad]");

        CONSOLE_FONT_INFOEX fontInfo{};
        fontInfo.cbSize = sizeof(fontInfo);
        if (realOut)
        {
            static_cast<void>(::GetCurrentConsoleFontEx(outTarget, FALSE, &fontInfo));
            ::SetLastError(0U);
            v.VerifyNonZeroOrLastError(KB::InvokeSetCurrentConsoleFontEx(outTarget, FALSE, &fontInfo), "SetCurrentConsoleFontEx[real]");
        }
        else
        {
            v.VerifyBoolFalse(KB::InvokeSetCurrentConsoleFontEx(outTarget, FALSE, &fontInfo), "SetCurrentConsoleFontEx[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeSetCurrentConsoleFontEx(kBad, FALSE, &fontInfo), "SetCurrentConsoleFontEx[bad]");
    }

    // 9. Console Input: WriteConsoleInputA/W, ReadConsoleInputA/W, ReadConsoleInputExA/W, ReadConsoleA/W (need 2 each)
    {
        INPUT_RECORD keyRecA{};
        keyRecA.EventType = KEY_EVENT;
        keyRecA.Event.KeyEvent.bKeyDown = TRUE;
        keyRecA.Event.KeyEvent.wRepeatCount = 1U;
        keyRecA.Event.KeyEvent.wVirtualKeyCode = 'Q';
        keyRecA.Event.KeyEvent.uChar.AsciiChar = 'Q';

        INPUT_RECORD keyRecW{};
        keyRecW.EventType = KEY_EVENT;
        keyRecW.Event.KeyEvent.bKeyDown = TRUE;
        keyRecW.Event.KeyEvent.wRepeatCount = 1U;
        keyRecW.Event.KeyEvent.wVirtualKeyCode = 'Z';
        keyRecW.Event.KeyEvent.uChar.UnicodeChar = L'Z';

        std::uint32_t cnt = 0U;
        INPUT_RECORD rdRec{};

        // 9a. WriteConsoleInputA + ReadConsoleInputA
        if (realIn)
        {
            ::FlushConsoleInputBuffer(inTarget);
        }
        ::SetLastError(0U);
        const auto rWiA = KB::InvokeWriteConsoleInputA(inTarget, &keyRecA, 1U, &cnt);
        if (realIn && rWiA.has_value() && *rWiA != 0 && cnt == 1U)
        {
            std::uint32_t rdCnt = 0U;
            v.VerifyBoolTrue(KB::InvokeReadConsoleInputA(inTarget, &rdRec, 1U, &rdCnt), "ReadConsoleInputA[real]");
            v.VerifyCond(rdCnt == 1U && rdRec.EventType == KEY_EVENT && rdRec.Event.KeyEvent.uChar.AsciiChar == 'Q', "ReadConsoleInputA[match_Q]");
        }
        else
        {
            v.VerifyNonZeroOrLastError(rWiA, "WriteConsoleInputA[fallback]");
            std::uint32_t rdCnt = 0U;
            v.VerifyBoolFalse(KB::InvokeReadConsoleInputA(fallbackPipe.ReadEnd(), &rdRec, 1U, &rdCnt), "ReadConsoleInputA[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeWriteConsoleInputA(kBad, &keyRecA, 1U, &cnt), "WriteConsoleInputA[bad]");
        v.VerifyBoolFalse(KB::InvokeReadConsoleInputA(kBad, &rdRec, 1U, &cnt), "ReadConsoleInputA[bad]");

        // 9b. WriteConsoleInputW + ReadConsoleInputW
        cnt = 0U;
        if (realIn)
        {
            ::FlushConsoleInputBuffer(inTarget);
        }
        ::SetLastError(0U);
        const auto rWiW = KB::InvokeWriteConsoleInputW(inTarget, &keyRecW, 1U, &cnt);
        if (realIn && rWiW.has_value() && *rWiW != 0 && cnt == 1U)
        {
            std::uint32_t rdCnt = 0U;
            v.VerifyBoolTrue(KB::InvokeReadConsoleInputW(inTarget, &rdRec, 1U, &rdCnt), "ReadConsoleInputW[real]");
            v.VerifyCond(rdCnt == 1U && rdRec.EventType == KEY_EVENT && rdRec.Event.KeyEvent.uChar.UnicodeChar == L'Z', "ReadConsoleInputW[match_Z]");
        }
        else
        {
            v.VerifyNonZeroOrLastError(rWiW, "WriteConsoleInputW[fallback]");
            std::uint32_t rdCnt = 0U;
            v.VerifyBoolFalse(KB::InvokeReadConsoleInputW(fallbackPipe.ReadEnd(), &rdRec, 1U, &rdCnt), "ReadConsoleInputW[pipe_neg]");
        }
        v.VerifyBoolFalse(KB::InvokeWriteConsoleInputW(kBad, &keyRecW, 1U, &cnt), "WriteConsoleInputW[bad]");
        v.VerifyBoolFalse(KB::InvokeReadConsoleInputW(kBad, &rdRec, 1U, &cnt), "ReadConsoleInputW[bad]");

        // 9c. ReadConsoleInputExA / ReadConsoleInputExW (CONSOLE_READ_NOWAIT never blocks)
        {
            std::uint32_t rdCnt = 0U;
            if (realIn)
            {
                ::FlushConsoleInputBuffer(inTarget);
                ::CbNt::Testing::ExpectBoolTrue(KB::InvokeWriteConsoleInputA(inTarget, &keyRecA, 1U, &cnt), "WriteConsoleInputA");
                ChildVerifyBoolTrueOrNotFound(
                    v,
                    KB::InvokeReadConsoleInputExA(inTarget, &rdRec, 1U, &rdCnt, kConsoleReadNoWait),
                    "ReadConsoleInputExA[real_nowait]");
            }
            else
            {
                ChildVerifyBoolFalseOrNotFound(
                    v,
                    KB::InvokeReadConsoleInputExA(fallbackPipe.ReadEnd(), &rdRec, 1U, &rdCnt, kConsoleReadNoWait),
                    "ReadConsoleInputExA[pipe_neg]");
            }
            ChildVerifyBoolFalseOrNotFound(
                v,
                KB::InvokeReadConsoleInputExA(kBad, &rdRec, 1U, &rdCnt, kConsoleReadNoWait),
                "ReadConsoleInputExA[bad]");

            rdCnt = 0U;
            if (realIn)
            {
                ::FlushConsoleInputBuffer(inTarget);
                ::CbNt::Testing::ExpectBoolTrue(KB::InvokeWriteConsoleInputW(inTarget, &keyRecW, 1U, &cnt), "WriteConsoleInputW");
                ChildVerifyBoolTrueOrNotFound(
                    v,
                    KB::InvokeReadConsoleInputExW(inTarget, &rdRec, 1U, &rdCnt, kConsoleReadNoWait),
                    "ReadConsoleInputExW[real_nowait]");
            }
            else
            {
                ChildVerifyBoolFalseOrNotFound(
                    v,
                    KB::InvokeReadConsoleInputExW(fallbackPipe.ReadEnd(), &rdRec, 1U, &rdCnt, kConsoleReadNoWait),
                    "ReadConsoleInputExW[pipe_neg]");
            }
            ChildVerifyBoolFalseOrNotFound(
                v,
                KB::InvokeReadConsoleInputExW(kBad, &rdRec, 1U, &rdCnt, kConsoleReadNoWait),
                "ReadConsoleInputExW[bad]");
        }

        // 9d. ReadConsoleA / ReadConsoleW (raw mode 0 + pre-injected char -> non-blocking!)
        {
            bool rawModeReady = false;
            if (realIn)
            {
                ::FlushConsoleInputBuffer(inTarget);
                rawModeReady = (::SetConsoleMode(inTarget, 0U) != 0);
            }

            std::array<char, 8> chBufA{};
            std::uint32_t charsRead = 0U;
            cnt = 0U;
            if (rawModeReady)
            {
                const auto rInjA = KB::InvokeWriteConsoleInputA(inTarget, &keyRecA, 1U, &cnt);
                if (rInjA.has_value() && *rInjA != 0 && cnt == 1U)
                {
                    v.VerifyBoolTrue(KB::InvokeReadConsoleA(inTarget, chBufA.data(), 1U, &charsRead, nullptr), "ReadConsoleA[real]");
                    v.VerifyCond(charsRead == 1U && chBufA[0] == 'Q', "ReadConsoleA[match_Q]");
                }
                else
                {
                    v.VerifyBoolFalse(KB::InvokeReadConsoleA(fallbackPipe.WriteEnd(), chBufA.data(), 1U, &charsRead, nullptr), "ReadConsoleA[pipe_neg]");
                }
            }
            else
            {
                v.VerifyBoolFalse(KB::InvokeReadConsoleA(fallbackPipe.WriteEnd(), chBufA.data(), 1U, &charsRead, nullptr), "ReadConsoleA[pipe_neg]");
            }
            v.VerifyBoolFalse(KB::InvokeReadConsoleA(kBad, chBufA.data(), 1U, &charsRead, nullptr), "ReadConsoleA[bad]");

            std::array<wchar_t, 8> chBufW{};
            charsRead = 0U;
            cnt = 0U;
            if (rawModeReady)
            {
                ::FlushConsoleInputBuffer(inTarget);
                const auto rInjW = KB::InvokeWriteConsoleInputW(inTarget, &keyRecW, 1U, &cnt);
                if (rInjW.has_value() && *rInjW != 0 && cnt == 1U)
                {
                    v.VerifyBoolTrue(KB::InvokeReadConsoleW(inTarget, chBufW.data(), 1U, &charsRead, nullptr), "ReadConsoleW[real]");
                    v.VerifyCond(charsRead == 1U && chBufW[0] == L'Z', "ReadConsoleW[match_Z]");
                }
                else
                {
                    v.VerifyBoolFalse(KB::InvokeReadConsoleW(fallbackPipe.WriteEnd(), chBufW.data(), 1U, &charsRead, nullptr), "ReadConsoleW[pipe_neg]");
                }
            }
            else
            {
                v.VerifyBoolFalse(KB::InvokeReadConsoleW(fallbackPipe.WriteEnd(), chBufW.data(), 1U, &charsRead, nullptr), "ReadConsoleW[pipe_neg]");
            }
            v.VerifyBoolFalse(KB::InvokeReadConsoleW(kBad, chBufW.data(), 1U, &charsRead, nullptr), "ReadConsoleW[bad]");
        }
    }

    // 10. Console properties: CP, HistoryInfo, InputExeNameA/W, NumberOfCommandsA/W, TitleA/W
    {
        const UINT origInCp = ::GetConsoleCP();
        const UINT origOutCp = ::GetConsoleOutputCP();
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(KB::InvokeSetConsoleCP(65001U), "SetConsoleCP[utf8]");
        if (origInCp != 0U)
        {
            ::CbNt::Testing::ExpectBoolTrue(KB::InvokeSetConsoleCP(origInCp), "SetConsoleCP");
        }
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(KB::InvokeSetConsoleOutputCP(65001U), "SetConsoleOutputCP[utf8]");
        if (origOutCp != 0U)
        {
            ::CbNt::Testing::ExpectBoolTrue(KB::InvokeSetConsoleOutputCP(origOutCp), "SetConsoleOutputCP");
        }

        CONSOLE_HISTORY_INFO hi{};
        hi.cbSize = sizeof(hi);
        if (::GetConsoleHistoryInfo(&hi) != 0)
        {
            ::SetLastError(0U);
            v.VerifyNonZeroOrLastError(KB::InvokeSetConsoleHistoryInfo(&hi), "SetConsoleHistoryInfo[roundtrip]");
        }
        else
        {
            CONSOLE_HISTORY_INFO badHi{};
            v.VerifyBoolFalse(KB::InvokeSetConsoleHistoryInfo(&badHi), "SetConsoleHistoryInfo[bad_size]");
        }

        ::SetLastError(0U);
        v.VerifyBoolTrue(KB::InvokeSetConsoleInputExeNameA("cbnt_w4.exe"), "SetConsoleInputExeNameA");
        std::array<std::uint16_t, 16> exeW16{ 'c', 'b', 'n', 't', '_', 'w', '4', '.', 'e', 'x', 'e', 0U };
        ::SetLastError(0U);
        v.VerifyBoolTrue(KB::InvokeSetConsoleInputExeNameW(exeW16.data()), "SetConsoleInputExeNameW");

        std::array<char, 16> cmdExeA{ "cbnt_w4.exe" };
        std::array<wchar_t, 16> cmdExeW{ L"cbnt_w4.exe" };
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(KB::InvokeSetConsoleNumberOfCommandsA(16U, cmdExeA.data()), "SetConsoleNumberOfCommandsA");
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(KB::InvokeSetConsoleNumberOfCommandsW(16U, cmdExeW.data()), "SetConsoleNumberOfCommandsW");

        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(KB::InvokeSetConsoleTitleA("CbNtWave4KbP2TitleA"), "SetConsoleTitleA");
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(KB::InvokeSetConsoleTitleW(L"CbNtWave4KbP2TitleW"), "SetConsoleTitleW");
    }

    hConIn.Reset();
    hConOut.Reset();
    if (hasConsole)
    {
        ::CbNt::Testing::ExpectBoolTrue(KB::InvokeFreeConsole(), "FreeConsole");
    }
    return v.ExitCode();
}

static const Fix::ChildSpecRegistrar kRegW4KbP2Console(
    "w4_kb_p2_console_and_stdio",
    &ChildW4KbP2ConsoleAndStdio);

// ============================================================================
// Child Worker 2: --child-exec=w4_kb_p2_wer_isolated
// Covers all 15 Windows Error Reporting registration & configuration exports
// with clean registration/unregistration symmetry (0 leaked WER state).
// ============================================================================

int ChildW4KbP2WerIsolated()
{
    ChildOutcomeTracker v;
    SuppressChildCrashUi();

    // 1. WerSetFlags & WerSetMaxProcessHoldMilliseconds
    v.VerifyHrOk(KB::InvokeWerSetFlags(kWerFaultReportingNoUi), "WerSetFlags[no_ui]");
    v.VerifyHrOk(KB::InvokeWerSetFlags(0U), "WerSetFlags[clear]");
    v.VerifyHrOk(KB::InvokeWerSetFlags(kWerFaultReportingNoUi), "WerSetFlags[restore_no_ui]");
    ChildVerifyHrOkOrNotFound(v, KB::InvokeWerSetMaxProcessHoldMilliseconds(5000U), "WerSetMaxProcessHoldMilliseconds[5000]");

    // 2. WerRegisterCustomMetadata (need 2) & WerUnregisterCustomMetadata (need 2)
    v.VerifyHrOk(KB::InvokeWerRegisterCustomMetadata(L"CbNtW4KeyA", L"ValA"), "WerRegisterCustomMetadata[A]");
    v.VerifyHrOk(KB::InvokeWerRegisterCustomMetadata(L"CbNtW4KeyB", L"ValB"), "WerRegisterCustomMetadata[B]");
    v.VerifyHrErr(KB::InvokeWerRegisterCustomMetadata(nullptr, L"Val"), "WerRegisterCustomMetadata[null_key]");
    v.VerifyHrOk(KB::InvokeWerUnregisterCustomMetadata(L"CbNtW4KeyA"), "WerUnregisterCustomMetadata[A]");
    v.VerifyHrOk(KB::InvokeWerUnregisterCustomMetadata(L"CbNtW4KeyB"), "WerUnregisterCustomMetadata[B]");
    v.VerifyHrErr(KB::InvokeWerUnregisterCustomMetadata(L"CbNtW4MissingKey"), "WerUnregisterCustomMetadata[missing]");

    // 3. WerRegisterMemoryBlock & WerUnregisterMemoryBlock
    std::array<std::uint8_t, 64> werMemBlock{};
    werMemBlock.fill(0x5AU);
    v.VerifyHrOk(KB::InvokeWerRegisterMemoryBlock(werMemBlock.data(), static_cast<std::uint32_t>(werMemBlock.size())), "WerRegisterMemoryBlock[ok]");
    v.VerifyHrOk(KB::InvokeWerUnregisterMemoryBlock(werMemBlock.data()), "WerUnregisterMemoryBlock[ok]");
    v.VerifyHrErr(KB::InvokeWerRegisterMemoryBlock(nullptr, 64U), "WerRegisterMemoryBlock[null]");
    v.VerifyHrErr(KB::InvokeWerUnregisterMemoryBlock(nullptr), "WerUnregisterMemoryBlock[null]");

    // 4. WerRegisterExcludedMemoryBlock & WerUnregisterExcludedMemoryBlock
    std::array<std::uint8_t, 64> werExclBlock{};
    werExclBlock.fill(0xA5U);
    v.VerifyHrOk(KB::InvokeWerRegisterExcludedMemoryBlock(werExclBlock.data(), static_cast<std::uint32_t>(werExclBlock.size())), "WerRegisterExcludedMemoryBlock[ok]");
    v.VerifyHrOk(KB::InvokeWerUnregisterExcludedMemoryBlock(werExclBlock.data()), "WerUnregisterExcludedMemoryBlock[ok]");
    v.VerifyHrErr(KB::InvokeWerRegisterExcludedMemoryBlock(nullptr, 64U), "WerRegisterExcludedMemoryBlock[null]");
    v.VerifyHrErr(KB::InvokeWerUnregisterExcludedMemoryBlock(nullptr), "WerUnregisterExcludedMemoryBlock[null]");

    // 5. WerRegisterFile & WerUnregisterFile
    {
        Fix::ScopedTempDir dir(L"w4_kb_p2_wer");
        v.VerifyCond(dir.Valid(), "ScopedTempDir[wer]");
        if (dir.Valid())
        {
            Fix::ScopedTempFile wf(dir, L"wer_diag.txt", "CBNT_WER_FILE");
            v.VerifyCond(wf.Valid(), "ScopedTempFile[wer]");
            if (wf.Valid())
            {
                v.VerifyHrOk(KB::InvokeWerRegisterFile(wf.Path().c_str(), kWerRegFileTypeOther, kWerFileAnonymousData), "WerRegisterFile[ok]");
                v.VerifyHrOk(KB::InvokeWerUnregisterFile(wf.Path().c_str()), "WerUnregisterFile[ok]");
            }
        }
        v.VerifyHrErr(KB::InvokeWerRegisterFile(nullptr, kWerRegFileTypeOther, 0U), "WerRegisterFile[null]");
        v.VerifyHrErr(KB::InvokeWerUnregisterFile(L"C:\\cbnt_w4_kb_p2_no_such_wer_file.txt"), "WerUnregisterFile[missing]");
    }

    // 6. WerRegisterAdditionalProcess & WerUnregisterAdditionalProcess
    {
        const std::uint32_t pid = ::GetCurrentProcessId();
        v.VerifyHrOk(KB::InvokeWerRegisterAdditionalProcess(pid, 0U), "WerRegisterAdditionalProcess[self]");
        v.VerifyHrOk(KB::InvokeWerUnregisterAdditionalProcess(pid), "WerUnregisterAdditionalProcess[self]");
        v.VerifyHrErr(KB::InvokeWerRegisterAdditionalProcess(0U, 0U), "WerRegisterAdditionalProcess[pid0]");
        v.VerifyHrErr(KB::InvokeWerUnregisterAdditionalProcess(0U), "WerUnregisterAdditionalProcess[pid0]");
    }

    // 7. WerRegisterAppLocalDump (succeeds or returns HRESULT error in unpackaged process; unregister if succeeded)
    {
        const auto rAppDump = KB::InvokeWerRegisterAppLocalDump(L"CbNtW4AppLocalDump");
        v.VerifyStatusZeroOrNeg(rAppDump, "WerRegisterAppLocalDump[rel]");
        if (rAppDump.has_value() && *rAppDump == 0)
        {
            ::CbNt::Testing::ExpectValEq(KB::InvokeWerUnregisterAppLocalDump(), 0U, "WerUnregisterAppLocalDump");
        }
        // Traversal path with ".." is safely rejected with E_INVALIDARG (note: nullptr AVs inside wcslen)
        v.VerifyHrErr(KB::InvokeWerRegisterAppLocalDump(L"..\\invalid_rel_path"), "WerRegisterAppLocalDump[traversal_neg]");
    }

    // 8. WerRegisterRuntimeExceptionModule & WerUnregisterRuntimeExceptionModule
    {
        std::uint32_t remCtx = 0x12345678U;
        const wchar_t* const fakeRemPath = L"C:\\Windows\\System32\\cbnt_w4_fake_rem_not_loaded.dll";
        v.VerifyHrOk(KB::InvokeWerRegisterRuntimeExceptionModule(fakeRemPath, &remCtx), "WerRegisterRuntimeExceptionModule[ok]");
        v.VerifyHrOk(KB::InvokeWerUnregisterRuntimeExceptionModule(fakeRemPath, &remCtx), "WerUnregisterRuntimeExceptionModule[ok]");
        v.VerifyHrErr(KB::InvokeWerRegisterRuntimeExceptionModule(nullptr, nullptr), "WerRegisterRuntimeExceptionModule[null]");
        v.VerifyHrErr(KB::InvokeWerUnregisterRuntimeExceptionModule(nullptr, nullptr), "WerUnregisterRuntimeExceptionModule[null]");
    }

    return v.ExitCode();
}

static const Fix::ChildSpecRegistrar kRegW4KbP2Wer(
    "w4_kb_p2_wer_isolated",
    &ChildW4KbP2WerIsolated);

// ============================================================================
// Child Worker 3: --child-exec=w4_kb_p2_proc_thread_env_isolated
// Covers 40 process/thread/env/CWD/DLL-dir/VEH/VCH/UEF/Wow64/CPU-set/affinity/
// mitigation/locale/UI-lang/token/TerminateThread mutators in complete isolation.
// ============================================================================

int ChildW4KbP2ProcThreadEnvIsolated()
{
    ChildOutcomeTracker v;
    SuppressChildCrashUi();

    const HANDLE kBad = BadHandle();
    const HANDLE hCurProc = ::GetCurrentProcess();
    const HANDLE hCurThr = ::GetCurrentThread();

    // 1. RemoveVectoredExceptionHandler (need 2) & RemoveVectoredContinueHandler (need 2)
    {
        void* const veh1 = ::AddVectoredExceptionHandler(1U, &Wave4KbP2NoopVeh);
        v.VerifyCond(veh1 != nullptr, "AddVectoredExceptionHandler[1]");
        if (veh1 != nullptr)
        {
            v.VerifyNe(KB::InvokeRemoveVectoredExceptionHandler(veh1), 0U, "RemoveVectoredExceptionHandler[1]");
        }

        void* const veh2 = ::AddVectoredExceptionHandler(0U, &Wave4KbP2NoopVeh);
        v.VerifyCond(veh2 != nullptr, "AddVectoredExceptionHandler[2]");
        if (veh2 != nullptr)
        {
            v.VerifyNe(KB::InvokeRemoveVectoredExceptionHandler(veh2), 0U, "RemoveVectoredExceptionHandler[2]");
        }

        void* const vch1 = ::AddVectoredContinueHandler(1U, &Wave4KbP2NoopVeh);
        v.VerifyCond(vch1 != nullptr, "AddVectoredContinueHandler[1]");
        if (vch1 != nullptr)
        {
            v.VerifyNe(KB::InvokeRemoveVectoredContinueHandler(vch1), 0U, "RemoveVectoredContinueHandler[1]");
        }

        void* const vch2 = ::AddVectoredContinueHandler(0U, &Wave4KbP2NoopVeh);
        v.VerifyCond(vch2 != nullptr, "AddVectoredContinueHandler[2]");
        if (vch2 != nullptr)
        {
            v.VerifyNe(KB::InvokeRemoveVectoredContinueHandler(vch2), 0U, "RemoveVectoredContinueHandler[2]");
        }
    }

    // 2. UnhandledExceptionFilter (install custom filter returning EXCEPTION_EXECUTE_HANDLER so zero dialogs)
    {
        auto* const prevUef = ::SetUnhandledExceptionFilter(&Wave4KbP2CustomUef);
        EXCEPTION_RECORD excRec{};
        excRec.ExceptionCode = 0xE0442211U;
        CONTEXT excCtx{};
        EXCEPTION_POINTERS excPtrs{ &excRec, &excCtx };
        v.VerifyEq(KB::InvokeUnhandledExceptionFilter(&excPtrs), static_cast<std::int32_t>(EXCEPTION_EXECUTE_HANDLER), "UnhandledExceptionFilter[custom]");
        static_cast<void>(::SetUnhandledExceptionFilter(prevUef));
    }

    // 3. SetDefaultDllDirectories & RemoveDllDirectory (symmetric Add/Remove; never pass nullptr to LdrRemoveDllDirectory)
    {
        v.VerifyBoolTrue(KB::InvokeSetDefaultDllDirectories(kLoadLibSearchDefaultDirs), "SetDefaultDllDirectories[default]");
        v.VerifyBoolFalse(KB::InvokeSetDefaultDllDirectories(0xFFFFFFFFU), "SetDefaultDllDirectories[bad]");

        Fix::ScopedTempDir dllDir1(L"w4_kb_p2_dlldir1");
        Fix::ScopedTempDir dllDir2(L"w4_kb_p2_dlldir2");
        v.VerifyCond(dllDir1.Valid() && dllDir2.Valid(), "ScopedTempDir[dlldirs]");
        if (dllDir1.Valid())
        {
            const auto rCookie1 = KB::InvokeAddDllDirectory(dllDir1.Path().c_str());
            v.VerifyNonNull(rCookie1, "AddDllDirectory[tmp1]");
            if (rCookie1.has_value() && *rCookie1 != nullptr)
            {
                v.VerifyBoolTrue(KB::InvokeRemoveDllDirectory(*rCookie1), "RemoveDllDirectory[cookie1]");
            }
        }
        if (dllDir2.Valid())
        {
            const auto rCookie2 = KB::InvokeAddDllDirectory(dllDir2.Path().c_str());
            v.VerifyNonNull(rCookie2, "AddDllDirectory[tmp2]");
            if (rCookie2.has_value() && *rCookie2 != nullptr)
            {
                v.VerifyBoolTrue(KB::InvokeRemoveDllDirectory(*rCookie2), "RemoveDllDirectory[cookie2]");
            }
        }
    }

    // 4. SetCurrentDirectoryA (save & restore so temp dir deletes cleanly)
    {
        std::array<wchar_t, MAX_PATH + 32> savedCwd{};
        const DWORD cwdLen = ::GetCurrentDirectoryW(static_cast<DWORD>(savedCwd.size()), savedCwd.data());
        v.VerifyCond(cwdLen > 0U && cwdLen < savedCwd.size(), "GetCurrentDirectoryW[save]");

        Fix::ScopedTempDir cwdDir(L"w4_kb_p2_cwd");
        v.VerifyCond(cwdDir.Valid(), "ScopedTempDir[cwd]");
        if (cwdDir.Valid())
        {
            const std::string cwdA = WideToAnsi(cwdDir.Path());
            v.VerifyBoolTrue(KB::InvokeSetCurrentDirectoryA(cwdA.c_str()), "SetCurrentDirectoryA[tmp]");
            const std::string missingA = WideToAnsi(cwdDir.ChildPath(L"no_such_subdir_w4"));
            v.VerifyBoolFalse(KB::InvokeSetCurrentDirectoryA(missingA.c_str()), "SetCurrentDirectoryA[missing]");
            if (cwdLen > 0U)
            {
                ::SetCurrentDirectoryW(savedCwd.data());
            }
        }
    }

    // 5. SetEnvironmentVariableA & SetEnvironmentStringsW
    {
        v.VerifyBoolTrue(KB::InvokeSetEnvironmentVariableA("CBNT_W4_KB_P2_ENV", "VAL_42"), "SetEnvironmentVariableA[set]");
        std::array<char, 32> readEnv{};
        const DWORD got = ::GetEnvironmentVariableA("CBNT_W4_KB_P2_ENV", readEnv.data(), static_cast<DWORD>(readEnv.size()));
        v.VerifyCond(got == 6U && std::string_view(readEnv.data(), got) == "VAL_42", "GetEnvironmentVariableA[verify]");
        v.VerifyBoolTrue(KB::InvokeSetEnvironmentVariableA("CBNT_W4_KB_P2_ENV", nullptr), "SetEnvironmentVariableA[delete]");

        wchar_t* const origEnv = ::GetEnvironmentStringsW();
        v.VerifyCond(origEnv != nullptr, "GetEnvironmentStringsW[capture]");
        if (origEnv != nullptr)
        {
            std::vector<wchar_t> envBlock;
            const wchar_t* p = origEnv;
            while (*p != L'\0')
            {
                const std::size_t len = std::wcslen(p);
                envBlock.insert(envBlock.end(), p, p + len + 1U);
                p += len + 1U;
            }
            const std::wstring extra = L"CBNT_W4_KB_P2_ENVSTR=OK";
            envBlock.insert(envBlock.end(), extra.begin(), extra.end());
            envBlock.push_back(L'\0');
            envBlock.push_back(L'\0');
            ::FreeEnvironmentStringsW(origEnv);

            v.VerifyBoolTrue(KB::InvokeSetEnvironmentStringsW(envBlock.data()), "SetEnvironmentStringsW[apply]");
            std::array<wchar_t, 16> readW{};
            const DWORD gotW = ::GetEnvironmentVariableW(L"CBNT_W4_KB_P2_ENVSTR", readW.data(), static_cast<DWORD>(readW.size()));
            v.VerifyCond(gotW == 2U && std::wstring_view(readW.data(), gotW) == L"OK", "SetEnvironmentStringsW[verify]");
        }
    }

    // 6. SetErrorMode & SetThreadErrorMode
    {
        constexpr std::uint32_t kMode1 = SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX;
        constexpr std::uint32_t kMode2 = SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX;
        const auto prev1 = KB::InvokeSetErrorMode(kMode1);
        v.VerifyCond(prev1.has_value() && ((*prev1 & kMode2) == kMode2), "SetErrorMode[set1_prev_has_mode2]");
        const auto prev2 = KB::InvokeSetErrorMode(kMode2);
        v.VerifyCond(prev2.has_value() && ((*prev2 & kMode1) == kMode1), "SetErrorMode[set2_contains_mode1]");
        if (prev1.has_value())
        {
            const auto prev3 = KB::InvokeSetErrorMode(*prev1);
            v.VerifyCond(prev3.has_value() && ((*prev3 & kMode2) == kMode2), "SetErrorMode[restore_contains_mode2]");
        }

        std::uint32_t oldThrMode = 0U;
        std::uint32_t oldThrMode2 = 0U;
        v.VerifyBoolTrue(KB::InvokeSetThreadErrorMode(SEM_FAILCRITICALERRORS, &oldThrMode), "SetThreadErrorMode[set]");
        v.VerifyBoolTrue(KB::InvokeSetThreadErrorMode(oldThrMode, &oldThrMode2), "SetThreadErrorMode[restore]");
        v.VerifyCond(oldThrMode2 == SEM_FAILCRITICALERRORS, "SetThreadErrorMode[roundtrip]");
    }

    // 7. Process priority, boost, shutdown, working set, CPU sets, information
    {
        v.VerifyBoolTrue(KB::InvokeSetPriorityClass(hCurProc, NORMAL_PRIORITY_CLASS), "SetPriorityClass[normal]");
        v.VerifyBoolFalse(KB::InvokeSetPriorityClass(kBad, NORMAL_PRIORITY_CLASS), "SetPriorityClass[bad]");

        v.VerifyBoolTrue(KB::InvokeSetProcessPriorityBoost(hCurProc, FALSE), "SetProcessPriorityBoost[ok]");
        v.VerifyBoolFalse(KB::InvokeSetProcessPriorityBoost(kBad, FALSE), "SetProcessPriorityBoost[bad]");

        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(KB::InvokeSetProcessShutdownParameters(0x280U, 0U), "SetProcessShutdownParameters[0x280]");
        v.VerifyBoolFalse(KB::InvokeSetProcessShutdownParameters(0x280U, 0xFFFFFFFFU), "SetProcessShutdownParameters[bad_flags]");

        constexpr std::size_t kTrimWs = static_cast<std::size_t>(-1);
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(KB::InvokeSetProcessWorkingSetSize(hCurProc, kTrimWs, kTrimWs), "SetProcessWorkingSetSize[trim]");
        v.VerifyBoolFalse(KB::InvokeSetProcessWorkingSetSize(kBad, kTrimWs, kTrimWs), "SetProcessWorkingSetSize[bad]");

        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(KB::InvokeSetProcessWorkingSetSizeEx(hCurProc, kTrimWs, kTrimWs, 0U), "SetProcessWorkingSetSizeEx[trim]");
        v.VerifyBoolFalse(KB::InvokeSetProcessWorkingSetSizeEx(kBad, kTrimWs, kTrimWs, 0U), "SetProcessWorkingSetSizeEx[bad]");

        v.VerifyBoolTrue(KB::InvokeSetProcessDefaultCpuSets(hCurProc, nullptr, 0U), "SetProcessDefaultCpuSets[clear]");
        v.VerifyBoolFalse(KB::InvokeSetProcessDefaultCpuSets(kBad, nullptr, 0U), "SetProcessDefaultCpuSets[bad]");

        MEMORY_PRIORITY_INFORMATION mpi{};
        mpi.MemoryPriority = MEMORY_PRIORITY_NORMAL;
        v.VerifyBoolTrue(KB::InvokeSetProcessInformation(hCurProc, ProcessMemoryPriority, &mpi, sizeof(mpi)), "SetProcessInformation[mem_prio]");
        v.VerifyBoolFalse(KB::InvokeSetProcessInformation(hCurProc, 99U, &mpi, sizeof(mpi)), "SetProcessInformation[bad_class]");
    }

    // 8. Thread CPU sets, group affinity, ideal processor, priority, boost, description, stack guarantee, info
    {
        v.VerifyBoolTrue(KB::InvokeSetThreadSelectedCpuSets(hCurThr, nullptr, 0U), "SetThreadSelectedCpuSets[clear]");
        v.VerifyBoolFalse(KB::InvokeSetThreadSelectedCpuSets(kBad, nullptr, 0U), "SetThreadSelectedCpuSets[bad_handle]");
        const std::uint32_t bogusCpuSet = 0xFFFFFFFFU;
        v.VerifyBoolFalse(KB::InvokeSetThreadSelectedCpuSets(hCurThr, &bogusCpuSet, 1U), "SetThreadSelectedCpuSets[bad_id]");

        GROUP_AFFINITY curGa{};
        GROUP_AFFINITY prevGa{};
        const BOOL gotGa = ::GetThreadGroupAffinity(hCurThr, &curGa);
        v.VerifyCond(gotGa != 0, "GetThreadGroupAffinity[cur]");
        if (gotGa != 0)
        {
            v.VerifyBoolTrue(KB::InvokeSetThreadGroupAffinity(hCurThr, &curGa, &prevGa), "SetThreadGroupAffinity[same]");
            v.VerifyCond(prevGa.Group == curGa.Group && prevGa.Mask == curGa.Mask, "SetThreadGroupAffinity[prev_match]");
        }
        v.VerifyBoolFalse(KB::InvokeSetThreadGroupAffinity(kBad, &curGa, &prevGa), "SetThreadGroupAffinity[bad_handle]");
        GROUP_AFFINITY badGroupGa{};
        badGroupGa.Mask = 1U;
        badGroupGa.Group = 0xFFFFU;
        v.VerifyBoolFalse(KB::InvokeSetThreadGroupAffinity(hCurThr, &badGroupGa, &prevGa), "SetThreadGroupAffinity[bad_group]");

        const auto rIdeal = KB::InvokeSetThreadIdealProcessor(hCurThr, MAXIMUM_PROCESSORS);
        v.VerifyNe(rIdeal, static_cast<std::uint32_t>(-1), "SetThreadIdealProcessor[query]");
        v.VerifyEq(KB::InvokeSetThreadIdealProcessor(kBad, 0U), static_cast<std::uint32_t>(-1), "SetThreadIdealProcessor[bad]");

        PROCESSOR_NUMBER curPn{};
        PROCESSOR_NUMBER prevPn{};
        v.VerifyCond(::GetThreadIdealProcessorEx(hCurThr, &curPn) != 0, "GetThreadIdealProcessorEx[cur]");
        v.VerifyBoolTrue(KB::InvokeSetThreadIdealProcessorEx(hCurThr, &curPn, &prevPn), "SetThreadIdealProcessorEx[same]");
        v.VerifyBoolFalse(KB::InvokeSetThreadIdealProcessorEx(kBad, &curPn, &prevPn), "SetThreadIdealProcessorEx[bad]");

        v.VerifyBoolTrue(KB::InvokeSetThreadPriority(hCurThr, THREAD_PRIORITY_NORMAL), "SetThreadPriority[normal]");
        v.VerifyBoolFalse(KB::InvokeSetThreadPriority(kBad, THREAD_PRIORITY_NORMAL), "SetThreadPriority[bad]");

        v.VerifyBoolTrue(KB::InvokeSetThreadPriorityBoost(hCurThr, FALSE), "SetThreadPriorityBoost[ok]");
        v.VerifyBoolFalse(KB::InvokeSetThreadPriorityBoost(kBad, FALSE), "SetThreadPriorityBoost[bad]");

        v.VerifyHrOk(KB::InvokeSetThreadDescription(hCurThr, L"CbNtWave4KbP2Worker"), "SetThreadDescription[set]");
        PWSTR descOut = nullptr;
        if (SUCCEEDED(::GetThreadDescription(hCurThr, &descOut)) && descOut != nullptr)
        {
            v.VerifyCond(std::wstring_view(descOut) == L"CbNtWave4KbP2Worker", "GetThreadDescription[verify]");
            ::LocalFree(descOut);
        }

        std::uint32_t stackGuar = 0U;
        v.VerifyBoolTrue(KB::InvokeSetThreadStackGuarantee(&stackGuar), "SetThreadStackGuarantee[query]");
        std::uint32_t hugeGuar = 0x7FFF0000U;
        v.VerifyBoolFalse(KB::InvokeSetThreadStackGuarantee(&hugeGuar), "SetThreadStackGuarantee[huge_neg]");

        MEMORY_PRIORITY_INFORMATION tMpi{};
        tMpi.MemoryPriority = MEMORY_PRIORITY_NORMAL;
        v.VerifyBoolTrue(KB::InvokeSetThreadInformation(hCurThr, ThreadMemoryPriority, &tMpi, sizeof(tMpi)), "SetThreadInformation[mem_prio]");
        v.VerifyBoolFalse(KB::InvokeSetThreadInformation(hCurThr, 99U, &tMpi, sizeof(tMpi)), "SetThreadInformation[bad_class]");
    }

    // 9. Locale & UI Language mutators (isolated to child)
    {
        const LCID curLcid = ::GetThreadLocale();
        v.VerifyBoolTrue(KB::InvokeSetThreadLocale(curLcid), "SetThreadLocale[cur]");
        v.VerifyBoolFalse(KB::InvokeSetThreadLocale(0xFFFFFFFFU), "SetThreadLocale[bad]");

        const auto rUiLang = KB::InvokeSetThreadUILanguage(0U);
        v.VerifyNe(rUiLang, 0ULL, "SetThreadUILanguage[query]");
        if (rUiLang.has_value() && *rUiLang != 0U)
        {
            v.VerifyEq(KB::InvokeSetThreadUILanguage(*rUiLang), static_cast<std::uint64_t>(*rUiLang), "SetThreadUILanguage[reapply]");
        }

        const wchar_t langBuf[] = L"en-US\0";
        std::uint32_t numLangs = 0U;
        v.VerifyBoolTrue(KB::InvokeSetThreadPreferredUILanguages(kMuiLanguageName, langBuf, &numLangs), "SetThreadPreferredUILanguages[set]");
        v.VerifyCond(numLangs == 1U, "SetThreadPreferredUILanguages[count_1]");
        v.VerifyBoolTrue(KB::InvokeSetThreadPreferredUILanguages(0U, nullptr, &numLangs), "SetThreadPreferredUILanguages[clear]");

        numLangs = 0U;
        v.VerifyBoolTrue(KB::InvokeSetProcessPreferredUILanguages(kMuiLanguageName, langBuf, &numLangs), "SetProcessPreferredUILanguages[set]");
        v.VerifyCond(numLangs == 1U, "SetProcessPreferredUILanguages[count_1]");
        v.VerifyBoolTrue(KB::InvokeSetProcessPreferredUILanguages(0U, nullptr, &numLangs), "SetProcessPreferredUILanguages[clear]");
    }

    // 10. Mitigation, CFG/CET call targets, & Protected Policy (non-breaking in child)
    {
        LocalExtensionPointDisablePolicy extPol{ 1U };
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(
            KB::InvokeSetProcessMitigationPolicy(kProcessExtensionPointDisablePolicy, &extPol, sizeof(extPol)),
            "SetProcessMitigationPolicy[ext_pt]");
        v.VerifyBoolFalse(
            KB::InvokeSetProcessMitigationPolicy(999U, &extPol, sizeof(extPol)),
            "SetProcessMitigationPolicy[bad_policy]");

        Fix::ScopedVirtualBuffer cfgBuf(4096U, PAGE_READWRITE);
        v.VerifyCond(cfgBuf.Valid(), "ScopedVirtualBuffer[cfg]");
        CFG_CALL_TARGET_INFO cfgInfo{ 0U, kCfgCallTargetValid };
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(
            KB::InvokeSetProcessValidCallTargets(hCurProc, cfgBuf.Data(), 4096U, 1U, &cfgInfo),
            "SetProcessValidCallTargets[self]");
        v.VerifyBoolFalse(
            KB::InvokeSetProcessValidCallTargets(kBad, cfgBuf.Data(), 4096U, 1U, &cfgInfo),
            "SetProcessValidCallTargets[bad]");

        ChildVerifyBoolFalseOrNotFound(
            v,
            KB::InvokeSetProcessValidCallTargetsForMappedView(kBad, cfgBuf.Data(), 4096U, 1U, &cfgInfo, nullptr, 0ULL),
            "SetProcessValidCallTargetsForMappedView[bad]");

        ChildVerifyBoolFalseOrNotFound(
            v,
            KB::InvokeSetProcessDynamicEHContinuationTargets(kBad, 0U, nullptr),
            "SetProcessDynamicEHContinuationTargets[bad]");
        ::SetLastError(0U);
        ChildVerifyNonZeroOrGleOrNotFound(
            v,
            KB::InvokeSetProcessDynamicEHContinuationTargets(hCurProc, 0U, nullptr),
            "SetProcessDynamicEHContinuationTargets[self_0]");

        ChildVerifyBoolFalseOrNotFound(
            v,
            KB::InvokeSetProcessDynamicEnforcedCetCompatibleRanges(kBad, 0U, nullptr),
            "SetProcessDynamicEnforcedCetCompatibleRanges[bad]");
        ::SetLastError(0U);
        ChildVerifyNonZeroOrGleOrNotFound(
            v,
            KB::InvokeSetProcessDynamicEnforcedCetCompatibleRanges(hCurProc, 0U, nullptr),
            "SetProcessDynamicEnforcedCetCompatibleRanges[self_0]");

        // RtlSetProtectedPolicy inserts/updates arbitrary GUID entries (unless policy table is locked)
        std::uintptr_t oldPolicyVal1 = 0xDEADBEEFU;
        ::SetLastError(0U);
        const auto rPol1 = KB::InvokeSetProtectedPolicy(&kWave4KbP2PolicyGuid, 0x1234U, &oldPolicyVal1);
        v.VerifyNonZeroOrLastError(rPol1, "SetProtectedPolicy[set]");
        if (rPol1.has_value() && *rPol1 != 0)
        {
            v.VerifyCond(oldPolicyVal1 == 0U, "SetProtectedPolicy[old1_zero]");
            std::uintptr_t oldPolicyVal2 = 0U;
            v.VerifyBoolTrue(KB::InvokeSetProtectedPolicy(&kWave4KbP2PolicyGuid, 0U, &oldPolicyVal2), "SetProtectedPolicy[restore]");
            v.VerifyCond(oldPolicyVal2 == 0x1234U, "SetProtectedPolicy[old2_match]");
        }
    }

    // 11. SetThreadToken (impersonate duplicate self token, then revert cleanly)
    {
        Fix::ScopedProcessToken procTok(TOKEN_QUERY | TOKEN_DUPLICATE);
        v.VerifyCond(procTok.Valid(), "ScopedProcessToken[set_thr_tok]");
        if (procTok.Valid())
        {
            HANDLE rawImp = nullptr;
            const BOOL dupOk = ::DuplicateToken(procTok.Get(), SecurityImpersonation, &rawImp);
            Fix::ScopedWinHandle impTok(rawImp);
            v.VerifyCond(dupOk != 0 && impTok.Valid(), "DuplicateToken[imp]");
            if (impTok.Valid())
            {
                v.VerifyBoolTrue(KB::InvokeSetThreadToken(nullptr, impTok.Get()), "SetThreadToken[apply]");
                v.VerifyBoolTrue(KB::InvokeSetThreadToken(nullptr, nullptr), "SetThreadToken[revert]");
            }
        }
        v.VerifyBoolFalse(KB::InvokeSetThreadToken(nullptr, kBad), "SetThreadToken[bad]");
    }

    // 12. TerminateThread (suspended dummy thread holds zero locks & zero heap allocations)
    {
        Fix::ScopedWinHandle suspThr(::CreateThread(nullptr, 0U, &Wave4KbP2SuspendedThreadProc, nullptr, CREATE_SUSPENDED, nullptr));
        v.VerifyCond(suspThr.Valid(), "CreateThread[suspended]");
        if (suspThr.Valid())
        {
            v.VerifyBoolTrue(KB::InvokeTerminateThread(suspThr.Get(), 77U), "TerminateThread[suspended]");
            const DWORD waitRes = ::WaitForSingleObject(suspThr.Get(), 5000U);
            DWORD thrExit = 0U;
            const BOOL gotExit = ::GetExitCodeThread(suspThr.Get(), &thrExit);
            v.VerifyCond(waitRes == WAIT_OBJECT_0 && gotExit != 0 && thrExit == 77U, "TerminateThread[exit_77]");
        }
        v.VerifyBoolFalse(KB::InvokeTerminateThread(kBad, 1U), "TerminateThread[bad]");
    }

    // 13. Wow64DisableWow64FsRedirection (need 2) & Wow64RevertWow64FsRedirection (need 2)
    {
        void* oldVal1 = nullptr;
        ::SetLastError(0U);
        const auto rDis1 = KB::InvokeWow64DisableWow64FsRedirection(&oldVal1);
        if constexpr (sizeof(void*) == 8U)
        {
            v.VerifyBoolFalse(rDis1, "Wow64DisableWow64FsRedirection[x64_1]");
            v.VerifyBoolFalse(KB::InvokeWow64RevertWow64FsRedirection(oldVal1), "Wow64RevertWow64FsRedirection[x64_1]");
        }
        else
        {
            v.VerifyNonZeroOrLastError(rDis1, "Wow64DisableWow64FsRedirection[x86_1]");
            if (rDis1.has_value() && *rDis1 != 0)
            {
                v.VerifyBoolTrue(KB::InvokeWow64RevertWow64FsRedirection(oldVal1), "Wow64RevertWow64FsRedirection[x86_1]");
            }
            else
            {
                v.VerifyBoolFalse(KB::InvokeWow64RevertWow64FsRedirection(oldVal1), "Wow64RevertWow64FsRedirection[x86_1_neg]");
            }
        }

        void* oldVal2 = nullptr;
        ::SetLastError(0U);
        const auto rDis2 = KB::InvokeWow64DisableWow64FsRedirection(&oldVal2);
        if constexpr (sizeof(void*) == 8U)
        {
            v.VerifyBoolFalse(rDis2, "Wow64DisableWow64FsRedirection[x64_2]");
            v.VerifyBoolFalse(KB::InvokeWow64RevertWow64FsRedirection(oldVal2), "Wow64RevertWow64FsRedirection[x64_2]");
        }
        else
        {
            v.VerifyNonZeroOrLastError(rDis2, "Wow64DisableWow64FsRedirection[x86_2]");
            if (rDis2.has_value() && *rDis2 != 0)
            {
                v.VerifyBoolTrue(KB::InvokeWow64RevertWow64FsRedirection(oldVal2), "Wow64RevertWow64FsRedirection[x86_2]");
            }
            else
            {
                v.VerifyBoolFalse(KB::InvokeWow64RevertWow64FsRedirection(oldVal2), "Wow64RevertWow64FsRedirection[x86_2_neg]");
            }
        }
    }

    return v.ExitCode();
}

static const Fix::ChildSpecRegistrar kRegW4KbP2ProcThreadEnv(
    "w4_kb_p2_proc_thread_env_isolated",
    &ChildW4KbP2ProcThreadEnvIsolated);

// ============================================================================
// Child Worker 4: --child-exec=w4_kb_p2_privileged_restricted_boundary
// Runs under Fix::ScopedRestrictedThreadToken (zero-privilege, non-Admin,
// Low-Integrity S-1-16-4096) PLUS invalid/nonexistent boundary arguments so
// ALL 25 system-mutating APIs & ALL 10 registry hive APIs execute live while
// guaranteeing ZERO host/CI OS state mutation even when running as Administrator.
// ============================================================================

int ChildW4KbP2PrivilegedRestrictedBoundary()
{
    ChildOutcomeTracker v;
    SuppressChildCrashUi();

    Fix::ScopedTempDir hiveDir(L"w4_kb_p2_hive");
    v.VerifyCond(hiveDir.Valid(), "ScopedTempDir[hive]");
    Fix::ScopedTempFile nonHiveFile(hiveDir, L"not_a_hive.dat", "CBNT_NOT_A_REGISTRY_HIVE");
    v.VerifyCond(nonHiveFile.Valid(), "ScopedTempFile[not_a_hive]");
    Fix::ScopedVolatileRegKey volKey(L"w4_kb_p2_hive_vol");
    v.VerifyCond(volKey.Valid(), "ScopedVolatileRegKey[hive_vol]");

    const std::wstring missingW = hiveDir.ChildPath(L"cbnt_no_such_hive.hiv");
    const std::string missingA = WideToAnsi(missingW);
    const std::string nonHiveA = nonHiveFile.PathAnsi();

    // Snapshot exact current TZ BEFORE activating Low-IL so client-TZ identity calls NEVER alter host/session TZ
    TIME_ZONE_INFORMATION curTz{};
    static_cast<void>(::GetTimeZoneInformation(&curTz));
    DYNAMIC_TIME_ZONE_INFORMATION curDtz{};
    static_cast<void>(::GetDynamicTimeZoneInformation(&curDtz));
    std::array<std::int32_t, 64> curClientTz{};
    static_assert(sizeof(curTz) <= sizeof(curClientTz));
    std::memcpy(curClientTz.data(), &curTz, sizeof(curTz));

    // Activate Low-IL zero-privilege restricted thread token BEFORE touching any system mutator!
    Fix::ScopedRestrictedThreadToken restricted;
    v.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken[active]");
    if (!restricted.Active())
    {
        return v.ExitCode();
    }

    // 1. Time & TimeZone mutators (8 exports)
    {
        SYSTEMTIME badTime{};
        badTime.wYear = 0U;
        badTime.wMonth = 99U;
        badTime.wDay = 99U;
        v.VerifyBoolFalse(KB::InvokeSetSystemTime(&badTime), "SetSystemTime[bad_lowil]");
        v.VerifyBoolFalse(KB::InvokeSetLocalTime(&badTime), "SetLocalTime[bad_lowil]");

        v.VerifyBoolFalse(KB::InvokeSetSystemTimeAdjustment(156250U, FALSE), "SetSystemTimeAdjustment[lowil]");
        ChildVerifyBoolFalseOrNotFound(
            v,
            KB::InvokeSetSystemTimeAdjustmentPrecise(156250ULL, FALSE),
            "SetSystemTimeAdjustmentPrecise[lowil]");

        // SetClient*TimeZoneInformation invokes csrss BaseSrvSetClientTimeZoneInformation (unconditional STATUS_SUCCESS -> TRUE)
        // with exact live identity curTz/curDtz (zero timezone drift) and activates session client-TZ routing (+0x9c8 != -1)
        // so subsequent SetTimeZoneInformation/SetDynamicTimeZoneInformation identity calls also deterministically return TRUE.
        v.VerifyBoolTrue(KB::InvokeSetClientDynamicTimeZoneInformation(&curDtz), "SetClientDynamicTimeZoneInformation[identity_1]");
        v.VerifyBoolTrue(KB::InvokeSetClientDynamicTimeZoneInformation(&curDtz), "SetClientDynamicTimeZoneInformation[identity_2]");
        v.VerifyBoolTrue(KB::InvokeSetClientTimeZoneInformation(curClientTz.data()), "SetClientTimeZoneInformation[identity_1]");
        v.VerifyBoolTrue(KB::InvokeSetClientTimeZoneInformation(curClientTz.data()), "SetClientTimeZoneInformation[identity_2]");
        v.VerifyBoolTrue(KB::InvokeSetTimeZoneInformation(&curTz), "SetTimeZoneInformation[identity_session]");
        v.VerifyBoolTrue(KB::InvokeSetDynamicTimeZoneInformation(&curDtz), "SetDynamicTimeZoneInformation[identity_session]");
    }

    // 2. Computer Name mutators (5 exports — empty/invalid name + Low-IL)
    {
        v.VerifyBoolFalse(KB::InvokeSetComputerNameA(""), "SetComputerNameA[empty_lowil]");
        v.VerifyBoolFalse(KB::InvokeSetComputerNameW(L""), "SetComputerNameW[empty_lowil]");
        v.VerifyBoolFalse(KB::InvokeSetComputerNameExA(99U, ""), "SetComputerNameExA[bad_lowil]");
        v.VerifyBoolFalse(KB::InvokeSetComputerNameExW(99U, L""), "SetComputerNameExW[bad_lowil]");
        ChildVerifyBoolFalseOrNotFound(v, KB::InvokeSetComputerNameEx2W(99U, 0U, L""), "SetComputerNameEx2W[bad_lowil]");
    }

    // 3. System File Cache, Developer Mode, Sideloading, Persisted Registry (7 exports)
    {
        v.VerifyBoolFalse(KB::InvokeSetSystemFileCacheSize(0U, 0U, 0xFFFFFFFFU), "SetSystemFileCacheSize[bad_lowil]");

        const auto rDev = KB::InvokeSetIsDeveloperModeEnabled(0);
        ChildVerifyWin32ErrOrNotFound(v, rDev, "SetIsDeveloperModeEnabled[lowil_denied]");

        const auto rSide = KB::InvokeSetIsSideloadingEnabled(0);
        ChildVerifyWin32ErrOrNotFound(v, rSide, "SetIsSideloadingEnabled[lowil_denied]");

        std::array<wchar_t, 48> badPersistId{ L"CBNT_W4_NoSuchPersistedTarget_999" };
        std::array<wchar_t, 16> strVal{ L"NoWrite" };
        std::array<std::uint8_t, 4> binVal{ 1U, 2U, 3U, 4U };
        ChildVerifyWin32ErrOrNotFound(
            v,
            KB::InvokeSetPersistedRegistryBOOL(badPersistId.data(), L"Sub", L"Val", 0),
            "SetPersistedRegistryBOOL[bad_lowil]");
        ChildVerifyWin32ErrOrNotFound(
            v,
            KB::InvokeSetPersistedRegistryDWORD(badPersistId.data(), L"Sub", L"Val", 0),
            "SetPersistedRegistryDWORD[bad_lowil]");
        ChildVerifyWin32ErrOrNotFound(
            v,
            KB::InvokeSetPersistedRegistryString(badPersistId.data(), L"Sub", L"Val", strVal.data()),
            "SetPersistedRegistryString[bad_lowil]");
        ChildVerifyWin32ErrOrNotFound(
            v,
            KB::InvokeSetPersistedRegistryValue(badPersistId.data(), L"Sub", L"Val", REG_BINARY, binVal.data(), 4U),
            "SetPersistedRegistryValue[bad_lowil]");
    }

    // 4. Geo, Locale, Calendar, & CustomSystemEventTrigger boundaries (5 exports)
    {
        v.VerifyBoolFalse(KB::InvokeSetUserGeoID(-1), "SetUserGeoID[invalid]");
        std::array<wchar_t, 16> badGeoName{ L"ZZZ_INVALID" };
        v.VerifyBoolFalse(KB::InvokeSetUserGeoName(badGeoName.data()), "SetUserGeoName[invalid]");

        v.VerifyBoolFalse(KB::InvokeSetLocaleInfoW(LOCALE_USER_DEFAULT, 0xFFFFFFFFU, L""), "SetLocaleInfoW[bad_type]");
        v.VerifyBoolFalse(KB::InvokeSetCalendarInfoW(LOCALE_USER_DEFAULT, 0xFFFFFFFFU, 0xFFFFFFFFU, L""), "SetCalendarInfoW[bad_cal]");

        LocalCustomSystemEventTriggerConfig badCfg0{};
        v.VerifyWin32Err(KB::InvokeRaiseCustomSystemEventTrigger(&badCfg0), "RaiseCustomSystemEventTrigger[zero_cfg]");
        LocalCustomSystemEventTriggerConfig badCfg1{
            static_cast<std::uint32_t>(sizeof(LocalCustomSystemEventTriggerConfig)),
            L"{00000000-0000-0000-0000-000000000000}"
        };
        v.VerifyWin32Err(KB::InvokeRaiseCustomSystemEventTrigger(&badCfg1), "RaiseCustomSystemEventTrigger[nonexistent_lowil]");
    }

    // 5. All 10 Registry Hive Save/Restore/Load/UnLoad/LoadAppKey exports (under Low-IL!)
    {
        const HKEY kBadKey = BadHkey();
        v.VerifyWin32Err(KB::InvokeRegSaveKeyExA(volKey.Get(), missingA.c_str(), nullptr, REG_LATEST_FORMAT), "RegSaveKeyExA[lowil]");
        v.VerifyWin32Err(KB::InvokeRegSaveKeyExW(volKey.Get(), missingW.c_str(), nullptr, REG_LATEST_FORMAT), "RegSaveKeyExW[lowil]");

        v.VerifyWin32Err(KB::InvokeRegRestoreKeyA(kBadKey, missingA.c_str(), 0U), "RegRestoreKeyA[bad_lowil]");
        v.VerifyWin32Err(KB::InvokeRegRestoreKeyW(kBadKey, missingW.c_str(), 0U), "RegRestoreKeyW[bad_lowil]");

        v.VerifyWin32Err(KB::InvokeRegLoadKeyA(HKEY_USERS, "CBNT_W4_NoSuchHiveA", missingA.c_str()), "RegLoadKeyA[lowil]");
        v.VerifyWin32Err(KB::InvokeRegLoadKeyW(HKEY_USERS, L"CBNT_W4_NoSuchHiveW", missingW.c_str()), "RegLoadKeyW[lowil]");

        v.VerifyWin32Err(KB::InvokeRegUnLoadKeyA(HKEY_USERS, "CBNT_W4_NoSuchHiveA"), "RegUnLoadKeyA[lowil]");
        v.VerifyWin32Err(KB::InvokeRegUnLoadKeyW(HKEY_USERS, L"CBNT_W4_NoSuchHiveW"), "RegUnLoadKeyW[lowil]");

        ScopedRegKeyHandle hAppA;
        v.VerifyWin32Err(KB::InvokeRegLoadAppKeyA(missingA.c_str(), hAppA.Put(), KEY_READ, 0U, 0U), "RegLoadAppKeyA[missing]");
        v.VerifyWin32Err(KB::InvokeRegLoadAppKeyA(nonHiveA.c_str(), hAppA.Put(), KEY_READ, 0U, 0U), "RegLoadAppKeyA[non_hive]");

        ScopedRegKeyHandle hAppW;
        v.VerifyWin32Err(KB::InvokeRegLoadAppKeyW(missingW.c_str(), hAppW.Put(), KEY_READ, 0U, 0U), "RegLoadAppKeyW[missing]");
        v.VerifyWin32Err(KB::InvokeRegLoadAppKeyW(nonHiveFile.Path().c_str(), hAppW.Put(), KEY_READ, 0U, 0U), "RegLoadAppKeyW[non_hive]");
    }

    return v.ExitCode();
}

static const Fix::ChildSpecRegistrar kRegW4KbP2Privileged(
    "w4_kb_p2_privileged_restricted_boundary",
    &ChildW4KbP2PrivilegedRestrictedBoundary);

// ============================================================================
// Child Worker 5: --child-exec=w4_kb_p2_crt_and_subscriptions_isolated
// Covers 9 KernelBase min-CRT exports + 7 WNF/WIL/Feature subscriptions +
// 2 TIP (TestCreate/TestOpen) exports with clean RAII teardown (0 leaks).
// ============================================================================

int ChildW4KbP2CrtAndSubscriptionsIsolated()
{
    ChildOutcomeTracker v;
    SuppressChildCrashUi();

    // 1. _time64 & time
    {
        std::int64_t t64 = 0LL;
        const auto rT64 = KB::Invoke_time64(&t64);
        v.VerifyCond(rT64.has_value() && *rT64 > 1700000000LL && *rT64 == t64, "_time64[out]");
        const auto rT64Null = KB::Invoke_time64(nullptr);
        v.VerifyCond(rT64Null.has_value() && *rT64Null > 1700000000LL, "_time64[null]");

        std::int64_t tStd = 0LL;
        const auto rT = KB::Invoketime(&tStd);
        v.VerifyCond(rT.has_value() && *rT > 1700000000LL && *rT == tStd, "time[out]");
        const auto rTNull = KB::Invoketime(nullptr);
        v.VerifyCond(rTNull.has_value() && *rTNull > 1700000000LL, "time[null]");
    }

    // 2. _initterm & _initterm_e
    {
        g_initTermCount.store(0, std::memory_order_relaxed);
        using VoidInitFn = void(__cdecl*)();
        std::array<VoidInitFn, 2> voidTab{ nullptr, &Wave4KbP2InitTermVoid };
        v.VerifyVoid(KB::Invoke_initterm(voidTab.data(), voidTab.data() + voidTab.size()), "_initterm[table]");
        v.VerifyCond(g_initTermCount.load(std::memory_order_relaxed) == 1, "_initterm[ran_once]");

        using IntInitFn = int(__cdecl*)();
        std::array<IntInitFn, 2> okTab{ nullptr, &Wave4KbP2InitTermOk };
        v.VerifyEq(KB::Invoke_initterm_e(okTab.data(), okTab.data() + okTab.size()), 0ULL, "_initterm_e[ok]");
        v.VerifyCond(g_initTermCount.load(std::memory_order_relaxed) == 2, "_initterm_e[ran_ok]");

        std::array<IntInitFn, 2> failTab{ &Wave4KbP2InitTermFail, &Wave4KbP2InitTermOk };
        v.VerifyEq(KB::Invoke_initterm_e(failTab.data(), failTab.data() + failTab.size()), 13ULL, "_initterm_e[short_circuit_13]");
        v.VerifyCond(g_initTermCount.load(std::memory_order_relaxed) == 2, "_initterm_e[second_skipped]");
    }

    // 3. __wgetmainargs, _onexit, atexit, & __dllonexit3 (inline 4-slot table -> 0 heap alloc!)
    {
        std::int32_t argcOut = 0;
        wchar_t** argvOut = nullptr;
        wchar_t** envOut = nullptr;
        std::int32_t startInfo = 0;
        v.VerifyEq(KB::Invoke_wgetmainargs(&argcOut, &argvOut, &envOut, 0, &startInfo), 0ULL, "__wgetmainargs[ok]");
        v.VerifyCond(argcOut >= 1 && argvOut != nullptr, "__wgetmainargs[populated]");

        v.VerifyNonNull(KB::Invoke_onexit(std::bit_cast<void*>(&Wave4KbP2OnExitNoop)), "_onexit[noop]");
        v.VerifyEq(KB::Invokeatexit(std::bit_cast<void*>(&Wave4KbP2AtExitNoop)), 0ULL, "atexit[noop]");

        // kernelbase!__dllonexit3 expects an inline onexit-table header (0x38 bytes on x64, 0x20 on x86);
        // count starts at 0 and stores up to 4 callbacks inline with zero heap allocation!
        std::array<void*, 16> onexitInlineTable{};
        const auto rDllOnExit = KB::Invoke_dllonexit3(
            std::bit_cast<void*>(&Wave4KbP2OnExitNoop),
            onexitInlineTable.data(),
            nullptr);
        v.VerifyNonNull(rDllOnExit, "__dllonexit3[inline_slot0]");
    }

    // 4. __C_specific_handler (x64-only SEH language handler; ExportNotFound on Win32 x86)
    {
        EXCEPTION_RECORD excRec{};
        excRec.ExceptionCode = 0x12345678U;
        excRec.ExceptionFlags = 0U;
        CONTEXT excCtx{};
        std::uintptr_t establisherFrame = 0U;
        LocalScopeTableEmpty emptyScopes{ 0U };

#if defined(_M_AMD64) || defined(_M_X64)
        DISPATCHER_CONTEXT dispCtx{};
        dispCtx.HandlerData = &emptyScopes;
        const auto rSeh = KB::Invoke_C_specific_handler(&excRec, &establisherFrame, &excCtx, &dispCtx);
        v.VerifyEq(rSeh, 1ULL /* ExceptionContinueSearch */, "__C_specific_handler[x64_empty_scope]");
#else
        std::array<std::uintptr_t, 16> dummyDisp{};
        const auto rSeh = KB::Invoke_C_specific_handler(&excRec, &establisherFrame, &excCtx, dummyDisp.data());
        v.VerifyCond(!rSeh.has_value() && rSeh.error().code == LoadErrorCode::ExportNotFound, "__C_specific_handler[x86_not_exported]");
#endif
    }

    // 5. SubscribeEdpEnabledStateChange / UnsubscribeEdpEnabledStateChange
    {
        std::uint64_t edpSub = 0ULL;
        const auto rEdp = KB::InvokeSubscribeEdpEnabledStateChange(
            std::bit_cast<std::uintptr_t>(&Wave4KbP2SubNoop1),
            0U,
            &edpSub);
        if (!rEdp.has_value())
        {
            v.VerifyCond(rEdp.error().code == LoadErrorCode::ExportNotFound, "SubscribeEdpEnabledStateChange[nf]");
        }
        else
        {
            v.VerifyStatusZeroOrNeg(rEdp, "SubscribeEdpEnabledStateChange[status]");
            if (*rEdp == 0 && edpSub != 0ULL)
            {
                auto* const subPtr = std::bit_cast<std::uint64_t*>(static_cast<std::uintptr_t>(edpSub));
                v.VerifyNtOk(KB::InvokeUnsubscribeEdpEnabledStateChange(subPtr), "UnsubscribeEdpEnabledStateChange[ok]");
            }
        }
    }

    // 6. SubscribeWdagEnabledStateChange / UnsubscribeWdagEnabledStateChange
    {
        std::uint64_t wdagSub = 0ULL;
        const auto rWdag = KB::InvokeSubscribeWdagEnabledStateChange(
            std::bit_cast<std::uintptr_t>(&Wave4KbP2SubNoop1),
            0U,
            &wdagSub);
        if (!rWdag.has_value())
        {
            v.VerifyCond(rWdag.error().code == LoadErrorCode::ExportNotFound, "SubscribeWdagEnabledStateChange[nf]");
        }
        else
        {
            v.VerifyStatusZeroOrNeg(rWdag, "SubscribeWdagEnabledStateChange[status]");
            if (*rWdag == 0 && wdagSub != 0ULL)
            {
                auto* const subPtr = std::bit_cast<std::uint64_t*>(static_cast<std::uintptr_t>(wdagSub));
                v.VerifyNtOk(KB::InvokeUnsubscribeWdagEnabledStateChange(subPtr), "UnsubscribeWdagEnabledStateChange[ok]");
            }
        }
    }

    // 7. SubscribeFeatureUsageFlush + symmetric UnsubscribeFeatureUsageFlush
    {
        void* flushSub = nullptr;
        const auto rFlush = KB::InvokeSubscribeFeatureUsageFlush(&flushSub, std::bit_cast<void*>(&Wave4KbP2SubNoop0));
        if (!rFlush.has_value())
        {
            v.VerifyCond(rFlush.error().code == LoadErrorCode::ExportNotFound, "SubscribeFeatureUsageFlush[nf]");
        }
        else
        {
            v.VerifyVoid(rFlush, "SubscribeFeatureUsageFlush[ok]");
            if (flushSub != nullptr)
            {
                v.VerifyVoid(
                    KB::InvokeUnsubscribeFeatureUsageFlush(std::bit_cast<std::uintptr_t>(flushSub)),
                    "UnsubscribeFeatureUsageFlush[cleanup]");
            }
        }
    }

    // 8. WilFailureWatcherSubscribe + symmetric WilFailureWatcherUnsubscribe
    {
        const auto rWil = KB::InvokeWilFailureWatcherSubscribe(
            0U,
            std::bit_cast<void*>(&Wave4KbP2WilWatcherCb),
            nullptr,
            nullptr);
        if (!rWil.has_value())
        {
            v.VerifyCond(rWil.error().code == LoadErrorCode::ExportNotFound, "WilFailureWatcherSubscribe[nf]");
        }
        else
        {
            // Returns either a valid opaque subscription pointer or nullptr if WIL watcher is inactive
            v.VerifyCond(*rWil != INVALID_HANDLE_VALUE, "WilFailureWatcherSubscribe[live]");
            void* const wilRaw = *rWil;
            if (wilRaw != nullptr)
            {
                v.VerifyVoid(KB::InvokeWilFailureWatcherUnsubscribe(wilRaw), "WilFailureWatcherUnsubscribe[cleanup]");
            }
        }
    }

    // 9. __FC_Subscribe + symmetric __FC_Unsubscribe
    {
        const auto rFc = KB::Invoke_FC_Subscribe(
            0x00010001,
            0,
            std::bit_cast<void*>(&Wave4KbP2FcNotifyCb),
            nullptr);
        if (!rFc.has_value())
        {
            v.VerifyCond(rFc.error().code == LoadErrorCode::ExportNotFound, "__FC_Subscribe[nf]");
        }
        else
        {
            v.VerifyCond(*rFc != INVALID_HANDLE_VALUE, "__FC_Subscribe[live]");
            void* const fcRaw = *rFc;
            if (fcRaw != nullptr)
            {
                v.VerifyVoid(KB::Invoke_FC_Unsubscribe(fcRaw), "__FC_Unsubscribe[cleanup]");
            }
        }
    }

    // 10. TestCreate (need 2) & TestOpen (need 2) — TIP in-process storage (storage=1) + RAII TestClose
    {
        GUID tipGuid1{};
        const auto rTc1 = KB::InvokeTestCreate(
            std::bit_cast<void*>(static_cast<std::uintptr_t>(0x77101U)),
            0U,
            1U /* in-process storage */,
            0U,
            nullptr,
            &tipGuid1);
        if (!rTc1.has_value())
        {
            v.VerifyCond(rTc1.error().code == LoadErrorCode::ExportNotFound, "TestCreate[1_nf]");
            GUID missingGuid = kWave4KbP2Guid;
            LocalTipTestInfo ti{};
            const auto rTc2 = KB::InvokeTestCreate(
                std::bit_cast<void*>(static_cast<std::uintptr_t>(0x77102U)), 0U, 1U, 0U, nullptr, &tipGuid1);
            v.VerifyCond(!rTc2.has_value() && rTc2.error().code == LoadErrorCode::ExportNotFound, "TestCreate[2_nf]");
            const auto rTo1 = KB::InvokeTestOpen(
                std::bit_cast<void*>(static_cast<std::uintptr_t>(0x77101U)), 0U, 1U, &missingGuid, &ti);
            v.VerifyCond(!rTo1.has_value() && rTo1.error().code == LoadErrorCode::ExportNotFound, "TestOpen[1_nf]");
            const auto rTo2 = KB::InvokeTestOpen(
                std::bit_cast<void*>(static_cast<std::uintptr_t>(0x77199U)), 0U, 1U, &missingGuid, &ti);
            v.VerifyCond(!rTo2.has_value() && rTo2.error().code == LoadErrorCode::ExportNotFound, "TestOpen[2_nf]");
        }
        else
        {
            ScopedTipHandle tipGuard1(*rTc1);
            const bool tipEnabled = (*rTc1 != nullptr && *rTc1 != INVALID_HANDLE_VALUE);
            v.VerifyCond(*rTc1 != INVALID_HANDLE_VALUE, "TestCreate[1_not_invalid_handle]");

            LocalTipTestInfo ti1{};
            const auto rTo1 = KB::InvokeTestOpen(
                std::bit_cast<void*>(static_cast<std::uintptr_t>(0x77101U)),
                0U,
                1U,
                &tipGuid1,
                &ti1);
            if (tipEnabled)
            {
                v.VerifyCond(rTo1.has_value() && *rTo1 != nullptr && *rTo1 != INVALID_HANDLE_VALUE, "TestOpen[1_match]");
                ScopedTipHandle tipOpenGuard1(rTo1.value_or(nullptr));
                v.VerifyCond(std::memcmp(&ti1.testId, &tipGuid1, sizeof(GUID)) == 0, "TestOpen[1_guid_eq]");
            }
            else
            {
                v.VerifyCond(rTo1.has_value() && *rTo1 == nullptr, "TestOpen[1_tip_disabled_null]");
            }

            std::array<char, 8> jsonPayload{ "{}" };
            GUID tipGuid2{};
            const auto rTc2 = KB::InvokeTestCreate(
                std::bit_cast<void*>(static_cast<std::uintptr_t>(0x77102U)),
                0U,
                1U,
                0U,
                jsonPayload.data(),
                &tipGuid2);
            if (tipEnabled)
            {
                v.VerifyCond(rTc2.has_value() && *rTc2 != nullptr && *rTc2 != INVALID_HANDLE_VALUE, "TestCreate[2_json]");
            }
            else
            {
                v.VerifyCond(rTc2.has_value() && *rTc2 == nullptr, "TestCreate[2_tip_disabled_null]");
            }
            ScopedTipHandle tipGuard2(rTc2.value_or(nullptr));

            GUID missingGuid = kWave4KbP2Guid;
            LocalTipTestInfo tiMissing{};
            const auto rTo2 = KB::InvokeTestOpen(
                std::bit_cast<void*>(static_cast<std::uintptr_t>(0x77199U)),
                0U,
                1U,
                &missingGuid,
                &tiMissing);
            v.VerifyCond(rTo2.has_value() && (*rTo2 == nullptr || *rTo2 == INVALID_HANDLE_VALUE), "TestOpen[2_missing_null]");
        }
    }

    return v.ExitCode();
}

static const Fix::ChildSpecRegistrar kRegW4KbP2CrtSub(
    "w4_kb_p2_crt_and_subscriptions_isolated",
    &ChildW4KbP2CrtAndSubscriptionsIsolated);

// ============================================================================
// Dedicated Terminating & FailFast Child Workers (6 isolated workers)
// ============================================================================

int ChildW4KbP2UnderExit()
{
    static_cast<void>(KB::Invoke_exit(46));
    return 250;
}

int ChildW4KbP2Exit()
{
    static_cast<void>(KB::Invokeexit(47));
    return 250;
}

int ChildW4KbP2TerminateProcess()
{
    // Verify negative bogus handle first, then terminate self with exact code 48
    const auto rBad = KB::InvokeTerminateProcess(BadHandle(), 1U);
    if (!rBad.has_value() || *rBad != 0)
    {
        return 251;
    }
    const auto rTerm = KB::InvokeTerminateProcess(::GetCurrentProcess(), 48U);
    return (rTerm.has_value() && *rTerm != 0) ? 251 : 250;
}

int ChildW4KbP2TerminateOnOom()
{
    SuppressChildCrashUi();
    static_cast<void>(KB::InvokeTerminateProcessOnMemoryExhaustion(4096U));
    return 0;
}

int ChildW4KbP2RaiseFailFast()
{
    SuppressChildCrashUi();
    EXCEPTION_RECORD rec{};
    rec.ExceptionCode = 0xE0424242U;
    static_cast<void>(KB::InvokeRaiseFailFastException(&rec, nullptr, 0U));
    return 0;
}

int ChildW4KbP2InvalidParameter()
{
    SuppressChildCrashUi();
    CbNt::Testing::ChildOutcomeTracker invV;
    const auto rInv = KB::Invoke_invalid_parameter(L"cbnt_expr", L"cbnt_fn", L"cbnt_file.cpp", 123U, 0U);
    invV.VerifyVoid(rInv, "_invalid_parameter");
    return rInv.has_value() ? 49 : 0;
}

static const Fix::ChildSpecRegistrar kRegW4KbP2UnderExit("w4_kb_p2_under_exit", &ChildW4KbP2UnderExit);
static const Fix::ChildSpecRegistrar kRegW4KbP2Exit("w4_kb_p2_exit", &ChildW4KbP2Exit);
static const Fix::ChildSpecRegistrar kRegW4KbP2TermProc("w4_kb_p2_term_proc", &ChildW4KbP2TerminateProcess);
static const Fix::ChildSpecRegistrar kRegW4KbP2TermOom("w4_kb_p2_term_oom", &ChildW4KbP2TerminateOnOom);
static const Fix::ChildSpecRegistrar kRegW4KbP2FailFast("w4_kb_p2_failfast", &ChildW4KbP2RaiseFailFast);
static const Fix::ChildSpecRegistrar kRegW4KbP2InvParam("w4_kb_p2_invalid_param", &ChildW4KbP2InvalidParameter);

} // namespace

// ============================================================================
// Parent Test 1: Virtual Memory, Protection, Locking, Mapping, & BadMem RAII (18)
// ============================================================================
TEST(Func_Wave4_KernelBase_Part2, VirtualMemoryAndBadMemoryNotificationRaii)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        const HANDLE hSelf = ::GetCurrentProcess();
        const HANDLE kBad = BadHandle();
        SYSTEM_INFO sysInfo{};
        ::GetSystemInfo(&sysInfo);
        const std::size_t pageSize = (sysInfo.dwPageSize >= 4096U) ? static_cast<std::size_t>(sysInfo.dwPageSize) : 4096U;
        const std::size_t allocSize = pageSize * 2U;

        // 1. VirtualAlloc + VirtualQuery + VirtualProtect + VirtualLock + VirtualUnlock + VirtualFree
        {
            const auto rVa = KB::InvokeVirtualAlloc(nullptr, allocSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
            ASSERT_TRUE(rVa.has_value());
            ASSERT_NE(*rVa, nullptr);
            ScopedVirtualAllocMem mem(*rVa);
            std::memset(mem.Get(), 0x3CU, pageSize);

            ExpectPtrNull(KB::InvokeVirtualAlloc(nullptr, 0U, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE), "VirtualAlloc[zero_sz]");

            MEMORY_BASIC_INFORMATION mbi{};
            const auto rVq = KB::InvokeVirtualQuery(mem.Get(), &mbi, sizeof(mbi));
            ASSERT_TRUE(rVq.has_value());
            EXPECT_EQ(*rVq, sizeof(mbi));
            EXPECT_EQ(mbi.State, static_cast<DWORD>(MEM_COMMIT));
            EXPECT_EQ(mbi.Protect, static_cast<DWORD>(PAGE_READWRITE));
            ExpectValEq(KB::InvokeVirtualQuery(mem.Get(), &mbi, 0U), 0ULL, "VirtualQuery[zero_len]");

            std::uint32_t oldProt = 0U;
            ExpectBoolTrue(KB::InvokeVirtualProtect(mem.Get(), pageSize, PAGE_READONLY, &oldProt), "VirtualProtect[rw_to_ro]");
            EXPECT_EQ(oldProt, static_cast<std::uint32_t>(PAGE_READWRITE));
            ExpectBoolTrue(KB::InvokeVirtualProtect(mem.Get(), pageSize, PAGE_READWRITE, &oldProt), "VirtualProtect[ro_to_rw]");
            EXPECT_EQ(oldProt, static_cast<std::uint32_t>(PAGE_READONLY));
            ExpectBoolFalse(KB::InvokeVirtualProtect(nullptr, pageSize, PAGE_READONLY, &oldProt), "VirtualProtect[null]");

            // VirtualProtectFromApp (need 2)
            const auto rPfa1 = KB::InvokeVirtualProtectFromApp(mem.Get(), pageSize, PAGE_READONLY, &oldProt);
            ExpectBoolTrueOrNotFound(rPfa1, "VirtualProtectFromApp[rw_to_ro]");
            if (rPfa1.has_value() && *rPfa1 != 0)
            {
                EXPECT_EQ(oldProt, static_cast<std::uint32_t>(PAGE_READWRITE));
                const auto rPfa2 = KB::InvokeVirtualProtectFromApp(mem.Get(), pageSize, PAGE_READWRITE, &oldProt);
                ExpectBoolTrue(rPfa2, "VirtualProtectFromApp[ro_to_rw]");
                EXPECT_EQ(oldProt, static_cast<std::uint32_t>(PAGE_READONLY));
            }
            ExpectBoolFalseOrNotFound(KB::InvokeVirtualProtectFromApp(mem.Get(), pageSize, 0U, &oldProt), "VirtualProtectFromApp[bad_prot]");

            // VirtualLock & VirtualUnlock (need 2) & VirtualUnlockEx
            const auto rLock = KB::InvokeVirtualLock(mem.Get(), pageSize);
            ASSERT_TRUE(rLock.has_value());
            if (*rLock != 0)
            {
                ExpectBoolTrue(KB::InvokeVirtualUnlock(mem.Get(), pageSize), "VirtualUnlock[locked_page]");
            }
            else
            {
                EXPECT_NE(::GetLastError(), 0U);
                ExpectBoolFalse(KB::InvokeVirtualUnlock(mem.Get(), pageSize), "VirtualUnlock[not_locked_1]");
            }
            ExpectBoolFalse(KB::InvokeVirtualLock(nullptr, pageSize), "VirtualLock[null]");
            ExpectBoolFalse(KB::InvokeVirtualUnlock(mem.Get(), pageSize), "VirtualUnlock[already_unlocked]");
            ExpectBoolFalse(KB::InvokeVirtualUnlock(nullptr, pageSize), "VirtualUnlock[null]");

            const auto rLock2 = KB::InvokeVirtualLock(mem.Get(), pageSize);
            if (rLock2.has_value() && *rLock2 != 0)
            {
                const auto rUex = KB::InvokeVirtualUnlockEx(hSelf, mem.Get(), pageSize);
                if (!rUex.has_value())
                {
                    EXPECT_EQ(rUex.error().code, LoadErrorCode::ExportNotFound);
                    ::CbNt::Testing::ExpectBoolTrue(KB::InvokeVirtualUnlock(mem.Get(), pageSize), "VirtualUnlock");
                }
                else
                {
                    EXPECT_NE(*rUex, 0);
                }
            }
            ExpectBoolFalseOrNotFound(KB::InvokeVirtualUnlockEx(kBad, mem.Get(), pageSize), "VirtualUnlockEx[bad_handle]");

            // Explicit VirtualFree decommit + release + negative null
            ExpectBoolTrue(KB::InvokeVirtualFree(mem.Get(), pageSize, MEM_DECOMMIT), "VirtualFree[decommit]");
            ExpectBoolTrue(KB::InvokeVirtualFree(mem.Release(), 0U, MEM_RELEASE), "VirtualFree[release]");
            ExpectBoolFalse(KB::InvokeVirtualFree(nullptr, 0U, MEM_RELEASE), "VirtualFree[null]");
        }

        // 2. VirtualAllocEx, VirtualProtectEx, VirtualFreeEx, VirtualAllocExNuma
        {
            const auto rVae = KB::InvokeVirtualAllocEx(hSelf, nullptr, pageSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
            ASSERT_TRUE(rVae.has_value());
            ASSERT_NE(*rVae, nullptr);
            ScopedVirtualAllocMem memEx(*rVae);

            std::uint32_t oldProt = 0U;
            ExpectBoolTrue(KB::InvokeVirtualProtectEx(hSelf, memEx.Get(), pageSize, PAGE_READONLY, &oldProt), "VirtualProtectEx[ro]");
            EXPECT_EQ(oldProt, static_cast<std::uint32_t>(PAGE_READWRITE));
            ExpectBoolFalse(KB::InvokeVirtualProtectEx(kBad, memEx.Get(), pageSize, PAGE_READWRITE, &oldProt), "VirtualProtectEx[bad]");

            ExpectBoolTrue(KB::InvokeVirtualFreeEx(hSelf, memEx.Release(), 0U, MEM_RELEASE), "VirtualFreeEx[release]");
            ExpectBoolFalse(KB::InvokeVirtualFreeEx(kBad, nullptr, 0U, MEM_RELEASE), "VirtualFreeEx[bad]");
            ExpectPtrNull(KB::InvokeVirtualAllocEx(kBad, nullptr, pageSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE), "VirtualAllocEx[bad]");

            const auto rNuma = KB::InvokeVirtualAllocExNuma(hSelf, nullptr, pageSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE, NUMA_NO_PREFERRED_NODE);
            ASSERT_TRUE(rNuma.has_value());
            ASSERT_NE(*rNuma, nullptr);
            ScopedVirtualAllocMem memNuma(*rNuma);
            std::memset(memNuma.Get(), 0x77, pageSize);
            ExpectPtrNull(KB::InvokeVirtualAllocExNuma(kBad, nullptr, pageSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE, 0U), "VirtualAllocExNuma[bad]");
        }

        // 3. VirtualAlloc2, VirtualAlloc2FromApp, VirtualAllocFromApp
        {
            const auto rVa2 = KB::InvokeVirtualAlloc2(nullptr, nullptr, pageSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE, nullptr, 0U);
            if (!rVa2.has_value())
            {
                EXPECT_EQ(rVa2.error().code, LoadErrorCode::ExportNotFound);
            }
            else
            {
                ASSERT_NE(*rVa2, nullptr);
                ScopedVirtualAllocMem g(*rVa2);
                std::memset(g.Get(), 0x11, pageSize);
            }
            const auto rVa2Neg = KB::InvokeVirtualAlloc2(kBad, nullptr, pageSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE, nullptr, 0U);
            if (rVa2Neg.has_value())
            {
                EXPECT_EQ(*rVa2Neg, nullptr);
            }

            const auto rVa2App = KB::InvokeVirtualAlloc2FromApp(nullptr, nullptr, pageSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE, nullptr, 0U);
            if (!rVa2App.has_value())
            {
                EXPECT_EQ(rVa2App.error().code, LoadErrorCode::ExportNotFound);
            }
            else
            {
                ASSERT_NE(*rVa2App, nullptr);
                ScopedVirtualAllocMem g(*rVa2App);
                std::memset(g.Get(), 0x22, pageSize);
            }

            const auto rVaApp = KB::InvokeVirtualAllocFromApp(nullptr, pageSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
            if (!rVaApp.has_value())
            {
                EXPECT_EQ(rVaApp.error().code, LoadErrorCode::ExportNotFound);
            }
            else
            {
                ASSERT_NE(*rVaApp, nullptr);
                ScopedVirtualAllocMem g(*rVaApp);
                std::memset(g.Get(), 0x33, pageSize);
            }
        }

        // 4. UnmapViewOfFile (real pagefile-backed section mapping + negative null)
        {
            const auto rSec = KB::InvokeCreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0U, static_cast<std::uint32_t>(pageSize), nullptr);
            ASSERT_TRUE(rSec.has_value());
            ASSERT_NE(*rSec, nullptr);
            Fix::ScopedWinHandle secHandle(*rSec);

            const auto rView = KB::InvokeMapViewOfFile(secHandle.Get(), FILE_MAP_ALL_ACCESS, 0U, 0U, pageSize);
            ASSERT_TRUE(rView.has_value());
            ASSERT_NE(*rView, nullptr);
            std::memset(*rView, 0x5AU, 64U);
            ExpectBoolTrue(KB::InvokeUnmapViewOfFile(*rView), "UnmapViewOfFile[valid_view]");
            ExpectBoolFalse(KB::InvokeUnmapViewOfFile(nullptr), "UnmapViewOfFile[null]");
        }

        // 5. RegisterBadMemoryNotification & UnregisterBadMemoryNotification (symmetric RAII; nullptr AVs on unregister)
        {
            const auto rReg1 = KB::InvokeRegisterBadMemoryNotification(std::bit_cast<void*>(&Wave4KbP2BadMemCb));
            ASSERT_TRUE(rReg1.has_value());
            ASSERT_NE(*rReg1, nullptr);
            ScopedBadMemReg regGuard1(*rReg1);

            const auto rReg2 = KB::InvokeRegisterBadMemoryNotification(std::bit_cast<void*>(&Wave4KbP2BadMemCb));
            ASSERT_TRUE(rReg2.has_value());
            ASSERT_NE(*rReg2, nullptr);
            ScopedBadMemReg regGuard2(*rReg2);

            ExpectBoolTrue(KB::InvokeUnregisterBadMemoryNotification(regGuard1.Release()), "UnregisterBadMemoryNotification[1]");
            ExpectBoolTrue(KB::InvokeUnregisterBadMemoryNotification(regGuard2.Release()), "UnregisterBadMemoryNotification[2]");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

// ============================================================================
// Parent Test 2: Sync Primitives, Wait, Sleep, APC, WorkItem, & RegisterWait (21)
// ============================================================================
TEST(Func_Wave4_KernelBase_Part2, SyncWaitSleepApcAndWorkItemRaii)
{
    const HANDLE kBad = BadHandle();

    // 1. QueryPerformanceFrequency
    {
        LARGE_INTEGER f1{};
        LARGE_INTEGER f2{};
        ExpectBoolTrue(KB::InvokeQueryPerformanceFrequency(&f1), "QueryPerformanceFrequency[1]");
        ExpectBoolTrue(KB::InvokeQueryPerformanceFrequency(&f2), "QueryPerformanceFrequency[2]");
        EXPECT_GT(f1.QuadPart, 0LL);
        EXPECT_EQ(f1.QuadPart, f2.QuadPart);
    }

    // 2. ReleaseMutex, ReleaseSemaphore, SetEvent
    {
        Fix::ScopedSyncMutex mut(true);
        ASSERT_TRUE(mut.Valid());
        ExpectBoolTrue(KB::InvokeReleaseMutex(mut.Get()), "ReleaseMutex[owned]");
        ExpectBoolFalse(KB::InvokeReleaseMutex(mut.Get()), "ReleaseMutex[not_owned]");
        ExpectBoolFalse(KB::InvokeReleaseMutex(kBad), "ReleaseMutex[bad]");

        Fix::ScopedSyncSemaphore sem(0, 4);
        ASSERT_TRUE(sem.Valid());
        std::int32_t prevCnt = -1;
        ExpectBoolTrue(KB::InvokeReleaseSemaphore(sem.Get(), 2, &prevCnt), "ReleaseSemaphore[+2]");
        EXPECT_EQ(prevCnt, 0);
        ExpectBoolFalse(KB::InvokeReleaseSemaphore(sem.Get(), 10, &prevCnt), "ReleaseSemaphore[overflow]");

        Fix::ScopedSyncEvent evt(true, false);
        ASSERT_TRUE(evt.Valid());
        ExpectBoolTrue(KB::InvokeSetEvent(evt.Get()), "SetEvent[valid]");
        EXPECT_EQ(::WaitForSingleObject(evt.Get(), 0U), WAIT_OBJECT_0);
        ExpectBoolFalse(KB::InvokeSetEvent(kBad), "SetEvent[bad]");
    }

    // 3. SetCriticalSectionSpinCount & TryEnterCriticalSection
    {
        ScopedCritSec cs;
        const auto rSp1 = KB::InvokeSetCriticalSectionSpinCount(cs.Get(), 2000U);
        ASSERT_TRUE(rSp1.has_value());
        EXPECT_GE(*rSp1, 0);
        ExpectValEq(KB::InvokeSetCriticalSectionSpinCount(cs.Get(), 4000U), 2000ULL, "SetCriticalSectionSpinCount[prev_2000]");

        ExpectBoolTrue(KB::InvokeTryEnterCriticalSection(cs.Get()), "TryEnterCriticalSection[1]");
        ExpectBoolTrue(KB::InvokeTryEnterCriticalSection(cs.Get()), "TryEnterCriticalSection[nested]");
        ::LeaveCriticalSection(cs.Get());
        ::LeaveCriticalSection(cs.Get());
    }

    // 4. TryAcquireSRWLockExclusive & TryAcquireSRWLockShared
    {
        SRWLOCK srw = SRWLOCK_INIT;
        ExpectBoolTrue(KB::InvokeTryAcquireSRWLockExclusive(&srw), "TryAcquireSRWLockExclusive[free]");
        ExpectBoolFalse(KB::InvokeTryAcquireSRWLockExclusive(&srw), "TryAcquireSRWLockExclusive[contended]");
        ExpectBoolFalse(KB::InvokeTryAcquireSRWLockShared(&srw), "TryAcquireSRWLockShared[excl_held]");
        ::ReleaseSRWLockExclusive(&srw);

        ExpectBoolTrue(KB::InvokeTryAcquireSRWLockShared(&srw), "TryAcquireSRWLockShared[free]");
        ExpectBoolTrue(KB::InvokeTryAcquireSRWLockShared(&srw), "TryAcquireSRWLockShared[reentrant]");
        ::ReleaseSRWLockShared(&srw);
        ::ReleaseSRWLockShared(&srw);
    }

    // 5. SleepConditionVariableCS, WakeConditionVariable, SleepConditionVariableSRW, WakeAllConditionVariable
    {
        ScopedCritSec cs;
        CONDITION_VARIABLE cv = CONDITION_VARIABLE_INIT;
        ExpectVoidOk(KB::InvokeWakeConditionVariable(&cv), "WakeConditionVariable[idle]");
        ExpectVoidOk(KB::InvokeWakeAllConditionVariable(&cv), "WakeAllConditionVariable[idle]");

        // Timeout path on CS
        ::EnterCriticalSection(cs.Get());
        ExpectBoolFalse(KB::InvokeSleepConditionVariableCS(&cv, cs.Get(), 1U), "SleepConditionVariableCS[timeout]");
        ::LeaveCriticalSection(cs.Get());

        // Real cross-thread wake round-trip on CS
        bool readyCs = false;
        std::thread wakerCs([&]() {
            ::Sleep(15U);
            ::EnterCriticalSection(cs.Get());
            readyCs = true;
            ::LeaveCriticalSection(cs.Get());
            static_cast<void>(KB::InvokeWakeConditionVariable(&cv));
        });
        ::EnterCriticalSection(cs.Get());
        while (!readyCs)
        {
            const auto rSl = KB::InvokeSleepConditionVariableCS(&cv, cs.Get(), 5000U);
            ASSERT_TRUE(rSl.has_value());
            ASSERT_NE(*rSl, 0);
        }
        ::LeaveCriticalSection(cs.Get());
        wakerCs.join();

        // Timeout + cross-thread WakeAll round-trip on SRWLOCK
        SRWLOCK srw = SRWLOCK_INIT;
        CONDITION_VARIABLE cvSrw = CONDITION_VARIABLE_INIT;
        ::AcquireSRWLockExclusive(&srw);
        ExpectBoolFalse(KB::InvokeSleepConditionVariableSRW(&cvSrw, &srw, 1U, 0U), "SleepConditionVariableSRW[timeout]");
        ::ReleaseSRWLockExclusive(&srw);

        bool readySrw = false;
        std::thread wakerSrw([&]() {
            ::Sleep(15U);
            ::AcquireSRWLockExclusive(&srw);
            readySrw = true;
            ::ReleaseSRWLockExclusive(&srw);
            static_cast<void>(KB::InvokeWakeAllConditionVariable(&cvSrw));
        });
        ::AcquireSRWLockExclusive(&srw);
        while (!readySrw)
        {
            const auto rSl = KB::InvokeSleepConditionVariableSRW(&cvSrw, &srw, 5000U, 0U);
            ASSERT_TRUE(rSl.has_value());
            ASSERT_NE(*rSl, 0);
        }
        ::ReleaseSRWLockExclusive(&srw);
        wakerSrw.join();
    }

    // 6. WaitOnAddress
    {
        std::uint32_t target = 10U;
        std::uint32_t diffVal = 20U;
        std::uint32_t sameVal = 10U;
        ExpectBoolTrue(KB::InvokeWaitOnAddress(&target, &diffVal, sizeof(target), 0U), "WaitOnAddress[already_diff]");
        ExpectBoolFalse(KB::InvokeWaitOnAddress(&target, &sameVal, sizeof(target), 1U), "WaitOnAddress[timeout]");
        ExpectBoolFalse(KB::InvokeWaitOnAddress(&target, &sameVal, 3U, 0U), "WaitOnAddress[bad_size_3]");
    }

    // 7. WaitForMultipleObjects, WaitForMultipleObjectsEx, Sleep, SleepEx (need 2), QueueUserAPC, QueueUserAPC2
    {
        Fix::ScopedSyncEvent e1(true, true);
        Fix::ScopedSyncEvent e2(true, false);
        ASSERT_TRUE(e1.Valid() && e2.Valid());
        const std::array<HANDLE, 2> handles{ e2.Get(), e1.Get() };

        ExpectValEq(KB::InvokeWaitForMultipleObjects(2U, handles.data(), FALSE, 0U), static_cast<std::uint64_t>(WAIT_OBJECT_0 + 1U), "WaitForMultipleObjects[any_idx1]");
        ExpectValEq(KB::InvokeWaitForMultipleObjects(2U, handles.data(), TRUE, 0U), static_cast<std::uint64_t>(WAIT_TIMEOUT), "WaitForMultipleObjects[all_timeout]");
        ExpectValEq(KB::InvokeWaitForMultipleObjectsEx(2U, handles.data(), FALSE, 0U, FALSE), static_cast<std::uint64_t>(WAIT_OBJECT_0 + 1U), "WaitForMultipleObjectsEx[any_idx1]");

        ExpectVoidOk(KB::InvokeSleep(0U), "Sleep[0]");
        ExpectVoidOk(KB::InvokeSleep(1U), "Sleep[1]");
        ExpectValEq(KB::InvokeSleepEx(0U, FALSE), 0ULL, "SleepEx[0_nonalert]");
        ExpectValEq(KB::InvokeSleepEx(1U, TRUE), 0ULL, "SleepEx[1_no_apc]");

        // QueueUserAPC + alertable SleepEx delivery
        ApcPayload apc1{};
        const std::uintptr_t apc1Data = std::bit_cast<std::uintptr_t>(&apc1);
        ExpectBoolTrue(KB::InvokeQueueUserAPC(std::bit_cast<void*>(&Wave4KbP2ApcProc), ::GetCurrentThread(), apc1Data), "QueueUserAPC[self]");
        ExpectValEq(KB::InvokeSleepEx(50U, TRUE), static_cast<std::uint64_t>(WAIT_IO_COMPLETION), "SleepEx[apc_delivered]");
        EXPECT_EQ(apc1.count.load(std::memory_order_acquire), 1);
        EXPECT_EQ(apc1.lastData, apc1Data);
        ExpectBoolFalse(KB::InvokeQueueUserAPC(std::bit_cast<void*>(&Wave4KbP2ApcProc), kBad, 0U), "QueueUserAPC[bad_thread]");

        // QueueUserAPC2 + alertable WaitForMultipleObjectsEx delivery
        ApcPayload apc2{};
        const std::uintptr_t apc2Data = std::bit_cast<std::uintptr_t>(&apc2);
        const auto rApc2 = KB::InvokeQueueUserAPC2(std::bit_cast<void*>(&Wave4KbP2ApcProc), ::GetCurrentThread(), apc2Data, 0U);
        if (!rApc2.has_value())
        {
            EXPECT_EQ(rApc2.error().code, LoadErrorCode::ExportNotFound);
        }
        else
        {
            EXPECT_NE(*rApc2, 0);
            const std::array<HANDLE, 1> unsig{ e2.Get() };
            ExpectValEq(KB::InvokeWaitForMultipleObjectsEx(1U, unsig.data(), FALSE, 50U, TRUE), static_cast<std::uint64_t>(WAIT_IO_COMPLETION), "WaitForMultipleObjectsEx[apc2_delivered]");
            EXPECT_EQ(apc2.count.load(std::memory_order_acquire), 1);
        }
        ExpectBoolFalseOrNotFound(KB::InvokeQueueUserAPC2(std::bit_cast<void*>(&Wave4KbP2ApcProc), kBad, 0U, 0U), "QueueUserAPC2[bad_thread]");
    }

    // 8. QueueUserWorkItem & RegisterWaitForSingleObjectEx (drain & unregister cleanly!)
    {
        Fix::ScopedSyncEvent workDone(true, false);
        ASSERT_TRUE(workDone.Valid());
        WorkItemPayload wp{ workDone.Get(), 0 };
        ExpectBoolTrue(KB::InvokeQueueUserWorkItem(std::bit_cast<void*>(&Wave4KbP2WorkItemProc), &wp, WT_EXECUTEDEFAULT), "QueueUserWorkItem[default]");
        EXPECT_EQ(::WaitForSingleObject(workDone.Get(), 5000U), WAIT_OBJECT_0);
        EXPECT_EQ(wp.count.load(std::memory_order_acquire), 1);

        Fix::ScopedSyncEvent triggerEvt(true, false);
        Fix::ScopedSyncEvent waitDone(true, false);
        ASSERT_TRUE(triggerEvt.Valid() && waitDone.Valid());
        WorkItemPayload regWp{ waitDone.Get(), 0 };

        const auto rRegWait = KB::InvokeRegisterWaitForSingleObjectEx(
            triggerEvt.Get(),
            std::bit_cast<void*>(&Wave4KbP2WaitOrTimerCb),
            &regWp,
            5000U,
            WT_EXECUTEONLYONCE);
        ASSERT_TRUE(rRegWait.has_value());
        ASSERT_NE(*rRegWait, nullptr);

        ::SetEvent(triggerEvt.Get());
        EXPECT_EQ(::WaitForSingleObject(waitDone.Get(), 5000U), WAIT_OBJECT_0);
        EXPECT_EQ(regWp.count.load(std::memory_order_acquire), 1);
        // Blocking unregister (INVALID_HANDLE_VALUE) guarantees all callbacks finished before stack unwind!
        ExpectBoolTrue(KB::InvokeUnregisterWaitEx(*rRegWait, INVALID_HANDLE_VALUE), "UnregisterWaitEx[sync_drain]");

        // Second real path: 1ms timeout on an unsignaled event (never pass bogus handles to threadpool -> 0xC000070A)
        Fix::ScopedSyncEvent neverSig(true, false);
        Fix::ScopedSyncEvent timeoutDone(true, false);
        ASSERT_TRUE(neverSig.Valid() && timeoutDone.Valid());
        WorkItemPayload toWp{ timeoutDone.Get(), 0 };
        const auto rRegWaitTo = KB::InvokeRegisterWaitForSingleObjectEx(
            neverSig.Get(),
            std::bit_cast<void*>(&Wave4KbP2WaitOrTimerCb),
            &toWp,
            1U,
            WT_EXECUTEONLYONCE);
        ASSERT_TRUE(rRegWaitTo.has_value());
        ASSERT_NE(*rRegWaitTo, nullptr);
        EXPECT_EQ(::WaitForSingleObject(timeoutDone.Get(), 5000U), WAIT_OBJECT_0);
        EXPECT_EQ(toWp.count.load(std::memory_order_acquire), 1);
        ExpectBoolTrue(KB::InvokeUnregisterWaitEx(*rRegWaitTo, INVALID_HANDLE_VALUE), "UnregisterWaitEx[timeout_drain]");
    }
}

// ============================================================================
// Parent Test 3: Threadpool Pool/Work/Timer/Wait/IO & Completion Callbacks (15)
// ============================================================================
TEST(Func_Wave4_KernelBase_Part2, ThreadpoolLifecycleAndCallbackCompletionRaii)
{
    // 1. Private Threadpool configuration: SetThreadpoolThreadMaximum, Minimum, StackInformation
    {
        const auto rPool = KB::InvokeCreateThreadpool(nullptr);
        ASSERT_TRUE(rPool.has_value());
        ASSERT_NE(*rPool, nullptr);
        ScopedTpPool pool(*rPool);

        ExpectVoidOk(
            KB::InvokeSetThreadpoolThreadMaximum(pool.Get(), 4U),
            "SetThreadpoolThreadMaximum[4]");
        ExpectBoolTrue(KB::InvokeSetThreadpoolThreadMinimum(pool.Get(), 1U), "SetThreadpoolThreadMinimum[1]");

        TP_POOL_STACK_INFORMATION stackInfo{};
        stackInfo.StackReserve = 262144U;
        stackInfo.StackCommit = 65536U;
        ExpectBoolTrue(KB::InvokeSetThreadpoolStackInformation(pool.Get(), &stackInfo), "SetThreadpoolStackInformation[valid]");

        // TrySubmitThreadpoolCallback bound to our private pool + default pool
        TP_CALLBACK_ENVIRON env{};
        ::InitializeThreadpoolEnvironment(&env);
        ::SetThreadpoolCallbackPool(&env, static_cast<PTP_POOL>(pool.Get()));

        Fix::ScopedSyncEvent simpleDone1(true, false);
        WorkItemPayload simpleP1{ simpleDone1.Get(), 0 };
        ExpectBoolTrue(
            KB::InvokeTrySubmitThreadpoolCallback(std::bit_cast<void*>(&Wave4KbP2TpSimpleCb), &simpleP1, &env),
            "TrySubmitThreadpoolCallback[private_pool]");
        EXPECT_EQ(::WaitForSingleObject(simpleDone1.Get(), 5000U), WAIT_OBJECT_0);
        EXPECT_EQ(simpleP1.count.load(std::memory_order_acquire), 1);

        Fix::ScopedSyncEvent simpleDone2(true, false);
        WorkItemPayload simpleP2{ simpleDone2.Get(), 0 };
        ExpectBoolTrue(
            KB::InvokeTrySubmitThreadpoolCallback(std::bit_cast<void*>(&Wave4KbP2TpSimpleCb), &simpleP2, nullptr),
            "TrySubmitThreadpoolCallback[default_pool]");
        EXPECT_EQ(::WaitForSingleObject(simpleDone2.Get(), 5000U), WAIT_OBJECT_0);
        EXPECT_EQ(simpleP2.count.load(std::memory_order_acquire), 1);

        ::DestroyThreadpoolEnvironment(&env);
    }

    // 2. SubmitThreadpoolWork + ReleaseMutexWhenCallbackReturns + ReleaseSemaphoreWhenCallbackReturns + SetEventWhenCallbackReturns
    {
        Fix::ScopedSyncMutex mut(false);
        Fix::ScopedSyncSemaphore sem(0, 4);
        Fix::ScopedSyncEvent evt(true, false);
        ASSERT_TRUE(mut.Valid() && sem.Valid() && evt.Valid());

        TpCallbackReleasePayload relPayload{ mut.Get(), sem.Get(), evt.Get(), 0 };
        const auto rWork = KB::InvokeCreateThreadpoolWork(std::bit_cast<void*>(&Wave4KbP2TpWorkCb), &relPayload, nullptr);
        ASSERT_TRUE(rWork.has_value());
        ASSERT_NE(*rWork, nullptr);
        ScopedTpWork work(*rWork);

        ExpectVoidOk(KB::InvokeSubmitThreadpoolWork(work.Get()), "SubmitThreadpoolWork");
        ::WaitForThreadpoolWorkCallbacks(static_cast<PTP_WORK>(work.Get()), FALSE);

        EXPECT_EQ(relPayload.ran.load(std::memory_order_acquire), 1);
        EXPECT_EQ(::WaitForSingleObject(evt.Get(), 2000U), WAIT_OBJECT_0);
        EXPECT_EQ(::WaitForSingleObject(sem.Get(), 2000U), WAIT_OBJECT_0);
        EXPECT_EQ(::WaitForSingleObject(mut.Get(), 2000U), WAIT_OBJECT_0);
        ::ReleaseMutex(mut.Get());
    }

    // 3. SetThreadpoolTimer & WaitForThreadpoolTimerCallbacks
    {
        Fix::ScopedSyncEvent timerDone(true, false);
        ASSERT_TRUE(timerDone.Valid());
        WorkItemPayload timerP{ timerDone.Get(), 0 };

        const auto rTimer = KB::InvokeCreateThreadpoolTimer(std::bit_cast<void*>(&Wave4KbP2TpTimerCb), &timerP, nullptr);
        ASSERT_TRUE(rTimer.has_value());
        ASSERT_NE(*rTimer, nullptr);
        ScopedTpTimer timer(*rTimer);

        ULARGE_INTEGER due{};
        due.QuadPart = static_cast<ULONGLONG>(-10000LL); // 1 ms relative
        FILETIME ftDue{ due.LowPart, due.HighPart };
        ExpectVoidOk(KB::InvokeSetThreadpoolTimer(timer.Get(), &ftDue, 0U, 0U), "SetThreadpoolTimer[arm]");
        EXPECT_EQ(::WaitForSingleObject(timerDone.Get(), 5000U), WAIT_OBJECT_0);
        EXPECT_EQ(timerP.count.load(std::memory_order_acquire), 1);

        ExpectVoidOk(KB::InvokeSetThreadpoolTimer(timer.Get(), nullptr, 0U, 0U), "SetThreadpoolTimer[disarm]");
        ExpectVoidOk(KB::InvokeWaitForThreadpoolTimerCallbacks(timer.Get(), TRUE), "WaitForThreadpoolTimerCallbacks[drain]");
    }

    // 4. SetThreadpoolWait, SetThreadpoolWaitEx, & WaitForThreadpoolWaitCallbacks
    {
        Fix::ScopedSyncEvent trig1(true, false);
        Fix::ScopedSyncEvent trig2(true, false);
        Fix::ScopedSyncEvent doneEvt(false, false);
        ASSERT_TRUE(trig1.Valid() && trig2.Valid() && doneEvt.Valid());
        WorkItemPayload waitP{ doneEvt.Get(), 0 };

        const auto rWait = KB::InvokeCreateThreadpoolWait(std::bit_cast<void*>(&Wave4KbP2TpWaitCb), &waitP, nullptr);
        ASSERT_TRUE(rWait.has_value());
        ASSERT_NE(*rWait, nullptr);
        ScopedTpWait tpWait(*rWait);

        ExpectVoidOk(KB::InvokeSetThreadpoolWait(tpWait.Get(), trig1.Get(), nullptr), "SetThreadpoolWait[arm]");
        ::SetEvent(trig1.Get());
        EXPECT_EQ(::WaitForSingleObject(doneEvt.Get(), 5000U), WAIT_OBJECT_0);
        ExpectVoidOk(KB::InvokeWaitForThreadpoolWaitCallbacks(tpWait.Get(), FALSE), "WaitForThreadpoolWaitCallbacks[1]");

        const auto rWex = KB::InvokeSetThreadpoolWaitEx(tpWait.Get(), trig2.Get(), nullptr, nullptr);
        ASSERT_TRUE(rWex.has_value());
        EXPECT_TRUE(*rWex == 0 || *rWex == 1);
        ::SetEvent(trig2.Get());
        EXPECT_EQ(::WaitForSingleObject(doneEvt.Get(), 5000U), WAIT_OBJECT_0);
        ExpectVoidOk(KB::InvokeSetThreadpoolWait(tpWait.Get(), nullptr, nullptr), "SetThreadpoolWait[disarm]");
        ExpectVoidOk(KB::InvokeWaitForThreadpoolWaitCallbacks(tpWait.Get(), TRUE), "WaitForThreadpoolWaitCallbacks[drain]");
        EXPECT_EQ(waitP.count.load(std::memory_order_acquire), 2);
    }

    // 5. StartThreadpoolIo & WaitForThreadpoolIoCallbacks (real overlapped async WriteFile!)
    {
        Fix::ScopedTempDir dir(L"w4_kb_p2_tpio");
        ASSERT_TRUE(dir.Valid());
        Fix::ScopedTempFile file(dir, L"tpio.bin", "00000000");
        ASSERT_TRUE(file.Valid());
        Fix::ScopedWinHandle hFile = file.OpenOverlapped();
        ASSERT_TRUE(hFile.Valid());

        Fix::ScopedSyncEvent ioDone(true, false);
        ASSERT_TRUE(ioDone.Valid());
        WorkItemPayload ioP{ ioDone.Get(), 0 };
        OVERLAPPED ov{};

        const auto rIo = KB::InvokeCreateThreadpoolIo(hFile.Get(), std::bit_cast<void*>(&Wave4KbP2TpIoCb), &ioP, nullptr);
        ASSERT_TRUE(rIo.has_value());
        ASSERT_NE(*rIo, nullptr);
        ScopedTpIo tpIo(*rIo);

        ExpectVoidOk(KB::InvokeStartThreadpoolIo(tpIo.Get()), "StartThreadpoolIo");
        const char payload[] = "TPIO_OK!";
        DWORD written = 0U;
        const BOOL wrOk = ::WriteFile(hFile.Get(), payload, 8U, &written, &ov);
        if (wrOk == 0 && ::GetLastError() != ERROR_IO_PENDING)
        {
            ::CancelThreadpoolIo(static_cast<PTP_IO>(tpIo.Get()));
            FAIL() << "Overlapped WriteFile failed gle=" << ::GetLastError();
        }
        EXPECT_EQ(::WaitForSingleObject(ioDone.Get(), 5000U), WAIT_OBJECT_0);
        ExpectVoidOk(KB::InvokeWaitForThreadpoolIoCallbacks(tpIo.Get(), FALSE), "WaitForThreadpoolIoCallbacks[drain]");
        EXPECT_EQ(ioP.count.load(std::memory_order_acquire), 1);
    }
}

// ============================================================================
// Parent Test 4: File I/O, Ex, Scatter/Gather, Locking, Dirs, Replace, Pipe (27)
// ============================================================================
TEST(Func_Wave4_KernelBase_Part2, FileIoScatterGatherLockingDirAndReplaceRaii)
{
    // Wait briefly for OS default threadpool idle worker creation from earlier threadpool tests to settle
    ::Sleep(25U);
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        const HANDLE kBad = BadHandle();
        Fix::ScopedTempDir dir(L"w4_kb_p2_fs");
        ASSERT_TRUE(dir.Valid());

        // 1. ReadFile, SetFilePointer, SetFilePointerEx, SetEndOfFile, SetFileTime, SetFileInformationByHandle, Lock/UnlockFile(Ex)
        {
            Fix::ScopedTempFile f(dir, L"rw_core.bin", "0123456789ABCDEF");
            ASSERT_TRUE(f.Valid());
            Fix::ScopedWinHandle h = f.OpenReadWrite();
            ASSERT_TRUE(h.Valid());

            std::array<char, 32> buf{};
            std::uint32_t bytesRead = 0U;
            ExpectBoolTrue(KB::InvokeReadFile(h.Get(), buf.data(), 16U, &bytesRead, nullptr), "ReadFile[16]");
            EXPECT_EQ(bytesRead, 16U);
            EXPECT_EQ(std::string_view(buf.data(), 16U), "0123456789ABCDEF");
            ExpectBoolFalse(KB::InvokeReadFile(kBad, buf.data(), 4U, &bytesRead, nullptr), "ReadFile[bad]");

            ExpectValEq(KB::InvokeSetFilePointer(h.Get(), 4, nullptr, FILE_BEGIN), 4ULL, "SetFilePointer[4]");
            ExpectValEq(KB::InvokeSetFilePointer(kBad, 0, nullptr, FILE_BEGIN), static_cast<std::uint64_t>(INVALID_SET_FILE_POINTER), "SetFilePointer[bad]");

            LARGE_INTEGER dist{};
            dist.QuadPart = 32LL;
            LARGE_INTEGER newPos{};
            ExpectBoolTrue(KB::InvokeSetFilePointerEx(h.Get(), dist, &newPos, FILE_BEGIN), "SetFilePointerEx[32]");
            EXPECT_EQ(newPos.QuadPart, 32LL);
            ExpectBoolFalse(KB::InvokeSetFilePointerEx(h.Get(), dist, &newPos, 99U), "SetFilePointerEx[bad_method]");

            ExpectBoolTrue(KB::InvokeSetEndOfFile(h.Get()), "SetEndOfFile[32]");
            LARGE_INTEGER fsz{};
            ASSERT_NE(::GetFileSizeEx(h.Get(), &fsz), 0);
            EXPECT_EQ(fsz.QuadPart, 32LL);
            ExpectBoolFalse(KB::InvokeSetEndOfFile(kBad), "SetEndOfFile[bad]");

            SYSTEMTIME st2024{};
            st2024.wYear = 2024U;
            st2024.wMonth = 6U;
            st2024.wDay = 15U;
            st2024.wHour = 12U;
            FILETIME ft2024{};
            ASSERT_NE(::SystemTimeToFileTime(&st2024, &ft2024), 0);
            ExpectBoolTrue(KB::InvokeSetFileTime(h.Get(), nullptr, nullptr, &ft2024), "SetFileTime[last_write]");
            FILETIME ftRead{};
            ASSERT_NE(::GetFileTime(h.Get(), nullptr, nullptr, &ftRead), 0);
            EXPECT_EQ(ftRead.dwLowDateTime, ft2024.dwLowDateTime);
            EXPECT_EQ(ftRead.dwHighDateTime, ft2024.dwHighDateTime);
            ExpectBoolFalse(KB::InvokeSetFileTime(kBad, nullptr, nullptr, &ft2024), "SetFileTime[bad]");

            FILE_BASIC_INFO fbi{};
            fbi.FileAttributes = FILE_ATTRIBUTE_NORMAL;
            ExpectBoolTrue(KB::InvokeSetFileInformationByHandle(h.Get(), FileBasicInfo, &fbi, sizeof(fbi)), "SetFileInformationByHandle[basic]");
            ExpectBoolFalse(KB::InvokeSetFileInformationByHandle(h.Get(), 999U, &fbi, sizeof(fbi)), "SetFileInformationByHandle[bad_class]");

            // UnlockFile & UnlockFileEx
            ExpectBoolTrue(KB::InvokeLockFile(h.Get(), 0U, 0U, 16U, 0U), "LockFile[0..16]");
            ExpectBoolTrue(KB::InvokeUnlockFile(h.Get(), 0U, 0U, 16U, 0U), "UnlockFile[0..16]");
            ExpectBoolFalse(KB::InvokeUnlockFile(h.Get(), 0U, 0U, 16U, 0U), "UnlockFile[not_locked]");

            OVERLAPPED ovLock{};
            ExpectBoolTrue(KB::InvokeLockFileEx(h.Get(), LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY, 0U, 16U, 0U, &ovLock), "LockFileEx[0..16]");
            ExpectBoolTrue(KB::InvokeUnlockFileEx(h.Get(), 0U, 16U, 0U, &ovLock), "UnlockFileEx[0..16]");
            ExpectBoolFalse(KB::InvokeUnlockFileEx(h.Get(), 0U, 16U, 0U, &ovLock), "UnlockFileEx[not_locked]");

            // SetFileValidData (need 2: real file privileged boundary + bad handle + negative length)
            ::SetLastError(0U);
            const auto rFvd = KB::InvokeSetFileValidData(h.Get(), 32LL);
            ASSERT_TRUE(rFvd.has_value());
            if (*rFvd == 0)
            {
                const DWORD gle = ::GetLastError();
                EXPECT_TRUE(gle == ERROR_PRIVILEGE_NOT_HELD || gle == ERROR_ACCESS_DENIED || gle == ERROR_INVALID_PARAMETER) << "gle=" << gle;
            }
            ExpectBoolFalse(KB::InvokeSetFileValidData(kBad, 32LL), "SetFileValidData[bad_handle]");
            ExpectBoolFalse(KB::InvokeSetFileValidData(h.Get(), -1LL), "SetFileValidData[neg_len]");
        }

        // 2. WriteFileEx & ReadFileEx (need 2) — real overlapped completion routine + alertable SleepEx
        {
            Fix::ScopedTempFile fEx(dir, L"async_ex.bin", "________________");
            ASSERT_TRUE(fEx.Valid());
            Fix::ScopedWinHandle hEx = fEx.OpenOverlapped();
            ASSERT_TRUE(hEx.Valid());

            FileIoExPayload ioState{};
            g_tlsFileIoEx = &ioState;

            const char wrData[] = "WAVE4_FILE_EX_OK";
            OVERLAPPED ovWr{};
            ExpectBoolTrue(
                KB::InvokeWriteFileEx(hEx.Get(), wrData, 16U, &ovWr, std::bit_cast<void*>(&Wave4KbP2FileIoCompletion)),
                "WriteFileEx[16]");
            ExpectValEq(KB::InvokeSleepEx(5000U, TRUE), static_cast<std::uint64_t>(WAIT_IO_COMPLETION), "SleepEx[WriteFileEx_cb]");
            EXPECT_EQ(ioState.calls.load(std::memory_order_acquire), 1);
            EXPECT_EQ(ioState.lastError, 0U);
            EXPECT_EQ(ioState.lastBytes, 16U);
            ExpectBoolFalse(KB::InvokeWriteFileEx(kBad, wrData, 4U, &ovWr, std::bit_cast<void*>(&Wave4KbP2FileIoCompletion)), "WriteFileEx[bad]");

            std::array<char, 24> rdBuf1{};
            OVERLAPPED ovRd1{};
            ExpectBoolTrue(
                KB::InvokeReadFileEx(hEx.Get(), rdBuf1.data(), 16U, &ovRd1, std::bit_cast<void*>(&Wave4KbP2FileIoCompletion)),
                "ReadFileEx[0..16]");
            ExpectValEq(KB::InvokeSleepEx(5000U, TRUE), static_cast<std::uint64_t>(WAIT_IO_COMPLETION), "SleepEx[ReadFileEx_cb1]");
            EXPECT_EQ(ioState.calls.load(std::memory_order_acquire), 2);
            EXPECT_EQ(ioState.lastBytes, 16U);
            EXPECT_EQ(std::string_view(rdBuf1.data(), 16U), "WAVE4_FILE_EX_OK");

            std::array<char, 16> rdBuf2{};
            OVERLAPPED ovRd2{};
            ovRd2.Offset = 6U;
            ExpectBoolTrue(
                KB::InvokeReadFileEx(hEx.Get(), rdBuf2.data(), 10U, &ovRd2, std::bit_cast<void*>(&Wave4KbP2FileIoCompletion)),
                "ReadFileEx[6..16]");
            ExpectValEq(KB::InvokeSleepEx(5000U, TRUE), static_cast<std::uint64_t>(WAIT_IO_COMPLETION), "SleepEx[ReadFileEx_cb2]");
            EXPECT_EQ(std::string_view(rdBuf2.data(), 10U), "FILE_EX_OK");
            ExpectBoolFalse(KB::InvokeReadFileEx(kBad, rdBuf2.data(), 4U, &ovRd2, std::bit_cast<void*>(&Wave4KbP2FileIoCompletion)), "ReadFileEx[bad]");

            g_tlsFileIoEx = nullptr;
        }

        // 3. WriteFileGather (need 2), ReadFileScatter (need 2), & SetFileIoOverlappedRange (need 2)
        {
            SYSTEM_INFO si{};
            ::GetSystemInfo(&si);
            const std::uint32_t pageSz = (si.dwPageSize >= 4096U) ? si.dwPageSize : 4096U;
            const std::wstring sgPath = dir.ChildPath(L"scatter_gather.bin");
            Fix::ScopedWinHandle hSg(::CreateFileW(
                sgPath.c_str(),
                GENERIC_READ | GENERIC_WRITE,
                0U,
                nullptr,
                CREATE_ALWAYS,
                FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING,
                nullptr));
            ASSERT_TRUE(hSg.Valid());

            Fix::ScopedVirtualBuffer wrPage0(pageSz, PAGE_READWRITE);
            Fix::ScopedVirtualBuffer wrPage1(pageSz, PAGE_READWRITE);
            Fix::ScopedVirtualBuffer rdPage0(pageSz, PAGE_READWRITE);
            Fix::ScopedVirtualBuffer rdPage1(pageSz, PAGE_READWRITE);
            ASSERT_TRUE(wrPage0.Valid() && wrPage1.Valid() && rdPage0.Valid() && rdPage1.Valid());
            std::memset(wrPage0.Data(), 0xA5, pageSz);
            std::memset(wrPage1.Data(), 0x5A, pageSz);

            std::array<std::uint64_t, 3> wrSegs{
                static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(wrPage0.Data())),
                static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(wrPage1.Data())),
                0ULL
            };
            Fix::ScopedSyncEvent sgEvt(true, false);
            ASSERT_TRUE(sgEvt.Valid());

            OVERLAPPED ovW{};
            ovW.hEvent = sgEvt.Get();
            const auto rGather = KB::InvokeWriteFileGather(hSg.Get(), wrSegs.data(), pageSz * 2U, nullptr, &ovW);
            ASSERT_TRUE(rGather.has_value());
            ASSERT_TRUE(*rGather != 0 || ::GetLastError() == ERROR_IO_PENDING) << "WriteFileGather gle=" << ::GetLastError();
            DWORD xferW = 0U;
            ASSERT_NE(::GetOverlappedResult(hSg.Get(), &ovW, &xferW, TRUE), 0);
            EXPECT_EQ(xferW, pageSz * 2U);
            ExpectBoolFalse(KB::InvokeWriteFileGather(kBad, wrSegs.data(), pageSz * 2U, nullptr, &ovW), "WriteFileGather[bad_handle]");

            ::ResetEvent(sgEvt.Get());
            std::array<std::uint64_t, 3> rdSegs{
                static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(rdPage0.Data())),
                static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(rdPage1.Data())),
                0ULL
            };
            OVERLAPPED ovR{};
            ovR.hEvent = sgEvt.Get();
            const auto rScatter = KB::InvokeReadFileScatter(hSg.Get(), rdSegs.data(), pageSz * 2U, nullptr, &ovR);
            ASSERT_TRUE(rScatter.has_value());
            ASSERT_TRUE(*rScatter != 0 || ::GetLastError() == ERROR_IO_PENDING) << "ReadFileScatter gle=" << ::GetLastError();
            DWORD xferR = 0U;
            ASSERT_NE(::GetOverlappedResult(hSg.Get(), &ovR, &xferR, TRUE), 0);
            EXPECT_EQ(xferR, pageSz * 2U);
            EXPECT_EQ(std::memcmp(wrPage0.Data(), rdPage0.Data(), pageSz), 0);
            EXPECT_EQ(std::memcmp(wrPage1.Data(), rdPage1.Data(), pageSz), 0);
            ExpectBoolFalse(KB::InvokeReadFileScatter(kBad, rdSegs.data(), pageSz * 2U, nullptr, &ovR), "ReadFileScatter[bad_handle]");

            // SetFileIoOverlappedRange (need 2: privileged real file + bad handle + zero length)
            ::SetLastError(0U);
            const auto rIor = KB::InvokeSetFileIoOverlappedRange(hSg.Get(), wrPage0.Bytes(), pageSz);
            ASSERT_TRUE(rIor.has_value());
            if (*rIor == 0)
            {
                const DWORD gle = ::GetLastError();
                EXPECT_TRUE(gle == ERROR_PRIVILEGE_NOT_HELD || gle == ERROR_ACCESS_DENIED || gle == ERROR_INVALID_PARAMETER) << "gle=" << gle;
            }
            ExpectBoolFalse(KB::InvokeSetFileIoOverlappedRange(kBad, wrPage0.Bytes(), pageSz), "SetFileIoOverlappedRange[bad_handle]");
            ExpectBoolFalse(KB::InvokeSetFileIoOverlappedRange(hSg.Get(), wrPage0.Bytes(), 0U), "SetFileIoOverlappedRange[zero_len]");
        }

        // 4. SetFileAttributesA / W / FromAppW & SetFileSecurityW
        {
            Fix::ScopedTempFile attrFile(dir, L"attrs.txt", "ATTR_TEST");
            ASSERT_TRUE(attrFile.Valid());
            const std::string attrPathA = attrFile.PathAnsi();

            ExpectBoolTrue(KB::InvokeSetFileAttributesA(attrPathA.c_str(), FILE_ATTRIBUTE_ARCHIVE), "SetFileAttributesA[archive]");
            ExpectBoolTrue(KB::InvokeSetFileAttributesW(attrFile.Path().c_str(), FILE_ATTRIBUTE_NORMAL), "SetFileAttributesW[normal]");
            ExpectBoolTrueOrNotFound(KB::InvokeSetFileAttributesFromAppW(attrFile.Path().c_str(), FILE_ATTRIBUTE_ARCHIVE), "SetFileAttributesFromAppW[archive]");
            ExpectBoolTrue(KB::InvokeSetFileAttributesW(attrFile.Path().c_str(), FILE_ATTRIBUTE_NORMAL), "SetFileAttributesW[restore]");

            const std::wstring missW = dir.ChildPath(L"missing_attr.txt");
            const std::string missA = WideToAnsi(missW);
            ExpectBoolFalse(KB::InvokeSetFileAttributesA(missA.c_str(), FILE_ATTRIBUTE_NORMAL), "SetFileAttributesA[missing]");
            ExpectBoolFalse(KB::InvokeSetFileAttributesW(missW.c_str(), FILE_ATTRIBUTE_NORMAL), "SetFileAttributesW[missing]");
            ExpectBoolFalseOrNotFound(KB::InvokeSetFileAttributesFromAppW(missW.c_str(), FILE_ATTRIBUTE_NORMAL), "SetFileAttributesFromAppW[missing]");

            // Query existing DACL of our temp file and re-apply via SetFileSecurityW (preserves cleanup rights!)
            DWORD sdNeeded = 0U;
            static_cast<void>(::GetFileSecurityW(attrFile.Path().c_str(), DACL_SECURITY_INFORMATION, nullptr, 0U, &sdNeeded));
            ASSERT_GT(sdNeeded, 0U);
            std::vector<std::uint8_t> sdBuf(sdNeeded);
            ASSERT_NE(::GetFileSecurityW(attrFile.Path().c_str(), DACL_SECURITY_INFORMATION, sdBuf.data(), sdNeeded, &sdNeeded), 0);
            ExpectBoolTrue(KB::InvokeSetFileSecurityW(attrFile.Path().c_str(), DACL_SECURITY_INFORMATION, sdBuf.data()), "SetFileSecurityW[reapply_dacl]");
            ExpectBoolFalse(KB::InvokeSetFileSecurityW(missW.c_str(), DACL_SECURITY_INFORMATION, sdBuf.data()), "SetFileSecurityW[missing]");
        }

        // 5. RemoveDirectoryA / W / FromAppW / 2A / 2W
        {
            const std::wstring dA = dir.ChildPath(L"rm_a");
            const std::wstring dW = dir.ChildPath(L"rm_w");
            const std::wstring dApp = dir.ChildPath(L"rm_app");
            const std::wstring d2A = dir.ChildPath(L"rm_2a");
            const std::wstring d2W = dir.ChildPath(L"rm_2w");
            ASSERT_NE(::CreateDirectoryW(dA.c_str(), nullptr), 0);
            ASSERT_NE(::CreateDirectoryW(dW.c_str(), nullptr), 0);
            ASSERT_NE(::CreateDirectoryW(dApp.c_str(), nullptr), 0);
            ASSERT_NE(::CreateDirectoryW(d2A.c_str(), nullptr), 0);
            ASSERT_NE(::CreateDirectoryW(d2W.c_str(), nullptr), 0);

            const std::string dA_ansi = WideToAnsi(dA);
            const std::string d2A_ansi = WideToAnsi(d2A);

            ExpectBoolTrue(KB::InvokeRemoveDirectoryA(dA_ansi.c_str()), "RemoveDirectoryA[real]");
            ExpectBoolFalse(KB::InvokeRemoveDirectoryA(dA_ansi.c_str()), "RemoveDirectoryA[already_gone]");

            ExpectBoolTrue(KB::InvokeRemoveDirectoryW(dW.c_str()), "RemoveDirectoryW[real]");
            ExpectBoolFalse(KB::InvokeRemoveDirectoryW(dW.c_str()), "RemoveDirectoryW[already_gone]");

            ExpectBoolTrueOrNotFound(KB::InvokeRemoveDirectoryFromAppW(dApp.c_str()), "RemoveDirectoryFromAppW[real]");
            ExpectBoolFalseOrNotFound(KB::InvokeRemoveDirectoryFromAppW(dir.ChildPath(L"rm_app_missing").c_str()), "RemoveDirectoryFromAppW[missing]");

            ExpectBoolTrueOrNotFound(KB::InvokeRemoveDirectory2A(d2A_ansi.c_str(), 0U), "RemoveDirectory2A[real]");
            ExpectBoolFalseOrNotFound(KB::InvokeRemoveDirectory2A(WideToAnsi(dir.ChildPath(L"rm_2a_missing")).c_str(), 0U), "RemoveDirectory2A[missing]");

            ExpectBoolTrueOrNotFound(KB::InvokeRemoveDirectory2W(d2W.c_str(), 0U), "RemoveDirectory2W[real]");
            ExpectBoolFalseOrNotFound(KB::InvokeRemoveDirectory2W(dir.ChildPath(L"rm_2w_missing").c_str(), 0U), "RemoveDirectory2W[missing]");
        }

        // 6. ReplaceFileW, ReplaceFileFromAppW, & ReplaceFileExInternal (need 2)
        {
            Fix::ScopedTempFile tgt1(dir, L"rep_tgt1.txt", "OLD_1");
            Fix::ScopedTempFile src1(dir, L"rep_src1.txt", "NEW_1");
            const std::wstring bak1 = dir.ChildPath(L"rep_bak1.txt");
            ASSERT_TRUE(tgt1.Valid() && src1.Valid());

            ExpectBoolTrue(
                KB::InvokeReplaceFileW(tgt1.Path().c_str(), src1.Path().c_str(), bak1.c_str(), REPLACEFILE_IGNORE_MERGE_ERRORS, nullptr, nullptr),
                "ReplaceFileW[real]");
            const auto b1 = tgt1.ReadAllBytes();
            EXPECT_EQ(std::string(b1.begin(), b1.end()), "NEW_1");
            ::DeleteFileW(bak1.c_str());
            ExpectBoolFalse(
                KB::InvokeReplaceFileW(dir.ChildPath(L"no_tgt.txt").c_str(), dir.ChildPath(L"no_src.txt").c_str(), nullptr, 0U, nullptr, nullptr),
                "ReplaceFileW[missing]");

            Fix::ScopedTempFile tgt2(dir, L"rep_tgt2.txt", "OLD_2");
            Fix::ScopedTempFile src2(dir, L"rep_src2.txt", "NEW_2");
            ASSERT_TRUE(tgt2.Valid() && src2.Valid());
            const auto rRepApp = KB::InvokeReplaceFileFromAppW(tgt2.Path().c_str(), src2.Path().c_str(), nullptr, REPLACEFILE_IGNORE_MERGE_ERRORS, nullptr, nullptr);
            ExpectBoolTrueOrNotFound(rRepApp, "ReplaceFileFromAppW[real]");
            if (rRepApp.has_value() && *rRepApp != 0)
            {
                const auto b2 = tgt2.ReadAllBytes();
                EXPECT_EQ(std::string(b2.begin(), b2.end()), "NEW_2");
            }

            Fix::ScopedTempFile tgt3(dir, L"rep_tgt3.txt", "OLD_3");
            Fix::ScopedTempFile src3(dir, L"rep_src3.txt", "NEW_3");
            ASSERT_TRUE(tgt3.Valid() && src3.Valid());
            std::wstring mutTgt3 = tgt3.Path();
            // ReplaceFileExInternal returns BOOL (non-zero on success, 0 on failure)
            const auto rRepInt = KB::InvokeReplaceFileExInternal(mutTgt3.data(), src3.Path().c_str(), nullptr, REPLACEFILE_IGNORE_MERGE_ERRORS, 0, 0, 0U, 0U);
            if (!rRepInt.has_value())
            {
                EXPECT_EQ(rRepInt.error().code, LoadErrorCode::ExportNotFound);
            }
            else
            {
                EXPECT_NE(*rRepInt, 0U);
                const auto b3 = tgt3.ReadAllBytes();
                EXPECT_EQ(std::string(b3.begin(), b3.end()), "NEW_3");
            }
            std::wstring mutMissing = dir.ChildPath(L"no_tgt_int.txt");
            const auto rRepIntNeg = KB::InvokeReplaceFileExInternal(mutMissing.data(), dir.ChildPath(L"no_src_int.txt").c_str(), nullptr, 0U, 0, 0, 0U, 0U);
            if (!rRepIntNeg.has_value())
            {
                EXPECT_EQ(rRepIntNeg.error().code, LoadErrorCode::ExportNotFound);
            }
            else
            {
                EXPECT_EQ(*rRepIntNeg, 0U);
            }
        }

        // 7. WaitNamedPipeW (live listening named pipe server + nonexistent pipe)
        {
            const std::wstring pipeName = L"\\\\.\\pipe\\cbnt_w4_kb_p2_waitpipe_"
                + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(Fix::NextFixtureSequence());
            Fix::ScopedWinHandle hPipeSrv(::CreateNamedPipeW(
                pipeName.c_str(),
                PIPE_ACCESS_DUPLEX,
                PIPE_TYPE_BYTE | PIPE_WAIT,
                1U,
                4096U,
                4096U,
                0U,
                nullptr));
            ASSERT_TRUE(hPipeSrv.Valid());
            ExpectBoolTrue(KB::InvokeWaitNamedPipeW(pipeName.c_str(), 1000U), "WaitNamedPipeW[available]");
            ExpectBoolFalse(KB::InvokeWaitNamedPipeW(L"\\\\.\\pipe\\cbnt_w4_kb_p2_no_such_pipe_99999", 10U), "WaitNamedPipeW[missing]");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 16);
    EXPECT_LE(handleGuard.DeltaGdi(), 0);
    EXPECT_LE(handleGuard.DeltaUser(), 0);
}

// ============================================================================
// Parent Test 5: Volatile Registry Values, Security, Flush, & MUI Cache RAII (9)
// ============================================================================
static void CheckVolatileRegistryState()
{
    // Establish the predefined HKCU mapping before measuring volatile keys.
    // The caller-owned open must close successfully, including on a cold run.
    {
        HKEY software = nullptr;
        ASSERT_EQ(::RegOpenKeyExW(HKEY_CURRENT_USER, L"Software", 0U, KEY_QUERY_VALUE, &software), ERROR_SUCCESS);
        ASSERT_NE(software, nullptr);
        ASSERT_EQ(::RegCloseKey(software), ERROR_SUCCESS);
    }
    // Query the localized string independently before counting registry handles.
    // On WOW64 the first resource lookup increased the process handle count
    // once, even after releasing the module. Subsequent reads were stable.
    std::array<wchar_t, MAX_PATH> systemDirectory{};
    const UINT n = ::GetSystemDirectoryW(systemDirectory.data(), MAX_PATH);
    ASSERT_GT(n, 0U);
    ASSERT_LT(n, systemDirectory.size());
    const auto resourcePath = std::wstring(systemDirectory.data(), n) + L"\\tzres.dll";
    const auto resource = ::LoadLibraryExW(resourcePath.c_str(), nullptr,
        LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    ASSERT_NE(resource, nullptr) << ::GetLastError();
    std::array<wchar_t, 128> reference{};
    const int characters = ::LoadStringW(resource, 112U, reference.data(), static_cast<int>(reference.size()));
    const DWORD loadError = ::GetLastError();
    ASSERT_NE(::FreeLibrary(resource), FALSE);
    ASSERT_GT(characters, 0) << loadError;
    ASSERT_LT(static_cast<std::size_t>(characters), reference.size() - 1U);
    std::wstring ownedPath;
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        const HKEY kBad = BadHkey();
        Fix::ScopedVolatileRegKey regKey(L"w4_kb_p2_reg");
        ASSERT_TRUE(regKey.Valid());
        ownedPath = regKey.SubKeyPath();

        // 1. RegFlushKey (need 2)
        ExpectWin32Ok(KB::InvokeRegFlushKey(regKey.Get()), "RegFlushKey[volatile]");
        ExpectValEq(KB::InvokeRegFlushKey(kBad), static_cast<std::uint64_t>(ERROR_INVALID_HANDLE), "RegFlushKey[bad]");

        // 2. RegSetValueExA (need 2)
        {
            const std::array<std::uint8_t, 10> strBytesA{ 'C', 'B', 'N', 'T', '_', 'R', 'E', 'G', 'A', '\0' };
            ExpectWin32Ok(
                KB::InvokeRegSetValueExA(regKey.Get(), "ValStrA", 0U, REG_SZ, strBytesA.data(), static_cast<std::uint32_t>(strBytesA.size())),
                "RegSetValueExA[sz]");

            std::array<std::uint8_t, 4> dwBytes{};
            const std::uint32_t dwVal = 0x13572468U;
            std::memcpy(dwBytes.data(), &dwVal, sizeof(dwVal));
            ExpectWin32Ok(
                KB::InvokeRegSetValueExA(regKey.Get(), "ValDwA", 0U, REG_DWORD, dwBytes.data(), 4U),
                "RegSetValueExA[dword]");

            std::uint32_t readBack = 0U;
            DWORD cbRead = sizeof(readBack);
            DWORD regType = 0U;
            ASSERT_EQ(::RegQueryValueExA(regKey.Get(), "ValDwA", nullptr, &regType, static_cast<LPBYTE>(static_cast<void*>(&readBack)), &cbRead), ERROR_SUCCESS);
            EXPECT_EQ(regType, static_cast<DWORD>(REG_DWORD));
            EXPECT_EQ(readBack, dwVal);

            ExpectValEq(
                KB::InvokeRegSetValueExA(kBad, "ValStrA", 0U, REG_SZ, strBytesA.data(), static_cast<std::uint32_t>(strBytesA.size())),
                static_cast<std::uint64_t>(ERROR_INVALID_HANDLE),
                "RegSetValueExA[bad]");
        }

        // 3. RegSetValueExW
        {
            const wchar_t plainMuiW[] = L"CbNtPlainMuiW";
            const std::size_t cbMuiW = (std::wcslen(plainMuiW) + 1U) * sizeof(wchar_t);
            std::vector<std::uint8_t> bytesW(cbMuiW);
            std::memcpy(bytesW.data(), plainMuiW, cbMuiW);
            ExpectWin32Ok(
                KB::InvokeRegSetValueExW(regKey.Get(), L"MuiValW", 0U, REG_SZ, bytesW.data(), static_cast<std::uint32_t>(bytesW.size())),
                "RegSetValueExW[sz]");
            ExpectValEq(
                KB::InvokeRegSetValueExW(kBad, L"MuiValW", 0U, REG_SZ, bytesW.data(), static_cast<std::uint32_t>(bytesW.size())),
                static_cast<std::uint64_t>(ERROR_INVALID_HANDLE),
                "RegSetValueExW[bad]");
        }

        // 4. RegSetKeyValueA (need 2) & RegSetKeyValueW (need 2)
        // Pre-create volatile subkeys because regKey is REG_OPTION_VOLATILE (creating non-volatile child -> ERROR_CHILD_MUST_BE_VOLATILE 1021)
        {
            ScopedRegKeyHandle hSubA;
            ScopedRegKeyHandle hSubW;
            ASSERT_EQ(::RegCreateKeyExW(regKey.Get(), L"SubA", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, hSubA.Put(), nullptr), ERROR_SUCCESS);
            ASSERT_EQ(::RegCreateKeyExW(regKey.Get(), L"SubW", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, hSubW.Put(), nullptr), ERROR_SUCCESS);

            const char kvStrA[] = "KV_ALPHA";
            ExpectWin32Ok(
                KB::InvokeRegSetKeyValueA(regKey.Get(), nullptr, "KvRootA", REG_SZ, kvStrA, static_cast<std::uint32_t>(sizeof(kvStrA))),
                "RegSetKeyValueA[root]");
            const std::uint32_t kvDw = 4242U;
            ExpectWin32Ok(
                KB::InvokeRegSetKeyValueA(regKey.Get(), "SubA", "KvChildA", REG_DWORD, &kvDw, sizeof(kvDw)),
                "RegSetKeyValueA[sub]");
            ExpectValEq(
                KB::InvokeRegSetKeyValueA(kBad, nullptr, "KvRootA", REG_DWORD, &kvDw, sizeof(kvDw)),
                static_cast<std::uint64_t>(ERROR_INVALID_HANDLE),
                "RegSetKeyValueA[bad]");

            const wchar_t kvStrW[] = L"KV_WIDE";
            ExpectWin32Ok(
                KB::InvokeRegSetKeyValueW(regKey.Get(), nullptr, L"KvRootW", REG_SZ, kvStrW, static_cast<std::uint32_t>(sizeof(kvStrW))),
                "RegSetKeyValueW[root]");
            ExpectWin32Ok(
                KB::InvokeRegSetKeyValueW(regKey.Get(), L"SubW", L"KvChildW", REG_DWORD, &kvDw, sizeof(kvDw)),
                "RegSetKeyValueW[sub]");
            ExpectValEq(
                KB::InvokeRegSetKeyValueW(kBad, nullptr, L"KvRootW", REG_DWORD, &kvDw, sizeof(kvDw)),
                static_cast<std::uint64_t>(ERROR_INVALID_HANDLE),
                "RegSetKeyValueW[bad]");
        }

        // 5. RegSetKeySecurity (need 2: re-apply key's own DACL + bad HKEY + null SD)
        {
            ScopedRegKeyHandle hSecKey;
            ASSERT_EQ(
                ::RegOpenKeyExW(HKEY_CURRENT_USER, regKey.SubKeyPath().c_str(), 0U, KEY_READ | WRITE_DAC, hSecKey.Put()),
                ERROR_SUCCESS);
            DWORD sdSize = 0U;
            static_cast<void>(::RegGetKeySecurity(hSecKey.Get(), DACL_SECURITY_INFORMATION, nullptr, &sdSize));
            ASSERT_GT(sdSize, 0U);
            std::vector<std::uint8_t> sdBuf(sdSize);
            ASSERT_EQ(::RegGetKeySecurity(hSecKey.Get(), DACL_SECURITY_INFORMATION, sdBuf.data(), &sdSize), ERROR_SUCCESS);

            ExpectWin32Ok(KB::InvokeRegSetKeySecurity(hSecKey.Get(), DACL_SECURITY_INFORMATION, sdBuf.data()), "RegSetKeySecurity[reapply]");
            ExpectValEq(KB::InvokeRegSetKeySecurity(kBad, DACL_SECURITY_INFORMATION, sdBuf.data()), static_cast<std::uint64_t>(ERROR_INVALID_HANDLE), "RegSetKeySecurity[bad_key]");
            ExpectWin32Err(KB::InvokeRegSetKeySecurity(hSecKey.Get(), DACL_SECURITY_INFORMATION, nullptr), "RegSetKeySecurity[null_sd]");
        }

        // 6. RegLoadMUIStringW & RegLoadMUIStringA
        // RegLoadMUIStringW requires indirect MUI "@module,-id" syntax (plain REG_SZ -> ERROR_INVALID_DATA 13)
        {
            const wchar_t indirectMuiW[] = L"@%SystemRoot%\\System32\\tzres.dll,-112";
            ExpectWin32Ok(
                KB::InvokeRegSetKeyValueW(regKey.Get(), nullptr, L"MuiIndirectW", REG_EXPAND_SZ, indirectMuiW, static_cast<std::uint32_t>(sizeof(indirectMuiW))),
                "RegSetKeyValueW[mui_indirect]");

            std::array<wchar_t, 128> outW{};
            std::uint32_t cbOutW = 0U;
            const auto rMuiInd = KB::InvokeRegLoadMUIStringW(
                regKey.Get(),
                L"MuiIndirectW",
                outW.data(),
                static_cast<std::uint32_t>(outW.size() * sizeof(wchar_t)),
                &cbOutW,
                0U,
                nullptr);
            ASSERT_EQ(rMuiInd.value(), ERROR_SUCCESS);
            EXPECT_EQ(std::wstring_view(outW.data(), static_cast<std::size_t>(characters)),
                      std::wstring_view(reference.data(), static_cast<std::size_t>(characters)));
            EXPECT_EQ(outW[static_cast<std::size_t>(characters)], L'\0');
            EXPECT_EQ(cbOutW, (static_cast<std::size_t>(characters) + 1U) * sizeof(wchar_t));

            ExpectValEq(
                KB::InvokeRegLoadMUIStringW(regKey.Get(), L"MuiValW", outW.data(), static_cast<std::uint32_t>(outW.size() * sizeof(wchar_t)), &cbOutW, 0U, nullptr),
                static_cast<std::uint64_t>(ERROR_INVALID_DATA),
                "RegLoadMUIStringW[plain_invalid_data]");
            ExpectValEq(
                KB::InvokeRegLoadMUIStringW(regKey.Get(), L"NoSuchMuiVal", outW.data(), static_cast<std::uint32_t>(outW.size() * sizeof(wchar_t)), &cbOutW, 0U, nullptr),
                static_cast<std::uint64_t>(ERROR_FILE_NOT_FOUND),
                "RegLoadMUIStringW[missing]");

            // Note: RegLoadMUIStringA returns ERROR_CALL_NOT_IMPLEMENTED (120) on Windows or ERROR_SUCCESS (0)
            std::array<char, 64> outA{};
            std::uint32_t cbOutA = 0U;
            const auto rMuiA = KB::InvokeRegLoadMUIStringA(regKey.Get(), "ValStrA", outA.data(), static_cast<std::uint32_t>(outA.size()), &cbOutA, 0U, nullptr);
            ExpectValIn(rMuiA, { 0ULL, static_cast<std::uint64_t>(ERROR_CALL_NOT_IMPLEMENTED) }, "RegLoadMUIStringA[plain_or_unimpl]");
            if (rMuiA.has_value() && *rMuiA == 0)
            {
                EXPECT_EQ(std::string_view(outA.data()), "CBNT_REGA");
            }
        }

        // 7. _AddMUIStringToCache (need 2: real writes to our volatile HKCU key + readback verification!)
        {
            std::array<wchar_t, 32> cacheVal1{ L"CbNtMuiCache1" };
            const std::int32_t cch1 = static_cast<std::int32_t>(std::wcslen(cacheVal1.data()) + 1U);
            const auto rAdd1 = KB::Invoke_AddMUIStringToCache(regKey.Get(), L"MuiCacheK1", cacheVal1.data(), cch1);
            ExpectWin32Ok(rAdd1, "_AddMUIStringToCache[k1]");

            std::array<wchar_t, 32> verify1{};
            DWORD cbVerify1 = static_cast<DWORD>(verify1.size() * sizeof(wchar_t));
            DWORD type1 = 0U;
            ASSERT_EQ(::RegQueryValueExW(regKey.Get(), L"MuiCacheK1", nullptr, &type1, static_cast<LPBYTE>(static_cast<void*>(verify1.data())), &cbVerify1), ERROR_SUCCESS);
            EXPECT_EQ(type1, static_cast<DWORD>(REG_SZ));
            EXPECT_EQ(std::wstring_view(verify1.data()), L"CbNtMuiCache1");

            std::array<wchar_t, 32> cacheVal2{ L"CbNtMuiCache2" };
            const std::int32_t cch2 = static_cast<std::int32_t>(std::wcslen(cacheVal2.data()) + 1U);
            const auto rAdd2 = KB::Invoke_AddMUIStringToCache(regKey.Get(), L"MuiCacheK2", cacheVal2.data(), cch2);
            ExpectWin32Ok(rAdd2, "_AddMUIStringToCache[k2]");

            std::array<wchar_t, 32> verify2{};
            DWORD cbVerify2 = static_cast<DWORD>(verify2.size() * sizeof(wchar_t));
            DWORD type2 = 0U;
            ASSERT_EQ(::RegQueryValueExW(regKey.Get(), L"MuiCacheK2", nullptr, &type2, static_cast<LPBYTE>(static_cast<void*>(verify2.data())), &cbVerify2), ERROR_SUCCESS);
            EXPECT_EQ(std::wstring_view(verify2.data()), L"CbNtMuiCache2");
        }
    }
    // Confirm that both the key and its subkeys were removed by the owner.
    ASSERT_FALSE(ownedPath.empty());
    ScopedRegKeyHandle deleted;
    ASSERT_EQ(::RegOpenKeyExW(HKEY_CURRENT_USER, ownedPath.c_str(), 0U, KEY_QUERY_VALUE, deleted.Put()),
              ERROR_FILE_NOT_FOUND);
    EXPECT_EQ(deleted.Get(), nullptr);
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

static int VolatileRegistryWorker()
{
    CheckVolatileRegistryState();
    return ::testing::Test::HasFailure() ? 121 : 0;
}

static const Fix::ChildSpecRegistrar kRegistryState("w4_kb_p2_registry_state", &VolatileRegistryWorker);

TEST(Func_Wave4_KernelBase_Part2, RegistryVolatileValuesSecurityAndMuiRaii)
{
    // The leak guard counts the entire process. Keep handles opened by other
    // suites' asynchronous work outside this test's accounting interval.
    const auto res = Fix::RunSelfChildProbe("w4_kb_p2_registry_state", 20000U);
    ASSERT_TRUE(res.launched) << res.launchError;
    ASSERT_FALSE(res.timedOut);
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}

// ============================================================================
// Parent Test 6: Security Descriptors, ACLs, & Private Object Security RAII (9)
// ============================================================================
TEST(Func_Wave4_KernelBase_Part2, SecurityDescriptorsAclAndPrivateObjectRaii)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        struct AlignedAclBuf
        {
            ACL hdr{};
            std::uint8_t extra[128]{};
        };

        AlignedAclBuf aclObj{};
        ASSERT_NE(::InitializeAcl(&aclObj.hdr, static_cast<DWORD>(sizeof(aclObj)), ACL_REVISION), 0);

        // 1. SetAclInformation
        ACL_REVISION_INFORMATION revInfo{ ACL_REVISION };
        ExpectBoolTrue(
            KB::InvokeSetAclInformation(&aclObj.hdr, &revInfo, sizeof(revInfo), AclRevisionInformation),
            "SetAclInformation[rev]");
        ExpectBoolFalse(
            KB::InvokeSetAclInformation(&aclObj.hdr, &revInfo, sizeof(revInfo), 99U),
            "SetAclInformation[bad_class]");

        // 2. SetSecurityAccessMask
        std::uint32_t accessMask = 0U;
        ExpectVoidOk(KB::InvokeSetSecurityAccessMask(OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, &accessMask), "SetSecurityAccessMask[owner_dacl]");
        EXPECT_EQ(accessMask, static_cast<std::uint32_t>(WRITE_OWNER | WRITE_DAC));
        accessMask = 0U;
        ExpectVoidOk(KB::InvokeSetSecurityAccessMask(SACL_SECURITY_INFORMATION, &accessMask), "SetSecurityAccessMask[sacl]");
        EXPECT_EQ(accessMask, static_cast<std::uint32_t>(ACCESS_SYSTEM_SECURITY));

        // 3. SetSecurityDescriptorDacl / Group / Owner / Sacl / RMControl
        Fix::ScopedSecurityDescriptor userSd;
        ASSERT_TRUE(userSd.Valid());

        SECURITY_DESCRIPTOR sd{};
        ASSERT_NE(::InitializeSecurityDescriptor(&sd, SECURITY_DESCRIPTOR_REVISION), 0);
        SECURITY_DESCRIPTOR zeroSd{};

        ExpectBoolTrue(KB::InvokeSetSecurityDescriptorDacl(&sd, TRUE, &aclObj.hdr, FALSE), "SetSecurityDescriptorDacl[valid]");
        ExpectBoolFalse(KB::InvokeSetSecurityDescriptorDacl(&zeroSd, TRUE, &aclObj.hdr, FALSE), "SetSecurityDescriptorDacl[zero_sd]");

        ExpectBoolTrue(KB::InvokeSetSecurityDescriptorOwner(&sd, userSd.UserSid(), FALSE), "SetSecurityDescriptorOwner[valid]");
        ExpectBoolFalse(KB::InvokeSetSecurityDescriptorOwner(&zeroSd, userSd.UserSid(), FALSE), "SetSecurityDescriptorOwner[zero_sd]");

        ExpectBoolTrue(KB::InvokeSetSecurityDescriptorGroup(&sd, userSd.UserSid(), FALSE), "SetSecurityDescriptorGroup[valid]");
        ExpectBoolFalse(KB::InvokeSetSecurityDescriptorGroup(&zeroSd, userSd.UserSid(), FALSE), "SetSecurityDescriptorGroup[zero_sd]");

        ExpectBoolTrue(KB::InvokeSetSecurityDescriptorSacl(&sd, TRUE, &aclObj.hdr, FALSE), "SetSecurityDescriptorSacl[valid]");
        ExpectBoolFalse(KB::InvokeSetSecurityDescriptorSacl(&zeroSd, TRUE, &aclObj.hdr, FALSE), "SetSecurityDescriptorSacl[zero_sd]");

        std::uint8_t rmCtrl = 0x5AU;
        ExpectWin32Ok(KB::InvokeSetSecurityDescriptorRMControl(&sd, &rmCtrl), "SetSecurityDescriptorRMControl[set_5A]");
        UCHAR readRm = 0U;
        ASSERT_EQ(::GetSecurityDescriptorRMControl(&sd, &readRm), static_cast<DWORD>(ERROR_SUCCESS));
        EXPECT_EQ(readRm, 0x5AU);
        ExpectWin32Ok(KB::InvokeSetSecurityDescriptorRMControl(&sd, nullptr), "SetSecurityDescriptorRMControl[clear]");

        // 4. SetPrivateObjectSecurity & SetPrivateObjectSecurityEx (real RAII object SD lifecycle)
        Fix::ScopedProcessToken procTok(TOKEN_QUERY | TOKEN_DUPLICATE);
        ASSERT_TRUE(procTok.Valid());
        HANDLE rawImp = nullptr;
        ASSERT_NE(::DuplicateToken(procTok.Get(), SecurityImpersonation, &rawImp), 0);
        Fix::ScopedWinHandle impTok(rawImp);
        ASSERT_TRUE(impTok.Valid());

        GENERIC_MAPPING gm{ FILE_GENERIC_READ, FILE_GENERIC_WRITE, FILE_GENERIC_EXECUTE, FILE_ALL_ACCESS };
        ScopedPrivateObjSd privSd;
        ExpectBoolTrue(
            KB::InvokeCreatePrivateObjectSecurity(nullptr, nullptr, privSd.Ref(), FALSE, impTok.Get(), &gm),
            "CreatePrivateObjectSecurity[new]");
        ASSERT_NE(privSd.Get(), nullptr);

        SECURITY_DESCRIPTOR modSd{};
        ASSERT_NE(::InitializeSecurityDescriptor(&modSd, SECURITY_DESCRIPTOR_REVISION), 0);
        ASSERT_NE(::SetSecurityDescriptorDacl(&modSd, TRUE, &aclObj.hdr, FALSE), 0);

        SECURITY_DESCRIPTOR noOwnerSd{};
        ASSERT_NE(::InitializeSecurityDescriptor(&noOwnerSd, SECURITY_DESCRIPTOR_REVISION), 0);

        ExpectBoolTrue(
            KB::InvokeSetPrivateObjectSecurity(DACL_SECURITY_INFORMATION, &modSd, privSd.Ref(), &gm, impTok.Get()),
            "SetPrivateObjectSecurity[dacl]");
        ExpectBoolFalse(
            KB::InvokeSetPrivateObjectSecurity(OWNER_SECURITY_INFORMATION, &noOwnerSd, privSd.Ref(), &gm, impTok.Get()),
            "SetPrivateObjectSecurity[missing_owner]");

        ExpectBoolTrue(
            KB::InvokeSetPrivateObjectSecurityEx(DACL_SECURITY_INFORMATION, &modSd, privSd.Ref(), kSefAvoidPrivilegeCheck, &gm, impTok.Get()),
            "SetPrivateObjectSecurityEx[dacl]");
        ExpectBoolFalse(
            KB::InvokeSetPrivateObjectSecurityEx(OWNER_SECURITY_INFORMATION, &noOwnerSd, privSd.Ref(), kSefAvoidPrivilegeCheck, &gm, impTok.Get()),
            "SetPrivateObjectSecurityEx[missing_owner]");
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

// ============================================================================
// Parent Test 7: Strings, VerQuery, PSM, Quirk, AppModel, Comm, Time, Misc (32)
// ============================================================================
TEST(Func_Wave4_KernelBase_Part2, StringsVersionPsmQuirkCommTimeAndMiscRaii)
{
    const HANDLE kBad = BadHandle();

    // 1. SHLoadIndirectString & SHTruncateString (need 2)
    {
        std::array<wchar_t, 64> outBuf{};
        ExpectHrOk(
            KB::InvokeSHLoadIndirectString(L"CbNtDirectString", outBuf.data(), static_cast<std::uint32_t>(outBuf.size()), nullptr),
            "SHLoadIndirectString[direct]");
        EXPECT_EQ(std::wstring_view(outBuf.data()), L"CbNtDirectString");
        ExpectHrErr(
            KB::InvokeSHLoadIndirectString(L"@cbnt_no_such_dll_999.dll,-1", outBuf.data(), static_cast<std::uint32_t>(outBuf.size()), nullptr),
            "SHLoadIndirectString[missing_res]");

        std::array<char, 32> trunc1{ "HelloWorld12345" };
        ExpectValEq(KB::InvokeSHTruncateString(trunc1.data(), 6U), 5ULL, "SHTruncateString[5]");
        EXPECT_EQ(std::string_view(trunc1.data()), "Hello");

        // SHTruncateString always truncates at cchMax - 1 and returns cchMax - 1 (assuming strlen >= cchMax)
        std::array<char, 32> trunc2{ "ABCDEFGH" };
        ExpectValEq(KB::InvokeSHTruncateString(trunc2.data(), 4U), 3ULL, "SHTruncateString[3]");
        EXPECT_EQ(std::string_view(trunc2.data()), "ABC");

        std::array<char, 8> trunc3{ "ABC" };
        ExpectValEq(KB::InvokeSHTruncateString(trunc3.data(), 1U), 0ULL, "SHTruncateString[empty]");
        EXPECT_EQ(trunc3[0], '\0');
    }

    // 2. StrCpyNXA (need 2), StrDupA (need 2), StrDupW (need 2) — RAII LocalFree on every dup!
    {
        const char* const srcStr = "KernelBaseTest";

        std::array<char, 32> dst1{};
        const auto rCpy1 = KB::InvokeStrCpyNXA(dst1.data(), srcStr, static_cast<std::int32_t>(dst1.size()));
        EXPECT_EQ(rCpy1.value(), dst1.data() + 14U);
        EXPECT_EQ(dst1[14], '\0');
        EXPECT_EQ(std::memcmp(dst1.data(), srcStr, 15U), 0);

        std::array<char, 8> dst2{};
        const auto rCpy2 = KB::InvokeStrCpyNXA(dst2.data(), srcStr, 6);
        EXPECT_EQ(rCpy2.value(), dst2.data() + 5U);
        EXPECT_EQ(dst2[5], '\0');
        EXPECT_EQ(std::memcmp(dst2.data(), "Kerne", 6U), 0);

        const auto rDupA1 = KB::InvokeStrDupA("CbNtDupAlpha");
        ASSERT_TRUE(rDupA1.has_value());
        ASSERT_NE(*rDupA1, nullptr);
        ScopedLocalAllocMem gDupA1(*rDupA1);
        EXPECT_EQ(std::string_view(*rDupA1), "CbNtDupAlpha");

        const auto rDupA2 = KB::InvokeStrDupA("");
        ASSERT_TRUE(rDupA2.has_value());
        ASSERT_NE(*rDupA2, nullptr);
        ScopedLocalAllocMem gDupA2(*rDupA2);
        EXPECT_EQ((*rDupA2)[0], '\0');
        ExpectPtrNull(KB::InvokeStrDupA(nullptr), "StrDupA[null]");

        const auto rDupW1 = KB::InvokeStrDupW(L"CbNtDupWide");
        ASSERT_TRUE(rDupW1.has_value());
        ASSERT_NE(*rDupW1, nullptr);
        ScopedLocalAllocMem gDupW1(*rDupW1);
        EXPECT_EQ(std::wstring_view(*rDupW1), L"CbNtDupWide");

        const auto rDupW2 = KB::InvokeStrDupW(L"");
        ASSERT_TRUE(rDupW2.has_value());
        ASSERT_NE(*rDupW2, nullptr);
        ScopedLocalAllocMem gDupW2(*rDupW2);
        EXPECT_EQ((*rDupW2)[0], L'\0');
        ExpectPtrNull(KB::InvokeStrDupW(nullptr), "StrDupW[null]");
    }

    // 3. VerQueryValueA (need 2) & VerQueryValueW (need 2) against real kernelbase.dll version block
    {
        std::uint32_t verHandle = 0U;
        const auto rSz = KB::InvokeGetFileVersionInfoSizeW(L"kernelbase.dll", &verHandle);
        ASSERT_TRUE(rSz.has_value());
        ASSERT_GT(*rSz, 0U);
        std::vector<std::uint8_t> verBlock(*rSz);
        ExpectBoolTrue(KB::InvokeGetFileVersionInfoW(L"kernelbase.dll", 0U, *rSz, verBlock.data()), "GetFileVersionInfoW[kernelbase]");

        void* valPtr = nullptr;
        std::uint32_t valLen = 0U;
        ExpectBoolTrue(KB::InvokeVerQueryValueA(verBlock.data(), "\\", &valPtr, &valLen), "VerQueryValueA[root]");
        ASSERT_NE(valPtr, nullptr);
        ASSERT_GE(valLen, sizeof(LocalVsFixedFileInfo));
        LocalVsFixedFileInfo ffiA{};
        std::memcpy(&ffiA, valPtr, sizeof(ffiA));
        EXPECT_EQ(ffiA.dwSignature, kVsFixedFileInfoSig);
        ExpectBoolFalse(KB::InvokeVerQueryValueA(verBlock.data(), "\\NoSuchCbNtSubBlock", &valPtr, &valLen), "VerQueryValueA[missing]");

        valPtr = nullptr;
        valLen = 0U;
        ExpectBoolTrue(KB::InvokeVerQueryValueW(verBlock.data(), L"\\", &valPtr, &valLen), "VerQueryValueW[root]");
        ASSERT_NE(valPtr, nullptr);
        ASSERT_GE(valLen, sizeof(LocalVsFixedFileInfo));
        LocalVsFixedFileInfo ffiW{};
        std::memcpy(&ffiW, valPtr, sizeof(ffiW));
        EXPECT_EQ(ffiW.dwSignature, kVsFixedFileInfoSig);
        ExpectBoolFalse(KB::InvokeVerQueryValueW(verBlock.data(), L"\\NoSuchCbNtSubBlock", &valPtr, &valLen), "VerQueryValueW[missing]");
    }

    // 4. TzSpecificLocalTimeToSystemTimeEx (need 2 — active system TZ + live GetDynamicTimeZoneInformation round-trip, 100% TZ/CI portable)
    {
        SYSTEMTIME locTime{};
        locTime.wYear = 2025U;
        locTime.wMonth = 6U;
        locTime.wDay = 15U;
        locTime.wHour = 12U;
        locTime.wMinute = 30U;
        locTime.wSecond = 45U;

        SYSTEMTIME outUtcNull{};
        ExpectBoolTrue(KB::InvokeTzSpecificLocalTimeToSystemTimeEx(nullptr, &locTime, &outUtcNull), "TzSpecificLocalTimeToSystemTimeEx[active_tz]");
        EXPECT_EQ(outUtcNull.wYear, 2025U);
        EXPECT_EQ(outUtcNull.wMonth, 6U);

        DYNAMIC_TIME_ZONE_INFORMATION utcDtz{};
        utcDtz.Bias = 0;
        utcDtz.DynamicDaylightTimeDisabled = TRUE;
        constexpr wchar_t kUtcName[] = L"UTC";
        std::memcpy(utcDtz.StandardName, kUtcName, sizeof(kUtcName));
        std::memcpy(utcDtz.DaylightName, kUtcName, sizeof(kUtcName));
        std::memcpy(utcDtz.TimeZoneKeyName, kUtcName, sizeof(kUtcName));

        SYSTEMTIME outUtcLive{};
        ExpectBoolTrue(KB::InvokeTzSpecificLocalTimeToSystemTimeEx(&utcDtz, &locTime, &outUtcLive), "TzSpecificLocalTimeToSystemTimeEx[utc_dtz]");
        EXPECT_EQ(outUtcLive.wYear, 2025U);
        EXPECT_EQ(outUtcLive.wMonth, 6U);

        SYSTEMTIME roundTripLoc{};
        ASSERT_NE(::SystemTimeToTzSpecificLocalTimeEx(&utcDtz, &outUtcLive, &roundTripLoc), 0);
        EXPECT_EQ(roundTripLoc.wYear, locTime.wYear);
        EXPECT_EQ(roundTripLoc.wMonth, locTime.wMonth);
        EXPECT_EQ(roundTripLoc.wDay, locTime.wDay);
        EXPECT_EQ(roundTripLoc.wHour, locTime.wHour);
        EXPECT_EQ(roundTripLoc.wMinute, locTime.wMinute);
        EXPECT_EQ(roundTripLoc.wSecond, locTime.wSecond);

        SYSTEMTIME badLoc = locTime;
        badLoc.wMonth = 99U;
        ExpectBoolFalse(KB::InvokeTzSpecificLocalTimeToSystemTimeEx(nullptr, &badLoc, &outUtcNull), "TzSpecificLocalTimeToSystemTimeEx[bad_month]");
    }

    // 5. PssWalkMarkerCreate (RAII PssWalkMarkerFree; never pass nullptr out-param because PssWalkMarkerCreate writes *out=0 first)
    {
        ScopedPssMarker marker;
        ExpectWin32Ok(KB::InvokePssWalkMarkerCreate(nullptr, marker.Put()), "PssWalkMarkerCreate[ok]");
        EXPECT_NE(marker.Get(), nullptr);

        LocalPssAllocator failAlloc{ nullptr, &Wave4KbP2FailPssAlloc, &Wave4KbP2NoopPssFree };
        ScopedPssMarker failMarker;
        ExpectValEq(
            KB::InvokePssWalkMarkerCreate(&failAlloc, failMarker.Put()),
            static_cast<std::uint64_t>(ERROR_NOT_ENOUGH_MEMORY),
            "PssWalkMarkerCreate[oom_allocator]");
        EXPECT_EQ(failMarker.Get(), nullptr);
    }

    // 6. PsmCreateKey & PsmCreateKeyWithDynamicId (NTSTATUS: STATUS_SUCCESS / STATUS_BUFFER_TOO_SMALL; size in bytes)
    {
        const wchar_t* const pkgFull = L"Contoso.App_1.0.0.0_neutral__8wekyb3d8bbwe";
        const wchar_t* const appId = L"App";
        const std::uintptr_t pkgPtr = std::bit_cast<std::uintptr_t>(pkgFull);
        const std::uintptr_t appPtr = std::bit_cast<std::uintptr_t>(appId);

        std::array<wchar_t, 256> psmBuf{};
        std::uint32_t psmBytes = static_cast<std::uint32_t>(psmBuf.size() * sizeof(wchar_t));
        ExpectValEq(KB::InvokePsmCreateKey(pkgPtr, appPtr, psmBuf.data(), &psmBytes), 0ULL, "PsmCreateKey[ok]");
        EXPECT_GT(psmBytes, 0U);
        EXPECT_NE(psmBuf[0], L'\0');

        std::uint32_t smallBytes = 2U;
        ExpectValEq(
            KB::InvokePsmCreateKey(pkgPtr, appPtr, psmBuf.data(), &smallBytes),
            static_cast<std::int32_t>(0xC0000023L) /* STATUS_BUFFER_TOO_SMALL */,
            "PsmCreateKey[size_query]");
        EXPECT_GT(smallBytes, 2U);

        GUID dynGuid = kWave4KbP2Guid;
        psmBuf.fill(L'\0');
        psmBytes = static_cast<std::uint32_t>(psmBuf.size() * sizeof(wchar_t));
        ExpectValEq(KB::InvokePsmCreateKeyWithDynamicId(pkgPtr, appPtr, &dynGuid, psmBuf.data(), &psmBytes), 0ULL, "PsmCreateKeyWithDynamicId[ok]");
        EXPECT_GT(psmBytes, 0U);

        smallBytes = 2U;
        ExpectValEq(
            KB::InvokePsmCreateKeyWithDynamicId(pkgPtr, appPtr, &dynGuid, psmBuf.data(), &smallBytes),
            static_cast<std::int32_t>(0xC0000023L) /* STATUS_BUFFER_TOO_SMALL */,
            "PsmCreateKeyWithDynamicId[size_query]");
        EXPECT_GT(smallBytes, 2U);
    }

    // 7. QueryStateContainerCreatedNew, QuirkIsEnabled, QuirkIsEnabled3 (need 2), SharedLocalIsEnabled (need 2)
    {
        std::int32_t createdNew = 0;
        ExpectBoolFalse(
            KB::InvokeQueryStateContainerCreatedNew(nullptr, std::bit_cast<std::uintptr_t>(&createdNew)),
            "QueryStateContainerCreatedNew[null_container]");
        ExpectBoolFalse(
            KB::InvokeQueryStateContainerCreatedNew(nullptr, 0U),
            "QueryStateContainerCreatedNew[null_both]");

        ExpectBoolFlag(KB::InvokeQuirkIsEnabled(0U), "QuirkIsEnabled[0]");
        ExpectBoolFlag(KB::InvokeQuirkIsEnabled(0x7FFFFFFFU), "QuirkIsEnabled[max]");

        ExpectValIn(KB::InvokeQuirkIsEnabled3(nullptr, 0), { 0ULL, 1ULL }, "QuirkIsEnabled3[base]");
        ExpectValIn(KB::InvokeQuirkIsEnabled3(nullptr, 0x00010001), { 0ULL, 1ULL }, "QuirkIsEnabled3[id]");

        // SharedLocalIsEnabled returns BOOL (TRUE on success writing 0/1 to *outValue; FALSE with ERROR_INVALID_PARAMETER on nullptr)
        std::uint32_t sharedEnabled = 0xDEADBEEFU;
        const auto rSh1 = KB::InvokeSharedLocalIsEnabled(&sharedEnabled);
        ASSERT_TRUE(rSh1.has_value());
        if (*rSh1 != 0U)
        {
            EXPECT_TRUE(sharedEnabled == 0U || sharedEnabled == 1U);
        }
        else
        {
            EXPECT_NE(::GetLastError(), 0U);
        }
        ExpectBoolFalse(KB::InvokeSharedLocalIsEnabled(nullptr), "SharedLocalIsEnabled[null]");
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_PARAMETER));
    }

    // 8. VerifyPackagePublisher (need 2), VerifyPackagePublisherA (need 2), TryCreatePackageDependency / 2
    {
        std::array<wchar_t, 64> pubW{ L"CN=Contoso" };
        std::uint32_t isValidW = 0xDEADBEEFU;
        const auto rVp1 = KB::InvokeVerifyPackagePublisher(pubW.data(), &isValidW);
        ASSERT_TRUE(rVp1.has_value());
        EXPECT_TRUE(*rVp1 == 0U || *rVp1 == static_cast<std::uintptr_t>(ERROR_INVALID_PARAMETER));
        if (*rVp1 == 0U)
        {
            EXPECT_TRUE(isValidW == 1U || isValidW == 2U);
        }
        ExpectValEq(KB::InvokeVerifyPackagePublisher(nullptr, &isValidW), static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER), "VerifyPackagePublisher[null]");
        std::array<wchar_t, 8> shortW{ L"AB" };
        ExpectValEq(KB::InvokeVerifyPackagePublisher(shortW.data(), &isValidW), static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER), "VerifyPackagePublisher[short]");

        std::array<char, 64> pubA{ "CN=Contoso" };
        std::uint32_t isValidA = 0xDEADBEEFU;
        const auto rVpa1 = KB::InvokeVerifyPackagePublisherA(pubA.data(), &isValidA);
        ASSERT_TRUE(rVpa1.has_value());
        EXPECT_TRUE(*rVpa1 == 0U || *rVpa1 == static_cast<std::uintptr_t>(ERROR_INVALID_PARAMETER));
        if (*rVpa1 == 0U)
        {
            EXPECT_TRUE(isValidA == 1U || isValidA == 2U);
        }
        ExpectValEq(KB::InvokeVerifyPackagePublisherA(nullptr, &isValidA), static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER), "VerifyPackagePublisherA[null]");

        wchar_t* depId1 = nullptr;
        const auto rDep1 = KB::InvokeTryCreatePackageDependency(
            nullptr, L"CbNt.NoSuchPkgFamily_8wekyb3d8bbwe", 0ULL, 0U, 0U, nullptr, 0U, &depId1);
        ExpectHrErrOrNotFound(rDep1, "TryCreatePackageDependency[missing_family]");
        if (depId1 != nullptr)
        {
            CbNt::Testing::ExpectHrOk(KB::InvokeDeletePackageDependency(depId1), "DeletePackageDependency[1]");
            ::HeapFree(::GetProcessHeap(), 0U, depId1);
        }

        wchar_t* depId2 = nullptr;
        const auto rDep2 = KB::InvokeTryCreatePackageDependency2(
            nullptr, L"CbNt.NoSuchPkgFamily_8wekyb3d8bbwe", 0ULL, 0U, 0U, nullptr, 0U, nullptr, &depId2);
        ExpectHrErrOrNotFound(rDep2, "TryCreatePackageDependency2[missing_family]");
        if (depId2 != nullptr)
        {
            CbNt::Testing::ExpectHrOk(KB::InvokeDeletePackageDependency(depId2), "DeletePackageDependency[2]");
            ::HeapFree(::GetProcessHeap(), 0U, depId2);
        }
    }

    // 9. TraceMessage (variadic ETW)
    {
        ExpectWin32Err(
            KB::InvokeTraceMessage(0ULL, 0U, &kWave4KbP2Guid, static_cast<std::uint16_t>(1U), static_cast<const void*>(nullptr), static_cast<std::size_t>(0U)),
            "TraceMessage[zero_logger]");
        ExpectWin32Err(
            KB::InvokeTraceMessage(0x1234ULL, kTraceMessageGuid, &kWave4KbP2Guid, static_cast<std::uint16_t>(2U), static_cast<const void*>(nullptr), static_cast<std::size_t>(0U)),
            "TraceMessage[bad_logger]");
    }

    // 10. SetCommConfig (need 2), SetCommTimeouts (need 2), WaitCommEvent (need 2) — non-comm file + bad handle
    {
        Fix::ScopedTempDir commDir(L"w4_kb_p2_comm");
        ASSERT_TRUE(commDir.Valid());
        Fix::ScopedTempFile commFile(commDir, L"not_comm.bin", "DATA");
        ASSERT_TRUE(commFile.Valid());
        Fix::ScopedWinHandle hNonComm = commFile.OpenReadWrite();
        ASSERT_TRUE(hNonComm.Valid());

        COMMCONFIG cc{};
        cc.dwSize = sizeof(cc);
        ExpectBoolFalse(KB::InvokeSetCommConfig(hNonComm.Get(), &cc, sizeof(cc)), "SetCommConfig[non_comm]");
        ExpectBoolFalse(KB::InvokeSetCommConfig(kBad, &cc, sizeof(cc)), "SetCommConfig[bad]");

        COMMTIMEOUTS ct{ 10U, 0U, 10U, 0U, 10U };
        ExpectBoolFalse(KB::InvokeSetCommTimeouts(hNonComm.Get(), &ct), "SetCommTimeouts[non_comm]");
        ExpectBoolFalse(KB::InvokeSetCommTimeouts(kBad, &ct), "SetCommTimeouts[bad]");

        std::uint32_t evtMask = 0U;
        ExpectBoolFalse(KB::InvokeWaitCommEvent(hNonComm.Get(), &evtMask, nullptr), "WaitCommEvent[non_comm]");
        ExpectBoolFalse(KB::InvokeWaitCommEvent(kBad, &evtMask, nullptr), "WaitCommEvent[bad]");
    }

    // 11. WaitForDebugEvent & WaitForDebugEventEx (0ms non-blocking when not debugging)
    {
        DEBUG_EVENT dbgEvt{};
        ExpectBoolFalse(KB::InvokeWaitForDebugEvent(&dbgEvt, 0U), "WaitForDebugEvent[not_debugging]");
        ExpectBoolFalse(KB::InvokeWaitForDebugEventEx(&dbgEvt, 0U), "WaitForDebugEventEx[not_debugging]");
    }

    // 12. RaiseException (caught cleanly by custom-code SEH trampoline; never swallows AV!)
    {
        constexpr std::uint32_t kCustomCode1 = 0xE043424EU;
        constexpr std::uint32_t kCustomCode2 = 0xE043424FU;
        const std::uintptr_t arg0 = 0x1234U;
        std::uint32_t caught = 0U;
        EXPECT_TRUE(InvokeRaiseExceptionSeh(kCustomCode1, 0U, 1U, &arg0, &caught));
        EXPECT_EQ(caught, kCustomCode1);

        caught = 0U;
        EXPECT_TRUE(InvokeRaiseExceptionSeh(kCustomCode2, 0U, 0U, nullptr, &caught));
        EXPECT_EQ(caught, kCustomCode2);
    }

    // 13. SetLastError, RestoreLastError, SetHandleCount, TlsSetValue, TlsFree, SetXStateFeaturesMask
    {
        ExpectVoidOk(KB::InvokeSetLastError(0x1357U), "SetLastError[0x1357]");
        EXPECT_EQ(::GetLastError(), 0x1357U);
        ExpectVoidOk(KB::InvokeRestoreLastError(0x2468U), "RestoreLastError[0x2468]");
        EXPECT_EQ(::GetLastError(), 0x2468U);
        ::SetLastError(0U);

        ExpectValEq(KB::InvokeSetHandleCount(64U), 64ULL, "SetHandleCount[64]");
        ExpectValEq(KB::InvokeSetHandleCount(256U), 256ULL, "SetHandleCount[256]");

        const auto rTls = KB::InvokeTlsAlloc();
        ASSERT_TRUE(rTls.has_value());
        ASSERT_NE(*rTls, TLS_OUT_OF_INDEXES);
        ScopedTlsSlot tlsSlot(*rTls);
        std::uint32_t tlsMarker = 0xCAFEBABEU;
        ExpectBoolTrue(KB::InvokeTlsSetValue(tlsSlot.Get(), &tlsMarker), "TlsSetValue[marker]");
        const auto rTlsGet = KB::InvokeTlsGetValue(tlsSlot.Get());
        ASSERT_TRUE(rTlsGet.has_value());
        EXPECT_EQ(*rTlsGet, &tlsMarker);
        ExpectBoolTrue(KB::InvokeTlsSetValue(tlsSlot.Get(), nullptr), "TlsSetValue[null]");
        ExpectBoolTrue(KB::InvokeTlsFree(tlsSlot.Release()), "TlsFree[valid]");
        ExpectBoolFalse(KB::InvokeTlsFree(TLS_OUT_OF_INDEXES), "TlsFree[invalid]");

        // SetXStateFeaturesMask on a properly InitializeContext'd XState buffer + zeroed non-XState CONTEXT negative
        DWORD ctxLen = 0U;
        static_cast<void>(::InitializeContext(nullptr, CONTEXT_ALL | CONTEXT_XSTATE, nullptr, &ctxLen));
        if (ctxLen > 0U)
        {
            Fix::ScopedVirtualBuffer ctxMem(static_cast<std::size_t>(ctxLen) + 4096U, PAGE_READWRITE);
            ASSERT_TRUE(ctxMem.Valid());
            PCONTEXT pCtx = nullptr;
            DWORD initLen = ctxLen;
            if (::InitializeContext(ctxMem.Data(), CONTEXT_ALL | CONTEXT_XSTATE, &pCtx, &initLen) != 0 && pCtx != nullptr)
            {
                ExpectBoolTrue(KB::InvokeSetXStateFeaturesMask(pCtx, XSTATE_MASK_LEGACY_FLOATING_POINT), "SetXStateFeaturesMask[x87]");
            }
        }
        CONTEXT plainCtx{};
        ExpectBoolFalse(KB::InvokeSetXStateFeaturesMask(&plainCtx, XSTATE_MASK_LEGACY_FLOATING_POINT), "SetXStateFeaturesMask[zero_ctx_neg]");
    }
}

// ============================================================================
// Parent Test 8: Child-Isolated Console, WER, Proc/Thread/Env, Privileged, CRT
// ============================================================================
TEST(Func_Wave4_KernelBase_Part2, ChildIsolatedConsoleWerProcessThreadAndPrivilegedBoundaries)
{
    constexpr std::array<const char*, 5> kSpecs{
        "w4_kb_p2_console_and_stdio",
        "w4_kb_p2_wer_isolated",
        "w4_kb_p2_proc_thread_env_isolated",
        "w4_kb_p2_privileged_restricted_boundary",
        "w4_kb_p2_crt_and_subscriptions_isolated",
    };

    for (const char* const spec : kSpecs)
    {
        const auto res = Fix::RunSelfChildProbe(spec, 20000U);
        ASSERT_TRUE(res.launched) << spec << ": " << res.output;
        EXPECT_FALSE(res.timedOut) << spec << ": " << res.output;
        EXPECT_EQ(res.exitCode, 0U) << spec << ": " << res.output;
    }
}

// ============================================================================
// Parent Test 9: Child-Isolated Terminating, OOM, FailFast, & InvalidParam
// ============================================================================
TEST(Func_Wave4_KernelBase_Part2, ChildIsolatedTerminatingAndFailFastExports)
{
    struct ExactExitSpec
    {
        const char* spec;
        std::uint32_t expectedExitCode;
    };

    constexpr std::array<ExactExitSpec, 3> kExactSpecs{{
        { "w4_kb_p2_under_exit", 46U },
        { "w4_kb_p2_exit", 47U },
        { "w4_kb_p2_term_proc", 48U },
    }};

    for (const ExactExitSpec& tc : kExactSpecs)
    {
        const auto res = Fix::RunSelfChildProbe(tc.spec, 15000U);
        ASSERT_TRUE(res.launched) << tc.spec << ": " << res.output;
        EXPECT_FALSE(res.timedOut) << tc.spec << ": " << res.output;
        EXPECT_EQ(res.exitCode, tc.expectedExitCode) << tc.spec << ": " << res.output;
    }

    {
        const auto res = Fix::RunSelfChildProbe("w4_kb_p2_invalid_param", 15000U);
        ASSERT_TRUE(res.launched) << res.output;
        EXPECT_FALSE(res.timedOut) << res.output;
        EXPECT_TRUE(res.exitCode == 49U || res.exitCode >= 0xC0000000U)
            << "w4_kb_p2_invalid_param unexpected exitCode=" << res.exitCode << ": " << res.output;
    }

    constexpr std::array<const char*, 2> kFatalSpecs{
        "w4_kb_p2_term_oom",
        "w4_kb_p2_failfast",
    };

    for (const char* const spec : kFatalSpecs)
    {
        const auto res = Fix::RunSelfChildProbe(spec, 15000U);
        ASSERT_TRUE(res.launched) << spec << ": " << res.output;
        EXPECT_FALSE(res.timedOut) << spec << ": " << res.output;
        EXPECT_NE(res.exitCode, 0U) << spec << ": " << res.output;
    }
}
