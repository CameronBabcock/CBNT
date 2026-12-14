/// @file Func_Arguments_LocalRpc.cpp
/// @brief ANSI and Unicode RPC groups on a private local endpoint in a fresh child.
#include <gtest/gtest.h>
#include "Layers/RpcRt4Exports.h"
#include "TestFixtures.h"
#include <rpc.h>
#include <rpcndr.h>
#include <bit>
#include <cstdint>
#include <string>
#include <type_traits>

namespace
{
namespace Api = CbNt::Layers::RpcRt4;

static_assert(std::is_same_v<Api::TFnRpcServerInterfaceGroupCreateW, decltype(&::RpcServerInterfaceGroupCreateW)>);
static_assert(std::is_same_v<Api::TFnRpcServerInterfaceGroupCreateA, decltype(&::RpcServerInterfaceGroupCreateA)>);
static_assert(std::is_same_v<Api::TFnRpcServerInterfaceGroupActivate, decltype(&::RpcServerInterfaceGroupActivate)>);
static_assert(std::is_same_v<Api::TFnRpcServerInterfaceGroupDeactivate, decltype(&::RpcServerInterfaceGroupDeactivate)>);
static_assert(std::is_same_v<Api::TFnRpcServerInterfaceGroupClose, decltype(&::RpcServerInterfaceGroupClose)>);
static_assert(std::is_same_v<Api::TFnRpcServerInterfaceGroupInqBindings, decltype(&::RpcServerInterfaceGroupInqBindings)>);
static_assert(std::is_same_v<Api::TFnRpcBindingVectorFree, decltype(&::RpcBindingVectorFree)>);
static_assert(std::is_same_v<Api::TFnRpcServerInqBindings, decltype(&::RpcServerInqBindings)>);
static_assert(std::is_same_v<Api::TFnRpcServerInqBindingsEx, decltype(&::RpcServerInqBindingsEx)>);
namespace Fix = CbNt::Testing;

struct InterfaceGroup
{
    RPC_INTERFACE_GROUP group{};
    bool active{};
    InterfaceGroup() = default;
    InterfaceGroup(const InterfaceGroup&) = delete;
    InterfaceGroup& operator=(const InterfaceGroup&) = delete;
    ~InterfaceGroup() noexcept
    {
        if (active) EXPECT_EQ(Api::InvokeRpcServerInterfaceGroupDeactivate(group, TRUE).value_or(-1), RPC_S_OK);
        if (group != nullptr) EXPECT_EQ(Api::InvokeRpcServerInterfaceGroupClose(group).value_or(-1), RPC_S_OK);
    }
};

template<bool Wide>
void GroupCycle()
{
    RPC_SERVER_INTERFACE spec{};
    spec.Length = sizeof(spec);
    spec.InterfaceId.SyntaxGUID = { 0xa70b36c2U, 0x45bcU, 0x4b13U, { 0xb7, 0x9b, 0x86, 0x0d, 0x51, 0x9b, 0xec, 0x63 } };
    spec.InterfaceId.SyntaxGUID.Data1 ^= ::GetCurrentProcessId();
    spec.InterfaceId.SyntaxVersion = { 1U, 0U };
    spec.TransferSyntax.SyntaxGUID = { 0x8a885d04U, 0x1cebU, 0x11c9U, { 0x9f, 0xe8, 0x08, 0, 0x2b, 0x10, 0x48, 0x60 } };
    spec.TransferSyntax.SyntaxVersion = { 2U, 0U };
    std::conditional_t<Wide, RPC_INTERFACE_TEMPLATEW, RPC_INTERFACE_TEMPLATEA> iface{};
    iface.IfSpec = &spec;
    iface.Flags = RPC_IF_ALLOW_LOCAL_ONLY;
    iface.MaxCalls = 1U;
    iface.MaxRpcSize = 1024U;
    std::conditional_t<Wide, RPC_ENDPOINT_TEMPLATEW, RPC_ENDPOINT_TEMPLATEA> endpoint{};
    auto protocol = [] { if constexpr (Wide) return std::wstring(L"ncalrpc"); else return std::string("ncalrpc"); }();
    auto address = []
    {
        if constexpr (Wide) return L"cbnt_w_" + std::to_wstring(::GetCurrentProcessId());
        else return "cbnt_a_" + std::to_string(::GetCurrentProcessId());
    }();
    endpoint.ProtSeq = std::bit_cast<decltype(endpoint.ProtSeq)>(protocol.data());
    endpoint.Endpoint = std::bit_cast<decltype(endpoint.Endpoint)>(address.data());
    endpoint.Backlog = 1U;
    InterfaceGroup owner;
    const auto create = [&](DWORD idle)
    {
        if constexpr (Wide)
            return Api::InvokeRpcServerInterfaceGroupCreateW(&iface, 1U, &endpoint, 1U, idle, nullptr, nullptr, &owner.group).value();
        else
            return Api::InvokeRpcServerInterfaceGroupCreateA(&iface, 1U, &endpoint, 1U, idle, nullptr, nullptr, &owner.group).value();
    };
    // Without an idle callback the runtime requires an infinite idle period.
    ASSERT_EQ(create(0U), RPC_S_INVALID_ARG);
    ASSERT_EQ(owner.group, nullptr);
    ASSERT_EQ(create(INFINITE), RPC_S_OK);
    ASSERT_NE(owner.group, nullptr);
    ASSERT_EQ(Api::InvokeRpcServerInterfaceGroupActivate(owner.group).value(), RPC_S_OK);
    owner.active = true;
    RPC_BINDING_VECTOR* raw{};
    ASSERT_EQ(Api::InvokeRpcServerInterfaceGroupInqBindings(owner.group, &raw).value(), RPC_S_OK);
    ASSERT_NE(raw, nullptr);
    const auto* vector = raw;
    EXPECT_EQ(vector->Count, 1U);
    if (vector->Count == 1U) EXPECT_NE(vector->BindingH[0], nullptr);
    EXPECT_EQ(Api::InvokeRpcBindingVectorFree(&raw).value(), RPC_S_OK);
    EXPECT_EQ(raw, nullptr);
    ASSERT_EQ(Api::InvokeRpcServerInterfaceGroupDeactivate(owner.group, Wide ? 1U : 0U).value(), RPC_S_OK);
    owner.active = false;
}

int GroupA() { GroupCycle<false>(); return ::testing::Test::HasFailure() ? 1 : 0; }
int GroupW() { GroupCycle<true>(); return ::testing::Test::HasFailure() ? 1 : 0; }
const Fix::ChildSpecRegistrar groupA{ "local-group-A", &GroupA };
const Fix::ChildSpecRegistrar groupW{ "local-group-W", &GroupW };

TEST(Func_Arguments_LocalRpc, GroupActivationAndBindings)
{
    for (const auto* kind : { "local-group-A", "local-group-W" })
    {
        SCOPED_TRACE(kind);
        const auto result = Fix::RunSelfChildProbe(kind, 15000U);
        ASSERT_TRUE(result.launched) << result.launchError;
        EXPECT_FALSE(result.timedOut);
        EXPECT_EQ(result.exitCode, 0U) << result.output;
    }
}
} // namespace
