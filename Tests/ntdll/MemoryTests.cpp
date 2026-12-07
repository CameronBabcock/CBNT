#include "TestHelpers.h"

#include <array>
#include <cstring>

namespace
{
    struct MemoryTestConfig
    {
        static constexpr std::size_t AllocationSizeBytes = 65536;
        static constexpr std::size_t HeapBlockSizeBytes = 256;
        static constexpr std::uint8_t PatternByte = 0x5AU;
        static constexpr std::uint32_t InvalidProtectFlags = 0xDEADBEEFU;
    };
} // namespace

TEST(NtDllMemory, NtAllocateProtectQueryFreeVirtualMemoryLifecycle)
{
    auto fnAlloc = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtAllocateVirtualMemory>("NtAllocateVirtualMemory");
    auto fnProtect = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtProtectVirtualMemory>("NtProtectVirtualMemory");
    auto fnQuery = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtQueryVirtualMemory>("NtQueryVirtualMemory");
    auto fnFree = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtFreeVirtualMemory>("NtFreeVirtualMemory");

    ASSERT_TRUE(fnAlloc.has_value());
    ASSERT_TRUE(fnProtect.has_value());
    ASSERT_TRUE(fnQuery.has_value());
    ASSERT_TRUE(fnFree.has_value());

    void* baseAddress{ nullptr };
    std::size_t regionSize{ MemoryTestConfig::AllocationSizeBytes };

    const CbNt::NtStatus allocStatus = (*fnAlloc)(
        CbNt::NtDll::CurrentProcessHandle,
        &baseAddress,
        0,
        &regionSize,
        MEM_RESERVE | MEM_COMMIT,
        PAGE_READWRITE);

    ASSERT_EQ(allocStatus, CbNt::StatusCode::Success);
    ASSERT_NE(baseAddress, nullptr);
    EXPECT_GE(regionSize, MemoryTestConfig::AllocationSizeBytes);

    // Ensure cleanup on any assertion failure via RAII scope guard
    struct ScopedNtVirtMem
    {
        CbNt::NtDll::TFnNtFreeVirtualMemory freeFn;
        void* base;
        ~ScopedNtVirtMem() noexcept
        {
            if (base != nullptr)
            {
                std::size_t sz{ 0 };
                static_cast<void>(freeFn(CbNt::NtDll::CurrentProcessHandle, &base, &sz, MEM_RELEASE));
            }
        }
    } guard{ *fnFree, baseAddress };

    // Verify writable and zero-initialized
    auto* bytes = static_cast<std::uint8_t*>(baseAddress);
    EXPECT_EQ(bytes[0], 0U);
    bytes[0] = MemoryTestConfig::PatternByte;
    EXPECT_EQ(bytes[0], MemoryTestConfig::PatternByte);

    // Query basic memory information
    CbNt::NtDll::MemoryBasicInformation mbi{};
    std::size_t returnedLength{ 0 };
    const CbNt::NtStatus queryStatus = (*fnQuery)(
        CbNt::NtDll::CurrentProcessHandle,
        baseAddress,
        CbNt::NtDll::MemoryInformationClass::MemoryBasicInformation,
        &mbi,
        sizeof(mbi),
        &returnedLength);
    EXPECT_EQ(queryStatus, CbNt::StatusCode::Success);
    EXPECT_EQ(returnedLength, sizeof(mbi));
    EXPECT_EQ(mbi.baseAddress, baseAddress);
    EXPECT_EQ(mbi.state, static_cast<std::uint32_t>(MEM_COMMIT));
    EXPECT_EQ(mbi.protect, static_cast<std::uint32_t>(PAGE_READWRITE));

    // Change protection to PAGE_READONLY and verify old protection reported
    void* protectBase = baseAddress;
    std::size_t protectSize = regionSize;
    std::uint32_t oldProtect{ 0 };
    const CbNt::NtStatus protStatus = (*fnProtect)(
        CbNt::NtDll::CurrentProcessHandle,
        &protectBase,
        &protectSize,
        PAGE_READONLY,
        &oldProtect);
    EXPECT_EQ(protStatus, CbNt::StatusCode::Success);
    EXPECT_EQ(oldProtect, static_cast<std::uint32_t>(PAGE_READWRITE));

    // Error condition: invalid page protection must fail cleanly
    const CbNt::NtStatus badProtStatus = (*fnProtect)(
        CbNt::NtDll::CurrentProcessHandle,
        &protectBase,
        &protectSize,
        MemoryTestConfig::InvalidProtectFlags,
        &oldProtect);
    EXPECT_EQ(badProtStatus, CbNt::StatusCode::InvalidPageProtection);

    // Explicit release via NtFreeVirtualMemory
    std::size_t releaseSize{ 0 };
    const CbNt::NtStatus freeStatus = (*fnFree)(
        CbNt::NtDll::CurrentProcessHandle,
        &baseAddress,
        &releaseSize,
        MEM_RELEASE);
    EXPECT_EQ(freeStatus, CbNt::StatusCode::Success);
    guard.base = nullptr;
}

TEST(NtDllMemory, NtCreateMapQueryUnmapSectionLifecycle)
{
    auto fnCreate = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtCreateSection>("NtCreateSection");
    auto fnMap = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtMapViewOfSection>("NtMapViewOfSection");
    auto fnUnmap = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtUnmapViewOfSection>("NtUnmapViewOfSection");
    auto fnQuerySec = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtQuerySection>("NtQuerySection");

    ASSERT_TRUE(fnCreate.has_value());
    ASSERT_TRUE(fnMap.has_value());
    ASSERT_TRUE(fnUnmap.has_value());
    ASSERT_TRUE(fnQuerySec.has_value());

    CbNt::Testing::UniqueNtHandle sectionHandle;
    LARGE_INTEGER maxSize{};
    maxSize.QuadPart = static_cast<LONGLONG>(MemoryTestConfig::AllocationSizeBytes);

    const CbNt::NtStatus createStatus = (*fnCreate)(
        sectionHandle.Put(),
        SECTION_ALL_ACCESS,
        nullptr,
        &maxSize,
        PAGE_READWRITE,
        SEC_COMMIT,
        nullptr);
    ASSERT_EQ(createStatus, CbNt::StatusCode::Success);
    ASSERT_TRUE(static_cast<bool>(sectionHandle));

    CbNt::NtDll::SectionBasicInformation secInfo{};
    std::size_t retLen{ 0 };
    const CbNt::NtStatus queryStatus = (*fnQuerySec)(
        sectionHandle.Get(),
        CbNt::NtDll::SectionInformationClass::SectionBasicInformation,
        &secInfo,
        sizeof(secInfo),
        &retLen);
    EXPECT_EQ(queryStatus, CbNt::StatusCode::Success);
    EXPECT_GE(secInfo.maximumSize.QuadPart, maxSize.QuadPart);

    void* viewBase{ nullptr };
    std::size_t viewSize{ 0 };
    const CbNt::NtStatus mapStatus = (*fnMap)(
        sectionHandle.Get(),
        CbNt::NtDll::CurrentProcessHandle,
        &viewBase,
        0,
        0,
        nullptr,
        &viewSize,
        CbNt::NtDll::SectionInherit::ViewUnmap,
        0,
        PAGE_READWRITE);
    ASSERT_EQ(mapStatus, CbNt::StatusCode::Success);
    ASSERT_NE(viewBase, nullptr);
    EXPECT_GE(viewSize, MemoryTestConfig::AllocationSizeBytes);

    auto* viewBytes = static_cast<std::uint8_t*>(viewBase);
    viewBytes[0] = MemoryTestConfig::PatternByte;
    EXPECT_EQ(viewBytes[0], MemoryTestConfig::PatternByte);

    const CbNt::NtStatus unmapStatus = (*fnUnmap)(CbNt::NtDll::CurrentProcessHandle, viewBase);
    EXPECT_EQ(unmapStatus, CbNt::StatusCode::Success);
}

TEST(NtDllMemory, RtlHeapAllocateSizeFreeLifecycle)
{
    auto fnAlloc = CbNt::NtDll::Resolve<CbNt::NtDll::TFnRtlAllocateHeap>("RtlAllocateHeap");
    auto fnSize = CbNt::NtDll::Resolve<CbNt::NtDll::TFnRtlSizeHeap>("RtlSizeHeap");
    auto fnFree = CbNt::NtDll::Resolve<CbNt::NtDll::TFnRtlFreeHeap>("RtlFreeHeap");

    ASSERT_TRUE(fnAlloc.has_value());
    ASSERT_TRUE(fnSize.has_value());
    ASSERT_TRUE(fnFree.has_value());

    HANDLE processHeap = ::GetProcessHeap();
    ASSERT_NE(processHeap, nullptr);

    void* block = (*fnAlloc)(processHeap, HEAP_ZERO_MEMORY, MemoryTestConfig::HeapBlockSizeBytes);
    ASSERT_NE(block, nullptr);

    const std::size_t reportedSize = (*fnSize)(processHeap, 0, block);
    EXPECT_GE(reportedSize, MemoryTestConfig::HeapBlockSizeBytes);

    const auto* byteView = static_cast<const std::uint8_t*>(block);
    EXPECT_EQ(byteView[0], 0U);
    EXPECT_EQ(byteView[MemoryTestConfig::HeapBlockSizeBytes - 1], 0U);

    const std::uint8_t freed = (*fnFree)(processHeap, 0, block);
    EXPECT_NE(freed, 0U);
}
