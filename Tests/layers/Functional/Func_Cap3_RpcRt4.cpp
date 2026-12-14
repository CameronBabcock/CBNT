/// @file Func_Cap3_RpcRt4.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `rpcrt4.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/RpcRt4Exports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::RpcRt4;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_RpcRt4, Group_01)
{
    RaiiBank bank;
    // rpcrt4!Ordinal_1000
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1000(), 0x0ULL, false, 0x0U, "Ordinal_1000[zero_arg_idempotent]");
    // rpcrt4!CStdStubBuffer_AddRef
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer_AddRef(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "CStdStubBuffer_AddRef[invalid_handle_scratch]");
    // rpcrt4!CStdStubBuffer_CountRefs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer_CountRefs(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "CStdStubBuffer_CountRefs[invalid_handle_scratch]");
    // rpcrt4!CStdStubBuffer_DebugServerQueryInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer_DebugServerQueryInterface(bank.Scratch<void*>(0U), bank.Scratch<void**>(1U)), 0x800401FDULL, false, 0x0U, "CStdStubBuffer_DebugServerQueryInterface[invalid_handle_scratch]");
    // rpcrt4!CStdStubBuffer_DebugServerRelease
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer_DebugServerRelease(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CStdStubBuffer_DebugServerRelease[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer_DebugServerRelease(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "CStdStubBuffer_DebugServerRelease[null_first_out_scratch]");
    // rpcrt4!CStdStubBuffer_QueryInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer_QueryInterface(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "CStdStubBuffer_QueryInterface[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer_QueryInterface(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "CStdStubBuffer_QueryInterface[invalid_handle_scratch]");
    // rpcrt4!DceErrorInqTextA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDceErrorInqTextA(FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "DceErrorInqTextA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDceErrorInqTextA(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint8_t*>(1U)), 0x0ULL, false, 0x13DU, "DceErrorInqTextA[alt_flags_invalid]");
    // rpcrt4!DceErrorInqTextW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDceErrorInqTextW(FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint16_t*>(1U)), 0x0ULL, false, 0x0U, "DceErrorInqTextW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDceErrorInqTextW(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint16_t*>(1U)), 0x0ULL, false, 0x13DU, "DceErrorInqTextW[alt_flags_invalid]");
    // rpcrt4!DllRegisterServer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllRegisterServer(), 0x80070006ULL, false, 0x0U, "DllRegisterServer[zero_arg_idempotent]");
    // rpcrt4!I_RpcAsyncSetHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcAsyncSetHandle(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x6A6ULL, false, 0x0U, "I_RpcAsyncSetHandle[invalid_handle_scratch]");
    // rpcrt4!I_RpcBindingCopy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingCopy(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingCopy[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingCopy(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x6A6ULL, false, 0x0U, "I_RpcBindingCopy[null_zero]");
    // rpcrt4!I_RpcBindingHandleToAsyncHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingHandleToAsyncHandle(bank.Scratch<void*>(0U), FromBits<void**>(0ULL)), 0x6A6ULL, false, 0x0U, "I_RpcBindingHandleToAsyncHandle[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingHandleToAsyncHandle(bank.Scratch<void*>(0U), bank.Scratch<void**>(1U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingHandleToAsyncHandle[invalid_handle_scratch]");
    // rpcrt4!I_RpcBindingInqClientTokenAttributes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqClientTokenAttributes(bank.Scratch<void*>(0U), bank.Scratch<LUID*>(1U), bank.Scratch<LUID*>(2U), bank.Scratch<LUID*>(3U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqClientTokenAttributes[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqClientTokenAttributes(FromBits<void*>(0ULL), FromBits<LUID*>(0ULL), FromBits<LUID*>(0ULL), FromBits<LUID*>(0ULL)), 0x6BDULL, false, 0x0U, "I_RpcBindingInqClientTokenAttributes[null_zero]");
    // rpcrt4!I_RpcBindingInqCurrentModifiedId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqCurrentModifiedId(bank.OutLen<HANDLE*>(0U, kScratchBytes), bank.Scratch<void*>(1U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqCurrentModifiedId[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqCurrentModifiedId(bank.OutLen<HANDLE*>(0U, 0ULL), bank.Scratch<void*>(1U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqCurrentModifiedId[calib_typed_scratch]");
    // rpcrt4!I_RpcBindingInqDynamicEndpoint
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqDynamicEndpoint(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t**>(1U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqDynamicEndpoint[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqDynamicEndpoint(FromBits<void*>(0ULL), FromBits<std::uint8_t**>(0ULL)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqDynamicEndpoint[null_zero]");
    // rpcrt4!I_RpcBindingInqDynamicEndpointA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqDynamicEndpointA(FromBits<void*>(0ULL), FromBits<std::uint8_t**>(0ULL)), 0x6E4ULL, false, 0x0U, "I_RpcBindingInqDynamicEndpointA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqDynamicEndpointA(InvalidHandle<void*>(), bank.Scratch<std::uint8_t**>(1U)), 0x6E4ULL, false, 0x0U, "I_RpcBindingInqDynamicEndpointA[calib_invalid_handle_scratch]");
    // rpcrt4!I_RpcBindingInqDynamicEndpointW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqDynamicEndpointW(bank.Scratch<void*>(0U), bank.Scratch<std::uint16_t**>(1U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqDynamicEndpointW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqDynamicEndpointW(FromBits<void*>(0ULL), FromBits<std::uint16_t**>(0ULL)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqDynamicEndpointW[null_zero]");
    // rpcrt4!I_RpcBindingInqLocalClientPID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqLocalClientPID(bank.Scratch<void*>(0U), FromBits<std::uint32_t*>(0ULL)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqLocalClientPID[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqLocalClientPID(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqLocalClientPID[invalid_handle_scratch]");
    // rpcrt4!I_RpcBindingInqMarshalledTargetInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqMarshalledTargetInfo(FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<std::uint8_t**>(0ULL)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqMarshalledTargetInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqMarshalledTargetInfo(bank.Scratch<void*>(0U), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<std::uint8_t**>(2U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqMarshalledTargetInfo[invalid_handle_scratch]");
    // rpcrt4!I_RpcBindingInqSecurityContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqSecurityContext(bank.Scratch<void*>(0U), FromBits<void**>(0ULL)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqSecurityContext[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqSecurityContext(bank.Scratch<void*>(0U), bank.Scratch<void**>(1U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqSecurityContext[invalid_handle_scratch]");
    // rpcrt4!I_RpcBindingInqSecurityContextKeyInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqSecurityContextKeyInfo(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqSecurityContextKeyInfo[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqSecurityContextKeyInfo(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x6BDULL, false, 0x0U, "I_RpcBindingInqSecurityContextKeyInfo[null_zero]");
    // rpcrt4!I_RpcBindingInqTransportType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqTransportType(bank.Scratch<void*>(0U), FromBits<std::uint32_t*>(0ULL)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqTransportType[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqTransportType(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqTransportType[invalid_handle_scratch]");
    // rpcrt4!I_RpcBindingInqWireIdForSnego
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqWireIdForSnego(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqWireIdForSnego[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingInqWireIdForSnego(FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0x6A6ULL, false, 0x0U, "I_RpcBindingInqWireIdForSnego[null_zero]");
    // rpcrt4!I_RpcBindingIsClientLocal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingIsClientLocal(bank.Scratch<void*>(0U), FromBits<std::uint32_t*>(0ULL)), 0x6A6ULL, false, 0x0U, "I_RpcBindingIsClientLocal[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingIsClientLocal(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingIsClientLocal[invalid_handle_scratch]");
    // rpcrt4!I_RpcBindingIsServerLocal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingIsServerLocal(bank.Scratch<void*>(0U), FromBits<std::uint32_t*>(0ULL)), 0x6A6ULL, false, 0x0U, "I_RpcBindingIsServerLocal[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingIsServerLocal(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingIsServerLocal[invalid_handle_scratch]");
}

TEST(Func_Cap3_RpcRt4, Group_02)
{
    RaiiBank bank;
    // rpcrt4!I_RpcBindingSetPrivateOption
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingSetPrivateOption(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x57ULL, false, 0x0U, "I_RpcBindingSetPrivateOption[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingSetPrivateOption(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "I_RpcBindingSetPrivateOption[invalid_handle_scratch]");
    // rpcrt4!I_RpcBindingToStaticStringBindingW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingToStaticStringBindingW(bank.Scratch<void*>(0U), FromBits<std::uint16_t**>(0ULL)), 0x6A6ULL, false, 0x0U, "I_RpcBindingToStaticStringBindingW[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcBindingToStaticStringBindingW(bank.Scratch<void*>(0U), bank.Scratch<std::uint16_t**>(1U)), 0x6A6ULL, false, 0x0U, "I_RpcBindingToStaticStringBindingW[invalid_handle_scratch]");
    // rpcrt4!I_RpcCertProcessAndProvision
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcCertProcessAndProvision(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint64_t*>(3U)), 0x0ULL, false, 0x57U, "I_RpcCertProcessAndProvision[invalid_handle_scratch]");
    // rpcrt4!I_RpcDeleteMutex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcDeleteMutex(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "I_RpcDeleteMutex[calib_null_zero]");
    // rpcrt4!I_RpcFilterDCOMActivation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcFilterDCOMActivation(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint16_t>(1ULL), bank.Scratch<std::uint16_t*>(3U), bank.Scratch<std::int32_t*>(4U)), 0x6A6ULL, false, 0x0U, "I_RpcFilterDCOMActivation[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcFilterDCOMActivation(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint16_t>(0ULL), bank.Scratch<std::uint16_t*>(3U), bank.Scratch<std::int32_t*>(4U)), 0x6A6ULL, false, 0x0U, "I_RpcFilterDCOMActivation[invalid_handle_scratch]");
    // rpcrt4!I_RpcFreeSystemHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcFreeSystemHandle(FromBits<std::uint8_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "I_RpcFreeSystemHandle[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcFreeSystemHandle(FromBits<std::uint8_t>(0ULL), InvalidHandle<void*>()), 0x0ULL, false, 0x6U, "I_RpcFreeSystemHandle[calib_typed_scratch]");
    // rpcrt4!I_RpcGetBuffer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcGetBuffer(bank.Scratch<void*>(0U)), 0x6A6ULL, false, 0x0U, "I_RpcGetBuffer[calib_typed_scratch]");
    // rpcrt4!I_RpcGetBufferWithObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcGetBufferWithObject(bank.Scratch<void*>(0U), InvalidGuidPtr<GUID*>()), 0x6A6ULL, false, 0x0U, "I_RpcGetBufferWithObject[calib_typed_scratch]");
    // rpcrt4!I_RpcGetExtendedError
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcGetExtendedError(), 0x0ULL, false, 0x0U, "I_RpcGetExtendedError[zero_arg_idempotent]");
    // rpcrt4!I_RpcGetSystemHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcGetSystemHandle(FromBits<std::uint8_t*>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<std::uint32_t>(), FromBits<void*>(0ULL)), 0x80010010ULL, false, 0x0U, "I_RpcGetSystemHandle[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcGetSystemHandle(FromBits<std::uint8_t*>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80010010ULL, false, 0x0U, "I_RpcGetSystemHandle[calib_null_zero]");
    // rpcrt4!I_RpcIfInqTransferSyntaxes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcIfInqTransferSyntaxes(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x7AULL, false, 0x0U, "I_RpcIfInqTransferSyntaxes[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcIfInqTransferSyntaxes(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x7AULL, false, 0x0U, "I_RpcIfInqTransferSyntaxes[invalid_handle_scratch]");
    // rpcrt4!I_RpcLogEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcLogEvent(FromBits<std::uint8_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint8_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "I_RpcLogEvent[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcLogEvent(FromBits<std::uint8_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint8_t>(0ULL), bank.SizedStruct<void*>(2U, 32U), bank.SizedStruct<void*>(3U, 32U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "I_RpcLogEvent[calib_typed_sized32]");
    // rpcrt4!I_RpcMapWin32Status
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcMapWin32Status(FromBits<std::int32_t>(static_cast<std::uint64_t>('7'))), 0xC0000001ULL, false, 0x0U, "I_RpcMapWin32Status[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcMapWin32Status(FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0xC0000001ULL, false, 0x0U, "I_RpcMapWin32Status[calib_scalar_ch_a]");
    // rpcrt4!I_RpcMarshalBindingHandleAndInterfaceForNDF
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcMarshalBindingHandleAndInterfaceForNDF(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<void*>(0ULL)), 0x6A6ULL, false, 0x0U, "I_RpcMarshalBindingHandleAndInterfaceForNDF[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcMarshalBindingHandleAndInterfaceForNDF(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U)), 0x6A6ULL, false, 0x0U, "I_RpcMarshalBindingHandleAndInterfaceForNDF[invalid_handle_scratch]");
    // rpcrt4!I_RpcMgmtQueryDedicatedThreadPool
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcMgmtQueryDedicatedThreadPool(), 0x1ULL, false, 0x0U, "I_RpcMgmtQueryDedicatedThreadPool[zero_arg_idempotent]");
    // rpcrt4!I_RpcNDRSContextEmergencyCleanup
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcNDRSContextEmergencyCleanup(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "I_RpcNDRSContextEmergencyCleanup[calib_null_zero]");
    // rpcrt4!I_RpcNsBindingSetEntryName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcNsBindingSetEntryName(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint8_t*>(2U, 64U)), 0x6E4ULL, false, 0x0U, "I_RpcNsBindingSetEntryName[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcNsBindingSetEntryName(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint8_t*>(2U, 32U)), 0x6E4ULL, false, 0x0U, "I_RpcNsBindingSetEntryName[calib_inv_h_sized32]");
    // rpcrt4!I_RpcNsBindingSetEntryNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcNsBindingSetEntryNameA(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint8_t*>(2U, 64U)), 0x6E4ULL, false, 0x0U, "I_RpcNsBindingSetEntryNameA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcNsBindingSetEntryNameA(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint8_t*>(2U, 32U)), 0x6E4ULL, false, 0x0U, "I_RpcNsBindingSetEntryNameA[calib_inv_h_sized32]");
    // rpcrt4!I_RpcNsBindingSetEntryNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcNsBindingSetEntryNameW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x6E4ULL, false, 0x0U, "I_RpcNsBindingSetEntryNameW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcNsBindingSetEntryNameW(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(2U)), 0x6E4ULL, false, 0x0U, "I_RpcNsBindingSetEntryNameW[calib_inv_h_scratch]");
    // rpcrt4!I_RpcNsInterfaceExported
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcNsInterfaceExported(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(1U), bank.SizedStruct<void*>(2U, 256U)), 0x6E4ULL, false, 0x0U, "I_RpcNsInterfaceExported[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcNsInterfaceExported(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(1U), bank.SizedStruct<void*>(2U, 32U)), 0x6E4ULL, false, 0x0U, "I_RpcNsInterfaceExported[calib_typed_sized32]");
    // rpcrt4!I_RpcNsInterfaceUnexported
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcNsInterfaceUnexported(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(1U), bank.SizedStruct<void*>(2U, 256U)), 0x6E4ULL, false, 0x0U, "I_RpcNsInterfaceUnexported[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcNsInterfaceUnexported(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(1U), bank.SizedStruct<void*>(2U, 32U)), 0x6E4ULL, false, 0x0U, "I_RpcNsInterfaceUnexported[calib_typed_sized32]");
    // rpcrt4!I_RpcOpenClientProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcOpenClientProcess(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(2U)), 0x6A6ULL, false, 0x0U, "I_RpcOpenClientProcess[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcOpenClientProcess(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(2U)), 0x6A6ULL, false, 0x0U, "I_RpcOpenClientProcess[alt_flags_invalid]");
    // rpcrt4!I_RpcOpenClientThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcOpenClientThread(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(2U)), 0x6A6ULL, false, 0x0U, "I_RpcOpenClientThread[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcOpenClientThread(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0x6A6ULL, false, 0x0U, "I_RpcOpenClientThread[calib_typed_scratch]");
    // rpcrt4!I_RpcParseSecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcParseSecurity(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0ULL)), 0x6BCULL, false, 0x0U, "I_RpcParseSecurity[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcParseSecurity(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uintptr_t>(0ULL)), 0x6BCULL, false, 0x0U, "I_RpcParseSecurity[calib_typed_alpha_cap256]");
    // rpcrt4!I_RpcPauseExecution
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcPauseExecution(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "I_RpcPauseExecution[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcPauseExecution(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "I_RpcPauseExecution[null_zero]");
}

TEST(Func_Cap3_RpcRt4, Group_03)
{
    RaiiBank bank;
    // rpcrt4!I_RpcServerInqAddressChangeFn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerInqAddressChangeFn(), 0x0ULL, false, 0x0U, "I_RpcServerInqAddressChangeFn[zero_arg_idempotent]");
    // rpcrt4!I_RpcServerInqLocalConnAddress
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerInqLocalConnAddress(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6BDULL, false, 0x0U, "I_RpcServerInqLocalConnAddress[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerInqLocalConnAddress(FromBits<void*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x6BDULL, false, 0x0U, "I_RpcServerInqLocalConnAddress[null_first_out_scratch]");
    // rpcrt4!I_RpcServerInqRemoteConnAddress
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerInqRemoteConnAddress(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6BDULL, false, 0x0U, "I_RpcServerInqRemoteConnAddress[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerInqRemoteConnAddress(FromBits<void*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x6BDULL, false, 0x0U, "I_RpcServerInqRemoteConnAddress[null_first_out_scratch]");
    // rpcrt4!I_RpcServerInqTransportType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerInqTransportType(FromBits<std::uint32_t*>(0ULL)), 0x6BDULL, false, 0x0U, "I_RpcServerInqTransportType[null_zero]");
    // rpcrt4!I_RpcServerIsClientDisconnected
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerIsClientDisconnected(FromBits<HANDLE*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6BDULL, false, 0x0U, "I_RpcServerIsClientDisconnected[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerIsClientDisconnected(FromBits<HANDLE*>(0ULL), FromBits<std::uintptr_t>(1ULL)), 0x6BDULL, false, 0x0U, "I_RpcServerIsClientDisconnected[null_ptr_flag1]");
    // rpcrt4!I_RpcServerSubscribeForDisconnectNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerSubscribeForDisconnectNotification(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x6E4ULL, false, 0x0U, "I_RpcServerSubscribeForDisconnectNotification[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerSubscribeForDisconnectNotification(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0x6E4ULL, false, 0x0U, "I_RpcServerSubscribeForDisconnectNotification[null_first_out_scratch]");
    // rpcrt4!I_RpcServerSubscribeForDisconnectNotification2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerSubscribeForDisconnectNotification2(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<GUID*>(0ULL)), 0x6BDULL, false, 0x0U, "I_RpcServerSubscribeForDisconnectNotification2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerSubscribeForDisconnectNotification2(FromBits<void*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<GUID*>(2U)), 0x6BDULL, false, 0x0U, "I_RpcServerSubscribeForDisconnectNotification2[null_first_out_scratch]");
    // rpcrt4!I_RpcServerTurnOnOffKeepalives
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerTurnOnOffKeepalives(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6E4ULL, false, 0x0U, "I_RpcServerTurnOnOffKeepalives[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerTurnOnOffKeepalives(FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x6BDULL, false, 0x0U, "I_RpcServerTurnOnOffKeepalives[null_ptr_flag1]");
    // rpcrt4!I_RpcServerUseProtseq2A
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerUseProtseq2A(FromBits<std::uint8_t*>(0ULL), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x6C6ULL, false, 0x0U, "I_RpcServerUseProtseq2A[null_first_out_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerUseProtseq2A(FromBits<std::uint8_t*>(0ULL), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x6C6ULL, false, 0x0U, "I_RpcServerUseProtseq2A[null_first_out_scratch]");
    // rpcrt4!I_RpcServerUseProtseq2W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerUseProtseq2W(FromBits<std::uint16_t*>(0ULL), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x6C6ULL, false, 0x0U, "I_RpcServerUseProtseq2W[null_first_out_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerUseProtseq2W(FromBits<std::uint16_t*>(0ULL), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x6C6ULL, false, 0x0U, "I_RpcServerUseProtseq2W[null_first_out_scratch]");
    // rpcrt4!I_RpcServerUseProtseqEp2A
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerUseProtseqEp2A(FromBits<std::uint8_t*>(0ULL), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint8_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x6C6ULL, false, 0x0U, "I_RpcServerUseProtseqEp2A[null_first_out_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerUseProtseqEp2A(FromBits<std::uint8_t*>(0ULL), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x6C6ULL, false, 0x0U, "I_RpcServerUseProtseqEp2A[null_first_out_scratch]");
    // rpcrt4!I_RpcServerUseProtseqEp2W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerUseProtseqEp2W(FromBits<std::uint16_t*>(0ULL), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint16_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x6C6ULL, false, 0x0U, "I_RpcServerUseProtseqEp2W[null_first_out_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcServerUseProtseqEp2W(FromBits<std::uint16_t*>(0ULL), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x6C6ULL, false, 0x0U, "I_RpcServerUseProtseqEp2W[null_first_out_scratch]");
    // rpcrt4!I_RpcSsDontSerializeContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcSsDontSerializeContext(), 0x0ULL, false, 0x0U, "I_RpcSsDontSerializeContext[zero_arg_idempotent]");
    // rpcrt4!I_RpcSystemHandleTypeSpecificWork
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcSystemHandleTypeSpecificWork(bank.Scratch<void*>(0U), FromBits<std::uint8_t>(1ULL), FromBits<std::uint8_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "I_RpcSystemHandleTypeSpecificWork[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcSystemHandleTypeSpecificWork(bank.Scratch<void*>(0U), FromBits<std::uint8_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6F7ULL, false, 0x0U, "I_RpcSystemHandleTypeSpecificWork[invalid_handle_scratch]");
    // rpcrt4!I_RpcTransConnectionFreePacket
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcTransConnectionFreePacket(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "I_RpcTransConnectionFreePacket[calib_null_zero]");
    // rpcrt4!I_RpcTransDatagramAllocate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcTransDatagramAllocate(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uintptr_t>(2ULL), FromBits<std::uintptr_t>(2ULL), FromBits<std::uintptr_t>(2ULL)), 0x6E4ULL, false, 0x0U, "I_RpcTransDatagramAllocate[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcTransDatagramAllocate(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x6E4ULL, false, 0x0U, "I_RpcTransDatagramAllocate[calib_scalar_ch_a]");
    // rpcrt4!I_RpcTransDatagramAllocate2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcTransDatagramAllocate2(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uintptr_t>(2ULL), FromBits<std::uintptr_t>(2ULL), FromBits<std::uintptr_t>(2ULL)), 0x6E4ULL, false, 0x0U, "I_RpcTransDatagramAllocate2[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_RpcTransDatagramAllocate2(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x6E4ULL, false, 0x0U, "I_RpcTransDatagramAllocate2[calib_scalar_ch_a]");
    // rpcrt4!MesBufferHandleReset
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMesBufferHandleReset(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char**>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "MesBufferHandleReset[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMesBufferHandleReset(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<char**>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "MesBufferHandleReset[null_ptr_flag1]");
    // rpcrt4!MesEncodeFixedBufferHandleCreate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMesEncodeFixedBufferHandleCreate(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "MesEncodeFixedBufferHandleCreate[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMesEncodeFixedBufferHandleCreate(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void*>(3U)), 0x57ULL, false, 0x0U, "MesEncodeFixedBufferHandleCreate[invalid_handle_scratch]");
    // rpcrt4!MesIncrementalHandleReset
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMesIncrementalHandleReset(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "MesIncrementalHandleReset[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMesIncrementalHandleReset(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x0U, "MesIncrementalHandleReset[null_ptr_flag1]");
    // rpcrt4!MesInqProcEncodingId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMesInqProcEncodingId(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "MesInqProcEncodingId[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMesInqProcEncodingId(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x57ULL, false, 0x0U, "MesInqProcEncodingId[invalid_handle_scratch]");
    // rpcrt4!NDRCContextUnmarshall
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNDRCContextUnmarshall(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NDRCContextUnmarshall[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNDRCContextUnmarshall(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NDRCContextUnmarshall[alt_flags_invalid]");
    // rpcrt4!NdrByteCountPointerBufferSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrByteCountPointerBufferSize(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.SizedStruct<const std::uint8_t*>(2U, 256U)), 0x0ULL, false, 0x0U, "NdrByteCountPointerBufferSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrByteCountPointerBufferSize(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<const std::uint8_t*>(2U)), 0x0ULL, false, 0x0U, "NdrByteCountPointerBufferSize[invalid_handle_scratch]");
    // rpcrt4!NdrByteCountPointerFree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrByteCountPointerFree(FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL)), 0x0ULL, false, 0x0U, "NdrByteCountPointerFree[null_zero]");
    // rpcrt4!NdrClearOutParameters
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrClearOutParameters(bank.Scratch<void*>(0U), bank.SizedStruct<const std::uint8_t*>(1U, 256U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NdrClearOutParameters[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrClearOutParameters(bank.Scratch<void*>(0U), FromBits<const std::uint8_t*>(1ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NdrClearOutParameters[opt_null_out]");
}

TEST(Func_Cap3_RpcRt4, Group_04)
{
    RaiiBank bank;
    // rpcrt4!NdrClientInitialize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrClientInitialize(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NdrClientInitialize[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrClientInitialize(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NdrClientInitialize[alt_flags_invalid]");
    // rpcrt4!NdrContextHandleSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrContextHandleSize(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.SizedStruct<const std::uint8_t*>(2U, 256U)), 0x0ULL, false, 0x0U, "NdrContextHandleSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrContextHandleSize(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), FromBits<const std::uint8_t*>(1ULL)), 0x0ULL, false, 0x0U, "NdrContextHandleSize[opt_null_out]");
    // rpcrt4!NdrCreateServerInterfaceFromStub
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrCreateServerInterfaceFromStub(FromBits<void*>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NdrCreateServerInterfaceFromStub[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrCreateServerInterfaceFromStub(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NdrCreateServerInterfaceFromStub[calib_null_zero]");
    // rpcrt4!NdrDllGetClassObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrDllGetClassObject(FromBits<const GUID*>(0ULL), FromBits<const GUID*>(0ULL), bank.Scratch<void**>(2U), bank.Scratch<void**>(3U), FromBits<const GUID*>(0ULL), bank.Scratch<void*>(5U)), 0x80040111ULL, false, 0x0U, "NdrDllGetClassObject[null_first_out_scratch]");
    // rpcrt4!NdrDllRegisterProxy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrDllRegisterProxy(FromBits<HMODULE>(0ULL), FromBits<void**>(0ULL), FromBits<const GUID*>(0ULL)), 0x80070006ULL, false, 0x0U, "NdrDllRegisterProxy[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrDllRegisterProxy(InvalidHandle<HMODULE>(), bank.Scratch<void**>(1U), InvalidGuidPtr<const GUID*>()), 0x8007007EULL, false, 0x7EU, "NdrDllRegisterProxy[calib_invalid_handle_scratch]");
    // rpcrt4!NdrDllUnregisterProxy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrDllUnregisterProxy(FromBits<HMODULE>(0ULL), FromBits<void**>(0ULL), FromBits<const GUID*>(0ULL)), 0x80070006ULL, false, 0x0U, "NdrDllUnregisterProxy[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrDllUnregisterProxy(InvalidHandle<HMODULE>(), bank.Scratch<void**>(1U), InvalidGuidPtr<const GUID*>()), 0x8007007EULL, false, 0x7EU, "NdrDllUnregisterProxy[calib_invalid_handle_scratch]");
    // rpcrt4!NdrFixedArrayBufferSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrFixedArrayBufferSize(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.SizedStruct<const std::uint8_t*>(2U, 256U)), 0x0ULL, false, 0x0U, "NdrFixedArrayBufferSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrFixedArrayBufferSize(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<const std::uint8_t*>(2U)), 0x0ULL, false, 0x0U, "NdrFixedArrayBufferSize[invalid_handle_scratch]");
    // rpcrt4!NdrFixedArrayFree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrFixedArrayFree(FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL)), 0x0ULL, false, 0x0U, "NdrFixedArrayFree[null_zero]");
    // rpcrt4!NdrFixedArrayMemorySize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrFixedArrayMemorySize(bank.Scratch<void*>(0U), bank.SizedStruct<const std::uint8_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "NdrFixedArrayMemorySize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrFixedArrayMemorySize(bank.Scratch<void*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "NdrFixedArrayMemorySize[invalid_handle_scratch]");
    // rpcrt4!NdrGetDcomProtocolVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrGetDcomProtocolVersion(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x80004005ULL, false, 0x0U, "NdrGetDcomProtocolVersion[invalid_handle_scratch]");
    // rpcrt4!NdrGetSimpleTypeBufferAlignment
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrGetSimpleTypeBufferAlignment(FromBits<std::uint8_t>(1ULL)), 0x0ULL, false, 0x0U, "NdrGetSimpleTypeBufferAlignment[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrGetSimpleTypeBufferAlignment(FromBits<std::uint8_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFULL, false, 0x0U, "NdrGetSimpleTypeBufferAlignment[alt_flags_invalid]");
    // rpcrt4!NdrGetSimpleTypeBufferSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrGetSimpleTypeBufferSize(FromBits<std::uint8_t>(1ULL)), 0x1ULL, false, 0x0U, "NdrGetSimpleTypeBufferSize[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrGetSimpleTypeBufferSize(FromBits<std::uint8_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NdrGetSimpleTypeBufferSize[alt_flags_invalid]");
    // rpcrt4!NdrGetSimpleTypeMemorySize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrGetSimpleTypeMemorySize(FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "NdrGetSimpleTypeMemorySize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrGetSimpleTypeMemorySize(FromBits<std::size_t>(16ULL)), 0x4ULL, false, 0x0U, "NdrGetSimpleTypeMemorySize[opt_null_out]");
    // rpcrt4!NdrGetTypeFlags
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrGetTypeFlags(FromBits<std::uint8_t>(1ULL)), 0x1ULL, false, 0x0U, "NdrGetTypeFlags[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrGetTypeFlags(static_cast<std::uint8_t>(0x02U)), 0x1ULL, false, 0x0U, "NdrGetTypeFlags[fc_char]");
    // rpcrt4!NdrGetUserMarshalInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrGetUserMarshalInfo(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "NdrGetUserMarshalInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrGetUserMarshalInfo(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "NdrGetUserMarshalInfo[invalid_handle_scratch]");
    // rpcrt4!NdrInterfacePointerFree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrInterfacePointerFree(FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL)), 0x0ULL, false, 0x0U, "NdrInterfacePointerFree[null_zero]");
    // rpcrt4!NdrPartialIgnoreClientBufferSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrPartialIgnoreClientBufferSize(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NdrPartialIgnoreClientBufferSize[invalid_handle_scratch]");
    // rpcrt4!NdrPointerBufferSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrPointerBufferSize(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.SizedStruct<const std::uint8_t*>(2U, 256U)), 0x0ULL, false, 0x0U, "NdrPointerBufferSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrPointerBufferSize(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<const std::uint8_t*>(2U)), 0x0ULL, false, 0x0U, "NdrPointerBufferSize[invalid_handle_scratch]");
    // rpcrt4!NdrProxyErrorHandler
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrProxyErrorHandler(FromBits<std::uint32_t>(1ULL)), 0x80070001ULL, false, 0x0U, "NdrProxyErrorHandler[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrProxyErrorHandler(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "NdrProxyErrorHandler[alt_flags_invalid]");
    // rpcrt4!NdrProxyFreeBuffer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrProxyFreeBuffer(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NdrProxyFreeBuffer[null_first_out_scratch]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrProxyFreeBuffer(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NdrProxyFreeBuffer[null_first_out_scratch]");
#endif
    // rpcrt4!NdrServerInitializeMarshall
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrServerInitializeMarshall(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NdrServerInitializeMarshall[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrServerInitializeMarshall(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NdrServerInitializeMarshall[null_first_out_scratch]");
    // rpcrt4!NdrSimpleStructBufferSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrSimpleStructBufferSize(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.SizedStruct<const std::uint8_t*>(2U, 256U)), 0x0ULL, false, 0x0U, "NdrSimpleStructBufferSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrSimpleStructBufferSize(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<const std::uint8_t*>(2U)), 0x0ULL, false, 0x0U, "NdrSimpleStructBufferSize[invalid_handle_scratch]");
    // rpcrt4!NdrSimpleStructMemorySize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrSimpleStructMemorySize(bank.Scratch<void*>(0U), bank.SizedStruct<const std::uint8_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "NdrSimpleStructMemorySize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrSimpleStructMemorySize(bank.Scratch<void*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "NdrSimpleStructMemorySize[invalid_handle_scratch]");
    // rpcrt4!NdrTypeSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrTypeSize(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.SizedStruct<const std::uint8_t*>(2U, 256U)), 0x0ULL, false, 0x0U, "NdrTypeSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrTypeSize(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<const std::uint8_t*>(2U)), 0x0ULL, false, 0x0U, "NdrTypeSize[invalid_handle_scratch]");
    // rpcrt4!NdrUnmarshallBasetypeInline
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrUnmarshallBasetypeInline(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uint8_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NdrUnmarshallBasetypeInline[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrUnmarshallBasetypeInline(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x0U, "NdrUnmarshallBasetypeInline[invalid_handle_scratch]");
}

TEST(Func_Cap3_RpcRt4, Group_05)
{
    RaiiBank bank;
    // rpcrt4!NdrpGetProcFormatString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrpGetProcFormatString(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "NdrpGetProcFormatString[null_zero]");
    // rpcrt4!NdrpGetTypeFormatString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrpGetTypeFormatString(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "NdrpGetTypeFormatString[null_zero]");
    // rpcrt4!NdrpGetTypeGenCookie
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrpGetTypeGenCookie(FromBits<std::uintptr_t>(0ULL)), 0x80004003ULL, false, 0x0U, "NdrpGetTypeGenCookie[null_zero]");
    // rpcrt4!NdrpReleaseTypeFormatString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrpReleaseTypeFormatString(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NdrpReleaseTypeFormatString[null_zero]");
    // rpcrt4!NdrpVarVtOfTypeDesc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrpVarVtOfTypeDesc(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80004003ULL, false, 0x0U, "NdrpVarVtOfTypeDesc[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNdrpVarVtOfTypeDesc(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80004003ULL, false, 0x0U, "NdrpVarVtOfTypeDesc[arg0_one]");
    // rpcrt4!RpcAsyncRegisterInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcAsyncRegisterInfo(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "RpcAsyncRegisterInfo[null_zero]");
    // rpcrt4!RpcBindingBind
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingBind(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x6A6ULL, false, 0x0U, "RpcBindingBind[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingBind(FromBits<void*>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x6A6ULL, false, 0x0U, "RpcBindingBind[arg0_one]");
    // rpcrt4!RpcBindingCreateA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingCreateA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x57ULL, false, 0x0U, "RpcBindingCreateA[invalid_handle_scratch]");
    // rpcrt4!RpcBindingCreateW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingCreateW(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x57ULL, false, 0x0U, "RpcBindingCreateW[invalid_handle_scratch]");
    // rpcrt4!RpcBindingInqAuthClientA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthClientA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthClientA[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthClientA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::uint32_t*>(5U)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthClientA[invalid_handle_scratch]");
    // rpcrt4!RpcBindingInqAuthClientExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthClientExA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t**>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::uint32_t*>(5U), FromBits<std::uint32_t>(1ULL)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthClientExA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthClientExA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t**>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::uint32_t*>(5U), FromBits<std::uint32_t>(0ULL)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthClientExA[invalid_handle_scratch]");
    // rpcrt4!RpcBindingInqAuthClientExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthClientExW(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint16_t**>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::uint32_t*>(5U), FromBits<std::uint32_t>(1ULL)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthClientExW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthClientExW(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint16_t**>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::uint32_t*>(5U), FromBits<std::uint32_t>(0ULL)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthClientExW[invalid_handle_scratch]");
    // rpcrt4!RpcBindingInqAuthClientW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthClientW(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint16_t**>(2U), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthClientW[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthClientW(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint16_t**>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::uint32_t*>(5U)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthClientW[invalid_handle_scratch]");
    // rpcrt4!RpcBindingInqAuthInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthInfoA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t*>(0ULL)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthInfoA[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthInfoA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<std::uint32_t*>(5U)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthInfoA[invalid_handle_scratch]");
    // rpcrt4!RpcBindingInqAuthInfoExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthInfoExA(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t**>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<std::uint32_t*>(5U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(7U)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthInfoExA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthInfoExA(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t**>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<std::uint32_t*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthInfoExA[invalid_handle_scratch]");
    // rpcrt4!RpcBindingInqAuthInfoExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthInfoExW(bank.Scratch<void*>(0U), bank.Scratch<std::uint16_t**>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<std::uint32_t*>(5U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(7U)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthInfoExW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthInfoExW(bank.Scratch<void*>(0U), bank.Scratch<std::uint16_t**>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<std::uint32_t*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthInfoExW[invalid_handle_scratch]");
    // rpcrt4!RpcBindingInqAuthInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthInfoW(bank.Scratch<void*>(0U), bank.Scratch<std::uint16_t**>(1U), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t*>(0ULL)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthInfoW[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqAuthInfoW(bank.Scratch<void*>(0U), bank.Scratch<std::uint16_t**>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<std::uint32_t*>(5U)), 0x6A6ULL, false, 0x0U, "RpcBindingInqAuthInfoW[invalid_handle_scratch]");
    // rpcrt4!RpcBindingInqMaxCalls
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqMaxCalls(bank.Scratch<void*>(0U), FromBits<std::uint32_t*>(0ULL)), 0x6A6ULL, false, 0x0U, "RpcBindingInqMaxCalls[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingInqMaxCalls(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x6A6ULL, false, 0x0U, "RpcBindingInqMaxCalls[invalid_handle_scratch]");
    // rpcrt4!RpcBindingServerFromClient
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingServerFromClient(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x6A6ULL, false, 0x0U, "RpcBindingServerFromClient[invalid_handle_scratch]");
    // rpcrt4!RpcBindingSetAuthInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingSetAuthInfoA(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(1ULL)), 0x6A6ULL, false, 0x0U, "RpcBindingSetAuthInfoA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingSetAuthInfoA(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x6A6ULL, false, 0x0U, "RpcBindingSetAuthInfoA[invalid_handle_scratch]");
    // rpcrt4!RpcBindingSetAuthInfoExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingSetAuthInfoExA(InvalidHandle<void*>(), bank.SizedStruct<std::uint8_t*>(1U, 64U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(4U, 64U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(6U, 64U)), 0x57ULL, false, 0x0U, "RpcBindingSetAuthInfoExA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingSetAuthInfoExA(InvalidHandle<void*>(), bank.SizedStruct<std::uint8_t*>(1U, 32U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(4U, 32U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(6U, 32U)), 0x57ULL, false, 0x0U, "RpcBindingSetAuthInfoExA[calib_inv_h_sized32]");
    // rpcrt4!RpcBindingSetAuthInfoExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingSetAuthInfoExW(InvalidHandle<void*>(), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(4U, 64U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(6U, 64U)), 0x57ULL, false, 0x0U, "RpcBindingSetAuthInfoExW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingSetAuthInfoExW(InvalidHandle<void*>(), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(4U, 32U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(6U, 32U)), 0x57ULL, false, 0x0U, "RpcBindingSetAuthInfoExW[calib_inv_h_sized32]");
    // rpcrt4!RpcBindingSetAuthInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingSetAuthInfoW(bank.Scratch<void*>(0U), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(1ULL)), 0x6A6ULL, false, 0x0U, "RpcBindingSetAuthInfoW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingSetAuthInfoW(bank.Scratch<void*>(0U), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x6A6ULL, false, 0x0U, "RpcBindingSetAuthInfoW[invalid_handle_scratch]");
    // rpcrt4!RpcBindingUnbind
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingUnbind(bank.Scratch<void*>(0U)), 0x6A6ULL, false, 0x0U, "RpcBindingUnbind[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcBindingUnbind(FromBits<void*>(0ULL)), 0x6A6ULL, false, 0x0U, "RpcBindingUnbind[null_zero]");
    // rpcrt4!RpcCancelThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcCancelThread(FromBits<void*>(0ULL)), 0x5ULL, false, 0x6U, "RpcCancelThread[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcCancelThread(bank.OutLen<void*>(0U, kScratchBytes)), 0x5ULL, false, 0x6U, "RpcCancelThread[calib_typed_alpha_cap256]");
}

TEST(Func_Cap3_RpcRt4, Group_06)
{
    RaiiBank bank;
    // rpcrt4!RpcCancelThreadEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcCancelThreadEx(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x5ULL, false, 0x6U, "RpcCancelThreadEx[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcCancelThreadEx(bank.OutLen<void*>(0U, kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x5ULL, false, 0x6U, "RpcCancelThreadEx[calib_typed_alpha_cap256]");
    // rpcrt4!RpcCertMatchPrincipalName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcCertMatchPrincipalName(bank.Scratch<const void*>(0U), bank.Scratch<std::uint16_t*>(1U)), 0x57ULL, false, 0x0U, "RpcCertMatchPrincipalName[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcCertMatchPrincipalName(bank.SizedStruct<const void*>(0U, 32U), bank.Scratch<std::uint16_t*>(1U)), 0x57ULL, false, 0x0U, "RpcCertMatchPrincipalName[calib_typed_sized32]");
    // rpcrt4!RpcEpRegisterA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcEpRegisterA(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0x6B6ULL, false, 0x0U, "RpcEpRegisterA[null_zero]");
    // rpcrt4!RpcEpRegisterNoReplaceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcEpRegisterNoReplaceA(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0x6B6ULL, false, 0x0U, "RpcEpRegisterNoReplaceA[null_zero]");
    // rpcrt4!RpcEpRegisterNoReplaceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcEpRegisterNoReplaceW(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x6B6ULL, false, 0x0U, "RpcEpRegisterNoReplaceW[null_zero]");
    // rpcrt4!RpcEpRegisterW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcEpRegisterW(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x6B6ULL, false, 0x0U, "RpcEpRegisterW[null_zero]");
    // rpcrt4!RpcEpResolveBinding
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcEpResolveBinding(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x6A6ULL, false, 0x0U, "RpcEpResolveBinding[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcEpResolveBinding(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x6A6ULL, false, 0x0U, "RpcEpResolveBinding[null_zero]");
    // rpcrt4!RpcEpUnregister
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcEpUnregister(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), InvalidGuidPtr<void*>()), 0x57ULL, false, 0x0U, "RpcEpUnregister[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcEpUnregister(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), InvalidGuidPtr<void*>()), 0x57ULL, false, 0x0U, "RpcEpUnregister[calib_typed_sized32]");
    // rpcrt4!RpcErrorAddRecord
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcErrorAddRecord(bank.Scratch<void*>(0U)), 0x57ULL, false, 0x0U, "RpcErrorAddRecord[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcErrorAddRecord(bank.SizedStruct<void*>(0U, 256U)), 0x57ULL, false, 0x0U, "RpcErrorAddRecord[calib_typed_scratch]");
    // rpcrt4!RpcErrorGetNextRecord
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcErrorGetNextRecord(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "RpcErrorGetNextRecord[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcErrorGetNextRecord(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "RpcErrorGetNextRecord[alt_flags_invalid]");
    // rpcrt4!RpcErrorLoadErrorInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcErrorLoadErrorInfo(FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "RpcErrorLoadErrorInfo[calib_null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeRpcErrorLoadErrorInfo(bank.Scratch<void*>(0U), FromBits<std::size_t>(kScratchBytes), bank.Scratch<void*>(2U)), { 0x57ULL, 0x724ULL }, "RpcErrorLoadErrorInfo[calib_scratch_cap_256]");
    // rpcrt4!RpcErrorSaveErrorInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcErrorSaveErrorInfo(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.OutLen<std::size_t*>(2U, kScratchBytes)), 0x57ULL, false, 0x0U, "RpcErrorSaveErrorInfo[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcErrorSaveErrorInfo(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::size_t*>(0ULL)), 0x57ULL, false, 0x0U, "RpcErrorSaveErrorInfo[opt_null_out]");
    // rpcrt4!RpcErrorStartEnumeration
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcErrorStartEnumeration(FromBits<void*>(0ULL)), 0x6E1ULL, false, 0x0U, "RpcErrorStartEnumeration[null_zero]");
    // rpcrt4!RpcExceptionFilter
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcExceptionFilter(FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "RpcExceptionFilter[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcExceptionFilter(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7'))), 0x1ULL, false, 0x0U, "RpcExceptionFilter[calib_scalar_ch_7]");
    // rpcrt4!RpcGetAuthorizationContextForClient
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcGetAuthorizationContextForClient(InvalidHandle<void*>(), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(2U, 64U), bank.SizedStruct<LARGE_INTEGER*>(3U, 64U), FromBits<LUID>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(6U, 64U), bank.SizedStruct<void**>(7U, 64U)), 0x57ULL, false, 0x0U, "RpcGetAuthorizationContextForClient[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcGetAuthorizationContextForClient(InvalidHandle<void*>(), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(2U, 32U), bank.SizedStruct<LARGE_INTEGER*>(3U, 32U), FromBits<LUID>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(6U, 32U), bank.SizedStruct<void**>(7U, 32U)), 0x57ULL, false, 0x0U, "RpcGetAuthorizationContextForClient[calib_inv_h_sized32]");
    // rpcrt4!RpcIfInqId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcIfInqId(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "RpcIfInqId[invalid_handle_scratch]");
    // rpcrt4!RpcImpersonateClient
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcImpersonateClient(bank.Scratch<void*>(0U)), 0x6A6ULL, false, 0x0U, "RpcImpersonateClient[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcImpersonateClient(FromBits<void*>(0ULL)), 0x6BDULL, false, 0x0U, "RpcImpersonateClient[null_zero]");
    // rpcrt4!RpcImpersonateClient2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcImpersonateClient2(bank.Scratch<void*>(0U)), 0x6A6ULL, false, 0x0U, "RpcImpersonateClient2[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcImpersonateClient2(FromBits<void*>(0ULL)), 0x6BDULL, false, 0x0U, "RpcImpersonateClient2[null_zero]");
    // rpcrt4!RpcImpersonateClientContainer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcImpersonateClientContainer(bank.Scratch<void*>(0U)), 0x6A6ULL, false, 0x0U, "RpcImpersonateClientContainer[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcImpersonateClientContainer(FromBits<void*>(0ULL)), 0x6BDULL, false, 0x0U, "RpcImpersonateClientContainer[null_zero]");
    // rpcrt4!RpcMgmtEnableIdleCleanup
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcMgmtEnableIdleCleanup(), 0x0ULL, false, 0x0U, "RpcMgmtEnableIdleCleanup[zero_arg_idempotent]");
    // rpcrt4!RpcMgmtEpEltInqBegin
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcMgmtEpEltInqBegin(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<GUID*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "RpcMgmtEpEltInqBegin[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcMgmtEpEltInqBegin(FromBits<void*>(0ULL), FromBits<std::uint32_t>(2ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(2ULL), FromBits<GUID*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "RpcMgmtEpEltInqBegin[null_ptr_flag2]");
    // rpcrt4!RpcMgmtEpEltInqNextA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcMgmtEpEltInqNextA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), InvalidHandle<void*>(), InvalidGuidPtr<GUID*>(), bank.Scratch<std::uint8_t**>(4U)), 0x57ULL, false, 0x0U, "RpcMgmtEpEltInqNextA[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcMgmtEpEltInqNextA(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), InvalidHandle<void*>(), InvalidGuidPtr<GUID*>(), bank.SizedStruct<std::uint8_t**>(4U, 32U)), 0x57ULL, false, 0x0U, "RpcMgmtEpEltInqNextA[calib_typed_sized32]");
    // rpcrt4!RpcMgmtEpEltInqNextW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcMgmtEpEltInqNextW(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), InvalidHandle<void*>(), InvalidGuidPtr<GUID*>(), bank.Scratch<std::uint16_t**>(4U)), 0x57ULL, false, 0x0U, "RpcMgmtEpEltInqNextW[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcMgmtEpEltInqNextW(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), InvalidHandle<void*>(), InvalidGuidPtr<GUID*>(), bank.SizedStruct<std::uint16_t**>(4U, 32U)), 0x57ULL, false, 0x0U, "RpcMgmtEpEltInqNextW[calib_typed_sized32]");
    // rpcrt4!RpcMgmtInqServerPrincNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcMgmtInqServerPrincNameA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x6D3ULL, false, 0x0U, "RpcMgmtInqServerPrincNameA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcMgmtInqServerPrincNameA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x6D3ULL, false, 0x0U, "RpcMgmtInqServerPrincNameA[null_ptr_flag1]");
    // rpcrt4!RpcMgmtInqServerPrincNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcMgmtInqServerPrincNameW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint16_t**>(0ULL)), 0x6D3ULL, false, 0x0U, "RpcMgmtInqServerPrincNameW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcMgmtInqServerPrincNameW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint16_t**>(0ULL)), 0x6D3ULL, false, 0x0U, "RpcMgmtInqServerPrincNameW[null_ptr_flag1]");
}

TEST(Func_Cap3_RpcRt4, Group_07)
{
    RaiiBank bank;
    // rpcrt4!RpcMgmtSetComTimeout
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcMgmtSetComTimeout(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6A6ULL, false, 0x0U, "RpcMgmtSetComTimeout[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcMgmtSetComTimeout(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x6A6ULL, false, 0x0U, "RpcMgmtSetComTimeout[null_ptr_flag1]");
    // rpcrt4!RpcNsBindingInqEntryNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcNsBindingInqEntryNameA(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 64U)), 0x6E4ULL, false, 0x0U, "RpcNsBindingInqEntryNameA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcNsBindingInqEntryNameA(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 32U)), 0x6E4ULL, false, 0x0U, "RpcNsBindingInqEntryNameA[calib_inv_h_sized32]");
    // rpcrt4!RpcNsBindingInqEntryNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcNsBindingInqEntryNameW(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint16_t**>(2U, 64U)), 0x6E4ULL, false, 0x0U, "RpcNsBindingInqEntryNameW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcNsBindingInqEntryNameW(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint16_t**>(2U, 32U)), 0x6E4ULL, false, 0x0U, "RpcNsBindingInqEntryNameW[calib_inv_h_sized32]");
    // rpcrt4!RpcRevertContainerImpersonation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcRevertContainerImpersonation(), 0x6BDULL, false, 0x0U, "RpcRevertContainerImpersonation[calib_zero_arg_v2]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcRevertContainerImpersonation(), 0x6BDULL, false, 0x0U, "RpcRevertContainerImpersonation[zero_arg_idempotent_repeat]");
    // rpcrt4!RpcRevertToSelf
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcRevertToSelf(), 0x6BDULL, false, 0x0U, "RpcRevertToSelf[zero_arg_idempotent]");
    // rpcrt4!RpcRevertToSelfEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcRevertToSelfEx(FromBits<void*>(0ULL)), 0x6BDULL, false, 0x0U, "RpcRevertToSelfEx[null_zero]");
    // rpcrt4!RpcServerCompleteSecurityCallback
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerCompleteSecurityCallback(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x6A6ULL, false, 0x0U, "RpcServerCompleteSecurityCallback[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerCompleteSecurityCallback(FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x6A6ULL, false, 0x0U, "RpcServerCompleteSecurityCallback[null_ptr_flag1]");
    // rpcrt4!RpcServerInqCallAttributesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerInqCallAttributesA(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0x57ULL, false, 0x0U, "RpcServerInqCallAttributesA[null_first_out_scratch]");
    // rpcrt4!RpcServerInqCallAttributesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerInqCallAttributesW(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0x57ULL, false, 0x0U, "RpcServerInqCallAttributesW[null_first_out_scratch]");
    // rpcrt4!RpcServerInqDefaultPrincNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerInqDefaultPrincNameA(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x6D3ULL, false, 0x0U, "RpcServerInqDefaultPrincNameA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerInqDefaultPrincNameA(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x6D3ULL, false, 0x0U, "RpcServerInqDefaultPrincNameA[null_ptr_flag1]");
    // rpcrt4!RpcServerInqDefaultPrincNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerInqDefaultPrincNameW(FromBits<std::uint32_t>(0ULL), FromBits<std::uint16_t**>(0ULL)), 0x6D3ULL, false, 0x0U, "RpcServerInqDefaultPrincNameW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerInqDefaultPrincNameW(FromBits<std::uint32_t>(1ULL), FromBits<std::uint16_t**>(0ULL)), 0x6D3ULL, false, 0x0U, "RpcServerInqDefaultPrincNameW[null_ptr_flag1]");
    // rpcrt4!RpcServerRegisterAuthInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerRegisterAuthInfoA(FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x6D3ULL, false, 0x0U, "RpcServerRegisterAuthInfoA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerRegisterAuthInfoA(FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x6D3ULL, false, 0x0U, "RpcServerRegisterAuthInfoA[null_ptr_flag1]");
    // rpcrt4!RpcServerRegisterAuthInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerRegisterAuthInfoW(FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x6D3ULL, false, 0x0U, "RpcServerRegisterAuthInfoW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerRegisterAuthInfoW(FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x6D3ULL, false, 0x0U, "RpcServerRegisterAuthInfoW[null_ptr_flag1]");
    // rpcrt4!RpcServerRegisterIf2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerRegisterIf2(FromBits<void*>(0ULL), FromBits<GUID*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "RpcServerRegisterIf2[null_ptr_invalid_flag]");
    // rpcrt4!RpcServerRegisterIf3
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerRegisterIf3(FromBits<void*>(0ULL), FromBits<GUID*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "RpcServerRegisterIf3[null_ptr_invalid_flag]");
    // rpcrt4!RpcServerRegisterIfEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerRegisterIfEx(FromBits<void*>(0ULL), FromBits<GUID*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "RpcServerRegisterIfEx[null_ptr_invalid_flag]");
    // rpcrt4!RpcServerSubscribeForNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerSubscribeForNotification(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "RpcServerSubscribeForNotification[null_zero]");
    // rpcrt4!RpcServerUnregisterIfEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerUnregisterIfEx(FromBits<void*>(0ULL), FromBits<GUID*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "RpcServerUnregisterIfEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerUnregisterIfEx(FromBits<void*>(0ULL), FromBits<GUID*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x57ULL, false, 0x0U, "RpcServerUnregisterIfEx[null_ptr_flag1]");
    // rpcrt4!RpcServerUnsubscribeForNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerUnsubscribeForNotification(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6E4ULL, false, 0x0U, "RpcServerUnsubscribeForNotification[null_zero]");
    // rpcrt4!RpcServerUseAllProtseqsEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerUseAllProtseqsEx(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x6C6ULL, false, 0x0U, "RpcServerUseAllProtseqsEx[null_first_out_scratch]");
    // rpcrt4!RpcServerUseAllProtseqsIf
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerUseAllProtseqsIf(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x6B7ULL, false, 0x0U, "RpcServerUseAllProtseqsIf[null_first_out_scratch]");
    // rpcrt4!RpcServerUseAllProtseqsIfEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerUseAllProtseqsIfEx(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x6C6ULL, false, 0x0U, "RpcServerUseAllProtseqsIfEx[null_first_out_scratch]");
    // rpcrt4!RpcServerUseProtseqEpExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerUseProtseqEpExW(FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint16_t*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x6C6ULL, false, 0x0U, "RpcServerUseProtseqEpExW[null_first_out_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerUseProtseqEpExW(FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x6C6ULL, false, 0x0U, "RpcServerUseProtseqEpExW[null_first_out_scratch]");
    // rpcrt4!RpcServerUseProtseqExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerUseProtseqExW(FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x6C6ULL, false, 0x0U, "RpcServerUseProtseqExW[null_first_out_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerUseProtseqExW(FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x6C6ULL, false, 0x0U, "RpcServerUseProtseqExW[null_first_out_scratch]");
    // rpcrt4!RpcServerUseProtseqIfExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerUseProtseqIfExW(FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x6C6ULL, false, 0x0U, "RpcServerUseProtseqIfExW[null_first_out_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerUseProtseqIfExW(FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x6C6ULL, false, 0x0U, "RpcServerUseProtseqIfExW[null_first_out_scratch]");
}

TEST(Func_Cap3_RpcRt4, Group_08)
{
    RaiiBank bank;
    // rpcrt4!RpcServerUseProtseqIfW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerUseProtseqIfW(FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x6A7ULL, false, 0x0U, "RpcServerUseProtseqIfW[null_first_out_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerUseProtseqIfW(FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x6A7ULL, false, 0x0U, "RpcServerUseProtseqIfW[null_first_out_scratch]");
    // rpcrt4!RpcServerYield
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcServerYield(), 0x0ULL, false, 0x0U, "RpcServerYield[zero_arg_idempotent]");
    // rpcrt4!RpcSmClientFree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcSmClientFree(FromBits<void*>(0ULL)), 0x725ULL, false, 0x0U, "RpcSmClientFree[null_zero]");
    // rpcrt4!RpcSmDestroyClientContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcSmDestroyClientContext(FromBits<void**>(0ULL)), 0xC0000005ULL, false, 0x0U, "RpcSmDestroyClientContext[null_zero]");
    // rpcrt4!RpcSsContextLockExclusive
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcSsContextLockExclusive(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x6ULL, false, 0x0U, "RpcSsContextLockExclusive[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcSsContextLockExclusive(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0x6ULL, false, 0x0U, "RpcSsContextLockExclusive[null_first_out_scratch]");
    // rpcrt4!RpcSsContextLockShared
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcSsContextLockShared(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x6ULL, false, 0x0U, "RpcSsContextLockShared[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcSsContextLockShared(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0x6ULL, false, 0x0U, "RpcSsContextLockShared[null_first_out_scratch]");
    // rpcrt4!RpcSsDontSerializeContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcSsDontSerializeContext(), 0x0ULL, false, 0x0U, "RpcSsDontSerializeContext[zero_arg_idempotent]");
    // rpcrt4!RpcSsGetContextBinding
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcSsGetContextBinding(InvalidHandle<void*>(), InvalidHandle<void*>()), 0x57ULL, false, 0x0U, "RpcSsGetContextBinding[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcSsGetContextBinding(InvalidHandle<void*>(), bank.Scratch<void*>(1U)), 0x57ULL, false, 0x0U, "RpcSsGetContextBinding[calib_invalid_handle_scratch]");
    // rpcrt4!RpcTestCancel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcTestCancel(), 0x6BDULL, false, 0x0U, "RpcTestCancel[calib_zero_arg_v2]");
    // rpcrt4!TowerConstruct
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTowerConstruct(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<std::uint8_t*>(3U), bank.Scratch<std::uint8_t*>(4U), bank.Scratch<char**>(5U)), 0x6A8ULL, false, 0x0U, "TowerConstruct[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTowerConstruct(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<std::uint8_t*>(3U), bank.Scratch<std::uint8_t*>(4U), bank.Scratch<char**>(5U)), 0x6A8ULL, false, 0x0U, "TowerConstruct[calib_typed_scratch]");
    // rpcrt4!TowerExplode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTowerExplode(FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x16C9A0CDULL, false, 0x0U, "TowerExplode[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTowerExplode(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U), bank.Scratch<void**>(4U), bank.Scratch<std::uint64_t*>(5U)), 0x16C9A0CDULL, false, 0x0U, "TowerExplode[calib_typed_scratch]");
}
