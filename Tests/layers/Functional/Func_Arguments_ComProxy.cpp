/// @file Func_Arguments_ComProxy.cpp
/// @brief Invoke SDK proxy slots through a private, in-process MIDL proxy and stub.

#include <gtest/gtest.h>
#include <objbase.h>
#include <objidl.h>
#include <wrl/client.h>
#include "LocalSlotProbe_h.h"
#include "Layers/ComBaseExports.h"
#include "Layers/Ole32Exports.h"

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <type_traits>

extern "C" HRESULT STDAPICALLTYPE DllGetClassObject(REFCLSID clsid, REFIID iid, void** object);

namespace
{
using Microsoft::WRL::ComPtr;

class Server final : public ILocalSlotProbe
{
public:
    ULONG STDMETHODCALLTYPE AddRef() noexcept override { return ++references; }
    ULONG STDMETHODCALLTYPE Release() noexcept override { return --references; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** result) noexcept override
    {
        if (!result) return E_POINTER;
        *result = nullptr;
        if (iid != IID_IUnknown && iid != IID_ILocalSlotProbe) return E_NOINTERFACE;
        *result = static_cast<ILocalSlotProbe*>(this);
        AddRef();
        return S_OK;
    }

    std::atomic<ULONG> references{ 1U };
    LONG lastSlot{};
    LONG lastSelector{};
    LONG lastValue{};
    int calls{};

    HRESULT Record(LONG slot, LONG selector, LONG value, LONG* result) noexcept
    {
        ++calls;
        lastSlot = slot;
        lastSelector = selector;
        lastValue = value;
        *result = 0;
        if (selector == 1) *result = slot + value;
        else if (selector == 2) *result = slot - value;
        else return E_INVALIDARG;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE Probe3(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(3, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe4(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(4, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe5(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(5, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe6(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(6, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe7(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(7, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe8(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(8, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe9(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(9, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe10(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(10, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe11(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(11, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe12(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(12, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe13(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(13, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe14(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(14, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe15(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(15, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe16(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(16, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe17(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(17, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe18(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(18, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe19(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(19, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe20(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(20, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe21(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(21, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe22(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(22, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe23(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(23, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe24(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(24, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe25(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(25, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe26(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(26, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe27(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(27, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe28(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(28, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe29(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(29, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe30(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(30, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe31(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(31, selector, value, result);
    }
    HRESULT STDMETHODCALLTYPE Probe32(LONG selector, LONG value, LONG* result) noexcept override
    {
        return Record(32, selector, value, result);
    }
};

// Both buffers live for the entire connection. The channel carries only the
// three fixed-width arguments in LocalSlotProbe.idl and never opens a transport.
class LocalChannel final : public IRpcChannelBuffer
{
public:
    ULONG STDMETHODCALLTYPE AddRef() noexcept override { return ++references; }
    ULONG STDMETHODCALLTYPE Release() noexcept override { return --references; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** result) noexcept override
    {
        if (!result) return E_POINTER;
        *result = nullptr;
        if (iid != IID_IUnknown && iid != IID_IRpcChannelBuffer) return E_NOINTERFACE;
        *result = static_cast<IRpcChannelBuffer*>(this);
        AddRef();
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetDestCtx(DWORD* context, void** destination) noexcept override
    {
        *context = MSHCTX_LOCAL;
        *destination = nullptr;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE IsConnected() noexcept override { return stub ? S_OK : S_FALSE; }

    HRESULT STDMETHODCALLTYPE GetBuffer(RPCOLEMESSAGE* message, REFIID) noexcept override
    {
        if (!message || message->cbBuffer > sizeof(request)) return E_INVALIDARG;
        auto& bytes = dispatching ? reply : request;
        bytes.fill(0U);
        message->Buffer = bytes.data();
        message->dataRepresentation = NDR_LOCAL_DATA_REPRESENTATION;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SendReceive(RPCOLEMESSAGE* message, ULONG* status) noexcept override
    {
        if (status) *status = 0U;
        if (!message || !stub || dispatching || message->Buffer != request.data() ||
            message->cbBuffer > sizeof(request)) return E_UNEXPECTED;
        RPCOLEMESSAGE local{};
        local.dataRepresentation = message->dataRepresentation;
        local.Buffer = request.data();
        local.cbBuffer = message->cbBuffer;
        local.iMethod = message->iMethod & 0x7FFFU;
        if (local.iMethod < 3U || local.iMethod > 32U) return E_INVALIDARG;
        dispatched = local.iMethod;
        ++transfers;
        dispatching = true;
        const auto hr = stub->Invoke(&local, this);
        dispatching = false;
        if (FAILED(hr)) return hr;
        if (local.Buffer != reply.data() || local.cbBuffer > sizeof(reply)) return E_UNEXPECTED;
        message->Buffer = reply.data();
        message->cbBuffer = local.cbBuffer;
        message->dataRepresentation = local.dataRepresentation;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE FreeBuffer(RPCOLEMESSAGE* message) noexcept override
    {
        if (!message || (message->Buffer != request.data() && message->Buffer != reply.data())) return E_INVALIDARG;
        if (message->Buffer == reply.data()) ++returned;
        message->Buffer = nullptr;
        message->cbBuffer = 0U;
        return S_OK;
    }

    IRpcStubBuffer* stub{};
    std::atomic<ULONG> references{ 1U };
    ULONG dispatched{};
    int transfers{};
    int returned{};
private:
    bool dispatching{};
    std::array<std::uint64_t, 32> request{};
    std::array<std::uint64_t, 32> reply{};
};

struct Connection final
{
    const HRESULT initialized{ ::CoInitializeEx(nullptr, COINIT_MULTITHREADED) };
    Server server;
    LocalChannel channel;
    ComPtr<IPSFactoryBuffer> factory;
    ComPtr<IRpcStubBuffer> stub;
    ComPtr<IRpcProxyBuffer> proxy;
    ComPtr<ILocalSlotProbe> client;
    bool connected{};

    void Open()
    {
        ASSERT_TRUE(SUCCEEDED(initialized) || initialized == RPC_E_CHANGED_MODE);
        ASSERT_EQ(::DllGetClassObject(IID_ILocalSlotProbe, IID_PPV_ARGS(factory.GetAddressOf())), S_OK);
        ASSERT_NE(factory.Get(), nullptr);
        ASSERT_EQ(factory->CreateStub(IID_ILocalSlotProbe, &server, stub.GetAddressOf()), S_OK);
        ASSERT_NE(stub.Get(), nullptr);
        channel.stub = stub.Get();
        void* object{};
        ASSERT_EQ(factory->CreateProxy(nullptr, IID_ILocalSlotProbe, proxy.GetAddressOf(), &object), S_OK);
        client.Attach(static_cast<ILocalSlotProbe*>(object));
        ASSERT_NE(client.Get(), nullptr);
        ASSERT_NE(proxy.Get(), nullptr);
        ASSERT_EQ(proxy->Connect(&channel), S_OK);
        connected = true;
    }

    ~Connection()
    {
        if (connected) proxy->Disconnect();
        client.Reset();
        proxy.Reset();
        channel.stub = nullptr;
        if (stub) stub->Disconnect();
        stub.Reset();
        factory.Reset();
        EXPECT_EQ(channel.references.load(), 1U);
        EXPECT_EQ(server.references.load(), 1U);
        if (SUCCEEDED(initialized)) ::CoUninitialize();
    }
};

// Combase loads the delegated interface at four pointer widths from the
// incoming interface pointer on both inspected architectures.
struct ForwardingView final
{
    std::array<std::byte, 4U * sizeof(void*)> reserved{};
    ILocalSlotProbe* delegated{};
};
static_assert(offsetof(ForwardingView, delegated) == 4U * sizeof(void*));

template<bool Forward, class Resolver>
void VerifySlot(Connection& connection, Resolver resolve, LONG slot)
{
    SCOPED_TRACE(slot);
    auto& server = connection.server;
    auto& channel = connection.channel;
    const auto entry = resolve();
    ASSERT_TRUE(entry);
    ASSERT_NE(*entry, nullptr);
    using Receiver = std::conditional_t<Forward, ForwardingView, ILocalSlotProbe>;
    using Method = HRESULT(STDMETHODCALLTYPE*)(Receiver*, LONG, LONG, LONG*);
    const auto invoke = std::bit_cast<Method>(*entry);
    ForwardingView forwarding{};
    forwarding.delegated = &server;
    Receiver* target;
    if constexpr (Forward) target = &forwarding;
    else target = connection.client.Get();
    for (const LONG selector : { 1L, 2L, -1L })
    {
        SCOPED_TRACE(selector);
        const LONG value = (selector == 2L) ? -71L : 137L;
        const auto calls = server.calls;
        const auto sent = channel.transfers;
        const auto returned = channel.returned;
        LONG output = -333L;
        const HRESULT result = invoke(target, selector, value, &output);
        EXPECT_EQ(result, selector < 0 ? E_INVALIDARG : S_OK);
        EXPECT_EQ(output, selector < 0 ? 0L : (selector == 1 ? slot + value : slot - value));
        EXPECT_EQ(server.calls, calls + 1);
        EXPECT_EQ(server.lastSlot, slot);
        EXPECT_EQ(server.lastSelector, selector);
        EXPECT_EQ(server.lastValue, value);
        EXPECT_EQ(channel.transfers, sent + (Forward ? 0 : 1));
        EXPECT_EQ(channel.returned, returned + (Forward ? 0 : 1));
        if constexpr (!Forward)
        {
            EXPECT_EQ(channel.dispatched, static_cast<ULONG>(slot));
        }
    }
}
} // namespace

TEST(Func_Arguments_ComBaseProxy, DelegatedSlots)
{
    Connection connection;
    ASSERT_NO_FATAL_FAILURE(connection.Open());
    namespace Library = CbNt::Layers::ComBase;
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction3, 3L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction4, 4L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction5, 5L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction6, 6L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction7, 7L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction8, 8L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction9, 9L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction10, 10L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction11, 11L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction12, 12L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction13, 13L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction14, 14L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction15, 15L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction16, 16L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction17, 17L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction18, 18L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction19, 19L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction20, 20L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction21, 21L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction22, 22L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction23, 23L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction24, 24L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction25, 25L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction26, 26L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction27, 27L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction28, 28L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction29, 29L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction30, 30L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction31, 31L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction32, 32L));
}

TEST(Func_Arguments_ComBaseProxy, StublessSlots)
{
    Connection connection;
    ASSERT_NO_FATAL_FAILURE(connection.Open());
    namespace Library = CbNt::Layers::ComBase;
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient3, 3L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient4, 4L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient5, 5L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient6, 6L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient7, 7L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient8, 8L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient9, 9L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient10, 10L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient11, 11L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient12, 12L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient13, 13L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient14, 14L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient15, 15L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient16, 16L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient17, 17L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient18, 18L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient19, 19L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient20, 20L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient21, 21L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient22, 22L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient23, 23L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient24, 24L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient25, 25L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient26, 26L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient27, 27L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient28, 28L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient29, 29L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient30, 30L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient31, 31L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient32, 32L));
}

TEST(Func_Arguments_Ole32Proxy, DelegatedSlots)
{
    Connection connection;
    ASSERT_NO_FATAL_FAILURE(connection.Open());
    namespace Library = CbNt::Layers::Ole32;
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction3, 3L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction4, 4L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction5, 5L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction6, 6L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction7, 7L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction8, 8L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction9, 9L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction10, 10L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction11, 11L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction12, 12L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction13, 13L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction14, 14L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction15, 15L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction16, 16L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction17, 17L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction18, 18L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction19, 19L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction20, 20L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction21, 21L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction22, 22L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction23, 23L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction24, 24L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction25, 25L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction26, 26L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction27, 27L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction28, 28L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction29, 29L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction30, 30L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction31, 31L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<true>(connection, &Library::ResolveNdrProxyForwardingFunction32, 32L));
}

TEST(Func_Arguments_Ole32Proxy, StublessSlots)
{
    Connection connection;
    ASSERT_NO_FATAL_FAILURE(connection.Open());
    namespace Library = CbNt::Layers::Ole32;
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient3, 3L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient4, 4L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient5, 5L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient6, 6L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient7, 7L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient8, 8L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient9, 9L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient10, 10L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient11, 11L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient12, 12L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient13, 13L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient14, 14L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient15, 15L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient16, 16L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient17, 17L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient18, 18L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient19, 19L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient20, 20L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient21, 21L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient22, 22L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient23, 23L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient24, 24L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient25, 25L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient26, 26L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient27, 27L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient28, 28L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient29, 29L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient30, 30L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient31, 31L));
    ASSERT_NO_FATAL_FAILURE(VerifySlot<false>(connection, &Library::ResolveObjectStublessClient32, 32L));
}
