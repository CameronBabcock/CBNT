#include "TestHelpers.h"

#include <array>
#include <string>

namespace
{
    struct Kernel32TestConfig
    {
        static constexpr DWORD MappingSizeBytes = 4096U;
        static constexpr std::uint8_t SentinelByte = 0xA5U;
    };
} // namespace

TEST(Kernel32SystemAndProcess, MemoryStatusSystemTimesComputerNameAndImagePath)
{
    auto fnMem = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnGlobalMemoryStatusEx>("GlobalMemoryStatusEx");
    auto fnTimes = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnGetSystemTimes>("GetSystemTimes");
    auto fnComp = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnGetComputerNameExW>("GetComputerNameExW");
    auto fnImg = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnQueryFullProcessImageNameW>(
        "QueryFullProcessImageNameW");

    ASSERT_TRUE(fnMem.has_value());
    ASSERT_TRUE(fnTimes.has_value());
    ASSERT_TRUE(fnComp.has_value());
    ASSERT_TRUE(fnImg.has_value());

    MEMORYSTATUSEX ms{};
    ms.dwLength = sizeof(ms);
    ASSERT_NE((*fnMem)(&ms), 0);
    EXPECT_GT(ms.ullTotalPhys, 0ULL);

    FILETIME idle{};
    FILETIME kernel{};
    FILETIME user{};
    ASSERT_NE((*fnTimes)(&idle, &kernel, &user), 0);
    EXPECT_TRUE(kernel.dwHighDateTime > 0U || kernel.dwLowDateTime > 0U);

    std::array<wchar_t, 256> compName{};
    DWORD compLen = static_cast<DWORD>(compName.size());
    ASSERT_NE((*fnComp)(ComputerNameDnsHostname, compName.data(), &compLen), 0);
    EXPECT_GT(compLen, 0U);

    std::array<wchar_t, MAX_PATH> imgBuf{};
    DWORD imgLen = static_cast<DWORD>(imgBuf.size());
    ASSERT_NE((*fnImg)(::GetCurrentProcess(), 0U, imgBuf.data(), &imgLen), 0);
    EXPECT_GT(imgLen, 0U);
}

TEST(Kernel32EnvironmentAndMapping, EnvironmentRoundTripAndAnonymousFileMapping)
{
    auto fnSetEnv = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnSetEnvironmentVariableW>(
        "SetEnvironmentVariableW");
    auto fnGetEnv = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnGetEnvironmentVariableW>(
        "GetEnvironmentVariableW");
    auto fnCreateMap = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnCreateFileMappingW>(
        "CreateFileMappingW");
    auto fnMap = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnMapViewOfFile>("MapViewOfFile");
    auto fnUnmap = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnUnmapViewOfFile>("UnmapViewOfFile");

    ASSERT_TRUE(fnSetEnv.has_value());
    ASSERT_TRUE(fnGetEnv.has_value());
    ASSERT_TRUE(fnCreateMap.has_value());
    ASSERT_TRUE(fnMap.has_value());
    ASSERT_TRUE(fnUnmap.has_value());

    constexpr const wchar_t* kVarName = L"CBNT_COMPAT_TEST_VAR";
    constexpr const wchar_t* kVarVal = L"Verified26340";
    ASSERT_NE((*fnSetEnv)(kVarName, kVarVal), 0);

    std::array<wchar_t, 64> valBuf{};
    const DWORD got = (*fnGetEnv)(kVarName, valBuf.data(), static_cast<DWORD>(valBuf.size()));
    EXPECT_EQ(std::wstring(valBuf.data(), got), kVarVal);
    EXPECT_NE((*fnSetEnv)(kVarName, nullptr), 0);

    CbNt::Testing::UniqueWin32Handle mapping{ (*fnCreateMap)(
        INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0U, Kernel32TestConfig::MappingSizeBytes, nullptr) };
    ASSERT_TRUE(static_cast<bool>(mapping));

    void* view = (*fnMap)(mapping.Get(), FILE_MAP_ALL_ACCESS, 0U, 0U, Kernel32TestConfig::MappingSizeBytes);
    ASSERT_NE(view, nullptr);
    auto* bytes = static_cast<std::uint8_t*>(view);
    bytes[0] = Kernel32TestConfig::SentinelByte;
    EXPECT_EQ(bytes[0], Kernel32TestConfig::SentinelByte);
    EXPECT_NE((*fnUnmap)(view), 0);
}

TEST(Kernel32FileIo, CreateFileWriteReadSizeAndCleanupRoundTrip)
{
    auto fnTemp = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnGetTempPathW>("GetTempPathW");
    auto fnCreateW = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnCreateFileW>("CreateFileW");
    auto fnWrite = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnWriteFile>("WriteFile");
    auto fnRead = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnReadFile>("ReadFile");
    auto fnSize = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnGetFileSizeEx>("GetFileSizeEx");
    auto fnDelete = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnDeleteFileW>("DeleteFileW");
    auto fnClose = CbNt::Kernel32::Resolve<CbNt::Kernel32::TFnCloseHandle>("CloseHandle");

    ASSERT_TRUE(fnTemp.has_value());
    ASSERT_TRUE(fnCreateW.has_value());
    ASSERT_TRUE(fnWrite.has_value());
    ASSERT_TRUE(fnRead.has_value());
    ASSERT_TRUE(fnSize.has_value());
    ASSERT_TRUE(fnDelete.has_value());
    ASSERT_TRUE(fnClose.has_value());

    std::array<wchar_t, MAX_PATH> tempDir{};
    const DWORD tempLen = (*fnTemp)(static_cast<DWORD>(tempDir.size()), tempDir.data());
    ASSERT_GT(tempLen, 0U);
    const std::wstring filePath =
        std::wstring(tempDir.data(), tempLen) + L"winapi_createfile_roundtrip_26340.tmp";

    struct ScopedTempFile
    {
        CbNt::Kernel32::TFnDeleteFileW deleteFn;
        std::wstring path;
        ~ScopedTempFile() noexcept
        {
            static_cast<void>(deleteFn(path.c_str()));
        }
    } tempGuard{ *fnDelete, filePath };

    constexpr const char payload[] = "CBNT-CreateFileW-to-NtCreateFile-Verified";
    constexpr DWORD payloadLen = static_cast<DWORD>(sizeof(payload) - 1U);

    {
        HANDLE rawWrite = (*fnCreateW)(
            filePath.c_str(),
            GENERIC_WRITE,
            0U,
            nullptr,
            CREATE_ALWAYS,
            FILE_ATTRIBUTE_TEMPORARY,
            nullptr);
        ASSERT_NE(rawWrite, INVALID_HANDLE_VALUE);
        DWORD written{ 0 };
        EXPECT_NE((*fnWrite)(rawWrite, payload, payloadLen, &written, nullptr), 0);
        EXPECT_EQ(written, payloadLen);
        EXPECT_NE((*fnClose)(rawWrite), 0);
    }

    {
        CbNt::Testing::UniqueWin32Handle readHandle{ (*fnCreateW)(
            filePath.c_str(),
            GENERIC_READ,
            FILE_SHARE_READ,
            nullptr,
            OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL,
            nullptr) };
        ASSERT_TRUE(static_cast<bool>(readHandle));

        LARGE_INTEGER fileSize{};
        ASSERT_NE((*fnSize)(readHandle.Get(), &fileSize), 0);
        EXPECT_EQ(fileSize.QuadPart, static_cast<LONGLONG>(payloadLen));

        std::array<char, 64> readBuf{};
        DWORD bytesRead{ 0 };
        ASSERT_NE((*fnRead)(readHandle.Get(), readBuf.data(), payloadLen, &bytesRead, nullptr), 0);
        EXPECT_EQ(bytesRead, payloadLen);
        EXPECT_EQ(std::string(readBuf.data(), bytesRead), std::string(payload, payloadLen));
    }
}
