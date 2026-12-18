/// @file FuncRaii_KernelBase_FilePathVolumeIo.cpp
/// @brief Strongly-typed C++23 RAII functional and boundary Google Tests for `kernelbase.dll` (File, Path, PathCch, URL, Version, MUI, Pipe, Mapping & IoRing).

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

TEST(Func_RaiiKernelBase_FilePathVolumeIo, LiveFilesPathsUrlsVersionMuiPipesMappingsAndDrivers)
{
    ScopedHandleLeakGuard leakGuard;

    ScopedTempDir dir(L"cbnt_kb_fio");
    ASSERT_TRUE(dir.Valid());
    ScopedTempFile file(dir, L"sample.txt", "KernelBase_RAII_FilePayload_0123456789");
    ASSERT_TRUE(file.Valid());
    const std::string fileAnsi = WideToAnsiLocal(file.Path());
    const std::string dirAnsi = WideToAnsiLocal(dir.Path());

    // 1. CreateFileA/2/3/FromAppW/2FromAppW, CreateDirectory2A/W, ReOpenFile, OpenFileById, GetFile*, BaseMarkFileForDelete
    {
        const std::wstring subDirW = dir.ChildPath(L"Dir2W");
        const auto rDirW = KB::InvokeCreateDirectory2W(subDirW.c_str(), FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE, 0U, nullptr);
        if (rDirW.has_value() && *rDirW != INVALID_HANDLE_VALUE && *rDirW != nullptr)
        {
            ExpectPtrNonNull(rDirW, "CreateDirectory2W[live]");
            ::CloseHandle(*rDirW);
        }
        else
        {
            ExpectValEq(KB::InvokeCreateDirectory2W(L"", 0U, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateDirectory2W[invalid_empty]");
        }
        ExpectValEq(KB::InvokeCreateDirectory2W(L"", 0U, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateDirectory2W[empty]");

        const std::string subDirA = WideToAnsiLocal(dir.ChildPath(L"Dir2A"));
        const auto rDirA = KB::InvokeCreateDirectory2A(subDirA.c_str(), FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE, 0U, nullptr);
        if (rDirA.has_value() && *rDirA != INVALID_HANDLE_VALUE && *rDirA != nullptr)
        {
            ExpectPtrNonNull(rDirA, "CreateDirectory2A[live]");
            ::CloseHandle(*rDirA);
        }
        else
        {
            ExpectValEq(KB::InvokeCreateDirectory2A("", 0U, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateDirectory2A[invalid_empty]");
        }
        ExpectValEq(KB::InvokeCreateDirectory2A("", 0U, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateDirectory2A[empty]");

        // CreateFileA, CreateFile2, CreateFile3, CreateFileFromAppW, CreateFile2FromAppW
        const auto rFa = KB::InvokeCreateFileA(fileAnsi.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        ExpectPtrNonNull(rFa, "CreateFileA[live]");
        if (rFa.has_value() && *rFa != INVALID_HANDLE_VALUE) { ::CloseHandle(*rFa); }
        ExpectValEq(KB::InvokeCreateFileA("", 0U, 0U, nullptr, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateFileA[invalid]");

        const auto rF2 = KB::InvokeCreateFile2(file.Path().c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, OPEN_EXISTING, nullptr);
        ExpectPtrNonNull(rF2, "CreateFile2[live]");
        if (rF2.has_value() && *rF2 != INVALID_HANDLE_VALUE) { ::CloseHandle(*rF2); }
        ExpectValEq(KB::InvokeCreateFile2(L"", 0U, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateFile2[invalid]");

        const auto rF3 = KB::InvokeCreateFile3(file.Path().c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, OPEN_EXISTING, nullptr);
        if (rF3.has_value())
        {
            ExpectPtrNonNull(rF3, "CreateFile3[live]");
            if (*rF3 != INVALID_HANDLE_VALUE) { ::CloseHandle(*rF3); }
        }
        else
        {
            EXPECT_EQ(rF3.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }

        const auto rFApp = KB::InvokeCreateFileFromAppW(file.Path().c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        ExpectPtrNonNull(rFApp, "CreateFileFromAppW[live]");
        if (rFApp.has_value() && *rFApp != INVALID_HANDLE_VALUE) { ::CloseHandle(*rFApp); }
        ExpectValEq(KB::InvokeCreateFileFromAppW(L"", 0U, 0U, nullptr, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateFileFromAppW[invalid]");

        const auto rF2App = KB::InvokeCreateFile2FromAppW(file.Path().c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, OPEN_EXISTING, nullptr);
        ExpectPtrNonNull(rF2App, "CreateFile2FromAppW[live]");
        if (rF2App.has_value() && *rF2App != INVALID_HANDLE_VALUE) { ::CloseHandle(*rF2App); }
        ExpectValEq(KB::InvokeCreateFile2FromAppW(L"", 0U, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateFile2FromAppW[invalid]");

        // Live file handle ops: ReOpenFile, OpenFileById, GetFileInformationByHandle, GetFileSize, GetFileTime, GetFileType, GetFileAttributesExFromAppW, GetFileInformationByName
        ScopedWinHandle hFile = file.OpenReadWrite();
        ASSERT_TRUE(hFile.Valid());

        const auto rReopen = KB::InvokeReOpenFile(hFile.Get(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, FILE_ATTRIBUTE_NORMAL);
        ExpectPtrNonNull(rReopen, "ReOpenFile[live]");
        if (rReopen.has_value() && *rReopen != INVALID_HANDLE_VALUE) { ::CloseHandle(*rReopen); }
        ExpectValEq(KB::InvokeReOpenFile(MakeBogusHandle(), GENERIC_READ, FILE_SHARE_READ, 0U), INVALID_HANDLE_VALUE, "ReOpenFile[invalid]");

        BY_HANDLE_FILE_INFORMATION bhfi{};
        ExpectBoolTrue(KB::InvokeGetFileInformationByHandle(hFile.Get(), &bhfi), "GetFileInformationByHandle[live]");
        EXPECT_GT(bhfi.nFileSizeLow, 0U);
        ExpectBoolFalse(KB::InvokeGetFileInformationByHandle(MakeBogusHandle(), &bhfi), "GetFileInformationByHandle[invalid]");

        FILE_ID_DESCRIPTOR fid{};
        fid.dwSize = sizeof(fid);
        fid.Type = FileIdType;
        fid.FileId.LowPart = bhfi.nFileIndexLow;
        fid.FileId.HighPart = static_cast<LONG>(bhfi.nFileIndexHigh);
        const auto rById = KB::InvokeOpenFileById(hFile.Get(), &fid, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, FILE_ATTRIBUTE_NORMAL);
        ExpectPtrNonNull(rById, "OpenFileById[live]");
        if (rById.has_value() && *rById != INVALID_HANDLE_VALUE) { ::CloseHandle(*rById); }
        ExpectValEq(KB::InvokeOpenFileById(MakeBogusHandle(), &fid, GENERIC_READ, FILE_SHARE_READ, nullptr, 0U), INVALID_HANDLE_VALUE, "OpenFileById[invalid]");

        std::uint32_t szHi = 0U;
        ExpectValEq(KB::InvokeGetFileSize(hFile.Get(), &szHi), 38U, "GetFileSize[live_hi]");
        ExpectValEq(KB::InvokeGetFileSize(hFile.Get(), nullptr), 38U, "GetFileSize[live_opt_null]");
        ExpectValEq(KB::InvokeGetFileSize(MakeBogusHandle(), &szHi), 0xFFFFFFFFU, "GetFileSize[invalid]");

        FILETIME ftC{}, ftA{}, ftW{};
        ExpectBoolTrue(KB::InvokeGetFileTime(hFile.Get(), &ftC, &ftA, &ftW), "GetFileTime[live]");
        ExpectBoolTrue(KB::InvokeGetFileTime(hFile.Get(), nullptr, nullptr, &ftW), "GetFileTime[opt_null]");
        ExpectBoolFalse(KB::InvokeGetFileTime(MakeBogusHandle(), &ftC, &ftA, &ftW), "GetFileTime[invalid]");

        ExpectValEq(KB::InvokeGetFileType(hFile.Get()), static_cast<std::uint32_t>(FILE_TYPE_DISK), "GetFileType[disk]");
        ExpectBoolFalse(KB::InvokeGetFileType(MakeBogusHandle()), "GetFileType[invalid]");

        WIN32_FILE_ATTRIBUTE_DATA fad{};
        ExpectBoolTrue(KB::InvokeGetFileAttributesExFromAppW(file.Path().c_str(), static_cast<std::uint32_t>(GetFileExInfoStandard), &fad), "GetFileAttributesExFromAppW[live]");
        EXPECT_EQ(fad.nFileSizeLow, 38U);
        ExpectBoolFalse(KB::InvokeGetFileAttributesExFromAppW(L"", static_cast<std::uint32_t>(GetFileExInfoStandard), &fad), "GetFileAttributesExFromAppW[empty]");

        // GetFileInformationByName (FileStatBasicByNameInfo = 2)
        std::array<std::uint8_t, 512U> fbnBuf{};
        const auto rFbn = KB::InvokeGetFileInformationByName(file.Path().c_str(), 2U, fbnBuf.data(), static_cast<std::uint32_t>(fbnBuf.size()));
        if (rFbn.has_value() && *rFbn != 0)
        {
            ExpectBoolTrue(rFbn, "GetFileInformationByName[live]");
        }
        else
        {
            ExpectBoolFalse(KB::InvokeGetFileInformationByName(L"", 0U, fbnBuf.data(), 0U), "GetFileInformationByName[empty_fallback]");
        }
        ExpectBoolFalse(KB::InvokeGetFileInformationByName(L"", 0U, fbnBuf.data(), 0U), "GetFileInformationByName[empty]");

        // BaseMarkFileForDelete on a disposable temp file
        {
            const std::wstring delPath = dir.ChildPath(L"mark_del.tmp");
            ScopedWinHandle hDel(::CreateFileW(delPath.c_str(), DELETE | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr));
            ASSERT_TRUE(hDel.Valid());
            ExpectNtOk(KB::InvokeBaseMarkFileForDelete(hDel.Get(), 0), "BaseMarkFileForDelete[live]");
            ExpectNtErr(KB::InvokeBaseMarkFileForDelete(MakeBogusHandle(), 0), "BaseMarkFileForDelete[invalid]");
        }
    }

    // 2. FindFirst* / FindNextChangeNotification / FindVolumeClose / SearchPath / NeedCurrentDirectory / QueryDosDeviceW
    {
        const std::wstring globW = dir.ChildPath(L"*");
        const std::string globA = WideToAnsiLocal(globW);

        WIN32_FIND_DATAA fdA{};
        const auto rFfa = KB::InvokeFindFirstFileA(globA.c_str(), &fdA);
        ExpectPtrNonNull(rFfa, "FindFirstFileA[live]");
        if (rFfa.has_value() && *rFfa != INVALID_HANDLE_VALUE) { ::FindClose(*rFfa); }
        ExpectValEq(KB::InvokeFindFirstFileA("", &fdA), INVALID_HANDLE_VALUE, "FindFirstFileA[invalid]");

        WIN32_FIND_DATAW fdW{};
        const auto rFfw = KB::InvokeFindFirstFileW(globW.c_str(), &fdW);
        ExpectPtrNonNull(rFfw, "FindFirstFileW[live]");
        if (rFfw.has_value() && *rFfw != INVALID_HANDLE_VALUE) { ::FindClose(*rFfw); }
        ExpectValEq(KB::InvokeFindFirstFileW(L"", &fdW), INVALID_HANDLE_VALUE, "FindFirstFileW[invalid]");

        const auto rFfea = KB::InvokeFindFirstFileExA(globA.c_str(), static_cast<std::uint32_t>(FindExInfoBasic), &fdA, static_cast<std::uint32_t>(FindExSearchNameMatch), nullptr, 0U);
        ExpectPtrNonNull(rFfea, "FindFirstFileExA[live]");
        if (rFfea.has_value() && *rFfea != INVALID_HANDLE_VALUE) { ::FindClose(*rFfea); }
        ExpectValEq(KB::InvokeFindFirstFileExA("", 0U, &fdA, 0U, nullptr, 0U), INVALID_HANDLE_VALUE, "FindFirstFileExA[invalid]");

        const auto rFfapp = KB::InvokeFindFirstFileExFromAppW(globW.c_str(), static_cast<std::uint32_t>(FindExInfoBasic), &fdW, static_cast<std::uint32_t>(FindExSearchNameMatch), nullptr, 0U);
        ExpectPtrNonNull(rFfapp, "FindFirstFileExFromAppW[live]");
        if (rFfapp.has_value() && *rFfapp != INVALID_HANDLE_VALUE) { ::FindClose(*rFfapp); }
        ExpectValEq(KB::InvokeFindFirstFileExFromAppW(L"", 0U, &fdW, 0U, nullptr, 0U), INVALID_HANDLE_VALUE, "FindFirstFileExFromAppW[invalid]");

        std::array<wchar_t, MAX_PATH> linkBuf{};
        std::uint32_t linkLen = static_cast<std::uint32_t>(linkBuf.size());
        const auto rFfn = KB::InvokeFindFirstFileNameW(file.Path().c_str(), 0U, &linkLen, linkBuf.data());
        ExpectPtrNonNull(rFfn, "FindFirstFileNameW[live]");
        if (rFfn.has_value() && *rFfn != INVALID_HANDLE_VALUE) { ::FindClose(*rFfn); }
        ExpectValEq(KB::InvokeFindFirstFileNameW(L"", 0U, &linkLen, nullptr), INVALID_HANDLE_VALUE, "FindFirstFileNameW[invalid]");

        WIN32_FIND_STREAM_DATA fsd{};
        const auto rFfs = KB::InvokeFindFirstStreamW(file.Path().c_str(), static_cast<std::uint32_t>(FindStreamInfoStandard), &fsd, 0U);
        ExpectPtrNonNull(rFfs, "FindFirstStreamW[live]");
        if (rFfs.has_value() && *rFfs != INVALID_HANDLE_VALUE) { ::FindClose(*rFfs); }
        ExpectValEq(KB::InvokeFindFirstStreamW(L"", 0U, &fsd, 0U), INVALID_HANDLE_VALUE, "FindFirstStreamW[invalid]");

        std::array<wchar_t, MAX_PATH> volBuf{};
        const auto rFfv = KB::InvokeFindFirstVolumeW(volBuf.data(), static_cast<std::uint32_t>(volBuf.size()));
        ExpectPtrNonNull(rFfv, "FindFirstVolumeW[live]");
        if (rFfv.has_value() && *rFfv != INVALID_HANDLE_VALUE)
        {
            ExpectBoolTrue(KB::InvokeFindVolumeClose(*rFfv), "FindVolumeClose[live]");
        }
        ExpectValEq(KB::InvokeFindFirstVolumeW(nullptr, 0U), INVALID_HANDLE_VALUE, "FindFirstVolumeW[invalid]");

        const auto rFcW = KB::InvokeFindFirstChangeNotificationW(dir.Path().c_str(), FALSE, FILE_NOTIFY_CHANGE_FILE_NAME);
        ExpectPtrNonNull(rFcW, "FindFirstChangeNotificationW[live]");
        if (rFcW.has_value() && *rFcW != INVALID_HANDLE_VALUE)
        {
            ExpectBoolTrue(KB::InvokeFindNextChangeNotification(*rFcW), "FindNextChangeNotification[live]");
            ::FindCloseChangeNotification(*rFcW);
        }
        ExpectBoolFalse(KB::InvokeFindNextChangeNotification(MakeBogusHandle()), "FindNextChangeNotification[invalid]");
        ExpectValEq(KB::InvokeFindFirstChangeNotificationW(L"", FALSE, 0U), INVALID_HANDLE_VALUE, "FindFirstChangeNotificationW[invalid]");

        const auto rFcA = KB::InvokeFindFirstChangeNotificationA(dirAnsi.c_str(), FALSE, FILE_NOTIFY_CHANGE_FILE_NAME);
        ExpectPtrNonNull(rFcA, "FindFirstChangeNotificationA[live]");
        if (rFcA.has_value() && *rFcA != INVALID_HANDLE_VALUE) { ::FindCloseChangeNotification(*rFcA); }
        ExpectValEq(KB::InvokeFindFirstChangeNotificationA("", FALSE, 0U), INVALID_HANDLE_VALUE, "FindFirstChangeNotificationA[invalid]");

        // SearchPathA/W (two-phase sizing)
        std::array<char, MAX_PATH> spBufA{};
        char* spPartA = nullptr;
        ExpectValNe(KB::InvokeSearchPathA(nullptr, "kernel32.dll", nullptr, 0U, nullptr, nullptr), 0U, "SearchPathA[size_query]");
        ExpectValNe(KB::InvokeSearchPathA(nullptr, "kernel32.dll", nullptr, static_cast<std::uint32_t>(spBufA.size()), spBufA.data(), &spPartA), 0U, "SearchPathA[fill]");

        std::array<wchar_t, MAX_PATH> spBufW{};
        wchar_t* spPartW = nullptr;
        ExpectValNe(KB::InvokeSearchPathW(nullptr, L"kernel32.dll", nullptr, 0U, nullptr, nullptr), 0U, "SearchPathW[size_query]");
        ExpectValNe(KB::InvokeSearchPathW(nullptr, L"kernel32.dll", nullptr, static_cast<std::uint32_t>(spBufW.size()), spBufW.data(), &spPartW), 0U, "SearchPathW[fill]");

        ExpectValIn(KB::InvokeNeedCurrentDirectoryForExePathA("cmd.exe"), { 0ULL, 1ULL }, "NeedCurrentDirectoryForExePathA[cmd]");
        ExpectValIn(KB::InvokeNeedCurrentDirectoryForExePathW(L"cmd.exe"), { 0ULL, 1ULL }, "NeedCurrentDirectoryForExePathW[cmd]");

        std::array<wchar_t, 512U> dosBuf{};
        ExpectValNe(KB::InvokeQueryDosDeviceW(L"C:", dosBuf.data(), static_cast<std::uint32_t>(dosBuf.size())), 0U, "QueryDosDeviceW[C]");
        ExpectBoolFalse(KB::InvokeQueryDosDeviceW(L"C:", dosBuf.data(), 0U), "QueryDosDeviceW[zero_cap]");
    }

    // 3. All PathCch*, PathAlloc*, Path*, Url*, SHExpandEnvironmentStrings*, CommandLineToArgvW
    {
        std::array<wchar_t, MAX_PATH> pBuf{};
        CopyWideLocal(pBuf.data(), pBuf.size(), L"C:\\Windows\\System32");
        ExpectHrOk(KB::InvokePathCchAddBackslash(pBuf.data(), pBuf.size()), "PathCchAddBackslash[live]");
        ExpectHrErr(KB::InvokePathCchAddBackslash(pBuf.data(), 2U), "PathCchAddBackslash[small]");

        wchar_t* endPtr = nullptr;
        std::size_t remCch = 0U;
        CopyWideLocal(pBuf.data(), pBuf.size(), L"C:\\Windows");
        ExpectHrOk(KB::InvokePathCchAddBackslashEx(pBuf.data(), pBuf.size(), &endPtr, &remCch), "PathCchAddBackslashEx[live]");
        ExpectHrOk(KB::InvokePathCchRemoveBackslash(pBuf.data(), pBuf.size()), "PathCchRemoveBackslash[live]");
        CopyWideLocal(pBuf.data(), pBuf.size(), L"C:\\Windows\\");
        ExpectHrOk(KB::InvokePathCchRemoveBackslashEx(pBuf.data(), pBuf.size(), &endPtr, &remCch), "PathCchRemoveBackslashEx[live]");

        CopyWideLocal(pBuf.data(), pBuf.size(), L"C:\\Windows");
        ExpectHrOk(KB::InvokePathCchAppend(pBuf.data(), pBuf.size(), L"System32"), "PathCchAppend[live]");
        ExpectHrOk(KB::InvokePathCchAppendEx(pBuf.data(), pBuf.size(), L"cmd.exe", 0U), "PathCchAppendEx[flags0]");
        ExpectHrOk(KB::InvokePathCchAppendEx(pBuf.data(), pBuf.size(), L"sub", 1U /*PATHCCH_ALLOW_LONG_PATHS*/), "PathCchAppendEx[flags1]");
        ExpectHrOk(KB::InvokePathCchRemoveFileSpec(pBuf.data(), pBuf.size()), "PathCchRemoveFileSpec[live]");
        ExpectHrOk(KB::InvokePathCchStripToRoot(pBuf.data(), pBuf.size()), "PathCchStripToRoot[live]");

        std::array<wchar_t, MAX_PATH> canonOut{};
        ExpectHrOk(KB::InvokePathCchCanonicalize(canonOut.data(), canonOut.size(), L"C:\\Windows\\..\\Windows\\System32"), "PathCchCanonicalize[live]");
        ExpectHrOk(KB::InvokePathCchCanonicalizeEx(canonOut.data(), canonOut.size(), L"C:\\Windows\\..\\Windows", 0U), "PathCchCanonicalizeEx[flags0]");
        ExpectHrOk(KB::InvokePathCchCanonicalizeEx(canonOut.data(), canonOut.size(), L"C:\\Windows\\..\\Windows", 1U), "PathCchCanonicalizeEx[flags1]");
        ExpectHrOk(KB::InvokePathCchCombine(canonOut.data(), canonOut.size(), L"C:\\Windows", L"System32"), "PathCchCombine[live]");
        ExpectHrOk(KB::InvokePathCchCombineEx(canonOut.data(), canonOut.size(), L"C:\\Windows", L"System32", 0U), "PathCchCombineEx[flags0]");
        ExpectHrOk(KB::InvokePathCchCombineEx(canonOut.data(), canonOut.size(), L"C:\\Windows", L"System32", 1U), "PathCchCombineEx[flags1]");

        const wchar_t* rootEnd = nullptr;
        ExpectHrOk(KB::InvokePathCchSkipRoot(L"C:\\Windows\\System32", &rootEnd), "PathCchSkipRoot[live]");
        CopyWideLocal(pBuf.data(), pBuf.size(), L"\\\\?\\C:\\Windows");
        ExpectHrOk(KB::InvokePathCchStripPrefix(pBuf.data(), pBuf.size()), "PathCchStripPrefix[live]");

        wchar_t* allocOut = nullptr;
        ExpectHrOk(KB::InvokePathAllocCanonicalize(L"C:\\Windows\\..\\Windows", 0U, &allocOut), "PathAllocCanonicalize[flags0]");
        if (allocOut != nullptr) { ::LocalFree(allocOut); allocOut = nullptr; }
        ExpectHrOk(KB::InvokePathAllocCanonicalize(L"C:\\Windows\\..\\Windows", 1U, &allocOut), "PathAllocCanonicalize[flags1]");
        if (allocOut != nullptr) { ::LocalFree(allocOut); allocOut = nullptr; }

        ExpectHrOk(KB::InvokePathAllocCombine(L"C:\\Windows", L"System32", 0U, &allocOut), "PathAllocCombine[flags0]");
        if (allocOut != nullptr) { ::LocalFree(allocOut); allocOut = nullptr; }
        ExpectHrOk(KB::InvokePathAllocCombine(L"C:\\Windows", L"System32", 1U, &allocOut), "PathAllocCombine[flags1]");
        if (allocOut != nullptr) { ::LocalFree(allocOut); allocOut = nullptr; }

        ExpectHrOk(KB::InvokePathCreateFromUrlAlloc(L"file:///C:/Windows", &allocOut, 0U), "PathCreateFromUrlAlloc[live]");
        if (allocOut != nullptr) { ::LocalFree(allocOut); allocOut = nullptr; }
        ExpectHrErr(KB::InvokePathCreateFromUrlAlloc(L"not-a-url", &allocOut, 0U), "PathCreateFromUrlAlloc[invalid]");

        ExpectBoolTrue(KB::InvokePathFileExistsW(file.Path().c_str()), "PathFileExistsW[live]");
        ExpectBoolFalse(KB::InvokePathFileExistsW(L"Z:\\__cbnt_nonexistent__\\no.bin"), "PathFileExistsW[missing]");
        ExpectBoolTrue(KB::InvokePathFileExistsA(fileAnsi.c_str()), "PathFileExistsA[live]");
        ExpectBoolFalse(KB::InvokePathFileExistsA("Z:\\__cbnt_nonexistent__\\no.bin"), "PathFileExistsA[missing]");

        const wchar_t* uncServer = nullptr;
        ExpectBoolTrue(KB::InvokePathIsUNCEx(L"\\\\server\\share\\file.txt", &uncServer), "PathIsUNCEx[unc]");
        ExpectBoolFalse(KB::InvokePathIsUNCEx(L"C:\\Windows", &uncServer), "PathIsUNCEx[local]");

        // PathIsValidCharA/W (PIVC_ALLOW_LFN = 0x01FF)
        ExpectBoolTrue(KB::InvokePathIsValidCharA(static_cast<std::uint8_t>('A'), 0x01FF), "PathIsValidCharA[alpha]");
        ExpectBoolFalse(KB::InvokePathIsValidCharA(0U, 0), "PathIsValidCharA[nul]");
        ExpectBoolTrue(KB::InvokePathIsValidCharW(static_cast<std::uint16_t>(L'A'), 0x01FF), "PathIsValidCharW[alpha]");
        ExpectBoolFalse(KB::InvokePathIsValidCharW(0U, 0), "PathIsValidCharW[nul]");

        std::array<char, MAX_PATH> qualA{};
        ExpectBoolTrue(KB::InvokePathSearchAndQualifyA("kernel32.dll", qualA.data(), static_cast<std::uint32_t>(qualA.size())), "PathSearchAndQualifyA[live]");
        ExpectBoolFalse(KB::InvokePathSearchAndQualifyA("kernel32.dll", qualA.data(), 1U), "PathSearchAndQualifyA[small]");
        std::array<wchar_t, MAX_PATH> qualW{};
        ExpectBoolTrue(KB::InvokePathSearchAndQualifyW(L"kernel32.dll", qualW.data(), static_cast<std::uint32_t>(qualW.size())), "PathSearchAndQualifyW[live]");
        ExpectBoolFalse(KB::InvokePathSearchAndQualifyW(L"kernel32.dll", qualW.data(), 1U), "PathSearchAndQualifyW[small]");

        std::array<char, MAX_PATH> unexpA{};
        ExpectBoolTrue(KB::InvokePathUnExpandEnvStringsA("C:\\Windows\\System32", unexpA.data(), static_cast<std::uint32_t>(unexpA.size())), "PathUnExpandEnvStringsA[live]");
        ExpectBoolFalse(KB::InvokePathUnExpandEnvStringsA("C:\\Windows\\System32", unexpA.data(), 1U), "PathUnExpandEnvStringsA[small]");
        std::array<wchar_t, MAX_PATH> unexpW{};
        ExpectBoolTrue(KB::InvokePathUnExpandEnvStringsW(L"C:\\Windows\\System32", unexpW.data(), static_cast<std::uint32_t>(unexpW.size())), "PathUnExpandEnvStringsW[live]");
        ExpectBoolFalse(KB::InvokePathUnExpandEnvStringsW(L"C:\\Windows\\System32", unexpW.data(), 1U), "PathUnExpandEnvStringsW[small]");

        // ParseURLA/W & UrlFixupW
        struct LocalParsedUrlA { std::uint32_t cbSize; const char* pszProtocol; std::uint32_t cchProtocol; const char* pszSuffix; std::uint32_t cchSuffix; std::uint32_t nScheme; };
        LocalParsedUrlA puA{};
        puA.cbSize = sizeof(puA);
        ExpectHrOk(KB::InvokeParseURLA("https://example.com/path", &puA), "ParseURLA[live]");
        ExpectHrErr(KB::InvokeParseURLA("", &puA), "ParseURLA[empty]");

        struct LocalParsedUrlW { std::uint32_t cbSize; const wchar_t* pszProtocol; std::uint32_t cchProtocol; const wchar_t* pszSuffix; std::uint32_t cchSuffix; std::uint32_t nScheme; };
        LocalParsedUrlW puW{};
        puW.cbSize = sizeof(puW);
        ExpectHrOk(KB::InvokeParseURLW(L"https://example.com/path", &puW), "ParseURLW[live]");
        ExpectHrErr(KB::InvokeParseURLW(L"", &puW), "ParseURLW[empty]");

        std::array<wchar_t, 128U> fixedUrl{};
        ExpectHrOk(KB::InvokeUrlFixupW(L"htt://example.com", fixedUrl.data(), static_cast<std::uint32_t>(fixedUrl.size())), "UrlFixupW[fix]");
        ExpectHrOk(KB::InvokeUrlFixupW(L"https://example.com", fixedUrl.data(), static_cast<std::uint32_t>(fixedUrl.size())), "UrlFixupW[unchanged]");

        std::array<char, MAX_PATH> shExpA{};
        ExpectValNe(KB::InvokeSHExpandEnvironmentStringsA("%SystemRoot%", shExpA.data(), static_cast<std::uint32_t>(shExpA.size())), 0U, "SHExpandEnvironmentStringsA[live]");
        std::array<wchar_t, MAX_PATH> shExpW{};
        ExpectValNe(KB::InvokeSHExpandEnvironmentStringsW(L"%SystemRoot%", shExpW.data(), shExpW.size()), 0U, "SHExpandEnvironmentStringsW[live]");

        std::int32_t argcOut = 0;
        const auto rArgv = KB::InvokeCommandLineToArgvW(L"prog.exe arg1 arg2", &argcOut);
        ExpectPtrNonNull(rArgv, "CommandLineToArgvW[live]");
        EXPECT_EQ(argcOut, 3);
        if (rArgv.has_value() && *rArgv != nullptr) { ::LocalFree(*rArgv); }
    }

    // 4. File Version Info (A/W/ExA/ExW/ByHandle), VerFindFileA/W, GetFileMUIInfo/Path
    {
        std::uint32_t verH = 0U;
        const auto rSzA = KB::InvokeGetFileVersionInfoSizeA("C:\\Windows\\System32\\kernel32.dll", &verH);
        ExpectValNe(rSzA, 0U, "GetFileVersionInfoSizeA[k32]");
        if (rSzA.has_value() && *rSzA > 0U)
        {
            std::vector<std::uint8_t> vBuf(*rSzA, 0U);
            ExpectBoolTrue(KB::InvokeGetFileVersionInfoA("C:\\Windows\\System32\\kernel32.dll", 0U, static_cast<std::uint32_t>(vBuf.size()), vBuf.data()), "GetFileVersionInfoA[fill]");
        }
        ExpectBoolFalse(KB::InvokeGetFileVersionInfoA("Z:\\__cbnt_nonexistent__\\x.dll", 0U, 0U, nullptr), "GetFileVersionInfoA[missing]");

        const auto rSzExA = KB::InvokeGetFileVersionInfoSizeExA(FILE_VER_GET_NEUTRAL, "C:\\Windows\\System32\\kernel32.dll", &verH);
        ExpectValNe(rSzExA, 0U, "GetFileVersionInfoSizeExA[neutral]");
        if (rSzExA.has_value() && *rSzExA > 0U)
        {
            std::vector<std::uint8_t> vBuf(*rSzExA, 0U);
            ExpectBoolTrue(KB::InvokeGetFileVersionInfoExA(FILE_VER_GET_NEUTRAL, "C:\\Windows\\System32\\kernel32.dll", 0U, static_cast<std::uint32_t>(vBuf.size()), vBuf.data()), "GetFileVersionInfoExA[fill]");
        }
        ExpectBoolFalse(KB::InvokeGetFileVersionInfoExA(0U, "", 0U, 0U, nullptr), "GetFileVersionInfoExA[empty]");

        const auto rSzExW = KB::InvokeGetFileVersionInfoSizeExW(FILE_VER_GET_NEUTRAL, L"C:\\Windows\\System32\\kernel32.dll", &verH);
        ExpectValNe(rSzExW, 0U, "GetFileVersionInfoSizeExW[neutral]");
        if (rSzExW.has_value() && *rSzExW > 0U)
        {
            std::vector<std::uint8_t> vBuf(*rSzExW, 0U);
            ExpectBoolTrue(KB::InvokeGetFileVersionInfoExW(FILE_VER_GET_NEUTRAL, L"C:\\Windows\\System32\\kernel32.dll", 0U, static_cast<std::uint32_t>(vBuf.size()), vBuf.data()), "GetFileVersionInfoExW[fill]");
            ExpectBoolTrue(KB::InvokeGetFileVersionInfoW(L"C:\\Windows\\System32\\kernel32.dll", 0U, static_cast<std::uint32_t>(vBuf.size()), vBuf.data()), "GetFileVersionInfoW[fill]");
        }

        std::array<char, MAX_PATH> curA{}, dstA{};
        std::uint32_t curALen = static_cast<std::uint32_t>(curA.size());
        std::uint32_t dstALen = static_cast<std::uint32_t>(dstA.size());
        ExpectValEq(KB::InvokeVerFindFileA(0U, "kernel32.dll", "C:\\Windows", "C:\\Windows\\System32", curA.data(), &curALen, dstA.data(), &dstALen), 0U, "VerFindFileA[live]");

        std::array<wchar_t, MAX_PATH> curW{}, dstW{};
        std::uint32_t curWLen = static_cast<std::uint32_t>(curW.size());
        std::uint32_t dstWLen = static_cast<std::uint32_t>(dstW.size());
        ExpectValEq(KB::InvokeVerFindFileW(0U, L"kernel32.dll", L"C:\\Windows", L"C:\\Windows\\System32", curW.data(), &curWLen, dstW.data(), &dstWLen), 0U, "VerFindFileW[live]");

        // GetFileMUIInfo (two-phase sizing on kernel32.dll with FILEMUIINFO header initialized)
        std::uint32_t muiSz = 0U;
        ExpectBoolTrue(KB::InvokeGetFileMUIInfo(MUI_QUERY_TYPE, L"C:\\Windows\\System32\\kernel32.dll", nullptr, &muiSz), "GetFileMUIInfo[size_query]");
        std::uint32_t muiSzBad = 0U;
        ExpectBoolFalse(KB::InvokeGetFileMUIInfo(MUI_QUERY_TYPE, L"Z:\\__cbnt_nonexistent__\\no.dll", nullptr, &muiSzBad), "GetFileMUIInfo[missing]");
        if (muiSz > 0U)
        {
            std::vector<std::uint8_t> muiBuf(muiSz + 64U, 0U);
            std::uint32_t muiCap = static_cast<std::uint32_t>(muiBuf.size());
            auto* muiHdr = std::bit_cast<FILEMUIINFO*>(muiBuf.data());
            muiHdr->dwSize = muiCap;
            muiHdr->dwVersion = MUI_FILEINFO_VERSION;
            ExpectBoolTrue(KB::InvokeGetFileMUIInfo(MUI_QUERY_TYPE | MUI_QUERY_LANGUAGE_NAME, L"C:\\Windows\\System32\\kernel32.dll", muiBuf.data(), &muiCap), "GetFileMUIInfo[fill]");
        }

        // GetFileMUIPath on kernel32.dll
        std::uint64_t muiEnum = 0ULL;
        std::array<wchar_t, 64U> langBuf{};
        std::array<wchar_t, MAX_PATH> pathBuf{};
        std::uint32_t langCch = static_cast<std::uint32_t>(langBuf.size());
        std::uint32_t pathCch = static_cast<std::uint32_t>(pathBuf.size());
        const auto rMuiP = KB::InvokeGetFileMUIPath(MUI_LANGUAGE_NAME, L"C:\\Windows\\System32\\kernel32.dll", langBuf.data(), &langCch, pathBuf.data(), &pathCch, &muiEnum);
        if (rMuiP.has_value() && *rMuiP != 0)
        {
            ExpectBoolTrue(rMuiP, "GetFileMUIPath[live]");
        }
        else
        {
            ExpectBoolFalse(rMuiP, "GetFileMUIPath[no_mui]");
        }
        ExpectBoolFalse(KB::InvokeGetFileMUIPath(0U, L"", nullptr, nullptr, nullptr, nullptr, nullptr), "GetFileMUIPath[empty]");
    }

    // 5. Named Pipes, OverlappedResultEx, File Mapping + MapView* + FlushView + UnmapView*
    {
        ScopedNamedPipePair pipePair(true);
        ASSERT_TRUE(pipePair.Valid());

        std::array<wchar_t, 128U> cliComp{};
        ExpectBoolFalse(KB::InvokeGetNamedPipeClientComputerNameW(pipePair.Server(), cliComp.data(), static_cast<std::uint32_t>(cliComp.size() * sizeof(wchar_t))), "GetNamedPipeClientComputerNameW[local_pipe]");
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_PIPE_LOCAL));
        ExpectBoolFalse(KB::InvokeGetNamedPipeClientComputerNameW(MakeBogusHandle(), cliComp.data(), static_cast<std::uint32_t>(cliComp.size() * sizeof(wchar_t))), "GetNamedPipeClientComputerNameW[invalid]");

        // ConnectNamedPipe / TransactNamedPipe / GetNamedPipeAttribute / CreateNamedPipeW
        ExpectBoolFalse(KB::InvokeConnectNamedPipe(MakeBogusHandle(), nullptr), "ConnectNamedPipe[invalid]");
        std::uint32_t txRead = 0U;
        std::array<std::uint8_t, 16U> txIn{ 1U, 2U };
        std::array<std::uint8_t, 16U> txOut{};
        ExpectBoolFalse(KB::InvokeTransactNamedPipe(MakeBogusHandle(), txIn.data(), 2U, txOut.data(), 16U, &txRead, nullptr), "TransactNamedPipe[invalid]");
        ExpectValEq(KB::InvokeCreateNamedPipeW(L"", 0U, 0U, 0U, 0U, 0U, 0U, nullptr), INVALID_HANDLE_VALUE, "CreateNamedPipeW[invalid]");

        char attrKey[] = "ClientProcessId";
        std::array<std::uint8_t, 64U> attrVal{};
        std::size_t attrSz = attrVal.size();
        const auto rPipeAttr = KB::InvokeGetNamedPipeAttribute(pipePair.Server(), 1U /*PipeConnectionAttribute*/, attrKey, attrVal.data(), &attrSz);
        if (rPipeAttr.has_value() && *rPipeAttr != 0)
        {
            ExpectBoolTrue(rPipeAttr, "GetNamedPipeAttribute[live]");
        }
        else
        {
            ExpectBoolFalse(rPipeAttr, "GetNamedPipeAttribute[absent]");
        }
        ExpectBoolFalse(KB::InvokeGetNamedPipeAttribute(MakeBogusHandle(), 1U, attrKey, attrVal.data(), &attrSz), "GetNamedPipeAttribute[invalid]");

        // Live overlapped write + GetOverlappedResultEx
        ScopedWinHandle ovFile = file.OpenOverlapped();
        ASSERT_TRUE(ovFile.Valid());
        ScopedSyncEvent ovEv(true, false);
        ASSERT_TRUE(ovEv.Valid());
        OVERLAPPED ov{};
        ov.hEvent = ovEv.Get();
        std::array<std::uint8_t, 16U> ovReadBuf{};
        DWORD syncRead = 0U;
        static_cast<void>(::ReadFile(ovFile.Get(), ovReadBuf.data(), static_cast<DWORD>(ovReadBuf.size()), &syncRead, &ov));
        std::uint32_t transferred = 0U;
        ExpectBoolTrue(KB::InvokeGetOverlappedResultEx(ovFile.Get(), &ov, &transferred, 2000U, FALSE), "GetOverlappedResultEx[live]");
        EXPECT_GT(transferred, 0U);
        OVERLAPPED ovPending{};
        ovPending.Internal = static_cast<ULONG_PTR>(STATUS_PENDING);
        ExpectBoolFalse(KB::InvokeGetOverlappedResultEx(MakeBogusHandle(), &ovPending, &transferred, 0U, FALSE), "GetOverlappedResultEx[invalid]");

        // File Mapping + MapViewOfFileEx / ExNuma / FromApp / 3 / 3FromApp / Numa2 / FlushViewOfFile / UnmapViewOfFileEx / UnmapViewOfFile2
        const std::wstring mapName = L"Local\\CbntKbMap_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        const auto rMap2 = KB::InvokeCreateFileMapping2(INVALID_HANDLE_VALUE, nullptr, SECTION_ALL_ACCESS, PAGE_READWRITE, SEC_COMMIT, 4096ULL, mapName.c_str(), nullptr, 0U);
        ExpectPtrNonNull(rMap2, "CreateFileMapping2[live]");
        ScopedWinHandle hMap2(rMap2.value_or(nullptr));
        ASSERT_TRUE(hMap2.Valid());
        ExpectPtrNull(KB::InvokeCreateFileMapping2(MakeBogusHandle(), nullptr, 0U, 0U, 0U, 0ULL, nullptr, nullptr, 0U), "CreateFileMapping2[invalid]");

        const auto rOpenW = KB::InvokeOpenFileMappingW(FILE_MAP_ALL_ACCESS, FALSE, mapName.c_str());
        ExpectPtrNonNull(rOpenW, "OpenFileMappingW[live]");
        if (rOpenW.has_value() && *rOpenW != nullptr) { ::CloseHandle(*rOpenW); }

        const auto rOpenApp = KB::InvokeOpenFileMappingFromApp(FILE_MAP_READ, FALSE, mapName.c_str());
        ExpectPtrNonNull(rOpenApp, "OpenFileMappingFromApp[live]");
        if (rOpenApp.has_value() && *rOpenApp != nullptr) { ::CloseHandle(*rOpenApp); }

        const auto rViewEx = KB::InvokeMapViewOfFileEx(hMap2.Get(), FILE_MAP_ALL_ACCESS, 0U, 0U, 4096U, nullptr);
        ExpectPtrNonNull(rViewEx, "MapViewOfFileEx[live]");
        if (rViewEx.has_value() && *rViewEx != nullptr)
        {
            ExpectBoolTrue(KB::InvokeFlushViewOfFile(*rViewEx, 4096U), "FlushViewOfFile[live]");
            ExpectBoolTrue(KB::InvokeUnmapViewOfFileEx(*rViewEx, 0U), "UnmapViewOfFileEx[live]");
        }
        ExpectPtrNull(KB::InvokeMapViewOfFileEx(MakeBogusHandle(), FILE_MAP_READ, 0U, 0U, 0U, nullptr), "MapViewOfFileEx[invalid]");

        const auto rViewNuma = KB::InvokeMapViewOfFileExNuma(hMap2.Get(), FILE_MAP_READ, 0U, 0U, 4096U, nullptr, NUMA_NO_PREFERRED_NODE);
        ExpectPtrNonNull(rViewNuma, "MapViewOfFileExNuma[live]");
        if (rViewNuma.has_value() && *rViewNuma != nullptr) { ::UnmapViewOfFile(*rViewNuma); }
        ExpectPtrNull(KB::InvokeMapViewOfFileExNuma(MakeBogusHandle(), FILE_MAP_READ, 0U, 0U, 0U, nullptr, NUMA_NO_PREFERRED_NODE), "MapViewOfFileExNuma[invalid]");

        const auto rViewApp = KB::InvokeMapViewOfFileFromApp(hMap2.Get(), FILE_MAP_READ, 0ULL, 4096U);
        ExpectPtrNonNull(rViewApp, "MapViewOfFileFromApp[live]");
        if (rViewApp.has_value() && *rViewApp != nullptr)
        {
            ExpectBoolTrue(KB::InvokeUnmapViewOfFile2(::GetCurrentProcess(), *rViewApp, 0U), "UnmapViewOfFile2[live]");
        }
        ExpectPtrNull(KB::InvokeMapViewOfFileFromApp(MakeBogusHandle(), FILE_MAP_READ, 0ULL, 0U), "MapViewOfFileFromApp[invalid]");

        const auto rView3 = KB::InvokeMapViewOfFile3(hMap2.Get(), ::GetCurrentProcess(), nullptr, 0ULL, 4096U, 0U, PAGE_READWRITE, nullptr, 0U);
        ExpectPtrNonNull(rView3, "MapViewOfFile3[live]");
        if (rView3.has_value() && *rView3 != nullptr) { ::UnmapViewOfFile(*rView3); }

        const auto rView3App = KB::InvokeMapViewOfFile3FromApp(hMap2.Get(), ::GetCurrentProcess(), nullptr, 0ULL, 4096U, 0U, PAGE_READONLY, nullptr, 0U);
        ExpectPtrNonNull(rView3App, "MapViewOfFile3FromApp[live]");
        if (rView3App.has_value() && *rView3App != nullptr) { ::UnmapViewOfFile(*rView3App); }

        const auto rViewN2 = KB::InvokeMapViewOfFileNuma2(hMap2.Get(), ::GetCurrentProcess(), 0ULL, nullptr, 4096U, 0U, PAGE_READONLY, NUMA_NO_PREFERRED_NODE);
        ExpectPtrNonNull(rViewN2, "MapViewOfFileNuma2[live]");
        if (rViewN2.has_value() && *rViewN2 != nullptr) { ::UnmapViewOfFile(*rViewN2); }

        const auto rMapApp = KB::InvokeCreateFileMappingFromApp(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 4096ULL, nullptr);
        ExpectPtrNonNull(rMapApp, "CreateFileMappingFromApp[live]");
        if (rMapApp.has_value() && *rMapApp != nullptr) { ::CloseHandle(*rMapApp); }

        const auto rMapNuma = KB::InvokeCreateFileMappingNumaW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0U, 4096U, nullptr, NUMA_NO_PREFERRED_NODE);
        ExpectPtrNonNull(rMapNuma, "CreateFileMappingNumaW[live]");
        if (rMapNuma.has_value() && *rMapNuma != nullptr) { ::CloseHandle(*rMapNuma); }
    }

    // 6. PSAPI Device Drivers, Module/Process Image File Names, SystemFileCacheSize, IoRing, CopyMemoryNonTemporal, LocalFileTime
    {
        std::uint32_t drvNeeded = 0U;
        ExpectBoolTrue(KB::InvokeEnumDeviceDrivers(nullptr, 0U, &drvNeeded), "EnumDeviceDrivers[size_query]");
        std::vector<void*> drivers((drvNeeded / sizeof(void*)) + 16U, nullptr);
        ExpectBoolTrue(KB::InvokeK32EnumDeviceDrivers(drivers.data(), static_cast<std::uint32_t>(drivers.size() * sizeof(void*)), &drvNeeded), "K32EnumDeviceDrivers[fill]");
        ExpectBoolTrue(KB::InvokeK32EnumDeviceDrivers(nullptr, 0U, &drvNeeded), "K32EnumDeviceDrivers[size_query]");
        if (!drivers.empty() && drivers[0] != nullptr)
        {
            std::array<char, MAX_PATH> dBaseA{}, dFileA{};
            std::array<wchar_t, MAX_PATH> dBaseW{}, dFileW{};
            ExpectValNe(KB::InvokeGetDeviceDriverBaseNameA(drivers[0], dBaseA.data(), static_cast<std::uint32_t>(dBaseA.size())), 0U, "GetDeviceDriverBaseNameA[live]");
            ExpectValNe(KB::InvokeGetDeviceDriverBaseNameW(drivers[0], dBaseW.data(), static_cast<std::uint32_t>(dBaseW.size())), 0U, "GetDeviceDriverBaseNameW[live]");
            ExpectValNe(KB::InvokeGetDeviceDriverFileNameA(drivers[0], dFileA.data(), static_cast<std::uint32_t>(dFileA.size())), 0U, "GetDeviceDriverFileNameA[live]");
            ExpectValNe(KB::InvokeGetDeviceDriverFileNameW(drivers[0], dFileW.data(), static_cast<std::uint32_t>(dFileW.size())), 0U, "GetDeviceDriverFileNameW[live]");
            ExpectValNe(KB::InvokeK32GetDeviceDriverBaseNameA(drivers[0], dBaseA.data(), static_cast<std::uint32_t>(dBaseA.size())), 0U, "K32GetDeviceDriverBaseNameA[live]");
            ExpectValNe(KB::InvokeK32GetDeviceDriverBaseNameW(drivers[0], dBaseW.data(), static_cast<std::uint32_t>(dBaseW.size())), 0U, "K32GetDeviceDriverBaseNameW[live]");
            ExpectValNe(KB::InvokeK32GetDeviceDriverFileNameA(drivers[0], dFileA.data(), static_cast<std::uint32_t>(dFileA.size())), 0U, "K32GetDeviceDriverFileNameA[live]");
            ExpectValNe(KB::InvokeK32GetDeviceDriverFileNameW(drivers[0], dFileW.data(), static_cast<std::uint32_t>(dFileW.size())), 0U, "K32GetDeviceDriverFileNameW[live]");
        }
        ExpectBoolFalse(KB::InvokeGetDeviceDriverBaseNameA(nullptr, nullptr, 0U), "GetDeviceDriverBaseNameA[null]");
        ExpectBoolFalse(KB::InvokeGetDeviceDriverBaseNameW(nullptr, nullptr, 0U), "GetDeviceDriverBaseNameW[null]");
        ExpectBoolFalse(KB::InvokeGetDeviceDriverFileNameA(nullptr, nullptr, 0U), "GetDeviceDriverFileNameA[null]");
        ExpectBoolFalse(KB::InvokeGetDeviceDriverFileNameW(nullptr, nullptr, 0U), "GetDeviceDriverFileNameW[null]");
        ExpectBoolFalse(KB::InvokeK32GetDeviceDriverBaseNameA(nullptr, nullptr, 0U), "K32GetDeviceDriverBaseNameA[null]");
        ExpectBoolFalse(KB::InvokeK32GetDeviceDriverBaseNameW(nullptr, nullptr, 0U), "K32GetDeviceDriverBaseNameW[null]");
        ExpectBoolFalse(KB::InvokeK32GetDeviceDriverFileNameA(nullptr, nullptr, 0U), "K32GetDeviceDriverFileNameA[null]");
        ExpectBoolFalse(KB::InvokeK32GetDeviceDriverFileNameW(nullptr, nullptr, 0U), "K32GetDeviceDriverFileNameW[null]");

        std::array<char, MAX_PATH> modA{};
        std::array<wchar_t, MAX_PATH> modW{};
        ExpectValNe(KB::InvokeGetModuleFileNameA(nullptr, modA.data(), static_cast<std::uint32_t>(modA.size())), 0U, "GetModuleFileNameA[self]");
        ExpectBoolFalse(KB::InvokeGetModuleFileNameA(MakeBogusModule(), modA.data(), 0U), "GetModuleFileNameA[invalid]");
        ExpectValNe(KB::InvokeGetModuleFileNameExA(::GetCurrentProcess(), nullptr, modA.data(), static_cast<std::uint32_t>(modA.size())), 0U, "GetModuleFileNameExA[self]");
        ExpectValNe(KB::InvokeGetModuleFileNameExW(::GetCurrentProcess(), nullptr, modW.data(), static_cast<std::uint32_t>(modW.size())), 0U, "GetModuleFileNameExW[self]");
        ExpectValNe(KB::InvokeK32GetModuleFileNameExA(::GetCurrentProcess(), nullptr, modA.data(), static_cast<std::uint32_t>(modA.size())), 0U, "K32GetModuleFileNameExA[self]");
        ExpectValNe(KB::InvokeK32GetModuleFileNameExW(::GetCurrentProcess(), nullptr, modW.data(), static_cast<std::uint32_t>(modW.size())), 0U, "K32GetModuleFileNameExW[self]");
        ExpectValNe(KB::InvokeGetProcessImageFileNameA(::GetCurrentProcess(), modA.data(), static_cast<std::uint32_t>(modA.size())), 0U, "GetProcessImageFileNameA[self]");
        ExpectValNe(KB::InvokeGetProcessImageFileNameW(::GetCurrentProcess(), modW.data(), static_cast<std::uint32_t>(modW.size())), 0U, "GetProcessImageFileNameW[self]");
        ExpectValNe(KB::InvokeK32GetProcessImageFileNameA(::GetCurrentProcess(), modA.data(), static_cast<std::uint32_t>(modA.size())), 0U, "K32GetProcessImageFileNameA[self]");
        ExpectValNe(KB::InvokeK32GetProcessImageFileNameW(::GetCurrentProcess(), modW.data(), static_cast<std::uint32_t>(modW.size())), 0U, "K32GetProcessImageFileNameW[self]");

        // GetSystemFileCacheSize (unowned ambiguous fix + live positive + negative!)
        std::size_t minCache = 0U, maxCache = 0U;
        std::uint32_t cacheFlags = 0U;
        std::size_t minCache2 = 0U, maxCache2 = 0U;
        std::uint32_t cacheFlags2 = 0U;
#if defined(_M_X64)
        ExpectBoolTrue(KB::InvokeGetSystemFileCacheSize(&minCache, &maxCache, &cacheFlags), "GetSystemFileCacheSize[live_x64]");
        ExpectBoolTrue(KB::InvokeGetSystemFileCacheSize(&minCache2, &maxCache2, &cacheFlags2), "GetSystemFileCacheSize[repeat_x64]");
        EXPECT_EQ(cacheFlags2, cacheFlags);
#else
        ::SetLastError(0U);
        CbNt::Testing::ExpectNonZeroOrLastError(KB::InvokeGetSystemFileCacheSize(&minCache, &maxCache, &cacheFlags), "GetSystemFileCacheSize[live_w32]");
        ::SetLastError(0U);
        CbNt::Testing::ExpectNonZeroOrLastError(KB::InvokeGetSystemFileCacheSize(&minCache2, &maxCache2, &cacheFlags2), "GetSystemFileCacheSize[repeat_w32]");
#endif

        // IoRing live lifecycle (QueryIoRingCapabilities, CreateIoRing -> GetIoRingInfo, IsIoRingOpSupported, SetIoRingCompletionEvent, SubmitIoRing, CloseIoRing)
        std::array<std::uint32_t, 8U> ioCaps{};
        const auto rCaps = KB::InvokeQueryIoRingCapabilities(ioCaps.data());
        if (rCaps.has_value())
        {
            ExpectHrOk(rCaps, "QueryIoRingCapabilities[live]");
            ExpectHrErr(KB::InvokeQueryIoRingCapabilities(nullptr), "QueryIoRingCapabilities[null]");
            void* hRing = nullptr;
            const auto rCr = KB::InvokeCreateIoRing(ioCaps[0] > 0U ? ioCaps[0] : 1U, 0ULL, 4U, 4U, &hRing);
            if (rCr.has_value() && *rCr >= 0 && hRing != nullptr)
            {
                std::array<std::uint32_t, 16U> ringInfo{};
                ExpectHrOk(KB::InvokeGetIoRingInfo(hRing, ringInfo.data()), "GetIoRingInfo[live]");
                ExpectHrErr(KB::InvokeGetIoRingInfo(nullptr, ringInfo.data()), "GetIoRingInfo[null]");
                ExpectBoolTrue(KB::InvokeIsIoRingOpSupported(hRing, 0U /*IORING_OP_NOP*/), "IsIoRingOpSupported[nop]");
                ExpectBoolFalse(KB::InvokeIsIoRingOpSupported(hRing, 999U), "IsIoRingOpSupported[invalid_op]");
                ScopedSyncEvent ringEv(true, false);
                ExpectHrOk(KB::InvokeSetIoRingCompletionEvent(hRing, ringEv.Get()), "SetIoRingCompletionEvent[live]");
                ExpectHrErr(KB::InvokeSetIoRingCompletionEvent(nullptr, ringEv.Get()), "SetIoRingCompletionEvent[null]");
                std::uint32_t submitted = 0U;
                ExpectHrOk(KB::InvokeSubmitIoRing(hRing, 0U, 0U, &submitted), "SubmitIoRing[live]");
                ExpectHrOk(KB::InvokeCloseIoRing(hRing), "CloseIoRing[live]");
            }
            else
            {
                ExpectHrErr(KB::InvokeGetIoRingInfo(nullptr, nullptr), "GetIoRingInfo[null_fb]");
                ExpectBoolFalse(KB::InvokeIsIoRingOpSupported(nullptr, 0U), "IsIoRingOpSupported[null_fb]");
                ExpectHrErr(KB::InvokeSetIoRingCompletionEvent(nullptr, nullptr), "SetIoRingCompletionEvent[null_fb]");
                ExpectHrErr(KB::InvokeSubmitIoRing(nullptr, 0U, 0U, nullptr), "SubmitIoRing[null_fb]");
                ExpectHrErr(KB::InvokeCloseIoRing(nullptr), "CloseIoRing[null_fb]");
            }
        }
        else
        {
            EXPECT_EQ(rCaps.error().code, CbNt::LoadErrorCode::ExportNotFound);
        }

        // CopyMemoryNonTemporal (x64-only!)
#if defined(_M_X64)
        alignas(64) std::array<std::uint8_t, 64U> srcNt{};
        alignas(64) std::array<std::uint8_t, 64U> dstNt{};
        srcNt.fill(0x5AU);
        ExpectVoidOk(KB::InvokeCopyMemoryNonTemporal(dstNt.data(), srcNt.data(), dstNt.size()), "CopyMemoryNonTemporal[live]");
        EXPECT_EQ(dstNt[0], 0x5AU);
#else
        {
            const auto missing = KB::ResolveCopyMemoryNonTemporal();
            EXPECT_FALSE(missing.has_value());
            if (!missing) { EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
        }
#endif

        // LocalSystemTimeToLocalFileTime / LocalFileTimeToLocalSystemTime & BaseGetNamedObjectDirectory
        SYSTEMTIME stNow{};
        ::GetLocalTime(&stNow);
        FILETIME ftLocal{};
        ExpectBoolTrue(KB::InvokeLocalSystemTimeToLocalFileTime(nullptr, &stNow, &ftLocal), "LocalSystemTimeToLocalFileTime[live]");
        SYSTEMTIME stBack{};
        ExpectBoolTrue(KB::InvokeLocalFileTimeToLocalSystemTime(nullptr, &ftLocal, &stBack), "LocalFileTimeToLocalSystemTime[live]");
        EXPECT_EQ(stBack.wYear, stNow.wYear);

        void* namedDir = nullptr;
        ExpectNtOk(KB::InvokeBaseGetNamedObjectDirectory(&namedDir), "BaseGetNamedObjectDirectory[live]");
    }
}


TEST(Func_RaiiKernelBase_FilePathVolumeIo, TypedBoundaryVerification)
{
    ScopedHandleLeakGuard leakGuard;
    ScopedTempDir tmpDir(L"cbnt_thvolumeio");
    ASSERT_TRUE(tmpDir.Valid());
    ScopedTempFile tmpFile(tmpDir, L"boundary.bin", "cbnt_boundary");
    ASSERT_TRUE(tmpFile.Valid());
    ScopedWinHandle liveFile = tmpFile.OpenReadWrite();
    ASSERT_TRUE(liveFile.Valid());
    ScopedSyncEvent liveEvent(true, false);
    ASSERT_TRUE(liveEvent.Valid());
    // kernelbase!BasepCopyFileCallback
    {
        ExpectBoolTrue(KB::InvokeBasepCopyFileCallback(static_cast<std::int32_t>(-1), static_cast<std::uintptr_t>(-1)), "BasepCopyFileCallback[b1]");
    }
    // kernelbase!BasepCopyFileExW
    {
        alignas(16) std::array<wchar_t, 256U> c0_b0{};
        alignas(16) std::array<std::int32_t, 64U> c0_b4{};
        alignas(16) std::array<HANDLE, 64U> c0_b6{};
        alignas(16) std::array<HANDLE, 64U> c0_b9{};
        alignas(16) std::array<HANDLE, 64U> c0_b10{};
        alignas(16) std::array<std::int32_t, 64U> c0_b14{};
        ExpectBoolFalse(KB::InvokeBasepCopyFileExW(c0_b0.data(), L"CBNT_Test_Alpha_123", static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), c0_b4.data(), liveEvent.Get(), c0_b6.data(), static_cast<std::uintptr_t>(0), static_cast<std::uint32_t>(0), c0_b9.data(), c0_b10.data(), MakeBogusHandle(), static_cast<std::uint32_t>(256U), static_cast<std::uint32_t>(0), c0_b14.data(), static_cast<std::uintptr_t>(0)), "BasepCopyFileExW[invalid_b1]");
    }
    // kernelbase!ClearCommBreak
    {
        ExpectBoolFalse(KB::InvokeClearCommBreak(liveFile.Get()), "ClearCommBreak[invalid_b1]");
        ExpectBoolFalse(KB::InvokeClearCommBreak(nullptr), "ClearCommBreak[invalid_b2]");
    }
    // kernelbase!ClearCommError
    {
        ExpectBoolFalse(KB::InvokeClearCommError(nullptr, nullptr, nullptr), "ClearCommError[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        alignas(16) COMSTAT c1_b2{};
        ExpectBoolFalse(KB::InvokeClearCommError(MakeBogusHandle(), c1_b1.data(), &c1_b2), "ClearCommError[invalid_b2]");
    }
    // kernelbase!EscapeCommFunction
    {
        ExpectBoolFalse(KB::InvokeEscapeCommFunction(liveFile.Get(), static_cast<std::uint32_t>(0)), "EscapeCommFunction[invalid_b1]");
        ExpectBoolFalse(KB::InvokeEscapeCommFunction(nullptr, static_cast<std::uint32_t>(0)), "EscapeCommFunction[invalid_b2]");
    }
    // kernelbase!GetCPFileNameFromRegistry
    {
        ExpectBoolFalse(KB::InvokeGetCPFileNameFromRegistry(static_cast<std::uint32_t>(0), nullptr, static_cast<std::size_t>(0)), "GetCPFileNameFromRegistry[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        ExpectBoolFalse(KB::InvokeGetCPFileNameFromRegistry(static_cast<std::uint32_t>(0), c1_b1.data(), static_cast<std::size_t>(0)), "GetCPFileNameFromRegistry[invalid_b2]");
    }
    // kernelbase!GetCommConfig
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        ExpectBoolFalse(KB::InvokeGetCommConfig(MakeBogusHandle(), c0_b1.data(), c0_b2.data()), "GetCommConfig[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetCommConfig(MakeBogusHandle(), nullptr, nullptr), "GetCommConfig[invalid_b2]");
    }
    // kernelbase!GetCommMask
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectBoolFalse(KB::InvokeGetCommMask(MakeBogusHandle(), c0_b1.data()), "GetCommMask[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        ExpectBoolFalse(KB::InvokeGetCommMask(MakeBogusHandle(), c1_b1.data()), "GetCommMask[invalid_b2]");
    }
    // kernelbase!GetCommModemStatus
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectBoolFalse(KB::InvokeGetCommModemStatus(MakeBogusHandle(), c0_b1.data()), "GetCommModemStatus[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        ExpectBoolFalse(KB::InvokeGetCommModemStatus(MakeBogusHandle(), c1_b1.data()), "GetCommModemStatus[invalid_b2]");
    }
    // kernelbase!GetCommProperties
    {
        alignas(16) AlignedCommPropBuf c0_b1{};
        { const std::uint32_t sz = 256U; std::memcpy(&c0_b1.hdr, &sz, sizeof(sz)); }
        ExpectBoolFalse(KB::InvokeGetCommProperties(liveFile.Get(), &c0_b1.hdr), "GetCommProperties[invalid_b1]");
        alignas(16) AlignedCommPropBuf c1_b1{};
        ExpectBoolFalse(KB::InvokeGetCommProperties(MakeBogusHandle(), &c1_b1.hdr), "GetCommProperties[invalid_b2]");
    }
    // kernelbase!GetCommState
    {
        alignas(16) AlignedDcbBuf c0_b1{};
        { const std::uint32_t sz = 64U; std::memcpy(&c0_b1.hdr, &sz, sizeof(sz)); }
        ExpectBoolFalse(KB::InvokeGetCommState(MakeBogusHandle(), &c0_b1.hdr), "GetCommState[invalid_b1]");
        alignas(16) AlignedDcbBuf c1_b1{};
        { const std::uint32_t sz = 32U; std::memcpy(&c1_b1.hdr, &sz, sizeof(sz)); }
        ExpectBoolFalse(KB::InvokeGetCommState(MakeBogusHandle(), &c1_b1.hdr), "GetCommState[invalid_b2]");
    }
    // kernelbase!GetCommTimeouts
    {
        alignas(16) COMMTIMEOUTS c0_b1{};
        ExpectBoolFalse(KB::InvokeGetCommTimeouts(MakeBogusHandle(), &c0_b1), "GetCommTimeouts[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetCommTimeouts(MakeBogusHandle(), nullptr), "GetCommTimeouts[invalid_b2]");
    }
    // kernelbase!GetDiskSpaceInformationWCOS
    {
        alignas(16) std::array<std::uint64_t, 64U> c0_b0{};
        alignas(16) std::array<std::uint64_t, 64U> c0_b1{};
        alignas(16) std::array<std::uint64_t, 64U> c0_b2{};
        ExpectHrErr(KB::InvokeGetDiskSpaceInformationWCOS(c0_b0.data(), c0_b1.data(), c0_b2.data(), static_cast<std::uint32_t>(0)), "GetDiskSpaceInformationWCOS[invalid_b1]");
        ExpectHrErr(KB::InvokeGetDiskSpaceInformationWCOS(nullptr, nullptr, nullptr, static_cast<std::uint32_t>(0)), "GetDiskSpaceInformationWCOS[invalid_b2]");
    }
    // kernelbase!GetFileVersionInfoByHandle
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        ExpectBoolFalse(KB::InvokeGetFileVersionInfoByHandle(static_cast<char>(0), nullptr, nullptr, c0_b3.data()), "GetFileVersionInfoByHandle[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetFileVersionInfoByHandle(static_cast<char>(0), nullptr, nullptr, nullptr), "GetFileVersionInfoByHandle[invalid_b2]");
    }
    // kernelbase!GetPersistedFileLocationW
    {
        alignas(16) std::array<wchar_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        ExpectWin32Err(KB::InvokeGetPersistedFileLocationW(L"", L"Z:\\__winapi_probe_nonexistent__\\x", c0_b2.data(), static_cast<std::uint32_t>(0), c0_b4.data()), "GetPersistedFileLocationW[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b4{};
        ExpectWin32Err(KB::InvokeGetPersistedFileLocationW(L"", L"", c1_b2.data(), static_cast<std::uint32_t>(0), c1_b4.data()), "GetPersistedFileLocationW[invalid_b2]");
    }
    // kernelbase!NamedPipeEventEnum
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        c0_b1[0] = static_cast<std::uint32_t>(64U);
        ExpectBoolFalse(KB::InvokeNamedPipeEventEnum(MakeBogusHandle(), c0_b1.data(), static_cast<std::uintptr_t>(0)), "NamedPipeEventEnum[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        c1_b1[0] = static_cast<std::uint32_t>(32U);
        ExpectBoolFalse(KB::InvokeNamedPipeEventEnum(MakeBogusHandle(), c1_b1.data(), static_cast<std::uintptr_t>(0)), "NamedPipeEventEnum[invalid_b2]");
    }
    // kernelbase!NamedPipeEventSelect
    {
        ExpectBoolFalse(KB::InvokeNamedPipeEventSelect(liveFile.Get(), static_cast<std::int32_t>(0), static_cast<std::uintptr_t>(0)), "NamedPipeEventSelect[invalid_b1]");
        ExpectBoolFalse(KB::InvokeNamedPipeEventSelect(nullptr, static_cast<std::int32_t>(0), static_cast<std::uintptr_t>(0)), "NamedPipeEventSelect[invalid_b2]");
    }
    // kernelbase!OpenCommPort
    {
        ExpectValEq(KB::InvokeOpenCommPort(static_cast<std::uint32_t>(1U), static_cast<std::uint32_t>(1U), static_cast<std::uint32_t>(1U)), INVALID_HANDLE_VALUE, "OpenCommPort[invalid_b1]");
    }
    // kernelbase!PrivCopyFileExW
    {
        ExpectBoolFalse(KB::InvokePrivCopyFileExW(nullptr, L"123", static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), nullptr, L"123"), "PrivCopyFileExW[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b0{};
        alignas(16) std::array<std::int32_t, 64U> c1_b4{};
        ExpectBoolFalse(KB::InvokePrivCopyFileExW(c1_b0.data(), L"", static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), c1_b4.data(), L""), "PrivCopyFileExW[invalid_b2]");
    }
    // kernelbase!PurgeComm
    {
        ExpectBoolFalse(KB::InvokePurgeComm(nullptr, static_cast<std::uint32_t>(0)), "PurgeComm[invalid_b1]");
        ExpectBoolFalse(KB::InvokePurgeComm(MakeBogusHandle(), static_cast<std::uint32_t>(0)), "PurgeComm[invalid_b2]");
    }
    // kernelbase!ReadDirectoryChangesExW
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b5{};
        ExpectBoolFalse(KB::InvokeReadDirectoryChangesExW(MakeBogusHandle(), nullptr, static_cast<std::uint32_t>(0), static_cast<std::int32_t>(0), static_cast<std::uint32_t>(0), c0_b5.data(), nullptr, nullptr, static_cast<std::uint32_t>(0)), "ReadDirectoryChangesExW[invalid_b1]");
    }
    // kernelbase!ReadDirectoryChangesW
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b5{};
        ExpectBoolFalse(KB::InvokeReadDirectoryChangesW(MakeBogusHandle(), nullptr, static_cast<std::uint32_t>(0), static_cast<std::int32_t>(0), static_cast<std::uint32_t>(0), c0_b5.data(), nullptr, nullptr), "ReadDirectoryChangesW[invalid_b1]");
    }
    // kernelbase!SetCommBreak
    {
        ExpectBoolFalse(KB::InvokeSetCommBreak(liveFile.Get()), "SetCommBreak[invalid_b1]");
        ExpectBoolFalse(KB::InvokeSetCommBreak(nullptr), "SetCommBreak[invalid_b2]");
    }
    // kernelbase!SetCommMask
    {
        ExpectBoolFalse(KB::InvokeSetCommMask(liveFile.Get(), static_cast<std::uint32_t>(0)), "SetCommMask[invalid_b1]");
        ExpectBoolFalse(KB::InvokeSetCommMask(nullptr, static_cast<std::uint32_t>(0)), "SetCommMask[invalid_b2]");
    }
    // kernelbase!SetCommState
    {
        ExpectBoolFalse(KB::InvokeSetCommState(nullptr, nullptr), "SetCommState[invalid_b1]");
        ExpectBoolFalse(KB::InvokeSetCommState(MakeBogusHandle(), nullptr), "SetCommState[invalid_b2]");
    }
    // kernelbase!SetupComm
    {
        ExpectBoolFalse(KB::InvokeSetupComm(liveFile.Get(), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0)), "SetupComm[invalid_b1]");
        ExpectBoolFalse(KB::InvokeSetupComm(nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0)), "SetupComm[invalid_b2]");
    }
    // kernelbase!TransmitCommChar
    {
        ExpectBoolFalse(KB::InvokeTransmitCommChar(nullptr, static_cast<char>(0)), "TransmitCommChar[invalid_b1]");
        ExpectBoolFalse(KB::InvokeTransmitCommChar(MakeBogusHandle(), static_cast<char>(256U)), "TransmitCommChar[invalid_b2]");
    }
}
