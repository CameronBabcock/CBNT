/// @file FuncBatch1_UcrtBase_StrAndStdlib.cpp
/// @brief End-to-end functional Google Tests for ucrtbase.dll narrow/wide/multibyte strings,
///        memory, integer & UTF conversion, heap, sort/search, bit/div, FENV, errno & locale.

#include "../../Common/SubsystemFixtures.h"
#include "../../../Include/Layers/UcrtBaseExports.h"

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <array>
#include <bit>
#include <cfenv>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <string>

namespace
{
using namespace CbNt::Layers;
using namespace CbNt::Layers::UcrtBase;
using namespace CbNt::Testing;

class ScopedCrtLoc final
{
public:
    ScopedCrtLoc() noexcept
    {
        const auto r = Invoke_create_locale(0, "C");
        if (r.has_value()) { m_loc = *r; }
    }
    ~ScopedCrtLoc() noexcept { if (m_loc != nullptr) { Invoke_free_locale(m_loc).value(); } }
    [[nodiscard]] _locale_t Get() const noexcept { return m_loc; }
    [[nodiscard]] bool Valid() const noexcept { return m_loc != nullptr; }
private:
    _locale_t m_loc{ nullptr };
};

int __cdecl CmpInt32(const void* const a, const void* const b) noexcept
{
    std::int32_t va = 0; std::int32_t vb = 0;
    std::memcpy(&va, a, sizeof(va)); std::memcpy(&vb, b, sizeof(vb));
    return (va < vb) ? -1 : ((va > vb) ? 1 : 0);
}

int __cdecl CmpInt32Ctx(void* const ctx, const void* const a, const void* const b) noexcept
{
    static_cast<void>(ctx);
    return CmpInt32(a, b);
}
} // namespace

TEST(Func_UcrtBase_StrAndStdlib, MemoryAndNarrowStringsWithSecureAndLocaleModes)
{
    ScopedCrtLoc loc; ASSERT_TRUE(loc.Valid());
    {
        std::array<char, 32U> a{}; std::array<char, 32U> b{};
        EXPECT_EQ(Invokememset(a.data(), 'X', 8U).value(), a.data()); EXPECT_EQ(a[7], 'X');
        EXPECT_EQ(Invoke_o_memset(a.data(), 'X', 8U).value(), a.data()); EXPECT_EQ(a[7], 'X');
        EXPECT_EQ(Invokememcpy(b.data(), "CbNt1234", 9U).value(), b.data()); EXPECT_STREQ(b.data(), "CbNt1234");
        EXPECT_EQ(Invokememcpy_s(a.data(), a.size(), "HelloMem", 9U).value(), 0); EXPECT_STREQ(a.data(), "HelloMem");
        EXPECT_NE(Invokememcpy_s(a.data(), 2U, "HelloMem", 9U).value(), 0);
        EXPECT_EQ(Invoke_o_memcpy_s(a.data(), a.size(), "HelloMem", 9U).value(), 0); EXPECT_STREQ(a.data(), "HelloMem");
        EXPECT_NE(Invoke_o_memcpy_s(a.data(), 2U, "HelloMem", 9U).value(), 0); EXPECT_EQ(a[0], '\0');
        EXPECT_EQ(Invokememcpy(a.data(), "HelloMem", 9U).value(), a.data());
        EXPECT_EQ(Invokememmove(a.data() + 2U, a.data(), 5U).value(), a.data() + 2U); EXPECT_EQ(a[2], 'H');
        EXPECT_EQ(Invokememmove_s(b.data(), b.size(), "MoveTest", 9U).value(), 0); EXPECT_STREQ(b.data(), "MoveTest");
        EXPECT_NE(Invokememmove_s(b.data(), 2U, "MoveTest", 9U).value(), 0);
        EXPECT_EQ(Invokememcmp("abcd", "abcd", 4U).value(), 0); EXPECT_LT(Invokememcmp("abca", "abcd", 4U).value(), 0);
        { const char* s = "abcdef"; EXPECT_EQ(Invokememchr(s, 'd', 6U).value(), s + 3); EXPECT_EQ(Invokememchr(s, 'z', 6U).value(), nullptr); }
        { std::array<char, 16U> mc{}; EXPECT_NE(Invoke_memccpy(mc.data(), "ab:cd", ':', 5U).value(), nullptr); EXPECT_EQ(mc[2], ':'); }
        EXPECT_EQ(Invoke_memicmp("AbCd", "aBcD", 4U).value(), 0);
        EXPECT_EQ(Invoke_o_memicmp("AbCd", "aBcD", 4U).value(), 0);
        EXPECT_EQ(Invoke_memicmp_l("AbCd", "aBcD", 4U, loc.Get()).value(), 0);
        EXPECT_EQ(Invoke_o_memicmp_l("AbCd", "aBcD", 4U, loc.Get()).value(), 0);
    }
    {
        EXPECT_EQ(Invokestrlen("CbNtApi").value(), 7U);
        EXPECT_EQ(Invokestrnlen("CbNtApi", 4U).value(), 4U); EXPECT_EQ(Invokestrnlen("CbNtApi", 20U).value(), 7U);
        EXPECT_EQ(Invoke_strncnt("CbNtApi", 4U).value(), 4U);
        { char d[32]{}; EXPECT_EQ(Invokestrcpy(d, "Alpha").value(), d); EXPECT_STREQ(d, "Alpha"); }
        { char d[32]{}; EXPECT_EQ(Invokestrcpy_s(d, sizeof(d), "Alpha").value(), 0); EXPECT_STREQ(d, "Alpha"); EXPECT_NE(Invokestrcpy_s(d, 2U, "Alpha").value(), 0); }
        { char d[32]{}; EXPECT_EQ(Invoke_o_strcpy_s(d, sizeof(d), "Alpha").value(), 0); EXPECT_STREQ(d, "Alpha"); EXPECT_NE(Invoke_o_strcpy_s(d, 2U, "Alpha").value(), 0); }
        { char d[32]{}; EXPECT_EQ(Invokestrncpy(d, "AlphaBeta", 5U).value(), d); EXPECT_EQ(std::memcmp(d, "Alpha", 5U), 0); }
        { char d[32]{}; EXPECT_EQ(Invokestrncpy_s(d, sizeof(d), "AlphaBeta", 5U).value(), 0); EXPECT_STREQ(d, "Alpha"); }
        { char d[32]{}; EXPECT_EQ(Invoke_o_strncpy_s(d, sizeof(d), "AlphaBeta", 5U).value(), 0); EXPECT_STREQ(d, "Alpha"); }
        { char d[32] = "Hi"; EXPECT_EQ(Invokestrcat(d, "There").value(), d); EXPECT_STREQ(d, "HiThere"); }
        { char d[32] = "Hi"; EXPECT_EQ(Invokestrcat_s(d, sizeof(d), "There").value(), 0); EXPECT_STREQ(d, "HiThere"); EXPECT_NE(Invokestrcat_s(d, 4U, "There").value(), 0); }
        { char d[32] = "Hi"; EXPECT_EQ(Invoke_o_strcat_s(d, sizeof(d), "There").value(), 0); EXPECT_STREQ(d, "HiThere"); EXPECT_NE(Invoke_o_strcat_s(d, 4U, "There").value(), 0); }
        { char d[32] = "Hi"; EXPECT_EQ(Invokestrncat(d, "ThereAll", 5U).value(), d); EXPECT_STREQ(d, "HiThere"); }
        { char d[32] = "Hi"; EXPECT_EQ(Invokestrncat_s(d, sizeof(d), "ThereAll", 5U).value(), 0); EXPECT_STREQ(d, "HiThere"); }
        { char d[32] = "Hi"; EXPECT_EQ(Invoke_o_strncat_s(d, sizeof(d), "ThereAll", 5U).value(), 0); EXPECT_STREQ(d, "HiThere"); }
        EXPECT_EQ(Invokestrcmp("abc", "abc").value(), 0); EXPECT_LT(Invokestrcmp("abb", "abc").value(), 0);
        EXPECT_EQ(Invokestrncmp("abcX", "abcY", 3U).value(), 0); EXPECT_LT(Invokestrncmp("abcX", "abcY", 4U).value(), 0);
        EXPECT_EQ(Invoke_stricmp("CbNt", "cbnt").value(), 0);
        EXPECT_EQ(Invoke_o_stricmp("CbNt", "cbnt").value(), 0);
        EXPECT_EQ(Invoke_stricmp_l("CbNt", "cbnt", loc.Get()).value(), 0);
        EXPECT_EQ(Invoke_o_stricmp_l("CbNt", "cbnt", loc.Get()).value(), 0);
        EXPECT_EQ(Invoke_strnicmp("CbNt1", "cbnt2", 4U).value(), 0);
        EXPECT_EQ(Invoke_o_strnicmp("CbNt1", "cbnt2", 4U).value(), 0);
        EXPECT_EQ(Invoke_strnicmp_l("CbNt1", "cbnt2", 4U, loc.Get()).value(), 0);
        EXPECT_EQ(Invoke_o_strnicmp_l("CbNt1", "cbnt2", 4U, loc.Get()).value(), 0);
        EXPECT_EQ(Invokestrcoll("abc", "abc").value(), 0);
        EXPECT_EQ(Invoke_o_strcoll("abc", "abc").value(), 0);
        EXPECT_EQ(Invoke_strcoll_l("abc", "abc", loc.Get()).value(), 0);
        EXPECT_EQ(Invoke_o_strcoll_l("abc", "abc", loc.Get()).value(), 0);
        EXPECT_EQ(Invoke_stricoll("Abc", "abc").value(), 0);
        EXPECT_EQ(Invoke_o_stricoll("Abc", "abc").value(), 0);
        EXPECT_EQ(Invoke_stricoll_l("Abc", "abc", loc.Get()).value(), 0);
        EXPECT_EQ(Invoke_o_stricoll_l("Abc", "abc", loc.Get()).value(), 0);
        EXPECT_EQ(Invoke_strncoll("abc1", "abc2", 3U).value(), 0);
        EXPECT_EQ(Invoke_o_strncoll("abc1", "abc2", 3U).value(), 0);
        EXPECT_EQ(Invoke_strncoll_l("abc1", "abc2", 3U, loc.Get()).value(), 0);
        EXPECT_EQ(Invoke_o_strncoll_l("abc1", "abc2", 3U, loc.Get()).value(), 0);
        EXPECT_EQ(Invoke_strnicoll("Abc1", "abc2", 3U).value(), 0);
        EXPECT_EQ(Invoke_o_strnicoll("Abc1", "abc2", 3U).value(), 0);
        EXPECT_EQ(Invoke_strnicoll_l("Abc1", "abc2", 3U, loc.Get()).value(), 0);
        EXPECT_EQ(Invoke_o_strnicoll_l("Abc1", "abc2", 3U, loc.Get()).value(), 0);
        { char d[32]{}; EXPECT_EQ(Invokestrxfrm(d, "abc", sizeof(d)).value(), 3U); EXPECT_STREQ(d, "abc"); }
        { char d[32]{}; EXPECT_EQ(Invoke_strxfrm_l(d, "abc", sizeof(d), loc.Get()).value(), 3U); EXPECT_STREQ(d, "abc"); }
        { char d[32]{}; EXPECT_EQ(Invoke_o_strxfrm_l(d, "abc", sizeof(d), loc.Get()).value(), 3U); EXPECT_STREQ(d, "abc"); }
        { const char* s = "abca"; EXPECT_EQ(Invokestrchr(s, 'c').value(), s + 2); }
        { const char* s = "abca"; EXPECT_EQ(Invokestrrchr(s, 'a').value(), s + 3); }
        { const char* s = "hello cbnt world"; EXPECT_EQ(Invokestrstr(s, "cbnt").value(), s + 6); }
        { const char* s = "abc123"; EXPECT_EQ(Invokestrpbrk(s, "921").value(), s + 3); }
        EXPECT_EQ(Invokestrspn("1234abc", "0123456789").value(), 4U);
        EXPECT_EQ(Invokestrcspn("abc123", "0123456789").value(), 3U);
        { char s[] = "a,b,c"; EXPECT_STREQ(Invokestrtok(s, ",").value(), "a"); EXPECT_STREQ(Invokestrtok(nullptr, ",").value(), "b"); }
        { char s[] = "a,b,c"; EXPECT_STREQ(Invoke_o_strtok(s, ",").value(), "a"); EXPECT_STREQ(Invoke_o_strtok(nullptr, ",").value(), "b"); }
        { char s[] = "x:y"; char* ctx = nullptr; EXPECT_STREQ(Invokestrtok_s(s, ":", &ctx).value(), "x"); EXPECT_STREQ(Invokestrtok_s(nullptr, ":", &ctx).value(), "y"); }
        { char s[] = "x:y"; char* ctx = nullptr; EXPECT_STREQ(Invoke_o_strtok_s(s, ":", &ctx).value(), "x"); EXPECT_STREQ(Invoke_o_strtok_s(nullptr, ":", &ctx).value(), "y"); }
        { char s[] = "AbC"; EXPECT_STREQ(Invoke_strlwr(s).value(), "abc"); }
        { char s[] = "AbC"; EXPECT_STREQ(Invoke_o_strlwr(s).value(), "abc"); }
        { char s[] = "AbC"; EXPECT_STREQ(Invoke_strlwr_l(s, loc.Get()).value(), "abc"); }
        { char s[] = "AbC"; EXPECT_STREQ(Invoke_o_strlwr_l(s, loc.Get()).value(), "abc"); }
        { char s[16] = "AbC"; EXPECT_EQ(Invoke_strlwr_s(s, sizeof(s)).value(), 0); EXPECT_STREQ(s, "abc"); }
        { char s[16] = "AbC"; EXPECT_EQ(Invoke_o_strlwr_s(s, sizeof(s)).value(), 0); EXPECT_STREQ(s, "abc"); }
        { char s[16] = "AbC"; EXPECT_EQ(Invoke_strlwr_s_l(s, sizeof(s), loc.Get()).value(), 0); EXPECT_STREQ(s, "abc"); }
        { char s[16] = "AbC"; EXPECT_EQ(Invoke_o_strlwr_s_l(s, sizeof(s), loc.Get()).value(), 0); EXPECT_STREQ(s, "abc"); }
        { char s[] = "AbC"; EXPECT_STREQ(Invoke_strupr(s).value(), "ABC"); }
        { char s[] = "AbC"; EXPECT_STREQ(Invoke_o_strupr(s).value(), "ABC"); }
        { char s[] = "AbC"; EXPECT_STREQ(Invoke_strupr_l(s, loc.Get()).value(), "ABC"); }
        { char s[] = "AbC"; EXPECT_STREQ(Invoke_o_strupr_l(s, loc.Get()).value(), "ABC"); }
        { char s[16] = "AbC"; EXPECT_EQ(Invoke_strupr_s(s, sizeof(s)).value(), 0); EXPECT_STREQ(s, "ABC"); }
        { char s[16] = "AbC"; EXPECT_EQ(Invoke_o_strupr_s(s, sizeof(s)).value(), 0); EXPECT_STREQ(s, "ABC"); }
        { char s[16] = "AbC"; EXPECT_EQ(Invoke_strupr_s_l(s, sizeof(s), loc.Get()).value(), 0); EXPECT_STREQ(s, "ABC"); }
        { char s[16] = "AbC"; EXPECT_EQ(Invoke_o_strupr_s_l(s, sizeof(s), loc.Get()).value(), 0); EXPECT_STREQ(s, "ABC"); }
        { char s[] = "abcd"; EXPECT_STREQ(Invoke_strrev(s).value(), "dcba"); }
        { char s[] = "abcd"; EXPECT_STREQ(Invoke_strset(s, 'z').value(), "zzzz"); }
        { char s[8] = "abcd"; EXPECT_EQ(Invoke_strset_s(s, sizeof(s), 'z').value(), 0); EXPECT_STREQ(s, "zzzz"); }
        { char s[8] = "abcd"; EXPECT_EQ(Invoke_o_strset_s(s, sizeof(s), 'z').value(), 0); EXPECT_STREQ(s, "zzzz"); }
        { char s[] = "abcd"; EXPECT_STREQ(Invoke_strnset(s, 'z', 2U).value(), "zzcd"); }
        { char s[8] = "abcd"; EXPECT_EQ(Invoke_strnset_s(s, sizeof(s), 'z', 2U).value(), 0); EXPECT_STREQ(s, "zzcd"); }
        { char s[8] = "abcd"; EXPECT_EQ(Invoke_o_strnset_s(s, sizeof(s), 'z', 2U).value(), 0); EXPECT_STREQ(s, "zzcd"); }
        { char* p = Invoke_strdup("DupTest").value(); ASSERT_NE(p, nullptr); EXPECT_STREQ(p, "DupTest"); static_cast<void>(Invokefree(p)); }
        { char* p = Invoke_o_strdup("DupTest").value(); ASSERT_NE(p, nullptr); EXPECT_STREQ(p, "DupTest"); static_cast<void>(Invokefree(p)); }
        { const char* e = Invokestrerror(22).value(); ASSERT_NE(e, nullptr); EXPECT_GT(std::strlen(e), 0U); }
        { const char* e = Invoke_o_strerror_Ord1675(22).value(); ASSERT_NE(e, nullptr); EXPECT_GT(std::strlen(e), 0U); }
        { char e[64]{}; EXPECT_EQ(Invokestrerror_s(e, sizeof(e), 22).value(), 0); EXPECT_GT(std::strlen(e), 0U); }
        { char e[64]{}; EXPECT_EQ(Invoke_o_strerror_s_Ord1676(e, sizeof(e), 22).value(), 0); EXPECT_GT(std::strlen(e), 0U); }
        { const char* e = Invoke_strerror("prefix").value(); ASSERT_NE(e, nullptr); EXPECT_NE(std::strstr(e, "prefix"), nullptr); }
        { const char* e = Invoke_o_strerror("prefix").value(); ASSERT_NE(e, nullptr); EXPECT_NE(std::strstr(e, "prefix"), nullptr); }
        { char e[128]{}; EXPECT_EQ(Invoke_strerror_s(e, sizeof(e), "prefix").value(), 0); EXPECT_NE(std::strstr(e, "prefix"), nullptr); }
        { char e[128]{}; EXPECT_EQ(Invoke_o_strerror_s(e, sizeof(e), "prefix").value(), 0); EXPECT_NE(std::strstr(e, "prefix"), nullptr); }
    }
}

TEST(Func_UcrtBase_StrAndStdlib, WideStringsWithSecureAndLocaleModes)
{
    ScopedCrtLoc loc; ASSERT_TRUE(loc.Valid());
    EXPECT_EQ(Invokewcslen(L"CbNtApi").value(), 7U);
    EXPECT_EQ(Invokewcsnlen(L"CbNtApi", 4U).value(), 4U);
    EXPECT_EQ(Invoke_wcsncnt(L"CbNtApi", 4U).value(), 4U);
    { wchar_t d[32]{}; EXPECT_EQ(Invokewcscpy(d, L"Alpha").value(), d); EXPECT_STREQ(d, L"Alpha"); }
    { wchar_t d[32]{}; EXPECT_EQ(Invoke_o_wcscpy(d, L"Alpha").value(), d); EXPECT_STREQ(d, L"Alpha"); }
    { wchar_t d[32]{}; EXPECT_EQ(Invokewcscpy_s(d, 32U, L"Alpha").value(), 0); EXPECT_STREQ(d, L"Alpha"); EXPECT_NE(Invokewcscpy_s(d, 2U, L"Alpha").value(), 0); }
    { wchar_t d[32]{}; EXPECT_EQ(Invoke_o_wcscpy_s(d, 32U, L"Alpha").value(), 0); EXPECT_STREQ(d, L"Alpha"); EXPECT_NE(Invoke_o_wcscpy_s(d, 2U, L"Alpha").value(), 0); }
    { wchar_t d[32]{}; EXPECT_EQ(Invokewcsncpy(d, L"AlphaBeta", 5U).value(), d); EXPECT_EQ(std::wmemcmp(d, L"Alpha", 5U), 0); }
    { wchar_t d[32]{}; EXPECT_EQ(Invokewcsncpy_s(d, 32U, L"AlphaBeta", 5U).value(), 0); EXPECT_STREQ(d, L"Alpha"); }
    { wchar_t d[32]{}; EXPECT_EQ(Invoke_o_wcsncpy_s(d, 32U, L"AlphaBeta", 5U).value(), 0); EXPECT_STREQ(d, L"Alpha"); }
    { wchar_t d[32] = L"Hi"; EXPECT_EQ(Invokewcscat(d, L"There").value(), d); EXPECT_STREQ(d, L"HiThere"); }
    { wchar_t d[32] = L"Hi"; EXPECT_EQ(Invokewcscat_s(d, 32U, L"There").value(), 0); EXPECT_STREQ(d, L"HiThere"); }
    { wchar_t d[32] = L"Hi"; EXPECT_EQ(Invoke_o_wcscat_s(d, 32U, L"There").value(), 0); EXPECT_STREQ(d, L"HiThere"); }
    { wchar_t d[32] = L"Hi"; EXPECT_EQ(Invokewcsncat(d, L"ThereAll", 5U).value(), d); EXPECT_STREQ(d, L"HiThere"); }
    { wchar_t d[32] = L"Hi"; EXPECT_EQ(Invokewcsncat_s(d, 32U, L"ThereAll", 5U).value(), 0); EXPECT_STREQ(d, L"HiThere"); }
    { wchar_t d[32] = L"Hi"; EXPECT_EQ(Invoke_o_wcsncat_s(d, 32U, L"ThereAll", 5U).value(), 0); EXPECT_STREQ(d, L"HiThere"); }
    EXPECT_EQ(Invokewcscmp(L"abc", L"abc").value(), 0); EXPECT_LT(Invokewcscmp(L"abb", L"abc").value(), 0);
    EXPECT_EQ(Invokewcsncmp(L"abcX", L"abcY", 3U).value(), 0);
    EXPECT_EQ(Invoke_wcsicmp(L"CbNt", L"cbnt").value(), 0);
    EXPECT_EQ(Invoke_o_wcsicmp(L"CbNt", L"cbnt").value(), 0);
    EXPECT_EQ(Invoke_wcsicmp_l(L"CbNt", L"cbnt", loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_wcsicmp_l(L"CbNt", L"cbnt", loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_wcsnicmp(L"CbNt1", L"cbnt2", 4U).value(), 0);
    EXPECT_EQ(Invoke_o_wcsnicmp(L"CbNt1", L"cbnt2", 4U).value(), 0);
    EXPECT_EQ(Invoke_wcsnicmp_l(L"CbNt1", L"cbnt2", 4U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_wcsnicmp_l(L"CbNt1", L"cbnt2", 4U, loc.Get()).value(), 0);
    EXPECT_EQ(Invokewcscoll(L"abc", L"abc").value(), 0);
    EXPECT_EQ(Invoke_o_wcscoll(L"abc", L"abc").value(), 0);
    EXPECT_EQ(Invoke_wcscoll_l(L"abc", L"abc", loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_wcscoll_l(L"abc", L"abc", loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_wcsicoll(L"Abc", L"abc").value(), 0);
    EXPECT_EQ(Invoke_o_wcsicoll(L"Abc", L"abc").value(), 0);
    EXPECT_EQ(Invoke_wcsicoll_l(L"Abc", L"abc", loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_wcsicoll_l(L"Abc", L"abc", loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_wcsncoll(L"abc1", L"abc2", 3U).value(), 0);
    EXPECT_EQ(Invoke_o_wcsncoll(L"abc1", L"abc2", 3U).value(), 0);
    EXPECT_EQ(Invoke_wcsncoll_l(L"abc1", L"abc2", 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_wcsncoll_l(L"abc1", L"abc2", 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_wcsnicoll(L"Abc1", L"abc2", 3U).value(), 0);
    EXPECT_EQ(Invoke_o_wcsnicoll(L"Abc1", L"abc2", 3U).value(), 0);
    EXPECT_EQ(Invoke_wcsnicoll_l(L"Abc1", L"abc2", 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_wcsnicoll_l(L"Abc1", L"abc2", 3U, loc.Get()).value(), 0);
    { wchar_t d[32]{}; EXPECT_EQ(Invokewcsxfrm(d, L"abc", 32U).value(), 3U); EXPECT_STREQ(d, L"abc"); }
    { wchar_t d[32]{}; EXPECT_EQ(Invoke_wcsxfrm_l(d, L"abc", 32U, loc.Get()).value(), 3U); EXPECT_STREQ(d, L"abc"); }
    { wchar_t d[32]{}; EXPECT_EQ(Invoke_o_wcsxfrm_l(d, L"abc", 32U, loc.Get()).value(), 3U); EXPECT_STREQ(d, L"abc"); }
    { const wchar_t* s = L"abca"; EXPECT_EQ(Invokewcschr(s, static_cast<std::uint16_t>(L'c')).value(), s + 2); }
    { const wchar_t* s = L"abca"; EXPECT_EQ(Invokewcsrchr(s, static_cast<std::uint16_t>(L'a')).value(), s + 3); }
    { const wchar_t* s = L"hello cbnt"; EXPECT_EQ(Invokewcsstr(s, L"cbnt").value(), s + 6); }
    { const wchar_t* s = L"abc123"; EXPECT_EQ(Invokewcspbrk(s, L"921").value(), s + 3); }
    EXPECT_EQ(Invokewcsspn(L"1234abc", L"0123456789").value(), 4U);
    EXPECT_EQ(Invokewcscspn(L"abc123", L"0123456789").value(), 3U);
    { wchar_t s[] = L"a,b"; wchar_t* ctx = nullptr; EXPECT_STREQ(Invokewcstok(s, L",", &ctx).value(), L"a"); EXPECT_STREQ(Invokewcstok(nullptr, L",", &ctx).value(), L"b"); }
    { wchar_t s[] = L"a,b"; wchar_t* ctx = nullptr; EXPECT_STREQ(Invoke_o_wcstok(s, L",", &ctx).value(), L"a"); EXPECT_STREQ(Invoke_o_wcstok(nullptr, L",", &ctx).value(), L"b"); }
    { wchar_t s[] = L"a:b"; wchar_t* ctx = nullptr; EXPECT_STREQ(Invokewcstok_s(s, L":", &ctx).value(), L"a"); }
    { wchar_t s[] = L"a:b"; wchar_t* ctx = nullptr; EXPECT_STREQ(Invoke_o_wcstok_s(s, L":", &ctx).value(), L"a"); }
    { wchar_t s[] = L"AbC"; EXPECT_STREQ(Invoke_wcslwr(s).value(), L"abc"); }
    { wchar_t s[] = L"AbC"; EXPECT_STREQ(Invoke_o_wcslwr(s).value(), L"abc"); }
    { wchar_t s[] = L"AbC"; EXPECT_STREQ(Invoke_wcslwr_l(s, loc.Get()).value(), L"abc"); }
    { wchar_t s[] = L"AbC"; EXPECT_STREQ(Invoke_o_wcslwr_l(s, loc.Get()).value(), L"abc"); }
    { wchar_t s[16] = L"AbC"; EXPECT_EQ(Invoke_wcslwr_s(s, 16U).value(), 0); EXPECT_STREQ(s, L"abc"); }
    { wchar_t s[16] = L"AbC"; EXPECT_EQ(Invoke_o_wcslwr_s(s, 16U).value(), 0); EXPECT_STREQ(s, L"abc"); }
    { wchar_t s[16] = L"AbC"; EXPECT_EQ(Invoke_wcslwr_s_l(s, 16U, loc.Get()).value(), 0); EXPECT_STREQ(s, L"abc"); }
    { wchar_t s[16] = L"AbC"; EXPECT_EQ(Invoke_o_wcslwr_s_l(s, 16U, loc.Get()).value(), 0); EXPECT_STREQ(s, L"abc"); }
    { wchar_t s[] = L"AbC"; EXPECT_STREQ(Invoke_wcsupr(s).value(), L"ABC"); }
    { wchar_t s[] = L"AbC"; EXPECT_STREQ(Invoke_o_wcsupr(s).value(), L"ABC"); }
    { wchar_t s[] = L"AbC"; EXPECT_STREQ(Invoke_wcsupr_l(s, loc.Get()).value(), L"ABC"); }
    { wchar_t s[] = L"AbC"; EXPECT_STREQ(Invoke_o_wcsupr_l(s, loc.Get()).value(), L"ABC"); }
    { wchar_t s[16] = L"AbC"; EXPECT_EQ(Invoke_wcsupr_s(s, 16U).value(), 0); EXPECT_STREQ(s, L"ABC"); }
    { wchar_t s[16] = L"AbC"; EXPECT_EQ(Invoke_o_wcsupr_s(s, 16U).value(), 0); EXPECT_STREQ(s, L"ABC"); }
    { wchar_t s[16] = L"AbC"; EXPECT_EQ(Invoke_wcsupr_s_l(s, 16U, loc.Get()).value(), 0); EXPECT_STREQ(s, L"ABC"); }
    { wchar_t s[16] = L"AbC"; EXPECT_EQ(Invoke_o_wcsupr_s_l(s, 16U, loc.Get()).value(), 0); EXPECT_STREQ(s, L"ABC"); }
    { wchar_t s[] = L"abcd"; EXPECT_STREQ(Invoke_wcsrev(s).value(), L"dcba"); }
    { wchar_t s[] = L"abcd"; EXPECT_STREQ(Invoke_wcsset(s, static_cast<std::uint16_t>(L'z')).value(), L"zzzz"); }
    { wchar_t s[] = L"abcd"; EXPECT_STREQ(Invoke_o_wcsset(s, static_cast<std::uint16_t>(L'z')).value(), L"zzzz"); }
    { wchar_t s[8] = L"abcd"; EXPECT_EQ(Invoke_wcsset_s(s, 8U, static_cast<std::uint16_t>(L'z')).value(), 0); EXPECT_STREQ(s, L"zzzz"); }
    { wchar_t s[8] = L"abcd"; EXPECT_EQ(Invoke_o_wcsset_s(s, 8U, static_cast<std::uint16_t>(L'z')).value(), 0); EXPECT_STREQ(s, L"zzzz"); }
    { wchar_t s[] = L"abcd"; EXPECT_STREQ(Invoke_wcsnset(s, static_cast<std::uint16_t>(L'z'), 2U).value(), L"zzcd"); }
    { wchar_t s[] = L"abcd"; EXPECT_STREQ(Invoke_o_wcsnset(s, static_cast<std::uint16_t>(L'z'), 2U).value(), L"zzcd"); }
    { wchar_t s[8] = L"abcd"; EXPECT_EQ(Invoke_wcsnset_s(s, 8U, static_cast<std::uint16_t>(L'z'), 2U).value(), 0); EXPECT_STREQ(s, L"zzcd"); }
    { wchar_t s[8] = L"abcd"; EXPECT_EQ(Invoke_o_wcsnset_s(s, 8U, static_cast<std::uint16_t>(L'z'), 2U).value(), 0); EXPECT_STREQ(s, L"zzcd"); }
    { wchar_t* p = Invoke_wcsdup(L"WideDup").value(); ASSERT_NE(p, nullptr); EXPECT_STREQ(p, L"WideDup"); static_cast<void>(Invokefree(p)); }
    { wchar_t* p = Invoke_o_wcsdup(L"WideDup").value(); ASSERT_NE(p, nullptr); EXPECT_STREQ(p, L"WideDup"); static_cast<void>(Invokefree(p)); }
    { const wchar_t* e = Invoke_wcserror_Ord1903(22).value(); ASSERT_NE(e, nullptr); EXPECT_GT(std::wcslen(e), 0U); }
    { const wchar_t* e = Invoke_o_wcserror_Ord1331(22).value(); ASSERT_NE(e, nullptr); EXPECT_GT(std::wcslen(e), 0U); }
    { wchar_t e[64]{}; EXPECT_EQ(Invoke_wcserror_s_Ord1904(e, 64U, 22).value(), 0); EXPECT_GT(std::wcslen(e), 0U); }
    { wchar_t e[64]{}; EXPECT_EQ(Invoke_o_wcserror_s(e, 64U, 22).value(), 0); EXPECT_GT(std::wcslen(e), 0U); }
    { const wchar_t* e = Invoke_wcserror(L"wpre").value(); ASSERT_NE(e, nullptr); EXPECT_NE(std::wcsstr(e, L"wpre"), nullptr); }
    { const wchar_t* e = Invoke_o_wcserror(L"wpre").value(); ASSERT_NE(e, nullptr); EXPECT_NE(std::wcsstr(e, L"wpre"), nullptr); }
    { wchar_t e[128]{}; EXPECT_EQ(Invoke_wcserror_s(e, 128U, L"wpre").value(), 0); EXPECT_NE(std::wcsstr(e, L"wpre"), nullptr); }
}

TEST(Func_UcrtBase_StrAndStdlib, MultibyteStringFamilyWithLocaleAndOneCoreTwins)
{
    ScopedCrtLoc loc; ASSERT_TRUE(loc.Valid());
    const std::uint8_t kAbc[] = { 'a', 'b', 'c', 0 };
    const std::uint8_t kAbcU[] = { 'A', 'b', 'C', 0 };
    const std::uint8_t kAbc1[] = { 'a', 'b', 'c', '1', 0 };
    const std::uint8_t kAbc2[] = { 'A', 'b', 'C', '2', 0 };
    const std::uint8_t kNum[] = { '1', '2', '3', 'a', 'b', 0 };
    const std::uint8_t kDig[] = { '0', '1', '2', '3', '4', '5', 0 };
    const std::uint8_t kHay[] = { 'x', 'y', 'a', 'b', 'c', 'z', 0 };
    EXPECT_EQ(Invoke_mbslen(kAbc).value(), 3U);
    EXPECT_EQ(Invoke_o_mbslen(kAbc).value(), 3U);
    EXPECT_EQ(Invoke_mbslen_l(kAbc, loc.Get()).value(), 3U);
    EXPECT_EQ(Invoke_o_mbslen_l(kAbc, loc.Get()).value(), 3U);
    EXPECT_EQ(Invoke_mbsnlen(kHay, 4U).value(), 4U);
    EXPECT_EQ(Invoke_o_mbsnlen(kHay, 4U).value(), 4U);
    EXPECT_EQ(Invoke_mbsnlen_l(kHay, 4U, loc.Get()).value(), 4U);
    EXPECT_EQ(Invoke_o_mbsnlen_l(kHay, 4U, loc.Get()).value(), 4U);
    EXPECT_EQ(Invoke_mbsnbcnt(kHay, 3U).value(), 3U);
    EXPECT_EQ(Invoke_o_mbsnbcnt(kHay, 3U).value(), 3U);
    EXPECT_EQ(Invoke_mbsnbcnt_l(kHay, 3U, loc.Get()).value(), 3U);
    EXPECT_EQ(Invoke_o_mbsnbcnt_l(kHay, 3U, loc.Get()).value(), 3U);
    EXPECT_EQ(Invoke_mbsnccnt(kHay, 3U).value(), 3U);
    EXPECT_EQ(Invoke_o_mbsnccnt(kHay, 3U).value(), 3U);
    EXPECT_EQ(Invoke_mbsnccnt_l(kHay, 3U, loc.Get()).value(), 3U);
    EXPECT_EQ(Invoke_o_mbsnccnt_l(kHay, 3U, loc.Get()).value(), 3U);
    EXPECT_EQ(Invoke_mbsbtype(kAbc, 1U).value(), 0);
    EXPECT_EQ(Invoke_o_mbsbtype(kAbc, 1U).value(), 0);
    EXPECT_EQ(Invoke_mbsbtype_l(kAbc, 1U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_mbsbtype_l(kAbc, 1U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_mbscmp(kAbc, kAbc).value(), 0);
    EXPECT_EQ(Invoke_o_mbscmp(kAbc, kAbc).value(), 0);
    EXPECT_EQ(Invoke_mbscmp_l(kAbc, kAbc, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_mbscmp_l(kAbc, kAbc, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_mbsicmp(kAbc, kAbcU).value(), 0);
    EXPECT_EQ(Invoke_o_mbsicmp(kAbc, kAbcU).value(), 0);
    EXPECT_EQ(Invoke_mbsicmp_l(kAbc, kAbcU, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_mbsicmp_l(kAbc, kAbcU, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_mbscoll(kAbc, kAbc).value(), 0);
    EXPECT_EQ(Invoke_o_mbscoll(kAbc, kAbc).value(), 0);
    EXPECT_EQ(Invoke_mbscoll_l(kAbc, kAbc, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_mbscoll_l(kAbc, kAbc, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_mbsicoll(kAbc, kAbcU).value(), 0);
    EXPECT_EQ(Invoke_o_mbsicoll(kAbc, kAbcU).value(), 0);
    EXPECT_EQ(Invoke_mbsicoll_l(kAbc, kAbcU, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_mbsicoll_l(kAbc, kAbcU, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_mbsncmp(kAbc1, kAbc, 3U).value(), 0);
    EXPECT_EQ(Invoke_o_mbsncmp(kAbc1, kAbc, 3U).value(), 0);
    EXPECT_EQ(Invoke_mbsncmp_l(kAbc1, kAbc, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_mbsncmp_l(kAbc1, kAbc, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_mbsnicmp(kAbc1, kAbc2, 3U).value(), 0);
    EXPECT_EQ(Invoke_o_mbsnicmp(kAbc1, kAbc2, 3U).value(), 0);
    EXPECT_EQ(Invoke_mbsnicmp_l(kAbc1, kAbc2, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_mbsnicmp_l(kAbc1, kAbc2, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_mbsncoll(kAbc1, kAbc, 3U).value(), 0);
    EXPECT_EQ(Invoke_o_mbsncoll(kAbc1, kAbc, 3U).value(), 0);
    EXPECT_EQ(Invoke_mbsncoll_l(kAbc1, kAbc, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_mbsncoll_l(kAbc1, kAbc, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_mbsnicoll(kAbc1, kAbc2, 3U).value(), 0);
    EXPECT_EQ(Invoke_o_mbsnicoll(kAbc1, kAbc2, 3U).value(), 0);
    EXPECT_EQ(Invoke_mbsnicoll_l(kAbc1, kAbc2, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_mbsnicoll_l(kAbc1, kAbc2, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_mbsnbcmp(kAbc1, kAbc, 3U).value(), 0);
    EXPECT_EQ(Invoke_o_mbsnbcmp(kAbc1, kAbc, 3U).value(), 0);
    EXPECT_EQ(Invoke_mbsnbcmp_l(kAbc1, kAbc, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_mbsnbcmp_l(kAbc1, kAbc, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_mbsnbicmp(kAbc1, kAbc2, 3U).value(), 0);
    EXPECT_EQ(Invoke_o_mbsnbicmp(kAbc1, kAbc2, 3U).value(), 0);
    EXPECT_EQ(Invoke_mbsnbicmp_l(kAbc1, kAbc2, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_mbsnbicmp_l(kAbc1, kAbc2, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_mbsnbcoll(kAbc1, kAbc, 3U).value(), 0);
    EXPECT_EQ(Invoke_o_mbsnbcoll(kAbc1, kAbc, 3U).value(), 0);
    EXPECT_EQ(Invoke_mbsnbcoll_l(kAbc1, kAbc, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_mbsnbcoll_l(kAbc1, kAbc, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_mbsnbicoll(kAbc1, kAbc2, 3U).value(), 0);
    EXPECT_EQ(Invoke_o_mbsnbicoll(kAbc1, kAbc2, 3U).value(), 0);
    EXPECT_EQ(Invoke_mbsnbicoll_l(kAbc1, kAbc2, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_mbsnbicoll_l(kAbc1, kAbc2, 3U, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_mbschr(kHay, 'b').value(), kHay + 3);
    EXPECT_EQ(Invoke_o_mbschr(kHay, 'b').value(), kHay + 3);
    EXPECT_EQ(Invoke_mbschr_l(kHay, 'b', loc.Get()).value(), kHay + 3);
    EXPECT_EQ(Invoke_o_mbschr_l(kHay, 'b', loc.Get()).value(), kHay + 3);
    EXPECT_EQ(Invoke_mbsrchr(kHay, 'c').value(), kHay + 4);
    EXPECT_EQ(Invoke_o_mbsrchr(kHay, 'c').value(), kHay + 4);
    EXPECT_EQ(Invoke_mbsrchr_l(kHay, 'c', loc.Get()).value(), kHay + 4);
    EXPECT_EQ(Invoke_o_mbsrchr_l(kHay, 'c', loc.Get()).value(), kHay + 4);
    EXPECT_EQ(Invoke_mbsstr(kHay, kAbc).value(), kHay + 2);
    EXPECT_EQ(Invoke_o_mbsstr(kHay, kAbc).value(), kHay + 2);
    EXPECT_EQ(Invoke_mbsstr_l(kHay, kAbc, loc.Get()).value(), kHay + 2);
    EXPECT_EQ(Invoke_o_mbsstr_l(kHay, kAbc, loc.Get()).value(), kHay + 2);
    EXPECT_EQ(Invoke_mbspbrk(kHay, kAbc).value(), kHay + 2);
    EXPECT_EQ(Invoke_o_mbspbrk(kHay, kAbc).value(), kHay + 2);
    EXPECT_EQ(Invoke_mbspbrk_l(kHay, kAbc, loc.Get()).value(), kHay + 2);
    EXPECT_EQ(Invoke_o_mbspbrk_l(kHay, kAbc, loc.Get()).value(), kHay + 2);
    EXPECT_EQ(Invoke_mbsspn(kNum, kDig).value(), 3U);
    EXPECT_EQ(Invoke_o_mbsspn(kNum, kDig).value(), 3U);
    EXPECT_EQ(Invoke_mbsspn_l(kNum, kDig, loc.Get()).value(), 3U);
    EXPECT_EQ(Invoke_o_mbsspn_l(kNum, kDig, loc.Get()).value(), 3U);
    EXPECT_EQ(Invoke_mbscspn(kHay, kAbc).value(), 2U);
    EXPECT_EQ(Invoke_o_mbscspn(kHay, kAbc).value(), 2U);
    EXPECT_EQ(Invoke_mbscspn_l(kHay, kAbc, loc.Get()).value(), 2U);
    EXPECT_EQ(Invoke_o_mbscspn_l(kHay, kAbc, loc.Get()).value(), 2U);
    EXPECT_EQ(Invoke_mbsspnp(kNum, kDig).value(), kNum + 3);
    EXPECT_EQ(Invoke_o_mbsspnp(kNum, kDig).value(), kNum + 3);
    EXPECT_EQ(Invoke_mbsspnp_l(kNum, kDig, loc.Get()).value(), kNum + 3);
    EXPECT_EQ(Invoke_o_mbsspnp_l(kNum, kDig, loc.Get()).value(), kNum + 3);
    EXPECT_EQ(Invoke_mbsinc(kAbc).value(), kAbc + 1);
    EXPECT_EQ(Invoke_o_mbsinc(kAbc).value(), kAbc + 1);
    EXPECT_EQ(Invoke_mbsinc_l(kAbc, loc.Get()).value(), kAbc + 1);
    EXPECT_EQ(Invoke_o_mbsinc_l(kAbc, loc.Get()).value(), kAbc + 1);
    EXPECT_EQ(Invoke_mbsninc(kAbc, 2U).value(), kAbc + 2);
    EXPECT_EQ(Invoke_o_mbsninc(kAbc, 2U).value(), kAbc + 2);
    EXPECT_EQ(Invoke_mbsninc_l(kAbc, 2U, loc.Get()).value(), kAbc + 2);
    EXPECT_EQ(Invoke_o_mbsninc_l(kAbc, 2U, loc.Get()).value(), kAbc + 2);
    EXPECT_EQ(Invoke_mbsdec(kAbc, kAbc + 2).value(), kAbc + 1);
    EXPECT_EQ(Invoke_o_mbsdec(kAbc, kAbc + 2).value(), kAbc + 1);
    EXPECT_EQ(Invoke_mbsdec_l(kAbc, kAbc + 2, loc.Get()).value(), kAbc + 1);
    EXPECT_EQ(Invoke_o_mbsdec_l(kAbc, kAbc + 2, loc.Get()).value(), kAbc + 1);
    EXPECT_EQ(Invoke_mbsnextc(kAbc).value(), static_cast<std::uint32_t>('a'));
    EXPECT_EQ(Invoke_o_mbsnextc(kAbc).value(), static_cast<std::uint32_t>('a'));
    EXPECT_EQ(Invoke_mbsnextc_l(kAbc, loc.Get()).value(), static_cast<std::uint32_t>('a'));
    EXPECT_EQ(Invoke_o_mbsnextc_l(kAbc, loc.Get()).value(), static_cast<std::uint32_t>('a'));
    EXPECT_EQ(Invoke_ismbslead(kAbc, kAbc).value(), 0);
    EXPECT_EQ(Invoke_o_ismbslead(kAbc, kAbc).value(), 0);
    EXPECT_EQ(Invoke_ismbslead_l(kAbc, kAbc, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_ismbslead_l(kAbc, kAbc, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_ismbstrail(kAbc, kAbc + 1).value(), 0);
    EXPECT_EQ(Invoke_o_ismbstrail(kAbc, kAbc + 1).value(), 0);
    EXPECT_EQ(Invoke_ismbstrail_l(kAbc, kAbc + 1, loc.Get()).value(), 0);
    EXPECT_EQ(Invoke_o_ismbstrail_l(kAbc, kAbc + 1, loc.Get()).value(), 0);
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_mbscpy_s(d, 16U, kAbc).value(), 0); EXPECT_EQ(d[2], 'c'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_o_mbscpy_s(d, 16U, kAbc).value(), 0); EXPECT_EQ(d[2], 'c'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_mbscpy_s_l(d, 16U, kAbc, loc.Get()).value(), 0); EXPECT_EQ(d[2], 'c'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_o_mbscpy_s_l(d, 16U, kAbc, loc.Get()).value(), 0); EXPECT_EQ(d[2], 'c'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_mbscat_s(d, 16U, kAbc).value(), 0); EXPECT_EQ(d[3], 'c'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_o_mbscat_s(d, 16U, kAbc).value(), 0); EXPECT_EQ(d[3], 'c'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_mbscat_s_l(d, 16U, kAbc, loc.Get()).value(), 0); EXPECT_EQ(d[3], 'c'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_o_mbscat_s_l(d, 16U, kAbc, loc.Get()).value(), 0); EXPECT_EQ(d[3], 'c'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_mbsncpy(d, kHay, 3U).value(), d); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_o_mbsncpy(d, kHay, 3U).value(), d); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_mbsncpy_l(d, kHay, 3U, loc.Get()).value(), d); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_o_mbsncpy_l(d, kHay, 3U, loc.Get()).value(), d); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_mbsncpy_s(d, 16U, kHay, 3U).value(), 0); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_o_mbsncpy_s(d, 16U, kHay, 3U).value(), 0); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_mbsncpy_s_l(d, 16U, kHay, 3U, loc.Get()).value(), 0); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_o_mbsncpy_s_l(d, 16U, kHay, 3U, loc.Get()).value(), 0); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_mbsnbcpy(d, kHay, 3U).value(), d); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_o_mbsnbcpy(d, kHay, 3U).value(), d); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_mbsnbcpy_l(d, kHay, 3U, loc.Get()).value(), d); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_o_mbsnbcpy_l(d, kHay, 3U, loc.Get()).value(), d); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_mbsnbcpy_s(d, 16U, kHay, 3U).value(), 0); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_o_mbsnbcpy_s(d, 16U, kHay, 3U).value(), 0); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_mbsnbcpy_s_l(d, 16U, kHay, 3U, loc.Get()).value(), 0); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16]{}; EXPECT_EQ(Invoke_o_mbsnbcpy_s_l(d, 16U, kHay, 3U, loc.Get()).value(), 0); EXPECT_EQ(d[2], 'a'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_mbsncat(d, kAbc, 2U).value(), d); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_o_mbsncat(d, kAbc, 2U).value(), d); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_mbsncat_l(d, kAbc, 2U, loc.Get()).value(), d); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_o_mbsncat_l(d, kAbc, 2U, loc.Get()).value(), d); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_mbsncat_s(d, 16U, kAbc, 2U).value(), 0); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_o_mbsncat_s(d, 16U, kAbc, 2U).value(), 0); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_mbsncat_s_l(d, 16U, kAbc, 2U, loc.Get()).value(), 0); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_o_mbsncat_s_l(d, 16U, kAbc, 2U, loc.Get()).value(), 0); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_mbsnbcat(d, kAbc, 2U).value(), d); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_o_mbsnbcat(d, kAbc, 2U).value(), d); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_mbsnbcat_l(d, kAbc, 2U, loc.Get()).value(), d); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_o_mbsnbcat_l(d, kAbc, 2U, loc.Get()).value(), d); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_mbsnbcat_s(d, 16U, kAbc, 2U).value(), 0); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_o_mbsnbcat_s(d, 16U, kAbc, 2U).value(), 0); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_mbsnbcat_s_l(d, 16U, kAbc, 2U, loc.Get()).value(), 0); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[16] = { 'x', 0 }; EXPECT_EQ(Invoke_o_mbsnbcat_s_l(d, 16U, kAbc, 2U, loc.Get()).value(), 0); EXPECT_EQ(d[2], 'b'); }
    { std::uint8_t d[] = { 'A', 'B', 0 }; EXPECT_EQ(Invoke_mbslwr(d).value(), d); EXPECT_EQ(d[0], 'a'); }
    { std::uint8_t d[] = { 'A', 'B', 0 }; EXPECT_EQ(Invoke_o_mbslwr(d).value(), d); EXPECT_EQ(d[0], 'a'); }
    { std::uint8_t d[] = { 'A', 'B', 0 }; EXPECT_EQ(Invoke_mbslwr_l(d, loc.Get()).value(), d); EXPECT_EQ(d[0], 'a'); }
    { std::uint8_t d[] = { 'A', 'B', 0 }; EXPECT_EQ(Invoke_o_mbslwr_l(d, loc.Get()).value(), d); EXPECT_EQ(d[0], 'a'); }
    { std::uint8_t d[8] = { 'A', 'B', 0 }; EXPECT_EQ(Invoke_mbslwr_s(d, 8U).value(), 0); EXPECT_EQ(d[0], 'a'); }
    { std::uint8_t d[8] = { 'A', 'B', 0 }; EXPECT_EQ(Invoke_o_mbslwr_s(d, 8U).value(), 0); EXPECT_EQ(d[0], 'a'); }
    { std::uint8_t d[8] = { 'A', 'B', 0 }; EXPECT_EQ(Invoke_mbslwr_s_l(d, 8U, loc.Get()).value(), 0); EXPECT_EQ(d[0], 'a'); }
    { std::uint8_t d[8] = { 'A', 'B', 0 }; EXPECT_EQ(Invoke_o_mbslwr_s_l(d, 8U, loc.Get()).value(), 0); EXPECT_EQ(d[0], 'a'); }
    { std::uint8_t d[] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_mbsupr(d).value(), d); EXPECT_EQ(d[0], 'A'); }
    { std::uint8_t d[] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_o_mbsupr(d).value(), d); EXPECT_EQ(d[0], 'A'); }
    { std::uint8_t d[] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_mbsupr_l(d, loc.Get()).value(), d); EXPECT_EQ(d[0], 'A'); }
    { std::uint8_t d[] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_o_mbsupr_l(d, loc.Get()).value(), d); EXPECT_EQ(d[0], 'A'); }
    { std::uint8_t d[8] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_mbsupr_s(d, 8U).value(), 0); EXPECT_EQ(d[0], 'A'); }
    { std::uint8_t d[8] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_o_mbsupr_s(d, 8U).value(), 0); EXPECT_EQ(d[0], 'A'); }
    { std::uint8_t d[8] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_mbsupr_s_l(d, 8U, loc.Get()).value(), 0); EXPECT_EQ(d[0], 'A'); }
    { std::uint8_t d[8] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_o_mbsupr_s_l(d, 8U, loc.Get()).value(), 0); EXPECT_EQ(d[0], 'A'); }
    { std::uint8_t d[] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_mbsrev(d).value(), d); EXPECT_EQ(d[0], 'c'); }
    { std::uint8_t d[] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_o_mbsrev(d).value(), d); EXPECT_EQ(d[0], 'c'); }
    { std::uint8_t d[] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_mbsrev_l(d, loc.Get()).value(), d); EXPECT_EQ(d[0], 'c'); }
    { std::uint8_t d[] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_o_mbsrev_l(d, loc.Get()).value(), d); EXPECT_EQ(d[0], 'c'); }
    { std::uint8_t d[] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_mbsset(d, 'z').value(), d); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_o_mbsset(d, 'z').value(), d); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_mbsset_l(d, 'z', loc.Get()).value(), d); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_o_mbsset_l(d, 'z', loc.Get()).value(), d); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[8] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_mbsset_s(d, 8U, 'z').value(), 0); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[8] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_o_mbsset_s(d, 8U, 'z').value(), 0); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[8] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_mbsset_s_l(d, 8U, 'z', loc.Get()).value(), 0); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[8] = { 'a', 'b', 0 }; EXPECT_EQ(Invoke_o_mbsset_s_l(d, 8U, 'z', loc.Get()).value(), 0); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_mbsnset(d, 'z', 2U).value(), d); EXPECT_EQ(d[1], 'z'); EXPECT_EQ(d[2], 'c'); }
    { std::uint8_t d[] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_o_mbsnset(d, 'z', 2U).value(), d); EXPECT_EQ(d[1], 'z'); EXPECT_EQ(d[2], 'c'); }
    { std::uint8_t d[] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_mbsnset_l(d, 'z', 2U, loc.Get()).value(), d); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_o_mbsnset_l(d, 'z', 2U, loc.Get()).value(), d); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[8] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_mbsnset_s(d, 8U, 'z', 2U).value(), 0); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[8] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_o_mbsnset_s(d, 8U, 'z', 2U).value(), 0); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[8] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_mbsnset_s_l(d, 8U, 'z', 2U, loc.Get()).value(), 0); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[8] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_o_mbsnset_s_l(d, 8U, 'z', 2U, loc.Get()).value(), 0); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_mbsnbset(d, 'z', 2U).value(), d); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_o_mbsnbset(d, 'z', 2U).value(), d); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_mbsnbset_l(d, 'z', 2U, loc.Get()).value(), d); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_o_mbsnbset_l(d, 'z', 2U, loc.Get()).value(), d); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[8] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_mbsnbset_s(d, 8U, 'z', 2U).value(), 0); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[8] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_o_mbsnbset_s(d, 8U, 'z', 2U).value(), 0); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[8] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_mbsnbset_s_l(d, 8U, 'z', 2U, loc.Get()).value(), 0); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[8] = { 'a', 'b', 'c', 0 }; EXPECT_EQ(Invoke_o_mbsnbset_s_l(d, 8U, 'z', 2U, loc.Get()).value(), 0); EXPECT_EQ(d[1], 'z'); }
    { std::uint8_t d[] = { 'a', ',', 'b', 0 }; const std::uint8_t sep[] = { ',', 0 }; ASSERT_NE(Invoke_mbstok(d, sep).value(), nullptr); }
    { std::uint8_t d[] = { 'a', ',', 'b', 0 }; const std::uint8_t sep[] = { ',', 0 }; ASSERT_NE(Invoke_o_mbstok(d, sep).value(), nullptr); }
    { std::uint8_t d[] = { 'a', ',', 'b', 0 }; const std::uint8_t sep[] = { ',', 0 }; ASSERT_NE(Invoke_mbstok_l(d, sep, loc.Get()).value(), nullptr); }
    { std::uint8_t d[] = { 'a', ',', 'b', 0 }; const std::uint8_t sep[] = { ',', 0 }; ASSERT_NE(Invoke_o_mbstok_l(d, sep, loc.Get()).value(), nullptr); }
    { std::uint8_t d[] = { 'a', ',', 'b', 0 }; const std::uint8_t sep[] = { ',', 0 }; void* ctx = nullptr; ASSERT_NE(Invoke_mbstok_s(d, sep, &ctx).value(), nullptr); }
    { std::uint8_t d[] = { 'a', ',', 'b', 0 }; const std::uint8_t sep[] = { ',', 0 }; void* ctx = nullptr; ASSERT_NE(Invoke_o_mbstok_s(d, sep, &ctx).value(), nullptr); }
    { std::uint8_t d[] = { 'a', ',', 'b', 0 }; const std::uint8_t sep[] = { ',', 0 }; unsigned char* ctx = nullptr; ASSERT_NE(Invoke_mbstok_s_l(d, sep, &ctx, loc.Get()).value(), nullptr); }
    { std::uint8_t d[] = { 'a', ',', 'b', 0 }; const std::uint8_t sep[] = { ',', 0 }; unsigned char* ctx = nullptr; ASSERT_NE(Invoke_o_mbstok_s_l(d, sep, &ctx, loc.Get()).value(), nullptr); }
    { std::uint8_t* p = Invoke_mbsdup(kAbc).value(); ASSERT_NE(p, nullptr); EXPECT_EQ(p[2], 'c'); static_cast<void>(Invokefree(p)); }
}

TEST(Func_UcrtBase_StrAndStdlib, IntegerParsingFormattingAndUtfConversions)
{
    ScopedCrtLoc loc; ASSERT_TRUE(loc.Valid());
    EXPECT_EQ(Invokeatoi("12345").value(), 12345);
    EXPECT_EQ(Invoke_o_atoi("12345").value(), 12345);
    EXPECT_EQ(Invoke_atoi_l("12345", loc.Get()).value(), 12345);
    EXPECT_EQ(Invoke_o_atoi_l("12345", loc.Get()).value(), 12345);
    EXPECT_EQ(Invokeatol("12345").value(), 12345);
    EXPECT_EQ(Invoke_o_atol("12345").value(), 12345);
    EXPECT_EQ(Invoke_atol_l("12345", loc.Get()).value(), 12345);
    EXPECT_EQ(Invoke_o_atol_l("12345", loc.Get()).value(), 12345);
    EXPECT_EQ(Invokeatoll("12345").value(), 12345LL);
    EXPECT_EQ(Invoke_o_atoll("12345").value(), 12345LL);
    EXPECT_EQ(Invoke_atoll_l("12345", loc.Get()).value(), 12345LL);
    EXPECT_EQ(Invoke_o_atoll_l("12345", loc.Get()).value(), 12345LL);
    EXPECT_EQ(Invoke_atoi64("12345").value(), 12345LL);
    EXPECT_EQ(Invoke_o_atoi64("12345").value(), 12345LL);
    EXPECT_EQ(Invoke_atoi64_l("12345", loc.Get()).value(), 12345LL);
    EXPECT_EQ(Invoke_o_atoi64_l("12345", loc.Get()).value(), 12345LL);
    EXPECT_EQ(Invoke_wtoi(L"12345").value(), 12345);
    EXPECT_EQ(Invoke_o_wtoi(L"12345").value(), 12345);
    EXPECT_EQ(Invoke_wtoi_l(L"12345", loc.Get()).value(), 12345);
    EXPECT_EQ(Invoke_o_wtoi_l(L"12345", loc.Get()).value(), 12345);
    EXPECT_EQ(Invoke_wtol(L"12345").value(), 12345);
    EXPECT_EQ(Invoke_o_wtol(L"12345").value(), 12345);
    EXPECT_EQ(Invoke_wtol_l(L"12345", loc.Get()).value(), 12345);
    EXPECT_EQ(Invoke_o_wtol_l(L"12345", loc.Get()).value(), 12345);
    EXPECT_EQ(Invoke_wtoll(L"12345").value(), 12345LL);
    EXPECT_EQ(Invoke_o_wtoll(L"12345").value(), 12345LL);
    EXPECT_EQ(Invoke_wtoll_l(L"12345", loc.Get()).value(), 12345LL);
    EXPECT_EQ(Invoke_o_wtoll_l(L"12345", loc.Get()).value(), 12345LL);
    EXPECT_EQ(Invoke_wtoi64(L"12345").value(), 12345LL);
    EXPECT_EQ(Invoke_o_wtoi64(L"12345").value(), 12345LL);
    EXPECT_EQ(Invoke_wtoi64_l(L"12345", loc.Get()).value(), 12345LL);
    EXPECT_EQ(Invoke_o_wtoi64_l(L"12345", loc.Get()).value(), 12345LL);
    { char* e = nullptr; EXPECT_EQ(Invokestrtol("1A!", &e, 16).value(), 0x1A); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_o_strtol("1A!", &e, 16).value(), 0x1A); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_strtol_l("1A!", &e, 16, loc.Get()).value(), 0x1A); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_o_strtol_l("1A!", &e, 16, loc.Get()).value(), 0x1A); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invokestrtoul("1A!", &e, 16).value(), 0x1AU); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_o_strtoul("1A!", &e, 16).value(), 0x1AU); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_strtoul_l("1A!", &e, 16, loc.Get()).value(), 0x1AU); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_o_strtoul_l("1A!", &e, 16, loc.Get()).value(), 0x1AU); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invokestrtoll("1A!", &e, 16).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_o_strtoll("1A!", &e, 16).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_strtoll_l("1A!", &e, 16, loc.Get()).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_o_strtoll_l("1A!", &e, 16, loc.Get()).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invokestrtoull("1A!", &e, 16).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_o_strtoull("1A!", &e, 16).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_strtoull_l("1A!", &e, 16, loc.Get()).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_o_strtoull_l("1A!", &e, 16, loc.Get()).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_strtoi64("1A!", &e, 16).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_o_strtoi64("1A!", &e, 16).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_strtoi64_l("1A!", &e, 16, loc.Get()).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_o_strtoi64_l("1A!", &e, 16, loc.Get()).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_strtoui64("1A!", &e, 16).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_o_strtoui64("1A!", &e, 16).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_strtoui64_l("1A!", &e, 16, loc.Get()).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_o_strtoui64_l("1A!", &e, 16, loc.Get()).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invokestrtoimax("1A!", &e, 16).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_strtoimax_l("1A!", &e, 16, loc.Get()).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invokestrtoumax("1A!", &e, 16).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { char* e = nullptr; EXPECT_EQ(Invoke_strtoumax_l("1A!", &e, 16, loc.Get()).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, '!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invokewcstol(L"1A!", &e, 16).value(), 0x1A); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_o_wcstol(L"1A!", &e, 16).value(), 0x1A); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_wcstol_l(L"1A!", &e, 16, loc.Get()).value(), 0x1A); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_o_wcstol_l(L"1A!", &e, 16, loc.Get()).value(), 0x1A); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invokewcstoul(L"1A!", &e, 16).value(), 0x1AU); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_o_wcstoul(L"1A!", &e, 16).value(), 0x1AU); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_wcstoul_l(L"1A!", &e, 16, loc.Get()).value(), 0x1AU); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_o_wcstoul_l(L"1A!", &e, 16, loc.Get()).value(), 0x1AU); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invokewcstoll(L"1A!", &e, 16).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_o_wcstoll(L"1A!", &e, 16).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_wcstoll_l(L"1A!", &e, 16, loc.Get()).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_o_wcstoll_l(L"1A!", &e, 16, loc.Get()).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invokewcstoull(L"1A!", &e, 16).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_o_wcstoull(L"1A!", &e, 16).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_wcstoull_l(L"1A!", &e, 16, loc.Get()).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_o_wcstoull_l(L"1A!", &e, 16, loc.Get()).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_wcstoi64(L"1A!", &e, 16).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_o_wcstoi64(L"1A!", &e, 16).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_wcstoi64_l(L"1A!", &e, 16, loc.Get()).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_o_wcstoi64_l(L"1A!", &e, 16, loc.Get()).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_wcstoui64(L"1A!", &e, 16).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_o_wcstoui64(L"1A!", &e, 16).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_wcstoui64_l(L"1A!", &e, 16, loc.Get()).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_o_wcstoui64_l(L"1A!", &e, 16, loc.Get()).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invokewcstoimax(L"1A!", &e, 16).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_wcstoimax_l(L"1A!", &e, 16, loc.Get()).value(), 0x1ALL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invokewcstoumax(L"1A!", &e, 16).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { wchar_t* e = nullptr; EXPECT_EQ(Invoke_wcstoumax_l(L"1A!", &e, 16, loc.Get()).value(), 0x1AULL); ASSERT_NE(e, nullptr); EXPECT_EQ(*e, L'!'); }
    { char b[32]{}; EXPECT_STREQ(Invoke_itoa(255, b, 16).value(), "ff"); }
    { char b[32]{}; EXPECT_STREQ(Invoke_o_itoa(255, b, 16).value(), "ff"); }
    { char b[32]{}; EXPECT_EQ(Invoke_itoa_s(255, b, 32U, 16).value(), 0); EXPECT_STREQ(b, "ff"); }
    { char b[32]{}; EXPECT_EQ(Invoke_o_itoa_s(255, b, 32U, 16).value(), 0); EXPECT_STREQ(b, "ff"); }
    { char b[32]{}; EXPECT_STREQ(Invoke_ltoa(255, b, 16).value(), "ff"); }
    { char b[32]{}; EXPECT_STREQ(Invoke_o_ltoa(255, b, 16).value(), "ff"); }
    { char b[32]{}; EXPECT_EQ(Invoke_ltoa_s(255, b, 32U, 16).value(), 0); EXPECT_STREQ(b, "ff"); }
    { char b[32]{}; EXPECT_EQ(Invoke_o_ltoa_s(255, b, 32U, 16).value(), 0); EXPECT_STREQ(b, "ff"); }
    { char b[32]{}; EXPECT_STREQ(Invoke_ultoa(255U, b, 16).value(), "ff"); }
    { char b[32]{}; EXPECT_STREQ(Invoke_o_ultoa(255U, b, 16).value(), "ff"); }
    { char b[32]{}; EXPECT_EQ(Invoke_ultoa_s(255U, b, 32U, 16).value(), 0); EXPECT_STREQ(b, "ff"); }
    { char b[32]{}; EXPECT_EQ(Invoke_o_ultoa_s(255U, b, 32U, 16).value(), 0); EXPECT_STREQ(b, "ff"); }
    { char b[32]{}; EXPECT_STREQ(Invoke_i64toa(255LL, b, 16).value(), "ff"); }
    { char b[32]{}; EXPECT_STREQ(Invoke_o_i64toa(255LL, b, 16).value(), "ff"); }
    { char b[32]{}; EXPECT_EQ(Invoke_i64toa_s(255LL, b, 32U, 16).value(), 0); EXPECT_STREQ(b, "ff"); }
    { char b[32]{}; EXPECT_EQ(Invoke_o_i64toa_s(255LL, b, 32U, 16).value(), 0); EXPECT_STREQ(b, "ff"); }
    { char b[32]{}; EXPECT_STREQ(Invoke_ui64toa(255ULL, b, 16).value(), "ff"); }
    { char b[32]{}; EXPECT_STREQ(Invoke_o_ui64toa(255ULL, b, 16).value(), "ff"); }
    { char b[32]{}; EXPECT_EQ(Invoke_ui64toa_s(255ULL, b, 32U, 16).value(), 0); EXPECT_STREQ(b, "ff"); }
    { char b[32]{}; EXPECT_EQ(Invoke_o_ui64toa_s(255ULL, b, 32U, 16).value(), 0); EXPECT_STREQ(b, "ff"); }
    { wchar_t b[32]{}; EXPECT_STREQ(Invoke_itow(255, b, 16).value(), L"ff"); }
    { wchar_t b[32]{}; EXPECT_STREQ(Invoke_o_itow(255, b, 16).value(), L"ff"); }
    { wchar_t b[32]{}; EXPECT_EQ(Invoke_itow_s(255, b, 32U, 16).value(), 0); EXPECT_STREQ(b, L"ff"); }
    { wchar_t b[32]{}; EXPECT_EQ(Invoke_o_itow_s(255, b, 32U, 16).value(), 0); EXPECT_STREQ(b, L"ff"); }
    { wchar_t b[32]{}; EXPECT_STREQ(Invoke_ltow(255, b, 16).value(), L"ff"); }
    { wchar_t b[32]{}; EXPECT_STREQ(Invoke_o_ltow(255, b, 16).value(), L"ff"); }
    { wchar_t b[32]{}; EXPECT_EQ(Invoke_ltow_s(255, b, 32U, 16).value(), 0); EXPECT_STREQ(b, L"ff"); }
    { wchar_t b[32]{}; EXPECT_EQ(Invoke_o_ltow_s(255, b, 32U, 16).value(), 0); EXPECT_STREQ(b, L"ff"); }
    { wchar_t b[32]{}; EXPECT_STREQ(Invoke_ultow(255U, b, 16).value(), L"ff"); }
    { wchar_t b[32]{}; EXPECT_STREQ(Invoke_o_ultow(255U, b, 16).value(), L"ff"); }
    { wchar_t b[32]{}; EXPECT_EQ(Invoke_ultow_s(255U, b, 32U, 16).value(), 0); EXPECT_STREQ(b, L"ff"); }
    { wchar_t b[32]{}; EXPECT_EQ(Invoke_o_ultow_s(255U, b, 32U, 16).value(), 0); EXPECT_STREQ(b, L"ff"); }
    { wchar_t b[32]{}; EXPECT_STREQ(Invoke_i64tow(255LL, b, 16).value(), L"ff"); }
    { wchar_t b[32]{}; EXPECT_STREQ(Invoke_o_i64tow(255LL, b, 16).value(), L"ff"); }
    { wchar_t b[32]{}; EXPECT_EQ(Invoke_i64tow_s(255LL, b, 32U, 16).value(), 0); EXPECT_STREQ(b, L"ff"); }
    { wchar_t b[32]{}; EXPECT_EQ(Invoke_o_i64tow_s(255LL, b, 32U, 16).value(), 0); EXPECT_STREQ(b, L"ff"); }
    { wchar_t b[32]{}; EXPECT_STREQ(Invoke_ui64tow(255ULL, b, 16).value(), L"ff"); }
    { wchar_t b[32]{}; EXPECT_STREQ(Invoke_o_ui64tow(255ULL, b, 16).value(), L"ff"); }
    { wchar_t b[32]{}; EXPECT_EQ(Invoke_ui64tow_s(255ULL, b, 32U, 16).value(), 0); EXPECT_STREQ(b, L"ff"); }
    { wchar_t b[32]{}; EXPECT_EQ(Invoke_o_ui64tow_s(255ULL, b, 32U, 16).value(), 0); EXPECT_STREQ(b, L"ff"); }
    { wchar_t w[16]{}; EXPECT_EQ(Invokembstowcs(w, "Hello", 16U).value(), 5U); EXPECT_STREQ(w, L"Hello"); }
    { wchar_t w[16]{}; EXPECT_EQ(Invoke_o_mbstowcs(w, "Hello", 16U).value(), 5U); EXPECT_STREQ(w, L"Hello"); }
    { wchar_t w[16]{}; EXPECT_EQ(Invoke_mbstowcs_l(w, "Hello", 16U, loc.Get()).value(), 5U); EXPECT_STREQ(w, L"Hello"); }
    { wchar_t w[16]{}; EXPECT_EQ(Invoke_o_mbstowcs_l(w, "Hello", 16U, loc.Get()).value(), 5U); EXPECT_STREQ(w, L"Hello"); }
    { std::size_t n = 0U; wchar_t w[16]{}; EXPECT_EQ(Invokembstowcs_s(&n, w, 16U, "Hello", 15U).value(), 0); EXPECT_EQ(n, 6U); EXPECT_STREQ(w, L"Hello"); }
    { std::size_t n = 0U; wchar_t w[16]{}; EXPECT_EQ(Invoke_o_mbstowcs_s(&n, w, 16U, "Hello", 15U).value(), 0); EXPECT_EQ(n, 6U); EXPECT_STREQ(w, L"Hello"); }
    { std::size_t n = 0U; wchar_t w[16]{}; EXPECT_EQ(Invoke_mbstowcs_s_l(&n, w, 16U, "Hello", 15U, loc.Get()).value(), 0); EXPECT_STREQ(w, L"Hello"); }
    { std::size_t n = 0U; wchar_t w[16]{}; EXPECT_EQ(Invoke_o_mbstowcs_s_l(&n, w, 16U, "Hello", 15U, loc.Get()).value(), 0); EXPECT_STREQ(w, L"Hello"); }
    { char c[16]{}; EXPECT_EQ(Invokewcstombs(c, L"Hello", 16U).value(), 5U); EXPECT_STREQ(c, "Hello"); }
    { char c[16]{}; EXPECT_EQ(Invoke_o_wcstombs(c, L"Hello", 16U).value(), 5U); EXPECT_STREQ(c, "Hello"); }
    { char c[16]{}; EXPECT_EQ(Invoke_wcstombs_l(c, L"Hello", 16U, loc.Get()).value(), 5U); EXPECT_STREQ(c, "Hello"); }
    { char c[16]{}; EXPECT_EQ(Invoke_o_wcstombs_l(c, L"Hello", 16U, loc.Get()).value(), 5U); EXPECT_STREQ(c, "Hello"); }
    { std::size_t n = 0U; char c[16]{}; EXPECT_EQ(Invokewcstombs_s(&n, c, 16U, L"Hello", 15U).value(), 0); EXPECT_EQ(n, 6U); EXPECT_STREQ(c, "Hello"); }
    { std::size_t n = 0U; char c[16]{}; EXPECT_EQ(Invoke_o_wcstombs_s(&n, c, 16U, L"Hello", 15U).value(), 0); EXPECT_EQ(n, 6U); EXPECT_STREQ(c, "Hello"); }
    { std::size_t n = 0U; char c[16]{}; EXPECT_EQ(Invoke_wcstombs_s_l(&n, c, 16U, L"Hello", 15U, loc.Get()).value(), 0); EXPECT_STREQ(c, "Hello"); }
    { std::size_t n = 0U; char c[16]{}; EXPECT_EQ(Invoke_o_wcstombs_s_l(&n, c, 16U, L"Hello", 15U, loc.Get()).value(), 0); EXPECT_STREQ(c, "Hello"); }
    { wchar_t w = 0; EXPECT_EQ(Invokembtowc(&w, "Q", 1U).value(), 1); EXPECT_EQ(w, L'Q'); }
    { wchar_t w = 0; EXPECT_EQ(Invoke_o_mbtowc(&w, "Q", 1U).value(), 1); EXPECT_EQ(w, L'Q'); }
    { wchar_t w = 0; EXPECT_EQ(Invoke_mbtowc_l(&w, "Q", 1U, loc.Get()).value(), 1); EXPECT_EQ(w, L'Q'); }
    { wchar_t w = 0; EXPECT_EQ(Invoke_o_mbtowc_l(&w, "Q", 1U, loc.Get()).value(), 1); EXPECT_EQ(w, L'Q'); }
    { char c[8]{}; EXPECT_EQ(Invokewctomb(c, L'R').value(), 1); EXPECT_EQ(c[0], 'R'); }
    { char c[8]{}; EXPECT_EQ(Invoke_o_wctomb(c, L'R').value(), 1); EXPECT_EQ(c[0], 'R'); }
    { char c[8]{}; EXPECT_EQ(Invoke_wctomb_l(c, L'R', loc.Get()).value(), 1); EXPECT_EQ(c[0], 'R'); }
    { char c[8]{}; EXPECT_EQ(Invoke_o_wctomb_l(c, L'R', loc.Get()).value(), 1); EXPECT_EQ(c[0], 'R'); }
    { std::int32_t n = 0; char c[8]{}; EXPECT_EQ(Invokewctomb_s(&n, c, 8U, L'R').value(), 0); EXPECT_EQ(n, 1); EXPECT_EQ(c[0], 'R'); }
    { std::int32_t n = 0; char c[8]{}; EXPECT_EQ(Invoke_o_wctomb_s(&n, c, 8U, L'R').value(), 0); EXPECT_EQ(n, 1); EXPECT_EQ(c[0], 'R'); }
    { std::int32_t n = 0; char c[8]{}; EXPECT_EQ(Invoke_wctomb_s_l(&n, c, 8U, L'R', loc.Get()).value(), 0); EXPECT_EQ(c[0], 'R'); }
    { std::int32_t n = 0; char c[8]{}; EXPECT_EQ(Invoke_o_wctomb_s_l(&n, c, 8U, L'R', loc.Get()).value(), 0); EXPECT_EQ(c[0], 'R'); }
    EXPECT_EQ(Invokemblen("A", 1U).value(), 1);
    EXPECT_EQ(Invoke_o_mblen("A", 1U).value(), 1);
    EXPECT_EQ(Invoke_mblen_l("A", 1U, loc.Get()).value(), 1);
    EXPECT_EQ(Invoke_o_mblen_l("A", 1U, loc.Get()).value(), 1);
    EXPECT_EQ(Invokebtowc('A').value(), static_cast<std::uint16_t>(L'A'));
    EXPECT_EQ(Invoke_o_btowc('A').value(), static_cast<std::uint16_t>(L'A'));
    EXPECT_EQ(Invokewctob(static_cast<std::uint16_t>(L'A')).value(), 'A');
    EXPECT_EQ(Invoke_o_wctob(static_cast<std::uint16_t>(L'A')).value(), 'A');
    { std::uint64_t st = 0ULL; EXPECT_EQ(Invokembrlen("A", 1U, &st).value(), 1U); }
    { std::uint64_t st = 0ULL; EXPECT_EQ(Invoke_o_mbrlen("A", 1U, &st).value(), 1U); }
    { std::uint64_t st = 0ULL; wchar_t w = 0; EXPECT_EQ(Invokembrtowc(&w, "B", 1U, &st).value(), 1U); EXPECT_EQ(w, L'B'); }
    { std::uint64_t st = 0ULL; wchar_t w = 0; EXPECT_EQ(Invoke_o_mbrtowc(&w, "B", 1U, &st).value(), 1U); EXPECT_EQ(w, L'B'); }
    { std::uint64_t st = 0ULL; char c[8]{}; EXPECT_EQ(Invokewcrtomb(c, L'C', &st).value(), 1U); EXPECT_EQ(c[0], 'C'); }
    { std::uint64_t st = 0ULL; char c[8]{}; EXPECT_EQ(Invoke_o_wcrtomb(c, L'C', &st).value(), 1U); EXPECT_EQ(c[0], 'C'); }
    { std::uint64_t st = 0ULL; std::size_t n = 0U; char c[8]{}; EXPECT_EQ(Invokewcrtomb_s(&n, c, 8U, L'C', &st).value(), 0); EXPECT_EQ(c[0], 'C'); }
    { std::uint64_t st = 0ULL; std::size_t n = 0U; char c[8]{}; EXPECT_EQ(Invoke_o_wcrtomb_s(&n, c, 8U, L'C', &st).value(), 0); EXPECT_EQ(c[0], 'C'); }
    { std::uint64_t st = 0ULL; void* s = std::bit_cast<void*>(static_cast<const char*>("Hi")); wchar_t w[8]{}; EXPECT_EQ(Invokembsrtowcs(w, &s, 8U, &st).value(), 2U); EXPECT_STREQ(w, L"Hi"); }
    { std::uint64_t st = 0ULL; void* s = std::bit_cast<void*>(static_cast<const char*>("Hi")); wchar_t w[8]{}; EXPECT_EQ(Invoke_o_mbsrtowcs(w, &s, 8U, &st).value(), 2U); EXPECT_STREQ(w, L"Hi"); }
    { std::uint64_t st = 0ULL; std::size_t n = 0U; const char* s = "Hi"; wchar_t w[8]{}; EXPECT_EQ(Invokembsrtowcs_s(&n, w, 8U, &s, 7U, &st).value(), 0); EXPECT_STREQ(w, L"Hi"); }
    { std::uint64_t st = 0ULL; std::size_t n = 0U; const char* s = "Hi"; wchar_t w[8]{}; EXPECT_EQ(Invoke_o_mbsrtowcs_s(&n, w, 8U, &s, 7U, &st).value(), 0); EXPECT_STREQ(w, L"Hi"); }
    { std::uint64_t st = 0ULL; void* s = std::bit_cast<void*>(static_cast<const wchar_t*>(L"Hi")); char c[8]{}; EXPECT_EQ(Invokewcsrtombs(c, &s, 8U, &st).value(), 2U); EXPECT_STREQ(c, "Hi"); }
    { std::uint64_t st = 0ULL; void* s = std::bit_cast<void*>(static_cast<const wchar_t*>(L"Hi")); char c[8]{}; EXPECT_EQ(Invoke_o_wcsrtombs(c, &s, 8U, &st).value(), 2U); EXPECT_STREQ(c, "Hi"); }
    { std::uint64_t st = 0ULL; std::size_t n = 0U; void* s = std::bit_cast<void*>(static_cast<const wchar_t*>(L"Hi")); char c[8]{}; EXPECT_EQ(Invokewcsrtombs_s(&n, c, 8U, &s, 7U, &st).value(), 0); EXPECT_STREQ(c, "Hi"); }
    { std::uint64_t st = 0ULL; std::size_t n = 0U; void* s = std::bit_cast<void*>(static_cast<const wchar_t*>(L"Hi")); char c[8]{}; EXPECT_EQ(Invoke_o_wcsrtombs_s(&n, c, 8U, &s, 7U, &st).value(), 0); EXPECT_STREQ(c, "Hi"); }
    { std::uint64_t st = 0ULL; char c[8]{}; EXPECT_EQ(Invokec16rtomb(c, u'D', &st).value(), 1U); EXPECT_EQ(c[0], 'D'); }
    { std::uint64_t st = 0ULL; char16_t u = u'\0'; EXPECT_EQ(Invokembrtoc16(&u, "E", 1U, &st).value(), 1U); EXPECT_EQ(u, u'E'); }
    { std::uint64_t st = 0ULL; char16_t u = u'\0'; EXPECT_EQ(Invoke_o_mbrtoc16(&u, "E", 1U, &st).value(), 1U); EXPECT_EQ(u, u'E'); }
    { std::uint64_t st = 0ULL; char c[8]{}; EXPECT_EQ(Invokec32rtomb(c, U'F', &st).value(), 1U); EXPECT_EQ(c[0], 'F'); }
    { std::uint64_t st = 0ULL; char32_t u = U'\0'; EXPECT_EQ(Invokembrtoc32(&u, "G", 1U, &st).value(), 1U); EXPECT_EQ(u, U'G'); }
    { std::uint64_t st = 0ULL; char32_t u = U'\0'; EXPECT_EQ(Invoke_o_mbrtoc32(&u, "G", 1U, &st).value(), 1U); EXPECT_EQ(u, U'G'); }
}

TEST(Func_UcrtBase_StrAndStdlib, HeapBitDivSortSearchFenvErrnoAndLocaleQueries)
{
    {
        {
        void* p = Invokemalloc(64U).value(); ASSERT_NE(p, nullptr);
        EXPECT_GE(Invoke_msize(p).value(), 64U);
        p = Invokerealloc(p, 128U).value(); ASSERT_NE(p, nullptr); EXPECT_GE(Invoke_msize(p).value(), 128U);
        static_cast<void>(Invokefree(p));
        }
        {
        void* p = Invoke_o_malloc(64U).value(); ASSERT_NE(p, nullptr);
        EXPECT_GE(Invoke_msize(p).value(), 64U);
        p = Invokerealloc(p, 128U).value(); ASSERT_NE(p, nullptr); EXPECT_GE(Invoke_msize(p).value(), 128U);
        static_cast<void>(Invokefree(p));
        }
        {
        void* p = Invokecalloc(8U, 4U).value(); ASSERT_NE(p, nullptr); std::uint32_t z = 1U; std::memcpy(&z, p, 4U); EXPECT_EQ(z, 0U);
        p = Invoke_recalloc(p, 16U, 4U).value(); ASSERT_NE(p, nullptr); static_cast<void>(Invokefree(p));
        }
        {
        void* p = Invoke_o_calloc(8U, 4U).value(); ASSERT_NE(p, nullptr); std::uint32_t z = 1U; std::memcpy(&z, p, 4U); EXPECT_EQ(z, 0U);
        p = Invoke_recalloc(p, 16U, 4U).value(); ASSERT_NE(p, nullptr); static_cast<void>(Invokefree(p));
        }
        {
        void* p = Invoke_malloc_base(32U).value(); ASSERT_NE(p, nullptr);
        std::memset(p, 0x5A, 32U);
        const auto rRealloc1 = Invoke_realloc_base(p, 64U);
        ExpectPtrNonNull(rRealloc1, "_realloc_base[grow_1]");
        ASSERT_TRUE(rRealloc1.has_value() && *rRealloc1 != nullptr);
        void* p2 = *rRealloc1;
        EXPECT_EQ(static_cast<const unsigned char*>(p2)[0], 0x5AU);
        EXPECT_EQ(static_cast<const unsigned char*>(p2)[31], 0x5AU);
        ExpectVoidOk(Invoke_free_base(p2), "_free_base");
        }
        {
        void* p = Invoke_o_malloc_base(32U).value(); ASSERT_NE(p, nullptr);
        std::memset(p, 0x3C, 32U);
        const auto rRealloc2 = Invoke_realloc_base(p, 64U);
        ExpectPtrNonNull(rRealloc2, "_realloc_base[grow_2]");
        ASSERT_TRUE(rRealloc2.has_value() && *rRealloc2 != nullptr);
        void* p2 = *rRealloc2;
        EXPECT_EQ(static_cast<const unsigned char*>(p2)[0], 0x3CU);
        EXPECT_EQ(static_cast<const unsigned char*>(p2)[31], 0x3CU);
        ExpectVoidOk(Invoke_free_base(p2), "_free_base");
        ExpectPtrNull(Invoke_realloc_base(nullptr, static_cast<std::size_t>(-1)), "_realloc_base[overflow]");
        }
        {
        void* p = Invoke_calloc_base(4U, 8U).value(); ASSERT_NE(p, nullptr);
        ExpectVoidOk(Invoke_free_base(p), "_free_base");
        }
        {
        void* p = Invoke_o_calloc_base(4U, 8U).value(); ASSERT_NE(p, nullptr);
        ExpectVoidOk(Invoke_free_base(p), "_free_base");
        }
        {
        void* p = Invoke_o_malloc(32U).value(); ASSERT_NE(p, nullptr); p = Invoke_o_realloc(p, 64U).value(); ASSERT_NE(p, nullptr);
        EXPECT_GE(Invoke_o_msize(p).value(), 64U);
        ExpectVoidOk(Invoke_o_free(p), "_o_free");
        }
        {
            void* p = Invoke_o_calloc(4U, 4U).value(); ASSERT_NE(p, nullptr); p = Invoke_o_recalloc(p, 8U, 4U).value(); ASSERT_NE(p, nullptr); ExpectVoidOk(Invoke_o_free(p), "_o_free");
        }
        {
            void* p = Invokemalloc(64U).value(); ASSERT_NE(p, nullptr); CbNt::Testing::ExpectValNe(Invoke_expand(p, 32U), 0ULL, "Invoke_expand"); static_cast<void>(Invokefree(p));
        }
        {
            void* p = Invokemalloc(64U).value(); ASSERT_NE(p, nullptr); CbNt::Testing::ExpectValNe(Invoke_o_expand(p, 32U), 0ULL, "Invoke_o_expand"); static_cast<void>(Invokefree(p));
        }
        {
        void* p = Invoke_aligned_malloc(64U, 64U).value(); ASSERT_NE(p, nullptr); EXPECT_EQ(std::bit_cast<std::uintptr_t>(p) & 63U, 0U);
        EXPECT_GE(Invoke_aligned_msize(p, 64U, 0U).value(), 64U);
        p = Invoke_aligned_realloc(p, 128U, 64U).value(); ASSERT_NE(p, nullptr);
        std::memset(p, 0xA5, 16U);
        const auto rAlignedRec1 = Invoke_aligned_recalloc(p, 128U, 4U, 64U);
        ExpectPtrNonNull(rAlignedRec1, "_aligned_recalloc[grow_1]");
        ASSERT_TRUE(rAlignedRec1.has_value() && *rAlignedRec1 != nullptr);
        void* pRec1 = *rAlignedRec1;
        EXPECT_EQ(std::bit_cast<std::uintptr_t>(pRec1) & 63U, 0U);
        EXPECT_EQ(static_cast<const unsigned char*>(pRec1)[0], 0xA5U);
        EXPECT_EQ(static_cast<const unsigned char*>(pRec1)[15], 0xA5U);
        EXPECT_EQ(static_cast<const unsigned char*>(pRec1)[511], 0x00U);
        ExpectVoidOk(Invoke_aligned_free(pRec1), "_aligned_free");
        }
        {
        void* p = Invoke_o_aligned_malloc(64U, 64U).value(); ASSERT_NE(p, nullptr); EXPECT_EQ(std::bit_cast<std::uintptr_t>(p) & 63U, 0U);
        EXPECT_GE(Invoke_aligned_msize(p, 64U, 0U).value(), 64U);
        p = Invoke_aligned_realloc(p, 128U, 64U).value(); ASSERT_NE(p, nullptr);
        std::memset(p, 0x6B, 16U);
        const auto rAlignedRec2 = Invoke_aligned_recalloc(p, 128U, 4U, 64U);
        ExpectPtrNonNull(rAlignedRec2, "_aligned_recalloc[grow_2]");
        ASSERT_TRUE(rAlignedRec2.has_value() && *rAlignedRec2 != nullptr);
        void* pRec2 = *rAlignedRec2;
        EXPECT_EQ(std::bit_cast<std::uintptr_t>(pRec2) & 63U, 0U);
        EXPECT_EQ(static_cast<const unsigned char*>(pRec2)[0], 0x6BU);
        EXPECT_EQ(static_cast<const unsigned char*>(pRec2)[511], 0x00U);
        ExpectVoidOk(Invoke_aligned_free(pRec2), "_aligned_free");
        ExpectPtrNull(Invoke_aligned_recalloc(nullptr, static_cast<std::size_t>(-1), 2U, 64U), "_aligned_recalloc[overflow]");
        }
        {
        void* p = Invoke_aligned_offset_malloc(64U, 32U, 8U).value(); ASSERT_NE(p, nullptr);
        p = Invoke_aligned_offset_realloc(p, 96U, 32U, 8U).value(); ASSERT_NE(p, nullptr);
        std::memset(p, 0xC3, 16U);
        const auto rAlignedOffRec1 = Invoke_aligned_offset_recalloc(p, 128U, 4U, 32U, 8U);
        ExpectPtrNonNull(rAlignedOffRec1, "_aligned_offset_recalloc[grow_1]");
        ASSERT_TRUE(rAlignedOffRec1.has_value() && *rAlignedOffRec1 != nullptr);
        void* pOffRec1 = *rAlignedOffRec1;
        EXPECT_EQ((std::bit_cast<std::uintptr_t>(pOffRec1) + 8U) & 31U, 0U);
        EXPECT_EQ(static_cast<const unsigned char*>(pOffRec1)[0], 0xC3U);
        EXPECT_EQ(static_cast<const unsigned char*>(pOffRec1)[15], 0xC3U);
        EXPECT_EQ(static_cast<const unsigned char*>(pOffRec1)[511], 0x00U);
        ExpectVoidOk(Invoke_aligned_free(pOffRec1), "_aligned_free");
        }
        {
        void* p = Invoke_o_aligned_offset_malloc(64U, 32U, 8U).value(); ASSERT_NE(p, nullptr);
        p = Invoke_aligned_offset_realloc(p, 96U, 32U, 8U).value(); ASSERT_NE(p, nullptr);
        std::memset(p, 0x9E, 16U);
        const auto rAlignedOffRec2 = Invoke_aligned_offset_recalloc(p, 128U, 4U, 32U, 8U);
        ExpectPtrNonNull(rAlignedOffRec2, "_aligned_offset_recalloc[grow_2]");
        ASSERT_TRUE(rAlignedOffRec2.has_value() && *rAlignedOffRec2 != nullptr);
        void* pOffRec2 = *rAlignedOffRec2;
        EXPECT_EQ((std::bit_cast<std::uintptr_t>(pOffRec2) + 8U) & 31U, 0U);
        EXPECT_EQ(static_cast<const unsigned char*>(pOffRec2)[0], 0x9EU);
        EXPECT_EQ(static_cast<const unsigned char*>(pOffRec2)[511], 0x00U);
        ExpectVoidOk(Invoke_aligned_free(pOffRec2), "_aligned_free");
        ExpectPtrNull(Invoke_aligned_offset_recalloc(nullptr, static_cast<std::size_t>(-1), 2U, 32U, 8U), "_aligned_offset_recalloc[overflow]");
        }
        {
        void* op = Invoke_o_aligned_malloc(64U, 32U).value(); ASSERT_NE(op, nullptr);
        EXPECT_GE(Invoke_o_aligned_msize(op, 32U, 0U).value(), 64U);
        op = Invoke_o_aligned_realloc(op, 128U, 32U).value(); ASSERT_NE(op, nullptr);
        op = Invoke_o_aligned_recalloc(op, 16U, 8U, 32U).value(); ASSERT_NE(op, nullptr);
        ExpectVoidOk(Invoke_o_aligned_free(op), "_o__aligned_free");
        }
        {
        void* oop = Invoke_o_aligned_offset_malloc(64U, 32U, 8U).value(); ASSERT_NE(oop, nullptr);
        oop = Invoke_o_aligned_offset_realloc(oop, 96U, 32U, 8U).value(); ASSERT_NE(oop, nullptr);
        oop = Invoke_o_aligned_offset_recalloc(oop, 24U, 4U, 32U, 8U).value(); ASSERT_NE(oop, nullptr);
        ExpectVoidOk(Invoke_o_aligned_free(oop), "_o__aligned_free[offset]");
        }
        EXPECT_EQ(Invoke_heapchk().value(), -2);
        EXPECT_EQ(Invoke_o_heapchk().value(), -2);
        const int hm1 = Invoke_heapmin().value();
        EXPECT_TRUE(hm1 == 0 || hm1 == -1);
        const int hm2 = Invoke_o_heapmin().value();
        EXPECT_TRUE(hm2 == 0 || hm2 == -1);
        EXPECT_NE(Invoke_get_heap_handle().value(), 0);
        EXPECT_NE(Invoke_o_get_heap_handle().value(), 0);
    }
    EXPECT_EQ(Invokeabs(-42).value(), 42);
    EXPECT_EQ(Invokelabs(-42).value(), 42);
    EXPECT_EQ(Invokellabs(-42LL).value(), 42LL);
    EXPECT_EQ(Invoke_abs64(-42LL).value(), 42LL);
    EXPECT_EQ(Invokeimaxabs(-42LL).value(), 42LL);
    EXPECT_EQ(Invoke_byteswap_ushort(0x1234U).value(), 0x3412U);
    EXPECT_EQ(Invoke_byteswap_ulong(0x12345678U).value(), 0x78563412U);
    EXPECT_EQ(Invoke_byteswap_uint64(0x0102030405060708ULL).value(), 0x0807060504030201ULL);
    EXPECT_EQ(Invoke_rotl(0x80000001U, 1).value(), 0x00000003U);
    EXPECT_EQ(Invoke_rotr(0x00000003U, 1).value(), 0x80000001U);
    EXPECT_EQ(Invoke_lrotl(0x80000001U, 1).value(), 0x00000003U);
    EXPECT_EQ(Invoke_lrotr(0x00000003U, 1).value(), 0x80000001U);
    EXPECT_EQ(Invoke_rotl64(0x8000000000000001ULL, 1).value(), 0x0000000000000003ULL);
    EXPECT_EQ(Invoke_rotr64(0x0000000000000003ULL, 1).value(), 0x8000000000000001ULL);
    { char src[] = "ABCD"; char dst[8]{}; static_cast<void>(Invoke_swab(src, dst, 4)); EXPECT_EQ(std::memcmp(dst, "BADC", 4U), 0); }
    { char src[] = "ABCD"; char dst[8]{}; static_cast<void>(Invoke_o_swab(src, dst, 4)); EXPECT_EQ(std::memcmp(dst, "BADC", 4U), 0); }
    {
        { std::int32_t arr[5] = { 5, 1, 4, 2, 3 }; static_cast<void>(Invokeqsort(arr, 5U, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32))); EXPECT_EQ(arr[0], 1); EXPECT_EQ(arr[4], 5); }
        { std::int32_t arr[5] = { 5, 1, 4, 2, 3 }; static_cast<void>(Invoke_o_qsort(arr, 5U, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32))); EXPECT_EQ(arr[0], 1); EXPECT_EQ(arr[4], 5); }
        { std::int32_t arr[5] = { 9, 3, 7, 1, 5 }; static_cast<void>(Invokeqsort_s(arr, 5U, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32Ctx), nullptr)); EXPECT_EQ(arr[0], 1); EXPECT_EQ(arr[4], 9); }
        { std::int32_t arr[5] = { 9, 3, 7, 1, 5 }; static_cast<void>(Invoke_o_qsort_s(arr, 5U, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32Ctx), nullptr)); EXPECT_EQ(arr[0], 1); EXPECT_EQ(arr[4], 9); }
        { const std::int32_t arr[5] = { 1, 2, 3, 4, 5 }; const std::int32_t key = 4; EXPECT_EQ(Invokebsearch(&key, arr, 5U, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32)).value(), &arr[3]); }
        { const std::int32_t arr[5] = { 1, 2, 3, 4, 5 }; const std::int32_t key = 4; EXPECT_EQ(Invoke_o_bsearch(&key, arr, 5U, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32)).value(), &arr[3]); }
        { const std::int32_t arr[5] = { 1, 2, 3, 4, 5 }; const std::int32_t key = 2; EXPECT_EQ(Invokebsearch_s(&key, arr, 5U, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32Ctx), nullptr).value(), &arr[1]); }
        { const std::int32_t arr[5] = { 1, 2, 3, 4, 5 }; const std::int32_t key = 2; EXPECT_EQ(Invoke_o_bsearch_s(&key, arr, 5U, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32Ctx), nullptr).value(), &arr[1]); }
        { const std::int32_t arr[4] = { 10, 20, 30, 40 }; std::uint32_t cnt = 4U; const std::int32_t key = 30; EXPECT_EQ(Invoke_lfind(&key, arr, &cnt, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32)).value(), &arr[2]); }
        { const std::int32_t arr[4] = { 10, 20, 30, 40 }; std::uint32_t cnt = 4U; const std::int32_t key = 30; EXPECT_EQ(Invoke_o_lfind(&key, arr, &cnt, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32)).value(), &arr[2]); }
        { const std::int32_t arr[4] = { 10, 20, 30, 40 }; std::uint32_t cnt = 4U; const std::int32_t key = 20; EXPECT_EQ(Invoke_lfind_s(&key, arr, &cnt, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32Ctx), nullptr).value(), &arr[1]); }
        { const std::int32_t arr[4] = { 10, 20, 30, 40 }; std::uint32_t cnt = 4U; const std::int32_t key = 20; EXPECT_EQ(Invoke_o_lfind_s(&key, arr, &cnt, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32Ctx), nullptr).value(), &arr[1]); }
        { std::int32_t arr[8] = { 10, 20 }; std::uint32_t cnt = 2U; const std::int32_t key = 30; EXPECT_EQ(Invoke_lsearch(&key, arr, &cnt, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32)).value(), &arr[2]); EXPECT_EQ(cnt, 3U); }
        { std::int32_t arr[8] = { 10, 20 }; std::uint32_t cnt = 2U; const std::int32_t key = 30; EXPECT_EQ(Invoke_o_lsearch(&key, arr, &cnt, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32)).value(), &arr[2]); EXPECT_EQ(cnt, 3U); }
        { std::int32_t arr[8] = { 10, 20 }; std::uint32_t cnt = 2U; const std::int32_t key = 40; EXPECT_EQ(Invoke_lsearch_s(&key, arr, &cnt, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32Ctx), nullptr).value(), &arr[2]); EXPECT_EQ(cnt, 3U); }
        { std::int32_t arr[8] = { 10, 20 }; std::uint32_t cnt = 2U; const std::int32_t key = 40; EXPECT_EQ(Invoke_o_lsearch_s(&key, arr, &cnt, sizeof(std::int32_t), std::bit_cast<void*>(&CmpInt32Ctx), nullptr).value(), &arr[2]); EXPECT_EQ(cnt, 3U); }
        static_cast<void>(Invokesrand(12345U));
        static_cast<void>(Invoke_o_srand(12345U));
        EXPECT_GE(Invokerand().value(), 0);
        EXPECT_GE(Invoke_o_rand().value(), 0);
        { std::uint32_t rv = 0U; EXPECT_EQ(Invokerand_s(&rv).value(), 0); }
        { std::uint32_t rv = 0U; EXPECT_EQ(Invoke_o_rand_s(&rv).value(), 0); }
    }
    {
        const std::int32_t rnd = Invokefegetround().value(); EXPECT_GE(rnd, 0);
        EXPECT_EQ(Invokefesetround(rnd).value(), 0);
        EXPECT_EQ(Invokefeclearexcept(FE_ALL_EXCEPT).value(), 0);
        EXPECT_EQ(Invokefetestexcept(FE_ALL_EXCEPT).value(), 0);
        {
            std::fenv_t env{}; EXPECT_EQ(Invokefegetenv(&env).value(), 0);
            EXPECT_EQ(Invokefesetenv(&env).value(), 0);
        }
        {
            std::fenv_t env{}; EXPECT_EQ(Invokefeholdexcept(&env).value(), 0);
        }
        { std::uint32_t cw = 0U; EXPECT_EQ(Invoke_controlfp_s(&cw, 0U, 0U).value(), 0); }
        { std::uint32_t cw = 0U; EXPECT_EQ(Invoke_o_controlfp_s(&cw, 0U, 0U).value(), 0); }
        CbNt::Testing::ExpectValNe(Invoke_controlfp(0U, 0U), 0ULL, "Invoke_controlfp");
        CbNt::Testing::ExpectValNe(Invoke_control87(0U, 0U), 0ULL, "Invoke_control87");
        CbNt::Testing::ExpectValEq(Invoke_statusfp(), 0ULL, "Invoke_statusfp");
        CbNt::Testing::ExpectValEq(Invoke_clearfp(), 0ULL, "Invoke_clearfp");
    }
    {
        EXPECT_EQ(Invoke_set_errno(13).value(), 0);
        EXPECT_EQ(Invoke_o_set_errno(13).value(), 0);
        { std::int32_t e = 0; EXPECT_EQ(Invoke_get_errno(&e).value(), 0); EXPECT_EQ(e, 13); }
        { std::int32_t e = 0; EXPECT_EQ(Invoke_o_get_errno(&e).value(), 0); EXPECT_EQ(e, 13); }
        { std::int32_t* ep = Invoke_errno().value(); ASSERT_NE(ep, nullptr); EXPECT_EQ(*ep, 13); }
        { std::int32_t* ep = Invoke_o_errno().value(); ASSERT_NE(ep, nullptr); EXPECT_EQ(*ep, 13); *ep = 0; }
        EXPECT_EQ(Invoke_set_doserrno(5U).value(), 0);
        EXPECT_EQ(Invoke_o_set_doserrno(5U).value(), 0);
        { std::uint32_t de = 0U; EXPECT_EQ(Invoke_get_doserrno(&de).value(), 0); EXPECT_EQ(de, 5U); }
        { std::uint32_t de = 0U; EXPECT_EQ(Invoke_o_get_doserrno(&de).value(), 0); EXPECT_EQ(de, 5U); }
        { std::uint32_t* dep = Invoke_doserrno().value(); ASSERT_NE(dep, nullptr); EXPECT_EQ(*dep, 5U); *dep = 0U; }
        EXPECT_NE(Invokelocaleconv().value(), nullptr);
        EXPECT_NE(Invoke_o_localeconv().value(), nullptr);
        { _locale_t cl = Invoke_get_current_locale().value(); ASSERT_NE(cl, nullptr); Invoke_free_locale(cl).value(); }
        { _locale_t wl = Invoke_wcreate_locale(0, L"C").value(); ASSERT_NE(wl, nullptr); Invoke_free_locale(wl).value(); }
        { _locale_t wl = Invoke_o_wcreate_locale(0, L"C").value(); ASSERT_NE(wl, nullptr); Invoke_free_locale(wl).value(); }
        { _locale_t ol = Invoke_o_create_locale(0, "C").value(); ASSERT_NE(ol, nullptr); Invoke_o_free_locale(ol).value(); }
        { char* d = Invoke_Getdays().value(); ASSERT_NE(d, nullptr); EXPECT_NE(std::strstr(d, "Sun"), nullptr); static_cast<void>(Invokefree(d)); }
        { char* d = Invoke_o_Getdays().value(); ASSERT_NE(d, nullptr); EXPECT_NE(std::strstr(d, "Sun"), nullptr); static_cast<void>(Invokefree(d)); }
        { char* m = Invoke_Getmonths().value(); ASSERT_NE(m, nullptr); EXPECT_NE(std::strstr(m, "Jan"), nullptr); static_cast<void>(Invokefree(m)); }
        { char* m = Invoke_o_Getmonths().value(); ASSERT_NE(m, nullptr); EXPECT_NE(std::strstr(m, "Jan"), nullptr); static_cast<void>(Invokefree(m)); }
        { void* t = Invoke_Gettnames().value(); ASSERT_NE(t, nullptr); static_cast<void>(Invokefree(t)); }
        { void* t = Invoke_o_Gettnames().value(); ASSERT_NE(t, nullptr); static_cast<void>(Invokefree(t)); }
        { wchar_t* d = Invoke_W_Getdays().value(); ASSERT_NE(d, nullptr); EXPECT_NE(std::wcsstr(d, L"Sun"), nullptr); static_cast<void>(Invokefree(d)); }
        { wchar_t* d = Invoke_o_W_Getdays().value(); ASSERT_NE(d, nullptr); EXPECT_NE(std::wcsstr(d, L"Sun"), nullptr); static_cast<void>(Invokefree(d)); }
        { wchar_t* m = Invoke_W_Getmonths().value(); ASSERT_NE(m, nullptr); EXPECT_NE(std::wcsstr(m, L"Jan"), nullptr); static_cast<void>(Invokefree(m)); }
        { wchar_t* m = Invoke_o_W_Getmonths().value(); ASSERT_NE(m, nullptr); EXPECT_NE(std::wcsstr(m, L"Jan"), nullptr); static_cast<void>(Invokefree(m)); }
        { void* t = Invoke_W_Gettnames().value(); ASSERT_NE(t, nullptr); static_cast<void>(Invokefree(t)); }
        { void* t = Invoke_o_W_Gettnames().value(); ASSERT_NE(t, nullptr); static_cast<void>(Invokefree(t)); }
        EXPECT_GE(Invoke_mb_cur_max_func().value(), 1);
        EXPECT_GE(Invoke_o_mb_cur_max_func().value(), 1);
        { ScopedCrtLoc l2; EXPECT_GE(Invoke_mb_cur_max_l_func(l2.Get()).value(), 1); }
        CbNt::Testing::ExpectValEq(Invoke_lc_codepage_func(), 0ULL, "Invoke_lc_codepage_func");
        CbNt::Testing::ExpectValEq(Invoke_o_lc_codepage_func(), 0ULL, "Invoke_o_lc_codepage_func");
        CbNt::Testing::ExpectValEq(Invoke_lc_collate_cp_func(), 0ULL, "Invoke_lc_collate_cp_func");
        CbNt::Testing::ExpectValEq(Invoke_o_lc_collate_cp_func(), 0ULL, "Invoke_o_lc_collate_cp_func");
        EXPECT_NE(Invoke_lc_locale_name_func().value(), nullptr);
        EXPECT_NE(Invoke_o_lc_locale_name_func().value(), nullptr);
        EXPECT_GE(Invoke_getmbcp().value(), 0);
        EXPECT_GE(Invoke_o_getmbcp().value(), 0);
        EXPECT_NE(Invoke_daylight().value(), nullptr);
        EXPECT_NE(Invoke_o_daylight().value(), nullptr);
        EXPECT_NE(Invoke_dstbias().value(), nullptr);
        EXPECT_NE(Invoke_o_dstbias().value(), nullptr);
        EXPECT_NE(Invoke_timezone().value(), nullptr);
        EXPECT_NE(Invoke_o_timezone().value(), nullptr);
        EXPECT_NE(Invoke_tzname().value(), nullptr);
        EXPECT_NE(Invoke_o_tzname().value(), nullptr);
        EXPECT_NE(Invoke_fpecode().value(), nullptr);
        EXPECT_NE(Invoke_sys_errlist().value(), nullptr);
        EXPECT_GT(*Invoke_sys_nerr().value(), 0);
        EXPECT_EQ(Invoke_threadid().value(), ::GetCurrentThreadId());
        EXPECT_NE(Invoke_threadhandle().value(), 0U);
    }
}
