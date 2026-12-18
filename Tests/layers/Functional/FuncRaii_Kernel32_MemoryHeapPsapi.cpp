/// @file FuncRaii_Kernel32_MemoryHeapPsapi.cpp
/// @brief Strongly-typed C++23 RAII functional and boundary Google Tests for `kernel32.dll` (Memory, Heap, Virtual, Mapping, Toolhelp32, IsBad, NUMA & K32 PSAPI).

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

TEST(Func_RaiiKernel32_MemoryHeapPsapi, LiveHeapVirtualMappingToolhelpIsBadNumaPsapiAndRtlMem)
{
    ScopedHandleLeakGuard leakGuard;

    // 1. Heap, Global, Virtual, FileMapping, MapView, PhysicalPages, SystemFileCacheSize, Enclave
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
            ExpectBoolTrue(K32::InvokeHeapQueryInformation(hRawHeap, static_cast<std::uint32_t>(HeapCompatibilityInformation), &heapCompat, sizeof(heapCompat), &retLen), "HeapQueryInformation[live]");
            ExpectBoolTrue(K32::InvokeHeapSetInformation(hRawHeap, static_cast<std::uint32_t>(HeapCompatibilityInformation), &lfh, sizeof(lfh)), "HeapSetInformation[lfh]");
            ExpectBoolTrue(K32::InvokeHeapSummary(hRawHeap, 0U, &hs), "HeapSummary[live]");
            EXPECT_GT(hs.cbCommitted, 0U);
        }
        else
        {
            // Under FLG_HEAP_PAGE_ALLOCS (Full PageHeap), Windows intentionally rejects LFH and HeapSummary on PageHeap handles.
            ExpectBoolFalse(K32::InvokeHeapQueryInformation(hRawHeap, static_cast<std::uint32_t>(HeapCompatibilityInformation), &heapCompat, sizeof(heapCompat), &retLen), "HeapQueryInformation[pageheap]");
            ExpectBoolFalse(K32::InvokeHeapSetInformation(hRawHeap, static_cast<std::uint32_t>(HeapCompatibilityInformation), &lfh, sizeof(lfh)), "HeapSetInformation[pageheap]");
            ExpectBoolFalse(K32::InvokeHeapSummary(hRawHeap, 0U, &hs), "HeapSummary[pageheap]");
        }
        ExpectBoolFalse(K32::InvokeHeapSetInformation(hRawHeap, static_cast<std::uint32_t>(HeapCompatibilityInformation), nullptr, 0U), "HeapSetInformation[small_buf]");
        HEAP_SUMMARY badHs{};
        badHs.cb = 0U;
        ExpectBoolFalse(K32::InvokeHeapSummary(hRawHeap, 0U, &badHs), "HeapSummary[bad_cb]");
        ::HeapDestroy(hRawHeap);

        HGLOBAL hMem = ::GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 64U);
        ASSERT_NE(hMem, nullptr);
        ExpectVoidOk(K32::InvokeGlobalFix(hMem), "GlobalFix[live]");
        ExpectVoidOk(K32::InvokeGlobalFix(nullptr), "GlobalFix[null]");
        ExpectVoidOk(K32::InvokeGlobalUnfix(hMem), "GlobalUnfix[live]");
        ExpectVoidOk(K32::InvokeGlobalUnfix(nullptr), "GlobalUnfix[null]");
        static_cast<void>(::GlobalLock(hMem));
        static_cast<void>(::GlobalLock(hMem));
        ExpectBoolTrue(K32::InvokeGlobalUnWire(hMem), "GlobalUnWire[decrement_to_1]");
        ExpectBoolFalse(K32::InvokeGlobalUnWire(hMem), "GlobalUnWire[decrement_to_0]");
        ExpectBoolFalse(K32::InvokeGlobalUnWire(hMem), "GlobalUnWire[already_unlocked]");
        // kernel32!GlobalUnWire tail-jumps to kernelbase!GlobalUnlock, which initializes ret=TRUE and
        // returns TRUE immediately whenever the handle lacks the GMEM_MOVEABLE mark bit (incl. nullptr).
        ExpectBoolTrue(K32::InvokeGlobalUnWire(nullptr), "GlobalUnWire[null_nonmoveable]");
        ::GlobalFree(hMem);

        MEMORYSTATUS ms{};
        ms.dwLength = sizeof(ms);
        ExpectVoidOk(K32::InvokeGlobalMemoryStatus(&ms), "GlobalMemoryStatus[live]");
        EXPECT_GT(ms.dwTotalPhys, 0U);

        ExpectValNe(K32::InvokeGetLargePageMinimum(), 0U, "GetLargePageMinimum[live]");
        std::uint32_t errCaps = 0U;
        ExpectBoolTrue(K32::InvokeGetMemoryErrorHandlingCapabilities(&errCaps), "GetMemoryErrorHandlingCapabilities[live]");
        std::uint32_t errCaps2 = 0U;
        ExpectBoolTrue(K32::InvokeGetMemoryErrorHandlingCapabilities(&errCaps2), "GetMemoryErrorHandlingCapabilities[repeat]");
        EXPECT_EQ(errCaps2, errCaps);

        void* rawVa = ::VirtualAlloc(nullptr, 4096U, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        ASSERT_NE(rawVa, nullptr);
        std::uint32_t oldProt = 0U;
        ExpectBoolTrue(K32::InvokeVirtualProtect(rawVa, 4096U, PAGE_READONLY, &oldProt), "VirtualProtect[ro]");
        ExpectBoolTrue(K32::InvokeVirtualProtect(rawVa, 4096U, PAGE_READWRITE, &oldProt), "VirtualProtect[rw]");
        MEMORY_BASIC_INFORMATION mbi{};
        ExpectValEq(K32::InvokeVirtualQuery(rawVa, &mbi, sizeof(mbi)), sizeof(mbi), "VirtualQuery[live]");
        ExpectBoolFalse(K32::InvokeVirtualQuery(rawVa, &mbi, 0U), "VirtualQuery[zero_len]");
        ExpectValEq(K32::InvokeVirtualQueryEx(::GetCurrentProcess(), rawVa, &mbi, sizeof(mbi)), sizeof(mbi), "VirtualQueryEx[live]");

        const std::uint8_t wrIn = 0x5AU;
        std::size_t nXfer = 0U;
        ExpectBoolTrue(K32::InvokeWriteProcessMemory(::GetCurrentProcess(), rawVa, &wrIn, 1U, &nXfer), "WriteProcessMemory[live]");
        std::uint8_t rdOut = 0U;
        ExpectBoolTrue(K32::InvokeReadProcessMemory(::GetCurrentProcess(), rawVa, &rdOut, 1U, &nXfer), "ReadProcessMemory[live]");
        EXPECT_EQ(rdOut, wrIn);
        ExpectBoolTrue(K32::InvokeFlushInstructionCache(::GetCurrentProcess(), rawVa, 64U), "FlushInstructionCache[live]");

        WIN32_MEMORY_RANGE_ENTRY rng{ rawVa, 4096U };
        ExpectBoolTrue(K32::InvokePrefetchVirtualMemory(::GetCurrentProcess(), 1U, &rng, 0U), "PrefetchVirtualMemory[live]");
        ExpectWin32Ok(K32::InvokeOfferVirtualMemory(rawVa, 4096U, static_cast<std::uint32_t>(VmOfferPriorityNormal)), "OfferVirtualMemory[live]");
        ExpectWin32Err(K32::InvokeOfferVirtualMemory(nullptr, 0U, static_cast<std::uint32_t>(VmOfferPriorityNormal)), "OfferVirtualMemory[null]");
        ExpectWin32Ok(K32::InvokeReclaimVirtualMemory(rawVa, 4096U), "ReclaimVirtualMemory[live]");
        ExpectWin32Err(K32::InvokeReclaimVirtualMemory(nullptr, 0U), "ReclaimVirtualMemory[null]");
        ExpectBoolTrue(K32::InvokeVirtualFree(rawVa, 0U, MEM_RELEASE), "VirtualFree[live]");

        const auto rMemNotif = K32::InvokeCreateMemoryResourceNotification(static_cast<std::uint32_t>(LowMemoryResourceNotification));
        ExpectPtrNonNull(rMemNotif, "CreateMemoryResourceNotification[live]");
        ScopedWinHandle hMemNotif(rMemNotif.value_or(nullptr));
        if (hMemNotif.Valid())
        {
            std::int32_t memSt = 0;
            ExpectBoolTrue(K32::InvokeQueryMemoryResourceNotification(hMemNotif.Get(), &memSt), "QueryMemoryResourceNotification[live]");
        }

        // FileMapping & MapView*
        const std::string mapNameA = "Local\\CbntK32MapA_" + std::to_string(::GetCurrentProcessId()) + "_" + std::to_string(NextFixtureSequence());
        const auto rMapA = K32::InvokeCreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0U, 4096U, mapNameA.c_str());
        ExpectPtrNonNull(rMapA, "CreateFileMappingA[live]");
        ScopedWinHandle hMapA(rMapA.value_or(nullptr));
        if (hMapA.Valid())
        {
            const auto rOpenA = K32::InvokeOpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, mapNameA.c_str());
            ExpectPtrNonNull(rOpenA, "OpenFileMappingA[live]");
            if (rOpenA.has_value() && *rOpenA != nullptr) { ::CloseHandle(*rOpenA); }

            const auto rView = K32::InvokeMapViewOfFile(hMapA.Get(), FILE_MAP_ALL_ACCESS, 0U, 0U, 4096U);
            ExpectPtrNonNull(rView, "MapViewOfFile[live]");
            if (rView.has_value() && *rView != nullptr)
            {
                ExpectBoolTrue(K32::InvokeFlushViewOfFile(*rView, 4096U), "FlushViewOfFile[live]");
                ExpectBoolTrue(K32::InvokeUnmapViewOfFile(*rView), "UnmapViewOfFile[live]");
            }
            ExpectPtrNull(K32::InvokeMapViewOfFile(MakeBogusHandle(), FILE_MAP_READ, 0U, 0U, 0U), "MapViewOfFile[invalid]");

            const auto rViewEx = K32::InvokeMapViewOfFileEx(hMapA.Get(), FILE_MAP_READ, 0U, 0U, 4096U, nullptr);
            ExpectPtrNonNull(rViewEx, "MapViewOfFileEx[live]");
            if (rViewEx.has_value() && *rViewEx != nullptr)
            {
                ExpectBoolTrue(K32::InvokeUnmapViewOfFileEx(*rViewEx, 0U), "UnmapViewOfFileEx[live]");
            }

            const auto rViewN = K32::InvokeMapViewOfFileExNuma(hMapA.Get(), FILE_MAP_READ, 0U, 0U, 4096U, nullptr, NUMA_NO_PREFERRED_NODE);
            ExpectPtrNonNull(rViewN, "MapViewOfFileExNuma[live]");
            if (rViewN.has_value() && *rViewN != nullptr) { ::UnmapViewOfFile(*rViewN); }
            ExpectPtrNull(K32::InvokeMapViewOfFileExNuma(MakeBogusHandle(), FILE_MAP_READ, 0U, 0U, 0U, nullptr, NUMA_NO_PREFERRED_NODE), "MapViewOfFileExNuma[invalid]");

            const auto rViewApp = K32::InvokeMapViewOfFileFromApp(hMapA.Get(), FILE_MAP_READ, 0ULL, 4096U);
            ExpectPtrNonNull(rViewApp, "MapViewOfFileFromApp[live]");
            if (rViewApp.has_value() && *rViewApp != nullptr) { ::UnmapViewOfFile(*rViewApp); }
            ExpectPtrNull(K32::InvokeMapViewOfFileFromApp(MakeBogusHandle(), FILE_MAP_READ, 0ULL, 0U), "MapViewOfFileFromApp[invalid]");
        }

        const std::wstring mapNameW = L"Local\\CbntK32MapW_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        const auto rMapW = K32::InvokeCreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0U, 4096U, mapNameW.c_str());
        ExpectPtrNonNull(rMapW, "CreateFileMappingW[live]");
        ScopedWinHandle hMapW(rMapW.value_or(nullptr));
        if (hMapW.Valid())
        {
            const auto rOpenW = K32::InvokeOpenFileMappingW(FILE_MAP_READ, FALSE, mapNameW.c_str());
            ExpectPtrNonNull(rOpenW, "OpenFileMappingW[live]");
            if (rOpenW.has_value() && *rOpenW != nullptr) { ::CloseHandle(*rOpenW); }
        }
        const auto rMapApp = K32::InvokeCreateFileMappingFromApp(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 4096ULL, nullptr);
        ExpectPtrNonNull(rMapApp, "CreateFileMappingFromApp[live]");
        if (rMapApp.has_value() && *rMapApp != nullptr) { ::CloseHandle(*rMapApp); }
        const auto rMapNa = K32::InvokeCreateFileMappingNumaA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0U, 4096U, nullptr, NUMA_NO_PREFERRED_NODE);
        ExpectPtrNonNull(rMapNa, "CreateFileMappingNumaA[live]");
        if (rMapNa.has_value() && *rMapNa != nullptr) { ::CloseHandle(*rMapNa); }
        const auto rMapNw = K32::InvokeCreateFileMappingNumaW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0U, 4096U, nullptr, NUMA_NO_PREFERRED_NODE);
        ExpectPtrNonNull(rMapNw, "CreateFileMappingNumaW[live]");
        if (rMapNw.has_value() && *rMapNw != nullptr) { ::CloseHandle(*rMapNw); }

        std::uintptr_t zeroPages = 0U, pageArr = 0U;
        ExpectBoolTrue(K32::InvokeAllocateUserPhysicalPages(::GetCurrentProcess(), &zeroPages, &pageArr), "AllocateUserPhysicalPages[zero]");
        ExpectBoolTrue(K32::InvokeAllocateUserPhysicalPagesNuma(::GetCurrentProcess(), &zeroPages, &pageArr, 0U), "AllocateUserPhysicalPagesNuma[zero]");
        ExpectBoolFalse(K32::InvokeFreeUserPhysicalPages(::GetCurrentProcess(), &zeroPages, &pageArr), "FreeUserPhysicalPages[zero]");
        ExpectBoolFalse(K32::InvokeIsEnclaveTypeSupported(0xFFFFFFFFU), "IsEnclaveTypeSupported[invalid]");

        // GetSystemFileCacheSize (unowned ambiguous fix!)
        std::size_t minCache = 0U, maxCache = 0U;
        std::uint32_t cacheFl = 0U;
        std::size_t minCache2 = 0U, maxCache2 = 0U;
        std::uint32_t cacheFl2 = 0U;
#if defined(_M_X64)
        ExpectBoolTrue(K32::InvokeGetSystemFileCacheSize(&minCache, &maxCache, &cacheFl), "GetSystemFileCacheSize[live_x64]");
        ExpectBoolTrue(K32::InvokeGetSystemFileCacheSize(&minCache2, &maxCache2, &cacheFl2), "GetSystemFileCacheSize[repeat_x64]");
        EXPECT_EQ(cacheFl2, cacheFl);
#else
        ::SetLastError(0U);
        CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeGetSystemFileCacheSize(&minCache, &maxCache, &cacheFl), "GetSystemFileCacheSize[live_w32]");
        ::SetLastError(0U);
        CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeGetSystemFileCacheSize(&minCache2, &maxCache2, &cacheFl2), "GetSystemFileCacheSize[repeat_w32]");
#endif
    }

    // 2. IsBad* family (valid live stack pointers -> 0; null/zero-len -> safe!)
    {
        std::array<std::uint8_t, 32U> rwBuf{};
        const char ansiStr[] = "CbntSafeA";
        const wchar_t wideStr[] = L"CbntSafeW";
        ExpectBoolFalse(K32::InvokeIsBadCodePtr(std::bit_cast<void*>(&::GetCurrentProcessId)), "IsBadCodePtr[valid]");
        ExpectBoolTrue(K32::InvokeIsBadCodePtr(nullptr), "IsBadCodePtr[null]");
        ExpectBoolFalse(K32::InvokeIsBadReadPtr(rwBuf.data(), rwBuf.size()), "IsBadReadPtr[valid]");
        ExpectBoolFalse(K32::InvokeIsBadReadPtr(nullptr, 0U), "IsBadReadPtr[zero_len]");
        ExpectBoolFalse(K32::InvokeIsBadWritePtr(rwBuf.data(), rwBuf.size()), "IsBadWritePtr[valid]");
        ExpectBoolFalse(K32::InvokeIsBadWritePtr(nullptr, 0U), "IsBadWritePtr[zero_len]");
        ExpectBoolFalse(K32::InvokeIsBadHugeReadPtr(rwBuf.data(), rwBuf.size()), "IsBadHugeReadPtr[valid]");
        ExpectBoolFalse(K32::InvokeIsBadHugeReadPtr(nullptr, 0U), "IsBadHugeReadPtr[zero_len]");
        ExpectBoolFalse(K32::InvokeIsBadHugeWritePtr(rwBuf.data(), rwBuf.size()), "IsBadHugeWritePtr[valid]");
        ExpectBoolFalse(K32::InvokeIsBadHugeWritePtr(nullptr, 0U), "IsBadHugeWritePtr[zero_len]");
        ExpectBoolFalse(K32::InvokeIsBadStringPtrA(ansiStr, 16U), "IsBadStringPtrA[valid]");
        ExpectBoolFalse(K32::InvokeIsBadStringPtrA(nullptr, 0U), "IsBadStringPtrA[zero_len]");
        ExpectBoolFalse(K32::InvokeIsBadStringPtrW(wideStr, 16U), "IsBadStringPtrW[valid]");
        ExpectBoolFalse(K32::InvokeIsBadStringPtrW(nullptr, 0U), "IsBadStringPtrW[zero_len]");
    }

    // 3. Toolhelp32 full live enumeration (Process32, Thread32, Module32, Heap32List, Heap32, Toolhelp32ReadProcessMemory)
    {
        const auto rSnap = K32::InvokeCreateToolhelp32Snapshot(TH32CS_SNAPPROCESS | TH32CS_SNAPTHREAD | TH32CS_SNAPMODULE | TH32CS_SNAPHEAPLIST, ::GetCurrentProcessId());
        ExpectPtrNonNull(rSnap, "CreateToolhelp32Snapshot[live]");
        ScopedWinHandle hSnap(rSnap.value_or(INVALID_HANDLE_VALUE));
        ASSERT_TRUE(hSnap.Valid());

        struct LocalProcessEntry32A
        {
            DWORD dwSize;
            DWORD cntUsage;
            DWORD th32ProcessID;
            ULONG_PTR th32DefaultHeapID;
            DWORD th32ModuleID;
            DWORD cntThreads;
            DWORD th32ParentProcessID;
            LONG pcPriClassBase;
            DWORD dwFlags;
            char szExeFile[MAX_PATH];
        };
        static_assert(sizeof(LocalProcessEntry32A) == (sizeof(void*) == 8U ? 304U : 296U));
        LocalProcessEntry32A peA{};
        peA.dwSize = sizeof(peA);
        ExpectBoolTrue(K32::InvokeProcess32First(hSnap.Get(), &peA), "Process32First[live]");
        const auto rPnA = K32::InvokeProcess32Next(hSnap.Get(), &peA);
        if (rPnA.has_value() && *rPnA != 0) { ExpectBoolTrue(rPnA, "Process32Next[live]"); }
        else { ExpectBoolFalse(rPnA, "Process32Next[end]"); }
        ExpectBoolFalse(K32::InvokeProcess32First(MakeBogusHandle(), &peA), "Process32First[invalid]");
        ExpectBoolFalse(K32::InvokeProcess32Next(MakeBogusHandle(), &peA), "Process32Next[invalid]");

        PROCESSENTRY32W peW{};
        peW.dwSize = sizeof(peW);
        ExpectBoolTrue(K32::InvokeProcess32FirstW(hSnap.Get(), &peW), "Process32FirstW[live]");
        const auto rPnW = K32::InvokeProcess32NextW(hSnap.Get(), &peW);
        if (rPnW.has_value() && *rPnW != 0) { ExpectBoolTrue(rPnW, "Process32NextW[live]"); }
        else { ExpectBoolFalse(rPnW, "Process32NextW[end]"); }
        ExpectBoolFalse(K32::InvokeProcess32FirstW(MakeBogusHandle(), &peW), "Process32FirstW[invalid]");
        ExpectBoolFalse(K32::InvokeProcess32NextW(MakeBogusHandle(), &peW), "Process32NextW[invalid]");

        THREADENTRY32 te{};
        te.dwSize = sizeof(te);
        ExpectBoolTrue(K32::InvokeThread32First(hSnap.Get(), &te), "Thread32First[live]");
        const auto rTn = K32::InvokeThread32Next(hSnap.Get(), &te);
        if (rTn.has_value() && *rTn != 0) { ExpectBoolTrue(rTn, "Thread32Next[live]"); }
        else { ExpectBoolFalse(rTn, "Thread32Next[end]"); }
        ExpectBoolFalse(K32::InvokeThread32First(MakeBogusHandle(), &te), "Thread32First[invalid]");
        ExpectBoolFalse(K32::InvokeThread32Next(MakeBogusHandle(), &te), "Thread32Next[invalid]");

        struct LocalModuleEntry32A
        {
            DWORD dwSize;
            DWORD th32ModuleID;
            DWORD th32ProcessID;
            DWORD GlblcntUsage;
            DWORD ProccntUsage;
            BYTE* modBaseAddr;
            DWORD modBaseSize;
            HMODULE hModule;
            char szModule[MAX_MODULE_NAME32 + 1];
            char szExePath[MAX_PATH];
        };
        static_assert(sizeof(LocalModuleEntry32A) == (sizeof(void*) == 8U ? 568U : 548U));
        LocalModuleEntry32A meA{};
        meA.dwSize = sizeof(meA);
        ExpectBoolTrue(K32::InvokeModule32First(hSnap.Get(), &meA), "Module32First[live]");
        ExpectBoolTrue(K32::InvokeModule32Next(hSnap.Get(), &meA), "Module32Next[live]");
        ExpectBoolFalse(K32::InvokeModule32First(MakeBogusHandle(), &meA), "Module32First[invalid]");
        ExpectBoolFalse(K32::InvokeModule32Next(MakeBogusHandle(), &meA), "Module32Next[invalid]");

        MODULEENTRY32W meW{};
        meW.dwSize = sizeof(meW);
        ExpectBoolTrue(K32::InvokeModule32FirstW(hSnap.Get(), &meW), "Module32FirstW[live]");
        ExpectBoolTrue(K32::InvokeModule32NextW(hSnap.Get(), &meW), "Module32NextW[live]");
        ExpectBoolFalse(K32::InvokeModule32FirstW(MakeBogusHandle(), &meW), "Module32FirstW[invalid]");
        ExpectBoolFalse(K32::InvokeModule32NextW(MakeBogusHandle(), &meW), "Module32NextW[invalid]");

        HEAPLIST32 hl{};
        hl.dwSize = sizeof(hl);
        ExpectBoolTrue(K32::InvokeHeap32ListFirst(hSnap.Get(), &hl), "Heap32ListFirst[live]");
        ExpectBoolFalse(K32::InvokeHeap32ListFirst(MakeBogusHandle(), &hl), "Heap32ListFirst[invalid]");
        HEAPENTRY32 he{};
        he.dwSize = sizeof(he);
        const auto rHf = K32::InvokeHeap32First(&he, hl.th32ProcessID, hl.th32HeapID);
        if (rHf.has_value() && *rHf != 0)
        {
            ExpectBoolTrue(rHf, "Heap32First[live]");
            const auto rHn = K32::InvokeHeap32Next(&he);
            if (rHn.has_value() && *rHn != 0) { ExpectBoolTrue(rHn, "Heap32Next[live]"); }
            else { ExpectBoolFalse(rHn, "Heap32Next[end]"); }
        }
        else
        {
            ExpectBoolFalse(rHf, "Heap32First[empty]");
        }
        ExpectBoolFalse(K32::InvokeHeap32Next(nullptr), "Heap32Next[null]");
        const auto rHln = K32::InvokeHeap32ListNext(hSnap.Get(), &hl);
        if (rHln.has_value() && *rHln != 0) { ExpectBoolTrue(rHln, "Heap32ListNext[live]"); }
        else { ExpectBoolFalse(rHln, "Heap32ListNext[end]"); }
        ExpectBoolFalse(K32::InvokeHeap32ListNext(MakeBogusHandle(), &hl), "Heap32ListNext[invalid]");

        const std::uint32_t probeSrc = 0xCAFEBABEU;
        std::uint32_t probeDst = 0U;
        std::size_t thRead = 0U;
        ExpectBoolTrue(K32::InvokeToolhelp32ReadProcessMemory(::GetCurrentProcessId(), &probeSrc, &probeDst, sizeof(probeDst), &thRead), "Toolhelp32ReadProcessMemory[live]");
        EXPECT_EQ(probeDst, probeSrc);
    }

    // 4. NUMA, K32* PSAPI, GetModule*, Rtl*Memory
    {
        std::uint32_t maxNode = 0U;
        ExpectBoolTrue(K32::InvokeGetNumaHighestNodeNumber(&maxNode), "GetNumaHighestNodeNumber[live]");
        std::uint64_t availMem = 0ULL;
        ExpectBoolTrue(K32::InvokeGetNumaAvailableMemoryNode(0U, &availMem), "GetNumaAvailableMemoryNode[node0]");
        ExpectBoolFalse(K32::InvokeGetNumaAvailableMemoryNode(255U, &availMem), "GetNumaAvailableMemoryNode[oob]");
        ExpectBoolTrue(K32::InvokeGetNumaAvailableMemoryNodeEx(0U, &availMem), "GetNumaAvailableMemoryNodeEx[node0]");
        std::uint64_t procMask = 0ULL;
        ExpectBoolTrue(K32::InvokeGetNumaNodeProcessorMask(0U, &procMask), "GetNumaNodeProcessorMask[node0]");
        GROUP_AFFINITY ga{};
        ExpectBoolTrue(K32::InvokeGetNumaNodeProcessorMaskEx(0U, &ga), "GetNumaNodeProcessorMaskEx[node0]");
        std::uint16_t reqM = 0U;
        ExpectBoolFalse(K32::InvokeGetNumaNodeProcessorMask2(0U, nullptr, 0U, &reqM), "GetNumaNodeProcessorMask2[size_query]");
        std::vector<GROUP_AFFINITY> mVec(reqM > 0U ? reqM : 2U);
        std::uint16_t mCap = static_cast<std::uint16_t>(mVec.size());
        ExpectBoolTrue(K32::InvokeGetNumaNodeProcessorMask2(0U, mVec.data(), mCap, &reqM), "GetNumaNodeProcessorMask2[fill]");
        std::uint8_t nNode = 0U;
        ExpectBoolTrue(K32::InvokeGetNumaProcessorNode(0U, &nNode), "GetNumaProcessorNode[cpu0]");
        ExpectBoolTrue(K32::InvokeGetNumaProximityNode(0U, &nNode), "GetNumaProximityNode[prox0]");
        std::uint8_t nNode2 = 0xFFU;
        ExpectBoolTrue(K32::InvokeGetNumaProximityNode(0U, &nNode2), "GetNumaProximityNode[repeat]");
        EXPECT_EQ(nNode2, nNode);
        std::uint16_t nNodeEx = 0U;
        ExpectBoolTrue(K32::InvokeGetNumaProximityNodeEx(0U, &nNodeEx), "GetNumaProximityNodeEx[prox0]");
        ExpectBoolFalse(K32::InvokeGetNumaNodeNumberFromHandle(MakeBogusHandle(), &nNodeEx), "GetNumaNodeNumberFromHandle[invalid]");
        ExpectBoolFalse(K32::InvokeGetNumaNodeNumberFromHandle(nullptr, &nNodeEx), "GetNumaNodeNumberFromHandle[null]");

        // K32* PSAPI
        std::uint32_t drvNeed = 0U;
        ExpectBoolTrue(K32::InvokeK32EnumDeviceDrivers(nullptr, 0U, &drvNeed), "K32EnumDeviceDrivers[size_query]");
        std::vector<void*> drvs((drvNeed / sizeof(void*)) + 16U, nullptr);
        ExpectBoolTrue(K32::InvokeK32EnumDeviceDrivers(drvs.data(), static_cast<std::uint32_t>(drvs.size() * sizeof(void*)), &drvNeed), "K32EnumDeviceDrivers[fill]");
        if (!drvs.empty() && drvs[0] != nullptr)
        {
            std::array<char, MAX_PATH> dA{};
            std::array<wchar_t, MAX_PATH> dW{};
            ExpectValNe(K32::InvokeK32GetDeviceDriverBaseNameA(drvs[0], dA.data(), static_cast<std::uint32_t>(dA.size())), 0U, "K32GetDeviceDriverBaseNameA[live]");
            ExpectValNe(K32::InvokeK32GetDeviceDriverBaseNameW(drvs[0], dW.data(), static_cast<std::uint32_t>(dW.size())), 0U, "K32GetDeviceDriverBaseNameW[live]");
            ExpectValNe(K32::InvokeK32GetDeviceDriverFileNameA(drvs[0], dA.data(), static_cast<std::uint32_t>(dA.size())), 0U, "K32GetDeviceDriverFileNameA[live]");
            ExpectValNe(K32::InvokeK32GetDeviceDriverFileNameW(drvs[0], dW.data(), static_cast<std::uint32_t>(dW.size())), 0U, "K32GetDeviceDriverFileNameW[live]");
        }
        ExpectBoolFalse(K32::InvokeK32GetDeviceDriverBaseNameA(nullptr, nullptr, 0U), "K32GetDeviceDriverBaseNameA[null]");
        ExpectBoolFalse(K32::InvokeK32GetDeviceDriverBaseNameW(nullptr, nullptr, 0U), "K32GetDeviceDriverBaseNameW[null]");
        ExpectBoolFalse(K32::InvokeK32GetDeviceDriverFileNameA(nullptr, nullptr, 0U), "K32GetDeviceDriverFileNameA[null]");
        ExpectBoolFalse(K32::InvokeK32GetDeviceDriverFileNameW(nullptr, nullptr, 0U), "K32GetDeviceDriverFileNameW[null]");

        std::array<HMODULE, 64U> mods{};
        std::uint32_t modNeed = 0U;
        ExpectBoolTrue(K32::InvokeK32EnumProcessModules(::GetCurrentProcess(), mods.data(), static_cast<std::uint32_t>(mods.size() * sizeof(HMODULE)), &modNeed), "K32EnumProcessModules[live]");
        ExpectBoolTrue(K32::InvokeK32EnumProcessModulesEx(::GetCurrentProcess(), mods.data(), static_cast<std::uint32_t>(mods.size() * sizeof(HMODULE)), &modNeed, 0x03U), "K32EnumProcessModulesEx[live]");
        HMODULE hK32 = ::GetModuleHandleW(L"kernel32.dll");
        ASSERT_NE(hK32, nullptr);
        std::array<char, MAX_PATH> mBufA{};
        std::array<wchar_t, MAX_PATH> mBufW{};
        ExpectValNe(K32::InvokeK32GetModuleBaseNameA(::GetCurrentProcess(), hK32, mBufA.data(), static_cast<std::uint32_t>(mBufA.size())), 0U, "K32GetModuleBaseNameA[live]");
        ExpectValNe(K32::InvokeK32GetModuleBaseNameW(::GetCurrentProcess(), hK32, mBufW.data(), static_cast<std::uint32_t>(mBufW.size())), 0U, "K32GetModuleBaseNameW[live]");
        ExpectValNe(K32::InvokeK32GetModuleFileNameExA(::GetCurrentProcess(), hK32, mBufA.data(), static_cast<std::uint32_t>(mBufA.size())), 0U, "K32GetModuleFileNameExA[live]");
        ExpectValNe(K32::InvokeK32GetModuleFileNameExW(::GetCurrentProcess(), hK32, mBufW.data(), static_cast<std::uint32_t>(mBufW.size())), 0U, "K32GetModuleFileNameExW[live]");
        ExpectValNe(K32::InvokeK32GetProcessImageFileNameA(::GetCurrentProcess(), mBufA.data(), static_cast<std::uint32_t>(mBufA.size())), 0U, "K32GetProcessImageFileNameA[live]");
        ExpectValNe(K32::InvokeK32GetProcessImageFileNameW(::GetCurrentProcess(), mBufW.data(), static_cast<std::uint32_t>(mBufW.size())), 0U, "K32GetProcessImageFileNameW[live]");
        ExpectValNe(K32::InvokeGetModuleFileNameA(hK32, mBufA.data(), static_cast<std::uint32_t>(mBufA.size())), 0U, "GetModuleFileNameA[live]");
        ExpectValNe(K32::InvokeGetModuleFileNameW(hK32, mBufW.data(), static_cast<std::uint32_t>(mBufW.size())), 0U, "GetModuleFileNameW[live]");
        ExpectBoolFalse(K32::InvokeGetModuleFileNameW(MakeBogusModule(), mBufW.data(), 0U), "GetModuleFileNameW[invalid]");
        ExpectPtrNonNull(K32::InvokeGetModuleHandleA("kernel32.dll"), "GetModuleHandleA[k32]");
        ExpectPtrNonNull(K32::InvokeGetModuleHandleW(L"kernel32.dll"), "GetModuleHandleW[k32]");
        HMODULE hOutA = nullptr, hOutW = nullptr;
        ExpectBoolTrue(K32::InvokeGetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, "kernel32.dll", &hOutA), "GetModuleHandleExA[k32]");
        ExpectBoolTrue(K32::InvokeGetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, L"kernel32.dll", &hOutW), "GetModuleHandleExW[k32]");
        ExpectPtrNonNull(K32::InvokeGetProcAddress(hK32, "GetCurrentProcessId"), "GetProcAddress[live]");

        struct LocalModInfo { void* lpBaseOfDll; std::uint32_t SizeOfImage; void* EntryPoint; };
        LocalModInfo lmi{};
        ExpectBoolTrue(K32::InvokeK32GetModuleInformation(::GetCurrentProcess(), hK32, &lmi, sizeof(lmi)), "K32GetModuleInformation[live]");
        struct LocalProcMemCounters { std::uint32_t cb; std::uint32_t PageFaultCount; std::size_t PeakWorkingSetSize; std::size_t WorkingSetSize; std::size_t QuotaPeakPagedPoolUsage; std::size_t QuotaPagedPoolUsage; std::size_t QuotaPeakNonPagedPoolUsage; std::size_t QuotaNonPagedPoolUsage; std::size_t PagefileUsage; std::size_t PeakPagefileUsage; };
        LocalProcMemCounters pmc{};
        pmc.cb = sizeof(pmc);
        ExpectBoolTrue(K32::InvokeK32GetProcessMemoryInfo(::GetCurrentProcess(), &pmc, sizeof(pmc)), "K32GetProcessMemoryInfo[live]");
        struct LocalPerfInfo { std::uint32_t cb; std::size_t CommitTotal; std::size_t CommitLimit; std::size_t CommitPeak; std::size_t PhysicalTotal; std::size_t PhysicalAvailable; std::size_t SystemCache; std::size_t KernelTotal; std::size_t KernelPaged; std::size_t KernelNonpaged; std::size_t PageSize; std::uint32_t HandleCount; std::uint32_t ProcessCount; std::uint32_t ThreadCount; };
        LocalPerfInfo lpi{};
        lpi.cb = sizeof(lpi);
        ExpectBoolTrue(K32::InvokeK32GetPerformanceInfo(&lpi, sizeof(lpi)), "K32GetPerformanceInfo[live]");
        ExpectBoolFalse(K32::InvokeK32GetPerformanceInfo(&lpi, 4U), "K32GetPerformanceInfo[small]");

        std::size_t minWs = 0U, maxWs = 0U;
        std::uint32_t wsFl = 0U;
        ExpectBoolTrue(K32::InvokeGetProcessWorkingSetSize(::GetCurrentProcess(), &minWs, &maxWs), "GetProcessWorkingSetSize[live]");
        ExpectBoolTrue(K32::InvokeGetProcessWorkingSetSizeEx(::GetCurrentProcess(), &minWs, &maxWs, &wsFl), "GetProcessWorkingSetSizeEx[live]");
        ExpectBoolTrue(K32::InvokeK32EmptyWorkingSet(::GetCurrentProcess()), "K32EmptyWorkingSet[live]");
        ExpectBoolTrue(K32::InvokeK32InitializeProcessForWsWatch(::GetCurrentProcess()), "K32InitializeProcessForWsWatch[live]");
        std::vector<std::uint8_t> wsBuf(4096U, 0U);
        ExpectBoolFalse(K32::InvokeK32GetWsChanges(MakeBogusHandle(), wsBuf.data(), static_cast<std::uint32_t>(wsBuf.size())), "K32GetWsChanges[invalid]");
        std::uint32_t wsExCb = static_cast<std::uint32_t>(wsBuf.size());
        ExpectBoolFalse(K32::InvokeK32GetWsChangesEx(MakeBogusHandle(), wsBuf.data(), &wsExCb), "K32GetWsChangesEx[invalid]");
        ExpectBoolFalse(K32::InvokeK32QueryWorkingSet(MakeBogusHandle(), wsBuf.data(), static_cast<std::uint32_t>(wsBuf.size())), "K32QueryWorkingSet[invalid]");
        ExpectBoolFalse(K32::InvokeK32QueryWorkingSetEx(MakeBogusHandle(), wsBuf.data(), static_cast<std::uint32_t>(wsBuf.size())), "K32QueryWorkingSetEx[invalid]");

        // RtlFillMemory, RtlMoveMemory, RtlZeroMemory (BOTH x64 and Win32!)
        std::array<std::uint8_t, 32U> memA{};
        std::array<std::uint8_t, 32U> memB{};
        ExpectVoidOk(K32::InvokeRtlFillMemory(memA.data(), memA.size(), 0xA5U), "RtlFillMemory[live]");
        EXPECT_EQ(memA[0], 0xA5U);
        ExpectVoidOk(K32::InvokeRtlFillMemory(memA.data(), 0U, 0xFFU), "RtlFillMemory[zero_len]");
        ExpectVoidOk(K32::InvokeRtlMoveMemory(memB.data(), memA.data(), memA.size()), "RtlMoveMemory[live]");
        EXPECT_EQ(memB[31], 0xA5U);
        ExpectVoidOk(K32::InvokeRtlMoveMemory(memB.data() + 4U, memB.data(), 16U), "RtlMoveMemory[overlap]");
        ExpectVoidOk(K32::InvokeRtlZeroMemory(memA.data(), memA.size()), "RtlZeroMemory[live]");
        EXPECT_EQ(memA[0], 0U);
        ExpectVoidOk(K32::InvokeRtlZeroMemory(memA.data(), 0U), "RtlZeroMemory[zero_len]");

        // RtlCopyMemory & RtlCompareMemory (x64-only pe_absent_win32!)
#if defined(_M_X64)
        memA.fill(0x3CU);
        ExpectVoidOk(K32::InvokeRtlCopyMemory(memB.data(), memA.data(), memA.size()), "RtlCopyMemory[live]");
        ExpectVoidOk(K32::InvokeRtlCopyMemory(memB.data(), memA.data(), 0U), "RtlCopyMemory[zero_len]");
        ExpectValEq(K32::InvokeRtlCompareMemory(memA.data(), memB.data(), memA.size()), memA.size(), "RtlCompareMemory[equal]");
        memB[8] = 0xFFU;
        ExpectValEq(K32::InvokeRtlCompareMemory(memA.data(), memB.data(), memA.size()), 8U, "RtlCompareMemory[diff_at_8]");
#else
        {
            const auto m1 = K32::ResolveRtlCopyMemory();
            EXPECT_FALSE(m1.has_value());
            if (!m1) { EXPECT_EQ(m1.error().code, CbNt::LoadErrorCode::ExportNotFound); }
            const auto m2 = K32::ResolveRtlCompareMemory();
            EXPECT_FALSE(m2.has_value());
            if (!m2) { EXPECT_EQ(m2.error().code, CbNt::LoadErrorCode::ExportNotFound); }
        }
#endif
    }
}


TEST(Func_RaiiKernel32_MemoryHeapPsapi, TypedBoundaryVerification)
{
    ScopedHandleLeakGuard leakGuard;
    // kernel32!GetProcessesInVirtualizationContext
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectWin32Err(K32::InvokeGetProcessesInVirtualizationContext(L"123", c0_b1.data(), nullptr), "GetProcessesInVirtualizationContext[invalid_b1]");
    }
    // kernel32!MapUserPhysicalPages
    {
        ExpectBoolFalse(K32::InvokeMapUserPhysicalPages(nullptr, static_cast<std::uintptr_t>(0), nullptr), "MapUserPhysicalPages[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        alignas(16) std::array<std::uintptr_t, 64U> c1_b2{};
        ExpectBoolFalse(K32::InvokeMapUserPhysicalPages(c1_b0.data(), static_cast<std::uintptr_t>(0), c1_b2.data()), "MapUserPhysicalPages[invalid_b2]");
    }
    // kernel32!MapUserPhysicalPagesScatter
    {
        ExpectBoolTrue(K32::InvokeMapUserPhysicalPagesScatter(nullptr, static_cast<std::uintptr_t>(0), nullptr), "MapUserPhysicalPagesScatter[b1]");
        alignas(16) std::array<void*, 64U> c1_b0{};
        alignas(16) std::array<std::uintptr_t, 64U> c1_b2{};
        ExpectBoolTrue(K32::InvokeMapUserPhysicalPagesScatter(c1_b0.data(), static_cast<std::uintptr_t>(0), c1_b2.data()), "MapUserPhysicalPagesScatter[b2]");
    }
    // kernel32!ReplacePartitionUnit
    {
        alignas(16) std::array<wchar_t, 256U> c0_b0{};
        alignas(16) std::array<wchar_t, 256U> c0_b1{};
        ExpectBoolFalse(K32::InvokeReplacePartitionUnit(c0_b0.data(), c0_b1.data(), static_cast<std::uint32_t>(1U)), "ReplacePartitionUnit[invalid_b1]");
    }
#if defined(_M_X64)
    // kernel32!RtlVirtualUnwind2
    {
        alignas(16) AlignedContextBuf c0_b4{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b5{};
        alignas(16) std::array<void*, 64U> c0_b6{};
        alignas(16) std::array<std::uint64_t, 64U> c0_b7{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b8{};
        alignas(16) std::array<std::uint64_t, 64U> c0_b9{};
        alignas(16) std::array<std::uint64_t, 64U> c0_b10{};
        ExpectNtErr(K32::InvokeRtlVirtualUnwind2(static_cast<std::uint32_t>(1U), static_cast<std::uint64_t>(1U), static_cast<std::uint64_t>(1U), nullptr, &c0_b4.hdr, c0_b5.data(), c0_b6.data(), c0_b7.data(), c0_b8.data(), c0_b9.data(), c0_b10.data(), nullptr, static_cast<std::uint32_t>(1U)), "RtlVirtualUnwind2[invalid_b1]");
    }
#else
    {
        const auto missing = K32::ResolveRtlVirtualUnwind2();
        EXPECT_FALSE(missing.has_value()) << "RtlVirtualUnwind2[win32_absent]";
        if (!missing)
        {
            EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
#endif
}
