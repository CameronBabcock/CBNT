// Generated from reviewed numerical examples by generate_math_contracts.py.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>
#include <gtest/gtest.h>
#include "Layers/UcrtBaseExports.h"

#include <bit>
#include <cerrno>
#include <cfenv>
#include <cmath>
#include <cstdint>
#include <float.h>
#include <limits>
#include <numbers>
#include <type_traits>

namespace
{
namespace Api = CbNt::Layers::UcrtBase;

class FloatingState final
{
public:
    FloatingState()
    {
        const int status = std::feholdexcept(&saved_);
        valid_ = status == 0;
        EXPECT_EQ(status, 0);
        EXPECT_EQ(std::fesetround(FE_TONEAREST), 0);
    }
    ~FloatingState() noexcept
    {
        if (valid_) EXPECT_EQ(std::fesetenv(&saved_), 0);
        errno = originalError_;
    }
    FloatingState(const FloatingState&) = delete;
    FloatingState& operator=(const FloatingState&) = delete;

private:
    int originalError_{ errno };
    std::fenv_t saved_{};
    bool valid_{ false };
};

class SavedError final
{
public:
    SavedError() = default;
    SavedError(const SavedError&) = delete;
    SavedError& operator=(const SavedError&) = delete;
    ~SavedError() noexcept { if (location_) *location_ = value_; }
    void Capture(int* location) noexcept { location_ = location; value_ = *location_; }
    void Clear() const noexcept { *location_ = 0; }
    int Read() const noexcept { return *location_; }

private:
    int* location_{ nullptr };
    int value_{ 0 };
};

template<class Real>
void CheckZero(Real value, bool negative)
{
    EXPECT_EQ(value, Real{ 0 });
    EXPECT_EQ(std::signbit(value), negative);
}

// Only for the independently evaluated positive transcendental values.
// A distance of one is the adjacent representable float in this precision.
template<class Real>
void CheckTranscendental(Real value, Real nearest)
{
    ASSERT_GT(value, Real{ 0 });
    ASSERT_TRUE(std::isfinite(value));
    using Bits = std::conditional_t<sizeof(Real) == 4, std::uint32_t, std::uint64_t>;
    const auto actual = std::bit_cast<Bits>(value);
    const auto reference = std::bit_cast<Bits>(nearest);
    EXPECT_LE(actual > reference ? actual - reference : reference - actual, 1U);
}


TEST(Func_Arguments_UcrtMath, ClassificationAndIntegerResults)
{
    FloatingState floatingState;
    {
        SCOPED_TRACE("ucrtbase!_dclass");
        EXPECT_EQ(Api::Invoke_dclass(0.0).value(), FP_ZERO);
        EXPECT_EQ(Api::Invoke_dclass(-3.0).value(), FP_NORMAL);
        EXPECT_EQ(Api::Invoke_dclass(std::numeric_limits<double>::infinity()).value(), FP_INFINITE);
        EXPECT_EQ(Api::Invoke_dclass(std::numeric_limits<double>::quiet_NaN()).value(), FP_NAN);
    }
    {
        SCOPED_TRACE("ucrtbase!_o__dclass");
        EXPECT_EQ(Api::Invoke_o_dclass(0.0).value(), FP_ZERO);
        EXPECT_EQ(Api::Invoke_o_dclass(-3.0).value(), FP_NORMAL);
        EXPECT_EQ(Api::Invoke_o_dclass(std::numeric_limits<double>::infinity()).value(), FP_INFINITE);
        EXPECT_EQ(Api::Invoke_o_dclass(std::numeric_limits<double>::quiet_NaN()).value(), FP_NAN);
    }
    {
        SCOPED_TRACE("ucrtbase!_dpcomp");
        EXPECT_EQ(Api::Invoke_dpcomp(-1.0, 1.0).value(), 1);
        EXPECT_EQ(Api::Invoke_dpcomp(1.0, 1.0).value(), 2);
        EXPECT_EQ(Api::Invoke_dpcomp(2.0, 1.0).value(), 4);
        EXPECT_EQ(Api::Invoke_dpcomp(std::numeric_limits<double>::quiet_NaN(), 1.0).value(), 0);
    }
    {
        SCOPED_TRACE("ucrtbase!_o__dpcomp");
        EXPECT_EQ(Api::Invoke_o_dpcomp(-1.0, 1.0).value(), 1);
        EXPECT_EQ(Api::Invoke_o_dpcomp(1.0, 1.0).value(), 2);
        EXPECT_EQ(Api::Invoke_o_dpcomp(2.0, 1.0).value(), 4);
        EXPECT_EQ(Api::Invoke_o_dpcomp(std::numeric_limits<double>::quiet_NaN(), 1.0).value(), 0);
    }
    {
        SCOPED_TRACE("ucrtbase!_dsign");
        EXPECT_EQ(Api::Invoke_dsign(0.0).value(), 0);
        EXPECT_EQ(Api::Invoke_dsign(-0.0).value(), 1);
        EXPECT_EQ(Api::Invoke_dsign(-1.0).value(), 1);
        EXPECT_EQ(Api::Invoke_dsign(std::numeric_limits<double>::infinity()).value(), 0);
    }
    {
        SCOPED_TRACE("ucrtbase!_o__dsign");
        EXPECT_EQ(Api::Invoke_o_dsign(0.0).value(), 0);
        EXPECT_EQ(Api::Invoke_o_dsign(-0.0).value(), 1);
        EXPECT_EQ(Api::Invoke_o_dsign(-1.0).value(), 1);
        EXPECT_EQ(Api::Invoke_o_dsign(std::numeric_limits<double>::infinity()).value(), 0);
    }
    {
        SCOPED_TRACE("ucrtbase!_fdclass");
        EXPECT_EQ(Api::Invoke_fdclass(0.0F).value(), FP_ZERO);
        EXPECT_EQ(Api::Invoke_fdclass(-3.0F).value(), FP_NORMAL);
        EXPECT_EQ(Api::Invoke_fdclass(std::numeric_limits<float>::infinity()).value(), FP_INFINITE);
        EXPECT_EQ(Api::Invoke_fdclass(std::numeric_limits<float>::quiet_NaN()).value(), FP_NAN);
    }
    {
        SCOPED_TRACE("ucrtbase!_o__fdclass");
        EXPECT_EQ(Api::Invoke_o_fdclass(0.0F).value(), FP_ZERO);
        EXPECT_EQ(Api::Invoke_o_fdclass(-3.0F).value(), FP_NORMAL);
        EXPECT_EQ(Api::Invoke_o_fdclass(std::numeric_limits<float>::infinity()).value(), FP_INFINITE);
        EXPECT_EQ(Api::Invoke_o_fdclass(std::numeric_limits<float>::quiet_NaN()).value(), FP_NAN);
    }
    {
        SCOPED_TRACE("ucrtbase!_fdpcomp");
        EXPECT_EQ(Api::Invoke_fdpcomp(-1.0F, 1.0F).value(), 1);
        EXPECT_EQ(Api::Invoke_fdpcomp(1.0F, 1.0F).value(), 2);
        EXPECT_EQ(Api::Invoke_fdpcomp(2.0F, 1.0F).value(), 4);
        EXPECT_EQ(Api::Invoke_fdpcomp(std::numeric_limits<float>::quiet_NaN(), 1.0F).value(), 0);
    }
    {
        SCOPED_TRACE("ucrtbase!_o__fdpcomp");
        EXPECT_EQ(Api::Invoke_o_fdpcomp(-1.0F, 1.0F).value(), 1);
        EXPECT_EQ(Api::Invoke_o_fdpcomp(1.0F, 1.0F).value(), 2);
        EXPECT_EQ(Api::Invoke_o_fdpcomp(2.0F, 1.0F).value(), 4);
        EXPECT_EQ(Api::Invoke_o_fdpcomp(std::numeric_limits<float>::quiet_NaN(), 1.0F).value(), 0);
    }
    {
        SCOPED_TRACE("ucrtbase!_fdsign");
        EXPECT_EQ(Api::Invoke_fdsign(0.0F).value(), 0);
        EXPECT_EQ(Api::Invoke_fdsign(-0.0F).value(), 1);
        EXPECT_EQ(Api::Invoke_fdsign(-1.0F).value(), 1);
        EXPECT_EQ(Api::Invoke_fdsign(std::numeric_limits<float>::infinity()).value(), 0);
    }
    {
        SCOPED_TRACE("ucrtbase!_o__fdsign");
        EXPECT_EQ(Api::Invoke_o_fdsign(0.0F).value(), 0);
        EXPECT_EQ(Api::Invoke_o_fdsign(-0.0F).value(), 1);
        EXPECT_EQ(Api::Invoke_o_fdsign(-1.0F).value(), 1);
        EXPECT_EQ(Api::Invoke_o_fdsign(std::numeric_limits<float>::infinity()).value(), 0);
    }
    {
        SCOPED_TRACE("ucrtbase!_finite");
        EXPECT_EQ(Api::Invoke_finite(0.0).value(), 1);
        EXPECT_EQ(Api::Invoke_finite(-2.0).value(), 1);
        EXPECT_EQ(Api::Invoke_finite(std::numeric_limits<double>::infinity()).value(), 0);
        EXPECT_EQ(Api::Invoke_finite(std::numeric_limits<double>::quiet_NaN()).value(), 0);
    }
    {
        SCOPED_TRACE("ucrtbase!_finitef");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_finitef();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_finitef(0.0F).value(), 1);
        EXPECT_EQ(Api::Invoke_finitef(-2.0F).value(), 1);
        EXPECT_EQ(Api::Invoke_finitef(std::numeric_limits<float>::infinity()).value(), 0);
        EXPECT_EQ(Api::Invoke_finitef(std::numeric_limits<float>::quiet_NaN()).value(), 0);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_fpclass");
        EXPECT_EQ(Api::Invoke_fpclass(0.0).value(), _FPCLASS_PZ);
        EXPECT_EQ(Api::Invoke_fpclass(-0.0).value(), _FPCLASS_NZ);
        EXPECT_EQ(Api::Invoke_fpclass(-3.0).value(), _FPCLASS_NN);
        EXPECT_EQ(Api::Invoke_fpclass(std::numeric_limits<double>::infinity()).value(), _FPCLASS_PINF);
        EXPECT_EQ(Api::Invoke_fpclass(std::numeric_limits<double>::quiet_NaN()).value(), _FPCLASS_QNAN);
    }
    {
        SCOPED_TRACE("ucrtbase!_o__fpclass");
        EXPECT_EQ(Api::Invoke_o_fpclass(0.0).value(), _FPCLASS_PZ);
        EXPECT_EQ(Api::Invoke_o_fpclass(-0.0).value(), _FPCLASS_NZ);
        EXPECT_EQ(Api::Invoke_o_fpclass(-3.0).value(), _FPCLASS_NN);
        EXPECT_EQ(Api::Invoke_o_fpclass(std::numeric_limits<double>::infinity()).value(), _FPCLASS_PINF);
        EXPECT_EQ(Api::Invoke_o_fpclass(std::numeric_limits<double>::quiet_NaN()).value(), _FPCLASS_QNAN);
    }
    {
        SCOPED_TRACE("ucrtbase!_fpclassf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_fpclassf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_fpclassf(0.0F).value(), _FPCLASS_PZ);
        EXPECT_EQ(Api::Invoke_fpclassf(-0.0F).value(), _FPCLASS_NZ);
        EXPECT_EQ(Api::Invoke_fpclassf(-3.0F).value(), _FPCLASS_NN);
        EXPECT_EQ(Api::Invoke_fpclassf(std::numeric_limits<float>::infinity()).value(), _FPCLASS_PINF);
        EXPECT_EQ(Api::Invoke_fpclassf(std::numeric_limits<float>::quiet_NaN()).value(), _FPCLASS_QNAN);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o__fpclassf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_fpclassf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_o_fpclassf(0.0F).value(), _FPCLASS_PZ);
        EXPECT_EQ(Api::Invoke_o_fpclassf(-0.0F).value(), _FPCLASS_NZ);
        EXPECT_EQ(Api::Invoke_o_fpclassf(-3.0F).value(), _FPCLASS_NN);
        EXPECT_EQ(Api::Invoke_o_fpclassf(std::numeric_limits<float>::infinity()).value(), _FPCLASS_PINF);
        EXPECT_EQ(Api::Invoke_o_fpclassf(std::numeric_limits<float>::quiet_NaN()).value(), _FPCLASS_QNAN);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_isnan");
        EXPECT_EQ(Api::Invoke_isnan(0.0).value(), 0);
        EXPECT_EQ(Api::Invoke_isnan(std::numeric_limits<double>::infinity()).value(), 0);
        EXPECT_EQ(Api::Invoke_isnan(std::numeric_limits<double>::quiet_NaN()).value(), 1);
    }
    {
        SCOPED_TRACE("ucrtbase!_isnanf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_isnanf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_isnanf(0.0F).value(), 0);
        EXPECT_EQ(Api::Invoke_isnanf(std::numeric_limits<float>::infinity()).value(), 0);
        EXPECT_EQ(Api::Invoke_isnanf(std::numeric_limits<float>::quiet_NaN()).value(), 1);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_ldclass");
        EXPECT_EQ(Api::Invoke_ldclass(0.0).value(), FP_ZERO);
        EXPECT_EQ(Api::Invoke_ldclass(-3.0).value(), FP_NORMAL);
        EXPECT_EQ(Api::Invoke_ldclass(std::numeric_limits<double>::infinity()).value(), FP_INFINITE);
        EXPECT_EQ(Api::Invoke_ldclass(std::numeric_limits<double>::quiet_NaN()).value(), FP_NAN);
    }
    {
        SCOPED_TRACE("ucrtbase!_o__ldclass");
        EXPECT_EQ(Api::Invoke_o_ldclass(0.0).value(), FP_ZERO);
        EXPECT_EQ(Api::Invoke_o_ldclass(-3.0).value(), FP_NORMAL);
        EXPECT_EQ(Api::Invoke_o_ldclass(std::numeric_limits<double>::infinity()).value(), FP_INFINITE);
        EXPECT_EQ(Api::Invoke_o_ldclass(std::numeric_limits<double>::quiet_NaN()).value(), FP_NAN);
    }
    {
        SCOPED_TRACE("ucrtbase!_ldpcomp");
        EXPECT_EQ(Api::Invoke_ldpcomp(-1.0, 1.0).value(), 1);
        EXPECT_EQ(Api::Invoke_ldpcomp(1.0, 1.0).value(), 2);
        EXPECT_EQ(Api::Invoke_ldpcomp(2.0, 1.0).value(), 4);
        EXPECT_EQ(Api::Invoke_ldpcomp(std::numeric_limits<double>::quiet_NaN(), 1.0).value(), 0);
    }
    {
        SCOPED_TRACE("ucrtbase!_o__ldpcomp");
        EXPECT_EQ(Api::Invoke_o_ldpcomp(-1.0, 1.0).value(), 1);
        EXPECT_EQ(Api::Invoke_o_ldpcomp(1.0, 1.0).value(), 2);
        EXPECT_EQ(Api::Invoke_o_ldpcomp(2.0, 1.0).value(), 4);
        EXPECT_EQ(Api::Invoke_o_ldpcomp(std::numeric_limits<double>::quiet_NaN(), 1.0).value(), 0);
    }
    {
        SCOPED_TRACE("ucrtbase!_ldsign");
        EXPECT_EQ(Api::Invoke_ldsign(0.0).value(), 0);
        EXPECT_EQ(Api::Invoke_ldsign(-0.0).value(), 1);
        EXPECT_EQ(Api::Invoke_ldsign(-1.0).value(), 1);
        EXPECT_EQ(Api::Invoke_ldsign(std::numeric_limits<double>::infinity()).value(), 0);
    }
    {
        SCOPED_TRACE("ucrtbase!_o__ldsign");
        EXPECT_EQ(Api::Invoke_o_ldsign(0.0).value(), 0);
        EXPECT_EQ(Api::Invoke_o_ldsign(-0.0).value(), 1);
        EXPECT_EQ(Api::Invoke_o_ldsign(-1.0).value(), 1);
        EXPECT_EQ(Api::Invoke_o_ldsign(std::numeric_limits<double>::infinity()).value(), 0);
    }
    {
        SCOPED_TRACE("ucrtbase!ilogb");
        EXPECT_EQ(Api::Invokeilogb(8.0).value(), 3);
        EXPECT_EQ(Api::Invokeilogb(-0.25).value(), -2);
        EXPECT_EQ(Api::Invokeilogb(1.5).value(), 0);
        EXPECT_EQ(Api::Invokeilogb(0.0).value(), FP_ILOGB0);
    }
    {
        SCOPED_TRACE("ucrtbase!ilogbf");
        EXPECT_EQ(Api::Invokeilogbf(8.0F).value(), 3);
        EXPECT_EQ(Api::Invokeilogbf(-0.25F).value(), -2);
        EXPECT_EQ(Api::Invokeilogbf(1.5F).value(), 0);
        EXPECT_EQ(Api::Invokeilogbf(0.0F).value(), FP_ILOGB0);
    }
    {
        SCOPED_TRACE("ucrtbase!ilogbl");
        EXPECT_EQ(Api::Invokeilogbl(8.0).value(), 3);
        EXPECT_EQ(Api::Invokeilogbl(-0.25).value(), -2);
        EXPECT_EQ(Api::Invokeilogbl(1.5).value(), 0);
        EXPECT_EQ(Api::Invokeilogbl(0.0).value(), FP_ILOGB0);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_llrint");
        EXPECT_EQ(Api::Invoke_o_llrint(-2.25).value(), -2);
        EXPECT_EQ(Api::Invoke_o_llrint(1.75).value(), 2);
        EXPECT_EQ(Api::Invoke_o_llrint(2.5).value(), 2);
        EXPECT_EQ(Api::Invoke_o_llrint(-2.5).value(), -2);
    }
    {
        SCOPED_TRACE("ucrtbase!llrint");
        EXPECT_EQ(Api::Invokellrint(-2.25).value(), -2);
        EXPECT_EQ(Api::Invokellrint(1.75).value(), 2);
        EXPECT_EQ(Api::Invokellrint(2.5).value(), 2);
        EXPECT_EQ(Api::Invokellrint(-2.5).value(), -2);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_llrintf");
        EXPECT_EQ(Api::Invoke_o_llrintf(-2.25F).value(), -2);
        EXPECT_EQ(Api::Invoke_o_llrintf(1.75F).value(), 2);
        EXPECT_EQ(Api::Invoke_o_llrintf(2.5F).value(), 2);
        EXPECT_EQ(Api::Invoke_o_llrintf(-2.5F).value(), -2);
    }
    {
        SCOPED_TRACE("ucrtbase!llrintf");
        EXPECT_EQ(Api::Invokellrintf(-2.25F).value(), -2);
        EXPECT_EQ(Api::Invokellrintf(1.75F).value(), 2);
        EXPECT_EQ(Api::Invokellrintf(2.5F).value(), 2);
        EXPECT_EQ(Api::Invokellrintf(-2.5F).value(), -2);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_llrintl");
        EXPECT_EQ(Api::Invoke_o_llrintl(-2.25).value(), -2);
        EXPECT_EQ(Api::Invoke_o_llrintl(1.75).value(), 2);
        EXPECT_EQ(Api::Invoke_o_llrintl(2.5).value(), 2);
        EXPECT_EQ(Api::Invoke_o_llrintl(-2.5).value(), -2);
    }
    {
        SCOPED_TRACE("ucrtbase!llrintl");
        EXPECT_EQ(Api::Invokellrintl(-2.25).value(), -2);
        EXPECT_EQ(Api::Invokellrintl(1.75).value(), 2);
        EXPECT_EQ(Api::Invokellrintl(2.5).value(), 2);
        EXPECT_EQ(Api::Invokellrintl(-2.5).value(), -2);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_llround");
        EXPECT_EQ(Api::Invoke_o_llround(-2.25).value(), -2);
        EXPECT_EQ(Api::Invoke_o_llround(1.75).value(), 2);
        EXPECT_EQ(Api::Invoke_o_llround(2.5).value(), 3);
        EXPECT_EQ(Api::Invoke_o_llround(-2.5).value(), -3);
    }
    {
        SCOPED_TRACE("ucrtbase!llround");
        EXPECT_EQ(Api::Invokellround(-2.25).value(), -2);
        EXPECT_EQ(Api::Invokellround(1.75).value(), 2);
        EXPECT_EQ(Api::Invokellround(2.5).value(), 3);
        EXPECT_EQ(Api::Invokellround(-2.5).value(), -3);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_llroundf");
        EXPECT_EQ(Api::Invoke_o_llroundf(-2.25F).value(), -2);
        EXPECT_EQ(Api::Invoke_o_llroundf(1.75F).value(), 2);
        EXPECT_EQ(Api::Invoke_o_llroundf(2.5F).value(), 3);
        EXPECT_EQ(Api::Invoke_o_llroundf(-2.5F).value(), -3);
    }
    {
        SCOPED_TRACE("ucrtbase!llroundf");
        EXPECT_EQ(Api::Invokellroundf(-2.25F).value(), -2);
        EXPECT_EQ(Api::Invokellroundf(1.75F).value(), 2);
        EXPECT_EQ(Api::Invokellroundf(2.5F).value(), 3);
        EXPECT_EQ(Api::Invokellroundf(-2.5F).value(), -3);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_llroundl");
        EXPECT_EQ(Api::Invoke_o_llroundl(-2.25).value(), -2);
        EXPECT_EQ(Api::Invoke_o_llroundl(1.75).value(), 2);
        EXPECT_EQ(Api::Invoke_o_llroundl(2.5).value(), 3);
        EXPECT_EQ(Api::Invoke_o_llroundl(-2.5).value(), -3);
    }
    {
        SCOPED_TRACE("ucrtbase!llroundl");
        EXPECT_EQ(Api::Invokellroundl(-2.25).value(), -2);
        EXPECT_EQ(Api::Invokellroundl(1.75).value(), 2);
        EXPECT_EQ(Api::Invokellroundl(2.5).value(), 3);
        EXPECT_EQ(Api::Invokellroundl(-2.5).value(), -3);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_lrint");
        EXPECT_EQ(Api::Invoke_o_lrint(-2.25).value(), -2);
        EXPECT_EQ(Api::Invoke_o_lrint(1.75).value(), 2);
        EXPECT_EQ(Api::Invoke_o_lrint(2.5).value(), 2);
        EXPECT_EQ(Api::Invoke_o_lrint(-2.5).value(), -2);
    }
    {
        SCOPED_TRACE("ucrtbase!lrint");
        EXPECT_EQ(Api::Invokelrint(-2.25).value(), -2);
        EXPECT_EQ(Api::Invokelrint(1.75).value(), 2);
        EXPECT_EQ(Api::Invokelrint(2.5).value(), 2);
        EXPECT_EQ(Api::Invokelrint(-2.5).value(), -2);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_lrintf");
        EXPECT_EQ(Api::Invoke_o_lrintf(-2.25F).value(), -2);
        EXPECT_EQ(Api::Invoke_o_lrintf(1.75F).value(), 2);
        EXPECT_EQ(Api::Invoke_o_lrintf(2.5F).value(), 2);
        EXPECT_EQ(Api::Invoke_o_lrintf(-2.5F).value(), -2);
    }
    {
        SCOPED_TRACE("ucrtbase!lrintf");
        EXPECT_EQ(Api::Invokelrintf(-2.25F).value(), -2);
        EXPECT_EQ(Api::Invokelrintf(1.75F).value(), 2);
        EXPECT_EQ(Api::Invokelrintf(2.5F).value(), 2);
        EXPECT_EQ(Api::Invokelrintf(-2.5F).value(), -2);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_lrintl");
        EXPECT_EQ(Api::Invoke_o_lrintl(-2.25).value(), -2);
        EXPECT_EQ(Api::Invoke_o_lrintl(1.75).value(), 2);
        EXPECT_EQ(Api::Invoke_o_lrintl(2.5).value(), 2);
        EXPECT_EQ(Api::Invoke_o_lrintl(-2.5).value(), -2);
    }
    {
        SCOPED_TRACE("ucrtbase!lrintl");
        EXPECT_EQ(Api::Invokelrintl(-2.25).value(), -2);
        EXPECT_EQ(Api::Invokelrintl(1.75).value(), 2);
        EXPECT_EQ(Api::Invokelrintl(2.5).value(), 2);
        EXPECT_EQ(Api::Invokelrintl(-2.5).value(), -2);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_lround");
        EXPECT_EQ(Api::Invoke_o_lround(-2.25).value(), -2);
        EXPECT_EQ(Api::Invoke_o_lround(1.75).value(), 2);
        EXPECT_EQ(Api::Invoke_o_lround(2.5).value(), 3);
        EXPECT_EQ(Api::Invoke_o_lround(-2.5).value(), -3);
    }
    {
        SCOPED_TRACE("ucrtbase!lround");
        EXPECT_EQ(Api::Invokelround(-2.25).value(), -2);
        EXPECT_EQ(Api::Invokelround(1.75).value(), 2);
        EXPECT_EQ(Api::Invokelround(2.5).value(), 3);
        EXPECT_EQ(Api::Invokelround(-2.5).value(), -3);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_lroundf");
        EXPECT_EQ(Api::Invoke_o_lroundf(-2.25F).value(), -2);
        EXPECT_EQ(Api::Invoke_o_lroundf(1.75F).value(), 2);
        EXPECT_EQ(Api::Invoke_o_lroundf(2.5F).value(), 3);
        EXPECT_EQ(Api::Invoke_o_lroundf(-2.5F).value(), -3);
    }
    {
        SCOPED_TRACE("ucrtbase!lroundf");
        EXPECT_EQ(Api::Invokelroundf(-2.25F).value(), -2);
        EXPECT_EQ(Api::Invokelroundf(1.75F).value(), 2);
        EXPECT_EQ(Api::Invokelroundf(2.5F).value(), 3);
        EXPECT_EQ(Api::Invokelroundf(-2.5F).value(), -3);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_lroundl");
        EXPECT_EQ(Api::Invoke_o_lroundl(-2.25).value(), -2);
        EXPECT_EQ(Api::Invoke_o_lroundl(1.75).value(), 2);
        EXPECT_EQ(Api::Invoke_o_lroundl(2.5).value(), 3);
        EXPECT_EQ(Api::Invoke_o_lroundl(-2.5).value(), -3);
    }
    {
        SCOPED_TRACE("ucrtbase!lroundl");
        EXPECT_EQ(Api::Invokelroundl(-2.25).value(), -2);
        EXPECT_EQ(Api::Invokelroundl(1.75).value(), 2);
        EXPECT_EQ(Api::Invokelroundl(2.5).value(), 3);
        EXPECT_EQ(Api::Invokelroundl(-2.5).value(), -3);
    }
}

TEST(Func_Arguments_UcrtMath, DomainResultsAndErrorState)
{
    FloatingState floatingState;
    SavedError applicationError;
    SavedError oneCoreError;
    {
        SCOPED_TRACE("ucrtbase!_errno");
        int* const first = Api::Invoke_errno().value();
        ASSERT_NE(first, nullptr);
        applicationError.Capture(first);
        *first = 17;
        int* const second = Api::Invoke_errno().value();
        ASSERT_EQ(second, first);
        EXPECT_EQ(*second, 17);
        applicationError.Clear();
    }
    {
        SCOPED_TRACE("ucrtbase!_o__errno");
        int* const first = Api::Invoke_o_errno().value();
        ASSERT_NE(first, nullptr);
        oneCoreError.Capture(first);
        *first = 17;
        int* const second = Api::Invoke_o_errno().value();
        ASSERT_EQ(second, first);
        EXPECT_EQ(*second, 17);
        oneCoreError.Clear();
    }
    {
        SCOPED_TRACE("ucrtbase!_o_acos");
        CheckZero(Api::Invoke_o_acos(1.0).value(), false);
        EXPECT_EQ(Api::Invoke_o_acos(0.0).value(), std::numbers::pi_v<double> / 2);
        EXPECT_EQ(Api::Invoke_o_acos(-1.0).value(), std::numbers::pi_v<double>);
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_acos(2.0).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!acos");
        CheckZero(Api::Invokeacos(1.0).value(), false);
        EXPECT_EQ(Api::Invokeacos(0.0).value(), std::numbers::pi_v<double> / 2);
        EXPECT_EQ(Api::Invokeacos(-1.0).value(), std::numbers::pi_v<double>);
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokeacos(2.0).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_acosf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_acosf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invoke_o_acosf(1.0F).value(), false);
        EXPECT_EQ(Api::Invoke_o_acosf(0.0F).value(), std::numbers::pi_v<float> / 2);
        EXPECT_EQ(Api::Invoke_o_acosf(-1.0F).value(), std::numbers::pi_v<float>);
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_acosf(2.0F).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!acosf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolveacosf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invokeacosf(1.0F).value(), false);
        EXPECT_EQ(Api::Invokeacosf(0.0F).value(), std::numbers::pi_v<float> / 2);
        EXPECT_EQ(Api::Invokeacosf(-1.0F).value(), std::numbers::pi_v<float>);
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokeacosf(2.0F).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_acosh");
        CheckZero(Api::Invoke_o_acosh(1.0).value(), false);
        CheckTranscendental(Api::Invoke_o_acosh(2.0).value(), 1.3169578969248168);
        EXPECT_EQ(Api::Invoke_o_acosh(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_acosh(0.0).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!acosh");
        CheckZero(Api::Invokeacosh(1.0).value(), false);
        CheckTranscendental(Api::Invokeacosh(2.0).value(), 1.3169578969248168);
        EXPECT_EQ(Api::Invokeacosh(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokeacosh(0.0).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_acoshf");
        CheckZero(Api::Invoke_o_acoshf(1.0F).value(), false);
        CheckTranscendental(Api::Invoke_o_acoshf(2.0F).value(), 1.3169578969248168F);
        EXPECT_EQ(Api::Invoke_o_acoshf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_acoshf(0.0F).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!acoshf");
        CheckZero(Api::Invokeacoshf(1.0F).value(), false);
        CheckTranscendental(Api::Invokeacoshf(2.0F).value(), 1.3169578969248168F);
        EXPECT_EQ(Api::Invokeacoshf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokeacoshf(0.0F).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_acoshl");
        CheckZero(Api::Invoke_o_acoshl(1.0).value(), false);
        CheckTranscendental(Api::Invoke_o_acoshl(2.0).value(), 1.3169578969248168);
        EXPECT_EQ(Api::Invoke_o_acoshl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_acoshl(0.0).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!acoshl");
        CheckZero(Api::Invokeacoshl(1.0).value(), false);
        CheckTranscendental(Api::Invokeacoshl(2.0).value(), 1.3169578969248168);
        EXPECT_EQ(Api::Invokeacoshl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokeacoshl(0.0).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_asin");
        CheckZero(Api::Invoke_o_asin(0.0).value(), false);
        EXPECT_EQ(Api::Invoke_o_asin(1.0).value(), std::numbers::pi_v<double> / 2);
        EXPECT_EQ(Api::Invoke_o_asin(-1.0).value(), -std::numbers::pi_v<double> / 2);
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_asin(-2.0).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!asin");
        CheckZero(Api::Invokeasin(0.0).value(), false);
        EXPECT_EQ(Api::Invokeasin(1.0).value(), std::numbers::pi_v<double> / 2);
        EXPECT_EQ(Api::Invokeasin(-1.0).value(), -std::numbers::pi_v<double> / 2);
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokeasin(-2.0).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_asinf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_asinf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invoke_o_asinf(0.0F).value(), false);
        EXPECT_EQ(Api::Invoke_o_asinf(1.0F).value(), std::numbers::pi_v<float> / 2);
        EXPECT_EQ(Api::Invoke_o_asinf(-1.0F).value(), -std::numbers::pi_v<float> / 2);
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_asinf(-2.0F).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!asinf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolveasinf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invokeasinf(0.0F).value(), false);
        EXPECT_EQ(Api::Invokeasinf(1.0F).value(), std::numbers::pi_v<float> / 2);
        EXPECT_EQ(Api::Invokeasinf(-1.0F).value(), -std::numbers::pi_v<float> / 2);
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokeasinf(-2.0F).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_atanh");
        CheckZero(Api::Invoke_o_atanh(0.0).value(), false);
        CheckTranscendental(Api::Invoke_o_atanh(0.5).value(), 0.5493061443340549);
        CheckZero(Api::Invoke_o_atanh(-0.0).value(), true);
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_atanh(2.0).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!atanh");
        CheckZero(Api::Invokeatanh(0.0).value(), false);
        CheckTranscendental(Api::Invokeatanh(0.5).value(), 0.5493061443340549);
        CheckZero(Api::Invokeatanh(-0.0).value(), true);
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokeatanh(2.0).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_atanhf");
        CheckZero(Api::Invoke_o_atanhf(0.0F).value(), false);
        CheckTranscendental(Api::Invoke_o_atanhf(0.5F).value(), 0.5493061443340549F);
        CheckZero(Api::Invoke_o_atanhf(-0.0F).value(), true);
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_atanhf(2.0F).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!atanhf");
        CheckZero(Api::Invokeatanhf(0.0F).value(), false);
        CheckTranscendental(Api::Invokeatanhf(0.5F).value(), 0.5493061443340549F);
        CheckZero(Api::Invokeatanhf(-0.0F).value(), true);
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokeatanhf(2.0F).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_atanhl");
        CheckZero(Api::Invoke_o_atanhl(0.0).value(), false);
        CheckTranscendental(Api::Invoke_o_atanhl(0.5).value(), 0.5493061443340549);
        CheckZero(Api::Invoke_o_atanhl(-0.0).value(), true);
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_atanhl(2.0).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!atanhl");
        CheckZero(Api::Invokeatanhl(0.0).value(), false);
        CheckTranscendental(Api::Invokeatanhl(0.5).value(), 0.5493061443340549);
        CheckZero(Api::Invokeatanhl(-0.0).value(), true);
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokeatanhl(2.0).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_fmod");
        EXPECT_EQ(Api::Invoke_o_fmod(7.0, 4.0).value(), 3.0);
        EXPECT_EQ(Api::Invoke_o_fmod(-7.0, 4.0).value(), -3.0);
        EXPECT_EQ(Api::Invoke_o_fmod(7.0, -4.0).value(), 3.0);
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_fmod(3.0, 0.0).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!fmod");
        EXPECT_EQ(Api::Invokefmod(7.0, 4.0).value(), 3.0);
        EXPECT_EQ(Api::Invokefmod(-7.0, 4.0).value(), -3.0);
        EXPECT_EQ(Api::Invokefmod(7.0, -4.0).value(), 3.0);
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokefmod(3.0, 0.0).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_fmodf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_fmodf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_o_fmodf(7.0F, 4.0F).value(), 3.0F);
        EXPECT_EQ(Api::Invoke_o_fmodf(-7.0F, 4.0F).value(), -3.0F);
        EXPECT_EQ(Api::Invoke_o_fmodf(7.0F, -4.0F).value(), 3.0F);
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_fmodf(3.0F, 0.0F).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!fmodf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolvefmodf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invokefmodf(7.0F, 4.0F).value(), 3.0F);
        EXPECT_EQ(Api::Invokefmodf(-7.0F, 4.0F).value(), -3.0F);
        EXPECT_EQ(Api::Invokefmodf(7.0F, -4.0F).value(), 3.0F);
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokefmodf(3.0F, 0.0F).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_log");
        CheckZero(Api::Invoke_o_log(1.0).value(), false);
        EXPECT_EQ(Api::Invoke_o_log(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_log(-1.0).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!log");
        CheckZero(Api::Invokelog(1.0).value(), false);
        EXPECT_EQ(Api::Invokelog(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokelog(-1.0).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_log10");
        EXPECT_EQ(Api::Invoke_o_log10(100.0).value(), 2.0);
        EXPECT_EQ(Api::Invoke_o_log10(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_log10(-1.0).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!log10");
        EXPECT_EQ(Api::Invokelog10(100.0).value(), 2.0);
        EXPECT_EQ(Api::Invokelog10(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokelog10(-1.0).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_log10f");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_log10f();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_o_log10f(100.0F).value(), 2.0F);
        EXPECT_EQ(Api::Invoke_o_log10f(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_log10f(-1.0F).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!log10f");
        #if defined(_M_IX86)
        const auto missing = Api::Resolvelog10f();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invokelog10f(100.0F).value(), 2.0F);
        EXPECT_EQ(Api::Invokelog10f(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokelog10f(-1.0F).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_log1p");
        CheckZero(Api::Invoke_o_log1p(0.0).value(), false);
        CheckTranscendental(Api::Invoke_o_log1p(0.5).value(), 0.4054651081081644);
        CheckZero(Api::Invoke_o_log1p(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_log1p(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_log1p(-2.0).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!log1p");
        CheckZero(Api::Invokelog1p(0.0).value(), false);
        CheckTranscendental(Api::Invokelog1p(0.5).value(), 0.4054651081081644);
        CheckZero(Api::Invokelog1p(-0.0).value(), true);
        EXPECT_EQ(Api::Invokelog1p(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokelog1p(-2.0).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_log1pf");
        CheckZero(Api::Invoke_o_log1pf(0.0F).value(), false);
        CheckTranscendental(Api::Invoke_o_log1pf(0.5F).value(), 0.4054651081081644F);
        CheckZero(Api::Invoke_o_log1pf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invoke_o_log1pf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_log1pf(-2.0F).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!log1pf");
        CheckZero(Api::Invokelog1pf(0.0F).value(), false);
        CheckTranscendental(Api::Invokelog1pf(0.5F).value(), 0.4054651081081644F);
        CheckZero(Api::Invokelog1pf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invokelog1pf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokelog1pf(-2.0F).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_log1pl");
        CheckZero(Api::Invoke_o_log1pl(0.0).value(), false);
        CheckTranscendental(Api::Invoke_o_log1pl(0.5).value(), 0.4054651081081644);
        CheckZero(Api::Invoke_o_log1pl(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_log1pl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_log1pl(-2.0).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!log1pl");
        CheckZero(Api::Invokelog1pl(0.0).value(), false);
        CheckTranscendental(Api::Invokelog1pl(0.5).value(), 0.4054651081081644);
        CheckZero(Api::Invokelog1pl(-0.0).value(), true);
        EXPECT_EQ(Api::Invokelog1pl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokelog1pl(-2.0).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_log2");
        EXPECT_EQ(Api::Invoke_o_log2(8.0).value(), 3.0);
        EXPECT_EQ(Api::Invoke_o_log2(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_log2(-1.0).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!log2");
        EXPECT_EQ(Api::Invokelog2(8.0).value(), 3.0);
        EXPECT_EQ(Api::Invokelog2(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokelog2(-1.0).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_log2f");
        EXPECT_EQ(Api::Invoke_o_log2f(8.0F).value(), 3.0F);
        EXPECT_EQ(Api::Invoke_o_log2f(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_log2f(-1.0F).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!log2f");
        EXPECT_EQ(Api::Invokelog2f(8.0F).value(), 3.0F);
        EXPECT_EQ(Api::Invokelog2f(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokelog2f(-1.0F).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_log2l");
        EXPECT_EQ(Api::Invoke_o_log2l(8.0).value(), 3.0);
        EXPECT_EQ(Api::Invoke_o_log2l(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_log2l(-1.0).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!log2l");
        EXPECT_EQ(Api::Invokelog2l(8.0).value(), 3.0);
        EXPECT_EQ(Api::Invokelog2l(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokelog2l(-1.0).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_logf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_logf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invoke_o_logf(1.0F).value(), false);
        EXPECT_EQ(Api::Invoke_o_logf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_logf(-1.0F).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!logf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolvelogf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invokelogf(1.0F).value(), false);
        EXPECT_EQ(Api::Invokelogf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokelogf(-1.0F).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_pow");
        EXPECT_EQ(Api::Invoke_o_pow(2.0, 3.0).value(), 8.0);
        EXPECT_EQ(Api::Invoke_o_pow(4.0, -1.0).value(), 0.25);
        EXPECT_EQ(Api::Invoke_o_pow(-2.0, 3.0).value(), -8.0);
        EXPECT_EQ(Api::Invoke_o_pow(7.0, 0.0).value(), 1.0);
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_pow(-1.0, 0.5).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!pow");
        EXPECT_EQ(Api::Invokepow(2.0, 3.0).value(), 8.0);
        EXPECT_EQ(Api::Invokepow(4.0, -1.0).value(), 0.25);
        EXPECT_EQ(Api::Invokepow(-2.0, 3.0).value(), -8.0);
        EXPECT_EQ(Api::Invokepow(7.0, 0.0).value(), 1.0);
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokepow(-1.0, 0.5).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_powf");
        EXPECT_EQ(Api::Invoke_o_powf(2.0F, 3.0F).value(), 8.0F);
        EXPECT_EQ(Api::Invoke_o_powf(4.0F, -1.0F).value(), 0.25F);
        EXPECT_EQ(Api::Invoke_o_powf(-2.0F, 3.0F).value(), -8.0F);
        EXPECT_EQ(Api::Invoke_o_powf(7.0F, 0.0F).value(), 1.0F);
        oneCoreError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invoke_o_powf(-1.0F, 0.5F).value()));
        EXPECT_EQ(oneCoreError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!powf");
        EXPECT_EQ(Api::Invokepowf(2.0F, 3.0F).value(), 8.0F);
        EXPECT_EQ(Api::Invokepowf(4.0F, -1.0F).value(), 0.25F);
        EXPECT_EQ(Api::Invokepowf(-2.0F, 3.0F).value(), -8.0F);
        EXPECT_EQ(Api::Invokepowf(7.0F, 0.0F).value(), 1.0F);
        applicationError.Clear();
        EXPECT_TRUE(std::isnan(Api::Invokepowf(-1.0F, 0.5F).value()));
        EXPECT_EQ(applicationError.Read(), EDOM);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_remainder");
        EXPECT_EQ(Api::Invoke_o_remainder(7.0, 4.0).value(), -1.0);
        EXPECT_EQ(Api::Invoke_o_remainder(-7.0, 4.0).value(), 1.0);
        EXPECT_EQ(Api::Invoke_o_remainder(6.0, 4.0).value(), -2.0);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_remainder(3.0, 0.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!remainder");
        EXPECT_EQ(Api::Invokeremainder(7.0, 4.0).value(), -1.0);
        EXPECT_EQ(Api::Invokeremainder(-7.0, 4.0).value(), 1.0);
        EXPECT_EQ(Api::Invokeremainder(6.0, 4.0).value(), -2.0);
        EXPECT_TRUE(std::isnan(Api::Invokeremainder(3.0, 0.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_remainderf");
        EXPECT_EQ(Api::Invoke_o_remainderf(7.0F, 4.0F).value(), -1.0F);
        EXPECT_EQ(Api::Invoke_o_remainderf(-7.0F, 4.0F).value(), 1.0F);
        EXPECT_EQ(Api::Invoke_o_remainderf(6.0F, 4.0F).value(), -2.0F);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_remainderf(3.0F, 0.0F).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!remainderf");
        EXPECT_EQ(Api::Invokeremainderf(7.0F, 4.0F).value(), -1.0F);
        EXPECT_EQ(Api::Invokeremainderf(-7.0F, 4.0F).value(), 1.0F);
        EXPECT_EQ(Api::Invokeremainderf(6.0F, 4.0F).value(), -2.0F);
        EXPECT_TRUE(std::isnan(Api::Invokeremainderf(3.0F, 0.0F).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_remainderl");
        EXPECT_EQ(Api::Invoke_o_remainderl(7.0, 4.0).value(), -1.0);
        EXPECT_EQ(Api::Invoke_o_remainderl(-7.0, 4.0).value(), 1.0);
        EXPECT_EQ(Api::Invoke_o_remainderl(6.0, 4.0).value(), -2.0);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_remainderl(3.0, 0.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!remainderl");
        EXPECT_EQ(Api::Invokeremainderl(7.0, 4.0).value(), -1.0);
        EXPECT_EQ(Api::Invokeremainderl(-7.0, 4.0).value(), 1.0);
        EXPECT_EQ(Api::Invokeremainderl(6.0, 4.0).value(), -2.0);
        EXPECT_TRUE(std::isnan(Api::Invokeremainderl(3.0, 0.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_sqrt");
        EXPECT_EQ(Api::Invoke_o_sqrt(16.0).value(), 4.0);
        EXPECT_EQ(Api::Invoke_o_sqrt(0.25).value(), 0.5);
        CheckZero(Api::Invoke_o_sqrt(-0.0).value(), true);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_sqrt(-1.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!sqrt");
        EXPECT_EQ(Api::Invokesqrt(16.0).value(), 4.0);
        EXPECT_EQ(Api::Invokesqrt(0.25).value(), 0.5);
        CheckZero(Api::Invokesqrt(-0.0).value(), true);
        EXPECT_TRUE(std::isnan(Api::Invokesqrt(-1.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_sqrtf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_sqrtf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_o_sqrtf(16.0F).value(), 4.0F);
        EXPECT_EQ(Api::Invoke_o_sqrtf(0.25F).value(), 0.5F);
        CheckZero(Api::Invoke_o_sqrtf(-0.0F).value(), true);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_sqrtf(-1.0F).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!sqrtf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolvesqrtf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invokesqrtf(16.0F).value(), 4.0F);
        EXPECT_EQ(Api::Invokesqrtf(0.25F).value(), 0.5F);
        CheckZero(Api::Invokesqrtf(-0.0F).value(), true);
        EXPECT_TRUE(std::isnan(Api::Invokesqrtf(-1.0F).value()));
        #endif
    }
}

TEST(Func_Arguments_UcrtMath, DoubleMultiOperand)
{
    FloatingState floatingState;
    {
        SCOPED_TRACE("ucrtbase!_copysign");
        EXPECT_EQ(Api::Invoke_copysign(-2.25, 3.0).value(), 2.25);
        EXPECT_EQ(Api::Invoke_copysign(2.25, -3.0).value(), -2.25);
        CheckZero(Api::Invoke_copysign(0.0, -1.0).value(), true);
        EXPECT_EQ(Api::Invoke_copysign(-std::numeric_limits<double>::infinity(), 0.0).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_hypot");
        EXPECT_EQ(Api::Invoke_hypot(3.0, 4.0).value(), 5.0);
        EXPECT_EQ(Api::Invoke_hypot(-12.0, 5.0).value(), 13.0);
        CheckZero(Api::Invoke_hypot(0.0, 0.0).value(), false);
        EXPECT_EQ(Api::Invoke_hypot(std::numeric_limits<double>::infinity(), 3.0).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o__hypot");
        EXPECT_EQ(Api::Invoke_o_hypot(3.0, 4.0).value(), 5.0);
        EXPECT_EQ(Api::Invoke_o_hypot(-12.0, 5.0).value(), 13.0);
        CheckZero(Api::Invoke_o_hypot(0.0, 0.0).value(), false);
        EXPECT_EQ(Api::Invoke_o_hypot(std::numeric_limits<double>::infinity(), 3.0).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_nextafter");
        EXPECT_EQ(Api::Invoke_nextafter(1.0, 2.0).value(), std::bit_cast<double>(0x3FF0000000000001ULL));
        EXPECT_EQ(Api::Invoke_nextafter(1.0, 0.0).value(), std::bit_cast<double>(0x3FEFFFFFFFFFFFFFULL));
        EXPECT_EQ(Api::Invoke_nextafter(4.0, 4.0).value(), 4.0);
        EXPECT_TRUE(std::isnan(Api::Invoke_nextafter(std::numeric_limits<double>::quiet_NaN(), 3.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o__nextafter");
        EXPECT_EQ(Api::Invoke_o_nextafter(1.0, 2.0).value(), std::bit_cast<double>(0x3FF0000000000001ULL));
        EXPECT_EQ(Api::Invoke_o_nextafter(1.0, 0.0).value(), std::bit_cast<double>(0x3FEFFFFFFFFFFFFFULL));
        EXPECT_EQ(Api::Invoke_o_nextafter(4.0, 4.0).value(), 4.0);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_nextafter(std::numeric_limits<double>::quiet_NaN(), 3.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o__scalb");
        EXPECT_EQ(Api::Invoke_o_scalb(1.5, 3).value(), 12.0);
        EXPECT_EQ(Api::Invoke_o_scalb(-4.0, -2).value(), -1.0);
        CheckZero(Api::Invoke_o_scalb(-0.0, 4).value(), true);
        EXPECT_EQ(Api::Invoke_o_scalb(std::numeric_limits<double>::infinity(), -2).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_scalb");
        EXPECT_EQ(Api::Invoke_scalb(1.5, 3).value(), 12.0);
        EXPECT_EQ(Api::Invoke_scalb(-4.0, -2).value(), -1.0);
        CheckZero(Api::Invoke_scalb(-0.0, 4).value(), true);
        EXPECT_EQ(Api::Invoke_scalb(std::numeric_limits<double>::infinity(), -2).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_atan2");
        CheckZero(Api::Invoke_o_atan2(0.0, 1.0).value(), false);
        EXPECT_EQ(Api::Invoke_o_atan2(1.0, 0.0).value(), std::numbers::pi_v<double> / 2);
        EXPECT_EQ(Api::Invoke_o_atan2(-1.0, 0.0).value(), -std::numbers::pi_v<double> / 2);
        EXPECT_EQ(Api::Invoke_o_atan2(0.0, -1.0).value(), std::numbers::pi_v<double>);
        EXPECT_EQ(Api::Invoke_o_atan2(-1.0, -1.0).value(), -std::numbers::pi_v<double> * 3 / 4);
    }
    {
        SCOPED_TRACE("ucrtbase!atan2");
        CheckZero(Api::Invokeatan2(0.0, 1.0).value(), false);
        EXPECT_EQ(Api::Invokeatan2(1.0, 0.0).value(), std::numbers::pi_v<double> / 2);
        EXPECT_EQ(Api::Invokeatan2(-1.0, 0.0).value(), -std::numbers::pi_v<double> / 2);
        EXPECT_EQ(Api::Invokeatan2(0.0, -1.0).value(), std::numbers::pi_v<double>);
        EXPECT_EQ(Api::Invokeatan2(-1.0, -1.0).value(), -std::numbers::pi_v<double> * 3 / 4);
    }
    {
        SCOPED_TRACE("ucrtbase!copysign");
        EXPECT_EQ(Api::Invokecopysign(-2.25, 3.0).value(), 2.25);
        EXPECT_EQ(Api::Invokecopysign(2.25, -3.0).value(), -2.25);
        CheckZero(Api::Invokecopysign(0.0, -1.0).value(), true);
        EXPECT_EQ(Api::Invokecopysign(-std::numeric_limits<double>::infinity(), 0.0).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!copysignl");
        EXPECT_EQ(Api::Invokecopysignl(-2.25, 3.0).value(), 2.25);
        EXPECT_EQ(Api::Invokecopysignl(2.25, -3.0).value(), -2.25);
        CheckZero(Api::Invokecopysignl(0.0, -1.0).value(), true);
        EXPECT_EQ(Api::Invokecopysignl(-std::numeric_limits<double>::infinity(), 0.0).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!fdim");
        EXPECT_EQ(Api::Invokefdim(7.0, 2.0).value(), 5.0);
        CheckZero(Api::Invokefdim(2.0, 7.0).value(), false);
        EXPECT_EQ(Api::Invokefdim(-2.0, -7.0).value(), 5.0);
        EXPECT_TRUE(std::isnan(Api::Invokefdim(std::numeric_limits<double>::quiet_NaN(), 2.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!fdiml");
        EXPECT_EQ(Api::Invokefdiml(7.0, 2.0).value(), 5.0);
        CheckZero(Api::Invokefdiml(2.0, 7.0).value(), false);
        EXPECT_EQ(Api::Invokefdiml(-2.0, -7.0).value(), 5.0);
        EXPECT_TRUE(std::isnan(Api::Invokefdiml(std::numeric_limits<double>::quiet_NaN(), 2.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_fma");
        EXPECT_EQ(Api::Invoke_o_fma(2.0, 3.0, 4.0).value(), 10.0);
        EXPECT_EQ(Api::Invoke_o_fma(-4.0, 3.0, 9.0).value(), -3.0);
        EXPECT_EQ(Api::Invoke_o_fma(0.0, -8.0, 5.0).value(), 5.0);
        EXPECT_EQ(Api::Invoke_o_fma(double{ 1 } + std::numeric_limits<double>::epsilon(), double{ 1 } - std::numeric_limits<double>::epsilon(), -1.0).value(), -std::numeric_limits<double>::epsilon() * std::numeric_limits<double>::epsilon());
        EXPECT_TRUE(std::isnan(Api::Invoke_o_fma(std::numeric_limits<double>::infinity(), 0.0, 1.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!fma");
        EXPECT_EQ(Api::Invokefma(2.0, 3.0, 4.0).value(), 10.0);
        EXPECT_EQ(Api::Invokefma(-4.0, 3.0, 9.0).value(), -3.0);
        EXPECT_EQ(Api::Invokefma(0.0, -8.0, 5.0).value(), 5.0);
        EXPECT_EQ(Api::Invokefma(double{ 1 } + std::numeric_limits<double>::epsilon(), double{ 1 } - std::numeric_limits<double>::epsilon(), -1.0).value(), -std::numeric_limits<double>::epsilon() * std::numeric_limits<double>::epsilon());
        EXPECT_TRUE(std::isnan(Api::Invokefma(std::numeric_limits<double>::infinity(), 0.0, 1.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_fmal");
        EXPECT_EQ(Api::Invoke_o_fmal(2.0, 3.0, 4.0).value(), 10.0);
        EXPECT_EQ(Api::Invoke_o_fmal(-4.0, 3.0, 9.0).value(), -3.0);
        EXPECT_EQ(Api::Invoke_o_fmal(0.0, -8.0, 5.0).value(), 5.0);
        EXPECT_EQ(Api::Invoke_o_fmal(double{ 1 } + std::numeric_limits<double>::epsilon(), double{ 1 } - std::numeric_limits<double>::epsilon(), -1.0).value(), -std::numeric_limits<double>::epsilon() * std::numeric_limits<double>::epsilon());
        EXPECT_TRUE(std::isnan(Api::Invoke_o_fmal(std::numeric_limits<double>::infinity(), 0.0, 1.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!fmal");
        EXPECT_EQ(Api::Invokefmal(2.0, 3.0, 4.0).value(), 10.0);
        EXPECT_EQ(Api::Invokefmal(-4.0, 3.0, 9.0).value(), -3.0);
        EXPECT_EQ(Api::Invokefmal(0.0, -8.0, 5.0).value(), 5.0);
        EXPECT_EQ(Api::Invokefmal(double{ 1 } + std::numeric_limits<double>::epsilon(), double{ 1 } - std::numeric_limits<double>::epsilon(), -1.0).value(), -std::numeric_limits<double>::epsilon() * std::numeric_limits<double>::epsilon());
        EXPECT_TRUE(std::isnan(Api::Invokefmal(std::numeric_limits<double>::infinity(), 0.0, 1.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!fmax");
        EXPECT_EQ(Api::Invokefmax(7.0, 2.0).value(), 7.0);
        EXPECT_EQ(Api::Invokefmax(-4.0, 4.0).value(), 4.0);
        EXPECT_EQ(Api::Invokefmax(std::numeric_limits<double>::quiet_NaN(), 9.0).value(), 9.0);
        EXPECT_EQ(Api::Invokefmax(-1.0, std::numeric_limits<double>::quiet_NaN()).value(), -1.0);
    }
    {
        SCOPED_TRACE("ucrtbase!fmaxl");
        EXPECT_EQ(Api::Invokefmaxl(7.0, 2.0).value(), 7.0);
        EXPECT_EQ(Api::Invokefmaxl(-4.0, 4.0).value(), 4.0);
        EXPECT_EQ(Api::Invokefmaxl(std::numeric_limits<double>::quiet_NaN(), 9.0).value(), 9.0);
        EXPECT_EQ(Api::Invokefmaxl(-1.0, std::numeric_limits<double>::quiet_NaN()).value(), -1.0);
    }
    {
        SCOPED_TRACE("ucrtbase!fmin");
        EXPECT_EQ(Api::Invokefmin(7.0, 2.0).value(), 2.0);
        EXPECT_EQ(Api::Invokefmin(-4.0, 4.0).value(), -4.0);
        EXPECT_EQ(Api::Invokefmin(std::numeric_limits<double>::quiet_NaN(), 9.0).value(), 9.0);
        EXPECT_EQ(Api::Invokefmin(-1.0, std::numeric_limits<double>::quiet_NaN()).value(), -1.0);
    }
    {
        SCOPED_TRACE("ucrtbase!fminl");
        EXPECT_EQ(Api::Invokefminl(7.0, 2.0).value(), 2.0);
        EXPECT_EQ(Api::Invokefminl(-4.0, 4.0).value(), -4.0);
        EXPECT_EQ(Api::Invokefminl(std::numeric_limits<double>::quiet_NaN(), 9.0).value(), 9.0);
        EXPECT_EQ(Api::Invokefminl(-1.0, std::numeric_limits<double>::quiet_NaN()).value(), -1.0);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_hypot");
        EXPECT_EQ(Api::Invoke_o_hypot_Ord1541(3.0, 4.0).value(), 5.0);
        EXPECT_EQ(Api::Invoke_o_hypot_Ord1541(-12.0, 5.0).value(), 13.0);
        CheckZero(Api::Invoke_o_hypot_Ord1541(0.0, 0.0).value(), false);
        EXPECT_EQ(Api::Invoke_o_hypot_Ord1541(std::numeric_limits<double>::infinity(), 3.0).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!hypot");
        EXPECT_EQ(Api::Invokehypot(3.0, 4.0).value(), 5.0);
        EXPECT_EQ(Api::Invokehypot(-12.0, 5.0).value(), 13.0);
        CheckZero(Api::Invokehypot(0.0, 0.0).value(), false);
        EXPECT_EQ(Api::Invokehypot(std::numeric_limits<double>::infinity(), 3.0).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_ldexp");
        EXPECT_EQ(Api::Invoke_o_ldexp_Ord1570(1.5, 3).value(), 12.0);
        EXPECT_EQ(Api::Invoke_o_ldexp_Ord1570(-4.0, -2).value(), -1.0);
        CheckZero(Api::Invoke_o_ldexp_Ord1570(-0.0, 4).value(), true);
        EXPECT_EQ(Api::Invoke_o_ldexp_Ord1570(std::numeric_limits<double>::infinity(), -2).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!ldexp");
        EXPECT_EQ(Api::Invokeldexp(1.5, 3).value(), 12.0);
        EXPECT_EQ(Api::Invokeldexp(-4.0, -2).value(), -1.0);
        CheckZero(Api::Invokeldexp(-0.0, 4).value(), true);
        EXPECT_EQ(Api::Invokeldexp(std::numeric_limits<double>::infinity(), -2).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_nextafter");
        EXPECT_EQ(Api::Invoke_o_nextafter_Ord1621(1.0, 2.0).value(), std::bit_cast<double>(0x3FF0000000000001ULL));
        EXPECT_EQ(Api::Invoke_o_nextafter_Ord1621(1.0, 0.0).value(), std::bit_cast<double>(0x3FEFFFFFFFFFFFFFULL));
        EXPECT_EQ(Api::Invoke_o_nextafter_Ord1621(4.0, 4.0).value(), 4.0);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_nextafter_Ord1621(std::numeric_limits<double>::quiet_NaN(), 3.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!nextafter");
        EXPECT_EQ(Api::Invokenextafter(1.0, 2.0).value(), std::bit_cast<double>(0x3FF0000000000001ULL));
        EXPECT_EQ(Api::Invokenextafter(1.0, 0.0).value(), std::bit_cast<double>(0x3FEFFFFFFFFFFFFFULL));
        EXPECT_EQ(Api::Invokenextafter(4.0, 4.0).value(), 4.0);
        EXPECT_TRUE(std::isnan(Api::Invokenextafter(std::numeric_limits<double>::quiet_NaN(), 3.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_nextafterl");
        EXPECT_EQ(Api::Invoke_o_nextafterl(1.0, 2.0).value(), std::bit_cast<double>(0x3FF0000000000001ULL));
        EXPECT_EQ(Api::Invoke_o_nextafterl(1.0, 0.0).value(), std::bit_cast<double>(0x3FEFFFFFFFFFFFFFULL));
        EXPECT_EQ(Api::Invoke_o_nextafterl(4.0, 4.0).value(), 4.0);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_nextafterl(std::numeric_limits<double>::quiet_NaN(), 3.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!nextafterl");
        EXPECT_EQ(Api::Invokenextafterl(1.0, 2.0).value(), std::bit_cast<double>(0x3FF0000000000001ULL));
        EXPECT_EQ(Api::Invokenextafterl(1.0, 0.0).value(), std::bit_cast<double>(0x3FEFFFFFFFFFFFFFULL));
        EXPECT_EQ(Api::Invokenextafterl(4.0, 4.0).value(), 4.0);
        EXPECT_TRUE(std::isnan(Api::Invokenextafterl(std::numeric_limits<double>::quiet_NaN(), 3.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_nexttoward");
        EXPECT_EQ(Api::Invoke_o_nexttoward(1.0, 2.0).value(), std::bit_cast<double>(0x3FF0000000000001ULL));
        EXPECT_EQ(Api::Invoke_o_nexttoward(1.0, 0.0).value(), std::bit_cast<double>(0x3FEFFFFFFFFFFFFFULL));
        EXPECT_EQ(Api::Invoke_o_nexttoward(4.0, 4.0).value(), 4.0);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_nexttoward(std::numeric_limits<double>::quiet_NaN(), 3.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!nexttoward");
        EXPECT_EQ(Api::Invokenexttoward(1.0, 2.0).value(), std::bit_cast<double>(0x3FF0000000000001ULL));
        EXPECT_EQ(Api::Invokenexttoward(1.0, 0.0).value(), std::bit_cast<double>(0x3FEFFFFFFFFFFFFFULL));
        EXPECT_EQ(Api::Invokenexttoward(4.0, 4.0).value(), 4.0);
        EXPECT_TRUE(std::isnan(Api::Invokenexttoward(std::numeric_limits<double>::quiet_NaN(), 3.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_nexttowardl");
        EXPECT_EQ(Api::Invoke_o_nexttowardl(1.0, 2.0).value(), std::bit_cast<double>(0x3FF0000000000001ULL));
        EXPECT_EQ(Api::Invoke_o_nexttowardl(1.0, 0.0).value(), std::bit_cast<double>(0x3FEFFFFFFFFFFFFFULL));
        EXPECT_EQ(Api::Invoke_o_nexttowardl(4.0, 4.0).value(), 4.0);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_nexttowardl(std::numeric_limits<double>::quiet_NaN(), 3.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!nexttowardl");
        EXPECT_EQ(Api::Invokenexttowardl(1.0, 2.0).value(), std::bit_cast<double>(0x3FF0000000000001ULL));
        EXPECT_EQ(Api::Invokenexttowardl(1.0, 0.0).value(), std::bit_cast<double>(0x3FEFFFFFFFFFFFFFULL));
        EXPECT_EQ(Api::Invokenexttowardl(4.0, 4.0).value(), 4.0);
        EXPECT_TRUE(std::isnan(Api::Invokenexttowardl(std::numeric_limits<double>::quiet_NaN(), 3.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_scalbln");
        EXPECT_EQ(Api::Invoke_o_scalbln(1.5, 3).value(), 12.0);
        EXPECT_EQ(Api::Invoke_o_scalbln(-4.0, -2).value(), -1.0);
        CheckZero(Api::Invoke_o_scalbln(-0.0, 4).value(), true);
        EXPECT_EQ(Api::Invoke_o_scalbln(std::numeric_limits<double>::infinity(), -2).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!scalbln");
        EXPECT_EQ(Api::Invokescalbln(1.5, 3).value(), 12.0);
        EXPECT_EQ(Api::Invokescalbln(-4.0, -2).value(), -1.0);
        CheckZero(Api::Invokescalbln(-0.0, 4).value(), true);
        EXPECT_EQ(Api::Invokescalbln(std::numeric_limits<double>::infinity(), -2).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_scalblnl");
        EXPECT_EQ(Api::Invoke_o_scalblnl(1.5, 3).value(), 12.0);
        EXPECT_EQ(Api::Invoke_o_scalblnl(-4.0, -2).value(), -1.0);
        CheckZero(Api::Invoke_o_scalblnl(-0.0, 4).value(), true);
        EXPECT_EQ(Api::Invoke_o_scalblnl(std::numeric_limits<double>::infinity(), -2).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!scalblnl");
        EXPECT_EQ(Api::Invokescalblnl(1.5, 3).value(), 12.0);
        EXPECT_EQ(Api::Invokescalblnl(-4.0, -2).value(), -1.0);
        CheckZero(Api::Invokescalblnl(-0.0, 4).value(), true);
        EXPECT_EQ(Api::Invokescalblnl(std::numeric_limits<double>::infinity(), -2).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_scalbn");
        EXPECT_EQ(Api::Invoke_o_scalbn(1.5, 3).value(), 12.0);
        EXPECT_EQ(Api::Invoke_o_scalbn(-4.0, -2).value(), -1.0);
        CheckZero(Api::Invoke_o_scalbn(-0.0, 4).value(), true);
        EXPECT_EQ(Api::Invoke_o_scalbn(std::numeric_limits<double>::infinity(), -2).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!scalbn");
        EXPECT_EQ(Api::Invokescalbn(1.5, 3).value(), 12.0);
        EXPECT_EQ(Api::Invokescalbn(-4.0, -2).value(), -1.0);
        CheckZero(Api::Invokescalbn(-0.0, 4).value(), true);
        EXPECT_EQ(Api::Invokescalbn(std::numeric_limits<double>::infinity(), -2).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_scalbnl");
        EXPECT_EQ(Api::Invoke_o_scalbnl(1.5, 3).value(), 12.0);
        EXPECT_EQ(Api::Invoke_o_scalbnl(-4.0, -2).value(), -1.0);
        CheckZero(Api::Invoke_o_scalbnl(-0.0, 4).value(), true);
        EXPECT_EQ(Api::Invoke_o_scalbnl(std::numeric_limits<double>::infinity(), -2).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!scalbnl");
        EXPECT_EQ(Api::Invokescalbnl(1.5, 3).value(), 12.0);
        EXPECT_EQ(Api::Invokescalbnl(-4.0, -2).value(), -1.0);
        CheckZero(Api::Invokescalbnl(-0.0, 4).value(), true);
        EXPECT_EQ(Api::Invokescalbnl(std::numeric_limits<double>::infinity(), -2).value(), std::numeric_limits<double>::infinity());
    }
}

TEST(Func_Arguments_UcrtMath, DoubleUnary)
{
    FloatingState floatingState;
    {
        SCOPED_TRACE("ucrtbase!_chgsign");
        EXPECT_EQ(Api::Invoke_chgsign(-2.25).value(), 2.25);
        CheckZero(Api::Invoke_chgsign(0.0).value(), true);
        CheckZero(Api::Invoke_chgsign(-0.0).value(), false);
        EXPECT_EQ(Api::Invoke_chgsign(-std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_logb");
        EXPECT_EQ(Api::Invoke_logb(8.0).value(), 3.0);
        EXPECT_EQ(Api::Invoke_logb(-0.25).value(), -2.0);
        CheckZero(Api::Invoke_logb(1.5).value(), false);
        EXPECT_EQ(Api::Invoke_logb(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o__logb");
        EXPECT_EQ(Api::Invoke_o_logb(8.0).value(), 3.0);
        EXPECT_EQ(Api::Invoke_o_logb(-0.25).value(), -2.0);
        CheckZero(Api::Invoke_o_logb(1.5).value(), false);
        EXPECT_EQ(Api::Invoke_o_logb(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_asinh");
        CheckZero(Api::Invoke_o_asinh(0.0).value(), false);
        CheckTranscendental(Api::Invoke_o_asinh(0.5).value(), 0.48121182505960347);
        CheckZero(Api::Invoke_o_asinh(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_asinh(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_EQ(Api::Invoke_o_asinh(-std::numeric_limits<double>::infinity()).value(), -std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!asinh");
        CheckZero(Api::Invokeasinh(0.0).value(), false);
        CheckTranscendental(Api::Invokeasinh(0.5).value(), 0.48121182505960347);
        CheckZero(Api::Invokeasinh(-0.0).value(), true);
        EXPECT_EQ(Api::Invokeasinh(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_EQ(Api::Invokeasinh(-std::numeric_limits<double>::infinity()).value(), -std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_asinhl");
        CheckZero(Api::Invoke_o_asinhl(0.0).value(), false);
        CheckTranscendental(Api::Invoke_o_asinhl(0.5).value(), 0.48121182505960347);
        CheckZero(Api::Invoke_o_asinhl(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_asinhl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_EQ(Api::Invoke_o_asinhl(-std::numeric_limits<double>::infinity()).value(), -std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!asinhl");
        CheckZero(Api::Invokeasinhl(0.0).value(), false);
        CheckTranscendental(Api::Invokeasinhl(0.5).value(), 0.48121182505960347);
        CheckZero(Api::Invokeasinhl(-0.0).value(), true);
        EXPECT_EQ(Api::Invokeasinhl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_EQ(Api::Invokeasinhl(-std::numeric_limits<double>::infinity()).value(), -std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_atan");
        CheckZero(Api::Invoke_o_atan(0.0).value(), false);
        EXPECT_EQ(Api::Invoke_o_atan(-1.0).value(), -std::numbers::pi_v<double> / 4);
        EXPECT_EQ(Api::Invoke_o_atan(1.0).value(), std::numbers::pi_v<double> / 4);
        EXPECT_EQ(Api::Invoke_o_atan(std::numeric_limits<double>::infinity()).value(), std::numbers::pi_v<double> / 2);
    }
    {
        SCOPED_TRACE("ucrtbase!atan");
        CheckZero(Api::Invokeatan(0.0).value(), false);
        EXPECT_EQ(Api::Invokeatan(-1.0).value(), -std::numbers::pi_v<double> / 4);
        EXPECT_EQ(Api::Invokeatan(1.0).value(), std::numbers::pi_v<double> / 4);
        EXPECT_EQ(Api::Invokeatan(std::numeric_limits<double>::infinity()).value(), std::numbers::pi_v<double> / 2);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_cbrt");
        EXPECT_EQ(Api::Invoke_o_cbrt(8.0).value(), 2.0);
        EXPECT_EQ(Api::Invoke_o_cbrt(-8.0).value(), -2.0);
        CheckZero(Api::Invoke_o_cbrt(0.0).value(), false);
        EXPECT_EQ(Api::Invoke_o_cbrt(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invoke_o_cbrt(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!cbrt");
        EXPECT_EQ(Api::Invokecbrt(8.0).value(), 2.0);
        EXPECT_EQ(Api::Invokecbrt(-8.0).value(), -2.0);
        CheckZero(Api::Invokecbrt(0.0).value(), false);
        EXPECT_EQ(Api::Invokecbrt(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invokecbrt(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!cbrtl");
        EXPECT_EQ(Api::Invokecbrtl(8.0).value(), 2.0);
        EXPECT_EQ(Api::Invokecbrtl(-8.0).value(), -2.0);
        CheckZero(Api::Invokecbrtl(0.0).value(), false);
        EXPECT_EQ(Api::Invokecbrtl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invokecbrtl(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_ceil");
        EXPECT_EQ(Api::Invoke_o_ceil(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invoke_o_ceil(1.75).value(), 2.0);
        EXPECT_EQ(Api::Invoke_o_ceil(2.5).value(), 3.0);
        CheckZero(Api::Invoke_o_ceil(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_ceil(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!ceil");
        EXPECT_EQ(Api::Invokeceil(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invokeceil(1.75).value(), 2.0);
        EXPECT_EQ(Api::Invokeceil(2.5).value(), 3.0);
        CheckZero(Api::Invokeceil(-0.0).value(), true);
        EXPECT_EQ(Api::Invokeceil(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_cos");
        EXPECT_EQ(Api::Invoke_o_cos(0.0).value(), 1.0);
        CheckTranscendental(Api::Invoke_o_cos(0.5).value(), 0.8775825618903728);
        EXPECT_EQ(Api::Invoke_o_cos(-0.0).value(), 1.0);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_cos(std::numeric_limits<double>::infinity()).value()));
        EXPECT_TRUE(std::isnan(Api::Invoke_o_cos(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!cos");
        EXPECT_EQ(Api::Invokecos(0.0).value(), 1.0);
        CheckTranscendental(Api::Invokecos(0.5).value(), 0.8775825618903728);
        EXPECT_EQ(Api::Invokecos(-0.0).value(), 1.0);
        EXPECT_TRUE(std::isnan(Api::Invokecos(std::numeric_limits<double>::infinity()).value()));
        EXPECT_TRUE(std::isnan(Api::Invokecos(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_cosh");
        EXPECT_EQ(Api::Invoke_o_cosh(0.0).value(), 1.0);
        CheckTranscendental(Api::Invoke_o_cosh(0.5).value(), 1.1276259652063807);
        EXPECT_EQ(Api::Invoke_o_cosh(-0.0).value(), 1.0);
        EXPECT_EQ(Api::Invoke_o_cosh(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invoke_o_cosh(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!cosh");
        EXPECT_EQ(Api::Invokecosh(0.0).value(), 1.0);
        CheckTranscendental(Api::Invokecosh(0.5).value(), 1.1276259652063807);
        EXPECT_EQ(Api::Invokecosh(-0.0).value(), 1.0);
        EXPECT_EQ(Api::Invokecosh(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invokecosh(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_erf");
        CheckZero(Api::Invoke_o_erf(0.0).value(), false);
        CheckTranscendental(Api::Invoke_o_erf(0.5).value(), 0.5204998778130465);
        CheckZero(Api::Invoke_o_erf(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_erf(std::numeric_limits<double>::infinity()).value(), 1.0);
        EXPECT_EQ(Api::Invoke_o_erf(-std::numeric_limits<double>::infinity()).value(), -1.0);
    }
    {
        SCOPED_TRACE("ucrtbase!erf");
        CheckZero(Api::Invokeerf(0.0).value(), false);
        CheckTranscendental(Api::Invokeerf(0.5).value(), 0.5204998778130465);
        CheckZero(Api::Invokeerf(-0.0).value(), true);
        EXPECT_EQ(Api::Invokeerf(std::numeric_limits<double>::infinity()).value(), 1.0);
        EXPECT_EQ(Api::Invokeerf(-std::numeric_limits<double>::infinity()).value(), -1.0);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_erfc");
        EXPECT_EQ(Api::Invoke_o_erfc(0.0).value(), 1.0);
        CheckTranscendental(Api::Invoke_o_erfc(0.5).value(), 0.4795001221869535);
        CheckZero(Api::Invoke_o_erfc(std::numeric_limits<double>::infinity()).value(), false);
        EXPECT_EQ(Api::Invoke_o_erfc(-std::numeric_limits<double>::infinity()).value(), 2.0);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_erfc(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!erfc");
        EXPECT_EQ(Api::Invokeerfc(0.0).value(), 1.0);
        CheckTranscendental(Api::Invokeerfc(0.5).value(), 0.4795001221869535);
        CheckZero(Api::Invokeerfc(std::numeric_limits<double>::infinity()).value(), false);
        EXPECT_EQ(Api::Invokeerfc(-std::numeric_limits<double>::infinity()).value(), 2.0);
        EXPECT_TRUE(std::isnan(Api::Invokeerfc(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_erfcl");
        EXPECT_EQ(Api::Invoke_o_erfcl(0.0).value(), 1.0);
        CheckTranscendental(Api::Invoke_o_erfcl(0.5).value(), 0.4795001221869535);
        CheckZero(Api::Invoke_o_erfcl(std::numeric_limits<double>::infinity()).value(), false);
        EXPECT_EQ(Api::Invoke_o_erfcl(-std::numeric_limits<double>::infinity()).value(), 2.0);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_erfcl(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!erfcl");
        EXPECT_EQ(Api::Invokeerfcl(0.0).value(), 1.0);
        CheckTranscendental(Api::Invokeerfcl(0.5).value(), 0.4795001221869535);
        CheckZero(Api::Invokeerfcl(std::numeric_limits<double>::infinity()).value(), false);
        EXPECT_EQ(Api::Invokeerfcl(-std::numeric_limits<double>::infinity()).value(), 2.0);
        EXPECT_TRUE(std::isnan(Api::Invokeerfcl(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_erfl");
        CheckZero(Api::Invoke_o_erfl(0.0).value(), false);
        CheckTranscendental(Api::Invoke_o_erfl(0.5).value(), 0.5204998778130465);
        CheckZero(Api::Invoke_o_erfl(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_erfl(std::numeric_limits<double>::infinity()).value(), 1.0);
        EXPECT_EQ(Api::Invoke_o_erfl(-std::numeric_limits<double>::infinity()).value(), -1.0);
    }
    {
        SCOPED_TRACE("ucrtbase!erfl");
        CheckZero(Api::Invokeerfl(0.0).value(), false);
        CheckTranscendental(Api::Invokeerfl(0.5).value(), 0.5204998778130465);
        CheckZero(Api::Invokeerfl(-0.0).value(), true);
        EXPECT_EQ(Api::Invokeerfl(std::numeric_limits<double>::infinity()).value(), 1.0);
        EXPECT_EQ(Api::Invokeerfl(-std::numeric_limits<double>::infinity()).value(), -1.0);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_exp");
        EXPECT_EQ(Api::Invoke_o_exp(0.0).value(), 1.0);
        CheckTranscendental(Api::Invoke_o_exp(0.5).value(), 1.6487212707001282);
        CheckZero(Api::Invoke_o_exp(-std::numeric_limits<double>::infinity()).value(), false);
        EXPECT_EQ(Api::Invoke_o_exp(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invoke_o_exp(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!exp");
        EXPECT_EQ(Api::Invokeexp(0.0).value(), 1.0);
        CheckTranscendental(Api::Invokeexp(0.5).value(), 1.6487212707001282);
        CheckZero(Api::Invokeexp(-std::numeric_limits<double>::infinity()).value(), false);
        EXPECT_EQ(Api::Invokeexp(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invokeexp(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_exp2");
        EXPECT_EQ(Api::Invoke_o_exp2(4.0).value(), 16.0);
        EXPECT_EQ(Api::Invoke_o_exp2(-3.0).value(), 0.125);
        EXPECT_EQ(Api::Invoke_o_exp2(0.0).value(), 1.0);
        CheckZero(Api::Invoke_o_exp2(-std::numeric_limits<double>::infinity()).value(), false);
    }
    {
        SCOPED_TRACE("ucrtbase!exp2");
        EXPECT_EQ(Api::Invokeexp2(4.0).value(), 16.0);
        EXPECT_EQ(Api::Invokeexp2(-3.0).value(), 0.125);
        EXPECT_EQ(Api::Invokeexp2(0.0).value(), 1.0);
        CheckZero(Api::Invokeexp2(-std::numeric_limits<double>::infinity()).value(), false);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_exp2l");
        EXPECT_EQ(Api::Invoke_o_exp2l(4.0).value(), 16.0);
        EXPECT_EQ(Api::Invoke_o_exp2l(-3.0).value(), 0.125);
        EXPECT_EQ(Api::Invoke_o_exp2l(0.0).value(), 1.0);
        CheckZero(Api::Invoke_o_exp2l(-std::numeric_limits<double>::infinity()).value(), false);
    }
    {
        SCOPED_TRACE("ucrtbase!exp2l");
        EXPECT_EQ(Api::Invokeexp2l(4.0).value(), 16.0);
        EXPECT_EQ(Api::Invokeexp2l(-3.0).value(), 0.125);
        EXPECT_EQ(Api::Invokeexp2l(0.0).value(), 1.0);
        CheckZero(Api::Invokeexp2l(-std::numeric_limits<double>::infinity()).value(), false);
    }
    {
        SCOPED_TRACE("ucrtbase!expm1");
        CheckZero(Api::Invokeexpm1(0.0).value(), false);
        CheckTranscendental(Api::Invokeexpm1(0.5).value(), 0.6487212707001282);
        CheckZero(Api::Invokeexpm1(-0.0).value(), true);
        EXPECT_EQ(Api::Invokeexpm1(-std::numeric_limits<double>::infinity()).value(), -1.0);
        EXPECT_EQ(Api::Invokeexpm1(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!expm1l");
        CheckZero(Api::Invokeexpm1l(0.0).value(), false);
        CheckTranscendental(Api::Invokeexpm1l(0.5).value(), 0.6487212707001282);
        CheckZero(Api::Invokeexpm1l(-0.0).value(), true);
        EXPECT_EQ(Api::Invokeexpm1l(-std::numeric_limits<double>::infinity()).value(), -1.0);
        EXPECT_EQ(Api::Invokeexpm1l(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_fabs");
        EXPECT_EQ(Api::Invoke_o_fabs(-7.25).value(), 7.25);
        CheckZero(Api::Invoke_o_fabs(-0.0).value(), false);
        EXPECT_EQ(Api::Invoke_o_fabs(-std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invoke_o_fabs(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!fabs");
        EXPECT_EQ(Api::Invokefabs(-7.25).value(), 7.25);
        CheckZero(Api::Invokefabs(-0.0).value(), false);
        EXPECT_EQ(Api::Invokefabs(-std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invokefabs(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_floor");
        EXPECT_EQ(Api::Invoke_o_floor(-2.25).value(), -3.0);
        EXPECT_EQ(Api::Invoke_o_floor(1.75).value(), 1.0);
        EXPECT_EQ(Api::Invoke_o_floor(2.5).value(), 2.0);
        CheckZero(Api::Invoke_o_floor(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_floor(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!floor");
        EXPECT_EQ(Api::Invokefloor(-2.25).value(), -3.0);
        EXPECT_EQ(Api::Invokefloor(1.75).value(), 1.0);
        EXPECT_EQ(Api::Invokefloor(2.5).value(), 2.0);
        CheckZero(Api::Invokefloor(-0.0).value(), true);
        EXPECT_EQ(Api::Invokefloor(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_lgamma");
        CheckZero(Api::Invoke_o_lgamma(1.0).value(), false);
        CheckZero(Api::Invoke_o_lgamma(2.0).value(), false);
        EXPECT_EQ(Api::Invoke_o_lgamma(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invoke_o_lgamma(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!lgamma");
        CheckZero(Api::Invokelgamma(1.0).value(), false);
        CheckZero(Api::Invokelgamma(2.0).value(), false);
        EXPECT_EQ(Api::Invokelgamma(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invokelgamma(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_lgammal");
        CheckZero(Api::Invoke_o_lgammal(1.0).value(), false);
        CheckZero(Api::Invoke_o_lgammal(2.0).value(), false);
        EXPECT_EQ(Api::Invoke_o_lgammal(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invoke_o_lgammal(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!lgammal");
        CheckZero(Api::Invokelgammal(1.0).value(), false);
        CheckZero(Api::Invokelgammal(2.0).value(), false);
        EXPECT_EQ(Api::Invokelgammal(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invokelgammal(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_logb");
        EXPECT_EQ(Api::Invoke_o_logb_Ord1590(8.0).value(), 3.0);
        EXPECT_EQ(Api::Invoke_o_logb_Ord1590(-0.25).value(), -2.0);
        CheckZero(Api::Invoke_o_logb_Ord1590(1.5).value(), false);
        EXPECT_EQ(Api::Invoke_o_logb_Ord1590(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!logb");
        EXPECT_EQ(Api::Invokelogb(8.0).value(), 3.0);
        EXPECT_EQ(Api::Invokelogb(-0.25).value(), -2.0);
        CheckZero(Api::Invokelogb(1.5).value(), false);
        EXPECT_EQ(Api::Invokelogb(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_logbl");
        EXPECT_EQ(Api::Invoke_o_logbl(8.0).value(), 3.0);
        EXPECT_EQ(Api::Invoke_o_logbl(-0.25).value(), -2.0);
        CheckZero(Api::Invoke_o_logbl(1.5).value(), false);
        EXPECT_EQ(Api::Invoke_o_logbl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!logbl");
        EXPECT_EQ(Api::Invokelogbl(8.0).value(), 3.0);
        EXPECT_EQ(Api::Invokelogbl(-0.25).value(), -2.0);
        CheckZero(Api::Invokelogbl(1.5).value(), false);
        EXPECT_EQ(Api::Invokelogbl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_nearbyint");
        EXPECT_EQ(Api::Invoke_o_nearbyint(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invoke_o_nearbyint(1.75).value(), 2.0);
        EXPECT_EQ(Api::Invoke_o_nearbyint(2.5).value(), 2.0);
        CheckZero(Api::Invoke_o_nearbyint(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_nearbyint(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!nearbyint");
        EXPECT_EQ(Api::Invokenearbyint(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invokenearbyint(1.75).value(), 2.0);
        EXPECT_EQ(Api::Invokenearbyint(2.5).value(), 2.0);
        CheckZero(Api::Invokenearbyint(-0.0).value(), true);
        EXPECT_EQ(Api::Invokenearbyint(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_nearbyintl");
        EXPECT_EQ(Api::Invoke_o_nearbyintl(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invoke_o_nearbyintl(1.75).value(), 2.0);
        EXPECT_EQ(Api::Invoke_o_nearbyintl(2.5).value(), 2.0);
        CheckZero(Api::Invoke_o_nearbyintl(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_nearbyintl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!nearbyintl");
        EXPECT_EQ(Api::Invokenearbyintl(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invokenearbyintl(1.75).value(), 2.0);
        EXPECT_EQ(Api::Invokenearbyintl(2.5).value(), 2.0);
        CheckZero(Api::Invokenearbyintl(-0.0).value(), true);
        EXPECT_EQ(Api::Invokenearbyintl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_rint");
        EXPECT_EQ(Api::Invoke_o_rint(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invoke_o_rint(1.75).value(), 2.0);
        EXPECT_EQ(Api::Invoke_o_rint(2.5).value(), 2.0);
        CheckZero(Api::Invoke_o_rint(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_rint(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!rint");
        EXPECT_EQ(Api::Invokerint(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invokerint(1.75).value(), 2.0);
        EXPECT_EQ(Api::Invokerint(2.5).value(), 2.0);
        CheckZero(Api::Invokerint(-0.0).value(), true);
        EXPECT_EQ(Api::Invokerint(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_rintl");
        EXPECT_EQ(Api::Invoke_o_rintl(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invoke_o_rintl(1.75).value(), 2.0);
        EXPECT_EQ(Api::Invoke_o_rintl(2.5).value(), 2.0);
        CheckZero(Api::Invoke_o_rintl(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_rintl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!rintl");
        EXPECT_EQ(Api::Invokerintl(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invokerintl(1.75).value(), 2.0);
        EXPECT_EQ(Api::Invokerintl(2.5).value(), 2.0);
        CheckZero(Api::Invokerintl(-0.0).value(), true);
        EXPECT_EQ(Api::Invokerintl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_round");
        EXPECT_EQ(Api::Invoke_o_round(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invoke_o_round(1.75).value(), 2.0);
        EXPECT_EQ(Api::Invoke_o_round(2.5).value(), 3.0);
        CheckZero(Api::Invoke_o_round(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_round(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!round");
        EXPECT_EQ(Api::Invokeround(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invokeround(1.75).value(), 2.0);
        EXPECT_EQ(Api::Invokeround(2.5).value(), 3.0);
        CheckZero(Api::Invokeround(-0.0).value(), true);
        EXPECT_EQ(Api::Invokeround(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_roundl");
        EXPECT_EQ(Api::Invoke_o_roundl(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invoke_o_roundl(1.75).value(), 2.0);
        EXPECT_EQ(Api::Invoke_o_roundl(2.5).value(), 3.0);
        CheckZero(Api::Invoke_o_roundl(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_roundl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!roundl");
        EXPECT_EQ(Api::Invokeroundl(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invokeroundl(1.75).value(), 2.0);
        EXPECT_EQ(Api::Invokeroundl(2.5).value(), 3.0);
        CheckZero(Api::Invokeroundl(-0.0).value(), true);
        EXPECT_EQ(Api::Invokeroundl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_sin");
        CheckZero(Api::Invoke_o_sin(0.0).value(), false);
        CheckTranscendental(Api::Invoke_o_sin(0.5).value(), 0.479425538604203);
        CheckZero(Api::Invoke_o_sin(-0.0).value(), true);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_sin(std::numeric_limits<double>::infinity()).value()));
        EXPECT_TRUE(std::isnan(Api::Invoke_o_sin(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!sin");
        CheckZero(Api::Invokesin(0.0).value(), false);
        CheckTranscendental(Api::Invokesin(0.5).value(), 0.479425538604203);
        CheckZero(Api::Invokesin(-0.0).value(), true);
        EXPECT_TRUE(std::isnan(Api::Invokesin(std::numeric_limits<double>::infinity()).value()));
        EXPECT_TRUE(std::isnan(Api::Invokesin(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_sinh");
        CheckZero(Api::Invoke_o_sinh(0.0).value(), false);
        CheckTranscendental(Api::Invoke_o_sinh(0.5).value(), 0.5210953054937474);
        CheckZero(Api::Invoke_o_sinh(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_sinh(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invoke_o_sinh(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!sinh");
        CheckZero(Api::Invokesinh(0.0).value(), false);
        CheckTranscendental(Api::Invokesinh(0.5).value(), 0.5210953054937474);
        CheckZero(Api::Invokesinh(-0.0).value(), true);
        EXPECT_EQ(Api::Invokesinh(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invokesinh(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_tan");
        CheckZero(Api::Invoke_o_tan(0.0).value(), false);
        CheckTranscendental(Api::Invoke_o_tan(0.5).value(), 0.5463024898437905);
        CheckZero(Api::Invoke_o_tan(-0.0).value(), true);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_tan(std::numeric_limits<double>::infinity()).value()));
        EXPECT_TRUE(std::isnan(Api::Invoke_o_tan(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!tan");
        CheckZero(Api::Invoketan(0.0).value(), false);
        CheckTranscendental(Api::Invoketan(0.5).value(), 0.5463024898437905);
        CheckZero(Api::Invoketan(-0.0).value(), true);
        EXPECT_TRUE(std::isnan(Api::Invoketan(std::numeric_limits<double>::infinity()).value()));
        EXPECT_TRUE(std::isnan(Api::Invoketan(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_tanh");
        CheckZero(Api::Invoke_o_tanh(0.0).value(), false);
        CheckTranscendental(Api::Invoke_o_tanh(0.5).value(), 0.46211715726000974);
        CheckZero(Api::Invoke_o_tanh(-0.0).value(), true);
        EXPECT_EQ(Api::Invoke_o_tanh(std::numeric_limits<double>::infinity()).value(), 1.0);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_tanh(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!tanh");
        CheckZero(Api::Invoketanh(0.0).value(), false);
        CheckTranscendental(Api::Invoketanh(0.5).value(), 0.46211715726000974);
        CheckZero(Api::Invoketanh(-0.0).value(), true);
        EXPECT_EQ(Api::Invoketanh(std::numeric_limits<double>::infinity()).value(), 1.0);
        EXPECT_TRUE(std::isnan(Api::Invoketanh(std::numeric_limits<double>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_tgamma");
        EXPECT_EQ(Api::Invoke_o_tgamma(1.0).value(), 1.0);
        EXPECT_EQ(Api::Invoke_o_tgamma(4.0).value(), 6.0);
        EXPECT_EQ(Api::Invoke_o_tgamma(5.0).value(), 24.0);
        EXPECT_EQ(Api::Invoke_o_tgamma(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!tgamma");
        EXPECT_EQ(Api::Invoketgamma(1.0).value(), 1.0);
        EXPECT_EQ(Api::Invoketgamma(4.0).value(), 6.0);
        EXPECT_EQ(Api::Invoketgamma(5.0).value(), 24.0);
        EXPECT_EQ(Api::Invoketgamma(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_tgammal");
        EXPECT_EQ(Api::Invoke_o_tgammal(1.0).value(), 1.0);
        EXPECT_EQ(Api::Invoke_o_tgammal(4.0).value(), 6.0);
        EXPECT_EQ(Api::Invoke_o_tgammal(5.0).value(), 24.0);
        EXPECT_EQ(Api::Invoke_o_tgammal(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!tgammal");
        EXPECT_EQ(Api::Invoketgammal(1.0).value(), 1.0);
        EXPECT_EQ(Api::Invoketgammal(4.0).value(), 6.0);
        EXPECT_EQ(Api::Invoketgammal(5.0).value(), 24.0);
        EXPECT_EQ(Api::Invoketgammal(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!trunc");
        EXPECT_EQ(Api::Invoketrunc(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invoketrunc(1.75).value(), 1.0);
        EXPECT_EQ(Api::Invoketrunc(2.5).value(), 2.0);
        CheckZero(Api::Invoketrunc(-0.0).value(), true);
        EXPECT_EQ(Api::Invoketrunc(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!truncl");
        EXPECT_EQ(Api::Invoketruncl(-2.25).value(), -2.0);
        EXPECT_EQ(Api::Invoketruncl(1.75).value(), 1.0);
        EXPECT_EQ(Api::Invoketruncl(2.5).value(), 2.0);
        CheckZero(Api::Invoketruncl(-0.0).value(), true);
        EXPECT_EQ(Api::Invoketruncl(std::numeric_limits<double>::infinity()).value(), std::numeric_limits<double>::infinity());
    }
}

TEST(Func_Arguments_UcrtMath, FractionsExponentsAndQuotients)
{
    FloatingState floatingState;
    {
        SCOPED_TRACE("ucrtbase!_o_frexp");
        std::int32_t part0 = 97;
        EXPECT_EQ(Api::Invoke_o_frexp(12.0, &part0).value(), 0.75);
        EXPECT_EQ(part0, 4);
        std::int32_t part1 = 97;
        EXPECT_EQ(Api::Invoke_o_frexp(-0.25, &part1).value(), -0.5);
        EXPECT_EQ(part1, -1);
        std::int32_t part2 = 97;
        CheckZero(Api::Invoke_o_frexp(0.0, &part2).value(), false);
        EXPECT_EQ(part2, 0);
    }
    {
        SCOPED_TRACE("ucrtbase!frexp");
        std::int32_t part0 = 97;
        EXPECT_EQ(Api::Invokefrexp(12.0, &part0).value(), 0.75);
        EXPECT_EQ(part0, 4);
        std::int32_t part1 = 97;
        EXPECT_EQ(Api::Invokefrexp(-0.25, &part1).value(), -0.5);
        EXPECT_EQ(part1, -1);
        std::int32_t part2 = 97;
        CheckZero(Api::Invokefrexp(0.0, &part2).value(), false);
        EXPECT_EQ(part2, 0);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_modf");
        double part0 = 97.0;
        EXPECT_EQ(Api::Invoke_o_modf(4.25, &part0).value(), 0.25);
        EXPECT_EQ(part0, 4.0);
        double part1 = 97.0;
        EXPECT_EQ(Api::Invoke_o_modf(-2.5, &part1).value(), -0.5);
        EXPECT_EQ(part1, -2.0);
        double part2 = 97.0;
        CheckZero(Api::Invoke_o_modf(-2.0, &part2).value(), true);
        EXPECT_EQ(part2, -2.0);
    }
    {
        SCOPED_TRACE("ucrtbase!modf");
        double part0 = 97.0;
        EXPECT_EQ(Api::Invokemodf(4.25, &part0).value(), 0.25);
        EXPECT_EQ(part0, 4.0);
        double part1 = 97.0;
        EXPECT_EQ(Api::Invokemodf(-2.5, &part1).value(), -0.5);
        EXPECT_EQ(part1, -2.0);
        double part2 = 97.0;
        CheckZero(Api::Invokemodf(-2.0, &part2).value(), true);
        EXPECT_EQ(part2, -2.0);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_modff");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_modff();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        float part0 = 97.0F;
        EXPECT_EQ(Api::Invoke_o_modff(4.25F, &part0).value(), 0.25F);
        EXPECT_EQ(part0, 4.0F);
        float part1 = 97.0F;
        EXPECT_EQ(Api::Invoke_o_modff(-2.5F, &part1).value(), -0.5F);
        EXPECT_EQ(part1, -2.0F);
        float part2 = 97.0F;
        CheckZero(Api::Invoke_o_modff(-2.0F, &part2).value(), true);
        EXPECT_EQ(part2, -2.0F);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!modff");
        #if defined(_M_IX86)
        const auto missing = Api::Resolvemodff();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        float part0 = 97.0F;
        EXPECT_EQ(Api::Invokemodff(4.25F, &part0).value(), 0.25F);
        EXPECT_EQ(part0, 4.0F);
        float part1 = 97.0F;
        EXPECT_EQ(Api::Invokemodff(-2.5F, &part1).value(), -0.5F);
        EXPECT_EQ(part1, -2.0F);
        float part2 = 97.0F;
        CheckZero(Api::Invokemodff(-2.0F, &part2).value(), true);
        EXPECT_EQ(part2, -2.0F);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_remquo");
        std::int32_t part0 = 97;
        EXPECT_EQ(Api::Invoke_o_remquo(7.0, 4.0, &part0).value(), -1.0);
        EXPECT_EQ(part0, 2);
        std::int32_t part1 = 97;
        EXPECT_EQ(Api::Invoke_o_remquo(-7.0, 4.0, &part1).value(), 1.0);
        EXPECT_EQ(part1, -2);
        std::int32_t part2 = 97;
        EXPECT_EQ(Api::Invoke_o_remquo(6.0, 4.0, &part2).value(), -2.0);
        EXPECT_EQ(part2, 2);
    }
    {
        SCOPED_TRACE("ucrtbase!remquo");
        std::int32_t part0 = 97;
        EXPECT_EQ(Api::Invokeremquo(7.0, 4.0, &part0).value(), -1.0);
        EXPECT_EQ(part0, 2);
        std::int32_t part1 = 97;
        EXPECT_EQ(Api::Invokeremquo(-7.0, 4.0, &part1).value(), 1.0);
        EXPECT_EQ(part1, -2);
        std::int32_t part2 = 97;
        EXPECT_EQ(Api::Invokeremquo(6.0, 4.0, &part2).value(), -2.0);
        EXPECT_EQ(part2, 2);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_remquof");
        std::int32_t part0 = 97;
        EXPECT_EQ(Api::Invoke_o_remquof(7.0F, 4.0F, &part0).value(), -1.0F);
        EXPECT_EQ(part0, 2);
        std::int32_t part1 = 97;
        EXPECT_EQ(Api::Invoke_o_remquof(-7.0F, 4.0F, &part1).value(), 1.0F);
        EXPECT_EQ(part1, -2);
        std::int32_t part2 = 97;
        EXPECT_EQ(Api::Invoke_o_remquof(6.0F, 4.0F, &part2).value(), -2.0F);
        EXPECT_EQ(part2, 2);
    }
    {
        SCOPED_TRACE("ucrtbase!remquof");
        std::int32_t part0 = 97;
        EXPECT_EQ(Api::Invokeremquof(7.0F, 4.0F, &part0).value(), -1.0F);
        EXPECT_EQ(part0, 2);
        std::int32_t part1 = 97;
        EXPECT_EQ(Api::Invokeremquof(-7.0F, 4.0F, &part1).value(), 1.0F);
        EXPECT_EQ(part1, -2);
        std::int32_t part2 = 97;
        EXPECT_EQ(Api::Invokeremquof(6.0F, 4.0F, &part2).value(), -2.0F);
        EXPECT_EQ(part2, 2);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_remquol");
        std::int32_t part0 = 97;
        EXPECT_EQ(Api::Invoke_o_remquol(7.0, 4.0, &part0).value(), -1.0);
        EXPECT_EQ(part0, 2);
        std::int32_t part1 = 97;
        EXPECT_EQ(Api::Invoke_o_remquol(-7.0, 4.0, &part1).value(), 1.0);
        EXPECT_EQ(part1, -2);
        std::int32_t part2 = 97;
        EXPECT_EQ(Api::Invoke_o_remquol(6.0, 4.0, &part2).value(), -2.0);
        EXPECT_EQ(part2, 2);
    }
    {
        SCOPED_TRACE("ucrtbase!remquol");
        std::int32_t part0 = 97;
        EXPECT_EQ(Api::Invokeremquol(7.0, 4.0, &part0).value(), -1.0);
        EXPECT_EQ(part0, 2);
        std::int32_t part1 = 97;
        EXPECT_EQ(Api::Invokeremquol(-7.0, 4.0, &part1).value(), 1.0);
        EXPECT_EQ(part1, -2);
        std::int32_t part2 = 97;
        EXPECT_EQ(Api::Invokeremquol(6.0, 4.0, &part2).value(), -2.0);
        EXPECT_EQ(part2, 2);
    }
}

TEST(Func_Arguments_UcrtMath, QuietNaNs)
{
    FloatingState floatingState;
    {
        SCOPED_TRACE("ucrtbase!_o_nan");
        EXPECT_TRUE(std::isnan(Api::Invoke_o_nan("").value()));
        EXPECT_TRUE(std::isnan(Api::Invoke_o_nan("17").value()));
    }
    {
        SCOPED_TRACE("ucrtbase!nan");
        EXPECT_TRUE(std::isnan(Api::Invokenan("").value()));
        EXPECT_TRUE(std::isnan(Api::Invokenan("17").value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_nanf");
        EXPECT_TRUE(std::isnan(Api::Invoke_o_nanf("").value()));
        EXPECT_TRUE(std::isnan(Api::Invoke_o_nanf("17").value()));
    }
    {
        SCOPED_TRACE("ucrtbase!nanf");
        EXPECT_TRUE(std::isnan(Api::Invokenanf("").value()));
        EXPECT_TRUE(std::isnan(Api::Invokenanf("17").value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_nanl");
        EXPECT_TRUE(std::isnan(Api::Invoke_o_nanl("").value()));
        EXPECT_TRUE(std::isnan(Api::Invoke_o_nanl("17").value()));
    }
    {
        SCOPED_TRACE("ucrtbase!nanl");
        EXPECT_TRUE(std::isnan(Api::Invokenanl("").value()));
        EXPECT_TRUE(std::isnan(Api::Invokenanl("17").value()));
    }
}

TEST(Func_Arguments_UcrtMath, SingleMultiOperand)
{
    FloatingState floatingState;
    {
        SCOPED_TRACE("ucrtbase!_copysignf");
        EXPECT_EQ(Api::Invoke_copysignf(-2.25F, 3.0F).value(), 2.25F);
        EXPECT_EQ(Api::Invoke_copysignf(2.25F, -3.0F).value(), -2.25F);
        CheckZero(Api::Invoke_copysignf(0.0F, -1.0F).value(), true);
        EXPECT_EQ(Api::Invoke_copysignf(-std::numeric_limits<float>::infinity(), 0.0F).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_hypotf");
        EXPECT_EQ(Api::Invoke_hypotf(3.0F, 4.0F).value(), 5.0F);
        EXPECT_EQ(Api::Invoke_hypotf(-12.0F, 5.0F).value(), 13.0F);
        CheckZero(Api::Invoke_hypotf(0.0F, 0.0F).value(), false);
        EXPECT_EQ(Api::Invoke_hypotf(std::numeric_limits<float>::infinity(), 3.0F).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o__hypotf");
        EXPECT_EQ(Api::Invoke_o_hypotf(3.0F, 4.0F).value(), 5.0F);
        EXPECT_EQ(Api::Invoke_o_hypotf(-12.0F, 5.0F).value(), 13.0F);
        CheckZero(Api::Invoke_o_hypotf(0.0F, 0.0F).value(), false);
        EXPECT_EQ(Api::Invoke_o_hypotf(std::numeric_limits<float>::infinity(), 3.0F).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_nextafterf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_nextafterf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_nextafterf(1.0F, 2.0F).value(), std::bit_cast<float>(0x3F800001U));
        EXPECT_EQ(Api::Invoke_nextafterf(1.0F, 0.0F).value(), std::bit_cast<float>(0x3F7FFFFFU));
        EXPECT_EQ(Api::Invoke_nextafterf(4.0F, 4.0F).value(), 4.0F);
        EXPECT_TRUE(std::isnan(Api::Invoke_nextafterf(std::numeric_limits<float>::quiet_NaN(), 3.0F).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o__nextafterf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_nextafterf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_o_nextafterf(1.0F, 2.0F).value(), std::bit_cast<float>(0x3F800001U));
        EXPECT_EQ(Api::Invoke_o_nextafterf(1.0F, 0.0F).value(), std::bit_cast<float>(0x3F7FFFFFU));
        EXPECT_EQ(Api::Invoke_o_nextafterf(4.0F, 4.0F).value(), 4.0F);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_nextafterf(std::numeric_limits<float>::quiet_NaN(), 3.0F).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o__scalbf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_scalbf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_o_scalbf(1.5F, 3).value(), 12.0F);
        EXPECT_EQ(Api::Invoke_o_scalbf(-4.0F, -2).value(), -1.0F);
        CheckZero(Api::Invoke_o_scalbf(-0.0F, 4).value(), true);
        EXPECT_EQ(Api::Invoke_o_scalbf(std::numeric_limits<float>::infinity(), -2).value(), std::numeric_limits<float>::infinity());
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_scalbf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_scalbf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_scalbf(1.5F, 3).value(), 12.0F);
        EXPECT_EQ(Api::Invoke_scalbf(-4.0F, -2).value(), -1.0F);
        CheckZero(Api::Invoke_scalbf(-0.0F, 4).value(), true);
        EXPECT_EQ(Api::Invoke_scalbf(std::numeric_limits<float>::infinity(), -2).value(), std::numeric_limits<float>::infinity());
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_atan2f");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_atan2f();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invoke_o_atan2f(0.0F, 1.0F).value(), false);
        EXPECT_EQ(Api::Invoke_o_atan2f(1.0F, 0.0F).value(), std::numbers::pi_v<float> / 2);
        EXPECT_EQ(Api::Invoke_o_atan2f(-1.0F, 0.0F).value(), -std::numbers::pi_v<float> / 2);
        EXPECT_EQ(Api::Invoke_o_atan2f(0.0F, -1.0F).value(), std::numbers::pi_v<float>);
        EXPECT_EQ(Api::Invoke_o_atan2f(-1.0F, -1.0F).value(), -std::numbers::pi_v<float> * 3 / 4);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!atan2f");
        #if defined(_M_IX86)
        const auto missing = Api::Resolveatan2f();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invokeatan2f(0.0F, 1.0F).value(), false);
        EXPECT_EQ(Api::Invokeatan2f(1.0F, 0.0F).value(), std::numbers::pi_v<float> / 2);
        EXPECT_EQ(Api::Invokeatan2f(-1.0F, 0.0F).value(), -std::numbers::pi_v<float> / 2);
        EXPECT_EQ(Api::Invokeatan2f(0.0F, -1.0F).value(), std::numbers::pi_v<float>);
        EXPECT_EQ(Api::Invokeatan2f(-1.0F, -1.0F).value(), -std::numbers::pi_v<float> * 3 / 4);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!copysignf");
        EXPECT_EQ(Api::Invokecopysignf(-2.25F, 3.0F).value(), 2.25F);
        EXPECT_EQ(Api::Invokecopysignf(2.25F, -3.0F).value(), -2.25F);
        CheckZero(Api::Invokecopysignf(0.0F, -1.0F).value(), true);
        EXPECT_EQ(Api::Invokecopysignf(-std::numeric_limits<float>::infinity(), 0.0F).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!fdimf");
        EXPECT_EQ(Api::Invokefdimf(7.0F, 2.0F).value(), 5.0F);
        CheckZero(Api::Invokefdimf(2.0F, 7.0F).value(), false);
        EXPECT_EQ(Api::Invokefdimf(-2.0F, -7.0F).value(), 5.0F);
        EXPECT_TRUE(std::isnan(Api::Invokefdimf(std::numeric_limits<float>::quiet_NaN(), 2.0F).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_fmaf");
        EXPECT_EQ(Api::Invoke_o_fmaf(2.0F, 3.0F, 4.0F).value(), 10.0F);
        EXPECT_EQ(Api::Invoke_o_fmaf(-4.0F, 3.0F, 9.0F).value(), -3.0F);
        EXPECT_EQ(Api::Invoke_o_fmaf(0.0F, -8.0F, 5.0F).value(), 5.0F);
        EXPECT_EQ(Api::Invoke_o_fmaf(float{ 1 } + std::numeric_limits<float>::epsilon(), float{ 1 } - std::numeric_limits<float>::epsilon(), -1.0F).value(), -std::numeric_limits<float>::epsilon() * std::numeric_limits<float>::epsilon());
        EXPECT_TRUE(std::isnan(Api::Invoke_o_fmaf(std::numeric_limits<float>::infinity(), 0.0F, 1.0F).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!fmaf");
        EXPECT_EQ(Api::Invokefmaf(2.0F, 3.0F, 4.0F).value(), 10.0F);
        EXPECT_EQ(Api::Invokefmaf(-4.0F, 3.0F, 9.0F).value(), -3.0F);
        EXPECT_EQ(Api::Invokefmaf(0.0F, -8.0F, 5.0F).value(), 5.0F);
        EXPECT_EQ(Api::Invokefmaf(float{ 1 } + std::numeric_limits<float>::epsilon(), float{ 1 } - std::numeric_limits<float>::epsilon(), -1.0F).value(), -std::numeric_limits<float>::epsilon() * std::numeric_limits<float>::epsilon());
        EXPECT_TRUE(std::isnan(Api::Invokefmaf(std::numeric_limits<float>::infinity(), 0.0F, 1.0F).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!fmaxf");
        EXPECT_EQ(Api::Invokefmaxf(7.0F, 2.0F).value(), 7.0F);
        EXPECT_EQ(Api::Invokefmaxf(-4.0F, 4.0F).value(), 4.0F);
        EXPECT_EQ(Api::Invokefmaxf(std::numeric_limits<float>::quiet_NaN(), 9.0F).value(), 9.0F);
        EXPECT_EQ(Api::Invokefmaxf(-1.0F, std::numeric_limits<float>::quiet_NaN()).value(), -1.0F);
    }
    {
        SCOPED_TRACE("ucrtbase!fminf");
        EXPECT_EQ(Api::Invokefminf(7.0F, 2.0F).value(), 2.0F);
        EXPECT_EQ(Api::Invokefminf(-4.0F, 4.0F).value(), -4.0F);
        EXPECT_EQ(Api::Invokefminf(std::numeric_limits<float>::quiet_NaN(), 9.0F).value(), 9.0F);
        EXPECT_EQ(Api::Invokefminf(-1.0F, std::numeric_limits<float>::quiet_NaN()).value(), -1.0F);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_nextafterf");
        EXPECT_EQ(Api::Invoke_o_nextafterf_Ord1622(1.0F, 2.0F).value(), std::bit_cast<float>(0x3F800001U));
        EXPECT_EQ(Api::Invoke_o_nextafterf_Ord1622(1.0F, 0.0F).value(), std::bit_cast<float>(0x3F7FFFFFU));
        EXPECT_EQ(Api::Invoke_o_nextafterf_Ord1622(4.0F, 4.0F).value(), 4.0F);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_nextafterf_Ord1622(std::numeric_limits<float>::quiet_NaN(), 3.0F).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!nextafterf");
        EXPECT_EQ(Api::Invokenextafterf(1.0F, 2.0F).value(), std::bit_cast<float>(0x3F800001U));
        EXPECT_EQ(Api::Invokenextafterf(1.0F, 0.0F).value(), std::bit_cast<float>(0x3F7FFFFFU));
        EXPECT_EQ(Api::Invokenextafterf(4.0F, 4.0F).value(), 4.0F);
        EXPECT_TRUE(std::isnan(Api::Invokenextafterf(std::numeric_limits<float>::quiet_NaN(), 3.0F).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_nexttowardf");
        EXPECT_EQ(Api::Invoke_o_nexttowardf(1.0F, 2.0).value(), std::bit_cast<float>(0x3F800001U));
        EXPECT_EQ(Api::Invoke_o_nexttowardf(1.0F, 0.0).value(), std::bit_cast<float>(0x3F7FFFFFU));
        EXPECT_EQ(Api::Invoke_o_nexttowardf(4.0F, 4.0).value(), 4.0F);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_nexttowardf(std::numeric_limits<float>::quiet_NaN(), 3.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!nexttowardf");
        EXPECT_EQ(Api::Invokenexttowardf(1.0F, 2.0).value(), std::bit_cast<float>(0x3F800001U));
        EXPECT_EQ(Api::Invokenexttowardf(1.0F, 0.0).value(), std::bit_cast<float>(0x3F7FFFFFU));
        EXPECT_EQ(Api::Invokenexttowardf(4.0F, 4.0).value(), 4.0F);
        EXPECT_TRUE(std::isnan(Api::Invokenexttowardf(std::numeric_limits<float>::quiet_NaN(), 3.0).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_scalblnf");
        EXPECT_EQ(Api::Invoke_o_scalblnf(1.5F, 3).value(), 12.0F);
        EXPECT_EQ(Api::Invoke_o_scalblnf(-4.0F, -2).value(), -1.0F);
        CheckZero(Api::Invoke_o_scalblnf(-0.0F, 4).value(), true);
        EXPECT_EQ(Api::Invoke_o_scalblnf(std::numeric_limits<float>::infinity(), -2).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!scalblnf");
        EXPECT_EQ(Api::Invokescalblnf(1.5F, 3).value(), 12.0F);
        EXPECT_EQ(Api::Invokescalblnf(-4.0F, -2).value(), -1.0F);
        CheckZero(Api::Invokescalblnf(-0.0F, 4).value(), true);
        EXPECT_EQ(Api::Invokescalblnf(std::numeric_limits<float>::infinity(), -2).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_scalbnf");
        EXPECT_EQ(Api::Invoke_o_scalbnf(1.5F, 3).value(), 12.0F);
        EXPECT_EQ(Api::Invoke_o_scalbnf(-4.0F, -2).value(), -1.0F);
        CheckZero(Api::Invoke_o_scalbnf(-0.0F, 4).value(), true);
        EXPECT_EQ(Api::Invoke_o_scalbnf(std::numeric_limits<float>::infinity(), -2).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!scalbnf");
        EXPECT_EQ(Api::Invokescalbnf(1.5F, 3).value(), 12.0F);
        EXPECT_EQ(Api::Invokescalbnf(-4.0F, -2).value(), -1.0F);
        CheckZero(Api::Invokescalbnf(-0.0F, 4).value(), true);
        EXPECT_EQ(Api::Invokescalbnf(std::numeric_limits<float>::infinity(), -2).value(), std::numeric_limits<float>::infinity());
    }
}

TEST(Func_Arguments_UcrtMath, SingleUnary)
{
    FloatingState floatingState;
    {
        SCOPED_TRACE("ucrtbase!_chgsignf");
        EXPECT_EQ(Api::Invoke_chgsignf(-2.25F).value(), 2.25F);
        CheckZero(Api::Invoke_chgsignf(0.0F).value(), true);
        CheckZero(Api::Invoke_chgsignf(-0.0F).value(), false);
        EXPECT_EQ(Api::Invoke_chgsignf(-std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_logbf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_logbf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_logbf(8.0F).value(), 3.0F);
        EXPECT_EQ(Api::Invoke_logbf(-0.25F).value(), -2.0F);
        CheckZero(Api::Invoke_logbf(1.5F).value(), false);
        EXPECT_EQ(Api::Invoke_logbf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o__logbf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_logbf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_o_logbf(8.0F).value(), 3.0F);
        EXPECT_EQ(Api::Invoke_o_logbf(-0.25F).value(), -2.0F);
        CheckZero(Api::Invoke_o_logbf(1.5F).value(), false);
        EXPECT_EQ(Api::Invoke_o_logbf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_asinhf");
        CheckZero(Api::Invoke_o_asinhf(0.0F).value(), false);
        CheckTranscendental(Api::Invoke_o_asinhf(0.5F).value(), 0.48121182505960347F);
        CheckZero(Api::Invoke_o_asinhf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invoke_o_asinhf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        EXPECT_EQ(Api::Invoke_o_asinhf(-std::numeric_limits<float>::infinity()).value(), -std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!asinhf");
        CheckZero(Api::Invokeasinhf(0.0F).value(), false);
        CheckTranscendental(Api::Invokeasinhf(0.5F).value(), 0.48121182505960347F);
        CheckZero(Api::Invokeasinhf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invokeasinhf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        EXPECT_EQ(Api::Invokeasinhf(-std::numeric_limits<float>::infinity()).value(), -std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_atanf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_atanf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invoke_o_atanf(0.0F).value(), false);
        EXPECT_EQ(Api::Invoke_o_atanf(-1.0F).value(), -std::numbers::pi_v<float> / 4);
        EXPECT_EQ(Api::Invoke_o_atanf(1.0F).value(), std::numbers::pi_v<float> / 4);
        EXPECT_EQ(Api::Invoke_o_atanf(std::numeric_limits<float>::infinity()).value(), std::numbers::pi_v<float> / 2);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!atanf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolveatanf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invokeatanf(0.0F).value(), false);
        EXPECT_EQ(Api::Invokeatanf(-1.0F).value(), -std::numbers::pi_v<float> / 4);
        EXPECT_EQ(Api::Invokeatanf(1.0F).value(), std::numbers::pi_v<float> / 4);
        EXPECT_EQ(Api::Invokeatanf(std::numeric_limits<float>::infinity()).value(), std::numbers::pi_v<float> / 2);
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_cbrtf");
        EXPECT_EQ(Api::Invoke_o_cbrtf(8.0F).value(), 2.0F);
        EXPECT_EQ(Api::Invoke_o_cbrtf(-8.0F).value(), -2.0F);
        CheckZero(Api::Invoke_o_cbrtf(0.0F).value(), false);
        EXPECT_EQ(Api::Invoke_o_cbrtf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invoke_o_cbrtf(std::numeric_limits<float>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!cbrtf");
        EXPECT_EQ(Api::Invokecbrtf(8.0F).value(), 2.0F);
        EXPECT_EQ(Api::Invokecbrtf(-8.0F).value(), -2.0F);
        CheckZero(Api::Invokecbrtf(0.0F).value(), false);
        EXPECT_EQ(Api::Invokecbrtf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invokecbrtf(std::numeric_limits<float>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_ceilf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_ceilf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_o_ceilf(-2.25F).value(), -2.0F);
        EXPECT_EQ(Api::Invoke_o_ceilf(1.75F).value(), 2.0F);
        EXPECT_EQ(Api::Invoke_o_ceilf(2.5F).value(), 3.0F);
        CheckZero(Api::Invoke_o_ceilf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invoke_o_ceilf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!ceilf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolveceilf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invokeceilf(-2.25F).value(), -2.0F);
        EXPECT_EQ(Api::Invokeceilf(1.75F).value(), 2.0F);
        EXPECT_EQ(Api::Invokeceilf(2.5F).value(), 3.0F);
        CheckZero(Api::Invokeceilf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invokeceilf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_cosf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_cosf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_o_cosf(0.0F).value(), 1.0F);
        CheckTranscendental(Api::Invoke_o_cosf(0.5F).value(), 0.8775825618903728F);
        EXPECT_EQ(Api::Invoke_o_cosf(-0.0F).value(), 1.0F);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_cosf(std::numeric_limits<float>::infinity()).value()));
        EXPECT_TRUE(std::isnan(Api::Invoke_o_cosf(std::numeric_limits<float>::quiet_NaN()).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!cosf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolvecosf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invokecosf(0.0F).value(), 1.0F);
        CheckTranscendental(Api::Invokecosf(0.5F).value(), 0.8775825618903728F);
        EXPECT_EQ(Api::Invokecosf(-0.0F).value(), 1.0F);
        EXPECT_TRUE(std::isnan(Api::Invokecosf(std::numeric_limits<float>::infinity()).value()));
        EXPECT_TRUE(std::isnan(Api::Invokecosf(std::numeric_limits<float>::quiet_NaN()).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_coshf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_coshf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_o_coshf(0.0F).value(), 1.0F);
        CheckTranscendental(Api::Invoke_o_coshf(0.5F).value(), 1.1276259652063807F);
        EXPECT_EQ(Api::Invoke_o_coshf(-0.0F).value(), 1.0F);
        EXPECT_EQ(Api::Invoke_o_coshf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invoke_o_coshf(std::numeric_limits<float>::quiet_NaN()).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!coshf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolvecoshf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invokecoshf(0.0F).value(), 1.0F);
        CheckTranscendental(Api::Invokecoshf(0.5F).value(), 1.1276259652063807F);
        EXPECT_EQ(Api::Invokecoshf(-0.0F).value(), 1.0F);
        EXPECT_EQ(Api::Invokecoshf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invokecoshf(std::numeric_limits<float>::quiet_NaN()).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_erfcf");
        EXPECT_EQ(Api::Invoke_o_erfcf(0.0F).value(), 1.0F);
        CheckTranscendental(Api::Invoke_o_erfcf(0.5F).value(), 0.4795001221869535F);
        CheckZero(Api::Invoke_o_erfcf(std::numeric_limits<float>::infinity()).value(), false);
        EXPECT_EQ(Api::Invoke_o_erfcf(-std::numeric_limits<float>::infinity()).value(), 2.0F);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_erfcf(std::numeric_limits<float>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!erfcf");
        EXPECT_EQ(Api::Invokeerfcf(0.0F).value(), 1.0F);
        CheckTranscendental(Api::Invokeerfcf(0.5F).value(), 0.4795001221869535F);
        CheckZero(Api::Invokeerfcf(std::numeric_limits<float>::infinity()).value(), false);
        EXPECT_EQ(Api::Invokeerfcf(-std::numeric_limits<float>::infinity()).value(), 2.0F);
        EXPECT_TRUE(std::isnan(Api::Invokeerfcf(std::numeric_limits<float>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_erff");
        CheckZero(Api::Invoke_o_erff(0.0F).value(), false);
        CheckTranscendental(Api::Invoke_o_erff(0.5F).value(), 0.5204998778130465F);
        CheckZero(Api::Invoke_o_erff(-0.0F).value(), true);
        EXPECT_EQ(Api::Invoke_o_erff(std::numeric_limits<float>::infinity()).value(), 1.0F);
        EXPECT_EQ(Api::Invoke_o_erff(-std::numeric_limits<float>::infinity()).value(), -1.0F);
    }
    {
        SCOPED_TRACE("ucrtbase!erff");
        CheckZero(Api::Invokeerff(0.0F).value(), false);
        CheckTranscendental(Api::Invokeerff(0.5F).value(), 0.5204998778130465F);
        CheckZero(Api::Invokeerff(-0.0F).value(), true);
        EXPECT_EQ(Api::Invokeerff(std::numeric_limits<float>::infinity()).value(), 1.0F);
        EXPECT_EQ(Api::Invokeerff(-std::numeric_limits<float>::infinity()).value(), -1.0F);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_exp2f");
        EXPECT_EQ(Api::Invoke_o_exp2f(4.0F).value(), 16.0F);
        EXPECT_EQ(Api::Invoke_o_exp2f(-3.0F).value(), 0.125F);
        EXPECT_EQ(Api::Invoke_o_exp2f(0.0F).value(), 1.0F);
        CheckZero(Api::Invoke_o_exp2f(-std::numeric_limits<float>::infinity()).value(), false);
    }
    {
        SCOPED_TRACE("ucrtbase!exp2f");
        EXPECT_EQ(Api::Invokeexp2f(4.0F).value(), 16.0F);
        EXPECT_EQ(Api::Invokeexp2f(-3.0F).value(), 0.125F);
        EXPECT_EQ(Api::Invokeexp2f(0.0F).value(), 1.0F);
        CheckZero(Api::Invokeexp2f(-std::numeric_limits<float>::infinity()).value(), false);
    }
    {
        SCOPED_TRACE("ucrtbase!_o_expf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_expf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_o_expf(0.0F).value(), 1.0F);
        CheckTranscendental(Api::Invoke_o_expf(0.5F).value(), 1.6487212707001282F);
        CheckZero(Api::Invoke_o_expf(-std::numeric_limits<float>::infinity()).value(), false);
        EXPECT_EQ(Api::Invoke_o_expf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invoke_o_expf(std::numeric_limits<float>::quiet_NaN()).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!expf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolveexpf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invokeexpf(0.0F).value(), 1.0F);
        CheckTranscendental(Api::Invokeexpf(0.5F).value(), 1.6487212707001282F);
        CheckZero(Api::Invokeexpf(-std::numeric_limits<float>::infinity()).value(), false);
        EXPECT_EQ(Api::Invokeexpf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invokeexpf(std::numeric_limits<float>::quiet_NaN()).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!expm1f");
        CheckZero(Api::Invokeexpm1f(0.0F).value(), false);
        CheckTranscendental(Api::Invokeexpm1f(0.5F).value(), 0.6487212707001282F);
        CheckZero(Api::Invokeexpm1f(-0.0F).value(), true);
        EXPECT_EQ(Api::Invokeexpm1f(-std::numeric_limits<float>::infinity()).value(), -1.0F);
        EXPECT_EQ(Api::Invokeexpm1f(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_floorf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_floorf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invoke_o_floorf(-2.25F).value(), -3.0F);
        EXPECT_EQ(Api::Invoke_o_floorf(1.75F).value(), 1.0F);
        EXPECT_EQ(Api::Invoke_o_floorf(2.5F).value(), 2.0F);
        CheckZero(Api::Invoke_o_floorf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invoke_o_floorf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!floorf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolvefloorf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        EXPECT_EQ(Api::Invokefloorf(-2.25F).value(), -3.0F);
        EXPECT_EQ(Api::Invokefloorf(1.75F).value(), 1.0F);
        EXPECT_EQ(Api::Invokefloorf(2.5F).value(), 2.0F);
        CheckZero(Api::Invokefloorf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invokefloorf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_lgammaf");
        CheckZero(Api::Invoke_o_lgammaf(1.0F).value(), false);
        CheckZero(Api::Invoke_o_lgammaf(2.0F).value(), false);
        EXPECT_EQ(Api::Invoke_o_lgammaf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invoke_o_lgammaf(std::numeric_limits<float>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!lgammaf");
        CheckZero(Api::Invokelgammaf(1.0F).value(), false);
        CheckZero(Api::Invokelgammaf(2.0F).value(), false);
        EXPECT_EQ(Api::Invokelgammaf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invokelgammaf(std::numeric_limits<float>::quiet_NaN()).value()));
    }
    {
        SCOPED_TRACE("ucrtbase!_o_logbf");
        EXPECT_EQ(Api::Invoke_o_logbf_Ord1591(8.0F).value(), 3.0F);
        EXPECT_EQ(Api::Invoke_o_logbf_Ord1591(-0.25F).value(), -2.0F);
        CheckZero(Api::Invoke_o_logbf_Ord1591(1.5F).value(), false);
        EXPECT_EQ(Api::Invoke_o_logbf_Ord1591(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!logbf");
        EXPECT_EQ(Api::Invokelogbf(8.0F).value(), 3.0F);
        EXPECT_EQ(Api::Invokelogbf(-0.25F).value(), -2.0F);
        CheckZero(Api::Invokelogbf(1.5F).value(), false);
        EXPECT_EQ(Api::Invokelogbf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_nearbyintf");
        EXPECT_EQ(Api::Invoke_o_nearbyintf(-2.25F).value(), -2.0F);
        EXPECT_EQ(Api::Invoke_o_nearbyintf(1.75F).value(), 2.0F);
        EXPECT_EQ(Api::Invoke_o_nearbyintf(2.5F).value(), 2.0F);
        CheckZero(Api::Invoke_o_nearbyintf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invoke_o_nearbyintf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!nearbyintf");
        EXPECT_EQ(Api::Invokenearbyintf(-2.25F).value(), -2.0F);
        EXPECT_EQ(Api::Invokenearbyintf(1.75F).value(), 2.0F);
        EXPECT_EQ(Api::Invokenearbyintf(2.5F).value(), 2.0F);
        CheckZero(Api::Invokenearbyintf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invokenearbyintf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_rintf");
        EXPECT_EQ(Api::Invoke_o_rintf(-2.25F).value(), -2.0F);
        EXPECT_EQ(Api::Invoke_o_rintf(1.75F).value(), 2.0F);
        EXPECT_EQ(Api::Invoke_o_rintf(2.5F).value(), 2.0F);
        CheckZero(Api::Invoke_o_rintf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invoke_o_rintf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!rintf");
        EXPECT_EQ(Api::Invokerintf(-2.25F).value(), -2.0F);
        EXPECT_EQ(Api::Invokerintf(1.75F).value(), 2.0F);
        EXPECT_EQ(Api::Invokerintf(2.5F).value(), 2.0F);
        CheckZero(Api::Invokerintf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invokerintf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_roundf");
        EXPECT_EQ(Api::Invoke_o_roundf(-2.25F).value(), -2.0F);
        EXPECT_EQ(Api::Invoke_o_roundf(1.75F).value(), 2.0F);
        EXPECT_EQ(Api::Invoke_o_roundf(2.5F).value(), 3.0F);
        CheckZero(Api::Invoke_o_roundf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invoke_o_roundf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!roundf");
        EXPECT_EQ(Api::Invokeroundf(-2.25F).value(), -2.0F);
        EXPECT_EQ(Api::Invokeroundf(1.75F).value(), 2.0F);
        EXPECT_EQ(Api::Invokeroundf(2.5F).value(), 3.0F);
        CheckZero(Api::Invokeroundf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invokeroundf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!_o_sinf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_sinf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invoke_o_sinf(0.0F).value(), false);
        CheckTranscendental(Api::Invoke_o_sinf(0.5F).value(), 0.479425538604203F);
        CheckZero(Api::Invoke_o_sinf(-0.0F).value(), true);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_sinf(std::numeric_limits<float>::infinity()).value()));
        EXPECT_TRUE(std::isnan(Api::Invoke_o_sinf(std::numeric_limits<float>::quiet_NaN()).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!sinf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolvesinf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invokesinf(0.0F).value(), false);
        CheckTranscendental(Api::Invokesinf(0.5F).value(), 0.479425538604203F);
        CheckZero(Api::Invokesinf(-0.0F).value(), true);
        EXPECT_TRUE(std::isnan(Api::Invokesinf(std::numeric_limits<float>::infinity()).value()));
        EXPECT_TRUE(std::isnan(Api::Invokesinf(std::numeric_limits<float>::quiet_NaN()).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_sinhf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_sinhf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invoke_o_sinhf(0.0F).value(), false);
        CheckTranscendental(Api::Invoke_o_sinhf(0.5F).value(), 0.5210953054937474F);
        CheckZero(Api::Invoke_o_sinhf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invoke_o_sinhf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invoke_o_sinhf(std::numeric_limits<float>::quiet_NaN()).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!sinhf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolvesinhf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invokesinhf(0.0F).value(), false);
        CheckTranscendental(Api::Invokesinhf(0.5F).value(), 0.5210953054937474F);
        CheckZero(Api::Invokesinhf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invokesinhf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
        EXPECT_TRUE(std::isnan(Api::Invokesinhf(std::numeric_limits<float>::quiet_NaN()).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_tanf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_tanf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invoke_o_tanf(0.0F).value(), false);
        CheckTranscendental(Api::Invoke_o_tanf(0.5F).value(), 0.5463024898437905F);
        CheckZero(Api::Invoke_o_tanf(-0.0F).value(), true);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_tanf(std::numeric_limits<float>::infinity()).value()));
        EXPECT_TRUE(std::isnan(Api::Invoke_o_tanf(std::numeric_limits<float>::quiet_NaN()).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!tanf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolvetanf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invoketanf(0.0F).value(), false);
        CheckTranscendental(Api::Invoketanf(0.5F).value(), 0.5463024898437905F);
        CheckZero(Api::Invoketanf(-0.0F).value(), true);
        EXPECT_TRUE(std::isnan(Api::Invoketanf(std::numeric_limits<float>::infinity()).value()));
        EXPECT_TRUE(std::isnan(Api::Invoketanf(std::numeric_limits<float>::quiet_NaN()).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_tanhf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolve_o_tanhf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invoke_o_tanhf(0.0F).value(), false);
        CheckTranscendental(Api::Invoke_o_tanhf(0.5F).value(), 0.46211715726000974F);
        CheckZero(Api::Invoke_o_tanhf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invoke_o_tanhf(std::numeric_limits<float>::infinity()).value(), 1.0F);
        EXPECT_TRUE(std::isnan(Api::Invoke_o_tanhf(std::numeric_limits<float>::quiet_NaN()).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!tanhf");
        #if defined(_M_IX86)
        const auto missing = Api::Resolvetanhf();
        ASSERT_FALSE(missing);
        EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        #else
        CheckZero(Api::Invoketanhf(0.0F).value(), false);
        CheckTranscendental(Api::Invoketanhf(0.5F).value(), 0.46211715726000974F);
        CheckZero(Api::Invoketanhf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invoketanhf(std::numeric_limits<float>::infinity()).value(), 1.0F);
        EXPECT_TRUE(std::isnan(Api::Invoketanhf(std::numeric_limits<float>::quiet_NaN()).value()));
        #endif
    }
    {
        SCOPED_TRACE("ucrtbase!_o_tgammaf");
        EXPECT_EQ(Api::Invoke_o_tgammaf(1.0F).value(), 1.0F);
        EXPECT_EQ(Api::Invoke_o_tgammaf(4.0F).value(), 6.0F);
        EXPECT_EQ(Api::Invoke_o_tgammaf(5.0F).value(), 24.0F);
        EXPECT_EQ(Api::Invoke_o_tgammaf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!tgammaf");
        EXPECT_EQ(Api::Invoketgammaf(1.0F).value(), 1.0F);
        EXPECT_EQ(Api::Invoketgammaf(4.0F).value(), 6.0F);
        EXPECT_EQ(Api::Invoketgammaf(5.0F).value(), 24.0F);
        EXPECT_EQ(Api::Invoketgammaf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
    }
    {
        SCOPED_TRACE("ucrtbase!truncf");
        EXPECT_EQ(Api::Invoketruncf(-2.25F).value(), -2.0F);
        EXPECT_EQ(Api::Invoketruncf(1.75F).value(), 1.0F);
        EXPECT_EQ(Api::Invoketruncf(2.5F).value(), 2.0F);
        CheckZero(Api::Invoketruncf(-0.0F).value(), true);
        EXPECT_EQ(Api::Invoketruncf(std::numeric_limits<float>::infinity()).value(), std::numeric_limits<float>::infinity());
    }
}

} // namespace
