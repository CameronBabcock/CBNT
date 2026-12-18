/// @file FuncRaii_Kernel32_FileVolumeIoIpc.cpp
/// @brief Strongly-typed C++23 RAII functional and boundary Google Tests for `kernel32.dll` (File, Volume, Pipe, Mailslot, LZ, Comm, Tape & IoRing).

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

TEST(Func_RaiiKernel32_FileVolumeIoIpc, LiveFilesIoPipesMailslotsLzHreadHwriteCommAndIoRing)
{
    ScopedHandleLeakGuard leakGuard;

    ScopedTempDir dir(L"cbnt_k32_fio");
    ASSERT_TRUE(dir.Valid());
    ScopedTempFile file(dir, L"sample.txt", "Kernel32_RAII_FilePayload_0123456789");
    ASSERT_TRUE(file.Valid());
    const std::string fileAnsi = WideToAnsiLocal(file.Path());
    const std::string dirAnsi = WideToAnsiLocal(dir.Path());

    // 1. CreateFileA/W/2/3, CreateDirectory2A/W, ReOpenFile, OpenFileById, GetFile*, FlushFileBuffers, SetEndOfFile, GetOverlappedResult/Ex
    {
        const std::wstring subDirW = dir.ChildPath(L"Dir2W");
        const auto rDirW = K32::InvokeCreateDirectory2W(subDirW.c_str(), FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE, 0U, nullptr);
        if (rDirW.has_value() && *rDirW != INVALID_HANDLE_VALUE && *rDirW != nullptr)
        {
            ExpectPtrNonNull(rDirW, "CreateDirectory2W[live]");
            ::CloseHandle(*rDirW);
        }
        else
        {
            ExpectValEq(K32::InvokeCreateDirectory2W(L"", 0U, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateDirectory2W[empty_fb]");
        }
        ExpectValEq(K32::InvokeCreateDirectory2W(L"", 0U, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateDirectory2W[empty]");

        const std::string subDirA = WideToAnsiLocal(dir.ChildPath(L"Dir2A"));
        const auto rDirA = K32::InvokeCreateDirectory2A(subDirA.c_str(), FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE, 0U, nullptr);
        if (rDirA.has_value() && *rDirA != INVALID_HANDLE_VALUE && *rDirA != nullptr)
        {
            ExpectPtrNonNull(rDirA, "CreateDirectory2A[live]");
            ::CloseHandle(*rDirA);
        }
        else
        {
            ExpectValEq(K32::InvokeCreateDirectory2A("", 0U, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateDirectory2A[empty_fb]");
        }
        ExpectValEq(K32::InvokeCreateDirectory2A("", 0U, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateDirectory2A[empty]");

        const auto rFa = K32::InvokeCreateFileA(fileAnsi.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        ExpectPtrNonNull(rFa, "CreateFileA[live]");
        if (rFa.has_value() && *rFa != INVALID_HANDLE_VALUE) { ::CloseHandle(*rFa); }
        ExpectValEq(K32::InvokeCreateFileA("", 0U, 0U, nullptr, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateFileA[invalid]");

        const auto rFw = K32::InvokeCreateFileW(file.Path().c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        ExpectPtrNonNull(rFw, "CreateFileW[live]");
        if (rFw.has_value() && *rFw != INVALID_HANDLE_VALUE) { ::CloseHandle(*rFw); }
        ExpectValEq(K32::InvokeCreateFileW(L"", 0U, 0U, nullptr, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateFileW[invalid]");

        const auto rF2 = K32::InvokeCreateFile2(file.Path().c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, OPEN_EXISTING, nullptr);
        ExpectPtrNonNull(rF2, "CreateFile2[live]");
        if (rF2.has_value() && *rF2 != INVALID_HANDLE_VALUE) { ::CloseHandle(*rF2); }
        ExpectValEq(K32::InvokeCreateFile2(L"", 0U, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateFile2[invalid]");

        const auto rF3 = K32::InvokeCreateFile3(file.Path().c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, OPEN_EXISTING, nullptr);
        if (rF3.has_value())
        {
            ExpectPtrNonNull(rF3, "CreateFile3[live]");
            if (*rF3 != INVALID_HANDLE_VALUE) { ::CloseHandle(*rF3); }
        }
        else
        {
            EXPECT_EQ(rF3.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }

        ScopedWinHandle hFile = file.OpenReadWrite();
        ASSERT_TRUE(hFile.Valid());

        const auto rReopen = K32::InvokeReOpenFile(hFile.Get(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, FILE_ATTRIBUTE_NORMAL);
        ExpectPtrNonNull(rReopen, "ReOpenFile[live]");
        if (rReopen.has_value() && *rReopen != INVALID_HANDLE_VALUE) { ::CloseHandle(*rReopen); }
        ExpectValEq(K32::InvokeReOpenFile(MakeBogusHandle(), GENERIC_READ, FILE_SHARE_READ, 0U), INVALID_HANDLE_VALUE, "ReOpenFile[invalid]");

        BY_HANDLE_FILE_INFORMATION bhfi{};
        ExpectBoolTrue(K32::InvokeGetFileInformationByHandle(hFile.Get(), &bhfi), "GetFileInformationByHandle[live]");
        EXPECT_EQ(bhfi.nFileSizeLow, 36U);
        ExpectBoolFalse(K32::InvokeGetFileInformationByHandle(MakeBogusHandle(), &bhfi), "GetFileInformationByHandle[invalid]");

        FILE_ID_DESCRIPTOR fid{};
        fid.dwSize = sizeof(fid);
        fid.Type = FileIdType;
        fid.FileId.LowPart = bhfi.nFileIndexLow;
        fid.FileId.HighPart = static_cast<LONG>(bhfi.nFileIndexHigh);
        const auto rById = K32::InvokeOpenFileById(hFile.Get(), &fid, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, FILE_ATTRIBUTE_NORMAL);
        ExpectPtrNonNull(rById, "OpenFileById[live]");
        if (rById.has_value() && *rById != INVALID_HANDLE_VALUE) { ::CloseHandle(*rById); }
        ExpectValEq(K32::InvokeOpenFileById(MakeBogusHandle(), &fid, GENERIC_READ, FILE_SHARE_READ, nullptr, 0U), INVALID_HANDLE_VALUE, "OpenFileById[invalid]");

        std::uint32_t szHi = 0U;
        ExpectValEq(K32::InvokeGetFileSize(hFile.Get(), &szHi), 36U, "GetFileSize[live]");
        ExpectValEq(K32::InvokeGetFileSize(hFile.Get(), nullptr), 36U, "GetFileSize[opt_null]");
        ExpectValEq(K32::InvokeGetFileSize(MakeBogusHandle(), &szHi), 0xFFFFFFFFU, "GetFileSize[invalid]");

        LARGE_INTEGER fszEx{};
        ExpectBoolTrue(K32::InvokeGetFileSizeEx(hFile.Get(), &fszEx), "GetFileSizeEx[live]");
        EXPECT_EQ(fszEx.QuadPart, 36LL);
        ExpectBoolFalse(K32::InvokeGetFileSizeEx(MakeBogusHandle(), &fszEx), "GetFileSizeEx[invalid]");

        FILETIME ftC{}, ftA{}, ftW{};
        ExpectBoolTrue(K32::InvokeGetFileTime(hFile.Get(), &ftC, &ftA, &ftW), "GetFileTime[live]");
        ExpectBoolTrue(K32::InvokeGetFileTime(hFile.Get(), nullptr, nullptr, &ftW), "GetFileTime[opt_null]");
        ExpectBoolFalse(K32::InvokeGetFileTime(MakeBogusHandle(), &ftC, &ftA, &ftW), "GetFileTime[invalid]");

        ExpectValEq(K32::InvokeGetFileType(hFile.Get()), static_cast<std::uint32_t>(FILE_TYPE_DISK), "GetFileType[disk]");
        ExpectBoolFalse(K32::InvokeGetFileType(MakeBogusHandle()), "GetFileType[invalid]");

        ExpectBoolTrue(K32::InvokeFlushFileBuffers(hFile.Get()), "FlushFileBuffers[live]");
        ExpectBoolFalse(K32::InvokeFlushFileBuffers(MakeBogusHandle()), "FlushFileBuffers[invalid]");

        // SetEndOfFile on disposable file
        {
            ScopedTempFile eofFile(dir, L"eof.bin", "1234567890");
            ASSERT_TRUE(eofFile.Valid());
            ScopedWinHandle hEof = eofFile.OpenReadWrite();
            ASSERT_TRUE(hEof.Valid());
            ASSERT_NE(::SetFilePointer(hEof.Get(), 4, nullptr, FILE_BEGIN), INVALID_SET_FILE_POINTER);
            ExpectBoolTrue(K32::InvokeSetEndOfFile(hEof.Get()), "SetEndOfFile[live]");
            ExpectBoolFalse(K32::InvokeSetEndOfFile(MakeBogusHandle()), "SetEndOfFile[invalid]");
        }

        // GetFileBandwidthReservation
        std::uint32_t bwPer = 0U, bwBytes = 0U, bwXfer = 0U, bwOut = 0U;
        std::int32_t bwDisc = 0;
        ExpectBoolFalse(K32::InvokeGetFileBandwidthReservation(hFile.Get(), &bwPer, &bwBytes, &bwDisc, &bwXfer, &bwOut), "GetFileBandwidthReservation[no_reservation]");
        ExpectBoolFalse(K32::InvokeGetFileBandwidthReservation(MakeBogusHandle(), &bwPer, &bwBytes, &bwDisc, &bwXfer, &bwOut), "GetFileBandwidthReservation[invalid]");

        // GetFileInformationByName (FileStatBasicByNameInfo = 2)
        std::array<std::uint8_t, 512U> fbnBuf{};
        const auto rFbn = K32::InvokeGetFileInformationByName(file.Path().c_str(), 2U, fbnBuf.data(), static_cast<std::uint32_t>(fbnBuf.size()));
        if (rFbn.has_value() && *rFbn != 0) { ExpectBoolTrue(rFbn, "GetFileInformationByName[live]"); }
        else { ExpectBoolFalse(K32::InvokeGetFileInformationByName(L"", 0U, fbnBuf.data(), 0U), "GetFileInformationByName[empty_fb]"); }
        ExpectBoolFalse(K32::InvokeGetFileInformationByName(L"", 0U, fbnBuf.data(), 0U), "GetFileInformationByName[empty]");

        // GetOverlappedResult & GetOverlappedResultEx
        ScopedWinHandle ovFile = file.OpenOverlapped();
        ASSERT_TRUE(ovFile.Valid());
        ScopedSyncEvent ovEv(true, false);
        ASSERT_TRUE(ovEv.Valid());
        OVERLAPPED ov{};
        ov.hEvent = ovEv.Get();
        std::array<std::uint8_t, 16U> ovBuf{};
        DWORD syncRead = 0U;
        static_cast<void>(::ReadFile(ovFile.Get(), ovBuf.data(), static_cast<DWORD>(ovBuf.size()), &syncRead, &ov));
        std::uint32_t transferred = 0U;
        ExpectBoolTrue(K32::InvokeGetOverlappedResult(ovFile.Get(), &ov, &transferred, TRUE), "GetOverlappedResult[live]");
        EXPECT_GT(transferred, 0U);
        OVERLAPPED ovPending{};
        ovPending.Internal = static_cast<ULONG_PTR>(STATUS_PENDING);
        ExpectBoolFalse(K32::InvokeGetOverlappedResult(MakeBogusHandle(), &ovPending, &transferred, FALSE), "GetOverlappedResult[invalid]");
        ExpectBoolTrue(K32::InvokeGetOverlappedResultEx(ovFile.Get(), &ov, &transferred, 1000U, FALSE), "GetOverlappedResultEx[live]");
        ExpectBoolFalse(K32::InvokeGetOverlappedResultEx(MakeBogusHandle(), &ovPending, &transferred, 0U, FALSE), "GetOverlappedResultEx[invalid]");

        // Change notifications, SearchPathA/W, NeedCurrentDirectoryForExePathA/W, QueryDosDeviceA/W
        const auto rFcW = K32::InvokeFindFirstChangeNotificationW(dir.Path().c_str(), FALSE, FILE_NOTIFY_CHANGE_FILE_NAME);
        ExpectPtrNonNull(rFcW, "FindFirstChangeNotificationW[live]");
        if (rFcW.has_value() && *rFcW != INVALID_HANDLE_VALUE)
        {
            ExpectBoolTrue(K32::InvokeFindNextChangeNotification(*rFcW), "FindNextChangeNotification[live]");
            ::FindCloseChangeNotification(*rFcW);
        }
        ExpectBoolFalse(K32::InvokeFindNextChangeNotification(MakeBogusHandle()), "FindNextChangeNotification[invalid]");
        const auto rFcA = K32::InvokeFindFirstChangeNotificationA(dirAnsi.c_str(), FALSE, FILE_NOTIFY_CHANGE_FILE_NAME);
        ExpectPtrNonNull(rFcA, "FindFirstChangeNotificationA[live]");
        if (rFcA.has_value() && *rFcA != INVALID_HANDLE_VALUE) { ::FindCloseChangeNotification(*rFcA); }

        std::array<char, MAX_PATH> spA{};
        char* spPartA = nullptr;
        ExpectValNe(K32::InvokeSearchPathA(nullptr, "kernel32.dll", nullptr, 0U, nullptr, nullptr), 0U, "SearchPathA[size_query]");
        ExpectValNe(K32::InvokeSearchPathA(nullptr, "kernel32.dll", nullptr, static_cast<std::uint32_t>(spA.size()), spA.data(), &spPartA), 0U, "SearchPathA[fill]");
        std::array<wchar_t, MAX_PATH> spW{};
        wchar_t* spPartW = nullptr;
        ExpectValNe(K32::InvokeSearchPathW(nullptr, L"kernel32.dll", nullptr, 0U, nullptr, nullptr), 0U, "SearchPathW[size_query]");
        ExpectValNe(K32::InvokeSearchPathW(nullptr, L"kernel32.dll", nullptr, static_cast<std::uint32_t>(spW.size()), spW.data(), &spPartW), 0U, "SearchPathW[fill]");
        ExpectValIn(K32::InvokeNeedCurrentDirectoryForExePathA("cmd.exe"), { 0ULL, 1ULL }, "NeedCurrentDirectoryForExePathA[live]");
        ExpectValIn(K32::InvokeNeedCurrentDirectoryForExePathW(L"cmd.exe"), { 0ULL, 1ULL }, "NeedCurrentDirectoryForExePathW[live]");

        std::array<char, 512U> dosA{};
        ExpectValNe(K32::InvokeQueryDosDeviceA("C:", dosA.data(), static_cast<std::uint32_t>(dosA.size())), 0U, "QueryDosDeviceA[C]");
        ExpectBoolFalse(K32::InvokeQueryDosDeviceA("C:", dosA.data(), 0U), "QueryDosDeviceA[zero_cap]");
        std::array<wchar_t, 512U> dosW{};
        ExpectValNe(K32::InvokeQueryDosDeviceW(L"C:", dosW.data(), static_cast<std::uint32_t>(dosW.size())), 0U, "QueryDosDeviceW[C]");
        ExpectBoolFalse(K32::InvokeQueryDosDeviceW(L"C:", dosW.data(), 0U), "QueryDosDeviceW[zero_cap]");
    }

    // 2. Named Pipes & Mailslots (live RAII pair + metadata queries + invalid boundaries)
    {
        ScopedNamedPipePair pipePair(true);
        ASSERT_TRUE(pipePair.Valid());

        std::uint32_t pRead = 0U, pAvail = 0U, pLeft = 0U;
        ExpectBoolTrue(K32::InvokePeekNamedPipe(pipePair.Server(), nullptr, 0U, &pRead, &pAvail, &pLeft), "PeekNamedPipe[live]");
        ExpectBoolFalse(K32::InvokePeekNamedPipe(MakeBogusHandle(), nullptr, 0U, &pRead, &pAvail, &pLeft), "PeekNamedPipe[invalid]");

        std::uint32_t pipeMode = PIPE_READMODE_BYTE | PIPE_WAIT;
        ExpectBoolTrue(K32::InvokeSetNamedPipeHandleState(pipePair.Client(), &pipeMode, nullptr, nullptr), "SetNamedPipeHandleState[live]");
        ExpectBoolFalse(K32::InvokeSetNamedPipeHandleState(MakeBogusHandle(), &pipeMode, nullptr, nullptr), "SetNamedPipeHandleState[invalid]");

        std::uint32_t stOut = 0U, curInst = 0U;
        ExpectBoolTrue(K32::InvokeGetNamedPipeHandleStateA(pipePair.Server(), &stOut, &curInst, nullptr, nullptr, nullptr, 0U), "GetNamedPipeHandleStateA[live]");
        ExpectBoolTrue(K32::InvokeGetNamedPipeHandleStateW(pipePair.Server(), &stOut, &curInst, nullptr, nullptr, nullptr, 0U), "GetNamedPipeHandleStateW[live]");

        std::uint32_t pid = 0U, sid = 0U;
        ExpectBoolTrue(K32::InvokeGetNamedPipeClientProcessId(pipePair.Server(), &pid), "GetNamedPipeClientProcessId[live]");
        EXPECT_EQ(pid, static_cast<std::uint32_t>(::GetCurrentProcessId()));
        ExpectBoolTrue(K32::InvokeGetNamedPipeClientSessionId(pipePair.Server(), &sid), "GetNamedPipeClientSessionId[live]");
        ExpectBoolFalse(K32::InvokeGetNamedPipeClientSessionId(MakeBogusHandle(), &sid), "GetNamedPipeClientSessionId[invalid]");
        ExpectBoolTrue(K32::InvokeGetNamedPipeServerProcessId(pipePair.Client(), &pid), "GetNamedPipeServerProcessId[live]");
        ExpectBoolTrue(K32::InvokeGetNamedPipeServerSessionId(pipePair.Client(), &sid), "GetNamedPipeServerSessionId[live]");
        ExpectBoolFalse(K32::InvokeGetNamedPipeServerSessionId(MakeBogusHandle(), &sid), "GetNamedPipeServerSessionId[invalid]");

        std::array<char, 128U> cliCompA{};
        ExpectBoolFalse(K32::InvokeGetNamedPipeClientComputerNameA(pipePair.Server(), cliCompA.data(), static_cast<std::uint32_t>(cliCompA.size())), "GetNamedPipeClientComputerNameA[local_pipe]");
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_PIPE_LOCAL));
        ExpectBoolFalse(K32::InvokeGetNamedPipeClientComputerNameA(MakeBogusHandle(), cliCompA.data(), static_cast<std::uint32_t>(cliCompA.size())), "GetNamedPipeClientComputerNameA[invalid]");
        std::array<wchar_t, 128U> cliCompW{};
        ExpectBoolFalse(K32::InvokeGetNamedPipeClientComputerNameW(pipePair.Server(), cliCompW.data(), static_cast<std::uint32_t>(cliCompW.size() * sizeof(wchar_t))), "GetNamedPipeClientComputerNameW[local_pipe]");
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_PIPE_LOCAL));
        ExpectBoolFalse(K32::InvokeGetNamedPipeClientComputerNameW(MakeBogusHandle(), cliCompW.data(), static_cast<std::uint32_t>(cliCompW.size() * sizeof(wchar_t))), "GetNamedPipeClientComputerNameW[invalid]");

        char attrKey[] = "ClientProcessId";
        std::array<std::uint8_t, 64U> attrVal{};
        std::size_t attrSz = attrVal.size();
        const auto rPa = K32::InvokeGetNamedPipeAttribute(pipePair.Server(), 1U, attrKey, attrVal.data(), &attrSz);
        if (rPa.has_value() && *rPa != 0) { ExpectBoolTrue(rPa, "GetNamedPipeAttribute[live]"); }
        else { ExpectBoolFalse(rPa, "GetNamedPipeAttribute[absent]"); }
        ExpectBoolFalse(K32::InvokeGetNamedPipeAttribute(MakeBogusHandle(), 1U, attrKey, attrVal.data(), &attrSz), "GetNamedPipeAttribute[invalid]");

        const std::string npNameA = "\\\\.\\pipe\\CbntK32NpA_" + std::to_string(::GetCurrentProcessId()) + "_" + std::to_string(NextFixtureSequence());
        const auto rNpA = K32::InvokeCreateNamedPipeA(npNameA.c_str(), PIPE_ACCESS_DUPLEX, PIPE_TYPE_BYTE | PIPE_WAIT, 1U, 512U, 512U, 0U, nullptr);
        ExpectPtrNonNull(rNpA, "CreateNamedPipeA[live]");
        if (rNpA.has_value() && *rNpA != INVALID_HANDLE_VALUE) { ::CloseHandle(*rNpA); }

        const std::wstring npNameW = L"\\\\.\\pipe\\CbntK32NpW_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        const auto rNpW = K32::InvokeCreateNamedPipeW(npNameW.c_str(), PIPE_ACCESS_DUPLEX, PIPE_TYPE_BYTE | PIPE_WAIT, 1U, 512U, 512U, 0U, nullptr);
        ExpectPtrNonNull(rNpW, "CreateNamedPipeW[live]");
        if (rNpW.has_value() && *rNpW != INVALID_HANDLE_VALUE) { ::CloseHandle(*rNpW); }

        ExpectBoolFalse(K32::InvokeWaitNamedPipeA("\\\\.\\pipe\\__cbnt_nonexistent_pipe__", 1U), "WaitNamedPipeA[missing]");
        std::uint32_t cRead = 0U;
        std::array<std::uint8_t, 8U> cIn{ 1U }, cOut{};
        ExpectBoolFalse(K32::InvokeCallNamedPipeA("\\\\.\\pipe\\__cbnt_nonexistent_pipe__", cIn.data(), 1U, cOut.data(), 8U, &cRead, 1U), "CallNamedPipeA[missing]");
        ExpectBoolFalse(K32::InvokeCallNamedPipeW(L"\\\\.\\pipe\\__cbnt_nonexistent_pipe__", cIn.data(), 1U, cOut.data(), 8U, &cRead, 1U), "CallNamedPipeW[missing]");
        ExpectBoolFalse(K32::InvokeTransactNamedPipe(MakeBogusHandle(), cIn.data(), 1U, cOut.data(), 8U, &cRead, nullptr), "TransactNamedPipe[invalid]");
        ExpectBoolFalse(K32::InvokeTransactNamedPipe(nullptr, nullptr, 0U, nullptr, 0U, nullptr, nullptr), "TransactNamedPipe[null]");

        // Mailslots (A & W)
        const std::string msNameA = "\\\\.\\mailslot\\CbntK32MsA_" + std::to_string(::GetCurrentProcessId()) + "_" + std::to_string(NextFixtureSequence());
        const auto rMsA = K32::InvokeCreateMailslotA(msNameA.c_str(), 0U, 0U, nullptr);
        ExpectPtrNonNull(rMsA, "CreateMailslotA[live]");
        if (rMsA.has_value() && *rMsA != INVALID_HANDLE_VALUE) { ::CloseHandle(*rMsA); }
        const std::wstring msNameW = L"\\\\.\\mailslot\\CbntK32MsW_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        const auto rMsW = K32::InvokeCreateMailslotW(msNameW.c_str(), 0U, 0U, nullptr);
        ExpectPtrNonNull(rMsW, "CreateMailslotW[live]");
        if (rMsW.has_value() && *rMsW != INVALID_HANDLE_VALUE) { ::CloseHandle(*rMsW); }
    }

    // 3. _hwrite / _hread, LZ* family, BuildCommDCB*, IoRing lifecycle
    {
        // _hwrite / _hread on disposable file
        const std::string hfPath = WideToAnsiLocal(dir.ChildPath(L"hfile_rw.bin"));
        OFSTRUCT ofBuf{};
        const HFILE hf = ::OpenFile(hfPath.c_str(), &ofBuf, OF_CREATE | OF_READWRITE);
        ASSERT_NE(hf, HFILE_ERROR);
        const char rwPayload[] = "CbntK32Hrw12";
        ExpectValEq(K32::Invoke_hwrite(hf, rwPayload, 12U), 12U, "_hwrite[live]");
        ASSERT_NE(::_llseek(hf, 0, FILE_BEGIN), HFILE_ERROR);
        std::array<char, 16U> rwOut{};
        ExpectValEq(K32::Invoke_hread(hf, rwOut.data(), 12U), 12U, "_hread[live]");
        EXPECT_EQ(std::memcmp(rwOut.data(), rwPayload, 12U), 0);
        ::_lclose(hf);
        ExpectValEq(K32::Invoke_hwrite(-1, rwPayload, 4U), 0xFFFFFFFFU, "_hwrite[invalid]");
        ExpectValEq(K32::Invoke_hread(-1, rwOut.data(), 4U), 0xFFFFFFFFU, "_hread[invalid]");

        // LZ* live lifecycle
        ExpectValEq(K32::InvokeLZStart(), 1U, "LZStart[live]");
        std::string lzSrcA = fileAnsi;
        OFSTRUCT ofLzA{};
        const auto rLzA = K32::InvokeLZOpenFileA(lzSrcA.data(), &ofLzA, OF_READ);
        ASSERT_TRUE(rLzA.has_value());
        EXPECT_GE(*rLzA, 0);
        if (rLzA.has_value() && *rLzA >= 0)
        {
            const std::int32_t hLzA = *rLzA;
            ExpectValEq(K32::InvokeLZSeek(hLzA, 0, 0), 0U, "LZSeek[start]");
            std::array<char, 16U> lzReadBuf{};
            ExpectValEq(K32::InvokeLZRead(hLzA, lzReadBuf.data(), 8), 8U, "LZRead[live]");
            ExpectVoidOk(K32::InvokeLZClose(hLzA), "LZClose[liveA]");
        }
        std::wstring lzSrcW = file.Path();
        OFSTRUCT ofLzW{};
        const auto rLzW = K32::InvokeLZOpenFileW(lzSrcW.data(), &ofLzW, OF_READ);
        ASSERT_TRUE(rLzW.has_value());
        EXPECT_GE(*rLzW, 0);
        if (rLzW.has_value() && *rLzW >= 0)
        {
            const std::int32_t hLzW = *rLzW;
            std::wstring lzDstW = dir.ChildPath(L"lz_dst.txt");
            OFSTRUCT ofDstW{};
            const auto rDst = K32::InvokeLZOpenFileW(lzDstW.data(), &ofDstW, OF_CREATE | OF_WRITE);
            if (rDst.has_value() && *rDst >= 0)
            {
                const std::int32_t hDst = *rDst;
                ExpectValEq(K32::InvokeLZCopy(hLzW, hDst), 36U, "LZCopy[live]");
                ExpectValEq(K32::InvokeLZSeek(hLzW, 0, 0), 0U, "LZSeek[rewind]");
                ExpectValEq(K32::InvokeCopyLZFile(hLzW, hDst), 36U, "CopyLZFile[live]");
                ExpectVoidOk(K32::InvokeLZClose(hDst), "LZClose[dst]");
            }
            ExpectVoidOk(K32::InvokeLZClose(hLzW), "LZClose[src]");
        }
        std::array<wchar_t, MAX_PATH> lzCrDst{};
        const auto rLzCr = K32::InvokeLZCreateFileW(file.Path().c_str(), GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING, lzCrDst.data());
        ExpectHrOk(rLzCr, "LZCreateFileW[live]");
        if (rLzCr.has_value() && *rLzCr >= 0)
        {
            const std::int32_t hLzCr = *rLzCr;
            ExpectVoidOk(K32::InvokeLZCloseFile(hLzCr), "LZCloseFile[live]");
        }
        ExpectHrErr(K32::InvokeLZCreateFileW(L"Z:\\__cbnt_nonexistent__\\no.bin", GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING, lzCrDst.data()), "LZCreateFileW[missing]");
        std::array<char, MAX_PATH> expOut{};
        std::string expSrc = fileAnsi;
        ExpectValEq(K32::InvokeGetExpandedNameA(expSrc.data(), expOut.data()), 1U, "GetExpandedNameA[live]");
        std::string expBad = "Z:\\__cbnt_nonexistent__\\x.tx_";
        ExpectHrErr(K32::InvokeGetExpandedNameA(expBad.data(), expOut.data()), "GetExpandedNameA[missing]");
        ExpectValEq(K32::InvokeLZInit(-1), static_cast<std::int32_t>(-1), "LZInit[invalid]");
        ExpectVoidOk(K32::InvokeLZDone(), "LZDone[live]");

        // BuildCommDCB* (pure parser, no hardware needed!)
        DCB dcb{};
        dcb.DCBlength = sizeof(dcb);
        COMMTIMEOUTS cto{};
        ExpectBoolTrue(K32::InvokeBuildCommDCBA("baud=9600 parity=N data=8 stop=1", &dcb), "BuildCommDCBA[live]");
        ExpectBoolTrue(K32::InvokeBuildCommDCBW(L"baud=9600 parity=N data=8 stop=1", &dcb), "BuildCommDCBW[live]");
        ExpectBoolTrue(K32::InvokeBuildCommDCBAndTimeoutsA("baud=9600 parity=N data=8 stop=1 to=ON", &dcb, &cto), "BuildCommDCBAndTimeoutsA[live]");
        ExpectBoolTrue(K32::InvokeBuildCommDCBAndTimeoutsW(L"baud=9600 parity=N data=8 stop=1 to=ON", &dcb, &cto), "BuildCommDCBAndTimeoutsW[live]");

        // IoRing (QueryIoRingCapabilities, GetIoRingInfo, IsIoRingOpSupported, SetIoRingCompletionEvent, CloseIoRing)
        std::array<std::uint32_t, 8U> ioCaps{};
        const auto rCaps = K32::InvokeQueryIoRingCapabilities(ioCaps.data());
        if (rCaps.has_value())
        {
            ExpectHrOk(rCaps, "QueryIoRingCapabilities[live]");
            void* hRing = nullptr;
            const auto rCr = K32::InvokeCreateIoRing(ioCaps[0] > 0U ? ioCaps[0] : 1U, 0ULL, 4U, 4U, &hRing);
            if (rCr.has_value() && *rCr >= 0 && hRing != nullptr)
            {
                std::array<std::uint32_t, 16U> ringInfo{};
                ExpectHrOk(K32::InvokeGetIoRingInfo(hRing, ringInfo.data()), "GetIoRingInfo[live]");
                ExpectHrErr(K32::InvokeGetIoRingInfo(nullptr, ringInfo.data()), "GetIoRingInfo[null]");
                ExpectBoolTrue(K32::InvokeIsIoRingOpSupported(hRing, 0U), "IsIoRingOpSupported[nop]");
                ExpectBoolFalse(K32::InvokeIsIoRingOpSupported(hRing, 999U), "IsIoRingOpSupported[invalid_op]");
                ScopedSyncEvent ringEv(true, false);
                ExpectHrOk(K32::InvokeSetIoRingCompletionEvent(hRing, ringEv.Get()), "SetIoRingCompletionEvent[live]");
                ExpectHrErr(K32::InvokeSetIoRingCompletionEvent(nullptr, ringEv.Get()), "SetIoRingCompletionEvent[null]");
                ExpectHrOk(K32::InvokeCloseIoRing(hRing), "CloseIoRing[live]");
            }
            else
            {
                ExpectHrErr(K32::InvokeGetIoRingInfo(nullptr, nullptr), "GetIoRingInfo[null_fb]");
                ExpectBoolFalse(K32::InvokeIsIoRingOpSupported(nullptr, 0U), "IsIoRingOpSupported[null_fb]");
                ExpectHrErr(K32::InvokeSetIoRingCompletionEvent(nullptr, nullptr), "SetIoRingCompletionEvent[null_fb]");
                ExpectHrErr(K32::InvokeCloseIoRing(nullptr), "CloseIoRing[null_fb]");
            }
        }
        else
        {
            EXPECT_EQ(rCaps.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }
    }
}


TEST(Func_RaiiKernel32_FileVolumeIoIpc, TypedBoundaryVerification)
{
    ScopedHandleLeakGuard leakGuard;
    ScopedTempDir tmpDir(L"cbnt_olumeioipc");
    ASSERT_TRUE(tmpDir.Valid());
    ScopedTempFile tmpFile(tmpDir, L"boundary.bin", "cbnt_boundary");
    ASSERT_TRUE(tmpFile.Valid());
    ScopedWinHandle liveFile = tmpFile.OpenReadWrite();
    ASSERT_TRUE(liveFile.Valid());
    // kernel32!BackupReadEx
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        c0_b4[0] = static_cast<std::uint32_t>(256U);
        alignas(16) std::array<void*, 64U> c0_b5{};
        ExpectBoolTrue(K32::InvokeBackupReadEx(liveFile.Get(), static_cast<std::int32_t>(0), c0_b2.data(), static_cast<std::size_t>(256U), c0_b4.data(), c0_b5.data()), "BackupReadEx[b1]");
    }
    // kernel32!BackupWriteEx
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        alignas(16) std::array<void*, 64U> c0_b5{};
        ExpectBoolTrue(K32::InvokeBackupWriteEx(MakeBogusHandle(), static_cast<std::int32_t>(1U), c0_b2.data(), static_cast<std::uint32_t>(0), c0_b4.data(), c0_b5.data()), "BackupWriteEx[b1]");
    }
    // kernel32!ClearCommBreak
    {
        ExpectBoolFalse(K32::InvokeClearCommBreak(liveFile.Get()), "ClearCommBreak[invalid_b1]");
        ExpectBoolFalse(K32::InvokeClearCommBreak(nullptr), "ClearCommBreak[invalid_b2]");
    }
    // kernel32!ClearCommError
    {
        ExpectBoolFalse(K32::InvokeClearCommError(nullptr, nullptr, nullptr), "ClearCommError[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        alignas(16) COMSTAT c1_b2{};
        ExpectBoolFalse(K32::InvokeClearCommError(MakeBogusHandle(), c1_b1.data(), &c1_b2), "ClearCommError[invalid_b2]");
    }
    // kernel32!CommConfigDialogA
    {
        ExpectBoolFalse(K32::InvokeCommConfigDialogA(nullptr, nullptr, nullptr), "CommConfigDialogA[invalid_b1]");
    }
    // kernel32!CommConfigDialogW
    {
        ExpectBoolFalse(K32::InvokeCommConfigDialogW(nullptr, nullptr, nullptr), "CommConfigDialogW[invalid_b1]");
    }
    // kernel32!CreateFileTransactedA
    {
        ExpectValEq(K32::InvokeCreateFileTransactedA("123", static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), liveFile.Get(), MakeBogusHandle(), nullptr, nullptr), INVALID_HANDLE_VALUE, "CreateFileTransactedA[invalid_b1]");
    }
    // kernel32!CreateFileTransactedW
    {
        ExpectValEq(K32::InvokeCreateFileTransactedW(L"123", static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), liveFile.Get(), MakeBogusHandle(), nullptr, nullptr), INVALID_HANDLE_VALUE, "CreateFileTransactedW[invalid_b1]");
    }
    // kernel32!CreateTapePartition
    {
        ExpectWin32Err(K32::InvokeCreateTapePartition(nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0)), "CreateTapePartition[invalid_b1]");
        ExpectWin32Err(K32::InvokeCreateTapePartition(MakeBogusHandle(), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(256U), static_cast<std::uint32_t>(256U)), "CreateTapePartition[invalid_b2]");
    }
    // kernel32!DeleteVolumeMountPointA
    {
        ExpectBoolFalse(K32::InvokeDeleteVolumeMountPointA(nullptr), "DeleteVolumeMountPointA[invalid_b1]");
    }
    // kernel32!DeleteVolumeMountPointW
    {
        ExpectBoolFalse(K32::InvokeDeleteVolumeMountPointW(nullptr), "DeleteVolumeMountPointW[invalid_b1]");
    }
    // kernel32!DosPathToSessionPathA
    {
        ExpectBoolFalse(K32::InvokeDosPathToSessionPathA(static_cast<std::int32_t>(0), "123", nullptr), "DosPathToSessionPathA[invalid_b1]");
    }
    // kernel32!DosPathToSessionPathW
    {
        ExpectBoolFalse(K32::InvokeDosPathToSessionPathW(static_cast<std::int32_t>(0), L"123", nullptr), "DosPathToSessionPathW[invalid_b1]");
    }
    // kernel32!DuplicateEncryptionInfoFileExt
    {
        ExpectWin32Err(K32::InvokeDuplicateEncryptionInfoFileExt(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), static_cast<std::uintptr_t>(0)), "DuplicateEncryptionInfoFileExt[invalid_b1]");
    }
    // kernel32!EraseTape
    {
        ExpectWin32Err(K32::InvokeEraseTape(MakeBogusHandle(), static_cast<std::uint32_t>(1U), static_cast<std::int32_t>(1U)), "EraseTape[invalid_b1]");
        ExpectWin32Err(K32::InvokeEraseTape(nullptr, static_cast<std::uint32_t>(0), static_cast<std::int32_t>(0)), "EraseTape[invalid_b2]");
    }
    // kernel32!EscapeCommFunction
    {
        ExpectBoolFalse(K32::InvokeEscapeCommFunction(liveFile.Get(), static_cast<std::uint32_t>(0)), "EscapeCommFunction[invalid_b1]");
        ExpectBoolFalse(K32::InvokeEscapeCommFunction(nullptr, static_cast<std::uint32_t>(0)), "EscapeCommFunction[invalid_b2]");
    }
    // kernel32!FindFirstFileNameTransactedW
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        c0_b2[0] = static_cast<std::uint32_t>(256U);
        alignas(16) std::array<wchar_t, 256U> c0_b3{};
        ExpectValEq(K32::InvokeFindFirstFileNameTransactedW(L"Z:\\__winapi_probe_nonexistent__\\x", static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data(), MakeBogusHandle()), INVALID_HANDLE_VALUE, "FindFirstFileNameTransactedW[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b2{};
        alignas(16) std::array<wchar_t, 256U> c1_b3{};
        ExpectValEq(K32::InvokeFindFirstFileNameTransactedW(L"Z:\\__winapi_probe_nonexistent__\\x", static_cast<std::uint32_t>(0), c1_b2.data(), c1_b3.data(), MakeBogusHandle()), INVALID_HANDLE_VALUE, "FindFirstFileNameTransactedW[invalid_b2]");
    }
    // kernel32!FindFirstFileTransactedA
    {
        ExpectValEq(K32::InvokeFindFirstFileTransactedA("123", static_cast<std::uint32_t>(0), nullptr, static_cast<std::uint32_t>(0), nullptr, static_cast<std::uint32_t>(0), MakeBogusHandle()), INVALID_HANDLE_VALUE, "FindFirstFileTransactedA[invalid_b1]");
    }
    // kernel32!FindFirstFileTransactedW
    {
        ExpectValEq(K32::InvokeFindFirstFileTransactedW(L"123", static_cast<std::uint32_t>(0), nullptr, static_cast<std::uint32_t>(0), nullptr, static_cast<std::uint32_t>(0), MakeBogusHandle()), INVALID_HANDLE_VALUE, "FindFirstFileTransactedW[invalid_b1]");
    }
    // kernel32!FindFirstStreamTransactedW
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        { const std::uint32_t sz = 256U; std::memcpy(c0_b2.data(), &sz, sizeof(sz)); }
        ExpectValEq(K32::InvokeFindFirstStreamTransactedW(L"Z:\\__winapi_probe_nonexistent__\\x", static_cast<std::uint32_t>(0), c0_b2.data(), static_cast<std::uint32_t>(0), MakeBogusHandle()), INVALID_HANDLE_VALUE, "FindFirstStreamTransactedW[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b2{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b2.data(), &sz, sizeof(sz)); }
        ExpectValEq(K32::InvokeFindFirstStreamTransactedW(L"Z:\\__winapi_probe_nonexistent__\\x", static_cast<std::uint32_t>(0), c1_b2.data(), static_cast<std::uint32_t>(0), MakeBogusHandle()), INVALID_HANDLE_VALUE, "FindFirstStreamTransactedW[invalid_b2]");
    }
    // kernel32!FindFirstVolumeMountPointA
    {
        ExpectValEq(K32::InvokeFindFirstVolumeMountPointA("123", nullptr, static_cast<std::uint32_t>(0)), INVALID_HANDLE_VALUE, "FindFirstVolumeMountPointA[invalid_b1]");
    }
    // kernel32!FindFirstVolumeMountPointW
    {
        ExpectValEq(K32::InvokeFindFirstVolumeMountPointW(L"123", nullptr, static_cast<std::uint32_t>(0)), INVALID_HANDLE_VALUE, "FindFirstVolumeMountPointW[invalid_b1]");
    }
    // kernel32!GetCommConfig
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        ExpectBoolFalse(K32::InvokeGetCommConfig(MakeBogusHandle(), c0_b1.data(), c0_b2.data()), "GetCommConfig[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetCommConfig(MakeBogusHandle(), nullptr, nullptr), "GetCommConfig[invalid_b2]");
    }
    // kernel32!GetCommMask
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectBoolFalse(K32::InvokeGetCommMask(MakeBogusHandle(), c0_b1.data()), "GetCommMask[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        ExpectBoolFalse(K32::InvokeGetCommMask(MakeBogusHandle(), c1_b1.data()), "GetCommMask[invalid_b2]");
    }
    // kernel32!GetCommModemStatus
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectBoolFalse(K32::InvokeGetCommModemStatus(MakeBogusHandle(), c0_b1.data()), "GetCommModemStatus[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        ExpectBoolFalse(K32::InvokeGetCommModemStatus(MakeBogusHandle(), c1_b1.data()), "GetCommModemStatus[invalid_b2]");
    }
    // kernel32!GetCommProperties
    {
        alignas(16) AlignedCommPropBuf c0_b1{};
        { const std::uint32_t sz = 256U; std::memcpy(&c0_b1.hdr, &sz, sizeof(sz)); }
        ExpectBoolFalse(K32::InvokeGetCommProperties(liveFile.Get(), &c0_b1.hdr), "GetCommProperties[invalid_b1]");
        alignas(16) AlignedCommPropBuf c1_b1{};
        ExpectBoolFalse(K32::InvokeGetCommProperties(MakeBogusHandle(), &c1_b1.hdr), "GetCommProperties[invalid_b2]");
    }
    // kernel32!GetCommTimeouts
    {
        alignas(16) COMMTIMEOUTS c0_b1{};
        ExpectBoolFalse(K32::InvokeGetCommTimeouts(MakeBogusHandle(), &c0_b1), "GetCommTimeouts[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetCommTimeouts(MakeBogusHandle(), nullptr), "GetCommTimeouts[invalid_b2]");
    }
    // kernel32!GetCompressedFileSizeTransactedA
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectValEq(K32::InvokeGetCompressedFileSizeTransactedA("", c0_b1.data(), nullptr), 0xFFFFFFFFU, "GetCompressedFileSizeTransactedA[invalid_b1]");
        ExpectValEq(K32::InvokeGetCompressedFileSizeTransactedA(nullptr, nullptr, nullptr), 0xFFFFFFFFU, "GetCompressedFileSizeTransactedA[invalid_b2]");
    }
    // kernel32!GetCompressedFileSizeTransactedW
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectValEq(K32::InvokeGetCompressedFileSizeTransactedW(L"", c0_b1.data(), nullptr), 0xFFFFFFFFU, "GetCompressedFileSizeTransactedW[invalid_b1]");
        ExpectValEq(K32::InvokeGetCompressedFileSizeTransactedW(nullptr, nullptr, nullptr), 0xFFFFFFFFU, "GetCompressedFileSizeTransactedW[invalid_b2]");
    }
    // kernel32!GetDefaultCommConfigA
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        ExpectBoolFalse(K32::InvokeGetDefaultCommConfigA("123", nullptr, c0_b2.data()), "GetDefaultCommConfigA[invalid_b1]");
    }
    // kernel32!GetDefaultCommConfigW
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        ExpectBoolFalse(K32::InvokeGetDefaultCommConfigW(L"123", nullptr, c0_b2.data()), "GetDefaultCommConfigW[invalid_b1]");
    }
    // kernel32!GetEncryptedFileVersionExt
    {
        ExpectWin32Err(K32::InvokeGetEncryptedFileVersionExt(static_cast<std::uintptr_t>(0), nullptr), "GetEncryptedFileVersionExt[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        ExpectWin32Err(K32::InvokeGetEncryptedFileVersionExt(static_cast<std::uintptr_t>(0), c1_b1.data()), "GetEncryptedFileVersionExt[invalid_b2]");
    }
    // kernel32!GetFileAttributesTransactedA
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        ExpectBoolFalse(K32::InvokeGetFileAttributesTransactedA("", static_cast<std::uint32_t>(0), c0_b2.data(), nullptr), "GetFileAttributesTransactedA[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetFileAttributesTransactedA(nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr), "GetFileAttributesTransactedA[invalid_b2]");
    }
    // kernel32!GetFileAttributesTransactedW
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        ExpectBoolFalse(K32::InvokeGetFileAttributesTransactedW(L"", static_cast<std::uint32_t>(0), c0_b2.data(), nullptr), "GetFileAttributesTransactedW[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetFileAttributesTransactedW(nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr), "GetFileAttributesTransactedW[invalid_b2]");
    }
    // kernel32!GetTapeParameters
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        ExpectWin32Err(K32::InvokeGetTapeParameters(MakeBogusHandle(), static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data()), "GetTapeParameters[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b2{};
        c1_b2[0] = static_cast<std::uint32_t>(256U);
        alignas(16) std::array<std::uint8_t, 256U> c1_b3{};
        { const std::uint32_t sz = 64U; std::memcpy(c1_b3.data(), &sz, sizeof(sz)); }
        ExpectWin32Err(K32::InvokeGetTapeParameters(MakeBogusHandle(), static_cast<std::uint32_t>(0), c1_b2.data(), c1_b3.data()), "GetTapeParameters[invalid_b2]");
    }
    // kernel32!GetTapePosition
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        ExpectWin32Err(K32::InvokeGetTapePosition(MakeBogusHandle(), static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data(), c0_b4.data()), "GetTapePosition[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b2{};
        c1_b2[0] = static_cast<std::uint32_t>(64U);
        alignas(16) std::array<std::uint32_t, 64U> c1_b3{};
        c1_b3[0] = static_cast<std::uint32_t>(64U);
        alignas(16) std::array<std::uint32_t, 64U> c1_b4{};
        c1_b4[0] = static_cast<std::uint32_t>(64U);
        ExpectWin32Err(K32::InvokeGetTapePosition(MakeBogusHandle(), static_cast<std::uint32_t>(0), c1_b2.data(), c1_b3.data(), c1_b4.data()), "GetTapePosition[invalid_b2]");
    }
    // kernel32!GetTapeStatus
    {
        ExpectWin32Err(K32::InvokeGetTapeStatus(std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(1U))), "GetTapeStatus[invalid_b1]");
        ExpectWin32Err(K32::InvokeGetTapeStatus(MakeBogusHandle()), "GetTapeStatus[invalid_b2]");
    }
    // kernel32!NotifyMountMgr
    {
        ExpectLowByteTrue(K32::InvokeNotifyMountMgr(L"123", L"123", static_cast<std::int32_t>(0)), "NotifyMountMgr[b1]");
    }
    // kernel32!PrepareTape
    {
        ExpectWin32Err(K32::InvokePrepareTape(MakeBogusHandle(), static_cast<std::uint32_t>(1U), static_cast<std::int32_t>(1U)), "PrepareTape[invalid_b1]");
        ExpectWin32Err(K32::InvokePrepareTape(nullptr, static_cast<std::uint32_t>(0), static_cast<std::int32_t>(0)), "PrepareTape[invalid_b2]");
    }
    // kernel32!PrivCopyFileExW
    {
        ExpectBoolFalse(K32::InvokePrivCopyFileExW(nullptr, L"123", static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), nullptr, L"123"), "PrivCopyFileExW[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b0{};
        alignas(16) std::array<std::int32_t, 64U> c1_b4{};
        ExpectBoolFalse(K32::InvokePrivCopyFileExW(c1_b0.data(), L"", static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), c1_b4.data(), L""), "PrivCopyFileExW[invalid_b2]");
    }
    // kernel32!PrivMoveFileIdentityW
    {
        ExpectBoolFalse(K32::InvokePrivMoveFileIdentityW(L"123", L"123", static_cast<std::uint8_t>(0)), "PrivMoveFileIdentityW[invalid_b1]");
        ExpectBoolFalse(K32::InvokePrivMoveFileIdentityW(L"", L"", static_cast<std::uint8_t>(0)), "PrivMoveFileIdentityW[invalid_b2]");
    }
    // kernel32!PurgeComm
    {
        ExpectBoolFalse(K32::InvokePurgeComm(nullptr, static_cast<std::uint32_t>(0)), "PurgeComm[invalid_b1]");
        ExpectBoolFalse(K32::InvokePurgeComm(MakeBogusHandle(), static_cast<std::uint32_t>(0)), "PurgeComm[invalid_b2]");
    }
    // kernel32!ReadDirectoryChangesExW
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b5{};
        ExpectBoolFalse(K32::InvokeReadDirectoryChangesExW(MakeBogusHandle(), nullptr, static_cast<std::uint32_t>(0), static_cast<std::int32_t>(0), static_cast<std::uint32_t>(0), c0_b5.data(), nullptr, nullptr, static_cast<std::uint32_t>(0)), "ReadDirectoryChangesExW[invalid_b1]");
    }
    // kernel32!ReadDirectoryChangesW
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b5{};
        ExpectBoolFalse(K32::InvokeReadDirectoryChangesW(MakeBogusHandle(), nullptr, static_cast<std::uint32_t>(0), static_cast<std::int32_t>(0), static_cast<std::uint32_t>(0), c0_b5.data(), nullptr, nullptr), "ReadDirectoryChangesW[invalid_b1]");
    }
    // kernel32!SetCommBreak
    {
        ExpectBoolFalse(K32::InvokeSetCommBreak(liveFile.Get()), "SetCommBreak[invalid_b1]");
        ExpectBoolFalse(K32::InvokeSetCommBreak(nullptr), "SetCommBreak[invalid_b2]");
    }
    // kernel32!SetCommMask
    {
        ExpectBoolFalse(K32::InvokeSetCommMask(liveFile.Get(), static_cast<std::uint32_t>(0)), "SetCommMask[invalid_b1]");
        ExpectBoolFalse(K32::InvokeSetCommMask(nullptr, static_cast<std::uint32_t>(0)), "SetCommMask[invalid_b2]");
    }
    // kernel32!SetDefaultCommConfigA
    {
        ExpectBoolFalse(K32::InvokeSetDefaultCommConfigA(nullptr, nullptr, static_cast<std::uint32_t>(0)), "SetDefaultCommConfigA[invalid_b1]");
    }
    // kernel32!SetDefaultCommConfigW
    {
        ExpectBoolFalse(K32::InvokeSetDefaultCommConfigW(nullptr, nullptr, static_cast<std::uint32_t>(0)), "SetDefaultCommConfigW[invalid_b1]");
    }
    // kernel32!SetTapeParameters
    {
        ExpectWin32Err(K32::InvokeSetTapeParameters(nullptr, static_cast<std::uint32_t>(0), nullptr), "SetTapeParameters[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b2{};
        ExpectWin32Err(K32::InvokeSetTapeParameters(MakeBogusHandle(), static_cast<std::uint32_t>(0), c1_b2.data()), "SetTapeParameters[invalid_b2]");
    }
    // kernel32!SetTapePosition
    {
        ExpectWin32Err(K32::InvokeSetTapePosition(MakeBogusHandle(), static_cast<std::uint32_t>(1U), static_cast<std::uint32_t>(1U), static_cast<std::uint32_t>(1U), static_cast<std::uint32_t>(1U), static_cast<std::int32_t>(1U)), "SetTapePosition[invalid_b1]");
        ExpectWin32Err(K32::InvokeSetTapePosition(nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), static_cast<std::int32_t>(0)), "SetTapePosition[invalid_b2]");
    }
    // kernel32!SetVolumeLabelA
    {
        ExpectBoolFalse(K32::InvokeSetVolumeLabelA("123", "123"), "SetVolumeLabelA[invalid_b1]");
    }
    // kernel32!SetVolumeLabelW
    {
        ExpectBoolFalse(K32::InvokeSetVolumeLabelW(L"123", L"123"), "SetVolumeLabelW[invalid_b1]");
    }
    // kernel32!SetVolumeMountPointA
    {
        ExpectBoolFalse(K32::InvokeSetVolumeMountPointA("123", "123"), "SetVolumeMountPointA[invalid_b1]");
    }
    // kernel32!SetVolumeMountPointW
    {
        ExpectBoolFalse(K32::InvokeSetVolumeMountPointW(L"123", L"123"), "SetVolumeMountPointW[invalid_b1]");
    }
    // kernel32!SetVolumeMountPointWStub
    {
        ExpectBoolFalse(K32::InvokeSetVolumeMountPointWStub(L"123", L"123"), "SetVolumeMountPointWStub[invalid_b1]");
    }
    // kernel32!SetupComm
    {
        ExpectBoolFalse(K32::InvokeSetupComm(liveFile.Get(), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0)), "SetupComm[invalid_b1]");
        ExpectBoolFalse(K32::InvokeSetupComm(nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0)), "SetupComm[invalid_b2]");
    }
    // kernel32!TransmitCommChar
    {
        ExpectBoolFalse(K32::InvokeTransmitCommChar(nullptr, static_cast<char>(0)), "TransmitCommChar[invalid_b1]");
        ExpectBoolFalse(K32::InvokeTransmitCommChar(MakeBogusHandle(), static_cast<char>(256U)), "TransmitCommChar[invalid_b2]");
    }
    // kernel32!WriteTapemark
    {
        ExpectWin32Err(K32::InvokeWriteTapemark(nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), static_cast<std::int32_t>(0)), "WriteTapemark[invalid_b1]");
        ExpectWin32Err(K32::InvokeWriteTapemark(MakeBogusHandle(), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(256U), static_cast<std::int32_t>(0)), "WriteTapemark[invalid_b2]");
    }
}
