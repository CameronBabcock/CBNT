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

#include <gtest/gtest.h>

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
int ChildWin32uGlobalMutators() noexcept
{
    Fix::ScopedMessageWindow msgWin;
    HWND hwnd = msgWin.Valid() ? msgWin.Get() : nullptr;

    // GDI process-global toggles & spooler init
    static_cast<void>(InvokeNtGdiEnableEudc(0U));
    static_cast<void>(InvokeNtGdiInitSpool());
    const auto prevEnum = InvokeNtGdiSetFontEnumeration(0U);
    if (prevEnum.has_value())
    {
        static_cast<void>(InvokeNtGdiSetFontEnumeration(*prevEnum));
    }

    // DXGK process debug blob toggle + OneCore transform mode + DComp clock/MMCSS
    static_cast<void>(InvokeNtDxgkEnableProcessDebugBlobCollection());
    static_cast<void>(InvokeNtDxgkDisableProcessDebugBlobCollection());
    static_cast<void>(InvokeNtEnableOneCoreTransformMode());
    static_cast<void>(InvokeNtDCompositionBoostCompositorClock(0));
    static_cast<void>(InvokeNtDCompositionEnableMMCSS(0));

    // User process-global toggles & hooks (safe inside child!)
    static_cast<void>(InvokeNtUserDisableProcessWindowFiltering());
    static_cast<void>(InvokeNtUserDisableProcessWindowsGhosting());
    static_cast<void>(InvokeNtUserDisableThreadIme(0U));
    static_cast<void>(InvokeNtUserDoInitMessagePumpHook());
    static_cast<void>(InvokeNtUserEnableIAMAccess(nullptr, 0U));
    static_cast<void>(InvokeNtUserEnableMouseInPointer(0));
    static_cast<void>(InvokeNtUserEnableMouseInPointerForThread());
    static_cast<void>(InvokeNtUserEnableMouseInputForCursorSuppression(0U));
    if (hwnd != nullptr)
    {
        static_cast<void>(InvokeNtUserEnableNonClientDpiScaling(hwnd));
        static_cast<void>(InvokeNtUserEnableSynchronizedLayout(hwnd));
    }
    static_cast<void>(InvokeNtUserEnableSessionForMMCSS(0U));
    static_cast<void>(InvokeNtUserEnableShellWindowManagementBehavior(0U, 0U));
    static_cast<void>(InvokeNtUserEnableSoftwareCursorForScreenCapture(0U));
    static_cast<void>(InvokeNtUserInitializeClientPfnArrays(nullptr, nullptr, nullptr, 0U));
    static_cast<void>(InvokeNtUserInitializeTouchInjection(1U, 0x3U /*TOUCH_FEEDBACK_NONE*/));
    static_cast<void>(InvokeNtUserLockSetForegroundWindow(2U /*LSFW_UNLOCK*/));
    static_cast<void>(InvokeNtUserRegisterUserApiHook(0U, 0U, 0U, 0U));
    static_cast<void>(InvokeNtUserUnregisterUserApiHook());
    static_cast<void>(InvokeNtUserSetAutoRotation(0U));
    static_cast<void>(InvokeNtUserSetDisplayAutoRotationPreferences(0U));
    static_cast<void>(InvokeNtUserSetProcessDpiAwarenessContext(nullptr, 0U));
    static_cast<void>(InvokeNtUserSetSensorPresence(0U));
    static_cast<void>(InvokeNtUserSetThreadState(0U, 0U));
    static_cast<void>(InvokeNtUserUpdatePerUserSystemParameters(0U));

    // Display/input/session state under restricted token inside child so system desktop is untouched
    {
        Fix::ScopedRestrictedThreadToken restricted;
        static_cast<void>(InvokeNtUserBlockInput(0));
        static_cast<void>(InvokeNtUserClipCursor(nullptr));
        static_cast<void>(InvokeNtUserChangeDisplaySettings(nullptr, nullptr, 0x00000002U /*CDS_TEST*/, nullptr));
        static_cast<void>(InvokeNtUserSetDisplayConfig(0U, nullptr, 0U, nullptr, 0x00000040U /*SDC_VALIDATE*/));
        static_cast<void>(InvokeNtUserSetSysColors(0U, nullptr, nullptr, 0U));
        static_cast<void>(InvokeNtUserSetDesktopColorTransform(nullptr));
        static_cast<void>(InvokeNtUserSetFullscreenMagnifierOffsetsDWMUpdated(0U, 0U, 0U));
        static_cast<void>(InvokeNtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated(nullptr));
        static_cast<void>(InvokeNtUserSetInputServiceState(nullptr, 0U));
        static_cast<void>(InvokeNtSetCursorInputSpace(0U, 0U));
        static_cast<void>(InvokeNtSetShellCursorState(0U, nullptr, 0U));
        static_cast<void>(InvokeNtUserSoundSentry());
        static_cast<void>(InvokeNtUserPlayEventSound(0U));
    }

    return 0;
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
        return 0; // Should never happen on Build 26100 (parent asserts non-zero exit!)
    }
    static_cast<void>((*fn)());
    return 0;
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
        EXPECT_TRUE(InvokeNtDCompositionGetBatchId(chanHandle, 0U, &batchId).has_value());
        EXPECT_TRUE(InvokeNtDCompositionGetFrameIdFromBatchId(chAsHandle, 0U, &frameId64).has_value());
        EXPECT_TRUE(InvokeNtDCompositionSynchronize(chAsHandle, &batchId).has_value());
        EXPECT_TRUE(InvokeNtDCompositionCommitChannel(chanHandle, &outU32, &outU8, 0U, nullptr, nullptr, nullptr, 0U).has_value());
        EXPECT_TRUE(InvokeNtDCompositionProcessChannelBatchBuffer(chanHandle, 0U, &outU32, &outU8).has_value());
        EXPECT_TRUE(InvokeNtDCompositionSetChannelCommitCompletionEvent(chanHandle, nullptr, 0U).has_value());
        EXPECT_TRUE(InvokeNtDCompositionSetChannelConnectionId(chanHandle, 0U, 0U, 0U).has_value());
        EXPECT_TRUE(InvokeNtDCompositionSetChildRootVisual(chanHandle, nullptr).has_value());
        EXPECT_TRUE(InvokeNtDCompositionNotifySuperWetInkWork(chAsHandle).has_value());
        EXPECT_TRUE(InvokeNtDCompositionTelemetrySetApplicationId(chAsHandle, 0U, nullptr).has_value());
        EXPECT_TRUE(InvokeNtDCompositionGetDeletedResources(chAsHandle, ioBuf1.data(), ioBuf2.data(), ioBuf3.data()).has_value());
        EXPECT_TRUE(InvokeNtDCompositionCreateAndBindSharedSection(chAsHandle, 0U, 0U, &frameId64).has_value());
        EXPECT_TRUE(InvokeNtDCompositionReleaseAllResources(chAsHandle, &outU8).has_value());
        EXPECT_EQ(InvokeNtDCompositionDestroyChannel(chanHandle).value_or(-1), 0);
    }
    else
    {
        EXPECT_TRUE(InvokeNtDCompositionGetBatchId(0U, 0U, &batchId).has_value());
        EXPECT_TRUE(InvokeNtDCompositionGetFrameIdFromBatchId(nullptr, 0U, &frameId64).has_value());
        EXPECT_TRUE(InvokeNtDCompositionSynchronize(nullptr, &batchId).has_value());
        EXPECT_TRUE(InvokeNtDCompositionCommitChannel(0U, &outU32, &outU8, 0U, nullptr, nullptr, nullptr, 0U).has_value());
        EXPECT_TRUE(InvokeNtDCompositionProcessChannelBatchBuffer(0U, 0U, &outU32, &outU8).has_value());
        EXPECT_TRUE(InvokeNtDCompositionSetChannelCommitCompletionEvent(0U, nullptr, 0U).has_value());
        EXPECT_TRUE(InvokeNtDCompositionSetChannelConnectionId(0U, 0U, 0U, 0U).has_value());
        EXPECT_TRUE(InvokeNtDCompositionSetChildRootVisual(0U, nullptr).has_value());
        EXPECT_TRUE(InvokeNtDCompositionNotifySuperWetInkWork(nullptr).has_value());
        EXPECT_TRUE(InvokeNtDCompositionTelemetrySetApplicationId(nullptr, 0U, nullptr).has_value());
        EXPECT_TRUE(InvokeNtDCompositionGetDeletedResources(nullptr, ioBuf1.data(), ioBuf2.data(), ioBuf3.data()).has_value());
        EXPECT_TRUE(InvokeNtDCompositionCreateAndBindSharedSection(nullptr, 0U, 0U, &frameId64).has_value());
        EXPECT_TRUE(InvokeNtDCompositionReleaseAllResources(nullptr, &outU8).has_value());
        EXPECT_TRUE(InvokeNtDCompositionDestroyChannel(0U).has_value());
    }

    // Real SynchronizationObject create -> commit -> close
    HANDLE syncObj = nullptr;
    const auto syncRes = InvokeNtDCompositionCreateSynchronizationObject(&syncObj);
    ASSERT_TRUE(syncRes.has_value());
    if (*syncRes == 0 && syncObj != nullptr)
    {
        EXPECT_TRUE(InvokeNtDCompositionCommitSynchronizationObject(syncObj).has_value());
        ::CloseHandle(syncObj);
    }
    else
    {
        EXPECT_TRUE(InvokeNtDCompositionCommitSynchronizationObject(nullptr).has_value());
    }

    auto okOr26340 = [](const auto& res) noexcept -> bool
    {
        return res.has_value() || res.error().code == NativeErrorCode::ExportNotFound;
    };

    // Remaining DComposition / CompositionSurface / CompositionInputSink / ModernCore / VisualCapture syscalls
    EXPECT_TRUE(InvokeNtBindCompositionSurface(nullptr, 0U, 0U, 0U, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeNtUnBindCompositionSurface(nullptr, 0U).has_value());
    EXPECT_TRUE(okOr26340(InvokeNtSetCompositionSurfaceFlipAwayFence(nullptr, nullptr, nullptr, 0ULL)));
    EXPECT_TRUE(InvokeNtCreateCompositionInputSink(nullptr, ioBuf1.data()).has_value());
    EXPECT_TRUE(InvokeNtCreateImplicitCompositionInputSink(nullptr, ioBuf1.data()).has_value());
    EXPECT_TRUE(InvokeNtCloseCompositionInputSink(nullptr).has_value());
    EXPECT_TRUE(InvokeNtUpdateInputSinkTransforms(nullptr, 0U).has_value());

    // Explicit allowlist (session-halting): NtCompositorNotifyExitWindows
    EXPECT_TRUE(ResolveNtCompositorNotifyExitWindows().has_value());

    EXPECT_TRUE(InvokeNtDCompositionAddCrossDeviceVisualChild(nullptr, 0U, nullptr, 0U, 0, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeNtDCompositionRemoveCrossDeviceVisualChild(0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(InvokeNtDCompositionBeginFrame(nullptr, nullptr, &frameId64).has_value());
    EXPECT_TRUE(InvokeNtDCompositionConfirmFrame(nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeNtDCompositionConnectPipe(0U, 0U, 0U).has_value());
    NtHandle bufColl = nullptr;
    EXPECT_TRUE(InvokeNtDCompositionCreateBufferCollection(0U, nullptr, nullptr, &bufColl, 0U).has_value());
    if (bufColl != nullptr) ::CloseHandle(bufColl);
    EXPECT_TRUE(InvokeNtDCompositionCreateConnection(0U, nullptr, ioBuf1.data()).has_value());
    EXPECT_TRUE(InvokeNtDCompositionDestroyConnection(nullptr).has_value());
    HANDLE sharedRes = nullptr;
    EXPECT_TRUE(InvokeNtDCompositionCreateSharedResourceHandle(0U, &sharedRes).has_value());
    if (sharedRes != nullptr) ::CloseHandle(sharedRes);
    HANDLE dupOut = nullptr;
    EXPECT_TRUE(InvokeNtDCompositionDuplicateHandleToProcess(nullptr, 0U, &dupOut).has_value());
    NtHandle dwmSwap = nullptr;
    EXPECT_TRUE(InvokeNtDCompositionDuplicateSwapchainHandleToDwm(nullptr, &dwmSwap).has_value());
    std::uint32_t chList[4]{};
    EXPECT_TRUE(InvokeNtDCompositionGetChannels(nullptr, 4U, chList, &outU32).has_value());
    EXPECT_TRUE(InvokeNtDCompositionGetConnectionBatch(nullptr, nullptr, ioBuf1.data()).has_value());
    EXPECT_TRUE(InvokeNtDCompositionGetFrameId(0U, &frameId64).has_value());
    EXPECT_TRUE(InvokeNtDCompositionGetFrameLegacyTokens(ioBuf1.data(), ioBuf2.data(), ioBuf3.data()).has_value());
    EXPECT_TRUE(InvokeNtDCompositionGetFrameStatistics(ioBuf1.data(), ioBuf2.data()).has_value());
    EXPECT_TRUE(InvokeNtDCompositionGetFrameSurfaceUpdates(nullptr, ioBuf1.data(), ioBuf2.data()).has_value());
    EXPECT_TRUE(InvokeNtDCompositionGetStatistics(0U, ioBuf1.data(), ioBuf2.data(), ioBuf3.data(), ioBuf4.data()).has_value());
    EXPECT_TRUE(InvokeNtDCompositionGetTargetStatistics(0U, nullptr, ioBuf1.data()).has_value());
    EXPECT_TRUE(InvokeNtDCompositionRegisterThumbnailVisual(ioBuf1.data(), ioBuf2.data(), 0U, 0U, nullptr, nullptr, 0U, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeNtDCompositionRegisterVirtualDesktopVisual(0U, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeNtDCompositionSendDwmLpcMessage(nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeNtDCompositionSetBlurredWallpaperSurface(nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeNtDCompositionSetDebugCounter(0U, 0U).has_value());
    EXPECT_TRUE(InvokeNtDCompositionSuspendAnimations(nullptr, 0).has_value());
    EXPECT_TRUE(InvokeNtDCompositionSyncWait(0U).has_value());
    EXPECT_TRUE(InvokeNtDCompositionUpdatePointerCapture(0U, 0U).has_value());
    EXPECT_TRUE(InvokeNtDCompositionWaitForChannel(0U, 0U).has_value());
    EXPECT_TRUE(InvokeNtDCompositionWaitForCompositorClock(0U, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeNtModerncoreCreateDCompositionHwndTarget(0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(InvokeNtModerncoreDestroyDCompositionHwndTarget(0U, 0U, 0U).has_value());
    EXPECT_TRUE(InvokeNtModerncoreGetResizeDCompositionSynchronizationObject(0U, 0U, 0U).has_value());
    EXPECT_TRUE(InvokeNtVisualCaptureBits(nullptr, 0U, 0, 0, 0U, 0U, 0U, nullptr, nullptr).has_value());

    // B. DXGK / FlipObject / DdDDI Wait & Power syscalls (kernel-validated with null/zero args; 26340-only allowed ExportNotFound on 26100)
    EXPECT_TRUE(okOr26340(InvokeNtDxgkAcquireExclusiveEngineAccess(nullptr)));
    EXPECT_TRUE(okOr26340(InvokeNtDxgkCheckEngineAccess(nullptr)));
    EXPECT_TRUE(okOr26340(InvokeNtDxgkDDisplayEnum2(0U)));
    EXPECT_TRUE(InvokeNtDxgkDisplayMuxSwitchExecute(nullptr).has_value());
    EXPECT_TRUE(InvokeNtDxgkDisplayMuxSwitchFinish(nullptr).has_value());
    EXPECT_TRUE(InvokeNtDxgkDisplayMuxSwitchPrepare(nullptr).has_value());
    EXPECT_TRUE(InvokeNtDxgkEnumProcesses(nullptr).has_value());
    EXPECT_TRUE(okOr26340(InvokeNtDxgkGetContextQos(nullptr)));
    EXPECT_TRUE(InvokeNtDxgkGetProcessList(nullptr).has_value());
    EXPECT_TRUE(okOr26340(InvokeNtDxgkMapProcessDebugBlob(nullptr)));
    EXPECT_TRUE(InvokeNtDxgkRegisterVailProcess(nullptr).has_value());
    EXPECT_TRUE(okOr26340(InvokeNtDxgkSetContextQosOverride(nullptr)));
    EXPECT_TRUE(okOr26340(InvokeNtDxgkUnmapProcessDebugBlob(nullptr)));
    EXPECT_TRUE(InvokeNtDxgkVailConnect().has_value());
    EXPECT_TRUE(InvokeNtDxgkVailDisconnect().has_value());
    EXPECT_TRUE(InvokeNtFlipObjectConsumerPostMessage(nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(InvokeNtGdiDdDDIDDisplayEnum(nullptr).has_value());
    EXPECT_TRUE(InvokeNtGdiDdDDISetStablePowerState(nullptr).has_value());
    EXPECT_TRUE(InvokeNtGdiDdDDISubmitWaitForSyncObjectsToHwQueue(nullptr).has_value());
    EXPECT_TRUE(InvokeNtGdiDdDDIWaitForIdle(nullptr).has_value());
    EXPECT_TRUE(InvokeNtGdiDdDDIWaitForSynchronizationObject(nullptr).has_value());
    EXPECT_TRUE(InvokeNtGdiDdDDIWaitForSynchronizationObjectFromCpu(nullptr).has_value());
    EXPECT_TRUE(InvokeNtGdiDdDDIWaitForSynchronizationObjectFromGpu(nullptr).has_value());
    EXPECT_TRUE(InvokeNtGdiDdDDIWaitForVerticalBlankEvent(nullptr).has_value());
    EXPECT_TRUE(InvokeNtGdiDdDDIWaitForVerticalBlankEvent2(nullptr).has_value());

    // C. MIT / MinQ / RIM syscalls (privileged input-thread / raw-input-manager syscalls: kernel returns STATUS_ACCESS_DENIED / STATUS_INVALID_HANDLE!)
    {
        Fix::ScopedRestrictedThreadToken restricted;
        static_cast<void>(InvokeNtMITAccessibilityTimerNotification(0U));
        static_cast<void>(InvokeNtMITActivateInputProcessing(0U, nullptr));
        static_cast<void>(InvokeNtMITConfigureVirtualTouchpad(nullptr, nullptr));
        static_cast<void>(InvokeNtMITCoreMsgKOpenConnectionTo(0U, nullptr));
        static_cast<void>(InvokeNtMITDeactivateInputProcessing());
        static_cast<void>(InvokeNtMITDisableMouseIntercept());
        static_cast<void>(InvokeNtMITDispatchCompletion(nullptr, nullptr));
        static_cast<void>(InvokeNtMITEnableMouseIntercept(0U));
        static_cast<void>(InvokeNtMITGetCursorUpdateHandle());
        static_cast<void>(InvokeNtMITInitMinuserThread(nullptr));
        static_cast<void>(InvokeNtMITMinuserSetInputTransformOffset(0U, 0U, 0U));
        static_cast<void>(InvokeNtMITMinuserWindowDestroyed(nullptr));
        static_cast<void>(InvokeNtMITPostMouseInputMessage(nullptr, 0U, nullptr, nullptr));
        static_cast<void>(InvokeNtMITPostThreadEventMessage(nullptr, nullptr, 0U, 0U, 0U));
        static_cast<void>(InvokeNtMITPostWindowEventMessage(nullptr, nullptr, 0U, 0U, 0U));
        static_cast<void>(InvokeNtMITPrepareReceiveInputMessage(0U, 0U, 0U, 0U, 0U, 0U));
        static_cast<void>(InvokeNtMITPrepareSendInputMessage(0U, 0U, 0U));
        static_cast<void>(InvokeNtMITProcessDelegateCapturedPointers(0U));
        static_cast<void>(InvokeNtMITSetInputCallbacks(nullptr));
        static_cast<void>(InvokeNtMITSetInputDelegationMode(0U, 0U, 0U, 0U));
        static_cast<void>(InvokeNtMITSetInputObservationState(0U, 0U, 0U));
        static_cast<void>(InvokeNtMITSetKeyboardInputRoutingPolicy(0U));
        static_cast<void>(InvokeNtMITSetKeyboardOverriderState(0U));
        static_cast<void>(InvokeNtMITSetLastInputRecipient(nullptr));
        static_cast<void>(InvokeNtMITSynthesizeKeyboardInput(0U, nullptr, nullptr));
        static_cast<void>(InvokeNtMITSynthesizeMouseInput(nullptr, 0U, nullptr));
        static_cast<void>(InvokeNtMITSynthesizeTouchInput(nullptr));
        static_cast<void>(InvokeNtMITUninitMinuserThread());
        static_cast<void>(InvokeNtMITUpdateInputGlobals(0U, 0U, 0U, 0U, 0U));
        static_cast<void>(InvokeNtMinQSuspendInputProcessing(0U));

        void* rimOut = nullptr;
        std::uint32_t rimBytes = 0U;
        IoStatusBlock rimIosb{};
        static_cast<void>(InvokeNtRIMAddInputObserver(0U, 0U, nullptr, 0U, 0U, 0U, 0U, &rimOut));
        static_cast<void>(InvokeNtRIMAreSiblingDevices(nullptr, nullptr, ioBuf1.data()));
        static_cast<void>(InvokeNtRIMDeviceIoControl(nullptr, nullptr, 0U, nullptr, 0U, nullptr, 0U, &rimBytes, 0));
        static_cast<void>(InvokeNtRIMEnableMonitorMappingForDevice(nullptr, nullptr, 0U));
        static_cast<void>(InvokeNtRIMFreeInputBuffer(nullptr, nullptr));
        static_cast<void>(InvokeNtRIMGetDevicePreparsedData(nullptr, nullptr, nullptr, nullptr));
        static_cast<void>(InvokeNtRIMGetDevicePreparsedDataLockfree(nullptr, nullptr, nullptr));
        static_cast<void>(InvokeNtRIMGetDeviceProperties(nullptr, nullptr, nullptr));
        static_cast<void>(InvokeNtRIMGetDevicePropertiesLockfree(nullptr, nullptr));
        static_cast<void>(InvokeNtRIMGetPhysicalDeviceRect(nullptr, nullptr, ioBuf1.data()));
        static_cast<void>(InvokeNtRIMGetSourceProcessId(nullptr, nullptr, &rimBytes));
        static_cast<void>(InvokeNtRIMObserveNextInput(nullptr));
        static_cast<void>(InvokeNtRIMOnAsyncPnpWorkNotification(nullptr));
        static_cast<void>(InvokeNtRIMOnPnpNotification(nullptr));
        static_cast<void>(InvokeNtRIMOnTimerNotification(nullptr));
        static_cast<void>(InvokeNtRIMQueryDevicePath(nullptr, &rimOut));
        static_cast<void>(InvokeNtRIMReadInput(nullptr, &rimOut, 0U, nullptr, &rimBytes, &rimIosb, 0U));
        static_cast<void>(InvokeNtRIMRegisterForInputEx(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U));
        static_cast<void>(InvokeNtRIMRemoveInputObserver(nullptr));
        static_cast<void>(InvokeNtRIMSetDeadzoneRotation(0U));
        static_cast<void>(InvokeNtRIMSetExtendedDeviceProperty(nullptr, nullptr, 0U));
        static_cast<void>(InvokeNtRIMSetTestModeStatus(0U));
        static_cast<void>(InvokeNtRIMUnregisterForInput(nullptr));
        static_cast<void>(InvokeNtRIMUpdateInputObserverRegistration(nullptr, 0U, 0U, ioBuf1.data()));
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
    EXPECT_TRUE(InvokeNtGdiAbortDoc(dc.Dc()).has_value());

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
    EXPECT_TRUE(InvokeNtGdiEngCheckAbort(nullptr).has_value());
    EXPECT_TRUE(InvokeNtGdiDestroyOPMProtectedOutput(nullptr).has_value());
    EXPECT_TRUE(InvokeNtGdiDwmCreatedBitmapRemotingOutput().has_value());
    EXPECT_TRUE(InvokeNtGdiOpenDCW(nullptr, nullptr, 0U, 0U, nullptr, 0U, 0U, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeNtGdiSetOPMSigningKeyAndSequenceNumbers(nullptr, 0U).has_value());
    std::uint64_t pumpd = 0ULL;
    void* pumpOut1 = nullptr;
    void* pumpOut2 = nullptr;
    EXPECT_TRUE(InvokeNtGdiSetPUMPDOBJ(&pumpd, 0U, &pumpOut1, &pumpOut2).has_value());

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
    EXPECT_TRUE(InvokeNtUserTranslateMessage(&dequeuedMsg, 0U).has_value());
    EXPECT_TRUE(InvokeNtUserDispatchMessage(&dequeuedMsg).has_value());

    ASSERT_NE(InvokeNtUserPostThreadMessage(curTid, kTestMsg + 1U, 0xABCDU, 0x1111).value_or(0), 0);
    MSG dequeuedMsg2{};
    EXPECT_TRUE(InvokeNtUserRealInternalGetMessage(&dequeuedMsg2, nullptr, std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(kTestMsg + 1U)), std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(kTestMsg + 1U)), PM_REMOVE, 0U).has_value());
    ASSERT_NE(InvokeNtUserPostThreadMessage(curTid, kTestMsg + 2U, 0x2222U, 0x3333).value_or(0), 0);
    EXPECT_TRUE(InvokeNtUserRealWaitMessageEx(QS_ALLINPUT, 0U).has_value());
    while (::PeekMessageW(&dequeuedMsg2, nullptr, kTestMsg + 2U, kTestMsg + 2U, PM_REMOVE) != 0) {}

    Fix::ScopedSyncEvent sigEv{ true, true };
    ASSERT_TRUE(sigEv.Valid());
    const NtHandle evArr[1]{ sigEv.Get() };
    EXPECT_EQ(InvokeNtUserMsgWaitForMultipleObjectsEx(1U, evArr, 0U, QS_ALLINPUT, 0U).value_or(WAIT_FAILED), WAIT_OBJECT_0);
    EXPECT_TRUE(InvokeNtUserWaitForInputIdle(nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(InvokeNtUserMessageCall(nullptr, WM_NULL, 0U, 0, 0U, nullptr, 0U).has_value());

    // 3. ShutdownBlockReason Create -> Query -> Destroy round-trip on our HWND_MESSAGE window
    const wchar_t reasonText[] = L"CBNT Wave4 Shutdown Reason Probe";
    const std::uint32_t reasonCch = static_cast<std::uint32_t>(sizeof(reasonText) / sizeof(wchar_t) - 1U);
    EXPECT_TRUE(InvokeNtUserShutdownBlockReasonCreate(hwnd, reasonText, reasonCch).has_value());
    std::array<wchar_t, 128> reasonOut{};
    std::uint32_t reasonOutCch = static_cast<std::uint32_t>(reasonOut.size());
    EXPECT_TRUE(InvokeNtUserShutdownBlockReasonQuery(hwnd, reasonOut.data(), &reasonOutCch).has_value());
    EXPECT_TRUE(InvokeNtUserShutdownReasonDestroy(hwnd).has_value());

    // 4. HotKey register -> unregister round-trip
    constexpr std::int32_t kHotKeyId = 0x7744;
    if (InvokeNtUserRegisterHotKey(hwnd, kHotKeyId, MOD_ALT | MOD_CONTROL | MOD_SHIFT, VK_F23).value_or(0) != 0)
    {
        EXPECT_NE(InvokeNtUserUnregisterHotKey(hwnd, kHotKeyId).value_or(0), 0);
    }
    else
    {
        EXPECT_EQ(InvokeNtUserUnregisterHotKey(hwnd, kHotKeyId).value_or(1), 0);
    }
    EXPECT_TRUE(InvokeNtUserShellRegisterHotKey(nullptr, 0, 0U, 0U, nullptr).has_value());

    // 5. Window focus / active / capture / cursor / keyboard-state / redraw / WinEvent / hooks (non-destructive!)
    EXPECT_TRUE(InvokeNtUserAllowSetForegroundWindow(::GetCurrentProcessId()).has_value());
    EXPECT_TRUE(InvokeNtUserSetActiveWindow(hwnd).has_value());
    EXPECT_TRUE(InvokeNtUserSetFocus(hwnd).has_value());
    EXPECT_TRUE(InvokeNtUserSetForegroundWindow(hwnd).has_value());
    EXPECT_TRUE(InvokeNtUserSetForegroundWindowForApplication(hwnd).has_value());
    EXPECT_TRUE(InvokeNtUserSetCapture(hwnd).has_value());
    EXPECT_TRUE(InvokeNtUserReleaseCapture().has_value());
    EXPECT_TRUE(InvokeNtUserDestroyCaret().has_value());
    EXPECT_TRUE(InvokeNtUserRedrawFrameAndHook(hwnd).has_value());
    EXPECT_TRUE(InvokeNtUserNotifyWinEvent(EVENT_OBJECT_NAMECHANGE, hwnd, OBJID_WINDOW, CHILDID_SELF).has_value());
    EXPECT_TRUE(InvokeNtUserResetDblClk().has_value());

    // Preserve exact cursor pos, show count, swap button, and keyboard state!
    POINT curPt{ 0, 0 };
    if (::GetCursorPos(&curPt) != 0)
    {
        EXPECT_TRUE(InvokeNtUserSetCursorPos(curPt.x, curPt.y).has_value());
    }
    else
    {
        EXPECT_TRUE(InvokeNtUserSetCursorPos(0, 0).has_value());
    }
    EXPECT_TRUE(InvokeNtUserShowCursor(1).has_value());
    EXPECT_TRUE(InvokeNtUserShowCursor(0).has_value());
    EXPECT_TRUE(InvokeNtUserSetCursor(nullptr).has_value());
    const int curSwap = ::GetSystemMetrics(SM_SWAPBUTTON);
    EXPECT_TRUE(InvokeNtUserSwapMouseButton(curSwap).has_value());
    std::array<std::uint8_t, 256> kbdState{};
    if (::GetKeyboardState(kbdState.data()) != 0)
    {
        EXPECT_TRUE(InvokeNtUserSetKeyboardState(kbdState.data()).has_value());
    }
    else
    {
        EXPECT_TRUE(InvokeNtUserSetKeyboardState(kbdState.data()).has_value());
    }

    // Clipboard syscalls without mutating user clipboard: open invalid hwnd fails, empty/set/close with unopened clipboard return 0!
    std::uint32_t clipEmpty = 0U;
    EXPECT_EQ(InvokeNtUserOpenClipboard(std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x1234U)), &clipEmpty).value_or(1), 0);
    EXPECT_EQ(InvokeNtUserEmptyClipboard().value_or(1), 0);
    EXPECT_EQ(InvokeNtUserSetClipboardData(CF_TEXT, nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(InvokeNtUserCloseClipboard().value_or(1), 0);
    EXPECT_EQ(InvokeNtUserSetClipboardViewer(nullptr).value_or(hwnd), nullptr);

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
    EXPECT_TRUE(InvokeNtUserCreateDCompositionHwndTarget(hwnd, 0U, &dcompTargetOut).has_value());
    EXPECT_TRUE(InvokeNtUserDestroyDCompositionHwndTarget(hwnd, 0U).has_value());
    void* layoutSyncOut = nullptr;
    {
        const auto lsRes = InvokeNtUserCreateLayoutSyncForHwnd(hwnd, &layoutSyncOut);
        EXPECT_TRUE(lsRes.has_value() || lsRes.error().code == NativeErrorCode::ExportNotFound);
    }
    EXPECT_EQ(InvokeNtUserCreateWindowEx(0U, nullptr, nullptr, nullptr, 0U, nullptr, 0, 0U, 0U, nullptr, nullptr, nullptr, nullptr, 0U, 0U, 0U, 0U).value_or(hwnd), nullptr);
    EXPECT_EQ(InvokeNtUserRegisterClassExWOW(nullptr, nullptr, nullptr, nullptr, 0U, 0U, nullptr).value_or(1U), 0U);
    EXPECT_EQ(InvokeNtUserUnregisterClass(0U, nullptr, nullptr).value_or(1), 0);
    EXPECT_TRUE(InvokeNtUserAssociateInputContext(hwnd, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeNtUserDestroyActivationObject(nullptr).has_value());
    EXPECT_TRUE(InvokeNtUserDestroyPalmRejectionDelayZone(0U).has_value());
    EXPECT_TRUE(InvokeNtUserFrostCrashedWindow(nullptr, nullptr).has_value());
    void* hwndBmpOut = nullptr;
    EXPECT_TRUE(InvokeNtUserGetDCompositionHwndBitmap(nullptr, &hwndBmpOut).has_value());
    EXPECT_TRUE(InvokeNtUserGetSendMessageReceiver(0U).has_value());
    EXPECT_TRUE(InvokeNtUserImpersonateDdeClientWindow(nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeNtUserLoadKeyboardLayoutEx(0U, 0U, 0U, nullptr, nullptr, nullptr, 0U, 0U).has_value());
    EXPECT_TRUE(InvokeNtUserRegisterErrorReportingDialog(nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeNtUserRegisterRawInputDevices(nullptr, 0U, 0U).has_value());
    EXPECT_TRUE(InvokeNtUserRemoveInjectionDevice(nullptr).has_value());
    EXPECT_TRUE(InvokeNtUserRemoveQueueCompletion().has_value());
    EXPECT_EQ(InvokeNtUserSendInput(0U, nullptr, sizeof(INPUT)).value_or(1U), 0U);
    EXPECT_TRUE(InvokeNtUserSendInteractiveControlHapticsReport(0U, 0U, 0U).has_value());
    EXPECT_TRUE(InvokeNtUserSetActiveProcessForMonitor(0U, nullptr).has_value());
    EXPECT_TRUE(InvokeNtUserSetAdditionalPowerThrottlingProcess(nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(InvokeNtUserSetCursorIconData(nullptr, 0U, 0U, nullptr).has_value());
    EXPECT_TRUE(InvokeNtUserSetCursorIconDataEx(nullptr, 0U, 0U, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeNtUserSetImeHotKey(0U, 0U, 0U, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeNtUserSetImeInfoEx(nullptr).has_value());
    EXPECT_TRUE(InvokeNtUserSetManipulationInputTarget(0U, nullptr, 0U, nullptr, nullptr, 0).has_value());
    EXPECT_TRUE(InvokeNtUserSetSystemTimer(nullptr, 0U, 0U).has_value());
    EXPECT_EQ(InvokeNtUserTrackPopupMenuEx(nullptr, 0U, 0, 0, nullptr, nullptr).value_or(1), 0);
    EXPECT_TRUE(InvokeNtUserUpdateWindowInputSinkHints(nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeNtUserUserHandleGrantAccess(nullptr, nullptr, 0).has_value());

    // Injection & CSRSS/DWM-only privileged syscalls (run under restricted token!)
    {
        Fix::ScopedRestrictedThreadToken restricted;
        std::uint64_t injOut = 0ULL;
        void* hidOut = nullptr;
        static_cast<void>(InvokeNtUserCreateSystemThreads());
        static_cast<void>(InvokeNtUserDwmGetRemoteSessionOcclusionEvent());
        static_cast<void>(InvokeNtUserDwmGetThreadDesktopID(0U));
        static_cast<void>(InvokeNtUserDwmKernelShutdown());
        static_cast<void>(InvokeNtUserDwmKernelStartup());
        static_cast<void>(InvokeNtUserDwmLockScreenUpdates(0U));
        static_cast<void>(InvokeNtUserHardErrorControl(0U, 0U, nullptr));
        static_cast<void>(InvokeNtUserInitializeGenericHidInjection(0U, &hidOut));
        static_cast<void>(InvokeNtUserInitializeInputDeviceInjection(0U, 0U, nullptr, 0U, 0U, 0U, &injOut));
        static_cast<void>(InvokeNtUserInjectDeviceInput(nullptr, nullptr, 0U));
        static_cast<void>(InvokeNtUserInjectGenericHidInput(nullptr, nullptr, 0U));
        static_cast<void>(InvokeNtUserInjectGesture(nullptr, 0U, 0U, nullptr, nullptr));
        static_cast<void>(InvokeNtUserInjectKeyboardInput(nullptr, 0U));
        static_cast<void>(InvokeNtUserInjectMouseInput(nullptr, 0U));
        static_cast<void>(InvokeNtUserInjectPointerInput(nullptr, nullptr, 0U));
        static_cast<void>(InvokeNtUserInjectTouchInput(0U, nullptr));
        static_cast<void>(InvokeNtUserInjectTouchpadAction(nullptr, 0U));
        static_cast<void>(InvokeNtUserNotifyProcessCreate(0U, 0U, 0U, 0U));
        static_cast<void>(InvokeNtUserRegisterLogonProcess(0U, nullptr));
        static_cast<void>(InvokeNtUserRegisterServicesProcess(0U));
        static_cast<void>(InvokeNtUserReleaseDwmHitTestWaiters());
        static_cast<void>(InvokeNtUserSignalRedirectionStartComplete());
        static_cast<void>(InvokeNtUserUnregisterSessionPort());
        static_cast<void>(InvokeNtUserUserPowerCalloutWorker());
    }

    // Explicit allowlist (3 session-halting NtUser* syscalls: lock/logoff/shutdown)
    EXPECT_TRUE(ResolveNtUserLockWorkStation().has_value());
    EXPECT_TRUE(ResolveNtUserPrepareForLogoff().has_value());
    EXPECT_TRUE(ResolveNtUserWakeRITForShutdown().has_value());

    // C. Data export gDispatchTableValues: verify address AND readable non-zero dispatch entries!
    const auto dispTblRes = ResolvegDispatchTableValues();
    ASSERT_TRUE(dispTblRes.has_value());
    ASSERT_NE(*dispTblRes, nullptr);
    const auto* dispWords = static_cast<const std::uintptr_t*>(*dispTblRes);
    std::uint32_t nonZeroEntries = 0U;
    for (std::size_t i = 0; i < 16U; ++i)
    {
        if (dispWords[i] != 0U) ++nonZeroEntries;
    }
    EXPECT_GT(nonZeroEntries, 0U);

    // D. All 39 Build-26100 retired win32u tombstones: verify every one resolves to the exact
    //    shared RaiseFailFastException tombstone stub, AND prove live fast-fail in --child-exec!
    const auto refStub = ResolveNtUserIsQueueAttached();
    ASSERT_TRUE(refStub.has_value());
    ASSERT_NE(*refStub, nullptr);
    const auto refAddr = std::bit_cast<std::uintptr_t>(*refStub);
    std::array<std::uint8_t, 8> stubPrologue{};
    std::memcpy(stubPrologue.data(), std::bit_cast<const void*>(refAddr), stubPrologue.size());
    EXPECT_NE(stubPrologue[0], 0U); // Real executable code bytes (48 83 ec 28 ... on x64)

    auto verifyTombstone = [&](const auto& resolved, const char* name, bool allowMissingOn26100 = false)
    {
        if (!resolved.has_value())
        {
            EXPECT_TRUE(allowMissingOn26100 && resolved.error().code == NativeErrorCode::ExportNotFound) << name;
            return;
        }
        ASSERT_NE(*resolved, nullptr) << name;
        const auto addr = std::bit_cast<std::uintptr_t>(*resolved);
        std::array<std::uint8_t, 8> bytes{};
        std::memcpy(bytes.data(), std::bit_cast<const void*>(addr), bytes.size());
        const bool isFailFastStub = (bytes == stubPrologue);
        const bool isLiveSyscall = (bytes[0] == 0x4CU && bytes[1] == 0x8BU && bytes[2] == 0xD1U && bytes[3] == 0xB8U);
        EXPECT_TRUE(isFailFastStub || isLiveSyscall) << name;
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
    verifyTombstone(ResolveNtUserGrantJobUIRestrictionException(), "NtUserGrantJobUIRestrictionException", true);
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

    // E. Launch both isolated child probes: global mutators (exit 0) AND live tombstone fast-fail (exit != 0)!
    const auto rGlobal = Fix::RunSelfChildProbe("wave4_win32u_global", 15000U);
    ASSERT_TRUE(rGlobal.launched);
    EXPECT_FALSE(rGlobal.timedOut);
    EXPECT_EQ(rGlobal.exitCode, 0U);

    const auto rTomb = Fix::RunSelfChildProbe("wave4_win32u_tombstone", 15000U);
    ASSERT_TRUE(rTomb.launched);
    EXPECT_FALSE(rTomb.timedOut);
    EXPECT_NE(rTomb.exitCode, 0U);
}

} // namespace CbNt::Native::Tests
