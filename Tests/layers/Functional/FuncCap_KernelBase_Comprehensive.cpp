/// @file FuncCap_KernelBase_Comprehensive.cpp
/// @brief Comprehensive multi-flow capability tests for remaining kernelbase.dll exports:
///        Sync/SRW/CS/Barrier/WaitOnAddress/SList/Fibers/TimerQueue/Threadpool/InitOnce/FLS,
///        PathCch/UNC/File/Dir/Volume/Disk/NamedPipe/Streams/HardLinks/ChangeNotifications,
///        Memory/XState/NUMA/Firmware/ActCtx/PrivateNamespace/WER/AppPolicy/ETW/DataExports,
///        Time/NLS/Char/Compare/Locale/IDN/Enums, and --child-exec isolated mutators/terminators.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/KernelBaseExports.h>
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
#include <thread>
#include <vector>

namespace
{

namespace KB = CbNt::Layers::KernelBase;
namespace Fix = CbNt::Testing;

struct LocalSListItem
{
    SLIST_ENTRY entry;
    std::uint32_t tag;
};

struct LocalFiberCtx
{
    void* mainFiber;
    std::uint32_t counter;
};

void WINAPI TestFiberProc(void* param)
{
    auto* ctx = static_cast<LocalFiberCtx*>(param);
    if (ctx != nullptr)
    {
        ctx->counter += 100U;
        static_cast<void>(KB::InvokeSwitchToFiber(ctx->mainFiber));
    }
}

void WINAPI TestTimerQueueCallback(void* param, BOOLEAN /*timerOrWaitFired*/)
{
    auto* flag = static_cast<std::atomic<std::uint32_t>*>(param);
    if (flag != nullptr)
    {
        flag->fetch_add(1U, std::memory_order_release);
    }
}

void WINAPI TestTpIoCallback(PTP_CALLBACK_INSTANCE /*inst*/, void* /*ctx*/, void* /*ov*/, ULONG /*res*/, ULONG_PTR /*bytes*/, PTP_IO /*io*/)
{
}

BOOL WINAPI TestInitOnceCallback(PINIT_ONCE /*io*/, void* param, void** ctx)
{
    if (ctx != nullptr)
    {
        *ctx = param;
    }
    return TRUE;
}

BOOL CALLBACK PageFileEnumProcA(void* ctx, void* /*info*/, const char* /*filename*/)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr) ++(*cnt);
    return TRUE;
}

BOOL CALLBACK PageFileEnumProcW(void* ctx, void* /*info*/, const wchar_t* /*filename*/)
{
    auto* cnt = static_cast<std::uint32_t*>(ctx);
    if (cnt != nullptr) ++(*cnt);
    return TRUE;
}

std::atomic<std::uint32_t> g_nlsEnumHits{ 0U };

BOOL CALLBACK NlsEnumStopA(char* /*str*/)
{
    g_nlsEnumHits.fetch_add(1U);
    return FALSE;
}

BOOL CALLBACK NlsEnumStopW(wchar_t* /*str*/)
{
    g_nlsEnumHits.fetch_add(1U);
    return FALSE;
}

BOOL CALLBACK NlsEnumExStopW(wchar_t* /*str*/, DWORD /*flags*/, LPARAM lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return FALSE;
}

BOOL CALLBACK NlsEnumLangGrpStopW(LGRPID /*id*/, wchar_t* /*s1*/, wchar_t* /*s2*/, DWORD /*dw*/, LONG_PTR lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return FALSE;
}

BOOL CALLBACK NlsEnumUiLangStopW(wchar_t* /*s*/, LONG_PTR lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return FALSE;
}

BOOL CALLBACK NlsEnumCalExStopW(wchar_t* /*s*/, CALID /*cal*/)
{
    g_nlsEnumHits.fetch_add(1U);
    return FALSE;
}

BOOL CALLBACK NlsEnumCalExExStopW(wchar_t* /*s*/, CALID /*cal*/, wchar_t* /*res*/, LPARAM lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return FALSE;
}

BOOL CALLBACK NlsEnumDateExStopW(wchar_t* /*s*/, CALID /*cal*/)
{
    g_nlsEnumHits.fetch_add(1U);
    return FALSE;
}

BOOL CALLBACK NlsEnumDateExExStopW(wchar_t* /*s*/, CALID /*cal*/, LPARAM lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return FALSE;
}

BOOL CALLBACK NlsEnumTimeExStopW(wchar_t* /*s*/, LPARAM lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return FALSE;
}

BOOL CALLBACK NlsEnumGeoIdStop(GEOID /*id*/)
{
    g_nlsEnumHits.fetch_add(1U);
    return FALSE;
}

BOOL CALLBACK NlsEnumGeoNameStop(wchar_t* /*name*/, LPARAM lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return FALSE;
}

LONG WINAPI ChildTestVeh(PEXCEPTION_POINTERS /*ep*/)
{
    return EXCEPTION_CONTINUE_SEARCH;
}

// Child workers for process-terminating & process-mutating KernelBase APIs
int ChildKbExitProcess()
{
    const auto rEx = KB::InvokeExitProcess(77U);
    return rEx.has_value() ? 99 : 1;
}

int ChildKbTerminateProcess()
{
    const auto rTerm = KB::InvokeTerminateProcess(::GetCurrentProcess(), 78U);
    return (rTerm.has_value() && *rTerm != 0) ? 99 : 1;
}

int ChildKbFailFast()
{
    EXCEPTION_RECORD er{};
    er.ExceptionCode = static_cast<DWORD>(0xE000C001U);
    static_cast<void>(KB::InvokeRaiseFailFastException(&er, nullptr, 0U));
    return 1;
}

int ChildKbProcessStateMutators()
{
    std::array<wchar_t, MAX_PATH> tmpDir{};
    if (::GetTempPathW(static_cast<DWORD>(tmpDir.size()), tmpDir.data()) == 0U) return 10;
    if (KB::InvokeSetCurrentDirectoryW(tmpDir.data()).value_or(0) == 0) return 11;
    std::array<char, MAX_PATH> tmpDirA{};
    if (::GetTempPathA(static_cast<DWORD>(tmpDirA.size()), tmpDirA.data()) == 0U) return 12;
    if (KB::InvokeSetCurrentDirectoryA(tmpDirA.data()).value_or(0) == 0) return 13;

    if (KB::InvokeSetEnvironmentVariableA("CBNT_KB_ENV_A", "VAL_A").value_or(0) == 0) return 14;
    if (KB::InvokeSetEnvironmentVariableW(L"CBNT_KB_ENV_W", L"VAL_W").value_or(0) == 0) return 15;
    std::array<wchar_t, 32> got{};
    if (::GetEnvironmentVariableW(L"CBNT_KB_ENV_W", got.data(), static_cast<DWORD>(got.size())) != 5U) return 16;
    if (std::wstring(got.data()) != L"VAL_W") return 17;

    if (KB::InvokeSetPriorityClass(::GetCurrentProcess(), NORMAL_PRIORITY_CLASS).value_or(0) == 0) return 18;
    const auto vehCookie = KB::InvokeAddVectoredExceptionHandler(0U, std::bit_cast<void*>(&ChildTestVeh));
    if (!vehCookie.has_value() || *vehCookie == nullptr) return 19;
    if (::RemoveVectoredExceptionHandler(*vehCookie) == 0U) return 20;
    const auto vchCookie = KB::InvokeAddVectoredContinueHandler(0U, std::bit_cast<void*>(&ChildTestVeh));
    if (!vchCookie.has_value() || *vchCookie == nullptr) return 21;
    if (::RemoveVectoredContinueHandler(*vchCookie) == 0U) return 22;
    return 79;
}

const Fix::ChildSpecRegistrar g_regKbExit("cap_kb_exit_process", &ChildKbExitProcess);
const Fix::ChildSpecRegistrar g_regKbTerm("cap_kb_terminate_process", &ChildKbTerminateProcess);
const Fix::ChildSpecRegistrar g_regKbFailFast("cap_kb_failfast", &ChildKbFailFast);
const Fix::ChildSpecRegistrar g_regKbMutators("cap_kb_proc_mutators", &ChildKbProcessStateMutators);

} // namespace

// ============================================================================
// 1. Sync, SRW, CS, Barrier, WaitOnAddress, SList, Fibers, TimerQueue, TP, FLS
// ============================================================================
TEST(Func_CapKernelBase, SyncBarrierWaitOnAddrSListFibersTimerQueueThreadpoolAndFls)
{
    // A. SRWLock shared & CriticalSection spin count
    SRWLOCK srw = SRWLOCK_INIT;
    EXPECT_TRUE(KB::InvokeAcquireSRWLockShared(&srw).has_value());
    EXPECT_NE(KB::InvokeTryAcquireSRWLockShared(&srw).value_or(std::uint8_t{ 0 }), 0U);
    EXPECT_TRUE(KB::InvokeReleaseSRWLockShared(&srw).has_value());
    EXPECT_TRUE(KB::InvokeReleaseSRWLockShared(&srw).has_value());

    CRITICAL_SECTION cs{};
    ASSERT_NE(KB::InvokeInitializeCriticalSectionAndSpinCount(&cs, 400U).value_or(0), 0);
    CbNt::Testing::ExpectVoidOk(KB::InvokeEnterCriticalSection(&cs), "InvokeEnterCriticalSection");
    CbNt::Testing::ExpectVoidOk(KB::InvokeLeaveCriticalSection(&cs), "InvokeLeaveCriticalSection");
    ::DeleteCriticalSection(&cs);

    // B. SynchronizationBarrier (single-thread phase) + WaitOnAddress/WakeByAddress
    SYNCHRONIZATION_BARRIER bar{};
    ASSERT_NE(KB::InvokeInitializeSynchronizationBarrier(&bar, 1, 100).value_or(0), 0);
    EXPECT_NE(KB::InvokeEnterSynchronizationBarrier(&bar, 0U).value_or(0), 0);
    EXPECT_NE(KB::InvokeDeleteSynchronizationBarrier(&bar).value_or(0), 0);

    std::uint32_t woaVal = 42U;
    std::uint32_t woaUndesired = 41U;
    EXPECT_NE(KB::InvokeWaitOnAddress(&woaVal, &woaUndesired, sizeof(woaVal), 10U).value_or(0), 0);
    EXPECT_TRUE(KB::InvokeWakeByAddressSingle(&woaVal).has_value());
    EXPECT_TRUE(KB::InvokeWakeByAddressAll(&woaVal).has_value());

    // C. Interlocked SList stack
    SLIST_HEADER slHead{};
    EXPECT_TRUE(KB::InvokeInitializeSListHead(&slHead).has_value());
    LocalSListItem e1{ {}, 11U };
    LocalSListItem e2{ {}, 22U };
    CbNt::Testing::ExpectPtrNull(KB::InvokeInterlockedPushEntrySList(&slHead, &e1.entry), "InvokeInterlockedPushEntrySList");
    CbNt::Testing::ExpectValNe(KB::InvokeInterlockedPushEntrySList(&slHead, &e2.entry), 0ULL, "InvokeInterlockedPushEntrySList");
    EXPECT_EQ(KB::InvokeQueryDepthSList(&slHead).value_or(std::uint16_t{ 0 }), 2U);
    auto* popped = static_cast<SLIST_ENTRY*>(KB::InvokeInterlockedPopEntrySList(&slHead).value_or(nullptr));
    ASSERT_EQ(popped, &e2.entry);
    auto* flushed = static_cast<SLIST_ENTRY*>(KB::InvokeInterlockedFlushSList(&slHead).value_or(nullptr));
    ASSERT_EQ(flushed, &e1.entry);
    EXPECT_EQ(KB::InvokeQueryDepthSList(&slHead).value_or(std::uint16_t{ 99 }), 0U);

    // D. Fibers full ping-pong round-trip (ConvertThreadToFiberEx, CreateFiber, CreateFiberEx, SwitchToFiber, DeleteFiber, ConvertFiberToThread)
    LocalFiberCtx fctx{ nullptr, 7U };
    void* mainFib = KB::InvokeConvertThreadToFiberEx(&fctx, FIBER_FLAG_FLOAT_SWITCH).value_or(nullptr);
    ASSERT_NE(mainFib, nullptr);
    fctx.mainFiber = mainFib;
    void* childFib1 = KB::InvokeCreateFiber(0U, std::bit_cast<void*>(&TestFiberProc), &fctx).value_or(nullptr);
    ASSERT_NE(childFib1, nullptr);
    EXPECT_TRUE(KB::InvokeSwitchToFiber(childFib1).has_value());
    EXPECT_EQ(fctx.counter, 107U);
    EXPECT_TRUE(KB::InvokeDeleteFiber(childFib1).has_value());

    void* childFib2 = KB::InvokeCreateFiberEx(0U, 0U, FIBER_FLAG_FLOAT_SWITCH, std::bit_cast<void*>(&TestFiberProc), &fctx).value_or(nullptr);
    ASSERT_NE(childFib2, nullptr);
    EXPECT_TRUE(KB::InvokeSwitchToFiber(childFib2).has_value());
    EXPECT_EQ(fctx.counter, 207U);
    EXPECT_TRUE(KB::InvokeDeleteFiber(childFib2).has_value());
    EXPECT_NE(KB::InvokeConvertFiberToThread().value_or(0), 0);

    void* mainFib2 = KB::InvokeConvertThreadToFiber(nullptr).value_or(nullptr);
    ASSERT_NE(mainFib2, nullptr);
    EXPECT_NE(KB::InvokeConvertFiberToThread().value_or(0), 0);

    // E. TimerQueue full lifecycle
    HANDLE hTq = KB::InvokeCreateTimerQueue().value_or(nullptr);
    ASSERT_NE(hTq, nullptr);
    std::atomic<std::uint32_t> tqHits{ 0U };
    HANDLE hTqt = nullptr;
    ASSERT_NE(KB::InvokeCreateTimerQueueTimer(&hTqt, hTq, std::bit_cast<void*>(&TestTimerQueueCallback), &tqHits, 1U, 0U, WT_EXECUTEONLYONCE).value_or(0), 0);
    EXPECT_NE(KB::InvokeChangeTimerQueueTimer(hTq, hTqt, 5U, 0U).value_or(0), 0);
    EXPECT_NE(KB::InvokeDeleteTimerQueueTimer(hTq, hTqt, INVALID_HANDLE_VALUE).value_or(0), 0);
    EXPECT_NE(KB::InvokeDeleteTimerQueueEx(hTq, INVALID_HANDLE_VALUE).value_or(0), 0);

    HANDLE hTq2 = KB::InvokeCreateTimerQueue().value_or(nullptr);
    ASSERT_NE(hTq2, nullptr);
    EXPECT_NE(KB::InvokeDeleteTimerQueue(hTq2).value_or(0), 0);

    // F. Named Ex Event / Mutex / Semaphore / WaitableTimer open & close
    const std::string tagA = "Local\\CbntKbSync_" + std::to_string(::GetCurrentProcessId());
    const std::wstring tagW = L"Local\\CbntKbSyncW_" + std::to_wstring(::GetCurrentProcessId());

    HANDLE hEvA = KB::InvokeCreateEventExA(nullptr, (tagA + "_ev").c_str(), CREATE_EVENT_MANUAL_RESET, EVENT_ALL_ACCESS).value_or(nullptr);
    ASSERT_NE(hEvA, nullptr);
    HANDLE hEvAOpen = KB::InvokeOpenEventA(EVENT_MODIFY_STATE | SYNCHRONIZE, 0, (tagA + "_ev").c_str()).value_or(nullptr);
    ASSERT_NE(hEvAOpen, nullptr);
    ::CloseHandle(hEvAOpen);
    ::CloseHandle(hEvA);

    HANDLE hEvW = KB::InvokeCreateEventExW(nullptr, (tagW + L"_ev").c_str(), CREATE_EVENT_INITIAL_SET, EVENT_ALL_ACCESS).value_or(nullptr);
    ASSERT_NE(hEvW, nullptr);
    HANDLE hEvWOpen = KB::InvokeOpenEventW(SYNCHRONIZE, 0, (tagW + L"_ev").c_str()).value_or(nullptr);
    ASSERT_NE(hEvWOpen, nullptr);
    EXPECT_EQ(::WaitForSingleObject(hEvWOpen, 0U), WAIT_OBJECT_0);
    ::CloseHandle(hEvWOpen);
    ::CloseHandle(hEvW);

    HANDLE hMxA = KB::InvokeCreateMutexA(nullptr, 0, (tagA + "_mx1").c_str()).value_or(nullptr);
    ASSERT_NE(hMxA, nullptr);
    ::CloseHandle(hMxA);
    HANDLE hMxExA = KB::InvokeCreateMutexExA(nullptr, (tagA + "_mx2").c_str(), 0U, MUTEX_ALL_ACCESS).value_or(nullptr);
    ASSERT_NE(hMxExA, nullptr);
    ::CloseHandle(hMxExA);
    HANDLE hMxExW = KB::InvokeCreateMutexExW(nullptr, (tagW + L"_mx").c_str(), 0U, MUTEX_ALL_ACCESS).value_or(nullptr);
    ASSERT_NE(hMxExW, nullptr);
    HANDLE hMxOpen = KB::InvokeOpenMutexW(SYNCHRONIZE, 0, (tagW + L"_mx").c_str()).value_or(nullptr);
    ASSERT_NE(hMxOpen, nullptr);
    ::CloseHandle(hMxOpen);
    ::CloseHandle(hMxExW);

    HANDLE hSemW = KB::InvokeCreateSemaphoreExW(nullptr, 1, 2, (tagW + L"_sem").c_str(), 0U, SEMAPHORE_ALL_ACCESS).value_or(nullptr);
    ASSERT_NE(hSemW, nullptr);
    HANDLE hSemOpen = KB::InvokeOpenSemaphoreW(SYNCHRONIZE, 0, (tagW + L"_sem").c_str()).value_or(nullptr);
    ASSERT_NE(hSemOpen, nullptr);
    ::CloseHandle(hSemOpen);
    ::CloseHandle(hSemW);

    HANDLE hWt = KB::InvokeCreateWaitableTimerExW(nullptr, (tagW + L"_wt").c_str(), CREATE_WAITABLE_TIMER_MANUAL_RESET, TIMER_ALL_ACCESS).value_or(nullptr);
    ASSERT_NE(hWt, nullptr);
    HANDLE hWtOpen = KB::InvokeOpenWaitableTimerW(TIMER_MODIFY_STATE | SYNCHRONIZE, 0, (tagW + L"_wt").c_str()).value_or(nullptr);
    ASSERT_NE(hWtOpen, nullptr);
    LARGE_INTEGER due{};
    due.QuadPart = -10000000LL;
    EXPECT_NE(KB::InvokeSetWaitableTimerEx(hWt, &due, 0, nullptr, nullptr, nullptr, 0U).value_or(0), 0);
    EXPECT_NE(KB::InvokeCancelWaitableTimer(hWt).value_or(0), 0);
    ::CloseHandle(hWtOpen);
    ::CloseHandle(hWt);

    // G. Threadpool CleanupGroup + ThreadpoolIo + InitOnce + FLS
    PTP_CLEANUP_GROUP cg = KB::InvokeCreateThreadpoolCleanupGroup().value_or(nullptr);
    ASSERT_NE(cg, nullptr);
    EXPECT_TRUE(KB::InvokeCloseThreadpoolCleanupGroupMembers(cg, FALSE, nullptr).has_value());
    EXPECT_TRUE(KB::InvokeCloseThreadpoolCleanupGroup(cg).has_value());

    Fix::ScopedTempDir ovDir(L"cbnt_tpio");
    ASSERT_TRUE(ovDir.Valid());
    Fix::ScopedTempFile ovFile(ovDir, L"cbnt_tpio.bin", "CBNT");
    ASSERT_TRUE(ovFile.Valid());
    HANDLE hOv = ::CreateFileW(ovFile.Path().c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
    if (hOv != INVALID_HANDLE_VALUE)
    {
        PTP_IO tpIo = KB::InvokeCreateThreadpoolIo(hOv, std::bit_cast<void*>(&TestTpIoCallback), nullptr, nullptr).value_or(nullptr);
        ASSERT_NE(tpIo, nullptr);
        EXPECT_TRUE(KB::InvokeStartThreadpoolIo(tpIo).has_value());
        EXPECT_TRUE(KB::InvokeCancelThreadpoolIo(tpIo).has_value());
        EXPECT_TRUE(KB::InvokeWaitForThreadpoolIoCallbacks(tpIo, TRUE).has_value());
        EXPECT_TRUE(KB::InvokeCloseThreadpoolIo(tpIo).has_value());
        ::CloseHandle(hOv);
    }

    INIT_ONCE io1{};
    EXPECT_TRUE(KB::InvokeInitOnceInitialize(&io1).has_value());
    std::int32_t pending = 0;
    void* ioCtx = nullptr;
    ASSERT_NE(KB::InvokeInitOnceBeginInitialize(&io1, 0U, &pending, &ioCtx).value_or(0), 0);
    EXPECT_NE(pending, 0);
    int marker = 123;
    ASSERT_NE(KB::InvokeInitOnceComplete(&io1, 0U, &marker).value_or(0), 0);
    INIT_ONCE io2 = INIT_ONCE_STATIC_INIT;
    void* ioCtx2 = nullptr;
    EXPECT_NE(KB::InvokeInitOnceExecuteOnce(&io2, std::bit_cast<void*>(&TestInitOnceCallback), &marker, &ioCtx2).value_or(0), 0);
    EXPECT_EQ(ioCtx2, &marker);

    const std::uint32_t flsIdx = KB::InvokeFlsAlloc(nullptr).value_or(FLS_OUT_OF_INDEXES);
    ASSERT_NE(flsIdx, FLS_OUT_OF_INDEXES);
    EXPECT_NE(KB::InvokeFlsSetValue(flsIdx, &marker).value_or(0), 0);
    EXPECT_EQ(KB::InvokeFlsGetValue(flsIdx).value_or(nullptr), &marker);
    CbNt::Testing::ExpectValNe(KB::InvokeFlsGetValue2(flsIdx), 0ULL, "InvokeFlsGetValue2");
    EXPECT_NE(KB::InvokeFlsFree(flsIdx).value_or(0), 0);
}

// ============================================================================
// 2. PathCch, UNC, File/Dir/Volume/Disk, Streams, HardLinks, NamedPipe & Notify
// ============================================================================
TEST(Func_CapKernelBase, PathCchFileDirVolumeDiskNamedPipeAndChangeNotif)
{
    // A. PathAllocCanonicalize / PathAllocCombine / PathIsUNC*
    wchar_t* canonOut = nullptr;
    ASSERT_EQ(KB::InvokePathAllocCanonicalize(L"C:\\Alpha\\..\\Beta\\file.txt", 0U, &canonOut).value_or(-1), S_OK);
    ASSERT_NE(canonOut, nullptr);
    EXPECT_EQ(std::wstring(canonOut), L"C:\\Beta\\file.txt");
    ::LocalFree(canonOut);

    wchar_t* combOut = nullptr;
    ASSERT_EQ(KB::InvokePathAllocCombine(L"C:\\Root", L"Sub\\item.dat", 0U, &combOut).value_or(-1), S_OK);
    ASSERT_NE(combOut, nullptr);
    EXPECT_EQ(std::wstring(combOut), L"C:\\Root\\Sub\\item.dat");
    ::LocalFree(combOut);

    EXPECT_NE(KB::InvokePathIsUNCA("\\\\srv\\share\\a").value_or(0), 0);
    EXPECT_EQ(KB::InvokePathIsUNCA("C:\\local").value_or(1), 0);
    EXPECT_NE(KB::InvokePathIsUNCW(L"\\\\srv\\share\\a").value_or(0), 0);
    const wchar_t* uncSrv = nullptr;
    EXPECT_NE(KB::InvokePathIsUNCEx(L"\\\\srv\\share", &uncSrv).value_or(0), 0);
    EXPECT_NE(KB::InvokePathIsUNCServerA("\\\\srv").value_or(0), 0);
    EXPECT_NE(KB::InvokePathIsUNCServerW(L"\\\\srv").value_or(0), 0);
    EXPECT_NE(KB::InvokePathIsUNCServerShareA("\\\\srv\\share").value_or(0), 0);
    EXPECT_NE(KB::InvokePathIsUNCServerShareW(L"\\\\srv\\share").value_or(0), 0);

    // B. Dir, File, HardLink, CopyFile2, MoveFileExW, FindFirstFileEx, Streams, Links, ChangeNotif
    Fix::ScopedTempDir td(L"cbnt_kb_fs");
    ASSERT_TRUE(td.Valid());
    const std::wstring dirW = td.Path();
    std::string dirA(dirW.size(), '\0');
    for (std::size_t i = 0U; i < dirW.size(); ++i) dirA[i] = static_cast<char>(dirW[i]);

    const std::string subA = dirA + "\\subA";
    EXPECT_NE(KB::InvokeCreateDirectoryA(subA.c_str(), nullptr).value_or(0), 0);
    ::RemoveDirectoryA(subA.c_str());

    const std::wstring srcW = dirW + L"\\src.bin";
    const std::wstring cpyW = dirW + L"\\cpy.bin";
    const std::wstring movW = dirW + L"\\mov.bin";
    const std::wstring lnkW = dirW + L"\\lnk.bin";
    const std::string lnkA = dirA + "\\lnkA.bin";
    const std::string srcA = dirA + "\\src.bin";

    HANDLE hSrc = ::CreateFileW(srcW.c_str(), GENERIC_WRITE | GENERIC_READ, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    ASSERT_NE(hSrc, INVALID_HANDLE_VALUE);
    DWORD wr = 0U;
    EXPECT_NE(::WriteFile(hSrc, "CBNT_FS_DATA", 12U, &wr, nullptr), 0);
    ::CloseHandle(hSrc);

    EXPECT_EQ(KB::InvokeCopyFile2(srcW.c_str(), cpyW.c_str(), nullptr).value_or(-1), S_OK);
    EXPECT_NE(KB::InvokeMoveFileExW(cpyW.c_str(), movW.c_str(), MOVEFILE_REPLACE_EXISTING).value_or(0), 0);
    EXPECT_NE(KB::InvokeCreateHardLinkW(lnkW.c_str(), srcW.c_str(), nullptr).value_or(0), 0);
    EXPECT_NE(KB::InvokeCreateHardLinkA(lnkA.c_str(), srcA.c_str(), nullptr).value_or(0), 0);

    WIN32_FIND_DATAA fdA{};
    HANDLE hFfA = KB::InvokeFindFirstFileExA((dirA + "\\*").c_str(), FindExInfoBasic, &fdA, FindExSearchNameMatch, nullptr, 0U).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hFfA, INVALID_HANDLE_VALUE);
    ::FindClose(hFfA);

    WIN32_FIND_DATAW fdW{};
    HANDLE hFfW = KB::InvokeFindFirstFileExW((dirW + L"\\*").c_str(), FindExInfoBasic, &fdW, FindExSearchNameMatch, nullptr, 0U).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hFfW, INVALID_HANDLE_VALUE);
    ::FindClose(hFfW);

    WIN32_FIND_STREAM_DATA fsd{};
    HANDLE hFs = KB::InvokeFindFirstStreamW(srcW.c_str(), FindStreamInfoStandard, &fsd, 0U).value_or(INVALID_HANDLE_VALUE);
    if (hFs != INVALID_HANDLE_VALUE)
    {
        CbNt::Testing::ExpectValEq(KB::InvokeFindNextStreamW(hFs, &fsd), 0ULL, "InvokeFindNextStreamW");
        ::FindClose(hFs);
    }

    std::uint32_t linkLen = MAX_PATH;
    std::array<wchar_t, MAX_PATH> linkNameBuf{};
    HANDLE hFn = KB::InvokeFindFirstFileNameW(srcW.c_str(), 0U, &linkLen, linkNameBuf.data()).value_or(INVALID_HANDLE_VALUE);
    if (hFn != INVALID_HANDLE_VALUE)
    {
        linkLen = MAX_PATH;
        CbNt::Testing::ExpectBoolTrue(KB::InvokeFindNextFileNameW(hFn, &linkLen, linkNameBuf.data()), "InvokeFindNextFileNameW");
        ::FindClose(hFn);
    }

    HANDLE hChgA = KB::InvokeFindFirstChangeNotificationA(dirA.c_str(), 0, FILE_NOTIFY_CHANGE_FILE_NAME).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hChgA, INVALID_HANDLE_VALUE);
    EXPECT_NE(KB::InvokeFindNextChangeNotification(hChgA).value_or(0), 0);
    EXPECT_NE(KB::InvokeFindCloseChangeNotification(hChgA).value_or(0), 0);

    HANDLE hChgW = KB::InvokeFindFirstChangeNotificationW(dirW.c_str(), 0, FILE_NOTIFY_CHANGE_FILE_NAME).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hChgW, INVALID_HANDLE_VALUE);
    EXPECT_NE(KB::InvokeFindCloseChangeNotification(hChgW).value_or(0), 0);

    // Optional Win11 24H2+ APIs (CreateDirectory2A/W, DeleteFile2A/W, CreateFile3)
    if (const auto hD2 = KB::InvokeCreateDirectory2W((dirW + L"\\d2w").c_str(), 0U, 0U, 0U, nullptr); hD2.has_value() && *hD2 != INVALID_HANDLE_VALUE && *hD2 != nullptr)
    {
        ::CloseHandle(*hD2);
        ::RemoveDirectoryW((dirW + L"\\d2w").c_str());
    }
    CbNt::Testing::ExpectBoolTrue(KB::InvokeDeleteFile2W(movW.c_str(), 0U), "InvokeDeleteFile2W");
    ::DeleteFileW(movW.c_str());
    ::DeleteFileW(lnkW.c_str());
    ::DeleteFileA(lnkA.c_str());
    ::DeleteFileW(srcW.c_str());

    // C. Volume & Disk queries (A/W/ByHandle/Enum)
    std::uint32_t spc = 0U, bps = 0U, fc = 0U, tc = 0U;
    EXPECT_NE(KB::InvokeGetDiskFreeSpaceA("C:\\", &spc, &bps, &fc, &tc).value_or(0), 0);
    EXPECT_GT(bps, 0U);
    EXPECT_NE(KB::InvokeGetDiskFreeSpaceW(L"C:\\", &spc, &bps, &fc, &tc).value_or(0), 0);
    ULARGE_INTEGER avail{}, tot{}, totFree{};
    EXPECT_NE(KB::InvokeGetDiskFreeSpaceExA("C:\\", &avail, &tot, &totFree).value_or(0), 0);
    EXPECT_GT(tot.QuadPart, 0ULL);
    EXPECT_NE(KB::InvokeGetDiskFreeSpaceExW(L"C:\\", &avail, &tot, &totFree).value_or(0), 0);

    std::array<char, 64> volNameA{}, fsNameA{};
    std::uint32_t serial = 0U, maxComp = 0U, fsFlags = 0U;
    EXPECT_NE(KB::InvokeGetVolumeInformationA("C:\\", volNameA.data(), 64U, &serial, &maxComp, &fsFlags, fsNameA.data(), 64U).value_or(0), 0);
    std::array<wchar_t, 64> volNameW{}, fsNameW{};
    EXPECT_NE(KB::InvokeGetVolumeInformationW(L"C:\\", volNameW.data(), 64U, &serial, &maxComp, &fsFlags, fsNameW.data(), 64U).value_or(0), 0);
    EXPECT_EQ(KB::InvokeGetDriveTypeA("C:\\").value_or(0U), static_cast<std::uint32_t>(DRIVE_FIXED));
    EXPECT_EQ(KB::InvokeGetDriveTypeW(L"C:\\").value_or(0U), static_cast<std::uint32_t>(DRIVE_FIXED));
    std::array<wchar_t, 256> drvStrs{};
    EXPECT_GT(KB::InvokeGetLogicalDriveStringsW(256U, drvStrs.data()).value_or(0U), 0U);

    std::array<wchar_t, MAX_PATH> volPath{};
    EXPECT_NE(KB::InvokeGetVolumePathNameW(dirW.c_str(), volPath.data(), MAX_PATH).value_or(0), 0);
    std::array<wchar_t, MAX_PATH> volGuid{};
    if (KB::InvokeGetVolumeNameForVolumeMountPointW(volPath.data(), volGuid.data(), MAX_PATH).value_or(0) != 0)
    {
        std::array<wchar_t, MAX_PATH> pathNames{};
        std::uint32_t retLen = 0U;
        EXPECT_NE(KB::InvokeGetVolumePathNamesForVolumeNameW(volGuid.data(), pathNames.data(), MAX_PATH, &retLen).value_or(0), 0);
    }

    std::array<wchar_t, MAX_PATH> enumVol{};
    HANDLE hFv = KB::InvokeFindFirstVolumeW(enumVol.data(), MAX_PATH).value_or(INVALID_HANDLE_VALUE);
    if (hFv != INVALID_HANDLE_VALUE)
    {
        CbNt::Testing::ExpectBoolTrue(KB::InvokeFindNextVolumeW(hFv, enumVol.data(), MAX_PATH), "InvokeFindNextVolumeW");
        EXPECT_NE(KB::InvokeFindVolumeClose(hFv).value_or(0), 0);
    }

    HANDLE hDir = ::CreateFileW(dirW.c_str(), FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    if (hDir != INVALID_HANDLE_VALUE)
    {
        EXPECT_NE(KB::InvokeGetVolumeInformationByHandleW(hDir, volNameW.data(), 64U, &serial, &maxComp, &fsFlags, fsNameW.data(), 64U).value_or(0), 0);
        ::CloseHandle(hDir);
    }

    // D. Duplex NamedPipe round-trip (Create, Connect, Wait, Info, State, Peek, Transact, Disconnect)
    const std::wstring pipeName = L"\\\\.\\pipe\\cbnt_kb_pipe_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(::GetTickCount64());
    HANDLE hSrv = KB::InvokeCreateNamedPipeW(pipeName.c_str(), PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED, PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT, 1U, 512U, 512U, 1000U, nullptr).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hSrv, INVALID_HANDLE_VALUE);
    std::uint32_t pFlags = 0U, pOut = 0U, pIn = 0U, pMax = 0U;
    EXPECT_NE(KB::InvokeGetNamedPipeInfo(hSrv, &pFlags, &pOut, &pIn, &pMax).value_or(0), 0);

    HANDLE hEvConn = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
    OVERLAPPED ovConn{};
    ovConn.hEvent = hEvConn;
    CbNt::Testing::ExpectValEq(KB::InvokeConnectNamedPipe(hSrv, &ovConn), 0ULL, "InvokeConnectNamedPipe");
    EXPECT_NE(KB::InvokeWaitNamedPipeW(pipeName.c_str(), 1000U).value_or(0), 0);

    HANDLE hCli = ::CreateFileW(pipeName.c_str(), GENERIC_READ | GENERIC_WRITE, 0U, nullptr, OPEN_EXISTING, 0U, nullptr);
    ASSERT_NE(hCli, INVALID_HANDLE_VALUE);
    ::WaitForSingleObject(hEvConn, 2000U);

    std::uint32_t cliMode = PIPE_READMODE_MESSAGE;
    EXPECT_NE(KB::InvokeSetNamedPipeHandleState(hCli, &cliMode, nullptr, nullptr).value_or(0), 0);
    std::uint32_t st = 0U, inst = 0U;
    EXPECT_NE(KB::InvokeGetNamedPipeHandleStateW(hCli, &st, &inst, nullptr, nullptr, nullptr, 0U).value_or(0), 0);

    std::thread srvEcho([hSrv]()
    {
        std::array<char, 64> req{};
        DWORD nRead = 0U;
        if (::ReadFile(hSrv, req.data(), static_cast<DWORD>(req.size()), &nRead, nullptr) != 0 && nRead > 0U)
        {
            DWORD nWr = 0U;
            ::WriteFile(hSrv, req.data(), nRead, &nWr, nullptr);
        }
    });

    char txIn[8] = "PING_KB";
    std::array<char, 32> txOut{};
    std::uint32_t txRead = 0U;
    EXPECT_NE(KB::InvokeTransactNamedPipe(hCli, txIn, 7U, txOut.data(), static_cast<std::uint32_t>(txOut.size()), &txRead, nullptr).value_or(0), 0);
    EXPECT_EQ(txRead, 7U);
    EXPECT_EQ(std::memcmp(txOut.data(), "PING_KB", 7U), 0);
    srvEcho.join();

    std::uint32_t pkAvail = 0U;
    EXPECT_NE(KB::InvokePeekNamedPipe(hCli, nullptr, 0U, nullptr, &pkAvail, nullptr).value_or(0), 0);
    ::CloseHandle(hCli);
    EXPECT_NE(KB::InvokeDisconnectNamedPipe(hSrv).value_or(0), 0);
    ::CloseHandle(hEvConn);
    ::CloseHandle(hSrv);
}

// ============================================================================
// 3. Memory, XState, NUMA, Firmware, ActCtx, PrivateNs, WER, AppPolicy, ETW, Data
// ============================================================================
TEST(Func_CapKernelBase, MemoryXStateNumaFirmwareActCtxPrivateNsWerAppPolicyEtwAndData)
{
    // A. Pointer encoding, LUID, RemoteDebugger, DeviceDrivers, FirmwareTables, PhysicalMem, NUMA, XState
    int target = 99;
    void* enc = KB::InvokeEncodePointer(&target).value_or(nullptr);
    EXPECT_EQ(KB::InvokeDecodePointer(enc).value_or(nullptr), &target);
    void* sysEnc = KB::InvokeEncodeSystemPointer(&target).value_or(nullptr);
    EXPECT_EQ(KB::InvokeDecodeSystemPointer(sysEnc).value_or(nullptr), &target);
    void* remEnc = nullptr;
    void* remDec = nullptr;
    if (KB::InvokeEncodeRemotePointer(::GetCurrentProcess(), &target, &remEnc).value_or(-1) == S_OK)
    {
        EXPECT_EQ(KB::InvokeDecodeRemotePointer(::GetCurrentProcess(), remEnc, &remDec).value_or(-1), S_OK);
        EXPECT_EQ(remDec, &target);
    }

    LUID luid1{}, luid2{};
    ASSERT_NE(KB::InvokeAllocateLocallyUniqueId(&luid1).value_or(0), 0);
    ASSERT_NE(KB::InvokeAllocateLocallyUniqueId(&luid2).value_or(0), 0);
    EXPECT_TRUE(luid1.LowPart != luid2.LowPart || luid1.HighPart != luid2.HighPart);

    std::int32_t dbgPres = -1;
    EXPECT_NE(KB::InvokeCheckRemoteDebuggerPresent(::GetCurrentProcess(), &dbgPres).value_or(0), 0);

    std::array<void*, 64> drvBases{};
    std::uint32_t drvNeeded = 0U;
    EXPECT_NE(KB::InvokeEnumDeviceDrivers(drvBases.data(), static_cast<std::uint32_t>(drvBases.size() * sizeof(void*)), &drvNeeded).value_or(0), 0);
    EXPECT_GT(drvNeeded, 0U);

    constexpr std::uint32_t kRsmb = 0x52534D42U; // 'RSMB'
    const std::uint32_t fwSz = KB::InvokeEnumSystemFirmwareTables(kRsmb, nullptr, 0U).value_or(0U);
    if (fwSz >= 4U)
    {
        std::vector<std::uint32_t> fwIds(fwSz / 4U);
        EXPECT_EQ(KB::InvokeEnumSystemFirmwareTables(kRsmb, fwIds.data(), fwSz).value_or(0U), fwSz);
        EXPECT_GT(KB::InvokeGetSystemFirmwareTable(kRsmb, fwIds[0], nullptr, 0U).value_or(0U), 0U);
    }

    std::uint64_t physKb = 0ULL;
    CbNt::Testing::ExpectBoolTrue(KB::InvokeGetPhysicallyInstalledSystemMemory(&physKb), "InvokeGetPhysicallyInstalledSystemMemory");
    std::uint32_t memErrCaps = 0U;
    EXPECT_NE(KB::InvokeGetMemoryErrorHandlingCapabilities(&memErrCaps).value_or(0), 0);

    std::uint32_t highNode = 0U;
    EXPECT_NE(KB::InvokeGetNumaHighestNodeNumber(&highNode).value_or(0), 0);
    GROUP_AFFINITY ga{};
    EXPECT_NE(KB::InvokeGetNumaNodeProcessorMaskEx(0U, &ga).value_or(0), 0);
    std::uint16_t reqMasks = 0U;
    CbNt::Testing::ExpectBoolTrue(KB::InvokeGetNumaNodeProcessorMask2(0U, &ga, 1U, &reqMasks), "InvokeGetNumaNodeProcessorMask2");
    std::uint16_t proxNode = 0U;
    CbNt::Testing::ExpectBoolTrue(KB::InvokeGetNumaProximityNodeEx(0U, &proxNode), "InvokeGetNumaProximityNodeEx");

    const std::uint64_t xMask = KB::InvokeGetEnabledXStateFeatures().value_or(0ULL);
    EXPECT_GT(xMask, 0ULL);
    CbNt::Testing::ExpectValNe(KB::InvokeGetThreadEnabledXStateFeatures(), 0ULL, "InvokeGetThreadEnabledXStateFeatures");
    std::uint32_t ctxLen = 0U;
    CbNt::Testing::ExpectValEq(KB::InvokeInitializeContext(nullptr, CONTEXT_ALL, nullptr, &ctxLen), 0ULL, "InvokeInitializeContext");
    if (ctxLen > 0U)
    {
        std::vector<std::uint8_t> ctxBuf(ctxLen + 64U);
        void* pCtxRaw = nullptr;
        if (KB::InvokeInitializeContext(ctxBuf.data(), CONTEXT_ALL, &pCtxRaw, &ctxLen).value_or(0) != 0 && pCtxRaw != nullptr)
        {
            auto* pCtx = static_cast<PCONTEXT>(pCtxRaw);
            std::uint64_t gotMask = 0ULL;
            CbNt::Testing::ExpectBoolTrue(KB::InvokeGetXStateFeaturesMask(pCtx, &gotMask), "InvokeGetXStateFeaturesMask");
            std::uint32_t featLen = 0U;
            CbNt::Testing::ExpectValNe(KB::InvokeLocateXStateFeature(pCtx, 0U, &featLen), 0ULL, "InvokeLocateXStateFeature");
        }
        std::uint32_t ctxLen2 = static_cast<std::uint32_t>(ctxBuf.size());
        void* pCtx2 = nullptr;
        CbNt::Testing::ExpectBoolTrue(KB::InvokeInitializeContext2(ctxBuf.data(), CONTEXT_ALL, &pCtx2, &ctxLen2, 0ULL), "InvokeInitializeContext2");
    }

    // B. Memory notification, VirtualMemory offer/reclaim/discard/prefetch, NonTemporal, Heap, ProcessMemoryInfo, PageFiles
    HANDLE hMemNotif = KB::InvokeCreateMemoryResourceNotification(LowMemoryResourceNotification).value_or(nullptr);
    ASSERT_NE(hMemNotif, nullptr);
    std::int32_t lowMemState = -1;
    EXPECT_NE(KB::InvokeQueryMemoryResourceNotification(hMemNotif, &lowMemState).value_or(0), 0);
    ::CloseHandle(hMemNotif);

    void* vm = ::VirtualAlloc(nullptr, 4096U, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    ASSERT_NE(vm, nullptr);
    std::array<std::uint8_t, 64> ntSrc{};
    ntSrc.fill(0x5AU);
    if (const auto rNt = KB::InvokeCopyMemoryNonTemporal(vm, ntSrc.data(), ntSrc.size()); rNt.has_value())
    {
        EXPECT_EQ(std::memcmp(vm, ntSrc.data(), ntSrc.size()), 0);
    }
    else
    {
#if defined(_WIN64)
        ADD_FAILURE() << "CopyMemoryNonTemporal must exist on x64";
#endif
    }
    WIN32_MEMORY_RANGE_ENTRY mr{ vm, 4096U };
    EXPECT_NE(KB::InvokePrefetchVirtualMemory(::GetCurrentProcess(), 1U, &mr, 0U).value_or(0), 0);
    EXPECT_EQ(KB::InvokeOfferVirtualMemory(vm, 4096U, VmOfferPriorityVeryLow).value_or(1U), 0U);
    CbNt::Testing::ExpectValIn(KB::InvokeReclaimVirtualMemory(vm, 4096U), { 0ULL, 170ULL }, "InvokeReclaimVirtualMemory");
    EXPECT_EQ(KB::InvokeDiscardVirtualMemory(vm, 4096U).value_or(1U), 0U);
    ::VirtualFree(vm, 0U, MEM_RELEASE);

    HGLOBAL hg = ::GlobalAlloc(GMEM_MOVEABLE, 32U);
    ASSERT_NE(hg, nullptr);
    HGLOBAL hg2 = KB::InvokeGlobalReAlloc(hg, 64U, GMEM_MOVEABLE).value_or(nullptr);
    ASSERT_NE(hg2, nullptr);
    void* gp = ::GlobalLock(hg2);
    ASSERT_NE(gp, nullptr);
    EXPECT_EQ(KB::InvokeGlobalUnlock(hg2).value_or(1), 0);
    ::GlobalFree(hg2);

    HANDLE privHeap = ::HeapCreate(0U, 4096U, 0U);
    ASSERT_NE(privHeap, nullptr);
    EXPECT_NE(KB::InvokeHeapValidate(privHeap, 0U, nullptr).value_or(0), 0);
    { ::SetLastError(0U); const auto hc = KB::InvokeHeapCompact(privHeap, 0U); ASSERT_TRUE(hc.has_value()) << "InvokeHeapCompact"; EXPECT_TRUE(*hc != 0U || ::GetLastError() == 0U); EXPECT_EQ(*hc & 7U, 0U); }
    PROCESS_HEAP_ENTRY phe{};
    CbNt::Testing::ExpectBoolFlag(KB::InvokeHeapWalk(privHeap, &phe), "InvokeHeapWalk");
    EXPECT_NE(KB::InvokeHeapDestroy(privHeap).value_or(0), 0);

    std::array<std::uint8_t, 128> pmcBuf{};
    const std::uint32_t pmcSize = (sizeof(void*) == 8U) ? 72U : 40U;
    std::memcpy(pmcBuf.data(), &pmcSize, sizeof(pmcSize));
    EXPECT_NE(KB::InvokeGetProcessMemoryInfo(::GetCurrentProcess(), pmcBuf.data(), pmcSize).value_or(0), 0);
    std::uint32_t pfCntA = 0U, pfCntW = 0U;
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumPageFilesA(std::bit_cast<void*>(&PageFileEnumProcA), &pfCntA), "InvokeEnumPageFilesA");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumPageFilesW(std::bit_cast<void*>(&PageFileEnumProcW), &pfCntW), "InvokeEnumPageFilesW");

    // C. Activation Context + PrivateNamespace + WER + AppPolicy + ETW + Quirk + Data exports
    Fix::ScopedTempDir manDir(L"cbnt_kb_ac");
    ASSERT_TRUE(manDir.Valid());
    const std::string xml = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>"
                            "<assembly xmlns=\"urn:schemas-microsoft-com:asm.v1\" manifestVersion=\"1.0\">"
                            "<assemblyIdentity version=\"1.0.0.0\" name=\"CBNT.Test\" type=\"win32\"/>"
                            "</assembly>";
    Fix::ScopedTempFile manFile(manDir, L"cbnt_actctx.manifest", xml);
    ASSERT_TRUE(manFile.Valid());
    ACTCTXW ac{};
    ac.cbSize = sizeof(ac);
    ac.lpSource = manFile.Path().c_str();
    HANDLE hAct = KB::InvokeCreateActCtxW(&ac).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hAct, INVALID_HANDLE_VALUE);
    EXPECT_TRUE(KB::InvokeAddRefActCtx(hAct).has_value());
    std::uintptr_t actCookie = 0U;
    ASSERT_NE(KB::InvokeActivateActCtx(hAct, &actCookie).value_or(0), 0);
    HANDLE curAct = nullptr;
    EXPECT_NE(KB::InvokeGetCurrentActCtx(&curAct).value_or(0), 0);
    if (curAct != nullptr) static_cast<void>(KB::InvokeReleaseActCtx(curAct));
    ACTIVATION_CONTEXT_BASIC_INFORMATION acbi{};
    std::size_t acWritten = 0U;
    EXPECT_NE(KB::InvokeQueryActCtxW(0U, hAct, nullptr, ActivationContextBasicInformation, &acbi, sizeof(acbi), &acWritten).value_or(0), 0);
    EXPECT_NE(KB::InvokeDeactivateActCtx(0U, actCookie).value_or(0), 0);
    EXPECT_NE(KB::InvokeZombifyActCtx(hAct).value_or(0), 0);
    EXPECT_TRUE(KB::InvokeReleaseActCtx(hAct).has_value());
    EXPECT_TRUE(KB::InvokeReleaseActCtx(hAct).has_value());

    const std::wstring bdName = L"CbntBd_" + std::to_wstring(::GetCurrentProcessId());
    const std::wstring nsAlias = L"CbntNs_" + std::to_wstring(::GetCurrentProcessId());
    HANDLE hBd = KB::InvokeCreateBoundaryDescriptorW(bdName.c_str(), 0U).value_or(nullptr);
    ASSERT_NE(hBd, nullptr);
    SID_IDENTIFIER_AUTHORITY worldAuth = SECURITY_WORLD_SID_AUTHORITY;
    PSID worldSid = nullptr;
    if (::AllocateAndInitializeSid(&worldAuth, 1, SECURITY_WORLD_RID, 0, 0, 0, 0, 0, 0, 0, &worldSid) != 0)
    {
        if (KB::InvokeAddSIDToBoundaryDescriptor(&hBd, worldSid).value_or(0) != 0)
        {
            HANDLE hNs = KB::InvokeCreatePrivateNamespaceW(nullptr, hBd, nsAlias.c_str()).value_or(nullptr);
            if (hNs != nullptr)
            {
                HANDLE hNsOpen = KB::InvokeOpenPrivateNamespaceW(hBd, nsAlias.c_str()).value_or(nullptr);
                if (hNsOpen != nullptr)
                {
                    CbNt::Testing::ExpectBoolFlag(KB::InvokeClosePrivateNamespace(hNsOpen, 0U), "InvokeClosePrivateNamespace");
                }
                CbNt::Testing::ExpectBoolTrue(KB::InvokeClosePrivateNamespace(hNs, PRIVATE_NAMESPACE_FLAG_DESTROY), "InvokeClosePrivateNamespace");
            }
        }
        ::FreeSid(worldSid);
    }
    EXPECT_TRUE(KB::InvokeDeleteBoundaryDescriptor(hBd).has_value());

    std::uint32_t werFlags = 0U;
    EXPECT_EQ(KB::InvokeWerSetFlags(0U).value_or(-1), S_OK);
    EXPECT_EQ(KB::InvokeWerGetFlags(::GetCurrentProcess(), &werFlags).value_or(-1), S_OK);
    std::array<std::uint8_t, 64> werMem{};
    EXPECT_EQ(KB::InvokeWerRegisterMemoryBlock(werMem.data(), 64U).value_or(-1), S_OK);
    EXPECT_EQ(KB::InvokeWerUnregisterMemoryBlock(werMem.data()).value_or(-1), S_OK);
    EXPECT_EQ(KB::InvokeWerRegisterExcludedMemoryBlock(werMem.data(), 64U).value_or(-1), S_OK);
    EXPECT_EQ(KB::InvokeWerUnregisterExcludedMemoryBlock(werMem.data()).value_or(-1), S_OK);
    EXPECT_EQ(KB::InvokeWerRegisterFile(manFile.Path().c_str(), 2U /*WerRegFileTypeOther*/, 0U).value_or(-1), S_OK);
    EXPECT_EQ(KB::InvokeWerUnregisterFile(manFile.Path().c_str()).value_or(-1), S_OK);

    // All 8 AppPolicyGet* queries
    HANDLE pseudoTok = std::bit_cast<HANDLE>(static_cast<std::intptr_t>(-4));
    std::int32_t polVal = 0;
    EXPECT_EQ(KB::InvokeAppPolicyGetClrCompat(pseudoTok, &polVal).value_or(-1), ERROR_SUCCESS);
    EXPECT_EQ(KB::InvokeAppPolicyGetCreateFileAccess(pseudoTok, &polVal).value_or(-1), ERROR_SUCCESS);
    EXPECT_EQ(KB::InvokeAppPolicyGetLifecycleManagement(pseudoTok, &polVal).value_or(-1), ERROR_SUCCESS);
    EXPECT_EQ(KB::InvokeAppPolicyGetMediaFoundationCodecLoading(pseudoTok, &polVal).value_or(-1), ERROR_SUCCESS);
    EXPECT_EQ(KB::InvokeAppPolicyGetProcessTerminationMethod(pseudoTok, &polVal).value_or(-1), ERROR_SUCCESS);
    EXPECT_EQ(KB::InvokeAppPolicyGetShowDeveloperDiagnostic(pseudoTok, &polVal).value_or(-1), ERROR_SUCCESS);
    EXPECT_EQ(KB::InvokeAppPolicyGetThreadInitializationType(pseudoTok, &polVal).value_or(-1), ERROR_SUCCESS);
    EXPECT_EQ(KB::InvokeAppPolicyGetWindowingModel(pseudoTok, &polVal).value_or(-1), ERROR_SUCCESS);

    // ETW provider register/write/activity/unregister
    GUID etwProv{ 0x11223344U, 0x5566U, 0x7788U, { 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x01 } };
    std::uint64_t etwHnd = 0ULL;
    ASSERT_EQ(KB::InvokeEventRegister(&etwProv, nullptr, nullptr, &etwHnd).value_or(-1), 0);
    struct LocalEtwDesc { std::uint16_t id; std::uint8_t ver; std::uint8_t ch; std::uint8_t lvl; std::uint8_t op; std::uint16_t task; std::uint64_t kw; };
    LocalEtwDesc ed{ 1U, 0U, 0U, 4U, 0U, 0U, 0ULL };
    CbNt::Testing::ExpectValEq(KB::InvokeEventEnabled(etwHnd, &ed), 0ULL, "InvokeEventEnabled");
    CbNt::Testing::ExpectValEq(KB::InvokeEventProviderEnabled(etwHnd, 4U, 0ULL), 0ULL, "InvokeEventProviderEnabled");
    EXPECT_EQ(KB::InvokeEventWrite(etwHnd, &ed, 0U, nullptr).value_or(1U), 0U);
    EXPECT_EQ(KB::InvokeEventWriteEx(etwHnd, &ed, 0ULL, 0U, nullptr, nullptr, 0U, nullptr).value_or(1U), 0U);
    EXPECT_EQ(KB::InvokeEventWriteString(etwHnd, 4U, 0ULL, L"cbnt").value_or(1U), 0U);
    EXPECT_EQ(KB::InvokeEventWriteTransfer(etwHnd, &ed, nullptr, nullptr, 0U, nullptr).value_or(1U), 0U);
    GUID actGuid{};
    EXPECT_EQ(KB::InvokeEventActivityIdControl(3U /*CREATE_ID*/, &actGuid).value_or(-1), 0);
    EXPECT_EQ(KB::InvokeEventUnregister(etwHnd).value_or(1U), 0U);

    // Quirk, CommandLineToArgvW, BaseGetNamedObjectDirectory, HashData, KernelBaseGetGlobalData, Data exports, Build-26340 resolves
    CbNt::Testing::ExpectBoolTrue(KB::InvokeQuirkIsEnabled(1U), "InvokeQuirkIsEnabled");
    std::int32_t qEn = 0;
    CbNt::Testing::ExpectValEq(KB::InvokeQuirkIsEnabled2(1U, ::GetCurrentProcess(), &qEn), 0ULL, "InvokeQuirkIsEnabled2");
    CbNt::Testing::ExpectValEq(KB::InvokeQuirkIsEnabledForProcess(::GetCurrentProcess(), 1, &qEn), 0ULL, "InvokeQuirkIsEnabledForProcess");

    std::int32_t argc = 0;
    void* argv = KB::InvokeCommandLineToArgvW(L"prog.exe \"hello world\" 123", &argc).value_or(nullptr);
    ASSERT_NE(argv, nullptr);
    EXPECT_EQ(argc, 3);
    ::LocalFree(argv);

    void* namedObjDir = nullptr;
    EXPECT_EQ(KB::InvokeBaseGetNamedObjectDirectory(&namedObjDir).value_or(-1), 0);
    EXPECT_NE(namedObjDir, nullptr);

    std::array<std::uint8_t, 4> hdIn = { 1, 2, 3, 4 };
    std::array<std::uint8_t, 8> hdOut{};
    EXPECT_EQ(KB::InvokeHashData(hdIn.data(), 4U, hdOut.data(), 8U).value_or(-1), S_OK);
    EXPECT_NE(KB::InvokeKernelBaseGetGlobalData().value_or(nullptr), nullptr);
#if defined(_WIN64)
    EXPECT_TRUE(KB::Resolve_argcData().has_value());
    EXPECT_TRUE(KB::Resolve_wargvData().has_value());
#else
    static_cast<void>(KB::Resolve_argcData());
    static_cast<void>(KB::Resolve_wargvData());
#endif
    static_cast<void>(KB::ResolveGetApiSetModuleBaseName());
    static_cast<void>(KB::ResolveGetRuntimeAttestationReport());
    static_cast<void>(KB::ResolveGetStagedPackageOrigin2());
    static_cast<void>(KB::ResolveIsPackageFeatureSupported());
    static_cast<void>(KB::ResolveLogFeatureProcessUsage());
}

// ============================================================================
// 4. Time, NLS, Char, Compare, Locale, IDN, Enums & Child-Isolated Mutators
// ============================================================================
TEST(Func_CapKernelBase, TimeNlsCharCompareLocaleIdnEnumsAndChildIsolatedMutators)
{
    // A. Time & Performance Counters & MulDiv & VerSetConditionMask
    SYSTEMTIME st{};
    EXPECT_TRUE(KB::InvokeGetLocalTime(&st).has_value());
    EXPECT_GE(st.wYear, 2020U);
    FILETIME ft1{}, ft2{};
    EXPECT_TRUE(KB::InvokeGetSystemTimeAsFileTime(&ft1).has_value());
    EXPECT_TRUE(KB::InvokeGetSystemTimePreciseAsFileTime(&ft2).has_value());
    SYSTEMTIME stFromFt{};
    EXPECT_NE(KB::InvokeFileTimeToSystemTime(&ft1, &stFromFt).value_or(0), 0);
    FILETIME ftBack{};
    EXPECT_NE(KB::InvokeSystemTimeToFileTime(&stFromFt, &ftBack).value_or(0), 0);

    LARGE_INTEGER qpc{}, qpf{};
    EXPECT_NE(KB::InvokeQueryPerformanceCounter(&qpc).value_or(0U), 0U);
    EXPECT_NE(KB::InvokeQueryPerformanceFrequency(&qpf).value_or(0U), 0U);
    EXPECT_GT(qpf.QuadPart, 0LL);
    std::uint64_t auxOut = 0ULL, errOut = 0ULL;
    CbNt::Testing::ExpectHrErr(KB::InvokeConvertPerformanceCounterToAuxiliaryCounter(static_cast<std::uint64_t>(qpc.QuadPart), &auxOut, &errOut), "InvokeConvertPerformanceCounterToAuxiliaryCounter");
    CbNt::Testing::ExpectHrErr(KB::InvokeConvertAuxiliaryCounterToPerformanceCounter(auxOut, &auxOut, &errOut), "InvokeConvertAuxiliaryCounterToPerformanceCounter");

    EXPECT_EQ(KB::InvokeMulDiv(10, 6, 3).value_or(0), 20);
    EXPECT_NE(KB::InvokeVerSetConditionMask(0ULL, VER_MAJORVERSION, VER_GREATER_EQUAL).value_or(0ULL), 0ULL);

    // Additional pure local KernelBase queries (InternetTime, ESC, ServerContainer, CapabilitySids, NlsACP, time/_time64)
    std::array<char, 64> inetTimeA{};
    EXPECT_NE(KB::InvokeInternetTimeFromSystemTimeA(&st, 0U, inetTimeA.data(), static_cast<std::uint32_t>(inetTimeA.size())).value_or(0), 0);
    std::array<wchar_t, 64> inetTimeW{};
    EXPECT_NE(KB::InvokeInternetTimeFromSystemTimeW(&st, 0U, inetTimeW.data(), static_cast<std::uint32_t>(inetTimeW.size())).value_or(0), 0);
    CbNt::Testing::ExpectValEq(KB::InvokeIsInternetESCEnabled(), 0ULL, "InvokeIsInternetESCEnabled");
    CbNt::Testing::ExpectValEq(KB::InvokeWTSIsServerContainer(), 0ULL, "InvokeWTSIsServerContainer");
    CbNt::Testing::ExpectValNe(KB::InvokeNlsGetACPFromLocale(LOCALE_USER_DEFAULT, 0U), 0ULL, "InvokeNlsGetACPFromLocale");
    std::int64_t tNow = 0LL;
    EXPECT_GT(KB::Invoketime(&tNow).value_or(0LL), 0LL);
    EXPECT_GT(KB::Invoke_time64(&tNow).value_or(0LL), 0LL);
    void** grpSids = nullptr;
    void** capSids = nullptr;
    std::uint32_t grpCnt = 0U, capCnt = 0U;
    if (KB::InvokeDeriveCapabilitySidsFromName(L"internetClient", &grpSids, &grpCnt, &capSids, &capCnt).value_or(0) != 0)
    {
        for (std::uint32_t i = 0U; i < grpCnt; ++i) ::LocalFree(grpSids[i]);
        for (std::uint32_t i = 0U; i < capCnt; ++i) ::LocalFree(capSids[i]);
        ::LocalFree(grpSids);
        ::LocalFree(capSids);
    }

    // B. Char* A/W/Buff/Next/Prev
    char cBufA[8] = "AbCd";
    EXPECT_NE(KB::InvokeCharLowerA(cBufA).value_or(nullptr), nullptr);
    EXPECT_EQ(std::string(cBufA), "abcd");
    EXPECT_NE(KB::InvokeCharUpperA(cBufA).value_or(nullptr), nullptr);
    EXPECT_EQ(std::string(cBufA), "ABCD");
    EXPECT_EQ(KB::InvokeCharLowerBuffA(cBufA, 4U).value_or(0U), 4U);
    EXPECT_EQ(KB::InvokeCharUpperBuffA(cBufA, 4U).value_or(0U), 4U);
    EXPECT_EQ(KB::InvokeCharNextA(cBufA).value_or(nullptr), cBufA + 1);
    EXPECT_EQ(KB::InvokeCharPrevA(cBufA, cBufA + 1).value_or(nullptr), cBufA);
    EXPECT_EQ(KB::InvokeCharNextExA(CP_ACP, cBufA, 0U).value_or(nullptr), cBufA + 1);
    EXPECT_EQ(KB::InvokeCharPrevExA(CP_ACP, cBufA, cBufA + 1, 0U).value_or(nullptr), cBufA);

    wchar_t cBufW[8] = L"XyZw";
    EXPECT_NE(KB::InvokeCharLowerW(cBufW).value_or(nullptr), nullptr);
    EXPECT_EQ(std::wstring(cBufW), L"xyzw");
    EXPECT_NE(KB::InvokeCharUpperW(cBufW).value_or(nullptr), nullptr);
    EXPECT_EQ(std::wstring(cBufW), L"XYZW");
    EXPECT_EQ(KB::InvokeCharLowerBuffW(cBufW, 4U).value_or(0U), 4U);
    EXPECT_EQ(KB::InvokeCharUpperBuffW(cBufW, 4U).value_or(0U), 4U);
    EXPECT_EQ(KB::InvokeCharNextW(cBufW).value_or(nullptr), cBufW + 1);
    EXPECT_EQ(KB::InvokeCharPrevW(cBufW, cBufW + 1).value_or(nullptr), cBufW);

    // C. CompareString, ExpandEnvironmentStrings, FormatMessage, Locale, Fold/Normalize/IDN/StringType/LCMap
    EXPECT_EQ(KB::InvokeCompareStringA(LOCALE_INVARIANT, NORM_IGNORECASE, "cbnt", 4, "CBNT", 4).value_or(0), CSTR_EQUAL);
    EXPECT_EQ(KB::InvokeCompareStringW(LOCALE_INVARIANT, NORM_IGNORECASE, L"cbnt", 4, L"CBNT", 4).value_or(0), CSTR_EQUAL);
    EXPECT_EQ(KB::InvokeCompareStringEx(L"en-US", NORM_IGNORECASE, L"cbnt", 4, L"CBNT", 4, nullptr, nullptr, 0).value_or(0), CSTR_EQUAL);
    EXPECT_EQ(KB::InvokeCompareStringOrdinal(L"cbnt", 4, L"CBNT", 4, 1).value_or(0), CSTR_EQUAL);

    std::array<char, 256> envA{};
    EXPECT_GT(KB::InvokeExpandEnvironmentStringsA("%SystemRoot%", envA.data(), 256U).value_or(0U), 0U);
    std::array<wchar_t, 256> envW{};
    EXPECT_GT(KB::InvokeExpandEnvironmentStringsW(L"%SystemRoot%", envW.data(), 256U).value_or(0U), 0U);
    std::array<char, 256> msgA{};
    EXPECT_GT(KB::InvokeFormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, ERROR_ACCESS_DENIED, 0U, msgA.data(), 256U, nullptr).value_or(0U), 0U);
    std::array<wchar_t, 256> msgW{};
    EXPECT_GT(KB::InvokeFormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, ERROR_ACCESS_DENIED, 0U, msgW.data(), 256U, nullptr).value_or(0U), 0U);

    std::array<char, 64> locA{};
    EXPECT_GT(KB::InvokeGetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_SISO639LANGNAME, locA.data(), 64).value_or(0), 0);
    std::array<wchar_t, 64> locW{};
    EXPECT_GT(KB::InvokeGetLocaleInfoW(LOCALE_USER_DEFAULT, LOCALE_SISO639LANGNAME, locW.data(), 64).value_or(0), 0);
    EXPECT_GT(KB::InvokeGetLocaleInfoEx(L"en-US", LOCALE_SISO639LANGNAME, locW.data(), 64).value_or(0), 0);
    EXPECT_GT(KB::InvokeGetSystemDefaultLocaleName(locW.data(), 64).value_or(0), 0);
    EXPECT_GT(KB::InvokeGetUserDefaultLocaleName(locW.data(), 64).value_or(0), 0);
    EXPECT_GT(KB::InvokeGetThreadLocale().value_or(0U), 0U);
    EXPECT_GT(KB::InvokeConvertDefaultLocale(LOCALE_SYSTEM_DEFAULT).value_or(0U), 0U);

    std::array<wchar_t, 32> foldW{};
    EXPECT_GT(KB::InvokeFoldStringW(MAP_FOLDDIGITS, L"123", 3, foldW.data(), 32).value_or(0), 0);
    std::array<wchar_t, 32> normW{};
    EXPECT_GT(KB::InvokeNormalizeString(NormalizationC, L"e\u0301", 2, normW.data(), 32).value_or(0), 0);
    EXPECT_NE(KB::InvokeIsNormalizedString(NormalizationC, L"ASCII", 5).value_or(0), 0);
    std::array<wchar_t, 64> idnAsc{}, idnUni{}, idnNp{};
    const auto idnLen = KB::InvokeIdnToAscii(0U, L"b\u00FCcher.example", -1, idnAsc.data(), 64).value_or(0);
    EXPECT_GT(idnLen, 0);
    EXPECT_GT(KB::InvokeIdnToUnicode(0U, idnAsc.data(), -1, idnUni.data(), 64).value_or(0), 0);
    EXPECT_GT(KB::InvokeIdnToNameprepUnicode(0U, L"EXAMPLE.COM", -1, idnNp.data(), 64).value_or(0), 0);

    std::array<std::uint16_t, 4> ct{};
    EXPECT_NE(KB::InvokeGetStringTypeA(LOCALE_USER_DEFAULT, CT_CTYPE1, "A1", 2, ct.data()).value_or(0), 0);
    EXPECT_NE(KB::InvokeGetStringTypeW(CT_CTYPE1, L"A1", 2, ct.data()).value_or(0), 0);
    EXPECT_NE(KB::InvokeGetStringTypeExW(LOCALE_USER_DEFAULT, CT_CTYPE1, L"A1", 2, ct.data()).value_or(0), 0);
    std::array<char, 16> mapA{};
    EXPECT_GT(KB::InvokeLCMapStringA(LOCALE_INVARIANT, LCMAP_UPPERCASE, "ab", 2, mapA.data(), 16).value_or(0), 0);
    std::array<wchar_t, 16> mapW{};
    EXPECT_GT(KB::InvokeLCMapStringW(LOCALE_INVARIANT, LCMAP_UPPERCASE, L"ab", 2, mapW.data(), 16).value_or(0), 0);
    EXPECT_GT(KB::InvokeLCMapStringEx(L"en-US", LCMAP_UPPERCASE, L"ab", 2, mapW.data(), 16, nullptr, nullptr, 0).value_or(0), 0);

    // D. NLS Enumerators (stop after 1st hit!)
    std::uint32_t exCnt = 0U;
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumSystemLocalesA(std::bit_cast<void*>(&NlsEnumStopA), LCID_INSTALLED), "InvokeEnumSystemLocalesA");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumSystemLocalesW(std::bit_cast<void*>(&NlsEnumStopW), LCID_INSTALLED), "InvokeEnumSystemLocalesW");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumSystemLocalesEx(std::bit_cast<void*>(&NlsEnumExStopW), LOCALE_ALL, std::bit_cast<std::intptr_t>(&exCnt), nullptr), "InvokeEnumSystemLocalesEx");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumSystemCodePagesW(std::bit_cast<void*>(&NlsEnumStopW), CP_INSTALLED), "InvokeEnumSystemCodePagesW");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumSystemLanguageGroupsW(std::bit_cast<void*>(&NlsEnumLangGrpStopW), LGRPID_INSTALLED, std::bit_cast<std::intptr_t>(&exCnt)), "InvokeEnumSystemLanguageGroupsW");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumUILanguagesW(std::bit_cast<void*>(&NlsEnumUiLangStopW), 0U, std::bit_cast<std::intptr_t>(&exCnt)), "InvokeEnumUILanguagesW");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumCalendarInfoW(std::bit_cast<void*>(&NlsEnumStopW), LOCALE_USER_DEFAULT, ENUM_ALL_CALENDARS, CAL_SCALNAME), "InvokeEnumCalendarInfoW");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumCalendarInfoExW(std::bit_cast<void*>(&NlsEnumCalExStopW), LOCALE_USER_DEFAULT, ENUM_ALL_CALENDARS, CAL_SCALNAME), "InvokeEnumCalendarInfoExW");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumCalendarInfoExEx(std::bit_cast<void*>(&NlsEnumCalExExStopW), L"en-US", ENUM_ALL_CALENDARS, nullptr, CAL_SCALNAME, std::bit_cast<std::intptr_t>(&exCnt)), "InvokeEnumCalendarInfoExEx");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumDateFormatsW(std::bit_cast<void*>(&NlsEnumStopW), LOCALE_USER_DEFAULT, DATE_SHORTDATE), "InvokeEnumDateFormatsW");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumDateFormatsExW(std::bit_cast<void*>(&NlsEnumDateExStopW), LOCALE_USER_DEFAULT, DATE_SHORTDATE), "InvokeEnumDateFormatsExW");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumDateFormatsExEx(std::bit_cast<void*>(&NlsEnumDateExExStopW), L"en-US", DATE_SHORTDATE, std::bit_cast<std::intptr_t>(&exCnt)), "InvokeEnumDateFormatsExEx");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumTimeFormatsW(std::bit_cast<void*>(&NlsEnumStopW), LOCALE_USER_DEFAULT, 0U), "InvokeEnumTimeFormatsW");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumTimeFormatsEx(std::bit_cast<void*>(&NlsEnumTimeExStopW), L"en-US", 0U, std::bit_cast<std::intptr_t>(&exCnt)), "InvokeEnumTimeFormatsEx");
    DYNAMIC_TIME_ZONE_INFORMATION dtzi{};
    EXPECT_EQ(KB::InvokeEnumDynamicTimeZoneInformation(0U, &dtzi).value_or(1U), 0U);
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumSystemGeoID(GEOCLASS_NATION, 0, std::bit_cast<void*>(&NlsEnumGeoIdStop)), "InvokeEnumSystemGeoID");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumSystemGeoNames(GEOCLASS_NATION, std::bit_cast<void*>(&NlsEnumGeoNameStop), std::bit_cast<std::intptr_t>(&exCnt)), "InvokeEnumSystemGeoNames");
    EXPECT_GT(exCnt, 0U);

    // E. Isolated subprocesses for process-terminating & process-mutating KernelBase APIs
    const auto rExit = Fix::RunSelfChildProbe("cap_kb_exit_process", 15000U);
    ASSERT_TRUE(rExit.launched);
    EXPECT_EQ(rExit.exitCode, 77U);

    const auto rTerm = Fix::RunSelfChildProbe("cap_kb_terminate_process", 15000U);
    ASSERT_TRUE(rTerm.launched);
    EXPECT_EQ(rTerm.exitCode, 78U);

    const auto rFf = Fix::RunSelfChildProbe("cap_kb_failfast", 15000U);
    ASSERT_TRUE(rFf.launched);
    EXPECT_NE(rFf.exitCode, 0U);

    const auto rMut = Fix::RunSelfChildProbe("cap_kb_proc_mutators", 15000U);
    ASSERT_TRUE(rMut.launched);
    EXPECT_EQ(rMut.exitCode, 79U);
}
