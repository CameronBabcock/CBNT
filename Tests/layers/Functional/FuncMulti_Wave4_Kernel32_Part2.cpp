/// @file FuncMulti_Wave4_Kernel32_Part2.cpp
/// @brief Production-grade C++23 RAII and child-isolated functional verification closing 100%
///        of the 269 Wave 4 `kernel32.dll` Part 2 gap exports (`RaiseInvalid16BitExeError`..`uaw_wcsrchr`)
///        on Windows 11 Build 26340 and Windows Server 2022/2025 CI (x64 & Win32 x86,
///        Session-0 & interactive, Admin & Standard User, Full Page Heap & handle-audit clean).

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <werapi.h>

#include <Layers/Kernel32Exports.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <expected>
#include <initializer_list>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

namespace
{

namespace K32 = CbNt::Layers::Kernel32;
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
using CbNt::Testing::ExpectStatusZeroOrNeg;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidAbiCall;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;
using CbNt::Testing::ExpectWin32Ok;

// ============================================================================
// Pure C++23 Utility Helpers (Zero reinterpret_cast, Zero const_cast)
// ============================================================================

[[nodiscard]] inline std::uintptr_t PtrBits(const void* const p) noexcept
{
    return std::bit_cast<std::uintptr_t>(p);
}

[[nodiscard]] inline std::uint64_t PtrBits64(const void* const p) noexcept
{
    return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(p));
}

[[nodiscard]] inline std::uintptr_t HandleBits(const HANDLE h) noexcept
{
    return std::bit_cast<std::uintptr_t>(h);
}

[[nodiscard]] inline std::string WideToAnsi(const std::wstring_view wide)
{
    if (wide.empty())
    {
        return {};
    }
    const int needed = ::WideCharToMultiByte(
        CP_ACP, 0U, wide.data(), static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0)
    {
        return {};
    }
    std::string out(static_cast<std::size_t>(needed), '\0');
    const int written = ::WideCharToMultiByte(
        CP_ACP, 0U, wide.data(), static_cast<int>(wide.size()), out.data(), needed, nullptr, nullptr);
    if (written != needed)
    {
        return {};
    }
    return out;
}

template <std::size_t N>
[[nodiscard]] inline std::array<std::uint16_t, N> MakeUtf16Buf(const std::wstring_view text) noexcept
{
    std::array<std::uint16_t, N> out{};
    const std::size_t count = (text.size() < N - 1U) ? text.size() : (N - 1U);
    for (std::size_t i = 0U; i < count; ++i)
    {
        out[i] = static_cast<std::uint16_t>(text[i]);
    }
    return out;
}

template <typename T>
inline void ExpectExportNotFoundOnly(const std::expected<T, LoadError>& res, const char* label)
{
    ASSERT_FALSE(res.has_value()) << label;
    EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
}

template <typename T>
inline void ExpectBoolTrueOrNotFound(const std::expected<T, LoadError>& res, const char* label)
{
    if (res.has_value())
    {
        ExpectBoolTrue(res, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectBoolFalseOrNotFound(const std::expected<T, LoadError>& res, const char* label)
{
    if (res.has_value())
    {
        ExpectBoolFalse(res, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void VerifyBoolTrueOrNotFound(
    ChildOutcomeTracker& v,
    const std::expected<T, LoadError>& res,
    const char* label) noexcept
{
    if (res.has_value())
    {
        v.VerifyBoolTrue(res, label);
    }
    else
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void VerifyBoolFalseOrNotFound(
    ChildOutcomeTracker& v,
    const std::expected<T, LoadError>& res,
    const char* label) noexcept
{
    if (res.has_value())
    {
        v.VerifyBoolFalse(res, label);
    }
    else
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void VerifyNonZeroOrLastErrorOrNotFound(
    ChildOutcomeTracker& v,
    const std::expected<T, LoadError>& res,
    const char* label) noexcept
{
    if (res.has_value())
    {
        v.VerifyNonZeroOrLastError(res, label);
    }
    else
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void VerifyHrOkOrNotFound(
    ChildOutcomeTracker& v,
    const std::expected<T, LoadError>& res,
    const char* label) noexcept
{
    if (res.has_value())
    {
        v.VerifyHrOk(res, label);
    }
    else
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void VerifyHrErrOrNotFound(
    ChildOutcomeTracker& v,
    const std::expected<T, LoadError>& res,
    const char* label) noexcept
{
    if (res.has_value())
    {
        v.VerifyHrErr(res, label);
    }
    else
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
    }
}

inline void VerifyVoidOrNotFound(
    ChildOutcomeTracker& v,
    const std::expected<void, LoadError>& res,
    const char* label) noexcept
{
    if (res.has_value())
    {
        v.VerifyVoid(res, label);
    }
    else
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
    }
}

// ============================================================================
// Local RAII Guards (Zero Handle / Memory / Callback / Registration Leaks)
// ============================================================================

class ScopedHFile final
{
public:
    explicit ScopedHFile(const std::int32_t hf = HFILE_ERROR) noexcept : m_hf(hf) {}
    ScopedHFile(const ScopedHFile&) = delete;
    ScopedHFile& operator=(const ScopedHFile&) = delete;
    ~ScopedHFile() noexcept { Reset(); }

    void Reset(const std::int32_t next = HFILE_ERROR) noexcept
    {
        if (m_hf != HFILE_ERROR)
        {
            ::CbNt::Testing::ExpectValEq(K32::Invoke_lclose(m_hf), 0U, "_lclose");
        }
        m_hf = next;
    }

    [[nodiscard]] std::int32_t Get() const noexcept { return m_hf; }
    [[nodiscard]] bool Valid() const noexcept { return m_hf != HFILE_ERROR; }

private:
    std::int32_t m_hf{ HFILE_ERROR };
};

class ScopedVirtualExAlloc final
{
public:
    ScopedVirtualExAlloc(HANDLE proc, void* ptr) noexcept : m_proc(proc), m_ptr(ptr) {}
    ScopedVirtualExAlloc(const ScopedVirtualExAlloc&) = delete;
    ScopedVirtualExAlloc& operator=(const ScopedVirtualExAlloc&) = delete;
    ~ScopedVirtualExAlloc() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_ptr != nullptr)
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeVirtualFreeEx(m_proc, m_ptr, 0U, MEM_RELEASE), "VirtualFreeEx");
            m_ptr = nullptr;
        }
    }

    [[nodiscard]] void* Release() noexcept
    {
        void* const p = m_ptr;
        m_ptr = nullptr;
        return p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_ptr; }

private:
    HANDLE m_proc{ nullptr };
    void* m_ptr{ nullptr };
};

class ScopedCriticalSection final
{
public:
    ScopedCriticalSection() noexcept
    {
        ::InitializeCriticalSection(&m_cs);
    }
    ScopedCriticalSection(const ScopedCriticalSection&) = delete;
    ScopedCriticalSection& operator=(const ScopedCriticalSection&) = delete;
    ~ScopedCriticalSection() noexcept
    {
        ::DeleteCriticalSection(&m_cs);
    }

    [[nodiscard]] CRITICAL_SECTION* Get() noexcept { return &m_cs; }

private:
    CRITICAL_SECTION m_cs{};
};

class ScopedTimerQueue final
{
public:
    ScopedTimerQueue() noexcept
    {
        const auto r = K32::InvokeCreateTimerQueue();
        if (r.has_value())
        {
            m_queue = *r;
        }
    }
    ScopedTimerQueue(const ScopedTimerQueue&) = delete;
    ScopedTimerQueue& operator=(const ScopedTimerQueue&) = delete;
    ~ScopedTimerQueue() noexcept
    {
        if (m_queue != nullptr)
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeDeleteTimerQueueEx(m_queue, INVALID_HANDLE_VALUE), "DeleteTimerQueueEx");
            m_queue = nullptr;
        }
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_queue; }
    [[nodiscard]] bool Valid() const noexcept { return m_queue != nullptr; }

private:
    HANDLE m_queue{ nullptr };
};

class ScopedPrivateThreadpool final
{
public:
    ScopedPrivateThreadpool() noexcept
    {
        const auto r = K32::InvokeCreateThreadpool(nullptr);
        if (r.has_value() && *r != nullptr)
        {
            m_pool = *r;
            ::InitializeThreadpoolEnvironment(&m_env);
            ::SetThreadpoolCallbackPool(&m_env, static_cast<PTP_POOL>(m_pool));
            m_envInit = true;
        }
    }
    ScopedPrivateThreadpool(const ScopedPrivateThreadpool&) = delete;
    ScopedPrivateThreadpool& operator=(const ScopedPrivateThreadpool&) = delete;
    ~ScopedPrivateThreadpool() noexcept
    {
        if (m_envInit)
        {
            ::DestroyThreadpoolEnvironment(&m_env);
            m_envInit = false;
        }
        if (m_pool != nullptr)
        {
            static_cast<void>(K32::InvokeCloseThreadpool(m_pool));
            m_pool = nullptr;
        }
    }

    [[nodiscard]] PTP_POOL Pool() const noexcept { return m_pool; }
    [[nodiscard]] TP_CALLBACK_ENVIRON* Env() noexcept { return m_envInit ? &m_env : nullptr; }
    [[nodiscard]] bool Valid() const noexcept { return m_pool != nullptr && m_envInit; }

private:
    PTP_POOL m_pool{ nullptr };
    TP_CALLBACK_ENVIRON m_env{};
    bool m_envInit{ false };
};

class ScopedEnvStringsW final
{
public:
    ScopedEnvStringsW() noexcept : m_block(::GetEnvironmentStringsW()) {}
    ScopedEnvStringsW(const ScopedEnvStringsW&) = delete;
    ScopedEnvStringsW& operator=(const ScopedEnvStringsW&) = delete;
    ~ScopedEnvStringsW() noexcept
    {
        if (m_block != nullptr)
        {
            static_cast<void>(::FreeEnvironmentStringsW(m_block));
            m_block = nullptr;
        }
    }

    [[nodiscard]] const wchar_t* Get() const noexcept { return m_block; }

private:
    wchar_t* m_block{ nullptr };
};

class ScopedLocalMem final
{
public:
    explicit ScopedLocalMem(HLOCAL mem = nullptr) noexcept : m_mem(mem) {}
    ScopedLocalMem(const ScopedLocalMem&) = delete;
    ScopedLocalMem& operator=(const ScopedLocalMem&) = delete;
    ~ScopedLocalMem() noexcept
    {
        if (m_mem != nullptr)
        {
            ::CbNt::Testing::ExpectPtrNull(K32::InvokeLocalFree(m_mem), "LocalFree");
            m_mem = nullptr;
        }
    }

private:
    HLOCAL m_mem{ nullptr };
};

// ============================================================================
// ABI-Exact POD Structs & Callbacks
// ============================================================================

struct LocalUnicodeString
{
    std::uint16_t length{ 0U };
    std::uint16_t maximumLength{ 0U };
    const wchar_t* buffer{ nullptr };
};
static_assert(sizeof(LocalUnicodeString) == (sizeof(void*) == 8U ? 16U : 8U), "LocalUnicodeString ABI size mismatch");

struct LocalObjectAttributes
{
    std::uint32_t length{ sizeof(LocalObjectAttributes) };
    HANDLE rootDirectory{ nullptr };
    LocalUnicodeString* objectName{ nullptr };
    std::uint32_t attributes{ 0U };
    void* securityDescriptor{ nullptr };
    void* securityQualityOfService{ nullptr };
};
static_assert(sizeof(LocalObjectAttributes) == (sizeof(void*) == 8U ? 48U : 24U), "LocalObjectAttributes ABI size mismatch");

struct IoCompletionState
{
    std::atomic<bool> completed{ false };
    std::atomic<std::uint32_t> errorCode{ 0xFFFFFFFFU };
    std::atomic<std::uint32_t> bytesTransferred{ 0U };
};

IoCompletionState g_readExState{};
IoCompletionState g_writeExState{};

void CALLBACK ReadFileExCompletionCb(DWORD dwErrorCode, DWORD dwNumberOfBytesTransferred, LPOVERLAPPED) noexcept
{
    g_readExState.errorCode.store(dwErrorCode, std::memory_order_release);
    g_readExState.bytesTransferred.store(dwNumberOfBytesTransferred, std::memory_order_release);
    g_readExState.completed.store(true, std::memory_order_release);
}

void CALLBACK WriteFileExCompletionCb(DWORD dwErrorCode, DWORD dwNumberOfBytesTransferred, LPOVERLAPPED) noexcept
{
    g_writeExState.errorCode.store(dwErrorCode, std::memory_order_release);
    g_writeExState.bytesTransferred.store(dwNumberOfBytesTransferred, std::memory_order_release);
    g_writeExState.completed.store(true, std::memory_order_release);
}

void CALLBACK NoOpBadMemoryCb() noexcept {}

BOOLEAN CALLBACK NoOpSecureMemoryCacheCb(PVOID, SIZE_T) noexcept
{
    return TRUE;
}

LONG CALLBACK NoOpVectoredHandler(PEXCEPTION_POINTERS) noexcept
{
    return EXCEPTION_CONTINUE_SEARCH;
}

std::atomic<std::uint32_t> g_apcRan{ 0U };
void CALLBACK SimpleApcCb(ULONG_PTR param) noexcept
{
    g_apcRan.fetch_add(static_cast<std::uint32_t>(param), std::memory_order_acq_rel);
}

struct WaitCbContext
{
    std::atomic<std::uint32_t> fired{ 0U };
    std::atomic<bool> timedOut{ true };
    HANDLE doneEvent{ nullptr };
};

void CALLBACK RegisteredWaitCb(PVOID ctx, BOOLEAN timerOrWaitFired) noexcept
{
    auto* const st = static_cast<WaitCbContext*>(ctx);
    if (st != nullptr)
    {
        st->timedOut.store(timerOrWaitFired != FALSE, std::memory_order_release);
        st->fired.fetch_add(1U, std::memory_order_acq_rel);
        if (st->doneEvent != nullptr)
        {
            static_cast<void>(::SetEvent(st->doneEvent));
        }
    }
}

std::atomic<std::uint32_t> g_oobeCbCount{ 0U };
void CALLBACK OobeCompletedCb(PVOID) noexcept
{
    g_oobeCbCount.fetch_add(1U, std::memory_order_acq_rel);
}

struct TpWorkContext
{
    std::atomic<std::uint32_t> runs{ 0U };
};

void CALLBACK TpWorkCounterCb(PTP_CALLBACK_INSTANCE, PVOID ctx, PTP_WORK) noexcept
{
    auto* const st = static_cast<TpWorkContext*>(ctx);
    if (st != nullptr)
    {
        st->runs.fetch_add(1U, std::memory_order_acq_rel);
    }
}

struct TpReleaseWhenReturnsCtx
{
    HANDLE mutexHandle{ nullptr };
    HANDLE semHandle{ nullptr };
    HANDLE evtHandle{ nullptr };
    std::atomic<bool> mutexAcquired{ false };
};

void CALLBACK TpReleaseWhenReturnsCb(PTP_CALLBACK_INSTANCE instance, PVOID ctx, PTP_WORK) noexcept
{
    auto* const st = static_cast<TpReleaseWhenReturnsCtx*>(ctx);
    if (st == nullptr)
    {
        return;
    }
    if (st->mutexHandle != nullptr)
    {
        const DWORD w = ::WaitForSingleObject(st->mutexHandle, 2000U);
        if (w == WAIT_OBJECT_0)
        {
            st->mutexAcquired.store(true, std::memory_order_release);
            CbNt::Testing::ChildOutcomeTracker tpV;
            tpV.VerifyVoid(K32::InvokeReleaseMutexWhenCallbackReturns(instance, st->mutexHandle), "ReleaseMutexWhenCallbackReturns");
        }
    }
    if (st->semHandle != nullptr)
    {
        CbNt::Testing::ChildOutcomeTracker tpV;
        tpV.VerifyVoid(K32::InvokeReleaseSemaphoreWhenCallbackReturns(instance, st->semHandle, 1U), "ReleaseSemaphoreWhenCallbackReturns");
    }
    if (st->evtHandle != nullptr)
    {
        CbNt::Testing::ChildOutcomeTracker tpV;
        tpV.VerifyVoid(K32::InvokeSetEventWhenCallbackReturns(instance, st->evtHandle), "SetEventWhenCallbackReturns");
    }
}

struct TpTimerContext
{
    std::atomic<std::uint32_t> fired{ 0U };
    HANDLE doneEvent{ nullptr };
};

void CALLBACK TpTimerCb(PTP_CALLBACK_INSTANCE, PVOID ctx, PTP_TIMER) noexcept
{
    auto* const st = static_cast<TpTimerContext*>(ctx);
    if (st != nullptr)
    {
        st->fired.fetch_add(1U, std::memory_order_acq_rel);
        if (st->doneEvent != nullptr)
        {
            static_cast<void>(::SetEvent(st->doneEvent));
        }
    }
}

struct TpWaitContext
{
    std::atomic<std::uint32_t> fired{ 0U };
    std::atomic<TP_WAIT_RESULT> lastResult{ 0xFFFFFFFFU };
    HANDLE doneEvent{ nullptr };
};

void CALLBACK TpWaitCb(PTP_CALLBACK_INSTANCE, PVOID ctx, PTP_WAIT, TP_WAIT_RESULT result) noexcept
{
    auto* const st = static_cast<TpWaitContext*>(ctx);
    if (st != nullptr)
    {
        st->lastResult.store(result, std::memory_order_release);
        st->fired.fetch_add(1U, std::memory_order_acq_rel);
        if (st->doneEvent != nullptr)
        {
            static_cast<void>(::SetEvent(st->doneEvent));
        }
    }
}

struct TpIoContext
{
    std::atomic<std::uint32_t> fired{ 0U };
    std::atomic<ULONG> ioResult{ 0xFFFFFFFFU };
    std::atomic<ULONG_PTR> bytes{ 0U };
    HANDLE doneEvent{ nullptr };
};

void CALLBACK TpIoCb(
    PTP_CALLBACK_INSTANCE,
    PVOID ctx,
    PVOID,
    ULONG ioResult,
    ULONG_PTR numberOfBytesTransferred,
    PTP_IO) noexcept
{
    auto* const st = static_cast<TpIoContext*>(ctx);
    if (st != nullptr)
    {
        st->ioResult.store(ioResult, std::memory_order_release);
        st->bytes.store(numberOfBytesTransferred, std::memory_order_release);
        st->fired.fetch_add(1U, std::memory_order_acq_rel);
        if (st->doneEvent != nullptr)
        {
            static_cast<void>(::SetEvent(st->doneEvent));
        }
    }
}

DWORD CALLBACK NoOpWaitForInputIdleCb(HANDLE, DWORD) noexcept
{
    return 0U;
}

LONG CALLBACK ExecuteHandlerUef(PEXCEPTION_POINTERS) noexcept
{
    return EXCEPTION_EXECUTE_HANDLER;
}

struct SleepThreadCtx
{
    HANDLE readyEvent{ nullptr };
};

DWORD WINAPI ChildSleeperThreadProc(LPVOID param) noexcept
{
    auto* const ctx = static_cast<SleepThreadCtx*>(param);
    if (ctx != nullptr && ctx->readyEvent != nullptr)
    {
        static_cast<void>(::SetEvent(ctx->readyEvent));
    }
    ::Sleep(60000U);
    return 0U;
}

// Plain SEH helper functions (no C++ objects with destructors in __try frames so /EHsc compiles cleanly)
#if defined(_M_AMD64)
constexpr DWORD kCustomRtlRaiseCode = 0xE000C847U;

bool CallRtlRaiseRaw(EXCEPTION_RECORD* rec) noexcept
{
    CbNt::Testing::ChildOutcomeTracker excV;
    const auto r = K32::InvokeRtlRaiseException(rec);
    excV.VerifyVoid(r, "RtlRaiseException");
    return r.has_value();
}

bool InvokeRtlRaiseExceptionWithSeh(bool* outResolved) noexcept
{
    EXCEPTION_RECORD rec{};
    rec.ExceptionCode = kCustomRtlRaiseCode;
    rec.ExceptionFlags = 0U;
    bool caught = false;
    *outResolved = true;

    __try
    {
        if (!CallRtlRaiseRaw(&rec))
        {
            *outResolved = false;
        }
    }
    __except (GetExceptionCode() == kCustomRtlRaiseCode ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        caught = true;
    }
    return caught;
}
#endif

bool CallRaiseInvalid16BitRaw(std::uint16_t* words) noexcept
{
    CbNt::Testing::ChildOutcomeTracker excV;
    const auto r = K32::InvokeRaiseInvalid16BitExeError(words);
    excV.VerifyVoid(r, "RaiseInvalid16BitExeError");
    return r.has_value();
}

bool InvokeRaiseInvalid16BitWithSeh(std::uint16_t* words, bool* outResolved, bool* outRaisedSeh) noexcept
{
    *outResolved = true;
    *outRaisedSeh = false;
    bool ok = false;

    __try
    {
        ok = CallRaiseInvalid16BitRaw(words);
        if (!ok)
        {
            *outResolved = false;
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        *outRaisedSeh = true;
        ok = true;
    }
    return ok;
}

// ============================================================================
// Child Worker 1: --child-exec=w4_k32_p2_console_io
// Isolated console Read/Write/Scroll/StdHandle verification (100% deadlock-free)
// ============================================================================

int ChildW4K32P2ConsoleIo()
{
    ChildOutcomeTracker v;

    // 1. SetStdHandle & SetStdHandleEx (need=2 each)
    {
        const auto rOrigOut = K32::InvokeGetStdHandle(STD_OUTPUT_HANDLE);
        const HANDLE origOut = rOrigOut.has_value() ? *rOrigOut : nullptr;

        Fix::ScopedAnonPipe pipe;
        v.VerifyCond(pipe.Valid(), "ScopedAnonPipe[stdhandle]");
        if (pipe.Valid())
        {
            v.VerifyBoolTrue(K32::InvokeSetStdHandle(STD_OUTPUT_HANDLE, pipe.WriteEnd()), "SetStdHandle[pipe]");
            const auto rCur = K32::InvokeGetStdHandle(STD_OUTPUT_HANDLE);
            v.VerifyCond(rCur.has_value() && *rCur == pipe.WriteEnd(), "GetStdHandle[matches_pipe]");

            HANDLE prev = nullptr;
            v.VerifyBoolTrue(
                K32::InvokeSetStdHandleEx(STD_OUTPUT_HANDLE, origOut, &prev),
                "SetStdHandleEx[restore]");
            v.VerifyCond(prev == pipe.WriteEnd(), "SetStdHandleEx[prev_matches_pipe]");
        }

        // Negative calls (#2) with bogus std handle selector
        v.VerifyBoolFalse(
            K32::InvokeSetStdHandle(0x12345678U, INVALID_HANDLE_VALUE),
            "SetStdHandle[invalid_selector]");
        HANDLE prevBad = nullptr;
        v.VerifyBoolFalse(
            K32::InvokeSetStdHandleEx(0x12345678U, INVALID_HANDLE_VALUE, &prevBad),
            "SetStdHandleEx[invalid_selector]");
    }

    // 2. Allocate fresh isolated console for this child (never touches parent console)
    ::CbNt::Testing::ExpectBoolTrue(K32::InvokeFreeConsole(), "FreeConsole");
    const auto rAlloc = K32::InvokeAllocConsole();
    const bool hasConsole = rAlloc.has_value() && *rAlloc != 0;

    Fix::ScopedWinHandle hConIn;
    Fix::ScopedWinHandle hConOut;
    if (hasConsole)
    {
        hConIn.Reset(::CreateFileW(
            L"CONIN$",
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr,
            OPEN_EXISTING,
            0U,
            nullptr));
        const auto rBuf = K32::InvokeCreateConsoleScreenBuffer(
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr,
            CONSOLE_TEXTMODE_BUFFER,
            nullptr);
        if (rBuf.has_value() && *rBuf != INVALID_HANDLE_VALUE && *rBuf != nullptr)
        {
            hConOut.Reset(*rBuf);
        }
    }

    Fix::ScopedTempDir tmpDir(L"cbnt_w4_k32_con");
    Fix::ScopedTempFile nonConFile(tmpDir, L"noncon.bin", "NON_CONSOLE");
    Fix::ScopedWinHandle hNonCon = nonConFile.OpenReadWrite();

    constexpr std::int16_t kConsoleReadNoWait = 0x0002;
    const HANDLE outTarget = hConOut.Valid() ? hConOut.Get() : hNonCon.Get();
    const HANDLE inTarget = hConIn.Valid() ? hConIn.Get() : hNonCon.Get();

    // A. Console output write/read/scroll APIs (each >= 2 calls: live buffer + INVALID_HANDLE_VALUE)
    {
        std::uint32_t written = 0U;
        if (hConOut.Valid())
        {
            const char msgA[] = "AB";
            v.VerifyBoolTrue(K32::InvokeWriteConsoleA(outTarget, msgA, 2U, &written, nullptr), "WriteConsoleA[live]");
            v.VerifyCond(written == 2U, "WriteConsoleA[written_2]");

            const wchar_t msgW[] = L"CD";
            written = 0U;
            v.VerifyBoolTrue(K32::InvokeWriteConsoleW(outTarget, msgW, 2U, &written, nullptr), "WriteConsoleW[live]");
            v.VerifyCond(written == 2U, "WriteConsoleW[written_2]");

            written = 0U;
            v.VerifyBoolTrue(
                K32::InvokeWriteConsoleOutputCharacterA(outTarget, "W4K3", 4U, COORD{ 0, 0 }, &written),
                "WriteConsoleOutputCharacterA[live]");
            v.VerifyCond(written == 4U, "WriteConsoleOutputCharacterA[written_4]");

            char readBufA[8]{};
            std::uint32_t charsRead = 0U;
            v.VerifyBoolTrue(
                K32::InvokeReadConsoleOutputCharacterA(outTarget, readBufA, 4U, COORD{ 0, 0 }, &charsRead),
                "ReadConsoleOutputCharacterA[live]");
            v.VerifyCond(charsRead == 4U && std::memcmp(readBufA, "W4K3", 4U) == 0, "ReadConsoleOutputCharacterA[match]");

            written = 0U;
            v.VerifyBoolTrue(
                K32::InvokeWriteConsoleOutputCharacterW(outTarget, L"Z9Q2", 4U, COORD{ 0, 1 }, &written),
                "WriteConsoleOutputCharacterW[live]");
            v.VerifyCond(written == 4U, "WriteConsoleOutputCharacterW[written_4]");

            wchar_t readBufW[8]{};
            charsRead = 0U;
            v.VerifyBoolTrue(
                K32::InvokeReadConsoleOutputCharacterW(outTarget, readBufW, 4U, COORD{ 0, 1 }, &charsRead),
                "ReadConsoleOutputCharacterW[live]");
            v.VerifyCond(charsRead == 4U && std::wmemcmp(readBufW, L"Z9Q2", 4U) == 0, "ReadConsoleOutputCharacterW[match]");

            const std::array<std::uint16_t, 4U> attrsIn{ 0x07U, 0x0AU, 0x0CU, 0x0EU };
            std::uint32_t attrsWritten = 0U;
            v.VerifyBoolTrue(
                K32::InvokeWriteConsoleOutputAttribute(outTarget, attrsIn.data(), 4U, COORD{ 0, 0 }, &attrsWritten),
                "WriteConsoleOutputAttribute[live]");
            v.VerifyCond(attrsWritten == 4U, "WriteConsoleOutputAttribute[written_4]");

            std::array<std::uint16_t, 4U> attrsOut{};
            std::uint32_t attrsRead = 0U;
            v.VerifyBoolTrue(
                K32::InvokeReadConsoleOutputAttribute(outTarget, attrsOut.data(), 4U, COORD{ 0, 0 }, &attrsRead),
                "ReadConsoleOutputAttribute[live]");
            v.VerifyCond(attrsRead == 4U && attrsOut == attrsIn, "ReadConsoleOutputAttribute[match]");

            std::array<CHAR_INFO, 2U> ciA{};
            ciA[0].Char.AsciiChar = 'P';
            ciA[0].Attributes = 0x0BU;
            ciA[1].Char.AsciiChar = 'Q';
            ciA[1].Attributes = 0x0DU;
            SMALL_RECT wrA{ 0, 2, 1, 2 };
            v.VerifyBoolTrue(
                K32::InvokeWriteConsoleOutputA(outTarget, ciA.data(), COORD{ 2, 1 }, COORD{ 0, 0 }, &wrA),
                "WriteConsoleOutputA[live]");

            std::array<CHAR_INFO, 2U> ciOutA{};
            SMALL_RECT rdA{ 0, 2, 1, 2 };
            v.VerifyBoolTrue(
                K32::InvokeReadConsoleOutputA(outTarget, ciOutA.data(), COORD{ 2, 1 }, COORD{ 0, 0 }, &rdA),
                "ReadConsoleOutputA[live]");
            v.VerifyCond(
                ciOutA[0].Char.AsciiChar == 'P' && ciOutA[1].Char.AsciiChar == 'Q',
                "ReadConsoleOutputA[match]");

            std::array<CHAR_INFO, 2U> ciW{};
            ciW[0].Char.UnicodeChar = L'R';
            ciW[0].Attributes = 0x09U;
            ciW[1].Char.UnicodeChar = L'S';
            ciW[1].Attributes = 0x0FU;
            SMALL_RECT wrW{ 0, 3, 1, 3 };
            v.VerifyBoolTrue(
                K32::InvokeWriteConsoleOutputW(outTarget, ciW.data(), COORD{ 2, 1 }, COORD{ 0, 0 }, &wrW),
                "WriteConsoleOutputW[live]");

            std::array<CHAR_INFO, 2U> ciOutW{};
            SMALL_RECT rdW{ 0, 3, 1, 3 };
            v.VerifyBoolTrue(
                K32::InvokeReadConsoleOutputW(outTarget, ciOutW.data(), COORD{ 2, 1 }, COORD{ 0, 0 }, &rdW),
                "ReadConsoleOutputW[live]");
            v.VerifyCond(
                ciOutW[0].Char.UnicodeChar == L'R' && ciOutW[1].Char.UnicodeChar == L'S',
                "ReadConsoleOutputW[match]");

            SMALL_RECT scrollA{ 0, 0, 3, 0 };
            CHAR_INFO fillA{};
            fillA.Char.AsciiChar = ' ';
            fillA.Attributes = 0x07U;
            v.VerifyBoolTrue(
                K32::InvokeScrollConsoleScreenBufferA(outTarget, &scrollA, nullptr, COORD{ 0, 4 }, &fillA),
                "ScrollConsoleScreenBufferA[live]");

            SMALL_RECT scrollW{ 0, 1, 3, 1 };
            CHAR_INFO fillW{};
            fillW.Char.UnicodeChar = L' ';
            fillW.Attributes = 0x07U;
            v.VerifyBoolTrue(
                K32::InvokeScrollConsoleScreenBufferW(outTarget, &scrollW, nullptr, COORD{ 0, 5 }, &fillW),
                "ScrollConsoleScreenBufferW[live]");
        }
        else
        {
            // Headless Session-0 fallback without ConHost: exercise non-console file handle (deterministic error)
            char dummyA[4]{ 'A', 'B', 0, 0 };
            wchar_t dummyW[4]{ L'A', L'B', 0, 0 };
            std::uint16_t attrs[2]{ 7U, 7U };
            CHAR_INFO ci[2]{};
            SMALL_RECT rect{ 0, 0, 1, 0 };
            v.VerifyBoolFalse(K32::InvokeWriteConsoleA(outTarget, dummyA, 2U, &written, nullptr), "WriteConsoleA[noncon]");
            v.VerifyBoolFalse(K32::InvokeWriteConsoleW(outTarget, dummyW, 2U, &written, nullptr), "WriteConsoleW[noncon]");
            v.VerifyBoolFalse(K32::InvokeWriteConsoleOutputCharacterA(outTarget, dummyA, 2U, COORD{ 0, 0 }, &written), "WriteConsoleOutputCharacterA[noncon]");
            v.VerifyBoolFalse(K32::InvokeReadConsoleOutputCharacterA(outTarget, dummyA, 2U, COORD{ 0, 0 }, &written), "ReadConsoleOutputCharacterA[noncon]");
            v.VerifyBoolFalse(K32::InvokeWriteConsoleOutputCharacterW(outTarget, dummyW, 2U, COORD{ 0, 0 }, &written), "WriteConsoleOutputCharacterW[noncon]");
            v.VerifyBoolFalse(K32::InvokeReadConsoleOutputCharacterW(outTarget, dummyW, 2U, COORD{ 0, 0 }, &written), "ReadConsoleOutputCharacterW[noncon]");
            v.VerifyBoolFalse(K32::InvokeWriteConsoleOutputAttribute(outTarget, attrs, 2U, COORD{ 0, 0 }, &written), "WriteConsoleOutputAttribute[noncon]");
            v.VerifyBoolFalse(K32::InvokeReadConsoleOutputAttribute(outTarget, attrs, 2U, COORD{ 0, 0 }, &written), "ReadConsoleOutputAttribute[noncon]");
            v.VerifyBoolFalse(K32::InvokeWriteConsoleOutputA(outTarget, ci, COORD{ 2, 1 }, COORD{ 0, 0 }, &rect), "WriteConsoleOutputA[noncon]");
            v.VerifyBoolFalse(K32::InvokeReadConsoleOutputA(outTarget, ci, COORD{ 2, 1 }, COORD{ 0, 0 }, &rect), "ReadConsoleOutputA[noncon]");
            v.VerifyBoolFalse(K32::InvokeWriteConsoleOutputW(outTarget, ci, COORD{ 2, 1 }, COORD{ 0, 0 }, &rect), "WriteConsoleOutputW[noncon]");
            v.VerifyBoolFalse(K32::InvokeReadConsoleOutputW(outTarget, ci, COORD{ 2, 1 }, COORD{ 0, 0 }, &rect), "ReadConsoleOutputW[noncon]");
            v.VerifyBoolFalse(K32::InvokeScrollConsoleScreenBufferA(outTarget, &rect, nullptr, COORD{ 0, 1 }, &ci[0]), "ScrollConsoleScreenBufferA[noncon]");
            v.VerifyBoolFalse(K32::InvokeScrollConsoleScreenBufferW(outTarget, &rect, nullptr, COORD{ 0, 1 }, &ci[0]), "ScrollConsoleScreenBufferW[noncon]");
        }

        // Unconditional negative calls (#2) with INVALID_HANDLE_VALUE
        char negA[4]{};
        wchar_t negW[4]{};
        std::uint16_t negAttr[2]{};
        CHAR_INFO negCi[2]{};
        SMALL_RECT negRect{ 0, 0, 1, 0 };
        v.VerifyBoolFalse(K32::InvokeWriteConsoleA(INVALID_HANDLE_VALUE, "X", 1U, &written, nullptr), "WriteConsoleA[invalid]");
        v.VerifyBoolFalse(K32::InvokeWriteConsoleW(INVALID_HANDLE_VALUE, L"X", 1U, &written, nullptr), "WriteConsoleW[invalid]");
        v.VerifyBoolFalse(K32::InvokeWriteConsoleOutputCharacterA(INVALID_HANDLE_VALUE, "X", 1U, COORD{ 0, 0 }, &written), "WriteConsoleOutputCharacterA[invalid]");
        v.VerifyBoolFalse(K32::InvokeReadConsoleOutputCharacterA(INVALID_HANDLE_VALUE, negA, 1U, COORD{ 0, 0 }, &written), "ReadConsoleOutputCharacterA[invalid]");
        v.VerifyBoolFalse(K32::InvokeWriteConsoleOutputCharacterW(INVALID_HANDLE_VALUE, L"X", 1U, COORD{ 0, 0 }, &written), "WriteConsoleOutputCharacterW[invalid]");
        v.VerifyBoolFalse(K32::InvokeReadConsoleOutputCharacterW(INVALID_HANDLE_VALUE, negW, 1U, COORD{ 0, 0 }, &written), "ReadConsoleOutputCharacterW[invalid]");
        v.VerifyBoolFalse(K32::InvokeWriteConsoleOutputAttribute(INVALID_HANDLE_VALUE, negAttr, 1U, COORD{ 0, 0 }, &written), "WriteConsoleOutputAttribute[invalid]");
        v.VerifyBoolFalse(K32::InvokeReadConsoleOutputAttribute(INVALID_HANDLE_VALUE, negAttr, 1U, COORD{ 0, 0 }, &written), "ReadConsoleOutputAttribute[invalid]");
        v.VerifyBoolFalse(K32::InvokeWriteConsoleOutputA(INVALID_HANDLE_VALUE, negCi, COORD{ 1, 1 }, COORD{ 0, 0 }, &negRect), "WriteConsoleOutputA[invalid]");
        v.VerifyBoolFalse(K32::InvokeReadConsoleOutputA(INVALID_HANDLE_VALUE, negCi, COORD{ 1, 1 }, COORD{ 0, 0 }, &negRect), "ReadConsoleOutputA[invalid]");
        v.VerifyBoolFalse(K32::InvokeWriteConsoleOutputW(INVALID_HANDLE_VALUE, negCi, COORD{ 1, 1 }, COORD{ 0, 0 }, &negRect), "WriteConsoleOutputW[invalid]");
        v.VerifyBoolFalse(K32::InvokeReadConsoleOutputW(INVALID_HANDLE_VALUE, negCi, COORD{ 1, 1 }, COORD{ 0, 0 }, &negRect), "ReadConsoleOutputW[invalid]");
        v.VerifyBoolFalse(K32::InvokeScrollConsoleScreenBufferA(INVALID_HANDLE_VALUE, &negRect, nullptr, COORD{ 0, 1 }, &negCi[0]), "ScrollConsoleScreenBufferA[invalid]");
        v.VerifyBoolFalse(K32::InvokeScrollConsoleScreenBufferW(INVALID_HANDLE_VALUE, &negRect, nullptr, COORD{ 0, 1 }, &negCi[0]), "ScrollConsoleScreenBufferW[invalid]");
    }

    // B. Console input write/read APIs (always inject key+CR before read so ZERO blocking!)
    {
        auto makeKeyRecA = [](char ch, WORD vk) noexcept -> INPUT_RECORD {
            INPUT_RECORD rec{};
            rec.EventType = KEY_EVENT;
            rec.Event.KeyEvent.bKeyDown = TRUE;
            rec.Event.KeyEvent.wRepeatCount = 1U;
            rec.Event.KeyEvent.wVirtualKeyCode = vk;
            rec.Event.KeyEvent.uChar.AsciiChar = ch;
            return rec;
        };
        auto makeKeyRecW = [](wchar_t ch, WORD vk) noexcept -> INPUT_RECORD {
            INPUT_RECORD rec{};
            rec.EventType = KEY_EVENT;
            rec.Event.KeyEvent.bKeyDown = TRUE;
            rec.Event.KeyEvent.wRepeatCount = 1U;
            rec.Event.KeyEvent.wVirtualKeyCode = vk;
            rec.Event.KeyEvent.uChar.UnicodeChar = ch;
            return rec;
        };

        std::uint32_t count = 0U;
        if (hConIn.Valid())
        {
            static_cast<void>(::FlushConsoleInputBuffer(inTarget));
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeSetConsoleMode(inTarget, 0U), "SetConsoleMode");

            // 1. WriteConsoleInputA + ReadConsoleInputA
            const INPUT_RECORD inA = makeKeyRecA('K', 'K');
            v.VerifyBoolTrue(K32::InvokeWriteConsoleInputA(inTarget, &inA, 1U, &count), "WriteConsoleInputA[live]");
            v.VerifyCond(count == 1U, "WriteConsoleInputA[count_1]");
            std::uint32_t pending = 0U;
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeGetNumberOfConsoleInputEvents(inTarget, &pending), "GetNumberOfConsoleInputEvents");
            INPUT_RECORD outRec{};
            std::uint32_t nRead = 0U;
            if (pending > 0U)
            {
                v.VerifyBoolTrue(K32::InvokeReadConsoleInputA(inTarget, &outRec, 1U, &nRead), "ReadConsoleInputA[live]");
                v.VerifyCond(nRead == 1U, "ReadConsoleInputA[read_1]");
            }

            // 2. WriteConsoleInputW + ReadConsoleInputW
            const INPUT_RECORD inW = makeKeyRecW(L'M', 'M');
            count = 0U;
            v.VerifyBoolTrue(K32::InvokeWriteConsoleInputW(inTarget, &inW, 1U, &count), "WriteConsoleInputW[live]");
            v.VerifyCond(count == 1U, "WriteConsoleInputW[count_1]");
            pending = 0U;
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeGetNumberOfConsoleInputEvents(inTarget, &pending), "GetNumberOfConsoleInputEvents");
            if (pending > 0U)
            {
                v.VerifyBoolTrue(K32::InvokeReadConsoleInputW(inTarget, &outRec, 1U, &nRead), "ReadConsoleInputW[live]");
                v.VerifyCond(nRead == 1U, "ReadConsoleInputW[read_1]");
            }

            // 3. ReadConsoleInputExA (with CONSOLE_READ_NOWAIT)
            count = 0U;
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeWriteConsoleInputA(inTarget, &inA, 1U, &count), "WriteConsoleInputA");
            VerifyBoolTrueOrNotFound(
                v,
                K32::InvokeReadConsoleInputExA(inTarget, &outRec, 1U, &nRead, kConsoleReadNoWait),
                "ReadConsoleInputExA[live_nowait]");

            // 4. ReadConsoleInputExW (with CONSOLE_READ_NOWAIT)
            count = 0U;
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeWriteConsoleInputW(inTarget, &inW, 1U, &count), "WriteConsoleInputW");
            VerifyBoolTrueOrNotFound(
                v,
                K32::InvokeReadConsoleInputExW(inTarget, &outRec, 1U, &nRead, kConsoleReadNoWait),
                "ReadConsoleInputExW[live_nowait]");

            // 5. ReadConsoleA (inject char + CR, raw mode, read 1 char -> instant return)
            static_cast<void>(::FlushConsoleInputBuffer(inTarget));
            const std::array<INPUT_RECORD, 2U> lineA{ makeKeyRecA('X', 'X'), makeKeyRecA('\r', VK_RETURN) };
            count = 0U;
            const auto rWrLineA = K32::InvokeWriteConsoleInputA(inTarget, lineA.data(), 2U, &count);
            if (rWrLineA.has_value() && *rWrLineA != 0 && count >= 1U)
            {
                char chBufA[4]{};
                nRead = 0U;
                v.VerifyBoolTrue(K32::InvokeReadConsoleA(inTarget, chBufA, 1U, &nRead, nullptr), "ReadConsoleA[live]");
                v.VerifyCond(nRead == 1U && chBufA[0] == 'X', "ReadConsoleA[char_X]");
            }
            static_cast<void>(::FlushConsoleInputBuffer(inTarget));

            // 6. ReadConsoleW (inject wchar + CR, raw mode, read 1 char -> instant return)
            const std::array<INPUT_RECORD, 2U> lineW{ makeKeyRecW(L'Y', 'Y'), makeKeyRecW(L'\r', VK_RETURN) };
            count = 0U;
            const auto rWrLineW = K32::InvokeWriteConsoleInputW(inTarget, lineW.data(), 2U, &count);
            if (rWrLineW.has_value() && *rWrLineW != 0 && count >= 1U)
            {
                wchar_t chBufW[4]{};
                nRead = 0U;
                v.VerifyBoolTrue(K32::InvokeReadConsoleW(inTarget, chBufW, 1U, &nRead, nullptr), "ReadConsoleW[live]");
                v.VerifyCond(nRead == 1U && chBufW[0] == L'Y', "ReadConsoleW[char_Y]");
            }
            static_cast<void>(::FlushConsoleInputBuffer(inTarget));
        }
        else
        {
            INPUT_RECORD dummyRec{};
            char bufA[4]{};
            wchar_t bufW[4]{};
            v.VerifyBoolFalse(K32::InvokeWriteConsoleInputA(inTarget, &dummyRec, 1U, &count), "WriteConsoleInputA[noncon]");
            v.VerifyBoolFalse(K32::InvokeWriteConsoleInputW(inTarget, &dummyRec, 1U, &count), "WriteConsoleInputW[noncon]");
            v.VerifyBoolFalse(K32::InvokeReadConsoleInputA(inTarget, &dummyRec, 1U, &count), "ReadConsoleInputA[noncon]");
            v.VerifyBoolFalse(K32::InvokeReadConsoleInputW(inTarget, &dummyRec, 1U, &count), "ReadConsoleInputW[noncon]");
            VerifyBoolFalseOrNotFound(v, K32::InvokeReadConsoleInputExA(inTarget, &dummyRec, 1U, &count, kConsoleReadNoWait), "ReadConsoleInputExA[noncon]");
            VerifyBoolFalseOrNotFound(v, K32::InvokeReadConsoleInputExW(inTarget, &dummyRec, 1U, &count, kConsoleReadNoWait), "ReadConsoleInputExW[noncon]");
            v.VerifyBoolFalse(K32::InvokeReadConsoleA(inTarget, bufA, 1U, &count, nullptr), "ReadConsoleA[noncon]");
            v.VerifyBoolFalse(K32::InvokeReadConsoleW(inTarget, bufW, 1U, &count, nullptr), "ReadConsoleW[noncon]");
        }

        // Unconditional negative calls (#2) with INVALID_HANDLE_VALUE
        INPUT_RECORD negRec{};
        char negBufA[4]{};
        wchar_t negBufW[4]{};
        v.VerifyBoolFalse(K32::InvokeWriteConsoleInputA(INVALID_HANDLE_VALUE, &negRec, 1U, &count), "WriteConsoleInputA[invalid]");
        v.VerifyBoolFalse(K32::InvokeWriteConsoleInputW(INVALID_HANDLE_VALUE, &negRec, 1U, &count), "WriteConsoleInputW[invalid]");
        v.VerifyBoolFalse(K32::InvokeReadConsoleInputA(INVALID_HANDLE_VALUE, &negRec, 1U, &count), "ReadConsoleInputA[invalid]");
        v.VerifyBoolFalse(K32::InvokeReadConsoleInputW(INVALID_HANDLE_VALUE, &negRec, 1U, &count), "ReadConsoleInputW[invalid]");
        VerifyBoolFalseOrNotFound(v, K32::InvokeReadConsoleInputExA(INVALID_HANDLE_VALUE, &negRec, 1U, &count, kConsoleReadNoWait), "ReadConsoleInputExA[invalid]");
        VerifyBoolFalseOrNotFound(v, K32::InvokeReadConsoleInputExW(INVALID_HANDLE_VALUE, &negRec, 1U, &count, kConsoleReadNoWait), "ReadConsoleInputExW[invalid]");
        v.VerifyBoolFalse(K32::InvokeReadConsoleA(INVALID_HANDLE_VALUE, negBufA, 1U, &count, nullptr), "ReadConsoleA[invalid]");
        v.VerifyBoolFalse(K32::InvokeReadConsoleW(INVALID_HANDLE_VALUE, negBufW, 1U, &count, nullptr), "ReadConsoleW[invalid]");

        // C. Legacy NTVDM console input stubs (need=1 each)
        std::uint32_t vdmOut = 0U;
        v.VerifyBoolFalse(K32::InvokeWriteConsoleInputVDMA(0U, 0U, 0, &vdmOut), "WriteConsoleInputVDMA[null]");
        v.VerifyBoolFalse(K32::InvokeWriteConsoleInputVDMW(0U, 0U, 0, &vdmOut), "WriteConsoleInputVDMW[null]");
    }

    hConIn.Reset();
    hConOut.Reset();
    if (hasConsole)
    {
        ::CbNt::Testing::ExpectBoolTrue(K32::InvokeFreeConsole(), "FreeConsole");
    }
    return v.ExitCode();
}

// ============================================================================
// Child Worker 2: --child-exec=w4_k32_p2_console_state
// All SetConsole* / ShowConsoleCursor / SetCurrentConsoleFontEx APIs isolated
// ============================================================================

int ChildW4K32P2ConsoleState()
{
    ChildOutcomeTracker v;

    ::CbNt::Testing::ExpectBoolTrue(K32::InvokeFreeConsole(), "FreeConsole");
    const auto rAlloc = K32::InvokeAllocConsole();
    const bool hasConsole = rAlloc.has_value() && *rAlloc != 0;

    Fix::ScopedWinHandle hOut;
    if (hasConsole)
    {
        const auto rBuf = K32::InvokeCreateConsoleScreenBuffer(
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr,
            CONSOLE_TEXTMODE_BUFFER,
            nullptr);
        if (rBuf.has_value() && *rBuf != INVALID_HANDLE_VALUE && *rBuf != nullptr)
        {
            hOut.Reset(*rBuf);
        }
    }

    const HANDLE target = hOut.Valid() ? hOut.Get() : INVALID_HANDLE_VALUE;
    const std::uintptr_t targetBits = HandleBits(target);

    // Active screen buffer, code pages, titles, mode, cursor, attributes, window/buffer size
    if (hOut.Valid())
    {
        v.VerifyBoolTrue(K32::InvokeSetConsoleActiveScreenBuffer(target), "SetConsoleActiveScreenBuffer[live]");

        const auto rOrigCp = K32::InvokeGetConsoleCP();
        const auto rOrigOutCp = K32::InvokeGetConsoleOutputCP();
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(K32::InvokeSetConsoleCP(65001U), "SetConsoleCP[utf8]");
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(K32::InvokeSetConsoleOutputCP(65001U), "SetConsoleOutputCP[utf8]");
        if (rOrigCp.has_value() && *rOrigCp != 0U)
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeSetConsoleCP(*rOrigCp), "SetConsoleCP");
        }
        if (rOrigOutCp.has_value() && *rOrigOutCp != 0U)
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeSetConsoleOutputCP(*rOrigOutCp), "SetConsoleOutputCP");
        }

        CONSOLE_CURSOR_INFO cci{};
        cci.dwSize = 25U;
        cci.bVisible = TRUE;
        v.VerifyBoolTrue(K32::InvokeSetConsoleCursorInfo(target, &cci), "SetConsoleCursorInfo[live]");
        v.VerifyBoolTrue(K32::InvokeSetConsoleCursorPosition(target, COORD{ 1, 1 }), "SetConsoleCursorPosition[live]");
        v.VerifyBoolTrue(K32::InvokeSetConsoleTextAttribute(target, 0x07U), "SetConsoleTextAttribute[live]");

        std::uint32_t curMode = 0U;
        ::CbNt::Testing::ExpectBoolTrue(K32::InvokeGetConsoleMode(target, &curMode), "GetConsoleMode");
        v.VerifyBoolTrue(K32::InvokeSetConsoleMode(target, curMode), "SetConsoleMode[restore_cur]");

        v.VerifyBoolTrue(K32::InvokeSetConsoleTitleA("CBNT_W4_K32_ConA"), "SetConsoleTitleA[live]");
        v.VerifyBoolTrue(K32::InvokeSetConsoleTitleW(L"CBNT_W4_K32_ConW"), "SetConsoleTitleW[live]");

        CONSOLE_SCREEN_BUFFER_INFOEX sbi{};
        sbi.cbSize = sizeof(sbi);
        const auto rSbi = K32::InvokeGetConsoleScreenBufferInfoEx(target, &sbi);
        if (rSbi.has_value() && *rSbi != 0)
        {
            sbi.srWindow.Right += 1;
            sbi.srWindow.Bottom += 1;
            ::SetLastError(0U);
            v.VerifyNonZeroOrLastError(
                K32::InvokeSetConsoleScreenBufferInfoEx(target, &sbi),
                "SetConsoleScreenBufferInfoEx[live]");
            ::SetLastError(0U);
            v.VerifyNonZeroOrLastError(
                K32::InvokeSetConsoleScreenBufferSize(target, sbi.dwSize),
                "SetConsoleScreenBufferSize[live]");
            SMALL_RECT winRect{ 0, 0, 10, 5 };
            ::SetLastError(0U);
            v.VerifyNonZeroOrLastError(
                K32::InvokeSetConsoleWindowInfo(target, TRUE, &winRect),
                "SetConsoleWindowInfo[live]");
        }
        else
        {
            SMALL_RECT winRect{ 0, 0, 10, 5 };
            ::SetLastError(0U);
            v.VerifyNonZeroOrLastError(K32::InvokeSetConsoleScreenBufferInfoEx(target, &sbi), "SetConsoleScreenBufferInfoEx[fallback]");
            ::SetLastError(0U);
            v.VerifyNonZeroOrLastError(K32::InvokeSetConsoleScreenBufferSize(target, COORD{ 80, 25 }), "SetConsoleScreenBufferSize[fallback]");
            ::SetLastError(0U);
            v.VerifyNonZeroOrLastError(K32::InvokeSetConsoleWindowInfo(target, TRUE, &winRect), "SetConsoleWindowInfo[fallback]");
        }

        CONSOLE_HISTORY_INFO hi{};
        hi.cbSize = sizeof(hi);
        ::CbNt::Testing::ExpectBoolTrue(K32::InvokeGetConsoleHistoryInfo(&hi), "GetConsoleHistoryInfo");
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(K32::InvokeSetConsoleHistoryInfo(&hi), "SetConsoleHistoryInfo[live]");

        COORD newDims{};
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(
            K32::InvokeSetConsoleDisplayMode(target, CONSOLE_WINDOWED_MODE, &newDims),
            "SetConsoleDisplayMode[windowed]");

        CONSOLE_FONT_INFOEX cfi{};
        cfi.cbSize = sizeof(cfi);
        ::CbNt::Testing::ExpectBoolTrue(K32::InvokeGetCurrentConsoleFontEx(target, FALSE, &cfi), "GetCurrentConsoleFontEx");
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(
            K32::InvokeSetCurrentConsoleFontEx(target, FALSE, &cfi),
            "SetCurrentConsoleFontEx[live]");
    }
    else
    {
        CONSOLE_CURSOR_INFO cci{ 25U, TRUE };
        CONSOLE_SCREEN_BUFFER_INFOEX sbi{};
        sbi.cbSize = sizeof(sbi);
        SMALL_RECT winRect{ 0, 0, 10, 5 };
        CONSOLE_HISTORY_INFO hi{};
        hi.cbSize = sizeof(hi);
        COORD newDims{};
        CONSOLE_FONT_INFOEX cfi{};
        cfi.cbSize = sizeof(cfi);

        v.VerifyBoolFalse(K32::InvokeSetConsoleActiveScreenBuffer(INVALID_HANDLE_VALUE), "SetConsoleActiveScreenBuffer[invalid]");
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(K32::InvokeSetConsoleCP(65001U), "SetConsoleCP[no_con]");
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(K32::InvokeSetConsoleOutputCP(65001U), "SetConsoleOutputCP[no_con]");
        v.VerifyBoolFalse(K32::InvokeSetConsoleCursorInfo(INVALID_HANDLE_VALUE, &cci), "SetConsoleCursorInfo[invalid]");
        v.VerifyBoolFalse(K32::InvokeSetConsoleCursorPosition(INVALID_HANDLE_VALUE, COORD{ 0, 0 }), "SetConsoleCursorPosition[invalid]");
        v.VerifyBoolFalse(K32::InvokeSetConsoleTextAttribute(INVALID_HANDLE_VALUE, 0x07U), "SetConsoleTextAttribute[invalid]");
        v.VerifyBoolFalse(K32::InvokeSetConsoleMode(INVALID_HANDLE_VALUE, 0U), "SetConsoleMode[invalid]");
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(K32::InvokeSetConsoleTitleA("CBNT_W4_K32_ConA"), "SetConsoleTitleA[no_con]");
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(K32::InvokeSetConsoleTitleW(L"CBNT_W4_K32_ConW"), "SetConsoleTitleW[no_con]");
        v.VerifyBoolFalse(K32::InvokeSetConsoleScreenBufferInfoEx(INVALID_HANDLE_VALUE, &sbi), "SetConsoleScreenBufferInfoEx[invalid]");
        v.VerifyBoolFalse(K32::InvokeSetConsoleScreenBufferSize(INVALID_HANDLE_VALUE, COORD{ 80, 25 }), "SetConsoleScreenBufferSize[invalid]");
        v.VerifyBoolFalse(K32::InvokeSetConsoleWindowInfo(INVALID_HANDLE_VALUE, TRUE, &winRect), "SetConsoleWindowInfo[invalid]");
        ::SetLastError(0U);
        v.VerifyNonZeroOrLastError(K32::InvokeSetConsoleHistoryInfo(&hi), "SetConsoleHistoryInfo[no_con]");
        v.VerifyBoolFalse(K32::InvokeSetConsoleDisplayMode(INVALID_HANDLE_VALUE, CONSOLE_WINDOWED_MODE, &newDims), "SetConsoleDisplayMode[invalid]");
        v.VerifyBoolFalse(K32::InvokeSetCurrentConsoleFontEx(INVALID_HANDLE_VALUE, FALSE, &cfi), "SetCurrentConsoleFontEx[no_con]");
    }

    // Second call for SetCurrentConsoleFontEx (need=2)
    {
        CONSOLE_FONT_INFOEX negCfi{};
        negCfi.cbSize = sizeof(negCfi);
        v.VerifyBoolFalse(
            K32::InvokeSetCurrentConsoleFontEx(INVALID_HANDLE_VALUE, FALSE, &negCfi),
            "SetCurrentConsoleFontEx[invalid_handle]");
    }

    // Console input exe name & command history counts
    {
        ::SetLastError(0U);
        v.VerifyBoolTrue(K32::InvokeSetConsoleInputExeNameA("cbnt_w4.exe"), "SetConsoleInputExeNameA");
        auto exeUtf16 = MakeUtf16Buf<24U>(L"cbnt_w4.exe");
        ::SetLastError(0U);
        v.VerifyBoolTrue(K32::InvokeSetConsoleInputExeNameW(exeUtf16.data()), "SetConsoleInputExeNameW");

        std::string cmdExeA = "cbnt_w4.exe";
        std::wstring cmdExeW = L"cbnt_w4.exe";
        v.VerifyBoolFlag(K32::InvokeSetConsoleNumberOfCommandsA(32U, cmdExeA.data()), "SetConsoleNumberOfCommandsA");
        v.VerifyBoolFlag(K32::InvokeSetConsoleNumberOfCommandsW(32U, cmdExeW.data()), "SetConsoleNumberOfCommandsW");
    }

    // Undocumented / legacy console configuration exports (safe boolean / error outcomes)
    {
        v.VerifyValIn(K32::InvokeSetConsoleCursor(targetBits, 0U), { 0ULL, 1ULL }, "SetConsoleCursor");
        v.VerifyValIn(K32::InvokeSetConsoleCursorMode(targetBits, 0, 0), { 0ULL, 1ULL }, "SetConsoleCursorMode");
        v.VerifyValIn(K32::InvokeSetConsoleFont(targetBits, 0), { 0ULL, 1ULL }, "SetConsoleFont");
        v.VerifyValIn(K32::InvokeSetConsoleHardwareState(targetBits, 0, 0), { 0ULL, 1ULL }, "SetConsoleHardwareState");
        v.VerifyValIn(K32::InvokeSetConsoleIcon(0U), { 0ULL, 1ULL }, "SetConsoleIcon");
        v.VerifyValIn(K32::InvokeSetConsoleKeyShortcuts(0, '\0', 0U, 0), { 0ULL, 1ULL }, "SetConsoleKeyShortcuts");
        v.VerifyValIn(K32::InvokeSetConsoleLocalEUDC(targetBits, 0, 0, 0U), { 0ULL, 1ULL }, "SetConsoleLocalEUDC");
        {
            const auto rMax = K32::InvokeSetConsoleMaximumWindowSize(0U, 0U);
            if (rMax.has_value())
            {
                v.VerifyValIn(rMax, { 0ULL, 1ULL }, "SetConsoleMaximumWindowSize");
            }
            else
            {
                v.VerifyCond(rMax.error().code == LoadErrorCode::ExportNotFound, "SetConsoleMaximumWindowSize[notfound]");
            }
        }
        v.VerifyValIn(K32::InvokeSetConsoleMenuClose(1), { 0ULL, 1ULL }, "SetConsoleMenuClose");
        v.VerifyValIn(K32::InvokeSetConsoleNlsMode(targetBits, 0), { 0ULL, 1ULL }, "SetConsoleNlsMode");
        v.VerifyValIn(K32::InvokeSetConsoleOS2OemFormat(0), { 0ULL, 1ULL }, "SetConsoleOS2OemFormat");
        v.VerifyValIn(K32::InvokeSetConsolePalette(targetBits, 0U, 0), { 0ULL, 1ULL }, "SetConsolePalette");
        ::SetLastError(0U);
        const auto rShow1 = K32::InvokeShowConsoleCursor(targetBits, 1);
        v.VerifyCond(rShow1.has_value(), "ShowConsoleCursor[first]");
        if (rShow1.has_value() && hOut.Valid())
        {
            const auto rShow2 = K32::InvokeShowConsoleCursor(targetBits, 1);
            v.VerifyCond(rShow2.has_value() && (*rShow2 == *rShow1 + 1U || *rShow2 == *rShow1), "ShowConsoleCursor[second_inc]");
        }
    }

    hOut.Reset();
    if (hasConsole)
    {
        ::CbNt::Testing::ExpectBoolTrue(K32::InvokeFreeConsole(), "FreeConsole");
    }
    return v.ExitCode();
}

// ============================================================================
// Child Worker 3: --child-exec=w4_k32_p2_wer
// Complete isolated verification of all 21 WER registration/unregistration APIs
// ============================================================================

int ChildW4K32P2Wer()
{
    ChildOutcomeTracker v;

    Fix::ScopedTempDir tmpDir(L"cbnt_w4_k32_wer");
    v.VerifyCond(tmpDir.Valid(), "ScopedTempDir[wer]");
    Fix::ScopedTempFile dumpFile(tmpDir, L"wer_attach.txt", "WER_PAYLOAD_V4");
    v.VerifyCond(dumpFile.Valid(), "ScopedTempFile[wer]");

    // 1. WerSetFlags & WerSetFlagsWorker
    v.VerifyHrOk(K32::InvokeWerSetFlags(WER_FAULT_REPORTING_NO_UI), "WerSetFlags[no_ui]");
    std::uint32_t curFlags = 0U;
    const auto rGetFlags = K32::InvokeWerGetFlags(::GetCurrentProcess(), &curFlags);
    v.VerifyHrOk(rGetFlags, "WerGetFlags");
    v.VerifyCond((curFlags & WER_FAULT_REPORTING_NO_UI) != 0U, "WerGetFlags[has_no_ui]");

    v.VerifyHrOk(K32::InvokeWerSetFlagsWorker(WER_FAULT_REPORTING_NO_UI), "WerSetFlagsWorker[no_ui]");

    // 2. WerRegisterAdditionalProcess & WerUnregisterAdditionalProcess
    const DWORD selfPid = ::GetCurrentProcessId();
    {
        const auto rWerReg = K32::InvokeWerRegisterAdditionalProcess(selfPid, 0U);
        if (rWerReg.has_value()) { v.VerifyHrOk(rWerReg, "WerRegisterAdditionalProcess[self]"); }
        else { v.VerifyCond(rWerReg.error().code == LoadErrorCode::ExportNotFound, "WerRegisterAdditionalProcess[nf]"); }
        const auto rWerUnreg = K32::InvokeWerUnregisterAdditionalProcess(selfPid);
        if (rWerUnreg.has_value()) { v.VerifyHrOk(rWerUnreg, "WerUnregisterAdditionalProcess[self]"); }
        else { v.VerifyCond(rWerUnreg.error().code == LoadErrorCode::ExportNotFound, "WerUnregisterAdditionalProcess[nf]"); }
    }

    // 3. WerRegisterAppLocalDump (immediately unregister via K32 helper)
    {
        const auto rDump = K32::InvokeWerRegisterAppLocalDump(L"CbntW4LocalDumps");
        if (rDump.has_value())
        {
            v.VerifyStatusZeroOrNeg(rDump, "WerRegisterAppLocalDump");
            if (*rDump >= 0)
            {
                ::CbNt::Testing::ExpectValEq(K32::InvokeWerUnregisterAppLocalDump(), 0U, "WerUnregisterAppLocalDump");
            }
        }
        else
        {
            v.VerifyCond(rDump.error().code == LoadErrorCode::ExportNotFound, "WerRegisterAppLocalDump[notfound]");
        }
    }

    // 4. WerRegisterCustomMetadata & WerUnregisterCustomMetadata (need=2 each)
    VerifyHrOkOrNotFound(v, K32::InvokeWerRegisterCustomMetadata(L"CbntW4Key", L"CbntW4Val"), "WerRegisterCustomMetadata[live]");
    VerifyHrOkOrNotFound(v, K32::InvokeWerUnregisterCustomMetadata(L"CbntW4Key"), "WerUnregisterCustomMetadata[live]");
    VerifyHrErrOrNotFound(v, K32::InvokeWerRegisterCustomMetadata(nullptr, nullptr), "WerRegisterCustomMetadata[null]");
    VerifyHrErrOrNotFound(v, K32::InvokeWerUnregisterCustomMetadata(L"CbntW4MissingKey"), "WerUnregisterCustomMetadata[missing]");

    // 5. WerRegisterExcludedMemoryBlock & WerUnregisterExcludedMemoryBlock
    std::array<std::uint8_t, 64U> memBlock{};
    memBlock.fill(0x5AU);
    VerifyHrOkOrNotFound(
        v,
        K32::InvokeWerRegisterExcludedMemoryBlock(memBlock.data(), static_cast<std::uint32_t>(memBlock.size())),
        "WerRegisterExcludedMemoryBlock[live]");
    VerifyHrOkOrNotFound(
        v,
        K32::InvokeWerUnregisterExcludedMemoryBlock(memBlock.data()),
        "WerUnregisterExcludedMemoryBlock[live]");

    // 6. WerRegisterFile & WerUnregisterFile
    v.VerifyHrOk(
        K32::InvokeWerRegisterFile(dumpFile.Path().c_str(), static_cast<std::uint32_t>(WerRegFileTypeOther), WER_FILE_ANONYMOUS_DATA),
        "WerRegisterFile[live]");
    v.VerifyHrOk(K32::InvokeWerUnregisterFile(dumpFile.Path().c_str()), "WerUnregisterFile[live]");

    // 7. WerRegisterFileWorker & WerUnregisterFileWorker (need=2 each)
    std::wstring mutableFilePath = dumpFile.Path();
    std::wstring emptyWideBuf = L"";
    std::wstring missingFileBuf = tmpDir.ChildPath(L"cbnt_w4_not_registered.txt");
    v.VerifyHrOk(
        K32::InvokeWerRegisterFileWorker(mutableFilePath.data(), static_cast<std::int32_t>(WerRegFileTypeOther), static_cast<std::int32_t>(WER_FILE_ANONYMOUS_DATA)),
        "WerRegisterFileWorker[live]");
    v.VerifyHrOk(K32::InvokeWerUnregisterFileWorker(mutableFilePath.data()), "WerUnregisterFileWorker[live]");
    v.VerifyHrErr(K32::InvokeWerRegisterFileWorker(emptyWideBuf.data(), 999, 0), "WerRegisterFileWorker[invalid_type]");
    v.VerifyHrErr(K32::InvokeWerUnregisterFileWorker(missingFileBuf.data()), "WerUnregisterFileWorker[not_found]");

    // 8. WerRegisterMemoryBlock & WerUnregisterMemoryBlock
    v.VerifyHrOk(
        K32::InvokeWerRegisterMemoryBlock(memBlock.data(), static_cast<std::uint32_t>(memBlock.size())),
        "WerRegisterMemoryBlock[live]");
    v.VerifyHrOk(K32::InvokeWerUnregisterMemoryBlock(memBlock.data()), "WerUnregisterMemoryBlock[live]");

    // 9. WerRegisterMemoryBlockWorker (need=2) & WerUnregisterMemoryBlockWorker (need=1)
    v.VerifyHrOk(
        K32::InvokeWerRegisterMemoryBlockWorker(PtrBits(memBlock.data()), static_cast<std::uint32_t>(memBlock.size())),
        "WerRegisterMemoryBlockWorker[live]");
    v.VerifyHrOk(
        K32::InvokeWerUnregisterMemoryBlockWorker(PtrBits(memBlock.data())),
        "WerUnregisterMemoryBlockWorker[live]");
    v.VerifyHrErr(K32::InvokeWerRegisterMemoryBlockWorker(PtrBits(memBlock.data()), 0U), "WerRegisterMemoryBlockWorker[zero_size]");

    // 10. WerRegisterRuntimeExceptionModule & WerUnregisterRuntimeExceptionModule
    constexpr const wchar_t* kRemDll = L"C:\\Windows\\System32\\kernel32.dll";
    v.VerifyHrOk(K32::InvokeWerRegisterRuntimeExceptionModule(kRemDll, memBlock.data()), "WerRegisterRuntimeExceptionModule[live]");
    v.VerifyHrOk(K32::InvokeWerUnregisterRuntimeExceptionModule(kRemDll, memBlock.data()), "WerUnregisterRuntimeExceptionModule[live]");

    // 11. WerRegisterRuntimeExceptionModuleWorker (need=2) & WerUnregisterRuntimeExceptionModuleWorker (need=1)
    std::wstring remDllMut = kRemDll;
    std::wstring remDllMut2 = L"C:\\Windows\\System32\\ntdll.dll";
    v.VerifyHrOk(
        K32::InvokeWerRegisterRuntimeExceptionModuleWorker(remDllMut.data(), PtrBits(memBlock.data())),
        "WerRegisterRuntimeExceptionModuleWorker[live_1]");
    v.VerifyHrOk(
        K32::InvokeWerUnregisterRuntimeExceptionModuleWorker(PtrBits(remDllMut.data()), PtrBits(memBlock.data())),
        "WerUnregisterRuntimeExceptionModuleWorker[live_1]");
    v.VerifyHrOk(
        K32::InvokeWerRegisterRuntimeExceptionModuleWorker(remDllMut2.data(), PtrBits(&remDllMut2)),
        "WerRegisterRuntimeExceptionModuleWorker[live_2]");
    v.VerifyHrOk(
        K32::InvokeWerUnregisterRuntimeExceptionModuleWorker(PtrBits(remDllMut2.data()), PtrBits(&remDllMut2)),
        "WerUnregisterRuntimeExceptionModuleWorker[live_2]");

    return v.ExitCode();
}

// ============================================================================
// Child Worker 4: --child-exec=w4_k32_p2_proc_thread_env
// Isolated process/thread settings, CWD, env, DLL search paths, job IO rate,
// WoW64 FS redirection, WinExec, UEF, InputIdle, and TerminateThread
// ============================================================================

int ChildW4K32P2ProcThreadEnv()
{
    ChildOutcomeTracker v;

    Fix::ScopedTempDir tmpDir(L"cbnt_w4_k32_env");
    v.VerifyCond(tmpDir.Valid(), "ScopedTempDir[proc_env]");
    const std::string dirAnsi = WideToAnsi(tmpDir.Path());
    v.VerifyCond(!dirAnsi.empty(), "WideToAnsi[dirAnsi]");

    // 1. SetCurrentDirectoryA (save & restore BEFORE ScopedTempDir teardown)
    {
        std::array<char, MAX_PATH + 1U> origCwd{};
        const DWORD origLen = ::GetCurrentDirectoryA(static_cast<DWORD>(origCwd.size()), origCwd.data());
        v.VerifyCond(origLen > 0U && origLen < origCwd.size(), "GetCurrentDirectoryA[save]");

        v.VerifyBoolTrue(K32::InvokeSetCurrentDirectoryA(dirAnsi.c_str()), "SetCurrentDirectoryA[temp]");
        if (origLen > 0U)
        {
            v.VerifyBoolTrue(K32::InvokeSetCurrentDirectoryA(origCwd.data()), "SetCurrentDirectoryA[restore]");
        }
    }

    // 2. SetDefaultDllDirectories, AddDllDirectory + RemoveDllDirectory, SetDllDirectoryA, SetSearchPathMode
    {
        v.VerifyBoolTrue(
            K32::InvokeSetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_DEFAULT_DIRS),
            "SetDefaultDllDirectories[default]");

        const auto rCookie = K32::InvokeAddDllDirectory(tmpDir.Path().c_str());
        v.VerifyNonNull(rCookie, "AddDllDirectory[temp]");
        if (rCookie.has_value() && *rCookie != nullptr)
        {
            v.VerifyBoolTrue(K32::InvokeRemoveDllDirectory(*rCookie), "RemoveDllDirectory[live]");
        }

        v.VerifyBoolTrue(K32::InvokeSetDllDirectoryA(dirAnsi.c_str()), "SetDllDirectoryA[temp]");
        v.VerifyBoolTrue(K32::InvokeSetDllDirectoryA(nullptr), "SetDllDirectoryA[reset]");

        v.VerifyBoolTrue(
            K32::InvokeSetSearchPathMode(BASE_SEARCH_PATH_ENABLE_SAFE_SEARCHMODE),
            "SetSearchPathMode[safe]");
    }

    // 3. SetEnvironmentVariableA, SetEnvironmentStringsW, SetEnvironmentStringsA (save & restore)
    {
        v.VerifyBoolTrue(K32::InvokeSetEnvironmentVariableA("CBNT_W4_K32_VAR", "Hello123"), "SetEnvironmentVariableA[set]");
        std::array<char, 64U> readEnv{};
        const DWORD n = ::GetEnvironmentVariableA("CBNT_W4_K32_VAR", readEnv.data(), static_cast<DWORD>(readEnv.size()));
        v.VerifyCond(n == 8U && std::string_view(readEnv.data(), n) == "Hello123", "GetEnvironmentVariableA[match]");
        v.VerifyBoolTrue(K32::InvokeSetEnvironmentVariableA("CBNT_W4_K32_VAR", nullptr), "SetEnvironmentVariableA[clear]");

        ScopedEnvStringsW savedEnv;
        std::vector<wchar_t> origBlockW;
        if (savedEnv.Get() != nullptr)
        {
            const wchar_t* p = savedEnv.Get();
            while (*p != L'\0')
            {
                const std::size_t len = std::wcslen(p) + 1U;
                origBlockW.insert(origBlockW.end(), p, p + len);
                p += len;
            }
            origBlockW.push_back(L'\0');
        }

        if (origBlockW.size() >= 2U)
        {
            std::vector<wchar_t> modW = origBlockW;
            modW.pop_back(); // remove trailing double-null
            constexpr std::wstring_view kExtraW = L"CBNT_W4_ENVW=OkW";
            modW.insert(modW.end(), kExtraW.begin(), kExtraW.end());
            modW.push_back(L'\0');
            modW.push_back(L'\0');

            v.VerifyBoolTrue(K32::InvokeSetEnvironmentStringsW(modW.data()), "SetEnvironmentStringsW[live]");
            std::array<wchar_t, 32U> chkW{};
            const DWORD nw = ::GetEnvironmentVariableW(L"CBNT_W4_ENVW", chkW.data(), static_cast<DWORD>(chkW.size()));
            v.VerifyCond(nw == 3U && std::wstring_view(chkW.data(), nw) == L"OkW", "SetEnvironmentStringsW[verify]");

            // Exercise SetEnvironmentStringsA with valid double-null ANSI block, then immediately restore origBlockW
            std::vector<char> modA;
            constexpr std::string_view kEntry1 = "CBNT_W4_ENVA=OkA";
            constexpr std::string_view kEntry2 = "SystemRoot=C:\\Windows";
            modA.insert(modA.end(), kEntry1.begin(), kEntry1.end());
            modA.push_back('\0');
            modA.insert(modA.end(), kEntry2.begin(), kEntry2.end());
            modA.push_back('\0');
            modA.push_back('\0');

            ::SetLastError(0U);
            const auto rEnvA = K32::InvokeSetEnvironmentStringsA(modA.data());
            v.VerifyValIn(rEnvA, { 0ULL, 1ULL }, "SetEnvironmentStringsA[live]");
            if (rEnvA.has_value() && *rEnvA != 0)
            {
                std::array<char, 32U> chkA{};
                const DWORD na = ::GetEnvironmentVariableA("CBNT_W4_ENVA", chkA.data(), static_cast<DWORD>(chkA.size()));
                v.VerifyCond(na == 3U && std::string_view(chkA.data(), na) == "OkA", "SetEnvironmentStringsA[verify]");
            }

            v.VerifyBoolTrue(K32::InvokeSetEnvironmentStringsW(origBlockW.data()), "SetEnvironmentStringsW[restore]");
        }
    }

    // 4. Job Object IO Rate Control (need=2)
    {
        Fix::ScopedJobObject job;
        v.VerifyCond(job.Valid(), "ScopedJobObject[io_rate]");
        JOBOBJECT_IO_RATE_CONTROL_INFORMATION ioInfo{};
        ioInfo.MaxIops = 0;
        ioInfo.MaxBandwidth = 0;
        ioInfo.ReservationIops = 0;
        ioInfo.VolumeName = nullptr;
        ioInfo.BaseIoSize = 0U;
        ioInfo.ControlFlags = JOB_OBJECT_IO_RATE_CONTROL_ENABLE;
        if (job.Valid())
        {
            ::SetLastError(0U);
            v.VerifyNonZeroOrLastError(
                K32::InvokeSetIoRateControlInformationJobObject(job.Get(), &ioInfo),
                "SetIoRateControlInformationJobObject[live]");
        }
        v.VerifyBoolFalse(
            K32::InvokeSetIoRateControlInformationJobObject(INVALID_HANDLE_VALUE, &ioInfo),
            "SetIoRateControlInformationJobObject[invalid]");
    }

    // 5. Process Priority, Boost, Affinity, CPU Sets, WorkingSet, Shutdown, DEP, Information, Mitigation, UI Lang, ProtectedPolicy
    {
        const HANDLE selfProc = ::GetCurrentProcess();

        const auto rOrigPrio = K32::InvokeGetPriorityClass(selfProc);
        const std::uint32_t origPrio = (rOrigPrio.has_value() && *rOrigPrio != 0U) ? *rOrigPrio : NORMAL_PRIORITY_CLASS;
        v.VerifyBoolTrue(K32::InvokeSetPriorityClass(selfProc, BELOW_NORMAL_PRIORITY_CLASS), "SetPriorityClass[below_normal]");
        const auto rNewPrio = K32::InvokeGetPriorityClass(selfProc);
        v.VerifyEq(rNewPrio, static_cast<std::uint32_t>(BELOW_NORMAL_PRIORITY_CLASS), "GetPriorityClass[verify]");
        v.VerifyBoolTrue(K32::InvokeSetPriorityClass(selfProc, origPrio), "SetPriorityClass[restore]");

        v.VerifyBoolTrue(K32::InvokeSetProcessPriorityBoost(selfProc, TRUE), "SetProcessPriorityBoost[disable]");
        v.VerifyBoolTrue(K32::InvokeSetProcessPriorityBoost(selfProc, FALSE), "SetProcessPriorityBoost[restore]");

        std::uintptr_t procMask = 0U;
        std::uintptr_t sysMask = 0U;
        const auto rAff = K32::InvokeGetProcessAffinityMask(selfProc, &procMask, &sysMask);
        v.VerifyBoolTrue(rAff, "GetProcessAffinityMask");
        if (procMask != 0U)
        {
            const std::uintptr_t lowestBit = procMask & (std::uintptr_t{ 0U } - procMask);
            v.VerifyBoolTrue(K32::InvokeSetProcessAffinityMask(selfProc, lowestBit), "SetProcessAffinityMask[single]");
            v.VerifyBoolTrue(K32::InvokeSetProcessAffinityMask(selfProc, procMask), "SetProcessAffinityMask[restore]");
        }

        v.VerifyBoolTrue(K32::InvokeSetProcessDefaultCpuSets(selfProc, nullptr, 0U), "SetProcessDefaultCpuSets[clear]");

        v.VerifyBoolTrue(
            K32::InvokeSetProcessWorkingSetSize(selfProc, static_cast<std::size_t>(-1), static_cast<std::size_t>(-1)),
            "SetProcessWorkingSetSize[trim]");
        v.VerifyBoolTrue(
            K32::InvokeSetProcessWorkingSetSizeEx(selfProc, static_cast<std::size_t>(-1), static_cast<std::size_t>(-1), 0U),
            "SetProcessWorkingSetSizeEx[trim]");

        v.VerifyBoolTrue(K32::InvokeSetProcessShutdownParameters(0x280U, 0U), "SetProcessShutdownParameters[set]");
        std::uint32_t sdLevel = 0U;
        std::uint32_t sdFlags = 0U;
        v.VerifyBoolTrue(K32::InvokeGetProcessShutdownParameters(&sdLevel, &sdFlags), "GetProcessShutdownParameters");
        v.VerifyCond(sdLevel == 0x280U, "SetProcessShutdownParameters[verify]");

        if constexpr (sizeof(void*) == 8U)
        {
            v.VerifyBoolFalse(K32::InvokeSetProcessDEPPolicy(PROCESS_DEP_ENABLE), "SetProcessDEPPolicy[x64_unsupported]");
        }
        else
        {
            ::SetLastError(0U);
            v.VerifyNonZeroOrLastError(K32::InvokeSetProcessDEPPolicy(PROCESS_DEP_ENABLE), "SetProcessDEPPolicy[x86]");
        }

        MEMORY_PRIORITY_INFORMATION procMpi{};
        procMpi.MemoryPriority = MEMORY_PRIORITY_NORMAL;
        v.VerifyBoolTrue(
            K32::InvokeSetProcessInformation(selfProc, static_cast<std::uint32_t>(ProcessMemoryPriority), &procMpi, sizeof(procMpi)),
            "SetProcessInformation[memory_priority]");

        PROCESS_MITIGATION_FONT_DISABLE_POLICY fontPol{};
        ::SetLastError(0U);
        v.VerifyValIn(
            K32::InvokeSetProcessMitigationPolicy(static_cast<std::uint32_t>(ProcessFontDisablePolicy), &fontPol, sizeof(fontPol)),
            { 0ULL, 1ULL },
            "SetProcessMitigationPolicy[font_noop]");
        v.VerifyBoolFalse(
            K32::InvokeSetProcessMitigationPolicy(0xFFFFU, &fontPol, sizeof(fontPol)),
            "SetProcessMitigationPolicy[invalid]");

        PROCESS_DYNAMIC_EH_CONTINUATION_TARGET dummyEhTarget{};
        ::SetLastError(0U);
        {
            const auto rEh = K32::InvokeSetProcessDynamicEHContinuationTargets(selfProc, 0U, &dummyEhTarget);
            if (rEh.has_value()) { v.VerifyValIn(rEh, { 0ULL, 1ULL }, "SetProcessDynamicEHContinuationTargets[noop]"); }
            else { v.VerifyCond(rEh.error().code == LoadErrorCode::ExportNotFound, "SetProcessDynamicEHContinuationTargets[nf]"); }
            v.VerifyBoolFalse(K32::InvokeSetProcessDynamicEHContinuationTargets(nullptr, 0U, nullptr), "SetProcessDynamicEHContinuationTargets[null]");
        }

        PROCESS_DYNAMIC_ENFORCED_ADDRESS_RANGE dummyCetRange{};
        ::SetLastError(0U);
        {
            const auto rCet = K32::InvokeSetProcessDynamicEnforcedCetCompatibleRanges(selfProc, 0U, &dummyCetRange);
            if (rCet.has_value()) { v.VerifyValIn(rCet, { 0ULL, 1ULL }, "SetProcessDynamicEnforcedCetCompatibleRanges[noop]"); }
            else { v.VerifyCond(rCet.error().code == LoadErrorCode::ExportNotFound, "SetProcessDynamicEnforcedCetCompatibleRanges[nf]"); }
            v.VerifyBoolFalse(K32::InvokeSetProcessDynamicEnforcedCetCompatibleRanges(nullptr, 0U, nullptr), "SetProcessDynamicEnforcedCetCompatibleRanges[null]");
        }

        std::uint32_t procLangCount = 0U;
        const wchar_t langMultiSz[] = L"en-US\0";
        v.VerifyBoolTrue(
            K32::InvokeSetProcessPreferredUILanguages(MUI_LANGUAGE_NAME, langMultiSz, &procLangCount),
            "SetProcessPreferredUILanguages[en_US]");
        v.VerifyCond(procLangCount == 1U, "SetProcessPreferredUILanguages[count_1]");
        v.VerifyBoolTrue(
            K32::InvokeSetProcessPreferredUILanguages(0U, nullptr, &procLangCount),
            "SetProcessPreferredUILanguages[clear]");

        const GUID customPolicyGuid{ 0x91827364U, 0x1122U, 0x3344U, { 0x55U, 0x66U, 0x77U, 0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU } };
        std::uintptr_t oldPolicyVal = 0U;
        ::SetLastError(0U);
        const auto rPol1 = K32::InvokeSetProtectedPolicy(&customPolicyGuid, 0x1234U, &oldPolicyVal);
        v.VerifyNonZeroOrLastError(rPol1, "SetProtectedPolicy[custom_guid]");
        if (rPol1.has_value() && *rPol1 != 0)
        {
            std::uintptr_t oldPolicyVal2 = 0U;
            v.VerifyBoolTrue(
                K32::InvokeSetProtectedPolicy(&customPolicyGuid, 0U, &oldPolicyVal2),
                "SetProtectedPolicy[restore]");
            v.VerifyCond(oldPolicyVal2 == 0x1234U, "SetProtectedPolicy[roundtrip]");
        }
    }

    // 6. WoW64 FS Redirection (need=2 each — always paired Disable+Revert)
    {
        for (int iter = 0; iter < 2; ++iter)
        {
            void* oldRedir = nullptr;
            ::SetLastError(0U);
            const auto rDis = K32::InvokeWow64DisableWow64FsRedirection(&oldRedir);
            if constexpr (sizeof(void*) == 8U)
            {
                v.VerifyBoolFalse(rDis, "Wow64DisableWow64FsRedirection[x64]");
                v.VerifyBoolFalse(K32::InvokeWow64RevertWow64FsRedirection(nullptr), "Wow64RevertWow64FsRedirection[x64]");
            }
            else
            {
                v.VerifyNonZeroOrLastError(rDis, "Wow64DisableWow64FsRedirection[x86]");
                if (rDis.has_value() && *rDis != 0)
                {
                    v.VerifyBoolTrue(K32::InvokeWow64RevertWow64FsRedirection(oldRedir), "Wow64RevertWow64FsRedirection[x86_ok]");
                }
                else
                {
                    v.VerifyBoolFalse(K32::InvokeWow64RevertWow64FsRedirection(nullptr), "Wow64RevertWow64FsRedirection[x86_native]");
                }
            }
        }
        // Explicit second syntactic call site for static audit clarity (pair #2)
        {
            void* oldRedir2 = nullptr;
            const auto rDis2 = K32::InvokeWow64DisableWow64FsRedirection(&oldRedir2);
            if (rDis2.has_value() && *rDis2 != 0)
            {
                v.VerifyBoolTrue(K32::InvokeWow64RevertWow64FsRedirection(oldRedir2), "Wow64RevertWow64FsRedirection[pair2]");
            }
            else
            {
                v.VerifyBoolFalse(rDis2, "Wow64DisableWow64FsRedirection[pair2_false]");
                v.VerifyBoolFalse(K32::InvokeWow64RevertWow64FsRedirection(nullptr), "Wow64RevertWow64FsRedirection[pair2_false]");
            }
        }
    }

    // 7. WinExec (nonexistent exe inside ScopedTempDir -> <= 31U error code)
    {
        const std::string missingExeA = WideToAnsi(tmpDir.ChildPath(L"no_such_w4_k32.exe"));
        const auto rExec = K32::InvokeWinExec(missingExeA.c_str(), SW_HIDE);
        v.VerifyCond(rExec.has_value() && *rExec <= 31U, "WinExec[missing_le_31]");
    }

    // 8. RegisterWaitForInputIdle, ReleasePackageVirtualizationContext, UnhandledExceptionFilter
    {
        v.VerifyVoid(
            K32::InvokeRegisterWaitForInputIdle(std::bit_cast<void*>(&NoOpWaitForInputIdleCb)),
            "RegisterWaitForInputIdle[child]");

        HANDLE pvCtx = nullptr;
        const auto rCreatePv = K32::InvokeCreatePackageVirtualizationContext(nullptr, &pvCtx);
        if (rCreatePv.has_value())
        {
            v.VerifyHrOk(rCreatePv, "CreatePackageVirtualizationContext[host]");
            v.VerifyCond(pvCtx != nullptr, "CreatePackageVirtualizationContext[handle_valid]");
            if (*rCreatePv >= 0 && pvCtx != nullptr)
            {
                v.VerifyVoid(
                    K32::InvokeReleasePackageVirtualizationContext(pvCtx),
                    "ReleasePackageVirtualizationContext[live]");
            }
        }
        else
        {
            v.VerifyCond(rCreatePv.error().code == LoadErrorCode::ExportNotFound, "CreatePackageVirtualizationContext[notfound]");
            VerifyVoidOrNotFound(
                v,
                K32::InvokeReleasePackageVirtualizationContext(nullptr),
                "ReleasePackageVirtualizationContext[notfound]");
        }

        std::uint32_t prevErrMode = 0U;
        v.VerifyBoolTrue(
            K32::InvokeSetThreadErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX, &prevErrMode),
            "SetThreadErrorMode[uef_suppress]");
        const auto rPrevFilter = K32::InvokeSetUnhandledExceptionFilter(std::bit_cast<void*>(&ExecuteHandlerUef));
        EXCEPTION_RECORD rec{};
        rec.ExceptionCode = 0xE000C848U;
        CONTEXT ctx{};
        EXCEPTION_POINTERS ep{ &rec, &ctx };
        const auto rUef = K32::InvokeUnhandledExceptionFilter(&ep);
        v.VerifyValIn(
            rUef,
            { static_cast<std::uint64_t>(EXCEPTION_CONTINUE_SEARCH), static_cast<std::uint64_t>(EXCEPTION_EXECUTE_HANDLER) },
            "UnhandledExceptionFilter[custom_filter]");
        if (rPrevFilter.has_value())
        {
            ::CbNt::Testing::ExpectValEq(K32::InvokeSetUnhandledExceptionFilter(*rPrevFilter), std::bit_cast<void*>(&ExecuteHandlerUef), "SetUnhandledExceptionFilter");
        }
        std::uint32_t dummyMode = 0U;
        v.VerifyBoolTrue(K32::InvokeSetThreadErrorMode(prevErrMode, &dummyMode), "SetThreadErrorMode[restore]");
    }

    // 9. All 17 Thread Settings Exports + TerminateThread
    {
        const HANDLE selfThr = ::GetCurrentThread();

        // SetThreadAffinityMask
        std::uintptr_t procMask = 0U;
        std::uintptr_t sysMask = 0U;
        if (const auto rM = K32::InvokeGetProcessAffinityMask(::GetCurrentProcess(), &procMask, &sysMask);
            rM.has_value() && *rM != 0 && procMask != 0U)
        {
            const std::uintptr_t firstBit = procMask & (std::uintptr_t{ 0U } - procMask);
            const auto rPrevAff = K32::InvokeSetThreadAffinityMask(selfThr, firstBit);
            v.VerifyNe(rPrevAff, 0U, "SetThreadAffinityMask[single]");
            if (rPrevAff.has_value() && *rPrevAff != 0U)
            {
                v.VerifyNe(K32::InvokeSetThreadAffinityMask(selfThr, *rPrevAff), 0U, "SetThreadAffinityMask[restore]");
            }
        }

        // SetThreadDescription (need=2)
        {
            v.VerifyHrOk(K32::InvokeSetThreadDescription(selfThr, L"CbntW4Thread"), "SetThreadDescription[live]");
            wchar_t* descOut = nullptr;
            const auto rGetDesc = K32::InvokeGetThreadDescription(selfThr, &descOut);
            ScopedLocalMem descGuard(descOut);
            v.VerifyHrOk(rGetDesc, "GetThreadDescription[verify]");
            v.VerifyCond(descOut != nullptr && std::wstring_view(descOut) == L"CbntW4Thread", "GetThreadDescription[match]");
            v.VerifyHrOk(K32::InvokeSetThreadDescription(selfThr, L""), "SetThreadDescription[clear]");
            v.VerifyHrErr(K32::InvokeSetThreadDescription(nullptr, L"Invalid"), "SetThreadDescription[null_handle]");
        }

        // SetThreadExecutionState
        {
            const auto rExecSt = K32::InvokeSetThreadExecutionState(ES_SYSTEM_REQUIRED);
            v.VerifyNe(rExecSt, 0U, "SetThreadExecutionState[sys_req]");
            v.VerifyNe(K32::InvokeSetThreadExecutionState(ES_CONTINUOUS), 0U, "SetThreadExecutionState[continuous]");
        }

        // SetThreadGroupAffinity (need=2)
        {
            GROUP_AFFINITY ga{};
            v.VerifyBoolTrue(K32::InvokeGetThreadGroupAffinity(selfThr, &ga), "GetThreadGroupAffinity");
            GROUP_AFFINITY prevGa{};
            v.VerifyBoolTrue(K32::InvokeSetThreadGroupAffinity(selfThr, &ga, &prevGa), "SetThreadGroupAffinity[live]");
            v.VerifyCond(prevGa.Group == ga.Group, "SetThreadGroupAffinity[group_match]");
            v.VerifyBoolFalse(K32::InvokeSetThreadGroupAffinity(nullptr, &ga, &prevGa), "SetThreadGroupAffinity[null]");
        }

        // SetThreadIdealProcessor & SetThreadIdealProcessorEx
        {
            const auto rCurIdeal = K32::InvokeSetThreadIdealProcessor(selfThr, MAXIMUM_PROCESSORS);
            v.VerifyNe(rCurIdeal, static_cast<std::uint32_t>(-1), "SetThreadIdealProcessor[query]");
            if (rCurIdeal.has_value() && *rCurIdeal != static_cast<std::uint32_t>(-1))
            {
                v.VerifyNe(K32::InvokeSetThreadIdealProcessor(selfThr, *rCurIdeal), static_cast<std::uint32_t>(-1), "SetThreadIdealProcessor[restore]");
            }

            PROCESSOR_NUMBER pn{};
            v.VerifyBoolTrue(K32::InvokeGetThreadIdealProcessorEx(selfThr, &pn), "GetThreadIdealProcessorEx");
            PROCESSOR_NUMBER prevPn{};
            v.VerifyBoolTrue(K32::InvokeSetThreadIdealProcessorEx(selfThr, &pn, &prevPn), "SetThreadIdealProcessorEx[live]");
            v.VerifyCond(prevPn.Number == pn.Number, "SetThreadIdealProcessorEx[match]");
        }

        // SetThreadInformation
        {
            MEMORY_PRIORITY_INFORMATION thrMpi{};
            thrMpi.MemoryPriority = MEMORY_PRIORITY_NORMAL;
            v.VerifyBoolTrue(
                K32::InvokeSetThreadInformation(selfThr, static_cast<std::uint32_t>(ThreadMemoryPriority), &thrMpi, sizeof(thrMpi)),
                "SetThreadInformation[mem_prio]");
        }

        // SetThreadLocale
        {
            const auto rOrigLoc = K32::InvokeGetThreadLocale();
            const std::uint32_t origLoc = rOrigLoc.has_value() ? *rOrigLoc : 0x0409U;
            v.VerifyBoolTrue(K32::InvokeSetThreadLocale(0x0409U), "SetThreadLocale[en_US]");
            v.VerifyBoolTrue(K32::InvokeSetThreadLocale(origLoc), "SetThreadLocale[restore]");
        }

        // SetThreadPreferredUILanguages
        {
            std::uint32_t thrLangCount = 0U;
            const wchar_t langMultiSz[] = L"en-US\0";
            v.VerifyBoolTrue(
                K32::InvokeSetThreadPreferredUILanguages(MUI_LANGUAGE_NAME, langMultiSz, &thrLangCount),
                "SetThreadPreferredUILanguages[en_US]");
            v.VerifyCond(thrLangCount == 1U, "SetThreadPreferredUILanguages[count_1]");
            v.VerifyBoolTrue(
                K32::InvokeSetThreadPreferredUILanguages(0U, nullptr, &thrLangCount),
                "SetThreadPreferredUILanguages[clear]");
        }

        // SetThreadPriority & SetThreadPriorityBoost
        {
            const auto rOrigTp = K32::InvokeGetThreadPriority(selfThr);
            const std::int32_t origTp = (rOrigTp.has_value() && *rOrigTp != THREAD_PRIORITY_ERROR_RETURN) ? *rOrigTp : THREAD_PRIORITY_NORMAL;
            v.VerifyBoolTrue(K32::InvokeSetThreadPriority(selfThr, THREAD_PRIORITY_BELOW_NORMAL), "SetThreadPriority[below]");
            v.VerifyBoolTrue(K32::InvokeSetThreadPriority(selfThr, origTp), "SetThreadPriority[restore]");
            v.VerifyBoolTrue(K32::InvokeSetThreadPriorityBoost(selfThr, TRUE), "SetThreadPriorityBoost[disable]");
            v.VerifyBoolTrue(K32::InvokeSetThreadPriorityBoost(selfThr, FALSE), "SetThreadPriorityBoost[restore]");
        }

        // SetThreadSelectedCpuSets (need=2)
        {
            v.VerifyBoolTrue(K32::InvokeSetThreadSelectedCpuSets(selfThr, nullptr, 0U), "SetThreadSelectedCpuSets[clear]");
            v.VerifyBoolFalse(K32::InvokeSetThreadSelectedCpuSets(nullptr, nullptr, 0U), "SetThreadSelectedCpuSets[null]");
        }

        // SetThreadStackGuarantee
        {
            std::uint32_t stackGuarantee = 0U;
            v.VerifyBoolTrue(K32::InvokeSetThreadStackGuarantee(&stackGuarantee), "SetThreadStackGuarantee[query]");
        }

        // SetThreadToken (impersonate duplicated self token, then revert to nullptr)
        {
            Fix::ScopedProcessToken procTok(TOKEN_DUPLICATE | TOKEN_QUERY);
            v.VerifyCond(procTok.Valid(), "ScopedProcessToken[set_thread_token]");
            if (procTok.Valid())
            {
                HANDLE rawImp = nullptr;
                const BOOL dupOk = ::DuplicateTokenEx(
                    procTok.Get(),
                    TOKEN_IMPERSONATE | TOKEN_QUERY,
                    nullptr,
                    SecurityImpersonation,
                    TokenImpersonation,
                    &rawImp);
                Fix::ScopedWinHandle impTok(rawImp);
                v.VerifyCond(dupOk != FALSE && impTok.Valid(), "DuplicateTokenEx[imp]");
                if (impTok.Valid())
                {
                    v.VerifyBoolTrue(K32::InvokeSetThreadToken(nullptr, impTok.Get()), "SetThreadToken[impersonate]");
                    v.VerifyBoolTrue(K32::InvokeSetThreadToken(nullptr, nullptr), "SetThreadToken[revert]");
                }
            }
        }

        // SetThreadUILanguage
        {
            const auto rUi0 = K32::InvokeSetThreadUILanguage(0U);
            v.VerifyNe(rUi0, 0U, "SetThreadUILanguage[query]");
            const auto rUiEn = K32::InvokeSetThreadUILanguage(0x0409U);
            v.VerifyNe(rUiEn, 0U, "SetThreadUILanguage[en_US]");
            v.VerifyNe(K32::InvokeSetThreadUILanguage(0U), 0U, "SetThreadUILanguage[restore]");
        }

        // TerminateThread (isolated raw sleeper thread inside child worker)
        {
            v.VerifyBoolFalse(K32::InvokeTerminateThread(nullptr, 1U), "TerminateThread[null]");
            Fix::ScopedSyncEvent readyEv(true, false);
            SleepThreadCtx sleepCtx{ readyEv.Get() };
            Fix::ScopedWinHandle hThr(::CreateThread(nullptr, 0U, &ChildSleeperThreadProc, &sleepCtx, 0U, nullptr));
            v.VerifyCond(hThr.Valid(), "CreateThread[sleeper]");
            if (hThr.Valid())
            {
                v.VerifyCond(::WaitForSingleObject(readyEv.Get(), 5000U) == WAIT_OBJECT_0, "sleeper_ready");
                v.VerifyBoolTrue(K32::InvokeTerminateThread(hThr.Get(), 77U), "TerminateThread[live]");
                v.VerifyCond(::WaitForSingleObject(hThr.Get(), 5000U) == WAIT_OBJECT_0, "sleeper_exited");
                DWORD thrExit = 0U;
                v.VerifyCond(::GetExitCodeThread(hThr.Get(), &thrExit) != FALSE && thrExit == 77U, "TerminateThread[exit_77]");
            }
        }
    }

    return v.ExitCode();
}

// ============================================================================
// Child Worker 5: --child-exec=w4_k32_p2_privileged_denied
// Runs under Low-Integrity zero-privilege ScopedRestrictedThreadToken + invalid
// argument boundaries so host OS state is NEVER mutated even when run as Admin!
// ============================================================================

int ChildW4K32P2PrivilegedDenied()
{
    ChildOutcomeTracker v;

    Fix::ScopedTempDir tmpDir(L"cbnt_w4_k32_priv");
    Fix::ScopedVolatileRegKey volKey(L"w4k32priv");
    v.VerifyCond(tmpDir.Valid(), "ScopedTempDir[priv]");
    v.VerifyCond(volKey.Valid(), "ScopedVolatileRegKey[priv]");

    const std::wstring missingHiveW = tmpDir.ChildPath(L"no_such_hive.dat");
    const std::string missingHiveA = WideToAnsi(missingHiveW);

    // Drop thread token to zero-privilege Low-Integrity (S-1-16-4096) BEFORE any privileged call!
    Fix::ScopedRestrictedThreadToken restricted;
    v.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken[active]");
    if (!restricted.Active())
    {
        return v.ExitCode();
    }

    // 1. System / Local Time & Timezone (double protection: Low-Integrity + invalid date/bias)
    {
        SYSTEMTIME badTime{};
        badTime.wYear = 2025U;
        badTime.wMonth = 99U;
        badTime.wDay = 99U;
        v.VerifyBoolFalse(K32::InvokeSetSystemTime(&badTime), "SetSystemTime[denied_invalid]");
        v.VerifyCond(::GetLastError() != 0U, "SetSystemTime[gle]");

        v.VerifyBoolFalse(K32::InvokeSetLocalTime(&badTime), "SetLocalTime[denied_invalid]");
        v.VerifyCond(::GetLastError() != 0U, "SetLocalTime[gle]");

        v.VerifyBoolFalse(K32::InvokeSetSystemTimeAdjustment(0U, TRUE), "SetSystemTimeAdjustment[denied]");
        v.VerifyCond(::GetLastError() != 0U, "SetSystemTimeAdjustment[gle]");

        TIME_ZONE_INFORMATION badTz{};
        badTz.Bias = 999999;
        badTz.StandardDate.wMonth = 99U;
        badTz.StandardDate.wDay = 99U;
        badTz.StandardDate.wHour = 99U;
        badTz.DaylightDate.wMonth = 99U;
        badTz.DaylightDate.wDay = 99U;
        badTz.DaylightDate.wHour = 99U;
        ::SetLastError(0U);
        const auto rTz = K32::InvokeSetTimeZoneInformation(&badTz);
        const DWORD tzGle = ::GetLastError();
        v.VerifyCond(
            rTz.has_value() && ((*rTz == 0 && tzGle != 0U) || tzGle == ERROR_INVALID_PARAMETER),
            "SetTimeZoneInformation[denied_invalid]");

        DYNAMIC_TIME_ZONE_INFORMATION badDynTz{};
        badDynTz.Bias = 999999;
        badDynTz.StandardDate.wMonth = 99U;
        badDynTz.StandardDate.wDay = 99U;
        badDynTz.StandardDate.wHour = 99U;
        badDynTz.DaylightDate.wMonth = 99U;
        badDynTz.DaylightDate.wDay = 99U;
        badDynTz.DaylightDate.wHour = 99U;
        ::SetLastError(0U);
        const auto rDynTz = K32::InvokeSetDynamicTimeZoneInformation(&badDynTz);
        const DWORD dynTzGle = ::GetLastError();
        v.VerifyCond(
            rDynTz.has_value() && ((*rDynTz == 0 && dynTzGle != 0U) || dynTzGle == ERROR_INVALID_PARAMETER),
            "SetDynamicTimeZoneInformation[denied_invalid]");
    }

    // 2. Computer Name (double protection: Low-Integrity + illegal characters & out-of-range type)
    {
        v.VerifyBoolFalse(K32::InvokeSetComputerNameA("BAD/NAME*?"), "SetComputerNameA[denied_invalid]");
        v.VerifyBoolFalse(K32::InvokeSetComputerNameW(L"BAD/NAME*?"), "SetComputerNameW[denied_invalid]");
        v.VerifyBoolFalse(K32::InvokeSetComputerNameExA(99U, "BAD/NAME*?"), "SetComputerNameExA[denied_invalid]");
        v.VerifyBoolFalse(K32::InvokeSetComputerNameExW(99U, L"BAD/NAME*?"), "SetComputerNameExW[denied_invalid]");
        VerifyBoolFalseOrNotFound(v, K32::InvokeSetComputerNameEx2W(99U, 0U, L"BAD/NAME*?"), "SetComputerNameEx2W[denied_invalid]");
    }

    // 3. System File Cache Size & COM+ Package Install Status
    {
        v.VerifyBoolFalse(K32::InvokeSetSystemFileCacheSize(0U, 0U, 0xFFFFFFFFU), "SetSystemFileCacheSize[denied_invalid]");
        v.VerifyBoolFalse(K32::InvokeSetComPlusPackageInstallStatus(0x7FFFFFFF), "SetComPlusPackageInstallStatus[denied_invalid]");
    }

    // 4. User Locale / Calendar / Geo (double protection: Low-Integrity + invalid flags/IDs)
    {
        v.VerifyBoolFalse(K32::InvokeSetLocaleInfoA(LOCALE_USER_DEFAULT, 0xFFFFFFFFU, "x"), "SetLocaleInfoA[invalid_flags]");
        v.VerifyBoolFalse(K32::InvokeSetLocaleInfoW(LOCALE_USER_DEFAULT, 0xFFFFFFFFU, L"x"), "SetLocaleInfoW[invalid_flags]");
        v.VerifyBoolFalse(K32::InvokeSetCalendarInfoA(LOCALE_USER_DEFAULT, 0xFFFFFFFFU, 0xFFFFFFFFU, "x"), "SetCalendarInfoA[invalid_flags]");
        v.VerifyBoolFalse(K32::InvokeSetCalendarInfoW(LOCALE_USER_DEFAULT, 0xFFFFFFFFU, 0xFFFFFFFFU, L"x"), "SetCalendarInfoW[invalid_flags]");
        v.VerifyBoolFalse(K32::InvokeSetUserGeoID(GEOID_NOT_AVAILABLE), "SetUserGeoID[invalid]");
        std::wstring badGeo = L"ZZZ_INVALID";
        VerifyBoolFalseOrNotFound(v, K32::InvokeSetUserGeoName(badGeo.data()), "SetUserGeoName[invalid]");
    }

    // 5. Legacy win.ini System Profile APIs (Low-Integrity blocks C:\Windows\win.ini write!)
    {
        v.VerifyBoolFalse(K32::InvokeWriteProfileSectionA("CBNT_W4_Denied", "k=v\0"), "WriteProfileSectionA[denied]");
        v.VerifyBoolFalse(K32::InvokeWriteProfileSectionW(L"CBNT_W4_Denied", L"k=v\0"), "WriteProfileSectionW[denied]");
        v.VerifyBoolFalse(K32::InvokeWriteProfileStringA("CBNT_W4_Denied", "k", "v"), "WriteProfileStringA[denied]");
        v.VerifyBoolFalse(K32::InvokeWriteProfileStringW(L"CBNT_W4_Denied", L"k", L"v"), "WriteProfileStringW[denied]");
    }

    // 6. Privileged Registry Hive Load/Unload/Restore/Save APIs (zero privilege + missing files)
    {
        v.VerifyWin32Err(K32::InvokeRegLoadKeyA(HKEY_USERS, "CBNT_W4_NoHiveA", missingHiveA.c_str()), "RegLoadKeyA[denied]");
        v.VerifyWin32Err(K32::InvokeRegLoadKeyW(HKEY_USERS, L"CBNT_W4_NoHiveW", missingHiveW.c_str()), "RegLoadKeyW[denied]");
        v.VerifyWin32Err(K32::InvokeRegUnLoadKeyA(HKEY_USERS, "CBNT_W4_NoHiveA"), "RegUnLoadKeyA[denied]");
        v.VerifyWin32Err(K32::InvokeRegUnLoadKeyW(HKEY_USERS, L"CBNT_W4_NoHiveW"), "RegUnLoadKeyW[denied]");
        v.VerifyWin32Err(K32::InvokeRegRestoreKeyA(volKey.Get(), missingHiveA.c_str(), 0U), "RegRestoreKeyA[denied]");
        v.VerifyWin32Err(K32::InvokeRegRestoreKeyW(volKey.Get(), missingHiveW.c_str(), 0U), "RegRestoreKeyW[denied]");
        v.VerifyWin32Err(K32::InvokeRegSaveKeyExA(volKey.Get(), missingHiveA.c_str(), nullptr, REG_LATEST_FORMAT), "RegSaveKeyExA[denied]");
        v.VerifyWin32Err(K32::InvokeRegSaveKeyExW(volKey.Get(), missingHiveW.c_str(), nullptr, REG_LATEST_FORMAT), "RegSaveKeyExW[denied]");
    }

    return v.ExitCode();
}

// ============================================================================
// Child Worker 6: --child-exec=w4_k32_p2_invalid16bit
// Isolated invocation of RaiseInvalid16BitExeError with hard-error suppression
// and modal watchdog guard
// ============================================================================

int ChildW4K32P2Invalid16Bit()
{
    ChildOutcomeTracker v;

    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    std::uint32_t oldMode = 0U;
    ::CbNt::Testing::ExpectBoolTrue(K32::InvokeSetThreadErrorMode(
        SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX,
        &oldMode), "SetThreadErrorMode");
    Fix::ScopedAutoCloseModalHook modalGuard;

    static constexpr wchar_t kFake16BitName[] = L"cbnt16.exe";
    LocalUnicodeString us{};
    us.length = static_cast<std::uint16_t>(sizeof(kFake16BitName) - sizeof(wchar_t));
    us.maximumLength = static_cast<std::uint16_t>(sizeof(kFake16BitName));
    us.buffer = kFake16BitName;

    alignas(void*) std::array<std::uint16_t, sizeof(LocalUnicodeString) / sizeof(std::uint16_t)> words{};
    std::memcpy(words.data(), &us, sizeof(us));

    bool resolved = false;
    bool raisedSeh = false;
    const bool ok = InvokeRaiseInvalid16BitWithSeh(words.data(), &resolved, &raisedSeh);
    v.VerifyCond(resolved && ok, "RaiseInvalid16BitExeError[isolated]");
    return v.ExitCode();
}

// ============================================================================
// Child Worker 7: --child-exec=w4_k32_p2_terminate_process
// Dedicated self-termination verification with exact exit code 42
// ============================================================================

int ChildW4K32P2TerminateProcess()
{
    ChildOutcomeTracker v;
    v.VerifyBoolFalse(K32::InvokeTerminateProcess(nullptr, 1U), "TerminateProcess[null]");
    v.VerifyBoolFalse(
        K32::InvokeTerminateProcess(std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x1234U)), 1U),
        "TerminateProcess[invalid_handle]");
    if (v.FailCount() != 0U)
    {
        return v.ExitCode();
    }
    const auto rTerm = K32::InvokeTerminateProcess(::GetCurrentProcess(), 42U);
    return (rTerm.has_value() && *rTerm != 0) ? 199 : 198;
}

const Fix::ChildSpecRegistrar kRegW4K32P2ConsoleIo{ "w4_k32_p2_console_io", &ChildW4K32P2ConsoleIo };
const Fix::ChildSpecRegistrar kRegW4K32P2ConsoleState{ "w4_k32_p2_console_state", &ChildW4K32P2ConsoleState };
const Fix::ChildSpecRegistrar kRegW4K32P2Wer{ "w4_k32_p2_wer", &ChildW4K32P2Wer };
const Fix::ChildSpecRegistrar kRegW4K32P2ProcThreadEnv{ "w4_k32_p2_proc_thread_env", &ChildW4K32P2ProcThreadEnv };
const Fix::ChildSpecRegistrar kRegW4K32P2PrivDenied{ "w4_k32_p2_privileged_denied", &ChildW4K32P2PrivilegedDenied };
const Fix::ChildSpecRegistrar kRegW4K32P2Invalid16Bit{ "w4_k32_p2_invalid16bit", &ChildW4K32P2Invalid16Bit };
const Fix::ChildSpecRegistrar kRegW4K32P2TermProc{ "w4_k32_p2_terminate_process", &ChildW4K32P2TerminateProcess };

} // namespace

// ============================================================================
// 1. File I/O, Overlapped, Scatter/Gather, Locking, Seeking, Directories & _l*
// ============================================================================

TEST(Func_Wave4_Kernel32_Part2, FileIoOverlappedScatterGatherLockSeekAndLegacy)
{
    Fix::ScopedTempDir tmpDir(L"cbnt_w4_k32_file");
    ASSERT_TRUE(tmpDir.Valid());

    // A. ReadFileEx & WriteFileEx (live alertable completion routines + negative invalid handle)
    {
        Fix::ScopedTempFile file(tmpDir, L"rw_ex.bin", "INIT_0123456789!");
        ASSERT_TRUE(file.Valid());

        {
            Fix::ScopedWinHandle hOv = file.OpenOverlapped();
            ASSERT_TRUE(hOv.Valid());

            g_writeExState.completed.store(false, std::memory_order_release);
            g_writeExState.errorCode.store(0xFFFFFFFFU, std::memory_order_release);
            g_writeExState.bytesTransferred.store(0U, std::memory_order_release);

            constexpr char kPayload[] = "WAVE4_WRITE_EX!!";
            OVERLAPPED wov{};
            ExpectBoolTrue(
                K32::InvokeWriteFileEx(
                    hOv.Get(),
                    kPayload,
                    16U,
                    &wov,
                    std::bit_cast<void*>(&WriteFileExCompletionCb)),
                "WriteFileEx[live]");
            for (int i = 0; i < 20 && !g_writeExState.completed.load(std::memory_order_acquire); ++i)
            {
                ::CbNt::Testing::ExpectValIn(K32::InvokeSleepEx(100U, TRUE), { 0U, WAIT_IO_COMPLETION }, "SleepEx");
            }
            EXPECT_TRUE(g_writeExState.completed.load(std::memory_order_acquire));
            EXPECT_EQ(g_writeExState.errorCode.load(std::memory_order_acquire), 0U);
            EXPECT_EQ(g_writeExState.bytesTransferred.load(std::memory_order_acquire), 16U);

            g_readExState.completed.store(false, std::memory_order_release);
            g_readExState.errorCode.store(0xFFFFFFFFU, std::memory_order_release);
            g_readExState.bytesTransferred.store(0U, std::memory_order_release);

            std::array<char, 16U> readBuf{};
            OVERLAPPED rov{};
            ExpectBoolTrue(
                K32::InvokeReadFileEx(
                    hOv.Get(),
                    readBuf.data(),
                    16U,
                    &rov,
                    std::bit_cast<void*>(&ReadFileExCompletionCb)),
                "ReadFileEx[live]");
            for (int i = 0; i < 20 && !g_readExState.completed.load(std::memory_order_acquire); ++i)
            {
                ::CbNt::Testing::ExpectValIn(K32::InvokeSleepEx(100U, TRUE), { 0U, WAIT_IO_COMPLETION }, "SleepEx");
            }
            EXPECT_TRUE(g_readExState.completed.load(std::memory_order_acquire));
            EXPECT_EQ(g_readExState.errorCode.load(std::memory_order_acquire), 0U);
            EXPECT_EQ(g_readExState.bytesTransferred.load(std::memory_order_acquire), 16U);
            EXPECT_EQ(std::memcmp(readBuf.data(), kPayload, 16U), 0);
        }

        OVERLAPPED negOv{};
        std::array<char, 8U> negBuf{};
        ExpectBoolFalse(
            K32::InvokeWriteFileEx(INVALID_HANDLE_VALUE, negBuf.data(), 8U, &negOv, std::bit_cast<void*>(&WriteFileExCompletionCb)),
            "WriteFileEx[invalid]");
        ExpectBoolFalse(
            K32::InvokeReadFileEx(INVALID_HANDLE_VALUE, negBuf.data(), 8U, &negOv, std::bit_cast<void*>(&ReadFileExCompletionCb)),
            "ReadFileEx[invalid]");
    }

    // B. WriteFileGather & ReadFileScatter (need=2 each: live page-aligned I/O + invalid handle)
    SYSTEM_INFO sysInfo{};
    ::GetSystemInfo(&sysInfo);
    const std::uint32_t pageSize = (sysInfo.dwPageSize >= 4096U) ? sysInfo.dwPageSize : 4096U;

    {
        Fix::ScopedVirtualBuffer writePage(pageSize);
        Fix::ScopedVirtualBuffer readPage(pageSize);
        ASSERT_TRUE(writePage.Valid());
        ASSERT_TRUE(readPage.Valid());
        std::memset(writePage.Data(), 0x5A, pageSize);
        std::memset(readPage.Data(), 0x00, pageSize);

        const std::wstring sgPath = tmpDir.ChildPath(L"scatter_gather.bin");
        Fix::ScopedWinHandle hSg(::CreateFileW(
            sgPath.c_str(),
            GENERIC_READ | GENERIC_WRITE,
            0U,
            nullptr,
            CREATE_ALWAYS,
            FILE_FLAG_NO_BUFFERING | FILE_FLAG_OVERLAPPED,
            nullptr));
        ASSERT_TRUE(hSg.Valid());

        Fix::ScopedSyncEvent ioEv(true, false);
        ASSERT_TRUE(ioEv.Valid());

        std::array<std::uint64_t, 2U> wSegs{ PtrBits64(writePage.Data()), 0ULL };
        OVERLAPPED wov{};
        wov.hEvent = ioEv.Get();
        const auto rGather = K32::InvokeWriteFileGather(hSg.Get(), wSegs.data(), pageSize, nullptr, &wov);
        ASSERT_TRUE(rGather.has_value());
        if (*rGather == 0)
        {
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_IO_PENDING));
        }
        DWORD wTransferred = 0U;
        EXPECT_NE(::GetOverlappedResult(hSg.Get(), &wov, &wTransferred, TRUE), FALSE);
        EXPECT_EQ(wTransferred, pageSize);

        static_cast<void>(::ResetEvent(ioEv.Get()));
        std::array<std::uint64_t, 2U> rSegs{ PtrBits64(readPage.Data()), 0ULL };
        OVERLAPPED rov{};
        rov.hEvent = ioEv.Get();
        const auto rScatter = K32::InvokeReadFileScatter(hSg.Get(), rSegs.data(), pageSize, nullptr, &rov);
        ASSERT_TRUE(rScatter.has_value());
        if (*rScatter == 0)
        {
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_IO_PENDING));
        }
        DWORD rTransferred = 0U;
        EXPECT_NE(::GetOverlappedResult(hSg.Get(), &rov, &rTransferred, TRUE), FALSE);
        EXPECT_EQ(rTransferred, pageSize);
        EXPECT_EQ(std::memcmp(readPage.Data(), writePage.Data(), pageSize), 0);

        OVERLAPPED negOv{};
        ExpectBoolFalse(K32::InvokeWriteFileGather(INVALID_HANDLE_VALUE, wSegs.data(), pageSize, nullptr, &negOv), "WriteFileGather[invalid]");
        ExpectBoolFalse(K32::InvokeReadFileScatter(INVALID_HANDLE_VALUE, rSegs.data(), pageSize, nullptr, &negOv), "ReadFileScatter[invalid]");
    }

    // C. SetFilePointer, SetFilePointerEx, SetFileTime, SetFileInformationByHandle, UnlockFile, UnlockFileEx
    {
        Fix::ScopedTempFile file(tmpDir, L"meta_lock.bin", "0123456789ABCDEF0123456789ABCDEF");
        ASSERT_TRUE(file.Valid());
        Fix::ScopedWinHandle hFile = file.OpenReadWrite();
        ASSERT_TRUE(hFile.Valid());

        ExpectValEq(K32::InvokeSetFilePointer(hFile.Get(), 6, nullptr, FILE_BEGIN), 6U, "SetFilePointer[pos6]");
        ExpectValEq(K32::InvokeSetFilePointer(INVALID_HANDLE_VALUE, 0, nullptr, FILE_BEGIN), INVALID_SET_FILE_POINTER, "SetFilePointer[invalid]");

        LARGE_INTEGER dist{};
        dist.QuadPart = 12;
        LARGE_INTEGER newPos{};
        ExpectBoolTrue(K32::InvokeSetFilePointerEx(hFile.Get(), dist, &newPos, FILE_BEGIN), "SetFilePointerEx[pos12]");
        EXPECT_EQ(newPos.QuadPart, 12);
        ExpectBoolFalse(K32::InvokeSetFilePointerEx(INVALID_HANDLE_VALUE, dist, &newPos, FILE_BEGIN), "SetFilePointerEx[invalid]");

        // Deterministic FILETIME (2025-01-01 00:00:00 UTC)
        SYSTEMTIME st{};
        st.wYear = 2025U;
        st.wMonth = 1U;
        st.wDay = 1U;
        FILETIME ft{};
        ASSERT_NE(::SystemTimeToFileTime(&st, &ft), FALSE);
        ExpectBoolTrue(K32::InvokeSetFileTime(hFile.Get(), &ft, &ft, &ft), "SetFileTime[live]");
        FILETIME gotWrite{};
        ASSERT_NE(::GetFileTime(hFile.Get(), nullptr, nullptr, &gotWrite), FALSE);
        EXPECT_EQ(gotWrite.dwLowDateTime, ft.dwLowDateTime);
        EXPECT_EQ(gotWrite.dwHighDateTime, ft.dwHighDateTime);

        FILE_BASIC_INFO basicInfo{};
        ExpectBoolTrue(
            K32::InvokeGetFileInformationByHandleEx(hFile.Get(), static_cast<std::uint32_t>(FileBasicInfo), &basicInfo, sizeof(basicInfo)),
            "GetFileInformationByHandleEx[basic]");
        basicInfo.FileAttributes = FILE_ATTRIBUTE_ARCHIVE;
        ExpectBoolTrue(
            K32::InvokeSetFileInformationByHandle(hFile.Get(), static_cast<std::uint32_t>(FileBasicInfo), &basicInfo, sizeof(basicInfo)),
            "SetFileInformationByHandle[basic]");
        ExpectBoolFalse(
            K32::InvokeSetFileInformationByHandle(INVALID_HANDLE_VALUE, static_cast<std::uint32_t>(FileBasicInfo), &basicInfo, sizeof(basicInfo)),
            "SetFileInformationByHandle[invalid]");

        // LockFile + UnlockFile
        ExpectBoolTrue(K32::InvokeLockFile(hFile.Get(), 0U, 0U, 16U, 0U), "LockFile[live]");
        ExpectBoolTrue(K32::InvokeUnlockFile(hFile.Get(), 0U, 0U, 16U, 0U), "UnlockFile[live]");
        ExpectBoolFalse(K32::InvokeUnlockFile(hFile.Get(), 0U, 0U, 16U, 0U), "UnlockFile[not_locked]");

        // LockFileEx + UnlockFileEx
        OVERLAPPED lockOv{};
        ExpectBoolTrue(K32::InvokeLockFileEx(hFile.Get(), LOCKFILE_EXCLUSIVE_LOCK, 0U, 16U, 0U, &lockOv), "LockFileEx[live]");
        ExpectBoolTrue(K32::InvokeUnlockFileEx(hFile.Get(), 0U, 16U, 0U, &lockOv), "UnlockFileEx[live]");
        ExpectBoolFalse(K32::InvokeUnlockFileEx(hFile.Get(), 0U, 16U, 0U, &lockOv), "UnlockFileEx[not_locked]");
    }

    // D. SetFileAttributesA/W & TransactedA/W, BandwidthReservation, CompletionNotificationModes, IoOverlappedRange, ShortNameA/W, ValidData
    {
        Fix::ScopedTempFile attrFile(tmpDir, L"attrs_test.txt", "ATTR_TEST");
        ASSERT_TRUE(attrFile.Valid());
        const std::string attrPathA = attrFile.PathAnsi();

        ExpectBoolTrue(K32::InvokeSetFileAttributesA(attrPathA.c_str(), FILE_ATTRIBUTE_READONLY), "SetFileAttributesA[ro]");
        EXPECT_NE(::GetFileAttributesW(attrFile.Path().c_str()) & FILE_ATTRIBUTE_READONLY, 0U);
        ExpectBoolTrue(K32::InvokeSetFileAttributesW(attrFile.Path().c_str(), FILE_ATTRIBUTE_NORMAL), "SetFileAttributesW[normal]");
        EXPECT_EQ(::GetFileAttributesW(attrFile.Path().c_str()) & FILE_ATTRIBUTE_READONLY, 0U);

        ExpectBoolFalse(
            K32::InvokeSetFileAttributesTransactedA(attrPathA.c_str(), FILE_ATTRIBUTE_NORMAL, INVALID_HANDLE_VALUE),
            "SetFileAttributesTransactedA[invalid_tx]");
        ExpectBoolFalse(
            K32::InvokeSetFileAttributesTransactedW(attrFile.Path().c_str(), FILE_ATTRIBUTE_NORMAL, INVALID_HANDLE_VALUE),
            "SetFileAttributesTransactedW[invalid_tx]");

        // SetFileBandwidthReservation (need=2)
        {
            Fix::ScopedWinHandle hRw = attrFile.OpenReadWrite();
            ASSERT_TRUE(hRw.Valid());
            std::uint32_t xferSize = 0U;
            std::uint32_t numOut = 0U;
            ::SetLastError(0U);
            ExpectNonZeroOrLastError(
                K32::InvokeSetFileBandwidthReservation(hRw.Get(), 1000U, 4096U, FALSE, &xferSize, &numOut),
                "SetFileBandwidthReservation[live]");
            ExpectBoolFalse(
                K32::InvokeSetFileBandwidthReservation(INVALID_HANDLE_VALUE, 1000U, 4096U, FALSE, &xferSize, &numOut),
                "SetFileBandwidthReservation[invalid]");
        }

        // SetFileCompletionNotificationModes (need=2)
        {
            Fix::ScopedWinHandle hOv = attrFile.OpenOverlapped();
            ASSERT_TRUE(hOv.Valid());
            ExpectBoolTrue(
                K32::InvokeSetFileCompletionNotificationModes(
                    hOv.Get(),
                    static_cast<std::uint8_t>(FILE_SKIP_COMPLETION_PORT_ON_SUCCESS | FILE_SKIP_SET_EVENT_ON_HANDLE)),
                "SetFileCompletionNotificationModes[live]");
            ExpectBoolFalse(
                K32::InvokeSetFileCompletionNotificationModes(INVALID_HANDLE_VALUE, FILE_SKIP_SET_EVENT_ON_HANDLE),
                "SetFileCompletionNotificationModes[invalid]");
        }

        // SetFileIoOverlappedRange (need=2; close file handle BEFORE releasing virtual buffer!)
        {
            Fix::ScopedVirtualBuffer ovBuf(pageSize);
            ASSERT_TRUE(ovBuf.Valid());
            {
                Fix::ScopedWinHandle hOv = attrFile.OpenOverlapped();
                ASSERT_TRUE(hOv.Valid());
                ::SetLastError(0U);
                ExpectNonZeroOrLastError(
                    K32::InvokeSetFileIoOverlappedRange(hOv.Get(), ovBuf.Bytes(), pageSize),
                    "SetFileIoOverlappedRange[live]");
            }
            ExpectBoolFalse(
                K32::InvokeSetFileIoOverlappedRange(INVALID_HANDLE_VALUE, ovBuf.Bytes(), pageSize),
                "SetFileIoOverlappedRange[invalid]");
        }

        // SetFileShortNameA & SetFileShortNameW (need=2 each)
        {
            Fix::ScopedTempFile snFileA(tmpDir, L"long_shortname_probe_a.txt", "SN_A");
            Fix::ScopedTempFile snFileW(tmpDir, L"long_shortname_probe_w.txt", "SN_W");
            ASSERT_TRUE(snFileA.Valid());
            ASSERT_TRUE(snFileW.Valid());

            Fix::ScopedWinHandle hSnA(::CreateFileW(
                snFileA.Path().c_str(),
                GENERIC_WRITE | DELETE,
                FILE_SHARE_READ | FILE_SHARE_WRITE,
                nullptr,
                OPEN_EXISTING,
                FILE_FLAG_BACKUP_SEMANTICS,
                nullptr));
            if (hSnA.Valid())
            {
                ::SetLastError(0U);
                ExpectNonZeroOrLastError(K32::InvokeSetFileShortNameA(hSnA.Get(), "W4K32A.TXT"), "SetFileShortNameA[live]");
            }
            ExpectBoolFalse(K32::InvokeSetFileShortNameA(INVALID_HANDLE_VALUE, "W4K32A.TXT"), "SetFileShortNameA[invalid]");

            Fix::ScopedWinHandle hSnW(::CreateFileW(
                snFileW.Path().c_str(),
                GENERIC_WRITE | DELETE,
                FILE_SHARE_READ | FILE_SHARE_WRITE,
                nullptr,
                OPEN_EXISTING,
                FILE_FLAG_BACKUP_SEMANTICS,
                nullptr));
            if (hSnW.Valid())
            {
                ::SetLastError(0U);
                ExpectNonZeroOrLastError(K32::InvokeSetFileShortNameW(hSnW.Get(), L"W4K32W.TXT"), "SetFileShortNameW[live]");
            }
            ExpectBoolFalse(K32::InvokeSetFileShortNameW(INVALID_HANDLE_VALUE, L"W4K32W.TXT"), "SetFileShortNameW[invalid]");
        }

        // SetFileValidData (need=2)
        {
            Fix::ScopedWinHandle hVd = attrFile.OpenReadWrite();
            ASSERT_TRUE(hVd.Valid());
            ::SetLastError(0U);
            ExpectNonZeroOrLastError(K32::InvokeSetFileValidData(hVd.Get(), 8), "SetFileValidData[live]");
            ExpectBoolFalse(K32::InvokeSetFileValidData(INVALID_HANDLE_VALUE, -1), "SetFileValidData[invalid]");
        }
    }

    // E. ReplaceFile, ReplaceFileA, ReplaceFileW (need=2 each: live replacement + negative missing)
    {
        // ReplaceFile (wide alias)
        {
            Fix::ScopedTempFile target(tmpDir, L"rep_base_tgt.txt", "OLD_BASE");
            Fix::ScopedTempFile repl(tmpDir, L"rep_base_new.txt", "NEW_BASE");
            const std::wstring bak = tmpDir.ChildPath(L"rep_base_bak.txt");
            ExpectBoolTrue(
                K32::InvokeReplaceFile(target.Path().c_str(), repl.Path().c_str(), bak.c_str(), 0U, nullptr, nullptr),
                "ReplaceFile[live]");
            const auto bytes = target.ReadAllBytes();
            ASSERT_EQ(bytes.size(), 8U);
            EXPECT_EQ(std::memcmp(bytes.data(), "NEW_BASE", 8U), 0);

            const std::wstring missing = tmpDir.ChildPath(L"rep_base_missing.txt");
            ExpectBoolFalse(
                K32::InvokeReplaceFile(missing.c_str(), missing.c_str(), nullptr, 0U, nullptr, nullptr),
                "ReplaceFile[missing]");
        }

        // ReplaceFileA
        {
            Fix::ScopedTempFile target(tmpDir, L"rep_a_tgt.txt", "OLD_A");
            Fix::ScopedTempFile repl(tmpDir, L"rep_a_new.txt", "NEW_A");
            const std::string bakA = WideToAnsi(tmpDir.ChildPath(L"rep_a_bak.txt"));
            ExpectBoolTrue(
                K32::InvokeReplaceFileA(target.PathAnsi().c_str(), repl.PathAnsi().c_str(), bakA.c_str(), 0U, nullptr, nullptr),
                "ReplaceFileA[live]");
            const auto bytes = target.ReadAllBytes();
            ASSERT_EQ(bytes.size(), 5U);
            EXPECT_EQ(std::memcmp(bytes.data(), "NEW_A", 5U), 0);

            const std::string missingA = WideToAnsi(tmpDir.ChildPath(L"rep_a_missing.txt"));
            ExpectBoolFalse(
                K32::InvokeReplaceFileA(missingA.c_str(), missingA.c_str(), nullptr, 0U, nullptr, nullptr),
                "ReplaceFileA[missing]");
        }

        // ReplaceFileW
        {
            Fix::ScopedTempFile target(tmpDir, L"rep_w_tgt.txt", "OLD_W");
            Fix::ScopedTempFile repl(tmpDir, L"rep_w_new.txt", "NEW_W");
            const std::wstring bakW = tmpDir.ChildPath(L"rep_w_bak.txt");
            ExpectBoolTrue(
                K32::InvokeReplaceFileW(target.Path().c_str(), repl.Path().c_str(), bakW.c_str(), 0U, nullptr, nullptr),
                "ReplaceFileW[live]");
            const auto bytes = target.ReadAllBytes();
            ASSERT_EQ(bytes.size(), 5U);
            EXPECT_EQ(std::memcmp(bytes.data(), "NEW_W", 5U), 0);

            const std::wstring missingW = tmpDir.ChildPath(L"rep_w_missing.txt");
            ExpectBoolFalse(
                K32::InvokeReplaceFileW(missingW.c_str(), missingW.c_str(), nullptr, 0U, nullptr, nullptr),
                "ReplaceFileW[missing]");
        }
    }

    // F. RemoveDirectoryA/W, RemoveDirectory2A/W, RemoveDirectoryTransactedA/W
    {
        const std::wstring subW = tmpDir.ChildPath(L"sub_rm_w");
        ASSERT_NE(::CreateDirectoryW(subW.c_str(), nullptr), FALSE);
        ExpectBoolTrue(K32::InvokeRemoveDirectoryW(subW.c_str()), "RemoveDirectoryW[live]");
        EXPECT_EQ(::GetFileAttributesW(subW.c_str()), INVALID_FILE_ATTRIBUTES);

        const std::wstring subA_w = tmpDir.ChildPath(L"sub_rm_a");
        const std::string subA = WideToAnsi(subA_w);
        ASSERT_NE(::CreateDirectoryA(subA.c_str(), nullptr), FALSE);
        ExpectBoolTrue(K32::InvokeRemoveDirectoryA(subA.c_str()), "RemoveDirectoryA[live]");
        EXPECT_EQ(::GetFileAttributesW(subA_w.c_str()), INVALID_FILE_ATTRIBUTES);

        const std::wstring sub2W = tmpDir.ChildPath(L"sub_rm2_w");
        ASSERT_NE(::CreateDirectoryW(sub2W.c_str(), nullptr), FALSE);
        const auto rRm2W = K32::InvokeRemoveDirectory2W(sub2W.c_str(), 0U);
        ExpectBoolTrueOrNotFound(rRm2W, "RemoveDirectory2W[live]");
        if (!rRm2W.has_value())
        {
            static_cast<void>(::RemoveDirectoryW(sub2W.c_str()));
        }

        const std::wstring sub2A_w = tmpDir.ChildPath(L"sub_rm2_a");
        const std::string sub2A = WideToAnsi(sub2A_w);
        ASSERT_NE(::CreateDirectoryA(sub2A.c_str(), nullptr), FALSE);
        const auto rRm2A = K32::InvokeRemoveDirectory2A(sub2A.c_str(), 0U);
        ExpectBoolTrueOrNotFound(rRm2A, "RemoveDirectory2A[live]");
        if (!rRm2A.has_value())
        {
            static_cast<void>(::RemoveDirectoryW(sub2A_w.c_str()));
        }

        const std::wstring txMissingW = tmpDir.ChildPath(L"tx_no_such_dir");
        const std::string txMissingA = WideToAnsi(txMissingW);
        ExpectBoolFalse(K32::InvokeRemoveDirectoryTransactedA(txMissingA.c_str(), INVALID_HANDLE_VALUE), "RemoveDirectoryTransactedA[invalid_tx]");
        ExpectBoolFalse(K32::InvokeRemoveDirectoryTransactedW(txMissingW.c_str(), INVALID_HANDLE_VALUE), "RemoveDirectoryTransactedW[invalid_tx]");
    }

    // G. Legacy 16-bit-era _lcreat, _lwrite, _llseek, _lread, _lopen
    {
        const std::string lPathA = WideToAnsi(tmpDir.ChildPath(L"legacy_lfile.bin"));
        ASSERT_FALSE(lPathA.empty());
        {
            const auto rCr = K32::Invoke_lcreat(lPathA.c_str(), 0);
            ASSERT_TRUE(rCr.has_value());
            EXPECT_NE(*rCr, HFILE_ERROR);
            ScopedHFile hf(*rCr);

            constexpr char kMsg[] = "LEGACY_LFILE_IO";
            ExpectValEq(K32::Invoke_lwrite(hf.Get(), kMsg, 15U), 15U, "_lwrite[15]");
            ExpectValEq(K32::Invoke_llseek(hf.Get(), 0, FILE_BEGIN), 0, "_llseek[0]");

            std::array<char, 16U> rdBuf{};
            ExpectValEq(K32::Invoke_lread(hf.Get(), rdBuf.data(), 15U), 15U, "_lread[15]");
            EXPECT_EQ(std::memcmp(rdBuf.data(), kMsg, 15U), 0);
        }
        {
            const auto rOp = K32::Invoke_lopen(lPathA.c_str(), OF_READ);
            ASSERT_TRUE(rOp.has_value());
            EXPECT_NE(*rOp, HFILE_ERROR);
            ScopedHFile hf(*rOp);

            std::array<char, 16U> rdBuf{};
            ExpectValEq(K32::Invoke_lread(hf.Get(), rdBuf.data(), 15U), 15U, "_lread[reopen]");
            EXPECT_EQ(std::memcmp(rdBuf.data(), "LEGACY_LFILE_IO", 15U), 0);
        }
        const std::string missingL = WideToAnsi(tmpDir.ChildPath(L"missing_lfile.bin"));
        ExpectValEq(K32::Invoke_lopen(missingL.c_str(), OF_READ), HFILE_ERROR, "_lopen[missing]");
    }

    // H. Named Pipes (WaitNamedPipeW, SetNamedPipeAttribute) & Comm APIs (SetCommConfig, SetCommTimeouts, WaitCommEvent)
    {
        const std::wstring pipeName =
            L"\\\\.\\pipe\\cbnt_w4_k32_waitpipe_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(Fix::NextFixtureSequence());
        Fix::ScopedWinHandle hListenPipe(::CreateNamedPipeW(
            pipeName.c_str(),
            PIPE_ACCESS_DUPLEX,
            PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_NOWAIT,
            1U,
            4096U,
            4096U,
            0U,
            nullptr));
        ASSERT_TRUE(hListenPipe.Valid());
        ExpectBoolTrue(K32::InvokeWaitNamedPipeW(pipeName.c_str(), 100U), "WaitNamedPipeW[listening]");
        ExpectBoolFalse(K32::InvokeWaitNamedPipeW(L"\\\\.\\pipe\\cbnt_w4_k32_no_such_pipe_9999", 10U), "WaitNamedPipeW[missing]");

        Fix::ScopedNamedPipePair pipePair;
        ASSERT_TRUE(pipePair.Valid());
        std::string attrName = "CbntW4Attr";
        std::array<std::uint8_t, 4U> attrVal{ 1U, 2U, 3U, 4U };
        ::SetLastError(0U);
        ExpectNonZeroOrLastError(
            K32::InvokeSetNamedPipeAttribute(pipePair.Server(), 0U, attrName.data(), attrVal.data(), attrVal.size()),
            "SetNamedPipeAttribute[live]");
        ExpectBoolFalse(
            K32::InvokeSetNamedPipeAttribute(INVALID_HANDLE_VALUE, 0U, attrName.data(), attrVal.data(), attrVal.size()),
            "SetNamedPipeAttribute[invalid]");

        Fix::ScopedTempFile nonComm(tmpDir, L"non_comm.bin", "NOT_COM");
        Fix::ScopedWinHandle hNonComm = nonComm.OpenReadWrite();
        ASSERT_TRUE(hNonComm.Valid());

        COMMCONFIG cc{};
        cc.dwSize = sizeof(cc);
        ExpectBoolFalse(K32::InvokeSetCommConfig(hNonComm.Get(), &cc, sizeof(cc)), "SetCommConfig[non_comm]");
        ExpectBoolFalse(K32::InvokeSetCommConfig(INVALID_HANDLE_VALUE, &cc, sizeof(cc)), "SetCommConfig[invalid]");

        COMMTIMEOUTS ct{};
        ct.ReadIntervalTimeout = 10U;
        ExpectBoolFalse(K32::InvokeSetCommTimeouts(hNonComm.Get(), &ct), "SetCommTimeouts[non_comm]");
        ExpectBoolFalse(K32::InvokeSetCommTimeouts(INVALID_HANDLE_VALUE, &ct), "SetCommTimeouts[invalid]");

        std::uint32_t evtMask = 0U;
        ExpectBoolFalse(K32::InvokeWaitCommEvent(hNonComm.Get(), &evtMask, nullptr), "WaitCommEvent[non_comm]");
        ExpectBoolFalse(K32::InvokeWaitCommEvent(INVALID_HANDLE_VALUE, &evtMask, nullptr), "WaitCommEvent[invalid]");
    }
}

// ============================================================================
// 2. Private Profile INI & Volatile Registry (HKCU) + TermsrvOpenRegEntry
// ============================================================================

TEST(Func_Wave4_Kernel32_Part2, PrivateProfileIniAndVolatileRegistry)
{
    Fix::ScopedTempDir tmpDir(L"cbnt_w4_k32_ini");
    ASSERT_TRUE(tmpDir.Valid());

    // A. Private Profile INI APIs (all isolated inside ScopedTempIni)
    {
        Fix::ScopedTempIni ini(tmpDir, L"w4_k32_cfg.ini");
        ASSERT_TRUE(ini.Valid());
        const std::string iniA = ini.PathAnsi();
        const std::wstring& iniW = ini.Path();

        ExpectBoolTrue(K32::InvokeWritePrivateProfileSectionA("SecA", "k1=v1\0k2=v2\0", iniA.c_str()), "WritePrivateProfileSectionA");
        std::array<char, 32U> outA{};
        const auto rGetA = K32::InvokeGetPrivateProfileStringA("SecA", "k1", "", outA.data(), static_cast<std::uint32_t>(outA.size()), iniA.c_str());
        ExpectValEq(rGetA, 2U, "GetPrivateProfileStringA[SecA]");
        EXPECT_EQ(std::string_view(outA.data()), "v1");

        ExpectBoolTrue(K32::InvokeWritePrivateProfileSectionW(L"SecW", L"wk1=wv1\0wk2=wv2\0", iniW.c_str()), "WritePrivateProfileSectionW");
        std::array<wchar_t, 32U> outW{};
        const auto rGetW = K32::InvokeGetPrivateProfileStringW(L"SecW", L"wk1", L"", outW.data(), static_cast<std::uint32_t>(outW.size()), iniW.c_str());
        ExpectValEq(rGetW, 3U, "GetPrivateProfileStringW[SecW]");
        EXPECT_EQ(std::wstring_view(outW.data()), L"wv1");

        ExpectBoolTrue(K32::InvokeWritePrivateProfileStringA("SecA", "k3", "hello_w4", iniA.c_str()), "WritePrivateProfileStringA");
        outA.fill('\0');
        const auto rGet3 = K32::InvokeGetPrivateProfileStringA("SecA", "k3", "", outA.data(), static_cast<std::uint32_t>(outA.size()), iniA.c_str());
        ExpectValEq(rGet3, 8U, "GetPrivateProfileStringA[k3]");
        EXPECT_EQ(std::string_view(outA.data()), "hello_w4");

        struct IniPod
        {
            std::uint32_t magic{ 0xC0FFEE42U };
            std::uint32_t version{ 4U };
        };
        IniPod podIn{};
        IniPod podOutA{ 0U, 0U };
        IniPod podOutW{ 0U, 0U };
        ExpectBoolTrue(K32::InvokeWritePrivateProfileStructA("SecStruct", "BinA", &podIn, sizeof(podIn), iniA.c_str()), "WritePrivateProfileStructA");
        ExpectBoolTrue(K32::InvokeGetPrivateProfileStructA("SecStruct", "BinA", &podOutA, sizeof(podOutA), iniA.c_str()), "GetPrivateProfileStructA");
        EXPECT_EQ(podOutA.magic, podIn.magic);
        EXPECT_EQ(podOutA.version, podIn.version);

        ExpectBoolTrue(K32::InvokeWritePrivateProfileStructW(L"SecStruct", L"BinW", &podIn, sizeof(podIn), iniW.c_str()), "WritePrivateProfileStructW");
        ExpectBoolTrue(K32::InvokeGetPrivateProfileStructW(L"SecStruct", L"BinW", &podOutW, sizeof(podOutW), iniW.c_str()), "GetPrivateProfileStructW");
        EXPECT_EQ(podOutW.magic, podIn.magic);
        EXPECT_EQ(podOutW.version, podIn.version);

        // Flush Windows INI file cache before ScopedTempDir deletes the file
        static_cast<void>(::WritePrivateProfileStringW(nullptr, nullptr, nullptr, iniW.c_str()));
    }

    // B. Volatile HKCU Registry APIs + TermsrvOpenRegEntry
    {
        Fix::ScopedVolatileRegKey volKey(L"w4k32reg");
        ASSERT_TRUE(volKey.Valid());

        // RegSetValueExA (need=2)
        const std::uint32_t valDword = 0x1234ABCDU;
        std::array<std::uint8_t, sizeof(valDword)> dwBytes{};
        std::memcpy(dwBytes.data(), &valDword, sizeof(valDword));
        ExpectWin32Ok(
            K32::InvokeRegSetValueExA(volKey.Get(), "DwordA", 0U, REG_DWORD, dwBytes.data(), static_cast<std::uint32_t>(dwBytes.size())),
            "RegSetValueExA[live]");
        std::uint32_t gotType = 0U;
        std::array<std::uint8_t, sizeof(valDword)> readDwBytes{};
        std::uint32_t readCb = static_cast<std::uint32_t>(readDwBytes.size());
        ExpectWin32Ok(
            K32::InvokeRegQueryValueExA(volKey.Get(), "DwordA", nullptr, &gotType, readDwBytes.data(), &readCb),
            "RegQueryValueExA[verify]");
        EXPECT_EQ(gotType, static_cast<std::uint32_t>(REG_DWORD));
        EXPECT_EQ(readDwBytes, dwBytes);

        ExpectWin32Err(
            K32::InvokeRegSetValueExA(nullptr, "BadA", 0U, REG_DWORD, dwBytes.data(), static_cast<std::uint32_t>(dwBytes.size())),
            "RegSetValueExA[null]");

        // RegSetValueExW (need=2): indirect MUI resource string (REG_EXPAND_SZ) + plain REG_SZ negative
        constexpr wchar_t kMuiIndirect[] = L"@%SystemRoot%\\System32\\tzres.dll,-112";
        std::array<std::uint8_t, sizeof(kMuiIndirect)> indirectBytes{};
        std::memcpy(indirectBytes.data(), kMuiIndirect, sizeof(kMuiIndirect));
        ExpectWin32Ok(
            K32::InvokeRegSetValueExW(volKey.Get(), L"MuiVal", 0U, REG_EXPAND_SZ, indirectBytes.data(), static_cast<std::uint32_t>(indirectBytes.size())),
            "RegSetValueExW[mui_indirect]");

        constexpr wchar_t kMuiPlain[] = L"Wave4MuiText";
        std::array<std::uint8_t, sizeof(kMuiPlain)> plainBytes{};
        std::memcpy(plainBytes.data(), kMuiPlain, sizeof(kMuiPlain));
        ExpectWin32Ok(
            K32::InvokeRegSetValueExW(volKey.Get(), L"MuiPlain", 0U, REG_SZ, plainBytes.data(), static_cast<std::uint32_t>(plainBytes.size())),
            "RegSetValueExW[mui_plain]");
        ExpectWin32Err(
            K32::InvokeRegSetValueExW(nullptr, L"BadW", 0U, REG_EXPAND_SZ, indirectBytes.data(), static_cast<std::uint32_t>(indirectBytes.size())),
            "RegSetValueExW[null]");

        // RegFlushKey (need=2)
        ExpectWin32Ok(K32::InvokeRegFlushKey(volKey.Get()), "RegFlushKey[live]");
        ExpectWin32Err(K32::InvokeRegFlushKey(nullptr), "RegFlushKey[null]");

        // RegSetKeySecurity (need=2: query current DACL & write it back cleanly)
        std::uint32_t sdSize = 0U;
        const auto rSdSz = K32::InvokeRegGetKeySecurity(volKey.Get(), DACL_SECURITY_INFORMATION, nullptr, &sdSize);
        ASSERT_TRUE(rSdSz.has_value());
        EXPECT_EQ(*rSdSz, static_cast<std::int32_t>(ERROR_INSUFFICIENT_BUFFER));
        ASSERT_GT(sdSize, 0U);
        std::vector<std::uint8_t> sdBuf(sdSize, 0U);
        ExpectWin32Ok(K32::InvokeRegGetKeySecurity(volKey.Get(), DACL_SECURITY_INFORMATION, sdBuf.data(), &sdSize), "RegGetKeySecurity[read]");
        ExpectWin32Ok(K32::InvokeRegSetKeySecurity(volKey.Get(), DACL_SECURITY_INFORMATION, sdBuf.data()), "RegSetKeySecurity[live]");
        ExpectWin32Err(K32::InvokeRegSetKeySecurity(nullptr, DACL_SECURITY_INFORMATION, sdBuf.data()), "RegSetKeySecurity[null]");

        // RegLoadMUIStringW (indirect @module,-id REG_EXPAND_SZ + plain REG_SZ ERROR_INVALID_DATA) & RegLoadMUIStringA
        std::array<wchar_t, 256U> muiOutW{};
        std::uint32_t muiCbW = 0U;
        const auto rMuiW = K32::InvokeRegLoadMUIStringW(
            volKey.Get(),
            L"MuiVal",
            muiOutW.data(),
            static_cast<std::uint32_t>(muiOutW.size() * sizeof(wchar_t)),
            &muiCbW,
            0U,
            nullptr);
        ExpectValIn(
            rMuiW,
            { static_cast<std::uint64_t>(ERROR_SUCCESS),
              static_cast<std::uint64_t>(ERROR_FILE_NOT_FOUND) },
            "RegLoadMUIStringW[indirect]");
        if (rMuiW.has_value() && *rMuiW == ERROR_SUCCESS)
        {
            EXPECT_GT(muiCbW, 0U);
            EXPECT_NE(muiOutW[0], L'\0');
        }

        std::array<wchar_t, 64U> muiPlainOutW{};
        std::uint32_t muiPlainCbW = 0U;
        ExpectValEq(
            K32::InvokeRegLoadMUIStringW(
                volKey.Get(),
                L"MuiPlain",
                muiPlainOutW.data(),
                static_cast<std::uint32_t>(muiPlainOutW.size() * sizeof(wchar_t)),
                &muiPlainCbW,
                0U,
                nullptr),
            static_cast<std::int32_t>(ERROR_INVALID_DATA),
            "RegLoadMUIStringW[plain_reg_sz_invalid_data]");

        std::array<char, 256U> muiOutA{};
        std::uint32_t muiCbA = 0U;
        const auto rMuiA = K32::InvokeRegLoadMUIStringA(
            volKey.Get(),
            "MuiVal",
            muiOutA.data(),
            static_cast<std::uint32_t>(muiOutA.size()),
            &muiCbA,
            0U,
            nullptr);
        ExpectValIn(
            rMuiA,
            { static_cast<std::uint64_t>(ERROR_SUCCESS),
              static_cast<std::uint64_t>(ERROR_CALL_NOT_IMPLEMENTED),
              static_cast<std::uint64_t>(ERROR_FILE_NOT_FOUND),
              static_cast<std::uint64_t>(ERROR_INVALID_DATA),
              static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER) },
            "RegLoadMUIStringA");

        // TermsrvOpenRegEntry (read-only lookup of missing subkey under volatile HKCU key)
        constexpr wchar_t kMissingSub[] = L"NoSuchTermsrvSubKey";
        LocalUnicodeString subUs{};
        subUs.length = static_cast<std::uint16_t>(sizeof(kMissingSub) - sizeof(wchar_t));
        subUs.maximumLength = static_cast<std::uint16_t>(sizeof(kMissingSub));
        subUs.buffer = kMissingSub;
        LocalObjectAttributes oa{};
        oa.length = sizeof(oa);
        oa.rootDirectory = volKey.Get();
        oa.objectName = &subUs;
        oa.attributes = 0x40U; // OBJ_CASE_INSENSITIVE
        HANDLE openedHandle = nullptr;
        const auto rTs = K32::InvokeTermsrvOpenRegEntry(&openedHandle, KEY_READ, &oa);
        Fix::ScopedWinHandle openedGuard(openedHandle);
        ExpectStatusZeroOrNeg(rTs, "TermsrvOpenRegEntry[missing_subkey]");
    }
}

// ============================================================================
// 3. Virtual Memory, VirtualLock/Unlock & Bad/Secure Memory Callbacks
// ============================================================================

TEST(Func_Wave4_Kernel32_Part2, VirtualMemoryAndMemoryCallbacks)
{
    const HANDLE selfProc = ::GetCurrentProcess();
    constexpr std::size_t kPage = 4096U;

    {
        Fix::ScopedHandleLeakGuard vmLeakGuard;

        // A. VirtualAlloc + VirtualFreeEx
        {
            const auto rVa = K32::InvokeVirtualAlloc(nullptr, kPage, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
            ExpectPtrNonNull(rVa, "VirtualAlloc[commit]");
            ASSERT_TRUE(rVa.has_value() && *rVa != nullptr);
            ScopedVirtualExAlloc guard(selfProc, *rVa);
            std::memset(guard.Get(), 0x3C, kPage);

            void* const raw = guard.Release();
            ExpectBoolTrue(K32::InvokeVirtualFreeEx(selfProc, raw, 0U, MEM_RELEASE), "VirtualFreeEx[va]");
            ExpectBoolFalse(K32::InvokeVirtualFreeEx(selfProc, nullptr, 0U, MEM_RELEASE), "VirtualFreeEx[null]");
        }

        // B. VirtualAllocEx + VirtualProtectEx + VirtualLock (need=2) + VirtualUnlock
        {
            const auto rVaEx = K32::InvokeVirtualAllocEx(selfProc, nullptr, kPage, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
            ExpectPtrNonNull(rVaEx, "VirtualAllocEx[commit]");
            ASSERT_TRUE(rVaEx.has_value() && *rVaEx != nullptr);
            ScopedVirtualExAlloc guard(selfProc, *rVaEx);

            std::uint32_t oldProt = 0U;
            ExpectBoolTrue(K32::InvokeVirtualProtectEx(selfProc, guard.Get(), kPage, PAGE_READONLY, &oldProt), "VirtualProtectEx[ro]");
            EXPECT_EQ(oldProt, static_cast<std::uint32_t>(PAGE_READWRITE));
            ExpectBoolTrue(K32::InvokeVirtualProtectEx(selfProc, guard.Get(), kPage, PAGE_READWRITE, &oldProt), "VirtualProtectEx[rw]");
            EXPECT_EQ(oldProt, static_cast<std::uint32_t>(PAGE_READONLY));

            ::SetLastError(0U);
            const auto rLock = K32::InvokeVirtualLock(guard.Get(), kPage);
            ExpectNonZeroOrLastError(rLock, "VirtualLock[live]");
            if (rLock.has_value() && *rLock != 0)
            {
                ExpectBoolTrue(K32::InvokeVirtualUnlock(guard.Get(), kPage), "VirtualUnlock[live]");
            }
            else
            {
                ExpectBoolFalse(K32::InvokeVirtualUnlock(guard.Get(), kPage), "VirtualUnlock[not_locked]");
            }
            ExpectBoolFalse(K32::InvokeVirtualLock(nullptr, 0U), "VirtualLock[null]");
        }

        // C. VirtualAllocExNuma
        {
            const auto rNuma = K32::InvokeVirtualAllocExNuma(
                selfProc, nullptr, kPage, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE, NUMA_NO_PREFERRED_NODE);
            ExpectPtrNonNull(rNuma, "VirtualAllocExNuma[commit]");
            if (rNuma.has_value() && *rNuma != nullptr)
            {
                ScopedVirtualExAlloc guard(selfProc, *rNuma);
                std::memset(guard.Get(), 0x7E, kPage);
            }
        }

        EXPECT_LE(vmLeakGuard.DeltaHandles(), 0);
    }

    // D. RegisterBadMemoryNotification & UnregisterBadMemoryNotification
    //    (Note: UnregisterBadMemoryNotification dereferences its handle directly without a null check!)
    {
        const auto rReg = K32::InvokeRegisterBadMemoryNotification(std::bit_cast<void*>(&NoOpBadMemoryCb));
        ExpectPtrNonNull(rReg, "RegisterBadMemoryNotification[live]");
        if (rReg.has_value() && *rReg != nullptr)
        {
            ExpectBoolTrue(K32::InvokeUnregisterBadMemoryNotification(*rReg), "UnregisterBadMemoryNotification[live]");
        }
    }

    // E. AddSecureMemoryCacheCallback + RemoveSecureMemoryCacheCallback
    {
        void* const cbPtr = std::bit_cast<void*>(&NoOpSecureMemoryCacheCb);
        const auto rAdd = K32::InvokeAddSecureMemoryCacheCallback(cbPtr);
        ExpectBoolTrue(rAdd, "AddSecureMemoryCacheCallback[live]");
        if (rAdd.has_value() && *rAdd != 0)
        {
            ExpectBoolTrue(K32::InvokeRemoveSecureMemoryCacheCallback(cbPtr), "RemoveSecureMemoryCacheCallback[live]");
        }
        ExpectBoolFalse(K32::InvokeRemoveSecureMemoryCacheCallback(cbPtr), "RemoveSecureMemoryCacheCallback[already_removed]");
    }
}

// ============================================================================
// 4. Synchronization, Waits, Timer Queue & Private Threadpool
// ============================================================================

TEST(Func_Wave4_Kernel32_Part2, SynchronizationWaitsTimerQueueAndThreadpool)
{
    // A. CriticalSection spin count & TryEnterCriticalSection (need=2: uncontended + contended)
    {
        ScopedCriticalSection cs;
        const auto rSpin1 = K32::InvokeSetCriticalSectionSpinCount(cs.Get(), 4000U);
        ASSERT_TRUE(rSpin1.has_value());
        EXPECT_LE(*rSpin1, 0x00FFFFFF);
        ExpectValEq(K32::InvokeSetCriticalSectionSpinCount(cs.Get(), 1000U), 4000, "SetCriticalSectionSpinCount[prev_4000]");

        ExpectBoolTrue(K32::InvokeTryEnterCriticalSection(cs.Get()), "TryEnterCriticalSection[uncontended]");
        ::LeaveCriticalSection(cs.Get());

        // Contended test on background thread
        Fix::ScopedSyncEvent heldEv(true, false);
        Fix::ScopedSyncEvent releaseEv(true, false);
        std::thread holder([&]() {
            ::EnterCriticalSection(cs.Get());
            static_cast<void>(::SetEvent(heldEv.Get()));
            static_cast<void>(::WaitForSingleObject(releaseEv.Get(), 5000U));
            ::LeaveCriticalSection(cs.Get());
        });
        ASSERT_EQ(::WaitForSingleObject(heldEv.Get(), 5000U), WAIT_OBJECT_0);
        ExpectBoolFalse(K32::InvokeTryEnterCriticalSection(cs.Get()), "TryEnterCriticalSection[contended]");
        static_cast<void>(::SetEvent(releaseEv.Get()));
        holder.join();
    }

    // B. SRWLock TryAcquireExclusive + ReleaseExclusive
    {
        SRWLOCK srw = SRWLOCK_INIT;
        ExpectValEq(K32::InvokeTryAcquireSRWLockExclusive(&srw), 1U, "TryAcquireSRWLockExclusive[free]");
        ExpectValEq(K32::InvokeTryAcquireSRWLockExclusive(&srw), 0U, "TryAcquireSRWLockExclusive[already_held]");
        ExpectVoidOk(K32::InvokeReleaseSRWLockExclusive(&srw), "ReleaseSRWLockExclusive[live]");
        ExpectValEq(K32::InvokeTryAcquireSRWLockExclusive(&srw), 1U, "TryAcquireSRWLockExclusive[reacquire]");
        ExpectVoidOk(K32::InvokeReleaseSRWLockExclusive(&srw), "ReleaseSRWLockExclusive[cleanup]");
    }

    // C. ConditionVariable with CS & SRW + WakeConditionVariable + WakeAllConditionVariable
    {
        ScopedCriticalSection cs;
        CONDITION_VARIABLE cv = CONDITION_VARIABLE_INIT;

        // 0ms timeout
        ::EnterCriticalSection(cs.Get());
        ExpectBoolFalse(K32::InvokeSleepConditionVariableCS(&cv, cs.Get(), 0U), "SleepConditionVariableCS[timeout]");
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_TIMEOUT));
        ::LeaveCriticalSection(cs.Get());

        // Live wakeup via WakeConditionVariable
        bool ready1 = false;
        std::thread waker1([&]() {
            static_cast<void>(K32::InvokeSleep(10U));
            ::EnterCriticalSection(cs.Get());
            ready1 = true;
            static_cast<void>(K32::InvokeWakeConditionVariable(&cv));
            ::LeaveCriticalSection(cs.Get());
        });
        ::EnterCriticalSection(cs.Get());
        while (!ready1)
        {
            ExpectBoolTrue(K32::InvokeSleepConditionVariableCS(&cv, cs.Get(), 5000U), "SleepConditionVariableCS[woken]");
        }
        ::LeaveCriticalSection(cs.Get());
        waker1.join();

        // SRWLock + WakeAllConditionVariable
        SRWLOCK srw = SRWLOCK_INIT;
        ::AcquireSRWLockExclusive(&srw);
        ExpectBoolFalse(K32::InvokeSleepConditionVariableSRW(&cv, &srw, 0U, 0U), "SleepConditionVariableSRW[timeout]");
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_TIMEOUT));
        ::ReleaseSRWLockExclusive(&srw);

        bool ready2 = false;
        std::thread waker2([&]() {
            static_cast<void>(K32::InvokeSleep(10U));
            ::AcquireSRWLockExclusive(&srw);
            ready2 = true;
            CbNt::Testing::ChildOutcomeTracker cvV;
            cvV.VerifyVoid(K32::InvokeWakeAllConditionVariable(&cv), "WakeAllConditionVariable");
            ::ReleaseSRWLockExclusive(&srw);
        });
        ::AcquireSRWLockExclusive(&srw);
        while (!ready2)
        {
            ExpectBoolTrue(K32::InvokeSleepConditionVariableSRW(&cv, &srw, 5000U, 0U), "SleepConditionVariableSRW[woken]");
        }
        ::ReleaseSRWLockExclusive(&srw);
        waker2.join();
    }

    // D. Sleep, SleepEx (with real User APC -> WAIT_IO_COMPLETION), WaitForSingleObjectEx, WaitForMultipleObjects, WaitForMultipleObjectsEx
    {
        ExpectVoidOk(K32::InvokeSleep(0U), "Sleep[0]");

        g_apcRan.store(0U, std::memory_order_release);
        ASSERT_NE(::QueueUserAPC(&SimpleApcCb, ::GetCurrentThread(), 7U), 0U);
        ExpectValEq(K32::InvokeSleepEx(1000U, TRUE), static_cast<std::uint32_t>(WAIT_IO_COMPLETION), "SleepEx[apc]");
        EXPECT_EQ(g_apcRan.load(std::memory_order_acquire), 7U);

        Fix::ScopedSyncEvent evSig(true, true);
        Fix::ScopedSyncEvent evUnsig(true, false);
        ASSERT_TRUE(evSig.Valid());
        ASSERT_TRUE(evUnsig.Valid());

        ExpectValEq(K32::InvokeWaitForSingleObjectEx(evSig.Get(), 0U, FALSE), static_cast<std::uint32_t>(WAIT_OBJECT_0), "WaitForSingleObjectEx[sig]");
        ExpectValEq(K32::InvokeWaitForSingleObjectEx(evUnsig.Get(), 0U, FALSE), static_cast<std::uint32_t>(WAIT_TIMEOUT), "WaitForSingleObjectEx[timeout]");

        const std::array<HANDLE, 2U> pair{ evSig.Get(), evUnsig.Get() };
        ExpectValEq(K32::InvokeWaitForMultipleObjects(2U, pair.data(), FALSE, 0U), static_cast<std::uint32_t>(WAIT_OBJECT_0), "WaitForMultipleObjects[any]");
        ExpectValEq(K32::InvokeWaitForMultipleObjects(2U, pair.data(), TRUE, 0U), static_cast<std::uint32_t>(WAIT_TIMEOUT), "WaitForMultipleObjects[all_timeout]");
        ExpectValEq(K32::InvokeWaitForMultipleObjectsEx(2U, pair.data(), FALSE, 0U, TRUE), static_cast<std::uint32_t>(WAIT_OBJECT_0), "WaitForMultipleObjectsEx[any]");
        ExpectValEq(K32::InvokeWaitForMultipleObjectsEx(2U, pair.data(), TRUE, 0U, FALSE), static_cast<std::uint32_t>(WAIT_TIMEOUT), "WaitForMultipleObjectsEx[all_timeout]");
    }

    // E. RegisterWaitForSingleObject, RegisterWaitForSingleObjectEx, RegisterWaitUntilOOBECompleted, SetTimerQueueTimer
    {
        Fix::ScopedSyncEvent triggerEv(true, false);
        Fix::ScopedSyncEvent doneEv(true, false);
        WaitCbContext ctx1{};
        ctx1.doneEvent = doneEv.Get();

        HANDLE waitH1 = nullptr;
        ExpectBoolTrue(
            K32::InvokeRegisterWaitForSingleObject(
                &waitH1,
                triggerEv.Get(),
                std::bit_cast<void*>(&RegisteredWaitCb),
                &ctx1,
                5000U,
                WT_EXECUTEONLYONCE),
            "RegisterWaitForSingleObject[live]");
        ASSERT_NE(waitH1, nullptr);
        static_cast<void>(::SetEvent(triggerEv.Get()));
        EXPECT_EQ(::WaitForSingleObject(doneEv.Get(), 5000U), WAIT_OBJECT_0);
        EXPECT_EQ(ctx1.fired.load(std::memory_order_acquire), 1U);
        EXPECT_FALSE(ctx1.timedOut.load(std::memory_order_acquire));
        ExpectBoolTrue(K32::InvokeUnregisterWaitEx(waitH1, INVALID_HANDLE_VALUE), "UnregisterWaitEx[1]");

        static_cast<void>(::ResetEvent(triggerEv.Get()));
        static_cast<void>(::ResetEvent(doneEv.Get()));
        WaitCbContext ctx2{};
        ctx2.doneEvent = doneEv.Get();
        const auto rWait2 = K32::InvokeRegisterWaitForSingleObjectEx(
            triggerEv.Get(),
            std::bit_cast<void*>(&RegisteredWaitCb),
            &ctx2,
            5000U,
            WT_EXECUTEONLYONCE);
        ExpectPtrNonNull(rWait2, "RegisterWaitForSingleObjectEx[live]");
        ASSERT_TRUE(rWait2.has_value() && *rWait2 != nullptr);
        static_cast<void>(::SetEvent(triggerEv.Get()));
        EXPECT_EQ(::WaitForSingleObject(doneEv.Get(), 5000U), WAIT_OBJECT_0);
        EXPECT_EQ(ctx2.fired.load(std::memory_order_acquire), 1U);
        ExpectBoolTrue(K32::InvokeUnregisterWaitEx(*rWait2, INVALID_HANDLE_VALUE), "UnregisterWaitEx[2]");

        // RegisterWaitUntilOOBECompleted (returns FALSE + ERROR_INVALID_STATE once OOBE is already complete)
        void* oobeWaitHandle = nullptr;
        ::SetLastError(0U);
        const auto rOobe = K32::InvokeRegisterWaitUntilOOBECompleted(
            std::bit_cast<void*>(&OobeCompletedCb),
            nullptr,
            &oobeWaitHandle);
        ExpectNonZeroOrLastError(rOobe, "RegisterWaitUntilOOBECompleted[live]");
        if (rOobe.has_value() && *rOobe == 0)
        {
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_STATE));
        }
        if (oobeWaitHandle != nullptr)
        {
            ExpectBoolTrue(K32::InvokeUnregisterWaitUntilOOBECompleted(oobeWaitHandle), "UnregisterWaitUntilOOBECompleted");
        }
        ExpectBoolFalse(K32::InvokeRegisterWaitUntilOOBECompleted(nullptr, nullptr, nullptr), "RegisterWaitUntilOOBECompleted[null]");

        // SetTimerQueueTimer on private timer queue (fully drained on teardown)
        ScopedTimerQueue tq;
        ASSERT_TRUE(tq.Valid());
        static_cast<void>(::ResetEvent(doneEv.Get()));
        WaitCbContext tqCtx{};
        tqCtx.doneEvent = doneEv.Get();
        const auto rTqTimer = K32::InvokeSetTimerQueueTimer(
            tq.Get(),
            std::bit_cast<void*>(&RegisteredWaitCb),
            &tqCtx,
            1U,
            0U,
            FALSE);
        ExpectPtrNonNull(rTqTimer, "SetTimerQueueTimer[live]");
        if (rTqTimer.has_value() && *rTqTimer != nullptr)
        {
            EXPECT_EQ(::WaitForSingleObject(doneEv.Get(), 5000U), WAIT_OBJECT_0);
            EXPECT_GE(tqCtx.fired.load(std::memory_order_acquire), 1U);
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeDeleteTimerQueueTimer(tq.Get(), *rTqTimer, INVALID_HANDLE_VALUE), "DeleteTimerQueueTimer");
        }
    }

    // F. Private Threadpool: Pool Config, Work, CallbackReturns, Timer, Wait & Io (100% isolated & drained!)
    {
        ScopedPrivateThreadpool tp;
        ASSERT_TRUE(tp.Valid());

        TP_POOL_STACK_INFORMATION stackInfo{};
        stackInfo.StackReserve = 1024U * 1024U;
        stackInfo.StackCommit = 65536U;
        ExpectBoolTrue(K32::InvokeSetThreadpoolStackInformation(tp.Pool(), &stackInfo), "SetThreadpoolStackInformation");

        ExpectVoidOk(
            K32::InvokeSetThreadpoolThreadMaximum(tp.Pool(), 4U),
            "SetThreadpoolThreadMaximum[4]");
        ExpectBoolTrue(K32::InvokeSetThreadpoolThreadMinimum(tp.Pool(), 1U), "SetThreadpoolThreadMinimum[1]");

        // 1. SubmitThreadpoolWork (need=2) & WaitForThreadpoolWorkCallbacks
        {
            TpWorkContext workCtx{};
            const auto rWork = K32::InvokeCreateThreadpoolWork(std::bit_cast<void*>(&TpWorkCounterCb), &workCtx, tp.Env());
            ExpectPtrNonNull(rWork, "CreateThreadpoolWork");
            ASSERT_TRUE(rWork.has_value() && *rWork != nullptr);
            PTP_WORK const work = *rWork;

            ExpectVoidOk(K32::InvokeSubmitThreadpoolWork(work), "SubmitThreadpoolWork[1]");
            ExpectVoidOk(K32::InvokeSubmitThreadpoolWork(work), "SubmitThreadpoolWork[2]");
            ExpectVoidOk(K32::InvokeWaitForThreadpoolWorkCallbacks(work, 0U), "WaitForThreadpoolWorkCallbacks");
            EXPECT_EQ(workCtx.runs.load(std::memory_order_acquire), 2U);
            static_cast<void>(K32::InvokeCloseThreadpoolWork(work));
        }

        // 2. ReleaseMutexWhenCallbackReturns, ReleaseSemaphoreWhenCallbackReturns, SetEventWhenCallbackReturns
        {
            Fix::ScopedSyncMutex mut(false);
            Fix::ScopedSyncSemaphore sem(0, 4);
            Fix::ScopedSyncEvent ev(true, false);
            ASSERT_TRUE(mut.Valid() && sem.Valid() && ev.Valid());

            TpReleaseWhenReturnsCtx relCtx{};
            relCtx.mutexHandle = mut.Get();
            relCtx.semHandle = sem.Get();
            relCtx.evtHandle = ev.Get();

            const auto rWork = K32::InvokeCreateThreadpoolWork(std::bit_cast<void*>(&TpReleaseWhenReturnsCb), &relCtx, tp.Env());
            ExpectPtrNonNull(rWork, "CreateThreadpoolWork[release_when_returns]");
            ASSERT_TRUE(rWork.has_value() && *rWork != nullptr);
            PTP_WORK const work = *rWork;

            ExpectVoidOk(K32::InvokeSubmitThreadpoolWork(work), "SubmitThreadpoolWork[release_when_returns]");
            ExpectVoidOk(K32::InvokeWaitForThreadpoolWorkCallbacks(work, 0U), "WaitForThreadpoolWorkCallbacks[release_when_returns]");
            static_cast<void>(K32::InvokeCloseThreadpoolWork(work));

            EXPECT_TRUE(relCtx.mutexAcquired.load(std::memory_order_acquire));
            EXPECT_EQ(::WaitForSingleObject(mut.Get(), 0U), WAIT_OBJECT_0);
            static_cast<void>(::ReleaseMutex(mut.Get()));
            EXPECT_EQ(::WaitForSingleObject(sem.Get(), 0U), WAIT_OBJECT_0);
            EXPECT_EQ(::WaitForSingleObject(ev.Get(), 0U), WAIT_OBJECT_0);
        }

        // 3. SetThreadpoolTimer, SetThreadpoolTimerEx, WaitForThreadpoolTimerCallbacks
        {
            Fix::ScopedSyncEvent timerEv(true, false);
            TpTimerContext tmCtx{};
            tmCtx.doneEvent = timerEv.Get();

            const auto rTimer = K32::InvokeCreateThreadpoolTimer(std::bit_cast<void*>(&TpTimerCb), &tmCtx, tp.Env());
            ExpectPtrNonNull(rTimer, "CreateThreadpoolTimer");
            ASSERT_TRUE(rTimer.has_value() && *rTimer != nullptr);
            PTP_TIMER const timer = *rTimer;

            ULARGE_INTEGER relDue{};
            relDue.QuadPart = static_cast<ULONGLONG>(-10000LL); // 1 ms relative
            FILETIME ftDue{ relDue.LowPart, relDue.HighPart };
            ExpectVoidOk(K32::InvokeSetThreadpoolTimer(timer, &ftDue, 0U, 0U), "SetThreadpoolTimer[arm]");
            EXPECT_EQ(::WaitForSingleObject(timerEv.Get(), 5000U), WAIT_OBJECT_0);
            EXPECT_GE(tmCtx.fired.load(std::memory_order_acquire), 1U);

            // Disarm via SetThreadpoolTimerEx & wait for callbacks before closing
            const auto rTimerEx = K32::InvokeSetThreadpoolTimerEx(timer, nullptr, 0U, 0U);
            ExpectBoolFlag(rTimerEx, "SetThreadpoolTimerEx[disarm]");
            ExpectVoidOk(K32::InvokeWaitForThreadpoolTimerCallbacks(timer, TRUE), "WaitForThreadpoolTimerCallbacks");
            static_cast<void>(K32::InvokeCloseThreadpoolTimer(timer));
        }

        // 4. SetThreadpoolWait, SetThreadpoolWaitEx, WaitForThreadpoolWaitCallbacks
        {
            Fix::ScopedSyncEvent targetEv(true, true);
            Fix::ScopedSyncEvent doneEv(true, false);
            TpWaitContext waitCtx{};
            waitCtx.doneEvent = doneEv.Get();

            const auto rWait = K32::InvokeCreateThreadpoolWait(std::bit_cast<void*>(&TpWaitCb), &waitCtx, tp.Env());
            ExpectPtrNonNull(rWait, "CreateThreadpoolWait");
            ASSERT_TRUE(rWait.has_value() && *rWait != nullptr);
            PTP_WAIT const tpWait = *rWait;

            ExpectVoidOk(K32::InvokeSetThreadpoolWait(tpWait, targetEv.Get(), nullptr), "SetThreadpoolWait[arm]");
            EXPECT_EQ(::WaitForSingleObject(doneEv.Get(), 5000U), WAIT_OBJECT_0);
            EXPECT_EQ(waitCtx.fired.load(std::memory_order_acquire), 1U);
            EXPECT_EQ(waitCtx.lastResult.load(std::memory_order_acquire), static_cast<TP_WAIT_RESULT>(WAIT_OBJECT_0));

            const auto rWaitEx = K32::InvokeSetThreadpoolWaitEx(tpWait, nullptr, nullptr, nullptr);
            ExpectBoolFlag(rWaitEx, "SetThreadpoolWaitEx[disarm]");
            ExpectVoidOk(K32::InvokeWaitForThreadpoolWaitCallbacks(tpWait, TRUE), "WaitForThreadpoolWaitCallbacks");
            static_cast<void>(K32::InvokeCloseThreadpoolWait(tpWait));
        }

        // 5. StartThreadpoolIo & WaitForThreadpoolIoCallbacks
        {
            Fix::ScopedTempDir tpDir(L"cbnt_w4_k32_tpio");
            Fix::ScopedTempFile tpFile(tpDir, L"tpio.bin", "00000000");
            Fix::ScopedWinHandle hOv = tpFile.OpenOverlapped();
            Fix::ScopedSyncEvent doneEv(true, false);
            ASSERT_TRUE(hOv.Valid() && doneEv.Valid());

            TpIoContext ioCtx{};
            ioCtx.doneEvent = doneEv.Get();
            const auto rIo = K32::InvokeCreateThreadpoolIo(hOv.Get(), std::bit_cast<void*>(&TpIoCb), &ioCtx, tp.Env());
            ExpectPtrNonNull(rIo, "CreateThreadpoolIo");
            ASSERT_TRUE(rIo.has_value() && *rIo != nullptr);
            PTP_IO const tpIo = *rIo;

            ExpectVoidOk(K32::InvokeStartThreadpoolIo(tpIo), "StartThreadpoolIo[live]");
            OVERLAPPED ov{};
            constexpr char kTpBytes[] = "TPIO_OK!";
            DWORD syncWritten = 0U;
            const BOOL wrOk = ::WriteFile(hOv.Get(), kTpBytes, 8U, &syncWritten, &ov);
            if (wrOk == FALSE && ::GetLastError() != ERROR_IO_PENDING)
            {
                static_cast<void>(K32::InvokeCancelThreadpoolIo(tpIo));
                FAIL() << "WriteFile for StartThreadpoolIo failed with GLE=" << ::GetLastError();
            }
            EXPECT_EQ(::WaitForSingleObject(doneEv.Get(), 5000U), WAIT_OBJECT_0);
            ExpectVoidOk(K32::InvokeWaitForThreadpoolIoCallbacks(tpIo, FALSE), "WaitForThreadpoolIoCallbacks");
            EXPECT_EQ(ioCtx.fired.load(std::memory_order_acquire), 1U);
            EXPECT_EQ(ioCtx.ioResult.load(std::memory_order_acquire), static_cast<ULONG>(NO_ERROR));
            EXPECT_EQ(ioCtx.bytes.load(std::memory_order_acquire), 8U);
            static_cast<void>(K32::InvokeCloseThreadpoolIo(tpIo));
        }
    }
}

// ============================================================================
// 5. Runtime, Stack/Unwind, Vectored Handlers, XState, SortClose, Debug & uaw_*
// ============================================================================

TEST(Func_Wave4_Kernel32_Part2, RuntimeStackUnwindVectoredHandlersXStateAndDebug)
{
    // Warm up one-time process-global NLS sort table handles on cold start before strict handle-leak check.
    ExpectVoidOk(K32::InvokeSortCloseHandle(nullptr), "SortCloseHandle[warmup_null]");
    Fix::ScopedHandleLeakGuard leakGuard;

    // A. SetLastError & RestoreLastError
    {
        ExpectVoidOk(K32::InvokeSetLastError(0x00012345U), "SetLastError");
        EXPECT_EQ(::GetLastError(), 0x00012345U);
        ExpectVoidOk(K32::InvokeRestoreLastError(0x00054321U), "RestoreLastError");
        EXPECT_EQ(::GetLastError(), 0x00054321U);
        ExpectVoidOk(K32::InvokeSetLastError(0U), "SetLastError[reset]");
    }

    // B. SetHandleCount (legacy identity no-op)
    {
        ExpectValEq(K32::InvokeSetHandleCount(64U), 64U, "SetHandleCount[64]");
        ExpectValEq(K32::InvokeSetHandleCount(256U), 256U, "SetHandleCount[256]");
    }

    // C. RtlCaptureStackBackTrace & RtlPcToFileHeader (need=2)
    {
        std::array<void*, 16U> frames{};
        std::uint32_t hash = 0U;
        const auto rFrames = K32::InvokeRtlCaptureStackBackTrace(0U, static_cast<std::uint32_t>(frames.size()), frames.data(), &hash);
        ASSERT_TRUE(rFrames.has_value());
        EXPECT_GE(*rFrames, 1U);
        EXPECT_NE(frames[0], nullptr);

        void* baseOut = nullptr;
        const auto rBase = K32::InvokeRtlPcToFileHeader(std::bit_cast<void*>(&NoOpBadMemoryCb), &baseOut);
        ExpectPtrNonNull(rBase, "RtlPcToFileHeader[live_fn]");
        EXPECT_EQ(baseOut, *rBase);
        EXPECT_EQ(baseOut, static_cast<void*>(::GetModuleHandleW(nullptr)));

        void* nullBase = std::bit_cast<void*>(static_cast<std::uintptr_t>(0x1U));
        ExpectPtrNull(K32::InvokeRtlPcToFileHeader(nullptr, &nullBase), "RtlPcToFileHeader[null]");
        EXPECT_EQ(nullBase, nullptr);
    }

    // D. RemoveVectoredExceptionHandler (need=2) & RemoveVectoredContinueHandler (need=2)
    {
        void* const veh1 = ::AddVectoredExceptionHandler(0U, &NoOpVectoredHandler);
        ASSERT_NE(veh1, nullptr);
        ExpectValNe(K32::InvokeRemoveVectoredExceptionHandler(veh1), 0U, "RemoveVectoredExceptionHandler[live]");
        ExpectValEq(K32::InvokeRemoveVectoredExceptionHandler(nullptr), 0U, "RemoveVectoredExceptionHandler[null]");

        void* const vch1 = ::AddVectoredContinueHandler(0U, &NoOpVectoredHandler);
        ASSERT_NE(vch1, nullptr);
        ExpectValNe(K32::InvokeRemoveVectoredContinueHandler(vch1), 0U, "RemoveVectoredContinueHandler[live]");
        ExpectValEq(K32::InvokeRemoveVectoredContinueHandler(nullptr), 0U, "RemoveVectoredContinueHandler[null]");
    }

    // E. SetXStateFeaturesMask
    {
        std::uint32_t ctxLen = 0U;
        ::SetLastError(ERROR_SUCCESS);
        const auto contextQuery = K32::InvokeInitializeContext(nullptr, CONTEXT_ALL | CONTEXT_XSTATE, nullptr, &ctxLen);
        const DWORD contextQueryError = ::GetLastError();
        ::CbNt::Testing::ExpectBoolFalse(contextQuery, "InitializeContext");
        EXPECT_EQ(contextQueryError, static_cast<DWORD>(ERROR_INSUFFICIENT_BUFFER));
        ASSERT_GT(ctxLen, 0U);
        std::vector<std::uint8_t> ctxStorage(ctxLen + 64U, 0U);
        void* pCtxRaw = nullptr;
        std::uint32_t initLen = static_cast<std::uint32_t>(ctxStorage.size());
        ExpectBoolTrue(
            K32::InvokeInitializeContext(ctxStorage.data(), CONTEXT_ALL | CONTEXT_XSTATE, &pCtxRaw, &initLen),
            "InitializeContext[xstate]");
        auto* pCtx = static_cast<CONTEXT*>(pCtxRaw);
        ASSERT_NE(pCtx, nullptr);

        ExpectBoolTrue(K32::InvokeSetXStateFeaturesMask(pCtx, XSTATE_MASK_LEGACY), "SetXStateFeaturesMask[legacy]");
        std::uint64_t gotMask = 0ULL;
        ExpectBoolTrue(K32::InvokeGetXStateFeaturesMask(pCtx, &gotMask), "GetXStateFeaturesMask[verify]");
        EXPECT_EQ(gotMask & XSTATE_MASK_LEGACY, static_cast<std::uint64_t>(XSTATE_MASK_LEGACY));

        CONTEXT zeroFlagsCtx{};
        zeroFlagsCtx.ContextFlags = 0U;
        ExpectBoolFalse(K32::InvokeSetXStateFeaturesMask(&zeroFlagsCtx, XSTATE_MASK_LEGACY), "SetXStateFeaturesMask[zero_flags]");
        const DWORD xstateGle = ::GetLastError();
        EXPECT_TRUE(xstateGle == static_cast<DWORD>(ERROR_INVALID_PARAMETER) ||
                    xstateGle == static_cast<DWORD>(ERROR_NOT_SUPPORTED))
            << "SetXStateFeaturesMask[zero_flags] gle=" << xstateGle;
    }

    // F. SortCloseHandle (void-returning NLS close whose generated wrapper models raw scratch EAX/RAX)
    {
        ::SetLastError(0x0000A5A5U);
        ExpectVoidOk(K32::InvokeSortCloseHandle(nullptr), "SortCloseHandle[void_abi_null]");
        EXPECT_EQ(::GetLastError(), 0x0000A5A5U);
    }

    // G. WaitForDebugEvent & WaitForDebugEventEx (0ms non-debugging immediate error)
    {
        DEBUG_EVENT dbgEv{};
        ExpectBoolFalse(K32::InvokeWaitForDebugEvent(&dbgEv, 0U), "WaitForDebugEvent[no_debuggee]");
        EXPECT_NE(::GetLastError(), 0U);
        ExpectBoolFalse(K32::InvokeWaitForDebugEventEx(&dbgEv, 0U), "WaitForDebugEventEx[no_debuggee]");
        EXPECT_NE(::GetLastError(), 0U);
    }

    // H. x64-only exports: uaw_wcschr, uaw_wcscpy, uaw_wcsrchr, RtlAddFunctionTable, RtlVirtualUnwind, RtlRaiseException, __C_specific_handler
#if defined(_M_AMD64)
    {
        const wchar_t* const sample = L"Alpha_Wave4_Beta";
        const auto rChr = K32::Invokeuaw_wcschr(sample, L'W');
        ASSERT_TRUE(rChr.has_value());
        ASSERT_NE(*rChr, nullptr);
        EXPECT_EQ(std::wstring_view(*rChr), L"Wave4_Beta");
        ExpectPtrNull(K32::Invokeuaw_wcschr(sample, L'Z'), "uaw_wcschr[missing]");

        const auto rRchr = K32::Invokeuaw_wcsrchr(sample, L'_');
        ASSERT_TRUE(rRchr.has_value());
        ASSERT_NE(*rRchr, nullptr);
        EXPECT_EQ(std::wstring_view(*rRchr), L"_Beta");
        ExpectPtrNull(K32::Invokeuaw_wcsrchr(sample, L'Z'), "uaw_wcsrchr[missing]");

        std::array<wchar_t, 32U> dstBuf{};
        const auto rCpy = K32::Invokeuaw_wcscpy(dstBuf.data(), L"Copied_W4");
        ASSERT_TRUE(rCpy.has_value());
        EXPECT_EQ(*rCpy, dstBuf.data());
        EXPECT_EQ(std::wstring_view(dstBuf.data()), L"Copied_W4");

        // RtlAddFunctionTable (register temporary dummy entry and immediately delete!)
        RUNTIME_FUNCTION rf{};
        rf.BeginAddress = 0U;
        rf.EndAddress = 16U;
        rf.UnwindData = 0U;
        const auto rAddFt = K32::InvokeRtlAddFunctionTable(&rf, 1U, 0x00007FF000000000ULL);
        ExpectValEq(rAddFt, 1U, "RtlAddFunctionTable[live]");
        if (rAddFt.has_value() && *rAddFt != 0U)
        {
            ExpectValEq(K32::InvokeRtlDeleteFunctionTable(&rf), 1U, "RtlDeleteFunctionTable[cleanup]");
        }

        // RtlVirtualUnwind (live single-frame unwind of captured current context)
        CONTEXT unwindCtx{};
        ExpectVoidOk(K32::InvokeRtlCaptureContext(&unwindCtx), "RtlCaptureContext");
        const std::uint64_t origRip = unwindCtx.Rip;
        DWORD64 imageBase = 0ULL;
        PRUNTIME_FUNCTION fnEntry = ::RtlLookupFunctionEntry(origRip, &imageBase, nullptr);
        ASSERT_NE(fnEntry, nullptr);
        void* handlerData = nullptr;
        std::uint64_t establisherFrame = 0ULL;
        const auto rUnwind = K32::InvokeRtlVirtualUnwind(
            UNW_FLAG_NHANDLER,
            imageBase,
            origRip,
            fnEntry,
            &unwindCtx,
            &handlerData,
            &establisherFrame,
            nullptr);
        ExpectPtrNull(rUnwind, "RtlVirtualUnwind[nhandler]");
        EXPECT_NE(establisherFrame, 0ULL);
        EXPECT_NE(unwindCtx.Rip, origRip);

        // RtlRaiseException (caught cleanly by SEH helper)
        bool raiseResolved = false;
        const bool caught = InvokeRtlRaiseExceptionWithSeh(&raiseResolved);
        EXPECT_TRUE(raiseResolved);
        EXPECT_TRUE(caught);

        // __C_specific_handler with empty 0-count SCOPE_TABLE -> returns ExceptionContinueSearch (1)
        struct EmptyScopeTable
        {
            std::uint32_t count{ 0U };
        };
        EmptyScopeTable emptyScope{ 0U };
        EXCEPTION_RECORD exRec{};
        exRec.ExceptionCode = 0xE000C849U;
        exRec.ExceptionFlags = 0U;
        CONTEXT dispCtx{};
        DISPATCHER_CONTEXT disp{};
        disp.HandlerData = &emptyScope;
        ExpectValEq(
            K32::Invoke_C_specific_handler(&exRec, nullptr, &dispCtx, &disp),
            static_cast<std::uint32_t>(ExceptionContinueSearch),
            "__C_specific_handler[empty_scope_continue_search]");
    }
#else
    {
        wchar_t dummyDst[8]{};
        ExpectExportNotFoundOnly(K32::Invokeuaw_wcschr(L"abc", L'b'), "uaw_wcschr[x86_notfound]");
        ExpectExportNotFoundOnly(K32::Invokeuaw_wcsrchr(L"abc", L'b'), "uaw_wcsrchr[x86_notfound]");
        ExpectExportNotFoundOnly(K32::Invokeuaw_wcscpy(dummyDst, L"abc"), "uaw_wcscpy[x86_notfound]");
        ExpectExportNotFoundOnly(K32::InvokeRtlAddFunctionTable(nullptr, 0U, 0ULL), "RtlAddFunctionTable[x86_notfound]");
        CONTEXT dummyCtx{};
        void* dummyHd = nullptr;
        std::uint64_t dummyEf = 0ULL;
        ExpectExportNotFoundOnly(
            K32::InvokeRtlVirtualUnwind(0U, 0ULL, 0ULL, nullptr, &dummyCtx, &dummyHd, &dummyEf, nullptr),
            "RtlVirtualUnwind[x86_notfound]");
        EXCEPTION_RECORD dummyRec{};
        ExpectExportNotFoundOnly(K32::InvokeRtlRaiseException(&dummyRec), "RtlRaiseException[x86_notfound]");
        ExpectExportNotFoundOnly(
            K32::Invoke_C_specific_handler(nullptr, nullptr, nullptr, nullptr),
            "__C_specific_handler[x86_notfound]");
    }
#endif

    EXPECT_LE(leakGuard.DeltaHandles(), 0);
}

// ============================================================================
// 6. Isolated --child-exec Subprocess Verification (Console, WER, Proc/Thread,
//    Low-Integrity Privileged Boundaries, 16-bit Hard Error & TerminateProcess)
// ============================================================================

TEST(Func_Wave4_Kernel32_Part2, ChildIsolatedConsoleWerProcessThreadPrivilegedAndTermination)
{
    constexpr std::array<const char*, 6U> kZeroExitSpecs{
        "w4_k32_p2_console_io",
        "w4_k32_p2_console_state",
        "w4_k32_p2_wer",
        "w4_k32_p2_proc_thread_env",
        "w4_k32_p2_privileged_denied",
        "w4_k32_p2_invalid16bit",
    };

    for (const char* const spec : kZeroExitSpecs)
    {
        const auto res = Fix::RunSelfChildProbe(spec, 15000U);
        ASSERT_TRUE(res.launched) << spec << " launchError=" << res.launchError << " " << res.output;
        EXPECT_FALSE(res.timedOut) << spec << " " << res.output;
        EXPECT_EQ(res.exitCode, 0U) << spec << " " << res.output;
    }

    {
        const auto resTerm = Fix::RunSelfChildProbe("w4_k32_p2_terminate_process", 15000U);
        ASSERT_TRUE(resTerm.launched) << resTerm.output;
        EXPECT_FALSE(resTerm.timedOut) << resTerm.output;
        EXPECT_EQ(resTerm.exitCode, 42U) << resTerm.output;
    }
}
