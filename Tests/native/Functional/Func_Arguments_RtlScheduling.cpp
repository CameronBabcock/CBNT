/// @file Func_Arguments_RtlScheduling.cpp
/// @brief UMS retirement, per-thread memory locks and owned notification subscriptions.
#include <gtest/gtest.h>
#include "../YieldStatus.h"
#include "Native/WindowsNative.h"
#include "SubsystemFixtures.h"
#include "TestFixtures.h"

#include <array>
#include <atomic>
#include <bit>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <thread>
#include <utility>

namespace
{
namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;
constexpr NT::NtStatus kUnsupported = static_cast<NT::NtStatus>(0xC00000BBU);
constexpr NT::NtStatus kNotLocked = static_cast<NT::NtStatus>(0xC000002AU);
constexpr NT::NtStatus kBadParameter = static_cast<NT::NtStatus>(0xC000000DU);

TEST(Func_Arguments_RtlScheduling, YieldExecution)
{
    namespace Check = CbNt::Native::Tests;
    const auto exercise = []()
    {
        const auto before = ::GetCurrentThreadId();
        ::SetLastError(0x54321U);
        const auto nt = NT::InvokeNtYieldExecution().value();
        const auto ntError = ::GetLastError();
        EXPECT_TRUE(Check::IsYieldOutcome(static_cast<std::uint32_t>(nt))) << nt;
        EXPECT_EQ(ntError, 0x54321U);
        EXPECT_EQ(::GetCurrentThreadId(), before);

        ::SetLastError(0x12345U);
        const auto zw = NT::InvokeZwYieldExecution().value();
        const auto zwError = ::GetLastError();
        EXPECT_TRUE(Check::IsYieldOutcome(static_cast<std::uint32_t>(zw))) << zw;
        EXPECT_EQ(zwError, 0x12345U);
        EXPECT_EQ(::GetCurrentThreadId(), before);
    };

    // The scheduler can choose differently on every call, even between
    // the two aliases or when a runnable peer exists on another processor.
    const auto saved = ::GetLastError();
    ASSERT_NE(NT::ResolveNtYieldExecution().value(), nullptr);
    ASSERT_NE(NT::ResolveZwYieldExecution().value(), nullptr);
    exercise();
    exercise();
    std::atomic<bool> ready{};
    {
        std::jthread peer([&ready](std::stop_token stop)
        {
            ready.store(true, std::memory_order_release);
            ready.notify_one();
            while (!stop.stop_requested()) std::this_thread::yield();
        });
        ready.wait(false, std::memory_order_acquire);
        exercise();
        exercise();
    }
    ::SetLastError(saved);
}

TEST(Func_Arguments_RtlScheduling, RetiredUmsStatusAndOutput)
{
    // The two x64 UMS bodies have a separate ABI on older systems.
    ASSERT_GE(NT::QueryLiveOsBuildInfo().buildNumber, 22000U);
    for (int repetition = 0; repetition < 2; ++repetition)
    {
        EXPECT_EQ(NT::InvokeRtlCreateUmsCompletionList().value(), kUnsupported);
        EXPECT_EQ(NT::InvokeRtlCreateUmsThreadContext().value(), kUnsupported);
        EXPECT_EQ(NT::InvokeRtlDeleteUmsCompletionList().value(), kUnsupported);
        EXPECT_EQ(NT::InvokeRtlDeleteUmsThreadContext().value(), kUnsupported);
        EXPECT_EQ(NT::InvokeRtlDequeueUmsCompletionListItems().value(), kUnsupported);
        EXPECT_EQ(NT::InvokeRtlEnterUmsSchedulingMode().value(), kUnsupported);
        EXPECT_EQ(NT::InvokeRtlExecuteUmsThread().value(), kUnsupported);
        EXPECT_EQ(NT::InvokeRtlGetNextUmsListItem().value(), kUnsupported);
        EXPECT_EQ(NT::InvokeRtlGetUmsCompletionListEvent().value(), kUnsupported);
        EXPECT_EQ(NT::InvokeRtlQueryUmsThreadInformation().value(), kUnsupported);
        EXPECT_EQ(NT::InvokeRtlSetUmsThreadInformation().value(), kUnsupported);
        EXPECT_EQ(NT::InvokeRtlUmsThreadYield().value(), kUnsupported);
    }

    std::array<NT::UmsThreadContext*, 3> outputs{};
    std::uint32_t sentinel = 0x74657374U;
    const auto initial = std::bit_cast<NT::UmsThreadContext*>(&sentinel);
    outputs.fill(initial);
    EXPECT_EQ(NT::InvokeRtlGetCurrentUmsThread(&outputs[1]).value(), kUnsupported);
    EXPECT_EQ(outputs[1], nullptr);
    EXPECT_EQ(outputs[0], initial);
    EXPECT_EQ(outputs[2], initial);
    EXPECT_EQ(NT::InvokeRtlGetCurrentUmsThread(&outputs[1]).value(), kUnsupported);
    EXPECT_EQ(outputs[1], nullptr);
    EXPECT_EQ(sentinel, 0x74657374U);
}

class CurrentThreadLock final
{
public:
    CurrentThreadLock() = default;
    CurrentThreadLock(const CurrentThreadLock&) = delete;
    CurrentThreadLock& operator=(const CurrentThreadLock&) = delete;
    ~CurrentThreadLock() noexcept
    {
        while (held_ > 0U)
        {
            if (Release() != 0)
            {
                ADD_FAILURE() << "Could not release the remaining memory lock";
                break;
            }
        }
    }

    NT::NtStatus Acquire()
    {
        const auto status = NT::InvokeRtlLockCurrentThread().value_or(kBadParameter);
        if (status == 0) ++held_;
        return status;
    }
    NT::NtStatus Release() noexcept
    {
        const auto status = NT::InvokeRtlUnlockCurrentThread().value_or(kBadParameter);
        if (status == 0 && held_ > 0U) --held_;
        return status;
    }
private:
    unsigned held_{};
};

TEST(Func_Arguments_RtlScheduling, NestedMemoryLocksBelongToTheCallingThread)
{
    // Locking a default one-megabyte stack can exceed a process's working set quota.
    // Use a dedicated small stack and leave the process limits unchanged.
    using Sequence = std::array<NT::NtStatus, 6>;
    Sequence actual{};
    actual.fill(kBadParameter);
    const Fix::ScopedWinHandle worker{ ::CreateThread(nullptr, 128U * 1024U,
        [](void* argument) noexcept -> DWORD
        {
            auto& results = *static_cast<Sequence*>(argument);
            CurrentThreadLock lock;
            results[0] = lock.Release();
            results[1] = lock.Acquire();
            results[2] = lock.Acquire();
            results[3] = lock.Release();
            results[4] = lock.Release();
            results[5] = lock.Release();
            return 0U;
        }, &actual, STACK_SIZE_PARAM_IS_A_RESERVATION, nullptr) };
    ASSERT_TRUE(worker.Valid());
    ASSERT_EQ(::WaitForSingleObject(worker.Get(), INFINITE), WAIT_OBJECT_0);
    const Sequence expected{ kNotLocked, 0, 0, 0, 0, kNotLocked };
    EXPECT_EQ(actual, expected);
}

class PrivateNotification final
{
public:
    PrivateNotification() = default;
    PrivateNotification(const PrivateNotification&) = delete;
    PrivateNotification& operator=(const PrivateNotification&) = delete;
    ~PrivateNotification() noexcept
    {
        if (subscription_ != nullptr)
        {
            EXPECT_EQ(NT::InvokeRtlUnsubscribeWnfNotificationWaitForCompletion(subscription_).value_or(kBadParameter), 0);
        }
        if (active_)
        {
            EXPECT_EQ(NT::InvokeNtDeleteWnfStateName(&name_).value_or(kBadParameter), 0);
        }
    }

    void Create(NT::WnfDataScope scope = NT::WnfDataScope::WnfDataScopeSession)
    {
        Fix::ScopedSecurityDescriptor descriptor;
        ASSERT_NE(descriptor.SelfRelativeSd(), nullptr);
        const auto status = NT::InvokeNtCreateWnfStateName(&name_, NT::WnfStateNameLifetime::WnfTemporaryStateName,
            scope, 0U, nullptr, 16U, descriptor.SelfRelativeSd()).value();
        active_ = status == 0;
        ASSERT_EQ(status, 0);
        ASSERT_NE(name_, 0U);
    }
    void Subscribe(NT::WnfNotificationCallback callback, void* context)
    {
        ASSERT_EQ(subscription_, nullptr);
        ASSERT_EQ(NT::InvokeRtlSubscribeWnfStateChangeNotification(
            &subscription_, name_, 0U, callback, context, nullptr, 0U, 0U).value(), 0);
        ASSERT_NE(subscription_, nullptr);
    }
    void Publish(std::uint32_t value)
    {
        ASSERT_EQ(NT::InvokeNtUpdateWnfStateData(&name_, &value, sizeof(value), nullptr, nullptr, 0U, 0U).value(), 0);
    }
    void Close()
    {
        ASSERT_NE(subscription_, nullptr);
        ASSERT_EQ(NT::InvokeRtlUnsubscribeWnfStateChangeNotification(subscription_).value(), 0);
        subscription_ = nullptr;
    }
    void Wait()
    {
        ASSERT_NE(subscription_, nullptr);
        ASSERT_EQ(NT::InvokeRtlUnsubscribeWnfNotificationWaitForCompletion(subscription_).value(), 0);
        subscription_ = nullptr;
    }
    void Complete(NT::WnfCompletionCallback callback, void* context)
    {
        ASSERT_NE(subscription_, nullptr);
        ASSERT_EQ(NT::InvokeRtlUnsubscribeWnfNotificationWithCompletionCallback(
            subscription_, callback, context).value(), 0);
        subscription_ = nullptr;
    }
    [[nodiscard]] NT::WnfStateName Name() const noexcept { return name_; }

private:
    NT::WnfStateName name_{};
    NT::WnfUserSubscription* subscription_{};
    bool active_{};
};

struct Receipt
{
    std::atomic<unsigned> calls{};
    std::atomic<NT::WnfStateName> state{};
    std::atomic<std::uint32_t> stamp{};
    std::atomic<std::uint32_t> data{};
    std::atomic<std::uint32_t> size{};
};

NT::NtStatus CBNT_NTAPI OnChange(NT::WnfStateName name, NT::WnfChangeStamp stamp, const NT::WnfTypeId*,
    void* context, const void* data, std::uint32_t size) noexcept
{
    if (context != nullptr)
    {
        auto& record = *static_cast<Receipt*>(context);
        record.state.store(name);
        record.stamp.store(stamp);
        record.size.store(size);
        if (data != nullptr && size == sizeof(std::uint32_t))
        {
            std::uint32_t payload{};
            std::memcpy(&payload, data, sizeof(payload));
            record.data.store(payload);
        }
        record.calls.fetch_add(1);
    }
    return 0;
}

std::atomic<unsigned> completions{};
void CBNT_NTAPI OnRemoval(void* context) noexcept
{
    if (context == &completions) completions.fetch_add(1);
}

bool WaitForOne(const std::atomic<unsigned>& count)
{
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (!count.load() && std::chrono::steady_clock::now() < deadline)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    return count.load() == 1U;
}

TEST(Func_Arguments_RtlScheduling, NotifyAndSynchronouslyUnsubscribe)
{
    for (const auto value : { 0x12345678U, 0x0BADCAFEU })
    {
        Receipt receipt;
        PrivateNotification topic;
        const auto scope = value == 0x12345678U ? NT::WnfDataScope::WnfDataScopeSession : NT::WnfDataScope::WnfDataScopeUser;
        ASSERT_NO_FATAL_FAILURE(topic.Create(scope));
        ASSERT_NO_FATAL_FAILURE(topic.Subscribe(&OnChange, &receipt));
        ASSERT_NO_FATAL_FAILURE(topic.Publish(value));
        ASSERT_TRUE(WaitForOne(receipt.calls));
        ASSERT_NO_FATAL_FAILURE(topic.Wait());
        EXPECT_EQ(receipt.calls.load(), 1U);
        EXPECT_EQ(receipt.state.load(), topic.Name());
        EXPECT_EQ(receipt.size.load(), sizeof(value));
        EXPECT_EQ(receipt.data.load(), value);
        EXPECT_NE(receipt.stamp.load(), 0U);
    }
}

TEST(Func_Arguments_RtlScheduling, NotificationRemovalModes)
{
    Receipt receipt;
    PrivateNotification topic;
    ASSERT_NO_FATAL_FAILURE(topic.Create());
    ASSERT_NO_FATAL_FAILURE(topic.Subscribe(&OnChange, nullptr));
    ASSERT_NO_FATAL_FAILURE(topic.Close());
    ASSERT_NO_FATAL_FAILURE(topic.Subscribe(&OnChange, &receipt));
    ASSERT_NO_FATAL_FAILURE(topic.Close());
    ASSERT_NO_FATAL_FAILURE(topic.Subscribe(&OnChange, nullptr));
    ASSERT_NO_FATAL_FAILURE(topic.Complete(nullptr, nullptr));
    completions.store(0);
    ASSERT_NO_FATAL_FAILURE(topic.Subscribe(&OnChange, &receipt));
    ASSERT_NO_FATAL_FAILURE(topic.Complete(&OnRemoval, &completions));
    EXPECT_TRUE(WaitForOne(completions));
    EXPECT_EQ(receipt.calls.load(), 0U);
}

TEST(Func_Arguments_RtlScheduling, InvalidNotificationMasksClearTheHandle)
{
    Fix::ScopedSecurityDescriptor descriptor;
    ASSERT_NE(descriptor.SelfRelativeSd(), nullptr);
    NT::WnfStateName rejected{};
    EXPECT_EQ(NT::InvokeNtCreateWnfStateName(&rejected, NT::WnfStateNameLifetime::WnfTemporaryStateName,
        NT::WnfDataScope::WnfDataScopeProcess, 0U, nullptr, 16U, descriptor.SelfRelativeSd()).value(), kBadParameter);
    PrivateNotification topic;
    ASSERT_NO_FATAL_FAILURE(topic.Create());
    for (const auto mask : { 0U, 1U, 0x10U })
    {
        auto* handle = std::bit_cast<NT::WnfUserSubscription*>(&topic);
        EXPECT_EQ(NT::InvokeRtlRegisterForWnfMetaNotification(&handle, topic.Name(), mask, &OnChange, nullptr).value(), kBadParameter);
        EXPECT_EQ(handle, nullptr);
    }
}
} // namespace
