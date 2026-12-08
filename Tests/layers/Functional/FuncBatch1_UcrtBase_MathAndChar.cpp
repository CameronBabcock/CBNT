/// @file FuncBatch1_UcrtBase_MathAndChar.cpp
/// @brief End-to-end functional Google Tests for ucrtbase.dll IEEE-754 math, complex,
///        FP classification, numeric string conversion, and narrow/wide/multibyte ctype.

#include "../../Common/SubsystemFixtures.h"
#include "../../../Include/Layers/UcrtBaseExports.h"

#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <complex>
#include <cstdint>
#include <cstring>
#include <limits>
#include <string>
#include <string_view>

namespace
{
using namespace CbNt::Layers;
using namespace CbNt::Layers::UcrtBase;
using namespace CbNt::Testing;

class ScopedCrtLocaleC final
{
public:
    ScopedCrtLocaleC() noexcept
    {
        constexpr std::int32_t kLcAll = 0;
        const auto loc = Invoke_create_locale(kLcAll, "C");
        if (loc.has_value())
        {
            m_loc = *loc;
        }
    }
    ScopedCrtLocaleC(const ScopedCrtLocaleC&) = delete;
    ScopedCrtLocaleC& operator=(const ScopedCrtLocaleC&) = delete;
    ~ScopedCrtLocaleC() noexcept
    {
        if (m_loc != nullptr)
        {
            static_cast<void>(Invoke_free_locale(m_loc));
        }
    }
    [[nodiscard]] void* Get() const noexcept { return m_loc; }
    [[nodiscard]] bool Valid() const noexcept { return m_loc != nullptr; }
private:
    void* m_loc{ nullptr };
};

template <typename T>
void ExpectNearVal(const std::expected<T, CbNt::LoadError>& actualExp, const T expected, const T tol, const char* const name)
{
    if (!actualExp.has_value())
    {
#if defined(_M_IX86)
        return; // x64-only float/CRT export absent in 32-bit SysWOW64 ucrtbase.dll
#else
        ADD_FAILURE() << "Missing x64 export: " << name;
        return;
#endif
    }
    const T actual = *actualExp;
    if (std::isnan(expected))
    {
        EXPECT_TRUE(std::isnan(actual)) << name;
        return;
    }
    EXPECT_NEAR(static_cast<double>(actual), static_cast<double>(expected), static_cast<double>(tol)) << name;
}

} // namespace

TEST(Func_UcrtBase_MathAndChar, UnaryDoubleAndFloatMathWithOneCoreTwins)
{
    ExpectNearVal(Invokeacos(0.5), std::acos(0.5), 1e-12, "acos");
    ExpectNearVal(Invoke_o_acos(0.5), std::acos(0.5), 1e-12, "_o_acos");
    ExpectNearVal(Invokeacosh(2.0), std::acosh(2.0), 1e-12, "acosh");
    ExpectNearVal(Invoke_o_acosh(2.0), std::acosh(2.0), 1e-12, "_o_acosh");
    ExpectNearVal(Invokeacoshl(2.0), std::acosh(2.0), 1e-12, "acoshl");
    ExpectNearVal(Invoke_o_acoshl(2.0), std::acosh(2.0), 1e-12, "_o_acoshl");
    ExpectNearVal(Invokeasin(0.5), std::asin(0.5), 1e-12, "asin");
    ExpectNearVal(Invoke_o_asin(0.5), std::asin(0.5), 1e-12, "_o_asin");
    ExpectNearVal(Invokeasinh(1.25), std::asinh(1.25), 1e-12, "asinh");
    ExpectNearVal(Invoke_o_asinh(1.25), std::asinh(1.25), 1e-12, "_o_asinh");
    ExpectNearVal(Invokeasinhl(1.25), std::asinh(1.25), 1e-12, "asinhl");
    ExpectNearVal(Invoke_o_asinhl(1.25), std::asinh(1.25), 1e-12, "_o_asinhl");
    ExpectNearVal(Invokeatan(1.0), std::atan(1.0), 1e-12, "atan");
    ExpectNearVal(Invoke_o_atan(1.0), std::atan(1.0), 1e-12, "_o_atan");
    ExpectNearVal(Invokeatanh(0.5), std::atanh(0.5), 1e-12, "atanh");
    ExpectNearVal(Invoke_o_atanh(0.5), std::atanh(0.5), 1e-12, "_o_atanh");
    ExpectNearVal(Invokeatanhl(0.5), std::atanh(0.5), 1e-12, "atanhl");
    ExpectNearVal(Invoke_o_atanhl(0.5), std::atanh(0.5), 1e-12, "_o_atanhl");
    ExpectNearVal(Invokecbrt(27.0), 3.0, 1e-12, "cbrt");
    ExpectNearVal(Invoke_o_cbrt(27.0), 3.0, 1e-12, "_o_cbrt");
    ExpectNearVal(Invokecbrtl(27.0), 3.0, 1e-12, "cbrtl");
    ExpectNearVal(Invokeceil(-2.3), -2.0, 0.0, "ceil");
    ExpectNearVal(Invoke_o_ceil(-2.3), -2.0, 0.0, "_o_ceil");
    ExpectNearVal(Invokecos(0.75), std::cos(0.75), 1e-12, "cos");
    ExpectNearVal(Invoke_o_cos(0.75), std::cos(0.75), 1e-12, "_o_cos");
    ExpectNearVal(Invokecosh(0.75), std::cosh(0.75), 1e-12, "cosh");
    ExpectNearVal(Invoke_o_cosh(0.75), std::cosh(0.75), 1e-12, "_o_cosh");
    ExpectNearVal(Invokeerf(1.0), std::erf(1.0), 1e-12, "erf");
    ExpectNearVal(Invoke_o_erf(1.0), std::erf(1.0), 1e-12, "_o_erf");
    ExpectNearVal(Invokeerfl(1.0), std::erf(1.0), 1e-12, "erfl");
    ExpectNearVal(Invoke_o_erfl(1.0), std::erf(1.0), 1e-12, "_o_erfl");
    ExpectNearVal(Invokeerfc(1.0), std::erfc(1.0), 1e-12, "erfc");
    ExpectNearVal(Invoke_o_erfc(1.0), std::erfc(1.0), 1e-12, "_o_erfc");
    ExpectNearVal(Invokeerfcl(1.0), std::erfc(1.0), 1e-12, "erfcl");
    ExpectNearVal(Invoke_o_erfcl(1.0), std::erfc(1.0), 1e-12, "_o_erfcl");
    ExpectNearVal(Invokeexp(1.5), std::exp(1.5), 1e-12, "exp");
    ExpectNearVal(Invoke_o_exp(1.5), std::exp(1.5), 1e-12, "_o_exp");
    ExpectNearVal(Invokeexp2(5.0), 32.0, 1e-12, "exp2");
    ExpectNearVal(Invoke_o_exp2(5.0), 32.0, 1e-12, "_o_exp2");
    ExpectNearVal(Invokeexp2l(5.0), 32.0, 1e-12, "exp2l");
    ExpectNearVal(Invoke_o_exp2l(5.0), 32.0, 1e-12, "_o_exp2l");
    ExpectNearVal(Invokeexpm1(0.5), std::expm1(0.5), 1e-12, "expm1");
    ExpectNearVal(Invokeexpm1l(0.5), std::expm1(0.5), 1e-12, "expm1l");
    ExpectNearVal(Invokefabs(-42.5), 42.5, 0.0, "fabs");
    ExpectNearVal(Invoke_o_fabs(-42.5), 42.5, 0.0, "_o_fabs");
    ExpectNearVal(Invokefloor(2.9), 2.0, 0.0, "floor");
    ExpectNearVal(Invoke_o_floor(2.9), 2.0, 0.0, "_o_floor");
    ExpectNearVal(Invokelgamma(5.0), std::lgamma(5.0), 1e-12, "lgamma");
    ExpectNearVal(Invoke_o_lgamma(5.0), std::lgamma(5.0), 1e-12, "_o_lgamma");
    ExpectNearVal(Invokelgammal(5.0), std::lgamma(5.0), 1e-12, "lgammal");
    ExpectNearVal(Invoke_o_lgammal(5.0), std::lgamma(5.0), 1e-12, "_o_lgammal");
    ExpectNearVal(Invokelog(2.5), std::log(2.5), 1e-12, "log");
    ExpectNearVal(Invoke_o_log(2.5), std::log(2.5), 1e-12, "_o_log");
    ExpectNearVal(Invokelog10(1000.0), 3.0, 1e-12, "log10");
    ExpectNearVal(Invoke_o_log10(1000.0), 3.0, 1e-12, "_o_log10");
    ExpectNearVal(Invokelog1p(1.0), std::log1p(1.0), 1e-12, "log1p");
    ExpectNearVal(Invoke_o_log1p(1.0), std::log1p(1.0), 1e-12, "_o_log1p");
    ExpectNearVal(Invokelog1pl(1.0), std::log1p(1.0), 1e-12, "log1pl");
    ExpectNearVal(Invoke_o_log1pl(1.0), std::log1p(1.0), 1e-12, "_o_log1pl");
    ExpectNearVal(Invokelog2(64.0), 6.0, 1e-12, "log2");
    ExpectNearVal(Invoke_o_log2(64.0), 6.0, 1e-12, "_o_log2");
    ExpectNearVal(Invokelog2l(64.0), 6.0, 1e-12, "log2l");
    ExpectNearVal(Invoke_o_log2l(64.0), 6.0, 1e-12, "_o_log2l");
    ExpectNearVal(Invokelogb(16.0), 4.0, 0.0, "logb");
    ExpectNearVal(Invoke_o_logb_Ord1590(16.0), 4.0, 0.0, "_o_logb");
    ExpectNearVal(Invokelogbl(16.0), 4.0, 0.0, "logbl");
    ExpectNearVal(Invoke_o_logbl(16.0), 4.0, 0.0, "_o_logbl");
    ExpectNearVal(Invoke_logb(16.0), 4.0, 0.0, "_logb");
    ExpectNearVal(Invoke_o_logb(16.0), 4.0, 0.0, "_o__logb");
    ExpectNearVal(Invokenearbyint(2.6), 3.0, 0.0, "nearbyint");
    ExpectNearVal(Invoke_o_nearbyint(2.6), 3.0, 0.0, "_o_nearbyint");
    ExpectNearVal(Invokenearbyintl(2.6), 3.0, 0.0, "nearbyintl");
    ExpectNearVal(Invoke_o_nearbyintl(2.6), 3.0, 0.0, "_o_nearbyintl");
    ExpectNearVal(Invokerint(2.6), 3.0, 0.0, "rint");
    ExpectNearVal(Invoke_o_rint(2.6), 3.0, 0.0, "_o_rint");
    ExpectNearVal(Invokerintl(2.6), 3.0, 0.0, "rintl");
    ExpectNearVal(Invoke_o_rintl(2.6), 3.0, 0.0, "_o_rintl");
    ExpectNearVal(Invokeround(2.5), 3.0, 0.0, "round");
    ExpectNearVal(Invoke_o_round(2.5), 3.0, 0.0, "_o_round");
    ExpectNearVal(Invokeroundl(2.5), 3.0, 0.0, "roundl");
    ExpectNearVal(Invoke_o_roundl(2.5), 3.0, 0.0, "_o_roundl");
    ExpectNearVal(Invokesin(0.75), std::sin(0.75), 1e-12, "sin");
    ExpectNearVal(Invoke_o_sin(0.75), std::sin(0.75), 1e-12, "_o_sin");
    ExpectNearVal(Invokesinh(0.75), std::sinh(0.75), 1e-12, "sinh");
    ExpectNearVal(Invoke_o_sinh(0.75), std::sinh(0.75), 1e-12, "_o_sinh");
    ExpectNearVal(Invokesqrt(144.0), 12.0, 0.0, "sqrt");
    ExpectNearVal(Invoke_o_sqrt(144.0), 12.0, 0.0, "_o_sqrt");
    ExpectNearVal(Invoketan(0.5), std::tan(0.5), 1e-12, "tan");
    ExpectNearVal(Invoke_o_tan(0.5), std::tan(0.5), 1e-12, "_o_tan");
    ExpectNearVal(Invoketanh(0.5), std::tanh(0.5), 1e-12, "tanh");
    ExpectNearVal(Invoke_o_tanh(0.5), std::tanh(0.5), 1e-12, "_o_tanh");
    ExpectNearVal(Invoketgamma(5.0), 24.0, 1e-11, "tgamma");
    ExpectNearVal(Invoke_o_tgamma(5.0), 24.0, 1e-11, "_o_tgamma");
    ExpectNearVal(Invoketgammal(5.0), 24.0, 1e-11, "tgammal");
    ExpectNearVal(Invoke_o_tgammal(5.0), 24.0, 1e-11, "_o_tgammal");
    ExpectNearVal(Invoketrunc(-3.9), -3.0, 0.0, "trunc");
    ExpectNearVal(Invoketruncl(-3.9), -3.0, 0.0, "truncl");
    ExpectNearVal(Invoke_chgsign(3.5), -3.5, 0.0, "_chgsign");
    ExpectNearVal(Invoke_j0(0.0), 1.0, 1e-12, "_j0");
    ExpectNearVal(Invoke_o_j0(0.0), 1.0, 1e-12, "_o__j0");
    ExpectNearVal(Invoke_j1(0.0), 0.0, 1e-12, "_j1");
    ExpectNearVal(Invoke_o_j1(0.0), 0.0, 1e-12, "_o__j1");
    ExpectNearVal(Invoke_y0(1.0), 0.08825696421567696, 1e-09, "_y0");
    ExpectNearVal(Invoke_o_y0(1.0), 0.08825696421567696, 1e-09, "_o__y0");
    ExpectNearVal(Invoke_y1(1.0), -0.7812128213002887, 1e-09, "_y1");
    ExpectNearVal(Invoke_o_y1(1.0), -0.7812128213002887, 1e-09, "_o__y1");
    ExpectNearVal(Invokeacosf(0.5f), std::acos(0.5f), 1e-05f, "acosf");
    ExpectNearVal(Invoke_o_acosf(0.5f), std::acos(0.5f), 1e-05f, "_o_acosf");
    ExpectNearVal(Invokeacoshf(2.0f), std::acosh(2.0f), 1e-05f, "acoshf");
    ExpectNearVal(Invoke_o_acoshf(2.0f), std::acosh(2.0f), 1e-05f, "_o_acoshf");
    ExpectNearVal(Invokeasinf(0.5f), std::asin(0.5f), 1e-05f, "asinf");
    ExpectNearVal(Invoke_o_asinf(0.5f), std::asin(0.5f), 1e-05f, "_o_asinf");
    ExpectNearVal(Invokeasinhf(1.25f), std::asinh(1.25f), 1e-05f, "asinhf");
    ExpectNearVal(Invoke_o_asinhf(1.25f), std::asinh(1.25f), 1e-05f, "_o_asinhf");
    ExpectNearVal(Invokeatanf(1.0f), std::atan(1.0f), 1e-05f, "atanf");
    ExpectNearVal(Invoke_o_atanf(1.0f), std::atan(1.0f), 1e-05f, "_o_atanf");
    ExpectNearVal(Invokeatanhf(0.5f), std::atanh(0.5f), 1e-05f, "atanhf");
    ExpectNearVal(Invoke_o_atanhf(0.5f), std::atanh(0.5f), 1e-05f, "_o_atanhf");
    ExpectNearVal(Invokecbrtf(27.0f), 3.0f, 1e-05f, "cbrtf");
    ExpectNearVal(Invoke_o_cbrtf(27.0f), 3.0f, 1e-05f, "_o_cbrtf");
    ExpectNearVal(Invokeceilf(-2.3f), -2.0f, 0.0f, "ceilf");
    ExpectNearVal(Invoke_o_ceilf(-2.3f), -2.0f, 0.0f, "_o_ceilf");
    ExpectNearVal(Invokecosf(0.75f), std::cos(0.75f), 1e-05f, "cosf");
    ExpectNearVal(Invoke_o_cosf(0.75f), std::cos(0.75f), 1e-05f, "_o_cosf");
    ExpectNearVal(Invokecoshf(0.75f), std::cosh(0.75f), 1e-05f, "coshf");
    ExpectNearVal(Invoke_o_coshf(0.75f), std::cosh(0.75f), 1e-05f, "_o_coshf");
    ExpectNearVal(Invokeerff(1.0f), std::erf(1.0f), 1e-05f, "erff");
    ExpectNearVal(Invoke_o_erff(1.0f), std::erf(1.0f), 1e-05f, "_o_erff");
    ExpectNearVal(Invokeerfcf(1.0f), std::erfc(1.0f), 1e-05f, "erfcf");
    ExpectNearVal(Invoke_o_erfcf(1.0f), std::erfc(1.0f), 1e-05f, "_o_erfcf");
    ExpectNearVal(Invokeexpf(1.5f), std::exp(1.5f), 1e-05f, "expf");
    ExpectNearVal(Invoke_o_expf(1.5f), std::exp(1.5f), 1e-05f, "_o_expf");
    ExpectNearVal(Invokeexp2f(5.0f), 32.0f, 0.0001f, "exp2f");
    ExpectNearVal(Invoke_o_exp2f(5.0f), 32.0f, 0.0001f, "_o_exp2f");
    ExpectNearVal(Invokeexpm1f(0.5f), std::expm1(0.5f), 1e-05f, "expm1f");
    ExpectNearVal(Invokefloorf(2.9f), 2.0f, 0.0f, "floorf");
    ExpectNearVal(Invoke_o_floorf(2.9f), 2.0f, 0.0f, "_o_floorf");
    ExpectNearVal(Invokelgammaf(5.0f), std::lgamma(5.0f), 0.0001f, "lgammaf");
    ExpectNearVal(Invoke_o_lgammaf(5.0f), std::lgamma(5.0f), 0.0001f, "_o_lgammaf");
    ExpectNearVal(Invokelogf(2.5f), std::log(2.5f), 1e-05f, "logf");
    ExpectNearVal(Invoke_o_logf(2.5f), std::log(2.5f), 1e-05f, "_o_logf");
    ExpectNearVal(Invokelog10f(1000.0f), 3.0f, 1e-05f, "log10f");
    ExpectNearVal(Invoke_o_log10f(1000.0f), 3.0f, 1e-05f, "_o_log10f");
    ExpectNearVal(Invokelog1pf(1.0f), std::log1p(1.0f), 1e-05f, "log1pf");
    ExpectNearVal(Invoke_o_log1pf(1.0f), std::log1p(1.0f), 1e-05f, "_o_log1pf");
    ExpectNearVal(Invokelog2f(64.0f), 6.0f, 1e-05f, "log2f");
    ExpectNearVal(Invoke_o_log2f(64.0f), 6.0f, 1e-05f, "_o_log2f");
    ExpectNearVal(Invokelogbf(16.0f), 4.0f, 0.0f, "logbf");
    ExpectNearVal(Invoke_o_logbf_Ord1591(16.0f), 4.0f, 0.0f, "_o_logbf");
    ExpectNearVal(Invoke_logbf(16.0f), 4.0f, 0.0f, "_logbf");
    ExpectNearVal(Invoke_o_logbf(16.0f), 4.0f, 0.0f, "_o__logbf");
    ExpectNearVal(Invokenearbyintf(2.6f), 3.0f, 0.0f, "nearbyintf");
    ExpectNearVal(Invoke_o_nearbyintf(2.6f), 3.0f, 0.0f, "_o_nearbyintf");
    ExpectNearVal(Invokerintf(2.6f), 3.0f, 0.0f, "rintf");
    ExpectNearVal(Invoke_o_rintf(2.6f), 3.0f, 0.0f, "_o_rintf");
    ExpectNearVal(Invokeroundf(2.5f), 3.0f, 0.0f, "roundf");
    ExpectNearVal(Invoke_o_roundf(2.5f), 3.0f, 0.0f, "_o_roundf");
    ExpectNearVal(Invokesinf(0.75f), std::sin(0.75f), 1e-05f, "sinf");
    ExpectNearVal(Invoke_o_sinf(0.75f), std::sin(0.75f), 1e-05f, "_o_sinf");
    ExpectNearVal(Invokesinhf(0.75f), std::sinh(0.75f), 1e-05f, "sinhf");
    ExpectNearVal(Invoke_o_sinhf(0.75f), std::sinh(0.75f), 1e-05f, "_o_sinhf");
    ExpectNearVal(Invokesqrtf(144.0f), 12.0f, 0.0f, "sqrtf");
    ExpectNearVal(Invoke_o_sqrtf(144.0f), 12.0f, 0.0f, "_o_sqrtf");
    ExpectNearVal(Invoketanf(0.5f), std::tan(0.5f), 1e-05f, "tanf");
    ExpectNearVal(Invoke_o_tanf(0.5f), std::tan(0.5f), 1e-05f, "_o_tanf");
    ExpectNearVal(Invoketanhf(0.5f), std::tanh(0.5f), 1e-05f, "tanhf");
    ExpectNearVal(Invoke_o_tanhf(0.5f), std::tanh(0.5f), 1e-05f, "_o_tanhf");
    ExpectNearVal(Invoketgammaf(5.0f), 24.0f, 0.0001f, "tgammaf");
    ExpectNearVal(Invoke_o_tgammaf(5.0f), 24.0f, 0.0001f, "_o_tgammaf");
    ExpectNearVal(Invoketruncf(-3.9f), -3.0f, 0.0f, "truncf");
    ExpectNearVal(Invoke_chgsignf(3.5f), -3.5f, 0.0f, "_chgsignf");
}

TEST(Func_UcrtBase_MathAndChar, BinaryTernaryScaleAndSpecialMath)
{
    ExpectNearVal(Invokeatan2(1.0, 1.0), std::atan2(1.0, 1.0), 1e-12, "atan2");
    ExpectNearVal(Invoke_o_atan2(1.0, 1.0), std::atan2(1.0, 1.0), 1e-12, "_o_atan2");
    ExpectNearVal(Invokecopysign(5.5, -1.0), -5.5, 0.0, "copysign");
    ExpectNearVal(Invokecopysignl(5.5, -1.0), -5.5, 0.0, "copysignl");
    ExpectNearVal(Invoke_copysign(5.5, -1.0), -5.5, 0.0, "_copysign");
    ExpectNearVal(Invokefdim(9.0, 3.5), 5.5, 0.0, "fdim");
    ExpectNearVal(Invokefdiml(9.0, 3.5), 5.5, 0.0, "fdiml");
    ExpectNearVal(Invokefmax(3.25, 7.5), 7.5, 0.0, "fmax");
    ExpectNearVal(Invokefmaxl(3.25, 7.5), 7.5, 0.0, "fmaxl");
    ExpectNearVal(Invokefmin(3.25, 7.5), 3.25, 0.0, "fmin");
    ExpectNearVal(Invokefminl(3.25, 7.5), 3.25, 0.0, "fminl");
    ExpectNearVal(Invokefmod(10.5, 4.0), 2.5, 1e-12, "fmod");
    ExpectNearVal(Invoke_o_fmod(10.5, 4.0), 2.5, 1e-12, "_o_fmod");
    ExpectNearVal(Invokehypot(3.0, 4.0), 5.0, 1e-12, "hypot");
    ExpectNearVal(Invoke_o_hypot_Ord1541(3.0, 4.0), 5.0, 1e-12, "_o_hypot");
    ExpectNearVal(Invoke_hypot(3.0, 4.0), 5.0, 1e-12, "_hypot");
    ExpectNearVal(Invoke_o_hypot(3.0, 4.0), 5.0, 1e-12, "_o__hypot");
    ExpectNearVal(Invokenextafter(1.0, 2.0), std::nextafter(1.0, 2.0), 0.0, "nextafter");
    ExpectNearVal(Invoke_o_nextafter_Ord1621(1.0, 2.0), std::nextafter(1.0, 2.0), 0.0, "_o_nextafter");
    ExpectNearVal(Invokenextafterl(1.0, 2.0), std::nextafter(1.0, 2.0), 0.0, "nextafterl");
    ExpectNearVal(Invoke_o_nextafterl(1.0, 2.0), std::nextafter(1.0, 2.0), 0.0, "_o_nextafterl");
    ExpectNearVal(Invoke_nextafter(1.0, 2.0), std::nextafter(1.0, 2.0), 0.0, "_nextafter");
    ExpectNearVal(Invoke_o_nextafter(1.0, 2.0), std::nextafter(1.0, 2.0), 0.0, "_o__nextafter");
    ExpectNearVal(Invokenexttoward(1.0, 2.0), std::nextafter(1.0, 2.0), 0.0, "nexttoward");
    ExpectNearVal(Invoke_o_nexttoward(1.0, 2.0), std::nextafter(1.0, 2.0), 0.0, "_o_nexttoward");
    ExpectNearVal(Invokenexttowardl(1.0, 2.0), std::nextafter(1.0, 2.0), 0.0, "nexttowardl");
    ExpectNearVal(Invoke_o_nexttowardl(1.0, 2.0), std::nextafter(1.0, 2.0), 0.0, "_o_nexttowardl");
    ExpectNearVal(Invokepow(2.0, 10.0), 1024.0, 1e-12, "pow");
    ExpectNearVal(Invoke_o_pow(2.0, 10.0), 1024.0, 1e-12, "_o_pow");
    ExpectNearVal(Invokeremainder(5.5, 2.0), -0.5, 1e-12, "remainder");
    ExpectNearVal(Invoke_o_remainder(5.5, 2.0), -0.5, 1e-12, "_o_remainder");
    ExpectNearVal(Invokeremainderl(5.5, 2.0), -0.5, 1e-12, "remainderl");
    ExpectNearVal(Invoke_o_remainderl(5.5, 2.0), -0.5, 1e-12, "_o_remainderl");
    ExpectNearVal(Invokeatan2f(1.0f, 1.0f), std::atan2(1.0f, 1.0f), 1e-05f, "atan2f");
    ExpectNearVal(Invoke_o_atan2f(1.0f, 1.0f), std::atan2(1.0f, 1.0f), 1e-05f, "_o_atan2f");
    ExpectNearVal(Invokecopysignf(5.5f, -1.0f), -5.5f, 0.0f, "copysignf");
    ExpectNearVal(Invoke_copysignf(5.5f, -1.0f), -5.5f, 0.0f, "_copysignf");
    ExpectNearVal(Invokefdimf(9.0f, 3.5f), 5.5f, 0.0f, "fdimf");
    ExpectNearVal(Invokefmaxf(3.25f, 7.5f), 7.5f, 0.0f, "fmaxf");
    ExpectNearVal(Invokefminf(3.25f, 7.5f), 3.25f, 0.0f, "fminf");
    ExpectNearVal(Invokefmodf(10.5f, 4.0f), 2.5f, 1e-05f, "fmodf");
    ExpectNearVal(Invoke_o_fmodf(10.5f, 4.0f), 2.5f, 1e-05f, "_o_fmodf");
    ExpectNearVal(Invoke_hypotf(3.0f, 4.0f), 5.0f, 1e-05f, "_hypotf");
    ExpectNearVal(Invoke_o_hypotf(3.0f, 4.0f), 5.0f, 1e-05f, "_o__hypotf");
    ExpectNearVal(Invokenextafterf(1.0f, 2.0f), std::nextafter(1.0f, 2.0f), 0.0f, "nextafterf");
    ExpectNearVal(Invoke_o_nextafterf_Ord1622(1.0f, 2.0f), std::nextafter(1.0f, 2.0f), 0.0f, "_o_nextafterf");
    ExpectNearVal(Invoke_nextafterf(1.0f, 2.0f), std::nextafter(1.0f, 2.0f), 0.0f, "_nextafterf");
    ExpectNearVal(Invoke_o_nextafterf(1.0f, 2.0f), std::nextafter(1.0f, 2.0f), 0.0f, "_o__nextafterf");
    ExpectNearVal(Invokepowf(2.0f, 10.0f), 1024.0f, 0.0001f, "powf");
    ExpectNearVal(Invoke_o_powf(2.0f, 10.0f), 1024.0f, 0.0001f, "_o_powf");
    ExpectNearVal(Invokeremainderf(5.5f, 2.0f), -0.5f, 1e-05f, "remainderf");
    ExpectNearVal(Invoke_o_remainderf(5.5f, 2.0f), -0.5f, 1e-05f, "_o_remainderf");
    ExpectNearVal(Invokenexttowardf(1.0f, 2.0), std::nextafter(1.0f, 2.0f), 0.0f, "nexttowardf");
    ExpectNearVal(Invoke_o_nexttowardf(1.0f, 2.0), std::nextafter(1.0f, 2.0f), 0.0f, "_o_nexttowardf");
    ExpectNearVal(Invokefma(3.0, 4.0, 5.0), 17.0, 0.0, "fma");
    ExpectNearVal(Invoke_o_fma(3.0, 4.0, 5.0), 17.0, 0.0, "_o_fma");
    ExpectNearVal(Invokefmal(3.0, 4.0, 5.0), 17.0, 0.0, "fmal");
    ExpectNearVal(Invoke_o_fmal(3.0, 4.0, 5.0), 17.0, 0.0, "_o_fmal");
    ExpectNearVal(Invokefmaf(3.0f, 4.0f, 5.0f), 17.0f, 0.0f, "fmaf");
    ExpectNearVal(Invoke_o_fmaf(3.0f, 4.0f, 5.0f), 17.0f, 0.0f, "_o_fmaf");
    ExpectNearVal(Invokeldexp(1.5, 3), 12.0, 0.0, "ldexp");
    ExpectNearVal(Invoke_o_ldexp_Ord1570(1.5, 3), 12.0, 0.0, "_o_ldexp");
    ExpectNearVal(Invokescalbn(1.5, 3), 12.0, 0.0, "scalbn");
    ExpectNearVal(Invoke_o_scalbn(1.5, 3), 12.0, 0.0, "_o_scalbn");
    ExpectNearVal(Invokescalbnl(1.5, 3), 12.0, 0.0, "scalbnl");
    ExpectNearVal(Invoke_o_scalbnl(1.5, 3), 12.0, 0.0, "_o_scalbnl");
    ExpectNearVal(Invokescalbln(1.5, 3), 12.0, 0.0, "scalbln");
    ExpectNearVal(Invoke_o_scalbln(1.5, 3), 12.0, 0.0, "_o_scalbln");
    ExpectNearVal(Invokescalblnl(1.5, 3), 12.0, 0.0, "scalblnl");
    ExpectNearVal(Invoke_o_scalblnl(1.5, 3), 12.0, 0.0, "_o_scalblnl");
    ExpectNearVal(Invoke_scalb(1.5, 3), 12.0, 0.0, "_scalb");
    ExpectNearVal(Invoke_o_scalb(1.5, 3), 12.0, 0.0, "_o__scalb");
    ExpectNearVal(Invokescalbnf(1.5f, 3), 12.0f, 0.0f, "scalbnf");
    ExpectNearVal(Invoke_o_scalbnf(1.5f, 3), 12.0f, 0.0f, "_o_scalbnf");
    ExpectNearVal(Invokescalblnf(1.5f, 3), 12.0f, 0.0f, "scalblnf");
    ExpectNearVal(Invoke_o_scalblnf(1.5f, 3), 12.0f, 0.0f, "_o_scalblnf");
    ExpectNearVal(Invoke_scalbf(1.5f, 3), 12.0f, 0.0f, "_scalbf");
    ExpectNearVal(Invoke_o_scalbf(1.5f, 3), 12.0f, 0.0f, "_o__scalbf");
    ExpectNearVal(Invoke_jn(0, 0.0), 1.0, 1e-9, "_jn");
    ExpectNearVal(Invoke_o_jn(0, 0.0), 1.0, 1e-9, "_o__jn");
    ExpectNearVal(Invoke_yn(0, 1.0), 0.08825696421567696, 1e-9, "_yn");
    ExpectNearVal(Invoke_o_yn(0, 1.0), 0.08825696421567696, 1e-9, "_o__yn");
    {
        std::int32_t expOut = 0;
        EXPECT_DOUBLE_EQ(Invokefrexp(8.0, &expOut).value(), 0.5);
        EXPECT_EQ(expOut, 4);
        expOut = 0; EXPECT_DOUBLE_EQ(Invoke_o_frexp(8.0, &expOut).value(), 0.5); EXPECT_EQ(expOut, 4);
        double ip = 0.0;
        EXPECT_NEAR(Invokemodf(3.75, &ip).value(), 0.75, 1e-12); EXPECT_DOUBLE_EQ(ip, 3.0);
        ip = 0.0; EXPECT_NEAR(Invoke_o_modf(3.75, &ip).value(), 0.75, 1e-12); EXPECT_DOUBLE_EQ(ip, 3.0);
#if !defined(_M_IX86)
        float ipf = 0.0f;
#endif
#if !defined(_M_IX86)
        EXPECT_NEAR(Invokemodff(3.75f, &ipf).value(), 0.75f, 1e-5f); EXPECT_FLOAT_EQ(ipf, 3.0f);
#endif
#if !defined(_M_IX86)
        ipf = 0.0f; EXPECT_NEAR(Invoke_o_modff(3.75f, &ipf).value(), 0.75f, 1e-5f); EXPECT_FLOAT_EQ(ipf, 3.0f);
#endif
        { std::int32_t q = 0; EXPECT_NEAR(Invokeremquo(10.5, 4.0, &q).value(), -1.5, 1e-5); EXPECT_EQ(q & 7, 3); }
        { std::int32_t q = 0; EXPECT_NEAR(Invoke_o_remquo(10.5, 4.0, &q).value(), -1.5, 1e-5); EXPECT_EQ(q & 7, 3); }
        { std::int32_t q = 0; EXPECT_NEAR(Invokeremquol(10.5, 4.0, &q).value(), -1.5, 1e-5); EXPECT_EQ(q & 7, 3); }
        { std::int32_t q = 0; EXPECT_NEAR(Invoke_o_remquol(10.5, 4.0, &q).value(), -1.5, 1e-5); EXPECT_EQ(q & 7, 3); }
        { std::int32_t q = 0; EXPECT_NEAR(Invokeremquof(10.5f, 4.0f, &q).value(), -1.5f, 1e-5f); EXPECT_EQ(q & 7, 3); }
        { std::int32_t q = 0; EXPECT_NEAR(Invoke_o_remquof(10.5f, 4.0f, &q).value(), -1.5f, 1e-5f); EXPECT_EQ(q & 7, 3); }
        EXPECT_TRUE(std::isnan(Invokenan("1").value()));
        EXPECT_TRUE(std::isnan(Invoke_o_nan("1").value()));
        EXPECT_TRUE(std::isnan(Invokenanf("1").value()));
        EXPECT_TRUE(std::isnan(Invoke_o_nanf("1").value()));
        EXPECT_TRUE(std::isnan(Invokenanl("1").value()));
        EXPECT_TRUE(std::isnan(Invoke_o_nanl("1").value()));
        EXPECT_DOUBLE_EQ(Invoke_cabs(CrtComplex{ 3.0, 4.0 }).value(), 5.0);
        EXPECT_DOUBLE_EQ(Invoke_o_cabs(CrtComplex{ 3.0, 4.0 }).value(), 5.0);
        EXPECT_DOUBLE_EQ(Invoke_difftime32(100, 40).value(), 60.0);
        EXPECT_DOUBLE_EQ(Invoke_o_difftime32(100, 40).value(), 60.0);
        EXPECT_DOUBLE_EQ(Invoke_difftime64(2000LL, 500LL).value(), 1500.0);
        EXPECT_DOUBLE_EQ(Invoke_o_difftime64(2000LL, 500LL).value(), 1500.0);
    }
}

TEST(Func_UcrtBase_MathAndChar, FpClassificationRoundingAndDinkumPrimitives)
{
    const double dNan = std::numeric_limits<double>::quiet_NaN();
    [[maybe_unused]] const float fNan = std::numeric_limits<float>::quiet_NaN();
    EXPECT_EQ(Invokeilogb(32.0).value(), 5);
    EXPECT_EQ(Invokeilogbl(32.0).value(), 5);
    EXPECT_EQ(Invokeilogbf(32.0f).value(), 5);
    EXPECT_EQ(Invokelrint(6.8).value(), 7);
    EXPECT_EQ(Invoke_o_lrint(6.8).value(), 7);
    EXPECT_EQ(Invokelrintl(6.8).value(), 7);
    EXPECT_EQ(Invoke_o_lrintl(6.8).value(), 7);
    EXPECT_EQ(Invokelrintf(6.8f).value(), 7);
    EXPECT_EQ(Invoke_o_lrintf(6.8f).value(), 7);
    EXPECT_EQ(Invokelround(6.8).value(), 7);
    EXPECT_EQ(Invoke_o_lround(6.8).value(), 7);
    EXPECT_EQ(Invokelroundl(6.8).value(), 7);
    EXPECT_EQ(Invoke_o_lroundl(6.8).value(), 7);
    EXPECT_EQ(Invokelroundf(6.8f).value(), 7);
    EXPECT_EQ(Invoke_o_lroundf(6.8f).value(), 7);
    EXPECT_EQ(Invokellrint(6.8).value(), 7LL);
    EXPECT_EQ(Invoke_o_llrint(6.8).value(), 7LL);
    EXPECT_EQ(Invokellrintl(6.8).value(), 7LL);
    EXPECT_EQ(Invoke_o_llrintl(6.8).value(), 7LL);
    EXPECT_EQ(Invokellrintf(6.8f).value(), 7LL);
    EXPECT_EQ(Invoke_o_llrintf(6.8f).value(), 7LL);
    EXPECT_EQ(Invokellround(6.8).value(), 7LL);
    EXPECT_EQ(Invoke_o_llround(6.8).value(), 7LL);
    EXPECT_EQ(Invokellroundl(6.8).value(), 7LL);
    EXPECT_EQ(Invoke_o_llroundl(6.8).value(), 7LL);
    EXPECT_EQ(Invokellroundf(6.8f).value(), 7LL);
    EXPECT_EQ(Invoke_o_llroundf(6.8f).value(), 7LL);
    EXPECT_NE(Invoke_finite(1.0).value(), 0); EXPECT_EQ(Invoke_finite(dNan).value(), 0);
#if !defined(_M_IX86)
    EXPECT_NE(Invoke_finitef(1.0f).value(), 0); EXPECT_EQ(Invoke_finitef(fNan).value(), 0);
#endif
    EXPECT_NE(Invoke_isnan(dNan).value(), 0); EXPECT_EQ(Invoke_isnan(1.0).value(), 0);
#if !defined(_M_IX86)
    EXPECT_NE(Invoke_isnanf(fNan).value(), 0); EXPECT_EQ(Invoke_isnanf(1.0f).value(), 0);
#endif
    EXPECT_EQ(Invoke_fpclass(0.0).value(), 0x0040);
    EXPECT_EQ(Invoke_o_fpclass(0.0).value(), 0x0040);
#if !defined(_M_IX86)
    EXPECT_EQ(Invoke_fpclassf(0.0f).value(), 0x0040);
#endif
#if !defined(_M_IX86)
    EXPECT_EQ(Invoke_o_fpclassf(0.0f).value(), 0x0040);
#endif
    EXPECT_NE(Invoke_dsign(-2.0).value(), 0); EXPECT_EQ(Invoke_dsign(2.0).value(), 0);
    EXPECT_NE(Invoke_o_dsign(-2.0).value(), 0);
    EXPECT_NE(Invoke_ldsign(-2.0).value(), 0); EXPECT_EQ(Invoke_ldsign(2.0).value(), 0);
    EXPECT_NE(Invoke_o_ldsign(-2.0).value(), 0);
    EXPECT_NE(Invoke_fdsign(-2.0f).value(), 0); EXPECT_EQ(Invoke_fdsign(2.0f).value(), 0);
    EXPECT_NE(Invoke_o_fdsign(-2.0f).value(), 0);
    EXPECT_EQ(Invoke_dclass(0.0).value(), 0); EXPECT_EQ(Invoke_dclass(1.5).value(), -1);
    EXPECT_EQ(Invoke_o_dclass(0.0).value(), 0);
    EXPECT_EQ(Invoke_ldclass(0.0).value(), 0); EXPECT_EQ(Invoke_ldclass(1.5).value(), -1);
    EXPECT_EQ(Invoke_o_ldclass(0.0).value(), 0);
    EXPECT_EQ(Invoke_fdclass(0.0f).value(), 0); EXPECT_EQ(Invoke_fdclass(1.5f).value(), -1);
    EXPECT_EQ(Invoke_o_fdclass(0.0f).value(), 0);
    EXPECT_EQ(Invoke_dpcomp(1.0, 2.0).value(), 1); EXPECT_EQ(Invoke_dpcomp(2.0, 2.0).value(), 2); EXPECT_EQ(Invoke_dpcomp(3.0, 2.0).value(), 4);
    EXPECT_EQ(Invoke_o_dpcomp(1.0, 2.0).value(), 1);
    EXPECT_EQ(Invoke_ldpcomp(1.0, 2.0).value(), 1); EXPECT_EQ(Invoke_ldpcomp(2.0, 2.0).value(), 2); EXPECT_EQ(Invoke_ldpcomp(3.0, 2.0).value(), 4);
    EXPECT_EQ(Invoke_o_ldpcomp(1.0, 2.0).value(), 1);
    EXPECT_EQ(Invoke_fdpcomp(1.0f, 2.0f).value(), 1); EXPECT_EQ(Invoke_fdpcomp(2.0f, 2.0f).value(), 2); EXPECT_EQ(Invoke_fdpcomp(3.0f, 2.0f).value(), 4);
    EXPECT_EQ(Invoke_o_fdpcomp(1.0f, 2.0f).value(), 1);
    { double v = 1.5; EXPECT_EQ(Invoke_dtest(&v).value(), -1); }
    { double v = 0.0; EXPECT_EQ(Invoke_o_dtest(&v).value(), 0); }
    { double v = 1.5; EXPECT_EQ(Invoke_ldtest(&v).value(), -1); }
    { double v = 0.0; EXPECT_EQ(Invoke_o_ldtest(&v).value(), 0); }
    { float v = 1.5f; EXPECT_EQ(Invoke_fdtest(&v).value(), -1); }
    { double v = 1.5; EXPECT_EQ(Invoke_dscale(&v, 3).value(), -1); EXPECT_NEAR(v, 12.0, 1e-5); }
    { double v = 1.5; EXPECT_EQ(Invoke_o_dscale(&v, 2).value(), -1); EXPECT_NEAR(v, 6.0, 1e-5); }
    { double v = 1.5; EXPECT_EQ(Invoke_ldscale(&v, 3).value(), -1); EXPECT_NEAR(v, 12.0, 1e-5); }
    { double v = 1.5; EXPECT_EQ(Invoke_o_ldscale(&v, 2).value(), -1); EXPECT_NEAR(v, 6.0, 1e-5); }
    { float v = 1.5f; EXPECT_EQ(Invoke_fdscale(&v, 3).value(), -1); EXPECT_NEAR(v, 12.0f, 1e-5f); }
    { float v = 1.5f; EXPECT_EQ(Invoke_o_fdscale(&v, 2).value(), -1); EXPECT_NEAR(v, 6.0f, 1e-5f); }
    { std::int16_t ex = 0; double v = 8.0; EXPECT_EQ(Invoke_dunscale(&ex, &v).value(), -1); EXPECT_EQ(ex, 4); EXPECT_NEAR(v, 0.5, 1e-5); }
    { std::int16_t ex = 0; double v = 8.0; EXPECT_EQ(Invoke_o_dunscale(&ex, &v).value(), -1); EXPECT_EQ(ex, 4); }
    { std::int16_t ex = 0; double v = 8.0; EXPECT_EQ(Invoke_ldunscale(&ex, &v).value(), -1); EXPECT_EQ(ex, 4); EXPECT_NEAR(v, 0.5, 1e-5); }
    { std::int16_t ex = 0; double v = 8.0; EXPECT_EQ(Invoke_o_ldunscale(&ex, &v).value(), -1); EXPECT_EQ(ex, 4); }
    { std::int16_t ex = 0; float v = 8.0f; EXPECT_EQ(Invoke_fdunscale(&ex, &v).value(), -1); EXPECT_EQ(ex, 4); EXPECT_NEAR(v, 0.5f, 1e-5f); }
    { double v = 3.75; EXPECT_NE(Invoke_d_int(&v, 0).value(), 0); EXPECT_NEAR(v, 3.0, 1e-5); }
    { double v = 3.75; EXPECT_NE(Invoke_o_d_int(&v, 0).value(), 0); EXPECT_NEAR(v, 3.0, 1e-5); }
    { double v = 3.75; EXPECT_NE(Invoke_ld_int(&v, 0).value(), 0); EXPECT_NEAR(v, 3.0, 1e-5); }
    { double v = 3.75; EXPECT_NE(Invoke_o_ld_int(&v, 0).value(), 0); EXPECT_NEAR(v, 3.0, 1e-5); }
    { float v = 3.75f; EXPECT_NE(Invoke_fd_int(&v, 0).value(), 0); EXPECT_NEAR(v, 3.0f, 1e-5f); }
    { float v = 3.75f; EXPECT_NE(Invoke_o_fd_int(&v, 0).value(), 0); EXPECT_NEAR(v, 3.0f, 1e-5f); }
    EXPECT_NEAR(Invoke_dlog(100.0, 1).value(), 2.0, 1e-5);
    EXPECT_NEAR(Invoke_o_dlog(100.0, 1).value(), 2.0, 1e-5);
    EXPECT_NEAR(Invoke_ldlog(100.0, 1).value(), 2.0, 1e-5);
    EXPECT_NEAR(Invoke_o_ldlog(100.0, 1).value(), 2.0, 1e-5);
    EXPECT_NEAR(Invoke_fdlog(100.0f, 1).value(), 2.0f, 1e-5f);
    EXPECT_NEAR(Invoke_o_fdlog(100.0f, 1).value(), 2.0f, 1e-5f);
    EXPECT_NEAR(Invoke_dsin(0.5, 0U).value(), std::sin(0.5), 1e-5);
    EXPECT_NEAR(Invoke_o_dsin(0.5, 0U).value(), std::sin(0.5), 1e-5);
    EXPECT_NEAR(Invoke_ldsin(0.5, 0U).value(), std::sin(0.5), 1e-5);
    EXPECT_NEAR(Invoke_o_ldsin(0.5, 0U).value(), std::sin(0.5), 1e-5);
    EXPECT_NEAR(Invoke_fdsin(0.5f, 0U).value(), std::sin(0.5f), 1e-5f);
    EXPECT_NEAR(Invoke_o_fdsin(0.5f, 0U).value(), std::sin(0.5f), 1e-5f);
    { const double c[3] = { 2.0, 3.0, 1.0 }; EXPECT_NEAR(Invoke_dpoly(4.0, c, 2).value(), 45.0, 1e-4); }
    { const double c[3] = { 2.0, 3.0, 1.0 }; EXPECT_NEAR(Invoke_o_dpoly(4.0, c, 2).value(), 45.0, 1e-4); }
    { const double c[3] = { 2.0, 3.0, 1.0 }; EXPECT_NEAR(Invoke_ldpoly(4.0, c, 2).value(), 45.0, 1e-4); }
    { const double c[3] = { 2.0, 3.0, 1.0 }; EXPECT_NEAR(Invoke_o_ldpoly(4.0, c, 2).value(), 45.0, 1e-4); }
    { const float c[3] = { 2.0f, 3.0f, 1.0f }; EXPECT_NEAR(Invoke_fdpoly(4.0f, c, 2).value(), 45.0f, 1e-4f); }
    { const float c[3] = { 2.0f, 3.0f, 1.0f }; EXPECT_NEAR(Invoke_o_fdpoly(4.0f, c, 2).value(), 45.0f, 1e-4f); }
    { double v = 0.0; EXPECT_EQ(Invoke_dexp(&v, 1.0, 0).value(), -1); EXPECT_NEAR(v, 1.0, 1e-5); }
    { double v = 0.0; EXPECT_EQ(Invoke_ldexp(&v, 1.0, 0).value(), -1); EXPECT_NEAR(v, 1.0, 1e-5); }
    { double v = 0.0; EXPECT_EQ(Invoke_o_ldexp(&v, 1.0, 0).value(), -1); EXPECT_NEAR(v, 1.0, 1e-5); }
    { float v = 0.0f; EXPECT_EQ(Invoke_fdexp(&v, 1.0f, 0).value(), -1); EXPECT_NEAR(v, 1.0f, 1e-5f); }
    { float v = 0.0f; EXPECT_EQ(Invoke_o_fdexp(&v, 1.0f, 0).value(), -1); EXPECT_NEAR(v, 1.0f, 1e-5f); }
}

TEST(Func_UcrtBase_MathAndChar, CompleteComplexArithmeticDoubleFloatLongDouble)
{
    {
        const DComplex z = Invoke_Cbuild(3.0, 4.0).value();
        EXPECT_NEAR(Invokecreal(z).value(), 3.0, 1e-11);
        EXPECT_NEAR(Invokecimag(z).value(), 4.0, 1e-11);
        EXPECT_NEAR(Invokecabs(z).value(), 5.0, 1e-11);
        EXPECT_NEAR(Invokenorm(z).value(), 25.0, 1e-11);
        EXPECT_NEAR(Invokecarg(z).value(), std::atan2(4.0, 3.0), 1e-11);
        const DComplex cj = Invokeconj(z).value();
        EXPECT_NEAR(static_cast<double>(cj.val[0]), 3.0, 1e-11); EXPECT_NEAR(static_cast<double>(cj.val[1]), -4.0, 1e-11);
        const DComplex pr = Invokecproj(z).value();
        EXPECT_NEAR(static_cast<double>(pr.val[0]), 3.0, 1e-11); EXPECT_NEAR(static_cast<double>(pr.val[1]), 4.0, 1e-11);
        const DComplex sq = Invoke_Cmulcc(z, z).value();
        EXPECT_NEAR(static_cast<double>(sq.val[0]), -7.0, 1e-11); EXPECT_NEAR(static_cast<double>(sq.val[1]), 24.0, 1e-11);
        const DComplex sc = Invoke_Cmulcr(z, 2.0).value();
        EXPECT_NEAR(static_cast<double>(sc.val[0]), 6.0, 1e-11); EXPECT_NEAR(static_cast<double>(sc.val[1]), 8.0, 1e-11);
        const DComplex z0 = Invoke_Cbuild(0.0, 0.0).value();
        const DComplex z1 = Invoke_Cbuild(1.0, 0.0).value();
        const DComplex z2 = Invoke_Cbuild(2.0, 0.0).value();
        const DComplex z4 = Invoke_Cbuild(4.0, 0.0).value();
        const DComplex z10 = Invoke_Cbuild(10.0, 0.0).value();
        const DComplex zh = Invoke_Cbuild(0.5, 0.0).value();
        EXPECT_NEAR(static_cast<double>(Invokecsqrt(z4).value().val[0]), 2.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecexp(z0).value().val[0]), 1.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokeclog(z1).value().val[0]), 0.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokeclog10(z10).value().val[0]), 1.0, 1e-11);
        EXPECT_NEAR(Invokecpow(z2, z4).value().val[0], 16.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecsin(z0).value().val[0]), 0.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokeccos(z0).value().val[0]), 1.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokectan(z0).value().val[0]), 0.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecasin(zh).value().val[0]), std::asin(0.5), 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecacos(zh).value().val[0]), std::acos(0.5), 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecatan(z1).value().val[0]), std::atan(1.0), 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecsinh(z0).value().val[0]), 0.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokeccosh(z0).value().val[0]), 1.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokectanh(z0).value().val[0]), 0.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecasinh(z0).value().val[0]), 0.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecacosh(z1).value().val[0]), 0.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecatanh(zh).value().val[0]), std::atanh(0.5), 1e-11);
    }
    {
        const FComplex z = Invoke_FCbuild(3.0f, 4.0f).value();
        EXPECT_NEAR(Invokecrealf(z).value(), 3.0f, 0.0001f);
        EXPECT_NEAR(Invokecimagf(z).value(), 4.0f, 0.0001f);
        EXPECT_NEAR(Invokecabsf(z).value(), 5.0f, 0.0001f);
        EXPECT_NEAR(Invokenormf(z).value(), 25.0f, 0.0001f);
        EXPECT_NEAR(Invokecargf(z).value(), std::atan2(4.0f, 3.0f), 0.0001f);
        const FComplex cj = Invokeconjf(z).value();
        EXPECT_NEAR(static_cast<double>(cj.val[0]), 3.0f, 0.0001f); EXPECT_NEAR(static_cast<double>(cj.val[1]), -4.0f, 0.0001f);
        const FComplex pr = Invokecprojf(z).value();
        EXPECT_NEAR(static_cast<double>(pr.val[0]), 3.0f, 0.0001f); EXPECT_NEAR(static_cast<double>(pr.val[1]), 4.0f, 0.0001f);
        const FComplex sq = Invoke_FCmulcc(z, z).value();
        EXPECT_NEAR(static_cast<double>(sq.val[0]), -7.0f, 0.0001f); EXPECT_NEAR(static_cast<double>(sq.val[1]), 24.0f, 0.0001f);
        const FComplex sc = Invoke_FCmulcr(z, 2.0f).value();
        EXPECT_NEAR(static_cast<double>(sc.val[0]), 6.0f, 0.0001f); EXPECT_NEAR(static_cast<double>(sc.val[1]), 8.0f, 0.0001f);
        const FComplex z0 = Invoke_FCbuild(0.0f, 0.0f).value();
        const FComplex z1 = Invoke_FCbuild(1.0f, 0.0f).value();
        const FComplex z2 = Invoke_FCbuild(2.0f, 0.0f).value();
        const FComplex z4 = Invoke_FCbuild(4.0f, 0.0f).value();
        const FComplex z10 = Invoke_FCbuild(10.0f, 0.0f).value();
        const FComplex zh = Invoke_FCbuild(0.5f, 0.0f).value();
        EXPECT_NEAR(static_cast<double>(Invokecsqrtf(z4).value().val[0]), 2.0f, 0.0001f);
        EXPECT_NEAR(static_cast<double>(Invokecexpf(z0).value().val[0]), 1.0f, 0.0001f);
        EXPECT_NEAR(static_cast<double>(Invokeclogf(z1).value().val[0]), 0.0f, 0.0001f);
        EXPECT_NEAR(static_cast<double>(Invokeclog10f(z10).value().val[0]), 1.0f, 0.0001f);
        EXPECT_NEAR(Invokecpowf(z2, z4).value().val[0], 16.0f, 0.0001f);
        EXPECT_NEAR(static_cast<double>(Invokecsinf(z0).value().val[0]), 0.0f, 0.0001f);
        EXPECT_NEAR(static_cast<double>(Invokeccosf(z0).value().val[0]), 1.0f, 0.0001f);
        EXPECT_NEAR(static_cast<double>(Invokectanf(z0).value().val[0]), 0.0f, 0.0001f);
        EXPECT_NEAR(static_cast<double>(Invokecasinf(zh).value().val[0]), std::asin(0.5f), 0.0001f);
        EXPECT_NEAR(static_cast<double>(Invokecacosf(zh).value().val[0]), std::acos(0.5f), 0.0001f);
        EXPECT_NEAR(static_cast<double>(Invokecatanf(z1).value().val[0]), std::atan(1.0f), 0.0001f);
        EXPECT_NEAR(static_cast<double>(Invokecsinhf(z0).value().val[0]), 0.0f, 0.0001f);
        EXPECT_NEAR(static_cast<double>(Invokeccoshf(z0).value().val[0]), 1.0f, 0.0001f);
        EXPECT_NEAR(static_cast<double>(Invokectanhf(z0).value().val[0]), 0.0f, 0.0001f);
        EXPECT_NEAR(static_cast<double>(Invokecasinhf(z0).value().val[0]), 0.0f, 0.0001f);
        EXPECT_NEAR(static_cast<double>(Invokecacoshf(z1).value().val[0]), 0.0f, 0.0001f);
        EXPECT_NEAR(static_cast<double>(Invokecatanhf(zh).value().val[0]), std::atanh(0.5f), 0.0001f);
    }
    {
        const LComplex z = Invoke_LCbuild(3.0, 4.0).value();
        EXPECT_NEAR(Invokecreall(z).value(), 3.0, 1e-11);
        EXPECT_NEAR(Invokecimagl(z).value(), 4.0, 1e-11);
        EXPECT_NEAR(Invokecabsl(z).value(), 5.0, 1e-11);
        EXPECT_NEAR(Invokenorml(z).value(), 25.0, 1e-11);
        EXPECT_NEAR(Invokecargl(z).value(), std::atan2(4.0, 3.0), 1e-11);
        const LComplex cj = Invokeconjl(z).value();
        EXPECT_NEAR(static_cast<double>(cj.val[0]), 3.0, 1e-11); EXPECT_NEAR(static_cast<double>(cj.val[1]), -4.0, 1e-11);
        const LComplex pr = Invokecprojl(z).value();
        EXPECT_NEAR(static_cast<double>(pr.val[0]), 3.0, 1e-11); EXPECT_NEAR(static_cast<double>(pr.val[1]), 4.0, 1e-11);
        const LComplex sq = Invoke_LCmulcc(z, z).value();
        EXPECT_NEAR(static_cast<double>(sq.val[0]), -7.0, 1e-11); EXPECT_NEAR(static_cast<double>(sq.val[1]), 24.0, 1e-11);
        const LComplex sc = Invoke_LCmulcr(z, 2.0).value();
        EXPECT_NEAR(static_cast<double>(sc.val[0]), 6.0, 1e-11); EXPECT_NEAR(static_cast<double>(sc.val[1]), 8.0, 1e-11);
        const LComplex z0 = Invoke_LCbuild(0.0, 0.0).value();
        const LComplex z1 = Invoke_LCbuild(1.0, 0.0).value();
        const LComplex z2 = Invoke_LCbuild(2.0, 0.0).value();
        const LComplex z4 = Invoke_LCbuild(4.0, 0.0).value();
        const LComplex z10 = Invoke_LCbuild(10.0, 0.0).value();
        const LComplex zh = Invoke_LCbuild(0.5, 0.0).value();
        EXPECT_NEAR(static_cast<double>(Invokecsqrtl(z4).value().val[0]), 2.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecexpl(z0).value().val[0]), 1.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokeclogl(z1).value().val[0]), 0.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokeclog10l(z10).value().val[0]), 1.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecpowl(z2, z4).value().val[0]), 16.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecsinl(z0).value().val[0]), 0.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokeccosl(z0).value().val[0]), 1.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokectanl(z0).value().val[0]), 0.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecasinl(zh).value().val[0]), std::asin(0.5), 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecacosl(zh).value().val[0]), std::acos(0.5), 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecatanl(z1).value().val[0]), std::atan(1.0), 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecsinhl(z0).value().val[0]), 0.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokeccoshl(z0).value().val[0]), 1.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokectanhl(z0).value().val[0]), 0.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecasinhl(z0).value().val[0]), 0.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecacoshl(z1).value().val[0]), 0.0, 1e-11);
        EXPECT_NEAR(static_cast<double>(Invokecatanhl(zh).value().val[0]), std::atanh(0.5), 1e-11);
    }
}

TEST(Func_UcrtBase_MathAndChar, FloatStringParsingAndFormattingRoundTrips)
{
    ScopedCrtLocaleC loc;
    ASSERT_TRUE(loc.Valid());
    EXPECT_NEAR(Invokeatof("123.5").value(), 123.5, 1e-12);
    EXPECT_NEAR(Invoke_o_atof("123.5").value(), 123.5, 1e-12);
    EXPECT_NEAR(Invoke_atof_l("123.5", loc.Get()).value(), 123.5, 1e-12);
    EXPECT_NEAR(Invoke_o_atof_l("123.5", loc.Get()).value(), 123.5, 1e-12);
    EXPECT_NEAR(Invoke_wtof(L"123.5").value(), 123.5, 1e-12);
    EXPECT_NEAR(Invoke_o_wtof(L"123.5").value(), 123.5, 1e-12);
    EXPECT_NEAR(Invoke_wtof_l(L"123.5", loc.Get()).value(), 123.5, 1e-12);
    EXPECT_NEAR(Invoke_o_wtof_l(L"123.5", loc.Get()).value(), 123.5, 1e-12);
    { char* end = nullptr; EXPECT_NEAR(Invokestrtod("42.25xyz", &end).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, 'x'); }
    { char* end = nullptr; EXPECT_NEAR(Invoke_o_strtod("42.25xyz", &end).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, 'x'); }
    { char* end = nullptr; EXPECT_NEAR(Invokestrtof("42.25xyz", &end).value(), 42.25f, 1e-5f); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, 'x'); }
    { char* end = nullptr; EXPECT_NEAR(Invoke_o_strtof("42.25xyz", &end).value(), 42.25f, 1e-5f); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, 'x'); }
    { char* end = nullptr; EXPECT_NEAR(Invokestrtold("42.25xyz", &end).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, 'x'); }
    { char* end = nullptr; EXPECT_NEAR(Invoke_o_strtold("42.25xyz", &end).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, 'x'); }
    { char* end = nullptr; EXPECT_NEAR(Invoke_strtod_l("42.25xyz", &end, loc.Get()).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, 'x'); }
    { char* end = nullptr; EXPECT_NEAR(Invoke_o_strtod_l("42.25xyz", &end, loc.Get()).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, 'x'); }
    { char* end = nullptr; EXPECT_NEAR(Invoke_strtof_l("42.25xyz", &end, loc.Get()).value(), 42.25f, 1e-5f); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, 'x'); }
    { char* end = nullptr; EXPECT_NEAR(Invoke_o_strtof_l("42.25xyz", &end, loc.Get()).value(), 42.25f, 1e-5f); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, 'x'); }
    { char* end = nullptr; EXPECT_NEAR(Invoke_strtold_l("42.25xyz", &end, loc.Get()).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, 'x'); }
    { char* end = nullptr; EXPECT_NEAR(Invoke_o_strtold_l("42.25xyz", &end, loc.Get()).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, 'x'); }
    { wchar_t* end = nullptr; EXPECT_NEAR(Invokewcstod(L"42.25xyz", &end).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, L'x'); }
    { wchar_t* end = nullptr; EXPECT_NEAR(Invoke_o_wcstod(L"42.25xyz", &end).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, L'x'); }
    { wchar_t* end = nullptr; EXPECT_NEAR(Invokewcstof(L"42.25xyz", &end).value(), 42.25f, 1e-5f); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, L'x'); }
    { wchar_t* end = nullptr; EXPECT_NEAR(Invoke_o_wcstof(L"42.25xyz", &end).value(), 42.25f, 1e-5f); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, L'x'); }
    { wchar_t* end = nullptr; EXPECT_NEAR(Invokewcstold(L"42.25xyz", &end).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, L'x'); }
    { wchar_t* end = nullptr; EXPECT_NEAR(Invoke_o_wcstold(L"42.25xyz", &end).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, L'x'); }
    { wchar_t* end = nullptr; EXPECT_NEAR(Invoke_wcstod_l(L"42.25xyz", &end, loc.Get()).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, L'x'); }
    { wchar_t* end = nullptr; EXPECT_NEAR(Invoke_o_wcstod_l(L"42.25xyz", &end, loc.Get()).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, L'x'); }
    { wchar_t* end = nullptr; EXPECT_NEAR(Invoke_wcstof_l(L"42.25xyz", &end, loc.Get()).value(), 42.25f, 1e-5f); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, L'x'); }
    { wchar_t* end = nullptr; EXPECT_NEAR(Invoke_o_wcstof_l(L"42.25xyz", &end, loc.Get()).value(), 42.25f, 1e-5f); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, L'x'); }
    { wchar_t* end = nullptr; EXPECT_NEAR(Invoke_wcstold_l(L"42.25xyz", &end, loc.Get()).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, L'x'); }
    { wchar_t* end = nullptr; EXPECT_NEAR(Invoke_o_wcstold_l(L"42.25xyz", &end, loc.Get()).value(), 42.25, 1e-5); ASSERT_NE(end, nullptr); EXPECT_EQ(*end, L'x'); }
    {
        std::int32_t dec = 0; std::int32_t sign = 0;
        const char* p = Invoke_ecvt(-12.5, 4, &dec, &sign).value(); ASSERT_NE(p, nullptr); EXPECT_STREQ(p, "1250"); EXPECT_EQ(dec, 2); EXPECT_NE(sign, 0);
        p = Invoke_o_ecvt(-12.5, 4, &dec, &sign).value(); ASSERT_NE(p, nullptr); EXPECT_STREQ(p, "1250");
        char buf[64]{};
        EXPECT_EQ(Invoke_ecvt_s(buf, sizeof(buf), -12.5, 4, &dec, &sign).value(), 0); EXPECT_STREQ(buf, "1250");
        EXPECT_NE(Invoke_ecvt_s(buf, 2U, -12.5, 4, &dec, &sign).value(), 0);
        EXPECT_EQ(Invoke_o_ecvt_s(buf, sizeof(buf), -12.5, 4, &dec, &sign).value(), 0); EXPECT_STREQ(buf, "1250");
        p = Invoke_fcvt(12.5, 2, &dec, &sign).value(); ASSERT_NE(p, nullptr); EXPECT_STREQ(p, "1250"); EXPECT_EQ(dec, 2); EXPECT_EQ(sign, 0);
        p = Invoke_o_fcvt(12.5, 2, &dec, &sign).value(); ASSERT_NE(p, nullptr); EXPECT_STREQ(p, "1250");
        EXPECT_EQ(Invoke_fcvt_s(buf, sizeof(buf), 12.5, 2, &dec, &sign).value(), 0); EXPECT_STREQ(buf, "1250");
        EXPECT_NE(Invoke_fcvt_s(buf, 2U, 12.5, 2, &dec, &sign).value(), 0);
        EXPECT_EQ(Invoke_o_fcvt_s(buf, sizeof(buf), 12.5, 2, &dec, &sign).value(), 0); EXPECT_STREQ(buf, "1250");
        p = Invoke_gcvt(12.5, 4, buf).value(); ASSERT_NE(p, nullptr); EXPECT_STREQ(buf, "12.5");
        p = Invoke_o_gcvt(12.5, 4, buf).value(); ASSERT_NE(p, nullptr); EXPECT_STREQ(buf, "12.5");
        EXPECT_EQ(Invoke_gcvt_s(buf, sizeof(buf), 12.5, 4).value(), 0); EXPECT_STREQ(buf, "12.5");
        EXPECT_NE(Invoke_gcvt_s(buf, 2U, 12.5, 4).value(), 0);
        EXPECT_EQ(Invoke_o_gcvt_s(buf, sizeof(buf), 12.5, 4).value(), 0); EXPECT_STREQ(buf, "12.5");
    }
}

TEST(Func_UcrtBase_MathAndChar, CompleteNarrowWideAndMultibyteCtypeWithLocales)
{
    ScopedCrtLocaleC loc;
    ASSERT_TRUE(loc.Valid());
    EXPECT_NE(Invokeisalnum('A').value(), 0); EXPECT_EQ(Invokeisalnum('!').value(), 0);
    EXPECT_NE(Invoke_o_isalnum('A').value(), 0); EXPECT_EQ(Invoke_o_isalnum('!').value(), 0);
    EXPECT_NE(Invoke_isalnum_l('A', loc.Get()).value(), 0); EXPECT_EQ(Invoke_isalnum_l('!', loc.Get()).value(), 0);
    EXPECT_NE(Invokeisalpha('A').value(), 0); EXPECT_EQ(Invokeisalpha('5').value(), 0);
    EXPECT_NE(Invoke_o_isalpha('A').value(), 0); EXPECT_EQ(Invoke_o_isalpha('5').value(), 0);
    EXPECT_NE(Invoke_isalpha_l('A', loc.Get()).value(), 0); EXPECT_EQ(Invoke_isalpha_l('5', loc.Get()).value(), 0);
    EXPECT_NE(Invokeisblank('\t').value(), 0); EXPECT_EQ(Invokeisblank('A').value(), 0);
    EXPECT_NE(Invoke_o_isblank('\t').value(), 0); EXPECT_EQ(Invoke_o_isblank('A').value(), 0);
    EXPECT_NE(Invoke_isblank_l(' ', loc.Get()).value(), 0); EXPECT_EQ(Invoke_isblank_l('A', loc.Get()).value(), 0);
    EXPECT_NE(Invokeiscntrl(0x07).value(), 0); EXPECT_EQ(Invokeiscntrl('A').value(), 0);
    EXPECT_NE(Invoke_o_iscntrl(0x07).value(), 0); EXPECT_EQ(Invoke_o_iscntrl('A').value(), 0);
    EXPECT_NE(Invoke_iscntrl_l(0x07, loc.Get()).value(), 0); EXPECT_EQ(Invoke_iscntrl_l('A', loc.Get()).value(), 0);
    EXPECT_NE(Invokeisdigit('5').value(), 0); EXPECT_EQ(Invokeisdigit('A').value(), 0);
    EXPECT_NE(Invoke_o_isdigit('5').value(), 0); EXPECT_EQ(Invoke_o_isdigit('A').value(), 0);
    EXPECT_NE(Invoke_isdigit_l('5', loc.Get()).value(), 0); EXPECT_EQ(Invoke_isdigit_l('A', loc.Get()).value(), 0);
    EXPECT_NE(Invokeisgraph('!').value(), 0); EXPECT_EQ(Invokeisgraph(' ').value(), 0);
    EXPECT_NE(Invoke_o_isgraph('!').value(), 0); EXPECT_EQ(Invoke_o_isgraph(' ').value(), 0);
    EXPECT_NE(Invoke_isgraph_l('!', loc.Get()).value(), 0); EXPECT_EQ(Invoke_isgraph_l(' ', loc.Get()).value(), 0);
    EXPECT_NE(Invokeislower('z').value(), 0); EXPECT_EQ(Invokeislower('Z').value(), 0);
    EXPECT_NE(Invoke_o_islower('z').value(), 0); EXPECT_EQ(Invoke_o_islower('Z').value(), 0);
    EXPECT_NE(Invoke_islower_l('z', loc.Get()).value(), 0); EXPECT_EQ(Invoke_islower_l('Z', loc.Get()).value(), 0);
    EXPECT_NE(Invokeisprint(' ').value(), 0); EXPECT_EQ(Invokeisprint(0x07).value(), 0);
    EXPECT_NE(Invoke_o_isprint(' ').value(), 0); EXPECT_EQ(Invoke_o_isprint(0x07).value(), 0);
    EXPECT_NE(Invoke_isprint_l(' ', loc.Get()).value(), 0); EXPECT_EQ(Invoke_isprint_l(0x07, loc.Get()).value(), 0);
    EXPECT_NE(Invokeispunct('!').value(), 0); EXPECT_EQ(Invokeispunct('A').value(), 0);
    EXPECT_NE(Invoke_o_ispunct('!').value(), 0); EXPECT_EQ(Invoke_o_ispunct('A').value(), 0);
    EXPECT_NE(Invoke_ispunct_l('!', loc.Get()).value(), 0); EXPECT_EQ(Invoke_ispunct_l('A', loc.Get()).value(), 0);
    EXPECT_NE(Invokeisspace(' ').value(), 0); EXPECT_EQ(Invokeisspace('A').value(), 0);
    EXPECT_NE(Invoke_o_isspace(' ').value(), 0); EXPECT_EQ(Invoke_o_isspace('A').value(), 0);
    EXPECT_NE(Invoke_isspace_l(' ', loc.Get()).value(), 0); EXPECT_EQ(Invoke_isspace_l('A', loc.Get()).value(), 0);
    EXPECT_NE(Invokeisupper('Z').value(), 0); EXPECT_EQ(Invokeisupper('z').value(), 0);
    EXPECT_NE(Invoke_o_isupper('Z').value(), 0); EXPECT_EQ(Invoke_o_isupper('z').value(), 0);
    EXPECT_NE(Invoke_isupper_l('Z', loc.Get()).value(), 0); EXPECT_EQ(Invoke_isupper_l('z', loc.Get()).value(), 0);
    EXPECT_NE(Invokeisxdigit('F').value(), 0); EXPECT_EQ(Invokeisxdigit('G').value(), 0);
    EXPECT_NE(Invoke_o_isxdigit('F').value(), 0); EXPECT_EQ(Invoke_o_isxdigit('G').value(), 0);
    EXPECT_NE(Invoke_isxdigit_l('F', loc.Get()).value(), 0); EXPECT_EQ(Invoke_isxdigit_l('G', loc.Get()).value(), 0);
    EXPECT_NE(Invoke_isascii('A').value(), 0); EXPECT_EQ(Invoke_isascii(0x80).value(), 0);
    EXPECT_NE(Invoke_iscsym('_').value(), 0); EXPECT_EQ(Invoke_iscsym('!').value(), 0);
    EXPECT_NE(Invoke_iscsymf('_').value(), 0); EXPECT_EQ(Invoke_iscsymf('5').value(), 0);
    EXPECT_NE(Invokeiswalnum(static_cast<std::uint16_t>(L'A')).value(), 0); EXPECT_EQ(Invokeiswalnum(static_cast<std::uint16_t>(L'!')).value(), 0);
    EXPECT_NE(Invoke_o_iswalnum(static_cast<std::uint16_t>(L'A')).value(), 0); EXPECT_EQ(Invoke_o_iswalnum(static_cast<std::uint16_t>(L'!')).value(), 0);
    EXPECT_NE(Invoke_iswalnum_l(static_cast<std::uint16_t>(L'A'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_iswalnum_l(static_cast<std::uint16_t>(L'!'), loc.Get()).value(), 0);
    EXPECT_NE(Invokeiswalpha(static_cast<std::uint16_t>(L'A')).value(), 0); EXPECT_EQ(Invokeiswalpha(static_cast<std::uint16_t>(L'5')).value(), 0);
    EXPECT_NE(Invoke_o_iswalpha(static_cast<std::uint16_t>(L'A')).value(), 0); EXPECT_EQ(Invoke_o_iswalpha(static_cast<std::uint16_t>(L'5')).value(), 0);
    EXPECT_NE(Invoke_iswalpha_l(static_cast<std::uint16_t>(L'A'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_iswalpha_l(static_cast<std::uint16_t>(L'5'), loc.Get()).value(), 0);
    EXPECT_NE(Invokeiswascii(static_cast<std::uint16_t>(L'A')).value(), 0); EXPECT_EQ(Invokeiswascii(static_cast<std::uint16_t>(0x0100U)).value(), 0);
    EXPECT_NE(Invoke_o_iswascii(static_cast<std::uint16_t>(L'A')).value(), 0); EXPECT_EQ(Invoke_o_iswascii(static_cast<std::uint16_t>(0x0100U)).value(), 0);
    EXPECT_NE(Invokeiswblank(static_cast<std::uint16_t>(L'\t')).value(), 0); EXPECT_EQ(Invokeiswblank(static_cast<std::uint16_t>(L'A')).value(), 0);
    EXPECT_NE(Invoke_o_iswblank(static_cast<std::uint16_t>(L'\t')).value(), 0); EXPECT_EQ(Invoke_o_iswblank(static_cast<std::uint16_t>(L'A')).value(), 0);
    EXPECT_NE(Invoke_iswblank_l(static_cast<std::uint16_t>(L'\t'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_iswblank_l(static_cast<std::uint16_t>(L'A'), loc.Get()).value(), 0);
    EXPECT_NE(Invokeiswcntrl(static_cast<std::uint16_t>(0x0007U)).value(), 0); EXPECT_EQ(Invokeiswcntrl(static_cast<std::uint16_t>(L'A')).value(), 0);
    EXPECT_NE(Invoke_o_iswcntrl(static_cast<std::uint16_t>(0x0007U)).value(), 0); EXPECT_EQ(Invoke_o_iswcntrl(static_cast<std::uint16_t>(L'A')).value(), 0);
    EXPECT_NE(Invoke_iswcntrl_l(static_cast<std::uint16_t>(0x0007U), loc.Get()).value(), 0); EXPECT_EQ(Invoke_iswcntrl_l(static_cast<std::uint16_t>(L'A'), loc.Get()).value(), 0);
    EXPECT_NE(Invokeiswdigit(static_cast<std::uint16_t>(L'5')).value(), 0); EXPECT_EQ(Invokeiswdigit(static_cast<std::uint16_t>(L'A')).value(), 0);
    EXPECT_NE(Invoke_o_iswdigit(static_cast<std::uint16_t>(L'5')).value(), 0); EXPECT_EQ(Invoke_o_iswdigit(static_cast<std::uint16_t>(L'A')).value(), 0);
    EXPECT_NE(Invoke_iswdigit_l(static_cast<std::uint16_t>(L'5'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_iswdigit_l(static_cast<std::uint16_t>(L'A'), loc.Get()).value(), 0);
    EXPECT_NE(Invokeiswgraph(static_cast<std::uint16_t>(L'!')).value(), 0); EXPECT_EQ(Invokeiswgraph(static_cast<std::uint16_t>(L' ')).value(), 0);
    EXPECT_NE(Invoke_o_iswgraph(static_cast<std::uint16_t>(L'!')).value(), 0); EXPECT_EQ(Invoke_o_iswgraph(static_cast<std::uint16_t>(L' ')).value(), 0);
    EXPECT_NE(Invoke_iswgraph_l(static_cast<std::uint16_t>(L'!'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_iswgraph_l(static_cast<std::uint16_t>(L' '), loc.Get()).value(), 0);
    EXPECT_NE(Invokeiswlower(static_cast<std::uint16_t>(L'z')).value(), 0); EXPECT_EQ(Invokeiswlower(static_cast<std::uint16_t>(L'Z')).value(), 0);
    EXPECT_NE(Invoke_o_iswlower(static_cast<std::uint16_t>(L'z')).value(), 0); EXPECT_EQ(Invoke_o_iswlower(static_cast<std::uint16_t>(L'Z')).value(), 0);
    EXPECT_NE(Invoke_iswlower_l(static_cast<std::uint16_t>(L'z'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_iswlower_l(static_cast<std::uint16_t>(L'Z'), loc.Get()).value(), 0);
    EXPECT_NE(Invokeiswprint(static_cast<std::uint16_t>(L' ')).value(), 0); EXPECT_EQ(Invokeiswprint(static_cast<std::uint16_t>(0x0007U)).value(), 0);
    EXPECT_NE(Invoke_o_iswprint(static_cast<std::uint16_t>(L' ')).value(), 0); EXPECT_EQ(Invoke_o_iswprint(static_cast<std::uint16_t>(0x0007U)).value(), 0);
    EXPECT_NE(Invoke_iswprint_l(static_cast<std::uint16_t>(L' '), loc.Get()).value(), 0); EXPECT_EQ(Invoke_iswprint_l(static_cast<std::uint16_t>(0x0007U), loc.Get()).value(), 0);
    EXPECT_NE(Invokeiswpunct(static_cast<std::uint16_t>(L'!')).value(), 0); EXPECT_EQ(Invokeiswpunct(static_cast<std::uint16_t>(L'A')).value(), 0);
    EXPECT_NE(Invoke_o_iswpunct(static_cast<std::uint16_t>(L'!')).value(), 0); EXPECT_EQ(Invoke_o_iswpunct(static_cast<std::uint16_t>(L'A')).value(), 0);
    EXPECT_NE(Invoke_iswpunct_l(static_cast<std::uint16_t>(L'!'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_iswpunct_l(static_cast<std::uint16_t>(L'A'), loc.Get()).value(), 0);
    EXPECT_NE(Invokeiswspace(static_cast<std::uint16_t>(L' ')).value(), 0); EXPECT_EQ(Invokeiswspace(static_cast<std::uint16_t>(L'A')).value(), 0);
    EXPECT_NE(Invoke_o_iswspace(static_cast<std::uint16_t>(L' ')).value(), 0); EXPECT_EQ(Invoke_o_iswspace(static_cast<std::uint16_t>(L'A')).value(), 0);
    EXPECT_NE(Invoke_iswspace_l(static_cast<std::uint16_t>(L' '), loc.Get()).value(), 0); EXPECT_EQ(Invoke_iswspace_l(static_cast<std::uint16_t>(L'A'), loc.Get()).value(), 0);
    EXPECT_NE(Invokeiswupper(static_cast<std::uint16_t>(L'Z')).value(), 0); EXPECT_EQ(Invokeiswupper(static_cast<std::uint16_t>(L'z')).value(), 0);
    EXPECT_NE(Invoke_o_iswupper(static_cast<std::uint16_t>(L'Z')).value(), 0); EXPECT_EQ(Invoke_o_iswupper(static_cast<std::uint16_t>(L'z')).value(), 0);
    EXPECT_NE(Invoke_iswupper_l(static_cast<std::uint16_t>(L'Z'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_iswupper_l(static_cast<std::uint16_t>(L'z'), loc.Get()).value(), 0);
    EXPECT_NE(Invokeiswxdigit(static_cast<std::uint16_t>(L'F')).value(), 0); EXPECT_EQ(Invokeiswxdigit(static_cast<std::uint16_t>(L'G')).value(), 0);
    EXPECT_NE(Invoke_o_iswxdigit(static_cast<std::uint16_t>(L'F')).value(), 0); EXPECT_EQ(Invoke_o_iswxdigit(static_cast<std::uint16_t>(L'G')).value(), 0);
    EXPECT_NE(Invoke_iswxdigit_l(static_cast<std::uint16_t>(L'F'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_iswxdigit_l(static_cast<std::uint16_t>(L'G'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_iswcsym(static_cast<std::uint16_t>(L'_')).value(), 0); EXPECT_EQ(Invoke_iswcsym(static_cast<std::uint16_t>(L'!')).value(), 0);
    EXPECT_NE(Invoke_iswcsym_l(static_cast<std::uint16_t>(L'_'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_iswcsym_l(static_cast<std::uint16_t>(L'!'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_iswcsymf(static_cast<std::uint16_t>(L'_')).value(), 0); EXPECT_EQ(Invoke_iswcsymf(static_cast<std::uint16_t>(L'5')).value(), 0);
    EXPECT_NE(Invoke_iswcsymf_l(static_cast<std::uint16_t>(L'_'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_iswcsymf_l(static_cast<std::uint16_t>(L'5'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbbalnum(static_cast<std::uint32_t>('A')).value(), 0); EXPECT_EQ(Invoke_ismbbalnum(static_cast<std::uint32_t>('!')).value(), 0);
    EXPECT_NE(Invoke_o_ismbbalnum(static_cast<std::uint32_t>('A')).value(), 0); EXPECT_EQ(Invoke_o_ismbbalnum(static_cast<std::uint32_t>('!')).value(), 0);
    EXPECT_NE(Invoke_ismbbalnum_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbbalnum_l(static_cast<std::uint32_t>('!'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbbalnum_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbbalnum_l(static_cast<std::uint32_t>('!'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbbalpha(static_cast<std::uint32_t>('A')).value(), 0); EXPECT_EQ(Invoke_ismbbalpha(static_cast<std::uint32_t>('5')).value(), 0);
    EXPECT_NE(Invoke_o_ismbbalpha(static_cast<std::uint32_t>('A')).value(), 0); EXPECT_EQ(Invoke_o_ismbbalpha(static_cast<std::uint32_t>('5')).value(), 0);
    EXPECT_NE(Invoke_ismbbalpha_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbbalpha_l(static_cast<std::uint32_t>('5'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbbalpha_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbbalpha_l(static_cast<std::uint32_t>('5'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbbblank(static_cast<std::uint32_t>('\t')).value(), 0); EXPECT_EQ(Invoke_ismbbblank(static_cast<std::uint32_t>('A')).value(), 0);
    EXPECT_NE(Invoke_o_ismbbblank(static_cast<std::uint32_t>('\t')).value(), 0); EXPECT_EQ(Invoke_o_ismbbblank(static_cast<std::uint32_t>('A')).value(), 0);
    EXPECT_NE(Invoke_ismbbblank_l(static_cast<std::uint32_t>('\t'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbbblank_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbbblank_l(static_cast<std::uint32_t>('\t'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbbblank_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbbgraph(static_cast<std::uint32_t>('!')).value(), 0); EXPECT_EQ(Invoke_ismbbgraph(static_cast<std::uint32_t>(' ')).value(), 0);
    EXPECT_NE(Invoke_o_ismbbgraph(static_cast<std::uint32_t>('!')).value(), 0); EXPECT_EQ(Invoke_o_ismbbgraph(static_cast<std::uint32_t>(' ')).value(), 0);
    EXPECT_NE(Invoke_ismbbgraph_l(static_cast<std::uint32_t>('!'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbbgraph_l(static_cast<std::uint32_t>(' '), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbbgraph_l(static_cast<std::uint32_t>('!'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbbgraph_l(static_cast<std::uint32_t>(' '), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbbprint(static_cast<std::uint32_t>(' ')).value(), 0); EXPECT_EQ(Invoke_ismbbprint(static_cast<std::uint32_t>(0x07U)).value(), 0);
    EXPECT_NE(Invoke_o_ismbbprint(static_cast<std::uint32_t>(' ')).value(), 0); EXPECT_EQ(Invoke_o_ismbbprint(static_cast<std::uint32_t>(0x07U)).value(), 0);
    EXPECT_NE(Invoke_ismbbprint_l(static_cast<std::uint32_t>(' '), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbbprint_l(static_cast<std::uint32_t>(0x07U), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbbprint_l(static_cast<std::uint32_t>(' '), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbbprint_l(static_cast<std::uint32_t>(0x07U), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbbpunct(static_cast<std::uint32_t>('!')).value(), 0); EXPECT_EQ(Invoke_ismbbpunct(static_cast<std::uint32_t>('A')).value(), 0);
    EXPECT_NE(Invoke_o_ismbbpunct(static_cast<std::uint32_t>('!')).value(), 0); EXPECT_EQ(Invoke_o_ismbbpunct(static_cast<std::uint32_t>('A')).value(), 0);
    EXPECT_NE(Invoke_ismbbpunct_l(static_cast<std::uint32_t>('!'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbbpunct_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbbpunct_l(static_cast<std::uint32_t>('!'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbbpunct_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbcalnum(static_cast<std::uint32_t>('A')).value(), 0); EXPECT_EQ(Invoke_ismbcalnum(static_cast<std::uint32_t>('!')).value(), 0);
    EXPECT_NE(Invoke_o_ismbcalnum(static_cast<std::uint32_t>('A')).value(), 0); EXPECT_EQ(Invoke_o_ismbcalnum(static_cast<std::uint32_t>('!')).value(), 0);
    EXPECT_NE(Invoke_ismbcalnum_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbcalnum_l(static_cast<std::uint32_t>('!'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbcalnum_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbcalnum_l(static_cast<std::uint32_t>('!'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbcalpha(static_cast<std::uint32_t>('A')).value(), 0); EXPECT_EQ(Invoke_ismbcalpha(static_cast<std::uint32_t>('5')).value(), 0);
    EXPECT_NE(Invoke_o_ismbcalpha(static_cast<std::uint32_t>('A')).value(), 0); EXPECT_EQ(Invoke_o_ismbcalpha(static_cast<std::uint32_t>('5')).value(), 0);
    EXPECT_NE(Invoke_ismbcalpha_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbcalpha_l(static_cast<std::uint32_t>('5'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbcalpha_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbcalpha_l(static_cast<std::uint32_t>('5'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbcblank(static_cast<std::uint32_t>('\t')).value(), 0); EXPECT_EQ(Invoke_ismbcblank(static_cast<std::uint32_t>('A')).value(), 0);
    EXPECT_NE(Invoke_o_ismbcblank(static_cast<std::uint32_t>('\t')).value(), 0); EXPECT_EQ(Invoke_o_ismbcblank(static_cast<std::uint32_t>('A')).value(), 0);
    EXPECT_NE(Invoke_ismbcblank_l(static_cast<std::uint32_t>('\t'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbcblank_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbcblank_l(static_cast<std::uint32_t>('\t'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbcblank_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbcdigit(static_cast<std::uint32_t>('5')).value(), 0); EXPECT_EQ(Invoke_ismbcdigit(static_cast<std::uint32_t>('A')).value(), 0);
    EXPECT_NE(Invoke_o_ismbcdigit(static_cast<std::uint32_t>('5')).value(), 0); EXPECT_EQ(Invoke_o_ismbcdigit(static_cast<std::uint32_t>('A')).value(), 0);
    EXPECT_NE(Invoke_ismbcdigit_l(static_cast<std::uint32_t>('5'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbcdigit_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbcdigit_l(static_cast<std::uint32_t>('5'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbcdigit_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbcgraph(static_cast<std::uint32_t>('!')).value(), 0); EXPECT_EQ(Invoke_ismbcgraph(static_cast<std::uint32_t>(' ')).value(), 0);
    EXPECT_NE(Invoke_o_ismbcgraph(static_cast<std::uint32_t>('!')).value(), 0); EXPECT_EQ(Invoke_o_ismbcgraph(static_cast<std::uint32_t>(' ')).value(), 0);
    EXPECT_NE(Invoke_ismbcgraph_l(static_cast<std::uint32_t>('!'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbcgraph_l(static_cast<std::uint32_t>(' '), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbcgraph_l(static_cast<std::uint32_t>('!'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbcgraph_l(static_cast<std::uint32_t>(' '), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbclower(static_cast<std::uint32_t>('z')).value(), 0); EXPECT_EQ(Invoke_ismbclower(static_cast<std::uint32_t>('Z')).value(), 0);
    EXPECT_NE(Invoke_o_ismbclower(static_cast<std::uint32_t>('z')).value(), 0); EXPECT_EQ(Invoke_o_ismbclower(static_cast<std::uint32_t>('Z')).value(), 0);
    EXPECT_NE(Invoke_ismbclower_l(static_cast<std::uint32_t>('z'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbclower_l(static_cast<std::uint32_t>('Z'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbclower_l(static_cast<std::uint32_t>('z'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbclower_l(static_cast<std::uint32_t>('Z'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbcprint(static_cast<std::uint32_t>(' ')).value(), 0); EXPECT_EQ(Invoke_ismbcprint(static_cast<std::uint32_t>(0x07U)).value(), 0);
    EXPECT_NE(Invoke_o_ismbcprint(static_cast<std::uint32_t>(' ')).value(), 0); EXPECT_EQ(Invoke_o_ismbcprint(static_cast<std::uint32_t>(0x07U)).value(), 0);
    EXPECT_NE(Invoke_ismbcprint_l(static_cast<std::uint32_t>(' '), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbcprint_l(static_cast<std::uint32_t>(0x07U), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbcprint_l(static_cast<std::uint32_t>(' '), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbcprint_l(static_cast<std::uint32_t>(0x07U), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbcpunct(static_cast<std::uint32_t>('!')).value(), 0); EXPECT_EQ(Invoke_ismbcpunct(static_cast<std::uint32_t>('A')).value(), 0);
    EXPECT_NE(Invoke_o_ismbcpunct(static_cast<std::uint32_t>('!')).value(), 0); EXPECT_EQ(Invoke_o_ismbcpunct(static_cast<std::uint32_t>('A')).value(), 0);
    EXPECT_NE(Invoke_ismbcpunct_l(static_cast<std::uint32_t>('!'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbcpunct_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbcpunct_l(static_cast<std::uint32_t>('!'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbcpunct_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbcspace(static_cast<std::uint32_t>(' ')).value(), 0); EXPECT_EQ(Invoke_ismbcspace(static_cast<std::uint32_t>('A')).value(), 0);
    EXPECT_NE(Invoke_o_ismbcspace(static_cast<std::uint32_t>(' ')).value(), 0); EXPECT_EQ(Invoke_o_ismbcspace(static_cast<std::uint32_t>('A')).value(), 0);
    EXPECT_NE(Invoke_ismbcspace_l(static_cast<std::uint32_t>(' '), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbcspace_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbcspace_l(static_cast<std::uint32_t>(' '), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbcspace_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_ismbcupper(static_cast<std::uint32_t>('Z')).value(), 0); EXPECT_EQ(Invoke_ismbcupper(static_cast<std::uint32_t>('z')).value(), 0);
    EXPECT_NE(Invoke_o_ismbcupper(static_cast<std::uint32_t>('Z')).value(), 0); EXPECT_EQ(Invoke_o_ismbcupper(static_cast<std::uint32_t>('z')).value(), 0);
    EXPECT_NE(Invoke_ismbcupper_l(static_cast<std::uint32_t>('Z'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_ismbcupper_l(static_cast<std::uint32_t>('z'), loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_ismbcupper_l(static_cast<std::uint32_t>('Z'), loc.Get()).value(), 0); EXPECT_EQ(Invoke_o_ismbcupper_l(static_cast<std::uint32_t>('z'), loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_ismbbkalnum('A').value(), 0);
    EXPECT_EQ(Invoke_o_ismbbkalnum('A').value(), 0);
    EXPECT_EQ(Invoke_ismbbkalnum_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_ismbbkalnum_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_ismbbkana('A').value(), 0);
    EXPECT_EQ(Invoke_o_ismbbkana('A').value(), 0);
    EXPECT_EQ(Invoke_ismbbkana_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_ismbbkana_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_ismbbkprint('A').value(), 0);
    EXPECT_EQ(Invoke_o_ismbbkprint('A').value(), 0);
    EXPECT_EQ(Invoke_ismbbkprint_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_ismbbkprint_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_ismbbkpunct('A').value(), 0);
    EXPECT_EQ(Invoke_o_ismbbkpunct('A').value(), 0);
    EXPECT_EQ(Invoke_ismbbkpunct_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_ismbbkpunct_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_ismbblead('A').value(), 0);
    EXPECT_EQ(Invoke_o_ismbblead('A').value(), 0);
    EXPECT_EQ(Invoke_ismbblead_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_ismbblead_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_ismbbtrail('A').value(), 0);
    EXPECT_EQ(Invoke_o_ismbbtrail('A').value(), 0);
    EXPECT_EQ(Invoke_ismbbtrail_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_ismbbtrail_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_ismbchira('A').value(), 0);
    EXPECT_EQ(Invoke_o_ismbchira('A').value(), 0);
    EXPECT_EQ(Invoke_ismbchira_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_ismbchira_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_ismbckata('A').value(), 0);
    EXPECT_EQ(Invoke_o_ismbckata('A').value(), 0);
    EXPECT_EQ(Invoke_ismbckata_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_ismbckata_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_ismbcl0('A').value(), 0);
    EXPECT_EQ(Invoke_o_ismbcl0('A').value(), 0);
    EXPECT_EQ(Invoke_ismbcl0_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_ismbcl0_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_ismbcl1('A').value(), 0);
    EXPECT_EQ(Invoke_o_ismbcl1('A').value(), 0);
    EXPECT_EQ(Invoke_ismbcl1_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_ismbcl1_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_ismbcl2('A').value(), 0);
    EXPECT_EQ(Invoke_o_ismbcl2('A').value(), 0);
    EXPECT_EQ(Invoke_ismbcl2_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_ismbcl2_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_ismbclegal('A').value(), 0);
    EXPECT_EQ(Invoke_o_ismbclegal('A').value(), 0);
    EXPECT_EQ(Invoke_ismbclegal_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_ismbclegal_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_ismbcsymbol('A').value(), 0);
    EXPECT_EQ(Invoke_o_ismbcsymbol('A').value(), 0);
    EXPECT_EQ(Invoke_ismbcsymbol_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_ismbcsymbol_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoketolower('Q').value(), 'q');
    EXPECT_EQ(Invoke_o_tolower_Ord1700('Q').value(), 'q');
    EXPECT_EQ(Invoke_tolower_l('Q', loc.Get()).value(), 'q');
    EXPECT_EQ(Invoke_o_tolower_l('Q', loc.Get()).value(), 'q');
    EXPECT_EQ(Invoke_tolower('Q').value(), 'q');
    EXPECT_EQ(Invoke_o_tolower('Q').value(), 'q');
    EXPECT_EQ(Invoke_tolower_l('Q', loc.Get()).value(), 'q');
    EXPECT_EQ(Invoke_o_tolower_l('Q', loc.Get()).value(), 'q');
    EXPECT_EQ(Invoketoupper('q').value(), 'Q');
    EXPECT_EQ(Invoke_o_toupper_Ord1701('q').value(), 'Q');
    EXPECT_EQ(Invoke_toupper_l('q', loc.Get()).value(), 'Q');
    EXPECT_EQ(Invoke_o_toupper_l('q', loc.Get()).value(), 'Q');
    EXPECT_EQ(Invoke_toupper('q').value(), 'Q');
    EXPECT_EQ(Invoke_o_toupper('q').value(), 'Q');
    EXPECT_EQ(Invoke_toupper_l('q', loc.Get()).value(), 'Q');
    EXPECT_EQ(Invoke_o_toupper_l('q', loc.Get()).value(), 'Q');
    EXPECT_EQ(Invoke_toascii(0xC1).value(), 'A');
    EXPECT_EQ(Invoketowlower(static_cast<std::uint16_t>(L'Q')).value(), static_cast<std::uint16_t>(L'q'));
    EXPECT_EQ(Invoke_o_towlower(static_cast<std::uint16_t>(L'Q')).value(), static_cast<std::uint16_t>(L'q'));
    EXPECT_EQ(Invoke_towlower_l(static_cast<std::uint16_t>(L'Q'), loc.Get()).value(), static_cast<std::uint16_t>(L'q'));
    EXPECT_EQ(Invoke_o_towlower_l(static_cast<std::uint16_t>(L'Q'), loc.Get()).value(), static_cast<std::uint16_t>(L'q'));
    EXPECT_EQ(Invoketowupper(static_cast<std::uint16_t>(L'q')).value(), static_cast<std::uint16_t>(L'Q'));
    EXPECT_EQ(Invoke_o_towupper(static_cast<std::uint16_t>(L'q')).value(), static_cast<std::uint16_t>(L'Q'));
    EXPECT_EQ(Invoke_towupper_l(static_cast<std::uint16_t>(L'q'), loc.Get()).value(), static_cast<std::uint16_t>(L'Q'));
    EXPECT_EQ(Invoke_o_towupper_l(static_cast<std::uint16_t>(L'q'), loc.Get()).value(), static_cast<std::uint16_t>(L'Q'));
    EXPECT_EQ(Invokeisleadbyte('A').value(), 0);
    EXPECT_EQ(Invoke_o_isleadbyte('A').value(), 0);
    EXPECT_EQ(Invoke_isleadbyte_l('A', loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_isleadbyte_l('A', loc.Get()).value(), 0);
    EXPECT_NE(Invoke_isctype('7', 4).value(), 0); EXPECT_EQ(Invoke_isctype('A', 4).value(), 0);
    EXPECT_NE(Invoke_o_isctype('7', 4).value(), 0);
    EXPECT_NE(Invoke_isctype_l('7', 4, loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_isctype_l('7', 4, loc.Get()).value(), 0);
    EXPECT_NE(Invokeiswctype(static_cast<std::uint16_t>(L'7'), 4U).value(), 0);
    EXPECT_NE(Invoke_o_iswctype(static_cast<std::uint16_t>(L'7'), 4U).value(), 0);
    EXPECT_NE(Invoke_iswctype_l(static_cast<std::uint16_t>(L'7'), 4U, loc.Get()).value(), 0);
    EXPECT_NE(Invoke_o_iswctype_l(static_cast<std::uint16_t>(L'7'), 4U, loc.Get()).value(), 0);
    { const auto tr = Invokewctrans("tolower").value(); EXPECT_EQ(Invoketowctrans(static_cast<std::uint16_t>(L'M'), tr).value(), static_cast<std::uint16_t>(L'm')); }
    EXPECT_NE(Invokewctype("digit").value(), 0U);
    EXPECT_EQ(Invoke_mbctolower(static_cast<std::uint32_t>('G')).value(), static_cast<std::uint32_t>('g'));
    EXPECT_EQ(Invoke_o_mbctolower(static_cast<std::uint32_t>('G')).value(), static_cast<std::uint32_t>('g'));
    EXPECT_EQ(Invoke_mbctolower_l(static_cast<std::uint32_t>('G'), loc.Get()).value(), static_cast<std::uint32_t>('g'));
    EXPECT_EQ(Invoke_o_mbctolower_l(static_cast<std::uint32_t>('G'), loc.Get()).value(), static_cast<std::uint32_t>('g'));
    EXPECT_EQ(Invoke_mbctoupper(static_cast<std::uint32_t>('g')).value(), static_cast<std::uint32_t>('G'));
    EXPECT_EQ(Invoke_o_mbctoupper(static_cast<std::uint32_t>('g')).value(), static_cast<std::uint32_t>('G'));
    EXPECT_EQ(Invoke_mbctoupper_l(static_cast<std::uint32_t>('g'), loc.Get()).value(), static_cast<std::uint32_t>('G'));
    EXPECT_EQ(Invoke_o_mbctoupper_l(static_cast<std::uint32_t>('g'), loc.Get()).value(), static_cast<std::uint32_t>('G'));
    EXPECT_EQ(Invoke_mbbtombc(static_cast<std::uint32_t>('A')).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_o_mbbtombc(static_cast<std::uint32_t>('A')).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_mbbtombc_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_o_mbbtombc_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_mbctombb(static_cast<std::uint32_t>('A')).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_o_mbctombb(static_cast<std::uint32_t>('A')).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_mbctombb_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_o_mbctombb_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_mbcjistojms(static_cast<std::uint32_t>('A')).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_o_mbcjistojms(static_cast<std::uint32_t>('A')).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_mbcjistojms_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_o_mbcjistojms_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_mbcjmstojis(static_cast<std::uint32_t>('A')).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_o_mbcjmstojis(static_cast<std::uint32_t>('A')).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_mbcjmstojis_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_o_mbcjmstojis_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_mbctohira(static_cast<std::uint32_t>('A')).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_o_mbctohira(static_cast<std::uint32_t>('A')).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_mbctohira_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_o_mbctohira_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_mbctokata(static_cast<std::uint32_t>('A')).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_o_mbctokata(static_cast<std::uint32_t>('A')).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_mbctokata_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_o_mbctokata_l(static_cast<std::uint32_t>('A'), loc.Get()).value(), static_cast<std::uint32_t>('A'));
    EXPECT_EQ(Invoke_mbbtype(static_cast<std::uint8_t>('A'), 0).value(), 0);
    EXPECT_EQ(Invoke_o_mbbtype(static_cast<std::uint8_t>('A'), 0).value(), 0);
    EXPECT_EQ(Invoke_mbbtype_l(static_cast<std::uint8_t>('A'), 0, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_mbbtype_l(static_cast<std::uint8_t>('A'), 0, loc.Get()).value(), 0);
    { const std::uint8_t s[] = { 'A', 0 }; EXPECT_EQ(Invoke_mbclen(s).value(), 1U); }
    { const std::uint8_t s[] = { 'A', 0 }; EXPECT_EQ(Invoke_o_mbclen(s).value(), 1U); }
    { const std::uint8_t s[] = { 'A', 0 }; EXPECT_EQ(Invoke_mbclen_l(s, loc.Get()).value(), 1U); }
    { const std::uint8_t s[] = { 'A', 0 }; EXPECT_EQ(Invoke_o_mbclen_l(s, loc.Get()).value(), 1U); }
    { const std::uint8_t s[] = { 'Z', 0 }; std::uint8_t d[4]{}; static_cast<void>(Invoke_mbccpy(d, s)); EXPECT_EQ(d[0], 'Z'); }
    { const std::uint8_t s[] = { 'Y', 0 }; std::uint8_t d[4]{}; static_cast<void>(Invoke_o_mbccpy(d, s)); EXPECT_EQ(d[0], 'Y'); }
    { const std::uint8_t s[] = { 'Z', 0 }; std::uint8_t d[4]{}; static_cast<void>(Invoke_mbccpy_l(d, s, loc.Get())); EXPECT_EQ(d[0], 'Z'); }
    { const std::uint8_t s[] = { 'Y', 0 }; std::uint8_t d[4]{}; static_cast<void>(Invoke_o_mbccpy_l(d, s, loc.Get())); EXPECT_EQ(d[0], 'Y'); }
    { const std::uint8_t s[] = { 'K', 0 }; std::uint8_t d[4]{}; std::int32_t copied = 0; EXPECT_EQ(Invoke_mbccpy_s(d, 4U, &copied, s).value(), 0); EXPECT_EQ(copied, 1); EXPECT_EQ(d[0], 'K'); }
    { const std::uint8_t s[] = { 'K', 0 }; std::uint8_t d[4]{}; std::int32_t copied = 0; EXPECT_EQ(Invoke_o_mbccpy_s(d, 4U, &copied, s).value(), 0); EXPECT_EQ(d[0], 'K'); }
    { const std::uint8_t s[] = { 'K', 0 }; std::uint8_t d[4]{}; std::int32_t copied = 0; EXPECT_EQ(Invoke_mbccpy_s_l(d, 4U, &copied, s, loc.Get()).value(), 0); EXPECT_EQ(d[0], 'K'); }
    { const std::uint8_t s[] = { 'K', 0 }; std::uint8_t d[4]{}; std::int32_t copied = 0; EXPECT_EQ(Invoke_o_mbccpy_s_l(d, 4U, &copied, s, loc.Get()).value(), 0); EXPECT_EQ(d[0], 'K'); }
}
