#include "TestHelpers.h"

#include <array>

namespace
{
    struct RuntimeTestConfig
    {
        static constexpr std::int16_t ExpectedMinYear = 2024;
        // Standard IEEE 802.3 CRC-32 check value for ASCII "123456789"
        static constexpr std::uint32_t KnownCrc32CheckValue = 0xCBF43926U;
    };
} // namespace

TEST(NtDllObject, NtDuplicateQueryAndCloseHandle)
{
    auto fnCreateEv = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtCreateEvent>("NtCreateEvent");
    auto fnDup = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtDuplicateObject>("NtDuplicateObject");
    auto fnQuery = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtQueryObject>("NtQueryObject");
    auto fnClose = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtClose>("NtClose");

    ASSERT_TRUE(fnCreateEv.has_value());
    ASSERT_TRUE(fnDup.has_value());
    ASSERT_TRUE(fnQuery.has_value());
    ASSERT_TRUE(fnClose.has_value());

    CbNt::Testing::UniqueNtHandle original;
    ASSERT_EQ(
        (*fnCreateEv)(original.Put(), EVENT_ALL_ACCESS, nullptr, CbNt::NtDll::EventType::NotificationEvent, FALSE),
        CbNt::StatusCode::Success);

    CbNt::Testing::UniqueNtHandle duplicate;
    ASSERT_EQ(
        (*fnDup)(
            CbNt::NtDll::CurrentProcessHandle,
            original.Get(),
            CbNt::NtDll::CurrentProcessHandle,
            duplicate.Put(),
            0,
            0,
            DUPLICATE_SAME_ACCESS),
        CbNt::StatusCode::Success);
    ASSERT_TRUE(static_cast<bool>(duplicate));

    CbNt::NtDll::ObjectBasicInformation obi{};
    std::uint32_t retLen{ 0 };
    ASSERT_EQ(
        (*fnQuery)(
            original.Get(),
            CbNt::NtDll::ObjectInformationClass::ObjectBasicInformation,
            &obi,
            sizeof(obi),
            &retLen),
        CbNt::StatusCode::Success);
    EXPECT_GE(obi.handleCount, 2U);

    // Close duplicate explicitly and verify handle count decrements
    HANDLE rawDup = duplicate.Get();
    duplicate.Reset();
    static_cast<void>(rawDup);

    ASSERT_EQ(
        (*fnQuery)(
            original.Get(),
            CbNt::NtDll::ObjectInformationClass::ObjectBasicInformation,
            &obi,
            sizeof(obi),
            &retLen),
        CbNt::StatusCode::Success);
    EXPECT_EQ(obi.handleCount, 1U);
}

TEST(NtDllTimeAndRuntime, SystemTimePerformanceCounterTimerResolutionAndFieldsRoundTrip)
{
    auto fnSysTime = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtQuerySystemTime>("NtQuerySystemTime");
    auto fnQpc = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtQueryPerformanceCounter>(
        "NtQueryPerformanceCounter");
    auto fnTimerRes = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtQueryTimerResolution>(
        "NtQueryTimerResolution");
    auto fnToFields = CbNt::NtDll::Resolve<CbNt::NtDll::TFnRtlTimeToTimeFields>("RtlTimeToTimeFields");
    auto fnFromFields = CbNt::NtDll::Resolve<CbNt::NtDll::TFnRtlTimeFieldsToTime>("RtlTimeFieldsToTime");

    ASSERT_TRUE(fnSysTime.has_value());
    ASSERT_TRUE(fnQpc.has_value());
    ASSERT_TRUE(fnTimerRes.has_value());
    ASSERT_TRUE(fnToFields.has_value());
    ASSERT_TRUE(fnFromFields.has_value());

    LARGE_INTEGER sysTime{};
    ASSERT_EQ((*fnSysTime)(&sysTime), CbNt::StatusCode::Success);
    EXPECT_GT(sysTime.QuadPart, 0LL);

    CbNt::NtDll::TimeFields fields{};
    (*fnToFields)(&sysTime, &fields);
    EXPECT_GE(fields.year, RuntimeTestConfig::ExpectedMinYear);
    EXPECT_GE(fields.month, 1);
    EXPECT_LE(fields.month, 12);
    EXPECT_GE(fields.day, 1);
    EXPECT_LE(fields.day, 31);

    LARGE_INTEGER roundTrip{};
    EXPECT_NE((*fnFromFields)(&fields, &roundTrip), 0U);
    // TimeFields has millisecond precision (10,000 * 100ns)
    EXPECT_LT(std::abs(sysTime.QuadPart - roundTrip.QuadPart), 10000LL);

    LARGE_INTEGER counter1{};
    LARGE_INTEGER freq{};
    ASSERT_EQ((*fnQpc)(&counter1, &freq), CbNt::StatusCode::Success);
    EXPECT_GT(counter1.QuadPart, 0LL);
    EXPECT_GT(freq.QuadPart, 0LL);

    std::uint32_t maxRes{ 0 };
    std::uint32_t minRes{ 0 };
    std::uint32_t curRes{ 0 };
    ASSERT_EQ((*fnTimerRes)(&maxRes, &minRes, &curRes), CbNt::StatusCode::Success);
    EXPECT_GE(maxRes, minRes);
    EXPECT_GT(curRes, 0U);
}

TEST(NtDllTimeAndRuntime, UnicodeStringDosErrorAndCrc32)
{
    auto fnInit = CbNt::NtDll::Resolve<CbNt::NtDll::TFnRtlInitUnicodeString>("RtlInitUnicodeString");
    auto fnEqual = CbNt::NtDll::Resolve<CbNt::NtDll::TFnRtlEqualUnicodeString>("RtlEqualUnicodeString");
    auto fnHash = CbNt::NtDll::Resolve<CbNt::NtDll::TFnRtlHashUnicodeString>("RtlHashUnicodeString");
    auto fnDosErr = CbNt::NtDll::Resolve<CbNt::NtDll::TFnRtlNtStatusToDosError>("RtlNtStatusToDosError");
    auto fnCrc32 = CbNt::NtDll::Resolve<CbNt::NtDll::TFnRtlComputeCrc32>("RtlComputeCrc32");

    ASSERT_TRUE(fnInit.has_value());
    ASSERT_TRUE(fnEqual.has_value());
    ASSERT_TRUE(fnHash.has_value());
    ASSERT_TRUE(fnDosErr.has_value());
    ASSERT_TRUE(fnCrc32.has_value());

    CbNt::NtDll::UnicodeString s1{};
    CbNt::NtDll::UnicodeString s2{};
    (*fnInit)(&s1, L"CBNT");
    (*fnInit)(&s2, L"cbnt");
    EXPECT_EQ(s1.length, 8U);
    EXPECT_EQ(s1.maximumLength, 10U);

    EXPECT_EQ((*fnEqual)(&s1, &s2, FALSE), 0U);
    EXPECT_NE((*fnEqual)(&s1, &s2, TRUE), 0U);

    std::uint32_t h1{ 0 };
    std::uint32_t h2{ 0 };
    ASSERT_EQ(
        (*fnHash)(&s1, TRUE, CbNt::NtDll::RtlHashAlgorithm::Default, &h1),
        CbNt::StatusCode::Success);
    ASSERT_EQ(
        (*fnHash)(&s2, TRUE, CbNt::NtDll::RtlHashAlgorithm::Default, &h2),
        CbNt::StatusCode::Success);
    EXPECT_EQ(h1, h2);

    EXPECT_EQ((*fnDosErr)(CbNt::StatusCode::Success), static_cast<std::uint32_t>(ERROR_SUCCESS));
    EXPECT_EQ((*fnDosErr)(CbNt::StatusCode::AccessDenied), static_cast<std::uint32_t>(ERROR_ACCESS_DENIED));
    EXPECT_EQ((*fnDosErr)(CbNt::StatusCode::InvalidHandle), static_cast<std::uint32_t>(ERROR_INVALID_HANDLE));

    constexpr std::array<char, 9> kCrcInput{ '1', '2', '3', '4', '5', '6', '7', '8', '9' };
    const std::uint32_t crc = (*fnCrc32)(0U, kCrcInput.data(), static_cast<std::uint32_t>(kCrcInput.size()));
    EXPECT_EQ(crc, RuntimeTestConfig::KnownCrc32CheckValue);
}
