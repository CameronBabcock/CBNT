/// @file FuncRaii_Kernel32_ProcessThreadSyncPss.cpp
/// @brief Strongly-typed C++23 RAII functional and boundary Google Tests for `kernel32.dll` (Process, Thread, RtlCaptureContext, Sync, Job, PSS & UMS).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>
#include <TestHelpers.h>

#include <Layers/Kernel32Exports.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <TlHelp32.h>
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
namespace K32 = CbNt::Layers::Kernel32;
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
DWORD WINAPI K32SuspendWorker(void* param) noexcept
{
    if (param != nullptr)
    {
        ::WaitForSingleObject(static_cast<HANDLE>(param), 5000U);
    }
    return 0U;
}
void CALLBACK K32TimerQueueCb(void*, BOOLEAN) noexcept {}
void CALLBACK K32WaitCb(void*, BOOLEAN) noexcept {}
} // namespace

TEST(Func_RaiiKernel32_ProcessThreadSyncPss, LiveProcessThreadRtlCaptureSyncJobPssAndProfiling)
{
    ScopedHandleLeakGuard leakGuard;

    // 1. Unowned ambiguous fixes: GetProcessInformation, GetThreadInformation + GetProcessMitigationPolicy + GetProcessDEPPolicy
    {
        MEMORY_PRIORITY_INFORMATION pMpi{};
        ExpectBoolTrue(K32::InvokeGetProcessInformation(::GetCurrentProcess(), static_cast<std::uint32_t>(ProcessMemoryPriority), &pMpi, sizeof(pMpi)), "GetProcessInformation[mem_priority]");
        PROCESS_LEAP_SECOND_INFO pLeap{};
        ExpectBoolTrue(K32::InvokeGetProcessInformation(::GetCurrentProcess(), static_cast<std::uint32_t>(ProcessLeapSecondInfo), &pLeap, sizeof(pLeap)), "GetProcessInformation[leap_second]");
        ExpectBoolFalse(K32::InvokeGetProcessInformation(nullptr, static_cast<std::uint32_t>(ProcessMemoryPriority), &pMpi, sizeof(pMpi)), "GetProcessInformation[null]");

        MEMORY_PRIORITY_INFORMATION tMpi{};
        ExpectBoolTrue(K32::InvokeGetThreadInformation(::GetCurrentThread(), static_cast<std::uint32_t>(ThreadMemoryPriority), &tMpi, sizeof(tMpi)), "GetThreadInformation[mem_priority]");
        THREAD_POWER_THROTTLING_STATE tPwr{};
        tPwr.Version = THREAD_POWER_THROTTLING_CURRENT_VERSION;
#if defined(_M_X64)
        ExpectBoolTrue(K32::InvokeGetThreadInformation(::GetCurrentThread(), static_cast<std::uint32_t>(ThreadPowerThrottling), &tPwr, sizeof(tPwr)), "GetThreadInformation[power_throttling_x64]");
#else
        ExpectBoolFalse(K32::InvokeGetThreadInformation(::GetCurrentThread(), static_cast<std::uint32_t>(ThreadPowerThrottling), &tPwr, sizeof(tPwr)), "GetThreadInformation[power_throttling_wow64]");
#endif
        ExpectBoolFalse(K32::InvokeGetThreadInformation(nullptr, static_cast<std::uint32_t>(ThreadMemoryPriority), &tMpi, sizeof(tMpi)), "GetThreadInformation[null]");

        PROCESS_MITIGATION_DEP_POLICY depPol{};
        ExpectBoolTrue(K32::InvokeGetProcessMitigationPolicy(::GetCurrentProcess(), static_cast<std::uint32_t>(ProcessDEPPolicy), &depPol, sizeof(depPol)), "GetProcessMitigationPolicy[dep]");
        PROCESS_MITIGATION_ASLR_POLICY aslrPol{};
        ExpectBoolTrue(K32::InvokeGetProcessMitigationPolicy(::GetCurrentProcess(), static_cast<std::uint32_t>(ProcessASLRPolicy), &aslrPol, sizeof(aslrPol)), "GetProcessMitigationPolicy[aslr]");

        std::uint32_t depFl = 0U;
        std::int32_t depPerm = 0;
        ExpectBoolTrue(K32::InvokeGetProcessDEPPolicy(::GetCurrentProcess(), &depFl, &depPerm), "GetProcessDEPPolicy[self]");
        ExpectBoolFalse(K32::InvokeGetProcessDEPPolicy(MakeBogusHandle(), &depFl, &depPerm), "GetProcessDEPPolicy[invalid]");
    }

    // 2. RtlCaptureContext (BOTH x64 AND Win32 — extra_drop_to_0_w32_only!) + RtlIsEcCode / RtlLookupFunctionEntry (x64-only!)
    {
        AlignedContextBuf cap1{};
        ExpectVoidOk(K32::InvokeRtlCaptureContext(&cap1.hdr), "RtlCaptureContext[live1]");
        EXPECT_NE(cap1.hdr.ContextFlags, 0U);
        AlignedContextBuf cap2{};
        ExpectVoidOk(K32::InvokeRtlCaptureContext(&cap2.hdr), "RtlCaptureContext[live2]");
        EXPECT_NE(cap2.hdr.ContextFlags, 0U);

#if defined(_M_X64)
        ExpectLowByteFalse(K32::InvokeRtlIsEcCode(0ULL), "RtlIsEcCode[zero]");
        ExpectLowByteFalse(K32::InvokeRtlIsEcCode(static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(&K32SuspendWorker))), "RtlIsEcCode[native_fn]");

        std::uint64_t imgBase = 0ULL;
        ExpectValNe(K32::InvokeRtlLookupFunctionEntry(static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(&K32SuspendWorker)), &imgBase, nullptr), 0U, "RtlLookupFunctionEntry[live_fn]");
        EXPECT_NE(imgBase, 0ULL);
        ExpectBoolFalse(K32::InvokeRtlLookupFunctionEntry(0ULL, &imgBase, nullptr), "RtlLookupFunctionEntry[zero]");
#else
        {
            const auto m1 = K32::ResolveRtlIsEcCode();
            EXPECT_FALSE(m1.has_value());
            if (!m1) { EXPECT_EQ(m1.error().code, CbNt::LoadErrorCode::ExportNotFound); }
            const auto m2 = K32::ResolveRtlLookupFunctionEntry();
            EXPECT_FALSE(m2.has_value());
            if (!m2) { EXPECT_EQ(m2.error().code, CbNt::LoadErrorCode::ExportNotFound); }
        }
#endif
    }

    // 3. Process / Thread identity, handles, IO counters, Context, Suspend/Resume, Thread Profiling, WriteWatch, DelayLoad
    {
        ExpectValEq(K32::InvokeGetCurrentThread(), ::GetCurrentThread(), "GetCurrentThread[live]");
        ExpectValEq(K32::InvokeGetProcessId(::GetCurrentProcess()), static_cast<std::uint32_t>(::GetCurrentProcessId()), "GetProcessId[self]");
        ExpectValEq(K32::InvokeGetThreadId(::GetCurrentThread()), static_cast<std::uint32_t>(::GetCurrentThreadId()), "GetThreadId[self]");
        ExpectValEq(K32::InvokeGetProcessIdOfThread(::GetCurrentThread()), static_cast<std::uint32_t>(::GetCurrentProcessId()), "GetProcessIdOfThread[self]");
        ExpectBoolFalse(K32::InvokeGetProcessIdOfThread(MakeBogusHandle()), "GetProcessIdOfThread[invalid]");

        std::uintptr_t lowStk = 0U, highStk = 0U;
        ExpectVoidOk(K32::InvokeGetCurrentThreadStackLimits(&lowStk, &highStk), "GetCurrentThreadStackLimits[live]");
        EXPECT_LT(lowStk, highStk);

        const auto rOp = K32::InvokeOpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, ::GetCurrentProcessId());
        ExpectPtrNonNull(rOp, "OpenProcess[self]");
        ScopedWinHandle hProc(rOp.value_or(nullptr));
        ASSERT_TRUE(hProc.Valid());

        const auto rOt = K32::InvokeOpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, ::GetCurrentThreadId());
        ExpectPtrNonNull(rOt, "OpenThread[self]");
        ScopedWinHandle hTh(rOt.value_or(nullptr));
        ASSERT_TRUE(hTh.Valid());

        HANDLE hDup = nullptr;
        ExpectBoolTrue(K32::InvokeDuplicateHandle(::GetCurrentProcess(), hProc.Get(), ::GetCurrentProcess(), &hDup, 0U, FALSE, DUPLICATE_SAME_ACCESS), "DuplicateHandle[live]");
        ASSERT_NE(hDup, nullptr);
        std::uint32_t hFl = 0U;
        ExpectBoolTrue(K32::InvokeGetHandleInformation(hDup, &hFl), "GetHandleInformation[live]");
        ExpectBoolFalse(K32::InvokeGetHandleInformation(MakeBogusHandle(), &hFl), "GetHandleInformation[invalid]");
        ExpectBoolTrue(K32::InvokeSetHandleInformation(hDup, HANDLE_FLAG_INHERIT, 0U), "SetHandleInformation[live]");
        ::CloseHandle(hDup);

        std::uint32_t exCode = 0U;
        ExpectBoolTrue(K32::InvokeGetExitCodeProcess(::GetCurrentProcess(), &exCode), "GetExitCodeProcess[self]");
        ExpectBoolTrue(K32::InvokeGetExitCodeThread(::GetCurrentThread(), &exCode), "GetExitCodeThread[self]");
        ExpectBoolFalse(K32::InvokeGetExitCodeThread(MakeBogusHandle(), &exCode), "GetExitCodeThread[invalid]");

        IO_COUNTERS ioc{};
        ExpectBoolTrue(K32::InvokeGetProcessIoCounters(::GetCurrentProcess(), &ioc), "GetProcessIoCounters[self]");
        std::uint32_t hCnt = 0U;
        ExpectBoolTrue(K32::InvokeGetProcessHandleCount(::GetCurrentProcess(), &hCnt), "GetProcessHandleCount[self]");
        ExpectValNe(K32::InvokeGetProcessVersion(::GetCurrentProcessId()), 0U, "GetProcessVersion[self]");

        std::int32_t boostDis = 0, ioPend = 0, isCrit = 0, isWow = 0, remDbg = 0;
        ExpectBoolTrue(K32::InvokeGetProcessPriorityBoost(::GetCurrentProcess(), &boostDis), "GetProcessPriorityBoost[self]");
        ExpectBoolTrue(K32::InvokeGetThreadPriorityBoost(::GetCurrentThread(), &boostDis), "GetThreadPriorityBoost[self]");
        ExpectBoolFalse(K32::InvokeGetThreadPriorityBoost(MakeBogusHandle(), &boostDis), "GetThreadPriorityBoost[invalid]");
        ExpectBoolTrue(K32::InvokeGetThreadIOPendingFlag(::GetCurrentThread(), &ioPend), "GetThreadIOPendingFlag[self]");
        ExpectBoolFalse(K32::InvokeGetThreadIOPendingFlag(MakeBogusHandle(), &ioPend), "GetThreadIOPendingFlag[invalid]");
        ExpectValEq(K32::InvokeGetThreadErrorMode(), static_cast<std::uint32_t>(::GetThreadErrorMode()), "GetThreadErrorMode[live]");

        wchar_t* descOut = nullptr;
        ExpectHrOk(K32::InvokeGetThreadDescription(::GetCurrentThread(), &descOut), "GetThreadDescription[self]");
        if (descOut != nullptr) { ::LocalFree(descOut); }

        GROUP_AFFINITY ga{};
        ExpectBoolTrue(K32::InvokeGetThreadGroupAffinity(::GetCurrentThread(), &ga), "GetThreadGroupAffinity[self]");
        std::uint16_t grpCnt = 0U;
        ExpectBoolFalse(K32::InvokeGetProcessGroupAffinity(::GetCurrentProcess(), &grpCnt, nullptr), "GetProcessGroupAffinity[size_query]");
        std::vector<std::uint16_t> grpArr(grpCnt > 0U ? grpCnt : 4U, 0U);
        grpCnt = static_cast<std::uint16_t>(grpArr.size());
        ExpectBoolTrue(K32::InvokeGetProcessGroupAffinity(::GetCurrentProcess(), &grpCnt, grpArr.data()), "GetProcessGroupAffinity[fill]");

        std::uint32_t affMode = 0U, sessId = 0U;
        ExpectBoolTrue(K32::InvokeQueryProcessAffinityUpdateMode(::GetCurrentProcess(), &affMode), "QueryProcessAffinityUpdateMode[self]");
        ExpectBoolTrue(K32::InvokeProcessIdToSessionId(::GetCurrentProcessId(), &sessId), "ProcessIdToSessionId[self]");
        ExpectBoolTrue(K32::InvokeIsProcessCritical(::GetCurrentProcess(), &isCrit), "IsProcessCritical[self]");
        ExpectBoolTrue(K32::InvokeIsWow64Process(::GetCurrentProcess(), &isWow), "IsWow64Process[self]");
        std::uint16_t pm = 0U, nm = 0U;
        ExpectBoolTrue(K32::InvokeIsWow64Process2(::GetCurrentProcess(), &pm, &nm), "IsWow64Process2[self]");
        ExpectBoolTrue(K32::InvokeCheckRemoteDebuggerPresent(::GetCurrentProcess(), &remDbg), "CheckRemoteDebuggerPresent[self]");

        FILETIME ft1{}, ft2{}, ft3{}, ft4{};
        ExpectBoolTrue(K32::InvokeGetProcessTimes(::GetCurrentProcess(), &ft1, &ft2, &ft3, &ft4), "GetProcessTimes[self]");
        ExpectBoolTrue(K32::InvokeGetThreadTimes(::GetCurrentThread(), &ft1, &ft2, &ft3, &ft4), "GetThreadTimes[self]");

        std::array<char, MAX_PATH> imgA{};
        std::uint32_t imgALen = static_cast<std::uint32_t>(imgA.size());
        ExpectBoolTrue(K32::InvokeQueryFullProcessImageNameA(::GetCurrentProcess(), 0U, imgA.data(), &imgALen), "QueryFullProcessImageNameA[self]");
        std::array<wchar_t, MAX_PATH> imgW{};
        std::uint32_t imgWLen = static_cast<std::uint32_t>(imgW.size());
        ExpectBoolTrue(K32::InvokeQueryFullProcessImageNameW(::GetCurrentProcess(), PROCESS_NAME_NATIVE, imgW.data(), &imgWLen), "QueryFullProcessImageNameW[self]");

        ExpectVoidOk(K32::InvokeOutputDebugStringA(""), "OutputDebugStringA[empty]");
        ExpectVoidOk(K32::InvokeOutputDebugStringW(L""), "OutputDebugStringW[empty]");
        ExpectVoidOk(K32::InvokeOutputDebugStringW(L"cbnt_k32"), "OutputDebugStringW[live]");
        ExpectVoidOk(K32::InvokeFlushProcessWriteBuffers(), "FlushProcessWriteBuffers[live]");

        // Suspended worker thread: SuspendThread, GetThreadContext, SetThreadContext, ResumeThread
        ScopedSyncEvent stopEv(true, false);
        ASSERT_TRUE(stopEv.Valid());
        ScopedWinHandle worker(::CreateThread(nullptr, 0U, &K32SuspendWorker, stopEv.Get(), CREATE_SUSPENDED, nullptr));
        ASSERT_TRUE(worker.Valid());
        ExpectValEq(K32::InvokeSuspendThread(worker.Get()), 1U, "SuspendThread[inc]");
        AlignedContextBuf ctxBuf{};
        ctxBuf.hdr.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
        ExpectBoolTrue(K32::InvokeGetThreadContext(worker.Get(), &ctxBuf.hdr), "GetThreadContext[live]");
        ExpectBoolFalse(K32::InvokeGetThreadContext(MakeBogusHandle(), &ctxBuf.hdr), "GetThreadContext[invalid]");
        ExpectBoolTrue(K32::InvokeSetThreadContext(worker.Get(), &ctxBuf.hdr), "SetThreadContext[live]");
        ExpectValEq(K32::InvokeResumeThread(worker.Get()), 2U, "ResumeThread[dec1]");
        ExpectValEq(K32::InvokeResumeThread(worker.Get()), 1U, "ResumeThread[dec2]");
        ::SetEvent(stopEv.Get());
        ::WaitForSingleObject(worker.Get(), 5000U);

        // InitializeContext2, CopyContext, LocateXStateFeature
        std::uint32_t ctx2Len = 0U;
        void* ctx2Ptr = nullptr;
        ExpectBoolFalse(K32::InvokeInitializeContext2(nullptr, CONTEXT_ALL, &ctx2Ptr, &ctx2Len, 0ULL), "InitializeContext2[size_query]");
        if (ctx2Len > 0U)
        {
            std::vector<std::uint8_t> cMem(ctx2Len + 64U, 0U);
            void* cMemA = std::bit_cast<void*>((std::bit_cast<std::uintptr_t>(cMem.data()) + 63U) & ~std::uintptr_t{ 63U });
            ExpectBoolTrue(K32::InvokeInitializeContext2(cMemA, CONTEXT_CONTROL, &ctx2Ptr, &ctx2Len, 0ULL), "InitializeContext2[fill]");
            std::vector<std::uint8_t> cDst(ctx2Len + 64U, 0U);
            void* cDstA = std::bit_cast<void*>((std::bit_cast<std::uintptr_t>(cDst.data()) + 63U) & ~std::uintptr_t{ 63U });
            void* dstPtr = nullptr;
            std::uint32_t dstLen = ctx2Len;
            if (K32::InvokeInitializeContext2(cDstA, CONTEXT_CONTROL, &dstPtr, &dstLen, 0ULL).value_or(0) != 0)
            {
                ExpectBoolTrue(K32::InvokeCopyContext(static_cast<CONTEXT*>(dstPtr), CONTEXT_CONTROL, static_cast<CONTEXT*>(ctx2Ptr)), "CopyContext[live]");
            }
            std::uint32_t featLen = 0U;
            ExpectPtrNonNull(K32::InvokeLocateXStateFeature(static_cast<CONTEXT*>(ctx2Ptr), 0U, &featLen), "LocateXStateFeature[sse]");
        }

        // Thread Profiling (live RAII: Enable -> Query -> Read -> Disable!)
        HANDLE hProf = nullptr;
        const auto rProf = K32::InvokeEnableThreadProfiling(::GetCurrentThread(), 0U, 0ULL, &hProf);
        if (rProf.has_value() && *rProf == ERROR_SUCCESS && hProf != nullptr)
        {
            ExpectWin32Ok(rProf, "EnableThreadProfiling[live]");
            std::uint8_t profEn = 0U;
            ExpectWin32Ok(K32::InvokeQueryThreadProfiling(::GetCurrentThread(), &profEn), "QueryThreadProfiling[live]");
            PERFORMANCE_DATA perfData{};
            perfData.Size = sizeof(perfData);
            perfData.Version = PERFORMANCE_DATA_VERSION;
            ExpectWin32Ok(K32::InvokeReadThreadProfilingData(hProf, READ_THREAD_PROFILING_FLAG_DISPATCHING, &perfData), "ReadThreadProfilingData[live]");
            ExpectWin32Ok(K32::InvokeDisableThreadProfiling(hProf), "DisableThreadProfiling[live]");
        }
        else
        {
            std::uint8_t dummyProfEnFb = 0U;
            PERFORMANCE_DATA badPerfFb{};
            badPerfFb.Size = 0U;
            ExpectWin32Err(K32::InvokeQueryThreadProfiling(MakeBogusHandle(), &dummyProfEnFb), "QueryThreadProfiling[invalid_fb]");
            ExpectWin32Err(K32::InvokeReadThreadProfilingData(nullptr, 0U, &badPerfFb), "ReadThreadProfilingData[invalid_fb]");
        }
        std::uint8_t dummyProfEn = 0U;
        PERFORMANCE_DATA badPerf{};
        badPerf.Size = 0U;
        ExpectWin32Err(K32::InvokeQueryThreadProfiling(MakeBogusHandle(), &dummyProfEn), "QueryThreadProfiling[invalid]");
        ExpectWin32Err(K32::InvokeReadThreadProfilingData(nullptr, 0U, &badPerf), "ReadThreadProfilingData[invalid]");

        // GetWriteWatch / ResetWriteWatch
        void* wwMem = ::VirtualAlloc(nullptr, 4096U, MEM_RESERVE | MEM_COMMIT | MEM_WRITE_WATCH, PAGE_READWRITE);
        ASSERT_NE(wwMem, nullptr);
        static_cast<std::uint8_t*>(wwMem)[0] = 1U;
        std::array<void*, 8U> wwAddrs{};
        std::uintptr_t wwCnt = wwAddrs.size();
        std::uint32_t wwGran = 0U;
        ExpectWin32Ok(K32::InvokeGetWriteWatch(0U, wwMem, 4096U, wwAddrs.data(), &wwCnt, &wwGran), "GetWriteWatch[live]");
        ExpectWin32Ok(K32::InvokeResetWriteWatch(wwMem, 4096U), "ResetWriteWatch[live]");
        ::VirtualFree(wwMem, 0U, MEM_RELEASE);

        HMODULE hK32 = ::GetModuleHandleW(L"kernel32.dll");
        ExpectNtErr(K32::InvokeResolveDelayLoadsFromDll(hK32, "cbnt_none.dll", 0U), "ResolveDelayLoadsFromDll[missing]");
        ExpectNtErr(K32::InvokeResolveDelayLoadsFromDll(hK32, "", 0U), "ResolveDelayLoadsFromDll[empty]");
    }

    // 4. Sync, Event/Mutex/Semaphore/Timer/Wait/Barrier/CV/SList/TLS/FLS, Job Objects, Threadpool, ProcThreadAttr, PSS
    {
        const std::string evNameA = "Local\\CbntK32Ev_" + std::to_string(::GetCurrentProcessId()) + "_" + std::to_string(NextFixtureSequence());
        ScopedSyncEvent ev(true, false);
        ASSERT_TRUE(ev.Valid());
        ExpectBoolTrue(K32::InvokeSetEvent(ev.Get()), "SetEvent[live]");
        ExpectBoolFalse(K32::InvokeSetEvent(MakeBogusHandle()), "SetEvent[invalid]");
        ExpectBoolTrue(K32::InvokeResetEvent(ev.Get()), "ResetEvent[live]");
        ExpectBoolTrue(K32::InvokePulseEvent(ev.Get()), "PulseEvent[live]");
        ExpectBoolFalse(K32::InvokePulseEvent(MakeBogusHandle()), "PulseEvent[invalid]");
        ExpectValEq(K32::InvokeSignalObjectAndWait(ev.Get(), ev.Get(), 1000U, FALSE), static_cast<std::uint32_t>(WAIT_OBJECT_0), "SignalObjectAndWait[live]");

        HANDLE hEvNamed = ::CreateEventA(nullptr, TRUE, FALSE, evNameA.c_str());
        ASSERT_NE(hEvNamed, nullptr);
        ScopedWinHandle evNamed(hEvNamed);
        const auto rOea = K32::InvokeOpenEventA(EVENT_ALL_ACCESS, FALSE, evNameA.c_str());
        ExpectPtrNonNull(rOea, "OpenEventA[live]");
        if (rOea.has_value() && *rOea != nullptr) { ::CloseHandle(*rOea); }

        // RegisterWaitForSingleObject + UnregisterWait
        HANDLE hWait = nullptr;
        ASSERT_NE(::RegisterWaitForSingleObject(&hWait, evNamed.Get(), &K32WaitCb, nullptr, INFINITE, WT_EXECUTEONLYONCE), 0);
        ExpectBoolTrue(K32::InvokeUnregisterWait(hWait), "UnregisterWait[live]");

        // Mutex A + ReleaseMutex
        const std::string mtxNameA = "Local\\CbntK32Mtx_" + std::to_string(::GetCurrentProcessId()) + "_" + std::to_string(NextFixtureSequence());
        HANDLE hMtxRaw = ::CreateMutexA(nullptr, TRUE, mtxNameA.c_str());
        ASSERT_NE(hMtxRaw, nullptr);
        ScopedWinHandle hMtx(hMtxRaw);
        const auto rOpenMtx = K32::InvokeOpenMutexA(MUTEX_ALL_ACCESS, FALSE, mtxNameA.c_str());
        ExpectPtrNonNull(rOpenMtx, "OpenMutexA[live]");
        if (rOpenMtx.has_value() && *rOpenMtx != nullptr) { ::CloseHandle(*rOpenMtx); }
        ExpectBoolTrue(K32::InvokeReleaseMutex(hMtx.Get()), "ReleaseMutex[live]");

        // Semaphores A/W/ExA + OpenSemaphoreA + ReleaseSemaphore
        const std::string semA = "Local\\CbntK32SemA_" + std::to_string(NextFixtureSequence());
        const auto rSa = K32::InvokeCreateSemaphoreA(nullptr, 1, 4, semA.c_str());
        ExpectPtrNonNull(rSa, "CreateSemaphoreA[live]");
        ScopedWinHandle hSa(rSa.value_or(nullptr));
        if (hSa.Valid())
        {
            const auto rOpenSa = K32::InvokeOpenSemaphoreA(SEMAPHORE_ALL_ACCESS, FALSE, semA.c_str());
            ExpectPtrNonNull(rOpenSa, "OpenSemaphoreA[live]");
            if (rOpenSa.has_value() && *rOpenSa != nullptr) { ::CloseHandle(*rOpenSa); }
            std::int32_t prevCnt = 0;
            ExpectBoolTrue(K32::InvokeReleaseSemaphore(hSa.Get(), 1, &prevCnt), "ReleaseSemaphore[live]");
        }
        const auto rSw = K32::InvokeCreateSemaphoreW(nullptr, 1, 2, nullptr);
        ExpectPtrNonNull(rSw, "CreateSemaphoreW[live]");
        if (rSw.has_value() && *rSw != nullptr) { ::CloseHandle(*rSw); }
        const auto rSxa = K32::InvokeCreateSemaphoreExA(nullptr, 1, 2, nullptr, 0U, SEMAPHORE_ALL_ACCESS);
        ExpectPtrNonNull(rSxa, "CreateSemaphoreExA[live]");
        if (rSxa.has_value() && *rSxa != nullptr) { ::CloseHandle(*rSxa); }

        // WaitableTimer A/W + CancelWaitableTimer + TimerQueue
        const std::string tmA = "Local\\CbntK32TmA_" + std::to_string(NextFixtureSequence());
        const auto rTmA = K32::InvokeCreateWaitableTimerExA(nullptr, tmA.c_str(), CREATE_WAITABLE_TIMER_MANUAL_RESET, TIMER_ALL_ACCESS);
        ExpectPtrNonNull(rTmA, "CreateWaitableTimerExA[live]");
        ScopedWinHandle hTmA(rTmA.value_or(nullptr));
        if (hTmA.Valid())
        {
            const auto rOpTmA = K32::InvokeOpenWaitableTimerA(TIMER_ALL_ACCESS, FALSE, tmA.c_str());
            ExpectPtrNonNull(rOpTmA, "OpenWaitableTimerA[live]");
            if (rOpTmA.has_value() && *rOpTmA != nullptr) { ::CloseHandle(*rOpTmA); }
            const std::wstring tmW(tmA.begin(), tmA.end());
            const auto rOpTmW = K32::InvokeOpenWaitableTimerW(TIMER_ALL_ACCESS, FALSE, tmW.c_str());
            ExpectPtrNonNull(rOpTmW, "OpenWaitableTimerW[live]");
            if (rOpTmW.has_value() && *rOpTmW != nullptr) { ::CloseHandle(*rOpTmW); }

            LARGE_INTEGER due{};
            due.QuadPart = -10000LL;
            ExpectBoolTrue(K32::InvokeSetWaitableTimer(hTmA.Get(), &due, 0, nullptr, nullptr, FALSE), "SetWaitableTimer[live]");
            ExpectBoolTrue(K32::InvokeSetWaitableTimerEx(hTmA.Get(), &due, 0, nullptr, nullptr, nullptr, 0U), "SetWaitableTimerEx[live]");
            ExpectBoolTrue(K32::InvokeCancelWaitableTimer(hTmA.Get()), "CancelWaitableTimer[live]");
        }

        HANDLE hTq = ::CreateTimerQueue();
        ASSERT_NE(hTq, nullptr);
        HANDLE hTqt = nullptr;
        ASSERT_NE(::CreateTimerQueueTimer(&hTqt, hTq, &K32TimerQueueCb, nullptr, 60000U, 0U, WT_EXECUTEDEFAULT), 0);
        ExpectBoolTrue(K32::InvokeChangeTimerQueueTimer(hTq, hTqt, 120000U, 0U), "ChangeTimerQueueTimer[live]");
        ExpectBoolTrue(K32::InvokeCancelTimerQueueTimer(hTq, hTqt), "CancelTimerQueueTimer[live]");
        ExpectBoolFalse(K32::InvokeCancelTimerQueueTimer(hTq, nullptr), "CancelTimerQueueTimer[null]");
        ExpectBoolTrue(K32::InvokeDeleteTimerQueue(hTq), "DeleteTimerQueue[live]");

        // CV, Barrier, SList, Threadpool Stack Info, ProcThreadAttributeList, TLS, FLS
        CONDITION_VARIABLE cv{};
        ExpectVoidOk(K32::InvokeInitializeConditionVariable(&cv), "InitializeConditionVariable[live]");
        SYNCHRONIZATION_BARRIER bar{};
        ExpectBoolTrue(K32::InvokeInitializeSynchronizationBarrier(&bar, 1, 0), "InitializeSynchronizationBarrier[live]");
        ExpectBoolTrue(K32::InvokeEnterSynchronizationBarrier(&bar, SYNCHRONIZATION_BARRIER_FLAGS_NO_DELETE), "EnterSynchronizationBarrier[live]");
        ExpectBoolTrue(K32::InvokeDeleteSynchronizationBarrier(&bar), "DeleteSynchronizationBarrier[live]");

        alignas(16) SLIST_HEADER slHead{};
        ExpectVoidOk(K32::InvokeInitializeSListHead(&slHead), "InitializeSListHead[live]");
        alignas(16) SLIST_ENTRY e1{};
        alignas(16) SLIST_ENTRY e2{};
        ExpectPtrNull(K32::InvokeInterlockedPushEntrySList(&slHead, &e1), "InterlockedPushEntrySList[first]");
        ExpectValEq(K32::InvokeQueryDepthSList(&slHead), 1U, "QueryDepthSList[one]");
        ExpectValEq(K32::InvokeInterlockedPopEntrySList(&slHead), &e1, "InterlockedPopEntrySList[live]");
        e1.Next = &e2;
        e2.Next = nullptr;
        ExpectPtrNull(K32::InvokeInterlockedPushListSListEx(&slHead, &e1, &e2, 2U), "InterlockedPushListSListEx[live]");
        ExpectValEq(K32::InvokeInterlockedFlushSList(&slHead), &e1, "InterlockedFlushSList[live]");
        ExpectPtrNull(K32::InvokeInterlockedPushListSListEx(&slHead, &e1, &e1, 1U), "InterlockedPushListSListEx[single]");
        ::InterlockedFlushSList(&slHead);

        PTP_POOL pool = ::CreateThreadpool(nullptr);
        ASSERT_NE(pool, nullptr);
        TP_POOL_STACK_INFORMATION psi{};
        ExpectBoolTrue(K32::InvokeQueryThreadpoolStackInformation(pool, &psi), "QueryThreadpoolStackInformation[live]");
        ExpectBoolFalse(K32::InvokeQueryThreadpoolStackInformation(pool, nullptr), "QueryThreadpoolStackInformation[null]");
        ::CloseThreadpool(pool);

        SIZE_T attrBytes = 0U;
        ::InitializeProcThreadAttributeList(nullptr, 1U, 0U, &attrBytes);
        std::vector<std::uint8_t> attrMem(attrBytes > 0U ? attrBytes : 64U, 0U);
        auto* attrList = std::bit_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attrMem.data());
        ASSERT_NE(::InitializeProcThreadAttributeList(attrList, 1U, 0U, &attrBytes), 0);
        std::uint64_t mitFlag = PROCESS_CREATION_MITIGATION_POLICY_DEP_ENABLE;
        ExpectBoolTrue(K32::InvokeUpdateProcThreadAttribute(attrList, 0U, PROC_THREAD_ATTRIBUTE_MITIGATION_POLICY, &mitFlag, sizeof(mitFlag), nullptr, nullptr), "UpdateProcThreadAttribute[live]");
        ExpectVoidOk(K32::InvokeDeleteProcThreadAttributeList(attrList), "DeleteProcThreadAttributeList[live]");

        const std::uint32_t tlsIdx = static_cast<std::uint32_t>(::TlsAlloc());
        ASSERT_NE(tlsIdx, static_cast<std::uint32_t>(TLS_OUT_OF_INDEXES));
        void* marker = std::bit_cast<void*>(static_cast<std::uintptr_t>(0x24681357U));
        ExpectBoolTrue(K32::InvokeTlsSetValue(tlsIdx, marker), "TlsSetValue[live]");
        ExpectValEq(K32::InvokeTlsGetValue(tlsIdx), marker, "TlsGetValue[live]");
        const auto rTls2 = K32::InvokeTlsGetValue2(tlsIdx);
        if (rTls2.has_value()) { ExpectValEq(rTls2, marker, "TlsGetValue2[live]"); }
        else { EXPECT_EQ(rTls2.error().code, CbNt::LoadErrorCode::ExportNotFound); }
        ExpectBoolTrue(K32::InvokeTlsFree(tlsIdx), "TlsFree[live]");

        const std::uint32_t flsIdx = static_cast<std::uint32_t>(::FlsAlloc(nullptr));
        ASSERT_NE(flsIdx, static_cast<std::uint32_t>(FLS_OUT_OF_INDEXES));
        ASSERT_NE(::FlsSetValue(flsIdx, marker), 0);
        ExpectValEq(K32::InvokeFlsGetValue(flsIdx), marker, "FlsGetValue[live]");
        ::FlsFree(flsIdx);

        // Job Objects (empty job -> OpenA/W -> TerminateJobObject -> Close; AssignProcessToJobObject invalid boundary; FreeMemoryJobObject null)
        const std::string jobNameA = "Local\\CbntK32Job_" + std::to_string(::GetCurrentProcessId()) + "_" + std::to_string(NextFixtureSequence());
        HANDLE hJobRaw = ::CreateJobObjectA(nullptr, jobNameA.c_str());
        ASSERT_NE(hJobRaw, nullptr);
        ScopedWinHandle hJob(hJobRaw);
        const auto rOjA = K32::InvokeOpenJobObjectA(JOB_OBJECT_QUERY | JOB_OBJECT_TERMINATE, FALSE, jobNameA.c_str());
        ExpectPtrNonNull(rOjA, "OpenJobObjectA[live]");
        if (rOjA.has_value() && *rOjA != nullptr) { ::CloseHandle(*rOjA); }
        const std::wstring jobNameW(jobNameA.begin(), jobNameA.end());
        const auto rOjW = K32::InvokeOpenJobObjectW(JOB_OBJECT_QUERY, FALSE, jobNameW.c_str());
        ExpectPtrNonNull(rOjW, "OpenJobObjectW[live]");
        if (rOjW.has_value() && *rOjW != nullptr) { ::CloseHandle(*rOjW); }
        ExpectBoolFalse(K32::InvokeAssignProcessToJobObject(MakeBogusHandle(), ::GetCurrentProcess()), "AssignProcessToJobObject[invalid]");
        ExpectBoolTrue(K32::InvokeTerminateJobObject(hJob.Get(), 0U), "TerminateJobObject[empty_job]");
        ExpectVoidOk(K32::InvokeFreeMemoryJobObject(nullptr), "FreeMemoryJobObject[null]");

        // PSS live snapshot + walk + duplicate + cleanup
        void* pssSnap = nullptr;
        ExpectWin32Ok(K32::InvokePssCaptureSnapshot(::GetCurrentProcess(), static_cast<std::uint32_t>(PSS_CAPTURE_THREADS), 0U, &pssSnap), "PssCaptureSnapshot[threads]");
        if (pssSnap != nullptr)
        {
            void* dupSnap = nullptr;
            ExpectWin32Ok(K32::InvokePssDuplicateSnapshot(::GetCurrentProcess(), pssSnap, ::GetCurrentProcess(), &dupSnap, 0U), "PssDuplicateSnapshot[live]");
            if (dupSnap != nullptr) { ExpectWin32Ok(K32::InvokePssFreeSnapshot(::GetCurrentProcess(), dupSnap), "PssFreeSnapshot[dup]"); }
            PSS_PROCESS_INFORMATION pssInfo{};
            ExpectWin32Ok(K32::InvokePssQuerySnapshot(pssSnap, static_cast<std::uint32_t>(PSS_QUERY_PROCESS_INFORMATION), &pssInfo, static_cast<std::uint32_t>(sizeof(pssInfo))), "PssQuerySnapshot[proc]");
            void* walkMarker = nullptr;
            if (K32::InvokePssWalkMarkerCreate(nullptr, &walkMarker).value_or(1U) == 0U && walkMarker != nullptr)
            {
                std::uintptr_t wPos = 0U;
                ExpectWin32Ok(K32::InvokePssWalkMarkerGetPosition(walkMarker, &wPos), "PssWalkMarkerGetPosition[live]");
                ExpectWin32Ok(K32::InvokePssWalkMarkerSetPosition(walkMarker, wPos), "PssWalkMarkerSetPosition[live]");
                ExpectWin32Ok(K32::InvokePssWalkMarkerTell(walkMarker, &wPos), "PssWalkMarkerTell[live]");
                ExpectWin32Ok(K32::InvokePssWalkMarkerSeek(walkMarker, wPos), "PssWalkMarkerSeek[live]");
                ExpectWin32Ok(K32::InvokePssWalkMarkerRewind(walkMarker), "PssWalkMarkerRewind[live]");
                ExpectWin32Ok(K32::InvokePssWalkMarkerSeekToBeginning(walkMarker), "PssWalkMarkerSeekToBeginning[live]");
                PSS_THREAD_ENTRY thEntry{};
                ExpectWin32Ok(K32::InvokePssWalkSnapshot(pssSnap, static_cast<std::uint32_t>(PSS_WALK_THREADS), walkMarker, &thEntry, static_cast<std::uint32_t>(sizeof(thEntry))), "PssWalkSnapshot[threads]");
                ExpectWin32Ok(K32::InvokePssWalkMarkerFree(walkMarker), "PssWalkMarkerFree[live]");
            }
            ExpectWin32Ok(K32::InvokePssFreeSnapshot(::GetCurrentProcess(), pssSnap), "PssFreeSnapshot[live]");
        }
    }
}


TEST(Func_RaiiKernel32_ProcessThreadSyncPss, TypedBoundaryVerification)
{
    ScopedHandleLeakGuard leakGuard;
    // kernel32!ApplicationRecoveryInProgress
    {
        alignas(16) std::array<std::int32_t, 64U> c0_b0{};
        ExpectHrErr(K32::InvokeApplicationRecoveryInProgress(c0_b0.data()), "ApplicationRecoveryInProgress[invalid_b1]");
        ExpectHrErr(K32::InvokeApplicationRecoveryInProgress(nullptr), "ApplicationRecoveryInProgress[invalid_b2]");
    }
    // kernel32!ContinueDebugEvent
    {
        ExpectBoolFalse(K32::InvokeContinueDebugEvent(static_cast<std::uint32_t>(1U), static_cast<std::uint32_t>(1U), static_cast<std::uint32_t>(1U)), "ContinueDebugEvent[invalid_b1]");
    }
    // kernel32!CreateJobSet
    {
        ExpectBoolFalse(K32::InvokeCreateJobSet(static_cast<std::uint32_t>(0), nullptr, static_cast<std::uint32_t>(0)), "CreateJobSet[invalid_b1]");
    }
#if defined(_M_X64)
    // kernel32!CreateUmsCompletionList
    {
        ExpectBoolFalse(K32::InvokeCreateUmsCompletionList(nullptr), "CreateUmsCompletionList[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveCreateUmsCompletionList();
        EXPECT_FALSE(missing.has_value()) << "CreateUmsCompletionList[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
#if defined(_M_X64)
    // kernel32!CreateUmsThreadContext
    {
        ExpectBoolFalse(K32::InvokeCreateUmsThreadContext(nullptr), "CreateUmsThreadContext[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveCreateUmsThreadContext();
        EXPECT_FALSE(missing.has_value()) << "CreateUmsThreadContext[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
    // kernel32!DebugActiveProcess
    {
        ExpectBoolFalse(K32::InvokeDebugActiveProcess(static_cast<std::uint32_t>(1U)), "DebugActiveProcess[invalid_b1]");
    }
    // kernel32!DebugActiveProcessStop
    {
        ExpectBoolFalse(K32::InvokeDebugActiveProcessStop(static_cast<std::uint32_t>(0)), "DebugActiveProcessStop[invalid_b1]");
    }
#if defined(_M_X64)
    // kernel32!DeleteUmsCompletionList
    {
        ExpectBoolFalse(K32::InvokeDeleteUmsCompletionList(nullptr), "DeleteUmsCompletionList[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveDeleteUmsCompletionList();
        EXPECT_FALSE(missing.has_value()) << "DeleteUmsCompletionList[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
#if defined(_M_X64)
    // kernel32!DeleteUmsThreadContext
    {
        ExpectBoolFalse(K32::InvokeDeleteUmsThreadContext(nullptr), "DeleteUmsThreadContext[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveDeleteUmsThreadContext();
        EXPECT_FALSE(missing.has_value()) << "DeleteUmsThreadContext[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
#if defined(_M_X64)
    // kernel32!DequeueUmsCompletionListItems
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<void*, 64U> c0_b2{};
        ExpectBoolFalse(K32::InvokeDequeueUmsCompletionListItems(c0_b0.data(), static_cast<std::uint32_t>(1U), c0_b2.data()), "DequeueUmsCompletionListItems[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveDequeueUmsCompletionListItems();
        EXPECT_FALSE(missing.has_value()) << "DequeueUmsCompletionListItems[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
#if defined(_M_X64)
    // kernel32!EnterUmsSchedulingMode
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectBoolFalse(K32::InvokeEnterUmsSchedulingMode(c0_b0.data()), "EnterUmsSchedulingMode[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveEnterUmsSchedulingMode();
        EXPECT_FALSE(missing.has_value()) << "EnterUmsSchedulingMode[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
#if defined(_M_X64)
    // kernel32!ExecuteUmsThread
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectBoolFalse(K32::InvokeExecuteUmsThread(c0_b0.data()), "ExecuteUmsThread[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveExecuteUmsThread();
        EXPECT_FALSE(missing.has_value()) << "ExecuteUmsThread[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
    // kernel32!GetAppContainerNamedObjectPath
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<wchar_t, 256U> c0_b3{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        ExpectBoolFalse(K32::InvokeGetAppContainerNamedObjectPath(MakeBogusHandle(), c0_b1.data(), static_cast<std::uint32_t>(0), c0_b3.data(), c0_b4.data()), "GetAppContainerNamedObjectPath[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetAppContainerNamedObjectPath(MakeBogusHandle(), nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr), "GetAppContainerNamedObjectPath[invalid_b2]");
    }
    // kernel32!GetApplicationUserModelId
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectWin32Err(K32::InvokeGetApplicationUserModelId(MakeBogusHandle(), c0_b1.data(), nullptr), "GetApplicationUserModelId[invalid_b1]");
    }
    // kernel32!GetCurrentApplicationUserModelId
    {
        ExpectWin32Err(K32::InvokeGetCurrentApplicationUserModelId(nullptr, nullptr), "GetCurrentApplicationUserModelId[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b0{};
        c1_b0[0] = static_cast<std::uint32_t>(256U);
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        ExpectWin32Err(K32::InvokeGetCurrentApplicationUserModelId(c1_b0.data(), c1_b1.data()), "GetCurrentApplicationUserModelId[invalid_b2]");
    }
#if defined(_M_X64)
    // kernel32!GetCurrentUmsThread
    {
        ExpectPtrNull(K32::InvokeGetCurrentUmsThread(), "GetCurrentUmsThread[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveGetCurrentUmsThread();
        EXPECT_FALSE(missing.has_value()) << "GetCurrentUmsThread[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
    // kernel32!GetFullPathNameTransactedA
    {
        alignas(16) std::array<char, 256U> c0_b2{};
        alignas(16) std::array<char*, 64U> c0_b3{};
        ExpectBoolFalse(K32::InvokeGetFullPathNameTransactedA("", static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data(), nullptr), "GetFullPathNameTransactedA[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetFullPathNameTransactedA(nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr, nullptr), "GetFullPathNameTransactedA[invalid_b2]");
    }
    // kernel32!GetFullPathNameTransactedW
    {
        alignas(16) std::array<wchar_t, 256U> c0_b2{};
        alignas(16) std::array<wchar_t*, 64U> c0_b3{};
        ExpectBoolFalse(K32::InvokeGetFullPathNameTransactedW(L"", static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data(), nullptr), "GetFullPathNameTransactedW[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetFullPathNameTransactedW(nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr, nullptr), "GetFullPathNameTransactedW[invalid_b2]");
    }
    // kernel32!GetLongPathNameTransactedA
    {
        alignas(16) std::array<char, 256U> c0_b1{};
        ExpectBoolFalse(K32::InvokeGetLongPathNameTransactedA("", c0_b1.data(), static_cast<std::uint32_t>(0), nullptr), "GetLongPathNameTransactedA[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetLongPathNameTransactedA(nullptr, nullptr, static_cast<std::uint32_t>(0), nullptr), "GetLongPathNameTransactedA[invalid_b2]");
    }
    // kernel32!GetLongPathNameTransactedW
    {
        alignas(16) std::array<wchar_t, 256U> c0_b1{};
        ExpectBoolFalse(K32::InvokeGetLongPathNameTransactedW(L"", c0_b1.data(), static_cast<std::uint32_t>(0), nullptr), "GetLongPathNameTransactedW[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetLongPathNameTransactedW(nullptr, nullptr, static_cast<std::uint32_t>(0), nullptr), "GetLongPathNameTransactedW[invalid_b2]");
    }
#if defined(_M_X64)
    // kernel32!GetNextUmsListItem
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectPtrNull(K32::InvokeGetNextUmsListItem(c0_b0.data()), "GetNextUmsListItem[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveGetNextUmsListItem();
        EXPECT_FALSE(missing.has_value()) << "GetNextUmsListItem[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
    // kernel32!GetSystemAppDataKey
    {
        ExpectBoolFalse(K32::InvokeGetSystemAppDataKey(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetSystemAppDataKey[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetSystemAppDataKey(static_cast<std::uintptr_t>(1U), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetSystemAppDataKey[invalid_b2]");
    }
#if defined(_M_X64)
    // kernel32!GetUmsCompletionListEvent
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<HANDLE, 64U> c0_b1{};
        ExpectBoolFalse(K32::InvokeGetUmsCompletionListEvent(c0_b0.data(), c0_b1.data()), "GetUmsCompletionListEvent[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveGetUmsCompletionListEvent();
        EXPECT_FALSE(missing.has_value()) << "GetUmsCompletionListEvent[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
#if defined(_M_X64)
    // kernel32!GetUmsSystemThreadInformation
    {
        ExpectBoolFalse(K32::InvokeGetUmsSystemThreadInformation(MakeBogusHandle(), nullptr), "GetUmsSystemThreadInformation[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveGetUmsSystemThreadInformation();
        EXPECT_FALSE(missing.has_value()) << "GetUmsSystemThreadInformation[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
#if defined(_M_X64)
    // kernel32!QueryUmsThreadInformation
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        ExpectBoolFalse(K32::InvokeQueryUmsThreadInformation(nullptr, static_cast<std::uint32_t>(0), nullptr, static_cast<std::uint32_t>(0), c0_b4.data()), "QueryUmsThreadInformation[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveQueryUmsThreadInformation();
        EXPECT_FALSE(missing.has_value()) << "QueryUmsThreadInformation[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
    // kernel32!ResolveDelayLoadedAPI
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b4{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b5{};
        ExpectBoolFalse(K32::InvokeResolveDelayLoadedAPI(c0_b0.data(), c0_b1.data(), static_cast<std::uintptr_t>(1U), static_cast<std::uintptr_t>(1U), c0_b4.data(), c0_b5.data()), "ResolveDelayLoadedAPI[invalid_b1]");
    }
#if defined(_M_X64)
    // kernel32!RtlInstallFunctionTableCallback
    {
        ExpectLowByteFalse(K32::InvokeRtlInstallFunctionTableCallback(static_cast<std::uint64_t>(0), static_cast<std::uint64_t>(0), static_cast<std::uint32_t>(0), nullptr, nullptr, nullptr), "RtlInstallFunctionTableCallback[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveRtlInstallFunctionTableCallback();
        EXPECT_FALSE(missing.has_value()) << "RtlInstallFunctionTableCallback[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
    // kernel32!SetMessageWaitingIndicator
    {
        ExpectBoolFalse(K32::InvokeSetMessageWaitingIndicator(nullptr, static_cast<std::uint32_t>(0)), "SetMessageWaitingIndicator[invalid_b1]");
        ExpectBoolFalse(K32::InvokeSetMessageWaitingIndicator(MakeBogusHandle(), static_cast<std::uint32_t>(256U)), "SetMessageWaitingIndicator[invalid_b2]");
    }
#if defined(_M_X64)
    // kernel32!SetUmsThreadInformation
    {
        ExpectBoolFalse(K32::InvokeSetUmsThreadInformation(nullptr, static_cast<std::uint32_t>(0), nullptr, static_cast<std::uint32_t>(0)), "SetUmsThreadInformation[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveSetUmsThreadInformation();
        EXPECT_FALSE(missing.has_value()) << "SetUmsThreadInformation[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
#if defined(_M_X64)
    // kernel32!UmsThreadYield
    {
        ExpectBoolFalse(K32::InvokeUmsThreadYield(nullptr), "UmsThreadYield[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveUmsThreadYield();
        EXPECT_FALSE(missing.has_value()) << "UmsThreadYield[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
    // kernel32!Wow64GetThreadContext
    {
        ExpectBoolFalse(K32::InvokeWow64GetThreadContext(nullptr, nullptr), "Wow64GetThreadContext[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        ExpectBoolFalse(K32::InvokeWow64GetThreadContext(MakeBogusHandle(), c1_b1.data()), "Wow64GetThreadContext[invalid_b2]");
    }
    // kernel32!Wow64GetThreadSelectorEntry
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        { const std::uint32_t sz = 64U; std::memcpy(c0_b2.data(), &sz, sizeof(sz)); }
        ExpectBoolFalse(K32::InvokeWow64GetThreadSelectorEntry(MakeBogusHandle(), static_cast<std::uint32_t>(65U), c0_b2.data()), "Wow64GetThreadSelectorEntry[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b2{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b2.data(), &sz, sizeof(sz)); }
        ExpectBoolFalse(K32::InvokeWow64GetThreadSelectorEntry(MakeBogusHandle(), static_cast<std::uint32_t>(65U), c1_b2.data()), "Wow64GetThreadSelectorEntry[invalid_b2]");
    }
    // kernel32!Wow64SetThreadContext
    {
        ExpectBoolFalse(K32::InvokeWow64SetThreadContext(nullptr, nullptr), "Wow64SetThreadContext[invalid_b1]");
    }
    // kernel32!Wow64SuspendThread
    {
        ExpectValEq(K32::InvokeWow64SuspendThread(nullptr), 0xFFFFFFFFU, "Wow64SuspendThread[invalid_b1]");
    }
}
