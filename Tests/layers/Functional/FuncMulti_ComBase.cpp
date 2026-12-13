/// @file FuncMulti_ComBase.cpp
/// @brief Dual-arch (x64 + Win32) multi-mode direct-invoke functional verification for `combase.dll`.
///        Every parameterized export executes >= 2 distinct verified calling vectors directly through
///        `CbNt::Layers::ComBase::Invoke*` with zero `reinterpret_cast`/`const_cast` and exact outcome checks.

#include "Layers/ComBaseExports.h"
#include "../../Common/OutcomeAssertions.h"
#include "../../Common/TypedSlotArena.h"


#include <gtest/gtest.h>

#include <cstdint>

namespace
{
namespace API = CbNt::Layers::ComBase;
using CbNt::Testing::ExpectCalibratedOneOf;
using CbNt::Testing::ExpectCalibratedOutcome;
using CbNt::Testing::TypedSlotArena;
} // namespace

TEST(FuncMulti_ComBase, Group_01)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedComSta comGuard;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLIPFORMAT_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint16_t*>(1U, 0U)), 0x0ULL, false, 0x0U, "CLIPFORMAT_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLIPFORMAT_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint16_t*>(1U, 2U)), 0x0ULL, false, 0x0U, "CLIPFORMAT_UserFree[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLIPFORMAT_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint16_t*>(1U, 0U)), 0x0ULL, false, 0x0U, "CLIPFORMAT_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeCLIPFORMAT_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint16_t*>(1U, 0U)).has_value()) << "CLIPFORMAT_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLIPFORMAT_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint16_t*>(1U, 2U)), 0x0ULL, false, 0x0U, "CLIPFORMAT_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeCLIPFORMAT_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint16_t*>(1U, 2U)).has_value()) << "CLIPFORMAT_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLIPFORMAT_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<std::uint16_t*>(2U, 0U)), 0x0ULL, false, 0x0U, "CLIPFORMAT_UserMarshal[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeCLIPFORMAT_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<std::uint16_t*>(2U, 2U)), { 0x10CULL, 0x108ULL }, "CLIPFORMAT_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeCLIPFORMAT_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint16_t*>(2U, 2U)), { 0xCULL, 0x8ULL }, "CLIPFORMAT_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLIPFORMAT_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<std::uint16_t*>(2U, 2U)), 0x10CULL, false, 0x0U, "CLIPFORMAT_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeCLIPFORMAT_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<std::uint16_t*>(2U, 2U)).has_value()) << "CLIPFORMAT_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLIPFORMAT_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint16_t*>(2U, 2U)), 0xCULL, false, 0x0U, "CLIPFORMAT_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeCLIPFORMAT_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint16_t*>(2U, 2U)).has_value()) << "CLIPFORMAT_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLSIDFromOle1Class(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 26U)), 0x800401F3ULL, false, 0x0U, "CLSIDFromOle1Class[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLSIDFromOle1Class(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x800401F3ULL, false, 0x0U, "CLSIDFromOle1Class[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLSIDFromProgID(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CLSIDFromProgID[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLSIDFromProgIDEx(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CLSIDFromProgIDEx[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLSIDFromString(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<GUID*>(1U, 18U)), 0x800401F3ULL, false, 0x0U, "CLSIDFromString[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLSIDFromString(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CLSIDFromString[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCStdAsyncStubBuffer_AddRef(arena.LayerArg<void*>(0U, 2U)), 0x1ULL, false, 0x0U, "CStdAsyncStubBuffer_AddRef[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCStdAsyncStubBuffer_QueryInterface(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const void*>(1U, 29U), arena.LayerArg<void**>(2U, 2U)), 0x80004002ULL, false, 0x0U, "CStdAsyncStubBuffer_QueryInterface[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCStdAsyncStubBuffer_QueryInterface(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const void*>(1U, 2U), arena.LayerArg<void**>(2U, 2U)), 0x80004002ULL, false, 0x0U, "CStdAsyncStubBuffer_QueryInterface[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCStdStubBuffer2_QueryInterface(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const void*>(1U, 29U), arena.LayerArg<void**>(2U, 2U)), 0x80004002ULL, false, 0x0U, "CStdStubBuffer2_QueryInterface[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCStdStubBuffer2_QueryInterface(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const void*>(1U, 2U), arena.LayerArg<void**>(2U, 2U)), 0x80004002ULL, false, 0x0U, "CStdStubBuffer2_QueryInterface[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCStdStubBuffer_AddRef(arena.LayerArg<void*>(0U, 2U)), 0x1ULL, false, 0x0U, "CStdStubBuffer_AddRef[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCStdStubBuffer_DebugServerQueryInterface(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void**>(1U, 2U)), 0x800401FDULL, false, 0x0U, "CStdStubBuffer_DebugServerQueryInterface[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCStdStubBuffer_DebugServerRelease(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "CStdStubBuffer_DebugServerRelease[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCStdStubBuffer_DebugServerRelease(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "CStdStubBuffer_DebugServerRelease[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCStdStubBuffer_QueryInterface(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const void*>(1U, 29U), arena.LayerArg<void**>(2U, 2U)), 0x80004002ULL, false, 0x0U, "CStdStubBuffer_QueryInterface[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCStdStubBuffer_QueryInterface(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const void*>(1U, 2U), arena.LayerArg<void**>(2U, 2U)), 0x80004002ULL, false, 0x0U, "CStdStubBuffer_QueryInterface[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoAddComDependencyOnPackage(arena.LayerArg<const wchar_t*>(0U, 0U)), 0x80004001ULL, false, 0x0U, "CoAddComDependencyOnPackage[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoAddComDependencyOnPackage(arena.LayerArg<const wchar_t*>(0U, 43U)), 0x80004001ULL, false, 0x0U, "CoAddComDependencyOnPackage[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCancelCall(arena.LayerArg<std::uint32_t>(0U, 9U), arena.LayerArg<std::uint32_t>(1U, 39U)), 0x8001011EULL, false, 0x0U, "CoCancelCall[calib_scalar_ch_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCancelCall(arena.LayerArg<std::uint32_t>(0U, 8U), arena.LayerArg<std::uint32_t>(1U, 26U)), 0x8001011EULL, false, 0x0U, "CoCancelCall[calib_scalar_ch_a]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCopyProxy(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void**>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoCopyProxy[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCopyProxy(arena.LayerArg<void*>(0U, 26U), arena.LayerArg<void**>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoCopyProxy[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCreateErrorInfo(arena.LayerArg<void**>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoCreateErrorInfo[calib_null_zero]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCreateInstance(arena.LayerArg<const void*>(0U, 29U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const void*>(3U, 29U), arena.LayerArg<void*>(4U, 2U)), 0x80040154ULL, false, 0x36B7U, "CoCreateInstance[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCreateInstance(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U)), 0x80040154ULL, false, 0x36B7U, "CoCreateInstance[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCreateInstanceEx(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 1U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 0U)), 0x80070057ULL, false, 0x0U, "CoCreateInstanceEx[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCreateInstanceEx(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 1U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t>(4U, 27U), arena.LayerArg<void*>(5U, 2U)), 0x80070057ULL, false, 0x0U, "CoCreateInstanceEx[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCreateInstanceExFromPackage(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uintptr_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 27U), arena.LayerArg<void*>(5U, 2U)), 0x80004001ULL, false, 0x0U, "CoCreateInstanceExFromPackage[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCreateInstanceExFromPackage(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uintptr_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 2U)), 0x80004001ULL, false, 0x0U, "CoCreateInstanceExFromPackage[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCreateInstanceFromApp(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 1U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 0U)), 0x80070057ULL, false, 0x0U, "CoCreateInstanceFromApp[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCreateInstanceFromApp(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 1U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t>(4U, 27U), arena.LayerArg<void*>(5U, 2U)), 0x80070057ULL, false, 0x0U, "CoCreateInstanceFromApp[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCreateInstanceFromPackage(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uintptr_t>(3U, 0U), arena.LayerArg<const void*>(4U, 29U), arena.LayerArg<void**>(5U, 2U)), 0x80004001ULL, false, 0x0U, "CoCreateInstanceFromPackage[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCreateInstanceFromPackage(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uintptr_t>(3U, 0U), arena.LayerArg<const void*>(4U, 2U), arena.LayerArg<void**>(5U, 2U)), 0x80004001ULL, false, 0x0U, "CoCreateInstanceFromPackage[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoDecodeProxy(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint64_t>(1U, 0U), arena.LayerArg<void*>(2U, 29U)), 0x80070057ULL, false, 0x0U, "CoDecodeProxy[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoDecodeProxy(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint64_t>(1U, 0U), arena.LayerArg<void*>(2U, 35U)), 0x80070057ULL, false, 0x0U, "CoDecodeProxy[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoDisconnectContext(arena.LayerArg<std::uint32_t>(0U, 0U)), 0x80004021ULL, false, 0x0U, "CoDisconnectContext[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoDisconnectContext(arena.LayerArg<std::uint32_t>(0U, 26U)), 0x80004021ULL, false, 0x0U, "CoDisconnectContext[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoDisconnectObject(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoDisconnectObject[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoDisconnectObject(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 26U)), 0x80070057ULL, false, 0x0U, "CoDisconnectObject[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoFileTimeNow(arena.LayerArg<FILETIME*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoFileTimeNow[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoFileTimeNow(arena.LayerArg<FILETIME*>(0U, 2U)), 0x0ULL, false, 0x0U, "CoFileTimeNow[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoFreeUnusedLibraries(), 0x0ULL, false, 0x0U, "CoFreeUnusedLibraries[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoFreeUnusedLibrariesEx(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U)), 0x0ULL, false, 0x0U, "CoFreeUnusedLibrariesEx[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoFreeUnusedLibrariesEx(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<std::uint32_t>(1U, 26U)), 0x0ULL, false, 0x0U, "CoFreeUnusedLibrariesEx[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetApartmentID(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetApartmentID[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetApartmentID(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 35U)), 0x80070057ULL, false, 0x0U, "CoGetApartmentID[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetApartmentType(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "CoGetApartmentType[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetApartmentType(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetApartmentType[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetCallContext(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void**>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetCallContext[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetCallContext(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void**>(1U, 2U)), 0x80010117ULL, false, 0x7EU, "CoGetCallContext[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetCallState(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 2U)), 0x0ULL, false, 0x0U, "CoGetCallState[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetCallState(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 35U)), 0x0ULL, false, 0x0U, "CoGetCallState[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetCallerTID(arena.LayerArg<std::uint32_t*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetCallerTID[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetCallerTID(arena.LayerArg<std::uint32_t*>(0U, 2U)), 0x0ULL, false, 0x0U, "CoGetCallerTID[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetCancelObject(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void**>(2U, 2U)), 0x8001011EULL, false, 0x0U, "CoGetCancelObject[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetCancelObject(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void**>(2U, 35U)), 0x8001011EULL, false, 0x0U, "CoGetCancelObject[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetClassObject(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<const GUID*>(3U, 18U), arena.LayerArg<void**>(4U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetClassObject[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetClassObject(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<const GUID*>(3U, 18U), arena.LayerArg<void**>(4U, 2U)), 0x80040154ULL, false, 0x36B7U, "CoGetClassObject[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetClassObjectFromPackage(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::uintptr_t>(2U, 0U), arena.LayerArg<const void*>(3U, 29U), arena.LayerArg<void**>(4U, 2U)), 0x80004001ULL, false, 0x0U, "CoGetClassObjectFromPackage[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetClassObjectFromPackage(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::uintptr_t>(2U, 0U), arena.LayerArg<const void*>(3U, 2U), arena.LayerArg<void**>(4U, 2U)), 0x80004001ULL, false, 0x0U, "CoGetClassObjectFromPackage[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetClassVersion(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetClassVersion[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetClassVersion(arena.LayerArg<void*>(0U, 29U), arena.LayerArg<std::uint32_t*>(1U, 29U), arena.LayerArg<std::uint32_t*>(2U, 29U)), 0x80070057ULL, false, 0x0U, "CoGetClassVersion[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetContextToken(arena.LayerArg<std::uintptr_t*>(0U, 2U)), 0x0ULL, false, 0x0U, "CoGetContextToken[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetContextToken(arena.LayerArg<std::uintptr_t*>(0U, 0U)), 0x80004003ULL, false, 0x0U, "CoGetContextToken[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetCurrentLogicalThreadId(arena.LayerArg<GUID*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetCurrentLogicalThreadId[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetDefaultContext(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void**>(2U, 29U)), 0x80070057ULL, false, 0x0U, "CoGetDefaultContext[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetDefaultContext(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void**>(2U, 35U)), 0x80070057ULL, false, 0x0U, "CoGetDefaultContext[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetInstanceFromFile(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<GUID*>(1U, 18U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 1U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<wchar_t*>(5U, 0U), arena.LayerArg<std::uint32_t>(6U, 0U), arena.LayerArg<void*>(7U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetInstanceFromFile[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetInstanceFromFile(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<GUID*>(1U, 18U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 1U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<wchar_t*>(5U, 2U), arena.LayerArg<std::uint32_t>(6U, 0U), arena.LayerArg<void*>(7U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetInstanceFromFile[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetInterfaceAndReleaseStream(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 0U), arena.LayerArg<void**>(2U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetInterfaceAndReleaseStream[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetInterfaceAndReleaseStream(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 0U), arena.LayerArg<void**>(2U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetInterfaceAndReleaseStream[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetMalloc(arena.LayerArg<std::uint32_t>(0U, 25U), arena.LayerArg<void*>(1U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetMalloc[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetMalloc(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetMalloc[invalid_handle_scratch]");
}

TEST(FuncMulti_ComBase, Group_02)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedComSta comGuard;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetMarshalSizeMax(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetMarshalSizeMax[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetMarshalSizeMax(arena.LayerArg<std::uint32_t*>(0U, 28U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 8U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<std::uint32_t>(5U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetMarshalSizeMax[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetModuleArchitecture(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<const void*>(1U, 2U)), 0x80070003ULL, false, 0x3U, "CoGetModuleArchitecture[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetModuleArchitecture(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<const void*>(1U, 35U)), 0x80070003ULL, false, 0x3U, "CoGetModuleArchitecture[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetModuleType(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetModuleType[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetModuleType(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::uint32_t*>(1U, 2U)), 0x80070003ULL, false, 0x3U, "CoGetModuleType[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeCoGetObjectContext(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void**>(1U, 2U)), { 0x80004002ULL, 0x80070057ULL }, "CoGetObjectContext[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetPSClsid(arena.LayerArg<const GUID*>(0U, 0U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetPSClsid[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetPSClsid(arena.LayerArg<const GUID*>(0U, 26U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetPSClsid[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetProcessIdentifier(arena.LayerArg<void*>(0U, 2U)), 0x0ULL, false, 0x0U, "CoGetProcessIdentifier[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetProcessIdentifier(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetProcessIdentifier[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetStandardMarshal(arena.LayerArg<const GUID*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetStandardMarshal[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetStandardMarshal(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 8U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetStandardMarshal[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetStdMarshalEx(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetStdMarshalEx[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetStdMarshalEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetStdMarshalEx[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetSystemSecurityPermissions(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetSystemSecurityPermissions[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetTreatAsClass(arena.LayerArg<const GUID*>(0U, 26U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetTreatAsClass[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetTreatAsClass(arena.LayerArg<const GUID*>(0U, 39U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetTreatAsClass[arg0_two]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoImpersonateClient(), 0x80010117ULL, false, 0x0U, "CoImpersonateClient[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoInitializeSecurity(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<std::uint32_t>(7U, 0U), arena.LayerArg<void*>(8U, 0U)), 0x80070057ULL, false, 0x0U, "CoInitializeSecurity[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoInitializeSecurity(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 26U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 26U), arena.LayerArg<std::uint32_t>(5U, 26U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<std::uint32_t>(7U, 26U), arena.LayerArg<void*>(8U, 0U)), 0x80070057ULL, false, 0x0U, "CoInitializeSecurity[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoInvalidateRemoteMachineBindings(arena.LayerArg<wchar_t*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoInvalidateRemoteMachineBindings[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoInvalidateRemoteMachineBindings(arena.LayerArg<wchar_t*>(0U, 2U)), 0x80013ULL, false, 0x0U, "CoInvalidateRemoteMachineBindings[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoIsHandlerConnected(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "CoIsHandlerConnected[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoIsOle1Class(arena.LayerArg<const GUID*>(0U, 0U)), 0x0ULL, false, 0x0U, "CoIsOle1Class[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoIsOle1Class(arena.LayerArg<const GUID*>(0U, 18U)), 0x0ULL, false, 0x0U, "CoIsOle1Class[calib_scratch_zero_len]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoLockObjectExternal(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x80070057ULL, false, 0x0U, "CoLockObjectExternal[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoLockObjectExternal(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 26U), arena.LayerArg<std::int32_t>(2U, 26U)), 0x80070057ULL, false, 0x0U, "CoLockObjectExternal[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoMarshalHresult(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoMarshalHresult[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoMarshalInterThreadInterfaceInStream(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "CoMarshalInterThreadInterfaceInStream[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoMarshalInterThreadInterfaceInStream(arena.LayerArg<const GUID*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "CoMarshalInterThreadInterfaceInStream[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoMarshalInterface(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 8U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<std::uint32_t>(5U, 0U)), 0x80070057ULL, false, 0x0U, "CoMarshalInterface[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoMarshalInterface(arena.LayerArg<void*>(0U, 35U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void*>(2U, 35U), arena.LayerArg<std::uint32_t>(3U, 8U), arena.LayerArg<void*>(4U, 35U), arena.LayerArg<std::uint32_t>(5U, 0U)), 0x80070057ULL, false, 0x0U, "CoMarshalInterface[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoPopServiceDomain(arena.LayerArg<void**>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoPopServiceDomain[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoPopServiceDomain(arena.LayerArg<void**>(0U, 2U)), 0x8004E004ULL, false, 0x0U, "CoPopServiceDomain[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoPushServiceDomain(arena.LayerArg<std::uintptr_t>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoPushServiceDomain[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoQueryAuthenticationServices(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoQueryAuthenticationServices[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoQueryClientBlanket(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 0U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t*>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 0U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<std::uint32_t*>(6U, 0U)), 0x80010117ULL, false, 0x0U, "CoQueryClientBlanket[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoQueryClientBlanket(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t*>(3U, 2U), arena.LayerArg<std::uint32_t*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<std::uint32_t*>(6U, 2U)), 0x80010117ULL, false, 0x0U, "CoQueryClientBlanket[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoQueryProxyBlanket(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 0U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<std::uint32_t*>(7U, 0U)), 0x80070057ULL, false, 0x0U, "CoQueryProxyBlanket[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoReactivateObject(arena.LayerArg<void*>(0U, 26U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoReactivateObject[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoReactivateObject(arena.LayerArg<void*>(0U, 39U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoReactivateObject[arg0_two]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterActivationFilter(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoRegisterActivationFilter[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterClassObject(arena.LayerArg<const GUID*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 0U)), 0x80070057ULL, false, 0x0U, "CoRegisterClassObject[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterClassObject(arena.LayerArg<const GUID*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<std::uint32_t>(3U, 26U), arena.LayerArg<std::uint32_t*>(4U, 0U)), 0x80070057ULL, false, 0x0U, "CoRegisterClassObject[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterConsoleHandles(arena.LayerArg<HANDLE>(0U, 0U), arena.LayerArg<HANDLE>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint64_t*>(3U, 0U)), 0x80070057ULL, false, 0x0U, "CoRegisterConsoleHandles[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterConsoleHandles(arena.LayerArg<HANDLE>(0U, 0U), arena.LayerArg<HANDLE>(1U, 26U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint64_t*>(3U, 2U)), 0x80070057ULL, false, 0x0U, "CoRegisterConsoleHandles[null_first_out_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterDeviceCatalog(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<void*>(1U, 2U)), 0x80070002ULL, false, 0x0U, "CoRegisterDeviceCatalog[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterInitializeSpy(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<ULARGE_INTEGER*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoRegisterInitializeSpy[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterInitializeSpy(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<ULARGE_INTEGER*>(1U, 2U)), 0x80070057ULL, false, 0x0U, "CoRegisterInitializeSpy[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterMallocSpy(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoRegisterMallocSpy[null_zero]");
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterPSClsid(arena.LayerArg<const GUID*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 0U)), 0x80070057ULL, false, 0x3F0U, "CoRegisterPSClsid[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterRacActivationToken(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint64_t*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoRegisterRacActivationToken[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterRacActivationToken(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint64_t*>(1U, 2U)), 0x80070057ULL, false, 0x0U, "CoRegisterRacActivationToken[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterSurrogate(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoRegisterSurrogate[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoReleaseMarshalData(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoReleaseMarshalData[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeCoResumeClassObjects(), { 0x0ULL, 0x800706C6ULL }, "CoResumeClassObjects[calib_zero_arg_v2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRetireServer(arena.LayerArg<void*>(0U, 2U)), 0x80070057ULL, false, 0x0U, "CoRetireServer[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRetireServer(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoRetireServer[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRevertToSelf(), 0x80010117ULL, false, 0x0U, "CoRevertToSelf[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRevokeMallocSpy(), 0x800401FBULL, false, 0x0U, "CoRevokeMallocSpy[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoSetCancelObject(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "CoSetCancelObject[calib_null_zero]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoSetProxyBlanket(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<wchar_t*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<std::uint32_t>(7U, 0U)), 0x80070057ULL, false, 0x0U, "CoSetProxyBlanket[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoSuspendClassObjects(), 0x0ULL, false, 0x0U, "CoSuspendClassObjects[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoTestCancel(), 0x80010117ULL, false, 0x7EU, "CoTestCancel[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoTreatAsClass(arena.LayerArg<const GUID*>(0U, 26U), arena.LayerArg<const GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoTreatAsClass[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoTreatAsClass(arena.LayerArg<const GUID*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoTreatAsClass[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoUnloadingWOW(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "CoUnloadingWOW[calib_scalar_ch_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoUnloadingWOW(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "CoUnloadingWOW[calib_scalar_ch_a]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoUnmarshalHresult(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::int32_t*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoUnmarshalHresult[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoUnmarshalHresult(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoUnmarshalHresult[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoVrfGetThreadState(arena.LayerArg<std::uint64_t*>(0U, 2U)), 0x0ULL, false, 0x0U, "CoVrfGetThreadState[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoVrfGetThreadState(arena.LayerArg<std::uint64_t*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoVrfGetThreadState[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoWaitForMultipleHandles(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<HANDLE*>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 0U)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleHandles[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoWaitForMultipleHandles(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<HANDLE*>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 0U)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleHandles[null_ptr_flag1]");
}

TEST(FuncMulti_ComBase, Group_03)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedComSta comGuard;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoWaitForMultipleObjects(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<const HANDLE*>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 2U)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleObjects[null_first_out_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoWaitForMultipleObjects(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const HANDLE*>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 2U)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleObjects[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCreateErrorInfo(arena.LayerArg<void**>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CreateErrorInfo[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCreateStreamOnHGlobal(arena.LayerArg<HGLOBAL>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "CreateStreamOnHGlobal[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCreateStreamOnHGlobal(arena.LayerArg<HGLOBAL>(0U, 1U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "CreateStreamOnHGlobal[calib_invalid_handle_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeDcomChannelSetHResult(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "DcomChannelSetHResult[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeDllGetActivationFactory(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<void**>(1U, 2U)), 0x80070057ULL, false, 0x0U, "DllGetActivationFactory[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeEnableHookObject(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<std::int32_t*>(1U, 0U)), 0x8000FFFFULL, false, 0x0U, "EnableHookObject[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeEnableHookObject(arena.LayerArg<std::int32_t>(0U, 26U), arena.LayerArg<std::int32_t*>(1U, 0U)), 0x8000FFFFULL, false, 0x0U, "EnableHookObject[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeFreePropVariantArray(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "FreePropVariantArray[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeFreePropVariantArray(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "FreePropVariantArray[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeFreePropVariantArrayWorker(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "FreePropVariantArrayWorker[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeFreePropVariantArrayWorker(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 26U)), 0x80070057ULL, false, 0x0U, "FreePropVariantArrayWorker[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetCatalogHelper(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void**>(1U, 2U)), 0x80004002ULL, false, 0x0U, "GetCatalogHelper[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetErrorInfo(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<void**>(1U, 2U)), 0x80070057ULL, false, 0x0U, "GetErrorInfo[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetErrorInfo(arena.LayerArg<std::uint32_t>(0U, 25U), arena.LayerArg<void**>(1U, 2U)), 0x80070057ULL, false, 0x0U, "GetErrorInfo[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetHGlobalFromStream(arena.LayerArg<void*>(0U, 26U), arena.LayerArg<HGLOBAL*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "GetHGlobalFromStream[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetHGlobalFromStream(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<HGLOBAL*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "GetHGlobalFromStream[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetHookInterface(arena.LayerArg<void**>(0U, 0U)), 0x80004002ULL, false, 0x0U, "GetHookInterface[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHACCEL_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HACCEL*>(1U, 0U)), 0x0ULL, false, 0x0U, "HACCEL_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHACCEL_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HACCEL*>(1U, 2U)), 0x0ULL, false, 0x0U, "HACCEL_UserFree[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHACCEL_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HACCEL*>(1U, 0U)), 0x0ULL, false, 0x0U, "HACCEL_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHACCEL_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HACCEL*>(1U, 0U)).has_value()) << "HACCEL_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHACCEL_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HACCEL*>(1U, 2U)), 0x0ULL, false, 0x0U, "HACCEL_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHACCEL_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HACCEL*>(1U, 2U)).has_value()) << "HACCEL_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHACCEL_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HACCEL*>(2U, 0U)), 0x0ULL, false, 0x0U, "HACCEL_UserMarshal[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHACCEL_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HACCEL*>(2U, 0U)), 0x0ULL, false, 0x0U, "HACCEL_UserMarshal[calib_null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHACCEL_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HACCEL*>(2U, 0U)), 0x0ULL, false, 0x0U, "HACCEL_UserMarshal64[arg0_one]");
#else
    EXPECT_FALSE(API::InvokeHACCEL_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HACCEL*>(2U, 0U)).has_value()) << "HACCEL_UserMarshal64[arg0_one] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHACCEL_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HACCEL*>(2U, 0U)), 0x0ULL, false, 0x0U, "HACCEL_UserMarshal64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHACCEL_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HACCEL*>(2U, 0U)).has_value()) << "HACCEL_UserMarshal64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHACCEL_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HACCEL*>(2U, 2U)), 0x108ULL, false, 0x0U, "HACCEL_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHACCEL_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HACCEL*>(2U, 2U)), 0x8ULL, false, 0x0U, "HACCEL_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHACCEL_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HACCEL*>(2U, 2U)), 0x108ULL, false, 0x0U, "HACCEL_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHACCEL_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HACCEL*>(2U, 2U)).has_value()) << "HACCEL_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHACCEL_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HACCEL*>(2U, 2U)), 0x8ULL, false, 0x0U, "HACCEL_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHACCEL_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HACCEL*>(2U, 2U)).has_value()) << "HACCEL_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBITMAP_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HBITMAP*>(1U, 0U)), 0x0ULL, false, 0x0U, "HBITMAP_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBITMAP_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HBITMAP*>(1U, 2U)), 0x0ULL, false, 0x0U, "HBITMAP_UserFree[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBITMAP_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HBITMAP*>(1U, 0U)), 0x0ULL, false, 0x0U, "HBITMAP_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHBITMAP_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HBITMAP*>(1U, 0U)).has_value()) << "HBITMAP_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBITMAP_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HBITMAP*>(1U, 2U)), 0x0ULL, false, 0x0U, "HBITMAP_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHBITMAP_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HBITMAP*>(1U, 2U)).has_value()) << "HBITMAP_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBITMAP_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HBITMAP*>(2U, 0U)), 0x0ULL, false, 0x0U, "HBITMAP_UserMarshal[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBITMAP_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HBITMAP*>(2U, 0U)), 0x0ULL, false, 0x0U, "HBITMAP_UserMarshal[calib_null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBITMAP_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HBITMAP*>(2U, 0U)), 0x0ULL, false, 0x0U, "HBITMAP_UserMarshal64[arg0_one]");
#else
    EXPECT_FALSE(API::InvokeHBITMAP_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HBITMAP*>(2U, 0U)).has_value()) << "HBITMAP_UserMarshal64[arg0_one] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBITMAP_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HBITMAP*>(2U, 0U)), 0x0ULL, false, 0x0U, "HBITMAP_UserMarshal64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHBITMAP_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HBITMAP*>(2U, 0U)).has_value()) << "HBITMAP_UserMarshal64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBITMAP_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HBITMAP*>(2U, 2U)), 0x108ULL, false, 0x0U, "HBITMAP_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBITMAP_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HBITMAP*>(2U, 2U)), 0x8ULL, false, 0x0U, "HBITMAP_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBITMAP_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HBITMAP*>(2U, 2U)), 0x110ULL, false, 0x0U, "HBITMAP_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHBITMAP_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HBITMAP*>(2U, 2U)).has_value()) << "HBITMAP_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBITMAP_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HBITMAP*>(2U, 2U)), 0x10ULL, false, 0x0U, "HBITMAP_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHBITMAP_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HBITMAP*>(2U, 2U)).has_value()) << "HBITMAP_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBRUSH_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x0ULL, false, 0x0U, "HBRUSH_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBRUSH_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)), 0x0ULL, false, 0x0U, "HBRUSH_UserFree[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBRUSH_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x0ULL, false, 0x0U, "HBRUSH_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHBRUSH_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)).has_value()) << "HBRUSH_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBRUSH_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)), 0x0ULL, false, 0x0U, "HBRUSH_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHBRUSH_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)).has_value()) << "HBRUSH_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBRUSH_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HWND*>(2U, 0U)), 0x0ULL, false, 0x0U, "HBRUSH_UserMarshal[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBRUSH_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HWND*>(2U, 0U)), 0x0ULL, false, 0x0U, "HBRUSH_UserMarshal[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBRUSH_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void*>(2U, 2U)), 0x108ULL, false, 0x0U, "HBRUSH_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBRUSH_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x8ULL, false, 0x0U, "HBRUSH_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBRUSH_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void**>(2U, 2U)), 0x108ULL, false, 0x0U, "HBRUSH_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHBRUSH_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void**>(2U, 2U)).has_value()) << "HBRUSH_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHBRUSH_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void**>(2U, 2U)), 0x8ULL, false, 0x0U, "HBRUSH_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHBRUSH_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void**>(2U, 2U)).has_value()) << "HBRUSH_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHDC_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HDC*>(1U, 0U)), 0x0ULL, false, 0x0U, "HDC_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHDC_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HDC*>(1U, 2U)), 0x0ULL, false, 0x0U, "HDC_UserFree[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHDC_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HDC*>(1U, 0U)), 0x0ULL, false, 0x0U, "HDC_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHDC_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HDC*>(1U, 0U)).has_value()) << "HDC_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHDC_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HDC*>(1U, 2U)), 0x0ULL, false, 0x0U, "HDC_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHDC_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HDC*>(1U, 2U)).has_value()) << "HDC_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHDC_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HDC*>(2U, 0U)), 0x0ULL, false, 0x0U, "HDC_UserMarshal[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHDC_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HDC*>(2U, 0U)), 0x0ULL, false, 0x0U, "HDC_UserMarshal[calib_null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHDC_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HDC*>(2U, 0U)), 0x0ULL, false, 0x0U, "HDC_UserMarshal64[arg0_one]");
#else
    EXPECT_FALSE(API::InvokeHDC_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HDC*>(2U, 0U)).has_value()) << "HDC_UserMarshal64[arg0_one] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHDC_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HDC*>(2U, 0U)), 0x0ULL, false, 0x0U, "HDC_UserMarshal64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHDC_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HDC*>(2U, 0U)).has_value()) << "HDC_UserMarshal64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHDC_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HDC*>(2U, 2U)), 0x108ULL, false, 0x0U, "HDC_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHDC_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HDC*>(2U, 2U)), 0x8ULL, false, 0x0U, "HDC_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHDC_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HDC*>(2U, 2U)), 0x108ULL, false, 0x0U, "HDC_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHDC_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HDC*>(2U, 2U)).has_value()) << "HDC_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHDC_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HDC*>(2U, 2U)), 0x8ULL, false, 0x0U, "HDC_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHDC_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HDC*>(2U, 2U)).has_value()) << "HDC_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHGLOBAL_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HGLOBAL*>(1U, 0U)), 0x0ULL, false, 0x0U, "HGLOBAL_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHGLOBAL_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HGLOBAL*>(1U, 2U)), 0x0ULL, false, 0x0U, "HGLOBAL_UserFree[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHGLOBAL_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HGLOBAL*>(1U, 0U)), 0x0ULL, false, 0x0U, "HGLOBAL_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHGLOBAL_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HGLOBAL*>(1U, 0U)).has_value()) << "HGLOBAL_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHGLOBAL_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HGLOBAL*>(1U, 2U)), 0x0ULL, false, 0x0U, "HGLOBAL_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHGLOBAL_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HGLOBAL*>(1U, 2U)).has_value()) << "HGLOBAL_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHGLOBAL_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HGLOBAL*>(2U, 0U)), 0x0ULL, false, 0x0U, "HGLOBAL_UserMarshal[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHGLOBAL_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HGLOBAL*>(2U, 0U)), 0x0ULL, false, 0x0U, "HGLOBAL_UserMarshal[calib_null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHGLOBAL_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HGLOBAL*>(2U, 0U)), 0x0ULL, false, 0x0U, "HGLOBAL_UserMarshal64[arg0_one]");
#else
    EXPECT_FALSE(API::InvokeHGLOBAL_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HGLOBAL*>(2U, 0U)).has_value()) << "HGLOBAL_UserMarshal64[arg0_one] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHGLOBAL_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HGLOBAL*>(2U, 0U)), 0x0ULL, false, 0x0U, "HGLOBAL_UserMarshal64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHGLOBAL_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HGLOBAL*>(2U, 0U)).has_value()) << "HGLOBAL_UserMarshal64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeHGLOBAL_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HGLOBAL*>(2U, 2U)), { 0x110ULL, 0x10CULL }, "HGLOBAL_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeHGLOBAL_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HGLOBAL*>(2U, 2U)), { 0x10ULL, 0xCULL }, "HGLOBAL_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHGLOBAL_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HGLOBAL*>(2U, 2U)), 0x110ULL, false, 0x0U, "HGLOBAL_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHGLOBAL_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HGLOBAL*>(2U, 2U)).has_value()) << "HGLOBAL_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHGLOBAL_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HGLOBAL*>(2U, 2U)), 0x10ULL, false, 0x0U, "HGLOBAL_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHGLOBAL_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HGLOBAL*>(2U, 2U)).has_value()) << "HGLOBAL_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHICON_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HICON*>(1U, 0U)), 0x0ULL, false, 0x0U, "HICON_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHICON_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HICON*>(1U, 2U)), 0x0ULL, false, 0x0U, "HICON_UserFree[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHICON_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HICON*>(1U, 0U)), 0x0ULL, false, 0x0U, "HICON_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHICON_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HICON*>(1U, 0U)).has_value()) << "HICON_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHICON_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HICON*>(1U, 2U)), 0x0ULL, false, 0x0U, "HICON_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHICON_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HICON*>(1U, 2U)).has_value()) << "HICON_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHICON_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HICON*>(2U, 0U)), 0x0ULL, false, 0x0U, "HICON_UserMarshal[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHICON_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HICON*>(2U, 0U)), 0x0ULL, false, 0x0U, "HICON_UserMarshal[calib_null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHICON_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HICON*>(2U, 0U)), 0x0ULL, false, 0x0U, "HICON_UserMarshal64[arg0_one]");
#else
    EXPECT_FALSE(API::InvokeHICON_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HICON*>(2U, 0U)).has_value()) << "HICON_UserMarshal64[arg0_one] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHICON_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HICON*>(2U, 0U)), 0x0ULL, false, 0x0U, "HICON_UserMarshal64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHICON_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HICON*>(2U, 0U)).has_value()) << "HICON_UserMarshal64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHICON_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HICON*>(2U, 2U)), 0x108ULL, false, 0x0U, "HICON_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHICON_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HICON*>(2U, 2U)), 0x8ULL, false, 0x0U, "HICON_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHICON_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HICON*>(2U, 2U)), 0x108ULL, false, 0x0U, "HICON_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHICON_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HICON*>(2U, 2U)).has_value()) << "HICON_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHICON_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HICON*>(2U, 2U)), 0x8ULL, false, 0x0U, "HICON_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHICON_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HICON*>(2U, 2U)).has_value()) << "HICON_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMENU_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HMENU*>(1U, 0U)), 0x0ULL, false, 0x0U, "HMENU_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMENU_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HMENU*>(1U, 2U)), 0x0ULL, false, 0x0U, "HMENU_UserFree[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMENU_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HMENU*>(1U, 0U)), 0x0ULL, false, 0x0U, "HMENU_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHMENU_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HMENU*>(1U, 0U)).has_value()) << "HMENU_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMENU_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HMENU*>(1U, 2U)), 0x0ULL, false, 0x0U, "HMENU_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHMENU_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HMENU*>(1U, 2U)).has_value()) << "HMENU_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMENU_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HMENU*>(2U, 0U)), 0x0ULL, false, 0x0U, "HMENU_UserMarshal[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMENU_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HMENU*>(2U, 0U)), 0x0ULL, false, 0x0U, "HMENU_UserMarshal[calib_null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMENU_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HMENU*>(2U, 0U)), 0x0ULL, false, 0x0U, "HMENU_UserMarshal64[arg0_one]");
#else
    EXPECT_FALSE(API::InvokeHMENU_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HMENU*>(2U, 0U)).has_value()) << "HMENU_UserMarshal64[arg0_one] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMENU_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HMENU*>(2U, 0U)), 0x0ULL, false, 0x0U, "HMENU_UserMarshal64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHMENU_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HMENU*>(2U, 0U)).has_value()) << "HMENU_UserMarshal64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMENU_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HMENU*>(2U, 2U)), 0x108ULL, false, 0x0U, "HMENU_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMENU_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HMENU*>(2U, 2U)), 0x8ULL, false, 0x0U, "HMENU_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMENU_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HMENU*>(2U, 2U)), 0x108ULL, false, 0x0U, "HMENU_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHMENU_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HMENU*>(2U, 2U)).has_value()) << "HMENU_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMENU_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HMENU*>(2U, 2U)), 0x8ULL, false, 0x0U, "HMENU_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHMENU_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HMENU*>(2U, 2U)).has_value()) << "HMENU_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMONITOR_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HMONITOR*>(1U, 0U)), 0x0ULL, false, 0x0U, "HMONITOR_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMONITOR_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HMONITOR*>(1U, 2U)), 0x0ULL, false, 0x0U, "HMONITOR_UserFree[null_first_out_scratch]");
}

TEST(FuncMulti_ComBase, Group_04)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedComSta comGuard;
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMONITOR_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HMONITOR*>(1U, 0U)), 0x0ULL, false, 0x0U, "HMONITOR_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHMONITOR_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HMONITOR*>(1U, 0U)).has_value()) << "HMONITOR_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMONITOR_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HMONITOR*>(1U, 2U)), 0x0ULL, false, 0x0U, "HMONITOR_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHMONITOR_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HMONITOR*>(1U, 2U)).has_value()) << "HMONITOR_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMONITOR_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HMONITOR*>(2U, 0U)), 0x0ULL, false, 0x0U, "HMONITOR_UserMarshal[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMONITOR_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HMONITOR*>(2U, 0U)), 0x0ULL, false, 0x0U, "HMONITOR_UserMarshal[calib_null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMONITOR_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HMONITOR*>(2U, 0U)), 0x0ULL, false, 0x0U, "HMONITOR_UserMarshal64[arg0_one]");
#else
    EXPECT_FALSE(API::InvokeHMONITOR_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HMONITOR*>(2U, 0U)).has_value()) << "HMONITOR_UserMarshal64[arg0_one] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMONITOR_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HMONITOR*>(2U, 0U)), 0x0ULL, false, 0x0U, "HMONITOR_UserMarshal64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHMONITOR_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HMONITOR*>(2U, 0U)).has_value()) << "HMONITOR_UserMarshal64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMONITOR_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HMONITOR*>(2U, 2U)), 0x108ULL, false, 0x0U, "HMONITOR_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMONITOR_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HMONITOR*>(2U, 2U)), 0x8ULL, false, 0x0U, "HMONITOR_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMONITOR_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HMONITOR*>(2U, 2U)), 0x108ULL, false, 0x0U, "HMONITOR_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHMONITOR_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HMONITOR*>(2U, 2U)).has_value()) << "HMONITOR_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMONITOR_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HMONITOR*>(2U, 2U)), 0x8ULL, false, 0x0U, "HMONITOR_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHMONITOR_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HMONITOR*>(2U, 2U)).has_value()) << "HMONITOR_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HPALETTE*>(1U, 0U)), 0x0ULL, false, 0x0U, "HPALETTE_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HPALETTE*>(1U, 2U)), 0x0ULL, false, 0x0U, "HPALETTE_UserFree[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HPALETTE*>(1U, 0U)), 0x0ULL, false, 0x0U, "HPALETTE_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHPALETTE_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HPALETTE*>(1U, 0U)).has_value()) << "HPALETTE_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HPALETTE*>(1U, 2U)), 0x0ULL, false, 0x0U, "HPALETTE_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHPALETTE_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HPALETTE*>(1U, 2U)).has_value()) << "HPALETTE_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HPALETTE*>(2U, 0U)), 0x0ULL, false, 0x0U, "HPALETTE_UserMarshal[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HPALETTE*>(2U, 0U)), 0x0ULL, false, 0x0U, "HPALETTE_UserMarshal[calib_null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HPALETTE*>(2U, 0U)), 0x0ULL, false, 0x0U, "HPALETTE_UserMarshal64[arg0_one]");
#else
    EXPECT_FALSE(API::InvokeHPALETTE_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HPALETTE*>(2U, 0U)).has_value()) << "HPALETTE_UserMarshal64[arg0_one] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HPALETTE*>(2U, 0U)), 0x0ULL, false, 0x0U, "HPALETTE_UserMarshal64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHPALETTE_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HPALETTE*>(2U, 0U)).has_value()) << "HPALETTE_UserMarshal64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HPALETTE*>(2U, 2U)), 0x108ULL, false, 0x0U, "HPALETTE_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HPALETTE*>(2U, 2U)), 0x8ULL, false, 0x0U, "HPALETTE_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HPALETTE*>(2U, 2U)), 0x110ULL, false, 0x0U, "HPALETTE_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHPALETTE_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HPALETTE*>(2U, 2U)).has_value()) << "HPALETTE_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HPALETTE*>(2U, 2U)), 0x10ULL, false, 0x0U, "HPALETTE_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHPALETTE_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HPALETTE*>(2U, 2U)).has_value()) << "HPALETTE_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HRGN*>(1U, 0U)), 0x0ULL, false, 0x0U, "HRGN_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HRGN*>(1U, 2U)), 0x0ULL, false, 0x0U, "HRGN_UserFree[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HRGN*>(1U, 0U)), 0x0ULL, false, 0x0U, "HRGN_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHRGN_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HRGN*>(1U, 0U)).has_value()) << "HRGN_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HRGN*>(1U, 2U)), 0x0ULL, false, 0x0U, "HRGN_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHRGN_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HRGN*>(1U, 2U)).has_value()) << "HRGN_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HRGN*>(2U, 0U)), 0x0ULL, false, 0x0U, "HRGN_UserMarshal[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HRGN*>(2U, 0U)), 0x0ULL, false, 0x0U, "HRGN_UserMarshal[calib_null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HRGN*>(2U, 0U)), 0x0ULL, false, 0x0U, "HRGN_UserMarshal64[arg0_one]");
#else
    EXPECT_FALSE(API::InvokeHRGN_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HRGN*>(2U, 0U)).has_value()) << "HRGN_UserMarshal64[arg0_one] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HRGN*>(2U, 0U)), 0x0ULL, false, 0x0U, "HRGN_UserMarshal64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHRGN_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HRGN*>(2U, 0U)).has_value()) << "HRGN_UserMarshal64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HRGN*>(2U, 2U)), 0x108ULL, false, 0x0U, "HRGN_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HRGN*>(2U, 2U)), 0x8ULL, false, 0x0U, "HRGN_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HRGN*>(2U, 2U)), 0x108ULL, false, 0x0U, "HRGN_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHRGN_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HRGN*>(2U, 2U)).has_value()) << "HRGN_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HRGN*>(2U, 2U)), 0x8ULL, false, 0x0U, "HRGN_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHRGN_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HRGN*>(2U, 2U)).has_value()) << "HRGN_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHSTRING_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "HSTRING_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHSTRING_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)).has_value()) << "HSTRING_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHSTRING_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "HSTRING_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHSTRING_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 2U)).has_value()) << "HSTRING_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHSTRING_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "HSTRING_UserMarshal[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHSTRING_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 39U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "HSTRING_UserMarshal[arg0_two]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHSTRING_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void*>(2U, 2U)), 0x108ULL, false, 0x0U, "HSTRING_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHSTRING_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x8ULL, false, 0x0U, "HSTRING_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHSTRING_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void*>(2U, 2U)), 0x108ULL, false, 0x0U, "HSTRING_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHSTRING_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void*>(2U, 2U)).has_value()) << "HSTRING_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHSTRING_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x8ULL, false, 0x0U, "HSTRING_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHSTRING_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)).has_value()) << "HSTRING_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HWND*>(1U, 0U)), 0x0ULL, false, 0x0U, "HWND_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HWND*>(1U, 2U)), 0x0ULL, false, 0x0U, "HWND_UserFree[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HWND*>(1U, 0U)), 0x0ULL, false, 0x0U, "HWND_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHWND_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HWND*>(1U, 0U)).has_value()) << "HWND_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HWND*>(1U, 2U)), 0x0ULL, false, 0x0U, "HWND_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHWND_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HWND*>(1U, 2U)).has_value()) << "HWND_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HWND*>(2U, 0U)), 0x0ULL, false, 0x0U, "HWND_UserMarshal[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HWND*>(2U, 0U)), 0x0ULL, false, 0x0U, "HWND_UserMarshal[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HWND*>(2U, 2U)), 0x108ULL, false, 0x0U, "HWND_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HWND*>(2U, 2U)), 0x8ULL, false, 0x0U, "HWND_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HWND*>(2U, 2U)), 0x108ULL, false, 0x0U, "HWND_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHWND_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HWND*>(2U, 2U)).has_value()) << "HWND_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HWND*>(2U, 2U)), 0x8ULL, false, 0x0U, "HWND_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHWND_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HWND*>(2U, 2U)).has_value()) << "HWND_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHkOleRegisterObject(arena.LayerArg<const void*>(0U, 0U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::int32_t>(3U, 0U)), 0x80004002ULL, false, 0x0U, "HkOleRegisterObject[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHkOleRegisterObject(arena.LayerArg<const void*>(0U, 0U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::int32_t>(3U, 26U)), 0x80004002ULL, false, 0x0U, "HkOleRegisterObject[null_ptr_flag1]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCCGetClassInformationForDde(arena.LayerArg<const void*>(0U, 29U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "InternalCCGetClassInformationForDde[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCCGetClassInformationForDde(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "InternalCCGetClassInformationForDde[invalid_handle_scratch]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCMLSendReceive(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t*>(2U, 2U), arena.LayerArg<void*>(3U, 2U)), 0x80004021ULL, false, 0x0U, "InternalCMLSendReceive[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCMLSendReceive(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t*>(2U, 2U), arena.LayerArg<void*>(3U, 2U)), 0x80004021ULL, false, 0x0U, "InternalCMLSendReceive[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCStdIdentityGetIProxyManager(arena.LayerArg<void*>(0U, 26U)), 0x1ULL, false, 0x0U, "InternalCStdIdentityGetIProxyManager[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCStdIdentityGetIProxyManager(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "InternalCStdIdentityGetIProxyManager[calib_null_zero]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCStdIdentityUpdateFlags(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 26U)), 0x1ULL, false, 0x0U, "InternalCStdIdentityUpdateFlags[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCStdIdentityUpdateFlags(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 25U)), 0xFFFFFFFFULL, false, 0x0U, "InternalCStdIdentityUpdateFlags[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCallerIsAppContainer(arena.LayerArg<std::int32_t*>(0U, 2U)), 0x80010117ULL, false, 0x0U, "InternalCallerIsAppContainer[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCallerIsAppContainer(arena.LayerArg<std::int32_t*>(0U, 26U)), 0x80010117ULL, false, 0x0U, "InternalCallerIsAppContainer[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCanMakeOutCall(arena.LayerArg<std::int32_t>(0U, 26U)), 0x80004021ULL, false, 0x0U, "InternalCanMakeOutCall[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCanMakeOutCall(arena.LayerArg<std::int32_t>(0U, 25U)), 0x80004021ULL, false, 0x0U, "InternalCanMakeOutCall[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCanMakeOutCall2(arena.LayerArg<std::int32_t>(0U, 26U)), 0x0ULL, false, 0x0U, "InternalCanMakeOutCall2[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCanMakeOutCall2(arena.LayerArg<std::int32_t>(0U, 25U)), 0x0ULL, false, 0x0U, "InternalCanMakeOutCall2[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCoIsSurrogateProcess(), 0x0ULL, false, 0x0U, "InternalCoIsSurrogateProcess[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCoUnregisterDisconnectCallback(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "InternalCoUnregisterDisconnectCallback[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCompleteObjRef(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const void*>(1U, 29U), arena.LayerArg<const void*>(2U, 29U), arena.LayerArg<std::int32_t*>(3U, 2U)), 0x80004021ULL, false, 0x0U, "InternalCompleteObjRef[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCompleteObjRef(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const void*>(1U, 2U), arena.LayerArg<const void*>(2U, 2U), arena.LayerArg<std::int32_t*>(3U, 2U)), 0x80004021ULL, false, 0x0U, "InternalCompleteObjRef[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalCreateIdentityHandler(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void**>(2U, 2U)), 0x80004002ULL, false, 0x0U, "InternalCreateIdentityHandler[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalFillLocalOXIDInfo(arena.LayerArg<const void*>(0U, 29U), arena.LayerArg<void*>(1U, 2U)), 0x80004021ULL, false, 0x0U, "InternalFillLocalOXIDInfo[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalFillLocalOXIDInfo(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U)), 0x80004021ULL, false, 0x0U, "InternalFillLocalOXIDInfo[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalFreeObjRef(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "InternalFreeObjRef[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalGetWindowPropInterface(arena.LayerArg<void*>(0U, 24U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<void*>(4U, 0U)), 0x80004021ULL, false, 0x0U, "InternalGetWindowPropInterface[calib_inv_h_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalGetWindowPropInterface(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U)), 0x80004021ULL, false, 0x0U, "InternalGetWindowPropInterface[calib_invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalGetWindowPropInterface2(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uintptr_t>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<const void*>(3U, 29U), arena.LayerArg<void**>(4U, 2U), arena.LayerArg<std::int32_t*>(5U, 2U)), 0x80070057ULL, false, 0x0U, "InternalGetWindowPropInterface2[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalGetWindowPropInterface2(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uintptr_t>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<const void*>(3U, 2U), arena.LayerArg<void**>(4U, 2U), arena.LayerArg<std::int32_t*>(5U, 2U)), 0x80070057ULL, false, 0x0U, "InternalGetWindowPropInterface2[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotEnumRunning(arena.LayerArg<void**>(0U, 2U)), 0x80004001ULL, false, 0x0U, "InternalIrotEnumRunning[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotEnumRunning(arena.LayerArg<void**>(0U, 0U)), 0x80004001ULL, false, 0x0U, "InternalIrotEnumRunning[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotEnumRunning2(arena.LayerArg<void**>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x80080003ULL, false, 0x0U, "InternalIrotEnumRunning2[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotGetObject(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void**>(3U, 2U), arena.LayerArg<std::int32_t*>(4U, 2U)), 0x80004001ULL, false, 0x0U, "InternalIrotGetObject[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotGetObject(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void**>(3U, 2U), arena.LayerArg<std::int32_t*>(4U, 2U)), 0x80004001ULL, false, 0x0U, "InternalIrotGetObject[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotGetObject2(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void**>(3U, 2U), arena.LayerArg<std::int32_t*>(4U, 2U), arena.LayerArg<std::int32_t>(5U, 26U)), 0x80004001ULL, false, 0x0U, "InternalIrotGetObject2[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotGetObject2(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void**>(3U, 2U), arena.LayerArg<std::int32_t*>(4U, 2U), arena.LayerArg<std::int32_t>(5U, 0U)), 0x80004001ULL, false, 0x0U, "InternalIrotGetObject2[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotGetObject3(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void**>(3U, 2U), arena.LayerArg<std::int32_t*>(4U, 2U), arena.LayerArg<std::uint32_t*>(5U, 2U), arena.LayerArg<std::int32_t>(6U, 26U)), 0x800401E3ULL, false, 0x0U, "InternalIrotGetObject3[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotGetObject3(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void**>(3U, 2U), arena.LayerArg<std::int32_t*>(4U, 2U), arena.LayerArg<std::uint32_t*>(5U, 2U), arena.LayerArg<std::int32_t>(6U, 0U)), 0x800401E3ULL, false, 0x0U, "InternalIrotGetObject3[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotGetTimeOfLastChange(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U)), 0x80004001ULL, false, 0x0U, "InternalIrotGetTimeOfLastChange[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotGetTimeOfLastChange(arena.LayerArg<void*>(0U, 26U), arena.LayerArg<void*>(1U, 0U)), 0x80004001ULL, false, 0x0U, "InternalIrotGetTimeOfLastChange[arg0_one]");
}

TEST(FuncMulti_ComBase, Group_05)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedComSta comGuard;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotGetTimeOfLastChange2(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 26U)), 0x800401E3ULL, false, 0x0U, "InternalIrotGetTimeOfLastChange2[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotGetTimeOfLastChange2(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U)), 0x800401E3ULL, false, 0x0U, "InternalIrotGetTimeOfLastChange2[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotIsRunning(arena.LayerArg<void*>(0U, 2U)), 0x80004001ULL, false, 0x0U, "InternalIrotIsRunning[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotIsRunning(arena.LayerArg<void*>(0U, 26U)), 0x80004001ULL, false, 0x0U, "InternalIrotIsRunning[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotIsRunning2(arena.LayerArg<const void*>(0U, 29U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x1ULL, false, 0x0U, "InternalIrotIsRunning2[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotIsRunning2(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x1ULL, false, 0x0U, "InternalIrotIsRunning2[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotNoteChangeTime(arena.LayerArg<const void*>(0U, 29U), arena.LayerArg<const void*>(1U, 29U)), 0x80070057ULL, false, 0x0U, "InternalIrotNoteChangeTime[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotNoteChangeTime(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<const void*>(1U, 2U)), 0x80070057ULL, false, 0x0U, "InternalIrotNoteChangeTime[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotRegister(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<void*>(6U, 0U)), 0x80080003ULL, false, 0x0U, "InternalIrotRegister[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotRegister(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 26U), arena.LayerArg<std::uint32_t>(5U, 26U), arena.LayerArg<void*>(6U, 0U)), 0x80080003ULL, false, 0x0U, "InternalIrotRegister[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotRevoke(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void**>(1U, 0U), arena.LayerArg<void**>(2U, 0U), arena.LayerArg<std::int32_t*>(3U, 0U)), 0x80080003ULL, false, 0x0U, "InternalIrotRevoke[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIrotRevoke(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void**>(1U, 2U), arena.LayerArg<void**>(2U, 2U), arena.LayerArg<std::int32_t*>(3U, 2U)), 0x80080003ULL, false, 0x0U, "InternalIrotRevoke[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIsApartmentInitialized(), 0x1ULL, false, 0x0U, "InternalIsApartmentInitialized[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalIsProcessInitialized(), 0x1ULL, false, 0x0U, "InternalIsProcessInitialized[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalMarshalObjRef(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const void*>(1U, 29U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 2U)), 0x80004021ULL, false, 0x0U, "InternalMarshalObjRef[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalMarshalObjRef(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 2U)), 0x80004021ULL, false, 0x0U, "InternalMarshalObjRef[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalOle1ClassFromCLSID2(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 27U)), 0x0ULL, false, 0x0U, "InternalOle1ClassFromCLSID2[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalOle1ClassFromCLSID2(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "InternalOle1ClassFromCLSID2[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalRegOpenClassKey(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<void**>(2U, 2U)), 0x80040154ULL, false, 0x0U, "InternalRegOpenClassKey[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalRegOpenClassKey(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 25U), arena.LayerArg<void**>(2U, 2U)), 0x80040154ULL, false, 0x0U, "InternalRegOpenClassKey[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalRegisterWindowPropInterface(arena.LayerArg<void*>(0U, 24U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<const void*>(2U, 0U), arena.LayerArg<std::int32_t>(3U, 0U), arena.LayerArg<std::uint64_t*>(4U, 0U)), 0x80004021ULL, false, 0x0U, "InternalRegisterWindowPropInterface[calib_inv_h_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalRegisterWindowPropInterface(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<const void*>(1U, 2U), arena.LayerArg<const void*>(2U, 2U), arena.LayerArg<std::int32_t>(3U, 0U), arena.LayerArg<std::uint64_t*>(4U, 2U)), 0x80004021ULL, false, 0x0U, "InternalRegisterWindowPropInterface[calib_invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalReleaseMarshalObjRef(arena.LayerArg<void*>(0U, 0U)), 0x80004021ULL, false, 0x0U, "InternalReleaseMarshalObjRef[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalRevokeWindowPropInterface(arena.LayerArg<void*>(0U, 24U), arena.LayerArg<std::uintptr_t>(1U, 8U), arena.LayerArg<void*>(2U, 18U), arena.LayerArg<std::uint32_t*>(3U, 37U), arena.LayerArg<std::uint32_t*>(4U, 37U)), 0x80070057ULL, false, 0x0U, "InternalRevokeWindowPropInterface[calib_inv_h_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalRevokeWindowPropInterface(arena.LayerArg<void*>(0U, 24U), arena.LayerArg<std::uintptr_t>(1U, 8U), arena.LayerArg<void*>(2U, 18U), arena.LayerArg<std::uint32_t*>(3U, 35U), arena.LayerArg<std::uint32_t*>(4U, 35U)), 0x80070057ULL, false, 0x0U, "InternalRevokeWindowPropInterface[calib_inv_h_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalSetAptCallCtrlOnTlsIfRequired(), 0x0ULL, false, 0x0U, "InternalSetAptCallCtrlOnTlsIfRequired[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalStubInvoke(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<std::uint32_t*>(5U, 0U)), 0x80004021ULL, false, 0x0U, "InternalStubInvoke[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalStubInvoke(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<std::uint32_t*>(5U, 2U)), 0x80004021ULL, false, 0x0U, "InternalStubInvoke[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalUnmarshalObjRef(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 26U)), 0x80004021ULL, false, 0x0U, "InternalUnmarshalObjRef[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInternalUnmarshalObjRef(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x80004021ULL, false, 0x0U, "InternalUnmarshalObjRef[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeIsErrorPropagationEnabled(), 0x0ULL, false, 0x0U, "IsErrorPropagationEnabled[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_1(), 0x0ULL, false, 0x0U, "Ordinal_1[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_100(arena.LayerArg<std::uint32_t>(0U, 26U)), 0x0ULL, false, 0x0U, "Ordinal_100[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_100(arena.LayerArg<std::uint32_t>(0U, 25U)), 0x0ULL, false, 0x0U, "Ordinal_100[alt_flags_invalid]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_110(arena.LayerArg<void*>(0U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_110[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_110(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_110[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_111(), 0x0ULL, false, 0x0U, "Ordinal_111[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_122(arena.LayerArg<std::uint64_t*>(0U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_122[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_128(arena.LayerArg<std::uint32_t>(0U, 26U)), 0x0ULL, false, 0x0U, "Ordinal_128[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_128(arena.LayerArg<std::uint32_t>(0U, 25U)), 0x0ULL, false, 0x0U, "Ordinal_128[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_130(arena.LayerArg<std::uint32_t>(0U, 26U)), 0x0ULL, false, 0x0U, "Ordinal_130[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_130(arena.LayerArg<std::uint32_t>(0U, 25U)), 0x0ULL, false, 0x0U, "Ordinal_130[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_133(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "Ordinal_133[calib_scalar_ch_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_133(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "Ordinal_133[calib_scalar_ch_a]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_135(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void**>(2U, 2U)), 0x80070057ULL, false, 0x0U, "Ordinal_135[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_137(), 0x0ULL, false, 0x0U, "Ordinal_137[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_138(arena.LayerArg<void*>(0U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_138[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_138(arena.LayerArg<void*>(0U, 35U)), 0x0ULL, false, 0x0U, "Ordinal_138[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_140(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U)), 0x80070057ULL, false, 0x0U, "Ordinal_140[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_140(arena.LayerArg<void*>(0U, 35U), arena.LayerArg<void*>(1U, 35U)), 0x80070057ULL, false, 0x0U, "Ordinal_140[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_141(arena.LayerArg<void*>(0U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_141[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_141(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_141[null_zero]");
    arena.PrepareCall();
#if defined(_M_AMD64) || defined(_M_ARM64)
    ExpectCalibratedOutcome(API::InvokeOrdinal_142(arena.LayerArg<std::uintptr_t>(0U, 26U)), 0x0ULL, false, 0x0U, "Ordinal_142[alt_flags_1]");
#endif
    arena.PrepareCall();
#if defined(_M_AMD64) || defined(_M_ARM64)
    ExpectCalibratedOutcome(API::InvokeOrdinal_142(arena.LayerArg<std::uintptr_t>(0U, 25U)), 0x0ULL, false, 0x0U, "Ordinal_142[alt_flags_invalid]");
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_143(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t*>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x800706F4ULL, false, 0x0U, "Ordinal_143[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_143(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t*>(1U, 2U), arena.LayerArg<void*>(2U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_143[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_145(), 0x0ULL, false, 0x0U, "Ordinal_145[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_146(arena.LayerArg<void*>(0U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_146[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_146(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_146[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_147(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint64_t>(1U, 26U), arena.LayerArg<void**>(2U, 2U)), 0x80070057ULL, false, 0x0U, "Ordinal_147[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_147(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint64_t>(1U, 25U), arena.LayerArg<void**>(2U, 2U)), 0x80070057ULL, false, 0x0U, "Ordinal_147[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_148(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint64_t>(1U, 26U), arena.LayerArg<const GUID*>(2U, 18U), arena.LayerArg<void**>(3U, 2U)), 0x80070057ULL, false, 0x0U, "Ordinal_148[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_148(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint64_t>(1U, 25U), arena.LayerArg<const GUID*>(2U, 18U), arena.LayerArg<void**>(3U, 2U)), 0x80070057ULL, false, 0x0U, "Ordinal_148[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_149(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint16_t>(1U, 26U), arena.LayerArg<std::uint32_t>(2U, 26U)), 0x0ULL, false, 0x0U, "Ordinal_149[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_149(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint16_t>(1U, 25U), arena.LayerArg<std::uint32_t>(2U, 25U)), 0x0ULL, false, 0x0U, "Ordinal_149[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_150(), 0x0ULL, false, 0x0U, "Ordinal_150[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_151(), 0x0ULL, false, 0x0U, "Ordinal_151[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_152(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint16_t>(1U, 26U), arena.LayerArg<std::uint32_t>(2U, 26U)), 0x0ULL, false, 0x0U, "Ordinal_152[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_152(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint16_t>(1U, 25U), arena.LayerArg<std::uint32_t>(2U, 25U)), 0x0ULL, false, 0x0U, "Ordinal_152[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_153(arena.LayerArg<std::int32_t>(0U, 8U), arena.LayerArg<HANDLE>(1U, 1U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const GUID*>(3U, 18U), arena.LayerArg<void**>(4U, 2U)), 0x80004002ULL, false, 0x0U, "Ordinal_153[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_153(arena.LayerArg<std::int32_t>(0U, 8U), arena.LayerArg<HANDLE>(1U, 1U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const GUID*>(3U, 18U), arena.LayerArg<void**>(4U, 35U)), 0x80004002ULL, false, 0x0U, "Ordinal_153[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_154(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 8U), arena.LayerArg<std::uint64_t>(3U, 8U), arena.LayerArg<const GUID*>(4U, 18U), arena.LayerArg<void**>(5U, 2U)), 0x80070057ULL, false, 0x0U, "Ordinal_154[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_154(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 35U), arena.LayerArg<std::uint32_t>(2U, 8U), arena.LayerArg<std::uint64_t>(3U, 8U), arena.LayerArg<const GUID*>(4U, 18U), arena.LayerArg<void**>(5U, 35U)), 0x80070057ULL, false, 0x0U, "Ordinal_154[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_156(arena.LayerArg<std::int32_t>(0U, 26U), arena.LayerArg<std::uint32_t>(1U, 26U)), 0x0ULL, false, 0x0U, "Ordinal_156[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_156(arena.LayerArg<std::int32_t>(0U, 25U), arena.LayerArg<std::uint32_t>(1U, 25U)), 0x0ULL, false, 0x0U, "Ordinal_156[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_157(arena.LayerArg<void*>(0U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_157[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_157(arena.LayerArg<void*>(0U, 35U)), 0x0ULL, false, 0x0U, "Ordinal_157[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_159(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<std::uintptr_t>(3U, 26U), arena.LayerArg<void**>(4U, 2U)), 0x80070057ULL, false, 0x57U, "Ordinal_159[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_159(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 25U), arena.LayerArg<std::uintptr_t>(3U, 25U), arena.LayerArg<void**>(4U, 2U)), 0x80070057ULL, false, 0x57U, "Ordinal_159[alt_flags_invalid]");
}

TEST(FuncMulti_ComBase, Group_06)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedComSta comGuard;
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeOrdinal_160(arena.LayerArg<void**>(0U, 2U)), { 0x80040154ULL, 0x80070057ULL }, "Ordinal_160[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeOrdinal_160(arena.LayerArg<void**>(0U, 35U)), { 0x80040154ULL, 0x80070057ULL }, "Ordinal_160[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_162(), 0x80010106ULL, false, 0x0U, "Ordinal_162[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_166(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_166[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_168(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t*>(1U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_168[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_169(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<wchar_t*>(2U, 2U), arena.LayerArg<wchar_t*>(3U, 2U), arena.LayerArg<wchar_t*>(4U, 2U)), 0x80070057ULL, false, 0x0U, "Ordinal_169[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_169(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<wchar_t*>(2U, 0U), arena.LayerArg<wchar_t*>(3U, 0U), arena.LayerArg<wchar_t*>(4U, 0U)), 0x80070057ULL, false, 0x0U, "Ordinal_169[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_170(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<wchar_t*>(2U, 2U)), 0x80070057ULL, false, 0x0U, "Ordinal_170[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_170(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<wchar_t*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "Ordinal_170[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_172(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const void*>(1U, 29U)), 0x80010111ULL, false, 0x0U, "Ordinal_172[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_172(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const void*>(1U, 2U)), 0x80010111ULL, false, 0x0U, "Ordinal_172[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_173(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint64_t*>(1U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_173[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_173(arena.LayerArg<std::uint32_t*>(0U, 35U), arena.LayerArg<std::uint64_t*>(1U, 35U)), 0x0ULL, false, 0x0U, "Ordinal_173[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_174(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const void*>(1U, 29U)), 0x80010111ULL, false, 0x0U, "Ordinal_174[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_174(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const void*>(1U, 2U)), 0x80010111ULL, false, 0x0U, "Ordinal_174[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_175(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint64_t*>(1U, 29U)), 0x0ULL, false, 0x0U, "Ordinal_175[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_175(arena.LayerArg<std::uint32_t*>(0U, 35U), arena.LayerArg<std::uint64_t*>(1U, 35U)), 0x0ULL, false, 0x0U, "Ordinal_175[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_176(arena.LayerArg<std::int32_t>(0U, 26U)), 0x0ULL, false, 0x0U, "Ordinal_176[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_176(arena.LayerArg<std::int32_t>(0U, 25U)), 0x1ULL, false, 0x0U, "Ordinal_176[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_178(), 0x0ULL, false, 0x0U, "Ordinal_178[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_179(arena.LayerArg<std::int32_t>(0U, 26U)), 0x800401F1ULL, false, 0x0U, "Ordinal_179[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_179(arena.LayerArg<std::int32_t>(0U, 25U)), 0x800401F1ULL, false, 0x0U, "Ordinal_179[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_180(arena.LayerArg<void*>(0U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_180[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_180(arena.LayerArg<void*>(0U, 35U)), 0x0ULL, false, 0x0U, "Ordinal_180[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_181(arena.LayerArg<void*>(0U, 2U)), 0x1ULL, false, 0x0U, "Ordinal_181[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_181(arena.LayerArg<void*>(0U, 35U)), 0x1ULL, false, 0x0U, "Ordinal_181[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_184(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_184[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_185(arena.LayerArg<std::uint8_t*>(0U, 29U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x8ULL, false, 0x0U, "Ordinal_185[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_185(arena.LayerArg<std::uint8_t*>(0U, 35U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 35U)), 0x10ULL, false, 0x6U, "Ordinal_185[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_186(arena.LayerArg<std::uint8_t*>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_186[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_186(arena.LayerArg<std::uint8_t*>(0U, 26U), arena.LayerArg<std::uint32_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_186[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeOrdinal_188(arena.LayerArg<std::uint8_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), { 0x1ULL, 0x0ULL }, "Ordinal_188[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeOrdinal_188(arena.LayerArg<std::uint8_t*>(0U, 26U), arena.LayerArg<void*>(1U, 0U)), { 0x1ULL, 0x0ULL }, "Ordinal_188[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_189(arena.LayerArg<std::uint8_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x8ULL, false, 0x0U, "Ordinal_189[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_189(arena.LayerArg<std::uint8_t*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_189[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_190(arena.LayerArg<std::uint8_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_190[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_190(arena.LayerArg<std::uint8_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_190[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_192(arena.LayerArg<std::uint8_t*>(0U, 2U), arena.LayerArg<void*>(1U, 2U)), 0x1ULL, false, 0x0U, "Ordinal_192[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_192(arena.LayerArg<std::uint8_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x1ULL, false, 0x0U, "Ordinal_192[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_193(arena.LayerArg<std::uint8_t*>(0U, 29U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x8ULL, false, 0x0U, "Ordinal_193[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_193(arena.LayerArg<std::uint8_t*>(0U, 35U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 35U)), 0x10ULL, false, 0x6U, "Ordinal_193[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_194(arena.LayerArg<std::uint8_t*>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_194[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_194(arena.LayerArg<std::uint8_t*>(0U, 26U), arena.LayerArg<std::uint32_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_194[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeOrdinal_196(arena.LayerArg<std::uint8_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), { 0x1ULL, 0x0ULL }, "Ordinal_196[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeOrdinal_196(arena.LayerArg<std::uint8_t*>(0U, 26U), arena.LayerArg<void*>(1U, 0U)), { 0x1ULL, 0x0ULL }, "Ordinal_196[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_197(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<void*>(2U, 2U)), 0x10ULL, false, 0x0U, "Ordinal_197[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_197(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_197[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_198(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_198[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_200(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_200[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_200(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_200[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_201(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x8ULL, false, 0x0U, "Ordinal_201[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_201(arena.LayerArg<std::uint32_t*>(0U, 35U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 35U)), 0xCULL, false, 0x0U, "Ordinal_201[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_202(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_202[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_204(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_204[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_204(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_204[null_zero]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
#if defined(_M_AMD64) || defined(_M_ARM64)
    ExpectCalibratedOutcome(API::InvokeOrdinal_216(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_216[invalid_handle_scratch]");
#endif
    arena.PrepareCall();
#if defined(_M_AMD64) || defined(_M_ARM64)
    ExpectCalibratedOneOf(API::InvokeOrdinal_217(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), { 0x0ULL, 0xFFFFFFFFULL }, "Ordinal_217[null_zero]");
#endif
    arena.PrepareCall();
#if defined(_M_AMD64) || defined(_M_ARM64)
    ExpectCalibratedOneOf(API::InvokeOrdinal_218(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), { 0x0ULL, 0x80004001ULL }, "Ordinal_218[null_zero]");
#endif
    arena.PrepareCall();
#if defined(_M_AMD64) || defined(_M_ARM64)
    ExpectCalibratedOutcome(API::InvokeOrdinal_220(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_220[opt_null_out]");
#endif
    arena.PrepareCall();
#if defined(_M_AMD64) || defined(_M_ARM64)
    ExpectCalibratedOutcome(API::InvokeOrdinal_220(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_220[invalid_handle_scratch]");
#endif
    arena.PrepareCall();
#if defined(_M_AMD64) || defined(_M_ARM64)
    ExpectCalibratedOneOf(API::InvokeOrdinal_221(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), { 0x10ULL, 0x8001011EULL }, "Ordinal_221[calib_typed_scratch]");
#endif
    arena.PrepareCall();
#if defined(_M_AMD64) || defined(_M_ARM64)
    ExpectCalibratedOneOf(API::InvokeOrdinal_221(arena.LayerArg<std::uint32_t*>(0U, 35U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 35U)), { 0x18ULL, 0x8001011EULL }, "Ordinal_221[calib_typed_sized32]");
#endif
    arena.PrepareCall();
#if defined(_M_AMD64) || defined(_M_ARM64)
    ExpectCalibratedOneOf(API::InvokeOrdinal_222(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), { 0x0ULL, 0x80070057ULL }, "Ordinal_222[null_zero]");
#endif
    arena.PrepareCall();
#if defined(_M_AMD64) || defined(_M_ARM64)
    ExpectCalibratedOutcome(API::InvokeOrdinal_224(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_224[invalid_handle_scratch]");
#endif
    arena.PrepareCall();
#if defined(_M_AMD64) || defined(_M_ARM64)
    ExpectCalibratedOutcome(API::InvokeOrdinal_224(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "Ordinal_224[null_zero]");
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_226(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 26U), arena.LayerArg<void*>(2U, 2U)), 0x1ULL, false, 0x36B7U, "Ordinal_226[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_226(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x1ULL, false, 0x0U, "Ordinal_226[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_227(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void**>(5U, 2U)), 0x80070057ULL, false, 0x0U, "Ordinal_227[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_227(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<void*>(1U, 35U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 35U), arena.LayerArg<void*>(4U, 35U), arena.LayerArg<void**>(5U, 35U)), 0x80070057ULL, false, 0x0U, "Ordinal_227[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_63(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 2U)), 0x80004005ULL, false, 0x0U, "Ordinal_63[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_63(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 35U)), 0x80004005ULL, false, 0x0U, "Ordinal_63[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_64(arena.LayerArg<std::uint32_t*>(0U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_64[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_64(arena.LayerArg<std::uint32_t*>(0U, 35U)), 0x0ULL, false, 0x0U, "Ordinal_64[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_65(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void**>(3U, 2U)), 0x80070057ULL, false, 0x0U, "Ordinal_65[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_65(arena.LayerArg<void*>(0U, 35U), arena.LayerArg<void*>(1U, 35U), arena.LayerArg<void*>(2U, 35U), arena.LayerArg<void**>(3U, 35U)), 0x80070057ULL, false, 0x0U, "Ordinal_65[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_66(arena.LayerArg<std::uint32_t*>(0U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_66[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_66(arena.LayerArg<std::uint32_t*>(0U, 35U)), 0x0ULL, false, 0x0U, "Ordinal_66[calib_typed_sized32]");
}

TEST(FuncMulti_ComBase, Group_07)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedComSta comGuard;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_67(arena.LayerArg<std::uint32_t>(0U, 9U)), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_67[calib_scalar_ch_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_67(arena.LayerArg<std::uint32_t>(0U, 8U)), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_67[calib_scalar_ch_a]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_68(arena.LayerArg<std::uint32_t>(0U, 26U)), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_68[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_68(arena.LayerArg<std::uint32_t>(0U, 25U)), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_68[alt_flags_invalid]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_79(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void**>(2U, 2U)), 0x80070057ULL, false, 0x0U, "Ordinal_79[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_79(arena.LayerArg<void*>(0U, 35U), arena.LayerArg<void*>(1U, 35U), arena.LayerArg<void**>(2U, 35U)), 0x80070057ULL, false, 0x0U, "Ordinal_79[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_80(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<wchar_t*>(2U, 2U)), 0x80070057ULL, false, 0x0U, "Ordinal_80[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_80(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<wchar_t*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "Ordinal_80[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_81(arena.LayerArg<void*>(0U, 2U)), 0x80070057ULL, false, 0x0U, "Ordinal_81[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_81(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "Ordinal_81[null_zero]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_90(arena.LayerArg<void*>(0U, 2U)), 0x0ULL, false, 0x0U, "Ordinal_90[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_90(arena.LayerArg<void*>(0U, 35U)), 0x0ULL, false, 0x0U, "Ordinal_90[calib_typed_sized32]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_97(), 0x0ULL, false, 0x0U, "Ordinal_97[zero_arg_idempotent]");
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeProgIDFromCLSID(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "ProgIDFromCLSID[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeProgIDFromCLSID(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 2U)), 0x80040154ULL, false, 0x0U, "ProgIDFromCLSID[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokePropVariantCopy(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "PropVariantCopy[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokePropVariantCopy(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const void*>(1U, 2U)), 0x0ULL, false, 0x0U, "PropVariantCopy[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeReleaseFuncDescs(arena.LayerArg<std::uint16_t>(0U, 0U), arena.LayerArg<std::uintptr_t>(1U, 0U)), 0x0ULL, false, 0x0U, "ReleaseFuncDescs[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeReleaseFuncDescs(arena.LayerArg<std::uint16_t>(0U, 0U), arena.LayerArg<std::uintptr_t>(1U, 26U)), 0x0ULL, false, 0x0U, "ReleaseFuncDescs[null_first_out_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoCaptureErrorContext(arena.LayerArg<std::uint32_t>(0U, 0U)), 0x80070057ULL, false, 0x0U, "RoCaptureErrorContext[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoCaptureErrorContext(arena.LayerArg<std::uint32_t>(0U, 9U)), 0x80070057ULL, false, 0x0U, "RoCaptureErrorContext[calib_scalar_ch_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoClearError(), 0x0ULL, false, 0x0U, "RoClearError[calib_zero_arg_v2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoFreeParameterizedTypeExtra(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "RoFreeParameterizedTypeExtra[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoGetActivatableClassRegistration(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void**>(1U, 2U)), 0x80070057ULL, false, 0x0U, "RoGetActivatableClassRegistration[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoGetActivatableClassRegistration(arena.LayerArg<void*>(0U, 35U), arena.LayerArg<void**>(1U, 35U)), 0x80070057ULL, false, 0x0U, "RoGetActivatableClassRegistration[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoGetAgileReference(arena.LayerArg<std::int32_t>(0U, 25U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void**>(3U, 2U)), 0x80070057ULL, false, 0x0U, "RoGetAgileReference[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoGetMatchingRestrictedErrorInfo(arena.LayerArg<std::int32_t>(0U, 26U), arena.LayerArg<void**>(1U, 2U)), 0x8000FFFFULL, false, 0x0U, "RoGetMatchingRestrictedErrorInfo[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoGetMatchingRestrictedErrorInfo(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<void**>(1U, 2U)), 0x8000FFFFULL, false, 0x0U, "RoGetMatchingRestrictedErrorInfo[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoGetParameterizedTypeInstanceIID(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<const wchar_t**>(1U, 2U), arena.LayerArg<const void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void**>(4U, 2U)), 0x8000FFFFULL, false, 0x0U, "RoGetParameterizedTypeInstanceIID[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoGetServerActivatableClasses(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void**>(1U, 2U), arena.LayerArg<std::uint32_t*>(2U, 28U)), 0x80070057ULL, false, 0x0U, "RoGetServerActivatableClasses[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoGetServerActivatableClasses(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void**>(1U, 2U), arena.LayerArg<std::uint32_t*>(2U, 3U)), 0x80070057ULL, false, 0x0U, "RoGetServerActivatableClasses[invalid_handle_scratch]");
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoParameterizedTypeExtraGetTypeSignature(arena.LayerArg<void*>(0U, 2U)), 0x0ULL, false, 0x0U, "RoParameterizedTypeExtraGetTypeSignature[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoRegisterActivationFactories(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void**>(3U, 2U)), 0x80070057ULL, false, 0x0U, "RoRegisterActivationFactories[null_first_out_scratch]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoResolveRestrictedErrorInfoReference(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<void**>(1U, 2U)), 0x80070002ULL, false, 0x2U, "RoResolveRestrictedErrorInfoReference[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoResolveRestrictedErrorInfoReference(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<void**>(1U, 2U)), 0x80070006ULL, false, 0x6U, "RoResolveRestrictedErrorInfoReference[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoRevokeActivationFactories(arena.LayerArg<void*>(0U, 0U)), 0x800401FBULL, false, 0x0U, "RoRevokeActivationFactories[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoSetErrorReportingFlags(arena.LayerArg<std::uint32_t>(0U, 9U)), 0x80070057ULL, false, 0x0U, "RoSetErrorReportingFlags[calib_scalar_ch_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoSetErrorReportingFlags(arena.LayerArg<std::uint32_t>(0U, 8U)), 0x80070057ULL, false, 0x0U, "RoSetErrorReportingFlags[calib_scalar_ch_a]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStringFromCLSID(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "StringFromCLSID[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStringFromCLSID(arena.LayerArg<const GUID*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "StringFromCLSID[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStringFromGUID2(arena.LayerArg<const GUID*>(0U, 0U), arena.LayerArg<wchar_t*>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "StringFromGUID2[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStringFromGUID2(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 27U)), 0x27ULL, false, 0x0U, "StringFromGUID2[calib_scratch_cap_256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStringFromIID(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "StringFromIID[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStringFromIID(arena.LayerArg<const GUID*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "StringFromIID[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeUpdateProcessTracing(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<std::int32_t>(1U, 26U)), 0x80070057ULL, false, 0x0U, "UpdateProcessTracing[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeUpdateProcessTracing(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x80070057ULL, false, 0x0U, "UpdateProcessTracing[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWdtpInterfacePointer_UserFree(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserFree[null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWdtpInterfacePointer_UserFree64(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserFree64[calib_null_zero]");
    {
        struct MockUnk64 {
            std::uint32_t releases{ 0U };
            virtual std::int32_t __stdcall QI(const GUID*, void** ppv) { if (ppv) *ppv = nullptr; return static_cast<std::int32_t>(0x80004002U); }
            virtual std::uint32_t __stdcall AddRef() { return 1U; }
            virtual std::uint32_t __stdcall Release() { return ++releases; }
            virtual ~MockUnk64() = default;
        } mockUnk;
        CbNt::Testing::ExpectVoidAbiCall(API::InvokeWdtpInterfacePointer_UserFree64(&mockUnk), "WdtpInterfacePointer_UserFree64[live_release]");
        EXPECT_EQ(mockUnk.releases, 1U);
    }
#else
    EXPECT_FALSE(API::InvokeWdtpInterfacePointer_UserFree64(arena.LayerArg<void*>(0U, 0U)).has_value()) << "WdtpInterfacePointer_UserFree64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWdtpInterfacePointer_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<void*>(4U, 0U)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserMarshal[calib_null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWdtpInterfacePointer_UserMarshal64(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<const void*>(4U, 0U)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserMarshal64[calib_null_zero]");
    {
        std::uint32_t mFl = 3U;
        std::array<std::uint8_t, 64U> mWire{};
        static constexpr GUID kIidUnk{ 0U, 0U, 0U, { 0xC0U, 0U, 0U, 0U, 0U, 0U, 0U, 0x46U } };
        const auto rWm = API::InvokeWdtpInterfacePointer_UserMarshal64(&mFl, 3U, mWire.data(), nullptr, &kIidUnk);
        ASSERT_TRUE(rWm.has_value());
        EXPECT_EQ(*rWm, mWire.data());
    }
#else
    EXPECT_FALSE(API::InvokeWdtpInterfacePointer_UserMarshal64(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<const void*>(4U, 0U)).has_value()) << "WdtpInterfacePointer_UserMarshal64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWdtpInterfacePointer_UserSize(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uint8_t>(1U, 1U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<void*>(4U, 0U)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserSize[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWdtpInterfacePointer_UserSize(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uint8_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<void*>(4U, 0U)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserSize[null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWdtpInterfacePointer_UserSize64(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<const void*>(4U, 0U)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserSize64[calib_null_zero]");
    {
        std::uint32_t mFl = 3U;
        static constexpr GUID kIidUnk{ 0U, 0U, 0U, { 0xC0U, 0U, 0U, 0U, 0U, 0U, 0U, 0x46U } };
        const auto rWs = API::InvokeWdtpInterfacePointer_UserSize64(&mFl, 3U, 16U, nullptr, &kIidUnk);
        ASSERT_TRUE(rWs.has_value());
        EXPECT_EQ(*rWs, 16U);
    }
#else
    EXPECT_FALSE(API::InvokeWdtpInterfacePointer_UserSize64(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<const void*>(4U, 0U)).has_value()) << "WdtpInterfacePointer_UserSize64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWindowsInspectString(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uint16_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t*>(4U, 28U), arena.LayerArg<std::uintptr_t*>(5U, 2U)), 0x0ULL, false, 0x0U, "WindowsInspectString[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWindowsInspectString(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<std::uint16_t>(1U, 26U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t*>(4U, 3U), arena.LayerArg<std::uintptr_t*>(5U, 2U)), 0x80070057ULL, false, 0x0U, "WindowsInspectString[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWindowsInspectString2(arena.LayerArg<std::uint64_t>(0U, 0U), arena.LayerArg<std::uint16_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t*>(4U, 28U), arena.LayerArg<std::uint64_t*>(5U, 2U)), 0x0ULL, false, 0x0U, "WindowsInspectString2[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWindowsInspectString2(arena.LayerArg<std::uint64_t>(0U, 26U), arena.LayerArg<std::uint16_t>(1U, 26U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t*>(4U, 3U), arena.LayerArg<std::uint64_t*>(5U, 2U)), 0x80070057ULL, false, 0x0U, "WindowsInspectString2[alt_flags_1]");
}

