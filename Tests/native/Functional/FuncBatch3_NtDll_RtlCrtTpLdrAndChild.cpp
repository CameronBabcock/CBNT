/// @file FuncBatch3_NtDll_RtlCrtTpLdrAndChild.cpp
/// @brief End-to-end functional Google Tests for ntdll.dll (Part 2 of 2):
///        Rtl* strings, UTF-8/GUID/int conversions, private heaps, bitmaps, CRC32 & LZNT1 compression,
///        SRW/CS/CV sync, SID/ACL/SD security, TimeFields/Epoch/IPv4/IPv6/NtStatus/Version/Path/Random,
///        Tp* native threadpool, Ldr* queries, MD4/MD5/A_SHA1 exact test vectors, and ntdll CRT exports.

#include <gtest/gtest.h>
#include "../Common/OutcomeAssertions.h"

#include "../Common/SubsystemFixtures.h"
#include "../Common/TestFixtures.h"
#include "Native/WindowsNative.h"

#include <array>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

using namespace CbNt::Testing;

std::atomic<int> g_ntTpCount{ 0 };
VOID NTAPI NtTpWorkCb(void*, void* ctx, void*) noexcept
{
    auto* c = static_cast<std::atomic<int>*>(ctx);
    if (c != nullptr) c->fetch_add(1);
}
VOID NTAPI NtTpTimerCb(void*, void* ctx, void*) noexcept
{
    auto* c = static_cast<std::atomic<int>*>(ctx);
    if (c != nullptr) c->fetch_add(10);
}
VOID NTAPI NtTpWaitCb(void*, void* ctx, void*, std::uint32_t) noexcept
{
    auto* c = static_cast<std::atomic<int>*>(ctx);
    if (c != nullptr) c->fetch_add(100);
}
VOID NTAPI NtTpSimpleCb(void*, void* ctx) noexcept
{
    auto* c = static_cast<std::atomic<int>*>(ctx);
    if (c != nullptr) c->fetch_add(1000);
}

int __cdecl NtCrtCmpI32(const void* a, const void* b) noexcept
{
    const auto va = *static_cast<const std::int32_t*>(a);
    const auto vb = *static_cast<const std::int32_t*>(b);
    return (va < vb) ? -1 : ((va > vb) ? 1 : 0);
}

int __cdecl NtCrtCmpI32Ctx(void*, const void* a, const void* b) noexcept
{
    return NtCrtCmpI32(a, b);
}

} // namespace

TEST(Func_NtDll_RtlCrtTpLdr, RtlStringsHeapBitmapCompressionSyncSecurityTimeAndNetwork)
{
    // 1. Rtl* Strings, UTF-8, Integer, GUID
    {
        UnicodeString u1{}, u2{};
        static_cast<void>(InvokeRtlInitUnicodeString(&u1, L"CbNtAlpha"));
        EXPECT_EQ(u1.length, 18U);
        EXPECT_TRUE(IsNtSuccess(InvokeRtlInitUnicodeStringEx(&u2, L"cbntalpha").value()));
        EXPECT_NE(InvokeRtlEqualUnicodeString(&u1, &u2, 1U).value(), 0U);
        EXPECT_EQ(InvokeRtlEqualUnicodeString(&u1, &u2, 0U).value(), 0U);
        EXPECT_EQ(InvokeRtlCompareUnicodeString(&u1, &u2, 1U).value(), 0);
        EXPECT_EQ(InvokeRtlUpcaseUnicodeChar(L'a').value(), L'A');

        UnicodeString upfx{};
        static_cast<void>(InvokeRtlInitUnicodeString(&upfx, L"CbNt"));
        EXPECT_NE(InvokeRtlPrefixUnicodeString(&upfx, &u1, 0U).value(), 0U);
        std::uint32_t hval = 0U;
        EXPECT_TRUE(IsNtSuccess(InvokeRtlHashUnicodeString(&u1, 0U, 0U, &hval).value()));
        EXPECT_NE(hval, 0U);

        wchar_t dstBuf[64]{};
        UnicodeString udst{ 0U, sizeof(dstBuf), dstBuf };
        static_cast<void>(InvokeRtlCopyUnicodeString(&udst, &upfx));
        EXPECT_TRUE(IsNtSuccess(InvokeRtlAppendUnicodeToString(&udst, L"_").value()));
        EXPECT_TRUE(IsNtSuccess(InvokeRtlAppendUnicodeStringToString(&udst, &upfx).value()));
        EXPECT_EQ(udst.length, 18U);

        UnicodeString upStr{}, dnStr{};
        EXPECT_TRUE(IsNtSuccess(InvokeRtlUpcaseUnicodeString(&upStr, &u1, 1U).value()));
        EXPECT_EQ(std::wcsncmp(upStr.buffer, L"CBNTALPHA", 9U), 0);
        static_cast<void>(InvokeRtlFreeUnicodeString(&upStr));
        EXPECT_TRUE(IsNtSuccess(InvokeRtlDowncaseUnicodeString(&dnStr, &u1, 1U).value()));
        EXPECT_EQ(std::wcsncmp(dnStr.buffer, L"cbntalpha", 9U), 0);
        static_cast<void>(InvokeRtlFreeUnicodeString(&dnStr));

        AnsiString a1{}, a2{}, a3{};
        static_cast<void>(InvokeRtlInitAnsiString(&a1, "CbNt"));
        EXPECT_TRUE(IsNtSuccess(InvokeRtlInitAnsiStringEx(&a2, "CbNt").value()));
        static_cast<void>(InvokeRtlInitString(&a3, "CbNt"));
        EXPECT_NE(InvokeRtlEqualString(&a1, &a2, 0U).value(), 0U);
        EXPECT_EQ(InvokeRtlCompareString(&a1, &a3, 0U).value(), static_cast<NtStatus>(0U));

        AnsiString convA{};
        EXPECT_TRUE(IsNtSuccess(InvokeRtlUnicodeStringToAnsiString(&convA, &u1, 1U).value()));
        EXPECT_EQ(std::strncmp(convA.buffer, "CbNtAlpha", 9U), 0);
        UnicodeString convU{};
        EXPECT_TRUE(IsNtSuccess(InvokeRtlAnsiStringToUnicodeString(&convU, &convA, 1U).value()));
        EXPECT_NE(InvokeRtlEqualUnicodeString(&convU, &u1, 0U).value(), 0U);
        static_cast<void>(InvokeRtlFreeAnsiString(&convA));
        static_cast<void>(InvokeRtlFreeUnicodeString(&convU));

        char utf8[32]{};
        std::uint32_t utf8Len = 0U;
        EXPECT_TRUE(IsNtSuccess(InvokeRtlUnicodeToUTF8N(utf8, sizeof(utf8), &utf8Len, L"Hello", 10U).value()));
        EXPECT_EQ(utf8Len, 5U);
        EXPECT_EQ(std::memcmp(utf8, "Hello", 5U), 0);
        wchar_t backW[16]{};
        std::uint32_t backBytes = 0U;
        EXPECT_TRUE(IsNtSuccess(InvokeRtlUTF8ToUnicodeN(backW, sizeof(backW), &backBytes, utf8, utf8Len).value()));
        EXPECT_EQ(backBytes, 10U);
        EXPECT_EQ(std::wmemcmp(backW, L"Hello", 5U), 0);

        wchar_t numBuf[32]{};
        UnicodeString unum{ 0U, sizeof(numBuf), numBuf };
        EXPECT_TRUE(IsNtSuccess(InvokeRtlIntegerToUnicodeString(12345U, 10U, &unum).value()));
        std::uint32_t parsed = 0U;
        EXPECT_TRUE(IsNtSuccess(InvokeRtlUnicodeStringToInteger(&unum, 10U, &parsed).value()));
        EXPECT_EQ(parsed, 12345U);
        EXPECT_TRUE(IsNtSuccess(InvokeRtlInt64ToUnicodeString(9876543210ULL, 10U, &unum).value()));
        EXPECT_EQ(std::wcsncmp(unum.buffer, L"9876543210", 10U), 0);

        GUID gIn{ 0x11223344U, 0x5566U, 0x7788U, { 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x01U } };
        UnicodeString gStr{};
        EXPECT_TRUE(IsNtSuccess(InvokeRtlStringFromGUID(&gIn, &gStr).value()));
        GUID gOut{};
        EXPECT_TRUE(IsNtSuccess(InvokeRtlGUIDFromString(&gStr, &gOut).value()));
        EXPECT_EQ(std::memcmp(&gIn, &gOut, sizeof(GUID)), 0);
        static_cast<void>(InvokeRtlFreeUnicodeString(&gStr));
    }

    // 2. Rtl* Private Heap, Bitmap, CRC32 & LZNT1 Compression round-trip
    {
        void* hh = InvokeRtlCreateHeap(0x00000002UL, nullptr, 65536U, 4096U, nullptr, nullptr).value();
        ASSERT_NE(hh, nullptr);
        void* blk = InvokeRtlAllocateHeap(hh, 0x00000008UL, 128U).value();
        ASSERT_NE(blk, nullptr);
        EXPECT_EQ(InvokeRtlSizeHeap(hh, 0U, blk).value(), 128U);
        EXPECT_NE(InvokeRtlValidateHeap(hh, 0U, blk).value(), 0U);
        blk = InvokeRtlReAllocateHeap(hh, 0x00000008UL, blk, 256U).value();
        ASSERT_NE(blk, nullptr);
        EXPECT_EQ(InvokeRtlSizeHeap(hh, 0U, blk).value(), 256U);
        CbNt::Testing::ExpectLowByteTrue(InvokeRtlLockHeap(hh), "InvokeRtlLockHeap");
        CbNt::Testing::ExpectLowByteTrue(InvokeRtlUnlockHeap(hh), "InvokeRtlUnlockHeap");
        EXPECT_NE(InvokeRtlFreeHeap(hh, 0U, blk).value(), 0U);
        CbNt::Testing::ExpectValNe(InvokeRtlCompactHeap(hh, 0U), 0xFFFFFFFFFFFFFFFFULL, "InvokeRtlCompactHeap");
        EXPECT_EQ(InvokeRtlDestroyHeap(hh).value(), nullptr);

        std::array<std::uint32_t, 4U> bmWords{};
        RtlBitmap bm{};
        static_cast<void>(InvokeRtlInitializeBitMap(&bm, bmWords.data(), 128U));
        static_cast<void>(InvokeRtlClearAllBits(std::bit_cast<ULongPtr>(&bm)));
        EXPECT_EQ(InvokeRtlNumberOfSetBits(&bm).value(), 0U);
        EXPECT_EQ(InvokeRtlNumberOfClearBits(&bm).value(), 128U);
        static_cast<void>(InvokeRtlSetBits(&bm, 10U, 6U));
        EXPECT_NE(InvokeRtlAreBitsSet(&bm, 10U, 6U).value(), 0U);
        EXPECT_NE(InvokeRtlAreBitsClear(&bm, 20U, 8U).value(), 0U);
        EXPECT_EQ(InvokeRtlNumberOfSetBits(&bm).value(), 6U);
        EXPECT_EQ(InvokeRtlFindSetBits(&bm, 6U, 0U).value(), 10U);
        EXPECT_EQ(InvokeRtlFindSetBitsAndClear(&bm, 6U, 0U).value(), 10U);
        EXPECT_EQ(InvokeRtlNumberOfSetBits(&bm).value(), 0U);
        EXPECT_EQ(InvokeRtlFindClearBitsAndSet(&bm, 4U, 0U).value(), 0U);
        static_cast<void>(InvokeRtlSetAllBits(&bm));
        EXPECT_EQ(InvokeRtlNumberOfSetBits(&bm).value(), 128U);
        static_cast<void>(InvokeRtlClearBits(&bm, 0U, 128U));

        const char crcSrc[] = "123456789";
        EXPECT_EQ(InvokeRtlComputeCrc32(0U, crcSrc, 9U).value(), 0xCBF43926U);

        std::uint32_t cWs = 0U, fWs = 0U;
        ASSERT_TRUE(IsNtSuccess(InvokeRtlGetCompressionWorkSpaceSize(COMPRESSION_FORMAT_LZNT1, &cWs, &fWs).value()));
        std::vector<std::uint8_t> ws(cWs);
        std::vector<std::uint8_t> raw(256U, static_cast<std::uint8_t>('Z'));
        std::vector<std::uint8_t> comp(512U);
        std::uint32_t compSz = 0U;
        ASSERT_TRUE(IsNtSuccess(InvokeRtlCompressBuffer(
            COMPRESSION_FORMAT_LZNT1, raw.data(), 256U,
            comp.data(), static_cast<std::uint32_t>(comp.size()), 4096U, &compSz, ws.data()).value()));
        EXPECT_LT(compSz, 256U);
        std::vector<std::uint8_t> decomp(256U);
        std::uint32_t decompSz = 0U;
        ASSERT_TRUE(IsNtSuccess(InvokeRtlDecompressBuffer(
            COMPRESSION_FORMAT_LZNT1, decomp.data(), 256U, comp.data(), compSz, &decompSz).value()));
        EXPECT_EQ(decompSz, 256U);
        EXPECT_EQ(std::memcmp(decomp.data(), raw.data(), 256U), 0);
    }

    // 3. Rtl* Sync, Security, Time, IPv4/IPv6, Error, Version, Path, Random
    {
        RtlSrwLock srw{};
        static_cast<void>(InvokeRtlInitializeSRWLock(&srw));
        static_cast<void>(InvokeRtlAcquireSRWLockExclusive(&srw));
        EXPECT_EQ(InvokeRtlTryAcquireSRWLockShared(&srw).value(), 0U);
        static_cast<void>(InvokeRtlReleaseSRWLockExclusive(&srw));
        EXPECT_NE(InvokeRtlTryAcquireSRWLockExclusive(&srw).value(), 0U);
        static_cast<void>(InvokeRtlReleaseSRWLockExclusive(&srw));
        static_cast<void>(InvokeRtlAcquireSRWLockShared(&srw));
        static_cast<void>(InvokeRtlReleaseSRWLockShared(&srw));

        RtlCriticalSection cs{};
        EXPECT_TRUE(IsNtSuccess(InvokeRtlInitializeCriticalSection(&cs).value()));
        EXPECT_NE(InvokeRtlTryEnterCriticalSection(&cs).value(), 0U);
        CbNt::Testing::ExpectNtOk(InvokeRtlLeaveCriticalSection(&cs), "InvokeRtlLeaveCriticalSection");
        EXPECT_TRUE(IsNtSuccess(InvokeRtlEnterCriticalSection(&cs).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeRtlLeaveCriticalSection(&cs).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeRtlDeleteCriticalSection(&cs).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeRtlInitializeCriticalSectionAndSpinCount(&cs, 200U).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeRtlDeleteCriticalSection(&cs).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeRtlInitializeCriticalSectionEx(&cs, 100U, 0U).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeRtlDeleteCriticalSection(&cs).value()));

        RtlConditionVariable cv{};
        static_cast<void>(InvokeRtlInitializeConditionVariable(&cv));
        static_cast<void>(InvokeRtlWakeConditionVariable(&cv));
        static_cast<void>(InvokeRtlWakeAllConditionVariable(&cv));

        // SID / ACL / SD round-trip
        std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> sidBuf{}, sidCopy{};
        SID_IDENTIFIER_AUTHORITY auth = SECURITY_WORLD_SID_AUTHORITY;
        ASSERT_TRUE(IsNtSuccess(InvokeRtlInitializeSid(std::bit_cast<ULongPtr>(sidBuf.data()), &auth, 1U).value()));
        std::uint32_t zeroRid = 0U;
        std::memcpy(sidBuf.data() + 8U, &zeroRid, 4U);
        EXPECT_NE(InvokeRtlValidSid(sidBuf.data()).value(), 0U);
        EXPECT_EQ(InvokeRtlLengthSid(sidBuf.data()).value(), 12U);
        EXPECT_TRUE(IsNtSuccess(InvokeRtlCopySid(static_cast<std::uint32_t>(sidCopy.size()), sidCopy.data(), sidBuf.data()).value()));
        EXPECT_NE(InvokeRtlEqualSid(sidBuf.data(), sidCopy.data()).value(), 0U);
        UnicodeString sidStr{};
        EXPECT_TRUE(IsNtSuccess(InvokeRtlConvertSidToUnicodeString(&sidStr, sidBuf.data(), 1U).value()));
        EXPECT_EQ(std::wcsncmp(sidStr.buffer, L"S-1-1-0", 7U), 0);
        static_cast<void>(InvokeRtlFreeUnicodeString(&sidStr));

        std::array<std::uint8_t, 256U> aclBuf{};
        EXPECT_TRUE(IsNtSuccess(InvokeRtlCreateAcl(aclBuf.data(), 256U, ACL_REVISION).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeRtlAddAccessAllowedAce(aclBuf.data(), ACL_REVISION, GENERIC_READ, sidBuf.data()).value()));
        SECURITY_DESCRIPTOR sd{};
        EXPECT_TRUE(IsNtSuccess(InvokeRtlCreateSecurityDescriptor(&sd, SECURITY_DESCRIPTOR_REVISION).value()));
        EXPECT_TRUE(IsNtSuccess(InvokeRtlSetDaclSecurityDescriptor(&sd, 1U, aclBuf.data(), 0U).value()));
        EXPECT_NE(InvokeRtlValidSecurityDescriptor(&sd).value(), 0U);
        EXPECT_GT(InvokeRtlLengthSecurityDescriptor(&sd).value(), 0U);

        // TimeFields + Epoch + IPv4/IPv6 + NtStatus + Version + DosPath + Random
        LARGE_INTEGER ntTime{};
        static_cast<void>(InvokeRtlSecondsSince1970ToTime(1767225600U, &ntTime));
        std::uint32_t secBack = 0U;
        EXPECT_NE(InvokeRtlTimeToSecondsSince1970(&ntTime, &secBack).value(), 0U);
        EXPECT_EQ(secBack, 1767225600U);
        struct RtlTimeFields { std::int16_t y, mo, d, h, mi, s, ms, wd; };
        RtlTimeFields tf{};
        CbNt::Testing::ExpectVoidAbiCall(InvokeRtlTimeToTimeFields(&ntTime, &tf), "InvokeRtlTimeToTimeFields");
        EXPECT_EQ(tf.y, 2026); EXPECT_EQ(tf.mo, 1); EXPECT_EQ(tf.d, 1);
        LARGE_INTEGER backTime{};
        EXPECT_NE(InvokeRtlTimeFieldsToTime(&tf, &backTime).value(), 0U);
        EXPECT_EQ(backTime.QuadPart, ntTime.QuadPart);

        std::uint8_t ip4[4] = { 127U, 0U, 0U, 1U };
        wchar_t ipBuf[64]{};
        EXPECT_NE(InvokeRtlIpv4AddressToStringW(ip4, ipBuf).value(), nullptr);
        EXPECT_STREQ(ipBuf, L"127.0.0.1");
        const wchar_t* term = nullptr;
        std::uint8_t ip4Out[4]{};
        EXPECT_TRUE(IsNtSuccess(InvokeRtlIpv4StringToAddressW(ipBuf, 1U, &term, ip4Out).value()));
        EXPECT_EQ(std::memcmp(ip4, ip4Out, 4U), 0);

        std::array<std::uint8_t, 16U> ip6{};
        ip6[15] = 1U;
        EXPECT_NE(InvokeRtlIpv6AddressToStringW(ip6.data(), ipBuf).value(), nullptr);
        EXPECT_STREQ(ipBuf, L"::1");
        std::array<std::uint8_t, 16U> ip6Out{};
        EXPECT_TRUE(IsNtSuccess(InvokeRtlIpv6StringToAddressW(ipBuf, &term, ip6Out.data()).value()));
        EXPECT_EQ(std::memcmp(ip6.data(), ip6Out.data(), 16U), 0);

        EXPECT_EQ(InvokeRtlNtStatusToDosError(static_cast<NtStatus>(0xC0000022UL)).value(), static_cast<std::uint32_t>(ERROR_ACCESS_DENIED));
        EXPECT_EQ(InvokeRtlNtStatusToDosErrorNoTeb(static_cast<NtStatus>(0xC0000022UL)).value(), static_cast<std::uint32_t>(ERROR_ACCESS_DENIED));
        OSVERSIONINFOW osvi{};
        osvi.dwOSVersionInfoSize = sizeof(osvi);
        EXPECT_TRUE(IsNtSuccess(InvokeRtlGetVersion(&osvi).value()));
        EXPECT_GE(osvi.dwMajorVersion, 10U);
        UnicodeString ntOut{};
        EXPECT_NE(InvokeRtlDosPathNameToNtPathName_U(L"C:\\Windows", &ntOut, nullptr, nullptr).value(), 0U);
        static_cast<void>(InvokeRtlFreeUnicodeString(&ntOut));
        wchar_t dosPath[] = L"C:\\Windows";
        CbNt::Testing::ExpectValEq(InvokeRtlDetermineDosPathNameType_U(dosPath), 2U, "InvokeRtlDetermineDosPathNameType_U");
        std::uint32_t seed = 12345U;
        CbNt::Testing::ExpectValNe(InvokeRtlRandomEx(&seed), 0ULL, "InvokeRtlRandomEx");
    }
}

TEST(Func_NtDll_RtlCrtTpLdr, NativeThreadPoolLdrCryptoHashesAndNtCrtExports)
{
    // 1. Native Tp* Threadpool
    {
        void* pool = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeTpAllocPool(std::bit_cast<ULongPtr>(&pool), nullptr).value()));
        void* cg = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeTpAllocCleanupGroup(&cg).value()));

        g_ntTpCount.store(0);
        void* wk = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeTpAllocWork(&wk, std::bit_cast<void*>(&NtTpWorkCb), &g_ntTpCount, nullptr).value()));
        static_cast<void>(InvokeTpPostWork(wk));
        static_cast<void>(InvokeTpWaitForWork(wk, 0U));
        static_cast<void>(InvokeTpReleaseWork(wk));

        void* tm = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeTpAllocTimer(&tm, std::bit_cast<void*>(&NtTpTimerCb), &g_ntTpCount, nullptr).value()));
        LARGE_INTEGER due{};
        due.QuadPart = -10000LL;
        static_cast<void>(InvokeTpSetTimer(tm, &due, 0U, 0U));
        ::Sleep(30U);
        static_cast<void>(InvokeTpWaitForTimer(tm, 0U));
        static_cast<void>(InvokeTpReleaseTimer(tm));

        ScopedSyncEvent ev(true, true);
        void* wt = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeTpAllocWait(&wt, std::bit_cast<void*>(&NtTpWaitCb), &g_ntTpCount, nullptr).value()));
        static_cast<void>(InvokeTpSetWait(wt, ev.Get(), nullptr));
        ::Sleep(30U);
        static_cast<void>(InvokeTpWaitForWait(wt, 0U));
        static_cast<void>(InvokeTpReleaseWait(wt));

        ASSERT_TRUE(IsNtSuccess(InvokeTpSimpleTryPost(std::bit_cast<void*>(&NtTpSimpleCb), &g_ntTpCount, nullptr).value()));
        for (int i = 0; i < 100 && g_ntTpCount.load() < 1111; ++i)
        {
            ::Sleep(5U);
        }
        EXPECT_EQ(g_ntTpCount.load(), 1111);

        static_cast<void>(InvokeTpReleaseCleanupGroup(cg));
        static_cast<void>(InvokeTpReleasePool(pool));
    }

    // 2. Ldr* module & procedure lookup
    {
        UnicodeString dllName{};
        static_cast<void>(InvokeRtlInitUnicodeString(&dllName, L"ntdll.dll"));
        void* hMod = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeLdrGetDllHandle(nullptr, nullptr, &dllName, &hMod).value()));
        ASSERT_NE(hMod, nullptr);
        AnsiString procName{};
        static_cast<void>(InvokeRtlInitAnsiString(&procName, "NtClose"));
        void* fnAddr = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeLdrGetProcedureAddress(hMod, &procName, 0U, &fnAddr).value()));
        EXPECT_NE(fnAddr, nullptr);

        UnicodeString verName{};
        static_cast<void>(InvokeRtlInitUnicodeString(&verName, L"version.dll"));
        void* hVer = nullptr;
        ASSERT_TRUE(IsNtSuccess(InvokeLdrLoadDll(nullptr, nullptr, &verName, &hVer).value()));
        ASSERT_NE(hVer, nullptr);
        EXPECT_TRUE(IsNtSuccess(InvokeLdrUnloadDll(hVer).value()));
    }

    // 3. Exact NIST / RFC crypto test vectors: MD5("abc"), MD4("abc"), A_SHA1("abc")
    {
        struct MdCtx { std::uint32_t i[2]; std::uint32_t buf[4]; std::uint8_t in[64]; std::uint8_t digest[16]; };
        MdCtx md5{};
        CbNt::Testing::ExpectVoidAbiCall(InvokeMD5Init(&md5), "InvokeMD5Init");
        CbNt::Testing::ExpectVoidAbiCall(InvokeMD5Update(&md5, "abc", 3U), "InvokeMD5Update");
        CbNt::Testing::ExpectVoidAbiCall(InvokeMD5Final(&md5), "InvokeMD5Final");
        // RFC 1321 MD5("abc") = 90 01 50 98 3c d2 4f b0 d6 96 3f 7d 28 e1 7f 72
        EXPECT_EQ(md5.digest[0], 0x90U);
        EXPECT_EQ(md5.digest[1], 0x01U);
        EXPECT_EQ(md5.digest[2], 0x50U);
        EXPECT_EQ(md5.digest[15], 0x72U);

        MdCtx md4{};
        CbNt::Testing::ExpectVoidAbiCall(InvokeMD4Init(&md4), "InvokeMD4Init");
        CbNt::Testing::ExpectVoidAbiCall(InvokeMD4Update(&md4, "abc", 3U), "InvokeMD4Update");
        CbNt::Testing::ExpectVoidAbiCall(InvokeMD4Final(&md4), "InvokeMD4Final");
        // RFC 1320 MD4("abc") = a4 48 01 7a af 21 d8 52 5f c1 0a e8 7a a6 72 9d
        EXPECT_EQ(md4.digest[0], 0xA4U);
        EXPECT_EQ(md4.digest[1], 0x48U);
        EXPECT_EQ(md4.digest[15], 0x9DU);

        std::array<std::uint8_t, 128U> shaCtx{};
        std::array<std::uint32_t, 5U> shaOut{};
        CbNt::Testing::ExpectVoidAbiCall(InvokeA_SHAInit(shaCtx.data()), "InvokeA_SHAInit");
        CbNt::Testing::ExpectVoidAbiCall(InvokeA_SHAUpdate(shaCtx.data(), "abc", std::bit_cast<const void*>(static_cast<std::uintptr_t>(3U))), "InvokeA_SHAUpdate");
        CbNt::Testing::ExpectVoidAbiCall(InvokeA_SHAFinal(shaCtx.data(), shaOut.data()), "InvokeA_SHAFinal");
        // FIPS 180-4 SHA-1("abc") = a9 99 3e 36 ...
        const auto* shaBytes = std::bit_cast<const std::uint8_t*>(shaOut.data());
        EXPECT_EQ(shaBytes[0], 0xA9U);
        EXPECT_EQ(shaBytes[1], 0x99U);
        EXPECT_EQ(shaBytes[2], 0x3EU);
        EXPECT_EQ(shaBytes[3], 0x36U);
    }

    // 4. ntdll.dll CRT exports (math, ctype, mem, str, wcs, int formatting/parsing, qsort/bsearch)
    {
        EXPECT_EQ(Invokeabs(-7).value(), 7);
        EXPECT_EQ(Invokelabs(-9).value(), 9);
        EXPECT_NEAR(Invokesqrt(16.0).value(), 4.0, 1e-12);
        EXPECT_NEAR(Invokepow(2.0, 8.0).value(), 256.0, 1e-12);
        EXPECT_NEAR(Invokefabs(-3.5).value(), 3.5, 1e-12);
        EXPECT_NEAR(Invokeceil(2.1).value(), 3.0, 1e-12);
        EXPECT_NEAR(Invokefloor(2.9).value(), 2.0, 1e-12);
        EXPECT_NEAR(Invokesin(0.0).value(), 0.0, 1e-12);
        EXPECT_NEAR(Invokecos(0.0).value(), 1.0, 1e-12);
        EXPECT_NEAR(Invokelog(1.0).value(), 0.0, 1e-12);
        EXPECT_NEAR(Invokeatan(0.0).value(), 0.0, 1e-12);
        EXPECT_NEAR(Invokeatan2(0.0, 1.0).value(), 0.0, 1e-12);

        EXPECT_NE(Invoke_isascii('A').value(), 0);
        EXPECT_EQ(Invoke_toascii(0xC1).value(), 0x41);
        EXPECT_NE(Invoke_iscsym('a').value(), 0);
        EXPECT_NE(Invoke_iscsymf('_').value(), 0);
        EXPECT_NE(Invokeisalnum('a').value(), 0);
        EXPECT_NE(Invokeisalpha('Z').value(), 0);
        EXPECT_NE(Invokeiscntrl('\n').value(), 0);
        EXPECT_NE(Invokeisdigit('5').value(), 0);
        EXPECT_NE(Invokeisgraph('!').value(), 0);
        EXPECT_NE(Invokeislower('q').value(), 0);
        EXPECT_NE(Invokeisprint(' ').value(), 0);
        EXPECT_NE(Invokeispunct('.').value(), 0);
        EXPECT_NE(Invokeisspace(' ').value(), 0);
        EXPECT_NE(Invokeisupper('Q').value(), 0);
        EXPECT_NE(Invokeisxdigit('F').value(), 0);
        EXPECT_NE(Invokeiswalnum(L'a').value(), 0);
        EXPECT_NE(Invokeiswalpha(L'Z').value(), 0);
        EXPECT_NE(Invokeiswascii(L'A').value(), 0);
        EXPECT_NE(Invokeiswdigit(L'9').value(), 0);
        EXPECT_NE(Invokeiswgraph(L'!').value(), 0);
        EXPECT_NE(Invokeiswlower(L'a').value(), 0);
        EXPECT_NE(Invokeiswprint(L'A').value(), 0);
        EXPECT_NE(Invokeiswspace(L' ').value(), 0);
        EXPECT_NE(Invokeiswxdigit(L'F').value(), 0);
        EXPECT_NE(Invokeiswctype(L'A', 0x0001U).value(), 0);

        char buf[64]{};
        wchar_t wbuf[64]{};
        EXPECT_EQ(Invoke_itoa(42, buf, 10).value(), buf); EXPECT_STREQ(buf, "42");
        EXPECT_EQ(Invoke_itoa_s(43, buf, 64U, 10).value(), 0); EXPECT_STREQ(buf, "43");
        EXPECT_EQ(Invoke_ltoa(-12, buf, 10).value(), buf); EXPECT_STREQ(buf, "-12");
        EXPECT_EQ(Invoke_ltoa_s(-13, buf, 64U, 10).value(), 0);
        EXPECT_EQ(Invoke_ultoa(99U, buf, 10).value(), buf); EXPECT_STREQ(buf, "99");
        EXPECT_EQ(Invoke_ultoa_s(100U, buf, 64U, 10).value(), 0);
        EXPECT_EQ(Invoke_i64toa(123456LL, buf, 10).value(), buf);
        EXPECT_EQ(Invoke_i64toa_s(123456LL, buf, 64U, 10).value(), 0);
        EXPECT_EQ(Invoke_ui64toa(654321ULL, buf, 10).value(), buf);
        EXPECT_EQ(Invoke_ui64toa_s(654321ULL, buf, 64U, 10).value(), 0);
        EXPECT_EQ(Invoke_itow(42, wbuf, 10).value(), wbuf); EXPECT_STREQ(wbuf, L"42");
        EXPECT_EQ(Invoke_itow_s(43, wbuf, 64U, 10).value(), 0);
        EXPECT_EQ(Invoke_ltow(44, wbuf, 10).value(), wbuf);
        EXPECT_EQ(Invoke_ltow_s(45, wbuf, 64U, 10).value(), 0);
        EXPECT_EQ(Invoke_ultow(46U, wbuf, 10).value(), wbuf);
        EXPECT_EQ(Invoke_ultow_s(47U, wbuf, 64U, 10).value(), 0);
        EXPECT_EQ(Invoke_i64tow(48LL, wbuf, 10).value(), wbuf);
        EXPECT_EQ(Invoke_i64tow_s(49LL, wbuf, 64U, 10).value(), 0);
        EXPECT_EQ(Invoke_ui64tow(50ULL, wbuf, 10).value(), wbuf);
        EXPECT_EQ(Invoke_ui64tow_s(51ULL, wbuf, 64U, 10).value(), 0);

        EXPECT_EQ(Invoke_atoi64("9876543210").value(), 9876543210LL);
        EXPECT_EQ(Invoke_wtoi(L"123").value(), 123);
        EXPECT_EQ(Invoke_wtol(L"456").value(), 456);
        EXPECT_EQ(Invoke_wtoi64(L"7890123456").value(), 7890123456LL);
        EXPECT_EQ(Invokestrtol("255", nullptr, 10).value(), 255);
        EXPECT_EQ(Invokestrtoul("255", nullptr, 10).value(), 255U);
        EXPECT_EQ(Invoke_wcstoi64(L"1234", nullptr, 10).value(), 1234LL);
        EXPECT_EQ(Invoke_wcstoui64(L"5678", nullptr, 10).value(), 5678ULL);

        EXPECT_EQ(Invokememset(buf, 'A', 4U).value(), buf);
        EXPECT_EQ(Invokememcpy(buf, "Test", 5U).value(), buf);
        EXPECT_EQ(Invokememcpy_s(buf, 64U, "Hello", 6U).value(), 0);
        EXPECT_EQ(Invokememmove(buf + 1, buf, 5U).value(), buf + 1);
        EXPECT_EQ(Invokememmove_s(buf, 64U, "World", 6U).value(), 0);
        EXPECT_EQ(Invokememcmp(buf, "World", 5U).value(), 0);
        EXPECT_EQ(Invoke_memicmp(buf, "world", 5U).value(), 0);
        EXPECT_NE(Invokememchr(buf, 'r', 5U).value(), nullptr);
        char mc[16]{};
        EXPECT_NE(Invoke_memccpy(mc, "a:b", ':', 3U).value(), nullptr);

        EXPECT_EQ(Invokestrlen("CbNt").value(), 4U);
        char sbuf[32] = "CbNt";
        EXPECT_EQ(Invokestrnlen(sbuf, 2U).value(), 2U);
        EXPECT_EQ(Invokestrcmp("a", "a").value(), 0);
        EXPECT_EQ(Invokestrncmp("ab1", "ab2", 2U).value(), 0);
        EXPECT_EQ(Invoke_stricmp("Ab", "aB").value(), 0);
        EXPECT_EQ(Invoke_strcmpi("Ab", "aB").value(), 0);
        EXPECT_EQ(Invoke_strnicmp("Ab1", "aB2", 2U).value(), 0);
        EXPECT_EQ(Invokestrcpy_s(buf, 64U, "Hi").value(), 0);
        EXPECT_EQ(Invokestrcat_s(buf, 64U, "!").value(), 0);
        EXPECT_EQ(Invokestrncpy_s(buf, 64U, "Hello", 3U).value(), 0);
        EXPECT_EQ(Invokestrncat_s(buf, 64U, "World", 2U).value(), 0);
        EXPECT_NE(Invokestrchr(buf, 'e').value(), nullptr);
        EXPECT_NE(Invokestrrchr(buf, 'l').value(), nullptr);
        char sub[] = "Wo";
        EXPECT_NE(Invokestrstr(buf, sub).value(), nullptr);
        EXPECT_NE(Invokestrpbrk(buf, "oW").value(), nullptr);
        EXPECT_EQ(Invokestrspn("aaab", "a").value(), 3U);
        EXPECT_EQ(Invokestrcspn("aaab", "b").value(), 3U);
        char tokSrc[] = "x,y";
        char* tokCtx = nullptr;
        EXPECT_STREQ(Invokestrtok_s(tokSrc, ",", &tokCtx).value(), "x");
        char caseBuf[16] = "AbC";
        EXPECT_STREQ(Invoke_strlwr(caseBuf).value(), "abc");
        EXPECT_STREQ(Invoke_strupr(caseBuf).value(), "ABC");
        EXPECT_EQ(Invoke_strlwr_s(caseBuf, 16U).value(), 0);
        EXPECT_EQ(Invoke_strupr_s(caseBuf, 16U).value(), 0);
        EXPECT_EQ(Invoke_strset_s(caseBuf, 16U, 'x').value(), 0);
        EXPECT_EQ(Invoke_strnset_s(caseBuf, 16U, 'y', 2U).value(), 0);

        EXPECT_EQ(Invoke_wcsicmp(L"Ab", L"aB").value(), 0);
        EXPECT_EQ(Invoke_wcsnicmp(L"Ab1", L"aB2", 2U).value(), 0);
        wchar_t wcase[16] = L"AbC";
        EXPECT_STREQ(Invoke_wcslwr(wcase).value(), L"abc");
        EXPECT_STREQ(Invoke_wcsupr(wcase).value(), L"ABC");
        EXPECT_EQ(Invoke_wcslwr_s(wcase, 16U).value(), 0);
        EXPECT_EQ(Invoke_wcsupr_s(wcase, 16U).value(), 0);
        EXPECT_EQ(Invoke_wcsset_s(wcase, 16U, L'x').value(), 0);
        EXPECT_EQ(Invoke_wcsnset_s(wcase, 16U, L'y', 2U).value(), 0);

        std::int32_t arr[4] = { 4, 1, 3, 2 };
        static_cast<void>(Invokeqsort(arr, 4U, sizeof(std::int32_t), std::bit_cast<ULongPtr>(&NtCrtCmpI32)));
        EXPECT_EQ(arr[0], 1); EXPECT_EQ(arr[3], 4);
        const std::int32_t key = 3;
        EXPECT_EQ(Invokebsearch(&key, arr, 4U, sizeof(std::int32_t), std::bit_cast<ULongPtr>(&NtCrtCmpI32)).value(), &arr[2]);
        std::int32_t arr2[4] = { 9, 5, 7, 1 };
        static_cast<void>(Invokeqsort_s(arr2, 4U, sizeof(std::int32_t), std::bit_cast<ULongPtr>(&NtCrtCmpI32Ctx), nullptr));
        EXPECT_EQ(arr2[0], 1);
        const std::int32_t k2 = 7;
        EXPECT_EQ(Invokebsearch_s(&k2, arr2, 4U, sizeof(std::int32_t), std::bit_cast<ULongPtr>(&NtCrtCmpI32Ctx), nullptr).value(), &arr2[2]);
        std::uint32_t cnt = 4U;
        EXPECT_EQ(Invoke_lfind(&k2, arr2, &cnt, sizeof(std::int32_t), std::bit_cast<ULongPtr>(&NtCrtCmpI32)).value(), &arr2[2]);
    }
}

} // namespace CbNt::Native::Tests
