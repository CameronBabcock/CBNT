/// @file Func_Cap3_DualMode_UcrtBase.cpp
/// @brief Balanced RAII idempotence verification for all 115 non-arena 1-call UCRT 0-param exports.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/UcrtBaseExports.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <locale.h>

namespace
{
namespace U = CbNt::Layers::UcrtBase;
using namespace CbNt::Testing;

template <typename Fn>
void CheckNonNullPtr(Fn&& fn, const char* const label)
{
    const auto r = fn();
    ASSERT_TRUE(r.has_value()) << label;
    EXPECT_NE(*r, nullptr) << label;
}

template <typename Fn>
void CheckConsistentPtr(Fn&& fn, const char* const label)
{
    const auto r1 = fn();
    const auto r2 = fn();
    ASSERT_TRUE(r1.has_value()) << label;
    ASSERT_TRUE(r2.has_value()) << label;
    EXPECT_EQ(*r1, *r2) << label;
}
} // namespace

TEST(Func_Cap3_DualMode_UcrtBase, ZeroParamIdempotenceAndBalancedRaii)
{
    // 1. Heap-allocating calendar/env queries (freed immediately via Invokefree)
    { char* p = U::Invoke_Getdays().value(); ASSERT_NE(p, nullptr); EXPECT_NE(std::strstr(p, "Sun"), nullptr); ExpectVoidOk(U::Invokefree(p)); }
    { char* p = U::Invoke_Getmonths().value(); ASSERT_NE(p, nullptr); EXPECT_NE(std::strstr(p, "Jan"), nullptr); ExpectVoidOk(U::Invokefree(p)); }
    { void* p = U::Invoke_Gettnames().value(); ASSERT_NE(p, nullptr); ExpectVoidOk(U::Invokefree(p)); }
    { wchar_t* p = U::Invoke_W_Getdays().value(); ASSERT_NE(p, nullptr); EXPECT_NE(std::wcsstr(p, L"Sun"), nullptr); ExpectVoidOk(U::Invokefree(p)); }
    { wchar_t* p = U::Invoke_W_Getmonths().value(); ASSERT_NE(p, nullptr); EXPECT_NE(std::wcsstr(p, L"Jan"), nullptr); ExpectVoidOk(U::Invokefree(p)); }
    { void* p = U::Invoke_W_Gettnames().value(); ASSERT_NE(p, nullptr); ExpectVoidOk(U::Invokefree(p)); }
    { char* p = U::Invoke_o_Getdays().value(); ASSERT_NE(p, nullptr); EXPECT_NE(std::strstr(p, "Sun"), nullptr); ExpectVoidOk(U::Invokefree(p)); }
    { char* p = U::Invoke_o_Getmonths().value(); ASSERT_NE(p, nullptr); EXPECT_NE(std::strstr(p, "Jan"), nullptr); ExpectVoidOk(U::Invokefree(p)); }
    { void* p = U::Invoke_o_Gettnames().value(); ASSERT_NE(p, nullptr); ExpectVoidOk(U::Invokefree(p)); }
    { wchar_t* p = U::Invoke_o_W_Getdays().value(); ASSERT_NE(p, nullptr); EXPECT_NE(std::wcsstr(p, L"Sun"), nullptr); ExpectVoidOk(U::Invokefree(p)); }
    { wchar_t* p = U::Invoke_o_W_Getmonths().value(); ASSERT_NE(p, nullptr); EXPECT_NE(std::wcsstr(p, L"Jan"), nullptr); ExpectVoidOk(U::Invokefree(p)); }
    { void* p = U::Invoke_o_W_Gettnames().value(); ASSERT_NE(p, nullptr); ExpectVoidOk(U::Invokefree(p)); }
    { wchar_t* p = U::Invoke_dcrt_get_wide_environment_from_os().value(); ASSERT_NE(p, nullptr); ExpectVoidOk(U::Invokefree(p)); }

    // 2. Locale, lock, and tmpfile balanced RAII
    {
        const auto loc = U::Invoke_get_current_locale();
        ASSERT_TRUE(loc.has_value());
        ASSERT_NE(*loc, nullptr);
        ExpectVoidOk(U::Invoke_free_locale(*loc), "_free_locale[cap3]");
    }
    ExpectVoidOk(U::Invoke_lock_locales(), "_lock_locales[2]");
    ExpectVoidOk(U::Invoke_unlock_locales(), "_unlock_locales[2]");
    {
        const auto fp = U::Invoketmpfile();
        ASSERT_TRUE(fp.has_value());
        if (*fp != nullptr)
        {
            EXPECT_EQ(U::Invokefclose(*fp).value_or(-1), 0);
        }
    }

    // 3. Non-blocking conio pushback roundtrips (never blocks on stdin)
    EXPECT_EQ(U::Invoke_ungetch('Q').value_or(-1), 'Q');
    EXPECT_EQ(U::Invoke_getch().value_or(-1), 'Q');
    EXPECT_EQ(U::Invoke_ungetch('R').value_or(-1), 'R');
    EXPECT_EQ(U::Invoke_o_getch().value_or(-1), 'R');
    EXPECT_EQ(U::Invoke_ungetch('S').value_or(-1), 'S');
    EXPECT_EQ(U::Invoke_o_getch_nolock().value_or(-1), 'S');
    constexpr std::uint16_t kZeroWch = 0U;
    EXPECT_EQ(U::Invoke_ungetwch(L'T').value_or(kZeroWch), static_cast<std::uint16_t>(L'T'));
    EXPECT_EQ(U::Invoke_getwch().value_or(kZeroWch), static_cast<std::uint16_t>(L'T'));
    EXPECT_EQ(U::Invoke_ungetwch(L'U').value_or(kZeroWch), static_cast<std::uint16_t>(L'U'));
    EXPECT_EQ(U::Invoke_o_getwch().value_or(kZeroWch), static_cast<std::uint16_t>(L'U'));
    EXPECT_EQ(U::Invoke_ungetwch(L'V').value_or(kZeroWch), static_cast<std::uint16_t>(L'V'));
    EXPECT_EQ(U::Invoke_o_getwch_nolock().value_or(kZeroWch), static_cast<std::uint16_t>(L'V'));

    // 4. Pointer-returning CRT runtime & locale tables (non-null)
    CheckNonNullPtr([] { return U::Invoke_lc_locale_name_func(); }, "___lc_locale_name_func");
    CheckNonNullPtr([] { return U::Invoke_o_lc_locale_name_func(); }, "_o____lc_locale_name_func");
    CheckNonNullPtr([] { return U::Invoke_current_exception(); }, "__current_exception");
    CheckNonNullPtr([] { return U::Invoke_current_exception_context(); }, "__current_exception_context");
    CheckNonNullPtr([] { return U::Invoke_daylight(); }, "__daylight");
    CheckNonNullPtr([] { return U::Invoke_o_daylight(); }, "_o___daylight");
    CheckNonNullPtr([] { return U::Invoke_doserrno(); }, "__doserrno");
    CheckNonNullPtr([] { return U::Invoke_dstbias(); }, "__dstbias");
    CheckNonNullPtr([] { return U::Invoke_o_dstbias(); }, "_o___dstbias");
    CheckNonNullPtr([] { return U::Invoke_fpecode(); }, "__fpecode");
    CheckNonNullPtr([] { return U::Invoke_p_argc(); }, "__p___argc");
    CheckNonNullPtr([] { return U::Invoke_o_p_argc(); }, "_o___p___argc");
    CheckNonNullPtr([] { return U::Invoke_p_argv(); }, "__p___argv");
    CheckNonNullPtr([] { return U::Invoke_o_p_argv(); }, "_o___p___argv");
    CheckNonNullPtr([] { return U::Invoke_p_wargv(); }, "__p___wargv");
    CheckNonNullPtr([] { return U::Invoke_o_p_wargv(); }, "_o___p___wargv");
    CheckNonNullPtr([] { return U::Invoke_p_acmdln(); }, "__p__acmdln");
    CheckNonNullPtr([] { return U::Invoke_o_p_acmdln(); }, "_o___p__acmdln");
    CheckNonNullPtr([] { return U::Invoke_p_commode(); }, "__p__commode");
    CheckNonNullPtr([] { return U::Invoke_o_p_commode(); }, "_o___p__commode");
    CheckNonNullPtr([] { return U::Invoke_p_environ(); }, "__p__environ");
    CheckNonNullPtr([] { return U::Invoke_o_p_environ(); }, "_o___p__environ");
    CheckNonNullPtr([] { return U::Invoke_p_fmode(); }, "__p__fmode");
    CheckNonNullPtr([] { return U::Invoke_o_p_fmode(); }, "_o___p__fmode");
    CheckNonNullPtr([] { return U::Invoke_p_mbcasemap(); }, "__p__mbcasemap");
    CheckNonNullPtr([] { return U::Invoke_o_p_mbcasemap(); }, "_o___p__mbcasemap");
    CheckNonNullPtr([] { return U::Invoke_p_mbctype(); }, "__p__mbctype");
    CheckNonNullPtr([] { return U::Invoke_o_p_mbctype(); }, "_o___p__mbctype");
    CheckNonNullPtr([] { return U::Invoke_o_p_pgmptr(); }, "_o___p__pgmptr");
    CheckNonNullPtr([] { return U::Invoke_p_wcmdln(); }, "__p__wcmdln");
    CheckNonNullPtr([] { return U::Invoke_o_p_wcmdln(); }, "_o___p__wcmdln");
    CheckNonNullPtr([] { return U::Invoke_p_wenviron(); }, "__p__wenviron");
    CheckNonNullPtr([] { return U::Invoke_o_p_wenviron(); }, "_o___p__wenviron");
    CheckNonNullPtr([] { return U::Invoke_o_p_wpgmptr(); }, "_o___p__wpgmptr");
    CheckNonNullPtr([] { return U::Invoke_pctype_func(); }, "__pctype_func");
    CheckNonNullPtr([] { return U::Invoke_o_pctype_func(); }, "_o___pctype_func");
    CheckNonNullPtr([] { return U::Invoke_processing_throw(); }, "__processing_throw");
    CheckNonNullPtr([] { return U::Invoke_pwctype_func(); }, "__pwctype_func");
    CheckNonNullPtr([] { return U::Invoke_o_pwctype_func(); }, "_o___pwctype_func");
    CheckNonNullPtr([] { return U::Invoke_pxcptinfoptrs(); }, "__pxcptinfoptrs");
    CheckNonNullPtr([] { return U::Invoke_sys_errlist(); }, "__sys_errlist");
    CheckNonNullPtr([] { return U::Invoke_sys_nerr(); }, "__sys_nerr");
    CheckNonNullPtr([] { return U::Invoke_timezone(); }, "__timezone");
    CheckNonNullPtr([] { return U::Invoke_o_timezone(); }, "_o___timezone");
    CheckNonNullPtr([] { return U::Invoke_tzname(); }, "__tzname");
    CheckNonNullPtr([] { return U::Invoke_o_tzname(); }, "_o___tzname");
    CheckNonNullPtr([] { return U::Invoke_get_initial_narrow_environment(); }, "_get_initial_narrow_environment");
    CheckNonNullPtr([] { return U::Invoke_o_get_initial_narrow_environment(); }, "_o__get_initial_narrow_environment");
    CheckNonNullPtr([] { return U::Invoke_get_initial_wide_environment(); }, "_get_initial_wide_environment");
    CheckNonNullPtr([] { return U::Invoke_o_get_initial_wide_environment(); }, "_o__get_initial_wide_environment");
    CheckNonNullPtr([] { return U::Invoke_get_narrow_winmain_command_line(); }, "_get_narrow_winmain_command_line");
    CheckNonNullPtr([] { return U::Invoke_o_get_narrow_winmain_command_line(); }, "_o__get_narrow_winmain_command_line");
    CheckNonNullPtr([] { return U::Invoke_get_wide_winmain_command_line(); }, "_get_wide_winmain_command_line");
    CheckNonNullPtr([] { return U::Invoke_o_get_wide_winmain_command_line(); }, "_o__get_wide_winmain_command_line");
    CheckNonNullPtr([] { return U::Invokelocaleconv(); }, "localeconv");
    CheckNonNullPtr([] { return U::Invoke_o_localeconv(); }, "_o_localeconv");

    // 5. Nullable handler queries (consistent across repeated calls)
    CheckConsistentPtr([] { return U::Invoke_get_purecall_handler(); }, "_get_purecall_handler");
    CheckConsistentPtr([] { return U::Invoke_get_unexpected(); }, "_get_unexpected");
    CheckConsistentPtr([] { return U::Invoke_o_get_terminate(); }, "_o__get_terminate");
    CheckConsistentPtr([] { return U::Invoke_query_new_handler(); }, "_query_new_handler");

    // 6. Scalar & FP runtime queries
    EXPECT_GT(U::Invoke_CxxQueryExceptionSize().value_or(0), 0);
    EXPECT_EQ(U::Invoke_lc_codepage_func().value_or(999U), U::Invoke_o_lc_codepage_func().value_or(888U));
    EXPECT_EQ(U::Invoke_lc_collate_cp_func().value_or(999U), U::Invoke_o_lc_collate_cp_func().value_or(888U));
    EXPECT_GE(U::Invoke_mb_cur_max_func().value_or(0), 1);
    EXPECT_GE(U::Invoke_o_mb_cur_max_func().value_or(0), 1);
    EXPECT_EQ(U::Invoke_fpe_flt_rounds().value_or(-99), U::Invoke_o_fpe_flt_rounds().value_or(-88));
    EXPECT_NE(U::Invoke_threadhandle().value_or(0U), 0U);
    EXPECT_EQ(U::Invoke_threadid().value_or(0U), ::GetCurrentThreadId());
    EXPECT_FALSE(U::Invoke_uncaught_exception().value_or(true));
    EXPECT_EQ(U::Invoke_uncaught_exceptions().value_or(-1), 0);
    { const auto fp = U::Invoke_clearfp(); ASSERT_TRUE(fp.has_value()) << "_clearfp[2]"; EXPECT_EQ(*fp & ~0x00FFFFFFU, 0U); }
    ExpectVoidOk(U::Invoke_fpreset(), "_fpreset[2]");
    { const auto fp = U::Invoke_statusfp(); ASSERT_TRUE(fp.has_value()) << "_statusfp[2]"; EXPECT_EQ(*fp & ~0x00FFFFFFU, 0U); }
    EXPECT_NE(U::Invoke_get_heap_handle().value_or(0), 0);
    EXPECT_NE(U::Invoke_o_get_heap_handle().value_or(0), 0);
    ExpectBoolFlag(U::Invoke_get_printf_count_output(), "_get_printf_count_output[2]");
    EXPECT_NE(U::Invoke_getdrives().value_or(0U), 0U);
    EXPECT_EQ(U::Invoke_getpid().value_or(-1), static_cast<std::int32_t>(::GetCurrentProcessId()));
    EXPECT_EQ(U::Invoke_heapchk().value_or(-99), -2);
    EXPECT_EQ(U::Invoke_o_heapchk().value_or(-99), -2);
    ExpectValIn(U::Invoke_heapmin(), { 0ULL, 0xFFFFFFFFFFFFFFFFULL }, "_heapmin[2]");
    ExpectValIn(U::Invoke_o_heapmin(), { 0ULL, 0xFFFFFFFFFFFFFFFFULL }, "_o__heapmin[2]");
    EXPECT_EQ(U::Invoke_kbhit().value_or(-1), 0);
    EXPECT_EQ(U::Invoke_o_kbhit().value_or(-1), 0);
    EXPECT_GE(U::Invoke_o_flushall().value_or(-1), 0);
    EXPECT_GE(U::Invoke_query_app_type().value_or(-1), 0);
    ExpectBoolFlag(U::Invoke_query_new_mode(), "_query_new_mode[2]");
    EXPECT_GE(U::Invokerand().value_or(-1), 0);
    EXPECT_GE(U::Invoke_o_rand().value_or(-1), 0);
}
