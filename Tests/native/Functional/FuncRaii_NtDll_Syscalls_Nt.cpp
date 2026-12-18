/// @file FuncRaii_NtDll_Syscalls_Nt.cpp
/// @brief Strongly-typed C++23 RAII functional tests for ntdll.dll Nt* system calls
///        (Process, Thread, Memory, Section, File, Directory, Volume, IoRing, Registry,
///        Object, KTM Transaction/RM/Enlistment, ALPC, WorkerFactory, Security, Signing,
///        SystemInfo, Atom, Profile, and Trace).
/// @note Zero legacy slot-arena, zero legacy calibrated macros, zero Cap3Fixtures,
///       zero reinterpret_cast/const_cast, 100% Session-0/Session-1/Win32/x64/FPH safe.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <gtest/gtest.h>

#include "Native/WindowsNative.h"
#include "../Common/OutcomeAssertions.h"
#include "../Common/SubsystemFixtures.h"
#include "../Common/TestFixtures.h"
#include "../Common/TestHelpers.h"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;

using Fix::ExpectNtErr;
using Fix::ExpectNtOk;

constexpr NT::AccessMask kTmAllAccess = 0x000F003FU;
constexpr NT::AccessMask kRmAllAccess = 0x000F007FU;
constexpr NT::AccessMask kTxAllAccess = 0x001F003FU;
constexpr NT::AccessMask kEnlistmentAllAccess = 0x000F001FU;
constexpr NT::AccessMask kWorkerFactoryAllAccess = 0x000F00FFU;
constexpr std::uint32_t kTmVolatile = 0x00000001U;
constexpr std::uint32_t kRmVolatile = 0x00000001U;

[[nodiscard]] inline NT::NtHandle CurrentProcessHandle() noexcept
{
    return std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(-1));
}

[[nodiscard]] inline NT::NtHandle CurrentThreadHandle() noexcept
{
    return std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(-2));
}

[[nodiscard]] inline NT::NtHandle BogusNtHandle() noexcept
{
    return std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(0x12345678ULL));
}

inline void __stdcall WorkerFactoryNoopStart(void*) noexcept {}

// ============================================================================
// 1. Process, Thread, Memory, VirtualMemory, and Section Nt* Syscalls
// ============================================================================

TEST(Func_Raii_NtDll_Syscalls_Nt, ProcessAndThreadQueryAndExecutionState)
{
    const NT::NtHandle curProc = CurrentProcessHandle();
    const NT::NtHandle curThread = CurrentThreadHandle();
    const NT::NtHandle badH = BogusNtHandle();

    // NtQueryInformationProcess: two-phase buffer sizing + multiple info classes + optional returnLength + negative
    {
        std::uint32_t retLen = 0U;
        ExpectNtErr(
            NT::InvokeNtQueryInformationProcess(
                curProc, NT::ProcessInfoClass::ProcessImageFileName, nullptr, 0U, &retLen),
            "NtQueryInformationProcess_size_query");
        EXPECT_GT(retLen, 0U);

        std::vector<std::uint8_t> infoBuf(static_cast<std::size_t>(retLen) + 64U, 0U);
        std::uint32_t actualLen = 0U;
        ExpectNtOk(
            NT::InvokeNtQueryInformationProcess(
                curProc, NT::ProcessInfoClass::ProcessImageFileName,
                infoBuf.data(), static_cast<std::uint32_t>(infoBuf.size()), &actualLen),
            "NtQueryInformationProcess_image_name");
        EXPECT_GT(actualLen, 0U);

        // Second info class (ProcessTimes = 32 bytes fixed) with optional returnLength = nullptr
        alignas(8) std::array<LARGE_INTEGER, 4> procTimes{};
        ExpectNtOk(
            NT::InvokeNtQueryInformationProcess(
                curProc, NT::ProcessInfoClass::ProcessTimes,
                procTimes.data(), static_cast<std::uint32_t>(sizeof(procTimes)), nullptr),
            "NtQueryInformationProcess_times_opt_retlen");
        EXPECT_GT(procTimes[0].QuadPart, 0LL);

        ExpectNtErr(
            NT::InvokeNtQueryInformationProcess(
                badH, NT::ProcessInfoClass::ProcessTimes,
                procTimes.data(), static_cast<std::uint32_t>(sizeof(procTimes)), &actualLen),
            "NtQueryInformationProcess_bad_handle");
    }

    // NtQueryInformationThread: exact-size fixed struct + multiple info classes + optional returnLength + negative
    {
        std::uint32_t retLen = 0U;
        ExpectNtErr(
            NT::InvokeNtQueryInformationThread(
                curThread, NT::ThreadInfoClass::ThreadBasicInformation, nullptr, 0U, &retLen),
            "NtQueryInformationThread_size_query");

        NT::ThreadBasicInformation tbi{};
        std::uint32_t actualLen = 0U;
        ExpectNtOk(
            NT::InvokeNtQueryInformationThread(
                curThread, NT::ThreadInfoClass::ThreadBasicInformation,
                &tbi, static_cast<std::uint32_t>(sizeof(tbi)), &actualLen),
            "NtQueryInformationThread_basic_info");
        EXPECT_EQ(actualLen, static_cast<std::uint32_t>(sizeof(tbi)));
        EXPECT_NE(tbi.tebBaseAddress, nullptr);

        // Second info class (ThreadTimes = 32 bytes fixed) with optional returnLength = nullptr
        alignas(8) std::array<LARGE_INTEGER, 4> threadTimes{};
        ExpectNtOk(
            NT::InvokeNtQueryInformationThread(
                curThread, NT::ThreadInfoClass::ThreadTimes,
                threadTimes.data(), static_cast<std::uint32_t>(sizeof(threadTimes)), nullptr),
            "NtQueryInformationThread_times_opt_retlen");
        EXPECT_GT(threadTimes[0].QuadPart, 0LL);

        ExpectNtErr(
            NT::InvokeNtQueryInformationThread(
                badH, NT::ThreadInfoClass::ThreadTimes,
                threadTimes.data(), static_cast<std::uint32_t>(sizeof(threadTimes)), &actualLen),
            "NtQueryInformationThread_bad_handle");
    }

    // NtSetThreadExecutionState: positive ES_CONTINUOUS round-trip + invalid flag negative
    {
        constexpr std::uint32_t kEsContinuous = 0x80000000U;
        std::uint32_t prevState = 0U;
        ExpectNtOk(
            NT::InvokeNtSetThreadExecutionState(kEsContinuous, &prevState),
            "NtSetThreadExecutionState_continuous");
        std::uint32_t restoredState = 0U;
        ExpectNtOk(
            NT::InvokeNtSetThreadExecutionState(prevState | kEsContinuous, &restoredState),
            "NtSetThreadExecutionState_restore");
        ExpectNtErr(
            NT::InvokeNtSetThreadExecutionState(0x7FFFFFFFU, &prevState),
            "NtSetThreadExecutionState_invalid_flags");
        ExpectNtErr(
            NT::InvokeNtSetThreadExecutionState(kEsContinuous, nullptr),
            "NtSetThreadExecutionState_null_out");
    }

    // NtCreateProcess / NtCreateProcessEx / NtCreateThread: strict negative boundary verification
    {
        Fix::UniqueNtHandle hProc;
        NT::ObjectAttributes oa = NT::MakeObjectAttributes(nullptr);
        ExpectNtErr(
            NT::InvokeNtCreateProcess(hProc.Put(), 0U, nullptr, nullptr, 0U, nullptr, nullptr, nullptr),
            "NtCreateProcess_null_boundary");
        ExpectNtErr(
            NT::InvokeNtCreateProcess(hProc.Put(), PROCESS_ALL_ACCESS, &oa, badH, 1U, badH, nullptr, nullptr),
            "NtCreateProcess_bad_handle_boundary");

        ExpectNtErr(
            NT::InvokeNtCreateProcessEx(hProc.Put(), 0U, nullptr, nullptr, 0U, nullptr, nullptr, nullptr, 0U),
            "NtCreateProcessEx_null_boundary");
        ExpectNtErr(
            NT::InvokeNtCreateProcessEx(hProc.Put(), PROCESS_ALL_ACCESS, &oa, badH, 1U, badH, nullptr, nullptr, 0U),
            "NtCreateProcessEx_bad_handle_boundary");

        Fix::UniqueNtHandle hThr;
        NT::ClientId cid{};
        alignas(16) std::array<std::uint8_t, 128> dummyCtx{};
        alignas(8) std::array<std::uint8_t, 64> dummyTeb{};
        ExpectNtErr(
            NT::InvokeNtCreateThread(hThr.Put(), 0U, nullptr, nullptr, nullptr, nullptr, nullptr, 0U),
            "NtCreateThread_null_boundary");
        ExpectNtErr(
            NT::InvokeNtCreateThread(hThr.Put(), THREAD_ALL_ACCESS, &oa, badH, &cid, dummyCtx.data(), dummyTeb.data(), 1U),
            "NtCreateThread_bad_handle_boundary");
    }

    // NtSetLdtEntries: unsupported on x64 / invalid selector boundary on WoW64
    {
        ExpectNtErr(NT::InvokeNtSetLdtEntries(0U, 0U, 0U, 0U, 0U, 0U), "NtSetLdtEntries_zero_boundary");
        ExpectNtErr(NT::InvokeNtSetLdtEntries(0x10U, 1U, 1U, 0x18U, 2U, 2U), "NtSetLdtEntries_nonzero_boundary");
    }
}

TEST(Func_Raii_NtDll_Syscalls_Nt, SectionVirtualMemoryAndAweBoundaries)
{
    const NT::NtHandle curProc = CurrentProcessHandle();
    const NT::NtHandle badH = BogusNtHandle();

    // NtCreateSectionEx: real RAII pagefile-backed sections (SEC_COMMIT + SEC_RESERVE) + negative boundary
    {
        LARGE_INTEGER maxSz{};
        maxSz.QuadPart = 4096LL;
        NT::ObjectAttributes oa = NT::MakeObjectAttributes(nullptr);
        Fix::UniqueNtHandle secCommit;
        ExpectNtOk(
            NT::InvokeNtCreateSectionEx(
                secCommit.Put(), SECTION_ALL_ACCESS, &oa, &maxSz,
                PAGE_READWRITE, SEC_COMMIT, nullptr, nullptr, 0U),
            "NtCreateSectionEx_commit");
        EXPECT_TRUE(static_cast<bool>(secCommit));

        Fix::UniqueNtHandle secReserve;
        ExpectNtOk(
            NT::InvokeNtCreateSectionEx(
                secReserve.Put(), SECTION_MAP_READ | SECTION_MAP_WRITE, nullptr, &maxSz,
                PAGE_READWRITE, SEC_RESERVE, nullptr, nullptr, 0U),
            "NtCreateSectionEx_reserve_opt_oa");
        EXPECT_TRUE(static_cast<bool>(secReserve));

        Fix::UniqueNtHandle secBad;
        ExpectNtErr(
            NT::InvokeNtCreateSectionEx(
                secBad.Put(), 0U, nullptr, nullptr, 0U, 0U, nullptr, nullptr, 0U),
            "NtCreateSectionEx_zero_boundary");
        ExpectNtErr(
            NT::InvokeNtCreateSectionEx(
                secBad.Put(), SECTION_ALL_ACCESS, &oa, &maxSz,
                PAGE_READWRITE, SEC_COMMIT, badH, nullptr, 1U),
            "NtCreateSectionEx_bad_ext_params");
    }

    // NtAreMappedFilesTheSame: same loaded image (STATUS_SUCCESS) vs distinct images & null (STATUS_NOT_SAME_DEVICE / INVALID_ADDRESS)
    {
        void* const ntdllBase = static_cast<void*>(::GetModuleHandleW(L"ntdll.dll"));
        void* const k32Base = static_cast<void*>(::GetModuleHandleW(L"kernel32.dll"));
        ASSERT_NE(ntdllBase, nullptr);
        ASSERT_NE(k32Base, nullptr);

        ExpectNtOk(
            NT::InvokeNtAreMappedFilesTheSame(ntdllBase, ntdllBase),
            "NtAreMappedFilesTheSame_same_ntdll");
        ExpectNtErr(
            NT::InvokeNtAreMappedFilesTheSame(ntdllBase, k32Base),
            "NtAreMappedFilesTheSame_diff_modules");
        ExpectNtErr(
            NT::InvokeNtAreMappedFilesTheSame(nullptr, nullptr),
            "NtAreMappedFilesTheSame_null_boundary");
    }

    // NtLockVirtualMemory / NtUnlockVirtualMemory: real ScopedVirtualBuffer + invalid handle & flag boundaries
    {
        Fix::ScopedVirtualBuffer vbuf(4096U, PAGE_READWRITE);
        ASSERT_TRUE(vbuf.Valid());
        void* base = vbuf.Data();
        NT::SizeT regionSz = 4096U;
        const auto lockRes = NT::InvokeNtLockVirtualMemory(curProc, &base, &regionSz, 1U);
        ASSERT_TRUE(lockRes.has_value());
        EXPECT_EQ(*lockRes, 0);
        ExpectNtOk(
            NT::InvokeNtUnlockVirtualMemory(curProc, &base, &regionSz, 1U),
            "NtUnlockVirtualMemory_locked_page");

        // Negative invalid handle & invalid lock flags
        ExpectNtErr(
            NT::InvokeNtLockVirtualMemory(badH, &base, &regionSz, 1U),
            "NtLockVirtualMemory_bad_handle");
        ExpectNtErr(
            NT::InvokeNtLockVirtualMemory(curProc, &base, &regionSz, 0x80U),
            "NtLockVirtualMemory_bad_flags");
        ExpectNtErr(
            NT::InvokeNtUnlockVirtualMemory(badH, &base, &regionSz, 1U),
            "NtUnlockVirtualMemory_bad_handle");
        ExpectNtErr(
            NT::InvokeNtUnlockVirtualMemory(curProc, &base, &regionSz, 0x80U),
            "NtUnlockVirtualMemory_bad_flags");
    }

    // NtSetInformationVirtualMemory: real VmPrefetchInformation on ScopedVirtualBuffer + negative boundaries
    {
        Fix::ScopedVirtualBuffer vbuf(4096U, PAGE_READWRITE);
        ASSERT_TRUE(vbuf.Valid());
        struct MemRangeEntry
        {
            void* VirtualAddress;
            NT::SizeT NumberOfBytes;
        };
        MemRangeEntry range{ vbuf.Data(), 4096U };
        std::uint32_t prefetchFlags = 0U;
        ExpectNtOk(
            NT::InvokeNtSetInformationVirtualMemory(
                curProc, NT::VirtualMemoryInformationClass::VmPrefetchInformation,
                1U, &range, &prefetchFlags, static_cast<std::uint32_t>(sizeof(prefetchFlags))),
            "NtSetInformationVirtualMemory_prefetch");

        std::uint32_t badPriority = 0xFFFFFFFFU;
        ExpectNtErr(
            NT::InvokeNtSetInformationVirtualMemory(
                badH, NT::VirtualMemoryInformationClass::VmPagePriorityInformation,
                1U, &range, &badPriority, static_cast<std::uint32_t>(sizeof(badPriority))),
            "NtSetInformationVirtualMemory_bad_handle");
        ExpectNtErr(
            NT::InvokeNtSetInformationVirtualMemory(
                curProc, NT::VirtualMemoryInformationClass::VmPrefetchInformation,
                0U, nullptr, nullptr, 0U),
            "NtSetInformationVirtualMemory_zero_entries");
    }

    // NtAllocateUserPhysicalPagesEx / NtMapUserPhysicalPages: privileged AWE negative boundaries
    {
        std::uint64_t pageCount = 0ULL;
        void* extPtr = nullptr;
        std::uint64_t pfnBuf = 0ULL;
        ExpectNtErr(
            NT::InvokeNtAllocateUserPhysicalPagesEx(badH, &pageCount, &extPtr, &pfnBuf, 0U),
            "NtAllocateUserPhysicalPagesEx_bad_handle");
        ExpectNtErr(
            NT::InvokeNtAllocateUserPhysicalPagesEx(curProc, nullptr, nullptr, nullptr, 1U),
            "NtAllocateUserPhysicalPagesEx_null_out");

        NT::ULongPtr pfnEntry = 0U;
        ExpectNtErr(
            NT::InvokeNtMapUserPhysicalPages(nullptr, 0U, nullptr),
            "NtMapUserPhysicalPages_null_boundary");
        ExpectNtErr(
            NT::InvokeNtMapUserPhysicalPages(nullptr, 1U, &pfnEntry),
            "NtMapUserPhysicalPages_bad_va_boundary");
    }
}

// ============================================================================
// 2. File, Directory, Volume, IoRing, Object, and Registry Nt* Syscalls
// ============================================================================

TEST(Func_Raii_NtDll_Syscalls_Nt, DirectoryVolumeByNameIoRingAndFilePath)
{
    const NT::NtHandle badH = BogusNtHandle();
    Fix::ScopedTempDir tempDir(L"cbnt_raii_ntio");
    ASSERT_TRUE(tempDir.Valid());
    Fix::ScopedTempFile tempFile(tempDir, L"sample_raii.txt", "CBNT RAII File Payload");
    ASSERT_TRUE(tempFile.Valid());

    Fix::ScopedWinHandle dirHandle(::CreateFileW(
        tempDir.Path().c_str(),
        FILE_LIST_DIRECTORY | SYNCHRONIZE,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr,
        OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS,
        nullptr));
    ASSERT_TRUE(dirHandle.Valid());

    Fix::ScopedWinHandle fileHandle = tempFile.OpenRead();
    ASSERT_TRUE(fileHandle.Valid());

    // NtQueryDirectoryFile: two-phase sizing + two info classes + optional fileName (nullptr vs filter) + negative
    {
        NT::IoStatusBlock iosb{};
        std::array<std::uint8_t, 4> tinyBuf{};
        ExpectNtErr(
            NT::InvokeNtQueryDirectoryFile(
                dirHandle.Get(), nullptr, nullptr, nullptr, &iosb,
                tinyBuf.data(), static_cast<std::uint32_t>(tinyBuf.size()),
                NT::FileInformationClass::FileDirectoryInformation, 1U, nullptr, 1U),
            "NtQueryDirectoryFile_small_buf");

        std::vector<std::uint8_t> dirBuf(4096U, 0U);
        ExpectNtOk(
            NT::InvokeNtQueryDirectoryFile(
                dirHandle.Get(), nullptr, nullptr, nullptr, &iosb,
                dirBuf.data(), static_cast<std::uint32_t>(dirBuf.size()),
                NT::FileInformationClass::FileDirectoryInformation, 1U, nullptr, 1U),
            "NtQueryDirectoryFile_dir_info_all");
        EXPECT_GT(iosb.information, 0U);

        wchar_t filterText[] = L"sample_raii.txt";
        NT::UnicodeString filterUs = NT::MakeUnicodeString(filterText);
        ExpectNtOk(
            NT::InvokeNtQueryDirectoryFile(
                dirHandle.Get(), nullptr, nullptr, nullptr, &iosb,
                dirBuf.data(), static_cast<std::uint32_t>(dirBuf.size()),
                NT::FileInformationClass::FileFullDirectoryInformation, 1U, &filterUs, 1U),
            "NtQueryDirectoryFile_full_info_filtered");
        EXPECT_GT(iosb.information, 0U);

        ExpectNtErr(
            NT::InvokeNtQueryDirectoryFile(
                badH, nullptr, nullptr, nullptr, &iosb,
                dirBuf.data(), static_cast<std::uint32_t>(dirBuf.size()),
                NT::FileInformationClass::FileDirectoryInformation, 1U, nullptr, 1U),
            "NtQueryDirectoryFile_bad_handle");
    }

    // NtQueryDirectoryFileEx: two-phase sizing + two info classes + optional fileName + negative
    {
        constexpr std::uint32_t kSlRestartScan = 0x00000001U;
        constexpr std::uint32_t kSlReturnSingleEntry = 0x00000002U;
        NT::IoStatusBlock iosb{};
        std::array<std::uint8_t, 4> tinyBuf{};
        ExpectNtErr(
            NT::InvokeNtQueryDirectoryFileEx(
                dirHandle.Get(), nullptr, nullptr, nullptr, &iosb,
                tinyBuf.data(), static_cast<std::uint32_t>(tinyBuf.size()),
                NT::FileInformationClass::FileDirectoryInformation,
                kSlRestartScan | kSlReturnSingleEntry, nullptr),
            "NtQueryDirectoryFileEx_small_buf");

        std::vector<std::uint8_t> dirBuf(4096U, 0U);
        ExpectNtOk(
            NT::InvokeNtQueryDirectoryFileEx(
                dirHandle.Get(), nullptr, nullptr, nullptr, &iosb,
                dirBuf.data(), static_cast<std::uint32_t>(dirBuf.size()),
                NT::FileInformationClass::FileDirectoryInformation,
                kSlRestartScan | kSlReturnSingleEntry, nullptr),
            "NtQueryDirectoryFileEx_dir_info");
        EXPECT_GT(iosb.information, 0U);

        wchar_t filterText[] = L"sample_raii.txt";
        NT::UnicodeString filterUs = NT::MakeUnicodeString(filterText);
        ExpectNtOk(
            NT::InvokeNtQueryDirectoryFileEx(
                dirHandle.Get(), nullptr, nullptr, nullptr, &iosb,
                dirBuf.data(), static_cast<std::uint32_t>(dirBuf.size()),
                NT::FileInformationClass::FileFullDirectoryInformation,
                kSlRestartScan | kSlReturnSingleEntry, &filterUs),
            "NtQueryDirectoryFileEx_full_info_filtered");
        EXPECT_GT(iosb.information, 0U);

        ExpectNtErr(
            NT::InvokeNtQueryDirectoryFileEx(
                badH, nullptr, nullptr, nullptr, &iosb,
                dirBuf.data(), static_cast<std::uint32_t>(dirBuf.size()),
                NT::FileInformationClass::FileDirectoryInformation, 0U, nullptr),
            "NtQueryDirectoryFileEx_bad_handle");
    }

    // NtQueryVolumeInformationFile / NtSetVolumeInformationFile
    {
        NT::IoStatusBlock iosb{};
        std::array<std::uint8_t, 4> tinyBuf{};
        ExpectNtErr(
            NT::InvokeNtQueryVolumeInformationFile(
                fileHandle.Get(), &iosb, tinyBuf.data(), static_cast<std::uint32_t>(tinyBuf.size()),
                NT::FsInformationClass::FileFsDeviceInformation),
            "NtQueryVolumeInformationFile_small_buf");

        std::vector<std::uint8_t> volBuf(256U, 0U);
        ExpectNtOk(
            NT::InvokeNtQueryVolumeInformationFile(
                fileHandle.Get(), &iosb, volBuf.data(), static_cast<std::uint32_t>(volBuf.size()),
                NT::FsInformationClass::FileFsDeviceInformation),
            "NtQueryVolumeInformationFile_device");
        EXPECT_GT(iosb.information, 0U);

        ExpectNtOk(
            NT::InvokeNtQueryVolumeInformationFile(
                fileHandle.Get(), &iosb, volBuf.data(), static_cast<std::uint32_t>(volBuf.size()),
                NT::FsInformationClass::FileFsAttributeInformation),
            "NtQueryVolumeInformationFile_attribute");
        EXPECT_GT(iosb.information, 0U);

        ExpectNtErr(
            NT::InvokeNtQueryVolumeInformationFile(
                badH, &iosb, volBuf.data(), static_cast<std::uint32_t>(volBuf.size()),
                NT::FsInformationClass::FileFsVolumeInformation),
            "NtQueryVolumeInformationFile_bad_handle");

        // NtSetVolumeInformationFile: strict negative boundary (never mutate host volume label/object ID)
        ExpectNtErr(
            NT::InvokeNtSetVolumeInformationFile(
                badH, &iosb, volBuf.data(), 16U, NT::FsInformationClass::FileFsLabelInformation),
            "NtSetVolumeInformationFile_bad_handle");
        ExpectNtErr(
            NT::InvokeNtSetVolumeInformationFile(
                fileHandle.Get(), &iosb, volBuf.data(), 0U, NT::FsInformationClass::FileFsVolumeInformation),
            "NtSetVolumeInformationFile_readonly_class");
    }

    // NtQueryInformationByName: real ScopedTempFile NtPath with FileStatInformation (72 bytes) + negative
    {
        std::wstring ntPath = tempFile.NtPath();
        NT::UnicodeString pathUs = NT::MakeUnicodeString(ntPath.data(), ntPath.size());
        NT::ObjectAttributes oa = NT::MakeObjectAttributes(&pathUs, NT::ObjectAttributeFlags::CaseInsensitive);
        alignas(8) std::array<std::uint32_t, 4> iosbWords{};

        std::array<std::uint8_t, 4> tinyBuf{};
        ExpectNtErr(
            NT::InvokeNtQueryInformationByName(
                &oa, iosbWords.data(), tinyBuf.data(), static_cast<std::uint32_t>(tinyBuf.size()),
                NT::FileInformationClass::FileStatInformation),
            "NtQueryInformationByName_small_buf");

        std::vector<std::uint8_t> statBuf(128U, 0U);
        ExpectNtOk(
            NT::InvokeNtQueryInformationByName(
                &oa, iosbWords.data(), statBuf.data(), static_cast<std::uint32_t>(statBuf.size()),
                NT::FileInformationClass::FileStatInformation),
            "NtQueryInformationByName_stat_info");

        wchar_t missingPath[] = L"\\??\\C:\\CBNT_NoSuchFileByName_99999.tmp";
        NT::UnicodeString missingUs = NT::MakeUnicodeString(missingPath);
        NT::ObjectAttributes missingOa = NT::MakeObjectAttributes(&missingUs, NT::ObjectAttributeFlags::CaseInsensitive);
        ExpectNtErr(
            NT::InvokeNtQueryInformationByName(
                &missingOa, iosbWords.data(), statBuf.data(), static_cast<std::uint32_t>(statBuf.size()),
                NT::FileInformationClass::FileStatInformation),
            "NtQueryInformationByName_missing_file");
    }

    // NtCreateIoRing / NtSetInformationIoRing / NtTranslateFilePath: negative boundary verification
    {
        Fix::UniqueNtHandle hRing;
        alignas(8) std::array<std::uint8_t, 64> ringIn{};
        alignas(8) std::array<std::uint8_t, 64> ringOut{};
        ExpectNtErr(
            NT::InvokeNtCreateIoRing(hRing.Put(), 0U, nullptr, 0U, nullptr),
            "NtCreateIoRing_null_boundary");
        ExpectNtErr(
            NT::InvokeNtCreateIoRing(hRing.Put(), 1U, ringIn.data(), static_cast<std::uint32_t>(ringOut.size()), ringOut.data()),
            "NtCreateIoRing_invalid_params");

        ExpectNtErr(
            NT::InvokeNtSetInformationIoRing(badH, 0U, 0U, nullptr),
            "NtSetInformationIoRing_bad_handle_cls0");
        ExpectNtErr(
            NT::InvokeNtSetInformationIoRing(badH, 1U, static_cast<std::uint32_t>(ringOut.size()), ringOut.data()),
            "NtSetInformationIoRing_bad_handle_cls1");

        std::uint32_t outLen = 0U;
        ExpectNtErr(
            NT::InvokeNtTranslateFilePath(nullptr, 0U, nullptr, &outLen),
            "NtTranslateFilePath_null_boundary");
        ExpectNtErr(
            NT::InvokeNtTranslateFilePath(ringIn.data(), 16U, ringOut.data(), &outLen),
            "NtTranslateFilePath_invalid_struct");
    }
}

TEST(Func_Raii_NtDll_Syscalls_Nt, RegistryKeyObjectAndMuiSyscalls)
{
    const NT::NtHandle badH = BogusNtHandle();
    Fix::ScopedVolatileRegKey regKey(L"raii_ntreg");
    ASSERT_TRUE(regKey.Valid());

    // NtOpenKeyEx: real volatile key re-open with 2 openOptions + nonexistent negative
    {
        wchar_t emptySub[] = L"";
        NT::UnicodeString emptyUs = NT::MakeUnicodeString(emptySub);
        NT::ObjectAttributes oa = NT::MakeObjectAttributes(
            &emptyUs, NT::ObjectAttributeFlags::CaseInsensitive, static_cast<NT::NtHandle>(regKey.Get()));

        Fix::UniqueNtHandle openedKey1;
        ExpectNtOk(
            NT::InvokeNtOpenKeyEx(openedKey1.Put(), KEY_READ, &oa, 0U),
            "NtOpenKeyEx_standard_open");
        EXPECT_TRUE(static_cast<bool>(openedKey1));

        Fix::UniqueNtHandle openedKey2;
        ExpectNtOk(
            NT::InvokeNtOpenKeyEx(openedKey2.Put(), KEY_READ, &oa, REG_OPTION_OPEN_LINK),
            "NtOpenKeyEx_open_link_flag");
        EXPECT_TRUE(static_cast<bool>(openedKey2));

        wchar_t noSub[] = L"CbNtNoSuchVolatileSubkey_9876";
        NT::UnicodeString noSubUs = NT::MakeUnicodeString(noSub);
        NT::ObjectAttributes badOa = NT::MakeObjectAttributes(
            &noSubUs, NT::ObjectAttributeFlags::CaseInsensitive, static_cast<NT::NtHandle>(regKey.Get()));
        Fix::UniqueNtHandle missingKey;
        ExpectNtErr(
            NT::InvokeNtOpenKeyEx(missingKey.Put(), KEY_READ, &badOa, 0U),
            "NtOpenKeyEx_missing_subkey");
    }

    // NtSetInformationKey: real volatile key KeyWriteTimeInformation + negative boundaries
    {
        FILETIME ft{};
        ::GetSystemTimeAsFileTime(&ft);
        LARGE_INTEGER writeTime{};
        writeTime.LowPart = ft.dwLowDateTime;
        writeTime.HighPart = static_cast<LONG>(ft.dwHighDateTime);
        ExpectNtOk(
            NT::InvokeNtSetInformationKey(
                static_cast<NT::NtHandle>(regKey.Get()),
                NT::KeySetInformationClass::KeyWriteTimeInformation,
                &writeTime, static_cast<std::uint32_t>(sizeof(writeTime))),
            "NtSetInformationKey_write_time");

        std::uint32_t zeroFlags = 0U;
        ExpectNtErr(
            NT::InvokeNtSetInformationKey(
                badH, NT::KeySetInformationClass::KeyWriteTimeInformation,
                &writeTime, static_cast<std::uint32_t>(sizeof(writeTime))),
            "NtSetInformationKey_bad_handle");
        ExpectNtErr(
            NT::InvokeNtSetInformationKey(
                static_cast<NT::NtHandle>(regKey.Get()),
                NT::KeySetInformationClass::KeyControlFlagsInformation,
                &zeroFlags, 0U),
            "NtSetInformationKey_zero_length");
    }

    // NtSetInformationObject: real ScopedSyncEvent ObjectHandleFlagInformation + negative boundaries
    {
        Fix::ScopedSyncEvent ev(true, false);
        ASSERT_TRUE(ev.Valid());
        std::array<std::uint8_t, 2> handleFlags{ 0U, 0U };
        ExpectNtOk(
            NT::InvokeNtSetInformationObject(
                ev.Get(), NT::ObjectInformationClass::ObjectHandleFlagInformation,
                handleFlags.data(), static_cast<std::uint32_t>(handleFlags.size())),
            "NtSetInformationObject_handle_flags");

        ExpectNtErr(
            NT::InvokeNtSetInformationObject(
                badH, NT::ObjectInformationClass::ObjectHandleFlagInformation,
                handleFlags.data(), static_cast<std::uint32_t>(handleFlags.size())),
            "NtSetInformationObject_bad_handle");
        ExpectNtErr(
            NT::InvokeNtSetInformationObject(
                ev.Get(), NT::ObjectInformationClass::ObjectBasicInformation,
                handleFlags.data(), static_cast<std::uint32_t>(handleFlags.size())),
            "NtSetInformationObject_invalid_class");
    }

    // NtGetMUIRegistryInfo: 2 distinct flag/buffer boundaries
    {
        std::uint32_t dataSize = 0U;
        std::vector<std::uint8_t> muiBuf(256U, 0U);
        ExpectNtErr(
            NT::InvokeNtGetMUIRegistryInfo(0U, &dataSize, muiBuf.data()),
            "NtGetMUIRegistryInfo_flag0_boundary");
        ExpectNtErr(
            NT::InvokeNtGetMUIRegistryInfo(1U, &dataSize, muiBuf.data()),
            "NtGetMUIRegistryInfo_flag1_boundary");
    }
}

// ============================================================================
// 3. KTM Transaction / RM / Enlistment, ALPC, WorkerFactory, EventPair, JobSet
// ============================================================================

TEST(Func_Raii_NtDll_Syscalls_Nt, KtmTransactionRmEnlistmentAndEnumeration)
{
    const NT::NtHandle badH = BogusNtHandle();
    NT::ObjectAttributes anonOa = NT::MakeObjectAttributes(nullptr);

    // Create full live volatile KTM stack: TM -> RM (+ recover) -> Transaction -> Enlistment
    Fix::UniqueNtHandle hTm;
    ExpectNtOk(
        NT::InvokeNtCreateTransactionManager(hTm.Put(), kTmAllAccess, &anonOa, nullptr, kTmVolatile, 0U),
        "KtmStack_create_tm");
    ASSERT_TRUE(static_cast<bool>(hTm));
    const auto recTm = NT::InvokeNtRecoverTransactionManager(hTm.Get());
    EXPECT_TRUE(recTm.has_value() && (*recTm == 0 || *recTm == NT::NtStatusCode::RecoveryNotNeeded || *recTm == NT::NtStatusCode::TmVolatile));

    GUID rmGuid{ 0xB1004001U, 0x2201U, 0x4401U, { 0x10U, 0x21U, 0x32U, 0x43U, 0x54U, 0x65U, 0x76U, 0x87U } };
    wchar_t rmDesc[] = L"CbNtRaiiVolRm";
    NT::UnicodeString rmDescUs = NT::MakeUnicodeString(rmDesc);
    Fix::UniqueNtHandle hRm;
    ExpectNtOk(
        NT::InvokeNtCreateResourceManager(hRm.Put(), kRmAllAccess, hTm.Get(), &rmGuid, &anonOa, kRmVolatile, &rmDescUs),
        "KtmStack_create_rm");
    ASSERT_TRUE(static_cast<bool>(hRm));
    const auto recRm = NT::InvokeNtRecoverResourceManager(hRm.Get());
    EXPECT_TRUE(recRm.has_value() && (*recRm == 0 || *recRm == NT::NtStatusCode::Pending || *recRm == NT::NtStatusCode::RecoveryNotNeeded));

    wchar_t txDesc[] = L"CbNtRaiiVolTx";
    NT::UnicodeString txDescUs = NT::MakeUnicodeString(txDesc);
    Fix::UniqueNtHandle hTx;
    ExpectNtOk(
        NT::InvokeNtCreateTransaction(hTx.Put(), kTxAllAccess, &anonOa, nullptr, nullptr, 0U, 0U, 0U, nullptr, &txDescUs),
        "KtmStack_create_tx");
    ASSERT_TRUE(static_cast<bool>(hTx));

    // Read generated Transaction UOW GUID via NtQueryInformationTransaction
    struct LocalTxBasicInfo
    {
        GUID transactionId;
        std::uint32_t state;
        std::uint32_t outcome;
    };
    GUID txGuid{};
    {
        LocalTxBasicInfo txBasic{};
        std::uint32_t txBasicLen = 0U;
        ExpectNtOk(
            NT::InvokeNtQueryInformationTransaction(
                hTx.Get(), NT::TransactionInformationClass::TransactionBasicInformation,
                &txBasic, static_cast<std::uint32_t>(sizeof(txBasic)), &txBasicLen),
            "KtmStack_query_tx_uow");
        ASSERT_GE(txBasicLen, sizeof(GUID));
        txGuid = txBasic.transactionId;
    }

    constexpr std::uint32_t kTransactionNotifyPreprepare = 0x00000001U;
    constexpr std::uint32_t kTransactionNotifyPrepare = 0x00000002U;
    constexpr std::uint32_t kTransactionNotifyCommit = 0x00000004U;
    constexpr std::uint32_t kTransactionNotifyRollback = 0x00000008U;
    const std::uint32_t notifyMask = kTransactionNotifyPreprepare | kTransactionNotifyPrepare | kTransactionNotifyCommit | kTransactionNotifyRollback;
    Fix::UniqueNtHandle hEnl;
    ExpectNtOk(
        NT::InvokeNtCreateEnlistment(hEnl.Put(), kEnlistmentAllAccess, hRm.Get(), hTx.Get(), &anonOa, 0U, notifyMask, nullptr),
        "KtmStack_create_enlistment");
    ASSERT_TRUE(static_cast<bool>(hEnl));

    // NtQueryInformationTransactionManager: exact-size fixed struct + optional returnLength + negative
    {
        struct LocalTmBasicInfo
        {
            GUID tmIdentity;
            LARGE_INTEGER virtualClock;
        };
        std::uint32_t retLen = 0U;
        ExpectNtErr(
            NT::InvokeNtQueryInformationTransactionManager(
                hTm.Get(), NT::TransactionManagerInformationClass::TransactionManagerBasicInformation,
                nullptr, 0U, &retLen),
            "NtQueryInformationTransactionManager_size_query");

        LocalTmBasicInfo tmBasic{};
        std::uint32_t actualLen = 0U;
        ExpectNtOk(
            NT::InvokeNtQueryInformationTransactionManager(
                hTm.Get(), NT::TransactionManagerInformationClass::TransactionManagerBasicInformation,
                &tmBasic, static_cast<std::uint32_t>(sizeof(tmBasic)), &actualLen),
            "NtQueryInformationTransactionManager_basic");
        EXPECT_GE(actualLen, sizeof(GUID));

        ExpectNtOk(
            NT::InvokeNtQueryInformationTransactionManager(
                hTm.Get(), NT::TransactionManagerInformationClass::TransactionManagerBasicInformation,
                &tmBasic, static_cast<std::uint32_t>(sizeof(tmBasic)), nullptr),
            "NtQueryInformationTransactionManager_opt_retlen");

        ExpectNtErr(
            NT::InvokeNtQueryInformationTransactionManager(
                badH, NT::TransactionManagerInformationClass::TransactionManagerLogInformation,
                &tmBasic, static_cast<std::uint32_t>(sizeof(tmBasic)), &actualLen),
            "NtQueryInformationTransactionManager_bad_handle");
    }

    // NtQueryInformationEnlistment: exact-size fixed struct + optional returnLength + extract GUID for NtOpenEnlistment + negative
    GUID enlGuid{};
    {
        struct LocalEnlBasicInfo
        {
            GUID enlistmentId;
            GUID transactionId;
            GUID resourceManagerId;
        };
        std::uint32_t retLen = 0U;
        ExpectNtErr(
            NT::InvokeNtQueryInformationEnlistment(
                hEnl.Get(), NT::EnlistmentInformationClass::EnlistmentBasicInformation,
                nullptr, 0U, &retLen),
            "NtQueryInformationEnlistment_size_query");

        LocalEnlBasicInfo enlBasic{};
        std::uint32_t actualLen = 0U;
        ExpectNtOk(
            NT::InvokeNtQueryInformationEnlistment(
                hEnl.Get(), NT::EnlistmentInformationClass::EnlistmentBasicInformation,
                &enlBasic, static_cast<std::uint32_t>(sizeof(enlBasic)), &actualLen),
            "NtQueryInformationEnlistment_basic");
        ASSERT_GE(actualLen, sizeof(GUID));
        enlGuid = enlBasic.enlistmentId;

        ExpectNtOk(
            NT::InvokeNtQueryInformationEnlistment(
                hEnl.Get(), NT::EnlistmentInformationClass::EnlistmentBasicInformation,
                &enlBasic, static_cast<std::uint32_t>(sizeof(enlBasic)), nullptr),
            "NtQueryInformationEnlistment_opt_retlen");

        ExpectNtErr(
            NT::InvokeNtQueryInformationEnlistment(
                badH, NT::EnlistmentInformationClass::EnlistmentRecoveryInformation,
                &enlBasic, static_cast<std::uint32_t>(sizeof(enlBasic)), &actualLen),
            "NtQueryInformationEnlistment_bad_handle");
    }

    // NtOpenResourceManager / NtOpenTransaction / NtOpenEnlistment: real positive open by GUID + negative
    {
        GUID bogusGuid{ 0xDE001111U, 0x2222U, 0x3333U, { 9U, 8U, 7U, 6U, 5U, 4U, 3U, 2U } };

        Fix::UniqueNtHandle openRm;
        ExpectNtOk(
            NT::InvokeNtOpenResourceManager(openRm.Put(), kRmAllAccess, hTm.Get(), &rmGuid, &anonOa),
            "NtOpenResourceManager_by_guid");
        EXPECT_TRUE(static_cast<bool>(openRm));
        Fix::UniqueNtHandle badRm;
        ExpectNtErr(
            NT::InvokeNtOpenResourceManager(badRm.Put(), kRmAllAccess, hTm.Get(), &bogusGuid, nullptr),
            "NtOpenResourceManager_missing_guid");

        Fix::UniqueNtHandle openTx;
        ExpectNtOk(
            NT::InvokeNtOpenTransaction(openTx.Put(), kTxAllAccess, &anonOa, &txGuid, nullptr),
            "NtOpenTransaction_by_uow");
        EXPECT_TRUE(static_cast<bool>(openTx));
        Fix::UniqueNtHandle badTx;
        ExpectNtErr(
            NT::InvokeNtOpenTransaction(badTx.Put(), kTxAllAccess, nullptr, &bogusGuid, nullptr),
            "NtOpenTransaction_missing_uow");

        Fix::UniqueNtHandle openEnl;
        ExpectNtOk(
            NT::InvokeNtOpenEnlistment(openEnl.Put(), kEnlistmentAllAccess, hRm.Get(), &enlGuid, &anonOa),
            "NtOpenEnlistment_by_guid");
        EXPECT_TRUE(static_cast<bool>(openEnl));
        Fix::UniqueNtHandle badEnl;
        ExpectNtErr(
            NT::InvokeNtOpenEnlistment(badEnl.Put(), kEnlistmentAllAccess, hRm.Get(), &bogusGuid, nullptr),
            "NtOpenEnlistment_missing_guid");
    }

    // NtSetInformationEnlistment / NtSetInformationResourceManager / NtSetInformationTransaction / NtSetInformationTransactionManager
    {
        // EnlistmentRecoveryInformation on a volatile RM (no CLFS log) + invalid handle negative
        std::array<std::uint8_t, 16> recData{ 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U };
        ExpectNtErr(
            NT::InvokeNtSetInformationEnlistment(
                hEnl.Get(), NT::EnlistmentInformationClass::EnlistmentBasicInformation,
                recData.data(), static_cast<std::uint32_t>(recData.size())),
            "NtSetInformationEnlistment_readonly_basic");
        ExpectNtErr(
            NT::InvokeNtSetInformationEnlistment(
                badH, NT::EnlistmentInformationClass::EnlistmentRecoveryInformation,
                recData.data(), static_cast<std::uint32_t>(recData.size())),
            "NtSetInformationEnlistment_bad_handle");

        // NtSetInformationTransaction: real TransactionPropertiesInformation positive + negative
        struct TxPropsInfo
        {
            std::uint32_t IsolationLevel;
            std::uint32_t IsolationFlags;
            LARGE_INTEGER Timeout;
            std::uint32_t Outcome;
            std::uint32_t DescriptionLength;
            wchar_t Description[16];
        };
        TxPropsInfo txProps{};
        txProps.Timeout.QuadPart = 0LL;
        txProps.DescriptionLength = 8U;
        std::memcpy(txProps.Description, L"Raii", 8U);
        ExpectNtOk(
            NT::InvokeNtSetInformationTransaction(
                hTx.Get(), NT::TransactionInformationClass::TransactionPropertiesInformation,
                &txProps, static_cast<std::uint32_t>(sizeof(txProps))),
            "NtSetInformationTransaction_properties");
        ExpectNtErr(
            NT::InvokeNtSetInformationTransaction(
                badH, NT::TransactionInformationClass::TransactionBasicInformation,
                &txProps, static_cast<std::uint32_t>(sizeof(txProps))),
            "NtSetInformationTransaction_bad_handle");

        // NtSetInformationResourceManager & NtSetInformationTransactionManager: strict negative info-class/handle boundaries
        std::array<std::uint8_t, 32> setBuf{};
        ExpectNtErr(
            NT::InvokeNtSetInformationResourceManager(
                badH, NT::ResourceManagerInformationClass::ResourceManagerBasicInformation,
                setBuf.data(), static_cast<std::uint32_t>(setBuf.size())),
            "NtSetInformationResourceManager_bad_handle");
        ExpectNtErr(
            NT::InvokeNtSetInformationResourceManager(
                hRm.Get(), NT::ResourceManagerInformationClass::ResourceManagerCompletionInformation,
                setBuf.data(), 0U),
            "NtSetInformationResourceManager_zero_length");

        ExpectNtErr(
            NT::InvokeNtSetInformationTransactionManager(
                badH, NT::TransactionManagerInformationClass::TransactionManagerBasicInformation,
                setBuf.data(), static_cast<std::uint32_t>(setBuf.size())),
            "NtSetInformationTransactionManager_bad_handle");
        ExpectNtErr(
            NT::InvokeNtSetInformationTransactionManager(
                hTm.Get(), NT::TransactionManagerInformationClass::TransactionManagerRecoveryInformation,
                setBuf.data(), 0U),
            "NtSetInformationTransactionManager_zero_length");
    }

    // NtEnumerateTransactionObject: real live enumeration under hTm + negative boundaries
    {
        // Exact 1-slot SDK KTMOBJECT_CURSOR (36 bytes): tm.sys returns STATUS_SUCCESS when found == capacity
        // and STATUS_NO_MORE_ENTRIES (0x8000001A) when found < capacity.
        struct KtmObjCursor
        {
            GUID LastQuery;
            std::uint32_t ObjectIdCount;
            GUID ObjectIds[1];
        };
        static_assert(sizeof(KtmObjCursor) == 36U);
        KtmObjCursor cursor{};
        std::uint32_t retLen = 0U;
        // KtmObjectResourceManager = 2U (enumerates hRm directly under hTm)
        ExpectNtOk(
            NT::InvokeNtEnumerateTransactionObject(
                hTm.Get(), 2U, &cursor, static_cast<std::uint32_t>(sizeof(cursor)), &retLen),
            "NtEnumerateTransactionObject_live_rm");
        EXPECT_EQ(retLen, static_cast<std::uint32_t>(sizeof(KtmObjCursor)));
        EXPECT_EQ(cursor.ObjectIdCount, 1U);
        EXPECT_EQ(std::memcmp(&cursor.ObjectIds[0], &rmGuid, sizeof(GUID)), 0);

        ExpectNtErr(
            NT::InvokeNtEnumerateTransactionObject(hTm.Get(), 0U, nullptr, 0U, &retLen),
            "NtEnumerateTransactionObject_zero_buf");
        ExpectNtErr(
            NT::InvokeNtEnumerateTransactionObject(badH, 2U, &cursor, static_cast<std::uint32_t>(sizeof(cursor)), &retLen),
            "NtEnumerateTransactionObject_bad_handle");
    }
}

TEST(Func_Raii_NtDll_Syscalls_Nt, AlpcWorkerFactoryEventPairCrossVmAndJobSet)
{
    const NT::NtHandle curProc = CurrentProcessHandle();
    const NT::NtHandle badH = BogusNtHandle();
    NT::ObjectAttributes anonOa = NT::MakeObjectAttributes(nullptr);

    // Real ALPC Port -> NtQueryInformationPort + NtAcceptConnectPort / NtReadRequestData / NtWriteRequestData
    {
        Fix::UniqueNtHandle hPort;
        ExpectNtOk(NT::InvokeNtAlpcCreatePort(hPort.Put(), nullptr, nullptr), "Alpc_create_anon_port");
        ASSERT_TRUE(static_cast<bool>(hPort));

        std::uint32_t retLen = 0U;
        std::array<std::uint8_t, 64> portBuf{};
        // NtQueryInformationPort validates the port handle and returns STATUS_SUCCESS for PortBasicInformation / PortDumpInformation
        ExpectNtOk(
            NT::InvokeNtQueryInformationPort(
                hPort.Get(), NT::PortInformationClass::PortBasicInformation,
                portBuf.data(), 0U, &retLen),
            "NtQueryInformationPort_basic");
        ExpectNtOk(
            NT::InvokeNtQueryInformationPort(
                hPort.Get(), NT::PortInformationClass::PortDumpInformation,
                portBuf.data(), static_cast<std::uint32_t>(portBuf.size()), &retLen),
            "NtQueryInformationPort_dump_class");
        ExpectNtErr(
            NT::InvokeNtQueryInformationPort(
                badH, NT::PortInformationClass::PortBasicInformation,
                portBuf.data(), static_cast<std::uint32_t>(portBuf.size()), &retLen),
            "NtQueryInformationPort_bad_handle");

        Fix::UniqueNtHandle acceptedPort;
        NT::PortMessage msg{};
        ExpectNtErr(
            NT::InvokeNtAcceptConnectPort(acceptedPort.Put(), nullptr, nullptr, 0U, nullptr, nullptr),
            "NtAcceptConnectPort_null_msg");
        ExpectNtErr(
            NT::InvokeNtAcceptConnectPort(acceptedPort.Put(), nullptr, &msg, 1U, nullptr, nullptr),
            "NtAcceptConnectPort_empty_msg");

        NT::SizeT xferred = 0U;
        ExpectNtErr(
            NT::InvokeNtReadRequestData(badH, &msg, 0U, portBuf.data(), 0U, &xferred),
            "NtReadRequestData_bad_handle");
        ExpectNtErr(
            NT::InvokeNtReadRequestData(hPort.Get(), &msg, 1U, portBuf.data(), portBuf.size(), &xferred),
            "NtReadRequestData_unsupported_alpc");

        ExpectNtErr(
            NT::InvokeNtWriteRequestData(badH, &msg, 0U, portBuf.data(), 0U, &xferred),
            "NtWriteRequestData_bad_handle");
        ExpectNtErr(
            NT::InvokeNtWriteRequestData(hPort.Get(), &msg, 1U, portBuf.data(), portBuf.size(), &xferred),
            "NtWriteRequestData_unsupported_alpc");
    }

    // Real WorkerFactory -> NtQueryInformationWorkerFactory & NtSetInformationWorkerFactory
    {
        Fix::UniqueNtHandle hIocp;
        ExpectNtOk(NT::InvokeNtCreateIoCompletion(hIocp.Put(), IO_COMPLETION_ALL_ACCESS, &anonOa, 1U), "Wf_create_iocp");
        ASSERT_TRUE(static_cast<bool>(hIocp));

        Fix::UniqueNtHandle hWf;
        void* const startRoutine = std::bit_cast<void*>(&WorkerFactoryNoopStart);
        ExpectNtOk(
            NT::InvokeNtCreateWorkerFactory(
                hWf.Put(), kWorkerFactoryAllAccess, &anonOa, hIocp.Get(), curProc,
                startRoutine, nullptr, 0U, 0U, 0U),
            "Wf_create_worker_factory");
        ASSERT_TRUE(static_cast<bool>(hWf));

        std::uint32_t retLen = 0U;
        ExpectNtErr(
            NT::InvokeNtQueryInformationWorkerFactory(
                hWf.Get(), NT::WorkerFactoryInfoClass::WorkerFactoryBasicInformation,
                nullptr, 0U, &retLen),
            "NtQueryInformationWorkerFactory_size_query");

        struct LocalWorkerFactoryBasicInfo
        {
            LARGE_INTEGER timeout{};
            LARGE_INTEGER retryTimeout{};
            LARGE_INTEGER idleTimeout{};
            std::uint8_t paused{};
            std::uint8_t timerSet{};
            std::uint8_t queuedToExWorker{};
            std::uint8_t mayCreate{};
            std::uint8_t createInProgress{};
            std::uint8_t insertedIntoQueue{};
            std::uint8_t shutdown{};
            std::uint32_t bindingCount{};
            std::uint32_t threadMinimum{};
            std::uint32_t threadMaximum{};
            std::uint32_t pendingWorkerCount{};
            std::uint32_t waitingWorkerCount{};
            std::uint32_t totalWorkerCount{};
            std::uint32_t releaseCount{};
            std::int64_t infiniteWaitGoal{};
            void* startRoutine{ nullptr };
            void* startParameter{ nullptr };
            void* processId{ nullptr };
            NT::SizeT stackReserve{};
            NT::SizeT stackCommit{};
            NT::NtStatus lastThreadCreationStatus{};
        };
        LocalWorkerFactoryBasicInfo wfBasic{};
        std::uint32_t actualLen = 0U;
        ExpectNtOk(
            NT::InvokeNtQueryInformationWorkerFactory(
                hWf.Get(), NT::WorkerFactoryInfoClass::WorkerFactoryBasicInformation,
                &wfBasic, static_cast<std::uint32_t>(sizeof(wfBasic)), &actualLen),
            "NtQueryInformationWorkerFactory_basic");
        EXPECT_GT(actualLen, 0U);
        EXPECT_EQ(wfBasic.startRoutine, startRoutine);

        ExpectNtOk(
            NT::InvokeNtQueryInformationWorkerFactory(
                hWf.Get(), NT::WorkerFactoryInfoClass::WorkerFactoryBasicInformation,
                &wfBasic, static_cast<std::uint32_t>(sizeof(wfBasic)), nullptr),
            "NtQueryInformationWorkerFactory_opt_retlen");

        ExpectNtErr(
            NT::InvokeNtQueryInformationWorkerFactory(
                badH, NT::WorkerFactoryInfoClass::WorkerFactoryBasicInformation,
                &wfBasic, static_cast<std::uint32_t>(sizeof(wfBasic)), &actualLen),
            "NtQueryInformationWorkerFactory_bad_handle");

        // NtSetInformationWorkerFactory: positive WorkerFactoryThreadMinimum (0U) & WorkerFactoryThreadMaximum (1U) + negative
        std::uint32_t minThreads = 0U;
        ExpectNtOk(
            NT::InvokeNtSetInformationWorkerFactory(
                hWf.Get(), NT::WorkerFactoryInfoClass::WorkerFactoryThreadMinimum,
                &minThreads, static_cast<std::uint32_t>(sizeof(minThreads))),
            "NtSetInformationWorkerFactory_thread_min");
        std::uint32_t maxThreads = 1U;
        ExpectNtOk(
            NT::InvokeNtSetInformationWorkerFactory(
                hWf.Get(), NT::WorkerFactoryInfoClass::WorkerFactoryThreadMaximum,
                &maxThreads, static_cast<std::uint32_t>(sizeof(maxThreads))),
            "NtSetInformationWorkerFactory_thread_max");
        ExpectNtErr(
            NT::InvokeNtSetInformationWorkerFactory(
                badH, NT::WorkerFactoryInfoClass::WorkerFactoryThreadMinimum,
                &minThreads, static_cast<std::uint32_t>(sizeof(minThreads))),
            "NtSetInformationWorkerFactory_bad_handle");
    }

    // NtOpenEventPair / NtAcquireCrossVmMutant / NtCreateJobSet: negative boundaries
    {
        Fix::UniqueNtHandle hEp;
        wchar_t noEp[] = L"\\BaseNamedObjects\\CbNtNoSuchEventPair_999";
        NT::UnicodeString noEpUs = NT::MakeUnicodeString(noEp);
        NT::ObjectAttributes epOa = NT::MakeObjectAttributes(&noEpUs, NT::ObjectAttributeFlags::CaseInsensitive);
        ExpectNtErr(NT::InvokeNtOpenEventPair(hEp.Put(), 0U, nullptr), "NtOpenEventPair_null_boundary");
        ExpectNtErr(NT::InvokeNtOpenEventPair(hEp.Put(), STANDARD_RIGHTS_READ, &epOa), "NtOpenEventPair_missing_boundary");

        LARGE_INTEGER timeout{};
        ExpectNtErr(NT::InvokeNtAcquireCrossVmMutant(badH, nullptr), "NtAcquireCrossVmMutant_bad_handle");
        ExpectNtErr(NT::InvokeNtAcquireCrossVmMutant(nullptr, &timeout), "NtAcquireCrossVmMutant_null_handle");

        std::array<std::uint8_t, 32> jobSetBuf{};
        ExpectNtErr(NT::InvokeNtCreateJobSet(0U, nullptr, 0U), "NtCreateJobSet_zero_boundary");
        ExpectNtErr(NT::InvokeNtCreateJobSet(1U, jobSetBuf.data(), 1U), "NtCreateJobSet_unsupported_boundary");
    }
}

// ============================================================================
// 4. Security, Token, Signing, SystemInfo, Atom, Profile, and Trace Syscalls
// ============================================================================

TEST(Func_Raii_NtDll_Syscalls_Nt, SecurityTokenSigningAndApphelp)
{
    const NT::NtHandle badH = BogusNtHandle();
    Fix::ScopedProcessToken procTok(TOKEN_QUERY | TOKEN_DUPLICATE);
    ASSERT_TRUE(procTok.Valid());

    // NtQuerySecurityAttributesToken: real two-phase buffer sizing on process token + negative
    {
        std::uint32_t retLen = 0U;
        ExpectNtErr(
            NT::InvokeNtQuerySecurityAttributesToken(procTok.Get(), nullptr, 0U, nullptr, 0U, &retLen),
            "NtQuerySecurityAttributesToken_size_query");
        EXPECT_GT(retLen, 0U);

        std::vector<std::uint8_t> attrBuf(static_cast<std::size_t>(retLen) + 128U, 0U);
        std::uint32_t actualLen = 0U;
        ExpectNtOk(
            NT::InvokeNtQuerySecurityAttributesToken(
                procTok.Get(), nullptr, 0U, attrBuf.data(), static_cast<std::uint32_t>(attrBuf.size()), &actualLen),
            "NtQuerySecurityAttributesToken_all_attrs");
        EXPECT_GT(actualLen, 0U);

        ExpectNtErr(
            NT::InvokeNtQuerySecurityAttributesToken(
                badH, nullptr, 0U, attrBuf.data(), static_cast<std::uint32_t>(attrBuf.size()), &actualLen),
            "NtQuerySecurityAttributesToken_bad_handle");
    }

    // NtAccessCheckByTypeResultList / NtAdjustTokenClaimsAndDeviceGroups / NtFilterTokenEx
    {
        Fix::ScopedSecurityDescriptor sd;
        ASSERT_TRUE(sd.Valid());
        GENERIC_MAPPING gm{ FILE_GENERIC_READ, FILE_GENERIC_WRITE, FILE_GENERIC_EXECUTE, FILE_ALL_ACCESS };
        std::array<std::uint8_t, 64> privSet{};
        std::uint32_t privLen = static_cast<std::uint32_t>(privSet.size());
        std::uint32_t granted = 0U;
        NT::NtStatus accStatus = 0;
        ExpectNtErr(
            NT::InvokeNtAccessCheckByTypeResultList(
                nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr),
            "NtAccessCheckByTypeResultList_null_boundary");
        ExpectNtErr(
            NT::InvokeNtAccessCheckByTypeResultList(
                sd.SelfRelativeSd(), nullptr, badH, GENERIC_READ, nullptr, 0U,
                &gm, privSet.data(), &privLen, &granted, &accStatus),
            "NtAccessCheckByTypeResultList_bad_token");

        ExpectNtErr(
            NT::InvokeNtAdjustTokenClaimsAndDeviceGroups(
                nullptr, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U),
            "NtAdjustTokenClaimsAndDeviceGroups_null_boundary");
        ExpectNtErr(
            NT::InvokeNtAdjustTokenClaimsAndDeviceGroups(
                badH, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U),
            "NtAdjustTokenClaimsAndDeviceGroups_bad_handle");

        Fix::UniqueNtHandle filtTok;
        ExpectNtErr(
            NT::InvokeNtFilterTokenEx(
                nullptr, 0U, nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, filtTok.Put()),
            "NtFilterTokenEx_null_boundary");
        ExpectNtErr(
            NT::InvokeNtFilterTokenEx(
                badH, 1U, nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, filtTok.Put()),
            "NtFilterTokenEx_bad_handle");
    }

    // NtQuerySecurityPolicy / NtGetCachedSigningLevel / NtSetCachedSigningLevel / NtSetCachedSigningLevel2 / NtApphelpCacheControl
    {
        wchar_t polStr[] = L"CbNtNoSuchPolicy";
        wchar_t keyStr[] = L"CbNtNoSuchKey";
        wchar_t valStr[] = L"CbNtNoSuchVal";
        NT::UnicodeString polUs = NT::MakeUnicodeString(polStr);
        NT::UnicodeString keyUs = NT::MakeUnicodeString(keyStr);
        NT::UnicodeString valUs = NT::MakeUnicodeString(valStr);
        NT::SecureSettingValueType valType = NT::SecureSettingValueType::SecureSettingValueTypeUnknown;
        std::array<std::uint8_t, 64> valBuf{};
        std::uint32_t valSz = static_cast<std::uint32_t>(valBuf.size());
        ExpectNtErr(
            NT::InvokeNtQuerySecurityPolicy(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),
            "NtQuerySecurityPolicy_null_boundary");
        ExpectNtErr(
            NT::InvokeNtQuerySecurityPolicy(&polUs, &keyUs, &valUs, &valType, valBuf.data(), &valSz),
            "NtQuerySecurityPolicy_missing_boundary");

        std::uint32_t flags = 0U;
        std::uint8_t sigLevel = 0U;
        std::array<std::uint8_t, 64> thumb{};
        std::uint32_t thumbSz = static_cast<std::uint32_t>(thumb.size());
        std::uint32_t thumbAlg = 0U;
        ExpectNtErr(
            NT::InvokeNtGetCachedSigningLevel(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),
            "NtGetCachedSigningLevel_null_boundary");
        ExpectNtErr(
            NT::InvokeNtGetCachedSigningLevel(badH, &flags, &sigLevel, thumb.data(), &thumbSz, &thumbAlg),
            "NtGetCachedSigningLevel_bad_handle");

        NT::NtHandle srcFile = badH;
        ExpectNtErr(
            NT::InvokeNtSetCachedSigningLevel(0U, 0U, nullptr, 0U, nullptr),
            "NtSetCachedSigningLevel_null_boundary");
        ExpectNtErr(
            NT::InvokeNtSetCachedSigningLevel(1U, 1U, &srcFile, 1U, badH),
            "NtSetCachedSigningLevel_bad_handle");

        ExpectNtErr(
            NT::InvokeNtSetCachedSigningLevel2(0U, 0U, nullptr, 0U, nullptr, nullptr),
            "NtSetCachedSigningLevel2_null_boundary");
        ExpectNtErr(
            NT::InvokeNtSetCachedSigningLevel2(1U, 1U, &srcFile, 1U, badH, nullptr),
            "NtSetCachedSigningLevel2_bad_handle");

        std::array<std::uint8_t, 32> apphelpBuf{};
        ExpectNtErr(
            NT::InvokeNtApphelpCacheControl(NT::LockOperation::IoReadAccess, nullptr),
            "NtApphelpCacheControl_null_boundary");
        ExpectNtErr(
            NT::InvokeNtApphelpCacheControl(NT::LockOperation::IoWriteAccess, apphelpBuf.data()),
            "NtApphelpCacheControl_invalid_struct");
    }
}

TEST(Func_Raii_NtDll_Syscalls_Nt, AtomSystemInfoLocaleLicenseProfileAndTrace)
{
    const NT::NtHandle badH = BogusNtHandle();

    // NtAddAtomEx: positive add + cleanup via NtDeleteAtom + negative null/zero
    {
        wchar_t atomName[] = L"CbNtRaiiAtomExTest";
        const NT::SizeT byteLen = (std::char_traits<wchar_t>::length(atomName)) * sizeof(wchar_t);
        wchar_t atomOut = L'\0';
        ExpectNtOk(
            NT::InvokeNtAddAtomEx(atomName, byteLen, &atomOut, 0U),
            "NtAddAtomEx_add_live");
        EXPECT_NE(atomOut, L'\0');
        if (atomOut != L'\0')
        {
            ExpectNtOk(NT::InvokeNtDeleteAtom(static_cast<std::uint16_t>(atomOut)), "NtAddAtomEx_cleanup_delete");
        }

        ExpectNtErr(NT::InvokeNtAddAtomEx(nullptr, 0U, nullptr, 0U), "NtAddAtomEx_null_boundary");
        ExpectNtErr(NT::InvokeNtAddAtomEx(nullptr, 4U, &atomOut, 1U), "NtAddAtomEx_bad_flag_boundary");
    }

    // NtQuerySystemInformationEx: two-phase sizing on LogicalProcessorAndGroupInformation (107) + negative
    {
        std::uint32_t allGroups = 0xFFFFU; // LOGICAL_PROCESSOR_RELATIONSHIP::RelationAll (4 bytes)
        std::uint32_t retLen = 0U;
        ExpectNtErr(
            NT::InvokeNtQuerySystemInformationEx(
                NT::SystemInformationClass::LogicalProcessorAndGroupInformation,
                &allGroups, static_cast<std::uint32_t>(sizeof(allGroups)), nullptr, 0U, &retLen),
            "NtQuerySystemInformationEx_size_query");
        EXPECT_GT(retLen, 0U);

        std::vector<std::uint8_t> sysBuf(static_cast<std::size_t>(retLen) + 256U, 0U);
        std::uint32_t actualLen = 0U;
        ExpectNtOk(
            NT::InvokeNtQuerySystemInformationEx(
                NT::SystemInformationClass::LogicalProcessorAndGroupInformation,
                &allGroups, static_cast<std::uint32_t>(sizeof(allGroups)),
                sysBuf.data(), static_cast<std::uint32_t>(sysBuf.size()), &actualLen),
            "NtQuerySystemInformationEx_logical_proc");
        EXPECT_GT(actualLen, 0U);

        ExpectNtErr(
            NT::InvokeNtQuerySystemInformationEx(
                NT::SystemInformationClass::BasicInformation,
                nullptr, 0U, sysBuf.data(), static_cast<std::uint32_t>(sysBuf.size()), &actualLen),
            "NtQuerySystemInformationEx_invalid_class");
    }

    // NtQueryDefaultLocale / NtQueryDefaultUILanguage / NtQueryLicenseValue / NtQueryAuxiliaryCounterFrequency
    {
        std::uint32_t userLcid = 0U;
        std::uint32_t sysLcid = 0U;
        ExpectNtOk(NT::InvokeNtQueryDefaultLocale(1U, &userLcid), "NtQueryDefaultLocale_user");
        ExpectNtOk(NT::InvokeNtQueryDefaultLocale(0U, &sysLcid), "NtQueryDefaultLocale_system");
        EXPECT_NE(userLcid, 0U);
        EXPECT_NE(sysLcid, 0U);

        std::uint16_t uiLang = 0U;
        ExpectNtOk(NT::InvokeNtQueryDefaultUILanguage(&uiLang), "NtQueryDefaultUILanguage_live");
        EXPECT_NE(uiLang, 0U);
        ExpectNtErr(NT::InvokeNtQueryDefaultUILanguage(nullptr), "NtQueryDefaultUILanguage_null_out");

        wchar_t licName[] = L"Kernel-ProductInfo";
        NT::UnicodeString licUs = NT::MakeUnicodeString(licName);
        std::uint32_t licType = 0U;
        std::uint32_t licReq = 0U;
        ExpectNtErr(
            NT::InvokeNtQueryLicenseValue(&licUs, &licType, nullptr, 0U, &licReq),
            "NtQueryLicenseValue_size_query");
        EXPECT_GE(licReq, 4U);

        std::vector<std::uint8_t> licBuf(static_cast<std::size_t>(licReq) + 16U, 0U);
        std::uint32_t licActual = 0U;
        ExpectNtOk(
            NT::InvokeNtQueryLicenseValue(
                &licUs, &licType, licBuf.data(), static_cast<std::uint32_t>(licBuf.size()), &licActual),
            "NtQueryLicenseValue_product_info");
        EXPECT_GE(licActual, 4U);

        wchar_t badLic[] = L"CbNt-NonExistent-LicenseValue-999";
        NT::UnicodeString badLicUs = NT::MakeUnicodeString(badLic);
        ExpectNtErr(
            NT::InvokeNtQueryLicenseValue(&badLicUs, &licType, licBuf.data(), static_cast<std::uint32_t>(licBuf.size()), &licActual),
            "NtQueryLicenseValue_missing");

        ExpectNtErr(
            NT::InvokeNtQueryAuxiliaryCounterFrequency(nullptr),
            "NtQueryAuxiliaryCounterFrequency_null_out");
    }

    // NtGetNlsSectionPtr / NtMapCMFModule / NtDirectGraphicsCall
    {
        void* ctxData = nullptr;
        void* secPtr = nullptr;
        NT::SizeT secSz = 0U;
        ExpectNtErr(NT::InvokeNtGetNlsSectionPtr(0U, 0U, nullptr, &secPtr, &secSz), "NtGetNlsSectionPtr_type0_boundary");
        ExpectNtErr(NT::InvokeNtGetNlsSectionPtr(0xFFFFU, 0xFFFFU, &ctxData, &secPtr, &secSz), "NtGetNlsSectionPtr_bad_type");

        std::uint32_t cacheIdx = 0U;
        std::uint32_t cacheFlags = 0U;
        std::uint32_t viewSz = 0U;
        void* baseAddr = nullptr;
        ExpectNtErr(NT::InvokeNtMapCMFModule(0U, 0U, &cacheIdx, &cacheFlags, &viewSz, &baseAddr), "NtMapCMFModule_zero_boundary");
        ExpectNtErr(NT::InvokeNtMapCMFModule(0xFFFFU, 1U, &cacheIdx, &cacheFlags, &viewSz, &baseAddr), "NtMapCMFModule_bad_what");

        std::array<std::uint8_t, 32> gfxIn{};
        std::array<std::uint8_t, 32> gfxOut{};
        std::uint32_t gfxRet = 0U;
        ExpectNtErr(NT::InvokeNtDirectGraphicsCall(0U, nullptr, 0U, nullptr, &gfxRet), "NtDirectGraphicsCall_null_boundary");
        ExpectNtErr(NT::InvokeNtDirectGraphicsCall(16U, gfxIn.data(), 16U, gfxOut.data(), &gfxRet), "NtDirectGraphicsCall_stub_boundary");
    }

    // NtQueryIntervalProfile (real positive!) / NtCreateProfile / NtCreateProfileEx / NtTraceControl / NtTraceEvent
    {
        std::uint32_t intervalTime = 0U;
        std::uint32_t intervalAlign = 0U;
        ExpectNtOk(
            NT::InvokeNtQueryIntervalProfile(NT::KProfileSource::ProfileTime, &intervalTime),
            "NtQueryIntervalProfile_time");
        ExpectNtOk(
            NT::InvokeNtQueryIntervalProfile(NT::KProfileSource::ProfileAlignmentFixup, &intervalAlign),
            "NtQueryIntervalProfile_align");
        ExpectNtErr(
            NT::InvokeNtQueryIntervalProfile(NT::KProfileSource::ProfileTime, nullptr),
            "NtQueryIntervalProfile_null_out");

        Fix::UniqueNtHandle hProf;
        std::array<std::uint32_t, 16> profBuf{};
        ExpectNtErr(
            NT::InvokeNtCreateProfile(hProf.Put(), nullptr, nullptr, 0U, 0U, nullptr, 0U, NT::KProfileSource::ProfileTime, 0U),
            "NtCreateProfile_null_boundary");
        ExpectNtErr(
            NT::InvokeNtCreateProfile(hProf.Put(), badH, nullptr, 4096U, 2U, profBuf.data(), static_cast<std::uint32_t>(sizeof(profBuf)), NT::KProfileSource::ProfileAlignmentFixup, 1U),
            "NtCreateProfile_bad_handle");

        std::array<std::uint8_t, 16> grpAff{};
        ExpectNtErr(
            NT::InvokeNtCreateProfileEx(hProf.Put(), nullptr, nullptr, 0U, 0U, nullptr, 0U, NT::KProfileSource::ProfileTime, 0U, nullptr),
            "NtCreateProfileEx_null_boundary");
        ExpectNtErr(
            NT::InvokeNtCreateProfileEx(hProf.Put(), badH, nullptr, 4096U, 2U, profBuf.data(), static_cast<std::uint32_t>(sizeof(profBuf)), NT::KProfileSource::ProfileAlignmentFixup, 1U, grpAff.data()),
            "NtCreateProfileEx_bad_handle");

        std::array<std::uint8_t, 32> trIn{};
        std::array<std::uint8_t, 32> trOut{};
        std::uint32_t trRet = 0U;
        ExpectNtErr(
            NT::InvokeNtTraceControl(NT::TraceInformationClass::TraceIdClass, trIn.data(), 0U, trOut.data(), 0U, &trRet),
            "NtTraceControl_id_zero");
        ExpectNtErr(
            NT::InvokeNtTraceControl(NT::TraceInformationClass::TraceHandleClass, trIn.data(), 16U, trOut.data(), 16U, &trRet),
            "NtTraceControl_handle_invalid");

        ExpectNtErr(
            NT::InvokeNtTraceEvent(badH, 0U, 0U, nullptr),
            "NtTraceEvent_bad_handle_zero");
        ExpectNtErr(
            NT::InvokeNtTraceEvent(badH, 1U, 16U, trIn.data()),
            "NtTraceEvent_bad_handle_flag1");
    }
}

} // namespace
} // namespace CbNt::Native::Tests
