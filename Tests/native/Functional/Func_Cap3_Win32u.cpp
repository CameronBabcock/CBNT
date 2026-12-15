/// @file Func_Cap3_Win32u.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `win32u.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Native/WindowsNative.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace NT = CbNt::Native;
using namespace CbNt::Native;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

#if defined(_M_AMD64)

TEST(Func_Cap3_Win32u, Group_01)
{
    RaiiBank bank;
    // win32u!NtBindCompositionSurface
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtBindCompositionSurface(InvalidHandle<NtHandle>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtBindCompositionSurface[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtBindCompositionSurface(FromBits<NtHandle>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtBindCompositionSurface[null_zero]");
    // win32u!NtCompositionSetDropTarget
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCompositionSetDropTarget(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtCompositionSetDropTarget[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCompositionSetDropTarget(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "NtCompositionSetDropTarget[null_first_out_scratch]");
    // win32u!NtCreateCompositionSurfaceHandle
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateCompositionSurfaceHandle(FromBits<ObjectAttributes*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtCreateCompositionSurfaceHandle[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateCompositionSurfaceHandle(FromBits<ObjectAttributes*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtCreateCompositionSurfaceHandle[null_ptr_flag1]");
    // win32u!NtDCompositionCreateBufferCollection
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDCompositionCreateBufferCollection(FromBits<std::uint32_t>(0ULL), FromBits<const NtHandle*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle*>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "NtDCompositionCreateBufferCollection[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDCompositionCreateBufferCollection(FromBits<std::uint32_t>(1ULL), FromBits<const NtHandle*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle*>(0ULL), FromBits<ULongPtr>(1ULL)), 0xC000000DULL, false, 0x0U, "NtDCompositionCreateBufferCollection[null_ptr_flag1]");
    // win32u!NtDCompositionCreateChannel
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDCompositionCreateChannel(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtDCompositionCreateChannel[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDCompositionCreateChannel(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "NtDCompositionCreateChannel[null_first_out_scratch]");
    // win32u!NtDCompositionCreateConnection
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDCompositionCreateConnection(FromBits<std::uint32_t>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtDCompositionCreateConnection[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDCompositionCreateConnection(FromBits<std::uint32_t>(1ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtDCompositionCreateConnection[null_ptr_flag1]");
    // win32u!NtDCompositionCreateSharedResourceHandle
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDCompositionCreateSharedResourceHandle(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtDCompositionCreateSharedResourceHandle[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDCompositionCreateSharedResourceHandle(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtDCompositionCreateSharedResourceHandle[null_ptr_flag1]");
    // win32u!NtDCompositionGetFrameLegacyTokens
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDCompositionGetFrameLegacyTokens(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "NtDCompositionGetFrameLegacyTokens[invalid_handle_scratch]");
    // win32u!NtDCompositionGetStatistics
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDCompositionGetStatistics(FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x0U, "NtDCompositionGetStatistics[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDCompositionGetStatistics(FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtDCompositionGetStatistics[null_zero]");
    // win32u!NtDCompositionGetTargetStatistics
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDCompositionGetTargetStatistics(FromBits<ULongPtr>(0ULL), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "NtDCompositionGetTargetStatistics[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDCompositionGetTargetStatistics(FromBits<ULongPtr>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "NtDCompositionGetTargetStatistics[invalid_handle_scratch]");
    // win32u!NtDCompositionRegisterThumbnailVisual
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDCompositionRegisterThumbnailVisual(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<const void*>(0ULL), FromBits<NtHandle>(0ULL)), 0xC000000DULL, false, 0x0U, "NtDCompositionRegisterThumbnailVisual[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDCompositionRegisterThumbnailVisual(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<const void*>(0ULL), FromBits<NtHandle>(0ULL)), 0xC000000DULL, false, 0x0U, "NtDCompositionRegisterThumbnailVisual[null_ptr_flag1]");
    // win32u!NtFlipObjectAddContent
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectAddContent(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectAddContent[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectAddContent(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectAddContent[null_ptr_flag1]");
    // win32u!NtFlipObjectAddPoolBuffer
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectAddPoolBuffer(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<LUID*>(0ULL), FromBits<SizeT>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectAddPoolBuffer[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectAddPoolBuffer(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<LUID*>(0ULL), FromBits<SizeT>(1ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectAddPoolBuffer[null_ptr_flag1]");
    // win32u!NtFlipObjectConsumerAdjustUsageReference
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectConsumerAdjustUsageReference(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectConsumerAdjustUsageReference[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectConsumerAdjustUsageReference(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(1ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectConsumerAdjustUsageReference[null_ptr_flag1]");
    // win32u!NtFlipObjectConsumerBeginProcessPresent
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectConsumerBeginProcessPresent(InvalidHandle<NtHandle>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectConsumerBeginProcessPresent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectConsumerBeginProcessPresent(FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectConsumerBeginProcessPresent[null_zero]");
    // win32u!NtFlipObjectConsumerQueryBufferInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectConsumerQueryBufferInfo(InvalidHandle<NtHandle>(), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectConsumerQueryBufferInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectConsumerQueryBufferInfo(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectConsumerQueryBufferInfo[null_zero]");
    // win32u!NtFlipObjectDisconnectEndpoint
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectDisconnectEndpoint(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectDisconnectEndpoint[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectDisconnectEndpoint(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectDisconnectEndpoint[null_ptr_flag1]");
    // win32u!NtFlipObjectEnablePresentStatisticsType
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectEnablePresentStatisticsType(FromBits<NtHandle>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint8_t>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectEnablePresentStatisticsType[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectEnablePresentStatisticsType(FromBits<NtHandle>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<std::uint8_t>(1ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectEnablePresentStatisticsType[null_ptr_flag1]");
    // win32u!NtFlipObjectOpen
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectOpen(FromBits<NtHandle>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectOpen[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectOpen(FromBits<NtHandle>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectOpen[null_ptr_flag1]");
    // win32u!NtFlipObjectQueryBufferAvailableEvent
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectQueryBufferAvailableEvent(InvalidHandle<NtHandle>(), FromBits<const void*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectQueryBufferAvailableEvent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectQueryBufferAvailableEvent(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectQueryBufferAvailableEvent[null_zero]");
    // win32u!NtFlipObjectQueryEndpointConnected
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectQueryEndpointConnected(InvalidHandle<NtHandle>(), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectQueryEndpointConnected[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectQueryEndpointConnected(FromBits<NtHandle>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectQueryEndpointConnected[null_zero]");
    // win32u!NtFlipObjectQueryLostEvent
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectQueryLostEvent(FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectQueryLostEvent[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectQueryLostEvent(FromBits<NtHandle>(1ULL), FromBits<NtHandle>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectQueryLostEvent[arg0_one]");
    // win32u!NtFlipObjectQueryNextMessageToProducer
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectQueryNextMessageToProducer(InvalidHandle<NtHandle>(), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectQueryNextMessageToProducer[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectQueryNextMessageToProducer(FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectQueryNextMessageToProducer[null_zero]");
    // win32u!NtFlipObjectReadNextMessageToProducer
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectReadNextMessageToProducer(InvalidHandle<NtHandle>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectReadNextMessageToProducer[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectReadNextMessageToProducer(FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectReadNextMessageToProducer[null_zero]");
    // win32u!NtFlipObjectSetContent
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectSetContent(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectSetContent[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFlipObjectSetContent(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtFlipObjectSetContent[null_ptr_flag1]");
}

TEST(Func_Cap3_Win32u, Group_02)
{
    RaiiBank bank;
    // win32u!NtGdiAbortDoc
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiAbortDoc(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAbortDoc[null_zero]");
    // win32u!NtGdiAbortPath
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiAbortPath(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAbortPath[null_zero]");
    // win32u!NtGdiAddEmbFontToDC
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiAddEmbFontToDC(FromBits<HDC>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAddEmbFontToDC[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiAddEmbFontToDC(FromBits<HDC>(0ULL), bank.Scratch<std::uint64_t*>(1U)), 0x0ULL, false, 0x0U, "NtGdiAddEmbFontToDC[null_first_out_scratch]");
    // win32u!NtGdiAddFontMemResourceEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiAddFontMemResourceEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAddFontMemResourceEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiAddFontMemResourceEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAddFontMemResourceEx[null_ptr_flag1]");
    // win32u!NtGdiAddFontResourceW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiAddFontResourceW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAddFontResourceW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiAddFontResourceW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAddFontResourceW[null_ptr_flag1]");
    // win32u!NtGdiAddRemoteFontToDC
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiAddRemoteFontToDC(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAddRemoteFontToDC[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiAddRemoteFontToDC(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAddRemoteFontToDC[null_ptr_flag1]");
    // win32u!NtGdiAddRemoteMMInstanceToDC
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiAddRemoteMMInstanceToDC(FromBits<HDC>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAddRemoteMMInstanceToDC[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiAddRemoteMMInstanceToDC(FromBits<HDC>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiAddRemoteMMInstanceToDC[null_ptr_flag1]");
    // win32u!NtGdiArcInternal
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiArcInternal(FromBits<std::uint32_t>(0ULL), InvalidHandle<HDC>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiArcInternal[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiArcInternal(FromBits<std::uint32_t>(0ULL), FromBits<HDC>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiArcInternal[null_zero]");
    // win32u!NtGdiBRUSHOBJ_DeleteRbrush
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiBRUSHOBJ_DeleteRbrush(FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_DeleteRbrush[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiBRUSHOBJ_DeleteRbrush(FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_DeleteRbrush[null_ptr_flag1]");
    // win32u!NtGdiBRUSHOBJ_hGetColorTransform
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiBRUSHOBJ_hGetColorTransform(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_hGetColorTransform[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiBRUSHOBJ_hGetColorTransform(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_hGetColorTransform[null_zero]");
    // win32u!NtGdiBRUSHOBJ_pvAllocRbrush
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiBRUSHOBJ_pvAllocRbrush(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_pvAllocRbrush[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiBRUSHOBJ_pvAllocRbrush(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_pvAllocRbrush[null_ptr_flag1]");
    // win32u!NtGdiBRUSHOBJ_pvGetRbrush
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiBRUSHOBJ_pvGetRbrush(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_pvGetRbrush[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiBRUSHOBJ_pvGetRbrush(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_pvGetRbrush[null_zero]");
    // win32u!NtGdiBRUSHOBJ_ulGetBrushColor
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiBRUSHOBJ_ulGetBrushColor(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_ulGetBrushColor[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiBRUSHOBJ_ulGetBrushColor(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_ulGetBrushColor[null_zero]");
    // win32u!NtGdiBeginGdiRendering
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiBeginGdiRendering(FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiBeginGdiRendering[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiBeginGdiRendering(FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiBeginGdiRendering[alt_flags_invalid]");
    // win32u!NtGdiBitBlt
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiBitBlt(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), InvalidHandle<HDC>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiBitBlt[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiBitBlt(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<HDC>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiBitBlt[null_zero]");
    // win32u!NtGdiCLIPOBJ_bEnum
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCLIPOBJ_bEnum(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "NtGdiCLIPOBJ_bEnum[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCLIPOBJ_bEnum(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "NtGdiCLIPOBJ_bEnum[invalid_handle_scratch]");
    // win32u!NtGdiCLIPOBJ_ppoGetPath
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCLIPOBJ_ppoGetPath(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiCLIPOBJ_ppoGetPath[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCLIPOBJ_ppoGetPath(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCLIPOBJ_ppoGetPath[null_zero]");
    // win32u!NtGdiChangeGhostFont
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiChangeGhostFont(FromBits<ULongPtr>(0ULL), FromBits<std::int32_t>(256ULL)), 0x0ULL, false, 0x0U, "NtGdiChangeGhostFont[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiChangeGhostFont(FromBits<ULongPtr>(1ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiChangeGhostFont[alt_flags_1]");
    // win32u!NtGdiCheckBitmapBits
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCheckBitmapBits(bank.LiveDc<HDC>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCheckBitmapBits[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCheckBitmapBits(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U)), 0x0ULL, false, 0x0U, "NtGdiCheckBitmapBits[invalid_handle_scratch]");
    // win32u!NtGdiClearBitmapAttributes
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiClearBitmapAttributes(FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiClearBitmapAttributes[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiClearBitmapAttributes(FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiClearBitmapAttributes[alt_flags_invalid]");
    // win32u!NtGdiClearBrushAttributes
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiClearBrushAttributes(InvalidHandle<HBRUSH>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiClearBrushAttributes[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiClearBrushAttributes(InvalidHandle<HBRUSH>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiClearBrushAttributes[invalid_handle_scratch]");
    // win32u!NtGdiCloseFigure
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCloseFigure(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCloseFigure[null_zero]");
    // win32u!NtGdiColorCorrectPalette
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiColorCorrectPalette(bank.LiveDc<HDC>(), InvalidHandle<HPALETTE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiColorCorrectPalette[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiColorCorrectPalette(InvalidHandle<HDC>(), InvalidHandle<HPALETTE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiColorCorrectPalette[invalid_handle_scratch]");
    // win32u!NtGdiConvertMetafileRect
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiConvertMetafileRect(bank.LiveDc<HDC>(), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiConvertMetafileRect[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiConvertMetafileRect(InvalidHandle<HDC>(), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiConvertMetafileRect[invalid_handle_scratch]");
    // win32u!NtGdiCreateBitmapFromDxSurface
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateBitmapFromDxSurface(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateBitmapFromDxSurface[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateBitmapFromDxSurface(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateBitmapFromDxSurface[null_ptr_flag1]");
}

TEST(Func_Cap3_Win32u, Group_03)
{
    RaiiBank bank;
    // win32u!NtGdiCreateBitmapFromDxSurface2
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateBitmapFromDxSurface2(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateBitmapFromDxSurface2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateBitmapFromDxSurface2(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateBitmapFromDxSurface2[null_ptr_flag1]");
    // win32u!NtGdiCreateColorSpace
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateColorSpace(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateColorSpace[null_zero]");
    // win32u!NtGdiCreateColorTransform
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateColorTransform(FromBits<HDC>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateColorTransform[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateColorTransform(FromBits<HDC>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateColorTransform[null_ptr_flag1]");
    // win32u!NtGdiCreateDIBBrush
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateDIBBrush(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SizeT>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateDIBBrush[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateDIBBrush(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<SizeT>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateDIBBrush[null_ptr_flag1]");
    // win32u!NtGdiCreateDIBSection
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateDIBSection(FromBits<HDC>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateDIBSection[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateDIBSection(FromBits<HDC>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateDIBSection[null_ptr_flag1]");
    // win32u!NtGdiCreateDIBitmapInternal
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateDIBitmapInternal(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateDIBitmapInternal[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateDIBitmapInternal(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0x7FFFFFFFULL), FromBits<std::int32_t>(0x7FFFFFFFULL), FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateDIBitmapInternal[null_ptr_invalid_flag]");
    // win32u!NtGdiCreateHatchBrushInternal
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateHatchBrushInternal(FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiCreateHatchBrushInternal[null_ptr_invalid_flag]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateHatchBrushInternal(FromBits<ULongPtr>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<ULongPtr>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "NtGdiCreateHatchBrushInternal[null_ptr_neg42]");
    // win32u!NtGdiCreatePaletteInternal
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreatePaletteInternal(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreatePaletteInternal[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreatePaletteInternal(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiCreatePaletteInternal[null_ptr_flag1]");
    // win32u!NtGdiCreatePatternBrushInternal
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreatePatternBrushInternal(FromBits<HBITMAP>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreatePatternBrushInternal[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreatePatternBrushInternal(FromBits<HBITMAP>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiCreatePatternBrushInternal[null_ptr_flag1]");
    // win32u!NtGdiCreateServerMetaFile
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateServerMetaFile(FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateServerMetaFile[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateServerMetaFile(FromBits<ULongPtr>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateServerMetaFile[null_ptr_flag1]");
    // win32u!NtGdiCreateSessionMappedDIBSection
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateSessionMappedDIBSection(FromBits<HDC>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateSessionMappedDIBSection[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiCreateSessionMappedDIBSection(FromBits<HDC>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateSessionMappedDIBSection[null_ptr_flag1]");
    // win32u!NtGdiDdCreateFullscreenSprite
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDdCreateFullscreenSprite(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<HDC*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtGdiDdCreateFullscreenSprite[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDdCreateFullscreenSprite(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<HDC*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtGdiDdCreateFullscreenSprite[null_ptr_flag1]");
    // win32u!NtGdiDdNotifyFullscreenSpriteUpdate
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDdNotifyFullscreenSpriteUpdate(FromBits<HDC>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtGdiDdNotifyFullscreenSpriteUpdate[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDdNotifyFullscreenSpriteUpdate(FromBits<HDC>(0ULL), bank.Scratch<void*>(1U)), 0xC000000DULL, false, 0x0U, "NtGdiDdNotifyFullscreenSpriteUpdate[null_first_out_scratch]");
    // win32u!NtGdiDeleteColorSpace
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDeleteColorSpace(FromBits<HCOLORSPACE>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDeleteColorSpace[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDeleteColorSpace(FromBits<HCOLORSPACE>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDeleteColorSpace[null_ptr_flag1]");
    // win32u!NtGdiDeleteColorTransform
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDeleteColorTransform(FromBits<HDC>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDeleteColorTransform[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDeleteColorTransform(FromBits<HDC>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiDeleteColorTransform[null_first_out_scratch]");
    // win32u!NtGdiDescribePixelFormat
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDescribePixelFormat(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDescribePixelFormat[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDescribePixelFormat(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtGdiDescribePixelFormat[invalid_handle_scratch]");
    // win32u!NtGdiDoBanding
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDoBanding(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<POINT*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDoBanding[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDoBanding(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), bank.Scratch<POINT*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtGdiDoBanding[invalid_handle_scratch]");
    // win32u!NtGdiDoPalette
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDoPalette(InvalidHandle<HPALETTE>(), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), bank.OutLen<void*>(3U, 256ULL), FromBits<std::uint32_t>(0ULL), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDoPalette[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDoPalette(InvalidHandle<HPALETTE>(), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), bank.OutLen<void*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDoPalette[invalid_handle_scratch]");
    // win32u!NtGdiDrawEscape
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDrawEscape(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SampleAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "NtGdiDrawEscape[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDrawEscape(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.EmptyAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "NtGdiDrawEscape[invalid_handle_scratch]");
    // win32u!NtGdiDrawStream
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDrawStream(bank.LiveDc<HDC>(), FromBits<SizeT>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDrawStream[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiDrawStream(InvalidHandle<HDC>(), FromBits<SizeT>(0ULL), bank.Scratch<const void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiDrawStream[invalid_handle_scratch]");
    // win32u!NtGdiEndDoc
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEndDoc(bank.LiveDc<HDC>()), 0x0ULL, false, 0x0U, "NtGdiEndDoc[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEndDoc(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiEndDoc[invalid_handle_scratch]");
    // win32u!NtGdiEndGdiRendering
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEndGdiRendering(FromBits<std::uint32_t>(1ULL), FromBits<ULongPtr>(1ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEndGdiRendering[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEndGdiRendering(FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEndGdiRendering[invalid_handle_scratch]");
    // win32u!NtGdiEndPage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEndPage(bank.LiveDc<HDC>()), 0x0ULL, false, 0x0U, "NtGdiEndPage[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEndPage(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiEndPage[invalid_handle_scratch]");
    // win32u!NtGdiEngAlphaBlend
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngAlphaBlend(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<RECT*>(0ULL), FromBits<RECT*>(0ULL), bank.OutLen<void*>(6U, 0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngAlphaBlend[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngAlphaBlend(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<RECT*>(4U), bank.Scratch<RECT*>(5U), bank.OutLen<void*>(6U, 0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngAlphaBlend[invalid_handle_scratch]");
    // win32u!NtGdiEngAssociateSurface
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngAssociateSurface(InvalidHandle<NtHandle>(), InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngAssociateSurface[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngAssociateSurface(InvalidHandle<NtHandle>(), InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngAssociateSurface[invalid_handle_scratch]");
}

TEST(Func_Cap3_Win32u, Group_04)
{
    RaiiBank bank;
    // win32u!NtGdiEngBitBlt
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngBitBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<RECT*>(5U), bank.Scratch<POINT*>(6U), bank.Scratch<POINT*>(7U), bank.Scratch<void*>(8U), bank.Scratch<POINT*>(9U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngBitBlt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngBitBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<RECT*>(5U), bank.Scratch<POINT*>(6U), bank.Scratch<POINT*>(7U), bank.Scratch<void*>(8U), bank.Scratch<POINT*>(9U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngBitBlt[invalid_handle_scratch]");
    // win32u!NtGdiEngComputeGlyphSet
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngComputeGlyphSet(FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngComputeGlyphSet[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngComputeGlyphSet(FromBits<std::int32_t>(0x7FFFFFFFULL), FromBits<std::int32_t>(0x7FFFFFFFULL), FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiEngComputeGlyphSet[alt_flags_invalid]");
    // win32u!NtGdiEngCreatePalette
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngCreatePalette(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngCreatePalette[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngCreatePalette(FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiEngCreatePalette[null_ptr_invalid_flag]");
    // win32u!NtGdiEngDeletePalette
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngDeletePalette(FromBits<HPALETTE>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngDeletePalette[null_zero]");
    // win32u!NtGdiEngEraseSurface
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngEraseSurface(bank.Scratch<void*>(0U), bank.Scratch<RECT*>(1U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngEraseSurface[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngEraseSurface(bank.Scratch<void*>(0U), bank.Scratch<RECT*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngEraseSurface[invalid_handle_scratch]");
    // win32u!NtGdiEngLineTo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngLineTo(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), bank.Scratch<RECT*>(7U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngLineTo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngLineTo(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<RECT*>(7U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngLineTo[invalid_handle_scratch]");
    // win32u!NtGdiEngMarkBandingSurface
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngMarkBandingSurface(InvalidHandle<NtHandle>()), 0x0ULL, false, 0x0U, "NtGdiEngMarkBandingSurface[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngMarkBandingSurface(FromBits<NtHandle>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngMarkBandingSurface[null_zero]");
    // win32u!NtGdiEngPaint
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngPaint(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<POINT*>(3U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngPaint[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngPaint(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<POINT*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngPaint[invalid_handle_scratch]");
    // win32u!NtGdiEngPlgBlt
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngPlgBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<POINT*>(6U), bank.Scratch<void*>(7U), bank.Scratch<RECT*>(8U), bank.Scratch<POINT*>(9U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngPlgBlt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngPlgBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<POINT*>(6U), bank.Scratch<void*>(7U), bank.Scratch<RECT*>(8U), bank.Scratch<POINT*>(9U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngPlgBlt[invalid_handle_scratch]");
    // win32u!NtGdiEngStretchBlt
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngStretchBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<POINT*>(6U), bank.Scratch<RECT*>(7U), bank.Scratch<RECT*>(8U), bank.Scratch<POINT*>(9U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngStretchBlt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngStretchBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<POINT*>(6U), bank.Scratch<RECT*>(7U), bank.Scratch<RECT*>(8U), bank.Scratch<POINT*>(9U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngStretchBlt[invalid_handle_scratch]");
    // win32u!NtGdiEngStretchBltROP
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngStretchBltROP(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<POINT*>(6U), bank.Scratch<RECT*>(7U), bank.Scratch<RECT*>(8U), bank.Scratch<POINT*>(9U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(11U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngStretchBltROP[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngStretchBltROP(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<POINT*>(6U), bank.Scratch<RECT*>(7U), bank.Scratch<RECT*>(8U), bank.Scratch<POINT*>(9U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(11U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngStretchBltROP[invalid_handle_scratch]");
    // win32u!NtGdiEngStrokePath
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngStrokePath(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<POINT*>(5U), bank.Scratch<void*>(6U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngStrokePath[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngStrokePath(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<POINT*>(5U), bank.Scratch<void*>(6U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngStrokePath[invalid_handle_scratch]");
    // win32u!NtGdiEngTextOut
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngTextOut(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<RECT*>(4U), bank.Scratch<RECT*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<POINT*>(8U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngTextOut[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngTextOut(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<RECT*>(4U), bank.Scratch<RECT*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<POINT*>(8U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngTextOut[invalid_handle_scratch]");
    // win32u!NtGdiEngTransparentBlt
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngTransparentBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<RECT*>(4U), bank.Scratch<RECT*>(5U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngTransparentBlt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngTransparentBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<RECT*>(4U), bank.Scratch<RECT*>(5U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngTransparentBlt[invalid_handle_scratch]");
    // win32u!NtGdiEngUnlockSurface
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngUnlockSurface(bank.Scratch<void*>(0U)), 0xC000000DULL, false, 0x0U, "NtGdiEngUnlockSurface[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEngUnlockSurface(FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtGdiEngUnlockSurface[null_zero]");
    // win32u!NtGdiEnsureDpiDepDefaultGuiFontForPlateau
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEnsureDpiDepDefaultGuiFontForPlateau(bank.SizedStruct<const void*>(0U, 256U)), 0x0ULL, false, 0x0U, "NtGdiEnsureDpiDepDefaultGuiFontForPlateau[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEnsureDpiDepDefaultGuiFontForPlateau(bank.Scratch<const void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiEnsureDpiDepDefaultGuiFontForPlateau[invalid_handle_scratch]");
    // win32u!NtGdiEnumFonts
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEnumFonts(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SampleWideBuf<const wchar_t*>(), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEnumFonts[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEnumFonts(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.EmptyWideBuf<const wchar_t*>(), bank.Scratch<const void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U)), 0x0ULL, false, 0x0U, "NtGdiEnumFonts[invalid_handle_scratch]");
    // win32u!NtGdiEnumObjects
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEnumObjects(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<LongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEnumObjects[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEnumObjects(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<LongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEnumObjects[invalid_handle_scratch]");
    // win32u!NtGdiEudcLoadUnloadLink
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEudcLoadUnloadLink(FromBits<const wchar_t*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEudcLoadUnloadLink[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiEudcLoadUnloadLink(FromBits<const wchar_t*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEudcLoadUnloadLink[null_ptr_flag1]");
    // win32u!NtGdiExcludeClipRect
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiExcludeClipRect(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiExcludeClipRect[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiExcludeClipRect(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiExcludeClipRect[null_zero]");
    // win32u!NtGdiExtCreatePen
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiExtCreatePen(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<HBITMAP>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiExtCreatePen[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiExtCreatePen(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<HBITMAP>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiExtCreatePen[null_ptr_flag1]");
    // win32u!NtGdiExtCreateRegion
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiExtCreateRegion(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiExtCreateRegion[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiExtCreateRegion(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiExtCreateRegion[null_ptr_flag1]");
    // win32u!NtGdiExtEscape
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiExtEscape(bank.LiveDc<HDC>(), FromBits<const void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiExtEscape[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiExtEscape(InvalidHandle<HDC>(), bank.Scratch<const void*>(1U), FromBits<SizeT>(0ULL), bank.Scratch<const void*>(3U), FromBits<SizeT>(0ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiExtEscape[invalid_handle_scratch]");
    // win32u!NtGdiExtGetObjectW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiExtGetObjectW(bank.LiveBitmap<HBITMAP>(), FromBits<SizeT>(0ULL), FromBits<void*>(0ULL)), 0x20ULL, false, 0x0U, "NtGdiExtGetObjectW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiExtGetObjectW(InvalidHandle<HBITMAP>(), FromBits<SizeT>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiExtGetObjectW[invalid_handle_scratch]");
    // win32u!NtGdiFONTOBJ_cGetAllGlyphHandles
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFONTOBJ_cGetAllGlyphHandles(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_cGetAllGlyphHandles[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFONTOBJ_cGetAllGlyphHandles(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_cGetAllGlyphHandles[null_zero]");
}

TEST(Func_Cap3_Win32u, Group_05)
{
    RaiiBank bank;
    // win32u!NtGdiFONTOBJ_pQueryGlyphAttrs
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFONTOBJ_pQueryGlyphAttrs(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pQueryGlyphAttrs[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFONTOBJ_pQueryGlyphAttrs(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pQueryGlyphAttrs[invalid_handle_scratch]");
    // win32u!NtGdiFONTOBJ_pfdg
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFONTOBJ_pfdg(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pfdg[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFONTOBJ_pfdg(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pfdg[null_zero]");
    // win32u!NtGdiFONTOBJ_pifi
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFONTOBJ_pifi(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pifi[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFONTOBJ_pifi(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pifi[null_zero]");
    // win32u!NtGdiFONTOBJ_pvTrueTypeFontFile
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFONTOBJ_pvTrueTypeFontFile(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pvTrueTypeFontFile[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFONTOBJ_pvTrueTypeFontFile(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pvTrueTypeFontFile[null_zero]");
    // win32u!NtGdiFONTOBJ_pxoGetXform
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFONTOBJ_pxoGetXform(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pxoGetXform[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFONTOBJ_pxoGetXform(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pxoGetXform[null_zero]");
    // win32u!NtGdiFONTOBJ_vGetInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFONTOBJ_vGetInfo(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(256ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_vGetInfo[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFONTOBJ_vGetInfo(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_vGetInfo[invalid_handle_scratch]");
    // win32u!NtGdiFlattenPath
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFlattenPath(bank.LiveDc<HDC>()), 0x0ULL, false, 0x0U, "NtGdiFlattenPath[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFlattenPath(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiFlattenPath[invalid_handle_scratch]");
    // win32u!NtGdiFlush
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFlush(), 0x0ULL, false, 0x0U, "NtGdiFlush[zero_arg_idempotent]");
    // win32u!NtGdiFontIsLinked
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFontIsLinked(bank.LiveDc<HDC>()), 0x0ULL, false, 0x0U, "NtGdiFontIsLinked[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFontIsLinked(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiFontIsLinked[invalid_handle_scratch]");
    // win32u!NtGdiFrameRgn
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFrameRgn(bank.LiveDc<HDC>(), bank.LiveRegion<HRGN>(), InvalidHandle<HBRUSH>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiFrameRgn[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFrameRgn(InvalidHandle<HDC>(), InvalidHandle<HRGN>(), InvalidHandle<HBRUSH>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiFrameRgn[invalid_handle_scratch]");
    // win32u!NtGdiFullscreenControl
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFullscreenControl(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000001ULL, false, 0x0U, "NtGdiFullscreenControl[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiFullscreenControl(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000001ULL, false, 0x0U, "NtGdiFullscreenControl[invalid_handle_scratch]");
    // win32u!NtGdiGetAndSetDCDword
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetAndSetDCDword(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetAndSetDCDword[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetAndSetDCDword(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetAndSetDCDword[null_ptr_flag1]");
    // win32u!NtGdiGetAppClipBox
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetAppClipBox(bank.LiveDc<HDC>(), FromBits<RECT*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetAppClipBox[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetAppClipBox(InvalidHandle<HDC>(), bank.Scratch<RECT*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetAppClipBox[invalid_handle_scratch]");
    // win32u!NtGdiGetBitmapBits
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetBitmapBits(bank.LiveBitmap<HBITMAP>(), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x400ULL, false, 0x0U, "NtGdiGetBitmapBits[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetBitmapBits(InvalidHandle<HBITMAP>(), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiGetBitmapBits[invalid_handle_scratch]");
    // win32u!NtGdiGetBitmapDimension
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetBitmapDimension(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetBitmapDimension[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetBitmapDimension(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetBitmapDimension[null_zero]");
    // win32u!NtGdiGetBitmapDpiScaleValue
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetBitmapDpiScaleValue(InvalidHandle<NtHandle>()), 0x1ULL, false, 0x0U, "NtGdiGetBitmapDpiScaleValue[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetBitmapDpiScaleValue(FromBits<NtHandle>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiGetBitmapDpiScaleValue[null_zero]");
    // win32u!NtGdiGetBoundsRect
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetBoundsRect(bank.LiveDc<HDC>(), FromBits<RECT*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetBoundsRect[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetBoundsRect(InvalidHandle<HDC>(), bank.Scratch<RECT*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetBoundsRect[invalid_handle_scratch]");
    // win32u!NtGdiGetCertificate
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCertificate(bank.SampleUstr<const UnicodeString*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC01E05E1ULL, false, 0x0U, "NtGdiGetCertificate[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCertificate(bank.NonexistUstr<const UnicodeString*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<ULongPtr>(0ULL)), 0xC01E05E1ULL, false, 0x0U, "NtGdiGetCertificate[invalid_handle_scratch]");
    // win32u!NtGdiGetCertificateByHandle
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCertificateByHandle(bank.SampleUstr<const UnicodeString*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC01E050CULL, false, 0x0U, "NtGdiGetCertificateByHandle[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCertificateByHandle(bank.NonexistUstr<const UnicodeString*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<ULongPtr>(0ULL)), 0xC01E050CULL, false, 0x0U, "NtGdiGetCertificateByHandle[invalid_handle_scratch]");
    // win32u!NtGdiGetCertificateSize
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCertificateSize(bank.SampleUstr<const UnicodeString*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC01E05E1ULL, false, 0x0U, "NtGdiGetCertificateSize[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCertificateSize(bank.NonexistUstr<const UnicodeString*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0xC01E05E1ULL, false, 0x0U, "NtGdiGetCertificateSize[invalid_handle_scratch]");
    // win32u!NtGdiGetCertificateSizeByHandle
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCertificateSizeByHandle(bank.SampleUstr<const UnicodeString*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC01E050CULL, false, 0x0U, "NtGdiGetCertificateSizeByHandle[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCertificateSizeByHandle(bank.NonexistUstr<const UnicodeString*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0xC01E050CULL, false, 0x0U, "NtGdiGetCertificateSizeByHandle[invalid_handle_scratch]");
    // win32u!NtGdiGetCharABCWidthsW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCharABCWidthsW(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<SizeT>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetCharABCWidthsW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCharABCWidthsW(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<SizeT>(0ULL), bank.Scratch<const void*>(3U), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "NtGdiGetCharABCWidthsW[invalid_handle_scratch]");
    // win32u!NtGdiGetCharSet
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCharSet(bank.LiveDc<HDC>()), 0x4E4ULL, false, 0x0U, "NtGdiGetCharSet[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCharSet(InvalidHandle<HDC>()), 0x10000ULL, false, 0x0U, "NtGdiGetCharSet[invalid_handle_scratch]");
    // win32u!NtGdiGetCharWidthInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCharWidthInfo(bank.LiveDc<HDC>(), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetCharWidthInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCharWidthInfo(InvalidHandle<HDC>(), bank.Scratch<std::uint64_t*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetCharWidthInfo[invalid_handle_scratch]");
    // win32u!NtGdiGetCharWidthW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCharWidthW(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<SizeT>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetCharWidthW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCharWidthW(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<SizeT>(0ULL), bank.Scratch<const void*>(3U), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "NtGdiGetCharWidthW[invalid_handle_scratch]");
}

TEST(Func_Cap3_Win32u, Group_06)
{
    RaiiBank bank;
    // win32u!NtGdiGetCharacterPlacementW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCharacterPlacementW(bank.LiveDc<HDC>(), bank.SampleWideBuf<const wchar_t*>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetCharacterPlacementW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetCharacterPlacementW(InvalidHandle<HDC>(), bank.EmptyWideBuf<const wchar_t*>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetCharacterPlacementW[invalid_handle_scratch]");
    // win32u!NtGdiGetColorAdjustment
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetColorAdjustment(FromBits<HDC>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetColorAdjustment[null_zero]");
    // win32u!NtGdiGetColorSpaceforBitmap
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetColorSpaceforBitmap(InvalidHandle<NtHandle>()), 0x0ULL, false, 0x0U, "NtGdiGetColorSpaceforBitmap[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetColorSpaceforBitmap(FromBits<NtHandle>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetColorSpaceforBitmap[null_zero]");
    // win32u!NtGdiGetCurrentDpiInfo
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtGdiGetCurrentDpiInfo(FromBits<ULongPtr>(1ULL), bank.Scratch<void*>(1U)), { 0x0ULL, 0xC000000DULL }, "NtGdiGetCurrentDpiInfo[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtGdiGetCurrentDpiInfo(FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(1U)), { 0x0ULL, 0xC000000DULL }, "NtGdiGetCurrentDpiInfo[invalid_handle_scratch]");
    // win32u!NtGdiGetDCDpiScaleValue
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDCDpiScaleValue(bank.LiveDc<HDC>()), 0x1ULL, false, 0x0U, "NtGdiGetDCDpiScaleValue[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDCDpiScaleValue(InvalidHandle<HDC>()), 0x1ULL, false, 0x0U, "NtGdiGetDCDpiScaleValue[invalid_handle_scratch]");
    // win32u!NtGdiGetDCDword
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDCDword(bank.LiveDc<HDC>(), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDCDword[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDCDword(InvalidHandle<HDC>(), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiGetDCDword[invalid_handle_scratch]");
    // win32u!NtGdiGetDCObject
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDCObject(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDCObject[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDCObject(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDCObject[invalid_handle_scratch]");
    // win32u!NtGdiGetDCPoint
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDCPoint(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), bank.OutLen<void*>(2U, 0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDCPoint[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDCPoint(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), bank.OutLen<void*>(2U, 0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDCPoint[invalid_handle_scratch]");
    // win32u!NtGdiGetDCforBitmap
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDCforBitmap(InvalidHandle<NtHandle>()), 0x0ULL, false, 0x0U, "NtGdiGetDCforBitmap[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDCforBitmap(FromBits<NtHandle>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDCforBitmap[null_zero]");
    // win32u!NtGdiGetDIBitsInternal
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDIBitsInternal(bank.LiveDc<HDC>(), bank.LiveBitmap<HBITMAP>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDIBitsInternal[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDIBitsInternal(InvalidHandle<HDC>(), InvalidHandle<HBITMAP>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDIBitsInternal[invalid_handle_scratch]");
    // win32u!NtGdiGetDeviceCapsAll
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDeviceCapsAll(bank.LiveDc<HDC>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDeviceCapsAll[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDeviceCapsAll(InvalidHandle<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetDeviceCapsAll[invalid_handle_scratch]");
    // win32u!NtGdiGetDeviceWidth
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDeviceWidth(bank.LiveDc<HDC>()), 0x1ULL, false, 0x0U, "NtGdiGetDeviceWidth[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDeviceWidth(InvalidHandle<HDC>()), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetDeviceWidth[invalid_handle_scratch]");
    // win32u!NtGdiGetDhpdev
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDhpdev(InvalidHandle<NtHandle>()), 0x0ULL, false, 0x0U, "NtGdiGetDhpdev[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetDhpdev(FromBits<NtHandle>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDhpdev[null_zero]");
    // win32u!NtGdiGetETM
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetETM(bank.LiveDc<HDC>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetETM[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetETM(InvalidHandle<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetETM[invalid_handle_scratch]");
    // win32u!NtGdiGetEmbUFI
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetEmbUFI(bank.LiveDc<HDC>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetEmbUFI[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetEmbUFI(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x0U, "NtGdiGetEmbUFI[invalid_handle_scratch]");
    // win32u!NtGdiGetEntry
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetEntry(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0xC0000001ULL, false, 0x0U, "NtGdiGetEntry[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetEntry(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0xC0000001ULL, false, 0x0U, "NtGdiGetEntry[invalid_handle_scratch]");
    // win32u!NtGdiGetEudcTimeStampEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetEudcTimeStampEx(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiGetEudcTimeStampEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetEudcTimeStampEx(FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiGetEudcTimeStampEx[alt_flags_invalid]");
    // win32u!NtGdiGetFontData
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetFontData(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetFontData[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetFontData(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetFontData[invalid_handle_scratch]");
    // win32u!NtGdiGetFontFileData
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetFontFileData(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U), bank.Scratch<void*>(3U), FromBits<ULongPtr>(256ULL)), 0x57ULL, false, 0x0U, "NtGdiGetFontFileData[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetFontFileData(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U), FromBits<ULongPtr>(0ULL)), 0x57ULL, false, 0x0U, "NtGdiGetFontFileData[invalid_handle_scratch]");
    // win32u!NtGdiGetFontFileInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetFontFileInfo(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<ULongPtr>(256ULL), bank.Scratch<void*>(4U)), 0x57ULL, false, 0x0U, "NtGdiGetFontFileInfo[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetFontFileInfo(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(4U)), 0x57ULL, false, 0x0U, "NtGdiGetFontFileInfo[invalid_handle_scratch]");
    // win32u!NtGdiGetFontResourceInfoInternalW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetFontResourceInfoInternalW(bank.SampleWideBuf<const wchar_t*>(), FromBits<SizeT>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SizeT>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetFontResourceInfoInternalW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetFontResourceInfoInternalW(bank.EmptyWideBuf<const wchar_t*>(), FromBits<SizeT>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SizeT>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetFontResourceInfoInternalW[invalid_handle_scratch]");
    // win32u!NtGdiGetFontUnicodeRanges
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetFontUnicodeRanges(bank.LiveDc<HDC>(), FromBits<void*>(0ULL)), 0x68ULL, false, 0x0U, "NtGdiGetFontUnicodeRanges[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetFontUnicodeRanges(InvalidHandle<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetFontUnicodeRanges[invalid_handle_scratch]");
    // win32u!NtGdiGetGlyphIndicesW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetGlyphIndicesW(bank.LiveDc<HDC>(), bank.SampleWideBuf<const wchar_t*>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetGlyphIndicesW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetGlyphIndicesW(InvalidHandle<HDC>(), bank.EmptyWideBuf<const wchar_t*>(), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetGlyphIndicesW[invalid_handle_scratch]");
    // win32u!NtGdiGetGlyphIndicesWInternal
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetGlyphIndicesWInternal(bank.LiveDc<HDC>(), bank.SampleWideBuf<const wchar_t*>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetGlyphIndicesWInternal[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetGlyphIndicesWInternal(InvalidHandle<HDC>(), bank.EmptyWideBuf<const wchar_t*>(), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetGlyphIndicesWInternal[invalid_handle_scratch]");
    // win32u!NtGdiGetGlyphOutline
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetGlyphOutline(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<SizeT>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetGlyphOutline[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetGlyphOutline(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<SizeT>(0ULL), bank.Scratch<void*>(5U), bank.Scratch<const void*>(6U), FromBits<ULongPtr>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetGlyphOutline[invalid_handle_scratch]");
}

TEST(Func_Cap3_Win32u, Group_07)
{
    RaiiBank bank;
    // win32u!NtGdiGetKerningPairs
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetKerningPairs(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetKerningPairs[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetKerningPairs(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiGetKerningPairs[invalid_handle_scratch]");
    // win32u!NtGdiGetLinkedUFIs
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetLinkedUFIs(bank.LiveDc<HDC>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetLinkedUFIs[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetLinkedUFIs(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetLinkedUFIs[invalid_handle_scratch]");
    // win32u!NtGdiGetNearestColor
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetNearestColor(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetNearestColor[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetNearestColor(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetNearestColor[invalid_handle_scratch]");
    // win32u!NtGdiGetNearestPaletteIndex
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetNearestPaletteIndex(InvalidHandle<HPALETTE>(), FromBits<std::uint32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetNearestPaletteIndex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetNearestPaletteIndex(InvalidHandle<HPALETTE>(), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetNearestPaletteIndex[invalid_handle_scratch]");
    // win32u!NtGdiGetObjectBitmapHandle
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetObjectBitmapHandle(InvalidHandle<HBRUSH>(), FromBits<void*>(0ULL)), 0x12345678ULL, false, 0x0U, "NtGdiGetObjectBitmapHandle[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetObjectBitmapHandle(InvalidHandle<HBRUSH>(), bank.Scratch<void*>(1U)), 0x12345678ULL, false, 0x0U, "NtGdiGetObjectBitmapHandle[invalid_handle_scratch]");
    // win32u!NtGdiGetOutlineTextMetricsInternalW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetOutlineTextMetricsInternalW(bank.LiveDc<HDC>(), FromBits<SizeT>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetOutlineTextMetricsInternalW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetOutlineTextMetricsInternalW(InvalidHandle<HDC>(), FromBits<SizeT>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<std::uint64_t*>(3U)), 0x0ULL, false, 0x0U, "NtGdiGetOutlineTextMetricsInternalW[invalid_handle_scratch]");
    // win32u!NtGdiGetPerBandInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetPerBandInfo(bank.LiveDc<HDC>(), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetPerBandInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetPerBandInfo(InvalidHandle<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetPerBandInfo[invalid_handle_scratch]");
    // win32u!NtGdiGetRandomRgn
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetRandomRgn(bank.LiveDc<HDC>(), bank.LiveRegion<HRGN>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetRandomRgn[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetRandomRgn(InvalidHandle<HDC>(), InvalidHandle<HRGN>(), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetRandomRgn[invalid_handle_scratch]");
    // win32u!NtGdiGetRasterizerCaps
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetRasterizerCaps(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(256ULL)), 0x1ULL, false, 0x0U, "NtGdiGetRasterizerCaps[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetRasterizerCaps(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetRasterizerCaps[invalid_handle_scratch]");
    // win32u!NtGdiGetRealizationInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetRealizationInfo(bank.LiveDc<HDC>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetRealizationInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetRealizationInfo(InvalidHandle<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetRealizationInfo[invalid_handle_scratch]");
    // win32u!NtGdiGetServerMetaFileBits
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetServerMetaFileBits(FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x0U, "NtGdiGetServerMetaFileBits[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetServerMetaFileBits(FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x0U, "NtGdiGetServerMetaFileBits[invalid_handle_scratch]");
    // win32u!NtGdiGetSpoolMessage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetSpoolMessage(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), FromBits<std::uint32_t>(256ULL)), 0x0ULL, false, 0x0U, "NtGdiGetSpoolMessage[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetSpoolMessage(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetSpoolMessage[invalid_handle_scratch]");
    // win32u!NtGdiGetStats
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetStats(InvalidHandle<NtHandle>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000023ULL, false, 0x0U, "NtGdiGetStats[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetStats(InvalidHandle<NtHandle>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL)), 0xC0000023ULL, false, 0x0U, "NtGdiGetStats[invalid_handle_scratch]");
    // win32u!NtGdiGetStringBitmapW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetStringBitmapW(bank.LiveDc<HDC>(), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetStringBitmapW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetStringBitmapW(InvalidHandle<HDC>(), bank.Scratch<const void*>(1U), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "NtGdiGetStringBitmapW[invalid_handle_scratch]");
    // win32u!NtGdiGetSystemPaletteUse
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetSystemPaletteUse(bank.LiveDc<HDC>()), 0x0ULL, false, 0x0U, "NtGdiGetSystemPaletteUse[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetSystemPaletteUse(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiGetSystemPaletteUse[invalid_handle_scratch]");
    // win32u!NtGdiGetTextCharsetInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetTextCharsetInfo(bank.LiveDc<HDC>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetTextCharsetInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetTextCharsetInfo(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiGetTextCharsetInfo[invalid_handle_scratch]");
    // win32u!NtGdiGetTextExtent
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetTextExtent(bank.LiveDc<HDC>(), bank.SampleWideBuf<const wchar_t*>(), FromBits<SizeT>(0ULL), bank.OutLen<SIZE*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiGetTextExtent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetTextExtent(InvalidHandle<HDC>(), bank.EmptyWideBuf<const wchar_t*>(), FromBits<SizeT>(0ULL), bank.OutLen<SIZE*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiGetTextExtent[invalid_handle_scratch]");
    // win32u!NtGdiGetTextExtentExW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetTextExtentExW(bank.LiveDc<HDC>(), bank.SampleWideBuf<const wchar_t*>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<void*>(6U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiGetTextExtentExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetTextExtentExW(InvalidHandle<HDC>(), bank.EmptyWideBuf<const wchar_t*>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.OutLen<void*>(6U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiGetTextExtentExW[invalid_handle_scratch]");
    // win32u!NtGdiGetTextFaceW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetTextFaceW(bank.LiveDc<HDC>(), FromBits<const void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<const void*>(0ULL)), 0x7ULL, false, 0x0U, "NtGdiGetTextFaceW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetTextFaceW(InvalidHandle<HDC>(), bank.Scratch<const void*>(1U), bank.Scratch<wchar_t*>(2U), bank.Scratch<const void*>(3U)), 0x0ULL, false, 0x0U, "NtGdiGetTextFaceW[invalid_handle_scratch]");
    // win32u!NtGdiGetTextMetricsW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetTextMetricsW(bank.LiveDc<HDC>(), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetTextMetricsW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetTextMetricsW(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetTextMetricsW[invalid_handle_scratch]");
    // win32u!NtGdiGetTransform
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetTransform(bank.LiveDc<HDC>(), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetTransform[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetTransform(InvalidHandle<HDC>(), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiGetTransform[invalid_handle_scratch]");
    // win32u!NtGdiGetUFI
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetUFI(bank.LiveDc<HDC>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetUFI[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetUFI(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "NtGdiGetUFI[invalid_handle_scratch]");
    // win32u!NtGdiGetUFIPathname
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetUFIPathname(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(256ULL), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U)), 0x0ULL, false, 0x0U, "NtGdiGetUFIPathname[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiGetUFIPathname(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U)), 0x0ULL, false, 0x0U, "NtGdiGetUFIPathname[invalid_handle_scratch]");
    // win32u!NtGdiHLSurfGetInformation
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiHLSurfGetInformation(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiHLSurfGetInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiHLSurfGetInformation(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtGdiHLSurfGetInformation[invalid_handle_scratch]");
    // win32u!NtGdiHLSurfSetInformation
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiHLSurfSetInformation(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiHLSurfSetInformation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiHLSurfSetInformation(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiHLSurfSetInformation[null_ptr_flag1]");
}

TEST(Func_Cap3_Win32u, Group_08)
{
    RaiiBank bank;
    // win32u!NtGdiHfontCreate
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiHfontCreate(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiHfontCreate[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiHfontCreate(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiHfontCreate[null_ptr_flag1]");
    // win32u!NtGdiIcmBrushInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiIcmBrushInfo(bank.LiveDc<HDC>(), InvalidHandle<HBRUSH>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiIcmBrushInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiIcmBrushInfo(InvalidHandle<HDC>(), InvalidHandle<HBRUSH>(), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiIcmBrushInfo[invalid_handle_scratch]");
    // win32u!NtGdiInitSpool
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiInitSpool(), 0x0ULL, false, 0x0U, "NtGdiInitSpool[zero_arg_idempotent]");
    // win32u!NtGdiIntersectClipRect
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiIntersectClipRect(InvalidHandle<HDC>(), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiIntersectClipRect[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiIntersectClipRect(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiIntersectClipRect[invalid_handle_scratch]");
    // win32u!NtGdiInvertRgn
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiInvertRgn(InvalidHandle<HDC>(), InvalidHandle<HRGN>()), 0x0ULL, false, 0x0U, "NtGdiInvertRgn[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiInvertRgn(FromBits<HDC>(0ULL), FromBits<HRGN>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiInvertRgn[null_zero]");
    // win32u!NtGdiMakeFontDir
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiMakeFontDir(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<ULongPtr>(256ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<SizeT>(256ULL)), 0x0ULL, false, 0x0U, "NtGdiMakeFontDir[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiMakeFontDir(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<ULongPtr>(0ULL), bank.Scratch<const void*>(3U), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMakeFontDir[invalid_handle_scratch]");
    // win32u!NtGdiMakeInfoDC
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiMakeInfoDC(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMakeInfoDC[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiMakeInfoDC(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMakeInfoDC[invalid_handle_scratch]");
    // win32u!NtGdiMakeObjectUnXferable
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiMakeObjectUnXferable(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiMakeObjectUnXferable[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiMakeObjectUnXferable(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMakeObjectUnXferable[null_zero]");
    // win32u!NtGdiMakeObjectXferable
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiMakeObjectXferable(InvalidHandle<HDC>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiMakeObjectXferable[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiMakeObjectXferable(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMakeObjectXferable[invalid_handle_scratch]");
    // win32u!NtGdiMaskBlt
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiMaskBlt(InvalidHandle<HDC>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), InvalidHandle<HDC>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), InvalidHandle<HBITMAP>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMaskBlt[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiMaskBlt(FromBits<HDC>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<HDC>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<HBITMAP>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMaskBlt[null_zero]");
    // win32u!NtGdiMirrorWindowOrg
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiMirrorWindowOrg(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiMirrorWindowOrg[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiMirrorWindowOrg(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMirrorWindowOrg[null_zero]");
    // win32u!NtGdiModifyWorldTransform
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiModifyWorldTransform(FromBits<HDC>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiModifyWorldTransform[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiModifyWorldTransform(FromBits<HDC>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiModifyWorldTransform[null_ptr_flag1]");
    // win32u!NtGdiMonoBitmap
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiMonoBitmap(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiMonoBitmap[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiMonoBitmap(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMonoBitmap[null_zero]");
    // win32u!NtGdiOffsetClipRgn
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiOffsetClipRgn(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiOffsetClipRgn[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiOffsetClipRgn(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiOffsetClipRgn[null_zero]");
    // win32u!NtGdiOpenDCW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiOpenDCW(FromBits<UnicodeString*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<const char*>(0ULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiOpenDCW[null_ptr_invalid_flag]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiOpenDCW(FromBits<UnicodeString*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<ULongPtr>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<const char*>(0ULL), FromBits<ULongPtr>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<ULongPtr>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiOpenDCW[null_ptr_neg42]");
    // win32u!NtGdiPATHOBJ_bEnum
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPATHOBJ_bEnum(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiPATHOBJ_bEnum[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPATHOBJ_bEnum(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiPATHOBJ_bEnum[null_zero]");
    // win32u!NtGdiPATHOBJ_bEnumClipLines
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPATHOBJ_bEnumClipLines(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiPATHOBJ_bEnumClipLines[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPATHOBJ_bEnumClipLines(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiPATHOBJ_bEnumClipLines[invalid_handle_scratch]");
    // win32u!NtGdiPATHOBJ_vGetBounds
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPATHOBJ_vGetBounds(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0xC000000DULL, false, 0x0U, "NtGdiPATHOBJ_vGetBounds[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPATHOBJ_vGetBounds(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtGdiPATHOBJ_vGetBounds[null_zero]");
    // win32u!NtGdiPatBlt
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPatBlt(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiPatBlt[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPatBlt(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiPatBlt[null_zero]");
    // win32u!NtGdiPathToRegion
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPathToRegion(bank.LiveDc<HDC>()), 0x0ULL, false, 0x0U, "NtGdiPathToRegion[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPathToRegion(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiPathToRegion[invalid_handle_scratch]");
    // win32u!NtGdiPlgBlt
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPlgBlt(bank.LiveDc<HDC>(), FromBits<const void*>(0ULL), bank.LiveDc<HDC>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), bank.LiveBitmap<HBITMAP>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiPlgBlt[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPlgBlt(InvalidHandle<HDC>(), bank.Scratch<const void*>(1U), InvalidHandle<HDC>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), InvalidHandle<HBITMAP>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiPlgBlt[invalid_handle_scratch]");
    // win32u!NtGdiPolyDraw
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPolyDraw(bank.LiveDc<HDC>(), FromBits<const POINT*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiPolyDraw[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPolyDraw(InvalidHandle<HDC>(), bank.Scratch<const POINT*>(1U), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiPolyDraw[invalid_handle_scratch]");
    // win32u!NtGdiPolyPolyDraw
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPolyPolyDraw(bank.LiveDc<HDC>(), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiPolyPolyDraw[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPolyPolyDraw(InvalidHandle<HDC>(), bank.Scratch<const void*>(1U), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiPolyPolyDraw[invalid_handle_scratch]");
    // win32u!NtGdiPtVisible
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPtVisible(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiPtVisible[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiPtVisible(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiPtVisible[null_zero]");
    // win32u!NtGdiQueryFontAssocInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiQueryFontAssocInfo(bank.LiveDc<HDC>()), 0x0ULL, false, 0x0U, "NtGdiQueryFontAssocInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiQueryFontAssocInfo(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiQueryFontAssocInfo[invalid_handle_scratch]");
}

TEST(Func_Cap3_Win32u, Group_09)
{
    RaiiBank bank;
    // win32u!NtGdiRectVisible
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiRectVisible(bank.LiveDc<HDC>(), FromBits<const RECT*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiRectVisible[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiRectVisible(InvalidHandle<HDC>(), bank.Scratch<const RECT*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiRectVisible[invalid_handle_scratch]");
    // win32u!NtGdiResetDC
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiResetDC(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiResetDC[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiResetDC(FromBits<HDC>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "NtGdiResetDC[null_first_out_scratch]");
    // win32u!NtGdiResizePalette
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiResizePalette(InvalidHandle<HPALETTE>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiResizePalette[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiResizePalette(InvalidHandle<HPALETTE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiResizePalette[invalid_handle_scratch]");
    // win32u!NtGdiRoundRect
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiRoundRect(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiRoundRect[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiRoundRect(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiRoundRect[null_zero]");
    // win32u!NtGdiSTROBJ_bEnum
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSTROBJ_bEnum(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiSTROBJ_bEnum[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSTROBJ_bEnum(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiSTROBJ_bEnum[null_zero]");
    // win32u!NtGdiSTROBJ_bEnumPositionsOnly
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSTROBJ_bEnumPositionsOnly(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiSTROBJ_bEnumPositionsOnly[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSTROBJ_bEnumPositionsOnly(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiSTROBJ_bEnumPositionsOnly[null_zero]");
    // win32u!NtGdiSTROBJ_bGetAdvanceWidths
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSTROBJ_bGetAdvanceWidths(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtGdiSTROBJ_bGetAdvanceWidths[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSTROBJ_bGetAdvanceWidths(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtGdiSTROBJ_bGetAdvanceWidths[invalid_handle_scratch]");
    // win32u!NtGdiSTROBJ_dwGetCodePage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSTROBJ_dwGetCodePage(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiSTROBJ_dwGetCodePage[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSTROBJ_dwGetCodePage(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSTROBJ_dwGetCodePage[null_zero]");
    // win32u!NtGdiScaleRgn
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiScaleRgn(InvalidHandle<HDC>(), InvalidHandle<HRGN>()), 0x0ULL, false, 0x0U, "NtGdiScaleRgn[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiScaleRgn(FromBits<HDC>(0ULL), FromBits<HRGN>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiScaleRgn[null_zero]");
    // win32u!NtGdiScaleValues
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiScaleValues(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiScaleValues[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiScaleValues(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiScaleValues[null_zero]");
    // win32u!NtGdiScaleViewportExtEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiScaleViewportExtEx(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<SIZE*>(5U)), 0x0ULL, false, 0x0U, "NtGdiScaleViewportExtEx[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiScaleViewportExtEx(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<SIZE*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiScaleViewportExtEx[null_zero]");
    // win32u!NtGdiScaleWindowExtEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiScaleWindowExtEx(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<SIZE*>(5U)), 0x0ULL, false, 0x0U, "NtGdiScaleWindowExtEx[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiScaleWindowExtEx(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<SIZE*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiScaleWindowExtEx[null_zero]");
    // win32u!NtGdiSelectClipPath
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSelectClipPath(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSelectClipPath[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSelectClipPath(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSelectClipPath[invalid_handle_scratch]");
    // win32u!NtGdiSelectFont
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSelectFont(bank.LiveDc<HDC>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSelectFont[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSelectFont(InvalidHandle<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiSelectFont[invalid_handle_scratch]");
    // win32u!NtGdiSetBitmapAttributes
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetBitmapAttributes(FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetBitmapAttributes[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetBitmapAttributes(FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetBitmapAttributes[null_ptr_flag1]");
    // win32u!NtGdiSetBitmapBits
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetBitmapBits(FromBits<HBITMAP>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetBitmapBits[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetBitmapBits(FromBits<HBITMAP>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetBitmapBits[null_ptr_flag1]");
    // win32u!NtGdiSetBitmapDimension
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetBitmapDimension(FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetBitmapDimension[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetBitmapDimension(FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetBitmapDimension[null_ptr_flag1]");
    // win32u!NtGdiSetBoundsRect
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetBoundsRect(FromBits<HDC>(0ULL), FromBits<const RECT*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetBoundsRect[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetBoundsRect(FromBits<HDC>(0ULL), FromBits<const RECT*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetBoundsRect[null_ptr_flag1]");
    // win32u!NtGdiSetBrushAttributes
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetBrushAttributes(FromBits<HBRUSH>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetBrushAttributes[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetBrushAttributes(FromBits<HBRUSH>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetBrushAttributes[null_ptr_flag1]");
    // win32u!NtGdiSetBrushOrg
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetBrushOrg(FromBits<HDC>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetBrushOrg[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetBrushOrg(FromBits<HDC>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetBrushOrg[null_ptr_flag1]");
    // win32u!NtGdiSetColorAdjustment
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetColorAdjustment(FromBits<HDC>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetColorAdjustment[null_zero]");
    // win32u!NtGdiSetColorSpace
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetColorSpace(FromBits<HDC>(0ULL), FromBits<HCOLORSPACE>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetColorSpace[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetColorSpace(FromBits<HDC>(0ULL), FromBits<HCOLORSPACE>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetColorSpace[null_ptr_flag1]");
    // win32u!NtGdiSetDIBitsToDeviceInternal
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetDIBitsToDeviceInternal(FromBits<HDC>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetDIBitsToDeviceInternal[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetDIBitsToDeviceInternal(FromBits<HDC>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetDIBitsToDeviceInternal[null_ptr_flag1]");
    // win32u!NtGdiSetFontXform
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetFontXform(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetFontXform[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetFontXform(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetFontXform[null_ptr_flag1]");
    // win32u!NtGdiSetIcmMode
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetIcmMode(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetIcmMode[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetIcmMode(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetIcmMode[null_ptr_flag1]");
}

TEST(Func_Cap3_Win32u, Group_10)
{
    RaiiBank bank;
    // win32u!NtGdiSetLayout
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetLayout(FromBits<HDC>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiSetLayout[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetLayout(FromBits<HDC>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiSetLayout[null_ptr_flag1]");
    // win32u!NtGdiSetLinkedUFIs
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetLinkedUFIs(FromBits<HDC>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetLinkedUFIs[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetLinkedUFIs(FromBits<HDC>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiSetLinkedUFIs[null_ptr_invalid_flag]");
    // win32u!NtGdiSetMagicColors
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetMagicColors(FromBits<HDC>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetMagicColors[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetMagicColors(FromBits<HDC>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetMagicColors[null_ptr_flag1]");
    // win32u!NtGdiSetPUMPDOBJ
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetPUMPDOBJ(FromBits<std::uint64_t*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetPUMPDOBJ[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetPUMPDOBJ(FromBits<std::uint64_t*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetPUMPDOBJ[null_ptr_flag1]");
    // win32u!NtGdiSetPixelFormat
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetPixelFormat(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetPixelFormat[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetPixelFormat(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetPixelFormat[null_ptr_flag1]");
    // win32u!NtGdiSetRectRgn
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetRectRgn(FromBits<HRGN>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetRectRgn[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetRectRgn(FromBits<HRGN>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetRectRgn[null_ptr_flag1]");
    // win32u!NtGdiSetSizeDevice
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetSizeDevice(FromBits<HDC>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetSizeDevice[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetSizeDevice(FromBits<HDC>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetSizeDevice[null_ptr_flag1]");
    // win32u!NtGdiSetTextJustification
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetTextJustification(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetTextJustification[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetTextJustification(FromBits<HDC>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetTextJustification[null_ptr_flag1]");
    // win32u!NtGdiSetUMPDSandboxState
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetUMPDSandboxState(FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetUMPDSandboxState[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetUMPDSandboxState(FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetUMPDSandboxState[null_ptr_flag1]");
    // win32u!NtGdiSetVirtualResolution
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetVirtualResolution(FromBits<HDC>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetVirtualResolution[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSetVirtualResolution(FromBits<HDC>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetVirtualResolution[null_ptr_flag1]");
    // win32u!NtGdiStartDoc
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiStartDoc(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiStartDoc[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiStartDoc(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiStartDoc[null_ptr_flag1]");
    // win32u!NtGdiStretchBlt
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiStretchBlt(InvalidHandle<HDC>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), InvalidHandle<HDC>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiStretchBlt[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiStretchBlt(FromBits<HDC>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<HDC>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiStretchBlt[null_zero]");
    // win32u!NtGdiStretchDIBitsInternal
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiStretchDIBitsInternal(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const void*>(9U), bank.Scratch<void*>(10U), FromBits<SizeT>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SizeT>(0ULL), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(15U)), 0x0ULL, false, 0x0U, "NtGdiStretchDIBitsInternal[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiStretchDIBitsInternal(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SizeT>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiStretchDIBitsInternal[null_zero]");
    // win32u!NtGdiStrokePath
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiStrokePath(bank.LiveDc<HDC>()), 0x0ULL, false, 0x0U, "NtGdiStrokePath[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiStrokePath(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiStrokePath[invalid_handle_scratch]");
    // win32u!NtGdiSwapBuffers
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSwapBuffers(bank.LiveDc<HDC>()), 0x0ULL, false, 0x0U, "NtGdiSwapBuffers[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiSwapBuffers(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiSwapBuffers[invalid_handle_scratch]");
    // win32u!NtGdiTransformPoints
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiTransformPoints(bank.LiveDc<HDC>(), FromBits<POINT*>(0ULL), FromBits<POINT*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiTransformPoints[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiTransformPoints(FromBits<HDC>(0ULL), FromBits<POINT*>(0ULL), FromBits<POINT*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiTransformPoints[null_zero]");
    // win32u!NtGdiTransparentBlt
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiTransparentBlt(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiTransparentBlt[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiTransparentBlt(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiTransparentBlt[null_zero]");
    // win32u!NtGdiUMPDEngFreeUserMem
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiUMPDEngFreeUserMem(FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiUMPDEngFreeUserMem[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiUMPDEngFreeUserMem(FromBits<ULongPtr>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiUMPDEngFreeUserMem[null_ptr_invalid_flag]");
    // win32u!NtGdiUnloadPrinterDriver
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiUnloadPrinterDriver(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiUnloadPrinterDriver[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiUnloadPrinterDriver(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiUnloadPrinterDriver[null_ptr_flag1]");
    // win32u!NtGdiUnrealizeObject
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiUnrealizeObject(FromBits<HGDIOBJ>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiUnrealizeObject[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiUnrealizeObject(FromBits<HGDIOBJ>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiUnrealizeObject[alt_flags_invalid]");
    // win32u!NtGdiUpdateColors
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiUpdateColors(bank.LiveDc<HDC>()), 0x0ULL, false, 0x0U, "NtGdiUpdateColors[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiUpdateColors(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiUpdateColors[invalid_handle_scratch]");
    // win32u!NtGdiUpdateTransform
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiUpdateTransform(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiUpdateTransform[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiUpdateTransform(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiUpdateTransform[null_zero]");
    // win32u!NtGdiWidenPath
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiWidenPath(bank.LiveDc<HDC>()), 0x0ULL, false, 0x0U, "NtGdiWidenPath[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiWidenPath(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiWidenPath[invalid_handle_scratch]");
    // win32u!NtGdiXFORMOBJ_bApplyXform
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiXFORMOBJ_bApplyXform(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "NtGdiXFORMOBJ_bApplyXform[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiXFORMOBJ_bApplyXform(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "NtGdiXFORMOBJ_bApplyXform[invalid_handle_scratch]");
    // win32u!NtGdiXFORMOBJ_iGetXform
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiXFORMOBJ_iGetXform(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiXFORMOBJ_iGetXform[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiXFORMOBJ_iGetXform(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiXFORMOBJ_iGetXform[null_zero]");
}

TEST(Func_Cap3_Win32u, Group_11)
{
    RaiiBank bank;
    // win32u!NtGdiXLATEOBJ_cGetPalette
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiXLATEOBJ_cGetPalette(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x0U, "NtGdiXLATEOBJ_cGetPalette[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiXLATEOBJ_cGetPalette(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x0U, "NtGdiXLATEOBJ_cGetPalette[invalid_handle_scratch]");
    // win32u!NtGdiXLATEOBJ_hGetColorTransform
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiXLATEOBJ_hGetColorTransform(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiXLATEOBJ_hGetColorTransform[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiXLATEOBJ_hGetColorTransform(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiXLATEOBJ_hGetColorTransform[null_zero]");
    // win32u!NtGdiXLATEOBJ_iXlate
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiXLATEOBJ_iXlate(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiXLATEOBJ_iXlate[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGdiXLATEOBJ_iXlate(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiXLATEOBJ_iXlate[invalid_handle_scratch]");
    // win32u!NtIsOneCoreTransformMode
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtIsOneCoreTransformMode(), { 0x0ULL, 0x1ULL }, "NtIsOneCoreTransformMode[zero_arg_idempotent]");
    // win32u!NtMapVisualRelativePoints
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtMapVisualRelativePoints(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtMapVisualRelativePoints[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtMapVisualRelativePoints(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtMapVisualRelativePoints[null_ptr_invalid_flag]");
    // win32u!NtOpenCompositionSurfaceDirtyRegion
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtOpenCompositionSurfaceDirtyRegion(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtOpenCompositionSurfaceDirtyRegion[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtOpenCompositionSurfaceDirtyRegion(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x0U, "NtOpenCompositionSurfaceDirtyRegion[null_first_out_scratch]");
    // win32u!NtOpenCompositionSurfaceSectionInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtOpenCompositionSurfaceSectionInfo(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtOpenCompositionSurfaceSectionInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtOpenCompositionSurfaceSectionInfo(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x0U, "NtOpenCompositionSurfaceSectionInfo[null_first_out_scratch]");
    // win32u!NtQueryCompositionSurfaceBinding
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryCompositionSurfaceBinding(InvalidHandle<NtHandle>(), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtQueryCompositionSurfaceBinding[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryCompositionSurfaceBinding(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtQueryCompositionSurfaceBinding[null_zero]");
    // win32u!NtQueryCompositionSurfaceFrameRate
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryCompositionSurfaceFrameRate(InvalidHandle<NtHandle>(), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtQueryCompositionSurfaceFrameRate[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryCompositionSurfaceFrameRate(FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtQueryCompositionSurfaceFrameRate[null_zero]");
    // win32u!NtQueryCompositionSurfaceStatistics
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryCompositionSurfaceStatistics(InvalidHandle<NtHandle>(), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtQueryCompositionSurfaceStatistics[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryCompositionSurfaceStatistics(FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtQueryCompositionSurfaceStatistics[null_zero]");
    // win32u!NtSetCompositionSurfaceBufferUsage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetCompositionSurfaceBufferUsage(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "NtSetCompositionSurfaceBufferUsage[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetCompositionSurfaceBufferUsage(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0xC000000DULL, false, 0x0U, "NtSetCompositionSurfaceBufferUsage[null_ptr_flag1]");
    // win32u!NtSetCompositionSurfaceDirectFlipState
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetCompositionSurfaceDirectFlipState(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<NtBoolean>(0ULL)), 0xC000000DULL, false, 0x0U, "NtSetCompositionSurfaceDirectFlipState[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetCompositionSurfaceDirectFlipState(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<NtBoolean>(1ULL)), 0xC000000DULL, false, 0x0U, "NtSetCompositionSurfaceDirectFlipState[null_ptr_flag1]");
    // win32u!NtSetCompositionSurfaceIndependentFlipInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetCompositionSurfaceIndependentFlipInfo(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<NtBoolean>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtSetCompositionSurfaceIndependentFlipInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetCompositionSurfaceIndependentFlipInfo(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<NtBoolean>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtSetCompositionSurfaceIndependentFlipInfo[null_ptr_flag1]");
    // win32u!NtTokenManagerCreateCompositionTokenHandle
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtTokenManagerCreateCompositionTokenHandle(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtTokenManagerCreateCompositionTokenHandle[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtTokenManagerCreateCompositionTokenHandle(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtTokenManagerCreateCompositionTokenHandle[null_ptr_flag1]");
    // win32u!NtTokenManagerCreateFlipObjectTokenHandle
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtTokenManagerCreateFlipObjectTokenHandle(FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<NtBoolean>(0ULL), FromBits<SizeT>(0ULL), FromBits<void*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtTokenManagerCreateFlipObjectTokenHandle[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtTokenManagerCreateFlipObjectTokenHandle(FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<NtBoolean>(1ULL), FromBits<SizeT>(1ULL), FromBits<void*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtTokenManagerCreateFlipObjectTokenHandle[null_ptr_flag1]");
    // win32u!NtTokenManagerOpenSectionAndEvents
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtTokenManagerOpenSectionAndEvents(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtTokenManagerOpenSectionAndEvents[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtTokenManagerOpenSectionAndEvents(FromBits<void*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x0U, "NtTokenManagerOpenSectionAndEvents[null_first_out_scratch]");
    // win32u!NtTokenManagerThread
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtTokenManagerThread(bank.SizedStruct<const void*>(0U, 256U)), 0xC000000DULL, false, 0x0U, "NtTokenManagerThread[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtTokenManagerThread(bank.Scratch<const void*>(0U)), 0xC000000DULL, false, 0x0U, "NtTokenManagerThread[invalid_handle_scratch]");
    // win32u!NtUserAcquireIAMKey
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserAcquireIAMKey(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtUserAcquireIAMKey[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserAcquireIAMKey(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserAcquireIAMKey[null_zero]");
    // win32u!NtUserAlterWindowStyle
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserAlterWindowStyle(InvalidHandle<HWND>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserAlterWindowStyle[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserAlterWindowStyle(FromBits<HWND>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserAlterWindowStyle[null_zero]");
    // win32u!NtUserApplyWindowAction
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserApplyWindowAction(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserApplyWindowAction[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserApplyWindowAction(InvalidHandle<HWND>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserApplyWindowAction[invalid_handle_scratch]");
    // win32u!NtUserArrangeIconicWindows
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserArrangeIconicWindows(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "NtUserArrangeIconicWindows[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserArrangeIconicWindows(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserArrangeIconicWindows[invalid_handle_scratch]");
    // win32u!NtUserAutoRotateScreen
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserAutoRotateScreen(FromBits<ULongPtr>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtUserAutoRotateScreen[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserAutoRotateScreen(FromBits<ULongPtr>(0x7FFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "NtUserAutoRotateScreen[alt_flags_invalid]");
    // win32u!NtUserBeginDeferWindowPos
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserBeginDeferWindowPos(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtUserBeginDeferWindowPos[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserBeginDeferWindowPos(FromBits<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "NtUserBeginDeferWindowPos[arg0_neg42]");
    // win32u!NtUserBeginLayoutUpdate
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserBeginLayoutUpdate(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserBeginLayoutUpdate[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserBeginLayoutUpdate(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x0U, "NtUserBeginLayoutUpdate[null_zero]");
    // win32u!NtUserBeginPaint
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserBeginPaint(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserBeginPaint[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserBeginPaint(InvalidHandle<HWND>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserBeginPaint[invalid_handle_scratch]");
}

TEST(Func_Cap3_Win32u, Group_12)
{
    RaiiBank bank;
    // win32u!NtUserBitBltSysBmp
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserBitBltSysBmp(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserBitBltSysBmp[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserBitBltSysBmp(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserBitBltSysBmp[null_zero]");
    // win32u!NtUserBuildHimcList
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserBuildHimcList(FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(256ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), { 0x0ULL, 0xC0000001ULL }, "NtUserBuildHimcList[sized_scratch_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserBuildHimcList(FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), { 0x0ULL, 0xC0000001ULL }, "NtUserBuildHimcList[invalid_handle_scratch]");
    // win32u!NtUserCalcMenuBar
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCalcMenuBar(bank.LiveWindow<HWND>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserCalcMenuBar[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCalcMenuBar(InvalidHandle<HWND>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserCalcMenuBar[invalid_handle_scratch]");
    // win32u!NtUserCalculatePopupWindowPosition
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCalculatePopupWindowPosition(FromBits<const POINT*>(0ULL), FromBits<const SIZE*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<RECT*>(0ULL), FromBits<RECT*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserCalculatePopupWindowPosition[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCalculatePopupWindowPosition(FromBits<const POINT*>(0ULL), FromBits<const SIZE*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<RECT*>(0ULL), FromBits<RECT*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserCalculatePopupWindowPosition[null_ptr_flag1]");
    // win32u!NtUserChangeClipboardChain
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserChangeClipboardChain(bank.LiveWindow<HWND>(), bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "NtUserChangeClipboardChain[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserChangeClipboardChain(InvalidHandle<HWND>(), InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserChangeClipboardChain[invalid_handle_scratch]");
    // win32u!NtUserChangeWindowMessageFilter
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserChangeWindowMessageFilter(FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtUserChangeWindowMessageFilter[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserChangeWindowMessageFilter(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserChangeWindowMessageFilter[null_zero]");
    // win32u!NtUserChangeWindowMessageFilterEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserChangeWindowMessageFilterEx(InvalidHandle<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(3U)), 0x0ULL, false, 0x0U, "NtUserChangeWindowMessageFilterEx[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserChangeWindowMessageFilterEx(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserChangeWindowMessageFilterEx[null_zero]");
    // win32u!NtUserCheckImeShowStatusInThread
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCheckImeShowStatusInThread(bank.LiveWindow<HWND>()), 0x1ULL, false, 0x0U, "NtUserCheckImeShowStatusInThread[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCheckImeShowStatusInThread(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserCheckImeShowStatusInThread[invalid_handle_scratch]");
    // win32u!NtUserCheckProcessForClipboardAccess
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCheckProcessForClipboardAccess(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserCheckProcessForClipboardAccess[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCheckProcessForClipboardAccess(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserCheckProcessForClipboardAccess[invalid_handle_scratch]");
    // win32u!NtUserCheckProcessSession
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCheckProcessSession(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtUserCheckProcessSession[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCheckProcessSession(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserCheckProcessSession[null_zero]");
    // win32u!NtUserClearWindowState
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserClearWindowState(InvalidHandle<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserClearWindowState[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserClearWindowState(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserClearWindowState[null_zero]");
    // win32u!NtUserCloseClipboard
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCloseClipboard(), 0x0ULL, false, 0x0U, "NtUserCloseClipboard[zero_arg_idempotent]");
    // win32u!NtUserConfigureActivationObject
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserConfigureActivationObject(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserConfigureActivationObject[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserConfigureActivationObject(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserConfigureActivationObject[invalid_handle_scratch]");
    // win32u!NtUserConsoleControl
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserConsoleControl(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(256ULL)), 0xC000000DULL, false, 0x0U, "NtUserConsoleControl[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserConsoleControl(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "NtUserConsoleControl[invalid_handle_scratch]");
    // win32u!NtUserConvertToInterceptWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserConvertToInterceptWindow(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "NtUserConvertToInterceptWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserConvertToInterceptWindow(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserConvertToInterceptWindow[invalid_handle_scratch]");
    // win32u!NtUserCreateAcceleratorTable
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCreateAcceleratorTable(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserCreateAcceleratorTable[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCreateAcceleratorTable(FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserCreateAcceleratorTable[null_ptr_flag1]");
    // win32u!NtUserCreateActivationObject
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCreateActivationObject(FromBits<HWND>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserCreateActivationObject[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCreateActivationObject(FromBits<HWND>(0ULL), FromBits<const void*>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtUserCreateActivationObject[null_first_out_scratch]");
    // win32u!NtUserCreateBaseWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCreateBaseWindow(FromBits<ULongPtr>(0ULL), FromBits<SizeT>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserCreateBaseWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCreateBaseWindow(FromBits<ULongPtr>(1ULL), FromBits<SizeT>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserCreateBaseWindow[null_ptr_flag1]");
    // win32u!NtUserCreateCaret
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCreateCaret(FromBits<HWND>(0ULL), FromBits<HBITMAP>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserCreateCaret[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCreateCaret(FromBits<HWND>(0ULL), FromBits<HBITMAP>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserCreateCaret[null_ptr_flag1]");
    // win32u!NtUserCreateDCompositionHwndTarget
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCreateDCompositionHwndTarget(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserCreateDCompositionHwndTarget[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCreateDCompositionHwndTarget(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserCreateDCompositionHwndTarget[null_ptr_flag1]");
    // win32u!NtUserCreatePalmRejectionDelayZone
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCreatePalmRejectionDelayZone(FromBits<NtHandle>(0ULL), FromBits<const RECT*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<const RECT*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserCreatePalmRejectionDelayZone[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserCreatePalmRejectionDelayZone(FromBits<NtHandle>(0ULL), FromBits<const RECT*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<const RECT*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserCreatePalmRejectionDelayZone[null_ptr_flag1]");
    // win32u!NtUserDefSetText
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDefSetText(FromBits<HWND>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserDefSetText[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDefSetText(FromBits<HWND>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserDefSetText[null_first_out_scratch]");
    // win32u!NtUserDeferWindowDpiChanges
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDeferWindowDpiChanges(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserDeferWindowDpiChanges[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDeferWindowDpiChanges(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x0U, "NtUserDeferWindowDpiChanges[null_zero]");
    // win32u!NtUserDeferWindowPosAndBand
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDeferWindowPosAndBand(InvalidHandle<NtHandle>(), bank.LiveWindow<HWND>(), bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserDeferWindowPosAndBand[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDeferWindowPosAndBand(InvalidHandle<NtHandle>(), InvalidHandle<HWND>(), InvalidHandle<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserDeferWindowPosAndBand[invalid_handle_scratch]");
    // win32u!NtUserDisableProcessWindowsGhosting
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserDisableProcessWindowsGhosting(), { 0x0ULL, 0x1ULL }, "NtUserDisableProcessWindowsGhosting[zero_arg_idempotent]");
}

TEST(Func_Cap3_Win32u, Group_13)
{
    RaiiBank bank;
    // win32u!NtUserDisableThreadIme
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserDisableThreadIme(FromBits<ULongPtr>(0ULL)), { 0x0ULL, 0x1ULL }, "NtUserDisableThreadIme[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDisableThreadIme(FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserDisableThreadIme[null_ptr_flag1]");
    // win32u!NtUserDragObject
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDragObject(bank.LiveWindow<HWND>(), bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), InvalidHandle<HCURSOR>()), 0x0ULL, false, 0x0U, "NtUserDragObject[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDragObject(InvalidHandle<HWND>(), InvalidHandle<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), InvalidHandle<HCURSOR>()), 0x0ULL, false, 0x0U, "NtUserDragObject[invalid_handle_scratch]");
    // win32u!NtUserDrainThreadCoreMessagingCompletions2
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDrainThreadCoreMessagingCompletions2(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "NtUserDrainThreadCoreMessagingCompletions2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDrainThreadCoreMessagingCompletions2(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserDrainThreadCoreMessagingCompletions2[invalid_handle_scratch]");
    // win32u!NtUserDrawAnimatedRects
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDrawAnimatedRects(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<const RECT*>(0ULL), FromBits<const RECT*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserDrawAnimatedRects[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDrawAnimatedRects(InvalidHandle<HWND>(), FromBits<std::int32_t>(0ULL), bank.Scratch<const RECT*>(2U), bank.Scratch<const RECT*>(3U)), 0x0ULL, false, 0x0U, "NtUserDrawAnimatedRects[invalid_handle_scratch]");
    // win32u!NtUserDrawCaption
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDrawCaption(bank.LiveWindow<HWND>(), bank.LiveDc<HDC>(), FromBits<const RECT*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserDrawCaption[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDrawCaption(InvalidHandle<HWND>(), InvalidHandle<HDC>(), bank.Scratch<const RECT*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserDrawCaption[invalid_handle_scratch]");
    // win32u!NtUserDrawCaptionTemp
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDrawCaptionTemp(bank.LiveWindow<HWND>(), bank.LiveDc<HDC>(), FromBits<ULongPtr>(0ULL), InvalidHandle<HFONT>(), InvalidHandle<NtHandle>(), FromBits<const std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserDrawCaptionTemp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDrawCaptionTemp(InvalidHandle<HWND>(), InvalidHandle<HDC>(), FromBits<ULongPtr>(0ULL), InvalidHandle<HFONT>(), InvalidHandle<NtHandle>(), bank.Scratch<const std::uint32_t*>(5U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserDrawCaptionTemp[invalid_handle_scratch]");
    // win32u!NtUserDrawIconEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDrawIconEx(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHandle<HICON>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HBRUSH>(), FromBits<std::uint32_t>(0ULL), FromBits<WinBool>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserDrawIconEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDrawIconEx(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHandle<HICON>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HBRUSH>(), FromBits<std::uint32_t>(0ULL), FromBits<WinBool>(0ULL), bank.Scratch<void*>(10U)), 0x0ULL, false, 0x0U, "NtUserDrawIconEx[invalid_handle_scratch]");
    // win32u!NtUserDrawMenuBar
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDrawMenuBar(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserDrawMenuBar[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDrawMenuBar(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x0U, "NtUserDrawMenuBar[null_zero]");
    // win32u!NtUserDrawMenuBarTemp
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDrawMenuBarTemp(bank.LiveWindow<HWND>(), bank.LiveDc<HDC>(), FromBits<const RECT*>(0ULL), InvalidHandle<HMENU>(), InvalidHandle<HFONT>()), 0x0ULL, false, 0x0U, "NtUserDrawMenuBarTemp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserDrawMenuBarTemp(InvalidHandle<HWND>(), InvalidHandle<HDC>(), bank.Scratch<const RECT*>(2U), InvalidHandle<HMENU>(), InvalidHandle<HFONT>()), 0x0ULL, false, 0x0U, "NtUserDrawMenuBarTemp[invalid_handle_scratch]");
    // win32u!NtUserEnableChildWindowDpiMessage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEnableChildWindowDpiMessage(FromBits<HWND>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserEnableChildWindowDpiMessage[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEnableChildWindowDpiMessage(FromBits<HWND>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserEnableChildWindowDpiMessage[null_ptr_flag1]");
    // win32u!NtUserEnableIAMAccess
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEnableIAMAccess(FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserEnableIAMAccess[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEnableIAMAccess(FromBits<const void*>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserEnableIAMAccess[null_ptr_flag1]");
    // win32u!NtUserEnableNonClientDpiScaling
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEnableNonClientDpiScaling(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x0U, "NtUserEnableNonClientDpiScaling[null_zero]");
    // win32u!NtUserEnableResizeLayoutSynchronization
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEnableResizeLayoutSynchronization(FromBits<HWND>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserEnableResizeLayoutSynchronization[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEnableResizeLayoutSynchronization(FromBits<HWND>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserEnableResizeLayoutSynchronization[null_ptr_flag1]");
    // win32u!NtUserEnableScrollBar
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEnableScrollBar(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserEnableScrollBar[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEnableScrollBar(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserEnableScrollBar[null_ptr_flag1]");
    // win32u!NtUserEnableSessionForMMCSS
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserEnableSessionForMMCSS(FromBits<ULongPtr>(0ULL)), { 0x0ULL, 0x1ULL }, "NtUserEnableSessionForMMCSS[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserEnableSessionForMMCSS(FromBits<ULongPtr>(1ULL)), { 0x0ULL, 0x1ULL }, "NtUserEnableSessionForMMCSS[null_ptr_flag1]");
    // win32u!NtUserEnableShellWindowManagementBehavior
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEnableShellWindowManagementBehavior(FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserEnableShellWindowManagementBehavior[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEnableShellWindowManagementBehavior(FromBits<ULongPtr>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserEnableShellWindowManagementBehavior[null_ptr_flag1]");
    // win32u!NtUserEnableWindowGDIScaledDpiMessage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEnableWindowGDIScaledDpiMessage(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserEnableWindowGDIScaledDpiMessage[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEnableWindowGDIScaledDpiMessage(FromBits<HWND>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserEnableWindowGDIScaledDpiMessage[null_ptr_flag1]");
    // win32u!NtUserEnableWindowShellWindowManagementBehavior
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEnableWindowShellWindowManagementBehavior(FromBits<HWND>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserEnableWindowShellWindowManagementBehavior[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEnableWindowShellWindowManagementBehavior(FromBits<HWND>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserEnableWindowShellWindowManagementBehavior[null_ptr_flag1]");
    // win32u!NtUserEndDeferWindowPosEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEndDeferWindowPosEx(InvalidHandle<NtHandle>(), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserEndDeferWindowPosEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEndDeferWindowPosEx(InvalidHandle<NtHandle>(), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserEndDeferWindowPosEx[invalid_handle_scratch]");
    // win32u!NtUserEnumClipboardFormats
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserEnumClipboardFormats(FromBits<std::uint32_t>(1ULL)), { 0x0ULL, 0x1ULL }, "NtUserEnumClipboardFormats[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserEnumClipboardFormats(FromBits<std::uint32_t>(0x7FFFFFFFULL)), { 0x0ULL, 0x1ULL }, "NtUserEnumClipboardFormats[alt_flags_invalid]");
    // win32u!NtUserEvent
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEvent(bank.SizedStruct<const void*>(0U, 256U)), 0x0ULL, false, 0x0U, "NtUserEvent[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserEvent(bank.Scratch<const void*>(0U)), 0x0ULL, false, 0x0U, "NtUserEvent[invalid_handle_scratch]");
    // win32u!NtUserExcludeUpdateRgn
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserExcludeUpdateRgn(InvalidHandle<HDC>(), InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserExcludeUpdateRgn[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserExcludeUpdateRgn(FromBits<HDC>(0ULL), FromBits<HWND>(0ULL)), 0x0ULL, false, 0x0U, "NtUserExcludeUpdateRgn[null_zero]");
    // win32u!NtUserFindWindowEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserFindWindowEx(bank.LiveWindow<HWND>(), bank.LiveWindow<HWND>(), FromBits<void*>(0ULL), bank.SampleAnsiBuf<const char*>(), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserFindWindowEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserFindWindowEx(InvalidHandle<HWND>(), InvalidHandle<HWND>(), bank.Scratch<void*>(2U), bank.EmptyAnsiBuf<const char*>(), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserFindWindowEx[invalid_handle_scratch]");
    // win32u!NtUserFlashWindowEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserFlashWindowEx(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtUserFlashWindowEx[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserFlashWindowEx(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserFlashWindowEx[null_zero]");
    // win32u!NtUserForceWindowToDpiForTest
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserForceWindowToDpiForTest(bank.LiveWindow<HWND>(), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserForceWindowToDpiForTest[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserForceWindowToDpiForTest(InvalidHandle<HWND>(), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserForceWindowToDpiForTest[invalid_handle_scratch]");
}

TEST(Func_Cap3_Win32u, Group_14)
{
    RaiiBank bank;
    // win32u!NtUserGetAncestor
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetAncestor(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetAncestor[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetAncestor(InvalidHandle<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetAncestor[invalid_handle_scratch]");
    // win32u!NtUserGetAppImeLevel
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetAppImeLevel(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "NtUserGetAppImeLevel[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetAppImeLevel(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserGetAppImeLevel[invalid_handle_scratch]");
    // win32u!NtUserGetAtomName
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetAtomName(bank.SampleWideBuf<const wchar_t*>(), bank.SampleWideBuf<const wchar_t*>()), 0x0ULL, false, 0x0U, "NtUserGetAtomName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetAtomName(bank.EmptyWideBuf<const wchar_t*>(), bank.EmptyWideBuf<const wchar_t*>()), 0x0ULL, false, 0x0U, "NtUserGetAtomName[invalid_handle_scratch]");
    // win32u!NtUserGetAutoRotationState
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetAutoRotationState(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "NtUserGetAutoRotationState[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetAutoRotationState(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetAutoRotationState[null_zero]");
    // win32u!NtUserGetCIMSSM
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetCIMSSM(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "NtUserGetCIMSSM[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetCIMSSM(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetCIMSSM[null_zero]");
    // win32u!NtUserGetCPD
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetCPD(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetCPD[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetCPD(InvalidHandle<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetCPD[invalid_handle_scratch]");
    // win32u!NtUserGetCaretPos
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetCaretPos(bank.Scratch<POINT*>(0U)), 0x1ULL, false, 0x0U, "NtUserGetCaretPos[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetCaretPos(FromBits<POINT*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetCaretPos[null_zero]");
    // win32u!NtUserGetClassIcoCur
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetClassIcoCur(bank.LiveWindow<HWND>(), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetClassIcoCur[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetClassIcoCur(InvalidHandle<HWND>(), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetClassIcoCur[invalid_handle_scratch]");
    // win32u!NtUserGetClassInfoEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetClassInfoEx(bank.Scratch<void*>(0U), FromBits<ULongPtr>(1ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserGetClassInfoEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetClassInfoEx(bank.Scratch<void*>(0U), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetClassInfoEx[invalid_handle_scratch]");
    // win32u!NtUserGetClassName
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetClassName(bank.LiveWindow<HWND>(), FromBits<wchar_t*>(0ULL), bank.OutLen<void*>(2U, 0ULL)), 0x0ULL, false, 0x0U, "NtUserGetClassName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetClassName(InvalidHandle<HWND>(), bank.Scratch<wchar_t*>(1U), bank.OutLen<void*>(2U, 0ULL)), 0x0ULL, false, 0x0U, "NtUserGetClassName[invalid_handle_scratch]");
    // win32u!NtUserGetClipboardAccessToken
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetClipboardAccessToken(bank.Scratch<void*>(0U), FromBits<AccessMask>(1ULL)), 0x0ULL, false, 0x0U, "NtUserGetClipboardAccessToken[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetClipboardAccessToken(bank.Scratch<void*>(0U), FromBits<AccessMask>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetClipboardAccessToken[invalid_handle_scratch]");
    // win32u!NtUserGetClipboardData
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetClipboardData(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetClipboardData[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetClipboardData(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetClipboardData[invalid_handle_scratch]");
    // win32u!NtUserGetClipboardMetadata
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetClipboardMetadata(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetClipboardMetadata[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetClipboardMetadata(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetClipboardMetadata[invalid_handle_scratch]");
    // win32u!NtUserGetComboBoxInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetComboBoxInfo(bank.LiveWindow<HWND>(), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetComboBoxInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetComboBoxInfo(InvalidHandle<HWND>(), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetComboBoxInfo[invalid_handle_scratch]");
    // win32u!NtUserGetControlBrush
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetControlBrush(bank.LiveWindow<HWND>(), bank.LiveWindow<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetControlBrush[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetControlBrush(InvalidHandle<HWND>(), InvalidHandle<HWND>(), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtUserGetControlBrush[invalid_handle_scratch]");
    // win32u!NtUserGetControlColor
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetControlColor(bank.LiveWindow<HWND>(), bank.LiveWindow<HWND>(), bank.LiveDc<HDC>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetControlColor[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetControlColor(InvalidHandle<HWND>(), InvalidHandle<HWND>(), InvalidHandle<HDC>(), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtUserGetControlColor[invalid_handle_scratch]");
    // win32u!NtUserGetCurrentDpiInfoForWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetCurrentDpiInfoForWindow(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetCurrentDpiInfoForWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetCurrentDpiInfoForWindow(InvalidHandle<HWND>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetCurrentDpiInfoForWindow[invalid_handle_scratch]");
    // win32u!NtUserGetDC
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetDC(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserGetDC[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetDC(FromBits<HWND>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtUserGetDC[arg0_max]");
    // win32u!NtUserGetDCEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetDCEx(bank.LiveWindow<HWND>(), bank.LiveRegion<HRGN>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetDCEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetDCEx(InvalidHandle<HWND>(), InvalidHandle<HRGN>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserGetDCEx[alt_flags_1]");
    // win32u!NtUserGetDCompositionHwndBitmap
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetDCompositionHwndBitmap(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetDCompositionHwndBitmap[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetDCompositionHwndBitmap(InvalidHandle<HWND>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetDCompositionHwndBitmap[invalid_handle_scratch]");
    // win32u!NtUserGetGuiResources
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetGuiResources(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserGetGuiResources[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetGuiResources(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetGuiResources[invalid_handle_scratch]");
    // win32u!NtUserGetHDevName
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetHDevName(InvalidHandle<NtHandle>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetHDevName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetHDevName(InvalidHandle<NtHandle>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetHDevName[invalid_handle_scratch]");
    // win32u!NtUserGetIconInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetIconInfo(InvalidHandle<NtHandle>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetIconInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetIconInfo(InvalidHandle<NtHandle>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetIconInfo[invalid_handle_scratch]");
    // win32u!NtUserGetIconSize
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetIconSize(InvalidHandle<NtHandle>(), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetIconSize[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetIconSize(InvalidHandle<NtHandle>(), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtUserGetIconSize[invalid_handle_scratch]");
    // win32u!NtUserGetImeHotKey
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetImeHotKey(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtUserGetImeHotKey[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetImeHotKey(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtUserGetImeHotKey[invalid_handle_scratch]");
}

TEST(Func_Cap3_Win32u, Group_15)
{
    RaiiBank bank;
    // win32u!NtUserGetImeInfoEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetImeInfoEx(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserGetImeInfoEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetImeInfoEx(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetImeInfoEx[invalid_handle_scratch]");
    // win32u!NtUserGetInteractiveControlDeviceInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetInteractiveControlDeviceInfo(FromBits<ULongPtr>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetInteractiveControlDeviceInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetInteractiveControlDeviceInfo(FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetInteractiveControlDeviceInfo[invalid_handle_scratch]");
    // win32u!NtUserGetInteractiveControlInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetInteractiveControlInfo(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetInteractiveControlInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetInteractiveControlInfo(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetInteractiveControlInfo[invalid_handle_scratch]");
    // win32u!NtUserGetInteractiveCtrlSupportedWaveforms
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetInteractiveCtrlSupportedWaveforms(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtUserGetInteractiveCtrlSupportedWaveforms[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetInteractiveCtrlSupportedWaveforms(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtUserGetInteractiveCtrlSupportedWaveforms[invalid_handle_scratch]");
    // win32u!NtUserGetKeyNameText
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetKeyNameText(FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(256ULL)), 0x0ULL, false, 0x0U, "NtUserGetKeyNameText[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetKeyNameText(FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetKeyNameText[invalid_handle_scratch]");
    // win32u!NtUserGetLayeredWindowAttributes
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetLayeredWindowAttributes(bank.LiveWindow<HWND>(), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetLayeredWindowAttributes[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetLayeredWindowAttributes(InvalidHandle<HWND>(), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint8_t*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x0U, "NtUserGetLayeredWindowAttributes[invalid_handle_scratch]");
    // win32u!NtUserGetListBoxInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetListBoxInfo(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "NtUserGetListBoxInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetListBoxInfo(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserGetListBoxInfo[invalid_handle_scratch]");
    // win32u!NtUserGetMenuBarInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetMenuBarInfo(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetMenuBarInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetMenuBarInfo(InvalidHandle<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtUserGetMenuBarInfo[invalid_handle_scratch]");
    // win32u!NtUserGetMenuIndex
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetMenuIndex(InvalidHandle<HMENU>(), InvalidHandle<HMENU>()), 0x0ULL, false, 0x0U, "NtUserGetMenuIndex[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetMenuIndex(FromBits<HMENU>(0ULL), FromBits<HMENU>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetMenuIndex[null_zero]");
    // win32u!NtUserGetMenuItemRect
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetMenuItemRect(bank.LiveWindow<HWND>(), InvalidHandle<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<RECT*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetMenuItemRect[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetMenuItemRect(InvalidHandle<HWND>(), InvalidHandle<HMENU>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<RECT*>(3U)), 0x0ULL, false, 0x0U, "NtUserGetMenuItemRect[invalid_handle_scratch]");
    // win32u!NtUserGetMinuserIdForBaseWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetMinuserIdForBaseWindow(InvalidHandle<NtHandle>()), 0x0ULL, false, 0x0U, "NtUserGetMinuserIdForBaseWindow[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetMinuserIdForBaseWindow(FromBits<NtHandle>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetMinuserIdForBaseWindow[null_zero]");
    // win32u!NtUserGetModernAppWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetModernAppWindow(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "NtUserGetModernAppWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetModernAppWindow(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserGetModernAppWindow[invalid_handle_scratch]");
    // win32u!NtUserGetObjectInformation
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetObjectInformation(InvalidHandle<NtHandle>(), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x0U, "NtUserGetObjectInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetObjectInformation(InvalidHandle<NtHandle>(), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x0U, "NtUserGetObjectInformation[invalid_handle_scratch]");
    // win32u!NtUserGetOemBitmapSize
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetOemBitmapSize(FromBits<LongPtr>(1ULL), bank.Scratch<void*>(1U)), 0x1ULL, false, 0x0U, "NtUserGetOemBitmapSize[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetOemBitmapSize(FromBits<LongPtr>(0ULL), bank.Scratch<void*>(1U)), 0x1ULL, false, 0x0U, "NtUserGetOemBitmapSize[invalid_handle_scratch]");
    // win32u!NtUserGetPhysicalDeviceRect
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetPhysicalDeviceRect(FromBits<ULongPtr>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetPhysicalDeviceRect[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetPhysicalDeviceRect(FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetPhysicalDeviceRect[invalid_handle_scratch]");
    // win32u!NtUserGetProcessDefaultLayout
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetProcessDefaultLayout(bank.Scratch<std::uint32_t*>(0U)), 0x1ULL, false, 0x0U, "NtUserGetProcessDefaultLayout[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetProcessDefaultLayout(FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetProcessDefaultLayout[null_zero]");
    // win32u!NtUserGetProcessUIContextInformation
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetProcessUIContextInformation(InvalidHandle<NtHandle>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetProcessUIContextInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetProcessUIContextInformation(InvalidHandle<NtHandle>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetProcessUIContextInformation[invalid_handle_scratch]");
    // win32u!NtUserGetProp
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetProp(bank.LiveWindow<HWND>(), bank.SampleWideBuf<const wchar_t*>()), 0x0ULL, false, 0x0U, "NtUserGetProp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetProp(InvalidHandle<HWND>(), bank.EmptyWideBuf<const wchar_t*>()), 0x0ULL, false, 0x0U, "NtUserGetProp[invalid_handle_scratch]");
    // win32u!NtUserGetProp2
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetProp2(bank.LiveWindow<HWND>(), bank.SampleAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "NtUserGetProp2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetProp2(InvalidHandle<HWND>(), bank.EmptyAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "NtUserGetProp2[invalid_handle_scratch]");
    // win32u!NtUserGetQueueStatus
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetQueueStatus(0U), 0x0ULL, false, 0x0U, "NtUserGetQueueStatus[zero_mask]");
    bank.ResetError();
    {
        const auto qsAll = NT::InvokeNtUserGetQueueStatus(0x04FFU);
        ASSERT_TRUE(qsAll.has_value()) << "NtUserGetQueueStatus[all_input_mask]";
        EXPECT_EQ(static_cast<std::uint32_t>(*qsAll) & ~0x04FF04FFU, 0U) << "NtUserGetQueueStatus[all_input_mask]";
    }
    // win32u!NtUserGetResizeDCompositionSynchronizationObject
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetResizeDCompositionSynchronizationObject(FromBits<HWND>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetResizeDCompositionSynchronizationObject[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetResizeDCompositionSynchronizationObject(FromBits<HWND>(0ULL), bank.Scratch<void*>(1U)), 0x1ULL, false, 0x0U, "NtUserGetResizeDCompositionSynchronizationObject[null_first_out_scratch]");
    // win32u!NtUserGetSharedWindowData
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetSharedWindowData(FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserGetSharedWindowData[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetSharedWindowData(FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtUserGetSharedWindowData[alt_flags_invalid]");
    // win32u!NtUserGetSysMenuOffset
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetSysMenuOffset(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "NtUserGetSysMenuOffset[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetSysMenuOffset(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserGetSysMenuOffset[invalid_handle_scratch]");
    // win32u!NtUserGetSystemContentRects
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetSystemContentRects(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x1ULL, false, 0x0U, "NtUserGetSystemContentRects[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetSystemContentRects(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetSystemContentRects[null_zero]");
    // win32u!NtUserGetSystemDpiForProcess
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetSystemDpiForProcess(InvalidHandle<NtHandle>()), 0x0ULL, false, 0x0U, "NtUserGetSystemDpiForProcess[invalid_handle_scratch]");
}

TEST(Func_Cap3_Win32u, Group_16)
{
    RaiiBank bank;
    // win32u!NtUserGetSystemMenu
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetSystemMenu(bank.LiveWindow<HWND>(), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetSystemMenu[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetSystemMenu(InvalidHandle<HWND>(), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetSystemMenu[invalid_handle_scratch]");
    // win32u!NtUserGetThreadState
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetThreadState(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserGetThreadState[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetThreadState(FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtUserGetThreadState[alt_flags_invalid]");
    // win32u!NtUserGetTitleBarInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetTitleBarInfo(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetTitleBarInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetTitleBarInfo(InvalidHandle<HWND>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserGetTitleBarInfo[invalid_handle_scratch]");
    // win32u!NtUserGetUniformSpaceMapping
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetUniformSpaceMapping(FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetUniformSpaceMapping[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGetUniformSpaceMapping(FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserGetUniformSpaceMapping[null_ptr_flag1]");
    // win32u!NtUserGhostWindowFromHungWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGhostWindowFromHungWindow(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "NtUserGhostWindowFromHungWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserGhostWindowFromHungWindow(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserGhostWindowFromHungWindow[invalid_handle_scratch]");
    // win32u!NtUserHideCaret
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserHideCaret(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "NtUserHideCaret[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserHideCaret(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserHideCaret[invalid_handle_scratch]");
    // win32u!NtUserHiliteMenuItem
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserHiliteMenuItem(bank.LiveWindow<HWND>(), InvalidHandle<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserHiliteMenuItem[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserHiliteMenuItem(InvalidHandle<HWND>(), InvalidHandle<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserHiliteMenuItem[invalid_handle_scratch]");
    // win32u!NtUserHungWindowFromGhostWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserHungWindowFromGhostWindow(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "NtUserHungWindowFromGhostWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserHungWindowFromGhostWindow(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserHungWindowFromGhostWindow[invalid_handle_scratch]");
    // win32u!NtUserHwndQueryRedirectionInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserHwndQueryRedirectionInfo(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserHwndQueryRedirectionInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserHwndQueryRedirectionInfo(InvalidHandle<HWND>(), bank.Scratch<void*>(1U), bank.Scratch<const void*>(2U), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserHwndQueryRedirectionInfo[invalid_handle_scratch]");
    // win32u!NtUserHwndSetRedirectionInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserHwndSetRedirectionInfo(FromBits<HWND>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserHwndSetRedirectionInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserHwndSetRedirectionInfo(FromBits<HWND>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserHwndSetRedirectionInfo[null_ptr_flag1]");
    // win32u!NtUserInitThreadCoreMessagingIocp2
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserInitThreadCoreMessagingIocp2(FromBits<HWND>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserInitThreadCoreMessagingIocp2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserInitThreadCoreMessagingIocp2(FromBits<HWND>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserInitThreadCoreMessagingIocp2[null_first_out_scratch]");
    // win32u!NtUserInitialize
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserInitialize(FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC0000001ULL, false, 0x0U, "NtUserInitialize[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserInitialize(FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0xC0000001ULL, false, 0x0U, "NtUserInitialize[null_ptr_flag1]");
    // win32u!NtUserInitializeClientPfnArrays
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserInitializeClientPfnArrays(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserInitializeClientPfnArrays[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserInitializeClientPfnArrays(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserInitializeClientPfnArrays[null_ptr_flag1]");
    // win32u!NtUserInteractiveControlQueryUsage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserInteractiveControlQueryUsage(FromBits<std::uint32_t>(1ULL), FromBits<std::uint16_t>(1ULL), FromBits<std::uint16_t>(1ULL), FromBits<std::uint16_t>(1ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "NtUserInteractiveControlQueryUsage[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserInteractiveControlQueryUsage(FromBits<std::uint32_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "NtUserInteractiveControlQueryUsage[invalid_handle_scratch]");
    // win32u!NtUserInternalToUnicode
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserInternalToUnicode(FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserInternalToUnicode[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserInternalToUnicode(FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtUserInternalToUnicode[alt_flags_invalid]");
    // win32u!NtUserInvalidateRgn
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserInvalidateRgn(InvalidHandle<HWND>(), InvalidHandle<HRGN>(), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtUserInvalidateRgn[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserInvalidateRgn(FromBits<HWND>(0ULL), FromBits<HRGN>(0ULL), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtUserInvalidateRgn[null_zero]");
    // win32u!NtUserIsChildWindowDpiMessageEnabled
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserIsChildWindowDpiMessageEnabled(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x0U, "NtUserIsChildWindowDpiMessageEnabled[null_zero]");
    // win32u!NtUserIsClipboardFormatAvailable
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserIsClipboardFormatAvailable(FromBits<std::uint32_t>(1ULL)), { 0x0ULL, 0x1ULL }, "NtUserIsClipboardFormatAvailable[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserIsClipboardFormatAvailable(FromBits<std::uint32_t>(0x7FFFFFFFULL)), { 0x0ULL, 0x1ULL }, "NtUserIsClipboardFormatAvailable[alt_flags_invalid]");
    // win32u!NtUserIsInterceptWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserIsInterceptWindow(bank.LiveWindow<HWND>(), FromBits<WinBool*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserIsInterceptWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserIsInterceptWindow(InvalidHandle<HWND>(), bank.Scratch<WinBool*>(1U)), 0x0ULL, false, 0x0U, "NtUserIsInterceptWindow[invalid_handle_scratch]");
    // win32u!NtUserIsTopLevelWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserIsTopLevelWindow(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "NtUserIsTopLevelWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserIsTopLevelWindow(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserIsTopLevelWindow[invalid_handle_scratch]");
    // win32u!NtUserLayoutCompleted
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserLayoutCompleted(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserLayoutCompleted[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserLayoutCompleted(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x0U, "NtUserLayoutCompleted[null_zero]");
    // win32u!NtUserLogicalToPhysicalDpiPointForWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserLogicalToPhysicalDpiPointForWindow(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserLogicalToPhysicalDpiPointForWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserLogicalToPhysicalDpiPointForWindow(InvalidHandle<HWND>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserLogicalToPhysicalDpiPointForWindow[invalid_handle_scratch]");
    // win32u!NtUserMNDragOver
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserMNDragOver(bank.Scratch<POINT*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserMNDragOver[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserMNDragOver(FromBits<POINT*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserMNDragOver[null_zero]");
    // win32u!NtUserMagGetContextInformation
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserMagGetContextInformation(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserMagGetContextInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserMagGetContextInformation(InvalidHandle<HWND>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtUserMagGetContextInformation[invalid_handle_scratch]");
    // win32u!NtUserMagSetContextInformation
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserMagSetContextInformation(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserMagSetContextInformation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserMagSetContextInformation(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserMagSetContextInformation[null_ptr_flag1]");
}

TEST(Func_Cap3_Win32u, Group_17)
{
    RaiiBank bank;
    // win32u!NtUserMapPointsByVisualIdentifier
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserMapPointsByVisualIdentifier(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "NtUserMapPointsByVisualIdentifier[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserMapPointsByVisualIdentifier(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserMapPointsByVisualIdentifier[null_ptr_flag1]");
    // win32u!NtUserMapVirtualKeyEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserMapVirtualKeyEx(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<NtHandle>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserMapVirtualKeyEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserMapVirtualKeyEx(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<NtHandle>(0ULL), FromBits<ULongPtr>(1ULL)), 0x1BULL, false, 0x0U, "NtUserMapVirtualKeyEx[null_ptr_flag1]");
    // win32u!NtUserMinInitialize
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserMinInitialize(FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserMinInitialize[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserMinInitialize(FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserMinInitialize[null_ptr_flag1]");
    // win32u!NtUserMinMaximize
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserMinMaximize(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserMinMaximize[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserMinMaximize(InvalidHandle<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserMinMaximize[invalid_handle_scratch]");
    // win32u!NtUserNotifyIMEStatus
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserNotifyIMEStatus(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserNotifyIMEStatus[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserNotifyIMEStatus(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserNotifyIMEStatus[null_ptr_flag1]");
    // win32u!NtUserNotifyOverlayWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserNotifyOverlayWindow(FromBits<HWND>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserNotifyOverlayWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserNotifyOverlayWindow(FromBits<HWND>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserNotifyOverlayWindow[null_ptr_flag1]");
    // win32u!NtUserNotifyWinEvent
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserNotifyWinEvent(FromBits<std::uint32_t>(0ULL), FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserNotifyWinEvent[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserNotifyWinEvent(FromBits<std::uint32_t>(1ULL), FromBits<HWND>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserNotifyWinEvent[null_ptr_flag1]");
    // win32u!NtUserPaintMenuBar
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserPaintMenuBar(bank.LiveWindow<HWND>(), bank.LiveDc<HDC>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserPaintMenuBar[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserPaintMenuBar(InvalidHandle<HWND>(), InvalidHandle<HDC>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserPaintMenuBar[invalid_handle_scratch]");
    // win32u!NtUserPeekMessage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserPeekMessage(FromBits<void*>(0ULL), FromBits<void*>(0ULL), InvalidHandle<NtHandle>(), InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), FromBits<LARGE_INTEGER*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserPeekMessage[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserPeekMessage(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), InvalidHandle<NtHandle>(), InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<LARGE_INTEGER*>(5U)), 0x0ULL, false, 0x0U, "NtUserPeekMessage[invalid_handle_scratch]");
    // win32u!NtUserPhysicalToLogicalDpiPointForWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserPhysicalToLogicalDpiPointForWindow(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserPhysicalToLogicalDpiPointForWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserPhysicalToLogicalDpiPointForWindow(InvalidHandle<HWND>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserPhysicalToLogicalDpiPointForWindow[invalid_handle_scratch]");
    // win32u!NtUserPrintWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserPrintWindow(bank.LiveWindow<HWND>(), bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserPrintWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserPrintWindow(InvalidHandle<HWND>(), InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserPrintWindow[invalid_handle_scratch]");
    // win32u!NtUserProcessConnect
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserProcessConnect(InvalidHandle<NtHandle>(), FromBits<SizeT>(0ULL), FromBits<void*>(0ULL)), 0xC0000001ULL, false, 0x0U, "NtUserProcessConnect[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserProcessConnect(InvalidHandle<NtHandle>(), FromBits<SizeT>(0ULL), bank.Scratch<void*>(2U)), 0xC0000001ULL, false, 0x0U, "NtUserProcessConnect[invalid_handle_scratch]");
    // win32u!NtUserProcessInkFeedbackCommand
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserProcessInkFeedbackCommand(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::uint32_t>(256ULL)), 0x0ULL, false, 0x0U, "NtUserProcessInkFeedbackCommand[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserProcessInkFeedbackCommand(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserProcessInkFeedbackCommand[invalid_handle_scratch]");
    // win32u!NtUserQueryWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserQueryWindow(InvalidHandle<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserQueryWindow[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserQueryWindow(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserQueryWindow[null_zero]");
    // win32u!NtUserRaiseLowerShellWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRaiseLowerShellWindow(FromBits<HWND>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRaiseLowerShellWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRaiseLowerShellWindow(FromBits<HWND>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserRaiseLowerShellWindow[null_ptr_flag1]");
    // win32u!NtUserRealInternalGetMessage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRealInternalGetMessage(FromBits<void*>(0ULL), FromBits<void*>(0ULL), InvalidHandle<NtHandle>(), InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRealInternalGetMessage[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRealInternalGetMessage(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), InvalidHandle<NtHandle>(), InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRealInternalGetMessage[invalid_handle_scratch]");
    // win32u!NtUserRealWaitMessageEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRealWaitMessageEx(FromBits<std::uint32_t>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserRealWaitMessageEx[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRealWaitMessageEx(FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtUserRealWaitMessageEx[null_ptr_invalid_flag]");
    // win32u!NtUserRealizePalette
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRealizePalette(bank.LiveDc<HDC>()), 0x0ULL, false, 0x0U, "NtUserRealizePalette[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRealizePalette(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtUserRealizePalette[invalid_handle_scratch]");
    // win32u!NtUserRedrawFrame
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRedrawFrame(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserRedrawFrame[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRedrawFrame(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRedrawFrame[null_zero]");
    // win32u!NtUserRedrawTitle
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRedrawTitle(InvalidHandle<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRedrawTitle[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRedrawTitle(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRedrawTitle[null_zero]");
    // win32u!NtUserRedrawWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRedrawWindow(InvalidHandle<HWND>(), bank.Scratch<const RECT*>(1U), InvalidHandle<HRGN>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRedrawWindow[invalid_handle_scratch]");
    // win32u!NtUserRegisterBSDRWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterBSDRWindow(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterBSDRWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterBSDRWindow(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterBSDRWindow[null_ptr_flag1]");
    // win32u!NtUserRegisterClassExWOW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterClassExWOW(FromBits<void*>(0ULL), FromBits<UnicodeString*>(0ULL), FromBits<UnicodeString*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterClassExWOW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterClassExWOW(FromBits<void*>(0ULL), FromBits<UnicodeString*>(0ULL), FromBits<UnicodeString*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint16_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterClassExWOW[null_ptr_flag1]");
    // win32u!NtUserRegisterCloakedNotification
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterCloakedNotification(FromBits<HWND>(0ULL), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterCloakedNotification[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterCloakedNotification(FromBits<HWND>(0ULL), FromBits<WinBool>(1ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterCloakedNotification[null_ptr_flag1]");
    // win32u!NtUserRegisterEdgy
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterEdgy(FromBits<ULongPtr>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterEdgy[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterEdgy(FromBits<ULongPtr>(1ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterEdgy[null_ptr_flag1]");
}

TEST(Func_Cap3_Win32u, Group_18)
{
    RaiiBank bank;
    // win32u!NtUserRegisterErrorReportingDialog
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterErrorReportingDialog(FromBits<HWND>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterErrorReportingDialog[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterErrorReportingDialog(FromBits<HWND>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterErrorReportingDialog[null_ptr_flag1]");
    // win32u!NtUserRegisterForTooltipDismissNotification
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterForTooltipDismissNotification(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterForTooltipDismissNotification[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterForTooltipDismissNotification(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterForTooltipDismissNotification[null_ptr_flag1]");
    // win32u!NtUserRegisterHotKey
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserRegisterHotKey(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0x0ULL, 0x1ULL }, "NtUserRegisterHotKey[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserRegisterHotKey(FromBits<HWND>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), { 0x0ULL, 0x1ULL }, "NtUserRegisterHotKey[null_ptr_flag1]");
    // win32u!NtUserRegisterLogonProcess
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterLogonProcess(FromBits<ULongPtr>(0ULL), FromBits<const std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterLogonProcess[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterLogonProcess(FromBits<ULongPtr>(1ULL), FromBits<const std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterLogonProcess[null_ptr_flag1]");
    // win32u!NtUserRegisterManipulationThread
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterManipulationThread(FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterManipulationThread[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterManipulationThread(FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterManipulationThread[null_ptr_flag1]");
    // win32u!NtUserRegisterServicesProcess
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterServicesProcess(FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterServicesProcess[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterServicesProcess(FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterServicesProcess[null_ptr_flag1]");
    // win32u!NtUserRegisterWindowArrangementCallout
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterWindowArrangementCallout(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterWindowArrangementCallout[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterWindowArrangementCallout(FromBits<HWND>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterWindowArrangementCallout[null_ptr_flag1]");
    // win32u!NtUserRegisterWindowMessage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserRegisterWindowMessage(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserRegisterWindowMessage[null_zero]");
    // win32u!NtUserReplyMessage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserReplyMessage(FromBits<LongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserReplyMessage[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserReplyMessage(FromBits<LongPtr>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtUserReplyMessage[alt_flags_invalid]");
    // win32u!NtUserReportInertia
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserReportInertia(bank.LiveWindow<HWND>(), FromBits<NtBoolean>(0ULL), bank.LiveWindow<HWND>(), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserReportInertia[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserReportInertia(InvalidHandle<HWND>(), FromBits<NtBoolean>(0ULL), InvalidHandle<HWND>(), bank.Scratch<const void*>(3U), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "NtUserReportInertia[invalid_handle_scratch]");
    // win32u!NtUserSBGetParms
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSBGetParms(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSBGetParms[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSBGetParms(InvalidHandle<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtUserSBGetParms[invalid_handle_scratch]");
    // win32u!NtUserScaleSystemMetricForDPIWithoutCache
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserScaleSystemMetricForDPIWithoutCache(FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtUserScaleSystemMetricForDPIWithoutCache[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserScaleSystemMetricForDPIWithoutCache(FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserScaleSystemMetricForDPIWithoutCache[null_zero]");
    // win32u!NtUserScrollDC
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserScrollDC(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const RECT*>(3U), bank.Scratch<const RECT*>(4U), InvalidHandle<HRGN>(), bank.Scratch<RECT*>(6U)), 0x0ULL, false, 0x0U, "NtUserScrollDC[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserScrollDC(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const RECT*>(0ULL), FromBits<const RECT*>(0ULL), FromBits<HRGN>(0ULL), FromBits<RECT*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserScrollDC[null_zero]");
    // win32u!NtUserScrollWindowEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserScrollWindowEx(InvalidHandle<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const RECT*>(3U), bank.Scratch<const RECT*>(4U), InvalidHandle<HRGN>(), bank.Scratch<RECT*>(6U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserScrollWindowEx[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserScrollWindowEx(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const RECT*>(0ULL), FromBits<const RECT*>(0ULL), FromBits<HRGN>(0ULL), FromBits<RECT*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserScrollWindowEx[null_zero]");
    // win32u!NtUserSelectPalette
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSelectPalette(bank.LiveDc<HDC>(), InvalidHandle<HPALETTE>(), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSelectPalette[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSelectPalette(InvalidHandle<HDC>(), InvalidHandle<HPALETTE>(), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSelectPalette[invalid_handle_scratch]");
    // win32u!NtUserSendEventMessage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSendEventMessage(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSendEventMessage[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSendEventMessage(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSendEventMessage[null_ptr_flag1]");
    // win32u!NtUserSendInteractiveControlHapticsReport
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSendInteractiveControlHapticsReport(FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSendInteractiveControlHapticsReport[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSendInteractiveControlHapticsReport(FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSendInteractiveControlHapticsReport[null_ptr_flag1]");
    // win32u!NtUserSetActivationFilter
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetActivationFilter(FromBits<HWND>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetActivationFilter[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetActivationFilter(FromBits<HWND>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetActivationFilter[null_ptr_flag1]");
    // win32u!NtUserSetAppImeLevel
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetAppImeLevel(FromBits<HWND>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetAppImeLevel[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetAppImeLevel(FromBits<HWND>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserSetAppImeLevel[null_first_out_scratch]");
    // win32u!NtUserSetCalibrationData
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetCalibrationData(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetCalibrationData[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetCalibrationData(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetCalibrationData[null_ptr_flag1]");
    // win32u!NtUserSetCaretBlinkTime
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserSetCaretBlinkTime(FromBits<std::uint32_t>(0ULL)), { 0x0ULL, 0x1ULL }, "NtUserSetCaretBlinkTime[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserSetCaretBlinkTime(FromBits<std::uint32_t>(1ULL)), { 0x0ULL, 0x1ULL }, "NtUserSetCaretBlinkTime[null_ptr_flag1]");
    // win32u!NtUserSetCaretPos
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserSetCaretPos(FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), { 0x0ULL, 0x1ULL }, "NtUserSetCaretPos[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserSetCaretPos(FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL)), { 0x0ULL, 0x1ULL }, "NtUserSetCaretPos[null_ptr_flag1]");
    // win32u!NtUserSetClassLong
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetClassLong(FromBits<HWND>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<NtHandle*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetClassLong[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetClassLong(FromBits<HWND>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<NtHandle*>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetClassLong[null_ptr_flag1]");
    // win32u!NtUserSetClassLongPtr
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetClassLongPtr(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetClassLongPtr[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetClassLongPtr(FromBits<HWND>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetClassLongPtr[null_ptr_flag1]");
    // win32u!NtUserSetClassWord
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetClassWord(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint16_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetClassWord[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetClassWord(FromBits<HWND>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint16_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetClassWord[null_ptr_flag1]");
}

TEST(Func_Cap3_Win32u, Group_19)
{
    RaiiBank bank;
    // win32u!NtUserSetCoreWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetCoreWindow(FromBits<HWND>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetCoreWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetCoreWindow(FromBits<HWND>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtUserSetCoreWindow[null_first_out_scratch]");
    // win32u!NtUserSetCoreWindowPartner
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetCoreWindowPartner(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<NtHandle>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetCoreWindowPartner[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetCoreWindowPartner(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<NtHandle>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetCoreWindowPartner[null_ptr_flag1]");
    // win32u!NtUserSetCoveredWindowStates
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetCoveredWindowStates(FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetCoveredWindowStates[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetCoveredWindowStates(FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetCoveredWindowStates[null_ptr_flag1]");
    // win32u!NtUserSetDialogControlDpiChangeBehavior
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetDialogControlDpiChangeBehavior(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetDialogControlDpiChangeBehavior[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetDialogControlDpiChangeBehavior(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetDialogControlDpiChangeBehavior[null_ptr_flag1]");
    // win32u!NtUserSetDoubleClickTime
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserSetDoubleClickTime(FromBits<std::uint32_t>(0ULL)), { 0x0ULL, 0x1ULL }, "NtUserSetDoubleClickTime[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserSetDoubleClickTime(FromBits<std::uint32_t>(1ULL)), { 0x0ULL, 0x1ULL }, "NtUserSetDoubleClickTime[null_ptr_flag1]");
    // win32u!NtUserSetDpiForWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetDpiForWindow(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetDpiForWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetDpiForWindow(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetDpiForWindow[null_ptr_flag1]");
    // win32u!NtUserSetFeatureReportResponse
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetFeatureReportResponse(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetFeatureReportResponse[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetFeatureReportResponse(FromBits<NtHandle>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetFeatureReportResponse[null_ptr_flag1]");
    // win32u!NtUserSetImeHotKey
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetImeHotKey(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKL>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetImeHotKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetImeHotKey(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<HKL>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetImeHotKey[null_ptr_flag1]");
    // win32u!NtUserSetImeInfoEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetImeInfoEx(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetImeInfoEx[null_zero]");
    // win32u!NtUserSetInternalWindowPos
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetInternalWindowPos(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetInternalWindowPos[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetInternalWindowPos(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetInternalWindowPos[null_ptr_flag1]");
    // win32u!NtUserSetLayeredWindowAttributes
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetLayeredWindowAttributes(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetLayeredWindowAttributes[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetLayeredWindowAttributes(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint8_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetLayeredWindowAttributes[null_ptr_flag1]");
    // win32u!NtUserSetMenu
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetMenu(FromBits<HWND>(0ULL), FromBits<HMENU>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetMenu[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetMenu(FromBits<HWND>(0ULL), FromBits<HMENU>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetMenu[null_ptr_flag1]");
    // win32u!NtUserSetMirrorRendering
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetMirrorRendering(FromBits<HWND>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetMirrorRendering[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetMirrorRendering(FromBits<HWND>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetMirrorRendering[null_ptr_flag1]");
    // win32u!NtUserSetObjectInformation
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetObjectInformation(FromBits<NtHandle>(0ULL), FromBits<void**>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetObjectInformation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetObjectInformation(FromBits<NtHandle>(0ULL), FromBits<void**>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetObjectInformation[null_ptr_flag1]");
    // win32u!NtUserSetProcessRestrictionExemption
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserSetProcessRestrictionExemption(FromBits<WinBool>(0ULL)), { 0x0ULL, 0x1ULL }, "NtUserSetProcessRestrictionExemption[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserSetProcessRestrictionExemption(FromBits<WinBool>(1ULL)), { 0x0ULL, 0x1ULL }, "NtUserSetProcessRestrictionExemption[null_ptr_flag1]");
    // win32u!NtUserSetProp
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetProp(FromBits<HWND>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<NtHandle>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetProp[null_zero]");
    // win32u!NtUserSetScrollInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetScrollInfo(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetScrollInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetScrollInfo(FromBits<HWND>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<const void*>(0ULL), FromBits<WinBool>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetScrollInfo[null_ptr_flag1]");
    // win32u!NtUserSetSharedWindowData
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetSharedWindowData(FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetSharedWindowData[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetSharedWindowData(FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetSharedWindowData[null_ptr_flag1]");
    // win32u!NtUserSetThreadLayoutHandles
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetThreadLayoutHandles(FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetThreadLayoutHandles[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetThreadLayoutHandles(FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetThreadLayoutHandles[null_ptr_flag1]");
    // win32u!NtUserSetThreadQueueMergeSetting
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetThreadQueueMergeSetting(FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetThreadQueueMergeSetting[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetThreadQueueMergeSetting(FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetThreadQueueMergeSetting[null_ptr_flag1]");
    // win32u!NtUserSetThreadState
    CbNt::Testing::ExpectValNe(NT::InvokeNtUserSetThreadState(0U, 0U), 0xFFFFFFFFFFFFFFFFULL, "NtUserSetThreadState[query_1]");
    CbNt::Testing::ExpectValNe(NT::InvokeNtUserSetThreadState(0U, 0U), 0xFFFFFFFFFFFFFFFFULL, "NtUserSetThreadState[query_2]");
    // win32u!NtUserSetUserObjectCapability
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetUserObjectCapability(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetUserObjectCapability[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetUserObjectCapability(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetUserObjectCapability[null_ptr_flag1]");
    // win32u!NtUserSetVisible
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetVisible(FromBits<HWND>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSetVisible[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSetVisible(FromBits<HWND>(0ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserSetVisible[null_ptr_flag1]");
    // win32u!NtUserShellMigrateWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserShellMigrateWindow(bank.LiveWindow<HWND>(), InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserShellMigrateWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserShellMigrateWindow(InvalidHandle<HWND>(), InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserShellMigrateWindow[invalid_handle_scratch]");
    // win32u!NtUserShellRegisterHotKey
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserShellRegisterHotKey(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HWND>(0ULL)), { 0x0ULL, 0x1ULL }, "NtUserShellRegisterHotKey[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserShellRegisterHotKey(FromBits<HWND>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<HWND>(0ULL)), { 0x0ULL, 0x1ULL }, "NtUserShellRegisterHotKey[null_ptr_flag1]");
}

TEST(Func_Cap3_Win32u, Group_20)
{
    RaiiBank bank;
    // win32u!NtUserShowCaret
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserShowCaret(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "NtUserShowCaret[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserShowCaret(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserShowCaret[invalid_handle_scratch]");
    // win32u!NtUserShowOwnedPopups
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserShowOwnedPopups(FromBits<HWND>(0ULL), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtUserShowOwnedPopups[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserShowOwnedPopups(FromBits<HWND>(0ULL), FromBits<WinBool>(1ULL)), 0x0ULL, false, 0x0U, "NtUserShowOwnedPopups[null_ptr_flag1]");
    // win32u!NtUserShowScrollBar
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserShowScrollBar(InvalidHandle<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtUserShowScrollBar[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserShowScrollBar(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtUserShowScrollBar[null_zero]");
    // win32u!NtUserShowWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserShowWindow(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserShowWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserShowWindow(InvalidHandle<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserShowWindow[invalid_handle_scratch]");
    // win32u!NtUserShowWindowAsync
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserShowWindowAsync(InvalidHandle<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserShowWindowAsync[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserShowWindowAsync(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserShowWindowAsync[null_zero]");
    // win32u!NtUserSignalRedirectionStartComplete
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSignalRedirectionStartComplete(), 0x0ULL, false, 0x0U, "NtUserSignalRedirectionStartComplete[zero_arg_idempotent]");
    // win32u!NtUserSlicerControl
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSlicerControl(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSlicerControl[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSlicerControl(InvalidHandle<HWND>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSlicerControl[invalid_handle_scratch]");
    // win32u!NtUserStopAndEndInertia
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserStopAndEndInertia(FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtUserStopAndEndInertia[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserStopAndEndInertia(FromBits<ULongPtr>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserStopAndEndInertia[null_ptr_flag1]");
    // win32u!NtUserSwitchToThisWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSwitchToThisWindow(bank.LiveWindow<HWND>(), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSwitchToThisWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserSwitchToThisWindow(InvalidHandle<HWND>(), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtUserSwitchToThisWindow[invalid_handle_scratch]");
    // win32u!NtUserThunkedMenuInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserThunkedMenuInfo(InvalidHandle<HMENU>(), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserThunkedMenuInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserThunkedMenuInfo(InvalidHandle<HMENU>(), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x0U, "NtUserThunkedMenuInfo[invalid_handle_scratch]");
    // win32u!NtUserThunkedMenuItemInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserThunkedMenuItemInfo(InvalidHandle<HMENU>(), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "NtUserThunkedMenuItemInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserThunkedMenuItemInfo(InvalidHandle<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserThunkedMenuItemInfo[invalid_handle_scratch]");
    // win32u!NtUserToUnicodeEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserToUnicodeEx(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const std::uint8_t*>(2U, 256U), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKL>(0ULL)), 0x0ULL, false, 0x0U, "NtUserToUnicodeEx[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserToUnicodeEx(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKL>(0ULL)), 0x0ULL, false, 0x0U, "NtUserToUnicodeEx[invalid_handle_scratch]");
    // win32u!NtUserTrackPopupMenuEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserTrackPopupMenuEx(FromBits<HMENU>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HWND>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserTrackPopupMenuEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserTrackPopupMenuEx(FromBits<HMENU>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<HWND>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserTrackPopupMenuEx[null_ptr_flag1]");
    // win32u!NtUserTransformPoint
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserTransformPoint(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<NtHandle>()), 0x0ULL, false, 0x0U, "NtUserTransformPoint[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserTransformPoint(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<NtHandle>()), 0x0ULL, false, 0x0U, "NtUserTransformPoint[invalid_handle_scratch]");
    // win32u!NtUserTransformRect
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserTransformRect(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<NtHandle>()), 0x0ULL, false, 0x0U, "NtUserTransformRect[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserTransformRect(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<NtHandle>()), 0x0ULL, false, 0x0U, "NtUserTransformRect[invalid_handle_scratch]");
    // win32u!NtUserTranslateAccelerator
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserTranslateAccelerator(bank.LiveWindow<HWND>(), FromBits<HACCEL>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserTranslateAccelerator[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserTranslateAccelerator(InvalidHandle<HWND>(), FromBits<HACCEL>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtUserTranslateAccelerator[invalid_handle_scratch]");
    // win32u!NtUserTranslateMessage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserTranslateMessage(bank.SizedStruct<const void*>(0U, 256U), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserTranslateMessage[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserTranslateMessage(bank.Scratch<const void*>(0U), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserTranslateMessage[invalid_handle_scratch]");
    // win32u!NtUserUnregisterClass
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserUnregisterClass(FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserUnregisterClass[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserUnregisterClass(FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtUserUnregisterClass[null_ptr_flag1]");
    // win32u!NtUserUnregisterSessionPort
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserUnregisterSessionPort(), 0x0ULL, false, 0x0U, "NtUserUnregisterSessionPort[zero_arg_idempotent]");
    // win32u!NtUserUpdateClientRect
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserUpdateClientRect(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserUpdateClientRect[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserUpdateClientRect(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x0U, "NtUserUpdateClientRect[null_zero]");
    // win32u!NtUserUpdateLayeredWindow
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserUpdateLayeredWindow(bank.LiveWindow<HWND>(), bank.LiveDc<HDC>(), FromBits<void*>(0ULL), bank.OutLen<void*>(3U, 0ULL), bank.LiveDc<HDC>(), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), bank.OutLen<void*>(7U, 0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserUpdateLayeredWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserUpdateLayeredWindow(InvalidHandle<HWND>(), InvalidHandle<HDC>(), bank.Scratch<void*>(2U), bank.OutLen<void*>(3U, 0ULL), InvalidHandle<HDC>(), bank.Scratch<void*>(5U), FromBits<ULongPtr>(0ULL), bank.OutLen<void*>(7U, 0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserUpdateLayeredWindow[invalid_handle_scratch]");
    // win32u!NtUserUpdatePerUserSystemParameters
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserUpdatePerUserSystemParameters(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtUserUpdatePerUserSystemParameters[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserUpdatePerUserSystemParameters(FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "NtUserUpdatePerUserSystemParameters[alt_flags_invalid]");
    // win32u!NtUserUpdateWindowTrackingInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserUpdateWindowTrackingInfo(bank.LiveWindow<HWND>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserUpdateWindowTrackingInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserUpdateWindowTrackingInfo(InvalidHandle<HWND>(), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "NtUserUpdateWindowTrackingInfo[invalid_handle_scratch]");
    // win32u!NtUserUpdateWindows
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserUpdateWindows(InvalidHandle<HWND>(), InvalidHandle<HRGN>()), 0x0ULL, false, 0x0U, "NtUserUpdateWindows[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserUpdateWindows(FromBits<HWND>(0ULL), FromBits<HRGN>(0ULL)), 0x0ULL, false, 0x0U, "NtUserUpdateWindows[null_zero]");
    // win32u!NtUserUserHandleGrantAccess
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserUserHandleGrantAccess(InvalidHandle<NtHandle>(), InvalidHandle<NtHandle>(), FromBits<WinBool>(1ULL)), 0x0ULL, false, 0x0U, "NtUserUserHandleGrantAccess[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserUserHandleGrantAccess(InvalidHandle<NtHandle>(), InvalidHandle<NtHandle>(), FromBits<WinBool>(0ULL)), 0x0ULL, false, 0x0U, "NtUserUserHandleGrantAccess[invalid_handle_scratch]");
}

TEST(Func_Cap3_Win32u, Group_21)
{
    RaiiBank bank;
    // win32u!NtUserValidateHandleSecure
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserValidateHandleSecure(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "NtUserValidateHandleSecure[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserValidateHandleSecure(InvalidHandle<HWND>()), 0x0ULL, false, 0x0U, "NtUserValidateHandleSecure[invalid_handle_scratch]");
    // win32u!NtUserValidateRect
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserValidateRect(bank.LiveWindow<HWND>(), FromBits<const RECT*>(0ULL)), 0x1ULL, false, 0x0U, "NtUserValidateRect[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserValidateRect(InvalidHandle<HWND>(), bank.Scratch<const RECT*>(1U)), 0x0ULL, false, 0x0U, "NtUserValidateRect[invalid_handle_scratch]");
    // win32u!NtUserVkKeyScanEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUserVkKeyScanEx(FromBits<wchar_t>(1ULL), InvalidHandle<NtHandle>(), FromBits<ULongPtr>(1ULL)), 0xFFFFFFFFFFFFFFFFULL, false, 0x0U, "NtUserVkKeyScanEx[alt_flags_1]");
    // win32u!NtUserWaitAvailableMessageEx
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserWaitAvailableMessageEx(FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), { 0x0ULL, 0x1ULL }, "NtUserWaitAvailableMessageEx[null_ptr_flag1]");
    bank.ResetError();
    ExpectOutcomeOneOf(NT::InvokeNtUserWaitAvailableMessageEx(FromBits<ULongPtr>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<ULongPtr>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), { 0x0ULL, 0x1ULL }, "NtUserWaitAvailableMessageEx[null_ptr_neg42]");
    // win32u!NtValidateCompositionSurfaceHandle
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtValidateCompositionSurfaceHandle(InvalidHandle<NtHandle>(), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtValidateCompositionSurfaceHandle[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtValidateCompositionSurfaceHandle(FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtValidateCompositionSurfaceHandle[null_zero]");
}

#endif // defined(_M_AMD64)
