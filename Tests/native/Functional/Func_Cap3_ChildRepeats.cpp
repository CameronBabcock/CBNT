/// @file Func_Cap3_ChildRepeats.cpp
/// @brief Deterministic 2nd isolated `--child-exec` verification pass for native child-only exports.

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

#if defined(_M_AMD64)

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

TEST(Func_Cap3_ChildRepeats_Native, NtDllAndWin32uIsolatedChildRepeats)
{
    RunExpectZero("w5_nt_ra_global_rt", 20000U);
    RunExpectZero("w5_nt_ra_lowil_priv", 20000U);
    RunExpectCode("w5_nt_ra_exitproc_a", 42U, 15000U);
    RunExpectCode("w5_nt_ra_exitproc_b", 73U, 15000U);
    RunExpectNonZero("w5_nt_ra_appverif", 15000U);
    RunExpectNonZero("w5_nt_ra_assert", 15000U);

    RunExpectZero("w5_nt_rc_security_privs", 15000U);
    RunExpectZero("wave4_win32u_global", 15000U);

    RunExpectZero("wave5_nt_global", 15000U);
    constexpr std::array<const char*, 8> kNtWave5NonZero{
        "wave5_nt_brk1", "wave5_nt_brk2", "wave5_nt_hijack", "wave5_nt_noncont",
        "wave5_nt_tpunrec", "wave5_nt_appver", "wave5_nt_assert", "wave5_nt_notowner",
    };
    for (const char* const spec : kNtWave5NonZero)
    {
        RunExpectNonZero(spec, 15000U);
    }
    RunExpectCode("wave5_nt_appx", 0x060C201EU, 15000U);
    RunExpectZero("wave5_nt_brk3", 15000U);
}

#endif // defined(_M_AMD64)
