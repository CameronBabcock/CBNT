/// @file FuncBatch2_KernelBase32_ProcSyncNlsAndChild.cpp
/// @brief End-to-end functional Google Tests for kernelbase.dll + kernel32.dll (Part 2 of 2):
///        synchronization primitives (Event, Mutex, Semaphore, WaitableTimer, SRWLock, CS, CV, InitOnce, TLS/FLS),
///        threads, jobs, IOCP, threadpool, process/handle queries, NLS/locale/time/system/module/atom/INI,
///        volatile registry & SID/ACL/SD/Token security, and child-isolated process state/env/CWD/error-mode/DLL-dir/exit.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/Kernel32Exports.h>
#include <Layers/KernelBaseExports.h>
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
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace KB = CbNt::Layers::KernelBase;
namespace K32 = CbNt::Layers::Kernel32;
using namespace CbNt::Testing;

std::atomic<int> g_kbThreadRan{ 0 };
DWORD WINAPI KbWorkerThreadProc(LPVOID param) noexcept
{
    const auto v = static_cast<int>(std::bit_cast<std::uintptr_t>(param));
    g_kbThreadRan.fetch_add(v);
    return static_cast<DWORD>(v + 100);
}

std::atomic<int> g_tpWorkRan{ 0 };
VOID CALLBACK KbTpWorkCb(PTP_CALLBACK_INSTANCE, PVOID ctx, PTP_WORK) noexcept
{
    auto* counter = static_cast<std::atomic<int>*>(ctx);
    if (counter != nullptr)
    {
        counter->fetch_add(1);
    }
}

VOID CALLBACK KbTpTimerCb(PTP_CALLBACK_INSTANCE, PVOID ctx, PTP_TIMER) noexcept
{
    auto* counter = static_cast<std::atomic<int>*>(ctx);
    if (counter != nullptr)
    {
        counter->fetch_add(10);
    }
}

VOID CALLBACK KbTpWaitCb(PTP_CALLBACK_INSTANCE, PVOID ctx, PTP_WAIT, TP_WAIT_RESULT) noexcept
{
    auto* counter = static_cast<std::atomic<int>*>(ctx);
    if (counter != nullptr)
    {
        counter->fetch_add(100);
    }
}

VOID CALLBACK KbTpSimpleCb(PTP_CALLBACK_INSTANCE, PVOID ctx) noexcept
{
    auto* counter = static_cast<std::atomic<int>*>(ctx);
    if (counter != nullptr)
    {
        counter->fetch_add(1000);
    }
}

BOOL CALLBACK KbInitOnceCb(PINIT_ONCE, PVOID param, PVOID* outCtx) noexcept
{
    if (outCtx != nullptr)
    {
        *outCtx = param;
    }
    return TRUE;
}

// Child-isolated workers for process-global state mutations & ExitProcess
int ChildK32GlobalState()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    ScopedTempDir tmp(L"cbnt_k32c");
    if (!tmp.Valid()) return 10;

    // Environment variables (KB + K32)
    if (KB::InvokeSetEnvironmentVariableW(L"CBNT_K32_ENV", L"ValKb").value() == 0) return 11;
    wchar_t eb[128]{};
    if (K32::InvokeGetEnvironmentVariableW(L"CBNT_K32_ENV", eb, 128U).value() != 5U || std::wcscmp(eb, L"ValKb") != 0) return 12;
    if (K32::InvokeSetEnvironmentVariableW(L"CBNT_K32_ENV", L"ValK32").value() == 0) return 13;
    if (KB::InvokeGetEnvironmentVariableW(L"CBNT_K32_ENV", eb, 128U).value() != 6U || std::wcscmp(eb, L"ValK32") != 0) return 14;
    if (KB::InvokeExpandEnvironmentStringsW(L"%CBNT_K32_ENV%", eb, 128U).value() == 0U || std::wcscmp(eb, L"ValK32") != 0) return 15;
    if (K32::InvokeExpandEnvironmentStringsW(L"%CBNT_K32_ENV%", eb, 128U).value() == 0U) return 16;
    wchar_t* envBlk = KB::InvokeGetEnvironmentStringsW().value();
    if (envBlk == nullptr) return 17;
    if (KB::InvokeFreeEnvironmentStringsW(envBlk).value() == 0) return 18;
    envBlk = K32::InvokeGetEnvironmentStringsW().value();
    if (envBlk == nullptr) return 19;
    if (K32::InvokeFreeEnvironmentStringsW(envBlk).value() == 0) return 20;

    // Current directory (KB + K32)
    wchar_t origCwd[MAX_PATH]{};
    if (KB::InvokeGetCurrentDirectoryW(MAX_PATH, origCwd).value() == 0U) return 21;
    if (KB::InvokeSetCurrentDirectoryW(tmp.Path().c_str()).value() == 0) return 22;
    wchar_t curCwd[MAX_PATH]{};
    if (K32::InvokeGetCurrentDirectoryW(MAX_PATH, curCwd).value() == 0U) return 23;
    if (K32::InvokeSetCurrentDirectoryW(origCwd).value() == 0) return 24;

    // Error mode, thread error mode, DLL directory, File APIs ANSI/OEM, LastError (KB + K32)
    const std::uint32_t prevEm = KB::InvokeSetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX).value();
    { const auto em = K32::InvokeGetErrorMode(); childVerify.VerifyCond(em.has_value() && (*em & ~0x8007U) == 0U, "K32::InvokeGetErrorMode"); }
    { const auto em = KB::InvokeGetErrorMode(); childVerify.VerifyCond(em.has_value() && (*em & ~0x8007U) == 0U, "KB::InvokeGetErrorMode"); }
    std::uint32_t oldTem = 0U;
    if (KB::InvokeSetThreadErrorMode(SEM_FAILCRITICALERRORS, &oldTem).value() == 0) return 25;
    if (K32::InvokeSetThreadErrorMode(oldTem, &oldTem).value() == 0) return 26;
    childVerify.VerifyWin32Err(K32::InvokeSetErrorMode(prevEm), "InvokeSetErrorMode");

    if (K32::InvokeSetDllDirectoryW(tmp.Path().c_str()).value() == 0) return 27;
    wchar_t ddBuf[MAX_PATH]{};
    if (K32::InvokeGetDllDirectoryW(MAX_PATH, ddBuf).value() == 0U) return 28;
    if (K32::InvokeSetDllDirectoryW(nullptr).value() == 0) return 29;
    void* cookie = KB::InvokeAddDllDirectory(tmp.Path().c_str()).value();
    if (cookie == nullptr) return 30;
    if (KB::InvokeRemoveDllDirectory(cookie).value() == 0) return 31;

    childVerify.VerifyVoid(KB::InvokeSetFileApisToOEM(), "SetFileApisToOEM");
    childVerify.VerifyBoolFalse(K32::InvokeAreFileApisANSI(), "AreFileApisANSI[k32_oem]");
    childVerify.VerifyBoolFalse(KB::InvokeAreFileApisANSI(), "AreFileApisANSI[kb_oem]");
    childVerify.VerifyVoid(K32::InvokeSetFileApisToANSI(), "SetFileApisToANSI");
    childVerify.VerifyBoolTrue(K32::InvokeAreFileApisANSI(), "AreFileApisANSI[k32_ansi]");
    childVerify.VerifyBoolTrue(KB::InvokeAreFileApisANSI(), "AreFileApisANSI[kb_ansi]");

    childVerify.VerifyVoid(KB::InvokeSetLastError(ERROR_INVALID_DATA), "SetLastError[custom_code]");
    childVerify.VerifyEq(K32::InvokeGetLastError(), static_cast<std::uint64_t>(ERROR_INVALID_DATA), "GetLastError[k32_custom_code]");
    ::SetLastError(ERROR_INVALID_DATA);
    childVerify.VerifyEq(KB::InvokeGetLastError(), static_cast<std::uint64_t>(ERROR_INVALID_DATA), "GetLastError[kb_custom_code]");
    childVerify.VerifyVoid(K32::InvokeSetLastError(0U), "SetLastError[cleared]");
    childVerify.VerifyEq(KB::InvokeGetLastError(), 0ULL, "GetLastError[kb_cleared]");
    ::SetLastError(0U);
    childVerify.VerifyEq(K32::InvokeGetLastError(), 0ULL, "GetLastError[k32_cleared]");

    return childVerify.ExitCode();
}

int ChildK32Exit51()
{
    const auto rExit = KB::InvokeExitProcess(51U);
    return rExit.has_value() ? 99 : 1;
}

int ChildK32Exit52()
{
    static_cast<void>(K32::InvokeExitProcess(52U));
    return 1;
}

const ChildSpecRegistrar kRegK32State("k32_global_state", &ChildK32GlobalState);
const ChildSpecRegistrar kRegK32Exit51("k32_exit_51", &ChildK32Exit51);
const ChildSpecRegistrar kRegK32Exit52("k32_exit_52", &ChildK32Exit52);

} // namespace

TEST(Func_KernelBase32_ProcSyncNlsAndChild, SyncPrimitivesThreadsJobsIocpAndThreadpoolTwins)
{
    ScopedHandleLeakGuard leakGuard;

    // 1. Events, Mutexes, Semaphores, WaitableTimers, WaitFor*, SignalObjectAndWait (KB + K32)
    {
        const std::wstring evName = L"Local\\CbNtEv_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        HANDLE ev = KB::InvokeCreateEventW(nullptr, TRUE, FALSE, evName.c_str()).value();
        ASSERT_NE(ev, nullptr);
        ScopedWinHandle gEv(ev);
        HANDLE evOpen = K32::InvokeOpenEventW(EVENT_ALL_ACCESS, FALSE, evName.c_str()).value();
        ASSERT_NE(evOpen, nullptr);
        ScopedWinHandle gEvOpen(evOpen);

        EXPECT_EQ(KB::InvokeWaitForSingleObject(ev, 0U).value(), WAIT_TIMEOUT);
        EXPECT_NE(KB::InvokeSetEvent(ev).value(), 0);
        EXPECT_EQ(K32::InvokeWaitForSingleObjectEx(evOpen, 0U, FALSE).value(), WAIT_OBJECT_0);
        EXPECT_NE(K32::InvokeResetEvent(ev).value(), 0);
        EXPECT_EQ(KB::InvokeWaitForSingleObject(ev, 0U).value(), WAIT_TIMEOUT);
        EXPECT_NE(KB::InvokePulseEvent(ev).value(), 0);

        HANDLE ev2 = K32::InvokeCreateEventExW(nullptr, nullptr, CREATE_EVENT_INITIAL_SET | CREATE_EVENT_MANUAL_RESET, EVENT_ALL_ACCESS).value();
        ASSERT_NE(ev2, nullptr);
        ScopedWinHandle gEv2(ev2);
        const HANDLE arr[2] = { ev, ev2 };
        EXPECT_EQ(KB::InvokeWaitForMultipleObjects(2U, arr, FALSE, 0U).value(), WAIT_OBJECT_0 + 1U);
        EXPECT_EQ(K32::InvokeWaitForMultipleObjectsEx(2U, arr, FALSE, 0U, FALSE).value(), WAIT_OBJECT_0 + 1U);
        EXPECT_EQ(KB::InvokeSignalObjectAndWait(ev, ev2, 0U, FALSE).value(), WAIT_OBJECT_0);
        EXPECT_EQ(K32::InvokeWaitForSingleObject(ev, 0U).value(), WAIT_OBJECT_0);

        HANDLE evA = KB::InvokeCreateEventA(nullptr, TRUE, TRUE, nullptr).value();
        ASSERT_NE(evA, nullptr);
        ::CloseHandle(evA);

        const std::wstring mxName = L"Local\\CbNtMx_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        HANDLE mx = KB::InvokeCreateMutexW(nullptr, TRUE, mxName.c_str()).value();
        ASSERT_NE(mx, nullptr);
        ScopedWinHandle gMx(mx);
        HANDLE mxOpen = K32::InvokeOpenMutexW(SYNCHRONIZE | MUTEX_MODIFY_STATE, FALSE, mxName.c_str()).value();
        ASSERT_NE(mxOpen, nullptr);
        ScopedWinHandle gMxOpen(mxOpen);
        EXPECT_NE(K32::InvokeReleaseMutex(mx).value(), 0);
        EXPECT_EQ(KB::InvokeWaitForSingleObject(mxOpen, 0U).value(), WAIT_OBJECT_0);
        EXPECT_NE(KB::InvokeReleaseMutex(mxOpen).value(), 0);
        HANDLE mxEx = K32::InvokeCreateMutexExW(nullptr, nullptr, 0U, MUTEX_ALL_ACCESS).value();
        ASSERT_NE(mxEx, nullptr);
        ::CloseHandle(mxEx);

        const std::wstring smName = L"Local\\CbNtSm_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        HANDLE sm = KB::InvokeCreateSemaphoreW(nullptr, 1, 3, smName.c_str()).value();
        ASSERT_NE(sm, nullptr);
        ScopedWinHandle gSm(sm);
        HANDLE smOpen = K32::InvokeOpenSemaphoreW(SEMAPHORE_ALL_ACCESS, FALSE, smName.c_str()).value();
        ASSERT_NE(smOpen, nullptr);
        ScopedWinHandle gSmOpen(smOpen);
        std::int32_t prevCnt = -1;
        EXPECT_NE(KB::InvokeReleaseSemaphore(sm, 1, &prevCnt).value(), 0);
        EXPECT_EQ(prevCnt, 1);
        EXPECT_EQ(K32::InvokeWaitForSingleObject(smOpen, 0U).value(), WAIT_OBJECT_0);
        EXPECT_NE(K32::InvokeReleaseSemaphore(smOpen, 1, &prevCnt).value(), 0);
        HANDLE smEx = K32::InvokeCreateSemaphoreExW(nullptr, 1, 2, nullptr, 0U, SEMAPHORE_ALL_ACCESS).value();
        ASSERT_NE(smEx, nullptr);
        ::CloseHandle(smEx);

        HANDLE tm = KB::InvokeCreateWaitableTimerW(nullptr, TRUE, nullptr).value();
        ASSERT_NE(tm, nullptr);
        ScopedWinHandle gTm(tm);
        LARGE_INTEGER due{};
        due.QuadPart = -10000LL; // 1 ms relative
        EXPECT_NE(KB::InvokeSetWaitableTimer(tm, &due, 0, nullptr, nullptr, FALSE).value(), 0);
        EXPECT_EQ(K32::InvokeWaitForSingleObject(tm, 2000U).value(), WAIT_OBJECT_0);
        EXPECT_NE(K32::InvokeCancelWaitableTimer(tm).value(), 0);
        HANDLE tmEx = K32::InvokeCreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_MANUAL_RESET, TIMER_ALL_ACCESS).value();
        ASSERT_NE(tmEx, nullptr);
        ::CloseHandle(tmEx);

        static_cast<void>(KB::InvokeSleep(1U));
        CbNt::Testing::ExpectValEq(K32::InvokeSleepEx(1U, TRUE), 0ULL, "InvokeSleepEx");
    }

    // 2. SRWLock, CriticalSection, ConditionVariable, InitOnce, TLS & FLS (KB + K32)
    {
        SRWLOCK srw{};
        static_cast<void>(KB::InvokeInitializeSRWLock(&srw));
        CbNt::Testing::ExpectVoidOk(KB::InvokeAcquireSRWLockExclusive(&srw), "AcquireSRWLockExclusive[1]");
        EXPECT_EQ(K32::InvokeTryAcquireSRWLockShared(&srw).value(), 0);
        CbNt::Testing::ExpectVoidOk(K32::InvokeReleaseSRWLockExclusive(&srw), "ReleaseSRWLockExclusive[k32]");
        EXPECT_NE(KB::InvokeTryAcquireSRWLockExclusive(&srw).value(), 0);
        CbNt::Testing::ExpectVoidOk(KB::InvokeReleaseSRWLockExclusive(&srw), "ReleaseSRWLockExclusive[1]");
        static_cast<void>(K32::InvokeAcquireSRWLockShared(&srw));
        static_cast<void>(KB::InvokeReleaseSRWLockShared(&srw));

        CRITICAL_SECTION cs{};
        CbNt::Testing::ExpectVoidOk(KB::InvokeInitializeCriticalSection(&cs), "InvokeInitializeCriticalSection");
        EXPECT_NE(KB::InvokeTryEnterCriticalSection(&cs).value(), 0);
        CbNt::Testing::ExpectVoidOk(K32::InvokeLeaveCriticalSection(&cs), "InvokeLeaveCriticalSection");
        CbNt::Testing::ExpectWin32Err(K32::InvokeSetCriticalSectionSpinCount(&cs, 400U), "InvokeSetCriticalSectionSpinCount");
        CbNt::Testing::ExpectVoidOk(K32::InvokeEnterCriticalSection(&cs), "InvokeEnterCriticalSection");
        CONDITION_VARIABLE cv{};
        static_cast<void>(KB::InvokeInitializeConditionVariable(&cv));
        static_cast<void>(KB::InvokeWakeConditionVariable(&cv));
        CbNt::Testing::ExpectVoidOk(K32::InvokeWakeAllConditionVariable(&cv), "WakeAllConditionVariable");
        EXPECT_EQ(KB::InvokeSleepConditionVariableCS(&cv, &cs, 0U).value(), 0);
        CbNt::Testing::ExpectVoidOk(KB::InvokeLeaveCriticalSection(&cs), "InvokeLeaveCriticalSection");
        CbNt::Testing::ExpectVoidOk(KB::InvokeDeleteCriticalSection(&cs), "InvokeDeleteCriticalSection");

        CRITICAL_SECTION cs2{};
        EXPECT_NE(K32::InvokeInitializeCriticalSectionAndSpinCount(&cs2, 200U).value(), 0);
        CbNt::Testing::ExpectVoidOk(K32::InvokeDeleteCriticalSection(&cs2), "InvokeDeleteCriticalSection");
        CRITICAL_SECTION cs3{};
        EXPECT_NE(KB::InvokeInitializeCriticalSectionEx(&cs3, 100U, 0U).value(), 0);
        CbNt::Testing::ExpectVoidOk(KB::InvokeDeleteCriticalSection(&cs3), "InvokeDeleteCriticalSection");

        CbNt::Testing::ExpectVoidOk(KB::InvokeAcquireSRWLockExclusive(&srw), "AcquireSRWLockExclusive[2]");
        EXPECT_EQ(K32::InvokeSleepConditionVariableSRW(&cv, &srw, 0U, 0U).value(), 0);
        CbNt::Testing::ExpectVoidOk(KB::InvokeReleaseSRWLockExclusive(&srw), "ReleaseSRWLockExclusive[2]");

        INIT_ONCE io{};
        static_cast<void>(KB::InvokeInitOnceInitialize(&io));
        void* outCtx = nullptr;
        void* marker = std::bit_cast<void*>(static_cast<std::uintptr_t>(0x0FADE004U));
        EXPECT_NE(KB::InvokeInitOnceExecuteOnce(&io, std::bit_cast<void*>(&KbInitOnceCb), marker, &outCtx).value(), 0);
        EXPECT_EQ(outCtx, marker);
        INIT_ONCE io2{};
        static_cast<void>(K32::InvokeInitOnceInitialize(&io2));
        std::int32_t pending = 0;
        EXPECT_NE(KB::InvokeInitOnceBeginInitialize(&io2, 0U, &pending, &outCtx).value(), 0);
        EXPECT_NE(pending, 0);
        EXPECT_NE(K32::InvokeInitOnceComplete(&io2, 0U, marker).value(), 0);

        const std::uint32_t tlsIdx = KB::InvokeTlsAlloc().value();
        ASSERT_NE(tlsIdx, TLS_OUT_OF_INDEXES);
        EXPECT_NE(KB::InvokeTlsSetValue(tlsIdx, marker).value(), 0);
        EXPECT_EQ(K32::InvokeTlsGetValue(tlsIdx).value(), marker);
        EXPECT_NE(K32::InvokeTlsFree(tlsIdx).value(), 0);

        const std::uint32_t flsIdx = KB::InvokeFlsAlloc(nullptr).value();
        ASSERT_NE(flsIdx, FLS_OUT_OF_INDEXES);
        EXPECT_NE(KB::InvokeFlsSetValue(flsIdx, marker).value(), 0);
        EXPECT_EQ(K32::InvokeFlsGetValue(flsIdx).value(), marker);
        EXPECT_NE(K32::InvokeFlsFree(flsIdx).value(), 0);
    }

    // 3. Threads, Process, Handle, Job, IOCP & Threadpool (KB + K32)
    {
        g_kbThreadRan.store(0);
        std::uint32_t tid = 0U;
        HANDLE ht = KB::InvokeCreateThread(
            nullptr, 0U, std::bit_cast<void*>(&KbWorkerThreadProc),
            std::bit_cast<void*>(static_cast<std::uintptr_t>(7U)), CREATE_SUSPENDED, &tid).value();
        ASSERT_NE(ht, nullptr);
        ScopedWinHandle gHt(ht);
        EXPECT_EQ(KB::InvokeGetThreadId(ht).value(), tid);
        EXPECT_EQ(K32::InvokeGetThreadId(ht).value(), tid);
        EXPECT_NE(KB::InvokeSetThreadPriority(ht, THREAD_PRIORITY_NORMAL).value(), 0);
        EXPECT_EQ(K32::InvokeGetThreadPriority(ht).value(), THREAD_PRIORITY_NORMAL);
        EXPECT_TRUE(SUCCEEDED(KB::InvokeSetThreadDescription(ht, L"CbNtWorker").value()));
        wchar_t* tdesc = nullptr;
        if (SUCCEEDED(KB::InvokeGetThreadDescription(ht, &tdesc).value()) && tdesc != nullptr)
        {
            EXPECT_STREQ(tdesc, L"CbNtWorker");
            ::LocalFree(tdesc);
        }
        EXPECT_EQ(K32::InvokeResumeThread(ht).value(), 1U);
        EXPECT_EQ(KB::InvokeWaitForSingleObject(ht, 5000U).value(), WAIT_OBJECT_0);
        std::uint32_t ec = 0U;
        EXPECT_NE(KB::InvokeGetExitCodeThread(ht, &ec).value(), 0);
        EXPECT_EQ(ec, 107U);
        EXPECT_EQ(g_kbThreadRan.load(), 7);
        FILETIME tc{}, te{}, tk{}, tu{};
        EXPECT_NE(K32::InvokeGetThreadTimes(ht, &tc, &te, &tk, &tu).value(), 0);
        std::int32_t ioPend = 0;
        EXPECT_NE(KB::InvokeGetThreadIOPendingFlag(ht, &ioPend).value(), 0);
        std::uintptr_t lo = 0U, hi = 0U;
        static_cast<void>(KB::InvokeGetCurrentThreadStackLimits(&lo, &hi));
        EXPECT_LT(lo, hi);

        // Process & Handle queries + DuplicateHandle + CompareObjectHandles
        HANDLE curP = KB::InvokeGetCurrentProcess().value();
        EXPECT_EQ(KB::InvokeGetProcessId(curP).value(), KB::InvokeGetCurrentProcessId().value());
        EXPECT_EQ(K32::InvokeGetProcessId(curP).value(), K32::InvokeGetCurrentProcessId().value());
        EXPECT_NE(KB::InvokeGetProcessTimes(curP, &tc, &te, &tk, &tu).value(), 0);
        std::uint32_t hcnt = 0U;
        EXPECT_NE(KB::InvokeGetProcessHandleCount(curP, &hcnt).value(), 0);
        EXPECT_GT(hcnt, 0U);
        EXPECT_NE(K32::InvokeGetProcessVersion(0U).value(), 0U);
        wchar_t imgW[MAX_PATH]{};
        std::uint32_t imgLen = MAX_PATH;
        EXPECT_NE(KB::InvokeQueryFullProcessImageNameW(curP, 0U, imgW, &imgLen).value(), 0);
        char imgA[MAX_PATH]{};
        imgLen = MAX_PATH;
        EXPECT_NE(K32::InvokeQueryFullProcessImageNameA(curP, 0U, imgA, &imgLen).value(), 0);
        std::int32_t isWow = 0;
        EXPECT_NE(KB::InvokeIsWow64Process(curP, &isWow).value(), 0);
        std::uint16_t procMach = 0U, natMach = 0U;
        EXPECT_NE(KB::InvokeIsWow64Process2(curP, &procMach, &natMach).value(), 0);

        ScopedSyncEvent evSrc(true, false);
        HANDLE dupH = nullptr;
        ASSERT_NE(KB::InvokeDuplicateHandle(curP, evSrc.Get(), curP, &dupH, 0U, FALSE, DUPLICATE_SAME_ACCESS).value(), 0);
        EXPECT_NE(KB::InvokeCompareObjectHandles(evSrc.Get(), dupH).value(), 0);
        std::uint32_t hflags = 0U;
        EXPECT_NE(KB::InvokeGetHandleInformation(dupH, &hflags).value(), 0);
        EXPECT_NE(K32::InvokeSetHandleInformation(dupH, HANDLE_FLAG_INHERIT, 0U).value(), 0);
        EXPECT_NE(KB::InvokeCloseHandle(dupH).value(), 0);

        // Job object (K32)
        HANDLE hJob = K32::InvokeCreateJobObjectW(nullptr, nullptr).value();
        ASSERT_NE(hJob, nullptr);
        ScopedWinHandle gJob(hJob);
        JOBOBJECT_BASIC_LIMIT_INFORMATION jbli{};
        std::uint32_t jRet = 0U;
        EXPECT_NE(K32::InvokeQueryInformationJobObject(hJob, JobObjectBasicLimitInformation, &jbli, sizeof(jbli), &jRet).value(), 0);
        EXPECT_NE(K32::InvokeSetInformationJobObject(hJob, JobObjectBasicLimitInformation, &jbli, sizeof(jbli)).value(), 0);
        std::int32_t inJob = 0;
        EXPECT_NE(K32::InvokeIsProcessInJob(curP, hJob, &inJob).value(), 0);
        EXPECT_EQ(inJob, 0);

        // IOCP (KB + K32)
        HANDLE iocp = KB::InvokeCreateIoCompletionPort(INVALID_HANDLE_VALUE, nullptr, 0U, 1U).value();
        ASSERT_NE(iocp, nullptr);
        ScopedWinHandle gIocp(iocp);
        OVERLAPPED dummyOv{};
        EXPECT_NE(KB::InvokePostQueuedCompletionStatus(iocp, 77U, 0xCAFEU, &dummyOv).value(), 0);
        std::uint32_t bytes = 0U;
        std::uintptr_t key = 0U;
        OVERLAPPED* outOv = nullptr;
        EXPECT_NE(K32::InvokeGetQueuedCompletionStatus(iocp, &bytes, &key, &outOv, 2000U).value(), 0);
        EXPECT_EQ(bytes, 77U);
        EXPECT_EQ(key, static_cast<std::uintptr_t>(0xCAFEU));

        EXPECT_NE(K32::InvokePostQueuedCompletionStatus(iocp, 88U, 0xBEEFU, &dummyOv).value(), 0);
        OVERLAPPED_ENTRY entries[4]{};
        std::uint32_t removed = 0U;
        EXPECT_NE(KB::InvokeGetQueuedCompletionStatusEx(iocp, entries, 4U, &removed, 2000U, FALSE).value(), 0);
        EXPECT_EQ(removed, 1U);
        EXPECT_EQ(entries[0].dwNumberOfBytesTransferred, 88U);

        // Threadpool full round-trip (Work, Timer, Wait, Simple, CleanupGroup, Pool)
        PTP_POOL pool = KB::InvokeCreateThreadpool(nullptr).value();
        ASSERT_NE(pool, nullptr);
        static_cast<void>(KB::InvokeSetThreadpoolThreadMaximum(pool, 2U));
        EXPECT_NE(K32::InvokeSetThreadpoolThreadMinimum(pool, 1U).value(), 0);
        PTP_CLEANUP_GROUP cg = KB::InvokeCreateThreadpoolCleanupGroup().value();
        ASSERT_NE(cg, nullptr);

        g_tpWorkRan.store(0);
        PTP_WORK wk = KB::InvokeCreateThreadpoolWork(std::bit_cast<void*>(&KbTpWorkCb), &g_tpWorkRan, nullptr).value();
        ASSERT_NE(wk, nullptr);
        static_cast<void>(KB::InvokeSubmitThreadpoolWork(wk));
        static_cast<void>(K32::InvokeWaitForThreadpoolWorkCallbacks(wk, 0U));
        static_cast<void>(KB::InvokeCloseThreadpoolWork(wk));

        PTP_TIMER tpTm = KB::InvokeCreateThreadpoolTimer(std::bit_cast<void*>(&KbTpTimerCb), &g_tpWorkRan, nullptr).value();
        ASSERT_NE(tpTm, nullptr);
        FILETIME ftDue{};
        const std::int64_t rel = -10000LL;
        std::memcpy(&ftDue, &rel, sizeof(ftDue));
        static_cast<void>(KB::InvokeSetThreadpoolTimer(tpTm, &ftDue, 0U, 0U));
        ::Sleep(30U);
        static_cast<void>(K32::InvokeWaitForThreadpoolTimerCallbacks(tpTm, FALSE));
        static_cast<void>(KB::InvokeCloseThreadpoolTimer(tpTm));

        ScopedSyncEvent waitEv(true, true);
        PTP_WAIT tpWt = KB::InvokeCreateThreadpoolWait(std::bit_cast<void*>(&KbTpWaitCb), &g_tpWorkRan, nullptr).value();
        ASSERT_NE(tpWt, nullptr);
        static_cast<void>(KB::InvokeSetThreadpoolWait(tpWt, waitEv.Get(), nullptr));
        ::Sleep(30U);
        static_cast<void>(K32::InvokeWaitForThreadpoolWaitCallbacks(tpWt, FALSE));
        static_cast<void>(KB::InvokeCloseThreadpoolWait(tpWt));

        EXPECT_NE(KB::InvokeTrySubmitThreadpoolCallback(std::bit_cast<void*>(&KbTpSimpleCb), &g_tpWorkRan, nullptr).value(), 0);
        for (int i = 0; i < 100 && g_tpWorkRan.load() < 1111; ++i)
        {
            ::Sleep(5U);
        }
        EXPECT_EQ(g_tpWorkRan.load(), 1111);

        static_cast<void>(KB::InvokeCloseThreadpoolCleanupGroupMembers(cg, FALSE, nullptr));
        static_cast<void>(K32::InvokeCloseThreadpoolCleanupGroup(cg));
        static_cast<void>(KB::InvokeCloseThreadpool(pool));
    }

    EXPECT_LE(leakGuard.DeltaHandles(), 16);
}

TEST(Func_KernelBase32_ProcSyncNlsAndChild, NlsTimeSystemModuleAtomIniRegistrySecurityAndChild)
{
    ScopedHandleLeakGuard leakGuard;

    // 1. NLS / CodePage / Locale / FormatMessage (KB + K32)
    {
        wchar_t wout[64]{};
        char aout[64]{};
        EXPECT_GT(KB::InvokeMultiByteToWideChar(CP_UTF8, 0U, "CbNtUtf8", -1, wout, 64).value(), 0);
        EXPECT_STREQ(wout, L"CbNtUtf8");
        EXPECT_GT(K32::InvokeWideCharToMultiByte(CP_UTF8, 0U, wout, -1, aout, 64, nullptr, nullptr).value(), 0);
        EXPECT_STREQ(aout, "CbNtUtf8");

        EXPECT_EQ(KB::InvokeCompareStringW(LOCALE_INVARIANT, 0U, L"abc", 3, L"abc", 3).value(), CSTR_EQUAL);
        EXPECT_EQ(K32::InvokeCompareStringEx(LOCALE_NAME_INVARIANT, NORM_IGNORECASE, L"AbC", 3, L"aBc", 3, nullptr, nullptr, 0).value(), CSTR_EQUAL);
        EXPECT_EQ(KB::InvokeCompareStringOrdinal(L"Alpha", 5, L"alpha", 5, TRUE).value(), CSTR_EQUAL);
        EXPECT_EQ(K32::InvokeFindStringOrdinal(FIND_FROMSTART, L"HelloCbNt", 9, L"CbNt", 4, FALSE).value(), 5);
        EXPECT_GT(KB::InvokeLCMapStringW(LOCALE_INVARIANT, LCMAP_UPPERCASE, L"cbnt", 5, wout, 64).value(), 0);
        EXPECT_STREQ(wout, L"CBNT");
        EXPECT_GT(K32::InvokeLCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE, L"CBNT", 5, wout, 64, nullptr, nullptr, 0).value(), 0);
        EXPECT_STREQ(wout, L"cbnt");
        EXPECT_GT(KB::InvokeFoldStringW(MAP_FOLDDIGITS, L"123", 4, wout, 64).value(), 0);
        std::uint16_t ctype[4]{};
        EXPECT_NE(K32::InvokeGetStringTypeW(CT_CTYPE1, L"A1 ", 3, ctype).value(), 0);
        EXPECT_NE(ctype[0] & C1_UPPER, 0U);
        EXPECT_NE(ctype[1] & C1_DIGIT, 0U);

        EXPECT_NE(KB::InvokeGetACP().value(), 0U);
        EXPECT_NE(K32::InvokeGetOEMCP().value(), 0U);
        EXPECT_NE(KB::InvokeIsValidCodePage(CP_UTF8).value(), 0);
        CPINFO cpi{};
        EXPECT_NE(KB::InvokeGetCPInfo(CP_UTF8, &cpi).value(), 0);
        CPINFOEXW cpix{};
        EXPECT_NE(K32::InvokeGetCPInfoExW(CP_UTF8, 0U, &cpix).value(), 0);
        EXPECT_NE(KB::InvokeIsValidLocale(LOCALE_INVARIANT, LCID_INSTALLED).value(), 0);
        EXPECT_NE(K32::InvokeIsValidLocaleName(L"en-US").value(), 0);
        EXPECT_EQ(KB::InvokeLocaleNameToLCID(L"en-US", 0U).value(), 0x0409U);
        EXPECT_GT(K32::InvokeLCIDToLocaleName(0x0409U, wout, 64, 0U).value(), 0);
        EXPECT_STREQ(wout, L"en-US");
        EXPECT_GT(KB::InvokeGetLocaleInfoW(0x0409U, LOCALE_SISO639LANGNAME, wout, 64).value(), 0);
        EXPECT_GT(K32::InvokeGetLocaleInfoEx(L"en-US", LOCALE_SISO639LANGNAME, wout, 64).value(), 0);
        CbNt::Testing::ExpectValNe(KB::InvokeGetUserDefaultLCID(), 0ULL, "InvokeGetUserDefaultLCID");
        CbNt::Testing::ExpectValNe(K32::InvokeGetUserDefaultLangID(), 0ULL, "InvokeGetUserDefaultLangID");
        CbNt::Testing::ExpectValNe(KB::InvokeGetUserDefaultUILanguage(), 0ULL, "InvokeGetUserDefaultUILanguage");
        EXPECT_GT(K32::InvokeGetUserDefaultLocaleName(wout, 64).value(), 0);
        CbNt::Testing::ExpectValNe(KB::InvokeGetSystemDefaultLCID(), 0ULL, "InvokeGetSystemDefaultLCID");
        CbNt::Testing::ExpectValNe(K32::InvokeGetSystemDefaultLangID(), 0ULL, "InvokeGetSystemDefaultLangID");
        CbNt::Testing::ExpectValNe(KB::InvokeGetSystemDefaultUILanguage(), 0ULL, "InvokeGetSystemDefaultUILanguage");
        EXPECT_GT(K32::InvokeGetSystemDefaultLocaleName(wout, 64).value(), 0);

        SYSTEMTIME stFixed{ 2026, 1, 4, 1, 12, 30, 0, 0 };
        EXPECT_GT(KB::InvokeGetDateFormatEx(L"en-US", 0U, &stFixed, L"yyyy-MM-dd", wout, 64, nullptr).value(), 0);
        EXPECT_STREQ(wout, L"2026-01-01");
        EXPECT_GT(K32::InvokeGetTimeFormatEx(L"en-US", 0U, &stFixed, L"HH:mm", wout, 64).value(), 0);
        EXPECT_STREQ(wout, L"12:30");
        EXPECT_GT(KB::InvokeGetNumberFormatEx(L"en-US", 0U, L"1234.5", nullptr, wout, 64).value(), 0);
        EXPECT_GT(K32::InvokeGetCurrencyFormatEx(L"en-US", 0U, L"42", nullptr, wout, 64).value(), 0);

        EXPECT_GT(KB::InvokeFormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, ERROR_ACCESS_DENIED, 0U, wout, 64U, nullptr).value(), 0U);
        EXPECT_GT(K32::InvokeFormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, ERROR_ACCESS_DENIED, 0U, aout, 64U, nullptr).value(), 0U);
    }

    // 2. Time, System Info, Module, Atom, INI Profile (KB + K32)
    {
        SYSTEMTIME st{}, lt{}, stBack{};
        FILETIME ft{}, ft2{}, lft{};
        static_cast<void>(KB::InvokeGetSystemTime(&st));
        static_cast<void>(K32::InvokeGetLocalTime(&lt));
        static_cast<void>(KB::InvokeGetSystemTimeAsFileTime(&ft));
        static_cast<void>(K32::InvokeGetSystemTimePreciseAsFileTime(&ft2));
        EXPECT_NE(KB::InvokeSystemTimeToFileTime(&st, &ft).value(), 0);
        EXPECT_NE(K32::InvokeFileTimeToSystemTime(&ft, &stBack).value(), 0);
        EXPECT_EQ(stBack.wYear, st.wYear);
        EXPECT_NE(KB::InvokeFileTimeToLocalFileTime(&ft, &lft).value(), 0);
        EXPECT_NE(K32::InvokeLocalFileTimeToFileTime(&lft, &ft2).value(), 0);
        EXPECT_EQ(KB::InvokeCompareFileTime(&ft, &ft2).value(), 0);

        TIME_ZONE_INFORMATION tzi{};
        EXPECT_NE(KB::InvokeGetTimeZoneInformation(&tzi).value(), TIME_ZONE_ID_INVALID);
        DYNAMIC_TIME_ZONE_INFORMATION dtzi{};
        EXPECT_NE(K32::InvokeGetDynamicTimeZoneInformation(&dtzi).value(), TIME_ZONE_ID_INVALID);
        EXPECT_NE(KB::InvokeSystemTimeToTzSpecificLocalTime(&tzi, &st, &lt).value(), 0);
        EXPECT_NE(K32::InvokeTzSpecificLocalTimeToSystemTime(&tzi, &lt, &stBack).value(), 0);

        EXPECT_NE(KB::InvokeGetTickCount().value(), 0U);
        EXPECT_GT(K32::InvokeGetTickCount64().value(), 0ULL);
        LARGE_INTEGER qpc{}, qpf{};
        EXPECT_NE(KB::InvokeQueryPerformanceCounter(&qpc).value(), 0);
        EXPECT_NE(K32::InvokeQueryPerformanceFrequency(&qpf).value(), 0);
        EXPECT_GT(qpf.QuadPart, 0LL);
        std::uint64_t unb = 0ULL;
        EXPECT_NE(K32::InvokeQueryUnbiasedInterruptTime(&unb).value(), 0);
        FILETIME idle{}, kern{}, usr{};
        EXPECT_NE(KB::InvokeGetSystemTimes(&idle, &kern, &usr).value(), 0);

        SYSTEM_INFO si{};
        static_cast<void>(KB::InvokeGetSystemInfo(&si));
        EXPECT_GT(si.dwNumberOfProcessors, 0U);
        static_cast<void>(K32::InvokeGetNativeSystemInfo(&si));
        wchar_t cname[MAX_COMPUTERNAME_LENGTH + 16]{};
        std::uint32_t clen = static_cast<std::uint32_t>(std::size(cname));
        EXPECT_NE(KB::InvokeGetComputerNameExW(ComputerNameNetBIOS, cname, &clen).value(), 0);
        EXPECT_NE(KB::InvokeGetVersion().value(), 0U);
        OSVERSIONINFOW ovi{};
        ovi.dwOSVersionInfoSize = sizeof(ovi);
        EXPECT_NE(K32::InvokeGetVersionExW(&ovi).value(), 0);
        EXPECT_NE(KB::InvokeIsProcessorFeaturePresent(PF_COMPARE_EXCHANGE_DOUBLE).value(), 0);
        wchar_t dirBuf[MAX_PATH]{};
        EXPECT_GT(KB::InvokeGetSystemDirectoryW(dirBuf, MAX_PATH).value(), 0U);
        EXPECT_GT(K32::InvokeGetWindowsDirectoryW(dirBuf, MAX_PATH).value(), 0U);
        EXPECT_GT(KB::InvokeGetSystemWindowsDirectoryW(dirBuf, MAX_PATH).value(), 0U);
        std::uint32_t prodType = 0U;
        EXPECT_NE(KB::InvokeGetProductInfo(10U, 0U, 0U, 0U, &prodType).value(), 0);
        std::uint64_t memKb = 0ULL;
        EXPECT_NE(K32::InvokeGetPhysicallyInstalledSystemMemory(&memKb).value(), 0);
        EXPECT_GT(memKb, 0ULL);

        // Module / Library / ProcAddress
        HMODULE hNtdll = KB::InvokeGetModuleHandleW(L"ntdll.dll").value();
        ASSERT_NE(hNtdll, nullptr);
        HMODULE hOut = nullptr;
        EXPECT_NE(K32::InvokeGetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, L"ntdll.dll", &hOut).value(), 0);
        EXPECT_EQ(hOut, hNtdll);
        EXPECT_GT(KB::InvokeGetModuleFileNameW(hNtdll, dirBuf, MAX_PATH).value(), 0U);
        char aMod[MAX_PATH]{};
        EXPECT_GT(K32::InvokeGetModuleFileNameA(hNtdll, aMod, MAX_PATH).value(), 0U);
        HMODULE hVer = KB::InvokeLoadLibraryExW(L"version.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32).value();
        ASSERT_NE(hVer, nullptr);
        EXPECT_NE(KB::InvokeGetProcAddress(hVer, "VerQueryValueW").value(), nullptr);
        EXPECT_NE(K32::InvokeFreeLibrary(hVer).value(), 0);

        // Local & Global Atoms (K32)
        const std::wstring atomStr = L"CbNtAtom_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        const std::uint16_t la = K32::InvokeAddAtomW(atomStr.c_str()).value();
        ASSERT_NE(la, 0U);
        EXPECT_EQ(K32::InvokeFindAtomW(atomStr.c_str()).value(), la);
        wchar_t aName[128]{};
        EXPECT_GT(K32::InvokeGetAtomNameW(la, aName, 128).value(), 0U);
        EXPECT_STREQ(aName, atomStr.c_str());
        EXPECT_EQ(K32::InvokeDeleteAtom(la).value(), 0U);

        const std::uint16_t ga = K32::InvokeGlobalAddAtomW(atomStr.c_str()).value();
        ASSERT_NE(ga, 0U);
        EXPECT_EQ(K32::InvokeGlobalFindAtomW(atomStr.c_str()).value(), ga);
        EXPECT_GT(K32::InvokeGlobalGetAtomNameW(ga, aName, 128).value(), 0U);
        EXPECT_EQ(K32::InvokeGlobalDeleteAtom(ga).value(), 0U);

        // PrivateProfile INI round-trip on ScopedTempIni (K32)
        ScopedTempDir iniDir(L"cbnt_ini");
        ASSERT_TRUE(iniDir.Valid());
        ScopedTempIni ini(iniDir, L"test.ini");
        EXPECT_NE(K32::InvokeWritePrivateProfileStringW(L"SecA", L"Key1", L"Val1", ini.Path().c_str()).value(), 0);
        EXPECT_NE(K32::InvokeWritePrivateProfileStringW(L"SecA", L"Num1", L"42", ini.Path().c_str()).value(), 0);
        wchar_t iniOut[128]{};
        EXPECT_EQ(K32::InvokeGetPrivateProfileStringW(L"SecA", L"Key1", L"", iniOut, 128U, ini.Path().c_str()).value(), 4U);
        EXPECT_STREQ(iniOut, L"Val1");
        EXPECT_EQ(K32::InvokeGetPrivateProfileIntW(L"SecA", L"Num1", 0, ini.Path().c_str()).value(), 42U);
        EXPECT_NE(K32::InvokeWritePrivateProfileSectionW(L"SecB", L"K=V\0", ini.Path().c_str()).value(), 0);
        EXPECT_GT(K32::InvokeGetPrivateProfileSectionW(L"SecB", iniOut, 128U, ini.Path().c_str()).value(), 0U);
        EXPECT_GT(K32::InvokeGetPrivateProfileSectionNamesW(iniOut, 128U, ini.Path().c_str()).value(), 0U);
    }

    // 3. Volatile Registry CRUD (KB + K32) + Token / SID / ACL / SD round-trip (KB)
    {
        ScopedVolatileRegKey reg(L"kb");
        ASSERT_TRUE(reg.Valid());
        HKEY hSub = nullptr;
        std::uint32_t disp = 0U;
        EXPECT_EQ(KB::InvokeRegCreateKeyExW(reg.Get(), L"Child", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hSub, &disp).value(), ERROR_SUCCESS);
        ASSERT_NE(hSub, nullptr);
        const std::uint32_t dw = 0x13572468U;
        EXPECT_EQ(KB::InvokeRegSetValueExW(hSub, L"DwordVal", 0U, REG_DWORD, std::bit_cast<const std::uint8_t*>(&dw), sizeof(dw)).value(), ERROR_SUCCESS);
        std::uint32_t rdType = 0U, rdVal = 0U, rdSz = sizeof(rdVal);
        EXPECT_EQ(K32::InvokeRegQueryValueExW(hSub, L"DwordVal", nullptr, &rdType, std::bit_cast<std::uint8_t*>(&rdVal), &rdSz).value(), ERROR_SUCCESS);
        EXPECT_EQ(rdType, static_cast<std::uint32_t>(REG_DWORD));
        EXPECT_EQ(rdVal, dw);

        wchar_t vn[64]{};
        std::uint32_t vnLen = 64U;
        EXPECT_EQ(KB::InvokeRegEnumValueW(hSub, 0U, vn, &vnLen, nullptr, nullptr, nullptr, nullptr).value(), ERROR_SUCCESS);
        EXPECT_STREQ(vn, L"DwordVal");
        wchar_t kn[64]{};
        std::uint32_t knLen = 64U;
        EXPECT_EQ(K32::InvokeRegEnumKeyExW(reg.Get(), 0U, kn, &knLen, nullptr, nullptr, nullptr, nullptr).value(), ERROR_SUCCESS);
        EXPECT_STREQ(kn, L"Child");
        EXPECT_EQ(KB::InvokeRegDeleteValueW(hSub, L"DwordVal").value(), ERROR_SUCCESS);
        EXPECT_EQ(K32::InvokeRegCloseKey(hSub).value(), ERROR_SUCCESS);

        HKEY hOpen = nullptr;
        EXPECT_EQ(K32::InvokeRegOpenKeyExW(reg.Get(), L"Child", 0U, KEY_READ, &hOpen).value(), ERROR_SUCCESS);
        EXPECT_EQ(KB::InvokeRegCloseKey(hOpen).value(), ERROR_SUCCESS);
        EXPECT_EQ(KB::InvokeRegDeleteTreeW(reg.Get(), L"Child").value(), ERROR_SUCCESS);

        // Token + SID + ACL + SD round-trip (KernelBase)
        HANDLE hTok = nullptr;
        ASSERT_NE(KB::InvokeOpenProcessToken(::GetCurrentProcess(), TOKEN_QUERY, &hTok).value(), 0);
        ScopedWinHandle gTok(hTok);
        std::uint32_t tokLen = 0U;
        CbNt::Testing::ExpectValEq(KB::InvokeGetTokenInformation(hTok, TokenStatistics, nullptr, 0U, &tokLen), 0ULL, "InvokeGetTokenInformation");
        ASSERT_GT(tokLen, 0U);
        std::vector<std::uint8_t> tokBuf(tokLen);
        EXPECT_NE(KB::InvokeGetTokenInformation(hTok, TokenStatistics, tokBuf.data(), tokLen, &tokLen).value(), 0);

        SID_IDENTIFIER_AUTHORITY ntAuth = SECURITY_WORLD_SID_AUTHORITY;
        void* worldSid = nullptr;
        ASSERT_NE(KB::InvokeAllocateAndInitializeSid(&ntAuth, 1U, SECURITY_WORLD_RID, 0U, 0U, 0U, 0U, 0U, 0U, 0U, &worldSid).value(), 0);
        EXPECT_NE(KB::InvokeIsValidSid(worldSid).value(), 0);
        const std::uint32_t sidLen = KB::InvokeGetLengthSid(worldSid).value();
        EXPECT_GT(sidLen, 0U);
        std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> sidCopy{};
        EXPECT_NE(KB::InvokeCopySid(static_cast<std::uint32_t>(sidCopy.size()), sidCopy.data(), worldSid).value(), 0);
        EXPECT_NE(KB::InvokeEqualSid(worldSid, sidCopy.data()).value(), 0);

        std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> wkSid{};
        std::uint32_t wkLen = static_cast<std::uint32_t>(wkSid.size());
        EXPECT_NE(KB::InvokeCreateWellKnownSid(WinWorldSid, nullptr, wkSid.data(), &wkLen).value(), 0);
        EXPECT_NE(KB::InvokeEqualSid(worldSid, wkSid.data()).value(), 0);

        alignas(ACL) std::array<std::uint8_t, 256U> aclBuf{};
        PACL pAcl = std::bit_cast<PACL>(aclBuf.data());
        EXPECT_NE(KB::InvokeInitializeAcl(pAcl, static_cast<std::uint32_t>(aclBuf.size()), ACL_REVISION).value(), 0);
        EXPECT_NE(KB::InvokeAddAccessAllowedAce(pAcl, ACL_REVISION, GENERIC_READ, worldSid).value(), 0);
        SECURITY_DESCRIPTOR sd{};
        EXPECT_NE(KB::InvokeInitializeSecurityDescriptor(&sd, SECURITY_DESCRIPTOR_REVISION).value(), 0);
        EXPECT_NE(KB::InvokeSetSecurityDescriptorDacl(&sd, TRUE, pAcl, FALSE).value(), 0);
        EXPECT_NE(KB::InvokeIsValidSecurityDescriptor(&sd).value(), 0);
        EXPECT_GT(KB::InvokeGetSecurityDescriptorLength(&sd).value(), 0U);
        CbNt::Testing::ExpectPtrNull(KB::InvokeFreeSid(worldSid), "InvokeFreeSid");
    }

    // 4. Child-isolated global state & ExitProcess probes (KB + K32)
    {
        const auto r = RunSelfChildProbe("k32_global_state", 10000U);
        ASSERT_TRUE(r.launched);
        EXPECT_FALSE(r.timedOut);
        EXPECT_EQ(r.exitCode, 0U);

        const auto e1 = RunSelfChildProbe("k32_exit_51", 8000U);
        ASSERT_TRUE(e1.launched);
        EXPECT_EQ(e1.exitCode, 51U);

        const auto e2 = RunSelfChildProbe("k32_exit_52", 8000U);
        ASSERT_TRUE(e2.launched);
        EXPECT_EQ(e2.exitCode, 52U);
    }

    EXPECT_LE(leakGuard.DeltaHandles(), 16);
}
