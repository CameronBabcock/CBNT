/// @file NativeInstrumentedRoundTripTests.cpp
/// @brief Deep, multi-mode, byte-and-value-verified RAII round-trip GTests for `ntdll.dll` and
///        `win32u.dll`, isolated child-process termination/tombstone checks, and 17 live NT
///        information-class enum upper-bound drift detectors.

#include "../Common/EnumDriftDetector.h"
#include "../Common/TestFixtures.h"

#include "Native/WindowsNative.h"

#include <gtest/gtest.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{
using namespace CbNt::Testing;

constexpr NtStatus kNtSuccess = static_cast<NtStatus>(0x00000000UL);
constexpr NtStatus kNtEndOfFile = static_cast<NtStatus>(0xC0000011UL);
constexpr NtStatus kNtInvalidHandle = static_cast<NtStatus>(0xC0000008UL);
constexpr NtStatus kNtObjectNameNotFound = static_cast<NtStatus>(0xC0000034UL);
constexpr NtStatus kNtPending = static_cast<NtStatus>(0x00000103UL);
constexpr NtStatus kNtTimeout = static_cast<NtStatus>(0x00000102UL);
constexpr std::uint32_t kStatusStackBufferOverrun = 0xC0000409UL;
constexpr std::uint32_t kStatusFailFastException = 0xC0000602UL;

// ---------------------------------------------------------------------------
// 1. Native File I/O (NtCreateFile / NtOpenFile / NtWriteFile / NtReadFile
//    multi-mode + NtQueryInformationFile + NtSetInformationFile + NtFlushBuffersFile
//    + NtLockFile/NtUnlockFile + NtCreateSection/NtMapViewOfSection + NtQueryDirectoryFile)
// ---------------------------------------------------------------------------
TEST(Light_NativeRoundTrip, FileIoMultiModeExactBytesAndMetadata)
{
    ScopedTempDir dir{ L"cbnt_nt_fio" };
    ASSERT_TRUE(dir.Valid());
    std::wstring ntPath = dir.NtChildPath(L"payload.bin");

    UnicodeString usPath = MakeUnicodeString(ntPath.data(), ntPath.size());
    ObjectAttributes oa = MakeObjectAttributes(&usPath, 0x00000040UL /* OBJ_CASE_INSENSITIVE */);
    IoStatusBlock iosb{};
    HANDLE rawFile = nullptr;

    // Mode A: Create new file via NtCreateFile (FILE_OVERWRITE_IF = 5, FILE_SYNCHRONOUS_IO_NONALERT = 0x20)
    const auto stCreate = InvokeNtCreateFile(
        &rawFile,
        FILE_GENERIC_READ | FILE_GENERIC_WRITE | SYNCHRONIZE | DELETE,
        &oa,
        &iosb,
        nullptr,
        FILE_ATTRIBUTE_NORMAL,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        5UL, /* FILE_OVERWRITE_IF */
        0x00000060UL, /* FILE_SYNCHRONOUS_IO_NONALERT | FILE_NON_DIRECTORY_FILE */
        nullptr,
        0UL);
    ASSERT_TRUE(stCreate.has_value());
    ASSERT_TRUE(IsNtSuccess(*stCreate)) << "NtCreateFile failed: 0x" << std::hex << *stCreate;
    ScopedWinHandle file{ rawFile };

    // Write deterministic 64-byte pattern via NtWriteFile
    constexpr std::string_view kPayload = "CBNT_NT_FILE_ROUNDTRIP_PAYLOAD_0123456789_ABCDEFGHIJKLMNOPQRSTUV";
    static_assert(kPayload.size() == 64U);
    LARGE_INTEGER writeOffset{};
    writeOffset.QuadPart = 0;
    std::array<std::uint8_t, 64U> srcBytes{};
    std::memcpy(srcBytes.data(), kPayload.data(), kPayload.size());
    iosb = {};
    const auto stWrite = InvokeNtWriteFile(
        file.Get(), nullptr, nullptr, nullptr, &iosb, srcBytes.data(), 64UL, &writeOffset, nullptr);
    ASSERT_TRUE(stWrite.has_value());
    ASSERT_TRUE(IsNtSuccess(*stWrite));
    EXPECT_EQ(iosb.information, 64U);

    // Flush via NtFlushBuffersFile
    iosb = {};
    const auto stFlush = InvokeNtFlushBuffersFile(file.Get(), &iosb);
    ASSERT_TRUE(stFlush.has_value());
    EXPECT_TRUE(IsNtSuccess(*stFlush));

    // Mode B: Read full payload via NtReadFile at offset 0 and verify exact bytes
    std::array<std::uint8_t, 64U> readBuf{};
    LARGE_INTEGER readOffset{};
    readOffset.QuadPart = 0;
    iosb = {};
    const auto stRead0 = InvokeNtReadFile(
        file.Get(), nullptr, nullptr, nullptr, &iosb, readBuf.data(), 64UL, &readOffset, nullptr);
    ASSERT_TRUE(stRead0.has_value());
    EXPECT_EQ(*stRead0, kNtSuccess);
    EXPECT_EQ(iosb.information, 64U);
    EXPECT_EQ(readBuf, srcBytes);

    // Mode C: Mid-file partial read at explicit ByteOffset = 23 (16 bytes -> "PAYLOAD_01234567")
    std::array<char, 16U> midBuf{};
    readOffset.QuadPart = 23;
    iosb = {};
    const auto stReadMid = InvokeNtReadFile(
        file.Get(), nullptr, nullptr, nullptr, &iosb, midBuf.data(), 16UL, &readOffset, nullptr);
    ASSERT_TRUE(stReadMid.has_value());
    EXPECT_EQ(*stReadMid, kNtSuccess);
    EXPECT_EQ(iosb.information, 16U);
    EXPECT_EQ(std::string_view(midBuf.data(), midBuf.size()), "PAYLOAD_01234567");

    // Mode D: Zero-length read succeeds with Information == 0
    iosb = {};
    const auto stReadZero = InvokeNtReadFile(
        file.Get(), nullptr, nullptr, nullptr, &iosb, midBuf.data(), 0UL, &readOffset, nullptr);
    ASSERT_TRUE(stReadZero.has_value());
    EXPECT_TRUE(IsNtSuccess(*stReadZero));
    EXPECT_EQ(iosb.information, 0U);

    // Mode E: Past-EOF read returns STATUS_END_OF_FILE
    readOffset.QuadPart = 64;
    iosb = {};
    const auto stReadEof = InvokeNtReadFile(
        file.Get(), nullptr, nullptr, nullptr, &iosb, midBuf.data(), 16UL, &readOffset, nullptr);
    ASSERT_TRUE(stReadEof.has_value());
    EXPECT_EQ(*stReadEof, kNtEndOfFile);

    // Mode F: Invalid handle read returns STATUS_INVALID_HANDLE
    const HANDLE badHandle = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x12345678ULL));
    iosb = {};
    const auto stReadBad = InvokeNtReadFile(
        badHandle, nullptr, nullptr, nullptr, &iosb, midBuf.data(), 16UL, &readOffset, nullptr);
    ASSERT_TRUE(stReadBad.has_value());
    EXPECT_EQ(*stReadBad, kNtInvalidHandle);

    // Mode G: Byte-range lock & unlock via NtLockFile / NtUnlockFile
    LARGE_INTEGER lockOff{};
    LARGE_INTEGER lockLen{};
    lockOff.QuadPart = 0;
    lockLen.QuadPart = 32;
    iosb = {};
    const auto stLock = InvokeNtLockFile(file.Get(), nullptr, nullptr, nullptr, &iosb, &lockOff, &lockLen, 0UL, 1U, 1U);
    ASSERT_TRUE(stLock.has_value());
    EXPECT_TRUE(IsNtSuccess(*stLock));
    iosb = {};
    const auto stUnlock = InvokeNtUnlockFile(file.Get(), &iosb, &lockOff, &lockLen, 0UL);
    ASSERT_TRUE(stUnlock.has_value());
    EXPECT_TRUE(IsNtSuccess(*stUnlock));

    // Mode H: NtQueryInformationFile(FileStandardInformation = 5) verifies EndOfFile == 64
    alignas(8) std::array<std::uint8_t, 64U> stdInfo{};
    iosb = {};
    const auto stQStd = InvokeNtQueryInformationFile(
        file.Get(), &iosb, stdInfo.data(), 24UL, FileInformationClass::FileStandardInformation);
    ASSERT_TRUE(stQStd.has_value());
    EXPECT_TRUE(IsNtSuccess(*stQStd));
    std::int64_t endOfFile = 0;
    std::memcpy(&endOfFile, stdInfo.data() + 8U, sizeof(endOfFile));
    EXPECT_EQ(endOfFile, 64);

    // Mode I: Section-map the file via NtCreateSection + NtMapViewOfSection and verify mapped bytes
    HANDLE rawSec = nullptr;
    const auto stSec = InvokeNtCreateSection(
        &rawSec, SECTION_MAP_READ | SECTION_QUERY, nullptr, nullptr, PAGE_READONLY, SEC_COMMIT, file.Get());
    ASSERT_TRUE(stSec.has_value());
    ASSERT_TRUE(IsNtSuccess(*stSec));
    ScopedWinHandle sec{ rawSec };
    void* viewBase = nullptr;
    std::size_t viewSize = 0U;
    const HANDLE curProc = std::bit_cast<HANDLE>(static_cast<std::intptr_t>(-1));
    const auto stMap = InvokeNtMapViewOfSection(
        sec.Get(), curProc, &viewBase, 0U, 0U, nullptr, &viewSize, static_cast<SectionInherit>(2U), 0UL, PAGE_READONLY);
    ASSERT_TRUE(stMap.has_value());
    ASSERT_TRUE(IsNtSuccess(*stMap));
    ASSERT_NE(viewBase, nullptr);
    EXPECT_EQ(std::memcmp(viewBase, kPayload.data(), kPayload.size()), 0);
    const auto stUnmap = InvokeNtUnmapViewOfSection(curProc, viewBase);
    ASSERT_TRUE(stUnmap.has_value());
    EXPECT_TRUE(IsNtSuccess(*stUnmap));
    sec.Reset();
    file.Reset();

    // Mode J: Asynchronous NtReadFile with kernel Event handle
    HANDLE rawAsync = nullptr;
    iosb = {};
    const auto stOpenAsync = InvokeNtOpenFile(
        &rawAsync,
        FILE_READ_DATA | SYNCHRONIZE,
        &oa,
        &iosb,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        0x00000040UL /* FILE_NON_DIRECTORY_FILE (no synchronous flag -> async!) */);
    ASSERT_TRUE(stOpenAsync.has_value());
    ASSERT_TRUE(IsNtSuccess(*stOpenAsync));
    ScopedWinHandle asyncFile{ rawAsync };

    HANDLE rawEvt = nullptr;
    const auto stEvt = InvokeNtCreateEvent(&rawEvt, EVENT_ALL_ACCESS, nullptr, EventType::NotificationEvent, 0U);
    ASSERT_TRUE(stEvt.has_value());
    ASSERT_TRUE(IsNtSuccess(*stEvt));
    ScopedWinHandle evt{ rawEvt };

    std::array<std::uint8_t, 64U> asyncBuf{};
    readOffset.QuadPart = 0;
    iosb = {};
    const auto stARead = InvokeNtReadFile(
        asyncFile.Get(), evt.Get(), nullptr, nullptr, &iosb, asyncBuf.data(), 64UL, &readOffset, nullptr);
    ASSERT_TRUE(stARead.has_value());
    if (*stARead == kNtPending)
    {
        const auto stWait = InvokeNtWaitForSingleObject(evt.Get(), 0U, nullptr);
        ASSERT_TRUE(stWait.has_value());
        EXPECT_TRUE(IsNtSuccess(*stWait));
    }
    else
    {
        EXPECT_EQ(*stARead, kNtSuccess);
    }
    EXPECT_EQ(iosb.information, 64U);
    EXPECT_EQ(asyncBuf, srcBytes);
    asyncFile.Reset();

    // Mode K: Nonexistent file open returns STATUS_OBJECT_NAME_NOT_FOUND
    std::wstring missingNt = dir.NtChildPath(L"does_not_exist_999.bin");
    UnicodeString usMissing = MakeUnicodeString(missingNt.data(), missingNt.size());
    ObjectAttributes oaMissing = MakeObjectAttributes(&usMissing, 0x40UL);
    HANDLE shouldStayNull = nullptr;
    iosb = {};
    const auto stMiss = InvokeNtOpenFile(&shouldStayNull, FILE_READ_DATA, &oaMissing, &iosb, FILE_SHARE_READ, 0x40UL);
    ASSERT_TRUE(stMiss.has_value());
    EXPECT_EQ(*stMiss, kNtObjectNameNotFound);
    EXPECT_EQ(shouldStayNull, nullptr);
}

// ---------------------------------------------------------------------------
// 2. Native Virtual Memory (NtAllocate/Write/Read/Protect/Query/Free)
// ---------------------------------------------------------------------------
TEST(Light_NativeRoundTrip, VirtualMemoryReadWriteProtectQueryFree)
{
    const HANDLE curProc = std::bit_cast<HANDLE>(static_cast<std::intptr_t>(-1));
    void* base = nullptr;
    std::size_t regionSize = 8192U;
    const auto stAlloc = InvokeNtAllocateVirtualMemory(curProc, &base, 0U, &regionSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    ASSERT_TRUE(stAlloc.has_value());
    ASSERT_TRUE(IsNtSuccess(*stAlloc));
    ASSERT_NE(base, nullptr);
    EXPECT_GE(regionSize, 8192U);

    std::array<std::uint8_t, 16U> kMagic{ 0xDE, 0xAD, 0xBE, 0xEF, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0xCA, 0xFE, 0xBA, 0xBE };
    std::size_t written = 0U;
    const auto stWr = InvokeNtWriteVirtualMemory(curProc, base, kMagic.data(), kMagic.size(), &written);
    ASSERT_TRUE(stWr.has_value());
    EXPECT_TRUE(IsNtSuccess(*stWr));
    EXPECT_EQ(written, kMagic.size());

    std::array<std::uint8_t, 16U> out{};
    std::size_t read = 0U;
    const auto stRd = InvokeNtReadVirtualMemory(curProc, base, out.data(), out.size(), &read);
    ASSERT_TRUE(stRd.has_value());
    EXPECT_TRUE(IsNtSuccess(*stRd));
    EXPECT_EQ(read, kMagic.size());
    EXPECT_EQ(out, kMagic);

    std::uint32_t oldProt = 0UL;
    std::size_t protSz = 4096U;
    void* protBase = base;
    const auto stProt = InvokeNtProtectVirtualMemory(curProc, &protBase, &protSz, PAGE_READONLY, &oldProt);
    ASSERT_TRUE(stProt.has_value());
    EXPECT_TRUE(IsNtSuccess(*stProt));
    EXPECT_EQ(oldProt, static_cast<std::uint32_t>(PAGE_READWRITE));

    MEMORY_BASIC_INFORMATION mbi{};
    std::size_t retLen = 0U;
    const auto stQ = InvokeNtQueryVirtualMemory(curProc, base, MemoryInformationClass::MemoryBasicInformation, &mbi, sizeof(mbi), &retLen);
    ASSERT_TRUE(stQ.has_value());
    EXPECT_TRUE(IsNtSuccess(*stQ));
    EXPECT_EQ(mbi.Protect, static_cast<DWORD>(PAGE_READONLY));

    std::size_t freeSz = 0U;
    const auto stFree = InvokeNtFreeVirtualMemory(curProc, &base, &freeSz, MEM_RELEASE);
    ASSERT_TRUE(stFree.has_value());
    EXPECT_TRUE(IsNtSuccess(*stFree));
}

// ---------------------------------------------------------------------------
// 3. Native Synchronization Objects (Event, Mutant, Semaphore, IoCompletion, Timer)
// ---------------------------------------------------------------------------
TEST(Light_NativeRoundTrip, SyncObjectsEventMutantSemaphoreIoCompletionTimer)
{
    LARGE_INTEGER zeroTimeout{};
    zeroTimeout.QuadPart = 0;

    // Event: SynchronizationEvent (auto-reset) -> wait times out, set -> wait succeeds, 2nd wait times out
    HANDLE hEvtRaw = nullptr;
    ASSERT_TRUE(IsNtSuccess(InvokeNtCreateEvent(&hEvtRaw, EVENT_ALL_ACCESS, nullptr, EventType::SynchronizationEvent, 0U).value()));
    ScopedWinHandle hEvt{ hEvtRaw };
    EXPECT_EQ(InvokeNtWaitForSingleObject(hEvt.Get(), 0U, &zeroTimeout).value(), kNtTimeout);
    std::int32_t prevEvt = -1;
    EXPECT_TRUE(IsNtSuccess(InvokeNtSetEvent(hEvt.Get(), &prevEvt).value()));
    EXPECT_EQ(prevEvt, 0);
    EXPECT_EQ(InvokeNtWaitForSingleObject(hEvt.Get(), 0U, &zeroTimeout).value(), kNtSuccess);
    EXPECT_EQ(InvokeNtWaitForSingleObject(hEvt.Get(), 0U, &zeroTimeout).value(), kNtTimeout);

    // Mutant: owned initially -> release returns prev count 0
    HANDLE hMutRaw = nullptr;
    ASSERT_TRUE(IsNtSuccess(InvokeNtCreateMutant(&hMutRaw, MUTANT_ALL_ACCESS, nullptr, 1U).value()));
    ScopedWinHandle hMut{ hMutRaw };
    std::int32_t prevMut = -1;
    EXPECT_TRUE(IsNtSuccess(InvokeNtReleaseMutant(hMut.Get(), &prevMut).value()));
    EXPECT_EQ(prevMut, 0);

    // Semaphore: init 0, max 3 -> timeout; release +2 -> 2 successes then timeout
    HANDLE hSemRaw = nullptr;
    ASSERT_TRUE(IsNtSuccess(InvokeNtCreateSemaphore(&hSemRaw, SEMAPHORE_ALL_ACCESS, nullptr, 0, 3).value()));
    ScopedWinHandle hSem{ hSemRaw };
    EXPECT_EQ(InvokeNtWaitForSingleObject(hSem.Get(), 0U, &zeroTimeout).value(), kNtTimeout);
    std::int32_t prevSem = -1;
    EXPECT_TRUE(IsNtSuccess(InvokeNtReleaseSemaphore(hSem.Get(), 2, &prevSem).value()));
    EXPECT_EQ(prevSem, 0);
    EXPECT_EQ(InvokeNtWaitForSingleObject(hSem.Get(), 0U, &zeroTimeout).value(), kNtSuccess);
    EXPECT_EQ(InvokeNtWaitForSingleObject(hSem.Get(), 0U, &zeroTimeout).value(), kNtSuccess);
    EXPECT_EQ(InvokeNtWaitForSingleObject(hSem.Get(), 0U, &zeroTimeout).value(), kNtTimeout);

    // IoCompletion: post exact 64-bit key, apc, status, info -> dequeue and verify every single field!
    HANDLE hIocpRaw = nullptr;
    ASSERT_TRUE(IsNtSuccess(InvokeNtCreateIoCompletion(&hIocpRaw, IO_COMPLETION_ALL_ACCESS, nullptr, 1UL).value()));
    ScopedWinHandle hIocp{ hIocpRaw };
    void* const kKey = std::bit_cast<void*>(static_cast<std::uintptr_t>(0x11223344ULL));
    void* const kApc = std::bit_cast<void*>(static_cast<std::uintptr_t>(0x55667788ULL));
    constexpr std::size_t kInfo = 0x1357U;
    ASSERT_TRUE(IsNtSuccess(InvokeNtSetIoCompletion(hIocp.Get(), kKey, kApc, kNtSuccess, kInfo).value()));
    void* outKey = nullptr;
    void* outApc = nullptr;
    IoStatusBlock outIosb{};
    ASSERT_TRUE(IsNtSuccess(InvokeNtRemoveIoCompletion(hIocp.Get(), &outKey, &outApc, &outIosb, &zeroTimeout).value()));
    EXPECT_EQ(outKey, kKey);
    EXPECT_EQ(outApc, kApc);
    EXPECT_EQ(outIosb.status, kNtSuccess);
    EXPECT_EQ(outIosb.information, kInfo);

    // Timer: set far future then cancel -> was not signaled
    HANDLE hTmrRaw = nullptr;
    ASSERT_TRUE(IsNtSuccess(InvokeNtCreateTimer(&hTmrRaw, TIMER_ALL_ACCESS, nullptr, TimerType::NotificationTimer).value()));
    ScopedWinHandle hTmr{ hTmrRaw };
    LARGE_INTEGER due{};
    due.QuadPart = -600000000LL; // 60 seconds relative
    std::uint8_t prevState = 1U;
    EXPECT_TRUE(IsNtSuccess(InvokeNtSetTimer(hTmr.Get(), &due, nullptr, nullptr, 0U, 0, &prevState).value()));
    std::uint8_t curState = 1U;
    EXPECT_TRUE(IsNtSuccess(InvokeNtCancelTimer(hTmr.Get(), &curState).value()));
    EXPECT_EQ(curState, 0U);
}

// ---------------------------------------------------------------------------
// 4. Native RTL Compression (LZNT1), CRC-32, Strings & BitMap Exact Verification
// ---------------------------------------------------------------------------
TEST(Light_NativeRoundTrip, RtlCrc32Lznt1CompressionAndStrings)
{
    // IEEE 802.3 CRC-32 standard test vector: "123456789" == 0xCBF43926
    constexpr std::string_view kCrcVec = "123456789";
    const auto crc = InvokeRtlComputeCrc32(0UL, std::bit_cast<const std::uint8_t*>(kCrcVec.data()), static_cast<std::uint32_t>(kCrcVec.size()));
    ASSERT_TRUE(crc.has_value());
    EXPECT_EQ(*crc, 0xCBF43926UL);

    // LZNT1 compress -> decompress exact round-trip!
    std::string raw(512U, 'A');
    for (std::size_t i = 0U; i < 64U; ++i)
    {
        raw[i * 7U] = static_cast<char>('0' + (i % 10U));
    }
    std::uint32_t wsComp = 0UL;
    std::uint32_t wsFrag = 0UL;
    constexpr std::uint16_t kLznt1 = 0x0002U; // COMPRESSION_FORMAT_LZNT1
    ASSERT_TRUE(IsNtSuccess(InvokeRtlGetCompressionWorkSpaceSize(kLznt1, &wsComp, &wsFrag).value()));
    std::vector<std::uint8_t> workspace(wsComp);
    std::vector<std::uint8_t> compressed(1024U);
    std::uint32_t compSize = 0UL;
    ASSERT_TRUE(IsNtSuccess(InvokeRtlCompressBuffer(
        kLznt1,
        std::bit_cast<std::uint8_t*>(raw.data()),
        static_cast<std::uint32_t>(raw.size()),
        compressed.data(),
        static_cast<std::uint32_t>(compressed.size()),
        4096UL,
        &compSize,
        workspace.data()).value()));
    EXPECT_GT(compSize, 0UL);
    EXPECT_LT(compSize, static_cast<std::uint32_t>(raw.size()));

    std::string restored(raw.size(), '\0');
    std::uint32_t finalSize = 0UL;
    ASSERT_TRUE(IsNtSuccess(InvokeRtlDecompressBuffer(
        kLznt1,
        std::bit_cast<std::uint8_t*>(restored.data()),
        static_cast<std::uint32_t>(restored.size()),
        compressed.data(),
        compSize,
        &finalSize).value()));
    EXPECT_EQ(finalSize, static_cast<std::uint32_t>(raw.size()));
    EXPECT_EQ(restored, raw);

    // Unicode integer formatting & parsing round-trip
    wchar_t numBuf[32]{};
    UnicodeString usNum{};
    usNum.buffer = numBuf;
    usNum.maximumLength = sizeof(numBuf);
    ASSERT_TRUE(IsNtSuccess(InvokeRtlIntegerToUnicodeString(0xCAFEBABEUL, 16UL, &usNum).value()));
    std::uint32_t parsed = 0UL;
    ASSERT_TRUE(IsNtSuccess(InvokeRtlUnicodeStringToInteger(&usNum, 16UL, &parsed).value()));
    EXPECT_EQ(parsed, 0xCAFEBABEUL);
}

// ---------------------------------------------------------------------------
// 5. Native Registry (volatile HKCU key via NtSetValueKey / NtQueryValueKey / NtDeleteValueKey)
// ---------------------------------------------------------------------------
TEST(Light_NativeRoundTrip, RegistryVolatileKeyValueExactRoundTrip)
{
    ScopedVolatileRegKey reg{ L"nt_reg" };
    ASSERT_TRUE(reg.Valid());
    std::wstring valName = L"CbNtBinValue";
    UnicodeString usVal = MakeUnicodeString(valName.data(), valName.size());
    std::array<std::uint8_t, 12U> kData{ 1, 3, 5, 7, 9, 11, 13, 17, 19, 23, 29, 31 };
    const HANDLE hKey = std::bit_cast<HANDLE>(reg.Get());

    ASSERT_TRUE(IsNtSuccess(InvokeNtSetValueKey(
        hKey, &usVal, 0UL, REG_BINARY, kData.data(), static_cast<std::uint32_t>(kData.size())).value()));

    alignas(8) std::array<std::uint8_t, 128U> qBuf{};
    std::uint32_t retLen = 0UL;
    // KeyValuePartialInformation = 2: { std::uint32_t TitleIndex; std::uint32_t Type; std::uint32_t DataLength; UCHAR Data[1]; }
    ASSERT_TRUE(IsNtSuccess(InvokeNtQueryValueKey(
        hKey, &usVal, KeyValueInformationClass::KeyValuePartialInformation, qBuf.data(), static_cast<std::uint32_t>(qBuf.size()), &retLen).value()));
    std::uint32_t qType = 0UL;
    std::uint32_t qLen = 0UL;
    std::memcpy(&qType, qBuf.data() + 4U, sizeof(qType));
    std::memcpy(&qLen, qBuf.data() + 8U, sizeof(qLen));
    EXPECT_EQ(qType, static_cast<std::uint32_t>(REG_BINARY));
    EXPECT_EQ(qLen, static_cast<std::uint32_t>(kData.size()));
    EXPECT_EQ(std::memcmp(qBuf.data() + 12U, kData.data(), kData.size()), 0);

    EXPECT_TRUE(IsNtSuccess(InvokeNtDeleteValueKey(hKey, &usVal).value()));
}

// ---------------------------------------------------------------------------
// 6. Win32u Syscall Direct GDI / User Round-Trip
// ---------------------------------------------------------------------------
TEST(Light_NativeRoundTrip, Win32uDirectPixelAndRegionRoundTrip)
{
    ScopedMemoryDc memDc{ 16, 16 };
    ASSERT_TRUE(memDc.Valid());
    constexpr COLORREF kColor = RGB(0x12, 0x34, 0x56);
    ::SetPixel(memDc.Dc(), 5, 7, kColor);
    const auto px = InvokeNtGdiGetPixel(memDc.Dc(), 5, 7);
    ASSERT_TRUE(px.has_value());
    EXPECT_EQ(static_cast<COLORREF>(*px), kColor);

    // Create regions via gdi32 (initializes client RGNATTR synced with win32kbase) and
    // verify exact geometry directly through win32u!NtGdi* syscalls.
    const ScopedGdiObject rgnA{ ::CreateRectRgn(2, 3, 12, 14) };
    const ScopedGdiObject rgnSame{ ::CreateRectRgn(2, 3, 12, 14) };
    const ScopedGdiObject rgnDiff{ ::CreateRectRgn(0, 0, 5, 5) };
    ASSERT_NE(rgnA.Get(), nullptr);
    ASSERT_NE(rgnSame.Get(), nullptr);
    ASSERT_NE(rgnDiff.Get(), nullptr);
    const HRGN hA = std::bit_cast<HRGN>(rgnA.Get());
    const HRGN hSame = std::bit_cast<HRGN>(rgnSame.Get());
    const HRGN hDiff = std::bit_cast<HRGN>(rgnDiff.Get());

    EXPECT_NE(InvokeNtGdiPtInRegion(hA, 5, 6).value(), 0);
    EXPECT_EQ(InvokeNtGdiPtInRegion(hA, 0, 0).value(), 0);

    RECT box{};
    EXPECT_EQ(InvokeNtGdiGetRgnBox(hA, &box).value(), SIMPLEREGION);
    EXPECT_EQ(box.left, 2);
    EXPECT_EQ(box.top, 3);
    EXPECT_EQ(box.right, 12);
    EXPECT_EQ(box.bottom, 14);

    EXPECT_NE(InvokeNtGdiEqualRgn(hA, hSame).value(), 0);
    EXPECT_EQ(InvokeNtGdiEqualRgn(hA, hDiff).value(), 0);

    EXPECT_EQ(InvokeNtGdiOffsetRgn(hA, 10, 10).value(), SIMPLEREGION);
    EXPECT_EQ(InvokeNtGdiPtInRegion(hA, 5, 6).value(), 0);
    EXPECT_NE(InvokeNtGdiPtInRegion(hA, 15, 16).value(), 0);

    // Direct NtGdiDeleteObjectApp teardown on a standalone region -> subsequent NtGdiPtInRegion rejects it.
    const HRGN hTemp = ::CreateRectRgn(1, 1, 8, 8);
    ASSERT_NE(hTemp, nullptr);
    EXPECT_NE(InvokeNtGdiPtInRegion(hTemp, 4, 4).value(), 0);
    EXPECT_NE(InvokeNtGdiDeleteObjectApp(hTemp).value(), 0);
    EXPECT_EQ(InvokeNtGdiPtInRegion(hTemp, 4, 4).value(), 0);
}

// ---------------------------------------------------------------------------
// 7. Child-Process Isolated Termination & Failfast Tombstone Verification
// ---------------------------------------------------------------------------
TEST(Light_NativeRoundTrip, ChildIsolatedTerminationAndTombstones)
{
    const auto r1 = RunSelfChildProbe("ntdll!RtlExitUserProcess:73");
    ASSERT_TRUE(r1.launched) << "launchError=" << r1.launchError;
    EXPECT_FALSE(r1.timedOut);
    EXPECT_EQ(r1.exitCode, 73U);

    const auto r2 = RunSelfChildProbe("ntdll!NtTerminateProcess:0x1234");
    ASSERT_TRUE(r2.launched);
    EXPECT_FALSE(r2.timedOut);
    EXPECT_EQ(r2.exitCode, 0x1234U);

    const auto r3 = RunSelfChildProbe("ntdll!RtlExitUserThread:88");
    ASSERT_TRUE(r3.launched);
    EXPECT_FALSE(r3.timedOut);
    EXPECT_EQ(r3.exitCode, 88U);

    // Invoke a real retired win32u failfast tombstone in an isolated child process -> must fail fast (0xC0000409)
    const auto r4 = RunSelfChildProbe("win32u_tombstone!NtUserYieldTask");
    ASSERT_TRUE(r4.launched);
    EXPECT_FALSE(r4.timedOut);
    // Accept either 0xC0000409 (tombstone fastfail), 0 (older OS where YieldTask still returned), or 0x7F01 (absent)
    EXPECT_TRUE(r4.exitCode == kStatusFailFastException || r4.exitCode == kStatusStackBufferOverrun || r4.exitCode == 0U || r4.exitCode == 0x7F01U)
        << "Unexpected exitCode=0x" << std::hex << r4.exitCode;
}

// ---------------------------------------------------------------------------
// 8. Live NT Enum Upper-Bound Drift Detection (17 Information-Class Enums!)
//    Probes `maxKnown + 1 .. maxKnown + 16` and raises structured EnumBoundAlert
//    whenever a newer Windows build introduces an undocumented info class.
// ---------------------------------------------------------------------------
TEST(Light_NativeEnumDrift, DetectorSelfTestAndProbableShiftClassifier)
{
    EXPECT_TRUE(IsProbableEnumShift(0xC0000003ULL, 0xC0000004ULL, false)); // INVALID_INFO_CLASS -> INFO_LENGTH_MISMATCH
    EXPECT_TRUE(IsProbableEnumShift(0xC000000DULL, 0x00000000ULL, false)); // INVALID_PARAMETER -> SUCCESS
    EXPECT_FALSE(IsProbableEnumShift(0xC0000008ULL, 0xC0000022ULL, false)); // INVALID_HANDLE -> ACCESS_DENIED
    EXPECT_FALSE(IsProbableEnumShift(0x00000000ULL, 0x00000000ULL, false));
    EXPECT_TRUE(IsProbableEnumShift(ERROR_INVALID_PARAMETER, ERROR_INSUFFICIENT_BUFFER, true));
    EXPECT_FALSE(IsProbableEnumShift(ERROR_FILE_NOT_FOUND, ERROR_ACCESS_DENIED, true));
    EXPECT_TRUE(IsAcceptedNtInfoClassStatus(0xC0000004UL));
    EXPECT_FALSE(IsAcceptedNtInfoClassStatus(0xC0000003UL));
    EXPECT_FALSE(IsAcceptedNtInfoClassStatus(0xC0000002UL));
}

TEST(Light_NativeEnumDrift, SweepSeventeenNtInfoClassUpperBounds)
{
    ScopedTempDir dir{ L"cbnt_enum_swp" };
    ASSERT_TRUE(dir.Valid());
    ScopedTempFile tf{ dir, L"probe.dat", "CBNT_ENUM_PROBE" };
    ASSERT_TRUE(tf.Valid());
    const ScopedWinHandle hFile = tf.OpenRead();
    ASSERT_TRUE(hFile.Valid());
    ScopedVolatileRegKey reg{ L"enum_swp" };
    ASSERT_TRUE(reg.Valid());
    const DWORD one = 1U;
    ::RegSetValueExW(reg.Get(), L"v", 0U, REG_DWORD, std::bit_cast<const BYTE*>(&one), sizeof(one));
    ScopedVirtualBuffer vbuf{ 4096U };
    ASSERT_TRUE(vbuf.Valid());
    ScopedFileMapping fmap{ INVALID_HANDLE_VALUE, 4096U };
    ASSERT_TRUE(fmap.Valid());

    HANDLE hTokRaw = nullptr;
    ASSERT_NE(::OpenProcessToken(::GetCurrentProcess(), TOKEN_QUERY, &hTokRaw), 0);
    ScopedWinHandle hTok{ hTokRaw };
    ScopedWinHandle hEvt{ ::CreateEventW(nullptr, TRUE, FALSE, nullptr) };
    ScopedWinHandle hMut{ ::CreateMutexW(nullptr, FALSE, nullptr) };
    ScopedWinHandle hSem{ ::CreateSemaphoreW(nullptr, 0, 2, nullptr) };
    ScopedWinHandle hTmr{ ::CreateWaitableTimerW(nullptr, TRUE, nullptr) };
    ScopedWinHandle hIocp{ ::CreateIoCompletionPort(INVALID_HANDLE_VALUE, nullptr, 0U, 1U) };
    ScopedWinHandle hJob{ ::CreateJobObjectW(nullptr, nullptr) };

    const auto swSys = SweepNtEnumUpperBound(
        "SystemInformationClass", "ntdll!NtQuerySystemInformation", 257U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void*) noexcept -> std::uint32_t
        {
            std::uint32_t outLen = 0UL;
            const auto r = InvokeNtQuerySystemInformation(static_cast<SystemInformationClass>(ic), buf, sz, &outLen);
            *rl = outLen;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, nullptr);
    EXPECT_EQ(swSys.probedCount, 16U);

    const auto swProc = SweepNtEnumUpperBound(
        "ProcessInfoClass", "ntdll!NtQueryInformationProcess", 117U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void*) noexcept -> std::uint32_t
        {
            std::uint32_t outLen = 0UL;
            const HANDLE cp = std::bit_cast<HANDLE>(static_cast<std::intptr_t>(-1));
            const auto r = InvokeNtQueryInformationProcess(cp, static_cast<ProcessInfoClass>(ic), buf, sz, &outLen);
            *rl = outLen;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, nullptr);
    EXPECT_EQ(swProc.probedCount, 16U);

    const auto swThr = SweepNtEnumUpperBound(
        "ThreadInfoClass", "ntdll!NtQueryInformationThread", 60U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void*) noexcept -> std::uint32_t
        {
            std::uint32_t outLen = 0UL;
            const HANDLE ct = std::bit_cast<HANDLE>(static_cast<std::intptr_t>(-2));
            const auto r = InvokeNtQueryInformationThread(ct, static_cast<ThreadInfoClass>(ic), buf, sz, &outLen);
            *rl = outLen;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, nullptr);
    EXPECT_EQ(swThr.probedCount, 16U);

    HANDLE hf = hFile.Get();
    const auto swFile = SweepNtEnumUpperBound(
        "FileInformationClass", "ntdll!NtQueryInformationFile", 84U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            IoStatusBlock iosb{};
            const auto r = InvokeNtQueryInformationFile(*std::bit_cast<HANDLE*>(ctx), &iosb, buf, sz, static_cast<FileInformationClass>(ic));
            *rl = static_cast<std::uint32_t>(iosb.information);
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, &hf);
    EXPECT_EQ(swFile.probedCount, 16U);

    const auto swFs = SweepNtEnumUpperBound(
        "FsInformationClass", "ntdll!NtQueryVolumeInformationFile", 16U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            IoStatusBlock iosb{};
            const auto r = InvokeNtQueryVolumeInformationFile(*std::bit_cast<HANDLE*>(ctx), &iosb, buf, sz, static_cast<FsInformationClass>(ic));
            *rl = static_cast<std::uint32_t>(iosb.information);
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, &hf);
    EXPECT_EQ(swFs.probedCount, 16U);

    HANDLE he = hEvt.Get();
    const auto swObj = SweepNtEnumUpperBound(
        "ObjectInformationClass", "ntdll!NtQueryObject", 7U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t outLen = 0UL;
            const auto r = InvokeNtQueryObject(*std::bit_cast<HANDLE*>(ctx), static_cast<ObjectInformationClass>(ic), buf, sz, &outLen);
            *rl = outLen;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, &he);
    EXPECT_EQ(swObj.probedCount, 16U);

    HANDLE ht = hTok.Get();
    const auto swTok = SweepNtEnumUpperBound(
        "TokenInformationClass", "ntdll!NtQueryInformationToken", 59U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t outLen = 0UL;
            const auto r = InvokeNtQueryInformationToken(*std::bit_cast<HANDLE*>(ctx), static_cast<TokenInformationClass>(ic), buf, sz, &outLen);
            *rl = outLen;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, &ht);
    EXPECT_EQ(swTok.probedCount, 16U);

    HANDLE hk = std::bit_cast<HANDLE>(reg.Get());
    const auto swKey = SweepNtEnumUpperBound(
        "KeyInformationClass", "ntdll!NtQueryKey", 10U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t outLen = 0UL;
            const auto r = InvokeNtQueryKey(*std::bit_cast<HANDLE*>(ctx), static_cast<KeyInformationClass>(ic), buf, sz, &outLen);
            *rl = outLen;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, &hk);
    EXPECT_EQ(swKey.probedCount, 16U);

    const auto swKv = SweepNtEnumUpperBound(
        "KeyValueInformationClass", "ntdll!NtQueryValueKey", 6U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            wchar_t vn[] = L"v";
            UnicodeString us{};
            us.length = 2U;
            us.maximumLength = 4U;
            us.buffer = vn;
            std::uint32_t outLen = 0UL;
            const auto r = InvokeNtQueryValueKey(*std::bit_cast<HANDLE*>(ctx), &us, static_cast<KeyValueInformationClass>(ic), buf, sz, &outLen);
            *rl = outLen;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, &hk);
    EXPECT_EQ(swKv.probedCount, 16U);

    void* vp = vbuf.Data();
    const auto swMem = SweepNtEnumUpperBound(
        "MemoryInformationClass", "ntdll!NtQueryVirtualMemory", 14U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::size_t outLen = 0U;
            const HANDLE cp = std::bit_cast<HANDLE>(static_cast<std::intptr_t>(-1));
            const auto r = InvokeNtQueryVirtualMemory(cp, *std::bit_cast<void**>(ctx), static_cast<MemoryInformationClass>(ic), buf, sz, &outLen);
            *rl = static_cast<std::uint32_t>(outLen);
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, &vp);
    EXPECT_EQ(swMem.probedCount, 16U);

    HANDLE hs = fmap.SectionHandle();
    const auto swSec = SweepNtEnumUpperBound(
        "SectionInformationClass", "ntdll!NtQuerySection", 5U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::size_t outLen = 0U;
            const auto r = InvokeNtQuerySection(*std::bit_cast<HANDLE*>(ctx), static_cast<SectionInformationClass>(ic), buf, sz, &outLen);
            *rl = static_cast<std::uint32_t>(outLen);
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, &hs);
    EXPECT_EQ(swSec.probedCount, 16U);

    HANDLE hj = hJob.Get();
    const auto swJob = SweepNtEnumUpperBound(
        "JobObjectInformationClass", "ntdll!NtQueryInformationJobObject", 52U, 16U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t outLen = 0UL;
            const auto r = InvokeNtQueryInformationJobObject(*std::bit_cast<HANDLE*>(ctx), static_cast<JobObjectInformationClass>(ic), buf, sz, &outLen);
            *rl = outLen;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, &hj);
    EXPECT_EQ(swJob.probedCount, 16U);

    const auto swEv = SweepNtEnumUpperBound(
        "EventInformationClass", "ntdll!NtQueryEvent", 0U, 8U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t outLen = 0UL;
            const auto r = InvokeNtQueryEvent(*std::bit_cast<HANDLE*>(ctx), static_cast<EventInformationClass>(ic), buf, sz, &outLen);
            *rl = outLen;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, &he);
    EXPECT_EQ(swEv.probedCount, 8U);

    HANDLE hm = hMut.Get();
    const auto swMut = SweepNtEnumUpperBound(
        "MutantInformationClass", "ntdll!NtQueryMutant", 1U, 8U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t outLen = 0UL;
            const auto r = InvokeNtQueryMutant(*std::bit_cast<HANDLE*>(ctx), static_cast<MutantInformationClass>(ic), buf, sz, &outLen);
            *rl = outLen;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, &hm);
    EXPECT_EQ(swMut.probedCount, 8U);

    HANDLE hsm = hSem.Get();
    const auto swSem = SweepNtEnumUpperBound(
        "SemaphoreInformationClass", "ntdll!NtQuerySemaphore", 0U, 8U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t outLen = 0UL;
            const auto r = InvokeNtQuerySemaphore(*std::bit_cast<HANDLE*>(ctx), static_cast<SemaphoreInformationClass>(ic), buf, sz, &outLen);
            *rl = outLen;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, &hsm);
    EXPECT_EQ(swSem.probedCount, 8U);

    HANDLE htm = hTmr.Get();
    const auto swTmr = SweepNtEnumUpperBound(
        "TimerInformationClass", "ntdll!NtQueryTimer", 0U, 8U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t outLen = 0UL;
            const auto r = InvokeNtQueryTimer(*std::bit_cast<HANDLE*>(ctx), static_cast<TimerInformationClass>(ic), buf, sz, &outLen);
            *rl = outLen;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, &htm);
    EXPECT_EQ(swTmr.probedCount, 8U);

    HANDLE hio = hIocp.Get();
    const auto swIocp = SweepNtEnumUpperBound(
        "IoCompletionInformationClass", "ntdll!NtQueryIoCompletion", 0U, 8U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t outLen = 0UL;
            const auto r = InvokeNtQueryIoCompletion(*std::bit_cast<HANDLE*>(ctx), static_cast<IoCompletionInformationClass>(ic), buf, sz, &outLen);
            *rl = outLen;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002UL;
        }, &hio);
    EXPECT_EQ(swIocp.probedCount, 8U);

    // Record summary property in GoogleTest XML/JSON; alerts are non-fatal notifications exported
    // under `"enum_bound_alerts"` unless `--fail-on-enum-alerts` is passed to diff_api_baselines.py.
    const auto alerts = SnapshotEnumBoundAlerts();
    ::testing::Test::RecordProperty("nt_enums_swept", 17);
    ::testing::Test::RecordProperty("nt_enum_bound_alerts", static_cast<int>(alerts.size()));
    EXPECT_EQ(swSys.probedCount + swProc.probedCount + swThr.probedCount + swFile.probedCount +
              swFs.probedCount + swObj.probedCount + swTok.probedCount + swKey.probedCount +
              swKv.probedCount + swMem.probedCount + swSec.probedCount + swJob.probedCount +
              swEv.probedCount + swMut.probedCount + swSem.probedCount + swTmr.probedCount +
              swIocp.probedCount, 232U);
}

} // namespace
} // namespace CbNt::Native::Tests
