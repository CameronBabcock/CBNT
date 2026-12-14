/// @file Func_Arguments_PolicyWait.cpp
/// @brief Observe the two foreground wait routines independently in disposable workers.
#include <gtest/gtest.h>
#include "Layers/KernelBaseExports.h"
#include "TestFixtures.h"
#include <bit>
#include <cstdio>

namespace
{
namespace KB = CbNt::Layers::KernelBase;
namespace Fix = CbNt::Testing;

int UserForeground()
{
    for (int pass = 0; pass < 2; ++pass)
    {
        const auto result = KB::InvokeWaitForUserPolicyForegroundProcessingInternal();
        if (!result) return 1;
        if (*result != ERROR_SUCCESS)
        {
            std::fprintf(stderr, "foreground wait result %ld\n", static_cast<long>(*result));
            return 2;
        }
    }
    return 0;
}

struct LocalState
{
    Fix::ScopedVolatileRegKey root{ L"PolicyWait" };
    HKEY state{};
    bool mapped{};

    LocalState() = default;
    LocalState(const LocalState&) = delete;
    LocalState& operator=(const LocalState&) = delete;
    ~LocalState() noexcept
    {
        if (mapped)
        {
            EXPECT_EQ(::RegOverridePredefKey(HKEY_LOCAL_MACHINE, nullptr), ERROR_SUCCESS);
        }
        if (state != nullptr)
        {
            EXPECT_EQ(::RegCloseKey(state), ERROR_SUCCESS);
        }
    }
    void Create()
    {
        ASSERT_TRUE(root.Valid());
        constexpr wchar_t path[] = LR"(Software\Microsoft\Windows\CurrentVersion\Group Policy\PolicyApplicationState)";
        ASSERT_EQ(::RegCreateKeyExW(root.Get(), path, 0U, nullptr, REG_OPTION_VOLATILE,
            KEY_ALL_ACCESS, nullptr, &state, nullptr), ERROR_SUCCESS);
        // Limit the read performed by the worker to this child's private fixture.
        // All writes use the direct handle beneath the owned volatile HKCU key.
        ASSERT_EQ(::RegOverridePredefKey(HKEY_LOCAL_MACHINE, root.Get()), ERROR_SUCCESS);
        mapped = true;
    }
    LSTATUS Publish(DWORD value) const
    {
        return ::RegSetValueExW(state, L"PolicyState", 0U, REG_DWORD,
            std::bit_cast<const BYTE*>(&value), sizeof(value));
    }
};

DWORD WINAPI WaitMachine(void* ready) noexcept
{
    if (!::SetEvent(ready)) return ERROR_INVALID_HANDLE;
    const auto result = KB::InvokeWaitForMachinePolicyForegroundProcessingInternal();
    return result ? static_cast<DWORD>(*result) : ERROR_PROC_NOT_FOUND;
}

void CheckMachine()
{
    LocalState local;
    ASSERT_NO_FATAL_FAILURE(local.Create());
    ASSERT_EQ(local.Publish(1U), ERROR_SUCCESS);
    ASSERT_EQ(KB::InvokeWaitForMachinePolicyForegroundProcessingInternal().value(), ERROR_SUCCESS);
    ASSERT_EQ(local.Publish(0U), ERROR_SUCCESS);
    const Fix::ScopedWinHandle ready{ ::CreateEventW(nullptr, TRUE, FALSE, nullptr) };
    ASSERT_TRUE(ready.Valid());
    const Fix::ScopedWinHandle worker{ ::CreateThread(nullptr, 0U, &WaitMachine, ready.Get(), 0U, nullptr) };
    ASSERT_TRUE(worker.Valid());
    ASSERT_EQ(::WaitForSingleObject(ready.Get(), 3000U), WAIT_OBJECT_0);
    EXPECT_EQ(::WaitForSingleObject(worker.Get(), 125U), WAIT_TIMEOUT);
    ASSERT_EQ(local.Publish(1U), ERROR_SUCCESS);
    ASSERT_EQ(::WaitForSingleObject(worker.Get(), 3000U), WAIT_OBJECT_0);
    DWORD code{};
    ASSERT_NE(::GetExitCodeThread(worker.Get(), &code), FALSE);
    EXPECT_EQ(code, ERROR_SUCCESS);
    EXPECT_EQ(KB::InvokeWaitForMachinePolicyForegroundProcessingInternal().value(), ERROR_SUCCESS);
}

int MachineForeground()
{
    CheckMachine();
    return ::testing::Test::HasFailure() ? 1 : 0;
}
const Fix::ChildSpecRegistrar machine{ "policy-wait-machine", &MachineForeground };
const Fix::ChildSpecRegistrar user{ "policy-wait-user", &UserForeground };

TEST(Func_Arguments_PolicyWait, ForegroundCompletion)
{
    for (const char* scope : { "policy-wait-user", "policy-wait-machine" })
    {
        SCOPED_TRACE(scope);
        const auto outcome = Fix::RunSelfChildProbe(scope, 15000U);
        ASSERT_TRUE(outcome.launched) << outcome.launchError;
        EXPECT_FALSE(outcome.timedOut) << outcome.output;
        EXPECT_EQ(outcome.exitCode, 0U) << outcome.output;
    }
}
} // namespace
