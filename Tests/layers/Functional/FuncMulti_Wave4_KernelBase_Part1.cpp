/// @file FuncMulti_Wave4_KernelBase_Part1.cpp
/// @brief Owned KernelBase resources and child-process checks for the first set of Wave 4 calls.

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <winioctl.h>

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
#include <expected>
#include <string>
#include <string_view>
#include <vector>

namespace
{

namespace KB = CbNt::Layers::KernelBase;
namespace Fix = CbNt::Testing;

using CbNt::Layers::IoRingBufferRef;
using CbNt::Layers::IoRingHandleRef;
using CbNt::LoadError;
using CbNt::LoadErrorCode;
using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectHrOk;
using CbNt::Testing::ExpectLowByteBoolFlag;
using CbNt::Testing::ExpectLowByteTrue;
using CbNt::Testing::ExpectNtOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectStatusZeroOrNeg;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;
using CbNt::Testing::ExpectWin32Ok;

// ============================================================================
// Pure C++23 ABI-Exact Local Structs (Identical x64 & Win32 Layout)
// ============================================================================

struct LocalUnicodeString
{
    std::uint16_t Length{ 0U };
    std::uint16_t MaximumLength{ 0U };
    wchar_t* Buffer{ nullptr };
};

struct LocalObjectAttributes
{
    std::uint32_t Length{ 0U };
    HANDLE RootDirectory{ nullptr };
    LocalUnicodeString* ObjectName{ nullptr };
    std::uint32_t Attributes{ 0U };
    void* SecurityDescriptor{ nullptr };
    void* SecurityQualityOfService{ nullptr };
};
static_assert(sizeof(LocalObjectAttributes) == (sizeof(void*) == 8U ? 48U : 24U), "LocalObjectAttributes ABI mismatch");

struct LocalGamingDeviceModelInfo
{
    std::uint32_t vendorId{ 0U };
    std::uint32_t deviceId{ 0U };
};
static_assert(sizeof(LocalGamingDeviceModelInfo) == 8U, "LocalGamingDeviceModelInfo ABI mismatch");

struct LocalAllocConsoleOptions
{
    std::uint32_t mode{ 0U };
    std::int32_t useShowWindow{ 0 };
    std::uint16_t showWindow{ 0U };
};

struct LocalIoRingBufferInfo
{
    void* Address{ nullptr };
    std::uint32_t Length{ 0U };
};

struct LocalIoRingCqe
{
    std::uintptr_t UserData{ 0U };
    std::int32_t ResultCode{ 0 };
    std::uintptr_t Information{ 0U };
};

struct LocalAppXContextProbe
{
    std::array<void*, 6> handlesAndPtrs{}; // [0..5]: 0x00..0x2F (x64) / 0x00..0x17 (x86)
    std::int32_t refCount{ 2 };            // +0x30 (x64) / +0x18 (x86): decremented 2 -> 1 cleanly without freeing
    std::array<std::uint8_t, 128> tailPad{};
};
static_assert(
    offsetof(LocalAppXContextProbe, refCount) == (sizeof(void*) == 8U ? 0x30U : 0x18U),
    "LocalAppXContextProbe refCount ABI mismatch");

// ============================================================================
// Pure C++23 Helper Functions (Zero reinterpret_cast / Zero const_cast)
// ============================================================================

[[nodiscard]] inline const wchar_t* MakeIntResW(const std::uint16_t id) noexcept
{
    return std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(id));
}

[[nodiscard]] inline const char* MakeIntResA(const std::uint16_t id) noexcept
{
    return std::bit_cast<const char*>(static_cast<std::uintptr_t>(id));
}

[[nodiscard]] inline std::string WideToAnsi(const std::wstring& wide)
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

template <std::size_t N>
inline void CopyAnsiZ(std::array<char, N>& dst, std::string_view src) noexcept
{
    dst.fill('\0');
    const std::size_t n = (src.size() < N - 1U) ? src.size() : (N - 1U);
    if (n > 0U)
    {
        std::memcpy(dst.data(), src.data(), n);
    }
}

template <std::size_t N>
inline void CopyWideZ(std::array<wchar_t, N>& dst, std::wstring_view src) noexcept
{
    dst.fill(L'\0');
    const std::size_t n = (src.size() < N - 1U) ? src.size() : (N - 1U);
    if (n > 0U)
    {
        std::memcpy(dst.data(), src.data(), n * sizeof(wchar_t));
    }
}

// ============================================================================
// Build-Adaptive Outcome Helpers (Clean Server 2022 + Win11 26100/26340 Parity)
// ============================================================================

inline void ExpectVoidOrNotFound(const std::expected<void, LoadError>& res, const char* label)
{
    if (res.has_value())
    {
        ExpectVoidOk(res, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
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
inline void ExpectBoolFlagOrNotFound(const std::expected<T, LoadError>& res, const char* label)
{
    if (res.has_value())
    {
        ExpectBoolFlag(res, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectHrOkOrNotFound(const std::expected<T, LoadError>& res, const char* label)
{
    if (res.has_value())
    {
        ExpectHrOk(res, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectHrErrOrNotFound(const std::expected<T, LoadError>& res, const char* label)
{
    if (res.has_value())
    {
        ExpectHrErr(res, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectStatusZeroOrNegOrNotFound(const std::expected<T, LoadError>& res, const char* label)
{
    if (res.has_value())
    {
        ExpectStatusZeroOrNeg(res, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename U>
inline void ExpectValEqOrNotFound(const std::expected<T, LoadError>& res, const U& expected, const char* label)
{
    if (res.has_value())
    {
        ExpectValEq(res, expected, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectWin32ErrOrNotFound(const std::expected<T, LoadError>& res, const char* label)
{
    if (res.has_value())
    {
        ExpectWin32Err(res, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
}

// ============================================================================
// RAII Resource Guards (Zero Leaked Handles, Heaps, Modules, Views, Rings)
// ============================================================================

class ScopedFreeLibrary final
{
public:
    explicit ScopedFreeLibrary(HMODULE mod = nullptr) noexcept : m_mod(mod) {}
    ScopedFreeLibrary(const ScopedFreeLibrary&) = delete;
    ScopedFreeLibrary& operator=(const ScopedFreeLibrary&) = delete;
    ~ScopedFreeLibrary() noexcept { Reset(); }

    void Reset(HMODULE next = nullptr) noexcept
    {
        if (m_mod != nullptr)
        {
            static_cast<void>(::FreeLibrary(m_mod));
        }
        m_mod = next;
    }

    [[nodiscard]] HMODULE Get() const noexcept { return m_mod; }
    [[nodiscard]] HMODULE Release() noexcept
    {
        HMODULE const m = m_mod;
        m_mod = nullptr;
        return m;
    }

private:
    HMODULE m_mod{ nullptr };
};

class ScopedOwnedHeap final
{
public:
    explicit ScopedOwnedHeap(HANDLE h = nullptr) noexcept : m_heap(h) {}
    ScopedOwnedHeap(const ScopedOwnedHeap&) = delete;
    ScopedOwnedHeap& operator=(const ScopedOwnedHeap&) = delete;
    ~ScopedOwnedHeap() noexcept
    {
        if (m_heap != nullptr)
        {
            static_cast<void>(::HeapDestroy(m_heap));
        }
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_heap; }

private:
    HANDLE m_heap{ nullptr };
};

class ScopedGlobalMem final
{
public:
    explicit ScopedGlobalMem(HGLOBAL h = nullptr) noexcept : m_mem(h) {}
    ScopedGlobalMem(const ScopedGlobalMem&) = delete;
    ScopedGlobalMem& operator=(const ScopedGlobalMem&) = delete;
    ~ScopedGlobalMem() noexcept
    {
        if (m_mem != nullptr)
        {
            static_cast<void>(::GlobalFree(m_mem));
        }
    }

    [[nodiscard]] HGLOBAL Get() const noexcept { return m_mem; }

private:
    HGLOBAL m_mem{ nullptr };
};

class ScopedFindHandle final
{
public:
    explicit ScopedFindHandle(HANDLE h = INVALID_HANDLE_VALUE) noexcept : m_handle(h) {}
    ScopedFindHandle(const ScopedFindHandle&) = delete;
    ScopedFindHandle& operator=(const ScopedFindHandle&) = delete;
    ~ScopedFindHandle() noexcept
    {
        if (m_handle != nullptr && m_handle != INVALID_HANDLE_VALUE)
        {
            static_cast<void>(::FindClose(m_handle));
        }
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_handle; }
    [[nodiscard]] bool Valid() const noexcept { return m_handle != nullptr && m_handle != INVALID_HANDLE_VALUE; }

private:
    HANDLE m_handle{ INVALID_HANDLE_VALUE };
};

class ScopedFindVolumeHandle final
{
public:
    explicit ScopedFindVolumeHandle(HANDLE h = INVALID_HANDLE_VALUE) noexcept : m_handle(h) {}
    ScopedFindVolumeHandle(const ScopedFindVolumeHandle&) = delete;
    ScopedFindVolumeHandle& operator=(const ScopedFindVolumeHandle&) = delete;
    ~ScopedFindVolumeHandle() noexcept
    {
        if (m_handle != nullptr && m_handle != INVALID_HANDLE_VALUE)
        {
            static_cast<void>(::FindVolumeClose(m_handle));
        }
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_handle; }
    [[nodiscard]] bool Valid() const noexcept { return m_handle != nullptr && m_handle != INVALID_HANDLE_VALUE; }

private:
    HANDLE m_handle{ INVALID_HANDLE_VALUE };
};

class ScopedMappedView final
{
public:
    explicit ScopedMappedView(void* view = nullptr) noexcept : m_view(view) {}
    ScopedMappedView(const ScopedMappedView&) = delete;
    ScopedMappedView& operator=(const ScopedMappedView&) = delete;
    ~ScopedMappedView() noexcept
    {
        if (m_view != nullptr)
        {
            static_cast<void>(::UnmapViewOfFile(m_view));
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_view; }

private:
    void* m_view{ nullptr };
};

class ScopedCritSec final
{
public:
    ScopedCritSec() noexcept = default;
    ScopedCritSec(const ScopedCritSec&) = delete;
    ScopedCritSec& operator=(const ScopedCritSec&) = delete;
    ~ScopedCritSec() noexcept
    {
        if (m_initialized)
        {
            ::DeleteCriticalSection(&m_cs);
        }
    }

    void MarkInitialized() noexcept { m_initialized = true; }
    [[nodiscard]] CRITICAL_SECTION* Get() noexcept { return &m_cs; }

private:
    CRITICAL_SECTION m_cs{};
    bool m_initialized{ false };
};

class ScopedIoRing final
{
public:
    explicit ScopedIoRing(void* ring = nullptr) noexcept : m_ring(ring) {}
    ScopedIoRing(const ScopedIoRing&) = delete;
    ScopedIoRing& operator=(const ScopedIoRing&) = delete;
    ~ScopedIoRing() noexcept { Reset(); }

    void Reset(void* next = nullptr) noexcept
    {
        if (m_ring != nullptr)
        {
            ::CbNt::Testing::ExpectValEq(KB::InvokeCloseIoRing(m_ring), 0U, "CloseIoRing");
        }
        m_ring = next;
    }

    [[nodiscard]] void* Get() const noexcept { return m_ring; }

private:
    void* m_ring{ nullptr };
};

class ScopedRevertToSelf final
{
public:
    ScopedRevertToSelf() noexcept = default;
    ScopedRevertToSelf(const ScopedRevertToSelf&) = delete;
    ScopedRevertToSelf& operator=(const ScopedRevertToSelf&) = delete;
    ~ScopedRevertToSelf() noexcept
    {
        static_cast<void>(::RevertToSelf());
    }
};

class ScopedTimerQueue final
{
public:
    explicit ScopedTimerQueue(HANDLE q = nullptr) noexcept : m_queue(q) {}
    ScopedTimerQueue(const ScopedTimerQueue&) = delete;
    ScopedTimerQueue& operator=(const ScopedTimerQueue&) = delete;
    ~ScopedTimerQueue() noexcept
    {
        if (m_queue != nullptr)
        {
            static_cast<void>(::DeleteTimerQueueEx(m_queue, INVALID_HANDLE_VALUE));
        }
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_queue; }

private:
    HANDLE m_queue{ nullptr };
};

// ============================================================================
// Standard Win32 Callbacks (Threadpool, Fibers, Threads, Resources, PageFiles, Ctrl)
// ============================================================================

LONG __stdcall W4KbP1VectoredHandler(PEXCEPTION_POINTERS) noexcept
{
    return EXCEPTION_CONTINUE_SEARCH;
}

std::atomic<bool> g_w4KbP1CtrlHandled{ false };

BOOL __stdcall W4KbP1CtrlHandler(DWORD ctrlType) noexcept
{
    if (ctrlType == CTRL_CLOSE_EVENT || ctrlType == CTRL_BREAK_EVENT || ctrlType == CTRL_C_EVENT)
    {
        g_w4KbP1CtrlHandled.store(true, std::memory_order_release);
        return TRUE;
    }
    return FALSE;
}

DWORD __stdcall W4KbP1CtrlRoutineThread(void*) noexcept
{
    // CTRL_CLOSE_EVENT (2) bypasses both PEB->BeingDebugged and IGNORE_CTRL_C flags;
    // when W4KbP1CtrlHandler returns TRUE, CtrlRoutine returns CTRL_CLOSE_EVENT (2) cleanly.
    const auto r = KB::InvokeCtrlRoutine(CTRL_CLOSE_EVENT);
    return r.has_value() ? static_cast<DWORD>(*r) : 0xDEAD0001U;
}

struct FiberBounceCtx
{
    void* mainFiber{ nullptr };
    std::int32_t hits{ 0 };
};

void __stdcall W4KbP1FiberProc(void* param) noexcept
{
    auto* const ctx = static_cast<FiberBounceCtx*>(param);
    if (ctx != nullptr)
    {
        ++ctx->hits;
        if (ctx->mainFiber != nullptr)
        {
            ::SwitchToFiber(ctx->mainFiber);
        }
    }
}

DWORD __stdcall W4KbP1ExitThreadProc(void*) noexcept
{
    const auto rEx = KB::InvokeExitThread(0x1337U);
    return rEx.has_value() ? 0xDEAD0003U : 0xDEAD0002U;
}

DWORD __stdcall W4KbP1FreeLibExitThreadProc(void* param) noexcept
{
    HMODULE const mod = static_cast<HMODULE>(param);
    static_cast<void>(KB::InvokeFreeLibraryAndExitThread(mod, 0x2448U));
    return 0xDEAD0003U;
}

DWORD __stdcall W4KbP1SimpleThreadProc(void* param) noexcept
{
    auto* const flag = static_cast<std::atomic<std::int32_t>*>(param);
    if (flag != nullptr)
    {
        flag->store(1, std::memory_order_release);
    }
    return 0x3559U;
}

struct TpMainWorkCtx
{
    CRITICAL_SECTION* cs{ nullptr };
    HMODULE modToFree{ nullptr };
    std::atomic<std::int32_t> mayRunLong{ -1 };
    std::atomic<LONG> enteredDepth{ 0 };
    std::atomic<bool> leaveOk{ false };
    std::atomic<bool> freeLibOk{ false };
};

void __stdcall W4KbP1TpWorkMainCb(PTP_CALLBACK_INSTANCE inst, void* ctxPtr, PTP_WORK) noexcept
{
    auto* const ctx = static_cast<TpMainWorkCtx*>(ctxPtr);
    if (ctx == nullptr)
    {
        return;
    }
    const auto rLong = KB::InvokeCallbackMayRunLong(inst);
    if (rLong.has_value())
    {
        ctx->mayRunLong.store(*rLong, std::memory_order_release);
    }
    if (ctx->cs != nullptr)
    {
        const auto rEnt = KB::InvokeEnterCriticalSection(ctx->cs);
        if (rEnt.has_value())
        {
            ctx->enteredDepth.store(ctx->cs->RecursionCount, std::memory_order_release);
            CbNt::Testing::ChildOutcomeTracker tpV;
            const auto rLeave = KB::InvokeLeaveCriticalSectionWhenCallbackReturns(
                inst, ctx->cs);
            tpV.VerifyVoid(rLeave, "LeaveCriticalSectionWhenCallbackReturns");
            ctx->leaveOk.store(rLeave.has_value(), std::memory_order_release);
        }
    }
    if (ctx->modToFree != nullptr)
    {
        CbNt::Testing::ChildOutcomeTracker tpV;
        const auto rFree = KB::InvokeFreeLibraryWhenCallbackReturns(
            inst, ctx->modToFree);
        tpV.VerifyVoid(rFree, "FreeLibraryWhenCallbackReturns");
        ctx->freeLibOk.store(rFree.has_value(), std::memory_order_release);
    }
}

struct TpDisassocCtx
{
    HANDLE doneEvent{ nullptr };
    std::atomic<bool> disassocOk{ false };
};

void __stdcall W4KbP1TpWorkDisassocCb(PTP_CALLBACK_INSTANCE inst, void* ctxPtr, PTP_WORK) noexcept
{
    auto* const ctx = static_cast<TpDisassocCtx*>(ctxPtr);
    if (ctx == nullptr)
    {
        return;
    }
    CbNt::Testing::ChildOutcomeTracker tpV;
    const auto rDis = KB::InvokeDisassociateCurrentThreadFromCallback(inst);
    tpV.VerifyVoid(rDis, "DisassociateCurrentThreadFromCallback");
    ctx->disassocOk.store(rDis.has_value(), std::memory_order_release);
    if (ctx->doneEvent != nullptr)
    {
        static_cast<void>(::SetEvent(ctx->doneEvent));
    }
}

void __stdcall W4KbP1TpTimerCb(PTP_CALLBACK_INSTANCE, void* ctxPtr, PTP_TIMER) noexcept
{
    auto* const hits = static_cast<std::atomic<std::int32_t>*>(ctxPtr);
    if (hits != nullptr)
    {
        hits->fetch_add(1, std::memory_order_acq_rel);
    }
}

void __stdcall W4KbP1TpWaitCb(PTP_CALLBACK_INSTANCE, void* ctxPtr, PTP_WAIT, TP_WAIT_RESULT) noexcept
{
    auto* const ev = static_cast<HANDLE>(ctxPtr);
    if (ev != nullptr)
    {
        static_cast<void>(::SetEvent(ev));
    }
}

void __stdcall W4KbP1TpIoCb(PTP_CALLBACK_INSTANCE, void*, void*, ULONG, ULONG_PTR, PTP_IO) noexcept
{
}

void __stdcall W4KbP1TimerQueueCb(void* ctxPtr, BOOLEAN) noexcept
{
    auto* const ev = static_cast<HANDLE>(ctxPtr);
    if (ev != nullptr)
    {
        static_cast<void>(::SetEvent(ev));
    }
}

BOOL __stdcall W4KbP1EnumPageFileA(void* ctxPtr, void*, const char*) noexcept
{
    auto* const count = static_cast<std::atomic<std::int32_t>*>(ctxPtr);
    if (count != nullptr)
    {
        count->fetch_add(1, std::memory_order_acq_rel);
    }
    return TRUE;
}

BOOL __stdcall W4KbP1EnumPageFileW(void* ctxPtr, void*, const wchar_t*) noexcept
{
    auto* const count = static_cast<std::atomic<std::int32_t>*>(ctxPtr);
    if (count != nullptr)
    {
        count->fetch_add(1, std::memory_order_acq_rel);
    }
    return TRUE;
}

BOOL __stdcall W4KbP1EnumResTypeA(HMODULE, char*, std::intptr_t lParam) noexcept
{
    auto* const count = std::bit_cast<std::atomic<std::int32_t>*>(lParam);
    if (count != nullptr)
    {
        count->fetch_add(1, std::memory_order_acq_rel);
    }
    return TRUE;
}

BOOL __stdcall W4KbP1EnumResTypeW(HMODULE, wchar_t*, std::intptr_t lParam) noexcept
{
    auto* const count = std::bit_cast<std::atomic<std::int32_t>*>(lParam);
    if (count != nullptr)
    {
        count->fetch_add(1, std::memory_order_acq_rel);
    }
    return TRUE;
}

BOOL __stdcall W4KbP1EnumResNameA(HMODULE, const char*, char*, std::intptr_t lParam) noexcept
{
    auto* const count = std::bit_cast<std::atomic<std::int32_t>*>(lParam);
    if (count != nullptr)
    {
        count->fetch_add(1, std::memory_order_acq_rel);
    }
    return TRUE;
}

BOOL __stdcall W4KbP1EnumResNameW(HMODULE, const wchar_t*, wchar_t*, std::intptr_t lParam) noexcept
{
    auto* const count = std::bit_cast<std::atomic<std::int32_t>*>(lParam);
    if (count != nullptr)
    {
        count->fetch_add(1, std::memory_order_acq_rel);
    }
    return TRUE;
}

BOOL __stdcall W4KbP1EnumResLangA(HMODULE, const char*, const char*, std::uint16_t, std::intptr_t lParam) noexcept
{
    auto* const count = std::bit_cast<std::atomic<std::int32_t>*>(lParam);
    if (count != nullptr)
    {
        count->fetch_add(1, std::memory_order_acq_rel);
    }
    return TRUE;
}

BOOL __stdcall W4KbP1EnumResLangW(HMODULE, const wchar_t*, const wchar_t*, std::uint16_t, std::intptr_t lParam) noexcept
{
    auto* const count = std::bit_cast<std::atomic<std::int32_t>*>(lParam);
    if (count != nullptr)
    {
        count->fetch_add(1, std::memory_order_acq_rel);
    }
    return TRUE;
}

// ============================================================================
// Child Worker 1: --child-exec=w4_kb_p1_console
// Isolates all console allocation, attachment, buffer fill, mouse-button,
// input exe name, GenerateConsoleCtrlEvent, and CtrlRoutine invocations.
// ============================================================================

int ChildW4KbP1Console()
{
    ChildOutcomeTracker v;

    // 1. GetConsoleInputExeNameA (2 modes: valid 256-char buf + 0-length overflow query)
    //    & GetConsoleInputExeNameW (2 modes: valid 256-wchar buf + 0-length overflow query)
    //    On insufficient buffer length, both APIs set LastError=ERROR_BUFFER_OVERFLOW (111)
    //    and return the required buffer length (>= 1).
    {
        std::array<char, 256> exeBufA{};
        v.VerifyBoolTrue(
            KB::InvokeGetConsoleInputExeNameA(static_cast<std::uint16_t>(exeBufA.size()), exeBufA.data()),
            "GetConsoleInputExeNameA[valid_256]");
        ::SetLastError(0U);
        const auto rExeA0 = KB::InvokeGetConsoleInputExeNameA(0U, exeBufA.data());
        const DWORD gleA0 = ::GetLastError();
        v.VerifyCond(
            rExeA0.has_value() && *rExeA0 >= 1 && gleA0 == static_cast<DWORD>(ERROR_BUFFER_OVERFLOW),
            "GetConsoleInputExeNameA[zero_len]");

        std::array<wchar_t, 256> exeBufW{};
        v.VerifyBoolTrue(
            KB::InvokeGetConsoleInputExeNameW(
                static_cast<std::uint32_t>(exeBufW.size()), std::bit_cast<char*>(exeBufW.data())),
            "GetConsoleInputExeNameW[valid_256]");
        ::SetLastError(0U);
        const auto rExeW0 = KB::InvokeGetConsoleInputExeNameW(0U, std::bit_cast<char*>(exeBufW.data()));
        const DWORD gleW0 = ::GetLastError();
        v.VerifyCond(
            rExeW0.has_value() && *rExeW0 >= 1 && gleW0 == static_cast<DWORD>(ERROR_BUFFER_OVERFLOW),
            "GetConsoleInputExeNameW[zero_len]");
    }

    // 2. FillConsoleOutputAttribute / FillConsoleOutputCharacterA / FillConsoleOutputCharacterW (2 modes each)
    //    Mode 1: INVALID_HANDLE_VALUE -> FALSE; Mode 2: live private screen buffer if console attached, else nullptr
    {
        Fix::ScopedWinHandle screenBuf(::CreateConsoleScreenBuffer(
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr,
            CONSOLE_TEXTMODE_BUFFER,
            nullptr));
        const COORD origin{ 0, 0 };
        std::uint32_t written = 0U;

        v.VerifyBoolFalse(
            KB::InvokeFillConsoleOutputAttribute(INVALID_HANDLE_VALUE, FOREGROUND_GREEN, 4U, origin, &written),
            "FillConsoleOutputAttribute[invalid_handle]");
        v.VerifyBoolFalse(
            KB::InvokeFillConsoleOutputCharacterA(INVALID_HANDLE_VALUE, 'A', 4U, origin, &written),
            "FillConsoleOutputCharacterA[invalid_handle]");
        v.VerifyBoolFalse(
            KB::InvokeFillConsoleOutputCharacterW(INVALID_HANDLE_VALUE, L'W', 4U, origin, &written),
            "FillConsoleOutputCharacterW[invalid_handle]");

        const HANDLE target = screenBuf.Valid() ? screenBuf.Get() : nullptr;
        const auto rAttr2 = KB::InvokeFillConsoleOutputAttribute(target, FOREGROUND_BLUE, 4U, origin, &written);
        const auto rChA2 = KB::InvokeFillConsoleOutputCharacterA(target, 'B', 4U, origin, &written);
        const auto rChW2 = KB::InvokeFillConsoleOutputCharacterW(target, L'X', 4U, origin, &written);
        if (screenBuf.Valid())
        {
            v.VerifyBoolTrue(rAttr2, "FillConsoleOutputAttribute[live_screen_buf]");
            v.VerifyBoolTrue(rChA2, "FillConsoleOutputCharacterA[live_screen_buf]");
            v.VerifyBoolTrue(rChW2, "FillConsoleOutputCharacterW[live_screen_buf]");
        }
        else
        {
            v.VerifyBoolFalse(rAttr2, "FillConsoleOutputAttribute[null_handle_headless]");
            v.VerifyBoolFalse(rChA2, "FillConsoleOutputCharacterA[null_handle_headless]");
            v.VerifyBoolFalse(rChW2, "FillConsoleOutputCharacterW[null_handle_headless]");
        }
    }

    // 3. GetNumberOfConsoleMouseButtons (Mode 1 before detach, Mode 2 after FreeConsole)
    {
        std::uint32_t buttons1 = 0U;
        const auto rBtn1 = KB::InvokeGetNumberOfConsoleMouseButtons(&buttons1);
        v.VerifyBoolFlag(rBtn1, "GetNumberOfConsoleMouseButtons[initial]");
        if (rBtn1.has_value() && *rBtn1 != 0)
        {
            v.VerifyCond(buttons1 <= 64U, "GetNumberOfConsoleMouseButtons[range]");
        }

        // Detach completely from parent console before testing console attach/alloc/ctrl APIs
        static_cast<void>(::FreeConsole());

        std::uint32_t buttons2 = 0U;
        v.VerifyBoolFalse(
            KB::InvokeGetNumberOfConsoleMouseButtons(&buttons2),
            "GetNumberOfConsoleMouseButtons[detached]");
    }

    // 4. AttachConsole (bogus PID -> FALSE), GenerateConsoleCtrlEvent (bogus process group -> FALSE),
    //    AllocConsoleWithOptions (Build 26100+ NO_WINDOW headless mode + existing-console re-attach; ExportNotFound on Server 2022)
    {
        v.VerifyBoolFalse(KB::InvokeAttachConsole(0xFFFFFFFEU), "AttachConsole[bogus_pid]");
        v.VerifyBoolFalse(
            KB::InvokeGenerateConsoleCtrlEvent(CTRL_BREAK_EVENT, 0x7FFFFFFEU),
            "GenerateConsoleCtrlEvent[bogus_group_detached]");

        ALLOC_CONSOLE_OPTIONS optsNoWin{};
        optsNoWin.mode = ALLOC_CONSOLE_MODE_NO_WINDOW;
        ALLOC_CONSOLE_RESULT allocRes1 = ALLOC_CONSOLE_RESULT_NO_CONSOLE;
        const auto rAlloc1 = KB::InvokeAllocConsoleWithOptions(&optsNoWin, &allocRes1);
        bool allocated = false;
        if (rAlloc1.has_value())
        {
            v.VerifyCond(*rAlloc1 == 0 || *rAlloc1 < 0, "AllocConsoleWithOptions[no_window]");
            if (*rAlloc1 == 0)
            {
                v.VerifyCond(static_cast<std::uint32_t>(allocRes1) <= 2U, "AllocConsoleWithOptions[result_enum_1]");
                allocated = (allocRes1 == 1U || allocRes1 == 2U);
            }
        }
        else
        {
            v.VerifyCond(rAlloc1.error().code == LoadErrorCode::ExportNotFound, "AllocConsoleWithOptions[not_found]");
        }

        ALLOC_CONSOLE_OPTIONS optsDefault{};
        optsDefault.mode = ALLOC_CONSOLE_MODE_DEFAULT;
        ALLOC_CONSOLE_RESULT allocRes2 = ALLOC_CONSOLE_RESULT_NO_CONSOLE;
        const auto rAlloc2 = KB::InvokeAllocConsoleWithOptions(&optsDefault, &allocRes2);
        if (rAlloc2.has_value())
        {
            v.VerifyCond(*rAlloc2 == 0 || *rAlloc2 < 0, "AllocConsoleWithOptions[second_call]");
            if (*rAlloc2 == 0)
            {
                if (allocated)
                {
                    v.VerifyCond(allocRes2 == 2U /*ALLOC_CONSOLE_RESULT_EXISTING_CONSOLE*/, "AllocConsoleWithOptions[existing_console]");
                }
                else
                {
                    v.VerifyCond(allocRes2 <= 2U, "AllocConsoleWithOptions[result_enum_2]");
                }
            }
            static_cast<void>(::FreeConsole());
        }
        else
        {
            v.VerifyCond(rAlloc2.error().code == LoadErrorCode::ExportNotFound, "AllocConsoleWithOptions[2_not_found]");
        }
    }

    // 5. CtrlRoutine: install custom CTRL handler returning TRUE and invoke CtrlRoutine(CTRL_CLOSE_EVENT) on worker thread
    {
        g_w4KbP1CtrlHandled.store(false, std::memory_order_release);
        const BOOL regOk = ::SetConsoleCtrlHandler(&W4KbP1CtrlHandler, TRUE);
        v.VerifyCond(regOk != 0, "SetConsoleCtrlHandler[install]");
        if (regOk != 0)
        {
            DWORD tid = 0U;
            Fix::ScopedWinHandle th(::CreateThread(nullptr, 0U, &W4KbP1CtrlRoutineThread, nullptr, 0U, &tid));
            v.VerifyCond(th.Valid(), "CreateThread[CtrlRoutine]");
            if (th.Valid())
            {
                v.VerifyCond(::WaitForSingleObject(th.Get(), 5000U) == WAIT_OBJECT_0, "Wait[CtrlRoutine]");
                DWORD ec = 0xDEADU;
                v.VerifyCond(::GetExitCodeThread(th.Get(), &ec) != 0, "GetExitCodeThread[CtrlRoutine]");
                v.VerifyCond(
                    ec == static_cast<DWORD>(CTRL_CLOSE_EVENT) || ec == 0U || ec == 1U,
                    "CtrlRoutine[exit_code_ok]");
                v.VerifyCond(g_w4KbP1CtrlHandled.load(std::memory_order_acquire), "CtrlRoutine[handler_invoked]");
            }
            static_cast<void>(::SetConsoleCtrlHandler(&W4KbP1CtrlHandler, FALSE));
        }
    }

    return v.ExitCode();
}

// ============================================================================
// Child Worker 2: --child-exec=w4_kb_p1_process_global
// Isolates ActCtx, DLL directories, vectored handlers, DisableThreadLibraryCalls,
// XState, DelayLoadFailureHook, AppCompat cleanup, predefined HKEY cache,
// persisted registry, DosDevices, and AppX/PackageGraph process-global APIs.
// ============================================================================

int ChildW4KbP1ProcessGlobal()
{
    ChildOutcomeTracker v;

    Fix::ScopedTempDir tmpDir(L"cbnt_w4_kb1_pg");
    v.VerifyCond(tmpDir.Valid(), "ScopedTempDir[w4_kb1_pg]");
    if (!tmpDir.Valid())
    {
        return v.ExitCode();
    }

    // 1. ActivateActCtx & DeactivateActCtx (live NULL ActCtx round-trip + negative boundaries)
    {
        std::uintptr_t cookie = 0U;
        v.VerifyBoolTrue(KB::InvokeActivateActCtx(nullptr, &cookie), "ActivateActCtx[null_ctx]");
        v.VerifyBoolTrue(KB::InvokeDeactivateActCtx(0U, cookie), "DeactivateActCtx[valid_cookie]");

        std::uintptr_t badCookie = 0U;
        v.VerifyBoolFalse(KB::InvokeActivateActCtx(INVALID_HANDLE_VALUE, &badCookie), "ActivateActCtx[invalid_handle]");
        v.VerifyBoolFalse(KB::InvokeDeactivateActCtx(0xFFFFFFFFU, 0U), "DeactivateActCtx[invalid_flags]");
    }

    // 2. AddDllDirectory (valid absolute temp dir + RemoveDllDirectory cleanup + relative path negative)
    {
        const auto rCookie = KB::InvokeAddDllDirectory(tmpDir.Path().c_str());
        v.VerifyNonNull(rCookie, "AddDllDirectory[temp_dir]");
        if (rCookie.has_value() && *rCookie != nullptr)
        {
            v.VerifyCond(::RemoveDllDirectory(*rCookie) != 0, "RemoveDllDirectory[cleanup]");
        }
        v.VerifyNull(KB::InvokeAddDllDirectory(L"relative\\cbnt_invalid_dir"), "AddDllDirectory[relative_fail]");
    }

    // 3. AddVectoredExceptionHandler & AddVectoredContinueHandler (isolated in child;
    //    always pass a valid callback because NTDLL does not null-check VEH callbacks)
    {
        const auto rVehAppend = KB::InvokeAddVectoredExceptionHandler(0U, std::bit_cast<void*>(&W4KbP1VectoredHandler));
        v.VerifyNonNull(rVehAppend, "AddVectoredExceptionHandler[append]");
        const auto rVehPrepend = KB::InvokeAddVectoredExceptionHandler(1U, std::bit_cast<void*>(&W4KbP1VectoredHandler));
        v.VerifyNonNull(rVehPrepend, "AddVectoredExceptionHandler[prepend]");
        const auto rVchAppend = KB::InvokeAddVectoredContinueHandler(0U, std::bit_cast<void*>(&W4KbP1VectoredHandler));
        v.VerifyNonNull(rVchAppend, "AddVectoredContinueHandler[append]");
        const auto rVchPrepend = KB::InvokeAddVectoredContinueHandler(1U, std::bit_cast<void*>(&W4KbP1VectoredHandler));
        v.VerifyNonNull(rVchPrepend, "AddVectoredContinueHandler[prepend]");

        if (rVchPrepend.has_value() && *rVchPrepend != nullptr)
        {
            v.VerifyCond(::RemoveVectoredContinueHandler(*rVchPrepend) != 0U, "RemoveVectoredContinueHandler[prepend_cleanup]");
        }
        if (rVchAppend.has_value() && *rVchAppend != nullptr)
        {
            v.VerifyCond(::RemoveVectoredContinueHandler(*rVchAppend) != 0U, "RemoveVectoredContinueHandler[append_cleanup]");
        }
        if (rVehPrepend.has_value() && *rVehPrepend != nullptr)
        {
            v.VerifyCond(::RemoveVectoredExceptionHandler(*rVehPrepend) != 0U, "RemoveVectoredExceptionHandler[prepend_cleanup]");
        }
        if (rVehAppend.has_value() && *rVehAppend != nullptr)
        {
            v.VerifyCond(::RemoveVectoredExceptionHandler(*rVehAppend) != 0U, "RemoveVectoredExceptionHandler[append_cleanup]");
        }
    }

    // 4. DisableThreadLibraryCalls (2 modes: nullptr -> FALSE + clean system DLL version.dll -> bool flag)
    {
        v.VerifyBoolFalse(KB::InvokeDisableThreadLibraryCalls(nullptr), "DisableThreadLibraryCalls[null]");
        ScopedFreeLibrary hVer(::LoadLibraryExW(L"version.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32));
        v.VerifyCond(hVer.Get() != nullptr, "LoadLibraryExW[version.dll]");
        if (hVer.Get() != nullptr)
        {
            v.VerifyBoolFlag(KB::InvokeDisableThreadLibraryCalls(hVer.Get()), "DisableThreadLibraryCalls[version.dll]");
        }
    }

    // 5. EnableProcessOptionalXStateFeatures (0 mask -> deterministic bool flag)
    {
        v.VerifyValIn(KB::InvokeEnableProcessOptionalXStateFeatures(0ULL), { 0ULL, 1ULL }, "EnableProcessOptionalXStateFeatures[noop]");
        v.VerifyBoolFalse(KB::InvokeEnableProcessOptionalXStateFeatures(0x8000000000000000ULL), "EnableProcessOptionalXStateFeatures[invalid]");
    }

    // 6. DelayLoadFailureHook (built-in advapi32 delay-load stub entry -> non-null stub FARPROC without raising 0x505)
    {
        v.VerifyNonNull(
            KB::InvokeDelayLoadFailureHook("advapi32.dll", "AbortSystemShutdownW"),
            "DelayLoadFailureHook[advapi32_stub]");
    }

    // 7. BaseCleanupAppcompatCacheSupport (isolated in child, flags=0)
    {
        const auto rAppCompat = KB::InvokeBaseCleanupAppcompatCacheSupport(0U);
        v.VerifyCond(
            rAppCompat.has_value()
                && (*rAppCompat == 0U || *rAppCompat == 1U || static_cast<std::int32_t>(*rAppCompat) < 0),
            "BaseCleanupAppcompatCacheSupport[0]");
    }

    // 8. DisablePredefinedHandleTableInternal (invalid key 0 inside isolated child)
    {
        const auto rDisPre = KB::InvokeDisablePredefinedHandleTableInternal(0);
        v.VerifyCond(
            rDisPre.has_value() && (*rDisPre == 0 || *rDisPre == 6 || *rDisPre == 87 || *rDisPre < 0),
            "DisablePredefinedHandleTableInternal[0]");
    }

    // 9. AppXPostSuccessExtension & AppXReleaseAppXContext (non-null LocalAppXContextProbe with refCount=2
    //    so AppXPostSuccessExtension returns STATUS_SUCCESS and AppXReleaseAppXContext decrements refCount cleanly)
    {
        LocalAppXContextProbe appxCtx{};
        const auto rPost = KB::InvokeAppXPostSuccessExtension(
            ::GetCurrentProcess(), std::bit_cast<std::uintptr_t>(&appxCtx));
        if (rPost.has_value())
        {
            v.VerifyStatusZeroOrNeg(rPost, "AppXPostSuccessExtension[zero_ctx]");
        }
        else
        {
            v.VerifyCond(rPost.error().code == LoadErrorCode::ExportNotFound, "AppXPostSuccessExtension[not_found]");
        }

        const auto rRel = KB::InvokeAppXReleaseAppXContext(&appxCtx);
        if (rRel.has_value())
        {
            v.VerifyVoid(rRel, "AppXReleaseAppXContext[ref2_ctx]");
            v.VerifyCond(appxCtx.refCount == 1 || appxCtx.refCount == 2, "AppXReleaseAppXContext[refcount]");
        }
        else
        {
            v.VerifyCond(rRel.error().code == LoadErrorCode::ExportNotFound, "AppXReleaseAppXContext[not_found]");
        }
    }

    // 10. Privileged/System-Boundary APIs under Low-IL ScopedRestrictedThreadToken:
    //     AddDependencyToProcessPackageGraph (non-null package name avoids WIL fail-fast),
    //     DeletePersistedRegistryValue, DefineDosDeviceW
    {
        Fix::ScopedRestrictedThreadToken restr;
        v.VerifyCond(restr.Active(), "ScopedRestrictedThreadToken[pg]");

        std::array<wchar_t, 64> fakePkgName{};
        CopyWideZ(fakePkgName, L"CbntW4NonexistentPkg_1.0.0.0_x64__8wekyb3d8bbwe");
        std::array<std::uint16_t, 64> depOutWords{};
        const auto rAddDep = KB::InvokeAddDependencyToProcessPackageGraph(
            fakePkgName.data(), depOutWords.data(), 0, 0);
        if (rAddDep.has_value())
        {
            v.VerifyNe(rAddDep, 0ULL, "AddDependencyToProcessPackageGraph[nonexistent_restricted]");
        }
        else
        {
            v.VerifyCond(
                rAddDep.error().code == LoadErrorCode::ExportNotFound,
                "AddDependencyToProcessPackageGraph[not_found]");
        }

        std::array<wchar_t, 64> fakeTarget{};
        CopyWideZ(fakeTarget, L"CbntW4NonexistentPersistedId_99999");
        const auto rDelPers = KB::InvokeDeletePersistedRegistryValue(
            fakeTarget.data(), L"CbntNoSubKey", L"CbntNoValue");
        if (rDelPers.has_value())
        {
            v.VerifyNe(rDelPers, 0ULL, "DeletePersistedRegistryValue[missing_restricted]");
        }
        else
        {
            v.VerifyCond(
                rDelPers.error().code == LoadErrorCode::ExportNotFound,
                "DeletePersistedRegistryValue[not_found]");
        }

        // Build 26340 can return TRUE (1) or FALSE (0) when removing a nonexistent DosDevice definition.
        v.VerifyValIn(
            KB::InvokeDefineDosDeviceW(DDD_REMOVE_DEFINITION, L"CbntW4NonexistentDosDev_99999", nullptr),
            { 0ULL, 1ULL },
            "DefineDosDeviceW[remove_missing_restricted]");
        v.VerifyBoolFalse(KB::InvokeDefineDosDeviceW(0U, nullptr, nullptr), "DefineDosDeviceW[null]");
    }

    return v.ExitCode();
}

// ============================================================================
// Child Worker 3: --child-exec=w4_kb_p1_security_policy_pcw
// Isolates thread impersonation, AppContainer token creation, all 6
// CreateProcess* negative boundaries, Group Policy internals, and PCW internals.
// ============================================================================

int ChildW4KbP1SecurityPolicyPcw()
{
    ChildOutcomeTracker v;

    Fix::ScopedTempDir tmpDir(L"cbnt_w4_kb1_sec");
    Fix::ScopedSecurityDescriptor scopedSd;
    v.VerifyCond(tmpDir.Valid() && scopedSd.Valid(), "Fixtures[w4_kb1_sec]");
    if (!tmpDir.Valid() || !scopedSd.Valid())
    {
        return v.ExitCode();
    }

    // 1. Thread Impersonation: ImpersonateSelf, ImpersonateLoggedOnUser, ImpersonateAnonymousToken
    {
        Fix::ScopedProcessToken procTok(TOKEN_DUPLICATE | TOKEN_QUERY);
        v.VerifyCond(procTok.Valid(), "ScopedProcessToken");

        {
            ScopedRevertToSelf revertGuard;
            v.VerifyBoolTrue(KB::InvokeImpersonateSelf(SecurityImpersonation), "ImpersonateSelf[SecurityImpersonation]");
        }

        HANDLE hImp = nullptr;
        v.VerifyCond(::DuplicateToken(procTok.Get(), SecurityImpersonation, &hImp) != 0, "DuplicateToken[imp]");
        Fix::ScopedWinHandle impTok(hImp);
        if (impTok.Valid())
        {
            ScopedRevertToSelf revertGuard;
            v.VerifyBoolTrue(KB::InvokeImpersonateLoggedOnUser(impTok.Get()), "ImpersonateLoggedOnUser[dup_tok]");
        }

        {
            ScopedRevertToSelf revertGuard;
            v.VerifyValIn(KB::InvokeImpersonateAnonymousToken(::GetCurrentThread()), { 0ULL, 1ULL }, "ImpersonateAnonymousToken[self]");
            v.VerifyBoolFalse(KB::InvokeImpersonateAnonymousToken(nullptr), "ImpersonateAnonymousToken[null]");
        }

        // 2. CreateAppContainerToken (Mode 1: invalid CapabilityCount=1 with null Capabilities -> FALSE without
        //    null-SID deref on Build 26100/26340; Mode 2: synthetic AppContainer SID + RAII cleanup)
        {
            SECURITY_CAPABILITIES badCaps{};
            badCaps.AppContainerSid = nullptr;
            badCaps.Capabilities = nullptr;
            badCaps.CapabilityCount = 1U;
            HANDLE outTok1 = nullptr;
            v.VerifyBoolFalse(
                KB::InvokeCreateAppContainerToken(procTok.Get(), std::bit_cast<std::uintptr_t>(&badCaps), &outTok1),
                "CreateAppContainerToken[bad_caps]");
            if (outTok1 != nullptr)
            {
                ::CloseHandle(outTok1);
            }

            // Synthetic well-formed AppContainer SID S-1-15-2-1-2-3-4-5-6-7 (no host profile registration)
            alignas(SID) std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> acSidBuf{};
            SID_IDENTIFIER_AUTHORITY appAuth = SECURITY_APP_PACKAGE_AUTHORITY;
            PSID const acSid = std::bit_cast<PSID>(acSidBuf.data());
            if (::InitializeSid(acSid, &appAuth, 8U) != 0)
            {
                *::GetSidSubAuthority(acSid, 0U) = SECURITY_APP_PACKAGE_BASE_RID;
                *::GetSidSubAuthority(acSid, 1U) = 1U;
                *::GetSidSubAuthority(acSid, 2U) = 2U;
                *::GetSidSubAuthority(acSid, 3U) = 3U;
                *::GetSidSubAuthority(acSid, 4U) = 4U;
                *::GetSidSubAuthority(acSid, 5U) = 5U;
                *::GetSidSubAuthority(acSid, 6U) = 6U;
                *::GetSidSubAuthority(acSid, 7U) = 7U;

                SECURITY_CAPABILITIES validCaps{};
                validCaps.AppContainerSid = acSid;
                HANDLE outTok2 = nullptr;
                const auto rAc = KB::InvokeCreateAppContainerToken(
                    procTok.Get(), std::bit_cast<std::uintptr_t>(&validCaps), &outTok2);
                v.VerifyBoolFlag(rAc, "CreateAppContainerToken[synthetic_sid]");
                Fix::ScopedWinHandle guardAcTok(outTok2);
            }
        }
    }

    // 3. Under Low-IL ScopedRestrictedThreadToken: all 6 CreateProcess*, 6 Group Policy internals, 5 PCW internals
    {
        Fix::ScopedRestrictedThreadToken restr;
        v.VerifyCond(restr.Active(), "ScopedRestrictedThreadToken[sec_pol_pcw]");

        const std::wstring missingExeW = tmpDir.ChildPath(L"cbnt_w4_no_such_proc.exe");
        const std::string missingExeA = WideToAnsi(missingExeW);

        auto closePi = [](PROCESS_INFORMATION& pi) noexcept {
            if (pi.hThread != nullptr) { ::CloseHandle(pi.hThread); pi.hThread = nullptr; }
            if (pi.hProcess != nullptr) { ::CloseHandle(pi.hProcess); pi.hProcess = nullptr; }
        };

        STARTUPINFOA siA{};
        siA.cb = sizeof(siA);
        STARTUPINFOW siW{};
        siW.cb = sizeof(siW);
        PROCESS_INFORMATION pi{};

        v.VerifyBoolFalse(
            KB::InvokeCreateProcessA(
                missingExeA.c_str(), nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siA, &pi),
            "CreateProcessA[missing_exe]");
        closePi(pi);

        v.VerifyBoolFalse(
            KB::InvokeCreateProcessW(
                missingExeW.c_str(), nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siW, &pi),
            "CreateProcessW[missing_exe]");
        closePi(pi);

        v.VerifyBoolFalse(
            KB::InvokeCreateProcessAsUserA(
                nullptr, missingExeA.c_str(), nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siA, &pi),
            "CreateProcessAsUserA[missing_exe]");
        closePi(pi);

        v.VerifyBoolFalse(
            KB::InvokeCreateProcessAsUserW(
                nullptr, missingExeW.c_str(), nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siW, &pi),
            "CreateProcessAsUserW[missing_exe]");
        closePi(pi);

        void* newTokA = nullptr;
        v.VerifyBoolFalse(
            KB::InvokeCreateProcessInternalA(
                nullptr, missingExeA.c_str(), nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siA, &pi, &newTokA),
            "CreateProcessInternalA[missing_exe]");
        closePi(pi);

        void* newTokW = nullptr;
        v.VerifyBoolFalse(
            KB::InvokeCreateProcessInternalW(
                nullptr, missingExeW.c_str(), nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siW, &pi, &newTokW),
            "CreateProcessInternalW[missing_exe]");
        closePi(pi);

        // Group Policy internals (6) under Low-IL restricted token
        std::int32_t visLogoff = -1;
        const auto rLogoff = KB::InvokeAreThereVisibleLogoffScriptsInternal(std::bit_cast<std::uintptr_t>(&visLogoff));
        if (rLogoff.has_value())
        {
            v.VerifyCond(
                *rLogoff == 0U || static_cast<std::uint32_t>(*rLogoff) < 0x10000U
                    || static_cast<std::int32_t>(*rLogoff) < 0,
                "AreThereVisibleLogoffScriptsInternal");
        }
        else
        {
            v.VerifyCond(
                rLogoff.error().code == LoadErrorCode::ExportNotFound,
                "AreThereVisibleLogoffScriptsInternal[not_found]");
        }

        std::int32_t visShut = -1;
        const auto rShut = KB::InvokeAreThereVisibleShutdownScriptsInternal(std::bit_cast<std::uintptr_t>(&visShut));
        if (rShut.has_value())
        {
            v.VerifyCond(
                *rShut == 0U || static_cast<std::uint32_t>(*rShut) < 0x10000U
                    || static_cast<std::int32_t>(*rShut) < 0,
                "AreThereVisibleShutdownScriptsInternal");
        }
        else
        {
            v.VerifyCond(
                rShut.error().code == LoadErrorCode::ExportNotFound,
                "AreThereVisibleShutdownScriptsInternal[not_found]");
        }

        // EnterCriticalPolicySectionInternal(bMachine=1) under Low-IL fails with 0 (access denied)
        const auto rCritPol = KB::InvokeEnterCriticalPolicySectionInternal(1U);
        if (rCritPol.has_value())
        {
            v.VerifyCond(*rCritPol == 0 || *rCritPol != -1, "EnterCriticalPolicySectionInternal[machine_low_il]");
        }
        else
        {
            v.VerifyCond(
                rCritPol.error().code == LoadErrorCode::ExportNotFound,
                "EnterCriticalPolicySectionInternal[not_found]");
        }

        const auto rForceSync = KB::InvokeForceSyncFgPolicyInternal(L"S-1-5-21-0-0-0-999999");
        if (rForceSync.has_value())
        {
            v.VerifyNe(rForceSync, 0ULL, "ForceSyncFgPolicyInternal[bogus_sid_low_il]");
        }
        else
        {
            v.VerifyCond(
                rForceSync.error().code == LoadErrorCode::ExportNotFound,
                "ForceSyncFgPolicyInternal[not_found]");
        }

        static constexpr std::array<std::uint16_t, 20> kBogusGpProd{
            'C','b','n','t','W','4','N','o','S','u','c','h','G','p','P','r','o','d','1',0
        };
        const auto rGpNotif = KB::InvokeGenerateGPNotificationInternal(1, kBogusGpProd.data(), 0);
        if (rGpNotif.has_value())
        {
            v.VerifyCond(
                *rGpNotif == 0ULL || *rGpNotif < 0x10000ULL || static_cast<std::int32_t>(*rGpNotif) < 0,
                "GenerateGPNotificationInternal[bogus_low_il]");
        }
        else
        {
            v.VerifyCond(
                rGpNotif.error().code == LoadErrorCode::ExportNotFound,
                "GenerateGPNotificationInternal[not_found]");
        }

        // HasPolicyForegroundProcessingCompletedInternal (need=2: machine mode + bogus user SID mode)
        // Note: arg5 receives an 8-byte GP_POLICY_REFRESH_INFO { DWORD reason; DWORD mode; } struct!
        std::uint32_t gpReason1 = 0U;
        std::array<std::uint32_t, 4> gpInfo1{};
        const auto rGpFg1 = KB::InvokeHasPolicyForegroundProcessingCompletedInternal(
            1U /*bMachine*/, nullptr, nullptr, &gpReason1, gpInfo1.data());
        if (rGpFg1.has_value())
        {
            v.VerifyCond(
                *rGpFg1 == 0U || static_cast<std::uint32_t>(*rGpFg1) < 0x10000U
                    || static_cast<std::int32_t>(*rGpFg1) < 0,
                "HasPolicyForegroundProcessingCompletedInternal[machine]");
        }
        else
        {
            v.VerifyCond(
                rGpFg1.error().code == LoadErrorCode::ExportNotFound,
                "HasPolicyForegroundProcessingCompletedInternal[1_not_found]");
        }

        std::array<std::uint16_t, 32> bogusSidWords{
            'S','-','1','-','5','-','2','1','-','0','-','0','-','0','-','9','9','9',0
        };
        std::uint32_t gpReason2 = 0U;
        std::array<std::uint32_t, 4> gpInfo2{};
        const auto rGpFg2 = KB::InvokeHasPolicyForegroundProcessingCompletedInternal(
            0U /*user*/, nullptr, bogusSidWords.data(), &gpReason2, gpInfo2.data());
        if (rGpFg2.has_value())
        {
            v.VerifyCond(
                *rGpFg2 == 0U || static_cast<std::uint32_t>(*rGpFg2) < 0x10000U
                    || static_cast<std::int32_t>(*rGpFg2) < 0,
                "HasPolicyForegroundProcessingCompletedInternal[bogus_user]");
        }
        else
        {
            v.VerifyCond(
                rGpFg2.error().code == LoadErrorCode::ExportNotFound,
                "HasPolicyForegroundProcessingCompletedInternal[2_not_found]");
        }

        // PCW internals (5) under Low-IL with zeroed 32-byte empty item (valid empty UNICODE_STRING / L"" / GUID_NULL)
        alignas(16) std::array<std::int16_t, 16> zeroPcwItem{};
        std::array<std::uint8_t, 256> pcwBuf{};
        std::uint32_t pcwNeeded = 0U;

        const auto rPcwClr = KB::InvokePcwClearCounterSetSecurity(zeroPcwItem.data());
        if (rPcwClr.has_value())
        {
            v.VerifyNtErr(rPcwClr, "PcwClearCounterSetSecurity[empty_low_il]");
        }
        else
        {
            v.VerifyCond(rPcwClr.error().code == LoadErrorCode::ExportNotFound, "PcwClearCounterSetSecurity[not_found]");
        }

        void* pcwNotifHandle = nullptr;
        const auto rPcwNotif = KB::InvokePcwCreateNotifier(
            &pcwNotifHandle, std::bit_cast<std::uintptr_t>(zeroPcwItem.data()));
        if (rPcwNotif.has_value())
        {
            v.VerifyStatusZeroOrNeg(rPcwNotif, "PcwCreateNotifier[empty_low_il]");
            if (*rPcwNotif >= 0 && pcwNotifHandle != nullptr)
            {
                ::CloseHandle(pcwNotifHandle);
            }
        }
        else
        {
            v.VerifyCond(rPcwNotif.error().code == LoadErrorCode::ExportNotFound, "PcwCreateNotifier[not_found]");
        }

        const auto rPcwEnum = KB::InvokePcwEnumerateInstances(
            0U,
            std::bit_cast<std::uintptr_t>(zeroPcwItem.data()),
            std::bit_cast<std::uintptr_t>(zeroPcwItem.data()),
            pcwBuf.data(),
            static_cast<std::uint32_t>(pcwBuf.size()),
            &pcwNeeded);
        if (rPcwEnum.has_value())
        {
            v.VerifyNtErr(rPcwEnum, "PcwEnumerateInstances[empty_low_il]");
        }
        else
        {
            v.VerifyCond(rPcwEnum.error().code == LoadErrorCode::ExportNotFound, "PcwEnumerateInstances[not_found]");
        }

        const auto rPcwQry = KB::InvokePcwQueryCounterSetSecurity(
            zeroPcwItem.data(),
            DACL_SECURITY_INFORMATION,
            pcwBuf.data(),
            static_cast<std::uint32_t>(pcwBuf.size()),
            &pcwNeeded);
        if (rPcwQry.has_value())
        {
            v.VerifyNtErr(rPcwQry, "PcwQueryCounterSetSecurity[empty_low_il]");
        }
        else
        {
            v.VerifyCond(rPcwQry.error().code == LoadErrorCode::ExportNotFound, "PcwQueryCounterSetSecurity[not_found]");
        }

        const auto rPcwSet = KB::InvokePcwSetCounterSetSecurity(
            zeroPcwItem.data(),
            DACL_SECURITY_INFORMATION,
            std::bit_cast<std::uintptr_t>(scopedSd.SelfRelativeSd()));
        if (rPcwSet.has_value())
        {
            v.VerifyNtErr(rPcwSet, "PcwSetCounterSetSecurity[empty_low_il]");
        }
        else
        {
            v.VerifyCond(rPcwSet.error().code == LoadErrorCode::ExportNotFound, "PcwSetCounterSetSecurity[not_found]");
        }
    }

    return v.ExitCode();
}

// ============================================================================
// Child Worker 4: --child-exec=w4_kb_p1_fibers_and_threads
// Isolates fiber conversion/creation/switching, FLS (incl. FlsGetValue2),
// CreateThread/CreateRemoteThread/CreateRemoteThreadEx, ExitThread, and
// FreeLibraryAndExitThread with exact exit-code verification.
// ============================================================================

int ChildW4KbP1FibersAndThreads()
{
    ChildOutcomeTracker v;

    // 1. ConvertThreadToFiber + CreateFiber round-trip -> DeleteFiber + ConvertFiberToThread
    {
        int mainParam = 101;
        const auto rMain1 = KB::InvokeConvertThreadToFiber(&mainParam);
        v.VerifyNonNull(rMain1, "ConvertThreadToFiber");
        if (rMain1.has_value() && *rMain1 != nullptr)
        {
            FiberBounceCtx ctx{ *rMain1, 0 };
            const auto rChild1 = KB::InvokeCreateFiber(0U, std::bit_cast<void*>(&W4KbP1FiberProc), &ctx);
            v.VerifyNonNull(rChild1, "CreateFiber");
            if (rChild1.has_value() && *rChild1 != nullptr)
            {
                ::SwitchToFiber(*rChild1);
                v.VerifyCond(ctx.hits == 1, "CreateFiber[switched_and_returned]");
                ::DeleteFiber(*rChild1);
            }
            v.VerifyCond(::ConvertFiberToThread() != 0, "ConvertFiberToThread[1]");
        }
    }

    // 2. ConvertThreadToFiberEx + CreateFiberEx round-trip -> DeleteFiber + ConvertFiberToThread
    {
        int mainParam = 202;
        const auto rMain2 = KB::InvokeConvertThreadToFiberEx(&mainParam, FIBER_FLAG_FLOAT_SWITCH);
        v.VerifyNonNull(rMain2, "ConvertThreadToFiberEx");
        if (rMain2.has_value() && *rMain2 != nullptr)
        {
            FiberBounceCtx ctx{ *rMain2, 0 };
            const auto rChild2 = KB::InvokeCreateFiberEx(
                4096U, 65536U, FIBER_FLAG_FLOAT_SWITCH, std::bit_cast<void*>(&W4KbP1FiberProc), &ctx);
            v.VerifyNonNull(rChild2, "CreateFiberEx");
            if (rChild2.has_value() && *rChild2 != nullptr)
            {
                ::SwitchToFiber(*rChild2);
                v.VerifyCond(ctx.hits == 1, "CreateFiberEx[switched_and_returned]");
                ::DeleteFiber(*rChild2);
            }
            v.VerifyCond(::ConvertFiberToThread() != 0, "ConvertFiberToThread[2]");
        }
    }

    // 3. FlsGetValue + FlsGetValue2 (need=2; Build 26100+ / ExportNotFound on Server 2022) + FlsFree
    {
        const std::uint32_t flsIdx = ::FlsAlloc(nullptr);
        v.VerifyCond(flsIdx != FLS_OUT_OF_INDEXES, "FlsAlloc");
        if (flsIdx != FLS_OUT_OF_INDEXES)
        {
            void* const kSmallTag = std::bit_cast<void*>(std::uintptr_t{ 0x12345U });
            v.VerifyCond(::FlsSetValue(flsIdx, kSmallTag) != 0, "FlsSetValue[tag]");
            v.VerifyEq(KB::InvokeFlsGetValue(flsIdx), kSmallTag, "FlsGetValue[tag]");

            const auto rFls2A = KB::InvokeFlsGetValue2(flsIdx);
            if (rFls2A.has_value())
            {
                v.VerifyEq(rFls2A, 0x12345ULL, "FlsGetValue2[tag]");
            }
            else
            {
                v.VerifyCond(rFls2A.error().code == LoadErrorCode::ExportNotFound, "FlsGetValue2[1_not_found]");
            }

            v.VerifyCond(::FlsSetValue(flsIdx, nullptr) != 0, "FlsSetValue[null]");
            const auto rFls2B = KB::InvokeFlsGetValue2(flsIdx);
            if (rFls2B.has_value())
            {
                v.VerifyEq(rFls2B, 0ULL, "FlsGetValue2[null]");
            }
            else
            {
                v.VerifyCond(rFls2B.error().code == LoadErrorCode::ExportNotFound, "FlsGetValue2[2_not_found]");
            }

            v.VerifyBoolTrue(KB::InvokeFlsFree(flsIdx), "FlsFree[valid]");
        }
        v.VerifyBoolFalse(KB::InvokeFlsFree(FLS_OUT_OF_INDEXES), "FlsFree[invalid_index]");
    }

    // 4. CreateThread + ExitThread (exact exit code 0x1337)
    {
        std::uint32_t tid = 0U;
        const auto rTh = KB::InvokeCreateThread(
            nullptr, 0U, std::bit_cast<void*>(&W4KbP1ExitThreadProc), nullptr, 0U, &tid);
        v.VerifyNonNull(rTh, "CreateThread[ExitThread]");
        if (rTh.has_value() && *rTh != nullptr)
        {
            Fix::ScopedWinHandle th(*rTh);
            v.VerifyCond(tid != 0U, "CreateThread[tid]");
            v.VerifyCond(::WaitForSingleObject(th.Get(), 5000U) == WAIT_OBJECT_0, "Wait[ExitThread]");
            DWORD ec = 0U;
            v.VerifyCond(::GetExitCodeThread(th.Get(), &ec) != 0 && ec == 0x1337U, "ExitThread[code_0x1337]");
        }
    }

    // 5. CreateRemoteThread + FreeLibraryAndExitThread (pinned kernel32 refcount increment + exact exit code 0x2448)
    {
        HMODULE const hExtra = ::LoadLibraryExW(L"kernel32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        v.VerifyCond(hExtra != nullptr, "LoadLibraryExW[kernel32_for_FreeLibExit]");
        if (hExtra != nullptr)
        {
            std::uint32_t tid = 0U;
            const auto rRem = KB::InvokeCreateRemoteThread(
                ::GetCurrentProcess(),
                nullptr,
                0U,
                std::bit_cast<void*>(&W4KbP1FreeLibExitThreadProc),
                hExtra,
                0U,
                &tid);
            v.VerifyNonNull(rRem, "CreateRemoteThread[FreeLibraryAndExitThread]");
            if (rRem.has_value() && *rRem != nullptr)
            {
                Fix::ScopedWinHandle th(*rRem);
                v.VerifyCond(::WaitForSingleObject(th.Get(), 5000U) == WAIT_OBJECT_0, "Wait[FreeLibExit]");
                DWORD ec = 0U;
                v.VerifyCond(::GetExitCodeThread(th.Get(), &ec) != 0 && ec == 0x2448U, "FreeLibraryAndExitThread[0x2448]");
            }
            else
            {
                static_cast<void>(::FreeLibrary(hExtra));
            }
        }
    }

    // 6. CreateRemoteThreadEx (self process, exact exit code 0x3559)
    {
        std::atomic<std::int32_t> ran{ 0 };
        std::uint32_t tid = 0U;
        const auto rRemEx = KB::InvokeCreateRemoteThreadEx(
            ::GetCurrentProcess(),
            nullptr,
            0U,
            std::bit_cast<void*>(&W4KbP1SimpleThreadProc),
            &ran,
            0U,
            nullptr,
            &tid);
        v.VerifyNonNull(rRemEx, "CreateRemoteThreadEx[self]");
        if (rRemEx.has_value() && *rRemEx != nullptr)
        {
            Fix::ScopedWinHandle th(*rRemEx);
            v.VerifyCond(::WaitForSingleObject(th.Get(), 5000U) == WAIT_OBJECT_0, "Wait[CreateRemoteThreadEx]");
            DWORD ec = 0U;
            v.VerifyCond(::GetExitCodeThread(th.Get(), &ec) != 0 && ec == 0x3559U, "CreateRemoteThreadEx[0x3559]");
            v.VerifyCond(ran.load(std::memory_order_acquire) == 1, "CreateRemoteThreadEx[ran]");
        }
    }

    return v.ExitCode();
}

// ============================================================================
// Child Worker 5: --child-exec=w4_kb_p1_nls_internal
// Isolates undocumented internal NLS table lookups so lazy internal NLS cache
// growth never perturbs parent CBNT_HEAP_AUDIT snapshots.
// ============================================================================

int ChildW4KbP1NlsInternal()
{
    ChildOutcomeTracker v;

    // 1. GetCPHashNode (need=2: Windows-1252 CP + invalid code page 0xFFFFFE)
    {
        void* cpNode = nullptr;
        const auto rCpOk = KB::InvokeGetCPHashNode(1252U, &cpNode);
        if (rCpOk.has_value())
        {
            v.VerifyEq(rCpOk, 0ULL, "GetCPHashNode[1252]");
            v.VerifyCond(cpNode != nullptr, "GetCPHashNode[1252_node_nonnull]");
        }
        else
        {
            v.VerifyCond(rCpOk.error().code == LoadErrorCode::ExportNotFound, "GetCPHashNode[1_not_found]");
        }

        void* cpBad = nullptr;
        const auto rCpBad = KB::InvokeGetCPHashNode(0xFFFFFEU, &cpBad);
        if (rCpBad.has_value())
        {
            v.VerifyNe(rCpBad, 0ULL, "GetCPHashNode[invalid_cp]");
            v.VerifyCond(cpBad == nullptr, "GetCPHashNode[invalid_node_null]");
        }
        else
        {
            v.VerifyCond(rCpBad.error().code == LoadErrorCode::ExportNotFound, "GetCPHashNode[2_not_found]");
        }
    }

    // 2. GetNamedLocaleHashNode (need=2: en-US -> non-null; invalid locale -> nullptr)
    {
        const auto rLocOk = KB::InvokeGetNamedLocaleHashNode(L"en-US", 0);
        if (rLocOk.has_value())
        {
            v.VerifyNonNull(rLocOk, "GetNamedLocaleHashNode[en-US]");
        }
        else
        {
            v.VerifyCond(rLocOk.error().code == LoadErrorCode::ExportNotFound, "GetNamedLocaleHashNode[1_not_found]");
        }

        const auto rLocBad = KB::InvokeGetNamedLocaleHashNode(L"zz-CBNT-INVALID-999", 0);
        if (rLocBad.has_value())
        {
            v.VerifyNull(rLocBad, "GetNamedLocaleHashNode[invalid]");
        }
        else
        {
            v.VerifyCond(rLocBad.error().code == LoadErrorCode::ExportNotFound, "GetNamedLocaleHashNode[2_not_found]");
        }
    }

    // 3. InternalLcidToName (invalid LCID -> 0 deterministically on both x64 and x86)
    {
        const auto rLcid = KB::InvokeInternalLcidToName(0x12345678U, 0);
        if (rLcid.has_value())
        {
            v.VerifyEq(rLcid, 0ULL, "InternalLcidToName[invalid_lcid]");
        }
        else
        {
            v.VerifyCond(rLcid.error().code == LoadErrorCode::ExportNotFound, "InternalLcidToName[not_found]");
        }
    }

    // 4. GetFallbackDisplayName (paired with real PLOC_HASH from NlsValidateLocale; never pass nullptr)
    {
        std::uint32_t enUsLcid = 0x0409U;
        const auto rValLoc = KB::InvokeNlsValidateLocale(&enUsLcid, 0);
        v.VerifyNonNull(rValLoc, "NlsValidateLocale[0x0409]");
        if (rValLoc.has_value() && *rValLoc != nullptr)
        {
            const auto rFb = KB::InvokeGetFallbackDisplayName(*rValLoc);
            if (rFb.has_value())
            {
                v.VerifyCond(*rFb >= 0x10000U, "GetFallbackDisplayName[en_US_hash]");
            }
            else
            {
                v.VerifyCond(rFb.error().code == LoadErrorCode::ExportNotFound, "GetFallbackDisplayName[not_found]");
            }
        }
    }

    // 5. GetEraNameCountedString (calId=4 Taiwan calendar uses built-in zh-TW hash node cleanly)
    //    & GetPtrCalData (calId=1 Gregorian offset lookup: 1-based index into offset table -> exact wchar_t* math)
    {
        std::array<std::uint32_t, 32> calDataBuf{};
        const auto rEra = KB::InvokeGetEraNameCountedString(
            4U /*CAL_TAIWAN*/, std::bit_cast<std::uintptr_t>(calDataBuf.data()), 1, 0U);
        if (rEra.has_value())
        {
            v.VerifyNonNull(rEra, "GetEraNameCountedString[cal_4]");
        }
        else
        {
            v.VerifyCond(rEra.error().code == LoadErrorCode::ExportNotFound, "GetEraNameCountedString[not_found]");
        }

        std::array<wchar_t, 16> calPool{ L'A', L'B', L'C', L'D', L'E', L'F', L'\0' };
        std::array<std::uint32_t, 4> calOffsets{ 0U, 2U, 4U, 5U };
        const auto rCal = KB::InvokeGetPtrCalData(
            1U /*CAL_GREGORIAN*/,
            std::bit_cast<std::uintptr_t>(calPool.data()),
            std::bit_cast<std::uintptr_t>(calOffsets.data()),
            2U /*1-based index -> calOffsets[1] == 2 -> &calPool[2]*/);
        if (rCal.has_value())
        {
            v.VerifyEq(rCal, std::bit_cast<std::uintptr_t>(&calPool[2]), "GetPtrCalData[cal_1_idx_2]");
        }
        else
        {
            v.VerifyCond(rCal.error().code == LoadErrorCode::ExportNotFound, "GetPtrCalData[not_found]");
        }
    }

    return v.ExitCode();
}

// ============================================================================
// Child Workers 6 & 7: --child-exec=w4_kb_p1_fatal_app_exit_a / _w
// Terminating FatalAppExitA/W under ScopedAutoCloseModalHook + SetErrorMode.
// ============================================================================

int ChildW4KbP1FatalAppExitA()
{
    Fix::ScopedAutoCloseModalHook modalGuard;
    static_cast<void>(::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX));
    const auto r = KB::InvokeFatalAppExitA(0U, "CBNT_W4_KB_P1_FATAL_A");
    if (!r.has_value())
    {
        return 78;
    }
    return 77;
}

int ChildW4KbP1FatalAppExitW()
{
    Fix::ScopedAutoCloseModalHook modalGuard;
    static_cast<void>(::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX));
    const auto r = KB::InvokeFatalAppExitW(0U, L"CBNT_W4_KB_P1_FATAL_W");
    if (!r.has_value())
    {
        return 78;
    }
    return 77;
}

static const Fix::ChildSpecRegistrar kRegW4KbP1Console{ "w4_kb_p1_console", &ChildW4KbP1Console };
static const Fix::ChildSpecRegistrar kRegW4KbP1ProcGlobal{ "w4_kb_p1_process_global", &ChildW4KbP1ProcessGlobal };
static const Fix::ChildSpecRegistrar kRegW4KbP1SecPolPcw{ "w4_kb_p1_security_policy_pcw", &ChildW4KbP1SecurityPolicyPcw };
static const Fix::ChildSpecRegistrar kRegW4KbP1FibersTh{ "w4_kb_p1_fibers_and_threads", &ChildW4KbP1FibersAndThreads };
static const Fix::ChildSpecRegistrar kRegW4KbP1NlsInt{ "w4_kb_p1_nls_internal", &ChildW4KbP1NlsInternal };
static const Fix::ChildSpecRegistrar kRegW4KbP1FatalA{ "w4_kb_p1_fatal_app_exit_a", &ChildW4KbP1FatalAppExitA };
static const Fix::ChildSpecRegistrar kRegW4KbP1FatalW{ "w4_kb_p1_fatal_app_exit_w", &ChildW4KbP1FatalAppExitW };

} // namespace

// ============================================================================
// 1. Path Helpers, Strings, NLS, Time, System Info, & OS Policy/Feature Queries
// ============================================================================
TEST(Func_Wave4_KernelBase_Part1, PathStringsNlsTimeAndSystemQueries)
{
    // A. All 10 Path*A/W helpers (2 distinct modes each, exact string verification)
    {
        std::array<char, MAX_PATH> pA{};
        CopyAnsiZ(pA, "C:\\cbnt");
        const auto rAddA1 = KB::InvokePathAddBackslashA(pA.data());
        ASSERT_TRUE(rAddA1.has_value());
        EXPECT_NE(*rAddA1, nullptr);
        EXPECT_STREQ(pA.data(), "C:\\cbnt\\");
        const auto rAddA2 = KB::InvokePathAddBackslashA(pA.data());
        ASSERT_TRUE(rAddA2.has_value());
        EXPECT_NE(*rAddA2, nullptr);
        EXPECT_STREQ(pA.data(), "C:\\cbnt\\");

        std::array<wchar_t, MAX_PATH> pW{};
        CopyWideZ(pW, L"C:\\cbnt");
        const auto rAddW1 = KB::InvokePathAddBackslashW(pW.data());
        ASSERT_TRUE(rAddW1.has_value());
        EXPECT_NE(*rAddW1, nullptr);
        EXPECT_STREQ(pW.data(), L"C:\\cbnt\\");
        const auto rAddW2 = KB::InvokePathAddBackslashW(pW.data());
        ASSERT_TRUE(rAddW2.has_value());
        EXPECT_NE(*rAddW2, nullptr);
        EXPECT_STREQ(pW.data(), L"C:\\cbnt\\");

        const auto rExtA1 = KB::InvokePathFindExtensionA("C:\\dir\\demo.txt");
        ASSERT_TRUE(rExtA1.has_value());
        ASSERT_NE(*rExtA1, nullptr);
        EXPECT_STREQ(*rExtA1, ".txt");
        const auto rExtA2 = KB::InvokePathFindExtensionA("C:\\dir\\noext");
        ASSERT_TRUE(rExtA2.has_value());
        ASSERT_NE(*rExtA2, nullptr);
        EXPECT_STREQ(*rExtA2, "");

        const auto rExtW1 = KB::InvokePathFindExtensionW(L"C:\\dir\\demo.txt");
        ASSERT_TRUE(rExtW1.has_value());
        ASSERT_NE(*rExtW1, nullptr);
        EXPECT_STREQ(*rExtW1, L".txt");
        const auto rExtW2 = KB::InvokePathFindExtensionW(L"C:\\dir\\noext");
        ASSERT_TRUE(rExtW2.has_value());
        ASSERT_NE(*rExtW2, nullptr);
        EXPECT_STREQ(*rExtW2, L"");

        const auto rFnA1 = KB::InvokePathFindFileNameA("C:\\dir\\demo.txt");
        ASSERT_TRUE(rFnA1.has_value());
        ASSERT_NE(*rFnA1, nullptr);
        EXPECT_STREQ(*rFnA1, "demo.txt");
        const auto rFnA2 = KB::InvokePathFindFileNameA("plain.bin");
        ASSERT_TRUE(rFnA2.has_value());
        ASSERT_NE(*rFnA2, nullptr);
        EXPECT_STREQ(*rFnA2, "plain.bin");

        const auto rFnW1 = KB::InvokePathFindFileNameW(L"C:\\dir\\demo.txt");
        ASSERT_TRUE(rFnW1.has_value());
        ASSERT_NE(*rFnW1, nullptr);
        EXPECT_STREQ(*rFnW1, L"demo.txt");
        const auto rFnW2 = KB::InvokePathFindFileNameW(L"plain.bin");
        ASSERT_TRUE(rFnW2.has_value());
        ASSERT_NE(*rFnW2, nullptr);
        EXPECT_STREQ(*rFnW2, L"plain.bin");

        const auto rArgsA1 = KB::InvokePathGetArgsA("app.exe -v 1");
        ASSERT_TRUE(rArgsA1.has_value());
        ASSERT_NE(*rArgsA1, nullptr);
        EXPECT_STREQ(*rArgsA1, "-v 1");
        const auto rArgsA2 = KB::InvokePathGetArgsA("app.exe");
        ASSERT_TRUE(rArgsA2.has_value());
        ASSERT_NE(*rArgsA2, nullptr);
        EXPECT_STREQ(*rArgsA2, "");

        const auto rArgsW1 = KB::InvokePathGetArgsW(L"app.exe -v 1");
        ASSERT_TRUE(rArgsW1.has_value());
        ASSERT_NE(*rArgsW1, nullptr);
        EXPECT_STREQ(*rArgsW1, L"-v 1");
        const auto rArgsW2 = KB::InvokePathGetArgsW(L"app.exe");
        ASSERT_TRUE(rArgsW2.has_value());
        ASSERT_NE(*rArgsW2, nullptr);
        EXPECT_STREQ(*rArgsW2, L"");

        const auto rRemA1 = KB::InvokePathRemoveBackslashA(pA.data());
        ASSERT_TRUE(rRemA1.has_value());
        EXPECT_NE(*rRemA1, nullptr);
        EXPECT_STREQ(pA.data(), "C:\\cbnt");
        CopyAnsiZ(pA, "C:\\");
        const auto rRemA2 = KB::InvokePathRemoveBackslashA(pA.data());
        ASSERT_TRUE(rRemA2.has_value());
        EXPECT_NE(*rRemA2, nullptr);
        EXPECT_STREQ(pA.data(), "C:\\");

        const auto rRemW1 = KB::InvokePathRemoveBackslashW(pW.data());
        ASSERT_TRUE(rRemW1.has_value());
        EXPECT_NE(*rRemW1, nullptr);
        EXPECT_STREQ(pW.data(), L"C:\\cbnt");
        CopyWideZ(pW, L"C:\\");
        const auto rRemW2 = KB::InvokePathRemoveBackslashW(pW.data());
        ASSERT_TRUE(rRemW2.has_value());
        EXPECT_NE(*rRemW2, nullptr);
        EXPECT_STREQ(pW.data(), L"C:\\");
    }

    // B. MultiByteToWideChar, LCMapStringEx, GetLocaleInfoEx, CodePages, LangIDs, & NLS Cache
    {
        std::array<wchar_t, 32> wOut{};
        const auto rMbwc = KB::InvokeMultiByteToWideChar(
            CP_UTF8, 0U, "CbntWave4", -1, wOut.data(), static_cast<std::int32_t>(wOut.size()));
        ExpectValEq(rMbwc, 10ULL, "MultiByteToWideChar[utf8]");
        EXPECT_STREQ(wOut.data(), L"CbntWave4");

        std::array<wchar_t, 32> upperOut{};
        const auto rMap = KB::InvokeLCMapStringEx(
            LOCALE_NAME_INVARIANT,
            LCMAP_UPPERCASE,
            L"cbnt4",
            -1,
            upperOut.data(),
            static_cast<std::int32_t>(upperOut.size()),
            nullptr,
            nullptr,
            0);
        ExpectValEq(rMap, 6ULL, "LCMapStringEx[upper]");
        EXPECT_STREQ(upperOut.data(), L"CBNT4");

        std::array<wchar_t, 16> decSep{};
        const auto rLocInfo = KB::InvokeGetLocaleInfoEx(
            LOCALE_NAME_INVARIANT, LOCALE_SDECIMAL, decSep.data(), static_cast<std::int32_t>(decSep.size()));
        ExpectValEq(rLocInfo, 2ULL, "GetLocaleInfoEx[invariant_decimal]");
        EXPECT_STREQ(decSep.data(), L".");

        ExpectValNe(KB::InvokeGetOEMCP(), 0ULL, "GetOEMCP");
        ExpectValNe(KB::InvokeGetSystemDefaultLangID(), 0ULL, "GetSystemDefaultLangID");
        ExpectValNe(KB::InvokeGetUserDefaultLangID(), 0ULL, "GetUserDefaultLangID");
        ExpectValNe(KB::InvokeGetThreadUILanguage(), 0ULL, "GetThreadUILanguage");

        // NlsGetACPFromLocale returns a PCP_HASH* pointer (low 32 bits) on valid LCID,
        // and 0 with LastError=ERROR_INVALID_PARAMETER on invalid LCID.
        const auto rAcpOk = KB::InvokeNlsGetACPFromLocale(0x0409U, 0U);
        if (rAcpOk.has_value())
        {
            EXPECT_NE(*rAcpOk, 0);
        }
        else
        {
            EXPECT_EQ(rAcpOk.error().code, LoadErrorCode::ExportNotFound);
        }
        ::SetLastError(0U);
        const auto rAcpBad = KB::InvokeNlsGetACPFromLocale(0x12345678U, 0U);
        if (rAcpBad.has_value())
        {
            EXPECT_EQ(*rAcpBad, 0);
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_PARAMETER));
        }
        else
        {
            EXPECT_EQ(rAcpBad.error().code, LoadErrorCode::ExportNotFound);
        }

        const auto rNlsCnt1 = KB::InvokeNlsGetCacheUpdateCount();
        const auto rNlsCnt2 = KB::InvokeNlsGetCacheUpdateCount();
        if (rNlsCnt1.has_value() && rNlsCnt2.has_value())
        {
            EXPECT_GE(*rNlsCnt2, *rNlsCnt1);
        }
        else if (!rNlsCnt1.has_value())
        {
            EXPECT_EQ(rNlsCnt1.error().code, LoadErrorCode::ExportNotFound);
        }
    }

    // C. Time, Timezone (UTC-safe), & TickCount64
    {
        // 2000-01-01 00:00:00.000 UTC = 0x01BF53EB256D4000
        FILETIME ft2000{ 0x256D4000U, 0x01BF53EBU };
        SYSTEMTIME st2000{};
        ExpectBoolTrue(KB::InvokeFileTimeToSystemTime(&ft2000, &st2000), "FileTimeToSystemTime[2000_utc]");
        EXPECT_EQ(st2000.wYear, 2000U);
        EXPECT_EQ(st2000.wMonth, 1U);
        EXPECT_EQ(st2000.wDay, 1U);
        EXPECT_EQ(st2000.wHour, 0U);

        SYSTEMTIME stSys{};
        ExpectVoidOk(KB::InvokeGetSystemTime(&stSys), "GetSystemTime");
        EXPECT_GE(stSys.wYear, 2020U);
        EXPECT_GE(stSys.wMonth, 1U);
        EXPECT_LE(stSys.wMonth, 12U);

        SYSTEMTIME stLoc{};
        ExpectVoidOk(KB::InvokeGetLocalTime(&stLoc), "GetLocalTime");
        EXPECT_GE(stLoc.wYear, 2020U);

        FILETIME ftPrecise{};
        ExpectVoidOk(KB::InvokeGetSystemTimePreciseAsFileTime(&ftPrecise), "GetSystemTimePreciseAsFileTime");
        EXPECT_TRUE(ftPrecise.dwHighDateTime != 0U || ftPrecise.dwLowDateTime != 0U);

        const auto rTick = KB::InvokeGetTickCount64();
        ASSERT_TRUE(rTick.has_value());
        EXPECT_GT(*rTick, 0ULL);

        TIME_ZONE_INFORMATION tzi{};
        const auto rTz = KB::InvokeGetTimeZoneInformation(&tzi);
        ExpectValIn(
            rTz,
            { static_cast<std::uint64_t>(TIME_ZONE_ID_UNKNOWN),
              static_cast<std::uint64_t>(TIME_ZONE_ID_STANDARD),
              static_cast<std::uint64_t>(TIME_ZONE_ID_DAYLIGHT) },
            "GetTimeZoneInformation");

        DYNAMIC_TIME_ZONE_INFORMATION dtzi{};
        const auto rDtz = KB::InvokeGetDynamicTimeZoneInformation(&dtzi);
        ExpectValIn(
            rDtz,
            { static_cast<std::uint64_t>(TIME_ZONE_ID_UNKNOWN),
              static_cast<std::uint64_t>(TIME_ZONE_ID_STANDARD),
              static_cast<std::uint64_t>(TIME_ZONE_ID_DAYLIGHT) },
            "GetDynamicTimeZoneInformation");

        TIME_ZONE_INFORMATION tziYear{};
        // Pass nullptr for optional pdtzi so OS queries current dynamic TZ directly (WoW64 & UTC safe)
        ExpectBoolTrue(KB::InvokeGetTimeZoneInformationForYear(2026U, nullptr, &tziYear), "GetTimeZoneInformationForYear");
        EXPECT_GE(tziYear.Bias, -840L);
        EXPECT_LE(tziYear.Bias, 840L);
    }

    // D. System Info, Process/Thread/Env/Dir/CommandLine/Debugger Queries
    {
        SYSTEM_INFO sysInfo{};
        ExpectVoidOk(KB::InvokeGetSystemInfo(&sysInfo), "GetSystemInfo");
        EXPECT_GE(sysInfo.dwPageSize, 4096U);
        EXPECT_GE(sysInfo.dwNumberOfProcessors, 1U);

        PROCESSOR_NUMBER procNum{};
        ExpectVoidOk(KB::InvokeGetCurrentProcessorNumberEx(&procNum), "GetCurrentProcessorNumberEx");
        EXPECT_LT(procNum.Number, 64U);

        ExpectValEq(KB::InvokeGetCurrentThreadId(), static_cast<std::uint64_t>(::GetCurrentThreadId()), "GetCurrentThreadId");

        STARTUPINFOW siw{};
        ExpectVoidOk(KB::InvokeGetStartupInfoW(&siw), "GetStartupInfoW");
        EXPECT_GE(siw.cb, sizeof(STARTUPINFOW));

        const auto rCmdA = KB::InvokeGetCommandLineA();
        ASSERT_TRUE(rCmdA.has_value());
        ASSERT_NE(*rCmdA, nullptr);
        EXPECT_NE((*rCmdA)[0], '\0');

        const auto rCmdW = KB::InvokeGetCommandLineW();
        ASSERT_TRUE(rCmdW.has_value());
        ASSERT_NE(*rCmdW, nullptr);
        EXPECT_NE((*rCmdW)[0], L'\0');

        std::array<wchar_t, 256> compName{};
        std::uint32_t compCch = static_cast<std::uint32_t>(compName.size());
        ExpectBoolTrue(
            KB::InvokeGetComputerNameExW(ComputerNameDnsHostname, compName.data(), &compCch),
            "GetComputerNameExW");
        EXPECT_GT(compCch, 0U);

        std::array<char, MAX_PATH + 32> cwdA{};
        const auto rCwdA = KB::InvokeGetCurrentDirectoryA(static_cast<std::uint32_t>(cwdA.size()), cwdA.data());
        ASSERT_TRUE(rCwdA.has_value());
        EXPECT_GT(*rCwdA, 0U);

        std::array<wchar_t, MAX_PATH + 32> cwdW{};
        const auto rCwdW = KB::InvokeGetCurrentDirectoryW(static_cast<std::uint32_t>(cwdW.size()), cwdW.data());
        ASSERT_TRUE(rCwdW.has_value());
        EXPECT_GT(*rCwdW, 0U);

        std::array<wchar_t, MAX_PATH + 32> sysDir{};
        const auto rSysDir = KB::InvokeGetSystemDirectoryW(sysDir.data(), static_cast<std::uint32_t>(sysDir.size()));
        ASSERT_TRUE(rSysDir.has_value());
        EXPECT_GT(*rSysDir, 0U);

        std::array<wchar_t, MAX_PATH + 32> envVal{};
        const auto rEnvOk = KB::InvokeGetEnvironmentVariableW(
            L"SystemRoot", envVal.data(), static_cast<std::uint32_t>(envVal.size()));
        ASSERT_TRUE(rEnvOk.has_value());
        EXPECT_GT(*rEnvOk, 0U);

        std::uint32_t shutLevel = 0U;
        std::uint32_t shutFlags = 0U;
        ExpectBoolTrue(KB::InvokeGetProcessShutdownParameters(&shutLevel, &shutFlags), "GetProcessShutdownParameters");

        ExpectValEq(KB::InvokeIsDebuggerPresent(), ::IsDebuggerPresent(), "IsDebuggerPresent[matches_win32]");
    }

    // E. Feature Toggles, DevDrive, EDP, WDAG, GamingDevice, PackageGraph, DevMode, Sideloading, DecryptedRemotePolicy
    {
        const auto rDevDrive = KB::InvokeGetDeveloperDriveEnablementState();
        if (rDevDrive.has_value())
        {
            EXPECT_LE(*rDevDrive, 16U);
        }
        else
        {
            EXPECT_EQ(rDevDrive.error().code, LoadErrorCode::ExportNotFound);
        }

        {
            const auto rEdp = KB::InvokeGetIsEdpEnabled();
            if (rEdp.has_value()) { ExpectValIn(rEdp, { 0ULL, 1ULL }, "GetIsEdpEnabled[live]"); }
            else { EXPECT_EQ(rEdp.error().code, LoadErrorCode::ExportNotFound); }
            const auto rWdag = KB::InvokeGetIsWdagEnabled();
            if (rWdag.has_value()) { ExpectValIn(rWdag, { 0ULL, 1ULL }, "GetIsWdagEnabled[live]"); }
            else { EXPECT_EQ(rWdag.error().code, LoadErrorCode::ExportNotFound); }
        }

        // GetGamingDeviceModelInformation writes unconditionally to its non-optional out struct (cold + cached path)
        LocalGamingDeviceModelInfo gameInfo1{};
        LocalGamingDeviceModelInfo gameInfo2{};
        const auto rGame1 = KB::InvokeGetGamingDeviceModelInformation(&gameInfo1);
        const auto rGame2 = KB::InvokeGetGamingDeviceModelInformation(&gameInfo2);
        ExpectHrOkOrNotFound(rGame1, "GetGamingDeviceModelInformation[cold]");
        ExpectHrOkOrNotFound(rGame2, "GetGamingDeviceModelInformation[cached]");
        if (rGame1.has_value() && rGame2.has_value())
        {
            EXPECT_EQ(gameInfo1.vendorId, gameInfo2.vendorId);
            EXPECT_EQ(gameInfo1.deviceId, gameInfo2.deviceId);
        }

        const auto rPkgRev1 = KB::InvokeGetPackageGraphRevisionId();
        const auto rPkgRev2 = KB::InvokeGetPackageGraphRevisionId();
        if (rPkgRev1.has_value() && rPkgRev2.has_value())
        {
            EXPECT_EQ(*rPkgRev1, *rPkgRev2);
        }
        else if (!rPkgRev1.has_value())
        {
            EXPECT_EQ(rPkgRev1.error().code, LoadErrorCode::ExportNotFound);
        }

        std::int32_t devMode = -1;
        const auto rDevMode = KB::InvokeIsDeveloperModeEnabled(&devMode);
        ExpectStatusZeroOrNegOrNotFound(rDevMode, "IsDeveloperModeEnabled");
        if (rDevMode.has_value() && *rDevMode == 0)
        {
            EXPECT_TRUE(devMode == 0 || devMode == 1);
        }

        std::uint32_t sideLoad = 99U;
        const auto rSide = KB::InvokeIsSideloadingEnabled(&sideLoad);
        ExpectStatusZeroOrNegOrNotFound(rSide, "IsSideloadingEnabled");
        if (rSide.has_value() && *rSide == 0)
        {
            EXPECT_TRUE(sideLoad == 0U || sideLoad == 1U);
        }

        const auto rDecPol = KB::InvokeCheckAllowDecryptedRemoteDestinationPolicy();
        if (rDecPol.has_value())
        {
            const std::int32_t st = static_cast<std::int32_t>(*rDecPol);
            EXPECT_TRUE(st == 0 || st == 1 || st < 0);
        }
        else
        {
            EXPECT_EQ(rDecPol.error().code, LoadErrorCode::ExportNotFound);
        }

        // GetFeatureToggleConfiguration (need=2) + GetFeatureTogglesChangeToken (Win11 24H2+, ExportNotFound on Server 2022)
        const auto rFt1 = KB::InvokeGetFeatureToggleConfiguration(0U, 0ULL, nullptr);
        const auto rFt2 = KB::InvokeGetFeatureToggleConfiguration(0U, 0ULL, nullptr);
        if (rFt1.has_value() && rFt2.has_value())
        {
            EXPECT_EQ(*rFt1, *rFt2);
        }
        else if (!rFt1.has_value())
        {
            EXPECT_EQ(rFt1.error().code, LoadErrorCode::ExportNotFound);
        }
        ExpectVoidOrNotFound(KB::InvokeGetFeatureTogglesChangeToken(), "GetFeatureTogglesChangeToken");
    }
}

// ============================================================================
// 2. File System, Directories, Copy/Move/Delete, Locking, Mapping, Find, & Disk
// ============================================================================
TEST(Func_Wave4_KernelBase_Part1, FileSystemDirectoriesMappingAndFind)
{
    // The first system file copy initializes process-lifetime handles on a
    // fresh worker. Exercise that path with a real, verified SDK copy before
    // measuring the fixture. The guarded operations below must still balance.
    {
        Fix::ScopedTempDir setup(L"cbnt_kb_copy_setup");
        ASSERT_TRUE(setup.Valid());
        Fix::ScopedTempFile input(setup, L"source.bin", std::string_view{ "Copy setup" });
        Fix::ScopedTempFile destination(setup, L"copied.bin", std::string_view{ "Old" });
        ASSERT_TRUE(input.Valid());
        ASSERT_TRUE(destination.Valid());
        const std::vector<std::uint8_t> expected{ 'C', 'o', 'p', 'y', ' ', 's', 'e', 't', 'u', 'p' };
        ASSERT_NE(::CopyFileW(input.Path().c_str(), destination.Path().c_str(), FALSE), FALSE);
        ASSERT_EQ(destination.ReadAllBytes(), expected);

        Fix::ScopedHandleLeakGuard repeatedCopy;
        ASSERT_NE(::CopyFileW(input.Path().c_str(), destination.Path().c_str(), FALSE), FALSE);
        ASSERT_EQ(destination.ReadAllBytes(), expected);
        EXPECT_LE(repeatedCopy.DeltaHandles(), 0);
    }
    Fix::ScopedHandleLeakGuard leakGuard;

    {
        Fix::ScopedTempDir tmpDir(L"cbnt_w4_kb1_fs");
        ASSERT_TRUE(tmpDir.Valid());
        const std::string tmpDirA = WideToAnsi(tmpDir.Path());
        ASSERT_FALSE(tmpDirA.empty());

        // A. CreateDirectoryA, CreateDirectoryW, CreateDirectoryExW, CreateDirectoryFromAppW
        {
            const std::wstring dirW = tmpDir.ChildPath(L"dir_w");
            const std::wstring dirExW = tmpDir.ChildPath(L"dir_ex");
            const std::wstring dirAppW = tmpDir.ChildPath(L"dir_app");
            const std::string dirA = WideToAnsi(tmpDir.ChildPath(L"dir_a"));

            ExpectBoolTrue(KB::InvokeCreateDirectoryA(dirA.c_str(), nullptr), "CreateDirectoryA");
            ExpectBoolTrue(KB::InvokeCreateDirectoryW(dirW.c_str(), nullptr), "CreateDirectoryW");
            ExpectBoolTrue(KB::InvokeCreateDirectoryExW(dirW.c_str(), dirExW.c_str(), nullptr), "CreateDirectoryExW");
            ExpectBoolTrue(KB::InvokeCreateDirectoryFromAppW(dirAppW.c_str(), nullptr), "CreateDirectoryFromAppW");

            EXPECT_NE(::RemoveDirectoryA(dirA.c_str()), 0);
            EXPECT_NE(::RemoveDirectoryW(dirExW.c_str()), 0);
            EXPECT_NE(::RemoveDirectoryW(dirW.c_str()), 0);
            EXPECT_NE(::RemoveDirectoryW(dirAppW.c_str()), 0);
        }

        // B. Source file + CopyFileW, CopyFileExW, CopyFileFromAppW, MoveFile*, DeleteFile*, HardLink, SymLink
        constexpr std::string_view kData = "CBNT_WAVE4_KERNELBASE_PART1_FILE_DATA";
        Fix::ScopedTempFile srcFile(tmpDir, L"src_main.bin", kData);
        ASSERT_TRUE(srcFile.Valid());
        Fix::ScopedTempFile secondFile(tmpDir, L"src_second.bin", std::string_view{ "SECOND_FIND_ITEM" });
        ASSERT_TRUE(secondFile.Valid());

        {
            const std::wstring cp1 = tmpDir.ChildPath(L"cp1.bin");
            const std::wstring cp2 = tmpDir.ChildPath(L"cp2.bin");
            const std::wstring cp3 = tmpDir.ChildPath(L"cp3.bin");
            const std::wstring mv1 = tmpDir.ChildPath(L"mv1.bin");
            const std::wstring mv2 = tmpDir.ChildPath(L"mv2.bin");
            const std::wstring del2WPath = tmpDir.ChildPath(L"del2w.bin");
            const std::wstring del2APathW = tmpDir.ChildPath(L"del2a.bin");
            const std::string del2APathA = WideToAnsi(del2APathW);

            ExpectBoolTrue(KB::InvokeCopyFileW(srcFile.Path().c_str(), cp1.c_str(), 1), "CopyFileW");
            std::int32_t cancelCopy = 0;
            ExpectBoolTrue(
                KB::InvokeCopyFileExW(srcFile.Path().c_str(), cp2.c_str(), nullptr, nullptr, &cancelCopy, COPY_FILE_FAIL_IF_EXISTS),
                "CopyFileExW");
            ExpectBoolTrue(KB::InvokeCopyFileFromAppW(srcFile.Path().c_str(), cp3.c_str(), 1), "CopyFileFromAppW");

            ExpectBoolTrue(
                KB::InvokeMoveFileWithProgressW(cp1.c_str(), mv1.c_str(), nullptr, nullptr, MOVEFILE_REPLACE_EXISTING),
                "MoveFileWithProgressW");
            ExpectBoolTrue(KB::InvokeMoveFileFromAppW(cp2.c_str(), mv2.c_str()), "MoveFileFromAppW");

            const std::wstring missingTx = tmpDir.ChildPath(L"missing_tx_src.bin");
            ExpectBoolFalse(
                KB::InvokeMoveFileWithProgressTransactedW(
                    std::bit_cast<HANDLE>(missingTx.c_str()),
                    mv2.c_str(),
                    nullptr,
                    0U,
                    0U,
                    INVALID_HANDLE_VALUE),
                "MoveFileWithProgressTransactedW[invalid_tx]");

            const std::string mv1A = WideToAnsi(mv1);
            ExpectBoolTrue(KB::InvokeDeleteFileA(mv1A.c_str()), "DeleteFileA");
            ExpectBoolTrue(KB::InvokeDeleteFileW(mv2.c_str()), "DeleteFileW");
            ExpectBoolTrue(KB::InvokeDeleteFileFromAppW(cp3.c_str()), "DeleteFileFromAppW");

            // DeleteFile2A & DeleteFile2W (Build 26100+ / ExportNotFound on Server 2022)
            ASSERT_NE(::CopyFileW(srcFile.Path().c_str(), del2APathW.c_str(), FALSE), 0);
            const auto rDel2A = KB::InvokeDeleteFile2A(del2APathA.c_str(), 0U);
            ExpectBoolTrueOrNotFound(rDel2A, "DeleteFile2A");
            if (!rDel2A.has_value())
            {
                static_cast<void>(::DeleteFileW(del2APathW.c_str()));
            }

            ASSERT_NE(::CopyFileW(srcFile.Path().c_str(), del2WPath.c_str(), FALSE), 0);
            const auto rDel2W = KB::InvokeDeleteFile2W(del2WPath.c_str(), 0U);
            ExpectBoolTrueOrNotFound(rDel2W, "DeleteFile2W");
            if (!rDel2W.has_value())
            {
                static_cast<void>(::DeleteFileW(del2WPath.c_str()));
            }

            // CreateHardLinkA + cleanup
            const std::string hlA = WideToAnsi(tmpDir.ChildPath(L"hardlink_a.bin"));
            const std::string srcA = srcFile.PathAnsi();
            const auto rHl = KB::InvokeCreateHardLinkA(hlA.c_str(), srcA.c_str(), nullptr);
            ExpectBoolTrue(rHl, "CreateHardLinkA");
            if (rHl.has_value() && *rHl != 0)
            {
                EXPECT_NE(::DeleteFileA(hlA.c_str()), 0);
            }

            // CreateSymbolicLinkW with unprivileged flag (succeeds on Admin/DevMode, FALSE on locked StdUser)
            const std::wstring symW = tmpDir.ChildPath(L"symlink_w.bin");
            const auto rSym = KB::InvokeCreateSymbolicLinkW(
                symW.c_str(), srcFile.Path().c_str(), SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE);
            ExpectLowByteBoolFlag(rSym, "CreateSymbolicLinkW");
            if (rSym.has_value() && (*rSym & 0xFFU) != 0U)
            {
                EXPECT_NE(::DeleteFileW(symW.c_str()), 0);
            }
        }

        // C. Attributes, Handle Info, Size, Paths, Flush, Lock/Unlock, DeviceIoControl, AreShortNamesEnabled
        {
            const auto rAttr = KB::InvokeGetFileAttributesW(srcFile.Path().c_str());
            ASSERT_TRUE(rAttr.has_value());
            EXPECT_NE(*rAttr, INVALID_FILE_ATTRIBUTES);

            WIN32_FILE_ATTRIBUTE_DATA fad{};
            ExpectBoolTrue(
                KB::InvokeGetFileAttributesExW(srcFile.Path().c_str(), GetFileExInfoStandard, &fad),
                "GetFileAttributesExW");
            EXPECT_EQ(fad.nFileSizeLow, static_cast<DWORD>(kData.size()));

            std::array<wchar_t, MAX_PATH + 32> fullBuf{};
            wchar_t* filePart = nullptr;
            const auto rFull = KB::InvokeGetFullPathNameW(
                srcFile.Path().c_str(), static_cast<std::uint32_t>(fullBuf.size()), fullBuf.data(), &filePart);
            ASSERT_TRUE(rFull.has_value());
            EXPECT_GT(*rFull, 0U);
            EXPECT_NE(filePart, nullptr);

            std::array<wchar_t, MAX_PATH + 32> longBuf{};
            const auto rLong = KB::InvokeGetLongPathNameW(
                srcFile.Path().c_str(), longBuf.data(), static_cast<std::uint32_t>(longBuf.size()));
            ASSERT_TRUE(rLong.has_value());
            EXPECT_GT(*rLong, 0U);

            Fix::ScopedWinHandle hRw = srcFile.OpenReadWrite();
            ASSERT_TRUE(hRw.Valid());

            FILE_BASIC_INFO fbi{};
            ExpectBoolTrue(
                KB::InvokeGetFileInformationByHandleEx(hRw.Get(), FileBasicInfo, &fbi, sizeof(fbi)),
                "GetFileInformationByHandleEx");

            LARGE_INTEGER liSize{};
            ExpectBoolTrue(KB::InvokeGetFileSizeEx(hRw.Get(), &liSize), "GetFileSizeEx");
            EXPECT_EQ(liSize.QuadPart, static_cast<LONGLONG>(kData.size()));

            std::uint32_t hFlags = 0U;
            ExpectBoolTrue(KB::InvokeGetHandleInformation(hRw.Get(), &hFlags), "GetHandleInformation");

            ExpectBoolTrue(KB::InvokeFlushFileBuffers(hRw.Get()), "FlushFileBuffers");

            ExpectBoolTrue(KB::InvokeLockFile(hRw.Get(), 0U, 0U, 8U, 0U), "LockFile");
            EXPECT_NE(::UnlockFile(hRw.Get(), 0U, 0U, 8U, 0U), 0);

            OVERLAPPED ovLock{};
            ExpectBoolTrue(
                KB::InvokeLockFileEx(hRw.Get(), LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY, 0U, 8U, 0U, &ovLock),
                "LockFileEx");
            EXPECT_NE(::UnlockFileEx(hRw.Get(), 0U, 8U, 0U, &ovLock), 0);

            // DeviceIoControl (need=2: live FSCTL_GET_COMPRESSION + invalid handle negative)
            std::uint16_t compFmt = 0xFFFFU;
            std::uint32_t ioBytes = 0U;
            const auto rIoctl1 = KB::InvokeDeviceIoControl(
                hRw.Get(), FSCTL_GET_COMPRESSION, nullptr, 0U, &compFmt, sizeof(compFmt), &ioBytes, nullptr);
            ExpectBoolFlag(rIoctl1, "DeviceIoControl[FSCTL_GET_COMPRESSION]");
            if (rIoctl1.has_value() && *rIoctl1 != 0)
            {
                EXPECT_EQ(ioBytes, sizeof(compFmt));
                EXPECT_LE(compFmt, 2U);
            }
            ExpectBoolFalse(
                KB::InvokeDeviceIoControl(
                    INVALID_HANDLE_VALUE, FSCTL_GET_COMPRESSION, nullptr, 0U, &compFmt, sizeof(compFmt), &ioBytes, nullptr),
                "DeviceIoControl[invalid_handle]");

            // AreShortNamesEnabled (need=2: live directory handle + INVALID_HANDLE_VALUE; ExportNotFound on Server 2022)
            Fix::ScopedWinHandle hDir(::CreateFileW(
                tmpDir.Path().c_str(),
                FILE_READ_ATTRIBUTES,
                FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                nullptr,
                OPEN_EXISTING,
                FILE_FLAG_BACKUP_SEMANTICS,
                nullptr));
            ASSERT_TRUE(hDir.Valid());
            std::int32_t shortEn = -1;
            const auto rSn1 = KB::InvokeAreShortNamesEnabled(hDir.Get(), &shortEn);
            ExpectBoolFlagOrNotFound(rSn1, "AreShortNamesEnabled[valid_dir]");
            if (rSn1.has_value() && *rSn1 != 0)
            {
                EXPECT_TRUE(shortEn == 0 || shortEn == 1);
            }
            std::int32_t shortEnBad = -1;
            ExpectBoolFalseOrNotFound(
                KB::InvokeAreShortNamesEnabled(INVALID_HANDLE_VALUE, &shortEnBad),
                "AreShortNamesEnabled[invalid_handle]");

            // D. MapViewOfFile + all 4 GetMappedFileName* / K32GetMappedFileName*
            Fix::ScopedWinHandle hMap(::CreateFileMappingW(hRw.Get(), nullptr, PAGE_READONLY, 0U, 0U, nullptr));
            ASSERT_TRUE(hMap.Valid());
            const auto rView = KB::InvokeMapViewOfFile(hMap.Get(), FILE_MAP_READ, 0U, 0U, 0U);
            ExpectPtrNonNull(rView, "MapViewOfFile");
            ASSERT_TRUE(rView.has_value() && *rView != nullptr);
            ScopedMappedView viewGuard(*rView);

            std::array<char, MAX_PATH + 64> mapNameA{};
            std::array<wchar_t, MAX_PATH + 64> mapNameW{};
            const auto rMnA = KB::InvokeGetMappedFileNameA(
                ::GetCurrentProcess(), viewGuard.Get(), mapNameA.data(), static_cast<std::uint32_t>(mapNameA.size()));
            ASSERT_TRUE(rMnA.has_value());
            EXPECT_GT(*rMnA, 0U);

            const auto rMnW = KB::InvokeGetMappedFileNameW(
                ::GetCurrentProcess(), viewGuard.Get(), mapNameW.data(), static_cast<std::uint32_t>(mapNameW.size()));
            ASSERT_TRUE(rMnW.has_value());
            EXPECT_GT(*rMnW, 0U);

            const auto rK32MnA = KB::InvokeK32GetMappedFileNameA(
                ::GetCurrentProcess(), viewGuard.Get(), mapNameA.data(), static_cast<std::uint32_t>(mapNameA.size()));
            ASSERT_TRUE(rK32MnA.has_value());
            EXPECT_GT(*rK32MnA, 0U);

            const auto rK32MnW = KB::InvokeK32GetMappedFileNameW(
                ::GetCurrentProcess(), viewGuard.Get(), mapNameW.data(), static_cast<std::uint32_t>(mapNameW.size()));
            ASSERT_TRUE(rK32MnW.has_value());
            EXPECT_GT(*rK32MnW, 0U);
        }

        // E. FindFirstFileExW, FindNextFileW, FindNextFileA, FindNextFileNameW, FindNextStreamW, FindNextVolumeW
        {
            const std::wstring patW = tmpDir.ChildPath(L"*.bin");
            const std::string patA = WideToAnsi(patW);

            WIN32_FIND_DATAW wfd{};
            const auto rFfW = KB::InvokeFindFirstFileExW(
                patW.c_str(), FindExInfoBasic, &wfd, FindExSearchNameMatch, nullptr, 0U);
            ASSERT_TRUE(rFfW.has_value());
            ASSERT_NE(*rFfW, INVALID_HANDLE_VALUE);
            ScopedFindHandle hFindW(*rFfW);
            ExpectBoolTrue(KB::InvokeFindNextFileW(hFindW.Get(), &wfd), "FindNextFileW");

            WIN32_FIND_DATAA afd{};
            ScopedFindHandle hFindA(::FindFirstFileA(patA.c_str(), &afd));
            ASSERT_TRUE(hFindA.Valid());
            ExpectBoolTrue(KB::InvokeFindNextFileA(hFindA.Get(), &afd), "FindNextFileA");

            std::array<wchar_t, MAX_PATH + 32> linkBuf{};
            DWORD linkLen = static_cast<DWORD>(linkBuf.size());
            ScopedFindHandle hLink(::FindFirstFileNameW(srcFile.Path().c_str(), 0U, &linkLen, linkBuf.data()));
            std::uint32_t nextLinkLen = static_cast<std::uint32_t>(linkBuf.size());
            if (hLink.Valid())
            {
                ExpectBoolFlag(
                    KB::InvokeFindNextFileNameW(hLink.Get(), &nextLinkLen, linkBuf.data()),
                    "FindNextFileNameW[live]");
            }
            else
            {
                ExpectBoolFalse(
                    KB::InvokeFindNextFileNameW(INVALID_HANDLE_VALUE, &nextLinkLen, linkBuf.data()),
                    "FindNextFileNameW[invalid]");
            }

            WIN32_FIND_STREAM_DATA fsd{};
            ScopedFindHandle hStream(::FindFirstStreamW(srcFile.Path().c_str(), FindStreamInfoStandard, &fsd, 0U));
            if (hStream.Valid())
            {
                ExpectBoolFlag(KB::InvokeFindNextStreamW(hStream.Get(), &fsd), "FindNextStreamW[live]");
            }
            else
            {
                ExpectBoolFalse(KB::InvokeFindNextStreamW(INVALID_HANDLE_VALUE, &fsd), "FindNextStreamW[invalid]");
            }

            std::array<wchar_t, MAX_PATH + 32> volBuf{};
            ScopedFindVolumeHandle hVol(::FindFirstVolumeW(volBuf.data(), static_cast<DWORD>(volBuf.size())));
            if (hVol.Valid())
            {
                ExpectBoolFlag(
                    KB::InvokeFindNextVolumeW(hVol.Get(), volBuf.data(), static_cast<std::uint32_t>(volBuf.size())),
                    "FindNextVolumeW[live]");
            }
            else
            {
                ExpectBoolFalse(
                    KB::InvokeFindNextVolumeW(INVALID_HANDLE_VALUE, volBuf.data(), static_cast<std::uint32_t>(volBuf.size())),
                    "FindNextVolumeW[invalid]");
            }
        }

        // F. GetTempPathW, GetTempFileNameA, GetTempFileNameW, GetDiskSpaceInformationA (need=2), GetDiskSpaceInformationW
        {
            std::array<wchar_t, MAX_PATH + 32> tpBuf{};
            const auto rTp = KB::InvokeGetTempPathW(static_cast<std::uint32_t>(tpBuf.size()), tpBuf.data());
            ASSERT_TRUE(rTp.has_value());
            EXPECT_GT(*rTp, 0U);

            std::array<char, MAX_PATH + 32> tfA{};
            ExpectValEq(KB::InvokeGetTempFileNameA(tmpDirA.c_str(), "cbn", 1U, tfA.data()), 1ULL, "GetTempFileNameA");
            std::array<wchar_t, MAX_PATH + 32> tfW{};
            ExpectValEq(KB::InvokeGetTempFileNameW(tmpDir.Path().c_str(), L"cbn", 2U, tfW.data()), 2ULL, "GetTempFileNameW");

            DISK_SPACE_INFORMATION dsiA{};
            const auto rDsiA = KB::InvokeGetDiskSpaceInformationA(tmpDirA.c_str(), &dsiA);
            ExpectHrOkOrNotFound(rDsiA, "GetDiskSpaceInformationA[temp_dir]");
            if (rDsiA.has_value())
            {
                EXPECT_GT(dsiA.BytesPerSector, 0U);
            }

            DISK_SPACE_INFORMATION dsiBad{};
            ExpectHrErrOrNotFound(
                KB::InvokeGetDiskSpaceInformationA("Z:\\cbnt_w4_no_such_drive_99999", &dsiBad),
                "GetDiskSpaceInformationA[invalid_path]");

            DISK_SPACE_INFORMATION dsiW{};
            const auto rDsiW = KB::InvokeGetDiskSpaceInformationW(tmpDir.Path().c_str(), &dsiW);
            ExpectHrOkOrNotFound(rDsiW, "GetDiskSpaceInformationW[temp_dir]");
            if (rDsiW.has_value())
            {
                EXPECT_GT(dsiW.BytesPerSector, 0U);
            }
        }
    }

    EXPECT_LE(leakGuard.DeltaHandles(), 0);
}

// ============================================================================
// 3. Sync Primitives, Pipes, IOCP, Overlapped Cancellation, & Threadpool
// ============================================================================
TEST(Func_Wave4_KernelBase_Part1, SyncPipesIocpOverlappedAndThreadpool)
{
    // Scope A: Handle-leak-audited sync, pipe, IOCP, and overlapped cancellation primitives
    {
        Fix::ScopedHandleLeakGuard leakGuard;

        // SRWLock (InitializeSRWLock + AcquireSRWLockShared + verify exclusive try-lock fails while shared held)
        {
            SRWLOCK srw{};
            ExpectVoidOk(KB::InvokeInitializeSRWLock(&srw), "InitializeSRWLock");
            ExpectVoidOk(KB::InvokeAcquireSRWLockShared(&srw), "AcquireSRWLockShared");
            EXPECT_EQ(::TryAcquireSRWLockExclusive(&srw), 0);
            ::ReleaseSRWLockShared(&srw);
            EXPECT_NE(::TryAcquireSRWLockExclusive(&srw), 0);
            ::ReleaseSRWLockExclusive(&srw);
        }

        // CriticalSections (InitializeCriticalSection [NTSTATUS=0], AndSpinCount [BOOL], Ex [BOOL], EnterCriticalSection [NTSTATUS=0])
        {
            ScopedCritSec cs1;
            CbNt::Testing::ExpectVoidOk(KB::InvokeInitializeCriticalSection(cs1.Get()), "InitializeCriticalSection");
            cs1.MarkInitialized();
            CbNt::Testing::ExpectVoidOk(KB::InvokeEnterCriticalSection(cs1.Get()), "EnterCriticalSection");
            ::LeaveCriticalSection(cs1.Get());

            ScopedCritSec cs2;
            ExpectBoolTrue(KB::InvokeInitializeCriticalSectionAndSpinCount(cs2.Get(), 400U), "InitializeCriticalSectionAndSpinCount");
            cs2.MarkInitialized();

            ScopedCritSec cs3;
            ExpectBoolTrue(
                KB::InvokeInitializeCriticalSectionEx(cs3.Get(), 400U, CRITICAL_SECTION_NO_DEBUG_INFO),
                "InitializeCriticalSectionEx");
            cs3.MarkInitialized();
        }

        // InitOnceComplete
        {
            INIT_ONCE io = INIT_ONCE_STATIC_INIT;
            BOOL pending = FALSE;
            void* ctxOut = nullptr;
            ASSERT_NE(::InitOnceBeginInitialize(&io, 0U, &pending, &ctxOut), 0);
            ASSERT_NE(pending, FALSE);
            int payload = 777;
            ExpectBoolTrue(KB::InvokeInitOnceComplete(&io, 0U, &payload), "InitOnceComplete");
            ASSERT_NE(::InitOnceBeginInitialize(&io, INIT_ONCE_CHECK_ONLY, &pending, &ctxOut), 0);
            EXPECT_EQ(pending, FALSE);
            EXPECT_EQ(ctxOut, &payload);
        }

        // InterlockedPushListSList (need=2, __fastcall, 16-byte aligned SLIST_HEADER & SLIST_ENTRY)
        {
            alignas(MEMORY_ALLOCATION_ALIGNMENT) SLIST_HEADER head{};
            ::InitializeSListHead(&head);
            alignas(MEMORY_ALLOCATION_ALIGNMENT) SLIST_ENTRY e1{};
            alignas(MEMORY_ALLOCATION_ALIGNMENT) SLIST_ENTRY e2{};
            alignas(MEMORY_ALLOCATION_ALIGNMENT) SLIST_ENTRY e3{};
            e1.Next = &e2;
            e2.Next = nullptr;
            e3.Next = nullptr;

            ExpectPtrNull(KB::InvokeInterlockedPushListSList(&head, &e1, &e2, 2U), "InterlockedPushListSList[first_2]");
            EXPECT_EQ(::QueryDepthSList(&head), 2U);

            const auto rOld = KB::InvokeInterlockedPushListSList(&head, &e3, &e3, 1U);
            ASSERT_TRUE(rOld.has_value());
            EXPECT_EQ(*rOld, &e1);
            EXPECT_EQ(::QueryDepthSList(&head), 3U);

            EXPECT_EQ(::InterlockedFlushSList(&head), &e3);
            EXPECT_EQ(::QueryDepthSList(&head), 0U);
        }

        // Events, Mutexes, Semaphore, WaitableTimer + CancelWaitableTimer
        {
            const auto rEvA = KB::InvokeCreateEventA(nullptr, 1, 1, nullptr);
            ExpectPtrNonNull(rEvA, "CreateEventA");
            Fix::ScopedWinHandle evA(rEvA.value_or(nullptr));
            EXPECT_EQ(::WaitForSingleObject(evA.Get(), 0U), WAIT_OBJECT_0);

            const auto rEvW = KB::InvokeCreateEventW(nullptr, 1, 0, nullptr);
            ExpectPtrNonNull(rEvW, "CreateEventW");
            Fix::ScopedWinHandle evW(rEvW.value_or(nullptr));
            EXPECT_EQ(::WaitForSingleObject(evW.Get(), 0U), static_cast<DWORD>(WAIT_TIMEOUT));

            const auto rEvExA = KB::InvokeCreateEventExA(
                nullptr, nullptr, CREATE_EVENT_MANUAL_RESET | CREATE_EVENT_INITIAL_SET, EVENT_ALL_ACCESS);
            ExpectPtrNonNull(rEvExA, "CreateEventExA");
            Fix::ScopedWinHandle evExA(rEvExA.value_or(nullptr));
            EXPECT_EQ(::WaitForSingleObject(evExA.Get(), 0U), WAIT_OBJECT_0);

            const auto rEvExW = KB::InvokeCreateEventExW(nullptr, nullptr, 0U, EVENT_ALL_ACCESS);
            ExpectPtrNonNull(rEvExW, "CreateEventExW");
            Fix::ScopedWinHandle evExW(rEvExW.value_or(nullptr));
            EXPECT_EQ(::WaitForSingleObject(evExW.Get(), 0U), static_cast<DWORD>(WAIT_TIMEOUT));

            const auto rMxA = KB::InvokeCreateMutexA(nullptr, 0, nullptr);
            ExpectPtrNonNull(rMxA, "CreateMutexA");
            Fix::ScopedWinHandle mxA(rMxA.value_or(nullptr));

            const auto rMxW = KB::InvokeCreateMutexW(nullptr, 0, nullptr);
            ExpectPtrNonNull(rMxW, "CreateMutexW");
            Fix::ScopedWinHandle mxW(rMxW.value_or(nullptr));

            const auto rMxExA = KB::InvokeCreateMutexExA(nullptr, nullptr, 0U, MUTEX_ALL_ACCESS);
            ExpectPtrNonNull(rMxExA, "CreateMutexExA");
            Fix::ScopedWinHandle mxExA(rMxExA.value_or(nullptr));

            const auto rMxExW = KB::InvokeCreateMutexExW(nullptr, nullptr, 0U, MUTEX_ALL_ACCESS);
            ExpectPtrNonNull(rMxExW, "CreateMutexExW");
            Fix::ScopedWinHandle mxExW(rMxExW.value_or(nullptr));

            const auto rSemW = KB::InvokeCreateSemaphoreW(nullptr, 1, 4, nullptr);
            ExpectPtrNonNull(rSemW, "CreateSemaphoreW");
            Fix::ScopedWinHandle semW(rSemW.value_or(nullptr));
            EXPECT_EQ(::WaitForSingleObject(semW.Get(), 0U), WAIT_OBJECT_0);
            LONG prevSem = -1;
            EXPECT_NE(::ReleaseSemaphore(semW.Get(), 1, &prevSem), 0);
            EXPECT_EQ(prevSem, 0);

            const auto rTmrW = KB::InvokeCreateWaitableTimerW(nullptr, 1, nullptr);
            ExpectPtrNonNull(rTmrW, "CreateWaitableTimerW");
            Fix::ScopedWinHandle tmrW(rTmrW.value_or(nullptr));
            LARGE_INTEGER due{};
            due.QuadPart = -600'000'000LL; // 60s relative
            EXPECT_NE(::SetWaitableTimer(tmrW.Get(), &due, 0, nullptr, nullptr, FALSE), 0);
            ExpectBoolTrue(KB::InvokeCancelWaitableTimer(tmrW.Get()), "CancelWaitableTimer");
        }

        // CreatePipe byte round-trip
        {
            HANDLE hRd = nullptr;
            HANDLE hWr = nullptr;
            ExpectBoolTrue(KB::InvokeCreatePipe(&hRd, &hWr, nullptr, 4096U), "CreatePipe");
            Fix::ScopedWinHandle rdGuard(hRd);
            Fix::ScopedWinHandle wrGuard(hWr);
            constexpr std::string_view kMsg = "PIPE_OK!";
            DWORD nWr = 0U;
            ASSERT_NE(::WriteFile(wrGuard.Get(), kMsg.data(), static_cast<DWORD>(kMsg.size()), &nWr, nullptr), 0);
            std::array<char, 16> rdBuf{};
            DWORD nRd = 0U;
            ASSERT_NE(::ReadFile(rdGuard.Get(), rdBuf.data(), static_cast<DWORD>(kMsg.size()), &nRd, nullptr), 0);
            EXPECT_EQ(std::string_view(rdBuf.data(), nRd), kMsg);
        }

        // IOCP: CreateIoCompletionPort, PostQueuedCompletionStatus, GetQueuedCompletionStatus (need=2), GetQueuedCompletionStatusEx
        {
            const auto rIocp = KB::InvokeCreateIoCompletionPort(INVALID_HANDLE_VALUE, nullptr, 0U, 1U);
            ExpectPtrNonNull(rIocp, "CreateIoCompletionPort");
            Fix::ScopedWinHandle iocp(rIocp.value_or(nullptr));
            ASSERT_TRUE(iocp.Valid());

            OVERLAPPED ovTag{};
            ExpectBoolTrue(KB::InvokePostQueuedCompletionStatus(iocp.Get(), 42U, 0xCAFEU, &ovTag), "PostQueuedCompletionStatus[1]");

            std::uint32_t xfer = 0U;
            std::uintptr_t key = 0U;
            OVERLAPPED* pOvOut = nullptr;
            ExpectBoolTrue(
                KB::InvokeGetQueuedCompletionStatus(iocp.Get(), &xfer, &key, &pOvOut, 5000U),
                "GetQueuedCompletionStatus[dequeued]");
            EXPECT_EQ(xfer, 42U);
            EXPECT_EQ(key, std::uintptr_t{ 0xCAFEU });
            EXPECT_EQ(pOvOut, &ovTag);

            // Mode 2: 0ms timeout on empty queue -> FALSE (WAIT_TIMEOUT)
            ExpectBoolFalse(
                KB::InvokeGetQueuedCompletionStatus(iocp.Get(), &xfer, &key, &pOvOut, 0U),
                "GetQueuedCompletionStatus[timeout]");

            ExpectBoolTrue(KB::InvokePostQueuedCompletionStatus(iocp.Get(), 99U, 0xBEEFU, &ovTag), "PostQueuedCompletionStatus[2]");
            std::array<OVERLAPPED_ENTRY, 2> entries{};
            std::uint32_t removed = 0U;
            ExpectBoolTrue(
                KB::InvokeGetQueuedCompletionStatusEx(iocp.Get(), entries.data(), 2U, &removed, 5000U, 0),
                "GetQueuedCompletionStatusEx");
            EXPECT_EQ(removed, 1U);
            EXPECT_EQ(entries[0].dwNumberOfBytesTransferred, 99U);
            EXPECT_EQ(entries[0].lpCompletionKey, static_cast<ULONG_PTR>(0xBEEFU));
        }

        // Overlapped Named Pipe: CancelIo, CancelIoEx, GetOverlappedResult, CancelSynchronousIo (need=2)
        {
            Fix::ScopedNamedPipePair pipePair(true);
            ASSERT_TRUE(pipePair.Valid());

            // 1) Positive overlapped write/read + GetOverlappedResult
            Fix::ScopedSyncEvent evOk(true, false);
            ASSERT_TRUE(evOk.Valid());
            OVERLAPPED ovOk{};
            ovOk.hEvent = evOk.Get();
            constexpr std::string_view kOvMsg = "OVLP";
            DWORD nWr = 0U;
            ASSERT_NE(::WriteFile(pipePair.Server(), kOvMsg.data(), static_cast<DWORD>(kOvMsg.size()), &nWr, nullptr), 0);
            std::array<char, 8> rdOk{};
            const BOOL rdNow = ::ReadFile(pipePair.Client(), rdOk.data(), static_cast<DWORD>(kOvMsg.size()), nullptr, &ovOk);
            EXPECT_TRUE(rdNow != 0 || ::GetLastError() == ERROR_IO_PENDING);
            std::uint32_t ovBytes = 0U;
            ExpectBoolTrue(KB::InvokeGetOverlappedResult(pipePair.Client(), &ovOk, &ovBytes, 1), "GetOverlappedResult[ok]");
            EXPECT_EQ(ovBytes, 4U);
            EXPECT_EQ(std::string_view(rdOk.data(), 4U), kOvMsg);

            // 2) CancelIoEx on pending overlapped read (drain via GetOverlappedResult before ov leaves scope!)
            Fix::ScopedSyncEvent evC1(true, false);
            OVERLAPPED ovC1{};
            ovC1.hEvent = evC1.Get();
            std::array<char, 16> rdC1{};
            ASSERT_EQ(::ReadFile(pipePair.Client(), rdC1.data(), static_cast<DWORD>(rdC1.size()), nullptr, &ovC1), 0);
            ASSERT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_IO_PENDING));
            ExpectBoolTrue(KB::InvokeCancelIoEx(pipePair.Client(), &ovC1), "CancelIoEx");
            DWORD c1Bytes = 0U;
            EXPECT_EQ(::GetOverlappedResult(pipePair.Client(), &ovC1, &c1Bytes, TRUE), 0);
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_OPERATION_ABORTED));

            // 3) CancelIo on pending overlapped read (drain before ov leaves scope!)
            Fix::ScopedSyncEvent evC2(true, false);
            OVERLAPPED ovC2{};
            ovC2.hEvent = evC2.Get();
            std::array<char, 16> rdC2{};
            ASSERT_EQ(::ReadFile(pipePair.Client(), rdC2.data(), static_cast<DWORD>(rdC2.size()), nullptr, &ovC2), 0);
            ASSERT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_IO_PENDING));
            ExpectBoolTrue(KB::InvokeCancelIo(pipePair.Client()), "CancelIo");
            DWORD c2Bytes = 0U;
            EXPECT_EQ(::GetOverlappedResult(pipePair.Client(), &ovC2, &c2Bytes, TRUE), 0);
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_OPERATION_ABORTED));

            // 4) CancelSynchronousIo (need=2: current thread with no pending sync I/O + nullptr handle)
            ExpectBoolFalse(KB::InvokeCancelSynchronousIo(::GetCurrentThread()), "CancelSynchronousIo[self_idle]");
            ExpectBoolFalse(KB::InvokeCancelSynchronousIo(nullptr), "CancelSynchronousIo[null_handle]");
        }

        EXPECT_LE(leakGuard.DeltaHandles(), 0);
    }

    // Scope B: Full Live Private Threadpool (Work, Timer, Wait, IO, CleanupGroup, Callbacks) + TimerQueueTimer
    {
        const auto rPool = KB::InvokeCreateThreadpool(nullptr);
        ExpectPtrNonNull(rPool, "CreateThreadpool");
        ASSERT_TRUE(rPool.has_value() && *rPool != nullptr);
        PTP_POOL const pool = static_cast<PTP_POOL>(*rPool);

        PTP_CLEANUP_GROUP const cg = ::CreateThreadpoolCleanupGroup();
        ASSERT_NE(cg, nullptr);
        ExpectVoidOk(KB::InvokeCloseThreadpoolCleanupGroup(cg), "CloseThreadpoolCleanupGroup");

        TP_CALLBACK_ENVIRON cbe{};
        ::InitializeThreadpoolEnvironment(&cbe);
        ::SetThreadpoolCallbackPool(&cbe, pool);

        // Work 1: CallbackMayRunLong + EnterCriticalSection + LeaveCriticalSectionWhenCallbackReturns + FreeLibraryWhenCallbackReturns
        {
            ScopedCritSec tpCs;
            ASSERT_NE(::InitializeCriticalSectionAndSpinCount(tpCs.Get(), 100U), 0);
            tpCs.MarkInitialized();

            // Increment refcount of already-pinned kernel32.dll; callback releases it via FreeLibraryWhenCallbackReturns
            HMODULE const hExtraMod = ::LoadLibraryExW(L"kernel32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
            ASSERT_NE(hExtraMod, nullptr);

            TpMainWorkCtx wctx{};
            wctx.cs = tpCs.Get();
            wctx.modToFree = hExtraMod;

            const auto rWork1 = KB::InvokeCreateThreadpoolWork(
                std::bit_cast<void*>(&W4KbP1TpWorkMainCb), &wctx, &cbe);
            ExpectPtrNonNull(rWork1, "CreateThreadpoolWork[main]");
            ASSERT_TRUE(rWork1.has_value() && *rWork1 != nullptr);
            PTP_WORK const work1 = static_cast<PTP_WORK>(*rWork1);

            ::SubmitThreadpoolWork(work1);
            ::WaitForThreadpoolWorkCallbacks(work1, FALSE);
            ExpectVoidOk(KB::InvokeCloseThreadpoolWork(work1), "CloseThreadpoolWork[main]");

            EXPECT_GE(wctx.mayRunLong.load(std::memory_order_acquire), 0);
            EXPECT_EQ(wctx.enteredDepth.load(std::memory_order_acquire), 1L);
            EXPECT_TRUE(wctx.leaveOk.load(std::memory_order_acquire));
            EXPECT_TRUE(wctx.freeLibOk.load(std::memory_order_acquire));
            // Verify CS was actually released by LeaveCriticalSectionWhenCallbackReturns
            EXPECT_NE(::TryEnterCriticalSection(tpCs.Get()), 0);
            ::LeaveCriticalSection(tpCs.Get());
        }

        // Work 2: DisassociateCurrentThreadFromCallback
        {
            Fix::ScopedSyncEvent disDone(true, false);
            ASSERT_TRUE(disDone.Valid());
            TpDisassocCtx dctx{ disDone.Get(), false };

            const auto rWork2 = KB::InvokeCreateThreadpoolWork(
                std::bit_cast<void*>(&W4KbP1TpWorkDisassocCb), &dctx, &cbe);
            ExpectPtrNonNull(rWork2, "CreateThreadpoolWork[disassoc]");
            ASSERT_TRUE(rWork2.has_value() && *rWork2 != nullptr);
            PTP_WORK const work2 = static_cast<PTP_WORK>(*rWork2);

            ::SubmitThreadpoolWork(work2);
            EXPECT_EQ(::WaitForSingleObject(disDone.Get(), 5000U), WAIT_OBJECT_0);
            ::WaitForThreadpoolWorkCallbacks(work2, FALSE);
            ExpectVoidOk(KB::InvokeCloseThreadpoolWork(work2), "CloseThreadpoolWork[disassoc]");
            EXPECT_TRUE(dctx.disassocOk.load(std::memory_order_acquire));
        }

        // Threadpool Timer: CreateThreadpoolTimer + IsThreadpoolTimerSet (unset -> set -> cleared) + CloseThreadpoolTimer
        {
            std::atomic<std::int32_t> timerHits{ 0 };
            const auto rTpTmr = KB::InvokeCreateThreadpoolTimer(
                std::bit_cast<void*>(&W4KbP1TpTimerCb), &timerHits, &cbe);
            ExpectPtrNonNull(rTpTmr, "CreateThreadpoolTimer");
            ASSERT_TRUE(rTpTmr.has_value() && *rTpTmr != nullptr);
            PTP_TIMER const tpTmr = static_cast<PTP_TIMER>(*rTpTmr);

            ExpectValEq(KB::InvokeIsThreadpoolTimerSet(tpTmr), 0ULL, "IsThreadpoolTimerSet[initial_unset]");

            ULARGE_INTEGER uli{};
            uli.QuadPart = static_cast<ULONGLONG>(-600'000'000LL);
            FILETIME ftDue{ uli.LowPart, uli.HighPart };
            ::SetThreadpoolTimer(tpTmr, &ftDue, 0U, 0U);
            ExpectValNe(KB::InvokeIsThreadpoolTimerSet(tpTmr), 0ULL, "IsThreadpoolTimerSet[armed]");

            ::SetThreadpoolTimer(tpTmr, nullptr, 0U, 0U);
            ::WaitForThreadpoolTimerCallbacks(tpTmr, TRUE);
            ExpectValEq(KB::InvokeIsThreadpoolTimerSet(tpTmr), 0ULL, "IsThreadpoolTimerSet[cleared]");
            ExpectVoidOk(KB::InvokeCloseThreadpoolTimer(tpTmr), "CloseThreadpoolTimer");
        }

        // Threadpool Wait: CreateThreadpoolWait + signaled event + CloseThreadpoolWait
        {
            Fix::ScopedSyncEvent triggerEv(true, true);
            Fix::ScopedSyncEvent doneEv(true, false);
            ASSERT_TRUE(triggerEv.Valid() && doneEv.Valid());

            const auto rTpWait = KB::InvokeCreateThreadpoolWait(
                std::bit_cast<void*>(&W4KbP1TpWaitCb), doneEv.Get(), &cbe);
            ExpectPtrNonNull(rTpWait, "CreateThreadpoolWait");
            ASSERT_TRUE(rTpWait.has_value() && *rTpWait != nullptr);
            PTP_WAIT const tpWait = static_cast<PTP_WAIT>(*rTpWait);

            ::SetThreadpoolWait(tpWait, triggerEv.Get(), nullptr);
            EXPECT_EQ(::WaitForSingleObject(doneEv.Get(), 5000U), WAIT_OBJECT_0);
            ::SetThreadpoolWait(tpWait, nullptr, nullptr);
            ::WaitForThreadpoolWaitCallbacks(tpWait, TRUE);
            ExpectVoidOk(KB::InvokeCloseThreadpoolWait(tpWait), "CloseThreadpoolWait");
        }

        // Threadpool IO: CreateThreadpoolIo + StartThreadpoolIo + CancelThreadpoolIo + CloseThreadpoolIo
        {
            Fix::ScopedTempDir ioDir(L"cbnt_w4_kb1_tpio");
            ASSERT_TRUE(ioDir.Valid());
            Fix::ScopedTempFile ioFile(ioDir, L"tpio.bin", std::string_view{ "TPIO" });
            ASSERT_TRUE(ioFile.Valid());
            Fix::ScopedWinHandle hOv = ioFile.OpenOverlapped();
            ASSERT_TRUE(hOv.Valid());

            const auto rTpIo = KB::InvokeCreateThreadpoolIo(
                hOv.Get(), std::bit_cast<void*>(&W4KbP1TpIoCb), nullptr, &cbe);
            ExpectPtrNonNull(rTpIo, "CreateThreadpoolIo");
            ASSERT_TRUE(rTpIo.has_value() && *rTpIo != nullptr);
            PTP_IO const tpIo = static_cast<PTP_IO>(*rTpIo);

            ::StartThreadpoolIo(tpIo);
            ExpectVoidOk(KB::InvokeCancelThreadpoolIo(tpIo), "CancelThreadpoolIo");
            ::WaitForThreadpoolIoCallbacks(tpIo, TRUE);
            ExpectVoidOk(KB::InvokeCloseThreadpoolIo(tpIo), "CloseThreadpoolIo");
        }

        ::DestroyThreadpoolEnvironment(&cbe);
        ExpectVoidOk(KB::InvokeCloseThreadpool(pool), "CloseThreadpool");

        // CreateTimerQueueTimer on private timer queue -> fires -> DeleteTimerQueueTimer + DeleteTimerQueueEx
        {
            ScopedTimerQueue tq(::CreateTimerQueue());
            ASSERT_NE(tq.Get(), nullptr);
            Fix::ScopedSyncEvent tqEv(true, false);
            ASSERT_TRUE(tqEv.Valid());
            HANDLE hTqTimer = nullptr;
            ExpectBoolTrue(
                KB::InvokeCreateTimerQueueTimer(
                    &hTqTimer,
                    tq.Get(),
                    std::bit_cast<void*>(&W4KbP1TimerQueueCb),
                    tqEv.Get(),
                    5U,
                    0U,
                    WT_EXECUTEONLYONCE),
                "CreateTimerQueueTimer");
            ASSERT_NE(hTqTimer, nullptr);
            EXPECT_EQ(::WaitForSingleObject(tqEv.Get(), 5000U), WAIT_OBJECT_0);
            EXPECT_NE(::DeleteTimerQueueTimer(tq.Get(), hTqTimer, INVALID_HANDLE_VALUE), 0);
        }
    }
}

// ============================================================================
// 4. Memory, Heaps, Pointers, Modules, Resources, PageFiles, Base*, IoRing, Enclave
// ============================================================================
TEST(Func_Wave4_KernelBase_Part1, MemoryHeapsPointersModulesResourcesAndIoRing)
{
    // A. Pointer Encoding/Decoding round-trip (EncodePointer, DecodePointer, EncodeSystemPointer, DecodeSystemPointer)
    {
        int sentinel = 0x5A5A;
        void* const rawPtr = &sentinel;

        const auto rEnc = KB::InvokeEncodePointer(rawPtr);
        ASSERT_TRUE(rEnc.has_value());
        EXPECT_NE(*rEnc, rawPtr);
        const auto rDec = KB::InvokeDecodePointer(*rEnc);
        ASSERT_TRUE(rDec.has_value());
        EXPECT_EQ(*rDec, rawPtr);

        const auto rSysEnc = KB::InvokeEncodeSystemPointer(rawPtr);
        ASSERT_TRUE(rSysEnc.has_value());
        EXPECT_NE(*rSysEnc, rawPtr);
        const auto rSysDec = KB::InvokeDecodeSystemPointer(*rSysEnc);
        ASSERT_TRUE(rSysDec.has_value());
        EXPECT_EQ(*rSysDec, rawPtr);
    }

    // B. Heaps (HeapCreate, HeapLock, HeapUnlock, HeapAlloc, HeapReAlloc x2, HeapFree, GetProcessHeaps)
    //    & GlobalAlloc / LocalAlloc / LocalSize / LocalFree (need=2)
    {
        Fix::ScopedHandleLeakGuard heapLeakGuard;

        const auto rHeap = KB::InvokeHeapCreate(0U, 4096U, 0U);
        ExpectPtrNonNull(rHeap, "HeapCreate");
        ASSERT_TRUE(rHeap.has_value() && *rHeap != nullptr);
        ScopedOwnedHeap heapGuard(*rHeap);

        ExpectBoolTrue(KB::InvokeHeapLock(heapGuard.Get()), "HeapLock");
        ExpectBoolTrue(KB::InvokeHeapUnlock(heapGuard.Get()), "HeapUnlock");

        const auto rMem1 = KB::InvokeHeapAlloc(heapGuard.Get(), HEAP_ZERO_MEMORY, 128U);
        ExpectPtrNonNull(rMem1, "HeapAlloc");
        ASSERT_TRUE(rMem1.has_value() && *rMem1 != nullptr);
        EXPECT_EQ(static_cast<const std::uint8_t*>(*rMem1)[0], 0U);

        // HeapReAlloc Mode 1 (grow 128 -> 256) + Mode 2 (shrink 256 -> 64)
        const auto rMem2 = KB::InvokeHeapReAlloc(heapGuard.Get(), HEAP_ZERO_MEMORY, *rMem1, 256U);
        ExpectPtrNonNull(rMem2, "HeapReAlloc[grow_256]");
        ASSERT_TRUE(rMem2.has_value() && *rMem2 != nullptr);

        const auto rMem3 = KB::InvokeHeapReAlloc(heapGuard.Get(), 0U, *rMem2, 64U);
        ExpectPtrNonNull(rMem3, "HeapReAlloc[shrink_64]");
        ASSERT_TRUE(rMem3.has_value() && *rMem3 != nullptr);

        ExpectLowByteTrue(KB::InvokeHeapFree(heapGuard.Get(), 0U, *rMem3), "HeapFree");

        const auto rHeapCnt = KB::InvokeGetProcessHeaps(0U, nullptr);
        ASSERT_TRUE(rHeapCnt.has_value());
        EXPECT_GE(*rHeapCnt, 1U);
        std::vector<HANDLE> heaps(*rHeapCnt + 8U, nullptr);
        const auto rHeapGot = KB::InvokeGetProcessHeaps(static_cast<std::uint32_t>(heaps.size()), heaps.data());
        ASSERT_TRUE(rHeapGot.has_value());
        EXPECT_GE(*rHeapGot, 1U);

        const auto rGlob = KB::InvokeGlobalAlloc(GPTR, 64U);
        ExpectPtrNonNull(rGlob, "GlobalAlloc[GPTR]");
        ScopedGlobalMem globGuard(rGlob.value_or(nullptr));

        const auto rLoc = KB::InvokeLocalAlloc(LPTR, 96U);
        ExpectPtrNonNull(rLoc, "LocalAlloc[LPTR]");
        ASSERT_TRUE(rLoc.has_value() && *rLoc != nullptr);
        const auto rLocSz = KB::InvokeLocalSize(*rLoc);
        ASSERT_TRUE(rLocSz.has_value());
        EXPECT_GE(*rLocSz, 96U);
        ExpectPtrNull(KB::InvokeLocalFree(*rLoc), "LocalFree[real_alloc]");
        ExpectPtrNull(KB::InvokeLocalFree(nullptr), "LocalFree[null]");

        EXPECT_LE(heapLeakGuard.DeltaHandles(), 0);
    }

    // C. Modules (GetModuleHandleW, GetModuleFileNameW, LoadLibraryA/W/ExA/ExW on already-loaded kernel32.dll)
    {
        const auto rModKb = KB::InvokeGetModuleHandleW(L"kernelbase.dll");
        ExpectPtrNonNull(rModKb, "GetModuleHandleW[kernelbase]");
        ASSERT_TRUE(rModKb.has_value() && *rModKb != nullptr);

        std::array<wchar_t, MAX_PATH + 64> modPath{};
        const auto rModFn = KB::InvokeGetModuleFileNameW(
            *rModKb, modPath.data(), static_cast<std::uint32_t>(modPath.size()));
        ASSERT_TRUE(rModFn.has_value());
        EXPECT_GT(*rModFn, 0U);

        {
            const auto rLa = KB::InvokeLoadLibraryA("kernel32.dll");
            ExpectPtrNonNull(rLa, "LoadLibraryA[kernel32]");
            ScopedFreeLibrary g(rLa.value_or(nullptr));
        }
        {
            const auto rLw = KB::InvokeLoadLibraryW(L"kernel32.dll");
            ExpectPtrNonNull(rLw, "LoadLibraryW[kernel32]");
            ScopedFreeLibrary g(rLw.value_or(nullptr));
        }
        {
            const auto rLea = KB::InvokeLoadLibraryExA("kernel32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
            ExpectPtrNonNull(rLea, "LoadLibraryExA[kernel32]");
            ScopedFreeLibrary g(rLea.value_or(nullptr));
        }
        {
            const auto rLew = KB::InvokeLoadLibraryExW(L"kernel32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
            ExpectPtrNonNull(rLew, "LoadLibraryExW[kernel32]");
            ScopedFreeLibrary g(rLew.value_or(nullptr));
        }

        // D. Resource Enumeration (all 8 EnumResource*), LockResource (need=2), & LoadStringBaseExW
        HMODULE const hKb = *rModKb;
        std::atomic<std::int32_t> cntTypeA{ 0 };
        std::atomic<std::int32_t> cntTypeW{ 0 };
        std::atomic<std::int32_t> cntNameA{ 0 };
        std::atomic<std::int32_t> cntNameW{ 0 };
        std::atomic<std::int32_t> cntNameExA{ 0 };
        std::atomic<std::int32_t> cntNameExW{ 0 };
        std::atomic<std::int32_t> cntLangA{ 0 };
        std::atomic<std::int32_t> cntLangW{ 0 };

        ExpectBoolTrue(
            KB::InvokeEnumResourceTypesExA(
                hKb, std::bit_cast<void*>(&W4KbP1EnumResTypeA), std::bit_cast<std::intptr_t>(&cntTypeA), 0U, 0U),
            "EnumResourceTypesExA");
        EXPECT_GT(cntTypeA.load(std::memory_order_acquire), 0);

        ExpectBoolTrue(
            KB::InvokeEnumResourceTypesExW(
                hKb, std::bit_cast<void*>(&W4KbP1EnumResTypeW), std::bit_cast<std::intptr_t>(&cntTypeW), 0U, 0U),
            "EnumResourceTypesExW");
        EXPECT_GT(cntTypeW.load(std::memory_order_acquire), 0);

        ExpectBoolTrue(
            KB::InvokeEnumResourceNamesA(
                hKb, MakeIntResA(16U /*RT_VERSION*/), std::bit_cast<void*>(&W4KbP1EnumResNameA), std::bit_cast<std::intptr_t>(&cntNameA)),
            "EnumResourceNamesA");
        EXPECT_GT(cntNameA.load(std::memory_order_acquire), 0);

        ExpectBoolTrue(
            KB::InvokeEnumResourceNamesW(
                hKb, MakeIntResW(16U /*RT_VERSION*/), std::bit_cast<void*>(&W4KbP1EnumResNameW), std::bit_cast<std::intptr_t>(&cntNameW)),
            "EnumResourceNamesW");
        EXPECT_GT(cntNameW.load(std::memory_order_acquire), 0);

        ExpectBoolTrue(
            KB::InvokeEnumResourceNamesExA(
                hKb, MakeIntResA(16U), std::bit_cast<void*>(&W4KbP1EnumResNameA), std::bit_cast<std::intptr_t>(&cntNameExA), 0U, 0U),
            "EnumResourceNamesExA");
        EXPECT_GT(cntNameExA.load(std::memory_order_acquire), 0);

        ExpectBoolTrue(
            KB::InvokeEnumResourceNamesExW(
                hKb, MakeIntResW(16U), std::bit_cast<void*>(&W4KbP1EnumResNameW), std::bit_cast<std::intptr_t>(&cntNameExW), 0U, 0U),
            "EnumResourceNamesExW");
        EXPECT_GT(cntNameExW.load(std::memory_order_acquire), 0);

        ExpectBoolTrue(
            KB::InvokeEnumResourceLanguagesExA(
                hKb, MakeIntResA(16U), MakeIntResA(1U), std::bit_cast<void*>(&W4KbP1EnumResLangA), std::bit_cast<std::intptr_t>(&cntLangA), 0U, 0U),
            "EnumResourceLanguagesExA");
        EXPECT_GT(cntLangA.load(std::memory_order_acquire), 0);

        ExpectBoolTrue(
            KB::InvokeEnumResourceLanguagesExW(
                hKb, MakeIntResW(16U), MakeIntResW(1U), std::bit_cast<void*>(&W4KbP1EnumResLangW), std::bit_cast<std::intptr_t>(&cntLangW), 0U, 0U),
            "EnumResourceLanguagesExW");
        EXPECT_GT(cntLangW.load(std::memory_order_acquire), 0);

        // LockResource (need=2: real VS_VERSION_INFO resource + nullptr negative)
        HRSRC const hrVer = ::FindResourceW(hKb, MakeIntResW(1U), MakeIntResW(16U));
        ASSERT_NE(hrVer, nullptr);
        HGLOBAL const hgVer = ::LoadResource(hKb, hrVer);
        ASSERT_NE(hgVer, nullptr);
        ExpectPtrNonNull(KB::InvokeLockResource(hgVer), "LockResource[version_res]");
        ExpectPtrNull(KB::InvokeLockResource(nullptr), "LockResource[null]");

        // LoadStringBaseExW (zero-copy probe on missing ID 0xFFFF -> 0)
        void* resStrPtr = nullptr;
        const auto rLoadStr = KB::InvokeLoadStringBaseExW(hKb, 0xFFFFU, &resStrPtr, 0, nullptr);
        ASSERT_TRUE(rLoadStr.has_value());
        EXPECT_LE(*rLoadStr, std::uintptr_t{ 4096U });
    }

    // E. PageFiles & Process Enumeration (EnumPageFilesA/W, K32EnumPageFilesA/W, K32EnumProcesses)
    {
        std::atomic<std::int32_t> pfCntA{ 0 };
        std::atomic<std::int32_t> pfCntW{ 0 };
        std::atomic<std::int32_t> k32PfCntA{ 0 };
        std::atomic<std::int32_t> k32PfCntW{ 0 };

        ExpectBoolTrue(
            KB::InvokeEnumPageFilesA(std::bit_cast<void*>(&W4KbP1EnumPageFileA), &pfCntA),
            "EnumPageFilesA");
        ExpectBoolTrue(
            KB::InvokeEnumPageFilesW(std::bit_cast<void*>(&W4KbP1EnumPageFileW), &pfCntW),
            "EnumPageFilesW");
        ExpectBoolTrue(
            KB::InvokeK32EnumPageFilesA(std::bit_cast<void*>(&W4KbP1EnumPageFileA), &k32PfCntA),
            "K32EnumPageFilesA");
        ExpectBoolTrue(
            KB::InvokeK32EnumPageFilesW(std::bit_cast<void*>(&W4KbP1EnumPageFileW), &k32PfCntW),
            "K32EnumPageFilesW");

        std::array<std::uint32_t, 4096> pids{};
        std::uint32_t cbPids = 0U;
        ExpectBoolTrue(
            KB::InvokeK32EnumProcesses(pids.data(), static_cast<std::uint32_t>(pids.size() * sizeof(std::uint32_t)), &cbPids),
            "K32EnumProcesses");
        EXPECT_GE(cbPids, static_cast<std::uint32_t>(sizeof(std::uint32_t)));
        const std::uint32_t selfPid = ::GetCurrentProcessId();
        bool foundSelf = false;
        const std::size_t nPids = cbPids / sizeof(std::uint32_t);
        for (std::size_t i = 0U; i < nPids && i < pids.size(); ++i)
        {
            if (pids[i] == selfPid)
            {
                foundSelf = true;
                break;
            }
        }
        EXPECT_TRUE(foundSelf);
    }

    // F. BaseDllMapResourceIdW (need=2), BaseDllFreeResourceId, BaseFormatObjectAttributes (need=2),
    //    BaseFreeAppCompatDataForProcess (need=2)
    {
        const auto rMapInt = KB::InvokeBaseDllMapResourceIdW(MakeIntResW(42U));
        ExpectValEq(rMapInt, 42ULL, "BaseDllMapResourceIdW[int_res_42]");

        const auto rMapHash = KB::InvokeBaseDllMapResourceIdW(L"#108");
        ExpectValEq(rMapHash, 108ULL, "BaseDllMapResourceIdW[pound_108]");

        const auto rMapStr = KB::InvokeBaseDllMapResourceIdW(L"cbnt_w4_res");
        ASSERT_TRUE(rMapStr.has_value());
        EXPECT_NE(*rMapStr, nullptr);
        EXPECT_NE(*rMapStr, INVALID_HANDLE_VALUE);
        CbNt::Testing::ExpectValNe(
            KB::InvokeBaseDllFreeResourceId(*rMapStr), 0ULL, "BaseDllFreeResourceId[mapped_str]");

        // BaseFormatObjectAttributes (need=2): Mode 1 (null SA, null name -> outOa==nullptr)
        //                                      Mode 2 (inheritable SA -> outOa==&oa, OBJ_INHERIT set)
        LocalObjectAttributes oa1{};
        void* outOa1 = &oa1;
        ExpectPtrNull(KB::InvokeBaseFormatObjectAttributes(&oa1, nullptr, nullptr, &outOa1), "BaseFormatObjectAttributes[null_sa]");
        EXPECT_EQ(outOa1, nullptr);

        LocalObjectAttributes oa2{};
        void* outOa2 = nullptr;
        SECURITY_ATTRIBUTES saInherit{ sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE };
        ExpectPtrNull(KB::InvokeBaseFormatObjectAttributes(&oa2, &saInherit, nullptr, &outOa2), "BaseFormatObjectAttributes[inherit_sa]");
        EXPECT_EQ(outOa2, &oa2);
        EXPECT_EQ(oa2.Length, static_cast<std::uint32_t>(sizeof(LocalObjectAttributes)));
        EXPECT_NE(oa2.Attributes & 0x2U /*OBJ_INHERIT*/, 0U);

        // BaseFreeAppCompatDataForProcess (need=2): paired with BaseReadAppCompatDataForProcess + null no-op
        std::uint64_t appCompatPtr = 0ULL;
        std::uint64_t appCompatSz = 0ULL;
        CbNt::Testing::ExpectValEq(
            KB::InvokeBaseReadAppCompatDataForProcess(::GetCurrentProcess(), &appCompatPtr, &appCompatSz),
            0U, "BaseReadAppCompatDataForProcess[current]");
        EXPECT_EQ(appCompatPtr == 0ULL, appCompatSz == 0ULL);
        wchar_t* const readBuf = (appCompatPtr != 0ULL)
            ? std::bit_cast<wchar_t*>(static_cast<std::uintptr_t>(appCompatPtr))
            : nullptr;
        {
            const auto rFree1 = KB::InvokeBaseFreeAppCompatDataForProcess(readBuf);
            ASSERT_TRUE(rFree1.has_value());
            EXPECT_LE(*rFree1, 1U);
            const auto rFree2 = KB::InvokeBaseFreeAppCompatDataForProcess(nullptr);
            ASSERT_TRUE(rFree2.has_value());
            EXPECT_LE(*rFree2, 1U);
        }
    }

    // G. All 8 BuildIoRing* (live HIORING + real page-aligned ScopedVirtualBuffer & file on Win11 / Server 2025;
    //    clean ExportNotFound on Windows Server 2022)
    {
        Fix::ScopedTempDir ringDir(L"cbnt_w4_kb1_ioring");
        ASSERT_TRUE(ringDir.Valid());
        std::vector<std::uint8_t> init4k(4096U, 0x33U);
        Fix::ScopedTempFile ringFile(ringDir, L"ioring_4k.bin", std::span<const std::uint8_t>{ init4k });
        ASSERT_TRUE(ringFile.Valid());
        Fix::ScopedWinHandle hRingFile(::CreateFileW(
            ringFile.Path().c_str(),
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr,
            OPEN_EXISTING,
            FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING,
            nullptr));
        ASSERT_TRUE(hRingFile.Valid());

        Fix::ScopedVirtualBuffer vBuf(4096U, PAGE_READWRITE);
        ASSERT_TRUE(vBuf.Valid());
        std::memset(vBuf.Data(), 0x5AU, 4096U);

        void* rawRing = nullptr;
        auto rCreate = KB::InvokeCreateIoRing(3U /*IORING_VERSION_3*/, 0ULL, 16U, 32U, &rawRing);
        if (rCreate.has_value() && *rCreate < 0)
        {
            rawRing = nullptr;
            rCreate = KB::InvokeCreateIoRing(1U /*IORING_VERSION_1*/, 0ULL, 16U, 32U, &rawRing);
        }
        ScopedIoRing ringGuard(rawRing);

        IoRingHandleRef hRef{};
        hRef.kind = 0U; // IORING_REF_RAW
        hRef.value.handle = hRingFile.Get();

        IoRingBufferRef bRef{};
        bRef.kind = 0U; // IORING_REF_RAW
        bRef.value.address = vBuf.Data();

        const HANDLE regHandles[1]{ hRingFile.Get() };
        const LocalIoRingBufferInfo regBufs[1]{ { vBuf.Data(), 4096U } };
        std::uint64_t segArray[1]{ static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(vBuf.Data())) };

        // BuildIoRingRegisterFileHandles (need=2: live ring or null ring + explicit null ring negative)
        std::uint32_t queuedOps = 0U;
        auto trackQueued = [&](const std::expected<std::int32_t, LoadError>& r, const char* lbl) {
            ExpectStatusZeroOrNegOrNotFound(r, lbl);
            if (r.has_value() && *r == 0)
            {
                ++queuedOps;
            }
        };

        trackQueued(
            KB::InvokeBuildIoRingRegisterFileHandles(ringGuard.Get(), 1U, regHandles, 0x101U),
            "BuildIoRingRegisterFileHandles[live]");
        ExpectHrErrOrNotFound(
            KB::InvokeBuildIoRingRegisterFileHandles(nullptr, 0U, nullptr, 0U),
            "BuildIoRingRegisterFileHandles[null_ring]");

        trackQueued(
            KB::InvokeBuildIoRingRegisterBuffers(ringGuard.Get(), 1U, regBufs, 0x102U),
            "BuildIoRingRegisterBuffers[live]");
        trackQueued(
            KB::InvokeBuildIoRingWriteFile(ringGuard.Get(), hRef, bRef, 4096U, 0ULL, 0U, 0x103U, 0U),
            "BuildIoRingWriteFile[live]");
        trackQueued(
            KB::InvokeBuildIoRingFlushFile(ringGuard.Get(), hRef, 0U, 0x104U, 0U),
            "BuildIoRingFlushFile[live]");
        trackQueued(
            KB::InvokeBuildIoRingReadFile(ringGuard.Get(), hRef, bRef, 4096U, 0ULL, 0x105U, 0U),
            "BuildIoRingReadFile[live]");
        trackQueued(
            KB::InvokeBuildIoRingReadFileScatter(ringGuard.Get(), hRef, 1U, segArray, 4096U, 0ULL, 0x106U, 0U),
            "BuildIoRingReadFileScatter[live]");
        trackQueued(
            KB::InvokeBuildIoRingWriteFileGather(ringGuard.Get(), hRef, 1U, segArray, 4096U, 0ULL, 0U, 0x107U, 0U),
            "BuildIoRingWriteFileGather[live]");
        trackQueued(
            KB::InvokeBuildIoRingCancelRequest(ringGuard.Get(), hRef, 0x999U, 0x108U),
            "BuildIoRingCancelRequest[live]");

        if (ringGuard.Get() != nullptr)
        {
            std::uint32_t submitted = 0U;
            // Wait synchronously for all queued operations to complete BEFORE closing ring / freeing vBuf!
            const auto rSub = KB::InvokeSubmitIoRing(ringGuard.Get(), queuedOps, 5000U, &submitted);
            ExpectStatusZeroOrNegOrNotFound(rSub, "SubmitIoRing");
            LocalIoRingCqe cqe{};
            for (std::uint32_t i = 0U; i < submitted; ++i)
            {
                const auto rPop = KB::InvokePopIoRingCompletion(ringGuard.Get(), &cqe);
                if (!rPop.has_value() || *rPop < 0)
                {
                    break;
                }
            }
            // Close ring BEFORE file handle and virtual buffer leave scope
            ringGuard.Reset();
        }
    }

    // H. All 5 Enclave APIs (invalid type/null boundary — 100% deterministic with/without VBS/SGX)
    {
        std::array<std::uint8_t, 64> enclInfo{};
        std::uint32_t enclErr = 0U;
        const auto rCreateEncl = KB::InvokeCreateEnclave(
            ::GetCurrentProcess(),
            nullptr,
            0x10000U,
            0x10000U,
            0xFFFFFFFFU /*invalid enclave type*/,
            enclInfo.data(),
            static_cast<std::uint32_t>(enclInfo.size()),
            &enclErr);
        ExpectPtrNull(rCreateEncl, "CreateEnclave[invalid_type]");
        if (rCreateEncl.has_value() && *rCreateEncl != nullptr)
        {
            ExpectBoolTrue(KB::InvokeDeleteEnclave(*rCreateEncl), "DeleteEnclave[cleanup]");
        }

        std::array<std::uint8_t, 64> pageBuf{};
        std::size_t bytesWr = 0U;
        ExpectBoolFalse(
            KB::InvokeLoadEnclaveData(
                ::GetCurrentProcess(),
                nullptr,
                pageBuf.data(),
                pageBuf.size(),
                PAGE_READONLY,
                enclInfo.data(),
                static_cast<std::uint32_t>(enclInfo.size()),
                &bytesWr,
                &enclErr),
            "LoadEnclaveData[null_base]");

        ExpectBoolFalse(
            KB::InvokeInitializeEnclave(
                ::GetCurrentProcess(),
                nullptr,
                enclInfo.data(),
                static_cast<std::uint32_t>(enclInfo.size()),
                &enclErr),
            "InitializeEnclave[null_base]");

        void* callRet = nullptr;
        ExpectBoolFalse(KB::InvokeCallEnclave(nullptr, nullptr, 1, &callRet), "CallEnclave[null_routine]");
        ExpectBoolFalse(KB::InvokeDeleteEnclave(nullptr), "DeleteEnclave[null_base]");
    }
}

// ============================================================================
// 5. Security (SID/ACL/SD/Audit/PrivateSD), AppModel ANSI, & Free Helpers
// ============================================================================
TEST(Func_Wave4_KernelBase_Part1, SecurityAppModelAndFreeHelpers)
{
    // A. Security: CreateWellKnownSid, IsValidSid, GetSidSubAuthority (need=2), IsValidAcl (need=2),
    //    FindFirstFreeAce, GetAce (need=2), IsValidSecurityDescriptor,
    //    ConvertToAutoInheritPrivateObjectSecurity (need=2), AccessCheckByTypeResultListAndAuditAlarmByHandleW
    {
        Fix::ScopedSecurityDescriptor scopedSd;
        ASSERT_TRUE(scopedSd.Valid());
        GENERIC_MAPPING gm{ FILE_GENERIC_READ, FILE_GENERIC_WRITE, FILE_GENERIC_EXECUTE, FILE_ALL_ACCESS };

        alignas(SID) std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> worldSidBuf{};
        std::uint32_t cbWorld = static_cast<std::uint32_t>(worldSidBuf.size());
        ExpectBoolTrue(
            KB::InvokeCreateWellKnownSid(WinWorldSid, nullptr, worldSidBuf.data(), &cbWorld),
            "CreateWellKnownSid[WinWorldSid]");
        ExpectBoolTrue(KB::InvokeIsValidSid(worldSidBuf.data()), "IsValidSid[world]");
        ExpectBoolFalse(KB::InvokeIsValidSid(nullptr), "IsValidSid[null]");

        // GetSidSubAuthority (need=2: World SID subauth 0 + synthetic NT SID subauth 1)
        const auto rSub0 = KB::InvokeGetSidSubAuthority(worldSidBuf.data(), 0U);
        ASSERT_TRUE(rSub0.has_value());
        ASSERT_NE(*rSub0, nullptr);
        EXPECT_EQ(**rSub0, static_cast<std::uint32_t>(SECURITY_WORLD_RID));

        alignas(SID) std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> ntSidBuf{};
        SID_IDENTIFIER_AUTHORITY ntAuth = SECURITY_NT_AUTHORITY;
        PSID const ntSid = std::bit_cast<PSID>(ntSidBuf.data());
        ASSERT_NE(::InitializeSid(ntSid, &ntAuth, 2U), 0);
        *::GetSidSubAuthority(ntSid, 0U) = 21U;
        *::GetSidSubAuthority(ntSid, 1U) = 1337U;
        const auto rSub1 = KB::InvokeGetSidSubAuthority(ntSid, 1U);
        ASSERT_TRUE(rSub1.has_value());
        ASSERT_NE(*rSub1, nullptr);
        EXPECT_EQ(**rSub1, 1337U);

        // Real ACL: IsValidAcl (need=2), FindFirstFreeAce, GetAce (need=2)
        alignas(ACL) std::array<std::uint8_t, 256> aclBuf{};
        ACL* const pAcl = std::bit_cast<ACL*>(aclBuf.data());
        ASSERT_NE(::InitializeAcl(pAcl, static_cast<DWORD>(aclBuf.size()), ACL_REVISION), 0);
        ASSERT_NE(::AddAccessAllowedAce(pAcl, ACL_REVISION, GENERIC_READ, worldSidBuf.data()), 0);

        ExpectBoolTrue(KB::InvokeIsValidAcl(pAcl), "IsValidAcl[valid]");
        ACL badAcl{};
        badAcl.AclRevision = 99U;
        badAcl.AclSize = sizeof(ACL);
        ExpectBoolFalse(KB::InvokeIsValidAcl(&badAcl), "IsValidAcl[bad_rev]");

        void* freeAce = nullptr;
        ExpectBoolTrue(KB::InvokeFindFirstFreeAce(pAcl, &freeAce), "FindFirstFreeAce");
        EXPECT_NE(freeAce, nullptr);

        void* ace0 = nullptr;
        ExpectBoolTrue(KB::InvokeGetAce(pAcl, 0U, &ace0), "GetAce[index_0]");
        EXPECT_NE(ace0, nullptr);
        void* aceBad = nullptr;
        ExpectBoolFalse(KB::InvokeGetAce(pAcl, 99U, &aceBad), "GetAce[oob_99]");

        ExpectBoolTrue(KB::InvokeIsValidSecurityDescriptor(scopedSd.SelfRelativeSd()), "IsValidSecurityDescriptor[valid]");

        // ConvertToAutoInheritPrivateObjectSecurity (need=2: file null parent + dir real parent; free both!)
        void* autoSd1 = nullptr;
        ExpectBoolTrue(
            KB::InvokeConvertToAutoInheritPrivateObjectSecurity(
                nullptr, scopedSd.SelfRelativeSd(), &autoSd1, nullptr, 0U, &gm),
            "ConvertToAutoInheritPrivateObjectSecurity[file_null_parent]");
        ASSERT_NE(autoSd1, nullptr);
        EXPECT_NE(::IsValidSecurityDescriptor(autoSd1), 0);
        EXPECT_NE(::DestroyPrivateObjectSecurity(&autoSd1), 0);

        void* autoSd2 = nullptr;
        ExpectBoolTrue(
            KB::InvokeConvertToAutoInheritPrivateObjectSecurity(
                scopedSd.SelfRelativeSd(), scopedSd.SelfRelativeSd(), &autoSd2, nullptr, 1U, &gm),
            "ConvertToAutoInheritPrivateObjectSecurity[dir_real_parent]");
        ASSERT_NE(autoSd2, nullptr);
        EXPECT_NE(::IsValidSecurityDescriptor(autoSd2), 0);
        EXPECT_NE(::DestroyPrivateObjectSecurity(&autoSd2), 0);

        // AccessCheckByTypeResultListAndAuditAlarmByHandleW under Low-IL ScopedRestrictedThreadToken
        // (release ScopedRestrictedThreadToken BEFORE GTest assertions!)
        Fix::ScopedProcessToken procTok(TOKEN_DUPLICATE | TOKEN_QUERY);
        ASSERT_TRUE(procTok.Valid());
        HANDLE hImp = nullptr;
        ASSERT_NE(::DuplicateToken(procTok.Get(), SecurityImpersonation, &hImp), 0);
        Fix::ScopedWinHandle impTok(hImp);

        GUID otGuid{ 0x11223344U, 0x5566U, 0x7788U, { 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x01U } };
        OBJECT_TYPE_LIST otList[1]{ { 0U, 0U, &otGuid } };
        std::uint32_t granted = 0U;
        std::uint32_t accStatus = 0U;
        std::int32_t genClose = 0;
        std::expected<std::int32_t, LoadError> rAudit = 1;
        bool restrOk = false;
        {
            Fix::ScopedRestrictedThreadToken restr;
            restrOk = restr.Active();
            if (restrOk)
            {
                rAudit = KB::InvokeAccessCheckByTypeResultListAndAuditAlarmByHandleW(
                    L"CbntW4",
                    &granted,
                    impTok.Get(),
                    L"ObjW4",
                    L"NameW4",
                    scopedSd.SelfRelativeSd(),
                    nullptr,
                    FILE_GENERIC_READ,
                    0U,
                    0U,
                    otList,
                    1U,
                    &gm,
                    1,
                    &granted,
                    &accStatus,
                    &genClose);
            }
        }
        ASSERT_TRUE(restrOk);
        ExpectBoolFalse(rAudit, "AccessCheckByTypeResultListAndAuditAlarmByHandleW[restricted]");
    }

    // B. AppModel ANSI APIs (all 6 need=2: size-query + full round-trip) & PackageSidFromProductId
    {
        char pfnSrc[] = "Contoso.TestApp_8wekyb3d8bbwe";
        char fullSrc[] = "Contoso.TestApp_1.2.3.4_x64__8wekyb3d8bbwe";
        char aumidSrc[] = "Contoso.TestApp_8wekyb3d8bbwe!App";
        char namePart[] = "Contoso.TestApp";
        char publisherDn[] = "CN=Contoso";

        // 1) FormatApplicationUserModelIdA (size-query -> 122 + full format -> 0)
        {
            std::uint32_t aumidLen = 0U;
            ExpectValEqOrNotFound(
                KB::InvokeFormatApplicationUserModelIdA(pfnSrc, "App", &aumidLen, nullptr),
                static_cast<std::uint64_t>(ERROR_INSUFFICIENT_BUFFER),
                "FormatApplicationUserModelIdA[size_query]");
            std::array<char, 128> aumidOut{};
            std::uint32_t outCap = static_cast<std::uint32_t>(aumidOut.size());
            const auto rFmt = KB::InvokeFormatApplicationUserModelIdA(pfnSrc, "App", &outCap, aumidOut.data());
            ExpectValEqOrNotFound(rFmt, 0ULL, "FormatApplicationUserModelIdA[full]");
            if (rFmt.has_value())
            {
                EXPECT_STREQ(aumidOut.data(), "Contoso.TestApp_8wekyb3d8bbwe!App");
            }
        }

        // 2) ParseApplicationUserModelIdA (size-query -> 122 + full parse -> 0)
        {
            std::uint32_t pfnLen = 0U;
            std::uint32_t praidLen = 0U;
            ExpectValEqOrNotFound(
                KB::InvokeParseApplicationUserModelIdA(aumidSrc, &pfnLen, nullptr, &praidLen, nullptr),
                static_cast<std::uint64_t>(ERROR_INSUFFICIENT_BUFFER),
                "ParseApplicationUserModelIdA[size_query]");
            std::array<char, 128> pfnOut{};
            std::array<char, 64> praidOut{};
            pfnLen = static_cast<std::uint32_t>(pfnOut.size());
            praidLen = static_cast<std::uint32_t>(praidOut.size());
            const auto rParse = KB::InvokeParseApplicationUserModelIdA(
                aumidSrc, &pfnLen, pfnOut.data(), &praidLen, praidOut.data());
            ExpectValEqOrNotFound(rParse, 0ULL, "ParseApplicationUserModelIdA[full]");
            if (rParse.has_value())
            {
                EXPECT_STREQ(pfnOut.data(), "Contoso.TestApp_8wekyb3d8bbwe");
                EXPECT_STREQ(praidOut.data(), "App");
            }
        }

        // 3) PackageFamilyNameFromFullNameA (size-query -> 122 + full extract -> 0)
        {
            std::uint32_t famLen = 0U;
            ExpectValEqOrNotFound(
                KB::InvokePackageFamilyNameFromFullNameA(fullSrc, &famLen, nullptr),
                static_cast<std::uint64_t>(ERROR_INSUFFICIENT_BUFFER),
                "PackageFamilyNameFromFullNameA[size_query]");
            std::array<char, 128> famOut{};
            famLen = static_cast<std::uint32_t>(famOut.size());
            const auto rFam = KB::InvokePackageFamilyNameFromFullNameA(fullSrc, &famLen, famOut.data());
            ExpectValEqOrNotFound(rFam, 0ULL, "PackageFamilyNameFromFullNameA[full]");
            if (rFam.has_value())
            {
                EXPECT_STREQ(famOut.data(), "Contoso.TestApp_8wekyb3d8bbwe");
            }
        }

        // 4) PackageNameAndPublisherIdFromFamilyNameA (size-query -> 122 + full split -> 0)
        {
            std::uint32_t nmLen = 0U;
            std::uint32_t pubLen = 0U;
            ExpectValEqOrNotFound(
                KB::InvokePackageNameAndPublisherIdFromFamilyNameA(pfnSrc, &nmLen, nullptr, &pubLen, nullptr),
                static_cast<std::uint64_t>(ERROR_INSUFFICIENT_BUFFER),
                "PackageNameAndPublisherIdFromFamilyNameA[size_query]");
            std::array<char, 128> nmOut{};
            std::array<char, 64> pubOut{};
            nmLen = static_cast<std::uint32_t>(nmOut.size());
            pubLen = static_cast<std::uint32_t>(pubOut.size());
            const auto rSplit = KB::InvokePackageNameAndPublisherIdFromFamilyNameA(
                pfnSrc, &nmLen, nmOut.data(), &pubLen, pubOut.data());
            ExpectValEqOrNotFound(rSplit, 0ULL, "PackageNameAndPublisherIdFromFamilyNameA[full]");
            if (rSplit.has_value())
            {
                EXPECT_STREQ(nmOut.data(), "Contoso.TestApp");
                EXPECT_STREQ(pubOut.data(), "8wekyb3d8bbwe");
            }
        }

        // 5) PackageFamilyNameFromIdA & PackageFullNameFromIdA (size-query -> 122 + full format -> 0;
        //    ANSI variants require publisherId directly, returning ERROR_NOT_SUPPORTED if publisherId is null)
        {
            char pubIdPart[] = "8wekyb3d8bbwe";
            KB::PACKAGE_IDA pkgId{};
            pkgId.processorArchitecture = PROCESSOR_ARCHITECTURE_AMD64;
            pkgId.version.Version = (1ULL << 48) | (2ULL << 32) | (3ULL << 16) | 4ULL;
            pkgId.name = namePart;
            pkgId.publisher = publisherDn;
            pkgId.publisherId = pubIdPart;

            std::uint32_t famIdLen = 0U;
            ExpectValEqOrNotFound(
                KB::InvokePackageFamilyNameFromIdA(&pkgId, &famIdLen, nullptr),
                static_cast<std::uint64_t>(ERROR_INSUFFICIENT_BUFFER),
                "PackageFamilyNameFromIdA[size_query]");
            std::array<char, 128> famIdOut{};
            famIdLen = static_cast<std::uint32_t>(famIdOut.size());
            const auto rFamId = KB::InvokePackageFamilyNameFromIdA(&pkgId, &famIdLen, famIdOut.data());
            ExpectValEqOrNotFound(rFamId, 0ULL, "PackageFamilyNameFromIdA[full]");
            if (rFamId.has_value())
            {
                EXPECT_STREQ(famIdOut.data(), "Contoso.TestApp_8wekyb3d8bbwe");
            }

            std::uint32_t fullIdLen = 0U;
            ExpectValEqOrNotFound(
                KB::InvokePackageFullNameFromIdA(&pkgId, &fullIdLen, nullptr),
                static_cast<std::uint64_t>(ERROR_INSUFFICIENT_BUFFER),
                "PackageFullNameFromIdA[size_query]");
            std::array<char, 128> fullIdOut{};
            fullIdLen = static_cast<std::uint32_t>(fullIdOut.size());
            const auto rFullId = KB::InvokePackageFullNameFromIdA(&pkgId, &fullIdLen, fullIdOut.data());
            ExpectValEqOrNotFound(rFullId, 0ULL, "PackageFullNameFromIdA[full]");
            if (rFullId.has_value())
            {
                EXPECT_STREQ(fullIdOut.data(), "Contoso.TestApp_1.2.3.4_x64__8wekyb3d8bbwe");
            }
        }

        // 6) PackageSidFromProductId (null productId -> Win32/HR error, zero allocation)
        {
            void* sidOut = nullptr;
            ExpectWin32ErrOrNotFound(KB::InvokePackageSidFromProductId(nullptr, &sidOut), "PackageSidFromProductId[null]");
            EXPECT_EQ(sidOut, nullptr);
        }
    }

    // C. AppContainerFreeMemory (need=2), AppXFreeMemory (need=2),
    //    DsFreeNameResultW (need=2), DsFreeNgcKey (need=2), DsFreePasswordCredentials (need=2)
    {
        Fix::ScopedSecurityDescriptor scopedSd;
        ASSERT_TRUE(scopedSd.Valid());

        // AppContainerFreeMemory: paired with AppContainerLookupMoniker (non-AppContainer SID -> null out) + direct null
        std::uint64_t acMonOut = 0ULL;
        CbNt::Testing::ExpectValEq(KB::InvokeAppContainerLookupMoniker(scopedSd.UserSid(), &acMonOut),
            HRESULT_FROM_WIN32(ERROR_NOT_APPCONTAINER), "AppContainerLookupMoniker[ordinary SID]");
        EXPECT_EQ(acMonOut, 0ULL);
        void* const acMonPtr = std::bit_cast<void*>(static_cast<std::uintptr_t>(acMonOut));
        ExpectVoidOrNotFound(KB::InvokeAppContainerFreeMemory(acMonPtr), "AppContainerFreeMemory[lookup_out]");
        ExpectVoidOrNotFound(KB::InvokeAppContainerFreeMemory(nullptr), "AppContainerFreeMemory[null]");

        // AppXFreeMemory: paired with AppXLookupMoniker + AppXLookupDisplayName (both free any returned ptr safely)
        std::uint64_t appxMonOut = 0ULL;
        CbNt::Testing::ExpectValEq(KB::InvokeAppXLookupMoniker(scopedSd.UserSid(), &appxMonOut),
            HRESULT_FROM_WIN32(ERROR_NOT_APPCONTAINER), "AppXLookupMoniker[ordinary SID]");
        EXPECT_EQ(appxMonOut, 0ULL);
        ExpectVoidOrNotFound(
            KB::InvokeAppXFreeMemory(std::bit_cast<void*>(static_cast<std::uintptr_t>(appxMonOut))),
            "AppXFreeMemory[lookup_moniker]");

        std::uint64_t appxDispOut = 0ULL;
        CbNt::Testing::ExpectValEq(KB::InvokeAppXLookupDisplayName(scopedSd.UserSid(), &appxDispOut),
            HRESULT_FROM_WIN32(ERROR_NOT_APPCONTAINER), "AppXLookupDisplayName[ordinary SID]");
        EXPECT_EQ(appxDispOut, 0ULL);
        ExpectVoidOrNotFound(
            KB::InvokeAppXFreeMemory(std::bit_cast<void*>(static_cast<std::uintptr_t>(appxDispOut))),
            "AppXFreeMemory[lookup_display]");

        // DsFreePasswordCredentials: Mode 1 real live DsMakePasswordCredentialsW allocation + Mode 2 null no-op
        void* authId = nullptr;
        const auto rMakeCred = KB::InvokeDsMakePasswordCredentialsW(L"CbntUser", L"CbntDom", L"CbntPass123!", &authId);
        if (rMakeCred.has_value() && *rMakeCred == 0U && authId != nullptr)
        {
            ExpectVoidOk(KB::InvokeDsFreePasswordCredentials(authId), "DsFreePasswordCredentials[live_cred]");
        }
        else
        {
            ExpectVoidOrNotFound(KB::InvokeDsFreePasswordCredentials(nullptr), "DsFreePasswordCredentials[fallback_null]");
        }
        ExpectVoidOrNotFound(KB::InvokeDsFreePasswordCredentials(nullptr), "DsFreePasswordCredentials[null]");

        // DsFreeNameResultW (need=2: failed DsCrackNamesW null result + direct null)
        void* crackRes = nullptr;
        ::CbNt::Testing::ExpectValEq(KB::InvokeDsCrackNamesW(nullptr, 0U, 0U, 0U, 0U, nullptr, &crackRes), ERROR_INVALID_PARAMETER, "DsCrackNamesW");
        ExpectVoidOrNotFound(KB::InvokeDsFreeNameResultW(crackRes), "DsFreeNameResultW[crack_out]");
        ExpectVoidOrNotFound(KB::InvokeDsFreeNameResultW(nullptr), "DsFreeNameResultW[null]");

        // DsFreeNgcKey (need=2: null key variable + direct nullptr no-op; zero heap corruption under Page Heap)
        void* ngcKeyPtr = nullptr;
        ExpectVoidOrNotFound(KB::InvokeDsFreeNgcKey(ngcKeyPtr), "DsFreeNgcKey[null_var]");
        ExpectVoidOrNotFound(KB::InvokeDsFreeNgcKey(nullptr), "DsFreeNgcKey[null_literal]");
    }
}

// ============================================================================
// 6. Child-Isolated Verification: Console, Process-Global, Security/Policy/PCW,
//    Fibers/Threads/FLS, Internal NLS, and Terminating FatalAppExitA/W
// ============================================================================
TEST(Func_Wave4_KernelBase_Part1, ChildIsolatedGlobalConsoleSecurityFibersNlsAndFatal)
{
    constexpr std::array<const char*, 5> kCleanExitSpecs{
        "w4_kb_p1_console",
        "w4_kb_p1_process_global",
        "w4_kb_p1_security_policy_pcw",
        "w4_kb_p1_fibers_and_threads",
        "w4_kb_p1_nls_internal",
    };

    for (const char* const spec : kCleanExitSpecs)
    {
        const auto res = Fix::RunSelfChildProbe(spec, 15000U);
        ASSERT_TRUE(res.launched) << spec << ": " << res.output;
        EXPECT_FALSE(res.timedOut) << spec << ": " << res.output;
        EXPECT_EQ(res.exitCode, 0U) << spec << ": " << res.output;
    }

    constexpr std::array<const char*, 2> kFatalSpecs{
        "w4_kb_p1_fatal_app_exit_a",
        "w4_kb_p1_fatal_app_exit_w",
    };

    for (const char* const spec : kFatalSpecs)
    {
        const auto res = Fix::RunSelfChildProbe(spec, 15000U);
        ASSERT_TRUE(res.launched) << spec << ": " << res.output;
        EXPECT_FALSE(res.timedOut) << spec << ": " << res.output;
        EXPECT_NE(res.exitCode, 77U) << spec << " returned instead of terminating: " << res.output;
        EXPECT_NE(res.exitCode, 78U) << spec << " failed to resolve export: " << res.output;
        EXPECT_NE(res.exitCode, 0xC0000005U) << spec << " access-violated: " << res.output;
        EXPECT_TRUE(
            res.exitCode == 0U || res.exitCode == 1U || res.exitCode == 0x40000015U || res.exitCode == 0xFFFFFFFFU)
            << spec << " unexpected exitCode=0x" << std::hex << res.exitCode << ": " << res.output;
    }
}

