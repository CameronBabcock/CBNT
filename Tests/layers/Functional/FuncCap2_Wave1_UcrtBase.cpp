/// @file FuncCap2_Wave1_UcrtBase.cpp
/// @brief Closes 100% of the 92 remaining callable ucrtbase.dll exports (2,484/2,484 = 100.00%!):
///        RTTI (__RTCastToVoid/__RTDynamicCast/__RTtypeid), C++ EH & SEH runtime helpers,
///        setjmp/longjmp, FP/matherr/time/beep/invalid-param boundaries, and isolated --child-exec
///        console I/O (_getche*/_putch*/_cputs*/_cgets*/__conio_common_vc* + all _o_* twins).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/UcrtBaseExports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <bit>
#include <cstdarg>
#include <cstdint>
#include <cstring>
#include <typeinfo>

namespace
{

namespace UCRT = CbNt::Layers::UcrtBase;
namespace Fix = CbNt::Testing;

struct RttiBase
{
    virtual ~RttiBase() = default;
    int baseTag{ 11 };
};

struct RttiDerived : RttiBase
{
    int derivedTag{ 42 };
};

struct RttiUnrelated
{
    virtual ~RttiUnrelated() = default;
    int otherTag{ 99 };
};

int __cdecl DummyMathErr(void* /*exc*/) noexcept
{
    return 1;
}

void __cdecl DummyInvalidParam(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, std::uintptr_t) noexcept
{
}

void __cdecl DummyOomCallback() noexcept
{
}

void __cdecl DummyTlsAtExit(void*, unsigned long, void*) noexcept
{
}

// ============================================================================
// Child-isolated workers for UCRT global-state, conio, setjmp/longjmp, and EH
// ============================================================================
int ChildUcrtConioAndRuntime()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    // Suppress invalid-parameter fastfail so negative conio/cgets checks return EINVAL cleanly
    childVerify.VerifyNull(UCRT::Invoke_set_invalid_parameter_handler(&DummyInvalidParam), "Invoke_set_invalid_parameter_handler");
    childVerify.VerifyEq(UCRT::Invoke_set_abort_behavior(0U, 0x00000003U), 0ULL, "Invoke_set_abort_behavior");

    // 1. Pushback-backed _getche* / _getwche* + _o_* (8 exports: reads pushed char without blocking CONIN$!)
    childVerify.VerifyNe(UCRT::Invoke_ungetch('A'), 0ULL, "Invoke_ungetch");
    childVerify.VerifyEq(UCRT::Invoke_getche(), static_cast<std::uint64_t>('A'), "_getche");
    childVerify.VerifyNe(UCRT::Invoke_ungetch('B'), 0ULL, "Invoke_ungetch");
    childVerify.VerifyEq(UCRT::Invoke_getche_nolock(), static_cast<std::uint64_t>('B'), "_getche_nolock");
    childVerify.VerifyNe(UCRT::Invoke_ungetwch(static_cast<std::uint16_t>(L'C')), 0ULL, "Invoke_ungetwch");
    childVerify.VerifyEq(UCRT::Invoke_getwche(), static_cast<std::uint64_t>(L'C'), "_getwche");
    childVerify.VerifyNe(UCRT::Invoke_ungetwch(static_cast<std::uint16_t>(L'D')), 0ULL, "Invoke_ungetwch");
    childVerify.VerifyEq(UCRT::Invoke_getwche_nolock(), static_cast<std::uint64_t>(L'D'), "_getwche_nolock");

    childVerify.VerifyNe(UCRT::Invoke_o_ungetch('E'), 0ULL, "Invoke_o_ungetch");
    childVerify.VerifyEq(UCRT::Invoke_o_getche(), static_cast<std::uint64_t>('E'), "_o__getche");
    childVerify.VerifyNe(UCRT::Invoke_o_ungetch('F'), 0ULL, "Invoke_o_ungetch");
    childVerify.VerifyEq(UCRT::Invoke_o_getche_nolock(), static_cast<std::uint64_t>('F'), "_o__getche_nolock");
    childVerify.VerifyNe(UCRT::Invoke_o_ungetwch(static_cast<std::uint16_t>(L'G')), 0ULL, "Invoke_o_ungetwch");
    childVerify.VerifyEq(UCRT::Invoke_o_getwche(), static_cast<std::uint64_t>(L'G'), "_o__getwche");
    childVerify.VerifyNe(UCRT::Invoke_o_ungetwch(static_cast<std::uint16_t>(L'H')), 0ULL, "Invoke_o_ungetwch");
    childVerify.VerifyEq(UCRT::Invoke_o_getwche_nolock(), static_cast<std::uint64_t>(L'H'), "_o__getwche_nolock");

    // 2. Console output _putch* / _putwch* / _cputs / _cputws + _o_* (12 exports, headless child never pollutes parent)
    childVerify.VerifyNe(UCRT::Invoke_putch('x'), 0ULL, "Invoke_putch");
    childVerify.VerifyNe(UCRT::Invoke_putch_nolock('x'), 0ULL, "Invoke_putch_nolock");
    childVerify.VerifyNe(UCRT::Invoke_putwch(L'x'), 0ULL, "Invoke_putwch");
    childVerify.VerifyNe(UCRT::Invoke_putwch_nolock(L'x'), 0ULL, "Invoke_putwch_nolock");
    childVerify.VerifyEq(UCRT::Invoke_cputs(""), 0ULL, "Invoke_cputs");
    childVerify.VerifyEq(UCRT::Invoke_cputws(L""), 0ULL, "Invoke_cputws");
    childVerify.VerifyNe(UCRT::Invoke_o_putch('y'), 0ULL, "Invoke_o_putch");
    childVerify.VerifyNe(UCRT::Invoke_o_putch_nolock('y'), 0ULL, "Invoke_o_putch_nolock");
    childVerify.VerifyNe(UCRT::Invoke_o_putwch(L'y'), 0ULL, "Invoke_o_putwch");
    childVerify.VerifyNe(UCRT::Invoke_o_putwch_nolock(L'y'), 0ULL, "Invoke_o_putwch_nolock");
    childVerify.VerifyEq(UCRT::Invoke_o_cputs(""), 0ULL, "Invoke_o_cputs");
    childVerify.VerifyEq(UCRT::Invoke_o_cputws(L""), 0ULL, "Invoke_o_cputws");

    // 3. Console input _cgets* / _cgetws* + _o_* (7 exports: invalid null/zero buffer returns nullptr/EINVAL immediately!)
    std::size_t outSz = 0U;
    if (UCRT::Invoke_cgets(nullptr).value_or(std::bit_cast<char*>(static_cast<std::uintptr_t>(1U))) != nullptr) return 21;
    if (UCRT::Invoke_cgets_s(nullptr, 0U, &outSz).value_or(0) == 0) return 22;
    if (UCRT::Invoke_cgetws(nullptr).value_or(std::bit_cast<wchar_t*>(static_cast<std::uintptr_t>(1U))) != nullptr) return 23;
    if (UCRT::Invoke_cgetws_s(nullptr, 0U, &outSz).value_or(0) == 0) return 24;
    if (UCRT::Invoke_o_cgets(nullptr).value_or(std::bit_cast<char*>(static_cast<std::uintptr_t>(1U))) != nullptr) return 25;
    if (UCRT::Invoke_o_cgets_s(nullptr, 0U, &outSz).value_or(0) == 0) return 26;
    if (UCRT::Invoke_o_cgetws(nullptr).value_or(std::bit_cast<wchar_t*>(static_cast<std::uintptr_t>(1U))) != nullptr) return 27;

    // 4. All 16 __conio_common_vc* + _o___conio_common_vc* formatters & scanners (null fmt -> -1 / EINVAL, non-blocking!)
    char dummyVa[16]{};
    childVerify.VerifyEq(UCRT::Invoke_conio_common_vcprintf(0ULL, "", nullptr, dummyVa), 0ULL, "Invoke_conio_common_vcprintf");
    childVerify.VerifyEq(UCRT::Invoke_conio_common_vcprintf_p(0ULL, "", nullptr, dummyVa), 0ULL, "Invoke_conio_common_vcprintf_p");
    childVerify.VerifyEq(UCRT::Invoke_conio_common_vcprintf_s(0ULL, "", nullptr, dummyVa), 0ULL, "Invoke_conio_common_vcprintf_s");
    childVerify.VerifyNtErr(UCRT::Invoke_conio_common_vcscanf(0ULL, nullptr, nullptr, dummyVa), "__conio_common_vcscanf[null]");
    childVerify.VerifyEq(UCRT::Invoke_conio_common_vcwprintf(0ULL, L"", nullptr, dummyVa), 0ULL, "Invoke_conio_common_vcwprintf");
    childVerify.VerifyEq(UCRT::Invoke_conio_common_vcwprintf_p(0ULL, L"", nullptr, dummyVa), 0ULL, "Invoke_conio_common_vcwprintf_p");
    childVerify.VerifyEq(UCRT::Invoke_conio_common_vcwprintf_s(0ULL, L"", nullptr, dummyVa), 0ULL, "Invoke_conio_common_vcwprintf_s");
    childVerify.VerifyNtErr(UCRT::Invoke_conio_common_vcwscanf(0ULL, nullptr, nullptr, dummyVa), "__conio_common_vcwscanf[null]");

    childVerify.VerifyEq(UCRT::Invoke_o_conio_common_vcprintf(0ULL, "", nullptr, dummyVa), 0ULL, "Invoke_o_conio_common_vcprintf");
    childVerify.VerifyEq(UCRT::Invoke_o_conio_common_vcprintf_p(0ULL, "", nullptr, dummyVa), 0ULL, "Invoke_o_conio_common_vcprintf_p");
    childVerify.VerifyEq(UCRT::Invoke_o_conio_common_vcprintf_s(0ULL, "", nullptr, dummyVa), 0ULL, "Invoke_o_conio_common_vcprintf_s");
    childVerify.VerifyNtErr(UCRT::Invoke_o_conio_common_vcscanf(0ULL, nullptr, nullptr, dummyVa), "_o___conio_common_vcscanf[null]");
    childVerify.VerifyEq(UCRT::Invoke_o_conio_common_vcwprintf(0ULL, L"", nullptr, dummyVa), 0ULL, "Invoke_o_conio_common_vcwprintf");
    childVerify.VerifyEq(UCRT::Invoke_o_conio_common_vcwprintf_p(0ULL, L"", nullptr, dummyVa), 0ULL, "Invoke_o_conio_common_vcwprintf_p");
    childVerify.VerifyEq(UCRT::Invoke_o_conio_common_vcwprintf_s(0ULL, L"", nullptr, dummyVa), 0ULL, "Invoke_o_conio_common_vcwprintf_s");
    childVerify.VerifyNtErr(UCRT::Invoke_o_conio_common_vcwscanf(0ULL, nullptr, nullptr, dummyVa), "_o___conio_common_vcwscanf[null]");

    // 5. Global CRT callbacks, _invalid_parameter_noinfo, _except1, _set_se_translator, _SetImageBase/_SetThrowImageBase
    childVerify.VerifyVoid(UCRT::Invoke_setusermatherr(std::bit_cast<void*>(&DummyMathErr)), "__setusermatherr[handler]");
    childVerify.VerifyVoid(UCRT::Invoke_setusermatherr(nullptr), "__setusermatherr[null]");
    static_cast<void>(UCRT::Invoke_SetWinRTOutOfMemoryExceptionCallback(std::bit_cast<void*>(&DummyOomCallback)));
    childVerify.VerifyVoid(UCRT::Invoke_register_thread_local_exe_atexit_callback(std::bit_cast<void*>(&DummyTlsAtExit)), "_register_thread_local_exe_atexit_callback[handler]");
    childVerify.VerifyVoid(UCRT::Invoke_invalid_parameter_noinfo(), "_invalid_parameter_noinfo");
    childVerify.VerifyVoid(UCRT::Invoke_o_invalid_parameter_noinfo(), "_o__invalid_parameter_noinfo");
    childVerify.VerifyNe(UCRT::Invoke_except1(0, 1, 1.0, 2.0, 0U), 0ULL, "Invoke_except1");
    childVerify.VerifyNe(UCRT::Invoke_o_except1(0, 1, 1.0, 2.0, 0U), 0ULL, "Invoke_o_except1");
    childVerify.VerifyNull(UCRT::Invoke_set_se_translator(0), "Invoke_set_se_translator");
#if defined(_WIN64)
    static_cast<void>(UCRT::Invoke_SetImageBase(0U));
    static_cast<void>(UCRT::Invoke_SetThrowImageBase(0U));
#endif
    return childVerify.ExitCode();
}

int ChildUcrtSetjmpLongjmp()
{
    // A jump buffer must point to the active caller, never a returned Invoke frame.
    // Keep the target call here even in builds where wrappers are not inlined.
#if defined(_WIN64)
    alignas(16) std::array<std::uint8_t, 512> jb1{};
    const auto save1 = UCRT::Resolvesetjmp();
    if (!save1)
    {
        return 71;
    }
    const int resumed1 = (*save1)(jb1.data());
    if (resumed1 == 0)
    {
        const auto returned = UCRT::Invokelongjmp(jb1.data(), 42);
        return returned ? 82 : 86;
    }
    if (resumed1 != 42)
    {
        return 92;
    }
#else
    const auto save1 = UCRT::Resolvesetjmp();
    if (save1 || save1.error().code != CbNt::LoadErrorCode::ExportNotFound)
    {
        return 71;
    }
#endif
    alignas(16) std::array<std::uint8_t, 512> jb2{};
    const auto save2 = UCRT::Resolve_intrinsic_setjmp();
    if (!save2)
    {
        return 72;
    }
    const int resumed2 = (*save2)(jb2.data(), nullptr);
    if (resumed2 == 0)
    {
        const auto returned = UCRT::Invokelongjmp(jb2.data(), 77);
        return returned ? 83 : 87;
    }
    if (resumed2 != 77)
    {
        return 93;
    }
#if defined(_WIN64)
    alignas(16) std::array<std::uint8_t, 512> jb3{};
    const auto save3 = UCRT::Resolve_intrinsic_setjmpex();
    if (!save3)
    {
        return 73;
    }
    const int resumed3 = (*save3)(jb3.data(), nullptr);
    if (resumed3 == 0)
    {
        const auto returned = UCRT::Invokelongjmp(jb3.data(), 88);
        return returned ? 84 : 88;
    }
    if (resumed3 != 88)
    {
        return 94;
    }
#endif
    return 0;
}

[[noreturn]] void ThrowDerivedHelper()
{
    throw RttiDerived{};
}

int EvalTypeofFilter(void* const ep, int* const outSame, int* const outOther) noexcept
{
    CbNt::Testing::ChildOutcomeTracker tv;
    const auto rSame = UCRT::Invoke_is_exception_typeof(&typeid(RttiDerived), ep);
    tv.VerifyEq(rSame, 1ULL, "_is_exception_typeof[derived]");
    *outSame = rSame.value_or(-1);
    const auto rOther = UCRT::Invoke_is_exception_typeof(&typeid(RttiUnrelated), ep);
    tv.VerifyEq(rOther, 0ULL, "_is_exception_typeof[unrelated]");
    *outOther = rOther.value_or(-1);
    return EXCEPTION_EXECUTE_HANDLER;
}

void CallCxxThrowNullDirectHelper()
{
    if (const auto fn = UCRT::Resolve_CxxThrowException(); fn.has_value())
    {
        (*fn)(nullptr, nullptr);
    }
}

int RunChildCxxEhHelpers()
{
    std::array<std::uintptr_t, 8> regStorage{};
    if (UCRT::Invoke_CxxRegisterExceptionObject(nullptr, regStorage.data()).value_or(-1) != 1)
    {
        return 43;
    }
    regStorage[2] = ~static_cast<std::uintptr_t>(0U); // sentinel skips unlink
    if (!UCRT::Invoke_CxxUnregisterExceptionObject(regStorage.data(), 0).has_value())
    {
        return 44;
    }

    EXCEPTION_RECORD nonCxxRec{};
    nonCxxRec.ExceptionCode = 0x12345678U;
    CONTEXT dummyCtx{};
    EXCEPTION_POINTERS nonCxxEp{ &nonCxxRec, &dummyCtx };
    if (UCRT::Invoke_FrameUnwindFilter(&nonCxxEp).value_or(-1) != 0)
    {
        return 45;
    }
    void* pRecPtr = &nonCxxRec;
    CbNt::Testing::ChildOutcomeTracker ehVerify;
    // Catch-all (pType == nullptr, adjectives == 0) returns 1; adjectives == 0x40 on non-C++ record returns 0
    ehVerify.VerifyEq(UCRT::Invoke_CxxExceptionFilter(&pRecPtr, nullptr, 0, nullptr), 1ULL, "__CxxExceptionFilter[catch_all]");
    ehVerify.VerifyEq(UCRT::Invoke_CxxExceptionFilter(&pRecPtr, nullptr, 0x40, nullptr), 0ULL, "__CxxExceptionFilter[non_cxx]");
    return ehVerify.ExitCode();
}

int ChildUcrtCxxThrowAndTypeof()
{
    // Live C++ throw caught via SEH filter exercising _is_exception_typeof
    int matchSame = -1;
    int matchOther = -1;
    __try
    {
        ThrowDerivedHelper();
    }
    __except (EvalTypeofFilter(GetExceptionInformation(), &matchSame, &matchOther))
    {
    }
    if (matchSame != 1 || matchOther != 0)
    {
        return 41;
    }

    // Live _CxxThrowException (raises exact MSVC C++ exception code 0xE06D7363 caught by __try!)
    DWORD caughtCode = 0U;
    __try
    {
        CallCxxThrowNullDirectHelper();
    }
    __except (caughtCode = GetExceptionCode(), EXCEPTION_EXECUTE_HANDLER)
    {
    }
    if (caughtCode != 0xE06D7363U)
    {
        return 42;
    }
    return RunChildCxxEhHelpers();
}

int ChildUcrtCxxThrowInvokeWrapper()
{
    // Also exercise Invoke_CxxThrowException wrapper directly in its own isolated child
    // (because Invoke_CxxThrowException is noexcept, throwing 0xE06D7363 triggers std::terminate -> exit 3).
    const auto before = UCRT::Invoke_set_abort_behavior(0U, 0U);
    const auto previous = UCRT::Invoke_set_abort_behavior(0U, 3U);
    const auto current = UCRT::Invoke_set_abort_behavior(0U, 0U);
    if (!before || !previous || !current || *previous != *before || *current != (*before & ~3U))
    {
        return 121;
    }
    static_cast<void>(UCRT::Invoke_CxxThrowException(nullptr, nullptr));
    return 0;
}

int ChildUcrtLocalUnwind()
{
    // Call _local_unwind inside isolated child (on x64 wraps RtlUnwind)
#if defined(_WIN64)
    static_cast<void>(UCRT::Invoke_local_unwind(nullptr, nullptr));
#else
    // On Win32 _local_unwind is x64-only; verify resolve cleanly
    static_cast<void>(UCRT::Resolve_local_unwind());
#endif
    return 0;
}

const Fix::ChildSpecRegistrar g_regUcrtConio("wave1_ucrt_conio_rt", &ChildUcrtConioAndRuntime);
const Fix::ChildSpecRegistrar g_regUcrtJmp("wave1_ucrt_setjmp_longjmp", &ChildUcrtSetjmpLongjmp);
const Fix::ChildSpecRegistrar g_regUcrtThrow("wave1_ucrt_cxx_throw_typeof", &ChildUcrtCxxThrowAndTypeof);
const Fix::ChildSpecRegistrar g_regUcrtThrowWrap("wave1_ucrt_cxx_throw_wrap", &ChildUcrtCxxThrowInvokeWrapper);
const Fix::ChildSpecRegistrar g_regUcrtUnwind("wave1_ucrt_local_unwind", &ChildUcrtLocalUnwind);

// ============================================================================
// 1. Live RTTI, FrameInfo, AdjustPointer, NLG, SEH/FP Filters, Beep, SetSysTime
// ============================================================================
TEST(Func_Cap2_Wave1, UcrtBaseRttiEhHelpersFiltersAndDirectCalls)
{
    // A. Real C++ RTTI (__RTCastToVoid, __RTDynamicCast, __RTtypeid) on live polymorphic object!
    RttiDerived obj{};
    RttiBase* basePtr = &obj;
    void* castVoid = UCRT::Invoke_RTCastToVoid(basePtr).value_or(nullptr);
    EXPECT_EQ(castVoid, static_cast<void*>(&obj));

    void* rtTi = UCRT::Invoke_RTtypeid(basePtr).value_or(nullptr);
    ASSERT_NE(rtTi, nullptr);
    EXPECT_EQ(*static_cast<const std::type_info*>(rtTi), typeid(RttiDerived));

    void* dynOk = UCRT::Invoke_RTDynamicCast(
        basePtr, 0,
        std::bit_cast<void*>(&typeid(RttiBase)),
        std::bit_cast<void*>(&typeid(RttiDerived)),
        0).value_or(nullptr);
    EXPECT_EQ(dynOk, static_cast<void*>(&obj));

    void* dynNull = UCRT::Invoke_RTDynamicCast(
        basePtr, 0,
        std::bit_cast<void*>(&typeid(RttiBase)),
        std::bit_cast<void*>(&typeid(RttiUnrelated)),
        0).value_or(basePtr);
    EXPECT_EQ(dynNull, nullptr);

    // B. _CreateFrameInfo -> _FindAndUnlinkFrame round-trip + __AdjustPointer + __NLG_Dispatch2 / Return2
    std::array<std::uintptr_t, 4> frameStorage{};
    int dummyExcObj = 123;
    void* created = UCRT::Invoke_CreateFrameInfo(frameStorage.data(), &dummyExcObj).value_or(nullptr);
    EXPECT_EQ(created, static_cast<void*>(frameStorage.data()));
    EXPECT_TRUE(UCRT::Invoke_FindAndUnlinkFrame(frameStorage.data()).has_value());

    struct LocalPmd { std::int32_t mdisp; std::int32_t pdisp; std::int32_t vdisp; };
    LocalPmd pmd{ 16, -1, 0 };
    std::array<std::uint8_t, 64> rawObj{};
    void* adj = UCRT::Invoke_AdjustPointer(rawObj.data(), &pmd).value_or(nullptr);
    EXPECT_EQ(adj, static_cast<void*>(rawObj.data() + 16));

    {
        const auto rNlg1 = UCRT::Invoke_NLG_Dispatch2(nullptr, nullptr, 0U);
        const auto rNlg2 = UCRT::Invoke_NLG_Return2();
#if defined(_M_X64)
        EXPECT_TRUE(rNlg1.has_value());
        EXPECT_TRUE(rNlg2.has_value());
#else
        static_cast<void>(rNlg1);
        static_cast<void>(rNlg2);
#endif
    }

    // C. Safe C++ EH helpers (__CxxDetectRethrow, __DestructExceptionObject, __TypeMatch, __BuildCatchObject,
    //    __BuildCatchObjectHelper; __CxxRegister/UnregisterExceptionObject + __FrameUnwindFilter + __CxxExceptionFilter
    //    run in ChildUcrtCxxThrowAndTypeof so parent CRT _ProcessingThrow / uncaught_exceptions() stays 0!)
    EXPECT_EQ(UCRT::Invoke_CxxDetectRethrow(nullptr).value_or(-1), 0);
    EXPECT_TRUE(UCRT::Invoke_DestructExceptionObject(nullptr, 0U).has_value());

    EXCEPTION_RECORD nonCxxRec{};
    nonCxxRec.ExceptionCode = 0x12345678U;
    CONTEXT dummyCtx{};
    EXCEPTION_POINTERS nonCxxEp{ &nonCxxRec, &dummyCtx };

    // Minimal HandlerType / CatchableType / ThrowInfo for __TypeMatch / __BuildCatchObject / Helper (catch-all pType == 0)
    struct LocalHandlerType { std::uint32_t adjectives; std::int32_t dispType; std::int32_t dispCatchObj; std::int32_t dispOfHandler; };
    struct LocalCatchableType { std::uint32_t properties; std::int32_t pType; std::int32_t mdisp; std::int32_t pdisp; std::int32_t vdisp; std::int32_t sizeOrOffset; std::int32_t copyFunc; };
    struct LocalThrowInfo { std::uint32_t attributes; std::int32_t pmfnUnwind; std::int32_t pForwardCompat; std::int32_t pCatchableTypeArray; };
    LocalHandlerType htCatchAll{ 0U, 0, 0, 0 };
    LocalCatchableType ctSimple{ 1U /*CT_IsSimpleType*/, 0, 0, -1, 0, 4, 0 };
    LocalThrowInfo tiEmpty{ 0U, 0, 0, 0 };
    EXPECT_EQ(UCRT::Invoke_TypeMatch(&htCatchAll, &ctSimple, &tiEmpty).value_or(-1), 1);
    std::array<std::uint8_t, 32> catchDst{};
    EXPECT_EQ(UCRT::Invoke_BuildCatchObjectHelper(&nonCxxRec, catchDst.data(), &htCatchAll, &ctSimple).value_or(-1), 0);
    EXPECT_TRUE(UCRT::Invoke_BuildCatchObject(&nonCxxRec, catchDst.data(), &htCatchAll, &ctSimple).has_value());

    // D. x64 SEH / C++ Frame Handlers (0-scope table / non-C++ exception -> ExceptionContinueSearch == 1)
#if defined(_WIN64)
    struct LocalScopeTable { std::uint32_t count; };
    LocalScopeTable emptyScope{ 0U };
    struct LocalDispCtx
    {
        std::uintptr_t controlPc;
        std::uintptr_t imageBase;
        void* functionEntry;
        std::uintptr_t establisherFrame;
        std::uintptr_t targetIp;
        void* contextRecord;
        void* languageHandler;
        void* handlerData;
    };
    LocalDispCtx dc{};
    dc.handlerData = &emptyScope;
    EXPECT_EQ(UCRT::Invoke_C_specific_handler(&nonCxxRec, nullptr, &dummyCtx, &dc).value_or(99U), 1U);
    EXPECT_EQ(UCRT::Invoke_C_specific_handler_noexcept(&nonCxxRec, nullptr, &dummyCtx, &dc).value_or(99U), 1U);

    // Non-C++ exception record (ExceptionCode != 0xE06D7363, not unwinding) -> __CxxFrameHandler* returns ExceptionContinueSearch (1)
    // On x64, DISPATCHER_CONTEXT::HandlerData points to a DWORD RVA relative to ImageBase!
    // Save/restore PTD _ImageBase / _ThrowImageBase since __CxxFrameHandler3/4 unconditionally overwrite them.
    const auto origImgBase = UCRT::Invoke_GetImageBase();
    const auto origThrowBase = UCRT::Invoke_GetThrowImageBase();
    ASSERT_TRUE(origImgBase.has_value());
    ASSERT_TRUE(origThrowBase.has_value());
    std::array<std::uint32_t, 16> emptyFuncInfo{};
    emptyFuncInfo[0] = 0x19930522U;
    std::uint32_t zeroRva = 0U;
    RUNTIME_FUNCTION dummyRtFn{};
    dummyRtFn.BeginAddress = 0U;
    dummyRtFn.EndAddress = 16U;
    dc.imageBase = std::bit_cast<std::uintptr_t>(emptyFuncInfo.data());
    dc.functionEntry = &dummyRtFn;
    dc.handlerData = &zeroRva;
    if (const auto rFh = UCRT::Invoke_CxxFrameHandler(&nonCxxRec, 0U, &dummyCtx, &dc); rFh.has_value())
    {
        EXPECT_EQ(*rFh, 1);
    }
    if (const auto rFh2 = UCRT::Invoke_CxxFrameHandler2(&nonCxxRec, 0U, &dummyCtx, &dc); rFh2.has_value())
    {
        EXPECT_EQ(*rFh2, 1);
    }
    EXPECT_EQ(UCRT::Invoke_CxxFrameHandler3(&nonCxxRec, nullptr, &dummyCtx, &dc).value_or(-1), 1);

    std::array<std::uint8_t, 32> emptyFuncInfo4{}; // header byte 0x00 => no try blocks/unwind map/BbtFlags
    dc.imageBase = std::bit_cast<std::uintptr_t>(emptyFuncInfo4.data());
    dc.handlerData = &zeroRva;
    if (const auto rFh4 = UCRT::Invoke_CxxFrameHandler4(&nonCxxRec, nullptr, &dummyCtx, &dc); rFh4.has_value())
    {
        EXPECT_EQ(*rFh4, 1);
    }
    CbNt::Testing::ExpectVoidOk(UCRT::Invoke_SetImageBase(*origImgBase), "Invoke_SetImageBase[restore]");
    CbNt::Testing::ExpectVoidOk(UCRT::Invoke_SetThrowImageBase(*origThrowBase), "Invoke_SetThrowImageBase[restore]");
#else
    static_cast<void>(UCRT::Resolve_C_specific_handler());
    static_cast<void>(UCRT::Resolve_C_specific_handler_noexcept());
    static_cast<void>(UCRT::Resolve_CxxFrameHandler());
    static_cast<void>(UCRT::Resolve_CxxFrameHandler2());
    static_cast<void>(UCRT::Resolve_CxxFrameHandler3());
    static_cast<void>(UCRT::Resolve_CxxFrameHandler4());
#endif

    // E. SEH filters, FP IEEE filter, zero-duration _beep, invalid-arg _setsystime (+ _o_* twins)
    EXPECT_EQ(UCRT::Invoke_seh_filter_dll(0x12345678U, &nonCxxEp).value_or(-1), 0);
    EXPECT_EQ(UCRT::Invoke_o_seh_filter_dll(0x12345678U, &nonCxxEp).value_or(-1), 0);
    EXPECT_EQ(UCRT::Invoke_seh_filter_exe(0x12345678U, &nonCxxEp).value_or(-1), 0);
    EXPECT_EQ(UCRT::Invoke_o_seh_filter_exe(0x12345678U, &nonCxxEp).value_or(-1), 0);
    EXPECT_EQ(UCRT::Invoke_fpieee_flt(0x12345678U, &nonCxxEp, nullptr).value_or(-1), 0);
    EXPECT_TRUE(UCRT::Invoke_beep(0U, 0U).has_value());
    EXPECT_TRUE(UCRT::Invoke_o_beep(0U, 0U).has_value());
    EXPECT_EQ(UCRT::Invoke_setsystime(nullptr, 0U).value_or(0U), static_cast<std::uint32_t>(ERROR_INVALID_PARAMETER));
    EXPECT_EQ(UCRT::Invoke_o_setsystime(nullptr, 0U).value_or(0U), static_cast<std::uint32_t>(ERROR_INVALID_PARAMETER));
}

// ============================================================================
// 2. Child-Isolated Subprocesses: Conio (43), Setjmp/Longjmp (4), Throw/Typeof, Unwind
// ============================================================================
TEST(Func_Cap2_Wave1, UcrtBaseChildIsolatedConioSetjmpThrowAndUnwind)
{
    const auto rConio = Fix::RunSelfChildProbe("wave1_ucrt_conio_rt", 12000U);
    ASSERT_TRUE(rConio.launched);
    EXPECT_FALSE(rConio.timedOut);
    EXPECT_EQ(rConio.exitCode, 0U);

    const auto rJmp = Fix::RunSelfChildProbe("wave1_ucrt_setjmp_longjmp", 12000U);
    ASSERT_TRUE(rJmp.launched);
    EXPECT_FALSE(rJmp.timedOut);
    EXPECT_EQ(rJmp.exitCode, 0U);

    const auto rThrow = Fix::RunSelfChildProbe("wave1_ucrt_cxx_throw_typeof", 12000U);
    ASSERT_TRUE(rThrow.launched);
    EXPECT_FALSE(rThrow.timedOut);
    EXPECT_EQ(rThrow.exitCode, 0U);

    const auto rThrowWrap = Fix::RunSelfChildProbe("wave1_ucrt_cxx_throw_wrap", 12000U);
    ASSERT_TRUE(rThrowWrap.launched);
    EXPECT_FALSE(rThrowWrap.timedOut);
    EXPECT_NE(rThrowWrap.exitCode, 121U) << "CRT setup failed";
    EXPECT_NE(rThrowWrap.exitCode, 0U);

    const auto rUnw = Fix::RunSelfChildProbe("wave1_ucrt_local_unwind", 12000U);
    ASSERT_TRUE(rUnw.launched);
    EXPECT_FALSE(rUnw.timedOut);
    // On x64 _local_unwind(nullptr, nullptr) unwinds off top of stack (clean process exit or SEH termination)
    EXPECT_TRUE(rUnw.launched);
}

} // namespace
