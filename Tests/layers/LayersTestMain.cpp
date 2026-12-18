/// @file LayersTestMain.cpp
/// @brief Google Test runner for the 20 layer DLLs. Per-export evidence is
///        recorded separately from this runner's test counts.
///          - Tier 1 (`--mode=light`)         : `Light_*` catalog, ABI, undocumented chains, & parity
///          - Tier 2 (`--mode=per-function`)  : `PerFunction_*` 14,764 dedicated per-export tests
///          - Tier 3 (`--mode=deep`)          : `Deep_*` calibrated enum sweeps, bounds, & NIST/RFC matrices
///          - Combined (`--mode=all`, default): All three tiers with honest accounting summary.

#include "LayerTestHarness.h"
#include "../Common/TestAutoUpdate.h"

#include "../Common/TestFixtures.h"
#include "../Common/ChildProbeCheck.h"

#include <gtest/gtest.h>

#include <atomic>
#include <bit>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <string>
#include <string_view>
#include <vector>

namespace
{
void __cdecl SuppressInvalidParameter(
    const wchar_t*,
    const wchar_t*,
    const wchar_t*,
    unsigned int,
    std::uintptr_t)
{
}

std::atomic<const char*> g_activeSuiteName{ "startup" };
std::atomic<const char*> g_activeTestName{ "init" };
std::atomic<DWORD> g_mainThreadId{ 0U };
bool g_heapAuditEnabled = false;

void FormatAddrWithModule(const std::uintptr_t address, char* const out, const std::size_t outSize) noexcept
{
    HMODULE hMod = nullptr;
    if (address != 0U &&
        ::GetModuleHandleExA(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            std::bit_cast<LPCSTR>(address),
            &hMod) != 0 &&
        hMod != nullptr)
    {
        char modPath[MAX_PATH]{};
        const DWORD pathLen = ::GetModuleFileNameA(hMod, modPath, MAX_PATH);
        const char* baseName = modPath;
        if (pathLen > 0U)
        {
            const char* const slash = std::strrchr(modPath, '\\');
            if (slash != nullptr && slash[1] != '\0')
            {
                baseName = slash + 1;
            }
        }
        const std::uintptr_t rva = address - std::bit_cast<std::uintptr_t>(hMod);
        std::snprintf(out, outSize, "%s+0x%llX", baseName, static_cast<unsigned long long>(rva));
        return;
    }
    std::snprintf(out, outSize, "0x%llX", static_cast<unsigned long long>(address));
}

void WriteStderrRaw(const char* const msg, const int len) noexcept
{
    if (len <= 0)
    {
        return;
    }
    DWORD written = 0U;
    const HANDLE hErr = ::GetStdHandle(STD_ERROR_HANDLE);
    if (hErr != nullptr && hErr != INVALID_HANDLE_VALUE)
    {
        ::WriteFile(hErr, msg, static_cast<DWORD>(len), &written, nullptr);
    }
}

LONG WINAPI CrashDiagnosticFilter(EXCEPTION_POINTERS* const ep) noexcept
{
    const DWORD code = (ep != nullptr && ep->ExceptionRecord != nullptr)
        ? ep->ExceptionRecord->ExceptionCode
        : 0U;
    const void* const addr = (ep != nullptr && ep->ExceptionRecord != nullptr)
        ? ep->ExceptionRecord->ExceptionAddress
        : nullptr;
    const unsigned long long accessKind =
        (ep != nullptr && ep->ExceptionRecord != nullptr && ep->ExceptionRecord->NumberParameters >= 1U)
            ? static_cast<unsigned long long>(ep->ExceptionRecord->ExceptionInformation[0])
            : 0ULL;
    const unsigned long long faultAddr =
        (ep != nullptr && ep->ExceptionRecord != nullptr && ep->ExceptionRecord->NumberParameters >= 2U)
            ? static_cast<unsigned long long>(ep->ExceptionRecord->ExceptionInformation[1])
            : 0ULL;
    const DWORD tid = ::GetCurrentThreadId();
    const DWORD mainTid = g_mainThreadId.load(std::memory_order_relaxed);
    const char* const suite = g_activeSuiteName.load(std::memory_order_relaxed);
    const char* const test = g_activeTestName.load(std::memory_order_relaxed);

    char addrDesc[128]{};
    FormatAddrWithModule(std::bit_cast<std::uintptr_t>(addr), addrDesc, sizeof(addrDesc));

    std::uintptr_t spVal = 0U;
    if (ep != nullptr && ep->ContextRecord != nullptr)
    {
#if defined(_M_AMD64)
        spVal = static_cast<std::uintptr_t>(ep->ContextRecord->Rsp);
#elif defined(_M_IX86)
        spVal = static_cast<std::uintptr_t>(ep->ContextRecord->Esp);
#endif
    }

    char buf[1024]{};
    const int n = std::snprintf(
        buf,
        sizeof(buf),
        "\n[FATAL UNHANDLED EXCEPTION] code=0x%08lX addr=%p (%s) access=%llu fault=0x%llX tid=%lu main_tid=%lu worker=%d sp=0x%llX active_test=%s.%s\n",
        static_cast<unsigned long>(code),
        addr,
        addrDesc,
        accessKind,
        faultAddr,
        static_cast<unsigned long>(tid),
        static_cast<unsigned long>(mainTid),
        (mainTid != 0U && tid != mainTid) ? 1 : 0,
        static_cast<unsigned long long>(spVal),
        (suite != nullptr) ? suite : "?",
        (test != nullptr) ? test : "?");
    WriteStderrRaw(buf, n);

    void* frames[12]{};
    const USHORT frameCount = ::RtlCaptureStackBackTrace(0U, 12U, frames, nullptr);
    for (USHORT i = 0U; i < frameCount; ++i)
    {
        char fDesc[128]{};
        FormatAddrWithModule(std::bit_cast<std::uintptr_t>(frames[i]), fDesc, sizeof(fDesc));
        char line[256]{};
        const int ln = std::snprintf(line, sizeof(line), "  [frame %u] %s\n", static_cast<unsigned int>(i), fDesc);
        WriteStderrRaw(line, ln);
    }
#if defined(_M_IX86)
    if (ep != nullptr && ep->ContextRecord != nullptr)
    {
        std::uintptr_t bp = static_cast<std::uintptr_t>(ep->ContextRecord->Ebp);
        for (unsigned int fi = 0U; fi < 16U && bp != 0U && (bp & 3U) == 0U; ++fi)
        {
            MEMORY_BASIC_INFORMATION mbi{};
            if (::VirtualQuery(std::bit_cast<const void*>(bp), &mbi, sizeof(mbi)) == 0 ||
                mbi.State != MEM_COMMIT ||
                (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) != 0U)
            {
                break;
            }
            const auto* const framePtr = std::bit_cast<const std::uintptr_t*>(bp);
            const std::uintptr_t nextBp = framePtr[0];
            const std::uintptr_t retIp = framePtr[1];
            char fDesc[128]{};
            FormatAddrWithModule(retIp, fDesc, sizeof(fDesc));
            char line[256]{};
            const int ln = std::snprintf(line, sizeof(line), "  [ctx %u] %s (bp=0x%08lX)\n", fi, fDesc, static_cast<unsigned long>(bp));
            WriteStderrRaw(line, ln);
            if (nextBp <= bp)
            {
                break;
            }
            bp = nextBp;
        }
    }
#endif
    return EXCEPTION_CONTINUE_SEARCH;
}

class ActiveTestTracker final : public ::testing::EmptyTestEventListener
{
public:
    void OnTestStart(const ::testing::TestInfo& info) override
    {
        g_activeSuiteName.store(info.test_suite_name(), std::memory_order_relaxed);
        g_activeTestName.store(info.name(), std::memory_order_relaxed);
        EXPECT_TRUE(CbNt::Testing::ChildTransportReady(info.test_suite_name()))
            << "Child transport handshake failed or a repeat launch leaked handles";
    }

    void OnTestEnd(const ::testing::TestInfo& info) override
    {
        if (g_heapAuditEnabled && ::HeapValidate(::GetProcessHeap(), 0U, nullptr) == 0)
        {
            std::fprintf(stderr, "[HEAP CORRUPTION] after %s.%s\n", info.test_suite_name(), info.name());
            std::fflush(stderr);
            std::_Exit(99);
        }
    }
};

void PrintHelpModes()
{
    std::puts(
        "layers.Tests.exe - 4-Tier Above-NTDLL Intermediate Layer Google Test Suite (14,764 exports / 20 DLLs)\n"
        "  --mode=light         (--light)         Tier 1: catalog, ABI static_asserts, undocumented round-trips\n"
        "  --mode=functional    (--functional)    Tier 1B: end-to-end RAII & child-isolated functional suites (Func_*)\n"
        "  --mode=per-function  (--per-function)  Tier 2: 1 dedicated test per export (14,764 tests + multi-mode)\n"
        "  --mode=deep          (--deep)          Tier 3: calibrated enum sweeps (+1..+5, UINT32_MAX) & bounds\n"
        "  --mode=all           (--all)           All tiers including Func_* (default)\n"
        "  --strict-no-skip                       Return exit code 2 if any test is skipped\n"
        "  --strict-cross-build                   Fail (instead of skipping) on cross-build behavioral drift vs Build 26100\n"
        "  --export-baseline=<file.json>          Export live per-DLL export presence & drift snapshot JSON\n"
        "  --export-diffs=<file.json>             Export compact detected differences JSON\n"
        "  --update-tests[=<dir>]                 Auto-update drifted rows in LayerPerFunction/Deep .cpp files\n"
        "  --update-dry-run                       Preview auto-updates without modifying any file");
}
} // namespace

int main(int argc, char** argv)
{
    if (const int childRc = CbNt::Testing::MaybeDispatchChildProbe(argc, argv); childRc >= 0)
    {
        // Registered workers may use the ordinary RAII helpers. Propagate
        // any failed assertion, including those run by cleanup destructors.
        return ::testing::Test::HasFailure() ? 126 : childRc;
    }
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    _set_invalid_parameter_handler(SuppressInvalidParameter);

    std::string mode = "all";
    bool strictNoSkip = false;
    bool listOnly = false;
    bool hasUserFilter = false;
    std::string baselinePath;
    std::string diffsPath;
    bool updateTests = false;
    bool updateDryRun = false;
    std::string updateTestsDir;
    std::vector<char*> gtestArgv;
    gtestArgv.push_back(argv[0]);

    for (int i = 1; i < argc; ++i)
    {
        const std::string_view arg{ argv[i] };
        if (arg == "--help-modes")
        {
            PrintHelpModes();
            return 0;
        }
        if (arg == "--light" || arg == "--mode=light")
        {
            mode = "light";
            continue;
        }
        if (arg == "--functional" || arg == "--mode=functional")
        {
            mode = "functional";
            continue;
        }
        if (arg == "--per-function" || arg == "--mode=per-function")
        {
            mode = "per-function";
            continue;
        }
        if (arg == "--deep" || arg == "--mode=deep")
        {
            mode = "deep";
            continue;
        }
        if (arg == "--all" || arg == "--mode=all")
        {
            mode = "all";
            continue;
        }
        if (arg == "--strict-no-skip")
        {
            strictNoSkip = true;
            continue;
        }
        if (arg == "--strict-cross-build")
        {
            CbNt::Layers::Tests::SetStrictCrossBuildMode(true);
            continue;
        }
        if (arg.starts_with("--export-baseline="))
        {
            baselinePath = std::string{ arg.substr(18U) };
            continue;
        }
        if (arg.starts_with("--export-diffs="))
        {
            diffsPath = std::string{ arg.substr(15U) };
            continue;
        }
        if (arg == "--update-tests" || arg == "--update-baselines" || arg == "--auto-update")
        {
            updateTests = true;
            continue;
        }
        if (arg.starts_with("--update-tests="))
        {
            updateTests = true;
            updateTestsDir = std::string{ arg.substr(15U) };
            continue;
        }
        if (arg.starts_with("--update-baselines="))
        {
            updateTests = true;
            updateTestsDir = std::string{ arg.substr(19U) };
            continue;
        }
        if (arg == "--update-dry-run")
        {
            updateTests = true;
            updateDryRun = true;
            continue;
        }
        if (arg == "--gtest_list_tests")
        {
            listOnly = true;
        }
        if (arg.starts_with("--gtest_filter="))
        {
            hasUserFilter = true;
        }
        gtestArgv.push_back(argv[i]);
    }

    int gtestArgc = static_cast<int>(gtestArgv.size());
    ::testing::InitGoogleTest(&gtestArgc, gtestArgv.data());

    g_mainThreadId.store(::GetCurrentThreadId(), std::memory_order_relaxed);
    ::SetUnhandledExceptionFilter(&CrashDiagnosticFilter);
    char heapEnvBuf[8]{};
    const DWORD heapEnvLen = ::GetEnvironmentVariableA("CBNT_HEAP_AUDIT", heapEnvBuf, static_cast<DWORD>(sizeof(heapEnvBuf)));
    g_heapAuditEnabled = (heapEnvLen > 0U && heapEnvBuf[0] == '1');
    ::testing::UnitTest::GetInstance()->listeners().Append(new ActiveTestTracker());

    CbNt::Layers::Tests::RegisterAllLayerPerFunctionTests();
    CbNt::Layers::Tests::RegisterAllLayerDeepSweepTests();

    if (!hasUserFilter && mode != "all")
    {
        if (mode == "light")
        {
            ::testing::GTEST_FLAG(filter) = "Light_*:Func_Instrumented*";
        }
        else if (mode == "functional")
        {
            ::testing::GTEST_FLAG(filter) = "Func_*:FuncMulti_*";
        }
        else if (mode == "per-function")
        {
            ::testing::GTEST_FLAG(filter) = "PerFunction_*";
        }
        else if (mode == "deep")
        {
            ::testing::GTEST_FLAG(filter) = "Deep_*";
        }
    }

    if (!updateTests && CbNt::TestSupport::IsAutoUpdateEnvEnabled())
    {
        updateTests = true;
    }
    if (updateTests && !updateDryRun)
    {
        CbNt::Layers::Tests::SetLayerAutoUpdateMode(true);
    }
    const int rc = RUN_ALL_TESTS();
    if (!listOnly)
    {
        const auto* const ut = ::testing::UnitTest::GetInstance();
        if (ut != nullptr)
        {
            const auto& c = CbNt::Layers::Tests::GetLayerAccountingCounters();
            const int skipped = ut->skipped_test_count();
            const int passed = ut->successful_test_count();
            const int failed = ut->failed_test_count();
            const int total = ut->test_to_run_count();
            const auto lookupOnly = c.verifiedLookupOnly.load(std::memory_order_relaxed);
            if (lookupOnly != 0U)
            {
                std::fprintf(stdout, "[LayersTests] Win32 PE lookup checks only = %u\n", lookupOnly);
            }
            std::fprintf(
                stdout,
                "[LayersTests] Honest accounting: passed_live=%d | skipped_total=%d "
                "(abi_verified_only=%u, newer_build=%u, cross_build_drift=%u, arch_unsupported=%u) "
                "| failed=%d | total_ran=%d\n",
                passed - static_cast<int>(lookupOnly),
                skipped,
                c.skippedAbiOnly.load(std::memory_order_relaxed),
                c.skippedNewerBuild.load(std::memory_order_relaxed),
                c.skippedCrossBuildDrift.load(std::memory_order_relaxed),
                c.skippedArchUnsupported.load(std::memory_order_relaxed),
                failed,
                total);
            std::fflush(stdout);

            if (!baselinePath.empty())
            {
                if (CbNt::Layers::Tests::WriteLayersBaselineJson(baselinePath, ut))
                {
                    std::fprintf(stdout, "[LayersTests] Exported live baseline JSON -> %s\n", baselinePath.c_str());
                }
                else
                {
                    std::fprintf(stderr, "[LayersTests] Failed to write baseline JSON -> %s\n", baselinePath.c_str());
                    return 2;
                }
            }
            if (!diffsPath.empty())
            {
                if (!CbNt::Layers::Tests::WriteLayersDiffsJson(diffsPath))
                {
                    std::fprintf(stderr, "[LayersTests] Failed to write diffs JSON -> %s\n", diffsPath.c_str());
                    return 2;
                }
                std::fprintf(stdout, "[LayersTests] Exported diffs JSON -> %s\n", diffsPath.c_str());
            }
            if (updateTests)
            {
                const std::string argv0Str = (argc > 0 && argv != nullptr && argv[0] != nullptr) ? std::string{ argv[0] } : std::string{};
                const int updated = CbNt::Layers::Tests::ApplyLayerAutoUpdates(updateTestsDir, argv0Str, updateDryRun);
                if (updated < 0)
                {
                    return 2;
                }
            }
            if (strictNoSkip && skipped > 0)
            {
                return 2;
            }
        }
    }
    return rc;
}
