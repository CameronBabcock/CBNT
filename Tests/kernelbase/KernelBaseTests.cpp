#include "TestHelpers.h"

#include <array>
#include <string>

namespace
{
    struct KernelBaseTestConfig
    {
        static constexpr std::size_t PageSizeBytes = 4096;
        static constexpr DWORD CustomErrorCode = 0x20001234U;
    };
} // namespace

TEST(KernelBaseTimeAndSystem, TickCountQpcPreciseTimeAndSystemInfo)
{
    auto fnTick = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnGetTickCount64>("GetTickCount64");
    auto fnQpc = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnQueryPerformanceCounter>(
        "QueryPerformanceCounter");
    auto fnFreq = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnQueryPerformanceFrequency>(
        "QueryPerformanceFrequency");
    auto fnPrecise = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnGetSystemTimePreciseAsFileTime>(
        "GetSystemTimePreciseAsFileTime");
    auto fnSysInfo = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnGetNativeSystemInfo>(
        "GetNativeSystemInfo");

    ASSERT_TRUE(fnTick.has_value());
    ASSERT_TRUE(fnQpc.has_value());
    ASSERT_TRUE(fnFreq.has_value());
    ASSERT_TRUE(fnPrecise.has_value());
    ASSERT_TRUE(fnSysInfo.has_value());

    const std::uint64_t t1 = (*fnTick)();
    EXPECT_GT(t1, 0ULL);

    LARGE_INTEGER freq{};
    LARGE_INTEGER c1{};
    LARGE_INTEGER c2{};
    ASSERT_NE((*fnFreq)(&freq), 0);
    EXPECT_GT(freq.QuadPart, 0LL);
    ASSERT_NE((*fnQpc)(&c1), 0);
    ASSERT_NE((*fnQpc)(&c2), 0);
    EXPECT_GE(c2.QuadPart, c1.QuadPart);

    FILETIME ft{};
    (*fnPrecise)(&ft);
    EXPECT_TRUE(ft.dwHighDateTime > 0U || ft.dwLowDateTime > 0U);

    SYSTEM_INFO si{};
    (*fnSysInfo)(&si);
    EXPECT_EQ(si.dwPageSize, static_cast<DWORD>(KernelBaseTestConfig::PageSizeBytes));
    EXPECT_GT(si.dwNumberOfProcessors, 0U);
}

TEST(KernelBaseMemoryAndSync, VirtualMemoryEventMutexAndLastError)
{
    auto fnAlloc = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnVirtualAlloc>("VirtualAlloc");
    auto fnProtect = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnVirtualProtect>("VirtualProtect");
    auto fnQuery = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnVirtualQuery>("VirtualQuery");
    auto fnFree = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnVirtualFree>("VirtualFree");
    auto fnSetErr = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnSetLastError>("SetLastError");
    auto fnGetErr = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnGetLastError>("GetLastError");

    ASSERT_TRUE(fnAlloc.has_value());
    ASSERT_TRUE(fnProtect.has_value());
    ASSERT_TRUE(fnQuery.has_value());
    ASSERT_TRUE(fnFree.has_value());
    ASSERT_TRUE(fnSetErr.has_value());
    ASSERT_TRUE(fnGetErr.has_value());

    (*fnSetErr)(KernelBaseTestConfig::CustomErrorCode);
    EXPECT_EQ((*fnGetErr)(), KernelBaseTestConfig::CustomErrorCode);

    void* mem = (*fnAlloc)(nullptr, KernelBaseTestConfig::PageSizeBytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    ASSERT_NE(mem, nullptr);

    MEMORY_BASIC_INFORMATION mbi{};
    EXPECT_EQ((*fnQuery)(mem, &mbi, sizeof(mbi)), sizeof(mbi));
    EXPECT_EQ(mbi.Protect, static_cast<DWORD>(PAGE_READWRITE));

    DWORD oldProt{ 0 };
    EXPECT_NE((*fnProtect)(mem, KernelBaseTestConfig::PageSizeBytes, PAGE_READONLY, &oldProt), 0);
    EXPECT_EQ(oldProt, static_cast<DWORD>(PAGE_READWRITE));

    EXPECT_NE((*fnFree)(mem, 0, MEM_RELEASE), 0);

    auto fnCreateEv = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnCreateEventExW>("CreateEventExW");
    auto fnSetEv = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnSetEvent>("SetEvent");
    auto fnResetEv = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnResetEvent>("ResetEvent");
    auto fnWait = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnWaitForSingleObjectEx>(
        "WaitForSingleObjectEx");
    ASSERT_TRUE(fnCreateEv.has_value());
    ASSERT_TRUE(fnSetEv.has_value());
    ASSERT_TRUE(fnResetEv.has_value());
    ASSERT_TRUE(fnWait.has_value());

    CbNt::Testing::UniqueWin32Handle ev{ (*fnCreateEv)(
        nullptr, nullptr, CREATE_EVENT_MANUAL_RESET, EVENT_ALL_ACCESS) };
    ASSERT_TRUE(static_cast<bool>(ev));
    EXPECT_EQ((*fnWait)(ev.Get(), 0U, FALSE), static_cast<DWORD>(WAIT_TIMEOUT));
    EXPECT_NE((*fnSetEv)(ev.Get()), 0);
    EXPECT_EQ((*fnWait)(ev.Get(), 0U, FALSE), static_cast<DWORD>(WAIT_OBJECT_0));
    EXPECT_NE((*fnResetEv)(ev.Get()), 0);
    EXPECT_EQ((*fnWait)(ev.Get(), 0U, FALSE), static_cast<DWORD>(WAIT_TIMEOUT));
}

TEST(KernelBaseStringAndPath, UtfConversionCompareOrdinalAndPathCanonicalize)
{
    auto fnCmp = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnCompareStringOrdinal>(
        "CompareStringOrdinal");
    auto fnMbToWc = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnMultiByteToWideChar>(
        "MultiByteToWideChar");
    auto fnWcToMb = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnWideCharToMultiByte>(
        "WideCharToMultiByte");
    auto fnCanon = CbNt::KernelBase::Resolve<CbNt::KernelBase::TFnPathCchCanonicalizeEx>(
        "PathCchCanonicalizeEx");

    ASSERT_TRUE(fnCmp.has_value());
    ASSERT_TRUE(fnMbToWc.has_value());
    ASSERT_TRUE(fnWcToMb.has_value());
    ASSERT_TRUE(fnCanon.has_value());

    EXPECT_EQ((*fnCmp)(L"CBNT", -1, L"cbnt", -1, TRUE), CSTR_EQUAL);
    EXPECT_NE((*fnCmp)(L"CBNT", -1, L"cbnt", -1, FALSE), CSTR_EQUAL);

    const std::string utf8{ "CBNT-Test" };
    std::array<wchar_t, 64> wideBuf{};
    const int wLen = (*fnMbToWc)(
        CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), wideBuf.data(), static_cast<int>(wideBuf.size()));
    ASSERT_EQ(wLen, static_cast<int>(utf8.size()));

    std::array<char, 64> roundTrip{};
    const int aLen = (*fnWcToMb)(
        CP_UTF8, 0, wideBuf.data(), wLen, roundTrip.data(), static_cast<int>(roundTrip.size()), nullptr, nullptr);
    ASSERT_EQ(aLen, static_cast<int>(utf8.size()));
    EXPECT_EQ(std::string(roundTrip.data(), static_cast<std::size_t>(aLen)), utf8);

    std::array<wchar_t, 128> pathOut{};
    const HRESULT hr = (*fnCanon)(pathOut.data(), pathOut.size(), LR"(C:\Windows\System32\..\System32\ntdll.dll)", 0);
    ASSERT_HRESULT_SUCCEEDED(hr);
    EXPECT_EQ(std::wstring{ pathOut.data() }, LR"(C:\Windows\System32\ntdll.dll)");
}
