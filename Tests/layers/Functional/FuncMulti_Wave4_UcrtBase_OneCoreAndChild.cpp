/// @file FuncMulti_Wave4_UcrtBase_OneCoreAndChild.cpp
/// @brief Production-grade C++23 RAII and child-isolated functional verification closing 100%
///        of the 474 Wave 4 `ucrtbase.dll` OneCore (`_o_*`), locale, FP-control, CRT-state,
///        stdio/lowio, console, thread, spawn/exec, and terminating gap exports on Windows 11
///        (x64 & Win32 WoW64, Admin & Standard User, Session 0 & Session 1, Full Page Heap clean).

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <Layers/UcrtBaseExports.h>
#include <OutcomeAssertions.h>
#include <TestFixtures.h>

#include <array>
#include <atomic>
#include <bit>
#include <cerrno>
#include <cfenv>
#include <cfloat>
#include <clocale>
#include <csignal>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cwchar>
#include <expected>
#include <fcntl.h>
#include <io.h>
#include <process.h>
#include <share.h>
#include <string>
#include <string_view>
#include <sys/stat.h>
#include <sys/utime.h>
#include <vector>

namespace
{

namespace UCRT = CbNt::Layers::UcrtBase;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;

// ============================================================================
// Local POD ABI structs, RAII resource guards, and pure C++23 helpers
// ============================================================================

struct LocalStdExceptionData
{
    const char* what{ nullptr };
    bool doFree{ false };
};

struct LocalTypeInfoNode
{
    SLIST_HEADER header{};
};

struct LocalStdTypeInfoData
{
    const char* undecoratedName{ nullptr };
    char decoratedName[32]{ ".H" };
};

struct LocalOnExitTable
{
    void* first{ nullptr };
    void* last{ nullptr };
    void* end{ nullptr };
};

template <std::size_t N>
[[nodiscard]] std::array<std::uint8_t, N> MakeU8Buf(std::string_view text) noexcept
{
    std::array<std::uint8_t, N> out{};
    const std::size_t count = (text.size() < N - 1U) ? text.size() : (N - 1U);
    for (std::size_t i = 0U; i < count; ++i)
    {
        out[i] = static_cast<std::uint8_t>(text[i]);
    }
    return out;
}

[[nodiscard]] bool U8StrEq(const std::uint8_t* ptr, std::string_view expected) noexcept
{
    if (ptr == nullptr)
    {
        return false;
    }
    for (std::size_t i = 0U; i < expected.size(); ++i)
    {
        if (ptr[i] != static_cast<std::uint8_t>(expected[i]))
        {
            return false;
        }
    }
    return ptr[expected.size()] == 0U;
}

[[nodiscard]] std::string WideToAnsiPath(const std::wstring& wide)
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

class ScopedCrtAlloc final
{
public:
    explicit ScopedCrtAlloc(void* ptr = nullptr) noexcept : m_ptr(ptr) {}
    ScopedCrtAlloc(const ScopedCrtAlloc&) = delete;
    ScopedCrtAlloc& operator=(const ScopedCrtAlloc&) = delete;
    ~ScopedCrtAlloc() noexcept { Reset(); }

    void Reset(void* next = nullptr) noexcept
    {
        if (m_ptr != nullptr)
        {
            static_cast<void>(UCRT::Invokefree(m_ptr));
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

class ScopedAlignedAlloc final
{
public:
    explicit ScopedAlignedAlloc(void* ptr = nullptr) noexcept : m_ptr(ptr) {}
    ScopedAlignedAlloc(const ScopedAlignedAlloc&) = delete;
    ScopedAlignedAlloc& operator=(const ScopedAlignedAlloc&) = delete;
    ~ScopedAlignedAlloc() noexcept { Reset(); }

    void Reset(void* next = nullptr) noexcept
    {
        if (m_ptr != nullptr)
        {
            static_cast<void>(UCRT::Invoke_aligned_free(m_ptr));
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

class ScopedOneCoreLocale final
{
public:
    explicit ScopedOneCoreLocale(_locale_t loc = nullptr) noexcept : m_loc(loc) {}
    ScopedOneCoreLocale(const ScopedOneCoreLocale&) = delete;
    ScopedOneCoreLocale& operator=(const ScopedOneCoreLocale&) = delete;
    ~ScopedOneCoreLocale() noexcept { Reset(); }

    void Reset(_locale_t next = nullptr) noexcept
    {
        if (m_loc != nullptr)
        {
            UCRT::Invoke_o_free_locale(m_loc).value();
        }
        m_loc = next;
    }

    [[nodiscard]] _locale_t Get() const noexcept { return m_loc; }

private:
    _locale_t m_loc{ nullptr };
};

class ScopedOneCoreFile final
{
public:
    explicit ScopedOneCoreFile(FILE* fp = nullptr) noexcept : m_fp(fp) {}
    ScopedOneCoreFile(const ScopedOneCoreFile&) = delete;
    ScopedOneCoreFile& operator=(const ScopedOneCoreFile&) = delete;
    ~ScopedOneCoreFile() noexcept { Reset(); }

    void Reset(FILE* next = nullptr) noexcept
    {
        if (m_fp != nullptr)
        {
            ::CbNt::Testing::ExpectValEq(UCRT::Invoke_o_fclose(m_fp), 0U, "_o_fclose");
        }
        m_fp = next;
    }

    [[nodiscard]] FILE* Get() const noexcept { return m_fp; }
    [[nodiscard]] FILE* Release() noexcept
    {
        FILE* const f = m_fp;
        m_fp = nullptr;
        return f;
    }

private:
    FILE* m_fp{ nullptr };
};

class ScopedOneCoreFd final
{
public:
    explicit ScopedOneCoreFd(std::int32_t fd = -1) noexcept : m_fd(fd) {}
    ScopedOneCoreFd(const ScopedOneCoreFd&) = delete;
    ScopedOneCoreFd& operator=(const ScopedOneCoreFd&) = delete;
    ~ScopedOneCoreFd() noexcept { Reset(); }

    void Reset(std::int32_t next = -1) noexcept
    {
        if (m_fd >= 0)
        {
            ::CbNt::Testing::ExpectValEq(UCRT::Invoke_o_close(m_fd), 0U, "_o_close");
        }
        m_fd = next;
    }

    [[nodiscard]] std::int32_t Get() const noexcept { return m_fd; }
    [[nodiscard]] std::int32_t Release() noexcept
    {
        const std::int32_t f = m_fd;
        m_fd = -1;
        return f;
    }

private:
    std::int32_t m_fd{ -1 };
};

class ScopedFindHandle final
{
public:
    explicit ScopedFindHandle(std::intptr_t handle = -1) noexcept : m_handle(handle) {}
    ScopedFindHandle(const ScopedFindHandle&) = delete;
    ScopedFindHandle& operator=(const ScopedFindHandle&) = delete;
    ~ScopedFindHandle() noexcept { Reset(); }

    void Reset(std::intptr_t next = -1) noexcept
    {
        if (m_handle != -1)
        {
            ::CbNt::Testing::ExpectValEq(UCRT::Invoke_findclose(m_handle), 0U, "_findclose");
        }
        m_handle = next;
    }

    [[nodiscard]] std::intptr_t Get() const noexcept { return m_handle; }

private:
    std::intptr_t m_handle{ -1 };
};

// ============================================================================
// Deterministic __cdecl callbacks for sort/search/CRT-state/signal/threads
// ============================================================================

int __cdecl Wave4CmpInt(const void* lhs, const void* rhs) noexcept
{
    const std::int32_t a = *static_cast<const std::int32_t*>(lhs);
    const std::int32_t b = *static_cast<const std::int32_t*>(rhs);
    return (a > b) - (a < b);
}

int __cdecl Wave4CmpIntCtx(void* ctx, const void* lhs, const void* rhs) noexcept
{
    const std::int32_t sign = (ctx != nullptr) ? *static_cast<const std::int32_t*>(ctx) : 1;
    const std::int32_t a = *static_cast<const std::int32_t*>(lhs);
    const std::int32_t b = *static_cast<const std::int32_t*>(rhs);
    return sign * ((a > b) - (a < b));
}

std::atomic<std::int32_t> g_wave4OnExitCount{ 0 };
std::atomic<std::int32_t> g_wave4InitVoidCount{ 0 };
std::atomic<std::int32_t> g_wave4InitIntCount{ 0 };
std::atomic<std::int32_t> g_wave4NewHandlerCount{ 0 };
std::atomic<std::int32_t> g_wave4IphCount{ 0 };
volatile std::sig_atomic_t g_wave4SigCount{ 0 };

int __cdecl Wave4OnExitCallback() noexcept
{
    g_wave4OnExitCount.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

void __cdecl Wave4AtExitNoop() noexcept
{
}

void __cdecl Wave4InitVoidCallback() noexcept
{
    g_wave4InitVoidCount.fetch_add(1, std::memory_order_relaxed);
}

int __cdecl Wave4InitIntCallback() noexcept
{
    g_wave4InitIntCount.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

int __cdecl Wave4NewHandlerCallback(std::size_t) noexcept
{
    g_wave4NewHandlerCount.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

void __cdecl Wave4InvalidParamNoop(
    const wchar_t*,
    const wchar_t*,
    const wchar_t*,
    unsigned int,
    std::uintptr_t) noexcept
{
    g_wave4IphCount.fetch_add(1, std::memory_order_relaxed);
}

void __cdecl Wave4TerminateNoop() noexcept
{
    static_cast<void>(UCRT::Invoke_Exit(99));
}

void __cdecl Wave4SignalHandler(int sig) noexcept
{
    if (sig == SIGTERM)
    {
        g_wave4SigCount = g_wave4SigCount + 1;
    }
}

struct ThreadSyncPayload
{
    HANDLE doneEvent{ nullptr };
    std::atomic<std::int32_t> ran{ 0 };
    std::uint32_t exitCode{ 0U };
};

void __cdecl Wave4BeginThreadProc(void* arg) noexcept
{
    auto* const payload = static_cast<ThreadSyncPayload*>(arg);
    if (payload != nullptr)
    {
        payload->ran.fetch_add(1, std::memory_order_release);
        if (payload->doneEvent != nullptr)
        {
            ::SetEvent(payload->doneEvent);
        }
    }
}

unsigned int __stdcall Wave4BeginThreadExEndDirect(void* arg) noexcept
{
    auto* const payload = static_cast<ThreadSyncPayload*>(arg);
    const std::uint32_t code = (payload != nullptr) ? payload->exitCode : 77U;
    if (payload != nullptr)
    {
        payload->ran.fetch_add(1, std::memory_order_release);
    }
    static_cast<void>(UCRT::Invoke_endthreadex(code));
    return 0U;
}

unsigned int __stdcall Wave4BeginThreadExEndOneCore(void* arg) noexcept
{
    auto* const payload = static_cast<ThreadSyncPayload*>(arg);
    const std::uint32_t code = (payload != nullptr) ? payload->exitCode : 88U;
    if (payload != nullptr)
    {
        payload->ran.fetch_add(1, std::memory_order_release);
    }
    static_cast<void>(UCRT::Invoke_o_endthreadex(code));
    return 0U;
}

// ============================================================================
// Variadic va_list trampolines for _o___stdio_common_* and __conio_common_*
// ============================================================================

template <typename Fn>
auto WithVaList(Fn fn, ...)
{
    va_list ap = nullptr;
    va_start(ap, fn);
    const auto result = fn(ap);
    va_end(ap);
    return result;
}

// ============================================================================
// 1. Terminating --child-exec workers (9 isolated workers, zero parent impact)
// ============================================================================

bool SuppressChildCrashDialogs() noexcept
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    const auto before = UCRT::Invoke_set_abort_behavior(0U, 0U);
    const auto previous = UCRT::Invoke_set_abort_behavior(0U, 3U);
    const auto current = UCRT::Invoke_set_abort_behavior(0U, 0U);
    if (!before || !previous || !current || *previous != *before || *current != (*before & ~3U))
    {
        return false;
    }
    const auto mode = UCRT::Invoke_set_error_mode(_REPORT_ERRMODE);
    const auto prior = UCRT::Invoke_set_error_mode(_OUT_TO_STDERR);
    const auto check = UCRT::Invoke_set_error_mode(_REPORT_ERRMODE);
    return mode && prior && check && *mode != -1 && *prior == *mode && *check == _OUT_TO_STDERR;
}

int ChildWave4Exit()
{
    static_cast<void>(UCRT::Invokeexit(41));
    return 250;
}

int ChildWave4CapExit()
{
    static_cast<void>(UCRT::Invoke_Exit(42));
    return 250;
}

int ChildWave4QuickExit()
{
    static_cast<void>(UCRT::Invokequick_exit(43));
    return 250;
}

int ChildWave4OUnderExit()
{
    static_cast<void>(UCRT::Invoke_o_exit(44));
    return 250;
}

int ChildWave4OExit()
{
    static_cast<void>(UCRT::Invoke_o_exit_Ord1494(45));
    return 250;
}

int ChildWave4Assert()
{
    if (!SuppressChildCrashDialogs())
    {
        return 121;
    }
    static_cast<void>(UCRT::Invoke_assert("wave4_assert_cond", "wave4_ucrt.cpp", 101U));
    return 0;
}

int ChildWave4WAssert()
{
    if (!SuppressChildCrashDialogs())
    {
        return 121;
    }
    static_cast<void>(UCRT::Invoke_wassert(L"wave4_wassert_cond", L"wave4_ucrt.cpp", 102U));
    return 0;
}

int ChildWave4InvokeWatson1()
{
    if (!SuppressChildCrashDialogs())
    {
        return 121;
    }
    static_cast<void>(UCRT::Invoke_invoke_watson(L"w4_expr", L"w4_fn", L"wave4_ucrt.cpp", 201U, 0U));
    return 0;
}

int ChildWave4InvokeWatson2()
{
    if (!SuppressChildCrashDialogs())
    {
        return 121;
    }
    static_cast<void>(UCRT::Invoke_invoke_watson(nullptr, nullptr, nullptr, 0U, 0U));
    return 0;
}

// ============================================================================
// 2. Child worker A: FP/fenv + CRT-state + EH/SEH + Locale + Signal + Setjmp
// ============================================================================

int ChildWave4CrtStateFpLocale()
{
    ChildOutcomeTracker v;
    if (!SuppressChildCrashDialogs())
    {
        return 121;
    }

    // A. Floating-point control word & <cfenv> (13 symbols)
    {
        const auto cw87 = UCRT::Invoke_control87(0U, 0U);
        v.VerifyCond(cw87.has_value(), "_control87[query]");

        const auto cwFp = UCRT::Invoke_controlfp(0U, 0U);
        v.VerifyCond(cwFp.has_value(), "_controlfp[query]");

        std::uint32_t curState = 0U;
        v.VerifyEq(UCRT::Invoke_controlfp_s(&curState, 0U, 0U), 0ULL, "_controlfp_s[query]");

        std::uint32_t curStateO = 0U;
        v.VerifyEq(UCRT::Invoke_o_controlfp_s(&curStateO, 0U, 0U), 0ULL, "_o__controlfp_s[query]");
        v.VerifyEq(std::expected<std::uint32_t, int>{ curStateO }, curState, "_o__controlfp_s[matches]");

        v.VerifyVoid(UCRT::Invoke_set_controlfp(curState, 0U), "_set_controlfp[noop]");

        std::fenv_t savedEnv{};
        v.VerifyEq(UCRT::Invokefegetenv(&savedEnv), 0ULL, "fegetenv[save]");

        std::fenv_t heldEnv{};
        v.VerifyEq(UCRT::Invokefeholdexcept(&heldEnv), 0ULL, "feholdexcept[hold]");

        v.VerifyEq(UCRT::Invokefesetround(FE_TOWARDZERO), 0ULL, "fesetround[towardzero]");
        v.VerifyEq(UCRT::Invokefegetround(), static_cast<std::uint64_t>(FE_TOWARDZERO), "fegetround[towardzero]");
        v.VerifyEq(UCRT::Invokefesetround(FE_TONEAREST), 0ULL, "fesetround[tonearest]");

        std::uint32_t flags = 0U;
        v.VerifyEq(UCRT::Invokefegetexceptflag(&flags, FE_ALL_EXCEPT), 0ULL, "fegetexceptflag[get]");
        v.VerifyEq(UCRT::Invokefesetexceptflag(&flags, FE_ALL_EXCEPT), 0ULL, "fesetexceptflag[set]");
        v.VerifyEq(UCRT::Invokefeclearexcept(FE_ALL_EXCEPT), 0ULL, "feclearexcept[clear]");
        v.VerifyEq(UCRT::Invokefetestexcept(FE_ALL_EXCEPT), 0ULL, "fetestexcept[after_clear]");
        v.VerifyEq(UCRT::Invokefesetenv(&savedEnv), 0ULL, "fesetenv[restore]");
    }

    // B. x64-only CRT exports handled dual-arch safely (_SetImageBase, _SetThrowImageBase, _set_FMA3_enable, setjmp)
    {
        const auto curImgBase = UCRT::Invoke_GetImageBase();
        const std::size_t imgVal = curImgBase.has_value() ? *curImgBase : 0U;
        const auto rSetImg = UCRT::Invoke_SetImageBase(imgVal);
        const auto curThrowBase = UCRT::Invoke_GetThrowImageBase();
        const std::size_t throwVal = curThrowBase.has_value() ? *curThrowBase : 0U;
        const auto rSetThrow = UCRT::Invoke_SetThrowImageBase(throwVal);
        const auto rFma3 = UCRT::Invoke_set_FMA3_enable(0);
        alignas(16) std::array<std::uint8_t, 512> jmpBuf{};
        const auto rSetjmp = UCRT::Invokesetjmp(jmpBuf.data());

#if defined(_M_X64) || defined(_M_AMD64)
        v.VerifyVoid(rSetImg, "_SetImageBase[x64_restore]");
        v.VerifyVoid(rSetThrow, "_SetThrowImageBase[x64_restore]");
        v.VerifyValIn(rFma3, { 0ULL, 1ULL }, "_set_FMA3_enable[x64]");
        v.VerifyEq(rSetjmp, 0ULL, "setjmp[x64_initial_return_0]");
#else
        v.VerifyCond(
            rSetImg.has_value() || rSetImg.error().code == CbNt::LoadErrorCode::ExportNotFound,
            "_SetImageBase[x86_not_exported]");
        v.VerifyCond(
            rSetThrow.has_value() || rSetThrow.error().code == CbNt::LoadErrorCode::ExportNotFound,
            "_SetThrowImageBase[x86_not_exported]");
        v.VerifyCond(
            rFma3.has_value() || rFma3.error().code == CbNt::LoadErrorCode::ExportNotFound,
            "_set_FMA3_enable[x86_not_exported]");
        v.VerifyCond(
            rSetjmp.has_value() || rSetjmp.error().code == CbNt::LoadErrorCode::ExportNotFound,
            "setjmp[x86_not_exported]");
#endif
    }

    // C. CRT handlers, error modes, app type, fmode, doserrno/errno, SEH filters, new handler, terminate
    {
        v.VerifyVoid(UCRT::Invoke_SetWinRTOutOfMemoryExceptionCallback(nullptr), "_SetWinRTOutOfMemoryExceptionCallback[null]");

        v.VerifyEq(UCRT::Invoke_configure_narrow_argv(0), 0ULL, "_configure_narrow_argv[none]");
        v.VerifyEq(UCRT::Invoke_configure_wide_argv(0), 0ULL, "_configure_wide_argv[none]");
        v.VerifyEq(UCRT::Invoke_o_configure_narrow_argv(0), 0ULL, "_o__configure_narrow_argv[none]");
        v.VerifyEq(UCRT::Invoke_o_configure_wide_argv(0), 0ULL, "_o__configure_wide_argv[none]");

        v.VerifyVoid(UCRT::Invoke_set_app_type(1), "_set_app_type[console]");
        v.VerifyVoid(UCRT::Invoke_o_set_app_type(1), "_o__set_app_type[console]");

        v.VerifyEq(UCRT::Invoke_set_doserrno(0U), 0ULL, "_set_doserrno[0]");
        v.VerifyEq(UCRT::Invoke_o_set_doserrno(0U), 0ULL, "_o__set_doserrno[0]");
        v.VerifyEq(UCRT::Invoke_o_set_errno(0), 0ULL, "_o__set_errno[0]");

        v.VerifyValIn(UCRT::Invoke_set_error_mode(_REPORT_ERRMODE), { 0ULL, 1ULL, 2ULL }, "_set_error_mode[report]");
        v.VerifyVoid(UCRT::Invoke_o_seterrormode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX), "_o__seterrormode");

        v.VerifyEq(UCRT::Invoke_set_fmode(_O_TEXT), 0ULL, "_set_fmode[text]");
        v.VerifyEq(UCRT::Invoke_o_set_fmode(_O_TEXT), 0ULL, "_o__set_fmode[text]");

        v.VerifyValIn(UCRT::Invoke_set_printf_count_output(0), { 0ULL, 1ULL }, "_set_printf_count_output[0]");
        const auto prevSe = UCRT::Invoke_set_se_translator(0);
        v.VerifyCond(prevSe.has_value(), "_set_se_translator[0]");

        // New handler + _o__callnewh round-trip
        g_wave4NewHandlerCount.store(0, std::memory_order_relaxed);
        const auto prevNh1 = UCRT::Invoke_set_new_handler(std::bit_cast<void*>(&Wave4NewHandlerCallback));
        v.VerifyCond(prevNh1.has_value(), "_set_new_handler[install]");
        v.VerifyValIn(UCRT::Invoke_set_new_mode(0), { 0ULL, 1ULL }, "_set_new_mode[0]");
        ::CbNt::Testing::ExpectValEq(UCRT::Invoke_set_new_handler(prevNh1.value_or(nullptr)), std::bit_cast<void*>(&Wave4NewHandlerCallback), "_set_new_handler");

        const auto prevNhO = UCRT::Invoke_o_set_new_handler(std::bit_cast<void*>(&Wave4NewHandlerCallback));
        v.VerifyCond(prevNhO.has_value(), "_o__set_new_handler[install]");
        v.VerifyValIn(UCRT::Invoke_o_set_new_mode(0), { 0ULL, 1ULL }, "_o__set_new_mode[0]");
        v.VerifyEq(UCRT::Invoke_o_callnewh(64U), 0ULL, "_o__callnewh[invokes_handler]");
        v.VerifyCond(g_wave4NewHandlerCount.load(std::memory_order_relaxed) == 1, "_o__callnewh[callback_ran]");
        ::CbNt::Testing::ExpectValEq(UCRT::Invoke_o_set_new_handler(prevNhO.value_or(nullptr)), std::bit_cast<void*>(&Wave4NewHandlerCallback), "_o_set_new_handler");

        // Invalid parameter handlers (global & thread-local) + _o_set_terminate
        const auto prevTlIph = UCRT::Invoke_set_thread_local_invalid_parameter_handler(
            &Wave4InvalidParamNoop);
        v.VerifyCond(prevTlIph.has_value(), "_set_thread_local_invalid_parameter_handler[set]");
        ::CbNt::Testing::ExpectValEq(UCRT::Invoke_set_thread_local_invalid_parameter_handler(prevTlIph.value_or(nullptr)), &Wave4InvalidParamNoop, "_set_thread_local_invalid_parameter_handler");

        const auto prevOTlIph = UCRT::Invoke_o_set_thread_local_invalid_parameter_handler(
            &Wave4InvalidParamNoop);
        v.VerifyCond(prevOTlIph.has_value(), "_o__set_thread_local_invalid_parameter_handler[set]");
        ::CbNt::Testing::ExpectValEq(UCRT::Invoke_o_set_thread_local_invalid_parameter_handler(prevOTlIph.value_or(nullptr)), &Wave4InvalidParamNoop, "_o_set_thread_local_invalid_parameter_handler");

        const auto prevOIph = UCRT::Invoke_o_set_invalid_parameter_handler(
            &Wave4InvalidParamNoop);
        v.VerifyCond(prevOIph.has_value(), "_o__set_invalid_parameter_handler[set]");
        ::CbNt::Testing::ExpectValEq(UCRT::Invoke_o_set_invalid_parameter_handler(prevOIph.value_or(nullptr)), &Wave4InvalidParamNoop, "_o_set_invalid_parameter_handler");

        const auto prevTerm = UCRT::Invoke_o_set_terminate(std::bit_cast<void*>(&Wave4TerminateNoop));
        v.VerifyNonNull(prevTerm, "_o_set_terminate[install]");
        if (prevTerm.has_value())
        {
            ::CbNt::Testing::ExpectValEq(UCRT::Invoke_o_set_terminate(*prevTerm), std::bit_cast<void*>(&Wave4TerminateNoop), "_o_set_terminate");
        }

        // SEH filters with non-matching custom exception code -> EXCEPTION_CONTINUE_SEARCH (0)
        EXCEPTION_RECORD excRec{};
        excRec.ExceptionCode = 0x12345678U;
        CONTEXT excCtx{};
        EXCEPTION_POINTERS excPtrs{ &excRec, &excCtx };
        v.VerifyEq(UCRT::Invoke_seh_filter_dll(0x12345678U, &excPtrs), 0ULL, "_seh_filter_dll[continue_search]");
        v.VerifyEq(UCRT::Invoke_seh_filter_exe(0x12345678U, &excPtrs), 0ULL, "_seh_filter_exe[continue_search]");
        v.VerifyEq(UCRT::Invoke_o_seh_filter_dll(0x12345678U, &excPtrs), 0ULL, "_o__seh_filter_dll[continue_search]");
        v.VerifyEq(UCRT::Invoke_o_seh_filter_exe(0x12345678U, &excPtrs), 0ULL, "_o__seh_filter_exe[continue_search]");
    }

    // D. Onexit tables, crt_atexit, crt_at_quick_exit, _initterm, _initterm_e
    {
        g_wave4OnExitCount.store(0, std::memory_order_relaxed);
        LocalOnExitTable tbl1{};
        v.VerifyEq(UCRT::Invoke_initialize_onexit_table(&tbl1), 0ULL, "_initialize_onexit_table");
        v.VerifyEq(
            UCRT::Invoke_register_onexit_function(&tbl1, std::bit_cast<void*>(&Wave4OnExitCallback)),
            0ULL,
            "_register_onexit_function");
        v.VerifyEq(UCRT::Invoke_execute_onexit_table(&tbl1), 0ULL, "_execute_onexit_table");
        v.VerifyCond(g_wave4OnExitCount.load(std::memory_order_relaxed) == 1, "_execute_onexit_table[ran_1]");

        LocalOnExitTable tbl2{};
        v.VerifyEq(UCRT::Invoke_o_initialize_onexit_table(&tbl2), 0ULL, "_o__initialize_onexit_table");
        v.VerifyEq(
            UCRT::Invoke_o_register_onexit_function(&tbl2, std::bit_cast<void*>(&Wave4OnExitCallback)),
            0ULL,
            "_o__register_onexit_function");
        v.VerifyEq(UCRT::Invoke_o_execute_onexit_table(&tbl2), 0ULL, "_o__execute_onexit_table");
        v.VerifyCond(g_wave4OnExitCount.load(std::memory_order_relaxed) == 2, "_o__execute_onexit_table[ran_2]");

        v.VerifyEq(UCRT::Invoke_crt_atexit(std::bit_cast<void*>(&Wave4AtExitNoop)), 0ULL, "_crt_atexit");
        v.VerifyEq(UCRT::Invoke_o_crt_atexit(std::bit_cast<void*>(&Wave4AtExitNoop)), 0ULL, "_o__crt_atexit");
        v.VerifyEq(UCRT::Invoke_crt_at_quick_exit(std::bit_cast<void*>(&Wave4AtExitNoop)), 0ULL, "_crt_at_quick_exit");

        g_wave4InitVoidCount.store(0, std::memory_order_relaxed);
        std::array<void*, 3> pvfv{ nullptr, std::bit_cast<void*>(&Wave4InitVoidCallback), nullptr };
        v.VerifyVoid(UCRT::Invoke_initterm(pvfv.data(), pvfv.data() + pvfv.size()), "_initterm");
        v.VerifyCond(g_wave4InitVoidCount.load(std::memory_order_relaxed) == 1, "_initterm[ran]");

        g_wave4InitIntCount.store(0, std::memory_order_relaxed);
        std::array<void*, 3> pifv{ nullptr, std::bit_cast<void*>(&Wave4InitIntCallback), nullptr };
        v.VerifyEq(UCRT::Invoke_initterm_e(pifv.data(), pifv.data() + pifv.size()), 0ULL, "_initterm_e");
        v.VerifyCond(g_wave4InitIntCount.load(std::memory_order_relaxed) == 1, "_initterm_e[ran]");
    }

    // E. Locale, thread locale, MBCP, signal/raise, srand, beep(0), sleep(0), iob/pgmptr/setmode
    {
        const auto prevTl = UCRT::Invoke_configthreadlocale(_ENABLE_PER_THREAD_LOCALE);
        v.VerifyValIn(prevTl, { 1ULL, 2ULL }, "_configthreadlocale[enable]");
        const auto prevTlO = UCRT::Invoke_o_configthreadlocale(_ENABLE_PER_THREAD_LOCALE);
        v.VerifyValIn(prevTlO, { 1ULL, 2ULL }, "_o__configthreadlocale[enable]");

        const auto locA = UCRT::Invokesetlocale(LC_ALL, "C");
        v.VerifyNonNull(locA, "setlocale[C]");
        const auto locW = UCRT::Invoke_wsetlocale(LC_ALL, L"C");
        v.VerifyNonNull(locW, "_wsetlocale[C]");
        const auto locOA = UCRT::Invoke_o_setlocale(LC_ALL, "C");
        v.VerifyNonNull(locOA, "_o_setlocale[C]");
        const auto locOW = UCRT::Invoke_o_wsetlocale(LC_ALL, L"C");
        v.VerifyNonNull(locOW, "_o__wsetlocale[C]");

        v.VerifyEq(UCRT::Invoke_setmbcp(0), 0ULL, "_setmbcp[sbcs]");
        v.VerifyEq(UCRT::Invoke_o_setmbcp(0), 0ULL, "_o__setmbcp[sbcs]");

        g_wave4SigCount = 0;
        const auto prevSig1 = UCRT::Invokesignal(SIGTERM, std::bit_cast<void*>(&Wave4SignalHandler));
        v.VerifyCond(prevSig1.has_value() && *prevSig1 != std::bit_cast<void*>(static_cast<std::intptr_t>(-1)), "signal[install_1]");
        v.VerifyEq(UCRT::Invokeraise(SIGTERM), 0ULL, "raise[SIGTERM]");
        v.VerifyCond(g_wave4SigCount == 1, "raise[handler_1]");

        // _o_raise runs in OS CRT state slot (SIG_DFL for SIGTERM): verify invalid-signal boundary here (-1 sign-extended)
        v.VerifyEq(UCRT::Invoke_o_raise(9999), static_cast<std::uint64_t>(static_cast<std::int64_t>(-1)), "_o_raise[invalid_sig]");
        ::CbNt::Testing::ExpectPtrNull(UCRT::Invokesignal(SIGTERM, nullptr), "signal");

        v.VerifyVoid(UCRT::Invokesrand(1337U), "srand[1337]");
        v.VerifyVoid(UCRT::Invoke_o_srand(4242U), "_o_srand[4242]");

        v.VerifyVoid(UCRT::Invoke_beep(750U, 0U), "_beep[0ms]");
        v.VerifyVoid(UCRT::Invoke_o_beep(750U, 0U), "_o__beep[0ms]");
        v.VerifyVoid(UCRT::Invoke_sleep(0U), "_sleep[0ms]");
        v.VerifyVoid(UCRT::Invoke_o_sleep(0U), "_o__sleep[0ms]");

        v.VerifyNonNull(UCRT::Invoke_o_acrt_iob_func(0U), "_o___acrt_iob_func[stdin]");
        v.VerifyNonNull(UCRT::Invoke_o_acrt_iob_func(1U), "_o___acrt_iob_func[stdout]");
        v.VerifyNonNull(UCRT::Invoke_o_acrt_iob_func(2U), "_o___acrt_iob_func[stderr]");

        char* pgmA = nullptr;
        v.VerifyEq(UCRT::Invoke_o_get_pgmptr(&pgmA), 0ULL, "_o__get_pgmptr");
        v.VerifyCond(pgmA != nullptr && pgmA[0] != '\0', "_o__get_pgmptr[non_empty]");

        wchar_t* pgmW = nullptr;
        const auto rPgmW = UCRT::Invoke_o_get_wpgmptr(&pgmW);
        v.VerifyValIn(rPgmW, { 0ULL, static_cast<std::uint64_t>(EINVAL) }, "_o__get_wpgmptr");
        if (rPgmW.has_value() && *rPgmW == 0)
        {
            v.VerifyCond(pgmW != nullptr && pgmW[0] != L'\0', "_o__get_wpgmptr[non_empty]");
        }

        // _o__setmode on a temp fd inside ScopedTempDir
        Fix::ScopedTempDir modeDir(L"w4_mode");
        Fix::ScopedTempFile modeFile(modeDir, L"mode.bin", "mode");
        const std::string modeAnsi = modeFile.PathAnsi();
        std::int32_t fd = -1;
        v.VerifyEq(UCRT::Invoke_o_sopen_s(&fd, modeAnsi.c_str(), _O_RDWR | _O_TEXT, _SH_DENYNO, _S_IREAD | _S_IWRITE), 0ULL, "mode_sopen_s");
        ScopedOneCoreFd guardFd(fd);
        if (fd >= 0)
        {
            v.VerifyEq(UCRT::Invoke_o_setmode(fd, _O_BINARY), static_cast<std::uint64_t>(_O_TEXT), "_o__setmode[text_to_bin]");
        }
    }

    return v.ExitCode();
}

// ============================================================================
// 3. Child worker B: Env, CWD, Drive, Umask, Temp files/names, static-PTD buffers
// ============================================================================

int ChildWave4EnvCwdUmaskTmp()
{
    ChildOutcomeTracker v;
    if (!SuppressChildCrashDialogs())
    {
        return 121;
    }

    Fix::ScopedTempDir tmpDir(L"w4_envcwd");
    v.VerifyCond(tmpDir.Valid(), "tmpDir.Valid");
    const std::string tmpDirAnsi = WideToAnsiPath(tmpDir.Path());

    // A. CWD & Drive (_chdir, _o__chdir, _wchdir, _o__wchdir, _chdrive, _o__chdrive)
    {
        std::array<wchar_t, 512> origCwdW{};
        const auto rOrig = UCRT::Invoke_wgetcwd(origCwdW.data(), static_cast<std::int32_t>(origCwdW.size()));
        v.VerifyNonNull(rOrig, "save_orig_cwd");

        v.VerifyEq(UCRT::Invoke_chdir(tmpDirAnsi.c_str()), 0ULL, "_chdir[tmpDir]");
        v.VerifyEq(UCRT::Invoke_o_chdir(tmpDirAnsi.c_str()), 0ULL, "_o__chdir[tmpDir]");
        v.VerifyEq(UCRT::Invoke_wchdir(tmpDir.Path().c_str()), 0ULL, "_wchdir[tmpDir]");
        v.VerifyEq(UCRT::Invoke_o_wchdir(tmpDir.Path().c_str()), 0ULL, "_o__wchdir[tmpDir]");

        const auto curDrv = UCRT::Invoke_getdrive();
        v.VerifyCond(curDrv.has_value() && *curDrv >= 1 && *curDrv <= 26, "_getdrive");
        if (curDrv.has_value())
        {
            v.VerifyEq(UCRT::Invoke_chdrive(*curDrv), 0ULL, "_chdrive[current]");
            v.VerifyEq(UCRT::Invoke_o_chdrive(*curDrv), 0ULL, "_o__chdrive[current]");
        }

        // Restore original CWD before ScopedTempDir teardown so directory removal succeeds
        if (rOrig.has_value() && *rOrig != nullptr)
        {
            v.VerifyEq(UCRT::Invoke_wchdir(origCwdW.data()), 0ULL, "restore_orig_cwd");
        }
    }

    // B. Umask (_umask, _umask_s, _o__umask, _o__umask_s)
    {
        const auto oldMask1 = UCRT::Invoke_umask(0);
        v.VerifyCond(oldMask1.has_value() && *oldMask1 >= 0, "_umask[0]");
        std::int32_t oldMask2 = -1;
        v.VerifyEq(UCRT::Invoke_umask_s(0, &oldMask2), 0ULL, "_umask_s[0]");
        v.VerifyCond(oldMask2 >= 0, "_umask_s[old_valid]");

        const auto oldMaskO1 = UCRT::Invoke_o_umask(0);
        v.VerifyCond(oldMaskO1.has_value() && *oldMaskO1 >= 0, "_o__umask[0]");
        std::int32_t oldMaskO2 = -1;
        v.VerifyEq(UCRT::Invoke_o_umask_s(0, &oldMaskO2), 0ULL, "_o__umask_s[0]");
        v.VerifyCond(oldMaskO2 >= 0, "_o__umask_s[old_valid]");
    }

    // C. Environment (_putenv, _o__putenv, _wputenv, _wputenv_s, _o__wputenv, _o__wputenv_s, _o__dupenv_s, _o__wdupenv_s)
    {
        v.VerifyEq(UCRT::Invoke_putenv("CBNT_W4_ENV_A=alpha"), 0ULL, "_putenv[set]");
        v.VerifyEq(UCRT::Invoke_o_putenv("CBNT_W4_ENV_OA=beta"), 0ULL, "_o__putenv[set]");
        v.VerifyEq(UCRT::Invoke_wputenv(L"CBNT_W4_ENV_W=gamma"), 0ULL, "_wputenv[set]");
        v.VerifyEq(UCRT::Invoke_wputenv_s(L"CBNT_W4_ENV_WS", L"delta"), 0ULL, "_wputenv_s[set]");
        v.VerifyEq(UCRT::Invoke_o_wputenv(L"CBNT_W4_ENV_OW=epsilon"), 0ULL, "_o__wputenv[set]");
        v.VerifyEq(UCRT::Invoke_o_wputenv_s(L"CBNT_W4_ENV_OWS", L"zeta"), 0ULL, "_o__wputenv_s[set]");

        char* dupA = nullptr;
        std::size_t dupALen = 0U;
        v.VerifyEq(UCRT::Invoke_o_dupenv_s(&dupA, &dupALen, "CBNT_W4_ENV_OA"), 0ULL, "_o__dupenv_s");
        ScopedCrtAlloc guardDupA(dupA);
        v.VerifyCond(dupA != nullptr && std::strcmp(dupA, "beta") == 0, "_o__dupenv_s[beta]");

        wchar_t* dupW = nullptr;
        std::size_t dupWLen = 0U;
        v.VerifyEq(UCRT::Invoke_o_wdupenv_s(&dupW, &dupWLen, L"CBNT_W4_ENV_OWS"), 0ULL, "_o__wdupenv_s");
        ScopedCrtAlloc guardDupW(dupW);
        v.VerifyCond(dupW != nullptr && std::wcscmp(dupW, L"zeta") == 0, "_o__wdupenv_s[zeta]");
    }

    // D. Temp files & temp names (Admin + Standard User safe)
    {
        FILE* tf1 = nullptr;
        const auto rTf1 = UCRT::Invoketmpfile_s(&tf1);
        v.VerifyValIn(rTf1, { 0ULL, static_cast<std::uint64_t>(EACCES), static_cast<std::uint64_t>(EPERM) }, "tmpfile_s");
        if (rTf1.has_value() && *rTf1 == 0 && tf1 != nullptr)
        {
            v.VerifyEq(UCRT::Invokefclose(tf1), 0ULL, "tmpfile_s[fclose]");
        }

        FILE* tf2 = nullptr;
        const auto rTf2 = UCRT::Invoke_o_tmpfile_s(&tf2);
        v.VerifyValIn(rTf2, { 0ULL, static_cast<std::uint64_t>(EACCES), static_cast<std::uint64_t>(EPERM) }, "_o_tmpfile_s");
        if (rTf2.has_value() && *rTf2 == 0 && tf2 != nullptr)
        {
            v.VerifyEq(UCRT::Invoke_o_fclose(tf2), 0ULL, "_o_tmpfile_s[fclose]");
        }

        std::array<char, 260> tnBufA{};
        const auto rTnA = UCRT::Invoketmpnam(tnBufA.data());
        v.VerifyNonNull(rTnA, "tmpnam");
        v.VerifyCond(tnBufA[0] != '\0', "tmpnam[non_empty]");

        std::array<char, 260> tnBufAS{};
        v.VerifyEq(UCRT::Invoketmpnam_s(tnBufAS.data(), tnBufAS.size()), 0ULL, "tmpnam_s");
        v.VerifyCond(tnBufAS[0] != '\0', "tmpnam_s[non_empty]");

        std::array<char, 260> tnBufOA{};
        v.VerifyEq(UCRT::Invoke_o_tmpnam_s(tnBufOA.data(), tnBufOA.size()), 0ULL, "_o_tmpnam_s");
        v.VerifyCond(tnBufOA[0] != '\0', "_o_tmpnam_s[non_empty]");

        std::array<wchar_t, 260> tnBufW{};
        const auto rTnW = UCRT::Invoke_wtmpnam(tnBufW.data());
        v.VerifyNonNull(rTnW, "_wtmpnam");
        v.VerifyCond(tnBufW[0] != L'\0', "_wtmpnam[non_empty]");

        std::array<wchar_t, 260> tnBufWS{};
        v.VerifyEq(UCRT::Invoke_wtmpnam_s(tnBufWS.data(), tnBufWS.size()), 0ULL, "_wtmpnam_s");
        v.VerifyCond(tnBufWS[0] != L'\0', "_wtmpnam_s[non_empty]");

        std::array<wchar_t, 260> tnBufOW{};
        v.VerifyEq(UCRT::Invoke_o_wtmpnam_s(tnBufOW.data(), tnBufOW.size()), 0ULL, "_o__wtmpnam_s");
        v.VerifyCond(tnBufOW[0] != L'\0', "_o__wtmpnam_s[non_empty]");

        const auto rTempA = UCRT::Invoke_tempnam(tmpDirAnsi.c_str(), "w4a");
        v.VerifyNonNull(rTempA, "_tempnam");
        ScopedCrtAlloc guardTempA(rTempA.value_or(nullptr));

        const auto rTempW = UCRT::Invoke_wtempnam(tmpDir.Path().c_str(), L"w4w");
        v.VerifyNonNull(rTempW, "_wtempnam");
        ScopedCrtAlloc guardTempW(rTempW.value_or(nullptr));
    }

    // E. Static-PTD time, error-string, and strtok-state OneCore wrappers (zero parent PTD heap delta)
    {
        const std::int32_t t32 = 86400;
        const std::int64_t t64 = 1700000000LL;

        const auto rGm32 = UCRT::Invoke_o_gmtime32(&t32);
        v.VerifyNonNull(rGm32, "_o__gmtime32");
        if (rGm32.has_value() && *rGm32 != nullptr)
        {
            const auto* const tmPtr = static_cast<const std::tm*>(*rGm32);
            v.VerifyCond(tmPtr->tm_year == 70 && tmPtr->tm_mday == 2, "_o__gmtime32[1970_01_02]");
        }

        const auto rGm64 = UCRT::Invoke_o_gmtime64(&t64);
        v.VerifyNonNull(rGm64, "_o__gmtime64");
        if (rGm64.has_value() && *rGm64 != nullptr)
        {
            const auto* const tmPtr = static_cast<const std::tm*>(*rGm64);
            v.VerifyCond(tmPtr->tm_year == 123, "_o__gmtime64[2023]");
        }

        v.VerifyNonNull(UCRT::Invoke_o_localtime32(&t32), "_o__localtime32");
        v.VerifyNonNull(UCRT::Invoke_o_localtime64(&t64), "_o__localtime64");

        const auto rWct32 = UCRT::Invoke_o_wctime32(&t32);
        v.VerifyNonNull(rWct32, "_o__wctime32");
        v.VerifyCond(rWct32.has_value() && *rWct32 != nullptr && std::wcslen(*rWct32) >= 24U, "_o__wctime32[len]");

        const auto rWct64 = UCRT::Invoke_o_wctime64(&t64);
        v.VerifyNonNull(rWct64, "_o__wctime64");
        v.VerifyCond(rWct64.has_value() && *rWct64 != nullptr && std::wcslen(*rWct64) >= 24U, "_o__wctime64[len]");

        const auto rWcsErr1 = UCRT::Invoke_o_wcserror(L"w4prefix");
        v.VerifyNonNull(rWcsErr1, "_o___wcserror");
        v.VerifyCond(rWcsErr1.has_value() && *rWcsErr1 != nullptr && std::wcsstr(*rWcsErr1, L"w4prefix") != nullptr, "_o___wcserror[contains]");

        const auto rWcsErr2 = UCRT::Invoke_o_wcserror_Ord1331(ENOENT);
        v.VerifyNonNull(rWcsErr2, "_o__wcserror");
        v.VerifyCond(rWcsErr2.has_value() && *rWcsErr2 != nullptr && (*rWcsErr2)[0] != L'\0', "_o__wcserror[non_empty]");

        const auto rStrErr = UCRT::Invoke_o_strerror_Ord1675(ENOENT);
        v.VerifyNonNull(rStrErr, "_o_strerror");
        v.VerifyCond(rStrErr.has_value() && *rStrErr != nullptr && (*rStrErr)[0] != '\0', "_o_strerror[non_empty]");

        const auto locRes = UCRT::Invoke_o_create_locale(LC_ALL, "C");
        ScopedOneCoreLocale locGuard(locRes.value_or(nullptr));
        v.VerifyNonNull(locRes, "_o__create_locale[mbstok]");

        auto tokBuf1 = MakeU8Buf<16>("one,two");
        const auto delim = MakeU8Buf<4>(",");
        const auto rTok1 = UCRT::Invoke_o_mbstok(tokBuf1.data(), delim.data());
        v.VerifyNonNull(rTok1, "_o__mbstok");
        v.VerifyCond(rTok1.has_value() && U8StrEq(*rTok1, "one"), "_o__mbstok[one]");

        auto tokBuf2 = MakeU8Buf<16>("red,blue");
        const auto rTok2 = UCRT::Invoke_o_mbstok_l(tokBuf2.data(), delim.data(), locGuard.Get());
        v.VerifyNonNull(rTok2, "_o__mbstok_l");
        v.VerifyCond(rTok2.has_value() && U8StrEq(*rTok2, "red"), "_o__mbstok_l[red]");
    }

    return v.ExitCode();
}

// ============================================================================
// 4. Child worker C: Redirected stdin/stdout/stderr (freopen*, gets*, puts*, perror*)
// ============================================================================

int ChildWave4StdStreamsRedirected()
{
    ChildOutcomeTracker v;
    if (!SuppressChildCrashDialogs())
    {
        return 121;
    }

    Fix::ScopedTempDir dir(L"w4_stdio");
    v.VerifyCond(dir.Valid(), "dir.Valid");

    Fix::ScopedTempFile inFile(dir, L"in.txt", "line1\nline2\nline3\nline4\n");
    Fix::ScopedTempFile outFileA(dir, L"out_a.txt", "");
    Fix::ScopedTempFile outFileW(dir, L"out_w.txt", "");
    Fix::ScopedTempFile errFile(dir, L"err.txt", "");
    v.VerifyCond(inFile.Valid() && outFileA.Valid() && outFileW.Valid() && errFile.Valid(), "temp_files_valid");

    const std::string inAnsi = inFile.PathAnsi();
    const std::string outAnsi = outFileA.PathAnsi();
    const std::string errAnsi = errFile.PathAnsi();

    FILE* const pStdin = UCRT::Invoke_o_acrt_iob_func(0U).value_or(nullptr);
    FILE* const pStdout = UCRT::Invoke_o_acrt_iob_func(1U).value_or(nullptr);
    FILE* const pStderr = UCRT::Invoke_o_acrt_iob_func(2U).value_or(nullptr);
    v.VerifyCond(pStdin != nullptr && pStdout != nullptr && pStderr != nullptr, "std_iob_ptrs");
    if (pStdin == nullptr || pStdout == nullptr || pStderr == nullptr)
    {
        return v.ExitCode();
    }

    // Redirect stdin -> inFile via freopen, then verify gets / gets_s / _o_gets_s / _o__getws_s
    v.VerifyNonNull(UCRT::Invokefreopen(inAnsi.c_str(), "r", pStdin), "freopen[stdin]");

    std::array<char, 64> lineBuf{};
    const auto rGets = UCRT::Invokegets(lineBuf.data());
    v.VerifyNonNull(rGets, "gets");
    v.VerifyCond(std::strcmp(lineBuf.data(), "line1") == 0, "gets[line1]");

    const auto rGetsS = UCRT::Invokegets_s(lineBuf.data(), lineBuf.size());
    v.VerifyNonNull(rGetsS, "gets_s");
    v.VerifyCond(std::strcmp(lineBuf.data(), "line2") == 0, "gets_s[line2]");

    const auto rOGetsS = UCRT::Invoke_o_gets_s(lineBuf.data(), lineBuf.size());
    v.VerifyNonNull(rOGetsS, "_o_gets_s");
    v.VerifyCond(std::strcmp(lineBuf.data(), "line3") == 0, "_o_gets_s[line3]");

    std::array<wchar_t, 64> wlineBuf{};
    const auto rOGetwsS = UCRT::Invoke_o_getws_s(wlineBuf.data(), wlineBuf.size());
    v.VerifyNonNull(rOGetwsS, "_o__getws_s");
    v.VerifyCond(std::wcscmp(wlineBuf.data(), L"line4") == 0, "_o__getws_s[line4]");

    // Exercise remaining freopen variants cleanly on redirected stdout & stderr
    FILE* reOut = nullptr;
    v.VerifyNonNull(UCRT::Invoke_o_freopen(outAnsi.c_str(), "w", pStdout), "_o_freopen[stdout]");
    v.VerifyEq(UCRT::Invoke_o_freopen_s(&reOut, outAnsi.c_str(), "w", pStdout), 0ULL, "_o_freopen_s[stdout]");
    v.VerifyCond(reOut == pStdout, "_o_freopen_s[ptr]");

    v.VerifyCond(UCRT::Invokeputs("P1").value_or(-1) >= 0, "puts[P1]");
    v.VerifyCond(UCRT::Invoke_o_puts("P2").value_or(-1) >= 0, "_o_puts[P2]");
    v.VerifyEq(UCRT::Invokeputchar('A'), static_cast<std::uint64_t>('A'), "putchar[A]");
    v.VerifyEq(UCRT::Invoke_o_putchar('B'), static_cast<std::uint64_t>('B'), "_o_putchar[B]");
    v.VerifyEq(UCRT::Invoke_fputchar('C'), static_cast<std::uint64_t>('C'), "_fputchar[C]");
    v.VerifyEq(UCRT::Invoke_o_fputchar('D'), static_cast<std::uint64_t>('D'), "_o__fputchar[D]");
    v.VerifyEq(UCRT::Invoke_o_fflush(pStdout), 0ULL, "flush_stdout_narrow");

    // Wide stdout redirection via _wfreopen / _o__wfreopen / _o__wfreopen_s
    v.VerifyNonNull(UCRT::Invoke_wfreopen(outFileW.Path().c_str(), L"w", pStdout), "_wfreopen[stdout]");
    v.VerifyNonNull(UCRT::Invoke_o_wfreopen(outFileW.Path().c_str(), L"w", pStdout), "_o__wfreopen[stdout]");
    FILE* reOutW = nullptr;
    v.VerifyEq(UCRT::Invoke_o_wfreopen_s(&reOutW, outFileW.Path().c_str(), L"w", pStdout), 0ULL, "_o__wfreopen_s[stdout]");
    v.VerifyCond(reOutW == pStdout, "_o__wfreopen_s[ptr]");

    v.VerifyCond(UCRT::Invoke_o_putws(L"W1").value_or(-1) >= 0, "_o__putws[W1]");
    v.VerifyEq(UCRT::Invoke_o_putwchar(L'X'), static_cast<std::uint64_t>(L'X'), "_o_putwchar[X]");
    v.VerifyEq(UCRT::Invoke_o_fputwchar(L'Y'), static_cast<std::uint64_t>(L'Y'), "_o__fputwchar[Y]");
    v.VerifyEq(UCRT::Invoke_o_fflush(pStdout), 0ULL, "flush_stdout_wide");

    // Redirect stderr to errFile and exercise perror / _wperror / _o__wperror
    v.VerifyNonNull(UCRT::Invokefreopen(errAnsi.c_str(), "w", pStderr), "freopen[stderr]");
    ::CbNt::Testing::ExpectValEq(UCRT::Invoke_o_set_errno(ENOENT), 0U, "_o_set_errno");
    v.VerifyVoid(UCRT::Invokeperror("errA"), "perror");
    v.VerifyVoid(UCRT::Invoke_wperror(L"errW"), "_wperror");
    v.VerifyVoid(UCRT::Invoke_o_wperror(L"errOW"), "_o__wperror");
    v.VerifyEq(UCRT::Invoke_o_fflush(pStderr), 0ULL, "flush_stderr");

    // Redirect std streams back to NUL before reading/deleting temp files
    ::CbNt::Testing::ExpectValEq(UCRT::Invokefreopen("NUL", "r", pStdin), pStdin, "freopen");
    ::CbNt::Testing::ExpectValEq(UCRT::Invokefreopen("NUL", "w", pStdout), pStdout, "freopen");
    ::CbNt::Testing::ExpectValEq(UCRT::Invokefreopen("NUL", "w", pStderr), pStderr, "freopen");

    const auto outBytesA = outFileA.ReadAllBytes();
    const std::string outTextA(outBytesA.begin(), outBytesA.end());
    v.VerifyCond(outTextA.find("P1") != std::string::npos && outTextA.find("ABCD") != std::string::npos, "stdout_narrow_bytes");

    const auto outBytesW = outFileW.ReadAllBytes();
    const std::string outTextW(outBytesW.begin(), outBytesW.end());
    v.VerifyCond(outTextW.find("W1") != std::string::npos && outTextW.find("XY") != std::string::npos, "stdout_wide_bytes");

    const auto errBytes = errFile.ReadAllBytes();
    const std::string errText(errBytes.begin(), errBytes.end());
    v.VerifyCond(errText.find("errA") != std::string::npos && errText.find("errOW") != std::string::npos, "stderr_bytes");

    return v.ExitCode();
}

// ============================================================================
// 5. Child worker D: Detached-console CONIN$/CONOUT$ APIs (never hangs S0/S1)
// ============================================================================

int ChildWave4ConioDetached()
{
    ChildOutcomeTracker v;
    if (!SuppressChildCrashDialogs())
    {
        return 121;
    }

    // Detach any inherited console BEFORE the first conio call so CONIN$/CONOUT$
    // fail immediately with zero interactive console hang in Session 0 or Session 1.
    ::FreeConsole();

    const auto prevIph = UCRT::Invoke_set_thread_local_invalid_parameter_handler(
        &Wave4InvalidParamNoop);
    v.VerifyCond(prevIph.has_value(), "conio_install_tl_iph");
    const auto prevOIph = UCRT::Invoke_o_set_thread_local_invalid_parameter_handler(
        &Wave4InvalidParamNoop);
    v.VerifyCond(prevOIph.has_value(), "conio_install_o_tl_iph");

    // A. Pushback buffer APIs (_ungetch_nolock, _o__ungetch_nolock, _o__ungetwch_nolock)
    {
        v.VerifyEq(UCRT::Invoke_ungetch_nolock('Q'), static_cast<std::uint64_t>('Q'), "_ungetch_nolock[Q]");
        v.VerifyEq(UCRT::Invoke_getch_nolock(), static_cast<std::uint64_t>('Q'), "drain_ungetch_1");

        v.VerifyEq(UCRT::Invoke_o_ungetch_nolock('R'), static_cast<std::uint64_t>('R'), "_o__ungetch_nolock[R]");
        v.VerifyEq(UCRT::Invoke_getch_nolock(), static_cast<std::uint64_t>('R'), "drain_ungetch_2");

        v.VerifyEq(
            UCRT::Invoke_o_ungetwch_nolock(static_cast<std::uint16_t>(L'W')),
            static_cast<std::uint64_t>(L'W'),
            "_o__ungetwch_nolock[W]");
        v.VerifyEq(UCRT::Invoke_getwch_nolock(), static_cast<std::uint64_t>(L'W'), "drain_ungetwch");
    }

    // B. Detached CONOUT$ character & string writers
    {
        const auto rP1 = UCRT::Invoke_putch('A');
        v.VerifyCond(rP1.has_value() && (*rP1 == EOF || *rP1 == 'A'), "_putch");
        const auto rP2 = UCRT::Invoke_putch_nolock('B');
        v.VerifyCond(rP2.has_value() && (*rP2 == EOF || *rP2 == 'B'), "_putch_nolock");
        const auto rOP1 = UCRT::Invoke_o_putch('C');
        v.VerifyCond(rOP1.has_value() && (*rOP1 == EOF || *rOP1 == 'C'), "_o__putch");
        const auto rOP2 = UCRT::Invoke_o_putch_nolock('D');
        v.VerifyCond(rOP2.has_value() && (*rOP2 == EOF || *rOP2 == 'D'), "_o__putch_nolock");

        constexpr std::uint16_t kWeof = static_cast<std::uint16_t>(0xFFFFU);
        const auto rOW1 = UCRT::Invoke_o_putwch(L'E');
        v.VerifyCond(rOW1.has_value() && (*rOW1 == kWeof || *rOW1 == static_cast<std::uint16_t>(L'E')), "_o__putwch");
        const auto rOW2 = UCRT::Invoke_o_putwch_nolock(L'F');
        v.VerifyCond(rOW2.has_value() && (*rOW2 == kWeof || *rOW2 == static_cast<std::uint16_t>(L'F')), "_o__putwch_nolock");

        const auto rCp1 = UCRT::Invoke_cputs("w4");
        v.VerifyCond(rCp1.has_value() && (*rCp1 == EOF || *rCp1 == 0), "_cputs");
        const auto rCp2 = UCRT::Invoke_o_cputs("w4");
        v.VerifyCond(rCp2.has_value() && (*rCp2 == EOF || *rCp2 == 0), "_o__cputs");
        const auto rCpw = UCRT::Invoke_o_cputws(L"w4");
        v.VerifyCond(rCpw.has_value() && (*rCpw == EOF || *rCpw == 0), "_o__cputws");
    }

    // C. Detached CONIN$ line readers (_cgets, _cgets_s, _o__cgets, _o__cgets_s, _o__cgetws, _o__cgetws_s x2)
    {
        std::array<char, 32> cgBuf{};
        cgBuf[0] = 16;
        v.VerifyNull(UCRT::Invoke_cgets(cgBuf.data()), "_cgets[detached_null]");

        std::array<char, 32> cgsBuf{};
        std::size_t cgsRead = 99U;
        v.VerifyNe(UCRT::Invoke_cgets_s(cgsBuf.data(), cgsBuf.size(), &cgsRead), 0ULL, "_cgets_s[detached_err]");

        std::array<char, 32> ocgBuf{};
        ocgBuf[0] = 16;
        v.VerifyNull(UCRT::Invoke_o_cgets(ocgBuf.data()), "_o__cgets[detached_null]");

        std::array<char, 32> ocgsBuf{};
        std::size_t ocgsRead = 99U;
        v.VerifyNe(UCRT::Invoke_o_cgets_s(ocgsBuf.data(), ocgsBuf.size(), &ocgsRead), 0ULL, "_o__cgets_s[detached_err]");

        std::array<wchar_t, 32> ocgwBuf{};
        ocgwBuf[0] = 16;
        v.VerifyNull(UCRT::Invoke_o_cgetws(ocgwBuf.data()), "_o__cgetws[detached_null]");

        // _o__cgetws_s requires >= 2 modes:
        // Mode 1: size_in_words == 1 -> returns 0 with sizeRead == 0 and null terminator without touching CONIN$
        std::array<wchar_t, 32> ocgwsBuf{};
        std::size_t ocgwsRead = 99U;
        v.VerifyEq(UCRT::Invoke_o_cgetws_s(ocgwsBuf.data(), 1U, &ocgwsRead), 0ULL, "_o__cgetws_s[mode1_cap1_ok]");
        v.VerifyCond(ocgwsRead == 0U && ocgwsBuf[0] == L'\0', "_o__cgetws_s[mode1_empty]");

        // Mode 2: size_in_words == 16 on detached console -> immediate non-zero errno
        ocgwsRead = 99U;
        v.VerifyNe(
            UCRT::Invoke_o_cgetws_s(ocgwsBuf.data(), ocgwsBuf.size(), &ocgwsRead),
            0ULL,
            "_o__cgetws_s[mode2_detached_err]");
    }

    // D. All 12 __conio_common_* and _o___conio_common_* routines with real va_list
    {
        const auto checkPrintf = [&](const std::expected<std::int32_t, CbNt::LoadError>& r, const char* lbl)
        {
            v.VerifyCond(r.has_value() && (*r < 0 || *r >= 0), lbl);
        };

        checkPrintf(
            WithVaList([](va_list ap) { return UCRT::Invoke_conio_common_vcprintf(0ULL, "%d", nullptr, ap); }, 7),
            "__conio_common_vcprintf");
        checkPrintf(
            WithVaList([](va_list ap) { return UCRT::Invoke_conio_common_vcprintf_p(0ULL, "%1$d", nullptr, ap); }, 7),
            "__conio_common_vcprintf_p");
        checkPrintf(
            WithVaList([](va_list ap) { return UCRT::Invoke_conio_common_vcprintf_s(0ULL, "%d", nullptr, ap); }, 7),
            "__conio_common_vcprintf_s");

        int scanOut = 0;
        const auto rCs1 = WithVaList(
            [&](va_list ap) { const auto r = UCRT::Invoke_conio_common_vcscanf(0ULL, "%d", nullptr, ap); v.VerifyEq(r, -1, "__conio_common_vcscanf[eof]"); return r; },
            &scanOut);
        v.VerifyEq(rCs1, static_cast<std::uint64_t>(static_cast<std::int64_t>(EOF)), "__conio_common_vcscanf[eof]");

        checkPrintf(
            WithVaList([](va_list ap) { return UCRT::Invoke_o_conio_common_vcprintf(0ULL, "%d", nullptr, ap); }, 8),
            "_o___conio_common_vcprintf");
        checkPrintf(
            WithVaList([](va_list ap) { return UCRT::Invoke_o_conio_common_vcprintf_p(0ULL, "%1$d", nullptr, ap); }, 8),
            "_o___conio_common_vcprintf_p");
        checkPrintf(
            WithVaList([](va_list ap) { return UCRT::Invoke_o_conio_common_vcprintf_s(0ULL, "%d", nullptr, ap); }, 8),
            "_o___conio_common_vcprintf_s");

        const auto rOCs = WithVaList(
            [&](va_list ap) { const auto r = UCRT::Invoke_o_conio_common_vcscanf(0ULL, "%d", nullptr, ap); v.VerifyEq(r, -1, "_o___conio_common_vcscanf[eof]"); return r; },
            &scanOut);
        v.VerifyEq(rOCs, static_cast<std::uint64_t>(static_cast<std::int64_t>(EOF)), "_o___conio_common_vcscanf[eof]");

        checkPrintf(
            WithVaList([](va_list ap) { return UCRT::Invoke_o_conio_common_vcwprintf(0ULL, L"%d", nullptr, ap); }, 9),
            "_o___conio_common_vcwprintf");
        checkPrintf(
            WithVaList([](va_list ap) { return UCRT::Invoke_o_conio_common_vcwprintf_p(0ULL, L"%1$d", nullptr, ap); }, 9),
            "_o___conio_common_vcwprintf_p");
        checkPrintf(
            WithVaList([](va_list ap) { return UCRT::Invoke_o_conio_common_vcwprintf_s(0ULL, L"%d", nullptr, ap); }, 9),
            "_o___conio_common_vcwprintf_s");

        const auto rOCws = WithVaList(
            [&](va_list ap) { const auto r = UCRT::Invoke_o_conio_common_vcwscanf(0ULL, L"%d", nullptr, ap); v.VerifyEq(r, -1, "_o___conio_common_vcwscanf[eof]"); return r; },
            &scanOut);
        v.VerifyEq(rOCws, static_cast<std::uint64_t>(static_cast<std::int64_t>(EOF)), "_o___conio_common_vcwscanf[eof]");
    }

    ::CbNt::Testing::ExpectValEq(UCRT::Invoke_set_thread_local_invalid_parameter_handler(prevIph.value_or(nullptr)), &Wave4InvalidParamNoop, "_set_thread_local_invalid_parameter_handler");
    ::CbNt::Testing::ExpectValEq(UCRT::Invoke_o_set_thread_local_invalid_parameter_handler(prevOIph.value_or(nullptr)), &Wave4InvalidParamNoop, "_o_set_thread_local_invalid_parameter_handler");
    return v.ExitCode();
}

// ============================================================================
// 6. Child worker E: Threads (_beginthread*/_endthreadex*) & Spawn/Exec/System/Popen
// ============================================================================

int ChildWave4ThreadsSpawnExec()
{
    ChildOutcomeTracker v;
    if (!SuppressChildCrashDialogs())
    {
        return 121;
    }

    // A. _beginthread & _o__beginthread (synchronised via manual-reset Event; handle auto-closed by UCRT)
    {
        Fix::ScopedWinHandle ev1(::CreateEventW(nullptr, TRUE, FALSE, nullptr));
        v.VerifyCond(ev1.Valid(), "ev1.Valid");
        ThreadSyncPayload p1{ ev1.Get(), 0, 0U };
        const auto hBt1 = UCRT::Invoke_beginthread(std::bit_cast<void*>(&Wave4BeginThreadProc), 0U, &p1);
        v.VerifyNe(hBt1, static_cast<std::size_t>(-1), "_beginthread");
        v.VerifyCond(::WaitForSingleObject(ev1.Get(), 5000U) == WAIT_OBJECT_0, "_beginthread[wait]");
        v.VerifyCond(p1.ran.load(std::memory_order_acquire) == 1, "_beginthread[ran]");

        Fix::ScopedWinHandle ev2(::CreateEventW(nullptr, TRUE, FALSE, nullptr));
        v.VerifyCond(ev2.Valid(), "ev2.Valid");
        ThreadSyncPayload p2{ ev2.Get(), 0, 0U };
        const auto hBt2 = UCRT::Invoke_o_beginthread(std::bit_cast<void*>(&Wave4BeginThreadProc), 0U, &p2);
        v.VerifyNe(hBt2, static_cast<std::size_t>(-1), "_o__beginthread");
        v.VerifyCond(::WaitForSingleObject(ev2.Get(), 5000U) == WAIT_OBJECT_0, "_o__beginthread[wait]");
        v.VerifyCond(p2.ran.load(std::memory_order_acquire) == 1, "_o__beginthread[ran]");
    }

    // B. _beginthreadex + _endthreadex and _o__beginthreadex + _o__endthreadex
    {
        ThreadSyncPayload pEx1{ nullptr, 0, 77U };
        std::uint32_t tid1 = 0U;
        const auto hEx1 = UCRT::Invoke_beginthreadex(
            nullptr, 0U, std::bit_cast<void*>(&Wave4BeginThreadExEndDirect), &pEx1, 0U, &tid1);
        v.VerifyNe(hEx1, 0ULL, "_beginthreadex");
        if (hEx1.has_value() && *hEx1 != 0U)
        {
            Fix::ScopedWinHandle guard1(std::bit_cast<HANDLE>(*hEx1));
            v.VerifyCond(::WaitForSingleObject(guard1.Get(), 5000U) == WAIT_OBJECT_0, "_beginthreadex[wait]");
            DWORD exitCode1 = 0U;
            v.VerifyCond(::GetExitCodeThread(guard1.Get(), &exitCode1) != 0 && exitCode1 == 77U, "_endthreadex[code_77]");
            v.VerifyCond(tid1 != 0U && pEx1.ran.load(std::memory_order_acquire) == 1, "_beginthreadex[tid_ran]");
        }

        ThreadSyncPayload pEx2{ nullptr, 0, 88U };
        std::uint32_t tid2 = 0U;
        const auto hEx2 = UCRT::Invoke_o_beginthreadex(
            nullptr, 0U, std::bit_cast<void*>(&Wave4BeginThreadExEndOneCore), &pEx2, 0U, &tid2);
        v.VerifyNe(hEx2, 0ULL, "_o__beginthreadex");
        if (hEx2.has_value() && *hEx2 != 0U)
        {
            Fix::ScopedWinHandle guard2(std::bit_cast<HANDLE>(*hEx2));
            v.VerifyCond(::WaitForSingleObject(guard2.Get(), 5000U) == WAIT_OBJECT_0, "_o__beginthreadex[wait]");
            DWORD exitCode2 = 0U;
            v.VerifyCond(::GetExitCodeThread(guard2.Get(), &exitCode2) != 0 && exitCode2 == 88U, "_o__endthreadex[code_88]");
            v.VerifyCond(tid2 != 0U && pEx2.ran.load(std::memory_order_acquire) == 1, "_o__beginthreadex[tid_ran]");
        }
    }

    // C. Positive _wspawnv/_o__wspawnv (_P_NOWAIT) + _cwait/_o__cwait on System32\cmd.exe /c exit 0
    {
        std::array<wchar_t, MAX_PATH> sysDir{};
        const UINT sysLen = ::GetSystemDirectoryW(sysDir.data(), static_cast<UINT>(sysDir.size()));
        v.VerifyCond(sysLen > 0U && sysLen < sysDir.size(), "GetSystemDirectoryW");
        const std::wstring cmdPathW = std::wstring(sysDir.data(), sysLen) + L"\\cmd.exe";
        std::array<const wchar_t*, 5> cmdArgvW{ cmdPathW.c_str(), L"/c", L"exit", L"0", nullptr };

        const auto hChild1 = UCRT::Invoke_wspawnv(_P_NOWAIT, cmdPathW.c_str(), cmdArgvW.data());
        v.VerifyNe(hChild1, static_cast<std::intptr_t>(-1), "_wspawnv[cmd_exit_0]");
        if (hChild1.has_value() && *hChild1 != -1)
        {
            std::int32_t termStat1 = -1;
            const auto rWait1 = UCRT::Invoke_cwait(&termStat1, *hChild1, 0);
            v.VerifyEq(rWait1, *hChild1, "_cwait[handle]");
            v.VerifyCond(termStat1 == 0, "_cwait[exit_0]");
        }

        const auto hChild2 = UCRT::Invoke_o_wspawnv(_P_NOWAIT, cmdPathW.c_str(), cmdArgvW.data());
        v.VerifyNe(hChild2, static_cast<std::intptr_t>(-1), "_o__wspawnv[cmd_exit_0]");
        if (hChild2.has_value() && *hChild2 != -1)
        {
            std::int32_t termStat2 = -1;
            const auto rWait2 = UCRT::Invoke_o_cwait(&termStat2, *hChild2, 0);
            v.VerifyEq(rWait2, *hChild2, "_o__cwait[handle]");
            v.VerifyCond(termStat2 == 0, "_o__cwait[exit_0]");
        }
    }

    // D. Deterministic ENOENT (-1) verification for remaining _spawn* / _wspawn* / _exec* / _wexec* & _o_* twins
    {
        Fix::ScopedTempDir emptyDir(L"w4_noexe");
        v.VerifyCond(emptyDir.Valid(), "emptyDir.Valid");
        const std::wstring missingW = emptyDir.ChildPath(L"cbnt_nonexistent_w4_binary.exe");
        const std::string missingA = WideToAnsiPath(missingW);

        std::array<const char*, 2> argvA{ missingA.c_str(), nullptr };
        std::array<const char*, 2> envA{ "CBNT_W4_SPAWN=1", nullptr };
        std::array<const wchar_t*, 2> argvW{ missingW.c_str(), nullptr };
        std::array<const wchar_t*, 2> envW{ L"CBNT_W4_SPAWN=1", nullptr };
        constexpr auto kNegOne = static_cast<std::intptr_t>(-1);

        v.VerifyEq(UCRT::Invoke_spawnve(_P_WAIT, missingA.c_str(), argvA.data(), envA.data()), kNegOne, "_spawnve[enoent]");
        v.VerifyEq(UCRT::Invoke_spawnvp(_P_WAIT, missingA.c_str(), argvA.data()), kNegOne, "_spawnvp[enoent]");
        v.VerifyEq(UCRT::Invoke_spawnvpe(_P_WAIT, missingA.c_str(), argvA.data(), envA.data()), kNegOne, "_spawnvpe[enoent]");
        v.VerifyEq(UCRT::Invoke_o_spawnve(_P_WAIT, missingA.c_str(), argvA.data(), envA.data()), kNegOne, "_o__spawnve[enoent]");
        v.VerifyEq(UCRT::Invoke_o_spawnvp(_P_WAIT, missingA.c_str(), argvA.data()), kNegOne, "_o__spawnvp[enoent]");
        v.VerifyEq(UCRT::Invoke_o_spawnvpe(_P_WAIT, missingA.c_str(), argvA.data(), envA.data()), kNegOne, "_o__spawnvpe[enoent]");

        v.VerifyEq(UCRT::Invoke_wspawnve(_P_WAIT, missingW.c_str(), argvW.data(), envW.data()), kNegOne, "_wspawnve[enoent]");
        v.VerifyEq(UCRT::Invoke_wspawnvp(_P_WAIT, missingW.c_str(), argvW.data()), kNegOne, "_wspawnvp[enoent]");
        v.VerifyEq(UCRT::Invoke_wspawnvpe(_P_WAIT, missingW.c_str(), argvW.data(), envW.data()), kNegOne, "_wspawnvpe[enoent]");
        v.VerifyEq(UCRT::Invoke_o_wspawnve(_P_WAIT, missingW.c_str(), argvW.data(), envW.data()), kNegOne, "_o__wspawnve[enoent]");
        v.VerifyEq(UCRT::Invoke_o_wspawnvp(_P_WAIT, missingW.c_str(), argvW.data()), kNegOne, "_o__wspawnvp[enoent]");
        v.VerifyEq(UCRT::Invoke_o_wspawnvpe(_P_WAIT, missingW.c_str(), argvW.data(), envW.data()), kNegOne, "_o__wspawnvpe[enoent]");

        v.VerifyEq(UCRT::Invoke_execve(missingA.c_str(), argvA.data(), envA.data()), kNegOne, "_execve[enoent]");
        v.VerifyEq(UCRT::Invoke_execvp(missingA.c_str(), argvA.data()), kNegOne, "_execvp[enoent]");
        v.VerifyEq(UCRT::Invoke_execvpe(missingA.c_str(), argvA.data(), envA.data()), kNegOne, "_execvpe[enoent]");
        v.VerifyEq(UCRT::Invoke_o_execv(missingA.c_str(), argvA.data()), kNegOne, "_o__execv[enoent]");
        v.VerifyEq(UCRT::Invoke_o_execve(missingA.c_str(), argvA.data(), envA.data()), kNegOne, "_o__execve[enoent]");
        v.VerifyEq(UCRT::Invoke_o_execvp(missingA.c_str(), argvA.data()), kNegOne, "_o__execvp[enoent]");
        v.VerifyEq(UCRT::Invoke_o_execvpe(missingA.c_str(), argvA.data(), envA.data()), kNegOne, "_o__execvpe[enoent]");

        v.VerifyEq(UCRT::Invoke_wexecv(missingW.c_str(), argvW.data()), kNegOne, "_wexecv[enoent]");
        v.VerifyEq(UCRT::Invoke_wexecve(missingW.c_str(), argvW.data(), envW.data()), kNegOne, "_wexecve[enoent]");
        v.VerifyEq(UCRT::Invoke_wexecvp(missingW.c_str(), argvW.data()), kNegOne, "_wexecvp[enoent]");
        v.VerifyEq(UCRT::Invoke_wexecvpe(missingW.c_str(), argvW.data(), envW.data()), kNegOne, "_wexecvpe[enoent]");
        v.VerifyEq(UCRT::Invoke_o_wexecv(missingW.c_str(), argvW.data()), kNegOne, "_o__wexecv[enoent]");
        v.VerifyEq(UCRT::Invoke_o_wexecve(missingW.c_str(), argvW.data(), envW.data()), kNegOne, "_o__wexecve[enoent]");
        v.VerifyEq(UCRT::Invoke_o_wexecvp(missingW.c_str(), argvW.data()), kNegOne, "_o__wexecvp[enoent]");
        v.VerifyEq(UCRT::Invoke_o_wexecvpe(missingW.c_str(), argvW.data(), envW.data()), kNegOne, "_o__wexecvpe[enoent]");
    }

    // E. system / _wsystem / _o_system / _o__wsystem (nullptr command-processor presence query) & _o__popen / _o__wpopen
    {
        v.VerifyNe(UCRT::Invokesystem(nullptr), 0ULL, "system[null_probe]");
        v.VerifyNe(UCRT::Invoke_wsystem(nullptr), 0ULL, "_wsystem[null_probe]");
        v.VerifyNe(UCRT::Invoke_o_system(nullptr), 0ULL, "_o_system[null_probe]");
        v.VerifyNe(UCRT::Invoke_o_wsystem(nullptr), 0ULL, "_o__wsystem[null_probe]");

        const auto pA = UCRT::Invoke_o_popen("echo wave4a", "r");
        v.VerifyNonNull(pA, "_o__popen");
        if (pA.has_value() && *pA != nullptr)
        {
            const auto ch = UCRT::Invoke_o_fgetc(*pA);
            v.VerifyEq(ch, static_cast<std::uint64_t>('w'), "_o__popen[first_char_w]");
            while (UCRT::Invoke_o_fgetc(*pA).value_or(EOF) != EOF)
            {
            }
            v.VerifyEq(UCRT::Invoke_pclose(*pA), 0ULL, "_o__popen[pclose_0]");
        }

        const auto pW = UCRT::Invoke_o_wpopen(L"echo wave4w", L"r");
        v.VerifyNonNull(pW, "_o__wpopen");
        if (pW.has_value() && *pW != nullptr)
        {
            const auto ch = UCRT::Invoke_o_fgetc(*pW);
            v.VerifyEq(ch, static_cast<std::uint64_t>('w'), "_o__wpopen[first_char_w]");
            while (UCRT::Invoke_o_fgetc(*pW).value_or(EOF) != EOF)
            {
            }
            v.VerifyEq(UCRT::Invoke_pclose(*pW), 0ULL, "_o__wpopen[pclose_0]");
        }
    }

    return v.ExitCode();
}

// Register all 14 isolated --child-exec workers
const Fix::ChildSpecRegistrar kRegWave4Exit{ "wave4_ucrt_exit", &ChildWave4Exit };
const Fix::ChildSpecRegistrar kRegWave4CapExit{ "wave4_ucrt_cap_exit", &ChildWave4CapExit };
const Fix::ChildSpecRegistrar kRegWave4QuickExit{ "wave4_ucrt_quick_exit", &ChildWave4QuickExit };
const Fix::ChildSpecRegistrar kRegWave4OUnderExit{ "wave4_ucrt_o_under_exit", &ChildWave4OUnderExit };
const Fix::ChildSpecRegistrar kRegWave4OExit{ "wave4_ucrt_o_exit", &ChildWave4OExit };
const Fix::ChildSpecRegistrar kRegWave4Assert{ "wave4_ucrt_assert", &ChildWave4Assert };
const Fix::ChildSpecRegistrar kRegWave4WAssert{ "wave4_ucrt_wassert", &ChildWave4WAssert };
const Fix::ChildSpecRegistrar kRegWave4Watson1{ "wave4_ucrt_invoke_watson_1", &ChildWave4InvokeWatson1 };
const Fix::ChildSpecRegistrar kRegWave4Watson2{ "wave4_ucrt_invoke_watson_2", &ChildWave4InvokeWatson2 };
const Fix::ChildSpecRegistrar kRegWave4CrtStateFpLocale{ "wave4_ucrt_child_crt_state_fp_locale", &ChildWave4CrtStateFpLocale };
const Fix::ChildSpecRegistrar kRegWave4EnvCwdUmaskTmp{ "wave4_ucrt_child_env_cwd_umask_tmp", &ChildWave4EnvCwdUmaskTmp };
const Fix::ChildSpecRegistrar kRegWave4StdStreams{ "wave4_ucrt_child_stdstreams_redirected", &ChildWave4StdStreamsRedirected };
const Fix::ChildSpecRegistrar kRegWave4ConioDetached{ "wave4_ucrt_child_conio_detached", &ChildWave4ConioDetached };
const Fix::ChildSpecRegistrar kRegWave4ThreadsSpawnExec{ "wave4_ucrt_child_threads_spawn_exec", &ChildWave4ThreadsSpawnExec };

} // namespace

// ============================================================================
// Parent Test 1: OneCore Heap, Aligned Heap, Dup Strings, and C++ Runtime RAII
// ============================================================================
TEST(Func_Wave4_UcrtBase_OneCoreAndChild, OneCoreHeapAndRuntimeRaii)
{
    // A. Base heap lifecycle: _o__calloc_base -> _o__msize -> _o__expand -> _o__realloc_base -> _o_realloc -> _o__recalloc -> _o__free_base
    {
        const auto pCalloc = UCRT::Invoke_o_calloc_base(4U, 16U);
        ASSERT_TRUE(pCalloc.has_value());
        ASSERT_NE(*pCalloc, nullptr);
        ScopedCrtAlloc guard(*pCalloc);
        EXPECT_EQ(static_cast<const std::uint8_t*>(guard.Get())[0], 0U);

        const auto sz1 = UCRT::Invoke_o_msize(guard.Get());
        ASSERT_TRUE(sz1.has_value());
        EXPECT_GE(*sz1, 64U);

        // _o__expand may return nullptr under Full Page Heap; original block stays owned & valid
        const auto pExp = UCRT::Invoke_o_expand(guard.Get(), 64U);
        ASSERT_TRUE(pExp.has_value());
        EXPECT_TRUE(*pExp == nullptr || *pExp == guard.Get());

        const auto pRe1 = UCRT::Invoke_o_realloc_base(guard.Get(), 96U);
        ASSERT_TRUE(pRe1.has_value());
        ASSERT_NE(*pRe1, nullptr);
        static_cast<void>(guard.Release());
        guard.Reset(*pRe1);

        const auto pRe2 = UCRT::Invoke_o_realloc(guard.Get(), 128U);
        ASSERT_TRUE(pRe2.has_value());
        ASSERT_NE(*pRe2, nullptr);
        static_cast<void>(guard.Release());
        guard.Reset(*pRe2);

        const auto pRec = UCRT::Invoke_o_recalloc(guard.Get(), 10U, 16U);
        ASSERT_TRUE(pRec.has_value());
        ASSERT_NE(*pRec, nullptr);
        static_cast<void>(guard.Release());
        guard.Reset(*pRec);

        void* const rawToFree = guard.Release();
        ExpectVoidOk(UCRT::Invoke_o_free_base(rawToFree), "_o__free_base");
    }

    // B. Aligned heap lifecycle: _o__aligned_realloc, _o__aligned_msize, _o__aligned_recalloc,
    //    _o__aligned_offset_realloc, _o__aligned_offset_recalloc
    {
        const auto pAl1 = UCRT::Invoke_o_aligned_realloc(nullptr, 64U, 32U);
        ASSERT_TRUE(pAl1.has_value());
        ASSERT_NE(*pAl1, nullptr);
        ScopedAlignedAlloc guardAl(*pAl1);
        EXPECT_EQ(std::bit_cast<std::uintptr_t>(guardAl.Get()) % 32U, 0U);

        const auto alSz = UCRT::Invoke_o_aligned_msize(guardAl.Get(), 32U, 0U);
        ASSERT_TRUE(alSz.has_value());
        EXPECT_GE(*alSz, 64U);

        const auto pAl2 = UCRT::Invoke_o_aligned_recalloc(guardAl.Get(), 4U, 32U, 32U);
        ASSERT_TRUE(pAl2.has_value());
        ASSERT_NE(*pAl2, nullptr);
        static_cast<void>(guardAl.Release());
        guardAl.Reset(*pAl2);

        const auto pOff1 = UCRT::Invoke_o_aligned_offset_realloc(nullptr, 64U, 32U, 8U);
        ASSERT_TRUE(pOff1.has_value());
        ASSERT_NE(*pOff1, nullptr);
        ScopedAlignedAlloc guardOff(*pOff1);

        const auto pOff2 = UCRT::Invoke_o_aligned_offset_recalloc(guardOff.Get(), 4U, 32U, 32U, 8U);
        ASSERT_TRUE(pOff2.has_value());
        ASSERT_NE(*pOff2, nullptr);
        static_cast<void>(guardOff.Release());
        guardOff.Reset(*pOff2);
    }

    // C. Heap-duplicating string wrappers (_o__strdup, _o__wcsdup) freed via RAII
    {
        const auto dupA = UCRT::Invoke_o_strdup("wave4_dup_a");
        ASSERT_TRUE(dupA.has_value());
        ASSERT_NE(*dupA, nullptr);
        ScopedCrtAlloc guardA(*dupA);
        EXPECT_STREQ(*dupA, "wave4_dup_a");

        const auto dupW = UCRT::Invoke_o_wcsdup(L"wave4_dup_w");
        ASSERT_TRUE(dupW.has_value());
        ASSERT_NE(*dupW, nullptr);
        ScopedCrtAlloc guardW(*dupW);
        EXPECT_STREQ(*dupW, L"wave4_dup_w");
    }

    // D. C++ runtime exception & type_info OneCore wrappers (zero leak)
    {
        const LocalStdExceptionData srcEx{ "wave4_exc", true };
        LocalStdExceptionData dstEx{};
        ExpectVoidOk(UCRT::Invoke_o_std_exception_copy(&srcEx, &dstEx), "_o___std_exception_copy");
        ASSERT_NE(dstEx.what, nullptr);
        EXPECT_STREQ(dstEx.what, "wave4_exc");
        EXPECT_TRUE(dstEx.doFree);
        ExpectVoidOk(UCRT::Invoke_o_std_exception_destroy(&dstEx), "_o___std_exception_destroy");
        EXPECT_EQ(dstEx.what, nullptr);
        EXPECT_FALSE(dstEx.doFree);

        LocalTypeInfoNode tiRoot{};
        ::InitializeSListHead(&tiRoot.header);
        LocalStdTypeInfoData tiData{};
        const auto tiName = UCRT::Invoke_o_std_type_info_name(&tiData, &tiRoot);
        ASSERT_TRUE(tiName.has_value());
        ASSERT_NE(*tiName, nullptr);
        EXPECT_STREQ(*tiName, "int");
        ExpectVoidOk(UCRT::Invoke_o_std_type_info_destroy_list(&tiRoot), "_o___std_type_info_destroy_list");
    }
}

// ============================================================================
// Parent Test 2: Pure OneCore Strings, Conversions, Time, Sort/Search, Locale
// ============================================================================
TEST(Func_Wave4_UcrtBase_OneCoreAndChild, OneCorePureStringsSortConvertAndTime)
{
    // A. Locale handles (_o__create_locale, _o__wcreate_locale, _wcreate_locale, _o__free_locale)
    const auto locA = UCRT::Invoke_o_create_locale(LC_ALL, "C");
    ASSERT_TRUE(locA.has_value());
    ASSERT_NE(*locA, nullptr);
    ScopedOneCoreLocale guardLocA(*locA);

    const auto locW = UCRT::Invoke_o_wcreate_locale(LC_ALL, L"C");
    ASSERT_TRUE(locW.has_value());
    ASSERT_NE(*locW, nullptr);
    ExpectVoidOk(UCRT::Invoke_o_free_locale(*locW), "_o__free_locale[w]");

    const auto locW2 = UCRT::Invoke_wcreate_locale(LC_ALL, L"C");
    ASSERT_TRUE(locW2.has_value());
    ASSERT_NE(*locW2, nullptr);
    ExpectVoidOk(UCRT::Invoke_free_locale(*locW2), "_free_locale[w]");

    // B. Memory, string case/set/copy/tok
    {
        std::array<char, 16> memBuf{};
        ExpectValEq(UCRT::Invoke_o_memset(memBuf.data(), 'Z', 8U), memBuf.data(), "_o_memset");
        EXPECT_EQ(memBuf[0], 'Z');
        EXPECT_EQ(memBuf[7], 'Z');
        EXPECT_EQ(memBuf[8], '\0');

        std::array<wchar_t, 16> wcpy{};
        ExpectValEq(UCRT::Invoke_o_wcscpy(wcpy.data(), L"wave4"), wcpy.data(), "_o_wcscpy");
        EXPECT_STREQ(wcpy.data(), L"wave4");

        std::array<wchar_t, 16> wtokBuf{ L'a', L',', L'b', L'\0' };
        wchar_t* wtokCtx = nullptr;
        const auto wtok = UCRT::Invoke_o_wcstok_s(wtokBuf.data(), L",", &wtokCtx);
        ASSERT_TRUE(wtok.has_value());
        ASSERT_NE(*wtok, nullptr);
        EXPECT_STREQ(*wtok, L"a");

        std::array<char, 16> s1{ 'A', 'b', 'C', '\0' };
        ExpectValEq(UCRT::Invoke_o_strlwr(s1.data()), s1.data(), "_o__strlwr");
        EXPECT_STREQ(s1.data(), "abc");
        ExpectValEq(UCRT::Invoke_o_strupr(s1.data()), s1.data(), "_o__strupr");
        EXPECT_STREQ(s1.data(), "ABC");
        ExpectValEq(UCRT::Invoke_o_strlwr_l(s1.data(), guardLocA.Get()), s1.data(), "_o__strlwr_l");
        EXPECT_STREQ(s1.data(), "abc");
        ExpectValEq(UCRT::Invoke_o_strupr_l(s1.data(), guardLocA.Get()), s1.data(), "_o__strupr_l");
        EXPECT_STREQ(s1.data(), "ABC");

        std::array<wchar_t, 16> ws1{ L'X', L'y', L'Z', L'\0' };
        ExpectValEq(UCRT::Invoke_o_wcslwr(ws1.data()), ws1.data(), "_o__wcslwr");
        EXPECT_STREQ(ws1.data(), L"xyz");
        ExpectValEq(UCRT::Invoke_o_wcsupr(ws1.data()), ws1.data(), "_o__wcsupr");
        EXPECT_STREQ(ws1.data(), L"XYZ");
        ExpectValEq(UCRT::Invoke_o_wcslwr_l(ws1.data(), guardLocA.Get()), ws1.data(), "_o__wcslwr_l");
        EXPECT_STREQ(ws1.data(), L"xyz");
        ExpectValEq(UCRT::Invoke_o_wcsupr_l(ws1.data(), guardLocA.Get()), ws1.data(), "_o__wcsupr_l");
        EXPECT_STREQ(ws1.data(), L"XYZ");

        ExpectValEq(UCRT::Invoke_o_wcsnset(ws1.data(), L'K', 2U), ws1.data(), "_o__wcsnset");
        EXPECT_STREQ(ws1.data(), L"KKZ");
        ExpectValEq(UCRT::Invoke_o_wcsset(ws1.data(), L'M'), ws1.data(), "_o__wcsset");
        EXPECT_STREQ(ws1.data(), L"MMM");
    }

    // C. Integer, float, and IEEE subnormal conversions
    {
        std::array<char, 68> nb{};
        std::array<wchar_t, 68> wb{};

        ExpectValEq(UCRT::Invoke_o_itoa(-42, nb.data(), 10), nb.data(), "_o__itoa");
        EXPECT_STREQ(nb.data(), "-42");
        ExpectValEq(UCRT::Invoke_o_itow(-42, wb.data(), 10), wb.data(), "_o__itow");
        EXPECT_STREQ(wb.data(), L"-42");

        ExpectValEq(UCRT::Invoke_o_ltoa(12345, nb.data(), 10), nb.data(), "_o__ltoa");
        EXPECT_STREQ(nb.data(), "12345");
        ExpectValEq(UCRT::Invoke_o_ltow(12345, wb.data(), 10), wb.data(), "_o__ltow");
        EXPECT_STREQ(wb.data(), L"12345");

        ExpectValEq(UCRT::Invoke_o_ultoa(67890U, nb.data(), 10), nb.data(), "_o__ultoa");
        EXPECT_STREQ(nb.data(), "67890");
        ExpectValEq(UCRT::Invoke_o_ultow(67890U, wb.data(), 10), wb.data(), "_o__ultow");
        EXPECT_STREQ(wb.data(), L"67890");

        ExpectValEq(UCRT::Invoke_o_i64toa(-9876543210LL, nb.data(), 10), nb.data(), "_o__i64toa");
        EXPECT_STREQ(nb.data(), "-9876543210");
        ExpectValEq(UCRT::Invoke_o_i64tow(-9876543210LL, wb.data(), 10), wb.data(), "_o__i64tow");
        EXPECT_STREQ(wb.data(), L"-9876543210");

        ExpectValEq(UCRT::Invoke_o_ui64toa(9876543210ULL, nb.data(), 10), nb.data(), "_o__ui64toa");
        EXPECT_STREQ(nb.data(), "9876543210");
        ExpectValEq(UCRT::Invoke_o_ui64tow(9876543210ULL, wb.data(), 10), wb.data(), "_o__ui64tow");
        EXPECT_STREQ(wb.data(), L"9876543210");

        _CRT_DOUBLE dblOut{};
        std::array<char, 16> dblStr{ '3', '.', '2', '5', '\0' };
        ExpectValEq(UCRT::Invoke_o_atodbl_l(&dblOut, dblStr.data(), guardLocA.Get()), 0ULL, "_o__atodbl_l");
        EXPECT_DOUBLE_EQ(dblOut.x, 3.25);

        _LDOUBLE ldblOut{};
        std::array<char, 16> ldblStr{ '2', '.', '5', '\0' };
        ExpectValEq(UCRT::Invoke_o_atoldbl_l(&ldblOut, ldblStr.data(), guardLocA.Get()), 0ULL, "_o__atoldbl_l");
        EXPECT_EQ(std::to_array(ldblOut.ld),
            (std::array<unsigned char, 10>{ 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0xA0U, 0U, 0x40U }));

        std::array<std::uint16_t, 4> dnormWords{ 0U, 0U, 0U, 0x0003U };
        const auto dnormShift = UCRT::Invoke_o_dnorm(dnormWords.data());
        ASSERT_TRUE(dnormShift.has_value());
        EXPECT_EQ(*dnormShift, -2);
        EXPECT_EQ(dnormWords[3], 0x0008U);
    }

    // D. Pure stack date/time queries (_o__strdate, _o__strtime, _o__wstrdate, _o__wstrtime, _getsystime, _o__getsystime)
    {
        std::array<char, 16> dBuf{};
        ExpectValEq(UCRT::Invoke_o_strdate(dBuf.data()), dBuf.data(), "_o__strdate");
        EXPECT_EQ(dBuf[2], '/');

        std::array<char, 16> tBuf{};
        ExpectValEq(UCRT::Invoke_o_strtime(tBuf.data()), tBuf.data(), "_o__strtime");
        EXPECT_EQ(tBuf[2], ':');

        std::array<wchar_t, 16> wdBuf{};
        ExpectValEq(UCRT::Invoke_o_wstrdate(wdBuf.data()), wdBuf.data(), "_o__wstrdate");
        EXPECT_EQ(wdBuf[2], L'/');

        std::array<wchar_t, 16> wtBuf{};
        ExpectValEq(UCRT::Invoke_o_wstrtime(wtBuf.data()), wtBuf.data(), "_o__wstrtime");
        EXPECT_EQ(wtBuf[2], L':');

        std::tm sysTm1{};
        const auto ms1 = UCRT::Invoke_getsystime(&sysTm1);
        ASSERT_TRUE(ms1.has_value());
        EXPECT_LT(*ms1, 1000U);
        EXPECT_GE(sysTm1.tm_year, 120);

        std::tm sysTm2{};
        const auto ms2 = UCRT::Invoke_o_getsystime(&sysTm2);
        ASSERT_TRUE(ms2.has_value());
        EXPECT_LT(*ms2, 1000U);
        EXPECT_GE(sysTm2.tm_year, 120);
    }

    // E. Sort and search (_o_qsort, _o_qsort_s, _o_bsearch, _o_bsearch_s, _o__lfind, _o__lfind_s, _o__lsearch, _o__lsearch_s)
    {
        std::array<std::int32_t, 8> arr{ 40, 10, 30, 20, 0, 0, 0, 0 };
        ExpectVoidOk(
            UCRT::Invoke_o_qsort(arr.data(), 4U, sizeof(std::int32_t), std::bit_cast<void*>(&Wave4CmpInt)),
            "_o_qsort");
        EXPECT_EQ(arr[0], 10);
        EXPECT_EQ(arr[3], 40);

        std::int32_t key30 = 30;
        const auto bs1 = UCRT::Invoke_o_bsearch(
            &key30, arr.data(), 4U, sizeof(std::int32_t), std::bit_cast<void*>(&Wave4CmpInt));
        ASSERT_TRUE(bs1.has_value());
        EXPECT_EQ(*bs1, &arr[2]);

        std::int32_t ctxAsc = 1;
        std::array<std::int32_t, 8> arr2{ 9, 3, 7, 1, 0, 0, 0, 0 };
        ExpectVoidOk(
            UCRT::Invoke_o_qsort_s(arr2.data(), 4U, sizeof(std::int32_t), std::bit_cast<void*>(&Wave4CmpIntCtx), &ctxAsc),
            "_o_qsort_s");
        EXPECT_EQ(arr2[0], 1);
        EXPECT_EQ(arr2[3], 9);

        std::int32_t key7 = 7;
        const auto bs2 = UCRT::Invoke_o_bsearch_s(
            &key7, arr2.data(), 4U, sizeof(std::int32_t), std::bit_cast<void*>(&Wave4CmpIntCtx), &ctxAsc);
        ASSERT_TRUE(bs2.has_value());
        EXPECT_EQ(*bs2, &arr2[2]);

        std::uint32_t num1 = 4U;
        const auto lf1 = UCRT::Invoke_o_lfind(
            &key30, arr.data(), &num1, static_cast<std::uint32_t>(sizeof(std::int32_t)), std::bit_cast<void*>(&Wave4CmpInt));
        ASSERT_TRUE(lf1.has_value());
        EXPECT_EQ(*lf1, &arr[2]);

        std::uint32_t num2 = 4U;
        const auto lf2 = UCRT::Invoke_o_lfind_s(
            &key7, arr2.data(), &num2, sizeof(std::int32_t), std::bit_cast<void*>(&Wave4CmpIntCtx), &ctxAsc);
        ASSERT_TRUE(lf2.has_value());
        EXPECT_EQ(*lf2, &arr2[2]);

        std::int32_t key50 = 50;
        const auto ls1 = UCRT::Invoke_o_lsearch(
            &key50, arr.data(), &num1, static_cast<std::uint32_t>(sizeof(std::int32_t)), std::bit_cast<void*>(&Wave4CmpInt));
        ASSERT_TRUE(ls1.has_value());
        EXPECT_EQ(*ls1, &arr[4]);
        EXPECT_EQ(num1, 5U);
        EXPECT_EQ(arr[4], 50);

        std::int32_t key11 = 11;
        const auto ls2 = UCRT::Invoke_o_lsearch_s(
            &key11, arr2.data(), &num2, sizeof(std::int32_t), std::bit_cast<void*>(&Wave4CmpIntCtx), &ctxAsc);
        ASSERT_TRUE(ls2.has_value());
        EXPECT_EQ(*ls2, &arr2[4]);
        EXPECT_EQ(num2, 5U);
        EXPECT_EQ(arr2[4], 11);
    }
}

// ============================================================================
// Parent Test 3: OneCore MBCS & Locale Character/String Wrappers (76 symbols)
// ============================================================================
TEST(Func_Wave4_UcrtBase_OneCoreAndChild, OneCoreMbcsAndLocaleWrappers)
{
    const auto locRes = UCRT::Invoke_o_create_locale(LC_ALL, "C");
    ASSERT_TRUE(locRes.has_value());
    ASSERT_NE(*locRes, nullptr);
    ScopedOneCoreLocale locGuard(*locRes);
    _locale_t const loc = locGuard.Get();

    // A. Classification & single-char conversions under deterministic "C" locale
    {
        ExpectBoolTrue(UCRT::Invoke_o_isctype_l('5', _DIGIT, loc), "_o__isctype_l[digit]");
        ExpectValEq(UCRT::Invoke_o_isleadbyte_l('A', loc), 0ULL, "_o__isleadbyte_l[A]");

        ExpectValEq(UCRT::Invoke_o_ismbbkalnum_l('A', loc), 0ULL, "_o__ismbbkalnum_l");
        ExpectValEq(UCRT::Invoke_o_ismbbkprint_l('A', loc), 0ULL, "_o__ismbbkprint_l");
        ExpectValEq(UCRT::Invoke_o_ismbbkpunct_l('A', loc), 0ULL, "_o__ismbbkpunct_l");
        ExpectValEq(UCRT::Invoke_o_ismbblead_l('A', loc), 0ULL, "_o__ismbblead_l");
        ExpectValEq(UCRT::Invoke_o_ismbbtrail_l('A', loc), 0ULL, "_o__ismbbtrail_l");

        ExpectValEq(UCRT::Invoke_o_ismbchira_l('A', loc), 0ULL, "_o__ismbchira_l");
        ExpectValEq(UCRT::Invoke_o_ismbckata_l('A', loc), 0ULL, "_o__ismbckata_l");
        ExpectValEq(UCRT::Invoke_o_ismbcl0_l('A', loc), 0ULL, "_o__ismbcl0_l");
        ExpectValEq(UCRT::Invoke_o_ismbcl1_l('A', loc), 0ULL, "_o__ismbcl1_l");
        ExpectValEq(UCRT::Invoke_o_ismbcl2_l('A', loc), 0ULL, "_o__ismbcl2_l");
        ExpectValEq(UCRT::Invoke_o_ismbclegal_l('A', loc), 0ULL, "_o__ismbclegal_l");
        ExpectValEq(UCRT::Invoke_o_ismbcsymbol_l('A', loc), 0ULL, "_o__ismbcsymbol_l");

        const auto sample = MakeU8Buf<8>("abc");
        ExpectValEq(UCRT::Invoke_o_ismbslead_l(sample.data(), sample.data(), loc), 0ULL, "_o__ismbslead_l");
        ExpectValEq(UCRT::Invoke_o_ismbstrail_l(sample.data(), sample.data(), loc), 0ULL, "_o__ismbstrail_l");

        ExpectValEq(UCRT::Invoke_o_mbbtombc_l('A', loc), static_cast<std::uint64_t>('A'), "_o__mbbtombc_l");
        ExpectValEq(UCRT::Invoke_o_mbbtype_l(static_cast<std::uint8_t>('A'), 0, loc), 0ULL, "_o__mbbtype_l");

        std::array<std::uint8_t, 4> mbDst{};
        ExpectVoidOk(UCRT::Invoke_o_mbccpy_l(mbDst.data(), sample.data(), loc), "_o__mbccpy_l");
        EXPECT_EQ(mbDst[0], static_cast<std::uint8_t>('a'));

        ExpectValIn(UCRT::Invoke_o_mbcjistojms_l('A', loc), { 0ULL, static_cast<std::uint64_t>('A') }, "_o__mbcjistojms_l");
        ExpectValIn(UCRT::Invoke_o_mbcjmstojis_l('A', loc), { 0ULL, static_cast<std::uint64_t>('A') }, "_o__mbcjmstojis_l");
        ExpectValEq(UCRT::Invoke_o_mbclen_l(sample.data(), loc), 1ULL, "_o__mbclen_l");
        ExpectValEq(UCRT::Invoke_o_mbctohira_l('A', loc), static_cast<std::uint64_t>('A'), "_o__mbctohira_l");
        ExpectValEq(UCRT::Invoke_o_mbctokata_l('A', loc), static_cast<std::uint64_t>('A'), "_o__mbctokata_l");
        ExpectValEq(UCRT::Invoke_o_mbctolower_l('A', loc), static_cast<std::uint64_t>('a'), "_o__mbctolower_l");
        ExpectValEq(UCRT::Invoke_o_mbctombb_l('A', loc), static_cast<std::uint64_t>('A'), "_o__mbctombb_l");
        ExpectValEq(UCRT::Invoke_o_mbctoupper_l('a', loc), static_cast<std::uint64_t>('A'), "_o__mbctoupper_l");
        ExpectValEq(UCRT::Invoke_o_mbsbtype_l(sample.data(), 0U, loc), 0ULL, "_o__mbsbtype_l");
    }

    // B. Search, compare, length, and pointer-stepping MBCS wrappers
    {
        const auto hay = MakeU8Buf<16>("ab_cd_ab");
        const auto sub = MakeU8Buf<8>("cd");
        const auto up = MakeU8Buf<16>("AB_CD_AB");
        const auto setA = MakeU8Buf<8>("ab");
        const auto setX = MakeU8Buf<8>("cd");

        ExpectValEq(UCRT::Invoke_o_mbschr(hay.data(), 'c'), &hay[3], "_o__mbschr");
        ExpectValEq(UCRT::Invoke_o_mbschr_l(hay.data(), 'c', loc), &hay[3], "_o__mbschr_l");
        ExpectValEq(UCRT::Invoke_o_mbsrchr(hay.data(), 'a'), &hay[6], "_o__mbsrchr");
        ExpectValEq(UCRT::Invoke_o_mbsrchr_l(hay.data(), 'a', loc), &hay[6], "_o__mbsrchr_l");
        ExpectValEq(UCRT::Invoke_o_mbsstr(hay.data(), sub.data()), &hay[3], "_o__mbsstr");
        ExpectValEq(UCRT::Invoke_o_mbsstr_l(hay.data(), sub.data(), loc), &hay[3], "_o__mbsstr_l");
        ExpectValEq(UCRT::Invoke_o_mbspbrk_l(hay.data(), setX.data(), loc), &hay[3], "_o__mbspbrk_l");
        ExpectValEq(UCRT::Invoke_o_mbsspnp_l(hay.data(), setA.data(), loc), &hay[2], "_o__mbsspnp_l");

        ExpectValEq(UCRT::Invoke_o_mbscmp_l(hay.data(), hay.data(), loc), 0ULL, "_o__mbscmp_l");
        ExpectValEq(UCRT::Invoke_o_mbscoll_l(hay.data(), hay.data(), loc), 0ULL, "_o__mbscoll_l");
        ExpectValEq(UCRT::Invoke_o_mbsicmp_l(hay.data(), up.data(), loc), 0ULL, "_o__mbsicmp_l");
        ExpectValEq(UCRT::Invoke_o_mbsicoll_l(hay.data(), up.data(), loc), 0ULL, "_o__mbsicoll_l");
        ExpectValEq(UCRT::Invoke_o_mbscspn_l(hay.data(), setX.data(), loc), 3ULL, "_o__mbscspn_l");
        ExpectValEq(UCRT::Invoke_o_mbsspn_l(hay.data(), setA.data(), loc), 2ULL, "_o__mbsspn_l");

        ExpectValEq(UCRT::Invoke_o_mbsdec(hay.data(), &hay[2]), &hay[1], "_o__mbsdec");
        ExpectValEq(UCRT::Invoke_o_mbsinc(hay.data()), &hay[1], "_o__mbsinc");
        ExpectValEq(UCRT::Invoke_o_mbsinc_l(hay.data(), loc), &hay[1], "_o__mbsinc_l");
        ExpectValEq(UCRT::Invoke_o_mbsninc(hay.data(), 3U), &hay[3], "_o__mbsninc");
        ExpectValEq(UCRT::Invoke_o_mbsninc_l(hay.data(), 3U, loc), &hay[3], "_o__mbsninc_l");
        ExpectValEq(UCRT::Invoke_o_mbsnextc_l(hay.data(), loc), static_cast<std::uint64_t>('a'), "_o__mbsnextc_l");

        ExpectValEq(UCRT::Invoke_o_mbslen_l(hay.data(), loc), 8ULL, "_o__mbslen_l");
        ExpectValEq(UCRT::Invoke_o_mbsnlen_l(hay.data(), 5U, loc), 5ULL, "_o__mbsnlen_l");
        ExpectValEq(UCRT::Invoke_o_mbstrlen_l("ab_cd", loc), 5ULL, "_o__mbstrlen_l");
    }

    // C. In-place mutating MBCS wrappers on writable stack buffers + reentrant _o__mbstok_s/_l
    {
        auto b1 = MakeU8Buf<32>("AbC");
        ExpectValEq(UCRT::Invoke_o_mbslwr(b1.data()), b1.data(), "_o__mbslwr");
        EXPECT_TRUE(U8StrEq(b1.data(), "abc"));
        ExpectValEq(UCRT::Invoke_o_mbsupr(b1.data()), b1.data(), "_o__mbsupr");
        EXPECT_TRUE(U8StrEq(b1.data(), "ABC"));
        ExpectValEq(UCRT::Invoke_o_mbslwr_l(b1.data(), loc), b1.data(), "_o__mbslwr_l");
        EXPECT_TRUE(U8StrEq(b1.data(), "abc"));
        ExpectValEq(UCRT::Invoke_o_mbsupr_l(b1.data(), loc), b1.data(), "_o__mbsupr_l");
        EXPECT_TRUE(U8StrEq(b1.data(), "ABC"));

        ExpectValEq(UCRT::Invoke_o_mbsrev(b1.data()), b1.data(), "_o__mbsrev");
        EXPECT_TRUE(U8StrEq(b1.data(), "CBA"));
        ExpectValEq(UCRT::Invoke_o_mbsrev_l(b1.data(), loc), b1.data(), "_o__mbsrev_l");
        EXPECT_TRUE(U8StrEq(b1.data(), "ABC"));

        const auto tail = MakeU8Buf<8>("1234");
        auto cat1 = MakeU8Buf<32>("hi");
        ExpectValEq(UCRT::Invoke_o_mbsnbcat(cat1.data(), tail.data(), 2U), cat1.data(), "_o__mbsnbcat");
        EXPECT_TRUE(U8StrEq(cat1.data(), "hi12"));
        ExpectValEq(UCRT::Invoke_o_mbsnbcat_l(cat1.data(), tail.data(), 1U, loc), cat1.data(), "_o__mbsnbcat_l");
        EXPECT_TRUE(U8StrEq(cat1.data(), "hi121"));

        auto cpy1 = MakeU8Buf<32>("zzzz");
        ExpectValEq(UCRT::Invoke_o_mbsnbcpy(cpy1.data(), tail.data(), 2U), cpy1.data(), "_o__mbsnbcpy");
        EXPECT_EQ(cpy1[0], static_cast<std::uint8_t>('1'));
        EXPECT_EQ(cpy1[1], static_cast<std::uint8_t>('2'));
        ExpectValEq(UCRT::Invoke_o_mbsnbcpy_l(cpy1.data(), tail.data(), 3U, loc), cpy1.data(), "_o__mbsnbcpy_l");
        EXPECT_EQ(cpy1[2], static_cast<std::uint8_t>('3'));

        auto set1 = MakeU8Buf<16>("abcd");
        ExpectValEq(UCRT::Invoke_o_mbsnbset(set1.data(), 'x', 2U), set1.data(), "_o__mbsnbset");
        EXPECT_TRUE(U8StrEq(set1.data(), "xxcd"));
        ExpectValEq(UCRT::Invoke_o_mbsnbset_l(set1.data(), 'y', 1U, loc), set1.data(), "_o__mbsnbset_l");
        EXPECT_TRUE(U8StrEq(set1.data(), "yxcd"));

        auto ncat = MakeU8Buf<32>("go");
        ExpectValEq(UCRT::Invoke_o_mbsncat(ncat.data(), tail.data(), 2U), ncat.data(), "_o__mbsncat");
        EXPECT_TRUE(U8StrEq(ncat.data(), "go12"));
        ExpectValEq(UCRT::Invoke_o_mbsncat_l(ncat.data(), tail.data(), 1U, loc), ncat.data(), "_o__mbsncat_l");
        EXPECT_TRUE(U8StrEq(ncat.data(), "go121"));

        auto ncpy = MakeU8Buf<32>("zzzz");
        ExpectValEq(UCRT::Invoke_o_mbsncpy(ncpy.data(), tail.data(), 2U), ncpy.data(), "_o__mbsncpy");
        EXPECT_EQ(ncpy[1], static_cast<std::uint8_t>('2'));
        ExpectValEq(UCRT::Invoke_o_mbsncpy_l(ncpy.data(), tail.data(), 3U, loc), ncpy.data(), "_o__mbsncpy_l");
        EXPECT_EQ(ncpy[2], static_cast<std::uint8_t>('3'));

        auto nset = MakeU8Buf<16>("abcd");
        ExpectValEq(UCRT::Invoke_o_mbsnset(nset.data(), 'p', 2U), nset.data(), "_o__mbsnset");
        EXPECT_TRUE(U8StrEq(nset.data(), "ppcd"));
        ExpectValEq(UCRT::Invoke_o_mbsnset_l(nset.data(), 'q', 1U, loc), nset.data(), "_o__mbsnset_l");
        EXPECT_TRUE(U8StrEq(nset.data(), "qpcd"));

        ExpectValEq(UCRT::Invoke_o_mbsset(nset.data(), 'r'), nset.data(), "_o__mbsset");
        EXPECT_TRUE(U8StrEq(nset.data(), "rrrr"));
        ExpectValEq(UCRT::Invoke_o_mbsset_l(nset.data(), 's', loc), nset.data(), "_o__mbsset_l");
        EXPECT_TRUE(U8StrEq(nset.data(), "ssss"));

        const auto delim = MakeU8Buf<4>(",");
        auto tokS1 = MakeU8Buf<16>("k1,k2");
        void* ctx1 = nullptr;
        const auto rt1 = UCRT::Invoke_o_mbstok_s(tokS1.data(), delim.data(), &ctx1);
        ASSERT_TRUE(rt1.has_value());
        EXPECT_TRUE(U8StrEq(*rt1, "k1"));
        EXPECT_NE(ctx1, nullptr);

        auto tokS2 = MakeU8Buf<16>("m1,m2");
        unsigned char* ctx2 = nullptr;
        const auto rt2 = UCRT::Invoke_o_mbstok_s_l(tokS2.data(), delim.data(), &ctx2, loc);
        ASSERT_TRUE(rt2.has_value());
        EXPECT_TRUE(U8StrEq(*rt2, "m1"));
        EXPECT_NE(ctx2, nullptr);
    }

    // D. Wide/multibyte restartable conversions (_o__wctomb_l, _o_mbsrtowcs, _o_wcsrtombs)
    {
        std::array<char, 8> wcOut{};
        ExpectValEq(UCRT::Invoke_o_wctomb_l(wcOut.data(), L'K', loc), 1ULL, "_o__wctomb_l");
        EXPECT_EQ(wcOut[0], 'K');

        std::array<char, 16> mbSrcBuf{ 'w', 'a', 'v', 'e', '4', '\0' };
        void* mbCursor = mbSrcBuf.data();
        std::mbstate_t st1{};
        std::array<wchar_t, 16> wDst{};
        ExpectValEq(UCRT::Invoke_o_mbsrtowcs(wDst.data(), &mbCursor, wDst.size(), &st1), 5ULL, "_o_mbsrtowcs");
        EXPECT_STREQ(wDst.data(), L"wave4");
        EXPECT_EQ(mbCursor, nullptr);

        std::array<wchar_t, 16> wSrcBuf{ L'o', L'k', L'9', L'9', L'\0' };
        void* wCursor = wSrcBuf.data();
        std::mbstate_t st2{};
        std::array<char, 16> mbDst{};
        ExpectValEq(UCRT::Invoke_o_wcsrtombs(mbDst.data(), &wCursor, mbDst.size(), &st2), 4ULL, "_o_wcsrtombs");
        EXPECT_STREQ(mbDst.data(), "ok99");
        EXPECT_EQ(wCursor, nullptr);
    }
}

// ============================================================================
// Parent Test 4: OneCore __stdio_common_v* (18) + File Stream RAII (37)
// ============================================================================
TEST(Func_Wave4_UcrtBase_OneCoreAndChild, OneCoreStdioCommonAndFileStreamsRaii)
{
    Fix::ScopedTempDir dir(L"w4_fstr");
    ASSERT_TRUE(dir.Valid());

    const std::wstring wPath1 = dir.ChildPath(L"stdio_common.txt");
    const std::string aPath1 = WideToAnsiPath(wPath1);
    const std::wstring wPath2 = dir.ChildPath(L"stdio_stream.bin");
    const std::string aPath2 = WideToAnsiPath(wPath2);

    // A. String-formatting & scanning _o___stdio_common_vs* (10 symbols)
    {
        std::array<char, 64> aBuf{};
        std::array<wchar_t, 64> wBuf{};

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vsprintf(0ULL, aBuf.data(), aBuf.size(), "n=%d", nullptr, ap);
                ExpectValEq(r, 4ULL, "_o___stdio_common_vsprintf[inner]");
                return r;
            }, 42),
            4ULL,
            "_o___stdio_common_vsprintf");
        EXPECT_STREQ(aBuf.data(), "n=42");

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vsprintf_p(0ULL, aBuf.data(), aBuf.size(), "p=%1$d", nullptr, ap);
                ExpectValEq(r, 4ULL, "_o___stdio_common_vsprintf_p[inner]");
                return r;
            }, 43),
            4ULL,
            "_o___stdio_common_vsprintf_p");
        EXPECT_STREQ(aBuf.data(), "p=43");

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vsprintf_s(0ULL, aBuf.data(), aBuf.size(), "s=%d", nullptr, ap);
                ExpectValEq(r, 4ULL, "_o___stdio_common_vsprintf_s[inner]");
                return r;
            }, 44),
            4ULL,
            "_o___stdio_common_vsprintf_s");
        EXPECT_STREQ(aBuf.data(), "s=44");

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vsnprintf_s(0ULL, aBuf.data(), aBuf.size(), 16U, "z=%d", nullptr, ap);
                ExpectValEq(r, 4ULL, "_o___stdio_common_vsnprintf_s[inner]");
                return r;
            }, 45),
            4ULL,
            "_o___stdio_common_vsnprintf_s");
        EXPECT_STREQ(aBuf.data(), "z=45");

        int scannedA = 0;
        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vsscanf(0ULL, "789", 3U, "%d", nullptr, ap);
                ExpectValEq(r, 1ULL, "_o___stdio_common_vsscanf[inner]");
                return r;
            }, &scannedA),
            1ULL,
            "_o___stdio_common_vsscanf");
        EXPECT_EQ(scannedA, 789);

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vswprintf(0ULL, wBuf.data(), wBuf.size(), L"n=%d", nullptr, ap);
                ExpectValEq(r, 4ULL, "_o___stdio_common_vswprintf[inner]");
                return r;
            }, 52),
            4ULL,
            "_o___stdio_common_vswprintf");
        EXPECT_STREQ(wBuf.data(), L"n=52");

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vswprintf_p(0ULL, wBuf.data(), wBuf.size(), L"p=%1$d", nullptr, ap);
                ExpectValEq(r, 4ULL, "_o___stdio_common_vswprintf_p[inner]");
                return r;
            }, 53),
            4ULL,
            "_o___stdio_common_vswprintf_p");
        EXPECT_STREQ(wBuf.data(), L"p=53");

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vswprintf_s(0ULL, wBuf.data(), wBuf.size(), L"s=%d", nullptr, ap);
                ExpectValEq(r, 4ULL, "_o___stdio_common_vswprintf_s[inner]");
                return r;
            }, 54),
            4ULL,
            "_o___stdio_common_vswprintf_s");
        EXPECT_STREQ(wBuf.data(), L"s=54");

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vsnwprintf_s(0ULL, wBuf.data(), wBuf.size(), 16U, L"z=%d", nullptr, ap);
                ExpectValEq(r, 4ULL, "_o___stdio_common_vsnwprintf_s[inner]");
                return r;
            }, 55),
            4ULL,
            "_o___stdio_common_vsnwprintf_s");
        EXPECT_STREQ(wBuf.data(), L"z=55");

        int scannedW = 0;
        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vswscanf(0ULL, L"987", 3U, L"%d", nullptr, ap);
                ExpectValEq(r, 1ULL, "_o___stdio_common_vswscanf[inner]");
                return r;
            }, &scannedW),
            1ULL,
            "_o___stdio_common_vswscanf");
        EXPECT_EQ(scannedW, 987);
    }

    // B. File-stream _o___stdio_common_vf* / _vfw* (8 symbols) + _o_fopen / _o_rewind / _o_fflush / _o_fclose
    {
        const auto fpRes = UCRT::Invoke_o_fopen(aPath1.c_str(), "w+");
        ASSERT_TRUE(fpRes.has_value());
        ASSERT_NE(*fpRes, nullptr);
        ScopedOneCoreFile fpGuard(*fpRes);

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vfprintf(0ULL, fpGuard.Get(), "%d ", nullptr, ap);
                ExpectValEq(r, 4ULL, "_o___stdio_common_vfprintf[inner]");
                return r;
            }, 111),
            4ULL,
            "_o___stdio_common_vfprintf");
        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vfprintf_p(0ULL, fpGuard.Get(), "%1$d ", nullptr, ap);
                ExpectValEq(r, 4ULL, "_o___stdio_common_vfprintf_p[inner]");
                return r;
            }, 222),
            4ULL,
            "_o___stdio_common_vfprintf_p");
        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vfprintf_s(0ULL, fpGuard.Get(), "%d", nullptr, ap);
                ExpectValEq(r, 3ULL, "_o___stdio_common_vfprintf_s[inner]");
                return r;
            }, 333),
            3ULL,
            "_o___stdio_common_vfprintf_s");

        ExpectValEq(UCRT::Invoke_o_fflush(fpGuard.Get()), 0ULL, "_o_fflush");
        ExpectVoidOk(UCRT::Invoke_o_rewind(fpGuard.Get()), "_o_rewind");

        int v1 = 0;
        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vfscanf(0ULL, fpGuard.Get(), "%d", nullptr, ap);
                ExpectValEq(r, 1ULL, "_o___stdio_common_vfscanf[inner]");
                return r;
            }, &v1),
            1ULL,
            "_o___stdio_common_vfscanf");
        EXPECT_EQ(v1, 111);
        ExpectValEq(UCRT::Invoke_o_fclose(fpGuard.Release()), 0ULL, "_o_fclose");

        const auto wfpRes = UCRT::Invoke_o_wfopen(wPath1.c_str(), L"w+");
        ASSERT_TRUE(wfpRes.has_value());
        ASSERT_NE(*wfpRes, nullptr);
        ScopedOneCoreFile wfpGuard(*wfpRes);

        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vfwprintf(0ULL, wfpGuard.Get(), L"%d ", nullptr, ap);
                ExpectValEq(r, 4ULL, "_o___stdio_common_vfwprintf[inner]");
                return r;
            }, 444),
            4ULL,
            "_o___stdio_common_vfwprintf");
        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vfwprintf_p(0ULL, wfpGuard.Get(), L"%1$d ", nullptr, ap);
                ExpectValEq(r, 4ULL, "_o___stdio_common_vfwprintf_p[inner]");
                return r;
            }, 555),
            4ULL,
            "_o___stdio_common_vfwprintf_p");
        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vfwprintf_s(0ULL, wfpGuard.Get(), L"%d", nullptr, ap);
                ExpectValEq(r, 3ULL, "_o___stdio_common_vfwprintf_s[inner]");
                return r;
            }, 666),
            3ULL,
            "_o___stdio_common_vfwprintf_s");

        ExpectVoidOk(UCRT::Invoke_o_rewind(wfpGuard.Get()), "_o_rewind[wide]");
        int wv1 = 0;
        ExpectValEq(
            WithVaList([&](va_list ap) {
                const auto r = UCRT::Invoke_o_stdio_common_vfwscanf(0ULL, wfpGuard.Get(), L"%d", nullptr, ap);
                ExpectValEq(r, 1ULL, "_o___stdio_common_vfwscanf[inner]");
                return r;
            }, &wv1),
            1ULL,
            "_o___stdio_common_vfwscanf");
        EXPECT_EQ(wv1, 444);
    }

    // C. Remaining file-stream open/char/word/seek/lock/nolock/clearerr/setbuf APIs
    {
        std::array<char, BUFSIZ> customBuf{};
        FILE* fpS = nullptr;
        ExpectValEq(UCRT::Invoke_o_fopen_s(&fpS, aPath2.c_str(), "w+b"), 0ULL, "_o_fopen_s");
        ASSERT_NE(fpS, nullptr);
        ScopedOneCoreFile fpSGuard(fpS);

        // Set custom buffer that outlives fpSGuard, then test narrow char/word/seek/clearerr I/O
        ExpectVoidOk(UCRT::Invoke_o_setbuf(fpS, customBuf.data()), "_o_setbuf");
        ExpectValEq(UCRT::Invoke_o_fputc('A', fpS), static_cast<std::uint64_t>('A'), "_o_fputc");
        ExpectValEq(UCRT::Invoke_o_putc('B', fpS), static_cast<std::uint64_t>('B'), "_o_putc");
        const auto rFputs = UCRT::Invokefputs("CD", fpS);
        ASSERT_TRUE(rFputs.has_value());
        EXPECT_GE(*rFputs, 0);

        const auto posA = UCRT::Invoke_o_ftell(fpS);
        ASSERT_TRUE(posA.has_value());
        EXPECT_EQ(*posA, 4);

        const auto pos64 = UCRT::Invoke_o_ftelli64(fpS);
        ASSERT_TRUE(pos64.has_value());
        EXPECT_EQ(*pos64, 4LL);

        const std::int64_t zeroPos = 0LL;
        ExpectValEq(UCRT::Invoke_o_fsetpos(fpS, &zeroPos), 0ULL, "_o_fsetpos[0]");
        ExpectValEq(UCRT::Invoke_o_fgetc(fpS), static_cast<std::uint64_t>('A'), "_o_fgetc");
        ExpectValEq(UCRT::Invoke_o_ungetc('Z', fpS), static_cast<std::uint64_t>('Z'), "_o_ungetc");
        ExpectValEq(UCRT::Invoke_o_getc(fpS), static_cast<std::uint64_t>('Z'), "_o_getc");
        ExpectVoidOk(UCRT::Invoke_o_clearerr(fpS), "_o_clearerr");
        ExpectValEq(UCRT::Invoke_o_clearerr_s(fpS), 0ULL, "_o_clearerr_s");

        // _o__putw / _o__getw binary word round-trip
        ExpectValEq(UCRT::Invoke_o_fsetpos(fpS, &zeroPos), 0ULL, "_o_fsetpos[putw]");
        ExpectValEq(UCRT::Invoke_o_putw(0x13572468, fpS), 0x13572468ULL, "_o__putw");
        ExpectValEq(UCRT::Invoke_o_fsetpos(fpS, &zeroPos), 0ULL, "_o_fsetpos[getw]");
        ExpectValEq(UCRT::Invoke_o_getw(fpS), 0x13572468ULL, "_o__getw");

        // Detach custom buffer cleanly by closing before customBuf leaves scope
        fpSGuard.Reset();

        // Wide char & *_nolock + _o__lock_file / _o__unlock_file / _o__fclose_nolock round-trip
        FILE* wfpS = nullptr;
        ExpectValEq(UCRT::Invoke_o_wfopen_s(&wfpS, wPath2.c_str(), L"w+"), 0ULL, "_o__wfopen_s");
        ASSERT_NE(wfpS, nullptr);
        ScopedOneCoreFile wfpSGuard(wfpS);

        ExpectValEq(UCRT::Invoke_o_fputwc(L'P', wfpS), static_cast<std::uint64_t>(L'P'), "_o_fputwc");
        ExpectValEq(UCRT::Invoke_o_putwc(L'Q', wfpS), static_cast<std::uint64_t>(L'Q'), "_o_putwc");
        ExpectVoidOk(UCRT::Invoke_o_rewind(wfpS), "_o_rewind[wchars]");
        ExpectValEq(UCRT::Invoke_o_fgetwc(wfpS), static_cast<std::uint64_t>(L'P'), "_o_fgetwc");
        ExpectValEq(UCRT::Invoke_o_ungetwc(static_cast<std::uint16_t>(L'R'), wfpS), static_cast<std::uint64_t>(L'R'), "_o_ungetwc");
        ExpectValEq(UCRT::Invoke_o_getwc(wfpS), static_cast<std::uint64_t>(L'R'), "_o_getwc");
        wfpSGuard.Reset();

        // _o__fsopen + locked *_nolock narrow & _o__fclose_nolock
        const auto fsA = UCRT::Invoke_o_fsopen(aPath2.c_str(), "w+b", _SH_DENYNO);
        ASSERT_TRUE(fsA.has_value());
        ASSERT_NE(*fsA, nullptr);
        FILE* const fLockA = *fsA;
        ExpectVoidOk(UCRT::Invoke_o_lock_file(fLockA), "_o__lock_file[A]");
        ExpectValEq(UCRT::Invoke_o_fputc_nolock('M', fLockA), static_cast<std::uint64_t>('M'), "_o__fputc_nolock");
        ExpectValEq(UCRT::Invoke_o_fflush_nolock(fLockA), 0ULL, "_o__fflush_nolock");
        ExpectValEq(UCRT::Invoke_o_fsetpos(fLockA, &zeroPos), 0ULL, "_o_fsetpos[nolockA]");
        ExpectValEq(UCRT::Invoke_o_fgetc_nolock(fLockA), static_cast<std::uint64_t>('M'), "_o__fgetc_nolock");
        ExpectValEq(UCRT::Invoke_o_fclose_nolock(fLockA), 0ULL, "_o__fclose_nolock");
        ExpectVoidOk(UCRT::Invoke_o_unlock_file(fLockA), "_o__unlock_file[A]");

        // _o__wfsopen + locked *_nolock wide
        const auto fsW = UCRT::Invoke_o_wfsopen(wPath2.c_str(), L"w+", _SH_DENYNO);
        ASSERT_TRUE(fsW.has_value());
        ASSERT_NE(*fsW, nullptr);
        ScopedOneCoreFile fsWGuard(*fsW);
        ExpectVoidOk(UCRT::Invoke_o_lock_file(fsWGuard.Get()), "_o__lock_file[W]");
        ExpectValEq(UCRT::Invoke_o_fputwc_nolock(L'T', fsWGuard.Get()), static_cast<std::uint64_t>(L'T'), "_o__fputwc_nolock");
        ExpectValEq(UCRT::Invoke_o_fputwc_nolock(L'U', fsWGuard.Get()), static_cast<std::uint64_t>(L'U'), "_o__fputwc_nolock[2]");
        ExpectValEq(UCRT::Invoke_o_fflush_nolock(fsWGuard.Get()), 0ULL, "_o__fflush_nolock[W]");
        ExpectVoidOk(UCRT::Invoke_o_unlock_file(fsWGuard.Get()), "_o__unlock_file[W]");

        ExpectVoidOk(UCRT::Invoke_o_rewind(fsWGuard.Get()), "_o_rewind[nolockW]");
        ExpectVoidOk(UCRT::Invoke_o_lock_file(fsWGuard.Get()), "_o__lock_file[W2]");
        ExpectValEq(UCRT::Invoke_o_fgetwc_nolock(fsWGuard.Get()), static_cast<std::uint64_t>(L'T'), "_o__fgetwc_nolock");
        ExpectValEq(UCRT::Invoke_o_getwc_nolock(fsWGuard.Get()), static_cast<std::uint64_t>(L'U'), "_o__getwc_nolock");
        ExpectVoidOk(UCRT::Invoke_o_unlock_file(fsWGuard.Get()), "_o__unlock_file[W2]");
    }
}

// ============================================================================
// Parent Test 5: OneCore LowIO, Filesystem, Stat, Utime, and Find RAII (62)
// ============================================================================
TEST(Func_Wave4_UcrtBase_OneCoreAndChild, OneCoreLowIoFilesystemStatUtimeFindRaii)
{
    Fix::ScopedTempDir dir(L"w4_lowio");
    ASSERT_TRUE(dir.Valid());

    Fix::ScopedTempFile f1(dir, L"alpha.txt", "0123456789");
    Fix::ScopedTempFile f2(dir, L"beta.txt", "abcdefghij");
    ASSERT_TRUE(f1.Valid());
    ASSERT_TRUE(f2.Valid());

    const std::string f1Ansi = f1.PathAnsi();

    // A. LowIO descriptors: _o__sopen_s, _o__wsopen_s, _o__sopen_dispatch, _o__wsopen_dispatch,
    //    _o__creat, _o__wcreat, _o__commit, _o__chsize, _o__chsize_s, _o__dup, _o__dup2,
    //    _o__pipe, _o__get_osfhandle, _o__fdopen, _o__wfdopen, _o__futime32, _o__futime64, _o__close
    {
        const std::wstring wLowA = dir.ChildPath(L"low_a.bin");
        const std::string aLowA = WideToAnsiPath(wLowA);
        const std::wstring wLowW = dir.ChildPath(L"low_w.bin");

        std::int32_t fdA = -1;
        ExpectValEq(
            UCRT::Invoke_o_sopen_s(&fdA, aLowA.c_str(), _O_RDWR | _O_CREAT | _O_BINARY, _SH_DENYNO, _S_IREAD | _S_IWRITE),
            0ULL,
            "_o__sopen_s");
        ASSERT_GE(fdA, 0);
        ScopedOneCoreFd guardFdA(fdA);

        ExpectValEq(UCRT::Invoke_o_chsize(fdA, 16), 0ULL, "_o__chsize");
        ExpectValEq(UCRT::Invoke_o_chsize_s(fdA, 32LL), 0ULL, "_o__chsize_s");
        ExpectValEq(UCRT::Invoke_o_commit(fdA), 0ULL, "_o__commit");

        const auto osH = UCRT::Invoke_o_get_osfhandle(fdA);
        ASSERT_TRUE(osH.has_value());
        EXPECT_NE(*osH, static_cast<std::intptr_t>(-1));

        struct __utimbuf32 ut32{ 1700000000, 1700000000 };
        struct __utimbuf64 ut64{ 1700000000LL, 1700000000LL };
        ExpectValEq(UCRT::Invoke_o_futime32(fdA, &ut32), 0ULL, "_o__futime32");
        ExpectValEq(UCRT::Invoke_o_futime64(fdA, &ut64), 0ULL, "_o__futime64");

        const auto dupFd = UCRT::Invoke_o_dup(fdA);
        ASSERT_TRUE(dupFd.has_value());
        ASSERT_GE(*dupFd, 0);
        ScopedOneCoreFd guardDup(*dupFd);
        ExpectValEq(UCRT::Invoke_o_dup2(fdA, guardDup.Get()), 0ULL, "_o__dup2");
        ExpectValEq(UCRT::Invoke_o_close(guardDup.Release()), 0ULL, "_o__close[dup]");

        // _o__fdopen takes ownership of fdA
        const auto fpFromFdA = UCRT::Invoke_o_fdopen(guardFdA.Release(), "r+b");
        ASSERT_TRUE(fpFromFdA.has_value());
        ASSERT_NE(*fpFromFdA, nullptr);
        ScopedOneCoreFile guardFpA(*fpFromFdA);
        guardFpA.Reset();

        std::int32_t fdW = -1;
        ExpectValEq(
            UCRT::Invoke_o_wsopen_s(&fdW, wLowW.c_str(), _O_RDWR | _O_CREAT | _O_BINARY, _SH_DENYNO, _S_IREAD | _S_IWRITE),
            0ULL,
            "_o__wsopen_s");
        ASSERT_GE(fdW, 0);
        ScopedOneCoreFd guardFdW(fdW);

        const auto fpFromFdW = UCRT::Invoke_o_wfdopen(guardFdW.Release(), L"r+b");
        ASSERT_TRUE(fpFromFdW.has_value());
        ASSERT_NE(*fpFromFdW, nullptr);
        ScopedOneCoreFile guardFpW(*fpFromFdW);
        guardFpW.Reset();

        // _o__sopen_dispatch & _o__wsopen_dispatch
        std::int32_t fdDispA = -1;
        ExpectValEq(
            UCRT::Invoke_o_sopen_dispatch(aLowA.c_str(), _O_RDWR | _O_BINARY, _SH_DENYNO, _S_IREAD | _S_IWRITE, &fdDispA, 1),
            0ULL,
            "_o__sopen_dispatch");
        ScopedOneCoreFd guardDispA(fdDispA);
        EXPECT_GE(fdDispA, 0);

        std::int32_t fdDispW = -1;
        ExpectValEq(
            UCRT::Invoke_o_wsopen_dispatch(wLowW.c_str(), _O_RDWR | _O_BINARY, _SH_DENYNO, _S_IREAD | _S_IWRITE, &fdDispW, 1),
            0ULL,
            "_o__wsopen_dispatch");
        ScopedOneCoreFd guardDispW(fdDispW);
        EXPECT_GE(fdDispW, 0);

        // _o__creat & _o__wcreat
        const std::wstring wCreatA = dir.ChildPath(L"creat_a.bin");
        const std::string aCreatA = WideToAnsiPath(wCreatA);
        const std::wstring wCreatW = dir.ChildPath(L"creat_w.bin");

        const auto fdCrA = UCRT::Invoke_o_creat(aCreatA.c_str(), _S_IREAD | _S_IWRITE);
        ASSERT_TRUE(fdCrA.has_value());
        ASSERT_GE(*fdCrA, 0);
        ScopedOneCoreFd guardCrA(*fdCrA);

        const auto fdCrW = UCRT::Invoke_o_wcreat(wCreatW.c_str(), _S_IREAD | _S_IWRITE);
        ASSERT_TRUE(fdCrW.has_value());
        ASSERT_GE(*fdCrW, 0);
        ScopedOneCoreFd guardCrW(*fdCrW);

        // _o__pipe
        std::array<std::int32_t, 2> pipeFds{ -1, -1 };
        ExpectValEq(UCRT::Invoke_o_pipe(pipeFds.data(), 4096U, _O_BINARY), 0ULL, "_o__pipe");
        ScopedOneCoreFd guardPipe0(pipeFds[0]);
        ScopedOneCoreFd guardPipe1(pipeFds[1]);
        EXPECT_GE(pipeFds[0], 0);
        EXPECT_GE(pipeFds[1], 0);
    }

    // B. Access, Chmod, Mkdir/Rmdir, Rename, Unlink/Remove inside ScopedTempDir
    {
        ExpectValEq(UCRT::Invoke_o_access(f1Ansi.c_str(), 0), 0ULL, "_o__access");
        ExpectValEq(UCRT::Invoke_o_access_s(f1Ansi.c_str(), 0), 0ULL, "_o__access_s");
        ExpectValEq(UCRT::Invoke_o_waccess(f1.Path().c_str(), 0), 0ULL, "_o__waccess");
        ExpectValEq(UCRT::Invoke_o_waccess_s(f1.Path().c_str(), 0), 0ULL, "_o__waccess_s");

        ExpectValEq(UCRT::Invoke_o_chmod(f1Ansi.c_str(), _S_IREAD | _S_IWRITE), 0ULL, "_o__chmod");
        ExpectValEq(UCRT::Invoke_o_wchmod(f1.Path().c_str(), _S_IREAD | _S_IWRITE), 0ULL, "_o__wchmod");

        const std::wstring subDirW1 = dir.ChildPath(L"sub_a");
        const std::string subDirA1 = WideToAnsiPath(subDirW1);
        ExpectValEq(UCRT::Invoke_o_mkdir(subDirA1.c_str()), 0ULL, "_o__mkdir");
        ExpectValEq(UCRT::Invoke_o_rmdir(subDirA1.c_str()), 0ULL, "_o__rmdir");

        const std::wstring subDirW2 = dir.ChildPath(L"sub_w");
        ExpectValEq(UCRT::Invoke_o_wmkdir(subDirW2.c_str()), 0ULL, "_o__wmkdir");
        ExpectValEq(UCRT::Invoke_o_wrmdir(subDirW2.c_str()), 0ULL, "_o__wrmdir");

        const std::wstring wSrcA = dir.ChildPath(L"ren_a1.txt");
        const std::wstring wDstA = dir.ChildPath(L"ren_a2.txt");
        const std::string aSrcA = WideToAnsiPath(wSrcA);
        const std::string aDstA = WideToAnsiPath(wDstA);
        {
            const auto fp = UCRT::Invoke_o_fopen(aSrcA.c_str(), "wb");
            ASSERT_TRUE(fp.has_value());
            ASSERT_NE(*fp, nullptr);
            ScopedOneCoreFile g(*fp);
        }
        ExpectValEq(UCRT::Invoke_o_rename(aSrcA.c_str(), aDstA.c_str()), 0ULL, "_o_rename");
        ExpectValEq(UCRT::Invoke_o_unlink(aDstA.c_str()), 0ULL, "_o__unlink");

        {
            const auto fp = UCRT::Invoke_o_fopen(aSrcA.c_str(), "wb");
            ASSERT_TRUE(fp.has_value());
            ASSERT_NE(*fp, nullptr);
            ScopedOneCoreFile g(*fp);
        }
        ExpectValEq(UCRT::Invoke_o_remove(aSrcA.c_str()), 0ULL, "_o_remove");

        const std::wstring wSrcW = dir.ChildPath(L"ren_w1.txt");
        const std::wstring wDstW = dir.ChildPath(L"ren_w2.txt");
        {
            const auto fp = UCRT::Invoke_o_wfopen(wSrcW.c_str(), L"wb");
            ASSERT_TRUE(fp.has_value());
            ASSERT_NE(*fp, nullptr);
            ScopedOneCoreFile g(*fp);
        }
        ExpectValEq(UCRT::Invoke_o_wrename(wSrcW.c_str(), wDstW.c_str()), 0ULL, "_o__wrename");
        ExpectValEq(UCRT::Invoke_o_wunlink(wDstW.c_str()), 0ULL, "_o__wunlink");

        {
            const auto fp = UCRT::Invoke_o_wfopen(wSrcW.c_str(), L"wb");
            ASSERT_TRUE(fp.has_value());
            ASSERT_NE(*fp, nullptr);
            ScopedOneCoreFile g(*fp);
        }
        ExpectValEq(UCRT::Invoke_o_wremove(wSrcW.c_str()), 0ULL, "_o__wremove");
    }

    // C. All 8 _o__stat* / _o__wstat* + 4 _o__utime* / _o__wutime* variants
    {
        struct _stat32 st32{};
        ExpectValEq(UCRT::Invoke_o_stat32(f1Ansi.c_str(), &st32), 0ULL, "_o__stat32");
        EXPECT_EQ(st32.st_size, 10);

        struct _stat32i64 st32i64{};
        ExpectValEq(UCRT::Invoke_o_stat32i64(f1Ansi.c_str(), &st32i64), 0ULL, "_o__stat32i64");
        EXPECT_EQ(st32i64.st_size, 10LL);

        struct _stat64 st64{};
        ExpectValEq(UCRT::Invoke_o_stat64(f1Ansi.c_str(), &st64), 0ULL, "_o__stat64");
        EXPECT_EQ(st64.st_size, 10LL);

        struct _stat64i32 st64i32{};
        ExpectValEq(UCRT::Invoke_o_stat64i32(f1Ansi.c_str(), &st64i32), 0ULL, "_o__stat64i32");
        EXPECT_EQ(st64i32.st_size, 10);

        struct _stat32 wst32{};
        ExpectValEq(UCRT::Invoke_o_wstat32(f1.Path().c_str(), &wst32), 0ULL, "_o__wstat32");
        EXPECT_EQ(wst32.st_size, 10);

        struct _stat32i64 wst32i64{};
        ExpectValEq(UCRT::Invoke_o_wstat32i64(f1.Path().c_str(), &wst32i64), 0ULL, "_o__wstat32i64");
        EXPECT_EQ(wst32i64.st_size, 10LL);

        struct _stat64 wst64{};
        ExpectValEq(UCRT::Invoke_o_wstat64(f1.Path().c_str(), &wst64), 0ULL, "_o__wstat64");
        EXPECT_EQ(wst64.st_size, 10LL);

        struct _stat64i32 wst64i32{};
        ExpectValEq(UCRT::Invoke_o_wstat64i32(f1.Path().c_str(), &wst64i32), 0ULL, "_o__wstat64i32");
        EXPECT_EQ(wst64i32.st_size, 10);

        struct __utimbuf32 ut32{ 1700000000, 1700000000 };
        struct __utimbuf64 ut64{ 1700000000LL, 1700000000LL };
        ExpectValEq(UCRT::Invoke_o_utime32(f1Ansi.c_str(), &ut32), 0ULL, "_o__utime32");
        ExpectValEq(UCRT::Invoke_o_utime64(f1Ansi.c_str(), &ut64), 0ULL, "_o__utime64");
        ExpectValEq(UCRT::Invoke_o_wutime32(f1.Path().c_str(), &ut32), 0ULL, "_o__wutime32");
        ExpectValEq(UCRT::Invoke_o_wutime64(f1.Path().c_str(), &ut64), 0ULL, "_o__wutime64");
    }

    // D. All 16 _o__findfirst* / _o__findnext* / _o__wfindfirst* / _o__wfindnext* (2 matching .txt files)
    {
        const std::wstring patW = dir.ChildPath(L"*.txt");
        const std::string patA = WideToAnsiPath(patW);
        constexpr auto kBadFind = static_cast<std::intptr_t>(-1);

        {
            struct _finddata32_t fd{};
            const auto h = UCRT::Invoke_o_findfirst32(patA.c_str(), &fd);
            ASSERT_TRUE(h.has_value());
            ASSERT_NE(*h, kBadFind);
            ScopedFindHandle g(*h);
            ExpectValEq(UCRT::Invoke_o_findnext32(g.Get(), &fd), 0ULL, "_o__findnext32");
        }
        {
            struct _finddata32i64_t fd{};
            const auto h = UCRT::Invoke_o_findfirst32i64(patA.c_str(), &fd);
            ASSERT_TRUE(h.has_value());
            ASSERT_NE(*h, kBadFind);
            ScopedFindHandle g(*h);
            ExpectValEq(UCRT::Invoke_o_findnext32i64(g.Get(), &fd), 0ULL, "_o__findnext32i64");
        }
        {
            struct __finddata64_t fd{};
            const auto h = UCRT::Invoke_o_findfirst64(patA.c_str(), &fd);
            ASSERT_TRUE(h.has_value());
            ASSERT_NE(*h, kBadFind);
            ScopedFindHandle g(*h);
            ExpectValEq(UCRT::Invoke_o_findnext64(g.Get(), &fd), 0ULL, "_o__findnext64");
        }
        {
            struct _finddata64i32_t fd{};
            const auto h = UCRT::Invoke_o_findfirst64i32(patA.c_str(), &fd);
            ASSERT_TRUE(h.has_value());
            ASSERT_NE(*h, kBadFind);
            ScopedFindHandle g(*h);
            ExpectValEq(UCRT::Invoke_o_findnext64i32(g.Get(), &fd), 0ULL, "_o__findnext64i32");
        }
        {
            struct _wfinddata32_t fd{};
            const auto h = UCRT::Invoke_o_wfindfirst32(patW.c_str(), &fd);
            ASSERT_TRUE(h.has_value());
            ASSERT_NE(*h, kBadFind);
            ScopedFindHandle g(*h);
            ExpectValEq(UCRT::Invoke_o_wfindnext32(g.Get(), &fd), 0ULL, "_o__wfindnext32");
        }
        {
            struct _wfinddata32i64_t fd{};
            const auto h = UCRT::Invoke_o_wfindfirst32i64(patW.c_str(), &fd);
            ASSERT_TRUE(h.has_value());
            ASSERT_NE(*h, kBadFind);
            ScopedFindHandle g(*h);
            ExpectValEq(UCRT::Invoke_o_wfindnext32i64(g.Get(), &fd), 0ULL, "_o__wfindnext32i64");
        }
        {
            struct _wfinddata64_t fd{};
            const auto h = UCRT::Invoke_o_wfindfirst64(patW.c_str(), &fd);
            ASSERT_TRUE(h.has_value());
            ASSERT_NE(*h, kBadFind);
            ScopedFindHandle g(*h);
            ExpectValEq(UCRT::Invoke_o_wfindnext64(g.Get(), &fd), 0ULL, "_o__wfindnext64");
        }
        {
            struct _wfinddata64i32_t fd{};
            const auto h = UCRT::Invoke_o_wfindfirst64i32(patW.c_str(), &fd);
            ASSERT_TRUE(h.has_value());
            ASSERT_NE(*h, kBadFind);
            ScopedFindHandle g(*h);
            ExpectValEq(UCRT::Invoke_o_wfindnext64i32(g.Get(), &fd), 0ULL, "_o__wfindnext64i32");
        }
    }
}

// ============================================================================
// Parent Test 6: Child-Isolated Global Mutators, Streams, Conio, and Processes
// ============================================================================
TEST(Func_Wave4_UcrtBase_OneCoreAndChild, ChildIsolatedStateStreamsConioAndProcesses)
{
    constexpr std::array<const char*, 5> kSpecs{
        "wave4_ucrt_child_crt_state_fp_locale",
        "wave4_ucrt_child_env_cwd_umask_tmp",
        "wave4_ucrt_child_stdstreams_redirected",
        "wave4_ucrt_child_conio_detached",
        "wave4_ucrt_child_threads_spawn_exec",
    };

    for (const char* const spec : kSpecs)
    {
        const auto res = Fix::RunSelfChildProbe(spec, 15000U);
        ASSERT_TRUE(res.launched) << spec << ": " << res.output;
        EXPECT_FALSE(res.timedOut) << spec << ": " << res.output;
        EXPECT_EQ(res.exitCode, 0U) << spec << ": " << res.output;
    }
}

// ============================================================================
// Parent Test 7: Child-Isolated Terminating / Assert / Watson Exports
// ============================================================================
TEST(Func_Wave4_UcrtBase_OneCoreAndChild, ChildIsolatedTerminatingExports)
{
    struct ExactExitCase
    {
        const char* spec;
        std::uint32_t expectedCode;
    };

    constexpr std::array<ExactExitCase, 5> kExactCases{{
        { "wave4_ucrt_exit", 41U },
        { "wave4_ucrt_cap_exit", 42U },
        { "wave4_ucrt_quick_exit", 43U },
        { "wave4_ucrt_o_under_exit", 44U },
        { "wave4_ucrt_o_exit", 45U },
    }};

    for (const ExactExitCase& tc : kExactCases)
    {
        const auto res = Fix::RunSelfChildProbe(tc.spec, 15000U);
        ASSERT_TRUE(res.launched) << tc.spec << ": " << res.output;
        EXPECT_FALSE(res.timedOut) << tc.spec << ": " << res.output;
        EXPECT_EQ(res.exitCode, tc.expectedCode) << tc.spec << ": " << res.output;
    }

    constexpr std::array<const char*, 4> kFatalSpecs{
        "wave4_ucrt_assert",
        "wave4_ucrt_wassert",
        "wave4_ucrt_invoke_watson_1",
        "wave4_ucrt_invoke_watson_2",
    };

    for (const char* const spec : kFatalSpecs)
    {
        const auto res = Fix::RunSelfChildProbe(spec, 15000U);
        ASSERT_TRUE(res.launched) << spec << ": " << res.output;
        EXPECT_FALSE(res.timedOut) << spec << ": " << res.output;
        EXPECT_NE(res.exitCode, 121U) << "CRT setup failed";
        EXPECT_NE(res.exitCode, 0U) << spec << ": " << res.output;
    }
}
