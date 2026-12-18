/// @file FuncBatch2_KernelBase32_FileMemAndIpc.cpp
/// @brief End-to-end functional Google Tests for kernelbase.dll + kernel32.dll (Part 1 of 2):
///        sync & overlapped File I/O, ReadFileEx/WriteFileEx APC, locking, hardlinks/copy/move/replace,
///        directory & stream enumeration, PathCch*, disk/volume queries, version info,
///        anonymous/named pipes, mailslots, virtual memory, private heaps, Global/Local memory,
///        file mappings, and core string/math helpers (exercising both KernelBase and Kernel32 twins).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/Kernel32Exports.h>
#include <Layers/KernelBaseExports.h>
#include <SubsystemFixtures.h>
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
#include <vector>

namespace
{

namespace KB = CbNt::Layers::KernelBase;
namespace K32 = CbNt::Layers::Kernel32;
using namespace CbNt::Testing;

std::string WideToAnsi(const std::wstring& wide)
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

std::atomic<std::uint32_t> g_apcBytes{ 0U };
std::atomic<std::uint32_t> g_apcErr{ 999U };

void WINAPI FileIoApcRoutine(DWORD errorCode, DWORD numberOfBytesTransferred, LPOVERLAPPED) noexcept
{
    g_apcErr.store(errorCode);
    g_apcBytes.store(numberOfBytesTransferred);
}

} // namespace

TEST(Func_KernelBase32_FileMemAndIpc, FileIoSyncOverlappedApcLockingAndMetadataTwins)
{
    ScopedHandleLeakGuard leakGuard;
    ScopedTempDir dir(L"cbnt_kbf");
    ASSERT_TRUE(dir.Valid());

    const std::wstring f1W = dir.ChildPath(L"sync_kb.bin");
    const std::string f1A = WideToAnsi(f1W);
    const std::wstring f2W = dir.ChildPath(L"sync_k32.bin");
    const std::string f2A = WideToAnsi(f2W);

    // 1. Synchronous CreateFileW/A, CreateFile2, WriteFile, ReadFile, SetFilePointer/Ex, SetEndOfFile, Flush, Lock/Unlock, Time, Attrs, InfoByHandle (KB + K32)
    {
        HANDLE hKb = KB::InvokeCreateFileW(
            f1W.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr).value();
        ASSERT_NE(hKb, INVALID_HANDLE_VALUE);
        ScopedWinHandle guardKb(hKb);

        const char msg1[] = "KernelBase_Payload_0123456789";
        std::uint32_t written = 0U;
        EXPECT_NE(KB::InvokeWriteFile(hKb, msg1, 29U, &written, nullptr).value(), 0);
        EXPECT_EQ(written, 29U);
        EXPECT_NE(K32::InvokeWriteFile(hKb, "!", 1U, &written, nullptr).value(), 0);
        EXPECT_EQ(written, 1U);
        EXPECT_NE(KB::InvokeFlushFileBuffers(hKb).value(), 0);
        EXPECT_NE(K32::InvokeFlushFileBuffers(hKb).value(), 0);

        std::uint32_t hi = 0U;
        EXPECT_EQ(KB::InvokeGetFileSize(hKb, &hi).value(), 30U);
        EXPECT_EQ(K32::InvokeGetFileSize(hKb, &hi).value(), 30U);
        LARGE_INTEGER fsz{};
        EXPECT_NE(KB::InvokeGetFileSizeEx(hKb, &fsz).value(), 0);
        EXPECT_EQ(fsz.QuadPart, 30LL);
        fsz.QuadPart = 0LL;
        EXPECT_NE(K32::InvokeGetFileSizeEx(hKb, &fsz).value(), 0);
        EXPECT_EQ(fsz.QuadPart, 30LL);
        EXPECT_EQ(KB::InvokeGetFileType(hKb).value(), FILE_TYPE_DISK);
        EXPECT_EQ(K32::InvokeGetFileType(hKb).value(), FILE_TYPE_DISK);

        // LockFile / UnlockFile + LockFileEx / UnlockFileEx (KB + K32)
        EXPECT_NE(KB::InvokeLockFile(hKb, 0U, 0U, 10U, 0U).value(), 0);
        EXPECT_NE(KB::InvokeUnlockFile(hKb, 0U, 0U, 10U, 0U).value(), 0);
        EXPECT_NE(K32::InvokeLockFile(hKb, 0U, 0U, 10U, 0U).value(), 0);
        EXPECT_NE(K32::InvokeUnlockFile(hKb, 0U, 0U, 10U, 0U).value(), 0);
        OVERLAPPED lockOv{};
        EXPECT_NE(KB::InvokeLockFileEx(hKb, LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY, 0U, 10U, 0U, &lockOv).value(), 0);
        EXPECT_NE(KB::InvokeUnlockFileEx(hKb, 0U, 10U, 0U, &lockOv).value(), 0);
        EXPECT_NE(K32::InvokeLockFileEx(hKb, LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY, 0U, 10U, 0U, &lockOv).value(), 0);
        EXPECT_NE(K32::InvokeUnlockFileEx(hKb, 0U, 10U, 0U, &lockOv).value(), 0);

        // Seek + Read back exact bytes via KB & K32
        EXPECT_EQ(KB::InvokeSetFilePointer(hKb, 0, nullptr, FILE_BEGIN).value(), 0U);
        char rb[40]{};
        std::uint32_t rd = 0U;
        EXPECT_NE(KB::InvokeReadFile(hKb, rb, 15U, &rd, nullptr).value(), 0);
        EXPECT_EQ(rd, 15U);
        EXPECT_NE(K32::InvokeReadFile(hKb, rb + 15U, 15U, &rd, nullptr).value(), 0);
        EXPECT_EQ(rd, 15U);
        EXPECT_EQ(std::memcmp(rb, "KernelBase_Payload_0123456789!", 30U), 0);

        LARGE_INTEGER zero{};
        LARGE_INTEGER newPos{};
        zero.QuadPart = 20LL;
        EXPECT_NE(KB::InvokeSetFilePointerEx(hKb, zero, &newPos, FILE_BEGIN).value(), 0);
        EXPECT_EQ(newPos.QuadPart, 20LL);
        EXPECT_NE(KB::InvokeSetEndOfFile(hKb).value(), 0);
        zero.QuadPart = 18LL;
        EXPECT_NE(K32::InvokeSetFilePointerEx(hKb, zero, &newPos, FILE_BEGIN).value(), 0);
        EXPECT_NE(K32::InvokeSetEndOfFile(hKb).value(), 0);
        EXPECT_EQ(K32::InvokeSetFilePointer(hKb, 0, nullptr, FILE_BEGIN).value(), 0U);

        // File times & GetFileInformationByHandle / Ex & SetFileInformationByHandle & GetFinalPathNameByHandle A/W
        FILETIME ftC{}, ftA{}, ftW{};
        EXPECT_NE(KB::InvokeGetFileTime(hKb, &ftC, &ftA, &ftW).value(), 0);
        EXPECT_NE(KB::InvokeSetFileTime(hKb, &ftC, &ftA, &ftW).value(), 0);
        EXPECT_NE(K32::InvokeGetFileTime(hKb, &ftC, &ftA, &ftW).value(), 0);
        EXPECT_NE(K32::InvokeSetFileTime(hKb, &ftC, &ftA, &ftW).value(), 0);

        BY_HANDLE_FILE_INFORMATION bhfi{};
        EXPECT_NE(KB::InvokeGetFileInformationByHandle(hKb, &bhfi).value(), 0);
        EXPECT_EQ(bhfi.nFileSizeLow, 18U);
        EXPECT_NE(K32::InvokeGetFileInformationByHandle(hKb, &bhfi).value(), 0);
        FILE_BASIC_INFO fbi{};
        EXPECT_NE(KB::InvokeGetFileInformationByHandleEx(hKb, FileBasicInfo, &fbi, sizeof(fbi)).value(), 0);
        EXPECT_NE(K32::InvokeGetFileInformationByHandleEx(hKb, FileBasicInfo, &fbi, sizeof(fbi)).value(), 0);
        EXPECT_NE(KB::InvokeSetFileInformationByHandle(hKb, FileBasicInfo, &fbi, sizeof(fbi)).value(), 0);
        EXPECT_NE(K32::InvokeSetFileInformationByHandle(hKb, FileBasicInfo, &fbi, sizeof(fbi)).value(), 0);

        wchar_t finalW[MAX_PATH]{};
        char finalA[MAX_PATH]{};
        EXPECT_GT(KB::InvokeGetFinalPathNameByHandleW(hKb, finalW, MAX_PATH, FILE_NAME_NORMALIZED).value(), 0U);
        EXPECT_GT(K32::InvokeGetFinalPathNameByHandleW(hKb, finalW, MAX_PATH, FILE_NAME_NORMALIZED).value(), 0U);
        EXPECT_GT(KB::InvokeGetFinalPathNameByHandleA(hKb, finalA, MAX_PATH, FILE_NAME_NORMALIZED).value(), 0U);
        EXPECT_GT(K32::InvokeGetFinalPathNameByHandleA(hKb, finalA, MAX_PATH, FILE_NAME_NORMALIZED).value(), 0U);
    }

    // CreateFileA (KB + K32) + CreateFile2 (KB + K32) + negative error path
    {
        HANDLE hA1 = KB::InvokeCreateFileA(f2A.c_str(), GENERIC_READ | GENERIC_WRITE, 0U, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr).value();
        ASSERT_NE(hA1, INVALID_HANDLE_VALUE);
        ScopedWinHandle g1(hA1);
    }
    {
        HANDLE hA2 = K32::InvokeCreateFileA(f2A.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr).value();
        ASSERT_NE(hA2, INVALID_HANDLE_VALUE);
        ScopedWinHandle g2(hA2);
    }
    {
        HANDLE hW2 = K32::InvokeCreateFileW(f2W.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr).value();
        ASSERT_NE(hW2, INVALID_HANDLE_VALUE);
        ScopedWinHandle g3(hW2);
    }
    {
        CREATEFILE2_EXTENDED_PARAMETERS ex{};
        ex.dwSize = sizeof(ex);
        ex.dwFileAttributes = FILE_ATTRIBUTE_NORMAL;
        HANDLE h2Kb = KB::InvokeCreateFile2(f2W.c_str(), GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING, &ex).value();
        ASSERT_NE(h2Kb, INVALID_HANDLE_VALUE);
        ::CloseHandle(h2Kb);
        HANDLE h2K32 = K32::InvokeCreateFile2(f2W.c_str(), GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING, &ex).value();
        ASSERT_NE(h2K32, INVALID_HANDLE_VALUE);
        ::CloseHandle(h2K32);
    }
    // Negative path: opening non-existent file returns INVALID_HANDLE_VALUE + ERROR_FILE_NOT_FOUND
    EXPECT_EQ(KB::InvokeCreateFileW(dir.ChildPath(L"missing_nope.bin").c_str(), GENERIC_READ, 0U, nullptr, OPEN_EXISTING, 0U, nullptr).value(), INVALID_HANDLE_VALUE);
    EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_FILE_NOT_FOUND));

    // 2. FILE_FLAG_OVERLAPPED async WriteFile/ReadFile + GetOverlappedResult/Ex + WriteFileEx/ReadFileEx APC + CancelIo/Ex
    {
        const std::wstring ovPath = dir.ChildPath(L"overlapped.bin");
        HANDLE hOv = KB::InvokeCreateFileW(
            ovPath.c_str(), GENERIC_READ | GENERIC_WRITE, 0U, nullptr,
            CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, nullptr).value();
        ASSERT_NE(hOv, INVALID_HANDLE_VALUE);
        ScopedWinHandle gOv(hOv);
        ScopedSyncEvent ev(true, false);
        ASSERT_TRUE(ev.Valid());

        OVERLAPPED ov{};
        ov.hEvent = ev.Get();
        const char ovMsg[] = "AsyncOverlappedData!";
        std::uint32_t xfer = 0U;
        const int wr = KB::InvokeWriteFile(hOv, ovMsg, 20U, nullptr, &ov).value();
        if (wr == 0)
        {
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_IO_PENDING));
        }
        EXPECT_NE(KB::InvokeGetOverlappedResult(hOv, &ov, &xfer, TRUE).value(), 0);
        EXPECT_EQ(xfer, 20U);

        ::ResetEvent(ev.Get());
        OVERLAPPED ovR{};
        ovR.hEvent = ev.Get();
        char ovBuf[32]{};
        const int rr = K32::InvokeReadFile(hOv, ovBuf, 20U, nullptr, &ovR).value();
        if (rr == 0)
        {
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_IO_PENDING));
        }
        EXPECT_NE(K32::InvokeGetOverlappedResultEx(hOv, &ovR, &xfer, 5000U, FALSE).value(), 0);
        EXPECT_EQ(xfer, 20U);
        EXPECT_EQ(std::memcmp(ovBuf, ovMsg, 20U), 0);

        // Alertable APC WriteFileEx + ReadFileEx (KB + K32)
        g_apcBytes.store(0U);
        g_apcErr.store(999U);
        OVERLAPPED ovApc{};
        ovApc.Offset = 20U;
        EXPECT_NE(KB::InvokeWriteFileEx(hOv, "APC!", 4U, &ovApc, std::bit_cast<void*>(&FileIoApcRoutine)).value(), 0);
        ::SleepEx(100U, TRUE);
        EXPECT_EQ(g_apcErr.load(), 0U);
        EXPECT_EQ(g_apcBytes.load(), 4U);

        g_apcBytes.store(0U);
        g_apcErr.store(999U);
        char apcBuf[8]{};
        OVERLAPPED ovApcR{};
        ovApcR.Offset = 20U;
        EXPECT_NE(K32::InvokeReadFileEx(hOv, apcBuf, 4U, &ovApcR, std::bit_cast<void*>(&FileIoApcRoutine)).value(), 0);
        ::SleepEx(100U, TRUE);
        EXPECT_EQ(g_apcErr.load(), 0U);
        EXPECT_EQ(g_apcBytes.load(), 4U);
        EXPECT_EQ(std::memcmp(apcBuf, "APC!", 4U), 0);

        // CancelIo / CancelIoEx on idle handle (returns success or ERROR_NOT_FOUND)
        CbNt::Testing::ExpectBoolTrue(KB::InvokeCancelIo(hOv), "InvokeCancelIo");
        CbNt::Testing::ExpectBoolTrue(K32::InvokeCancelIo(hOv), "InvokeCancelIo");
        CbNt::Testing::ExpectValEq(KB::InvokeCancelIoEx(hOv, nullptr), 0ULL, "InvokeCancelIoEx");
        CbNt::Testing::ExpectValEq(K32::InvokeCancelIoEx(hOv, nullptr), 0ULL, "InvokeCancelIoEx");
    }

    // 3. Attributes, Copy, Move, Replace, HardLink, Delete, CreateDirectory/RemoveDirectory, FindFirst/Next/Close (KB + K32)
    {
        EXPECT_NE(KB::InvokeGetFileAttributesW(f1W.c_str()).value(), INVALID_FILE_ATTRIBUTES);
        EXPECT_NE(K32::InvokeGetFileAttributesW(f1W.c_str()).value(), INVALID_FILE_ATTRIBUTES);
        EXPECT_NE(KB::InvokeGetFileAttributesA(f1A.c_str()).value(), INVALID_FILE_ATTRIBUTES);
        EXPECT_NE(K32::InvokeGetFileAttributesA(f1A.c_str()).value(), INVALID_FILE_ATTRIBUTES);

        WIN32_FILE_ATTRIBUTE_DATA fad{};
        EXPECT_NE(KB::InvokeGetFileAttributesExW(f1W.c_str(), GetFileExInfoStandard, &fad).value(), 0);
        EXPECT_NE(K32::InvokeGetFileAttributesExW(f1W.c_str(), GetFileExInfoStandard, &fad).value(), 0);
        EXPECT_NE(KB::InvokeGetFileAttributesExA(f1A.c_str(), GetFileExInfoStandard, &fad).value(), 0);
        EXPECT_NE(K32::InvokeGetFileAttributesExA(f1A.c_str(), GetFileExInfoStandard, &fad).value(), 0);

        EXPECT_NE(KB::InvokeSetFileAttributesW(f1W.c_str(), FILE_ATTRIBUTE_NORMAL).value(), 0);
        EXPECT_NE(K32::InvokeSetFileAttributesW(f1W.c_str(), FILE_ATTRIBUTE_NORMAL).value(), 0);
        EXPECT_NE(KB::InvokeSetFileAttributesA(f1A.c_str(), FILE_ATTRIBUTE_NORMAL).value(), 0);
        EXPECT_NE(K32::InvokeSetFileAttributesA(f1A.c_str(), FILE_ATTRIBUTE_NORMAL).value(), 0);

        const std::wstring cp1W = dir.ChildPath(L"cp1.bin");
        const std::wstring cp2W = dir.ChildPath(L"cp2.bin");
        const std::string cp2A = WideToAnsi(cp2W);
        const std::wstring cp3W = dir.ChildPath(L"cp3.bin");
        const std::wstring mvW = dir.ChildPath(L"mv1.bin");
        const std::string mvA = WideToAnsi(mvW);
        const std::wstring hlW = dir.ChildPath(L"hl1.bin");
        const std::string hlA = WideToAnsi(dir.ChildPath(L"hl2.bin"));

        EXPECT_NE(KB::InvokeCopyFileW(f1W.c_str(), cp1W.c_str(), FALSE).value(), 0);
        EXPECT_NE(K32::InvokeCopyFileW(f1W.c_str(), cp1W.c_str(), FALSE).value(), 0);
        EXPECT_NE(K32::InvokeCopyFileA(f1A.c_str(), cp2A.c_str(), FALSE).value(), 0);
        EXPECT_NE(KB::InvokeCopyFileExW(f1W.c_str(), cp3W.c_str(), nullptr, nullptr, nullptr, 0U).value(), 0);
        EXPECT_NE(K32::InvokeCopyFileExW(f1W.c_str(), cp3W.c_str(), nullptr, nullptr, nullptr, 0U).value(), 0);
        COPYFILE2_EXTENDED_PARAMETERS cp2p{};
        cp2p.dwSize = sizeof(cp2p);
        EXPECT_EQ(KB::InvokeCopyFile2(f1W.c_str(), cp3W.c_str(), &cp2p).value(), S_OK);
        EXPECT_EQ(K32::InvokeCopyFile2(f1W.c_str(), cp3W.c_str(), &cp2p).value(), S_OK);

        EXPECT_NE(KB::InvokeCreateHardLinkW(hlW.c_str(), f1W.c_str(), nullptr).value(), 0);
        EXPECT_NE(K32::InvokeCreateHardLinkA(hlA.c_str(), f1A.c_str(), nullptr).value(), 0);
        EXPECT_NE(KB::InvokeReplaceFileW(cp1W.c_str(), cp3W.c_str(), nullptr, REPLACEFILE_IGNORE_MERGE_ERRORS, nullptr, nullptr).value(), 0);
        EXPECT_NE(KB::InvokeMoveFileExW(cp1W.c_str(), mvW.c_str(), MOVEFILE_REPLACE_EXISTING).value(), 0);
        EXPECT_NE(K32::InvokeMoveFileExA(mvA.c_str(), cp2A.c_str(), MOVEFILE_REPLACE_EXISTING).value(), 0);
        EXPECT_NE(KB::InvokeDeleteFileW(hlW.c_str()).value(), 0);
        EXPECT_NE(K32::InvokeDeleteFileA(hlA.c_str()).value(), 0);
        EXPECT_NE(KB::InvokeDeleteFileA(cp2A.c_str()).value(), 0);

        const std::wstring sd1 = dir.ChildPath(L"sub1");
        const std::string sd1A = WideToAnsi(sd1);
        const std::wstring sd2 = dir.ChildPath(L"sub2");
        EXPECT_NE(KB::InvokeCreateDirectoryW(sd1.c_str(), nullptr).value(), 0);
        EXPECT_NE(KB::InvokeRemoveDirectoryW(sd1.c_str()).value(), 0);
        EXPECT_NE(K32::InvokeCreateDirectoryA(sd1A.c_str(), nullptr).value(), 0);
        EXPECT_NE(K32::InvokeRemoveDirectoryA(sd1A.c_str()).value(), 0);
        EXPECT_NE(KB::InvokeCreateDirectoryExW(dir.Path().c_str(), sd2.c_str(), nullptr).value(), 0);
        EXPECT_NE(K32::InvokeRemoveDirectoryW(sd2.c_str()).value(), 0);

        // FindFirstFile / FindFirstFileEx / FindNextFile / FindClose A/W (KB + K32)
        const std::wstring patW = dir.Path() + L"\\*";
        const std::string patA = WideToAnsi(patW);
        WIN32_FIND_DATAW fdw{};
        HANDLE hfw = KB::InvokeFindFirstFileW(patW.c_str(), &fdw).value();
        ASSERT_NE(hfw, INVALID_HANDLE_VALUE);
        CbNt::Testing::ExpectBoolTrue(KB::InvokeFindNextFileW(hfw, &fdw), "InvokeFindNextFileW");
        EXPECT_NE(KB::InvokeFindClose(hfw).value(), 0);

        hfw = K32::InvokeFindFirstFileExW(patW.c_str(), FindExInfoBasic, &fdw, FindExSearchNameMatch, nullptr, 0U).value();
        ASSERT_NE(hfw, INVALID_HANDLE_VALUE);
        CbNt::Testing::ExpectBoolTrue(K32::InvokeFindNextFileW(hfw, &fdw), "InvokeFindNextFileW");
        EXPECT_NE(K32::InvokeFindClose(hfw).value(), 0);

        WIN32_FIND_DATAA fda{};
        HANDLE hfa = KB::InvokeFindFirstFileA(patA.c_str(), &fda).value();
        ASSERT_NE(hfa, INVALID_HANDLE_VALUE);
        CbNt::Testing::ExpectBoolTrue(KB::InvokeFindNextFileA(hfa, &fda), "InvokeFindNextFileA");
        EXPECT_NE(KB::InvokeFindClose(hfa).value(), 0);

        hfa = K32::InvokeFindFirstFileExA(patA.c_str(), FindExInfoBasic, &fda, FindExSearchNameMatch, nullptr, 0U).value();
        ASSERT_NE(hfa, INVALID_HANDLE_VALUE);
        CbNt::Testing::ExpectBoolTrue(K32::InvokeFindNextFileA(hfa, &fda), "InvokeFindNextFileA");
        EXPECT_NE(K32::InvokeFindClose(hfa).value(), 0);
    }

    EXPECT_LE(leakGuard.DeltaHandles(), 16);
}

TEST(Func_KernelBase32_FileMemAndIpc, PathCchDiskVolumeVersionAndPipeMailslotRoundTrips)
{
    ScopedHandleLeakGuard leakGuard;
    ScopedTempDir dir(L"cbnt_kbp");
    ASSERT_TRUE(dir.Valid());

    // 1. Complete PathCch* family (all 19 KernelBase exports!)
    {
        wchar_t p[MAX_PATH]{};
        wcscpy_s(p, MAX_PATH, L"C:\\Alpha\\Beta");
        EXPECT_EQ(KB::InvokePathCchAddBackslash(p, MAX_PATH).value(), S_OK);
        EXPECT_STREQ(p, L"C:\\Alpha\\Beta\\");
        EXPECT_EQ(KB::InvokePathCchRemoveBackslash(p, MAX_PATH).value(), S_OK);
        EXPECT_STREQ(p, L"C:\\Alpha\\Beta");
        wchar_t* endPtr = nullptr;
        std::size_t rem = 0U;
        EXPECT_EQ(KB::InvokePathCchAddBackslashEx(p, MAX_PATH, &endPtr, &rem).value(), S_OK);
        EXPECT_EQ(KB::InvokePathCchRemoveBackslashEx(p, MAX_PATH, &endPtr, &rem).value(), S_OK);

        EXPECT_EQ(KB::InvokePathCchAppend(p, MAX_PATH, L"file").value(), S_OK);
        EXPECT_STREQ(p, L"C:\\Alpha\\Beta\\file");
        EXPECT_EQ(KB::InvokePathCchAddExtension(p, MAX_PATH, L".txt").value(), S_OK);
        EXPECT_STREQ(p, L"C:\\Alpha\\Beta\\file.txt");
        const wchar_t* extPtr = nullptr;
        EXPECT_EQ(KB::InvokePathCchFindExtension(p, MAX_PATH, &extPtr).value(), S_OK);
        ASSERT_NE(extPtr, nullptr);
        EXPECT_STREQ(extPtr, L".txt");
        EXPECT_EQ(KB::InvokePathCchRenameExtension(p, MAX_PATH, L".dat").value(), S_OK);
        EXPECT_STREQ(p, L"C:\\Alpha\\Beta\\file.dat");
        EXPECT_EQ(KB::InvokePathCchRemoveExtension(p, MAX_PATH).value(), S_OK);
        EXPECT_STREQ(p, L"C:\\Alpha\\Beta\\file");
        EXPECT_EQ(KB::InvokePathCchRemoveFileSpec(p, MAX_PATH).value(), S_OK);
        EXPECT_STREQ(p, L"C:\\Alpha\\Beta");
        EXPECT_EQ(KB::InvokePathCchAppendEx(p, MAX_PATH, L"sub\\..\\leaf", 0U).value(), S_OK);

        wchar_t canon[MAX_PATH]{};
        EXPECT_EQ(KB::InvokePathCchCanonicalize(canon, MAX_PATH, L"C:\\A\\B\\..\\C").value(), S_OK);
        EXPECT_STREQ(canon, L"C:\\A\\C");
        EXPECT_EQ(KB::InvokePathCchCanonicalizeEx(canon, MAX_PATH, L"C:\\A\\B\\..\\D", 0U).value(), S_OK);
        EXPECT_STREQ(canon, L"C:\\A\\D");
        EXPECT_EQ(KB::InvokePathCchCombine(canon, MAX_PATH, L"C:\\Base", L"Rel\\x.bin").value(), S_OK);
        EXPECT_STREQ(canon, L"C:\\Base\\Rel\\x.bin");
        EXPECT_EQ(KB::InvokePathCchCombineEx(canon, MAX_PATH, L"C:\\Base", L"Rel\\y.bin", 0U).value(), S_OK);
        EXPECT_STREQ(canon, L"C:\\Base\\Rel\\y.bin");

        EXPECT_NE(KB::InvokePathCchIsRoot(L"C:\\").value(), 0);
        EXPECT_EQ(KB::InvokePathCchIsRoot(L"C:\\Dir").value(), 0);
        const wchar_t* rootEnd = nullptr;
        EXPECT_EQ(KB::InvokePathCchSkipRoot(L"C:\\Dir\\f", &rootEnd).value(), S_OK);
        EXPECT_STREQ(rootEnd, L"Dir\\f");
        wcscpy_s(p, MAX_PATH, L"\\\\?\\C:\\Dir\\f");
        EXPECT_EQ(KB::InvokePathCchStripPrefix(p, MAX_PATH).value(), S_OK);
        EXPECT_STREQ(p, L"C:\\Dir\\f");
        EXPECT_EQ(KB::InvokePathCchStripToRoot(p, MAX_PATH).value(), S_OK);
        EXPECT_STREQ(p, L"C:\\");
    }

    // 2. Full/Long/Short/TempPath/TempPath2/TempFileName A/W + Disk/Drive/Volume/VersionInfo (KB + K32)
    {
        wchar_t wbuf[MAX_PATH]{};
        char abuf[MAX_PATH]{};
        const std::string dirA = WideToAnsi(dir.Path());
        EXPECT_GT(KB::InvokeGetFullPathNameW(dir.Path().c_str(), MAX_PATH, wbuf, nullptr).value(), 0U);
        EXPECT_GT(K32::InvokeGetFullPathNameW(dir.Path().c_str(), MAX_PATH, wbuf, nullptr).value(), 0U);
        EXPECT_GT(KB::InvokeGetFullPathNameA(dirA.c_str(), MAX_PATH, abuf, nullptr).value(), 0U);
        EXPECT_GT(K32::InvokeGetFullPathNameA(dirA.c_str(), MAX_PATH, abuf, nullptr).value(), 0U);
        EXPECT_GT(KB::InvokeGetLongPathNameW(dir.Path().c_str(), wbuf, MAX_PATH).value(), 0U);
        EXPECT_GT(K32::InvokeGetLongPathNameA(dirA.c_str(), abuf, MAX_PATH).value(), 0U);
        EXPECT_GT(KB::InvokeGetShortPathNameW(dir.Path().c_str(), wbuf, MAX_PATH).value(), 0U);
        EXPECT_GT(K32::InvokeGetShortPathNameW(dir.Path().c_str(), wbuf, MAX_PATH).value(), 0U);
        EXPECT_GT(KB::InvokeGetTempPathW(MAX_PATH, wbuf).value(), 0U);
        EXPECT_GT(K32::InvokeGetTempPathW(MAX_PATH, wbuf).value(), 0U);
        EXPECT_GT(KB::InvokeGetTempPathA(MAX_PATH, abuf).value(), 0U);
        EXPECT_GT(K32::InvokeGetTempPathA(MAX_PATH, abuf).value(), 0U);
        EXPECT_GT(KB::InvokeGetTempPath2W(MAX_PATH, wbuf).value(), 0U);
        EXPECT_GT(K32::InvokeGetTempPath2W(MAX_PATH, wbuf).value(), 0U);
        EXPECT_GT(KB::InvokeGetTempPath2A(MAX_PATH, abuf).value(), 0U);
        EXPECT_GT(K32::InvokeGetTempPath2A(MAX_PATH, abuf).value(), 0U);
        EXPECT_NE(KB::InvokeGetTempFileNameW(dir.Path().c_str(), L"cb", 1U, wbuf).value(), 0U);
        EXPECT_NE(K32::InvokeGetTempFileNameA(dirA.c_str(), "cb", 2U, abuf).value(), 0U);

        // Disk / Drive / Volume queries
        std::uint32_t spc = 0U, bps = 0U, fc = 0U, tc = 0U;
        EXPECT_NE(KB::InvokeGetDiskFreeSpaceW(L"C:\\", &spc, &bps, &fc, &tc).value(), 0);
        EXPECT_GT(bps, 0U);
        EXPECT_NE(K32::InvokeGetDiskFreeSpaceA("C:\\", &spc, &bps, &fc, &tc).value(), 0);
        ULARGE_INTEGER avail{}, tot{}, totFree{};
        EXPECT_NE(KB::InvokeGetDiskFreeSpaceExW(L"C:\\", &avail, &tot, &totFree).value(), 0);
        EXPECT_GT(tot.QuadPart, 0ULL);
        EXPECT_NE(K32::InvokeGetDiskFreeSpaceExA("C:\\", &avail, &tot, &totFree).value(), 0);
        DISK_SPACE_INFORMATION dsi{};
        EXPECT_EQ(KB::InvokeGetDiskSpaceInformationW(L"C:\\", &dsi).value(), S_OK);
        EXPECT_EQ(K32::InvokeGetDiskSpaceInformationW(L"C:\\", &dsi).value(), S_OK);
        EXPECT_NE(KB::InvokeGetDriveTypeW(L"C:\\").value(), DRIVE_NO_ROOT_DIR);
        EXPECT_NE(K32::InvokeGetDriveTypeA("C:\\").value(), DRIVE_NO_ROOT_DIR);
        EXPECT_NE(KB::InvokeGetLogicalDrives().value(), 0U);
        EXPECT_NE(K32::InvokeGetLogicalDrives().value(), 0U);
        EXPECT_GT(KB::InvokeGetLogicalDriveStringsW(MAX_PATH, wbuf).value(), 0U);
        EXPECT_GT(K32::InvokeGetLogicalDriveStringsW(MAX_PATH, wbuf).value(), 0U);

        wchar_t volName[64]{}, fsName[64]{};
        char volNameA[64]{}, fsNameA[64]{};
        std::uint32_t serial = 0U, maxComp = 0U, fsFlags = 0U;
        EXPECT_NE(KB::InvokeGetVolumeInformationW(L"C:\\", volName, 64U, &serial, &maxComp, &fsFlags, fsName, 64U).value(), 0);
        EXPECT_GT(maxComp, 0U);
        EXPECT_NE(K32::InvokeGetVolumeInformationA("C:\\", volNameA, 64U, &serial, &maxComp, &fsFlags, fsNameA, 64U).value(), 0);
        EXPECT_NE(KB::InvokeGetVolumePathNameW(dir.Path().c_str(), wbuf, MAX_PATH).value(), 0);
        wchar_t volGuid[MAX_PATH]{};
        if (KB::InvokeGetVolumeNameForVolumeMountPointW(wbuf, volGuid, MAX_PATH).value() != 0)
        {
            std::uint32_t retLen = 0U;
            wchar_t pathNames[MAX_PATH]{};
            CbNt::Testing::ExpectBoolTrue(KB::InvokeGetVolumePathNamesForVolumeNameW(volGuid, pathNames, MAX_PATH, &retLen), "InvokeGetVolumePathNamesForVolumeNameW");
            CbNt::Testing::ExpectBoolTrue(K32::InvokeGetVolumePathNamesForVolumeNameW(volGuid, pathNames, MAX_PATH, &retLen), "InvokeGetVolumePathNamesForVolumeNameW");
        }
        // Version info on ntdll.dll
        std::uint32_t vh = 0U;
        const std::uint32_t vsz = KB::InvokeGetFileVersionInfoSizeExW(0U, L"ntdll.dll", &vh).value();
        ASSERT_GT(vsz, 0U);
        std::vector<std::uint8_t> vbuf(vsz);
        EXPECT_NE(KB::InvokeGetFileVersionInfoExW(0U, L"ntdll.dll", vh, vsz, vbuf.data()).value(), 0);
    }

    // 3. Anonymous pipes, Named pipes, and Mailslots (KB + K32)
    {
        HANDLE hR = nullptr, hW = nullptr;
        ASSERT_NE(KB::InvokeCreatePipe(&hR, &hW, nullptr, 4096U).value(), 0);
        ScopedWinHandle gR(hR), gW(hW);
        std::uint32_t wr = 0U, rd = 0U, avail = 0U;
        EXPECT_NE(KB::InvokeWriteFile(hW, "PIPE1234", 8U, &wr, nullptr).value(), 0);
        char pk[8]{};
        EXPECT_NE(KB::InvokePeekNamedPipe(hR, pk, 8U, &rd, &avail, nullptr).value(), 0);
        EXPECT_EQ(avail, 8U);
        EXPECT_EQ(std::memcmp(pk, "PIPE1234", 8U), 0);
        EXPECT_NE(K32::InvokePeekNamedPipe(hR, pk, 8U, &rd, &avail, nullptr).value(), 0);
        EXPECT_NE(K32::InvokeReadFile(hR, pk, 8U, &rd, nullptr).value(), 0);
        EXPECT_EQ(rd, 8U);
    }
    {
        ScopedNamedPipePair pipe(false);
        ASSERT_TRUE(pipe.Valid());
        std::uint32_t flags = 0U, outB = 0U, inB = 0U, maxI = 0U;
        EXPECT_NE(KB::InvokeGetNamedPipeInfo(pipe.Server(), &flags, &outB, &inB, &maxI).value(), 0);
        EXPECT_NE(K32::InvokeGetNamedPipeInfo(pipe.Server(), &flags, &outB, &inB, &maxI).value(), 0);
        std::uint32_t mode = PIPE_READMODE_BYTE | PIPE_WAIT;
        EXPECT_NE(KB::InvokeSetNamedPipeHandleState(pipe.Client(), &mode, nullptr, nullptr).value(), 0);
        EXPECT_NE(K32::InvokeSetNamedPipeHandleState(pipe.Client(), &mode, nullptr, nullptr).value(), 0);
        std::uint32_t st = 0U, curI = 0U;
        EXPECT_NE(KB::InvokeGetNamedPipeHandleStateW(pipe.Client(), &st, &curI, nullptr, nullptr, nullptr, 0U).value(), 0);
        EXPECT_NE(K32::InvokeGetNamedPipeHandleStateW(pipe.Client(), &st, &curI, nullptr, nullptr, nullptr, 0U).value(), 0);
        std::uint32_t cpid = 0U, spid = 0U;
        EXPECT_NE(K32::InvokeGetNamedPipeClientProcessId(pipe.Server(), &cpid).value(), 0);
        EXPECT_EQ(cpid, ::GetCurrentProcessId());
        EXPECT_NE(K32::InvokeGetNamedPipeServerProcessId(pipe.Client(), &spid).value(), 0);
        EXPECT_EQ(spid, ::GetCurrentProcessId());
        std::uint32_t wr = 0U, rd = 0U;
        EXPECT_NE(KB::InvokeWriteFile(pipe.Client(), "HELLO_NP", 8U, &wr, nullptr).value(), 0);
        char nb[16]{};
        EXPECT_NE(K32::InvokeReadFile(pipe.Server(), nb, 8U, &rd, nullptr).value(), 0);
        EXPECT_EQ(std::memcmp(nb, "HELLO_NP", 8U), 0);
        EXPECT_NE(KB::InvokeDisconnectNamedPipe(pipe.Server()).value(), 0);
    }
    {
        ScopedMailslotPair ms;
        ASSERT_TRUE(ms.Valid());
        std::uint32_t maxMsg = 0U, nextSz = 0U, msgCnt = 0U, timeout = 0U;
        EXPECT_NE(K32::InvokeSetMailslotInfo(ms.Server(), 100U).value(), 0);
        std::uint32_t wr = 0U;
        EXPECT_NE(K32::InvokeWriteFile(ms.Client(), "MSLOT!", 6U, &wr, nullptr).value(), 0);
        EXPECT_NE(K32::InvokeGetMailslotInfo(ms.Server(), &maxMsg, &nextSz, &msgCnt, &timeout).value(), 0);
        EXPECT_EQ(msgCnt, 1U);
        EXPECT_EQ(nextSz, 6U);
        char mb[16]{};
        std::uint32_t rd = 0U;
        EXPECT_NE(K32::InvokeReadFile(ms.Server(), mb, sizeof(mb), &rd, nullptr).value(), 0);
        EXPECT_EQ(rd, 6U);
        EXPECT_EQ(std::memcmp(mb, "MSLOT!", 6U), 0);
    }

    EXPECT_LE(leakGuard.DeltaHandles(), 16);
}

TEST(Func_KernelBase32_FileMemAndIpc, VirtualMemoryHeapsGlobalLocalFileMappingAndStrings)
{
    ScopedHandleLeakGuard leakGuard;

    // 1. VirtualAlloc/Ex, Protect/Ex, Query/Ex, Lock/Unlock, Free/Ex, WriteWatch, LargePageMinimum (KB + K32)
    {
        EXPECT_GT(KB::InvokeGetLargePageMinimum().value(), 0U);
        EXPECT_GT(K32::InvokeGetLargePageMinimum().value(), 0U);

        void* p1 = KB::InvokeVirtualAlloc(nullptr, 4096U, MEM_COMMIT | MEM_RESERVE | MEM_WRITE_WATCH, PAGE_READWRITE).value();
        ASSERT_NE(p1, nullptr);
        std::memset(p1, 0x5A, 4096U);

        void* dirtyAddrs[4]{};
        std::uintptr_t cnt = 4U;
        std::uint32_t gran = 0U;
        EXPECT_EQ(KB::InvokeGetWriteWatch(0U, p1, 4096U, dirtyAddrs, &cnt, &gran).value(), 0U);
        EXPECT_EQ(cnt, 1U);
        EXPECT_EQ(dirtyAddrs[0], p1);
        EXPECT_EQ(K32::InvokeResetWriteWatch(p1, 4096U).value(), 0U);
        cnt = 4U;
        EXPECT_EQ(K32::InvokeGetWriteWatch(0U, p1, 4096U, dirtyAddrs, &cnt, &gran).value(), 0U);
        EXPECT_EQ(cnt, 0U);

        MEMORY_BASIC_INFORMATION mbi{};
        EXPECT_GT(KB::InvokeVirtualQuery(p1, &mbi, sizeof(mbi)).value(), 0U);
        EXPECT_EQ(mbi.Protect, static_cast<DWORD>(PAGE_READWRITE));
        EXPECT_GT(K32::InvokeVirtualQueryEx(::GetCurrentProcess(), p1, &mbi, sizeof(mbi)).value(), 0U);

        std::uint32_t oldP = 0U;
        EXPECT_NE(KB::InvokeVirtualProtect(p1, 4096U, PAGE_READONLY, &oldP).value(), 0);
        EXPECT_EQ(oldP, static_cast<std::uint32_t>(PAGE_READWRITE));
        EXPECT_NE(K32::InvokeVirtualProtectEx(::GetCurrentProcess(), p1, 4096U, PAGE_READWRITE, &oldP).value(), 0);
        EXPECT_EQ(oldP, static_cast<std::uint32_t>(PAGE_READONLY));

        if (KB::InvokeVirtualLock(p1, 4096U).value() != 0)
        {
            EXPECT_NE(K32::InvokeVirtualUnlock(p1, 4096U).value(), 0);
        }
        EXPECT_NE(KB::InvokeVirtualFree(p1, 0U, MEM_RELEASE).value(), 0);

        void* p2 = K32::InvokeVirtualAllocEx(::GetCurrentProcess(), nullptr, 4096U, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE).value();
        ASSERT_NE(p2, nullptr);
        EXPECT_NE(K32::InvokeVirtualFreeEx(::GetCurrentProcess(), p2, 0U, MEM_RELEASE).value(), 0);

        void* p3 = KB::InvokeVirtualAllocFromApp(nullptr, 4096U, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE).value();
        ASSERT_NE(p3, nullptr);
        EXPECT_NE(K32::InvokeVirtualFree(p3, 0U, MEM_RELEASE).value(), 0);
    }

    // 2. Private Heap full lifecycle (KB + K32)
    {
        EXPECT_NE(KB::InvokeGetProcessHeap().value(), nullptr);
        EXPECT_NE(K32::InvokeGetProcessHeap().value(), nullptr);
        HANDLE heaps[64]{};
        EXPECT_GT(KB::InvokeGetProcessHeaps(64U, heaps).value(), 0U);
        EXPECT_GT(K32::InvokeGetProcessHeaps(64U, heaps).value(), 0U);

        HANDLE hh = KB::InvokeHeapCreate(0U, 65536U, 0U).value();
        ASSERT_NE(hh, nullptr);
        void* b = KB::InvokeHeapAlloc(hh, HEAP_ZERO_MEMORY, 128U).value();
        ASSERT_NE(b, nullptr);
        EXPECT_EQ(KB::InvokeHeapSize(hh, 0U, b).value(), 128U);
        EXPECT_EQ(K32::InvokeHeapSize(hh, 0U, b).value(), 128U);
        EXPECT_NE(KB::InvokeHeapValidate(hh, 0U, b).value(), 0);
        EXPECT_NE(K32::InvokeHeapValidate(hh, 0U, b).value(), 0);
        b = K32::InvokeHeapReAlloc(hh, HEAP_ZERO_MEMORY, b, 256U).value();
        ASSERT_NE(b, nullptr);
        EXPECT_EQ(KB::InvokeHeapSize(hh, 0U, b).value(), 256U);
        EXPECT_NE(KB::InvokeHeapLock(hh).value(), 0);
        PROCESS_HEAP_ENTRY phe{};
        const auto rHwKb = KB::InvokeHeapWalk(hh, &phe).value();
        EXPECT_TRUE(rHwKb != 0 || ::GetLastError() != 0U);
        const auto rHwK32 = K32::InvokeHeapWalk(hh, &phe).value();
        EXPECT_TRUE(rHwK32 != 0 || ::GetLastError() != 0U);
        EXPECT_NE(K32::InvokeHeapUnlock(hh).value(), 0);
        EXPECT_NE(KB::InvokeHeapFree(hh, 0U, b).value(), 0);
        { ::SetLastError(0U); const auto hc = KB::InvokeHeapCompact(hh, 0U); ASSERT_TRUE(hc.has_value()) << "KB::InvokeHeapCompact"; EXPECT_TRUE(*hc != 0U || ::GetLastError() == 0U); EXPECT_EQ(*hc & 7U, 0U); }
        { ::SetLastError(0U); const auto hc = K32::InvokeHeapCompact(hh, 0U); ASSERT_TRUE(hc.has_value()) << "K32::InvokeHeapCompact"; EXPECT_TRUE(*hc != 0U || ::GetLastError() == 0U); EXPECT_EQ(*hc & 7U, 0U); }
        std::uint32_t compat = 0U;
        std::size_t retLen = 0U;
        const auto rHqiKb = KB::InvokeHeapQueryInformation(hh, HeapCompatibilityInformation, &compat, sizeof(compat), &retLen).value();
        EXPECT_TRUE(rHqiKb != 0 || ::GetLastError() != 0U);
        const auto rHqiK32 = K32::InvokeHeapQueryInformation(hh, HeapCompatibilityInformation, &compat, sizeof(compat), &retLen).value();
        EXPECT_TRUE(rHqiK32 != 0 || ::GetLastError() != 0U);
        EXPECT_NE(K32::InvokeHeapDestroy(hh).value(), 0);
    }

    // 3. Global* + Local* memory lifecycle + GlobalMemoryStatusEx (KB + K32)
    {
        MEMORYSTATUSEX ms{};
        ms.dwLength = sizeof(ms);
        EXPECT_NE(KB::InvokeGlobalMemoryStatusEx(&ms).value(), 0);
        EXPECT_GT(ms.ullTotalPhys, 0ULL);
        EXPECT_NE(K32::InvokeGlobalMemoryStatusEx(&ms).value(), 0);

        HGLOBAL hg = KB::InvokeGlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 64U).value();
        ASSERT_NE(hg, nullptr);
        EXPECT_GE(KB::InvokeGlobalSize(hg).value(), 64U);
        EXPECT_GE(K32::InvokeGlobalSize(hg).value(), 64U);
        void* gp = KB::InvokeGlobalLock(hg).value();
        ASSERT_NE(gp, nullptr);
        std::memcpy(gp, "GlobOK", 7U);
        EXPECT_EQ(KB::InvokeGlobalHandle(gp).value(), hg);
        EXPECT_EQ(K32::InvokeGlobalHandle(gp).value(), hg);
        EXPECT_EQ(KB::InvokeGlobalFlags(hg).value() & GMEM_LOCKCOUNT, 1U);
        EXPECT_EQ(K32::InvokeGlobalFlags(hg).value() & GMEM_LOCKCOUNT, 1U);
        CbNt::Testing::ExpectValEq(K32::InvokeGlobalUnlock(hg), 0ULL, "InvokeGlobalUnlock");
        hg = K32::InvokeGlobalReAlloc(hg, 128U, GMEM_MOVEABLE | GMEM_ZEROINIT).value();
        ASSERT_NE(hg, nullptr);
        EXPECT_EQ(KB::InvokeGlobalFree(hg).value(), nullptr);

        HLOCAL hl = KB::InvokeLocalAlloc(LMEM_MOVEABLE | LMEM_ZEROINIT, 64U).value();
        ASSERT_NE(hl, nullptr);
        EXPECT_GE(KB::InvokeLocalSize(hl).value(), 64U);
        EXPECT_GE(K32::InvokeLocalSize(hl).value(), 64U);
        void* lp = KB::InvokeLocalLock(hl).value();
        ASSERT_NE(lp, nullptr);
        EXPECT_EQ(K32::InvokeLocalHandle(lp).value(), hl);
        EXPECT_EQ(KB::InvokeLocalFlags(hl).value() & LMEM_LOCKCOUNT, 1U);
        CbNt::Testing::ExpectValEq(K32::InvokeLocalUnlock(hl), 0ULL, "InvokeLocalUnlock");
        hl = K32::InvokeLocalReAlloc(hl, 128U, LMEM_MOVEABLE | LMEM_ZEROINIT).value();
        ASSERT_NE(hl, nullptr);
        EXPECT_EQ(K32::InvokeLocalFree(hl).value(), nullptr);
    }

    // 4. FileMapping (CreateFileMappingW/A/2, OpenFileMappingW, MapViewOfFile/Ex, FlushViewOfFile, UnmapViewOfFile/Ex)
    {
        const std::wstring mapName = L"Local\\CbNtMap_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        HANDLE hm = KB::InvokeCreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0U, 4096U, mapName.c_str()).value();
        ASSERT_NE(hm, nullptr);
        ScopedWinHandle gHm(hm);

        HANDLE hmOpen = K32::InvokeOpenFileMappingW(FILE_MAP_ALL_ACCESS, FALSE, mapName.c_str()).value();
        ASSERT_NE(hmOpen, nullptr);
        ScopedWinHandle gOpen(hmOpen);

        void* v1 = KB::InvokeMapViewOfFile(hm, FILE_MAP_ALL_ACCESS, 0U, 0U, 4096U).value();
        ASSERT_NE(v1, nullptr);
        void* v2 = K32::InvokeMapViewOfFileEx(hmOpen, FILE_MAP_READ, 0U, 0U, 4096U, nullptr).value();
        ASSERT_NE(v2, nullptr);

        std::memcpy(v1, "SHARED_SECTION_OK", 18U);
        EXPECT_NE(KB::InvokeFlushViewOfFile(v1, 18U).value(), 0);
        EXPECT_NE(K32::InvokeFlushViewOfFile(v1, 18U).value(), 0);
        EXPECT_EQ(std::memcmp(v2, "SHARED_SECTION_OK", 18U), 0);

        EXPECT_NE(KB::InvokeUnmapViewOfFile(v1).value(), 0);
        EXPECT_NE(K32::InvokeUnmapViewOfFileEx(v2, 0U).value(), 0);

        HANDLE hm2 = KB::InvokeCreateFileMapping2(
            INVALID_HANDLE_VALUE, nullptr, FILE_MAP_ALL_ACCESS, PAGE_READWRITE, SEC_COMMIT, 4096ULL, nullptr, nullptr, 0U).value();
        ASSERT_NE(hm2, nullptr);
        ::CloseHandle(hm2);

        HANDLE hmA = K32::InvokeCreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0U, 4096U, nullptr).value();
        ASSERT_NE(hmA, nullptr);
        ::CloseHandle(hmA);
    }

    // 5. Classic lstr* and MulDiv (KB + K32)
    {
        EXPECT_EQ(KB::InvokeMulDiv(10, 3, 2).value(), 15);
        EXPECT_EQ(K32::InvokeMulDiv(10, 3, 2).value(), 15);
        EXPECT_EQ(KB::InvokelstrlenA("CbNt").value(), 4);
        EXPECT_EQ(K32::InvokelstrlenA("CbNt").value(), 4);
        EXPECT_EQ(KB::InvokelstrlenW(L"CbNt").value(), 4);
        EXPECT_EQ(K32::InvokelstrlenW(L"CbNt").value(), 4);
        char ba[32]{};
        wchar_t bw[32]{};
        EXPECT_EQ(K32::InvokelstrcpyA(ba, "Hi").value(), ba);
        EXPECT_EQ(K32::InvokelstrcatA(ba, "!").value(), ba);
        EXPECT_STREQ(ba, "Hi!");
        EXPECT_EQ(KB::InvokelstrcpynA(ba, "Hello", 4).value(), ba);
        EXPECT_STREQ(ba, "Hel");
        EXPECT_EQ(K32::InvokelstrcpyW(bw, L"Hi").value(), bw);
        EXPECT_EQ(K32::InvokelstrcatW(bw, L"!").value(), bw);
        EXPECT_STREQ(bw, L"Hi!");
        EXPECT_EQ(KB::InvokelstrcpynW(bw, L"Hello", 4).value(), bw);
        EXPECT_STREQ(bw, L"Hel");
        EXPECT_EQ(KB::InvokelstrcmpA("abc", "abc").value(), 0);
        EXPECT_EQ(K32::InvokelstrcmpA("abc", "abd").value(), -1);
        EXPECT_EQ(KB::InvokelstrcmpiA("AbC", "aBc").value(), 0);
        EXPECT_EQ(K32::InvokelstrcmpiA("AbC", "aBc").value(), 0);
        EXPECT_EQ(KB::InvokelstrcmpW(L"abc", L"abc").value(), 0);
        EXPECT_EQ(K32::InvokelstrcmpW(L"abc", L"abd").value(), -1);
        EXPECT_EQ(KB::InvokelstrcmpiW(L"AbC", L"aBc").value(), 0);
        EXPECT_EQ(K32::InvokelstrcmpiW(L"AbC", L"aBc").value(), 0);
    }

    EXPECT_LE(leakGuard.DeltaHandles(), 16);
}
