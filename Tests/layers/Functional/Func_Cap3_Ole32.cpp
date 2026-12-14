/// @file Func_Cap3_Ole32.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `ole32.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/Ole32Exports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::Ole32;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_Ole32, Group_01)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // ole32!Ordinal_801
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_801(), 0x0ULL, false, 0x0U, "Ordinal_801[zero_arg_idempotent]");
    // ole32!Ordinal_803
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_803(), 0x0ULL, false, 0x0U, "Ordinal_803[zero_arg_idempotent]");
    // ole32!Ordinal_820
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_820(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_820[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_820(InvalidHwnd<HWND>(), bank.Scratch<void*>(1U)), 0x80040102ULL, false, 0x0U, "Ordinal_820[invalid_handle_scratch]");
    // ole32!Ordinal_821
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_821(bank.Scratch<void*>(0U)), 0x80040102ULL, false, 0x0U, "Ordinal_821[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_821(FromBits<void*>(0ULL)), 0x80040102ULL, false, 0x0U, "Ordinal_821[null_zero]");
    // ole32!Ordinal_823
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_823(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL), bank.Scratch<const void*>(2U), bank.Scratch<void**>(3U), FromBits<std::uintptr_t>(1ULL)), 0x80010117ULL, false, 0x0U, "Ordinal_823[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_823(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<const void*>(2U), bank.Scratch<void**>(3U), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x80010117ULL, false, 0x0U, "Ordinal_823[alt_flags_invalid]");
    // ole32!BindMoniker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBindMoniker(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "BindMoniker[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBindMoniker(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(3U)), 0x80070057ULL, false, 0x0U, "BindMoniker[alt_flags_1]");
    // ole32!CLIPFORMAT_UserFreeExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCLIPFORMAT_UserFreeExt(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x0U, "CLIPFORMAT_UserFreeExt[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCLIPFORMAT_UserFreeExt(FromBits<std::uint32_t*>(0ULL), bank.Scratch<std::uint16_t*>(1U)), 0x0ULL, false, 0x0U, "CLIPFORMAT_UserFreeExt[null_first_out_scratch]");
    // ole32!CLIPFORMAT_UserMarshalExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCLIPFORMAT_UserMarshalExt(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x0U, "CLIPFORMAT_UserMarshalExt[calib_null_zero]");
    // ole32!CLIPFORMAT_UserSizeExt
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCLIPFORMAT_UserSizeExt(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint16_t*>(2U)), { 0x10CULL, 0x108ULL }, "CLIPFORMAT_UserSizeExt[sized_scratch_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCLIPFORMAT_UserSizeExt(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(2U)), { 0xCULL, 0x8ULL }, "CLIPFORMAT_UserSizeExt[invalid_handle_scratch]");
    // ole32!CLSIDFromProgID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCLSIDFromProgID(FromBits<const wchar_t*>(0ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CLSIDFromProgID[null_zero]");
    // ole32!CLSIDFromProgIDEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCLSIDFromProgIDEx(FromBits<const wchar_t*>(0ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CLSIDFromProgIDEx[calib_null_zero]");
    // ole32!CStdAsyncStubBuffer_AddRef
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdAsyncStubBuffer_AddRef(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "CStdAsyncStubBuffer_AddRef[invalid_handle_scratch]");
    // ole32!CStdAsyncStubBuffer_QueryInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdAsyncStubBuffer_QueryInterface(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "CStdAsyncStubBuffer_QueryInterface[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdAsyncStubBuffer_QueryInterface(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "CStdAsyncStubBuffer_QueryInterface[invalid_handle_scratch]");
    // ole32!CStdStubBuffer2_QueryInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer2_QueryInterface(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "CStdStubBuffer2_QueryInterface[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer2_QueryInterface(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "CStdStubBuffer2_QueryInterface[invalid_handle_scratch]");
    // ole32!CheckInitDde
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckInitDde(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "CheckInitDde[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckInitDde(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "CheckInitDde[alt_flags_invalid]");
    // ole32!CoAicGetTokenForCOM
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoAicGetTokenForCOM(InvalidHandle<void*>(), FromPtr<const wchar_t*>(kEmptyWide), InvalidGuidPtr<void*>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHandle<HANDLE>(), bank.Scratch<void**>(11U)), 0x80070057ULL, false, 0x0U, "CoAicGetTokenForCOM[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoAicGetTokenForCOM(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kAlphaWide), InvalidGuidPtr<void*>(), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL), InvalidHandle<HANDLE>(), bank.Scratch<void**>(11U)), 0x80070006ULL, false, 0x6U, "CoAicGetTokenForCOM[calib_typed_alpha_cap256]");
    // ole32!CoAllowSetForegroundWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoAllowSetForegroundWindow(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x80070057ULL, false, 0x0U, "CoAllowSetForegroundWindow[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoAllowSetForegroundWindow(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoAllowSetForegroundWindow[calib_null_zero]");
    // ole32!CoBuildVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoBuildVersion(), 0x170338ULL, false, 0x0U, "CoBuildVersion[calib_ZeroArgQuery]");
    // ole32!CoCancelCall
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCancelCall(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7')), FromBits<std::uint32_t>(2ULL)), 0x8001011EULL, false, 0x0U, "CoCancelCall[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCancelCall(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(1ULL)), 0x8001011EULL, false, 0x0U, "CoCancelCall[calib_scalar_ch_a]");
    // ole32!CoCopyProxy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCopyProxy(bank.Scratch<void*>(0U), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CoCopyProxy[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCopyProxy(FromBits<void*>(1ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CoCopyProxy[arg0_one]");
    // ole32!CoCreateInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstance(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), bank.Scratch<void*>(4U)), 0x80040154ULL, false, 0x36B7U, "CoCreateInstance[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstance(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(3U), bank.Scratch<void*>(4U)), 0x80040154ULL, false, 0x36B7U, "CoCreateInstance[invalid_handle_scratch]");
    // ole32!CoCreateInstanceEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstanceEx(InvalidGuidPtr<const GUID*>(), FromBits<void*>(0ULL), InvalidHandle<std::uint32_t>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoCreateInstanceEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstanceEx(InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(1U), InvalidHandle<std::uint32_t>(), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(5U)), 0x80070057ULL, false, 0x0U, "CoCreateInstanceEx[sized_scratch_buf]");
    // ole32!CoCreateInstanceFromApp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstanceFromApp(InvalidGuidPtr<const GUID*>(), FromBits<void*>(0ULL), InvalidHandle<std::uint32_t>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoCreateInstanceFromApp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstanceFromApp(InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(1U), InvalidHandle<std::uint32_t>(), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(5U)), 0x80070057ULL, false, 0x0U, "CoCreateInstanceFromApp[sized_scratch_buf]");
    // ole32!CoDecodeProxy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoDecodeProxy(FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), bank.SizedStruct<void*>(2U, 256U)), 0x80070057ULL, false, 0x0U, "CoDecodeProxy[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoDecodeProxy(FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), bank.SizedStruct<void*>(2U, 32U)), 0x80070057ULL, false, 0x0U, "CoDecodeProxy[calib_typed_sized32]");
    // ole32!CoDisconnectContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoDisconnectContext(FromBits<std::uint32_t>(0ULL)), 0x80004021ULL, false, 0x0U, "CoDisconnectContext[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoDisconnectContext(FromBits<std::uint32_t>(1ULL)), 0x80004021ULL, false, 0x0U, "CoDisconnectContext[null_ptr_flag1]");
}

TEST(Func_Cap3_Ole32, Group_02)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // ole32!CoDisconnectObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoDisconnectObject(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "CoDisconnectObject[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoDisconnectObject(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x80070057ULL, false, 0x0U, "CoDisconnectObject[null_ptr_flag1]");
    // ole32!CoDosDateTimeToFileTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoDosDateTimeToFileTime(FromBits<std::uint16_t>(1ULL), FromBits<std::uint16_t>(1ULL), bank.Scratch<FILETIME*>(2U)), 0x0ULL, false, 0x57U, "CoDosDateTimeToFileTime[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoDosDateTimeToFileTime(FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<FILETIME*>(0ULL)), 0x0ULL, false, 0x0U, "CoDosDateTimeToFileTime[null_zero]");
    // ole32!CoFileTimeNow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoFileTimeNow(FromBits<FILETIME*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoFileTimeNow[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoFileTimeNow(bank.Scratch<FILETIME*>(0U)), 0x0ULL, false, 0x0U, "CoFileTimeNow[calib_typed_scratch]");
    // ole32!CoFileTimeToDosDateTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoFileTimeToDosDateTime(bank.Scratch<FILETIME*>(0U), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<std::uint16_t*>(2U)), 0x0ULL, false, 0x57U, "CoFileTimeToDosDateTime[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoFileTimeToDosDateTime(FromBits<FILETIME*>(1ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x0U, "CoFileTimeToDosDateTime[arg0_one]");
    // ole32!CoFreeAllLibraries
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoFreeAllLibraries(), 0x0ULL, false, 0x0U, "CoFreeAllLibraries[zero_arg_idempotent]");
    // ole32!CoFreeLibrary
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoFreeLibrary(FromBits<HINSTANCE>(0ULL)), 0x0ULL, false, 0x7EU, "CoFreeLibrary[null_zero]");
    // ole32!CoGetApartmentID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetApartmentID(FromBits<std::int32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x80070057ULL, false, 0x0U, "CoGetApartmentID[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetApartmentID(FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x80070057ULL, false, 0x0U, "CoGetApartmentID[calib_typed_scratch]");
    // ole32!CoGetCallContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCallContext(InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(1U)), 0x80010117ULL, false, 0x7EU, "CoGetCallContext[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCallContext(InvalidGuidPtr<const GUID*>(), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetCallContext[calib_NullOrEmpty]");
    // ole32!CoGetCallState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCallState(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x0U, "CoGetCallState[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCallState(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "CoGetCallState[calib_typed_scratch]");
    // ole32!CoGetCallerTID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCallerTID(FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetCallerTID[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCallerTID(bank.Scratch<std::uint32_t*>(0U)), 0x0ULL, false, 0x0U, "CoGetCallerTID[calib_typed_scratch]");
    // ole32!CoGetCancelObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCancelObject(FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(2U)), 0x8001011EULL, false, 0x0U, "CoGetCancelObject[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCancelObject(FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void**>(2U, 32U)), 0x8001011EULL, false, 0x0U, "CoGetCancelObject[calib_typed_sized32]");
    // ole32!CoGetClassObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetClassObject(InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetClassObject[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetClassObject(InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x80040154ULL, false, 0x36B7U, "CoGetClassObject[alt_flags_1]");
    // ole32!CoGetClassVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetClassVersion(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetClassVersion[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetClassVersion(bank.SizedStruct<void*>(0U, 256U), bank.SizedStruct<std::uint32_t*>(1U, 256U), bank.SizedStruct<std::uint32_t*>(2U, 256U)), 0x80070057ULL, false, 0x0U, "CoGetClassVersion[calib_typed_scratch]");
    // ole32!CoGetComCatalog
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetComCatalog(bank.Scratch<void*>(0U), bank.Scratch<void**>(1U)), 0x80004002ULL, false, 0x0U, "CoGetComCatalog[invalid_handle_scratch]");
    // ole32!CoGetDefaultContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetDefaultContext(FromBits<std::int32_t>(0ULL), InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void**>(2U, 256U)), 0x80070057ULL, false, 0x0U, "CoGetDefaultContext[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetDefaultContext(FromBits<std::int32_t>(0ULL), InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void**>(2U, 32U)), 0x80070057ULL, false, 0x0U, "CoGetDefaultContext[calib_typed_sized32]");
    // ole32!CoGetInstanceFromFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetInstanceFromFile(FromBits<void*>(0ULL), InvalidGuidPtr<GUID*>(), FromBits<void*>(0ULL), InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetInstanceFromFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetInstanceFromFile(bank.Scratch<void*>(0U), InvalidGuidPtr<GUID*>(), bank.Scratch<void*>(2U), InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U)), 0x80070057ULL, false, 0x0U, "CoGetInstanceFromFile[invalid_handle_scratch]");
    // ole32!CoGetInterceptor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetInterceptor(InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(1U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(3U)), 0x80070057ULL, false, 0x0U, "CoGetInterceptor[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetInterceptor(InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void*>(1U, 32U), InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void**>(3U, 32U)), 0x80070057ULL, false, 0x0U, "CoGetInterceptor[calib_typed_sized32]");
    // ole32!CoGetInterceptorForOle32
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetInterceptorForOle32(InvalidGuidPtr<void*>(), bank.Scratch<void*>(1U), InvalidGuidPtr<void*>(), bank.Scratch<char**>(3U)), 0x80070057ULL, false, 0x0U, "CoGetInterceptorForOle32[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetInterceptorForOle32(InvalidGuidPtr<void*>(), bank.SizedStruct<void*>(1U, 32U), InvalidGuidPtr<void*>(), bank.SizedStruct<char**>(3U, 32U)), 0x80070057ULL, false, 0x0U, "CoGetInterceptorForOle32[calib_typed_sized32]");
    // ole32!CoGetInterceptorFromTypeInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetInterceptorFromTypeInfo(InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(1U), bank.SizedStruct<void*>(2U, 256U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x80070057ULL, false, 0x0U, "CoGetInterceptorFromTypeInfo[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetInterceptorFromTypeInfo(InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U), InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void**>(4U, 32U)), 0x80070057ULL, false, 0x0U, "CoGetInterceptorFromTypeInfo[calib_typed_sized32]");
    // ole32!CoGetMalloc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetMalloc(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(1U)), 0x80070057ULL, false, 0x0U, "CoGetMalloc[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetMalloc(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x80070057ULL, false, 0x0U, "CoGetMalloc[invalid_handle_scratch]");
    // ole32!CoGetMarshalSizeMax
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetMarshalSizeMax(bank.OutLen<std::uint32_t*>(0U, 0ULL), InvalidGuidPtr<const GUID*>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetMarshalSizeMax[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetMarshalSizeMax(FromBits<std::uint32_t*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetMarshalSizeMax[calib_null_zero]");
    // ole32!CoGetObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetObject(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetObject[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetObject(FromPtr<const wchar_t*>(kAlphaWide), bank.SizedStruct<void*>(1U, 256U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(3U)), 0x80070057ULL, false, 0x0U, "CoGetObject[calib_typed_alpha_cap256]");
    // ole32!CoGetPSClsid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetPSClsid(FromBits<const GUID*>(0ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x3F0U, "CoGetPSClsid[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetPSClsid(FromBits<const GUID*>(1ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetPSClsid[arg0_one]");
    // ole32!CoGetProcessIdentifier
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetProcessIdentifier(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "CoGetProcessIdentifier[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetProcessIdentifier(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetProcessIdentifier[calib_NullOrEmpty]");
    // ole32!CoGetStdMarshalEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetStdMarshalEx(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetStdMarshalEx[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetStdMarshalEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetStdMarshalEx[calib_null_zero]");
}

TEST(Func_Cap3_Ole32, Group_03)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // ole32!CoGetTreatAsClass
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetTreatAsClass(FromBits<const GUID*>(1ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetTreatAsClass[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetTreatAsClass(FromBits<const GUID*>(2ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetTreatAsClass[arg0_two]");
    // ole32!CoHandlePriorityEventsFromMessagePump
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoHandlePriorityEventsFromMessagePump(), 0x0ULL, false, 0x0U, "CoHandlePriorityEventsFromMessagePump[calib_zero_arg_v2]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoHandlePriorityEventsFromMessagePump(), 0x0ULL, false, 0x0U, "CoHandlePriorityEventsFromMessagePump[zero_arg_idempotent_repeat]");
    // ole32!CoImpersonateClient
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoImpersonateClient(), 0x80010117ULL, false, 0x0U, "CoImpersonateClient[zero_arg_idempotent]");
    // ole32!CoInitializeSecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoInitializeSecurity(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoInitializeSecurity[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoInitializeSecurity(FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoInitializeSecurity[null_ptr_flag1]");
    // ole32!CoInstall
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoInstall(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoInstall[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoInstall(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoInstall[null_ptr_flag1]");
    // ole32!CoInvalidateRemoteMachineBindings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoInvalidateRemoteMachineBindings(FromBits<wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoInvalidateRemoteMachineBindings[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoInvalidateRemoteMachineBindings(bank.Scratch<wchar_t*>(0U)), 0x80013ULL, false, 0x0U, "CoInvalidateRemoteMachineBindings[calib_typed_scratch]");
    // ole32!CoIsHandlerConnected
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoIsHandlerConnected(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CoIsHandlerConnected[calib_null_zero]");
    // ole32!CoIsOle1Class
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoIsOle1Class(InvalidGuidPtr<const GUID*>()), 0x0ULL, false, 0x0U, "CoIsOle1Class[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoIsOle1Class(FromBits<const GUID*>(0ULL)), 0x0ULL, false, 0x0U, "CoIsOle1Class[calib_null_zero]");
    // ole32!CoLoadLibrary
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoLoadLibrary(FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "CoLoadLibrary[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoLoadLibrary(FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "CoLoadLibrary[null_ptr_flag1]");
    // ole32!CoMarshalHresult
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoMarshalHresult(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "CoMarshalHresult[null_zero]");
    // ole32!CoMarshalInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoMarshalInterface(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "CoMarshalInterface[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoMarshalInterface(bank.SizedStruct<void*>(0U, 32U), InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void*>(2U, 32U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(4U, 32U), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "CoMarshalInterface[calib_typed_sized32]");
    // ole32!CoPopServiceDomain
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoPopServiceDomain(FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CoPopServiceDomain[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoPopServiceDomain(bank.Scratch<void**>(0U)), 0x8004E004ULL, false, 0x0U, "CoPopServiceDomain[calib_typed_scratch]");
    // ole32!CoPushServiceDomain
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoPushServiceDomain(FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "CoPushServiceDomain[calib_typed_scratch]");
    // ole32!CoQueryClientBlanket
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoQueryClientBlanket(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), bank.Scratch<wchar_t**>(2U), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t*>(0ULL)), 0x80010117ULL, false, 0x0U, "CoQueryClientBlanket[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoQueryClientBlanket(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<wchar_t**>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U), bank.Scratch<std::uint32_t*>(6U)), 0x80010117ULL, false, 0x0U, "CoQueryClientBlanket[invalid_handle_scratch]");
    // ole32!CoQueryProxyBlanket
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoQueryProxyBlanket(FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<wchar_t**>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.Scratch<void*>(6U), bank.OutLen<std::uint32_t*>(7U, 0ULL)), 0x80070057ULL, false, 0x0U, "CoQueryProxyBlanket[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoQueryProxyBlanket(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t**>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoQueryProxyBlanket[calib_null_zero]");
    // ole32!CoQueryReleaseObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoQueryReleaseObject(FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "CoQueryReleaseObject[calib_null_zero]");
    // ole32!CoReactivateObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoReactivateObject(FromBits<void*>(1ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoReactivateObject[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoReactivateObject(FromBits<void*>(2ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoReactivateObject[arg0_two]");
    // ole32!CoRegisterActivationFilter
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterActivationFilter(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRegisterActivationFilter[null_zero]");
    // ole32!CoRegisterClassObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterClassObject(FromBits<const GUID*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRegisterClassObject[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterClassObject(FromBits<const GUID*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRegisterClassObject[null_ptr_flag1]");
    // ole32!CoRegisterInitializeSpy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterInitializeSpy(FromBits<void*>(0ULL), FromBits<ULARGE_INTEGER*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRegisterInitializeSpy[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterInitializeSpy(FromBits<void*>(0ULL), bank.Scratch<ULARGE_INTEGER*>(1U)), 0x80070057ULL, false, 0x0U, "CoRegisterInitializeSpy[null_first_out_scratch]");
    // ole32!CoRegisterMallocSpy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterMallocSpy(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRegisterMallocSpy[null_zero]");
    // ole32!CoRegisterPSClsid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterPSClsid(FromBits<const GUID*>(0ULL), FromBits<const GUID*>(0ULL)), 0x80070057ULL, false, 0x3F0U, "CoRegisterPSClsid[null_zero]");
    // ole32!CoRegisterSurrogate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterSurrogate(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRegisterSurrogate[null_zero]");
    // ole32!CoReleaseMarshalData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoReleaseMarshalData(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoReleaseMarshalData[calib_null_zero]");
    // ole32!CoResumeClassObjects
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCoResumeClassObjects(), { 0x0ULL, 0x800706C6ULL }, "CoResumeClassObjects[calib_zero_arg_v2]");
}

TEST(Func_Cap3_Ole32, Group_04)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // ole32!CoRetireServer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRetireServer(bank.Scratch<void*>(0U)), 0x80070057ULL, false, 0x0U, "CoRetireServer[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRetireServer(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRetireServer[null_zero]");
    // ole32!CoRevertToSelf
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRevertToSelf(), 0x80010117ULL, false, 0x0U, "CoRevertToSelf[zero_arg_idempotent]");
    // ole32!CoRevokeMallocSpy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRevokeMallocSpy(), 0x800401FBULL, false, 0x0U, "CoRevokeMallocSpy[zero_arg_idempotent]");
    // ole32!CoSetCancelObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoSetCancelObject(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CoSetCancelObject[calib_null_zero]");
    // ole32!CoSetProxyBlanket
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoSetProxyBlanket(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "CoSetProxyBlanket[calib_null_zero]");
    // ole32!CoSuspendClassObjects
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoSuspendClassObjects(), 0x0ULL, false, 0x0U, "CoSuspendClassObjects[zero_arg_idempotent]");
    // ole32!CoTaskMemAlloc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoTaskMemAlloc(FromBits<std::size_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x8U, "CoTaskMemAlloc[arg0_neg42]");
    // ole32!CoTestCancel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoTestCancel(), 0x80010117ULL, false, 0x7EU, "CoTestCancel[zero_arg_idempotent]");
    // ole32!CoTreatAsClass
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoTreatAsClass(FromBits<const GUID*>(1ULL), FromBits<const GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoTreatAsClass[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoTreatAsClass(FromBits<const GUID*>(0ULL), FromBits<const GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoTreatAsClass[calib_null_zero]");
    // ole32!CoTryGetInterceptorForAppModelVirtualization
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoTryGetInterceptorForAppModelVirtualization(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<const void*>(2U), bank.Scratch<char**>(3U)), 0x80070057ULL, false, 0x0U, "CoTryGetInterceptorForAppModelVirtualization[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoTryGetInterceptorForAppModelVirtualization(InvalidGuidPtr<void*>(), bank.SizedStruct<void*>(1U, 32U), InvalidGuidPtr<const void*>(), bank.SizedStruct<char**>(3U, 32U)), 0x80070057ULL, false, 0x0U, "CoTryGetInterceptorForAppModelVirtualization[calib_typed_sized32]");
    // ole32!CoUnloadingWOW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoUnloadingWOW(FromBits<std::int32_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "CoUnloadingWOW[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoUnloadingWOW(FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "CoUnloadingWOW[calib_scalar_ch_a]");
    // ole32!CoUnmarshalHresult
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoUnmarshalHresult(bank.Scratch<void*>(0U), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoUnmarshalHresult[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoUnmarshalHresult(FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoUnmarshalHresult[null_zero]");
    // ole32!CoUnmarshalInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoUnmarshalInterface(FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CoUnmarshalInterface[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoUnmarshalInterface(FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CoUnmarshalInterface[null_zero]");
    // ole32!CoVrfGetThreadState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoVrfGetThreadState(bank.Scratch<std::uint64_t*>(0U)), 0x0ULL, false, 0x0U, "CoVrfGetThreadState[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoVrfGetThreadState(FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoVrfGetThreadState[null_zero]");
    // ole32!CoWaitForMultipleHandles
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoWaitForMultipleHandles(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleHandles[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoWaitForMultipleHandles(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleHandles[null_ptr_flag1]");
    // ole32!CoWaitForMultipleObjects
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoWaitForMultipleObjects(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const HANDLE*>(0ULL), bank.Scratch<std::uint32_t*>(4U)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleObjects[null_first_out_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoWaitForMultipleObjects(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const HANDLE*>(0ULL), bank.Scratch<std::uint32_t*>(4U)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleObjects[null_first_out_scratch]");
    // ole32!ComPs_NdrDllCanUnloadNow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeComPs_NdrDllCanUnloadNow(FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "ComPs_NdrDllCanUnloadNow[null_zero]");
    // ole32!ComPs_NdrDllRegisterProxy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeComPs_NdrDllRegisterProxy(FromBits<void*>(0ULL), bank.Scratch<void**>(1U), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U), bank.Scratch<void**>(4U)), 0x80070057ULL, false, 0x0U, "ComPs_NdrDllRegisterProxy[null_first_out_scratch]");
    // ole32!ComPs_NdrDllUnregisterProxy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeComPs_NdrDllUnregisterProxy(FromBits<void*>(0ULL), bank.Scratch<void**>(1U), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U), bank.Scratch<void**>(4U)), 0x0ULL, false, 0x0U, "ComPs_NdrDllUnregisterProxy[null_first_out_scratch]");
    // ole32!CreateDataAdviseHolder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDataAdviseHolder(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CreateDataAdviseHolder[null_zero]");
    // ole32!CreateDataCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDataCache(FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), InvalidGuidPtr<const GUID*>(), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CreateDataCache[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDataCache(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(3U)), 0x80070057ULL, false, 0x0U, "CreateDataCache[invalid_handle_scratch]");
    // ole32!CreateErrorInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateErrorInfo(FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CreateErrorInfo[null_zero]");
    // ole32!CreateObjrefMoniker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateObjrefMoniker(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CreateObjrefMoniker[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateObjrefMoniker(FromBits<void*>(1ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CreateObjrefMoniker[arg0_one]");
    // ole32!CreateOleAdviseHolder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateOleAdviseHolder(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CreateOleAdviseHolder[null_zero]");
    // ole32!DcomChannelSetHResult
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDcomChannelSetHResult(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DcomChannelSetHResult[calib_null_zero]");
}

TEST(Func_Cap3_Ole32, Group_05)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // ole32!DdeBindToObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeBindToObject(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(1ULL), bank.Scratch<void*>(3U), bank.Scratch<void**>(4U)), 0x8000FFFFULL, false, 0x57U, "DdeBindToObject[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeBindToObject(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(3U), bank.Scratch<void**>(4U)), 0x8000FFFFULL, false, 0x57U, "DdeBindToObject[alt_flags_invalid]");
    // ole32!DeletePatternAndExtensionTables
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeletePatternAndExtensionTables(), 0x0ULL, false, 0x0U, "DeletePatternAndExtensionTables[zero_arg_idempotent]");
    // ole32!DestroyRunningObjectTable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDestroyRunningObjectTable(), 0x0ULL, false, 0x0U, "DestroyRunningObjectTable[zero_arg_idempotent]");
    // ole32!DoDragDrop
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDoDragDrop(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(3U)), 0x800401F0ULL, false, 0x0U, "DoDragDrop[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDoDragDrop(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U)), 0x800401F0ULL, false, 0x0U, "DoDragDrop[invalid_handle_scratch]");
    // ole32!EnableHookObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableHookObject(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x8000FFFFULL, false, 0x0U, "EnableHookObject[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableHookObject(FromBits<std::int32_t>(1ULL), FromBits<std::int32_t*>(0ULL)), 0x8000FFFFULL, false, 0x0U, "EnableHookObject[null_ptr_flag1]");
    // ole32!FindExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindExt(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "FindExt[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindExt(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "FindExt[calib_null_zero]");
    // ole32!GetActiveObjectExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetActiveObjectExt(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x36B7U, "GetActiveObjectExt[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetActiveObjectExt(bank.Scratch<const void*>(0U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x36B7U, "GetActiveObjectExt[invalid_handle_scratch]");
    // ole32!GetClassFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClassFile(FromBits<const wchar_t*>(0ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetClassFile[calib_null_zero]");
    // ole32!GetConvertStg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetConvertStg(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetConvertStg[calib_null_zero]");
    // ole32!GetDocumentBitStg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDocumentBitStg(FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "GetDocumentBitStg[calib_null_zero]");
    // ole32!GetHookInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetHookInterface(FromBits<void**>(0ULL)), 0x80004002ULL, false, 0x0U, "GetHookInterface[null_zero]");
    // ole32!GetObjectFromRotByPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetObjectFromRotByPath(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x800401E3ULL, false, 0x0U, "GetObjectFromRotByPath[invalid_handle_scratch]");
    // ole32!GetRunningObjectTable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRunningObjectTable(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "GetRunningObjectTable[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRunningObjectTable(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "GetRunningObjectTable[alt_flags_invalid]");
    // ole32!HBRUSH_UserFree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHBRUSH_UserFree(FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "HBRUSH_UserFree[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHBRUSH_UserFree(FromBits<std::uint32_t*>(0ULL), bank.Scratch<void**>(1U)), 0x0ULL, false, 0x0U, "HBRUSH_UserFree[null_first_out_scratch]");
    // ole32!HMETAFILEPICT_UserFree64
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHMETAFILEPICT_UserFree64(FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "HMETAFILEPICT_UserFree64[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHMETAFILEPICT_UserFree64(FromBits<std::uint32_t*>(0ULL), bank.Scratch<void**>(1U)), 0x0ULL, false, 0x0U, "HMETAFILEPICT_UserFree64[null_first_out_scratch]");
#else
    { const auto missing = API::ResolveHMETAFILEPICT_UserFree64(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ole32!HMETAFILEPICT_UserSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHMETAFILEPICT_UserSize(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void**>(2U)), 0x108ULL, false, 0x0U, "HMETAFILEPICT_UserSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHMETAFILEPICT_UserSize(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0x8ULL, false, 0x0U, "HMETAFILEPICT_UserSize[invalid_handle_scratch]");
    // ole32!HMETAFILEPICT_UserSize64
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHMETAFILEPICT_UserSize64(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void**>(2U)), 0x110ULL, false, 0x0U, "HMETAFILEPICT_UserSize64[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHMETAFILEPICT_UserSize64(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0x10ULL, false, 0x0U, "HMETAFILEPICT_UserSize64[invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveHMETAFILEPICT_UserSize64(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ole32!HMETAFILE_UserFree64
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHMETAFILE_UserFree64(FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "HMETAFILE_UserFree64[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHMETAFILE_UserFree64(FromBits<std::uint32_t*>(0ULL), bank.Scratch<void**>(1U)), 0x0ULL, false, 0x0U, "HMETAFILE_UserFree64[null_first_out_scratch]");
#else
    { const auto missing = API::ResolveHMETAFILE_UserFree64(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ole32!HMETAFILE_UserSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHMETAFILE_UserSize(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void**>(2U)), 0x108ULL, false, 0x0U, "HMETAFILE_UserSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHMETAFILE_UserSize(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0x8ULL, false, 0x0U, "HMETAFILE_UserSize[invalid_handle_scratch]");
    // ole32!HMETAFILE_UserSize64
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHMETAFILE_UserSize64(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void**>(2U)), 0x110ULL, false, 0x0U, "HMETAFILE_UserSize64[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHMETAFILE_UserSize64(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0x10ULL, false, 0x0U, "HMETAFILE_UserSize64[invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveHMETAFILE_UserSize64(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ole32!HPALETTE_UserFree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHPALETTE_UserFree(FromBits<std::uint32_t*>(0ULL), FromBits<HPALETTE*>(0ULL)), 0x0ULL, false, 0x0U, "HPALETTE_UserFree[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHPALETTE_UserFree(FromBits<std::uint32_t*>(0ULL), bank.Scratch<HPALETTE*>(1U)), 0x0ULL, false, 0x0U, "HPALETTE_UserFree[null_first_out_scratch]");
    // ole32!HPALETTE_UserFreeExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHPALETTE_UserFreeExt(FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "HPALETTE_UserFreeExt[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHPALETTE_UserFreeExt(FromBits<std::uint32_t*>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "HPALETTE_UserFreeExt[null_first_out_scratch]");
    // ole32!HPALETTE_UserMarshalExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHPALETTE_UserMarshalExt(FromBits<std::uint32_t*>(1ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "HPALETTE_UserMarshalExt[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHPALETTE_UserMarshalExt(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "HPALETTE_UserMarshalExt[calib_null_zero]");
    // ole32!HPALETTE_UserSizeExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHPALETTE_UserSizeExt(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(2U)), 0x108ULL, false, 0x0U, "HPALETTE_UserSizeExt[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHPALETTE_UserSizeExt(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x8ULL, false, 0x0U, "HPALETTE_UserSizeExt[invalid_handle_scratch]");
    // ole32!HWND_UserFree64Ext
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHWND_UserFree64Ext(FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "HWND_UserFree64Ext[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHWND_UserFree64Ext(FromBits<std::uint32_t*>(0ULL), bank.Scratch<void**>(1U)), 0x0ULL, false, 0x0U, "HWND_UserFree64Ext[null_first_out_scratch]");
#else
    { const auto missing = API::ResolveHWND_UserFree64Ext(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
}

TEST(Func_Cap3_Ole32, Group_06)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // ole32!HWND_UserFreeExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHWND_UserFreeExt(FromBits<std::uint32_t*>(0ULL), FromBits<HWND*>(0ULL)), 0x0ULL, false, 0x0U, "HWND_UserFreeExt[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHWND_UserFreeExt(FromBits<std::uint32_t*>(0ULL), bank.Scratch<HWND*>(1U)), 0x0ULL, false, 0x0U, "HWND_UserFreeExt[null_first_out_scratch]");
    // ole32!HWND_UserMarshal64Ext
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHWND_UserMarshal64Ext(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "HWND_UserMarshal64Ext[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHWND_UserMarshal64Ext(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "HWND_UserMarshal64Ext[calib_null_zero]");
#else
    { const auto missing = API::ResolveHWND_UserMarshal64Ext(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ole32!HWND_UserSize64Ext
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHWND_UserSize64Ext(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void**>(2U)), 0x108ULL, false, 0x0U, "HWND_UserSize64Ext[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHWND_UserSize64Ext(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0x8ULL, false, 0x0U, "HWND_UserSize64Ext[invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveHWND_UserSize64Ext(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ole32!HWND_UserSizeExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHWND_UserSizeExt(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<HWND*>(2U)), 0x108ULL, false, 0x0U, "HWND_UserSizeExt[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHWND_UserSizeExt(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<HWND*>(2U)), 0x8ULL, false, 0x0U, "HWND_UserSizeExt[invalid_handle_scratch]");
    // ole32!HkOleRegisterObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHkOleRegisterObject(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80004002ULL, false, 0x0U, "HkOleRegisterObject[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHkOleRegisterObject(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x80004002ULL, false, 0x0U, "HkOleRegisterObject[null_ptr_flag1]");
    // ole32!IsAccelerator
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsAccelerator(InvalidHandle<HACCEL>(), FromBits<std::int32_t>(0ULL), FromBits<MSG*>(0ULL), bank.Scratch<std::uint16_t*>(3U)), 0x0ULL, false, 0x0U, "IsAccelerator[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsAccelerator(InvalidHwnd<HACCEL>(), FromBits<std::int32_t>(0ULL), bank.Scratch<MSG*>(2U), bank.Scratch<std::uint16_t*>(3U)), 0x0ULL, false, 0x0U, "IsAccelerator[calib_invalid_handle_scratch]");
    // ole32!IsEqualGUID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsEqualGUID(bank.Scratch<std::uint64_t*>(0U), bank.Scratch<std::uint64_t*>(1U)), 0x1ULL, false, 0x0U, "IsEqualGUID[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsEqualGUID(bank.SizedStruct<std::uint64_t*>(0U, 32U), bank.SizedStruct<std::uint64_t*>(1U, 32U)), 0x1ULL, false, 0x0U, "IsEqualGUID[calib_typed_sized32]");
    // ole32!IsValidIid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidIid(FromBits<void*>(1ULL)), 0x1ULL, false, 0x0U, "IsValidIid[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidIid(FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "IsValidIid[calib_NullOrEmpty]");
    // ole32!IsValidInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidInterface(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "IsValidInterface[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidInterface(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x1ULL, false, 0x0U, "IsValidInterface[calib_scalar_neg42]");
    // ole32!IsValidPtrIn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidPtrIn(FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x1ULL, false, 0x0U, "IsValidPtrIn[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidPtrIn(bank.Scratch<const void*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "IsValidPtrIn[calib_scratch_cap_256]");
    // ole32!IsValidPtrOut
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidPtrOut(FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x1ULL, false, 0x0U, "IsValidPtrOut[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidPtrOut(bank.Scratch<void*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "IsValidPtrOut[calib_scratch_cap_256]");
    // ole32!MkParseDisplayName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMkParseDisplayName(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "MkParseDisplayName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMkParseDisplayName(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U)), 0x80070057ULL, false, 0x0U, "MkParseDisplayName[invalid_handle_scratch]");
    // ole32!MonikerLoadTypeLib
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMonikerLoadTypeLib(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void**>(1U)), 0x80070057ULL, false, 0x0U, "MonikerLoadTypeLib[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMonikerLoadTypeLib(FromBits<const wchar_t*>(0ULL), FromBits<void**>(0ULL)), 0x8007000EULL, false, 0xCBU, "MonikerLoadTypeLib[calib_null_zero]");
    // ole32!MonikerRelativePathTo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMonikerRelativePathTo(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x80070057ULL, false, 0x0U, "MonikerRelativePathTo[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMonikerRelativePathTo(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "MonikerRelativePathTo[invalid_handle_scratch]");
    // ole32!OleConvertIStorageToOLESTREAM
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleConvertIStorageToOLESTREAM(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleConvertIStorageToOLESTREAM[calib_null_zero]");
    // ole32!OleConvertIStorageToOLESTREAMEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleConvertIStorageToOLESTREAMEx(FromBits<void*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleConvertIStorageToOLESTREAMEx[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleConvertIStorageToOLESTREAMEx(bank.Scratch<void*>(0U), FromBits<std::uint16_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0x80040066ULL, false, 0x0U, "OleConvertIStorageToOLESTREAMEx[calib_typed_alpha_cap256]");
    // ole32!OleConvertOLESTREAMToIStorage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleConvertOLESTREAMToIStorage(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleConvertOLESTREAMToIStorage[calib_null_zero]");
    // ole32!OleConvertOLESTREAMToIStorage2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleConvertOLESTREAMToIStorage2(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleConvertOLESTREAMToIStorage2[null_zero]");
    // ole32!OleConvertOLESTREAMToIStorageEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleConvertOLESTREAMToIStorageEx(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleConvertOLESTREAMToIStorageEx[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleConvertOLESTREAMToIStorageEx(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), bank.Scratch<std::uint16_t*>(2U), bank.SizedStruct<std::int32_t*>(3U, 32U), bank.SizedStruct<std::int32_t*>(4U, 32U), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.SizedStruct<void*>(6U, 32U)), 0x80040069ULL, false, 0x0U, "OleConvertOLESTREAMToIStorageEx[calib_typed_sized32]");
    // ole32!OleConvertOLESTREAMToIStorageEx2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleConvertOLESTREAMToIStorageEx2(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::int32_t*>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleConvertOLESTREAMToIStorageEx2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleConvertOLESTREAMToIStorageEx2(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleConvertOLESTREAMToIStorageEx2[null_zero]");
    // ole32!OleCreate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreate(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void**>(6U)), 0x80040154ULL, false, 0x36B7U, "OleCreate[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreate(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void**>(6U)), 0x80040154ULL, false, 0x12AU, "OleCreate[invalid_handle_scratch]");
    // ole32!OleCreateDefaultHandler
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateDefaultHandler(InvalidGuidPtr<const GUID*>(), FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateDefaultHandler[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateDefaultHandler(InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(1U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(3U)), 0x80070057ULL, false, 0x0U, "OleCreateDefaultHandler[invalid_handle_scratch]");
    // ole32!OleCreateEmbeddingHelper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateEmbeddingHelper(InvalidGuidPtr<const GUID*>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateEmbeddingHelper[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateEmbeddingHelper(InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(3U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(5U)), 0x80070057ULL, false, 0x0U, "OleCreateEmbeddingHelper[invalid_handle_scratch]");
    // ole32!OleCreateEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateEx(InvalidGuidPtr<const GUID*>(), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateEx(InvalidGuidPtr<const GUID*>(), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<std::uint32_t*>(8U), bank.Scratch<void*>(9U), bank.Scratch<void*>(10U), bank.Scratch<void**>(11U)), 0x80070057ULL, false, 0x0U, "OleCreateEx[invalid_handle_scratch]");
    // ole32!OleCreateFromData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateFromData(FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateFromData[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateFromData(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateFromData[opt_null_out]");
}

TEST(Func_Cap3_Ole32, Group_07)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // ole32!OleCreateFromDataEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateFromDataEx(FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateFromDataEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateFromDataEx(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<std::uint32_t*>(8U), bank.Scratch<void*>(9U), bank.Scratch<void*>(10U), bank.Scratch<void**>(11U)), 0x80070057ULL, false, 0x0U, "OleCreateFromDataEx[invalid_handle_scratch]");
    // ole32!OleCreateFromFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateFromFile(FromBits<const void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateFromFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateFromFile(bank.Scratch<const void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void**>(7U)), 0x80030002ULL, false, 0x3U, "OleCreateFromFile[invalid_handle_scratch]");
    // ole32!OleCreateFromFileEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateFromFileEx(InvalidGuidPtr<const GUID*>(), FromPtr<const wchar_t*>(kSampleWide), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateFromFileEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateFromFileEx(InvalidGuidPtr<const GUID*>(), FromPtr<const wchar_t*>(kEmptyWide), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<std::uint32_t*>(9U), bank.Scratch<void*>(10U), bank.Scratch<void*>(11U), bank.Scratch<void**>(12U)), 0x80070057ULL, false, 0x0U, "OleCreateFromFileEx[invalid_handle_scratch]");
    // ole32!OleCreateLink
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateLink(FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateLink[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateLink(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void**>(6U)), 0x80040068ULL, false, 0x0U, "OleCreateLink[alt_flags_1]");
    // ole32!OleCreateLinkEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateLinkEx(FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateLinkEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateLinkEx(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<std::uint32_t*>(8U), bank.Scratch<void*>(9U), bank.Scratch<void*>(10U), bank.Scratch<void**>(11U)), 0x80070057ULL, false, 0x0U, "OleCreateLinkEx[invalid_handle_scratch]");
    // ole32!OleCreateLinkFromData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateLinkFromData(FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateLinkFromData[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateLinkFromData(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateLinkFromData[opt_null_out]");
    // ole32!OleCreateLinkFromDataEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateLinkFromDataEx(FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateLinkFromDataEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateLinkFromDataEx(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<std::uint32_t*>(8U), bank.Scratch<void*>(9U), bank.Scratch<void*>(10U), bank.Scratch<void**>(11U)), 0x80070057ULL, false, 0x0U, "OleCreateLinkFromDataEx[invalid_handle_scratch]");
    // ole32!OleCreateLinkToFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateLinkToFile(FromPtr<const wchar_t*>(kSampleWide), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateLinkToFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateLinkToFile(FromPtr<const wchar_t*>(kEmptyWide), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void**>(6U)), 0x80030002ULL, false, 0x3U, "OleCreateLinkToFile[invalid_handle_scratch]");
    // ole32!OleCreateLinkToFileEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateLinkToFileEx(FromPtr<const wchar_t*>(kSampleWide), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateLinkToFileEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateLinkToFileEx(FromPtr<const wchar_t*>(kEmptyWide), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<std::uint32_t*>(8U), bank.Scratch<void*>(9U), bank.Scratch<void*>(10U), bank.Scratch<void**>(11U)), 0x80070057ULL, false, 0x0U, "OleCreateLinkToFileEx[invalid_handle_scratch]");
    // ole32!OleCreateStaticFromData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateStaticFromData(FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleCreateStaticFromData[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleCreateStaticFromData(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void**>(6U)), 0x80070057ULL, false, 0x0U, "OleCreateStaticFromData[invalid_handle_scratch]");
    // ole32!OleDestroyMenuDescriptor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleDestroyMenuDescriptor(FromBits<void*>(0ULL)), 0x80070006ULL, false, 0x0U, "OleDestroyMenuDescriptor[null_zero]");
    // ole32!OleDraw
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleDraw(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleDraw[calib_null_zero]");
    // ole32!OleIconToCursorExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleIconToCursorExt(bank.LiveModule<HINSTANCE>(), FromBits<HICON>(0ULL)), 0x0ULL, false, 0x57AU, "OleIconToCursorExt[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleIconToCursorExt(FromBits<HINSTANCE>(0ULL), FromBits<HICON>(0ULL)), 0x0ULL, false, 0x57AU, "OleIconToCursorExt[null_zero]");
    // ole32!OleIsRunning
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleIsRunning(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "OleIsRunning[calib_null_zero]");
    // ole32!OleLoad
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleLoad(FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleLoad[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleLoad(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(2U), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleLoad[opt_null_out]");
    // ole32!OleLoadFromStream
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleLoadFromStream(bank.Scratch<void*>(0U), FromBits<const void*>(1ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleLoadFromStream[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleLoadFromStream(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleLoadFromStream[null_zero]");
    // ole32!OleLoadPictureExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleLoadPictureExt(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(16ULL), FromBits<std::int32_t>(1ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(16ULL), FromBits<char>(1ULL), FromBits<void**>(0ULL)), 0x80004003ULL, false, 0x0U, "OleLoadPictureExt[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleLoadPictureExt(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char>(0ULL), FromBits<void**>(0ULL)), 0x80004003ULL, false, 0x0U, "OleLoadPictureExt[null_zero]");
    // ole32!OleLoadPicturePathExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleLoadPicturePathExt(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleLoadPicturePathExt[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleLoadPicturePathExt(FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleLoadPicturePathExt[null_zero]");
    // ole32!OleLockRunning
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleLockRunning(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "OleLockRunning[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleLockRunning(FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x80070057ULL, false, 0x0U, "OleLockRunning[null_ptr_flag1]");
    // ole32!OleMetafilePictFromIconAndLabel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleMetafilePictFromIconAndLabel(FromBits<HICON>(0ULL), bank.Scratch<wchar_t*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "OleMetafilePictFromIconAndLabel[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleMetafilePictFromIconAndLabel(FromBits<HICON>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "OleMetafilePictFromIconAndLabel[null_zero]");
    // ole32!OleNoteObjectVisible
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleNoteObjectVisible(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "OleNoteObjectVisible[calib_null_zero]");
    // ole32!OleQueryCreateFromData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleQueryCreateFromData(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleQueryCreateFromData[calib_null_zero]");
    // ole32!OleQueryLinkFromData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleQueryLinkFromData(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleQueryLinkFromData[calib_null_zero]");
    // ole32!OleRegEnumFormatEtc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleRegEnumFormatEtc(InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleRegEnumFormatEtc[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleRegEnumFormatEtc(InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x80040154ULL, false, 0x0U, "OleRegEnumFormatEtc[invalid_handle_scratch]");
    // ole32!OleRegEnumVerbs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleRegEnumVerbs(InvalidGuidPtr<const GUID*>(), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleRegEnumVerbs[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleRegEnumVerbs(InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(1U)), 0x80040154ULL, false, 0x3F0U, "OleRegEnumVerbs[invalid_handle_scratch]");
}

TEST(Func_Cap3_Ole32, Group_08)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // ole32!OleRegGetMiscStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleRegGetMiscStatus(InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleRegGetMiscStatus[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleRegGetMiscStatus(InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U)), 0x80040154ULL, false, 0x0U, "OleRegGetMiscStatus[invalid_handle_scratch]");
    // ole32!OleRegGetUserType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleRegGetUserType(InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t**>(0ULL)), 0x80070057ULL, false, 0x0U, "OleRegGetUserType[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleRegGetUserType(InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t**>(2U)), 0x80040154ULL, false, 0x3F0U, "OleRegGetUserType[invalid_handle_scratch]");
    // ole32!OleReleaseEnumVerbCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleReleaseEnumVerbCache(), 0x0ULL, false, 0x0U, "OleReleaseEnumVerbCache[zero_arg_idempotent]");
    // ole32!OleRun
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleRun(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleRun[null_zero]");
    // ole32!OleSave
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleSave(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "OleSave[null_zero]");
    // ole32!OleSavePictureFileExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleSavePictureFileExt(FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x800A017CULL, false, 0x0U, "OleSavePictureFileExt[null_zero]");
    // ole32!OleSaveToStream
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleSaveToStream(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleSaveToStream[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleSaveToStream(FromBits<void*>(1ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleSaveToStream[arg0_one]");
    // ole32!OleSetAutoConvert
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleSetAutoConvert(InvalidGuidPtr<const GUID*>(), InvalidGuidPtr<const GUID*>()), 0x80040154ULL, false, 0x0U, "OleSetAutoConvert[calib_typed_scratch]");
    // ole32!OleSetContainedObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleSetContainedObject(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "OleSetContainedObject[calib_null_zero]");
    // ole32!OleSetMenuDescriptor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleSetMenuDescriptor(FromBits<void*>(0ULL), FromBits<HWND>(0ULL), FromBits<HWND>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x8004000FULL, false, 0x0U, "OleSetMenuDescriptor[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleSetMenuDescriptor(bank.Scratch<void*>(0U), InvalidHwnd<HWND>(), InvalidHwnd<HWND>(), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x8004000FULL, false, 0x0U, "OleSetMenuDescriptor[calib_typed_scratch]");
    // ole32!OleTranslateAccelerator
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleTranslateAccelerator(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<MSG*>(0ULL)), 0x80070057ULL, false, 0x0U, "OleTranslateAccelerator[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleTranslateAccelerator(bank.Scratch<void*>(0U), bank.SizedStruct<void*>(1U, 256U), bank.Scratch<MSG*>(2U)), 0x1ULL, false, 0x0U, "OleTranslateAccelerator[calib_typed_scratch]");
    // ole32!OleTranslateColorExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleTranslateColorExt(FromBits<std::uint32_t>(0ULL), InvalidHwnd<HPALETTE>(), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "OleTranslateColorExt[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOleTranslateColorExt(FromBits<std::uint32_t>(0ULL), InvalidHwnd<HPALETTE>(), bank.SizedStruct<std::uint32_t*>(2U, 32U)), 0x0ULL, false, 0x0U, "OleTranslateColorExt[calib_typed_sized32]");
    // ole32!ProgIDFromCLSID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProgIDFromCLSID(InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(1U)), 0x80040154ULL, false, 0x0U, "ProgIDFromCLSID[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProgIDFromCLSID(InvalidGuidPtr<const GUID*>(), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "ProgIDFromCLSID[calib_NullOrEmpty]");
    // ole32!PropSysAllocString
    bank.ResetError();
    ExpectExactOutcome(API::InvokePropSysAllocString(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0xCBU, "PropSysAllocString[null_zero]");
    // ole32!PropSysFreeString
    bank.ResetError();
    ExpectExactOutcome(API::InvokePropSysFreeString(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "PropSysFreeString[null_zero]");
    // ole32!PropVariantChangeType
    bank.ResetError();
    ExpectExactOutcome(API::InvokePropVariantChangeType(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint16_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PropVariantChangeType[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePropVariantChangeType(FromBits<std::uintptr_t>(2ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint16_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PropVariantChangeType[arg0_two]");
    // ole32!ReadClassStg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadClassStg(FromBits<void*>(0ULL), InvalidGuidPtr<GUID*>()), 0x80070057ULL, false, 0x0U, "ReadClassStg[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadClassStg(FromBits<void*>(1ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "ReadClassStg[arg0_one]");
    // ole32!ReadClassStm
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadClassStm(FromBits<void*>(0ULL), InvalidGuidPtr<GUID*>()), 0x80070057ULL, false, 0x0U, "ReadClassStm[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadClassStm(FromBits<void*>(1ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "ReadClassStm[arg0_one]");
    // ole32!ReadFmtUserTypeStg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadFmtUserTypeStg(FromBits<void*>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<wchar_t**>(0ULL)), 0x80070057ULL, false, 0x0U, "ReadFmtUserTypeStg[calib_null_zero]");
    // ole32!ReadOleStg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadOleStg(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "ReadOleStg[calib_null_zero]");
    // ole32!ReadStorageProperties
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadStorageProperties(FromBits<void*>(1ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "ReadStorageProperties[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadStorageProperties(FromBits<void*>(2ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "ReadStorageProperties[arg0_two]");
    // ole32!RegisterActiveObjectExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterActiveObjectExt(FromBits<std::uintptr_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x57U, "RegisterActiveObjectExt[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterActiveObjectExt(FromBits<std::uintptr_t>(1ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x80070057ULL, false, 0x57U, "RegisterActiveObjectExt[null_ptr_flag1]");
    // ole32!RegisterDragDrop
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterDragDrop(FromBits<HWND>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "RegisterDragDrop[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterDragDrop(InvalidHwnd<HWND>(), bank.Scratch<void*>(1U)), 0x80040102ULL, false, 0x0U, "RegisterDragDrop[calib_invalid_handle_scratch]");
    // ole32!ReleaseStgMedium
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleaseStgMedium(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "ReleaseStgMedium[null_zero]");
    // ole32!RevokeActiveObjectExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRevokeActiveObjectExt(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "RevokeActiveObjectExt[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRevokeActiveObjectExt(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "RevokeActiveObjectExt[null_ptr_flag1]");
}

TEST(Func_Cap3_Ole32, Group_09)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // ole32!RevokeDragDrop
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRevokeDragDrop(FromBits<HWND>(0ULL)), 0x80040102ULL, false, 0x0U, "RevokeDragDrop[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRevokeDragDrop(InvalidHwnd<HWND>()), 0x80040102ULL, false, 0x0U, "RevokeDragDrop[calib_invalid_handle_zero]");
    // ole32!RoGetAgileReference
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoGetAgileReference(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U)), 0x80070057ULL, false, 0x0U, "RoGetAgileReference[alt_flags_invalid]");
    // ole32!SNB_UserFree64
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSNB_UserFree64(FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "SNB_UserFree64[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSNB_UserFree64(FromBits<std::uint32_t*>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "SNB_UserFree64[null_first_out_scratch]");
#else
    { const auto missing = API::ResolveSNB_UserFree64(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ole32!SNB_UserSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSNB_UserSize(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(2U)), 0x10CULL, false, 0x0U, "SNB_UserSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSNB_UserSize(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0xCULL, false, 0x0U, "SNB_UserSize[invalid_handle_scratch]");
    // ole32!SNB_UserSize64
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSNB_UserSize64(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(2U)), 0x110ULL, false, 0x0U, "SNB_UserSize64[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSNB_UserSize64(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x10ULL, false, 0x0U, "SNB_UserSize64[invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveSNB_UserSize64(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ole32!STGMEDIUM_UserFree64
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSTGMEDIUM_UserFree64(FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "STGMEDIUM_UserFree64[calib_null_zero]");
#else
    { const auto missing = API::ResolveSTGMEDIUM_UserFree64(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ole32!STGMEDIUM_UserFreeExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSTGMEDIUM_UserFreeExt(FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "STGMEDIUM_UserFreeExt[calib_null_zero]");
    // ole32!STGMEDIUM_UserMarshalExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSTGMEDIUM_UserMarshalExt(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "STGMEDIUM_UserMarshalExt[calib_null_zero]");
    // ole32!STGMEDIUM_UserSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSTGMEDIUM_UserSize(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(2U)), 0x108ULL, false, 0x0U, "STGMEDIUM_UserSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSTGMEDIUM_UserSize(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x8ULL, false, 0x0U, "STGMEDIUM_UserSize[invalid_handle_scratch]");
    // ole32!STGMEDIUM_UserSize64
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSTGMEDIUM_UserSize64(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(2U)), 0x110ULL, false, 0x0U, "STGMEDIUM_UserSize64[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSTGMEDIUM_UserSize64(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x10ULL, false, 0x0U, "STGMEDIUM_UserSize64[invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveSTGMEDIUM_UserSize64(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ole32!STGMEDIUM_UserSizeExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSTGMEDIUM_UserSizeExt(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0xCULL, false, 0x0U, "STGMEDIUM_UserSizeExt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSTGMEDIUM_UserSizeExt(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x8ULL, false, 0x0U, "STGMEDIUM_UserSizeExt[invalid_handle_scratch]");
    // ole32!SetConvertStg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetConvertStg(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "SetConvertStg[null_zero]");
    // ole32!SetDocumentBitStg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDocumentBitStg(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "SetDocumentBitStg[null_zero]");
    // ole32!StdTypesGetClassObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStdTypesGetClassObject(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void**>(2U)), 0x8000FFFFULL, false, 0x0U, "StdTypesGetClassObject[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStdTypesGetClassObject(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void**>(2U)), 0x8000FFFFULL, false, 0x0U, "StdTypesGetClassObject[invalid_handle_scratch]");
    // ole32!StgConvertPropertyToVariant
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgConvertPropertyToVariant(bank.Scratch<const void*>(0U), FromBits<std::uint16_t>(1ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "StgConvertPropertyToVariant[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgConvertPropertyToVariant(bank.Scratch<const void*>(0U), FromBits<std::uint16_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "StgConvertPropertyToVariant[alt_flags_invalid]");
    // ole32!StgCreatePropStg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgCreatePropStg(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "StgCreatePropStg[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgCreatePropStg(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "StgCreatePropStg[null_zero]");
    // ole32!StgGetIFillLockBytesOnFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgGetIFillLockBytesOnFile(FromBits<const wchar_t*>(0ULL), FromBits<void**>(0ULL)), 0x800300FEULL, false, 0x0U, "StgGetIFillLockBytesOnFile[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgGetIFillLockBytesOnFile(FromBits<const wchar_t*>(0ULL), bank.Scratch<void**>(1U)), 0x800300FEULL, false, 0x0U, "StgGetIFillLockBytesOnFile[null_first_out_scratch]");
    // ole32!StgGetIFillLockBytesOnILockBytes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgGetIFillLockBytesOnILockBytes(FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x800300FEULL, false, 0x0U, "StgGetIFillLockBytesOnILockBytes[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgGetIFillLockBytesOnILockBytes(FromBits<void*>(0ULL), bank.Scratch<void**>(1U)), 0x800300FEULL, false, 0x0U, "StgGetIFillLockBytesOnILockBytes[null_first_out_scratch]");
    // ole32!StgOpenAsyncDocfileOnIFillLockBytes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgOpenAsyncDocfileOnIFillLockBytes(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x800300FEULL, false, 0x0U, "StgOpenAsyncDocfileOnIFillLockBytes[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgOpenAsyncDocfileOnIFillLockBytes(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void**>(0ULL)), 0x800300FEULL, false, 0x0U, "StgOpenAsyncDocfileOnIFillLockBytes[null_ptr_flag1]");
    // ole32!StgOpenPropStg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgOpenPropStg(bank.Scratch<void*>(0U), FromBits<const void*>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "StgOpenPropStg[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgOpenPropStg(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "StgOpenPropStg[null_zero]");
    // ole32!StgOpenStorage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgOpenStorage(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t* const*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x80030009ULL, false, 0x0U, "StgOpenStorage[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgOpenStorage(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<const wchar_t* const*>(3U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(5U)), 0x80030057ULL, false, 0x0U, "StgOpenStorage[alt_flags_1]");
    // ole32!StgOpenStorageOnHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgOpenStorageOnHandle(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<const void*>(4U, 256U), bank.Scratch<void**>(5U)), 0x800300FFULL, false, 0x0U, "StgOpenStorageOnHandle[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgOpenStorageOnHandle(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<const void*>(4U), bank.Scratch<void**>(5U)), 0x800300FFULL, false, 0x0U, "StgOpenStorageOnHandle[invalid_handle_scratch]");
    // ole32!StgOpenStorageOnILockBytes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgOpenStorageOnILockBytes(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t* const*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x80030009ULL, false, 0x0U, "StgOpenStorageOnILockBytes[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgOpenStorageOnILockBytes(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t* const*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void**>(0ULL)), 0x80030009ULL, false, 0x0U, "StgOpenStorageOnILockBytes[null_ptr_flag1]");
    // ole32!StgSetTimes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgSetTimes(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const FILETIME*>(1U), bank.Scratch<const FILETIME*>(2U), bank.Scratch<const FILETIME*>(3U)), 0x80030003ULL, false, 0x3U, "StgSetTimes[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgSetTimes(FromBits<const wchar_t*>(0ULL), FromBits<const FILETIME*>(0ULL), FromBits<const FILETIME*>(0ULL), FromBits<const FILETIME*>(0ULL)), 0x800300FCULL, false, 0x0U, "StgSetTimes[null_zero]");
    // ole32!UpdateProcessTracing
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateProcessTracing(FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x80070057ULL, false, 0x0U, "UpdateProcessTracing[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateProcessTracing(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "UpdateProcessTracing[null_zero]");
}

TEST(Func_Cap3_Ole32, Group_10)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // ole32!UtGetDvtd32Info
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUtGetDvtd32Info(bank.Scratch<void*>(0U), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "UtGetDvtd32Info[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUtGetDvtd32Info(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x80070057ULL, false, 0x0U, "UtGetDvtd32Info[invalid_handle_scratch]");
    // ole32!WdtpInterfacePointer_UserFree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserFree(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserFree[null_zero]");
    // ole32!WdtpInterfacePointer_UserFree64
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserFree64(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserFree64[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserFree64(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserFree64[calib_null_zero]");
#else
    { const auto missing = API::ResolveWdtpInterfacePointer_UserFree64(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ole32!WdtpInterfacePointer_UserMarshal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserMarshal(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserMarshal[calib_null_zero]");
    // ole32!WdtpInterfacePointer_UserMarshal64
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserMarshal64(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserMarshal64[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserMarshal64(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserMarshal64[calib_null_zero]");
#else
    { const auto missing = API::ResolveWdtpInterfacePointer_UserMarshal64(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ole32!WdtpInterfacePointer_UserSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserSize(FromBits<std::uintptr_t>(0ULL), InvalidHandle<std::uint8_t>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserSize[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserSize(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserSize[null_zero]");
    // ole32!WdtpInterfacePointer_UserSize64
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserSize64(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserSize64[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserSize64(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserSize64[calib_null_zero]");
#else
    { const auto missing = API::ResolveWdtpInterfacePointer_UserSize64(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ole32!WriteClassStg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteClassStg(FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>()), 0x80070057ULL, false, 0x0U, "WriteClassStg[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteClassStg(FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "WriteClassStg[null_zero]");
    // ole32!WriteClassStm
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteClassStm(FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>()), 0x80070057ULL, false, 0x0U, "WriteClassStm[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteClassStm(FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "WriteClassStm[null_zero]");
    // ole32!WriteFmtUserTypeStg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteFmtUserTypeStg(FromBits<void*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "WriteFmtUserTypeStg[null_zero]");
    // ole32!WriteOleStg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteOleStg(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "WriteOleStg[null_zero]");
    // ole32!WriteStorageProperties
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteStorageProperties(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "WriteStorageProperties[null_zero]");
}
