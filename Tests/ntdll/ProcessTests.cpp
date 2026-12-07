#include "TestHelpers.h"

namespace
{
    struct ProcessTestConfig
    {
        static constexpr std::uint32_t ExpectedPageSize = 4096U;
        static constexpr std::uint32_t MinWindowsMajorVersion = 10U;
        static constexpr std::uint32_t MinWindows10Build = 10240U;
        static constexpr std::uint32_t InvalidInfoClassId = 0xFFFFU;
    };
} // namespace

TEST(NtDllProcess, NtQuerySystemInformationBasicAndErrorHandling)
{
    auto fn = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtQuerySystemInformation>("NtQuerySystemInformation");
    ASSERT_TRUE(fn.has_value());

    CbNt::NtDll::SystemBasicInformation sbi{};
    std::uint32_t retLen{ 0 };
    const CbNt::NtStatus status = (*fn)(
        CbNt::NtDll::SystemInformationClass::SystemBasicInformation,
        &sbi,
        sizeof(sbi),
        &retLen);
    ASSERT_EQ(status, CbNt::StatusCode::Success);
    EXPECT_EQ(retLen, sizeof(sbi));
    EXPECT_EQ(sbi.pageSize, ProcessTestConfig::ExpectedPageSize);
    EXPECT_GT(sbi.numberOfProcessors, 0);
    EXPECT_GT(sbi.numberOfPhysicalPages, 0U);

    // Undersized buffer must return STATUS_INFO_LENGTH_MISMATCH
    std::uint32_t smallBuf{ 0 };
    const CbNt::NtStatus smallStatus = (*fn)(
        CbNt::NtDll::SystemInformationClass::SystemBasicInformation,
        &smallBuf,
        sizeof(smallBuf),
        &retLen);
    EXPECT_EQ(smallStatus, CbNt::StatusCode::InfoLengthMismatch);

    // Invalid info class must return STATUS_INVALID_INFO_CLASS
    const CbNt::NtStatus badClass = (*fn)(
        static_cast<CbNt::NtDll::SystemInformationClass>(ProcessTestConfig::InvalidInfoClassId),
        &sbi,
        sizeof(sbi),
        &retLen);
    EXPECT_EQ(badClass, CbNt::StatusCode::InvalidInfoClass);
}

TEST(NtDllProcess, NtQueryInformationProcessAndRtlGetCurrentPeb)
{
    auto fnQueryProc = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtQueryInformationProcess>(
        "NtQueryInformationProcess");
    auto fnPeb = CbNt::NtDll::Resolve<CbNt::NtDll::TFnRtlGetCurrentPeb>("RtlGetCurrentPeb");
    ASSERT_TRUE(fnQueryProc.has_value());
    ASSERT_TRUE(fnPeb.has_value());

    CbNt::NtDll::ProcessBasicInformation pbi{};
    std::uint32_t retLen{ 0 };
    const CbNt::NtStatus status = (*fnQueryProc)(
        CbNt::NtDll::CurrentProcessHandle,
        CbNt::NtDll::ProcessInformationClass::ProcessBasicInformation,
        &pbi,
        sizeof(pbi),
        &retLen);
    ASSERT_EQ(status, CbNt::StatusCode::Success);
    EXPECT_EQ(retLen, sizeof(pbi));
    EXPECT_EQ(pbi.uniqueProcessId, static_cast<std::uintptr_t>(::GetCurrentProcessId()));
    EXPECT_NE(pbi.pebBaseAddress, nullptr);
    EXPECT_EQ(pbi.pebBaseAddress, (*fnPeb)());

    // Error check: invalid handle
    const CbNt::NtStatus badHandle = (*fnQueryProc)(
        reinterpret_cast<HANDLE>(static_cast<std::intptr_t>(0x12345670)),
        CbNt::NtDll::ProcessInformationClass::ProcessBasicInformation,
        &pbi,
        sizeof(pbi),
        &retLen);
    EXPECT_EQ(badHandle, CbNt::StatusCode::InvalidHandle);
}

TEST(NtDllProcess, NtOpenProcessSelfAndClose)
{
    auto fnOpen = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtOpenProcess>("NtOpenProcess");
    ASSERT_TRUE(fnOpen.has_value());

    CbNt::NtDll::ObjectAttributes oa{};
    CbNt::NtDll::ClientId cid{};
    cid.uniqueProcess = reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(::GetCurrentProcessId()));

    CbNt::Testing::UniqueNtHandle procHandle;
    const CbNt::NtStatus status = (*fnOpen)(procHandle.Put(), PROCESS_QUERY_LIMITED_INFORMATION, &oa, &cid);
    ASSERT_EQ(status, CbNt::StatusCode::Success);
    EXPECT_TRUE(static_cast<bool>(procHandle));
}

TEST(NtDllProcess, RtlGetVersionAndRtlGetNtVersionNumbersConsistency)
{
    auto fnVer = CbNt::NtDll::Resolve<CbNt::NtDll::TFnRtlGetVersion>("RtlGetVersion");
    auto fnNums = CbNt::NtDll::Resolve<CbNt::NtDll::TFnRtlGetNtVersionNumbers>("RtlGetNtVersionNumbers");
    ASSERT_TRUE(fnVer.has_value());
    ASSERT_TRUE(fnNums.has_value());

    CbNt::NtDll::RtlOsVersionInfoExW verInfo{};
    ASSERT_EQ((*fnVer)(&verInfo), CbNt::StatusCode::Success);
    EXPECT_GE(verInfo.majorVersion, ProcessTestConfig::MinWindowsMajorVersion);
    EXPECT_GE(verInfo.buildNumber, ProcessTestConfig::MinWindows10Build);

    std::uint32_t major{ 0 };
    std::uint32_t minor{ 0 };
    std::uint32_t buildWithFlags{ 0 };
    (*fnNums)(&major, &minor, &buildWithFlags);

    // Note: RtlGetNtVersionNumbers stores build type flags in the high 16 bits (0xF0000000).
    const std::uint32_t cleanBuild = buildWithFlags & 0x0000FFFFU;
    EXPECT_EQ(major, verInfo.majorVersion);
    EXPECT_EQ(minor, verInfo.minorVersion);
    EXPECT_EQ(cleanBuild, verInfo.buildNumber);
}
