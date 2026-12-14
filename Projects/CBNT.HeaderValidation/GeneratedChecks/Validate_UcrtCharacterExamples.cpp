/// @file Validate_UcrtCharacterExamples.cpp
/// @brief Bind SDK overloads to each exported function pointer and compile reference examples.
#include <Layers/UcrtBaseExports.h>
#include <ctype.h>
#include <conio.h>
#include <mbctype.h>
#include <mbstring.h>
#include <wchar.h>
#include <wctype.h>
#include <type_traits>

namespace
{
namespace Ucrt = CbNt::Layers::UcrtBase;

// Taking the address of old CRT entries is intentional for signature validation.
#pragma warning(push)
#pragma warning(disable: 4996)
static_assert(requires { static_cast<Ucrt::TFn_mb_cur_max_l_func>(&::___mb_cur_max_l_func); });
static_assert(requires { static_cast<Ucrt::TFn_conio_common_vcprintf>(&::__conio_common_vcprintf); });
static_assert(requires { static_cast<Ucrt::TFn_conio_common_vcprintf_p>(&::__conio_common_vcprintf_p); });
static_assert(requires { static_cast<Ucrt::TFn_conio_common_vcprintf_s>(&::__conio_common_vcprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_conio_common_vcscanf>(&::__conio_common_vcscanf); });
static_assert(requires { static_cast<Ucrt::TFn_conio_common_vcwprintf>(&::__conio_common_vcwprintf); });
static_assert(requires { static_cast<Ucrt::TFn_conio_common_vcwprintf_p>(&::__conio_common_vcwprintf_p); });
static_assert(requires { static_cast<Ucrt::TFn_conio_common_vcwprintf_s>(&::__conio_common_vcwprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_conio_common_vcwscanf>(&::__conio_common_vcwscanf); });
static_assert(requires { static_cast<Ucrt::TFn_isascii>(&::__isascii); });
static_assert(requires { static_cast<Ucrt::TFn_iscsym>(&::__iscsym); });
static_assert(requires { static_cast<Ucrt::TFn_iscsymf>(&::__iscsymf); });
static_assert(requires { static_cast<Ucrt::TFn_iswcsym>(&::__iswcsym); });
static_assert(requires { static_cast<Ucrt::TFn_iswcsymf>(&::__iswcsymf); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vfprintf>(&::__stdio_common_vfprintf); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vfprintf_p>(&::__stdio_common_vfprintf_p); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vfprintf_s>(&::__stdio_common_vfprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vfscanf>(&::__stdio_common_vfscanf); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vfwprintf>(&::__stdio_common_vfwprintf); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vfwprintf_p>(&::__stdio_common_vfwprintf_p); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vfwprintf_s>(&::__stdio_common_vfwprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vfwscanf>(&::__stdio_common_vfwscanf); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vsnprintf_s>(&::__stdio_common_vsnprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vsnwprintf_s>(&::__stdio_common_vsnwprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vsprintf>(&::__stdio_common_vsprintf); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vsprintf_p>(&::__stdio_common_vsprintf_p); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vsprintf_s>(&::__stdio_common_vsprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vsscanf>(&::__stdio_common_vsscanf); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vswprintf>(&::__stdio_common_vswprintf); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vswprintf_p>(&::__stdio_common_vswprintf_p); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vswprintf_s>(&::__stdio_common_vswprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_stdio_common_vswscanf>(&::__stdio_common_vswscanf); });
static_assert(requires { static_cast<Ucrt::TFn_toascii>(&::__toascii); });
static_assert(requires { static_cast<Ucrt::TFn_atodbl>(&::_atodbl); });
static_assert(requires { static_cast<Ucrt::TFn_atodbl_l>(&::_atodbl_l); });
static_assert(requires { static_cast<Ucrt::TFn_atof_l>(&::_atof_l); });
static_assert(requires { static_cast<Ucrt::TFn_atoflt>(&::_atoflt); });
static_assert(requires { static_cast<Ucrt::TFn_atoflt_l>(&::_atoflt_l); });
static_assert(requires { static_cast<Ucrt::TFn_atoi64>(&::_atoi64); });
static_assert(requires { static_cast<Ucrt::TFn_atoi64_l>(&::_atoi64_l); });
static_assert(requires { static_cast<Ucrt::TFn_atoi_l>(&::_atoi_l); });
static_assert(requires { static_cast<Ucrt::TFn_atol_l>(&::_atol_l); });
static_assert(requires { static_cast<Ucrt::TFn_atoldbl>(&::_atoldbl); });
static_assert(requires { static_cast<Ucrt::TFn_atoldbl_l>(&::_atoldbl_l); });
static_assert(requires { static_cast<Ucrt::TFn_atoll_l>(&::_atoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_create_locale>(&::_create_locale); });
static_assert(requires { static_cast<Ucrt::TFn_free_locale>(&::_free_locale); });
static_assert(requires { static_cast<Ucrt::TFn_get_current_locale>(&::_get_current_locale); });
static_assert(requires { static_cast<Ucrt::TFn_isalnum_l>(&::_isalnum_l); });
static_assert(requires { static_cast<Ucrt::TFn_isalpha_l>(&::_isalpha_l); });
static_assert(requires { static_cast<Ucrt::TFn_isblank_l>(&::_isblank_l); });
static_assert(requires { static_cast<Ucrt::TFn_iscntrl_l>(&::_iscntrl_l); });
static_assert(requires { static_cast<Ucrt::TFn_isctype>(&::_isctype); });
static_assert(requires { static_cast<Ucrt::TFn_isctype_l>(&::_isctype_l); });
static_assert(requires { static_cast<Ucrt::TFn_isdigit_l>(&::_isdigit_l); });
static_assert(requires { static_cast<Ucrt::TFn_isgraph_l>(&::_isgraph_l); });
static_assert(requires { static_cast<Ucrt::TFn_isleadbyte_l>(&::_isleadbyte_l); });
static_assert(requires { static_cast<Ucrt::TFn_islower_l>(&::_islower_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbalnum>(&::_ismbbalnum); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbalnum_l>(&::_ismbbalnum_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbalpha>(&::_ismbbalpha); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbalpha_l>(&::_ismbbalpha_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbblank>(&::_ismbbblank); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbblank_l>(&::_ismbbblank_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbgraph>(&::_ismbbgraph); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbgraph_l>(&::_ismbbgraph_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbkalnum>(&::_ismbbkalnum); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbkalnum_l>(&::_ismbbkalnum_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbkana>(&::_ismbbkana); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbkana_l>(&::_ismbbkana_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbkprint>(&::_ismbbkprint); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbkprint_l>(&::_ismbbkprint_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbkpunct>(&::_ismbbkpunct); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbkpunct_l>(&::_ismbbkpunct_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbblead>(&::_ismbblead); });
static_assert(requires { static_cast<Ucrt::TFn_ismbblead_l>(&::_ismbblead_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbprint>(&::_ismbbprint); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbprint_l>(&::_ismbbprint_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbpunct>(&::_ismbbpunct); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbpunct_l>(&::_ismbbpunct_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbtrail>(&::_ismbbtrail); });
static_assert(requires { static_cast<Ucrt::TFn_ismbbtrail_l>(&::_ismbbtrail_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcalnum>(&::_ismbcalnum); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcalnum_l>(&::_ismbcalnum_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcalpha>(&::_ismbcalpha); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcalpha_l>(&::_ismbcalpha_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcblank>(&::_ismbcblank); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcblank_l>(&::_ismbcblank_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcdigit>(&::_ismbcdigit); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcdigit_l>(&::_ismbcdigit_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcgraph>(&::_ismbcgraph); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcgraph_l>(&::_ismbcgraph_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbchira>(&::_ismbchira); });
static_assert(requires { static_cast<Ucrt::TFn_ismbchira_l>(&::_ismbchira_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbckata>(&::_ismbckata); });
static_assert(requires { static_cast<Ucrt::TFn_ismbckata_l>(&::_ismbckata_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcl0>(&::_ismbcl0); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcl0_l>(&::_ismbcl0_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcl1>(&::_ismbcl1); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcl1_l>(&::_ismbcl1_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcl2>(&::_ismbcl2); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcl2_l>(&::_ismbcl2_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbclegal>(&::_ismbclegal); });
static_assert(requires { static_cast<Ucrt::TFn_ismbclegal_l>(&::_ismbclegal_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbclower>(&::_ismbclower); });
static_assert(requires { static_cast<Ucrt::TFn_ismbclower_l>(&::_ismbclower_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcprint>(&::_ismbcprint); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcprint_l>(&::_ismbcprint_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcpunct>(&::_ismbcpunct); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcpunct_l>(&::_ismbcpunct_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcspace>(&::_ismbcspace); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcspace_l>(&::_ismbcspace_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcsymbol>(&::_ismbcsymbol); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcsymbol_l>(&::_ismbcsymbol_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcupper>(&::_ismbcupper); });
static_assert(requires { static_cast<Ucrt::TFn_ismbcupper_l>(&::_ismbcupper_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbslead_l>(&::_ismbslead_l); });
static_assert(requires { static_cast<Ucrt::TFn_ismbstrail_l>(&::_ismbstrail_l); });
static_assert(requires { static_cast<Ucrt::TFn_isprint_l>(&::_isprint_l); });
static_assert(requires { static_cast<Ucrt::TFn_ispunct_l>(&::_ispunct_l); });
static_assert(requires { static_cast<Ucrt::TFn_isspace_l>(&::_isspace_l); });
static_assert(requires { static_cast<Ucrt::TFn_isupper_l>(&::_isupper_l); });
static_assert(requires { static_cast<Ucrt::TFn_iswalnum_l>(&::_iswalnum_l); });
static_assert(requires { static_cast<Ucrt::TFn_iswalpha_l>(&::_iswalpha_l); });
static_assert(requires { static_cast<Ucrt::TFn_iswblank_l>(&::_iswblank_l); });
static_assert(requires { static_cast<Ucrt::TFn_iswcntrl_l>(&::_iswcntrl_l); });
static_assert(requires { static_cast<Ucrt::TFn_iswcsym_l>(&::_iswcsym_l); });
static_assert(requires { static_cast<Ucrt::TFn_iswcsymf_l>(&::_iswcsymf_l); });
static_assert(requires { static_cast<Ucrt::TFn_iswctype_l>(&::_iswctype_l); });
static_assert(requires { static_cast<Ucrt::TFn_iswdigit_l>(&::_iswdigit_l); });
static_assert(requires { static_cast<Ucrt::TFn_iswgraph_l>(&::_iswgraph_l); });
static_assert(requires { static_cast<Ucrt::TFn_iswlower_l>(&::_iswlower_l); });
static_assert(requires { static_cast<Ucrt::TFn_iswprint_l>(&::_iswprint_l); });
static_assert(requires { static_cast<Ucrt::TFn_iswpunct_l>(&::_iswpunct_l); });
static_assert(requires { static_cast<Ucrt::TFn_iswspace_l>(&::_iswspace_l); });
static_assert(requires { static_cast<Ucrt::TFn_iswupper_l>(&::_iswupper_l); });
static_assert(requires { static_cast<Ucrt::TFn_iswxdigit_l>(&::_iswxdigit_l); });
static_assert(requires { static_cast<Ucrt::TFn_isxdigit_l>(&::_isxdigit_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbbtombc>(&::_mbbtombc); });
static_assert(requires { static_cast<Ucrt::TFn_mbbtombc_l>(&::_mbbtombc_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbbtype>(&::_mbbtype); });
static_assert(requires { static_cast<Ucrt::TFn_mbbtype_l>(&::_mbbtype_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbccpy_l>(&::_mbccpy_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbccpy_s_l>(&::_mbccpy_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbcjistojms>(&::_mbcjistojms); });
static_assert(requires { static_cast<Ucrt::TFn_mbcjistojms_l>(&::_mbcjistojms_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbcjmstojis>(&::_mbcjmstojis); });
static_assert(requires { static_cast<Ucrt::TFn_mbcjmstojis_l>(&::_mbcjmstojis_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbclen_l>(&::_mbclen_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbctohira>(&::_mbctohira); });
static_assert(requires { static_cast<Ucrt::TFn_mbctohira_l>(&::_mbctohira_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbctokata>(&::_mbctokata); });
static_assert(requires { static_cast<Ucrt::TFn_mbctokata_l>(&::_mbctokata_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbctolower>(&::_mbctolower); });
static_assert(requires { static_cast<Ucrt::TFn_mbctolower_l>(&::_mbctolower_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbctombb>(&::_mbctombb); });
static_assert(requires { static_cast<Ucrt::TFn_mbctombb_l>(&::_mbctombb_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbctoupper>(&::_mbctoupper); });
static_assert(requires { static_cast<Ucrt::TFn_mbctoupper_l>(&::_mbctoupper_l); });
static_assert(requires { static_cast<Ucrt::TFn_mblen_l>(&::_mblen_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsbtype_l>(&::_mbsbtype_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbscat_s_l>(&::_mbscat_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbschr_l>(&::_mbschr_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbscmp_l>(&::_mbscmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbscoll_l>(&::_mbscoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbscpy_s_l>(&::_mbscpy_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbscspn_l>(&::_mbscspn_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsdec_l>(&::_mbsdec_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsicmp_l>(&::_mbsicmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsicoll_l>(&::_mbsicoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsinc_l>(&::_mbsinc_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbslen_l>(&::_mbslen_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbslwr_s_l>(&::_mbslwr_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsnbcat_s_l>(&::_mbsnbcat_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsnbcmp_l>(&::_mbsnbcmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsnbcnt_l>(&::_mbsnbcnt_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsnbcoll_l>(&::_mbsnbcoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsnbcpy_s_l>(&::_mbsnbcpy_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsnbicmp_l>(&::_mbsnbicmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsnbicoll_l>(&::_mbsnbicoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsnbset_s_l>(&::_mbsnbset_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsncat_s_l>(&::_mbsncat_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsnccnt_l>(&::_mbsnccnt_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsncmp_l>(&::_mbsncmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsncoll_l>(&::_mbsncoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsncpy_s_l>(&::_mbsncpy_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsnextc_l>(&::_mbsnextc_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsnicmp_l>(&::_mbsnicmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsnicoll_l>(&::_mbsnicoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsninc_l>(&::_mbsninc_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsnlen_l>(&::_mbsnlen_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsnset_s_l>(&::_mbsnset_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbspbrk_l>(&::_mbspbrk_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsrchr_l>(&::_mbsrchr_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsrev_l>(&::_mbsrev_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsset_s_l>(&::_mbsset_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsspn_l>(&::_mbsspn_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsspnp_l>(&::_mbsspnp_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsstr_l>(&::_mbsstr_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbstok_l>(&::_mbstok_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbstok_s_l>(&::_mbstok_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbstowcs_s_l>(&::_mbstowcs_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbstrlen_l>(&::_mbstrlen_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbstrnlen_l>(&::_mbstrnlen_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbsupr_s_l>(&::_mbsupr_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_mbtowc_l>(&::_mbtowc_l); });
static_assert(requires { static_cast<Ucrt::TFn_memicmp_l>(&::_memicmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_conio_common_vcprintf>(&::__conio_common_vcprintf); });
static_assert(requires { static_cast<Ucrt::TFn_o_conio_common_vcprintf_p>(&::__conio_common_vcprintf_p); });
static_assert(requires { static_cast<Ucrt::TFn_o_conio_common_vcprintf_s>(&::__conio_common_vcprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_o_conio_common_vcscanf>(&::__conio_common_vcscanf); });
static_assert(requires { static_cast<Ucrt::TFn_o_conio_common_vcwprintf>(&::__conio_common_vcwprintf); });
static_assert(requires { static_cast<Ucrt::TFn_o_conio_common_vcwprintf_p>(&::__conio_common_vcwprintf_p); });
static_assert(requires { static_cast<Ucrt::TFn_o_conio_common_vcwprintf_s>(&::__conio_common_vcwprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_o_conio_common_vcwscanf>(&::__conio_common_vcwscanf); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vfprintf>(&::__stdio_common_vfprintf); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vfprintf_p>(&::__stdio_common_vfprintf_p); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vfprintf_s>(&::__stdio_common_vfprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vfscanf>(&::__stdio_common_vfscanf); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vfwprintf>(&::__stdio_common_vfwprintf); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vfwprintf_p>(&::__stdio_common_vfwprintf_p); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vfwprintf_s>(&::__stdio_common_vfwprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vfwscanf>(&::__stdio_common_vfwscanf); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vsnprintf_s>(&::__stdio_common_vsnprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vsnwprintf_s>(&::__stdio_common_vsnwprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vsprintf>(&::__stdio_common_vsprintf); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vsprintf_p>(&::__stdio_common_vsprintf_p); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vsprintf_s>(&::__stdio_common_vsprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vsscanf>(&::__stdio_common_vsscanf); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vswprintf>(&::__stdio_common_vswprintf); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vswprintf_p>(&::__stdio_common_vswprintf_p); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vswprintf_s>(&::__stdio_common_vswprintf_s); });
static_assert(requires { static_cast<Ucrt::TFn_o_stdio_common_vswscanf>(&::__stdio_common_vswscanf); });
static_assert(requires { static_cast<Ucrt::TFn_o_atodbl>(&::_atodbl); });
static_assert(requires { static_cast<Ucrt::TFn_o_atodbl_l>(&::_atodbl_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_atof_l>(&::_atof_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_atoflt>(&::_atoflt); });
static_assert(requires { static_cast<Ucrt::TFn_o_atoflt_l>(&::_atoflt_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_atoi64>(&::_atoi64); });
static_assert(requires { static_cast<Ucrt::TFn_o_atoi64_l>(&::_atoi64_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_atoi_l>(&::_atoi_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_atol_l>(&::_atol_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_atoldbl>(&::_atoldbl); });
static_assert(requires { static_cast<Ucrt::TFn_o_atoldbl_l>(&::_atoldbl_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_atoll_l>(&::_atoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_create_locale>(&::_create_locale); });
static_assert(requires { static_cast<Ucrt::TFn_o_free_locale>(&::_free_locale); });
static_assert(requires { static_cast<Ucrt::TFn_o_isctype>(&::_isctype); });
static_assert(requires { static_cast<Ucrt::TFn_o_isctype_l>(&::_isctype_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_isleadbyte_l>(&::_isleadbyte_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbalnum>(&::_ismbbalnum); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbalnum_l>(&::_ismbbalnum_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbalpha>(&::_ismbbalpha); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbalpha_l>(&::_ismbbalpha_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbblank>(&::_ismbbblank); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbblank_l>(&::_ismbbblank_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbgraph>(&::_ismbbgraph); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbgraph_l>(&::_ismbbgraph_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbkalnum>(&::_ismbbkalnum); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbkalnum_l>(&::_ismbbkalnum_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbkana>(&::_ismbbkana); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbkana_l>(&::_ismbbkana_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbkprint>(&::_ismbbkprint); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbkprint_l>(&::_ismbbkprint_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbkpunct>(&::_ismbbkpunct); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbkpunct_l>(&::_ismbbkpunct_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbblead>(&::_ismbblead); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbblead_l>(&::_ismbblead_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbprint>(&::_ismbbprint); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbprint_l>(&::_ismbbprint_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbpunct>(&::_ismbbpunct); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbpunct_l>(&::_ismbbpunct_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbtrail>(&::_ismbbtrail); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbbtrail_l>(&::_ismbbtrail_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcalnum>(&::_ismbcalnum); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcalnum_l>(&::_ismbcalnum_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcalpha>(&::_ismbcalpha); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcalpha_l>(&::_ismbcalpha_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcblank>(&::_ismbcblank); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcblank_l>(&::_ismbcblank_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcdigit>(&::_ismbcdigit); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcdigit_l>(&::_ismbcdigit_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcgraph>(&::_ismbcgraph); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcgraph_l>(&::_ismbcgraph_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbchira>(&::_ismbchira); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbchira_l>(&::_ismbchira_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbckata>(&::_ismbckata); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbckata_l>(&::_ismbckata_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcl0>(&::_ismbcl0); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcl0_l>(&::_ismbcl0_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcl1>(&::_ismbcl1); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcl1_l>(&::_ismbcl1_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcl2>(&::_ismbcl2); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcl2_l>(&::_ismbcl2_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbclegal>(&::_ismbclegal); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbclegal_l>(&::_ismbclegal_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbclower>(&::_ismbclower); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbclower_l>(&::_ismbclower_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcprint>(&::_ismbcprint); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcprint_l>(&::_ismbcprint_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcpunct>(&::_ismbcpunct); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcpunct_l>(&::_ismbcpunct_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcspace>(&::_ismbcspace); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcspace_l>(&::_ismbcspace_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcsymbol>(&::_ismbcsymbol); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcsymbol_l>(&::_ismbcsymbol_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcupper>(&::_ismbcupper); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbcupper_l>(&::_ismbcupper_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbslead_l>(&::_ismbslead_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_ismbstrail_l>(&::_ismbstrail_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_iswctype_l>(&::_iswctype_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbbtombc>(&::_mbbtombc); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbbtombc_l>(&::_mbbtombc_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbbtype>(&::_mbbtype); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbbtype_l>(&::_mbbtype_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbccpy_l>(&::_mbccpy_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbccpy_s_l>(&::_mbccpy_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbcjistojms>(&::_mbcjistojms); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbcjistojms_l>(&::_mbcjistojms_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbcjmstojis>(&::_mbcjmstojis); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbcjmstojis_l>(&::_mbcjmstojis_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbclen_l>(&::_mbclen_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbctohira>(&::_mbctohira); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbctohira_l>(&::_mbctohira_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbctokata>(&::_mbctokata); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbctokata_l>(&::_mbctokata_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbctolower>(&::_mbctolower); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbctolower_l>(&::_mbctolower_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbctombb>(&::_mbctombb); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbctombb_l>(&::_mbctombb_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbctoupper>(&::_mbctoupper); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbctoupper_l>(&::_mbctoupper_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mblen_l>(&::_mblen_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsbtype_l>(&::_mbsbtype_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbscat_s_l>(&::_mbscat_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbschr_l>(&::_mbschr_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbscmp_l>(&::_mbscmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbscoll_l>(&::_mbscoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbscpy_s_l>(&::_mbscpy_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbscspn_l>(&::_mbscspn_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsdec_l>(&::_mbsdec_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsicmp_l>(&::_mbsicmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsicoll_l>(&::_mbsicoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsinc_l>(&::_mbsinc_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbslen_l>(&::_mbslen_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbslwr_s_l>(&::_mbslwr_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsnbcat_s_l>(&::_mbsnbcat_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsnbcmp_l>(&::_mbsnbcmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsnbcnt_l>(&::_mbsnbcnt_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsnbcoll_l>(&::_mbsnbcoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsnbcpy_s_l>(&::_mbsnbcpy_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsnbicmp_l>(&::_mbsnbicmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsnbicoll_l>(&::_mbsnbicoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsnbset_s_l>(&::_mbsnbset_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsncat_s_l>(&::_mbsncat_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsnccnt_l>(&::_mbsnccnt_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsncmp_l>(&::_mbsncmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsncoll_l>(&::_mbsncoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsncpy_s_l>(&::_mbsncpy_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsnextc_l>(&::_mbsnextc_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsnicmp_l>(&::_mbsnicmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsnicoll_l>(&::_mbsnicoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsninc_l>(&::_mbsninc_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsnlen_l>(&::_mbsnlen_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsnset_s_l>(&::_mbsnset_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbspbrk_l>(&::_mbspbrk_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsrchr_l>(&::_mbsrchr_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsrev_l>(&::_mbsrev_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsset_s_l>(&::_mbsset_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsspn_l>(&::_mbsspn_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsspnp_l>(&::_mbsspnp_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsstr_l>(&::_mbsstr_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbstok_l>(&::_mbstok_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbstok_s_l>(&::_mbstok_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbstowcs_s_l>(&::_mbstowcs_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbstrlen_l>(&::_mbstrlen_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbstrnlen_l>(&::_mbstrnlen_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbsupr_s_l>(&::_mbsupr_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_mbtowc_l>(&::_mbtowc_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_memicmp_l>(&::_memicmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strcoll_l>(&::_strcoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strftime_l>(&::_strftime_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_stricmp_l>(&::_stricmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_stricoll_l>(&::_stricoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strlwr_s_l>(&::_strlwr_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strncoll_l>(&::_strncoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strnicmp_l>(&::_strnicmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strnicoll_l>(&::_strnicoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtod_l>(&::_strtod_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtof_l>(&::_strtof_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtoi64>(&::_strtoi64); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtoi64_l>(&::_strtoi64_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtol_l>(&::_strtol_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtold_l>(&::_strtold_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtoll_l>(&::_strtoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtoui64>(&::_strtoui64); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtoui64_l>(&::_strtoui64_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtoul_l>(&::_strtoul_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtoull_l>(&::_strtoull_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strupr_s_l>(&::_strupr_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_strxfrm_l>(&::_strxfrm_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_tolower>(&::_tolower); });
static_assert(requires { static_cast<Ucrt::TFn_o_tolower_l>(&::_tolower_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_toupper>(&::_toupper); });
static_assert(requires { static_cast<Ucrt::TFn_o_toupper_l>(&::_toupper_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_towlower_l>(&::_towlower_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_towupper_l>(&::_towupper_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcreate_locale>(&::_wcreate_locale); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcscoll_l>(&::_wcscoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcsftime_l>(&::_wcsftime_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcsicmp_l>(&::_wcsicmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcsicoll_l>(&::_wcsicoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcslwr_s_l>(&::_wcslwr_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcsncoll_l>(&::_wcsncoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcsnicmp_l>(&::_wcsnicmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcsnicoll_l>(&::_wcsnicoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstod_l>(&::_wcstod_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstof_l>(&::_wcstof_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstoi64>(&::_wcstoi64); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstoi64_l>(&::_wcstoi64_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstol_l>(&::_wcstol_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstold_l>(&::_wcstold_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstoll_l>(&::_wcstoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstombs_s_l>(&::_wcstombs_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstoui64>(&::_wcstoui64); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstoui64_l>(&::_wcstoui64_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstoul_l>(&::_wcstoul_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstoull_l>(&::_wcstoull_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcsupr_s_l>(&::_wcsupr_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcsxfrm_l>(&::_wcsxfrm_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wctomb_l>(&::_wctomb_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wctomb_s_l>(&::_wctomb_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wtof>(&::_wtof); });
static_assert(requires { static_cast<Ucrt::TFn_o_wtof_l>(&::_wtof_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wtoi>(&::_wtoi); });
static_assert(requires { static_cast<Ucrt::TFn_o_wtoi64>(&::_wtoi64); });
static_assert(requires { static_cast<Ucrt::TFn_o_wtoi64_l>(&::_wtoi64_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wtoi_l>(&::_wtoi_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wtol>(&::_wtol); });
static_assert(requires { static_cast<Ucrt::TFn_o_wtol_l>(&::_wtol_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_wtoll>(&::_wtoll); });
static_assert(requires { static_cast<Ucrt::TFn_o_wtoll_l>(&::_wtoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_o_atof>(&::atof); });
static_assert(requires { static_cast<Ucrt::TFn_o_atoi>(&::atoi); });
static_assert(requires { static_cast<Ucrt::TFn_o_atol>(&::atol); });
static_assert(requires { static_cast<Ucrt::TFn_o_atoll>(&::atoll); });
static_assert(requires { static_cast<Ucrt::TFn_o_btowc>(&::btowc); });
static_assert(requires { static_cast<Ucrt::TFn_o_is_wctype>(&::is_wctype); });
static_assert(requires { static_cast<Ucrt::TFn_o_isalnum>(&::isalnum); });
static_assert(requires { static_cast<Ucrt::TFn_o_isalpha>(&::isalpha); });
static_assert(requires { static_cast<Ucrt::TFn_o_isblank>(&::isblank); });
static_assert(requires { static_cast<Ucrt::TFn_o_iscntrl>(&::iscntrl); });
static_assert(requires { static_cast<Ucrt::TFn_o_isdigit>(&::isdigit); });
static_assert(requires { static_cast<Ucrt::TFn_o_isgraph>(&::isgraph); });
static_assert(requires { static_cast<Ucrt::TFn_o_isleadbyte>(&::isleadbyte); });
static_assert(requires { static_cast<Ucrt::TFn_o_islower>(&::islower); });
static_assert(requires { static_cast<Ucrt::TFn_o_isprint>(&::isprint); });
static_assert(requires { static_cast<Ucrt::TFn_o_ispunct>(&::ispunct); });
static_assert(requires { static_cast<Ucrt::TFn_o_isspace>(&::isspace); });
static_assert(requires { static_cast<Ucrt::TFn_o_isupper>(&::isupper); });
static_assert(requires { static_cast<Ucrt::TFn_o_iswalnum>(&::iswalnum); });
static_assert(requires { static_cast<Ucrt::TFn_o_iswalpha>(&::iswalpha); });
static_assert(requires { static_cast<Ucrt::TFn_o_iswascii>(&::iswascii); });
static_assert(requires { static_cast<Ucrt::TFn_o_iswblank>(&::iswblank); });
static_assert(requires { static_cast<Ucrt::TFn_o_iswcntrl>(&::iswcntrl); });
static_assert(requires { static_cast<Ucrt::TFn_o_iswctype>(&::iswctype); });
static_assert(requires { static_cast<Ucrt::TFn_o_iswdigit>(&::iswdigit); });
static_assert(requires { static_cast<Ucrt::TFn_o_iswgraph>(&::iswgraph); });
static_assert(requires { static_cast<Ucrt::TFn_o_iswlower>(&::iswlower); });
static_assert(requires { static_cast<Ucrt::TFn_o_iswprint>(&::iswprint); });
static_assert(requires { static_cast<Ucrt::TFn_o_iswpunct>(&::iswpunct); });
static_assert(requires { static_cast<Ucrt::TFn_o_iswspace>(&::iswspace); });
static_assert(requires { static_cast<Ucrt::TFn_o_iswupper>(&::iswupper); });
static_assert(requires { static_cast<Ucrt::TFn_o_iswxdigit>(&::iswxdigit); });
static_assert(requires { static_cast<Ucrt::TFn_o_isxdigit>(&::isxdigit); });
static_assert(requires { static_cast<Ucrt::TFn_o_localeconv>(&::localeconv); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtod>(&::strtod); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtof>(&::strtof); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtol>(&::strtol); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtold>(&::strtold); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtoll>(&::strtoll); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtoul>(&::strtoul); });
static_assert(requires { static_cast<Ucrt::TFn_o_strtoull>(&::strtoull); });
static_assert(requires { static_cast<Ucrt::TFn_o_tolower_Ord1700>(&::tolower); });
static_assert(requires { static_cast<Ucrt::TFn_o_toupper_Ord1701>(&::toupper); });
static_assert(requires { static_cast<Ucrt::TFn_o_towlower>(&::towlower); });
static_assert(requires { static_cast<Ucrt::TFn_o_towupper>(&::towupper); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstod>(&::wcstod); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstof>(&::wcstof); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstol>(&::wcstol); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstold>(&::wcstold); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstoll>(&::wcstoll); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstoul>(&::wcstoul); });
static_assert(requires { static_cast<Ucrt::TFn_o_wcstoull>(&::wcstoull); });
static_assert(requires { static_cast<Ucrt::TFn_o_wctob>(&::wctob); });
static_assert(requires { static_cast<Ucrt::TFn_strcoll_l>(&::_strcoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_strftime_l>(&::_strftime_l); });
static_assert(requires { static_cast<Ucrt::TFn_stricmp_l>(&::_stricmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_stricoll_l>(&::_stricoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_strlwr_s_l>(&::_strlwr_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_strncoll_l>(&::_strncoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_strnicmp_l>(&::_strnicmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_strnicoll_l>(&::_strnicoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_strtod_l>(&::_strtod_l); });
static_assert(requires { static_cast<Ucrt::TFn_strtof_l>(&::_strtof_l); });
static_assert(requires { static_cast<Ucrt::TFn_strtoi64>(&::_strtoi64); });
static_assert(requires { static_cast<Ucrt::TFn_strtoi64_l>(&::_strtoi64_l); });
static_assert(requires { static_cast<Ucrt::TFn_strtoimax_l>(&::_strtoimax_l); });
static_assert(requires { static_cast<Ucrt::TFn_strtol_l>(&::_strtol_l); });
static_assert(requires { static_cast<Ucrt::TFn_strtold_l>(&::_strtold_l); });
static_assert(requires { static_cast<Ucrt::TFn_strtoll_l>(&::_strtoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_strtoui64>(&::_strtoui64); });
static_assert(requires { static_cast<Ucrt::TFn_strtoui64_l>(&::_strtoui64_l); });
static_assert(requires { static_cast<Ucrt::TFn_strtoul_l>(&::_strtoul_l); });
static_assert(requires { static_cast<Ucrt::TFn_strtoull_l>(&::_strtoull_l); });
static_assert(requires { static_cast<Ucrt::TFn_strtoumax_l>(&::_strtoumax_l); });
static_assert(requires { static_cast<Ucrt::TFn_strupr_s_l>(&::_strupr_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_strxfrm_l>(&::_strxfrm_l); });
static_assert(requires { static_cast<Ucrt::TFn_tolower>(&::_tolower); });
static_assert(requires { static_cast<Ucrt::TFn_tolower_l>(&::_tolower_l); });
static_assert(requires { static_cast<Ucrt::TFn_toupper>(&::_toupper); });
static_assert(requires { static_cast<Ucrt::TFn_toupper_l>(&::_toupper_l); });
static_assert(requires { static_cast<Ucrt::TFn_towlower_l>(&::_towlower_l); });
static_assert(requires { static_cast<Ucrt::TFn_towupper_l>(&::_towupper_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcreate_locale>(&::_wcreate_locale); });
static_assert(requires { static_cast<Ucrt::TFn_wcscoll_l>(&::_wcscoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcsftime_l>(&::_wcsftime_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcsicmp_l>(&::_wcsicmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcsicoll_l>(&::_wcsicoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcslwr_s_l>(&::_wcslwr_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcsncoll_l>(&::_wcsncoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcsnicmp_l>(&::_wcsnicmp_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcsnicoll_l>(&::_wcsnicoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcstod_l>(&::_wcstod_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcstof_l>(&::_wcstof_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcstoi64>(&::_wcstoi64); });
static_assert(requires { static_cast<Ucrt::TFn_wcstoi64_l>(&::_wcstoi64_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcstoimax_l>(&::_wcstoimax_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcstol_l>(&::_wcstol_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcstold_l>(&::_wcstold_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcstoll_l>(&::_wcstoll_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcstombs_s_l>(&::_wcstombs_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcstoui64>(&::_wcstoui64); });
static_assert(requires { static_cast<Ucrt::TFn_wcstoui64_l>(&::_wcstoui64_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcstoul_l>(&::_wcstoul_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcstoull_l>(&::_wcstoull_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcstoumax_l>(&::_wcstoumax_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcsupr_s_l>(&::_wcsupr_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_wcsxfrm_l>(&::_wcsxfrm_l); });
static_assert(requires { static_cast<Ucrt::TFn_wctomb_l>(&::_wctomb_l); });
static_assert(requires { static_cast<Ucrt::TFn_wctomb_s_l>(&::_wctomb_s_l); });
static_assert(requires { static_cast<Ucrt::TFn_wtof>(&::_wtof); });
static_assert(requires { static_cast<Ucrt::TFn_wtof_l>(&::_wtof_l); });
static_assert(requires { static_cast<Ucrt::TFn_wtoi>(&::_wtoi); });
static_assert(requires { static_cast<Ucrt::TFn_wtoi64>(&::_wtoi64); });
static_assert(requires { static_cast<Ucrt::TFn_wtoi64_l>(&::_wtoi64_l); });
static_assert(requires { static_cast<Ucrt::TFn_wtoi_l>(&::_wtoi_l); });
static_assert(requires { static_cast<Ucrt::TFn_wtol>(&::_wtol); });
static_assert(requires { static_cast<Ucrt::TFn_wtol_l>(&::_wtol_l); });
static_assert(requires { static_cast<Ucrt::TFn_wtoll>(&::_wtoll); });
static_assert(requires { static_cast<Ucrt::TFn_wtoll_l>(&::_wtoll_l); });
static_assert(requires { static_cast<Ucrt::TFnatof>(&::atof); });
static_assert(requires { static_cast<Ucrt::TFnatoi>(&::atoi); });
static_assert(requires { static_cast<Ucrt::TFnatol>(&::atol); });
static_assert(requires { static_cast<Ucrt::TFnatoll>(&::atoll); });
static_assert(requires { static_cast<Ucrt::TFnbtowc>(&::btowc); });
static_assert(requires { static_cast<Ucrt::TFnis_wctype>(&::is_wctype); });
static_assert(requires { static_cast<Ucrt::TFnisalnum>(&::isalnum); });
static_assert(requires { static_cast<Ucrt::TFnisalpha>(&::isalpha); });
static_assert(requires { static_cast<Ucrt::TFnisblank>(&::isblank); });
static_assert(requires { static_cast<Ucrt::TFniscntrl>(&::iscntrl); });
static_assert(requires { static_cast<Ucrt::TFnisdigit>(&::isdigit); });
static_assert(requires { static_cast<Ucrt::TFnisgraph>(&::isgraph); });
static_assert(requires { static_cast<Ucrt::TFnisleadbyte>(&::isleadbyte); });
static_assert(requires { static_cast<Ucrt::TFnislower>(&::islower); });
static_assert(requires { static_cast<Ucrt::TFnisprint>(&::isprint); });
static_assert(requires { static_cast<Ucrt::TFnispunct>(&::ispunct); });
static_assert(requires { static_cast<Ucrt::TFnisspace>(&::isspace); });
static_assert(requires { static_cast<Ucrt::TFnisupper>(&::isupper); });
static_assert(requires { static_cast<Ucrt::TFniswalnum>(&::iswalnum); });
static_assert(requires { static_cast<Ucrt::TFniswalpha>(&::iswalpha); });
static_assert(requires { static_cast<Ucrt::TFniswascii>(&::iswascii); });
static_assert(requires { static_cast<Ucrt::TFniswblank>(&::iswblank); });
static_assert(requires { static_cast<Ucrt::TFniswcntrl>(&::iswcntrl); });
static_assert(requires { static_cast<Ucrt::TFniswctype>(&::iswctype); });
static_assert(requires { static_cast<Ucrt::TFniswdigit>(&::iswdigit); });
static_assert(requires { static_cast<Ucrt::TFniswgraph>(&::iswgraph); });
static_assert(requires { static_cast<Ucrt::TFniswlower>(&::iswlower); });
static_assert(requires { static_cast<Ucrt::TFniswprint>(&::iswprint); });
static_assert(requires { static_cast<Ucrt::TFniswpunct>(&::iswpunct); });
static_assert(requires { static_cast<Ucrt::TFniswspace>(&::iswspace); });
static_assert(requires { static_cast<Ucrt::TFniswupper>(&::iswupper); });
static_assert(requires { static_cast<Ucrt::TFniswxdigit>(&::iswxdigit); });
static_assert(requires { static_cast<Ucrt::TFnisxdigit>(&::isxdigit); });
static_assert(requires { static_cast<Ucrt::TFnlocaleconv>(&::localeconv); });
static_assert(requires { static_cast<Ucrt::TFnstrtod>(&::strtod); });
static_assert(requires { static_cast<Ucrt::TFnstrtof>(&::strtof); });
static_assert(requires { static_cast<Ucrt::TFnstrtoimax>(&::strtoimax); });
static_assert(requires { static_cast<Ucrt::TFnstrtol>(&::strtol); });
static_assert(requires { static_cast<Ucrt::TFnstrtold>(&::strtold); });
static_assert(requires { static_cast<Ucrt::TFnstrtoll>(&::strtoll); });
static_assert(requires { static_cast<Ucrt::TFnstrtoul>(&::strtoul); });
static_assert(requires { static_cast<Ucrt::TFnstrtoull>(&::strtoull); });
static_assert(requires { static_cast<Ucrt::TFnstrtoumax>(&::strtoumax); });
static_assert(requires { static_cast<Ucrt::TFntolower>(&::tolower); });
static_assert(requires { static_cast<Ucrt::TFntoupper>(&::toupper); });
static_assert(requires { static_cast<Ucrt::TFntowctrans>(&::towctrans); });
static_assert(requires { static_cast<Ucrt::TFntowlower>(&::towlower); });
static_assert(requires { static_cast<Ucrt::TFntowupper>(&::towupper); });
static_assert(requires { static_cast<Ucrt::TFnwcstod>(&::wcstod); });
static_assert(requires { static_cast<Ucrt::TFnwcstof>(&::wcstof); });
static_assert(requires { static_cast<Ucrt::TFnwcstoimax>(&::wcstoimax); });
static_assert(requires { static_cast<Ucrt::TFnwcstol>(&::wcstol); });
static_assert(requires { static_cast<Ucrt::TFnwcstold>(&::wcstold); });
static_assert(requires { static_cast<Ucrt::TFnwcstoll>(&::wcstoll); });
static_assert(requires { static_cast<Ucrt::TFnwcstoul>(&::wcstoul); });
static_assert(requires { static_cast<Ucrt::TFnwcstoull>(&::wcstoull); });
static_assert(requires { static_cast<Ucrt::TFnwcstoumax>(&::wcstoumax); });
static_assert(requires { static_cast<Ucrt::TFnwctob>(&::wctob); });
static_assert(requires { static_cast<Ucrt::TFnwctrans>(&::wctrans); });
static_assert(requires { static_cast<Ucrt::TFnwctype>(&::wctype); });
#pragma warning(pop)

[[maybe_unused]] void CompileUcrtExamples()
{
    { // ___mb_cur_max_l_func
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mb_cur_max_l_func(nullptr).value();
    }
    { // __conio_common_vcprintf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_conio_common_vcprintf().value();
    }
    { // __conio_common_vcprintf_p
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_conio_common_vcprintf_p().value();
    }
    { // __conio_common_vcprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_conio_common_vcprintf_s().value();
    }
    { // __conio_common_vcscanf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_conio_common_vcscanf().value();
    }
    { // __conio_common_vcwprintf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_conio_common_vcwprintf().value();
    }
    { // __conio_common_vcwprintf_p
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_conio_common_vcwprintf_p().value();
    }
    { // __conio_common_vcwprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_conio_common_vcwprintf_s().value();
    }
    { // __conio_common_vcwscanf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_conio_common_vcwscanf().value();
    }
    { // __isascii
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_isascii(0).value();
    }
    { // __iscsym
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iscsym(65).value();
    }
    { // __iscsymf
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iscsymf(65).value();
    }
    { // __iswcsym
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswcsym(65).value();
    }
    { // __iswcsymf
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswcsymf(65).value();
    }
    { // __stdio_common_vfprintf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vfprintf().value();
    }
    { // __stdio_common_vfprintf_p
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vfprintf_p().value();
    }
    { // __stdio_common_vfprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vfprintf_s().value();
    }
    { // __stdio_common_vfscanf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vfscanf().value();
    }
    { // __stdio_common_vfwprintf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vfwprintf().value();
    }
    { // __stdio_common_vfwprintf_p
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vfwprintf_p().value();
    }
    { // __stdio_common_vfwprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vfwprintf_s().value();
    }
    { // __stdio_common_vfwscanf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vfwscanf().value();
    }
    { // __stdio_common_vsnprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vsnprintf_s().value();
    }
    { // __stdio_common_vsnwprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vsnwprintf_s().value();
    }
    { // __stdio_common_vsprintf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vsprintf().value();
    }
    { // __stdio_common_vsprintf_p
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vsprintf_p().value();
    }
    { // __stdio_common_vsprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vsprintf_s().value();
    }
    { // __stdio_common_vsscanf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vsscanf().value();
    }
    { // __stdio_common_vswprintf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vswprintf().value();
    }
    { // __stdio_common_vswprintf_p
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vswprintf_p().value();
    }
    { // __stdio_common_vswprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vswprintf_s().value();
    }
    { // __stdio_common_vswscanf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_stdio_common_vswscanf().value();
    }
    { // __toascii
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_toascii(0xC1).value();
    }
    { // _atodbl
        _CRT_DOUBLE converted{};
        char text[] = "12.5";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_atodbl(&converted, text).value();
    }
    { // _atodbl_l
        _CRT_DOUBLE converted{};
        char text[] = "12.5";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_atodbl_l(&converted, text, nullptr).value();
    }
    { // _atof_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_atof_l("12.5", nullptr).value();
    }
    { // _atoflt
        _CRT_FLOAT converted{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_atoflt(&converted, "12.5").value();
    }
    { // _atoflt_l
        _CRT_FLOAT converted{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_atoflt_l(&converted, "12.5", nullptr).value();
    }
    { // _atoi64
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_atoi64("12.5").value();
    }
    { // _atoi64_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_atoi64_l("12.5", nullptr).value();
    }
    { // _atoi_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_atoi_l("12.5", nullptr).value();
    }
    { // _atol_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_atol_l("12.5", nullptr).value();
    }
    { // _atoldbl
        _LDOUBLE converted{};
        char text[] = "12.5";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_atoldbl(&converted, text).value();
    }
    { // _atoldbl_l
        _LDOUBLE converted{};
        char text[] = "12.5";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_atoldbl_l(&converted, text, nullptr).value();
    }
    { // _atoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_atoll_l("12.5", nullptr).value();
    }
    { // _create_locale
        const auto owned = CbNt::Layers::UcrtBase::Invoke_create_locale(LC_ALL, "C").value();
        if (owned) CbNt::Layers::UcrtBase::Invoke_free_locale(owned).value();
    }
    { // _free_locale
        const auto owned = CbNt::Layers::UcrtBase::Invoke_create_locale(LC_ALL, "C").value();
        if (owned) CbNt::Layers::UcrtBase::Invoke_free_locale(owned).value();
    }
    { // _get_current_locale
        const auto owned = CbNt::Layers::UcrtBase::Invoke_get_current_locale().value();
        if (owned) CbNt::Layers::UcrtBase::Invoke_free_locale(owned).value();
    }
    { // _isalnum_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_isalnum_l(65, nullptr).value();
    }
    { // _isalpha_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_isalpha_l(65, nullptr).value();
    }
    { // _isblank_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_isblank_l(32, nullptr).value();
    }
    { // _iscntrl_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iscntrl_l(9, nullptr).value();
    }
    { // _isctype
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_isctype(65, 1).value();
    }
    { // _isctype_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_isctype_l(65, 1, nullptr).value();
    }
    { // _isdigit_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_isdigit_l(48, nullptr).value();
    }
    { // _isgraph_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_isgraph_l(65, nullptr).value();
    }
    { // _isleadbyte_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_isleadbyte_l(0x81, nullptr).value();
    }
    { // _islower_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_islower_l(98, nullptr).value();
    }
    { // _ismbbalnum
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbalnum(65).value();
    }
    { // _ismbbalnum_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbalnum_l(65, nullptr).value();
    }
    { // _ismbbalpha
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbalpha(65).value();
    }
    { // _ismbbalpha_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbalpha_l(65, nullptr).value();
    }
    { // _ismbbblank
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbblank(32).value();
    }
    { // _ismbbblank_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbblank_l(32, nullptr).value();
    }
    { // _ismbbgraph
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbgraph(65).value();
    }
    { // _ismbbgraph_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbgraph_l(65, nullptr).value();
    }
    { // _ismbbkalnum
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbkalnum(0xA6).value();
    }
    { // _ismbbkalnum_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbkalnum_l(0xA6, nullptr).value();
    }
    { // _ismbbkana
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbkana(0xA1).value();
    }
    { // _ismbbkana_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbkana_l(0xA1, nullptr).value();
    }
    { // _ismbbkprint
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbkprint(0xA1).value();
    }
    { // _ismbbkprint_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbkprint_l(0xA1, nullptr).value();
    }
    { // _ismbbkpunct
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbkpunct(0xA1).value();
    }
    { // _ismbbkpunct_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbkpunct_l(0xA1, nullptr).value();
    }
    { // _ismbblead
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbblead(0x81).value();
    }
    { // _ismbblead_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbblead_l(0x81, nullptr).value();
    }
    { // _ismbbprint
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbprint(65).value();
    }
    { // _ismbbprint_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbprint_l(65, nullptr).value();
    }
    { // _ismbbpunct
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbpunct(33).value();
    }
    { // _ismbbpunct_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbpunct_l(33, nullptr).value();
    }
    { // _ismbbtrail
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbtrail(64).value();
    }
    { // _ismbbtrail_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbbtrail_l(64, nullptr).value();
    }
    { // _ismbcalnum
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcalnum(65).value();
    }
    { // _ismbcalnum_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcalnum_l(65, nullptr).value();
    }
    { // _ismbcalpha
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcalpha(65).value();
    }
    { // _ismbcalpha_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcalpha_l(65, nullptr).value();
    }
    { // _ismbcblank
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcblank(32).value();
    }
    { // _ismbcblank_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcblank_l(32, nullptr).value();
    }
    { // _ismbcdigit
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcdigit(48).value();
    }
    { // _ismbcdigit_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcdigit_l(48, nullptr).value();
    }
    { // _ismbcgraph
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcgraph(65).value();
    }
    { // _ismbcgraph_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcgraph_l(65, nullptr).value();
    }
    { // _ismbchira
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbchira(0x829F).value();
    }
    { // _ismbchira_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbchira_l(0x829F, nullptr).value();
    }
    { // _ismbckata
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbckata(0x8340).value();
    }
    { // _ismbckata_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbckata_l(0x8340, nullptr).value();
    }
    { // _ismbcl0
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcl0(0x8140).value();
    }
    { // _ismbcl0_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcl0_l(0x8140, nullptr).value();
    }
    { // _ismbcl1
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcl1(0x889F).value();
    }
    { // _ismbcl1_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcl1_l(0x889F, nullptr).value();
    }
    { // _ismbcl2
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcl2(0x989F).value();
    }
    { // _ismbcl2_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcl2_l(0x989F, nullptr).value();
    }
    { // _ismbclegal
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbclegal(0x8140).value();
    }
    { // _ismbclegal_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbclegal_l(0x8140, nullptr).value();
    }
    { // _ismbclower
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbclower(98).value();
    }
    { // _ismbclower_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbclower_l(98, nullptr).value();
    }
    { // _ismbcprint
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcprint(65).value();
    }
    { // _ismbcprint_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcprint_l(65, nullptr).value();
    }
    { // _ismbcpunct
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcpunct(33).value();
    }
    { // _ismbcpunct_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcpunct_l(33, nullptr).value();
    }
    { // _ismbcspace
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcspace(32).value();
    }
    { // _ismbcspace_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcspace_l(32, nullptr).value();
    }
    { // _ismbcsymbol
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcsymbol(0x8141).value();
    }
    { // _ismbcsymbol_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcsymbol_l(0x8141, nullptr).value();
    }
    { // _ismbcupper
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcupper(65).value();
    }
    { // _ismbcupper_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbcupper_l(65, nullptr).value();
    }
    { // _ismbslead_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbslead_l(text, text + 1, nullptr).value();
    }
    { // _ismbstrail_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ismbstrail_l(text, text + 1, nullptr).value();
    }
    { // _isprint_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_isprint_l(65, nullptr).value();
    }
    { // _ispunct_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_ispunct_l(33, nullptr).value();
    }
    { // _isspace_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_isspace_l(32, nullptr).value();
    }
    { // _isupper_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_isupper_l(65, nullptr).value();
    }
    { // _iswalnum_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswalnum_l(65, nullptr).value();
    }
    { // _iswalpha_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswalpha_l(65, nullptr).value();
    }
    { // _iswblank_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswblank_l(32, nullptr).value();
    }
    { // _iswcntrl_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswcntrl_l(9, nullptr).value();
    }
    { // _iswcsym_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswcsym_l(65, nullptr).value();
    }
    { // _iswcsymf_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswcsymf_l(65, nullptr).value();
    }
    { // _iswctype_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswctype_l(65, 1, nullptr).value();
    }
    { // _iswdigit_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswdigit_l(48, nullptr).value();
    }
    { // _iswgraph_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswgraph_l(65, nullptr).value();
    }
    { // _iswlower_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswlower_l(98, nullptr).value();
    }
    { // _iswprint_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswprint_l(65, nullptr).value();
    }
    { // _iswpunct_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswpunct_l(33, nullptr).value();
    }
    { // _iswspace_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswspace_l(32, nullptr).value();
    }
    { // _iswupper_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswupper_l(65, nullptr).value();
    }
    { // _iswxdigit_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_iswxdigit_l(65, nullptr).value();
    }
    { // _isxdigit_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_isxdigit_l(65, nullptr).value();
    }
    { // _mbbtombc
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbbtombc(65).value();
    }
    { // _mbbtombc_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbbtombc_l(65, nullptr).value();
    }
    { // _mbbtype
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbbtype(0x82, 0).value();
    }
    { // _mbbtype_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbbtype_l(0x82, 0, nullptr).value();
    }
    { // _mbccpy_l
        unsigned char destination[32] = "Ab,12";
        const unsigned char source[] = "Ab";
        CbNt::Layers::UcrtBase::Invoke_mbccpy_l(destination, source, nullptr).value();
    }
    { // _mbccpy_s_l
        unsigned char destination[32] = "Ab,12";
        int bytesCopied{};
        const unsigned char source[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbccpy_s_l(destination, 32U, &bytesCopied, source, nullptr).value();
    }
    { // _mbcjistojms
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbcjistojms(0x2121).value();
    }
    { // _mbcjistojms_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbcjistojms_l(0x2121, nullptr).value();
    }
    { // _mbcjmstojis
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbcjmstojis(0x8140).value();
    }
    { // _mbcjmstojis_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbcjmstojis_l(0x8140, nullptr).value();
    }
    { // _mbclen_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbclen_l(text, nullptr).value();
    }
    { // _mbctohira
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbctohira(0x8340).value();
    }
    { // _mbctohira_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbctohira_l(0x8340, nullptr).value();
    }
    { // _mbctokata
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbctokata(0x829F).value();
    }
    { // _mbctokata_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbctokata_l(0x829F, nullptr).value();
    }
    { // _mbctolower
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbctolower(65).value();
    }
    { // _mbctolower_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbctolower_l(65, nullptr).value();
    }
    { // _mbctombb
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbctombb(0x8260).value();
    }
    { // _mbctombb_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbctombb_l(0x8260, nullptr).value();
    }
    { // _mbctoupper
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbctoupper(98).value();
    }
    { // _mbctoupper_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbctoupper_l(98, nullptr).value();
    }
    { // _mblen_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mblen_l("Ab", 2U, nullptr).value();
    }
    { // _mbsbtype_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsbtype_l(text, 2U, nullptr).value();
    }
    { // _mbscat_s_l
        unsigned char destination[32] = "Ab,12";
        const unsigned char source[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbscat_s_l(destination, 32U, source, nullptr).value();
    }
    { // _mbschr_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbschr_l(text, 65U, nullptr).value();
    }
    { // _mbscmp_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbscmp_l(left, right, nullptr).value();
    }
    { // _mbscoll_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbscoll_l(left, right, nullptr).value();
    }
    { // _mbscpy_s_l
        unsigned char destination[32] = "Ab,12";
        const unsigned char source[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbscpy_s_l(destination, 32U, source, nullptr).value();
    }
    { // _mbscspn_l
        const unsigned char text[] = "Ab,12";
        const unsigned char characterSet[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbscspn_l(text, characterSet, nullptr).value();
    }
    { // _mbsdec_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsdec_l(text, text + 1, nullptr).value();
    }
    { // _mbsicmp_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsicmp_l(left, right, nullptr).value();
    }
    { // _mbsicoll_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsicoll_l(left, right, nullptr).value();
    }
    { // _mbsinc_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsinc_l(text, nullptr).value();
    }
    { // _mbslen_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbslen_l(text, nullptr).value();
    }
    { // _mbslwr_s_l
        unsigned char text[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbslwr_s_l(text, 32U, nullptr).value();
    }
    { // _mbsnbcat_s_l
        unsigned char destination[32] = "Ab,12";
        const unsigned char source[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsnbcat_s_l(destination, 32U, source, 2U, nullptr).value();
    }
    { // _mbsnbcmp_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsnbcmp_l(left, right, 2U, nullptr).value();
    }
    { // _mbsnbcnt_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsnbcnt_l(text, 2U, nullptr).value();
    }
    { // _mbsnbcoll_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsnbcoll_l(left, right, 2U, nullptr).value();
    }
    { // _mbsnbcpy_s_l
        unsigned char destination[32] = "Ab,12";
        const unsigned char source[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsnbcpy_s_l(destination, 32U, source, 2U, nullptr).value();
    }
    { // _mbsnbicmp_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsnbicmp_l(left, right, 2U, nullptr).value();
    }
    { // _mbsnbicoll_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsnbicoll_l(left, right, 2U, nullptr).value();
    }
    { // _mbsnbset_s_l
        unsigned char destination[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsnbset_s_l(destination, 32U, 65U, 2U, nullptr).value();
    }
    { // _mbsncat_s_l
        unsigned char destination[32] = "Ab,12";
        const unsigned char source[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsncat_s_l(destination, 32U, source, 2U, nullptr).value();
    }
    { // _mbsnccnt_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsnccnt_l(text, 2U, nullptr).value();
    }
    { // _mbsncmp_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsncmp_l(left, right, 2U, nullptr).value();
    }
    { // _mbsncoll_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsncoll_l(left, right, 2U, nullptr).value();
    }
    { // _mbsncpy_s_l
        unsigned char destination[32] = "Ab,12";
        const unsigned char source[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsncpy_s_l(destination, 32U, source, 2U, nullptr).value();
    }
    { // _mbsnextc_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsnextc_l(text, nullptr).value();
    }
    { // _mbsnicmp_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsnicmp_l(left, right, 2U, nullptr).value();
    }
    { // _mbsnicoll_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsnicoll_l(left, right, 2U, nullptr).value();
    }
    { // _mbsninc_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsninc_l(text, 2U, nullptr).value();
    }
    { // _mbsnlen_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsnlen_l(text, 2U, nullptr).value();
    }
    { // _mbsnset_s_l
        unsigned char destination[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsnset_s_l(destination, 32U, 65U, 2U, nullptr).value();
    }
    { // _mbspbrk_l
        const unsigned char text[] = "Ab,12";
        const unsigned char characterSet[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbspbrk_l(text, characterSet, nullptr).value();
    }
    { // _mbsrchr_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsrchr_l(text, 65U, nullptr).value();
    }
    { // _mbsrev_l
        unsigned char text[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsrev_l(text, nullptr).value();
    }
    { // _mbsset_s_l
        unsigned char destination[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsset_s_l(destination, 32U, 65U, nullptr).value();
    }
    { // _mbsspn_l
        const unsigned char text[] = "Ab,12";
        const unsigned char characterSet[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsspn_l(text, characterSet, nullptr).value();
    }
    { // _mbsspnp_l
        const unsigned char text[] = "Ab,12";
        const unsigned char characterSet[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsspnp_l(text, characterSet, nullptr).value();
    }
    { // _mbsstr_l
        const unsigned char text[] = "Ab,12";
        const unsigned char needle[] = "b";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsstr_l(text, needle, nullptr).value();
    }
    { // _mbstok_l
        unsigned char text[32] = "Ab,12";
        const unsigned char delimiters[] = ",";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbstok_l(text, delimiters, nullptr).value();
    }
    { // _mbstok_s_l
        unsigned char text[32] = "Ab,12";
        const unsigned char delimiters[] = ",";
        unsigned char* context{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbstok_s_l(text, delimiters, &context, nullptr).value();
    }
    { // _mbstowcs_s_l
        std::size_t converted{};
        wchar_t destination[32] = L"Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbstowcs_s_l(&converted, destination, 32U, "Ab", 2U, nullptr).value();
    }
    { // _mbstrlen_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbstrlen_l("Ab,12", nullptr).value();
    }
    { // _mbstrnlen_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbstrnlen_l("Ab,12", 2U, nullptr).value();
    }
    { // _mbsupr_s_l
        unsigned char text[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbsupr_s_l(text, 32U, nullptr).value();
    }
    { // _mbtowc_l
        wchar_t destination[32] = L"Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_mbtowc_l(destination, "Ab", 2U, nullptr).value();
    }
    { // _memicmp_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_memicmp_l("AB", "ab", 2U, nullptr).value();
    }
    { // _o___conio_common_vcprintf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_conio_common_vcprintf().value();
    }
    { // _o___conio_common_vcprintf_p
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_conio_common_vcprintf_p().value();
    }
    { // _o___conio_common_vcprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_conio_common_vcprintf_s().value();
    }
    { // _o___conio_common_vcscanf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_conio_common_vcscanf().value();
    }
    { // _o___conio_common_vcwprintf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_conio_common_vcwprintf().value();
    }
    { // _o___conio_common_vcwprintf_p
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_conio_common_vcwprintf_p().value();
    }
    { // _o___conio_common_vcwprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_conio_common_vcwprintf_s().value();
    }
    { // _o___conio_common_vcwscanf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_conio_common_vcwscanf().value();
    }
    { // _o___stdio_common_vfprintf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vfprintf().value();
    }
    { // _o___stdio_common_vfprintf_p
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vfprintf_p().value();
    }
    { // _o___stdio_common_vfprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vfprintf_s().value();
    }
    { // _o___stdio_common_vfscanf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vfscanf().value();
    }
    { // _o___stdio_common_vfwprintf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vfwprintf().value();
    }
    { // _o___stdio_common_vfwprintf_p
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vfwprintf_p().value();
    }
    { // _o___stdio_common_vfwprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vfwprintf_s().value();
    }
    { // _o___stdio_common_vfwscanf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vfwscanf().value();
    }
    { // _o___stdio_common_vsnprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vsnprintf_s().value();
    }
    { // _o___stdio_common_vsnwprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vsnwprintf_s().value();
    }
    { // _o___stdio_common_vsprintf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vsprintf().value();
    }
    { // _o___stdio_common_vsprintf_p
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vsprintf_p().value();
    }
    { // _o___stdio_common_vsprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vsprintf_s().value();
    }
    { // _o___stdio_common_vsscanf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vsscanf().value();
    }
    { // _o___stdio_common_vswprintf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vswprintf().value();
    }
    { // _o___stdio_common_vswprintf_p
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vswprintf_p().value();
    }
    { // _o___stdio_common_vswprintf_s
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vswprintf_s().value();
    }
    { // _o___stdio_common_vswscanf
        // Resolve before entering the variadic function that owns the va_list.
        [[maybe_unused]] const auto formatFunction = CbNt::Layers::UcrtBase::Resolve_o_stdio_common_vswscanf().value();
    }
    { // _o__atodbl
        _CRT_DOUBLE converted{};
        char text[] = "12.5";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atodbl(&converted, text).value();
    }
    { // _o__atodbl_l
        _CRT_DOUBLE converted{};
        char text[] = "12.5";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atodbl_l(&converted, text, nullptr).value();
    }
    { // _o__atof_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atof_l("12.5", nullptr).value();
    }
    { // _o__atoflt
        _CRT_FLOAT converted{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atoflt(&converted, "12.5").value();
    }
    { // _o__atoflt_l
        _CRT_FLOAT converted{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atoflt_l(&converted, "12.5", nullptr).value();
    }
    { // _o__atoi64
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atoi64("12.5").value();
    }
    { // _o__atoi64_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atoi64_l("12.5", nullptr).value();
    }
    { // _o__atoi_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atoi_l("12.5", nullptr).value();
    }
    { // _o__atol_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atol_l("12.5", nullptr).value();
    }
    { // _o__atoldbl
        _LDOUBLE converted{};
        char text[] = "12.5";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atoldbl(&converted, text).value();
    }
    { // _o__atoldbl_l
        _LDOUBLE converted{};
        char text[] = "12.5";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atoldbl_l(&converted, text, nullptr).value();
    }
    { // _o__atoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atoll_l("12.5", nullptr).value();
    }
    { // _o__create_locale
        const auto owned = CbNt::Layers::UcrtBase::Invoke_o_create_locale(LC_ALL, "C").value();
        if (owned) CbNt::Layers::UcrtBase::Invoke_free_locale(owned).value();
    }
    { // _o__free_locale
        const auto owned = CbNt::Layers::UcrtBase::Invoke_create_locale(LC_ALL, "C").value();
        if (owned) CbNt::Layers::UcrtBase::Invoke_o_free_locale(owned).value();
    }
    { // _o__isctype
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_isctype(65, 1).value();
    }
    { // _o__isctype_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_isctype_l(65, 1, nullptr).value();
    }
    { // _o__isleadbyte_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_isleadbyte_l(0x81, nullptr).value();
    }
    { // _o__ismbbalnum
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbalnum(65).value();
    }
    { // _o__ismbbalnum_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbalnum_l(65, nullptr).value();
    }
    { // _o__ismbbalpha
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbalpha(65).value();
    }
    { // _o__ismbbalpha_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbalpha_l(65, nullptr).value();
    }
    { // _o__ismbbblank
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbblank(32).value();
    }
    { // _o__ismbbblank_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbblank_l(32, nullptr).value();
    }
    { // _o__ismbbgraph
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbgraph(65).value();
    }
    { // _o__ismbbgraph_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbgraph_l(65, nullptr).value();
    }
    { // _o__ismbbkalnum
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbkalnum(0xA6).value();
    }
    { // _o__ismbbkalnum_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbkalnum_l(0xA6, nullptr).value();
    }
    { // _o__ismbbkana
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbkana(0xA1).value();
    }
    { // _o__ismbbkana_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbkana_l(0xA1, nullptr).value();
    }
    { // _o__ismbbkprint
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbkprint(0xA1).value();
    }
    { // _o__ismbbkprint_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbkprint_l(0xA1, nullptr).value();
    }
    { // _o__ismbbkpunct
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbkpunct(0xA1).value();
    }
    { // _o__ismbbkpunct_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbkpunct_l(0xA1, nullptr).value();
    }
    { // _o__ismbblead
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbblead(0x81).value();
    }
    { // _o__ismbblead_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbblead_l(0x81, nullptr).value();
    }
    { // _o__ismbbprint
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbprint(65).value();
    }
    { // _o__ismbbprint_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbprint_l(65, nullptr).value();
    }
    { // _o__ismbbpunct
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbpunct(33).value();
    }
    { // _o__ismbbpunct_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbpunct_l(33, nullptr).value();
    }
    { // _o__ismbbtrail
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbtrail(64).value();
    }
    { // _o__ismbbtrail_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbbtrail_l(64, nullptr).value();
    }
    { // _o__ismbcalnum
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcalnum(65).value();
    }
    { // _o__ismbcalnum_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcalnum_l(65, nullptr).value();
    }
    { // _o__ismbcalpha
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcalpha(65).value();
    }
    { // _o__ismbcalpha_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcalpha_l(65, nullptr).value();
    }
    { // _o__ismbcblank
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcblank(32).value();
    }
    { // _o__ismbcblank_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcblank_l(32, nullptr).value();
    }
    { // _o__ismbcdigit
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcdigit(48).value();
    }
    { // _o__ismbcdigit_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcdigit_l(48, nullptr).value();
    }
    { // _o__ismbcgraph
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcgraph(65).value();
    }
    { // _o__ismbcgraph_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcgraph_l(65, nullptr).value();
    }
    { // _o__ismbchira
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbchira(0x829F).value();
    }
    { // _o__ismbchira_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbchira_l(0x829F, nullptr).value();
    }
    { // _o__ismbckata
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbckata(0x8340).value();
    }
    { // _o__ismbckata_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbckata_l(0x8340, nullptr).value();
    }
    { // _o__ismbcl0
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcl0(0x8140).value();
    }
    { // _o__ismbcl0_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcl0_l(0x8140, nullptr).value();
    }
    { // _o__ismbcl1
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcl1(0x889F).value();
    }
    { // _o__ismbcl1_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcl1_l(0x889F, nullptr).value();
    }
    { // _o__ismbcl2
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcl2(0x989F).value();
    }
    { // _o__ismbcl2_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcl2_l(0x989F, nullptr).value();
    }
    { // _o__ismbclegal
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbclegal(0x8140).value();
    }
    { // _o__ismbclegal_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbclegal_l(0x8140, nullptr).value();
    }
    { // _o__ismbclower
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbclower(98).value();
    }
    { // _o__ismbclower_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbclower_l(98, nullptr).value();
    }
    { // _o__ismbcprint
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcprint(65).value();
    }
    { // _o__ismbcprint_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcprint_l(65, nullptr).value();
    }
    { // _o__ismbcpunct
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcpunct(33).value();
    }
    { // _o__ismbcpunct_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcpunct_l(33, nullptr).value();
    }
    { // _o__ismbcspace
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcspace(32).value();
    }
    { // _o__ismbcspace_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcspace_l(32, nullptr).value();
    }
    { // _o__ismbcsymbol
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcsymbol(0x8141).value();
    }
    { // _o__ismbcsymbol_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcsymbol_l(0x8141, nullptr).value();
    }
    { // _o__ismbcupper
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcupper(65).value();
    }
    { // _o__ismbcupper_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbcupper_l(65, nullptr).value();
    }
    { // _o__ismbslead_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbslead_l(text, text + 1, nullptr).value();
    }
    { // _o__ismbstrail_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ismbstrail_l(text, text + 1, nullptr).value();
    }
    { // _o__iswctype_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iswctype_l(65, 1, nullptr).value();
    }
    { // _o__mbbtombc
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbbtombc(65).value();
    }
    { // _o__mbbtombc_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbbtombc_l(65, nullptr).value();
    }
    { // _o__mbbtype
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbbtype(0x82, 0).value();
    }
    { // _o__mbbtype_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbbtype_l(0x82, 0, nullptr).value();
    }
    { // _o__mbccpy_l
        unsigned char destination[32] = "Ab,12";
        const unsigned char source[] = "Ab";
        CbNt::Layers::UcrtBase::Invoke_o_mbccpy_l(destination, source, nullptr).value();
    }
    { // _o__mbccpy_s_l
        unsigned char destination[32] = "Ab,12";
        int bytesCopied{};
        const unsigned char source[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbccpy_s_l(destination, 32U, &bytesCopied, source, nullptr).value();
    }
    { // _o__mbcjistojms
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbcjistojms(0x2121).value();
    }
    { // _o__mbcjistojms_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbcjistojms_l(0x2121, nullptr).value();
    }
    { // _o__mbcjmstojis
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbcjmstojis(0x8140).value();
    }
    { // _o__mbcjmstojis_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbcjmstojis_l(0x8140, nullptr).value();
    }
    { // _o__mbclen_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbclen_l(text, nullptr).value();
    }
    { // _o__mbctohira
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbctohira(0x8340).value();
    }
    { // _o__mbctohira_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbctohira_l(0x8340, nullptr).value();
    }
    { // _o__mbctokata
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbctokata(0x829F).value();
    }
    { // _o__mbctokata_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbctokata_l(0x829F, nullptr).value();
    }
    { // _o__mbctolower
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbctolower(65).value();
    }
    { // _o__mbctolower_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbctolower_l(65, nullptr).value();
    }
    { // _o__mbctombb
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbctombb(0x8260).value();
    }
    { // _o__mbctombb_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbctombb_l(0x8260, nullptr).value();
    }
    { // _o__mbctoupper
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbctoupper(98).value();
    }
    { // _o__mbctoupper_l
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbctoupper_l(98, nullptr).value();
    }
    { // _o__mblen_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mblen_l("Ab", 2U, nullptr).value();
    }
    { // _o__mbsbtype_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsbtype_l(text, 2U, nullptr).value();
    }
    { // _o__mbscat_s_l
        unsigned char destination[32] = "Ab,12";
        const unsigned char source[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbscat_s_l(destination, 32U, source, nullptr).value();
    }
    { // _o__mbschr_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbschr_l(text, 65U, nullptr).value();
    }
    { // _o__mbscmp_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbscmp_l(left, right, nullptr).value();
    }
    { // _o__mbscoll_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbscoll_l(left, right, nullptr).value();
    }
    { // _o__mbscpy_s_l
        unsigned char destination[32] = "Ab,12";
        const unsigned char source[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbscpy_s_l(destination, 32U, source, nullptr).value();
    }
    { // _o__mbscspn_l
        const unsigned char text[] = "Ab,12";
        const unsigned char characterSet[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbscspn_l(text, characterSet, nullptr).value();
    }
    { // _o__mbsdec_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsdec_l(text, text + 1, nullptr).value();
    }
    { // _o__mbsicmp_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsicmp_l(left, right, nullptr).value();
    }
    { // _o__mbsicoll_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsicoll_l(left, right, nullptr).value();
    }
    { // _o__mbsinc_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsinc_l(text, nullptr).value();
    }
    { // _o__mbslen_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbslen_l(text, nullptr).value();
    }
    { // _o__mbslwr_s_l
        unsigned char text[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbslwr_s_l(text, 32U, nullptr).value();
    }
    { // _o__mbsnbcat_s_l
        unsigned char destination[32] = "Ab,12";
        const unsigned char source[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsnbcat_s_l(destination, 32U, source, 2U, nullptr).value();
    }
    { // _o__mbsnbcmp_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsnbcmp_l(left, right, 2U, nullptr).value();
    }
    { // _o__mbsnbcnt_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsnbcnt_l(text, 2U, nullptr).value();
    }
    { // _o__mbsnbcoll_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsnbcoll_l(left, right, 2U, nullptr).value();
    }
    { // _o__mbsnbcpy_s_l
        unsigned char destination[32] = "Ab,12";
        const unsigned char source[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsnbcpy_s_l(destination, 32U, source, 2U, nullptr).value();
    }
    { // _o__mbsnbicmp_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsnbicmp_l(left, right, 2U, nullptr).value();
    }
    { // _o__mbsnbicoll_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsnbicoll_l(left, right, 2U, nullptr).value();
    }
    { // _o__mbsnbset_s_l
        unsigned char destination[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsnbset_s_l(destination, 32U, 65U, 2U, nullptr).value();
    }
    { // _o__mbsncat_s_l
        unsigned char destination[32] = "Ab,12";
        const unsigned char source[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsncat_s_l(destination, 32U, source, 2U, nullptr).value();
    }
    { // _o__mbsnccnt_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsnccnt_l(text, 2U, nullptr).value();
    }
    { // _o__mbsncmp_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsncmp_l(left, right, 2U, nullptr).value();
    }
    { // _o__mbsncoll_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsncoll_l(left, right, 2U, nullptr).value();
    }
    { // _o__mbsncpy_s_l
        unsigned char destination[32] = "Ab,12";
        const unsigned char source[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsncpy_s_l(destination, 32U, source, 2U, nullptr).value();
    }
    { // _o__mbsnextc_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsnextc_l(text, nullptr).value();
    }
    { // _o__mbsnicmp_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsnicmp_l(left, right, 2U, nullptr).value();
    }
    { // _o__mbsnicoll_l
        const unsigned char left[] = "AB";
        const unsigned char right[] = "ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsnicoll_l(left, right, 2U, nullptr).value();
    }
    { // _o__mbsninc_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsninc_l(text, 2U, nullptr).value();
    }
    { // _o__mbsnlen_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsnlen_l(text, 2U, nullptr).value();
    }
    { // _o__mbsnset_s_l
        unsigned char destination[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsnset_s_l(destination, 32U, 65U, 2U, nullptr).value();
    }
    { // _o__mbspbrk_l
        const unsigned char text[] = "Ab,12";
        const unsigned char characterSet[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbspbrk_l(text, characterSet, nullptr).value();
    }
    { // _o__mbsrchr_l
        const unsigned char text[] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsrchr_l(text, 65U, nullptr).value();
    }
    { // _o__mbsrev_l
        unsigned char text[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsrev_l(text, nullptr).value();
    }
    { // _o__mbsset_s_l
        unsigned char destination[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsset_s_l(destination, 32U, 65U, nullptr).value();
    }
    { // _o__mbsspn_l
        const unsigned char text[] = "Ab,12";
        const unsigned char characterSet[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsspn_l(text, characterSet, nullptr).value();
    }
    { // _o__mbsspnp_l
        const unsigned char text[] = "Ab,12";
        const unsigned char characterSet[] = "Ab";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsspnp_l(text, characterSet, nullptr).value();
    }
    { // _o__mbsstr_l
        const unsigned char text[] = "Ab,12";
        const unsigned char needle[] = "b";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsstr_l(text, needle, nullptr).value();
    }
    { // _o__mbstok_l
        unsigned char text[32] = "Ab,12";
        const unsigned char delimiters[] = ",";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbstok_l(text, delimiters, nullptr).value();
    }
    { // _o__mbstok_s_l
        unsigned char text[32] = "Ab,12";
        const unsigned char delimiters[] = ",";
        unsigned char* context{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbstok_s_l(text, delimiters, &context, nullptr).value();
    }
    { // _o__mbstowcs_s_l
        std::size_t converted{};
        wchar_t destination[32] = L"Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbstowcs_s_l(&converted, destination, 32U, "Ab", 2U, nullptr).value();
    }
    { // _o__mbstrlen_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbstrlen_l("Ab,12", nullptr).value();
    }
    { // _o__mbstrnlen_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbstrnlen_l("Ab,12", 2U, nullptr).value();
    }
    { // _o__mbsupr_s_l
        unsigned char text[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbsupr_s_l(text, 32U, nullptr).value();
    }
    { // _o__mbtowc_l
        wchar_t destination[32] = L"Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_mbtowc_l(destination, "Ab", 2U, nullptr).value();
    }
    { // _o__memicmp_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_memicmp_l("AB", "ab", 2U, nullptr).value();
    }
    { // _o__strcoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strcoll_l("AB", "ab", nullptr).value();
    }
    { // _o__strftime_l
        char destination[32] = "Ab,12";
        std::tm date{};
        date.tm_year = 124;
        date.tm_mday = 1;
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strftime_l(destination, 32U, "%Y", &date, nullptr).value();
    }
    { // _o__stricmp_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_stricmp_l("AB", "ab", nullptr).value();
    }
    { // _o__stricoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_stricoll_l("AB", "ab", nullptr).value();
    }
    { // _o__strlwr_s_l
        char text[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strlwr_s_l(text, 32U, nullptr).value();
    }
    { // _o__strncoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strncoll_l("AB", "ab", 2U, nullptr).value();
    }
    { // _o__strnicmp_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strnicmp_l("AB", "ab", 2U, nullptr).value();
    }
    { // _o__strnicoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strnicoll_l("AB", "ab", 2U, nullptr).value();
    }
    { // _o__strtod_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtod_l("12.5", &end, nullptr).value();
    }
    { // _o__strtof_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtof_l("12.5", &end, nullptr).value();
    }
    { // _o__strtoi64
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtoi64("12.5", &end, 10).value();
    }
    { // _o__strtoi64_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtoi64_l("12.5", &end, 10, nullptr).value();
    }
    { // _o__strtol_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtol_l("12.5", &end, 10, nullptr).value();
    }
    { // _o__strtold_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtold_l("12.5", &end, nullptr).value();
    }
    { // _o__strtoll_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtoll_l("12.5", &end, 10, nullptr).value();
    }
    { // _o__strtoui64
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtoui64("12.5", &end, 10).value();
    }
    { // _o__strtoui64_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtoui64_l("12.5", &end, 10, nullptr).value();
    }
    { // _o__strtoul_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtoul_l("12.5", &end, 10, nullptr).value();
    }
    { // _o__strtoull_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtoull_l("12.5", &end, 10, nullptr).value();
    }
    { // _o__strupr_s_l
        char text[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strupr_s_l(text, 32U, nullptr).value();
    }
    { // _o__strxfrm_l
        char destination[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strxfrm_l(destination, "Ab", 32U, nullptr).value();
    }
    { // _o__tolower
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_tolower(65).value();
    }
    { // _o__tolower_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_tolower_l(65, nullptr).value();
    }
    { // _o__toupper
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_toupper(97).value();
    }
    { // _o__toupper_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_toupper_l(98, nullptr).value();
    }
    { // _o__towlower_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_towlower_l(65, nullptr).value();
    }
    { // _o__towupper_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_towupper_l(98, nullptr).value();
    }
    { // _o__wcreate_locale
        const auto owned = CbNt::Layers::UcrtBase::Invoke_o_wcreate_locale(LC_ALL, L"C").value();
        if (owned) CbNt::Layers::UcrtBase::Invoke_free_locale(owned).value();
    }
    { // _o__wcscoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcscoll_l(L"AB", L"ab", nullptr).value();
    }
    { // _o__wcsftime_l
        wchar_t destination[32] = L"Ab,12";
        std::tm date{};
        date.tm_year = 124;
        date.tm_mday = 1;
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcsftime_l(destination, 32U, L"%Y", &date, nullptr).value();
    }
    { // _o__wcsicmp_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcsicmp_l(L"AB", L"ab", nullptr).value();
    }
    { // _o__wcsicoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcsicoll_l(L"AB", L"ab", nullptr).value();
    }
    { // _o__wcslwr_s_l
        wchar_t text[32] = L"Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcslwr_s_l(text, 32U, nullptr).value();
    }
    { // _o__wcsncoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcsncoll_l(L"AB", L"ab", 2U, nullptr).value();
    }
    { // _o__wcsnicmp_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcsnicmp_l(L"AB", L"ab", 2U, nullptr).value();
    }
    { // _o__wcsnicoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcsnicoll_l(L"AB", L"ab", 2U, nullptr).value();
    }
    { // _o__wcstod_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstod_l(L"12.5", &end, nullptr).value();
    }
    { // _o__wcstof_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstof_l(L"12.5", &end, nullptr).value();
    }
    { // _o__wcstoi64
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstoi64(L"12.5", &end, 10).value();
    }
    { // _o__wcstoi64_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstoi64_l(L"12.5", &end, 10, nullptr).value();
    }
    { // _o__wcstol_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstol_l(L"12.5", &end, 10, nullptr).value();
    }
    { // _o__wcstold_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstold_l(L"12.5", &end, nullptr).value();
    }
    { // _o__wcstoll_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstoll_l(L"12.5", &end, 10, nullptr).value();
    }
    { // _o__wcstombs_s_l
        std::size_t converted{};
        char destination[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstombs_s_l(&converted, destination, 32U, L"Ab", 2U, nullptr).value();
    }
    { // _o__wcstoui64
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstoui64(L"12.5", &end, 10).value();
    }
    { // _o__wcstoui64_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstoui64_l(L"12.5", &end, 10, nullptr).value();
    }
    { // _o__wcstoul_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstoul_l(L"12.5", &end, 10, nullptr).value();
    }
    { // _o__wcstoull_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstoull_l(L"12.5", &end, 10, nullptr).value();
    }
    { // _o__wcsupr_s_l
        wchar_t text[32] = L"Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcsupr_s_l(text, 32U, nullptr).value();
    }
    { // _o__wcsxfrm_l
        wchar_t destination[32] = L"Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcsxfrm_l(destination, L"Ab", 32U, nullptr).value();
    }
    { // _o__wctomb_l
        char destination[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wctomb_l(destination, L'A', nullptr).value();
    }
    { // _o__wctomb_s_l
        int bytesWritten{};
        char destination[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wctomb_s_l(&bytesWritten, destination, 32U, L'A', nullptr).value();
    }
    { // _o__wtof
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wtof(L"12.5").value();
    }
    { // _o__wtof_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wtof_l(L"12.5", nullptr).value();
    }
    { // _o__wtoi
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wtoi(L"12.5").value();
    }
    { // _o__wtoi64
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wtoi64(L"12.5").value();
    }
    { // _o__wtoi64_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wtoi64_l(L"12.5", nullptr).value();
    }
    { // _o__wtoi_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wtoi_l(L"12.5", nullptr).value();
    }
    { // _o__wtol
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wtol(L"12.5").value();
    }
    { // _o__wtol_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wtol_l(L"12.5", nullptr).value();
    }
    { // _o__wtoll
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wtoll(L"12.5").value();
    }
    { // _o__wtoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wtoll_l(L"12.5", nullptr).value();
    }
    { // _o_atof
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atof("12.5").value();
    }
    { // _o_atoi
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atoi("12.5").value();
    }
    { // _o_atol
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atol("12.5").value();
    }
    { // _o_atoll
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_atoll("12.5").value();
    }
    { // _o_btowc
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_btowc(-1).value();
    }
    { // _o_is_wctype
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_is_wctype(65, 1).value();
    }
    { // _o_isalnum
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_isalnum(65).value();
    }
    { // _o_isalpha
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_isalpha(65).value();
    }
    { // _o_isblank
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_isblank(32).value();
    }
    { // _o_iscntrl
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iscntrl(9).value();
    }
    { // _o_isdigit
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_isdigit(48).value();
    }
    { // _o_isgraph
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_isgraph(65).value();
    }
    { // _o_isleadbyte
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_isleadbyte(0x81).value();
    }
    { // _o_islower
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_islower(98).value();
    }
    { // _o_isprint
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_isprint(65).value();
    }
    { // _o_ispunct
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_ispunct(33).value();
    }
    { // _o_isspace
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_isspace(32).value();
    }
    { // _o_isupper
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_isupper(65).value();
    }
    { // _o_iswalnum
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iswalnum(65).value();
    }
    { // _o_iswalpha
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iswalpha(65).value();
    }
    { // _o_iswascii
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iswascii(0).value();
    }
    { // _o_iswblank
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iswblank(32).value();
    }
    { // _o_iswcntrl
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iswcntrl(9).value();
    }
    { // _o_iswctype
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iswctype(65, 1).value();
    }
    { // _o_iswdigit
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iswdigit(48).value();
    }
    { // _o_iswgraph
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iswgraph(65).value();
    }
    { // _o_iswlower
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iswlower(98).value();
    }
    { // _o_iswprint
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iswprint(65).value();
    }
    { // _o_iswpunct
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iswpunct(33).value();
    }
    { // _o_iswspace
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iswspace(32).value();
    }
    { // _o_iswupper
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iswupper(65).value();
    }
    { // _o_iswxdigit
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_iswxdigit(65).value();
    }
    { // _o_isxdigit
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_isxdigit(65).value();
    }
    { // _o_localeconv
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_localeconv().value();
    }
    { // _o_strtod
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtod("12.5", &end).value();
    }
    { // _o_strtof
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtof("12.5", &end).value();
    }
    { // _o_strtol
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtol("12.5", &end, 10).value();
    }
    { // _o_strtold
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtold("12.5", &end).value();
    }
    { // _o_strtoll
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtoll("12.5", &end, 10).value();
    }
    { // _o_strtoul
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtoul("12.5", &end, 10).value();
    }
    { // _o_strtoull
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_strtoull("12.5", &end, 10).value();
    }
    { // _o_tolower
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_tolower_Ord1700(65).value();
    }
    { // _o_toupper
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_toupper_Ord1701(98).value();
    }
    { // _o_towlower
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_towlower(65).value();
    }
    { // _o_towupper
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_towupper(98).value();
    }
    { // _o_wcstod
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstod(L"12.5", &end).value();
    }
    { // _o_wcstof
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstof(L"12.5", &end).value();
    }
    { // _o_wcstol
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstol(L"12.5", &end, 10).value();
    }
    { // _o_wcstold
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstold(L"12.5", &end).value();
    }
    { // _o_wcstoll
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstoll(L"12.5", &end, 10).value();
    }
    { // _o_wcstoul
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstoul(L"12.5", &end, 10).value();
    }
    { // _o_wcstoull
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wcstoull(L"12.5", &end, 10).value();
    }
    { // _o_wctob
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_o_wctob(0xFFFF).value();
    }
    { // _strcoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strcoll_l("AB", "ab", nullptr).value();
    }
    { // _strftime_l
        char destination[32] = "Ab,12";
        std::tm date{};
        date.tm_year = 124;
        date.tm_mday = 1;
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strftime_l(destination, 32U, "%Y", &date, nullptr).value();
    }
    { // _stricmp_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_stricmp_l("AB", "ab", nullptr).value();
    }
    { // _stricoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_stricoll_l("AB", "ab", nullptr).value();
    }
    { // _strlwr_s_l
        char text[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strlwr_s_l(text, 32U, nullptr).value();
    }
    { // _strncoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strncoll_l("AB", "ab", 2U, nullptr).value();
    }
    { // _strnicmp_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strnicmp_l("AB", "ab", 2U, nullptr).value();
    }
    { // _strnicoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strnicoll_l("AB", "ab", 2U, nullptr).value();
    }
    { // _strtod_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strtod_l("12.5", &end, nullptr).value();
    }
    { // _strtof_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strtof_l("12.5", &end, nullptr).value();
    }
    { // _strtoi64
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strtoi64("12.5", &end, 10).value();
    }
    { // _strtoi64_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strtoi64_l("12.5", &end, 10, nullptr).value();
    }
    { // _strtoimax_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strtoimax_l("12.5", &end, 10, nullptr).value();
    }
    { // _strtol_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strtol_l("12.5", &end, 10, nullptr).value();
    }
    { // _strtold_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strtold_l("12.5", &end, nullptr).value();
    }
    { // _strtoll_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strtoll_l("12.5", &end, 10, nullptr).value();
    }
    { // _strtoui64
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strtoui64("12.5", &end, 10).value();
    }
    { // _strtoui64_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strtoui64_l("12.5", &end, 10, nullptr).value();
    }
    { // _strtoul_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strtoul_l("12.5", &end, 10, nullptr).value();
    }
    { // _strtoull_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strtoull_l("12.5", &end, 10, nullptr).value();
    }
    { // _strtoumax_l
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strtoumax_l("12.5", &end, 10, nullptr).value();
    }
    { // _strupr_s_l
        char text[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strupr_s_l(text, 32U, nullptr).value();
    }
    { // _strxfrm_l
        char destination[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_strxfrm_l(destination, "Ab", 32U, nullptr).value();
    }
    { // _tolower
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_tolower(65).value();
    }
    { // _tolower_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_tolower_l(65, nullptr).value();
    }
    { // _toupper
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_toupper(97).value();
    }
    { // _toupper_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_toupper_l(98, nullptr).value();
    }
    { // _towlower_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_towlower_l(65, nullptr).value();
    }
    { // _towupper_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_towupper_l(98, nullptr).value();
    }
    { // _wcreate_locale
        const auto owned = CbNt::Layers::UcrtBase::Invoke_wcreate_locale(LC_ALL, L"C").value();
        if (owned) CbNt::Layers::UcrtBase::Invoke_free_locale(owned).value();
    }
    { // _wcscoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcscoll_l(L"AB", L"ab", nullptr).value();
    }
    { // _wcsftime_l
        wchar_t destination[32] = L"Ab,12";
        std::tm date{};
        date.tm_year = 124;
        date.tm_mday = 1;
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcsftime_l(destination, 32U, L"%Y", &date, nullptr).value();
    }
    { // _wcsicmp_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcsicmp_l(L"AB", L"ab", nullptr).value();
    }
    { // _wcsicoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcsicoll_l(L"AB", L"ab", nullptr).value();
    }
    { // _wcslwr_s_l
        wchar_t text[32] = L"Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcslwr_s_l(text, 32U, nullptr).value();
    }
    { // _wcsncoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcsncoll_l(L"AB", L"ab", 2U, nullptr).value();
    }
    { // _wcsnicmp_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcsnicmp_l(L"AB", L"ab", 2U, nullptr).value();
    }
    { // _wcsnicoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcsnicoll_l(L"AB", L"ab", 2U, nullptr).value();
    }
    { // _wcstod_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcstod_l(L"12.5", &end, nullptr).value();
    }
    { // _wcstof_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcstof_l(L"12.5", &end, nullptr).value();
    }
    { // _wcstoi64
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcstoi64(L"12.5", &end, 10).value();
    }
    { // _wcstoi64_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcstoi64_l(L"12.5", &end, 10, nullptr).value();
    }
    { // _wcstoimax_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcstoimax_l(L"12.5", &end, 10, nullptr).value();
    }
    { // _wcstol_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcstol_l(L"12.5", &end, 10, nullptr).value();
    }
    { // _wcstold_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcstold_l(L"12.5", &end, nullptr).value();
    }
    { // _wcstoll_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcstoll_l(L"12.5", &end, 10, nullptr).value();
    }
    { // _wcstombs_s_l
        std::size_t converted{};
        char destination[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcstombs_s_l(&converted, destination, 32U, L"Ab", 2U, nullptr).value();
    }
    { // _wcstoui64
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcstoui64(L"12.5", &end, 10).value();
    }
    { // _wcstoui64_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcstoui64_l(L"12.5", &end, 10, nullptr).value();
    }
    { // _wcstoul_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcstoul_l(L"12.5", &end, 10, nullptr).value();
    }
    { // _wcstoull_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcstoull_l(L"12.5", &end, 10, nullptr).value();
    }
    { // _wcstoumax_l
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcstoumax_l(L"12.5", &end, 10, nullptr).value();
    }
    { // _wcsupr_s_l
        wchar_t text[32] = L"Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcsupr_s_l(text, 32U, nullptr).value();
    }
    { // _wcsxfrm_l
        wchar_t destination[32] = L"Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wcsxfrm_l(destination, L"Ab", 32U, nullptr).value();
    }
    { // _wctomb_l
        char destination[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wctomb_l(destination, L'A', nullptr).value();
    }
    { // _wctomb_s_l
        int bytesWritten{};
        char destination[32] = "Ab,12";
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wctomb_s_l(&bytesWritten, destination, 32U, L'A', nullptr).value();
    }
    { // _wtof
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wtof(L"12.5").value();
    }
    { // _wtof_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wtof_l(L"12.5", nullptr).value();
    }
    { // _wtoi
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wtoi(L"12.5").value();
    }
    { // _wtoi64
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wtoi64(L"12.5").value();
    }
    { // _wtoi64_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wtoi64_l(L"12.5", nullptr).value();
    }
    { // _wtoi_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wtoi_l(L"12.5", nullptr).value();
    }
    { // _wtol
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wtol(L"12.5").value();
    }
    { // _wtol_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wtol_l(L"12.5", nullptr).value();
    }
    { // _wtoll
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wtoll(L"12.5").value();
    }
    { // _wtoll_l
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoke_wtoll_l(L"12.5", nullptr).value();
    }
    { // atof
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeatof("12.5").value();
    }
    { // atoi
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeatoi("12.5").value();
    }
    { // atol
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeatol("12.5").value();
    }
    { // atoll
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeatoll("12.5").value();
    }
    { // btowc
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokebtowc(-1).value();
    }
    { // is_wctype
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeis_wctype(65, 1).value();
    }
    { // isalnum
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeisalnum(65).value();
    }
    { // isalpha
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeisalpha(65).value();
    }
    { // isblank
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeisblank(32).value();
    }
    { // iscntrl
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeiscntrl(9).value();
    }
    { // isdigit
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeisdigit(48).value();
    }
    { // isgraph
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeisgraph(65).value();
    }
    { // isleadbyte
        // Use code page 932 for the Japanese character examples.
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeisleadbyte(0x81).value();
    }
    { // islower
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeislower(98).value();
    }
    { // isprint
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeisprint(65).value();
    }
    { // ispunct
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeispunct(33).value();
    }
    { // isspace
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeisspace(32).value();
    }
    { // isupper
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeisupper(65).value();
    }
    { // iswalnum
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeiswalnum(65).value();
    }
    { // iswalpha
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeiswalpha(65).value();
    }
    { // iswascii
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeiswascii(0).value();
    }
    { // iswblank
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeiswblank(32).value();
    }
    { // iswcntrl
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeiswcntrl(9).value();
    }
    { // iswctype
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeiswctype(65, 1).value();
    }
    { // iswdigit
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeiswdigit(48).value();
    }
    { // iswgraph
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeiswgraph(65).value();
    }
    { // iswlower
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeiswlower(98).value();
    }
    { // iswprint
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeiswprint(65).value();
    }
    { // iswpunct
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeiswpunct(33).value();
    }
    { // iswspace
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeiswspace(32).value();
    }
    { // iswupper
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeiswupper(65).value();
    }
    { // iswxdigit
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeiswxdigit(65).value();
    }
    { // isxdigit
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokeisxdigit(65).value();
    }
    { // localeconv
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokelocaleconv().value();
    }
    { // strtod
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokestrtod("12.5", &end).value();
    }
    { // strtof
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokestrtof("12.5", &end).value();
    }
    { // strtoimax
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokestrtoimax("12.5", &end, 10).value();
    }
    { // strtol
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokestrtol("12.5", &end, 10).value();
    }
    { // strtold
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokestrtold("12.5", &end).value();
    }
    { // strtoll
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokestrtoll("12.5", &end, 10).value();
    }
    { // strtoul
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokestrtoul("12.5", &end, 10).value();
    }
    { // strtoull
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokestrtoull("12.5", &end, 10).value();
    }
    { // strtoumax
        char* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokestrtoumax("12.5", &end, 10).value();
    }
    { // tolower
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoketolower(65).value();
    }
    { // toupper
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoketoupper(98).value();
    }
    { // towctrans
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoketowctrans(65, 1).value();
    }
    { // towlower
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoketowlower(65).value();
    }
    { // towupper
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invoketowupper(98).value();
    }
    { // wcstod
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokewcstod(L"12.5", &end).value();
    }
    { // wcstof
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokewcstof(L"12.5", &end).value();
    }
    { // wcstoimax
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokewcstoimax(L"12.5", &end, 10).value();
    }
    { // wcstol
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokewcstol(L"12.5", &end, 10).value();
    }
    { // wcstold
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokewcstold(L"12.5", &end).value();
    }
    { // wcstoll
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokewcstoll(L"12.5", &end, 10).value();
    }
    { // wcstoul
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokewcstoul(L"12.5", &end, 10).value();
    }
    { // wcstoull
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokewcstoull(L"12.5", &end, 10).value();
    }
    { // wcstoumax
        wchar_t* end{};
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokewcstoumax(L"12.5", &end, 10).value();
    }
    { // wctob
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokewctob(0xFFFF).value();
    }
    { // wctrans
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokewctrans("tolower").value();
    }
    { // wctype
        [[maybe_unused]] const auto result = CbNt::Layers::UcrtBase::Invokewctype("upper").value();
    }
}
} // namespace
