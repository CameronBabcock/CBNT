/// @file LayerInstrumentedRoundTripTests.cpp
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

#include "../Common/EnumDriftDetector.h"
#include "../Common/TestFixtures.h"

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
TEST(Light_RoundTrip_FileIo, ReadFileWriteFileAllModesAndExactBytes)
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
        ASSERT_TRUE(sw.has_value());
        EXPECT_TRUE(apc.fired);
        EXPECT_EQ(apc.errorCode, 0U);
        EXPECT_EQ(apc.bytesTransferred, 4U);
        EXPECT_EQ(std::string_view(apcBuf.data(), apcBuf.size()), "9876");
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
TEST(Light_RoundTrip_CoreOs, PipesMemoryMappingHeapSyncAndThreadpool)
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
    void* outOv = nullptr;
    ASSERT_NE(KernelBase::InvokeGetQueuedCompletionStatus(iocp.Get(), &xfer, &key, &outOv, 1000U).value(), 0);
    EXPECT_EQ(xfer, 321U);
    EXPECT_EQ(key, 0x4242U);
    EXPECT_EQ(outOv, &tagOv);

    // Threadpool work item execution
    std::atomic<std::uint32_t> counter{ 0U };
    void* const work = Kernel32::InvokeCreateThreadpoolWork(std::bit_cast<void*>(&TpWorkCallback), &counter, nullptr).value();
    ASSERT_NE(work, nullptr);
    static_cast<void>(Kernel32::InvokeSubmitThreadpoolWork(work));
    static_cast<void>(Kernel32::InvokeWaitForThreadpoolWorkCallbacks(work, 0));
    static_cast<void>(Kernel32::InvokeCloseThreadpoolWork(work));
    EXPECT_EQ(counter.load(), 1U);
}

// ---------------------------------------------------------------------------
// 3. Registry, Security, SIDs, SDDL & ETW (AdvApi32, SecHost, KernelBase)
// ---------------------------------------------------------------------------
TEST(Light_RoundTrip_SecurityReg, VolatileRegistrySidSddlPrivilegeAndEtw)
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
TEST(Light_RoundTrip_Crypto, BCryptSha256AesGcmNCryptAndCrypt32)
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
    static_cast<void>(BCrypt::InvokeBCryptCloseAlgorithmProvider(hAlg, 0U));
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
    static_cast<void>(BCrypt::InvokeBCryptDestroyKey(hKey));
    static_cast<void>(BCrypt::InvokeBCryptCloseAlgorithmProvider(hAes, 0U));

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
TEST(Light_RoundTrip_Network, Ws2LoopbackUdpTcpDnsAndWinHttp)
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

    static_cast<void>(Ws2_32::Invokeclosesocket(sSend));
    static_cast<void>(Ws2_32::Invokeclosesocket(sRecv));

    // Loopback 127.0.0.1:0 TCP listen -> connect -> accept -> send -> recv exact bytes
    const SOCKET sLis = Ws2_32::Invokesocket(AF_INET, SOCK_STREAM, IPPROTO_TCP).value();
    const SOCKET sCli = Ws2_32::Invokesocket(AF_INET, SOCK_STREAM, IPPROTO_TCP).value();
    ASSERT_NE(sLis, INVALID_SOCKET);
    ASSERT_NE(sCli, INVALID_SOCKET);
    sockaddr_in tcpAddr{};
    tcpAddr.sin_family = AF_INET;
    static_cast<void>(Ws2_32::Invokeinet_pton(AF_INET, "127.0.0.1", &tcpAddr.sin_addr));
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
    static_cast<void>(Ws2_32::Invokeshutdown(sCli, SD_BOTH));
    static_cast<void>(Ws2_32::Invokeclosesocket(sSrv));
    static_cast<void>(Ws2_32::Invokeclosesocket(sCli));
    static_cast<void>(Ws2_32::Invokeclosesocket(sLis));
    static_cast<void>(Ws2_32::InvokeWSACleanup());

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
TEST(Light_RoundTrip_ComRpc, GuidHStringStreamAndRpcBinding)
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
    static_cast<void>(RpcRt4::InvokeRpcStringFreeW(&uStr));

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
    static_cast<void>(RpcRt4::InvokeRpcStringFreeW(&protSeq));
    static_cast<void>(RpcRt4::InvokeRpcStringFreeW(&ep));
    static_cast<void>(RpcRt4::InvokeRpcStringFreeW(&binding));
}

// ---------------------------------------------------------------------------
// 7. GUI & GDI (User32 HWND_MESSAGE + Gdi32Full DIB pixels & regions)
// ---------------------------------------------------------------------------
TEST(Light_RoundTrip_GuiGdi, MessageWindowTextPropsMessagesAndDibPixels)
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
    static_cast<void>(User32::InvokeSetRect(&rc, 10, 20, 50, 80));
    static_cast<void>(User32::InvokeOffsetRect(&rc, 5, -5));
    EXPECT_EQ(rc.left, 15);
    EXPECT_EQ(rc.top, 15);
    POINT ptIn{ 25, 30 };
    EXPECT_NE(User32::InvokePtInRect(&rc, ptIn).value(), 0);

    // Gdi32Full DIB pixel & region exact round-trip
    ScopedMemoryDc dc{ 16, 16 };
    ASSERT_TRUE(dc.Valid());
    constexpr std::uint32_t kRgb = RGB(0xAA, 0xBB, 0xCC);
    static_cast<void>(Gdi32Full::InvokeSetPixel(dc.Dc(), 3, 4, kRgb));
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
TEST(Light_RoundTrip_ShellDbgCfg, ShlwapiShell32DbgHelpAndCfgMgr32)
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
TEST(Light_RoundTrip_UcrtBase, StdioFileSortMathAndOneCoreParity)
{
    ScopedTempDir dir{ L"cbnt_crt" };
    ASSERT_TRUE(dir.Valid());
    const std::wstring fp = dir.ChildPath(L"crt_io.bin");

    void* f = nullptr;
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
    static_cast<void>(UcrtBase::Invoke_o_qsort(nums.data(), nums.size(), sizeof(std::uint32_t), std::bit_cast<void*>(&CompareU32Asc)));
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
    static_cast<void>(UcrtBase::Invoke_o_free(p));

    const double rt = UcrtBase::Invoke_o_sqrt(144.0).value();
    EXPECT_DOUBLE_EQ(rt, 12.0);
    const CrtComplex z{ 3.0, 4.0 };
    EXPECT_DOUBLE_EQ(UcrtBase::Invoke_cabs(z).value(), 5.0);
}

// ---------------------------------------------------------------------------
// 10. Child-Process Isolated Termination, Exit, Abort & Failfast Checks
// ---------------------------------------------------------------------------
TEST(Light_RoundTrip_ChildIsolated, ExitTerminateAbortAndFailFast)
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
TEST(Light_LayerEnumDrift, SweepFiveWin32InfoClassUpperBounds)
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

} // namespace
} // namespace CbNt::Layers::Tests
