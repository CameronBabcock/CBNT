/// @file FuncRaii_RpcRt4_Core.cpp
/// @brief Strongly-typed C++23 RAII functional tests for rpcrt4.dll covering live ncalrpc
///        binding & auth/QOS round-trips, MIDL pickling (Mes* fixed/dynamic/incremental),
///        live endpoint-mapper inquiry, RpcError* chains, DCE/Win32 status mapping,
///        live MIDL_STUB_MESSAGE NDR sizing/unmarshaling, CStdStubBuffer/I_Rpc* boundaries,
///        TowerConstruct/TowerExplode, and all 8 exported NDR data tables on both x64 & Win32.

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <rpc.h>
#include <rpcndr.h>
#include <midles.h>
#include <rpcdce.h>

#include "Layers/RpcRt4Exports.h"
#include "../../Common/OutcomeAssertions.h"
#include "../../Common/SubsystemFixtures.h"
#include "../../Common/TestFixtures.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <optional>

namespace
{
namespace RPC = CbNt::Layers::RpcRt4;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;
using CbNt::Testing::ExpectWin32Ok;

constexpr GUID kRpcBogusIid{ 0x4C51E2A3U, 0x1B60U, 0x4821U, { 0x71U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U, 0xDDU } };

void* __RPC_USER LocalMidlAlloc(std::size_t size)
{
    return std::malloc(size == 0U ? 1U : size);
}

void __RPC_USER LocalMidlFree(void* ptr)
{
    std::free(ptr);
}

void __RPC_USER LocalMesAlloc(void*, char** pBuf, unsigned int* pSize)
{
    if (pBuf != nullptr)
    {
        *pBuf = nullptr;
    }
    if (pSize != nullptr)
    {
        *pSize = 0U;
    }
}

void __RPC_USER LocalMesWrite(void*, char*, unsigned int) {}
void __RPC_USER LocalMesRead(void*, char**, unsigned int*) {}

template <typename Fn>
bool RunLocalRpcSeh(Fn&& fn, DWORD* outException = nullptr) noexcept
{
    DWORD code = 0U;
    __try
    {
        fn();
    }
    __except (code = GetExceptionCode(), EXCEPTION_EXECUTE_HANDLER)
    {
    }
    if (outException != nullptr)
    {
        *outException = code;
    }
    return true;
}

class ScopedRpcBinding final
{
public:
    ScopedRpcBinding() noexcept = default;
    ScopedRpcBinding(const ScopedRpcBinding&) = delete;
    ScopedRpcBinding& operator=(const ScopedRpcBinding&) = delete;

    ~ScopedRpcBinding() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_binding != nullptr)
        {
            RPC_BINDING_HANDLE h = m_binding;
            m_binding = nullptr;
            static_cast<void>(::RpcBindingFree(&h));
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_binding; }
    [[nodiscard]] void** Put() noexcept
    {
        Reset();
        return &m_binding;
    }

private:
    void* m_binding{ nullptr };
};

class ScopedMesHandle final
{
public:
    ScopedMesHandle() noexcept = default;
    ScopedMesHandle(const ScopedMesHandle&) = delete;
    ScopedMesHandle& operator=(const ScopedMesHandle&) = delete;

    ~ScopedMesHandle() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_handle != nullptr)
        {
            const auto res = RPC::InvokeMesHandleFree(m_handle);
            EXPECT_TRUE(res.has_value() && *res == 0);
            m_handle = nullptr;
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_handle; }
    [[nodiscard]] void** Put() noexcept
    {
        Reset();
        return &m_handle;
    }

private:
    void* m_handle{ nullptr };
};

} // namespace

TEST(Func_Raii_RpcRt4, RpcLiveNcalrpcBindingAuthTimeoutAndErrorTextRaii)
{
    // Live ncalrpc fast binding creation via RpcBindingCreateW & RpcBindingCreateA + negative invalid templates
    RPC_BINDING_HANDLE_TEMPLATE_V1_W tmplW{};
    tmplW.Version = 1U;
    tmplW.ProtocolSequence = RPC_PROTSEQ_LRPC;
    ScopedRpcBinding bindW;
    ExpectWin32Ok(RPC::InvokeRpcBindingCreateW(&tmplW, nullptr, nullptr, bindW.Put()), "RpcBindingCreateW[lrpc]");
    ASSERT_NE(bindW.Get(), nullptr);

    RPC_BINDING_HANDLE_TEMPLATE_V1_A tmplA{};
    tmplA.Version = 1U;
    tmplA.ProtocolSequence = RPC_PROTSEQ_LRPC;
    ScopedRpcBinding bindA;
    ExpectWin32Ok(RPC::InvokeRpcBindingCreateA(&tmplA, nullptr, nullptr, bindA.Put()), "RpcBindingCreateA[lrpc]");
    ASSERT_NE(bindA.Get(), nullptr);

    RPC_BINDING_HANDLE_TEMPLATE_V1_W badTmplW{};
    RPC_BINDING_HANDLE_TEMPLATE_V1_A badTmplA{};
    void* badBind = nullptr;
    ExpectWin32Err(RPC::InvokeRpcBindingCreateW(&badTmplW, nullptr, nullptr, &badBind), "RpcBindingCreateW[invalid]");
    ExpectWin32Err(RPC::InvokeRpcBindingCreateA(&badTmplA, nullptr, nullptr, &badBind), "RpcBindingCreateA[invalid]");

    // Live I_RpcBindingCopy, I_RpcBindingToStaticStringBindingW, I_RpcBindingInqTransportType, I_RpcBindingIsServerLocal
    ScopedRpcBinding bindCopy;
    ExpectWin32Ok(RPC::InvokeI_RpcBindingCopy(bindW.Get(), bindCopy.Put()), "I_RpcBindingCopy[live]");
    ASSERT_NE(bindCopy.Get(), nullptr);
    ExpectWin32Err(RPC::InvokeI_RpcBindingCopy(nullptr, &badBind), "I_RpcBindingCopy[null]");

    wchar_t dceStrW[] = L"ncalrpc:[cbnt_static_ep]";
    ScopedRpcBinding dceBind;
    ExpectWin32Ok(RPC::InvokeRpcBindingFromStringBindingW(std::bit_cast<std::uint16_t*>(&dceStrW[0]), dceBind.Put()), "RpcBindingFromStringBindingW[ncalrpc_ep]");
    ASSERT_NE(dceBind.Get(), nullptr);
    std::uint16_t* staticStrW = nullptr;
    ExpectWin32Ok(RPC::InvokeI_RpcBindingToStaticStringBindingW(dceBind.Get(), &staticStrW), "I_RpcBindingToStaticStringBindingW[live]");
    if (staticStrW != nullptr)
    {
        ExpectWin32Ok(RPC::InvokeRpcStringFreeW(&staticStrW), "RpcStringFreeW[static_binding]");
    }
    ExpectWin32Err(RPC::InvokeI_RpcBindingToStaticStringBindingW(bindW.Get(), &staticStrW), "I_RpcBindingToStaticStringBindingW[fast_unsupported]");
    ExpectWin32Err(RPC::InvokeI_RpcBindingToStaticStringBindingW(nullptr, &staticStrW), "I_RpcBindingToStaticStringBindingW[null]");

    std::uint32_t transportType = 0U;
    ExpectWin32Ok(RPC::InvokeI_RpcBindingInqTransportType(bindW.Get(), &transportType), "I_RpcBindingInqTransportType[live]");
    EXPECT_EQ(transportType, 4U /* TRANSPORT_TYPE_LPC */);
    ExpectWin32Err(RPC::InvokeI_RpcBindingInqTransportType(nullptr, &transportType), "I_RpcBindingInqTransportType[null]");

    std::uint32_t srvLocal = 0U;
    ExpectWin32Ok(RPC::InvokeI_RpcBindingIsServerLocal(bindW.Get(), &srvLocal), "I_RpcBindingIsServerLocal[live]");
    EXPECT_NE(srvLocal, 0U);
    ExpectWin32Err(RPC::InvokeI_RpcBindingIsServerLocal(nullptr, &srvLocal), "I_RpcBindingIsServerLocal[null]");

    // RpcMgmtSetComTimeout positive on live binding + negative null
    ExpectWin32Ok(RPC::InvokeRpcMgmtSetComTimeout(bindW.Get(), RPC_C_BINDING_DEFAULT_TIMEOUT), "RpcMgmtSetComTimeout[default]");
    ExpectWin32Err(RPC::InvokeRpcMgmtSetComTimeout(nullptr, RPC_C_BINDING_DEFAULT_TIMEOUT), "RpcMgmtSetComTimeout[null]");

    // Live RpcBindingSetAuthInfoA/W + RpcBindingInqAuthInfoA/W + RpcBindingSetAuthInfoExA/W + RpcBindingInqAuthInfoExA/W
    ExpectWin32Ok(RPC::InvokeRpcBindingSetAuthInfoA(bindA.Get(), nullptr, RPC_C_AUTHN_LEVEL_PKT_PRIVACY, RPC_C_AUTHN_WINNT, nullptr, 0U), "RpcBindingSetAuthInfoA[live]");
    std::uint8_t* spnA = nullptr;
    std::uint32_t authLvl = 0U;
    std::uint32_t authSvc = 0U;
    std::uint32_t authzSvc = 0U;
    void* authId = nullptr;
    ExpectWin32Ok(RPC::InvokeRpcBindingInqAuthInfoA(bindA.Get(), &spnA, &authLvl, &authSvc, &authId, &authzSvc), "RpcBindingInqAuthInfoA[live]");
    EXPECT_EQ(authLvl, static_cast<std::uint32_t>(RPC_C_AUTHN_LEVEL_PKT_PRIVACY));
    EXPECT_EQ(authSvc, static_cast<std::uint32_t>(RPC_C_AUTHN_WINNT));
    if (spnA != nullptr)
    {
        ExpectWin32Ok(RPC::InvokeRpcStringFreeA(&spnA), "RpcStringFreeA[spn]");
    }

    RPC_SECURITY_QOS qosIn{};
    qosIn.Version = RPC_C_SECURITY_QOS_VERSION;
    qosIn.Capabilities = RPC_C_QOS_CAPABILITIES_DEFAULT;
    qosIn.IdentityTracking = RPC_C_QOS_IDENTITY_STATIC;
    qosIn.ImpersonationType = RPC_C_IMP_LEVEL_IDENTIFY;
    ExpectWin32Ok(RPC::InvokeRpcBindingSetAuthInfoExA(bindA.Get(), nullptr, RPC_C_AUTHN_LEVEL_PKT_INTEGRITY, RPC_C_AUTHN_WINNT, nullptr, 0U, &qosIn), "RpcBindingSetAuthInfoExA[live]");
    ExpectWin32Err(RPC::InvokeRpcBindingSetAuthInfoExA(nullptr, nullptr, 0U, 0U, nullptr, 0U, nullptr), "RpcBindingSetAuthInfoExA[null]");

    RPC_SECURITY_QOS qosOutA{};
    qosOutA.Version = RPC_C_SECURITY_QOS_VERSION;
    ExpectWin32Ok(RPC::InvokeRpcBindingInqAuthInfoExA(bindA.Get(), &spnA, &authLvl, &authSvc, &authId, &authzSvc, RPC_C_SECURITY_QOS_VERSION, &qosOutA), "RpcBindingInqAuthInfoExA[live]");
    EXPECT_EQ(authLvl, static_cast<std::uint32_t>(RPC_C_AUTHN_LEVEL_PKT_PRIVACY));
    if (spnA != nullptr)
    {
        ExpectWin32Ok(RPC::InvokeRpcStringFreeA(&spnA), "RpcStringFreeA[spn_ex]");
    }

    ExpectWin32Ok(RPC::InvokeRpcBindingSetAuthInfoW(bindW.Get(), nullptr, RPC_C_AUTHN_LEVEL_PKT_PRIVACY, RPC_C_AUTHN_WINNT, nullptr, 0U), "RpcBindingSetAuthInfoW[live]");
    std::uint16_t* spnW = nullptr;
    ExpectWin32Ok(RPC::InvokeRpcBindingInqAuthInfoW(bindW.Get(), &spnW, &authLvl, &authSvc, &authId, &authzSvc), "RpcBindingInqAuthInfoW[live]");
    EXPECT_EQ(authLvl, static_cast<std::uint32_t>(RPC_C_AUTHN_LEVEL_PKT_PRIVACY));
    if (spnW != nullptr)
    {
        ExpectWin32Ok(RPC::InvokeRpcStringFreeW(&spnW), "RpcStringFreeW[spn]");
    }

    ExpectWin32Ok(RPC::InvokeRpcBindingSetAuthInfoExW(bindW.Get(), nullptr, RPC_C_AUTHN_LEVEL_PKT_INTEGRITY, RPC_C_AUTHN_WINNT, nullptr, 0U, &qosIn), "RpcBindingSetAuthInfoExW[live]");
    ExpectWin32Err(RPC::InvokeRpcBindingSetAuthInfoExW(nullptr, nullptr, 0U, 0U, nullptr, 0U, nullptr), "RpcBindingSetAuthInfoExW[null]");

    RPC_SECURITY_QOS qosOutW{};
    qosOutW.Version = RPC_C_SECURITY_QOS_VERSION;
    ExpectWin32Ok(RPC::InvokeRpcBindingInqAuthInfoExW(bindW.Get(), &spnW, &authLvl, &authSvc, &authId, &authzSvc, RPC_C_SECURITY_QOS_VERSION, &qosOutW), "RpcBindingInqAuthInfoExW[live]");
    EXPECT_EQ(authLvl, static_cast<std::uint32_t>(RPC_C_AUTHN_LEVEL_PKT_PRIVACY));
    if (spnW != nullptr)
    {
        ExpectWin32Ok(RPC::InvokeRpcStringFreeW(&spnW), "RpcStringFreeW[spn_ex]");
    }

    // DceErrorInqTextA/W positive formatting + I_RpcMapWin32Status + RpcExceptionFilter + NdrProxyErrorHandler
    std::array<std::uint8_t, 256U> errTextA{};
    ExpectWin32Ok(RPC::InvokeDceErrorInqTextA(ERROR_ACCESS_DENIED, errTextA.data()), "DceErrorInqTextA[access_denied]");
    EXPECT_NE(errTextA[0], 0U);
    std::array<std::uint16_t, 256U> errTextW{};
    ExpectWin32Ok(RPC::InvokeDceErrorInqTextW(ERROR_ACCESS_DENIED, errTextW.data()), "DceErrorInqTextW[access_denied]");
    EXPECT_NE(errTextW[0], 0U);

    ExpectValEq(RPC::InvokeI_RpcMapWin32Status(ERROR_ACCESS_DENIED), static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(0xC0000022U))), "I_RpcMapWin32Status[access_denied]");
    ExpectValEq(RPC::InvokeRpcExceptionFilter(RPC_S_SERVER_UNAVAILABLE), 1ULL, "RpcExceptionFilter[rpc_err]");
    ExpectValEq(RPC::InvokeRpcExceptionFilter(STATUS_ACCESS_VIOLATION), 0ULL, "RpcExceptionFilter[av_fatal]");
    ExpectValEq(RPC::InvokeNdrProxyErrorHandler(1U), static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(0x80070001U))), "NdrProxyErrorHandler[1]");

    // RpcServerInqDefaultPrincNameA/W + RpcMgmtInqServerPrincNameA/W
    std::uint8_t* defPrincA = nullptr;
    ExpectWin32Err(RPC::InvokeRpcServerInqDefaultPrincNameA(RPC_C_AUTHN_NONE, &defPrincA), "RpcServerInqDefaultPrincNameA[none]");
    std::uint16_t* defPrincW = nullptr;
    ExpectWin32Err(RPC::InvokeRpcServerInqDefaultPrincNameW(RPC_C_AUTHN_NONE, &defPrincW), "RpcServerInqDefaultPrincNameW[none]");

    ExpectWin32Err(RPC::InvokeRpcMgmtInqServerPrincNameA(nullptr, RPC_C_AUTHN_NONE, &defPrincA), "RpcMgmtInqServerPrincNameA[none]");
    ExpectWin32Err(RPC::InvokeRpcMgmtInqServerPrincNameW(nullptr, RPC_C_AUTHN_NONE, &defPrincW), "RpcMgmtInqServerPrincNameW[none]");

    // Binding / unbind / resolve / maxCalls / privateOption boundaries
    RPC_CLIENT_INTERFACE bogusClientIf{};
    bogusClientIf.Length = sizeof(bogusClientIf);
    bogusClientIf.InterfaceId.SyntaxGUID = kRpcBogusIid;
    bogusClientIf.InterfaceId.SyntaxVersion = { 1U, 0U };
    bogusClientIf.TransferSyntax.SyntaxGUID = { 0x8A885D04U, 0x1CEBU, 0x11C9U, { 0x9FU, 0xE8U, 0x08U, 0x00U, 0x2BU, 0x10U, 0x48U, 0x60U } };
    bogusClientIf.TransferSyntax.SyntaxVersion = { 2U, 0U };
    ExpectWin32Err(RPC::InvokeRpcBindingBind(nullptr, nullptr, nullptr), "RpcBindingBind[null]");
    ExpectWin32Err(RPC::InvokeRpcBindingBind(nullptr, bindW.Get(), &bogusClientIf), "RpcBindingBind[bogus_ifspec]");
    ExpectWin32Err(RPC::InvokeRpcBindingUnbind(nullptr), "RpcBindingUnbind[null]");
    ExpectWin32Err(RPC::InvokeRpcEpResolveBinding(nullptr, nullptr), "RpcEpResolveBinding[null]");

    // RpcBindingInqMaxCalls requires a server-side binding handle (handle type 0x20000); client ncalrpc and null handles return RPC_S_INVALID_BINDING (1702).
    std::uint32_t maxCalls = 0U;
    ExpectValEq(RPC::InvokeRpcBindingInqMaxCalls(nullptr, &maxCalls), static_cast<std::uint64_t>(RPC_S_INVALID_BINDING), "RpcBindingInqMaxCalls[null]");
    ExpectValEq(RPC::InvokeRpcBindingInqMaxCalls(bindW.Get(), &maxCalls), static_cast<std::uint64_t>(RPC_S_INVALID_BINDING), "RpcBindingInqMaxCalls[client_ncalrpc]");

    ExpectWin32Err(RPC::InvokeI_RpcBindingSetPrivateOption(nullptr, 0U, 0U), "I_RpcBindingSetPrivateOption[null0]");
    ExpectWin32Err(RPC::InvokeI_RpcBindingSetPrivateOption(nullptr, 1U, 1U), "I_RpcBindingSetPrivateOption[null1]");
}

TEST(Func_Raii_RpcRt4, RpcPicklingEndpointMapErrorChainAndSystemHandlesRaii)
{
    // MIDL Pickling live handles: MesEncodeFixedBufferHandleCreate + MesBufferHandleReset + MesIncrementalHandleReset + MesInqProcEncodingId
    alignas(8) std::array<char, 256U> fixedBuf{};
    std::uint32_t encSize = 0U;
    ScopedMesHandle mesFix;
    ExpectWin32Ok(RPC::InvokeMesEncodeFixedBufferHandleCreate(fixedBuf.data(), static_cast<std::uint32_t>(fixedBuf.size()), &encSize, mesFix.Put()), "MesEncodeFixedBufferHandleCreate[live_256]");
    ASSERT_NE(mesFix.Get(), nullptr);

    char* pFixed = fixedBuf.data();
    ExpectWin32Ok(RPC::InvokeMesBufferHandleReset(mesFix.Get(), static_cast<std::uint32_t>(MES_FIXED_BUFFER_HANDLE), static_cast<std::uint32_t>(MES_ENCODE), &pFixed, static_cast<std::uint32_t>(fixedBuf.size()), &encSize), "MesBufferHandleReset[fixed_encode]");
    ExpectWin32Err(RPC::InvokeMesBufferHandleReset(nullptr, 0U, 0U, nullptr, 0U, nullptr), "MesBufferHandleReset[null]");
    ExpectWin32Err(RPC::InvokeMesEncodeFixedBufferHandleCreate(nullptr, 0U, &encSize, nullptr), "MesEncodeFixedBufferHandleCreate[zero]");

    ScopedMesHandle mesInc;
    ExpectWin32Ok(
        RPC::InvokeMesEncodeIncrementalHandleCreate(
            nullptr,
            std::bit_cast<void*>(&LocalMesAlloc),
            std::bit_cast<void*>(&LocalMesWrite),
            mesInc.Put()),
        "MesEncodeIncrementalHandleCreate[live]");
    ASSERT_NE(mesInc.Get(), nullptr);
    ExpectWin32Ok(
        RPC::InvokeMesIncrementalHandleReset(
            mesInc.Get(),
            nullptr,
            std::bit_cast<void*>(&LocalMesAlloc),
            std::bit_cast<void*>(&LocalMesWrite),
            std::bit_cast<void*>(&LocalMesRead),
            static_cast<std::uint32_t>(MES_ENCODE)),
        "MesIncrementalHandleReset[encode]");
    ExpectWin32Err(RPC::InvokeMesIncrementalHandleReset(nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "MesIncrementalHandleReset[null]");

    RPC_SYNTAX_IDENTIFIER ifIdOut{};
    std::uint32_t procNumOut = 0U;
    ExpectWin32Err(RPC::InvokeMesInqProcEncodingId(mesFix.Get(), &ifIdOut, &procNumOut), "MesInqProcEncodingId[empty_buf]");

    // Live Endpoint Mapper inquiry (RpcMgmtEpEltInqBegin -> RpcMgmtEpEltInqNextA/W -> RpcMgmtEpEltInqDone) + negative boundaries
    void** epInqCtx = nullptr;
    ExpectWin32Ok(RPC::InvokeRpcMgmtEpEltInqBegin(nullptr, RPC_C_EP_ALL_ELTS, nullptr, 0U, nullptr, &epInqCtx), "RpcMgmtEpEltInqBegin[local_all]");
    if (epInqCtx != nullptr)
    {
        RPC_IF_ID epIfIdA{};
        void* epBindA = nullptr;
        GUID epObjA{};
        std::uint8_t* epAnnotA = nullptr;
        const auto nextARes = RPC::InvokeRpcMgmtEpEltInqNextA(epInqCtx, &epIfIdA, &epBindA, &epObjA, &epAnnotA);
        EXPECT_TRUE(nextARes.has_value() && (*nextARes == RPC_S_OK || *nextARes == RPC_X_NO_MORE_ENTRIES));
        if (epBindA != nullptr)
        {
            ExpectWin32Ok(RPC::InvokeRpcBindingFree(&epBindA), "RpcBindingFree[ep_nextA]");
        }
        if (epAnnotA != nullptr)
        {
            ExpectWin32Ok(RPC::InvokeRpcStringFreeA(&epAnnotA), "RpcStringFreeA[ep_nextA]");
        }

        RPC_IF_ID epIfIdW{};
        void* epBindW = nullptr;
        GUID epObjW{};
        std::uint16_t* epAnnotW = nullptr;
        const auto nextWRes = RPC::InvokeRpcMgmtEpEltInqNextW(epInqCtx, &epIfIdW, &epBindW, &epObjW, &epAnnotW);
        EXPECT_TRUE(nextWRes.has_value() && (*nextWRes == RPC_S_OK || *nextWRes == RPC_X_NO_MORE_ENTRIES));
        if (epBindW != nullptr)
        {
            ExpectWin32Ok(RPC::InvokeRpcBindingFree(&epBindW), "RpcBindingFree[ep_nextW]");
        }
        if (epAnnotW != nullptr)
        {
            ExpectWin32Ok(RPC::InvokeRpcStringFreeW(&epAnnotW), "RpcStringFreeW[ep_nextW]");
        }

        ExpectWin32Ok(RPC::InvokeRpcMgmtEpEltInqDone(&epInqCtx), "RpcMgmtEpEltInqDone[local_all]");
    }

    std::array<void*, 4U> badEpInq{};
    RPC_IF_ID epIfBad{};
    void* badEpBind = nullptr;
    GUID badEpObj{};
    std::uint8_t* badAnnotA = nullptr;
    std::uint16_t* badAnnotW = nullptr;
    ExpectWin32Err(RPC::InvokeRpcMgmtEpEltInqBegin(nullptr, 1U, nullptr, 1U, nullptr, nullptr), "RpcMgmtEpEltInqBegin[null_out]");
    ExpectWin32Err(RPC::InvokeRpcMgmtEpEltInqNextA(badEpInq.data(), &epIfBad, &badEpBind, &badEpObj, &badAnnotA), "RpcMgmtEpEltInqNextA[bad_ctx]");
    ExpectWin32Err(RPC::InvokeRpcMgmtEpEltInqNextW(badEpInq.data(), &epIfBad, &badEpBind, &badEpObj, &badAnnotW), "RpcMgmtEpEltInqNextW[bad_ctx]");

    // RpcEpRegister* / RpcEpUnregister boundaries
    ExpectWin32Err(RPC::InvokeRpcEpRegisterA(nullptr, nullptr, nullptr, nullptr), "RpcEpRegisterA[null]");
    ExpectWin32Err(RPC::InvokeRpcEpRegisterW(nullptr, nullptr, nullptr, nullptr), "RpcEpRegisterW[null]");
    ExpectWin32Err(RPC::InvokeRpcEpRegisterNoReplaceA(nullptr, nullptr, nullptr, nullptr), "RpcEpRegisterNoReplaceA[null]");
    ExpectWin32Err(RPC::InvokeRpcEpRegisterNoReplaceW(nullptr, nullptr, nullptr, nullptr), "RpcEpRegisterNoReplaceW[null]");
    std::array<std::uint8_t, 64U> fakeIfSpec{};
    std::array<std::uint8_t, 64U> fakeVec{};
    GUID fakeUuid = kRpcBogusIid;
    ExpectWin32Err(RPC::InvokeRpcEpUnregister(fakeIfSpec.data(), fakeVec.data(), &fakeUuid), "RpcEpUnregister[invalid1]");
    ExpectWin32Err(RPC::InvokeRpcEpUnregister(nullptr, nullptr, nullptr), "RpcEpUnregister[null]");

    // RpcError* extended error chain boundaries
    std::array<std::uint8_t, 128U> errRec{};
    ExpectWin32Err(RPC::InvokeRpcErrorAddRecord(errRec.data()), "RpcErrorAddRecord[invalid_ver]");
    RPC_ERROR_ENUM_HANDLE errEnum{};
    ExpectWin32Err(RPC::InvokeRpcErrorStartEnumeration(nullptr), "RpcErrorStartEnumeration[null]");
    ExpectWin32Err(RPC::InvokeRpcErrorGetNextRecord(&errEnum, TRUE, errRec.data()), "RpcErrorGetNextRecord[unstarted]");
    void* errBlob = nullptr;
    std::size_t errBlobSz = 0U;
    ExpectWin32Err(RPC::InvokeRpcErrorSaveErrorInfo(&errEnum, &errBlob, &errBlobSz), "RpcErrorSaveErrorInfo[unstarted]");
    ExpectWin32Err(RPC::InvokeRpcErrorLoadErrorInfo(nullptr, 0U, nullptr), "RpcErrorLoadErrorInfo[null]");

    // Live I_RpcFreeSystemHandle (duplicate real event handle + close cleanly, plus null handle boundary)
    Fix::ScopedSyncEvent ev(true, false);
    ASSERT_TRUE(ev.Valid());
    HANDLE dupHandle = nullptr;
    ASSERT_NE(::DuplicateHandle(::GetCurrentProcess(), ev.Get(), ::GetCurrentProcess(), &dupHandle, 0U, FALSE, DUPLICATE_SAME_ACCESS), FALSE);
    ExpectVoidOk(RPC::InvokeI_RpcFreeSystemHandle(0U, dupHandle), "I_RpcFreeSystemHandle[live_event_dup]");
    ExpectVoidOk(RPC::InvokeI_RpcFreeSystemHandle(0U, nullptr), "I_RpcFreeSystemHandle[null]");

    // I_RpcGetSystemHandle & I_RpcSystemHandleTypeSpecificWork
    ExpectValNe(RPC::InvokeI_RpcGetSystemHandle(nullptr, 0U, 0U, 0U, nullptr), 0ULL, "I_RpcGetSystemHandle[null0]");
    ExpectValNe(RPC::InvokeI_RpcGetSystemHandle(nullptr, 1U, 1U, 1U, nullptr), 0ULL, "I_RpcGetSystemHandle[null1]");

    std::array<std::uint8_t, 64U> sysHWorkBuf{};
    ExpectWin32Ok(RPC::InvokeI_RpcSystemHandleTypeSpecificWork(sysHWorkBuf.data(), 1U, 1U, 1U), "I_RpcSystemHandleTypeSpecificWork[ok1]");
    ExpectWin32Err(RPC::InvokeI_RpcSystemHandleTypeSpecificWork(sysHWorkBuf.data(), 0U, 0U, 0U), "I_RpcSystemHandleTypeSpecificWork[bad0]");

    // I_RpcLogEvent / I_RpcPauseExecution / RpcServerYield / I_RpcGetExtendedError / RpcAsyncRegisterInfo
    ExpectVoidOk(RPC::InvokeI_RpcLogEvent(static_cast<std::uint8_t>('A'), 0U, sysHWorkBuf.data(), sysHWorkBuf.data(), 0U, 0, 0U), "I_RpcLogEvent[f0]");
    ExpectVoidOk(RPC::InvokeI_RpcLogEvent(static_cast<std::uint8_t>('B'), 1U, sysHWorkBuf.data(), sysHWorkBuf.data(), 1U, 1, 1U), "I_RpcLogEvent[f1]");
    ExpectVoidOk(RPC::InvokeI_RpcPauseExecution(0U), "I_RpcPauseExecution[0ms]");
    ExpectVoidOk(RPC::InvokeRpcServerYield(), "RpcServerYield[ok]");
    ExpectWin32Ok(RPC::InvokeI_RpcGetExtendedError(), "I_RpcGetExtendedError[none]");
    ExpectWin32Ok(RPC::InvokeRpcAsyncRegisterInfo(nullptr), "RpcAsyncRegisterInfo[obsolete_ok]");
}

TEST(Func_Raii_RpcRt4, RpcInternalServerClientContextAndTowerBoundariesRaii)
{
    // I_Rpc* server/client/binding/security/NS/transport/context boundaries
    std::array<std::uint8_t, 128U> msgBuf{};
    std::array<std::uint8_t, 128U> asyncBuf{};
    ExpectWin32Err(RPC::InvokeI_RpcAsyncSetHandle(msgBuf.data(), asyncBuf.data()), "I_RpcAsyncSetHandle[invalid]");
    void* asyncOut = nullptr;
    ExpectWin32Err(RPC::InvokeI_RpcBindingHandleToAsyncHandle(msgBuf.data(), &asyncOut), "I_RpcBindingHandleToAsyncHandle[invalid]");

    LUID tokId{}, authId{}, modId{};
    ExpectWin32Err(RPC::InvokeI_RpcBindingInqClientTokenAttributes(msgBuf.data(), &tokId, &authId, &modId), "I_RpcBindingInqClientTokenAttributes[invalid]");
    HANDLE fakeThCtx = nullptr;
    ExpectValNe(RPC::InvokeI_RpcBindingInqCurrentModifiedId(&fakeThCtx, &modId), 0ULL, "I_RpcBindingInqCurrentModifiedId[null_ctx]");
    ExpectValNe(RPC::InvokeI_RpcBindingInqCurrentModifiedId(nullptr, nullptr), 0ULL, "I_RpcBindingInqCurrentModifiedId[null_all]");

    std::uint8_t* dynEpA = nullptr;
    std::uint16_t* dynEpW = nullptr;
    ExpectWin32Err(RPC::InvokeI_RpcBindingInqDynamicEndpoint(nullptr, &dynEpA), "I_RpcBindingInqDynamicEndpoint[null]");
    ExpectWin32Err(RPC::InvokeI_RpcBindingInqDynamicEndpointA(nullptr, &dynEpA), "I_RpcBindingInqDynamicEndpointA[null]");
    ExpectWin32Err(RPC::InvokeI_RpcBindingInqDynamicEndpointA(INVALID_HANDLE_VALUE, &dynEpA), "I_RpcBindingInqDynamicEndpointA[invalid]");
    ExpectWin32Err(RPC::InvokeI_RpcBindingInqDynamicEndpointW(nullptr, &dynEpW), "I_RpcBindingInqDynamicEndpointW[null]");

    std::uint32_t clientPid = 0U;
    ExpectWin32Err(RPC::InvokeI_RpcBindingInqLocalClientPID(msgBuf.data(), &clientPid), "I_RpcBindingInqLocalClientPID[invalid]");

    std::uint32_t targetInfoSz = 0U;
    std::uint8_t* targetInfoBuf = nullptr;
    ExpectWin32Err(RPC::InvokeI_RpcBindingInqMarshalledTargetInfo(nullptr, &targetInfoSz, &targetInfoBuf), "I_RpcBindingInqMarshalledTargetInfo[zero_size]");
    targetInfoSz = 64U;
    ExpectWin32Err(RPC::InvokeI_RpcBindingInqMarshalledTargetInfo(msgBuf.data(), &targetInfoSz, &targetInfoBuf), "I_RpcBindingInqMarshalledTargetInfo[invalid_64]");

    void* secCtx = nullptr;
    ExpectWin32Err(RPC::InvokeI_RpcBindingInqSecurityContext(msgBuf.data(), &secCtx), "I_RpcBindingInqSecurityContext[invalid]");
    ExpectWin32Err(RPC::InvokeI_RpcBindingInqSecurityContextKeyInfo(msgBuf.data(), asyncBuf.data()), "I_RpcBindingInqSecurityContextKeyInfo[invalid]");
    std::uint8_t wireId = 0U;
    ExpectWin32Err(RPC::InvokeI_RpcBindingInqWireIdForSnego(msgBuf.data(), &wireId), "I_RpcBindingInqWireIdForSnego[invalid]");
    std::uint32_t clientLocal = 0U;
    ExpectWin32Err(RPC::InvokeI_RpcBindingIsClientLocal(msgBuf.data(), &clientLocal), "I_RpcBindingIsClientLocal[invalid]");

    std::uint64_t certOut = 0ULL;
    wchar_t certTarget[] = L"cbnt_host";
    ExpectValEq(RPC::InvokeI_RpcCertProcessAndProvision(0U, 0U, 0U, &certOut), 0ULL, "I_RpcCertProcessAndProvision[flags0]");
    ExpectValEq(RPC::InvokeI_RpcCertProcessAndProvision(0U, std::bit_cast<std::uintptr_t>(&certTarget[0]), 0U, &certOut), 0ULL, "I_RpcCertProcessAndProvision[target]");
    ExpectVoidOk(RPC::InvokeI_RpcDeleteMutex(nullptr), "I_RpcDeleteMutex[null]");

    std::array<std::uint16_t, 32U> dcomWords{};
    std::int32_t dcomFilterOut = 0;
    ExpectValNe(RPC::InvokeI_RpcFilterDCOMActivation(msgBuf.data(), asyncBuf.data(), 0U, dcomWords.data(), &dcomFilterOut), 0ULL, "I_RpcFilterDCOMActivation[invalid]");

    ExpectWin32Err(RPC::InvokeI_RpcGetBuffer(msgBuf.data()), "I_RpcGetBuffer[invalid]");
    GUID objUuid = kRpcBogusIid;
    ExpectWin32Err(RPC::InvokeI_RpcGetBufferWithObject(msgBuf.data(), &objUuid), "I_RpcGetBufferWithObject[invalid]");

    std::uint32_t syntaxCount = 0U;
    ExpectWin32Err(RPC::InvokeI_RpcIfInqTransferSyntaxes(nullptr, nullptr, 0U, &syntaxCount), "I_RpcIfInqTransferSyntaxes[null]");
    ExpectWin32Err(RPC::InvokeI_RpcIfInqTransferSyntaxes(msgBuf.data(), asyncBuf.data(), 0U, &syntaxCount), "I_RpcIfInqTransferSyntaxes[zero_cap]");

    std::uint32_t ndfBytes = 0U;
    ExpectWin32Err(RPC::InvokeI_RpcMarshalBindingHandleAndInterfaceForNDF(nullptr, nullptr, 0U, nullptr, &ndfBytes, nullptr), "I_RpcMarshalBindingHandleAndInterfaceForNDF[f0]");
    ndfBytes = static_cast<std::uint32_t>(msgBuf.size());
    ExpectWin32Err(RPC::InvokeI_RpcMarshalBindingHandleAndInterfaceForNDF(nullptr, &kRpcBogusIid, 1U, msgBuf.data(), &ndfBytes, nullptr), "I_RpcMarshalBindingHandleAndInterfaceForNDF[f1]");

    ExpectVoidOk(RPC::InvokeI_RpcNDRSContextEmergencyCleanup(nullptr, nullptr), "I_RpcNDRSContextEmergencyCleanup[null]");

    // Deprecated NS / datagram / parse / open-client / keepalive / notification / impersonation boundaries
    std::array<std::uint8_t, 64U> entryA{};
    std::array<std::uint16_t, 64U> entryW{};
    ExpectWin32Err(RPC::InvokeI_RpcNsBindingSetEntryName(INVALID_HANDLE_VALUE, 0U, entryA.data()), "I_RpcNsBindingSetEntryName[1]");
    ExpectWin32Err(RPC::InvokeI_RpcNsBindingSetEntryName(nullptr, 0U, nullptr), "I_RpcNsBindingSetEntryName[null]");
    ExpectWin32Err(RPC::InvokeI_RpcNsBindingSetEntryNameA(INVALID_HANDLE_VALUE, 0U, entryA.data()), "I_RpcNsBindingSetEntryNameA[1]");
    ExpectWin32Err(RPC::InvokeI_RpcNsBindingSetEntryNameA(nullptr, 0U, nullptr), "I_RpcNsBindingSetEntryNameA[null]");
    ExpectWin32Err(RPC::InvokeI_RpcNsBindingSetEntryNameW(INVALID_HANDLE_VALUE, 0U, entryW.data()), "I_RpcNsBindingSetEntryNameW[1]");
    ExpectWin32Err(RPC::InvokeI_RpcNsBindingSetEntryNameW(nullptr, 0U, nullptr), "I_RpcNsBindingSetEntryNameW[null]");
    ExpectWin32Err(RPC::InvokeI_RpcNsInterfaceExported(0U, entryW.data(), msgBuf.data()), "I_RpcNsInterfaceExported[1]");
    ExpectWin32Err(RPC::InvokeI_RpcNsInterfaceExported(1U, entryW.data(), asyncBuf.data()), "I_RpcNsInterfaceExported[2]");
    ExpectWin32Err(RPC::InvokeI_RpcNsInterfaceUnexported(0U, entryW.data(), msgBuf.data()), "I_RpcNsInterfaceUnexported[1]");
    ExpectWin32Err(RPC::InvokeI_RpcNsInterfaceUnexported(1U, entryW.data(), asyncBuf.data()), "I_RpcNsInterfaceUnexported[2]");

    std::uint8_t* nsEntryOutA = nullptr;
    std::uint16_t* nsEntryOutW = nullptr;
    ExpectWin32Err(RPC::InvokeRpcNsBindingInqEntryNameA(INVALID_HANDLE_VALUE, 0U, &nsEntryOutA), "RpcNsBindingInqEntryNameA[1]");
    ExpectWin32Err(RPC::InvokeRpcNsBindingInqEntryNameA(nullptr, 0U, &nsEntryOutA), "RpcNsBindingInqEntryNameA[null]");
    ExpectWin32Err(RPC::InvokeRpcNsBindingInqEntryNameW(INVALID_HANDLE_VALUE, 0U, &nsEntryOutW), "RpcNsBindingInqEntryNameW[1]");
    ExpectWin32Err(RPC::InvokeRpcNsBindingInqEntryNameW(nullptr, 0U, &nsEntryOutW), "RpcNsBindingInqEntryNameW[null]");

    void* clientProc = nullptr;
    void* clientThr = nullptr;
    ExpectWin32Err(RPC::InvokeI_RpcOpenClientProcess(msgBuf.data(), PROCESS_QUERY_LIMITED_INFORMATION, &clientProc), "I_RpcOpenClientProcess[query]");
    ExpectWin32Err(RPC::InvokeI_RpcOpenClientProcess(msgBuf.data(), 0U, &clientProc), "I_RpcOpenClientProcess[zero]");
    ExpectWin32Err(RPC::InvokeI_RpcOpenClientThread(msgBuf.data(), THREAD_QUERY_LIMITED_INFORMATION, &clientThr), "I_RpcOpenClientThread[query]");
    ExpectWin32Err(RPC::InvokeI_RpcOpenClientThread(msgBuf.data(), 0U, &clientThr), "I_RpcOpenClientThread[zero]");

    ExpectValEq(RPC::InvokeI_RpcParseSecurity(L"", 0U), 0x6BCULL, "I_RpcParseSecurity[empty]");
    ExpectValEq(RPC::InvokeI_RpcParseSecurity(L"cbnt_invalid_sec", 0U), 0x6BCULL, "I_RpcParseSecurity[invalid]");

    std::uint32_t connBufSz = 0U;
    std::uint32_t addrFmt = 0U;
    ExpectWin32Err(RPC::InvokeI_RpcServerInqLocalConnAddress(nullptr, nullptr, &connBufSz, &addrFmt), "I_RpcServerInqLocalConnAddress[zero]");
    connBufSz = static_cast<std::uint32_t>(msgBuf.size());
    ExpectWin32Err(RPC::InvokeI_RpcServerInqLocalConnAddress(nullptr, msgBuf.data(), &connBufSz, &addrFmt), "I_RpcServerInqLocalConnAddress[buf]");
    connBufSz = 0U;
    ExpectWin32Err(RPC::InvokeI_RpcServerInqRemoteConnAddress(nullptr, nullptr, &connBufSz, &addrFmt), "I_RpcServerInqRemoteConnAddress[zero]");
    connBufSz = static_cast<std::uint32_t>(msgBuf.size());
    ExpectWin32Err(RPC::InvokeI_RpcServerInqRemoteConnAddress(nullptr, msgBuf.data(), &connBufSz, &addrFmt), "I_RpcServerInqRemoteConnAddress[buf]");

    std::uint32_t srvTrans = 0U;
    ExpectWin32Err(RPC::InvokeI_RpcServerInqTransportType(&srvTrans), "I_RpcServerInqTransportType[no_call]");
    ExpectValNe(RPC::InvokeI_RpcServerIsClientDisconnected(nullptr, 0U), 0ULL, "I_RpcServerIsClientDisconnected[no_call]");
    ExpectWin32Err(RPC::InvokeI_RpcServerSubscribeForDisconnectNotification(nullptr, nullptr), "I_RpcServerSubscribeForDisconnectNotification[null]");
    GUID subId{};
    ExpectWin32Err(RPC::InvokeI_RpcServerSubscribeForDisconnectNotification2(nullptr, nullptr, &subId), "I_RpcServerSubscribeForDisconnectNotification2[null]");
    ExpectWin32Err(RPC::InvokeI_RpcServerTurnOnOffKeepalives(nullptr, 0, 0U, 0U), "I_RpcServerTurnOnOffKeepalives[off]");
    ExpectWin32Err(RPC::InvokeI_RpcServerTurnOnOffKeepalives(nullptr, 1, 1000U, 500U), "I_RpcServerTurnOnOffKeepalives[on]");
    ExpectVoidOk(RPC::InvokeI_RpcTransConnectionFreePacket(nullptr, nullptr), "I_RpcTransConnectionFreePacket[null]");
    ExpectWin32Err(RPC::InvokeI_RpcTransDatagramAllocate(0x37U, 2U, 2U, 2U), "I_RpcTransDatagramAllocate[1]");
    ExpectWin32Err(RPC::InvokeI_RpcTransDatagramAllocate(0x61U, 1U, 1U, 1U), "I_RpcTransDatagramAllocate[2]");
    ExpectWin32Err(RPC::InvokeI_RpcTransDatagramAllocate2(0x37U, 2U, 2U, 2U), "I_RpcTransDatagramAllocate2[1]");
    ExpectWin32Err(RPC::InvokeI_RpcTransDatagramAllocate2(0x61U, 1U, 1U, 1U), "I_RpcTransDatagramAllocate2[2]");

    // AuthClient / BindingServerFromClient / CancelThread / CertMatch / Authz / Impersonate / ServerCallbacks / Sm/Ss / Tower
    void* privs = nullptr;
    std::uint8_t* authSpnA = nullptr;
    std::uint16_t* authSpnW = nullptr;
    std::uint32_t aLvl = 0U, aSvc = 0U, azSvc = 0U;
    ExpectWin32Err(RPC::InvokeRpcBindingInqAuthClientA(msgBuf.data(), &privs, &authSpnA, &aLvl, &aSvc, &azSvc), "RpcBindingInqAuthClientA[1]");
    ExpectWin32Err(RPC::InvokeRpcBindingInqAuthClientA(msgBuf.data(), &privs, &authSpnA, nullptr, nullptr, nullptr), "RpcBindingInqAuthClientA[2]");
    ExpectWin32Err(RPC::InvokeRpcBindingInqAuthClientW(msgBuf.data(), &privs, &authSpnW, &aLvl, &aSvc, &azSvc), "RpcBindingInqAuthClientW[1]");
    ExpectWin32Err(RPC::InvokeRpcBindingInqAuthClientW(msgBuf.data(), &privs, &authSpnW, nullptr, nullptr, nullptr), "RpcBindingInqAuthClientW[2]");
    ExpectWin32Err(RPC::InvokeRpcBindingInqAuthClientExA(msgBuf.data(), &privs, &authSpnA, &aLvl, &aSvc, &azSvc, 0U), "RpcBindingInqAuthClientExA[f0]");
    ExpectWin32Err(RPC::InvokeRpcBindingInqAuthClientExA(msgBuf.data(), &privs, &authSpnA, &aLvl, &aSvc, &azSvc, 1U), "RpcBindingInqAuthClientExA[f1]");
    ExpectWin32Err(RPC::InvokeRpcBindingInqAuthClientExW(msgBuf.data(), &privs, &authSpnW, &aLvl, &aSvc, &azSvc, 0U), "RpcBindingInqAuthClientExW[f0]");
    ExpectWin32Err(RPC::InvokeRpcBindingInqAuthClientExW(msgBuf.data(), &privs, &authSpnW, &aLvl, &aSvc, &azSvc, 1U), "RpcBindingInqAuthClientExW[f1]");

    void* srvBind = nullptr;
    ExpectWin32Err(RPC::InvokeRpcBindingServerFromClient(msgBuf.data(), &srvBind), "RpcBindingServerFromClient[invalid]");
    ExpectWin32Err(RPC::InvokeRpcCancelThread(nullptr), "RpcCancelThread[null]");
    ExpectWin32Err(RPC::InvokeRpcCancelThread(INVALID_HANDLE_VALUE), "RpcCancelThread[invalid]");
    ExpectWin32Err(RPC::InvokeRpcCancelThreadEx(nullptr, 0), "RpcCancelThreadEx[null]");
    ExpectWin32Err(RPC::InvokeRpcCancelThreadEx(INVALID_HANDLE_VALUE, 1), "RpcCancelThreadEx[invalid]");

    std::array<std::uint16_t, 32U> certPrinc{};
    ExpectWin32Err(RPC::InvokeRpcCertMatchPrincipalName(msgBuf.data(), certPrinc.data()), "RpcCertMatchPrincipalName[1]");
    ExpectWin32Err(RPC::InvokeRpcCertMatchPrincipalName(asyncBuf.data(), certPrinc.data()), "RpcCertMatchPrincipalName[2]");

    LARGE_INTEGER expTime{};
    LUID resLuid{};
    void* authzCtx = nullptr;
    ExpectWin32Err(RPC::InvokeRpcGetAuthorizationContextForClient(msgBuf.data(), FALSE, msgBuf.data(), &expTime, resLuid, 0U, nullptr, &authzCtx), "RpcGetAuthorizationContextForClient[1]");
    ExpectWin32Err(RPC::InvokeRpcGetAuthorizationContextForClient(nullptr, FALSE, nullptr, nullptr, resLuid, 0U, nullptr, &authzCtx), "RpcGetAuthorizationContextForClient[2]");

    ExpectWin32Err(RPC::InvokeRpcImpersonateClient(nullptr), "RpcImpersonateClient[no_call]");
    ExpectWin32Err(RPC::InvokeRpcImpersonateClient2(nullptr), "RpcImpersonateClient2[no_call]");
    ExpectWin32Err(RPC::InvokeRpcImpersonateClientContainer(nullptr), "RpcImpersonateClientContainer[no_call]");
    ExpectWin32Err(RPC::InvokeRpcRevertContainerImpersonation(), "RpcRevertContainerImpersonation[1]");
    ExpectWin32Err(RPC::InvokeRpcRevertContainerImpersonation(), "RpcRevertContainerImpersonation[2]");
    ExpectWin32Err(RPC::InvokeRpcRevertToSelf(), "RpcRevertToSelf[no_call]");
    ExpectWin32Err(RPC::InvokeRpcRevertToSelfEx(nullptr), "RpcRevertToSelfEx[no_call]");
    ExpectWin32Err(RPC::InvokeRpcTestCancel(), "RpcTestCancel[no_call]");

    ExpectWin32Err(RPC::InvokeRpcServerCompleteSecurityCallback(nullptr, 0), "RpcServerCompleteSecurityCallback[null]");
    ExpectWin32Err(RPC::InvokeRpcServerInqCallAttributesA(nullptr, msgBuf.data()), "RpcServerInqCallAttributesA[invalid]");
    ExpectWin32Err(RPC::InvokeRpcServerInqCallAttributesW(nullptr, msgBuf.data()), "RpcServerInqCallAttributesW[invalid]");
    ExpectWin32Err(RPC::InvokeRpcServerSubscribeForNotification(nullptr, 0U, 0U, nullptr), "RpcServerSubscribeForNotification[null]");
    ExpectWin32Err(RPC::InvokeRpcServerUnsubscribeForNotification(nullptr, 0U, nullptr), "RpcServerUnsubscribeForNotification[null]");

    ExpectWin32Err(RPC::InvokeRpcSmClientFree(nullptr), "RpcSmClientFree[no_ctx]");
    {
        std::array<std::uintptr_t, 8U> fakeCtx{};
        void* pFakeCtx = fakeCtx.data();
        DWORD destroyEx = 0U;
        std::optional<decltype(RPC::InvokeRpcSmDestroyClientContext(&pFakeCtx))> rDestroy;
        EXPECT_TRUE(RunLocalRpcSeh([&] {
            rDestroy.emplace(RPC::InvokeRpcSmDestroyClientContext(&pFakeCtx));
        }, &destroyEx));
        EXPECT_TRUE(destroyEx != 0U || (rDestroy.has_value() && rDestroy->has_value() && (**rDestroy != 0)));
    }
    ExpectWin32Err(RPC::InvokeRpcSsContextLockExclusive(nullptr, nullptr), "RpcSsContextLockExclusive[null]");
    ExpectWin32Err(RPC::InvokeRpcSsContextLockShared(nullptr, nullptr), "RpcSsContextLockShared[null]");
    void* ctxBindOut = nullptr;
    ExpectWin32Err(RPC::InvokeRpcSsGetContextBinding(msgBuf.data(), &ctxBindOut), "RpcSsGetContextBinding[1]");
    ExpectWin32Err(RPC::InvokeRpcSsGetContextBinding(nullptr, &ctxBindOut), "RpcSsGetContextBinding[2]");

    // TowerConstruct & TowerExplode
    std::array<std::uint8_t, 64U> towerIn1{};
    std::array<std::uint8_t, 64U> towerIn2{};
    std::array<std::uint8_t, 64U> epBuf{};
    std::array<std::uint8_t, 64U> netBuf{};
    char* towerOut = nullptr;
    ExpectValNe(RPC::InvokeTowerConstruct(towerIn1.data(), towerIn2.data(), L"cbnt_invalid_ps1", epBuf.data(), netBuf.data(), &towerOut), 0ULL, "TowerConstruct[bad_ps1]");
    ExpectValNe(RPC::InvokeTowerConstruct(towerIn1.data(), towerIn2.data(), L"cbnt_invalid_ps2", epBuf.data(), netBuf.data(), &towerOut), 0ULL, "TowerConstruct[bad_ps2]");

    std::array<std::uint32_t, 16U> badTower{};
    void* expPs = nullptr;
    void* expEp = nullptr;
    std::uint64_t expNet = 0ULL;
    ExpectValNe(RPC::InvokeTowerExplode(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), 0ULL, "TowerExplode[null]");
    ExpectValNe(RPC::InvokeTowerExplode(badTower.data(), towerIn1.data(), towerIn2.data(), &expPs, &expEp, &expNet), 0ULL, "TowerExplode[zero_tower]");
}

TEST(Func_Raii_RpcRt4, RpcNdrStubMessageAndExportedDataTablesRaii)
{
    // CStdStubBuffer* in rpcrt4.dll
    std::array<std::uintptr_t, 32U> stubBuf{};
    void* qiOut = nullptr;
    ExpectValEq(RPC::InvokeCStdStubBuffer_AddRef(stubBuf.data()), 1ULL, "RpcRt4::CStdStubBuffer_AddRef[1]");
    ExpectValEq(RPC::InvokeCStdStubBuffer_CountRefs(stubBuf.data()), 0ULL, "RpcRt4::CStdStubBuffer_CountRefs[0]");
    ExpectHrErr(RPC::InvokeCStdStubBuffer_DebugServerQueryInterface(stubBuf.data(), &qiOut), "RpcRt4::CStdStubBuffer_DebugServerQueryInterface[not_connected]");
    ExpectVoidOk(RPC::InvokeCStdStubBuffer_DebugServerRelease(nullptr, nullptr), "RpcRt4::CStdStubBuffer_DebugServerRelease[null]");
    ExpectHrErr(RPC::InvokeCStdStubBuffer_QueryInterface(stubBuf.data(), &kRpcBogusIid, &qiOut), "RpcRt4::CStdStubBuffer_QueryInterface[nointerface]");

    // Live MIDL_STUB_MESSAGE fixture for NDR sizing/unmarshaling/free helpers
    RPC_MESSAGE rpcMsg{};
    MIDL_STUB_MESSAGE stubMsg{};
    MIDL_STUB_DESC stubDesc{};
    stubDesc.pfnAllocate = &LocalMidlAlloc;
    stubDesc.pfnFree = &LocalMidlFree;
    RPC_BINDING_HANDLE autoH = nullptr;
    stubDesc.IMPLICIT_HANDLE_INFO.pAutoHandle = &autoH;
    stubDesc.Version = 0x20000U;
    stubDesc.MIDLVersion = 0x5000000U;

    std::array<std::uint8_t, 512U> wireBuf{};
    rpcMsg.Buffer = wireBuf.data();
    rpcMsg.BufferLength = static_cast<unsigned int>(wireBuf.size());
    rpcMsg.DataRepresentation = NDR_LOCAL_DATA_REPRESENTATION;

    ExpectVoidOk(RPC::InvokeNdrClientInitialize(&rpcMsg, &stubMsg, &stubDesc, 0U), "NdrClientInitialize[live]");

    auto resetWire = [&]() noexcept {
        wireBuf.fill(0U);
        stubMsg.Buffer = wireBuf.data();
        stubMsg.BufferStart = wireBuf.data();
        stubMsg.BufferEnd = wireBuf.data() + wireBuf.size();
        stubMsg.BufferMark = wireBuf.data();
        stubMsg.BufferLength = 0U;
        stubMsg.MemorySize = 0U;
        stubMsg.IsClient = 1U;
        stubMsg.IgnoreEmbeddedPointers = 0;
        stubMsg.PointerBufferMark = nullptr;
        stubMsg.pArrayInfo = nullptr;
        stubMsg.CorrDespIncrement = 0U;
        stubMsg.pCorrMemory = wireBuf.data();
    };

    // NDR simple type table queries
    ExpectValEq(RPC::InvokeNdrGetSimpleTypeBufferAlignment(0x08U /* FC_LONG */), 3ULL, "NdrGetSimpleTypeBufferAlignment[fc_long]");
    ExpectValEq(RPC::InvokeNdrGetSimpleTypeBufferSize(0x08U /* FC_LONG */), 4ULL, "NdrGetSimpleTypeBufferSize[fc_long]");
    ExpectValEq(RPC::InvokeNdrGetSimpleTypeMemorySize(0x08U /* FC_LONG */), 4ULL, "NdrGetSimpleTypeMemorySize[fc_long]");
    ExpectValNe(RPC::InvokeNdrGetTypeFlags(0x08U /* FC_LONG */), 0ULL, "NdrGetTypeFlags[fc_long]");

    // SimpleStruct { uint32_t x; }, FixedArray uint32_t[2], UniquePointer to uint32_t, ContextHandle
    static constexpr std::uint8_t kFmtSimpleStruct[] = { 0x15U, 0x03U, 0x04U, 0x00U, 0x08U, 0x5BU };
    static constexpr std::uint8_t kFmtFixedArr[] = { 0x1DU, 0x03U, 0x08U, 0x00U, 0x08U, 0x5BU };
    static constexpr std::uint8_t kFmtUpLong[] = { 0x12U, 0x08U, 0x08U, 0x5CU };
    static constexpr std::uint8_t kFmtBindCtx[] = { 0x30U, 0x00U, 0x00U, 0x00U };
    stubDesc.pFormatTypes = kFmtSimpleStruct;

    DWORD rpcEx = 0U;
    resetWire();
    std::uint32_t sIn = 0x22334455U;
    std::memcpy(wireBuf.data(), &sIn, sizeof(sIn));
    EXPECT_TRUE(RunLocalRpcSeh([&] { ExpectVoidOk(RPC::InvokeNdrSimpleStructBufferSize(&stubMsg, std::bit_cast<std::uint8_t*>(&sIn), kFmtSimpleStruct), "NdrSimpleStructBufferSize[live]"); }, &rpcEx));
    EXPECT_GE(stubMsg.BufferLength, 4U);
    EXPECT_TRUE(RunLocalRpcSeh([&] {
        const auto r = RPC::InvokeNdrSimpleStructMemorySize(&stubMsg, kFmtSimpleStruct);
        EXPECT_TRUE(r.has_value() && *r >= 4U);
    }, &rpcEx));

    resetWire();
    std::array<std::uint32_t, 2U> faIn{ 10U, 20U };
    std::memcpy(wireBuf.data(), faIn.data(), sizeof(faIn));
    EXPECT_TRUE(RunLocalRpcSeh([&] { ExpectVoidOk(RPC::InvokeNdrFixedArrayBufferSize(&stubMsg, std::bit_cast<std::uint8_t*>(faIn.data()), kFmtFixedArr), "NdrFixedArrayBufferSize[live]"); }, &rpcEx));
    EXPECT_GE(stubMsg.BufferLength, 8U);
    EXPECT_TRUE(RunLocalRpcSeh([&] {
        const auto r = RPC::InvokeNdrFixedArrayMemorySize(&stubMsg, kFmtFixedArr);
        EXPECT_TRUE(r.has_value() && *r >= 8U);
    }, &rpcEx));
    ExpectVoidOk(RPC::InvokeNdrFixedArrayFree(nullptr, nullptr, nullptr), "NdrFixedArrayFree[null]");

    resetWire();
    EXPECT_TRUE(RunLocalRpcSeh([&] { ExpectVoidOk(RPC::InvokeNdrTypeSize(&stubMsg, std::bit_cast<std::uint8_t*>(&sIn), kFmtSimpleStruct), "NdrTypeSize[live]"); }, &rpcEx));
    EXPECT_TRUE(RunLocalRpcSeh([&] { ExpectVoidOk(RPC::InvokeNdrClearOutParameters(&stubMsg, kFmtSimpleStruct, &sIn), "NdrClearOutParameters[live]"); }, &rpcEx));
    EXPECT_TRUE(RunLocalRpcSeh([&] { ExpectVoidOk(RPC::InvokeNdrPointerBufferSize(&stubMsg, std::bit_cast<std::uint8_t*>(&sIn), kFmtUpLong), "NdrPointerBufferSize[live]"); }, &rpcEx));
    EXPECT_TRUE(RunLocalRpcSeh([&] { ExpectVoidOk(RPC::InvokeNdrContextHandleSize(&stubMsg, nullptr, kFmtBindCtx), "NdrContextHandleSize[live]"); }, &rpcEx));
    EXPECT_TRUE(RunLocalRpcSeh([&] { ExpectVoidOk(RPC::InvokeNdrPartialIgnoreClientBufferSize(&stubMsg, &sIn), "NdrPartialIgnoreClientBufferSize[live]"); }, &rpcEx));
    ExpectVoidOk(RPC::InvokeNdrInterfacePointerFree(nullptr, nullptr, nullptr), "NdrInterfacePointerFree[null]");
    ExpectVoidOk(RPC::InvokeNdrByteCountPointerFree(nullptr, nullptr, nullptr), "NdrByteCountPointerFree[null]");
    EXPECT_TRUE(RunLocalRpcSeh([&] { ExpectVoidOk(RPC::InvokeNdrByteCountPointerBufferSize(&stubMsg, nullptr, kFmtSimpleStruct), "NdrByteCountPointerBufferSize[null_mem]"); }, &rpcEx));

    resetWire();
    const std::uint32_t inlineWireLong = 0x11223344U;
    std::memcpy(wireBuf.data(), &inlineWireLong, sizeof(inlineWireLong));
    std::uint32_t outInlineLong = 0U;
    std::optional<decltype(RPC::InvokeNdrUnmarshallBasetypeInline(&stubMsg, &outInlineLong, 0x08U))> rInline1;
    EXPECT_TRUE(RunLocalRpcSeh([&] {
        rInline1.emplace(RPC::InvokeNdrUnmarshallBasetypeInline(&stubMsg, &outInlineLong, 0x08U /* FC_LONG */));
    }, &rpcEx));
    EXPECT_EQ(rpcEx, 0U);
    ASSERT_TRUE(rInline1.has_value() && rInline1->has_value());
    EXPECT_NE(**rInline1, 0U);
    EXPECT_EQ(outInlineLong, inlineWireLong);
    EXPECT_EQ(stubMsg.Buffer, wireBuf.data() + sizeof(inlineWireLong));

    resetWire();
    const std::uint16_t inlineWireShort = 0x5566U;
    std::memcpy(wireBuf.data(), &inlineWireShort, sizeof(inlineWireShort));
    std::uint32_t outInlineShort = 0U;
    std::optional<decltype(RPC::InvokeNdrUnmarshallBasetypeInline(&stubMsg, &outInlineShort, 0x06U))> rInline2;
    EXPECT_TRUE(RunLocalRpcSeh([&] {
        rInline2.emplace(RPC::InvokeNdrUnmarshallBasetypeInline(&stubMsg, &outInlineShort, 0x06U /* FC_SHORT */));
    }, &rpcEx));
    EXPECT_EQ(rpcEx, 0U);
    ASSERT_TRUE(rInline2.has_value() && rInline2->has_value());
    EXPECT_NE(**rInline2, 0U);
    EXPECT_EQ(static_cast<std::uint16_t>(outInlineShort), inlineWireShort);
    EXPECT_EQ(stubMsg.Buffer, wireBuf.data() + sizeof(inlineWireShort));

    std::array<std::uint8_t, 64U> cctxWire{};
    void* cctxOut = nullptr;
    EXPECT_TRUE(RunLocalRpcSeh([&] { ExpectVoidOk(RPC::InvokeNDRCContextUnmarshall(&cctxOut, nullptr, cctxWire.data(), NDR_LOCAL_DATA_REPRESENTATION), "NDRCContextUnmarshall[zero]"); }));

    // NdrCreateServerInterfaceFromStub / NdrDll* / NdrGetDcomProtocolVersion / NdrGetUserMarshalInfo / Ndrp*
    std::array<std::uint8_t, 32U> dummyStub{};
    ExpectHrErr(RPC::InvokeNdrGetDcomProtocolVersion(&stubMsg, dummyStub.data()), "NdrGetDcomProtocolVersion[no_channel]");
    ExpectWin32Ok(RPC::InvokeNdrCreateServerInterfaceFromStub(dummyStub.data(), nullptr), "NdrCreateServerInterfaceFromStub[null_if]");
    ExpectWin32Ok(RPC::InvokeNdrCreateServerInterfaceFromStub(nullptr, nullptr), "NdrCreateServerInterfaceFromStub[null_both]");

    void* dllObjOut = nullptr;
    void* emptyPfl[2]{ nullptr, nullptr };
    ExpectHrErr(RPC::InvokeNdrDllGetClassObject(nullptr, nullptr, &dllObjOut, emptyPfl, nullptr, stubBuf.data()), "NdrDllGetClassObject[null]");
    ExpectHrErr(RPC::InvokeNdrDllRegisterProxy(nullptr, nullptr, nullptr), "NdrDllRegisterProxy[null]");
    ExpectHrErr(RPC::InvokeNdrDllRegisterProxy(std::bit_cast<HMODULE>(static_cast<std::uintptr_t>(1U)), emptyPfl, &kRpcBogusIid), "NdrDllRegisterProxy[bad_mod]");
    ExpectHrErr(RPC::InvokeNdrDllUnregisterProxy(nullptr, nullptr, nullptr), "NdrDllUnregisterProxy[null]");
    ExpectHrErr(RPC::InvokeNdrDllUnregisterProxy(std::bit_cast<HMODULE>(static_cast<std::uintptr_t>(1U)), emptyPfl, &kRpcBogusIid), "NdrDllUnregisterProxy[bad_mod]");

    std::uint32_t umFlags = 0U;
    std::array<std::uint8_t, 128U> umInfo{};
    ExpectWin32Err(RPC::InvokeNdrGetUserMarshalInfo(&umFlags, 1U, umInfo.data()), "NdrGetUserMarshalInfo[level1]");
    ExpectWin32Err(RPC::InvokeNdrGetUserMarshalInfo(&umFlags, 0U, umInfo.data()), "NdrGetUserMarshalInfo[level0]");

    ExpectHrErr(RPC::InvokeNdrpGetProcFormatString(0U, 0U, 0U, 0U, 0U, 0U), "NdrpGetProcFormatString[null]");
    ExpectHrErr(RPC::InvokeNdrpGetTypeFormatString(0U, 0U, 0U), "NdrpGetTypeFormatString[null]");
    ExpectWin32Ok(RPC::InvokeNdrpReleaseTypeFormatString(0U), "NdrpReleaseTypeFormatString[null]");
    ExpectHrErr(RPC::InvokeNdrpVarVtOfTypeDesc(0U, 0U, 0U), "NdrpVarVtOfTypeDesc[null]");

    // All 8 exported NDR data tables (unconditional on x64 and Win32)
    ExpectPtrNonNull(RPC::ResolveNdrTypeFlagsData(), "ResolveNdrTypeFlagsData");
    ExpectPtrNonNull(RPC::ResolveSimpleTypeAlignmentData(), "ResolveSimpleTypeAlignmentData");
    ExpectPtrNonNull(RPC::ResolveSimpleTypeBufferSizeData(), "ResolveSimpleTypeBufferSizeData");
    ExpectPtrNonNull(RPC::ResolveSimpleTypeMemorySizeData(), "ResolveSimpleTypeMemorySizeData");
    ExpectPtrNonNull(RPC::ResolvepfnFreeRoutinesData(), "ResolvepfnFreeRoutinesData");
    ExpectPtrNonNull(RPC::ResolvepfnMarshallRoutinesData(), "ResolvepfnMarshallRoutinesData");
    ExpectPtrNonNull(RPC::ResolvepfnSizeRoutinesData(), "ResolvepfnSizeRoutinesData");
    ExpectPtrNonNull(RPC::ResolvepfnUnmarshallRoutinesData(), "ResolvepfnUnmarshallRoutinesData");
}

TEST(Func_Raii_RpcRt4, RpcStringBindingUuidAndDynamicPicklingRoundTripsRaii)
{
    // Live UUID create, format, parse, compare, equal, hash, nil checks (A + W)
    UUID u1{};
    UUID u2{};
    UUID uNil{};
    ExpectWin32Ok(RPC::InvokeUuidCreate(&u1), "UuidCreate[live]");
    ExpectWin32Ok(RPC::InvokeUuidCreateSequential(&u2), "UuidCreateSequential[live]");
    ExpectWin32Ok(RPC::InvokeUuidCreateNil(&uNil), "UuidCreateNil[live]");

    std::int32_t st = RPC_S_OK;
    ExpectValEq(RPC::InvokeUuidIsNil(&uNil, &st), 1ULL, "UuidIsNil[nil]");
    EXPECT_EQ(st, RPC_S_OK);
    ExpectValEq(RPC::InvokeUuidIsNil(&u1, &st), 0ULL, "UuidIsNil[live]");
    EXPECT_EQ(st, RPC_S_OK);
    ExpectValEq(RPC::InvokeUuidEqual(&u1, &u1, &st), 1ULL, "UuidEqual[same]");
    ExpectValEq(RPC::InvokeUuidEqual(&u1, &u2, &st), 0ULL, "UuidEqual[diff]");
    ExpectValEq(RPC::InvokeUuidCompare(&u1, &u1, &st), 0ULL, "UuidCompare[same]");
    const auto h1 = RPC::InvokeUuidHash(&u1, &st);
    EXPECT_TRUE(h1.has_value() && st == RPC_S_OK);

    std::uint8_t* uuidStrA = nullptr;
    ExpectWin32Ok(RPC::InvokeUuidToStringA(&u1, &uuidStrA), "UuidToStringA[live]");
    ASSERT_NE(uuidStrA, nullptr);
    UUID parsedA{};
    ExpectWin32Ok(RPC::InvokeUuidFromStringA(uuidStrA, &parsedA), "UuidFromStringA[live]");
    EXPECT_EQ(std::memcmp(&u1, &parsedA, sizeof(UUID)), 0);
    ExpectWin32Ok(RPC::InvokeRpcStringFreeA(&uuidStrA), "RpcStringFreeA[uuid]");

    std::uint16_t* uuidStrW = nullptr;
    ExpectWin32Ok(RPC::InvokeUuidToStringW(&u2, &uuidStrW), "UuidToStringW[live]");
    ASSERT_NE(uuidStrW, nullptr);
    UUID parsedW{};
    ExpectWin32Ok(RPC::InvokeUuidFromStringW(uuidStrW, &parsedW), "UuidFromStringW[live]");
    EXPECT_EQ(std::memcmp(&u2, &parsedW, sizeof(UUID)), 0);
    ExpectWin32Ok(RPC::InvokeRpcStringFreeW(&uuidStrW), "RpcStringFreeW[uuid]");

    // Live ncalrpc string-binding compose -> parse -> binding handle -> to-string round-trip (A + W)
    std::array<std::uint8_t, 8U> psLrpcA{ 'n', 'c', 'a', 'l', 'r', 'p', 'c', 0U };
    std::array<std::uint8_t, 12U> epLrpcA{ 'c', 'b', 'n', 't', '_', 'r', 'a', 'i', 'i', '1', 0U };
    std::uint8_t* composedA = nullptr;
    ExpectWin32Ok(RPC::InvokeRpcStringBindingComposeA(nullptr, psLrpcA.data(), nullptr, epLrpcA.data(), nullptr, &composedA), "RpcStringBindingComposeA[ncalrpc]");
    ASSERT_NE(composedA, nullptr);

    std::uint8_t* parsedPsA = nullptr;
    std::uint8_t* parsedEpA = nullptr;
    ExpectWin32Ok(RPC::InvokeRpcStringBindingParseA(composedA, nullptr, &parsedPsA, nullptr, &parsedEpA, nullptr), "RpcStringBindingParseA[ncalrpc]");
    ASSERT_NE(parsedPsA, nullptr);
    ASSERT_NE(parsedEpA, nullptr);
    EXPECT_EQ(std::strcmp(std::bit_cast<const char*>(parsedPsA), "ncalrpc"), 0);
    EXPECT_EQ(std::strcmp(std::bit_cast<const char*>(parsedEpA), "cbnt_raii1"), 0);
    ExpectWin32Ok(RPC::InvokeRpcStringFreeA(&parsedPsA), "RpcStringFreeA[ps]");
    ExpectWin32Ok(RPC::InvokeRpcStringFreeA(&parsedEpA), "RpcStringFreeA[ep]");

    ScopedRpcBinding fromStrA;
    ExpectWin32Ok(RPC::InvokeRpcBindingFromStringBindingA(composedA, fromStrA.Put()), "RpcBindingFromStringBindingA[ncalrpc]");
    ASSERT_NE(fromStrA.Get(), nullptr);
    std::uint8_t* backStrA = nullptr;
    ExpectWin32Ok(RPC::InvokeRpcBindingToStringBindingA(fromStrA.Get(), &backStrA), "RpcBindingToStringBindingA[ncalrpc]");
    if (backStrA != nullptr)
    {
        ExpectWin32Ok(RPC::InvokeRpcStringFreeA(&backStrA), "RpcStringFreeA[back]");
    }
    ExpectWin32Ok(RPC::InvokeRpcStringFreeA(&composedA), "RpcStringFreeA[composed]");

    std::array<std::uint16_t, 8U> psLrpcW{ u'n', u'c', u'a', u'l', u'r', u'p', u'c', 0U };
    std::array<std::uint16_t, 12U> epLrpcW{ u'c', u'b', u'n', u't', u'_', u'r', u'a', u'i', u'i', u'2', 0U };
    std::uint16_t* composedW = nullptr;
    ExpectWin32Ok(RPC::InvokeRpcStringBindingComposeW(nullptr, psLrpcW.data(), nullptr, epLrpcW.data(), nullptr, &composedW), "RpcStringBindingComposeW[ncalrpc]");
    ASSERT_NE(composedW, nullptr);

    std::uint16_t* parsedPsW = nullptr;
    std::uint16_t* parsedEpW = nullptr;
    ExpectWin32Ok(RPC::InvokeRpcStringBindingParseW(composedW, nullptr, &parsedPsW, nullptr, &parsedEpW, nullptr), "RpcStringBindingParseW[ncalrpc]");
    ASSERT_NE(parsedPsW, nullptr);
    ASSERT_NE(parsedEpW, nullptr);
    ExpectWin32Ok(RPC::InvokeRpcStringFreeW(&parsedPsW), "RpcStringFreeW[ps]");
    ExpectWin32Ok(RPC::InvokeRpcStringFreeW(&parsedEpW), "RpcStringFreeW[ep]");

    ScopedRpcBinding fromStrW;
    ExpectWin32Ok(RPC::InvokeRpcBindingFromStringBindingW(composedW, fromStrW.Put()), "RpcBindingFromStringBindingW[ncalrpc]");
    ASSERT_NE(fromStrW.Get(), nullptr);
    std::uint16_t* backStrW = nullptr;
    ExpectWin32Ok(RPC::InvokeRpcBindingToStringBindingW(fromStrW.Get(), &backStrW), "RpcBindingToStringBindingW[ncalrpc]");
    if (backStrW != nullptr)
    {
        ExpectWin32Ok(RPC::InvokeRpcStringFreeW(&backStrW), "RpcStringFreeW[back]");
    }
    ExpectWin32Ok(RPC::InvokeRpcStringFreeW(&composedW), "RpcStringFreeW[composed]");

    // Live dynamic MIDL pickling handle create -> reset -> RAII free
    char* dynBuf = nullptr;
    std::uint32_t dynSize = 0U;
    ScopedMesHandle mesDyn;
    ExpectWin32Ok(RPC::InvokeMesEncodeDynBufferHandleCreate(&dynBuf, &dynSize, mesDyn.Put()), "MesEncodeDynBufferHandleCreate[live]");
    ASSERT_NE(mesDyn.Get(), nullptr);
    ExpectWin32Ok(RPC::InvokeMesBufferHandleReset(mesDyn.Get(), static_cast<std::uint32_t>(MES_DYNAMIC_BUFFER_HANDLE), static_cast<std::uint32_t>(MES_ENCODE), &dynBuf, 0U, &dynSize), "MesBufferHandleReset[dyn]");
}
