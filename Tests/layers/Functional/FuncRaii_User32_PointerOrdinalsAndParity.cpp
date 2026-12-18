/// @file FuncRaii_User32_PointerOrdinalsAndParity.cpp
/// @brief Clean C++23 RAII boundary and secondary-flow verification for `user32.dll` pointer, touch, gesture, RIM, DComp, magnification, shell, IME, internal ordinal, and `drop_to_1` parity exports.
///        Zero `legacy slot-arena`, zero `legacy calibrated macros`, zero `Cap3Fixtures.h`,
///        zero `reinterpret_cast`/`const_cast`, zero handle leaks, dual-arch x64 + Win32 safe.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/User32Exports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <type_traits>
#include <vector>

namespace
{
namespace U32 = CbNt::Layers::User32;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectNtIn;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectVoidOk;

constexpr std::uint64_t kInvalidHwndBits = 0x00000000CAFEBABEULL;
constexpr std::uint64_t kInvalidHandleBits = 0x0000000012345678ULL;
constexpr std::uint32_t kInvalidFlags = 0xFFFFFFFFU;
constexpr char kEmptyAnsi[] = "";
constexpr char kSampleAnsi[] = "123";
constexpr char kAlphaAnsi[] = "CBNT_Test_Alpha_123";
constexpr char kNonexistentAnsi[] = "Z:\\__winapi_probe_nonexistent__\\x";
constexpr wchar_t kEmptyWide[] = L"";
constexpr wchar_t kSampleWide[] = L"123";
constexpr wchar_t kAlphaWide[] = L"CBNT_Test_Alpha_123";
constexpr wchar_t kNonexistentWide[] = L"Z:\\__winapi_probe_nonexistent__\\x";

template <typename T>
[[nodiscard]] T BitsAs(const std::uint64_t raw) noexcept
{
    if constexpr (std::is_pointer_v<T>)
    {
        return std::bit_cast<T>(static_cast<std::uintptr_t>(raw));
    }
    else if constexpr (std::is_enum_v<T>)
    {
        return static_cast<T>(static_cast<std::underlying_type_t<T>>(raw));
    }
    else if constexpr (std::is_same_v<T, bool>)
    {
        return raw != 0ULL;
    }
    else
    {
        return static_cast<T>(raw);
    }
}

template <typename T>
[[nodiscard]] T MakeInvalid(const std::uint64_t invalidBits) noexcept
{
    return BitsAs<T>(invalidBits);
}

template <typename T>
[[nodiscard]] T PtrAs(const void* const ptr) noexcept
{
    return BitsAs<T>(static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(ptr)));
}

struct alignas(16) AlignedSlot
{
    std::array<std::uint8_t, 4096U> data{};
};

class ScopedIoBuffers final
{
public:
    ScopedIoBuffers() : m_bufs(16U) {}
    ScopedIoBuffers(const ScopedIoBuffers&) = delete;
    ScopedIoBuffers& operator=(const ScopedIoBuffers&) = delete;

    template <typename T>
    [[nodiscard]] T ZeroBuf(const std::size_t slot) noexcept
    {
        auto& b = m_bufs[slot % m_bufs.size()].data;
        b.fill(0U);
        return PtrAs<T>(b.data());
    }

    template <typename T>
    [[nodiscard]] T SizedBuf(const std::size_t slot, const std::uint32_t cbSize) noexcept
    {
        auto& b = m_bufs[slot % m_bufs.size()].data;
        b.fill(0U);
        std::memcpy(b.data(), &cbSize, sizeof(cbSize));
        return PtrAs<T>(b.data());
    }

    template <typename T>
    [[nodiscard]] T OutSlot(const std::size_t slot, const std::uint64_t initial) noexcept
    {
        auto& v = m_counts[slot % m_counts.size()];
        v = initial;
        return PtrAs<T>(&v);
    }

private:
    std::vector<AlignedSlot> m_bufs;
    std::array<std::uint64_t, 16U> m_counts{};
};
} // namespace

// Group 1: AddVisualIdentifier .. GetTouchInputInfo
TEST(Func_Raii_User32_PointerOrdinalsAndParity, Group01_AddVisualIdentifier)
{
    ScopedIoBuffers io;
    const HWND kInvalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(kInvalidHwndBits));
    const HANDLE kInvalidHandle = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMessageWindow msgWin(L"CbntU32G01");
    ASSERT_TRUE(msgWin.Valid());
    ExpectValEq(U32::InvokeAddVisualIdentifier(nullptr, nullptr), 0ULL, "AddVisualIdentifier[null_zero]");
    ExpectValEq(U32::InvokeAddVisualIdentifier(kInvalidHandle, io.ZeroBuf<const void*>(1U)), 0ULL, "AddVisualIdentifier[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeApplyWindowAction(nullptr, nullptr), 0ULL, "ApplyWindowAction[null_zero]");
    ExpectValEq(U32::InvokeApplyWindowAction(kInvalidHwnd, io.ZeroBuf<void*>(1U)), 0ULL, "ApplyWindowAction[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeControlMagnification(0U, kInvalidHwnd), 0ULL, "ControlMagnification[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeControlMagnification(0U, nullptr), 1ULL, "ControlMagnification[null_zero]");
    ExpectValEq(U32::InvokeConvertToInterceptWindow(msgWin.Get()), 0ULL, "ConvertToInterceptWindow[size_query_zero_buf]");
    ExpectValEq(U32::InvokeConvertToInterceptWindow(nullptr), 0ULL, "ConvertToInterceptWindow[null_zero]");
    ExpectValEq(U32::InvokeDestroyDCompositionHwndTarget(nullptr, 0U), 0ULL, "DestroyDCompositionHwndTarget[null_zero]");
    ExpectValEq(U32::InvokeDestroyDCompositionHwndTarget(kInvalidHwnd, 0U), 0ULL, "DestroyDCompositionHwndTarget[calib_inv_h_zero]");
    ExpectValEq(U32::InvokeEnableWindowShellWindowManagementBehavior(nullptr, 0U, 0U), 0ULL, "EnableWindowShellWindowManagementBehavior[null_zero]");
    ExpectValEq(U32::InvokeEnableWindowShellWindowManagementBehavior(kInvalidHwnd, 0U, 0U), 0ULL, "EnableWindowShellWindowManagementBehavior[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeEnterReaderModeHelper(nullptr), 0ULL, "EnterReaderModeHelper[null_zero]");
    ExpectValEq(U32::InvokeEnterReaderModeHelper(BitsAs<HANDLE>(1ULL)), 0ULL, "EnterReaderModeHelper[arg0_one]");
    ExpectValEq(U32::InvokeFrostCrashedWindow(nullptr, nullptr), 0ULL, "FrostCrashedWindow[null_zero]");
    ExpectValEq(U32::InvokeFrostCrashedWindow(kInvalidHwnd, kInvalidHwnd), 0ULL, "FrostCrashedWindow[calib_invalid_handle_scratch]");
    ExpectPtrNull(U32::InvokeGetDCompositionHwndBitmap(kInvalidHwnd, io.ZeroBuf<void*>(1U)), "GetDCompositionHwndBitmap[calib_invalid_handle_scratch]");
    ExpectPtrNull(U32::InvokeGetDCompositionHwndBitmap(kInvalidHwnd, nullptr), "GetDCompositionHwndBitmap[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeGetExtendedPointerDeviceProperty(kInvalidHandle, io.ZeroBuf<const void*>(1U)), 0ULL, "GetExtendedPointerDeviceProperty[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeGetExtendedPointerDeviceProperty(kInvalidHandle, nullptr), 0ULL, "GetExtendedPointerDeviceProperty[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeGetGestureConfig(MakeInvalid<HWND>(kInvalidHandleBits), 0U, 0U, io.OutSlot<std::uint32_t*>(3U, 0ULL), nullptr, 0U), 0ULL, "GetGestureConfig[calib_InvalidHandle]");
    ExpectValEq(U32::InvokeGetGestureConfig(kInvalidHwnd, 0U, 0U, io.ZeroBuf<std::uint32_t*>(3U), io.ZeroBuf<GESTURECONFIG*>(4U), 0U), 0ULL, "GetGestureConfig[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeGetGestureExtraArgs(io.ZeroBuf<void*>(0U), 0U, io.ZeroBuf<std::uint8_t*>(2U)), 0ULL, "GetGestureExtraArgs[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetGestureExtraArgs(nullptr, 0U, nullptr), 0ULL, "GetGestureExtraArgs[calib_null_zero]");
    ExpectValEq(U32::InvokeGetGestureInfo(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U)), 0ULL, "GetGestureInfo[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetGestureInfo(nullptr, nullptr), 0ULL, "GetGestureInfo[calib_null_zero]");
    ExpectValEq(U32::InvokeGetMagnificationDesktopColorEffect(0U), 0ULL, "GetMagnificationDesktopColorEffect[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetMagnificationDesktopColorEffect(static_cast<std::uintptr_t>(-42)), 0ULL, "GetMagnificationDesktopColorEffect[calib_scalar_neg42]");
    ExpectValEq(U32::InvokeGetMagnificationDesktopMagnification(nullptr, io.OutSlot<std::int32_t*>(1U, 0ULL), io.OutSlot<std::uint32_t*>(2U, 0ULL)), 0ULL, "GetMagnificationDesktopMagnification[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetMagnificationDesktopMagnification(nullptr, nullptr, nullptr), 0ULL, "GetMagnificationDesktopMagnification[calib_null_zero]");
    ExpectValEq(U32::InvokeGetMagnificationDesktopSamplingMode(io.OutSlot<std::uint32_t*>(0U, 0ULL)), 0ULL, "GetMagnificationDesktopSamplingMode[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetMagnificationDesktopSamplingMode(nullptr), 0ULL, "GetMagnificationDesktopSamplingMode[calib_null_zero]");
    ExpectValEq(U32::InvokeGetMagnificationLensCtxInformation(kInvalidHwnd, 0U, io.ZeroBuf<const void*>(2U), io.ZeroBuf<void*>(3U)), 0ULL, "GetMagnificationLensCtxInformation[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeGetMagnificationLensCtxInformation(kInvalidHwnd, 0U, nullptr, nullptr), 0ULL, "GetMagnificationLensCtxInformation[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeGetPointerCursorId(0U, io.OutSlot<std::uint32_t*>(1U, 0ULL)), 0ULL, "GetPointerCursorId[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerCursorId(0U, nullptr), 0ULL, "GetPointerCursorId[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerDevice(kInvalidHandle, io.ZeroBuf<void*>(1U)), 0ULL, "GetPointerDevice[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeGetPointerDevice(kInvalidHandle, nullptr), 0ULL, "GetPointerDevice[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeGetPointerDeviceCursors(kInvalidHandle, io.OutSlot<std::uint32_t*>(1U, 0ULL), io.ZeroBuf<void*>(2U)), 0ULL, "GetPointerDeviceCursors[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeGetPointerDeviceCursors(kInvalidHandle, nullptr, nullptr), 0ULL, "GetPointerDeviceCursors[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeGetPointerDeviceInputSpace(kInvalidHandle, io.ZeroBuf<void*>(1U)), 0ULL, "GetPointerDeviceInputSpace[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeGetPointerDeviceInputSpace(kInvalidHandle, nullptr), 0ULL, "GetPointerDeviceInputSpace[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeGetPointerDeviceOrientation(kInvalidHandle, io.ZeroBuf<void*>(1U)), 0ULL, "GetPointerDeviceOrientation[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeGetPointerDeviceOrientation(kInvalidHandle, nullptr), 0ULL, "GetPointerDeviceOrientation[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeGetPointerDeviceProperties(kInvalidHandle, io.OutSlot<std::uint32_t*>(1U, 0ULL), io.ZeroBuf<void*>(2U)), 0ULL, "GetPointerDeviceProperties[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeGetPointerDeviceProperties(kInvalidHandle, nullptr, nullptr), 0ULL, "GetPointerDeviceProperties[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeGetPointerDeviceRects(kInvalidHandle, io.ZeroBuf<RECT*>(1U), io.ZeroBuf<RECT*>(2U)), 0ULL, "GetPointerDeviceRects[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeGetPointerDeviceRects(kInvalidHandle, nullptr, nullptr), 0ULL, "GetPointerDeviceRects[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeGetPointerFrameArrivalTimes(1U, 1U, io.ZeroBuf<std::uint64_t*>(2U)), 0ULL, "GetPointerFrameArrivalTimes[alt_flags_1]");
    ExpectValEq(U32::InvokeGetPointerFrameArrivalTimes(0U, 0U, nullptr), 0ULL, "GetPointerFrameArrivalTimes[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerFrameInfo(0U, io.OutSlot<std::uint32_t*>(1U, 0ULL), io.ZeroBuf<POINTER_INFO*>(2U)), 0ULL, "GetPointerFrameInfo[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerFrameInfo(0U, nullptr, nullptr), 0ULL, "GetPointerFrameInfo[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerFrameInfoHistory(0U, io.OutSlot<std::uint32_t*>(1U, 0ULL), io.OutSlot<std::uint32_t*>(2U, 0ULL), io.ZeroBuf<POINTER_INFO*>(3U)), 0ULL, "GetPointerFrameInfoHistory[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerFrameInfoHistory(0U, nullptr, nullptr, nullptr), 0ULL, "GetPointerFrameInfoHistory[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerFramePenInfo(0U, io.OutSlot<std::uint32_t*>(1U, 0ULL), io.ZeroBuf<POINTER_PEN_INFO*>(2U)), 0ULL, "GetPointerFramePenInfo[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerFramePenInfo(0U, nullptr, nullptr), 0ULL, "GetPointerFramePenInfo[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerFramePenInfoHistory(0U, io.OutSlot<std::uint32_t*>(1U, 0ULL), io.OutSlot<std::uint32_t*>(2U, 0ULL), io.ZeroBuf<POINTER_PEN_INFO*>(3U)), 0ULL, "GetPointerFramePenInfoHistory[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerFramePenInfoHistory(0U, nullptr, nullptr, nullptr), 0ULL, "GetPointerFramePenInfoHistory[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerFrameTimes(static_cast<std::uint16_t>(0), 0U, nullptr), 0ULL, "GetPointerFrameTimes[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerFrameTimes(static_cast<std::uint16_t>(0), 256U, io.ZeroBuf<void*>(2U)), 0ULL, "GetPointerFrameTimes[calib_scratch_cap_256]");
    ExpectValEq(U32::InvokeGetPointerFrameTouchInfo(0U, io.OutSlot<std::uint32_t*>(1U, 0ULL), io.ZeroBuf<POINTER_TOUCH_INFO*>(2U)), 0ULL, "GetPointerFrameTouchInfo[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerFrameTouchInfo(0U, nullptr, nullptr), 0ULL, "GetPointerFrameTouchInfo[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerFrameTouchInfoHistory(0U, io.OutSlot<std::uint32_t*>(1U, 0ULL), io.OutSlot<std::uint32_t*>(2U, 0ULL), io.ZeroBuf<POINTER_TOUCH_INFO*>(3U)), 0ULL, "GetPointerFrameTouchInfoHistory[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerFrameTouchInfoHistory(0U, nullptr, nullptr, nullptr), 0ULL, "GetPointerFrameTouchInfoHistory[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerFrameTouchpadInfo(0U, nullptr, nullptr), 0ULL, "GetPointerFrameTouchpadInfo[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerFrameTouchpadInfo(0U, io.OutSlot<std::uint32_t*>(1U, 256ULL), io.ZeroBuf<POINTER_TOUCH_INFO*>(2U)), 0ULL, "GetPointerFrameTouchpadInfo[calib_scratch_cap_256]");
    ExpectValEq(U32::InvokeGetPointerFrameTouchpadInfoHistory(0U, nullptr, nullptr, nullptr), 0ULL, "GetPointerFrameTouchpadInfoHistory[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerFrameTouchpadInfoHistory(static_cast<std::uint32_t>(-42), nullptr, nullptr, nullptr), 0ULL, "GetPointerFrameTouchpadInfoHistory[calib_scalar_neg42]");
    ExpectValEq(U32::InvokeGetPointerInfo(0U, io.ZeroBuf<POINTER_INFO*>(1U)), 0ULL, "GetPointerInfo[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerInfo(0U, nullptr), 0ULL, "GetPointerInfo[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerInfoHistory(0U, io.OutSlot<std::uint32_t*>(1U, 0ULL), io.ZeroBuf<POINTER_INFO*>(2U)), 0ULL, "GetPointerInfoHistory[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerInfoHistory(0U, nullptr, nullptr), 0ULL, "GetPointerInfoHistory[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerInputTransform(0U, 0U, nullptr), 0ULL, "GetPointerInputTransform[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerInputTransform(0U, 256U, io.ZeroBuf<void*>(2U)), 0ULL, "GetPointerInputTransform[calib_scratch_cap_256]");
    ExpectValEq(U32::InvokeGetPointerPenInfo(0U, io.ZeroBuf<POINTER_PEN_INFO*>(1U)), 0ULL, "GetPointerPenInfo[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerPenInfo(0U, nullptr), 0ULL, "GetPointerPenInfo[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerPenInfoHistory(0U, io.OutSlot<std::uint32_t*>(1U, 0ULL), io.ZeroBuf<POINTER_PEN_INFO*>(2U)), 0ULL, "GetPointerPenInfoHistory[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerPenInfoHistory(0U, nullptr, nullptr), 0ULL, "GetPointerPenInfoHistory[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerTouchInfo(0U, io.ZeroBuf<POINTER_TOUCH_INFO*>(1U)), 0ULL, "GetPointerTouchInfo[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerTouchInfo(0U, nullptr), 0ULL, "GetPointerTouchInfo[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerTouchInfoHistory(0U, io.OutSlot<std::uint32_t*>(1U, 0ULL), io.ZeroBuf<POINTER_TOUCH_INFO*>(2U)), 0ULL, "GetPointerTouchInfoHistory[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerTouchInfoHistory(0U, nullptr, nullptr), 0ULL, "GetPointerTouchInfoHistory[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerTouchpadInfo(0U, io.ZeroBuf<void*>(1U)), 0ULL, "GetPointerTouchpadInfo[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerTouchpadInfo(0U, nullptr), 0ULL, "GetPointerTouchpadInfo[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerTouchpadInfoHistory(0U, nullptr, nullptr), 0ULL, "GetPointerTouchpadInfoHistory[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetPointerTouchpadInfoHistory(0U, io.OutSlot<std::uint32_t*>(1U, 256ULL), io.ZeroBuf<POINTER_TOUCH_INFO*>(2U)), 0ULL, "GetPointerTouchpadInfoHistory[calib_scratch_cap_256]");
    ExpectValEq(U32::InvokeGetPointerType(1U, io.ZeroBuf<void*>(1U)), 1ULL, "GetPointerType[alt_flags_1]");
    ExpectValEq(U32::InvokeGetPointerType(0U, io.ZeroBuf<void*>(1U)), 0ULL, "GetPointerType[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetTouchInputInfo(nullptr, 0U, nullptr, 0), 0ULL, "GetTouchInputInfo[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetTouchInputInfo(io.ZeroBuf<void*>(0U), 0U, io.ZeroBuf<void*>(2U), 256), 0ULL, "GetTouchInputInfo[calib_scratch_cap_256]");
}

// Group 2: HandleDelegatedInput .. RegisterPointerDeviceNotifications
TEST(Func_Raii_User32_PointerOrdinalsAndParity, Group02_HandleDelegatedInput)
{
    ScopedIoBuffers io;
    const HWND kInvalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(kInvalidHwndBits));
    const HANDLE kInvalidHandle = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    ExpectValEq(U32::InvokeHandleDelegatedInput(MakeInvalid<std::uintptr_t>(kInvalidHandleBits), 1U), 0ULL, "HandleDelegatedInput[alt_flags_1]");
    ExpectValEq(U32::InvokeHandleDelegatedInput(0U, 0U), 0ULL, "HandleDelegatedInput[null_zero]");
    ExpectValEq(U32::InvokeIMPGetIMEA(nullptr, nullptr), 0ULL, "IMPGetIMEA[null_zero]");
    ExpectValEq(U32::InvokeIMPGetIMEA(kInvalidHwnd, io.ZeroBuf<void*>(1U)), 0ULL, "IMPGetIMEA[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeIMPGetIMEW(nullptr, nullptr), 0ULL, "IMPGetIMEW[null_zero]");
    ExpectValEq(U32::InvokeIMPGetIMEW(kInvalidHwnd, io.ZeroBuf<void*>(1U)), 0ULL, "IMPGetIMEW[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeIMPQueryIMEA(io.ZeroBuf<void*>(0U)), 0ULL, "IMPQueryIMEA[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeIMPQueryIMEA(io.SizedBuf<void*>(0U, 32U)), 0ULL, "IMPQueryIMEA[arg0_one]");
    ExpectValEq(U32::InvokeIMPQueryIMEW(io.ZeroBuf<void*>(0U)), 0ULL, "IMPQueryIMEW[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeIMPQueryIMEW(io.SizedBuf<void*>(0U, 32U)), 0ULL, "IMPQueryIMEW[arg0_one]");
    ExpectValEq(U32::InvokeIMPSetIMEA(nullptr, nullptr), 0ULL, "IMPSetIMEA[null_zero]");
    ExpectValEq(U32::InvokeIMPSetIMEA(kInvalidHwnd, nullptr), 0ULL, "IMPSetIMEA[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeIMPSetIMEW(nullptr, nullptr), 0ULL, "IMPSetIMEW[null_zero]");
    ExpectValEq(U32::InvokeIMPSetIMEW(kInvalidHwnd, nullptr), 0ULL, "IMPSetIMEW[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeInjectDeviceInput(nullptr, nullptr, 0U), 0ULL, "InjectDeviceInput[null_zero]");
    ExpectValEq(U32::InvokeInjectDeviceInput(kInvalidHandle, io.ZeroBuf<const void*>(1U), 0U), 0ULL, "InjectDeviceInput[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeInjectGenericHidInput(nullptr, nullptr, 0U), 0ULL, "InjectGenericHidInput[null_zero]");
    ExpectValEq(U32::InvokeInjectGenericHidInput(kInvalidHandle, io.ZeroBuf<const void*>(1U), 0U), 0ULL, "InjectGenericHidInput[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeInjectKeyboardInput(nullptr, 1U), 0ULL, "InjectKeyboardInput[null_count1]");
    ExpectValEq(U32::InvokeInjectKeyboardInput(io.ZeroBuf<const void*>(0U), 0U), 0ULL, "InjectKeyboardInput[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeInjectMouseInput(nullptr, 1U), 0ULL, "InjectMouseInput[null_count1]");
    ExpectValEq(U32::InvokeInjectMouseInput(io.ZeroBuf<const void*>(0U), 0U), 0ULL, "InjectMouseInput[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeInjectPointerInput(nullptr, nullptr, 0U), 0ULL, "InjectPointerInput[null_zero]");
    ExpectValEq(U32::InvokeInjectPointerInput(kInvalidHandle, io.ZeroBuf<const void*>(1U), 0U), 0ULL, "InjectPointerInput[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeInjectSyntheticPointerInput(nullptr, io.SizedBuf<const void*>(1U, 256U), 1U), 0ULL, "InjectSyntheticPointerInput[null_handle_count1]");
    ExpectValEq(U32::InvokeInjectSyntheticPointerInput(io.ZeroBuf<HSYNTHETICPOINTERDEVICE>(0U), io.ZeroBuf<const void*>(1U), 0U), 0ULL, "InjectSyntheticPointerInput[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeMapPointsByVisualIdentifier(nullptr, nullptr, 0U, nullptr, nullptr), 1ULL, "MapPointsByVisualIdentifier[calib_null_zero]");
    ExpectValEq(U32::InvokeMapPointsByVisualIdentifier(io.ZeroBuf<const void*>(0U), io.ZeroBuf<const void*>(1U), 0U, io.ZeroBuf<const void*>(3U), io.ZeroBuf<void*>(4U)), 1ULL, "MapPointsByVisualIdentifier[calib_typed_scratch]");
    ExpectValEq(U32::InvokeMapVisualRelativePoints(nullptr, nullptr, 0U, nullptr, nullptr, 0U, 0U), 1ULL, "MapVisualRelativePoints[calib_null_zero]");
    ExpectValEq(U32::InvokeMapVisualRelativePoints(io.ZeroBuf<const void*>(0U), io.ZeroBuf<const void*>(1U), 256U, io.ZeroBuf<const void*>(3U), io.ZeroBuf<void*>(4U), 0U, 0U), 0ULL, "MapVisualRelativePoints[calib_typed_alpha_cap256]");
    ExpectValEq(U32::InvokePaintMonitor(nullptr, nullptr, 0U), 0ULL, "PaintMonitor[null_zero]");
    ExpectValEq(U32::InvokePaintMonitor(kInvalidHandle, MakeInvalid<HDC>(kInvalidHwndBits), 0U), 0ULL, "PaintMonitor[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeQueryBSDRWindow(), 0ULL, "QueryBSDRWindow[calib_zero_arg]");
    ExpectValEq(U32::InvokeQueryBSDRWindow(), 0ULL, "QueryBSDRWindow[zero_arg_idempotent_repeat]");
    ExpectNtIn(U32::InvokeRIMAddInputObserver(MakeInvalid<std::uintptr_t>(kInvalidHandleBits), 0U, kInvalidHandle, 0U, 0U, 0U, 0U, nullptr), { static_cast<std::int32_t>(0xC000000DU) }, "RIMAddInputObserver[calib_inv_h_zero]");
    ExpectNtIn(U32::InvokeRIMAddInputObserver(MakeInvalid<std::uintptr_t>(kInvalidHandleBits), 0U, kInvalidHandle, 0U, 0U, 0U, 0U, io.ZeroBuf<void*>(7U)), { static_cast<std::int32_t>(0xC000000DU) }, "RIMAddInputObserver[calib_invalid_handle_scratch]");
    ExpectNtIn(U32::InvokeRIMAreSiblingDevices(kInvalidHandle, kInvalidHandle, nullptr), { static_cast<std::int32_t>(0xC0000022U) }, "RIMAreSiblingDevices[calib_inv_h_zero]");
    ExpectNtIn(U32::InvokeRIMAreSiblingDevices(kInvalidHandle, kInvalidHandle, io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0xC0000022U) }, "RIMAreSiblingDevices[calib_invalid_handle_scratch]");
    ExpectNtIn(U32::InvokeRIMDeviceIoControl(kInvalidHandle, kInvalidHandle, static_cast<std::uint32_t>('A'), io.SizedBuf<void*>(3U, 64U), 256U, io.SizedBuf<void*>(5U, 64U), 256U, io.OutSlot<std::uint32_t*>(7U, 256ULL), 0), { static_cast<std::int32_t>(0xC0000008U) }, "RIMDeviceIoControl[calib_inv_h_scratch]");
    ExpectNtIn(U32::InvokeRIMDeviceIoControl(kInvalidHandle, kInvalidHandle, static_cast<std::uint32_t>('A'), io.SizedBuf<void*>(3U, 32U), static_cast<std::uint32_t>(16ULL), io.SizedBuf<void*>(5U, 32U), static_cast<std::uint32_t>(16ULL), io.OutSlot<std::uint32_t*>(7U, 0ULL), 0), { static_cast<std::int32_t>(0xC0000008U) }, "RIMDeviceIoControl[calib_inv_h_sized32]");
    ExpectNtIn(U32::InvokeRIMEnableMonitorMappingForDevice(nullptr, nullptr, 0U), { static_cast<std::int32_t>(0xC0000008U) }, "RIMEnableMonitorMappingForDevice[null_zero]");
    ExpectNtIn(U32::InvokeRIMEnableMonitorMappingForDevice(kInvalidHandle, kInvalidHandle, 0U), { static_cast<std::int32_t>(0xC0000008U) }, "RIMEnableMonitorMappingForDevice[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeRIMFreeInputBuffer(nullptr, nullptr), 0ULL, "RIMFreeInputBuffer[null_zero]");
    ExpectValEq(U32::InvokeRIMFreeInputBuffer(kInvalidHandle, io.ZeroBuf<void*>(1U)), 0ULL, "RIMFreeInputBuffer[calib_invalid_handle_scratch]");
    ExpectNtIn(U32::InvokeRIMGetDevicePreparsedData(kInvalidHandle, kInvalidHandle, nullptr, nullptr), { static_cast<std::int32_t>(0xC0000008U) }, "RIMGetDevicePreparsedData[calib_inv_h_zero]");
    ExpectNtIn(U32::InvokeRIMGetDevicePreparsedData(kInvalidHandle, kInvalidHandle, io.ZeroBuf<void*>(2U), io.ZeroBuf<const void*>(3U)), { static_cast<std::int32_t>(0xC0000008U) }, "RIMGetDevicePreparsedData[calib_invalid_handle_scratch]");
    ExpectNtIn(U32::InvokeRIMGetDevicePreparsedDataLockfree(nullptr, nullptr, nullptr), { static_cast<std::int32_t>(0xC0000008U) }, "RIMGetDevicePreparsedDataLockfree[null_zero]");
    ExpectNtIn(U32::InvokeRIMGetDevicePreparsedDataLockfree(kInvalidHandle, io.ZeroBuf<void*>(1U), io.ZeroBuf<const void*>(2U)), { static_cast<std::int32_t>(0xC0000008U) }, "RIMGetDevicePreparsedDataLockfree[calib_invalid_handle_scratch]");
    ExpectNtIn(U32::InvokeRIMGetDeviceProperties(kInvalidHandle, kInvalidHandle, nullptr), { static_cast<std::int32_t>(0xC0000008U) }, "RIMGetDeviceProperties[calib_inv_h_zero]");
    ExpectNtIn(U32::InvokeRIMGetDeviceProperties(kInvalidHandle, kInvalidHandle, io.ZeroBuf<const void*>(2U)), { static_cast<std::int32_t>(0xC0000008U) }, "RIMGetDeviceProperties[calib_invalid_handle_scratch]");
    ExpectNtIn(U32::InvokeRIMGetDevicePropertiesLockfree(nullptr, nullptr), { static_cast<std::int32_t>(0xC0000008U) }, "RIMGetDevicePropertiesLockfree[null_zero]");
    ExpectNtIn(U32::InvokeRIMGetDevicePropertiesLockfree(kInvalidHandle, io.ZeroBuf<const void*>(1U)), { static_cast<std::int32_t>(0xC0000008U) }, "RIMGetDevicePropertiesLockfree[calib_invalid_handle_scratch]");
    ExpectNtIn(U32::InvokeRIMGetPhysicalDeviceRect(kInvalidHandle, kInvalidHandle, nullptr), { static_cast<std::int32_t>(0xC0000022U) }, "RIMGetPhysicalDeviceRect[calib_inv_h_zero]");
    ExpectNtIn(U32::InvokeRIMGetPhysicalDeviceRect(kInvalidHandle, kInvalidHandle, io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0xC0000022U) }, "RIMGetPhysicalDeviceRect[calib_invalid_handle_scratch]");
    ExpectNtIn(U32::InvokeRIMObserveNextInput(nullptr), { static_cast<std::int32_t>(0xC0000008U) }, "RIMObserveNextInput[null_zero]");
    ExpectNtIn(U32::InvokeRIMObserveNextInput(BitsAs<HANDLE>(1ULL)), { static_cast<std::int32_t>(0xC0000008U) }, "RIMObserveNextInput[arg0_one]");
    ExpectNtIn(U32::InvokeRIMOnAsyncPnpWorkNotification(nullptr), { static_cast<std::int32_t>(0xC0000008U) }, "RIMOnAsyncPnpWorkNotification[null_zero]");
    ExpectNtIn(U32::InvokeRIMOnAsyncPnpWorkNotification(BitsAs<HANDLE>(1ULL)), { static_cast<std::int32_t>(0xC0000008U) }, "RIMOnAsyncPnpWorkNotification[arg0_one]");
    ExpectNtIn(U32::InvokeRIMOnPnpNotification(nullptr), { static_cast<std::int32_t>(0xC0000008U) }, "RIMOnPnpNotification[null_zero]");
    ExpectNtIn(U32::InvokeRIMOnPnpNotification(BitsAs<HANDLE>(1ULL)), { static_cast<std::int32_t>(0xC0000008U) }, "RIMOnPnpNotification[arg0_one]");
    ExpectNtIn(U32::InvokeRIMOnTimerNotification(nullptr), { static_cast<std::int32_t>(0xC0000008U) }, "RIMOnTimerNotification[null_zero]");
    ExpectNtIn(U32::InvokeRIMOnTimerNotification(BitsAs<HANDLE>(1ULL)), { static_cast<std::int32_t>(0xC0000008U) }, "RIMOnTimerNotification[arg0_one]");
    ExpectNtIn(U32::InvokeRIMQueryDevicePath(io.SizedBuf<const std::uint32_t*>(0U, 256U), io.ZeroBuf<void*>(1U)), { static_cast<std::int32_t>(0xC000000DU) }, "RIMQueryDevicePath[sized_scratch_buf]");
    ExpectNtIn(U32::InvokeRIMQueryDevicePath(io.ZeroBuf<const std::uint32_t*>(0U), io.ZeroBuf<void*>(1U)), { static_cast<std::int32_t>(0xC000000DU) }, "RIMQueryDevicePath[invalid_handle_scratch]");
    ExpectNtIn(U32::InvokeRIMReadInput(kInvalidHandle, nullptr, 0U, kInvalidHandle, nullptr, nullptr, 0U), { static_cast<std::int32_t>(0xC0000008U) }, "RIMReadInput[calib_inv_h_zero]");
    ExpectNtIn(U32::InvokeRIMReadInput(kInvalidHandle, io.ZeroBuf<void*>(1U), 0U, kInvalidHandle, io.OutSlot<std::uint32_t*>(4U, 0ULL), io.ZeroBuf<void*>(5U), 0U), { static_cast<std::int32_t>(0xC0000008U) }, "RIMReadInput[calib_invalid_handle_scratch]");
    ExpectNtIn(U32::InvokeRIMRemoveInputObserver(nullptr), { static_cast<std::int32_t>(0xC0000008U) }, "RIMRemoveInputObserver[null_zero]");
    ExpectNtIn(U32::InvokeRIMRemoveInputObserver(kInvalidHandle), { static_cast<std::int32_t>(0xC0000008U) }, "RIMRemoveInputObserver[calib_invalid_handle_zero]");
    ExpectNtIn(U32::InvokeRIMSetExtendedDeviceProperty(nullptr, nullptr, 0U), { static_cast<std::int32_t>(0xC000000DU) }, "RIMSetExtendedDeviceProperty[null_zero]");
    ExpectNtIn(U32::InvokeRIMSetExtendedDeviceProperty(kInvalidHandle, io.ZeroBuf<const void*>(1U), 0U), { static_cast<std::int32_t>(0xC000000DU) }, "RIMSetExtendedDeviceProperty[calib_invalid_handle_scratch]");
    ExpectNtIn(U32::InvokeRIMUnregisterForInput(nullptr), { static_cast<std::int32_t>(0xC0000008U) }, "RIMUnregisterForInput[null_zero]");
    ExpectNtIn(U32::InvokeRIMUnregisterForInput(kInvalidHandle), { static_cast<std::int32_t>(0xC0000008U) }, "RIMUnregisterForInput[calib_invalid_handle_zero]");
    ExpectNtIn(U32::InvokeRIMUpdateInputObserverRegistration(nullptr, 0U, 0U, nullptr), { static_cast<std::int32_t>(0xC000000DU) }, "RIMUpdateInputObserverRegistration[null_zero]");
    ExpectNtIn(U32::InvokeRIMUpdateInputObserverRegistration(kInvalidHandle, 0U, 0U, io.ZeroBuf<void*>(3U)), { static_cast<std::int32_t>(0xC000000DU) }, "RIMUpdateInputObserverRegistration[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeRaiseLowerShellWindow(nullptr, static_cast<std::uint8_t>(0)), 0ULL, "RaiseLowerShellWindow[null_zero]");
    ExpectValEq(U32::InvokeRaiseLowerShellWindow(kInvalidHwnd, static_cast<std::uint8_t>(0)), 0ULL, "RaiseLowerShellWindow[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeRegisterBSDRWindow(nullptr, 0U), 0ULL, "RegisterBSDRWindow[null_zero]");
    ExpectValEq(U32::InvokeRegisterBSDRWindow(kInvalidHwnd, 0U), 0ULL, "RegisterBSDRWindow[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeRegisterCloakedNotification(nullptr, 0), 0ULL, "RegisterCloakedNotification[null_zero]");
    ExpectValEq(U32::InvokeRegisterCloakedNotification(kInvalidHwnd, 0), 0ULL, "RegisterCloakedNotification[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeRegisterErrorReportingDialog(nullptr, 0U), 0ULL, "RegisterErrorReportingDialog[null_zero]");
    ExpectValEq(U32::InvokeRegisterErrorReportingDialog(kInvalidHwnd, 0U), 0ULL, "RegisterErrorReportingDialog[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeRegisterForTooltipDismissNotification(nullptr, 0U), 0ULL, "RegisterForTooltipDismissNotification[null_zero]");
    ExpectValEq(U32::InvokeRegisterForTooltipDismissNotification(kInvalidHwnd, 0U), 0ULL, "RegisterForTooltipDismissNotification[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeRegisterFrostWindow(nullptr, nullptr), 0ULL, "RegisterFrostWindow[null_zero]");
    ExpectValEq(U32::InvokeRegisterFrostWindow(kInvalidHwnd, kInvalidHwnd), 0ULL, "RegisterFrostWindow[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeRegisterGhostWindow(nullptr, nullptr), 0ULL, "RegisterGhostWindow[null_zero]");
    ExpectValEq(U32::InvokeRegisterGhostWindow(kInvalidHwnd, kInvalidHwnd), 0ULL, "RegisterGhostWindow[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeRegisterPointerDeviceNotifications(nullptr, 0), 0ULL, "RegisterPointerDeviceNotifications[null_zero]");
    ExpectValEq(U32::InvokeRegisterPointerDeviceNotifications(kInvalidHwnd, 0), 0ULL, "RegisterPointerDeviceNotifications[calib_invalid_handle_zero]");
}

// Group 3: RegisterPointerInputTarget .. Ordinal_2514
TEST(Func_Raii_User32_PointerOrdinalsAndParity, Group03_RegisterPointerInputTarget)
{
    ScopedIoBuffers io;
    const HWND kInvalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(kInvalidHwndBits));
    const HANDLE kInvalidHandle = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMessageWindow msgWin(L"CbntU32G03");
    ASSERT_TRUE(msgWin.Valid());
    ExpectValEq(U32::InvokeRegisterPointerInputTarget(nullptr, 0U), 0ULL, "RegisterPointerInputTarget[null_zero]");
    ExpectValEq(U32::InvokeRegisterPointerInputTarget(kInvalidHwnd, 0U), 0ULL, "RegisterPointerInputTarget[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeRegisterPointerInputTargetEx(nullptr, 0U, 0), 0ULL, "RegisterPointerInputTargetEx[null_zero]");
    ExpectValEq(U32::InvokeRegisterPointerInputTargetEx(kInvalidHwnd, 0U, 0), 0ULL, "RegisterPointerInputTargetEx[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeRegisterTasklist(nullptr), 0ULL, "RegisterTasklist[null_zero]");
    ExpectValEq(U32::InvokeRegisterTasklist(kInvalidHwnd), 0ULL, "RegisterTasklist[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeRemoveInjectionDevice(nullptr), 0ULL, "RemoveInjectionDevice[null_zero]");
    ExpectValEq(U32::InvokeRemoveInjectionDevice(kInvalidHandle), 0ULL, "RemoveInjectionDevice[calib_invalid_handle_zero]");
    ExpectNtIn(U32::InvokeResolveDesktopForWOW(io.ZeroBuf<void*>(0U)), { static_cast<std::int32_t>(0xC0000001U) }, "ResolveDesktopForWOW[zero_buf]");
    ExpectNtIn(U32::InvokeResolveDesktopForWOW(BitsAs<void*>(1ULL)), { static_cast<std::int32_t>(0xC0000001U) }, "ResolveDesktopForWOW[arg0_one]");
    ExpectVoidOk(U32::InvokeScrollChildren(msgWin.Get(), 0, 0), "ScrollChildren[size_query_zero_buf]");
    ExpectVoidOk(U32::InvokeScrollChildren(nullptr, 0, 0), "ScrollChildren[null_zero]");
    ExpectValEq(U32::InvokeSendIMEMessageExA(msgWin.Get(), 0), 0ULL, "SendIMEMessageExA[size_query_zero_buf]");
    ExpectValEq(U32::InvokeSendIMEMessageExA(nullptr, 0), 0ULL, "SendIMEMessageExA[null_zero]");
    ExpectValEq(U32::InvokeSendIMEMessageExW(msgWin.Get(), 0), 0ULL, "SendIMEMessageExW[size_query_zero_buf]");
    ExpectValEq(U32::InvokeSendIMEMessageExW(nullptr, 0), 0ULL, "SendIMEMessageExW[null_zero]");
    ExpectValEq(U32::InvokeSetCoreWindow(nullptr, nullptr), 0ULL, "SetCoreWindow[null_zero]");
    ExpectValEq(U32::InvokeSetCoreWindow(kInvalidHwnd, nullptr), 0ULL, "SetCoreWindow[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeSetFeatureReportResponse(nullptr, nullptr, 0U), 0ULL, "SetFeatureReportResponse[null_zero]");
    ExpectValEq(U32::InvokeSetFeatureReportResponse(kInvalidHandle, nullptr, 0U), 0ULL, "SetFeatureReportResponse[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeSetMagnificationLensCtxInformation(nullptr, 0U, nullptr, 0U), 0ULL, "SetMagnificationLensCtxInformation[null_zero]");
    ExpectValEq(U32::InvokeSetMagnificationLensCtxInformation(kInvalidHwnd, 0U, nullptr, 0U), 0ULL, "SetMagnificationLensCtxInformation[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeSetMirrorRendering(msgWin.Get(), 0U), 0ULL, "SetMirrorRendering[size_query_zero_buf]");
    ExpectValEq(U32::InvokeSetMirrorRendering(nullptr, 0U), 0ULL, "SetMirrorRendering[null_zero]");
    ExpectValEq(U32::InvokeSetPointerDeviceInputSpace(nullptr, nullptr, nullptr), 0ULL, "SetPointerDeviceInputSpace[null_zero]");
    ExpectValEq(U32::InvokeSetPointerDeviceInputSpace(kInvalidHandle, nullptr, nullptr), 0ULL, "SetPointerDeviceInputSpace[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeSetProgmanWindow(nullptr), 1ULL, "SetProgmanWindow[null_zero]");
    ExpectValEq(U32::InvokeSetProgmanWindow(BitsAs<HWND>(1ULL)), 0ULL, "SetProgmanWindow[arg0_one]");
    ExpectValEq(U32::InvokeSetShellWindowEx(msgWin.Get(), 0U), 0ULL, "SetShellWindowEx[size_query_zero_buf]");
    ExpectValEq(U32::InvokeSetShellWindowEx(nullptr, 0U), 0ULL, "SetShellWindowEx[null_zero]");
    ExpectValEq(U32::InvokeSetTaskmanWindow(nullptr), 1ULL, "SetTaskmanWindow[null_zero]");
    ExpectValEq(U32::InvokeSetTaskmanWindow(BitsAs<HWND>(1ULL)), 0ULL, "SetTaskmanWindow[arg0_one]");
    ExpectValEq(U32::InvokeSetUserObjectCapability(nullptr, 0U, 0U, 0U), 0ULL, "SetUserObjectCapability[null_zero]");
    ExpectValEq(U32::InvokeSetUserObjectCapability(kInvalidHandle, 0U, 0U, 0U), 0ULL, "SetUserObjectCapability[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeSetWindowBand(nullptr, nullptr, 0U), 0ULL, "SetWindowBand[null_zero]");
    ExpectValEq(U32::InvokeSetWindowBand(kInvalidHwnd, kInvalidHwnd, 0U), 0ULL, "SetWindowBand[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeSetWindowCompositionAttribute(nullptr, nullptr), 0ULL, "SetWindowCompositionAttribute[null_zero]");
    ExpectValEq(U32::InvokeSetWindowCompositionAttribute(kInvalidHwnd, nullptr), 0ULL, "SetWindowCompositionAttribute[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeSetWindowCompositionTransition(nullptr, 0U, 0U, 0U, 0U, 0U, 0U), 0ULL, "SetWindowCompositionTransition[null_zero]");
    ExpectValEq(U32::InvokeSetWindowCompositionTransition(kInvalidHwnd, 0U, 0U, 0U, 256U, 0U, 0U), 0ULL, "SetWindowCompositionTransition[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeSetWindowMessageCapability(nullptr, 0U, 0U, 0U), 0ULL, "SetWindowMessageCapability[null_zero]");
    ExpectValEq(U32::InvokeSetWindowMessageCapability(kInvalidHwnd, 0U, 0U, 0U), 0ULL, "SetWindowMessageCapability[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeSetWindowStationUser(nullptr, nullptr, nullptr, 0U), 0ULL, "SetWindowStationUser[null_zero]");
    ExpectValEq(U32::InvokeSetWindowStationUser(MakeInvalid<HWINSTA>(kInvalidHwndBits), nullptr, nullptr, 0U), 0ULL, "SetWindowStationUser[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeShellMigrateWindow(nullptr, nullptr, 0U), 0ULL, "ShellMigrateWindow[null_zero]");
    ExpectValEq(U32::InvokeShellMigrateWindow(kInvalidHwnd, kInvalidHandle, 0U), 0ULL, "ShellMigrateWindow[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeShellSetWindowPos(nullptr, nullptr, 0U, 0U, 0U, 0U), 0ULL, "ShellSetWindowPos[null_zero]");
    ExpectValEq(U32::InvokeShellSetWindowPos(kInvalidHwnd, kInvalidHwnd, 0U, 0U, 0U, 0U), 0ULL, "ShellSetWindowPos[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeSuppressWindowDisplayChange(msgWin.Get(), 0U), 0ULL, "SuppressWindowDisplayChange[size_query_zero_buf]");
    ExpectValEq(U32::InvokeSuppressWindowDisplayChange(nullptr, 0U), 0ULL, "SuppressWindowDisplayChange[null_zero]");
    ExpectValEq(U32::InvokeUndelegateInput(msgWin.Get(), 0U), 0ULL, "UndelegateInput[size_query_zero_buf]");
    ExpectValEq(U32::InvokeUndelegateInput(nullptr, 0U), 0ULL, "UndelegateInput[null_zero]");
    ExpectValEq(U32::InvokeUnlockWindowStation(nullptr), 0ULL, "UnlockWindowStation[null_zero]");
    ExpectValEq(U32::InvokeUnlockWindowStation(BitsAs<HANDLE>(1ULL)), 0ULL, "UnlockWindowStation[arg0_one]");
    ExpectValEq(U32::InvokeUnregisterPointerInputTarget(nullptr, 0U), 0ULL, "UnregisterPointerInputTarget[null_zero]");
    ExpectValEq(U32::InvokeUnregisterPointerInputTarget(kInvalidHwnd, 0U), 0ULL, "UnregisterPointerInputTarget[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeUnregisterPointerInputTargetEx(nullptr, 0U), 0ULL, "UnregisterPointerInputTargetEx[null_zero]");
    ExpectValEq(U32::InvokeUnregisterPointerInputTargetEx(kInvalidHwnd, 0U), 0ULL, "UnregisterPointerInputTargetEx[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeUpdateDefaultDesktopThumbnail(nullptr, 0U, 0U, 0U, 0U), 0ULL, "UpdateDefaultDesktopThumbnail[null_zero]");
    ExpectValEq(U32::InvokeUpdateDefaultDesktopThumbnail(kInvalidHwnd, 0U, 0U, 256U, 0U), 0ULL, "UpdateDefaultDesktopThumbnail[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeUpdateWindowInputSinkHints(io.SizedBuf<const void*>(0U, 256U), io.ZeroBuf<void*>(1U)), 0ULL, "UpdateWindowInputSinkHints[sized_scratch_buf]");
    ExpectValEq(U32::InvokeUpdateWindowInputSinkHints(io.ZeroBuf<const void*>(0U), io.ZeroBuf<void*>(1U)), 0ULL, "UpdateWindowInputSinkHints[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeOrdinal_1502(kInvalidHwnd, 0U, io.SizedBuf<void*>(2U, 64U)), 0ULL, "Ordinal_1502[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_1502(kInvalidHwnd, 0U, io.SizedBuf<void*>(2U, 32U)), 0ULL, "Ordinal_1502[calib_inv_h_sized32]");
    ExpectValEq(U32::InvokeOrdinal_1550(0U, io.SizedBuf<std::uint64_t*>(1U, 256U), io.SizedBuf<std::uint64_t*>(2U, 256U)), 0ULL, "Ordinal_1550[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_1550(0U, io.SizedBuf<std::uint64_t*>(1U, 32U), io.SizedBuf<std::uint64_t*>(2U, 32U)), 0ULL, "Ordinal_1550[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_1551(static_cast<std::uintptr_t>('7'), 2), 0ULL, "Ordinal_1551[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_1551(static_cast<std::uintptr_t>('A'), 1), 0ULL, "Ordinal_1551[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_1552(0U, io.ZeroBuf<std::uint32_t*>(1U)), 0ULL, "Ordinal_1552[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_1552(0U, io.SizedBuf<std::uint32_t*>(1U, 32U)), 0ULL, "Ordinal_1552[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2005(msgWin.Get()), 0ULL, "Ordinal_2005[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2005(nullptr), 0ULL, "Ordinal_2005[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2010(kInvalidHwnd, static_cast<std::uint32_t>('A'), io.SizedBuf<void*>(2U, 64U), 256U), 0ULL, "Ordinal_2010[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2010(kInvalidHwnd, static_cast<std::uint32_t>('A'), io.SizedBuf<void*>(2U, 32U), static_cast<std::uint32_t>(16ULL)), 0ULL, "Ordinal_2010[calib_inv_h_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2506(kInvalidHwnd, io.SizedBuf<void*>(1U, 64U), kSampleAnsi), 0ULL, "Ordinal_2506[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2506(kInvalidHwnd, io.SizedBuf<void*>(1U, 32U), kSampleAnsi), 0ULL, "Ordinal_2506[calib_inv_h_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2507(static_cast<std::uintptr_t>('7')), 1ULL, "Ordinal_2507[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2507(static_cast<std::uintptr_t>('A')), 1ULL, "Ordinal_2507[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2508(static_cast<std::uintptr_t>('7'), 2U), 0ULL, "Ordinal_2508[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2508(static_cast<std::uintptr_t>('A'), 1U), 0ULL, "Ordinal_2508[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2509(io.ZeroBuf<void*>(0U)), 0ULL, "Ordinal_2509[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2509(io.SizedBuf<void*>(0U, 32U)), 0ULL, "Ordinal_2509[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2510(static_cast<std::uint64_t>('7'), 2), 0ULL, "Ordinal_2510[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2510(static_cast<std::uint64_t>('A'), 1), 0ULL, "Ordinal_2510[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2511(msgWin.Get(), 0U), 0ULL, "Ordinal_2511[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2511(nullptr, 0U), 0ULL, "Ordinal_2511[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2513(1U, kInvalidHandle), 0ULL, "Ordinal_2513[alt_flags_1]");
    ExpectValEq(U32::InvokeOrdinal_2513(0U, nullptr), 0ULL, "Ordinal_2513[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2514(static_cast<std::uintptr_t>('7'), 2U), 0ULL, "Ordinal_2514[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2514(static_cast<std::uintptr_t>('A'), 1U), 0ULL, "Ordinal_2514[calib_scalar_ch_a]");
}

// Group 4: Ordinal_2515 .. Ordinal_2592
TEST(Func_Raii_User32_PointerOrdinalsAndParity, Group04_Ordinal_2515)
{
    ScopedIoBuffers io;
    const HWND kInvalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(kInvalidHwndBits));
    const HANDLE kInvalidHandle = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMessageWindow msgWin(L"CbntU32G04");
    ASSERT_TRUE(msgWin.Valid());
    ExpectValEq(U32::InvokeOrdinal_2515(static_cast<std::uintptr_t>('7'), 2U), 0ULL, "Ordinal_2515[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2515(static_cast<std::uintptr_t>('A'), 1U), 0ULL, "Ordinal_2515[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2516(0U, io.ZeroBuf<std::uint32_t*>(1U), io.OutSlot<std::uint32_t*>(2U, 256ULL)), 0ULL, "Ordinal_2516[calib_typed_alpha_cap256]");
    ExpectValEq(U32::InvokeOrdinal_2516(0U, io.ZeroBuf<std::uint32_t*>(1U), io.OutSlot<std::uint32_t*>(2U, 0ULL)), 0ULL, "Ordinal_2516[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2517(nullptr), 0x3ULL, "Ordinal_2517[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2517(BitsAs<HANDLE>(1ULL)), 0ULL, "Ordinal_2517[arg0_one]");
    ExpectValEq(U32::InvokeOrdinal_2519(0U), 1ULL, "Ordinal_2519[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2519(static_cast<std::uintptr_t>('7')), 0ULL, "Ordinal_2519[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2522(msgWin.Get()), 0ULL, "Ordinal_2522[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2522(nullptr), 0ULL, "Ordinal_2522[null_zero]");
    ExpectPtrNull(U32::InvokeOrdinal_2523(io.ZeroBuf<void*>(0U), 0U), "Ordinal_2523[calib_typed_scratch]");
    ExpectPtrNull(U32::InvokeOrdinal_2523(io.SizedBuf<void*>(0U, 32U), 0U), "Ordinal_2523[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2525(kInvalidHwnd, io.SizedBuf<void*>(1U, 64U), 0U), 0ULL, "Ordinal_2525[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2525(kInvalidHwnd, io.SizedBuf<void*>(1U, 32U), 0U), 0ULL, "Ordinal_2525[calib_inv_h_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2527(MakeInvalid<HDESK>(kInvalidHwndBits), io.SizedBuf<void*>(1U, 64U), 0U), 0ULL, "Ordinal_2527[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2527(MakeInvalid<HDESK>(kInvalidHwndBits), io.SizedBuf<void*>(1U, 32U), 0U), 0ULL, "Ordinal_2527[calib_inv_h_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2529(msgWin.Get()), 0ULL, "Ordinal_2529[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2529(nullptr), 0ULL, "Ordinal_2529[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2531(kInvalidHandle, 256U, io.SizedBuf<const void*>(2U, 64U), 256U), 0ULL, "Ordinal_2531[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2531(kInvalidHandle, static_cast<std::uint32_t>(16ULL), io.SizedBuf<const void*>(2U, 32U), static_cast<std::uintptr_t>(16ULL)), 0ULL, "Ordinal_2531[calib_inv_h_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2532(nullptr, nullptr), 0ULL, "Ordinal_2532[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2532(BitsAs<HANDLE>(1ULL), nullptr), 0ULL, "Ordinal_2532[arg0_one]");
    ExpectValEq(U32::InvokeOrdinal_2534(kInvalidHwnd, 0, io.SizedBuf<void*>(2U, 64U)), 0ULL, "Ordinal_2534[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2534(kInvalidHwnd, 0, io.SizedBuf<void*>(2U, 32U)), 0ULL, "Ordinal_2534[calib_inv_h_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2537(msgWin.Get(), 0U, 0U, 0U), 0ULL, "Ordinal_2537[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2537(nullptr, 0U, 0U, 0U), 0ULL, "Ordinal_2537[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2538(msgWin.Get()), 1ULL, "Ordinal_2538[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2538(nullptr), 0ULL, "Ordinal_2538[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2539(static_cast<std::uint16_t>('7')), 0ULL, "Ordinal_2539[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2539(static_cast<std::uint16_t>('A')), 0ULL, "Ordinal_2539[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2540(msgWin.Get()), 0ULL, "Ordinal_2540[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2540(nullptr), 0ULL, "Ordinal_2540[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2541(0U), 0ULL, "Ordinal_2541[zero_mask]");
    { const auto r2541 = U32::InvokeOrdinal_2541(QS_KEY); ASSERT_TRUE(r2541.has_value()); EXPECT_EQ(LOWORD(static_cast<std::uint32_t>(*r2541)) & ~static_cast<std::uint32_t>(QS_KEY), 0U); }
    ExpectValEq(U32::InvokeOrdinal_2545(0U, io.ZeroBuf<void*>(1U)), 0ULL, "Ordinal_2545[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2545(0U, io.SizedBuf<void*>(1U, 32U)), 0ULL, "Ordinal_2545[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2546(static_cast<std::uintptr_t>('A')), 1ULL, "Ordinal_2546[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2546(256U), 1ULL, "Ordinal_2546[calib_typed_alpha_cap256]");
    ExpectValEq(U32::InvokeOrdinal_2550(0U, io.ZeroBuf<const void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U)), 0ULL, "Ordinal_2550[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2550(0U, io.SizedBuf<const void*>(1U, 32U), io.SizedBuf<void*>(2U, 32U), io.SizedBuf<void*>(3U, 32U), io.SizedBuf<void*>(4U, 32U)), 0ULL, "Ordinal_2550[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2554(static_cast<std::uintptr_t>('7'), 2, 2U), 0ULL, "Ordinal_2554[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2554(static_cast<std::uintptr_t>('A'), 1, 1U), 0ULL, "Ordinal_2554[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2555(nullptr, 0U, 0U, 0U), 0xFFFFULL, "Ordinal_2555[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2555(kAlphaWide, 0U, 0U, 0U), 0xFFFFULL, "Ordinal_2555[calib_typed_alpha_cap256]");
    ExpectValEq(U32::InvokeOrdinal_2556(msgWin.Get(), 0U), 0ULL, "Ordinal_2556[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2556(nullptr, 0U), 0ULL, "Ordinal_2556[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2557(0U, io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U)), 0ULL, "Ordinal_2557[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2557(0U, io.SizedBuf<void*>(1U, 32U), io.SizedBuf<void*>(2U, 32U)), 0ULL, "Ordinal_2557[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2558(0U, io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U)), 0ULL, "Ordinal_2558[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2558(0U, io.SizedBuf<void*>(1U, 32U), io.SizedBuf<void*>(2U, 32U)), 0ULL, "Ordinal_2558[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2559(kInvalidHwnd, kInvalidHandle, 0, io.SizedBuf<void*>(3U, 64U)), 0ULL, "Ordinal_2559[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2559(kInvalidHwnd, kInvalidHandle, 0, io.SizedBuf<void*>(3U, 32U)), 0ULL, "Ordinal_2559[calib_inv_h_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2566(static_cast<std::uintptr_t>('7'), 2U, 2U, static_cast<char>(2)), 0ULL, "Ordinal_2566[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2566(static_cast<std::uintptr_t>('A'), 1U, 1U, static_cast<char>(1)), 0ULL, "Ordinal_2566[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2567(static_cast<std::uintptr_t>('7'), 2U), 0ULL, "Ordinal_2567[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2567(static_cast<std::uintptr_t>('A'), 1U), 0ULL, "Ordinal_2567[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2568(msgWin.Get(), msgWin.Get()), 0ULL, "Ordinal_2568[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2568(nullptr, nullptr), 0ULL, "Ordinal_2568[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2569(msgWin.Get()), 0ULL, "Ordinal_2569[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2569(nullptr), 0ULL, "Ordinal_2569[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2570(static_cast<std::uint32_t>('7'), 2U), 0ULL, "Ordinal_2570[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2570(static_cast<std::uint32_t>('A'), 1U), 0ULL, "Ordinal_2570[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2572(io.ZeroBuf<void*>(0U)), 0ULL, "Ordinal_2572[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2572(io.SizedBuf<void*>(0U, 32U)), 0ULL, "Ordinal_2572[calib_typed_sized32]");
    ExpectVoidOk(U32::InvokeOrdinal_2573(static_cast<std::uint32_t>('7')), "Ordinal_2573[calib_scalar_ch_7]");
    ExpectVoidOk(U32::InvokeOrdinal_2573(static_cast<std::uint32_t>('A')), "Ordinal_2573[calib_scalar_ch_a]");
    ExpectVoidOk(U32::InvokeOrdinal_2574(static_cast<std::uint32_t>('7')), "Ordinal_2574[calib_scalar_ch_7]");
    ExpectVoidOk(U32::InvokeOrdinal_2574(static_cast<std::uint32_t>('A')), "Ordinal_2574[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2576(msgWin.Get(), 0U, kInvalidHandle), 0ULL, "Ordinal_2576[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2576(nullptr, 0U, nullptr), 0ULL, "Ordinal_2576[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2578(msgWin.Get(), 0U), 0ULL, "Ordinal_2578[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2578(nullptr, 0U), 0ULL, "Ordinal_2578[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2579(kInvalidHwnd, io.SizedBuf<void*>(1U, 64U), 0U, io.SizedBuf<void*>(3U, 64U)), 0ULL, "Ordinal_2579[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2579(kInvalidHwnd, io.SizedBuf<void*>(1U, 32U), 0U, io.SizedBuf<void*>(3U, 32U)), 0ULL, "Ordinal_2579[calib_inv_h_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2584(msgWin.Get(), 0U), 0ULL, "Ordinal_2584[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2584(nullptr, 0U), 0ULL, "Ordinal_2584[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2585(nullptr, 0U, 0U), 0ULL, "Ordinal_2585[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2585(kInvalidHwnd, static_cast<std::uintptr_t>('A'), static_cast<std::uintptr_t>('A')), 0ULL, "Ordinal_2585[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2586(io.ZeroBuf<void*>(0U), 0U), 0ULL, "Ordinal_2586[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2586(io.SizedBuf<void*>(0U, 32U), 0U), 0ULL, "Ordinal_2586[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2588(0U, 0U, msgWin.Get()), 1ULL, "Ordinal_2588[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2588(0U, 0U, nullptr), 1ULL, "Ordinal_2588[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2589(0U, io.ZeroBuf<void*>(1U)), 0ULL, "Ordinal_2589[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2589(0U, io.SizedBuf<void*>(1U, 32U)), 0ULL, "Ordinal_2589[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2590(0U, io.ZeroBuf<void*>(1U)), 0ULL, "Ordinal_2590[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2590(0U, io.SizedBuf<void*>(1U, 32U)), 0ULL, "Ordinal_2590[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2591(static_cast<std::uintptr_t>('7'), 2U, 2U), 0ULL, "Ordinal_2591[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2591(static_cast<std::uintptr_t>('A'), 1U, 1U), 0ULL, "Ordinal_2591[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2592(0U, 0U, kInvalidHwnd), 0ULL, "Ordinal_2592[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2592(0U, 0U, nullptr), 1ULL, "Ordinal_2592[null_zero]");
}

// Group 5: Ordinal_2593 .. Ordinal_2716
TEST(Func_Raii_User32_PointerOrdinalsAndParity, Group05_Ordinal_2593)
{
    ScopedIoBuffers io;
    const HWND kInvalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(kInvalidHwndBits));
    Fix::ScopedMessageWindow msgWin(L"CbntU32G05");
    ASSERT_TRUE(msgWin.Valid());
    ExpectValEq(U32::InvokeOrdinal_2593(0U, static_cast<std::uint16_t>(0), static_cast<std::uint16_t>(0), static_cast<std::uint16_t>(0), io.ZeroBuf<void*>(4U)), 0ULL, "Ordinal_2593[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2593(0U, static_cast<std::uint16_t>(0), static_cast<std::uint16_t>(0), static_cast<std::uint16_t>(0), io.SizedBuf<void*>(4U, 32U)), 0ULL, "Ordinal_2593[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2594(static_cast<std::uint32_t>('7'), 2U, 2U, 2U, 2U), 1ULL, "Ordinal_2594[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2594(static_cast<std::uint32_t>('A'), 1U, 1U, 1U, 1U), 1ULL, "Ordinal_2594[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2595(static_cast<std::uintptr_t>('7'), 2U, 2U), 1ULL, "Ordinal_2595[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2595(static_cast<std::uintptr_t>('A'), 1U, 1U), 1ULL, "Ordinal_2595[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2606(static_cast<std::uint32_t>('7')), 0ULL, "Ordinal_2606[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2606(static_cast<std::uint32_t>('A')), 0ULL, "Ordinal_2606[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2608(static_cast<std::uint32_t>('A'), io.ZeroBuf<const void*>(1U), 256U), 0ULL, "Ordinal_2608[calib_typed_alpha_cap256]");
    ExpectValEq(U32::InvokeOrdinal_2608(static_cast<std::uint32_t>('A'), io.ZeroBuf<const void*>(1U), static_cast<std::uint32_t>(16ULL)), 0ULL, "Ordinal_2608[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2609(0U, io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U)), 0ULL, "Ordinal_2609[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2609(0U, io.SizedBuf<void*>(1U, 32U), io.SizedBuf<void*>(2U, 32U)), 0ULL, "Ordinal_2609[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2610(io.ZeroBuf<const void*>(0U), io.ZeroBuf<void*>(1U)), 0ULL, "Ordinal_2610[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2610(io.SizedBuf<const void*>(0U, 32U), io.SizedBuf<void*>(1U, 32U)), 0ULL, "Ordinal_2610[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2611(msgWin.Get(), 0U, 0U), 1ULL, "Ordinal_2611[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2611(nullptr, 0U, 0U), 1ULL, "Ordinal_2611[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2614(kInvalidHwnd, io.SizedBuf<void*>(1U, 64U)), 1ULL, "Ordinal_2614[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2614(kInvalidHwnd, io.SizedBuf<void*>(1U, 32U)), 1ULL, "Ordinal_2614[calib_inv_h_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2615(msgWin.Get(), 0U), 1ULL, "Ordinal_2615[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2615(nullptr, 0U), 0ULL, "Ordinal_2615[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2616(msgWin.Get()), 1ULL, "Ordinal_2616[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2616(nullptr), 0ULL, "Ordinal_2616[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2617(msgWin.Get()), 0ULL, "Ordinal_2617[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2617(nullptr), 0ULL, "Ordinal_2617[null_zero]");
    ExpectNtIn(U32::InvokeOrdinal_2618(0U, io.ZeroBuf<void*>(1U), 0U, io.SizedBuf<void*>(3U, 256U), 0U), { static_cast<std::int32_t>(0xC0262337U) }, "Ordinal_2618[calib_typed_scratch]");
    ExpectNtIn(U32::InvokeOrdinal_2618(0U, io.SizedBuf<void*>(1U, 32U), 0U, io.SizedBuf<void*>(3U, 32U), 0U), { static_cast<std::int32_t>(0xC0262337U) }, "Ordinal_2618[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2619(0U, io.ZeroBuf<std::uint32_t*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U)), 0x57ULL, "Ordinal_2619[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2619(0U, io.SizedBuf<std::uint32_t*>(1U, 32U), io.SizedBuf<void*>(2U, 32U), io.SizedBuf<void*>(3U, 32U), io.SizedBuf<void*>(4U, 32U)), 0x57ULL, "Ordinal_2619[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2621(msgWin.Get()), 0ULL, "Ordinal_2621[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2621(nullptr), 0ULL, "Ordinal_2621[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2627(msgWin.Get(), msgWin.Get()), 0ULL, "Ordinal_2627[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2627(nullptr, nullptr), 0ULL, "Ordinal_2627[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2633(kInvalidHwnd, io.SizedBuf<const void*>(1U, 64U), io.SizedBuf<void*>(2U, 64U)), 0ULL, "Ordinal_2633[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2633(kInvalidHwnd, io.SizedBuf<const void*>(1U, 32U), io.SizedBuf<void*>(2U, 32U)), 0ULL, "Ordinal_2633[calib_inv_h_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2634(static_cast<std::uintptr_t>('7')), 1ULL, "Ordinal_2634[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2634(static_cast<std::uintptr_t>('A')), 1ULL, "Ordinal_2634[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2635(msgWin.Get()), 0ULL, "Ordinal_2635[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2635(nullptr), 0ULL, "Ordinal_2635[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2636(static_cast<std::uintptr_t>('7'), 2U), 0ULL, "Ordinal_2636[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2636(static_cast<std::uintptr_t>('A'), 1U), 0ULL, "Ordinal_2636[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2637(static_cast<std::uint32_t>('A'), io.ZeroBuf<const void*>(1U), 0U), 0ULL, "Ordinal_2637[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2637(static_cast<std::uint32_t>('A'), io.SizedBuf<const void*>(1U, 32U), 0U), 0ULL, "Ordinal_2637[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2638(io.ZeroBuf<const void*>(0U), io.ZeroBuf<const void*>(1U), 0U), 1ULL, "Ordinal_2638[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2638(io.SizedBuf<const void*>(0U, 32U), io.SizedBuf<const void*>(1U, 32U), 0U), 1ULL, "Ordinal_2638[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2639(static_cast<std::uintptr_t>('7'), 2U), 0ULL, "Ordinal_2639[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2639(static_cast<std::uintptr_t>('A'), 1U), 0ULL, "Ordinal_2639[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2643(msgWin.Get()), 0ULL, "Ordinal_2643[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2643(nullptr), 0ULL, "Ordinal_2643[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2644(nullptr), 0ULL, "Ordinal_2644[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2644(BitsAs<HWND>(1ULL)), 0ULL, "Ordinal_2644[arg0_one]");
    ExpectNtIn(U32::InvokeOrdinal_2645(static_cast<std::uint32_t>('7')), { static_cast<std::int32_t>(0x80004005U) }, "Ordinal_2645[calib_scalar_ch_7]");
    ExpectNtIn(U32::InvokeOrdinal_2645(static_cast<std::uint32_t>('A')), { static_cast<std::int32_t>(0x80004005U) }, "Ordinal_2645[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeOrdinal_2647(io.ZeroBuf<const void*>(0U), static_cast<std::uint32_t>('A'), static_cast<std::uint32_t>('A'), static_cast<std::uint32_t>('A'), static_cast<std::uint32_t>('A')), 0ULL, "Ordinal_2647[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2647(io.SizedBuf<const void*>(0U, 32U), static_cast<std::uint32_t>('A'), static_cast<std::uint32_t>('A'), static_cast<std::uint32_t>('A'), static_cast<std::uint32_t>('A')), 0ULL, "Ordinal_2647[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2648(io.ZeroBuf<const void*>(0U)), 1ULL, "Ordinal_2648[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2648(io.SizedBuf<const void*>(0U, 32U)), 1ULL, "Ordinal_2648[calib_typed_sized32]");
    CbNt::Testing::ExpectBoolFlag(U32::InvokeOrdinal_2649(msgWin.Get()), "Ordinal_2649[live_hwnd]");
    ExpectValEq(U32::InvokeOrdinal_2649(nullptr), 0ULL, "Ordinal_2649[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2650(io.ZeroBuf<const void*>(0U), 256U, 0U, io.ZeroBuf<void*>(3U)), 0ULL, "Ordinal_2650[calib_typed_alpha_cap256]");
    ExpectValEq(U32::InvokeOrdinal_2650(io.ZeroBuf<const void*>(0U), static_cast<std::uintptr_t>(16ULL), 0U, io.ZeroBuf<void*>(3U)), 0ULL, "Ordinal_2650[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2651(static_cast<std::uint16_t>(0), io.ZeroBuf<const void*>(1U)), 0ULL, "Ordinal_2651[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2651(static_cast<std::uint16_t>(0), io.SizedBuf<const void*>(1U, 32U)), 0ULL, "Ordinal_2651[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2652(static_cast<std::uintptr_t>('A'), io.ZeroBuf<void*>(1U)), 0ULL, "Ordinal_2652[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2652(static_cast<std::uintptr_t>('A'), io.SizedBuf<void*>(1U, 32U)), 0ULL, "Ordinal_2652[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2653(0U, io.ZeroBuf<void*>(1U)), 0ULL, "Ordinal_2653[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2653(0U, io.SizedBuf<void*>(1U, 32U)), 0ULL, "Ordinal_2653[calib_typed_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2656(msgWin.Get(), 0U), 1ULL, "Ordinal_2656[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2656(nullptr, 0U), 0ULL, "Ordinal_2656[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2658(MakeInvalid<void*>(kInvalidHandleBits), io.SizedBuf<const void*>(1U, 64U)), 0ULL, "Ordinal_2658[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2658(MakeInvalid<void*>(kInvalidHandleBits), io.SizedBuf<const void*>(1U, 32U)), 0ULL, "Ordinal_2658[calib_inv_h_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2661(msgWin.Get(), 0U), 0ULL, "Ordinal_2661[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2661(nullptr, 0U), 0ULL, "Ordinal_2661[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2703(msgWin.Get()), 0ULL, "Ordinal_2703[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2703(nullptr), 0ULL, "Ordinal_2703[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2704(msgWin.Get(), 0U), 0ULL, "Ordinal_2704[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2704(nullptr, 0U), 0ULL, "Ordinal_2704[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2705(msgWin.Get()), 0ULL, "Ordinal_2705[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2705(nullptr), 0ULL, "Ordinal_2705[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2706(msgWin.Get()), 0ULL, "Ordinal_2706[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2706(nullptr), 0ULL, "Ordinal_2706[null_zero]");
    ExpectPtrNonNull(U32::InvokeOrdinal_2707(msgWin.Get()), "Ordinal_2707[size_query_zero_buf]");
    ExpectPtrNull(U32::InvokeOrdinal_2707(nullptr), "Ordinal_2707[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2709(msgWin.Get(), 0), 0ULL, "Ordinal_2709[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2709(nullptr, 0), 0ULL, "Ordinal_2709[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2710(msgWin.Get()), 0ULL, "Ordinal_2710[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2710(nullptr), 0ULL, "Ordinal_2710[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2715(kInvalidHwnd, io.SizedBuf<void*>(1U, 64U)), 0ULL, "Ordinal_2715[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2715(kInvalidHwnd, io.SizedBuf<void*>(1U, 32U)), 0ULL, "Ordinal_2715[calib_inv_h_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2716(kInvalidHwnd, io.SizedBuf<void*>(1U, 64U)), 0ULL, "Ordinal_2716[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2716(kInvalidHwnd, io.SizedBuf<void*>(1U, 32U)), 0ULL, "Ordinal_2716[calib_inv_h_sized32]");
}

// Group 6: Ordinal_2805 .. DdeCreateStringHandleW
TEST(Func_Raii_User32_PointerOrdinalsAndParity, Group06_Ordinal_2805)
{
    ScopedIoBuffers io;
    const HWND kInvalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(kInvalidHwndBits));
    Fix::ScopedMessageWindow msgWin(L"CbntU32G06");
    ASSERT_TRUE(msgWin.Valid());
    Fix::ScopedMenu menu;
    ASSERT_TRUE(menu.Valid());
    const HMODULE hMod = ::GetModuleHandleW(L"ntdll.dll");
    ASSERT_NE(hMod, nullptr);
    ExpectValEq(U32::InvokeOrdinal_2805(kInvalidHwnd, 256U, io.SizedBuf<const void*>(2U, 64U)), 0ULL, "Ordinal_2805[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2805(kInvalidHwnd, static_cast<std::uint32_t>(16ULL), io.SizedBuf<const void*>(2U, 32U)), 0ULL, "Ordinal_2805[calib_inv_h_sized32]");
    ExpectValEq(U32::InvokeOrdinal_2809(static_cast<std::uintptr_t>('7')), 0ULL, "Ordinal_2809[calib_scalar_ch_7]");
    ExpectValEq(U32::InvokeOrdinal_2809(static_cast<std::uintptr_t>('A')), 0ULL, "Ordinal_2809[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeAddClipboardFormatListener(nullptr), 0ULL, "AddClipboardFormatListener[null_zero]");
    ExpectValEq(U32::InvokeAddClipboardFormatListener(kInvalidHwnd), 0ULL, "AddClipboardFormatListener[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeAllowSetForegroundWindow(0U), 0ULL, "AllowSetForegroundWindow[null_zero]");
    ExpectValEq(U32::InvokeAllowSetForegroundWindow(1U), 0ULL, "AllowSetForegroundWindow[null_ptr_flag1]");
    ExpectValEq(U32::InvokeAreDpiAwarenessContextsEqual(MakeInvalid<DPI_AWARENESS_CONTEXT>(kInvalidHandleBits), nullptr), 0ULL, "AreDpiAwarenessContextsEqual[calib_InvalidHandle]");
    ExpectValEq(U32::InvokeAreDpiAwarenessContextsEqual(MakeInvalid<DPI_AWARENESS_CONTEXT>(kInvalidHandleBits), MakeInvalid<DPI_AWARENESS_CONTEXT>(kInvalidHandleBits)), 0ULL, "AreDpiAwarenessContextsEqual[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeAttachThreadInput(1U, 1U, 1), 0ULL, "AttachThreadInput[alt_flags_1]");
    ExpectValEq(U32::InvokeAttachThreadInput(kInvalidFlags, kInvalidFlags, -1), 0ULL, "AttachThreadInput[alt_flags_invalid]");
    ExpectValEq(U32::InvokeCallMsgFilter(io.ZeroBuf<void*>(0U), 1), 0ULL, "CallMsgFilter[alt_flags_1]");
    ExpectValEq(U32::InvokeCallMsgFilter(io.ZeroBuf<void*>(0U), 0), 0ULL, "CallMsgFilter[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeCallMsgFilterA(io.ZeroBuf<MSG*>(0U), 1), 0ULL, "CallMsgFilterA[alt_flags_1]");
    ExpectValEq(U32::InvokeCallMsgFilterA(io.ZeroBuf<MSG*>(0U), 0), 0ULL, "CallMsgFilterA[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeCallMsgFilterW(io.ZeroBuf<MSG*>(0U), 1), 0ULL, "CallMsgFilterW[alt_flags_1]");
    ExpectValEq(U32::InvokeCallMsgFilterW(io.ZeroBuf<MSG*>(0U), 0), 0ULL, "CallMsgFilterW[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeCallWindowProcA(nullptr, msgWin.Get(), 0U, 0U, 0), 0ULL, "CallWindowProcA[size_query_zero_buf]");
    ExpectValEq(U32::InvokeCallWindowProcA(nullptr, kInvalidHwnd, 0U, 0U, 0), 0ULL, "CallWindowProcA[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeCallWindowProcW(nullptr, msgWin.Get(), 0U, 0U, 0), 0ULL, "CallWindowProcW[size_query_zero_buf]");
    ExpectValEq(U32::InvokeCallWindowProcW(nullptr, kInvalidHwnd, 0U, 0U, 0), 0ULL, "CallWindowProcW[invalid_handle_scratch]");
    ExpectBoolTrue(U32::InvokeChangeWindowMessageFilter(WM_USER + 0x201U, MSGFLT_ADD), "ChangeWindowMessageFilter[add]");
    ExpectBoolTrue(U32::InvokeChangeWindowMessageFilter(WM_USER + 0x201U, MSGFLT_REMOVE), "ChangeWindowMessageFilter[remove]");
    ExpectValEq(U32::InvokeCheckProcessForClipboardAccess(1U, io.ZeroBuf<std::uint32_t*>(1U)), 0ULL, "CheckProcessForClipboardAccess[alt_flags_1]");
    ExpectValEq(U32::InvokeCheckProcessForClipboardAccess(0U, io.ZeroBuf<std::uint32_t*>(1U)), 0ULL, "CheckProcessForClipboardAccess[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeCliImmSetHotKey(1U, 1U, 1U, BitsAs<HKL>(1ULL)), 0ULL, "CliImmSetHotKey[alt_flags_1]");
    ExpectValEq(U32::InvokeCliImmSetHotKey(kInvalidFlags, kInvalidFlags, kInvalidFlags, MakeInvalid<HKL>(0xFFFFFFFFFFFFFFFFULL)), 0ULL, "CliImmSetHotKey[alt_flags_invalid]");
    ExpectValEq(U32::InvokeCloseGestureInfoHandle(nullptr), 0ULL, "CloseGestureInfoHandle[null_zero]");
    ExpectValEq(U32::InvokeCloseTouchInputHandle(nullptr), 0ULL, "CloseTouchInputHandle[null_zero]");
    ExpectNtIn(U32::InvokeConsoleControl(1U, io.ZeroBuf<void*>(1U), 1U), { static_cast<std::int32_t>(0xC000000DU) }, "ConsoleControl[alt_flags_1]");
    ExpectNtIn(U32::InvokeConsoleControl(0U, io.ZeroBuf<void*>(1U), 0U), { static_cast<std::int32_t>(0xC000000DU) }, "ConsoleControl[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeCopyAcceleratorTableA(nullptr, nullptr, 0), 0ULL, "CopyAcceleratorTableA[null_zero]");
    ExpectValEq(U32::InvokeCopyAcceleratorTableA(MakeInvalid<HACCEL>(kInvalidHwndBits), io.ZeroBuf<ACCEL*>(1U), 0), 0ULL, "CopyAcceleratorTableA[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeCopyAcceleratorTableW(nullptr, nullptr, 0), 0ULL, "CopyAcceleratorTableW[null_zero]");
    ExpectValEq(U32::InvokeCopyAcceleratorTableW(MakeInvalid<HACCEL>(kInvalidHwndBits), io.ZeroBuf<ACCEL*>(1U), 0), 0ULL, "CopyAcceleratorTableW[calib_invalid_handle_scratch]");
    ExpectPtrNull(U32::InvokeCopyIcon(BitsAs<HICON>(1ULL)), "CopyIcon[alt_flags_1]");
    ExpectPtrNull(U32::InvokeCopyIcon(nullptr), "CopyIcon[null_zero]");
    ExpectPtrNull(U32::InvokeCreateAcceleratorTableA(nullptr, 0), "CreateAcceleratorTableA[null_zero]");
    ExpectPtrNull(U32::InvokeCreateAcceleratorTableW(nullptr, 0), "CreateAcceleratorTableW[null_zero]");
    ExpectPtrNull(U32::InvokeCreateCursor(hMod, 0, 0, 0, 0, nullptr, nullptr), "CreateCursor[size_query_zero_buf]");
    ExpectPtrNull(U32::InvokeCreateCursor(nullptr, 0, 0, 0, 0, nullptr, nullptr), "CreateCursor[null_zero]");
    ExpectValEq(U32::InvokeCreateDCompositionHwndTarget(msgWin.Get(), 0U, nullptr), 0ULL, "CreateDCompositionHwndTarget[size_query_zero_buf]");
    ExpectValEq(U32::InvokeCreateDCompositionHwndTarget(nullptr, 0U, nullptr), 0ULL, "CreateDCompositionHwndTarget[null_zero]");
    ExpectPtrNull(U32::InvokeCreateDesktopA(nullptr, nullptr, nullptr, 0U, 0U, nullptr), "CreateDesktopA[null_zero]");
    ExpectPtrNull(U32::InvokeCreateDesktopA(nullptr, nullptr, nullptr, 1U, 1U, nullptr), "CreateDesktopA[null_ptr_flag1]");
    ExpectPtrNull(U32::InvokeCreateDesktopExA(nullptr, nullptr, nullptr, 0U, 0U, nullptr, 0U, nullptr), "CreateDesktopExA[null_zero]");
    ExpectPtrNull(U32::InvokeCreateDesktopExA(nullptr, nullptr, nullptr, 1U, 1U, nullptr, 1U, nullptr), "CreateDesktopExA[null_ptr_flag1]");
    ExpectPtrNull(U32::InvokeCreateDesktopExW(nullptr, nullptr, nullptr, 0U, 0U, nullptr, 0U, nullptr), "CreateDesktopExW[null_zero]");
    ExpectPtrNull(U32::InvokeCreateDesktopExW(nullptr, nullptr, nullptr, 1U, 1U, nullptr, 1U, nullptr), "CreateDesktopExW[null_ptr_flag1]");
    ExpectPtrNull(U32::InvokeCreateDesktopW(nullptr, nullptr, nullptr, 0U, 0U, nullptr), "CreateDesktopW[null_zero]");
    ExpectPtrNull(U32::InvokeCreateDesktopW(nullptr, nullptr, nullptr, 1U, 1U, nullptr), "CreateDesktopW[null_ptr_flag1]");
    ExpectPtrNull(U32::InvokeCreateIcon(hMod, 0, 0, static_cast<std::uint8_t>(0), static_cast<std::uint8_t>(0), nullptr, nullptr), "CreateIcon[size_query_zero_buf]");
    ExpectPtrNull(U32::InvokeCreateIcon(nullptr, 0, 0, static_cast<std::uint8_t>(0), static_cast<std::uint8_t>(0), nullptr, nullptr), "CreateIcon[null_zero]");
    ExpectPtrNull(U32::InvokeCreateIconFromResource(nullptr, 0U, 0, 0U), "CreateIconFromResource[null_zero]");
    ExpectPtrNull(U32::InvokeCreateIconFromResourceEx(nullptr, 0U, 0, 0U, 0, 0, 0U), "CreateIconFromResourceEx[null_zero]");
    ExpectPtrNull(U32::InvokeCreateSyntheticPointerDevice(0U, 256U, 0U), "CreateSyntheticPointerDevice[sized_scratch_buf]");
    ExpectPtrNull(U32::InvokeCreateSyntheticPointerDevice(1U, 0U, 1U), "CreateSyntheticPointerDevice[alt_flags_1]");
    ExpectPtrNull(U32::InvokeCreateSyntheticPointerDevice2(nullptr), "CreateSyntheticPointerDevice2[null_zero]");
    ExpectPtrNull(U32::InvokeCreateWindowInBand(0U, kSampleAnsi, kSampleWide, 0U, 0, 0, 0, 0, msgWin.Get(), menu.Get(), hMod, nullptr, 0U), "CreateWindowInBand[size_query_zero_buf]");
    ExpectPtrNull(U32::InvokeCreateWindowInBand(0U, nullptr, nullptr, 0U, 0, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0U), "CreateWindowInBand[null_zero]");
    ExpectPtrNull(U32::InvokeCreateWindowInBandEx(0U, kSampleAnsi, kSampleWide, 0U, 0, 0, 0, 0, msgWin.Get(), menu.Get(), hMod, nullptr, 0U, 0U), "CreateWindowInBandEx[size_query_zero_buf]");
    ExpectPtrNull(U32::InvokeCreateWindowInBandEx(0U, nullptr, nullptr, 0U, 0, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0U, 0U), "CreateWindowInBandEx[null_zero]");
    ExpectValEq(U32::InvokeDdeAbandonTransaction(1U, BitsAs<HCONV>(1ULL), 1U), 0ULL, "DdeAbandonTransaction[alt_flags_1]");
    ExpectValEq(U32::InvokeDdeAbandonTransaction(kInvalidFlags, MakeInvalid<HCONV>(0xFFFFFFFFFFFFFFFFULL), kInvalidFlags), 0ULL, "DdeAbandonTransaction[alt_flags_invalid]");
    ExpectPtrNull(U32::InvokeDdeAccessData(nullptr, io.OutSlot<std::uint32_t*>(1U, 256ULL)), "DdeAccessData[sized_scratch_buf]");
    ExpectPtrNull(U32::InvokeDdeAccessData(nullptr, io.OutSlot<std::uint32_t*>(1U, 0ULL)), "DdeAccessData[invalid_handle_scratch]");
    ExpectPtrNull(U32::InvokeDdeAddData(nullptr, io.ZeroBuf<std::uint8_t*>(1U), 256U, 256U), "DdeAddData[sized_scratch_buf]");
    ExpectPtrNull(U32::InvokeDdeAddData(nullptr, io.ZeroBuf<std::uint8_t*>(1U), 0U, 0U), "DdeAddData[invalid_handle_scratch]");
    ExpectPtrNull(U32::InvokeDdeClientTransaction(io.ZeroBuf<std::uint8_t*>(0U), 256U, nullptr, nullptr, 0U, 0U, 0U, io.ZeroBuf<std::uint32_t*>(7U)), "DdeClientTransaction[sized_scratch_buf]");
    ExpectPtrNull(U32::InvokeDdeClientTransaction(io.ZeroBuf<std::uint8_t*>(0U), 0U, nullptr, nullptr, 0U, 0U, 0U, io.ZeroBuf<std::uint32_t*>(7U)), "DdeClientTransaction[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDdeCmpStringHandles(BitsAs<HSZ>(1ULL), BitsAs<HSZ>(1ULL)), 0ULL, "DdeCmpStringHandles[alt_flags_1]");
    ExpectValEq(U32::InvokeDdeCmpStringHandles(MakeInvalid<HSZ>(0xFFFFFFFFFFFFFFFFULL), MakeInvalid<HSZ>(0xFFFFFFFFFFFFFFFFULL)), 0ULL, "DdeCmpStringHandles[alt_flags_invalid]");
    ExpectPtrNull(U32::InvokeDdeConnect(0U, nullptr, nullptr, io.SizedBuf<const CONVCONTEXT*>(3U, 256U)), "DdeConnect[sized_scratch_buf]");
    ExpectPtrNull(U32::InvokeDdeConnect(0U, nullptr, nullptr, io.ZeroBuf<const CONVCONTEXT*>(3U)), "DdeConnect[invalid_handle_scratch]");
    ExpectPtrNull(U32::InvokeDdeConnectList(0U, nullptr, nullptr, nullptr, io.SizedBuf<const CONVCONTEXT*>(4U, 256U)), "DdeConnectList[sized_scratch_buf]");
    ExpectPtrNull(U32::InvokeDdeConnectList(0U, nullptr, nullptr, nullptr, io.ZeroBuf<const CONVCONTEXT*>(4U)), "DdeConnectList[invalid_handle_scratch]");
    ExpectPtrNull(U32::InvokeDdeCreateDataHandle(0U, nullptr, 0U, 0U, nullptr, 0U, 0U), "DdeCreateDataHandle[null_zero]");
    ExpectPtrNull(U32::InvokeDdeCreateStringHandleA(0U, kSampleAnsi, 0), "DdeCreateStringHandleA[size_query_zero_buf]");
    ExpectPtrNull(U32::InvokeDdeCreateStringHandleA(0U, kEmptyAnsi, 0), "DdeCreateStringHandleA[invalid_handle_scratch]");
    ExpectPtrNull(U32::InvokeDdeCreateStringHandleW(0U, kSampleWide, 0), "DdeCreateStringHandleW[size_query_zero_buf]");
    ExpectPtrNull(U32::InvokeDdeCreateStringHandleW(0U, kEmptyWide, 0), "DdeCreateStringHandleW[invalid_handle_scratch]");
}

// Group 7: DdeDisconnect .. DwmGetRemoteSessionOcclusionState
TEST(Func_Raii_User32_PointerOrdinalsAndParity, Group07_DdeDisconnect)
{
    ScopedIoBuffers io;
    const HWND kInvalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(kInvalidHwndBits));
    Fix::ScopedMessageWindow msgWin(L"CbntU32G07");
    ASSERT_TRUE(msgWin.Valid());
    Fix::ScopedMemoryDc memDc(32, 32);
    ASSERT_TRUE(memDc.Valid());
    Fix::ScopedMenu menu;
    ASSERT_TRUE(menu.Valid());
    ExpectValEq(U32::InvokeDdeDisconnect(nullptr), 0ULL, "DdeDisconnect[null_zero]");
    ExpectValEq(U32::InvokeDdeDisconnect(BitsAs<HCONV>(1ULL)), 0ULL, "DdeDisconnect[null_ptr_flag1]");
    ExpectValEq(U32::InvokeDdeEnableCallback(0U, nullptr, 0U), 0ULL, "DdeEnableCallback[null_zero]");
    ExpectValEq(U32::InvokeDdeEnableCallback(1U, BitsAs<HCONV>(1ULL), 1U), 0ULL, "DdeEnableCallback[null_ptr_flag1]");
    ExpectValEq(U32::InvokeDdeFreeDataHandle(nullptr), 0ULL, "DdeFreeDataHandle[null_zero]");
    ExpectValEq(U32::InvokeDdeFreeDataHandle(BitsAs<HDDEDATA>(1ULL)), 0ULL, "DdeFreeDataHandle[null_ptr_flag1]");
    ExpectValEq(U32::InvokeDdeGetData(nullptr, io.ZeroBuf<std::uint8_t*>(1U), 256U, 256U), 0ULL, "DdeGetData[sized_scratch_buf]");
    ExpectValEq(U32::InvokeDdeGetData(nullptr, io.ZeroBuf<std::uint8_t*>(1U), 0U, 0U), 0ULL, "DdeGetData[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDdeGetLastError(1U), 0x4006ULL, "DdeGetLastError[alt_flags_1]");
    ExpectValEq(U32::InvokeDdeGetLastError(kInvalidFlags), 0x4006ULL, "DdeGetLastError[alt_flags_invalid]");
    ExpectValEq(U32::InvokeDdeGetQualityOfService(1U, 1U, 1U), 1ULL, "DdeGetQualityOfService[alt_flags_1]");
    ExpectValEq(U32::InvokeDdeGetQualityOfService(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 1ULL, "DdeGetQualityOfService[alt_flags_invalid]");
    ExpectValEq(U32::InvokeDdeImpersonateClient(BitsAs<HCONV>(1ULL)), 0ULL, "DdeImpersonateClient[alt_flags_1]");
    ExpectValEq(U32::InvokeDdeImpersonateClient(MakeInvalid<HCONV>(0xFFFFFFFFFFFFFFFFULL)), 0ULL, "DdeImpersonateClient[alt_flags_invalid]");
    ExpectValEq(U32::InvokeDdeInitializeA(io.ZeroBuf<std::uint32_t*>(0U), nullptr, 1U, 1U), 0x4006ULL, "DdeInitializeA[alt_flags_1]");
    ExpectValEq(U32::InvokeDdeInitializeA(io.ZeroBuf<std::uint32_t*>(0U), nullptr, kInvalidFlags, kInvalidFlags), 0x4006ULL, "DdeInitializeA[alt_flags_invalid]");
    ExpectValEq(U32::InvokeDdeInitializeW(io.ZeroBuf<std::uint32_t*>(0U), nullptr, 1U, 1U), 0x4006ULL, "DdeInitializeW[alt_flags_1]");
    ExpectValEq(U32::InvokeDdeInitializeW(io.ZeroBuf<std::uint32_t*>(0U), nullptr, kInvalidFlags, kInvalidFlags), 0x4006ULL, "DdeInitializeW[alt_flags_invalid]");
    ExpectValEq(U32::InvokeDdeKeepStringHandle(1U, BitsAs<HSZ>(1ULL)), 0ULL, "DdeKeepStringHandle[alt_flags_1]");
    ExpectValEq(U32::InvokeDdeKeepStringHandle(kInvalidFlags, MakeInvalid<HSZ>(0xFFFFFFFFFFFFFFFFULL)), 0ULL, "DdeKeepStringHandle[alt_flags_invalid]");
    ExpectPtrNull(U32::InvokeDdeNameService(1U, BitsAs<HSZ>(1ULL), BitsAs<HSZ>(1ULL), 1U), "DdeNameService[alt_flags_1]");
    ExpectPtrNull(U32::InvokeDdeNameService(kInvalidFlags, MakeInvalid<HSZ>(0xFFFFFFFFFFFFFFFFULL), MakeInvalid<HSZ>(0xFFFFFFFFFFFFFFFFULL), kInvalidFlags), "DdeNameService[alt_flags_invalid]");
    ExpectValEq(U32::InvokeDdePostAdvise(1U, BitsAs<HSZ>(1ULL), BitsAs<HSZ>(1ULL)), 0ULL, "DdePostAdvise[alt_flags_1]");
    ExpectValEq(U32::InvokeDdePostAdvise(kInvalidFlags, MakeInvalid<HSZ>(0xFFFFFFFFFFFFFFFFULL), MakeInvalid<HSZ>(0xFFFFFFFFFFFFFFFFULL)), 0ULL, "DdePostAdvise[alt_flags_invalid]");
    ExpectValEq(U32::InvokeDdeQueryConvInfo(nullptr, 0U, io.SizedBuf<const void*>(2U, 256U)), 0ULL, "DdeQueryConvInfo[sized_scratch_buf]");
    ExpectValEq(U32::InvokeDdeQueryConvInfo(nullptr, 0U, io.ZeroBuf<const void*>(2U)), 0ULL, "DdeQueryConvInfo[invalid_handle_scratch]");
    ExpectPtrNull(U32::InvokeDdeQueryNextServer(BitsAs<HCONVLIST>(1ULL), BitsAs<HCONV>(1ULL)), "DdeQueryNextServer[alt_flags_1]");
    ExpectPtrNull(U32::InvokeDdeQueryNextServer(MakeInvalid<HCONVLIST>(0xFFFFFFFFFFFFFFFFULL), MakeInvalid<HCONV>(0xFFFFFFFFFFFFFFFFULL)), "DdeQueryNextServer[alt_flags_invalid]");
    ExpectValEq(U32::InvokeDdeQueryStringA(0U, nullptr, io.ZeroBuf<char*>(2U), 256U, 0), 0ULL, "DdeQueryStringA[sized_scratch_buf]");
    ExpectValEq(U32::InvokeDdeQueryStringA(0U, nullptr, io.ZeroBuf<char*>(2U), 0U, 0), 0ULL, "DdeQueryStringA[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDdeQueryStringW(0U, nullptr, io.ZeroBuf<wchar_t*>(2U), 256U, 0), 0ULL, "DdeQueryStringW[sized_scratch_buf]");
    ExpectValEq(U32::InvokeDdeQueryStringW(0U, nullptr, io.ZeroBuf<wchar_t*>(2U), 0U, 0), 0ULL, "DdeQueryStringW[invalid_handle_scratch]");
    ExpectPtrNull(U32::InvokeDdeReconnect(BitsAs<HCONV>(1ULL)), "DdeReconnect[alt_flags_1]");
    ExpectPtrNull(U32::InvokeDdeReconnect(MakeInvalid<HCONV>(0xFFFFFFFFFFFFFFFFULL)), "DdeReconnect[alt_flags_invalid]");
    ExpectValEq(U32::InvokeDdeSetUserHandle(BitsAs<HCONV>(1ULL), 1U, 1U), 0ULL, "DdeSetUserHandle[alt_flags_1]");
    ExpectValEq(U32::InvokeDdeSetUserHandle(MakeInvalid<HCONV>(0xFFFFFFFFFFFFFFFFULL), kInvalidFlags, static_cast<std::uintptr_t>(-1)), 0ULL, "DdeSetUserHandle[alt_flags_invalid]");
    ExpectValEq(U32::InvokeDdeUnaccessData(BitsAs<HDDEDATA>(1ULL)), 0ULL, "DdeUnaccessData[alt_flags_1]");
    ExpectValEq(U32::InvokeDdeUnaccessData(MakeInvalid<HDDEDATA>(0xFFFFFFFFFFFFFFFFULL)), 0ULL, "DdeUnaccessData[alt_flags_invalid]");
    ExpectValEq(U32::InvokeDefDlgProcA(msgWin.Get(), 0U, 0U, 0), 0ULL, "DefDlgProcA[size_query_zero_buf]");
    ExpectValEq(U32::InvokeDefDlgProcA(kInvalidHwnd, 0U, 0U, 0), 0ULL, "DefDlgProcA[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDefDlgProcW(msgWin.Get(), 0U, 0U, 0), 0ULL, "DefDlgProcW[size_query_zero_buf]");
    ExpectValEq(U32::InvokeDefDlgProcW(kInvalidHwnd, 0U, 0U, 0), 0ULL, "DefDlgProcW[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDefMDIChildProcA(msgWin.Get(), 0U, 0U, 0), 0ULL, "DefMDIChildProcA[size_query_zero_buf]");
    ExpectValEq(U32::InvokeDefMDIChildProcA(kInvalidHwnd, 0U, 0U, 0), 0ULL, "DefMDIChildProcA[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDefMDIChildProcW(msgWin.Get(), 0U, 0U, 0), 0ULL, "DefMDIChildProcW[size_query_zero_buf]");
    ExpectValEq(U32::InvokeDefMDIChildProcW(kInvalidHwnd, 0U, 0U, 0), 0ULL, "DefMDIChildProcW[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDefWindowProcA(msgWin.Get(), 0U, 0U, 0), 0ULL, "DefWindowProcA[size_query_zero_buf]");
    ExpectValEq(U32::InvokeDefWindowProcA(kInvalidHwnd, 0U, 0U, 0), 0ULL, "DefWindowProcA[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDefWindowProcW(msgWin.Get(), 0U, 0U, 0), 0ULL, "DefWindowProcW[size_query_zero_buf]");
    ExpectValEq(U32::InvokeDefWindowProcW(kInvalidHwnd, 0U, 0U, 0), 0ULL, "DefWindowProcW[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDeferWindowPos(static_cast<HDWP>(0), nullptr, nullptr, 0, 0, 0, 0, 0U), 0ULL, "DeferWindowPos[null_zero]");
    ExpectValEq(U32::InvokeDeferWindowPos(MakeInvalid<HDWP>(kInvalidHwndBits), kInvalidHwnd, kInvalidHwnd, 0, 0, 0, 0, 0U), 0ULL, "DeferWindowPos[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDeferWindowPosAndBand(1U, 1U, 1U, 1U, 1, 1, 1, 1, 1), 0ULL, "DeferWindowPosAndBand[alt_flags_1]");
    ExpectValEq(U32::InvokeDeferWindowPosAndBand(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1, -1, -1, -1, -1), 0ULL, "DeferWindowPosAndBand[alt_flags_invalid]");
    ExpectValEq(U32::InvokeDelegateInput(0U, 0U, 0U, msgWin.Get(), 0U, 0U), 0ULL, "DelegateInput[size_query_zero_buf]");
    ExpectValEq(U32::InvokeDelegateInput(0U, 0U, 0U, kInvalidHwnd, 0U, 0U), 0ULL, "DelegateInput[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDestroyCaret(), 0ULL, "DestroyCaret[zero_arg_idempotent]");
    ExpectVoidOk(U32::InvokeDestroySyntheticPointerDevice(nullptr), "DestroySyntheticPointerDevice[null_zero]");
    ExpectValEq(U32::InvokeDrawCaptionTempA(0U, memDc.Dc(), 0U, 0U, 0U, kSampleAnsi, 0), 0ULL, "DrawCaptionTempA[size_query_zero_buf]");
    ExpectValEq(U32::InvokeDrawCaptionTempA(0U, MakeInvalid<HDC>(kInvalidHandleBits), 0U, 0U, 0U, kEmptyAnsi, 0), 0ULL, "DrawCaptionTempA[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDrawCaptionTempW(0U, memDc.Dc(), 0U, 0U, 0U, nullptr, 0), 0ULL, "DrawCaptionTempW[size_query_zero_buf]");
    ExpectValEq(U32::InvokeDrawCaptionTempW(0U, MakeInvalid<HDC>(kInvalidHandleBits), 0U, 0U, 0U, io.ZeroBuf<wchar_t*>(5U), 0), 0ULL, "DrawCaptionTempW[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDrawEdge(MakeInvalid<HDC>(kInvalidHwndBits), io.SizedBuf<RECT*>(1U, 64U), 0U, 0U), 1ULL, "DrawEdge[calib_inv_h_scratch]");
    ExpectValEq(U32::InvokeDrawEdge(MakeInvalid<HDC>(kInvalidHwndBits), io.SizedBuf<RECT*>(1U, 32U), 0U, 0U), 1ULL, "DrawEdge[calib_inv_h_sized32]");
    ExpectValEq(U32::InvokeDrawFocusRect(memDc.Dc(), io.SizedBuf<const RECT*>(1U, 256U)), 0ULL, "DrawFocusRect[sized_scratch_buf]");
    ExpectValEq(U32::InvokeDrawFocusRect(MakeInvalid<HDC>(kInvalidHandleBits), io.ZeroBuf<const RECT*>(1U)), 0ULL, "DrawFocusRect[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDrawFrame(memDc.Dc(), io.ZeroBuf<void*>(1U), 0, 0), 1ULL, "DrawFrame[sized_scratch_buf]");
    ExpectValEq(U32::InvokeDrawFrame(MakeInvalid<HDC>(kInvalidHandleBits), io.ZeroBuf<void*>(1U), 1, 1), 1ULL, "DrawFrame[alt_flags_1]");
    ExpectValEq(U32::InvokeDrawFrameControl(memDc.Dc(), io.ZeroBuf<RECT*>(1U), 0U, 0U), 0ULL, "DrawFrameControl[sized_scratch_buf]");
    ExpectValEq(U32::InvokeDrawFrameControl(MakeInvalid<HDC>(kInvalidHandleBits), io.ZeroBuf<RECT*>(1U), 1U, 1U), 0ULL, "DrawFrameControl[alt_flags_1]");
    ExpectValEq(U32::InvokeDrawIcon(memDc.Dc(), 0, 0, nullptr), 0ULL, "DrawIcon[size_query_zero_buf]");
    ExpectValEq(U32::InvokeDrawIcon(MakeInvalid<HDC>(kInvalidHandleBits), 0, 0, nullptr), 0ULL, "DrawIcon[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDrawIconEx(memDc.Dc(), 0, 0, nullptr, 0, 0, 0U, nullptr, 0U), 0ULL, "DrawIconEx[size_query_zero_buf]");
    ExpectValEq(U32::InvokeDrawIconEx(MakeInvalid<HDC>(kInvalidHandleBits), 0, 0, nullptr, 0, 0, 0U, nullptr, 0U), 0ULL, "DrawIconEx[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDrawMenuBarTemp(msgWin.Get(), memDc.Dc(), nullptr, menu.Get(), nullptr), 0ULL, "DrawMenuBarTemp[size_query_zero_buf]");
    ExpectValIn(U32::InvokeDrawMenuBarTemp(kInvalidHwnd, MakeInvalid<HDC>(kInvalidHandleBits), io.ZeroBuf<void*>(2U), MakeInvalid<HMENU>(kInvalidHandleBits), nullptr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "DrawMenuBarTemp[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDrawStateA(memDc.Dc(), nullptr, nullptr, 0, 0U, 0, 0, 0, 0, 0U), 1ULL, "DrawStateA[size_query_zero_buf]");
    ExpectValEq(U32::InvokeDrawStateA(MakeInvalid<HDC>(kInvalidHandleBits), nullptr, nullptr, 0, 0U, 0, 0, 0, 0, 0U), 1ULL, "DrawStateA[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDrawStateW(memDc.Dc(), nullptr, nullptr, 0, 0U, 0, 0, 0, 0, 0U), 1ULL, "DrawStateW[size_query_zero_buf]");
    ExpectValEq(U32::InvokeDrawStateW(MakeInvalid<HDC>(kInvalidHandleBits), nullptr, nullptr, 0, 0U, 0, 0, 0, 0, 0U), 1ULL, "DrawStateW[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDwmGetDxRgn(1U, 1U, 1U), 0ULL, "DwmGetDxRgn[alt_flags_1]");
    ExpectValEq(U32::InvokeDwmGetDxRgn(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "DwmGetDxRgn[alt_flags_invalid]");
    ExpectValEq(U32::InvokeDwmGetDxSharedSurface(1U, io.ZeroBuf<std::uint64_t*>(1U), io.ZeroBuf<std::uint64_t*>(2U), io.ZeroBuf<std::uint32_t*>(3U), io.ZeroBuf<std::uint32_t*>(4U), io.ZeroBuf<std::uint64_t*>(5U)), 0ULL, "DwmGetDxSharedSurface[alt_flags_1]");
    ExpectValEq(U32::InvokeDwmGetDxSharedSurface(0U, io.ZeroBuf<std::uint64_t*>(1U), io.ZeroBuf<std::uint64_t*>(2U), io.ZeroBuf<std::uint32_t*>(3U), io.ZeroBuf<std::uint32_t*>(4U), io.ZeroBuf<std::uint64_t*>(5U)), 0ULL, "DwmGetDxSharedSurface[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDwmGetRemoteSessionOcclusionEvent(), 0ULL, "DwmGetRemoteSessionOcclusionEvent[zero_arg_idempotent]");
    ExpectValEq(U32::InvokeDwmGetRemoteSessionOcclusionState(), 0ULL, "DwmGetRemoteSessionOcclusionState[zero_arg_idempotent]");
}

// Group 8: DwmKernelStartup .. GetFocus
TEST(Func_Raii_User32_PointerOrdinalsAndParity, Group08_DwmKernelStartup)
{
    ScopedIoBuffers io;
    const HWND kInvalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(kInvalidHwndBits));
    Fix::ScopedMessageWindow msgWin(L"CbntU32G08");
    ASSERT_TRUE(msgWin.Valid());
    Fix::ScopedMemoryDc memDc(32, 32);
    ASSERT_TRUE(memDc.Valid());
    ExpectValEq(U32::InvokeDwmKernelStartup(), 0ULL, "DwmKernelStartup[zero_arg_idempotent]");
    ExpectValEq(U32::InvokeDwmLockScreenUpdates(0U), 0ULL, "DwmLockScreenUpdates[null_zero]");
    ExpectValEq(U32::InvokeDwmLockScreenUpdates(1U), 0ULL, "DwmLockScreenUpdates[null_ptr_flag1]");
    ExpectValEq(U32::InvokeDwmValidateWindow(msgWin.Get(), 0U), 0ULL, "DwmValidateWindow[size_query_zero_buf]");
    ExpectValEq(U32::InvokeDwmValidateWindow(kInvalidHwnd, 0U), 0ULL, "DwmValidateWindow[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeDwmWindowNotificationsEnabled(0), 0ULL, "DwmWindowNotificationsEnabled[null_zero]");
    ExpectValEq(U32::InvokeDwmWindowNotificationsEnabled(1), 0ULL, "DwmWindowNotificationsEnabled[null_ptr_flag1]");
    ExpectValEq(U32::InvokeEnableSessionForMMCSS(0U), 0ULL, "EnableSessionForMMCSS[null_zero]");
    ExpectValEq(U32::InvokeEnableSessionForMMCSS(1U), 0ULL, "EnableSessionForMMCSS[null_ptr_flag1]");
    ExpectValEq(U32::InvokeEndDeferWindowPos(BitsAs<HDWP>(1ULL)), 0ULL, "EndDeferWindowPos[alt_flags_1]");
    ExpectValEq(U32::InvokeEndDeferWindowPos(nullptr), 0ULL, "EndDeferWindowPos[null_zero]");
    ExpectValEq(U32::InvokeEndDeferWindowPosEx(1U, 1U), 0ULL, "EndDeferWindowPosEx[alt_flags_1]");
    ExpectValEq(U32::InvokeEndDeferWindowPosEx(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "EndDeferWindowPosEx[alt_flags_invalid]");
    ExpectValEq(U32::InvokeEndMenu(), 1ULL, "EndMenu[zero_arg_idempotent]");
    ExpectValEq(U32::InvokeEndTask(nullptr, 0, 0), 0ULL, "EndTask[null_zero]");
    ExpectValEq(U32::InvokeEndTask(nullptr, 1, 1), 0ULL, "EndTask[null_ptr_flag1]");
    ExpectValEq(U32::InvokeEnumChildWindows(msgWin.Get(), nullptr, 0), 0ULL, "EnumChildWindows[size_query_zero_buf]");
    ExpectValEq(U32::InvokeEnumChildWindows(kInvalidHwnd, nullptr, 1), 0ULL, "EnumChildWindows[alt_flags_1]");
    ExpectValEq(U32::InvokeEnumDesktopWindows(BitsAs<HDESK>(1ULL), nullptr, 1), 0ULL, "EnumDesktopWindows[alt_flags_1]");
    ExpectValEq(U32::InvokeEnumDesktopWindows(MakeInvalid<HDESK>(0xFFFFFFFFFFFFFFFFULL), nullptr, static_cast<std::intptr_t>(-1)), 0ULL, "EnumDesktopWindows[alt_flags_invalid]");
    ExpectValEq(U32::InvokeEnumDesktopsA(BitsAs<HWINSTA>(1ULL), nullptr, 1), 0ULL, "EnumDesktopsA[alt_flags_1]");
    ExpectValEq(U32::InvokeEnumDesktopsA(MakeInvalid<HWINSTA>(0xFFFFFFFFFFFFFFFFULL), nullptr, static_cast<std::intptr_t>(-1)), 0ULL, "EnumDesktopsA[alt_flags_invalid]");
    ExpectValEq(U32::InvokeEnumDesktopsW(BitsAs<HWINSTA>(1ULL), nullptr, 1), 0ULL, "EnumDesktopsW[alt_flags_1]");
    ExpectValEq(U32::InvokeEnumDesktopsW(MakeInvalid<HWINSTA>(0xFFFFFFFFFFFFFFFFULL), nullptr, static_cast<std::intptr_t>(-1)), 0ULL, "EnumDesktopsW[alt_flags_invalid]");
    ExpectValEq(U32::InvokeEnumDisplayDevicesA(kAlphaAnsi, 0U, io.ZeroBuf<DISPLAY_DEVICEA*>(2U), 0U), 0ULL, "EnumDisplayDevicesA[sized_scratch_buf]");
    ExpectValEq(U32::InvokeEnumDisplayDevicesA(kEmptyAnsi, 1U, io.ZeroBuf<DISPLAY_DEVICEA*>(2U), 1U), 0ULL, "EnumDisplayDevicesA[alt_flags_1]");
    ExpectValEq(U32::InvokeEnumDisplayDevicesW(kAlphaWide, 0U, io.ZeroBuf<DISPLAY_DEVICEW*>(2U), 0U), 0ULL, "EnumDisplayDevicesW[sized_scratch_buf]");
    ExpectValEq(U32::InvokeEnumDisplayDevicesW(kEmptyWide, 1U, io.ZeroBuf<DISPLAY_DEVICEW*>(2U), 1U), 0ULL, "EnumDisplayDevicesW[alt_flags_1]");
    ExpectValEq(U32::InvokeEnumDisplayMonitors(memDc.Dc(), nullptr, nullptr, 0), 0ULL, "EnumDisplayMonitors[size_query_zero_buf]");
    ExpectValEq(U32::InvokeEnumDisplayMonitors(memDc.Dc(), io.SizedBuf<const RECT*>(1U, 256U), io.ZeroBuf<void*>(2U), 0), 0ULL, "EnumDisplayMonitors[sized_scratch_buf]");
    ExpectValEq(U32::InvokeEnumDisplaySettingsA(kAlphaAnsi, 0U, io.ZeroBuf<void*>(2U)), 0ULL, "EnumDisplaySettingsA[sized_scratch_buf]");
    ExpectValEq(U32::InvokeEnumDisplaySettingsA(kEmptyAnsi, 1U, io.ZeroBuf<void*>(2U)), 0ULL, "EnumDisplaySettingsA[alt_flags_1]");
    ExpectValEq(U32::InvokeEnumDisplaySettingsExA(kAlphaAnsi, 0U, io.ZeroBuf<DEVMODEA*>(2U), 0U), 0ULL, "EnumDisplaySettingsExA[sized_scratch_buf]");
    ExpectValEq(U32::InvokeEnumDisplaySettingsExA(kEmptyAnsi, 1U, io.ZeroBuf<DEVMODEA*>(2U), 1U), 0ULL, "EnumDisplaySettingsExA[alt_flags_1]");
    ExpectValEq(U32::InvokeEnumDisplaySettingsExW(kAlphaWide, 0U, io.ZeroBuf<DEVMODEW*>(2U), 0U), 0ULL, "EnumDisplaySettingsExW[sized_scratch_buf]");
    ExpectValEq(U32::InvokeEnumDisplaySettingsExW(kEmptyWide, 1U, io.ZeroBuf<DEVMODEW*>(2U), 1U), 0ULL, "EnumDisplaySettingsExW[alt_flags_1]");
    ExpectValEq(U32::InvokeEnumDisplaySettingsW(kAlphaWide, 0U, io.ZeroBuf<DEVMODEW*>(2U)), 0ULL, "EnumDisplaySettingsW[sized_scratch_buf]");
    ExpectValEq(U32::InvokeEnumDisplaySettingsW(kEmptyWide, 1U, io.ZeroBuf<DEVMODEW*>(2U)), 0ULL, "EnumDisplaySettingsW[alt_flags_1]");
    ExpectValEq(U32::InvokeEnumPropsA(msgWin.Get(), nullptr), -1, "EnumPropsA[size_query_zero_buf]");
    ExpectValEq(U32::InvokeEnumPropsA(kInvalidHwnd, nullptr), -1, "EnumPropsA[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeEnumPropsExA(msgWin.Get(), nullptr, 0), -1, "EnumPropsExA[size_query_zero_buf]");
    ExpectValEq(U32::InvokeEnumPropsExA(kInvalidHwnd, nullptr, 0), -1, "EnumPropsExA[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeEnumPropsExW(msgWin.Get(), nullptr, 0), -1, "EnumPropsExW[size_query_zero_buf]");
    ExpectValEq(U32::InvokeEnumPropsExW(kInvalidHwnd, nullptr, 0), -1, "EnumPropsExW[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeEnumPropsW(msgWin.Get(), nullptr), -1, "EnumPropsW[size_query_zero_buf]");
    ExpectValEq(U32::InvokeEnumPropsW(kInvalidHwnd, nullptr), -1, "EnumPropsW[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeEnumThreadWindows(1U, nullptr, 1), 1ULL, "EnumThreadWindows[alt_flags_1]");
    ExpectValEq(U32::InvokeEnumThreadWindows(kInvalidFlags, nullptr, static_cast<std::intptr_t>(-1)), 1ULL, "EnumThreadWindows[alt_flags_invalid]");
    ExpectValEq(U32::InvokeEvaluateProximityToPolygon(0U, io.SizedBuf<const POINT*>(1U, 256U), io.SizedBuf<const TOUCH_HIT_TESTING_INPUT*>(2U, 256U), io.ZeroBuf<void*>(3U)), 0ULL, "EvaluateProximityToPolygon[sized_scratch_buf]");
    ExpectValEq(U32::InvokeEvaluateProximityToPolygon(0U, io.ZeroBuf<const POINT*>(1U), io.ZeroBuf<const TOUCH_HIT_TESTING_INPUT*>(2U), io.ZeroBuf<void*>(3U)), 0ULL, "EvaluateProximityToPolygon[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeFillRect(memDc.Dc(), io.SizedBuf<const RECT*>(1U, 256U), nullptr), 1ULL, "FillRect[sized_scratch_buf]");
    ExpectValEq(U32::InvokeFillRect(MakeInvalid<HDC>(kInvalidHandleBits), io.ZeroBuf<const RECT*>(1U), BitsAs<HBRUSH>(1ULL)), 0ULL, "FillRect[alt_flags_1]");
    ExpectPtrNull(U32::InvokeFindWindowA(kSampleAnsi, kSampleAnsi), "FindWindowA[size_query_zero_buf]");
    ExpectPtrNull(U32::InvokeFindWindowA(kEmptyAnsi, kEmptyAnsi), "FindWindowA[invalid_handle_scratch]");
    ExpectPtrNull(U32::InvokeFindWindowW(kSampleWide, kSampleWide), "FindWindowW[size_query_zero_buf]");
    ExpectPtrNull(U32::InvokeFindWindowW(kEmptyWide, kEmptyWide), "FindWindowW[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeFlashWindow(nullptr, 0), 0ULL, "FlashWindow[null_zero]");
    ExpectValEq(U32::InvokeFlashWindow(nullptr, 1), 0ULL, "FlashWindow[null_ptr_flag1]");
    ExpectValEq(U32::InvokeFlashWindowEx(nullptr), 0ULL, "FlashWindowEx[null_zero]");
    ExpectValEq(U32::InvokeFrameRect(memDc.Dc(), io.SizedBuf<const RECT*>(1U, 256U), nullptr), 0ULL, "FrameRect[sized_scratch_buf]");
    ExpectValEq(U32::InvokeFrameRect(MakeInvalid<HDC>(kInvalidHandleBits), io.ZeroBuf<const RECT*>(1U), nullptr), 0ULL, "FrameRect[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeFreeDDElParam(0U, 0), 1ULL, "FreeDDElParam[null_zero]");
    ExpectValEq(U32::InvokeFreeDDElParam(1U, 1), 1ULL, "FreeDDElParam[null_ptr_flag1]");
    ExpectPtrNull(U32::InvokeGetActiveWindow(), "GetActiveWindow[calib_zero_arg_v2]");
    ExpectValEq(U32::InvokeGetAutoRotationState(nullptr), 0ULL, "GetAutoRotationState[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetAutoRotationState(io.ZeroBuf<std::uint32_t*>(0U)), 1ULL, "GetAutoRotationState[calib_scratch_zero_len]");
    ExpectValEq(U32::InvokeGetAwarenessFromDpiAwarenessContext(MakeInvalid<DPI_AWARENESS_CONTEXT>(kInvalidHandleBits)), 0xFFFFFFFFULL, "GetAwarenessFromDpiAwarenessContext[calib_InvalidHandle]");
    ExpectValEq(U32::InvokeGetAwarenessFromDpiAwarenessContext(nullptr), 0xFFFFFFFFULL, "GetAwarenessFromDpiAwarenessContext[calib_null_zero]");
    ExpectPtrNull(U32::InvokeGetCapture(), "GetCapture[calib_zero_arg_v2]");
    { POINT caretPt{}; ExpectBoolTrue(U32::InvokeGetCaretPos(&caretPt), "GetCaretPos[valid]"); }
    ExpectBoolFalse(U32::InvokeGetCaretPos(nullptr), "GetCaretPos[null]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValEq(U32::InvokeGetClassLongPtrA(MakeInvalid<HWND>(kInvalidHandleBits), 0), 0ULL, "GetClassLongPtrA[calib_InvalidHandle]");
        ExpectValEq(U32::InvokeGetClassLongPtrA(kInvalidHwnd, 0), 0ULL, "GetClassLongPtrA[calib_invalid_handle_zero]");
        ExpectValEq(U32::InvokeGetClassLongPtrW(MakeInvalid<HWND>(kInvalidHandleBits), 0), 0ULL, "GetClassLongPtrW[calib_InvalidHandle]");
        ExpectValEq(U32::InvokeGetClassLongPtrW(kInvalidHwnd, 0), 0ULL, "GetClassLongPtrW[calib_invalid_handle_zero]");
    }
    ExpectValEq(U32::InvokeGetClipCursor(nullptr), 0ULL, "GetClipCursor[null_zero]");
    ExpectValEq(U32::InvokeGetClipCursor(io.ZeroBuf<RECT*>(0U)), 1ULL, "GetClipCursor[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeGetClipboardAccessToken(nullptr, 0U), 0ULL, "GetClipboardAccessToken[calib_null_zero]");
    ExpectValEq(U32::InvokeGetClipboardMetadata(0U, nullptr), 0ULL, "GetClipboardMetadata[calib_null_zero]");
    ExpectValEq(U32::InvokeGetCursorInfo(nullptr), 0ULL, "GetCursorInfo[null_zero]");
    ExpectValEq(U32::InvokeGetCursorInfo(io.ZeroBuf<CURSORINFO*>(0U)), 0ULL, "GetCursorInfo[calib_NullOrEmpty]");
    ExpectPtrNull(U32::InvokeGetFocus(), "GetFocus[calib_zero_arg_v2]");
}

// Group 9: GetGuiResources .. MapVirtualKeyW
TEST(Func_Raii_User32_PointerOrdinalsAndParity, Group09_GetGuiResources)
{
    ScopedIoBuffers io;
    const HWND kInvalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(kInvalidHwndBits));
    const HANDLE kInvalidHandle = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMemoryDc memDc(32, 32);
    ASSERT_TRUE(memDc.Valid());
    ExpectValEq(U32::InvokeGetGuiResources(kInvalidHandle, 1U), 0ULL, "GetGuiResources[alt_flags_1]");
    ExpectValEq(U32::InvokeGetGuiResources(kInvalidHandle, 0U), 0ULL, "GetGuiResources[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeGetIconInfo(MakeInvalid<HICON>(kInvalidHandleBits), io.ZeroBuf<ICONINFO*>(1U)), 0ULL, "GetIconInfo[calib_InvalidHandle]");
    ExpectValEq(U32::InvokeGetIconInfo(MakeInvalid<HICON>(kInvalidHwndBits), io.ZeroBuf<ICONINFO*>(1U)), 0ULL, "GetIconInfo[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeGetIconInfoExW(MakeInvalid<HICON>(kInvalidHandleBits), io.ZeroBuf<void*>(1U)), 0ULL, "GetIconInfoExW[calib_InvalidHandle]");
    ExpectValEq(U32::InvokeGetIconInfoExW(MakeInvalid<HICON>(kInvalidHwndBits), io.SizedBuf<void*>(1U, 64U)), 0ULL, "GetIconInfoExW[calib_inv_h_scratch]");
    ExpectPtrNonNull(U32::InvokeGetKeyboardLayout(0U), "GetKeyboardLayout[current_thread]");
    ExpectPtrNull(U32::InvokeGetKeyboardLayout(0xFFFFFFFFU), "GetKeyboardLayout[invalid_tid]");
    ExpectValEq(U32::InvokeGetKeyboardLayoutNameA(io.ZeroBuf<char*>(0U)), 1ULL, "GetKeyboardLayoutNameA[calib_scratch_zero_len]");
    { std::array<wchar_t, KL_NAMELENGTH> klName{}; ExpectBoolTrue(U32::InvokeGetKeyboardLayoutNameW(klName.data()), "GetKeyboardLayoutNameW[valid]"); EXPECT_GT(std::wcslen(klName.data()), 0U); }
    ExpectBoolFalse(U32::InvokeGetKeyboardLayoutNameW(nullptr), "GetKeyboardLayoutNameW[null]");
    { const auto rKt = U32::InvokeGetKeyboardType(0); ASSERT_TRUE(rKt.has_value()); EXPECT_GT(*rKt, 0); }
    ExpectValEq(U32::InvokeGetKeyboardType(99), 0ULL, "GetKeyboardType[invalid_type]");
    ExpectValEq(U32::InvokeGetMessageA(nullptr, nullptr, kInvalidFlags, kInvalidFlags), 0ULL, "GetMessageA[null_ptr_invalid_flag]");
    ExpectValEq(U32::InvokeGetMessageExtraInfo(), 0ULL, "GetMessageExtraInfo[zero_arg_idempotent]");
    ExpectValEq(U32::InvokeGetMessageW(nullptr, nullptr, kInvalidFlags, kInvalidFlags), 0ULL, "GetMessageW[null_ptr_invalid_flag]");
    ExpectValEq(U32::InvokeGetMonitorInfoA(MakeInvalid<HMONITOR>(kInvalidHwndBits), io.SizedBuf<MONITORINFO*>(1U, 256U)), 0ULL, "GetMonitorInfoA[calib_invalid_handle_cap256]");
    ExpectValEq(U32::InvokeGetMonitorInfoA(MakeInvalid<HMONITOR>(kInvalidHwndBits), io.ZeroBuf<MONITORINFO*>(1U)), 0ULL, "GetMonitorInfoA[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeGetMonitorInfoW(MakeInvalid<HMONITOR>(kInvalidHwndBits), io.SizedBuf<MONITORINFO*>(1U, 256U)), 0ULL, "GetMonitorInfoW[calib_invalid_handle_cap256]");
    ExpectValEq(U32::InvokeGetMonitorInfoW(MakeInvalid<HMONITOR>(kInvalidHwndBits), io.ZeroBuf<MONITORINFO*>(1U)), 0ULL, "GetMonitorInfoW[calib_invalid_handle_scratch]");
    ExpectValEq(U32::InvokeGetPointerDevices(nullptr, nullptr), 0ULL, "GetPointerDevices[calib_null_zero]");
    ExpectValEq(U32::InvokeGetPointerDevices(io.OutSlot<std::uint32_t*>(0U, 256ULL), io.ZeroBuf<void*>(1U)), 0ULL, "GetPointerDevices[calib_scratch_cap_256]");
    ExpectValEq(U32::InvokeGetProcessUIContextInformation(kInvalidHandle, nullptr), 0ULL, "GetProcessUIContextInformation[size_query_zero_buf]");
    ExpectValEq(U32::InvokeGetProcessUIContextInformation(kInvalidHandle, io.ZeroBuf<void*>(1U)), 0ULL, "GetProcessUIContextInformation[invalid_handle_scratch]");
    ExpectPtrNull(U32::InvokeGetSendMessageReceiver(0U), "GetSendMessageReceiver[null_zero]");
    ExpectPtrNull(U32::InvokeGetSendMessageReceiver(1U), "GetSendMessageReceiver[null_ptr_flag1]");
    ExpectValEq(U32::InvokeGetSysColor(COLOR_WINDOW), static_cast<std::uint64_t>(::GetSysColor(COLOR_WINDOW)), "GetSysColor[window]");
    ExpectValEq(U32::InvokeGetSysColor(0xFFFF), 0ULL, "GetSysColor[out_of_range]");
    ExpectPtrNonNull(U32::InvokeGetSysColorBrush(COLOR_WINDOW), "GetSysColorBrush[window]");
    ExpectPtrNull(U32::InvokeGetSysColorBrush(0xFFFF), "GetSysColorBrush[out_of_range]");
    { const auto rDpi = U32::InvokeGetSystemDpiForProcess(nullptr); ASSERT_TRUE(rDpi.has_value()); EXPECT_GE(*rDpi, 96U); }
    ExpectValEq(U32::InvokeGetSystemDpiForProcess(kInvalidHandle), 0ULL, "GetSystemDpiForProcess[invalid_proc]");
    { const auto rSm = U32::InvokeGetSystemMetricsForDpi(SM_CXSCREEN, 96U); ASSERT_TRUE(rSm.has_value()); EXPECT_GT(*rSm, 0); }
    ExpectValEq(U32::InvokeGetSystemMetricsForDpi(-1, 96U), 0ULL, "GetSystemMetricsForDpi[invalid_idx]");
    ExpectPtrNull(U32::InvokeGetWindowDC(MakeInvalid<HWND>(kInvalidHandleBits)), "GetWindowDC[calib_InvalidHandle]");
    ExpectPtrNull(U32::InvokeGetWindowDC(kInvalidHwnd), "GetWindowDC[calib_invalid_handle_zero]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValEq(U32::InvokeGetWindowLongPtrW(MakeInvalid<HWND>(kInvalidHandleBits), 0), 0ULL, "GetWindowLongPtrW[calib_InvalidHandle]");
        ExpectValEq(U32::InvokeGetWindowLongPtrW(kInvalidHwnd, 0), 0ULL, "GetWindowLongPtrW[calib_invalid_handle_zero]");
    }
    ExpectValEq(U32::InvokeImpersonateDdeClientWindow(nullptr, nullptr), 0ULL, "ImpersonateDdeClientWindow[null_zero]");
    ExpectValEq(U32::InvokeImpersonateDdeClientWindow(nullptr, BitsAs<HWND>(1ULL)), 0ULL, "ImpersonateDdeClientWindow[null_first_out_flag1]");
    ExpectValEq(U32::InvokeInSendMessage(), 0ULL, "InSendMessage[zero_arg_idempotent]");
    ExpectValEq(U32::InvokeInSendMessageEx(nullptr), 0ULL, "InSendMessageEx[null_zero]");
    ExpectValEq(U32::InvokeInitializeGenericHidInjection(1U, io.ZeroBuf<void*>(1U)), 0ULL, "InitializeGenericHidInjection[alt_flags_1]");
    ExpectValEq(U32::InvokeInitializeGenericHidInjection(0U, io.ZeroBuf<void*>(1U)), 0ULL, "InitializeGenericHidInjection[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeInitializeInputDeviceInjection(256U, 256U, io.SizedBuf<const void*>(2U, 256U), 0U, 0U, 0U, io.ZeroBuf<std::uint64_t*>(6U)), 0ULL, "InitializeInputDeviceInjection[sized_scratch_buf]");
    ExpectValEq(U32::InvokeInitializeInputDeviceInjection(0U, 0U, io.ZeroBuf<const void*>(2U), 0U, 0U, 0U, io.ZeroBuf<std::uint64_t*>(6U)), 0ULL, "InitializeInputDeviceInjection[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeInitializePointerDeviceInjection(0U, 256U, nullptr, 0U, io.ZeroBuf<HANDLE*>(4U)), 0ULL, "InitializePointerDeviceInjection[sized_scratch_buf]");
    ExpectValEq(U32::InvokeInitializePointerDeviceInjection(0U, 0U, nullptr, 0U, io.ZeroBuf<HANDLE*>(4U)), 0ULL, "InitializePointerDeviceInjection[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeInitializePointerDeviceInjectionEx(0U, 256U, nullptr, 0U, 0U, io.ZeroBuf<HANDLE*>(5U)), 0ULL, "InitializePointerDeviceInjectionEx[sized_scratch_buf]");
    ExpectValEq(U32::InvokeInitializePointerDeviceInjectionEx(0U, 0U, nullptr, 0U, 0U, io.ZeroBuf<HANDLE*>(5U)), 0ULL, "InitializePointerDeviceInjectionEx[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeInitializeTouchInjection(256U, 0U), 0ULL, "InitializeTouchInjection[sized_scratch_buf]");
    ExpectValEq(U32::InvokeInitializeTouchInjection(0U, 1U), 0ULL, "InitializeTouchInjection[alt_flags_1]");
    ExpectValEq(U32::InvokeInjectTouchInput(257U, io.SizedBuf<const void*>(1U, 256U)), 0ULL, "InjectTouchInput[exceeds_max_count]");
    ExpectValEq(U32::InvokeInjectTouchInput(0U, io.ZeroBuf<const void*>(1U)), 0ULL, "InjectTouchInput[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeInvertRect(memDc.Dc(), io.SizedBuf<const RECT*>(1U, 256U)), 1ULL, "InvertRect[sized_scratch_buf]");
    ExpectValEq(U32::InvokeInvertRect(MakeInvalid<HDC>(kInvalidHandleBits), io.ZeroBuf<const RECT*>(1U)), 0ULL, "InvertRect[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeIsImmersiveProcess(kInvalidHandle), 0ULL, "IsImmersiveProcess[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeIsImmersiveProcess(nullptr), 0ULL, "IsImmersiveProcess[null_zero]");
    ExpectPtrNull(U32::InvokeIsWindowInDestroy(nullptr), "IsWindowInDestroy[null_zero]");
    ExpectValEq(U32::InvokeKillTimer(nullptr, 0U), 0ULL, "KillTimer[null_zero]");
    ExpectValEq(U32::InvokeKillTimer(nullptr, 1U), 0ULL, "KillTimer[null_ptr_flag1]");
    ExpectPtrNull(U32::InvokeLoadCursorFromFileA(kSampleAnsi), "LoadCursorFromFileA[size_query_zero_buf]");
    ExpectPtrNull(U32::InvokeLoadCursorFromFileA(kEmptyAnsi), "LoadCursorFromFileA[invalid_handle_scratch]");
    ExpectPtrNull(U32::InvokeLoadCursorFromFileW(kSampleWide), "LoadCursorFromFileW[size_query_zero_buf]");
    ExpectPtrNull(U32::InvokeLoadCursorFromFileW(kEmptyWide), "LoadCursorFromFileW[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeLoadLocalFonts(), 1ULL, "LoadLocalFonts[zero_arg_idempotent]");
    ExpectPtrNull(U32::InvokeLoadMenuIndirectA(io.SizedBuf<const void*>(0U, 256U)), "LoadMenuIndirectA[sized_scratch_buf]");
    ExpectPtrNull(U32::InvokeLoadMenuIndirectA(io.ZeroBuf<const void*>(0U)), "LoadMenuIndirectA[invalid_handle_scratch]");
    ExpectPtrNull(U32::InvokeLoadMenuIndirectW(io.SizedBuf<const void*>(0U, 256U)), "LoadMenuIndirectW[sized_scratch_buf]");
    ExpectPtrNull(U32::InvokeLoadMenuIndirectW(io.ZeroBuf<const void*>(0U)), "LoadMenuIndirectW[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeLoadRemoteFonts(), 1ULL, "LoadRemoteFonts[zero_arg_idempotent]");
    ExpectValIn(U32::InvokeMITGetCursorUpdateHandle(), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "MITGetCursorUpdateHandle[zero_arg_idempotent]");
    ExpectValEq(U32::InvokeMakeThreadTSFEventAware(1U), 1ULL, "MakeThreadTSFEventAware[alt_flags_1]");
    ExpectValEq(U32::InvokeMapVirtualKeyA(0U, 0U), 0ULL, "MapVirtualKeyA[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeMapVirtualKeyA(static_cast<std::uint32_t>('A'), 1U), 0x76ULL, "MapVirtualKeyA[calib_scalar_ch_a]");
    ExpectValEq(U32::InvokeMapVirtualKeyExW(1U, 1U, BitsAs<HKL>(1ULL)), 0x1BULL, "MapVirtualKeyExW[alt_flags_1]");
    ExpectValEq(U32::InvokeMapVirtualKeyExW(0U, 0U, nullptr), 0ULL, "MapVirtualKeyExW[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeMapVirtualKeyW(0U, 0U), 0ULL, "MapVirtualKeyW[calib_NullOrEmpty]");
    ExpectValEq(U32::InvokeMapVirtualKeyW(static_cast<std::uint32_t>('A'), 1U), 0x76ULL, "MapVirtualKeyW[calib_scalar_ch_a]");
}

// Group 10: MenuWindowProcA .. RegisterLogonProcess
TEST(Func_Raii_User32_PointerOrdinalsAndParity, Group10_MenuWindowProcA)
{
    ScopedIoBuffers io;
    const HWND kInvalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(kInvalidHwndBits));
    const HANDLE kInvalidHandle = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMessageWindow msgWin(L"CbntU32G10");
    ASSERT_TRUE(msgWin.Valid());
    ExpectValEq(U32::InvokeMenuWindowProcA(1U, 1U, 1U, 1U, 1U), 0ULL, "MenuWindowProcA[alt_flags_1]");
    ExpectValEq(U32::InvokeMenuWindowProcA(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), kInvalidFlags, static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "MenuWindowProcA[alt_flags_invalid]");
    ExpectValEq(U32::InvokeMenuWindowProcW(1U, 1U, 1U, 1U, 1U), 0ULL, "MenuWindowProcW[alt_flags_1]");
    ExpectValEq(U32::InvokeMenuWindowProcW(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), kInvalidFlags, static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "MenuWindowProcW[alt_flags_invalid]");
    ExpectVoidOk(U32::InvokeNotifyWinEvent(EVENT_OBJECT_NAMECHANGE, msgWin.Get(), OBJID_WINDOW, CHILDID_SELF), "NotifyWinEvent[live_msgwin]");
    ExpectVoidOk(U32::InvokeNotifyWinEvent(0U, kInvalidHwnd, 0, 0), "NotifyWinEvent[invalid_hwnd]");
    ExpectValEq(U32::InvokeOpenThreadDesktop(kInvalidHandle, 1U, 1U, 1U), 0ULL, "OpenThreadDesktop[alt_flags_1]");
    ExpectValEq(U32::InvokeOpenThreadDesktop(kInvalidHandle, 0U, 0U, 0U), 0ULL, "OpenThreadDesktop[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeOrdinal_1554(1U, 1U), 0ULL, "Ordinal_1554[alt_flags_1]");
    ExpectValEq(U32::InvokeOrdinal_1554(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "Ordinal_1554[alt_flags_invalid]");
    ExpectValEq(U32::InvokeOrdinal_2001(0U), 0ULL, "Ordinal_2001[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2002(0U), 0ULL, "Ordinal_2002[calib_typed_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2512(1U, io.ZeroBuf<std::uint32_t*>(1U), io.ZeroBuf<std::int32_t*>(2U)), 0ULL, "Ordinal_2512[alt_flags_1]");
    ExpectValEq(U32::InvokeOrdinal_2512(0U, io.ZeroBuf<std::uint32_t*>(1U), io.ZeroBuf<std::int32_t*>(2U)), 0ULL, "Ordinal_2512[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2526(1U, io.ZeroBuf<void*>(1U), 1U), 1ULL, "Ordinal_2526[alt_flags_1]");
    ExpectValEq(U32::InvokeOrdinal_2526(kInvalidFlags, io.ZeroBuf<void*>(1U), static_cast<std::uintptr_t>(-1)), 1ULL, "Ordinal_2526[alt_flags_invalid]");
    ExpectValEq(U32::InvokeOrdinal_2530(0U, 256U), 0ULL, "Ordinal_2530[sized_scratch_buf]");
    ExpectValEq(U32::InvokeOrdinal_2530(1U, static_cast<std::uintptr_t>(16ULL)), 0ULL, "Ordinal_2530[opt_null_out]");
    ExpectValEq(U32::InvokeOrdinal_2553(io.ZeroBuf<void*>(0U), 0U, 0U, io.SizedBuf<const std::uint8_t*>(3U, 256U), io.ZeroBuf<wchar_t*>(4U), 0, 0, nullptr), 0ULL, "Ordinal_2553[sized_scratch_buf]");
    ExpectValEq(U32::InvokeOrdinal_2553(io.ZeroBuf<void*>(0U), 0U, 0U, io.ZeroBuf<const std::uint8_t*>(3U), io.ZeroBuf<wchar_t*>(4U), 0, 0, nullptr), 0ULL, "Ordinal_2553[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2575(1U), 1ULL, "Ordinal_2575[alt_flags_1]");
    ExpectValEq(U32::InvokeOrdinal_2575(static_cast<std::uintptr_t>(-1)), 1ULL, "Ordinal_2575[alt_flags_invalid]");
    ExpectValEq(U32::InvokeOrdinal_2581(msgWin.Get()), 0ULL, "Ordinal_2581[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2581(kInvalidHwnd), 0ULL, "Ordinal_2581[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2582(msgWin.Get()), 0x2ULL, "Ordinal_2582[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2582(kInvalidHwnd), 0ULL, "Ordinal_2582[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2612(kInvalidHwnd), 0ULL, "Ordinal_2612[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2612(nullptr), 0ULL, "Ordinal_2612[null_zero]");
    ExpectNtIn(U32::InvokeOrdinal_2620(0U, io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.SizedBuf<const void*>(3U, 256U), 256U, io.ZeroBuf<void*>(5U)), { static_cast<std::int32_t>(0xC0262337U) }, "Ordinal_2620[sized_scratch_buf]");
    ExpectNtIn(U32::InvokeOrdinal_2620(0U, io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<const void*>(3U), 0U, io.ZeroBuf<void*>(5U)), { static_cast<std::int32_t>(0xC0262337U) }, "Ordinal_2620[invalid_handle_scratch]");
    ExpectNtIn(U32::InvokeOrdinal_2640(nullptr, nullptr, 0, nullptr), { static_cast<std::int32_t>(0x80070057U) }, "Ordinal_2640[null_zero]");
    ExpectNtIn(U32::InvokeOrdinal_2641(nullptr, nullptr, nullptr, nullptr, 0, nullptr), { static_cast<std::int32_t>(0x80070057U) }, "Ordinal_2641[null_zero]");
    ExpectValEq(U32::InvokeOrdinal_2642(msgWin.Get(), 0U), 0ULL, "Ordinal_2642[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2642(kInvalidHwnd, 0U), 0ULL, "Ordinal_2642[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2657(1U), 1ULL, "Ordinal_2657[alt_flags_1]");
    ExpectValEq(U32::InvokeOrdinal_2657(static_cast<std::uintptr_t>(-1)), 0ULL, "Ordinal_2657[alt_flags_invalid]");
    ExpectVoidOk(U32::InvokeOrdinal_2659(1U), "Ordinal_2659[alt_flags_1]");
    ExpectVoidOk(U32::InvokeOrdinal_2659(static_cast<std::uintptr_t>(-1)), "Ordinal_2659[alt_flags_invalid]");
    ExpectValEq(U32::InvokeOrdinal_2669(msgWin.Get(), nullptr), 0ULL, "Ordinal_2669[size_query_zero_buf]");
    ExpectValEq(U32::InvokeOrdinal_2669(kInvalidHwnd, io.ZeroBuf<void*>(1U)), 0ULL, "Ordinal_2669[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2670(kInvalidHwnd), 0ULL, "Ordinal_2670[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeOrdinal_2670(nullptr), 0ULL, "Ordinal_2670[null_zero]");
    { const auto r2700a = U32::InvokeOrdinal_2700(); const auto r2700b = U32::InvokeOrdinal_2700(); ASSERT_TRUE(r2700a.has_value() && r2700b.has_value()); EXPECT_NE(*r2700a, 0U); EXPECT_EQ(*r2700a, *r2700b); }
    ExpectValEq(U32::InvokeOrdinal_2708(1U, 1U), 1ULL, "Ordinal_2708[alt_flags_1]");
    ExpectValEq(U32::InvokeOrdinal_2708(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 1ULL, "Ordinal_2708[alt_flags_invalid]");
    ExpectValEq(U32::InvokeOrdinal_2808(1U, 1U), 0ULL, "Ordinal_2808[alt_flags_1]");
    ExpectValEq(U32::InvokeOrdinal_2808(kInvalidFlags, static_cast<std::uintptr_t>(-1)), 0ULL, "Ordinal_2808[alt_flags_invalid]");
    ExpectValEq(U32::InvokePackDDElParam(1U, 1U, 1U), 0x10001ULL, "PackDDElParam[alt_flags_1]");
    ExpectValEq(U32::InvokePackDDElParam(kInvalidFlags, static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), -1, "PackDDElParam[alt_flags_invalid]");
    ExpectValEq(U32::InvokePackTouchHitTestingProximityEvaluation(io.SizedBuf<const TOUCH_HIT_TESTING_INPUT*>(0U, 256U), io.SizedBuf<const void*>(1U, 256U)), 0x10000000ULL, "PackTouchHitTestingProximityEvaluation[sized_scratch_buf]");
    ExpectValEq(U32::InvokePackTouchHitTestingProximityEvaluation(io.ZeroBuf<const TOUCH_HIT_TESTING_INPUT*>(0U), io.ZeroBuf<const void*>(1U)), 0ULL, "PackTouchHitTestingProximityEvaluation[invalid_handle_scratch]");
    ExpectValEq(U32::InvokePeekMessageA(nullptr, nullptr, 0U, 0U, 0U), 0ULL, "PeekMessageA[null_zero]");
    ExpectValEq(U32::InvokePeekMessageA(nullptr, nullptr, 1U, 1U, 1U), 0ULL, "PeekMessageA[null_ptr_flag1]");
    ExpectValEq(U32::InvokePeekMessageW(nullptr, nullptr, 0U, 0U, 0U), 0ULL, "PeekMessageW[null_zero]");
    ExpectValEq(U32::InvokePeekMessageW(nullptr, nullptr, 1U, 1U, 1U), 0ULL, "PeekMessageW[null_ptr_flag1]");
    ExpectValEq(U32::InvokePostMessageA(nullptr, 0U, 0U, 0), 1ULL, "PostMessageA[null_zero]");
    ExpectValEq(U32::InvokePostMessageA(nullptr, 1U, 1U, 1), 0ULL, "PostMessageA[null_ptr_flag1]");
    ExpectValEq(U32::InvokePostMessageW(nullptr, 0U, 0U, 0), 1ULL, "PostMessageW[null_zero]");
    ExpectValEq(U32::InvokePostMessageW(nullptr, 1U, 1U, 1), 0ULL, "PostMessageW[null_ptr_flag1]");
    ExpectValEq(U32::InvokePostThreadMessageA(1U, 1U, 1U, 1), 0ULL, "PostThreadMessageA[alt_flags_1]");
    ExpectValEq(U32::InvokePostThreadMessageA(kInvalidFlags, kInvalidFlags, static_cast<std::uintptr_t>(-1), static_cast<std::intptr_t>(-1)), 0ULL, "PostThreadMessageA[alt_flags_invalid]");
    ExpectValEq(U32::InvokePostThreadMessageW(1U, 1U, 1U, 1), 0ULL, "PostThreadMessageW[alt_flags_1]");
    ExpectValEq(U32::InvokePostThreadMessageW(kInvalidFlags, kInvalidFlags, static_cast<std::uintptr_t>(-1), static_cast<std::intptr_t>(-1)), 0ULL, "PostThreadMessageW[alt_flags_invalid]");
    ExpectValEq(U32::InvokePrivateRegisterICSProc(nullptr), 1ULL, "PrivateRegisterICSProc[calib_null_zero]");
    ExpectNtIn(U32::InvokeRIMGetSourceProcessId(kInvalidHandle, kInvalidHandle, nullptr), { static_cast<std::int32_t>(0xC0000008U) }, "RIMGetSourceProcessId[size_query_zero_buf]");
    ExpectNtIn(U32::InvokeRIMGetSourceProcessId(kInvalidHandle, kInvalidHandle, io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0xC0000008U) }, "RIMGetSourceProcessId[invalid_handle_scratch]");
    ExpectNtIn(U32::InvokeRIMRegisterForInputEx(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U), { static_cast<std::int32_t>(0xC0000022U) }, "RIMRegisterForInputEx[null_zero]");
    ExpectNtIn(U32::InvokeRIMRegisterForInputEx(1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U), { static_cast<std::int32_t>(0xC0000022U), static_cast<std::int32_t>(0xC0000005U) }, "RIMRegisterForInputEx[null_ptr_flag1]");
    ExpectNtIn(U32::InvokeRIMSetTestModeStatus(MakeInvalid<std::uintptr_t>(kInvalidHandleBits)), { static_cast<std::int32_t>(0xC0000022U) }, "RIMSetTestModeStatus[invalid_handle_scratch]");
    ExpectNtIn(U32::InvokeRIMSetTestModeStatus(0U), { static_cast<std::int32_t>(0xC0000022U) }, "RIMSetTestModeStatus[null_zero]");
    ExpectValEq(U32::InvokeReasonCodeNeedsBugID(1), 0ULL, "ReasonCodeNeedsBugID[alt_flags_1]");
    ExpectValEq(U32::InvokeReasonCodeNeedsBugID(-1), 1ULL, "ReasonCodeNeedsBugID[alt_flags_invalid]");
    ExpectValEq(U32::InvokeReasonCodeNeedsComment(1), 0ULL, "ReasonCodeNeedsComment[alt_flags_1]");
    ExpectValEq(U32::InvokeReasonCodeNeedsComment(-1), 1ULL, "ReasonCodeNeedsComment[alt_flags_invalid]");
    ExpectValEq(U32::InvokeRegisterClipboardFormatA(nullptr), 0ULL, "RegisterClipboardFormatA[null_zero]");
    ExpectPtrNull(U32::InvokeRegisterDeviceNotificationA(nullptr, nullptr, 0U), "RegisterDeviceNotificationA[null_zero]");
    ExpectPtrNull(U32::InvokeRegisterDeviceNotificationA(nullptr, nullptr, 1U), "RegisterDeviceNotificationA[null_ptr_flag1]");
    ExpectPtrNull(U32::InvokeRegisterDeviceNotificationW(nullptr, nullptr, 0U), "RegisterDeviceNotificationW[null_zero]");
    ExpectPtrNull(U32::InvokeRegisterDeviceNotificationW(nullptr, nullptr, 1U), "RegisterDeviceNotificationW[null_ptr_flag1]");
    ExpectValEq(U32::InvokeRegisterForCustomDockTargets(nullptr), 0ULL, "RegisterForCustomDockTargets[null_zero]");
    ExpectValEq(U32::InvokeRegisterLogonProcess(0U, nullptr), 0ULL, "RegisterLogonProcess[null_zero]");
    ExpectValEq(U32::InvokeRegisterLogonProcess(1U, nullptr), 0ULL, "RegisterLogonProcess[null_ptr_flag1]");
}

// Group 11: RegisterPowerSettingNotification .. SetWindowsHookExAW
TEST(Func_Raii_User32_PointerOrdinalsAndParity, Group11_RegisterPowerSettingNotification)
{
    ScopedIoBuffers io;
    const HWND kInvalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(kInvalidHwndBits));
    Fix::ScopedMessageWindow msgWin(L"CbntU32G11");
    ASSERT_TRUE(msgWin.Valid());
    ExpectPtrNull(U32::InvokeRegisterPowerSettingNotification(nullptr, nullptr, 1U), "RegisterPowerSettingNotification[null_ptr_flag1]");
    ExpectPtrNull(U32::InvokeRegisterPowerSettingNotification(nullptr, nullptr, 2U), "RegisterPowerSettingNotification[null_ptr_flag2]");
    ExpectValEq(U32::InvokeRegisterRawInputDevices(nullptr, 0U, 0U), 0ULL, "RegisterRawInputDevices[null_zero]");
    ExpectValEq(U32::InvokeRegisterRawInputDevices(nullptr, 1U, 1U), 0ULL, "RegisterRawInputDevices[null_ptr_flag1]");
    ExpectValEq(U32::InvokeRegisterServicesProcess(0U), 0ULL, "RegisterServicesProcess[null_zero]");
    ExpectValEq(U32::InvokeRegisterServicesProcess(1U), 0ULL, "RegisterServicesProcess[null_ptr_flag1]");
    ExpectValEq(U32::InvokeRegisterSessionPort(nullptr), 0ULL, "RegisterSessionPort[null_zero]");
    ExpectPtrNull(U32::InvokeRegisterSuspendResumeNotification(nullptr, 1U), "RegisterSuspendResumeNotification[null_ptr_flag1]");
    ExpectPtrNull(U32::InvokeRegisterSuspendResumeNotification(nullptr, kInvalidFlags), "RegisterSuspendResumeNotification[null_ptr_invalid_flag]");
    ExpectValEq(U32::InvokeRegisterWindowMessageA(nullptr), 0ULL, "RegisterWindowMessageA[null_zero]");
    ExpectValEq(U32::InvokeReleaseCapture(), 1ULL, "ReleaseCapture[zero_arg_idempotent]");
    ExpectValEq(U32::InvokeReleaseDwmHitTestWaiters(), 1ULL, "ReleaseDwmHitTestWaiters[zero_arg_idempotent]");
    ExpectValEq(U32::InvokeRemoveClipboardFormatListener(nullptr), 0ULL, "RemoveClipboardFormatListener[null_zero]");
    ExpectValEq(U32::InvokeRemoveClipboardFormatListener(kInvalidHwnd), 0ULL, "RemoveClipboardFormatListener[calib_invalid_handle_zero]");
    ExpectValEq(U32::InvokeRemoveThreadTSFEventAwareness(0), 0xFFFFFFFFULL, "RemoveThreadTSFEventAwareness[null_zero]");
    ExpectValEq(U32::InvokeRemoveThreadTSFEventAwareness(1), 1ULL, "RemoveThreadTSFEventAwareness[null_ptr_flag1]");
    ExpectValEq(U32::InvokeReplyMessage(1), 0ULL, "ReplyMessage[alt_flags_1]");
    ExpectValEq(U32::InvokeReplyMessage(static_cast<std::intptr_t>(-1)), 0ULL, "ReplyMessage[alt_flags_invalid]");
    ExpectValEq(U32::InvokeReportInertia(1U, 1U, 1U, 1U, 1U), 0ULL, "ReportInertia[alt_flags_1]");
    ExpectValEq(U32::InvokeReportInertia(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "ReportInertia[alt_flags_invalid]");
    ExpectValEq(U32::InvokeReuseDDElParam(1, 1U, 1U, 1U, 1U), 0x10001ULL, "ReuseDDElParam[alt_flags_1]");
    ExpectValEq(U32::InvokeReuseDDElParam(static_cast<std::intptr_t>(-1), kInvalidFlags, kInvalidFlags, static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), -1, "ReuseDDElParam[alt_flags_invalid]");
    ExpectValEq(U32::InvokeSendMessageCallbackA(nullptr, 0U, 0U, 0, nullptr, 0U), 0ULL, "SendMessageCallbackA[null_zero]");
    ExpectValEq(U32::InvokeSendMessageCallbackA(nullptr, 1U, 1U, 1, nullptr, 1U), 0ULL, "SendMessageCallbackA[null_ptr_flag1]");
    ExpectValEq(U32::InvokeSendMessageCallbackW(nullptr, 0U, 0U, 0, nullptr, 0U), 0ULL, "SendMessageCallbackW[null_zero]");
    ExpectValEq(U32::InvokeSendMessageCallbackW(nullptr, 1U, 1U, 1, nullptr, 1U), 0ULL, "SendMessageCallbackW[null_ptr_flag1]");
    ExpectValEq(U32::InvokeSendMessageTimeoutA(nullptr, 0U, 0U, 0, 0U, 0U, nullptr), 0ULL, "SendMessageTimeoutA[null_zero]");
    ExpectValEq(U32::InvokeSendMessageTimeoutA(nullptr, 1U, 1U, 1, 1U, 1U, nullptr), 0ULL, "SendMessageTimeoutA[null_ptr_flag1]");
    ExpectValEq(U32::InvokeSendMessageTimeoutW(nullptr, 0U, 0U, 0, 0U, 0U, nullptr), 0ULL, "SendMessageTimeoutW[null_zero]");
    ExpectValEq(U32::InvokeSendMessageTimeoutW(nullptr, 1U, 1U, 1, 1U, 1U, nullptr), 0ULL, "SendMessageTimeoutW[null_ptr_flag1]");
    ExpectValEq(U32::InvokeSendNotifyMessageA(msgWin.Get(), 0U, 0U, 0), 1ULL, "SendNotifyMessageA[size_query_zero_buf]");
    ExpectValEq(U32::InvokeSendNotifyMessageA(kInvalidHwnd, 0U, 0U, 0), 0ULL, "SendNotifyMessageA[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeSendNotifyMessageW(msgWin.Get(), 0U, 0U, 0), 1ULL, "SendNotifyMessageW[size_query_zero_buf]");
    ExpectValEq(U32::InvokeSendNotifyMessageW(kInvalidHwnd, 0U, 0U, 0), 0ULL, "SendNotifyMessageW[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeSetAdditionalForegroundBoostProcesses(msgWin.Get(), 0U, nullptr), 0ULL, "SetAdditionalForegroundBoostProcesses[size_query_zero_buf]");
    ExpectValEq(U32::InvokeSetAdditionalForegroundBoostProcesses(kInvalidHwnd, 0U, nullptr), 0ULL, "SetAdditionalForegroundBoostProcesses[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeSetCaretPos(0, 0), 0ULL, "SetCaretPos[null_zero]");
    ExpectValEq(U32::InvokeSetCaretPos(1, 1), 0ULL, "SetCaretPos[null_ptr_flag1]");
    ExpectValEq(U32::InvokeSetCoalescableTimer(msgWin.Get(), 0U, 0U, nullptr, 0U), 1ULL, "SetCoalescableTimer[size_query_zero_buf]");
    ExpectValEq(U32::InvokeSetCoalescableTimer(kInvalidHwnd, 1U, 1U, nullptr, 1U), 0ULL, "SetCoalescableTimer[alt_flags_1]");
    ExpectValEq(U32::InvokeSetCoveredWindowStates(nullptr, nullptr, 0U), 0ULL, "SetCoveredWindowStates[null_zero]");
    ExpectValEq(U32::InvokeSetDesktopColorTransform(nullptr), 0ULL, "SetDesktopColorTransform[null_zero]");
    ExpectValEq(U32::InvokeSetDisplayAutoRotationPreferences(1U), 1ULL, "SetDisplayAutoRotationPreferences[alt_flags_1]");
    ExpectValEq(U32::InvokeSetDisplayAutoRotationPreferences(kInvalidFlags), 0ULL, "SetDisplayAutoRotationPreferences[alt_flags_invalid]");
    ExpectValEq(U32::InvokeSetDisplayConfig(1U, io.ZeroBuf<void*>(1U), 1U, io.ZeroBuf<void*>(3U), 1U), static_cast<std::int32_t>(0x57U), "SetDisplayConfig[alt_flags_1]");
    ExpectValEq(U32::InvokeSetDisplayConfig(0U, io.ZeroBuf<void*>(1U), 0U, io.ZeroBuf<void*>(3U), 0U), static_cast<std::int32_t>(0x57U), "SetDisplayConfig[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeSetForegroundRedirectionForActivationObject(nullptr, nullptr), 0ULL, "SetForegroundRedirectionForActivationObject[null_zero]");
    { std::array<std::uint8_t, 256U> ks{}; ASSERT_NE(::GetKeyboardState(ks.data()), FALSE); ExpectBoolTrue(U32::InvokeSetKeyboardState(ks.data()), "SetKeyboardState[roundtrip]"); }
    ExpectBoolFalse(U32::InvokeSetKeyboardState(nullptr), "SetKeyboardState[null]");
    ExpectVoidOk(U32::InvokeSetLastErrorEx(ERROR_INVALID_DATA, 0U), "SetLastErrorEx[invalid_data]"); EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_DATA));
    ExpectVoidOk(U32::InvokeSetLastErrorEx(0U, 0U), "SetLastErrorEx[clear]"); EXPECT_EQ(::GetLastError(), 0U);
    ExpectValEq(U32::InvokeSetMagnificationDesktopColorEffect(nullptr), 0ULL, "SetMagnificationDesktopColorEffect[null_zero]");
    ExpectValEq(U32::InvokeSetMagnificationDesktopMagnifierOffsetsDWMUpdated(nullptr), 0ULL, "SetMagnificationDesktopMagnifierOffsetsDWMUpdated[null_zero]");
    ExpectValEq(U32::InvokeSetMagnificationDesktopSamplingMode(nullptr), 0ULL, "SetMagnificationDesktopSamplingMode[null_zero]");
    ExpectValEq(U32::InvokeSetMaxTouchpadSensitivity(256), 1ULL, "SetMaxTouchpadSensitivity[sized_scratch_buf]");
    ExpectValEq(U32::InvokeSetMaxTouchpadSensitivity(static_cast<std::int32_t>(16ULL)), 1ULL, "SetMaxTouchpadSensitivity[opt_null_out]");
    ExpectValEq(U32::InvokeSetMessageExtraInfo(0), 0ULL, "SetMessageExtraInfo[null_zero]");
    ExpectValEq(U32::InvokeSetProcessLaunchForegroundPolicy(nullptr, 0U), 0ULL, "SetProcessLaunchForegroundPolicy[null_zero]");
    ExpectValEq(U32::InvokeSetProcessLaunchForegroundPolicy(nullptr, 1U), 0ULL, "SetProcessLaunchForegroundPolicy[null_ptr_flag1]");
    ExpectValEq(U32::InvokeSetProcessWindowStation(nullptr), 0ULL, "SetProcessWindowStation[null_zero]");
    ExpectValEq(U32::InvokeSetProcessWindowStation(BitsAs<HWINSTA>(1ULL)), 0ULL, "SetProcessWindowStation[null_ptr_flag1]");
    ExpectValEq(U32::InvokeSetRectEmpty(nullptr), 0ULL, "SetRectEmpty[calib_null_zero]");
    ExpectValEq(U32::InvokeSetShellWindow(1U), 0ULL, "SetShellWindow[alt_flags_1]");
    ExpectValEq(U32::InvokeSetShellWindow(static_cast<std::uintptr_t>(-1)), 0ULL, "SetShellWindow[alt_flags_invalid]");
    ExpectValEq(U32::InvokeSetThreadCursorCreationScaling(0U), 0ULL, "SetThreadCursorCreationScaling[null_zero]");
    ExpectValEq(U32::InvokeSetThreadCursorCreationScaling(kInvalidFlags), 0ULL, "SetThreadCursorCreationScaling[null_ptr_invalid_flag]");
    ExpectValEq(U32::InvokeSetThreadDesktop(nullptr), 0ULL, "SetThreadDesktop[null_zero]");
    ExpectValEq(U32::InvokeSetThreadDesktop(BitsAs<HDESK>(1ULL)), 0ULL, "SetThreadDesktop[null_ptr_flag1]");
    ExpectValEq(U32::InvokeSetThreadDpiHostingBehavior(0U), 0ULL, "SetThreadDpiHostingBehavior[null_zero]");
    ExpectValEq(U32::InvokeSetThreadDpiHostingBehavior(2U), 0xFFFFFFFFULL, "SetThreadDpiHostingBehavior[null_ptr_flag2]");
    ExpectPtrNull(U32::InvokeSetWinEventHook(0U, 0U, nullptr, nullptr, 0U, 0U, 0U), "SetWinEventHook[null_zero]");
    ExpectPtrNull(U32::InvokeSetWinEventHook(1U, 1U, nullptr, nullptr, 1U, 1U, 1U), "SetWinEventHook[null_ptr_flag1]");
    ExpectValIn(U32::InvokeSetWindowsHookA(0, nullptr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "SetWindowsHookA[null_zero]");
    ExpectValIn(U32::InvokeSetWindowsHookA(1, nullptr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "SetWindowsHookA[null_ptr_flag1]");
    ExpectPtrNull(U32::InvokeSetWindowsHookExA(0, nullptr, nullptr, 0U), "SetWindowsHookExA[null_zero]");
    ExpectPtrNull(U32::InvokeSetWindowsHookExA(1, nullptr, nullptr, 1U), "SetWindowsHookExA[null_ptr_flag1]");
    ExpectPtrNull(U32::InvokeSetWindowsHookExAW(0U, nullptr, nullptr, 0U, 0), "SetWindowsHookExAW[null_zero]");
    ExpectPtrNull(U32::InvokeSetWindowsHookExAW(1U, nullptr, nullptr, 1U, 1), "SetWindowsHookExAW[null_ptr_flag1]");
}

// Group 12: SetWindowsHookExW .. wvsprintfW
TEST(Func_Raii_User32_PointerOrdinalsAndParity, Group12_SetWindowsHookExW)
{
    ScopedIoBuffers io;
    const HWND kInvalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(kInvalidHwndBits));
    const HANDLE kInvalidHandle = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMessageWindow msgWin(L"CbntU32G12");
    ASSERT_TRUE(msgWin.Valid());
    ExpectPtrNull(U32::InvokeSetWindowsHookExW(0, nullptr, nullptr, 0U), "SetWindowsHookExW[null_zero]");
    ExpectPtrNull(U32::InvokeSetWindowsHookExW(1, nullptr, nullptr, 1U), "SetWindowsHookExW[null_ptr_flag1]");
    ExpectValIn(U32::InvokeSetWindowsHookW(0, nullptr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "SetWindowsHookW[null_zero]");
    ExpectValIn(U32::InvokeSetWindowsHookW(1, nullptr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "SetWindowsHookW[null_ptr_flag1]");
    ExpectPtrNull(U32::InvokeShellForegroundBoostProcess(kInvalidHandle, msgWin.Get()), "ShellForegroundBoostProcess[size_query_zero_buf]");
    ExpectPtrNull(U32::InvokeShellForegroundBoostProcess(kInvalidHandle, kInvalidHwnd), "ShellForegroundBoostProcess[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeShellHandwritingDelegateInput(1U, 1U, 1U), 0ULL, "ShellHandwritingDelegateInput[alt_flags_1]");
    ExpectValEq(U32::InvokeShellHandwritingDelegateInput(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "ShellHandwritingDelegateInput[alt_flags_invalid]");
    ExpectValEq(U32::InvokeShellHandwritingHandleDelegatedInput(1U, 1U), 0ULL, "ShellHandwritingHandleDelegatedInput[alt_flags_1]");
    ExpectValEq(U32::InvokeShellHandwritingHandleDelegatedInput(static_cast<std::uintptr_t>(-1), kInvalidFlags), 0ULL, "ShellHandwritingHandleDelegatedInput[alt_flags_invalid]");
    ExpectValEq(U32::InvokeShellHandwritingUndelegateInput(1U, 1U), 0ULL, "ShellHandwritingUndelegateInput[alt_flags_1]");
    ExpectValEq(U32::InvokeShellHandwritingUndelegateInput(static_cast<std::uintptr_t>(-1), kInvalidFlags), 0ULL, "ShellHandwritingUndelegateInput[alt_flags_invalid]");
    ExpectValEq(U32::InvokeShellRegisterHotKey(nullptr, 0, 0U, 0U, nullptr), 0ULL, "ShellRegisterHotKey[null_zero]");
    ExpectValEq(U32::InvokeShellRegisterHotKey(nullptr, 1, 1U, 1U, nullptr), 0ULL, "ShellRegisterHotKey[null_ptr_flag1]");
    ExpectValEq(U32::InvokeShowStartGlass(0U), 1ULL, "ShowStartGlass[null_zero]");
    ExpectValEq(U32::InvokeShowStartGlass(1U), 1ULL, "ShowStartGlass[null_ptr_flag1]");
    ExpectValEq(U32::InvokeSignalRedirectionStartComplete(), 0ULL, "SignalRedirectionStartComplete[zero_arg_idempotent]");
    ExpectValEq(U32::InvokeSkipPointerFrameMessages(1U), 0ULL, "SkipPointerFrameMessages[alt_flags_1]");
    ExpectValEq(U32::InvokeSkipPointerFrameMessages(kInvalidFlags), 0ULL, "SkipPointerFrameMessages[alt_flags_invalid]");
    ExpectValEq(U32::InvokeTranslateMessage(io.ZeroBuf<const MSG*>(0U)), 0ULL, "TranslateMessage[calib_typed_scratch]");
    ExpectValEq(U32::InvokeTranslateMessage(io.SizedBuf<const MSG*>(0U, 32U)), 0ULL, "TranslateMessage[calib_typed_sized32]");
    ExpectValEq(U32::InvokeUnpackDDElParam(1U, 1, io.ZeroBuf<std::uintptr_t*>(2U), io.ZeroBuf<std::uintptr_t*>(3U)), 1ULL, "UnpackDDElParam[alt_flags_1]");
    ExpectValEq(U32::InvokeUnpackDDElParam(0U, 0, io.ZeroBuf<std::uintptr_t*>(2U), io.ZeroBuf<std::uintptr_t*>(3U)), 1ULL, "UnpackDDElParam[invalid_handle_scratch]");
    ExpectValEq(U32::InvokeUnregisterSessionPort(), 0ULL, "UnregisterSessionPort[zero_arg_idempotent]");
    ExpectVoidOk(U32::InvokeVRipOutput(), "VRipOutput[zero_arg_idempotent]");
    ExpectVoidOk(U32::InvokeVTagOutput(), "VTagOutput[zero_arg_idempotent]");
    ExpectValEq(U32::InvokeVkKeyScanA(static_cast<char>(1)), static_cast<std::int16_t>(0x241U), "VkKeyScanA[alt_flags_1]");
    ExpectValEq(U32::InvokeVkKeyScanA(static_cast<char>(-1)), -1, "VkKeyScanA[alt_flags_invalid]");
    ExpectValEq(U32::InvokeVkKeyScanExA(static_cast<char>(1), BitsAs<HKL>(1ULL)), static_cast<std::int16_t>(0x241U), "VkKeyScanExA[alt_flags_1]");
    ExpectValEq(U32::InvokeVkKeyScanExA(static_cast<char>(-1), MakeInvalid<HKL>(0xFFFFFFFFFFFFFFFFULL)), -1, "VkKeyScanExA[alt_flags_invalid]");
    ExpectValEq(U32::InvokeVkKeyScanExW(static_cast<wchar_t>(1), BitsAs<HKL>(1ULL)), static_cast<std::int16_t>(0x241U), "VkKeyScanExW[alt_flags_1]");
    ExpectValEq(U32::InvokeVkKeyScanExW(static_cast<wchar_t>(0xFFFFU), MakeInvalid<HKL>(0xFFFFFFFFFFFFFFFFULL)), -1, "VkKeyScanExW[alt_flags_invalid]");
    ExpectValEq(U32::InvokeVkKeyScanW(static_cast<wchar_t>(1)), static_cast<std::int16_t>(0x241U), "VkKeyScanW[alt_flags_1]");
    ExpectValEq(U32::InvokeVkKeyScanW(static_cast<wchar_t>(0xFFFFU)), -1, "VkKeyScanW[alt_flags_invalid]");
    ExpectValEq(U32::InvokewvsprintfA(io.ZeroBuf<char*>(0U), kAlphaAnsi, io.ZeroBuf<char*>(2U)), static_cast<std::int32_t>(0x13U), "wvsprintfA[sized_scratch_buf]");
    ExpectValEq(U32::InvokewvsprintfA(io.ZeroBuf<char*>(0U), kNonexistentAnsi, io.ZeroBuf<char*>(2U)), static_cast<std::int32_t>(0x21U), "wvsprintfA[opt_null_out]");
    ExpectValEq(U32::InvokewvsprintfW(io.ZeroBuf<wchar_t*>(0U), kAlphaWide, io.ZeroBuf<char*>(2U)), static_cast<std::int32_t>(0x13U), "wvsprintfW[sized_scratch_buf]");
    ExpectValEq(U32::InvokewvsprintfW(io.ZeroBuf<wchar_t*>(0U), kNonexistentWide, io.ZeroBuf<char*>(2U)), static_cast<std::int32_t>(0x21U), "wvsprintfW[opt_null_out]");
}
