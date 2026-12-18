/// @file FuncRaii_NtDll_Syscalls_Zw.cpp
/// @brief Strongly-typed C++23 RAII functional tests for ntdll.dll Zw* system call twins
///        (Process, Thread, Memory, Section, File, Directory, Volume, IoRing, Registry,
///        Object, Sync, Job, IOCP, KTM Transaction/RM/Enlistment, ALPC, WorkerFactory,
///        Security, Signing, Atom, SystemInfo, Time, Profile, and Trace).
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

inline void __stdcall ZwWorkerFactoryNoopStart(void*) noexcept {}

// ============================================================================
// 1. Process, Thread, Memory, VirtualMemory, and Section Zw* Syscalls
// ============================================================================

TEST(Func_Raii_NtDll_Syscalls_Zw, ProcessThreadExecutionAndMemorySyscalls)
{
    const NT::NtHandle curProc = CurrentProcessHandle();
    const NT::NtHandle curThread = CurrentThreadHandle();
    const NT::NtHandle badH = BogusNtHandle();

    // ZwQueryInformationProcess: two-phase sizing + ProcessTimes + optional returnLength + negative
    {
        std::uint32_t retLen = 0U;
        ExpectNtErr(
            NT::InvokeZwQueryInformationProcess(
                curProc, NT::ProcessInfoClass::ProcessImageFileName, nullptr, 0U, &retLen),
            "ZwQueryInformationProcess_size_query");
        EXPECT_GT(retLen, 0U);

        std::vector<std::uint8_t> infoBuf(static_cast<std::size_t>(retLen) + 64U, 0U);
        std::uint32_t actualLen = 0U;
        ExpectNtOk(
            NT::InvokeZwQueryInformationProcess(
                curProc, NT::ProcessInfoClass::ProcessImageFileName,
                infoBuf.data(), static_cast<std::uint32_t>(infoBuf.size()), &actualLen),
            "ZwQueryInformationProcess_image_name");
        EXPECT_GT(actualLen, 0U);

        alignas(8) std::array<LARGE_INTEGER, 4> procTimes{};
        ExpectNtOk(
            NT::InvokeZwQueryInformationProcess(
                curProc, NT::ProcessInfoClass::ProcessTimes,
                procTimes.data(), static_cast<std::uint32_t>(sizeof(procTimes)), nullptr),
            "ZwQueryInformationProcess_times_opt_retlen");
        EXPECT_GT(procTimes[0].QuadPart, 0LL);

        ExpectNtErr(
            NT::InvokeZwQueryInformationProcess(
                badH, NT::ProcessInfoClass::ProcessTimes,
                procTimes.data(), static_cast<std::uint32_t>(sizeof(procTimes)), &actualLen),
            "ZwQueryInformationProcess_bad_handle");
    }

    // ZwQueryInformationThread: exact-size fixed struct + ThreadTimes + optional returnLength + negative
    {
        std::uint32_t retLen = 0U;
        ExpectNtErr(
            NT::InvokeZwQueryInformationThread(
                curThread, NT::ThreadInfoClass::ThreadBasicInformation, nullptr, 0U, &retLen),
            "ZwQueryInformationThread_size_query");

        NT::ThreadBasicInformation tbi{};
        std::uint32_t actualLen = 0U;
        ExpectNtOk(
            NT::InvokeZwQueryInformationThread(
                curThread, NT::ThreadInfoClass::ThreadBasicInformation,
                &tbi, static_cast<std::uint32_t>(sizeof(tbi)), &actualLen),
            "ZwQueryInformationThread_basic");
        EXPECT_EQ(actualLen, static_cast<std::uint32_t>(sizeof(tbi)));
        EXPECT_NE(tbi.tebBaseAddress, nullptr);

        alignas(8) std::array<LARGE_INTEGER, 4> threadTimes{};
        ExpectNtOk(
            NT::InvokeZwQueryInformationThread(
                curThread, NT::ThreadInfoClass::ThreadTimes,
                threadTimes.data(), static_cast<std::uint32_t>(sizeof(threadTimes)), nullptr),
            "ZwQueryInformationThread_times_opt_retlen");
        EXPECT_GT(threadTimes[0].QuadPart, 0LL);

        ExpectNtErr(
            NT::InvokeZwQueryInformationThread(
                badH, NT::ThreadInfoClass::ThreadTimes,
                threadTimes.data(), static_cast<std::uint32_t>(sizeof(threadTimes)), &actualLen),
            "ZwQueryInformationThread_bad_handle");
    }

    // ZwSetThreadExecutionState + ZwSetLdtEntries
    {
        constexpr std::uint32_t kEsContinuous = 0x80000000U;
        std::uint32_t prevState = 0U;
        ExpectNtOk(NT::InvokeZwSetThreadExecutionState(kEsContinuous, &prevState), "ZwSetThreadExecutionState_continuous");
        std::uint32_t restoredState = 0U;
        ExpectNtOk(NT::InvokeZwSetThreadExecutionState(prevState | kEsContinuous, &restoredState), "ZwSetThreadExecutionState_restore");
        ExpectNtErr(NT::InvokeZwSetThreadExecutionState(0x7FFFFFFFU, &prevState), "ZwSetThreadExecutionState_bad_flags");

        ExpectNtErr(NT::InvokeZwSetLdtEntries(0U, 0U, 0U, 0U, 0U, 0U), "ZwSetLdtEntries_zero_boundary");
        ExpectNtErr(NT::InvokeZwSetLdtEntries(0x10U, 1U, 1U, 0x18U, 2U, 2U), "ZwSetLdtEntries_nonzero_boundary");
    }

    // ZwCreateProcess / ZwCreateProcessEx / ZwCreateThread: negative boundaries
    {
        Fix::UniqueNtHandle hProc;
        NT::ObjectAttributes oa = NT::MakeObjectAttributes(nullptr);
        ExpectNtErr(NT::InvokeZwCreateProcess(hProc.Put(), 0U, nullptr, nullptr, 0U, nullptr, nullptr, nullptr), "ZwCreateProcess_null_boundary");
        ExpectNtErr(NT::InvokeZwCreateProcess(hProc.Put(), PROCESS_ALL_ACCESS, &oa, badH, 1U, badH, nullptr, nullptr), "ZwCreateProcess_bad_handle");

        ExpectNtErr(NT::InvokeZwCreateProcessEx(hProc.Put(), 0U, nullptr, nullptr, 0U, nullptr, nullptr, nullptr, 0U), "ZwCreateProcessEx_null_boundary");
        ExpectNtErr(NT::InvokeZwCreateProcessEx(hProc.Put(), PROCESS_ALL_ACCESS, &oa, badH, 1U, badH, nullptr, nullptr, 0U), "ZwCreateProcessEx_bad_handle");

        Fix::UniqueNtHandle hThr;
        NT::ClientId cid{};
        alignas(16) std::array<std::uint8_t, 128> dummyCtx{};
        alignas(8) std::array<std::uint8_t, 64> dummyTeb{};
        ExpectNtErr(NT::InvokeZwCreateThread(hThr.Put(), 0U, nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "ZwCreateThread_null_boundary");
        ExpectNtErr(NT::InvokeZwCreateThread(hThr.Put(), THREAD_ALL_ACCESS, &oa, badH, &cid, dummyCtx.data(), dummyTeb.data(), 1U), "ZwCreateThread_bad_handle");
    }

    // ZwCreateSection / ZwCreateSectionEx / ZwQuerySection
    {
        LARGE_INTEGER maxSz{};
        maxSz.QuadPart = 4096LL;
        NT::ObjectAttributes oa = NT::MakeObjectAttributes(nullptr);
        Fix::UniqueNtHandle hSec;
        ExpectNtOk(
            NT::InvokeZwCreateSection(hSec.Put(), SECTION_ALL_ACCESS, &oa, &maxSz, PAGE_READWRITE, SEC_COMMIT, nullptr),
            "ZwCreateSection_pagefile_commit");
        ASSERT_TRUE(static_cast<bool>(hSec));

        NT::SizeT secRetLen = 0U;
        ExpectNtErr(
            NT::InvokeZwQuerySection(hSec.Get(), NT::SectionInformationClass::SectionBasicInformation, nullptr, 0U, &secRetLen),
            "ZwQuerySection_size_query");
        std::vector<std::uint8_t> secBuf(64U, 0U);
        ExpectNtOk(
            NT::InvokeZwQuerySection(hSec.Get(), NT::SectionInformationClass::SectionBasicInformation, secBuf.data(), secBuf.size(), &secRetLen),
            "ZwQuerySection_basic_info");
        EXPECT_GT(secRetLen, 0U);
        ExpectNtErr(
            NT::InvokeZwQuerySection(badH, NT::SectionInformationClass::SectionBasicInformation, secBuf.data(), secBuf.size(), &secRetLen),
            "ZwQuerySection_bad_handle");

        Fix::UniqueNtHandle hSecEx1;
        ExpectNtOk(
            NT::InvokeZwCreateSectionEx(hSecEx1.Put(), SECTION_ALL_ACCESS, &oa, &maxSz, PAGE_READWRITE, SEC_COMMIT, nullptr, nullptr, 0U),
            "ZwCreateSectionEx_commit");
        Fix::UniqueNtHandle hSecEx2;
        ExpectNtOk(
            NT::InvokeZwCreateSectionEx(hSecEx2.Put(), SECTION_MAP_READ, nullptr, &maxSz, PAGE_READWRITE, SEC_RESERVE, nullptr, nullptr, 0U),
            "ZwCreateSectionEx_reserve");
        Fix::UniqueNtHandle hSecExBad;
        ExpectNtErr(
            NT::InvokeZwCreateSectionEx(hSecExBad.Put(), 0U, nullptr, nullptr, 0U, 0U, nullptr, nullptr, 0U),
            "ZwCreateSectionEx_zero_boundary");
    }

    // ZwQueryVirtualMemory / ZwLockVirtualMemory / ZwUnlockVirtualMemory / ZwSetInformationVirtualMemory / ZwAreMappedFilesTheSame / AWE
    {
        Fix::ScopedVirtualBuffer vbuf(4096U, PAGE_READWRITE);
        ASSERT_TRUE(vbuf.Valid());

        NT::SizeT vmRetLen = 0U;
        MEMORY_BASIC_INFORMATION mbi{};
        ExpectNtOk(
            NT::InvokeZwQueryVirtualMemory(
                curProc, vbuf.Data(), NT::MemoryInformationClass::MemoryBasicInformation,
                &mbi, sizeof(mbi), &vmRetLen),
            "ZwQueryVirtualMemory_basic");
        EXPECT_EQ(vmRetLen, sizeof(mbi));
        EXPECT_EQ(mbi.BaseAddress, vbuf.Data());
        ExpectNtErr(
            NT::InvokeZwQueryVirtualMemory(
                badH, vbuf.Data(), NT::MemoryInformationClass::MemoryBasicInformation,
                &mbi, sizeof(mbi), &vmRetLen),
            "ZwQueryVirtualMemory_bad_handle");

        void* lockBase = vbuf.Data();
        NT::SizeT lockSz = 4096U;
        ExpectNtOk(NT::InvokeZwLockVirtualMemory(curProc, &lockBase, &lockSz, 1U), "ZwLockVirtualMemory_live");
        ExpectNtOk(NT::InvokeZwUnlockVirtualMemory(curProc, &lockBase, &lockSz, 1U), "ZwUnlockVirtualMemory_live");
        ExpectNtErr(NT::InvokeZwLockVirtualMemory(badH, &lockBase, &lockSz, 1U), "ZwLockVirtualMemory_bad_handle");
        ExpectNtErr(NT::InvokeZwUnlockVirtualMemory(badH, &lockBase, &lockSz, 1U), "ZwUnlockVirtualMemory_bad_handle");

        struct MemRangeEntry
        {
            void* VirtualAddress;
            NT::SizeT NumberOfBytes;
        };
        MemRangeEntry range{ vbuf.Data(), 4096U };
        std::uint32_t prefetchFlags = 0U;
        ExpectNtOk(
            NT::InvokeZwSetInformationVirtualMemory(
                curProc, NT::VirtualMemoryInformationClass::VmPrefetchInformation,
                1U, &range, &prefetchFlags, static_cast<std::uint32_t>(sizeof(prefetchFlags))),
            "ZwSetInformationVirtualMemory_prefetch");
        ExpectNtErr(
            NT::InvokeZwSetInformationVirtualMemory(
                badH, NT::VirtualMemoryInformationClass::VmPrefetchInformation, 1U, &range, nullptr, 0U),
            "ZwSetInformationVirtualMemory_bad_handle");

        void* const ntdllBase = static_cast<void*>(::GetModuleHandleW(L"ntdll.dll"));
        void* const k32Base = static_cast<void*>(::GetModuleHandleW(L"kernel32.dll"));
        ASSERT_NE(ntdllBase, nullptr);
        ASSERT_NE(k32Base, nullptr);
        ExpectNtOk(NT::InvokeZwAreMappedFilesTheSame(ntdllBase, ntdllBase), "ZwAreMappedFilesTheSame_same_ntdll");
        ExpectNtErr(NT::InvokeZwAreMappedFilesTheSame(ntdllBase, k32Base), "ZwAreMappedFilesTheSame_diff_modules");

        std::uint64_t pageCount = 0ULL;
        void* extPtr = nullptr;
        std::uint64_t pfnBuf = 0ULL;
        ExpectNtErr(NT::InvokeZwAllocateUserPhysicalPagesEx(badH, &pageCount, &extPtr, &pfnBuf, 0U), "ZwAllocateUserPhysicalPagesEx_bad_handle");
        ExpectNtErr(NT::InvokeZwAllocateUserPhysicalPagesEx(curProc, nullptr, nullptr, nullptr, 1U), "ZwAllocateUserPhysicalPagesEx_null_out");

        NT::ULongPtr pfnEntry = 0U;
        ExpectNtErr(NT::InvokeZwMapUserPhysicalPages(nullptr, 0U, nullptr), "ZwMapUserPhysicalPages_null_boundary");
        ExpectNtErr(NT::InvokeZwMapUserPhysicalPages(nullptr, 1U, &pfnEntry), "ZwMapUserPhysicalPages_bad_va");
    }
}

// ============================================================================
// 2. File, Directory, Volume, IoRing, Registry, and Object Zw* Syscalls
// ============================================================================

TEST(Func_Raii_NtDll_Syscalls_Zw, FileDirectoryVolumeIoRingRegistryAndObject)
{
    const NT::NtHandle badH = BogusNtHandle();
    Fix::ScopedTempDir tempDir(L"cbnt_raii_zwio");
    ASSERT_TRUE(tempDir.Valid());
    Fix::ScopedTempFile tempFile(tempDir, L"zw_raii.txt", "CBNT Zw RAII Payload");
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

    Fix::ScopedWinHandle fileHandle = tempFile.OpenReadWrite();
    ASSERT_TRUE(fileHandle.Valid());

    // ZwQueryInformationFile / ZwSetInformationFile
    {
        NT::IoStatusBlock iosb{};
        std::vector<std::uint8_t> infoBuf(64U, 0U);
        ExpectNtOk(
            NT::InvokeZwQueryInformationFile(
                fileHandle.Get(), &iosb, infoBuf.data(), 40U, NT::FileInformationClass::FileBasicInformation),
            "ZwQueryInformationFile_basic");
        ExpectNtOk(
            NT::InvokeZwQueryInformationFile(
                fileHandle.Get(), &iosb, infoBuf.data(), 24U, NT::FileInformationClass::FileStandardInformation),
            "ZwQueryInformationFile_standard");
        ExpectNtErr(
            NT::InvokeZwQueryInformationFile(
                badH, &iosb, infoBuf.data(), 40U, NT::FileInformationClass::FileBasicInformation),
            "ZwQueryInformationFile_bad_handle");

        // ZwSetInformationFile: FilePositionInformation (14U) = LARGE_INTEGER offset 0
        LARGE_INTEGER pos{};
        pos.QuadPart = 0LL;
        ExpectNtOk(
            NT::InvokeZwSetInformationFile(
                fileHandle.Get(), &iosb, &pos, static_cast<std::uint32_t>(sizeof(pos)),
                NT::FileInformationClass::FilePositionInformation),
            "ZwSetInformationFile_position");
        ExpectNtErr(
            NT::InvokeZwSetInformationFile(
                badH, &iosb, &pos, static_cast<std::uint32_t>(sizeof(pos)),
                NT::FileInformationClass::FilePositionInformation),
            "ZwSetInformationFile_bad_handle");
    }

    // ZwQueryDirectoryFile / ZwQueryDirectoryFileEx
    {
        NT::IoStatusBlock iosb{};
        std::array<std::uint8_t, 4> tinyBuf{};
        ExpectNtErr(
            NT::InvokeZwQueryDirectoryFile(
                dirHandle.Get(), nullptr, nullptr, nullptr, &iosb,
                tinyBuf.data(), static_cast<std::uint32_t>(tinyBuf.size()),
                NT::FileInformationClass::FileDirectoryInformation, 1U, nullptr, 1U),
            "ZwQueryDirectoryFile_small_buf");

        std::vector<std::uint8_t> dirBuf(4096U, 0U);
        ExpectNtOk(
            NT::InvokeZwQueryDirectoryFile(
                dirHandle.Get(), nullptr, nullptr, nullptr, &iosb,
                dirBuf.data(), static_cast<std::uint32_t>(dirBuf.size()),
                NT::FileInformationClass::FileDirectoryInformation, 1U, nullptr, 1U),
            "ZwQueryDirectoryFile_dir_info");
        EXPECT_GT(iosb.information, 0U);

        wchar_t filterText[] = L"zw_raii.txt";
        NT::UnicodeString filterUs = NT::MakeUnicodeString(filterText);
        ExpectNtOk(
            NT::InvokeZwQueryDirectoryFile(
                dirHandle.Get(), nullptr, nullptr, nullptr, &iosb,
                dirBuf.data(), static_cast<std::uint32_t>(dirBuf.size()),
                NT::FileInformationClass::FileFullDirectoryInformation, 1U, &filterUs, 1U),
            "ZwQueryDirectoryFile_filtered");

        constexpr std::uint32_t kSlRestartSingle = 0x00000003U;
        ExpectNtErr(
            NT::InvokeZwQueryDirectoryFileEx(
                dirHandle.Get(), nullptr, nullptr, nullptr, &iosb,
                tinyBuf.data(), static_cast<std::uint32_t>(tinyBuf.size()),
                NT::FileInformationClass::FileDirectoryInformation, kSlRestartSingle, nullptr),
            "ZwQueryDirectoryFileEx_small_buf");
        ExpectNtOk(
            NT::InvokeZwQueryDirectoryFileEx(
                dirHandle.Get(), nullptr, nullptr, nullptr, &iosb,
                dirBuf.data(), static_cast<std::uint32_t>(dirBuf.size()),
                NT::FileInformationClass::FileDirectoryInformation, kSlRestartSingle, nullptr),
            "ZwQueryDirectoryFileEx_dir_info");
        ExpectNtOk(
            NT::InvokeZwQueryDirectoryFileEx(
                dirHandle.Get(), nullptr, nullptr, nullptr, &iosb,
                dirBuf.data(), static_cast<std::uint32_t>(dirBuf.size()),
                NT::FileInformationClass::FileFullDirectoryInformation, kSlRestartSingle, &filterUs),
            "ZwQueryDirectoryFileEx_filtered");
        ExpectNtErr(
            NT::InvokeZwQueryDirectoryFileEx(
                badH, nullptr, nullptr, nullptr, &iosb,
                dirBuf.data(), static_cast<std::uint32_t>(dirBuf.size()),
                NT::FileInformationClass::FileDirectoryInformation, 0U, nullptr),
            "ZwQueryDirectoryFileEx_bad_handle");
    }

    // ZwQueryVolumeInformationFile / ZwSetVolumeInformationFile / ZwQueryInformationByName / ZwTranslateFilePath
    {
        NT::IoStatusBlock iosb{};
        std::array<std::uint8_t, 4> tinyBuf{};
        ExpectNtErr(
            NT::InvokeZwQueryVolumeInformationFile(
                fileHandle.Get(), &iosb, tinyBuf.data(), static_cast<std::uint32_t>(tinyBuf.size()),
                NT::FsInformationClass::FileFsDeviceInformation),
            "ZwQueryVolumeInformationFile_small_buf");

        std::vector<std::uint8_t> volBuf(256U, 0U);
        ExpectNtOk(
            NT::InvokeZwQueryVolumeInformationFile(
                fileHandle.Get(), &iosb, volBuf.data(), static_cast<std::uint32_t>(volBuf.size()),
                NT::FsInformationClass::FileFsDeviceInformation),
            "ZwQueryVolumeInformationFile_device");
        ExpectNtOk(
            NT::InvokeZwQueryVolumeInformationFile(
                fileHandle.Get(), &iosb, volBuf.data(), static_cast<std::uint32_t>(volBuf.size()),
                NT::FsInformationClass::FileFsAttributeInformation),
            "ZwQueryVolumeInformationFile_attribute");

        ExpectNtErr(
            NT::InvokeZwSetVolumeInformationFile(
                badH, &iosb, volBuf.data(), 16U, NT::FsInformationClass::FileFsLabelInformation),
            "ZwSetVolumeInformationFile_bad_handle");
        ExpectNtErr(
            NT::InvokeZwSetVolumeInformationFile(
                fileHandle.Get(), &iosb, volBuf.data(), 0U, NT::FsInformationClass::FileFsVolumeInformation),
            "ZwSetVolumeInformationFile_readonly_class");

        std::wstring ntPath = tempFile.NtPath();
        NT::UnicodeString pathUs = NT::MakeUnicodeString(ntPath.data(), ntPath.size());
        NT::ObjectAttributes oa = NT::MakeObjectAttributes(&pathUs, NT::ObjectAttributeFlags::CaseInsensitive);
        alignas(8) std::array<std::uint32_t, 4> iosbWords{};
        std::vector<std::uint8_t> statBuf(128U, 0U);
        ExpectNtOk(
            NT::InvokeZwQueryInformationByName(
                &oa, iosbWords.data(), statBuf.data(), static_cast<std::uint32_t>(statBuf.size()),
                NT::FileInformationClass::FileStatInformation),
            "ZwQueryInformationByName_stat_info");
        ExpectNtErr(
            NT::InvokeZwQueryInformationByName(
                &oa, iosbWords.data(), tinyBuf.data(), static_cast<std::uint32_t>(tinyBuf.size()),
                NT::FileInformationClass::FileStatInformation),
            "ZwQueryInformationByName_small_buf");

        std::uint32_t outLen = 0U;
        ExpectNtErr(NT::InvokeZwTranslateFilePath(nullptr, 0U, nullptr, &outLen), "ZwTranslateFilePath_null_boundary");
        ExpectNtErr(NT::InvokeZwTranslateFilePath(volBuf.data(), 16U, statBuf.data(), &outLen), "ZwTranslateFilePath_bad_struct");
    }

    // ZwQueryIoRingCapabilities (positive!) / ZwCreateIoRing / ZwSetInformationIoRing
    {
        std::vector<std::uint8_t> capBuf(256U, 0U);
        ExpectNtErr(NT::InvokeZwQueryIoRingCapabilities(0U, capBuf.data()), "ZwQueryIoRingCapabilities_size_query");
        ExpectNtOk(
            NT::InvokeZwQueryIoRingCapabilities(static_cast<std::uint32_t>(capBuf.size()), capBuf.data()),
            "ZwQueryIoRingCapabilities_live");

        Fix::UniqueNtHandle hRing;
        std::array<std::uint8_t, 64> ringIn{};
        std::array<std::uint8_t, 64> ringOut{};
        ExpectNtErr(NT::InvokeZwCreateIoRing(hRing.Put(), 0U, nullptr, 0U, nullptr), "ZwCreateIoRing_null_boundary");
        ExpectNtErr(NT::InvokeZwCreateIoRing(hRing.Put(), 1U, ringIn.data(), static_cast<std::uint32_t>(ringOut.size()), ringOut.data()), "ZwCreateIoRing_invalid_params");

        ExpectNtErr(NT::InvokeZwSetInformationIoRing(badH, 0U, 0U, nullptr), "ZwSetInformationIoRing_bad_cls0");
        ExpectNtErr(NT::InvokeZwSetInformationIoRing(badH, 1U, static_cast<std::uint32_t>(ringOut.size()), ringOut.data()), "ZwSetInformationIoRing_bad_cls1");
    }

    // ZwOpenKeyEx / ZwSetInformationKey / ZwCreateRegistryTransaction / ZwGetMUIRegistryInfo / ZwSetInformationObject
    {
        Fix::ScopedVolatileRegKey regKey(L"raii_zwreg");
        ASSERT_TRUE(regKey.Valid());
        wchar_t emptySub[] = L"";
        NT::UnicodeString emptyUs = NT::MakeUnicodeString(emptySub);
        NT::ObjectAttributes oa = NT::MakeObjectAttributes(
            &emptyUs, NT::ObjectAttributeFlags::CaseInsensitive, static_cast<NT::NtHandle>(regKey.Get()));

        Fix::UniqueNtHandle hKey1;
        ExpectNtOk(NT::InvokeZwOpenKeyEx(hKey1.Put(), KEY_READ, &oa, 0U), "ZwOpenKeyEx_standard");
        Fix::UniqueNtHandle hKey2;
        ExpectNtOk(NT::InvokeZwOpenKeyEx(hKey2.Put(), KEY_READ, &oa, REG_OPTION_OPEN_LINK), "ZwOpenKeyEx_open_link");
        ExpectNtErr(NT::InvokeZwOpenKeyEx(hKey2.Put(), 0U, nullptr, 0U), "ZwOpenKeyEx_null_oa");

        FILETIME ft{};
        ::GetSystemTimeAsFileTime(&ft);
        LARGE_INTEGER writeTime{};
        writeTime.LowPart = ft.dwLowDateTime;
        writeTime.HighPart = static_cast<LONG>(ft.dwHighDateTime);
        ExpectNtOk(
            NT::InvokeZwSetInformationKey(
                static_cast<NT::NtHandle>(regKey.Get()), NT::KeySetInformationClass::KeyWriteTimeInformation,
                &writeTime, static_cast<std::uint32_t>(sizeof(writeTime))),
            "ZwSetInformationKey_write_time");
        ExpectNtErr(
            NT::InvokeZwSetInformationKey(
                badH, NT::KeySetInformationClass::KeyWriteTimeInformation,
                &writeTime, static_cast<std::uint32_t>(sizeof(writeTime))),
            "ZwSetInformationKey_bad_handle");

        NT::ObjectAttributes anonOa = NT::MakeObjectAttributes(nullptr);
        Fix::UniqueNtHandle hRegTx;
        ExpectNtOk(
            NT::InvokeZwCreateRegistryTransaction(hRegTx.Put(), GENERIC_ALL, &anonOa, 0U),
            "ZwCreateRegistryTransaction_anon");
        EXPECT_TRUE(static_cast<bool>(hRegTx));
        Fix::UniqueNtHandle hRegTxBad;
        ExpectNtErr(
            NT::InvokeZwCreateRegistryTransaction(hRegTxBad.Put(), GENERIC_ALL, &anonOa, 0xFFFFU),
            "ZwCreateRegistryTransaction_bad_options");

        std::uint32_t muiSz = 0U;
        std::vector<std::uint8_t> muiBuf(256U, 0U);
        ExpectNtErr(NT::InvokeZwGetMUIRegistryInfo(0U, &muiSz, muiBuf.data()), "ZwGetMUIRegistryInfo_flag0");
        ExpectNtErr(NT::InvokeZwGetMUIRegistryInfo(1U, &muiSz, muiBuf.data()), "ZwGetMUIRegistryInfo_flag1");

        Fix::ScopedSyncEvent ev(true, false);
        ASSERT_TRUE(ev.Valid());
        std::array<std::uint8_t, 2> handleFlags{ 0U, 0U };
        ExpectNtOk(
            NT::InvokeZwSetInformationObject(
                ev.Get(), NT::ObjectInformationClass::ObjectHandleFlagInformation,
                handleFlags.data(), static_cast<std::uint32_t>(handleFlags.size())),
            "ZwSetInformationObject_handle_flags");
        ExpectNtErr(
            NT::InvokeZwSetInformationObject(
                badH, NT::ObjectInformationClass::ObjectHandleFlagInformation,
                handleFlags.data(), static_cast<std::uint32_t>(handleFlags.size())),
            "ZwSetInformationObject_bad_handle");
    }
}

// ============================================================================
// 3. Sync, IOCP, Job, KTM, ALPC, and WorkerFactory Zw* Syscalls
// ============================================================================

TEST(Func_Raii_NtDll_Syscalls_Zw, SyncJobIocpKtmAlpcAndWorkerFactory)
{
    const NT::NtHandle curProc = CurrentProcessHandle();
    const NT::NtHandle badH = BogusNtHandle();
    NT::ObjectAttributes anonOa = NT::MakeObjectAttributes(nullptr);

    // ZwQueryEvent / ZwQueryMutant / ZwQuerySemaphore / ZwReleaseSemaphore / ZwQueryIoCompletion / ZwQueryInformationJobObject
    {
        Fix::ScopedSyncEvent ev(true, true);
        ASSERT_TRUE(ev.Valid());
        NT::EventBasicInformation evInfo{};
        std::uint32_t retLen = 0U;
        ExpectNtOk(
            NT::InvokeZwQueryEvent(ev.Get(), NT::EventInformationClass::EventBasicInformation, &evInfo, static_cast<std::uint32_t>(sizeof(evInfo)), &retLen),
            "ZwQueryEvent_basic");
        EXPECT_EQ(retLen, static_cast<std::uint32_t>(sizeof(evInfo)));
        ExpectNtErr(
            NT::InvokeZwQueryEvent(badH, NT::EventInformationClass::EventBasicInformation, &evInfo, static_cast<std::uint32_t>(sizeof(evInfo)), &retLen),
            "ZwQueryEvent_bad_handle");

        Fix::ScopedSyncMutex mtx(false);
        ASSERT_TRUE(mtx.Valid());
        NT::MutantBasicInformation mtxInfo{};
        ExpectNtOk(
            NT::InvokeZwQueryMutant(mtx.Get(), NT::MutantInformationClass::MutantBasicInformation, &mtxInfo, static_cast<std::uint32_t>(sizeof(mtxInfo)), &retLen),
            "ZwQueryMutant_basic");
        ExpectNtErr(
            NT::InvokeZwQueryMutant(badH, NT::MutantInformationClass::MutantBasicInformation, &mtxInfo, static_cast<std::uint32_t>(sizeof(mtxInfo)), &retLen),
            "ZwQueryMutant_bad_handle");

        Fix::ScopedSyncSemaphore sem(1, 4);
        ASSERT_TRUE(sem.Valid());
        NT::SemaphoreBasicInformation semInfo{};
        ExpectNtOk(
            NT::InvokeZwQuerySemaphore(sem.Get(), NT::SemaphoreInformationClass::SemaphoreBasicInformation, &semInfo, static_cast<std::uint32_t>(sizeof(semInfo)), &retLen),
            "ZwQuerySemaphore_basic");
        std::int32_t prevCnt = -1;
        ExpectNtOk(NT::InvokeZwReleaseSemaphore(sem.Get(), 1, &prevCnt), "ZwReleaseSemaphore_live");
        EXPECT_EQ(prevCnt, 1);
        ExpectNtErr(NT::InvokeZwReleaseSemaphore(badH, 1, &prevCnt), "ZwReleaseSemaphore_bad_handle");

        Fix::ScopedIoCompletionPort iocp(1U);
        ASSERT_TRUE(iocp.Valid());
        NT::IoCompletionBasicInformation iocpInfo{};
        ExpectNtOk(
            NT::InvokeZwQueryIoCompletion(iocp.Get(), NT::IoCompletionInformationClass::IoCompletionBasicInformation, &iocpInfo, static_cast<std::uint32_t>(sizeof(iocpInfo)), &retLen),
            "ZwQueryIoCompletion_basic");
        ExpectNtErr(
            NT::InvokeZwQueryIoCompletion(badH, NT::IoCompletionInformationClass::IoCompletionBasicInformation, &iocpInfo, static_cast<std::uint32_t>(sizeof(iocpInfo)), &retLen),
            "ZwQueryIoCompletion_bad_handle");

        Fix::ScopedJobObject job;
        ASSERT_TRUE(job.Valid());
        std::vector<std::uint8_t> jobBuf(128U, 0U);
        ExpectNtOk(
            NT::InvokeZwQueryInformationJobObject(
                job.Get(), NT::JobObjectInformationClass::JobObjectBasicAccountingInformation,
                jobBuf.data(), static_cast<std::uint32_t>(sizeof(JOBOBJECT_BASIC_ACCOUNTING_INFORMATION)), &retLen),
            "ZwQueryInformationJobObject_accounting");
        ExpectNtErr(
            NT::InvokeZwQueryInformationJobObject(
                badH, NT::JobObjectInformationClass::JobObjectBasicAccountingInformation,
                jobBuf.data(), static_cast<std::uint32_t>(jobBuf.size()), &retLen),
            "ZwQueryInformationJobObject_bad_handle");
    }

    // ZwCreateEventPair / ZwOpenEventPair / ZwAcquireCrossVmMutant / ZwCreateJobSet
    {
        Fix::UniqueNtHandle hEp;
        ExpectNtErr(NT::InvokeZwCreateEventPair(hEp.Put(), 0x001F0000U, &anonOa), "ZwCreateEventPair_unsupported");
        ExpectNtErr(NT::InvokeZwOpenEventPair(hEp.Put(), 0U, nullptr), "ZwOpenEventPair_null_boundary");
        ExpectNtErr(NT::InvokeZwOpenEventPair(hEp.Put(), STANDARD_RIGHTS_READ, &anonOa), "ZwOpenEventPair_unsupported");

        LARGE_INTEGER to{};
        ExpectNtErr(NT::InvokeZwAcquireCrossVmMutant(badH, nullptr), "ZwAcquireCrossVmMutant_bad_handle");
        ExpectNtErr(NT::InvokeZwAcquireCrossVmMutant(nullptr, &to), "ZwAcquireCrossVmMutant_null_handle");

        std::array<std::uint8_t, 32> jobSet{};
        ExpectNtErr(NT::InvokeZwCreateJobSet(0U, nullptr, 0U), "ZwCreateJobSet_zero_boundary");
        ExpectNtErr(NT::InvokeZwCreateJobSet(1U, jobSet.data(), 1U), "ZwCreateJobSet_unsupported");
    }

    // Full volatile KTM stack for Zw* KTM twins
    {
        Fix::UniqueNtHandle hTm;
        ExpectNtOk(NT::InvokeNtCreateTransactionManager(hTm.Put(), kTmAllAccess, &anonOa, nullptr, kTmVolatile, 0U), "ZwKtm_create_tm");
        ASSERT_TRUE(static_cast<bool>(hTm));
        const auto recTm = NT::InvokeNtRecoverTransactionManager(hTm.Get());
        EXPECT_TRUE(recTm.has_value() && (*recTm == 0 || *recTm == NT::NtStatusCode::RecoveryNotNeeded || *recTm == NT::NtStatusCode::TmVolatile));

        GUID rmGuid{ 0xC1005001U, 0x3301U, 0x4501U, { 0x20U, 0x31U, 0x42U, 0x53U, 0x64U, 0x75U, 0x86U, 0x97U } };
        wchar_t rmDesc[] = L"CbNtRaiiZwRm";
        NT::UnicodeString rmDescUs = NT::MakeUnicodeString(rmDesc);
        Fix::UniqueNtHandle hRm;
        ExpectNtOk(NT::InvokeNtCreateResourceManager(hRm.Put(), kRmAllAccess, hTm.Get(), &rmGuid, &anonOa, kRmVolatile, &rmDescUs), "ZwKtm_create_rm");
        ASSERT_TRUE(static_cast<bool>(hRm));
        const auto recRm = NT::InvokeNtRecoverResourceManager(hRm.Get());
        EXPECT_TRUE(recRm.has_value() && (*recRm == 0 || *recRm == NT::NtStatusCode::Pending || *recRm == NT::NtStatusCode::RecoveryNotNeeded));

        wchar_t txDesc[] = L"CbNtRaiiZwTx";
        NT::UnicodeString txDescUs = NT::MakeUnicodeString(txDesc);
        Fix::UniqueNtHandle hTx;
        ExpectNtOk(NT::InvokeNtCreateTransaction(hTx.Put(), kTxAllAccess, &anonOa, nullptr, nullptr, 0U, 0U, 0U, nullptr, &txDescUs), "ZwKtm_create_tx");
        ASSERT_TRUE(static_cast<bool>(hTx));

        Fix::UniqueNtHandle hEnl;
        ExpectNtOk(NT::InvokeNtCreateEnlistment(hEnl.Put(), kEnlistmentAllAccess, hRm.Get(), hTx.Get(), &anonOa, 0U, 0x0000000FU, nullptr), "ZwKtm_create_enl");
        ASSERT_TRUE(static_cast<bool>(hEnl));

        // ZwQueryInformationTransaction (extract txGuid)
        struct LocalTxBasicInfo
        {
            GUID transactionId;
            std::uint32_t state;
            std::uint32_t outcome;
        };
        std::uint32_t retLen = 0U;
        LocalTxBasicInfo txBasic{};
        ExpectNtOk(
            NT::InvokeZwQueryInformationTransaction(
                hTx.Get(), NT::TransactionInformationClass::TransactionBasicInformation,
                &txBasic, static_cast<std::uint32_t>(sizeof(txBasic)), &retLen),
            "ZwQueryInformationTransaction_basic");
        ASSERT_GE(retLen, sizeof(GUID));
        GUID txGuid = txBasic.transactionId;
        ExpectNtErr(
            NT::InvokeZwQueryInformationTransaction(
                badH, NT::TransactionInformationClass::TransactionBasicInformation,
                &txBasic, static_cast<std::uint32_t>(sizeof(txBasic)), &retLen),
            "ZwQueryInformationTransaction_bad_handle");

        // ZwQueryInformationTransactionManager
        struct LocalTmBasicInfo
        {
            GUID tmIdentity;
            LARGE_INTEGER virtualClock;
        };
        ExpectNtErr(
            NT::InvokeZwQueryInformationTransactionManager(
                hTm.Get(), NT::TransactionManagerInformationClass::TransactionManagerBasicInformation, nullptr, 0U, &retLen),
            "ZwQueryInformationTransactionManager_size_query");
        LocalTmBasicInfo tmBasic{};
        ExpectNtOk(
            NT::InvokeZwQueryInformationTransactionManager(
                hTm.Get(), NT::TransactionManagerInformationClass::TransactionManagerBasicInformation,
                &tmBasic, static_cast<std::uint32_t>(sizeof(tmBasic)), &retLen),
            "ZwQueryInformationTransactionManager_basic");
        ExpectNtErr(
            NT::InvokeZwQueryInformationTransactionManager(
                badH, NT::TransactionManagerInformationClass::TransactionManagerLogInformation,
                &tmBasic, static_cast<std::uint32_t>(sizeof(tmBasic)), &retLen),
            "ZwQueryInformationTransactionManager_bad_handle");

        // ZwQueryInformationEnlistment (extract enlGuid)
        struct LocalEnlBasicInfo
        {
            GUID enlistmentId;
            GUID transactionId;
            GUID resourceManagerId;
        };
        ExpectNtErr(
            NT::InvokeZwQueryInformationEnlistment(
                hEnl.Get(), NT::EnlistmentInformationClass::EnlistmentBasicInformation, nullptr, 0U, &retLen),
            "ZwQueryInformationEnlistment_size_query");
        LocalEnlBasicInfo enlBasic{};
        ExpectNtOk(
            NT::InvokeZwQueryInformationEnlistment(
                hEnl.Get(), NT::EnlistmentInformationClass::EnlistmentBasicInformation,
                &enlBasic, static_cast<std::uint32_t>(sizeof(enlBasic)), &retLen),
            "ZwQueryInformationEnlistment_basic");
        ASSERT_GE(retLen, sizeof(GUID));
        GUID enlGuid = enlBasic.enlistmentId;

        // ZwOpenResourceManager / ZwOpenTransaction / ZwOpenEnlistment
        GUID bogusGuid{ 0xEE001111U, 0x2222U, 0x3333U, { 9U, 8U, 7U, 6U, 5U, 4U, 3U, 2U } };
        Fix::UniqueNtHandle openRm;
        Fix::UniqueNtHandle badRm;
        ExpectNtOk(NT::InvokeZwOpenResourceManager(openRm.Put(), kRmAllAccess, hTm.Get(), &rmGuid, &anonOa), "ZwOpenResourceManager_by_guid");
        ExpectNtErr(NT::InvokeZwOpenResourceManager(badRm.Put(), kRmAllAccess, hTm.Get(), &bogusGuid, nullptr), "ZwOpenResourceManager_missing");

        Fix::UniqueNtHandle openTx;
        Fix::UniqueNtHandle badTx;
        ExpectNtOk(NT::InvokeZwOpenTransaction(openTx.Put(), kTxAllAccess, &anonOa, &txGuid, nullptr), "ZwOpenTransaction_by_uow");
        ExpectNtErr(NT::InvokeZwOpenTransaction(badTx.Put(), kTxAllAccess, nullptr, &bogusGuid, nullptr), "ZwOpenTransaction_missing");

        Fix::UniqueNtHandle openEnl;
        Fix::UniqueNtHandle badEnl;
        ExpectNtOk(NT::InvokeZwOpenEnlistment(openEnl.Put(), kEnlistmentAllAccess, hRm.Get(), &enlGuid, &anonOa), "ZwOpenEnlistment_by_guid");
        ExpectNtErr(NT::InvokeZwOpenEnlistment(badEnl.Put(), kEnlistmentAllAccess, hRm.Get(), &bogusGuid, nullptr), "ZwOpenEnlistment_missing");

        // ZwSetInformationTransaction / Enlistment / ResourceManager / TransactionManager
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
        txProps.DescriptionLength = 8U;
        std::memcpy(txProps.Description, L"ZwTx", 8U);
        ExpectNtOk(
            NT::InvokeZwSetInformationTransaction(
                hTx.Get(), NT::TransactionInformationClass::TransactionPropertiesInformation,
                &txProps, static_cast<std::uint32_t>(sizeof(txProps))),
            "ZwSetInformationTransaction_properties");
        ExpectNtErr(
            NT::InvokeZwSetInformationTransaction(
                badH, NT::TransactionInformationClass::TransactionBasicInformation,
                &txProps, static_cast<std::uint32_t>(sizeof(txProps))),
            "ZwSetInformationTransaction_bad_handle");

        std::array<std::uint8_t, 32> setBuf{};
        ExpectNtErr(NT::InvokeZwSetInformationEnlistment(hEnl.Get(), NT::EnlistmentInformationClass::EnlistmentBasicInformation, setBuf.data(), 16U), "ZwSetInformationEnlistment_readonly");
        ExpectNtErr(NT::InvokeZwSetInformationEnlistment(badH, NT::EnlistmentInformationClass::EnlistmentRecoveryInformation, setBuf.data(), 16U), "ZwSetInformationEnlistment_bad_handle");

        ExpectNtErr(NT::InvokeZwSetInformationResourceManager(badH, NT::ResourceManagerInformationClass::ResourceManagerBasicInformation, setBuf.data(), 16U), "ZwSetInformationResourceManager_bad_handle");
        ExpectNtErr(NT::InvokeZwSetInformationResourceManager(hRm.Get(), NT::ResourceManagerInformationClass::ResourceManagerCompletionInformation, setBuf.data(), 0U), "ZwSetInformationResourceManager_zero_len");

        ExpectNtErr(NT::InvokeZwSetInformationTransactionManager(badH, NT::TransactionManagerInformationClass::TransactionManagerBasicInformation, setBuf.data(), 16U), "ZwSetInformationTransactionManager_bad_handle");
        ExpectNtErr(NT::InvokeZwSetInformationTransactionManager(hTm.Get(), NT::TransactionManagerInformationClass::TransactionManagerRecoveryInformation, setBuf.data(), 0U), "ZwSetInformationTransactionManager_zero_len");

        // ZwEnumerateTransactionObject: exact 1-slot KTMOBJECT_CURSOR (36 bytes) so enumerating hRm returns STATUS_SUCCESS
        struct KtmObjCursor
        {
            GUID LastQuery;
            std::uint32_t ObjectIdCount;
            GUID ObjectIds[1];
        };
        static_assert(sizeof(KtmObjCursor) == 36U);
        KtmObjCursor cursor{};
        retLen = 0U;
        ExpectNtOk(
            NT::InvokeZwEnumerateTransactionObject(hTm.Get(), 2U, &cursor, static_cast<std::uint32_t>(sizeof(cursor)), &retLen),
            "ZwEnumerateTransactionObject_live");
        EXPECT_EQ(retLen, static_cast<std::uint32_t>(sizeof(KtmObjCursor)));
        EXPECT_EQ(cursor.ObjectIdCount, 1U);
        EXPECT_EQ(std::memcmp(&cursor.ObjectIds[0], &rmGuid, sizeof(GUID)), 0);
        ExpectNtErr(
            NT::InvokeZwEnumerateTransactionObject(badH, 1U, nullptr, 0U, &retLen),
            "ZwEnumerateTransactionObject_bad_handle");
    }

    // ALPC & WorkerFactory Zw* twins
    {
        Fix::UniqueNtHandle hPort;
        ExpectNtOk(NT::InvokeNtAlpcCreatePort(hPort.Put(), nullptr, nullptr), "ZwAlpc_create_port");
        Fix::UniqueNtHandle acceptedPort;
        NT::PortMessage msg{};
        ExpectNtErr(NT::InvokeZwAcceptConnectPort(acceptedPort.Put(), nullptr, nullptr, 0U, nullptr, nullptr), "ZwAcceptConnectPort_null_msg");
        ExpectNtErr(NT::InvokeZwAcceptConnectPort(acceptedPort.Put(), nullptr, &msg, 1U, nullptr, nullptr), "ZwAcceptConnectPort_empty_msg");

        std::array<std::uint8_t, 64> reqBuf{};
        NT::SizeT xferred = 0U;
        ExpectNtErr(NT::InvokeZwReadRequestData(badH, &msg, 0U, reqBuf.data(), 0U, &xferred), "ZwReadRequestData_bad_handle");
        ExpectNtErr(NT::InvokeZwReadRequestData(hPort.Get(), &msg, 1U, reqBuf.data(), reqBuf.size(), &xferred), "ZwReadRequestData_alpc");
        ExpectNtErr(NT::InvokeZwWriteRequestData(badH, &msg, 0U, reqBuf.data(), 0U, &xferred), "ZwWriteRequestData_bad_handle");
        ExpectNtErr(NT::InvokeZwWriteRequestData(hPort.Get(), &msg, 1U, reqBuf.data(), reqBuf.size(), &xferred), "ZwWriteRequestData_alpc");

        Fix::UniqueNtHandle hIocp;
        ExpectNtOk(NT::InvokeNtCreateIoCompletion(hIocp.Put(), IO_COMPLETION_ALL_ACCESS, &anonOa, 1U), "ZwWf_create_iocp");
        Fix::UniqueNtHandle hWf;
        void* const startRoutine = std::bit_cast<void*>(&ZwWorkerFactoryNoopStart);
        ExpectNtOk(
            NT::InvokeNtCreateWorkerFactory(hWf.Put(), kWorkerFactoryAllAccess, &anonOa, hIocp.Get(), curProc, startRoutine, nullptr, 0U, 0U, 0U),
            "ZwWf_create_wf");
        ASSERT_TRUE(static_cast<bool>(hWf));

        std::uint32_t retLen = 0U;
        ExpectNtErr(
            NT::InvokeZwQueryInformationWorkerFactory(hWf.Get(), NT::WorkerFactoryInfoClass::WorkerFactoryBasicInformation, nullptr, 0U, &retLen),
            "ZwQueryInformationWorkerFactory_size_query");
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
        ExpectNtOk(
            NT::InvokeZwQueryInformationWorkerFactory(hWf.Get(), NT::WorkerFactoryInfoClass::WorkerFactoryBasicInformation, &wfBasic, static_cast<std::uint32_t>(sizeof(wfBasic)), &retLen),
            "ZwQueryInformationWorkerFactory_basic");
        EXPECT_GT(retLen, 0U);
        EXPECT_EQ(wfBasic.startRoutine, startRoutine);
        ExpectNtErr(
            NT::InvokeZwQueryInformationWorkerFactory(badH, NT::WorkerFactoryInfoClass::WorkerFactoryBasicInformation, &wfBasic, static_cast<std::uint32_t>(sizeof(wfBasic)), &retLen),
            "ZwQueryInformationWorkerFactory_bad_handle");

        std::uint32_t minThreads = 0U;
        ExpectNtOk(
            NT::InvokeZwSetInformationWorkerFactory(hWf.Get(), NT::WorkerFactoryInfoClass::WorkerFactoryThreadMinimum, &minThreads, static_cast<std::uint32_t>(sizeof(minThreads))),
            "ZwSetInformationWorkerFactory_min");
        std::uint32_t maxThreads = 1U;
        ExpectNtOk(
            NT::InvokeZwSetInformationWorkerFactory(hWf.Get(), NT::WorkerFactoryInfoClass::WorkerFactoryThreadMaximum, &maxThreads, static_cast<std::uint32_t>(sizeof(maxThreads))),
            "ZwSetInformationWorkerFactory_max");
        ExpectNtErr(
            NT::InvokeZwSetInformationWorkerFactory(badH, NT::WorkerFactoryInfoClass::WorkerFactoryThreadMinimum, &minThreads, static_cast<std::uint32_t>(sizeof(minThreads))),
            "ZwSetInformationWorkerFactory_bad_handle");
    }
}

// ============================================================================
// 4. Security, Signing, Atom, SystemInfo, Time, Profile, and Trace Zw* Syscalls
// ============================================================================

TEST(Func_Raii_NtDll_Syscalls_Zw, SecuritySigningAtomSysInfoTimeProfileAndTrace)
{
    const NT::NtHandle badH = BogusNtHandle();

    // ZwDuplicateToken / ZwQueryInformationToken / ZwQuerySecurityAttributesToken
    {
        Fix::ScopedProcessToken procTok(TOKEN_QUERY | TOKEN_DUPLICATE);
        ASSERT_TRUE(procTok.Valid());

        NT::ObjectAttributes oa = NT::MakeObjectAttributes(nullptr);
        SECURITY_QUALITY_OF_SERVICE sqos{ sizeof(SECURITY_QUALITY_OF_SERVICE), SecurityIdentification, SECURITY_STATIC_TRACKING, FALSE };
        oa.securityQualityOfService = &sqos;
        Fix::UniqueNtHandle dupTok;
        ExpectNtOk(
            NT::InvokeZwDuplicateToken(procTok.Get(), TOKEN_QUERY, &oa, 0U, NT::TokenType::TokenImpersonation, dupTok.Put()),
            "ZwDuplicateToken_impersonation");
        ASSERT_TRUE(static_cast<bool>(dupTok));
        Fix::UniqueNtHandle dupBad;
        ExpectNtErr(
            NT::InvokeZwDuplicateToken(badH, TOKEN_QUERY, &oa, 0U, NT::TokenType::TokenImpersonation, dupBad.Put()),
            "ZwDuplicateToken_bad_handle");

        std::uint32_t retLen = 0U;
        ExpectNtErr(
            NT::InvokeZwQueryInformationToken(dupTok.Get(), NT::TokenInformationClass::TokenUser, nullptr, 0U, &retLen),
            "ZwQueryInformationToken_size_query");
        EXPECT_GT(retLen, 0U);
        std::vector<std::uint8_t> tokBuf(static_cast<std::size_t>(retLen) + 64U, 0U);
        ExpectNtOk(
            NT::InvokeZwQueryInformationToken(dupTok.Get(), NT::TokenInformationClass::TokenUser, tokBuf.data(), static_cast<std::uint32_t>(tokBuf.size()), &retLen),
            "ZwQueryInformationToken_user");

        retLen = 0U;
        ExpectNtErr(
            NT::InvokeZwQuerySecurityAttributesToken(procTok.Get(), nullptr, 0U, nullptr, 0U, &retLen),
            "ZwQuerySecurityAttributesToken_size_query");
        std::vector<std::uint8_t> attrBuf(static_cast<std::size_t>(retLen) + 128U, 0U);
        ExpectNtOk(
            NT::InvokeZwQuerySecurityAttributesToken(procTok.Get(), nullptr, 0U, attrBuf.data(), static_cast<std::uint32_t>(attrBuf.size()), &retLen),
            "ZwQuerySecurityAttributesToken_all_attrs");
        ExpectNtErr(
            NT::InvokeZwQuerySecurityAttributesToken(badH, nullptr, 0U, attrBuf.data(), static_cast<std::uint32_t>(attrBuf.size()), &retLen),
            "ZwQuerySecurityAttributesToken_bad_handle");
    }

    // ZwCompareSigningLevels (positive + negative!) & Security/Signing/Apphelp negative boundaries
    {
        ExpectNtOk(NT::InvokeZwCompareSigningLevels(1U, 1U), "ZwCompareSigningLevels_equal_level1");
        ExpectNtOk(NT::InvokeZwCompareSigningLevels(4U, 1U), "ZwCompareSigningLevels_higher_vs_lower");
        ExpectNtErr(NT::InvokeZwCompareSigningLevels(0xFFU, 0xFFU), "ZwCompareSigningLevels_invalid_level");

        ExpectNtErr(NT::InvokeZwAccessCheckByTypeResultList(nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr), "ZwAccessCheckByTypeResultList_null");
        ExpectNtErr(NT::InvokeZwAccessCheckByTypeResultList(nullptr, nullptr, badH, GENERIC_READ, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr), "ZwAccessCheckByTypeResultList_bad_token");

        ExpectNtErr(NT::InvokeZwAdjustTokenClaimsAndDeviceGroups(nullptr, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U), "ZwAdjustTokenClaimsAndDeviceGroups_null");
        ExpectNtErr(NT::InvokeZwAdjustTokenClaimsAndDeviceGroups(badH, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U), "ZwAdjustTokenClaimsAndDeviceGroups_bad_handle");

        Fix::UniqueNtHandle filtTok;
        ExpectNtErr(NT::InvokeZwFilterTokenEx(nullptr, 0U, nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, filtTok.Put()), "ZwFilterTokenEx_null");
        ExpectNtErr(NT::InvokeZwFilterTokenEx(badH, 1U, nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, filtTok.Put()), "ZwFilterTokenEx_bad_handle");

        std::uint32_t valSz = 0U;
        ExpectNtErr(NT::InvokeZwQuerySecurityPolicy(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "ZwQuerySecurityPolicy_null");
        ExpectNtErr(NT::InvokeZwQuerySecurityPolicy(nullptr, nullptr, nullptr, nullptr, nullptr, &valSz), "ZwQuerySecurityPolicy_bad_args");

        std::uint32_t sFlags = 0U;
        std::uint8_t sLvl = 0U;
        ExpectNtErr(NT::InvokeZwGetCachedSigningLevel(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "ZwGetCachedSigningLevel_null");
        ExpectNtErr(NT::InvokeZwGetCachedSigningLevel(badH, &sFlags, &sLvl, nullptr, &valSz, nullptr), "ZwGetCachedSigningLevel_bad_handle");

        NT::NtHandle srcFile = badH;
        ExpectNtErr(NT::InvokeZwSetCachedSigningLevel(0U, 0U, nullptr, 0U, nullptr), "ZwSetCachedSigningLevel_null");
        ExpectNtErr(NT::InvokeZwSetCachedSigningLevel(1U, 1U, &srcFile, 1U, badH), "ZwSetCachedSigningLevel_bad_handle");
        ExpectNtErr(NT::InvokeZwSetCachedSigningLevel2(0U, 0U, nullptr, 0U, nullptr, nullptr), "ZwSetCachedSigningLevel2_null");
        ExpectNtErr(NT::InvokeZwSetCachedSigningLevel2(1U, 1U, &srcFile, 1U, badH, nullptr), "ZwSetCachedSigningLevel2_bad_handle");

        std::array<std::uint8_t, 32> appBuf{};
        ExpectNtErr(NT::InvokeZwApphelpCacheControl(NT::LockOperation::IoReadAccess, nullptr), "ZwApphelpCacheControl_null");
        ExpectNtErr(NT::InvokeZwApphelpCacheControl(NT::LockOperation::IoWriteAccess, appBuf.data()), "ZwApphelpCacheControl_invalid");
    }

    // ZwAddAtom / ZwFindAtom / ZwQueryInformationAtom / ZwAddAtomEx
    {
        wchar_t atomName[] = L"CbNtRaiiZwAtomTest";
        const std::uint32_t byteLen = static_cast<std::uint32_t>(std::char_traits<wchar_t>::length(atomName) * sizeof(wchar_t));
        std::uint16_t atom = 0U;
        ExpectNtOk(NT::InvokeZwAddAtom(atomName, byteLen, &atom), "ZwAddAtom_live");
        EXPECT_NE(atom, 0U);

        std::uint16_t foundAtom = 0U;
        ExpectNtOk(NT::InvokeZwFindAtom(atomName, byteLen, &foundAtom), "ZwFindAtom_live");
        EXPECT_EQ(foundAtom, atom);

        std::uint32_t atomRet = 0U;
        std::vector<std::uint8_t> atomBuf(128U, 0U);
        ExpectNtOk(
            NT::InvokeZwQueryInformationAtom(atom, NT::AtomInformationClass::AtomBasicInformation, atomBuf.data(), static_cast<std::uint32_t>(atomBuf.size()), &atomRet),
            "ZwQueryInformationAtom_basic");
        EXPECT_GT(atomRet, 0U);
        if (atom != 0U)
        {
            ExpectNtOk(NT::InvokeNtDeleteAtom(atom), "ZwAddAtom_cleanup");
        }

        wchar_t atomExName[] = L"CbNtRaiiZwAtomExTest";
        const NT::SizeT exLen = std::char_traits<wchar_t>::length(atomExName) * sizeof(wchar_t);
        wchar_t atomExOut = L'\0';
        ExpectNtOk(NT::InvokeZwAddAtomEx(atomExName, exLen, &atomExOut, 0U), "ZwAddAtomEx_live");
        EXPECT_NE(atomExOut, L'\0');
        if (atomExOut != L'\0')
        {
            ExpectNtOk(NT::InvokeNtDeleteAtom(static_cast<std::uint16_t>(atomExOut)), "ZwAddAtomEx_cleanup");
        }
        ExpectNtErr(NT::InvokeZwAddAtomEx(nullptr, 0U, nullptr, 0U), "ZwAddAtomEx_null_boundary");
    }

    // ZwQuerySystemInformation / Ex / SystemTime / PerformanceCounter / DefaultLocale / DefaultUILanguage / LicenseValue / AuxFreq / Nls / Cmf / Gfx
    {
        std::uint32_t retLen = 0U;
        NT::SystemBasicInformation sysInfo{};
        ExpectNtOk(
            NT::InvokeZwQuerySystemInformation(NT::SystemInformationClass::BasicInformation, &sysInfo, static_cast<std::uint32_t>(sizeof(sysInfo)), &retLen),
            "ZwQuerySystemInformation_basic");
        EXPECT_GT(retLen, 0U);
        EXPECT_GT(sysInfo.pageSize, 0U);

        std::uint32_t allGroups = 0xFFFFU; // LOGICAL_PROCESSOR_RELATIONSHIP::RelationAll (4 bytes)
        std::uint32_t exReq = 0U;
        ExpectNtErr(
            NT::InvokeZwQuerySystemInformationEx(
                NT::SystemInformationClass::LogicalProcessorAndGroupInformation,
                &allGroups, static_cast<std::uint32_t>(sizeof(allGroups)), nullptr, 0U, &exReq),
            "ZwQuerySystemInformationEx_size_query");
        std::vector<std::uint8_t> exBuf(static_cast<std::size_t>(exReq) + 256U, 0U);
        ExpectNtOk(
            NT::InvokeZwQuerySystemInformationEx(
                NT::SystemInformationClass::LogicalProcessorAndGroupInformation,
                &allGroups, static_cast<std::uint32_t>(sizeof(allGroups)),
                exBuf.data(), static_cast<std::uint32_t>(exBuf.size()), &retLen),
            "ZwQuerySystemInformationEx_logical_proc");

        LARGE_INTEGER sysTime{};
        ExpectNtOk(NT::InvokeZwQuerySystemTime(&sysTime), "ZwQuerySystemTime_live");
        EXPECT_GT(sysTime.QuadPart, 0LL);

        LARGE_INTEGER perfCnt{};
        LARGE_INTEGER perfFreq{};
        ExpectNtOk(NT::InvokeZwQueryPerformanceCounter(&perfCnt, &perfFreq), "ZwQueryPerformanceCounter_live");
        EXPECT_GT(perfFreq.QuadPart, 0LL);

        std::uint32_t lcid = 0U;
        ExpectNtOk(NT::InvokeZwQueryDefaultLocale(1U, &lcid), "ZwQueryDefaultLocale_user");
        EXPECT_NE(lcid, 0U);

        std::uint16_t uiLang = 0U;
        ExpectNtOk(NT::InvokeZwQueryDefaultUILanguage(&uiLang), "ZwQueryDefaultUILanguage_live");
        EXPECT_NE(uiLang, 0U);

        wchar_t licName[] = L"Kernel-ProductInfo";
        NT::UnicodeString licUs = NT::MakeUnicodeString(licName);
        std::uint32_t licType = 0U;
        std::uint32_t licReq = 0U;
        ExpectNtErr(NT::InvokeZwQueryLicenseValue(&licUs, &licType, nullptr, 0U, &licReq), "ZwQueryLicenseValue_size_query");
        std::vector<std::uint8_t> licBuf(static_cast<std::size_t>(licReq) + 16U, 0U);
        ExpectNtOk(NT::InvokeZwQueryLicenseValue(&licUs, &licType, licBuf.data(), static_cast<std::uint32_t>(licBuf.size()), &retLen), "ZwQueryLicenseValue_product_info");

        ExpectNtErr(NT::InvokeZwQueryAuxiliaryCounterFrequency(nullptr), "ZwQueryAuxiliaryCounterFrequency_null_out");

        void* ctxData = nullptr;
        void* secPtr = nullptr;
        NT::SizeT secSz = 0U;
        ExpectNtErr(NT::InvokeZwGetNlsSectionPtr(0U, 0U, nullptr, &secPtr, &secSz), "ZwGetNlsSectionPtr_type0");
        ExpectNtErr(NT::InvokeZwGetNlsSectionPtr(0xFFFFU, 0xFFFFU, &ctxData, &secPtr, &secSz), "ZwGetNlsSectionPtr_bad_type");

        std::uint32_t cIdx = 0U;
        std::uint32_t cFlags = 0U;
        std::uint32_t vSz = 0U;
        void* baseAddr = nullptr;
        ExpectNtErr(NT::InvokeZwMapCMFModule(0U, 0U, &cIdx, &cFlags, &vSz, &baseAddr), "ZwMapCMFModule_zero");
        ExpectNtErr(NT::InvokeZwMapCMFModule(0xFFFFU, 1U, &cIdx, &cFlags, &vSz, &baseAddr), "ZwMapCMFModule_bad_what");

        std::array<std::uint8_t, 32> gfxBuf{};
        ExpectNtErr(NT::InvokeZwDirectGraphicsCall(0U, nullptr, 0U, nullptr, &retLen), "ZwDirectGraphicsCall_null");
        ExpectNtErr(NT::InvokeZwDirectGraphicsCall(16U, gfxBuf.data(), 16U, gfxBuf.data(), &retLen), "ZwDirectGraphicsCall_stub");
    }

    // ZwQueryIntervalProfile / ZwCreateProfile / ZwCreateProfileEx / ZwTraceControl / ZwTraceEvent
    {
        std::uint32_t interval = 0U;
        ExpectNtOk(NT::InvokeZwQueryIntervalProfile(NT::KProfileSource::ProfileTime, &interval), "ZwQueryIntervalProfile_time");
        ExpectNtOk(NT::InvokeZwQueryIntervalProfile(NT::KProfileSource::ProfileAlignmentFixup, &interval), "ZwQueryIntervalProfile_align");
        ExpectNtErr(NT::InvokeZwQueryIntervalProfile(NT::KProfileSource::ProfileTime, nullptr), "ZwQueryIntervalProfile_null_out");

        Fix::UniqueNtHandle hProf;
        std::array<std::uint32_t, 16> profBuf{};
        ExpectNtErr(NT::InvokeZwCreateProfile(hProf.Put(), nullptr, nullptr, 0U, 0U, nullptr, 0U, NT::KProfileSource::ProfileTime, 0U), "ZwCreateProfile_null");
        ExpectNtErr(NT::InvokeZwCreateProfile(hProf.Put(), badH, nullptr, 4096U, 2U, profBuf.data(), static_cast<std::uint32_t>(sizeof(profBuf)), NT::KProfileSource::ProfileAlignmentFixup, 1U), "ZwCreateProfile_bad_handle");

        std::array<std::uint8_t, 16> grpAff{};
        ExpectNtErr(NT::InvokeZwCreateProfileEx(hProf.Put(), nullptr, nullptr, 0U, 0U, nullptr, 0U, NT::KProfileSource::ProfileTime, 0U, nullptr), "ZwCreateProfileEx_null");
        ExpectNtErr(NT::InvokeZwCreateProfileEx(hProf.Put(), badH, nullptr, 4096U, 2U, profBuf.data(), static_cast<std::uint32_t>(sizeof(profBuf)), NT::KProfileSource::ProfileAlignmentFixup, 1U, grpAff.data()), "ZwCreateProfileEx_bad_handle");

        std::array<std::uint8_t, 32> trBuf{};
        std::uint32_t trRet = 0U;
        ExpectNtErr(NT::InvokeZwTraceControl(NT::TraceInformationClass::TraceIdClass, trBuf.data(), 0U, trBuf.data(), 0U, &trRet), "ZwTraceControl_id_zero");
        ExpectNtErr(NT::InvokeZwTraceControl(NT::TraceInformationClass::TraceHandleClass, trBuf.data(), 16U, trBuf.data(), 16U, &trRet), "ZwTraceControl_handle_invalid");

        ExpectNtErr(NT::InvokeZwTraceEvent(badH, 0U, 0U, nullptr), "ZwTraceEvent_bad_handle_zero");
        ExpectNtErr(NT::InvokeZwTraceEvent(badH, 1U, 16U, trBuf.data()), "ZwTraceEvent_bad_handle_flag1");
    }
}

} // namespace
} // namespace CbNt::Native::Tests
