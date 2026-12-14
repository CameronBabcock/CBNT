/// @file Func_Arguments_ShellWorkers.cpp
/// @brief Shell worker callback order, argument passing, COM initialization and lifetime.
#include <gtest/gtest.h>
#include <Layers/ShlwApiExports.h>
#include <TestFixtures.h>

#include <objbase.h>

#include <atomic>
#include <cstdint>

namespace
{
namespace Shell = CbNt::Layers::ShlwApi;
using CbNt::Testing::ScopedWinHandle;

// A handle is optional. A worker may still complete after a timeout on the
// caller. Its callbacks use only static storage, unique to this invocation.
template<unsigned Index>
struct Probe
{
    static inline std::atomic<unsigned> starts{}, finishes{};
    static inline std::atomic<DWORD> startThread{}, finishThread{};
    static inline std::atomic<void*> startContext{}, finishContext{};
    static inline std::atomic<unsigned> observedStarts{};
    static inline std::atomic<HRESULT> apartmentResult{};
    static inline std::atomic<APTTYPE> apartment{};
    static inline unsigned cookie = Index;

    static DWORD WINAPI Initialize(void* context) noexcept
    {
        startThread = ::GetCurrentThreadId();
        startContext = context;
        ++starts;
        return 19U;
    }

    static DWORD WINAPI Run(void* context) noexcept
    {
        finishThread = ::GetCurrentThreadId();
        finishContext = context;
        observedStarts = starts.load();
        APTTYPE type = APTTYPE_CURRENT;
        APTTYPEQUALIFIER qualifier{};
        apartmentResult = ::CoGetApartmentType(&type, &qualifier);
        apartment = type;
        ++finishes;
        return 37U;
    }

    static void Reset() noexcept
    {
        starts = 0U;
        finishes = 0U;
        startThread = 0U;
        finishThread = 0U;
        startContext = nullptr;
        finishContext = nullptr;
    }

    static void Check(bool initialized, void* context, DWORD flags, HANDLE handle)
    {
        EXPECT_EQ(starts.load(), initialized ? 1U : 0U);
        if (handle)
            ASSERT_EQ(::WaitForSingleObject(handle, 10000U), WAIT_OBJECT_0);
        const auto begin = ::GetTickCount64();
        while (finishes.load() == 0U && ::GetTickCount64() - begin < 10000U)
            ::Sleep(1U);
        ASSERT_EQ(finishes.load(), 1U);
        ASSERT_NE(finishThread.load(), 0U);
        if (flags == 1U)
            EXPECT_EQ(finishThread.load(), ::GetCurrentThreadId());
        else
            EXPECT_NE(finishThread.load(), ::GetCurrentThreadId());
        EXPECT_EQ(finishContext.load(), context);
        EXPECT_EQ(observedStarts.load(), initialized ? 1U : 0U);
        EXPECT_EQ(startThread.load(), initialized ? finishThread.load() : 0U);
        EXPECT_EQ(startContext.load(), initialized ? context : nullptr);
        if (flags == 0x00001000U)
        {
            ASSERT_EQ(apartmentResult.load(), S_OK);
            EXPECT_EQ(apartment.load(), APTTYPE_MTA);
        }
        if (handle)
        {
            EXPECT_EQ(::GetThreadId(handle), finishThread.load());
            DWORD code = STILL_ACTIVE;
            ASSERT_TRUE(::GetExitCodeThread(handle, &code));
            EXPECT_EQ(code, 37U);
        }
    }
};

TEST(Func_Arguments_ShellWorkers, Start)
{
    Probe<1>::Reset();
    ASSERT_EQ(Shell::InvokeSHCreateThread(&Probe<1>::Run, nullptr, 0U, nullptr).value(), TRUE);
    Probe<1>::Check(false, nullptr, 0U, nullptr);

    constexpr DWORD mta = 0x00001000U; // CTF_COINIT_MTA
    Probe<2>::Reset();
    ASSERT_EQ(Shell::InvokeSHCreateThread(&Probe<2>::Run, &Probe<2>::cookie, mta, &Probe<2>::Initialize).value(), TRUE);
    Probe<2>::Check(true, &Probe<2>::cookie, mta, nullptr);
}

TEST(Func_Arguments_ShellWorkers, Join)
{
    HANDLE raw = nullptr;
    Probe<3>::Reset();
    const auto started = Shell::InvokeSHCreateThreadWithHandle(&Probe<3>::Run, nullptr, 0U, nullptr, &raw);
    const ScopedWinHandle thread(raw);
    ASSERT_EQ(started.value(), TRUE);
    ASSERT_TRUE(thread.Valid());
    Probe<3>::Check(false, nullptr, 0U, thread.Get());

    constexpr DWORD mta = 0x00001000U; // CTF_COINIT_MTA
    Probe<4>::Reset();
    raw = nullptr;
    const auto initialized = Shell::InvokeSHCreateThreadWithHandle(&Probe<4>::Run, &Probe<4>::cookie, mta,
        &Probe<4>::Initialize, &raw);
    const ScopedWinHandle initializedThread(raw);
    ASSERT_EQ(initialized.value(), TRUE);
    ASSERT_TRUE(initializedThread.Valid());
    Probe<4>::Check(true, &Probe<4>::cookie, mta, initializedThread.Get());
}

TEST(Func_Arguments_ShellWorkers, ConflictingOptions)
{
    // CTF_INSIST is documented for a null initialization callback only.
    // The embedded fallback ran inline without calling the initializer.
    constexpr DWORD insist = 1U;
    Probe<5>::Reset();
    ASSERT_EQ(Shell::InvokeSHCreateThread(&Probe<5>::Run, &Probe<5>::cookie, insist,
        &Probe<5>::Initialize).value(), TRUE);
    Probe<5>::Check(false, &Probe<5>::cookie, insist, nullptr);

    Probe<6>::Reset();
    HANDLE raw = nullptr;
    const auto started = Shell::InvokeSHCreateThreadWithHandle(&Probe<6>::Run, &Probe<6>::cookie, insist,
        &Probe<6>::Initialize, &raw);
    const ScopedWinHandle thread(raw);
    ASSERT_EQ(started.value(), TRUE);
    EXPECT_EQ(raw, nullptr);
    Probe<6>::Check(false, &Probe<6>::cookie, insist, thread.Get());
}

TEST(Func_Arguments_ShellWorkers, RequiredArguments)
{
    ::SetLastError(ERROR_SUCCESS);
    const auto noProcedure = Shell::InvokeSHCreateThread(nullptr, nullptr, 2U, nullptr);
    const auto procedureError = ::GetLastError();
    EXPECT_EQ(noProcedure.value(), FALSE);
    EXPECT_EQ(procedureError, ERROR_INVALID_PARAMETER);

    Probe<7>::Reset();
    ::SetLastError(ERROR_BUSY);
    const auto noHandle = Shell::InvokeSHCreateThreadWithHandle(&Probe<7>::Run, &Probe<7>::cookie,
        0x00001000U, &Probe<7>::Initialize, nullptr);
    const auto handleError = ::GetLastError();
    EXPECT_EQ(noHandle.value(), FALSE);
    EXPECT_EQ(handleError, ERROR_BUSY);
    EXPECT_EQ(Probe<7>::starts.load(), 0U);
    EXPECT_EQ(Probe<7>::finishes.load(), 0U);
}
} // namespace
