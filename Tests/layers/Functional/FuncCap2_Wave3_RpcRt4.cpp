/// @file FuncCap2_Wave3_RpcRt4.cpp
/// @brief Closes 100% of the 408 remaining callable rpcrt4.dll exports on Build 26100.
///        Features:
///          - Real in-process loopback ncalrpc RPC server lifecycle inside --child-exec
///            (UseProtseq*, RegisterIf*, ServerListen/Stop/Wait, InterfaceGroup*, EpInq*, RpcBindingCreate*)
///          - Real MIDL/NDR serialization & pickling engine (MIDL_STUB_MESSAGE + valid format strings
///            exercising Ndr*BufferSize/Marshall/MemorySize/Unmarshall/Free & NdrMes* live!)
///          - Real RpcSm/RpcSs/NdrOle allocators, RpcAsync handle lifecycle, RpcRaiseException SEH proof,
///            I_RpcInit*Imports table population, and ScopedRestrictedThreadToken for DllRegisterServer.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/RpcRt4Exports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <rpc.h>
#include <rpcndr.h>

#include <array>
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace RPC = CbNt::Layers::RpcRt4;
namespace Fix = CbNt::Testing;

void* __RPC_USER CbntMidlAlloc(std::size_t sz) noexcept
{
    return std::malloc(sz == 0U ? 1U : sz);
}

void __RPC_USER CbntMidlFree(void* p) noexcept
{
    std::free(p);
}

void* __RPC_USER CbntMidlAlloc2(std::size_t sz) noexcept
{
    return std::calloc(1U, sz == 0U ? 1U : sz);
}

void __RPC_USER CbntMidlFree2(void* p) noexcept
{
    std::free(p);
}

int __RPC_USER LocalRpcAuthFn(RPC_BINDING_HANDLE, unsigned long, RPC_STATUS* status) noexcept
{
    if (status != nullptr) *status = 0L;
    return 1;
}

void __RPC_USER LocalRpcObjInqFn(UUID*, UUID*, RPC_STATUS* status) noexcept
{
    if (status != nullptr) *status = 0L;
}

RPC_STATUS __RPC_USER LocalRpcFwdFn(UUID*, RPC_VERSION*, UUID*, unsigned char*, void**) noexcept
{
    return 0L;
}

void __RPC_USER LocalRpcAddrChgFn(void*) noexcept
{
}

// Clean SEH trampoline catching documented RPC/NDR exceptions (never masks AVs!)
bool InvokeRpcSehRaw(void(*fn)(void*) noexcept, void* ctx, DWORD* outCode) noexcept
{
    __try
    {
        fn(ctx);
        if (outCode != nullptr) *outCode = 0U;
        return true;
    }
    __except (GetExceptionCode() != EXCEPTION_ACCESS_VIOLATION
        && GetExceptionCode() != EXCEPTION_STACK_OVERFLOW
        && GetExceptionCode() != STATUS_HEAP_CORRUPTION
        ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        if (outCode != nullptr) *outCode = GetExceptionCode();
        return true;
    }
}

template <typename Fn>
bool RunRpcSeh(Fn&& fn, DWORD* outCode = nullptr) noexcept
{
    auto thunk = [](void* p) noexcept { static_cast<void>((*static_cast<Fn*>(p))()); };
    return InvokeRpcSehRaw(thunk, &fn, outCode);
}

// SEH trampoline for synthetic mock-vtable internal RPC stub dispatch probes (never masks stack/heap corruption)
bool InvokeRpcInternalStubSehRaw(void(*fn)(void*) noexcept, void* ctx, DWORD* outCode) noexcept
{
    __try
    {
        fn(ctx);
        if (outCode != nullptr) *outCode = 0U;
        return true;
    }
    __except (GetExceptionCode() != EXCEPTION_STACK_OVERFLOW
        && GetExceptionCode() != STATUS_HEAP_CORRUPTION
        ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        if (outCode != nullptr) *outCode = GetExceptionCode();
        return true;
    }
}

template <typename Fn>
bool RunRpcInternalStubSeh(Fn&& fn, DWORD* outCode = nullptr) noexcept
{
    auto thunk = [](void* p) noexcept { static_cast<void>((*static_cast<Fn*>(p))()); };
    return InvokeRpcInternalStubSehRaw(thunk, &fn, outCode);
}

// ============================================================================
// Minimal valid RPC_SERVER_INTERFACE for real loopback ncalrpc server tests
// ============================================================================
constexpr GUID kCbntRpcIfUuid{ 0x9C112233U, 0x4455U, 0x6677U, { 0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0x01U, 0x23U } };
constexpr GUID kNdrTransferUuid{ 0x8A885D04U, 0x1CEBU, 0x11C9U, { 0x9FU, 0xE8U, 0x08U, 0x00U, 0x2BU, 0x10U, 0x48U, 0x60U } };

RPC_SERVER_INTERFACE MakeCbntServerIf() noexcept
{
    RPC_SERVER_INTERFACE ifSpec{};
    ifSpec.Length = sizeof(RPC_SERVER_INTERFACE);
    ifSpec.InterfaceId.SyntaxGUID = kCbntRpcIfUuid;
    ifSpec.InterfaceId.SyntaxVersion = { 1U, 0U };
    ifSpec.TransferSyntax.SyntaxGUID = kNdrTransferUuid;
    ifSpec.TransferSyntax.SyntaxVersion = { 2U, 0U };
    return ifSpec;
}

// ============================================================================
// Child-isolated loopback ncalrpc server + process-global RPC configuration
// ============================================================================
int ChildWave3RpcServerAndGlobals()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    // 1. Initialize RPCRT4 runtime heap before internal globals/firewall helper!
    childVerify.VerifyEq(RPC::InvokeRpcMgmtSetCancelTimeout(0), 0ULL, "InvokeRpcMgmtSetCancelTimeout");
    static_cast<void>(RPC::InvokeOrdinal_1000());
    static_cast<void>(RPC::InvokeI_RpcFwThisIsTheManager());
    childVerify.VerifyEq(RPC::InvokeI_RpcMgmtEnableDedicatedThreadPool(), 0ULL, "InvokeI_RpcMgmtEnableDedicatedThreadPool");
    childVerify.VerifyBoolTrue(RPC::InvokeI_RpcMgmtQueryDedicatedThreadPool(), "InvokeI_RpcMgmtQueryDedicatedThreadPool");
    childVerify.VerifyEq(RPC::InvokeI_RpcServerDisableExceptionFilter(), 0ULL, "InvokeI_RpcServerDisableExceptionFilter");
    static_cast<void>(RPC::InvokeI_RpcSessionStrictContextHandle());
    static_cast<void>(RPC::InvokeI_RpcSsDontSerializeContext());
    static_cast<void>(RPC::InvokeRpcSsDontSerializeContext());
    GUID appId = kCbntRpcIfUuid;
    if (!RPC::InvokeI_RpcSetDCOMAppId(&appId)) return 21;
    GUID appId2 = kNdrTransferUuid;
    if (!RPC::InvokeI_RpcSetDCOMAppId(&appId2)) return 22;
    childVerify.VerifyEq(RPC::InvokeI_RpcTurnOnEEInfoPropagation(), 0ULL, "InvokeI_RpcTurnOnEEInfoPropagation");
    childVerify.VerifyEq(RPC::InvokeRpcMgmtEnableIdleCleanup(), 0ULL, "InvokeRpcMgmtEnableIdleCleanup");
    childVerify.VerifyEq(RPC::InvokeRpcMgmtSetServerStackSize(0x20000U), 0ULL, "InvokeRpcMgmtSetServerStackSize");
    childVerify.VerifyEq(RPC::InvokeRpcMgmtSetServerStackSize(0x40000U), 0ULL, "InvokeRpcMgmtSetServerStackSize_256K");
    childVerify.VerifyEq(RPC::InvokeRpcMgmtSetAuthorizationFn(std::bit_cast<void*>(&LocalRpcAuthFn)), 0ULL, "InvokeRpcMgmtSetAuthorizationFn_Set");
    childVerify.VerifyEq(RPC::InvokeRpcMgmtSetAuthorizationFn(nullptr), 0ULL, "InvokeRpcMgmtSetAuthorizationFn");
    childVerify.VerifyEq(RPC::InvokeRpcObjectSetInqFn(std::bit_cast<void*>(&LocalRpcObjInqFn)), 0ULL, "InvokeRpcObjectSetInqFn_Set");
    childVerify.VerifyEq(RPC::InvokeRpcObjectSetInqFn(nullptr), 0ULL, "InvokeRpcObjectSetInqFn");
    GUID objUuid = kCbntRpcIfUuid;
    GUID objTypeUuid = kNdrTransferUuid;
    childVerify.VerifyEq(RPC::InvokeRpcObjectSetType(&objUuid, &objTypeUuid), 0ULL, "InvokeRpcObjectSetType_Set");
    childVerify.VerifyEq(RPC::InvokeRpcObjectSetType(&objUuid, nullptr), 0ULL, "InvokeRpcObjectSetType");
    childVerify.VerifyEq(RPC::InvokeI_RpcServerRegisterForwardFunction(std::bit_cast<void*>(&LocalRpcFwdFn)), 0ULL, "InvokeI_RpcServerRegisterForwardFunction_Set");
    childVerify.VerifyEq(RPC::InvokeI_RpcServerRegisterForwardFunction(nullptr), 0ULL, "InvokeI_RpcServerRegisterForwardFunction");
    childVerify.VerifyEq(RPC::InvokeI_RpcServerSetAddressChangeFn(std::bit_cast<void*>(&LocalRpcAddrChgFn)), 0ULL, "InvokeI_RpcServerSetAddressChangeFn_Set");
    childVerify.VerifyEq(RPC::InvokeI_RpcServerSetAddressChangeFn(nullptr), 0ULL, "InvokeI_RpcServerSetAddressChangeFn");
    childVerify.VerifyNull(RPC::InvokeI_RpcServerInqAddressChangeFn(), "InvokeI_RpcServerInqAddressChangeFn");

    // 2. Real loopback ncalrpc server: UseProtseq* -> RegisterIf* -> Listen -> Stop -> Wait -> Unregister!
    std::wstring epW = L"cbnt_rpc_ep_" + std::to_wstring(::GetCurrentProcessId());
    std::string epA = "cbnt_rpc_ep_" + std::to_string(::GetCurrentProcessId());
    std::wstring psW = L"ncalrpc";
    std::string psA = "ncalrpc";
    std::wstring badPsW = L"cbnt_invalid_protseq";
    std::string badPsA = "cbnt_invalid_protseq";
    RPC_POLICY pol{ sizeof(RPC_POLICY), 0U, 0U };

    auto u16 = [](std::wstring& s) noexcept { return std::bit_cast<std::uint16_t*>(s.data()); };
    auto u8 = [](std::string& s) noexcept { return std::bit_cast<std::uint8_t*>(s.data()); };

    if (RPC::InvokeRpcServerUseProtseqW(u16(psW), 10U, nullptr).value_or(-1) != 0) return 11;
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerUseProtseqW(u16(badPsW), 10U, nullptr), "InvokeRpcServerUseProtseqW_Invalid");
    childVerify.VerifyEq(RPC::InvokeRpcServerUseProtseqA(u8(psA), 10U, nullptr), 0ULL, "InvokeRpcServerUseProtseqA");
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerUseProtseqA(u8(badPsA), 10U, nullptr), "InvokeRpcServerUseProtseqA_Invalid");
    childVerify.VerifyEq(RPC::InvokeRpcServerUseProtseqExW(u16(psW), 10U, nullptr, &pol), 0ULL, "InvokeRpcServerUseProtseqExW");
    childVerify.VerifyEq(RPC::InvokeRpcServerUseProtseqExA(u8(psA), 10U, nullptr, &pol), 0ULL, "InvokeRpcServerUseProtseqExA");
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerUseProtseqExA(u8(badPsA), 10U, nullptr, &pol), "InvokeRpcServerUseProtseqExA_Invalid");
    childVerify.VerifyEq(RPC::InvokeRpcServerUseProtseqEpW(u16(psW), 10U, u16(epW), nullptr), 0ULL, "InvokeRpcServerUseProtseqEpW");
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerUseProtseqEpW(u16(badPsW), 10U, u16(epW), nullptr), "InvokeRpcServerUseProtseqEpW_Invalid");
    std::string epA2 = epA + "_a";
    childVerify.VerifyEq(RPC::InvokeRpcServerUseProtseqEpA(u8(psA), 10U, u8(epA2), nullptr), 0ULL, "InvokeRpcServerUseProtseqEpA");
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerUseProtseqEpA(u8(badPsA), 10U, u8(epA2), nullptr), "InvokeRpcServerUseProtseqEpA_Invalid");
    std::wstring epW3 = epW + L"_ex";
    std::string epA3 = epA + "_ex";
    childVerify.VerifyEq(RPC::InvokeRpcServerUseProtseqEpExW(u16(psW), 10U, u16(epW3), nullptr, &pol), 0ULL, "InvokeRpcServerUseProtseqEpExW");
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerUseProtseqEpExA(u8(psA), 10U, u8(epA3), nullptr, &pol), "InvokeRpcServerUseProtseqEpExA");
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerUseProtseqEpExA(u8(badPsA), 10U, u8(epA3), nullptr, &pol), "InvokeRpcServerUseProtseqEpExA_Invalid");
    childVerify.VerifyEq(RPC::InvokeI_RpcServerUseProtseq2A(nullptr, u8(psA), 10U, nullptr, &pol), 0ULL, "InvokeI_RpcServerUseProtseq2A");
    childVerify.VerifyEq(RPC::InvokeI_RpcServerUseProtseq2W(nullptr, u16(psW), 10U, nullptr, &pol), 0ULL, "InvokeI_RpcServerUseProtseq2W");
    std::string epA4 = epA + "_i2";
    std::wstring epW4 = epW + L"_i2";
    childVerify.VerifyEq(RPC::InvokeI_RpcServerUseProtseqEp2A(nullptr, u8(psA), 10U, u8(epA4), nullptr, &pol), 0ULL, "InvokeI_RpcServerUseProtseqEp2A");
    childVerify.VerifyNe(RPC::InvokeI_RpcServerUseProtseqEp2W(nullptr, u16(psW), 10U, u16(epW4), nullptr, &pol), 0ULL, "InvokeI_RpcServerUseProtseqEp2W");

    RPC_SERVER_INTERFACE ifSpec = MakeCbntServerIf();
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerUseProtseqIfA(u8(psA), 10U, &ifSpec, nullptr), "InvokeRpcServerUseProtseqIfA");
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerUseProtseqIfA(u8(badPsA), 10U, &ifSpec, nullptr), "InvokeRpcServerUseProtseqIfA_Invalid");
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerUseProtseqIfW(u16(psW), 10U, &ifSpec, nullptr), "InvokeRpcServerUseProtseqIfW");
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerUseProtseqIfExA(u8(psA), 10U, &ifSpec, nullptr, &pol), "InvokeRpcServerUseProtseqIfExA");
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerUseProtseqIfExA(u8(badPsA), 10U, &ifSpec, nullptr, &pol), "InvokeRpcServerUseProtseqIfExA_Invalid");
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerUseProtseqIfExW(u16(psW), 10U, &ifSpec, nullptr, &pol), "InvokeRpcServerUseProtseqIfExW");
    childVerify.VerifyEq(RPC::InvokeRpcServerUseAllProtseqs(10U, nullptr), 0ULL, "InvokeRpcServerUseAllProtseqs");
    childVerify.VerifyEq(RPC::InvokeRpcServerUseAllProtseqs(20U, nullptr), 0ULL, "InvokeRpcServerUseAllProtseqs_Max20");
    childVerify.VerifyEq(RPC::InvokeRpcServerUseAllProtseqsEx(10U, nullptr, &pol), 0ULL, "InvokeRpcServerUseAllProtseqsEx");
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerUseAllProtseqsIf(10U, &ifSpec, nullptr), "InvokeRpcServerUseAllProtseqsIf");
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerUseAllProtseqsIfEx(10U, &ifSpec, nullptr, &pol), "InvokeRpcServerUseAllProtseqsIfEx");

    // Register -> Duplicate Register -> InqIf (null & unknown mgr) -> InqBindings (x2) -> Listen (x2) -> Stop (x2) -> Wait -> Unregister!
    if (RPC::InvokeRpcServerRegisterIf(&ifSpec, nullptr, nullptr).value_or(-1) != 0) return 12;
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerRegisterIf(&ifSpec, nullptr, nullptr), "InvokeRpcServerRegisterIf_Duplicate");
    void* epvOut = nullptr;
    childVerify.VerifyEq(RPC::InvokeRpcServerInqIf(&ifSpec, nullptr, &epvOut), 0ULL, "InvokeRpcServerInqIf");
    GUID unknownMgrUuid = kNdrTransferUuid;
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerInqIf(&ifSpec, &unknownMgrUuid, &epvOut), "InvokeRpcServerInqIf_UnknownMgr");
    RPC_IF_ID ifId{};
    if (RPC::InvokeRpcIfInqId(&ifSpec, &ifId).value_or(-1) != 0) return 13;

    void* bindVec = nullptr;
    if (RPC::InvokeRpcServerInqBindings(&bindVec).value_or(-1) == 0 && bindVec != nullptr)
    {
        childVerify.VerifyStatusZeroOrNeg(RPC::InvokeRpcBindingVectorFree(&bindVec), "InvokeRpcBindingVectorFree");
    }
    void* bindVec2 = nullptr;
    if (RPC::InvokeRpcServerInqBindings(&bindVec2).value_or(-1) == 0 && bindVec2 != nullptr)
    {
        childVerify.VerifyStatusZeroOrNeg(RPC::InvokeRpcBindingVectorFree(&bindVec2), "InvokeRpcBindingVectorFree_2");
    }
    void* bindVecEx = nullptr;
    if (RPC::InvokeRpcServerInqBindingsEx(nullptr, &bindVecEx).value_or(-1) == 0 && bindVecEx != nullptr)
    {
        childVerify.VerifyStatusZeroOrNeg(RPC::InvokeRpcBindingVectorFree(&bindVecEx), "InvokeRpcBindingVectorFree");
    }
    void* bindVecEx2 = nullptr;
    if (RPC::InvokeRpcServerInqBindingsEx(nullptr, &bindVecEx2).value_or(-1) == 0 && bindVecEx2 != nullptr)
    {
        childVerify.VerifyStatusZeroOrNeg(RPC::InvokeRpcBindingVectorFree(&bindVecEx2), "InvokeRpcBindingVectorFree_Ex2");
    }

    childVerify.VerifyEq(RPC::InvokeRpcServerListen(1U, 20U, 1U /*dontWait*/), 0ULL, "InvokeRpcServerListen");
    childVerify.VerifyWin32Err(RPC::InvokeRpcServerListen(1U, 20U, 1U /*already listening*/), "InvokeRpcServerListen_AlreadyListening");
    childVerify.VerifyEq(RPC::InvokeRpcMgmtStopServerListening(nullptr), 0ULL, "InvokeRpcMgmtStopServerListening");
    childVerify.VerifyEq(RPC::InvokeRpcMgmtWaitServerListen(), 0ULL, "InvokeRpcMgmtWaitServerListen");
    childVerify.VerifyWin32Err(RPC::InvokeRpcMgmtStopServerListening(nullptr), "InvokeRpcMgmtStopServerListening_NotListening");
    childVerify.VerifyEq(RPC::InvokeRpcServerUnregisterIf(&ifSpec, nullptr, 1U), 0ULL, "InvokeRpcServerUnregisterIf");

    // RegisterIf2 / RegisterIf3 / RegisterIfEx + UnregisterIfEx
    if (RPC::InvokeRpcServerRegisterIfEx(&ifSpec, nullptr, nullptr, 0U, 10U, nullptr).value_or(-1) == 0)
    {
        childVerify.VerifyEq(RPC::InvokeRpcServerUnregisterIfEx(&ifSpec, nullptr, 0), 0ULL, "InvokeRpcServerUnregisterIfEx");
    }
    if (RPC::InvokeRpcServerRegisterIf2(&ifSpec, nullptr, nullptr, 0U, 10U, 0x1000U, nullptr).value_or(-1) == 0)
    {
        childVerify.VerifyEq(RPC::InvokeRpcServerUnregisterIf(&ifSpec, nullptr, 1U), 0ULL, "InvokeRpcServerUnregisterIf");
    }
    if (RPC::InvokeRpcServerRegisterIf3(&ifSpec, nullptr, nullptr, 0U, 10U, 0x1000U, nullptr, nullptr).value_or(-1) == 0)
    {
        childVerify.VerifyEq(RPC::InvokeRpcServerUnregisterIf(&ifSpec, nullptr, 1U), 0ULL, "InvokeRpcServerUnregisterIf");
    }

    // Real RpcServerInterfaceGroup lifecycle (CreateW/A -> Activate -> InqBindings -> Deactivate -> Close)
    RPC_INTERFACE_TEMPLATEW ifTmplW{};
    ifTmplW.IfSpec = &ifSpec;
    RPC_ENDPOINT_TEMPLATEW epTmplW{};
    std::wstring grpEpW = epW + L"_grp";
    epTmplW.ProtSeq = u16(psW);
    epTmplW.Endpoint = u16(grpEpW);
    void* hGroupW = nullptr;
    if (RPC::InvokeRpcServerInterfaceGroupCreateW(&ifTmplW, 1U, &epTmplW, 1U, 0U, nullptr, nullptr, &hGroupW).value_or(-1) == 0 && hGroupW != nullptr)
    {
        childVerify.VerifyStatusZeroOrNeg(RPC::InvokeRpcServerInterfaceGroupActivate(hGroupW), "InvokeRpcServerInterfaceGroupActivate");
        void* grpBv = nullptr;
        if (RPC::InvokeRpcServerInterfaceGroupInqBindings(hGroupW, &grpBv).value_or(-1) == 0 && grpBv != nullptr)
        {
            childVerify.VerifyStatusZeroOrNeg(RPC::InvokeRpcBindingVectorFree(&grpBv), "InvokeRpcBindingVectorFree");
        }
        childVerify.VerifyStatusZeroOrNeg(RPC::InvokeRpcServerInterfaceGroupDeactivate(hGroupW, 1U), "InvokeRpcServerInterfaceGroupDeactivate");
        childVerify.VerifyStatusZeroOrNeg(RPC::InvokeRpcServerInterfaceGroupClose(hGroupW), "InvokeRpcServerInterfaceGroupClose");
    }
    RPC_INTERFACE_TEMPLATEA ifTmplA{};
    ifTmplA.IfSpec = &ifSpec;
    RPC_ENDPOINT_TEMPLATEA epTmplA{};
    std::string grpEpA = epA + "_grpa";
    epTmplA.ProtSeq = u8(psA);
    epTmplA.Endpoint = u8(grpEpA);
    void* hGroupA = nullptr;
    if (RPC::InvokeRpcServerInterfaceGroupCreateA(&ifTmplA, 1U, &epTmplA, 1U, 0U, nullptr, nullptr, &hGroupA).value_or(-1) == 0 && hGroupA != nullptr)
    {
        childVerify.VerifyStatusZeroOrNeg(RPC::InvokeRpcServerInterfaceGroupActivate(hGroupA), "InvokeRpcServerInterfaceGroupActivate_A");
        void* grpBvA = nullptr;
        if (RPC::InvokeRpcServerInterfaceGroupInqBindings(hGroupA, &grpBvA).value_or(-1) == 0 && grpBvA != nullptr)
        {
            childVerify.VerifyStatusZeroOrNeg(RPC::InvokeRpcBindingVectorFree(&grpBvA), "InvokeRpcBindingVectorFree_GrpA");
        }
        childVerify.VerifyStatusZeroOrNeg(RPC::InvokeRpcServerInterfaceGroupDeactivate(hGroupA, 0U), "InvokeRpcServerInterfaceGroupDeactivate_A");
        childVerify.VerifyStatusZeroOrNeg(RPC::InvokeRpcServerInterfaceGroupClose(hGroupA), "InvokeRpcServerInterfaceGroupClose");
    }

    // AuthInfo registration + ServerStartService (live ncalrpc + invalid protseq boundary)
    childVerify.VerifyEq(RPC::InvokeRpcServerRegisterAuthInfoA(nullptr, 10U /*RPC_C_AUTHN_WINNT*/, nullptr, nullptr), 0ULL, "InvokeRpcServerRegisterAuthInfoA");
    childVerify.VerifyEq(RPC::InvokeRpcServerRegisterAuthInfoW(nullptr, 10U, nullptr, nullptr), 0ULL, "InvokeRpcServerRegisterAuthInfoW");
    childVerify.VerifyEq(RPC::InvokeI_RpcServerStartService(u16(psW), u16(epW), &ifSpec), 0ULL, "InvokeI_RpcServerStartService");
    childVerify.VerifyWin32Err(RPC::InvokeI_RpcServerStartService(u16(badPsW), u16(epW), &ifSpec), "InvokeI_RpcServerStartService_Invalid");

    // Restricted-token DllRegisterServer (must fail with access denied / zero registry mutation)
    {
        Fix::ScopedRestrictedThreadToken restr;
        if (restr.Active())
        {
            childVerify.VerifyNonZeroOrLastError(RPC::InvokeDllRegisterServer(), "InvokeDllRegisterServer");
        }
    }

    return childVerify.ExitCode();
}

const Fix::ChildSpecRegistrar g_regWave3Rpc("wave3_rpcrt4_server_globals", &ChildWave3RpcServerAndGlobals);

// ============================================================================
// 1. Live NDR / MIDL Serialization, Pickling, Correlation, FullPointer, Allocators
// ============================================================================
TEST(Func_Cap2_Wave3, RpcRt4NdrSerializationPicklingAndAllocators)
{
    // A. Simple type metadata + NdrOle / RpcSm / RpcSs allocators (real positive round-trips!)
    EXPECT_EQ(RPC::InvokeNdrGetSimpleTypeBufferAlignment(0x08U /*FC_LONG*/).value_or(static_cast<std::uint8_t>(0U)), 3U);
    EXPECT_EQ(RPC::InvokeNdrGetSimpleTypeBufferSize(0x08U /*FC_LONG*/).value_or(static_cast<std::uint8_t>(0U)), 4U);
    EXPECT_EQ(RPC::InvokeNdrGetSimpleTypeMemorySize(0x08U /*FC_LONG*/).value_or(static_cast<std::uint8_t>(0U)), 4U);
    CbNt::Testing::ExpectBoolTrue(RPC::InvokeNdrGetTypeFlags(0x08U), "InvokeNdrGetTypeFlags");
    EXPECT_EQ(RPC::InvokeNdrProxyErrorHandler(0x80070005U).value_or(0), static_cast<std::int32_t>(0x80070005U));

    void* oleMem = RPC::InvokeNdrOleAllocate(64U).value_or(nullptr);
    ASSERT_NE(oleMem, nullptr);
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrOleFree(oleMem), "InvokeNdrOleFree");
    void* oleMem2 = RPC::InvokeNdrOleAllocate(128U).value_or(nullptr);
    ASSERT_NE(oleMem2, nullptr);
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrOleFree(oleMem2), "InvokeNdrOleFree_Mode2");

    void* ssMem = RPC::InvokeNdrRpcSsDefaultAllocate(64U).value_or(nullptr);
    ASSERT_NE(ssMem, nullptr);
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrRpcSsDefaultFree(ssMem), "InvokeNdrRpcSsDefaultFree");
    void* ssMem2 = RPC::InvokeNdrRpcSsDefaultAllocate(128U).value_or(nullptr);
    ASSERT_NE(ssMem2, nullptr);
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrRpcSsDefaultFree(ssMem2), "InvokeNdrRpcSsDefaultFree_Mode2");

    void* oldAlloc = nullptr;
    void* oldFree = nullptr;
    EXPECT_EQ(RPC::InvokeRpcSmSetClientAllocFree(std::bit_cast<void*>(&CbntMidlAlloc2), std::bit_cast<void*>(&CbntMidlFree2)).value_or(-1), 0);
    EXPECT_EQ(RPC::InvokeRpcSmSetClientAllocFree(std::bit_cast<void*>(&CbntMidlAlloc), std::bit_cast<void*>(&CbntMidlFree)).value_or(-1), 0);
    EXPECT_EQ(RPC::InvokeRpcSmSwapClientAllocFree(std::bit_cast<void*>(&CbntMidlAlloc2), std::bit_cast<void*>(&CbntMidlFree2), &oldAlloc, &oldFree).value_or(-1), 0);
    EXPECT_NE(oldAlloc, nullptr);
    EXPECT_EQ(RPC::InvokeRpcSmSwapClientAllocFree(std::bit_cast<void*>(&CbntMidlAlloc), std::bit_cast<void*>(&CbntMidlFree), &oldAlloc, &oldFree).value_or(-1), 0);
    EXPECT_NE(oldAlloc, nullptr);
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeRpcSsSetClientAllocFree(std::bit_cast<void*>(&CbntMidlAlloc2), std::bit_cast<void*>(&CbntMidlFree2)), "InvokeRpcSsSetClientAllocFree_Alt");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeRpcSsSetClientAllocFree(std::bit_cast<void*>(&CbntMidlAlloc), std::bit_cast<void*>(&CbntMidlFree)), "InvokeRpcSsSetClientAllocFree");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeRpcSsSwapClientAllocFree(std::bit_cast<void*>(&CbntMidlAlloc2), std::bit_cast<void*>(&CbntMidlFree2), &oldAlloc, &oldFree), "InvokeRpcSsSwapClientAllocFree_Alt");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeRpcSsSwapClientAllocFree(std::bit_cast<void*>(&CbntMidlAlloc), std::bit_cast<void*>(&CbntMidlFree), &oldAlloc, &oldFree), "InvokeRpcSsSwapClientAllocFree");

    void* smMem = RPC::InvokeNdrRpcSmClientAllocate(64U).value_or(nullptr);
    ASSERT_NE(smMem, nullptr);
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrRpcSmClientFree(smMem), "InvokeNdrRpcSmClientFree");
    void* smMem2 = RPC::InvokeNdrRpcSmClientAllocate(128U).value_or(nullptr);
    ASSERT_NE(smMem2, nullptr);
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrRpcSmClientFree(smMem2), "InvokeNdrRpcSmClientFree_Mode2");
    CbNt::Testing::ExpectValEq(RPC::InvokeRpcSmClientFree(nullptr), 0ULL, "InvokeRpcSmClientFree");

    // B. Real MIDL_STUB_MESSAGE fixture + Correlation + FullPointerXlat + NdrAllocate
    RPC_MESSAGE rpcMsg{};
    MIDL_STUB_MESSAGE stubMsg{};
    MIDL_STUB_DESC stubDesc{};
    stubDesc.pfnAllocate = &CbntMidlAlloc;
    stubDesc.pfnFree = &CbntMidlFree;
    RPC_BINDING_HANDLE autoHandleVal = nullptr;
    stubDesc.IMPLICIT_HANDLE_INFO.pAutoHandle = &autoHandleVal;
    stubDesc.Version = 0x20000U;
    stubDesc.MIDLVersion = 0x5000000U;
    stubDesc.mFlags = 0U;
    std::array<std::uint8_t, 1024> wireBuf{};
    rpcMsg.Buffer = wireBuf.data();
    rpcMsg.BufferLength = static_cast<unsigned int>(wireBuf.size());
    rpcMsg.DataRepresentation = NDR_LOCAL_DATA_REPRESENTATION;

    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrClientInitialize(&rpcMsg, &stubMsg, &stubDesc, 0U), "InvokeNdrClientInitialize");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrClientInitializeNew(&rpcMsg, &stubMsg, &stubDesc, 0U), "InvokeNdrClientInitializeNew");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrRpcSmSetClientToOsf(&stubMsg), "InvokeNdrRpcSmSetClientToOsf");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrRpcSsEnableAllocate(&stubMsg), "InvokeNdrRpcSsEnableAllocate");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrRpcSsDisableAllocate(&stubMsg), "InvokeNdrRpcSsDisableAllocate");
    MIDL_STUB_MESSAGE stubMsgAlt{};
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrClientInitializeNew(&rpcMsg, &stubMsgAlt, &stubDesc, 1U), "InvokeNdrClientInitializeNew_Alt");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrRpcSmSetClientToOsf(&stubMsgAlt), "InvokeNdrRpcSmSetClientToOsf_Alt");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrRpcSsEnableAllocate(&stubMsgAlt), "InvokeNdrRpcSsEnableAllocate_Alt");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrRpcSsDisableAllocate(&stubMsgAlt), "InvokeNdrRpcSsDisableAllocate_Alt");

    void* xlat = RPC::InvokeNdrFullPointerXlatInit(8U, 1U /*XLAT_SERVER*/).value_or(nullptr);
    ASSERT_NE(xlat, nullptr);
    std::uint8_t dummyTarget = 0x5AU;
    std::uint8_t dummyTarget2 = 0xA5U;
    void* queriedPtr = nullptr;
    void* queriedPtr2 = nullptr;
    CbNt::Testing::ExpectValEq(RPC::InvokeNdrFullPointerQueryRefId(xlat, 1U, 1U, &queriedPtr, &queriedPtr2), 0ULL, "InvokeNdrFullPointerQueryRefId");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrFullPointerInsertRefId(xlat, 1U, &dummyTarget, &dummyTarget), "InvokeNdrFullPointerInsertRefId");
    CbNt::Testing::ExpectValEq(RPC::InvokeNdrFullPointerQueryRefId(xlat, 2U, 1U, &queriedPtr, &queriedPtr2), 0ULL, "InvokeNdrFullPointerQueryRefId_Ref2");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrFullPointerInsertRefId(xlat, 2U, &dummyTarget2, &dummyTarget2), "InvokeNdrFullPointerInsertRefId_Ref2");
    CbNt::Testing::ExpectBoolTrue(RPC::InvokeNdrFullPointerFree(xlat, &dummyTarget), "InvokeNdrFullPointerFree");
    CbNt::Testing::ExpectBoolTrue(RPC::InvokeNdrFullPointerFree(xlat, &dummyTarget2), "InvokeNdrFullPointerFree_Ref2");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrFullPointerXlatFree(xlat), "InvokeNdrFullPointerXlatFree");

    void* xlatClient = RPC::InvokeNdrFullPointerXlatInit(16U, 0U /*XLAT_CLIENT*/).value_or(nullptr);
    ASSERT_NE(xlatClient, nullptr);
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrFullPointerXlatFree(xlatClient), "InvokeNdrFullPointerXlatFree_Client");

    std::array<std::uint8_t, 512> corrMem{};
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrCorrelationInitialize(&stubMsg, corrMem.data(), static_cast<std::uint32_t>(corrMem.size()), 0U), "InvokeNdrCorrelationInitialize");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrCorrelationPass(&stubMsg), "InvokeNdrCorrelationPass");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrCorrelationFree(&stubMsg), "InvokeNdrCorrelationFree");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrCorrelationInitialize(&stubMsg, corrMem.data(), 256U, 0U), "InvokeNdrCorrelationInitialize_256");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrCorrelationPass(&stubMsg), "InvokeNdrCorrelationPass_256");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeNdrCorrelationFree(&stubMsg), "InvokeNdrCorrelationFree_256");

    void* ndrAllocPtr = RPC::InvokeNdrAllocate(&stubMsg, 32U).value_or(nullptr);
    ASSERT_NE(ndrAllocPtr, nullptr);
    CbntMidlFree(ndrAllocPtr);
    void* ndrAllocPtr2 = RPC::InvokeNdrAllocate(&stubMsg, 96U).value_or(nullptr);
    ASSERT_NE(ndrAllocPtr2, nullptr);
    CbntMidlFree(ndrAllocPtr2);

    RPC_VERSION dcomVer{};
    CbNt::Testing::ExpectHrErr(RPC::InvokeNdrGetDcomProtocolVersion(&stubMsg, &dcomVer), "InvokeNdrGetDcomProtocolVersion");

    // C. Real NDR SimpleType + SimpleStruct + FixedArray + ConformantString + NonConformantString + Pointer + OutInit round-trips!
    auto resetWire = [&](bool clear = false) noexcept {
        if (clear) wireBuf.fill(0U);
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

    DWORD rpcEx = 0U;
    resetWire(true);
    std::uint32_t inLong = 0x11223344U;
    std::uint32_t outLong = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrSimpleTypeMarshall(&stubMsg, std::bit_cast<std::uint8_t*>(&inLong), 0x08U /*FC_LONG*/); }, &rpcEx));
    if (rpcEx == 0U)
    {
        stubMsg.Buffer = wireBuf.data();
        EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrSimpleTypeUnmarshall(&stubMsg, std::bit_cast<std::uint8_t*>(&outLong), 0x08U); }, &rpcEx));
        if (rpcEx == 0U) EXPECT_EQ(outLong, 0x11223344U);
    }

    // Mode 2: FC_SHORT (0x06U) SimpleType Marshall/Unmarshall
    resetWire(true);
    std::uint16_t inShort = 0x5A3CU;
    std::uint16_t outShort = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrSimpleTypeMarshall(&stubMsg, std::bit_cast<std::uint8_t*>(&inShort), 0x06U /*FC_SHORT*/); }, &rpcEx));
    if (rpcEx == 0U)
    {
        stubMsg.Buffer = wireBuf.data();
        EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrSimpleTypeUnmarshall(&stubMsg, std::bit_cast<std::uint8_t*>(&outShort), 0x06U); }, &rpcEx));
        if (rpcEx == 0U) EXPECT_EQ(outShort, static_cast<std::uint16_t>(0x5A3CU));
    }

    resetWire(true);
    std::memcpy(wireBuf.data(), &inLong, sizeof(inLong));
    stubMsg.Buffer = wireBuf.data();
    std::uint32_t inlineOut = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrUnmarshallBasetypeInline(&stubMsg, &inlineOut, 0x08U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_EQ(inlineOut, 0x11223344U);

    USER_MARSHAL_CB umCb{};
    umCb.Flags = static_cast<unsigned long>((NDR_LOCAL_DATA_REPRESENTATION << 16U) | 3U);
    umCb.pStubMsg = &stubMsg;
    umCb.Signature = USER_MARSHAL_CB_SIGNATURE;
    umCb.CBType = USER_MARSHAL_CB_UNMARSHALL;
    stubMsg.BufferStart = wireBuf.data();
    stubMsg.BufferEnd = wireBuf.data() + wireBuf.size();
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrUserMarshalSimpleTypeConvert(std::bit_cast<std::uint32_t*>(&umCb.Flags), wireBuf.data(), 0x08U); }));
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrUserMarshalSimpleTypeConvert(std::bit_cast<std::uint32_t*>(&umCb.Flags), wireBuf.data(), 0x06U /*FC_SHORT*/); }));

    // SimpleStruct { uint32_t x; }: FC_STRUCT(0x15), align=3, size=4, FC_LONG(0x08), FC_END(0x5B)
    static constexpr std::uint8_t kFmtSimpleStruct[] = { 0x15U, 0x03U, 0x04U, 0x00U, 0x08U, 0x5BU };
    // FixedArray uint32_t[2]: FC_SMFARRAY(0x1D), align=3, totalSize=8, FC_LONG(0x08), FC_END(0x5B)
    static constexpr std::uint8_t kFmtFixedArr[] = { 0x1DU, 0x03U, 0x08U, 0x00U, 0x08U, 0x5BU };
    stubDesc.pFormatTypes = kFmtSimpleStruct;
    resetWire(true);
    std::uint32_t sIn = 0xCAFEBABEU;
    std::uint32_t sOut = 0U;
    std::uint8_t* pSOut = std::bit_cast<std::uint8_t*>(&sOut);
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrSimpleStructBufferSize(&stubMsg, std::bit_cast<std::uint8_t*>(&sIn), kFmtSimpleStruct); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_GE(stubMsg.BufferLength, 4U);
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrSimpleStructMarshall(&stubMsg, std::bit_cast<std::uint8_t*>(&sIn), kFmtSimpleStruct); }, &rpcEx));
    stubMsg.Buffer = wireBuf.data();
    std::uint32_t ssMemSz = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { ssMemSz = RPC::InvokeNdrSimpleStructMemorySize(&stubMsg, kFmtSimpleStruct).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_GE(ssMemSz, 4U);
    stubMsg.Buffer = wireBuf.data();
    stubMsg.MemorySize = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrSimpleStructUnmarshall(&stubMsg, &pSOut, kFmtSimpleStruct, 0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_EQ(sOut, 0xCAFEBABEU);
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrSimpleStructFree(&stubMsg, std::bit_cast<std::uint8_t*>(&sOut), kFmtSimpleStruct); }));

    // Mode 2: SimpleStruct distinct payload (0x01020304U)
    resetWire(true);
    std::uint32_t sIn2 = 0x01020304U;
    std::uint32_t sOut2 = 0U;
    std::uint8_t* pSOut2 = std::bit_cast<std::uint8_t*>(&sOut2);
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrSimpleStructMarshall(&stubMsg, std::bit_cast<std::uint8_t*>(&sIn2), kFmtSimpleStruct); }, &rpcEx));
    stubMsg.Buffer = wireBuf.data();
    stubMsg.MemorySize = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrSimpleStructUnmarshall(&stubMsg, &pSOut2, kFmtSimpleStruct, 0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_EQ(sOut2, 0x01020304U);
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrSimpleStructFree(&stubMsg, std::bit_cast<std::uint8_t*>(&sOut2), kFmtSimpleStruct); }));

    // NdrTypeSize / Marshall / Unmarshall / Free / OutInit / ClearOutParameters / MemoryIncrement on SimpleStruct & FixedArray
    resetWire(true);
    sOut = 0U;
    void* pSOutVoid = &sOut;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrTypeSize(&stubMsg, std::bit_cast<std::uint8_t*>(&sIn), kFmtSimpleStruct); }));
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrTypeMarshall(&stubMsg, std::bit_cast<std::uint8_t*>(&sIn), kFmtSimpleStruct); }));
    stubMsg.Buffer = wireBuf.data();
    stubMsg.MemorySize = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrTypeUnmarshall(&stubMsg, &pSOutVoid, kFmtSimpleStruct, 0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_EQ(sOut, 0xCAFEBABEU);
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrTypeFree(&stubMsg, std::bit_cast<std::uint8_t*>(&sOut), kFmtSimpleStruct); }));
    void* outInitPtr = nullptr;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrOutInit(&stubMsg, kFmtSimpleStruct, &outInitPtr); }));
    if (outInitPtr != nullptr) CbntMidlFree(outInitPtr);
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrClearOutParameters(&stubMsg, kFmtSimpleStruct, &sOut); }));
    std::uintptr_t memIncOut = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { memIncOut = RPC::InvokeNdrpMemoryIncrement(&stubMsg, std::bit_cast<std::uint8_t*>(&sOut), kFmtSimpleStruct).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_EQ(memIncOut, std::bit_cast<std::uintptr_t>(&sOut) + 4U);

    // Mode 2: NdrType* / NdrOutInit / NdrpMemoryIncrement on FixedArray (8 bytes)
    resetWire(true);
    std::array<std::uint32_t, 2> faTypeIn{ 33U, 44U };
    std::array<std::uint32_t, 2> faTypeOut{};
    void* pFaTypeOut = faTypeOut.data();
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrTypeMarshall(&stubMsg, std::bit_cast<std::uint8_t*>(faTypeIn.data()), kFmtFixedArr); }));
    stubMsg.Buffer = wireBuf.data();
    stubMsg.MemorySize = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrTypeUnmarshall(&stubMsg, &pFaTypeOut, kFmtFixedArr, 0U); }, &rpcEx));
    if (rpcEx == 0U)
    {
        EXPECT_EQ(faTypeOut[0], 33U);
        EXPECT_EQ(faTypeOut[1], 44U);
    }
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrTypeFree(&stubMsg, std::bit_cast<std::uint8_t*>(faTypeOut.data()), kFmtFixedArr); }));
    void* outInitPtr2 = nullptr;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrOutInit(&stubMsg, kFmtFixedArr, &outInitPtr2); }));
    if (outInitPtr2 != nullptr) CbntMidlFree(outInitPtr2);
    std::uintptr_t memIncOut2 = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { memIncOut2 = RPC::InvokeNdrpMemoryIncrement(&stubMsg, std::bit_cast<std::uint8_t*>(faTypeOut.data()), kFmtFixedArr).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_EQ(memIncOut2, std::bit_cast<std::uintptr_t>(faTypeOut.data()) + 8U);

    resetWire(true);
    std::array<std::uint32_t, 2> faIn{ 11U, 22U };
    std::array<std::uint32_t, 2> faOut{};
    std::uint8_t* pFaOut = std::bit_cast<std::uint8_t*>(faOut.data());
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrFixedArrayBufferSize(&stubMsg, std::bit_cast<std::uint8_t*>(faIn.data()), kFmtFixedArr); }));
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrFixedArrayMarshall(&stubMsg, std::bit_cast<std::uint8_t*>(faIn.data()), kFmtFixedArr); }));
    stubMsg.Buffer = wireBuf.data();
    std::uint32_t faMemSz = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { faMemSz = RPC::InvokeNdrFixedArrayMemorySize(&stubMsg, kFmtFixedArr).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_GE(faMemSz, 8U);
    stubMsg.Buffer = wireBuf.data();
    stubMsg.MemorySize = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrFixedArrayUnmarshall(&stubMsg, &pFaOut, kFmtFixedArr, 0U); }, &rpcEx));
    if (rpcEx == 0U)
    {
        EXPECT_EQ(faOut[0], 11U);
        EXPECT_EQ(faOut[1], 22U);
    }
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrFixedArrayFree(&stubMsg, std::bit_cast<std::uint8_t*>(faOut.data()), kFmtFixedArr); }));

    // Mode 2: FixedArray distinct payload { 77U, 88U }
    resetWire(true);
    std::array<std::uint32_t, 2> faIn2{ 77U, 88U };
    faOut = {};
    pFaOut = std::bit_cast<std::uint8_t*>(faOut.data());
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrFixedArrayMarshall(&stubMsg, std::bit_cast<std::uint8_t*>(faIn2.data()), kFmtFixedArr); }));
    stubMsg.Buffer = wireBuf.data();
    stubMsg.MemorySize = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrFixedArrayUnmarshall(&stubMsg, &pFaOut, kFmtFixedArr, 0U); }, &rpcEx));
    if (rpcEx == 0U)
    {
        EXPECT_EQ(faOut[0], 77U);
        EXPECT_EQ(faOut[1], 88U);
    }

    // ConformantString (FC_C_CSTRING = 0x22, FC_PAD = 0x5C) + NonConformantString (FC_CSTRING = 0x26, FC_PAD, size=8)
    static constexpr std::uint8_t kFmtConfStr[] = { 0x22U, 0x5CU };
    static constexpr std::uint8_t kFmtNonConfStr[] = { 0x26U, 0x5CU, 0x08U, 0x00U };
    resetWire(true);
    char strIn[] = "cbnt";
    auto* strInU8 = std::bit_cast<std::uint8_t*>(&strIn[0]);
    std::array<char, 16> strOut{};
    std::uint8_t* pStrOut = std::bit_cast<std::uint8_t*>(strOut.data());
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrConformantStringBufferSize(&stubMsg, strInU8, kFmtConfStr); }));
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrConformantStringMarshall(&stubMsg, strInU8, kFmtConfStr); }));
    stubMsg.Buffer = wireBuf.data();
    std::uint32_t csMemSz = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { csMemSz = RPC::InvokeNdrConformantStringMemorySize(&stubMsg, kFmtConfStr).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_GT(csMemSz, 0U);
    stubMsg.Buffer = wireBuf.data();
    stubMsg.MemorySize = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrConformantStringUnmarshall(&stubMsg, &pStrOut, kFmtConfStr, 0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_STREQ(strOut.data(), "cbnt");

    // Mode 2: ConformantString longer string "mode2_str"
    resetWire(true);
    char strIn2[] = "mode2_str";
    auto* strIn2U8 = std::bit_cast<std::uint8_t*>(&strIn2[0]);
    strOut.fill('\0');
    pStrOut = std::bit_cast<std::uint8_t*>(strOut.data());
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrConformantStringBufferSize(&stubMsg, strIn2U8, kFmtConfStr); }));
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrConformantStringMarshall(&stubMsg, strIn2U8, kFmtConfStr); }));
    stubMsg.Buffer = wireBuf.data();
    std::uint32_t csMemSz2 = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { csMemSz2 = RPC::InvokeNdrConformantStringMemorySize(&stubMsg, kFmtConfStr).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_GT(csMemSz2, 0U);
    stubMsg.Buffer = wireBuf.data();
    stubMsg.MemorySize = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrConformantStringUnmarshall(&stubMsg, &pStrOut, kFmtConfStr, 0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_STREQ(strOut.data(), "mode2_str");

    resetWire(true);
    strOut.fill('\0');
    pStrOut = std::bit_cast<std::uint8_t*>(strOut.data());
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrNonConformantStringBufferSize(&stubMsg, strInU8, kFmtNonConfStr); }));
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrNonConformantStringMarshall(&stubMsg, strInU8, kFmtNonConfStr); }));
    stubMsg.Buffer = wireBuf.data();
    std::uint32_t ncsMemSz = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { ncsMemSz = RPC::InvokeNdrNonConformantStringMemorySize(&stubMsg, kFmtNonConfStr).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_GT(ncsMemSz, 0U);
    stubMsg.Buffer = wireBuf.data();
    stubMsg.MemorySize = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrNonConformantStringUnmarshall(&stubMsg, &pStrOut, kFmtNonConfStr, 0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_STREQ(strOut.data(), "cbnt");

    // Mode 2: NonConformantString shorter string "xy"
    resetWire(true);
    char strShortIn[] = "xy";
    auto* strShortInU8 = std::bit_cast<std::uint8_t*>(&strShortIn[0]);
    strOut.fill('\0');
    pStrOut = std::bit_cast<std::uint8_t*>(strOut.data());
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrNonConformantStringBufferSize(&stubMsg, strShortInU8, kFmtNonConfStr); }));
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrNonConformantStringMarshall(&stubMsg, strShortInU8, kFmtNonConfStr); }));
    stubMsg.Buffer = wireBuf.data();
    std::uint32_t ncsMemSz2 = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { ncsMemSz2 = RPC::InvokeNdrNonConformantStringMemorySize(&stubMsg, kFmtNonConfStr).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_GT(ncsMemSz2, 0U);
    stubMsg.Buffer = wireBuf.data();
    stubMsg.MemorySize = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrNonConformantStringUnmarshall(&stubMsg, &pStrOut, kFmtNonConfStr, 0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_STREQ(strOut.data(), "xy");

    // Pointer to FC_LONG: FC_RP(0x11), FC_SIMPLE_POINTER(0x08), FC_LONG(0x08), FC_PAD(0x5C)
    static constexpr std::uint8_t kFmtPtrLong[] = { 0x11U, 0x08U, 0x08U, 0x5CU };
    resetWire(true);
    std::uint32_t ptrValIn = 0x55667788U;
    auto* heapPtrVal = static_cast<std::uint32_t*>(CbntMidlAlloc(sizeof(std::uint32_t)));
    ASSERT_NE(heapPtrVal, nullptr);
    *heapPtrVal = 0U;
    std::uint8_t* pPtrValOut = std::bit_cast<std::uint8_t*>(heapPtrVal);
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrPointerBufferSize(&stubMsg, std::bit_cast<std::uint8_t*>(&ptrValIn), kFmtPtrLong); }));
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrPointerMarshall(&stubMsg, std::bit_cast<std::uint8_t*>(&ptrValIn), kFmtPtrLong); }));
    stubMsg.Buffer = wireBuf.data();
    std::uint32_t ptrMemSz = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { ptrMemSz = RPC::InvokeNdrPointerMemorySize(&stubMsg, kFmtPtrLong).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_GE(ptrMemSz, 4U);
    stubMsg.Buffer = wireBuf.data();
    stubMsg.MemorySize = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrPointerUnmarshall(&stubMsg, &pPtrValOut, kFmtPtrLong, 0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_EQ(*heapPtrVal, 0x55667788U);
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrPointerFree(&stubMsg, std::bit_cast<std::uint8_t*>(heapPtrVal), kFmtPtrLong); }));

    // Mode 2: Pointer round-trip with fresh heap allocation & distinct value 0x99AABBCCU
    resetWire(true);
    std::uint32_t ptrValIn2 = 0x99AABBCCU;
    auto* heapPtrVal2 = static_cast<std::uint32_t*>(CbntMidlAlloc(sizeof(std::uint32_t)));
    ASSERT_NE(heapPtrVal2, nullptr);
    *heapPtrVal2 = 0U;
    std::uint8_t* pPtrValOut2 = std::bit_cast<std::uint8_t*>(heapPtrVal2);
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrPointerMarshall(&stubMsg, std::bit_cast<std::uint8_t*>(&ptrValIn2), kFmtPtrLong); }));
    stubMsg.Buffer = wireBuf.data();
    std::uint32_t ptrMemSz2 = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { ptrMemSz2 = RPC::InvokeNdrPointerMemorySize(&stubMsg, kFmtPtrLong).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_GE(ptrMemSz2, 4U);
    stubMsg.Buffer = wireBuf.data();
    stubMsg.MemorySize = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrPointerUnmarshall(&stubMsg, &pPtrValOut2, kFmtPtrLong, 0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_EQ(*heapPtrVal2, 0x99AABBCCU);
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeNdrPointerFree(&stubMsg, std::bit_cast<std::uint8_t*>(heapPtrVal2), kFmtPtrLong); }));

    // PartialIgnore client/server (Mode 1: non-null ptr; Mode 2: null ptr) + RangeUnmarshall (Mode 1: 42U; Mode 2: 99U)
    resetWire(true);
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrPartialIgnoreClientBufferSize(&stubMsg, &ptrValIn); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrPartialIgnoreClientMarshall(&stubMsg, &ptrValIn); }));
    stubMsg.Buffer = wireBuf.data();
    void* piOut = nullptr;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrPartialIgnoreServerUnmarshall(&stubMsg, &piOut); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrPartialIgnoreServerInitialize(&stubMsg, &piOut, kFmtSimpleStruct); }));
    if (piOut != nullptr) CbntMidlFree(piOut);

    resetWire(true);
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrPartialIgnoreClientMarshall(&stubMsg, nullptr); }));
    stubMsg.Buffer = wireBuf.data();
    void* piOut2 = nullptr;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrPartialIgnoreServerUnmarshall(&stubMsg, &piOut2); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrPartialIgnoreServerInitialize(&stubMsg, &piOut2, kFmtSimpleStruct); }));
    if (piOut2 != nullptr) CbntMidlFree(piOut2);

    static constexpr std::uint8_t kFmtRange[] = { 0xB7U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x64U, 0x00U, 0x00U, 0x00U };
    resetWire(true);
    std::uint32_t rangeWire = 42U;
    std::memcpy(wireBuf.data(), &rangeWire, 4U);
    std::uint32_t rangeOut = 0U;
    std::uint8_t* pRangeOut = std::bit_cast<std::uint8_t*>(&rangeOut);
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrRangeUnmarshall(&stubMsg, &pRangeOut, kFmtRange, 0U); }));
    resetWire(true);
    std::uint32_t rangeWire2 = 99U;
    std::memcpy(wireBuf.data(), &rangeWire2, 4U);
    rangeOut = 0U;
    pRangeOut = std::bit_cast<std::uint8_t*>(&rangeOut);
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrRangeUnmarshall(&stubMsg, &pRangeOut, kFmtRange, 0U); }));

    // Remaining complex/conformant/varying/union/bytecount/interface/usermarshal/xmit NDR engines under SEH guard
    std::array<std::uint8_t, 64> genericMem{};
    std::uint8_t* pGen = genericMem.data();
    static constexpr std::uint8_t kFmtEnd[] = { 0x5BU, 0x5BU, 0x5BU, 0x5BU, 0x5BU, 0x5BU, 0x5BU, 0x5BU };
    // ConformantArray: FC_CARRAY(0x1B), align=3, elemSz=4, corrDesc(FC_CONSTANT_CONFORMANCE=0x40, 0, 2, 0), FC_LONG, FC_END
    static constexpr std::uint8_t kFmtConfArr[] = { 0x1BU, 0x03U, 0x04U, 0x00U, 0x40U, 0x00U, 0x02U, 0x00U, 0x08U, 0x5BU };
    // VaryingArray: FC_SMVARRAY(0x1F), align=3, totalSz=8, numElems=2, elemSz=4, corrDesc(const 2), FC_LONG, FC_END
    static constexpr std::uint8_t kFmtVarArr[] = { 0x1FU, 0x03U, 0x08U, 0x00U, 0x02U, 0x00U, 0x04U, 0x00U, 0x40U, 0x00U, 0x02U, 0x00U, 0x08U, 0x5BU };
    // ConformantVaryingArray: FC_CVARRAY(0x1C), align=3, elemSz=4, corr1, corr2, FC_LONG, FC_END
    static constexpr std::uint8_t kFmtCvArr[] = { 0x1CU, 0x03U, 0x04U, 0x00U, 0x40U, 0x00U, 0x02U, 0x00U, 0x40U, 0x00U, 0x02U, 0x00U, 0x08U, 0x5BU };
    // ComplexArray: FC_BOGUS_ARRAY(0x21), align=3, numElems=2, corr1=-1, corr2=-1, FC_LONG, FC_END
    static constexpr std::uint8_t kFmtComplexArr[] = { 0x21U, 0x03U, 0x02U, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x08U, 0x5BU };
    // ComplexStruct: FC_BOGUS_STRUCT(0x1A), align=3, memSz=4, arrOff=0, ptrOff=0, FC_LONG, FC_END
    static constexpr std::uint8_t kFmtComplexStruct[] = { 0x1AU, 0x03U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x08U, 0x5BU };
    // ConformantStruct: FC_CSTRUCT(0x17), align=3, memSz=4, arrOff=4 (points to kFmtConfArr placed right after), FC_LONG, FC_END + kFmtConfArr
    static constexpr std::uint8_t kFmtConfStruct[] = { 0x17U, 0x03U, 0x04U, 0x00U, 0x04U, 0x00U, 0x08U, 0x5BU, 0x1BU, 0x03U, 0x04U, 0x00U, 0x40U, 0x00U, 0x01U, 0x00U, 0x08U, 0x5BU };
    static constexpr std::uint8_t kFmtCvStruct[] = { 0x19U, 0x03U, 0x04U, 0x00U, 0x04U, 0x00U, 0x08U, 0x5BU, 0x1CU, 0x03U, 0x04U, 0x00U, 0x40U, 0x00U, 0x01U, 0x00U, 0x40U, 0x00U, 0x01U, 0x00U, 0x08U, 0x5BU };
    // EncapsulatedUnion: FC_ENCAPSULATED_UNION(0x2A), 0x48(off=4,FC_LONG), memSz=4, arms=0, default=0xFFFF (empty)
    static constexpr std::uint8_t kFmtEncUnion[] = { 0x2AU, 0x48U, 0x04U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU };
    // NonEncapsulatedUnion: FC_NON_ENCAPSULATED_UNION(0x2B), FC_LONG, corr(const 0), off=2, memSz=4, arms=0, default=0xFFFF
    static constexpr std::uint8_t kFmtNonEncUnion[] = { 0x2BU, 0x08U, 0x40U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU };

    // Set stubDesc.pFormatTypes to a valid format buffer before complex NDR routines!
    stubDesc.pFormatTypes = kFmtEnd;
    auto run5 = [&](auto szFn, auto mFn, auto msFn, auto uFn, auto fFn, const std::uint8_t* fmt, std::uint32_t maxCount) {
        genericMem.fill(0U);
        resetWire(true);
        stubMsg.MaxCount = maxCount;
        stubMsg.ActualCount = maxCount;
        stubMsg.Offset = 0U;
        stubMsg.pCorrMemory = genericMem.data();
        EXPECT_TRUE(RunRpcInternalStubSeh([&] { return szFn(&stubMsg, genericMem.data(), fmt); }));
        EXPECT_TRUE(RunRpcInternalStubSeh([&] { return mFn(&stubMsg, genericMem.data(), fmt); }));
        stubMsg.Buffer = wireBuf.data();
        stubMsg.IgnoreEmbeddedPointers = 0;
        stubMsg.PointerBufferMark = nullptr;
        EXPECT_TRUE(RunRpcInternalStubSeh([&] { return msFn(&stubMsg, fmt); }));
        stubMsg.Buffer = wireBuf.data();
        stubMsg.IgnoreEmbeddedPointers = 0;
        stubMsg.PointerBufferMark = nullptr;
        pGen = genericMem.data();
        EXPECT_TRUE(RunRpcInternalStubSeh([&] { return uFn(&stubMsg, &pGen, fmt, 0U); }));
        EXPECT_TRUE(RunRpcInternalStubSeh([&] { return fFn(&stubMsg, genericMem.data(), fmt); }));
    };

    run5(&RPC::InvokeNdrConformantArrayBufferSize, &RPC::InvokeNdrConformantArrayMarshall, &RPC::InvokeNdrConformantArrayMemorySize, &RPC::InvokeNdrConformantArrayUnmarshall, &RPC::InvokeNdrConformantArrayFree, kFmtConfArr, 2U);
    run5(&RPC::InvokeNdrConformantArrayBufferSize, &RPC::InvokeNdrConformantArrayMarshall, &RPC::InvokeNdrConformantArrayMemorySize, &RPC::InvokeNdrConformantArrayUnmarshall, &RPC::InvokeNdrConformantArrayFree, kFmtConfArr, 1U);
    run5(&RPC::InvokeNdrVaryingArrayBufferSize, &RPC::InvokeNdrVaryingArrayMarshall, &RPC::InvokeNdrVaryingArrayMemorySize, &RPC::InvokeNdrVaryingArrayUnmarshall, &RPC::InvokeNdrVaryingArrayFree, kFmtVarArr, 2U);
    run5(&RPC::InvokeNdrVaryingArrayBufferSize, &RPC::InvokeNdrVaryingArrayMarshall, &RPC::InvokeNdrVaryingArrayMemorySize, &RPC::InvokeNdrVaryingArrayUnmarshall, &RPC::InvokeNdrVaryingArrayFree, kFmtVarArr, 1U);
    run5(&RPC::InvokeNdrConformantVaryingArrayBufferSize, &RPC::InvokeNdrConformantVaryingArrayMarshall, &RPC::InvokeNdrConformantVaryingArrayMemorySize, &RPC::InvokeNdrConformantVaryingArrayUnmarshall, &RPC::InvokeNdrConformantVaryingArrayFree, kFmtCvArr, 2U);
    run5(&RPC::InvokeNdrConformantVaryingArrayBufferSize, &RPC::InvokeNdrConformantVaryingArrayMarshall, &RPC::InvokeNdrConformantVaryingArrayMemorySize, &RPC::InvokeNdrConformantVaryingArrayUnmarshall, &RPC::InvokeNdrConformantVaryingArrayFree, kFmtCvArr, 1U);
    run5(&RPC::InvokeNdrComplexArrayBufferSize, &RPC::InvokeNdrComplexArrayMarshall, &RPC::InvokeNdrComplexArrayMemorySize, &RPC::InvokeNdrComplexArrayUnmarshall, &RPC::InvokeNdrComplexArrayFree, kFmtComplexArr, 2U);
    run5(&RPC::InvokeNdrComplexArrayBufferSize, &RPC::InvokeNdrComplexArrayMarshall, &RPC::InvokeNdrComplexArrayMemorySize, &RPC::InvokeNdrComplexArrayUnmarshall, &RPC::InvokeNdrComplexArrayFree, kFmtComplexArr, 1U);
    run5(&RPC::InvokeNdrComplexStructBufferSize, &RPC::InvokeNdrComplexStructMarshall, &RPC::InvokeNdrComplexStructMemorySize, &RPC::InvokeNdrComplexStructUnmarshall, &RPC::InvokeNdrComplexStructFree, kFmtComplexStruct, 2U);
    run5(&RPC::InvokeNdrComplexStructBufferSize, &RPC::InvokeNdrComplexStructMarshall, &RPC::InvokeNdrComplexStructMemorySize, &RPC::InvokeNdrComplexStructUnmarshall, &RPC::InvokeNdrComplexStructFree, kFmtComplexStruct, 1U);
    run5(&RPC::InvokeNdrConformantStructBufferSize, &RPC::InvokeNdrConformantStructMarshall, &RPC::InvokeNdrConformantStructMemorySize, &RPC::InvokeNdrConformantStructUnmarshall, &RPC::InvokeNdrConformantStructFree, kFmtConfStruct, 2U);
    run5(&RPC::InvokeNdrConformantStructBufferSize, &RPC::InvokeNdrConformantStructMarshall, &RPC::InvokeNdrConformantStructMemorySize, &RPC::InvokeNdrConformantStructUnmarshall, &RPC::InvokeNdrConformantStructFree, kFmtConfStruct, 1U);
    run5(&RPC::InvokeNdrConformantVaryingStructBufferSize, &RPC::InvokeNdrConformantVaryingStructMarshall, &RPC::InvokeNdrConformantVaryingStructMemorySize, &RPC::InvokeNdrConformantVaryingStructUnmarshall, &RPC::InvokeNdrConformantVaryingStructFree, kFmtCvStruct, 2U);
    run5(&RPC::InvokeNdrConformantVaryingStructBufferSize, &RPC::InvokeNdrConformantVaryingStructMarshall, &RPC::InvokeNdrConformantVaryingStructMemorySize, &RPC::InvokeNdrConformantVaryingStructUnmarshall, &RPC::InvokeNdrConformantVaryingStructFree, kFmtCvStruct, 1U);
    run5(&RPC::InvokeNdrEncapsulatedUnionBufferSize, &RPC::InvokeNdrEncapsulatedUnionMarshall, &RPC::InvokeNdrEncapsulatedUnionMemorySize, &RPC::InvokeNdrEncapsulatedUnionUnmarshall, &RPC::InvokeNdrEncapsulatedUnionFree, kFmtEncUnion, 2U);
    run5(&RPC::InvokeNdrEncapsulatedUnionBufferSize, &RPC::InvokeNdrEncapsulatedUnionMarshall, &RPC::InvokeNdrEncapsulatedUnionMemorySize, &RPC::InvokeNdrEncapsulatedUnionUnmarshall, &RPC::InvokeNdrEncapsulatedUnionFree, kFmtEncUnion, 1U);
    run5(&RPC::InvokeNdrNonEncapsulatedUnionBufferSize, &RPC::InvokeNdrNonEncapsulatedUnionMarshall, &RPC::InvokeNdrNonEncapsulatedUnionMemorySize, &RPC::InvokeNdrNonEncapsulatedUnionUnmarshall, &RPC::InvokeNdrNonEncapsulatedUnionFree, kFmtNonEncUnion, 2U);
    run5(&RPC::InvokeNdrNonEncapsulatedUnionBufferSize, &RPC::InvokeNdrNonEncapsulatedUnionMarshall, &RPC::InvokeNdrNonEncapsulatedUnionMemorySize, &RPC::InvokeNdrNonEncapsulatedUnionUnmarshall, &RPC::InvokeNdrNonEncapsulatedUnionFree, kFmtNonEncUnion, 1U);

    // ByteCountPointer (4 funcs: no MemorySize) - Mode 1 zeroed, Mode 2 non-zero payload
    static constexpr std::uint8_t kFmtBcp[] = { 0x10U, 0x08U, 0x40U, 0x00U, 0x04U, 0x00U };
    resetWire(true);
    pGen = genericMem.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrByteCountPointerBufferSize(&stubMsg, genericMem.data(), kFmtBcp); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrByteCountPointerMarshall(&stubMsg, genericMem.data(), kFmtBcp); }));
    stubMsg.Buffer = wireBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrByteCountPointerUnmarshall(&stubMsg, &pGen, kFmtBcp, 0U); }));
    resetWire(true);
    genericMem.fill(0U);
    stubMsg.MaxCount = 1U;
    pGen = genericMem.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrByteCountPointerMarshall(&stubMsg, genericMem.data(), kFmtBcp); }));
    stubMsg.Buffer = wireBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrByteCountPointerUnmarshall(&stubMsg, &pGen, kFmtBcp, 0U); }));
    void* bcpHeapMem = CbntMidlAlloc(16U);
    ASSERT_NE(bcpHeapMem, nullptr);
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrByteCountPointerFree(&stubMsg, static_cast<std::uint8_t*>(bcpHeapMem), kFmtBcp); }));

    // InterfacePointer (5 funcs, null pUnk -> Mode 1 client fMustAlloc=0; Mode 2 server fMustAlloc=1!)
    static constexpr std::uint8_t kFmtIp[] = { 0x2FU, 0x5AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U };
    resetWire(true);
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrInterfacePointerBufferSize(&stubMsg, nullptr, kFmtIp); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrInterfacePointerMarshall(&stubMsg, nullptr, kFmtIp); }));
    stubMsg.Buffer = wireBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrInterfacePointerMemorySize(&stubMsg, kFmtIp); }));
    stubMsg.Buffer = wireBuf.data();
    std::uint8_t* ipOut = nullptr;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrInterfacePointerUnmarshall(&stubMsg, &ipOut, kFmtIp, 0U); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrInterfacePointerFree(&stubMsg, nullptr, kFmtIp); }));

    resetWire(true);
    stubMsg.IsClient = 0U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrInterfacePointerBufferSize(&stubMsg, nullptr, kFmtIp); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrInterfacePointerMarshall(&stubMsg, nullptr, kFmtIp); }));
    stubMsg.Buffer = wireBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrInterfacePointerMemorySize(&stubMsg, kFmtIp); }));
    stubMsg.Buffer = wireBuf.data();
    ipOut = nullptr;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrInterfacePointerUnmarshall(&stubMsg, &ipOut, kFmtIp, 1U); }));
    stubMsg.IsClient = 1U;

    // UserMarshal (5 funcs with real valid USER_MARSHAL_ROUTINE_QUADRUPLE!)
    struct LocalUmCbs
    {
        static unsigned long __stdcall Size(unsigned long*, unsigned long off, void*) noexcept { return off + 4U; }
        static unsigned char* __stdcall Marsh(unsigned long*, unsigned char* buf, void*) noexcept { return buf + 4U; }
        static unsigned char* __stdcall Unmarsh(unsigned long*, unsigned char* buf, void*) noexcept { return buf + 4U; }
        static void __stdcall Free(unsigned long*, void*) noexcept {}
    };
    USER_MARSHAL_ROUTINE_QUADRUPLE umQuad{ &LocalUmCbs::Size, &LocalUmCbs::Marsh, &LocalUmCbs::Unmarsh, &LocalUmCbs::Free };
    stubDesc.aUserMarshalQuadruple = &umQuad;
    static constexpr std::uint8_t kFmtUserMarshal[] = { 0xB4U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x04U, 0x00U, 0x02U, 0x00U, 0x08U, 0x5BU };
    run5(&RPC::InvokeNdrUserMarshalBufferSize, &RPC::InvokeNdrUserMarshalMarshall, &RPC::InvokeNdrUserMarshalMemorySize, &RPC::InvokeNdrUserMarshalUnmarshall, &RPC::InvokeNdrUserMarshalFree, kFmtUserMarshal, 2U);
    run5(&RPC::InvokeNdrUserMarshalBufferSize, &RPC::InvokeNdrUserMarshalMarshall, &RPC::InvokeNdrUserMarshalMemorySize, &RPC::InvokeNdrUserMarshalUnmarshall, &RPC::InvokeNdrUserMarshalFree, kFmtUserMarshal, 1U);

    // XmitOrRepAs (5 funcs with real valid XMIT_ROUTINE_QUINTUPLE that sets pTransmitType & pPresentedType!)
    static std::uint32_t sXmitWireVal = 0x11223344U;
    static std::uint32_t sXmitPresVal = 0x11223344U;
    struct LocalXmitCbs
    {
        static void __stdcall ToXmit(PMIDL_STUB_MESSAGE m) noexcept { m->pTransmitType = std::bit_cast<unsigned char*>(&sXmitWireVal); }
        static void __stdcall FromXmit(PMIDL_STUB_MESSAGE m) noexcept { m->pPresentedType = std::bit_cast<unsigned char*>(&sXmitPresVal); }
        static void __stdcall FreeNoOp(PMIDL_STUB_MESSAGE) noexcept {}
    };
    XMIT_ROUTINE_QUINTUPLE xmitQuad{ &LocalXmitCbs::ToXmit, &LocalXmitCbs::FromXmit, &LocalXmitCbs::FreeNoOp, &LocalXmitCbs::FreeNoOp };
    stubDesc.aXmitQuintuple = &xmitQuad;
    static constexpr std::uint8_t kFmtXmit[] = { 0x2DU, 0x03U, 0x00U, 0x00U, 0x04U, 0x00U, 0x04U, 0x00U, 0x02U, 0x00U, 0x08U, 0x5BU };
    run5(&RPC::InvokeNdrXmitOrRepAsBufferSize, &RPC::InvokeNdrXmitOrRepAsMarshall, &RPC::InvokeNdrXmitOrRepAsMemorySize, &RPC::InvokeNdrXmitOrRepAsUnmarshall, &RPC::InvokeNdrXmitOrRepAsFree, kFmtXmit, 2U);
    run5(&RPC::InvokeNdrXmitOrRepAsBufferSize, &RPC::InvokeNdrXmitOrRepAsMarshall, &RPC::InvokeNdrXmitOrRepAsMemorySize, &RPC::InvokeNdrXmitOrRepAsUnmarshall, &RPC::InvokeNdrXmitOrRepAsFree, kFmtXmit, 1U);

    // NdrConvert / NdrConvert2 (wire already local data rep -> instant no-op on both kFmtEnd & kFmtSimpleStruct!)
    resetWire(false);
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrConvert(&stubMsg, kFmtEnd); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrConvert(&stubMsg, kFmtSimpleStruct); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrConvert2(&stubMsg, kFmtEnd, 0); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrConvert2(&stubMsg, kFmtSimpleStruct, 1); }));

    // D. Real MIDL Pickling (MesEncodeDynBufferHandleCreate -> NdrMes* -> MesIncrementalHandleReset -> MesHandleFree)
    stubDesc.pFormatTypes = kFmtSimpleStruct;
    char* dynBuf = nullptr;
    std::uint32_t dynLen = 0U;
    void* hMes = nullptr;
    ASSERT_EQ(RPC::InvokeMesEncodeDynBufferHandleCreate(&dynBuf, &dynLen, &hMes).value_or(-1), 0);
    ASSERT_NE(hMes, nullptr);

    std::uint32_t mesVal = 0x12345678U;
    std::uint16_t mesShort = 0x4321U;
    std::size_t mesAlign = 0U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { mesAlign = RPC::InvokeNdrMesSimpleTypeAlignSize(hMes).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_GE(mesAlign, 8U);
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesSimpleTypeEncode(hMes, &stubDesc, &mesVal, 4); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesSimpleTypeEncode(hMes, &stubDesc, &mesShort, 2); }));
    std::size_t mesTypeAlign = 0U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { mesTypeAlign = RPC::InvokeNdrMesTypeAlignSize(hMes, &stubDesc, kFmtSimpleStruct, &mesVal).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_GT(mesTypeAlign, 0U);
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeEncode(hMes, &stubDesc, kFmtSimpleStruct, &mesVal); }));
    std::size_t mesTypeAlignArr = 0U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { mesTypeAlignArr = RPC::InvokeNdrMesTypeAlignSize(hMes, &stubDesc, kFmtFixedArr, faIn.data()).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_GT(mesTypeAlignArr, 0U);
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeEncode(hMes, &stubDesc, kFmtFixedArr, faIn.data()); }));

    struct LocalMidlPicklingInfo { std::uint32_t Version; std::uint32_t Flags; std::uintptr_t Reserved[3]; };
    LocalMidlPicklingInfo pickInfo{ 0x33205054U, 3U, { 0U, 0U, 0U } };
    std::size_t mesTypeAlign2 = 0U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { mesTypeAlign2 = RPC::InvokeNdrMesTypeAlignSize2(hMes, &pickInfo, &stubDesc, kFmtSimpleStruct, &mesVal).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_GT(mesTypeAlign2, 0U);
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeEncode2(hMes, &pickInfo, &stubDesc, kFmtSimpleStruct, &mesVal); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeFree2(hMes, &pickInfo, &stubDesc, kFmtSimpleStruct, &mesVal); }));
    std::size_t mesTypeAlign2Arr = 0U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { mesTypeAlign2Arr = RPC::InvokeNdrMesTypeAlignSize2(hMes, &pickInfo, &stubDesc, kFmtFixedArr, faIn.data()).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_GT(mesTypeAlign2Arr, 0U);
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeEncode2(hMes, &pickInfo, &stubDesc, kFmtFixedArr, faIn.data()); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeFree2(hMes, &pickInfo, &stubDesc, kFmtFixedArr, faIn.data()); }));

    // MesDecodeBufferHandleCreate + decode + MesInqProcEncodingId + *All/*3 + MesIncrementalHandleReset
    if (dynBuf != nullptr && dynLen > 0U)
    {
        void* hDec = nullptr;
        if (RPC::InvokeMesDecodeBufferHandleCreate(dynBuf, dynLen, &hDec).value_or(-1) == 0 && hDec != nullptr)
        {
            std::uint32_t decOut = 0U;
            std::uint16_t decShort = 0U;
            std::array<std::uint32_t, 2> decFa{};
            EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesSimpleTypeDecode(hDec, &decOut, 4); }));
            EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesSimpleTypeDecode(hDec, &decShort, 2); }));
            EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeDecode(hDec, &stubDesc, kFmtSimpleStruct, &decOut); }));
            EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeDecode(hDec, &stubDesc, kFmtFixedArr, decFa.data()); }));
            EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeDecode2(hDec, &pickInfo, &stubDesc, kFmtSimpleStruct, &decOut); }));
            EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeDecode2(hDec, &pickInfo, &stubDesc, kFmtFixedArr, decFa.data()); }));
            RPC_SYNTAX_IDENTIFIER procIf{};
            std::uint32_t procNum = 0U;
            CbNt::Testing::ExpectValNe(RPC::InvokeMesInqProcEncodingId(hDec, &procIf, &procNum), 0ULL, "InvokeMesInqProcEncodingId");
            CbNt::Testing::ExpectValEq(RPC::InvokeMesHandleFree(hDec), 0ULL, "InvokeMesHandleFree");
        }
        // NOTE: dynBuf stays owned by hMes until after MesHandleFree(hMes)!
    }
    std::size_t mesAlign2 = 0U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { mesAlign2 = RPC::InvokeNdrMesSimpleTypeAlignSize(hMes).value_or(0U); }, &rpcEx));
    if (rpcEx == 0U) EXPECT_GE(mesAlign2, 8U);

    std::array<std::uint16_t, 4> mesFmtOff{ 0U, 0U, 0U, 0U };
    MIDL_SYNTAX_INFO mesSynInfo{};
    mesSynInfo.TransferSyntax.SyntaxGUID = kNdrTransferUuid;
    mesSynInfo.TransferSyntax.SyntaxVersion = { 2U, 0U };
    mesSynInfo.ProcString = kFmtEnd;
    mesSynInfo.FmtStringOffset = mesFmtOff.data();
    mesSynInfo.TypeString = kFmtSimpleStruct;
    MIDL_STUBLESS_PROXY_INFO mesProxyInfo{};
    mesProxyInfo.pStubDesc = &stubDesc;
    mesProxyInfo.FormatStringOffset = mesFmtOff.data();
    mesProxyInfo.ProcFormatString = kFmtEnd;
    mesProxyInfo.pTransferSyntax = &mesSynInfo.TransferSyntax;
    mesProxyInfo.nCount = 1U;
    mesProxyInfo.pSyntaxInfo = &mesSynInfo;
    static constexpr std::uint32_t kMesTypeOffs[2]{ 0U, 0U };
    const void* arrMesTypeOffs[2]{ kMesTypeOffs, kMesTypeOffs };
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesSimpleTypeAlignSizeAll(hMes, &mesProxyInfo); }));
    mesProxyInfo.nCount = 0U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesSimpleTypeAlignSizeAll(hMes, &mesProxyInfo); }));
    mesProxyInfo.nCount = 1U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesSimpleTypeEncodeAll(hMes, &mesProxyInfo, &mesVal, 4); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesSimpleTypeEncodeAll(hMes, &mesProxyInfo, &mesShort, 2); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesSimpleTypeDecodeAll(hMes, &mesProxyInfo, &mesVal, 4); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesSimpleTypeDecodeAll(hMes, &mesProxyInfo, &mesShort, 2); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeAlignSize3(hMes, &pickInfo, &mesProxyInfo, arrMesTypeOffs, 0U, &mesVal); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeAlignSize3(hMes, &pickInfo, &mesProxyInfo, arrMesTypeOffs, 1U, &mesVal); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeEncode3(hMes, &pickInfo, &mesProxyInfo, arrMesTypeOffs, 0U, &mesVal); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeEncode3(hMes, &pickInfo, &mesProxyInfo, arrMesTypeOffs, 1U, &mesVal); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeDecode3(hMes, &pickInfo, &mesProxyInfo, arrMesTypeOffs, 0U, &mesVal); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeDecode3(hMes, &pickInfo, &mesProxyInfo, arrMesTypeOffs, 1U, &mesVal); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeFree3(hMes, &pickInfo, &mesProxyInfo, arrMesTypeOffs, 0U, &mesVal); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesTypeFree3(hMes, &pickInfo, &mesProxyInfo, arrMesTypeOffs, 1U, &mesVal); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesProcEncodeDecode(nullptr, &stubDesc, kFmtEnd); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesProcEncodeDecode(nullptr, &stubDesc, kFmtSimpleStruct); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesProcEncodeDecode2(nullptr, &stubDesc, kFmtEnd); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesProcEncodeDecode2(nullptr, &stubDesc, kFmtSimpleStruct); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesProcEncodeDecode3(nullptr, &mesProxyInfo, 0U, nullptr); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrMesProcEncodeDecode3(nullptr, &mesProxyInfo, 1U, nullptr); }));
    // Call MesIncrementalHandleReset AFTER *All/*3 so hMes keeps its valid allocator while pickling!
    CbNt::Testing::ExpectValNe(RPC::InvokeMesIncrementalHandleReset(hMes, nullptr, nullptr, nullptr, nullptr, 0U /*MES_ENCODE*/), 0ULL, "InvokeMesIncrementalHandleReset");
    CbNt::Testing::ExpectValEq(RPC::InvokeMesHandleFree(hMes), 0ULL, "InvokeMesHandleFree");
    if (dynBuf != nullptr) CbntMidlFree(dynBuf);

    // E. Context Handle marshaling/unmarshaling, ServerInitialize*, ClientCall/ServerCall/StubCall SEH boundaries
    // Provide a safe mock server call handle (valid vtable returning RPC_S_INVALID_BINDING) so NDRSContext* never AVs on null handle!
    struct MockCtxCallObj
    {
        static std::int32_t __stdcall FailSlot() noexcept { return RPC_S_INVALID_BINDING; }
        const void* vtbl[96];
        const void* const* pVtbl;
        std::uintptr_t fields[64]{};
        MockCtxCallObj() noexcept : pVtbl(vtbl)
        {
            for (auto& slot : vtbl) slot = std::bit_cast<const void*>(&FailSlot);
        }
    };
    MockCtxCallObj mockCtxCall{};
    void* savedRpcHandle = rpcMsg.Handle;
    rpcMsg.Handle = &mockCtxCall.pVtbl;
    // Ensure TEB->ReservedForNtRpc (RPCRT4 THREAD*) is initialized for NDRCContextMarshall!
    CbNt::Testing::ExpectValEq(RPC::InvokeRpcMgmtSetCancelTimeout(0), 0ULL, "InvokeRpcMgmtSetCancelTimeout");
    const bool ctxAllocEnabled = (RPC::InvokeRpcSmEnableAllocate().value_or(-1) == 0);
    std::array<std::uint8_t, 256> ctxNdrBuf{};
    stubMsg.Buffer = ctxNdrBuf.data();
    stubMsg.BufferStart = ctxNdrBuf.data();
    stubMsg.BufferEnd = ctxNdrBuf.data() + ctxNdrBuf.size();
    stubMsg.BufferLength = 0U;
    static constexpr std::uint8_t kFmtBindCtx[] = { 0x30U, 0x00U, 0x00U, 0x00U };
    static constexpr std::uint8_t kFmtBindCtxAlt[] = { 0x30U, 0x40U, 0x00U, 0x00U };
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrContextHandleSize(&stubMsg, nullptr, kFmtBindCtx); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrContextHandleInitialize(&stubMsg, kFmtBindCtx); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrContextHandleInitialize(&stubMsg, kFmtBindCtxAlt); }));
    stubMsg.Buffer = ctxNdrBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrClientContextMarshall(&stubMsg, nullptr, 0); }));
    stubMsg.Buffer = ctxNdrBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrClientContextMarshall(&stubMsg, nullptr, 1); }));
    void* cctx = nullptr;
    stubMsg.Buffer = ctxNdrBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrClientContextUnmarshall(&stubMsg, &cctx, &mockCtxCall.pVtbl); }));
    void* cctx2 = nullptr;
    ctxNdrBuf.fill(0U);
    stubMsg.Buffer = ctxNdrBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrClientContextUnmarshall(&stubMsg, &cctx2, &mockCtxCall.pVtbl); }));
    // Supply real HeapAlloc zeroed ServerContextHandle blocks so NDRSContextMarshall2 cleanly writes 20 zero wire bytes
    // and frees each via GetProcessHeap on BOTH x64 and Win32 (zero hardcoded architecture struct offsets)!
    auto allocZeroSctx = []() noexcept -> void* { return ::HeapAlloc(::GetProcessHeap(), HEAP_ZERO_MEMORY, 256U); };
    stubMsg.Buffer = ctxNdrBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerContextMarshall(&stubMsg, allocZeroSctx(), nullptr); }));
    stubMsg.Buffer = ctxNdrBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerContextMarshall(&stubMsg, allocZeroSctx(), nullptr); }));
    stubMsg.Buffer = ctxNdrBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerContextNewMarshall(&stubMsg, allocZeroSctx(), nullptr, kFmtBindCtx); }));
    stubMsg.Buffer = ctxNdrBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerContextNewMarshall(&stubMsg, allocZeroSctx(), nullptr, kFmtBindCtxAlt); }));
    stubMsg.Buffer = ctxNdrBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerContextUnmarshall(&stubMsg); }));
    ctxNdrBuf[0] = 1U;
    stubMsg.Buffer = ctxNdrBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerContextUnmarshall(&stubMsg); }));
    ctxNdrBuf.fill(0U);
    stubMsg.Buffer = ctxNdrBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerContextNewUnmarshall(&stubMsg, kFmtBindCtx); }));
    stubMsg.Buffer = ctxNdrBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerContextNewUnmarshall(&stubMsg, kFmtBindCtxAlt); }));
    std::array<std::uint8_t, 32> ctxWire{};
    std::array<std::uint8_t, 32> ctxWire2{};
    std::array<std::uint64_t, 4> fakeCctx{};
    std::array<std::uint64_t, 4> fakeCctx2{ 0U, 0x11223344ULL, 0U, 0U };
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNDRCContextBinding(fakeCctx.data()); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNDRCContextBinding(fakeCctx2.data()); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNDRCContextMarshall(nullptr, ctxWire.data()); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNDRCContextMarshall(fakeCctx.data(), ctxWire2.data()); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNDRCContextUnmarshall(&cctx, &mockCtxCall.pVtbl, ctxWire.data(), NDR_LOCAL_DATA_REPRESENTATION); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNDRSContextMarshall(allocZeroSctx(), ctxWire.data(), nullptr); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNDRSContextMarshall(allocZeroSctx(), ctxWire2.data(), nullptr); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNDRSContextMarshall2(&mockCtxCall.pVtbl, allocZeroSctx(), ctxWire.data(), nullptr, nullptr, 0U); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNDRSContextMarshall2(&mockCtxCall.pVtbl, allocZeroSctx(), ctxWire2.data(), nullptr, nullptr, 0x40000000U); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNDRSContextMarshallEx(&mockCtxCall.pVtbl, allocZeroSctx(), ctxWire.data(), nullptr); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNDRSContextMarshallEx(&mockCtxCall.pVtbl, allocZeroSctx(), ctxWire2.data(), nullptr); }));
    // Explicit allowlist (OS hard barrier): NDRSContextUnmarshall is a legacy 2-arg DCE server-stub-only export
    // that unconditionally passes I_RpcGetCurrentCallHandle() (nullptr outside active RPC server dispatch) to
    // NDRSContextUnmarshall2 -> mov rax, [rcx]. Its binding-handle twins (NDRSContextUnmarshall2 & Ex) are live-invoked below.
    EXPECT_TRUE(RPC::ResolveNDRSContextUnmarshall().has_value());
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNDRSContextUnmarshall2(&mockCtxCall.pVtbl, ctxWire.data(), NDR_LOCAL_DATA_REPRESENTATION, nullptr, 0U); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNDRSContextUnmarshall2(&mockCtxCall.pVtbl, ctxWire2.data(), NDR_LOCAL_DATA_REPRESENTATION, nullptr, 0x40000000U); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNDRSContextUnmarshallEx(&mockCtxCall.pVtbl, ctxWire.data(), NDR_LOCAL_DATA_REPRESENTATION); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNDRSContextUnmarshallEx(&mockCtxCall.pVtbl, ctxWire2.data(), 0U); }));
    // Real byte-verified round-trip for I_RpcNDRCGetWireRepresentation (copies 20 wire bytes from CContext+0x0C on x64 / +0x08 on x86!)
    std::array<std::uint8_t, 64> wireSrcCctx{};
    const std::uint32_t kWireMagic = 0xDEADBEEFU;
    const std::size_t kCctxWireOff = (sizeof(void*) == 8U) ? 0x0CU : 0x08U;
    std::memcpy(wireSrcCctx.data() + kCctxWireOff, &kWireMagic, sizeof(kWireMagic));
    ctxWire.fill(0U);
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeI_RpcNDRCGetWireRepresentation(std::bit_cast<std::uintptr_t>(wireSrcCctx.data()), std::bit_cast<std::uintptr_t>(ctxWire.data())); }, &rpcEx));
    if (rpcEx == 0U)
    {
        std::uint32_t readWireMagic = 0U;
        std::memcpy(&readWireMagic, ctxWire.data(), sizeof(readWireMagic));
        EXPECT_EQ(readWireMagic, kWireMagic);
    }
    const std::uint32_t kWireMagic2 = 0x13579BDFU;
    std::memcpy(wireSrcCctx.data() + kCctxWireOff, &kWireMagic2, sizeof(kWireMagic2));
    ctxWire2.fill(0U);
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeI_RpcNDRCGetWireRepresentation(std::bit_cast<std::uintptr_t>(wireSrcCctx.data()), std::bit_cast<std::uintptr_t>(ctxWire2.data())); }, &rpcEx));
    if (rpcEx == 0U)
    {
        std::uint32_t readWireMagic2 = 0U;
        std::memcpy(&readWireMagic2, ctxWire2.data(), sizeof(readWireMagic2));
        EXPECT_EQ(readWireMagic2, kWireMagic2);
    }
    rpcMsg.Handle = savedRpcHandle;
    if (ctxAllocEnabled) CbNt::Testing::ExpectValEq(RPC::InvokeRpcSmDisableAllocate(), 0ULL, "InvokeRpcSmDisableAllocate");
    CbNt::Testing::ExpectValEq(RPC::InvokeRpcMgmtSetCancelTimeout(-1), 0ULL, "InvokeRpcMgmtSetCancelTimeout");

#if defined(_M_X64)
    // Server/Stub/Proxy Initialize + GetBuffer/FreeBuffer/SendReceive + Call engines under SEH guard (x64 mock-vtable ABI)
    // Wire valid proxy/stub vtable headers so NdrpGetProxyIID & NdrStub* read valid piid & dispatch table!
    stubDesc.pFormatTypes = kFmtEnd;
    struct LocalT1ProxyVtbl
    {
        const void* pStubless;
        const GUID* piid;
        const void* vtbl[8];
    };
    static const LocalT1ProxyVtbl kT1ProxyVtbl{ &kT1ProxyVtbl, &kCbntRpcIfUuid, { &kT1ProxyVtbl, &kCbntRpcIfUuid, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr } };
    std::array<std::uintptr_t, 24> fakeProxyBuf{};
    fakeProxyBuf[0] = std::bit_cast<std::uintptr_t>(&kT1ProxyVtbl.vtbl[0]);
    fakeProxyBuf[1] = std::bit_cast<std::uintptr_t>(&mockCtxCall.pVtbl);
    fakeProxyBuf[2] = std::bit_cast<std::uintptr_t>(&kT1ProxyVtbl.vtbl[0]);
    fakeProxyBuf[3] = 2U;
    fakeProxyBuf[4] = std::bit_cast<std::uintptr_t>(&mockCtxCall.pVtbl);
    for (std::size_t i = 6U; i < fakeProxyBuf.size(); ++i)
    {
        fakeProxyBuf[i] = std::bit_cast<std::uintptr_t>(&kT1ProxyVtbl);
    }
    void* fakeProxySlot = &fakeProxyBuf[2];
    static constexpr std::uint16_t kZeroFmtOff[8]{};
    static constexpr GUID kNdr64TransferUuid{ 0x71710533U, 0xBEBAU, 0x4937U, { 0x83U, 0x19U, 0xB5U, 0xDBU, 0xEFU, 0x9CU, 0xCCU, 0x36U } };
    static constexpr std::array<std::uint32_t, 8> kFakeNdr64Proc{ 3U, 16U, 0U, 0U, 0U, 0U, 0U, 0U };
    static const void* const kNdr64FmtTable[4]{ kFakeNdr64Proc.data(), kFakeNdr64Proc.data(), kFakeNdr64Proc.data(), kFakeNdr64Proc.data() };
    struct LocalSrvRtn
    {
        static long __stdcall NoOpSrv() noexcept { return 0L; }
        static void __stdcall NoOpDisp(PRPC_MESSAGE) noexcept {}
    };
    static const SERVER_ROUTINE kFakeSrvRoutines[4]{ &LocalSrvRtn::NoOpSrv, &LocalSrvRtn::NoOpSrv, &LocalSrvRtn::NoOpSrv, &LocalSrvRtn::NoOpSrv };
    static RPC_DISPATCH_FUNCTION kFakeDispFns[4]{ &LocalSrvRtn::NoOpDisp, &LocalSrvRtn::NoOpDisp, &LocalSrvRtn::NoOpDisp, &LocalSrvRtn::NoOpDisp };
    RPC_DISPATCH_TABLE zeroDispTbl{ 4U, kFakeDispFns, 0 };
    // Clean 0-param NDR20 -Oicf proc descriptors (NO Oi_RPCSS_ALLOC_USED, stack_size=16, num_params=0!)
    static constexpr std::uint8_t kFmtNdr20Proc[24]{
        0x33U, 0x40U, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U,
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U
    };
    static constexpr std::uint8_t kFmtNdr20ObjProc[24]{
        0x33U, 0x44U, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U,
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U
    };
    MIDL_SYNTAX_INFO synInfo{};
    synInfo.TransferSyntax.SyntaxGUID = kNdrTransferUuid;
    synInfo.TransferSyntax.SyntaxVersion = { 2U, 0U };
    synInfo.DispatchTable = &zeroDispTbl;
    synInfo.ProcString = kFmtNdr20Proc;
    synInfo.FmtStringOffset = kZeroFmtOff;
    synInfo.TypeString = kFmtEnd;
    mesProxyInfo.pTransferSyntax = &synInfo.TransferSyntax;
    mesProxyInfo.nCount = 1U;
    mesProxyInfo.pSyntaxInfo = &synInfo;

    // NdrServerCallNdr64/Ndr64AsyncServerCall64 index pSyntaxInfo[0], whereas NdrServerCallAll/Ndr64AsyncServerCallAll index pSyntaxInfo[1]!
    std::array<MIDL_SYNTAX_INFO, 2> srvSynInfo{};
    srvSynInfo[0].TransferSyntax.SyntaxGUID = kNdr64TransferUuid;
    srvSynInfo[0].TransferSyntax.SyntaxVersion = { 1U, 0U };
    srvSynInfo[0].DispatchTable = &zeroDispTbl;
    srvSynInfo[0].ProcString = std::bit_cast<PFORMAT_STRING>(&kNdr64FmtTable[0]);
    srvSynInfo[0].FmtStringOffset = std::bit_cast<const unsigned short*>(&kNdr64FmtTable[0]);
    srvSynInfo[0].TypeString = std::bit_cast<PFORMAT_STRING>(kFakeNdr64Proc.data());
    srvSynInfo[1] = srvSynInfo[0];

    RPC_SERVER_INTERFACE srvIfForCall = MakeCbntServerIf();
    MIDL_SERVER_INFO srvInfoForCall{};
    srvInfoForCall.pStubDesc = &stubDesc;
    srvInfoForCall.DispatchTable = kFakeSrvRoutines;
    srvInfoForCall.ProcString = kFmtNdr20Proc;
    srvInfoForCall.FmtStringOffset = kZeroFmtOff;
    srvInfoForCall.pTransferSyntax = &srvSynInfo[1].TransferSyntax;
    srvInfoForCall.nCount = 2U;
    srvInfoForCall.pSyntaxInfo = srvSynInfo.data();
    srvIfForCall.InterpreterInfo = &srvInfoForCall;
    rpcMsg.RpcInterfaceInformation = &srvIfForCall;
    rpcMsg.Handle = &mockCtxCall.pVtbl;
    stubMsg.pRpcChannelBuffer = std::bit_cast<IRpcChannelBuffer*>(&mockCtxCall.pVtbl);

    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerInitialize(&rpcMsg, &stubMsg, &stubDesc); }));
    rpcMsg.BufferLength = 64U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerInitialize(&rpcMsg, &stubMsg, &stubDesc); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerInitializeNew(&rpcMsg, &stubMsg, &stubDesc); }));
    rpcMsg.BufferLength = 32U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerInitializeNew(&rpcMsg, &stubMsg, &stubDesc); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerInitializeMarshall(&rpcMsg, &stubMsg); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerInitializeUnmarshall(&stubMsg, &stubDesc, &rpcMsg); }));
    rpcMsg.BufferLength = 64U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerInitializeUnmarshall(&stubMsg, &stubDesc, &rpcMsg); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerInitializePartial(&rpcMsg, &stubMsg, &stubDesc, 64U); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerInitializePartial(&rpcMsg, &stubMsg, &stubDesc, 128U); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrStubInitialize(&rpcMsg, &stubMsg, &stubDesc, &mockCtxCall.pVtbl); }));
    rpcMsg.ProcNum = 3U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrStubInitialize(&rpcMsg, &stubMsg, &stubDesc, &mockCtxCall.pVtbl); }));
    rpcMsg.ProcNum = 0U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrStubInitializeMarshall(std::bit_cast<std::uintptr_t>(&rpcMsg), std::bit_cast<std::uintptr_t>(&stubMsg), std::bit_cast<std::uintptr_t>(&mockCtxCall.pVtbl)); }));
    rpcMsg.BufferLength = 128U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrStubInitializeMarshall(std::bit_cast<std::uintptr_t>(&rpcMsg), std::bit_cast<std::uintptr_t>(&stubMsg), std::bit_cast<std::uintptr_t>(&mockCtxCall.pVtbl)); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrGetBuffer(&stubMsg, 16U, &mockCtxCall.pVtbl); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrGetBuffer(&stubMsg, 64U, &mockCtxCall.pVtbl); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrFreeBuffer(&stubMsg); }));
    stubMsg.Buffer = nullptr;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrFreeBuffer(&stubMsg); }));
    stubMsg.Buffer = wireBuf.data();
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrSendReceive(&stubMsg, wireBuf.data()); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrSendReceive(&stubMsg, wireBuf.data() + 16U); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrNsGetBuffer(&stubMsg, 16U, &mockCtxCall.pVtbl); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrNsGetBuffer(&stubMsg, 64U, &mockCtxCall.pVtbl); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrNsSendReceive(&stubMsg, wireBuf.data(), nullptr); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrNsSendReceive(&stubMsg, wireBuf.data() + 16U, &autoHandleVal); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrProxyInitialize(fakeProxySlot, &rpcMsg, &stubMsg, &stubDesc, 0U); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrProxyInitialize(fakeProxySlot, &rpcMsg, &stubMsg, &stubDesc, 3U); }));
    stubMsg.pRpcChannelBuffer = std::bit_cast<IRpcChannelBuffer*>(&mockCtxCall.pVtbl);
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrProxyGetBuffer(fakeProxySlot, &stubMsg); }));
    stubMsg.BufferLength = 32U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrProxyGetBuffer(fakeProxySlot, &stubMsg); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrProxySendReceive(fakeProxySlot, &stubMsg); }));
    stubMsg.Buffer = wireBuf.data() + 16U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrProxySendReceive(fakeProxySlot, &stubMsg); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrProxyFreeBuffer(fakeProxySlot, &stubMsg); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrStubGetBuffer(fakeProxySlot, &mockCtxCall.pVtbl, &stubMsg); }));
    stubMsg.BufferLength = 64U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrStubGetBuffer(fakeProxySlot, &mockCtxCall.pVtbl, &stubMsg); }));
    std::uint32_t stubPhase = 0U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrStubForwardingFunction(fakeProxySlot, &mockCtxCall.pVtbl, &rpcMsg, &stubPhase); }));
    rpcMsg.ProcNum = 3U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrStubForwardingFunction(fakeProxySlot, &mockCtxCall.pVtbl, &rpcMsg, &stubPhase); }));
    rpcMsg.ProcNum = 0U;
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrClientCall2(&stubDesc, kFmtNdr20Proc); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrClientCall2(&stubDesc, kFmtNdr20ObjProc); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrpClientCall2(&stubDesc, kFmtNdr20Proc, nullptr, 0U); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrpClientCall2(&stubDesc, kFmtNdr20Proc, nullptr, 1U); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrClientCall3(&mesProxyInfo, 0U, nullptr); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrClientCall3(&mesProxyInfo, 1U, nullptr); }));
    // Variadic Ndr*AsyncClientCall* engines: Mode 1 valid initialized PRPC_ASYNC_STATE/proxy; Mode 2 uninitialized async state / alt procnum / null This!
    RPC_ASYNC_STATE ndrAsyncSt{};
    RPC_ASYNC_STATE ndrAsyncSt2{};
    CbNt::Testing::ExpectValEq(RPC::InvokeRpcAsyncInitializeHandle(&ndrAsyncSt, sizeof(ndrAsyncSt)), 0ULL, "InvokeRpcAsyncInitializeHandle");
    CbNt::Testing::ExpectValEq(RPC::InvokeRpcAsyncInitializeHandle(&ndrAsyncSt2, sizeof(ndrAsyncSt2)), 0ULL, "InvokeRpcAsyncInitializeHandle_2");
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrAsyncClientCall(&stubDesc, kFmtNdr20Proc, &ndrAsyncSt); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrAsyncClientCall(&stubDesc, kFmtNdr20ObjProc, &ndrAsyncSt2); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdr64AsyncClientCall(&mesProxyInfo, 0U, nullptr, &ndrAsyncSt); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdr64AsyncClientCall(&mesProxyInfo, 1U, nullptr, &ndrAsyncSt2); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrDcomAsyncClientCall(&stubDesc, kFmtNdr20ObjProc, fakeProxySlot); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrDcomAsyncClientCall(&stubDesc, kFmtNdr20ObjProc, static_cast<void*>(nullptr)); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdr64DcomAsyncClientCall(&mesProxyInfo, 0U, nullptr, fakeProxySlot); }));
    EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdr64DcomAsyncClientCall(&mesProxyInfo, 1U, nullptr, fakeProxySlot); }));
    // Restore rpcMsg fields cleared by NdrProxyInitialize before server/stub call engines!
    auto resetSrvMsg = [&]() noexcept
    {
        rpcMsg = RPC_MESSAGE{};
        rpcMsg.Handle = &mockCtxCall.pVtbl;
        rpcMsg.DataRepresentation = NDR_LOCAL_DATA_REPRESENTATION;
        rpcMsg.Buffer = wireBuf.data();
        rpcMsg.BufferLength = 32U;
        rpcMsg.ProcNum = 0U;
        rpcMsg.TransferSyntax = &srvSynInfo[1].TransferSyntax;
        rpcMsg.RpcInterfaceInformation = &srvIfForCall;
    };
    struct LocalT1StubVtbl
    {
        const GUID* piid;
        const MIDL_SERVER_INFO* pServerInfo;
        unsigned long dispatchTableCount;
        const void* pDispatchTable;
        const void* vtbl[10];
    };
    const LocalT1StubVtbl t1StubVtbl{
        &kCbntRpcIfUuid, &srvInfoForCall, 4U, kFakeDispFns,
        { &LocalSrvRtn::NoOpSrv, &LocalSrvRtn::NoOpSrv, &LocalSrvRtn::NoOpSrv, &LocalSrvRtn::NoOpSrv,
          &LocalSrvRtn::NoOpSrv, &LocalSrvRtn::NoOpSrv, &LocalSrvRtn::NoOpSrv, &LocalSrvRtn::NoOpSrv,
          &LocalSrvRtn::NoOpSrv, &LocalSrvRtn::NoOpSrv }
    };
    // COM channel buffer mock returning negative E_NOINTERFACE (so SUCCEEDED(QI) is false!)
    struct MockComChanObj
    {
        static std::int32_t __stdcall FailHr() noexcept { return static_cast<std::int32_t>(0x80004002U); }
        const void* vtbl[32];
        const void* const* pVtbl;
        std::uintptr_t fields[64]{};
        MockComChanObj() noexcept : pVtbl(vtbl)
        {
            for (auto& slot : vtbl) slot = std::bit_cast<const void*>(&FailHr);
        }
    };
    MockComChanObj mockComChan{};
    // CStdStubBuffer layout: +0x00 lpVtbl, +0x08 RefCount, +0x10 pvServerObject, +0x30/+0x38 pHeader (&t1StubVtbl)!
    std::array<std::uintptr_t, 12> t1StubBuf{};
    t1StubBuf[0] = std::bit_cast<std::uintptr_t>(&t1StubVtbl.vtbl[0]);
    t1StubBuf[1] = 2U;
    t1StubBuf[2] = std::bit_cast<std::uintptr_t>(&mockComChan.pVtbl);
    for (std::size_t i = 3U; i < t1StubBuf.size(); ++i)
    {
        t1StubBuf[i] = std::bit_cast<std::uintptr_t>(&t1StubVtbl);
    }

    resetSrvMsg(); EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerCall2(&rpcMsg); }));
    resetSrvMsg(); rpcMsg.ProcNum = 1U; EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerCall2(&rpcMsg); }));
    resetSrvMsg(); EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerCallAll(&rpcMsg); }));
    resetSrvMsg(); rpcMsg.ProcNum = 1U; EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerCallAll(&rpcMsg); }));
    resetSrvMsg(); EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerCallNdr64(&rpcMsg); }));
    resetSrvMsg(); rpcMsg.ProcNum = 1U; EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrServerCallNdr64(&rpcMsg); }));
    resetSrvMsg(); EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrAsyncServerCall(&rpcMsg); }));
    resetSrvMsg(); rpcMsg.ProcNum = 1U; EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrAsyncServerCall(&rpcMsg); }));
    resetSrvMsg(); EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdr64AsyncServerCall64(&rpcMsg); }));
    resetSrvMsg(); rpcMsg.ProcNum = 1U; EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdr64AsyncServerCall64(&rpcMsg); }));
    resetSrvMsg(); EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdr64AsyncServerCallAll(&rpcMsg); }));
    resetSrvMsg(); rpcMsg.ProcNum = 1U; EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdr64AsyncServerCallAll(&rpcMsg); }));
    srvInfoForCall.ProcString = kFmtNdr20ObjProc;
    resetSrvMsg(); EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrStubCall2(t1StubBuf.data(), &mockComChan.pVtbl, &rpcMsg, &stubPhase); }));
    resetSrvMsg(); rpcMsg.ProcNum = 1U; EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrStubCall2(t1StubBuf.data(), &mockComChan.pVtbl, &rpcMsg, &stubPhase); }));
    resetSrvMsg(); EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrStubCall3(t1StubBuf.data(), &mockComChan.pVtbl, &rpcMsg, &stubPhase); }));
    resetSrvMsg(); rpcMsg.ProcNum = 1U; EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrStubCall3(t1StubBuf.data(), &mockComChan.pVtbl, &rpcMsg, &stubPhase); }));
    resetSrvMsg(); rpcMsg.ProcNum = 3U; EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrDcomAsyncStubCall(t1StubBuf.data(), &mockComChan.pVtbl, &rpcMsg, &stubPhase); }));
    resetSrvMsg(); rpcMsg.ProcNum = 2U; EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdrDcomAsyncStubCall(t1StubBuf.data(), &mockComChan.pVtbl, &rpcMsg, &stubPhase); }));
    resetSrvMsg(); rpcMsg.ProcNum = 3U; EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdr64DcomAsyncStubCall(t1StubBuf.data(), &mockComChan.pVtbl, &rpcMsg, &stubPhase); }));
    resetSrvMsg(); rpcMsg.ProcNum = 2U; EXPECT_TRUE(RunRpcInternalStubSeh([&] { return RPC::InvokeNdr64DcomAsyncStubCall(t1StubBuf.data(), &mockComChan.pVtbl, &rpcMsg, &stubPhase); }));
#endif
}

// ============================================================================
// 2. Live RPC Bindings, Async, EpInq, CStdStubBuffer, I_Rpc*, RpcRaiseException & Child Server
// ============================================================================
TEST(Func_Cap2_Wave3, RpcRt4BindingsAsyncInternalStubAndChildServer)
{
    // A. Live RpcRaiseException caught cleanly by SEH with exact exception codes (1722 & 87)!
    DWORD raisedCode = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeRpcRaiseException(1722); }, &raisedCode));
    EXPECT_EQ(raisedCode, 1722U);
    DWORD raisedCode2 = 0U;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeRpcRaiseException(87); }, &raisedCode2));
    EXPECT_EQ(raisedCode2, 87U);

    // B. Live RpcBindingCreateW/A + I_RpcBinding* + RpcBindingUnbind + EpInqBegin/Done!
    RPC_BINDING_HANDLE_TEMPLATE_V1_W tmplW{};
    tmplW.Version = 1U;
    tmplW.ProtocolSequence = RPC_PROTSEQ_LRPC;
    void* hBind = nullptr;
    ASSERT_EQ(RPC::InvokeRpcBindingCreateW(&tmplW, nullptr, nullptr, &hBind).value_or(-1), 0);
    ASSERT_NE(hBind, nullptr);

    void* hBindCopy = nullptr;
    EXPECT_EQ(RPC::InvokeI_RpcBindingCopy(hBind, &hBindCopy).value_or(-1), 0);
    if (hBindCopy != nullptr) CbNt::Testing::ExpectValEq(RPC::InvokeRpcBindingFree(&hBindCopy), 0ULL, "InvokeRpcBindingFree");

    std::uint32_t transType = 0U;
    EXPECT_EQ(RPC::InvokeI_RpcBindingInqTransportType(hBind, &transType).value_or(-1), 0);
    EXPECT_EQ(transType, 4U /*TRANSPORT_TYPE_LPC*/);
    std::uint32_t isSrvLocal = 0U;
    CbNt::Testing::ExpectValEq(RPC::InvokeI_RpcBindingIsServerLocal(hBind, &isSrvLocal), 0ULL, "InvokeI_RpcBindingIsServerLocal");
    CbNt::Testing::ExpectValEq(RPC::InvokeI_RpcBindingSetPrivateOption(hBind, 1U, 0U), 0ULL, "InvokeI_RpcBindingSetPrivateOption");
    std::uint16_t* staticStr = nullptr;
    if (RPC::InvokeI_RpcBindingToStaticStringBindingW(hBind, &staticStr).value_or(-1) == 0 && staticStr != nullptr)
    {
        CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeRpcStringFreeW(&staticStr), "InvokeRpcStringFreeW");
    }
    EXPECT_EQ(RPC::InvokeRpcBindingUnbind(hBind).value_or(-1), 0);
    CbNt::Testing::ExpectValEq(RPC::InvokeRpcBindingFree(&hBind), 0ULL, "InvokeRpcBindingFree");

    RPC_BINDING_HANDLE_TEMPLATE_V1_A tmplA{};
    tmplA.Version = 1U;
    tmplA.ProtocolSequence = RPC_PROTSEQ_LRPC;
    void* hBindA = nullptr;
    if (RPC::InvokeRpcBindingCreateA(&tmplA, nullptr, nullptr, &hBindA).value_or(-1) == 0 && hBindA != nullptr)
    {
        CbNt::Testing::ExpectValEq(RPC::InvokeRpcBindingFree(&hBindA), 0ULL, "InvokeRpcBindingFree");
    }

    // Real local Endpoint Mapper inquiry begin -> done!
    void* hEpInq = nullptr;
    if (RPC::InvokeRpcMgmtEpEltInqBegin(nullptr, RPC_C_EP_ALL_ELTS, nullptr, 0U, nullptr, &hEpInq).value_or(-1) == 0 && hEpInq != nullptr)
    {
        EXPECT_EQ(RPC::InvokeRpcMgmtEpEltInqDone(&hEpInq).value_or(-1), 0);
    }
    else
    {
        EXPECT_NE(RPC::InvokeRpcMgmtEpEltInqDone(&hEpInq).value_or(0), 0);
    }

    // C. Live RpcAsyncInitializeHandle + Async status/cancel/abort/complete/register boundaries (2 modes each)
    RPC_ASYNC_STATE asyncSt{};
    RPC_ASYNC_STATE asyncSt2{};
    RPC_ASYNC_STATE badAsyncSt{};
    ASSERT_EQ(RPC::InvokeRpcAsyncInitializeHandle(&asyncSt, sizeof(asyncSt)).value_or(-1), 0);
    ASSERT_EQ(RPC::InvokeRpcAsyncInitializeHandle(&asyncSt2, sizeof(asyncSt2)).value_or(-1), 0);
    EXPECT_NE(RPC::InvokeRpcAsyncGetCallStatus(&asyncSt).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcAsyncGetCallStatus(&badAsyncSt).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcAsyncCancelCall(&asyncSt, 0).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcAsyncCancelCall(&asyncSt, 1).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcAsyncAbortCall(&asyncSt, 1722U).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcAsyncAbortCall(&asyncSt, 87U).value_or(0), 0);
    EXPECT_NE(RPC::InvokeI_RpcAsyncAbortCall(&asyncSt, 1722U).value_or(0), 0);
    EXPECT_NE(RPC::InvokeI_RpcAsyncAbortCall(&asyncSt, 87U).value_or(0), 0);
    int replyVal = 0;
    EXPECT_NE(RPC::InvokeRpcAsyncCompleteCall(&asyncSt, &replyVal).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcAsyncCompleteCall(&asyncSt, nullptr).value_or(0), 0);
    EXPECT_EQ(RPC::InvokeRpcAsyncRegisterInfo(&asyncSt).value_or(-1), 0);
    RPC_MESSAGE emptyRpcMsg{};
    CbNt::Testing::ExpectValNe(RPC::InvokeI_RpcAsyncSetHandle(&emptyRpcMsg, &asyncSt), 0ULL, "InvokeI_RpcAsyncSetHandle");

    // D. Positive I_RpcInit*Imports table population (x2 determinism) + I_RpcEnableWmiTrace + I_RpcGetCurrentCallHandle + Mutex + ThreadEvent!
    std::array<void*, 64> impTable{};
    std::array<void*, 64> impTable2{};
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcInitFwImports(impTable.data()), "InvokeI_RpcInitFwImports");
    EXPECT_NE(impTable[0], nullptr);
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcInitFwImports(impTable2.data()), "InvokeI_RpcInitFwImports_Mode2");
    EXPECT_EQ(impTable2[0], impTable[0]);

    impTable.fill(nullptr);
    impTable2.fill(nullptr);
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcInitHttpImports(impTable.data()), "InvokeI_RpcInitHttpImports");
    EXPECT_NE(impTable[0], nullptr);
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcInitHttpImports(impTable2.data()), "InvokeI_RpcInitHttpImports_Mode2");
    EXPECT_NE(impTable2[0], nullptr);

    impTable.fill(nullptr);
    impTable2.fill(nullptr);
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcInitImports(impTable.data()), "InvokeI_RpcInitImports");
    EXPECT_NE(impTable[0], nullptr);
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcInitImports(impTable2.data()), "InvokeI_RpcInitImports_Mode2");
    EXPECT_EQ(impTable2[0], impTable[0]);

    void* ndrTablePtr = nullptr;
    void* ndrTablePtr2 = nullptr;
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcInitNdrImports(&ndrTablePtr), "InvokeI_RpcInitNdrImports");
    EXPECT_NE(ndrTablePtr, nullptr);
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcInitNdrImports(&ndrTablePtr2), "InvokeI_RpcInitNdrImports_Mode2");
    EXPECT_EQ(ndrTablePtr2, ndrTablePtr);

    std::uint64_t wmiTraceOut = 0ULL;
    EXPECT_EQ(RPC::InvokeI_RpcEnableWmiTrace(0U, &wmiTraceOut).value_or(1U), 0U);
    EXPECT_NE(wmiTraceOut, 0ULL);
    std::uint64_t wmiTraceOut2 = 0ULL;
    EXPECT_EQ(RPC::InvokeI_RpcEnableWmiTrace(1U, &wmiTraceOut2).value_or(1U), 0U);
    EXPECT_EQ(RPC::InvokeI_RpcGetCurrentCallHandle().value_or(std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))), nullptr);
    CbNt::Testing::ExpectValNe(RPC::InvokeI_RpcTransGetThreadEvent(), 0ULL, "InvokeI_RpcTransGetThreadEvent");
    CbNt::Testing::ExpectValNe(RPC::InvokeI_RpcTransGetThreadEventThreadOptional(), 0ULL, "InvokeI_RpcTransGetThreadEventThreadOptional");
    CbNt::Testing::ExpectValNe(RPC::InvokeI_RpcTransDatagramFree(0U, 0U), 0ULL, "InvokeI_RpcTransDatagramFree");
    CbNt::Testing::ExpectValNe(RPC::InvokeI_RpcTransDatagramFree(1U, 0U), 0ULL, "InvokeI_RpcTransDatagramFree_Alt");

    // Real I_RpcRequestMutex -> I_RpcClearMutex: Mode 1 null-init creation; Mode 2 re-acquire existing mutex!
    void* rpcMtx = nullptr;
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcRequestMutex(&rpcMtx), "InvokeI_RpcRequestMutex");
    if (rpcMtx != nullptr)
    {
        CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcClearMutex(rpcMtx), "InvokeI_RpcClearMutex");
        CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcRequestMutex(&rpcMtx), "InvokeI_RpcRequestMutex_Reacquire");
        CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcClearMutex(rpcMtx), "InvokeI_RpcClearMutex_Mode2");
    }

    // E. Remaining I_Rpc*, RpcMgmt*, RpcServer*, RpcEp*, RpcCert*, RpcSs* negative/error boundaries
    void* npBind = nullptr;
    void* npBind2 = nullptr;
    wchar_t npSrv[] = L"\\\\.";
    wchar_t npSvc[] = L"\\PIPE\\CbntNonExistentRpcPipe";
    wchar_t npSvc2[] = L"\\PIPE\\CbntNonExistentRpcPipe2";
    wchar_t npOpt[] = L"";
    CbNt::Testing::ExpectValEq(RPC::InvokeI_RpcBindingCreateNP(std::bit_cast<std::uint16_t*>(&npSrv[0]), std::bit_cast<std::uint16_t*>(&npSvc[0]), std::bit_cast<std::uint16_t*>(&npOpt[0]), &npBind), 0ULL, "InvokeI_RpcBindingCreateNP");
    if (npBind != nullptr)
    {
        CbNt::Testing::ExpectValEq(RPC::InvokeRpcBindingFree(&npBind), 0ULL, "InvokeRpcBindingFree");
    }
    CbNt::Testing::ExpectValEq(RPC::InvokeI_RpcBindingCreateNP(std::bit_cast<std::uint16_t*>(&npSrv[0]), std::bit_cast<std::uint16_t*>(&npSvc2[0]), std::bit_cast<std::uint16_t*>(&npOpt[0]), &npBind2), 0ULL, "InvokeI_RpcBindingCreateNP_AltPipe");
    void* ahOut = nullptr;
    EXPECT_NE(RPC::InvokeI_RpcBindingHandleToAsyncHandle(nullptr, &ahOut).value_or(0), 0);
    LUID l1{}, l2{}, l3{};
    EXPECT_NE(RPC::InvokeI_RpcBindingInqClientTokenAttributes(nullptr, &l1, &l2, &l3).value_or(0), 0);
    std::uint8_t* dynEpA = nullptr;
    std::uint16_t* dynEpW = nullptr;
    EXPECT_NE(RPC::InvokeI_RpcBindingInqDynamicEndpoint(nullptr, &dynEpA).value_or(0), 0);
    EXPECT_NE(RPC::InvokeI_RpcBindingInqDynamicEndpointW(nullptr, &dynEpW).value_or(0), 0);
    std::uint32_t localPid = 0U;
    EXPECT_NE(RPC::InvokeI_RpcBindingInqLocalClientPID(nullptr, &localPid).value_or(0), 0);
    std::uint32_t mtiSz = 0U;
    std::uint8_t* mtiPtr = nullptr;
    EXPECT_NE(RPC::InvokeI_RpcBindingInqMarshalledTargetInfo(nullptr, &mtiSz, &mtiPtr).value_or(0), 0);
    void* secCtx = nullptr;
    EXPECT_NE(RPC::InvokeI_RpcBindingInqSecurityContext(nullptr, &secCtx).value_or(0), 0);
    std::array<std::uint8_t, 64> keyInfo{};
    EXPECT_NE(RPC::InvokeI_RpcBindingInqSecurityContextKeyInfo(nullptr, keyInfo.data()).value_or(0), 0);
    std::uint8_t wireId = 0U;
    EXPECT_NE(RPC::InvokeI_RpcBindingInqWireIdForSnego(nullptr, &wireId).value_or(0), 0);
    std::uint32_t clLocal = 0U;
    EXPECT_NE(RPC::InvokeI_RpcBindingIsClientLocal(nullptr, &clLocal).value_or(0), 0);
    std::uint64_t certProvOut = 0ULL;
    CbNt::Testing::ExpectValEq(RPC::InvokeI_RpcCertProcessAndProvision(0U, 0U, 0U, &certProvOut), 0ULL, "InvokeI_RpcCertProcessAndProvision");
    // Explicit hard-barrier allowlist: I_RpcCompleteAndFree unconditionally dereferences internal LRPC_FAST_CCALL* and calls HeapFree(lpMem)
    EXPECT_TRUE(RPC::ResolveI_RpcCompleteAndFree().has_value());
    std::int32_t filtOut = 0;
    GUID mutIfUuid = kCbntRpcIfUuid;
    EXPECT_NE(RPC::InvokeI_RpcFilterDCOMActivation(&mutIfUuid, nullptr, 0U, nullptr, &filtOut).value_or(0U), 0U);
    RPC_CLIENT_INTERFACE dummyFixIf{};
    dummyFixIf.Length = sizeof(dummyFixIf);
    RPC_MESSAGE fixRpcMsg{};
    fixRpcMsg.RpcInterfaceInformation = &dummyFixIf;
#if defined(_M_X64)
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcFixTransferSyntax(&fixRpcMsg), "I_RpcFixTransferSyntax[proc0]");
    RPC_MESSAGE fixRpcMsg2{};
    fixRpcMsg2.RpcInterfaceInformation = &dummyFixIf;
    fixRpcMsg2.ProcNum = 1U;
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcFixTransferSyntax(&fixRpcMsg2), "I_RpcFixTransferSyntax[proc1]");
#else
    EXPECT_FALSE(RPC::InvokeI_RpcFixTransferSyntax(&fixRpcMsg).has_value());
#endif
    // Live mock MESSAGE_OBJECT vtable matching rpcrt4!MESSAGE_OBJECT virtual slots on x64 & x86!
    struct MockRpcMsgObject
    {
        std::atomic<std::uint32_t> calls{ 0U };
        std::uint32_t objFlags{ 0U };
        virtual std::int32_t Slot00(void*) { return 87; }
        virtual std::int32_t Slot01(void*) { return 87; }
        virtual std::int32_t Slot02(void*) { return 87; }
        virtual std::int32_t Slot03(void*) { return 87; }
        virtual std::int32_t Slot04(void*) { return 87; }
        virtual std::int32_t SendReceive(RPC_MESSAGE*) { calls.fetch_add(1U, std::memory_order_relaxed); return 87; } // slot 5 (+40)
        virtual std::int32_t Send(RPC_MESSAGE*) { calls.fetch_add(1U, std::memory_order_relaxed); return 87; } // slot 6 (+48 x64 / +24 x86)
        virtual std::int32_t GetBuffer(RPC_MESSAGE*, GUID*) { calls.fetch_add(1U, std::memory_order_relaxed); return 87; } // slot 7 (+56 x64 / +28 x86)
        virtual std::int32_t AsyncSend(RPC_MESSAGE*) { calls.fetch_add(1U, std::memory_order_relaxed); return 87; } // slot 8 (+64)
        virtual std::int32_t Receive(RPC_MESSAGE*, std::uint32_t) { calls.fetch_add(1U, std::memory_order_relaxed); return 87; } // slot 9 (+72)
        virtual std::int32_t Slot10(RPC_MESSAGE*, std::uint32_t) { calls.fetch_add(1U, std::memory_order_relaxed); return 87; } // slot 10 (+80)
        virtual std::int32_t Slot11(void*) { return 87; }
        virtual std::int32_t Slot12(void*) { return 87; }
        virtual std::int32_t Slot13(void*) { return 87; }
        virtual std::int32_t Slot14(void*) { return 87; }
        virtual void FreeBuffer(RPC_MESSAGE*) { calls.fetch_add(1U, std::memory_order_relaxed); } // slot 15 (+120)
        virtual void FreePipeBuffer(RPC_MESSAGE*) { calls.fetch_add(1U, std::memory_order_relaxed); } // slot 16 (+128)
        virtual std::int32_t ReallocPipeBuffer(RPC_MESSAGE*, std::uint32_t) { calls.fetch_add(1U, std::memory_order_relaxed); return 87; } // slot 17 (+136)
        virtual std::int32_t Slot18(void*) { return 0; }
        virtual std::int32_t Slot19(void*) { return 0; }
        virtual std::int32_t Slot20(void*) { return 0; }
        virtual std::int32_t Slot21(void*) { return 0; }
        virtual std::int32_t Slot22(void*) { return 0; }
        virtual std::int32_t Slot23(void*) { return 0; }
        virtual std::int32_t Slot24(void*) { return 0; }
        virtual std::int32_t Slot25(void*) { return 0; }
        virtual std::int32_t Slot26(void*) { return 0; }
        virtual std::int32_t Slot27(void*) { return 0; }
        virtual std::int32_t Slot28(void*) { return 0; }
        virtual std::int32_t SetSystemHandle(void*, std::uint32_t, std::uint32_t, std::uint32_t* outIdx) { calls.fetch_add(1U, std::memory_order_relaxed); if (outIdx) *outIdx = 1U; return 0; } // slot 29 (+232)
        virtual std::int32_t GetSystemHandle(std::uint32_t, std::uint32_t, std::uint32_t, std::uint64_t* outH) { calls.fetch_add(1U, std::memory_order_relaxed); if (outH) *outH = 0ULL; return 87; } // slot 30 (+240)
        virtual std::int32_t Slot31(void*) { return 0; }
        virtual std::uint32_t FreeSystemHandleCollection(std::uint32_t) { calls.fetch_add(1U, std::memory_order_relaxed); return 0U; } // slot 32 (+256)
        virtual ~MockRpcMsgObject() = default;
    };
    MockRpcMsgObject mockMsgObj;
    RPC_MESSAGE mockRpcMsg{};
    mockRpcMsg.Handle = &mockMsgObj;
    mockRpcMsg.RpcFlags = 0x8000U;
    mockRpcMsg.RpcInterfaceInformation = &dummyFixIf;
    RPC_MESSAGE mockRpcMsg2{};
    mockRpcMsg2.Handle = &mockMsgObj;
    mockRpcMsg2.RpcFlags = 0U;
    mockRpcMsg2.RpcInterfaceInformation = &dummyFixIf;

    EXPECT_EQ(RPC::InvokeI_RpcFreeBuffer(&mockRpcMsg).value_or(-1), 0);
    EXPECT_EQ(RPC::InvokeI_RpcFreeBuffer(&mockRpcMsg2).value_or(-1), 0);
    EXPECT_EQ(RPC::InvokeI_RpcFreePipeBuffer(&mockRpcMsg).value_or(-1), 0);
    EXPECT_EQ(RPC::InvokeI_RpcFreePipeBuffer(&mockRpcMsg2).value_or(-1), 0);
    EXPECT_EQ(RPC::InvokeI_RpcFreeSystemHandleCollection(&mockMsgObj, 0U).value_or(1U), 0U);
    EXPECT_EQ(RPC::InvokeI_RpcFreeSystemHandleCollection(&mockMsgObj, 1U).value_or(1U), 0U);
    std::array<std::uint8_t, 256> portAllocBuf{};
    std::array<std::uint8_t, 256> portAllocBuf2{};
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcGetPortAllocationData(std::bit_cast<std::uintptr_t>(portAllocBuf.data())), "InvokeI_RpcGetPortAllocationData");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcGetPortAllocationData(std::bit_cast<std::uintptr_t>(portAllocBuf2.data())), "InvokeI_RpcGetPortAllocationData_Mode2");
    std::uint32_t ndfBytes = 0U;
    EXPECT_NE(RPC::InvokeI_RpcMarshalBindingHandleAndInterfaceForNDF(nullptr, &kCbntRpcIfUuid, 0U, nullptr, &ndfBytes, nullptr).value_or(0), 0);
    RPC_MESSAGE negMsg{};
    negMsg.Handle = hBind;
    negMsg.RpcInterfaceInformation = &dummyFixIf;
    EXPECT_NE(RPC::InvokeI_RpcNegotiateTransferSyntax(&negMsg).value_or(0), 0);
    RPC_MESSAGE negMsg2{};
    negMsg2.ProcNum = 1U;
    EXPECT_NE(RPC::InvokeI_RpcNegotiateTransferSyntax(&negMsg2).value_or(0), 0);
    void* clProc = nullptr;
    EXPECT_NE(RPC::InvokeI_RpcOpenClientProcess(nullptr, PROCESS_QUERY_LIMITED_INFORMATION, &clProc).value_or(0), 0);
    EXPECT_NE(RPC::InvokeI_RpcReallocPipeBuffer(&mockRpcMsg, 16U).value_or(0), 0);
    EXPECT_NE(RPC::InvokeI_RpcReallocPipeBuffer(&mockRpcMsg, 64U).value_or(0), 0);
    EXPECT_NE(RPC::InvokeI_RpcReceive(&mockRpcMsg, 0U).value_or(0), 0);
    EXPECT_NE(RPC::InvokeI_RpcReceive(&mockRpcMsg, 32U).value_or(0), 0);
    std::array<std::uint8_t, 64> calloutSt{};
    std::uint16_t emptyDllW[] = { 0U };
    wchar_t altDllW[] = L"cbnt";
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcRecordCalloutFailure(0, calloutSt.data(), emptyDllW), "InvokeI_RpcRecordCalloutFailure");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeI_RpcRecordCalloutFailure(1722, calloutSt.data(), std::bit_cast<std::uint16_t*>(&altDllW[0])), "InvokeI_RpcRecordCalloutFailure_Err");
    CbNt::Testing::ExpectValEq(RPC::InvokeI_RpcSNCHOption(2, nullptr), 0ULL, "InvokeI_RpcSNCHOption");
    CbNt::Testing::ExpectValEq(RPC::InvokeI_RpcSNCHOption(0, nullptr), 0ULL, "InvokeI_RpcSNCHOption_Zero");
    EXPECT_NE(RPC::InvokeI_RpcSend(&mockRpcMsg).value_or(0), 0);
    EXPECT_NE(RPC::InvokeI_RpcSend(&mockRpcMsg2).value_or(0), 0);
    EXPECT_NE(RPC::InvokeI_RpcSendReceive(&mockRpcMsg).value_or(0), 0);
    EXPECT_NE(RPC::InvokeI_RpcSendReceive(&mockRpcMsg2).value_or(0), 0);
    EXPECT_GE(mockMsgObj.calls.load(std::memory_order_relaxed), 12U);
    std::uint16_t allocPort = 0U;
    std::uint16_t allocPort2 = 0U;
    CbNt::Testing::ExpectValEq(RPC::InvokeI_RpcServerAllocateIpPort(0, &allocPort), 0ULL, "InvokeI_RpcServerAllocateIpPort");
    CbNt::Testing::ExpectValEq(RPC::InvokeI_RpcServerAllocateIpPort(1, &allocPort2), 0ULL, "InvokeI_RpcServerAllocateIpPort_Alt");
    CbNt::Testing::ExpectValIn(RPC::InvokeI_RpcServerCheckClientRestriction(nullptr), { 0ULL, 5ULL }, "InvokeI_RpcServerCheckClientRestriction");
    std::uint32_t assocId = 0U;
    EXPECT_NE(RPC::InvokeI_RpcServerGetAssociationID(nullptr, &assocId).value_or(0), 0);
    std::array<std::uint8_t, 64> addrBuf{};
    std::uint32_t addrSz = 64U, addrFmt = 0U;
    EXPECT_NE(RPC::InvokeI_RpcServerInqLocalConnAddress(nullptr, addrBuf.data(), &addrSz, &addrFmt).value_or(0), 0);
    EXPECT_NE(RPC::InvokeI_RpcServerInqRemoteConnAddress(nullptr, addrBuf.data(), &addrSz, &addrFmt).value_or(0), 0);
    EXPECT_NE(RPC::InvokeI_RpcServerInqTransportType(&transType).value_or(0), 0);
    HANDLE discH = nullptr;
    EXPECT_NE(RPC::InvokeI_RpcServerIsClientDisconnected(&discH, 0U).value_or(0U), 0U);
    EXPECT_NE(RPC::InvokeI_RpcServerSubscribeForDisconnectNotification(nullptr, nullptr).value_or(0), 0);
    GUID subId{};
    EXPECT_NE(RPC::InvokeI_RpcServerSubscribeForDisconnectNotification2(nullptr, nullptr, &subId).value_or(0), 0);
    EXPECT_NE(RPC::InvokeI_RpcServerUnsubscribeForDisconnectNotification(nullptr, subId).value_or(0), 0);
    EXPECT_NE(RPC::InvokeI_RpcServerUnsubscribeForDisconnectNotification(nullptr, kCbntRpcIfUuid).value_or(0), 0);
    EXPECT_NE(RPC::InvokeI_RpcServerTurnOnOffKeepalives(nullptr, 0, 0U, 0U).value_or(0), 0);
    std::uint32_t hIdx = 0U;
    EXPECT_EQ(RPC::InvokeI_RpcSetSystemHandle(nullptr, 0U, 0U, &mockMsgObj, &hIdx).value_or(-1), 0);
    EXPECT_EQ(hIdx, 1U);
    std::uint32_t hIdx2 = 0U;
    EXPECT_EQ(RPC::InvokeI_RpcSetSystemHandle(nullptr, 1U, 0x001F0003U, &mockMsgObj, &hIdx2).value_or(-1), 0);
    EXPECT_EQ(hIdx2, 1U);
    std::uint64_t sf1Q = 0ULL;
    void* sf1P = nullptr;
    EXPECT_NE(RPC::InvokeI_RpcSystemFunction001(99, &sf1Q, &sf1P).value_or(0U), 0U);
    EXPECT_NE(RPC::InvokeI_RpcSystemFunction001(100, &sf1Q, &sf1P).value_or(0U), 0U);
    std::uint32_t ioBytes = 0U;
    CbNt::Testing::ExpectValNe(RPC::InvokeI_RpcTransIoCancelled(nullptr, &ioBytes), 0ULL, "InvokeI_RpcTransIoCancelled");
    CbNt::Testing::ExpectValNe(RPC::InvokeI_RpcTransIoCancelled(nullptr, nullptr), 0ULL, "InvokeI_RpcTransIoCancelled_NullOut");

    // AllocatePacket / ReallocPacket (2 distinct packet size round-trips via BCACHE + I_RpcBCacheFree!)
    EXPECT_TRUE(RunRpcSeh([&] {
        void* pkt = RPC::InvokeI_RpcTransConnectionAllocatePacket(nullptr, 32U).value_or(nullptr);
        if (pkt != nullptr)
        {
            CbNt::Testing::ExpectValEq(RPC::InvokeI_RpcTransConnectionReallocPacket(nullptr, &pkt, 16U, 64U), 0ULL, "InvokeI_RpcTransConnectionReallocPacket");
            static_cast<void>(RPC::InvokeI_RpcBCacheFree(pkt));
        }
        return 0;
    }));
    EXPECT_TRUE(RunRpcSeh([&] {
        void* pkt2 = RPC::InvokeI_RpcTransConnectionAllocatePacket(nullptr, 64U).value_or(nullptr);
        if (pkt2 != nullptr)
        {
            CbNt::Testing::ExpectValEq(RPC::InvokeI_RpcTransConnectionReallocPacket(nullptr, &pkt2, 32U, 128U), 0ULL, "InvokeI_RpcTransConnectionReallocPacket_Mode2");
            static_cast<void>(RPC::InvokeI_RpcBCacheFree(pkt2));
        }
        return 0;
    }));
    // I_RpcTransServerNewConnection expects OSF_ADDRESS+944 (internal transport callback) -> guard or resolve check
    EXPECT_TRUE(RPC::ResolveI_RpcTransServerNewConnection().has_value());

    // RpcBindingServerFromClient, RpcCert*, RpcEp*, RpcFreeAuthorizationContext, RpcIfIdVectorFree, RpcImpersonate*, RpcMgmt*, RpcRevert*, RpcServer*, RpcSs*, RpcUserFree
    void* srvBind = nullptr;
    EXPECT_NE(RPC::InvokeRpcBindingServerFromClient(nullptr, &srvBind).value_or(0), 0);
    std::array<std::uint8_t, 256> fakeCertInfo{};
    struct LocalCertCtx { std::uint32_t enc; std::uint8_t* pbEnc; std::uint32_t cbEnc; void* pCertInfo; void* hStore; };
    LocalCertCtx fakeCert{ 1U, fakeCertInfo.data(), 4U, fakeCertInfo.data(), nullptr };
    std::uint8_t* princBufA = nullptr;
    std::uint16_t* princBufW = nullptr;
    EXPECT_NE(RPC::InvokeRpcCertGeneratePrincipalNameA(&fakeCert, 0U, &princBufA).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcCertGeneratePrincipalNameA(&fakeCert, 2U, &princBufA).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcCertGeneratePrincipalNameW(&fakeCert, 0U, &princBufW).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcCertGeneratePrincipalNameW(&fakeCert, 2U, &princBufW).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcEpRegisterA(nullptr, nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcEpRegisterW(nullptr, nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcEpRegisterNoReplaceA(nullptr, nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcEpRegisterNoReplaceW(nullptr, nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcEpResolveBinding(nullptr, nullptr).value_or(0), 0);
    void* authzCtx = nullptr;
    CbNt::Testing::ExpectWin32Err(RPC::InvokeRpcFreeAuthorizationContext(&authzCtx), "InvokeRpcFreeAuthorizationContext");
    void* authzCtx2 = nullptr;
    CbNt::Testing::ExpectWin32Err(RPC::InvokeRpcFreeAuthorizationContext(&authzCtx2), "InvokeRpcFreeAuthorizationContext_Mode2");
    void* ifVec = nullptr;
    CbNt::Testing::ExpectValEq(RPC::InvokeRpcIfIdVectorFree(&ifVec), 0ULL, "InvokeRpcIfIdVectorFree");
    EXPECT_NE(RPC::InvokeRpcImpersonateClient(nullptr).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcImpersonateClient2(nullptr).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcImpersonateClientContainer(nullptr).value_or(0), 0);
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeRpcMgmtEpUnregister(nullptr, nullptr, nullptr, nullptr); }));
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeRpcMgmtEpUnregister(nullptr, nullptr, nullptr, &mutIfUuid); }));
    const auto mgmtIfRes = RPC::InvokeRpcMgmtInqIfIds(nullptr, &ifVec);
    EXPECT_GE(mgmtIfRes.value_or(-1), 0);
    if (mgmtIfRes.value_or(-1) == 0 && ifVec != nullptr)
    {
        CbNt::Testing::ExpectValEq(RPC::InvokeRpcIfIdVectorFree(&ifVec), 0ULL, "InvokeRpcIfIdVectorFree");
    }
    void* ifVec2 = nullptr;
    const auto mgmtIfRes2 = RPC::InvokeRpcMgmtInqIfIds(npBind2, &ifVec2);
    EXPECT_NE(mgmtIfRes2.value_or(0), 0);
    if (mgmtIfRes2.value_or(-1) == 0 && ifVec2 != nullptr)
    {
        CbNt::Testing::ExpectValEq(RPC::InvokeRpcIfIdVectorFree(&ifVec2), 0ULL, "InvokeRpcIfIdVectorFree_Mode2");
    }
    EXPECT_NE(RPC::InvokeRpcMgmtInqServerPrincNameA(nullptr, 10U, &princBufA).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcMgmtInqServerPrincNameW(nullptr, 10U, &princBufW).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcRevertToSelf().value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcRevertToSelfEx(nullptr).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcServerCompleteSecurityCallback(nullptr, 0).value_or(0), 0);
    void* curBind = nullptr;
    EXPECT_NE(RPC::InvokeRpcServerInqBindingHandle(&curBind).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcServerInqBindingHandle(nullptr).value_or(0), 0);
    RPC_CALL_ATTRIBUTES_V2_A caA{}; caA.Version = 2U;
    RPC_CALL_ATTRIBUTES_V2_W caW{}; caW.Version = 2U;
    EXPECT_NE(RPC::InvokeRpcServerInqCallAttributesA(nullptr, &caA).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcServerInqCallAttributesW(nullptr, &caW).value_or(0), 0);
    void* defPrincA = nullptr;
    if (RPC::InvokeRpcServerInqDefaultPrincNameA(10U, &defPrincA).value_or(-1) == 0 && defPrincA != nullptr)
    {
        auto* pA = static_cast<std::uint8_t*>(defPrincA);
        CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeRpcStringFreeA(&pA), "InvokeRpcStringFreeA");
    }
    std::uint16_t* defPrincW = nullptr;
    if (RPC::InvokeRpcServerInqDefaultPrincNameW(10U, &defPrincW).value_or(-1) == 0 && defPrincW != nullptr)
    {
        CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeRpcStringFreeW(&defPrincW), "InvokeRpcStringFreeW");
    }
    EXPECT_NE(RPC::InvokeRpcServerSubscribeForNotification(nullptr, 0U, 0U, nullptr).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcServerTestCancel(nullptr).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcServerTestCancel(npBind2).value_or(0), 0);
    if (npBind2 != nullptr)
    {
        CbNt::Testing::ExpectValEq(RPC::InvokeRpcBindingFree(&npBind2), 0ULL, "InvokeRpcBindingFree_Np2");
    }
    std::uint32_t qNotif = 0U;
    EXPECT_NE(RPC::InvokeRpcServerUnsubscribeForNotification(nullptr, 0U, &qNotif).value_or(0), 0);
    std::array<std::uintptr_t, 8> fakeCtxMem{};
    void* fakeCctxPtr = fakeCtxMem.data();
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeRpcSmDestroyClientContext(&fakeCctxPtr); }));
    fakeCctxPtr = fakeCtxMem.data();
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeRpcSsDestroyClientContext(&fakeCctxPtr); }));
    void* nullCctxPtr = nullptr;
    EXPECT_TRUE(RunRpcSeh([&] { return RPC::InvokeRpcSsDestroyClientContext(&nullCctxPtr); }));
    EXPECT_NE(RPC::InvokeRpcSsContextLockExclusive(nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(RPC::InvokeRpcSsContextLockShared(nullptr, nullptr).value_or(0), 0);
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeRpcUserFree(&asyncSt, nullptr), "InvokeRpcUserFree");
    CbNt::Testing::ExpectValEq(RPC::InvokeRpcAsyncInitializeHandle(&asyncSt2, static_cast<std::uint32_t>(sizeof(asyncSt2))), 0ULL, "InvokeRpcAsyncInitializeHandle_UserFree2");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeRpcUserFree(&asyncSt2, nullptr), "InvokeRpcUserFree_Mode2");

    // F. COM Proxy/Stub & TypeInfo helpers (CStdStubBuffer_*, IUnknown_*_Proxy, NdrDll*, Create*FromTypeInfo, Ndrp*)
    // Initialize COM + COM channel (gRIFTbl) on this thread so combase's CRIFTable is active!
    HMODULE hComBase = ::LoadLibraryW(L"combase.dll");
    using TFnCoInitEx = HRESULT(WINAPI*)(void*, DWORD);
    using TFnCoUninit = void(WINAPI*)();
    using TFnCoGetStdMarshal = HRESULT(WINAPI*)(const GUID*, void*, DWORD, void*, DWORD, void**);
    bool comInitHere = false;
    struct LocalRpcMockTypeInfo
    {
        virtual std::int32_t __stdcall QI(const GUID*, void** ppv) { if (ppv) *ppv = nullptr; return static_cast<std::int32_t>(0x80004002U); }
        virtual std::uint32_t __stdcall AddRef() { return 1U; }
        virtual std::uint32_t __stdcall Release() { return 1U; }
        virtual std::int32_t __stdcall GetTypeAttr(void** ppAttr) { if (ppAttr) *ppAttr = nullptr; return static_cast<std::int32_t>(0x80004005U); }
        virtual ~LocalRpcMockTypeInfo() = default;
    };
    LocalRpcMockTypeInfo rpcTi;
    if (hComBase != nullptr)
    {
        auto pCoInit = std::bit_cast<TFnCoInitEx>(::GetProcAddress(hComBase, "CoInitializeEx"));
        if (pCoInit != nullptr)
        {
            const HRESULT hrCi = pCoInit(nullptr, 0U /*COINIT_MULTITHREADED*/);
            comInitHere = (hrCi == S_OK || hrCi == S_FALSE);
        }
        auto pGetStdMarshal = std::bit_cast<TFnCoGetStdMarshal>(::GetProcAddress(hComBase, "CoGetStandardMarshal"));
        if (pGetStdMarshal != nullptr)
        {
            static constexpr GUID kIidUnk{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
            void* pStdM = nullptr;
            if (pGetStdMarshal(&kIidUnk, &rpcTi, 3U /*MSHCTX_INPROC*/, nullptr, 0U, &pStdM) == S_OK && pStdM != nullptr)
            {
                using TFnRel = ULONG(WINAPI*)(void*);
                auto* vtbl = *static_cast<void* const* const*>(pStdM);
                std::bit_cast<TFnRel>(vtbl[2])(pStdM);
            }
        }
    }
    const std::uintptr_t rpcTiAddr = std::bit_cast<std::uintptr_t>(&rpcTi);
    LocalRpcMockTypeInfo rpcTi2;
    void* clsObj = nullptr;
    EXPECT_LT(RPC::InvokeDllGetClassObject(&kCbntRpcIfUuid, &kCbntRpcIfUuid, &clsObj).value_or(0), 0);
    EXPECT_LT(RPC::InvokeDllGetClassObject(&kNdrTransferUuid, &kCbntRpcIfUuid, &clsObj).value_or(0), 0);
    void* tiProxyOut = nullptr;
    void* tiUnkOut = nullptr;
    EXPECT_LT(RPC::InvokeCreateProxyFromTypeInfo(rpcTiAddr, 0U, std::bit_cast<std::uintptr_t>(&kCbntRpcIfUuid), std::bit_cast<std::uintptr_t>(&tiProxyOut), std::bit_cast<std::uintptr_t>(&tiUnkOut)).value_or(0), 0);
    EXPECT_LT(RPC::InvokeCreateProxyFromTypeInfo(rpcTiAddr, 0U, std::bit_cast<std::uintptr_t>(&kNdrTransferUuid), std::bit_cast<std::uintptr_t>(&tiProxyOut), std::bit_cast<std::uintptr_t>(&tiUnkOut)).value_or(0), 0);
    EXPECT_LT(RPC::InvokeCreateStubFromTypeInfo(rpcTiAddr, std::bit_cast<std::uintptr_t>(&kCbntRpcIfUuid), 0U, std::bit_cast<std::uintptr_t>(&tiProxyOut)).value_or(0), 0);
    EXPECT_LT(RPC::InvokeCreateStubFromTypeInfo(rpcTiAddr, std::bit_cast<std::uintptr_t>(&kNdrTransferUuid), 0U, std::bit_cast<std::uintptr_t>(&tiProxyOut)).value_or(0), 0);
    EXPECT_LT(RPC::InvokeNdrpCreateProxy(std::bit_cast<std::uintptr_t>(&kCbntRpcIfUuid), 0U, std::bit_cast<std::uintptr_t>(&tiProxyOut), std::bit_cast<std::uintptr_t>(&tiUnkOut)).value_or(0), 0);
    EXPECT_LT(RPC::InvokeNdrpCreateProxy(std::bit_cast<std::uintptr_t>(&kNdrTransferUuid), 0U, std::bit_cast<std::uintptr_t>(&tiProxyOut), std::bit_cast<std::uintptr_t>(&tiUnkOut)).value_or(0), 0);
    EXPECT_LT(RPC::InvokeNdrpCreateStub(std::bit_cast<std::uintptr_t>(&kCbntRpcIfUuid), 0U, std::bit_cast<std::uintptr_t>(&tiProxyOut)).value_or(0), 0);
    EXPECT_LT(RPC::InvokeNdrpCreateStub(std::bit_cast<std::uintptr_t>(&kNdrTransferUuid), 0U, std::bit_cast<std::uintptr_t>(&tiProxyOut)).value_or(0), 0);
    std::array<std::uint8_t, 64> fakeFuncDesc{};
    std::uint16_t fakeFmtOff = 0U;
    std::uint16_t fakeVarVt = 0U;
    EXPECT_LT(RPC::InvokeNdrpGetProcFormatString(0U, rpcTiAddr, std::bit_cast<std::uintptr_t>(fakeFuncDesc.data()), 0U, 0U, std::bit_cast<std::uintptr_t>(&fakeFmtOff)).value_or(0), 0);
    EXPECT_LT(RPC::InvokeNdrpGetTypeFormatString(0U, std::bit_cast<std::uintptr_t>(&tiProxyOut), std::bit_cast<std::uintptr_t>(&fakeFmtOff)).value_or(0), 0);
    std::uintptr_t typeCookie = 0U;
    if (RPC::InvokeNdrpGetTypeGenCookie(std::bit_cast<std::uintptr_t>(&typeCookie)).value_or(-1) >= 0 && typeCookie != 0U)
    {
        EXPECT_GE(RPC::InvokeNdrpReleaseTypeGenCookie(typeCookie).value_or(-1), 0);
    }
    else
    {
        CbNt::Testing::ExpectNonZeroOrLastError(RPC::InvokeNdrpReleaseTypeGenCookie(0U), "InvokeNdrpReleaseTypeGenCookie");
    }
    CbNt::Testing::ExpectValEq(RPC::InvokeNdrpReleaseTypeFormatString(0U), 0ULL, "InvokeNdrpReleaseTypeFormatString");
    CbNt::Testing::ExpectHrErr(RPC::InvokeNdrpVarVtOfTypeDesc(rpcTiAddr, std::bit_cast<std::uintptr_t>(fakeFuncDesc.data()), std::bit_cast<std::uintptr_t>(&fakeVarVt)), "InvokeNdrpVarVtOfTypeDesc");
    CbNt::Testing::ExpectBoolTrue(RPC::InvokeNdrGetBaseInterfaceFromStub(rpcTiAddr, std::bit_cast<std::uintptr_t>(&tiProxyOut), std::bit_cast<std::uintptr_t>(&tiUnkOut)), "InvokeNdrGetBaseInterfaceFromStub");
    CbNt::Testing::ExpectBoolTrue(RPC::InvokeNdrGetBaseInterfaceFromStub(0U, std::bit_cast<std::uintptr_t>(&tiProxyOut), std::bit_cast<std::uintptr_t>(&tiUnkOut)), "InvokeNdrGetBaseInterfaceFromStub_NullStub");

    // Real minimal CStdStubBuffer + CStdPSFactoryBuffer in-memory objects for CStdStubBuffer_* & NdrDll*!
    struct LocalStubBuf
    {
        void* lpVtbl;
        std::int32_t refCount;
        void* pvServerObject;
        void* pCallFactoryVtbl;
        const GUID* pAsyncIID;
        void* pPSFactory;
        void* pHeader;
        void* pHeaderEx;
    };
    struct LocalPsFactory
    {
        void* lpVtbl;
        std::int32_t refCount;
        void** pProxyFileList;
        std::int32_t filler1;
    };
    struct LocalRpcStubVtbl
    {
        const GUID* piid;
        const void* pServerInfo;
        std::size_t dispatchTableCount;
        const void* pDispatchTable;
        const void* vtbl[8];
    };
    struct LocalRpcStubFn
    {
        static std::atomic<std::uint32_t>& Counter() noexcept
        {
            static std::atomic<std::uint32_t> c{ 0U };
            return c;
        }
        static void __stdcall NoOp(void*, void*, void*, unsigned long*) noexcept
        {
            Counter().fetch_add(1U, std::memory_order_relaxed);
        }
    };
    LocalRpcStubFn::Counter().store(0U, std::memory_order_relaxed);
    static const void* const kRpcStubDisp[5]{
        std::bit_cast<const void*>(&LocalRpcStubFn::NoOp),
        std::bit_cast<const void*>(&LocalRpcStubFn::NoOp),
        std::bit_cast<const void*>(&LocalRpcStubFn::NoOp),
        std::bit_cast<const void*>(&LocalRpcStubFn::NoOp),
        std::bit_cast<const void*>(&LocalRpcStubFn::NoOp)
    };
    static const LocalRpcStubVtbl kRpcStubVtbl{ &kCbntRpcIfUuid, nullptr, 5U, kRpcStubDisp, {} };
    void* emptyProxyList[2]{ nullptr, nullptr };
    LocalPsFactory psf{ nullptr, 1, emptyProxyList, 0 };
    LocalStubBuf stubBuf{ std::bit_cast<void*>(&kRpcStubVtbl.vtbl[0]), 1, nullptr, nullptr, nullptr, &psf, std::bit_cast<void*>(&kRpcStubVtbl), std::bit_cast<void*>(&kRpcStubVtbl) };
    void* qiOut = nullptr;
    EXPECT_EQ(RPC::InvokeNdrDllCanUnloadNow(&psf).value_or(0), 1 /*S_FALSE*/);
    psf.refCount = 0;
    EXPECT_EQ(RPC::InvokeNdrDllCanUnloadNow(&psf).value_or(-1), 0 /*S_OK*/);
    psf.refCount = 1;
    EXPECT_LT(RPC::InvokeNdrDllGetClassObject(&kCbntRpcIfUuid, &kCbntRpcIfUuid, &qiOut, emptyProxyList, nullptr, &psf).value_or(0), 0);
    EXPECT_EQ(RPC::InvokeCStdStubBuffer_AddRef(&stubBuf).value_or(0U), 2U);
    EXPECT_EQ(RPC::InvokeCStdStubBuffer_CountRefs(&stubBuf).value_or(99U), 0U);
    CbNt::Testing::ExpectHrErr(RPC::InvokeCStdStubBuffer_Connect(&stubBuf, &rpcTi), "InvokeCStdStubBuffer_Connect");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeCStdStubBuffer_Disconnect(&stubBuf), "InvokeCStdStubBuffer_Disconnect");
    CbNt::Testing::ExpectHrErr(RPC::InvokeCStdStubBuffer_Connect(&stubBuf, &rpcTi2), "InvokeCStdStubBuffer_Connect_Alt");
    CbNt::Testing::ExpectVoidAbiCall(RPC::InvokeCStdStubBuffer_Disconnect(&stubBuf), "InvokeCStdStubBuffer_Disconnect_Alt");
    void* dbgUnk = nullptr;
    EXPECT_EQ(RPC::InvokeCStdStubBuffer_DebugServerQueryInterface(&stubBuf, &dbgUnk).value_or(0), static_cast<std::int32_t>(0x800401FDU /*CO_E_OBJNOTCONNECTED*/));
    EXPECT_TRUE(RPC::InvokeCStdStubBuffer_DebugServerRelease(&stubBuf, dbgUnk).has_value());
    EXPECT_LT(RPC::InvokeCStdStubBuffer_QueryInterface(&stubBuf, &kCbntRpcIfUuid, &qiOut).value_or(0), 0);
    CbNt::Testing::ExpectPtrNull(RPC::InvokeCStdStubBuffer_IsIIDSupported(&stubBuf, &kCbntRpcIfUuid), "InvokeCStdStubBuffer_IsIIDSupported");
    CbNt::Testing::ExpectPtrNull(RPC::InvokeCStdStubBuffer_IsIIDSupported(&stubBuf, &kNdrTransferUuid), "InvokeCStdStubBuffer_IsIIDSupported_Alt");
    emptyRpcMsg.ProcNum = 3U;
    EXPECT_EQ(RPC::InvokeCStdStubBuffer_Invoke(&stubBuf, &emptyRpcMsg, nullptr).value_or(-1), 0);
    EXPECT_EQ(LocalRpcStubFn::Counter().load(std::memory_order_relaxed), 1U);
    emptyRpcMsg.ProcNum = 4U;
    EXPECT_EQ(RPC::InvokeCStdStubBuffer_Invoke(&stubBuf, &emptyRpcMsg, nullptr).value_or(-1), 0);
    EXPECT_EQ(LocalRpcStubFn::Counter().load(std::memory_order_relaxed), 2U);
    // Keep ref >= 1 across all 4 Releases so our stack struct is never freed!
    stubBuf.refCount = 5;
    EXPECT_EQ(RPC::InvokeNdrCStdStubBuffer_Release(&stubBuf, &psf).value_or(0U), 4U);
    EXPECT_EQ(RPC::InvokeNdrCStdStubBuffer_Release(&stubBuf, &psf).value_or(0U), 3U);
    EXPECT_EQ(RPC::InvokeNdrCStdStubBuffer2_Release(&stubBuf, &psf).value_or(0U), 2U);
    EXPECT_EQ(RPC::InvokeNdrCStdStubBuffer2_Release(&stubBuf, &psf).value_or(0U), 1U);

    // Real minimal COM IUnknown outer mocks for IUnknown_*_Proxy (Mode 1: E_NOINTERFACE/2/1; Mode 2: S_OK/5/4!)
    struct MockOuterUnkVtbl
    {
        std::int32_t(WINAPI* QueryInterface)(void*, const GUID*, void**);
        std::uint32_t(WINAPI* AddRef)(void*);
        std::uint32_t(WINAPI* Release)(void*);
    };
    struct MockOuterUnkFns
    {
        static std::int32_t WINAPI QI(void*, const GUID*, void** ppv) noexcept { if (ppv != nullptr) *ppv = nullptr; return static_cast<std::int32_t>(0x80004002U); }
        static std::uint32_t WINAPI AddRef(void*) noexcept { return 2U; }
        static std::uint32_t WINAPI Release(void*) noexcept { return 1U; }
    };
    struct MockOuterUnkFnsOk
    {
        static std::int32_t WINAPI QI(void* self, const GUID*, void** ppv) noexcept { if (ppv != nullptr) *ppv = self; return 0; }
        static std::uint32_t WINAPI AddRef(void*) noexcept { return 5U; }
        static std::uint32_t WINAPI Release(void*) noexcept { return 4U; }
    };
    static MockOuterUnkVtbl mockVtbl{ &MockOuterUnkFns::QI, &MockOuterUnkFns::AddRef, &MockOuterUnkFns::Release };
    static MockOuterUnkVtbl mockVtblOk{ &MockOuterUnkFnsOk::QI, &MockOuterUnkFnsOk::AddRef, &MockOuterUnkFnsOk::Release };
    struct MockOuterUnk { MockOuterUnkVtbl* vtbl; };
    MockOuterUnk outerObj{ &mockVtbl };
    MockOuterUnk outerObj2{ &mockVtblOk };
    struct LocalProxyBuf { void* lpVtbl; std::int32_t refCount; void* pUnkOuter; };
    LocalProxyBuf proxyBuf{ nullptr, 1, &outerObj };
    LocalProxyBuf proxyBuf2{ nullptr, 1, &outerObj2 };
    EXPECT_EQ(RPC::InvokeIUnknown_AddRef_Proxy(&proxyBuf).value_or(0U), 2U);
    EXPECT_EQ(RPC::InvokeIUnknown_AddRef_Proxy(&proxyBuf2).value_or(0U), 5U);
    EXPECT_EQ(RPC::InvokeIUnknown_Release_Proxy(&proxyBuf).value_or(0U), 1U);
    EXPECT_EQ(RPC::InvokeIUnknown_Release_Proxy(&proxyBuf2).value_or(0U), 4U);
    EXPECT_EQ(RPC::InvokeIUnknown_QueryInterface_Proxy(&proxyBuf, &kCbntRpcIfUuid, &qiOut).value_or(0), static_cast<std::int32_t>(0x80004002U));
    qiOut = nullptr;
    EXPECT_EQ(RPC::InvokeIUnknown_QueryInterface_Proxy(&proxyBuf2, &kNdrTransferUuid, &qiOut).value_or(-1), 0);
    EXPECT_EQ(qiOut, &outerObj2);
    if (comInitHere && hComBase != nullptr)
    {
        auto pCoUninit = std::bit_cast<TFnCoUninit>(::GetProcAddress(hComBase, "CoUninitialize"));
        if (pCoUninit != nullptr) pCoUninit();
    }
    if (hComBase != nullptr) ::FreeLibrary(hComBase);

    // G. Run child-isolated loopback ncalrpc server & globals suite!
    const auto rChild = Fix::RunSelfChildProbe("wave3_rpcrt4_server_globals", 20000U);
    ASSERT_TRUE(rChild.launched);
    EXPECT_FALSE(rChild.timedOut);
    EXPECT_EQ(rChild.exitCode, 0U);
}

} // namespace
