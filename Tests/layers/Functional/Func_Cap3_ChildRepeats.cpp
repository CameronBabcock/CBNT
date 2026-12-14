/// @file Func_Cap3_ChildRepeats.cpp
/// @brief Deterministic 2nd isolated `--child-exec` verification pass for layer child-only exports.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "../../Common/TestFixtures.h"

#include <gtest/gtest.h>

#include <array>
#include <string>

namespace
{
namespace Fix = CbNt::Testing;

void RunExpectZero(const char* const spec, const std::uint32_t timeoutMs = 20000U)
{
    const auto r = Fix::RunSelfChildProbe(spec, timeoutMs);
    ASSERT_TRUE(r.launched) << spec << " err=" << r.launchError << " out=" << r.output;
    EXPECT_FALSE(r.timedOut) << spec << " out=" << r.output;
    EXPECT_EQ(r.exitCode, 0U) << spec << " out=" << r.output;
}

void RunExpectCode(const char* const spec, const std::uint32_t expected, const std::uint32_t timeoutMs = 15000U)
{
    const auto r = Fix::RunSelfChildProbe(spec, timeoutMs);
    ASSERT_TRUE(r.launched) << spec << " err=" << r.launchError << " out=" << r.output;
    EXPECT_FALSE(r.timedOut) << spec << " out=" << r.output;
    EXPECT_EQ(r.exitCode, expected) << spec << " out=" << r.output;
}

void RunExpectNonZero(const char* const spec, const std::uint32_t timeoutMs = 15000U)
{
    const auto r = Fix::RunSelfChildProbe(spec, timeoutMs);
    ASSERT_TRUE(r.launched) << spec << " err=" << r.launchError << " out=" << r.output;
    EXPECT_FALSE(r.timedOut) << spec << " out=" << r.output;
    EXPECT_NE(r.exitCode, 0U) << spec << " out=" << r.output;
}
} // namespace

TEST(Func_Cap3_ChildRepeats_Layers, UcrtBaseIsolatedChildRepeats)
{
    RunExpectZero("ucrt_env_cwd_state", 15000U);
    RunExpectZero("ucrt_threads", 10000U);
    RunExpectZero("ucrt_spawn_exec", 20000U);
    RunExpectZero("ucrt_execv_live", 10000U);
    RunExpectCode("ucrt_exit_42", 42U, 8000U);
    RunExpectCode("ucrt__exit_43", 43U, 8000U);
    RunExpectCode("ucrt__Exit_44", 44U, 8000U);
    RunExpectCode("ucrt_quick_exit_45", 45U, 8000U);
    RunExpectCode("ucrt_o_exit_46", 46U, 8000U);
    RunExpectCode("ucrt_o__exit_47", 47U, 8000U);
    RunExpectCode("ucrt_abort", 3U, 8000U);
    RunExpectCode("ucrt_o_abort", 3U, 8000U);
    RunExpectCode("ucrt_terminate", 48U, 8000U);
    RunExpectCode("ucrt_o_raise_sigint", 3U, 8000U);

    RunExpectZero("ucrt_cap_stdin_readers", 12000U);
    RunExpectZero("ucrt_cap_o_cexit", 8000U);
    constexpr std::array<const char*, 10> kFatalSpecs{
        "ucrt_cap_assert", "ucrt_cap_wassert", "ucrt_cap_purecall", "ucrt_cap_o_purecall",
        "ucrt_cap_o_terminate", "ucrt_cap_std_terminate", "ucrt_cap_unexpected",
        "ucrt_cap_gsfailure", "ucrt_cap_invparam_noreturn", "ucrt_cap_o_invparam_noreturn",
    };
    for (const char* const spec : kFatalSpecs)
    {
        const auto res = Fix::RunSelfChildProbe(spec, 8000U);
        ASSERT_TRUE(res.launched) << spec;
        EXPECT_FALSE(res.timedOut) << spec;
        EXPECT_NE(res.exitCode, 121U) << spec;
    }

    RunExpectZero("wave1_ucrt_conio_rt", 12000U);
    RunExpectZero("wave1_ucrt_setjmp_longjmp", 12000U);
    RunExpectZero("wave1_ucrt_cxx_throw_typeof", 12000U);
    {
        const auto r = Fix::RunSelfChildProbe("wave1_ucrt_cxx_throw_wrap", 12000U);
        ASSERT_TRUE(r.launched);
        EXPECT_FALSE(r.timedOut);
        EXPECT_NE(r.exitCode, 121U);
        EXPECT_NE(r.exitCode, 0U);
    }
    {
        const auto r = Fix::RunSelfChildProbe("wave1_ucrt_local_unwind", 12000U);
        ASSERT_TRUE(r.launched);
        EXPECT_FALSE(r.timedOut);
    }

    constexpr std::array<const char*, 5> kWave4Ucrt{
        "wave4_ucrt_child_crt_state_fp_locale",
        "wave4_ucrt_child_env_cwd_umask_tmp",
        "wave4_ucrt_child_stdstreams_redirected",
        "wave4_ucrt_child_conio_detached",
        "wave4_ucrt_child_threads_spawn_exec",
    };
    for (const char* const spec : kWave4Ucrt)
    {
        RunExpectZero(spec, 15000U);
    }
    RunExpectZero("w4_ucrt_ss_eh_rtti", 15000U);
}

TEST(Func_Cap3_ChildRepeats_Layers, KernelBaseAndKernel32IsolatedChildRepeats)
{
    RunExpectZero("k32_global_state", 10000U);
    RunExpectCode("k32_exit_51", 51U, 8000U);
    RunExpectCode("k32_exit_52", 52U, 8000U);

    RunExpectZero("wave5_k32_global", 15000U);
    for (const char* const spec : { "wave5_k32_dbgbrk", "wave5_k32_deact_pv", "wave5_k32_rel_pv" })
    {
        RunExpectNonZero(spec, 15000U);
    }
    for (const char* const spec : { "wave5_k32_fatal_a", "wave5_k32_fatal_w" })
    {
        RunExpectZero(spec, 15000U);
    }
    {
        const auto rc = Fix::RunSelfChildProbe("wave5_k32_ctrl", 15000U);
        ASSERT_TRUE(rc.launched);
        EXPECT_FALSE(rc.timedOut);
    }

    constexpr std::array<const char*, 5> kW4K32Ok{
        "w4_k32_p1_console", "w4_k32_p1_proc_global", "w4_k32_p1_process_apis",
        "w4_k32_p1_basep_internals", "w4_k32_p1_ctrl_routine",
    };
    for (const char* const spec : kW4K32Ok) { RunExpectZero(spec, 20000U); }
    for (const char* const spec : { "w4_k32_p1_fatal_app_exit_a", "w4_k32_p1_fatal_app_exit_w" })
    {
        const auto r = Fix::RunSelfChildProbe(spec, 20000U);
        ASSERT_TRUE(r.launched) << spec;
        EXPECT_FALSE(r.timedOut) << spec;
        EXPECT_NE(r.exitCode, 99U) << spec;
    }
    for (const char* const spec : { "w4_k32_p1_fatal_exit", "w4_k32_p1_failfast" })
    {
        const auto r = Fix::RunSelfChildProbe(spec, 20000U);
        ASSERT_TRUE(r.launched) << spec;
        EXPECT_FALSE(r.timedOut) << spec;
        EXPECT_NE(r.exitCode, 0U) << spec;
        EXPECT_NE(r.exitCode, 99U) << spec;
    }

    RunExpectZero("wave5_kb_global", 15000U);
    constexpr std::array<const char*, 8> kW5KbState{
        "wave5_kb_state_nulls", "wave5_kb_state_live", "wave5_kb_appx_delay",
        "wave5_kb_nls_internal", "wave5_kb_pcw_psm", "wave5_kb_pkg_ext",
        "wave5_kb_gp_edp_ds", "wave5_kb_restricted",
    };
    for (const char* const spec : kW5KbState)
    {
        const auto rc = Fix::RunSelfChildProbe(spec, 30000U);
        ASSERT_TRUE(rc.launched) << spec;
        EXPECT_FALSE(rc.timedOut) << spec << " " << rc.output;
        EXPECT_TRUE(rc.exitCode == 0U || rc.exitCode == 0xC0000409U) << spec << " exit=" << rc.exitCode;
    }
    RunExpectCode("wave5_kb_exit_1", 42U, 15000U);
    RunExpectCode("wave5_kb_exit_2", 43U, 15000U);
    for (const char* const spec : { "wave5_kb_exit_4", "wave5_kb_exit_5", "wave5_kb_exit_7" })
    {
        RunExpectNonZero(spec, 30000U);
    }
    for (const char* const spec : { "wave5_kb_exit_8", "wave5_kb_exit_9" })
    {
        RunExpectZero(spec, 30000U);
    }
    for (const char* const spec : { "wave5_kb_exit_3", "wave5_kb_exit_6", "wave5_kb_exit_10" })
    {
        const auto rc = Fix::RunSelfChildProbe(spec, 30000U);
        ASSERT_TRUE(rc.launched) << spec;
        EXPECT_FALSE(rc.timedOut) << spec;
    }

    constexpr std::array<const char*, 5> kW4KbP2{
        "w4_kb_p2_console_and_stdio", "w4_kb_p2_wer_isolated",
        "w4_kb_p2_proc_thread_env_isolated", "w4_kb_p2_privileged_restricted_boundary",
        "w4_kb_p2_crt_and_subscriptions_isolated",
    };
    for (const char* const spec : kW4KbP2) { RunExpectZero(spec, 20000U); }
}

TEST(Func_Cap3_ChildRepeats_Layers, ComShellUiSecurityRpcIsolatedChildRepeats)
{
    RunExpectZero("wave2_advapi32_isolated", 15000U);
    RunExpectZero("wave2_sechost_isolated", 15000U);
    RunExpectZero("wave3_ole32_isolated", 15000U);
    RunExpectZero("wave3_rpcrt4_server_globals", 20000U);
    RunExpectZero("wave3_shell32_nocom", 10000U);
    RunExpectZero("wave3_shell32_isolated", 15000U);
    RunExpectZero("wave4_gdi32full_global", 15000U);
    RunExpectZero("wave4_user32_modal", 15000U);
    RunExpectZero("wave4_user32_global", 15000U);
    RunExpectCode("wave4_user32_rim_failfast", 0xC0000602U, 15000U);

    RunExpectZero("wave3_combase_isolated", 15000U);
    RunExpectZero("wave3_combase_apartments", 15000U);
    for (const char* const ffName : {
        "wave3_combase_failfast_1", "wave3_combase_failfast_1b",
        "wave3_combase_failfast_2", "wave3_combase_failfast_2b",
        "wave3_combase_failfast_3", "wave3_combase_failfast_3b"
#if defined(_M_X64)
        , "wave3_combase_failfast_4"
#endif
    })
    {
        RunExpectNonZero(ffName, 15000U);
    }
#if defined(_M_X64)
    RunExpectZero("wave3_combase_failfast_4b", 15000U);
#endif
}
