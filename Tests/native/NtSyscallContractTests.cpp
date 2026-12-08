/// @file NtSyscallContractTests.cpp
/// @brief Live VM contract, ReturnLength, lifecycle, and kernel syscall ABI contract proof tests
///        across Scope A (NT syscalls), Scope B (Win32k/DXGK syscalls), and Scope C (ntdll exports).
/// @note Strictly follows cpp_coding_guidelines.md (zero manual handle leaks, zero C-style casts,
///       no sleep() for synchronization, safe non-destructive calls only).

#include "Native/WindowsNative.h"

#include <gtest/gtest.h>
#include "NativeTestHarness.h"

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>

namespace
{
using namespace CbNt::Native;

constexpr std::uintptr_t kInvalidHandleSentinel = 0x12345678ULL;

NtHandle InvalidHandle() noexcept
{
    return std::bit_cast<NtHandle>(kInvalidHandleSentinel);
}

// ===========================================================================
// 1. Live VM binary proof of verified kernel syscall ABI contracts on Build 26340.10032
// ===========================================================================

TEST(Light_SyscallAbiProofs, NtManageWobTicketContracts)
{
    const OsBuildInfo build = QueryLiveOsBuildInfo();
    if (build.buildNumber < Builds::Win11_26340_10032::BuildIdentity::BuildNumber)
    {
        GTEST_SKIP() << "NtManageWobTicket verified on Build 26340+.";
    }

    // Invalid information class -> STATUS_INVALID_INFO_CLASS
    std::uint32_t retLen = 0xDEADBEEFU;
    WobTicketQosInfo qos{};
    const auto rBadClass = InvokeNtManageWobTicket(
        static_cast<WobInformationClass>(99U),
        &qos,
        static_cast<std::uint32_t>(sizeof(qos)),
        &retLen);
    ASSERT_TRUE(rBadClass.has_value());
    EXPECT_EQ(*rBadClass, NtStatusCode::InvalidInfoClass);

    // QueryQos with short buffer (4 bytes) -> STATUS_INFO_LENGTH_MISMATCH + returnLength == 16
    std::uint32_t tinyBuf = 0U;
    retLen = 0U;
    const auto rShortQos = InvokeNtManageWobTicket(
        WobInformationClass::QueryQos,
        &tinyBuf,
        static_cast<std::uint32_t>(sizeof(tinyBuf)),
        &retLen);
    ASSERT_TRUE(rShortQos.has_value());
    EXPECT_EQ(*rShortQos, NtStatusCode::InfoLengthMismatch);
    EXPECT_EQ(retLen, static_cast<std::uint32_t>(sizeof(WobTicketQosInfo)));

    // QueryQos with invalid revision (0 != 1) -> STATUS_REVISION_MISMATCH + returnLength == 16
    qos.revision = 0U;
    retLen = 0U;
    const auto rBadRev = InvokeNtManageWobTicket(
        WobInformationClass::QueryQos,
        &qos,
        static_cast<std::uint32_t>(sizeof(qos)),
        &retLen);
    ASSERT_TRUE(rBadRev.has_value());
    EXPECT_EQ(*rBadRev, NtStatusCode::RevisionMismatch);
    EXPECT_EQ(retLen, static_cast<std::uint32_t>(sizeof(WobTicketQosInfo)));

    // QueryCpuPriority with short buffer -> STATUS_INFO_LENGTH_MISMATCH + returnLength == 16
    std::uint64_t halfBuf = 0U;
    retLen = 0U;
    const auto rShortPrio = InvokeNtManageWobTicket(
        WobInformationClass::QueryCpuPriority,
        &halfBuf,
        static_cast<std::uint32_t>(sizeof(halfBuf)),
        &retLen);
    ASSERT_TRUE(rShortPrio.has_value());
    EXPECT_EQ(*rShortPrio, NtStatusCode::InfoLengthMismatch);
    EXPECT_EQ(retLen, static_cast<std::uint32_t>(sizeof(WobTicketPriorityInfo)));
}

TEST(Light_SyscallAbiProofs, NtCreateCpuPartitionUsesFiveParameters)
{
    // Naive legacy prototypes declare only 3 parameters; Build 26340 KiArgumentTable has sa=1 (5 parameters).
    // Passing an invalid 16-byte extended parameter tag (0) proves the kernel reads params 4 & 5!
    UniqueNtHandle partitionHandle;
    CpuPartitionExtendedParameter invalidParam{};
    invalidParam.type = CpuPartitionExtendedParameterType::Invalid;
    const auto status = InvokeNtCreateCpuPartition(
        partitionHandle.Put(),
        GENERIC_ALL,
        nullptr,
        &invalidParam,
        1U);
    ASSERT_TRUE(status.has_value());
    EXPECT_EQ(*status, NtStatusCode::InvalidParameter);
}

TEST(Light_SyscallAbiProofs, NtSetInformationCpuPartitionParam7IsPointerNotUlong)
{
    // Naive legacy prototypes declare param 7 as by-value `_Reserved_ ULONG`.
    // Build 26340 probes param 7 as a writable 32-bit user pointer (`PULONG`).
    std::array<std::byte, 8U> smallBuf{};
    std::uint32_t returnLength = 0xCAFEBABEU;

    // Invalid info class returns STATUS_INVALID_INFO_CLASS before probing param 7.
    const auto rBadClass = InvokeNtSetInformationCpuPartition(
        InvalidHandle(),
        99U,
        smallBuf.data(),
        static_cast<std::uint32_t>(smallBuf.size()),
        nullptr,
        0U,
        &returnLength);
    ASSERT_TRUE(rBadClass.has_value());
    EXPECT_EQ(*rBadClass, NtStatusCode::InvalidInfoClass);

    // Passing nullptr as param 7 (what a naive `_Reserved_ ULONG = 0` sends!) triggers STATUS_ACCESS_VIOLATION.
    const auto rNullPtr = InvokeNtSetInformationCpuPartition(
        InvalidHandle(),
        0U,
        smallBuf.data(),
        static_cast<std::uint32_t>(smallBuf.size()),
        nullptr,
        0U,
        nullptr);
    ASSERT_TRUE(rNullPtr.has_value());
    EXPECT_EQ(*rNullPtr, NtStatusCode::AccessViolation);

    // Passing a valid pointer succeeds probing and reaches the length check (STATUS_INFO_LENGTH_MISMATCH).
    const auto rValidPtr = InvokeNtSetInformationCpuPartition(
        InvalidHandle(),
        0U,
        smallBuf.data(),
        static_cast<std::uint32_t>(smallBuf.size()),
        nullptr,
        0U,
        &returnLength);
    ASSERT_TRUE(rValidPtr.has_value());
    EXPECT_EQ(*rValidPtr, NtStatusCode::InfoLengthMismatch);
}

TEST(Light_SyscallAbiProofs, NtQuerySecurityPolicyParam4IsPointerNotValueEnum)
{
    // Naive legacy prototypes declare param 4 as by-value `_In_ SECURE_SETTING_VALUE_TYPE`.
    // Build 26340 calls `ProbeForWrite(a4, 4, 4)`!
    wchar_t policyBuf[] = L"TestPolicy";
    wchar_t keyBuf[] = L"TestKey";
    wchar_t valBuf[] = L"TestValue";
    UnicodeString policy = MakeUnicodeString(policyBuf, 10U);
    UnicodeString key = MakeUnicodeString(keyBuf, 7U);
    UnicodeString val = MakeUnicodeString(valBuf, 9U);
    std::array<std::byte, 16U> outBuf{};
    std::uint32_t outSize = static_cast<std::uint32_t>(outBuf.size());

    // Passing enum value 0 as pointer triggers STATUS_ACCESS_VIOLATION.
    const auto rNull = InvokeNtQuerySecurityPolicy(&policy, &key, &val, nullptr, outBuf.data(), &outSize);
    ASSERT_TRUE(rNull.has_value());
    EXPECT_EQ(*rNull, NtStatusCode::AccessViolation);

    // Passing a valid SecureSettingValueType* passes ProbeForWrite (never returns AccessViolation).
    SecureSettingValueType outType = SecureSettingValueType::SecureSettingValueTypeUnknown;
    outSize = static_cast<std::uint32_t>(outBuf.size());
    const auto rValid = InvokeNtQuerySecurityPolicy(&policy, &key, &val, &outType, outBuf.data(), &outSize);
    ASSERT_TRUE(rValid.has_value());
    EXPECT_NE(*rValid, NtStatusCode::AccessViolation);
}

TEST(Light_SyscallAbiProofs, NtGetNlsSectionPtrWritesFull64BitSectionSize)
{
    // Naive legacy prototypes declare `_Out_ PULONG SectionSize` (4 bytes).
    // Build 26340 probes & writes `*(_QWORD*)SectionSize` (8 bytes — 4-byte stack smash on x64!).
    void* sectionPtr = nullptr;
    void* bogusContext = nullptr;
    constexpr std::uint64_t kCanary = 0xDEADBEEF12345678ULL;
    SizeT sectionSize = kCanary;

    // Non-null ContextData from UserMode -> STATUS_INVALID_PARAMETER_3
    const auto rBadCtx = InvokeNtGetNlsSectionPtr(11U, 1252U, &bogusContext, &sectionPtr, &sectionSize);
    ASSERT_TRUE(rBadCtx.has_value());
    EXPECT_EQ(*rBadCtx, NtStatusCode::InvalidParameter3);

    // Valid call for codepage 1252 (sectionType 11 = codepage NLS table): verify upper 32 bits are cleared!
    sectionSize = kCanary;
    const auto rOk = InvokeNtGetNlsSectionPtr(11U, 1252U, nullptr, &sectionPtr, &sectionSize);
    ASSERT_TRUE(rOk.has_value());
    ASSERT_EQ(*rOk, NtStatusCode::Success) << "Expected codepage 1252 NLS table (SectionType=11) to map cleanly.";
    EXPECT_NE(sectionPtr, nullptr);
    EXPECT_GT(sectionSize, 0U);
    EXPECT_EQ(sectionSize >> 32U, 0U) << "Upper 32 bits were overwritten, proving 8-byte SizeT* write!";
    static_cast<void>(InvokeNtUnmapViewOfSection(PseudoHandles::CurrentProcess(), sectionPtr));
}

TEST(Light_SyscallAbiProofs, NtPssCaptureVaSpaceBulkIsInOut)
{
    std::array<std::byte, 64U> smallBuf{};
    SizeT retLen = 0U;
    auto* hdr = std::bit_cast<NtPssMemoryBulkInformation*>(smallBuf.data());
    hdr->queryFlags = 0x8U; // invalid flag bit (kernel checks (flags & 0xFFFFFFFC) != 0 -> STATUS_NOT_SUPPORTED)

    const auto rBadFlag = InvokeNtPssCaptureVaSpaceBulk(
        PseudoHandles::CurrentProcess(),
        nullptr,
        hdr,
        smallBuf.size(),
        &retLen);
    ASSERT_TRUE(rBadFlag.has_value());
    EXPECT_TRUE(*rBadFlag == NtStatusCode::NotSupported || *rBadFlag == NtStatusCode::InfoLengthMismatch);

    std::vector<std::byte> bulkBuf(65536U, std::byte{ 0 });
    auto* validHdr = std::bit_cast<NtPssMemoryBulkInformation*>(bulkBuf.data());
    validHdr->queryFlags = 1U; // bit 0 = capture VA space records (0 returns STATUS_INVALID_PARAMETER)
    retLen = 0U;
    const auto rOk = InvokeNtPssCaptureVaSpaceBulk(
        PseudoHandles::CurrentProcess(),
        nullptr,
        validHdr,
        bulkBuf.size(),
        &retLen);
    ASSERT_TRUE(rOk.has_value());
    EXPECT_TRUE(
        IsSuccess(*rOk)
        || *rOk == NtStatusCode::BufferOverflow
        || *rOk == NtStatusCode::BufferTooSmall
        || *rOk == NtStatusCode::InfoLengthMismatch)
        << "Unexpected NtPssCaptureVaSpaceBulk status: 0x" << std::hex << static_cast<std::uint32_t>(*rOk);
    if (IsSuccess(*rOk))
    {
        EXPECT_GT(validHdr->numberOfEntries, 0U);
    }
}

TEST(Light_SyscallAbiProofs, Build26340IcfFoldedKernelStubs)
{
    const OsBuildInfo build = QueryLiveOsBuildInfo();
    if (build.buildNumber != Builds::Win11_26340_10032::BuildIdentity::BuildNumber)
    {
        GTEST_SKIP() << "ICF-folded kernel stub checks target Build 26340.";
    }

    EXPECT_EQ(InvokeNtWaitLowEventPair(nullptr).value(), NtStatusCode::NotImplemented);
    EXPECT_EQ(InvokeNtCreateEventPair(nullptr, 0U, nullptr).value(), NtStatusCode::NotImplemented);
    EXPECT_EQ(InvokeNtVdmControl(0U, nullptr).value(), NtStatusCode::NotImplemented);
    EXPECT_EQ(InvokeNtDirectGraphicsCall(0U, nullptr, 0U, nullptr, nullptr).value(), NtStatusCode::NotImplemented);
    EXPECT_EQ(InvokeNtFilterTokenEx(nullptr, 0U, nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr).value(), NtStatusCode::NotImplemented);
    EXPECT_EQ(InvokeNtSetLdtEntries(0U, 0U, 0U, 0U, 0U, 0U).value(), NtStatusCode::NotImplemented);
    EXPECT_EQ(InvokeNtCreateJobSet(0U, nullptr, 0U).value(), NtStatusCode::NotSupported);
    EXPECT_EQ(InvokeNtUmsThreadYield(nullptr).value(), NtStatusCode::NotSupported);
    EXPECT_EQ(InvokeNtReadRequestData(nullptr, nullptr, 0U, nullptr, 0U, nullptr).value(), NtStatusCode::NotSupported);
    EXPECT_EQ(InvokeNtWriteRequestData(nullptr, nullptr, 0U, nullptr, 0U, nullptr).value(), NtStatusCode::NotSupported);
    EXPECT_EQ(InvokeNtFlushInstructionCache(PseudoHandles::CurrentProcess(), nullptr, 0U).value(), NtStatusCode::Success);
    EXPECT_EQ(InvokeNtFlushWriteBuffer().value(), NtStatusCode::Success);
    EXPECT_EQ(InvokeNtCompleteConnectPort(nullptr).value(), NtStatusCode::Success);
    EXPECT_EQ(InvokeNtFlushProcessWriteBuffers().value(), NtStatusCode::Success);
    EXPECT_EQ(InvokeNtQueryPortInformationProcess().value(), 1U);
}

// ===========================================================================
// 2. Scope A: Subsystem Round-Trips & Exact ReturnLength == sizeof(Struct)
// ===========================================================================

TEST(Light_NtSyscallTests, SystemInfoQueriesMatchStructSizes)
{
    std::uint32_t retLen = 0U;

    SystemBasicInformation basic{};
    ASSERT_EQ(InvokeNtQuerySystemInformation(
        SystemInformationClass::BasicInformation, &basic, sizeof(basic), &retLen).value(), NtStatusCode::Success);
    EXPECT_EQ(retLen, sizeof(SystemBasicInformation));
    EXPECT_EQ(basic.pageSize, 4096U);
    EXPECT_GE(basic.numberOfProcessors, 1);

    SystemProcessorInformation proc{};
    retLen = 0U;
    ASSERT_EQ(InvokeNtQuerySystemInformation(
        SystemInformationClass::ProcessorInformation, &proc, sizeof(proc), &retLen).value(), NtStatusCode::Success);
    EXPECT_EQ(retLen, sizeof(SystemProcessorInformation));
    EXPECT_EQ(proc.processorArchitecture, PROCESSOR_ARCHITECTURE_AMD64);

    SystemTimeOfDayInformation tod{};
    retLen = 0U;
    ASSERT_EQ(InvokeNtQuerySystemInformation(
        SystemInformationClass::TimeOfDayInformation, &tod, sizeof(tod), &retLen).value(), NtStatusCode::Success);
    EXPECT_EQ(retLen, sizeof(SystemTimeOfDayInformation));
    EXPECT_GT(tod.currentTime.QuadPart, tod.bootTime.QuadPart);

    // Atom round-trip (non-interactive SSH window stations may deny WINSTA_ACCESSGLOBALATOMS)
    RtlAtom atom = 0U;
    wchar_t atomName[] = L"WinApiNativeTestAtom_26340";
    const std::uint32_t atomBytes = static_cast<std::uint32_t>(std::wcslen(atomName) * sizeof(wchar_t));
    const NtStatus addAtomStatus = InvokeNtAddAtom(atomName, atomBytes, &atom).value();
    EXPECT_TRUE(addAtomStatus == NtStatusCode::Success || addAtomStatus == NtStatusCode::AccessDenied)
        << "Unexpected NtAddAtom status: 0x" << std::hex << static_cast<std::uint32_t>(addAtomStatus);
    if (addAtomStatus == NtStatusCode::Success)
    {
        EXPECT_NE(atom, 0U);
        RtlAtom foundAtom = 0U;
        EXPECT_EQ(InvokeNtFindAtom(atomName, atomBytes, &foundAtom).value(), NtStatusCode::Success);
        EXPECT_EQ(foundAtom, atom);
        EXPECT_EQ(InvokeNtDeleteAtom(atom).value(), NtStatusCode::Success);
    }

    LocaleId locale = 0U;
    EXPECT_EQ(InvokeNtQueryDefaultLocale(0U, &locale).value(), NtStatusCode::Success);
    EXPECT_NE(locale, 0U);

    LangId uiLang = 0U;
    EXPECT_EQ(InvokeNtQueryDefaultUILanguage(&uiLang).value(), NtStatusCode::Success);
    EXPECT_NE(uiLang, 0U);
}

TEST(Light_NtSyscallTests, MemoryAndSectionRoundTrip)
{
    void* base = nullptr;
    SizeT regionSize = 65536U;
    ASSERT_EQ(InvokeNtAllocateVirtualMemory(
        PseudoHandles::CurrentProcess(),
        &base,
        0U,
        &regionSize,
        MEM_RESERVE | MEM_COMMIT,
        PAGE_READWRITE).value(), NtStatusCode::Success);
    ASSERT_NE(base, nullptr);
    EXPECT_GE(regionSize, 65536U);

    MemoryBasicInformation mbi{};
    SizeT retLen = 0U;
    ASSERT_EQ(InvokeNtQueryVirtualMemory(
        PseudoHandles::CurrentProcess(),
        base,
        MemoryInformationClass::MemoryBasicInformation,
        &mbi,
        sizeof(mbi),
        &retLen).value(), NtStatusCode::Success);
    EXPECT_EQ(retLen, sizeof(MemoryBasicInformation));
    EXPECT_EQ(mbi.baseAddress, base);
    EXPECT_EQ(mbi.protect, static_cast<std::uint32_t>(PAGE_READWRITE));

    std::uint64_t pattern = 0x0123456789ABCDEFULL;
    SizeT written = 0U;
    ASSERT_EQ(InvokeNtWriteVirtualMemory(
        PseudoHandles::CurrentProcess(), base, &pattern, sizeof(pattern), &written).value(), NtStatusCode::Success);
    EXPECT_EQ(written, sizeof(pattern));

    std::uint64_t readBack = 0U;
    SizeT readBytes = 0U;
    ASSERT_EQ(InvokeNtReadVirtualMemoryEx(
        PseudoHandles::CurrentProcess(), base, &readBack, sizeof(readBack), &readBytes, 0U).value(), NtStatusCode::Success);
    EXPECT_EQ(readBack, pattern);

    std::uint32_t oldProt = 0U;
    SizeT protSize = 4096U;
    void* protBase = base;
    ASSERT_EQ(InvokeNtProtectVirtualMemory(
        PseudoHandles::CurrentProcess(), &protBase, &protSize, PAGE_READONLY, &oldProt).value(), NtStatusCode::Success);
    EXPECT_EQ(oldProt, static_cast<std::uint32_t>(PAGE_READWRITE));

    SizeT freeSize = 0U;
    EXPECT_EQ(InvokeNtFreeVirtualMemory(
        PseudoHandles::CurrentProcess(), &base, &freeSize, MEM_RELEASE).value(), NtStatusCode::Success);

    // Pagefile-backed section round-trip (RAII UniqueNtHandle)
    UniqueNtHandle section;
    LARGE_INTEGER maxSize{};
    maxSize.QuadPart = 4096;
    ASSERT_EQ(InvokeNtCreateSection(
        section.Put(), SECTION_ALL_ACCESS, nullptr, &maxSize, PAGE_READWRITE, SEC_COMMIT, nullptr).value(), NtStatusCode::Success);
    ASSERT_TRUE(section.IsValid());

    SectionBasicInformation sbi{};
    SizeT sbiLen = 0U;
    ASSERT_EQ(InvokeNtQuerySection(
        section.Get(), SectionInformationClass::SectionBasicInformation, &sbi, sizeof(sbi), &sbiLen).value(), NtStatusCode::Success);
    EXPECT_EQ(sbiLen, sizeof(SectionBasicInformation));
    EXPECT_EQ(sbi.maximumSize.QuadPart, 4096);

    void* viewBase = nullptr;
    SizeT viewSize = 0U;
    ASSERT_EQ(InvokeNtMapViewOfSection(
        section.Get(), PseudoHandles::CurrentProcess(), &viewBase, 0U, 0U, nullptr, &viewSize,
        SectionInherit::ViewUnmap, 0U, PAGE_READWRITE).value(), NtStatusCode::Success);
    ASSERT_NE(viewBase, nullptr);
    EXPECT_EQ(InvokeNtUnmapViewOfSection(PseudoHandles::CurrentProcess(), viewBase).value(), NtStatusCode::Success);
}

TEST(Light_NtSyscallTests, ProcessThreadSyncObjectAndIoRoundTrips)
{
    // Process & Thread queries
    std::uint32_t retLen = 0U;
    ProcessBasicInformation pbi{};
    ASSERT_EQ(InvokeNtQueryInformationProcess(
        PseudoHandles::CurrentProcess(), ProcessInfoClass::ProcessBasicInformation, &pbi, sizeof(pbi), &retLen).value(), NtStatusCode::Success);
    EXPECT_EQ(retLen, sizeof(ProcessBasicInformation));
    EXPECT_EQ(pbi.uniqueProcessId, static_cast<ULongPtr>(::GetCurrentProcessId()));
    EXPECT_EQ(pbi.pebBaseAddress, static_cast<void*>(CurrentPeb()));

    ProcessExtendedBasicInformation pebi{};
    retLen = 0U;
    ASSERT_EQ(InvokeNtQueryInformationProcess(
        PseudoHandles::CurrentProcess(), ProcessInfoClass::ProcessBasicInformation, &pebi, sizeof(pebi), &retLen).value(), NtStatusCode::Success);
    EXPECT_EQ(retLen, sizeof(ProcessExtendedBasicInformation));

    ThreadBasicInformation tbi{};
    retLen = 0U;
    ASSERT_EQ(InvokeNtQueryInformationThread(
        PseudoHandles::CurrentThread(), ThreadInfoClass::ThreadBasicInformation, &tbi, sizeof(tbi), &retLen).value(), NtStatusCode::Success);
    EXPECT_EQ(retLen, sizeof(ThreadBasicInformation));
    EXPECT_EQ(tbi.tebBaseAddress, static_cast<void*>(CurrentTeb()));

    PROCESSOR_NUMBER procNum{};
    EXPECT_GE(InvokeNtGetCurrentProcessorNumberEx(&procNum).value(), 0U);

    // Event + ObjectBasicInformation + DuplicateObject + CompareObjects
    UniqueNtHandle ev;
    ASSERT_EQ(InvokeNtCreateEvent(ev.Put(), EVENT_ALL_ACCESS, nullptr, EventType::NotificationEvent, 0U).value(), NtStatusCode::Success);
    std::int32_t prevState = -1;
    ASSERT_EQ(InvokeNtSetEvent(ev.Get(), &prevState).value(), NtStatusCode::Success);
    EXPECT_EQ(prevState, 0);

    EventBasicInformation ebi{};
    ASSERT_EQ(InvokeNtQueryEvent(ev.Get(), EventInformationClass::EventBasicInformation, &ebi, sizeof(ebi), &retLen).value(), NtStatusCode::Success);
    EXPECT_EQ(retLen, sizeof(EventBasicInformation));
    EXPECT_EQ(ebi.eventState, 1);

    ObjectBasicInformation obi{};
    ASSERT_EQ(InvokeNtQueryObject(ev.Get(), ObjectInformationClass::ObjectBasicInformation, &obi, sizeof(obi), &retLen).value(), NtStatusCode::Success);
    EXPECT_EQ(retLen, sizeof(ObjectBasicInformation));

    UniqueNtHandle evDup;
    ASSERT_EQ(InvokeNtDuplicateObject(
        PseudoHandles::CurrentProcess(), ev.Get(), PseudoHandles::CurrentProcess(), evDup.Put(),
        0U, 0U, DUPLICATE_SAME_ACCESS).value(), NtStatusCode::Success);
    EXPECT_EQ(InvokeNtCompareObjects(ev.Get(), evDup.Get()).value(), NtStatusCode::Success);

    LARGE_INTEGER zeroTimeout{};
    EXPECT_EQ(InvokeNtWaitForSingleObject(ev.Get(), 0U, &zeroTimeout).value(), NtStatusCode::Success);
    EXPECT_EQ(InvokeNtResetEvent(ev.Get(), &prevState).value(), NtStatusCode::Success);
    EXPECT_EQ(prevState, 1);

    // Mutant, Semaphore, Timer, IoCompletion, WaitCompletionPacket, Job, ALPC
    UniqueNtHandle mutant;
    ASSERT_EQ(InvokeNtCreateMutant(mutant.Put(), MUTANT_ALL_ACCESS, nullptr, 1U).value(), NtStatusCode::Success);
    MutantBasicInformation mutInfo{};
    ASSERT_EQ(InvokeNtQueryMutant(mutant.Get(), MutantInformationClass::MutantBasicInformation, &mutInfo, sizeof(mutInfo), &retLen).value(), NtStatusCode::Success);
    EXPECT_EQ(retLen, sizeof(MutantBasicInformation));
    EXPECT_EQ(mutInfo.ownedByCaller, 1U);
    EXPECT_EQ(InvokeNtReleaseMutant(mutant.Get(), &prevState).value(), NtStatusCode::Success);

    UniqueNtHandle sem;
    ASSERT_EQ(InvokeNtCreateSemaphore(sem.Put(), SEMAPHORE_ALL_ACCESS, nullptr, 1, 4).value(), NtStatusCode::Success);
    SemaphoreBasicInformation semInfo{};
    ASSERT_EQ(InvokeNtQuerySemaphore(sem.Get(), SemaphoreInformationClass::SemaphoreBasicInformation, &semInfo, sizeof(semInfo), &retLen).value(), NtStatusCode::Success);
    EXPECT_EQ(semInfo.currentCount, 1);
    EXPECT_EQ(semInfo.maximumCount, 4);

    UniqueNtHandle timer;
    ASSERT_EQ(InvokeNtCreateTimer(timer.Put(), TIMER_ALL_ACCESS, nullptr, TimerType::NotificationTimer).value(), NtStatusCode::Success);
    TimerBasicInformation timerInfo{};
    ASSERT_EQ(InvokeNtQueryTimer(timer.Get(), TimerInformationClass::TimerBasicInformation, &timerInfo, sizeof(timerInfo), &retLen).value(), NtStatusCode::Success);
    EXPECT_EQ(retLen, sizeof(TimerBasicInformation));

    UniqueNtHandle iocp;
    ASSERT_EQ(InvokeNtCreateIoCompletion(iocp.Put(), IO_COMPLETION_ALL_ACCESS, nullptr, 1U).value(), NtStatusCode::Success);
    ASSERT_EQ(InvokeNtSetIoCompletion(iocp.Get(), std::bit_cast<void*>(static_cast<std::uintptr_t>(0x11ULL)), nullptr, 0, 42U).value(), NtStatusCode::Success);
    IoCompletionBasicInformation iocpInfo{};
    ASSERT_EQ(InvokeNtQueryIoCompletion(iocp.Get(), IoCompletionInformationClass::IoCompletionBasicInformation, &iocpInfo, sizeof(iocpInfo), &retLen).value(), NtStatusCode::Success);
    EXPECT_EQ(iocpInfo.depth, 1);
    void* keyCtx = nullptr;
    void* apcCtx = nullptr;
    IoStatusBlock iosb{};
    ASSERT_EQ(InvokeNtRemoveIoCompletion(iocp.Get(), &keyCtx, &apcCtx, &iosb, &zeroTimeout).value(), NtStatusCode::Success);
    EXPECT_EQ(iosb.information, 42U);

    UniqueNtHandle wcp;
    ASSERT_EQ(InvokeNtCreateWaitCompletionPacket(wcp.Put(), GENERIC_ALL, nullptr).value(), NtStatusCode::Success);

    UniqueNtHandle job;
    ASSERT_EQ(InvokeNtCreateJobObject(job.Put(), JOB_OBJECT_ALL_ACCESS, nullptr).value(), NtStatusCode::Success);
    EXPECT_EQ(InvokeNtIsProcessInJob(PseudoHandles::CurrentProcess(), job.Get()).value(), static_cast<NtStatus>(0x00000123L)); // STATUS_PROCESS_NOT_IN_JOB

    // Anonymous ALPC port creation
    UniqueNtHandle alpcPort;
    AlpcPortAttributes portAttrs{};
    portAttrs.maxMessageLength = 256U;
    ASSERT_EQ(InvokeNtAlpcCreatePort(alpcPort.Put(), nullptr, &portAttrs).value(), NtStatusCode::Success);
    EXPECT_TRUE(alpcPort.IsValid());

    // Registry read-only query against HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion
    wchar_t regPath[] = L"\\Registry\\Machine\\SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";
    UnicodeString regUs = MakeUnicodeString(regPath, std::wcslen(regPath));
    ObjectAttributes regOa = MakeObjectAttributes(&regUs, ObjectAttributeFlags::CaseInsensitive);
    UniqueNtHandle regKey;
    ASSERT_EQ(InvokeNtOpenKey(regKey.Put(), KEY_READ, &regOa).value(), NtStatusCode::Success);
    wchar_t valName[] = L"CurrentBuildNumber";
    UnicodeString valUs = MakeUnicodeString(valName, std::wcslen(valName));
    std::array<std::byte, 128U> kvBuf{};
    ASSERT_EQ(InvokeNtQueryValueKey(
        regKey.Get(), &valUs, KeyValueInformationClass::KeyValuePartialInformation,
        kvBuf.data(), static_cast<std::uint32_t>(kvBuf.size()), &retLen).value(), NtStatusCode::Success);

    // Token query + LUID
    UniqueNtHandle token;
    ASSERT_EQ(InvokeNtOpenProcessToken(PseudoHandles::CurrentProcess(), TOKEN_QUERY, token.Put()).value(), NtStatusCode::Success);
    std::uint32_t sessionId = 0xFFFFFFFFU;
    ASSERT_EQ(InvokeNtQueryInformationToken(token.Get(), TokenInformationClass::TokenSessionId, &sessionId, sizeof(sessionId), &retLen).value(), NtStatusCode::Success);
    EXPECT_EQ(retLen, sizeof(std::uint32_t));
    LUID luid{};
    ASSERT_EQ(InvokeNtAllocateLocallyUniqueId(&luid).value(), NtStatusCode::Success);
    EXPECT_TRUE(luid.LowPart != 0U || luid.HighPart != 0);

    // Time, PerfCounter, UUIDs, Zw alias check
    LARGE_INTEGER sysTime{};
    LARGE_INTEGER zwTime{};
    ASSERT_EQ(InvokeNtQuerySystemTime(&sysTime).value(), NtStatusCode::Success);
    ASSERT_EQ(InvokeZwQuerySystemTime(&zwTime).value(), NtStatusCode::Success);
    EXPECT_GT(sysTime.QuadPart, 0);
    EXPECT_GE(zwTime.QuadPart, sysTime.QuadPart);

    LARGE_INTEGER perfCount{};
    LARGE_INTEGER perfFreq{};
    ASSERT_EQ(InvokeNtQueryPerformanceCounter(&perfCount, &perfFreq).value(), NtStatusCode::Success);
    EXPECT_GT(perfFreq.QuadPart, 0);

    ULARGE_INTEGER uuidTime{};
    std::uint32_t uuidRange = 0U;
    std::uint32_t uuidSeq = 0U;
    std::array<std::uint8_t, 6U> uuidSeed{};
    const NtStatus uuidStatus = InvokeNtAllocateUuids(&uuidTime, &uuidRange, &uuidSeq, uuidSeed.data()).value();
    constexpr NtStatus kRpcNtUuidLocalOnly = static_cast<NtStatus>(0x40020056);
    EXPECT_TRUE(uuidStatus == NtStatusCode::Success || uuidStatus == kRpcNtUuidLocalOnly);
    EXPECT_GT(uuidRange, 0U);

    // Temp file round-trip (FILE_DELETE_ON_CLOSE ensures zero leftover file!)
    wchar_t tempDir[MAX_PATH]{};
    const DWORD tempLen = ::GetTempPathW(MAX_PATH, tempDir);
    ASSERT_GT(tempLen, 0UL);
    std::wstring ntFilePath = L"\\??\\" + std::wstring{ tempDir } + L"winapi_native_26340_test.tmp";
    UnicodeString fileUs = MakeUnicodeString(ntFilePath.data(), ntFilePath.size());
    ObjectAttributes fileOa = MakeObjectAttributes(&fileUs, ObjectAttributeFlags::CaseInsensitive);
    UniqueNtHandle fileHandle;
    IoStatusBlock fileIosb{};
    constexpr std::uint32_t kFileOverwriteIf = 5U;
    constexpr std::uint32_t kFileSynchronousIoNonAlert = 0x00000020U;
    constexpr std::uint32_t kFileDeleteOnClose = 0x00001000U;
    ASSERT_EQ(InvokeNtCreateFile(
        fileHandle.Put(),
        FILE_GENERIC_READ | FILE_GENERIC_WRITE | DELETE | SYNCHRONIZE,
        &fileOa,
        &fileIosb,
        nullptr,
        FILE_ATTRIBUTE_TEMPORARY,
        0U,
        kFileOverwriteIf,
        kFileSynchronousIoNonAlert | kFileDeleteOnClose,
        nullptr,
        0U).value(), NtStatusCode::Success);

    char payload[] = "CBNT-C++23-26340";
    ASSERT_EQ(InvokeNtWriteFile(
        fileHandle.Get(), nullptr, nullptr, nullptr, &fileIosb,
        payload, static_cast<std::uint32_t>(sizeof(payload)), nullptr, nullptr).value(), NtStatusCode::Success);
    EXPECT_EQ(fileIosb.information, sizeof(payload));

    FileStandardInformation fsi{};
    ASSERT_EQ(InvokeNtQueryInformationFile(
        fileHandle.Get(), &fileIosb, &fsi, sizeof(fsi), FileInformationClass::FileStandardInformation).value(), NtStatusCode::Success);
    EXPECT_EQ(fsi.endOfFile.QuadPart, static_cast<LONGLONG>(sizeof(payload)));

    // Invalid-handle negative contracts across core subsystems
    EXPECT_EQ(InvokeNtQueryObject(InvalidHandle(), ObjectInformationClass::ObjectBasicInformation, &obi, sizeof(obi), &retLen).value(), NtStatusCode::InvalidHandle);
    EXPECT_EQ(InvokeNtQueryEvent(InvalidHandle(), EventInformationClass::EventBasicInformation, &ebi, sizeof(ebi), &retLen).value(), NtStatusCode::InvalidHandle);
    EXPECT_EQ(InvokeNtQueryMutant(InvalidHandle(), MutantInformationClass::MutantBasicInformation, &mutInfo, sizeof(mutInfo), &retLen).value(), NtStatusCode::InvalidHandle);
    EXPECT_EQ(InvokeNtQuerySemaphore(InvalidHandle(), SemaphoreInformationClass::SemaphoreBasicInformation, &semInfo, sizeof(semInfo), &retLen).value(), NtStatusCode::InvalidHandle);
    EXPECT_EQ(InvokeNtQueryTimer(InvalidHandle(), TimerInformationClass::TimerBasicInformation, &timerInfo, sizeof(timerInfo), &retLen).value(), NtStatusCode::InvalidHandle);
    EXPECT_EQ(InvokeNtQueryIoCompletion(InvalidHandle(), IoCompletionInformationClass::IoCompletionBasicInformation, &iocpInfo, sizeof(iocpInfo), &retLen).value(), NtStatusCode::InvalidHandle);
    EXPECT_EQ(InvokeNtQueryInformationProcess(InvalidHandle(), ProcessInfoClass::ProcessBasicInformation, &pbi, sizeof(pbi), &retLen).value(), NtStatusCode::InvalidHandle);
    EXPECT_EQ(InvokeNtQueryInformationThread(InvalidHandle(), ThreadInfoClass::ThreadBasicInformation, &tbi, sizeof(tbi), &retLen).value(), NtStatusCode::InvalidHandle);
    EXPECT_EQ(InvokeNtQueryInformationToken(InvalidHandle(), TokenInformationClass::TokenSessionId, &sessionId, sizeof(sessionId), &retLen).value(), NtStatusCode::InvalidHandle);
    EXPECT_EQ(InvokeNtQueryKey(InvalidHandle(), KeyInformationClass::KeyBasicInformation, kvBuf.data(), static_cast<std::uint32_t>(kvBuf.size()), &retLen).value(), NtStatusCode::InvalidHandle);
}

// ===========================================================================
// 3. Scope C: ntdll Non-Syscall Exports (Rtl*, Ldr*, Tp*, Compression, CRC32)
// ===========================================================================

void CBNT_NTAPI SampleTpWorkCallback(void*, void* context, void*)
{
    auto* counter = static_cast<std::atomic<std::uint32_t>*>(context);
    counter->fetch_add(1U, std::memory_order_release);
}

TEST(Light_NtDllExportTests, RtlLdrAndThreadPoolRoundTrips)
{
    UnicodeString us{};
    ASSERT_TRUE(InvokeRtlInitUnicodeString(&us, L"Hello26340").has_value());
    EXPECT_EQ(AsWStringView(us), L"Hello26340");

    std::uint32_t hash = 0U;
    ASSERT_EQ(InvokeRtlHashUnicodeString(&us, 1U, 0U, &hash).value(), NtStatusCode::Success);
    EXPECT_NE(hash, 0U);

    UnicodeString numUs{};
    ASSERT_TRUE(InvokeRtlInitUnicodeString(&numUs, L"26340").has_value());
    std::uint32_t parsed = 0U;
    ASSERT_EQ(InvokeRtlUnicodeStringToInteger(&numUs, 10U, &parsed).value(), NtStatusCode::Success);
    EXPECT_EQ(parsed, 26340U);

    // Bitmap
    std::array<std::uint32_t, 4U> bmpWords{};
    RtlBitmap bmp{};
    ASSERT_TRUE(InvokeRtlInitializeBitMap(&bmp, bmpWords.data(), 128U).has_value());
    ASSERT_TRUE(InvokeRtlSetBits(&bmp, 10U, 5U).has_value());
    EXPECT_EQ(InvokeRtlNumberOfSetBits(&bmp).value(), 5U);

    // CRC32 (IEEE 802.3 standard vector "123456789" == 0xCBF43926)
    char crcVec[] = "123456789";
    EXPECT_EQ(InvokeRtlComputeCrc32(0U, crcVec, 9U).value(), 0xCBF43926U);

    // RtlGetVersion matches QueryLiveOsBuildInfo
    RtlOsVersionInfoExW ver{};
    ASSERT_EQ(InvokeRtlGetVersion(&ver).value(), NtStatusCode::Success);
    EXPECT_EQ(ver.buildNumber, QueryLiveOsBuildInfo().buildNumber);

    // RtlNtStatusToDosError
    EXPECT_EQ(InvokeRtlNtStatusToDosError(NtStatusCode::AccessDenied).value(), static_cast<std::uint32_t>(ERROR_ACCESS_DENIED));

    // Critical section & SRWLock
    RtlCriticalSection cs{};
    ASSERT_EQ(InvokeRtlInitializeCriticalSection(&cs).value(), NtStatusCode::Success);
    ASSERT_EQ(InvokeRtlEnterCriticalSection(&cs).value(), NtStatusCode::Success);
    ASSERT_EQ(InvokeRtlLeaveCriticalSection(&cs).value(), NtStatusCode::Success);
    ASSERT_EQ(InvokeRtlDeleteCriticalSection(&cs).value(), NtStatusCode::Success);

    RtlSrwLock srw{};
    ASSERT_TRUE(InvokeRtlInitializeSRWLock(&srw).has_value());
    ASSERT_TRUE(InvokeRtlAcquireSRWLockExclusive(&srw).has_value());
    ASSERT_TRUE(InvokeRtlReleaseSRWLockExclusive(&srw).has_value());

    // Private heap lifecycle
    void* heap = InvokeRtlCreateHeap(HEAP_GROWABLE, nullptr, 0U, 0U, nullptr, nullptr).value();
    ASSERT_NE(heap, nullptr);
    void* blk = InvokeRtlAllocateHeap(heap, HEAP_ZERO_MEMORY, 256U).value();
    ASSERT_NE(blk, nullptr);
    EXPECT_EQ(InvokeRtlSizeHeap(heap, 0U, blk).value(), 256U);
    EXPECT_NE(InvokeRtlFreeHeap(heap, 0U, blk).value(), 0U);
    EXPECT_EQ(InvokeRtlDestroyHeap(heap).value(), nullptr);

    // LZNT1 compression round-trip
    std::uint32_t compressWs = 0U;
    std::uint32_t fragmentWs = 0U;
    ASSERT_EQ(InvokeRtlGetCompressionWorkSpaceSize(COMPRESSION_FORMAT_LZNT1, &compressWs, &fragmentWs).value(), NtStatusCode::Success);
    std::vector<std::uint8_t> workSpace(compressWs);
    std::string rawText(512U, 'A');
    std::vector<std::uint8_t> compressed(1024U);
    std::uint32_t finalComp = 0U;
    ASSERT_EQ(InvokeRtlCompressBuffer(
        COMPRESSION_FORMAT_LZNT1,
        std::bit_cast<std::uint8_t*>(rawText.data()),
        static_cast<std::uint32_t>(rawText.size()),
        compressed.data(),
        static_cast<std::uint32_t>(compressed.size()),
        4096U,
        &finalComp,
        workSpace.data()).value(), NtStatusCode::Success);
    EXPECT_LT(finalComp, rawText.size());

    std::vector<std::uint8_t> decompressed(rawText.size());
    std::uint32_t finalDecomp = 0U;
    ASSERT_EQ(InvokeRtlDecompressBuffer(
        COMPRESSION_FORMAT_LZNT1,
        decompressed.data(),
        static_cast<std::uint32_t>(decompressed.size()),
        compressed.data(),
        finalComp,
        &finalDecomp).value(), NtStatusCode::Success);
    EXPECT_EQ(finalDecomp, rawText.size());
    EXPECT_EQ(std::memcmp(decompressed.data(), rawText.data(), rawText.size()), 0);

    // LdrGetDllHandle for ntdll.dll
    UnicodeString ntdllName{};
    ASSERT_TRUE(InvokeRtlInitUnicodeString(&ntdllName, L"ntdll.dll").has_value());
    void* dllBase = nullptr;
    ASSERT_EQ(InvokeLdrGetDllHandle(nullptr, nullptr, &ntdllName, &dllBase).value(), NtStatusCode::Success);
    EXPECT_EQ(dllBase, static_cast<void*>(::GetModuleHandleW(L"ntdll.dll")));

    // ThreadPool (TpAllocWork / TpPostWork / TpWaitForWorkCallbacks — deterministic wait, zero sleep()!)
    std::atomic<std::uint32_t> counter{ 0U };
    void* tpWork = nullptr;
    ASSERT_EQ(InvokeTpAllocWork(&tpWork, reinterpret_cast<void*>(&SampleTpWorkCallback), &counter, nullptr).value(), NtStatusCode::Success);
    ASSERT_NE(tpWork, nullptr);
    ASSERT_TRUE(InvokeTpPostWork(tpWork).has_value());
    ASSERT_TRUE(InvokeTpWaitForWork(tpWork, 0U).has_value());
    ASSERT_TRUE(InvokeTpReleaseWork(tpWork).has_value());
    EXPECT_EQ(counter.load(std::memory_order_acquire), 1U);
}

// ===========================================================================
// 4. Scope B: Safe Win32k USER / GDI / DXGK Syscalls (RAII handles)
// ===========================================================================

TEST(Light_Win32uSyscallTests, SafeUserAndGdiRoundTrips)
{
    // Direct NtUser*/NtGdi* syscalls require user32.dll/gdi32.dll to initialize PEB->KernelCallbackTable.
    const auto user32Guard = CbNt::ScopedModule::Load(L"user32.dll");
    const auto gdi32Guard = CbNt::ScopedModule::Load(L"gdi32.dll");
    ASSERT_TRUE(user32Guard.has_value());
    ASSERT_TRUE(gdi32Guard.has_value());

    const auto threadState = InvokeNtUserGetThreadState(Win32u::ThreadStateRoutine::IsWinlogon);
    ASSERT_TRUE(threadState.has_value());
    // Note: routine selector 0x0E semantics vary across Windows 11 builds/sessions; verify non-crashing resolution.
    static_cast<void>(*threadState);

    // Screen DC with RAII release
    UniqueUserDc screenDc{ InvokeNtUserGetDC(nullptr).value() };
    EXPECT_TRUE(static_cast<bool>(screenDc));

    // Compatible memory DC + device caps with RAII deletion
    UniqueGdiObject memDc{ InvokeNtGdiCreateCompatibleDC(nullptr).value() };
    ASSERT_TRUE(static_cast<bool>(memDc));
    const auto dpiX = InvokeNtGdiGetDeviceCaps(memDc.As<HDC>(), Win32u::GdiDeviceCapIndex::LogPixelsX);
    ASSERT_TRUE(dpiX.has_value());
    EXPECT_GT(*dpiX, 0);

    // Direct NtGdiCreateRectRgn creates a kernel HRGN (RAII-deleted via NtGdiDeleteObjectApp).
    UniqueGdiObject directRgn{ InvokeNtGdiCreateRectRgn(0, 0, 100, 50).value() };
    EXPECT_TRUE(static_cast<bool>(directRgn));

    // CreateRectRgn initializes both the kernel HRGN and the user-mode RGNATTR cache synchronized by RGNOBJAPI.
    using TFnCreateRectRgn = HRGN(WINAPI*)(int, int, int, int);
    const auto fnCreateRectRgn = ResolveExportNoThrow<TFnCreateRectRgn>(L"gdi32.dll", "CreateRectRgn");
    ASSERT_TRUE(fnCreateRectRgn.has_value());
    UniqueGdiObject rgnA{ (*fnCreateRectRgn)(0, 0, 100, 50) };
    UniqueGdiObject rgnB{ (*fnCreateRectRgn)(0, 0, 100, 50) };
    UniqueGdiObject rgnC{ (*fnCreateRectRgn)(0, 0, 200, 50) };
    ASSERT_TRUE(static_cast<bool>(rgnA));
    ASSERT_TRUE(static_cast<bool>(rgnB));
    ASSERT_TRUE(static_cast<bool>(rgnC));
    EXPECT_NE(InvokeNtGdiPtInRegion(rgnA.As<HRGN>(), 50, 25).value(), 0);
    EXPECT_EQ(InvokeNtGdiPtInRegion(rgnA.As<HRGN>(), 150, 25).value(), 0);
    EXPECT_NE(InvokeNtGdiEqualRgn(rgnA.As<HRGN>(), rgnB.As<HRGN>()).value(), 0);
    EXPECT_EQ(InvokeNtGdiEqualRgn(rgnA.As<HRGN>(), rgnC.As<HRGN>()).value(), 0);

    // Solid brush + compatible bitmap
    UniqueGdiObject brush{ InvokeNtGdiCreateSolidBrush(0x00FF0000U, nullptr).value() };
    EXPECT_TRUE(static_cast<bool>(brush));
    UniqueGdiObject bmp{ InvokeNtGdiCreateCompatibleBitmap(memDc.As<HDC>(), 16, 16).value() };
    EXPECT_TRUE(static_cast<bool>(bmp));

    // NtUserSystemParametersInfo read-only query (SPI_GETFONTSMOOTHING)
    WinBool fontSmoothing = 0;
    const auto spi = InvokeNtUserSystemParametersInfo(SPI_GETFONTSMOOTHING, 0U, &fontSmoothing, 0U);
    ASSERT_TRUE(spi.has_value());
    EXPECT_NE(*spi, 0);

    // Verify ICF-folded Build 26340 Win32k stubs
    if (QueryLiveOsBuildInfo().buildNumber == Builds::Win11_26340_10032::BuildIdentity::BuildNumber)
    {
        EXPECT_EQ(InvokeNtGdiDisableUMPDSandboxing().value(), 1);
        EXPECT_EQ(InvokeNtUserClearForeground().value(), 0);
    }

    // Read-only DXGK probe: null parameter must fail safely without crashing
    const auto dxgkRes = InvokeNtGdiDdDDIEnumAdapters2(nullptr);
    ASSERT_TRUE(dxgkRes.has_value());
    EXPECT_TRUE(IsError(*dxgkRes));
}

TEST(Light_NtSyscallTests, NewlyAuditedSysWow64AbiContracts)
{
    CbNt::Native::Tests::SysWow64ImageView wowNt{};
    CbNt::Native::Tests::SysWow64ImageView wow32{};
    wowNt.OpenReadOnly(L"C:\\Windows\\SysWOW64\\ntdll.dll");
    wow32.OpenReadOnly(L"C:\\Windows\\SysWOW64\\win32u.dll");
    ASSERT_TRUE(wowNt.IsOpen()) << "Expected live C:\\Windows\\SysWOW64\\ntdll.dll";
    ASSERT_TRUE(wow32.IsOpen()) << "Expected live C:\\Windows\\SysWOW64\\win32u.dll";

    // RtlSubscribeWnfStateChangeNotification: legacy third-party declarations's 8-param signature is RIGHT (SysWOW64 ret 24h = 36B)
    static_assert(FunctionTraits<TFnRtlSubscribeWnfStateChangeNotification>::ArgCount == 8U);
    EXPECT_TRUE(wowNt.ExportContainsRetImm16("RtlSubscribeWnfStateChangeNotification", 0x24U));

    // RtlGetSystemBootStatus / RtlSetSystemBootStatus: 4 params (SysWOW64 ret 10h = 16B)
    static_assert(FunctionTraits<TFnRtlGetSystemBootStatus>::ArgCount == 4U);
    static_assert(FunctionTraits<TFnRtlSetSystemBootStatus>::ArgCount == 4U);
    EXPECT_TRUE(wowNt.ExportContainsRetImm16("RtlGetSystemBootStatus", 0x10U));
    EXPECT_TRUE(wowNt.ExportContainsRetImm16("RtlSetSystemBootStatus", 0x10U));
    {
        std::array<std::uint8_t, 32U> buf{};
        auto* badRetLen = std::bit_cast<std::uint32_t*>(static_cast<std::uintptr_t>(0xDEADBEEFDEADBEEFULL));
        const auto stBad = InvokeRtlGetSystemBootStatus(1U, buf.data(), static_cast<std::uint32_t>(buf.size()), badRetLen);
        ASSERT_TRUE(stBad.has_value());
        EXPECT_EQ(*stBad, NtStatusCode::AccessViolation);

        std::uint32_t retLen = 0xDEADBEEFU;
        const auto stOk = InvokeRtlGetSystemBootStatus(1U, buf.data(), static_cast<std::uint32_t>(buf.size()), &retLen);
        ASSERT_TRUE(stOk.has_value());
        EXPECT_NE(*stOk, NtStatusCode::AccessViolation);
    }

    // NtInitializeNlsFiles & RtlGetLocaleFileMappingAddress: 3 params (SysWOW64 ret 0Ch = 12B)
    static_assert(FunctionTraits<TFnNtInitializeNlsFiles>::ArgCount == 3U);
    static_assert(FunctionTraits<TFnRtlGetLocaleFileMappingAddress>::ArgCount == 3U);
    EXPECT_EQ(wowNt.TryDecodeStubRetBytes("NtInitializeNlsFiles"), std::optional<std::uint16_t>{ 0x0CU });
    EXPECT_TRUE(wowNt.ExportContainsRetImm16("RtlGetLocaleFileMappingAddress", 0x0CU));
    {
        void* base = nullptr;
        LocaleId lcid = 0U;
        LARGE_INTEGER casingSize{};
        const auto st = InvokeRtlGetLocaleFileMappingAddress(&base, &lcid, &casingSize);
        ASSERT_TRUE(st.has_value());
        EXPECT_EQ(*st, NtStatusCode::Success);
        EXPECT_NE(base, nullptr);
    }

    // NtSetEventEx: 3 params (SysWOW64 ret 0Ch = 12B)
    static_assert(FunctionTraits<TFnNtSetEventEx>::ArgCount == 3U);
    EXPECT_EQ(wowNt.TryDecodeStubRetBytes("NtSetEventEx"), std::optional<std::uint16_t>{ 0x0CU });
    {
        NtHandle rawEvent{};
        ASSERT_EQ(InvokeNtCreateEvent(&rawEvent, EVENT_ALL_ACCESS, nullptr, EventType::NotificationEvent, 0U).value(), NtStatusCode::Success);
        UniqueNtHandle ev{ rawEvent };
        std::int32_t prevState = -1;
        const auto st = InvokeNtSetEventEx(ev.Get(), &prevState, nullptr);
        ASSERT_TRUE(st.has_value());
        EXPECT_EQ(*st, NtStatusCode::Success);
        EXPECT_EQ(prevState, 0);
    }

    // RtlGetCurrentTransaction: 0 params (SysWOW64 ret 0)
    static_assert(FunctionTraits<TFnRtlGetCurrentTransaction>::ArgCount == 0U);
    EXPECT_TRUE(wowNt.ExportContainsRetImm16("RtlGetCurrentTransaction", 0x00U));
    EXPECT_TRUE(InvokeRtlGetCurrentTransaction().has_value());

    // LdrSetImplicitPathOptions: 2 params (SysWOW64 ret 8); mask=0 rejected with STATUS_INVALID_PARAMETER
    static_assert(FunctionTraits<TFnLdrSetImplicitPathOptions>::ArgCount == 2U);
    EXPECT_TRUE(wowNt.ExportContainsRetImm16("LdrSetImplicitPathOptions", 0x08U));
    {
        const auto st = InvokeLdrSetImplicitPathOptions(::GetModuleHandleW(nullptr), 0U);
        ASSERT_TRUE(st.has_value());
        EXPECT_EQ(*st, NtStatusCode::InvalidParameter);
    }

    // Additional SysWOW64 ret imm16 live assertions on newly discovered legacy third-party declarations bugs
    EXPECT_TRUE(wowNt.ExportContainsRetImm16("LdrSetDllManifestProber", 0x0CU));
    EXPECT_TRUE(wowNt.ExportContainsRetImm16("RtlCreateBootStatusDataFile", 0x04U, 512U));
    EXPECT_TRUE(wowNt.ExportContainsRetImm16("RtlCreateProcessParametersWithTemplate", 0x0CU));
    EXPECT_TRUE(wowNt.ExportContainsRetImm16("RtlReportExceptionEx", 0x14U, 1024U));
    EXPECT_TRUE(wowNt.ExportContainsRetImm16("RtlWerpReportException", 0x18U));
    EXPECT_EQ(wow32.TryDecodeStubRetBytes("NtUserSetAdditionalForegroundBoostProcesses"), std::optional<std::uint16_t>{ 0x0CU });
    EXPECT_EQ(wow32.TryDecodeStubRetBytes("NtDCompositionGetChannels"), std::optional<std::uint16_t>{ 0x10U });
    EXPECT_EQ(wow32.TryDecodeStubRetBytes("NtGdiFlush"), std::optional<std::uint16_t>{ 0x00U });
    EXPECT_EQ(wow32.TryDecodeStubRetBytes("NtGdiDdDDIPresent"), std::optional<std::uint16_t>{ 0x04U });
}
} // namespace
