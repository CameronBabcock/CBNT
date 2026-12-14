/// @file Func_Cap3_DbgHelp.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `dbghelp.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/DbgHelpExports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::DbgHelp;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_DbgHelp, Group_01)
{
    RaiiBank bank;
    // dbghelp!Ordinal_1101
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1101(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_1101[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1101(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U)), 0x0ULL, false, 0x6U, "Ordinal_1101[invalid_handle_scratch]");
    // dbghelp!Ordinal_1102
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1102(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_1102[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1102(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U)), 0x0ULL, false, 0x6U, "Ordinal_1102[invalid_handle_scratch]");
    // dbghelp!Ordinal_1103
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1103(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x57U, "Ordinal_1103[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1103(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uint64_t>(0ULL), bank.SizedStruct<void*>(2U, 32U), bank.SizedStruct<std::uint32_t*>(3U, 32U), bank.SizedStruct<void*>(4U, 32U)), 0x0ULL, false, 0x57U, "Ordinal_1103[calib_typed_sized32]");
    // dbghelp!Ordinal_1104
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1104(bank.Scratch<void*>(0U), bank.SizedStruct<const std::uint16_t*>(1U, 256U), bank.SizedStruct<const std::uint16_t*>(2U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<std::int32_t*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x57U, "Ordinal_1104[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1104(bank.Scratch<void*>(0U), bank.Scratch<const std::uint16_t*>(1U), bank.Scratch<const std::uint16_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<std::int32_t*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x57U, "Ordinal_1104[invalid_handle_scratch]");
    // dbghelp!Ordinal_1105
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1105(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x57U, "Ordinal_1105[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1105(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x57U, "Ordinal_1105[calib_typed_sized32]");
    // dbghelp!Ordinal_1106
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1106(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x57U, "Ordinal_1106[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1106(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x57U, "Ordinal_1106[calib_typed_sized32]");
    // dbghelp!Ordinal_1107
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1107(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "Ordinal_1107[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1107(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uint64_t>(0ULL), bank.SizedStruct<void*>(2U, 32U), bank.SizedStruct<std::uint32_t*>(3U, 32U), bank.SizedStruct<void*>(4U, 32U)), 0x0ULL, false, 0x6U, "Ordinal_1107[calib_typed_sized32]");
    // dbghelp!Ordinal_1108
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1108(FromBits<void*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "Ordinal_1108[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1108(bank.Scratch<void*>(0U), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<std::int32_t*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x6U, "Ordinal_1108[invalid_handle_scratch]");
    // dbghelp!Ordinal_1109
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1109(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "Ordinal_1109[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1109(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x6U, "Ordinal_1109[calib_typed_sized32]");
    // dbghelp!Ordinal_1110
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1110(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "Ordinal_1110[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1110(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x6U, "Ordinal_1110[calib_typed_sized32]");
    // dbghelp!Ordinal_1115
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1115(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), FromBits<std::uint64_t>(1ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x6U, "Ordinal_1115[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1115(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint64_t>(0ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x6U, "Ordinal_1115[invalid_handle_scratch]");
    // dbghelp!Ordinal_1116
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1116(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), FromBits<std::uint64_t>(1ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x57U, "Ordinal_1116[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1116(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint64_t>(0ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x57U, "Ordinal_1116[invalid_handle_scratch]");
    // dbghelp!Ordinal_1117
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1117(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_1117[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1117(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x6U, "Ordinal_1117[invalid_handle_scratch]");
    // dbghelp!Ordinal_1118
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1118(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_1118[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1118(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x6U, "Ordinal_1118[invalid_handle_scratch]");
    // dbghelp!Ordinal_1119
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1119(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x6U, "Ordinal_1119[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1119(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(3U)), 0x0ULL, false, 0x6U, "Ordinal_1119[invalid_handle_scratch]");
    // dbghelp!Ordinal_1120
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1120(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), InvalidHandle<std::uint64_t>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_1120[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1120(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), InvalidHandle<std::uint64_t>(), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "Ordinal_1120[invalid_handle_scratch]");
    // dbghelp!DbgHelpCreateUserDump
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDbgHelpCreateUserDump(FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DbgHelpCreateUserDump[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDbgHelpCreateUserDump(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "DbgHelpCreateUserDump[invalid_handle_scratch]");
    // dbghelp!DbgHelpCreateUserDumpW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDbgHelpCreateUserDumpW(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DbgHelpCreateUserDumpW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDbgHelpCreateUserDumpW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "DbgHelpCreateUserDumpW[invalid_handle_scratch]");
    // dbghelp!EnumDirTree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDirTree(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x12U, "EnumDirTree[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDirTree(InvalidHandle<HANDLE>(), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x12U, "EnumDirTree[sized_scratch_buf]");
    // dbghelp!EnumDirTreeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDirTreeW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x12U, "EnumDirTreeW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDirTreeW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x12U, "EnumDirTreeW[sized_scratch_buf]");
    // dbghelp!EnumerateLoadedModules
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateLoadedModules(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0xC000000BU, "EnumerateLoadedModules[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateLoadedModules(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0xC000000BU, "EnumerateLoadedModules[invalid_handle_scratch]");
    // dbghelp!EnumerateLoadedModules64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateLoadedModules64(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0xC000000BU, "EnumerateLoadedModules64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateLoadedModules64(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0xC000000BU, "EnumerateLoadedModules64[invalid_handle_scratch]");
    // dbghelp!EnumerateLoadedModulesEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateLoadedModulesEx(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0xC000000BU, "EnumerateLoadedModulesEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateLoadedModulesEx(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0xC000000BU, "EnumerateLoadedModulesEx[invalid_handle_scratch]");
    // dbghelp!EnumerateLoadedModulesExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateLoadedModulesExW(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0xC000000BU, "EnumerateLoadedModulesExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateLoadedModulesExW(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0xC000000BU, "EnumerateLoadedModulesExW[invalid_handle_scratch]");
    // dbghelp!EnumerateLoadedModulesW64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateLoadedModulesW64(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0xC000000BU, "EnumerateLoadedModulesW64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateLoadedModulesW64(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0xC000000BU, "EnumerateLoadedModulesW64[invalid_handle_scratch]");
}

TEST(Func_Cap3_DbgHelp, Group_02)
{
    RaiiBank bank;
    // dbghelp!FindDebugInfoFileEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindDebugInfoFileEx(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x2U, "FindDebugInfoFileEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindDebugInfoFileEx(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "FindDebugInfoFileEx[invalid_handle_scratch]");
    // dbghelp!FindDebugInfoFileExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindDebugInfoFileExW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "FindDebugInfoFileExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindDebugInfoFileExW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "FindDebugInfoFileExW[invalid_handle_scratch]");
    // dbghelp!FindExecutableImage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindExecutableImage(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL)), 0x0ULL, false, 0x6U, "FindExecutableImage[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindExecutableImage(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(2U)), 0x0ULL, false, 0x57U, "FindExecutableImage[invalid_handle_scratch]");
    // dbghelp!FindExecutableImageEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindExecutableImageEx(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "FindExecutableImageEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindExecutableImageEx(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x57U, "FindExecutableImageEx[invalid_handle_scratch]");
    // dbghelp!FindExecutableImageExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindExecutableImageExW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "FindExecutableImageExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindExecutableImageExW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x57U, "FindExecutableImageExW[invalid_handle_scratch]");
    // dbghelp!FindFileInPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindFileInPath(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL)), 0x0ULL, false, 0x2U, "FindFileInPath[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindFileInPath(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(7U)), 0x0ULL, false, 0x57U, "FindFileInPath[invalid_handle_scratch]");
    // dbghelp!FindFileInSearchPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindFileInSearchPath(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL)), 0x0ULL, false, 0x2U, "FindFileInSearchPath[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindFileInSearchPath(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(6U)), 0x0ULL, false, 0x57U, "FindFileInSearchPath[invalid_handle_scratch]");
    // dbghelp!GetTimestampForLoadedLibrary
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTimestampForLoadedLibrary(bank.LiveModule<HMODULE>()), 0x0ULL, false, 0x490U, "GetTimestampForLoadedLibrary[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTimestampForLoadedLibrary(InvalidHandle<HMODULE>()), 0x0ULL, false, 0x1E7U, "GetTimestampForLoadedLibrary[calib_invalid_handle_zero]");
    // dbghelp!ImageDirectoryEntryToData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImageDirectoryEntryToData(FromBits<void*>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "ImageDirectoryEntryToData[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImageDirectoryEntryToData(bank.Scratch<void*>(0U), FromBits<std::uint8_t>(0ULL), FromBits<std::uint16_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0xC1U, "ImageDirectoryEntryToData[calib_scratch_cap_256]");
    // dbghelp!ImageDirectoryEntryToDataEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImageDirectoryEntryToDataEx(FromBits<void*>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<IMAGE_SECTION_HEADER**>(0ULL)), 0x0ULL, false, 0x6U, "ImageDirectoryEntryToDataEx[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImageDirectoryEntryToDataEx(bank.Scratch<void*>(0U), FromBits<std::uint8_t>(0ULL), FromBits<std::uint16_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.Scratch<IMAGE_SECTION_HEADER**>(4U)), 0x0ULL, false, 0xC1U, "ImageDirectoryEntryToDataEx[calib_scratch_cap_256]");
    // dbghelp!ImageRvaToSection
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImageRvaToSection(bank.Scratch<IMAGE_NT_HEADERS*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "ImageRvaToSection[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImageRvaToSection(FromBits<IMAGE_NT_HEADERS*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "ImageRvaToSection[calib_null_zero]");
    // dbghelp!ImageRvaToVa
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImageRvaToVa(bank.Scratch<IMAGE_NT_HEADERS*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<IMAGE_SECTION_HEADER**>(3U)), 0x0ULL, false, 0x0U, "ImageRvaToVa[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImageRvaToVa(FromBits<IMAGE_NT_HEADERS*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<IMAGE_SECTION_HEADER**>(0ULL)), 0x0ULL, false, 0x57U, "ImageRvaToVa[calib_null_zero]");
    // dbghelp!MakeSureDirectoryPathExists
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMakeSureDirectoryPathExists(FromPtr<const char*>(kSampleAnsi)), 0x1ULL, false, 0x0U, "MakeSureDirectoryPathExists[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMakeSureDirectoryPathExists(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x57U, "MakeSureDirectoryPathExists[invalid_handle_scratch]");
    // dbghelp!MiniDumpReadDumpStream
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMiniDumpReadDumpStream(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes)), 0x0ULL, false, 0xDU, "MiniDumpReadDumpStream[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMiniDumpReadDumpStream(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0xDU, "MiniDumpReadDumpStream[alt_flags_1]");
    // dbghelp!RangeMapAddPeImageSections
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRangeMapAddPeImageSections(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0xC1U, "RangeMapAddPeImageSections[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRangeMapAddPeImageSections(InvalidHandle<void*>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0xC1U, "RangeMapAddPeImageSections[calib_invalid_handle_scratch]");
    // dbghelp!RemoveInvalidModuleList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveInvalidModuleList(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "RemoveInvalidModuleList[null_zero]");
    // dbghelp!ReportSymbolLoadSummary
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReportSymbolLoadSummary(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "ReportSymbolLoadSummary[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReportSymbolLoadSummary(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "ReportSymbolLoadSummary[invalid_handle_scratch]");
    // dbghelp!SearchTreeForFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSearchTreeForFile(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL)), 0x0ULL, false, 0x12U, "SearchTreeForFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSearchTreeForFile(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(2U)), 0x0ULL, false, 0x12U, "SearchTreeForFile[sized_scratch_buf]");
    // dbghelp!SearchTreeForFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSearchTreeForFileW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x12U, "SearchTreeForFileW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSearchTreeForFileW(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t*>(2U)), 0x0ULL, false, 0x12U, "SearchTreeForFileW[sized_scratch_buf]");
    // dbghelp!SetCheckUserInterruptShared
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCheckUserInterruptShared(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "SetCheckUserInterruptShared[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCheckUserInterruptShared(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "SetCheckUserInterruptShared[null_zero]");
    // dbghelp!StackWalk
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStackWalk(FromBits<std::uint32_t>(1ULL), InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U)), 0x0ULL, false, 0x0U, "StackWalk[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStackWalk(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U)), 0x0ULL, false, 0x0U, "StackWalk[alt_flags_invalid]");
    // dbghelp!StackWalk2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStackWalk2(FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "StackWalk2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStackWalk2(FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "StackWalk2[invalid_handle_scratch]");
    // dbghelp!StackWalkEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStackWalkEx(FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "StackWalkEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStackWalkEx(FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "StackWalkEx[invalid_handle_scratch]");
    // dbghelp!SymAddSourceStream
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymAddSourceStream(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x6U, "SymAddSourceStream[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymAddSourceStream(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint8_t*>(3U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x6U, "SymAddSourceStream[invalid_handle_scratch]");
    // dbghelp!SymAddSourceStreamA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymAddSourceStreamA(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x6U, "SymAddSourceStreamA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymAddSourceStreamA(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint8_t*>(3U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x6U, "SymAddSourceStreamA[invalid_handle_scratch]");
}

TEST(Func_Cap3_DbgHelp, Group_03)
{
    RaiiBank bank;
    // dbghelp!SymAddSourceStreamW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymAddSourceStreamW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x6U, "SymAddSourceStreamW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymAddSourceStreamW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint8_t*>(3U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x6U, "SymAddSourceStreamW[invalid_handle_scratch]");
    // dbghelp!SymAddSymbol
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymAddSymbol(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymAddSymbol[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymAddSymbol(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymAddSymbol[invalid_handle_scratch]");
    // dbghelp!SymAddSymbolW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymAddSymbolW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymAddSymbolW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymAddSymbolW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymAddSymbolW[invalid_handle_scratch]");
    // dbghelp!SymAddrIncludeInlineTrace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymAddrIncludeInlineTrace(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(1ULL)), 0x0ULL, false, 0x0U, "SymAddrIncludeInlineTrace[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymAddrIncludeInlineTrace(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x0U, "SymAddrIncludeInlineTrace[invalid_handle_scratch]");
    // dbghelp!SymCompareInlineTrace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymCompareInlineTrace(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint64_t>(1ULL)), 0x0ULL, false, 0x0U, "SymCompareInlineTrace[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymCompareInlineTrace(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x0U, "SymCompareInlineTrace[invalid_handle_scratch]");
    // dbghelp!SymDeleteSymbol
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymDeleteSymbol(FromBits<HANDLE>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymDeleteSymbol[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymDeleteSymbol(FromBits<HANDLE>(0ULL), FromBits<std::uint64_t>(1ULL), FromBits<const char*>(0ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "SymDeleteSymbol[null_ptr_flag1]");
    // dbghelp!SymDeleteSymbolW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymDeleteSymbolW(FromBits<HANDLE>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymDeleteSymbolW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymDeleteSymbolW(FromBits<HANDLE>(0ULL), FromBits<std::uint64_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "SymDeleteSymbolW[null_ptr_flag1]");
    // dbghelp!SymEnumLines
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumLines(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumLines[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumLines(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x6U, "SymEnumLines[invalid_handle_scratch]");
    // dbghelp!SymEnumLinesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumLinesW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumLinesW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumLinesW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x6U, "SymEnumLinesW[invalid_handle_scratch]");
    // dbghelp!SymEnumSourceFileTokens
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSourceFileTokens(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SymEnumSourceFileTokens[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSourceFileTokens(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x57U, "SymEnumSourceFileTokens[invalid_handle_scratch]");
    // dbghelp!SymEnumSourceFiles
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSourceFiles(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SymEnumSourceFiles[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSourceFiles(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "SymEnumSourceFiles[invalid_handle_scratch]");
    // dbghelp!SymEnumSourceFilesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSourceFilesW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SymEnumSourceFilesW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSourceFilesW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "SymEnumSourceFilesW[invalid_handle_scratch]");
    // dbghelp!SymEnumSourceLines
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSourceLines(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumSourceLines[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSourceLines(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U)), 0x0ULL, false, 0x6U, "SymEnumSourceLines[invalid_handle_scratch]");
    // dbghelp!SymEnumSourceLinesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSourceLinesW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumSourceLinesW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSourceLinesW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U)), 0x0ULL, false, 0x6U, "SymEnumSourceLinesW[invalid_handle_scratch]");
    // dbghelp!SymEnumSym
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSym(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumSym[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSym(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymEnumSym[invalid_handle_scratch]");
    // dbghelp!SymEnumSymbols
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSymbols(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumSymbols[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSymbols(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "SymEnumSymbols[invalid_handle_scratch]");
    // dbghelp!SymEnumSymbolsEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSymbolsEx(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumSymbolsEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSymbolsEx(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymEnumSymbolsEx[invalid_handle_scratch]");
    // dbghelp!SymEnumSymbolsExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSymbolsExW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumSymbolsExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSymbolsExW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymEnumSymbolsExW[invalid_handle_scratch]");
    // dbghelp!SymEnumSymbolsForAddr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSymbolsForAddr(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SymEnumSymbolsForAddr[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSymbolsForAddr(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymEnumSymbolsForAddr[invalid_handle_scratch]");
    // dbghelp!SymEnumSymbolsForAddrW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSymbolsForAddrW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SymEnumSymbolsForAddrW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSymbolsForAddrW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymEnumSymbolsForAddrW[invalid_handle_scratch]");
    // dbghelp!SymEnumSymbolsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSymbolsW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumSymbolsW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumSymbolsW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "SymEnumSymbolsW[invalid_handle_scratch]");
    // dbghelp!SymEnumTypes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumTypes(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumTypes[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumTypes(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymEnumTypes[invalid_handle_scratch]");
    // dbghelp!SymEnumTypesByName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumTypesByName(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumTypesByName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumTypesByName(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "SymEnumTypesByName[invalid_handle_scratch]");
    // dbghelp!SymEnumTypesByNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumTypesByNameW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumTypesByNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumTypesByNameW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "SymEnumTypesByNameW[invalid_handle_scratch]");
    // dbghelp!SymEnumTypesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumTypesW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumTypesW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumTypesW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymEnumTypesW[invalid_handle_scratch]");
}

TEST(Func_Cap3_DbgHelp, Group_04)
{
    RaiiBank bank;
    // dbghelp!SymEnumerateModules
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumerateModules(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymEnumerateModules[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumerateModules(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "SymEnumerateModules[invalid_handle_scratch]");
    // dbghelp!SymEnumerateModules64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumerateModules64(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymEnumerateModules64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumerateModules64(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "SymEnumerateModules64[invalid_handle_scratch]");
    // dbghelp!SymEnumerateModulesW64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumerateModulesW64(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymEnumerateModulesW64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumerateModulesW64(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "SymEnumerateModulesW64[invalid_handle_scratch]");
    // dbghelp!SymEnumerateSymbols
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumerateSymbols(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumerateSymbols[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumerateSymbols(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymEnumerateSymbols[invalid_handle_scratch]");
    // dbghelp!SymEnumerateSymbols64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumerateSymbols64(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumerateSymbols64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumerateSymbols64(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymEnumerateSymbols64[invalid_handle_scratch]");
    // dbghelp!SymEnumerateSymbolsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumerateSymbolsW(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumerateSymbolsW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumerateSymbolsW(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymEnumerateSymbolsW[invalid_handle_scratch]");
    // dbghelp!SymEnumerateSymbolsW64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumerateSymbolsW64(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SymEnumerateSymbolsW64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymEnumerateSymbolsW64(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymEnumerateSymbolsW64[invalid_handle_scratch]");
    // dbghelp!SymFindDebugInfoFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFindDebugInfoFile(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymFindDebugInfoFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFindDebugInfoFile(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "SymFindDebugInfoFile[invalid_handle_scratch]");
    // dbghelp!SymFindDebugInfoFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFindDebugInfoFileW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymFindDebugInfoFileW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFindDebugInfoFileW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "SymFindDebugInfoFileW[invalid_handle_scratch]");
    // dbghelp!SymFindExecutableImage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFindExecutableImage(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymFindExecutableImage[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFindExecutableImage(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "SymFindExecutableImage[invalid_handle_scratch]");
    // dbghelp!SymFindExecutableImageW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFindExecutableImageW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymFindExecutableImageW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFindExecutableImageW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "SymFindExecutableImageW[invalid_handle_scratch]");
    // dbghelp!SymFindFileInPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFindFileInPath(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x2U, "SymFindFileInPath[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFindFileInPath(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U)), 0x0ULL, false, 0x57U, "SymFindFileInPath[invalid_handle_scratch]");
    // dbghelp!SymFindFileInPathW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFindFileInPathW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U)), 0x0ULL, false, 0x2U, "SymFindFileInPathW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFindFileInPathW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U)), 0x0ULL, false, 0x57U, "SymFindFileInPathW[invalid_handle_scratch]");
    // dbghelp!SymFromAddr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromAddr(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SymFromAddr[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromAddr(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<std::uint64_t*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x57U, "SymFromAddr[invalid_handle_scratch]");
    // dbghelp!SymFromAddrW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromAddrW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SymFromAddrW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromAddrW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<std::uint64_t*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x57U, "SymFromAddrW[invalid_handle_scratch]");
    // dbghelp!SymFromIndex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromIndex(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymFromIndex[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromIndex(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymFromIndex[invalid_handle_scratch]");
    // dbghelp!SymFromIndexW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromIndexW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymFromIndexW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromIndexW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymFromIndexW[invalid_handle_scratch]");
    // dbghelp!SymFromInlineContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromInlineContext(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SymFromInlineContext[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromInlineContext(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint64_t*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x57U, "SymFromInlineContext[invalid_handle_scratch]");
    // dbghelp!SymFromInlineContextW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromInlineContextW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SymFromInlineContextW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromInlineContextW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint64_t*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x57U, "SymFromInlineContextW[invalid_handle_scratch]");
    // dbghelp!SymFromToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromToken(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymFromToken[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromToken(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymFromToken[invalid_handle_scratch]");
    // dbghelp!SymFromTokenW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromTokenW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymFromTokenW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFromTokenW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymFromTokenW[invalid_handle_scratch]");
    // dbghelp!SymFunctionTableAccess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFunctionTableAccess(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "SymFunctionTableAccess[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFunctionTableAccess(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymFunctionTableAccess[invalid_handle_scratch]");
    // dbghelp!SymFunctionTableAccess64AccessRoutines
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFunctionTableAccess64AccessRoutines(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymFunctionTableAccess64AccessRoutines[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymFunctionTableAccess64AccessRoutines(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymFunctionTableAccess64AccessRoutines[invalid_handle_scratch]");
    // dbghelp!SymGetDiaSession
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetDiaSession(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(0ULL), bank.Scratch<void**>(2U)), 0x0ULL, false, 0x80070057U, "SymGetDiaSession[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetDiaSession(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uint64_t>(0ULL), bank.SizedStruct<void**>(2U, 32U)), 0x0ULL, false, 0x80070057U, "SymGetDiaSession[calib_typed_sized32]");
    // dbghelp!SymGetDiaSource
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetDiaSource(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(0ULL), bank.Scratch<void**>(2U)), 0x0ULL, false, 0x80070057U, "SymGetDiaSource[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetDiaSource(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uint64_t>(0ULL), bank.SizedStruct<void**>(2U, 32U)), 0x0ULL, false, 0x80070057U, "SymGetDiaSource[calib_typed_sized32]");
}

TEST(Func_Cap3_DbgHelp, Group_05)
{
    RaiiBank bank;
    // dbghelp!SymGetExtendedOption
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetExtendedOption(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "SymGetExtendedOption[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetExtendedOption(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SymGetExtendedOption[calib_null_zero]");
    // dbghelp!SymGetFileLineOffsets64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetFileLineOffsets64(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "SymGetFileLineOffsets64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetFileLineOffsets64(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint64_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "SymGetFileLineOffsets64[invalid_handle_scratch]");
    // dbghelp!SymGetHomeDirectoryW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetHomeDirectoryW(FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x57U, "SymGetHomeDirectoryW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetHomeDirectoryW(FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x7AU, "SymGetHomeDirectoryW[calib_scratch_zero_len]");
    // dbghelp!SymGetLineFromAddr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromAddr(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymGetLineFromAddr[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromAddr(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymGetLineFromAddr[invalid_handle_scratch]");
    // dbghelp!SymGetLineFromAddr64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromAddr64(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymGetLineFromAddr64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromAddr64(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymGetLineFromAddr64[invalid_handle_scratch]");
    // dbghelp!SymGetLineFromAddrEx
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromAddrEx(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymGetLineFromAddrEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromAddrEx(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "SymGetLineFromAddrEx[invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveSymGetLineFromAddrEx(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // dbghelp!SymGetLineFromAddrW64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromAddrW64(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0xC0000005U, "SymGetLineFromAddrW64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromAddrW64(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x57U, "SymGetLineFromAddrW64[invalid_handle_scratch]");
    // dbghelp!SymGetLineFromInlineContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromInlineContext(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymGetLineFromInlineContext[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromInlineContext(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x6U, "SymGetLineFromInlineContext[invalid_handle_scratch]");
    // dbghelp!SymGetLineFromInlineContextW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromInlineContextW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0xC0000005U, "SymGetLineFromInlineContextW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromInlineContextW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x57U, "SymGetLineFromInlineContextW[invalid_handle_scratch]");
    // dbghelp!SymGetLineFromName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromName(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x6U, "SymGetLineFromName[invalid_handle_scratch]");
    // dbghelp!SymGetLineFromName64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromName64(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymGetLineFromName64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromName64(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x6U, "SymGetLineFromName64[invalid_handle_scratch]");
    // dbghelp!SymGetLineFromNameEx
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromNameEx(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymGetLineFromNameEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromNameEx(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<std::int32_t*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x6U, "SymGetLineFromNameEx[invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveSymGetLineFromNameEx(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // dbghelp!SymGetLineFromNameW64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromNameW64(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0xC0000005U, "SymGetLineFromNameW64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineFromNameW64(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x57U, "SymGetLineFromNameW64[invalid_handle_scratch]");
    // dbghelp!SymGetLineNext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineNext(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetLineNext[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineNext(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetLineNext[invalid_handle_scratch]");
    // dbghelp!SymGetLineNext64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineNext64(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetLineNext64[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineNext64(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetLineNext64[invalid_handle_scratch]");
    // dbghelp!SymGetLineNextEx
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineNextEx(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "SymGetLineNextEx[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineNextEx(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "SymGetLineNextEx[invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveSymGetLineNextEx(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // dbghelp!SymGetLineNextW64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineNextW64(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0xC0000005U, "SymGetLineNextW64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLineNextW64(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "SymGetLineNextW64[invalid_handle_scratch]");
    // dbghelp!SymGetLinePrev
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLinePrev(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetLinePrev[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLinePrev(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetLinePrev[invalid_handle_scratch]");
    // dbghelp!SymGetLinePrev64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLinePrev64(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetLinePrev64[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLinePrev64(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetLinePrev64[invalid_handle_scratch]");
    // dbghelp!SymGetLinePrevEx
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLinePrevEx(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "SymGetLinePrevEx[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLinePrevEx(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "SymGetLinePrevEx[invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveSymGetLinePrevEx(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // dbghelp!SymGetLinePrevW64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLinePrevW64(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0xC0000005U, "SymGetLinePrevW64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetLinePrevW64(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "SymGetLinePrevW64[invalid_handle_scratch]");
    // dbghelp!SymGetModuleBase
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetModuleBase(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "SymGetModuleBase[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetModuleBase(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymGetModuleBase[invalid_handle_scratch]");
    // dbghelp!SymGetModuleInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetModuleInfo(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SymGetModuleInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetModuleInfo(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SymGetModuleInfo[alt_flags_invalid]");
    // dbghelp!SymGetModuleInfo64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetModuleInfo64(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(1ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "SymGetModuleInfo64[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetModuleInfo64(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "SymGetModuleInfo64[alt_flags_invalid]");
    // dbghelp!SymGetModuleInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetModuleInfoW(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x57U, "SymGetModuleInfoW[invalid_handle_scratch]");
}

TEST(Func_Cap3_DbgHelp, Group_06)
{
    RaiiBank bank;
    // dbghelp!SymGetModuleInfoW64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetModuleInfoW64(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0xC0000005U, "SymGetModuleInfoW64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetModuleInfoW64(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x57U, "SymGetModuleInfoW64[invalid_handle_scratch]");
    // dbghelp!SymGetOmapBlockBase
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetOmapBlockBase(FromBits<void*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x6U, "SymGetOmapBlockBase[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetOmapBlockBase(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(0ULL), bank.Scratch<std::uint64_t*>(2U)), 0x0ULL, false, 0x6U, "SymGetOmapBlockBase[calib_typed_scratch]");
    // dbghelp!SymGetOmaps
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetOmaps(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x57U, "SymGetOmaps[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetOmaps(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<std::uint64_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<std::uint64_t*>(5U)), 0x0ULL, false, 0x6U, "SymGetOmaps[invalid_handle_scratch]");
    // dbghelp!SymGetScope
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetScope(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymGetScope[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetScope(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymGetScope[invalid_handle_scratch]");
    // dbghelp!SymGetScopeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetScopeW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymGetScopeW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetScopeW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymGetScopeW[invalid_handle_scratch]");
    // dbghelp!SymGetSearchPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSearchPath(InvalidHandle<HANDLE>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x8U, "SymGetSearchPath[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSearchPath(InvalidHandle<HANDLE>(), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x8U, "SymGetSearchPath[invalid_handle_scratch]");
    // dbghelp!SymGetSearchPathW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSearchPathW(InvalidHandle<HANDLE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymGetSearchPathW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSearchPathW(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymGetSearchPathW[invalid_handle_scratch]");
    // dbghelp!SymGetSourceFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFile(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymGetSourceFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFile(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymGetSourceFile[invalid_handle_scratch]");
    // dbghelp!SymGetSourceFileChecksum
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileChecksum(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, false, 0x6U, "SymGetSourceFileChecksum[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileChecksum(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, false, 0x57U, "SymGetSourceFileChecksum[invalid_handle_scratch]");
    // dbghelp!SymGetSourceFileChecksumW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileChecksumW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, false, 0x6U, "SymGetSourceFileChecksumW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileChecksumW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, false, 0x57U, "SymGetSourceFileChecksumW[invalid_handle_scratch]");
    // dbghelp!SymGetSourceFileFromToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileFromToken(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymGetSourceFileFromToken[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileFromToken(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymGetSourceFileFromToken[invalid_handle_scratch]");
    // dbghelp!SymGetSourceFileFromTokenByTokenName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileFromTokenByTokenName(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymGetSourceFileFromTokenByTokenName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileFromTokenByTokenName(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymGetSourceFileFromTokenByTokenName[invalid_handle_scratch]");
    // dbghelp!SymGetSourceFileFromTokenByTokenNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileFromTokenByTokenNameW(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymGetSourceFileFromTokenByTokenNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileFromTokenByTokenNameW(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymGetSourceFileFromTokenByTokenNameW[invalid_handle_scratch]");
    // dbghelp!SymGetSourceFileFromTokenW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileFromTokenW(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymGetSourceFileFromTokenW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileFromTokenW(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymGetSourceFileFromTokenW[invalid_handle_scratch]");
    // dbghelp!SymGetSourceFileToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileToken(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<void**>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x6U, "SymGetSourceFileToken[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileToken(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void**>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x57U, "SymGetSourceFileToken[invalid_handle_scratch]");
    // dbghelp!SymGetSourceFileTokenByTokenName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileTokenByTokenName(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<void**>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, false, 0x6U, "SymGetSourceFileTokenByTokenName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileTokenByTokenName(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void**>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, false, 0x57U, "SymGetSourceFileTokenByTokenName[invalid_handle_scratch]");
    // dbghelp!SymGetSourceFileTokenByTokenNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileTokenByTokenNameW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<void**>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, false, 0x6U, "SymGetSourceFileTokenByTokenNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileTokenByTokenNameW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void**>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, false, 0x57U, "SymGetSourceFileTokenByTokenNameW[invalid_handle_scratch]");
    // dbghelp!SymGetSourceFileTokenW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileTokenW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void**>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x6U, "SymGetSourceFileTokenW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileTokenW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void**>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x57U, "SymGetSourceFileTokenW[invalid_handle_scratch]");
    // dbghelp!SymGetSourceFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymGetSourceFileW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceFileW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymGetSourceFileW[invalid_handle_scratch]");
    // dbghelp!SymGetSourceVarFromToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceVarFromToken(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymGetSourceVarFromToken[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceVarFromToken(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymGetSourceVarFromToken[invalid_handle_scratch]");
    // dbghelp!SymGetSourceVarFromTokenW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceVarFromTokenW(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymGetSourceVarFromTokenW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSourceVarFromTokenW(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymGetSourceVarFromTokenW[invalid_handle_scratch]");
    // dbghelp!SymGetSymFromAddr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymFromAddr(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymGetSymFromAddr[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymFromAddr(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymGetSymFromAddr[invalid_handle_scratch]");
    // dbghelp!SymGetSymFromAddr64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymFromAddr64(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymGetSymFromAddr64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymFromAddr64(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<std::uint64_t*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymGetSymFromAddr64[invalid_handle_scratch]");
    // dbghelp!SymGetSymFromName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymFromName(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymGetSymFromName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymFromName(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "SymGetSymFromName[invalid_handle_scratch]");
    // dbghelp!SymGetSymFromName64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymFromName64(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymGetSymFromName64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymFromName64(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "SymGetSymFromName64[invalid_handle_scratch]");
}

TEST(Func_Cap3_DbgHelp, Group_07)
{
    RaiiBank bank;
    // dbghelp!SymGetSymNext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymNext(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetSymNext[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymNext(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetSymNext[invalid_handle_scratch]");
    // dbghelp!SymGetSymNext64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymNext64(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetSymNext64[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymNext64(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetSymNext64[invalid_handle_scratch]");
    // dbghelp!SymGetSymPrev
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymPrev(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetSymPrev[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymPrev(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetSymPrev[invalid_handle_scratch]");
    // dbghelp!SymGetSymPrev64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymPrev64(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetSymPrev64[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymPrev64(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymGetSymPrev64[invalid_handle_scratch]");
    // dbghelp!SymGetSymbolFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymbolFile(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x8U, "SymGetSymbolFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymbolFile(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(4U), FromBits<std::size_t>(0ULL), bank.Scratch<char*>(6U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x8U, "SymGetSymbolFile[invalid_handle_scratch]");
    // dbghelp!SymGetSymbolFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymbolFileW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x2U, "SymGetSymbolFileW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetSymbolFileW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(4U), FromBits<std::size_t>(0ULL), bank.Scratch<wchar_t*>(6U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x57U, "SymGetSymbolFileW[invalid_handle_scratch]");
    // dbghelp!SymGetTypeFromName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetTypeFromName(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymGetTypeFromName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetTypeFromName(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymGetTypeFromName[invalid_handle_scratch]");
    // dbghelp!SymGetTypeFromNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetTypeFromNameW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymGetTypeFromNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetTypeFromNameW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "SymGetTypeFromNameW[invalid_handle_scratch]");
    // dbghelp!SymGetTypeInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetTypeInfo(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x80070057U, "SymGetTypeInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetTypeInfo(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x80070057U, "SymGetTypeInfo[invalid_handle_scratch]");
    // dbghelp!SymGetTypeInfoEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetTypeInfoEx(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x80070057U, "SymGetTypeInfoEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetTypeInfoEx(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x80070057U, "SymGetTypeInfoEx[invalid_handle_scratch]");
    // dbghelp!SymGetUnwindInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetUnwindInfo(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "SymGetUnwindInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymGetUnwindInfo(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "SymGetUnwindInfo[invalid_handle_scratch]");
    // dbghelp!SymLoadModule
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymLoadModule(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymLoadModule[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymLoadModule(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymLoadModule[invalid_handle_scratch]");
    // dbghelp!SymLoadModule64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymLoadModule64(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymLoadModule64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymLoadModule64(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymLoadModule64[invalid_handle_scratch]");
    // dbghelp!SymLoadModuleEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymLoadModuleEx(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymLoadModuleEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymLoadModuleEx(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymLoadModuleEx[invalid_handle_scratch]");
    // dbghelp!SymLoadModuleExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymLoadModuleExW(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymLoadModuleExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymLoadModuleExW(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymLoadModuleExW[invalid_handle_scratch]");
    // dbghelp!SymMatchStringA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymMatchStringA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "SymMatchStringA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymMatchStringA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymMatchStringA[calib_null_zero]");
    // dbghelp!SymNext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymNext(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "SymNext[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymNext(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymNext[invalid_handle_scratch]");
    // dbghelp!SymNextW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymNextW(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymNextW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymNextW(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymNextW[invalid_handle_scratch]");
    // dbghelp!SymPrev
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymPrev(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "SymPrev[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymPrev(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymPrev[invalid_handle_scratch]");
    // dbghelp!SymPrevW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymPrevW(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymPrevW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymPrevW(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "SymPrevW[invalid_handle_scratch]");
    // dbghelp!SymQueryInlineTrace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymQueryInlineTrace(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "SymQueryInlineTrace[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymQueryInlineTrace(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(0ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<std::uint32_t*>(6U)), 0x0ULL, false, 0x0U, "SymQueryInlineTrace[invalid_handle_scratch]");
    // dbghelp!SymRefreshModuleList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymRefreshModuleList(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "SymRefreshModuleList[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymRefreshModuleList(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "SymRefreshModuleList[null_zero]");
    // dbghelp!SymRegisterCallback
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymRegisterCallback(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SymRegisterCallback[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymRegisterCallback(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x57U, "SymRegisterCallback[invalid_handle_scratch]");
    // dbghelp!SymRegisterCallbackW64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymRegisterCallbackW64(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x57U, "SymRegisterCallbackW64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymRegisterCallbackW64(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x57U, "SymRegisterCallbackW64[invalid_handle_scratch]");
    // dbghelp!SymRegisterFunctionEntryCallback
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymRegisterFunctionEntryCallback(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SymRegisterFunctionEntryCallback[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymRegisterFunctionEntryCallback(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x57U, "SymRegisterFunctionEntryCallback[invalid_handle_scratch]");
}

TEST(Func_Cap3_DbgHelp, Group_08)
{
    RaiiBank bank;
    // dbghelp!SymRegisterGetSourcePathPartCallback
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymRegisterGetSourcePathPartCallback(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "SymRegisterGetSourcePathPartCallback[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymRegisterGetSourcePathPartCallback(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x1ACU, "SymRegisterGetSourcePathPartCallback[null_zero]");
    // dbghelp!SymRegisterSourceFileUrlListCallback
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymRegisterSourceFileUrlListCallback(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "SymRegisterSourceFileUrlListCallback[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymRegisterSourceFileUrlListCallback(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "SymRegisterSourceFileUrlListCallback[null_zero]");
    // dbghelp!SymSearch
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSearch(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymSearch[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSearch(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymSearch[invalid_handle_scratch]");
    // dbghelp!SymSearchW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSearchW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymSearchW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSearchW(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymSearchW[invalid_handle_scratch]");
    // dbghelp!SymSetContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetContext(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SymSetContext[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetContext(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "SymSetContext[invalid_handle_scratch]");
    // dbghelp!SymSetDiaSession
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetDiaSession(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(1ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x80070057U, "SymSetDiaSession[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetDiaSession(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x80070057U, "SymSetDiaSession[invalid_handle_scratch]");
    // dbghelp!SymSetExtendedOption
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetExtendedOption(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "SymSetExtendedOption[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetExtendedOption(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SymSetExtendedOption[null_zero]");
    // dbghelp!SymSetHomeDirectory
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSymSetHomeDirectory(FromBits<HANDLE>(0ULL), FromBits<const char*>(0ULL)), { 0x0ULL, 0x10000ULL }, "SymSetHomeDirectory[null_zero]");
    // dbghelp!SymSetScopeFromAddr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetScopeFromAddr(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(1ULL)), 0x0ULL, false, 0x6U, "SymSetScopeFromAddr[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetScopeFromAddr(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x6U, "SymSetScopeFromAddr[invalid_handle_scratch]");
    // dbghelp!SymSetScopeFromIndex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetScopeFromIndex(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "SymSetScopeFromIndex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetScopeFromIndex(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymSetScopeFromIndex[invalid_handle_scratch]");
    // dbghelp!SymSetScopeFromInlineContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetScopeFromInlineContext(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "SymSetScopeFromInlineContext[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetScopeFromInlineContext(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymSetScopeFromInlineContext[invalid_handle_scratch]");
    // dbghelp!SymSetSearchPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetSearchPath(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x6U, "SymSetSearchPath[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetSearchPath(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x6U, "SymSetSearchPath[invalid_handle_scratch]");
    // dbghelp!SymSetSearchPathW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetSearchPathW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x6U, "SymSetSearchPathW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSetSearchPathW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x6U, "SymSetSearchPathW[invalid_handle_scratch]");
    // dbghelp!SymSrvDeltaName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvDeltaName(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x5U, "SymSrvDeltaName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvDeltaName(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x57U, "SymSrvDeltaName[invalid_handle_scratch]");
    // dbghelp!SymSrvDeltaNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvDeltaNameW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x5U, "SymSrvDeltaNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvDeltaNameW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x57U, "SymSrvDeltaNameW[invalid_handle_scratch]");
    // dbghelp!SymSrvGetFileIndexInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetFileIndexInfo(FromPtr<const char*>(kNonexistentAnsi), bank.SizedStruct<void*>(1U, 256U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymSrvGetFileIndexInfo[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetFileIndexInfo(FromPtr<const char*>(kNonexistentAnsi), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymSrvGetFileIndexInfo[calib_typed_sized32]");
    // dbghelp!SymSrvGetFileIndexInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetFileIndexInfoW(FromPtr<const wchar_t*>(kNonexistentWide), bank.SizedStruct<void*>(1U, 256U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymSrvGetFileIndexInfoW[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetFileIndexInfoW(FromPtr<const wchar_t*>(kNonexistentWide), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymSrvGetFileIndexInfoW[calib_typed_sized32]");
    // dbghelp!SymSrvGetFileIndexString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetFileIndexString(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "SymSrvGetFileIndexString[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetFileIndexString(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(3U), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymSrvGetFileIndexString[invalid_handle_scratch]");
    // dbghelp!SymSrvGetFileIndexStringW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetFileIndexStringW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymSrvGetFileIndexStringW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetFileIndexStringW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(3U), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymSrvGetFileIndexStringW[invalid_handle_scratch]");
    // dbghelp!SymSrvGetFileIndexes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetFileIndexes(FromPtr<const char*>(kSampleAnsi), InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymSrvGetFileIndexes[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetFileIndexes(FromPtr<const char*>(kEmptyAnsi), InvalidGuidPtr<GUID*>(), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymSrvGetFileIndexes[invalid_handle_scratch]");
    // dbghelp!SymSrvGetFileIndexesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetFileIndexesW(FromPtr<const wchar_t*>(kSampleWide), InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymSrvGetFileIndexesW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetFileIndexesW(FromPtr<const wchar_t*>(kEmptyWide), InvalidGuidPtr<GUID*>(), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymSrvGetFileIndexesW[invalid_handle_scratch]");
    // dbghelp!SymSrvGetSupplement
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetSupplement(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "SymSrvGetSupplement[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetSupplement(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x57U, "SymSrvGetSupplement[invalid_handle_scratch]");
    // dbghelp!SymSrvGetSupplementW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetSupplementW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "SymSrvGetSupplementW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvGetSupplementW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x57U, "SymSrvGetSupplementW[invalid_handle_scratch]");
    // dbghelp!SymSrvIsStore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvIsStore(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "SymSrvIsStore[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvIsStore(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x57U, "SymSrvIsStore[invalid_handle_scratch]");
    // dbghelp!SymSrvIsStoreW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvIsStoreW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "SymSrvIsStoreW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvIsStoreW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x57U, "SymSrvIsStoreW[invalid_handle_scratch]");
}

TEST(Func_Cap3_DbgHelp, Group_09)
{
    RaiiBank bank;
    // dbghelp!SymSrvStoreFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvStoreFile(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "SymSrvStoreFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvStoreFile(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymSrvStoreFile[invalid_handle_scratch]");
    // dbghelp!SymSrvStoreFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvStoreFileW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "SymSrvStoreFileW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvStoreFileW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymSrvStoreFileW[invalid_handle_scratch]");
    // dbghelp!SymSrvStoreSupplement
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvStoreSupplement(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SymSrvStoreSupplement[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvStoreSupplement(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymSrvStoreSupplement[invalid_handle_scratch]");
    // dbghelp!SymSrvStoreSupplementW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvStoreSupplementW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SymSrvStoreSupplementW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymSrvStoreSupplementW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SymSrvStoreSupplementW[invalid_handle_scratch]");
    // dbghelp!SymUnDName64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymUnDName64(FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0xC0000005U, "SymUnDName64[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymUnDName64(bank.Scratch<void*>(0U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "SymUnDName64[calib_typed_alpha_cap256]");
    // dbghelp!SymUnloadModule
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymUnloadModule(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SymUnloadModule[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSymUnloadModule(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "SymUnloadModule[null_ptr_flag1]");
    // dbghelp!UnDecorateSymbolNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnDecorateSymbolNameW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "UnDecorateSymbolNameW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnDecorateSymbolNameW(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x8U, "UnDecorateSymbolNameW[calib_null_zero]");
    // dbghelp!dh
    bank.ResetError();
    ExpectExactOutcome(API::Invokedh(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "dh[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokedh(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "dh[alt_flags_invalid]");
    // dbghelp!fptr
    bank.ResetError();
    ExpectExactOutcome(API::Invokefptr(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "fptr[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokefptr(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "fptr[invalid_handle_scratch]");
    // dbghelp!stack_force_ebp
    bank.ResetError();
    ExpectExactOutcome(API::Invokestack_force_ebp(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "stack_force_ebp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokestack_force_ebp(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kAlphaAnsi)), 0x0ULL, false, 0x0U, "stack_force_ebp[sized_scratch_buf]");
}
