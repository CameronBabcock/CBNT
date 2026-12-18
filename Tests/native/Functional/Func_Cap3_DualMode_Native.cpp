/// @file Func_Cap3_DualMode_Native.cpp
/// @brief 2nd-mode boundary and idempotence verification for all 83 non-arena 1-call native exports.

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
#include <bit>
#include <cstdint>
#include <thread>

#if defined(_M_AMD64)

namespace
{
namespace NT = CbNt::Native;
using namespace CbNt::Native;
using namespace CbNt::Testing;
using namespace CbNt::Testing::Cap3;

struct TpLeaveCtx
{
    CRITICAL_SECTION* cs{ nullptr };
    HANDLE mutex{ nullptr };
    bool leftOk{ false };
    bool releasedOk{ false };
};

void CALLBACK TpLeaveAndReleaseWorkCb(PTP_CALLBACK_INSTANCE inst, PVOID ctx, PTP_WORK)
{
    auto* const st = static_cast<TpLeaveCtx*>(ctx);
    ::EnterCriticalSection(st->cs);
    st->leftOk = NT::InvokeTpCallbackLeaveCriticalSectionOnCompletion(
        std::bit_cast<ULongPtr>(inst), st->cs).has_value();
    if (::WaitForSingleObject(st->mutex, 5000U) == WAIT_OBJECT_0)
    {
        st->releasedOk = NT::InvokeTpCallbackReleaseMutexOnCompletion(
            std::bit_cast<ULongPtr>(inst), st->mutex).has_value();
    }
}
} // namespace

TEST(Func_Cap3_DualMode_Native, NtDllIdempotenceAndSecondBoundaryModes)
{
    // 19 0-param idempotence & balanced RAII queries
    {
        const auto m1 = NT::InvokeAlpcMaxAllowedMessageLength();
        ASSERT_TRUE(m1.has_value());
        EXPECT_GT(*m1, 0U);
    }
    {
        const auto p1 = NT::InvokeCsrGetProcessId();
        ASSERT_TRUE(p1.has_value());
        EXPECT_NE(*p1, 0);
    }
    ExpectStatusZeroOrNeg(NT::InvokeNtDisableLastKnownGood(), "NtDisableLastKnownGood[2]");
    ExpectStatusZeroOrNeg(NT::InvokeNtEnableLastKnownGood(), "NtEnableLastKnownGood[2]");
    ExpectStatusZeroOrNeg(NT::InvokeZwDisableLastKnownGood(), "ZwDisableLastKnownGood[2]");
    ExpectStatusZeroOrNeg(NT::InvokeZwEnableLastKnownGood(), "ZwEnableLastKnownGood[2]");
    ExpectNtOk(NT::InvokeNtFlushProcessWriteBuffers(), "NtFlushProcessWriteBuffers[2]");
    {
        const auto t1 = NT::InvokeNtGetTickCount();
        const auto t2 = NT::InvokeNtGetTickCount();
        ASSERT_TRUE(t1.has_value());
        ASSERT_TRUE(t2.has_value());
        EXPECT_LE(static_cast<std::uint32_t>(*t2 - *t1), 60000U);
    }
    ExpectVoidOk(NT::InvokeRtlAcquirePebLock(), "RtlAcquirePebLock[2]");
    ExpectVoidOk(NT::InvokeRtlReleasePebLock(), "RtlReleasePebLock[2]");
    {
        const auto got = NT::InvokeRtlTryAcquirePebLock();
        ASSERT_TRUE(got.has_value());
        EXPECT_NE(*got, 0U);
        if (*got != 0U)
        {
            ExpectVoidOk(NT::InvokeRtlReleasePebLock(), "RtlReleasePebLock[try2]");
        }
    }
    ExpectValNe(NT::InvokeRtlAllocateWnfSerializationGroup(), 0ULL, "RtlAllocateWnfSerializationGroup[2]");
    ExpectValEq(NT::InvokeRtlDllShutdownInProgress(), 0ULL, "RtlDllShutdownInProgress[2]");
    ExpectVoidOk(NT::InvokeRtlLogStackBackTrace(), "RtlLogStackBackTrace[2]");
    { const auto cs = NT::InvokeRtlQueryFeatureConfigurationChangeStamp(); ASSERT_TRUE(cs.has_value()) << "RtlQueryFeatureConfigurationChangeStamp[2]"; EXPECT_LT(*cs, 0xFFFFFFFFULL); }
    ExpectStatusZeroOrNeg(NT::InvokeRtlRestoreSystemBootStatusDefaults(), "RtlRestoreSystemBootStatusDefaults[2]");
    ExpectValNe(NT::InvokeRtlpMuiRegCreateRegistryInfo(), 0ULL, "RtlpMuiRegCreateRegistryInfo[2]");
    ExpectVoidOk(NT::InvokeRtlpWow64GetContextOnAmd64(), "RtlpWow64GetContextOnAmd64[2]");
    ExpectVoidOk(NT::InvokeRtlpWow64SetContextOnAmd64(), "RtlpWow64SetContextOnAmd64[2]");
    {
        const auto ep = NT::Invoke_errno();
        ASSERT_TRUE(ep.has_value());
        EXPECT_NE(*ep, nullptr);
    }

    // 10 >=1-param distinct 2nd boundary / live RAII modes
    const NtHandle badH = InvalidHandle<NtHandle>();
    ExpectNtErr(NT::InvokeNtSetHighEventPair(badH), "NtSetHighEventPair[invalid]");
    ExpectNtErr(NT::InvokeNtSetLowEventPair(badH), "NtSetLowEventPair[invalid]");
    ExpectNtErr(NT::InvokeZwSetHighEventPair(badH), "ZwSetHighEventPair[invalid]");
    ExpectNtErr(NT::InvokeZwSetLowEventPair(badH), "ZwSetLowEventPair[invalid]");
    ExpectNtErr(NT::InvokeRtlFreeUserFiberShadowStack(nullptr), "RtlFreeUserFiberShadowStack[null]");
    {
        std::uint32_t privId[1]{ 23U /* SeChangeNotifyPrivilege */ };
        void* privState = nullptr;
        const auto acq = NT::InvokeRtlAcquirePrivilege(privId, 1U, 0U, &privState);
        ASSERT_TRUE(acq.has_value());
        ASSERT_GE(*acq, 0);
        ASSERT_NE(privState, nullptr);
        ExpectVoidOk(NT::InvokeRtlReleasePrivilege(privState), "RtlReleasePrivilege[se_change_notify]");
    }
    {
        alignas(16) CONTEXT ctx{};
        ::RtlCaptureContext(&ctx);
        DWORD64 imgBase = 0ULL;
        PRUNTIME_FUNCTION rf = ::RtlLookupFunctionEntry(ctx.Rip, &imgBase, nullptr);
        ASSERT_NE(rf, nullptr);
        PVOID hData = nullptr;
        DWORD64 establisher = 0ULL;
        const auto rVu = NT::InvokeRtlVirtualUnwind(0U, imgBase, ctx.Rip, rf, &ctx, &hData, &establisher, nullptr);
        ASSERT_TRUE(rVu.has_value());
        EXPECT_TRUE(*rVu == nullptr || std::bit_cast<std::uintptr_t>(*rVu) >= 0x10000U);
    }
    {
        // Use PTP_WORK + WaitForThreadpoolWorkCallbacks so TppCallbackEpilog finishes both
        // LeaveCriticalSection (bit 0) and NtReleaseMutant (bit 1) BEFORE mtx/cs are closed/deleted
        // (avoids 0xC000070D STATUS_THREADPOOL_RELEASE_MUTEX_ON_COMPLETION_FAILED on worker thread).
        CRITICAL_SECTION cs{};
        ::InitializeCriticalSection(&cs);
        HANDLE mtx = ::CreateMutexW(nullptr, FALSE, nullptr);
        ASSERT_NE(mtx, nullptr);
        TpLeaveCtx st{ &cs, mtx, false, false };
        PTP_WORK work = ::CreateThreadpoolWork(&TpLeaveAndReleaseWorkCb, &st, nullptr);
        if (work != nullptr)
        {
            ::SubmitThreadpoolWork(work);
            ::WaitForThreadpoolWorkCallbacks(work, FALSE);
            ::CloseThreadpoolWork(work);
        }
        EXPECT_NE(work, nullptr);
        EXPECT_TRUE(st.leftOk);
        EXPECT_TRUE(st.releasedOk);
        const BOOL csEntered = ::TryEnterCriticalSection(&cs);
        EXPECT_NE(csEntered, 0);
        if (csEntered != 0)
        {
            ::LeaveCriticalSection(&cs);
        }
        const DWORD mtxWait = ::WaitForSingleObject(mtx, 5000U);
        EXPECT_EQ(mtxWait, WAIT_OBJECT_0);
        if (mtxWait == WAIT_OBJECT_0)
        {
            ::ReleaseMutex(mtx);
        }
        ::CloseHandle(mtx);
        ::DeleteCriticalSection(&cs);
    }
    ExpectValNe(NT::InvokeTpCaptureCaller(1U), 0ULL, "TpCaptureCaller[level1]");
}

TEST(Func_Cap3_DualMode_Native, Win32uIdempotenceAndSecondBoundaryModes)
{
    std::thread([]() {
    // 33 0-param balanced & idempotent queries
    ExpectNtErr(NT::InvokeNtDxgkVailConnect(), "NtDxgkVailConnect[2]");
    ExpectNtErr(NT::InvokeNtDxgkVailDisconnect(), "NtDxgkVailDisconnect[2]");
    { const auto vu = NT::InvokeNtGdiDdQueryVisRgnUniqueness(); ASSERT_TRUE(vu.has_value()) << "NtGdiDdQueryVisRgnUniqueness[2]"; EXPECT_EQ(*vu & ~0xFFFFFFFFULL, 0ULL); }
    ExpectBoolFlag(NT::InvokeNtGdiDwmCreatedBitmapRemotingOutput(), "NtGdiDwmCreatedBitmapRemotingOutput[2]");
    { const auto gi = NT::InvokeNtGdiInit(); ASSERT_TRUE(gi.has_value()) << "NtGdiInit[2]"; EXPECT_LE(*gi, 1ULL); }
    { const auto gi2 = NT::InvokeNtGdiInit2(); ASSERT_TRUE(gi2.has_value()) << "NtGdiInit2[2]"; EXPECT_NE(*gi2, 0ULL); }
    ExpectBoolFalse(NT::InvokeNtMITDeactivateInputProcessing(), "NtMITDeactivateInputProcessing[2]");
    ExpectBoolFalse(NT::InvokeNtMITDisableMouseIntercept(), "NtMITDisableMouseIntercept[2]");
    ExpectNtErr(NT::InvokeNtMITGetCursorUpdateHandle(), "NtMITGetCursorUpdateHandle[2]");
    {
        bool uninitOk = false;
        std::thread([&] {
            const auto r = NT::InvokeNtMITUninitMinuserThread();
            uninitOk = r.has_value() && (*r < 0);
        }).join();
        EXPECT_TRUE(uninitOk) << "NtMITUninitMinuserThread[2]";
    }
    {
        const auto cf = NT::InvokeNtUserCountClipboardFormats();
        ASSERT_TRUE(cf.has_value());
        EXPECT_GE(*cf, 0);
    }
    {
        const auto hm = NT::InvokeNtUserCreateMenu();
        ASSERT_TRUE(hm.has_value());
        ASSERT_NE(*hm, nullptr);
        EXPECT_NE(::DestroyMenu(*hm), 0);
    }
    {
        const auto hp = NT::InvokeNtUserCreatePopupMenu();
        ASSERT_TRUE(hp.has_value());
        ASSERT_NE(*hp, nullptr);
        EXPECT_NE(::DestroyMenu(*hp), 0);
    }
    ExpectBoolFlag(NT::InvokeNtUserCreateSystemThreads(), "NtUserCreateSystemThreads[2]");
    ExpectBoolFlag(NT::InvokeNtUserDestroyCaret(), "NtUserDestroyCaret[2]");
    { const auto ev = NT::InvokeNtUserDwmGetRemoteSessionOcclusionEvent(); ASSERT_TRUE(ev.has_value()) << "NtUserDwmGetRemoteSessionOcclusionEvent[2]"; EXPECT_EQ(*ev & 3ULL, 0ULL); }
    ExpectBoolFlag(NT::InvokeNtUserDwmGetRemoteSessionOcclusionState(), "NtUserDwmGetRemoteSessionOcclusionState[2]");
    ExpectStatusZeroOrNeg(NT::InvokeNtUserDwmKernelShutdown(), "NtUserDwmKernelShutdown[2]");
    ExpectStatusZeroOrNeg(NT::InvokeNtUserDwmKernelStartup(), "NtUserDwmKernelStartup[2]");
    ExpectBoolFalse(NT::InvokeNtUserEmptyClipboard(), "NtUserEmptyClipboard[2]");
    {
        const auto bt = NT::InvokeNtUserGetCaretBlinkTime();
        ASSERT_TRUE(bt.has_value());
        EXPECT_GT(*bt, 0U);
    }
    {
        const auto co = NT::InvokeNtUserGetClipboardOwner();
        ASSERT_TRUE(co.has_value());
        EXPECT_TRUE(*co == nullptr || ::IsWindow(*co) != 0);
    }
    {
        const auto s1 = NT::InvokeNtUserGetClipboardSequenceNumber();
        ASSERT_TRUE(s1.has_value());
        EXPECT_NE(*s1, 0xFFFFFFFFU);
    }
    {
        const auto cur = NT::InvokeNtUserGetCursor();
        ASSERT_TRUE(cur.has_value());
        EXPECT_TRUE(*cur == nullptr || std::bit_cast<std::uintptr_t>(*cur) >= 0x10000U);
    }
    {
        const auto fg = NT::InvokeNtUserGetForegroundWindow();
        ASSERT_TRUE(fg.has_value());
        EXPECT_TRUE(*fg == nullptr || ::IsWindow(*fg) != 0);
    }
    {
        const auto mp = NT::InvokeNtUserGetMessagePos();
        ASSERT_TRUE(mp.has_value());
        EXPECT_EQ(*mp, ::GetMessagePos());
    }
    {
        const auto oc = NT::InvokeNtUserGetOpenClipboardWindow();
        ASSERT_TRUE(oc.has_value());
        EXPECT_TRUE(*oc == nullptr || ::IsWindow(*oc) != 0);
    }
    ExpectBoolFlag(NT::InvokeNtUserReleaseCapture(), "NtUserReleaseCapture[2]");
    ExpectBoolFlag(NT::InvokeNtUserReleaseDwmHitTestWaiters(), "NtUserReleaseDwmHitTestWaiters[2]");
    {
        bool rmqOk = false;
        std::thread([&] {
            const auto r = NT::InvokeNtUserRemoveQueueCompletion();
            rmqOk = r.has_value() && (*r == 0 || *r == 1);
        }).join();
        EXPECT_TRUE(rmqOk) << "NtUserRemoveQueueCompletion[2]";
    }
    ExpectBoolFlag(NT::InvokeNtUserResetDblClk(), "NtUserResetDblClk[2]");
    ExpectBoolFlag(NT::InvokeNtUserUserPowerCalloutWorker(), "NtUserUserPowerCalloutWorker[2]");
    {
        const DWORD tid = ::GetCurrentThreadId();
        constexpr std::uint32_t kMsg = WM_USER + 79U;
        ASSERT_NE(NT::InvokeNtUserPostThreadMessage(tid, kMsg, 1U, 2).value_or(0), 0);
        ExpectBoolTrue(NT::InvokeNtUserWaitMessage(), "NtUserWaitMessage[2]");
        MSG msg{};
        EXPECT_NE(NT::InvokeNtUserGetMessage(&msg, nullptr, kMsg, kMsg).value_or(0), 0);
    }

    // 21 >=1-param distinct negative-boundary / alternate-value modes
    std::uint32_t out32 = 0U;
    std::uint8_t out8 = 0U;
    std::uint64_t out64 = 0ULL;
    const NtHandle badChan = InvalidHandle<NtHandle>();
    ExpectNtErr(NT::InvokeNtDCompositionCommitChannel(0U, &out32, &out8, 0U, nullptr, nullptr, nullptr, 0U), "NtDCompositionCommitChannel[bad]");
    ExpectNtErr(NT::InvokeNtDCompositionCommitSynchronizationObject(badChan), "NtDCompositionCommitSynchronizationObject[bad]");
    ExpectNtErr(NT::InvokeNtDCompositionCreateAndBindSharedSection(badChan, 0U, 0U, &out64), "NtDCompositionCreateAndBindSharedSection[bad]");
    ExpectNtErr(NT::InvokeNtDCompositionDestroyChannel(0U), "NtDCompositionDestroyChannel[bad]");
    ExpectNtErr(NT::InvokeNtDCompositionGetBatchId(0U, 0U, &out64), "NtDCompositionGetBatchId[bad]");
    ExpectNtErr(NT::InvokeNtDCompositionGetDeletedResources(badChan, nullptr, nullptr, nullptr), "NtDCompositionGetDeletedResources[bad]");
    ExpectNtErr(NT::InvokeNtDCompositionGetFrameIdFromBatchId(badChan, 0U, &out64), "NtDCompositionGetFrameIdFromBatchId[bad]");
    ExpectNtErr(NT::InvokeNtDCompositionNotifySuperWetInkWork(badChan), "NtDCompositionNotifySuperWetInkWork[bad]");
    ExpectNtErr(NT::InvokeNtDCompositionProcessChannelBatchBuffer(0U, 0U, &out32, &out8), "NtDCompositionProcessChannelBatchBuffer[bad]");
    ExpectNtErr(NT::InvokeNtDCompositionReleaseAllResources(badChan, &out8), "NtDCompositionReleaseAllResources[bad]");
    ExpectNtErr(NT::InvokeNtDCompositionSetChannelCommitCompletionEvent(0U, nullptr, 0U), "NtDCompositionSetChannelCommitCompletionEvent[bad]");
    ExpectNtErr(NT::InvokeNtDCompositionSetChannelConnectionId(0U, 0U, 0U, 0U), "NtDCompositionSetChannelConnectionId[bad]");
    ExpectStatusZeroOrNeg(NT::InvokeNtDCompositionSetChildRootVisual(0U, nullptr), "NtDCompositionSetChildRootVisual[bad]");
    ExpectNtErr(NT::InvokeNtDCompositionSynchronize(badChan, &out64), "NtDCompositionSynchronize[bad]");
    ExpectNtErr(NT::InvokeNtDCompositionTelemetrySetApplicationId(badChan, 0U, nullptr), "NtDCompositionTelemetrySetApplicationId[bad]");
    ExpectBoolFalse(NT::InvokeNtUserCloseDesktop(nullptr), "NtUserCloseDesktop[null]");
    {
        const auto ks = NT::InvokeNtUserGetAsyncKeyState(VK_F24);
        ASSERT_TRUE(ks.has_value());
        EXPECT_EQ((*ks & 0x7FFE), 0);
    }
    {
        const auto ks = NT::InvokeNtUserGetKeyState(VK_F24);
        ASSERT_TRUE(ks.has_value());
        EXPECT_EQ((*ks & 0x7FFE), 0);
    }
    ExpectBoolFlag(NT::InvokeNtUserSetCursorPos(0, 0), "NtUserSetCursorPos[origin]");
    ExpectBoolFalse(NT::InvokeNtUserSetKeyboardState(nullptr), "NtUserSetKeyboardState[null]");
    ExpectBoolFalse(NT::InvokeNtUserUnregisterHotKey(nullptr, 9999), "NtUserUnregisterHotKey[null]");
    }).join();
}

#endif // defined(_M_AMD64)
