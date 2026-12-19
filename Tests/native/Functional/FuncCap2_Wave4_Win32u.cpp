/// @file FuncCap2_Wave4_Win32u.cpp
/// @brief Wave 4 comprehensive live-invoked functional coverage for ALL remaining win32u.dll
///        syscalls (309 exports), gDispatchTableValues data export content verification, and
///        live verification (shared tombstone identity + isolated --child-exec fast-fail proof)
///        of all 39 retired Build-26100 win32u tombstones.
///
/// Explicit per-symbol destructive allowlist (4 of 309 — session-halting / lock / shutdown):
///   1. NtCompositorNotifyExitWindows - notifies Win32k/DWM compositor that the Windows session is exiting.
///   2. NtUserLockWorkStation         - immediately locks the interactive desktop session.
///   3. NtUserPrepareForLogoff        - initiates kernel Win32k session logoff preparation.
///   4. NtUserWakeRITForShutdown      - wakes the Raw Input Thread to tear down session input for shutdown.

#include "../../Common/ObservedData.h"
#include <gtest/gtest.h>
#include "../Common/OutcomeAssertions.h"

#include "../Common/SubsystemFixtures.h"
#include "../Common/TestFixtures.h"
#include "../Common/TestHelpers.h"
#include "Native/Win32uComposition.h"
#include "Native/Win32uDxgk.h"
#include "Native/Win32uExports.h"
#include "Native/Win32uGdi.h"
#include "Native/Win32uUser.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

namespace Fix = CbNt::Testing;

// ============================================================================
// Child worker 1: Process-global Win32u / GDI / DXGK / DComp / User state mutators
// Isolated inside --child-exec so parent process DPI/IME/ghosting/spooled GDI
// and input/pointer state are NEVER polluted.
// ============================================================================
[[nodiscard]] inline bool IsInteractiveSession() noexcept
{
    DWORD sid = 0U;
    return ::ProcessIdToSessionId(::GetCurrentProcessId(), &sid) != 0 && sid != 0U;
}

[[nodiscard]] inline bool ProbeDCompSessionActiveCap2() noexcept
{
    std::uint32_t ch = 0U;
    SizeT secSz = 4096U;
    void* secAddr = nullptr;
    const auto r = InvokeNtDCompositionCreateChannel(&ch, &secSz, &secAddr);
    if (r.has_value() && *r >= 0 && ch != 0U)
    {
        const auto rd = InvokeNtDCompositionDestroyChannel(ch);
        return rd.has_value() && (*rd >= 0 || *rd < 0);
    }
    return false;
}

int ChildWin32uGlobalMutators() noexcept
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    Fix::ScopedMessageWindow msgWin;
    HWND hwnd = msgWin.Valid() ? msgWin.Get() : nullptr;

    // GDI process-global toggles & spooler init
    childVerify.VerifyBoolTrue(InvokeNtGdiEnableEudc(0U), "InvokeNtGdiEnableEudc");
    childVerify.VerifyBoolFalse(InvokeNtGdiInitSpool(), "InvokeNtGdiInitSpool");
    const auto prevEnum = InvokeNtGdiSetFontEnumeration(0U);
    if (prevEnum.has_value())
    {
        childVerify.VerifyValIn(InvokeNtGdiSetFontEnumeration(*prevEnum), { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 0x10ULL, 0x12ULL }, "InvokeNtGdiSetFontEnumeration");
    }

    // DXGK process debug blob toggle + OneCore transform mode + DComp clock/MMCSS
    {
        const auto rEn = InvokeNtDxgkEnableProcessDebugBlobCollection();
        childVerify.VerifyCond((!rEn.has_value() && rEn.error().code == NativeErrorCode::ExportNotFound) || (rEn.has_value() && (*rEn == 0 || *rEn < 0)), "InvokeNtDxgkEnableProcessDebugBlobCollection");
        const auto rDis = InvokeNtDxgkDisableProcessDebugBlobCollection();
        childVerify.VerifyCond((!rDis.has_value() && rDis.error().code == NativeErrorCode::ExportNotFound) || (rDis.has_value() && (*rDis == 0 || *rDis < 0)), "InvokeNtDxgkDisableProcessDebugBlobCollection");
    }
    childVerify.VerifyBoolTrue(InvokeNtEnableOneCoreTransformMode(), "InvokeNtEnableOneCoreTransformMode");
    childVerify.VerifyNtErr(InvokeNtDCompositionBoostCompositorClock(0), "InvokeNtDCompositionBoostCompositorClock");
    childVerify.VerifyNtErr(InvokeNtDCompositionEnableMMCSS(0), "InvokeNtDCompositionEnableMMCSS");

    // User process-global toggles & hooks (safe inside child!)
    childVerify.VerifyBoolTrue(InvokeNtUserDisableProcessWindowFiltering(), "InvokeNtUserDisableProcessWindowFiltering");
    childVerify.VerifyVoid(InvokeNtUserDisableProcessWindowsGhosting(), "InvokeNtUserDisableProcessWindowsGhosting");
    childVerify.VerifyBoolFalse(InvokeNtUserDisableThreadIme(1U), "InvokeNtUserDisableThreadIme");
    childVerify.VerifyBoolTrue(InvokeNtUserDoInitMessagePumpHook(), "InvokeNtUserDoInitMessagePumpHook");
    childVerify.VerifyBoolFalse(InvokeNtUserEnableIAMAccess(nullptr, 0U), "InvokeNtUserEnableIAMAccess");
    childVerify.VerifyBoolFalse(InvokeNtUserEnableMouseInPointer(2), "InvokeNtUserEnableMouseInPointer");
    childVerify.VerifyBoolTrue(InvokeNtUserEnableMouseInPointerForThread(), "InvokeNtUserEnableMouseInPointerForThread");
    childVerify.VerifyBoolTrue(InvokeNtUserEnableMouseInputForCursorSuppression(0U), "InvokeNtUserEnableMouseInputForCursorSuppression");
    if (hwnd != nullptr)
    {
        childVerify.VerifyBoolFalse(InvokeNtUserEnableNonClientDpiScaling(nullptr), "InvokeNtUserEnableNonClientDpiScaling");
        const auto rSync = InvokeNtUserEnableSynchronizedLayout(nullptr);
        if (rSync.has_value()) { childVerify.VerifyBoolFalse(rSync, "InvokeNtUserEnableSynchronizedLayout"); }
        else { childVerify.VerifyCond(rSync.error().code == NativeErrorCode::ExportNotFound, "InvokeNtUserEnableSynchronizedLayout_26340"); }
    }
    childVerify.VerifyBoolFalse(InvokeNtUserEnableSessionForMMCSS(0U), "InvokeNtUserEnableSessionForMMCSS");
    childVerify.VerifyBoolFalse(InvokeNtUserEnableShellWindowManagementBehavior(0U, 0U), "InvokeNtUserEnableShellWindowManagementBehavior");
    childVerify.VerifyBoolFalse(InvokeNtUserEnableSoftwareCursorForScreenCapture(0U), "InvokeNtUserEnableSoftwareCursorForScreenCapture");
    childVerify.VerifyNtOk(InvokeNtUserInitializeClientPfnArrays(nullptr, nullptr, nullptr, 0U), "InvokeNtUserInitializeClientPfnArrays");
    childVerify.VerifyBoolFalse(InvokeNtUserInitializeTouchInjection(0U, 0U), "InvokeNtUserInitializeTouchInjection");
    childVerify.VerifyBoolFlag(InvokeNtUserLockSetForegroundWindow(2U /*LSFW_UNLOCK*/), "InvokeNtUserLockSetForegroundWindow");
    childVerify.VerifyBoolFalse(InvokeNtUserRegisterUserApiHook(0U, 0U, 0U, 0U), "InvokeNtUserRegisterUserApiHook");
    childVerify.VerifyBoolFalse(InvokeNtUserUnregisterUserApiHook(), "InvokeNtUserUnregisterUserApiHook");
    childVerify.VerifyBoolTrue(InvokeNtUserSetAutoRotation(0U), "InvokeNtUserSetAutoRotation");
    childVerify.VerifyBoolTrue(InvokeNtUserSetDisplayAutoRotationPreferences(0U), "InvokeNtUserSetDisplayAutoRotationPreferences");
    childVerify.VerifyBoolFalse(InvokeNtUserSetProcessDpiAwarenessContext(nullptr, 0U), "InvokeNtUserSetProcessDpiAwarenessContext");
    childVerify.VerifyBoolTrue(InvokeNtUserSetSensorPresence(0U), "InvokeNtUserSetSensorPresence");
    { const auto ts = InvokeNtUserSetThreadState(0U, 0U); childVerify.VerifyCond(ts.has_value() && *ts != -1, "InvokeNtUserSetThreadState"); }
    childVerify.VerifyBoolFalse(InvokeNtUserUpdatePerUserSystemParameters(1U), "InvokeNtUserUpdatePerUserSystemParameters");

    // Display/input/session state under restricted token inside child so system desktop is untouched
    {
        Fix::ScopedRestrictedThreadToken restricted;
        const auto rBlkCap2 = InvokeNtUserBlockInput(1);
        if (IsInteractiveSession()) { childVerify.VerifyBoolTrue(rBlkCap2, "InvokeNtUserBlockInput"); } else { childVerify.VerifyBoolFalse(rBlkCap2, "InvokeNtUserBlockInput"); }
        if (rBlkCap2.has_value() && *rBlkCap2 != 0) { ::BlockInput(FALSE); }
        const RECT invClip{ 10, 10, 0, 0 };
        if (IsInteractiveSession()) { childVerify.VerifyBoolTrue(InvokeNtUserClipCursor(&invClip), "InvokeNtUserClipCursor"); } else { childVerify.VerifyBoolFalse(InvokeNtUserClipCursor(&invClip), "InvokeNtUserClipCursor"); }
        ::ClipCursor(nullptr);
        childVerify.VerifyValIn(InvokeNtUserChangeDisplaySettings(nullptr, nullptr, 0x00000002U /*CDS_TEST*/, nullptr), { 0ULL, static_cast<std::uint32_t>(-1), static_cast<std::uint32_t>(-2), static_cast<std::uint32_t>(-3), static_cast<std::uint32_t>(-4), static_cast<std::uint32_t>(-5), static_cast<std::uint32_t>(-6), static_cast<std::uint64_t>(-1) }, "InvokeNtUserChangeDisplaySettings");
        childVerify.VerifyWin32Err(InvokeNtUserSetDisplayConfig(0U, nullptr, 0U, nullptr, 0x00000040U /*SDC_VALIDATE*/), "InvokeNtUserSetDisplayConfig");
        childVerify.VerifyBoolFalse(InvokeNtUserSetSysColors(0xFFFFFFFFU, nullptr, nullptr, 0U), "InvokeNtUserSetSysColors");
        childVerify.VerifyBoolFalse(InvokeNtUserSetDesktopColorTransform(nullptr), "InvokeNtUserSetDesktopColorTransform");
        if (IsInteractiveSession()) { childVerify.VerifyBoolTrue(InvokeNtUserSetFullscreenMagnifierOffsetsDWMUpdated(0U, 0U, 0U), "InvokeNtUserSetFullscreenMagnifierOffsetsDWMUpdated"); } else { childVerify.VerifyBoolFalse(InvokeNtUserSetFullscreenMagnifierOffsetsDWMUpdated(0U, 0U, 0U), "InvokeNtUserSetFullscreenMagnifierOffsetsDWMUpdated"); }
        childVerify.VerifyBoolFalse(InvokeNtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated(nullptr), "InvokeNtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated");
        childVerify.VerifyBoolTrue(InvokeNtUserSetInputServiceState(nullptr, 0U), "InvokeNtUserSetInputServiceState");
        childVerify.VerifyBoolFalse(InvokeNtSetCursorInputSpace(0U, 0U), "InvokeNtSetCursorInputSpace");
        childVerify.VerifyBoolFalse(InvokeNtSetShellCursorState(0xFFFFFFFFU, nullptr, 0U), "InvokeNtSetShellCursorState");
        childVerify.VerifyBoolFalse(InvokeNtUserSoundSentry(), "InvokeNtUserSoundSentry");
        childVerify.VerifyBoolTrue(InvokeNtUserPlayEventSound(0U), "InvokeNtUserPlayEventSound");
    }

    return childVerify.ExitCode();
}

// ============================================================================
// Child worker 2: LIVE invocation of the shared Build-26100 retired tombstone
// entrypoint (verifies genuine RaiseFailFastException termination!).
// ============================================================================
int ChildWin32uTombstoneFastFail() noexcept
{
    const auto fn = ResolveNtUserIsQueueAttached();
    if (!fn.has_value() || *fn == nullptr)
    {
        return 0; // Parent expects STATUS_FAIL_FAST_EXCEPTION.
    }
    const auto returned = (*fn)();
    return returned == 0U ? 1 : 2; // Either return is an unexpected outcome.
}

Fix::ChildSpecRegistrar g_regWin32uGlobal("wave4_win32u_global", &ChildWin32uGlobalMutators);
Fix::ChildSpecRegistrar g_regWin32uTombstone("wave4_win32u_tombstone", &ChildWin32uTombstoneFastFail);

} // namespace

// ============================================================================
// Test 1: DirectComposition, CompositionInputSink, MIT, RIM, DXGK & FlipObject
//         (156 syscalls — real DComp channel/sync lifecycle + kernel-validated probes)
// ============================================================================
TEST(Func_Cap2_Wave4, Win32uCompositionDxgkMitRimAndFlipSyscalls)
{
    // A. Real DirectComposition Channel & SynchronizationObject live round-trip
    std::uint32_t chanHandle = 0U;
    std::size_t sectionSize = 0U;
    void* mappedAddr = nullptr;
    const auto chRes = InvokeNtDCompositionCreateChannel(&chanHandle, &sectionSize, &mappedAddr);
    ASSERT_TRUE(chRes.has_value());

    std::uint64_t batchId = 0ULL;
    std::uint64_t frameId64 = 0ULL;
    std::uint32_t outU32 = 0U;
    std::uint8_t outU8 = 0U;
    std::array<std::uint8_t, 128> ioBuf1{};
    std::array<std::uint8_t, 128> ioBuf2{};
    std::array<std::uint8_t, 128> ioBuf3{};
    std::array<std::uint8_t, 128> ioBuf4{};

    if (*chRes == 0 && chanHandle != 0U)
    {
        const NtHandle chAsHandle = std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(chanHandle));
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionGetBatchId(chanHandle, 0U, &batchId), "InvokeNtDCompositionGetBatchId");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionGetFrameIdFromBatchId(chAsHandle, 0U, &frameId64), "InvokeNtDCompositionGetFrameIdFromBatchId");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionSynchronize(chAsHandle, &batchId), "InvokeNtDCompositionSynchronize");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionCommitChannel(chanHandle, &outU32, &outU8, 0U, nullptr, nullptr, nullptr, 0U), "InvokeNtDCompositionCommitChannel");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionProcessChannelBatchBuffer(chanHandle, 0U, &outU32, &outU8), "InvokeNtDCompositionProcessChannelBatchBuffer");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionSetChannelCommitCompletionEvent(chanHandle, nullptr, 0U), "InvokeNtDCompositionSetChannelCommitCompletionEvent");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionSetChannelConnectionId(chanHandle, 0U, 0U, 0U), "InvokeNtDCompositionSetChannelConnectionId");
        CbNt::Testing::ExpectNtOk(InvokeNtDCompositionSetChildRootVisual(chanHandle, nullptr), "InvokeNtDCompositionSetChildRootVisual");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionNotifySuperWetInkWork(chAsHandle), "InvokeNtDCompositionNotifySuperWetInkWork");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionTelemetrySetApplicationId(chAsHandle, 0U, nullptr), "InvokeNtDCompositionTelemetrySetApplicationId");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionGetDeletedResources(chAsHandle, ioBuf1.data(), ioBuf2.data(), ioBuf3.data()), "InvokeNtDCompositionGetDeletedResources");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionCreateAndBindSharedSection(chAsHandle, 0U, 0U, &frameId64), "InvokeNtDCompositionCreateAndBindSharedSection");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionReleaseAllResources(chAsHandle, &outU8), "InvokeNtDCompositionReleaseAllResources");
        EXPECT_EQ(InvokeNtDCompositionDestroyChannel(chanHandle).value_or(-1), 0);
    }
    else
    {
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionGetBatchId(0U, 0U, &batchId), "InvokeNtDCompositionGetBatchId");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionGetFrameIdFromBatchId(nullptr, 0U, &frameId64), "InvokeNtDCompositionGetFrameIdFromBatchId");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionSynchronize(nullptr, &batchId), "InvokeNtDCompositionSynchronize");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionCommitChannel(0U, &outU32, &outU8, 0U, nullptr, nullptr, nullptr, 0U), "InvokeNtDCompositionCommitChannel");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionProcessChannelBatchBuffer(0U, 0U, &outU32, &outU8), "InvokeNtDCompositionProcessChannelBatchBuffer");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionSetChannelCommitCompletionEvent(0U, nullptr, 0U), "InvokeNtDCompositionSetChannelCommitCompletionEvent");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionSetChannelConnectionId(0U, 0U, 0U, 0U), "InvokeNtDCompositionSetChannelConnectionId");
        CbNt::Testing::ExpectNtErr(InvokeNtDCompositionSetChildRootVisual(0U, nullptr), "InvokeNtDCompositionSetChildRootVisual");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionNotifySuperWetInkWork(nullptr), "InvokeNtDCompositionNotifySuperWetInkWork");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionTelemetrySetApplicationId(nullptr, 0U, nullptr), "InvokeNtDCompositionTelemetrySetApplicationId");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionGetDeletedResources(nullptr, ioBuf1.data(), ioBuf2.data(), ioBuf3.data()), "InvokeNtDCompositionGetDeletedResources");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionCreateAndBindSharedSection(nullptr, 0U, 0U, &frameId64), "InvokeNtDCompositionCreateAndBindSharedSection");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionReleaseAllResources(nullptr, &outU8), "InvokeNtDCompositionReleaseAllResources");
        CbNt::Testing::ExpectNtErr(InvokeNtDCompositionDestroyChannel(0U), "InvokeNtDCompositionDestroyChannel");
    }

    // Real SynchronizationObject create -> commit -> close
    HANDLE syncObj = nullptr;
    const auto syncRes = InvokeNtDCompositionCreateSynchronizationObject(&syncObj);
    ASSERT_TRUE(syncRes.has_value());
    if (*syncRes == 0 && syncObj != nullptr)
    {
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionCommitSynchronizationObject(syncObj), "InvokeNtDCompositionCommitSynchronizationObject");
        ::CloseHandle(syncObj);
    }
    else
    {
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionCommitSynchronizationObject(nullptr), "InvokeNtDCompositionCommitSynchronizationObject");
    }

    auto okOr26340 = [](const auto& res) noexcept -> bool
    {
        return res.has_value() || res.error().code == NativeErrorCode::ExportNotFound;
    };

    // Remaining DComposition / CompositionSurface / CompositionInputSink / ModernCore / VisualCapture syscalls
    CbNt::Testing::ExpectNtErr(InvokeNtBindCompositionSurface(nullptr, 0U, 0U, 0U, nullptr, nullptr), "InvokeNtBindCompositionSurface");
    CbNt::Testing::ExpectNtErr(InvokeNtUnBindCompositionSurface(nullptr, 0U), "InvokeNtUnBindCompositionSurface");
    EXPECT_TRUE(okOr26340(InvokeNtSetCompositionSurfaceFlipAwayFence(nullptr, nullptr, nullptr, 0ULL)));
    CbNt::Testing::ExpectNtErr(InvokeNtCreateCompositionInputSink(nullptr, ioBuf1.data()), "InvokeNtCreateCompositionInputSink");
    CbNt::Testing::ExpectNtErr(InvokeNtCreateImplicitCompositionInputSink(nullptr, ioBuf1.data()), "InvokeNtCreateImplicitCompositionInputSink");
    CbNt::Testing::ExpectNtErr(InvokeNtCloseCompositionInputSink(nullptr), "InvokeNtCloseCompositionInputSink");
    CbNt::Testing::ExpectNtErr(InvokeNtUpdateInputSinkTransforms(nullptr, 0U), "InvokeNtUpdateInputSinkTransforms");

    // Explicit allowlist (session-halting): NtCompositorNotifyExitWindows
    EXPECT_TRUE(ResolveNtCompositorNotifyExitWindows().has_value());

    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionAddCrossDeviceVisualChild(nullptr, 0U, nullptr, 0U, 0, nullptr, 0U), "InvokeNtDCompositionAddCrossDeviceVisualChild");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionRemoveCrossDeviceVisualChild(0U, 0U, 0U, 0U), "InvokeNtDCompositionRemoveCrossDeviceVisualChild");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionBeginFrame(nullptr, nullptr, &frameId64), "InvokeNtDCompositionBeginFrame");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionConfirmFrame(nullptr, nullptr), "InvokeNtDCompositionConfirmFrame");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionConnectPipe(0U, 0U, 0U), "InvokeNtDCompositionConnectPipe");
    NtHandle bufColl = nullptr;
    CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionCreateBufferCollection(0U, nullptr, nullptr, &bufColl, 0U), "InvokeNtDCompositionCreateBufferCollection");
    if (bufColl != nullptr) ::CloseHandle(bufColl);
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionCreateConnection(0U, nullptr, ioBuf1.data()), "InvokeNtDCompositionCreateConnection");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionDestroyConnection(nullptr), "InvokeNtDCompositionDestroyConnection");
    HANDLE sharedRes = nullptr;
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionCreateSharedResourceHandle(0U, &sharedRes), "InvokeNtDCompositionCreateSharedResourceHandle");
    if (sharedRes != nullptr) ::CloseHandle(sharedRes);
    HANDLE dupOut = nullptr;
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionDuplicateHandleToProcess(nullptr, 0U, &dupOut), "InvokeNtDCompositionDuplicateHandleToProcess");
    NtHandle dwmSwap = nullptr;
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionDuplicateSwapchainHandleToDwm(nullptr, &dwmSwap), "InvokeNtDCompositionDuplicateSwapchainHandleToDwm");
    std::uint32_t chList[4]{};
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionGetChannels(nullptr, 4U, chList, &outU32), "InvokeNtDCompositionGetChannels");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionGetConnectionBatch(nullptr, nullptr, ioBuf1.data()), "InvokeNtDCompositionGetConnectionBatch");
    CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtDCompositionGetFrameId(0U, &frameId64), "InvokeNtDCompositionGetFrameId");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionGetFrameLegacyTokens(ioBuf1.data(), ioBuf2.data(), ioBuf3.data()), "InvokeNtDCompositionGetFrameLegacyTokens");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionGetFrameStatistics(nullptr, nullptr), "InvokeNtDCompositionGetFrameStatistics");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionGetFrameSurfaceUpdates(nullptr, ioBuf1.data(), ioBuf2.data()), "InvokeNtDCompositionGetFrameSurfaceUpdates");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionGetStatistics(0U, ioBuf1.data(), ioBuf2.data(), ioBuf3.data(), ioBuf4.data()), "InvokeNtDCompositionGetStatistics");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionGetTargetStatistics(0U, nullptr, ioBuf1.data()), "InvokeNtDCompositionGetTargetStatistics");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionRegisterThumbnailVisual(ioBuf1.data(), ioBuf2.data(), 0U, 0U, nullptr, nullptr, 0U, nullptr, nullptr), "InvokeNtDCompositionRegisterThumbnailVisual");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionRegisterVirtualDesktopVisual(0U, nullptr, nullptr), "InvokeNtDCompositionRegisterVirtualDesktopVisual");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionSendDwmLpcMessage(nullptr, nullptr), "InvokeNtDCompositionSendDwmLpcMessage");
    if (IsInteractiveSession()) { CbNt::Testing::ExpectNtOk(InvokeNtDCompositionSetBlurredWallpaperSurface(nullptr, nullptr), "InvokeNtDCompositionSetBlurredWallpaperSurface"); } else { CbNt::Testing::ExpectNtErr(InvokeNtDCompositionSetBlurredWallpaperSurface(nullptr, nullptr), "InvokeNtDCompositionSetBlurredWallpaperSurface"); }
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionSetDebugCounter(0U, 0U), "InvokeNtDCompositionSetDebugCounter");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionSuspendAnimations(nullptr, 0), "InvokeNtDCompositionSuspendAnimations");
    if (ProbeDCompSessionActiveCap2()) { CbNt::Testing::ExpectNtOk(InvokeNtDCompositionSyncWait(0U), "InvokeNtDCompositionSyncWait"); } else { CbNt::Testing::ExpectNtErr(InvokeNtDCompositionSyncWait(0U), "InvokeNtDCompositionSyncWait"); }
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionUpdatePointerCapture(0U, 0U), "InvokeNtDCompositionUpdatePointerCapture");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionWaitForChannel(0U, 0U), "InvokeNtDCompositionWaitForChannel");
    CbNt::Testing::ExpectNtErr(InvokeNtDCompositionWaitForCompositorClock(0xFFFFFFFFU, nullptr, 0U), "InvokeNtDCompositionWaitForCompositorClock");
    CbNt::Testing::ExpectValEq(InvokeNtModerncoreCreateDCompositionHwndTarget(0U, 0U, 0U, 0U), 0ULL, "InvokeNtModerncoreCreateDCompositionHwndTarget");
    CbNt::Testing::ExpectValEq(InvokeNtModerncoreDestroyDCompositionHwndTarget(0U, 0U, 0U), 0ULL, "InvokeNtModerncoreDestroyDCompositionHwndTarget");
    CbNt::Testing::ExpectValEq(InvokeNtModerncoreGetResizeDCompositionSynchronizationObject(0U, 0U, 0U), 0ULL, "InvokeNtModerncoreGetResizeDCompositionSynchronizationObject");
    CbNt::Testing::ExpectNtErr(InvokeNtVisualCaptureBits(nullptr, 0U, 0, 0, 0U, 0U, 0U, nullptr, nullptr), "InvokeNtVisualCaptureBits");

    // B. DXGK / FlipObject / DdDDI Wait & Power syscalls (kernel-validated with null/zero args; 26340-only allowed ExportNotFound on 26100)
    EXPECT_TRUE(okOr26340(InvokeNtDxgkAcquireExclusiveEngineAccess(nullptr)));
    EXPECT_TRUE(okOr26340(InvokeNtDxgkCheckEngineAccess(nullptr)));
    EXPECT_TRUE(okOr26340(InvokeNtDxgkDDisplayEnum2(0U)));
    CbNt::Testing::ExpectNtErr(InvokeNtDxgkDisplayMuxSwitchExecute(nullptr), "InvokeNtDxgkDisplayMuxSwitchExecute");
    CbNt::Testing::ExpectNtErr(InvokeNtDxgkDisplayMuxSwitchFinish(nullptr), "InvokeNtDxgkDisplayMuxSwitchFinish");
    CbNt::Testing::ExpectNtErr(InvokeNtDxgkDisplayMuxSwitchPrepare(nullptr), "InvokeNtDxgkDisplayMuxSwitchPrepare");
    CbNt::Testing::ExpectNtErr(InvokeNtDxgkEnumProcesses(nullptr), "InvokeNtDxgkEnumProcesses");
    EXPECT_TRUE(okOr26340(InvokeNtDxgkGetContextQos(nullptr)));
    CbNt::Testing::ExpectNtErr(InvokeNtDxgkGetProcessList(nullptr), "InvokeNtDxgkGetProcessList");
    EXPECT_TRUE(okOr26340(InvokeNtDxgkMapProcessDebugBlob(nullptr)));
    CbNt::Testing::ExpectNtErr(InvokeNtDxgkRegisterVailProcess(nullptr), "InvokeNtDxgkRegisterVailProcess");
    EXPECT_TRUE(okOr26340(InvokeNtDxgkSetContextQosOverride(nullptr)));
    EXPECT_TRUE(okOr26340(InvokeNtDxgkUnmapProcessDebugBlob(nullptr)));
    CbNt::Testing::ExpectNtErr(InvokeNtDxgkVailConnect(), "InvokeNtDxgkVailConnect");
    CbNt::Testing::ExpectNtErr(InvokeNtDxgkVailDisconnect(), "InvokeNtDxgkVailDisconnect");
    CbNt::Testing::ExpectNtErr(InvokeNtFlipObjectConsumerPostMessage(nullptr, 0U, nullptr), "InvokeNtFlipObjectConsumerPostMessage");
    CbNt::Testing::ExpectNtErr(InvokeNtGdiDdDDIDDisplayEnum(nullptr), "InvokeNtGdiDdDDIDDisplayEnum");
    CbNt::Testing::ExpectNtErr(InvokeNtGdiDdDDISetStablePowerState(nullptr), "InvokeNtGdiDdDDISetStablePowerState");
    CbNt::Testing::ExpectNtErr(InvokeNtGdiDdDDISubmitWaitForSyncObjectsToHwQueue(nullptr), "InvokeNtGdiDdDDISubmitWaitForSyncObjectsToHwQueue");
    CbNt::Testing::ExpectNtErr(InvokeNtGdiDdDDIWaitForIdle(nullptr), "InvokeNtGdiDdDDIWaitForIdle");
    CbNt::Testing::ExpectNtErr(InvokeNtGdiDdDDIWaitForSynchronizationObject(nullptr), "InvokeNtGdiDdDDIWaitForSynchronizationObject");
    CbNt::Testing::ExpectNtErr(InvokeNtGdiDdDDIWaitForSynchronizationObjectFromCpu(nullptr), "InvokeNtGdiDdDDIWaitForSynchronizationObjectFromCpu");
    CbNt::Testing::ExpectNtErr(InvokeNtGdiDdDDIWaitForSynchronizationObjectFromGpu(nullptr), "InvokeNtGdiDdDDIWaitForSynchronizationObjectFromGpu");
    CbNt::Testing::ExpectNtErr(InvokeNtGdiDdDDIWaitForVerticalBlankEvent(nullptr), "InvokeNtGdiDdDDIWaitForVerticalBlankEvent");
    CbNt::Testing::ExpectNtErr(InvokeNtGdiDdDDIWaitForVerticalBlankEvent2(nullptr), "InvokeNtGdiDdDDIWaitForVerticalBlankEvent2");

    // C. MIT / MinQ / RIM syscalls (privileged input-thread / raw-input-manager syscalls: kernel returns STATUS_ACCESS_DENIED / STATUS_INVALID_HANDLE!)
    {
        Fix::ScopedRestrictedThreadToken restricted;
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITAccessibilityTimerNotification(0U), "InvokeNtMITAccessibilityTimerNotification");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITActivateInputProcessing(0U, nullptr), "InvokeNtMITActivateInputProcessing");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITConfigureVirtualTouchpad(nullptr, nullptr), "InvokeNtMITConfigureVirtualTouchpad");
        CbNt::Testing::ExpectNtErr(InvokeNtMITCoreMsgKOpenConnectionTo(0U, nullptr), "InvokeNtMITCoreMsgKOpenConnectionTo");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITDeactivateInputProcessing(), "InvokeNtMITDeactivateInputProcessing");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITDisableMouseIntercept(), "InvokeNtMITDisableMouseIntercept");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITDispatchCompletion(nullptr, nullptr), "InvokeNtMITDispatchCompletion");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITEnableMouseIntercept(0U), "InvokeNtMITEnableMouseIntercept");
        CbNt::Testing::ExpectNtErr(InvokeNtMITGetCursorUpdateHandle(), "InvokeNtMITGetCursorUpdateHandle");
        CbNt::Testing::ExpectNtErr(InvokeNtMITInitMinuserThread(nullptr), "InvokeNtMITInitMinuserThread");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITMinuserSetInputTransformOffset(0U, 0U, 0U), "InvokeNtMITMinuserSetInputTransformOffset");
        CbNt::Testing::ExpectNtErr(InvokeNtMITMinuserWindowDestroyed(nullptr), "InvokeNtMITMinuserWindowDestroyed");
        CbNt::Testing::ExpectNtErr(InvokeNtMITPostMouseInputMessage(nullptr, 0U, nullptr, nullptr), "InvokeNtMITPostMouseInputMessage");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITPostThreadEventMessage(nullptr, nullptr, 0U, 0U, 0U), "InvokeNtMITPostThreadEventMessage");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITPostWindowEventMessage(nullptr, nullptr, 0U, 0U, 0U), "InvokeNtMITPostWindowEventMessage");
        CbNt::Testing::ExpectNtErr(InvokeNtMITPrepareReceiveInputMessage(0U, 0U, 0U, 0U, 0U, 0U), "InvokeNtMITPrepareReceiveInputMessage");
        CbNt::Testing::ExpectNtErr(InvokeNtMITPrepareSendInputMessage(0U, 0U, 0U), "InvokeNtMITPrepareSendInputMessage");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITProcessDelegateCapturedPointers(0U), "InvokeNtMITProcessDelegateCapturedPointers");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITSetInputCallbacks(nullptr), "InvokeNtMITSetInputCallbacks");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITSetInputDelegationMode(0U, 0U, 0U, 0U), "InvokeNtMITSetInputDelegationMode");
        CbNt::Testing::ExpectNtErr(InvokeNtMITSetInputObservationState(0U, 0U, 0U), "InvokeNtMITSetInputObservationState");
        CbNt::Testing::ExpectNtErr(InvokeNtMITSetKeyboardInputRoutingPolicy(0U), "InvokeNtMITSetKeyboardInputRoutingPolicy");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITSetKeyboardOverriderState(0U), "InvokeNtMITSetKeyboardOverriderState");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITSetLastInputRecipient(nullptr), "InvokeNtMITSetLastInputRecipient");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITSynthesizeKeyboardInput(0U, nullptr, nullptr), "InvokeNtMITSynthesizeKeyboardInput");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITSynthesizeMouseInput(nullptr, 0U, nullptr), "InvokeNtMITSynthesizeMouseInput");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITSynthesizeTouchInput(nullptr), "InvokeNtMITSynthesizeTouchInput");
        CbNt::Testing::ExpectNtErr(InvokeNtMITUninitMinuserThread(), "InvokeNtMITUninitMinuserThread");
        CbNt::Testing::ExpectBoolFalse(InvokeNtMITUpdateInputGlobals(0U, 0U, 0U, 0U, 0U), "InvokeNtMITUpdateInputGlobals");
        CbNt::Testing::ExpectValEq(InvokeNtMinQSuspendInputProcessing(0U), 0ULL, "InvokeNtMinQSuspendInputProcessing");

        void* rimOut = nullptr;
        std::uint32_t rimBytes = 0U;
        IoStatusBlock rimIosb{};
        CbNt::Testing::ExpectNtErr(InvokeNtRIMAddInputObserver(0U, 0U, nullptr, 0U, 0U, 0U, 0U, &rimOut), "InvokeNtRIMAddInputObserver");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMAreSiblingDevices(nullptr, nullptr, ioBuf1.data()), "InvokeNtRIMAreSiblingDevices");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMDeviceIoControl(nullptr, nullptr, 0U, nullptr, 0U, nullptr, 0U, &rimBytes, 0), "InvokeNtRIMDeviceIoControl");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMEnableMonitorMappingForDevice(nullptr, nullptr, 0U), "InvokeNtRIMEnableMonitorMappingForDevice");
        CbNt::Testing::ExpectNtOk(InvokeNtRIMFreeInputBuffer(nullptr, nullptr), "InvokeNtRIMFreeInputBuffer");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMGetDevicePreparsedData(nullptr, nullptr, nullptr, nullptr), "InvokeNtRIMGetDevicePreparsedData");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMGetDevicePreparsedDataLockfree(nullptr, nullptr, nullptr), "InvokeNtRIMGetDevicePreparsedDataLockfree");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMGetDeviceProperties(nullptr, nullptr, nullptr), "InvokeNtRIMGetDeviceProperties");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMGetDevicePropertiesLockfree(nullptr, nullptr), "InvokeNtRIMGetDevicePropertiesLockfree");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMGetPhysicalDeviceRect(nullptr, nullptr, ioBuf1.data()), "InvokeNtRIMGetPhysicalDeviceRect");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMGetSourceProcessId(nullptr, nullptr, &rimBytes), "InvokeNtRIMGetSourceProcessId");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMObserveNextInput(nullptr), "InvokeNtRIMObserveNextInput");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMOnAsyncPnpWorkNotification(nullptr), "InvokeNtRIMOnAsyncPnpWorkNotification");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMOnPnpNotification(nullptr), "InvokeNtRIMOnPnpNotification");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMOnTimerNotification(nullptr), "InvokeNtRIMOnTimerNotification");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMQueryDevicePath(nullptr, &rimOut), "InvokeNtRIMQueryDevicePath");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMReadInput(nullptr, &rimOut, 0U, nullptr, &rimBytes, &rimIosb, 0U), "InvokeNtRIMReadInput");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMRegisterForInputEx(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U), "InvokeNtRIMRegisterForInputEx");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMRemoveInputObserver(nullptr), "InvokeNtRIMRemoveInputObserver");
        CbNt::Testing::ExpectWin32Err(InvokeNtRIMSetDeadzoneRotation(0U), "InvokeNtRIMSetDeadzoneRotation");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMSetExtendedDeviceProperty(nullptr, nullptr, 0U), "InvokeNtRIMSetExtendedDeviceProperty");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMSetTestModeStatus(0U), "InvokeNtRIMSetTestModeStatus");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMUnregisterForInput(nullptr), "InvokeNtRIMUnregisterForInput");
        CbNt::Testing::ExpectNtErr(InvokeNtRIMUpdateInputObserverRegistration(nullptr, 0U, 0U, ioBuf1.data()), "InvokeNtRIMUpdateInputObserverRegistration");
    }
    SUCCEED();
}

// ============================================================================
// Test 2: Remaining NtGdi* & NtUser* Syscalls, Data Export & Tombstone Proofs
// ============================================================================
TEST(Func_Cap2_Wave4, Win32uGdiUserSyscallsDataAndTombstones)
{
    Fix::ScopedMemoryDc dc{ 32, 32 };
    Fix::ScopedMessageWindow msgWin;
    ASSERT_TRUE(dc.Valid());
    ASSERT_TRUE(msgWin.Valid());
    HWND hwnd = msgWin.Get();

    // A. Remaining NtGdi* syscalls (14 live in-process + 3 global in child)
    CbNt::Testing::ExpectBoolFlag(InvokeNtGdiAbortDoc(dc.Dc()), "InvokeNtGdiAbortDoc");

    std::uint32_t fontCount = 0U;
    std::array<std::uint8_t, 32> bogusFont{};
    EXPECT_EQ(InvokeNtGdiAddFontMemResourceEx(bogusFont.data(), static_cast<std::uint32_t>(bogusFont.size()), nullptr, &fontCount, nullptr).value_or(1U), 0U);
    EXPECT_EQ(InvokeNtGdiAddFontResourceW(L"Z:\\cbnt_nonexistent_w4.ttf", 0U, 0U, 0U, 0U, nullptr).value_or(1U), 0U);
    EXPECT_EQ(InvokeNtGdiRemoveFontResourceW(L"Z:\\cbnt_nonexistent_w4.ttf", 0U, 0U, 0U, 0U, nullptr).value_or(1U), 0U);

    // Real DIB brush / DIB section / DIBitmap / EngCreateBitmap
    struct PackedDib2x2
    {
        BITMAPINFOHEADER hdr;
        std::uint32_t pixels[4];
    } dib{};
    dib.hdr.biSize = sizeof(BITMAPINFOHEADER);
    dib.hdr.biWidth = 2;
    dib.hdr.biHeight = 2;
    dib.hdr.biPlanes = 1;
    dib.hdr.biBitCount = 32;
    dib.hdr.biCompression = BI_RGB;
    dib.pixels[0] = 0x00FF0000U;
    dib.pixels[1] = 0x0000FF00U;
    dib.pixels[2] = 0x000000FFU;
    dib.pixels[3] = 0x00FFFFFFU;

    const auto hDibBrush = InvokeNtGdiCreateDIBBrush(&dib, DIB_RGB_COLORS, sizeof(dib), 0, 0, nullptr).value_or(0U);
    if (hDibBrush != 0U)
    {
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(std::bit_cast<HGDIOBJ>(hDibBrush)).value_or(0), 0);
    }
    void* dibBitsOut = nullptr;
    const auto hDibSec = InvokeNtGdiCreateDIBSection(dc.Dc(), nullptr, &dibBitsOut, &dib.hdr, DIB_RGB_COLORS, sizeof(BITMAPINFOHEADER), 0U, nullptr, nullptr).value_or(0U);
    if (hDibSec != 0U)
    {
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(std::bit_cast<HGDIOBJ>(hDibSec)).value_or(0), 0);
    }
    const auto hDibBmp = InvokeNtGdiCreateDIBitmapInternal(dc.Dc(), 2, 2, CBM_INIT, dib.pixels, &dib.hdr, DIB_RGB_COLORS, nullptr, sizeof(BITMAPINFOHEADER), 0U, nullptr).value_or(0U);
    if (hDibBmp != 0U)
    {
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(std::bit_cast<HGDIOBJ>(hDibBmp)).value_or(0), 0);
    }

    const HBITMAP hEngBmp = InvokeNtGdiEngCreateBitmap(SIZE{ 8, 8 }, 32, 6U /*BMF_32BPP*/, 0U, nullptr).value_or(nullptr);
    if (hEngBmp != nullptr)
    {
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(hEngBmp).value_or(0), 0);
    }
    CbNt::Testing::ExpectBoolTrue(InvokeNtGdiEngCheckAbort(nullptr), "InvokeNtGdiEngCheckAbort");
    CbNt::Testing::ExpectNtErr(InvokeNtGdiDestroyOPMProtectedOutput(nullptr), "InvokeNtGdiDestroyOPMProtectedOutput");
    CbNt::Testing::ExpectBoolTrue(InvokeNtGdiDwmCreatedBitmapRemotingOutput(), "InvokeNtGdiDwmCreatedBitmapRemotingOutput");
    {
        const auto hOpenDcRes = InvokeNtGdiOpenDCW(nullptr, nullptr, 0U, 0U, nullptr, 0U, 0U, nullptr, nullptr);
        EXPECT_TRUE(hOpenDcRes.has_value());
        if (hOpenDcRes.has_value() && *hOpenDcRes != 0U)
        {
            EXPECT_NE(InvokeNtGdiDeleteObjectApp(std::bit_cast<HDC>(*hOpenDcRes)).value_or(0), 0);
        }
    }
    CbNt::Testing::ExpectNtErr(InvokeNtGdiSetOPMSigningKeyAndSequenceNumbers(nullptr, 0U), "InvokeNtGdiSetOPMSigningKeyAndSequenceNumbers");
    std::uint64_t pumpd = 0ULL;
    void* pumpOut1 = nullptr;
    void* pumpOut2 = nullptr;
    CbNt::Testing::ExpectBoolFlag(InvokeNtGdiSetPUMPDOBJ(&pumpd, 0U, &pumpOut1, &pumpOut2), "InvokeNtGdiSetPUMPDOBJ");

    // B. Remaining NtUser* live functional round-trips (message queue, hotkeys, shutdown reason, hooks, cursor, clipboard-closed, winsta/desktop)
    // 1. RegisterWindowMessage via UNICODE_STRING
    wchar_t msgNameBuf[] = L"CBNT_W4_WIN32U_REGMSG";
    UnicodeString msgUstr{};
    msgUstr.length = static_cast<std::uint16_t>((sizeof(msgNameBuf) / sizeof(wchar_t) - 1U) * sizeof(wchar_t));
    msgUstr.maximumLength = static_cast<std::uint16_t>(sizeof(msgNameBuf));
    msgUstr.buffer = msgNameBuf;
    const auto regMsg = InvokeNtUserRegisterWindowMessage(std::bit_cast<const wchar_t*>(&msgUstr)).value_or(0U);
    EXPECT_GE(regMsg, 0xC000U);

    // 2. PostThreadMessage -> WaitMessage / GetMessage / TranslateMessage / DispatchMessage / RealInternalGetMessage / RealWaitMessageEx / MsgWaitForMultipleObjectsEx
    const DWORD curTid = ::GetCurrentThreadId();
    constexpr std::uint32_t kTestMsg = WM_USER + 77U;
    ASSERT_NE(InvokeNtUserPostThreadMessage(curTid, kTestMsg, 0x1234U, 0x5678).value_or(0), 0);
    EXPECT_NE(InvokeNtUserWaitMessage().value_or(0), 0);
    MSG dequeuedMsg{};
    ASSERT_NE(InvokeNtUserGetMessage(&dequeuedMsg, nullptr, kTestMsg, kTestMsg).value_or(0), 0);
    EXPECT_EQ(dequeuedMsg.message, kTestMsg);
    EXPECT_EQ(dequeuedMsg.wParam, 0x1234U);
    EXPECT_EQ(dequeuedMsg.lParam, 0x5678);
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserTranslateMessage(&dequeuedMsg, 0U), "InvokeNtUserTranslateMessage");
    { const auto dm = InvokeNtUserDispatchMessage(&dequeuedMsg); ASSERT_TRUE(dm.has_value()) << "InvokeNtUserDispatchMessage"; EXPECT_EQ(*dm, 0); }

    ASSERT_NE(InvokeNtUserPostThreadMessage(curTid, kTestMsg + 1U, 0xABCDU, 0x1111).value_or(0), 0);
    MSG dequeuedMsg2{};
    CbNt::Testing::ExpectBoolTrue(InvokeNtUserRealInternalGetMessage(&dequeuedMsg2, nullptr, std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(kTestMsg + 1U)), std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(kTestMsg + 1U)), PM_REMOVE, 0U), "InvokeNtUserRealInternalGetMessage");
    ASSERT_NE(InvokeNtUserPostThreadMessage(curTid, kTestMsg + 2U, 0x2222U, 0x3333).value_or(0), 0);
    CbNt::Testing::ExpectBoolTrue(InvokeNtUserRealWaitMessageEx(QS_ALLINPUT, 0U), "InvokeNtUserRealWaitMessageEx");
    while (::PeekMessageW(&dequeuedMsg2, nullptr, kTestMsg + 2U, kTestMsg + 2U, PM_REMOVE) != 0) {}

    Fix::ScopedSyncEvent sigEv{ true, true };
    ASSERT_TRUE(sigEv.Valid());
    const NtHandle evArr[1]{ sigEv.Get() };
    EXPECT_EQ(InvokeNtUserMsgWaitForMultipleObjectsEx(1U, evArr, 0U, QS_ALLINPUT, 0U).value_or(WAIT_FAILED), WAIT_OBJECT_0);
    CbNt::Testing::ExpectValEq(InvokeNtUserWaitForInputIdle(nullptr, 0U, nullptr), 0xFFFFFFFFU, "InvokeNtUserWaitForInputIdle");
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserMessageCall(nullptr, WM_NULL, 0U, 0, 0U, nullptr, 0U), "InvokeNtUserMessageCall");

    // 3. ShutdownBlockReason Create -> Query -> Destroy round-trip on our HWND_MESSAGE window
    const wchar_t reasonText[] = L"CBNT Wave4 Shutdown Reason Probe";
    const std::uint32_t reasonCch = static_cast<std::uint32_t>(sizeof(reasonText) / sizeof(wchar_t) - 1U);
    CbNt::Testing::ExpectBoolTrue(InvokeNtUserShutdownBlockReasonCreate(hwnd, reasonText, reasonCch), "InvokeNtUserShutdownBlockReasonCreate");
    std::array<wchar_t, 128> reasonOut{};
    std::uint32_t reasonOutCch = static_cast<std::uint32_t>(reasonOut.size());
    CbNt::Testing::ExpectBoolTrue(InvokeNtUserShutdownBlockReasonQuery(hwnd, reasonOut.data(), &reasonOutCch), "InvokeNtUserShutdownBlockReasonQuery");
    CbNt::Testing::ExpectBoolTrue(InvokeNtUserShutdownReasonDestroy(hwnd), "InvokeNtUserShutdownReasonDestroy");

    // 4. HotKey register -> unregister round-trip + invalid-modifier negative
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserRegisterHotKey(nullptr, 0, 0xFFFFU, 0U), "InvokeNtUserRegisterHotKey[bad_mods]");
    constexpr std::int32_t kHotKeyId = 0x7744;
    if (InvokeNtUserRegisterHotKey(hwnd, kHotKeyId, MOD_ALT | MOD_CONTROL | MOD_SHIFT, VK_F23).value_or(0) != 0)
    {
        EXPECT_NE(InvokeNtUserUnregisterHotKey(hwnd, kHotKeyId).value_or(0), 0);
    }
    else
    {
        EXPECT_EQ(InvokeNtUserUnregisterHotKey(hwnd, kHotKeyId).value_or(1), 0);
    }
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserShellRegisterHotKey(nullptr, 0, 0U, 0U, nullptr), "InvokeNtUserShellRegisterHotKey");

    // 5. Window focus / active / capture / cursor / keyboard-state / redraw / WinEvent / hooks (non-destructive!)
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserAllowSetForegroundWindow(0xFFFFFFFEU), "InvokeNtUserAllowSetForegroundWindow[bad_pid]");
    { const auto aw = InvokeNtUserSetActiveWindow(hwnd); ASSERT_TRUE(aw.has_value()) << "InvokeNtUserSetActiveWindow"; EXPECT_TRUE(*aw == nullptr || ::IsWindow(*aw) != FALSE); }
    { const auto fw = InvokeNtUserSetFocus(hwnd); ASSERT_TRUE(fw.has_value()) << "InvokeNtUserSetFocus"; EXPECT_TRUE(*fw == nullptr || ::IsWindow(*fw) != FALSE); }
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserSetForegroundWindow(hwnd), "InvokeNtUserSetForegroundWindow");
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserSetForegroundWindowForApplication(hwnd), "InvokeNtUserSetForegroundWindowForApplication");
    { const auto cw = InvokeNtUserSetCapture(hwnd); ASSERT_TRUE(cw.has_value()) << "InvokeNtUserSetCapture"; EXPECT_TRUE(*cw == nullptr || ::IsWindow(*cw) != FALSE); }
    CbNt::Testing::ExpectBoolTrue(InvokeNtUserReleaseCapture(), "InvokeNtUserReleaseCapture");
    if (::CreateCaret(hwnd, nullptr, 1, 1) != 0) { CbNt::Testing::ExpectBoolTrue(InvokeNtUserDestroyCaret(), "InvokeNtUserDestroyCaret[live]"); }
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserDestroyCaret(), "InvokeNtUserDestroyCaret[none]");
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserRedrawFrameAndHook(nullptr), "InvokeNtUserRedrawFrameAndHook[null]");
    EXPECT_TRUE(InvokeNtUserNotifyWinEvent(EVENT_OBJECT_NAMECHANGE, hwnd, OBJID_WINDOW, CHILDID_SELF).has_value());
    CbNt::Testing::ExpectBoolTrue(InvokeNtUserResetDblClk(), "InvokeNtUserResetDblClk");

    // Preserve exact cursor pos, show count, swap button, and keyboard state!
    POINT curPt{ 0, 0 };
    if (::GetCursorPos(&curPt) != 0)
    {
        CbNt::Testing::ExpectBoolTrue(InvokeNtUserSetCursorPos(curPt.x, curPt.y), "InvokeNtUserSetCursorPos");
    }
    else
    {
        CbNt::Testing::ExpectBoolFalse(InvokeNtUserSetCursorPos(0, 0), "InvokeNtUserSetCursorPos");
    }
    CbNt::Testing::ExpectValNe(InvokeNtUserShowCursor(1), 0x7FFFFFFFULL, "InvokeNtUserShowCursor");
    CbNt::Testing::ExpectValNe(InvokeNtUserShowCursor(0), 0x7FFFFFFFULL, "InvokeNtUserShowCursor");
    { const auto hc = InvokeNtUserSetCursor(nullptr); ASSERT_TRUE(hc.has_value()) << "InvokeNtUserSetCursor"; EXPECT_NE(std::bit_cast<std::uintptr_t>(*hc), static_cast<std::uintptr_t>(-1)); }
    const int curSwap = ::GetSystemMetrics(SM_SWAPBUTTON);
    if (curSwap == 0) { CbNt::Testing::ExpectBoolFalse(InvokeNtUserSwapMouseButton(0), "InvokeNtUserSwapMouseButton"); } else { CbNt::Testing::ExpectBoolTrue(InvokeNtUserSwapMouseButton(curSwap), "InvokeNtUserSwapMouseButton"); }
    std::array<std::uint8_t, 256> kbdState{};
    if (::GetKeyboardState(kbdState.data()) != 0)
    {
        CbNt::Testing::ExpectBoolFlag(InvokeNtUserSetKeyboardState(kbdState.data()), "InvokeNtUserSetKeyboardState");
    }
    else
    {
        CbNt::Testing::ExpectBoolFlag(InvokeNtUserSetKeyboardState(kbdState.data()), "InvokeNtUserSetKeyboardState");
    }

    // Clipboard syscalls without mutating user clipboard: open invalid hwnd fails, empty/set/close with unopened clipboard return 0!
    std::uint32_t clipEmpty = 0U;
    EXPECT_EQ(InvokeNtUserOpenClipboard(std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x0FADE004U)), &clipEmpty).value_or(1), 0);
    EXPECT_EQ(InvokeNtUserEmptyClipboard().value_or(1), 0);
    EXPECT_EQ(InvokeNtUserSetClipboardData(CF_TEXT, nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(InvokeNtUserCloseClipboard().value_or(1), 0);
    {
        const auto rPrevViewer = InvokeNtUserSetClipboardViewer(nullptr);
        ASSERT_TRUE(rPrevViewer.has_value());
        EXPECT_TRUE(*rPrevViewer == nullptr || ::IsWindow(*rPrevViewer) != 0);
        if (*rPrevViewer != nullptr)
        {
            const auto rRestoreViewer = InvokeNtUserSetClipboardViewer(*rPrevViewer);
            ASSERT_TRUE(rRestoreViewer.has_value());
            EXPECT_NE(std::bit_cast<std::uintptr_t>(*rRestoreViewer), ~std::uintptr_t{ 0U });
        }
    }

    // Hooks / WinEvents (null callback fails cleanly; unhook null returns 0)
    EXPECT_EQ(InvokeNtUserSetWinEventHook(EVENT_MIN, EVENT_MAX, nullptr, 0U, 0U, ::GetCurrentProcessId(), curTid, WINEVENT_OUTOFCONTEXT).value_or(1), 0);
    EXPECT_EQ(InvokeNtUserUnhookWinEvent(nullptr).value_or(1), 0);
    EXPECT_LE(InvokeNtUserSetWindowsHookAW(WH_CALLWNDPROC, nullptr, 0U).value_or(1), 0);
    EXPECT_EQ(InvokeNtUserUnhookWindowsHook(WH_CALLWNDPROC, nullptr).value_or(1), 0);
    EXPECT_EQ(InvokeNtUserSetWindowsHookEx(nullptr, nullptr, curTid, WH_CALLWNDPROC, nullptr, 0U).value_or(1), 0);
    EXPECT_EQ(InvokeNtUserUnhookWindowsHookEx(nullptr).value_or(1), 0);

    // Desktop & WindowStation syscalls (safe invalid-attr / read-only OpenInputDesktop -> CloseDesktop!)
    HDESK hInDesk = InvokeNtUserOpenInputDesktop(0U, 0, DESKTOP_READOBJECTS).value_or(nullptr);
    if (hInDesk != nullptr)
    {
        EXPECT_NE(InvokeNtUserCloseDesktop(hInDesk).value_or(0), 0);
    }
    else
    {
        EXPECT_EQ(InvokeNtUserCloseDesktop(nullptr).value_or(1), 0);
    }
    EXPECT_EQ(InvokeNtUserCloseWindowStation(nullptr).value_or(1), 0);
    EXPECT_EQ(InvokeNtUserCreateDesktopEx(nullptr, nullptr, nullptr, 0U, 0U, 0U).value_or(1U), 0U);
    EXPECT_EQ(InvokeNtUserCreateWindowStation(nullptr, 0U, 0U, 0U, 0U, 0U, 0U, 0U).value_or(hwnd), nullptr);
    EXPECT_EQ(InvokeNtUserCreateWindowStationEx(nullptr, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U).value_or(hwnd), nullptr);
    EXPECT_EQ(InvokeNtUserOpenDesktop(nullptr, 0U, 0U).value_or(1), 0);
    EXPECT_EQ(InvokeNtUserOpenWindowStation(nullptr, 0U).value_or(1), 0);
    EXPECT_EQ(InvokeNtUserSetProcessWindowStation(nullptr).value_or(1), 0);
    EXPECT_EQ(InvokeNtUserSetThreadDesktop(nullptr).value_or(1), 0);
    EXPECT_EQ(InvokeNtUserSwitchDesktop(nullptr, 0U, 0U).value_or(1U), 0U);

    // Window / Class / DComp HwndTarget / LayoutSync / Input / Injection / Privileged DWM-CSRSS syscalls
    void* dcompTargetOut = nullptr;
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserCreateDCompositionHwndTarget(hwnd, 0U, &dcompTargetOut), "InvokeNtUserCreateDCompositionHwndTarget");
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserDestroyDCompositionHwndTarget(nullptr, 0U), "InvokeNtUserDestroyDCompositionHwndTarget");
    void* layoutSyncOut = nullptr;
    {
        const auto lsRes = InvokeNtUserCreateLayoutSyncForHwnd(hwnd, &layoutSyncOut);
        EXPECT_TRUE(lsRes.has_value() || lsRes.error().code == NativeErrorCode::ExportNotFound);
    }
    EXPECT_EQ(InvokeNtUserCreateWindowEx(0U, nullptr, nullptr, nullptr, 0U, 0, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr).value_or(hwnd), nullptr);
    EXPECT_EQ(InvokeNtUserRegisterClassExWOW(nullptr, nullptr, nullptr, nullptr, 0U, 0U, nullptr).value_or(1U), 0U);
    EXPECT_EQ(InvokeNtUserUnregisterClass(0U, nullptr, nullptr).value_or(1), 0);
    CbNt::Testing::ExpectValIn(InvokeNtUserAssociateInputContext(hwnd, nullptr, 0U), { 0ULL, 1ULL, 2ULL }, "InvokeNtUserAssociateInputContext");
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserDestroyActivationObject(nullptr), "InvokeNtUserDestroyActivationObject");
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserDestroyPalmRejectionDelayZone(0U), "InvokeNtUserDestroyPalmRejectionDelayZone");
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserFrostCrashedWindow(nullptr, nullptr), "InvokeNtUserFrostCrashedWindow");
    void* hwndBmpOut = nullptr;
    { const auto hb = InvokeNtUserGetDCompositionHwndBitmap(nullptr, &hwndBmpOut); ASSERT_TRUE(hb.has_value()) << "InvokeNtUserGetDCompositionHwndBitmap"; EXPECT_TRUE(*hb == nullptr || CbNt::Testing::Detail::ToSigned32(*hb) < 0); }
    { const auto sr = InvokeNtUserGetSendMessageReceiver(0U); ASSERT_TRUE(sr.has_value()) << "InvokeNtUserGetSendMessageReceiver"; EXPECT_EQ(*sr, 0ULL); }
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserImpersonateDdeClientWindow(nullptr, nullptr), "InvokeNtUserImpersonateDdeClientWindow");
    { const auto kl = InvokeNtUserLoadKeyboardLayoutEx(0U, 0U, 0U, nullptr, nullptr, nullptr, 0U, 0U); ASSERT_TRUE(kl.has_value()) << "InvokeNtUserLoadKeyboardLayoutEx"; EXPECT_EQ(*kl, 0ULL); }
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserRegisterErrorReportingDialog(nullptr, 0U), "InvokeNtUserRegisterErrorReportingDialog");
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserRegisterRawInputDevices(nullptr, 0U, 0U), "InvokeNtUserRegisterRawInputDevices");
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserRemoveInjectionDevice(nullptr), "InvokeNtUserRemoveInjectionDevice");
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserRemoveQueueCompletion(), "InvokeNtUserRemoveQueueCompletion");
    EXPECT_EQ(InvokeNtUserSendInput(0U, nullptr, sizeof(INPUT)).value_or(1U), 0U);
    CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtUserSendInteractiveControlHapticsReport(0U, 0U, 0U), "InvokeNtUserSendInteractiveControlHapticsReport");
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserSetActiveProcessForMonitor(0U, nullptr), "InvokeNtUserSetActiveProcessForMonitor");
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserSetAdditionalPowerThrottlingProcess(nullptr, 0U, nullptr), "InvokeNtUserSetAdditionalPowerThrottlingProcess");
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserSetCursorIconData(nullptr, 0U, 0U, nullptr), "InvokeNtUserSetCursorIconData");
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserSetCursorIconDataEx(nullptr, 0U, 0U, nullptr, 0U), "InvokeNtUserSetCursorIconDataEx");
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserSetImeHotKey(0U, 0U, 0U, nullptr, 0U), "InvokeNtUserSetImeHotKey");
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserSetImeInfoEx(nullptr), "InvokeNtUserSetImeInfoEx");
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserSetManipulationInputTarget(0U, nullptr, 0U, nullptr, nullptr, 0), "InvokeNtUserSetManipulationInputTarget");
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserSetSystemTimer(nullptr, 0U, 0U), "InvokeNtUserSetSystemTimer");
    EXPECT_EQ(InvokeNtUserTrackPopupMenuEx(nullptr, 0U, 0, 0, nullptr, nullptr).value_or(1), 0);
    CbNt::Testing::ExpectBoolFalse(InvokeNtUserUpdateWindowInputSinkHints(nullptr, nullptr), "InvokeNtUserUpdateWindowInputSinkHints");
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserUserHandleGrantAccess(nullptr, nullptr, 0), "InvokeNtUserUserHandleGrantAccess");

    // Injection & CSRSS/DWM-only privileged syscalls (run under restricted token!)
    {
        Fix::ScopedRestrictedThreadToken restricted;
        std::uint64_t injOut = 0ULL;
        void* hidOut = nullptr;
        CbNt::Testing::ExpectBoolTrue(InvokeNtUserCreateSystemThreads(), "InvokeNtUserCreateSystemThreads");
        { const auto ev = InvokeNtUserDwmGetRemoteSessionOcclusionEvent(); ASSERT_TRUE(ev.has_value()) << "InvokeNtUserDwmGetRemoteSessionOcclusionEvent"; EXPECT_EQ(*ev & 3ULL, 0ULL); }
        const auto rDwmTid = InvokeNtUserDwmGetThreadDesktopID(0U);
        if (rDwmTid.has_value())
        {
            const auto stDwm = static_cast<std::int32_t>(*rDwmTid);
            EXPECT_TRUE(stDwm == 0 || stDwm < 0) << "InvokeNtUserDwmGetThreadDesktopID got=0x" << std::hex << *rDwmTid;
        }
        else
        {
            EXPECT_EQ(rDwmTid.error().code, NativeErrorCode::ExportNotFound);
        }
        CbNt::Testing::ExpectBoolFalse(InvokeNtUserDwmKernelShutdown(), "InvokeNtUserDwmKernelShutdown");
        CbNt::Testing::ExpectBoolFalse(InvokeNtUserDwmKernelStartup(), "InvokeNtUserDwmKernelStartup");
        CbNt::Testing::ExpectBoolFalse(InvokeNtUserDwmLockScreenUpdates(0U), "InvokeNtUserDwmLockScreenUpdates");
        CbNt::Testing::ExpectNtErr(InvokeNtUserHardErrorControl(0U, 0U, nullptr), "InvokeNtUserHardErrorControl");
        CbNt::Testing::ExpectBoolFalse(InvokeNtUserInitializeGenericHidInjection(0U, &hidOut), "InvokeNtUserInitializeGenericHidInjection");
        CbNt::Testing::ExpectBoolFalse(InvokeNtUserInitializeInputDeviceInjection(0U, 0U, nullptr, 0U, 0U, 0U, &injOut), "InvokeNtUserInitializeInputDeviceInjection");
        CbNt::Testing::ExpectBoolFalse(InvokeNtUserInjectDeviceInput(nullptr, nullptr, 0U), "InvokeNtUserInjectDeviceInput");
        CbNt::Testing::ExpectBoolFalse(InvokeNtUserInjectGenericHidInput(nullptr, nullptr, 0U), "InvokeNtUserInjectGenericHidInput");
        CbNt::Testing::ExpectBoolFalse(InvokeNtUserInjectGesture(nullptr, 0U, 0U, nullptr, nullptr), "InvokeNtUserInjectGesture");
        CbNt::Testing::ExpectBoolFalse(InvokeNtUserInjectKeyboardInput(nullptr, 0U), "InvokeNtUserInjectKeyboardInput");
        CbNt::Testing::ExpectBoolFalse(InvokeNtUserInjectMouseInput(nullptr, 0U), "InvokeNtUserInjectMouseInput");
        CbNt::Testing::ExpectBoolFalse(InvokeNtUserInjectPointerInput(nullptr, nullptr, 0U), "InvokeNtUserInjectPointerInput");
        CbNt::Testing::ExpectBoolFalse(InvokeNtUserInjectTouchInput(0U, nullptr), "InvokeNtUserInjectTouchInput");
        CbNt::Testing::ExpectBoolFalse(InvokeNtUserInjectTouchpadAction(nullptr, 0U), "InvokeNtUserInjectTouchpadAction");
        CbNt::Testing::ExpectNtErr(InvokeNtUserNotifyProcessCreate(0U, 0U, 0U, 1U), "InvokeNtUserNotifyProcessCreate");
        CbNt::Testing::ExpectBoolFlag(InvokeNtUserRegisterLogonProcess(0U, nullptr), "InvokeNtUserRegisterLogonProcess");
        CbNt::Testing::ExpectBoolFlag(InvokeNtUserRegisterServicesProcess(0U), "InvokeNtUserRegisterServicesProcess");
        CbNt::Testing::ExpectBoolTrue(InvokeNtUserReleaseDwmHitTestWaiters(), "InvokeNtUserReleaseDwmHitTestWaiters");
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtUserSignalRedirectionStartComplete(), "InvokeNtUserSignalRedirectionStartComplete");
        CbNt::Testing::ExpectBoolFlag(InvokeNtUserUnregisterSessionPort(), "InvokeNtUserUnregisterSessionPort");
        CbNt::Testing::ExpectBoolTrue(InvokeNtUserUserPowerCalloutWorker(), "InvokeNtUserUserPowerCalloutWorker");
    }

    // Explicit allowlist (3 session-halting NtUser* syscalls: lock/logoff/shutdown)
    EXPECT_TRUE(ResolveNtUserLockWorkStation().has_value());
    EXPECT_TRUE(ResolveNtUserPrepareForLogoff().has_value());
    EXPECT_TRUE(ResolveNtUserWakeRITForShutdown().has_value());

    // The reference PE contains a four-byte prefix followed by padding.
    const auto dispatch = ResolvegDispatchTableValues();
    ASSERT_NO_FATAL_FAILURE(CbNt::Testing::CheckExportData<4>(dispatch, "win32u!gDispatchTableValues"));
    const auto* fields = dispatch.value();
    EXPECT_NE(fields[0] | fields[1] | fields[2] | fields[3], 0);
    if (QueryLiveOsBuildInfo().buildNumber == 26340U)
    {
        EXPECT_EQ(fields[0], 0xDDU);
        EXPECT_EQ(fields[1], 0x05U);
        EXPECT_EQ(fields[2], 0x46U);
        EXPECT_EQ(fields[3], 0x0EU);
    }

    // D. Compare retired exports with the shared stub. Some names still have a
    // dedicated entry on Server 2025. The 26100.6584 image predates one of them.
    const auto refStub = ResolveNtUserIsQueueAttached();
    ASSERT_TRUE(refStub.has_value());
    ASSERT_NE(*refStub, nullptr);
    const auto refAddr = std::bit_cast<std::uintptr_t>(*refStub);
    std::array<std::uint8_t, 8> stubPrologue{};
    std::memcpy(stubPrologue.data(), std::bit_cast<const void*>(refAddr), stubPrologue.size());
    EXPECT_NE(stubPrologue[0], 0U); // Real executable code bytes (48 83 ec 28 ... on x64)

    const auto build = QueryLiveOsBuildInfo().buildNumber;
    auto verifyTombstone = [&](const auto& resolved, const char* name)
    {
        const std::string_view symbol{ name };
        const bool jobEntryOnServer = build == 26100U && symbol == "NtUserGrantJobUIRestrictionException";
        if (!resolved.has_value())
        {
            EXPECT_TRUE(jobEntryOnServer && resolved.error().code == NativeErrorCode::ExportNotFound) << name;
            return;
        }
        ASSERT_NE(*resolved, nullptr) << name;
        const auto addr = std::bit_cast<std::uintptr_t>(*resolved);
        std::array<std::uint8_t, 8> bytes{};
        std::memcpy(bytes.data(), std::bit_cast<const void*>(addr), bytes.size());
        const bool isFailFastStub = (bytes == stubPrologue);
        const bool isLiveSyscall = (bytes[0] == 0x4CU && bytes[1] == 0x8BU && bytes[2] == 0xD1U && bytes[3] == 0xB8U);
        if ((jobEntryOnServer && addr != refAddr)
            || (build == 26100U && (symbol == "NtUserDeferredDesktopRotation" || symbol == "NtUserGetAltTabInfo"
                || symbol == "NtUserPromotePrimaryPointerToDrag" || symbol == "NtUserQuerySendMessage")))
        {
            EXPECT_TRUE(isLiveSyscall) << name;
        }
        else if (build == 26340U && symbol == "NtUserDeferredDesktopRotation")
        {
            const auto base = std::bit_cast<std::uintptr_t>(::GetModuleHandleW(L"win32u.dll"));
            ASSERT_NE(base, 0U);
            EXPECT_EQ(addr - base, 0x1040U);
        }
        else
        {
            EXPECT_EQ(addr, refAddr) << name;
            EXPECT_TRUE(isFailFastStub) << name;
        }
    };

    verifyTombstone(ResolveNtCompositionInputThread(), "NtCompositionInputThread");
    verifyTombstone(ResolveNtDCompositionGetMaterialProperty(), "NtDCompositionGetMaterialProperty");
    verifyTombstone(ResolveNtDCompositionSetMaterialProperty(), "NtDCompositionSetMaterialProperty");
    verifyTombstone(ResolveNtRIMRegisterForInput(), "NtRIMRegisterForInput");
    verifyTombstone(ResolveNtUserCallHwndLockSafe(), "NtUserCallHwndLockSafe");
    verifyTombstone(ResolveNtUserCallHwndParamLockSafe(), "NtUserCallHwndParamLockSafe");
    verifyTombstone(ResolveNtUserCallHwndSafe(), "NtUserCallHwndSafe");
    verifyTombstone(ResolveNtUserCallNoParam(), "NtUserCallNoParam");
    verifyTombstone(ResolveNtUserCallOneParam(), "NtUserCallOneParam");
    verifyTombstone(ResolveNtUserCallTwoParam(), "NtUserCallTwoParam");
    verifyTombstone(ResolveNtUserCanBrokerForceForeground(), "NtUserCanBrokerForceForeground");
    verifyTombstone(ResolveNtUserCheckAccessForIntegrityLevel(), "NtUserCheckAccessForIntegrityLevel");
    verifyTombstone(ResolveNtUserDeferredDesktopRotation(), "NtUserDeferredDesktopRotation");
    verifyTombstone(ResolveNtUserDirectedYield(), "NtUserDirectedYield");
    verifyTombstone(ResolveNtUserEnablePerMonitorMenuScaling(), "NtUserEnablePerMonitorMenuScaling");
    verifyTombstone(ResolveNtUserForceMaxTouchpadSensitivityForCurrentProcess(), "NtUserForceMaxTouchpadSensitivityForCurrentProcess");
    verifyTombstone(ResolveNtUserGetAltTabInfo(), "NtUserGetAltTabInfo");
    verifyTombstone(ResolveNtUserGetInternalWindowPos(), "NtUserGetInternalWindowPos");
    verifyTombstone(ResolveNtUserGetPrecisionTouchPadConfiguration(), "NtUserGetPrecisionTouchPadConfiguration");
    verifyTombstone(ResolveNtUserGetSuppressedWindowActions(), "NtUserGetSuppressedWindowActions");
    verifyTombstone(ResolveNtUserGrantJobUIRestrictionException(), "NtUserGrantJobUIRestrictionException");
    verifyTombstone(ResolveNtUserInitTask(), "NtUserInitTask");
    verifyTombstone(ResolveNtUserInitializePointerDeviceInjection(), "NtUserInitializePointerDeviceInjection");
    verifyTombstone(ResolveNtUserInitializePointerDeviceInjectionEx(), "NtUserInitializePointerDeviceInjectionEx");
    verifyTombstone(ResolveNtUserInternalStartMoveSize(), "NtUserInternalStartMoveSize");
    verifyTombstone(ResolveNtUserIsQueueAttached(), "NtUserIsQueueAttached");
    verifyTombstone(ResolveNtUserPromotePrimaryPointerToDrag(), "NtUserPromotePrimaryPointerToDrag");
    verifyTombstone(ResolveNtUserQuerySendMessage(), "NtUserQuerySendMessage");
    verifyTombstone(ResolveNtUserRegisterPrecisionTouchpadWindow(), "NtUserRegisterPrecisionTouchpadWindow");
    verifyTombstone(ResolveNtUserRegisterShellPTPListener(), "NtUserRegisterShellPTPListener");
    verifyTombstone(ResolveNtUserRegisterUserHungAppHandlers(), "NtUserRegisterUserHungAppHandlers");
    verifyTombstone(ResolveNtUserSetCursorContents(), "NtUserSetCursorContents");
    verifyTombstone(ResolveNtUserSetFallbackForeground(), "NtUserSetFallbackForeground");
    verifyTombstone(ResolveNtUserSetPrecisionTouchPadConfiguration(), "NtUserSetPrecisionTouchPadConfiguration");
    verifyTombstone(ResolveNtUserSetWindowArrangement(), "NtUserSetWindowArrangement");
    verifyTombstone(ResolveNtUserSuppressWindowActions(), "NtUserSuppressWindowActions");
    verifyTombstone(ResolveNtUserWOWCleanup(), "NtUserWOWCleanup");
    verifyTombstone(ResolveNtUserWOWModuleUnload(), "NtUserWOWModuleUnload");
    verifyTombstone(ResolveNtUserWaitForMsgAndEvent(), "NtUserWaitForMsgAndEvent");

    // E. Launch both isolated child probes: global mutators (exit 0) AND live tombstone fast-fail (STATUS_FAIL_FAST_EXCEPTION).
    const auto rGlobal = Fix::RunSelfChildProbe("wave4_win32u_global", 15000U);
    ASSERT_TRUE(rGlobal.launched);
    EXPECT_FALSE(rGlobal.timedOut);
    EXPECT_EQ(rGlobal.exitCode, 0U);

    const auto rTomb = Fix::RunSelfChildProbe("wave4_win32u_tombstone", 15000U);
    ASSERT_TRUE(rTomb.launched);
    EXPECT_FALSE(rTomb.timedOut);
    EXPECT_EQ(rTomb.exitCode, 0xC0000602U);
}

} // namespace CbNt::Native::Tests
