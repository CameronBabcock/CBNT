/// @file FuncRaii_KernelBase_ProcessSyncSystem.cpp
/// @brief Strongly-typed C++23 RAII functional and boundary Google Tests for `kernelbase.dll` (Process, Thread, Sync, SList, ActCtx, ETW, PSS & PseudoConsole).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>
#include <TestHelpers.h>

#include <Layers/KernelBaseExports.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <evntrace.h>
#include <processsnapshot.h>
#include <sddl.h>
#include <winver.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace
{
namespace KB = CbNt::Layers::KernelBase;
using namespace CbNt::Testing;

struct AlignedAclBuf
{
    ACL hdr{};
    std::array<std::uint8_t, 256U> pad{};
};

struct AlignedCommPropBuf
{
    COMMPROP hdr{};
    std::array<std::uint8_t, 256U> pad{};
};

struct AlignedDcbBuf
{
    DCB hdr{};
    std::array<std::uint8_t, 256U> pad{};
};

struct AlignedCommConfigBuf
{
    COMMCONFIG hdr{};
    std::array<std::uint8_t, 256U> pad{};
};

struct AlignedOverlappedBuf
{
    OVERLAPPED hdr{};
    std::array<std::uint8_t, 256U> pad{};
};

struct AlignedContextBuf
{
    alignas(16) CONTEXT hdr{};
    std::array<std::uint8_t, 512U> pad{};
};

[[maybe_unused]] inline HANDLE MakeBogusHandle() noexcept
{
    return std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x12345678U));
}

[[maybe_unused]] inline HMODULE MakeBogusModule() noexcept
{
    return std::bit_cast<HMODULE>(static_cast<std::uintptr_t>(0x12345678U));
}

[[maybe_unused]] inline HRSRC MakeBogusRsrc() noexcept
{
    return std::bit_cast<HRSRC>(static_cast<std::uintptr_t>(0x12345678U));
}

[[maybe_unused]] inline HWND MakeBogusHwnd() noexcept
{
    return std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x0000CAFEU));
}

[[maybe_unused]] inline HGLOBAL MakeBogusGlobal() noexcept
{
    return std::bit_cast<HGLOBAL>(static_cast<std::uintptr_t>(0x12345678U));
}

[[maybe_unused]] inline HKEY MakeBogusHkey() noexcept
{
    return std::bit_cast<HKEY>(static_cast<std::uintptr_t>(0x12345678U));
}

[[maybe_unused]] inline void CopyWideLocal(wchar_t* dst, std::size_t cap, const wchar_t* src) noexcept
{
    if (dst == nullptr || cap == 0U)
    {
        return;
    }
    if (src == nullptr)
    {
        dst[0] = L'\0';
        return;
    }
    const std::size_t len = std::char_traits<wchar_t>::length(src);
    const std::size_t n = (len < (cap - 1U)) ? len : (cap - 1U);
    std::char_traits<wchar_t>::copy(dst, src, n);
    dst[n] = L'\0';
}

[[maybe_unused]] inline std::string WideToAnsiLocal(const std::wstring& wide)
{
    if (wide.empty())
    {
        return {};
    }
    const int needed = ::WideCharToMultiByte(
        CP_ACP, 0U, wide.data(), static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0)
    {
        return {};
    }
    std::string out(static_cast<std::size_t>(needed), '\0');
    ::WideCharToMultiByte(
        CP_ACP, 0U, wide.data(), static_cast<int>(wide.size()), out.data(), needed, nullptr, nullptr);
    return out;
}

} // namespace

namespace
{
DWORD WINAPI KbSuspendHelperThread(void* param) noexcept
{
    if (param != nullptr)
    {
        ::WaitForSingleObject(static_cast<HANDLE>(param), 5000U);
    }
    return 0U;
}
} // namespace

TEST(Func_RaiiKernelBase_ProcessSyncSystem, LiveProcessThreadSyncActCtxEtwPssAndPseudoConsole)
{
    ScopedHandleLeakGuard leakGuard;

    // 1. Unowned ambiguous fixes: GetProcessInformation, GetThreadInformation, GetProcessMitigationPolicy
    {
        MEMORY_PRIORITY_INFORMATION pMpi{};
        ExpectBoolTrue(KB::InvokeGetProcessInformation(::GetCurrentProcess(), static_cast<std::uint32_t>(ProcessMemoryPriority), &pMpi, sizeof(pMpi)), "GetProcessInformation[mem_priority]");
        PROCESS_LEAP_SECOND_INFO pLeap{};
        ExpectBoolTrue(KB::InvokeGetProcessInformation(::GetCurrentProcess(), static_cast<std::uint32_t>(ProcessLeapSecondInfo), &pLeap, sizeof(pLeap)), "GetProcessInformation[leap_second]");
        ExpectBoolFalse(KB::InvokeGetProcessInformation(nullptr, static_cast<std::uint32_t>(ProcessMemoryPriority), &pMpi, sizeof(pMpi)), "GetProcessInformation[null]");

        MEMORY_PRIORITY_INFORMATION tMpi{};
        ExpectBoolTrue(KB::InvokeGetThreadInformation(::GetCurrentThread(), static_cast<std::uint32_t>(ThreadMemoryPriority), &tMpi, sizeof(tMpi)), "GetThreadInformation[mem_priority]");
        THREAD_POWER_THROTTLING_STATE tPwr{};
        tPwr.Version = THREAD_POWER_THROTTLING_CURRENT_VERSION;
#if defined(_M_X64)
        ExpectBoolTrue(KB::InvokeGetThreadInformation(::GetCurrentThread(), static_cast<std::uint32_t>(ThreadPowerThrottling), &tPwr, sizeof(tPwr)), "GetThreadInformation[power_throttling_x64]");
#else
        ExpectBoolFalse(KB::InvokeGetThreadInformation(::GetCurrentThread(), static_cast<std::uint32_t>(ThreadPowerThrottling), &tPwr, sizeof(tPwr)), "GetThreadInformation[power_throttling_wow64]");
#endif
        ExpectBoolFalse(KB::InvokeGetThreadInformation(nullptr, static_cast<std::uint32_t>(ThreadMemoryPriority), &tMpi, sizeof(tMpi)), "GetThreadInformation[null]");

        PROCESS_MITIGATION_DEP_POLICY depPol{};
        ExpectBoolTrue(KB::InvokeGetProcessMitigationPolicy(::GetCurrentProcess(), static_cast<std::uint32_t>(ProcessDEPPolicy), &depPol, sizeof(depPol)), "GetProcessMitigationPolicy[dep]");
        PROCESS_MITIGATION_ASLR_POLICY aslrPol{};
        ExpectBoolTrue(KB::InvokeGetProcessMitigationPolicy(::GetCurrentProcess(), static_cast<std::uint32_t>(ProcessASLRPolicy), &aslrPol, sizeof(aslrPol)), "GetProcessMitigationPolicy[aslr]");
        ExpectBoolFalse(KB::InvokeGetProcessMitigationPolicy(nullptr, static_cast<std::uint32_t>(ProcessDEPPolicy), &depPol, sizeof(depPol)), "GetProcessMitigationPolicy[null]");
    }

    // 2. Process / Thread identity, handles, properties, context, write watch, remote pointers
    {
        ExpectValEq(KB::InvokeGetCurrentProcess(), ::GetCurrentProcess(), "GetCurrentProcess[live]");
        ExpectValEq(KB::InvokeGetCurrentThread(), ::GetCurrentThread(), "GetCurrentThread[live]");
        ExpectValEq(KB::InvokeGetProcessId(::GetCurrentProcess()), static_cast<std::uint32_t>(::GetCurrentProcessId()), "GetProcessId[self]");
        ExpectValEq(KB::InvokeGetThreadId(::GetCurrentThread()), static_cast<std::uint32_t>(::GetCurrentThreadId()), "GetThreadId[self]");
        ExpectValEq(KB::InvokeGetProcessIdOfThread(::GetCurrentThread()), static_cast<std::uint32_t>(::GetCurrentProcessId()), "GetProcessIdOfThread[self]");
        ExpectBoolFalse(KB::InvokeGetProcessIdOfThread(MakeBogusHandle()), "GetProcessIdOfThread[invalid]");

        std::uintptr_t lowStk = 0U, highStk = 0U;
        ExpectVoidOk(KB::InvokeGetCurrentThreadStackLimits(&lowStk, &highStk), "GetCurrentThreadStackLimits[live]");
        EXPECT_LT(lowStk, highStk);

        const auto rOp = KB::InvokeOpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, ::GetCurrentProcessId());
        ExpectPtrNonNull(rOp, "OpenProcess[self]");
        ScopedWinHandle hProc(rOp.value_or(nullptr));
        ASSERT_TRUE(hProc.Valid());

        const auto rOt = KB::InvokeOpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, ::GetCurrentThreadId());
        ExpectPtrNonNull(rOt, "OpenThread[self]");
        ScopedWinHandle hTh(rOt.value_or(nullptr));
        ASSERT_TRUE(hTh.Valid());

        HANDLE hDup = nullptr;
        ExpectBoolTrue(KB::InvokeDuplicateHandle(::GetCurrentProcess(), hProc.Get(), ::GetCurrentProcess(), &hDup, 0U, FALSE, DUPLICATE_SAME_ACCESS), "DuplicateHandle[live]");
        ASSERT_NE(hDup, nullptr);
        ExpectBoolTrue(KB::InvokeCompareObjectHandles(hProc.Get(), hDup), "CompareObjectHandles[equal]");
        ExpectBoolTrue(KB::InvokeSetHandleInformation(hDup, HANDLE_FLAG_INHERIT, 0U), "SetHandleInformation[clear]");
        ExpectBoolFalse(KB::InvokeSetHandleInformation(MakeBogusHandle(), HANDLE_FLAG_INHERIT, 0U), "SetHandleInformation[invalid]");
        ExpectBoolTrue(KB::InvokeCloseHandle(hDup), "CloseHandle[live]");

        std::uint32_t exitCode = 0U;
        ExpectBoolTrue(KB::InvokeGetExitCodeProcess(::GetCurrentProcess(), &exitCode), "GetExitCodeProcess[self]");
        EXPECT_EQ(exitCode, static_cast<std::uint32_t>(STILL_ACTIVE));
        ExpectBoolTrue(KB::InvokeGetExitCodeThread(::GetCurrentThread(), &exitCode), "GetExitCodeThread[self]");
        EXPECT_EQ(exitCode, static_cast<std::uint32_t>(STILL_ACTIVE));

        ExpectValNe(KB::InvokeGetPriorityClass(::GetCurrentProcess()), 0U, "GetPriorityClass[self]");
        std::int32_t boostDis = 0;
        ExpectBoolTrue(KB::InvokeGetProcessPriorityBoost(::GetCurrentProcess(), &boostDis), "GetProcessPriorityBoost[self]");
        ExpectBoolTrue(KB::InvokeGetThreadPriorityBoost(::GetCurrentThread(), &boostDis), "GetThreadPriorityBoost[self]");
        ExpectBoolFalse(KB::InvokeGetThreadPriorityBoost(MakeBogusHandle(), &boostDis), "GetThreadPriorityBoost[invalid]");

        ExpectValNe(KB::InvokeGetThreadPriority(::GetCurrentThread()), static_cast<std::uint32_t>(THREAD_PRIORITY_ERROR_RETURN), "GetThreadPriority[self]");
        ExpectValEq(KB::InvokeGetThreadPriority(MakeBogusHandle()), static_cast<std::uint32_t>(THREAD_PRIORITY_ERROR_RETURN), "GetThreadPriority[invalid]");

        std::uint32_t hCount = 0U;
        ExpectBoolTrue(KB::InvokeGetProcessHandleCount(::GetCurrentProcess(), &hCount), "GetProcessHandleCount[self]");
        EXPECT_GT(hCount, 0U);

        std::int32_t ioPend = 0;
        ExpectBoolTrue(KB::InvokeGetThreadIOPendingFlag(::GetCurrentThread(), &ioPend), "GetThreadIOPendingFlag[self]");
        ExpectValEq(KB::InvokeGetThreadErrorMode(), static_cast<std::uint32_t>(::GetThreadErrorMode()), "GetThreadErrorMode[live]");

        wchar_t* descOut = nullptr;
        ExpectHrOk(KB::InvokeGetThreadDescription(::GetCurrentThread(), &descOut), "GetThreadDescription[self]");
        if (descOut != nullptr) { ::LocalFree(descOut); }

        std::uint32_t affMode = 0U;
        ExpectBoolTrue(KB::InvokeQueryProcessAffinityUpdateMode(::GetCurrentProcess(), &affMode), "QueryProcessAffinityUpdateMode[self]");

        std::array<char, MAX_PATH> imgA{};
        std::uint32_t imgALen = static_cast<std::uint32_t>(imgA.size());
        ExpectBoolTrue(KB::InvokeQueryFullProcessImageNameA(::GetCurrentProcess(), 0U, imgA.data(), &imgALen), "QueryFullProcessImageNameA[win32]");
        std::array<wchar_t, MAX_PATH> imgW{};
        std::uint32_t imgWLen = static_cast<std::uint32_t>(imgW.size());
        ExpectBoolTrue(KB::InvokeQueryFullProcessImageNameW(::GetCurrentProcess(), PROCESS_NAME_NATIVE, imgW.data(), &imgWLen), "QueryFullProcessImageNameW[native]");

        std::uint32_t sessId = 0U;
        ExpectBoolTrue(KB::InvokeProcessIdToSessionId(::GetCurrentProcessId(), &sessId), "ProcessIdToSessionId[self]");
        std::int32_t isCrit = 0, inJob = 0, isWow = 0, remDbg = 0;
        ExpectBoolTrue(KB::InvokeIsProcessCritical(::GetCurrentProcess(), &isCrit), "IsProcessCritical[self]");
        ExpectBoolTrue(KB::InvokeIsProcessInJob(::GetCurrentProcess(), nullptr, &inJob), "IsProcessInJob[self]");
        ExpectBoolTrue(KB::InvokeIsWow64Process(::GetCurrentProcess(), &isWow), "IsWow64Process[self]");
        std::uint16_t pm = 0U, nm = 0U;
        ExpectBoolTrue(KB::InvokeIsWow64Process2(::GetCurrentProcess(), &pm, &nm), "IsWow64Process2[self]");
        ExpectBoolTrue(KB::InvokeCheckRemoteDebuggerPresent(::GetCurrentProcess(), &remDbg), "CheckRemoteDebuggerPresent[self]");
        ExpectValIn(KB::InvokeIsThreadAFiber(), { 0ULL, 1ULL }, "IsThreadAFiber[live]");

        std::int32_t leapEn = 0;
        std::uint32_t leapFl = 0U;
        ExpectBoolTrue(KB::InvokeGetSystemLeapSecondInformation(&leapEn, &leapFl), "GetSystemLeapSecondInformation[live]");
        ExpectBoolTrue(KB::InvokeGetSystemLeapSecondInformation(&leapEn, &leapFl), "GetSystemLeapSecondInformation[repeat]");

        ExpectVoidOk(KB::InvokeOutputDebugStringA(""), "OutputDebugStringA[empty]");
        ExpectVoidOk(KB::InvokeOutputDebugStringW(L""), "OutputDebugStringW[empty]");
        ExpectVoidOk(KB::InvokeOutputDebugStringW(L"cbnt_raii"), "OutputDebugStringW[live]");
        ExpectVoidOk(KB::InvokeFlushProcessWriteBuffers(), "FlushProcessWriteBuffers[live]");
        ExpectValEq(KB::InvokeGetStdHandle(STD_OUTPUT_HANDLE), ::GetStdHandle(STD_OUTPUT_HANDLE), "GetStdHandle[stdout]");

        // EncodeRemotePointer / DecodeRemotePointer
        void* rawPtr = &hCount;
        void* encPtr = nullptr;
        void* decPtr = nullptr;
        ExpectHrOk(KB::InvokeEncodeRemotePointer(::GetCurrentProcess(), rawPtr, &encPtr), "EncodeRemotePointer[live]");
        ExpectHrOk(KB::InvokeDecodeRemotePointer(::GetCurrentProcess(), encPtr, &decPtr), "DecodeRemotePointer[live]");
        EXPECT_EQ(decPtr, rawPtr);

        // Suspended worker thread: SuspendThread, GetThreadContext, SetThreadContext, ResumeThread
        ScopedSyncEvent stopEv(true, false);
        ASSERT_TRUE(stopEv.Valid());
        ScopedWinHandle worker(::CreateThread(nullptr, 0U, &KbSuspendHelperThread, stopEv.Get(), CREATE_SUSPENDED, nullptr));
        ASSERT_TRUE(worker.Valid());
        ExpectValEq(KB::InvokeSuspendThread(worker.Get()), 1U, "SuspendThread[inc]");
        AlignedContextBuf ctxBuf{};
        ctxBuf.hdr.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
        ExpectBoolTrue(KB::InvokeGetThreadContext(worker.Get(), &ctxBuf.hdr), "GetThreadContext[live]");
        ExpectBoolFalse(KB::InvokeGetThreadContext(MakeBogusHandle(), &ctxBuf.hdr), "GetThreadContext[invalid]");
        ExpectBoolTrue(KB::InvokeSetThreadContext(worker.Get(), &ctxBuf.hdr), "SetThreadContext[live]");
        ExpectValEq(KB::InvokeResumeThread(worker.Get()), 2U, "ResumeThread[dec1]");
        ExpectValEq(KB::InvokeResumeThread(worker.Get()), 1U, "ResumeThread[dec2]");
        ExpectValEq(KB::InvokeResumeThread(MakeBogusHandle()), 0xFFFFFFFFU, "ResumeThread[invalid]");
        ::SetEvent(stopEv.Get());
        ::WaitForSingleObject(worker.Get(), 5000U);

        // InitializeContext2, CopyContext, GetXStateFeaturesMask, LocateXStateFeature
        std::uint32_t ctx2Len = 0U;
        void* ctx2Ptr = nullptr;
        ExpectBoolFalse(KB::InvokeInitializeContext2(nullptr, CONTEXT_ALL, &ctx2Ptr, &ctx2Len, 0ULL), "InitializeContext2[size_query]");
        if (ctx2Len > 0U)
        {
            std::vector<std::uint8_t> ctx2Mem(ctx2Len + 64U, 0U);
            void* ctx2MemA = std::bit_cast<void*>((std::bit_cast<std::uintptr_t>(ctx2Mem.data()) + 63U) & ~std::uintptr_t{ 63U });
            ExpectBoolTrue(KB::InvokeInitializeContext2(ctx2MemA, CONTEXT_CONTROL, &ctx2Ptr, &ctx2Len, 0ULL), "InitializeContext2[fill]");
            std::vector<std::uint8_t> ctx2Dst(ctx2Len + 64U, 0U);
            void* ctx2DstA = std::bit_cast<void*>((std::bit_cast<std::uintptr_t>(ctx2Dst.data()) + 63U) & ~std::uintptr_t{ 63U });
            void* dstCtxPtr = nullptr;
            std::uint32_t dstCtxLen = ctx2Len;
            if (KB::InvokeInitializeContext2(ctx2DstA, CONTEXT_CONTROL, &dstCtxPtr, &dstCtxLen, 0ULL).value_or(0) != 0)
            {
                ExpectBoolTrue(KB::InvokeCopyContext(static_cast<CONTEXT*>(dstCtxPtr), CONTEXT_CONTROL, static_cast<CONTEXT*>(ctx2Ptr)), "CopyContext[live]");
            }
            std::uint64_t xMask = 0ULL;
            ExpectBoolTrue(KB::InvokeGetXStateFeaturesMask(static_cast<CONTEXT*>(ctx2Ptr), &xMask), "GetXStateFeaturesMask[live]");
            std::uint32_t featLen = 0U;
            ExpectPtrNonNull(KB::InvokeLocateXStateFeature(static_cast<CONTEXT*>(ctx2Ptr), 0U, &featLen), "LocateXStateFeature[sse]");
        }

        // GetWriteWatch / ResetWriteWatch on MEM_WRITE_WATCH page
        void* wwMem = ::VirtualAlloc(nullptr, 4096U, MEM_RESERVE | MEM_COMMIT | MEM_WRITE_WATCH, PAGE_READWRITE);
        ASSERT_NE(wwMem, nullptr);
        static_cast<std::uint8_t*>(wwMem)[0] = 1U;
        std::array<void*, 8U> wwAddrs{};
        std::uintptr_t wwCnt = wwAddrs.size();
        std::uint32_t wwGran = 0U;
        ExpectWin32Ok(KB::InvokeGetWriteWatch(0U, wwMem, 4096U, wwAddrs.data(), &wwCnt, &wwGran), "GetWriteWatch[live]");
        EXPECT_GE(wwCnt, 1U);
        ExpectWin32Ok(KB::InvokeResetWriteWatch(wwMem, 4096U), "ResetWriteWatch[live]");
        ::VirtualFree(wwMem, 0U, MEM_RELEASE);
    }

    // 3. Sync primitives, SList, Threadpool Stack Info, ProcThreadAttributeList, TLS, ActCtx, Module, DelayLoad, PseudoConsole, ETW, PSS, WER, QISearch
    {
        const std::wstring evNameW = L"Local\\CbntKbEv_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        const std::string evNameA = WideToAnsiLocal(evNameW);
        ScopedSyncEvent ev(true, true, evNameW.c_str());
        ASSERT_TRUE(ev.Valid());

        const auto rOew = KB::InvokeOpenEventW(EVENT_ALL_ACCESS, FALSE, evNameW.c_str());
        ExpectPtrNonNull(rOew, "OpenEventW[live]");
        if (rOew.has_value() && *rOew != nullptr) { ::CloseHandle(*rOew); }
        const auto rOea = KB::InvokeOpenEventA(EVENT_ALL_ACCESS, FALSE, evNameA.c_str());
        ExpectPtrNonNull(rOea, "OpenEventA[live]");
        if (rOea.has_value() && *rOea != nullptr) { ::CloseHandle(*rOea); }

        ExpectBoolTrue(KB::InvokeResetEvent(ev.Get()), "ResetEvent[live]");
        ExpectBoolTrue(KB::InvokePulseEvent(ev.Get()), "PulseEvent[live]");
        ExpectValEq(KB::InvokeSignalObjectAndWait(ev.Get(), ev.Get(), 1000U, FALSE), static_cast<std::uint32_t>(WAIT_OBJECT_0), "SignalObjectAndWait[live]");

        const std::wstring semName = L"Local\\CbntKbSem_" + std::to_wstring(NextFixtureSequence());
        const auto rSem = KB::InvokeCreateSemaphoreExW(nullptr, 1, 2, semName.c_str(), 0U, SEMAPHORE_ALL_ACCESS);
        ExpectPtrNonNull(rSem, "CreateSemaphoreExW[live]");
        ScopedWinHandle hSem(rSem.value_or(nullptr));
        if (hSem.Valid())
        {
            const auto rOpenSem = KB::InvokeOpenSemaphoreW(SEMAPHORE_ALL_ACCESS, FALSE, semName.c_str());
            ExpectPtrNonNull(rOpenSem, "OpenSemaphoreW[live]");
            if (rOpenSem.has_value() && *rOpenSem != nullptr) { ::CloseHandle(*rOpenSem); }
        }

        const std::wstring mtxName = L"Local\\CbntKbMtx_" + std::to_wstring(NextFixtureSequence());
        ScopedSyncMutex mtx(false, mtxName.c_str());
        ASSERT_TRUE(mtx.Valid());
        const auto rOpenMtx = KB::InvokeOpenMutexW(MUTEX_ALL_ACCESS, FALSE, mtxName.c_str());
        ExpectPtrNonNull(rOpenMtx, "OpenMutexW[live]");
        if (rOpenMtx.has_value() && *rOpenMtx != nullptr) { ::CloseHandle(*rOpenMtx); }

        CONDITION_VARIABLE cv{};
        ExpectVoidOk(KB::InvokeInitializeConditionVariable(&cv), "InitializeConditionVariable[live]");
        SYNCHRONIZATION_BARRIER bar{};
        ExpectBoolTrue(KB::InvokeInitializeSynchronizationBarrier(&bar, 1, 0), "InitializeSynchronizationBarrier[live]");
        ExpectBoolTrue(KB::InvokeEnterSynchronizationBarrier(&bar, SYNCHRONIZATION_BARRIER_FLAGS_NO_DELETE), "EnterSynchronizationBarrier[live]");
        ExpectBoolTrue(KB::InvokeDeleteSynchronizationBarrier(&bar), "DeleteSynchronizationBarrier[live]");

        alignas(16) SLIST_HEADER slHead{};
        ExpectVoidOk(KB::InvokeInitializeSListHead(&slHead), "InitializeSListHead[live]");
        alignas(16) SLIST_ENTRY e1{};
        alignas(16) SLIST_ENTRY e2{};
        e1.Next = &e2;
        e2.Next = nullptr;
        ExpectPtrNull(KB::InvokeInterlockedPushListSListEx(&slHead, &e1, &e2, 2U), "InterlockedPushListSListEx[live]");
        ExpectValEq(KB::InvokeInterlockedPopEntrySList(&slHead), &e1, "InterlockedPopEntrySList[live]");
        ExpectValEq(KB::InvokeInterlockedFlushSList(&slHead), &e2, "InterlockedFlushSList[live]");
        ExpectPtrNull(KB::InvokeInterlockedPopEntrySList(&slHead), "InterlockedPopEntrySList[empty]");

        PTP_POOL pool = ::CreateThreadpool(nullptr);
        ASSERT_NE(pool, nullptr);
        TP_POOL_STACK_INFORMATION psi{};
        ExpectBoolTrue(KB::InvokeQueryThreadpoolStackInformation(pool, &psi), "QueryThreadpoolStackInformation[live]");
        ExpectBoolFalse(KB::InvokeQueryThreadpoolStackInformation(pool, nullptr), "QueryThreadpoolStackInformation[null]");
        ::CloseThreadpool(pool);

        SIZE_T attrBytes = 0U;
        ::InitializeProcThreadAttributeList(nullptr, 1U, 0U, &attrBytes);
        ASSERT_GT(attrBytes, 0U);
        std::vector<std::uint8_t> attrMem(attrBytes, 0U);
        auto* attrList = std::bit_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attrMem.data());
        ASSERT_NE(::InitializeProcThreadAttributeList(attrList, 1U, 0U, &attrBytes), 0);
        std::uint64_t mitFlag = PROCESS_CREATION_MITIGATION_POLICY_DEP_ENABLE;
        ExpectBoolTrue(KB::InvokeUpdateProcThreadAttribute(attrList, 0U, PROC_THREAD_ATTRIBUTE_MITIGATION_POLICY, &mitFlag, sizeof(mitFlag), nullptr, nullptr), "UpdateProcThreadAttribute[live]");
        ExpectVoidOk(KB::InvokeDeleteProcThreadAttributeList(attrList), "DeleteProcThreadAttributeList[live]");

        const std::uint32_t tlsIdx = static_cast<std::uint32_t>(::TlsAlloc());
        ASSERT_NE(tlsIdx, static_cast<std::uint32_t>(TLS_OUT_OF_INDEXES));
        void* marker = std::bit_cast<void*>(static_cast<std::uintptr_t>(0x13572468U));
        ASSERT_NE(::TlsSetValue(tlsIdx, marker), 0);
        const auto rTls2 = KB::InvokeTlsGetValue2(tlsIdx);
        if (rTls2.has_value()) { ExpectValEq(rTls2, marker, "TlsGetValue2[live]"); }
        else { EXPECT_EQ(rTls2.error().code, CbNt::LoadErrorCode::ExportNotFound); }
        ::TlsFree(tlsIdx);

        // ActCtx lifecycle
        ScopedTempDir acDir(L"cbnt_kb_ac");
        ASSERT_TRUE(acDir.Valid());
        ScopedTempFile acMf(acDir, L"app.manifest",
            "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>"
            "<assembly xmlns=\"urn:schemas-microsoft-com:asm.v1\" manifestVersion=\"1.0\">"
            "<assemblyIdentity type=\"win32\" name=\"CbntKbRaiiAc\" version=\"1.0.0.0\"/>"
            "</assembly>");
        ASSERT_TRUE(acMf.Valid());
        ACTCTXW ac{};
        ac.cbSize = sizeof(ac);
        ac.lpSource = acMf.Path().c_str();
        const auto rAc = KB::InvokeCreateActCtxW(&ac);
        ExpectPtrNonNull(rAc, "CreateActCtxW[live]");
        if (rAc.has_value() && *rAc != INVALID_HANDLE_VALUE)
        {
            HANDLE hAc = *rAc;
            ExpectVoidOk(KB::InvokeAddRefActCtx(hAc), "AddRefActCtx[live]");
            HANDLE curAc = nullptr;
            ExpectBoolTrue(KB::InvokeGetCurrentActCtx(&curAc), "GetCurrentActCtx[live]");
            if (curAc != nullptr) { ::ReleaseActCtx(curAc); }
            ACTIVATION_CONTEXT_BASIC_INFORMATION acbi{};
            std::size_t acWr = 0U;
            ExpectBoolTrue(KB::InvokeQueryActCtxW(0U, hAc, nullptr, ActivationContextBasicInformation, &acbi, sizeof(acbi), &acWr), "QueryActCtxW[live]");
            std::array<wchar_t, 64U> setBuf{};
            std::size_t setWr = 0U;
            ExpectBoolFalse(KB::InvokeQueryActCtxSettingsW(0U, hAc, nullptr, L"cbntNoSuchSetting", setBuf.data(), setBuf.size(), &setWr), "QueryActCtxSettingsW[missing]");
            ExpectBoolFalse(KB::InvokeQueryActCtxSettingsW(0U, nullptr, nullptr, nullptr, nullptr, 0U, nullptr), "QueryActCtxSettingsW[null]");
            ExpectBoolTrue(KB::InvokeZombifyActCtx(hAc), "ZombifyActCtx[live]");
            ::ReleaseActCtx(hAc);
            ::ReleaseActCtx(hAc);
        }

        // Module & DelayLoad
        ExpectPtrNonNull(KB::InvokeGetModuleHandleA("kernelbase.dll"), "GetModuleHandleA[kb]");
        HMODULE hModA = nullptr, hModW = nullptr;
        ExpectBoolTrue(KB::InvokeGetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, "kernelbase.dll", &hModA), "GetModuleHandleExA[kb]");
        ExpectBoolTrue(KB::InvokeGetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, L"kernelbase.dll", &hModW), "GetModuleHandleExW[kb]");
        ExpectValIn(KB::InvokeQueryOptionalDelayLoadedAPI(hModW, "cbnt_none.dll", "NoFn", 0U), { 0ULL, 1ULL }, "QueryOptionalDelayLoadedAPI[missing]");
        ExpectNtErr(KB::InvokeResolveDelayLoadsFromDll(hModW, "cbnt_none.dll", 0U), "ResolveDelayLoadsFromDll[missing]");
        ExpectNtErr(KB::InvokeResolveDelayLoadsFromDll(hModW, "", 0U), "ResolveDelayLoadsFromDll[empty]");

        // PseudoConsole lifecycle (real pipe pair!)
        ScopedAnonPipe pIn(4096U), pOut(4096U);
        ASSERT_TRUE(pIn.Valid() && pOut.Valid());
        void* hPcRaw = nullptr;
        const auto rPc = KB::InvokeCreatePseudoConsole(COORD{ 80, 25 }, pIn.ReadEnd(), pOut.WriteEnd(), 0U, &hPcRaw);
        if (rPc.has_value() && *rPc >= 0 && hPcRaw != nullptr)
        {
            ExpectHrOk(rPc, "CreatePseudoConsole[live]");
            auto hPc = static_cast<HPCON>(hPcRaw);
            ExpectHrOk(KB::InvokeResizePseudoConsole(hPc, COORD{ 100, 30 }), "ResizePseudoConsole[live]");
            ExpectHrErr(KB::InvokeResizePseudoConsole(nullptr, COORD{ 80, 25 }), "ResizePseudoConsole[null]");
            const auto rRelPc = KB::InvokeReleasePseudoConsole(hPc);
            if (rRelPc.has_value()) { ExpectHrOk(rRelPc, "ReleasePseudoConsole[live]"); }
            else { EXPECT_EQ(rRelPc.error().code, CbNt::LoadErrorCode::ExportNotFound); }
            ExpectVoidOk(KB::InvokeClosePseudoConsole(hPc), "ClosePseudoConsole[live]");
        }
        else
        {
            ExpectHrErr(KB::InvokeResizePseudoConsole(nullptr, COORD{ 80, 25 }), "ResizePseudoConsole[null_fb]");
            ExpectHrErr(KB::InvokeResizePseudoConsole(nullptr, COORD{ 0, 0 }), "ResizePseudoConsole[zero_fb]");
        }

        // ETW EventRegister -> EventEnabled / EventProviderEnabled / EventActivityIdControl / EventWrite* / EventUnregister + CveEventWrite + GetTrace*
        const GUID provGuid{ 0x8F123456U, 0x789AU, 0x4BCDU, { 0x81U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U } };
        std::uint64_t regH = 0ULL;
        ExpectWin32Ok(KB::InvokeEventRegister(&provGuid, nullptr, nullptr, &regH), "EventRegister[live]");
        ASSERT_NE(regH, 0ULL);
        struct LocalEventDesc { std::uint16_t Id; std::uint8_t Version; std::uint8_t Channel; std::uint8_t Level; std::uint8_t Opcode; std::uint16_t Task; std::uint64_t Keyword; };
        LocalEventDesc ed{ 1U, 0U, 0U, 4U, 0U, 0U, 0ULL };
        ExpectLowByteFalse(KB::InvokeEventEnabled(regH, &ed), "EventEnabled[unsubscribed]");
        ExpectLowByteFalse(KB::InvokeEventProviderEnabled(regH, 4U, 0ULL), "EventProviderEnabled[unsubscribed]");
        GUID actId{};
        ExpectWin32Ok(KB::InvokeEventActivityIdControl(3U /*EVENT_ACTIVITY_CTRL_CREATE_ID*/, &actId), "EventActivityIdControl[create]");
        ExpectWin32Ok(KB::InvokeEventWrite(regH, &ed, 0U, nullptr), "EventWrite[live]");
        ExpectWin32Ok(KB::InvokeEventWriteEx(regH, &ed, 0ULL, 0U, &actId, nullptr, 0U, nullptr), "EventWriteEx[live]");
        ExpectWin32Ok(KB::InvokeEventWriteString(regH, 4U, 0ULL, L"cbnt_etw_test"), "EventWriteString[live]");
        ExpectWin32Ok(KB::InvokeEventWriteTransfer(regH, &ed, &actId, nullptr, 0U, nullptr), "EventWriteTransfer[live]");
        ExpectWin32Ok(KB::InvokeEventUnregister(regH), "EventUnregister[live]");

        ExpectWin32Ok(KB::InvokeCveEventWrite(L"CVE-2025-00000", L"cbnt_raii_probe"), "CveEventWrite[live]");
        ExpectWin32Ok(KB::InvokeCveEventWrite(L"", L""), "CveEventWrite[empty]");
        ExpectValEq(KB::InvokeGetTraceEnableFlags(0ULL), 0U, "GetTraceEnableFlags[zero]");
        ExpectValEq(KB::InvokeGetTraceEnableFlags(1ULL), 0U, "GetTraceEnableFlags[one]");
        ExpectValEq(KB::InvokeGetTraceEnableLevel(0ULL), 0U, "GetTraceEnableLevel[zero]");
        ExpectValEq(KB::InvokeGetTraceEnableLevel(1ULL), 0U, "GetTraceEnableLevel[one]");
        WNODE_HEADER wnode{};
        wnode.BufferSize = sizeof(wnode);
        wnode.Flags = WNODE_FLAG_TRACED_GUID;
        wnode.HistoricalContext = 1ULL;
        ExpectValEq(KB::InvokeGetTraceLoggerHandle(&wnode), 1ULL, "GetTraceLoggerHandle[valid_wnode]");
        const std::uint64_t invalidTraceH = static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(INVALID_HANDLE_VALUE));
        ExpectValEq(KB::InvokeGetTraceLoggerHandle(nullptr), invalidTraceH, "GetTraceLoggerHandle[null]");

        // PSS live snapshot (PSS_CAPTURE_THREADS -> Query + Duplicate + WalkMarker + WalkThreads + Free!)
        void* pssSnap = nullptr;
        ExpectWin32Ok(KB::InvokePssCaptureSnapshot(::GetCurrentProcess(), static_cast<std::uint32_t>(PSS_CAPTURE_THREADS), 0U, &pssSnap), "PssCaptureSnapshot[threads]");
        if (pssSnap != nullptr)
        {
            void* dupSnap = nullptr;
            ExpectWin32Ok(KB::InvokePssDuplicateSnapshot(::GetCurrentProcess(), pssSnap, ::GetCurrentProcess(), &dupSnap, 0U), "PssDuplicateSnapshot[live]");
            if (dupSnap != nullptr) { ExpectWin32Ok(KB::InvokePssFreeSnapshot(::GetCurrentProcess(), dupSnap), "PssFreeSnapshot[dup]"); }
            PSS_PROCESS_INFORMATION pssInfo{};
            ExpectWin32Ok(KB::InvokePssQuerySnapshot(pssSnap, static_cast<std::uint32_t>(PSS_QUERY_PROCESS_INFORMATION), &pssInfo, static_cast<std::uint32_t>(sizeof(pssInfo))), "PssQuerySnapshot[proc]");
            void* walkMarker = nullptr;
            if (KB::InvokePssWalkMarkerCreate(nullptr, &walkMarker).value_or(1U) == 0U && walkMarker != nullptr)
            {
                std::uintptr_t wPos = 0U;
                ExpectWin32Ok(KB::InvokePssWalkMarkerGetPosition(walkMarker, &wPos), "PssWalkMarkerGetPosition[live]");
                ExpectWin32Ok(KB::InvokePssWalkMarkerSetPosition(walkMarker, wPos), "PssWalkMarkerSetPosition[live]");
                ExpectWin32Ok(KB::InvokePssWalkMarkerSeekToBeginning(walkMarker), "PssWalkMarkerSeekToBeginning[live]");
                PSS_THREAD_ENTRY thEntry{};
                ExpectWin32Ok(KB::InvokePssWalkSnapshot(pssSnap, static_cast<std::uint32_t>(PSS_WALK_THREADS), walkMarker, &thEntry, static_cast<std::uint32_t>(sizeof(thEntry))), "PssWalkSnapshot[threads]");
                ExpectWin32Ok(KB::InvokePssWalkMarkerFree(walkMarker), "PssWalkMarkerFree[live]");
            }
            ExpectWin32Ok(KB::InvokePssFreeSnapshot(::GetCurrentProcess(), pssSnap), "PssFreeSnapshot[live]");
        }
        ExpectWin32Err(KB::InvokePssCaptureSnapshot(MakeBogusHandle(), static_cast<std::uint32_t>(PSS_CAPTURE_THREADS), 0U, &pssSnap), "PssCaptureSnapshot[invalid]");

        ExpectHrOk(KB::InvokeWerSetFlags(0U), "WerSetFlags[init]");
        std::uint32_t werFl = 0U;
        ExpectHrOk(KB::InvokeWerGetFlags(::GetCurrentProcess(), &werFl), "WerGetFlags[self]");
        ExpectHrErr(KB::InvokeWerGetFlags(nullptr, &werFl), "WerGetFlags[null_proc]");

        // QISearch on real COM object & table
        struct DummyQiVtbl
        {
            HRESULT(__stdcall* QueryInterface)(void*, const GUID*, void**) noexcept;
            ULONG(__stdcall* AddRef)(void*) noexcept;
            ULONG(__stdcall* Release)(void*) noexcept;
        };
        struct DummyQiObj
        {
            const DummyQiVtbl* lpVtbl;
            ULONG refCount;
            static HRESULT __stdcall QI(void*, const GUID*, void** ppv) noexcept
            {
                if (ppv != nullptr) { *ppv = nullptr; }
                return E_NOINTERFACE;
            }
            static ULONG __stdcall AddRefFn(void* self) noexcept
            {
                return ++static_cast<DummyQiObj*>(self)->refCount;
            }
            static ULONG __stdcall ReleaseFn(void* self) noexcept
            {
                return --static_cast<DummyQiObj*>(self)->refCount;
            }
        };
        const DummyQiVtbl dummyQiVtbl{ &DummyQiObj::QI, &DummyQiObj::AddRefFn, &DummyQiObj::ReleaseFn };
        struct DummyQit { const GUID* piid; std::uint32_t dwOffset; };
        const GUID kIUnk{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
        const DummyQit qit[2]{ { &kIUnk, 0U }, { nullptr, 0U } };
        DummyQiObj dummyObj{ &dummyQiVtbl, 0U };
        void* qiOut = nullptr;
        ExpectHrOk(KB::InvokeQISearch(&dummyObj, qit, &kIUnk, &qiOut), "QISearch[live_iunk]");
        EXPECT_EQ(qiOut, &dummyObj);
        EXPECT_EQ(dummyObj.refCount, 1U);
        ExpectHrErr(KB::InvokeQISearch(&dummyObj, qit, &kIUnk, nullptr), "QISearch[null_ppv]");
        const GUID kOther{ 0x11111111U, 0x2222U, 0x3333U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
        ExpectHrErr(KB::InvokeQISearch(&dummyObj, qit, &kOther, &qiOut), "QISearch[nointerface]");

        // Data exports __argc / __wargv (x64 present, Win32 pe_absent)
#if defined(_M_X64)
        ExpectPtrNonNull(KB::Resolve_argcData(), "__argc[x64_data]");
        ExpectPtrNonNull(KB::Resolve_wargvData(), "__wargv[x64_data]");
#else
        {
            const auto m1 = KB::Resolve_argcData();
            EXPECT_FALSE(m1.has_value());
            const auto m2 = KB::Resolve_wargvData();
            EXPECT_FALSE(m2.has_value());
        }
#endif
    }
}


TEST(Func_RaiiKernelBase_ProcessSyncSystem, TypedBoundaryVerification)
{
    ScopedHandleLeakGuard leakGuard;
    ScopedTempDir tmpDir(L"cbnt_syncsystem");
    ASSERT_TRUE(tmpDir.Valid());
    ScopedTempFile tmpFile(tmpDir, L"boundary.bin", "cbnt_boundary");
    ASSERT_TRUE(tmpFile.Valid());
    ScopedWinHandle liveFile = tmpFile.OpenReadWrite();
    ASSERT_TRUE(liveFile.Valid());
    // kernelbase!AreExternalFeatureDependenciesEnabled
    {
        ExpectBoolFalse(KB::InvokeAreExternalFeatureDependenciesEnabled(static_cast<std::uint32_t>(0)), "AreExternalFeatureDependenciesEnabled[invalid_b1]");
        ExpectBoolFalse(KB::InvokeAreExternalFeatureDependenciesEnabled(static_cast<std::uint32_t>(-42)), "AreExternalFeatureDependenciesEnabled[invalid_b2]");
    }
    // kernelbase!BaseCheckAppcompatCache
    {
        ExpectBoolFalse(KB::InvokeBaseCheckAppcompatCache(static_cast<std::uintptr_t>(1U), static_cast<std::uintptr_t>(1U), static_cast<std::uintptr_t>(1U), static_cast<std::uintptr_t>(1U)), "BaseCheckAppcompatCache[invalid_b1]");
        ExpectBoolFalse(KB::InvokeBaseCheckAppcompatCache(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), "BaseCheckAppcompatCache[invalid_b2]");
    }
    // kernelbase!BaseCheckAppcompatCacheEx
    {
        ExpectBoolFalse(KB::InvokeBaseCheckAppcompatCacheEx(L"123", liveFile.Get(), L"123", nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "BaseCheckAppcompatCacheEx[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b3{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b4{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b5{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b6{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b7{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b8{};
        ExpectBoolFalse(KB::InvokeBaseCheckAppcompatCacheEx(L"", MakeBogusHandle(), L"", c1_b3.data(), c1_b4.data(), c1_b5.data(), c1_b6.data(), c1_b7.data(), c1_b8.data()), "BaseCheckAppcompatCacheEx[invalid_b2]");
    }
    // kernelbase!BaseUpdateAppcompatCache
    {
        alignas(16) std::array<wchar_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        ExpectBoolFalse(KB::InvokeBaseUpdateAppcompatCache(c0_b0.data(), c0_b1.data(), static_cast<std::int32_t>(1U)), "BaseUpdateAppcompatCache[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        ExpectBoolFalse(KB::InvokeBaseUpdateAppcompatCache(c1_b0.data(), c1_b1.data(), static_cast<std::int32_t>(0)), "BaseUpdateAppcompatCache[invalid_b2]");
    }
    // kernelbase!BasepNotifyTrackingService
    {
        alignas(16) std::array<HANDLE, 64U> c0_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        ExpectNtErr(KB::InvokeBasepNotifyTrackingService(c0_b0.data(), c0_b1.data(), nullptr, c0_b3.data()), "BasepNotifyTrackingService[invalid_b1]");
        alignas(16) std::array<HANDLE, 64U> c1_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b3{};
        ExpectNtErr(KB::InvokeBasepNotifyTrackingService(c1_b0.data(), c1_b1.data(), MakeBogusHandle(), c1_b3.data()), "BasepNotifyTrackingService[invalid_b2]");
    }
    // kernelbase!CLOSE_LOCAL_HANDLE_INTERNAL
    {
        ExpectVoidOk(KB::InvokeCLOSE_LOCAL_HANDLE_INTERNAL(nullptr, nullptr), "CLOSE_LOCAL_HANDLE_INTERNAL[b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        ExpectVoidOk(KB::InvokeCLOSE_LOCAL_HANDLE_INTERNAL(MakeBogusHandle(), c1_b1.data()), "CLOSE_LOCAL_HANDLE_INTERNAL[b2]");
    }
    // kernelbase!ContinueDebugEvent
    {
        ExpectBoolFalse(KB::InvokeContinueDebugEvent(static_cast<std::uint32_t>(1U), static_cast<std::uint32_t>(1U), static_cast<std::uint32_t>(1U)), "ContinueDebugEvent[invalid_b1]");
    }
    // kernelbase!CreatePseudoConsoleAsUser
    {
        ExpectHrErr(KB::InvokeCreatePseudoConsoleAsUser(static_cast<std::uintptr_t>(1U), static_cast<std::int32_t>(1U), nullptr, nullptr, static_cast<std::uint32_t>(1U), nullptr), "CreatePseudoConsoleAsUser[invalid_b1]");
    }
    // kernelbase!DebugActiveProcess
    {
        ExpectBoolFalse(KB::InvokeDebugActiveProcess(static_cast<std::uint32_t>(1U)), "DebugActiveProcess[invalid_b1]");
    }
    // kernelbase!DebugActiveProcessStop
    {
        ExpectBoolFalse(KB::InvokeDebugActiveProcessStop(static_cast<std::uint32_t>(0)), "DebugActiveProcessStop[invalid_b1]");
    }
    // kernelbase!DsCrackNamesW
    {
        ExpectWin32Err(KB::InvokeDsCrackNamesW(nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), nullptr, nullptr), "DsCrackNamesW[invalid_b1]");
    }
    // kernelbase!DsGetDomainControllerInfoW
    {
        ExpectWin32Err(KB::InvokeDsGetDomainControllerInfoW(nullptr, nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr), "DsGetDomainControllerInfoW[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b3{};
        alignas(16) std::array<void*, 64U> c1_b4{};
        ExpectWin32Err(KB::InvokeDsGetDomainControllerInfoW(MakeBogusHandle(), L"", static_cast<std::uint32_t>(0), c1_b3.data(), c1_b4.data()), "DsGetDomainControllerInfoW[invalid_b2]");
    }
    // kernelbase!DsMakePasswordCredentialsW
    {
        ExpectNtErr(KB::InvokeDsMakePasswordCredentialsW(L"123", L"123", L"123", nullptr), "DsMakePasswordCredentialsW[invalid_b1]");
    }
    // kernelbase!DsUnBindW
    {
        alignas(16) std::array<HANDLE, 64U> c0_b0{};
        ExpectWin32Ok(KB::InvokeDsUnBindW(c0_b0.data()), "DsUnBindW[b1]");
        ExpectWin32Ok(KB::InvokeDsUnBindW(nullptr), "DsUnBindW[b2]");
    }
    // kernelbase!GetAppliedGPOListInternalA
    {
        ExpectWin32Err(KB::InvokeGetAppliedGPOListInternalA(static_cast<std::uint32_t>(0), "", nullptr, nullptr, nullptr), "GetAppliedGPOListInternalA[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b2{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b3{};
        alignas(16) std::array<void*, 64U> c1_b4{};
        ExpectWin32Err(KB::InvokeGetAppliedGPOListInternalA(static_cast<std::uint32_t>(0), "", c1_b2.data(), c1_b3.data(), c1_b4.data()), "GetAppliedGPOListInternalA[invalid_b2]");
    }
    // kernelbase!GetAppliedGPOListInternalW
    {
        const std::array<std::uint16_t, 16U> c0_u16_1{ 0U };
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        alignas(16) std::array<void*, 64U> c0_b4{};
        ExpectWin32Err(KB::InvokeGetAppliedGPOListInternalW(static_cast<std::int32_t>(0), c0_u16_1.data(), c0_b2.data(), c0_b3.data(), c0_b4.data()), "GetAppliedGPOListInternalW[invalid_b1]");
        const std::array<std::uint16_t, 16U> c1_u16_1{ L'1', L'2', L'3', 0U };
        alignas(16) std::array<std::uint8_t, 256U> c1_b2{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b3{};
        alignas(16) std::array<void*, 64U> c1_b4{};
        ExpectWin32Err(KB::InvokeGetAppliedGPOListInternalW(static_cast<std::int32_t>(0), c1_u16_1.data(), c1_b2.data(), c1_b3.data(), c1_b4.data()), "GetAppliedGPOListInternalW[invalid_b2]");
    }
    // kernelbase!GetGPOListInternalW
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint16_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint16_t, 256U> c0_b3{};
        ExpectBoolFalse(KB::InvokeGetGPOListInternalW(static_cast<std::uintptr_t>(0), c0_b1.data(), c0_b2.data(), c0_b3.data(), static_cast<std::uint32_t>(0), nullptr), "GetGPOListInternalW[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetGPOListInternalW(static_cast<std::uintptr_t>(0), nullptr, nullptr, nullptr, static_cast<std::uint32_t>(0), nullptr), "GetGPOListInternalW[invalid_b2]");
    }
    // kernelbase!GetNextFgPolicyRefreshInfoInternal
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        ExpectWin32Err(KB::InvokeGetNextFgPolicyRefreshInfoInternal(c0_b0.data(), nullptr), "GetNextFgPolicyRefreshInfoInternal[invalid_b1]");
        const std::array<std::uint16_t, 16U> c1_u16_0{ 0U };
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        ExpectBoolFalse(KB::InvokeGetNextFgPolicyRefreshInfoInternal(c1_u16_0.data(), c1_b1.data()), "GetNextFgPolicyRefreshInfoInternal[invalid_b2]");
    }
    // kernelbase!GetPreviousFgPolicyRefreshInfoInternal
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        ExpectWin32Err(KB::InvokeGetPreviousFgPolicyRefreshInfoInternal(c0_b0.data(), nullptr), "GetPreviousFgPolicyRefreshInfoInternal[invalid_b1]");
        const std::array<std::uint16_t, 16U> c1_u16_0{ 0U };
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        ExpectBoolFalse(KB::InvokeGetPreviousFgPolicyRefreshInfoInternal(c1_u16_0.data(), c1_b1.data()), "GetPreviousFgPolicyRefreshInfoInternal[invalid_b2]");
    }
    // kernelbase!GetPtrCalDataArray
    {
        ExpectBoolFalse(KB::InvokeGetPtrCalDataArray(static_cast<std::uint32_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uint32_t>(0)), "GetPtrCalDataArray[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetPtrCalDataArray(static_cast<std::uint32_t>(-42), static_cast<std::uintptr_t>(0), static_cast<std::uint32_t>(0)), "GetPtrCalDataArray[invalid_b2]");
    }
    // kernelbase!GuardCheckLongJumpTarget
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectBoolTrue(KB::InvokeGuardCheckLongJumpTarget(c0_b0.data(), static_cast<std::int32_t>(1U)), "GuardCheckLongJumpTarget[b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        ExpectBoolTrue(KB::InvokeGuardCheckLongJumpTarget(c1_b0.data(), static_cast<std::int32_t>(0)), "GuardCheckLongJumpTarget[b2]");
    }
    // kernelbase!InterlockedPushListSListEx
    {
        alignas(16) SLIST_HEADER c0_b0{};
        alignas(16) SLIST_ENTRY c0_b1{};
        alignas(16) SLIST_ENTRY c0_b2{};
        ExpectPtrNull(KB::InvokeInterlockedPushListSListEx(&c0_b0, &c0_b1, &c0_b2, static_cast<std::uint32_t>(16U)), "InterlockedPushListSListEx[invalid_b1]");
    }
    // kernelbase!IsSyncForegroundPolicyRefresh
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b2{};
        ExpectBoolTrue(KB::InvokeIsSyncForegroundPolicyRefresh(static_cast<std::uint32_t>(0), nullptr, c0_b2.data()), "IsSyncForegroundPolicyRefresh[b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        alignas(16) std::array<std::uint16_t, 256U> c1_b2{};
        ExpectBoolTrue(KB::InvokeIsSyncForegroundPolicyRefresh(static_cast<std::uint32_t>(0), c1_b1.data(), c1_b2.data()), "IsSyncForegroundPolicyRefresh[b2]");
    }
    // kernelbase!PcwCompleteNotification
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectNtErr(KB::InvokePcwCompleteNotification(c0_b0.data(), static_cast<std::uintptr_t>(1U), static_cast<std::int32_t>(1U), static_cast<std::uintptr_t>(1U), static_cast<std::int32_t>(1U)), "PcwCompleteNotification[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        ExpectNtErr(KB::InvokePcwCompleteNotification(c1_b0.data(), static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0)), "PcwCompleteNotification[invalid_b2]");
    }
    // kernelbase!SHCoCreateInstance
    {
        const GUID c0_g1{ 0xFFFFFFFFU, 0xFFFFU, 0xFFFFU, { 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU } };
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        const GUID c0_g3{ 0xFFFFFFFFU, 0xFFFFU, 0xFFFFU, { 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU } };
        alignas(16) std::array<void*, 64U> c0_b4{};
        ExpectHrErr(KB::InvokeSHCoCreateInstance(L"CBNT_Test_Alpha_123", &c0_g1, c0_b2.data(), &c0_g3, c0_b4.data()), "SHCoCreateInstance[invalid_b1]");
    }
    // kernelbase!SHLoadIndirectStringInternal
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        ExpectHrErr(KB::InvokeSHLoadIndirectStringInternal(nullptr, L"123", static_cast<std::size_t>(0), c0_b3.data()), "SHLoadIndirectStringInternal[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b3{};
        ExpectBoolFalse(KB::InvokeSHLoadIndirectStringInternal(c1_b0.data(), L"", static_cast<std::size_t>(0), c1_b3.data()), "SHLoadIndirectStringInternal[invalid_b2]");
    }
    // kernelbase!TestControlReporting
    {
        ExpectVoidOk(KB::InvokeTestControlReporting(nullptr), "TestControlReporting[b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        ExpectVoidOk(KB::InvokeTestControlReporting(c1_b0.data()), "TestControlReporting[b2]");
    }
    // kernelbase!TestQueryData
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        ExpectBoolFalse(KB::InvokeTestQueryData(c0_b0.data(), static_cast<std::uint32_t>(0), static_cast<std::int32_t>(0), c0_b3.data()), "TestQueryData[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b0.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<std::uint8_t, 256U> c1_b3{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b3.data(), &sz, sizeof(sz)); }
        ExpectBoolFalse(KB::InvokeTestQueryData(c1_b0.data(), static_cast<std::uint32_t>(0), static_cast<std::int32_t>(0), c1_b3.data()), "TestQueryData[invalid_b2]");
    }
    // kernelbase!TestRecoverResults
    {
        ExpectHrErr(KB::InvokeTestRecoverResults(nullptr), "TestRecoverResults[invalid_b1]");
        alignas(16) std::array<void*, 64U> c1_b0{};
        ExpectHrErr(KB::InvokeTestRecoverResults(c1_b0.data()), "TestRecoverResults[invalid_b2]");
    }
    // kernelbase!TestReport
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectVoidOk(KB::InvokeTestReport(c0_b0.data()), "TestReport[b1]");
        ExpectVoidOk(KB::InvokeTestReport(nullptr), "TestReport[b2]");
    }
    // kernelbase!TestUnlockData
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        ExpectVoidOk(KB::InvokeTestUnlockData(c0_b0.data(), static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data()), "TestUnlockData[b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b0.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<std::uint8_t, 256U> c1_b2{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b2.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<std::uint8_t, 256U> c1_b3{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b3.data(), &sz, sizeof(sz)); }
        ExpectVoidOk(KB::InvokeTestUnlockData(c1_b0.data(), static_cast<std::uint32_t>(0), c1_b2.data(), c1_b3.data()), "TestUnlockData[b2]");
    }
    // kernelbase!WilFailureWatcherResume
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectVoidOk(KB::InvokeWilFailureWatcherResume(c0_b0.data()), "WilFailureWatcherResume[b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b0.data(), &sz, sizeof(sz)); }
        ExpectVoidOk(KB::InvokeWilFailureWatcherResume(c1_b0.data()), "WilFailureWatcherResume[b2]");
    }
    // kernelbase!Wow64GetThreadContext
    {
        ExpectBoolFalse(KB::InvokeWow64GetThreadContext(nullptr, nullptr), "Wow64GetThreadContext[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        ExpectBoolFalse(KB::InvokeWow64GetThreadContext(MakeBogusHandle(), c1_b1.data()), "Wow64GetThreadContext[invalid_b2]");
    }
    // kernelbase!Wow64SetThreadContext
    {
        ExpectBoolFalse(KB::InvokeWow64SetThreadContext(nullptr, nullptr), "Wow64SetThreadContext[invalid_b1]");
    }
    // kernelbase!Wow64SuspendThread
    {
        ExpectValEq(KB::InvokeWow64SuspendThread(nullptr), 0xFFFFFFFFU, "Wow64SuspendThread[invalid_b1]");
    }
}
