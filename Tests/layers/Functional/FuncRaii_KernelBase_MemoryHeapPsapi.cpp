/// @file FuncRaii_KernelBase_MemoryHeapPsapi.cpp
/// @brief Strongly-typed C++23 RAII functional and boundary Google Tests for `kernelbase.dll` (Memory, Heap, Virtual, NUMA, PSAPI & Locale Enums).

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
BOOL CALLBACK KbEnumLocaleProcA(LPSTR) noexcept { return FALSE; }
BOOL CALLBACK KbEnumLocaleProcW(LPWSTR) noexcept { return FALSE; }
BOOL CALLBACK KbEnumLocaleProcEx(LPWSTR, DWORD, LPARAM) noexcept { return FALSE; }
BOOL CALLBACK KbEnumCodePageProcW(LPWSTR) noexcept { return FALSE; }
BOOL CALLBACK KbEnumLangGrpLocProcW(LGRPID, LCID, LPWSTR, LONG_PTR) noexcept { return FALSE; }
} // namespace

TEST(Func_RaiiKernelBase_MemoryHeapPsapi, LiveHeapVirtualNumaPsapiAndLocaleEnums)
{
    ScopedHandleLeakGuard leakGuard;

    // 1. Private Heap: HeapQueryInformation, HeapSetInformation, HeapSummary, HeapDestroy
    {
        HANDLE hRawHeap = ::HeapCreate(0U, 65536U, 0U);
        ASSERT_NE(hRawHeap, nullptr);
        using RtlGetNtGlobalFlagsFn = ULONG(NTAPI*)();
        const auto fnNtGlobalFlags = std::bit_cast<RtlGetNtGlobalFlagsFn>(
            ::GetProcAddress(::GetModuleHandleW(L"ntdll.dll"), "RtlGetNtGlobalFlags"));
        const bool isPageHeapActive = (fnNtGlobalFlags != nullptr) && ((fnNtGlobalFlags() & 0x02000000UL) != 0UL);

        std::uint32_t heapCompat = 0U;
        std::size_t retLen = 0U;
        std::uint32_t lfh = 2U;
        HEAP_SUMMARY hs{};
        hs.cb = sizeof(hs);
        if (!isPageHeapActive)
        {
            ExpectBoolTrue(KB::InvokeHeapQueryInformation(hRawHeap, static_cast<std::uint32_t>(HeapCompatibilityInformation), &heapCompat, sizeof(heapCompat), &retLen), "HeapQueryInformation[live]");
            ExpectBoolTrue(KB::InvokeHeapSetInformation(hRawHeap, static_cast<std::uint32_t>(HeapCompatibilityInformation), &lfh, sizeof(lfh)), "HeapSetInformation[lfh]");
            ExpectBoolTrue(KB::InvokeHeapSummary(hRawHeap, 0U, &hs), "HeapSummary[live]");
            EXPECT_GT(hs.cbCommitted, 0U);
        }
        else
        {
            // Under FLG_HEAP_PAGE_ALLOCS (Full PageHeap), Windows intentionally rejects LFH and HeapSummary on PageHeap handles.
            ExpectBoolFalse(KB::InvokeHeapQueryInformation(hRawHeap, static_cast<std::uint32_t>(HeapCompatibilityInformation), &heapCompat, sizeof(heapCompat), &retLen), "HeapQueryInformation[pageheap]");
            ExpectBoolFalse(KB::InvokeHeapSetInformation(hRawHeap, static_cast<std::uint32_t>(HeapCompatibilityInformation), &lfh, sizeof(lfh)), "HeapSetInformation[pageheap]");
            ExpectBoolFalse(KB::InvokeHeapSummary(hRawHeap, 0U, &hs), "HeapSummary[pageheap]");
        }
        ExpectBoolFalse(KB::InvokeHeapSetInformation(hRawHeap, static_cast<std::uint32_t>(HeapCompatibilityInformation), nullptr, 0U), "HeapSetInformation[small_buf]");
        HEAP_SUMMARY badHs{};
        badHs.cb = 0U;
        ExpectBoolFalse(KB::InvokeHeapSummary(hRawHeap, 0U, &badHs), "HeapSummary[bad_cb]");

        ExpectBoolTrue(KB::InvokeHeapDestroy(hRawHeap), "HeapDestroy[live]");
    }

    // 2. Global memory & Virtual memory & Read/WriteProcessMemory & FlushInstructionCache & MemoryResourceNotification
    {
        HGLOBAL hMem = ::GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 128U);
        ASSERT_NE(hMem, nullptr);
        const auto rLock = KB::InvokeGlobalLock(hMem);
        ExpectPtrNonNull(rLock, "GlobalLock[live]");
        if (rLock.has_value() && *rLock != nullptr)
        {
            ExpectValEq(KB::InvokeGlobalHandle(*rLock), hMem, "GlobalHandle[live]");
            ::GlobalUnlock(hMem);
        }
        ExpectPtrNull(KB::InvokeGlobalFree(hMem), "GlobalFree[live]");

        MEMORYSTATUSEX ms{};
        ms.dwLength = sizeof(ms);
        ExpectBoolTrue(KB::InvokeGlobalMemoryStatusEx(&ms), "GlobalMemoryStatusEx[live]");
        EXPECT_GT(ms.ullTotalPhys, 0ULL);

        ExpectValNe(KB::InvokeGetLargePageMinimum(), 0U, "GetLargePageMinimum[live]");
        std::uint32_t errCaps = 0U;
        ExpectBoolTrue(KB::InvokeGetMemoryErrorHandlingCapabilities(&errCaps), "GetMemoryErrorHandlingCapabilities[live]");

        ScopedVirtualBuffer vbuf(4096U, PAGE_READWRITE);
        ASSERT_TRUE(vbuf.Valid());
        vbuf.Bytes()[0] = 0xABU;

        MEMORY_BASIC_INFORMATION mbi{};
        ExpectValEq(KB::InvokeVirtualQueryEx(::GetCurrentProcess(), vbuf.Data(), &mbi, sizeof(mbi)), sizeof(mbi), "VirtualQueryEx[live]");

        std::uint8_t readBack = 0U;
        std::size_t nRead = 0U;
        ExpectBoolTrue(KB::InvokeReadProcessMemory(::GetCurrentProcess(), vbuf.Data(), &readBack, 1U, &nRead), "ReadProcessMemory[live]");
        EXPECT_EQ(readBack, 0xABU);
        const std::uint8_t writeVal = 0xCDU;
        std::size_t nWritten = 0U;
        ExpectBoolTrue(KB::InvokeWriteProcessMemory(::GetCurrentProcess(), vbuf.Data(), &writeVal, 1U, &nWritten), "WriteProcessMemory[live]");
        EXPECT_EQ(vbuf.Bytes()[0], 0xCDU);
        ExpectBoolTrue(KB::InvokeFlushInstructionCache(::GetCurrentProcess(), vbuf.Data(), 64U), "FlushInstructionCache[live]");

        WIN32_MEMORY_RANGE_ENTRY range{ vbuf.Data(), vbuf.Size() };
        ExpectBoolTrue(KB::InvokePrefetchVirtualMemory(::GetCurrentProcess(), 1U, &range, 0U), "PrefetchVirtualMemory[live]");
        ExpectWin32Ok(KB::InvokeOfferVirtualMemory(vbuf.Data(), vbuf.Size(), static_cast<std::uint32_t>(VmOfferPriorityNormal)), "OfferVirtualMemory[live]");
        ExpectWin32Ok(KB::InvokeReclaimVirtualMemory(vbuf.Data(), vbuf.Size()), "ReclaimVirtualMemory[live]");
        ExpectWin32Ok(KB::InvokeDiscardVirtualMemory(vbuf.Data(), vbuf.Size()), "DiscardVirtualMemory[live]");

        std::array<std::uint8_t, 256U> vmiBuf{};
        std::size_t vmiRet = 0U;
        ExpectBoolTrue(KB::InvokeQueryVirtualMemoryInformation(::GetCurrentProcess(), vbuf.Data(), 0U /*MemoryRegionInfo*/, vmiBuf.data(), vmiBuf.size(), &vmiRet), "QueryVirtualMemoryInformation[live]");

        const auto rMemNotif = KB::InvokeCreateMemoryResourceNotification(static_cast<std::uint32_t>(LowMemoryResourceNotification));
        ExpectPtrNonNull(rMemNotif, "CreateMemoryResourceNotification[live]");
        ScopedWinHandle hMemNotif(rMemNotif.value_or(nullptr));
        if (hMemNotif.Valid())
        {
            std::int32_t memState = 0;
            ExpectBoolTrue(KB::InvokeQueryMemoryResourceNotification(hMemNotif.Get(), &memState), "QueryMemoryResourceNotification[live]");
        }
    }

    // 3. NUMA queries
    {
        std::uint32_t maxNode = 0U;
        ExpectBoolTrue(KB::InvokeGetNumaHighestNodeNumber(&maxNode), "GetNumaHighestNodeNumber[live]");
        GROUP_AFFINITY ga{};
        ExpectBoolTrue(KB::InvokeGetNumaNodeProcessorMaskEx(0U, &ga), "GetNumaNodeProcessorMaskEx[node0]");
        std::uint16_t reqMasks = 0U;
        ExpectBoolFalse(KB::InvokeGetNumaNodeProcessorMask2(0U, nullptr, 0U, &reqMasks), "GetNumaNodeProcessorMask2[size_query]");
        std::vector<GROUP_AFFINITY> masks(reqMasks > 0U ? reqMasks : 2U);
        std::uint16_t maskCap = static_cast<std::uint16_t>(masks.size());
        ExpectBoolTrue(KB::InvokeGetNumaNodeProcessorMask2(0U, masks.data(), maskCap, &reqMasks), "GetNumaNodeProcessorMask2[fill]");
        std::uint16_t proxNode = 0U;
        ExpectBoolTrue(KB::InvokeGetNumaProximityNodeEx(0U, &proxNode), "GetNumaProximityNodeEx[live]");
    }

    // 4. PSAPI / K32* Process, Module, WorkingSet, PerformanceInfo, ProcAddress
    {
        std::array<std::uint32_t, 128U> pids{};
        std::uint32_t needed = 0U;
        ExpectBoolTrue(KB::InvokeEnumProcesses(pids.data(), static_cast<std::uint32_t>(pids.size() * sizeof(std::uint32_t)), &needed), "EnumProcesses[live]");
        EXPECT_GT(needed, 0U);

        std::array<HMODULE, 64U> mods{};
        ExpectBoolTrue(KB::InvokeEnumProcessModules(::GetCurrentProcess(), mods.data(), static_cast<std::uint32_t>(mods.size() * sizeof(HMODULE)), &needed), "EnumProcessModules[live]");
        ExpectBoolTrue(KB::InvokeK32EnumProcessModules(::GetCurrentProcess(), mods.data(), static_cast<std::uint32_t>(mods.size() * sizeof(HMODULE)), &needed), "K32EnumProcessModules[live]");
        ExpectBoolTrue(KB::InvokeEnumProcessModulesEx(::GetCurrentProcess(), mods.data(), static_cast<std::uint32_t>(mods.size() * sizeof(HMODULE)), &needed, 0x03U /*LIST_MODULES_ALL*/), "EnumProcessModulesEx[live]");
        ExpectBoolTrue(KB::InvokeK32EnumProcessModulesEx(::GetCurrentProcess(), mods.data(), static_cast<std::uint32_t>(mods.size() * sizeof(HMODULE)), &needed, 0x03U), "K32EnumProcessModulesEx[live]");

        HMODULE hKb = ::GetModuleHandleW(L"kernelbase.dll");
        ASSERT_NE(hKb, nullptr);
        std::array<char, MAX_PATH> baseA{};
        std::array<wchar_t, MAX_PATH> baseW{};
        ExpectValNe(KB::InvokeGetModuleBaseNameA(::GetCurrentProcess(), hKb, baseA.data(), static_cast<std::uint32_t>(baseA.size())), 0U, "GetModuleBaseNameA[live]");
        ExpectValNe(KB::InvokeGetModuleBaseNameW(::GetCurrentProcess(), hKb, baseW.data(), static_cast<std::uint32_t>(baseW.size())), 0U, "GetModuleBaseNameW[live]");
        ExpectValNe(KB::InvokeK32GetModuleBaseNameA(::GetCurrentProcess(), hKb, baseA.data(), static_cast<std::uint32_t>(baseA.size())), 0U, "K32GetModuleBaseNameA[live]");
        ExpectValNe(KB::InvokeK32GetModuleBaseNameW(::GetCurrentProcess(), hKb, baseW.data(), static_cast<std::uint32_t>(baseW.size())), 0U, "K32GetModuleBaseNameW[live]");

        struct LocalModInfo { void* lpBaseOfDll; std::uint32_t SizeOfImage; void* EntryPoint; };
        LocalModInfo mi{};
        ExpectBoolTrue(KB::InvokeGetModuleInformation(::GetCurrentProcess(), hKb, &mi, sizeof(mi)), "GetModuleInformation[live]");
        ExpectBoolTrue(KB::InvokeK32GetModuleInformation(::GetCurrentProcess(), hKb, &mi, sizeof(mi)), "K32GetModuleInformation[live]");

        struct LocalProcMemCounters { std::uint32_t cb; std::uint32_t PageFaultCount; std::size_t PeakWorkingSetSize; std::size_t WorkingSetSize; std::size_t QuotaPeakPagedPoolUsage; std::size_t QuotaPagedPoolUsage; std::size_t QuotaPeakNonPagedPoolUsage; std::size_t QuotaNonPagedPoolUsage; std::size_t PagefileUsage; std::size_t PeakPagefileUsage; };
        LocalProcMemCounters pmc{};
        pmc.cb = sizeof(pmc);
        ExpectBoolTrue(KB::InvokeGetProcessMemoryInfo(::GetCurrentProcess(), &pmc, sizeof(pmc)), "GetProcessMemoryInfo[live]");
        ExpectBoolTrue(KB::InvokeK32GetProcessMemoryInfo(::GetCurrentProcess(), &pmc, sizeof(pmc)), "K32GetProcessMemoryInfo[live]");

        struct LocalPerfInfo { std::uint32_t cb; std::size_t CommitTotal; std::size_t CommitLimit; std::size_t CommitPeak; std::size_t PhysicalTotal; std::size_t PhysicalAvailable; std::size_t SystemCache; std::size_t KernelTotal; std::size_t KernelPaged; std::size_t KernelNonpaged; std::size_t PageSize; std::uint32_t HandleCount; std::uint32_t ProcessCount; std::uint32_t ThreadCount; };
        LocalPerfInfo pi{};
        pi.cb = sizeof(pi);
        ExpectBoolTrue(KB::InvokeGetPerformanceInfo(&pi, sizeof(pi)), "GetPerformanceInfo[live]");
        ExpectBoolFalse(KB::InvokeGetPerformanceInfo(&pi, 4U), "GetPerformanceInfo[small]");
        ExpectBoolTrue(KB::InvokeK32GetPerformanceInfo(&pi, sizeof(pi)), "K32GetPerformanceInfo[live]");
        ExpectBoolFalse(KB::InvokeK32GetPerformanceInfo(&pi, 4U), "K32GetPerformanceInfo[small]");

        std::size_t minWs = 0U, maxWs = 0U;
        std::uint32_t wsFl = 0U;
        ExpectBoolTrue(KB::InvokeGetProcessWorkingSetSize(::GetCurrentProcess(), &minWs, &maxWs), "GetProcessWorkingSetSize[live]");
        ExpectBoolTrue(KB::InvokeGetProcessWorkingSetSizeEx(::GetCurrentProcess(), &minWs, &maxWs, &wsFl), "GetProcessWorkingSetSizeEx[live]");
        ExpectBoolTrue(KB::InvokeEmptyWorkingSet(::GetCurrentProcess()), "EmptyWorkingSet[live]");
        ExpectBoolTrue(KB::InvokeK32EmptyWorkingSet(::GetCurrentProcess()), "K32EmptyWorkingSet[live]");
        ExpectBoolTrue(KB::InvokeInitializeProcessForWsWatch(::GetCurrentProcess()), "InitializeProcessForWsWatch[live]");
        ExpectBoolTrue(KB::InvokeK32InitializeProcessForWsWatch(::GetCurrentProcess()), "K32InitializeProcessForWsWatch[live]");

        std::vector<std::uint8_t> wsBuf(4096U, 0U);
        ExpectValIn(KB::InvokeGetWsChanges(::GetCurrentProcess(), wsBuf.data(), static_cast<std::uint32_t>(wsBuf.size())), { 0ULL, 1ULL }, "GetWsChanges[live]");
        ExpectValIn(KB::InvokeK32GetWsChanges(::GetCurrentProcess(), wsBuf.data(), static_cast<std::uint32_t>(wsBuf.size())), { 0ULL, 1ULL }, "K32GetWsChanges[live]");
        std::uint32_t wsExCb = static_cast<std::uint32_t>(wsBuf.size());
        ExpectValIn(KB::InvokeGetWsChangesEx(::GetCurrentProcess(), wsBuf.data(), &wsExCb), { 0ULL, 1ULL }, "GetWsChangesEx[live]");
        wsExCb = static_cast<std::uint32_t>(wsBuf.size());
        ExpectValIn(KB::InvokeK32GetWsChangesEx(::GetCurrentProcess(), wsBuf.data(), &wsExCb), { 0ULL, 1ULL }, "K32GetWsChangesEx[live]");

        ExpectBoolFalse(KB::InvokeQueryWorkingSet(MakeBogusHandle(), wsBuf.data(), static_cast<std::uint32_t>(wsBuf.size())), "QueryWorkingSet[invalid]");
        ExpectBoolFalse(KB::InvokeK32QueryWorkingSet(MakeBogusHandle(), wsBuf.data(), static_cast<std::uint32_t>(wsBuf.size())), "K32QueryWorkingSet[invalid]");
        ExpectBoolFalse(KB::InvokeQueryWorkingSetEx(MakeBogusHandle(), wsBuf.data(), static_cast<std::uint32_t>(wsBuf.size())), "QueryWorkingSetEx[invalid]");
        ExpectBoolFalse(KB::InvokeK32QueryWorkingSetEx(MakeBogusHandle(), wsBuf.data(), static_cast<std::uint32_t>(wsBuf.size())), "K32QueryWorkingSetEx[invalid]");

        ExpectPtrNonNull(KB::InvokeGetProcAddress(hKb, "GetCurrentProcessId"), "GetProcAddress[live]");
        ExpectPtrNonNull(KB::InvokeGetProcAddressForCaller(hKb, "GetCurrentProcessId", nullptr), "GetProcAddressForCaller[live]");
        ExpectPtrNull(KB::InvokeGetProcAddressForCaller(hKb, "__CbntNoSuchProc__", nullptr), "GetProcAddressForCaller[missing]");
    }

    // 5. Locale / CodePage Enums, WakeByAddress, GlobalizationUserSettings
    {
        ExpectValNe(KB::InvokeConvertDefaultLocale(LOCALE_USER_DEFAULT), 0U, "ConvertDefaultLocale[live]");
        ExpectBoolTrue(KB::InvokeEnumSystemCodePagesW(std::bit_cast<void*>(&KbEnumCodePageProcW), CP_INSTALLED), "EnumSystemCodePagesW[installed]");
        ExpectBoolTrue(KB::InvokeEnumSystemLocalesA(std::bit_cast<void*>(&KbEnumLocaleProcA), LCID_INSTALLED), "EnumSystemLocalesA[installed]");
        ExpectBoolTrue(KB::InvokeEnumSystemLocalesW(std::bit_cast<void*>(&KbEnumLocaleProcW), LCID_INSTALLED), "EnumSystemLocalesW[installed]");
        ExpectBoolTrue(KB::InvokeEnumSystemLocalesEx(std::bit_cast<void*>(&KbEnumLocaleProcEx), LOCALE_ALL, 0, nullptr), "EnumSystemLocalesEx[all]");
        ExpectBoolTrue(KB::InvokeEnumLanguageGroupLocalesW(std::bit_cast<void*>(&KbEnumLangGrpLocProcW), LGRPID_WESTERN_EUROPE, 0U, 0), "EnumLanguageGroupLocalesW[west]");

        std::uint32_t wakeTarget = 0U;
        ExpectVoidOk(KB::InvokeWakeByAddressSingle(&wakeTarget), "WakeByAddressSingle[live]");
        ExpectVoidOk(KB::InvokeWakeByAddressAll(&wakeTarget), "WakeByAddressAll[live]");

        HANDLE hGlobKey = nullptr;
        const auto rGlob = KB::InvokeOpenGlobalizationUserSettingsKey(KEY_READ, nullptr, &hGlobKey);
        if (rGlob.has_value() && *rGlob >= 0 && hGlobKey != nullptr)
        {
            ExpectNtOk(rGlob, "OpenGlobalizationUserSettingsKey[live]");
            ::RegCloseKey(std::bit_cast<HKEY>(hGlobKey));
        }
        else
        {
            ExpectNtErr(KB::InvokeOpenGlobalizationUserSettingsKey(0U, nullptr, nullptr), "OpenGlobalizationUserSettingsKey[null]");
        }
        std::uint32_t globStat = 0U;
        ExpectNtOk(KB::InvokeQueryGlobalizationUserSettingsStatus(nullptr, &globStat), "QueryGlobalizationUserSettingsStatus[live]");
        std::uint32_t globStat2 = 0U;
        ExpectNtOk(KB::InvokeQueryGlobalizationUserSettingsStatus(nullptr, &globStat2), "QueryGlobalizationUserSettingsStatus[repeat]");
        EXPECT_EQ(globStat2, globStat);
    }
}


TEST(Func_RaiiKernelBase_MemoryHeapPsapi, TypedBoundaryVerification)
{
    ScopedHandleLeakGuard leakGuard;
    // kernelbase!AllocateUserPhysicalPages
    {
        ExpectBoolFalse(KB::InvokeAllocateUserPhysicalPages(MakeBogusHandle(), nullptr, nullptr), "AllocateUserPhysicalPages[invalid_b1]");
    }
    // kernelbase!AllocateUserPhysicalPages2
    {
        ExpectBoolFalse(KB::InvokeAllocateUserPhysicalPages2(MakeBogusHandle(), nullptr, nullptr, nullptr, static_cast<std::uint32_t>(0)), "AllocateUserPhysicalPages2[invalid_b1]");
    }
    // kernelbase!AllocateUserPhysicalPagesNuma
    {
        ExpectBoolFalse(KB::InvokeAllocateUserPhysicalPagesNuma(MakeBogusHandle(), nullptr, nullptr, static_cast<std::uint32_t>(0)), "AllocateUserPhysicalPagesNuma[invalid_b1]");
    }
    // kernelbase!FreeUserPhysicalPages
    {
        ExpectBoolFalse(KB::InvokeFreeUserPhysicalPages(nullptr, nullptr, nullptr), "FreeUserPhysicalPages[invalid_b1]");
    }
    // kernelbase!GetLocaleInfoHelper
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b0{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        ExpectBoolFalse(KB::InvokeGetLocaleInfoHelper(c0_b0.data(), static_cast<std::uint32_t>(0), c0_b2.data(), static_cast<std::uintptr_t>(0)), "GetLocaleInfoHelper[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b0{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b2{};
        ExpectBoolFalse(KB::InvokeGetLocaleInfoHelper(c1_b0.data(), static_cast<std::uint32_t>(0), c1_b2.data(), static_cast<std::uintptr_t>(256U)), "GetLocaleInfoHelper[invalid_b2]");
    }
    // kernelbase!GetMemoryNumaClosestInitiatorNode
    {
        ExpectNtErr(KB::InvokeGetMemoryNumaClosestInitiatorNode(static_cast<std::uint32_t>(0), nullptr), "GetMemoryNumaClosestInitiatorNode[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        ExpectNtErr(KB::InvokeGetMemoryNumaClosestInitiatorNode(static_cast<std::uint32_t>(0), c1_b1.data()), "GetMemoryNumaClosestInitiatorNode[invalid_b2]");
    }
    // kernelbase!GetMemoryNumaPerformanceInformation
    {
        alignas(16) std::array<void*, 64U> c0_b2{};
        ExpectNtErr(KB::InvokeGetMemoryNumaPerformanceInformation(static_cast<std::uint32_t>(1U), static_cast<std::uint8_t>(1U), c0_b2.data()), "GetMemoryNumaPerformanceInformation[invalid_b1]");
        alignas(16) std::array<void*, 64U> c1_b2{};
        ExpectNtErr(KB::InvokeGetMemoryNumaPerformanceInformation(static_cast<std::uint32_t>(0), static_cast<std::uint8_t>(0), c1_b2.data()), "GetMemoryNumaPerformanceInformation[invalid_b2]");
    }
    // kernelbase!IsEnclaveTypeSupported
    {
        ExpectBoolFalse(KB::InvokeIsEnclaveTypeSupported(static_cast<std::uint32_t>(1U)), "IsEnclaveTypeSupported[invalid_b1]");
    }
    // kernelbase!LoadEnclaveImageA
    {
        ExpectBoolFalse(KB::InvokeLoadEnclaveImageA(nullptr, "123"), "LoadEnclaveImageA[invalid_b1]");
    }
    // kernelbase!LoadEnclaveImageW
    {
        ExpectBoolFalse(KB::InvokeLoadEnclaveImageW(nullptr, L"123"), "LoadEnclaveImageW[invalid_b1]");
    }
    // kernelbase!MapUserPhysicalPages
    {
        ExpectBoolFalse(KB::InvokeMapUserPhysicalPages(nullptr, static_cast<std::uintptr_t>(0), nullptr), "MapUserPhysicalPages[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        alignas(16) std::array<std::uintptr_t, 64U> c1_b2{};
        ExpectBoolFalse(KB::InvokeMapUserPhysicalPages(c1_b0.data(), static_cast<std::uintptr_t>(0), c1_b2.data()), "MapUserPhysicalPages[invalid_b2]");
    }
    // kernelbase!NlsIsUserDefaultLocale
    {
        ExpectBoolFalse(KB::InvokeNlsIsUserDefaultLocale(nullptr), "NlsIsUserDefaultLocale[invalid_b1]");
        ExpectBoolFalse(KB::InvokeNlsIsUserDefaultLocale(std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(1U))), "NlsIsUserDefaultLocale[invalid_b2]");
    }
    // kernelbase!NlsUpdateLocale
    {
        ExpectWin32Err(KB::InvokeNlsUpdateLocale(nullptr, static_cast<std::int32_t>(0)), "NlsUpdateLocale[invalid_b1]");
        ExpectWin32Err(KB::InvokeNlsUpdateLocale(L"CBNT_Test_Alpha_123", static_cast<std::int32_t>(0)), "NlsUpdateLocale[invalid_b2]");
    }
    // kernelbase!NlsUpdateSystemLocale
    {
        ExpectWin32Err(KB::InvokeNlsUpdateSystemLocale(nullptr, static_cast<std::int32_t>(0)), "NlsUpdateSystemLocale[invalid_b1]");
        ExpectWin32Err(KB::InvokeNlsUpdateSystemLocale(L"CBNT_Test_Alpha_123", static_cast<std::int32_t>(0)), "NlsUpdateSystemLocale[invalid_b2]");
    }
    // kernelbase!OpenDedicatedMemoryPartition
    {
        ExpectPtrNull(KB::InvokeOpenDedicatedMemoryPartition(nullptr, static_cast<std::uint64_t>(0), static_cast<std::uint32_t>(0), static_cast<std::int32_t>(0)), "OpenDedicatedMemoryPartition[invalid_b1]");
        ExpectPtrNull(KB::InvokeOpenDedicatedMemoryPartition(MakeBogusHandle(), static_cast<std::uint64_t>(65U), static_cast<std::uint32_t>(65U), static_cast<std::int32_t>(0)), "OpenDedicatedMemoryPartition[invalid_b2]");
    }
    // kernelbase!QueryPartitionInformation
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        ExpectBoolFalse(KB::InvokeQueryPartitionInformation(MakeBogusHandle(), static_cast<std::uint32_t>(0), c0_b2.data(), static_cast<std::uint32_t>(0)), "QueryPartitionInformation[invalid_b1]");
        ExpectBoolFalse(KB::InvokeQueryPartitionInformation(MakeBogusHandle(), static_cast<std::uint32_t>(0), nullptr, static_cast<std::uint32_t>(0)), "QueryPartitionInformation[invalid_b2]");
    }
    // kernelbase!TerminateEnclave
    {
        ExpectBoolFalse(KB::InvokeTerminateEnclave(nullptr, static_cast<std::int32_t>(0)), "TerminateEnclave[invalid_b1]");
    }
}
