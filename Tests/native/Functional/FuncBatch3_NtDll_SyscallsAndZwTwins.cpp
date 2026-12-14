/// @file FuncBatch3_NtDll_SyscallsAndZwTwins.cpp
/// @brief End-to-end functional Google Tests for ntdll.dll (Part 1 of 2):
///        paired Nt* and Zw* syscalls across Files, Memory/Sections, Sync Objects,
///        Objects/Handles, IOCP, Jobs, Tokens/LUIDs, System/Time/Atoms, Volatile Registry,
///        and child-isolated NtTerminateProcess / ZwTerminateProcess.

#include <gtest/gtest.h>
#include "../YieldStatus.h"
#include "../Common/OutcomeAssertions.h"

#include "../Common/TestFixtures.h"
#include "Native/WindowsNative.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

using namespace CbNt::Testing;

UnicodeString MakeUs(wchar_t* buf, std::size_t chars) noexcept
{
    UnicodeString us{};
    us.length = static_cast<std::uint16_t>(chars * sizeof(wchar_t));
    us.maximumLength = static_cast<std::uint16_t>((chars + 1U) * sizeof(wchar_t));
    us.buffer = buf;
    return us;
}

ObjectAttributes MakeOa(UnicodeString* name, std::uint32_t attrs = 0x00000040UL, NtHandle root = nullptr) noexcept
{
    ObjectAttributes oa{};
    oa.length = static_cast<std::uint32_t>(sizeof(ObjectAttributes));
    oa.rootDirectory = root;
    oa.objectName = name;
    oa.attributes = attrs;
    return oa;
}

int ChildNtTerm55()
{
    const auto rNt = InvokeNtTerminateProcess(std::bit_cast<NtHandle>(static_cast<std::intptr_t>(-1)), static_cast<NtStatus>(55U));
    return (rNt.has_value() && *rNt == 0) ? 99 : 1;
}

int ChildZwTerm56()
{
    const auto rZw = InvokeZwTerminateProcess(std::bit_cast<NtHandle>(static_cast<std::intptr_t>(-1)), static_cast<NtStatus>(56U));
    return (rZw.has_value() && *rZw == 0) ? 99 : 1;
}

const ChildSpecRegistrar kRegNt55("ntdll_term_55", &ChildNtTerm55);
const ChildSpecRegistrar kRegZw56("ntdll_zw_term_56", &ChildZwTerm56);

} // namespace

TEST(Func_NtDll_SyscallsAndZwTwins, FileMemoryAndSectionNtZwRoundTrips)
{
    ScopedTempDir dir(L"cbnt_ntzw_f");
    ASSERT_TRUE(dir.Valid());
    const HANDLE curProc = ::GetCurrentProcess();

    // 1. Nt/Zw File I/O round-trip (Create, Write, Flush, Read, Open, QueryInfo, SetInfo, QueryAttributes, QueryFullAttributes, CancelIo, Delete, Close)
    {
        std::wstring p1 = dir.NtChildPath(L"nt_file.bin");
        UnicodeString us1 = MakeUs(p1.data(), p1.size());
        ObjectAttributes oa1 = MakeOa(&us1);
        IoStatusBlock iosb{};
        NtHandle hf1 = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeNtCreateFile(
            &hf1, FILE_GENERIC_READ | FILE_GENERIC_WRITE | SYNCHRONIZE | DELETE, &oa1, &iosb,
            nullptr, FILE_ATTRIBUTE_NORMAL, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
            5UL, 0x00000060UL, nullptr, 0UL).value()));

        char data1[] = "NtCreateFile_Data_01";
        LARGE_INTEGER off0{};
        iosb = {};
        EXPECT_TRUE(IsNtSuccess(InvokeNtWriteFile(hf1, nullptr, nullptr, nullptr, &iosb, data1, 20UL, &off0, nullptr).value()));
        EXPECT_EQ(iosb.information, 20U);
        EXPECT_TRUE(IsNtSuccess(InvokeNtFlushBuffersFile(hf1, &iosb).value()));

        char data2[] = "ZwWriteFile_Data_02!";
        LARGE_INTEGER off20{};
        off20.QuadPart = 20LL;
        iosb = {};
        EXPECT_TRUE(IsNtSuccess(InvokeZwWriteFile(hf1, nullptr, nullptr, nullptr, &iosb, data2, 20UL, &off20, nullptr).value()));
        EXPECT_EQ(iosb.information, 20U);
        EXPECT_TRUE(IsNtSuccess(InvokeZwFlushBuffersFile(hf1, &iosb).value()));

        char rb[44]{};
        iosb = {};
        EXPECT_TRUE(IsNtSuccess(InvokeNtReadFile(hf1, nullptr, nullptr, nullptr, &iosb, rb, 20UL, &off0, nullptr).value()));
        EXPECT_EQ(std::memcmp(rb, data1, 20U), 0);
        iosb = {};
        EXPECT_TRUE(IsNtSuccess(InvokeZwReadFile(hf1, nullptr, nullptr, nullptr, &iosb, rb + 20, 20UL, &off20, nullptr).value()));
        EXPECT_EQ(std::memcmp(rb + 20, data2, 20U), 0);

        struct NtStdInfo { LARGE_INTEGER alloc; LARGE_INTEGER eof; std::uint32_t links; std::uint8_t delP; std::uint8_t isDir; } fsi{};
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryInformationFile(hf1, &iosb, &fsi, sizeof(fsi), FileInformationClass::FileStandardInformation).value()));
        EXPECT_EQ(fsi.eof.QuadPart, 40LL);
        fsi = {};
        EXPECT_TRUE(IsNtSuccess(InvokeZwQueryInformationFile(hf1, &iosb, &fsi, sizeof(fsi), FileInformationClass::FileStandardInformation).value()));
        EXPECT_EQ(fsi.eof.QuadPart, 40LL);

        FILE_BASIC_INFO fbi{};
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryInformationFile(hf1, &iosb, &fbi, sizeof(fbi), FileInformationClass::FileBasicInformation).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtSetInformationFile(hf1, &iosb, &fbi, sizeof(fbi), FileInformationClass::FileBasicInformation).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwSetInformationFile(hf1, &iosb, &fbi, sizeof(fbi), FileInformationClass::FileBasicInformation).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtCancelIoFile(hf1, &iosb).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwCancelIoFile(hf1, &iosb).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtClose(hf1).value()));

        NtHandle hfOpen = nullptr;
        EXPECT_TRUE(IsNtSuccess(InvokeNtOpenFile(&hfOpen, FILE_GENERIC_READ | SYNCHRONIZE, &oa1, &iosb, FILE_SHARE_READ | FILE_SHARE_WRITE, 0x00000060UL).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwClose(hfOpen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwOpenFile(&hfOpen, FILE_GENERIC_READ | SYNCHRONIZE, &oa1, &iosb, FILE_SHARE_READ | FILE_SHARE_WRITE, 0x00000060UL).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtClose(hfOpen).value()));

        std::array<std::uint8_t, 128U> attrBuf{};
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryAttributesFile(&oa1, attrBuf.data()).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQueryAttributesFile(&oa1, attrBuf.data()).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryFullAttributesFile(&oa1, attrBuf.data()).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQueryFullAttributesFile(&oa1, attrBuf.data()).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtDeleteFile(&oa1).value()));

        std::wstring p2 = dir.NtChildPath(L"zw_file.bin");
        UnicodeString us2 = MakeUs(p2.data(), p2.size());
        ObjectAttributes oa2 = MakeOa(&us2);
        NtHandle hf2 = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeZwCreateFile(
            &hf2, FILE_GENERIC_READ | FILE_GENERIC_WRITE | SYNCHRONIZE | DELETE, &oa2, &iosb,
            nullptr, FILE_ATTRIBUTE_NORMAL, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
            5UL, 0x00000060UL, nullptr, 0UL).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwClose(hf2).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwDeleteFile(&oa2).value()));
    }

    // 2. Nt/Zw VirtualMemory & Section twins
    {
        void* base1 = nullptr;
        SizeT sz1 = 4096U;
        ASSERT_TRUE(IsNtSuccess(InvokeNtAllocateVirtualMemory(curProc, &base1, 0U, &sz1, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE).value()));
        std::memset(base1, 0xA5, 4096U);
        std::uint32_t oldProt = 0U;
        EXPECT_TRUE(IsNtSuccess(InvokeNtProtectVirtualMemory(curProc, &base1, &sz1, PAGE_READONLY, &oldProt).value()));
        EXPECT_EQ(oldProt, static_cast<std::uint32_t>(PAGE_READWRITE));
        EXPECT_TRUE(IsNtSuccess(InvokeZwProtectVirtualMemory(curProc, &base1, &sz1, PAGE_READWRITE, &oldProt).value()));
        MEMORY_BASIC_INFORMATION mbi{};
        SizeT retLen = 0U;
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryVirtualMemory(curProc, base1, MemoryInformationClass::MemoryBasicInformation, &mbi, sizeof(mbi), &retLen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQueryVirtualMemory(curProc, base1, MemoryInformationClass::MemoryBasicInformation, &mbi, sizeof(mbi), &retLen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtFlushInstructionCache(curProc, base1, 64U).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwFlushInstructionCache(curProc, base1, 64U).value()));
        CbNt::Testing::ExpectNtOk(InvokeNtFlushProcessWriteBuffers(), "InvokeNtFlushProcessWriteBuffers");
        sz1 = 0U;
        EXPECT_TRUE(IsNtSuccess(InvokeNtFreeVirtualMemory(curProc, &base1, &sz1, MEM_RELEASE).value()));

        void* base2 = nullptr;
        SizeT sz2 = 4096U;
        ASSERT_TRUE(IsNtSuccess(InvokeZwAllocateVirtualMemory(curProc, &base2, 0U, &sz2, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE).value()));
        sz2 = 0U;
        EXPECT_TRUE(IsNtSuccess(InvokeZwFreeVirtualMemory(curProc, &base2, &sz2, MEM_RELEASE).value()));

        LARGE_INTEGER maxSz{};
        maxSz.QuadPart = 4096LL;
        NtHandle hSec1 = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeNtCreateSection(&hSec1, SECTION_ALL_ACCESS, nullptr, &maxSz, PAGE_READWRITE, SEC_COMMIT, nullptr).value()));
        void* v1 = nullptr;
        SizeT vsz1 = 0U;
        ASSERT_TRUE(IsNtSuccess(InvokeNtMapViewOfSection(hSec1, curProc, &v1, 0U, 0U, nullptr, &vsz1, SectionInherit::ViewUnmap, 0U, PAGE_READWRITE).value()));
        std::memcpy(v1, "NT_SEC", 7U);
        std::array<std::uint8_t, 64U> secInfo{};
        EXPECT_TRUE(IsNtSuccess(InvokeNtQuerySection(hSec1, SectionInformationClass::SectionBasicInformation, secInfo.data(), secInfo.size(), &retLen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQuerySection(hSec1, SectionInformationClass::SectionBasicInformation, secInfo.data(), secInfo.size(), &retLen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtUnmapViewOfSection(curProc, v1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtClose(hSec1).value()));

        NtHandle hSec2 = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeZwCreateSection(&hSec2, SECTION_ALL_ACCESS, nullptr, &maxSz, PAGE_READWRITE, SEC_COMMIT, nullptr).value()));
        void* v2 = nullptr;
        SizeT vsz2 = 0U;
        ASSERT_TRUE(IsNtSuccess(InvokeZwMapViewOfSection(hSec2, curProc, &v2, 0U, 0U, nullptr, &vsz2, SectionInherit::ViewUnmap, 0U, PAGE_READWRITE).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwUnmapViewOfSection(curProc, v2).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwClose(hSec2).value()));
    }
}

TEST(Func_NtDll_SyscallsAndZwTwins, SyncObjectsIocpJobsTokensSystemAtomsAndRegistryNtZwTwins)
{
    const HANDLE curProc = ::GetCurrentProcess();

    // 1. Events, Mutants, Semaphores, Timers, Wait, SignalAndWait, Delay, Yield (Nt + Zw twins)
    {
        NtHandle ev1 = nullptr, ev2 = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeNtCreateEvent(&ev1, EVENT_ALL_ACCESS, nullptr, EventType::NotificationEvent, 0U).value()));
        ASSERT_TRUE(IsNtSuccess(InvokeZwCreateEvent(&ev2, EVENT_ALL_ACCESS, nullptr, EventType::NotificationEvent, 1U).value()));
        std::int32_t prev = 0;
        EXPECT_TRUE(IsNtSuccess(InvokeNtSetEvent(ev1, &prev).value()));
        EXPECT_EQ(prev, 0);
        EXPECT_TRUE(IsNtSuccess(InvokeZwResetEvent(ev1, &prev).value()));
        EXPECT_EQ(prev, 1);
        EXPECT_TRUE(IsNtSuccess(InvokeZwSetEvent(ev1, &prev).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtClearEvent(ev1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwClearEvent(ev1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtPulseEvent(ev1, &prev).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwPulseEvent(ev1, &prev).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtResetEvent(ev1, &prev).value()));
        std::array<std::uint8_t, 16U> evInfo{};
        std::uint32_t rlen = 0U;
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryEvent(ev2, EventInformationClass::EventBasicInformation, evInfo.data(), 8U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQueryEvent(ev2, EventInformationClass::EventBasicInformation, evInfo.data(), 8U, &rlen).value()));

        LARGE_INTEGER zero{};
        EXPECT_EQ(InvokeNtWaitForSingleObject(ev2, 0U, &zero).value(), static_cast<NtStatus>(0U));
        EXPECT_EQ(InvokeZwWaitForSingleObject(ev2, 0U, &zero).value(), static_cast<NtStatus>(0U));
        NtHandle handles[2] = { ev1, ev2 };
        EXPECT_EQ(InvokeNtWaitForMultipleObjects(2U, handles, WaitType::WaitAny, 0U, &zero).value(), static_cast<NtStatus>(1U));
        EXPECT_EQ(InvokeZwWaitForMultipleObjects(2U, handles, WaitType::WaitAny, 0U, &zero).value(), static_cast<NtStatus>(1U));
        EXPECT_EQ(InvokeNtSignalAndWaitForSingleObject(ev1, ev2, 0U, &zero).value(), static_cast<NtStatus>(0U));
        EXPECT_EQ(InvokeZwSignalAndWaitForSingleObject(ev1, ev2, 0U, &zero).value(), static_cast<NtStatus>(0U));

        // DuplicateObject / CompareObjects / QueryObject (Nt + Zw)
        NtHandle dupEv = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeNtDuplicateObject(curProc, ev1, curProc, &dupEv, 0U, 0U, DUPLICATE_SAME_ACCESS).value()));
        EXPECT_EQ(InvokeNtCompareObjects(ev1, dupEv).value(), static_cast<NtStatus>(0U));
        EXPECT_EQ(InvokeZwCompareObjects(ev1, dupEv).value(), static_cast<NtStatus>(0U));
        std::array<std::uint8_t, 128U> objInfo{};
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryObject(ev1, ObjectInformationClass::ObjectBasicInformation, objInfo.data(), 56U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQueryObject(ev1, ObjectInformationClass::ObjectBasicInformation, objInfo.data(), 56U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtClose(dupEv).value()));
        ASSERT_TRUE(IsNtSuccess(InvokeZwDuplicateObject(curProc, ev1, curProc, &dupEv, 0U, 0U, DUPLICATE_SAME_ACCESS).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwClose(dupEv).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtClose(ev1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwClose(ev2).value()));

        // Mutant (Nt + Zw)
        NtHandle m1 = nullptr, m2 = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeNtCreateMutant(&m1, MUTANT_ALL_ACCESS, nullptr, 1U).value()));
        ASSERT_TRUE(IsNtSuccess(InvokeZwCreateMutant(&m2, MUTANT_ALL_ACCESS, nullptr, 1U).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryMutant(m1, MutantInformationClass::MutantBasicInformation, evInfo.data(), 8U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQueryMutant(m2, MutantInformationClass::MutantBasicInformation, evInfo.data(), 8U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtReleaseMutant(m1, &prev).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwReleaseMutant(m2, &prev).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtClose(m1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwClose(m2).value()));

        // Semaphore (Nt + Zw)
        NtHandle s1 = nullptr, s2 = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeNtCreateSemaphore(&s1, SEMAPHORE_ALL_ACCESS, nullptr, 1, 4).value()));
        ASSERT_TRUE(IsNtSuccess(InvokeZwCreateSemaphore(&s2, SEMAPHORE_ALL_ACCESS, nullptr, 1, 4).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtReleaseSemaphore(s1, 1, &prev).value()));
        EXPECT_EQ(prev, 1);
        EXPECT_TRUE(IsNtSuccess(InvokeZwReleaseSemaphore(s2, 1, &prev).value()));
        EXPECT_EQ(prev, 1);
        EXPECT_TRUE(IsNtSuccess(InvokeNtQuerySemaphore(s1, SemaphoreInformationClass::SemaphoreBasicInformation, evInfo.data(), 8U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQuerySemaphore(s2, SemaphoreInformationClass::SemaphoreBasicInformation, evInfo.data(), 8U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtClose(s1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwClose(s2).value()));

        // Timer (Nt + Zw)
        NtHandle t1 = nullptr, t2 = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeNtCreateTimer(&t1, TIMER_ALL_ACCESS, nullptr, TimerType::NotificationTimer).value()));
        ASSERT_TRUE(IsNtSuccess(InvokeZwCreateTimer(&t2, TIMER_ALL_ACCESS, nullptr, TimerType::NotificationTimer).value()));
        LARGE_INTEGER due{};
        due.QuadPart = -10000LL;
        NtBoolean prevTm = 0U;
        EXPECT_TRUE(IsNtSuccess(InvokeNtSetTimer(t1, &due, nullptr, nullptr, 0U, 0, &prevTm).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwSetTimer(t2, &due, nullptr, nullptr, 0U, 0, &prevTm).value()));
        std::array<std::uint8_t, 32U> tmInfo{};
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryTimer(t1, TimerInformationClass::TimerBasicInformation, tmInfo.data(), 16U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQueryTimer(t2, TimerInformationClass::TimerBasicInformation, tmInfo.data(), 16U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtCancelTimer(t1, &prevTm).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwCancelTimer(t2, &prevTm).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtClose(t1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwClose(t2).value()));

        LARGE_INTEGER delay{};
        delay.QuadPart = -1000LL;
        EXPECT_TRUE(IsNtSuccess(InvokeNtDelayExecution(0U, &delay).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwDelayExecution(0U, &delay).value()));
        EXPECT_TRUE(IsYieldOutcome(static_cast<std::uint32_t>(InvokeNtYieldExecution().value())));
        EXPECT_TRUE(IsYieldOutcome(static_cast<std::uint32_t>(InvokeZwYieldExecution().value())));
    }

    // 2. IOCP, Jobs, Tokens, LUID, SystemInfo, Time, QPC, Atoms (Nt + Zw twins)
    {
        NtHandle iocp1 = nullptr, iocp2 = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeNtCreateIoCompletion(&iocp1, IO_COMPLETION_ALL_ACCESS, nullptr, 1U).value()));
        ASSERT_TRUE(IsNtSuccess(InvokeZwCreateIoCompletion(&iocp2, IO_COMPLETION_ALL_ACCESS, nullptr, 1U).value()));
        void* marker = std::bit_cast<void*>(static_cast<std::uintptr_t>(0x1234U));
        EXPECT_TRUE(IsNtSuccess(InvokeNtSetIoCompletion(iocp1, marker, nullptr, static_cast<NtStatus>(0U), 99U).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwSetIoCompletion(iocp2, marker, nullptr, static_cast<NtStatus>(0U), 88U).value()));
        std::uint32_t depth = 0U, rlen = 0U;
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryIoCompletion(iocp1, IoCompletionInformationClass::IoCompletionBasicInformation, &depth, sizeof(depth), &rlen).value()));
        EXPECT_EQ(depth, 1U);
        EXPECT_TRUE(IsNtSuccess(InvokeZwQueryIoCompletion(iocp2, IoCompletionInformationClass::IoCompletionBasicInformation, &depth, sizeof(depth), &rlen).value()));
        void* outKey = nullptr;
        void* outApc = nullptr;
        IoStatusBlock iosb{};
        LARGE_INTEGER zero{};
        EXPECT_TRUE(IsNtSuccess(InvokeNtRemoveIoCompletion(iocp1, &outKey, &outApc, &iosb, &zero).value()));
        EXPECT_EQ(outKey, marker);
        EXPECT_EQ(iosb.information, 99U);
        EXPECT_TRUE(IsNtSuccess(InvokeZwRemoveIoCompletion(iocp2, &outKey, &outApc, &iosb, &zero).value()));
        EXPECT_EQ(iosb.information, 88U);
        EXPECT_TRUE(IsNtSuccess(InvokeNtClose(iocp1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwClose(iocp2).value()));

        NtHandle job1 = nullptr, job2 = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeNtCreateJobObject(&job1, JOB_OBJECT_ALL_ACCESS, nullptr).value()));
        ASSERT_TRUE(IsNtSuccess(InvokeZwCreateJobObject(&job2, JOB_OBJECT_ALL_ACCESS, nullptr).value()));
        JOBOBJECT_BASIC_LIMIT_INFORMATION jbli{};
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryInformationJobObject(job1, JobObjectInformationClass::JobObjectBasicLimitInformation, &jbli, sizeof(jbli), &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQueryInformationJobObject(job2, JobObjectInformationClass::JobObjectBasicLimitInformation, &jbli, sizeof(jbli), &rlen).value()));
        CbNt::Testing::ExpectNtOk(InvokeNtIsProcessInJob(curProc, job1), "InvokeNtIsProcessInJob");
        CbNt::Testing::ExpectNtOk(InvokeZwIsProcessInJob(curProc, job2), "InvokeZwIsProcessInJob");
        EXPECT_TRUE(IsNtSuccess(InvokeNtClose(job1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwClose(job2).value()));

        LUID luid1{}, luid2{};
        EXPECT_TRUE(IsNtSuccess(InvokeNtAllocateLocallyUniqueId(&luid1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwAllocateLocallyUniqueId(&luid2).value()));
        EXPECT_TRUE(luid1.LowPart != luid2.LowPart || luid1.HighPart != luid2.HighPart);

        NtHandle tok1 = nullptr, tok2 = nullptr, dupTok = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeNtOpenProcessToken(curProc, TOKEN_QUERY | TOKEN_DUPLICATE, &tok1).value()));
        ASSERT_TRUE(IsNtSuccess(InvokeZwOpenProcessToken(curProc, TOKEN_QUERY | TOKEN_DUPLICATE, &tok2).value()));
        std::array<std::uint8_t, 128U> tokInfo{};
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryInformationToken(tok1, TokenInformationClass::TokenStatistics, tokInfo.data(), 128U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQueryInformationToken(tok2, TokenInformationClass::TokenStatistics, tokInfo.data(), 128U, &rlen).value()));
        ObjectAttributes tokOa = MakeOa(nullptr, 0U);
        SECURITY_QUALITY_OF_SERVICE sqos{ sizeof(SECURITY_QUALITY_OF_SERVICE), SecurityIdentification, SECURITY_DYNAMIC_TRACKING, FALSE };
        tokOa.securityQualityOfService = &sqos;
        EXPECT_TRUE(IsNtSuccess(InvokeNtDuplicateToken(tok1, TOKEN_QUERY, &tokOa, 0U, TokenType::TokenImpersonation, &dupTok).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtClose(dupTok).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwDuplicateToken(tok2, TOKEN_QUERY, &tokOa, 0U, TokenType::TokenImpersonation, &dupTok).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwClose(dupTok).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtClose(tok1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwClose(tok2).value()));

        CbNt::Native::SystemBasicInformation sysBuf{};
        EXPECT_TRUE(IsNtSuccess(InvokeNtQuerySystemInformation(static_cast<SystemInformationClass>(0U), &sysBuf, static_cast<std::uint32_t>(sizeof(sysBuf)), &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQuerySystemInformation(static_cast<SystemInformationClass>(0U), &sysBuf, static_cast<std::uint32_t>(sizeof(sysBuf)), &rlen).value()));
        LARGE_INTEGER st1{}, st2{}, qpc{}, qpf{};
        EXPECT_TRUE(IsNtSuccess(InvokeNtQuerySystemTime(&st1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQuerySystemTime(&st2).value()));
        EXPECT_GT(st1.QuadPart, 0LL);
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryPerformanceCounter(&qpc, &qpf).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQueryPerformanceCounter(&qpc, &qpf).value()));
        EXPECT_GT(qpf.QuadPart, 0LL);

        const std::wstring aName = L"CbNtNtAtom_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        const auto aBytes = static_cast<std::uint32_t>(aName.size() * sizeof(wchar_t));
        std::uint16_t a1 = 0U, a2 = 0U, fnd = 0U;
        ASSERT_TRUE(IsNtSuccess(InvokeNtAddAtom(aName.c_str(), aBytes, &a1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtFindAtom(aName.c_str(), aBytes, &fnd).value()));
        EXPECT_EQ(fnd, a1);
        std::array<std::uint8_t, 256U> atomInfo{};
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryInformationAtom(a1, AtomInformationClass::AtomBasicInformation, atomInfo.data(), 256U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQueryInformationAtom(a1, AtomInformationClass::AtomBasicInformation, atomInfo.data(), 256U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtDeleteAtom(a1).value()));

        ASSERT_TRUE(IsNtSuccess(InvokeZwAddAtom(aName.c_str(), aBytes, &a2).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwFindAtom(aName.c_str(), aBytes, &fnd).value()));
        EXPECT_EQ(fnd, a2);
        EXPECT_TRUE(IsNtSuccess(InvokeZwDeleteAtom(a2).value()));
    }

    // 3. Volatile Registry Keys/Values (Nt + Zw twins)
    {
        ScopedVolatileRegKey reg(L"ntzw");
        ASSERT_TRUE(reg.Valid());
        wchar_t sub1[] = L"SubNt";
        wchar_t sub2[] = L"SubZw";
        UnicodeString usSub1 = MakeUs(sub1, 5U);
        UnicodeString usSub2 = MakeUs(sub2, 5U);
        ObjectAttributes oa1 = MakeOa(&usSub1, 0x00000040UL, reg.Get());
        ObjectAttributes oa2 = MakeOa(&usSub2, 0x00000040UL, reg.Get());
        NtHandle hk1 = nullptr, hk2 = nullptr;
        std::uint32_t disp = 0U;
        ASSERT_TRUE(IsNtSuccess(InvokeNtCreateKey(&hk1, KEY_ALL_ACCESS, &oa1, 0U, nullptr, REG_OPTION_VOLATILE, &disp).value()));
        ASSERT_TRUE(IsNtSuccess(InvokeZwCreateKey(&hk2, KEY_ALL_ACCESS, &oa2, 0U, nullptr, REG_OPTION_VOLATILE, &disp).value()));

        wchar_t vn1[] = L"V1";
        wchar_t vn2[] = L"V2";
        UnicodeString usV1 = MakeUs(vn1, 2U);
        UnicodeString usV2 = MakeUs(vn2, 2U);
        std::uint32_t d1 = 0x11223344U, d2 = 0x55667788U;
        EXPECT_TRUE(IsNtSuccess(InvokeNtSetValueKey(hk1, &usV1, 0U, REG_DWORD, &d1, sizeof(d1)).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwSetValueKey(hk2, &usV2, 0U, REG_DWORD, &d2, sizeof(d2)).value()));

        std::array<std::uint8_t, 256U> kbuf{};
        std::uint32_t rlen = 0U;
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryValueKey(hk1, &usV1, KeyValueInformationClass::KeyValuePartialInformation, kbuf.data(), 256U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQueryValueKey(hk2, &usV2, KeyValueInformationClass::KeyValuePartialInformation, kbuf.data(), 256U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtQueryKey(hk1, KeyInformationClass::KeyBasicInformation, kbuf.data(), 256U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwQueryKey(hk2, KeyInformationClass::KeyBasicInformation, kbuf.data(), 256U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtEnumerateKey(reg.Get(), 0U, KeyInformationClass::KeyBasicInformation, kbuf.data(), 256U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwEnumerateKey(reg.Get(), 0U, KeyInformationClass::KeyBasicInformation, kbuf.data(), 256U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtEnumerateValueKey(hk1, 0U, KeyValueInformationClass::KeyValueBasicInformation, kbuf.data(), 256U, &rlen).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwEnumerateValueKey(hk2, 0U, KeyValueInformationClass::KeyValueBasicInformation, kbuf.data(), 256U, &rlen).value()));

        NtHandle ho1 = nullptr, ho2 = nullptr;
        EXPECT_TRUE(IsNtSuccess(InvokeNtOpenKey(&ho1, KEY_READ, &oa1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtClose(ho1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwOpenKey(&ho2, KEY_READ, &oa2).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwClose(ho2).value()));

        EXPECT_TRUE(IsNtSuccess(InvokeNtDeleteValueKey(hk1, &usV1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwDeleteValueKey(hk2, &usV2).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtDeleteKey(hk1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwDeleteKey(hk2).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeNtClose(hk1).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeZwClose(hk2).value()));
    }

    // 4. Child-isolated NtTerminateProcess / ZwTerminateProcess
    {
        const auto r1 = RunSelfChildProbe("ntdll_term_55", 8000U);
        ASSERT_TRUE(r1.launched);
        EXPECT_EQ(r1.exitCode, 55U);
        const auto r2 = RunSelfChildProbe("ntdll_zw_term_56", 8000U);
        ASSERT_TRUE(r2.launched);
        EXPECT_EQ(r2.exitCode, 56U);
    }
}

} // namespace CbNt::Native::Tests
