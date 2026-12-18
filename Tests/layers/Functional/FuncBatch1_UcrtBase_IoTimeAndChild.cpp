/// @file FuncBatch1_UcrtBase_IoTimeAndChild.cpp
/// @brief End-to-end functional Google Tests for ucrtbase.dll (Part 3 of 3):
///        remaining pure helpers, complete stdio + __stdio_common_* with real va_list,
///        POSIX FD + stat/fs/path/find, time/date calendar & formatting, and child-isolated
///        process/env/CWD/locale/handler/signal/thread/spawn/exec/exit APIs (+ _o_* twins).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/KernelBaseExports.h>
#include <Layers/UcrtBaseExports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <direct.h>
#include <fcntl.h>
#include <io.h>
#include <malloc.h>
#include <process.h>
#include <share.h>
#include <sys/locking.h>
#include <sys/stat.h>
#include <sys/timeb.h>
#include <sys/utime.h>

#include <array>
#include <atomic>
#include <bit>
#include <cfenv>
#include <csignal>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>

namespace
{

using namespace CbNt::Layers;
using namespace CbNt::Layers::UcrtBase;
using namespace CbNt::Testing;

std::string WideToAnsi(const std::wstring& wide)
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
    ::WideCharToMultiByte(
        CP_ACP, 0U, wide.data(), static_cast<int>(wide.size()), out.data(), needed, nullptr, nullptr);
    return out;
}

std::int32_t CallVsprintfA(
    std::expected<std::int32_t, CbNt::LoadError> (*fn)(
        std::uint64_t, char*, std::size_t, const char*, _locale_t, std::va_list) noexcept,
    std::uint64_t opts,
    char* buf,
    std::size_t cnt,
    const char* fmt,
    _locale_t loc,
    ...)
{
    std::va_list ap{};
    va_start(ap, loc);
    const auto res = fn(opts, buf, cnt, fmt, loc, ap);
    va_end(ap);
    return res.value();
}

std::int32_t CallVsnprintfSA(
    std::expected<std::int32_t, CbNt::LoadError> (*fn)(
        std::uint64_t, char*, std::size_t, std::size_t, const char*, _locale_t, std::va_list) noexcept,
    std::uint64_t opts,
    char* buf,
    std::size_t cnt,
    std::size_t maxCnt,
    const char* fmt,
    _locale_t loc,
    ...)
{
    std::va_list ap{};
    va_start(ap, loc);
    const auto res = fn(opts, buf, cnt, maxCnt, fmt, loc, ap);
    va_end(ap);
    return res.value();
}

std::int32_t CallVsscanfA(
    std::expected<std::int32_t, CbNt::LoadError> (*fn)(
        std::uint64_t, const char*, std::size_t, const char*, _locale_t, std::va_list) noexcept,
    std::uint64_t opts,
    const char* src,
    std::size_t cnt,
    const char* fmt,
    _locale_t loc,
    ...)
{
    std::va_list ap{};
    va_start(ap, loc);
    const auto res = fn(opts, src, cnt, fmt, loc, ap);
    va_end(ap);
    return res.value();
}

std::int32_t CallVfprintfA(
    std::expected<std::int32_t, CbNt::LoadError> (*fn)(
        std::uint64_t, FILE*, const char*, _locale_t, std::va_list) noexcept,
    std::uint64_t opts,
    FILE* fp,
    const char* fmt,
    _locale_t loc,
    ...)
{
    std::va_list ap{};
    va_start(ap, loc);
    const auto res = fn(opts, fp, fmt, loc, ap);
    va_end(ap);
    return res.value();
}

std::int32_t CallVswprintfW(
    std::expected<std::int32_t, CbNt::LoadError> (*fn)(
        std::uint64_t, wchar_t*, std::size_t, const wchar_t*, _locale_t, std::va_list) noexcept,
    std::uint64_t opts,
    wchar_t* buf,
    std::size_t cnt,
    const wchar_t* fmt,
    _locale_t loc,
    ...)
{
    std::va_list ap{};
    va_start(ap, loc);
    const auto res = fn(opts, buf, cnt, fmt, loc, ap);
    va_end(ap);
    return res.value();
}

std::int32_t CallVsnwprintfSW(
    std::expected<std::int32_t, CbNt::LoadError> (*fn)(
        std::uint64_t, wchar_t*, std::size_t, std::size_t, const wchar_t*, _locale_t, std::va_list) noexcept,
    std::uint64_t opts,
    wchar_t* buf,
    std::size_t cnt,
    std::size_t maxCnt,
    const wchar_t* fmt,
    _locale_t loc,
    ...)
{
    std::va_list ap{};
    va_start(ap, loc);
    const auto res = fn(opts, buf, cnt, maxCnt, fmt, loc, ap);
    va_end(ap);
    return res.value();
}

std::int32_t CallVswscanfW(
    std::expected<std::int32_t, CbNt::LoadError> (*fn)(
        std::uint64_t, const wchar_t*, std::size_t, const wchar_t*, _locale_t, std::va_list) noexcept,
    std::uint64_t opts,
    const wchar_t* src,
    std::size_t cnt,
    const wchar_t* fmt,
    _locale_t loc,
    ...)
{
    std::va_list ap{};
    va_start(ap, loc);
    const auto res = fn(opts, src, cnt, fmt, loc, ap);
    va_end(ap);
    return res.value();
}

std::int32_t CallVfwprintfW(
    std::expected<std::int32_t, CbNt::LoadError> (*fn)(
        std::uint64_t, FILE*, const wchar_t*, _locale_t, std::va_list) noexcept,
    std::uint64_t opts,
    FILE* fp,
    const wchar_t* fmt,
    _locale_t loc,
    ...)
{
    std::va_list ap{};
    va_start(ap, loc);
    const auto res = fn(opts, fp, fmt, loc, ap);
    va_end(ap);
    return res.value();
}

std::atomic<int> g_onexitCount{ 0 };
int __cdecl OnExitTestCallback() noexcept
{
    g_onexitCount.fetch_add(1);
    return 0;
}

std::atomic<int> g_inittermCount{ 0 };
void __cdecl InitTermVoidCb() noexcept
{
    g_inittermCount.fetch_add(1);
}

int __cdecl InitTermErrCb() noexcept
{
    g_inittermCount.fetch_add(1);
    return 0;
}

void* __cdecl UndNameAlloc(std::size_t cb) noexcept
{
    return std::malloc(cb);
}

void __cdecl UndNameFree(void* p) noexcept
{
    std::free(p);
}

std::atomic<int> g_signalCaught{ 0 };
void __cdecl ChildSignalHandler(int sig) noexcept
{
    g_signalCaught.store(sig);
}

void __cdecl ChildCustomTerminate() noexcept
{
    static_cast<void>(Invoke_exit(48));
}

void __cdecl ChildInvalidParamHandler(
    const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, std::uintptr_t) noexcept
{
}

void __cdecl ChildPurecallHandler() noexcept
{
}

int __cdecl ChildNewHandler(std::size_t) noexcept
{
    return 0;
}

void __cdecl ChildAtexitCb() noexcept
{
}

std::atomic<int> g_threadWorkDone{ 0 };
void __cdecl ChildBeginThreadProc(void* arg) noexcept
{
    const auto mode = std::bit_cast<std::uintptr_t>(arg);
    g_threadWorkDone.fetch_add(1);
    if (mode == 1U)
    {
        static_cast<void>(Invoke_endthread());
    }
    else
    {
        static_cast<void>(Invoke_o_endthread());
    }
}

unsigned int __stdcall ChildBeginThreadExProc(void* arg) noexcept
{
    const auto mode = std::bit_cast<std::uintptr_t>(arg);
    g_threadWorkDone.fetch_add(10);
    if (mode == 1U)
    {
        static_cast<void>(Invoke_endthreadex(77U));
    }
    else
    {
        static_cast<void>(Invoke_o_endthreadex(78U));
    }
    return 77U;
}

// ============================================================================
// Registered --child-exec=ucrt_* isolated subprocess test workers
// ============================================================================

int ChildUcrtNoop()
{
    return 0;
}

int ChildUcrtExit42()
{
    static_cast<void>(Invokeexit(42));
    return 1;
}

int ChildUcrtUnderExit43()
{
    static_cast<void>(Invoke_exit(43));
    return 1;
}

int ChildUcrtCapExit44()
{
    static_cast<void>(Invoke_Exit(44));
    return 1;
}

int ChildUcrtQuickExit45()
{
    static_cast<void>(Invokequick_exit(45));
    return 1;
}

int ChildUcrtOExit46()
{
    static_cast<void>(Invoke_o_exit_Ord1494(46));
    return 1;
}

int ChildUcrtOUnderExit47()
{
    static_cast<void>(Invoke_o_exit(47));
    return 1;
}

template <class SetFlags>
bool ConfigureAbort(const SetFlags setFlags)
{
    // Read without changing any bits, change just one, then suppress both
    // diagnostics in this child. Each call returns the previous flags.
    constexpr unsigned int mask = _WRITE_ABORT_MSG | _CALL_REPORTFAULT;
    const auto initial = setFlags(0U, 0U);
    if (!initial || (*initial & ~mask) != 0U) return false;
    const auto previous = setFlags(_WRITE_ABORT_MSG, _WRITE_ABORT_MSG);
    if (!previous || *previous != *initial) return false;
    const auto modified = setFlags(0U, mask);
    if (!modified || *modified != (*initial | _WRITE_ABORT_MSG)) return false;
    const auto finalFlags = setFlags(0U, 0U);
    return finalFlags && *finalFlags == 0U;
}

int ChildUcrtAbort()
{
    if (!ConfigureAbort(Invoke_set_abort_behavior)) return 115;
    static_cast<void>(Invokeabort());
    return 0;
}

int ChildUcrtOAbort()
{
    if (!ConfigureAbort(Invoke_o_set_abort_behavior)) return 116;
    static_cast<void>(Invoke_o_abort());
    return 0;
}

int ChildUcrtTerminate()
{
    if (!ConfigureAbort(Invoke_set_abort_behavior)) return 117;
    const auto original = Invoke_get_terminate();
    if (!original) return 118;
    const auto handler = std::bit_cast<void*>(&ChildCustomTerminate);
    const auto previous = Invokeset_terminate(handler);
    if (!previous || *previous != *original) return 119;
    const auto current = Invoke_get_terminate();
    if (!current || *current != handler) return 120;
    static_cast<void>(Invoketerminate());
    return 1;
}

// The full cleanup routine runs global destructors, including Google Test's.
// After it returns, read only the trivial callback state and report it directly
// to the parent. Returning to the test runner would access torn-down globals.
unsigned int g_cleanupOrder = 0U;
void __cdecl RecordFirst() noexcept { g_cleanupOrder = 10U * g_cleanupOrder + 1U; }
void __cdecl RecordSecond() noexcept { g_cleanupOrder = 10U * g_cleanupOrder + 2U; }

template <bool Kernel, bool Reversed>
int ChildCrtCleanup()
{
    const auto first = std::bit_cast<void*>(Reversed ? &RecordSecond : &RecordFirst);
    const auto second = std::bit_cast<void*>(Reversed ? &RecordFirst : &RecordSecond);
    const auto registerExit = [](void* callback)
    {
        if constexpr (Kernel) return KernelBase::Invokeatexit(callback);
        else return Invoke_crt_atexit(callback);
    };
    const auto a = registerExit(first);
    if (!a || *a != 0) return 121;
    const auto b = registerExit(second);
    if (!b || *b != 0 || g_cleanupOrder != 0U) return 122;
    if constexpr (Kernel)
    {
        if (!KernelBase::Invoke_c_exit() || g_cleanupOrder != 0U) ::ExitProcess(123U);
        if (!KernelBase::Invoke_cexit()) ::ExitProcess(124U);
    }
    else
    {
        if (!Invoke_c_exit() || g_cleanupOrder != 0U) ::ExitProcess(123U);
        if (!Invoke_cexit()) ::ExitProcess(124U);
    }
    ::ExitProcess(g_cleanupOrder);
}

int ChildUcrtORaiseSigInt()
{
    if (!ConfigureAbort(Invoke_o_set_abort_behavior)) return 125;
    const auto raised = Invoke_o_raise(SIGINT);
    if (!raised) return 126;
    return *raised == 0 ? 127 : 128;
}

int ChildUcrtExecvLive()
{
    char selfPath[MAX_PATH]{};
    if (::GetModuleFileNameA(nullptr, selfPath, MAX_PATH) == 0U)
    {
        return 91;
    }
    const char* argvChild[3] = { selfPath, "--child-exec=ucrt_noop", nullptr };
    CbNt::Testing::ChildOutcomeTracker childVerify;
    childVerify.VerifyNe(Invoke_execv(selfPath, argvChild), -1, "_execv[live]");
    return childVerify.ExitCode();
}

int ChildUcrtEnvCwdState()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    childVerify.VerifyEq(Invoke_initialize_narrow_environment(), 0ULL, "Invoke_initialize_narrow_environment");
    childVerify.VerifyEq(Invoke_o_initialize_narrow_environment(), 0ULL, "Invoke_o_initialize_narrow_environment");
    childVerify.VerifyEq(Invoke_initialize_wide_environment(), 0ULL, "Invoke_initialize_wide_environment");
    childVerify.VerifyEq(Invoke_o_initialize_wide_environment(), 0ULL, "Invoke_o_initialize_wide_environment");
    childVerify.VerifyEq(Invoke_configure_narrow_argv(1), 0ULL, "Invoke_configure_narrow_argv");
    childVerify.VerifyEq(Invoke_o_configure_narrow_argv(1), 0ULL, "Invoke_o_configure_narrow_argv");
    childVerify.VerifyEq(Invoke_configure_wide_argv(1), 0ULL, "Invoke_configure_wide_argv");
    childVerify.VerifyEq(Invoke_o_configure_wide_argv(1), 0ULL, "Invoke_o_configure_wide_argv");
    ScopedTempDir tmp(L"cbnt_uc");
    if (!tmp.Valid())
    {
        return 10;
    }
    const std::string dirA = WideToAnsi(tmp.Path());
    const std::wstring dirW = tmp.Path();

    // Environment variables: UCRT keeps separate app-mode vs OS-mode (_o_*) environment state tables!
    if (Invoke_putenv("CBNT_VAR_A=Alpha1").value() != 0) return 11;
    if (Invoke_o_putenv("CBNT_VAR_A=Alpha2").value() != 0) return 12;
    if (Invoke_putenv_s("CBNT_VAR_A", "Alpha3").value() != 0) return 13;
    childVerify.VerifyEq(Invoke_o_putenv_s("CBNT_VAR_A", "Alpha4"), 0ULL, "_o__putenv_s");
    {
        const auto rGa = Invokegetenv("CBNT_VAR_A");
        childVerify.VerifyNonNull(rGa, "getenv[CBNT_VAR_A]");
        childVerify.VerifyCond(rGa.has_value() && *rGa != nullptr && std::strcmp(*rGa, "Alpha3") == 0, "getenv[Alpha3]");
        childVerify.VerifyNull(Invokegetenv("CBNT_NO_SUCH_ENV_999"), "getenv[missing]");

        const auto rGao = Invoke_o_getenv("CBNT_VAR_A");
        childVerify.VerifyNonNull(rGao, "_o_getenv[CBNT_VAR_A]");
        childVerify.VerifyCond(rGao.has_value() && *rGao != nullptr && std::strcmp(*rGao, "Alpha4") == 0, "_o_getenv[Alpha4]");
        childVerify.VerifyNull(Invoke_o_getenv("CBNT_NO_SUCH_ENV_999"), "_o_getenv[missing]");
    }
    {
        char buf[64]{};
        char tinyBuf[2]{};
        std::size_t reqLen = 0U;
        childVerify.VerifyEq(Invokegetenv_s(&reqLen, nullptr, 0U, "CBNT_VAR_A"), 0ULL, "getenv_s[size_query]");
        childVerify.VerifyCond(reqLen == 7U, "getenv_s[req_len]");
        childVerify.VerifyEq(Invokegetenv_s(&reqLen, buf, sizeof(buf), "CBNT_VAR_A"), 0ULL, "getenv_s[fill]");
        childVerify.VerifyCond(reqLen == 7U && std::strcmp(buf, "Alpha3") == 0, "getenv_s[Alpha3]");
        childVerify.VerifyEq(Invokegetenv_s(&reqLen, tinyBuf, sizeof(tinyBuf), "CBNT_VAR_A"), 34ULL /*ERANGE*/, "getenv_s[small]");
        childVerify.VerifyEq(Invokegetenv_s(&reqLen, buf, sizeof(buf), "CBNT_NO_SUCH_ENV_999"), 0ULL, "getenv_s[missing]");
        childVerify.VerifyCond(reqLen == 0U, "getenv_s[missing_zero]");

        reqLen = 0U;
        childVerify.VerifyEq(Invoke_o_getenv_s(&reqLen, nullptr, 0U, "CBNT_VAR_A"), 0ULL, "_o_getenv_s[size_query]");
        childVerify.VerifyCond(reqLen == 7U, "_o_getenv_s[req_len]");
        childVerify.VerifyEq(Invoke_o_getenv_s(&reqLen, buf, sizeof(buf), "CBNT_VAR_A"), 0ULL, "_o_getenv_s[fill]");
        childVerify.VerifyCond(reqLen == 7U && std::strcmp(buf, "Alpha4") == 0, "_o_getenv_s[Alpha4]");
        childVerify.VerifyEq(Invoke_o_getenv_s(&reqLen, tinyBuf, sizeof(tinyBuf), "CBNT_VAR_A"), 34ULL /*ERANGE*/, "_o_getenv_s[small]");
        childVerify.VerifyEq(Invoke_o_getenv_s(&reqLen, buf, sizeof(buf), "CBNT_NO_SUCH_ENV_999"), 0ULL, "_o_getenv_s[missing]");
        childVerify.VerifyCond(reqLen == 0U, "_o_getenv_s[missing_zero]");
    }
    {
        char* dup = nullptr;
        std::size_t sz = 0U;
        if (Invoke_dupenv_s(&dup, &sz, "CBNT_VAR_A").value() != 0 || dup == nullptr || std::strcmp(dup, "Alpha3") != 0) return 19;
        static_cast<void>(Invokefree(dup));
        dup = nullptr;
        if (Invoke_o_dupenv_s(&dup, &sz, "CBNT_VAR_A").value() != 0 || dup == nullptr || std::strcmp(dup, "Alpha4") != 0) return 20;
        static_cast<void>(Invokefree(dup));
    }
    if (Invoke_wputenv(L"CBNT_VAR_W=Wide1").value() != 0) return 21;
    if (Invoke_o_wputenv(L"CBNT_VAR_W=Wide2").value() != 0) return 22;
    if (Invoke_wputenv_s(L"CBNT_VAR_W", L"Wide3").value() != 0) return 23;
    if (Invoke_o_wputenv_s(L"CBNT_VAR_W", L"Wide4").value() != 0) return 24;
    {
        const auto rGw = Invoke_wgetenv(L"CBNT_VAR_W");
        childVerify.VerifyNonNull(rGw, "_wgetenv[CBNT_VAR_W]");
        childVerify.VerifyCond(rGw.has_value() && *rGw != nullptr && std::wcscmp(*rGw, L"Wide3") == 0, "_wgetenv[Wide3]");
        childVerify.VerifyNull(Invoke_wgetenv(L"CBNT_NO_SUCH_ENV_999"), "_wgetenv[missing]");

        const auto rGwo = Invoke_o_wgetenv(L"CBNT_VAR_W");
        childVerify.VerifyNonNull(rGwo, "_o__wgetenv[CBNT_VAR_W]");
        childVerify.VerifyCond(rGwo.has_value() && *rGwo != nullptr && std::wcscmp(*rGwo, L"Wide4") == 0, "_o__wgetenv[Wide4]");
        childVerify.VerifyNull(Invoke_o_wgetenv(L"CBNT_NO_SUCH_ENV_999"), "_o__wgetenv[missing]");
    }
    {
        wchar_t buf[64]{};
        wchar_t tinyBuf[2]{};
        std::size_t reqLen = 0U;
        childVerify.VerifyEq(Invoke_wgetenv_s(&reqLen, nullptr, 0U, L"CBNT_VAR_W"), 0ULL, "_wgetenv_s[size_query]");
        childVerify.VerifyCond(reqLen == 6U, "_wgetenv_s[req_len]");
        childVerify.VerifyEq(Invoke_wgetenv_s(&reqLen, buf, 64U, L"CBNT_VAR_W"), 0ULL, "_wgetenv_s[fill]");
        childVerify.VerifyCond(reqLen == 6U && std::wcscmp(buf, L"Wide3") == 0, "_wgetenv_s[Wide3]");
        childVerify.VerifyEq(Invoke_wgetenv_s(&reqLen, tinyBuf, 2U, L"CBNT_VAR_W"), 34ULL /*ERANGE*/, "_wgetenv_s[small]");
        childVerify.VerifyEq(Invoke_wgetenv_s(&reqLen, buf, 64U, L"CBNT_NO_SUCH_ENV_999"), 0ULL, "_wgetenv_s[missing]");
        childVerify.VerifyCond(reqLen == 0U, "_wgetenv_s[missing_zero]");

        reqLen = 0U;
        childVerify.VerifyEq(Invoke_o_wgetenv_s(&reqLen, nullptr, 0U, L"CBNT_VAR_W"), 0ULL, "_o__wgetenv_s[size_query]");
        childVerify.VerifyCond(reqLen == 6U, "_o__wgetenv_s[req_len]");
        childVerify.VerifyEq(Invoke_o_wgetenv_s(&reqLen, buf, 64U, L"CBNT_VAR_W"), 0ULL, "_o__wgetenv_s[fill]");
        childVerify.VerifyCond(reqLen == 6U && std::wcscmp(buf, L"Wide4") == 0, "_o__wgetenv_s[Wide4]");
        childVerify.VerifyEq(Invoke_o_wgetenv_s(&reqLen, tinyBuf, 2U, L"CBNT_VAR_W"), 34ULL /*ERANGE*/, "_o__wgetenv_s[small]");
        childVerify.VerifyEq(Invoke_o_wgetenv_s(&reqLen, buf, 64U, L"CBNT_NO_SUCH_ENV_999"), 0ULL, "_o__wgetenv_s[missing]");
        childVerify.VerifyCond(reqLen == 0U, "_o__wgetenv_s[missing_zero]");
    }
    {
        wchar_t* dup = nullptr;
        std::size_t sz = 0U;
        if (Invoke_wdupenv_s(&dup, &sz, L"CBNT_VAR_W").value() != 0 || dup == nullptr || std::wcscmp(dup, L"Wide3") != 0) return 29;
        static_cast<void>(Invokefree(dup));
        dup = nullptr;
        if (Invoke_o_wdupenv_s(&dup, &sz, L"CBNT_VAR_W").value() != 0 || dup == nullptr || std::wcscmp(dup, L"Wide4") != 0) return 30;
        static_cast<void>(Invokefree(dup));
    }
    // _searchenv / _wsearchenv (+ _s + _o_)
    {
        ScopedTempFile sf(tmp, L"probe.txt", "ok");
        if (!sf.Valid()) return 31;
        if (Invoke_putenv_s("CBNT_SEARCH_DIR", dirA.c_str()).value() != 0) return 32;
        childVerify.VerifyEq(Invoke_o_putenv_s("CBNT_SEARCH_DIR", dirA.c_str()), 0ULL, "_o__putenv_s[search_dir]");
        char foundA[MAX_PATH]{};
        childVerify.VerifyVoid(Invoke_searchenv("probe.txt", "CBNT_SEARCH_DIR", foundA), "_searchenv[found]");
        childVerify.VerifyCond(foundA[0] != '\0', "_searchenv[nonempty]");
        foundA[0] = 'X';
        childVerify.VerifyVoid(Invoke_searchenv("__cbnt_no_such_999.xyz", "CBNT_SEARCH_DIR", foundA), "_searchenv[missing]");
        childVerify.VerifyCond(foundA[0] == '\0', "_searchenv[empty]");

        foundA[0] = '\0';
        childVerify.VerifyVoid(Invoke_o_searchenv("probe.txt", "CBNT_SEARCH_DIR", foundA), "_o__searchenv[found]");
        childVerify.VerifyCond(foundA[0] != '\0', "_o__searchenv[nonempty]");
        foundA[0] = 'X';
        childVerify.VerifyVoid(Invoke_o_searchenv("__cbnt_no_such_999.xyz", "CBNT_SEARCH_DIR", foundA), "_o__searchenv[missing]");
        childVerify.VerifyCond(foundA[0] == '\0', "_o__searchenv[empty]");

        if (Invoke_searchenv_s("probe.txt", "CBNT_SEARCH_DIR", foundA, MAX_PATH).value() != 0) return 35;

        foundA[0] = '\0';
        childVerify.VerifyEq(Invoke_o_searchenv_s("probe.txt", "CBNT_SEARCH_DIR", foundA, MAX_PATH), 0ULL, "_o__searchenv_s[found]");
        childVerify.VerifyCond(foundA[0] != '\0', "_o__searchenv_s[nonempty]");
        foundA[0] = 'X';
        childVerify.VerifyEq(Invoke_o_searchenv_s("__cbnt_no_such_999.xyz", "CBNT_SEARCH_DIR", foundA, MAX_PATH), 2ULL /*ENOENT*/, "_o__searchenv_s[missing]");
        childVerify.VerifyCond(foundA[0] == '\0', "_o__searchenv_s[empty]");

        wchar_t foundW[MAX_PATH]{};
        childVerify.VerifyVoid(Invoke_wsearchenv(L"probe.txt", L"CBNT_SEARCH_DIR", foundW), "_wsearchenv[found]");
        childVerify.VerifyCond(foundW[0] != L'\0', "_wsearchenv[nonempty]");
        foundW[0] = L'X';
        childVerify.VerifyVoid(Invoke_wsearchenv(L"__cbnt_no_such_999.xyz", L"CBNT_SEARCH_DIR", foundW), "_wsearchenv[missing]");
        childVerify.VerifyCond(foundW[0] == L'\0', "_wsearchenv[empty]");

        foundW[0] = L'\0';
        childVerify.VerifyVoid(Invoke_o_wsearchenv(L"probe.txt", L"CBNT_SEARCH_DIR", foundW), "_o__wsearchenv[found]");
        childVerify.VerifyCond(foundW[0] != L'\0', "_o__wsearchenv[nonempty]");
        foundW[0] = L'X';
        childVerify.VerifyVoid(Invoke_o_wsearchenv(L"__cbnt_no_such_999.xyz", L"CBNT_SEARCH_DIR", foundW), "_o__wsearchenv[missing]");
        childVerify.VerifyCond(foundW[0] == L'\0', "_o__wsearchenv[empty]");

        if (Invoke_wsearchenv_s(L"probe.txt", L"CBNT_SEARCH_DIR", foundW, MAX_PATH).value() != 0) return 39;

        foundW[0] = L'\0';
        childVerify.VerifyEq(Invoke_o_wsearchenv_s(L"probe.txt", L"CBNT_SEARCH_DIR", foundW, MAX_PATH), 0ULL, "_o__wsearchenv_s[found]");
        childVerify.VerifyCond(foundW[0] != L'\0', "_o__wsearchenv_s[nonempty]");
        foundW[0] = L'X';
        childVerify.VerifyEq(Invoke_o_wsearchenv_s(L"__cbnt_no_such_999.xyz", L"CBNT_SEARCH_DIR", foundW, MAX_PATH), 2ULL /*ENOENT*/, "_o__wsearchenv_s[missing]");
        childVerify.VerifyCond(foundW[0] == L'\0', "_o__wsearchenv_s[empty]");
    }

    // CWD & Drive: _getcwd/_wgetcwd/_getdcwd/_wgetdcwd/_chdir/_wchdir/_chdrive (+o)
    {
        char origA[MAX_PATH]{};
        wchar_t origW[MAX_PATH]{};
        if (Invoke_getcwd(origA, MAX_PATH).value() == nullptr) return 41;
        if (Invoke_o_getcwd(origA, MAX_PATH).value() == nullptr) return 42;
        if (Invoke_wgetcwd(origW, MAX_PATH).value() == nullptr) return 43;
        wchar_t tinyW[2]{};
        {
            const auto rOWgetcwd = Invoke_o_wgetcwd(origW, MAX_PATH);
            childVerify.VerifyNonNull(rOWgetcwd, "_o__wgetcwd[live]");
            childVerify.VerifyCond(rOWgetcwd.has_value() && *rOWgetcwd == origW && origW[0] != L'\0', "_o__wgetcwd[nonempty]");
            childVerify.VerifyNull(Invoke_o_wgetcwd(tinyW, 2), "_o__wgetcwd[small]");
        }
        const int drv = Invoke_getdrive().value();
        char dA[MAX_PATH]{};
        char tinyA[2]{};
        wchar_t dW[MAX_PATH]{};
        if (Invoke_getdcwd(drv, dA, MAX_PATH).value() == nullptr) return 45;
        {
            const auto rOGetdcwd = Invoke_o_getdcwd(drv, dA, MAX_PATH);
            childVerify.VerifyNonNull(rOGetdcwd, "_o__getdcwd[live]");
            childVerify.VerifyCond(rOGetdcwd.has_value() && *rOGetdcwd == dA && dA[0] != '\0', "_o__getdcwd[nonempty]");
            childVerify.VerifyNull(Invoke_o_getdcwd(drv, tinyA, 2), "_o__getdcwd[small]");
        }
        if (Invoke_wgetdcwd(drv, dW, MAX_PATH).value() == nullptr) return 47;
        {
            const auto rOWgetdcwd = Invoke_o_wgetdcwd(drv, dW, MAX_PATH);
            childVerify.VerifyNonNull(rOWgetdcwd, "_o__wgetdcwd[live]");
            childVerify.VerifyCond(rOWgetdcwd.has_value() && *rOWgetdcwd == dW && dW[0] != L'\0', "_o__wgetdcwd[nonempty]");
            childVerify.VerifyNull(Invoke_o_wgetdcwd(drv, tinyW, 2), "_o__wgetdcwd[small]");
        }
        if (Invoke_chdir(dirA.c_str()).value() != 0) return 49;
        if (Invoke_o_chdir(dirA.c_str()).value() != 0) return 50;
        if (Invoke_wchdir(dirW.c_str()).value() != 0) return 51;
        if (Invoke_o_wchdir(dirW.c_str()).value() != 0) return 52;
        if (Invoke_chdrive(drv).value() != 0) return 53;
        if (Invoke_o_chdrive(drv).value() != 0) return 54;
        childVerify.VerifyEq(Invoke_wchdir(origW), 0ULL, "Invoke_wchdir");
    }

    // Umask, fmode, maxstdio, printf_count, error_mode, abort_behavior, app_type, new_mode, handlers, locale, signal/raise (+o)
    {
        const int oldUm = Invoke_umask(0).value();
        childVerify.VerifyEq(Invoke_o_umask(oldUm), 0ULL, "Invoke_o_umask");
        int prevUm = 0;
        if (Invoke_umask_s(0, &prevUm).value() != 0) return 55;
        if (Invoke_o_umask_s(prevUm, &prevUm).value() != 0) return 56;
        if (Invoke_set_fmode(_O_BINARY).value() != 0) return 57;
        if (Invoke_o_set_fmode(_O_TEXT).value() != 0) return 58;
        if (Invoke_setmaxstdio(512).value() < 512) return 59;
        childVerify.VerifyEq(Invoke_set_printf_count_output(0), 0ULL, "Invoke_set_printf_count_output");
        childVerify.VerifyEq(Invoke_set_error_mode(3), 0ULL, "Invoke_set_error_mode");
        static_cast<void>(Invoke_seterrormode(0));
        static_cast<void>(Invoke_o_seterrormode(0));
        childVerify.VerifyEq(Invoke_set_abort_behavior(0U, 0x3U), 0ULL, "Invoke_set_abort_behavior");
        childVerify.VerifyEq(Invoke_o_set_abort_behavior(0U, 0x3U), 0ULL, "Invoke_o_set_abort_behavior");
        static_cast<void>(Invoke_set_app_type(1));
        static_cast<void>(Invoke_o_set_app_type(1));
        const int oldNm = Invoke_set_new_mode(0).value();
        childVerify.VerifyEq(Invoke_o_set_new_mode(oldNm), 0ULL, "Invoke_o_set_new_mode");
        void* oldNh = Invoke_set_new_handler(std::bit_cast<void*>(&ChildNewHandler)).value();
        childVerify.VerifyEq(Invoke_callnewh(16U), 0ULL, "Invoke_callnewh");
        childVerify.VerifyEq(Invoke_o_callnewh(16U), 0ULL, "Invoke_o_callnewh");
        childVerify.VerifyNull(Invoke_o_set_new_handler(oldNh), "Invoke_o_set_new_handler");
        const auto oldIph = Invoke_set_invalid_parameter_handler(&ChildInvalidParamHandler).value();
        childVerify.VerifyNe(Invoke_o_set_invalid_parameter_handler(oldIph), 0ULL, "Invoke_o_set_invalid_parameter_handler");
        const auto oldTiph = Invoke_set_thread_local_invalid_parameter_handler(&ChildInvalidParamHandler).value();
        childVerify.VerifyNull(Invoke_o_set_thread_local_invalid_parameter_handler(oldTiph), "Invoke_o_set_thread_local_invalid_parameter_handler");
        void* oldPc = Invoke_set_purecall_handler(std::bit_cast<void*>(&ChildPurecallHandler)).value();
        childVerify.VerifyNe(Invoke_set_purecall_handler(oldPc), 0ULL, "Invoke_set_purecall_handler");
        void* oldTm = Invokeset_terminate(std::bit_cast<void*>(&ChildCustomTerminate)).value();
        childVerify.VerifyNe(Invoke_o_set_terminate(oldTm), 0ULL, "Invoke_o_set_terminate");
        void* oldUn = Invokeset_unexpected(std::bit_cast<void*>(&ChildCustomTerminate)).value();
        childVerify.VerifyNe(Invokeset_unexpected(oldUn), 0ULL, "Invokeset_unexpected");
        if (Invokesetlocale(0, "C").value() == nullptr) return 60;
        if (Invoke_o_setlocale(0, "C").value() == nullptr) return 61;
        if (Invoke_wsetlocale(0, L"C").value() == nullptr) return 62;
        if (Invoke_o_wsetlocale(0, L"C").value() == nullptr) return 63;
        const int curCp = Invoke_getmbcp().value();
        childVerify.VerifyEq(Invoke_setmbcp(curCp), 0ULL, "Invoke_setmbcp");
        childVerify.VerifyEq(Invoke_o_setmbcp(curCp), 0ULL, "Invoke_o_setmbcp");
        const int prevCtl = Invoke_configthreadlocale(0).value();
        childVerify.VerifyNe(Invoke_o_configthreadlocale(prevCtl), 0ULL, "Invoke_o_configthreadlocale");
        childVerify.VerifyVoid(Invoke_tzset(), "_tzset");
        childVerify.VerifyVoid(Invoke_o_tzset(), "_o__tzset");
        if (Invoke_crt_atexit(std::bit_cast<void*>(&ChildAtexitCb)).value() != 0) return 64;
        if (Invoke_o_crt_atexit(std::bit_cast<void*>(&ChildAtexitCb)).value() != 0) return 65;
        if (Invoke_crt_at_quick_exit(std::bit_cast<void*>(&ChildAtexitCb)).value() != 0) return 66;
        g_signalCaught.store(0);
        childVerify.VerifyNull(Invokesignal(SIGINT, std::bit_cast<void*>(&ChildSignalHandler)), "Invokesignal");
        if (Invokeraise(SIGINT).value() != 0 || g_signalCaught.load() != SIGINT) return 67;
#if !defined(_M_IX86)
        const int fma = Invoke_get_FMA3_enable().value();
        childVerify.VerifyBoolTrue(Invoke_set_FMA3_enable(fma), "Invoke_set_FMA3_enable");
#endif
    }

    // Console / stdout / stderr safe writes in piped child + popen + system (+o)
    {
        childVerify.VerifyEq(Invokeputs("cbnt_puts"), 0ULL, "Invokeputs");
        childVerify.VerifyNe(Invoke_flushall(), 0ULL, "Invoke_flushall");
        childVerify.VerifyEq(Invoke_o_puts("cbnt_oputs"), 0ULL, "Invoke_o_puts");
        childVerify.VerifyEq(Invoke_putws(L"cbnt_putws"), 0ULL, "Invoke_putws");
        childVerify.VerifyEq(Invoke_o_putws(L"cbnt_oputws"), 0ULL, "Invoke_o_putws");
        childVerify.VerifyNe(Invokeputchar('X'), 0ULL, "Invokeputchar");
        childVerify.VerifyNe(Invoke_o_putchar('Y'), 0ULL, "Invoke_o_putchar");
        childVerify.VerifyNe(Invoke_fputchar('Z'), 0ULL, "Invoke_fputchar");
        childVerify.VerifyNe(Invoke_o_fputchar('\n'), 0ULL, "Invoke_o_fputchar");
        childVerify.VerifyNe(Invokeputwchar(L'W'), 0ULL, "Invokeputwchar");
        childVerify.VerifyNe(Invoke_o_putwchar(L'W'), 0ULL, "Invoke_o_putwchar");
        childVerify.VerifyNe(Invoke_fputwchar(L'\n'), 0ULL, "Invoke_fputwchar");
        childVerify.VerifyNe(Invoke_o_fputwchar(L'\n'), 0ULL, "Invoke_o_fputwchar");
        static_cast<void>(Invokeperror("cbnt_pe"));
        static_cast<void>(Invoke_wperror(L"cbnt_wpe"));
        static_cast<void>(Invoke_o_wperror(L"cbnt_owpe"));

        // _popen / _wpopen / _pclose (+o)
        {
            FILE* p = Invoke_popen("cmd.exe /c echo POPEN_OK", "r").value();
            if (p == nullptr) return 70;
            char line[64]{};
            childVerify.VerifyNe(Invokefgets(line, sizeof(line), p), 0ULL, "Invokefgets");
            if (Invoke_pclose(p).value() != 0) return 71;
            if (std::strstr(line, "POPEN_OK") == nullptr) return 72;
        }
        {
            FILE* p = Invoke_o_popen("cmd.exe /c echo OPOPEN_OK", "r").value();
            if (p == nullptr) return 73;
            char line[64]{};
            childVerify.VerifyNe(Invokefgets(line, sizeof(line), p), 0ULL, "Invokefgets");
            childVerify.VerifyEq(Invoke_o_pclose(p), 0ULL, "_o__pclose[narrow]");
            if (std::strstr(line, "OPOPEN_OK") == nullptr) return 75;
        }
        {
            FILE* p = Invoke_wpopen(L"cmd.exe /c echo WPOPEN_OK", L"r").value();
            if (p == nullptr) return 76;
            char line[64]{};
            childVerify.VerifyNe(Invokefgets(line, sizeof(line), p), 0ULL, "Invokefgets");
            if (Invoke_pclose(p).value() != 0) return 77;
            if (std::strstr(line, "WPOPEN_OK") == nullptr) return 78;
        }
        {
            FILE* p = Invoke_o_wpopen(L"cmd.exe /c echo OWPOPEN_OK", L"r").value();
            if (p == nullptr) return 79;
            char line[64]{};
            childVerify.VerifyNe(Invokefgets(line, sizeof(line), p), 0ULL, "Invokefgets");
            childVerify.VerifyEq(Invoke_o_pclose(p), 0ULL, "_o__pclose[wide]");
            if (std::strstr(line, "OWPOPEN_OK") == nullptr) return 81;
        }
        // system / _wsystem (+o)
        if (Invokesystem("exit /b 0").value() != 0) return 82;
        if (Invoke_o_system("exit /b 0").value() != 0) return 83;
        if (Invoke_wsystem(L"exit /b 0").value() != 0) return 84;
        if (Invoke_o_wsystem(L"exit /b 0").value() != 0) return 85;

        // _rmtmp & _fcloseall (+o) at end of child
        childVerify.VerifyEq(Invoke_rmtmp(), 0ULL, "Invoke_rmtmp");
        childVerify.VerifyEq(Invoke_o_rmtmp(), 0ULL, "Invoke_o_rmtmp");
        childVerify.VerifyEq(Invoke_fcloseall(), 0ULL, "Invoke_fcloseall");
        childVerify.VerifyEq(Invoke_o_fcloseall(), 0ULL, "Invoke_o_fcloseall");
    }
    return childVerify.ExitCode();
}

int ChildUcrtThreads()
{
    g_threadWorkDone.store(0);
    {
        const auto h1 = Invoke_beginthread(
            std::bit_cast<void*>(&ChildBeginThreadProc), 0U, std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))).value();
        if (h1 == static_cast<std::size_t>(-1)) return 10;
        // _beginthread closes its handle automatically on thread exit, so poll atomic briefly
        for (int i = 0; i < 200 && g_threadWorkDone.load() < 1; ++i) ::Sleep(5U);
        const auto h2 = Invoke_o_beginthread(
            std::bit_cast<void*>(&ChildBeginThreadProc), 0U, std::bit_cast<void*>(static_cast<std::uintptr_t>(2U))).value();
        if (h2 == static_cast<std::size_t>(-1)) return 11;
        for (int i = 0; i < 200 && g_threadWorkDone.load() < 2; ++i) ::Sleep(5U);
    }
    {
        std::uint32_t tid = 0U;
        const auto h1 = Invoke_beginthreadex(
            nullptr, 0U, std::bit_cast<void*>(&ChildBeginThreadExProc),
            std::bit_cast<void*>(static_cast<std::uintptr_t>(1U)), 0U, &tid).value();
        if (h1 == 0U) return 12;
        HANDLE wh1 = std::bit_cast<HANDLE>(h1);
        ::WaitForSingleObject(wh1, 5000U);
        DWORD ec1 = 0U;
        ::GetExitCodeThread(wh1, &ec1);
        ::CloseHandle(wh1);
        if (ec1 != 77U) return 13;

        tid = 0U;
        const auto h2 = Invoke_o_beginthreadex(
            nullptr, 0U, std::bit_cast<void*>(&ChildBeginThreadExProc),
            std::bit_cast<void*>(static_cast<std::uintptr_t>(2U)), 0U, &tid).value();
        if (h2 == 0U) return 14;
        HANDLE wh2 = std::bit_cast<HANDLE>(h2);
        ::WaitForSingleObject(wh2, 5000U);
        DWORD ec2 = 0U;
        ::GetExitCodeThread(wh2, &ec2);
        ::CloseHandle(wh2);
        if (ec2 != 78U) return 15;
    }
    return (g_threadWorkDone.load() == 22) ? 0 : 16;
}

int ChildUcrtSpawnExec()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    // Ensure a hidden drive-directory entry (=C:=C:\) exists in the isolated child's environment block;
    // Windows 11 ucrtbase!construct_environment_block<char> scans forward for '=' without stopping at '\0\0'
    // when invoked with custom envp under runners (Python env=, pwsh, CI) that strip cmd.exe =C: entries.
    ::SetEnvironmentVariableW(L"=C:", L"C:\\");

    char selfA[MAX_PATH]{};
    wchar_t selfW[MAX_PATH]{};
    if (::GetModuleFileNameA(nullptr, selfA, MAX_PATH) == 0U ||
        ::GetModuleFileNameW(nullptr, selfW, MAX_PATH) == 0U)
    {
        return 10;
    }
    const char* argvA[3] = { selfA, "--child-exec=ucrt_noop", nullptr };
    const wchar_t* argvW[3] = { selfW, L"--child-exec=ucrt_noop", nullptr };
    const char* envA[2] = { "CBNT_SPAWN=1", nullptr };
    const wchar_t* envW[2] = { L"CBNT_SPAWN=1", nullptr };

    // Synchronous _P_WAIT (= 0) across all narrow & wide _spawn* (+o)
    childVerify.VerifyEq(Invoke_spawnv(_P_WAIT, selfA, argvA), 0ULL, "_spawnv[wait]");
    childVerify.VerifyEq(Invoke_o_spawnv(_P_WAIT, selfA, argvA), 0ULL, "_o__spawnv[wait]");
    if (Invoke_spawnve(_P_WAIT, selfA, argvA, envA).value() != 0) return 13;
    if (Invoke_o_spawnve(_P_WAIT, selfA, argvA, envA).value() != 0) return 14;
    if (Invoke_spawnvp(_P_WAIT, selfA, argvA).value() != 0) return 15;
    if (Invoke_o_spawnvp(_P_WAIT, selfA, argvA).value() != 0) return 16;
    if (Invoke_spawnvpe(_P_WAIT, selfA, argvA, envA).value() != 0) return 17;
    if (Invoke_o_spawnvpe(_P_WAIT, selfA, argvA, envA).value() != 0) return 18;

    if (Invoke_wspawnv(_P_WAIT, selfW, argvW).value() != 0) return 19;
    if (Invoke_o_wspawnv(_P_WAIT, selfW, argvW).value() != 0) return 20;
    if (Invoke_wspawnve(_P_WAIT, selfW, argvW, envW).value() != 0) return 21;
    if (Invoke_o_wspawnve(_P_WAIT, selfW, argvW, envW).value() != 0) return 22;
    if (Invoke_wspawnvp(_P_WAIT, selfW, argvW).value() != 0) return 23;
    if (Invoke_o_wspawnvp(_P_WAIT, selfW, argvW).value() != 0) return 24;
    if (Invoke_wspawnvpe(_P_WAIT, selfW, argvW, envW).value() != 0) return 25;
    if (Invoke_o_wspawnvpe(_P_WAIT, selfW, argvW, envW).value() != 0) return 26;

    childVerify.VerifyEq(Invoke_spawnl(_P_WAIT, selfA, selfA, "--child-exec=ucrt_noop", static_cast<const char*>(nullptr)), 0ULL, "_spawnl[wait]");
    childVerify.VerifyEq(Invoke_spawnle(_P_WAIT, selfA, selfA, "--child-exec=ucrt_noop", static_cast<const char*>(nullptr), envA), 0ULL, "_spawnle[wait]");
    childVerify.VerifyEq(Invoke_spawnlp(_P_WAIT, selfA, selfA, "--child-exec=ucrt_noop", static_cast<const char*>(nullptr)), 0ULL, "_spawnlp[wait]");
    childVerify.VerifyEq(Invoke_spawnlpe(_P_WAIT, selfA, selfA, "--child-exec=ucrt_noop", static_cast<const char*>(nullptr), envA), 0ULL, "_spawnlpe[wait]");
    childVerify.VerifyEq(Invoke_wspawnl(_P_WAIT, selfW, selfW, L"--child-exec=ucrt_noop", static_cast<const wchar_t*>(nullptr)), 0ULL, "_wspawnl[wait]");
    childVerify.VerifyEq(Invoke_wspawnle(_P_WAIT, selfW, selfW, L"--child-exec=ucrt_noop", static_cast<const wchar_t*>(nullptr), envW), 0ULL, "_wspawnle[wait]");
    childVerify.VerifyEq(Invoke_wspawnlp(_P_WAIT, selfW, selfW, L"--child-exec=ucrt_noop", static_cast<const wchar_t*>(nullptr)), 0ULL, "_wspawnlp[wait]");
    childVerify.VerifyEq(Invoke_wspawnlpe(_P_WAIT, selfW, selfW, L"--child-exec=ucrt_noop", static_cast<const wchar_t*>(nullptr), envW), 0ULL, "_wspawnlpe[wait]");

    // Async _P_NOWAIT (= 1) + _cwait / _o__cwait verifying exact child exit code 42
    {
        const char* argv42[3] = { selfA, "--child-exec=ucrt_exit_42", nullptr };
        const auto hp1Res = Invoke_spawnv(_P_NOWAIT, selfA, argv42);
        childVerify.VerifyNe(hp1Res, -1, "_spawnv[nowait]");
        const std::intptr_t hp1 = hp1Res.value_or(-1);
        if (hp1 == -1) return 35;
        std::int32_t st1 = 0;
        if (Invoke_cwait(&st1, hp1, 0).value() == -1 || st1 != 42) return 36;

        const auto hp2Res = Invoke_o_spawnv(_P_NOWAIT, selfA, argv42);
        childVerify.VerifyNe(hp2Res, -1, "_o__spawnv[nowait]");
        const std::intptr_t hp2 = hp2Res.value_or(-1);
        if (hp2 == -1) return 37;
        std::int32_t st2 = 0;
        if (Invoke_o_cwait(&st2, hp2, 0).value() == -1 || st2 != 42) return 38;
    }

    // All _exec* / _wexec* (+o) negative-path (missing binary returns -1 + ENOENT)
    {
        const char* badA = "Z:\\cbnt_nonexistent_exec_target_99999.exe";
        const wchar_t* badW = L"Z:\\cbnt_nonexistent_exec_target_99999.exe";
        const char* ba[2] = { badA, nullptr };
        const wchar_t* bw[2] = { badW, nullptr };
        childVerify.VerifyEq(Invoke_execv(badA, ba), -1, "_execv[missing]");
        if (Invoke_o_execv(badA, ba).value() != -1) return 41;
        if (Invoke_execve(badA, ba, envA).value() != -1) return 42;
        if (Invoke_o_execve(badA, ba, envA).value() != -1) return 43;
        if (Invoke_execvp(badA, ba).value() != -1) return 44;
        if (Invoke_o_execvp(badA, ba).value() != -1) return 45;
        if (Invoke_execvpe(badA, ba, envA).value() != -1) return 46;
        if (Invoke_o_execvpe(badA, ba, envA).value() != -1) return 47;
        if (Invoke_wexecv(badW, bw).value() != -1) return 48;
        if (Invoke_o_wexecv(badW, bw).value() != -1) return 49;
        if (Invoke_wexecve(badW, bw, envW).value() != -1) return 50;
        if (Invoke_o_wexecve(badW, bw, envW).value() != -1) return 51;
        if (Invoke_wexecvp(badW, bw).value() != -1) return 52;
        if (Invoke_o_wexecvp(badW, bw).value() != -1) return 53;
        if (Invoke_wexecvpe(badW, bw, envW).value() != -1) return 54;
        if (Invoke_o_wexecvpe(badW, bw, envW).value() != -1) return 55;
        childVerify.VerifyEq(Invoke_execl(badA, badA, static_cast<const char*>(nullptr)), -1, "_execl[missing]");
        childVerify.VerifyEq(Invoke_execle(badA, badA, static_cast<const char*>(nullptr), envA), -1, "_execle[missing]");
        childVerify.VerifyEq(Invoke_execlp(badA, badA, static_cast<const char*>(nullptr)), -1, "_execlp[missing]");
        childVerify.VerifyEq(Invoke_execlpe(badA, badA, static_cast<const char*>(nullptr), envA), -1, "_execlpe[missing]");
        childVerify.VerifyEq(Invoke_wexecl(badW, badW, static_cast<const wchar_t*>(nullptr)), -1, "_wexecl[missing]");
        childVerify.VerifyEq(Invoke_wexecle(badW, badW, static_cast<const wchar_t*>(nullptr), envW), -1, "_wexecle[missing]");
        childVerify.VerifyEq(Invoke_wexeclp(badW, badW, static_cast<const wchar_t*>(nullptr)), -1, "_wexeclp[missing]");
        childVerify.VerifyEq(Invoke_wexeclpe(badW, badW, static_cast<const wchar_t*>(nullptr), envW), -1, "_wexeclpe[missing]");
    }
    return childVerify.ExitCode();
}

const ChildSpecRegistrar kRegNoop("ucrt_noop", &ChildUcrtNoop);
const ChildSpecRegistrar kRegExit42("ucrt_exit_42", &ChildUcrtExit42);
const ChildSpecRegistrar kRegUnderExit43("ucrt__exit_43", &ChildUcrtUnderExit43);
const ChildSpecRegistrar kRegCapExit44("ucrt__Exit_44", &ChildUcrtCapExit44);
const ChildSpecRegistrar kRegQuickExit45("ucrt_quick_exit_45", &ChildUcrtQuickExit45);
const ChildSpecRegistrar kRegOExit46("ucrt_o_exit_46", &ChildUcrtOExit46);
const ChildSpecRegistrar kRegOUnderExit47("ucrt_o__exit_47", &ChildUcrtOUnderExit47);
const ChildSpecRegistrar kRegAbort("ucrt_abort", &ChildUcrtAbort);
const ChildSpecRegistrar kRegOAbort("ucrt_o_abort", &ChildUcrtOAbort);
const ChildSpecRegistrar kRegTerm("ucrt_terminate", &ChildUcrtTerminate);
const ChildSpecRegistrar kRegCexit("ucrt_cexit", &ChildCrtCleanup<false, false>);
const ChildSpecRegistrar kRegCexitReverse("ucrt_cexit_reverse", &ChildCrtCleanup<false, true>);
const ChildSpecRegistrar kRegBaseCexit("kb_cexit", &ChildCrtCleanup<true, false>);
const ChildSpecRegistrar kRegBaseCexitReverse("kb_cexit_reverse", &ChildCrtCleanup<true, true>);
const ChildSpecRegistrar kRegORaise("ucrt_o_raise_sigint", &ChildUcrtORaiseSigInt);
const ChildSpecRegistrar kRegExecvLive("ucrt_execv_live", &ChildUcrtExecvLive);
const ChildSpecRegistrar kRegEnvCwd("ucrt_env_cwd_state", &ChildUcrtEnvCwdState);
const ChildSpecRegistrar kRegThreads("ucrt_threads", &ChildUcrtThreads);
const ChildSpecRegistrar kRegSpawnExec("ucrt_spawn_exec", &ChildUcrtSpawnExec);

} // namespace

TEST(Func_UcrtBase_IoTimeAndChild, PureLeftoversDivFlagsLocaleAndRuntimeQueries)
{
    {
        const auto d = Invokediv(17, 5).value();
        EXPECT_EQ(d.quot, 3);
        EXPECT_EQ(d.rem, 2);
        const auto ld = Invokeldiv(23, 4).value();
        EXPECT_EQ(ld.quot, 5);
        EXPECT_EQ(ld.rem, 3);
        const auto lld = Invokelldiv(100LL, 9LL).value();
        EXPECT_EQ(lld.quot, 11LL);
        EXPECT_EQ(lld.rem, 1LL);
        const auto id = Invokeimaxdiv(100LL, 9LL).value();
        EXPECT_EQ(id.quot, 11LL);
        EXPECT_EQ(id.rem, 1LL);
    }
    EXPECT_NE(Invokeis_wctype(static_cast<std::uint16_t>(L'A'), _ALPHA).value(), 0);
    EXPECT_NE(Invoke_o_is_wctype(static_cast<std::uint16_t>(L'A'), _ALPHA).value(), 0);
    {
        wchar_t dst[16]{};
        EXPECT_EQ(Invokewmemcpy_s(dst, 16U, L"CbNt", 5U).value(), 0);
        EXPECT_STREQ(dst, L"CbNt");
        EXPECT_EQ(Invoke_o_wmemcpy_s(dst, 16U, L"Test", 5U).value(), 0);
        EXPECT_STREQ(dst, L"Test");
        EXPECT_EQ(Invokewmemmove_s(dst + 1U, 15U, dst, 4U).value(), 0);
        EXPECT_EQ(dst[1], L'T');
        EXPECT_EQ(Invoke_o_wmemmove_s(dst, 16U, L"Move", 5U).value(), 0);
        EXPECT_STREQ(dst, L"Move");
    }
    {
        std::uint32_t flg = 0U;
        EXPECT_EQ(Invokefegetexceptflag(&flg, FE_ALL_EXCEPT).value(), 0);
        EXPECT_EQ(Invokefesetexceptflag(&flg, FE_ALL_EXCEPT).value(), 0);
        EXPECT_GE(Invoke_fpe_flt_rounds().value(), 0);
        EXPECT_GE(Invoke_o_fpe_flt_rounds().value(), 0);
        static_cast<void>(Invoke_fpreset());
        static_cast<void>(Invoke_set_controlfp(0U, 0U));
    }
    {
        // _atodbl / _atoflt / _atoldbl (+ _l + _o_)
        _locale_t loc = Invoke_create_locale(0, "C").value();
        ASSERT_NE(loc, nullptr);
        char s1[] = "3.25";
        _CRT_DOUBLE dv{};
        EXPECT_EQ(Invoke_atodbl(&dv, s1).value(), 0);
        EXPECT_DOUBLE_EQ(dv.x, 3.25);
        dv.x = 0.0;
        EXPECT_EQ(Invoke_o_atodbl(&dv, s1).value(), 0);
        EXPECT_DOUBLE_EQ(dv.x, 3.25);
        _CRT_DOUBLE dvLocale{};
        EXPECT_EQ(Invoke_atodbl_l(&dvLocale, s1, loc).value(), 0);
        EXPECT_DOUBLE_EQ(dvLocale.x, 3.25);
        dvLocale.x = 0.0;
        EXPECT_EQ(Invoke_o_atodbl_l(&dvLocale, s1, loc).value(), 0);
        EXPECT_DOUBLE_EQ(dvLocale.x, 3.25);

        _CRT_FLOAT fv{};
        EXPECT_EQ(Invoke_atoflt(&fv, "2.5").value(), 0);
        EXPECT_FLOAT_EQ(fv.f, 2.5f);
        fv.f = 0.0f;
        EXPECT_EQ(Invoke_o_atoflt(&fv, "2.5").value(), 0);
        EXPECT_FLOAT_EQ(fv.f, 2.5f);
        _CRT_FLOAT fvLocale{};
        EXPECT_EQ(Invoke_atoflt_l(&fvLocale, "2.5", loc).value(), 0);
        EXPECT_FLOAT_EQ(fvLocale.f, 2.5f);
        fvLocale.f = 0.0f;
        EXPECT_EQ(Invoke_o_atoflt_l(&fvLocale, "2.5", loc).value(), 0);
        EXPECT_FLOAT_EQ(fvLocale.f, 2.5f);

        _LDOUBLE ldBuf{};
        EXPECT_EQ(Invoke_atoldbl(&ldBuf, s1).value(), 0);
        EXPECT_EQ(std::to_array(ldBuf.ld),
            (std::array<unsigned char, 10>{ 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0xD0U, 0U, 0x40U }));
        ldBuf = {};
        EXPECT_EQ(Invoke_o_atoldbl(&ldBuf, s1).value(), 0);
        EXPECT_EQ(std::to_array(ldBuf.ld),
            (std::array<unsigned char, 10>{ 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0xD0U, 0U, 0x40U }));
        ldBuf = {};
        EXPECT_EQ(Invoke_atoldbl_l(&ldBuf, s1, loc).value(), 0);
        EXPECT_EQ(std::to_array(ldBuf.ld),
            (std::array<unsigned char, 10>{ 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0xD0U, 0U, 0x40U }));
        ldBuf = {};
        EXPECT_EQ(Invoke_o_atoldbl_l(&ldBuf, s1, loc).value(), 0);
        EXPECT_EQ(std::to_array(ldBuf.ld),
            (std::array<unsigned char, 10>{ 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0xD0U, 0U, 0x40U }));

        // _mbstrlen / _mbstrnlen (+ _l + _o_)
        EXPECT_EQ(Invoke_mbstrlen("Hello").value(), 5U);
        EXPECT_EQ(Invoke_o_mbstrlen("Hello").value(), 5U);
        EXPECT_EQ(Invoke_mbstrlen_l("Hello", loc).value(), 5U);
        EXPECT_EQ(Invoke_o_mbstrlen_l("Hello", loc).value(), 5U);
        EXPECT_EQ(Invoke_mbstrnlen("Hello", 3U).value(), 3U);
        EXPECT_EQ(Invoke_o_mbstrnlen("Hello", 3U).value(), 3U);
        EXPECT_EQ(Invoke_mbstrnlen_l("Hello", 3U, loc).value(), 3U);
        EXPECT_EQ(Invoke_o_mbstrnlen_l("Hello", 3U, loc).value(), 3U);

        Invoke_free_locale(loc).value();
    }
    {
        std::uint16_t dw[4] = { 0x0000U, 0x0000U, 0x0000U, 0x3FF0U };
        CbNt::Testing::ExpectBoolTrue(Invoke_dnorm(dw), "Invoke_dnorm");
        CbNt::Testing::ExpectBoolTrue(Invoke_o_dnorm(dw), "Invoke_o_dnorm");
        std::uint16_t fw[2] = { 0x0000U, 0x3F80U };
        CbNt::Testing::ExpectBoolTrue(Invoke_fdnorm(fw), "Invoke_fdnorm");
    }
    {
        char outBuf[128]{};
        char* d1 = Invoke_unDName(
            outBuf, "?CbNtFn@@YAHXZ", static_cast<std::int32_t>(sizeof(outBuf)),
            std::bit_cast<void*>(&UndNameAlloc), std::bit_cast<void*>(&UndNameFree), 0U).value();
        ASSERT_NE(d1, nullptr);
        EXPECT_NE(std::strstr(d1, "CbNtFn"), nullptr);

        char outBuf2[128]{};
        char* d2 = Invoke_unDNameEx(
            outBuf2, "?CbNtFn@@YAHXZ", static_cast<std::int32_t>(sizeof(outBuf2)),
            std::bit_cast<void*>(&UndNameAlloc), std::bit_cast<void*>(&UndNameFree), nullptr, 0U).value();
        ASSERT_NE(d2, nullptr);
        EXPECT_NE(std::strstr(d2, "CbNtFn"), nullptr);
    }
    {
        EXPECT_FALSE(Invoke_uncaught_exception().value());
        EXPECT_EQ(Invoke_uncaught_exceptions().value(), 0);
        EXPECT_GT(Invoke_CxxQueryExceptionSize().value(), 0);
        EXPECT_NE(Invoke_current_exception().value(), nullptr);
        EXPECT_NE(Invoke_current_exception_context().value(), nullptr);
        EXPECT_NE(Invoke_processing_throw().value(), nullptr);
        EXPECT_NE(Invoke_pxcptinfoptrs().value(), nullptr);
        std::int32_t isWinRt = 0;
        CbNt::Testing::ExpectPtrNull(Invoke_GetPlatformExceptionInfo(&isWinRt), "Invoke_GetPlatformExceptionInfo");
#if !defined(_M_IX86)
        {
            const auto origIb = Invoke_GetImageBase();
            const auto origTb = Invoke_GetThrowImageBase();
            ASSERT_TRUE(origIb.has_value()) << "Invoke_GetImageBase[orig]";
            ASSERT_TRUE(origTb.has_value()) << "Invoke_GetThrowImageBase[orig]";
            const std::size_t probeBase = static_cast<std::size_t>(std::bit_cast<std::uintptr_t>(::GetModuleHandleW(nullptr)));
            ASSERT_NE(probeBase, std::size_t{ 0U });
            ASSERT_EQ(probeBase & 0xFFFU, std::size_t{ 0U });
            CbNt::Testing::ExpectVoidOk(Invoke_SetImageBase(probeBase), "Invoke_SetImageBase[probe]");
            CbNt::Testing::ExpectVoidOk(Invoke_SetThrowImageBase(probeBase), "Invoke_SetThrowImageBase[probe]");
            const auto ib = Invoke_GetImageBase();
            const auto tb = Invoke_GetThrowImageBase();
            ASSERT_TRUE(ib.has_value()) << "Invoke_GetImageBase[after_set]";
            ASSERT_TRUE(tb.has_value()) << "Invoke_GetThrowImageBase[after_set]";
            EXPECT_EQ(*ib, probeBase);
            EXPECT_EQ(*tb, probeBase);
            EXPECT_EQ(*ib & 0xFFFU, std::size_t{ 0U });
            EXPECT_EQ(*tb & 0xFFFU, std::size_t{ 0U });
            CbNt::Testing::ExpectVoidOk(Invoke_SetImageBase(*origIb), "Invoke_SetImageBase[restore]");
            CbNt::Testing::ExpectVoidOk(Invoke_SetThrowImageBase(*origTb), "Invoke_SetThrowImageBase[restore]");
        }
        EXPECT_GE(Invoke_get_FMA3_enable().value(), 0);
#endif
        EXPECT_GE(Invoke_get_printf_count_output().value(), 0);
        EXPECT_GE(Invoke_query_app_type().value(), 0);
        CbNt::Testing::ExpectPtrNull(Invoke_query_new_handler(), "Invoke_query_new_handler");
        EXPECT_GE(Invoke_query_new_mode().value(), 0);
        CbNt::Testing::ExpectValNe(Invoke_get_invalid_parameter_handler(), 0ULL, "Invoke_get_invalid_parameter_handler");
        CbNt::Testing::ExpectValNe(Invoke_o_get_invalid_parameter_handler(), 0ULL, "Invoke_o_get_invalid_parameter_handler");
        CbNt::Testing::ExpectPtrNull(Invoke_get_thread_local_invalid_parameter_handler(), "Invoke_get_thread_local_invalid_parameter_handler");
        CbNt::Testing::ExpectPtrNull(Invoke_o_get_thread_local_invalid_parameter_handler(), "Invoke_o_get_thread_local_invalid_parameter_handler");
        CbNt::Testing::ExpectPtrNull(Invoke_get_purecall_handler(), "Invoke_get_purecall_handler");
        CbNt::Testing::ExpectValNe(Invoke_get_terminate(), 0ULL, "Invoke_get_terminate");
        CbNt::Testing::ExpectValNe(Invoke_o_get_terminate(), 0ULL, "Invoke_o_get_terminate");
        CbNt::Testing::ExpectValNe(Invoke_get_unexpected(), 0ULL, "Invoke_get_unexpected");
        EXPECT_GE(Invoke_getmaxstdio().value(), 512);
        EXPECT_EQ(static_cast<DWORD>(Invoke_getpid().value()), ::GetCurrentProcessId());
        const int drv = Invoke_getdrive().value();
        EXPECT_GE(drv, 1);
        EXPECT_NE(Invoke_getdrives().value(), 0U);
        struct _diskfree_t df{};
        EXPECT_EQ(Invoke_getdiskfree(static_cast<std::uint32_t>(drv), &df).value(), 0U);
        EXPECT_GT(df.bytes_per_sector, 0U);
        EXPECT_EQ(Invoke_o_getdiskfree(static_cast<std::uint32_t>(drv), &df).value(), 0U);

        std::int32_t fm = 0;
        EXPECT_EQ(Invoke_get_fmode(&fm).value(), 0);
        EXPECT_EQ(Invoke_o_get_fmode(&fm).value(), 0);
        char* pgm = nullptr;
        EXPECT_EQ(Invoke_get_pgmptr(&pgm).value(), 0);
        EXPECT_NE(pgm, nullptr);
        EXPECT_EQ(Invoke_o_get_pgmptr(&pgm).value(), 0);
        wchar_t* wpgm = nullptr;
        const int wpgmRc1 = Invoke_get_wpgmptr(&wpgm).value();
        EXPECT_TRUE(wpgmRc1 == 0 || wpgmRc1 == EINVAL);
        const int wpgmRc2 = Invoke_o_get_wpgmptr(&wpgm).value();
        EXPECT_TRUE(wpgmRc2 == 0 || wpgmRc2 == EINVAL);
        EXPECT_NE(Invoke_get_narrow_winmain_command_line().value(), nullptr);
        EXPECT_NE(Invoke_o_get_narrow_winmain_command_line().value(), nullptr);
        EXPECT_NE(Invoke_get_wide_winmain_command_line().value(), nullptr);
        EXPECT_NE(Invoke_o_get_wide_winmain_command_line().value(), nullptr);
        EXPECT_NE(Invoke_get_initial_narrow_environment().value(), nullptr);
        EXPECT_NE(Invoke_o_get_initial_narrow_environment().value(), nullptr);
        CbNt::Testing::ExpectValNe(Invoke_get_initial_wide_environment(), 0ULL, "Invoke_get_initial_wide_environment");
        CbNt::Testing::ExpectValNe(Invoke_o_get_initial_wide_environment(), 0ULL, "Invoke_o_get_initial_wide_environment");
        wchar_t* osEnv = Invoke_dcrt_get_wide_environment_from_os().value();
        ASSERT_NE(osEnv, nullptr);
        static_cast<void>(Invokefree(osEnv));
    }
    {
        EXPECT_NE(Invoke_p_argc().value(), nullptr);
        EXPECT_NE(Invoke_o_p_argc().value(), nullptr);
        EXPECT_NE(Invoke_p_argv().value(), nullptr);
        EXPECT_NE(Invoke_o_p_argv().value(), nullptr);
        EXPECT_NE(Invoke_p_wargv().value(), nullptr);
        EXPECT_NE(Invoke_o_p_wargv().value(), nullptr);
        EXPECT_NE(Invoke_p_acmdln().value(), nullptr);
        EXPECT_NE(Invoke_o_p_acmdln().value(), nullptr);
        EXPECT_NE(Invoke_p_commode().value(), nullptr);
        EXPECT_NE(Invoke_o_p_commode().value(), nullptr);
        EXPECT_NE(Invoke_p_environ().value(), nullptr);
        EXPECT_NE(Invoke_o_p_environ().value(), nullptr);
        EXPECT_NE(Invoke_p_fmode().value(), nullptr);
        EXPECT_NE(Invoke_o_p_fmode().value(), nullptr);
        EXPECT_NE(Invoke_p_mbcasemap().value(), nullptr);
        EXPECT_NE(Invoke_o_p_mbcasemap().value(), nullptr);
        EXPECT_NE(Invoke_p_mbctype().value(), nullptr);
        EXPECT_NE(Invoke_o_p_mbctype().value(), nullptr);
        EXPECT_NE(Invoke_p_pgmptr().value(), nullptr);
        EXPECT_NE(Invoke_o_p_pgmptr().value(), nullptr);
        EXPECT_NE(Invoke_p_wcmdln().value(), nullptr);
        EXPECT_NE(Invoke_o_p_wcmdln().value(), nullptr);
        EXPECT_NE(Invoke_p_wenviron().value(), nullptr);
        EXPECT_NE(Invoke_o_p_wenviron().value(), nullptr);
        EXPECT_NE(Invoke_p_wpgmptr().value(), nullptr);
        EXPECT_NE(Invoke_o_p_wpgmptr().value(), nullptr);
        EXPECT_NE(Invoke_pctype_func().value(), nullptr);
        EXPECT_NE(Invoke_o_pctype_func().value(), nullptr);
        EXPECT_NE(Invoke_pwctype_func().value(), nullptr);
        EXPECT_NE(Invoke_o_pwctype_func().value(), nullptr);
        EXPECT_NE(Invoke_acrt_iob_func(1U).value(), nullptr);
        EXPECT_NE(Invoke_o_acrt_iob_func(1U).value(), nullptr);
    }
    {
        struct StdExData
        {
            const char* what;
            bool doFree;
        };
        const StdExData src{ "CbNtEx", true };
        StdExData dst1{ nullptr, false };
        static_cast<void>(Invoke_std_exception_copy(&src, &dst1));
        ASSERT_NE(dst1.what, nullptr);
        EXPECT_STREQ(dst1.what, "CbNtEx");
        static_cast<void>(Invoke_std_exception_destroy(&dst1));
        EXPECT_EQ(dst1.what, nullptr);

        StdExData dst2{ nullptr, false };
        static_cast<void>(Invoke_o_std_exception_copy(&src, &dst2));
        ASSERT_NE(dst2.what, nullptr);
        EXPECT_STREQ(dst2.what, "CbNtEx");
        static_cast<void>(Invoke_o_std_exception_destroy(&dst2));

        struct FakeTypeInfo
        {
            void* undecorated;
            char decorated[16];
        };
        FakeTypeInfo tiA{ nullptr, ".H" };
        FakeTypeInfo tiB{ nullptr, ".H" };
        FakeTypeInfo tiC{ nullptr, ".N" };
        EXPECT_EQ(Invoke_std_type_info_compare(&tiA, &tiB).value(), 0);
        EXPECT_NE(Invoke_std_type_info_compare(&tiA, &tiC).value(), 0);
        EXPECT_EQ(Invoke_std_type_info_hash(&tiA).value(), Invoke_std_type_info_hash(&tiB).value());
        alignas(16) SLIST_HEADER listHead{};
        ::InitializeSListHead(&listHead);
        const char* tn = Invoke_std_type_info_name(&tiA, &listHead).value();
        ASSERT_NE(tn, nullptr);
        EXPECT_STREQ(tn, "int");
        static_cast<void>(Invoke_std_type_info_destroy_list(&listHead));

        FakeTypeInfo tiD{ nullptr, ".N" };
        alignas(16) SLIST_HEADER listHead2{};
        ::InitializeSListHead(&listHead2);
        const char* tn2 = Invoke_o_std_type_info_name(&tiD, &listHead2).value();
        ASSERT_NE(tn2, nullptr);
        EXPECT_STREQ(tn2, "double");
        static_cast<void>(Invoke_o_std_type_info_destroy_list(&listHead2));
    }
    {
        static_cast<void>(Invoke_lock_locales());
        static_cast<void>(Invoke_unlock_locales());
        _HEAPINFO hi{};
        hi._pentry = nullptr;
        const int hw = Invoke_heapwalk(&hi).value();
        EXPECT_TRUE(hw == _HEAPOK || hw == _HEAPEND || hw == _HEAPEMPTY || hw == _HEAPBADBEGIN);
        static_cast<void>(Invoke_sleep(1U));
        static_cast<void>(Invoke_o_sleep(1U));

        // Onexit tables (+o)
        g_onexitCount.store(0);
        _onexit_table_t tbl{};
        EXPECT_EQ(Invoke_initialize_onexit_table(&tbl).value(), 0);
        EXPECT_EQ(Invoke_register_onexit_function(&tbl, std::bit_cast<void*>(&OnExitTestCallback)).value(), 0);
        EXPECT_EQ(Invoke_execute_onexit_table(&tbl).value(), 0);
        EXPECT_EQ(g_onexitCount.load(), 1);

        _onexit_table_t tbl2{};
        EXPECT_EQ(Invoke_o_initialize_onexit_table(&tbl2).value(), 0);
        EXPECT_EQ(Invoke_o_register_onexit_function(&tbl2, std::bit_cast<void*>(&OnExitTestCallback)).value(), 0);
        EXPECT_EQ(Invoke_o_execute_onexit_table(&tbl2).value(), 0);
        EXPECT_EQ(g_onexitCount.load(), 2);

        // _initterm / _initterm_e
        g_inittermCount.store(0);
        using VoidFn = void(__cdecl*)() noexcept;
        using ErrFn = int(__cdecl*)() noexcept;
        VoidFn vtab[2] = { &InitTermVoidCb, nullptr };
        static_cast<void>(Invoke_initterm(&vtab[0], &vtab[2]));
        ErrFn etab[2] = { &InitTermErrCb, nullptr };
        EXPECT_EQ(Invoke_initterm_e(&etab[0], &etab[2]).value(), 0);
        EXPECT_EQ(g_inittermCount.load(), 2);

        // _loaddll / _getdllprocaddr / _unloaddll (+o)
        char dllName[] = "kernel32.dll";
        char procName[] = "GetCurrentProcessId";
        const std::intptr_t hMod = Invoke_loaddll(dllName).value();
        ASSERT_NE(hMod, 0);
        EXPECT_NE(Invoke_getdllprocaddr(hMod, procName, -1).value(), nullptr);
        EXPECT_EQ(Invoke_unloaddll(hMod).value(), 0);

        const std::intptr_t hMod2 = Invoke_o_loaddll(dllName).value();
        ASSERT_NE(hMod2, 0);
        EXPECT_NE(Invoke_o_getdllprocaddr(hMod2, procName, -1).value(), nullptr);
        EXPECT_EQ(Invoke_o_unloaddll(hMod2).value(), 0);
    }
}

TEST(Func_UcrtBase_IoTimeAndChild, StdioStreamsCommonPrintfScanfAndTempFiles)
{
    ScopedHandleLeakGuard leakGuard;
    ScopedTempDir dir(L"cbnt_stdio");
    ASSERT_TRUE(dir.Valid());
    const std::wstring f1W = dir.ChildPath(L"stream1.dat");
    const std::string f1A = WideToAnsi(f1W);
    const std::wstring f2W = dir.ChildPath(L"stream2.dat");
    const std::string f2A = WideToAnsi(f2W);

    // Core narrow & wide fopen/fopen_s/_fsopen/freopen/fclose/fwrite/fread/fseek/ftell/fgetpos/fsetpos (+_nolock +_o_)
    {
        FILE* fp = Invokefopen(f1A.c_str(), "w+b").value();
        ASSERT_NE(fp, nullptr);
        char vbuf[256]{};
        EXPECT_EQ(Invokesetvbuf(fp, vbuf, _IOFBF, sizeof(vbuf)).value(), 0);
        EXPECT_EQ(Invoke_o_setvbuf(fp, vbuf, _IOFBF, sizeof(vbuf)).value(), 0);
        static_cast<void>(Invokesetbuf(fp, nullptr));
        static_cast<void>(Invoke_o_setbuf(fp, nullptr));

        const char payload[] = "AlphaBeta123";
        EXPECT_EQ(Invokefwrite(payload, 1U, 12U, fp).value(), 12U);
        EXPECT_EQ(Invoke_o_fwrite("!", 1U, 1U, fp).value(), 1U);
        EXPECT_EQ(Invoke_fwrite_nolock("?", 1U, 1U, fp).value(), 1U);
        EXPECT_EQ(Invoke_o_fwrite_nolock("#", 1U, 1U, fp).value(), 1U);
        EXPECT_EQ(Invokefflush(fp).value(), 0);
        EXPECT_EQ(Invoke_o_fflush(fp).value(), 0);
        EXPECT_EQ(Invoke_fflush_nolock(fp).value(), 0);
        EXPECT_EQ(Invoke_o_fflush_nolock(fp).value(), 0);
        EXPECT_GE(Invoke_flushall().value(), 0);
        EXPECT_GE(Invoke_o_flushall().value(), 0);

        EXPECT_EQ(Invokeftell(fp).value(), 15);
        EXPECT_EQ(Invoke_o_ftell(fp).value(), 15);
        EXPECT_EQ(Invoke_ftell_nolock(fp).value(), 15);
        EXPECT_EQ(Invoke_o_ftell_nolock(fp).value(), 15);
        EXPECT_EQ(Invoke_ftelli64(fp).value(), 15LL);
        EXPECT_EQ(Invoke_o_ftelli64(fp).value(), 15LL);
        EXPECT_EQ(Invoke_ftelli64_nolock(fp).value(), 15LL);
        EXPECT_EQ(Invoke_o_ftelli64_nolock(fp).value(), 15LL);

        std::int64_t pos = 0LL;
        EXPECT_EQ(Invokefgetpos(fp, &pos).value(), 0);
        EXPECT_EQ(pos, 15LL);
        EXPECT_EQ(Invoke_o_fgetpos(fp, &pos).value(), 0);

        static_cast<void>(Invokerewind(fp));
        static_cast<void>(Invoke_o_rewind(fp));
        EXPECT_EQ(Invokefseek(fp, 5, SEEK_SET).value(), 0);
        EXPECT_EQ(Invoke_o_fseek(fp, 5, SEEK_SET).value(), 0);
        EXPECT_EQ(Invoke_fseek_nolock(fp, 0, SEEK_SET).value(), 0);
        EXPECT_EQ(Invoke_o_fseek_nolock(fp, 0, SEEK_SET).value(), 0);
        EXPECT_EQ(Invoke_fseeki64(fp, 0LL, SEEK_SET).value(), 0);
        EXPECT_EQ(Invoke_o_fseeki64(fp, 0LL, SEEK_SET).value(), 0);
        EXPECT_EQ(Invoke_fseeki64_nolock(fp, 0LL, SEEK_SET).value(), 0);
        EXPECT_EQ(Invoke_o_fseeki64_nolock(fp, 0LL, SEEK_SET).value(), 0);
        pos = 0LL;
        EXPECT_EQ(Invokefsetpos(fp, &pos).value(), 0);
        EXPECT_EQ(Invoke_o_fsetpos(fp, &pos).value(), 0);

        char rb[32]{};
        EXPECT_EQ(Invokefread(rb, 1U, 5U, fp).value(), 5U);
        EXPECT_EQ(std::memcmp(rb, "Alpha", 5U), 0);
        EXPECT_EQ(Invoke_o_fread(rb, 1U, 4U, fp).value(), 4U);
        EXPECT_EQ(std::memcmp(rb, "Beta", 4U), 0);
        EXPECT_EQ(Invokefread_s(rb, sizeof(rb), 1U, 3U, fp).value(), 3U);
        EXPECT_EQ(std::memcmp(rb, "123", 3U), 0);
        EXPECT_EQ(Invoke_o_fread_s(rb, sizeof(rb), 1U, 1U, fp).value(), 1U);
        EXPECT_EQ(rb[0], '!');
        EXPECT_EQ(Invoke_fread_nolock(rb, 1U, 1U, fp).value(), 1U);
        EXPECT_EQ(rb[0], '?');
        EXPECT_EQ(Invoke_o_fread_nolock(rb, 1U, 1U, fp).value(), 1U);
        EXPECT_EQ(rb[0], '#');
        EXPECT_EQ(Invoke_fseeki64(fp, 0LL, SEEK_SET).value(), 0);
        EXPECT_EQ(Invoke_fread_nolock_s(rb, sizeof(rb), 1U, 5U, fp).value(), 5U);
        EXPECT_EQ(Invoke_o_fread_nolock_s(rb, sizeof(rb), 1U, 4U, fp).value(), 4U);

        // Lock/unlock, fileno, buffer pointers, eof, ferror, clearerr (+o)
        static_cast<void>(Invoke_lock_file(fp));
        static_cast<void>(Invoke_unlock_file(fp));
        static_cast<void>(Invoke_o_lock_file(fp));
        static_cast<void>(Invoke_o_unlock_file(fp));
        EXPECT_GE(Invoke_fileno(fp).value(), 0);
        EXPECT_GE(Invoke_o_fileno(fp).value(), 0);
        {
            char** b1 = nullptr;
            char** b2 = nullptr;
            std::int32_t* b3 = nullptr;
            EXPECT_EQ(Invoke_get_stream_buffer_pointers(fp, &b1, &b2, &b3).value(), 0);
            EXPECT_EQ(Invoke_o_get_stream_buffer_pointers(fp, &b1, &b2, &b3).value(), 0);
        }
        EXPECT_EQ(Invokefeof(fp).value(), 0);
        EXPECT_EQ(Invoke_o_feof(fp).value(), 0);
        EXPECT_EQ(Invokeferror(fp).value(), 0);
        EXPECT_EQ(Invoke_o_ferror(fp).value(), 0);
        static_cast<void>(Invokeclearerr(fp));
        static_cast<void>(Invoke_o_clearerr(fp));
        EXPECT_EQ(Invokeclearerr_s(fp).value(), 0);
        EXPECT_EQ(Invoke_o_clearerr_s(fp).value(), 0);
        EXPECT_EQ(Invokefclose(fp).value(), 0);
    }

    // Character, word & line I/O (narrow & wide, locked & nolock, +_o_)
    {
        FILE* fp = Invoke_o_fopen(f1A.c_str(), "w+b").value();
        ASSERT_NE(fp, nullptr);
        EXPECT_EQ(Invokefputc('A', fp).value(), 'A');
        EXPECT_EQ(Invoke_o_fputc('B', fp).value(), 'B');
        EXPECT_EQ(Invoke_fputc_nolock('C', fp).value(), 'C');
        EXPECT_EQ(Invoke_o_fputc_nolock('D', fp).value(), 'D');
        EXPECT_EQ(Invokeputc('E', fp).value(), 'E');
        EXPECT_EQ(Invoke_o_putc('F', fp).value(), 'F');
        EXPECT_EQ(Invoke_putc_nolock('G', fp).value(), 'G');
        EXPECT_EQ(Invoke_o_putc_nolock('H', fp).value(), 'H');
        EXPECT_EQ(Invoke_putw(0x11223344, fp).value(), 0x11223344);
        EXPECT_EQ(Invoke_o_putw(0x55667788, fp).value(), 0x55667788);
        EXPECT_GE(Invokefputs("Line1\n", fp).value(), 0);
        EXPECT_GE(Invoke_o_fputs("Line2\n", fp).value(), 0);

        static_cast<void>(Invokerewind(fp));
        EXPECT_EQ(Invokefgetc(fp).value(), 'A');
        EXPECT_EQ(Invokeungetc('Z', fp).value(), 'Z');
        EXPECT_EQ(Invoke_o_fgetc(fp).value(), 'Z');
        EXPECT_EQ(Invoke_o_ungetc('Q', fp).value(), 'Q');
        EXPECT_EQ(Invoke_fgetc_nolock(fp).value(), 'Q');
        EXPECT_EQ(Invoke_ungetc_nolock('R', fp).value(), 'R');
        EXPECT_EQ(Invoke_o_fgetc_nolock(fp).value(), 'R');
        EXPECT_EQ(Invoke_o_ungetc_nolock('S', fp).value(), 'S');
        EXPECT_EQ(Invokegetc(fp).value(), 'S');
        EXPECT_EQ(Invoke_o_getc(fp).value(), 'B');
        EXPECT_EQ(Invoke_getc_nolock(fp).value(), 'C');
        EXPECT_EQ(Invoke_o_getc_nolock(fp).value(), 'D');
        EXPECT_EQ(Invokefseek(fp, 8, SEEK_SET).value(), 0);
        EXPECT_EQ(Invoke_getw(fp).value(), 0x11223344);
        EXPECT_EQ(Invoke_o_getw(fp).value(), 0x55667788);
        char ln[32]{};
        ASSERT_NE(Invokefgets(ln, sizeof(ln), fp).value(), nullptr);
        EXPECT_STREQ(ln, "Line1\n");
        ASSERT_NE(Invoke_o_fgets(ln, sizeof(ln), fp).value(), nullptr);
        EXPECT_STREQ(ln, "Line2\n");
        EXPECT_EQ(Invoke_o_fclose(fp).value(), 0);
    }

    // Wide char & wide line I/O + all open/reopen/close variants (+_o_)
    {
        FILE* fp = Invoke_wfopen(f2W.c_str(), L"w+").value();
        ASSERT_NE(fp, nullptr);
        EXPECT_EQ(Invokefputwc(L'a', fp).value(), static_cast<std::uint16_t>(L'a'));
        EXPECT_EQ(Invoke_o_fputwc(L'b', fp).value(), static_cast<std::uint16_t>(L'b'));
        EXPECT_EQ(Invoke_fputwc_nolock(L'c', fp).value(), static_cast<std::uint16_t>(L'c'));
        EXPECT_EQ(Invoke_o_fputwc_nolock(L'd', fp).value(), static_cast<std::uint16_t>(L'd'));
        EXPECT_EQ(Invokeputwc(L'e', fp).value(), static_cast<std::uint16_t>(L'e'));
        EXPECT_EQ(Invoke_o_putwc(L'f', fp).value(), static_cast<std::uint16_t>(L'f'));
        EXPECT_EQ(Invoke_putwc_nolock(L'g', fp).value(), static_cast<std::uint16_t>(L'g'));
        EXPECT_EQ(Invoke_o_putwc_nolock(L'h', fp).value(), static_cast<std::uint16_t>(L'h'));
        EXPECT_GE(Invokefputws(L"WL1\n", fp).value(), 0);
        EXPECT_GE(Invoke_o_fputws(L"WL2\n", fp).value(), 0);

        static_cast<void>(Invokerewind(fp));
        EXPECT_EQ(Invokefgetwc(fp).value(), static_cast<std::uint16_t>(L'a'));
        EXPECT_EQ(Invokeungetwc(static_cast<std::uint16_t>(L'z'), fp).value(), static_cast<std::uint16_t>(L'z'));
        EXPECT_EQ(Invoke_o_fgetwc(fp).value(), static_cast<std::uint16_t>(L'z'));
        EXPECT_EQ(Invoke_o_ungetwc(static_cast<std::uint16_t>(L'y'), fp).value(), static_cast<std::uint16_t>(L'y'));
        EXPECT_EQ(Invoke_fgetwc_nolock(fp).value(), static_cast<std::uint16_t>(L'y'));
        EXPECT_EQ(Invoke_ungetwc_nolock(static_cast<std::uint16_t>(L'x'), fp).value(), static_cast<std::uint16_t>(L'x'));
        EXPECT_EQ(Invoke_o_fgetwc_nolock(fp).value(), static_cast<std::uint16_t>(L'x'));
        EXPECT_EQ(Invoke_o_ungetwc_nolock(static_cast<std::uint16_t>(L'w'), fp).value(), static_cast<std::uint16_t>(L'w'));
        EXPECT_EQ(Invokegetwc(fp).value(), static_cast<std::uint16_t>(L'w'));
        EXPECT_EQ(Invoke_o_getwc(fp).value(), static_cast<std::uint16_t>(L'b'));
        EXPECT_EQ(Invoke_getwc_nolock(fp).value(), static_cast<std::uint16_t>(L'c'));
        EXPECT_EQ(Invoke_o_getwc_nolock(fp).value(), static_cast<std::uint16_t>(L'd'));
        EXPECT_EQ(Invokefgetwc(fp).value(), static_cast<std::uint16_t>(L'e'));
        EXPECT_EQ(Invokefgetwc(fp).value(), static_cast<std::uint16_t>(L'f'));
        EXPECT_EQ(Invokefgetwc(fp).value(), static_cast<std::uint16_t>(L'g'));
        EXPECT_EQ(Invokefgetwc(fp).value(), static_cast<std::uint16_t>(L'h'));
        wchar_t wln[32]{};
        ASSERT_NE(Invokefgetws(wln, 32, fp).value(), nullptr);
        EXPECT_STREQ(wln, L"WL1\n");
        ASSERT_NE(Invoke_o_fgetws(wln, 32, fp).value(), nullptr);
        EXPECT_STREQ(wln, L"WL2\n");
        EXPECT_EQ(Invoke_fclose_nolock(fp).value(), 0);
    }

    // All remaining open/reopen/fsopen variants (+_o_)
    {
        FILE* fp = nullptr;
        EXPECT_EQ(Invokefopen_s(&fp, f1A.c_str(), "rb").value(), 0); ASSERT_NE(fp, nullptr);
        fp = Invokefreopen(f2A.c_str(), "rb", fp).value(); ASSERT_NE(fp, nullptr);
        fp = Invoke_o_freopen(f1A.c_str(), "rb", fp).value(); ASSERT_NE(fp, nullptr);
        FILE* fp2 = nullptr;
        EXPECT_EQ(Invokefreopen_s(&fp2, f2A.c_str(), "rb", fp).value(), 0); ASSERT_NE(fp2, nullptr);
        EXPECT_EQ(Invoke_o_freopen_s(&fp, f1A.c_str(), "rb", fp2).value(), 0); ASSERT_NE(fp, nullptr);
        fp = Invoke_wfreopen(f2W.c_str(), L"rb", fp).value(); ASSERT_NE(fp, nullptr);
        fp = Invoke_o_wfreopen(f1W.c_str(), L"rb", fp).value(); ASSERT_NE(fp, nullptr);
        EXPECT_EQ(Invoke_wfreopen_s(&fp2, f2W.c_str(), L"rb", fp).value(), 0); ASSERT_NE(fp2, nullptr);
        EXPECT_EQ(Invoke_o_wfreopen_s(&fp, f1W.c_str(), L"rb", fp2).value(), 0); ASSERT_NE(fp, nullptr);
        EXPECT_EQ(Invoke_o_fclose_nolock(fp).value(), 0);

        EXPECT_EQ(Invoke_o_fopen_s(&fp, f1A.c_str(), "rb").value(), 0); ASSERT_NE(fp, nullptr); CbNt::Testing::ExpectValEq(Invokefclose(fp), 0ULL, "Invokefclose");
        fp = Invoke_o_wfopen(f1W.c_str(), L"rb").value(); ASSERT_NE(fp, nullptr); CbNt::Testing::ExpectValEq(Invokefclose(fp), 0ULL, "Invokefclose");
        EXPECT_EQ(Invoke_wfopen_s(&fp, f1W.c_str(), L"rb").value(), 0); ASSERT_NE(fp, nullptr); CbNt::Testing::ExpectValEq(Invokefclose(fp), 0ULL, "Invokefclose");
        EXPECT_EQ(Invoke_o_wfopen_s(&fp, f1W.c_str(), L"rb").value(), 0); ASSERT_NE(fp, nullptr); CbNt::Testing::ExpectValEq(Invokefclose(fp), 0ULL, "Invokefclose");
        fp = Invoke_fsopen(f1A.c_str(), "rb", _SH_DENYNO).value(); ASSERT_NE(fp, nullptr); CbNt::Testing::ExpectValEq(Invokefclose(fp), 0ULL, "Invokefclose");
        fp = Invoke_o_fsopen(f1A.c_str(), "rb", _SH_DENYNO).value(); ASSERT_NE(fp, nullptr); CbNt::Testing::ExpectValEq(Invokefclose(fp), 0ULL, "Invokefclose");
        fp = Invoke_wfsopen(f1W.c_str(), L"rb", _SH_DENYNO).value(); ASSERT_NE(fp, nullptr); CbNt::Testing::ExpectValEq(Invokefclose(fp), 0ULL, "Invokefclose");
        fp = Invoke_o_wfsopen(f1W.c_str(), L"rb", _SH_DENYNO).value(); ASSERT_NE(fp, nullptr); CbNt::Testing::ExpectValEq(Invokefclose(fp), 0ULL, "Invokefclose");
    }

    // ALL 36 __stdio_common_v* (+_o_) with genuine va_list formatting and scanning!
    {
        char buf[64]{};
        EXPECT_EQ(CallVsprintfA(&Invoke_stdio_common_vsprintf, 0ULL, buf, sizeof(buf), "V=%d:%s", nullptr, 42, "ok"), 7);
        EXPECT_STREQ(buf, "V=42:ok");
        EXPECT_EQ(CallVsprintfA(&Invoke_o_stdio_common_vsprintf, 0ULL, buf, sizeof(buf), "V=%d:%s", nullptr, 43, "ok"), 7);
        EXPECT_STREQ(buf, "V=43:ok");
        EXPECT_EQ(CallVsprintfA(&Invoke_stdio_common_vsprintf_s, 0ULL, buf, sizeof(buf), "S=%d", nullptr, 9), 3);
        EXPECT_STREQ(buf, "S=9");
        EXPECT_EQ(CallVsprintfA(&Invoke_o_stdio_common_vsprintf_s, 0ULL, buf, sizeof(buf), "S=%d", nullptr, 8), 3);
        EXPECT_STREQ(buf, "S=8");
        EXPECT_EQ(CallVsprintfA(&Invoke_stdio_common_vsprintf_p, 0ULL, buf, sizeof(buf), "%2$s=%1$d", nullptr, 7, "P"), 3);
        EXPECT_STREQ(buf, "P=7");
        EXPECT_EQ(CallVsprintfA(&Invoke_o_stdio_common_vsprintf_p, 0ULL, buf, sizeof(buf), "%2$s=%1$d", nullptr, 6, "P"), 3);
        EXPECT_STREQ(buf, "P=6");
        EXPECT_EQ(CallVsnprintfSA(&Invoke_stdio_common_vsnprintf_s, 0ULL, buf, sizeof(buf), 16U, "N=%d", nullptr, 55), 4);
        EXPECT_STREQ(buf, "N=55");
        EXPECT_EQ(CallVsnprintfSA(&Invoke_o_stdio_common_vsnprintf_s, 0ULL, buf, sizeof(buf), 16U, "N=%d", nullptr, 56), 4);
        EXPECT_STREQ(buf, "N=56");
        int s1 = 0;
        int s2 = 0;
        EXPECT_EQ(CallVsscanfA(&Invoke_stdio_common_vsscanf, 0ULL, "17 29", 5U, "%d %d", nullptr, &s1, &s2), 2);
        EXPECT_EQ(s1, 17);
        EXPECT_EQ(s2, 29);
        s1 = 0; s2 = 0;
        EXPECT_EQ(CallVsscanfA(&Invoke_o_stdio_common_vsscanf, 0ULL, "31 41", 5U, "%d %d", nullptr, &s1, &s2), 2);
        EXPECT_EQ(s1, 31);
        EXPECT_EQ(s2, 41);

        wchar_t wbuf[64]{};
        EXPECT_EQ(CallVswprintfW(&Invoke_stdio_common_vswprintf, 0ULL, wbuf, 64U, L"W=%d:%ls", nullptr, 12, L"hi"), 7);
        EXPECT_STREQ(wbuf, L"W=12:hi");
        EXPECT_EQ(CallVswprintfW(&Invoke_o_stdio_common_vswprintf, 0ULL, wbuf, 64U, L"W=%d:%ls", nullptr, 13, L"hi"), 7);
        EXPECT_STREQ(wbuf, L"W=13:hi");
        EXPECT_EQ(CallVswprintfW(&Invoke_stdio_common_vswprintf_s, 0ULL, wbuf, 64U, L"WS=%d", nullptr, 4), 4);
        EXPECT_STREQ(wbuf, L"WS=4");
        EXPECT_EQ(CallVswprintfW(&Invoke_o_stdio_common_vswprintf_s, 0ULL, wbuf, 64U, L"WS=%d", nullptr, 5), 4);
        EXPECT_STREQ(wbuf, L"WS=5");
        EXPECT_EQ(CallVswprintfW(&Invoke_stdio_common_vswprintf_p, 0ULL, wbuf, 64U, L"%2$ls=%1$d", nullptr, 3, L"Q"), 3);
        EXPECT_STREQ(wbuf, L"Q=3");
        EXPECT_EQ(CallVswprintfW(&Invoke_o_stdio_common_vswprintf_p, 0ULL, wbuf, 64U, L"%2$ls=%1$d", nullptr, 2, L"Q"), 3);
        EXPECT_STREQ(wbuf, L"Q=2");
        EXPECT_EQ(CallVsnwprintfSW(&Invoke_stdio_common_vsnwprintf_s, 0ULL, wbuf, 64U, 16U, L"WN=%d", nullptr, 88), 5);
        EXPECT_STREQ(wbuf, L"WN=88");
        EXPECT_EQ(CallVsnwprintfSW(&Invoke_o_stdio_common_vsnwprintf_s, 0ULL, wbuf, 64U, 16U, L"WN=%d", nullptr, 89), 5);
        EXPECT_STREQ(wbuf, L"WN=89");
        s1 = 0; s2 = 0;
        EXPECT_EQ(CallVswscanfW(&Invoke_stdio_common_vswscanf, 0ULL, L"101 202", 7U, L"%d %d", nullptr, &s1, &s2), 2);
        EXPECT_EQ(s1, 101);
        EXPECT_EQ(s2, 202);
        s1 = 0; s2 = 0;
        EXPECT_EQ(CallVswscanfW(&Invoke_o_stdio_common_vswscanf, 0ULL, L"303 404", 7U, L"%d %d", nullptr, &s1, &s2), 2);
        EXPECT_EQ(s1, 303);
        EXPECT_EQ(s2, 404);

        // File printf/scanf common variants (narrow + wide + _o_)
        const std::string fmtA = WideToAnsi(dir.ChildPath(L"fmt_a.txt"));
        FILE* fa = Invokefopen(fmtA.c_str(), "w+").value();
        ASSERT_NE(fa, nullptr);
        EXPECT_GT(CallVfprintfA(&Invoke_stdio_common_vfprintf, 0ULL, fa, "%d ", nullptr, 11), 0);
        EXPECT_GT(CallVfprintfA(&Invoke_o_stdio_common_vfprintf, 0ULL, fa, "%d ", nullptr, 22), 0);
        EXPECT_GT(CallVfprintfA(&Invoke_stdio_common_vfprintf_s, 0ULL, fa, "%d ", nullptr, 33), 0);
        EXPECT_GT(CallVfprintfA(&Invoke_o_stdio_common_vfprintf_s, 0ULL, fa, "%d ", nullptr, 44), 0);
        EXPECT_GT(CallVfprintfA(&Invoke_stdio_common_vfprintf_p, 0ULL, fa, "%1$d ", nullptr, 55), 0);
        EXPECT_GT(CallVfprintfA(&Invoke_o_stdio_common_vfprintf_p, 0ULL, fa, "%1$d", nullptr, 66), 0);
        static_cast<void>(Invokerewind(fa));
        int v1 = 0, v2 = 0, v3 = 0, v4 = 0, v5 = 0, v6 = 0;
        EXPECT_EQ(CallVfprintfA(&Invoke_stdio_common_vfscanf, 0ULL, fa, "%d %d %d", nullptr, &v1, &v2, &v3), 3);
        EXPECT_EQ(CallVfprintfA(&Invoke_o_stdio_common_vfscanf, 0ULL, fa, "%d %d %d", nullptr, &v4, &v5, &v6), 3);
        EXPECT_EQ(v1, 11); EXPECT_EQ(v2, 22); EXPECT_EQ(v3, 33);
        EXPECT_EQ(v4, 44); EXPECT_EQ(v5, 55); EXPECT_EQ(v6, 66);
        CbNt::Testing::ExpectValEq(Invokefclose(fa), 0ULL, "Invokefclose");

        const std::wstring fmtW = dir.ChildPath(L"fmt_w.txt");
        FILE* fw = Invoke_wfopen(fmtW.c_str(), L"w+").value();
        ASSERT_NE(fw, nullptr);
        EXPECT_GT(CallVfwprintfW(&Invoke_stdio_common_vfwprintf, 0ULL, fw, L"%d ", nullptr, 10), 0);
        EXPECT_GT(CallVfwprintfW(&Invoke_o_stdio_common_vfwprintf, 0ULL, fw, L"%d ", nullptr, 20), 0);
        EXPECT_GT(CallVfwprintfW(&Invoke_stdio_common_vfwprintf_s, 0ULL, fw, L"%d ", nullptr, 30), 0);
        EXPECT_GT(CallVfwprintfW(&Invoke_o_stdio_common_vfwprintf_s, 0ULL, fw, L"%d ", nullptr, 40), 0);
        EXPECT_GT(CallVfwprintfW(&Invoke_stdio_common_vfwprintf_p, 0ULL, fw, L"%1$d ", nullptr, 50), 0);
        EXPECT_GT(CallVfwprintfW(&Invoke_o_stdio_common_vfwprintf_p, 0ULL, fw, L"%1$d", nullptr, 60), 0);
        static_cast<void>(Invokerewind(fw));
        v1 = v2 = v3 = v4 = v5 = v6 = 0;
        EXPECT_EQ(CallVfwprintfW(&Invoke_stdio_common_vfwscanf, 0ULL, fw, L"%d %d %d", nullptr, &v1, &v2, &v3), 3);
        EXPECT_EQ(CallVfwprintfW(&Invoke_o_stdio_common_vfwscanf, 0ULL, fw, L"%d %d %d", nullptr, &v4, &v5, &v6), 3);
        EXPECT_EQ(v1, 10); EXPECT_EQ(v2, 20); EXPECT_EQ(v3, 30);
        EXPECT_EQ(v4, 40); EXPECT_EQ(v5, 50); EXPECT_EQ(v6, 60);
        CbNt::Testing::ExpectValEq(Invokefclose(fw), 0ULL, "Invokefclose");
    }

    // Temp file/name helpers (+_o_)
    {
        if (FILE* tf = Invoketmpfile().value(); tf != nullptr)
        {
            CbNt::Testing::ExpectValEq(Invokefclose(tf), 0ULL, "Invokefclose");
        }
        {
            FILE* tf = nullptr;
            if (Invoketmpfile_s(&tf).value() == 0 && tf != nullptr) CbNt::Testing::ExpectValEq(Invokefclose(tf), 0ULL, "Invokefclose");
        }
        {
            FILE* tf = nullptr;
            if (Invoke_o_tmpfile_s(&tf).value() == 0 && tf != nullptr) CbNt::Testing::ExpectValEq(Invokefclose(tf), 0ULL, "Invokefclose");
        }
        char tnBuf[L_tmpnam_s]{};
        EXPECT_NE(Invoketmpnam(tnBuf).value(), nullptr);
        EXPECT_EQ(Invoketmpnam_s(tnBuf, sizeof(tnBuf)).value(), 0);
        EXPECT_EQ(Invoke_o_tmpnam_s(tnBuf, sizeof(tnBuf)).value(), 0);
        wchar_t wtnBuf[L_tmpnam_s]{};
        EXPECT_NE(Invoke_wtmpnam(wtnBuf).value(), nullptr);
        EXPECT_EQ(Invoke_wtmpnam_s(wtnBuf, L_tmpnam_s).value(), 0);
        EXPECT_EQ(Invoke_o_wtmpnam_s(wtnBuf, L_tmpnam_s).value(), 0);

        const std::string dA = WideToAnsi(dir.Path());
        char* tna = Invoke_tempnam(dA.c_str(), "cb").value();
        ASSERT_NE(tna, nullptr);
        static_cast<void>(Invokefree(tna));
        wchar_t* tnw = Invoke_wtempnam(dir.Path().c_str(), L"cb").value();
        ASSERT_NE(tnw, nullptr);
        static_cast<void>(Invokefree(tnw));

        {
            std::string t1 = dA + "\\mkXXXXXX";
            EXPECT_NE(Invoke_mktemp(t1.data()).value(), nullptr);
            std::string t2 = dA + "\\m2XXXXXX";
            EXPECT_NE(Invoke_o_mktemp(t2.data()).value(), nullptr);
            std::string t3 = dA + "\\m3XXXXXX";
            EXPECT_EQ(Invoke_mktemp_s(t3.data(), t3.size() + 1U).value(), 0);
            std::string t4 = dA + "\\m4XXXXXX";
            EXPECT_EQ(Invoke_o_mktemp_s(t4.data(), t4.size() + 1U).value(), 0);
        }
        {
            std::wstring w1 = dir.Path() + L"\\wkXXXXXX";
            EXPECT_NE(Invoke_wmktemp(w1.data()).value(), nullptr);
            std::wstring w2 = dir.Path() + L"\\w2XXXXXX";
            EXPECT_NE(Invoke_o_wmktemp(w2.data()).value(), nullptr);
            std::wstring w3 = dir.Path() + L"\\w3XXXXXX";
            EXPECT_EQ(Invoke_wmktemp_s(w3.data(), w3.size() + 1U).value(), 0);
            std::wstring w4 = dir.Path() + L"\\w4XXXXXX";
            EXPECT_EQ(Invoke_o_wmktemp_s(w4.data(), w4.size() + 1U).value(), 0);
        }
    }
    EXPECT_LE(leakGuard.DeltaHandles(), 2);
}

TEST(Func_UcrtBase_IoTimeAndChild, PosixFileDescriptorsStatFsPathAndFind)
{
    ScopedTempDir dir(L"cbnt_posix");
    ASSERT_TRUE(dir.Valid());
    const std::wstring fW = dir.ChildPath(L"fdtest.bin");
    const std::string fA = WideToAnsi(fW);

    // _open, _wopen, _creat, _wcreat, _sopen, _wsopen, _sopen_s, _wsopen_s, _sopen_dispatch, _wsopen_dispatch, _close (+o)
    {
        const int fd = Invoke_open(fA.c_str(), _O_CREAT | _O_RDWR | _O_BINARY | _O_TRUNC, _S_IREAD | _S_IWRITE).value();
        ASSERT_GE(fd, 0);
        EXPECT_EQ(Invoke_write(fd, "0123456789", 10U).value(), 10);
        EXPECT_EQ(Invoke_o_write(fd, "ABCDEF", 6U).value(), 6);
        EXPECT_EQ(Invoke_commit(fd).value(), 0);
        EXPECT_EQ(Invoke_o_commit(fd).value(), 0);
        EXPECT_EQ(Invoke_tell(fd).value(), 16);
        EXPECT_EQ(Invoke_o_tell(fd).value(), 16);
        EXPECT_EQ(Invoke_telli64(fd).value(), 16LL);
        EXPECT_EQ(Invoke_o_telli64(fd).value(), 16LL);
        EXPECT_EQ(Invoke_filelength(fd).value(), 16);
        EXPECT_EQ(Invoke_o_filelength(fd).value(), 16);
        EXPECT_EQ(Invoke_filelengthi64(fd).value(), 16LL);
        EXPECT_EQ(Invoke_o_filelengthi64(fd).value(), 16LL);
        EXPECT_EQ(Invoke_eof(fd).value(), 1);
        EXPECT_EQ(Invoke_o_eof(fd).value(), 1);
        EXPECT_EQ(Invoke_isatty(fd).value(), 0);
        EXPECT_EQ(Invoke_o_isatty(fd).value(), 0);
        EXPECT_NE(Invoke_setmode(fd, _O_BINARY).value(), -1);
        EXPECT_NE(Invoke_o_setmode(fd, _O_BINARY).value(), -1);

        EXPECT_EQ(Invoke_lseek(fd, 0, SEEK_SET).value(), 0);
        EXPECT_EQ(Invoke_o_lseek(fd, 0, SEEK_SET).value(), 0);
        EXPECT_EQ(Invoke_lseeki64(fd, 0LL, SEEK_SET).value(), 0LL);
        EXPECT_EQ(Invoke_o_lseeki64(fd, 0LL, SEEK_SET).value(), 0LL);

        char rb[20]{};
        EXPECT_EQ(Invoke_read(fd, rb, 10U).value(), 10);
        EXPECT_EQ(std::memcmp(rb, "0123456789", 10U), 0);
        EXPECT_EQ(Invoke_o_read(fd, rb + 10, 6U).value(), 6);
        EXPECT_EQ(std::memcmp(rb + 10, "ABCDEF", 6U), 0);

        // _locking (+o)
        EXPECT_EQ(Invoke_lseek(fd, 0, SEEK_SET).value(), 0);
        EXPECT_EQ(Invoke_locking(fd, _LK_NBLCK, 4).value(), 0);
        EXPECT_EQ(Invoke_locking(fd, _LK_UNLCK, 4).value(), 0);
        EXPECT_EQ(Invoke_o_locking(fd, _LK_NBLCK, 4).value(), 0);
        EXPECT_EQ(Invoke_o_locking(fd, _LK_UNLCK, 4).value(), 0);

        // _chsize / _chsize_s (+o)
        EXPECT_EQ(Invoke_chsize(fd, 12).value(), 0);
        EXPECT_EQ(Invoke_o_chsize(fd, 14).value(), 0);
        EXPECT_EQ(Invoke_chsize_s(fd, 15LL).value(), 0);
        EXPECT_EQ(Invoke_o_chsize_s(fd, 16LL).value(), 0);

        // _fstat* & _futime* (+o)
        struct _stat32 s32{};
        struct _stat32i64 s3264{};
        struct _stat64 s64{};
        struct _stat64i32 s6432{};
        EXPECT_EQ(Invoke_fstat32(fd, &s32).value(), 0);
        EXPECT_EQ(Invoke_o_fstat32(fd, &s32).value(), 0);
        EXPECT_EQ(s32.st_size, 16);
        EXPECT_EQ(Invoke_fstat32i64(fd, &s3264).value(), 0);
        EXPECT_EQ(Invoke_o_fstat32i64(fd, &s3264).value(), 0);
        EXPECT_EQ(Invoke_fstat64(fd, &s64).value(), 0);
        EXPECT_EQ(Invoke_o_fstat64(fd, &s64).value(), 0);
        EXPECT_EQ(Invoke_fstat64i32(fd, &s6432).value(), 0);
        EXPECT_EQ(Invoke_o_fstat64i32(fd, &s6432).value(), 0);

        EXPECT_EQ(Invoke_futime32(fd, nullptr).value(), 0);
        EXPECT_EQ(Invoke_o_futime32(fd, nullptr).value(), 0);
        EXPECT_EQ(Invoke_futime64(fd, nullptr).value(), 0);
        EXPECT_EQ(Invoke_o_futime64(fd, nullptr).value(), 0);

        // _dup, _dup2, _get_osfhandle, _open_osfhandle, _fdopen, _wfdopen (+o)
        const int d1 = Invoke_dup(fd).value(); ASSERT_GE(d1, 0);
        const int d2 = Invoke_o_dup(fd).value(); ASSERT_GE(d2, 0);
        EXPECT_EQ(Invoke_dup2(fd, d1).value(), 0);
        EXPECT_EQ(Invoke_o_dup2(fd, d2).value(), 0);
        EXPECT_NE(Invoke_get_osfhandle(fd).value(), -1);
        EXPECT_NE(Invoke_o_get_osfhandle(fd).value(), -1);

        FILE* fdp1 = Invoke_fdopen(d1, "rb").value(); ASSERT_NE(fdp1, nullptr); CbNt::Testing::ExpectValEq(Invokefclose(fdp1), 0ULL, "Invokefclose");
        FILE* fdp2 = Invoke_o_fdopen(d2, "rb").value(); ASSERT_NE(fdp2, nullptr); CbNt::Testing::ExpectValEq(Invokefclose(fdp2), 0ULL, "Invokefclose");
        const int d3 = Invoke_dup(fd).value(); ASSERT_GE(d3, 0);
        const int d4 = Invoke_dup(fd).value(); ASSERT_GE(d4, 0);
        FILE* wfdp1 = Invoke_wfdopen(d3, L"rb").value(); ASSERT_NE(wfdp1, nullptr); CbNt::Testing::ExpectValEq(Invokefclose(wfdp1), 0ULL, "Invokefclose");
        FILE* wfdp2 = Invoke_o_wfdopen(d4, L"rb").value(); ASSERT_NE(wfdp2, nullptr); CbNt::Testing::ExpectValEq(Invokefclose(wfdp2), 0ULL, "Invokefclose");

        // _open_osfhandle (+o) on duplicated Win32 handles
        HANDLE rawH = std::bit_cast<HANDLE>(Invoke_get_osfhandle(fd).value());
        HANDLE dupH1 = nullptr;
        HANDLE dupH2 = nullptr;
        ASSERT_NE(::DuplicateHandle(::GetCurrentProcess(), rawH, ::GetCurrentProcess(), &dupH1, 0U, FALSE, DUPLICATE_SAME_ACCESS), 0);
        ASSERT_NE(::DuplicateHandle(::GetCurrentProcess(), rawH, ::GetCurrentProcess(), &dupH2, 0U, FALSE, DUPLICATE_SAME_ACCESS), 0);
        const int ofd1 = Invoke_open_osfhandle(std::bit_cast<std::intptr_t>(dupH1), _O_RDONLY).value();
        ASSERT_GE(ofd1, 0);
        EXPECT_EQ(Invoke_close(ofd1).value(), 0);
        const int ofd2 = Invoke_o_open_osfhandle(std::bit_cast<std::intptr_t>(dupH2), _O_RDONLY).value();
        ASSERT_GE(ofd2, 0);
        EXPECT_EQ(Invoke_o_close(ofd2).value(), 0);

        EXPECT_EQ(Invoke_close(fd).value(), 0);
    }

    // Remaining open/creat/sopen/pipe variants (+o)
    {
        const int wfd = Invoke_wopen(fW.c_str(), _O_RDONLY | _O_BINARY, 0).value();
        ASSERT_GE(wfd, 0); CbNt::Testing::ExpectValEq(Invoke_close(wfd), 0ULL, "Invoke_close");

        const std::string cA = WideToAnsi(dir.ChildPath(L"cr_a.bin"));
        const std::wstring cW = dir.ChildPath(L"cr_w.bin");
        int cf = Invoke_creat(cA.c_str(), _S_IREAD | _S_IWRITE).value(); ASSERT_GE(cf, 0); CbNt::Testing::ExpectValEq(Invoke_close(cf), 0ULL, "Invoke_close");
        cf = Invoke_o_creat(cA.c_str(), _S_IREAD | _S_IWRITE).value(); ASSERT_GE(cf, 0); CbNt::Testing::ExpectValEq(Invoke_close(cf), 0ULL, "Invoke_close");
        cf = Invoke_wcreat(cW.c_str(), _S_IREAD | _S_IWRITE).value(); ASSERT_GE(cf, 0); CbNt::Testing::ExpectValEq(Invoke_close(cf), 0ULL, "Invoke_close");
        cf = Invoke_o_wcreat(cW.c_str(), _S_IREAD | _S_IWRITE).value(); ASSERT_GE(cf, 0); CbNt::Testing::ExpectValEq(Invoke_close(cf), 0ULL, "Invoke_close");

        cf = Invoke_sopen(cA.c_str(), _O_RDONLY | _O_BINARY, _SH_DENYNO, 0).value(); ASSERT_GE(cf, 0); CbNt::Testing::ExpectValEq(Invoke_close(cf), 0ULL, "Invoke_close");
        cf = Invoke_o_sopen(cA.c_str(), _O_RDONLY | _O_BINARY, _SH_DENYNO, 0).value(); ASSERT_GE(cf, 0); CbNt::Testing::ExpectValEq(Invoke_close(cf), 0ULL, "Invoke_close");
        cf = Invoke_wsopen(cW.c_str(), _O_RDONLY | _O_BINARY, _SH_DENYNO, 0).value(); ASSERT_GE(cf, 0); CbNt::Testing::ExpectValEq(Invoke_close(cf), 0ULL, "Invoke_close");
        EXPECT_EQ(Invoke_sopen_s(&cf, cA.c_str(), _O_RDONLY | _O_BINARY, _SH_DENYNO, _S_IREAD).value(), 0); CbNt::Testing::ExpectValEq(Invoke_close(cf), 0ULL, "Invoke_close");
        EXPECT_EQ(Invoke_o_sopen_s(&cf, cA.c_str(), _O_RDONLY | _O_BINARY, _SH_DENYNO, _S_IREAD).value(), 0); CbNt::Testing::ExpectValEq(Invoke_close(cf), 0ULL, "Invoke_close");
        EXPECT_EQ(Invoke_wsopen_s(&cf, cW.c_str(), _O_RDONLY | _O_BINARY, _SH_DENYNO, _S_IREAD).value(), 0); CbNt::Testing::ExpectValEq(Invoke_close(cf), 0ULL, "Invoke_close");
        EXPECT_EQ(Invoke_o_wsopen_s(&cf, cW.c_str(), _O_RDONLY | _O_BINARY, _SH_DENYNO, _S_IREAD).value(), 0); CbNt::Testing::ExpectValEq(Invoke_close(cf), 0ULL, "Invoke_close");
        EXPECT_EQ(Invoke_sopen_dispatch(cA.c_str(), _O_RDONLY | _O_BINARY, _SH_DENYNO, _S_IREAD, &cf, 1).value(), 0); CbNt::Testing::ExpectValEq(Invoke_close(cf), 0ULL, "Invoke_close");
        EXPECT_EQ(Invoke_o_sopen_dispatch(cA.c_str(), _O_RDONLY | _O_BINARY, _SH_DENYNO, _S_IREAD, &cf, 1).value(), 0); CbNt::Testing::ExpectValEq(Invoke_close(cf), 0ULL, "Invoke_close");
        EXPECT_EQ(Invoke_wsopen_dispatch(cW.c_str(), _O_RDONLY | _O_BINARY, _SH_DENYNO, _S_IREAD, &cf, 1).value(), 0); CbNt::Testing::ExpectValEq(Invoke_close(cf), 0ULL, "Invoke_close");
        EXPECT_EQ(Invoke_o_wsopen_dispatch(cW.c_str(), _O_RDONLY | _O_BINARY, _SH_DENYNO, _S_IREAD, &cf, 1).value(), 0); CbNt::Testing::ExpectValEq(Invoke_close(cf), 0ULL, "Invoke_close");

        // _pipe (+o)
        std::int32_t pfds[2] = { -1, -1 };
        EXPECT_EQ(Invoke_pipe(pfds, 256U, _O_BINARY).value(), 0);
        EXPECT_EQ(Invoke_write(pfds[1], "PIP", 3U).value(), 3);
        char pb[4]{};
        EXPECT_EQ(Invoke_read(pfds[0], pb, 3U).value(), 3);
        EXPECT_EQ(std::memcmp(pb, "PIP", 3U), 0);
        CbNt::Testing::ExpectValEq(Invoke_close(pfds[0]), 0ULL, "Invoke_close");
        CbNt::Testing::ExpectValEq(Invoke_close(pfds[1]), 0ULL, "Invoke_close");

        EXPECT_EQ(Invoke_o_pipe(pfds, 256U, _O_BINARY).value(), 0);
        CbNt::Testing::ExpectValEq(Invoke_close(pfds[0]), 0ULL, "Invoke_close");
        CbNt::Testing::ExpectValEq(Invoke_close(pfds[1]), 0ULL, "Invoke_close");
    }

    // Stat / Access / Chmod / Utime / Mkdir / Rmdir / Rename / Unlink / Remove (+o)
    {
        EXPECT_EQ(Invoke_access(fA.c_str(), 0).value(), 0);
        EXPECT_EQ(Invoke_o_access(fA.c_str(), 0).value(), 0);
        EXPECT_EQ(Invoke_access_s(fA.c_str(), 0).value(), 0);
        EXPECT_EQ(Invoke_o_access_s(fA.c_str(), 0).value(), 0);
        EXPECT_EQ(Invoke_waccess(fW.c_str(), 0).value(), 0);
        EXPECT_EQ(Invoke_o_waccess(fW.c_str(), 0).value(), 0);
        EXPECT_EQ(Invoke_waccess_s(fW.c_str(), 0).value(), 0);
        EXPECT_EQ(Invoke_o_waccess_s(fW.c_str(), 0).value(), 0);

        EXPECT_EQ(Invoke_chmod(fA.c_str(), _S_IREAD | _S_IWRITE).value(), 0);
        EXPECT_EQ(Invoke_o_chmod(fA.c_str(), _S_IREAD | _S_IWRITE).value(), 0);
        EXPECT_EQ(Invoke_wchmod(fW.c_str(), _S_IREAD | _S_IWRITE).value(), 0);
        EXPECT_EQ(Invoke_o_wchmod(fW.c_str(), _S_IREAD | _S_IWRITE).value(), 0);

        struct _stat32 s32{};
        struct _stat32i64 s3264{};
        struct _stat64 s64{};
        struct _stat64i32 s6432{};
        EXPECT_EQ(Invoke_stat32(fA.c_str(), &s32).value(), 0);
        EXPECT_EQ(Invoke_o_stat32(fA.c_str(), &s32).value(), 0);
        EXPECT_EQ(Invoke_stat32i64(fA.c_str(), &s3264).value(), 0);
        EXPECT_EQ(Invoke_o_stat32i64(fA.c_str(), &s3264).value(), 0);
        EXPECT_EQ(Invoke_stat64(fA.c_str(), &s64).value(), 0);
        EXPECT_EQ(Invoke_o_stat64(fA.c_str(), &s64).value(), 0);
        EXPECT_EQ(Invoke_stat64i32(fA.c_str(), &s6432).value(), 0);
        EXPECT_EQ(Invoke_o_stat64i32(fA.c_str(), &s6432).value(), 0);
        EXPECT_EQ(Invoke_wstat32(fW.c_str(), &s32).value(), 0);
        EXPECT_EQ(Invoke_o_wstat32(fW.c_str(), &s32).value(), 0);
        EXPECT_EQ(Invoke_wstat32i64(fW.c_str(), &s3264).value(), 0);
        EXPECT_EQ(Invoke_o_wstat32i64(fW.c_str(), &s3264).value(), 0);
        EXPECT_EQ(Invoke_wstat64(fW.c_str(), &s64).value(), 0);
        EXPECT_EQ(Invoke_o_wstat64(fW.c_str(), &s64).value(), 0);
        EXPECT_EQ(Invoke_wstat64i32(fW.c_str(), &s6432).value(), 0);
        EXPECT_EQ(Invoke_o_wstat64i32(fW.c_str(), &s6432).value(), 0);

        EXPECT_EQ(Invoke_utime32(fA.c_str(), nullptr).value(), 0);
        EXPECT_EQ(Invoke_o_utime32(fA.c_str(), nullptr).value(), 0);
        EXPECT_EQ(Invoke_utime64(fA.c_str(), nullptr).value(), 0);
        EXPECT_EQ(Invoke_o_utime64(fA.c_str(), nullptr).value(), 0);
        EXPECT_EQ(Invoke_wutime32(fW.c_str(), nullptr).value(), 0);
        EXPECT_EQ(Invoke_o_wutime32(fW.c_str(), nullptr).value(), 0);
        EXPECT_EQ(Invoke_wutime64(fW.c_str(), nullptr).value(), 0);
        EXPECT_EQ(Invoke_o_wutime64(fW.c_str(), nullptr).value(), 0);

        const std::string subA1 = WideToAnsi(dir.ChildPath(L"subA1"));
        const std::string subA2 = WideToAnsi(dir.ChildPath(L"subA2"));
        const std::wstring subW1 = dir.ChildPath(L"subW1");
        const std::wstring subW2 = dir.ChildPath(L"subW2");
        EXPECT_EQ(Invoke_mkdir(subA1.c_str()).value(), 0);
        EXPECT_EQ(Invoke_rmdir(subA1.c_str()).value(), 0);
        EXPECT_EQ(Invoke_o_mkdir(subA2.c_str()).value(), 0);
        EXPECT_EQ(Invoke_o_rmdir(subA2.c_str()).value(), 0);
        EXPECT_EQ(Invoke_wmkdir(subW1.c_str()).value(), 0);
        EXPECT_EQ(Invoke_wrmdir(subW1.c_str()).value(), 0);
        EXPECT_EQ(Invoke_o_wmkdir(subW2.c_str()).value(), 0);
        EXPECT_EQ(Invoke_o_wrmdir(subW2.c_str()).value(), 0);

        // rename / _wrename / _unlink / _wunlink / remove / _wremove (+o)
        const std::string rn1 = WideToAnsi(dir.ChildPath(L"rn1.dat"));
        const std::string rn2 = WideToAnsi(dir.ChildPath(L"rn2.dat"));
        const std::wstring wrn1 = dir.ChildPath(L"rn2.dat");
        const std::wstring wrn2 = dir.ChildPath(L"rn3.dat");
        EXPECT_EQ(Invokerename(fA.c_str(), rn1.c_str()).value(), 0);
        EXPECT_EQ(Invoke_o_rename(rn1.c_str(), rn2.c_str()).value(), 0);
        EXPECT_EQ(Invoke_wrename(wrn1.c_str(), wrn2.c_str()).value(), 0);
        EXPECT_EQ(Invoke_o_wrename(wrn2.c_str(), fW.c_str()).value(), 0);

        ScopedTempFile u1(dir, L"u1.tmp", "x");
        ScopedTempFile u2(dir, L"u2.tmp", "x");
        ScopedTempFile u3(dir, L"u3.tmp", "x");
        ScopedTempFile u4(dir, L"u4.tmp", "x");
        ScopedTempFile r1(dir, L"r1.tmp", "x");
        ScopedTempFile r2(dir, L"r2.tmp", "x");
        ScopedTempFile r3(dir, L"r3.tmp", "x");
        ScopedTempFile r4(dir, L"r4.tmp", "x");
        EXPECT_EQ(Invoke_unlink(u1.PathAnsi().c_str()).value(), 0);
        EXPECT_EQ(Invoke_o_unlink(u2.PathAnsi().c_str()).value(), 0);
        EXPECT_EQ(Invoke_wunlink(u3.Path().c_str()).value(), 0);
        EXPECT_EQ(Invoke_o_wunlink(u4.Path().c_str()).value(), 0);
        EXPECT_EQ(Invokeremove(r1.PathAnsi().c_str()).value(), 0);
        EXPECT_EQ(Invoke_o_remove(r2.PathAnsi().c_str()).value(), 0);
        EXPECT_EQ(Invoke_wremove(r3.Path().c_str()).value(), 0);
        EXPECT_EQ(Invoke_o_wremove(r4.Path().c_str()).value(), 0);
    }

    // Path split/make/fullpath (+o)
    {
        char drv[16]{}, d[256]{}, fn[256]{}, ext[64]{}, out[512]{};
        static_cast<void>(Invoke_splitpath("C:\\Dir\\file.txt", drv, d, fn, ext));
        EXPECT_STREQ(drv, "C:"); EXPECT_STREQ(fn, "file"); EXPECT_STREQ(ext, ".txt");
        static_cast<void>(Invoke_o_splitpath("C:\\Dir\\file.txt", drv, d, fn, ext));
        EXPECT_EQ(Invoke_splitpath_s("C:\\Dir\\file.txt", drv, 16U, d, 256U, fn, 256U, ext, 64U).value(), 0);
        EXPECT_EQ(Invoke_o_splitpath_s("C:\\Dir\\file.txt", drv, 16U, d, 256U, fn, 256U, ext, 64U).value(), 0);
        static_cast<void>(Invoke_makepath(out, "C:", "\\Dir\\", "file", ".txt"));
        EXPECT_STREQ(out, "C:\\Dir\\file.txt");
        static_cast<void>(Invoke_o_makepath(out, "C:", "\\Dir\\", "file", ".txt"));
        EXPECT_EQ(Invoke_makepath_s(out, sizeof(out), "C:", "\\Dir\\", "file", ".txt").value(), 0);
        EXPECT_EQ(Invoke_o_makepath_s(out, sizeof(out), "C:", "\\Dir\\", "file", ".txt").value(), 0);
        EXPECT_NE(Invoke_fullpath(out, ".", sizeof(out)).value(), nullptr);
        EXPECT_NE(Invoke_o_fullpath(out, ".", sizeof(out)).value(), nullptr);

        wchar_t wdrv[16]{}, wd[256]{}, wfn[256]{}, wext[64]{}, wout[512]{};
        static_cast<void>(Invoke_wsplitpath(L"C:\\Dir\\file.txt", wdrv, wd, wfn, wext));
        EXPECT_STREQ(wdrv, L"C:"); EXPECT_STREQ(wfn, L"file"); EXPECT_STREQ(wext, L".txt");
        static_cast<void>(Invoke_o_wsplitpath(L"C:\\Dir\\file.txt", wdrv, wd, wfn, wext));
        EXPECT_EQ(Invoke_wsplitpath_s(L"C:\\Dir\\file.txt", wdrv, 16U, wd, 256U, wfn, 256U, wext, 64U).value(), 0);
        EXPECT_EQ(Invoke_o_wsplitpath_s(L"C:\\Dir\\file.txt", wdrv, 16U, wd, 256U, wfn, 256U, wext, 64U).value(), 0);
        static_cast<void>(Invoke_wmakepath(wout, L"C:", L"\\Dir\\", L"file", L".txt"));
        EXPECT_STREQ(wout, L"C:\\Dir\\file.txt");
        static_cast<void>(Invoke_o_wmakepath(wout, L"C:", L"\\Dir\\", L"file", L".txt"));
        EXPECT_EQ(Invoke_wmakepath_s(wout, 512U, L"C:", L"\\Dir\\", L"file", L".txt").value(), 0);
        EXPECT_EQ(Invoke_o_wmakepath_s(wout, 512U, L"C:", L"\\Dir\\", L"file", L".txt").value(), 0);
        EXPECT_NE(Invoke_wfullpath(wout, L".", 512U).value(), nullptr);
        EXPECT_NE(Invoke_o_wfullpath(wout, L".", 512U).value(), nullptr);
    }

    // All 16 _findfirst*/_findnext*/_wfindfirst*/_wfindnext* + _findclose (+o)
    {
        const std::string patA = WideToAnsi(dir.Path()) + "\\*";
        const std::wstring patW = dir.Path() + L"\\*";

        {
            _finddata32_t fd{};
            auto h = Invoke_findfirst32(patA.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_findnext32(h, &fd), 0ULL, "Invoke_findnext32");
            EXPECT_EQ(Invoke_findclose(h).value(), 0);
            h = Invoke_o_findfirst32(patA.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_o_findnext32(h, &fd), 0ULL, "Invoke_o_findnext32");
            EXPECT_EQ(Invoke_o_findclose(h).value(), 0);
        }
        {
            _finddata32i64_t fd{};
            auto h = Invoke_findfirst32i64(patA.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_findnext32i64(h, &fd), 0ULL, "Invoke_findnext32i64");
            EXPECT_EQ(Invoke_findclose(h).value(), 0);
            h = Invoke_o_findfirst32i64(patA.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_o_findnext32i64(h, &fd), 0ULL, "Invoke_o_findnext32i64");
            EXPECT_EQ(Invoke_o_findclose(h).value(), 0);
        }
        {
            __finddata64_t fd{};
            auto h = Invoke_findfirst64(patA.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_findnext64(h, &fd), 0ULL, "Invoke_findnext64");
            EXPECT_EQ(Invoke_findclose(h).value(), 0);
            h = Invoke_o_findfirst64(patA.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_o_findnext64(h, &fd), 0ULL, "Invoke_o_findnext64");
            EXPECT_EQ(Invoke_o_findclose(h).value(), 0);
        }
        {
            _finddata64i32_t fd{};
            auto h = Invoke_findfirst64i32(patA.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_findnext64i32(h, &fd), 0ULL, "Invoke_findnext64i32");
            EXPECT_EQ(Invoke_findclose(h).value(), 0);
            h = Invoke_o_findfirst64i32(patA.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_o_findnext64i32(h, &fd), 0ULL, "Invoke_o_findnext64i32");
            EXPECT_EQ(Invoke_o_findclose(h).value(), 0);
        }
        {
            _wfinddata32_t fd{};
            auto h = Invoke_wfindfirst32(patW.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_wfindnext32(h, &fd), 0ULL, "Invoke_wfindnext32");
            EXPECT_EQ(Invoke_findclose(h).value(), 0);
            h = Invoke_o_wfindfirst32(patW.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_o_wfindnext32(h, &fd), 0ULL, "Invoke_o_wfindnext32");
            EXPECT_EQ(Invoke_o_findclose(h).value(), 0);
        }
        {
            _wfinddata32i64_t fd{};
            auto h = Invoke_wfindfirst32i64(patW.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_wfindnext32i64(h, &fd), 0ULL, "Invoke_wfindnext32i64");
            EXPECT_EQ(Invoke_findclose(h).value(), 0);
            h = Invoke_o_wfindfirst32i64(patW.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_o_wfindnext32i64(h, &fd), 0ULL, "Invoke_o_wfindnext32i64");
            EXPECT_EQ(Invoke_o_findclose(h).value(), 0);
        }
        {
            _wfinddata64_t fd{};
            auto h = Invoke_wfindfirst64(patW.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_wfindnext64(h, &fd), 0ULL, "Invoke_wfindnext64");
            EXPECT_EQ(Invoke_findclose(h).value(), 0);
            h = Invoke_o_wfindfirst64(patW.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_o_wfindnext64(h, &fd), 0ULL, "Invoke_o_wfindnext64");
            EXPECT_EQ(Invoke_o_findclose(h).value(), 0);
        }
        {
            _wfinddata64i32_t fd{};
            auto h = Invoke_wfindfirst64i32(patW.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_wfindnext64i32(h, &fd), 0ULL, "Invoke_wfindnext64i32");
            EXPECT_EQ(Invoke_findclose(h).value(), 0);
            h = Invoke_o_wfindfirst64i32(patW.c_str(), &fd).value(); ASSERT_NE(h, -1);
            CbNt::Testing::ExpectValEq(Invoke_o_wfindnext64i32(h, &fd), 0ULL, "Invoke_o_wfindnext64i32");
            EXPECT_EQ(Invoke_o_findclose(h).value(), 0);
        }
    }
}

TEST(Func_UcrtBase_IoTimeAndChild, TimeDateCalendarAndFormattingRoundTrips)
{
    const std::int32_t t32 = Invoke_time32(nullptr).value();
    const std::int64_t t64 = Invoke_time64(nullptr).value();
    EXPECT_GT(t32, 1700000000);
    EXPECT_GT(t64, 1700000000LL);
    EXPECT_GE(Invokeclock().value(), 0);

    std::tm tmSys{};
    EXPECT_LT(Invoke_getsystime(&tmSys).value(), 1000U);
    EXPECT_LT(Invoke_o_getsystime(&tmSys).value(), 1000U);

    struct _timespec32 ts32{};
    struct _timespec64 ts64{};
    EXPECT_EQ(Invoke_timespec32_get(&ts32, TIME_UTC).value(), TIME_UTC);
    EXPECT_EQ(Invoke_o_timespec32_get(&ts32, TIME_UTC).value(), TIME_UTC);
    EXPECT_EQ(Invoke_timespec64_get(&ts64, TIME_UTC).value(), TIME_UTC);
    EXPECT_EQ(Invoke_o_timespec64_get(&ts64, TIME_UTC).value(), TIME_UTC);

    struct __timeb32 tb32{};
    struct __timeb64 tb64{};
    static_cast<void>(Invoke_ftime32(&tb32));
    static_cast<void>(Invoke_o_ftime32(&tb32));
    EXPECT_EQ(Invoke_ftime32_s(&tb32).value(), 0);
    EXPECT_EQ(Invoke_o_ftime32_s(&tb32).value(), 0);
    static_cast<void>(Invoke_ftime64(&tb64));
    static_cast<void>(Invoke_o_ftime64(&tb64));
    EXPECT_EQ(Invoke_ftime64_s(&tb64).value(), 0);
    EXPECT_EQ(Invoke_o_ftime64_s(&tb64).value(), 0);

    // Fixed UTC timestamp: 2026-01-01 00:00:00 UTC = 1767225600
    const std::int32_t kRef32 = 1767225600;
    const std::int64_t kRef64 = 1767225600LL;
    EXPECT_NE(Invoke_gmtime32(&kRef32).value(), nullptr);
    EXPECT_NE(Invoke_o_gmtime32(&kRef32).value(), nullptr);
    std::tm gtm{};
    EXPECT_EQ(Invoke_gmtime32_s(&gtm, &kRef32).value(), 0);
    EXPECT_EQ(gtm.tm_year, 126);
    EXPECT_EQ(gtm.tm_mon, 0);
    EXPECT_EQ(gtm.tm_mday, 1);
    EXPECT_EQ(Invoke_o_gmtime32_s(&gtm, &kRef32).value(), 0);
    EXPECT_NE(Invoke_gmtime64(&kRef64).value(), nullptr);
    EXPECT_NE(Invoke_o_gmtime64(&kRef64).value(), nullptr);
    EXPECT_EQ(Invoke_gmtime64_s(&gtm, &kRef64).value(), 0);
    EXPECT_EQ(Invoke_o_gmtime64_s(&gtm, &kRef64).value(), 0);

    std::tm ltm{};
    EXPECT_NE(Invoke_localtime32(&kRef32).value(), nullptr);
    EXPECT_NE(Invoke_o_localtime32(&kRef32).value(), nullptr);
    EXPECT_EQ(Invoke_localtime32_s(&ltm, &kRef32).value(), 0);
    EXPECT_EQ(Invoke_o_localtime32_s(&ltm, &kRef32).value(), 0);
    EXPECT_NE(Invoke_localtime64(&kRef64).value(), nullptr);
    EXPECT_NE(Invoke_o_localtime64(&kRef64).value(), nullptr);
    EXPECT_EQ(Invoke_localtime64_s(&ltm, &kRef64).value(), 0);
    EXPECT_EQ(Invoke_o_localtime64_s(&ltm, &kRef64).value(), 0);

    {
        std::tm c1 = gtm;
        EXPECT_EQ(Invoke_mkgmtime32(&c1).value(), kRef32);
        std::tm c2 = gtm;
        EXPECT_EQ(Invoke_o_mkgmtime32(&c2).value(), kRef32);
        std::tm c3 = gtm;
        EXPECT_EQ(Invoke_mkgmtime64(&c3).value(), kRef64);
        std::tm c4 = gtm;
        EXPECT_EQ(Invoke_o_mkgmtime64(&c4).value(), kRef64);

        std::tm l1 = ltm;
        EXPECT_EQ(Invoke_mktime32(&l1).value(), kRef32);
        std::tm l2 = ltm;
        EXPECT_EQ(Invoke_o_mktime32(&l2).value(), kRef32);
        std::tm l3 = ltm;
        EXPECT_EQ(Invoke_mktime64(&l3).value(), kRef64);
        std::tm l4 = ltm;
        EXPECT_EQ(Invoke_o_mktime64(&l4).value(), kRef64);
    }

    // asctime, _wasctime, _ctime*, _wctime*, _strdate, _strtime, strftime, wcsftime (+_l, +_o_)
    {
        char abuf[64]{};
        wchar_t wbuf[64]{};
        EXPECT_NE(Invokeasctime(&gtm).value(), nullptr);
        EXPECT_NE(Invoke_o_asctime(&gtm).value(), nullptr);
        EXPECT_EQ(Invokeasctime_s(abuf, sizeof(abuf), &gtm).value(), 0);
        EXPECT_NE(std::strstr(abuf, "2026"), nullptr);
        EXPECT_EQ(Invoke_o_asctime_s(abuf, sizeof(abuf), &gtm).value(), 0);

        EXPECT_NE(Invoke_wasctime(&gtm).value(), nullptr);
        EXPECT_NE(Invoke_o_wasctime(&gtm).value(), nullptr);
        EXPECT_EQ(Invoke_wasctime_s(wbuf, 64U, &gtm).value(), 0);
        EXPECT_NE(std::wcsstr(wbuf, L"2026"), nullptr);
        EXPECT_EQ(Invoke_o_wasctime_s(wbuf, 64U, &gtm).value(), 0);

        EXPECT_NE(Invoke_ctime32(&kRef32).value(), nullptr);
        EXPECT_EQ(Invoke_ctime32_s(abuf, sizeof(abuf), &kRef32).value(), 0);
        EXPECT_EQ(Invoke_o_ctime32_s(abuf, sizeof(abuf), &kRef32).value(), 0);
        EXPECT_NE(Invoke_ctime64(&kRef64).value(), nullptr);
        EXPECT_EQ(Invoke_ctime64_s(abuf, sizeof(abuf), &kRef64).value(), 0);
        EXPECT_EQ(Invoke_o_ctime64_s(abuf, sizeof(abuf), &kRef64).value(), 0);
        EXPECT_NE(Invoke_wctime32(&kRef32).value(), nullptr);
        EXPECT_NE(Invoke_o_wctime32(&kRef32).value(), nullptr);
        EXPECT_EQ(Invoke_wctime32_s(wbuf, 64U, &kRef32).value(), 0);
        EXPECT_EQ(Invoke_o_wctime32_s(wbuf, 64U, &kRef32).value(), 0);
        EXPECT_NE(Invoke_wctime64(&kRef64).value(), nullptr);
        EXPECT_NE(Invoke_o_wctime64(&kRef64).value(), nullptr);
        EXPECT_EQ(Invoke_wctime64_s(wbuf, 64U, &kRef64).value(), 0);
        EXPECT_EQ(Invoke_o_wctime64_s(wbuf, 64U, &kRef64).value(), 0);

        EXPECT_NE(Invoke_strdate(abuf).value(), nullptr);
        EXPECT_NE(Invoke_o_strdate(abuf).value(), nullptr);
        EXPECT_EQ(Invoke_strdate_s(abuf, sizeof(abuf)).value(), 0);
        EXPECT_EQ(Invoke_o_strdate_s(abuf, sizeof(abuf)).value(), 0);
        EXPECT_NE(Invoke_wstrdate(wbuf).value(), nullptr);
        EXPECT_NE(Invoke_o_wstrdate(wbuf).value(), nullptr);
        EXPECT_EQ(Invoke_wstrdate_s(wbuf, 64U).value(), 0);
        EXPECT_EQ(Invoke_o_wstrdate_s(wbuf, 64U).value(), 0);
        EXPECT_NE(Invoke_strtime(abuf).value(), nullptr);
        EXPECT_NE(Invoke_o_strtime(abuf).value(), nullptr);
        EXPECT_EQ(Invoke_strtime_s(abuf, sizeof(abuf)).value(), 0);
        EXPECT_EQ(Invoke_o_strtime_s(abuf, sizeof(abuf)).value(), 0);
        EXPECT_NE(Invoke_wstrtime(wbuf).value(), nullptr);
        EXPECT_NE(Invoke_o_wstrtime(wbuf).value(), nullptr);
        EXPECT_EQ(Invoke_wstrtime_s(wbuf, 64U).value(), 0);
        EXPECT_EQ(Invoke_o_wstrtime_s(wbuf, 64U).value(), 0);

        _locale_t loc = Invoke_create_locale(0, "C").value();
        ASSERT_NE(loc, nullptr);
        EXPECT_EQ(Invokestrftime(abuf, sizeof(abuf), "%Y-%m-%d", &gtm).value(), 10U);
        EXPECT_STREQ(abuf, "2026-01-01");
        EXPECT_EQ(Invoke_o_strftime(abuf, sizeof(abuf), "%Y-%m-%d", &gtm).value(), 10U);
        EXPECT_EQ(Invoke_strftime_l(abuf, sizeof(abuf), "%Y-%m-%d", &gtm, loc).value(), 10U);
        EXPECT_EQ(Invoke_o_strftime_l(abuf, sizeof(abuf), "%Y-%m-%d", &gtm, loc).value(), 10U);
        EXPECT_EQ(Invoke_Strftime(abuf, sizeof(abuf), "%Y-%m-%d", &gtm, nullptr).value(), 10U);
        EXPECT_EQ(Invoke_o_Strftime(abuf, sizeof(abuf), "%Y-%m-%d", &gtm, nullptr).value(), 10U);

        EXPECT_EQ(Invokewcsftime(wbuf, 64U, L"%Y-%m-%d", &gtm).value(), 10U);
        EXPECT_STREQ(wbuf, L"2026-01-01");
        EXPECT_EQ(Invoke_o_wcsftime(wbuf, 64U, L"%Y-%m-%d", &gtm).value(), 10U);
        EXPECT_EQ(Invoke_wcsftime_l(wbuf, 64U, L"%Y-%m-%d", &gtm, loc).value(), 10U);
        EXPECT_EQ(Invoke_o_wcsftime_l(wbuf, 64U, L"%Y-%m-%d", &gtm, loc).value(), 10U);
        EXPECT_EQ(Invoke_Wcsftime(wbuf, 64U, L"%Y-%m-%d", &gtm, nullptr).value(), 10U);
        EXPECT_EQ(Invoke_o_Wcsftime(wbuf, 64U, L"%Y-%m-%d", &gtm, nullptr).value(), 10U);
        Invoke_free_locale(loc).value();

        std::int32_t v = 0;
        EXPECT_EQ(Invoke_get_daylight(&v).value(), 0);
        EXPECT_EQ(Invoke_o_get_daylight(&v).value(), 0);
        EXPECT_EQ(Invoke_get_dstbias(&v).value(), 0);
        EXPECT_EQ(Invoke_o_get_dstbias(&v).value(), 0);
        EXPECT_EQ(Invoke_get_timezone(&v).value(), 0);
        EXPECT_EQ(Invoke_o_get_timezone(&v).value(), 0);
        std::size_t tznLen = 0U;
        EXPECT_EQ(Invoke_get_tzname(&tznLen, abuf, sizeof(abuf), 0).value(), 0);
        EXPECT_GT(tznLen, 0U);
        EXPECT_EQ(Invoke_o_get_tzname(&tznLen, abuf, sizeof(abuf), 0).value(), 0);
    }
}

TEST(Func_UcrtBase_IoTimeAndChild, ChildIsolatedEnvCwdLocaleHandlersThreadsSpawnExecAndExit)
{
    {
        const auto r = RunSelfChildProbe("ucrt_env_cwd_state", 15000U);
        ASSERT_TRUE(r.launched);
        EXPECT_FALSE(r.timedOut);
        EXPECT_EQ(r.exitCode, 0U) << r.output;
        EXPECT_NE(r.output.find("cbnt_puts"), std::string::npos);
    }
    {
        const auto r = RunSelfChildProbe("ucrt_threads", 10000U);
        ASSERT_TRUE(r.launched);
        EXPECT_FALSE(r.timedOut);
        EXPECT_EQ(r.exitCode, 0U);
    }
    {
        const auto r = RunSelfChildProbe("ucrt_spawn_exec", 20000U);
        ASSERT_TRUE(r.launched);
        EXPECT_FALSE(r.timedOut);
        EXPECT_EQ(r.exitCode, 0U);
    }
    {
        const auto r = RunSelfChildProbe("ucrt_execv_live", 10000U);
        ASSERT_TRUE(r.launched);
        EXPECT_FALSE(r.timedOut);
        EXPECT_EQ(r.exitCode, 0U);
    }
    {
        const auto r1 = RunSelfChildProbe("ucrt_exit_42", 8000U);
        ASSERT_TRUE(r1.launched); EXPECT_EQ(r1.exitCode, 42U);
        const auto r2 = RunSelfChildProbe("ucrt__exit_43", 8000U);
        ASSERT_TRUE(r2.launched); EXPECT_EQ(r2.exitCode, 43U);
        const auto r3 = RunSelfChildProbe("ucrt__Exit_44", 8000U);
        ASSERT_TRUE(r3.launched); EXPECT_EQ(r3.exitCode, 44U);
        const auto r4 = RunSelfChildProbe("ucrt_quick_exit_45", 8000U);
        ASSERT_TRUE(r4.launched); EXPECT_EQ(r4.exitCode, 45U);
        const auto r5 = RunSelfChildProbe("ucrt_o_exit_46", 8000U);
        ASSERT_TRUE(r5.launched); EXPECT_EQ(r5.exitCode, 46U);
        const auto r6 = RunSelfChildProbe("ucrt_o__exit_47", 8000U);
        ASSERT_TRUE(r6.launched); EXPECT_EQ(r6.exitCode, 47U);
        const auto r7 = RunSelfChildProbe("ucrt_abort", 8000U);
        ASSERT_TRUE(r7.launched); ASSERT_FALSE(r7.timedOut); EXPECT_EQ(r7.exitCode, 3U);
        const auto r8 = RunSelfChildProbe("ucrt_o_abort", 8000U);
        ASSERT_TRUE(r8.launched); ASSERT_FALSE(r8.timedOut); EXPECT_EQ(r8.exitCode, 3U);
        const auto r9 = RunSelfChildProbe("ucrt_terminate", 8000U);
        ASSERT_TRUE(r9.launched); EXPECT_EQ(r9.exitCode, 48U);
        const auto r11 = RunSelfChildProbe("ucrt_o_raise_sigint", 8000U);
        ASSERT_TRUE(r11.launched); EXPECT_EQ(r11.exitCode, 3U);
    }
}

TEST(Func_Arguments_CrtCleanup, QuickReturnPreservesCallbacksAndFullCleanupRunsInReverse)
{
    const auto check = [](const char* child, const unsigned int order)
    {
        SCOPED_TRACE(child);
        const auto result = RunSelfChildProbe(child, 8000U);
        ASSERT_TRUE(result.launched);
        ASSERT_FALSE(result.timedOut);
        EXPECT_EQ(result.exitCode, order) << result.output;
    };
    check("ucrt_cexit", 21U);
    check("ucrt_cexit_reverse", 12U);
    check("kb_cexit", 21U);
    check("kb_cexit_reverse", 12U);
}
