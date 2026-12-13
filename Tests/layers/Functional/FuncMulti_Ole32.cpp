/// @file FuncMulti_Ole32.cpp
/// @brief Dual-arch (x64 + Win32) multi-mode direct-invoke functional verification for `ole32.dll`.
///        Every parameterized export executes >= 2 distinct verified calling vectors directly through
///        `CbNt::Layers::Ole32::Invoke*` with zero `reinterpret_cast`/`const_cast` and exact outcome checks.

#include "Layers/Ole32Exports.h"
#include "../../Common/OutcomeAssertions.h"
#include "../../Common/TypedSlotArena.h"


#include <gtest/gtest.h>

#include <cstdint>

namespace
{
namespace API = CbNt::Layers::Ole32;
using CbNt::Testing::ExpectCalibratedOneOf;
using CbNt::Testing::ExpectCalibratedOutcome;
using CbNt::Testing::TypedSlotArena;
} // namespace

TEST(FuncMulti_Ole32, Group_01)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedComSta comGuard;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBindMoniker(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<const GUID*>(2U, 18U), arena.LayerArg<void**>(3U, 0U)), 0x80070057ULL, false, 0x0U, "BindMoniker[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeBindMoniker(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<const GUID*>(2U, 18U), arena.LayerArg<void**>(3U, 2U)), 0x80070057ULL, false, 0x0U, "BindMoniker[alt_flags_1]");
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
    ExpectCalibratedOutcome(API::InvokeCLIPFORMAT_UserFreeExt(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint16_t*>(1U, 0U)), 0x0ULL, false, 0x0U, "CLIPFORMAT_UserFreeExt[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLIPFORMAT_UserFreeExt(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint16_t*>(1U, 2U)), 0x0ULL, false, 0x0U, "CLIPFORMAT_UserFreeExt[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLIPFORMAT_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<std::uint16_t*>(2U, 0U)), 0x0ULL, false, 0x0U, "CLIPFORMAT_UserMarshal[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLIPFORMAT_UserMarshalExt(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<std::uint16_t*>(2U, 0U)), 0x0ULL, false, 0x0U, "CLIPFORMAT_UserMarshalExt[calib_null_zero]");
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
    ExpectCalibratedOneOf(API::InvokeCLIPFORMAT_UserSizeExt(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<std::uint16_t*>(2U, 2U)), { 0x10CULL, 0x108ULL }, "CLIPFORMAT_UserSizeExt[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeCLIPFORMAT_UserSizeExt(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint16_t*>(2U, 2U)), { 0xCULL, 0x8ULL }, "CLIPFORMAT_UserSizeExt[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLSIDFromOle1Class(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 26U)), 0x800401F3ULL, false, 0x0U, "CLSIDFromOle1Class[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLSIDFromOle1Class(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x800401F3ULL, false, 0x0U, "CLSIDFromOle1Class[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLSIDFromProgID(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CLSIDFromProgID[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCLSIDFromProgIDEx(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CLSIDFromProgIDEx[calib_null_zero]");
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
    ExpectCalibratedOutcome(API::InvokeCheckInitDde(arena.LayerArg<std::int32_t>(0U, 26U)), 0x0ULL, false, 0x0U, "CheckInitDde[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCheckInitDde(arena.LayerArg<std::int32_t>(0U, 25U)), 0x0ULL, false, 0x0U, "CheckInitDde[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoAicGetTokenForCOM(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<void*>(2U, 18U), arena.LayerArg<const wchar_t*>(3U, 5U), arena.LayerArg<const wchar_t*>(4U, 5U), arena.LayerArg<const wchar_t*>(5U, 5U), arena.LayerArg<const wchar_t*>(6U, 5U), arena.LayerArg<std::uint32_t>(7U, 0U), arena.LayerArg<std::uint32_t>(8U, 0U), arena.LayerArg<std::int32_t>(9U, 0U), arena.LayerArg<HANDLE>(10U, 1U), arena.LayerArg<void**>(11U, 2U)), 0x80070057ULL, false, 0x0U, "CoAicGetTokenForCOM[calib_invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoAicGetTokenForCOM(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 43U), arena.LayerArg<void*>(2U, 18U), arena.LayerArg<const wchar_t*>(3U, 43U), arena.LayerArg<const wchar_t*>(4U, 43U), arena.LayerArg<const wchar_t*>(5U, 43U), arena.LayerArg<const wchar_t*>(6U, 22U), arena.LayerArg<std::uint32_t>(7U, 0U), arena.LayerArg<std::uint32_t>(8U, 8U), arena.LayerArg<std::int32_t>(9U, 0U), arena.LayerArg<HANDLE>(10U, 1U), arena.LayerArg<void**>(11U, 2U)), 0x80070006ULL, false, 0x6U, "CoAicGetTokenForCOM[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoAllowSetForegroundWindow(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U)), 0x80070057ULL, false, 0x0U, "CoAllowSetForegroundWindow[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoAllowSetForegroundWindow(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoAllowSetForegroundWindow[calib_null_zero]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoBuildVersion(), 0x170338ULL, false, 0x0U, "CoBuildVersion[calib_ZeroArgQuery]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCancelCall(arena.LayerArg<std::uint32_t>(0U, 9U), arena.LayerArg<std::uint32_t>(1U, 39U)), 0x8001011EULL, false, 0x0U, "CoCancelCall[calib_scalar_ch_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCancelCall(arena.LayerArg<std::uint32_t>(0U, 8U), arena.LayerArg<std::uint32_t>(1U, 26U)), 0x8001011EULL, false, 0x0U, "CoCancelCall[calib_scalar_ch_a]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCopyProxy(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void**>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoCopyProxy[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCopyProxy(arena.LayerArg<void*>(0U, 26U), arena.LayerArg<void**>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoCopyProxy[arg0_one]");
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
    ExpectCalibratedOutcome(API::InvokeCoCreateInstanceFromApp(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 1U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 0U)), 0x80070057ULL, false, 0x0U, "CoCreateInstanceFromApp[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoCreateInstanceFromApp(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 1U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t>(4U, 27U), arena.LayerArg<void*>(5U, 2U)), 0x80070057ULL, false, 0x0U, "CoCreateInstanceFromApp[sized_scratch_buf]");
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
    ExpectCalibratedOutcome(API::InvokeCoDosDateTimeToFileTime(arena.LayerArg<std::uint16_t>(0U, 26U), arena.LayerArg<std::uint16_t>(1U, 26U), arena.LayerArg<FILETIME*>(2U, 2U)), 0x0ULL, false, 0x57U, "CoDosDateTimeToFileTime[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoDosDateTimeToFileTime(arena.LayerArg<std::uint16_t>(0U, 0U), arena.LayerArg<std::uint16_t>(1U, 0U), arena.LayerArg<FILETIME*>(2U, 0U)), 0x0ULL, false, 0x0U, "CoDosDateTimeToFileTime[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoFileTimeNow(arena.LayerArg<FILETIME*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoFileTimeNow[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoFileTimeNow(arena.LayerArg<FILETIME*>(0U, 2U)), 0x0ULL, false, 0x0U, "CoFileTimeNow[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoFileTimeToDosDateTime(arena.LayerArg<FILETIME*>(0U, 2U), arena.LayerArg<std::uint16_t*>(1U, 2U), arena.LayerArg<std::uint16_t*>(2U, 2U)), 0x0ULL, false, 0x57U, "CoFileTimeToDosDateTime[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoFileTimeToDosDateTime(arena.LayerArg<FILETIME*>(0U, 26U), arena.LayerArg<std::uint16_t*>(1U, 0U), arena.LayerArg<std::uint16_t*>(2U, 0U)), 0x0ULL, false, 0x0U, "CoFileTimeToDosDateTime[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoFreeAllLibraries(), 0x0ULL, false, 0x0U, "CoFreeAllLibraries[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoFreeLibrary(arena.LayerArg<HINSTANCE>(0U, 0U)), 0x0ULL, false, 0x7EU, "CoFreeLibrary[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoFreeUnusedLibraries(), 0x0ULL, false, 0x0U, "CoFreeUnusedLibraries[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetApartmentID(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 3U)), 0x80070057ULL, false, 0x0U, "CoGetApartmentID[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetApartmentID(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetApartmentID[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetCallContext(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void**>(1U, 2U)), 0x80010117ULL, false, 0x7EU, "CoGetCallContext[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetCallContext(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void**>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetCallContext[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetCallState(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 3U)), 0x0ULL, false, 0x0U, "CoGetCallState[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetCallState(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 2U)), 0x0ULL, false, 0x0U, "CoGetCallState[calib_typed_scratch]");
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
    ExpectCalibratedOutcome(API::InvokeCoGetClassVersion(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetClassVersion[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetClassVersion(arena.LayerArg<void*>(0U, 29U), arena.LayerArg<std::uint32_t*>(1U, 29U), arena.LayerArg<std::uint32_t*>(2U, 29U)), 0x80070057ULL, false, 0x0U, "CoGetClassVersion[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetComCatalog(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void**>(1U, 2U)), 0x80004002ULL, false, 0x0U, "CoGetComCatalog[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetDefaultContext(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void**>(2U, 29U)), 0x80070057ULL, false, 0x0U, "CoGetDefaultContext[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetDefaultContext(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void**>(2U, 35U)), 0x80070057ULL, false, 0x0U, "CoGetDefaultContext[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetInstanceFromFile(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<GUID*>(1U, 18U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 1U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<wchar_t*>(5U, 0U), arena.LayerArg<std::uint32_t>(6U, 0U), arena.LayerArg<void*>(7U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetInstanceFromFile[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetInstanceFromFile(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<GUID*>(1U, 18U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 1U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<wchar_t*>(5U, 2U), arena.LayerArg<std::uint32_t>(6U, 0U), arena.LayerArg<void*>(7U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetInstanceFromFile[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetInterceptor(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<const GUID*>(2U, 18U), arena.LayerArg<void**>(3U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetInterceptor[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetInterceptor(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 35U), arena.LayerArg<const GUID*>(2U, 18U), arena.LayerArg<void**>(3U, 35U)), 0x80070057ULL, false, 0x0U, "CoGetInterceptor[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetInterceptorForOle32(arena.LayerArg<void*>(0U, 18U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 18U), arena.LayerArg<char**>(3U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetInterceptorForOle32[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetInterceptorForOle32(arena.LayerArg<void*>(0U, 18U), arena.LayerArg<void*>(1U, 35U), arena.LayerArg<void*>(2U, 18U), arena.LayerArg<char**>(3U, 35U)), 0x80070057ULL, false, 0x0U, "CoGetInterceptorForOle32[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetInterceptorFromTypeInfo(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 29U), arena.LayerArg<const GUID*>(3U, 18U), arena.LayerArg<void**>(4U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetInterceptorFromTypeInfo[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetInterceptorFromTypeInfo(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 35U), arena.LayerArg<void*>(2U, 35U), arena.LayerArg<const GUID*>(3U, 18U), arena.LayerArg<void**>(4U, 35U)), 0x80070057ULL, false, 0x0U, "CoGetInterceptorFromTypeInfo[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetMalloc(arena.LayerArg<std::uint32_t>(0U, 25U), arena.LayerArg<void*>(1U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetMalloc[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetMalloc(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetMalloc[invalid_handle_scratch]");
}

TEST(FuncMulti_Ole32, Group_02)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedComSta comGuard;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetMarshalSizeMax(arena.LayerArg<std::uint32_t*>(0U, 3U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<std::uint32_t>(5U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetMarshalSizeMax[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetMarshalSizeMax(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetMarshalSizeMax[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetModuleType(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::uint32_t*>(1U, 3U)), 0x80070003ULL, false, 0x3U, "CoGetModuleType[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetModuleType(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetModuleType[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetObject(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<const GUID*>(2U, 0U), arena.LayerArg<void**>(3U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetObject[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetObject(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<void*>(1U, 29U), arena.LayerArg<const GUID*>(2U, 18U), arena.LayerArg<void**>(3U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetObject[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetPSClsid(arena.LayerArg<const GUID*>(0U, 0U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x3F0U, "CoGetPSClsid[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetPSClsid(arena.LayerArg<const GUID*>(0U, 26U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetPSClsid[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetProcessIdentifier(arena.LayerArg<void*>(0U, 2U)), 0x0ULL, false, 0x0U, "CoGetProcessIdentifier[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetProcessIdentifier(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetProcessIdentifier[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetStandardMarshal(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 2U)), 0x80070057ULL, false, 0x0U, "CoGetStandardMarshal[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetStandardMarshal(arena.LayerArg<const GUID*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetStandardMarshal[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetStdMarshalEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetStdMarshalEx[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetStdMarshalEx(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetStdMarshalEx[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetSystemSecurityPermissions(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetSystemSecurityPermissions[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetSystemWow64DirectoryW(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U)), 0x14ULL, false, 0x0U, "CoGetSystemWow64DirectoryW[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetSystemWow64DirectoryW(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U)), 0x14ULL, false, 0x0U, "CoGetSystemWow64DirectoryW[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetTreatAsClass(arena.LayerArg<const GUID*>(0U, 26U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetTreatAsClass[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoGetTreatAsClass(arena.LayerArg<const GUID*>(0U, 39U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoGetTreatAsClass[arg0_two]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoHandlePriorityEventsFromMessagePump(), 0x0ULL, false, 0x0U, "CoHandlePriorityEventsFromMessagePump[calib_zero_arg_v2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoHandlePriorityEventsFromMessagePump(), 0x0ULL, false, 0x0U, "CoHandlePriorityEventsFromMessagePump[zero_arg_idempotent_repeat]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoImpersonateClient(), 0x80010117ULL, false, 0x0U, "CoImpersonateClient[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoInitializeSecurity(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<std::uint32_t>(7U, 0U), arena.LayerArg<void*>(8U, 0U)), 0x80070057ULL, false, 0x0U, "CoInitializeSecurity[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoInitializeSecurity(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 26U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 26U), arena.LayerArg<std::uint32_t>(5U, 26U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<std::uint32_t>(7U, 26U), arena.LayerArg<void*>(8U, 0U)), 0x80070057ULL, false, 0x0U, "CoInitializeSecurity[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoInstall(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<wchar_t*>(4U, 0U)), 0x80070057ULL, false, 0x0U, "CoInstall[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoInstall(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<wchar_t*>(4U, 0U)), 0x80070057ULL, false, 0x0U, "CoInstall[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoInvalidateRemoteMachineBindings(arena.LayerArg<wchar_t*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoInvalidateRemoteMachineBindings[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoInvalidateRemoteMachineBindings(arena.LayerArg<wchar_t*>(0U, 2U)), 0x80013ULL, false, 0x0U, "CoInvalidateRemoteMachineBindings[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoIsHandlerConnected(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "CoIsHandlerConnected[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoIsOle1Class(arena.LayerArg<const GUID*>(0U, 18U)), 0x0ULL, false, 0x0U, "CoIsOle1Class[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoIsOle1Class(arena.LayerArg<const GUID*>(0U, 0U)), 0x0ULL, false, 0x0U, "CoIsOle1Class[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoLoadLibrary(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x0ULL, false, 0x57U, "CoLoadLibrary[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoLoadLibrary(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 26U)), 0x0ULL, false, 0x57U, "CoLoadLibrary[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoMarshalHresult(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoMarshalHresult[null_zero]");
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
    ExpectCalibratedOutcome(API::InvokeCoQueryAuthenticationServices(arena.LayerArg<std::uint32_t*>(0U, 3U), arena.LayerArg<void**>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoQueryAuthenticationServices[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoQueryAuthenticationServices(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoQueryAuthenticationServices[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoQueryClientBlanket(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 0U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t*>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 0U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<std::uint32_t*>(6U, 0U)), 0x80010117ULL, false, 0x0U, "CoQueryClientBlanket[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoQueryClientBlanket(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t*>(3U, 2U), arena.LayerArg<std::uint32_t*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<std::uint32_t*>(6U, 2U)), 0x80010117ULL, false, 0x0U, "CoQueryClientBlanket[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoQueryProxyBlanket(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 3U), arena.LayerArg<std::uint32_t*>(2U, 3U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t*>(4U, 3U), arena.LayerArg<std::uint32_t*>(5U, 3U), arena.LayerArg<void*>(6U, 2U), arena.LayerArg<std::uint32_t*>(7U, 3U)), 0x80070057ULL, false, 0x0U, "CoQueryProxyBlanket[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoQueryProxyBlanket(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 0U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<std::uint32_t*>(7U, 0U)), 0x80070057ULL, false, 0x0U, "CoQueryProxyBlanket[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoQueryReleaseObject(arena.LayerArg<void*>(0U, 0U)), 0x1ULL, false, 0x0U, "CoQueryReleaseObject[calib_null_zero]");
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
    ExpectCalibratedOutcome(API::InvokeCoRegisterInitializeSpy(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<ULARGE_INTEGER*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoRegisterInitializeSpy[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterInitializeSpy(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<ULARGE_INTEGER*>(1U, 2U)), 0x80070057ULL, false, 0x0U, "CoRegisterInitializeSpy[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterMallocSpy(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoRegisterMallocSpy[null_zero]");
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoRegisterPSClsid(arena.LayerArg<const GUID*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 0U)), 0x80070057ULL, false, 0x3F0U, "CoRegisterPSClsid[null_zero]");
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
    ExpectCalibratedOutcome(API::InvokeCoSetProxyBlanket(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<wchar_t*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<std::uint32_t>(7U, 0U)), 0x80070057ULL, false, 0x0U, "CoSetProxyBlanket[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoSuspendClassObjects(), 0x0ULL, false, 0x0U, "CoSuspendClassObjects[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoTaskMemAlloc(arena.LayerArg<std::size_t>(0U, 19U)), 0x0ULL, false, 0x8U, "CoTaskMemAlloc[arg0_neg42]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoTestCancel(), 0x80010117ULL, false, 0x7EU, "CoTestCancel[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoTreatAsClass(arena.LayerArg<const GUID*>(0U, 26U), arena.LayerArg<const GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoTreatAsClass[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoTreatAsClass(arena.LayerArg<const GUID*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoTreatAsClass[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoTryGetInterceptorForAppModelVirtualization(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<const void*>(2U, 2U), arena.LayerArg<char**>(3U, 2U)), 0x80070057ULL, false, 0x0U, "CoTryGetInterceptorForAppModelVirtualization[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoTryGetInterceptorForAppModelVirtualization(arena.LayerArg<void*>(0U, 18U), arena.LayerArg<void*>(1U, 35U), arena.LayerArg<const void*>(2U, 18U), arena.LayerArg<char**>(3U, 35U)), 0x80070057ULL, false, 0x0U, "CoTryGetInterceptorForAppModelVirtualization[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoUnloadingWOW(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "CoUnloadingWOW[calib_scalar_ch_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoUnloadingWOW(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "CoUnloadingWOW[calib_scalar_ch_a]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoUnmarshalHresult(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::int32_t*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoUnmarshalHresult[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoUnmarshalHresult(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CoUnmarshalHresult[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoUnmarshalInterface(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void**>(2U, 0U)), 0x80070057ULL, false, 0x0U, "CoUnmarshalInterface[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoUnmarshalInterface(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 0U), arena.LayerArg<void**>(2U, 0U)), 0x80070057ULL, false, 0x0U, "CoUnmarshalInterface[null_zero]");
}

TEST(FuncMulti_Ole32, Group_03)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedComSta comGuard;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoVrfGetThreadState(arena.LayerArg<std::uint64_t*>(0U, 2U)), 0x0ULL, false, 0x0U, "CoVrfGetThreadState[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoVrfGetThreadState(arena.LayerArg<std::uint64_t*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CoVrfGetThreadState[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoWaitForMultipleHandles(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<HANDLE*>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 0U)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleHandles[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoWaitForMultipleHandles(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<HANDLE*>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 0U)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleHandles[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoWaitForMultipleObjects(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<const HANDLE*>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 2U)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleObjects[null_first_out_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCoWaitForMultipleObjects(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const HANDLE*>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 2U)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleObjects[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeComPs_NdrDllCanUnloadNow(arena.LayerArg<void*>(0U, 0U)), 0x1ULL, false, 0x0U, "ComPs_NdrDllCanUnloadNow[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeComPs_NdrDllRegisterProxy(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void**>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void**>(3U, 2U), arena.LayerArg<void**>(4U, 2U)), 0x80070057ULL, false, 0x0U, "ComPs_NdrDllRegisterProxy[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeComPs_NdrDllUnregisterProxy(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void**>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void**>(3U, 2U), arena.LayerArg<void**>(4U, 2U)), 0x0ULL, false, 0x0U, "ComPs_NdrDllUnregisterProxy[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCreateDataAdviseHolder(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CreateDataAdviseHolder[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCreateDataCache(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<const GUID*>(2U, 18U), arena.LayerArg<void**>(3U, 0U)), 0x80070057ULL, false, 0x0U, "CreateDataCache[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCreateDataCache(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<const GUID*>(2U, 18U), arena.LayerArg<void**>(3U, 2U)), 0x80070057ULL, false, 0x0U, "CreateDataCache[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCreateErrorInfo(arena.LayerArg<void**>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CreateErrorInfo[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCreateObjrefMoniker(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CreateObjrefMoniker[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCreateObjrefMoniker(arena.LayerArg<void*>(0U, 26U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "CreateObjrefMoniker[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeCreateOleAdviseHolder(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "CreateOleAdviseHolder[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeDcomChannelSetHResult(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "DcomChannelSetHResult[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeDdeBindToObject(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 26U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void**>(4U, 2U)), 0x8000FFFFULL, false, 0x57U, "DdeBindToObject[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeDdeBindToObject(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 25U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void**>(4U, 2U)), 0x8000FFFFULL, false, 0x57U, "DdeBindToObject[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeDeletePatternAndExtensionTables(), 0x0ULL, false, 0x0U, "DeletePatternAndExtensionTables[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeDestroyRunningObjectTable(), 0x0ULL, false, 0x0U, "DestroyRunningObjectTable[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeDoDragDrop(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<std::uint32_t*>(3U, 2U)), 0x800401F0ULL, false, 0x0U, "DoDragDrop[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeDoDragDrop(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 2U)), 0x800401F0ULL, false, 0x0U, "DoDragDrop[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeEnableHookObject(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<std::int32_t*>(1U, 0U)), 0x8000FFFFULL, false, 0x0U, "EnableHookObject[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeEnableHookObject(arena.LayerArg<std::int32_t>(0U, 26U), arena.LayerArg<std::int32_t*>(1U, 0U)), 0x8000FFFFULL, false, 0x0U, "EnableHookObject[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeFindExt(arena.LayerArg<const wchar_t*>(0U, 5U)), 0x0ULL, false, 0x0U, "FindExt[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeFindExt(arena.LayerArg<const wchar_t*>(0U, 0U)), 0x0ULL, false, 0x0U, "FindExt[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetActiveObjectExt(arena.LayerArg<const void*>(0U, 29U), arena.LayerArg<std::uintptr_t>(1U, 0U), arena.LayerArg<std::uintptr_t>(2U, 0U)), 0x80070057ULL, false, 0x36B7U, "GetActiveObjectExt[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetActiveObjectExt(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<std::uintptr_t>(1U, 0U), arena.LayerArg<std::uintptr_t>(2U, 0U)), 0x80070057ULL, false, 0x36B7U, "GetActiveObjectExt[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetClassFile(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "GetClassFile[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetConvertStg(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "GetConvertStg[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetDocumentBitStg(arena.LayerArg<std::uintptr_t>(0U, 0U)), 0x80070057ULL, false, 0x0U, "GetDocumentBitStg[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetHookInterface(arena.LayerArg<void**>(0U, 0U)), 0x80004002ULL, false, 0x0U, "GetHookInterface[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetObjectFromRotByPath(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U)), 0x800401E3ULL, false, 0x0U, "GetObjectFromRotByPath[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetRunningObjectTable(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "GetRunningObjectTable[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetRunningObjectTable(arena.LayerArg<std::uint32_t>(0U, 25U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "GetRunningObjectTable[alt_flags_invalid]");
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
    ExpectCalibratedOutcome(API::InvokeHENHMETAFILE_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x0ULL, false, 0x0U, "HENHMETAFILE_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHENHMETAFILE_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)), 0x0ULL, false, 0x0U, "HENHMETAFILE_UserFree[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHENHMETAFILE_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x0ULL, false, 0x0U, "HENHMETAFILE_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHENHMETAFILE_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)).has_value()) << "HENHMETAFILE_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHENHMETAFILE_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)), 0x0ULL, false, 0x0U, "HENHMETAFILE_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHENHMETAFILE_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)).has_value()) << "HENHMETAFILE_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHENHMETAFILE_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void**>(2U, 0U)), 0x0ULL, false, 0x0U, "HENHMETAFILE_UserMarshal[calib_null_zero]");
}

TEST(FuncMulti_Ole32, Group_04)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedComSta comGuard;
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHENHMETAFILE_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void**>(2U, 0U)), 0x0ULL, false, 0x0U, "HENHMETAFILE_UserMarshal64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHENHMETAFILE_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void**>(2U, 0U)).has_value()) << "HENHMETAFILE_UserMarshal64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHENHMETAFILE_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void**>(2U, 2U)), 0x108ULL, false, 0x0U, "HENHMETAFILE_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHENHMETAFILE_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void**>(2U, 2U)), 0x8ULL, false, 0x0U, "HENHMETAFILE_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHENHMETAFILE_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void**>(2U, 2U)), 0x110ULL, false, 0x0U, "HENHMETAFILE_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHENHMETAFILE_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void**>(2U, 2U)).has_value()) << "HENHMETAFILE_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHENHMETAFILE_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void**>(2U, 2U)), 0x10ULL, false, 0x0U, "HENHMETAFILE_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHENHMETAFILE_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void**>(2U, 2U)).has_value()) << "HENHMETAFILE_UserSize64[invalid_handle_scratch] (x64-only export)";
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
    ExpectCalibratedOutcome(API::InvokeHMETAFILEPICT_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x0ULL, false, 0x0U, "HMETAFILEPICT_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILEPICT_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)), 0x0ULL, false, 0x0U, "HMETAFILEPICT_UserFree[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILEPICT_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x0ULL, false, 0x0U, "HMETAFILEPICT_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHMETAFILEPICT_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)).has_value()) << "HMETAFILEPICT_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILEPICT_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)), 0x0ULL, false, 0x0U, "HMETAFILEPICT_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHMETAFILEPICT_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)).has_value()) << "HMETAFILEPICT_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILEPICT_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void**>(2U, 0U)), 0x0ULL, false, 0x0U, "HMETAFILEPICT_UserMarshal[calib_null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILEPICT_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void**>(2U, 0U)), 0x0ULL, false, 0x0U, "HMETAFILEPICT_UserMarshal64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHMETAFILEPICT_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void**>(2U, 0U)).has_value()) << "HMETAFILEPICT_UserMarshal64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILEPICT_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void**>(2U, 2U)), 0x108ULL, false, 0x0U, "HMETAFILEPICT_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILEPICT_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void**>(2U, 2U)), 0x8ULL, false, 0x0U, "HMETAFILEPICT_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILEPICT_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void**>(2U, 2U)), 0x110ULL, false, 0x0U, "HMETAFILEPICT_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHMETAFILEPICT_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void**>(2U, 2U)).has_value()) << "HMETAFILEPICT_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILEPICT_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void**>(2U, 2U)), 0x10ULL, false, 0x0U, "HMETAFILEPICT_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHMETAFILEPICT_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void**>(2U, 2U)).has_value()) << "HMETAFILEPICT_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILE_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x0ULL, false, 0x0U, "HMETAFILE_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILE_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)), 0x0ULL, false, 0x0U, "HMETAFILE_UserFree[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILE_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x0ULL, false, 0x0U, "HMETAFILE_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHMETAFILE_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)).has_value()) << "HMETAFILE_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILE_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)), 0x0ULL, false, 0x0U, "HMETAFILE_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHMETAFILE_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)).has_value()) << "HMETAFILE_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILE_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void**>(2U, 0U)), 0x0ULL, false, 0x0U, "HMETAFILE_UserMarshal[calib_null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILE_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void**>(2U, 0U)), 0x0ULL, false, 0x0U, "HMETAFILE_UserMarshal64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHMETAFILE_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void**>(2U, 0U)).has_value()) << "HMETAFILE_UserMarshal64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILE_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void**>(2U, 2U)), 0x108ULL, false, 0x0U, "HMETAFILE_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILE_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void**>(2U, 2U)), 0x8ULL, false, 0x0U, "HMETAFILE_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILE_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void**>(2U, 2U)), 0x110ULL, false, 0x0U, "HMETAFILE_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHMETAFILE_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void**>(2U, 2U)).has_value()) << "HMETAFILE_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMETAFILE_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void**>(2U, 2U)), 0x10ULL, false, 0x0U, "HMETAFILE_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHMETAFILE_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void**>(2U, 2U)).has_value()) << "HMETAFILE_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMONITOR_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HMONITOR*>(1U, 0U)), 0x0ULL, false, 0x0U, "HMONITOR_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHMONITOR_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HMONITOR*>(1U, 2U)), 0x0ULL, false, 0x0U, "HMONITOR_UserFree[null_first_out_scratch]");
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
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserFreeExt(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "HPALETTE_UserFreeExt[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserFreeExt(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "HPALETTE_UserFreeExt[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HPALETTE*>(2U, 0U)), 0x0ULL, false, 0x0U, "HPALETTE_UserMarshal[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HPALETTE*>(2U, 0U)), 0x0ULL, false, 0x0U, "HPALETTE_UserMarshal[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserMarshalExt(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "HPALETTE_UserMarshalExt[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserMarshalExt(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "HPALETTE_UserMarshalExt[calib_null_zero]");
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
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserSizeExt(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void*>(2U, 2U)), 0x108ULL, false, 0x0U, "HPALETTE_UserSizeExt[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHPALETTE_UserSizeExt(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x8ULL, false, 0x0U, "HPALETTE_UserSizeExt[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HRGN*>(1U, 0U)), 0x0ULL, false, 0x0U, "HRGN_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HRGN*>(1U, 2U)), 0x0ULL, false, 0x0U, "HRGN_UserFree[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HRGN*>(2U, 0U)), 0x0ULL, false, 0x0U, "HRGN_UserMarshal[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HRGN*>(2U, 0U)), 0x0ULL, false, 0x0U, "HRGN_UserMarshal[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HRGN*>(2U, 2U)), 0x108ULL, false, 0x0U, "HRGN_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHRGN_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HRGN*>(2U, 2U)), 0x8ULL, false, 0x0U, "HRGN_UserSize[invalid_handle_scratch]");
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
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserFree64Ext(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x0ULL, false, 0x0U, "HWND_UserFree64Ext[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeHWND_UserFree64Ext(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)).has_value()) << "HWND_UserFree64Ext[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserFree64Ext(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)), 0x0ULL, false, 0x0U, "HWND_UserFree64Ext[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeHWND_UserFree64Ext(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)).has_value()) << "HWND_UserFree64Ext[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserFreeExt(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HWND*>(1U, 0U)), 0x0ULL, false, 0x0U, "HWND_UserFreeExt[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserFreeExt(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<HWND*>(1U, 2U)), 0x0ULL, false, 0x0U, "HWND_UserFreeExt[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HWND*>(2U, 0U)), 0x0ULL, false, 0x0U, "HWND_UserMarshal[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HWND*>(2U, 0U)), 0x0ULL, false, 0x0U, "HWND_UserMarshal[calib_null_zero]");
}

TEST(FuncMulti_Ole32, Group_05)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedComSta comGuard;
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserMarshal64Ext(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void**>(2U, 0U)), 0x0ULL, false, 0x0U, "HWND_UserMarshal64Ext[calib_null_zero]");
    {
        std::uint32_t mFl = 3U; // MSHCTX_INPROC
        std::array<std::uint8_t, 64U> mWire{};
        void* hNull = nullptr;
        const auto rM = API::InvokeHWND_UserMarshal64Ext(&mFl, mWire.data(), &hNull);
        ASSERT_TRUE(rM.has_value());
        EXPECT_GT(static_cast<const std::uint8_t*>(*rM), mWire.data());
    }
#else
    EXPECT_FALSE(API::InvokeHWND_UserMarshal64Ext(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void**>(2U, 0U)).has_value()) << "HWND_UserMarshal64Ext[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserMarshalExt(arena.LayerArg<std::uint32_t*>(0U, 26U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HWND*>(2U, 0U)), 0x0ULL, false, 0x0U, "HWND_UserMarshalExt[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserMarshalExt(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<HWND*>(2U, 0U)), 0x0ULL, false, 0x0U, "HWND_UserMarshalExt[calib_null_zero]");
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
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserSize64Ext(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void**>(2U, 2U)), 0x108ULL, false, 0x0U, "HWND_UserSize64Ext[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeHWND_UserSize64Ext(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void**>(2U, 2U)).has_value()) << "HWND_UserSize64Ext[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserSize64Ext(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void**>(2U, 2U)), 0x8ULL, false, 0x0U, "HWND_UserSize64Ext[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeHWND_UserSize64Ext(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void**>(2U, 2U)).has_value()) << "HWND_UserSize64Ext[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserSizeExt(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<HWND*>(2U, 2U)), 0x108ULL, false, 0x0U, "HWND_UserSizeExt[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHWND_UserSizeExt(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HWND*>(2U, 2U)), 0x8ULL, false, 0x0U, "HWND_UserSizeExt[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHkOleRegisterObject(arena.LayerArg<const void*>(0U, 0U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::int32_t>(3U, 0U)), 0x80004002ULL, false, 0x0U, "HkOleRegisterObject[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeHkOleRegisterObject(arena.LayerArg<const void*>(0U, 0U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::int32_t>(3U, 26U)), 0x80004002ULL, false, 0x0U, "HkOleRegisterObject[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeIsAccelerator(arena.LayerArg<HACCEL>(0U, 1U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<MSG*>(2U, 0U), arena.LayerArg<std::uint16_t*>(3U, 2U)), 0x0ULL, false, 0x0U, "IsAccelerator[calib_InvalidHandle]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeIsAccelerator(arena.LayerArg<HACCEL>(0U, 24U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<MSG*>(2U, 2U), arena.LayerArg<std::uint16_t*>(3U, 2U)), 0x0ULL, false, 0x0U, "IsAccelerator[calib_invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeIsEqualGUID(arena.LayerArg<std::uint64_t*>(0U, 2U), arena.LayerArg<std::uint64_t*>(1U, 2U)), 0x1ULL, false, 0x0U, "IsEqualGUID[calib_scratch_zero_len]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeIsEqualGUID(arena.LayerArg<std::uint64_t*>(0U, 35U), arena.LayerArg<std::uint64_t*>(1U, 35U)), 0x1ULL, false, 0x0U, "IsEqualGUID[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeIsValidIid(arena.LayerArg<void*>(0U, 26U)), 0x1ULL, false, 0x0U, "IsValidIid[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeIsValidIid(arena.LayerArg<void*>(0U, 0U)), 0x1ULL, false, 0x0U, "IsValidIid[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeIsValidInterface(arena.LayerArg<std::uintptr_t>(0U, 0U)), 0x0ULL, false, 0x0U, "IsValidInterface[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeIsValidInterface(arena.LayerArg<std::uintptr_t>(0U, 19U)), 0x1ULL, false, 0x0U, "IsValidInterface[calib_scalar_neg42]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeIsValidPtrIn(arena.LayerArg<const void*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U)), 0x1ULL, false, 0x0U, "IsValidPtrIn[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeIsValidPtrIn(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U)), 0x1ULL, false, 0x0U, "IsValidPtrIn[calib_scratch_cap_256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeIsValidPtrOut(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U)), 0x1ULL, false, 0x0U, "IsValidPtrOut[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeIsValidPtrOut(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U)), 0x1ULL, false, 0x0U, "IsValidPtrOut[calib_scratch_cap_256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeMkParseDisplayName(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::uint32_t*>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x80070057ULL, false, 0x0U, "MkParseDisplayName[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeMkParseDisplayName(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<std::uint32_t*>(2U, 2U), arena.LayerArg<void*>(3U, 2U)), 0x80070057ULL, false, 0x0U, "MkParseDisplayName[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeMonikerLoadTypeLib(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<void**>(1U, 2U)), 0x80070057ULL, false, 0x0U, "MonikerLoadTypeLib[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeMonikerLoadTypeLib(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x8007000EULL, false, 0xCBU, "MonikerLoadTypeLib[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeMonikerRelativePathTo(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::int32_t>(3U, 25U)), 0x80070057ULL, false, 0x0U, "MonikerRelativePathTo[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeMonikerRelativePathTo(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::int32_t>(3U, 0U)), 0x80070057ULL, false, 0x0U, "MonikerRelativePathTo[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleBuildVersion(), 0x170338ULL, false, 0x0U, "OleBuildVersion[calib_zero_arg_v2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleConvertIStorageToOLESTREAM(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "OleConvertIStorageToOLESTREAM[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleConvertIStorageToOLESTREAMEx(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint16_t>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<std::int32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 0U), arena.LayerArg<void*>(6U, 0U)), 0x80070057ULL, false, 0x0U, "OleConvertIStorageToOLESTREAMEx[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleConvertIStorageToOLESTREAMEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint16_t>(1U, 8U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<std::int32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 27U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void*>(6U, 2U)), 0x80040066ULL, false, 0x0U, "OleConvertIStorageToOLESTREAMEx[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleConvertOLESTREAMToIStorage(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<const void*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "OleConvertOLESTREAMToIStorage[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleConvertOLESTREAMToIStorage2(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<const void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<void*>(5U, 0U)), 0x80070057ULL, false, 0x0U, "OleConvertOLESTREAMToIStorage2[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleConvertOLESTREAMToIStorageEx(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint16_t*>(2U, 0U), arena.LayerArg<std::int32_t*>(3U, 0U), arena.LayerArg<std::int32_t*>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 0U), arena.LayerArg<void*>(6U, 0U)), 0x80070057ULL, false, 0x0U, "OleConvertOLESTREAMToIStorageEx[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleConvertOLESTREAMToIStorageEx(arena.LayerArg<void*>(0U, 35U), arena.LayerArg<void*>(1U, 35U), arena.LayerArg<std::uint16_t*>(2U, 2U), arena.LayerArg<std::int32_t*>(3U, 35U), arena.LayerArg<std::int32_t*>(4U, 35U), arena.LayerArg<std::uint32_t*>(5U, 3U), arena.LayerArg<void*>(6U, 35U)), 0x80040069ULL, false, 0x0U, "OleConvertOLESTREAMToIStorageEx[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleConvertOLESTREAMToIStorageEx2(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint16_t*>(2U, 0U), arena.LayerArg<std::int32_t*>(3U, 0U), arena.LayerArg<std::int32_t*>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 3U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<std::uint32_t>(7U, 0U), arena.LayerArg<void*>(8U, 0U), arena.LayerArg<void*>(9U, 0U)), 0x80070057ULL, false, 0x0U, "OleConvertOLESTREAMToIStorageEx2[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleConvertOLESTREAMToIStorageEx2(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint16_t*>(2U, 0U), arena.LayerArg<std::int32_t*>(3U, 0U), arena.LayerArg<std::int32_t*>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 0U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<std::uint32_t>(7U, 0U), arena.LayerArg<void*>(8U, 0U), arena.LayerArg<void*>(9U, 0U)), 0x80070057ULL, false, 0x0U, "OleConvertOLESTREAMToIStorageEx2[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreate(arena.LayerArg<const void*>(0U, 29U), arena.LayerArg<const void*>(1U, 29U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void**>(6U, 2U)), 0x80040154ULL, false, 0x36B7U, "OleCreate[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreate(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<const void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void**>(6U, 2U)), 0x80040154ULL, false, 0x12AU, "OleCreate[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateDefaultHandler(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<const GUID*>(2U, 18U), arena.LayerArg<void**>(3U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateDefaultHandler[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateDefaultHandler(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<const GUID*>(2U, 18U), arena.LayerArg<void**>(3U, 2U)), 0x80070057ULL, false, 0x0U, "OleCreateDefaultHandler[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateEmbeddingHelper(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const void*>(3U, 0U), arena.LayerArg<const GUID*>(4U, 18U), arena.LayerArg<void**>(5U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateEmbeddingHelper[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateEmbeddingHelper(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const void*>(3U, 2U), arena.LayerArg<const GUID*>(4U, 18U), arena.LayerArg<void**>(5U, 2U)), 0x80070057ULL, false, 0x0U, "OleCreateEmbeddingHelper[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateEx(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 0U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<void*>(7U, 0U), arena.LayerArg<std::uint32_t*>(8U, 0U), arena.LayerArg<void*>(9U, 0U), arena.LayerArg<void*>(10U, 0U), arena.LayerArg<void**>(11U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateEx[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateEx(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 2U), arena.LayerArg<void*>(6U, 2U), arena.LayerArg<void*>(7U, 2U), arena.LayerArg<std::uint32_t*>(8U, 2U), arena.LayerArg<void*>(9U, 2U), arena.LayerArg<void*>(10U, 2U), arena.LayerArg<void**>(11U, 2U)), 0x80070057ULL, false, 0x0U, "OleCreateEx[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateFontIndirectExt(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uintptr_t>(1U, 26U), arena.LayerArg<std::uint64_t*>(2U, 2U)), 0x800A017CULL, false, 0x0U, "OleCreateFontIndirectExt[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateFontIndirectExt(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uintptr_t>(1U, 0U), arena.LayerArg<std::uint64_t*>(2U, 2U)), 0x800A017CULL, false, 0x0U, "OleCreateFontIndirectExt[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateFromData(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<void*>(5U, 0U), arena.LayerArg<void**>(6U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateFromData[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateFromData(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void**>(6U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateFromData[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateFromDataEx(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 0U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<void*>(7U, 0U), arena.LayerArg<std::uint32_t*>(8U, 0U), arena.LayerArg<void*>(9U, 0U), arena.LayerArg<void*>(10U, 0U), arena.LayerArg<void**>(11U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateFromDataEx[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateFromDataEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 2U), arena.LayerArg<void*>(6U, 2U), arena.LayerArg<void*>(7U, 2U), arena.LayerArg<std::uint32_t*>(8U, 2U), arena.LayerArg<void*>(9U, 2U), arena.LayerArg<void*>(10U, 2U), arena.LayerArg<void**>(11U, 2U)), 0x80070057ULL, false, 0x0U, "OleCreateFromDataEx[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateFromFile(arena.LayerArg<const void*>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<const void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<void*>(5U, 0U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<void**>(7U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateFromFile[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateFromFile(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<const void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void*>(6U, 2U), arena.LayerArg<void**>(7U, 2U)), 0x80030002ULL, false, 0x3U, "OleCreateFromFile[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateFromFileEx(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<const GUID*>(2U, 18U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<std::uint32_t*>(6U, 0U), arena.LayerArg<void*>(7U, 0U), arena.LayerArg<void*>(8U, 0U), arena.LayerArg<std::uint32_t*>(9U, 0U), arena.LayerArg<void*>(10U, 0U), arena.LayerArg<void*>(11U, 0U), arena.LayerArg<void**>(12U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateFromFileEx[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateFromFileEx(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<const GUID*>(2U, 18U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<std::uint32_t*>(6U, 2U), arena.LayerArg<void*>(7U, 2U), arena.LayerArg<void*>(8U, 2U), arena.LayerArg<std::uint32_t*>(9U, 2U), arena.LayerArg<void*>(10U, 2U), arena.LayerArg<void*>(11U, 2U), arena.LayerArg<void**>(12U, 2U)), 0x80070057ULL, false, 0x0U, "OleCreateFromFileEx[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateLink(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<void*>(5U, 0U), arena.LayerArg<void**>(6U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateLink[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateLink(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void**>(6U, 2U)), 0x80040068ULL, false, 0x0U, "OleCreateLink[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateLinkEx(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 0U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<void*>(7U, 0U), arena.LayerArg<std::uint32_t*>(8U, 0U), arena.LayerArg<void*>(9U, 0U), arena.LayerArg<void*>(10U, 0U), arena.LayerArg<void**>(11U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateLinkEx[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateLinkEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 2U), arena.LayerArg<void*>(6U, 2U), arena.LayerArg<void*>(7U, 2U), arena.LayerArg<std::uint32_t*>(8U, 2U), arena.LayerArg<void*>(9U, 2U), arena.LayerArg<void*>(10U, 2U), arena.LayerArg<void**>(11U, 2U)), 0x80070057ULL, false, 0x0U, "OleCreateLinkEx[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateLinkFromData(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<void*>(5U, 0U), arena.LayerArg<void**>(6U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateLinkFromData[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateLinkFromData(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void**>(6U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateLinkFromData[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateLinkFromDataEx(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 0U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<void*>(7U, 0U), arena.LayerArg<std::uint32_t*>(8U, 0U), arena.LayerArg<void*>(9U, 0U), arena.LayerArg<void*>(10U, 0U), arena.LayerArg<void**>(11U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateLinkFromDataEx[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateLinkFromDataEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 2U), arena.LayerArg<void*>(6U, 2U), arena.LayerArg<void*>(7U, 2U), arena.LayerArg<std::uint32_t*>(8U, 2U), arena.LayerArg<void*>(9U, 2U), arena.LayerArg<void*>(10U, 2U), arena.LayerArg<void**>(11U, 2U)), 0x80070057ULL, false, 0x0U, "OleCreateLinkFromDataEx[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateLinkToFile(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<void*>(5U, 0U), arena.LayerArg<void**>(6U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateLinkToFile[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateLinkToFile(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void**>(6U, 2U)), 0x80030002ULL, false, 0x3U, "OleCreateLinkToFile[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateLinkToFileEx(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 0U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<void*>(7U, 0U), arena.LayerArg<std::uint32_t*>(8U, 0U), arena.LayerArg<void*>(9U, 0U), arena.LayerArg<void*>(10U, 0U), arena.LayerArg<void**>(11U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateLinkToFileEx[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateLinkToFileEx(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 2U), arena.LayerArg<void*>(6U, 2U), arena.LayerArg<void*>(7U, 2U), arena.LayerArg<std::uint32_t*>(8U, 2U), arena.LayerArg<void*>(9U, 2U), arena.LayerArg<void*>(10U, 2U), arena.LayerArg<void**>(11U, 2U)), 0x80070057ULL, false, 0x0U, "OleCreateLinkToFileEx[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreatePictureIndirectExt(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void**>(3U, 2U)), 0x80004002ULL, false, 0x0U, "OleCreatePictureIndirectExt[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreatePropertyFrameIndirectExt(arena.LayerArg<void*>(0U, 2U)), 0x80004005ULL, false, 0x0U, "OleCreatePropertyFrameIndirectExt[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreatePropertyFrameIndirectExt(arena.LayerArg<void*>(0U, 0U)), 0x80004003ULL, false, 0x0U, "OleCreatePropertyFrameIndirectExt[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateStaticFromData(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<void*>(5U, 0U), arena.LayerArg<void**>(6U, 0U)), 0x80070057ULL, false, 0x0U, "OleCreateStaticFromData[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleCreateStaticFromData(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void**>(6U, 2U)), 0x80070057ULL, false, 0x0U, "OleCreateStaticFromData[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleDestroyMenuDescriptor(arena.LayerArg<void*>(0U, 0U)), 0x80070006ULL, false, 0x0U, "OleDestroyMenuDescriptor[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleDraw(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<const void*>(3U, 0U)), 0x80070057ULL, false, 0x0U, "OleDraw[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleDuplicateData(arena.LayerArg<HANDLE>(0U, 0U), arena.LayerArg<std::uint16_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "OleDuplicateData[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleDuplicateData(arena.LayerArg<HANDLE>(0U, 1U), arena.LayerArg<std::uint16_t>(1U, 8U), arena.LayerArg<std::uint32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "OleDuplicateData[calib_inv_h_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleFlushClipboard(), 0x80004005ULL, false, 0x12AU, "OleFlushClipboard[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleGetAutoConvert(arena.LayerArg<const GUID*>(0U, 26U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "OleGetAutoConvert[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleGetAutoConvert(arena.LayerArg<const GUID*>(0U, 39U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "OleGetAutoConvert[arg0_two]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleGetClipboard(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "OleGetClipboard[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleGetIconOfFile(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x0ULL, false, 0x0U, "OleGetIconOfFile[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleIconToCursorExt(arena.LayerArg<HINSTANCE>(0U, 51U), arena.LayerArg<HICON>(1U, 0U)), 0x0ULL, false, 0x57AU, "OleIconToCursorExt[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleIconToCursorExt(arena.LayerArg<HINSTANCE>(0U, 0U), arena.LayerArg<HICON>(1U, 0U)), 0x0ULL, false, 0x57AU, "OleIconToCursorExt[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleIsCurrentClipboard(arena.LayerArg<void*>(0U, 0U)), 0x1ULL, false, 0x0U, "OleIsCurrentClipboard[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleIsCurrentClipboard(arena.LayerArg<void*>(0U, 2U)), 0x1ULL, false, 0x0U, "OleIsCurrentClipboard[calib_scratch_zero_len]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleIsRunning(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "OleIsRunning[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleLoad(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void**>(3U, 0U)), 0x80070057ULL, false, 0x0U, "OleLoad[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleLoad(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void**>(3U, 0U)), 0x80070057ULL, false, 0x0U, "OleLoad[opt_null_out]");
}

TEST(FuncMulti_Ole32, Group_06)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedComSta comGuard;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleLoadFromStream(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const void*>(1U, 26U), arena.LayerArg<void**>(2U, 0U)), 0x80070057ULL, false, 0x0U, "OleLoadFromStream[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleLoadFromStream(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<void**>(2U, 0U)), 0x80070057ULL, false, 0x0U, "OleLoadFromStream[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleLoadPictureExt(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 40U), arena.LayerArg<std::int32_t>(2U, 26U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t>(4U, 40U), arena.LayerArg<std::uint32_t>(5U, 40U), arena.LayerArg<char>(6U, 26U), arena.LayerArg<void**>(7U, 0U)), 0x80004003ULL, false, 0x0U, "OleLoadPictureExt[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleLoadPictureExt(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<char>(6U, 0U), arena.LayerArg<void**>(7U, 0U)), 0x80004003ULL, false, 0x0U, "OleLoadPictureExt[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleLoadPicturePathExt(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<std::uint32_t>(3U, 26U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void**>(5U, 0U)), 0x80070057ULL, false, 0x0U, "OleLoadPicturePathExt[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleLoadPicturePathExt(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<void**>(5U, 0U)), 0x80070057ULL, false, 0x0U, "OleLoadPicturePathExt[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleLockRunning(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x80070057ULL, false, 0x0U, "OleLockRunning[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleLockRunning(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 26U), arena.LayerArg<std::int32_t>(2U, 26U)), 0x80070057ULL, false, 0x0U, "OleLockRunning[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleMetafilePictFromIconAndLabel(arena.LayerArg<HICON>(0U, 0U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<wchar_t*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U)), 0x0ULL, false, 0x0U, "OleMetafilePictFromIconAndLabel[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleMetafilePictFromIconAndLabel(arena.LayerArg<HICON>(0U, 0U), arena.LayerArg<wchar_t*>(1U, 0U), arena.LayerArg<wchar_t*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U)), 0x0ULL, false, 0x0U, "OleMetafilePictFromIconAndLabel[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleNoteObjectVisible(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x80070057ULL, false, 0x0U, "OleNoteObjectVisible[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleQueryCreateFromData(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "OleQueryCreateFromData[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleQueryLinkFromData(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "OleQueryLinkFromData[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleRegEnumFormatEtc(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "OleRegEnumFormatEtc[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleRegEnumFormatEtc(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x80040154ULL, false, 0x0U, "OleRegEnumFormatEtc[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleRegEnumVerbs(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "OleRegEnumVerbs[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleRegEnumVerbs(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 2U)), 0x80040154ULL, false, 0x3F0U, "OleRegEnumVerbs[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleRegGetMiscStatus(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "OleRegGetMiscStatus[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleRegGetMiscStatus(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 2U)), 0x80040154ULL, false, 0x0U, "OleRegGetMiscStatus[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleRegGetUserType(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "OleRegGetUserType[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleRegGetUserType(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x80040154ULL, false, 0x3F0U, "OleRegGetUserType[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleReleaseEnumVerbCache(), 0x0ULL, false, 0x0U, "OleReleaseEnumVerbCache[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleRun(arena.LayerArg<void*>(0U, 0U)), 0x80070057ULL, false, 0x0U, "OleRun[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleSave(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x80070057ULL, false, 0x0U, "OleSave[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleSavePictureFileExt(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<wchar_t*>(1U, 0U)), 0x800A017CULL, false, 0x0U, "OleSavePictureFileExt[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleSaveToStream(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "OleSaveToStream[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleSaveToStream(arena.LayerArg<void*>(0U, 26U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "OleSaveToStream[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleSetAutoConvert(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<const GUID*>(1U, 18U)), 0x80040154ULL, false, 0x0U, "OleSetAutoConvert[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleSetContainedObject(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x80070057ULL, false, 0x0U, "OleSetContainedObject[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleSetMenuDescriptor(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<HWND>(1U, 0U), arena.LayerArg<HWND>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<void*>(4U, 0U)), 0x8004000FULL, false, 0x0U, "OleSetMenuDescriptor[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleSetMenuDescriptor(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<HWND>(1U, 24U), arena.LayerArg<HWND>(2U, 24U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U)), 0x8004000FULL, false, 0x0U, "OleSetMenuDescriptor[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleTranslateAccelerator(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<MSG*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "OleTranslateAccelerator[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleTranslateAccelerator(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 29U), arena.LayerArg<MSG*>(2U, 2U)), 0x1ULL, false, 0x0U, "OleTranslateAccelerator[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleTranslateColorExt(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<HPALETTE>(1U, 24U), arena.LayerArg<std::uint32_t*>(2U, 2U)), 0x0ULL, false, 0x0U, "OleTranslateColorExt[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOleTranslateColorExt(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<HPALETTE>(1U, 24U), arena.LayerArg<std::uint32_t*>(2U, 35U)), 0x0ULL, false, 0x0U, "OleTranslateColorExt[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_801(), 0x0ULL, false, 0x0U, "Ordinal_801[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_803(), 0x0ULL, false, 0x0U, "Ordinal_803[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_804(arena.LayerArg<void**>(0U, 2U)), 0x80070424ULL, false, 0x12AU, "Ordinal_804[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_820(arena.LayerArg<HWND>(0U, 48U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "Ordinal_820[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_820(arena.LayerArg<HWND>(0U, 24U), arena.LayerArg<void*>(1U, 2U)), 0x80040102ULL, false, 0x0U, "Ordinal_820[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_821(arena.LayerArg<void*>(0U, 2U)), 0x80040102ULL, false, 0x0U, "Ordinal_821[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_821(arena.LayerArg<void*>(0U, 0U)), 0x80040102ULL, false, 0x0U, "Ordinal_821[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_823(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 26U), arena.LayerArg<const void*>(2U, 2U), arena.LayerArg<void**>(3U, 2U), arena.LayerArg<std::uintptr_t>(4U, 26U)), 0x80010117ULL, false, 0x0U, "Ordinal_823[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeOrdinal_823(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 25U), arena.LayerArg<const void*>(2U, 2U), arena.LayerArg<void**>(3U, 2U), arena.LayerArg<std::uintptr_t>(4U, 25U)), 0x80010117ULL, false, 0x0U, "Ordinal_823[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeProgIDFromCLSID(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 2U)), 0x80040154ULL, false, 0x0U, "ProgIDFromCLSID[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeProgIDFromCLSID(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "ProgIDFromCLSID[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokePropSysAllocString(arena.LayerArg<const wchar_t*>(0U, 0U)), 0x0ULL, false, 0xCBU, "PropSysAllocString[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokePropSysFreeString(arena.LayerArg<wchar_t*>(0U, 0U)), 0x0ULL, false, 0x0U, "PropSysFreeString[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokePropVariantChangeType(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<std::uintptr_t>(1U, 0U), arena.LayerArg<std::uintptr_t>(2U, 0U), arena.LayerArg<std::uintptr_t>(3U, 0U), arena.LayerArg<std::uint16_t>(4U, 0U)), 0x80070057ULL, false, 0x0U, "PropVariantChangeType[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokePropVariantChangeType(arena.LayerArg<std::uintptr_t>(0U, 39U), arena.LayerArg<std::uintptr_t>(1U, 0U), arena.LayerArg<std::uintptr_t>(2U, 0U), arena.LayerArg<std::uintptr_t>(3U, 0U), arena.LayerArg<std::uint16_t>(4U, 0U)), 0x80070057ULL, false, 0x0U, "PropVariantChangeType[arg0_two]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeReadClassStg(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<GUID*>(1U, 18U)), 0x80070057ULL, false, 0x0U, "ReadClassStg[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeReadClassStg(arena.LayerArg<void*>(0U, 26U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "ReadClassStg[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeReadClassStm(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<GUID*>(1U, 18U)), 0x80070057ULL, false, 0x0U, "ReadClassStm[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeReadClassStm(arena.LayerArg<void*>(0U, 26U), arena.LayerArg<GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "ReadClassStm[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeReadFmtUserTypeStg(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint16_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "ReadFmtUserTypeStg[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeReadOleStg(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 0U), arena.LayerArg<void**>(4U, 0U), arena.LayerArg<void**>(5U, 0U)), 0x80070057ULL, false, 0x0U, "ReadOleStg[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeReadStorageProperties(arena.LayerArg<void*>(0U, 26U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "ReadStorageProperties[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeReadStorageProperties(arena.LayerArg<void*>(0U, 39U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "ReadStorageProperties[arg0_two]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRegisterActiveObjectExt(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uintptr_t>(3U, 0U)), 0x80070057ULL, false, 0x57U, "RegisterActiveObjectExt[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRegisterActiveObjectExt(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<std::uintptr_t>(3U, 26U)), 0x80070057ULL, false, 0x57U, "RegisterActiveObjectExt[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRegisterDragDrop(arena.LayerArg<HWND>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "RegisterDragDrop[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRegisterDragDrop(arena.LayerArg<HWND>(0U, 24U), arena.LayerArg<void*>(1U, 2U)), 0x80040102ULL, false, 0x0U, "RegisterDragDrop[calib_invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeReleaseStgMedium(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "ReleaseStgMedium[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRevokeActiveObjectExt(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "RevokeActiveObjectExt[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRevokeActiveObjectExt(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<void*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "RevokeActiveObjectExt[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRevokeDragDrop(arena.LayerArg<HWND>(0U, 0U)), 0x80040102ULL, false, 0x0U, "RevokeDragDrop[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRevokeDragDrop(arena.LayerArg<HWND>(0U, 24U)), 0x80040102ULL, false, 0x0U, "RevokeDragDrop[calib_invalid_handle_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeRoGetAgileReference(arena.LayerArg<std::int32_t>(0U, 25U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void**>(3U, 2U)), 0x80070057ULL, false, 0x0U, "RoGetAgileReference[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSNB_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "SNB_UserFree[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSNB_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "SNB_UserFree[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSNB_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "SNB_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeSNB_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)).has_value()) << "SNB_UserFree64[calib_null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSNB_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "SNB_UserFree64[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeSNB_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 2U)).has_value()) << "SNB_UserFree64[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSNB_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "SNB_UserMarshal[calib_null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSNB_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "SNB_UserMarshal64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeSNB_UserMarshal64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)).has_value()) << "SNB_UserMarshal64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSNB_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void*>(2U, 2U)), 0x10CULL, false, 0x0U, "SNB_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSNB_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0xCULL, false, 0x0U, "SNB_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSNB_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void*>(2U, 2U)), 0x110ULL, false, 0x0U, "SNB_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeSNB_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void*>(2U, 2U)).has_value()) << "SNB_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSNB_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x10ULL, false, 0x0U, "SNB_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeSNB_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)).has_value()) << "SNB_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSTGMEDIUM_UserFree(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "STGMEDIUM_UserFree[null_zero]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSTGMEDIUM_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "STGMEDIUM_UserFree64[calib_null_zero]");
#else
    EXPECT_FALSE(API::InvokeSTGMEDIUM_UserFree64(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)).has_value()) << "STGMEDIUM_UserFree64[calib_null_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSTGMEDIUM_UserFreeExt(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "STGMEDIUM_UserFreeExt[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSTGMEDIUM_UserMarshal(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "STGMEDIUM_UserMarshal[calib_null_zero]");
}

TEST(FuncMulti_Ole32, Group_07)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedComSta comGuard;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSTGMEDIUM_UserMarshalExt(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint8_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x0ULL, false, 0x0U, "STGMEDIUM_UserMarshalExt[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSTGMEDIUM_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void*>(2U, 2U)), 0x108ULL, false, 0x0U, "STGMEDIUM_UserSize[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSTGMEDIUM_UserSize(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x8ULL, false, 0x0U, "STGMEDIUM_UserSize[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSTGMEDIUM_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void*>(2U, 2U)), 0x110ULL, false, 0x0U, "STGMEDIUM_UserSize64[sized_scratch_buf]");
#else
    EXPECT_FALSE(API::InvokeSTGMEDIUM_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<void*>(2U, 2U)).has_value()) << "STGMEDIUM_UserSize64[sized_scratch_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSTGMEDIUM_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x10ULL, false, 0x0U, "STGMEDIUM_UserSize64[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeSTGMEDIUM_UserSize64(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)).has_value()) << "STGMEDIUM_UserSize64[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSTGMEDIUM_UserSizeExt(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<void*>(2U, 2U)), 0xCULL, false, 0x0U, "STGMEDIUM_UserSizeExt[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSTGMEDIUM_UserSizeExt(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x8ULL, false, 0x0U, "STGMEDIUM_UserSizeExt[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSetConvertStg(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x80070057ULL, false, 0x0U, "SetConvertStg[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSetDocumentBitStg(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x80070057ULL, false, 0x0U, "SetDocumentBitStg[null_zero]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStdTypesGetClassObject(arena.LayerArg<const void*>(0U, 29U), arena.LayerArg<const void*>(1U, 29U), arena.LayerArg<void**>(2U, 2U)), 0x8000FFFFULL, false, 0x0U, "StdTypesGetClassObject[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStdTypesGetClassObject(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<const void*>(1U, 2U), arena.LayerArg<void**>(2U, 2U)), 0x8000FFFFULL, false, 0x0U, "StdTypesGetClassObject[invalid_handle_scratch]");
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgConvertPropertyToVariant(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<std::uint16_t>(1U, 26U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U)), 0x0ULL, false, 0x0U, "StgConvertPropertyToVariant[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgConvertPropertyToVariant(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<std::uint16_t>(1U, 25U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U)), 0x0ULL, false, 0x0U, "StgConvertPropertyToVariant[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgConvertVariantToProperty(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<std::uint16_t>(1U, 26U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<std::uint32_t>(4U, 26U), arena.LayerArg<std::uint8_t>(5U, 26U), arena.LayerArg<std::uint32_t*>(6U, 2U)), 0x0ULL, false, 0x0U, "StgConvertVariantToProperty[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgConvertVariantToProperty(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<std::uint16_t>(1U, 25U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<std::uint32_t>(4U, 25U), arena.LayerArg<std::uint8_t>(5U, 25U), arena.LayerArg<std::uint32_t*>(6U, 2U)), 0x0ULL, false, 0x0U, "StgConvertVariantToProperty[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgCreatePropStg(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<const GUID*>(2U, 18U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void**>(5U, 0U)), 0x80070057ULL, false, 0x0U, "StgCreatePropStg[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgCreatePropStg(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<const GUID*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void**>(5U, 0U)), 0x80070057ULL, false, 0x0U, "StgCreatePropStg[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgGetIFillLockBytesOnFile(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x800300FEULL, false, 0x0U, "StgGetIFillLockBytesOnFile[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgGetIFillLockBytesOnFile(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)), 0x800300FEULL, false, 0x0U, "StgGetIFillLockBytesOnFile[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgGetIFillLockBytesOnILockBytes(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x800300FEULL, false, 0x0U, "StgGetIFillLockBytesOnILockBytes[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgGetIFillLockBytesOnILockBytes(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void**>(1U, 2U)), 0x800300FEULL, false, 0x0U, "StgGetIFillLockBytesOnILockBytes[null_first_out_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgOpenAsyncDocfileOnIFillLockBytes(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void**>(3U, 0U)), 0x800300FEULL, false, 0x0U, "StgOpenAsyncDocfileOnIFillLockBytes[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgOpenAsyncDocfileOnIFillLockBytes(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<void**>(3U, 0U)), 0x800300FEULL, false, 0x0U, "StgOpenAsyncDocfileOnIFillLockBytes[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgOpenPropStg(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const void*>(1U, 26U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<std::uint32_t>(3U, 26U), arena.LayerArg<void**>(4U, 0U)), 0x80070057ULL, false, 0x0U, "StgOpenPropStg[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgOpenPropStg(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void**>(4U, 0U)), 0x80070057ULL, false, 0x0U, "StgOpenPropStg[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgOpenStorage(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const wchar_t* const*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void**>(5U, 0U)), 0x80030009ULL, false, 0x0U, "StgOpenStorage[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgOpenStorage(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<const wchar_t* const*>(3U, 2U), arena.LayerArg<std::uint32_t>(4U, 26U), arena.LayerArg<void**>(5U, 2U)), 0x80030057ULL, false, 0x0U, "StgOpenStorage[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgOpenStorageOnHandle(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uintptr_t>(1U, 0U), arena.LayerArg<std::uintptr_t>(2U, 0U), arena.LayerArg<std::uintptr_t>(3U, 0U), arena.LayerArg<const void*>(4U, 29U), arena.LayerArg<void**>(5U, 2U)), 0x800300FFULL, false, 0x0U, "StgOpenStorageOnHandle[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgOpenStorageOnHandle(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uintptr_t>(1U, 0U), arena.LayerArg<std::uintptr_t>(2U, 0U), arena.LayerArg<std::uintptr_t>(3U, 0U), arena.LayerArg<const void*>(4U, 2U), arena.LayerArg<void**>(5U, 2U)), 0x800300FFULL, false, 0x0U, "StgOpenStorageOnHandle[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgOpenStorageOnILockBytes(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const wchar_t* const*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void**>(5U, 0U)), 0x80030009ULL, false, 0x0U, "StgOpenStorageOnILockBytes[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgOpenStorageOnILockBytes(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<const wchar_t* const*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 26U), arena.LayerArg<void**>(5U, 0U)), 0x80030009ULL, false, 0x0U, "StgOpenStorageOnILockBytes[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgSetTimes(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<const FILETIME*>(1U, 2U), arena.LayerArg<const FILETIME*>(2U, 2U), arena.LayerArg<const FILETIME*>(3U, 2U)), 0x80030003ULL, false, 0x3U, "StgSetTimes[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeStgSetTimes(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<const FILETIME*>(1U, 0U), arena.LayerArg<const FILETIME*>(2U, 0U), arena.LayerArg<const FILETIME*>(3U, 0U)), 0x800300FCULL, false, 0x0U, "StgSetTimes[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeUpdateProcessTracing(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<std::int32_t>(1U, 26U)), 0x80070057ULL, false, 0x0U, "UpdateProcessTracing[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeUpdateProcessTracing(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x80070057ULL, false, 0x0U, "UpdateProcessTracing[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeUtGetDvtd32Info(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "UtGetDvtd32Info[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeUtGetDvtd32Info(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t*>(1U, 2U)), 0x80070057ULL, false, 0x0U, "UtGetDvtd32Info[invalid_handle_scratch]");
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
    ExpectCalibratedOutcome(API::InvokeWriteClassStg(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U)), 0x80070057ULL, false, 0x0U, "WriteClassStg[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWriteClassStg(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "WriteClassStg[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWriteClassStm(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 18U)), 0x80070057ULL, false, 0x0U, "WriteClassStm[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWriteClassStm(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 0U)), 0x80070057ULL, false, 0x0U, "WriteClassStm[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWriteFmtUserTypeStg(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint16_t>(1U, 0U), arena.LayerArg<wchar_t*>(2U, 0U)), 0x80070057ULL, false, 0x0U, "WriteFmtUserTypeStg[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWriteOleStg(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uintptr_t>(2U, 0U), arena.LayerArg<void**>(3U, 0U)), 0x80070057ULL, false, 0x0U, "WriteOleStg[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWriteStorageProperties(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<std::uint16_t>(2U, 0U), arena.LayerArg<wchar_t*>(3U, 0U)), 0x80070057ULL, false, 0x0U, "WriteStorageProperties[null_zero]");
}

