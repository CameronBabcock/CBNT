#include "TestHelpers.h"

namespace
{
    struct ThreadTestConfig
    {
        // Relative 1 millisecond in 100-nanosecond units (negative = relative delay)
        static constexpr LONGLONG OneMillisecondRelative100Ns = -10000LL;
    };
} // namespace

TEST(NtDllThread, NtQueryInformationThreadSelfMatchesIds)
{
    auto fn = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtQueryInformationThread>("NtQueryInformationThread");
    ASSERT_TRUE(fn.has_value());

    CbNt::NtDll::ThreadBasicInformation tbi{};
    std::uint32_t retLen{ 0 };
    const CbNt::NtStatus status = (*fn)(
        CbNt::NtDll::CurrentThreadHandle,
        CbNt::NtDll::ThreadInformationClass::ThreadBasicInformation,
        &tbi,
        sizeof(tbi),
        &retLen);
    ASSERT_EQ(status, CbNt::StatusCode::Success);
    EXPECT_EQ(retLen, sizeof(tbi));
    EXPECT_NE(tbi.tebBaseAddress, nullptr);
    EXPECT_EQ(
        reinterpret_cast<std::uintptr_t>(tbi.clientId.uniqueProcess),
        static_cast<std::uintptr_t>(::GetCurrentProcessId()));
    EXPECT_EQ(
        reinterpret_cast<std::uintptr_t>(tbi.clientId.uniqueThread),
        static_cast<std::uintptr_t>(::GetCurrentThreadId()));
}

TEST(NtDllThread, NtDelayExecutionYieldTestAlertAndProcessorNumber)
{
    auto fnDelay = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtDelayExecution>("NtDelayExecution");
    auto fnYield = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtYieldExecution>("NtYieldExecution");
    auto fnTestAlert = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtTestAlert>("NtTestAlert");
    auto fnCpu = CbNt::NtDll::Resolve<CbNt::NtDll::TFnNtGetCurrentProcessorNumber>(
        "NtGetCurrentProcessorNumber");

    ASSERT_TRUE(fnDelay.has_value());
    ASSERT_TRUE(fnYield.has_value());
    ASSERT_TRUE(fnTestAlert.has_value());
    ASSERT_TRUE(fnCpu.has_value());

    LARGE_INTEGER delay{};
    delay.QuadPart = ThreadTestConfig::OneMillisecondRelative100Ns;
    EXPECT_EQ((*fnDelay)(FALSE, &delay), CbNt::StatusCode::Success);

    const CbNt::NtStatus yieldStatus = (*fnYield)();
    EXPECT_TRUE(CbNt::IsNtSuccess(yieldStatus));

    const CbNt::NtStatus alertStatus = (*fnTestAlert)();
    EXPECT_TRUE(
        alertStatus == CbNt::StatusCode::Success ||
        alertStatus == CbNt::StatusCode::Alerted);

    const std::uint32_t cpuNum = (*fnCpu)();
    EXPECT_LT(cpuNum, 1024U);
}
