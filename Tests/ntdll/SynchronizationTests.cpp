#include "TestHelpers.h"

#include <array>

namespace
{
    struct SyncTestConfig
    {
        static constexpr std::int32_t SemaphoreInitialCount = 1;
        static constexpr std::int32_t SemaphoreMaxCount = 3;
    };
} // namespace

TEST(NtDllSynchronization, NtEventCreateSetResetQueryAndWait)
{
    auto fnCreate = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtCreateEvent>("NtCreateEvent");
    auto fnSet = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtSetEvent>("NtSetEvent");
    auto fnReset = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtResetEvent>("NtResetEvent");
    auto fnQuery = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtQueryEvent>("NtQueryEvent");
    auto fnWait = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtWaitForSingleObject>("NtWaitForSingleObject");

    ASSERT_TRUE(fnCreate.has_value());
    ASSERT_TRUE(fnSet.has_value());
    ASSERT_TRUE(fnReset.has_value());
    ASSERT_TRUE(fnQuery.has_value());
    ASSERT_TRUE(fnWait.has_value());

    CbNt::Testing::UniqueNtHandle eventHandle;
    ASSERT_EQ(
        (*fnCreate)(
            eventHandle.Put(),
            EVENT_ALL_ACCESS,
            nullptr,
            CbNt::NtDll::EventType::NotificationEvent,
            FALSE),
        CbNt::StatusCode::Success);

    // Zero timeout on non-signaled event must return STATUS_TIMEOUT
    LARGE_INTEGER zeroTimeout{};
    zeroTimeout.QuadPart = 0;
    EXPECT_EQ((*fnWait)(eventHandle.Get(), FALSE, &zeroTimeout), CbNt::StatusCode::Timeout);

    // Signal event and verify previous state was 0
    std::int32_t prevState{ -1 };
    EXPECT_EQ((*fnSet)(eventHandle.Get(), &prevState), CbNt::StatusCode::Success);
    EXPECT_EQ(prevState, 0);

    // Query event confirms NotificationEvent & signaled state (1)
    CbNt::NtDll::EventBasicInformation ebi{};
    std::uint32_t retLen{ 0 };
    EXPECT_EQ(
        (*fnQuery)(
            eventHandle.Get(),
            CbNt::NtDll::EventInformationClass::EventBasicInformation,
            &ebi,
            sizeof(ebi),
            &retLen),
        CbNt::StatusCode::Success);
    EXPECT_EQ(ebi.eventType, static_cast<std::int32_t>(CbNt::NtDll::EventType::NotificationEvent));
    EXPECT_EQ(ebi.eventState, 1);

    // Wait now succeeds immediately
    EXPECT_EQ((*fnWait)(eventHandle.Get(), FALSE, &zeroTimeout), CbNt::StatusCode::Wait0);

    // Reset event and verify previous state was 1
    EXPECT_EQ((*fnReset)(eventHandle.Get(), &prevState), CbNt::StatusCode::Success);
    EXPECT_EQ(prevState, 1);
    EXPECT_EQ((*fnWait)(eventHandle.Get(), FALSE, &zeroTimeout), CbNt::StatusCode::Timeout);
}

TEST(NtDllSynchronization, NtMutantCreateQueryReleaseAndErrorCondition)
{
    auto fnCreate = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtCreateMutant>("NtCreateMutant");
    auto fnQuery = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtQueryMutant>("NtQueryMutant");
    auto fnRelease = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtReleaseMutant>("NtReleaseMutant");

    ASSERT_TRUE(fnCreate.has_value());
    ASSERT_TRUE(fnQuery.has_value());
    ASSERT_TRUE(fnRelease.has_value());

    CbNt::Testing::UniqueNtHandle mutantHandle;
    ASSERT_EQ((*fnCreate)(mutantHandle.Put(), MUTANT_ALL_ACCESS, nullptr, TRUE), CbNt::StatusCode::Success);

    CbNt::NtDll::MutantBasicInformation mbi{};
    std::uint32_t retLen{ 0 };
    ASSERT_EQ(
        (*fnQuery)(
            mutantHandle.Get(),
            CbNt::NtDll::MutantInformationClass::MutantBasicInformation,
            &mbi,
            sizeof(mbi),
            &retLen),
        CbNt::StatusCode::Success);
    EXPECT_NE(mbi.ownedByCaller, 0U);
    EXPECT_EQ(mbi.abandonedState, 0U);

    std::int32_t prevCount{ -1 };
    EXPECT_EQ((*fnRelease)(mutantHandle.Get(), &prevCount), CbNt::StatusCode::Success);

    // Releasing an unowned mutant must fail with STATUS_MUTANT_NOT_OWNED
    EXPECT_EQ((*fnRelease)(mutantHandle.Get(), &prevCount), CbNt::StatusCode::MutantNotOwned);
}

TEST(NtDllSynchronization, NtSemaphoreCreateQueryReleaseAndWaitMultiple)
{
    auto fnCreate = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtCreateSemaphore>("NtCreateSemaphore");
    auto fnQuery = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtQuerySemaphore>("NtQuerySemaphore");
    auto fnRelease = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtReleaseSemaphore>("NtReleaseSemaphore");
    auto fnWaitMult = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtWaitForMultipleObjects>(
        "NtWaitForMultipleObjects");

    ASSERT_TRUE(fnCreate.has_value());
    ASSERT_TRUE(fnQuery.has_value());
    ASSERT_TRUE(fnRelease.has_value());
    ASSERT_TRUE(fnWaitMult.has_value());

    CbNt::Testing::UniqueNtHandle semHandle;
    ASSERT_EQ(
        (*fnCreate)(
            semHandle.Put(),
            SEMAPHORE_ALL_ACCESS,
            nullptr,
            SyncTestConfig::SemaphoreInitialCount,
            SyncTestConfig::SemaphoreMaxCount),
        CbNt::StatusCode::Success);

    CbNt::NtDll::SemaphoreBasicInformation sbi{};
    std::uint32_t retLen{ 0 };
    ASSERT_EQ(
        (*fnQuery)(
            semHandle.Get(),
            CbNt::NtDll::SemaphoreInformationClass::SemaphoreBasicInformation,
            &sbi,
            sizeof(sbi),
            &retLen),
        CbNt::StatusCode::Success);
    EXPECT_EQ(sbi.currentCount, SyncTestConfig::SemaphoreInitialCount);
    EXPECT_EQ(sbi.maximumCount, SyncTestConfig::SemaphoreMaxCount);

    std::int32_t prevCount{ 0 };
    EXPECT_EQ((*fnRelease)(semHandle.Get(), 2, &prevCount), CbNt::StatusCode::Success);
    EXPECT_EQ(prevCount, 1);

    // Exceeding maximum count must fail with STATUS_SEMAPHORE_LIMIT_EXCEEDED
    EXPECT_EQ((*fnRelease)(semHandle.Get(), 1, &prevCount), CbNt::StatusCode::SemaphoreLimitExceeded);

    // Wait via NtWaitForMultipleObjects decrements count by 1
    std::array<HANDLE, 1> handles{ semHandle.Get() };
    LARGE_INTEGER zeroTimeout{};
    EXPECT_EQ(
        (*fnWaitMult)(1U, handles.data(), CbNt::NtDll::WaitType::WaitAny, FALSE, &zeroTimeout),
        CbNt::StatusCode::Wait0);
}
