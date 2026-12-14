/// @file NativeTestMain.cpp
/// @brief Custom Google Test entry point exposing `--mode=light|per-function|deep|all`
///        (and shorthand `--light`, `--per-function`, `--deep`, `--all`, `--help-modes`)
///        while preserving native `--gtest_filter`, `--gtest_list_tests`, and `--gtest_output`.

#include "NativeTestHarness.h"
#include "../Common/TestAutoUpdate.h"

#include "../Common/TestFixtures.h"
#include "../Common/ChildProbeCheck.h"

#include <gtest/gtest.h>

#include <bit>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <format>
#include <string>
#include <string_view>
#include <vector>

namespace
{
std::atomic<const char*> g_activeNativeSuite{ "startup" };
std::atomic<const char*> g_activeNativeTest{ "init" };
std::atomic<DWORD> g_nativeMainThreadId{ 0U };

void FormatNativeAddrWithModule(const std::uintptr_t address, char* const out, const std::size_t outSize) noexcept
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

void WriteNativeStderrRaw(const char* const msg, const int len) noexcept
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

LONG WINAPI NativeCrashDiagnosticFilter(EXCEPTION_POINTERS* const ep) noexcept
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
    const DWORD mainTid = g_nativeMainThreadId.load(std::memory_order_relaxed);
    const char* const suite = g_activeNativeSuite.load(std::memory_order_relaxed);
    const char* const test = g_activeNativeTest.load(std::memory_order_relaxed);
    char addrDesc[128]{};
    FormatNativeAddrWithModule(std::bit_cast<std::uintptr_t>(addr), addrDesc, sizeof(addrDesc));
    char buf[1024]{};
    const int n = std::snprintf(
        buf,
        sizeof(buf),
        "\n[FATAL NATIVE UNHANDLED EXCEPTION] code=0x%08lX addr=%p (%s) access=%llu fault=0x%llX tid=%lu main_tid=%lu worker=%d active_test=%s.%s\n",
        static_cast<unsigned long>(code),
        addr,
        addrDesc,
        accessKind,
        faultAddr,
        static_cast<unsigned long>(tid),
        static_cast<unsigned long>(mainTid),
        (mainTid != 0U && tid != mainTid) ? 1 : 0,
        (suite != nullptr) ? suite : "?",
        (test != nullptr) ? test : "?");
    WriteNativeStderrRaw(buf, n);
    void* frames[12]{};
    const USHORT frameCount = ::RtlCaptureStackBackTrace(0U, 12U, frames, nullptr);
    for (USHORT i = 0U; i < frameCount; ++i)
    {
        char fDesc[128]{};
        FormatNativeAddrWithModule(std::bit_cast<std::uintptr_t>(frames[i]), fDesc, sizeof(fDesc));
        char line[256]{};
        const int ln = std::snprintf(line, sizeof(line), "  [frame %u] %s\n", static_cast<unsigned int>(i), fDesc);
        WriteNativeStderrRaw(line, ln);
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

class ActiveNativeTestTracker final : public ::testing::EmptyTestEventListener
{
public:
    void OnTestStart(const ::testing::TestInfo& info) override
    {
        g_activeNativeSuite.store(info.test_suite_name(), std::memory_order_relaxed);
        g_activeNativeTest.store(info.name(), std::memory_order_relaxed);
        EXPECT_TRUE(CbNt::Testing::ChildTransportReady(info.test_suite_name()))
            << "Child transport handshake failed or a repeat launch leaked handles";
    }
};

enum class NativeTestMode
{
    All,
    Light,
    Functional,
    PerFunction,
    Deep,
};

struct ParsedCliArgs
{
    NativeTestMode mode{ NativeTestMode::All };
    bool modeSpecified{ false };
    bool showHelpModes{ false };
    bool listTestsOnly{ false };
    bool strictNoSkip{ false };
    bool userPassedGtestFilter{ false };
    bool invalidMode{ false };
    std::string badArg{};
    std::string exportBaselinePath{};
    std::string exportDiffsPath{};
    bool updateTests{ false };
    bool updateDryRun{ false };
    bool updateSsn{ false };
    std::string updateTestsDir{};
    std::vector<char*> gtestArgv{};
};

[[nodiscard]] std::string_view ModePositivePattern(NativeTestMode mode) noexcept
{
    switch (mode)
    {
    case NativeTestMode::Light:
        return "Light_*:Func_Instrumented*";
    case NativeTestMode::Functional:
        return "Func_*:FuncMulti_*";
    case NativeTestMode::PerFunction:
        return "PerFunction_*";
    case NativeTestMode::Deep:
        return "Deep_*";
    case NativeTestMode::All:
    default:
        return "*";
    }
}

[[nodiscard]] std::string_view ModeExclusionPattern(NativeTestMode mode) noexcept
{
    switch (mode)
    {
    case NativeTestMode::Light:
        return "Func_*:FuncMulti_*:PerFunction_*:Deep_*";
    case NativeTestMode::Functional:
        return "Light_*:PerFunction_*:Deep_*";
    case NativeTestMode::PerFunction:
        return "Light_*:Func_*:FuncMulti_*:Deep_*";
    case NativeTestMode::Deep:
        return "Light_*:Func_*:FuncMulti_*:PerFunction_*";
    case NativeTestMode::All:
    default:
        return "";
    }
}

[[nodiscard]] ParsedCliArgs ParseCliArguments(int argc, char** argv)
{
    ParsedCliArgs parsed{};
    if (argc > 0 && argv != nullptr)
    {
        parsed.gtestArgv.reserve(static_cast<std::size_t>(argc));
        parsed.gtestArgv.push_back(argv[0]);
    }

    for (int i = 1; i < argc; ++i)
    {
        if (argv == nullptr || argv[i] == nullptr)
        {
            continue;
        }
        const std::string_view arg{ argv[i] };

        if (arg == "--help-modes")
        {
            parsed.showHelpModes = true;
            continue;
        }
        if (arg == "--light" || arg == "--mode=light")
        {
            parsed.mode = NativeTestMode::Light;
            parsed.modeSpecified = true;
            continue;
        }
        if (arg == "--functional" || arg == "--mode=functional")
        {
            parsed.mode = NativeTestMode::Functional;
            parsed.modeSpecified = true;
            continue;
        }
        if (arg == "--per-function" || arg == "--mode=per-function")
        {
            parsed.mode = NativeTestMode::PerFunction;
            parsed.modeSpecified = true;
            continue;
        }
        if (arg == "--deep" || arg == "--mode=deep")
        {
            parsed.mode = NativeTestMode::Deep;
            parsed.modeSpecified = true;
            continue;
        }
        if (arg == "--strict-no-skip")
        {
            parsed.strictNoSkip = true;
            continue;
        }
        if (arg.starts_with("--export-baseline="))
        {
            parsed.exportBaselinePath = std::string{ arg.substr(18U) };
            continue;
        }
        if (arg == "--export-baseline" && (i + 1) < argc && argv[i + 1] != nullptr)
        {
            parsed.exportBaselinePath = std::string{ argv[++i] };
            continue;
        }
        if (arg.starts_with("--export-diffs="))
        {
            parsed.exportDiffsPath = std::string{ arg.substr(15U) };
            continue;
        }
        if (arg == "--update-tests" || arg == "--update-baselines" || arg == "--auto-update")
        {
            parsed.updateTests = true;
            continue;
        }
        if (arg.starts_with("--update-tests="))
        {
            parsed.updateTests = true;
            parsed.updateTestsDir = std::string{ arg.substr(15U) };
            continue;
        }
        if (arg.starts_with("--update-baselines="))
        {
            parsed.updateTests = true;
            parsed.updateTestsDir = std::string{ arg.substr(19U) };
            continue;
        }
        if (arg == "--update-dry-run")
        {
            parsed.updateTests = true;
            parsed.updateDryRun = true;
            continue;
        }
        if (arg == "--update-ssn")
        {
            parsed.updateSsn = true;
            continue;
        }
        if (arg == "--all" || arg == "--mode=all")
        {
            parsed.mode = NativeTestMode::All;
            parsed.modeSpecified = true;
            continue;
        }
        if (arg == "--mode" && (i + 1) < argc && argv[i + 1] != nullptr)
        {
            const std::string_view val{ argv[++i] };
            parsed.modeSpecified = true;
            if (val == "light")
            {
                parsed.mode = NativeTestMode::Light;
            }
            else if (val == "functional")
            {
                parsed.mode = NativeTestMode::Functional;
            }
            else if (val == "per-function")
            {
                parsed.mode = NativeTestMode::PerFunction;
            }
            else if (val == "deep")
            {
                parsed.mode = NativeTestMode::Deep;
            }
            else if (val == "all")
            {
                parsed.mode = NativeTestMode::All;
            }
            else
            {
                parsed.invalidMode = true;
                parsed.badArg = std::string{ val };
            }
            continue;
        }
        if (arg.starts_with("--mode="))
        {
            parsed.invalidMode = true;
            parsed.badArg = std::string{ arg.substr(7U) };
            continue;
        }
        if (arg == "--gtest_list_tests" || arg.starts_with("--gtest_list_tests="))
        {
            parsed.listTestsOnly = true;
        }
        if (arg.starts_with("--gtest_filter="))
        {
            parsed.userPassedGtestFilter = true;
        }
        parsed.gtestArgv.push_back(argv[i]);
    }
    return parsed;
}

void PrintModeHelp()
{
    constexpr std::string_view kHelpText =
        "native.Tests.exe - 3-Tier Windows Native API Google Test Suite\n"
        "\n"
        "Mode flags (composable with --gtest_filter, --gtest_list_tests, --gtest_output):\n"
        "  --mode=light         (--light)         Tier 1: Fast ABI, export sweep, syscall ABI proofs, round-trips (Light_*)\n"
        "  --mode=functional    (--functional)    Tier 1B: End-to-end RAII & child-isolated functional suites (Func_*)\n"
        "  --mode=per-function  (--per-function)  Tier 2: 1 test per export across all 4,078 exports (PerFunction_*)\n"
        "  --mode=deep          (--deep)          Tier 3: Full enum sweeps (+1..+5 & UINT32_MAX) + bounds matrices (Deep_*)\n"
        "  --mode=all           (--all)           All 3 tiers (default when no --mode flag is supplied)\n"
        "  --strict-no-skip                       Exit non-zero if any test is skipped\n"
        "  --export-baseline=<file.json>          Write live OS syscall/export + test snapshot JSON\n"
        "  --export-diffs=<file.json>             Export compact detected differences JSON\n"
        "  --update-tests[=<dir>]                 Auto-update drifted rows in PerFunction/Deep .cpp files\n"
        "  --update-baselines[=<dir>]             Alias for --update-tests (or set CBNT_UPDATE_TESTS=1)\n"
        "  --update-dry-run                       Preview auto-updates without modifying any file\n"
        "  --update-ssn                           Also update shifted reference SSNs in PerFunctionTests.cpp\n"
        "  --help-modes                           Show this summary and exit 0\n"
        "\n"
        "Examples:\n"
        "  native.Tests.exe --mode=light\n"
        "  native.Tests.exe --mode=per-function --gtest_brief=1\n"
        "  native.Tests.exe --mode=deep --gtest_filter=*OutOfRange*\n"
        "  native.Tests.exe --mode=deep --gtest_filter=Deep_EnumSweep_NtQueryInformationToken.*\n";
    static_cast<void>(std::fwrite(kHelpText.data(), 1U, kHelpText.size(), stdout));
}

[[nodiscard]] std::string JsonEscape(const std::string_view input)
{
    std::string out;
    out.reserve(input.size() + 4U);
    for (const char ch : input)
    {
        switch (ch)
        {
        case '\\': out += "\\\\"; break;
        case '"': out += "\\\""; break;
        case '\n': out += "\\n"; break;
        case '\r': out += "\\r"; break;
        case '\t': out += "\\t"; break;
        default: out.push_back(ch); break;
        }
    }
    return out;
}

[[nodiscard]] std::string_view StubKindName(const CbNt::Native::SyscallStubKind kind) noexcept
{
    using CbNt::Native::SyscallStubKind;
    switch (kind)
    {
    case SyscallStubKind::DirectSyscall: return "DirectSyscall";
    case SyscallStubKind::JumpThunk: return "JumpThunk";
    case SyscallStubKind::FailFastTombstone: return "FailFastTombstone";
    case SyscallStubKind::Other: return "Other";
    default: return "Unknown";
    }
}

[[nodiscard]] std::uint32_t QueryLiveOsUbr() noexcept
{
    DWORD ubr = 0U;
    DWORD cb = sizeof(ubr);
    if (::RegGetValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"UBR", RRF_RT_REG_DWORD, nullptr, &ubr, &cb) == ERROR_SUCCESS)
    {
        return static_cast<std::uint32_t>(ubr);
    }
    return 0U;
}

bool WriteNativeBaselineJson(const std::string& path, const ::testing::UnitTest* ut)
{
    using namespace CbNt::Native;
    using namespace CbNt::Native::Builds::Win11_26340_10032;

    std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
    if (!ofs.is_open())
    {
        return false;
    }

    const OsBuildInfo os = QueryLiveOsBuildInfo();
    const HMODULE hNtdll = ::GetModuleHandleW(ModuleNames::NtDll);
    HMODULE hWin32u = ::GetModuleHandleW(ModuleNames::Win32u);
    if (hWin32u == nullptr)
    {
        hWin32u = ::LoadLibraryExW(ModuleNames::Win32u, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }

    ofs << "{\n";
    ofs << "  \"schema\": \"cbnt.baseline.v1\",\n";
    ofs << "  \"suite\": \"native\",\n";
    ofs << "  \"reference_build\": \"10.0.26340.10032\",\n";
    ofs << std::format(
        "  \"os\": {{ \"major\": {}, \"minor\": {}, \"build\": {}, \"ubr\": {}, \"arch\": \"x64\" }},\n",
        os.majorVersion, os.minorVersion, os.buildNumber, QueryLiveOsUbr());
    if (ut != nullptr)
    {
        ofs << std::format(
            "  \"summary\": {{ \"passed\": {}, \"skipped\": {}, \"failed\": {}, \"total\": {} }},\n",
            ut->successful_test_count(), ut->skipped_test_count(), ut->failed_test_count(), ut->test_to_run_count());
    }

    auto dumpTable = [&](const char* key, HMODULE mod, const auto& table, const bool trailingComma)
    {
        ofs << "    \"" << key << "\": [\n";
        for (std::size_t idx = 0U; idx < table.size(); ++idx)
        {
            const SyscallReferenceEntry& e = table[idx];
            const std::string nm{ e.name };
            const FARPROC proc = (mod != nullptr) ? ::GetProcAddress(mod, nm.c_str()) : nullptr;
            bool present = (proc != nullptr);
            std::string_view kindStr = "Absent";
            std::int64_t liveSsn = -1;
            if (present)
            {
                const auto stub = InspectSyscallStub(std::bit_cast<const void*>(proc));
                if (stub.has_value())
                {
                    kindStr = StubKindName(stub->kind);
                    if (stub->kind == SyscallStubKind::DirectSyscall)
                    {
                        liveSsn = static_cast<std::int64_t>(stub->ssn);
                    }
                }
            }
            ofs << std::format(
                "      {{ \"name\": \"{}\", \"present\": {}, \"kind\": \"{}\", \"ssn\": {}, \"ref_ssn\": {} }}{}\n",
                JsonEscape(nm), present ? "true" : "false", kindStr, liveSsn, e.ssn,
                (idx + 1U < table.size()) ? "," : "");
        }
        ofs << "    ]" << (trailingComma ? "," : "") << "\n";
    };

    ofs << "  \"syscalls\": {\n";
    dumpTable("nt", hNtdll, NtSyscalls, true);
    dumpTable("win32k", hWin32u, Win32kSyscalls, false);
    ofs << "  },\n";

    std::vector<std::string> failedNames;
    std::vector<std::string> skippedNames;
    if (ut != nullptr)
    {
        for (int s = 0; s < ut->total_test_suite_count(); ++s)
        {
            const auto* ts = ut->GetTestSuite(s);
            for (int t = 0; t < ts->total_test_count(); ++t)
            {
                const auto* ti = ts->GetTestInfo(t);
                if (!ti->should_run())
                {
                    continue;
                }
                const auto* res = ti->result();
                const std::string full = std::string{ ts->name() } + "." + ti->name();
                if (res->Failed())
                {
                    failedNames.push_back(full);
                }
                else if (res->Skipped())
                {
                    skippedNames.push_back(full);
                }
            }
        }
    }

    auto dumpStrVec = [&](const char* key, const std::vector<std::string>& vec, const bool comma)
    {
        ofs << "  \"" << key << "\": [";
        for (std::size_t i = 0U; i < vec.size(); ++i)
        {
            ofs << (i == 0U ? "\n" : ",\n") << "    \"" << JsonEscape(vec[i]) << "\"";
        }
        if (!vec.empty())
        {
            ofs << "\n  ";
        }
        ofs << "]" << (comma ? "," : "") << "\n";
    };
    dumpStrVec("failed_tests", failedNames, true);
    dumpStrVec("skipped_tests", skippedNames, true);
    const auto detDiffs = CbNt::Native::Tests::SnapshotNativeDetectedDiffs();
    ofs << "  \"detected_differences\": [";
    for (std::size_t di = 0U; di < detDiffs.size(); ++di)
    {
        const auto& d = detDiffs[di];
        const char* fName = (d.retChanged && d.retLenChanged)
            ? "expectedRet+expectedRetLen"
            : (d.retLenChanged ? "expectedRetLen" : "expectedRet");
        ofs << (di == 0U ? "\n" : ",\n")
            << std::format(
                "    {{ \"kind\": \"{}\", \"name\": \"{}\", \"case\": \"{}\", \"field\": \"{}\", "
                "\"expected_ret\": {}, \"actual_ret\": {}, \"expected_hex\": \"0x{:X}\", \"actual_hex\": \"0x{:X}\", "
                "\"ret_len_changed\": {}, \"expected_ret_len\": {}, \"actual_ret_len\": {} }}",
                JsonEscape(d.kind),
                JsonEscape(d.name),
                JsonEscape(d.caseName),
                fName,
                d.expectedRet,
                d.actualRet,
                d.expectedRet,
                d.actualRet,
                d.retLenChanged ? "true" : "false",
                d.expectedRetLen,
                d.actualRetLen);
    }
    ofs << (detDiffs.empty() ? "]\n" : "\n  ]\n");
    ofs << "}\n";
    return ofs.good();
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
    ParsedCliArgs parsed = ParseCliArguments(argc, argv);
    if (parsed.showHelpModes)
    {
        PrintModeHelp();
        return 0;
    }
    if (parsed.invalidMode)
    {
        const std::string msg = std::format(
            "Error: unknown --mode value '{}'. Expected one of: light, per-function, deep, all.\n",
            parsed.badArg);
        static_cast<void>(std::fwrite(msg.data(), 1U, msg.size(), stderr));
        return 2;
    }

    int gtestArgc = static_cast<int>(parsed.gtestArgv.size());
    ::testing::InitGoogleTest(&gtestArgc, parsed.gtestArgv.data());

    g_nativeMainThreadId.store(::GetCurrentThreadId(), std::memory_order_relaxed);
    ::SetUnhandledExceptionFilter(&NativeCrashDiagnosticFilter);
    ::testing::UnitTest::GetInstance()->listeners().Append(new ActiveNativeTestTracker());

    // Register dynamic table-driven suites so --gtest_list_tests and Test Explorer see every case.
    CbNt::Native::Tests::RegisterPerFunctionTests();
    CbNt::Native::Tests::RegisterNativeMultiModeTests();
    CbNt::Native::Tests::RegisterDeepEnumAndBoundsTests();
    CbNt::Native::Tests::RegisterNtDllMathBoundsTests();

    if (parsed.modeSpecified && parsed.mode != NativeTestMode::All)
    {
        if (!parsed.userPassedGtestFilter)
        {
            GTEST_FLAG_SET(filter, std::string{ ModePositivePattern(parsed.mode) });
        }
        else
        {
            const std::string current = GTEST_FLAG_GET(filter);
            const std::string_view exclude = ModeExclusionPattern(parsed.mode);
            if (!exclude.empty())
            {
                const char sep = (current.find('-') == std::string::npos) ? '-' : ':';
                GTEST_FLAG_SET(filter, std::format("{}{}{}", current, sep, exclude));
            }
        }
    }

    if (!parsed.updateTests && CbNt::TestSupport::IsAutoUpdateEnvEnabled())
    {
        parsed.updateTests = true;
    }
    if (parsed.updateTests && !parsed.updateDryRun)
    {
        CbNt::Native::Tests::SetNativeAutoUpdateMode(true);
    }

    const bool needSharedFixtures = !parsed.listTestsOnly && (parsed.mode != NativeTestMode::Light);
    const CbNt::Native::Tests::SharedFixturesScope fixturesScope{ needSharedFixtures };
    const int rc = RUN_ALL_TESTS();
    if (!parsed.listTestsOnly)
    {
        const ::testing::UnitTest* ut = ::testing::UnitTest::GetInstance();
        if (ut != nullptr)
        {
            const int passed = ut->successful_test_count();
            const int skipped = ut->skipped_test_count();
            const int failed = ut->failed_test_count();
            std::fprintf(
                stdout,
                "[NativeTests] Honest accounting: passed_live=%d | skipped_abi_verified_only=%d | failed=%d | total_ran=%d\n",
                passed,
                skipped,
                failed,
                ut->test_to_run_count());
            if (!parsed.exportBaselinePath.empty())
            {
                if (WriteNativeBaselineJson(parsed.exportBaselinePath, ut))
                {
                    std::fprintf(stdout, "[NativeTests] Exported live baseline JSON -> %s\n", parsed.exportBaselinePath.c_str());
                }
                else
                {
                    std::fprintf(stderr, "[NativeTests] Failed to write baseline JSON -> %s\n", parsed.exportBaselinePath.c_str());
                    return 2;
                }
            }
            if (!parsed.exportDiffsPath.empty())
            {
                if (!CbNt::Native::Tests::WriteNativeDiffsJson(parsed.exportDiffsPath))
                {
                    std::fprintf(stderr, "[NativeTests] Failed to write diffs JSON -> %s\n", parsed.exportDiffsPath.c_str());
                    return 2;
                }
                std::fprintf(stdout, "[NativeTests] Exported diffs JSON -> %s\n", parsed.exportDiffsPath.c_str());
            }
            if (parsed.updateTests)
            {
                const std::string argv0Str = (argc > 0 && argv != nullptr && argv[0] != nullptr) ? std::string{ argv[0] } : std::string{};
                const int updated = CbNt::Native::Tests::ApplyNativeAutoUpdates(
                    parsed.updateTestsDir, argv0Str, parsed.updateDryRun, parsed.updateSsn);
                if (updated < 0)
                {
                    return 2;
                }
            }
            if (parsed.strictNoSkip && skipped > 0)
            {
                std::fprintf(stderr, "[NativeTests] --strict-no-skip failed: %d test(s) were skipped.\n", skipped);
                return 2;
            }
        }
    }
    return rc;
}
