#include "TestHelpers.h"

TEST(Win32uSyscalls, ThreadStateSystemDpiCompatibleDcAndBuild26340Abi)
{
    // Direct NtUser*/NtGdi* syscalls require user32.dll/gdi32.dll to initialize
    // PEB->KernelCallbackTable; calling them in a pure console process before
    // user32 initialization triggers 0xC000041D (STATUS_FATAL_USER_CALLBACK_EXCEPTION).
    struct ScopedLib
    {
        HMODULE mod = nullptr;
        ~ScopedLib() noexcept
        {
            if (mod != nullptr)
            {
                ::FreeLibrary(mod);
            }
        }
    };
    ScopedLib user32Guard{ ::LoadLibraryW(L"user32.dll") };
    ScopedLib gdi32Guard{ ::LoadLibraryW(L"gdi32.dll") };
    ASSERT_NE(user32Guard.mod, nullptr);
    ASSERT_NE(gdi32Guard.mod, nullptr);

    auto fnThreadState = CbNt::Win32u::Resolve<CbNt::Win32u::TFnNtUserGetThreadState>(
        "NtUserGetThreadState");
    auto fnGetDc = CbNt::Win32u::Resolve<CbNt::Win32u::TFnNtUserGetDC>("NtUserGetDC");
    auto fnRelDc = CbNt::Win32u::Resolve<CbNt::Win32u::TFnNtUserReleaseDC>("NtUserReleaseDC");
    auto fnCreateDc = CbNt::Win32u::Resolve<CbNt::Win32u::TFnNtGdiCreateCompatibleDC>(
        "NtGdiCreateCompatibleDC");
    auto fnDelObj = CbNt::Win32u::Resolve<CbNt::Win32u::TFnNtGdiDeleteObjectApp>("NtGdiDeleteObjectApp");
    auto fnCaps = CbNt::Win32u::Resolve<CbNt::Win32u::TFnNtGdiGetDeviceCaps>("NtGdiGetDeviceCaps");
    auto fnFgWnd = CbNt::Win32u::Resolve<CbNt::Win32u::TFnNtUserGetForegroundWindow>(
        "NtUserGetForegroundWindow");
    auto fnDpiArr = CbNt::Win32u::Resolve<CbNt::Win32u::TFnABI_Get_DpiMetricsArray>(
        "ABI_Get_DpiMetricsArray");

    ASSERT_TRUE(fnThreadState.has_value());
    ASSERT_TRUE(fnGetDc.has_value());
    ASSERT_TRUE(fnRelDc.has_value());
    ASSERT_TRUE(fnCreateDc.has_value());
    ASSERT_TRUE(fnDelObj.has_value());
    ASSERT_TRUE(fnCaps.has_value());
    ASSERT_TRUE(fnFgWnd.has_value());

    // Direct Win32k syscalls
    static_cast<void>((*fnThreadState)(CbNt::Win32u::ThreadStateIsWinlogon));
    static_cast<void>((*fnFgWnd)());

    HDC screenDc = (*fnGetDc)(nullptr);
    if (screenDc != nullptr)
    {
        struct ScopedScreenDc
        {
            CbNt::Win32u::TFnNtUserReleaseDC relFn;
            HDC dc;
            ~ScopedScreenDc() noexcept
            {
                if (dc != nullptr)
                {
                    static_cast<void>(relFn(dc));
                }
            }
        } screenGuard{ *fnRelDc, screenDc };

        HDC memDc = (*fnCreateDc)(screenDc);
        ASSERT_NE(memDc, nullptr);
        struct ScopedMemDc
        {
            CbNt::Win32u::TFnNtGdiDeleteObjectApp delFn;
            HDC dc;
            ~ScopedMemDc() noexcept
            {
                if (dc != nullptr)
                {
                    static_cast<void>(delFn(dc));
                }
            }
        } memGuard{ *fnDelObj, memDc };

        constexpr std::int32_t kLogPixelsX = 88;
        EXPECT_GE((*fnCaps)(memDc, kLogPixelsX), 96);
    }

    if (CbNt::Testing::GetVerifiedWindowsBuildNumber() >= 26340U && fnDpiArr.has_value())
    {
        constexpr std::uintptr_t kDummyBase = 0x0000000000100000ULL;
        const void* res = (*fnDpiArr)(reinterpret_cast<const void*>(kDummyBase));
        const auto delta = reinterpret_cast<std::uintptr_t>(res) - kDummyBase;
        EXPECT_GT(delta, 0U);
        EXPECT_EQ(delta, 7656U);
    }
}

TEST(Win32uExportAvailability, CoreAndBuild26340SyscallExportsPresent)
{
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Win32u::ModuleName, "NtUserGetThreadState"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Win32u::ModuleName, "NtUserGetDC"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Win32u::ModuleName, "NtGdiCreateCompatibleDC"));
    EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Win32u::ModuleName, "NtUserGetForegroundWindow"));
    if (CbNt::Testing::GetVerifiedWindowsBuildNumber() >= 26340U)
    {
        EXPECT_TRUE(
            CbNt::Testing::IsExportAvailable(CbNt::Win32u::ModuleName, "NtDxgkAcquireExclusiveEngineAccess"));
        EXPECT_TRUE(CbNt::Testing::IsExportAvailable(CbNt::Win32u::ModuleName, "NtDxgkCheckEngineAccess"));
    }
}
