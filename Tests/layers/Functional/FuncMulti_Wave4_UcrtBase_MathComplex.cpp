/// @file FuncMulti_Wave4_UcrtBase_MathComplex.cpp
/// @brief Production-grade C++23 RAII multi-mode mathematical, complex, Dinkumware internal,
///        float-string conversion, variadic file-open, and child-isolated exec/spawn verification
///        closing 100% of the 269 Wave 4 `ucrtbase.dll` math/complex/variadic gap exports on
///        Windows 11 (x64 & Win32, Admin & Standard User, Full Page Heap clean).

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
#include <cerrno>
#include <cfloat>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <expected>
#include <fcntl.h>
#include <limits>
#include <share.h>
#include <string>
#include <string_view>
#include <sys/stat.h>

namespace
{

namespace UCRT = CbNt::Layers::UcrtBase;
namespace Fix = CbNt::Testing;

using CbNt::Layers::CrtComplex;
using CbNt::Layers::DComplex;
using CbNt::Layers::FComplex;
using CbNt::Layers::LComplex;
using CbNt::LoadError;
using CbNt::LoadErrorCode;
using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValNe;

// ============================================================================
// RAII Guards for UCRT Locale Objects and Low-Level File Descriptors
// ============================================================================

class ScopedCLocale final
{
public:
    explicit ScopedCLocale(const char* name = "C") noexcept
    {
        const auto res = UCRT::Invoke_create_locale(0 /*LC_ALL*/, name);
        if (res.has_value())
        {
            m_locale = *res;
        }
    }

    ScopedCLocale(const ScopedCLocale&) = delete;
    ScopedCLocale& operator=(const ScopedCLocale&) = delete;

    ~ScopedCLocale() noexcept
    {
        if (m_locale != nullptr)
        {
            const auto rFree = UCRT::Invoke_free_locale(m_locale);
            static_cast<void>(rFree);
            m_locale = nullptr;
        }
    }

    [[nodiscard]] _locale_t Get() const noexcept { return m_locale; }
    [[nodiscard]] bool Valid() const noexcept { return m_locale != nullptr; }

private:
    _locale_t m_locale{ nullptr };
};

class ScopedCrtFd final
{
public:
    explicit ScopedCrtFd(std::int32_t fd = -1) noexcept : m_fd(fd) {}
    ScopedCrtFd(const ScopedCrtFd&) = delete;
    ScopedCrtFd& operator=(const ScopedCrtFd&) = delete;

    ~ScopedCrtFd() noexcept
    {
        Reset();
    }

    void Reset(std::int32_t newFd = -1) noexcept
    {
        if (m_fd >= 0)
        {
            const auto rClose = UCRT::Invoke_close(m_fd);
            CbNt::Testing::ExpectValEq(rClose, 0, "_close[owned descriptor]");
        }
        m_fd = newFd;
    }

    [[nodiscard]] std::int32_t Get() const noexcept { return m_fd; }
    [[nodiscard]] bool Valid() const noexcept { return m_fd >= 0; }

private:
    std::int32_t m_fd{ -1 };
};

// ============================================================================
// Strictly Falsifiable Floating-Point & Complex Outcome Assertions
// ============================================================================

inline void ExpectDoubleNear(
    const std::expected<double, LoadError>& res,
    const double expected,
    const double absTol,
    const char* label)
{
    ASSERT_TRUE(res.has_value()) << label;
    EXPECT_TRUE(std::isfinite(*res)) << label;
    EXPECT_NEAR(*res, expected, absTol) << label;
}

inline void ExpectFloatNear(
    const std::expected<float, LoadError>& res,
    const float expected,
    const double absTol,
    const char* label)
{
    ASSERT_TRUE(res.has_value()) << label;
    EXPECT_TRUE(std::isfinite(*res)) << label;
    EXPECT_NEAR(static_cast<double>(*res), static_cast<double>(expected), absTol) << label;
}

inline void ExpectDoubleNan(const std::expected<double, LoadError>& res, const char* label)
{
    ASSERT_TRUE(res.has_value()) << label;
    EXPECT_TRUE(std::isnan(*res)) << label;
}

inline void ExpectFloatNan(const std::expected<float, LoadError>& res, const char* label)
{
    ASSERT_TRUE(res.has_value()) << label;
    EXPECT_TRUE(std::isnan(*res)) << label;
}

inline void ExpectDComplexNear(
    const std::expected<DComplex, LoadError>& res,
    const double expectedRe,
    const double expectedIm,
    const double absTol,
    const char* label)
{
    ASSERT_TRUE(res.has_value()) << label;
    EXPECT_TRUE(std::isfinite(res->val[0])) << label << " [re]";
    EXPECT_TRUE(std::isfinite(res->val[1])) << label << " [im]";
    EXPECT_NEAR(res->val[0], expectedRe, absTol) << label << " [re]";
    EXPECT_NEAR(res->val[1], expectedIm, absTol) << label << " [im]";
}

inline void ExpectFComplexNear(
    const std::expected<FComplex, LoadError>& res,
    const float expectedRe,
    const float expectedIm,
    const double absTol,
    const char* label)
{
    ASSERT_TRUE(res.has_value()) << label;
    EXPECT_TRUE(std::isfinite(res->val[0])) << label << " [re]";
    EXPECT_TRUE(std::isfinite(res->val[1])) << label << " [im]";
    EXPECT_NEAR(static_cast<double>(res->val[0]), static_cast<double>(expectedRe), absTol) << label << " [re]";
    EXPECT_NEAR(static_cast<double>(res->val[1]), static_cast<double>(expectedIm), absTol) << label << " [im]";
}

inline void ExpectLComplexNear(
    const std::expected<LComplex, LoadError>& res,
    const double expectedRe,
    const double expectedIm,
    const double absTol,
    const char* label)
{
    ASSERT_TRUE(res.has_value()) << label;
    const double re = static_cast<double>(res->val[0]);
    const double im = static_cast<double>(res->val[1]);
    EXPECT_TRUE(std::isfinite(re)) << label << " [re]";
    EXPECT_TRUE(std::isfinite(im)) << label << " [im]";
    EXPECT_NEAR(re, expectedRe, absTol) << label << " [re]";
    EXPECT_NEAR(im, expectedIm, absTol) << label << " [im]";
}

inline void ExpectX64OnlyInt32Eq(
    const std::expected<std::int32_t, LoadError>& res,
    const std::int32_t expectedX64,
    const char* label)
{
    if constexpr (sizeof(void*) == 8U)
    {
        ASSERT_TRUE(res.has_value()) << label;
        EXPECT_EQ(*res, expectedX64) << label;
    }
    else
    {
        ASSERT_FALSE(res.has_value()) << label;
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
}

inline void ExpectX64OnlyFloatNear(
    const std::expected<float, LoadError>& res,
    const float expectedX64,
    const double absTol,
    const char* label)
{
    if constexpr (sizeof(void*) == 8U)
    {
        ASSERT_TRUE(res.has_value()) << label;
        EXPECT_TRUE(std::isfinite(*res)) << label;
        EXPECT_NEAR(static_cast<double>(*res), static_cast<double>(expectedX64), absTol) << label;
    }
    else
    {
        ASSERT_FALSE(res.has_value()) << label;
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
}

[[nodiscard]] std::string WideToAsciiPath(const std::wstring& widePath)
{
    const int needed = ::WideCharToMultiByte(
        CP_ACP, 0U, widePath.c_str(), static_cast<int>(widePath.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0)
    {
        return {};
    }
    std::string out(static_cast<std::size_t>(needed), '\0');
    const int written = ::WideCharToMultiByte(
        CP_ACP, 0U, widePath.c_str(), static_cast<int>(widePath.size()), out.data(), needed, nullptr, nullptr);
    if (written != needed)
    {
        return {};
    }
    return out;
}

// ============================================================================
// Child-Isolated Worker: --child-exec=wave4_ucrt_math_var_isolated
// Safely exercises `_except1` / `_o__except1` (which restore raw hardware FP
// control words) and all 16 variadic `_exec*` / `_spawn*` exports in an
// isolated child process with zero host process pollution.
// ============================================================================

int ChildWave4UcrtMathVarIsolated()
{
    ChildOutcomeTracker v;

    // 1. _except1 / _o__except1 with masked hardware FP control word + save/restore
    {
        std::uint32_t savedCw = 0U;
        v.VerifyEq(UCRT::Invoke_controlfp_s(&savedCw, 0U, 0U), 0ULL, "_controlfp_s[save]");

        constexpr std::size_t kMaskedHwCw = (sizeof(void*) == 8U) ? 0x1F80U : 0x027FU;

        const auto rEx1 = UCRT::Invoke_except1(0, 0, 2.0, 4.5, kMaskedHwCw);
        v.VerifyCond(rEx1.has_value() && std::isfinite(*rEx1) && std::fabs(*rEx1 - 4.5) < 1e-12, "_except1[no_flag_pass_4.5]");

        const auto rEx1Neg = UCRT::Invoke_except1(0, 0, -1.5, -9.25, kMaskedHwCw);
        v.VerifyCond(rEx1Neg.has_value() && std::isfinite(*rEx1Neg) && std::fabs(*rEx1Neg - (-9.25)) < 1e-12, "_except1[no_flag_pass_neg]");

        const auto rOEx1 = UCRT::Invoke_o_except1(0, 0, 3.0, 7.25, kMaskedHwCw);
        v.VerifyCond(rOEx1.has_value() && std::isfinite(*rOEx1) && std::fabs(*rOEx1 - 7.25) < 1e-12, "_o__except1[no_flag_pass_7.25]");

        const auto rOEx1Neg = UCRT::Invoke_o_except1(0, 0, 5.0, -3.5, kMaskedHwCw);
        v.VerifyCond(rOEx1Neg.has_value() && std::isfinite(*rOEx1Neg) && std::fabs(*rOEx1Neg - (-3.5)) < 1e-12, "_o__except1[no_flag_pass_neg]");

        std::uint32_t restoredCw = 0U;
        v.VerifyEq(UCRT::Invoke_controlfp_s(&restoredCw, savedCw, 0xFFFFFFFFU), 0ULL, "_controlfp_s[restore]");
    }

    // 2. All 16 variadic _exec* / _spawn* exports against guaranteed nonexistent path in ScopedTempDir
    Fix::ScopedTempDir tmpDir(L"cbnt_w4_exec");
    v.VerifyCond(tmpDir.Valid(), "ScopedTempDir[w4_exec]");
    if (!tmpDir.Valid())
    {
        return v.ExitCode();
    }

    const std::wstring missingW = tmpDir.ChildPath(L"cbnt_no_such_w4_exec.exe");
    const std::string missingA = WideToAsciiPath(missingW);
    v.VerifyCond(!missingA.empty(), "WideToAsciiPath[missingA]");

    const auto rErrnoPtr = UCRT::Invoke_errno();
    v.VerifyNonNull(rErrnoPtr, "_errno");
    std::int32_t* const pErrno = rErrnoPtr.has_value() ? *rErrnoPtr : nullptr;

    const char* const envA[2] = { "CBNT_W4_ISOLATED=1", nullptr };
    const wchar_t* const envW[2] = { L"CBNT_W4_ISOLATED=1", nullptr };
    constexpr const char* kNullA = nullptr;
    constexpr const wchar_t* kNullW = nullptr;
    constexpr std::int32_t kPWait = 0;   // _P_WAIT
    constexpr std::int32_t kPNowait = 1; // _P_NOWAIT

    auto checkEnoent = [&](const char* label) {
        if (pErrno != nullptr)
        {
            v.VerifyCond(*pErrno == ENOENT, label);
        }
    };

    // Narrow _exec* variadics (4)
    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_execl(missingA.c_str(), "cbnt_w4_arg0", kNullA), -1, "_execl[enoent]"); checkEnoent("_execl[enoent]");

    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_execle(missingA.c_str(), "cbnt_w4_arg0", kNullA, envA), -1, "_execle[enoent]"); checkEnoent("_execle[enoent]");

    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_execlp(missingA.c_str(), "cbnt_w4_arg0", kNullA), -1, "_execlp[enoent]"); checkEnoent("_execlp[enoent]");

    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_execlpe(missingA.c_str(), "cbnt_w4_arg0", kNullA, envA), -1, "_execlpe[enoent]"); checkEnoent("_execlpe[enoent]");

    // Wide _wexec* variadics (4)
    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_wexecl(missingW.c_str(), L"cbnt_w4_arg0", kNullW), -1, "_wexecl[enoent]"); checkEnoent("_wexecl[enoent]");

    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_wexecle(missingW.c_str(), L"cbnt_w4_arg0", kNullW, envW), -1, "_wexecle[enoent]"); checkEnoent("_wexecle[enoent]");

    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_wexeclp(missingW.c_str(), L"cbnt_w4_arg0", kNullW), -1, "_wexeclp[enoent]"); checkEnoent("_wexeclp[enoent]");

    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_wexeclpe(missingW.c_str(), L"cbnt_w4_arg0", kNullW, envW), -1, "_wexeclpe[enoent]"); checkEnoent("_wexeclpe[enoent]");

    // Narrow _spawn* variadics (4) — both _P_WAIT and _P_NOWAIT modes
    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_spawnl(kPWait, missingA.c_str(), "cbnt_w4_arg0", kNullA), -1, "_spawnl[p_wait_enoent]"); checkEnoent("_spawnl[p_wait_enoent]");
    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_spawnl(kPNowait, missingA.c_str(), "cbnt_w4_arg0", kNullA), -1, "_spawnl[p_nowait_enoent]"); checkEnoent("_spawnl[p_nowait_enoent]");

    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_spawnle(kPWait, missingA.c_str(), "cbnt_w4_arg0", kNullA, envA), -1, "_spawnle[p_wait_enoent]"); checkEnoent("_spawnle[p_wait_enoent]");
    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_spawnle(kPNowait, missingA.c_str(), "cbnt_w4_arg0", kNullA, envA), -1, "_spawnle[p_nowait_enoent]"); checkEnoent("_spawnle[p_nowait_enoent]");

    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_spawnlp(kPWait, missingA.c_str(), "cbnt_w4_arg0", kNullA), -1, "_spawnlp[p_wait_enoent]"); checkEnoent("_spawnlp[p_wait_enoent]");
    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_spawnlp(kPNowait, missingA.c_str(), "cbnt_w4_arg0", kNullA), -1, "_spawnlp[p_nowait_enoent]"); checkEnoent("_spawnlp[p_nowait_enoent]");

    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_spawnlpe(kPWait, missingA.c_str(), "cbnt_w4_arg0", kNullA, envA), -1, "_spawnlpe[p_wait_enoent]"); checkEnoent("_spawnlpe[p_wait_enoent]");
    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_spawnlpe(kPNowait, missingA.c_str(), "cbnt_w4_arg0", kNullA, envA), -1, "_spawnlpe[p_nowait_enoent]"); checkEnoent("_spawnlpe[p_nowait_enoent]");

    // Wide _wspawn* variadics (4) — both _P_WAIT and _P_NOWAIT modes
    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_wspawnl(kPWait, missingW.c_str(), L"cbnt_w4_arg0", kNullW), -1, "_wspawnl[p_wait_enoent]"); checkEnoent("_wspawnl[p_wait_enoent]");
    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_wspawnl(kPNowait, missingW.c_str(), L"cbnt_w4_arg0", kNullW), -1, "_wspawnl[p_nowait_enoent]"); checkEnoent("_wspawnl[p_nowait_enoent]");

    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_wspawnle(kPWait, missingW.c_str(), L"cbnt_w4_arg0", kNullW, envW), -1, "_wspawnle[p_wait_enoent]"); checkEnoent("_wspawnle[p_wait_enoent]");
    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_wspawnle(kPNowait, missingW.c_str(), L"cbnt_w4_arg0", kNullW, envW), -1, "_wspawnle[p_nowait_enoent]"); checkEnoent("_wspawnle[p_nowait_enoent]");

    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_wspawnlp(kPWait, missingW.c_str(), L"cbnt_w4_arg0", kNullW), -1, "_wspawnlp[p_wait_enoent]"); checkEnoent("_wspawnlp[p_wait_enoent]");
    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_wspawnlp(kPNowait, missingW.c_str(), L"cbnt_w4_arg0", kNullW), -1, "_wspawnlp[p_nowait_enoent]"); checkEnoent("_wspawnlp[p_nowait_enoent]");

    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_wspawnlpe(kPWait, missingW.c_str(), L"cbnt_w4_arg0", kNullW, envW), -1, "_wspawnlpe[p_wait_enoent]"); checkEnoent("_wspawnlpe[p_wait_enoent]");
    if (pErrno != nullptr) { *pErrno = 0; }
    v.VerifyEq(UCRT::Invoke_wspawnlpe(kPNowait, missingW.c_str(), L"cbnt_w4_arg0", kNullW, envW), -1, "_wspawnlpe[p_nowait_enoent]"); checkEnoent("_wspawnlpe[p_nowait_enoent]");

    return v.ExitCode();
}

static const Fix::ChildSpecRegistrar kRegWave4UcrtMathVar(
    "wave4_ucrt_math_var_isolated",
    &ChildWave4UcrtMathVarIsolated);

} // namespace

// ============================================================================
// 1. Complex Multiplication, Legacy _cabs, Accessors, Conjugate, Proj, & Norm
// ============================================================================
TEST(Func_Wave4_UcrtBase_MathComplex, ComplexArithmeticAndBasicAccessors)
{
    constexpr double kPiOver4 = 0.785398163397448309616;
    constexpr double kTolD = 1e-12;
    constexpr double kTolF = 1e-5;

    const DComplex dz1{{ 3.0, 4.0 }};
    const DComplex dz2{{ 1.0, -2.0 }};
    const FComplex fz1{{ 3.0f, 4.0f }};
    const FComplex fz2{{ 1.0f, -2.0f }};
    const LComplex lz1{{ 3.0L, 4.0L }};
    const LComplex lz2{{ 1.0L, -2.0L }};

    // (3 + 4i) * (1 - 2i) = (3 + 8) + (-6 + 4)i = 11 - 2i
    ExpectDComplexNear(UCRT::Invoke_Cmulcc(dz1, dz2), 11.0, -2.0, kTolD, "_Cmulcc");
    ExpectDComplexNear(UCRT::Invoke_Cmulcr(dz1, 2.5), 7.5, 10.0, kTolD, "_Cmulcr");
    ExpectFComplexNear(UCRT::Invoke_FCmulcc(fz1, fz2), 11.0f, -2.0f, kTolF, "_FCmulcc");
    ExpectFComplexNear(UCRT::Invoke_FCmulcr(fz1, 2.5f), 7.5f, 10.0f, kTolF, "_FCmulcr");
    ExpectLComplexNear(UCRT::Invoke_LCmulcc(lz1, lz2), 11.0, -2.0, kTolD, "_LCmulcc");
    ExpectLComplexNear(UCRT::Invoke_LCmulcr(lz1, 2.5), 7.5, 10.0, kTolD, "_LCmulcr");

    // Legacy struct _complex _cabs & _o__cabs
    ExpectDoubleNear(UCRT::Invoke_cabs(CrtComplex{ 3.0, 4.0 }), 5.0, kTolD, "_cabs[3,4]");
    ExpectDoubleNear(UCRT::Invoke_cabs(CrtComplex{ -5.0, 12.0 }), 13.0, kTolD, "_cabs[-5,12]");
    ExpectDoubleNear(UCRT::Invoke_o_cabs(CrtComplex{ 8.0, 15.0 }), 17.0, kTolD, "_o__cabs[8,15]");

    // Magnitude (cabs*), Phase (carg*), Real/Imag (creal*, cimag*), Squared Norm (norm*)
    ExpectDoubleNear(UCRT::Invokecabs(dz1), 5.0, kTolD, "cabs");
    ExpectFloatNear(UCRT::Invokecabsf(fz1), 5.0f, kTolF, "cabsf");
    ExpectDoubleNear(UCRT::Invokecabsl(lz1), 5.0, kTolD, "cabsl");

    ExpectDoubleNear(UCRT::Invokecarg(DComplex{{ 1.0, 1.0 }}), kPiOver4, 1e-10, "carg");
    ExpectFloatNear(UCRT::Invokecargf(FComplex{{ 1.0f, 1.0f }}), static_cast<float>(kPiOver4), kTolF, "cargf");
    ExpectDoubleNear(UCRT::Invokecargl(LComplex{{ 1.0L, 1.0L }}), kPiOver4, 1e-10, "cargl");

    ExpectDoubleNear(UCRT::Invokecreal(dz1), 3.0, kTolD, "creal");
    ExpectFloatNear(UCRT::Invokecrealf(fz1), 3.0f, kTolF, "crealf");
    ExpectDoubleNear(UCRT::Invokecreall(lz1), 3.0, kTolD, "creall");

    ExpectDoubleNear(UCRT::Invokecimag(dz1), 4.0, kTolD, "cimag");
    ExpectFloatNear(UCRT::Invokecimagf(fz1), 4.0f, kTolF, "cimagf");
    ExpectDoubleNear(UCRT::Invokecimagl(lz1), 4.0, kTolD, "cimagl");

    ExpectDoubleNear(UCRT::Invokenorm(dz1), 25.0, kTolD, "norm");
    ExpectFloatNear(UCRT::Invokenormf(fz1), 25.0f, kTolF, "normf");
    ExpectDoubleNear(UCRT::Invokenorml(lz1), 25.0, kTolD, "norml");

    // Complex conjugate
    ExpectDComplexNear(UCRT::Invokeconj(dz1), 3.0, -4.0, kTolD, "conj");
    ExpectFComplexNear(UCRT::Invokeconjf(fz1), 3.0f, -4.0f, kTolF, "conjf");
    ExpectLComplexNear(UCRT::Invokeconjl(lz1), 3.0, -4.0, kTolD, "conjl");

    // Riemann sphere projection: finite identity + infinite pole projection
    ExpectDComplexNear(UCRT::Invokecproj(dz1), 3.0, 4.0, kTolD, "cproj[finite]");
    ExpectFComplexNear(UCRT::Invokecprojf(fz1), 3.0f, 4.0f, kTolF, "cprojf[finite]");
    ExpectLComplexNear(UCRT::Invokecprojl(lz1), 3.0, 4.0, kTolD, "cprojl[finite]");

    const double dInf = std::numeric_limits<double>::infinity();
    const float fInf = std::numeric_limits<float>::infinity();
    const auto rProjInfD = UCRT::Invokecproj(DComplex{{ -dInf, -2.0 }});
    ASSERT_TRUE(rProjInfD.has_value());
    EXPECT_TRUE(std::isinf(rProjInfD->val[0]) && rProjInfD->val[0] > 0.0);
    EXPECT_EQ(rProjInfD->val[1], 0.0);
    EXPECT_TRUE(std::signbit(rProjInfD->val[1]));

    const auto rProjInfF = UCRT::Invokecprojf(FComplex{{ -fInf, -2.0f }});
    ASSERT_TRUE(rProjInfF.has_value());
    EXPECT_TRUE(std::isinf(rProjInfF->val[0]) && rProjInfF->val[0] > 0.0f);
    EXPECT_EQ(rProjInfF->val[1], 0.0f);
    EXPECT_TRUE(std::signbit(rProjInfF->val[1]));

    const auto rProjInfL = UCRT::Invokecprojl(LComplex{{ -static_cast<long double>(dInf), -2.0L }});
    ASSERT_TRUE(rProjInfL.has_value());
    EXPECT_TRUE(std::isinf(static_cast<double>(rProjInfL->val[0])) && rProjInfL->val[0] > 0.0L);
    EXPECT_EQ(static_cast<double>(rProjInfL->val[1]), 0.0);
    EXPECT_TRUE(std::signbit(static_cast<double>(rProjInfL->val[1])));
}

// ============================================================================
// 2. Complex Exponential, Log, Power, Sqrt, Trig, Hyperbolic, & Inverses
// ============================================================================
TEST(Func_Wave4_UcrtBase_MathComplex, ComplexTranscendentalAndInverseIdentities)
{
    constexpr double kA = 0.5;
    constexpr double kB = 0.25;
    constexpr float kAF = 0.5f;
    constexpr float kBF = 0.25f;
    constexpr double kTolD = 1e-10;
    constexpr double kTolF = 1e-4;

    const DComplex dz{{ kA, kB }};
    const FComplex fz{{ kAF, kBF }};
    const LComplex lz{{ static_cast<long double>(kA), static_cast<long double>(kB) }};

    // cexp* & clog* round-trip: clog(cexp(a + bi)) = a + bi for b in (-pi, pi)
    const double expRe = std::exp(kA) * std::cos(kB);
    const double expIm = std::exp(kA) * std::sin(kB);
    const auto rExpD = UCRT::Invokecexp(dz);
    ExpectDComplexNear(rExpD, expRe, expIm, kTolD, "cexp");
    ExpectDComplexNear(UCRT::Invokeclog(*rExpD), kA, kB, kTolD, "clog(cexp)");

    const auto rExpF = UCRT::Invokecexpf(fz);
    ExpectFComplexNear(rExpF, static_cast<float>(expRe), static_cast<float>(expIm), kTolF, "cexpf");
    ExpectFComplexNear(UCRT::Invokeclogf(*rExpF), kAF, kBF, kTolF, "clogf(cexpf)");

    const auto rExpL = UCRT::Invokecexpl(lz);
    ExpectLComplexNear(rExpL, expRe, expIm, kTolD, "cexpl");
    ExpectLComplexNear(UCRT::Invokeclogl(*rExpL), kA, kB, kTolD, "clogl(cexpl)");

    // clog10*: log10(100 + 0i) = (2, 0)
    ExpectDComplexNear(UCRT::Invokeclog10(DComplex{{ 100.0, 0.0 }}), 2.0, 0.0, kTolD, "clog10");
    ExpectFComplexNear(UCRT::Invokeclog10f(FComplex{{ 100.0f, 0.0f }}), 2.0f, 0.0f, kTolF, "clog10f");
    ExpectLComplexNear(UCRT::Invokeclog10l(LComplex{{ 100.0L, 0.0L }}), 2.0, 0.0, kTolD, "clog10l");

    // cpow*: (1 + i)^2 = 0 + 2i
    ExpectDComplexNear(UCRT::Invokecpow(DComplex{{ 1.0, 1.0 }}, DComplex{{ 2.0, 0.0 }}), 0.0, 2.0, kTolD, "cpow");
    ExpectFComplexNear(UCRT::Invokecpowf(FComplex{{ 1.0f, 1.0f }}, FComplex{{ 2.0f, 0.0f }}), 0.0f, 2.0f, kTolF, "cpowf");
    ExpectLComplexNear(UCRT::Invokecpowl(LComplex{{ 1.0L, 1.0L }}, LComplex{{ 2.0L, 0.0L }}), 0.0, 2.0, kTolD, "cpowl");

    // csqrt*: sqrt(3 + 4i) = 2 + i
    ExpectDComplexNear(UCRT::Invokecsqrt(DComplex{{ 3.0, 4.0 }}), 2.0, 1.0, kTolD, "csqrt");
    ExpectFComplexNear(UCRT::Invokecsqrtf(FComplex{{ 3.0f, 4.0f }}), 2.0f, 1.0f, kTolF, "csqrtf");
    ExpectLComplexNear(UCRT::Invokecsqrtl(LComplex{{ 3.0L, 4.0L }}), 2.0, 1.0, kTolD, "csqrtl");

    // csin* / casin*
    const double sinRe = std::sin(kA) * std::cosh(kB);
    const double sinIm = std::cos(kA) * std::sinh(kB);
    const auto rSinD = UCRT::Invokecsin(dz);
    ExpectDComplexNear(rSinD, sinRe, sinIm, kTolD, "csin");
    ExpectDComplexNear(UCRT::Invokecasin(*rSinD), kA, kB, kTolD, "casin(csin)");

    const auto rSinF = UCRT::Invokecsinf(fz);
    ExpectFComplexNear(rSinF, static_cast<float>(sinRe), static_cast<float>(sinIm), kTolF, "csinf");
    ExpectFComplexNear(UCRT::Invokecasinf(*rSinF), kAF, kBF, kTolF, "casinf(csinf)");

    const auto rSinL = UCRT::Invokecsinl(lz);
    ExpectLComplexNear(rSinL, sinRe, sinIm, kTolD, "csinl");
    ExpectLComplexNear(UCRT::Invokecasinl(*rSinL), kA, kB, kTolD, "casinl(csinl)");

    // ccos* / cacos*
    const double cosRe = std::cos(kA) * std::cosh(kB);
    const double cosIm = -std::sin(kA) * std::sinh(kB);
    const auto rCosD = UCRT::Invokeccos(dz);
    ExpectDComplexNear(rCosD, cosRe, cosIm, kTolD, "ccos");
    ExpectDComplexNear(UCRT::Invokecacos(*rCosD), kA, kB, kTolD, "cacos(ccos)");

    const auto rCosF = UCRT::Invokeccosf(fz);
    ExpectFComplexNear(rCosF, static_cast<float>(cosRe), static_cast<float>(cosIm), kTolF, "ccosf");
    ExpectFComplexNear(UCRT::Invokecacosf(*rCosF), kAF, kBF, kTolF, "cacosf(ccosf)");

    const auto rCosL = UCRT::Invokeccosl(lz);
    ExpectLComplexNear(rCosL, cosRe, cosIm, kTolD, "ccosl");
    ExpectLComplexNear(UCRT::Invokecacosl(*rCosL), kA, kB, kTolD, "cacosl(ccosl)");

    // ctan* / catan*
    const double tanDen = std::cos(2.0 * kA) + std::cosh(2.0 * kB);
    const double tanRe = std::sin(2.0 * kA) / tanDen;
    const double tanIm = std::sinh(2.0 * kB) / tanDen;
    const auto rTanD = UCRT::Invokectan(dz);
    ExpectDComplexNear(rTanD, tanRe, tanIm, kTolD, "ctan");
    ExpectDComplexNear(UCRT::Invokecatan(*rTanD), kA, kB, kTolD, "catan(ctan)");

    const auto rTanF = UCRT::Invokectanf(fz);
    ExpectFComplexNear(rTanF, static_cast<float>(tanRe), static_cast<float>(tanIm), kTolF, "ctanf");
    ExpectFComplexNear(UCRT::Invokecatanf(*rTanF), kAF, kBF, kTolF, "catanf(ctanf)");

    const auto rTanL = UCRT::Invokectanl(lz);
    ExpectLComplexNear(rTanL, tanRe, tanIm, kTolD, "ctanl");
    ExpectLComplexNear(UCRT::Invokecatanl(*rTanL), kA, kB, kTolD, "catanl(ctanl)");

    // csinh* / casinh*
    const double sinhRe = std::sinh(kA) * std::cos(kB);
    const double sinhIm = std::cosh(kA) * std::sin(kB);
    const auto rSinhD = UCRT::Invokecsinh(dz);
    ExpectDComplexNear(rSinhD, sinhRe, sinhIm, kTolD, "csinh");
    ExpectDComplexNear(UCRT::Invokecasinh(*rSinhD), kA, kB, kTolD, "casinh(csinh)");

    const auto rSinhF = UCRT::Invokecsinhf(fz);
    ExpectFComplexNear(rSinhF, static_cast<float>(sinhRe), static_cast<float>(sinhIm), kTolF, "csinhf");
    ExpectFComplexNear(UCRT::Invokecasinhf(*rSinhF), kAF, kBF, kTolF, "casinhf(csinhf)");

    const auto rSinhL = UCRT::Invokecsinhl(lz);
    ExpectLComplexNear(rSinhL, sinhRe, sinhIm, kTolD, "csinhl");
    ExpectLComplexNear(UCRT::Invokecasinhl(*rSinhL), kA, kB, kTolD, "casinhl(csinhl)");

    // ccosh* / cacosh*
    const double coshRe = std::cosh(kA) * std::cos(kB);
    const double coshIm = std::sinh(kA) * std::sin(kB);
    const auto rCoshD = UCRT::Invokeccosh(dz);
    ExpectDComplexNear(rCoshD, coshRe, coshIm, kTolD, "ccosh");
    ExpectDComplexNear(UCRT::Invokecacosh(*rCoshD), kA, kB, kTolD, "cacosh(ccosh)");

    const auto rCoshF = UCRT::Invokeccoshf(fz);
    ExpectFComplexNear(rCoshF, static_cast<float>(coshRe), static_cast<float>(coshIm), kTolF, "ccoshf");
    ExpectFComplexNear(UCRT::Invokecacoshf(*rCoshF), kAF, kBF, kTolF, "cacoshf(ccoshf)");

    const auto rCoshL = UCRT::Invokeccoshl(lz);
    ExpectLComplexNear(rCoshL, coshRe, coshIm, kTolD, "ccoshl");
    ExpectLComplexNear(UCRT::Invokecacoshl(*rCoshL), kA, kB, kTolD, "cacoshl(ccoshl)");

    // ctanh* / catanh*
    const double tanhDen = std::cosh(2.0 * kA) + std::cos(2.0 * kB);
    const double tanhRe = std::sinh(2.0 * kA) / tanhDen;
    const double tanhIm = std::sin(2.0 * kB) / tanhDen;
    const auto rTanhD = UCRT::Invokectanh(dz);
    ExpectDComplexNear(rTanhD, tanhRe, tanhIm, kTolD, "ctanh");
    ExpectDComplexNear(UCRT::Invokecatanh(*rTanhD), kA, kB, kTolD, "catanh(ctanh)");

    const auto rTanhF = UCRT::Invokectanhf(fz);
    ExpectFComplexNear(rTanhF, static_cast<float>(tanhRe), static_cast<float>(tanhIm), kTolF, "ctanhf");
    ExpectFComplexNear(UCRT::Invokecatanhf(*rTanhF), kAF, kBF, kTolF, "catanhf(ctanhf)");

    const auto rTanhL = UCRT::Invokectanhl(lz);
    ExpectLComplexNear(rTanhL, tanhRe, tanhIm, kTolD, "ctanhl");
    ExpectLComplexNear(UCRT::Invokecatanhl(*rTanhL), kA, kB, kTolD, "catanhl(ctanhl)");
}

// ============================================================================
// 3. Dinkumware Internal Math Helpers (_d*, _fd*, _ld*, and _o_* Twins)
// ============================================================================
TEST(Func_Wave4_UcrtBase_MathComplex, DinkumwareInternalMathHelpers)
{
    constexpr double kTolD = 1e-10;
    constexpr double kTolF = 1e-5;
    constexpr std::int16_t kFpFinite = -1;
    constexpr std::int16_t kFpZero = 0;
    constexpr std::int16_t kFpInf = 1;
    constexpr std::int16_t kFpNan = 2;

    // A. _dexp / _fdexp / _ldexp / _o__fdexp: *px = y * exp(*px) * 2^eoff
    {
        double x = 0.0;
        ExpectValEq(UCRT::Invoke_dexp(&x, 2.0, 3), kFpFinite, "_dexp");
        EXPECT_NEAR(x, 16.0, kTolD);

        float fx = 0.0f;
        ExpectValEq(UCRT::Invoke_fdexp(&fx, 2.0f, 3), kFpFinite, "_fdexp");
        EXPECT_NEAR(static_cast<double>(fx), 16.0, kTolF);

        float ofx = 0.0f;
        ExpectValEq(UCRT::Invoke_o_fdexp(&ofx, 1.5f, 2), kFpFinite, "_o__fdexp");
        EXPECT_NEAR(static_cast<double>(ofx), 6.0, kTolF);

        double lx = 0.0;
        ExpectValEq(UCRT::Invoke_ldexp(&lx, 3.0, 2), kFpFinite, "_ldexp");
        EXPECT_NEAR(lx, 12.0, kTolD);
    }

    // B. _dlog / _fdlog / _ldlog & _o_* twins (baseflag: 0=ln, 1=log10, -1=log2)
    {
        const double eVal = std::exp(1.0);
        const float eValF = std::exp(1.0f);

        ExpectDoubleNear(UCRT::Invoke_dlog(eVal, 0), 1.0, kTolD, "_dlog[ln]");
        ExpectDoubleNear(UCRT::Invoke_dlog(100.0, 1), 2.0, kTolD, "_dlog[log10]");
        ExpectDoubleNear(UCRT::Invoke_dlog(8.0, -1), 3.0, kTolD, "_dlog[log2]");

        ExpectFloatNear(UCRT::Invoke_fdlog(eValF, 0), 1.0f, kTolF, "_fdlog[ln]");
        ExpectFloatNear(UCRT::Invoke_fdlog(100.0f, 1), 2.0f, kTolF, "_fdlog[log10]");

        ExpectDoubleNear(UCRT::Invoke_ldlog(eVal, 0), 1.0, kTolD, "_ldlog[ln]");
        ExpectDoubleNear(UCRT::Invoke_ldlog(8.0, -1), 3.0, kTolD, "_ldlog[log2]");

        ExpectDoubleNear(UCRT::Invoke_o_dlog(100.0, 1), 2.0, kTolD, "_o__dlog[log10]");
        ExpectFloatNear(UCRT::Invoke_o_fdlog(8.0f, -1), 3.0f, kTolF, "_o__fdlog[log2]");
        ExpectDoubleNear(UCRT::Invoke_o_ldlog(1000.0, 1), 3.0, kTolD, "_o__ldlog[log10]");
    }

    // C. _dpoly / _fdpoly / _ldpoly & _o_* twins (Horner descending order: tab[0]*x^n + ... + tab[n])
    {
        constexpr std::array<double, 3> kPolyD{ 1.0, 2.0, 3.0 }; // 1*10^2 + 2*10 + 3 = 123
        constexpr std::array<float, 3> kPolyF{ 1.0f, 2.0f, 3.0f };

        ExpectDoubleNear(UCRT::Invoke_dpoly(10.0, kPolyD.data(), 2), 123.0, kTolD, "_dpoly");
        ExpectFloatNear(UCRT::Invoke_fdpoly(10.0f, kPolyF.data(), 2), 123.0f, kTolF, "_fdpoly");
        ExpectDoubleNear(UCRT::Invoke_ldpoly(10.0, kPolyD.data(), 2), 123.0, kTolD, "_ldpoly");

        ExpectDoubleNear(UCRT::Invoke_o_dpoly(2.0, kPolyD.data(), 2), 11.0, kTolD, "_o__dpoly");
        ExpectFloatNear(UCRT::Invoke_o_fdpoly(2.0f, kPolyF.data(), 2), 11.0f, kTolF, "_o__fdpoly");
        ExpectDoubleNear(UCRT::Invoke_o_ldpoly(2.0, kPolyD.data(), 2), 11.0, kTolD, "_o__ldpoly");
    }

    // D. _dsin / _fdsin / _ldsin & _o_* twins (qoff=0 -> sin, qoff=1 -> cos)
    {
        const double expSin = std::sin(0.5);
        const double expCos = std::cos(0.5);

        ExpectDoubleNear(UCRT::Invoke_dsin(0.5, 0U), expSin, kTolD, "_dsin[sin]");
        ExpectDoubleNear(UCRT::Invoke_dsin(0.5, 1U), expCos, kTolD, "_dsin[cos]");
        ExpectFloatNear(UCRT::Invoke_fdsin(0.5f, 0U), static_cast<float>(expSin), kTolF, "_fdsin[sin]");
        ExpectFloatNear(UCRT::Invoke_fdsin(0.5f, 1U), static_cast<float>(expCos), kTolF, "_fdsin[cos]");
        ExpectDoubleNear(UCRT::Invoke_ldsin(0.5, 0U), expSin, kTolD, "_ldsin[sin]");
        ExpectDoubleNear(UCRT::Invoke_ldsin(0.5, 1U), expCos, kTolD, "_ldsin[cos]");

        ExpectDoubleNear(UCRT::Invoke_o_dsin(0.5, 0U), expSin, kTolD, "_o__dsin[sin]");
        ExpectFloatNear(UCRT::Invoke_o_fdsin(0.5f, 1U), static_cast<float>(expCos), kTolF, "_o__fdsin[cos]");
        ExpectDoubleNear(UCRT::Invoke_o_ldsin(0.5, 1U), expCos, kTolD, "_o__ldsin[cos]");
    }

    // E. _dtest / _fdtest / _ldtest / _o__dtest / _o__ldtest
    {
        double dNorm = 1.5;
        double dZero = 0.0;
        double dInf = std::numeric_limits<double>::infinity();
        double dNan = std::numeric_limits<double>::quiet_NaN();
        float fNorm = 1.5f;
        float fNan = std::numeric_limits<float>::quiet_NaN();

        ExpectValEq(UCRT::Invoke_dtest(&dNorm), kFpFinite, "_dtest[normal]");
        ExpectValEq(UCRT::Invoke_dtest(&dZero), kFpZero, "_dtest[zero]");
        ExpectValEq(UCRT::Invoke_dtest(&dInf), kFpInf, "_dtest[inf]");
        ExpectValEq(UCRT::Invoke_dtest(&dNan), kFpNan, "_dtest[nan]");

        ExpectValEq(UCRT::Invoke_fdtest(&fNorm), kFpFinite, "_fdtest[normal]");
        ExpectValEq(UCRT::Invoke_fdtest(&fNan), kFpNan, "_fdtest[nan]");

        ExpectValEq(UCRT::Invoke_ldtest(&dNorm), kFpFinite, "_ldtest[normal]");
        ExpectValEq(UCRT::Invoke_ldtest(&dInf), kFpInf, "_ldtest[inf]");

        ExpectValEq(UCRT::Invoke_o_dtest(&dNorm), kFpFinite, "_o__dtest[normal]");
        ExpectValEq(UCRT::Invoke_o_ldtest(&dNan), kFpNan, "_o__ldtest[nan]");
    }

    // F. _dunscale / _fdunscale / _ldunscale / _o__dunscale / _o__ldunscale
    {
        double ux = 6.0;
        std::int16_t ex = 0;
        ExpectValEq(UCRT::Invoke_dunscale(&ex, &ux), kFpFinite, "_dunscale");
        EXPECT_NEAR(ux, 0.75, kTolD);
        EXPECT_EQ(ex, 3);

        float fux = 6.0f;
        std::int16_t fex = 0;
        ExpectValEq(UCRT::Invoke_fdunscale(&fex, &fux), kFpFinite, "_fdunscale");
        EXPECT_NEAR(static_cast<double>(fux), 0.75, kTolF);
        EXPECT_EQ(fex, 3);

        double lux = 12.0;
        std::int16_t lex = 0;
        ExpectValEq(UCRT::Invoke_ldunscale(&lex, &lux), kFpFinite, "_ldunscale");
        EXPECT_NEAR(lux, 0.75, kTolD);
        EXPECT_EQ(lex, 4);

        double oux = 6.0;
        std::int16_t oex = 0;
        ExpectValEq(UCRT::Invoke_o_dunscale(&oex, &oux), kFpFinite, "_o__dunscale");
        EXPECT_NEAR(oux, 0.75, kTolD);
        EXPECT_EQ(oex, 3);

        double olux = 12.0;
        std::int16_t olex = 0;
        ExpectValEq(UCRT::Invoke_o_ldunscale(&olex, &olux), kFpFinite, "_o__ldunscale");
        EXPECT_NEAR(olux, 0.75, kTolD);
        EXPECT_EQ(olex, 4);
    }

    // G. _o__dclass / _o__fdclass / _o__ldclass, _o__*pcomp, _o__*sign
    {
        const double dNan = std::numeric_limits<double>::quiet_NaN();
        const float fNan = std::numeric_limits<float>::quiet_NaN();

        ExpectValEq(UCRT::Invoke_o_dclass(1.5), static_cast<std::int16_t>(FP_NORMAL), "_o__dclass[normal]");
        ExpectValEq(UCRT::Invoke_o_dclass(0.0), static_cast<std::int16_t>(FP_ZERO), "_o__dclass[zero]");
        ExpectValEq(UCRT::Invoke_o_fdclass(1.5f), static_cast<std::int16_t>(FP_NORMAL), "_o__fdclass[normal]");
        ExpectValEq(UCRT::Invoke_o_fdclass(fNan), static_cast<std::int16_t>(FP_NAN), "_o__fdclass[nan]");
        ExpectValEq(UCRT::Invoke_o_ldclass(1.5), static_cast<std::int16_t>(FP_NORMAL), "_o__ldclass[normal]");

        ExpectValEq(UCRT::Invoke_o_dpcomp(1.0, 2.0), 1ULL /*_FP_LT*/, "_o__dpcomp[lt]");
        ExpectValEq(UCRT::Invoke_o_dpcomp(2.0, 2.0), 2ULL /*_FP_EQ*/, "_o__dpcomp[eq]");
        ExpectValEq(UCRT::Invoke_o_dpcomp(3.0, 2.0), 4ULL /*_FP_GT*/, "_o__dpcomp[gt]");
        ExpectValEq(UCRT::Invoke_o_dpcomp(dNan, 1.0), 0ULL /*unordered*/, "_o__dpcomp[nan]");

        ExpectValEq(UCRT::Invoke_o_fdpcomp(1.0f, 2.0f), 1ULL, "_o__fdpcomp[lt]");
        ExpectValEq(UCRT::Invoke_o_fdpcomp(fNan, 1.0f), 0ULL, "_o__fdpcomp[nan]");

        ExpectValEq(UCRT::Invoke_o_ldpcomp(3.0, 2.0), 4ULL, "_o__ldpcomp[gt]");
        ExpectValEq(UCRT::Invoke_o_ldpcomp(dNan, 1.0), 0ULL, "_o__ldpcomp[nan]");

        ExpectValEq(UCRT::Invoke_o_dsign(1.5), 0ULL, "_o__dsign[pos]");
        ExpectValNe(UCRT::Invoke_o_dsign(-1.5), 0ULL, "_o__dsign[neg]");
        ExpectValEq(UCRT::Invoke_o_fdsign(1.5f), 0ULL, "_o__fdsign[pos]");
        ExpectValNe(UCRT::Invoke_o_fdsign(-1.5f), 0ULL, "_o__fdsign[neg]");
        ExpectValEq(UCRT::Invoke_o_ldsign(1.5), 0ULL, "_o__ldsign[pos]");
        ExpectValNe(UCRT::Invoke_o_ldsign(-1.5), 0ULL, "_o__ldsign[neg]");
    }
}

// ============================================================================
// 4. Standard Math: Difftime, Classification, Bessel, FMA, Rounding, Scaling, NaN
// ============================================================================
TEST(Func_Wave4_UcrtBase_MathComplex, StandardRoundingScalingBesselAndClassification)
{
    constexpr double kTolD = 1e-10;
    constexpr double kTolF = 1e-5;

    // A. _difftime32 / _difftime64 & _o_* twins
    ExpectDoubleNear(UCRT::Invoke_difftime32(1000, 250), 750.0, kTolD, "_difftime32");
    ExpectDoubleNear(UCRT::Invoke_difftime64(5000LL, 1250LL), 3750.0, kTolD, "_difftime64");
    ExpectDoubleNear(UCRT::Invoke_o_difftime32(200, 500), -300.0, kTolD, "_o__difftime32");
    ExpectDoubleNear(UCRT::Invoke_o_difftime64(9000LL, 4000LL), 5000.0, kTolD, "_o__difftime64");

    // B. _fpclass / _o__fpclass (x64 & x86) + x64-only _fpclassf / _o__fpclassf
    ExpectValEq(UCRT::Invoke_fpclass(1.5), static_cast<std::uint64_t>(_FPCLASS_PN), "_fpclass[pn]");
    ExpectValEq(UCRT::Invoke_fpclass(-0.0), static_cast<std::uint64_t>(_FPCLASS_NZ), "_fpclass[nz]");
    ExpectValEq(UCRT::Invoke_o_fpclass(-2.5), static_cast<std::uint64_t>(_FPCLASS_NN), "_o__fpclass[nn]");
    ExpectX64OnlyInt32Eq(UCRT::Invoke_fpclassf(1.5f), _FPCLASS_PN, "_fpclassf[x64_only]");
    ExpectX64OnlyInt32Eq(UCRT::Invoke_o_fpclassf(-1.5f), _FPCLASS_NN, "_o__fpclassf[x64_only]");

    // C. Bessel functions _jn / _o__jn / _yn / _o__yn
    ExpectDoubleNear(UCRT::Invoke_jn(0, 0.0), 1.0, kTolD, "_jn(0, 0)");
    ExpectDoubleNear(UCRT::Invoke_jn(1, 1.0), 0.44005058574493355, 1e-7, "_jn(1, 1)");
    ExpectDoubleNear(UCRT::Invoke_o_jn(0, 1.0), 0.7651976865579666, 1e-7, "_o__jn(0, 1)");
    ExpectDoubleNear(UCRT::Invoke_yn(0, 1.0), 0.08825696421567696, 1e-7, "_yn(0, 1)");
    ExpectDoubleNear(UCRT::Invoke_o_yn(1, 2.0), -0.10703243154093754, 1e-7, "_o__yn(1, 2)");
    ExpectDoubleNan(UCRT::Invoke_yn(0, -1.0), "_yn(0, -1)[domain_nan]");

    // D. _scalb / _o__scalb (x64 & x86) + x64-only _scalbf / _o__scalbf
    ExpectDoubleNear(UCRT::Invoke_scalb(1.5, 3), 12.0, kTolD, "_scalb");
    ExpectDoubleNear(UCRT::Invoke_o_scalb(1.5, -1), 0.75, kTolD, "_o__scalb");
    ExpectX64OnlyFloatNear(UCRT::Invoke_scalbf(1.5f, 3), 12.0f, kTolF, "_scalbf[x64_only]");
    ExpectX64OnlyFloatNear(UCRT::Invoke_o_scalbf(1.5f, 2), 6.0f, kTolF, "_o__scalbf[x64_only]");

    // E. Fused multiply-add fma* & _o_fma*
    ExpectDoubleNear(UCRT::Invokefma(2.0, 3.0, 4.5), 10.5, kTolD, "fma");
    ExpectFloatNear(UCRT::Invokefmaf(2.0f, 3.0f, 4.5f), 10.5f, kTolF, "fmaf");
    ExpectDoubleNear(UCRT::Invokefmal(2.0, 3.0, 4.5), 10.5, kTolD, "fmal");
    ExpectDoubleNear(UCRT::Invoke_o_fma(-2.0, 4.0, 1.5), -6.5, kTolD, "_o_fma");
    ExpectFloatNear(UCRT::Invoke_o_fmaf(-2.0f, 4.0f, 1.5f), -6.5f, kTolF, "_o_fmaf");
    ExpectDoubleNear(UCRT::Invoke_o_fmal(-2.0, 4.0, 1.5), -6.5, kTolD, "_o_fmal");

    // F. frexp / _o_frexp, ldexp / _o_ldexp (Ord1570), ilogb*
    {
        std::int32_t exp1 = 0;
        ExpectDoubleNear(UCRT::Invokefrexp(6.0, &exp1), 0.75, kTolD, "frexp");
        EXPECT_EQ(exp1, 3);

        std::int32_t exp2 = 0;
        ExpectDoubleNear(UCRT::Invoke_o_frexp(12.0, &exp2), 0.75, kTolD, "_o_frexp");
        EXPECT_EQ(exp2, 4);

        ExpectDoubleNear(UCRT::Invokeldexp(0.75, 3), 6.0, kTolD, "ldexp");
        ExpectDoubleNear(UCRT::Invoke_o_ldexp_Ord1570(0.75, 4), 12.0, kTolD, "_o_ldexp");

        ExpectValEq(UCRT::Invokeilogb(8.0), 3ULL, "ilogb");
        ExpectValEq(UCRT::Invokeilogbf(16.0f), 4ULL, "ilogbf");
        ExpectValEq(UCRT::Invokeilogbl(32.0), 5ULL, "ilogbl");
    }

    // G. Integer rounding: llrint*, llround*, lrint*, lround* & _o_* twins
    ExpectValEq(UCRT::Invokellrint(3.25), 3ULL, "llrint");
    ExpectValEq(UCRT::Invokellrintf(4.75f), 5ULL, "llrintf");
    ExpectValEq(UCRT::Invokellrintl(6.25), 6ULL, "llrintl");
    ExpectValEq(UCRT::Invoke_o_llrint(7.75), 8ULL, "_o_llrint");
    ExpectValEq(UCRT::Invoke_o_llrintf(9.25f), 9ULL, "_o_llrintf");
    ExpectValEq(UCRT::Invoke_o_llrintl(11.75), 12ULL, "_o_llrintl");

    ExpectValEq(UCRT::Invokellround(2.5), 3ULL, "llround");
    ExpectValEq(UCRT::Invokellroundf(3.5f), 4ULL, "llroundf");
    ExpectValEq(UCRT::Invokellroundl(4.5), 5ULL, "llroundl");
    ExpectValEq(UCRT::Invoke_o_llround(5.5), 6ULL, "_o_llround");
    ExpectValEq(UCRT::Invoke_o_llroundf(6.5f), 7ULL, "_o_llroundf");
    ExpectValEq(UCRT::Invoke_o_llroundl(7.5), 8ULL, "_o_llroundl");

    ExpectValEq(UCRT::Invokelrint(3.25), 3ULL, "lrint");
    ExpectValEq(UCRT::Invokelrintf(4.75f), 5ULL, "lrintf");
    ExpectValEq(UCRT::Invokelrintl(6.25), 6ULL, "lrintl");
    ExpectValEq(UCRT::Invoke_o_lrint(7.75), 8ULL, "_o_lrint");
    ExpectValEq(UCRT::Invoke_o_lrintf(9.25f), 9ULL, "_o_lrintf");
    ExpectValEq(UCRT::Invoke_o_lrintl(11.75), 12ULL, "_o_lrintl");

    ExpectValEq(UCRT::Invokelround(2.5), 3ULL, "lround");
    ExpectValEq(UCRT::Invokelroundf(3.5f), 4ULL, "lroundf");
    ExpectValEq(UCRT::Invokelroundl(4.5), 5ULL, "lroundl");
    ExpectValEq(UCRT::Invoke_o_lround(5.5), 6ULL, "_o_lround");
    ExpectValEq(UCRT::Invoke_o_lroundf(6.5f), 7ULL, "_o_lroundf");
    ExpectValEq(UCRT::Invoke_o_lroundl(7.5), 8ULL, "_o_lroundl");

    // H. modf / _o_modf (x64 & x86) + x64-only modff / _o_modff
    {
        double intPartD = 0.0;
        ExpectDoubleNear(UCRT::Invokemodf(3.75, &intPartD), 0.75, kTolD, "modf");
        EXPECT_NEAR(intPartD, 3.0, kTolD);

        double intPartOD = 0.0;
        ExpectDoubleNear(UCRT::Invoke_o_modf(-5.25, &intPartOD), -0.25, kTolD, "_o_modf");
        EXPECT_NEAR(intPartOD, -5.0, kTolD);

        float intPartF = 0.0f;
        ExpectX64OnlyFloatNear(UCRT::Invokemodff(3.75f, &intPartF), 0.75f, kTolF, "modff[x64_only]");
        if constexpr (sizeof(void*) == 8U)
        {
            EXPECT_NEAR(static_cast<double>(intPartF), 3.0, kTolF);
        }

        float intPartOF = 0.0f;
        ExpectX64OnlyFloatNear(UCRT::Invoke_o_modff(-5.25f, &intPartOF), -0.25f, kTolF, "_o_modff[x64_only]");
        if constexpr (sizeof(void*) == 8U)
        {
            EXPECT_NEAR(static_cast<double>(intPartOF), -5.0, kTolF);
        }
    }

    // I. nan* & _o_nan*
    ExpectDoubleNan(UCRT::Invokenan(""), "nan");
    ExpectFloatNan(UCRT::Invokenanf(""), "nanf");
    ExpectDoubleNan(UCRT::Invokenanl(""), "nanl");
    ExpectDoubleNan(UCRT::Invoke_o_nan("1"), "_o_nan");
    ExpectFloatNan(UCRT::Invoke_o_nanf("1"), "_o_nanf");
    ExpectDoubleNan(UCRT::Invoke_o_nanl("1"), "_o_nanl");

    // J. nexttowardf / _o_nexttowardf
    {
        const float expectedNext = std::nextafter(1.0f, 2.0f);
        const auto rNt = UCRT::Invokenexttowardf(1.0f, 2.0);
        ASSERT_TRUE(rNt.has_value());
        EXPECT_EQ(*rNt, expectedNext);

        const float expectedPrev = std::nextafter(1.0f, 0.0f);
        const auto rONt = UCRT::Invoke_o_nexttowardf(1.0f, 0.0);
        ASSERT_TRUE(rONt.has_value());
        EXPECT_EQ(*rONt, expectedPrev);
    }

    // K. remquo* & _o_remquo*: 10.25 / 3.0 -> nearest int = 3, remainder = 1.25
    {
        std::int32_t q = 0;
        ExpectDoubleNear(UCRT::Invokeremquo(10.25, 3.0, &q), 1.25, kTolD, "remquo");
        EXPECT_EQ(q & 7, 3);

        q = 0;
        ExpectFloatNear(UCRT::Invokeremquof(10.25f, 3.0f, &q), 1.25f, kTolF, "remquof");
        EXPECT_EQ(q & 7, 3);

        q = 0;
        ExpectDoubleNear(UCRT::Invokeremquol(10.25, 3.0, &q), 1.25, kTolD, "remquol");
        EXPECT_EQ(q & 7, 3);

        q = 0;
        ExpectDoubleNear(UCRT::Invoke_o_remquo(13.25, 3.0, &q), 1.25, kTolD, "_o_remquo");
        EXPECT_EQ(q & 7, 4);

        q = 0;
        ExpectFloatNear(UCRT::Invoke_o_remquof(13.25f, 3.0f, &q), 1.25f, kTolF, "_o_remquof");
        EXPECT_EQ(q & 7, 4);

        q = 0;
        ExpectDoubleNear(UCRT::Invoke_o_remquol(13.25, 3.0, &q), 1.25, kTolD, "_o_remquol");
        EXPECT_EQ(q & 7, 4);
    }

    // L. scalbln* / scalbn* & _o_* twins
    ExpectDoubleNear(UCRT::Invokescalbln(1.5, 4), 24.0, kTolD, "scalbln");
    ExpectFloatNear(UCRT::Invokescalblnf(1.5f, 4), 24.0f, kTolF, "scalblnf");
    ExpectDoubleNear(UCRT::Invokescalblnl(1.5, 4), 24.0, kTolD, "scalblnl");
    ExpectDoubleNear(UCRT::Invoke_o_scalbln(1.5, -2), 0.375, kTolD, "_o_scalbln");
    ExpectFloatNear(UCRT::Invoke_o_scalblnf(1.5f, -2), 0.375f, kTolF, "_o_scalblnf");
    ExpectDoubleNear(UCRT::Invoke_o_scalblnl(1.5, -2), 0.375, kTolD, "_o_scalblnl");

    ExpectDoubleNear(UCRT::Invokescalbn(1.5, 3), 12.0, kTolD, "scalbn");
    ExpectFloatNear(UCRT::Invokescalbnf(1.5f, 3), 12.0f, kTolF, "scalbnf");
    ExpectDoubleNear(UCRT::Invokescalbnl(1.5, 3), 12.0, kTolD, "scalbnl");
    ExpectDoubleNear(UCRT::Invoke_o_scalbn(1.5, -1), 0.75, kTolD, "_o_scalbn");
    ExpectFloatNear(UCRT::Invoke_o_scalbnf(1.5f, -1), 0.75f, kTolF, "_o_scalbnf");
    ExpectDoubleNear(UCRT::Invoke_o_scalbnl(1.5, -1), 0.75, kTolD, "_o_scalbnl");

    // M. _o_sqrt (positive value + negative domain NaN)
    ExpectDoubleNear(UCRT::Invoke_o_sqrt(2.25), 1.5, kTolD, "_o_sqrt[2.25]");
    ExpectDoubleNan(UCRT::Invoke_o_sqrt(-1.0), "_o_sqrt[-1.0_nan]");
}

// ============================================================================
// 5. Float-to-String (_ecvt/_fcvt/_gcvt) & String-to-Float (atof/strtod/wcstod)
// ============================================================================
TEST(Func_Wave4_UcrtBase_MathComplex, FloatStringConversionsAndLocaleParsing)
{
    constexpr double kTolD = 1e-10;
    constexpr double kTolF = 1e-5;

    ScopedCLocale cLoc("C");
    ASSERT_TRUE(cLoc.Valid());

    // A. _ecvt / _o__ecvt / _o__ecvt_s
    {
        std::int32_t dec = 0;
        std::int32_t sign = 0;
        const auto rEcvt = UCRT::Invoke_ecvt(123.5, 4, &dec, &sign);
        ASSERT_TRUE(rEcvt.has_value());
        ASSERT_NE(*rEcvt, nullptr);
        EXPECT_STREQ(*rEcvt, "1235");
        EXPECT_EQ(dec, 3);
        EXPECT_EQ(sign, 0);

        dec = 0;
        sign = 0;
        const auto rOEcvt = UCRT::Invoke_o_ecvt(-0.25, 2, &dec, &sign);
        ASSERT_TRUE(rOEcvt.has_value());
        ASSERT_NE(*rOEcvt, nullptr);
        EXPECT_STREQ(*rOEcvt, "25");
        EXPECT_EQ(dec, 0);
        EXPECT_NE(sign, 0);

        std::array<char, 384> buf{};
        dec = 0;
        sign = 0;
        ExpectValEq(UCRT::Invoke_o_ecvt_s(buf.data(), buf.size(), 98.75, 4, &dec, &sign), 0ULL, "_o__ecvt_s");
        EXPECT_STREQ(buf.data(), "9875");
        EXPECT_EQ(dec, 2);
        EXPECT_EQ(sign, 0);
    }

    // B. _fcvt / _o__fcvt / _o__fcvt_s
    {
        std::int32_t dec = 0;
        std::int32_t sign = 0;
        const auto rFcvt = UCRT::Invoke_fcvt(12.25, 2, &dec, &sign);
        ASSERT_TRUE(rFcvt.has_value());
        ASSERT_NE(*rFcvt, nullptr);
        EXPECT_STREQ(*rFcvt, "1225");
        EXPECT_EQ(dec, 2);
        EXPECT_EQ(sign, 0);

        dec = 0;
        sign = 0;
        const auto rOFcvt = UCRT::Invoke_o_fcvt(-12.75, 2, &dec, &sign);
        ASSERT_TRUE(rOFcvt.has_value());
        ASSERT_NE(*rOFcvt, nullptr);
        EXPECT_STREQ(*rOFcvt, "1275");
        EXPECT_EQ(dec, 2);
        EXPECT_NE(sign, 0);

        std::array<char, 384> buf{};
        dec = 0;
        sign = 0;
        ExpectValEq(UCRT::Invoke_o_fcvt_s(buf.data(), buf.size(), -6.125, 3, &dec, &sign), 0ULL, "_o__fcvt_s");
        EXPECT_STREQ(buf.data(), "6125");
        EXPECT_EQ(dec, 1);
        EXPECT_NE(sign, 0);
    }

    // C. _gcvt / _o__gcvt / _o__gcvt_s
    {
        std::array<char, 128> buf{};
        const auto rGcvt = UCRT::Invoke_gcvt(12.5, 4, buf.data());
        ASSERT_TRUE(rGcvt.has_value());
        EXPECT_EQ(*rGcvt, buf.data());
        EXPECT_STREQ(buf.data(), "12.5");

        buf.fill('\0');
        const auto rOGcvt = UCRT::Invoke_o_gcvt(-3.25, 4, buf.data());
        ASSERT_TRUE(rOGcvt.has_value());
        EXPECT_EQ(*rOGcvt, buf.data());
        EXPECT_STREQ(buf.data(), "-3.25");

        buf.fill('\0');
        ExpectValEq(UCRT::Invoke_o_gcvt_s(buf.data(), buf.size(), 42.5, 5), 0ULL, "_o__gcvt_s");
        EXPECT_STREQ(buf.data(), "42.5");
    }

    // D. atof / _o_atof / _atof_l / _o__atof_l / _wtof / _o__wtof / _wtof_l / _o__wtof_l
    ExpectDoubleNear(UCRT::Invokeatof("3.25"), 3.25, kTolD, "atof");
    ExpectDoubleNear(UCRT::Invoke_o_atof("-6.5"), -6.5, kTolD, "_o_atof");
    ExpectDoubleNear(UCRT::Invoke_atof_l("14.125", cLoc.Get()), 14.125, kTolD, "_atof_l");
    ExpectDoubleNear(UCRT::Invoke_o_atof_l("-2.75", cLoc.Get()), -2.75, kTolD, "_o__atof_l");

    ExpectDoubleNear(UCRT::Invoke_wtof(L"7.5"), 7.5, kTolD, "_wtof");
    ExpectDoubleNear(UCRT::Invoke_o_wtof(L"-8.25"), -8.25, kTolD, "_o__wtof");
    ExpectDoubleNear(UCRT::Invoke_wtof_l(L"19.5", cLoc.Get()), 19.5, kTolD, "_wtof_l");
    ExpectDoubleNear(UCRT::Invoke_o_wtof_l(L"-0.125", cLoc.Get()), -0.125, kTolD, "_o__wtof_l");

    // E. strtod / strtof / strtold & _o_* & *_l & _o_*_l
    {
        static constexpr char kNumA[] = "12.75xyz";
        static constexpr char kBadA[] = "invalid";
        char* endA = nullptr;

        ExpectDoubleNear(UCRT::Invokestrtod(kNumA, &endA), 12.75, kTolD, "strtod");
        ASSERT_NE(endA, nullptr);
        EXPECT_EQ(*endA, 'x');
        ExpectDoubleNear(UCRT::Invokestrtod(kBadA, &endA), 0.0, kTolD, "strtod[invalid]");
        EXPECT_EQ(endA, kBadA);

        ExpectFloatNear(UCRT::Invokestrtof(kNumA, &endA), 12.75f, kTolF, "strtof");
        EXPECT_EQ(*endA, 'x');

        EXPECT_EQ(UCRT::Invokestrtold(kNumA, &endA).value(), 12.75L);
        EXPECT_EQ(*endA, 'x');

        ExpectDoubleNear(UCRT::Invoke_o_strtod(kNumA, &endA), 12.75, kTolD, "_o_strtod");
        EXPECT_EQ(*endA, 'x');
        ExpectFloatNear(UCRT::Invoke_o_strtof(kNumA, &endA), 12.75f, kTolF, "_o_strtof");
        EXPECT_EQ(*endA, 'x');
        EXPECT_EQ(UCRT::Invoke_o_strtold(kNumA, &endA).value(), 12.75L);
        EXPECT_EQ(*endA, 'x');

        ExpectDoubleNear(UCRT::Invoke_strtod_l(kNumA, &endA, cLoc.Get()), 12.75, kTolD, "_strtod_l");
        EXPECT_EQ(*endA, 'x');
        ExpectFloatNear(UCRT::Invoke_strtof_l(kNumA, &endA, cLoc.Get()), 12.75f, kTolF, "_strtof_l");
        EXPECT_EQ(*endA, 'x');
        EXPECT_EQ(UCRT::Invoke_strtold_l(kNumA, &endA, cLoc.Get()).value(), 12.75L);
        EXPECT_EQ(*endA, 'x');

        ExpectDoubleNear(UCRT::Invoke_o_strtod_l(kNumA, &endA, cLoc.Get()), 12.75, kTolD, "_o__strtod_l");
        EXPECT_EQ(*endA, 'x');
        ExpectFloatNear(UCRT::Invoke_o_strtof_l(kNumA, &endA, cLoc.Get()), 12.75f, kTolF, "_o__strtof_l");
        EXPECT_EQ(*endA, 'x');
        EXPECT_EQ(UCRT::Invoke_o_strtold_l(kNumA, &endA, cLoc.Get()).value(), 12.75L);
        EXPECT_EQ(*endA, 'x');
    }

    // F. wcstod / wcstof / wcstold & _o_* & *_l & _o_*_l
    {
        static constexpr wchar_t kNumW[] = L"-4.25abc";
        static constexpr wchar_t kBadW[] = L"invalid";
        wchar_t* endW = nullptr;

        ExpectDoubleNear(UCRT::Invokewcstod(kNumW, &endW), -4.25, kTolD, "wcstod");
        ASSERT_NE(endW, nullptr);
        EXPECT_EQ(*endW, L'a');
        ExpectDoubleNear(UCRT::Invokewcstod(kBadW, &endW), 0.0, kTolD, "wcstod[invalid]");
        EXPECT_EQ(endW, kBadW);

        ExpectFloatNear(UCRT::Invokewcstof(kNumW, &endW), -4.25f, kTolF, "wcstof");
        EXPECT_EQ(*endW, L'a');
        EXPECT_EQ(UCRT::Invokewcstold(kNumW, &endW).value(), -4.25L);
        EXPECT_EQ(*endW, L'a');

        ExpectDoubleNear(UCRT::Invoke_o_wcstod(kNumW, &endW), -4.25, kTolD, "_o_wcstod");
        EXPECT_EQ(*endW, L'a');
        ExpectFloatNear(UCRT::Invoke_o_wcstof(kNumW, &endW), -4.25f, kTolF, "_o_wcstof");
        EXPECT_EQ(*endW, L'a');
        EXPECT_EQ(UCRT::Invoke_o_wcstold(kNumW, &endW).value(), -4.25L);
        EXPECT_EQ(*endW, L'a');

        ExpectDoubleNear(UCRT::Invoke_wcstod_l(kNumW, &endW, cLoc.Get()), -4.25, kTolD, "_wcstod_l");
        EXPECT_EQ(*endW, L'a');
        ExpectFloatNear(UCRT::Invoke_wcstof_l(kNumW, &endW, cLoc.Get()), -4.25f, kTolF, "_wcstof_l");
        EXPECT_EQ(*endW, L'a');
        EXPECT_EQ(UCRT::Invoke_wcstold_l(kNumW, &endW, cLoc.Get()).value(), -4.25L);
        EXPECT_EQ(*endW, L'a');

        ExpectDoubleNear(UCRT::Invoke_o_wcstod_l(kNumW, &endW, cLoc.Get()), -4.25, kTolD, "_o__wcstod_l");
        EXPECT_EQ(*endW, L'a');
        ExpectFloatNear(UCRT::Invoke_o_wcstof_l(kNumW, &endW, cLoc.Get()), -4.25f, kTolF, "_o__wcstof_l");
        EXPECT_EQ(*endW, L'a');
        EXPECT_EQ(UCRT::Invoke_o_wcstold_l(kNumW, &endW, cLoc.Get()).value(), -4.25L);
        EXPECT_EQ(*endW, L'a');
    }
}

// ============================================================================
// 6. Variadic File Open (_open/_wopen/_sopen/_wsopen/_o__sopen) & Child Probe
// ============================================================================
TEST(Func_Wave4_UcrtBase_MathComplex, VariadicFileOpenAndChildIsolatedExecSpawn)
{
    Fix::ScopedTempDir tmpDir(L"cbnt_w4_open");
    ASSERT_TRUE(tmpDir.Valid());

    constexpr std::string_view kPayload = "CBNT_W4_UCRT_VARIADIC_OK";
    constexpr std::int32_t kCreateRw = _O_CREAT | _O_RDWR | _O_TRUNC | _O_BINARY;
    constexpr std::int32_t kReadBin = _O_RDONLY | _O_BINARY;
    constexpr std::int32_t kPmodeRw = _S_IREAD | _S_IWRITE;

    auto verifyWriteRead = [&](const std::int32_t fd, const char* label) {
        ASSERT_GE(fd, 0) << label;
        const auto rWr = UCRT::Invoke_write(fd, kPayload.data(), static_cast<std::uint32_t>(kPayload.size()));
        ASSERT_TRUE(rWr.has_value()) << label;
        EXPECT_EQ(*rWr, static_cast<std::int32_t>(kPayload.size())) << label;
    };

    auto verifyReadBack = [&](const std::int32_t fd, const char* label) {
        ASSERT_GE(fd, 0) << label;
        std::array<char, 64> rdBuf{};
        const auto rRd = UCRT::Invoke_read(fd, rdBuf.data(), static_cast<std::uint32_t>(kPayload.size()));
        ASSERT_TRUE(rRd.has_value()) << label;
        EXPECT_EQ(*rRd, static_cast<std::int32_t>(kPayload.size())) << label;
        EXPECT_EQ(std::string_view(rdBuf.data(), kPayload.size()), kPayload) << label;
    };

    // A. _open (create/write + reopen/read + negative missing file)
    {
        const std::string pathA = WideToAsciiPath(tmpDir.ChildPath(L"open_a.bin"));
        ASSERT_FALSE(pathA.empty());
        {
            const auto rFd = UCRT::Invoke_open(pathA.c_str(), kCreateRw, kPmodeRw);
            ASSERT_TRUE(rFd.has_value());
            ScopedCrtFd fd(*rFd);
            verifyWriteRead(fd.Get(), "_open[create_write]");
        }
        {
            const auto rFd = UCRT::Invoke_open(pathA.c_str(), kReadBin);
            ASSERT_TRUE(rFd.has_value());
            ScopedCrtFd fd(*rFd);
            verifyReadBack(fd.Get(), "_open[read_back]");
        }
        const std::string missingA = WideToAsciiPath(tmpDir.ChildPath(L"missing_open_a.bin"));
        ExpectValEq(UCRT::Invoke_open(missingA.c_str(), kReadBin), static_cast<std::int32_t>(-1), "_open[missing]");
    }

    // B. _wopen (create/write + reopen/read + negative missing file)
    {
        const std::wstring pathW = tmpDir.ChildPath(L"open_w.bin");
        {
            const auto rFd = UCRT::Invoke_wopen(pathW.c_str(), kCreateRw, kPmodeRw);
            ASSERT_TRUE(rFd.has_value());
            ScopedCrtFd fd(*rFd);
            verifyWriteRead(fd.Get(), "_wopen[create_write]");
        }
        {
            const auto rFd = UCRT::Invoke_wopen(pathW.c_str(), kReadBin);
            ASSERT_TRUE(rFd.has_value());
            ScopedCrtFd fd(*rFd);
            verifyReadBack(fd.Get(), "_wopen[read_back]");
        }
        const std::wstring missingW = tmpDir.ChildPath(L"missing_open_w.bin");
        ExpectValEq(UCRT::Invoke_wopen(missingW.c_str(), kReadBin), static_cast<std::int32_t>(-1), "_wopen[missing]");
    }

    // C. _sopen (create/write + reopen/read + negative missing file)
    {
        const std::string pathA = WideToAsciiPath(tmpDir.ChildPath(L"sopen_a.bin"));
        ASSERT_FALSE(pathA.empty());
        {
            const auto rFd = UCRT::Invoke_sopen(pathA.c_str(), kCreateRw, _SH_DENYNO, kPmodeRw);
            ASSERT_TRUE(rFd.has_value());
            ScopedCrtFd fd(*rFd);
            verifyWriteRead(fd.Get(), "_sopen[create_write]");
        }
        {
            const auto rFd = UCRT::Invoke_sopen(pathA.c_str(), kReadBin, _SH_DENYNO);
            ASSERT_TRUE(rFd.has_value());
            ScopedCrtFd fd(*rFd);
            verifyReadBack(fd.Get(), "_sopen[read_back]");
        }
        const std::string missingA = WideToAsciiPath(tmpDir.ChildPath(L"missing_sopen_a.bin"));
        ExpectValEq(UCRT::Invoke_sopen(missingA.c_str(), kReadBin, _SH_DENYNO), static_cast<std::int32_t>(-1), "_sopen[missing]");
    }

    // D. _wsopen (create/write + reopen/read + negative missing file)
    {
        const std::wstring pathW = tmpDir.ChildPath(L"sopen_w.bin");
        {
            const auto rFd = UCRT::Invoke_wsopen(pathW.c_str(), kCreateRw, _SH_DENYNO, kPmodeRw);
            ASSERT_TRUE(rFd.has_value());
            ScopedCrtFd fd(*rFd);
            verifyWriteRead(fd.Get(), "_wsopen[create_write]");
        }
        {
            const auto rFd = UCRT::Invoke_wsopen(pathW.c_str(), kReadBin, _SH_DENYNO);
            ASSERT_TRUE(rFd.has_value());
            ScopedCrtFd fd(*rFd);
            verifyReadBack(fd.Get(), "_wsopen[read_back]");
        }
        const std::wstring missingW = tmpDir.ChildPath(L"missing_sopen_w.bin");
        ExpectValEq(UCRT::Invoke_wsopen(missingW.c_str(), kReadBin, _SH_DENYNO), static_cast<std::int32_t>(-1), "_wsopen[missing]");
    }

    // E. _o__sopen (create/write + reopen/read + negative missing file)
    {
        const std::string pathA = WideToAsciiPath(tmpDir.ChildPath(L"o_sopen_a.bin"));
        ASSERT_FALSE(pathA.empty());
        {
            const auto rFd = UCRT::Invoke_o_sopen(pathA.c_str(), kCreateRw, _SH_DENYNO, kPmodeRw);
            ASSERT_TRUE(rFd.has_value());
            ScopedCrtFd fd(*rFd);
            verifyWriteRead(fd.Get(), "_o__sopen[create_write]");
        }
        {
            const auto rFd = UCRT::Invoke_o_sopen(pathA.c_str(), kReadBin, _SH_DENYNO);
            ASSERT_TRUE(rFd.has_value());
            ScopedCrtFd fd(*rFd);
            verifyReadBack(fd.Get(), "_o__sopen[read_back]");
        }
        const std::string missingA = WideToAsciiPath(tmpDir.ChildPath(L"missing_o_sopen_a.bin"));
        ExpectValEq(UCRT::Invoke_o_sopen(missingA.c_str(), kReadBin, _SH_DENYNO), static_cast<std::int32_t>(-1), "_o__sopen[missing]");
    }

    // F. Child-isolated _except1 / _o__except1 & all 16 _exec* / _spawn* variadics
    {
        const auto rChild = Fix::RunSelfChildProbe("wave4_ucrt_math_var_isolated", 15000U);
        ASSERT_TRUE(rChild.launched) << rChild.output;
        EXPECT_FALSE(rChild.timedOut) << rChild.output;
        EXPECT_EQ(rChild.exitCode, 0U) << rChild.output;
    }
}
