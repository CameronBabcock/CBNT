/// @file Func_Arguments_TpAlpc.cpp
/// @brief Pool-owned callback instances, empty work tickets and private ALPC port bindings.
#include <gtest/gtest.h>
#include "Native/WindowsNative.h"
#include "SubsystemFixtures.h"
#include "TestFixtures.h"

#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <memory>

namespace
{
namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;

constexpr auto kBadParameter = static_cast<NT::NtStatus>(0xC000000DU);
constexpr auto kTypeMismatch = static_cast<NT::NtStatus>(0xC0000024U);
static_assert(offsetof(NT::TpAlpc, flags) == 0x120);
static_assert(offsetof(NT::TpCallbackInstance, workOnBehalf) == 0xF8);
static_assert(sizeof(NT::TpCallbackEnvironV3) == sizeof(TP_CALLBACK_ENVIRON));

struct ReleaseBinding
{
    void operator()(NT::TpAlpc* item) const noexcept
    {
        if (!NT::InvokeTpReleaseAlpcCompletion(item))
        {
            ADD_FAILURE() << "TpReleaseAlpcCompletion did not resolve";
        }
    }
};
using Binding = std::unique_ptr<NT::TpAlpc, ReleaseBinding>;

void CBNT_NTAPI Basic(NT::TpCallbackInstance*, void* context, NT::TpAlpc*) noexcept
{
    if (context != nullptr) static_cast<std::atomic<unsigned>*>(context)->fetch_add(1);
}
void CBNT_NTAPI Extended(NT::TpCallbackInstance* instance, void* context, NT::TpAlpc* item, void*) noexcept
{
    Basic(instance, context, item);
}

struct Environment
{
    TP_CALLBACK_ENVIRON value{};
    Environment() noexcept { ::InitializeThreadpoolEnvironment(&value); }
    Environment(const Environment&) = delete;
    Environment& operator=(const Environment&) = delete;
    ~Environment() noexcept { ::DestroyThreadpoolEnvironment(&value); }
};

// A missing instance, an empty send slot and a basic binding are rejected by
// TppRaiseInvalidParameter. Only that specific exception belongs to this contract.
enum class Operation { RegisterList, UnregisterList, Wait, Release, ScheduleSend, Send };

__declspec(noinline) void InvokeBoundary(Operation op, NT::TpAlpc* item,
    NT::TpCallbackInstance* worker, HANDLE port)
{
    switch (op)
    {
    case Operation::RegisterList: NT::InvokeTpAlpcRegisterCompletionList(item).value(); break;
    case Operation::UnregisterList: NT::InvokeTpAlpcUnregisterCompletionList(item).value(); break;
    case Operation::Wait: NT::InvokeTpWaitForAlpcCompletion(item).value(); break;
    case Operation::Release: NT::InvokeTpReleaseAlpcCompletion(item).value(); break;
    case Operation::ScheduleSend:
    {
        NT::PortMessage header{};
        header.totalLength = sizeof(header);
        EXPECT_EQ(NT::InvokeTpCallbackSendAlpcMessageOnCompletion(worker, port, 0U, &header).value(), kBadParameter);
        break;
    }
    case Operation::Send:
        EXPECT_EQ(NT::InvokeTpCallbackSendPendingAlpcMessage(worker).value(), kBadParameter);
        break;
    }
}

struct Rejection
{
    DWORD code{};
    DWORD lastError{};
};

Rejection Rejected(Operation op, NT::TpAlpc* item = nullptr,
    NT::TpCallbackInstance* worker = nullptr, HANDLE port = nullptr)
{
    ::SetLastError(ERROR_SUCCESS);
    __try
    {
        InvokeBoundary(op, item, worker, port);
        return {};
    }
    __except (GetExceptionCode() == static_cast<DWORD>(kBadParameter) ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        return { GetExceptionCode(), ::GetLastError() };
    }
}

void Verify(Rejection actual)
{
    EXPECT_EQ(actual.code, static_cast<DWORD>(kBadParameter));
    EXPECT_EQ(actual.lastError, ERROR_INVALID_PARAMETER);
}

TEST(Func_Arguments_TpAlpc, BasicAndExtendedBindings)
{
    for (const bool extended : { false, true })
    {
        for (const bool useContext : { false, true })
        {
            SCOPED_TRACE(::testing::Message() << "extended=" << extended << " environment=" << useContext);
            Environment environment;
            std::atomic<unsigned> callbacks{};
            auto* const context = useContext ? &callbacks : nullptr;
            auto* const settings = useContext ? std::bit_cast<NT::TpCallbackEnvironV3*>(&environment.value) : nullptr;
            HANDLE raw{};
            const auto created = NT::InvokeNtAlpcCreatePort(&raw, nullptr, nullptr).value();
            const Fix::ScopedWinHandle port{ raw };
            ASSERT_EQ(created, 0);
            ASSERT_TRUE(port.Valid());
            NT::TpAlpc* output{};
            const auto status = extended ?
                NT::InvokeTpAllocAlpcCompletionEx(&output, port.Get(), &Extended, context, settings).value() :
                NT::InvokeTpAllocAlpcCompletion(&output, port.Get(), &Basic, context, settings).value();
            Binding binding{ output };
            ASSERT_EQ(status, 0);
            ASSERT_NE(output, nullptr);
            EXPECT_EQ(binding->alpcPort, port.Get());
            EXPECT_EQ(binding->deferredSendCount, 0);
            EXPECT_EQ(binding->flags & 3U, extended ? 1U : 0U);
            if (extended)
            {
                for (int cycle = 0; cycle < 2; ++cycle)
                {
                    NT::InvokeTpAlpcRegisterCompletionList(output).value();
                    EXPECT_EQ(binding->flags & 3U, 3U);
                    EXPECT_GT(binding->lastConcurrencyCount, 0);
                    NT::InvokeTpAlpcUnregisterCompletionList(output).value();
                    EXPECT_EQ(binding->flags & 3U, 1U);
                }
                NT::InvokeTpAlpcUnregisterCompletionList(output).value();
                EXPECT_EQ(binding->flags & 3U, 1U);
            }
            else
            {
                Verify(Rejected(Operation::RegisterList, output));
                Verify(Rejected(Operation::UnregisterList, output));
                EXPECT_EQ(binding->flags & 3U, 0U);
            }
            NT::InvokeTpWaitForAlpcCompletion(output).value();
            EXPECT_EQ(binding->deferredSendCount, 0);
            binding.reset();
            DWORD handleFlags{};
            EXPECT_NE(::GetHandleInformation(port.Get(), &handleFlags), FALSE);
            EXPECT_EQ(callbacks.load(), 0U);
        }
    }
}

TEST(Func_Arguments_TpAlpc, BindingFailureClearsOutput)
{
    const Fix::ScopedWinHandle event{ ::CreateEventW(nullptr, TRUE, FALSE, nullptr) };
    ASSERT_TRUE(event.Valid());
    NT::TpAlpc sentinel{};
    for (const bool extended : { false, true })
    {
        auto* output = &sentinel;
        const auto status = extended ?
            NT::InvokeTpAllocAlpcCompletionEx(&output, event.Get(), &Extended, nullptr, nullptr).value() :
            NT::InvokeTpAllocAlpcCompletion(&output, event.Get(), &Basic, nullptr, nullptr).value();
        Binding binding{ output == &sentinel ? nullptr : output };
        EXPECT_EQ(status, kTypeMismatch);
        EXPECT_EQ(output, nullptr);
        EXPECT_EQ(::WaitForSingleObject(event.Get(), 0U), WAIT_TIMEOUT);
    }
    Verify(Rejected(Operation::Wait));
    Verify(Rejected(Operation::Release));
}

struct WorkerResult
{
    HANDLE port{};
    Rejection schedule{};
    Rejection send{};
    bool completed{};
};

void CALLBACK Worker(PTP_CALLBACK_INSTANCE callback, void* context, PTP_WORK) noexcept
{
    auto& result = *static_cast<WorkerResult*>(context);
    auto* instance = std::bit_cast<NT::TpCallbackInstance*>(callback);
    ASSERT_NE(instance, nullptr);
    ASSERT_EQ(instance->alpcWorkItem, nullptr);
    const std::uint64_t empty{};
    EXPECT_EQ(NT::InvokeTpWorkOnBehalfClearTicket(instance).value(), 0);
    EXPECT_EQ(instance->workOnBehalf, empty);
    EXPECT_EQ(NT::InvokeTpWorkOnBehalfSetTicket(instance, &empty).value(), 0);
    EXPECT_EQ(instance->workOnBehalf, empty);
    EXPECT_EQ(NT::InvokeTpWorkOnBehalfSetTicket(instance, nullptr).value(), kBadParameter);
    EXPECT_EQ(instance->workOnBehalf, empty);
    EXPECT_EQ(NT::InvokeTpWorkOnBehalfClearTicket(instance).value(), 0);
    EXPECT_EQ(instance->workOnBehalf, empty);
    result.schedule = Rejected(Operation::ScheduleSend, nullptr, instance, result.port);
    result.send = Rejected(Operation::Send, nullptr, instance);
    result.completed = true;
}

TEST(Func_Arguments_TpAlpc, WorkCallbackHasNoAlpcSendSlot)
{
    Verify(Rejected(Operation::ScheduleSend));
    Verify(Rejected(Operation::Send));
    HANDLE raw{};
    const auto status = NT::InvokeNtAlpcCreatePort(&raw, nullptr, nullptr).value();
    const Fix::ScopedWinHandle port{ raw };
    ASSERT_EQ(status, 0);
    ASSERT_TRUE(port.Valid());
    for (int pass = 0; pass < 2; ++pass)
    {
        WorkerResult result{ port.Get() };
        std::unique_ptr<TP_WORK, decltype(&::CloseThreadpoolWork)> work{
            ::CreateThreadpoolWork(&Worker, &result, nullptr), &::CloseThreadpoolWork };
        ASSERT_NE(work.get(), nullptr);
        ::SubmitThreadpoolWork(work.get());
        ::WaitForThreadpoolWorkCallbacks(work.get(), FALSE);
        ASSERT_TRUE(result.completed);
        Verify(result.schedule);
        Verify(result.send);
    }
}
} // namespace
