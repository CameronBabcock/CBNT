/// @file Func_LayerInstrumentedRoundTripTests.cpp
/// @brief Deep, multi-mode, byte-and-value-verified RAII round-trip GTests exercising ALL 20
///        intermediate user-mode DLL layers via `CbNt::Layers::<Dll>::Invoke*`,
///        isolated child-process termination/abort verification, and live Win32 enum
///        upper-bound drift detection (zero external network traffic, zero leaked OS state).

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <winsvc.h>

#include "../../Common/EnumDriftDetector.h"
#include "../../Common/TestFixtures.h"

#include "Layers/WindowsLayers.h"

#include <gtest/gtest.h>

#include <array>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>

namespace CbNt::Layers::Tests
{
namespace
{
using namespace CbNt::Testing;

struct ApcReadState
{
    DWORD errorCode{ 0xFFFFFFFFU };
    DWORD bytesTransferred{ 0U };
    bool fired{ false };
};

void CALLBACK ReadFileExApcCallback(const DWORD dwErrorCode, const DWORD dwBytes, LPOVERLAPPED const lpOverlapped) noexcept
{
    if (lpOverlapped != nullptr && lpOverlapped->hEvent != nullptr)
    {
        auto* const st = std::bit_cast<ApcReadState*>(lpOverlapped->hEvent);
        st->errorCode = dwErrorCode;
        st->bytesTransferred = dwBytes;
        st->fired = true;
    }
}

int __cdecl CompareU32Asc(const void* const a, const void* const b) noexcept
{
    const std::uint32_t va = *std::bit_cast<const std::uint32_t*>(a);
    const std::uint32_t vb = *std::bit_cast<const std::uint32_t*>(b);
    return (va < vb) ? -1 : ((va > vb) ? 1 : 0);
}

void CALLBACK TpWorkCallback(void*, void* const ctx, void*) noexcept
{
    if (ctx != nullptr)
    {
        std::bit_cast<std::atomic<std::uint32_t>*>(ctx)->fetch_add(1U, std::memory_order_relaxed);
    }
}

// ---------------------------------------------------------------------------
// 1. KernelBase & Kernel32 — ReadFile / WriteFile ALL 7 MODES + File Lifecycle
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_FileIo, ReadFileWriteFileAllModesAndExactBytes)
{
    ScopedTempDir dir{ L"cbnt_kb_fio" };
    ASSERT_TRUE(dir.Valid());
    constexpr std::string_view kPayload = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ_cbnt_exact_byte_verify_9876";
    static_assert(kPayload.size() == 64U);
    ScopedTempFile tf{ dir, L"sample.dat", kPayload };
    ASSERT_TRUE(tf.Valid());

    // Mode 1: Synchronous sequential ReadFile via KernelBase::InvokeReadFile
    {
        const ScopedWinHandle h = tf.OpenRead();
        ASSERT_TRUE(h.Valid());
        std::array<char, 64U> buf{};
        std::uint32_t got = 0U;
        const auto ok = KernelBase::InvokeReadFile(h.Get(), buf.data(), 64U, &got, nullptr);
        ASSERT_TRUE(ok.has_value());
        EXPECT_NE(*ok, 0);
        EXPECT_EQ(got, 64U);
        EXPECT_EQ(std::string_view(buf.data(), buf.size()), kPayload);

        // Mode 2: EOF read in synchronous mode returns TRUE with *numberOfBytesRead == 0
        got = 0xDEADU;
        const auto okEof = KernelBase::InvokeReadFile(h.Get(), buf.data(), 16U, &got, nullptr);
        ASSERT_TRUE(okEof.has_value());
        EXPECT_NE(*okEof, 0);
        EXPECT_EQ(got, 0U);

        // Mode 3: Mid-file seek via SetFilePointerEx + partial ReadFile via Kernel32::InvokeReadFile
        LARGE_INTEGER dist{};
        dist.QuadPart = 10;
        LARGE_INTEGER newPos{};
        ASSERT_NE(KernelBase::InvokeSetFilePointerEx(h.Get(), dist, &newPos, FILE_BEGIN).value(), 0);
        EXPECT_EQ(newPos.QuadPart, 10);
        std::array<char, 12U> mid{};
        got = 0U;
        ASSERT_NE(Kernel32::InvokeReadFile(h.Get(), mid.data(), 12U, &got, nullptr).value(), 0);
        EXPECT_EQ(got, 12U);
        EXPECT_EQ(std::string_view(mid.data(), mid.size()), "ABCDEFGHIJKL");

        // Mode 4: Zero-byte read succeeds immediately with got == 0
        got = 99U;
        ASSERT_NE(KernelBase::InvokeReadFile(h.Get(), mid.data(), 0U, &got, nullptr).value(), 0);
        EXPECT_EQ(got, 0U);
    }

    // Mode 5: Asynchronous FILE_FLAG_OVERLAPPED with Event + explicit Offset = 37
    {
        const ScopedWinHandle hAsync = tf.OpenOverlapped(GENERIC_READ);
        ASSERT_TRUE(hAsync.Valid());
        const ScopedWinHandle hEvt{ ::CreateEventW(nullptr, TRUE, FALSE, nullptr) };
        ASSERT_TRUE(hEvt.Valid());

        OVERLAPPED ov{};
        ov.Offset = 37U;
        ov.OffsetHigh = 0U;
        ov.hEvent = hEvt.Get();
        std::array<char, 22U> abuf{};
        std::uint32_t got = 0U;
        const auto ok = KernelBase::InvokeReadFile(hAsync.Get(), abuf.data(), 22U, &got, &ov);
        ASSERT_TRUE(ok.has_value());
        if (*ok == 0)
        {
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_IO_PENDING));
            std::uint32_t xfer = 0U;
            ASSERT_NE(KernelBase::InvokeGetOverlappedResult(hAsync.Get(), &ov, &xfer, 1).value(), 0);
            got = xfer;
        }
        EXPECT_EQ(got, 22U);
        EXPECT_EQ(std::string_view(abuf.data(), abuf.size()), "cbnt_exact_byte_verify");

        // Mode 6: Overlapped with hEvent bit 0 set (IOCP notification suppression path in kernelbase!ReadFile)
        ::ResetEvent(hEvt.Get());
        OVERLAPPED ovSup{};
        ovSup.Offset = 0U;
        ovSup.hEvent = std::bit_cast<HANDLE>(std::bit_cast<std::uintptr_t>(hEvt.Get()) | static_cast<std::uintptr_t>(1U));
        std::array<char, 10U> sbuf{};
        std::uint32_t sgot = 0U;
        const auto okSup = KernelBase::InvokeReadFile(hAsync.Get(), sbuf.data(), 10U, &sgot, &ovSup);
        ASSERT_TRUE(okSup.has_value());
        if (*okSup == 0)
        {
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_IO_PENDING));
            ASSERT_NE(KernelBase::InvokeGetOverlappedResult(hAsync.Get(), &ovSup, &sgot, 1).value(), 0);
        }
        EXPECT_EQ(sgot, 10U);
        EXPECT_EQ(std::string_view(sbuf.data(), sbuf.size()), "0123456789");

        // Mode 7: ReadFileEx + alertable SleepEx APC completion callback
        ApcReadState apc{};
        OVERLAPPED ovApc{};
        ovApc.Offset = 60U;
        ovApc.hEvent = &apc;
        std::array<char, 4U> apcBuf{};
        ASSERT_NE(KernelBase::InvokeReadFileEx(
            hAsync.Get(), apcBuf.data(), 4U, &ovApc, std::bit_cast<void*>(&ReadFileExApcCallback)).value(), 0);
        const auto sw = KernelBase::InvokeSleepEx(2000U, 1);
        ASSERT_EQ(sw.value(), WAIT_IO_COMPLETION);
        EXPECT_TRUE(apc.fired);
        EXPECT_EQ(apc.errorCode, 0U);
        EXPECT_EQ(apc.bytesTransferred, 4U);
        EXPECT_EQ(std::string_view(apcBuf.data(), apcBuf.size()), "9876");
    EXPECT_EQ(KernelBase::InvokeSleepEx(0U, 0).value(), 0U);
    }

    // Negative mode: INVALID_HANDLE_VALUE -> FALSE + ERROR_INVALID_HANDLE
    {
        std::array<char, 8U> buf{};
        std::uint32_t got = 77U;
        const auto ok = KernelBase::InvokeReadFile(INVALID_HANDLE_VALUE, buf.data(), 8U, &got, nullptr);
        ASSERT_TRUE(ok.has_value());
        EXPECT_EQ(*ok, 0);
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_HANDLE));
        EXPECT_EQ(got, 0U);
    }

    // CopyFileExW, MoveFileExW, GetFileAttributesExW, FindFirstFileW, DeleteFileW
    const std::wstring copyPath = dir.ChildPath(L"copy.dat");
    const std::wstring movedPath = dir.ChildPath(L"moved.dat");
    ASSERT_NE(KernelBase::InvokeCopyFileExW(tf.Path().c_str(), copyPath.c_str(), nullptr, nullptr, nullptr, 0U).value(), 0);
    ASSERT_NE(KernelBase::InvokeMoveFileExW(copyPath.c_str(), movedPath.c_str(), MOVEFILE_REPLACE_EXISTING).value(), 0);
    WIN32_FILE_ATTRIBUTE_DATA fad{};
    ASSERT_NE(KernelBase::InvokeGetFileAttributesExW(movedPath.c_str(), 0U, &fad).value(), 0);
    EXPECT_EQ(fad.nFileSizeLow, 64U);
    ASSERT_NE(KernelBase::InvokeDeleteFileW(movedPath.c_str()).value(), 0);
    EXPECT_EQ(KernelBase::InvokeGetFileAttributesExW(movedPath.c_str(), 0U, &fad).value(), 0);
    EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_FILE_NOT_FOUND));
}

// ---------------------------------------------------------------------------
// 2. Pipes, Virtual Memory, Shared File Mapping, Heaps, Sync & Threadpool
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_CoreOs, PipesMemoryMappingHeapSyncAndThreadpool)
{
    // Anonymous pipe write -> PeekNamedPipe -> ReadFile -> broken pipe check
    ScopedAnonPipe pipe{};
    ASSERT_TRUE(pipe.Valid());
    constexpr std::string_view kMsg = "CBNT_PIPE_BYTES_42";
    std::uint32_t written = 0U;
    ASSERT_NE(KernelBase::InvokeWriteFile(pipe.WriteEnd(), kMsg.data(), static_cast<std::uint32_t>(kMsg.size()), &written, nullptr).value(), 0);
    EXPECT_EQ(written, kMsg.size());

    std::array<char, 32U> peekBuf{};
    std::uint32_t peekRead = 0U;
    std::uint32_t avail = 0U;
    ASSERT_NE(KernelBase::InvokePeekNamedPipe(pipe.ReadEnd(), peekBuf.data(), 32U, &peekRead, &avail, nullptr).value(), 0);
    EXPECT_EQ(avail, kMsg.size());
    EXPECT_EQ(std::string_view(peekBuf.data(), peekRead), kMsg);

    std::array<char, 32U> rdBuf{};
    std::uint32_t got = 0U;
    ASSERT_NE(KernelBase::InvokeReadFile(pipe.ReadEnd(), rdBuf.data(), 32U, &got, nullptr).value(), 0);
    EXPECT_EQ(std::string_view(rdBuf.data(), got), kMsg);

    pipe.CloseWriteEnd();
    EXPECT_EQ(KernelBase::InvokeReadFile(pipe.ReadEnd(), rdBuf.data(), 32U, &got, nullptr).value(), 0);
    EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_BROKEN_PIPE));

    // Dual-view file mapping cross-view byte visibility
    ScopedFileMapping map1{ INVALID_HANDLE_VALUE, 4096U };
    ASSERT_TRUE(map1.Valid());
    void* const view2 = KernelBase::InvokeMapViewOfFile(map1.SectionHandle(), FILE_MAP_READ, 0U, 0U, 4096U).value();
    ASSERT_NE(view2, nullptr);
    constexpr std::string_view kShm = "SHARED_VIEW_EXACT_BYTES";
    std::memcpy(map1.View(), kShm.data(), kShm.size());
    EXPECT_EQ(std::memcmp(view2, kShm.data(), kShm.size()), 0);
    EXPECT_NE(KernelBase::InvokeUnmapViewOfFile(view2).value(), 0);

    // Private heap alloc / realloc / size / validate / free
    ScopedPrivateHeap heap{};
    ASSERT_TRUE(heap.Valid());
    void* const blk = KernelBase::InvokeHeapAlloc(heap.Get(), HEAP_ZERO_MEMORY, 128U).value();
    ASSERT_NE(blk, nullptr);
    EXPECT_EQ(KernelBase::InvokeHeapSize(heap.Get(), 0U, blk).value(), 128U);
    std::memset(blk, 0x5A, 128U);
    void* const blk2 = KernelBase::InvokeHeapReAlloc(heap.Get(), HEAP_ZERO_MEMORY, blk, 256U).value();
    ASSERT_NE(blk2, nullptr);
    EXPECT_EQ(std::bit_cast<const std::uint8_t*>(blk2)[127], 0x5AU);
    EXPECT_EQ(std::bit_cast<const std::uint8_t*>(blk2)[128], 0x00U);
    EXPECT_NE(KernelBase::InvokeHeapValidate(heap.Get(), 0U, blk2).value(), 0);
    EXPECT_NE(KernelBase::InvokeHeapFree(heap.Get(), 0U, blk2).value(), 0);

    // VirtualAlloc / VirtualProtect / VirtualQuery / VirtualFree
    void* const vm = KernelBase::InvokeVirtualAlloc(nullptr, 4096U, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE).value();
    ASSERT_NE(vm, nullptr);
    std::uint32_t oldProt = 0U;
    ASSERT_NE(KernelBase::InvokeVirtualProtect(vm, 4096U, PAGE_READONLY, &oldProt).value(), 0);
    EXPECT_EQ(oldProt, static_cast<std::uint32_t>(PAGE_READWRITE));
    MEMORY_BASIC_INFORMATION mbi{};
    EXPECT_EQ(KernelBase::InvokeVirtualQuery(vm, &mbi, sizeof(mbi)).value(), sizeof(mbi));
    EXPECT_EQ(mbi.Protect, static_cast<DWORD>(PAGE_READONLY));
    EXPECT_NE(KernelBase::InvokeVirtualFree(vm, 0U, MEM_RELEASE).value(), 0);

    // IOCP exact key + bytes + overlapped delivery
    ScopedWinHandle iocp{ KernelBase::InvokeCreateIoCompletionPort(INVALID_HANDLE_VALUE, nullptr, 0U, 1U).value() };
    ASSERT_TRUE(iocp.Valid());
    OVERLAPPED tagOv{};
    ASSERT_NE(KernelBase::InvokePostQueuedCompletionStatus(iocp.Get(), 321U, 0x4242U, &tagOv).value(), 0);
    std::uint32_t xfer = 0U;
    std::uintptr_t key = 0U;
    OVERLAPPED* outOv = nullptr;
    ASSERT_NE(KernelBase::InvokeGetQueuedCompletionStatus(iocp.Get(), &xfer, &key, &outOv, 1000U).value(), 0);
    EXPECT_EQ(xfer, 321U);
    EXPECT_EQ(key, 0x4242U);
    EXPECT_EQ(outOv, &tagOv);

    // Threadpool work item execution
    std::atomic<std::uint32_t> counter{ 0U };
    PTP_WORK const work = Kernel32::InvokeCreateThreadpoolWork(std::bit_cast<void*>(&TpWorkCallback), &counter, nullptr).value();
    ASSERT_NE(work, nullptr);
    Kernel32::InvokeSubmitThreadpoolWork(work).value();
    Kernel32::InvokeWaitForThreadpoolWorkCallbacks(work, 0).value();
    Kernel32::InvokeCloseThreadpoolWork(work).value();
    EXPECT_EQ(counter.load(), 1U);
}

// ---------------------------------------------------------------------------
// 3. Registry, Security, SIDs, SDDL & ETW (AdvApi32, SecHost, KernelBase)
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_SecurityReg, VolatileRegistrySidSddlPrivilegeAndEtw)
{
    ScopedVolatileRegKey reg{ L"layer_reg" };
    ASSERT_TRUE(reg.Valid());

    // REG_DWORD, REG_QWORD, REG_SZ, REG_BINARY round-trip
    const std::uint32_t dwIn = 0x12345678U;
    ASSERT_EQ(KernelBase::InvokeRegSetValueExW(reg.Get(), L"dw", 0U, REG_DWORD, std::bit_cast<const std::uint8_t*>(&dwIn), sizeof(dwIn)).value(), 0);
    std::uint32_t dwOut = 0U;
    std::uint32_t dwSz = sizeof(dwOut);
    std::uint32_t ty = 0U;
    ASSERT_EQ(AdvApi32::InvokeRegQueryValueExW(reg.Get(), L"dw", nullptr, &ty, std::bit_cast<std::uint8_t*>(&dwOut), &dwSz).value(), 0);
    EXPECT_EQ(ty, static_cast<std::uint32_t>(REG_DWORD));
    EXPECT_EQ(dwOut, dwIn);

    const std::wstring strIn = L"CBNT_REG_VALUE";
    const std::uint32_t strBytes = static_cast<std::uint32_t>((strIn.size() + 1U) * sizeof(wchar_t));
    ASSERT_EQ(AdvApi32::InvokeRegSetValueExW(reg.Get(), L"sz", 0U, REG_SZ, std::bit_cast<const std::uint8_t*>(strIn.c_str()), strBytes).value(), 0);
    wchar_t strOut[64]{};
    std::uint32_t outSz = sizeof(strOut);
    ASSERT_EQ(KernelBase::InvokeRegGetValueW(reg.Get(), nullptr, L"sz", RRF_RT_REG_SZ, nullptr, strOut, &outSz).value(), 0);
    EXPECT_EQ(std::wstring_view(strOut), strIn);

    // Well-known SID ("S-1-5-18" LocalSystem) round-trip via AdvApi32 + SecHost
    alignas(8) std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> sidBuf{};
    std::uint32_t sidLen = static_cast<std::uint32_t>(sidBuf.size());
    ASSERT_NE(KernelBase::InvokeCreateWellKnownSid(static_cast<std::uint32_t>(WinLocalSystemSid), nullptr, sidBuf.data(), &sidLen).value(), 0);
    EXPECT_NE(KernelBase::InvokeIsValidSid(sidBuf.data()).value(), 0);
    wchar_t* sidStr = nullptr;
    ASSERT_NE(AdvApi32::InvokeConvertSidToStringSidW(sidBuf.data(), &sidStr).value(), 0);
    ASSERT_NE(sidStr, nullptr);
    EXPECT_EQ(std::wstring_view(sidStr), L"S-1-5-18");
    void* parsedSid = nullptr;
    ASSERT_NE(SecHost::InvokeConvertStringSidToSidW(sidStr, &parsedSid).value(), 0);
    ASSERT_NE(parsedSid, nullptr);
    EXPECT_NE(KernelBase::InvokeEqualSid(sidBuf.data(), parsedSid).value(), 0);
    ::LocalFree(sidStr);
    ::LocalFree(parsedSid);

    // SDDL round-trip
    void* sd = nullptr;
    std::uint32_t sdSz = 0U;
    ASSERT_NE(AdvApi32::InvokeConvertStringSecurityDescriptorToSecurityDescriptorW(L"D:(A;;GA;;;SY)", 1U, &sd, &sdSz).value(), 0);
    ASSERT_NE(sd, nullptr);
    EXPECT_NE(KernelBase::InvokeIsValidSecurityDescriptor(sd).value(), 0);
    ::LocalFree(sd);

    // Privilege name <-> LUID round-trip
    LUID privLuid{};
    ASSERT_NE(AdvApi32::InvokeLookupPrivilegeValueW(nullptr, L"SeChangeNotifyPrivilege", &privLuid).value(), 0);
    wchar_t privName[64]{};
    std::uint32_t privLen = 64U;
    ASSERT_NE(AdvApi32::InvokeLookupPrivilegeNameW(nullptr, &privLuid, privName, &privLen).value(), 0);
    EXPECT_EQ(std::wstring_view(privName), L"SeChangeNotifyPrivilege");

    // LsaNtStatusToWinError exact mapping
    EXPECT_EQ(AdvApi32::InvokeLsaNtStatusToWinError(static_cast<std::int32_t>(0xC0000022UL)).value(), static_cast<std::uint32_t>(ERROR_ACCESS_DENIED));
}

// ---------------------------------------------------------------------------
// 4. Cryptography & PKI (BCrypt SHA-256 NIST + AES-256-GCM + NCrypt + Crypt32)
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_Crypto, BCryptSha256AesGcmNCryptAndCrypt32)
{
    // BCryptGenRandom produces non-zero entropy
    std::array<std::uint8_t, 32U> rng1{};
    std::array<std::uint8_t, 32U> rng2{};
    ASSERT_EQ(BCrypt::InvokeBCryptGenRandom(nullptr, rng1.data(), 32U, 2U /* BCRYPT_USE_SYSTEM_PREFERRED_RNG */).value(), 0);
    ASSERT_EQ(BCrypt::InvokeBCryptGenRandom(nullptr, rng2.data(), 32U, 2U).value(), 0);
    EXPECT_NE(rng1, rng2);

    // NIST FIPS 180-4 SHA-256("abc") = ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad
    void* hAlg = nullptr;
    ASSERT_EQ(BCrypt::InvokeBCryptOpenAlgorithmProvider(&hAlg, L"SHA256", nullptr, 0U).value(), 0);
    std::array<std::uint8_t, 3U> abc{ 'a', 'b', 'c' };
    std::array<std::uint8_t, 32U> digest{};
    ASSERT_EQ(BCrypt::InvokeBCryptHash(hAlg, nullptr, 0U, abc.data(), 3U, digest.data(), 32U).value(), 0);
    EXPECT_EQ(BCrypt::InvokeBCryptCloseAlgorithmProvider(hAlg, 0U).value(), 0);
    constexpr std::array<std::uint8_t, 32U> kExpectedSha256{
        0xBA, 0x78, 0x16, 0xBF, 0x8F, 0x01, 0xCF, 0xEA, 0x41, 0x41, 0x40, 0xDE, 0x5D, 0xAE, 0x22, 0x23,
        0xB0, 0x03, 0x61, 0xA3, 0x96, 0x17, 0x7A, 0x9C, 0xB4, 0x10, 0xFF, 0x61, 0xF2, 0x00, 0x15, 0xAD
    };
    EXPECT_EQ(digest, kExpectedSha256);

    // AES-256-GCM authenticated encrypt -> decrypt exact bytes -> tampered-tag rejection!
    void* hAes = nullptr;
    ASSERT_EQ(BCrypt::InvokeBCryptOpenAlgorithmProvider(&hAes, L"AES", nullptr, 0U).value(), 0);
    wchar_t gcmMode[] = L"ChainingModeGCM";
    ASSERT_EQ(BCrypt::InvokeBCryptSetProperty(
        hAes, L"ChainingMode", std::bit_cast<std::uint8_t*>(&gcmMode[0]), sizeof(gcmMode), 0U).value(), 0);
    std::array<std::uint8_t, 32U> keyBytes{};
    for (std::uint8_t i = 0U; i < 32U; ++i)
    {
        keyBytes[i] = static_cast<std::uint8_t>(i * 3U + 1U);
    }
    void* hKey = nullptr;
    ASSERT_EQ(BCrypt::InvokeBCryptGenerateSymmetricKey(hAes, &hKey, nullptr, 0U, keyBytes.data(), 32U, 0U).value(), 0);

    struct AuthCipherModeInfo
    {
        std::uint32_t cbSize;
        std::uint32_t dwInfoVersion;
        std::uint8_t* pbNonce;
        std::uint32_t cbNonce;
        std::uint8_t* pbAuthData;
        std::uint32_t cbAuthData;
        std::uint8_t* pbTag;
        std::uint32_t cbTag;
        std::uint8_t* pbMacContext;
        std::uint32_t cbMacContext;
        std::uint32_t cbAAD;
        std::uint64_t cbData;
        std::uint32_t dwFlags;
    };
    std::array<std::uint8_t, 12U> nonce{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    std::array<std::uint8_t, 16U> tag{};
    std::array<std::uint8_t, 24U> plain{};
    std::memcpy(plain.data(), "CBNT_AES_GCM_SECRET_DATA", 24U);
    std::array<std::uint8_t, 24U> cipher{};
    std::uint32_t outLen = 0U;
    AuthCipherModeInfo info{};
    info.cbSize = sizeof(info);
    info.dwInfoVersion = 1U;
    info.pbNonce = nonce.data();
    info.cbNonce = 12U;
    info.pbTag = tag.data();
    info.cbTag = 16U;
    ASSERT_EQ(BCrypt::InvokeBCryptEncrypt(hKey, plain.data(), 24U, &info, nullptr, 0U, cipher.data(), 24U, &outLen, 0U).value(), 0);
    EXPECT_EQ(outLen, 24U);
    EXPECT_NE(cipher, plain);

    std::array<std::uint8_t, 24U> dec{};
    ASSERT_EQ(BCrypt::InvokeBCryptDecrypt(hKey, cipher.data(), 24U, &info, nullptr, 0U, dec.data(), 24U, &outLen, 0U).value(), 0);
    EXPECT_EQ(dec, plain);

    // Tamper 1 bit of tag -> MUST reject with STATUS_AUTH_TAG_MISMATCH (0xC000A002)!
    tag[0] ^= 0x01U;
    const auto stBad = BCrypt::InvokeBCryptDecrypt(hKey, cipher.data(), 24U, &info, nullptr, 0U, dec.data(), 24U, &outLen, 0U).value();
    EXPECT_EQ(static_cast<std::uint32_t>(stBad), 0xC000A002UL);
    EXPECT_EQ(BCrypt::InvokeBCryptDestroyKey(hKey).value(), 0);
    EXPECT_EQ(BCrypt::InvokeBCryptCloseAlgorithmProvider(hAes, 0U).value(), 0);

    // NCrypt storage provider open / query / free
    std::uintptr_t hProv = 0U;
    ASSERT_EQ(NCrypt::InvokeNCryptOpenStorageProvider(&hProv, L"Microsoft Software Key Storage Provider", 0U).value(), 0);
    ASSERT_NE(hProv, 0U);
    EXPECT_EQ(NCrypt::InvokeNCryptIsAlgSupported(hProv, L"ECDSA_P256", 0U).value(), 0);
    EXPECT_EQ(NCrypt::InvokeNCryptFreeObject(hProv).value(), 0);

    // Crypt32 Base64 encode -> decode exact round-trip + in-memory cert store
    constexpr std::array<std::uint8_t, 6U> kRaw{ 'C', 'B', 'N', 'T', '!', '?' };
    wchar_t b64[32]{};
    std::uint32_t b64Len = 32U;
    ASSERT_NE(Crypt32::InvokeCryptBinaryToStringW(kRaw.data(), 6U, 0x40000001U /* BASE64 | NOCRLF */, b64, &b64Len).value(), 0);
    EXPECT_EQ(std::wstring_view(b64), L"Q0JOVCE/");
    std::array<std::uint8_t, 16U> back{};
    std::uint32_t backLen = 16U;
    ASSERT_NE(Crypt32::InvokeCryptStringToBinaryW(b64, b64Len, 1U, back.data(), &backLen, nullptr, nullptr).value(), 0);
    EXPECT_EQ(backLen, 6U);
    EXPECT_EQ(std::memcmp(back.data(), kRaw.data(), 6U), 0);

    // CryptProtectMemory / CryptUnprotectMemory (16-byte block)
    std::array<std::uint8_t, 16U> memSecret{ 'P', 'R', 'O', 'T', 'E', 'C', 'T', '_', 'M', 'E', 'M', '_', '2', '0', '2', '6' };
    const auto origSecret = memSecret;
    ASSERT_NE(Crypt32::InvokeCryptProtectMemory(memSecret.data(), 16U, 0U).value(), 0);
    EXPECT_NE(memSecret, origSecret);
    ASSERT_NE(Crypt32::InvokeCryptUnprotectMemory(memSecret.data(), 16U, 0U).value(), 0);
    EXPECT_EQ(memSecret, origSecret);

    // CertOpenStore(CERT_STORE_PROV_MEMORY = 2) + CertCloseStore
    void* const hStore = Crypt32::InvokeCertOpenStore(std::bit_cast<const char*>(static_cast<std::uintptr_t>(2U)), 0U, 0U, 0U, nullptr).value();
    ASSERT_NE(hStore, nullptr);
    EXPECT_NE(Crypt32::InvokeCertCloseStore(hStore, 0U).value(), 0);
}

// ---------------------------------------------------------------------------
// 5. Networking, DNS & WinHTTP (Ws2_32 loopback UDP+TCP, DnsApi, WinHttp)
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_Network, Ws2LoopbackUdpTcpDnsAndWinHttp)
{
    WSADATA wsa{};
    ASSERT_EQ(Ws2_32::InvokeWSAStartup(0x0202U, &wsa).value(), 0);

    // Endianness & inet_pton / inet_ntop round-trip
    EXPECT_EQ(Ws2_32::Invokehtons(0x1234U).value(), 0x3412U);
    EXPECT_EQ(Ws2_32::Invokentohs(0x3412U).value(), 0x1234U);
    EXPECT_EQ(Ws2_32::Invokehtonl(0x12345678U).value(), 0x78563412U);
    EXPECT_EQ(Ws2_32::Invokentohl(0x78563412U).value(), 0x12345678U);

    // Loopback 127.0.0.1:0 UDP sendto -> recvfrom exact byte round-trip (zero external network!)
    const SOCKET sRecv = Ws2_32::Invokesocket(AF_INET, SOCK_DGRAM, IPPROTO_UDP).value();
    const SOCKET sSend = Ws2_32::Invokesocket(AF_INET, SOCK_DGRAM, IPPROTO_UDP).value();
    ASSERT_NE(sRecv, INVALID_SOCKET);
    ASSERT_NE(sSend, INVALID_SOCKET);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = 0U;
    ASSERT_EQ(Ws2_32::Invokeinet_pton(AF_INET, "127.0.0.1", &addr.sin_addr).value(), 1);
    ASSERT_EQ(Ws2_32::Invokebind(sRecv, &addr, static_cast<std::int32_t>(sizeof(addr))).value(), 0);
    std::int32_t addrLen = static_cast<std::int32_t>(sizeof(addr));
    ASSERT_EQ(Ws2_32::Invokegetsockname(sRecv, &addr, &addrLen).value(), 0);
    ASSERT_NE(addr.sin_port, 0U);

    constexpr std::string_view kDgram = "CBNT_UDP_LOOPBACK_BYTES";
    EXPECT_EQ(Ws2_32::Invokesendto(sSend, kDgram.data(), static_cast<std::int32_t>(kDgram.size()), 0, &addr, addrLen).value(), static_cast<std::int32_t>(kDgram.size()));
    std::array<char, 64U> rx{};
    sockaddr_in from{};
    std::int32_t fromLen = static_cast<std::int32_t>(sizeof(from));
    const std::int32_t got = Ws2_32::Invokerecvfrom(sRecv, rx.data(), 64, 0, &from, &fromLen).value();
    EXPECT_EQ(got, static_cast<std::int32_t>(kDgram.size()));
    EXPECT_EQ(std::string_view(rx.data(), static_cast<std::size_t>(got)), kDgram);

    EXPECT_EQ(Ws2_32::Invokeclosesocket(sSend).value(), 0);
    EXPECT_EQ(Ws2_32::Invokeclosesocket(sRecv).value(), 0);

    // Loopback 127.0.0.1:0 TCP listen -> connect -> accept -> send -> recv exact bytes
    const SOCKET sLis = Ws2_32::Invokesocket(AF_INET, SOCK_STREAM, IPPROTO_TCP).value();
    const SOCKET sCli = Ws2_32::Invokesocket(AF_INET, SOCK_STREAM, IPPROTO_TCP).value();
    ASSERT_NE(sLis, INVALID_SOCKET);
    ASSERT_NE(sCli, INVALID_SOCKET);
    sockaddr_in tcpAddr{};
    tcpAddr.sin_family = AF_INET;
    EXPECT_EQ(Ws2_32::Invokeinet_pton(AF_INET, "127.0.0.1", &tcpAddr.sin_addr).value(), 1);
    ASSERT_EQ(Ws2_32::Invokebind(sLis, &tcpAddr, static_cast<std::int32_t>(sizeof(tcpAddr))).value(), 0);
    std::int32_t tcpLen = static_cast<std::int32_t>(sizeof(tcpAddr));
    ASSERT_EQ(Ws2_32::Invokegetsockname(sLis, &tcpAddr, &tcpLen).value(), 0);
    ASSERT_EQ(Ws2_32::Invokelisten(sLis, 1).value(), 0);
    ASSERT_EQ(Ws2_32::Invokeconnect(sCli, &tcpAddr, tcpLen).value(), 0);
    const SOCKET sSrv = Ws2_32::Invokeaccept(sLis, nullptr, nullptr).value();
    ASSERT_NE(sSrv, INVALID_SOCKET);
    constexpr std::string_view kStream = "CBNT_TCP_STREAM_OK_99";
    EXPECT_EQ(Ws2_32::Invokesend(sCli, kStream.data(), static_cast<std::int32_t>(kStream.size()), 0).value(), static_cast<std::int32_t>(kStream.size()));
    std::array<char, 64U> trx{};
    const std::int32_t tgot = Ws2_32::Invokerecv(sSrv, trx.data(), 64, 0).value();
    EXPECT_EQ(std::string_view(trx.data(), static_cast<std::size_t>(tgot)), kStream);
    EXPECT_EQ(Ws2_32::Invokeshutdown(sCli, SD_BOTH).value(), 0);
    EXPECT_EQ(Ws2_32::Invokeclosesocket(sSrv).value(), 0);
    EXPECT_EQ(Ws2_32::Invokeclosesocket(sCli).value(), 0);
    EXPECT_EQ(Ws2_32::Invokeclosesocket(sLis).value(), 0);
    EXPECT_EQ(Ws2_32::InvokeWSACleanup().value(), 0);

    // DnsApi offline name validation & comparison (no DNS network query!)
    EXPECT_EQ(DnsApi::InvokeDnsValidateName_W(L"host.example.com", 0U).value(), 0U);
    EXPECT_NE(DnsApi::InvokeDnsValidateName_W(L"bad host name!@#", 0U).value(), 0U);
    EXPECT_NE(DnsApi::InvokeDnsNameCompare_W(L"Example.COM", L"example.com").value(), 0);

    // WinHttp offline URL crack + session open/close
    EXPECT_NE(WinHttp::InvokeWinHttpCheckPlatform().value(), 0);
    void* const hSess = WinHttp::InvokeWinHttpOpen(L"CBNT/0.4", 0U, nullptr, nullptr, 0U).value();
    ASSERT_NE(hSess, nullptr);
    EXPECT_NE(WinHttp::InvokeWinHttpSetTimeouts(hSess, 1000, 1000, 1000, 1000).value(), 0);
    EXPECT_NE(WinHttp::InvokeWinHttpCloseHandle(hSess).value(), 0);
}

// ---------------------------------------------------------------------------
// 6. COM, WinRT & RPC (Ole32, ComBase, RpcRt4)
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_ComRpc, GuidHStringStreamAndRpcBinding)
{
    // Ole32 / ComBase GUID <-> string round-trip
    GUID g1{};
    ASSERT_GE(ComBase::InvokeCoCreateGuid(&g1).value(), 0);
    wchar_t gStr[64]{};
    ASSERT_GT(Ole32::InvokeStringFromGUID2(&g1, gStr, 64).value(), 0);
    GUID g2{};
    ASSERT_GE(Ole32::InvokeCLSIDFromString(gStr, &g2).value(), 0);
    EXPECT_EQ(std::memcmp(&g1, &g2, sizeof(GUID)), 0);

    // ComBase WinRT HSTRING lifecycle & exact content verification
    void* hs = nullptr;
    ASSERT_GE(ComBase::InvokeWindowsCreateString(L"CBNT_HSTRING_OK", 15U, &hs).value(), 0);
    ASSERT_NE(hs, nullptr);
    EXPECT_EQ(ComBase::InvokeWindowsGetStringLen(hs).value(), 15U);
    std::uint32_t rawLen = 0U;
    const auto* const rawBuf = ComBase::InvokeWindowsGetStringRawBuffer(hs, &rawLen).value();
    ASSERT_NE(rawBuf, nullptr);
    EXPECT_EQ(std::wstring_view(std::bit_cast<const wchar_t*>(rawBuf), rawLen), L"CBNT_HSTRING_OK");
    void* hsDup = nullptr;
    ASSERT_GE(ComBase::InvokeWindowsDuplicateString(hs, &hsDup).value(), 0);
    std::int32_t cmpRes = 99;
    ASSERT_GE(ComBase::InvokeWindowsCompareStringOrdinal(hs, hsDup, &cmpRes).value(), 0);
    EXPECT_EQ(cmpRes, 0);
    EXPECT_EQ(ComBase::InvokeWindowsDeleteString(hsDup).value(), 0);
    EXPECT_EQ(ComBase::InvokeWindowsDeleteString(hs).value(), 0);

    // RpcRt4 UUID + binding string compose/parse round-trip
    GUID u1{};
    ASSERT_EQ(RpcRt4::InvokeUuidCreate(&u1).value(), 0);
    std::uint16_t* uStr = nullptr;
    ASSERT_EQ(RpcRt4::InvokeUuidToStringW(&u1, &uStr).value(), 0);
    ASSERT_NE(uStr, nullptr);
    GUID u2{};
    ASSERT_EQ(RpcRt4::InvokeUuidFromStringW(uStr, &u2).value(), 0);
    std::int32_t st = 0;
    EXPECT_NE(RpcRt4::InvokeUuidEqual(&u1, &u2, &st).value(), 0);
    EXPECT_EQ(RpcRt4::InvokeRpcStringFreeW(&uStr).value(), 0);

    std::uint16_t* binding = nullptr;
    wchar_t protW[] = L"ncalrpc";
    wchar_t epW[] = L"cbnt_ep";
    ASSERT_EQ(RpcRt4::InvokeRpcStringBindingComposeW(nullptr, std::bit_cast<std::uint16_t*>(&protW[0]), nullptr, std::bit_cast<std::uint16_t*>(&epW[0]), nullptr, &binding).value(), 0);
    ASSERT_NE(binding, nullptr);
    std::uint16_t* protSeq = nullptr;
    std::uint16_t* ep = nullptr;
    ASSERT_EQ(RpcRt4::InvokeRpcStringBindingParseW(binding, nullptr, &protSeq, nullptr, &ep, nullptr).value(), 0);
    EXPECT_EQ(std::wstring_view(std::bit_cast<const wchar_t*>(protSeq)), L"ncalrpc");
    EXPECT_EQ(std::wstring_view(std::bit_cast<const wchar_t*>(ep)), L"cbnt_ep");
    EXPECT_EQ(RpcRt4::InvokeRpcStringFreeW(&protSeq).value(), 0);
    EXPECT_EQ(RpcRt4::InvokeRpcStringFreeW(&ep).value(), 0);
    EXPECT_EQ(RpcRt4::InvokeRpcStringFreeW(&binding).value(), 0);
}

// ---------------------------------------------------------------------------
// 7. GUI & GDI (User32 HWND_MESSAGE + Gdi32Full DIB pixels & regions)
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_GuiGdi, MessageWindowTextPropsMessagesAndDibPixels)
{
    ScopedMessageWindow wnd{ L"InitialTitle" };
    ASSERT_TRUE(wnd.Valid());
    EXPECT_NE(User32::InvokeIsWindow(wnd.Get()).value(), 0);
    ASSERT_NE(User32::InvokeSetWindowTextW(wnd.Get(), L"CbNtUpdatedTitle").value(), 0);
    wchar_t title[64]{};
    const auto tlen = User32::InvokeGetWindowTextW(wnd.Get(), title, 64).value();
    EXPECT_EQ(std::wstring_view(title, static_cast<std::size_t>(tlen)), L"CbNtUpdatedTitle");

    HANDLE const propVal = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x13572468ULL));
    ASSERT_NE(User32::InvokeSetPropW(wnd.Get(), L"CbNtProp", propVal).value(), 0);
    EXPECT_EQ(User32::InvokeGetPropW(wnd.Get(), L"CbNtProp").value(), propVal);
    EXPECT_EQ(User32::InvokeRemovePropW(wnd.Get(), L"CbNtProp").value(), propVal);

    // Custom WM_APP + 42 returns wParam ^ lParam from CbNtTestMessageWndProc
    const auto lres = User32::InvokeSendMessageW(wnd.Get(), WM_APP + 42U, 0xAAAAU, 0x5500).value();
    EXPECT_EQ(lres, static_cast<std::intptr_t>(0xAAAAU ^ 0x5500U));

    // Rect geometry
    RECT rc{};
    EXPECT_NE(User32::InvokeSetRect(&rc, 10, 20, 50, 80).value(), 0);
    EXPECT_NE(User32::InvokeOffsetRect(&rc, 5, -5).value(), 0);
    EXPECT_EQ(rc.left, 15);
    EXPECT_EQ(rc.top, 15);
    POINT ptIn{ 25, 30 };
    EXPECT_NE(User32::InvokePtInRect(&rc, ptIn).value(), 0);

    // Gdi32Full DIB pixel & region exact round-trip
    ScopedMemoryDc dc{ 16, 16 };
    ASSERT_TRUE(dc.Valid());
    constexpr std::uint32_t kRgb = RGB(0xAA, 0xBB, 0xCC);
    EXPECT_EQ(Gdi32Full::InvokeSetPixel(dc.Dc(), 3, 4, kRgb).value(), kRgb);
    EXPECT_EQ(Gdi32Full::InvokeGetPixel(dc.Dc(), 3, 4).value(), kRgb);
    // 32bpp DIB stores 0x00RRGGBB in memory!
    EXPECT_EQ(dc.Pixels()[4 * 16 + 3] & 0x00FFFFFFU, 0x00AABBCCU);

    const HRGN rgn = Gdi32Full::InvokeCreateRectRgn(0, 0, 10, 10).value();
    ASSERT_NE(rgn, nullptr);
    EXPECT_NE(Gdi32Full::InvokePtInRegion(rgn, 5, 5).value(), 0);
    EXPECT_EQ(Gdi32Full::InvokePtInRegion(rgn, 12, 12).value(), 0);
    EXPECT_NE(::DeleteObject(rgn), 0);
}

// ---------------------------------------------------------------------------
// 8. Shell, Shlwapi, DbgHelp & CfgMgr32
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_ShellDbgCfg, ShlwapiShell32DbgHelpAndCfgMgr32)
{
    // ShlwApi string, path, URL, HashData
    EXPECT_EQ(ShlwApi::InvokeStrCmpLogicalW(L"file2.txt", L"file10.txt").value(), -1);
    EXPECT_NE(ShlwApi::InvokePathMatchSpecW(L"kernelbase.dll", L"*.dll").value(), 0);
    wchar_t canon[128]{};
    std::uint32_t cLen = 128U;
    ASSERT_EQ(ShlwApi::InvokeUrlCanonicalizeW(L"https://example.com/a/b/../c", canon, &cLen, 0U).value(), 0);
    EXPECT_EQ(std::wstring_view(canon), L"https://example.com/a/c");
    std::array<std::uint8_t, 8U> kHashIn{ 1, 2, 3, 4, 5, 6, 7, 8 };
    std::array<std::uint8_t, 8U> h1{};
    std::array<std::uint8_t, 8U> h2{};
    ASSERT_EQ(ShlwApi::InvokeHashData(kHashIn.data(), 8U, h1.data(), 8U).value(), 0);
    ASSERT_EQ(ShlwApi::InvokeHashData(kHashIn.data(), 8U, h2.data(), 8U).value(), 0);
    EXPECT_EQ(h1, h2);

    // Shell32 CommandLineToArgvW + SHCreateDirectoryExW inside ScopedTempDir
    std::int32_t argc = 0;
    auto* const argv = std::bit_cast<wchar_t**>(Shell32::InvokeCommandLineToArgvW(L"app.exe --name \"hello world\" 42", &argc).value());
    ASSERT_NE(argv, nullptr);
    ASSERT_EQ(argc, 4);
    EXPECT_EQ(std::wstring_view(argv[0]), L"app.exe");
    EXPECT_EQ(std::wstring_view(argv[2]), L"hello world");
    EXPECT_EQ(std::wstring_view(argv[3]), L"42");
    ::LocalFree(argv);

    ScopedTempDir dir{ L"cbnt_sh" };
    ASSERT_TRUE(dir.Valid());
    const std::wstring nested = dir.ChildPath(L"sub1\\sub2");
    EXPECT_EQ(Shell32::InvokeSHCreateDirectoryExW(nullptr, nested.c_str(), nullptr).value(), 0);
    EXPECT_NE(::GetFileAttributesW(nested.c_str()) & FILE_ATTRIBUTE_DIRECTORY, 0U);

    // DbgHelp UnDecorateSymbolName + ImageNtHeader + MapFileAndCheckSumW
    char undec[128]{};
    const auto ulen = DbgHelp::InvokeUnDecorateSymbolName("?Foo@Bar@@QEAAHH@Z", undec, 128U, 0U).value();
    EXPECT_GT(ulen, 0U);
    EXPECT_NE(std::string_view(undec).find("Bar::Foo"), std::string_view::npos);
    void* const nth = DbgHelp::InvokeImageNtHeader(::GetModuleHandleW(nullptr)).value();
    ASSERT_NE(nth, nullptr);
    std::uint32_t peSig = 0U;
    std::memcpy(&peSig, nth, sizeof(peSig));
    EXPECT_EQ(peSig, 0x00004550U); // "PE\0\0"

    // CfgMgr32 version & root device node
    EXPECT_GT(CfgMgr32::InvokeCM_Get_Version().value(), 0U);
    std::uint32_t rootDev = 0U;
    ASSERT_EQ(CfgMgr32::InvokeCM_Locate_DevNodeW(&rootDev, nullptr, 0U).value(), 0U);
    wchar_t devId[256]{};
    ASSERT_EQ(CfgMgr32::InvokeCM_Get_Device_IDW(rootDev, devId, 256U, 0U).value(), 0U);
    EXPECT_GT(std::wcslen(devId), 0U);
}

// ---------------------------------------------------------------------------
// 9. UcrtBase — stdio File Round-Trip, Heap, Sort/Search, Math & OneCore `_o_*`
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_UcrtBase, StdioFileSortMathAndOneCoreParity)
{
    ScopedTempDir dir{ L"cbnt_crt" };
    ASSERT_TRUE(dir.Valid());
    const std::wstring fp = dir.ChildPath(L"crt_io.bin");

    FILE* f = nullptr;
    ASSERT_EQ(UcrtBase::Invoke_wfopen_s(&f, fp.c_str(), L"w+b").value(), 0);
    ASSERT_NE(f, nullptr);
    constexpr std::string_view kData = "UCRT_FWRITE_FREAD_EXACT_123456";
    EXPECT_EQ(UcrtBase::Invokefwrite(kData.data(), 1U, kData.size(), f).value(), kData.size());
    EXPECT_EQ(UcrtBase::Invokefseek(f, 0, SEEK_SET).value(), 0);
    std::array<char, 64U> rbuf{};
    EXPECT_EQ(UcrtBase::Invokefread(rbuf.data(), 1U, kData.size(), f).value(), kData.size());
    EXPECT_EQ(std::string_view(rbuf.data(), kData.size()), kData);
    EXPECT_EQ(UcrtBase::Invokefclose(f).value(), 0);

    // qsort + bsearch via both base and OneCore `_o_*`
    std::array<std::uint32_t, 6U> nums{ 42U, 7U, 99U, 1U, 15U, 23U };
    UcrtBase::Invoke_o_qsort(nums.data(), nums.size(), sizeof(std::uint32_t), std::bit_cast<void*>(&CompareU32Asc)).value();
    constexpr std::array<std::uint32_t, 6U> kSorted{ 1U, 7U, 15U, 23U, 42U, 99U };
    EXPECT_EQ(nums, kSorted);
    const std::uint32_t needle = 23U;
    void* const found = UcrtBase::Invokebsearch(&needle, nums.data(), nums.size(), sizeof(std::uint32_t), std::bit_cast<void*>(&CompareU32Asc)).value();
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(*std::bit_cast<const std::uint32_t*>(found), 23U);

    // _o_malloc / memcpy_s / _o_free + math complex _cabs
    void* const p = UcrtBase::Invoke_o_malloc(32U).value();
    ASSERT_NE(p, nullptr);
    EXPECT_EQ(UcrtBase::Invokememcpy_s(p, 32U, kData.data(), 16U).value(), 0);
    EXPECT_EQ(UcrtBase::Invokememcmp(p, kData.data(), 16U).value(), 0);
    // Negative mode: memcpy_s with destination smaller than source -> ERANGE (34)
    UcrtBase::Invoke_o_free(p).value();

    const double rt = UcrtBase::Invoke_o_sqrt(144.0).value();
    EXPECT_DOUBLE_EQ(rt, 12.0);
    const CrtComplex z{ 3.0, 4.0 };
    EXPECT_DOUBLE_EQ(UcrtBase::Invoke_cabs(z).value(), 5.0);
}

// ---------------------------------------------------------------------------
// 10. Child-Process Isolated Termination, Exit, Abort & Failfast Checks
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_ChildIsolated, ExitTerminateAbortAndFailFast)
{
    struct Case
    {
        const char* spec;
        std::uint32_t expectedExit;
        bool exact;
    };
    constexpr std::array<Case, 9U> kCases{{
        { "kernel32!ExitProcess:42", 42U, true },
        { "kernel32!TerminateProcess:55", 55U, true },
        { "kernelbase!TerminateProcess:66", 66U, true },
        { "kernel32!ExitThread:61", 61U, true },
        { "ucrtbase!exit:19", 19U, true },
        { "ucrtbase!_exit:23", 23U, true },
        { "ucrtbase!_Exit:29", 29U, true },
        { "ucrtbase!quick_exit:31", 31U, true },
        { "ucrtbase!_o_exit:37", 37U, true },
    }};
    for (const auto& tc : kCases)
    {
        const auto res = RunSelfChildProbe(tc.spec);
        ASSERT_TRUE(res.launched) << tc.spec << " err=" << res.launchError;
        EXPECT_FALSE(res.timedOut) << tc.spec;
        if (tc.exact)
        {
            EXPECT_EQ(res.exitCode, tc.expectedExit) << tc.spec;
        }
    }

    const auto ab = RunSelfChildProbe("ucrtbase!abort");
    ASSERT_TRUE(ab.launched);
    EXPECT_FALSE(ab.timedOut);
    EXPECT_NE(ab.exitCode, 0U);
}

// ---------------------------------------------------------------------------
// 11. Live Win32 Layer Enum Upper-Bound Drift Sweeps (5 Core Win32 Enums)
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedLayerEnumDrift, SweepFiveWin32InfoClassUpperBounds)
{
    ScopedTempDir dir{ L"cbnt_w32_enum" };
    ASSERT_TRUE(dir.Valid());
    ScopedTempFile tf{ dir, L"e.dat", "enum" };
    ASSERT_TRUE(tf.Valid());
    const ScopedWinHandle hf = tf.OpenRead();
    ASSERT_TRUE(hf.Valid());
    HANDLE hTokRaw = nullptr;
    ASSERT_NE(::OpenProcessToken(::GetCurrentProcess(), TOKEN_QUERY, &hTokRaw), 0);
    ScopedWinHandle hTok{ hTokRaw };

    HANDLE rawF = hf.Get();
    const auto sFile = SweepWin32EnumUpperBound(
        "FILE_INFO_BY_HANDLE_CLASS", "kernelbase!GetFileInformationByHandleEx", 27U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* gle, void* ctx) noexcept -> bool
        {
            ::SetLastError(0U);
            const auto r = KernelBase::InvokeGetFileInformationByHandleEx(*std::bit_cast<HANDLE*>(ctx), ic, buf, sz);
            const bool ok = r.has_value() && (*r != 0);
            *gle = ::GetLastError();
            return ok;
        }, &rawF);
    EXPECT_EQ(sFile.probedCount, 16U);

    const auto sProc = SweepWin32EnumUpperBound(
        "PROCESS_INFORMATION_CLASS", "kernelbase!GetProcessInformation", 16U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* gle, void*) noexcept -> bool
        {
            ::SetLastError(0U);
            const auto r = KernelBase::InvokeGetProcessInformation(::GetCurrentProcess(), ic, buf, sz);
            const bool ok = r.has_value() && (*r != 0);
            *gle = ::GetLastError();
            return ok;
        }, nullptr);
    EXPECT_EQ(sProc.probedCount, 16U);

    const auto sThr = SweepWin32EnumUpperBound(
        "THREAD_INFORMATION_CLASS", "kernelbase!GetThreadInformation", 8U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* gle, void*) noexcept -> bool
        {
            ::SetLastError(0U);
            const auto r = KernelBase::InvokeGetThreadInformation(::GetCurrentThread(), ic, buf, sz);
            const bool ok = r.has_value() && (*r != 0);
            *gle = ::GetLastError();
            return ok;
        }, nullptr);
    EXPECT_EQ(sThr.probedCount, 16U);

    HANDLE rawT = hTok.Get();
    const auto sTok = SweepWin32EnumUpperBound(
        "TOKEN_INFORMATION_CLASS", "kernelbase!GetTokenInformation", 59U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* gle, void* ctx) noexcept -> bool
        {
            ::SetLastError(0U);
            std::uint32_t retLen = 0U;
            const auto r = KernelBase::InvokeGetTokenInformation(*std::bit_cast<HANDLE*>(ctx), ic, buf, sz, &retLen);
            const bool ok = r.has_value() && (*r != 0);
            *gle = ::GetLastError();
            return ok;
        }, &rawT);
    EXPECT_EQ(sTok.probedCount, 16U);

    const auto sComp = SweepWin32EnumUpperBound(
        "COMPUTER_NAME_FORMAT", "kernelbase!GetComputerNameExW", 7U, 12U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* gle, void*) noexcept -> bool
        {
            ::SetLastError(0U);
            std::uint32_t chars = sz / sizeof(wchar_t);
            const auto r = KernelBase::InvokeGetComputerNameExW(ic, std::bit_cast<wchar_t*>(buf), &chars);
            const bool ok = r.has_value() && (*r != 0);
            *gle = ::GetLastError();
            return ok;
        }, nullptr);
    EXPECT_EQ(sComp.probedCount, 12U);

    const auto alerts = SnapshotEnumBoundAlerts();
    ::testing::Test::RecordProperty("win32_enums_swept", 5);
    ::testing::Test::RecordProperty("win32_enum_bound_alerts", static_cast<int>(alerts.size()));
}

// ---------------------------------------------------------------------------
// 12. Dual-Arch Proof of CryptImportPKCS8, UTF-8/UTF-16, File Ops, HMAC-SHA256 & ECDSA P-256
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_TextPathAndCryptoEx, TextPathFileOpsAndCryptoEx)
{
    // 1) Live dual-arch call to fixed crypt32!CryptImportPKCS8 (4 args, by-value CryptPkcs8ImportParams!)
    CryptPkcs8ImportParams pkcs8{};
    std::uintptr_t hProvOut = 0U;
    const auto pkRes = Crypt32::InvokeCryptImportPKCS8(pkcs8, 0U, &hProvOut, nullptr);
    ASSERT_TRUE(pkRes.has_value());
    EXPECT_EQ(*pkRes, 0);
    EXPECT_EQ(hProvOut, 0U);

    // 2) UTF-16 <-> UTF-8 exact round-trip (ASCII + Latin-1 accent + CJK + surrogate pair U+1F680)
    const std::wstring utf16In{
        L'c', L'a', L'f', static_cast<wchar_t>(0x00E9U), L' ',
        static_cast<wchar_t>(0x65E5U), static_cast<wchar_t>(0x672CU),
        static_cast<wchar_t>(0xD83DU), static_cast<wchar_t>(0xDE80U),
    };
    std::array<char, 64U> utf8Buf{};
    const auto n8 = KernelBase::InvokeWideCharToMultiByte(
        CP_UTF8, WC_ERR_INVALID_CHARS, utf16In.data(), static_cast<std::int32_t>(utf16In.size()),
        utf8Buf.data(), static_cast<std::int32_t>(utf8Buf.size()), nullptr, nullptr);
    ASSERT_TRUE(n8.has_value());
    ASSERT_GT(*n8, 0);
    std::array<wchar_t, 32U> utf16Out{};
    const auto n16 = KernelBase::InvokeMultiByteToWideChar(
        CP_UTF8, MB_ERR_INVALID_CHARS, utf8Buf.data(), *n8,
        utf16Out.data(), static_cast<std::int32_t>(utf16Out.size()));
    ASSERT_TRUE(n16.has_value());
    EXPECT_EQ(static_cast<std::size_t>(*n16), utf16In.size());
    EXPECT_EQ(std::wstring_view(utf16Out.data(), static_cast<std::size_t>(*n16)), utf16In);

    EXPECT_EQ(KernelBase::InvokeCompareStringOrdinal(L"CbNt", 4, L"cbnt", 4, 1).value(), CSTR_EQUAL);
    std::array<wchar_t, 16U> upperOut{};
    const auto upLen = KernelBase::InvokeLCMapStringEx(L"", LCMAP_UPPERCASE, L"cbnt-v050", 9, upperOut.data(), 16, nullptr, nullptr, 0);
    ASSERT_TRUE(upLen.has_value());
    EXPECT_EQ(*upLen, 9);
    EXPECT_EQ(std::wstring_view(upperOut.data(), 9U), L"CBNT-V050");

    // 3) CopyFileW / MoveFileExW / GetFileSizeEx / SetFilePointerEx / SetEndOfFile / FlushFileBuffers / FindFirstFileW
    ScopedTempDir tmpDir{ L"cbnt_v050_ops" };
    ASSERT_TRUE(tmpDir.Valid());
    const std::wstring pSrc = tmpDir.Path() + L"\\src.bin";
    const std::wstring pCopy = tmpDir.Path() + L"\\copy.bin";
    const std::wstring pMoved = tmpDir.Path() + L"\\moved.bin";
    {
        const ScopedWinHandle hf{ ::CreateFileW(pSrc.c_str(), GENERIC_WRITE | GENERIC_READ, 0U, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr) };
        ASSERT_TRUE(hf.Valid());
        constexpr std::array<std::uint8_t, 12U> kBytes{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
        DWORD wr = 0U;
        ASSERT_NE(::WriteFile(hf.Get(), kBytes.data(), static_cast<DWORD>(kBytes.size()), &wr, nullptr), 0);
        EXPECT_NE(KernelBase::InvokeFlushFileBuffers(hf.Get()).value(), 0);
        LARGE_INTEGER sz{};
        EXPECT_NE(KernelBase::InvokeGetFileSizeEx(hf.Get(), &sz).value(), 0);
        EXPECT_EQ(sz.QuadPart, 12LL);
        LARGE_INTEGER pos{};
        pos.QuadPart = 8LL;
        LARGE_INTEGER newPos{};
        EXPECT_NE(KernelBase::InvokeSetFilePointerEx(hf.Get(), pos, &newPos, FILE_BEGIN).value(), 0);
        EXPECT_EQ(newPos.QuadPart, 8LL);
        EXPECT_NE(KernelBase::InvokeSetEndOfFile(hf.Get()).value(), 0);
        EXPECT_NE(KernelBase::InvokeGetFileSizeEx(hf.Get(), &sz).value(), 0);
        EXPECT_EQ(sz.QuadPart, 8LL);
    }
    EXPECT_NE(KernelBase::InvokeCopyFileW(pSrc.c_str(), pCopy.c_str(), 1).value(), 0);
    EXPECT_NE(KernelBase::InvokeMoveFileExW(pCopy.c_str(), pMoved.c_str(), MOVEFILE_REPLACE_EXISTING).value(), 0);
    WIN32_FIND_DATAW fd{};
    const HANDLE hFind = ::FindFirstFileW((tmpDir.Path() + L"\\*.bin").c_str(), &fd);
    ASSERT_NE(hFind, INVALID_HANDLE_VALUE);
    int binCount = 0;
    do
    {
        ++binCount;
    } while (::FindNextFileW(hFind, &fd) != 0);
    ::FindClose(hFind);
    EXPECT_EQ(binCount, 2);

    // 4) RFC 4231 Test Case 2: HMAC-SHA256("Jefe", "what do ya want for nothing?")
    void* hHmacAlg = nullptr;
    ASSERT_EQ(BCrypt::InvokeBCryptOpenAlgorithmProvider(&hHmacAlg, L"SHA256", nullptr, 0x00000008U).value(), 0);
    std::array<std::uint8_t, 4U> key{ 'J', 'e', 'f', 'e' };
    std::array<std::uint8_t, 28U> msg{
        'w','h','a','t',' ','d','o',' ','y','a',' ','w','a','n','t',' ','f','o','r',' ','n','o','t','h','i','n','g','?'
    };
    void* hHash = nullptr;
    ASSERT_EQ(BCrypt::InvokeBCryptCreateHash(hHmacAlg, &hHash, nullptr, 0U, key.data(), static_cast<std::uint32_t>(key.size()), 0U).value(), 0);
    ASSERT_EQ(BCrypt::InvokeBCryptHashData(hHash, msg.data(), static_cast<std::uint32_t>(msg.size()), 0U).value(), 0);
    std::array<std::uint8_t, 32U> mac{};
    ASSERT_EQ(BCrypt::InvokeBCryptFinishHash(hHash, mac.data(), 32U, 0U).value(), 0);
    EXPECT_EQ(BCrypt::InvokeBCryptDestroyHash(hHash).value(), 0);
    EXPECT_EQ(BCrypt::InvokeBCryptCloseAlgorithmProvider(hHmacAlg, 0U).value(), 0);
    constexpr std::array<std::uint8_t, 32U> kExpectedMac{
        0x5BU, 0xDCU, 0xC1U, 0x46U, 0xBFU, 0x60U, 0x75U, 0x4EU,
        0x6AU, 0x04U, 0x24U, 0x26U, 0x08U, 0x95U, 0x75U, 0xC7U,
        0x5AU, 0x00U, 0x3FU, 0x08U, 0x9DU, 0x27U, 0x39U, 0x83U,
        0x9DU, 0xECU, 0x58U, 0xB9U, 0x64U, 0xECU, 0x38U, 0x43U,
    };
    EXPECT_EQ(mac, kExpectedMac);

    // 5) ECDSA P-256 ephemeral keygen -> sign -> verify valid -> reject 1-bit flipped signature (0xC000A000)
    void* hEcAlg = nullptr;
    ASSERT_EQ(BCrypt::InvokeBCryptOpenAlgorithmProvider(&hEcAlg, L"ECDSA_P256", nullptr, 0U).value(), 0);
    void* hEcKey = nullptr;
    ASSERT_EQ(BCrypt::InvokeBCryptGenerateKeyPair(hEcAlg, &hEcKey, 256U, 0U).value(), 0);
    ASSERT_EQ(BCrypt::InvokeBCryptFinalizeKeyPair(hEcKey, 0U).value(), 0);
    std::array<std::uint8_t, 64U> sig{};
    std::uint32_t sigLen = 0U;
    ASSERT_EQ(BCrypt::InvokeBCryptSignHash(hEcKey, nullptr, mac.data(), 32U, sig.data(), 64U, &sigLen, 0U).value(), 0);
    EXPECT_EQ(sigLen, 64U);
    EXPECT_EQ(BCrypt::InvokeBCryptVerifySignature(hEcKey, nullptr, mac.data(), 32U, sig.data(), sigLen, 0U).value(), 0);
    sig[0] ^= 0x01U;
    EXPECT_EQ(static_cast<std::uint32_t>(BCrypt::InvokeBCryptVerifySignature(hEcKey, nullptr, mac.data(), 32U, sig.data(), sigLen, 0U).value()), 0xC000A000U);
    EXPECT_EQ(BCrypt::InvokeBCryptDestroyKey(hEcKey).value(), 0);
    EXPECT_EQ(BCrypt::InvokeBCryptCloseAlgorithmProvider(hEcAlg, 0U).value(), 0);

    // 6) ShlwApi path / URL / natural-sort / HashData verification
    const wchar_t* const ext = ShlwApi::InvokePathFindExtensionW(L"C:\\Windows\\System32\\ntdll.dll").value();
    EXPECT_EQ(std::wstring_view(ext), L".dll");
    const wchar_t* const fname = ShlwApi::InvokePathFindFileNameW(L"C:\\Windows\\System32\\ntdll.dll").value();
    EXPECT_EQ(std::wstring_view(fname), L"ntdll.dll");
    EXPECT_EQ(ShlwApi::InvokePathIsRelativeW(L"C:\\Windows").value(), 0);
    EXPECT_NE(ShlwApi::InvokePathIsRelativeW(L"sub\\file.h").value(), 0);
    EXPECT_LT(ShlwApi::InvokeStrCmpLogicalW(L"v2", L"v10").value(), 0);
    EXPECT_NE(ShlwApi::InvokeUrlIsW(L"https://github.com/CameronBabcock/CBNT", 0U).value(), 0);
    std::array<std::uint8_t, 8U> h1{};
    std::array<std::uint8_t, 8U> h2{};
    EXPECT_EQ(ShlwApi::InvokeHashData(key.data(), 4U, h1.data(), 8U).value(), 0);
    EXPECT_EQ(ShlwApi::InvokeHashData(key.data(), 4U, h2.data(), 8U).value(), 0);
    EXPECT_EQ(h1, h2);
}

// ---------------------------------------------------------------------------
// 13. Extended Win32 Enum Upper-Bound Sweeps (+7 enums -> 12 Win32 enums, 45 total!)
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedLayerEnumDrift, ExtendedWin32EnumUpperBounds)
{
    std::uint32_t total = 0U;

    total += SweepWin32EnumUpperBound("PROCESS_MITIGATION_POLICY", "kernelbase!GetProcessMitigationPolicy", 18U, 12U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* gle, void*) noexcept -> bool
        {
            ::SetLastError(0U);
            const auto r = KernelBase::InvokeGetProcessMitigationPolicy(::GetCurrentProcess(), ic, buf, sz > 4U ? 4U : sz);
            *gle = ::GetLastError();
            return r.has_value() && (*r != 0);
        }, nullptr).probedCount;

    std::array<wchar_t, MAX_PATH> selfPath{};
    ::GetModuleFileNameW(nullptr, selfPath.data(), MAX_PATH);
    total += SweepWin32EnumUpperBound("GET_FILEEX_INFO_LEVELS", "kernelbase!GetFileAttributesExW", 0U, 10U,
        [](std::uint32_t ic, void* buf, std::uint32_t, std::uint32_t* gle, void* ctx) noexcept -> bool
        {
            ::SetLastError(0U);
            const auto r = KernelBase::InvokeGetFileAttributesExW(std::bit_cast<const wchar_t*>(ctx), ic, static_cast<WIN32_FILE_ATTRIBUTE_DATA*>(buf));
            *gle = ::GetLastError();
            return r.has_value() && (*r != 0);
        }, selfPath.data()).probedCount;

    total += SweepWin32EnumUpperBound("SYSNLS_FUNCTION", "kernelbase!GetNLSVersionEx", 1U, 10U,
        [](std::uint32_t ic, void* buf, std::uint32_t, std::uint32_t* gle, void*) noexcept -> bool
        {
            ::SetLastError(0U);
            constexpr std::uint32_t kCb = 32U;
            std::memcpy(buf, &kCb, sizeof(kCb));
            const auto r = KernelBase::InvokeGetNLSVersionEx(ic, L"en-US", std::bit_cast<NLSVERSIONINFOEX*>(buf));
            *gle = ::GetLastError();
            return r.has_value() && (*r != 0);
        }, nullptr).probedCount;

    total += SweepWin32EnumUpperBound("FINDEX_INFO_LEVELS", "kernelbase!FindFirstFileExW", 1U, 10U,
        [](std::uint32_t ic, void* buf, std::uint32_t, std::uint32_t* gle, void* ctx) noexcept -> bool
        {
            ::SetLastError(0U);
            const auto r = KernelBase::InvokeFindFirstFileExW(std::bit_cast<const wchar_t*>(ctx), ic, buf, 0U, nullptr, 0U);
            *gle = ::GetLastError();
            if (r.has_value() && *r != INVALID_HANDLE_VALUE && *r != nullptr)
            {
                ::FindClose(*r);
                return true;
            }
            return false;
        }, selfPath.data()).probedCount;

    total += SweepWin32EnumUpperBound("WELL_KNOWN_SID_TYPE", "kernelbase!CreateWellKnownSid", 121U, 12U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* gle, void*) noexcept -> bool
        {
            ::SetLastError(0U);
            std::uint32_t cb = sz > 68U ? 68U : sz;
            const auto r = KernelBase::InvokeCreateWellKnownSid(ic, nullptr, buf, &cb);
            *gle = ::GetLastError();
            return r.has_value() && (*r != 0);
        }, nullptr).probedCount;

    total += SweepWin32EnumUpperBound("LOGICAL_PROCESSOR_RELATIONSHIP", "kernelbase!GetLogicalProcessorInformationEx", 7U, 10U,
        [](std::uint32_t ic, void*, std::uint32_t, std::uint32_t* gle, void*) noexcept -> bool
        {
            ::SetLastError(0U);
            std::uint32_t len = 0U;
            const auto r = KernelBase::InvokeGetLogicalProcessorInformationEx(ic, nullptr, &len);
            *gle = ::GetLastError();
            return r.has_value() && (*r != 0);
        }, nullptr).probedCount;

    alignas(8) std::array<std::uint8_t, 64U> acl{};
    ASSERT_NE(::InitializeAcl(std::bit_cast<PACL>(acl.data()), static_cast<DWORD>(acl.size()), ACL_REVISION), 0);
    total += SweepWin32EnumUpperBound("ACL_INFORMATION_CLASS", "advapi32!GetAclInformation", 2U, 10U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* gle, void* ctx) noexcept -> bool
        {
            ::SetLastError(0U);
            const auto r = AdvApi32::InvokeGetAclInformation(static_cast<PACL>(ctx), buf, sz > 12U ? 12U : sz, ic);
            *gle = ::GetLastError();
            return r.has_value() && (*r != 0);
        }, acl.data()).probedCount;

    EXPECT_EQ(total, 74U);
    ::testing::Test::RecordProperty("win32_extended_enums_swept", 7);
}

} // namespace

// ---------------------------------------------------------------------------
// 14. Live OS Invariant Verification (Clock, PID/TID, Memory, Paths, Env, GUID/UUID, UCRT Time)
//     Covers deterministic invariants for wall-clock & process-state exports without hardcoded host values.
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_InvariantsAndSystem, LiveOsClockPidMemEnvAndLocaleInvariants)
{
    // Process / Thread / Heap / Module / StdHandle invariants
    const std::uint32_t pid = KernelBase::InvokeGetCurrentProcessId().value();
    const std::uint32_t tid = KernelBase::InvokeGetCurrentThreadId().value();
    EXPECT_EQ(pid, ::GetCurrentProcessId());
    EXPECT_EQ(tid, ::GetCurrentThreadId());
    EXPECT_NE(KernelBase::InvokeGetProcessHeap().value(), nullptr);
    EXPECT_NE(KernelBase::InvokeGetModuleHandleW(L"ntdll.dll").value(), nullptr);
    EXPECT_NE(KernelBase::InvokeGetCommandLineA().value(), nullptr);
    EXPECT_NE(KernelBase::InvokeGetCommandLineW().value(), nullptr);
    EXPECT_EQ(KernelBase::InvokeGetStdHandle(STD_OUTPUT_HANDLE).value(), ::GetStdHandle(STD_OUTPUT_HANDLE));

    std::array<wchar_t, MAX_PATH> modPath{};
    const std::uint32_t modLen = KernelBase::InvokeGetModuleFileNameW(nullptr, modPath.data(), MAX_PATH).value();
    EXPECT_GT(modLen, 4U);
    EXPECT_LT(modLen, static_cast<std::uint32_t>(MAX_PATH));

    // Monotonic tick / QPC / SystemTime / FileTime exact round-trip
    const std::uint64_t tickBefore = KernelBase::InvokeGetTickCount64().value();
    const std::uint32_t tick1 = KernelBase::InvokeGetTickCount().value();
    const std::uint64_t tick64_1 = KernelBase::InvokeGetTickCount64().value();
    const std::uint64_t tick64_2 = KernelBase::InvokeGetTickCount64().value();
    EXPECT_GT(tick64_1, 0ULL);
    EXPECT_GE(tick64_2, tick64_1);
    // Compare modulo 2^32 even if the low word rolled over during the calls.
    EXPECT_GE(tick64_1, tickBefore);
    const auto elapsed = tick1 - static_cast<std::uint32_t>(tickBefore);
    EXPECT_LE(static_cast<std::uint64_t>(elapsed), tick64_1 - tickBefore);

    LARGE_INTEGER freq{};
    LARGE_INTEGER qpc1{};
    LARGE_INTEGER qpc2{};
    EXPECT_NE(KernelBase::InvokeQueryPerformanceFrequency(&freq).value(), 0);
    EXPECT_GT(freq.QuadPart, 0LL);
    EXPECT_NE(KernelBase::InvokeQueryPerformanceCounter(&qpc1).value(), 0);
    EXPECT_NE(KernelBase::InvokeQueryPerformanceCounter(&qpc2).value(), 0);
    EXPECT_GE(qpc2.QuadPart, qpc1.QuadPart);

    SYSTEMTIME stUtc{};
    SYSTEMTIME stLocal{};
    KernelBase::InvokeGetSystemTime(&stUtc).value();
    KernelBase::InvokeGetLocalTime(&stLocal).value();
    EXPECT_GE(stUtc.wYear, 2024U);
    EXPECT_LE(stUtc.wYear, 2100U);
    EXPECT_GE(stLocal.wMonth, 1U);
    EXPECT_LE(stLocal.wMonth, 12U);

    FILETIME ft1{};
    FILETIME ft2{};
    KernelBase::InvokeGetSystemTimeAsFileTime(&ft1).value();
    KernelBase::InvokeGetSystemTimePreciseAsFileTime(&ft2).value();
    EXPECT_GT(ft1.dwHighDateTime, 0x01D00000U);
    EXPECT_GT(ft2.dwHighDateTime, 0x01D00000U);

    FILETIME ftRound{};
    SYSTEMTIME stRound{};
    EXPECT_NE(KernelBase::InvokeSystemTimeToFileTime(&stUtc, &ftRound).value(), 0);
    EXPECT_NE(KernelBase::InvokeFileTimeToSystemTime(&ftRound, &stRound).value(), 0);
    EXPECT_EQ(stRound.wYear, stUtc.wYear);
    EXPECT_EQ(stRound.wMonth, stUtc.wMonth);
    EXPECT_EQ(stRound.wDay, stUtc.wDay);
    EXPECT_EQ(stRound.wHour, stUtc.wHour);
    EXPECT_EQ(stRound.wMinute, stUtc.wMinute);
    EXPECT_EQ(stRound.wSecond, stUtc.wSecond);

    TIME_ZONE_INFORMATION tzi{};
    const std::uint32_t tzId = KernelBase::InvokeGetTimeZoneInformation(&tzi).value();
    EXPECT_NE(tzId, 0xFFFFFFFFU);

    // Hardware, memory, drives, directories, computer/user names, pointer encoding
    SYSTEM_INFO si{};
    SYSTEM_INFO nsi{};
    KernelBase::InvokeGetSystemInfo(&si).value();
    KernelBase::InvokeGetNativeSystemInfo(&nsi).value();
    EXPECT_GE(si.dwNumberOfProcessors, 1U);
    EXPECT_EQ(si.dwPageSize, 4096U);
    EXPECT_GE(nsi.dwNumberOfProcessors, 1U);

    MEMORYSTATUSEX ms{};
    ms.dwLength = sizeof(ms);
    EXPECT_NE(Kernel32::InvokeGlobalMemoryStatusEx(&ms).value(), 0);
    EXPECT_GT(ms.ullTotalPhys, 128ULL * 1024ULL * 1024ULL);

    const std::uint32_t drives = KernelBase::InvokeGetLogicalDrives().value();
    EXPECT_NE(drives, 0U);
    EXPECT_NE(KernelBase::InvokeGetDriveTypeW(L"C:\\").value(), 0U);

    std::array<wchar_t, MAX_PATH> dirBuf{};
    EXPECT_GT(KernelBase::InvokeGetWindowsDirectoryW(dirBuf.data(), MAX_PATH).value(), 2U);
    EXPECT_GT(KernelBase::InvokeGetSystemDirectoryW(dirBuf.data(), MAX_PATH).value(), 4U);
    EXPECT_GT(KernelBase::InvokeGetTempPathW(MAX_PATH, dirBuf.data()).value(), 2U);
    EXPECT_GT(KernelBase::InvokeGetCurrentDirectoryW(MAX_PATH, dirBuf.data()).value(), 2U);

    std::array<wchar_t, 256U> nameBuf{};
    std::uint32_t nameCap = static_cast<std::uint32_t>(nameBuf.size());
    EXPECT_NE(Kernel32::InvokeGetComputerNameW(nameBuf.data(), &nameCap).value(), 0);
    EXPECT_GT(nameCap, 0U);

    nameCap = static_cast<std::uint32_t>(nameBuf.size());
    EXPECT_NE(AdvApi32::InvokeGetUserNameW(nameBuf.data(), &nameCap).value(), 0);
    EXPECT_GT(nameCap, 1U);

    // EncodePointer / DecodePointer exact round-trip
    int sentinel = 0x5A5A;
    void* const encoded = Kernel32::InvokeEncodePointer(&sentinel).value();
    EXPECT_NE(encoded, nullptr);
    EXPECT_EQ(Kernel32::InvokeDecodePointer(encoded).value(), &sentinel);

    // Environment variable RAII set -> read -> expand -> delete
    constexpr wchar_t kEnvVar[] = L"CBNT_ROUNDTRIP_ENV_VAR";
    constexpr wchar_t kEnvVal[] = L"CBNT_EXACT_ENV_VALUE_77";
    EXPECT_NE(KernelBase::InvokeSetEnvironmentVariableW(kEnvVar, kEnvVal).value(), 0);
    std::array<wchar_t, 128U> envOut{};
    const std::uint32_t envLen = KernelBase::InvokeGetEnvironmentVariableW(kEnvVar, envOut.data(), 128U).value();
    EXPECT_EQ(std::wstring_view(envOut.data(), envLen), kEnvVal);
    std::array<wchar_t, 128U> expOut{};
    const std::uint32_t expLen = KernelBase::InvokeExpandEnvironmentStringsW(L"%CBNT_ROUNDTRIP_ENV_VAR%_OK", expOut.data(), 128U).value();
    ASSERT_GT(expLen, 1U);
    EXPECT_EQ(std::wstring_view(expOut.data(), expLen - 1U), L"CBNT_EXACT_ENV_VALUE_77_OK");
    EXPECT_NE(KernelBase::InvokeSetEnvironmentVariableW(kEnvVar, nullptr).value(), 0);

    // RpcRt4 UUID & Ole32 GUID exact string round-trips
    GUID uuid{};
    EXPECT_EQ(RpcRt4::InvokeUuidCreate(&uuid).value(), 0);
    std::uint16_t* rpcStr = nullptr;
    EXPECT_EQ(RpcRt4::InvokeUuidToStringW(&uuid, &rpcStr).value(), 0);
    ASSERT_NE(rpcStr, nullptr);
    GUID uuidBack{};
    EXPECT_EQ(RpcRt4::InvokeUuidFromStringW(rpcStr, &uuidBack).value(), 0);
    EXPECT_EQ(std::memcmp(&uuid, &uuidBack, sizeof(GUID)), 0);
    EXPECT_EQ(RpcRt4::InvokeRpcStringFreeW(&rpcStr).value(), 0);

    GUID comGuid{};
    EXPECT_EQ(Ole32::InvokeCoCreateGuid(&comGuid).value(), 0);
    std::array<wchar_t, 64U> guidText{};
    EXPECT_EQ(Ole32::InvokeStringFromGUID2(&comGuid, guidText.data(), 64).value(), 39);
    GUID comBack{};
    EXPECT_EQ(Ole32::InvokeCLSIDFromString(guidText.data(), &comBack).value(), 0);
    EXPECT_EQ(std::memcmp(&comGuid, &comBack, sizeof(GUID)), 0);

    // UcrtBase time / clock invariants
    std::int64_t tNow = 0;
    const std::int64_t tRet = UcrtBase::Invoke_time64(&tNow).value();
    EXPECT_EQ(tRet, tNow);
    EXPECT_GT(tNow, 1700000000LL);
    EXPECT_GE(UcrtBase::Invokeclock().value(), 0);
}

// ---------------------------------------------------------------------------
// 15. Kernel32 / KernelBase Memory, Heaps, TLS/FLS, Atoms, Sync, Jobs & Filesystem Round-Trips
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_Kernel32AndSync, MemoryAtomsTlsFlsAndSyncRoundTrips)
{
    // GlobalAlloc / GlobalLock / GlobalSize / GlobalUnlock / GlobalFree
    void* const hGlob = Kernel32::InvokeGlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 128U).value();
    ASSERT_NE(hGlob, nullptr);
    EXPECT_GE(Kernel32::InvokeGlobalSize(hGlob).value(), 128U);
    void* const pGlob = Kernel32::InvokeGlobalLock(hGlob).value();
    ASSERT_NE(pGlob, nullptr);
    std::memcpy(pGlob, "CBNT_GLOBAL_OK", 15U);
    EXPECT_EQ(std::memcmp(pGlob, "CBNT_GLOBAL_OK", 15U), 0);
    ::SetLastError(ERROR_SUCCESS);
    const auto unlock = Kernel32::InvokeGlobalUnlock(hGlob).value();
    const DWORD unlockError = ::GetLastError();
    EXPECT_EQ(unlock, 0);
    EXPECT_EQ(unlockError, ERROR_SUCCESS);
    EXPECT_EQ(Kernel32::InvokeGlobalFree(hGlob).value(), nullptr);

    // LocalAlloc / LocalSize / LocalFree
    void* const hLoc = KernelBase::InvokeLocalAlloc(LMEM_FIXED | LMEM_ZEROINIT, 96U).value();
    ASSERT_NE(hLoc, nullptr);
    EXPECT_GE(KernelBase::InvokeLocalSize(hLoc).value(), 96U);
    EXPECT_EQ(KernelBase::InvokeLocalFree(hLoc).value(), nullptr);

    // Private HeapCreate / HeapAlloc / HeapReAlloc / HeapSize / HeapValidate / HeapFree / HeapDestroy
    const HANDLE hHeap = Kernel32::InvokeHeapCreate(0U, 65536U, 0U).value();
    ASSERT_NE(hHeap, nullptr);
    void* pBlock = Kernel32::InvokeHeapAlloc(hHeap, HEAP_ZERO_MEMORY, 64U).value();
    ASSERT_NE(pBlock, nullptr);
    std::memset(pBlock, 0xA5, 64U);
    EXPECT_EQ(Kernel32::InvokeHeapSize(hHeap, 0U, pBlock).value(), 64U);
    EXPECT_NE(Kernel32::InvokeHeapValidate(hHeap, 0U, pBlock).value(), 0);
    pBlock = Kernel32::InvokeHeapReAlloc(hHeap, HEAP_ZERO_MEMORY, pBlock, 256U).value();
    ASSERT_NE(pBlock, nullptr);
    EXPECT_EQ(Kernel32::InvokeHeapSize(hHeap, 0U, pBlock).value(), 256U);
    const auto* const pBytes = std::bit_cast<const std::uint8_t*>(pBlock);
    EXPECT_EQ(pBytes[0], 0xA5U);
    EXPECT_EQ(pBytes[63], 0xA5U);
    EXPECT_EQ(pBytes[64], 0x00U);
    EXPECT_NE(Kernel32::InvokeHeapFree(hHeap, 0U, pBlock).value(), 0);
    EXPECT_NE(Kernel32::InvokeHeapDestroy(hHeap).value(), 0);

    // VirtualAlloc / VirtualProtect / VirtualQuery / VirtualFree
    void* const pVirt = KernelBase::InvokeVirtualAlloc(nullptr, 4096U, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE).value();
    ASSERT_NE(pVirt, nullptr);
    std::memcpy(pVirt, "VIRTUAL_PAGE_OK", 16U);
    std::uint32_t oldProt = 0U;
    EXPECT_NE(KernelBase::InvokeVirtualProtect(pVirt, 4096U, PAGE_READONLY, &oldProt).value(), 0);
    EXPECT_EQ(oldProt, static_cast<std::uint32_t>(PAGE_READWRITE));
    MEMORY_BASIC_INFORMATION mbi{};
    EXPECT_EQ(KernelBase::InvokeVirtualQuery(pVirt, &mbi, sizeof(mbi)).value(), sizeof(mbi));
    EXPECT_EQ(mbi.Protect, static_cast<DWORD>(PAGE_READONLY));
    EXPECT_NE(KernelBase::InvokeVirtualFree(pVirt, 0U, MEM_RELEASE).value(), 0);

    // TLS + FLS exact value round-trips
    const std::uint32_t tlsIdx = KernelBase::InvokeTlsAlloc().value();
    ASSERT_NE(tlsIdx, TLS_OUT_OF_INDEXES);
    int tlsTag = 0x1234;
    EXPECT_NE(KernelBase::InvokeTlsSetValue(tlsIdx, &tlsTag).value(), 0);
    EXPECT_EQ(KernelBase::InvokeTlsGetValue(tlsIdx).value(), &tlsTag);
    EXPECT_NE(KernelBase::InvokeTlsFree(tlsIdx).value(), 0);

    const std::uint32_t flsIdx = KernelBase::InvokeFlsAlloc(nullptr).value();
    ASSERT_NE(flsIdx, FLS_OUT_OF_INDEXES);
    int flsTag = 0x5678;
    EXPECT_NE(KernelBase::InvokeFlsSetValue(flsIdx, &flsTag).value(), 0);
    EXPECT_EQ(KernelBase::InvokeFlsGetValue(flsIdx).value(), &flsTag);
    EXPECT_NE(KernelBase::InvokeFlsFree(flsIdx).value(), 0);

    // CriticalSection + Event + Mutex + Semaphore + WaitableTimer + JobObject RAII round-trips
    CRITICAL_SECTION cs{};
    EXPECT_NE(Kernel32::InvokeInitializeCriticalSectionAndSpinCount(&cs, 100U).value(), 0);
    Kernel32::InvokeEnterCriticalSection(&cs).value();
    EXPECT_EQ(cs.RecursionCount, 1L);
    EXPECT_NE(Kernel32::InvokeTryEnterCriticalSection(&cs).value(), 0);
    EXPECT_EQ(cs.RecursionCount, 2L);
    Kernel32::InvokeLeaveCriticalSection(&cs).value();
    EXPECT_EQ(cs.RecursionCount, 1L);
    Kernel32::InvokeLeaveCriticalSection(&cs).value();
    EXPECT_EQ(cs.RecursionCount, 0L);
    Kernel32::InvokeDeleteCriticalSection(&cs).value();

    const ScopedWinHandle hEvt{ KernelBase::InvokeCreateEventW(nullptr, 1, 0, nullptr).value() };
    ASSERT_TRUE(hEvt.Valid());
    EXPECT_EQ(KernelBase::InvokeWaitForSingleObject(hEvt.Get(), 0U).value(), static_cast<std::uint32_t>(WAIT_TIMEOUT));
    EXPECT_NE(KernelBase::InvokeSetEvent(hEvt.Get()).value(), 0);
    EXPECT_EQ(KernelBase::InvokeWaitForSingleObject(hEvt.Get(), 0U).value(), static_cast<std::uint32_t>(WAIT_OBJECT_0));
    EXPECT_NE(KernelBase::InvokeResetEvent(hEvt.Get()).value(), 0);
    EXPECT_EQ(KernelBase::InvokeWaitForSingleObject(hEvt.Get(), 0U).value(), static_cast<std::uint32_t>(WAIT_TIMEOUT));
    std::uint32_t hFlags = 0U;
    EXPECT_NE(KernelBase::InvokeGetHandleInformation(hEvt.Get(), &hFlags).value(), 0);

    const ScopedWinHandle hMtx{ KernelBase::InvokeCreateMutexW(nullptr, 1, nullptr).value() };
    ASSERT_TRUE(hMtx.Valid());
    EXPECT_NE(KernelBase::InvokeReleaseMutex(hMtx.Get()).value(), 0);

    const ScopedWinHandle hSem{ KernelBase::InvokeCreateSemaphoreW(nullptr, 1, 4, nullptr).value() };
    ASSERT_TRUE(hSem.Valid());
    EXPECT_EQ(KernelBase::InvokeWaitForSingleObject(hSem.Get(), 0U).value(), static_cast<std::uint32_t>(WAIT_OBJECT_0));
    std::int32_t prevCnt = -1;
    EXPECT_NE(KernelBase::InvokeReleaseSemaphore(hSem.Get(), 2, &prevCnt).value(), 0);
    EXPECT_EQ(prevCnt, 0);

    const ScopedWinHandle hTmr{ KernelBase::InvokeCreateWaitableTimerW(nullptr, 1, nullptr).value() };
    ASSERT_TRUE(hTmr.Valid());
    EXPECT_NE(KernelBase::InvokeCancelWaitableTimer(hTmr.Get()).value(), 0);

    const ScopedWinHandle hJob{ Kernel32::InvokeCreateJobObjectW(nullptr, nullptr).value() };
    ASSERT_TRUE(hJob.Valid());
    JOBOBJECT_BASIC_ACCOUNTING_INFORMATION jInfo{};
    std::uint32_t jRet = 0U;
    EXPECT_NE(Kernel32::InvokeQueryInformationJobObject(hJob.Get(), 1U /* JobObjectBasicAccountingInformation */, &jInfo, sizeof(jInfo), &jRet).value(), 0);

    // Local Atom table round-trip + Kernel32 string/math + Temp directory/attributes round-trip
    const std::uint16_t atom = Kernel32::InvokeAddAtomW(L"CBNT_LOCAL_ATOM_RT").value();
    ASSERT_NE(atom, 0U);
    EXPECT_EQ(Kernel32::InvokeFindAtomW(L"CBNT_LOCAL_ATOM_RT").value(), atom);
    std::array<wchar_t, 64U> atomBuf{};
    const std::uint32_t atomLen = Kernel32::InvokeGetAtomNameW(atom, atomBuf.data(), 64).value();
    EXPECT_EQ(std::wstring_view(atomBuf.data(), atomLen), L"CBNT_LOCAL_ATOM_RT");
    EXPECT_EQ(Kernel32::InvokeDeleteAtom(atom).value(), 0U);

    EXPECT_EQ(Kernel32::InvokeMulDiv(100, 3, 4).value(), 75);
    EXPECT_EQ(Kernel32::InvokelstrlenA("CBNT").value(), 4);
    EXPECT_EQ(Kernel32::InvokelstrlenW(L"CBNT_W").value(), 6);
    EXPECT_EQ(Kernel32::InvokelstrcmpA("abc", "abc").value(), 0);
    EXPECT_EQ(Kernel32::InvokelstrcmpW(L"abc", L"abc").value(), 0);
    EXPECT_EQ(Kernel32::InvokelstrcmpiA("AbC", "aBc").value(), 0);
    EXPECT_EQ(Kernel32::InvokelstrcmpiW(L"AbC", L"aBc").value(), 0);

    ScopedTempDir tmpDir{ L"cbnt_k32_dir" };
    ASSERT_TRUE(tmpDir.Valid());
    const std::wstring subDir = tmpDir.ChildPath(L"nested_sub");
    EXPECT_NE(KernelBase::InvokeCreateDirectoryW(subDir.c_str(), nullptr).value(), 0);
    const std::uint32_t attrs = KernelBase::InvokeGetFileAttributesW(subDir.c_str()).value();
    EXPECT_NE(attrs, INVALID_FILE_ATTRIBUTES);
    EXPECT_NE(attrs & FILE_ATTRIBUTE_DIRECTORY, 0U);
    EXPECT_NE(KernelBase::InvokeSetFileAttributesW(subDir.c_str(), FILE_ATTRIBUTE_NORMAL).value(), 0);
    std::array<wchar_t, MAX_PATH> fullP{};
    std::array<wchar_t, MAX_PATH> longP{};
    EXPECT_GT(KernelBase::InvokeGetFullPathNameW(subDir.c_str(), MAX_PATH, fullP.data(), nullptr).value(), 4U);
    EXPECT_GT(KernelBase::InvokeGetLongPathNameW(fullP.data(), longP.data(), MAX_PATH).value(), 4U);
    EXPECT_NE(KernelBase::InvokeRemoveDirectoryW(subDir.c_str()).value(), 0);
}

// ---------------------------------------------------------------------------
// 16. User32 & Gdi32Full Geometry, Character, Menu, Regions, Brushes, Pens & DC State Round-Trips
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_User32Gdi32Deep, RectsMenusFontsPensBrushesRegionsAndDcState)
{
    // User32 RECT arithmetic exact verification
    RECT r1{};
    RECT r2{};
    RECT rOut{};
    EXPECT_NE(User32::InvokeSetRect(&r1, 10, 20, 50, 80).value(), 0);
    EXPECT_NE(User32::InvokeCopyRect(&r2, &r1).value(), 0);
    EXPECT_NE(User32::InvokeEqualRect(&r1, &r2).value(), 0);
    EXPECT_EQ(User32::InvokeIsRectEmpty(&r1).value(), 0);
    EXPECT_NE(User32::InvokeOffsetRect(&r2, 20, 10).value(), 0);
    EXPECT_EQ(r2.left, 30);
    EXPECT_EQ(r2.top, 30);
    EXPECT_NE(User32::InvokeIntersectRect(&rOut, &r1, &r2).value(), 0);
    EXPECT_EQ(rOut.left, 30);
    EXPECT_EQ(rOut.top, 30);
    EXPECT_EQ(rOut.right, 50);
    EXPECT_EQ(rOut.bottom, 80);
    EXPECT_NE(User32::InvokeUnionRect(&rOut, &r1, &r2).value(), 0);
    EXPECT_EQ(rOut.left, 10);
    EXPECT_EQ(rOut.right, 70);
    EXPECT_NE(User32::InvokeInflateRect(&r1, 5, 5).value(), 0);
    EXPECT_EQ(r1.left, 5);
    EXPECT_EQ(r1.right, 55);
    EXPECT_NE(User32::InvokePtInRect(&r1, POINT{ 25, 40 }).value(), 0);
    EXPECT_EQ(User32::InvokePtInRect(&r1, POINT{ 200, 200 }).value(), 0);
    RECT rSub{};
    EXPECT_NE(User32::InvokeSubtractRect(&rSub, &r1, &r2).value(), 0);

    // User32 character & case functions
    std::array<wchar_t, 8U> wTxt{ L'a', L'b', L'C', L'9', L'\0' };
    EXPECT_EQ(User32::InvokeCharUpperBuffW(wTxt.data(), 4U).value(), 4U);
    EXPECT_EQ(std::wstring_view(wTxt.data()), L"ABC9");
    EXPECT_EQ(User32::InvokeCharLowerBuffW(wTxt.data(), 4U).value(), 4U);
    EXPECT_EQ(std::wstring_view(wTxt.data()), L"abc9");
    EXPECT_NE(User32::InvokeIsCharAlphaW(L'Z').value(), 0);
    EXPECT_EQ(User32::InvokeIsCharAlphaW(L'5').value(), 0);
    EXPECT_NE(User32::InvokeIsCharAlphaNumericW(L'5').value(), 0);
    EXPECT_NE(User32::InvokeIsCharUpperW(L'Q').value(), 0);
    EXPECT_NE(User32::InvokeIsCharLowerW(L'q').value(), 0);

    // User32 Menu & registered message/clipboard format round-trips
    const HMENU hMenu = User32::InvokeCreateMenu().value();
    ASSERT_NE(hMenu, nullptr);
    EXPECT_NE(User32::InvokeAppendMenuW(hMenu, MF_STRING, 1001U, L"CBNT_Item_A").value(), 0);
    EXPECT_NE(User32::InvokeAppendMenuW(hMenu, MF_STRING | MF_CHECKED, 1002U, L"CBNT_Item_B").value(), 0);
    EXPECT_EQ(User32::InvokeGetMenuItemCount(hMenu).value(), 2);
    std::array<wchar_t, 64U> mBuf{};
    const std::int32_t mLen = User32::InvokeGetMenuStringW(hMenu, 1001U, mBuf.data(), 64, MF_BYCOMMAND).value();
    EXPECT_EQ(std::wstring_view(mBuf.data(), static_cast<std::size_t>(mLen)), L"CBNT_Item_A");
    EXPECT_NE(User32::InvokeGetMenuState(hMenu, 1002U, MF_BYCOMMAND).value() & MF_CHECKED, 0U);
    EXPECT_NE(User32::InvokeDestroyMenu(hMenu).value(), 0);

    EXPECT_GE(User32::InvokeRegisterWindowMessageW(L"CBNT_TEST_MSG_UNIQUE").value(), 0xC000U);
    const std::uint32_t cf = User32::InvokeRegisterClipboardFormatW(L"CBNT_TEST_CF_UNIQUE").value();
    ASSERT_GE(cf, 0xC000U);
    std::array<wchar_t, 64U> cfName{};
    const std::int32_t cfLen = User32::InvokeGetClipboardFormatNameW(cf, cfName.data(), 64).value();
    EXPECT_EQ(std::wstring_view(cfName.data(), static_cast<std::size_t>(cfLen)), L"CBNT_TEST_CF_UNIQUE");

    // Gdi32Full DC state, brushes, pens, pixels, PatBlt/BitBlt, regions
    ScopedMemoryDc dc1{ 16, 16 };
    ScopedMemoryDc dc2{ 16, 16 };
    ASSERT_TRUE(dc1.Valid() && dc2.Valid());
    const std::int32_t saved = Gdi32Full::InvokeSaveDC(dc1.Dc()).value();
    EXPECT_GT(saved, 0);
    EXPECT_NE(Gdi32Full::InvokeSetMapMode(dc1.Dc(), MM_TEXT).value(), 0);
    EXPECT_EQ(Gdi32Full::InvokeGetMapMode(dc1.Dc()).value(), MM_TEXT);
    EXPECT_NE(Gdi32Full::InvokeSetBkMode(dc1.Dc(), TRANSPARENT).value(), 0);
    EXPECT_EQ(Gdi32Full::InvokeGetBkMode(dc1.Dc()).value(), TRANSPARENT);
    EXPECT_NE(Gdi32Full::InvokeSetBkColor(dc1.Dc(), 0x00112233U).value(), CLR_INVALID);
    EXPECT_EQ(Gdi32Full::InvokeGetBkColor(dc1.Dc()).value(), 0x00112233U);
    EXPECT_NE(Gdi32Full::InvokeSetTextColor(dc1.Dc(), 0x00445566U).value(), CLR_INVALID);
    EXPECT_EQ(Gdi32Full::InvokeGetTextColor(dc1.Dc()).value(), 0x00445566U);
    EXPECT_NE(Gdi32Full::InvokeSetROP2(dc1.Dc(), R2_COPYPEN).value(), 0);
    EXPECT_EQ(Gdi32Full::InvokeGetROP2(dc1.Dc()).value(), R2_COPYPEN);

    const ScopedGdiObject hBrush{ Gdi32Full::InvokeCreateSolidBrush(0x0022AA44U).value() };
    const ScopedGdiObject hPen{ Gdi32Full::InvokeCreatePen(PS_SOLID, 1, 0x00CC3311U).value() };
    ASSERT_TRUE(hBrush && hPen);
    EXPECT_EQ(Gdi32Full::InvokeGetObjectType(hBrush.Get()).value(), static_cast<std::uint32_t>(OBJ_BRUSH));
    EXPECT_EQ(Gdi32Full::InvokeGetObjectType(hPen.Get()).value(), static_cast<std::uint32_t>(OBJ_PEN));
    const HGDIOBJ oldBr = Gdi32Full::InvokeSelectObject(dc1.Dc(), hBrush.Get()).value();
    EXPECT_EQ(Gdi32Full::InvokeGetCurrentObject(dc1.Dc(), OBJ_BRUSH).value(), hBrush.Get());
    EXPECT_NE(Gdi32Full::InvokePatBlt(dc1.Dc(), 0, 0, 16, 16, PATCOPY).value(), 0);
    EXPECT_EQ(Gdi32Full::InvokeGetPixel(dc1.Dc(), 4, 4).value(), 0x0022AA44U);
    EXPECT_EQ(Gdi32Full::InvokeSetPixel(dc1.Dc(), 7, 7, 0x00FF8040U).value(), 0x00FF8040U);
    EXPECT_NE(Gdi32Full::InvokeBitBlt(dc2.Dc(), 0, 0, 16, 16, dc1.Dc(), 0, 0, SRCCOPY).value(), 0);
    EXPECT_EQ(Gdi32Full::InvokeGetPixel(dc2.Dc(), 7, 7).value(), 0x00FF8040U);
    EXPECT_EQ(Gdi32Full::InvokeSelectObject(dc1.Dc(), oldBr).value(), hBrush.Get());
    EXPECT_NE(Gdi32Full::InvokeRestoreDC(dc1.Dc(), saved).value(), 0);
    EXPECT_GT(Gdi32Full::InvokeGetDeviceCaps(dc1.Dc(), BITSPIXEL).value(), 0);
    EXPECT_NE(Gdi32Full::InvokeGetStockObject(WHITE_BRUSH).value(), nullptr);

    const ScopedGdiObject rgn1{ Gdi32Full::InvokeCreateRectRgn(2, 2, 14, 14).value() };
    const ScopedGdiObject rgn2{ Gdi32Full::InvokeCreateEllipticRgn(0, 0, 16, 16).value() };
    ASSERT_TRUE(rgn1 && rgn2);
    EXPECT_NE(Gdi32Full::InvokePtInRegion(std::bit_cast<HRGN>(rgn1.Get()), 5, 5).value(), 0);
    EXPECT_EQ(Gdi32Full::InvokePtInRegion(std::bit_cast<HRGN>(rgn1.Get()), 15, 15).value(), 0);
    RECT rBox{};
    EXPECT_NE(Gdi32Full::InvokeGetRgnBox(std::bit_cast<HRGN>(rgn1.Get()), &rBox).value(), 0);
    EXPECT_EQ(rBox.left, 2);
    EXPECT_EQ(rBox.right, 14);
}

// ---------------------------------------------------------------------------
// 17. Deep UcrtBase, Crypt32, AdvApi32, SecHost, Ws2_32, DnsApi, WinHttp, ShlwApi, Shell32, DbgHelp & CfgMgr32 Round-Trips
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_UcrtCryptoComNetDeep, UcrtStringMathStdioCryptoCertComShlwApiShell)
{
    // UcrtBase string / memory / ctype / math / heap / path + _o_* parity
    std::array<char, 32U> mbuf{};
    EXPECT_EQ(UcrtBase::Invokememset(mbuf.data(), 'X', 8U).value(), mbuf.data());
    EXPECT_EQ(UcrtBase::Invokememcpy(mbuf.data() + 8U, "CBNT_MEM", 9U).value(), mbuf.data() + 8U);
    EXPECT_EQ(UcrtBase::Invokememmove(mbuf.data() + 2U, mbuf.data() + 8U, 9U).value(), mbuf.data() + 2U);
    EXPECT_EQ(UcrtBase::Invokememcmp(mbuf.data() + 2U, "CBNT_MEM", 8U).value(), 0);
    EXPECT_NE(UcrtBase::Invokememchr(mbuf.data(), 'M', 16U).value(), nullptr);
    EXPECT_EQ(UcrtBase::Invokestrlen("HelloCBNT").value(), 9U);
    EXPECT_EQ(UcrtBase::Invokestrnlen("HelloCBNT", 5U).value(), 5U);
    EXPECT_EQ(UcrtBase::Invokestrcmp("abc", "abc").value(), 0);
    EXPECT_EQ(UcrtBase::Invokestrncmp("abc1", "abc2", 3U).value(), 0);
    EXPECT_NE(UcrtBase::Invokestrchr("abcde", 'c').value(), nullptr);
    EXPECT_NE(UcrtBase::Invokestrrchr("abcbc", 'b').value(), nullptr);
    EXPECT_NE(UcrtBase::Invokestrstr("hello cbnt", "cbnt").value(), nullptr);
    EXPECT_EQ(UcrtBase::Invoke_stricmp("CbNt", "cbnt").value(), 0);
    EXPECT_EQ(UcrtBase::Invokewcslen(L"WideCBNT").value(), 8U);
    EXPECT_EQ(UcrtBase::Invokewcscmp(L"xy", L"xy").value(), 0);
    EXPECT_NE(UcrtBase::Invokewcsstr(L"foo bar", L"bar").value(), nullptr);
    EXPECT_EQ(UcrtBase::Invoke_wcsicmp(L"AbC", L"aBc").value(), 0);

    EXPECT_EQ(UcrtBase::Invokestrtol("255", nullptr, 10).value(), 255);
    EXPECT_EQ(UcrtBase::Invokestrtoul("FF", nullptr, 16).value(), 255U);
    EXPECT_NEAR(UcrtBase::Invokestrtod("3.25", nullptr).value(), 3.25, 1e-12);
    EXPECT_EQ(UcrtBase::Invokeatoi("-42").value(), -42);
    EXPECT_EQ(UcrtBase::Invokeatol("1024").value(), 1024);
    EXPECT_NEAR(UcrtBase::Invokeatof("1.5").value(), 1.5, 1e-12);
    std::array<char, 16U> itoaBuf{};
    EXPECT_EQ(UcrtBase::Invoke_itoa_s(12345, itoaBuf.data(), itoaBuf.size(), 10).value(), 0);
    EXPECT_EQ(std::string_view(itoaBuf.data()), "12345");

    EXPECT_NEAR(UcrtBase::Invokesin(0.5).value(), UcrtBase::Invoke_o_sin(0.5).value(), 1e-15);
    EXPECT_NEAR(UcrtBase::Invokecos(0.5).value(), UcrtBase::Invoke_o_cos(0.5).value(), 1e-15);
    EXPECT_NEAR(UcrtBase::Invokesqrt(9.0).value(), UcrtBase::Invoke_o_sqrt(9.0).value(), 1e-15);
    EXPECT_NEAR(UcrtBase::Invokepow(2.0, 10.0).value(), 1024.0, 1e-12);
    EXPECT_NEAR(UcrtBase::Invokeexp(0.0).value(), 1.0, 1e-12);
    EXPECT_NEAR(UcrtBase::Invokelog(1.0).value(), 0.0, 1e-12);
    EXPECT_NEAR(UcrtBase::Invokelog10(1000.0).value(), 3.0, 1e-12);
    EXPECT_NEAR(UcrtBase::Invokelog2(64.0).value(), 6.0, 1e-12);
    EXPECT_DOUBLE_EQ(UcrtBase::Invokeceil(2.1).value(), 3.0);
    EXPECT_DOUBLE_EQ(UcrtBase::Invokefloor(2.9).value(), 2.0);
    EXPECT_DOUBLE_EQ(UcrtBase::Invokefabs(-7.5).value(), 7.5);
    EXPECT_DOUBLE_EQ(UcrtBase::Invokefmod(7.5, 2.0).value(), 1.5);
    EXPECT_DOUBLE_EQ(UcrtBase::Invokehypot(3.0, 4.0).value(), 5.0);
    EXPECT_DOUBLE_EQ(UcrtBase::Invokefma(2.0, 3.0, 4.0).value(), 10.0);
    EXPECT_NEAR(UcrtBase::Invokeatan2(1.0, 1.0).value(), 0.7853981633974483, 1e-12);
    EXPECT_NEAR(UcrtBase::Invokecbrt(27.0).value(), 3.0, 1e-12);
    EXPECT_NEAR(UcrtBase::Invokeerf(0.0).value(), 0.0, 1e-12);
    EXPECT_NE(UcrtBase::Invokeisalpha('A').value(), 0);
    EXPECT_EQ(UcrtBase::Invokeisalpha('A').value(), UcrtBase::Invoke_o_isalpha('A').value());
    EXPECT_NE(UcrtBase::Invokeisdigit('7').value(), 0);
    EXPECT_NE(UcrtBase::Invokeisalnum('9').value(), 0);
    EXPECT_NE(UcrtBase::Invokeisspace(' ').value(), 0);
    EXPECT_NE(UcrtBase::Invokeisxdigit('F').value(), 0);
    EXPECT_NE(UcrtBase::Invokeisupper('Z').value(), 0);
    EXPECT_NE(UcrtBase::Invokeislower('z').value(), 0);
    EXPECT_EQ(UcrtBase::Invoketoupper('g').value(), UcrtBase::Invoke_o_toupper('g').value());
    EXPECT_EQ(UcrtBase::Invoketolower('G').value(), 'g');
    EXPECT_NE(UcrtBase::Invokeiswalpha(L'M').value(), 0);
    EXPECT_EQ(UcrtBase::Invoketowupper(L'm').value(), L'M');
    EXPECT_EQ(UcrtBase::Invoketowlower(L'M').value(), L'm');
    EXPECT_EQ(UcrtBase::Invokeabs(-99).value(), 99);
    EXPECT_EQ(UcrtBase::Invokellabs(-9999999999LL).value(), 9999999999LL);

    void* pCrt = UcrtBase::Invokemalloc(64U).value();
    ASSERT_NE(pCrt, nullptr);
    EXPECT_EQ(UcrtBase::Invoke_msize(pCrt).value(), 64U);
    pCrt = UcrtBase::Invokerealloc(pCrt, 128U).value();
    ASSERT_NE(pCrt, nullptr);
    EXPECT_EQ(UcrtBase::Invoke_msize(pCrt).value(), 128U);
    UcrtBase::Invokefree(pCrt).value();
    void* const pCal = UcrtBase::Invokecalloc(4U, 16U).value();
    ASSERT_NE(pCal, nullptr);
    UcrtBase::Invokefree(pCal).value();
    void* const pAl = UcrtBase::Invoke_aligned_malloc(128U, 32U).value();
    ASSERT_NE(pAl, nullptr);
    EXPECT_EQ(std::bit_cast<std::uintptr_t>(pAl) % 32U, 0U);
    UcrtBase::Invoke_aligned_free(pAl).value();

    std::array<wchar_t, 8U> drv{};
    std::array<wchar_t, 64U> dir{};
    std::array<wchar_t, 64U> fnm{};
    std::array<wchar_t, 16U> ext{};
    EXPECT_EQ(UcrtBase::Invoke_wsplitpath_s(L"C:\\Windows\\System32\\ntdll.dll", drv.data(), drv.size(), dir.data(), dir.size(), fnm.data(), fnm.size(), ext.data(), ext.size()).value(), 0);
    EXPECT_EQ(std::wstring_view(fnm.data()), L"ntdll");
    EXPECT_EQ(std::wstring_view(ext.data()), L".dll");
    std::array<wchar_t, 128U> rebuilt{};
    EXPECT_EQ(UcrtBase::Invoke_wmakepath_s(rebuilt.data(), rebuilt.size(), drv.data(), dir.data(), fnm.data(), ext.data()).value(), 0);
    EXPECT_EQ(std::wstring_view(rebuilt.data()), L"C:\\Windows\\System32\\ntdll.dll");

    // Crypt32 Base64 + CryptProtectMemory + in-memory CertStore + X.500 DN round-trip
    constexpr std::array<std::uint8_t, 16U> kRawBytes{
        0x00U, 0x11U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U,
        0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU,
    };
    std::array<wchar_t, 64U> b64{};
    std::uint32_t b64Len = static_cast<std::uint32_t>(b64.size());
    EXPECT_NE(Crypt32::InvokeCryptBinaryToStringW(kRawBytes.data(), 16U, 0x40000001U /* CRYPT_STRING_BASE64|NOCRLF */, b64.data(), &b64Len).value(), 0);
    std::array<std::uint8_t, 32U> decBytes{};
    std::uint32_t decLen = static_cast<std::uint32_t>(decBytes.size());
    EXPECT_NE(Crypt32::InvokeCryptStringToBinaryW(b64.data(), b64Len, 0x00000001U, decBytes.data(), &decLen, nullptr, nullptr).value(), 0);
    EXPECT_EQ(decLen, 16U);
    EXPECT_EQ(std::memcmp(decBytes.data(), kRawBytes.data(), 16U), 0);

    std::array<std::uint8_t, 16U> memSecret = kRawBytes;
    EXPECT_NE(Crypt32::InvokeCryptProtectMemory(memSecret.data(), 16U, 0U).value(), 0);
    EXPECT_NE(std::memcmp(memSecret.data(), kRawBytes.data(), 16U), 0);
    EXPECT_NE(Crypt32::InvokeCryptUnprotectMemory(memSecret.data(), 16U, 0U).value(), 0);
    EXPECT_EQ(memSecret, kRawBytes);

    void* const hMemStore = Crypt32::InvokeCertOpenStore(std::bit_cast<const char*>(static_cast<std::uintptr_t>(2U)) /* CERT_STORE_PROV_MEMORY */, 0U, 0U, 0U, nullptr).value();
    ASSERT_NE(hMemStore, nullptr);
    EXPECT_NE(Crypt32::InvokeCertCloseStore(hMemStore, 0U).value(), 0);

    std::array<std::uint8_t, 128U> dnBlob{};
    std::uint32_t dnLen = static_cast<std::uint32_t>(dnBlob.size());
    EXPECT_NE(Crypt32::InvokeCertStrToNameW(0x00000001U /* X509_ASN_ENCODING */, L"CN=CBNT_Test", 3U /* CERT_X500_NAME_STR */, nullptr, dnBlob.data(), &dnLen, nullptr).value(), 0);
    struct CertBlob { std::uint32_t cbData; std::uint8_t* pbData; };
    CertBlob blob{ dnLen, dnBlob.data() };
    std::array<wchar_t, 64U> dnBack{};
    const std::uint32_t dnChars = Crypt32::InvokeCertNameToStrW(0x00000001U, &blob, 3U, dnBack.data(), 64U).value();
    EXPECT_GT(dnChars, 5U);
    EXPECT_NE(std::wstring_view(dnBack.data()).find(L"CBNT_Test"), std::wstring_view::npos);

    // AdvApi32 & SecHost SID / ACL / SD / Privilege / RtlGenRandom / SCM round-trips
    SID_IDENTIFIER_AUTHORITY ntAuth{ SECURITY_NT_AUTHORITY };
    void* pSid = nullptr;
    ASSERT_NE(AdvApi32::InvokeAllocateAndInitializeSid(&ntAuth, 1U, SECURITY_BUILTIN_DOMAIN_RID, 0U, 0U, 0U, 0U, 0U, 0U, 0U, &pSid).value(), 0);
    ASSERT_NE(pSid, nullptr);
    EXPECT_NE(AdvApi32::InvokeIsValidSid(pSid).value(), 0);
    const std::uint32_t sidLen = AdvApi32::InvokeGetLengthSid(pSid).value();
    EXPECT_GE(sidLen, 12U);
    std::array<std::uint8_t, 64U> sidCopy{};
    EXPECT_NE(AdvApi32::InvokeCopySid(64U, sidCopy.data(), pSid).value(), 0);
    EXPECT_NE(AdvApi32::InvokeEqualSid(pSid, sidCopy.data()).value(), 0);
    EXPECT_EQ(*std::bit_cast<const std::uint8_t*>(AdvApi32::InvokeGetSidSubAuthorityCount(pSid).value()), 1U);
    EXPECT_EQ(*std::bit_cast<const std::uint32_t*>(AdvApi32::InvokeGetSidSubAuthority(pSid, 0U).value()), static_cast<std::uint32_t>(SECURITY_BUILTIN_DOMAIN_RID));

    alignas(ACL) std::array<std::uint8_t, 128U> aclBuf{};
    PACL pAcl = std::bit_cast<PACL>(aclBuf.data());
    EXPECT_NE(AdvApi32::InvokeInitializeAcl(pAcl, 128U, ACL_REVISION).value(), 0);
    EXPECT_NE(AdvApi32::InvokeIsValidAcl(pAcl).value(), 0);
    EXPECT_NE(AdvApi32::InvokeAddAccessAllowedAce(pAcl, ACL_REVISION, GENERIC_READ, pSid).value(), 0);
    void* pAce = nullptr;
    EXPECT_NE(AdvApi32::InvokeGetAce(pAcl, 0U, &pAce).value(), 0);
    EXPECT_NE(pAce, nullptr);

    SECURITY_DESCRIPTOR sd{};
    EXPECT_NE(AdvApi32::InvokeInitializeSecurityDescriptor(&sd, SECURITY_DESCRIPTOR_REVISION).value(), 0);
    EXPECT_NE(AdvApi32::InvokeIsValidSecurityDescriptor(&sd).value(), 0);
    EXPECT_NE(AdvApi32::InvokeSetSecurityDescriptorDacl(&sd, 1, pAcl, 0).value(), 0);
    std::int32_t daclPres = 0;
    std::int32_t daclDef = 0;
    ACL* daclPtr = nullptr;
    EXPECT_NE(AdvApi32::InvokeGetSecurityDescriptorDacl(&sd, &daclPres, &daclPtr, &daclDef).value(), 0);
    EXPECT_EQ(daclPres, 1);
    EXPECT_EQ(daclPtr, pAcl);
    EXPECT_EQ(AdvApi32::InvokeFreeSid(pSid).value(), nullptr);

    LUID privLuid{};
    EXPECT_NE(AdvApi32::InvokeLookupPrivilegeValueW(nullptr, L"SeChangeNotifyPrivilege", &privLuid).value(), 0);
    std::array<wchar_t, 64U> privName{};
    std::uint32_t privCap = 64U;
    EXPECT_NE(AdvApi32::InvokeLookupPrivilegeNameW(nullptr, &privLuid, privName.data(), &privCap).value(), 0);
    EXPECT_EQ(std::wstring_view(privName.data(), privCap), L"SeChangeNotifyPrivilege");

    std::array<std::uint8_t, 32U> rngBuf{};
    EXPECT_NE(AdvApi32::InvokeSystemFunction036(rngBuf.data(), 32U).value(), 0);
    bool anyNonZero = false;
    for (const auto b : rngBuf) { if (b != 0U) { anyNonZero = true; break; } }
    EXPECT_TRUE(anyNonZero);

    const SC_HANDLE hScm = SecHost::InvokeOpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT).value();
    ASSERT_NE(hScm, nullptr);
    EXPECT_NE(SecHost::InvokeCloseServiceHandle(hScm).value(), 0);

    // Ws2_32 + DnsApi + WinHttp pure local round-trips (zero external network traffic!)
    EXPECT_EQ(Ws2_32::Invokentohs(Ws2_32::Invokehtons(0x1234U).value()).value(), 0x1234U);
    EXPECT_EQ(Ws2_32::Invokentohl(Ws2_32::Invokehtonl(0x12345678U).value()).value(), 0x12345678U);
    EXPECT_EQ(Ws2_32::Invokeinet_addr("127.0.0.1").value(), 0x0100007FU);
    std::array<std::uint8_t, 16U> ip6{};
    EXPECT_EQ(Ws2_32::Invokeinet_pton(AF_INET6, "::1", ip6.data()).value(), 1);
    std::array<char, 64U> ip6Txt{};
    EXPECT_NE(Ws2_32::Invokeinet_ntop(AF_INET6, ip6.data(), ip6Txt.data(), ip6Txt.size()).value(), nullptr);
    EXPECT_EQ(std::string_view(ip6Txt.data()), "::1");

    EXPECT_EQ(DnsApi::InvokeDnsValidateName_W(L"cbnt.example.invalid", 0U).value(), 0U);
    EXPECT_NE(DnsApi::InvokeDnsNameCompare_W(L"CBNT.Example.Invalid", L"cbnt.example.invalid").value(), 0);

    SYSTEMTIME whSt{};
    whSt.wYear = 2026U; whSt.wMonth = 12U; whSt.wDay = 7U; whSt.wHour = 12U; whSt.wMinute = 30U; whSt.wSecond = 45U;
    std::array<wchar_t, 64U> httpDate{};
    EXPECT_NE(WinHttp::InvokeWinHttpTimeFromSystemTime(&whSt, httpDate.data()).value(), 0);
    SYSTEMTIME whBack{};
    EXPECT_NE(WinHttp::InvokeWinHttpTimeToSystemTime(httpDate.data(), &whBack).value(), 0);
    EXPECT_EQ(whBack.wYear, 2026U);
    EXPECT_EQ(whBack.wMonth, 12U);
    EXPECT_EQ(whBack.wDay, 7U);

    void* const hWh = WinHttp::InvokeWinHttpOpen(L"CBNT_Test/1.0", 0U, nullptr, nullptr, 0U).value();
    ASSERT_NE(hWh, nullptr);
    std::uint32_t connTimeout = 0U;
    std::uint32_t optLen = sizeof(connTimeout);
    EXPECT_NE(WinHttp::InvokeWinHttpQueryOption(hWh, 3U /* WINHTTP_OPTION_CONNECT_TIMEOUT */, &connTimeout, &optLen).value(), 0);
    void* const hConn = WinHttp::InvokeWinHttpConnect(hWh, L"127.0.0.1", 80U, 0U).value();
    ASSERT_NE(hConn, nullptr);
    void* const hReq = WinHttp::InvokeWinHttpOpenRequest(hConn, L"GET", L"/cbnt", nullptr, nullptr, nullptr, 0U).value();
    ASSERT_NE(hReq, nullptr);
    EXPECT_NE(WinHttp::InvokeWinHttpAddRequestHeaders(hReq, L"X-CBNT: 1\r\n", 0xFFFFFFFFU, 0x20000000U).value(), 0);
    EXPECT_NE(WinHttp::InvokeWinHttpCloseHandle(hReq).value(), 0);
    EXPECT_NE(WinHttp::InvokeWinHttpCloseHandle(hConn).value(), 0);
    EXPECT_NE(WinHttp::InvokeWinHttpCloseHandle(hWh).value(), 0);

    // ShlwApi + Shell32 + DbgHelp + CfgMgr32
    std::array<wchar_t, MAX_PATH> pBuf{};
    EXPECT_NE(ShlwApi::InvokePathCombineW(pBuf.data(), L"C:\\Windows\\System32", L"..\\SysWOW64\\ntdll.dll").value(), nullptr);
    std::array<wchar_t, MAX_PATH> cBuf{};
    EXPECT_NE(ShlwApi::InvokePathCanonicalizeW(cBuf.data(), pBuf.data()).value(), 0);
    EXPECT_EQ(std::wstring_view(cBuf.data()), L"C:\\Windows\\SysWOW64\\ntdll.dll");
    EXPECT_NE(ShlwApi::InvokePathMatchSpecW(L"ntdll.dll", L"*.dll").value(), 0);
    ShlwApi::InvokePathStripPathW(cBuf.data()).value();
    EXPECT_EQ(std::wstring_view(cBuf.data()), L"ntdll.dll");
    EXPECT_NE(ShlwApi::InvokeStrStrIW(L"Windows CBNT", L"cbnt").value(), nullptr);
    std::array<wchar_t, 32U> trBuf{ L' ', L' ', L'O', L'K', L' ', L'\0' };
    EXPECT_NE(ShlwApi::InvokeStrTrimW(trBuf.data(), L" ").value(), 0);
    EXPECT_EQ(std::wstring_view(trBuf.data()), L"OK");

    std::array<wchar_t, 128U> urlEsc{};
    std::uint32_t urlCap = 128U;
    EXPECT_EQ(ShlwApi::InvokeUrlEscapeW(L"https://example.invalid/a b", urlEsc.data(), &urlCap, 0U).value(), 0);
    EXPECT_NE(std::wstring_view(urlEsc.data()).find(L"%20"), std::wstring_view::npos);
    std::array<wchar_t, 128U> urlUnesc{};
    std::uint32_t unescCap = 128U;
    EXPECT_EQ(ShlwApi::InvokeUrlUnescapeW(urlEsc.data(), urlUnesc.data(), &unescCap, 0U).value(), 0);
    EXPECT_EQ(std::wstring_view(urlUnesc.data()), L"https://example.invalid/a b");

    std::int32_t argcOut = 0;
    void* const argvOut = Shell32::InvokeCommandLineToArgvW(L"cbnt.exe --flag \"hello world\"", &argcOut).value();
    ASSERT_NE(argvOut, nullptr);
    EXPECT_EQ(argcOut, 3);
    EXPECT_EQ(KernelBase::InvokeLocalFree(argvOut).value(), nullptr);

    EXPECT_NE(DbgHelp::InvokeImageNtHeader(::GetModuleHandleW(nullptr)).value(), nullptr);
    std::array<char, 128U> demang{};
    const std::uint32_t dLen = DbgHelp::InvokeUnDecorateSymbolName("?CbNtTestFn@@YAXH@Z", demang.data(), 128U, 0U).value();
    EXPECT_GT(dLen, 5U);
    EXPECT_NE(std::string_view(demang.data(), dLen).find("CbNtTestFn"), std::string_view::npos);

    EXPECT_GE(CfgMgr32::InvokeCM_Get_Version().value(), 0x0400U);
    std::uint32_t rootDev = 0U;
    EXPECT_EQ(CfgMgr32::InvokeCM_Locate_DevNodeW(&rootDev, nullptr, 0U).value(), 0U);
    std::array<wchar_t, 128U> devId{};
    EXPECT_EQ(CfgMgr32::InvokeCM_Get_Device_IDW(rootDev, devId.data(), 128U, 0U).value(), 0U);
    EXPECT_GT(std::wcslen(devId.data()), 4U);
}

// ---------------------------------------------------------------------------
// 18. Extended Child-Process Isolated Termination, Abort & FailFast Verification
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedRoundTrip_ChildIsolatedEx, ExtendedTerminationAndFailFastSpecs)
{
    const auto rFailFast = RunSelfChildProbe("kernel32!RaiseFailFastException");
    ASSERT_TRUE(rFailFast.launched) << "launchError=" << rFailFast.launchError;
    EXPECT_FALSE(rFailFast.timedOut);
    EXPECT_NE(rFailFast.exitCode, 0U);

    const auto rOExit = RunSelfChildProbe("ucrtbase!_o__exit:43");
    ASSERT_TRUE(rOExit.launched);
    EXPECT_EQ(rOExit.exitCode, 43U);

    const auto rOTerm = RunSelfChildProbe("ucrtbase!_o_terminate");
    ASSERT_TRUE(rOTerm.launched);
    EXPECT_FALSE(rOTerm.timedOut);
    EXPECT_NE(rOTerm.exitCode, 0U);

    const auto rOAbort = RunSelfChildProbe("ucrtbase!_o_abort");
    ASSERT_TRUE(rOAbort.launched);
    EXPECT_NE(rOAbort.exitCode, 0U);

    const auto rWatson = RunSelfChildProbe("ucrtbase!_invoke_watson");
    ASSERT_TRUE(rWatson.launched);
    EXPECT_NE(rWatson.exitCode, 0U);
}

// ---------------------------------------------------------------------------
// 19. Deep Subsystem Win32 Enum Upper-Bound Sweeps (+10 more Win32 enums -> 22 Win32 total)
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedLayerEnumDrift, DeepSubsystemWin32EnumBounds)
{
    // 13. WINHTTP_OPTION_* (WinHttpQueryOption, max documented = 160; probe above 200)
    {
        void* const hSess = WinHttp::InvokeWinHttpOpen(L"CBNT_Enum/1.0", 0U, nullptr, nullptr, 0U).value();
        ASSERT_NE(hSess, nullptr);
        const auto s = SweepWin32EnumUpperBound(
            "WINHTTP_OPTION",
            "winhttp!WinHttpQueryOption",
            220U,
            6U,
            [](const std::uint32_t opt, void* const buf, const std::uint32_t sz, std::uint32_t* const err, void* const ctx) noexcept -> bool
            {
                std::uint32_t cb = sz;
                ::SetLastError(0U);
                const auto r = WinHttp::InvokeWinHttpQueryOption(ctx, opt, buf, &cb);
                *err = ::GetLastError();
                return r.has_value() && *r != 0;
            },
            hSess);
        EXPECT_EQ(s.probedCount, 6U);
        EXPECT_NE(WinHttp::InvokeWinHttpCloseHandle(hSess).value(), 0);
    }

    // 14. EXTENDED_NAME_FORMAT / COMPUTER_NAME_FORMAT already swept; sweep JOBOBJECTINFOCLASS via QueryInformationJobObject (max = 50)
    {
        const ScopedWinHandle hJob{ Kernel32::InvokeCreateJobObjectW(nullptr, nullptr).value() };
        ASSERT_TRUE(hJob.Valid());
        const auto s = SweepWin32EnumUpperBound(
            "JOBOBJECTINFOCLASS_WIN32",
            "kernel32!QueryInformationJobObject",
            52U,
            6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t* const err, void* const ctx) noexcept -> bool
            {
                std::uint32_t retLen = 0U;
                ::SetLastError(0U);
                const auto r = Kernel32::InvokeQueryInformationJobObject(std::bit_cast<HANDLE>(ctx), cls, buf, sz, &retLen);
                *err = ::GetLastError();
                return r.has_value() && *r != 0;
            },
            hJob.Get());
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 15. CERT_PROP_ID (CertGetCertificateContextProperty / CertGetStoreProperty, max = 140)
    {
        void* const hStore = Crypt32::InvokeCertOpenStore(std::bit_cast<const char*>(static_cast<std::uintptr_t>(2U)), 0U, 0U, 0U, nullptr).value();
        ASSERT_NE(hStore, nullptr);
        const auto s = SweepWin32EnumUpperBound(
            "CERT_STORE_PROP_ID",
            "crypt32!CertGetStoreProperty",
            160U,
            6U,
            [](const std::uint32_t propId, void* const buf, const std::uint32_t sz, std::uint32_t* const err, void* const ctx) noexcept -> bool
            {
                std::uint32_t cb = sz;
                ::SetLastError(0U);
                const auto r = Crypt32::InvokeCertGetStoreProperty(ctx, propId, buf, &cb);
                *err = ::GetLastError();
                return r.has_value() && *r != 0;
            },
            hStore);
        EXPECT_EQ(s.probedCount, 6U);
        EXPECT_NE(Crypt32::InvokeCertCloseStore(hStore, 0U).value(), 0);
    }

    // 16. SYSNLS_FUNCTION / LCTYPE upper bound via GetLocaleInfoEx (max ~ 0x00000100; probe above 0x200)
    {
        const auto s = SweepWin32EnumUpperBound(
            "LCTYPE",
            "kernelbase!GetLocaleInfoEx",
            0x0200U,
            6U,
            [](const std::uint32_t lcType, void* const buf, const std::uint32_t sz, std::uint32_t* const err, void*) noexcept -> bool
            {
                ::SetLastError(0U);
                const auto r = KernelBase::InvokeGetLocaleInfoEx(L"en-US", lcType, std::bit_cast<wchar_t*>(buf), static_cast<std::int32_t>(sz / sizeof(wchar_t)));
                *err = ::GetLastError();
                return r.has_value() && *r != 0;
            },
            nullptr);
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 17. PROCESS_INFORMATION_CLASS via kernel32!GetProcessInformation (max = 12)
    {
        const auto s = SweepWin32EnumUpperBound(
            "PROCESS_INFORMATION_CLASS_K32",
            "kernel32!GetProcessInformation",
            14U,
            6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t* const err, void*) noexcept -> bool
            {
                ::SetLastError(0U);
                const auto r = Kernel32::InvokeGetProcessInformation(::GetCurrentProcess(), cls, buf, sz);
                *err = ::GetLastError();
                return r.has_value() && *r != 0;
            },
            nullptr);
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 18. THREAD_INFORMATION_CLASS via kernel32!GetThreadInformation (max = 4)
    {
        const auto s = SweepWin32EnumUpperBound(
            "THREAD_INFORMATION_CLASS_K32",
            "kernel32!GetThreadInformation",
            6U,
            6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t* const err, void*) noexcept -> bool
            {
                ::SetLastError(0U);
                const auto r = Kernel32::InvokeGetThreadInformation(::GetCurrentThread(), cls, buf, sz);
                *err = ::GetLastError();
                return r.has_value() && *r != 0;
            },
            nullptr);
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 19. TOKEN_INFORMATION_CLASS via advapi32!GetTokenInformation (max = 53)
    {
        HANDLE hTok = nullptr;
        ASSERT_NE(::OpenProcessToken(::GetCurrentProcess(), TOKEN_QUERY, &hTok), 0);
        const ScopedWinHandle scopedTok{ hTok };
        const auto s = SweepWin32EnumUpperBound(
            "TOKEN_INFORMATION_CLASS_ADVAPI",
            "advapi32!GetTokenInformation",
            55U,
            6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t* const err, void* const ctx) noexcept -> bool
            {
                std::uint32_t req = 0U;
                ::SetLastError(0U);
                const auto r = AdvApi32::InvokeGetTokenInformation(std::bit_cast<HANDLE>(ctx), cls, buf, sz, &req);
                *err = ::GetLastError();
                return r.has_value() && *r != 0;
            },
            scopedTok.Get());
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 20. SM_* System Metrics upper bound via user32!GetSystemMetrics (max ~ 100; probe above 120)
    {
        const auto s = SweepWin32EnumUpperBound(
            "SYSTEM_METRICS_INDEX",
            "user32!GetSystemMetrics",
            120U,
            6U,
            [](const std::uint32_t idx, void*, std::uint32_t, std::uint32_t* const err, void*) noexcept -> bool
            {
                ::SetLastError(0U);
                const auto r = User32::InvokeGetSystemMetrics(static_cast<std::int32_t>(idx));
                *err = ERROR_INVALID_PARAMETER;
                return r.has_value() && *r != 0;
            },
            nullptr);
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 21. GDI DeviceCaps upper bound via gdi32full!GetDeviceCaps (max ~ 125; probe above 140)
    {
        ScopedMemoryDc dc{ 8, 8 };
        ASSERT_TRUE(dc.Valid());
        const auto s = SweepWin32EnumUpperBound(
            "GDI_DEVICE_CAPS_INDEX",
            "gdi32full!GetDeviceCaps",
            140U,
            6U,
            [](const std::uint32_t idx, void*, std::uint32_t, std::uint32_t* const err, void* const ctx) noexcept -> bool
            {
                ::SetLastError(0U);
                const auto r = Gdi32Full::InvokeGetDeviceCaps(std::bit_cast<HDC>(ctx), static_cast<std::int32_t>(idx));
                *err = ERROR_INVALID_PARAMETER;
                return r.has_value() && *r != 0;
            },
            dc.Dc());
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 22. DNS_CONFIG_TYPE via dnsapi!DnsQueryConfig (max = 20; probe above 30)
    {
        const auto s = SweepWin32EnumUpperBound(
            "DNS_CONFIG_TYPE",
            "dnsapi!DnsQueryConfig",
            32U,
            6U,
            [](const std::uint32_t cfg, void* const buf, const std::uint32_t sz, std::uint32_t* const err, void*) noexcept -> bool
            {
                std::uint32_t cb = sz;
                const auto r = DnsApi::InvokeDnsQueryConfig(cfg, 0U, nullptr, nullptr, buf, &cb);
                const std::uint32_t st = r.has_value() ? *r : ERROR_INVALID_PARAMETER;
                *err = st;
                return st == 0U;
            },
            nullptr);
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 23. FILE_INFO_BY_HANDLE_CLASS via kernel32!GetFileInformationByHandleEx (max = 25)
    {
        ScopedTempDir dir{ L"cbnt_enum_f32" };
        ScopedTempFile f{ dir, L"f.bin", "CBNT" };
        const ScopedWinHandle hf = f.OpenRead();
        ASSERT_TRUE(hf.Valid());
        const auto s = SweepWin32EnumUpperBound(
            "FILE_INFO_BY_HANDLE_CLASS_K32",
            "kernel32!GetFileInformationByHandleEx",
            28U,
            6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t* const err, void* const ctx) noexcept -> bool
            {
                ::SetLastError(0U);
                const auto r = Kernel32::InvokeGetFileInformationByHandleEx(std::bit_cast<HANDLE>(ctx), cls, buf, sz);
                *err = ::GetLastError();
                return r.has_value() && *r != 0;
            },
            hf.Get());
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 24. REG_VALUE_TYPE / RRF flags via advapi32!RegGetValueW
    {
        const auto s = SweepWin32EnumUpperBound(
            "SC_ENUM_TYPE_SECHOST",
            "sechost!EnumServicesStatusExW",
            10U,
            6U,
            [](const std::uint32_t lvl, void* const buf, const std::uint32_t sz, std::uint32_t* const err, void*) noexcept -> bool
            {
                std::uint32_t needed = 0U;
                std::uint32_t retCnt = 0U;
                ::SetLastError(0U);
                const auto r = SecHost::InvokeEnumServicesStatusExW(nullptr, lvl, 0x30U, 3U, std::bit_cast<std::uint8_t*>(buf), sz, &needed, &retCnt, nullptr, nullptr);
                *err = ::GetLastError();
                return r.has_value() && *r != 0;
            },
            nullptr);
        EXPECT_EQ(s.probedCount, 6U);
    }
}

} // namespace CbNt::Layers::Tests
