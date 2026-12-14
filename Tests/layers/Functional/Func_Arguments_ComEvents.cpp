/// @file Func_Arguments_ComEvents.cpp
/// @brief Check the process-events adapters on a worker with no initialized apartment.
#include <gtest/gtest.h>
#include "Layers/ComBaseExports.h"
#include "TestFixtures.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <thread>

namespace
{
namespace CB = CbNt::Layers::ComBase;
namespace Fix = CbNt::Testing;

struct GuardedContext
{
    std::array<std::byte, 16> before{};
    CB::ModernStaWaitContext context{};
    std::array<std::byte, 16> after{};

    void Verify() const
    {
        EXPECT_TRUE(std::ranges::all_of(before, [](auto b) { return b == std::byte{ 0xA1 }; }));
        EXPECT_TRUE(std::ranges::all_of(after, [](auto b) { return b == std::byte{ 0xB2 }; }));
        EXPECT_TRUE(std::ranges::all_of(context.storage, [](auto b) { return b == std::byte{}; }));
    }
};

void CheckEvents()
{
    const Fix::ScopedWinHandle event{ ::CreateEventW(nullptr, TRUE, FALSE, nullptr) };
    const Fix::ScopedWinHandle idle{ ::CreateEventW(nullptr, TRUE, FALSE, nullptr) };
    ASSERT_TRUE(event.Valid());
    ASSERT_TRUE(idle.Valid());
    const HANDLE handle = event.Get();
    const std::array handles{ idle.Get(), handle };
    // These threads intentionally use the ordinary message-wait path, outside a modern STA.
    for (const auto fill : { std::byte{ 0x55 }, std::byte{ 0xAA } })
    {
        GuardedContext frame;
        frame.before.fill(std::byte{ 0xA1 });
        frame.context.storage.fill(fill);
        frame.after.fill(std::byte{ 0xB2 });
        CB::InvokeOrdinal_86(&frame.context).value();
        frame.Verify();
        const auto wait = [&](DWORD count, const HANDLE* handles, DWORD timeout, DWORD wake, DWORD flags)
        {
            return CB::InvokeOrdinal_87(&frame.context, count, handles, timeout, wake, flags).value();
        };
        EXPECT_EQ(wait(0U, nullptr, 0U, 0U, 0U), WAIT_TIMEOUT);
        EXPECT_EQ(wait(1U, &handle, 0U, QS_ALLINPUT, MWMO_INPUTAVAILABLE), WAIT_TIMEOUT);
        EXPECT_NE(::SetEvent(handle), FALSE);
        EXPECT_EQ(wait(1U, &handle, 20U, QS_SENDMESSAGE, MWMO_ALERTABLE), WAIT_OBJECT_0);
        EXPECT_EQ(wait(2U, handles.data(), 0U, 0U, 0U), WAIT_OBJECT_0 + 1U);
        EXPECT_NE(::ResetEvent(handle), FALSE);

        ::SetLastError(ERROR_SUCCESS);
        const auto waitAll = wait(1U, &handle, 0U, 0U, MWMO_WAITALL);
        const auto waitAllError = ::GetLastError();
        EXPECT_EQ(waitAll, WAIT_FAILED);
        EXPECT_EQ(waitAllError, ERROR_INVALID_PARAMETER);
        std::array<HANDLE, 57> tooMany{};
        tooMany.fill(handle);
        ::SetLastError(ERROR_SUCCESS);
        const auto overflow = wait(static_cast<DWORD>(tooMany.size()), tooMany.data(), 0U, 0U, 0U);
        const auto overflowError = ::GetLastError();
        EXPECT_EQ(overflow, WAIT_FAILED);
        EXPECT_EQ(overflowError, ERROR_INVALID_PARAMETER);
        CB::InvokeOrdinal_88(&frame.context).value();
        frame.Verify();
    }
}

TEST(Func_Arguments_ComEvents, WaitForSignalTimeoutOrInvalidCall)
{
    std::jthread thread(CheckEvents);
}
} // namespace
