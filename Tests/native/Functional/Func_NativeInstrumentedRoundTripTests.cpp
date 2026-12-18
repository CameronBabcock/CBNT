/// @file Func_NativeInstrumentedRoundTripTests.cpp
/// @brief Deep, multi-mode, byte-and-value-verified RAII round-trip GTests for `ntdll.dll` and
///        `win32u.dll`, isolated child-process termination/tombstone checks, and 17 live NT
///        information-class enum upper-bound drift detectors.

#include "../../Common/EnumDriftDetector.h"
#include "../../Common/TestFixtures.h"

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
constexpr std::uint32_t kStatusFailFastException = 0xC0000602UL;

// Exiting the initial thread need not end the process while a runtime worker
// is still alive. Measure the worker's exit code directly inside the child.
template<std::uint32_t Code>
int ExitUserThreadChild()
{
    const ScopedWinHandle worker{ ::CreateThread(nullptr, 0U,
        [](void*) noexcept -> DWORD
        {
            const auto unexpected = InvokeRtlExitUserThread(Code);
            if (!unexpected) return 1U;
            ADD_FAILURE() << "RtlExitUserThread returned unexpectedly";
            return 2U;
        }, nullptr, 0U, nullptr) };
    if (!worker.Valid()) return 3;
    if (::WaitForSingleObject(worker.Get(), 5000U) != WAIT_OBJECT_0) return 4;
    DWORD actual{};
    if (!::GetExitCodeThread(worker.Get(), &actual)) return 5;
    return static_cast<int>(actual);
}

const ChildSpecRegistrar exitThread88{ "ntdll!RtlExitUserThread:88", &ExitUserThreadChild<88U> };
const ChildSpecRegistrar exitThread93{ "ntdll!RtlExitUserThread:93", &ExitUserThreadChild<93U> };

// ---------------------------------------------------------------------------
// 1. Native File I/O (NtCreateFile / NtOpenFile / NtWriteFile / NtReadFile
//    multi-mode + NtQueryInformationFile + NtSetInformationFile + NtFlushBuffersFile
//    + NtLockFile/NtUnlockFile + NtCreateSection/NtMapViewOfSection + NtQueryDirectoryFile)
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedNativeRoundTrip, FileIoMultiModeExactBytesAndMetadata)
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
TEST(Func_InstrumentedNativeRoundTrip, VirtualMemoryReadWriteProtectQueryFree)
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
TEST(Func_InstrumentedNativeRoundTrip, SyncObjectsEventMutantSemaphoreIoCompletionTimer)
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
TEST(Func_InstrumentedNativeRoundTrip, RtlCrc32Lznt1CompressionAndStrings)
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
TEST(Func_InstrumentedNativeRoundTrip, RegistryVolatileKeyValueExactRoundTrip)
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
TEST(Func_InstrumentedNativeRoundTrip, Win32uDirectPixelAndRegionRoundTrip)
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
TEST(Func_InstrumentedNativeRoundTrip, ChildIsolatedTerminationAndTombstones)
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
    EXPECT_EQ(r4.exitCode, kStatusFailFastException);
}

// ---------------------------------------------------------------------------
// 8. Live NT Enum Upper-Bound Drift Detection (17 Information-Class Enums!)
//    Probes `maxKnown + 1 .. maxKnown + 16` and raises structured EnumBoundAlert
//    whenever a newer Windows build introduces an undocumented info class.
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedNativeEnumDrift, DetectorSelfTestAndProbableShiftClassifier)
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

TEST(Func_InstrumentedNativeEnumDrift, SweepSeventeenNtInfoClassUpperBounds)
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

// ---------------------------------------------------------------------------
// 9. Live End-to-End Proof of v0.5.0 Fixed ntdll ABIs (Ldr* + Rtl* Security/Norm/LZNT1)
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedNativeRoundTrip, LdrAndRtlFixedAbiLiveRoundTrip)
{
    // Load read-only system DLL via LdrLoadDll (previously truncated SearchPath & DllCharacteristics to ULONG!)
    std::array<wchar_t, 16U> dllName{ L"version.dll" };
    UnicodeString usDll{};
    usDll.length = static_cast<std::uint16_t>(11U * sizeof(wchar_t));
    usDll.maximumLength = static_cast<std::uint16_t>(12U * sizeof(wchar_t));
    usDll.buffer = dllName.data();

    void* hMod = nullptr;
    std::uint32_t chars = 0U;
    const auto loadSt = InvokeLdrLoadDll(nullptr, &chars, &usDll, &hMod);
    ASSERT_TRUE(loadSt.has_value());
    ASSERT_TRUE(IsNtSuccess(*loadSt)) << "st=0x" << std::hex << *loadSt;
    ASSERT_NE(hMod, nullptr);

    // Resolve GetFileVersionInfoSizeW via BOTH LdrGetProcedureAddressEx and RtlFindExportedRoutineByName!
    std::array<char, 32U> procName{ "GetFileVersionInfoSizeW" };
    AnsiString asProc{};
    asProc.length = 23U;
    asProc.maximumLength = 24U;
    asProc.buffer = procName.data();
    void* pEx = nullptr;
    const auto gpSt = InvokeLdrGetProcedureAddressEx(hMod, &asProc, 0U, &pEx, 0U);
    ASSERT_TRUE(gpSt.has_value());
    ASSERT_TRUE(IsNtSuccess(*gpSt));
    ASSERT_NE(pEx, nullptr);

    const auto pRtl = InvokeRtlFindExportedRoutineByName(hMod, "GetFileVersionInfoSizeW");
    ASSERT_TRUE(pRtl.has_value());
    EXPECT_EQ(*pRtl, pEx);

    // AddRef + unload twice cleanly (zero module refcount leak!)
    EXPECT_TRUE(IsNtSuccess(InvokeLdrAddRefDll(0U, hMod).value()));
    EXPECT_TRUE(IsNtSuccess(InvokeLdrUnloadDll(hMod).value()));
    EXPECT_TRUE(IsNtSuccess(InvokeLdrUnloadDll(hMod).value()));

    // RtlNormalizeString (previously truncated SourceString to ULONG!): NFC("e" + U+0301) == U+00E9
    const std::array<wchar_t, 3U> decomposed{ L'e', static_cast<wchar_t>(0x0301U), L'\0' };
    std::array<wchar_t, 16U> normalized{};
    std::int32_t normLen = static_cast<std::int32_t>(normalized.size());
    const auto normSt = InvokeRtlNormalizeString(1U, decomposed.data(), 2, normalized.data(), &normLen);
    ASSERT_TRUE(normSt.has_value());
    ASSERT_TRUE(IsNtSuccess(*normSt));
    EXPECT_EQ(normLen, 1);
    EXPECT_EQ(normalized[0], static_cast<wchar_t>(0x00E9U));

    // Security descriptor, ACL, SID, and TokenMembership (all previously returned VOID -> now NTSTATUS!)
    std::array<std::uint8_t, 64U> sd{};
    EXPECT_EQ(InvokeRtlCreateSecurityDescriptor(sd.data(), 1U).value(), 0);
    std::uint16_t ctrl = 0U;
    std::uint32_t rev = 0U;
    EXPECT_EQ(InvokeRtlGetControlSecurityDescriptor(sd.data(), &ctrl, &rev).value(), 0);
    EXPECT_EQ(rev, 1U);

    alignas(8) std::array<std::uint8_t, 128U> acl{};
    EXPECT_EQ(InvokeRtlCreateAcl(acl.data(), static_cast<std::uint32_t>(acl.size()), 2U).value(), 0);

    alignas(8) std::array<std::uint8_t, 64U> sid{};
    SID_IDENTIFIER_AUTHORITY worldAuth = SECURITY_WORLD_SID_AUTHORITY;
    EXPECT_EQ(InvokeRtlInitializeSid(sid.data(), &worldAuth, 1U).value(), 0);
    NtBoolean isMember = 0U;
    EXPECT_EQ(InvokeRtlCheckTokenMembership(nullptr, sid.data(), &isMember).value(), 0);
    EXPECT_NE(isMember, 0U);

    // RtlDecompressBufferEx (previously VOID -> now NTSTATUS!) exact round-trip
    std::array<std::uint8_t, 128U> plain{};
    for (std::size_t i = 0U; i < plain.size(); ++i)
    {
        plain[i] = static_cast<std::uint8_t>('A' + (i % 4U));
    }
    std::uint32_t wsComp = 0U;
    std::uint32_t wsFrag = 0U;
    ASSERT_EQ(InvokeRtlGetCompressionWorkSpaceSize(2U, &wsComp, &wsFrag).value(), 0);
    std::vector<std::uint8_t> work(wsComp + 64U, 0U);
    std::array<std::uint8_t, 256U> comp{};
    std::uint32_t compSz = 0U;
    ASSERT_EQ(InvokeRtlCompressBuffer(
        2U, plain.data(), static_cast<std::uint32_t>(plain.size()),
        comp.data(), static_cast<std::uint32_t>(comp.size()),
        4096U, &compSz, work.data()).value(), 0);
    EXPECT_LT(compSz, plain.size());

    std::array<std::uint8_t, 128U> restored{};
    std::uint32_t restSz = 0U;
    ASSERT_EQ(InvokeRtlDecompressBufferEx(
        2U, restored.data(), static_cast<std::uint32_t>(restored.size()),
        comp.data(), compSz, &restSz, std::bit_cast<ULongPtr>(work.data())).value(), 0);
    EXPECT_EQ(restSz, plain.size());
    EXPECT_EQ(restored, plain);
}

// ---------------------------------------------------------------------------
// 10. Private Object Directory, Symbolic Link, Atom, Job, ALPC & WaitPacket Round-Trip
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedNativeRoundTrip, ObjectNamespaceAtomJobAndAlpcRoundTrip)
{
    ObjectAttributes oaDir{};
    oaDir.length = static_cast<std::uint32_t>(sizeof(ObjectAttributes));
    NtHandle rawDir = nullptr;
    ASSERT_TRUE(IsNtSuccess(InvokeNtCreateDirectoryObject(&rawDir, 0x000F000FU, &oaDir).value()));
    const ScopedWinHandle hDir{ rawDir };
    ASSERT_TRUE(hDir.Valid());

    std::array<wchar_t, 16U> linkNm{ L"CbNtLink" };
    UnicodeString usLink{ static_cast<std::uint16_t>(8U * sizeof(wchar_t)), static_cast<std::uint16_t>(9U * sizeof(wchar_t)), linkNm.data() };
    std::array<wchar_t, 24U> targetStr{ L"\\??\\CbNtTargetValue" };
    UnicodeString usTarget{ static_cast<std::uint16_t>(19U * sizeof(wchar_t)), static_cast<std::uint16_t>(20U * sizeof(wchar_t)), targetStr.data() };
    ObjectAttributes oaLink{};
    oaLink.length = static_cast<std::uint32_t>(sizeof(ObjectAttributes));
    oaLink.rootDirectory = hDir.Get();
    oaLink.objectName = &usLink;
    oaLink.attributes = 0x40U;
    NtHandle rawLink = nullptr;
    ASSERT_TRUE(IsNtSuccess(InvokeNtCreateSymbolicLinkObject(&rawLink, 0x000F0001U, &oaLink, &usTarget).value()));
    const ScopedWinHandle hLink{ rawLink };
    ASSERT_TRUE(hLink.Valid());

    std::array<wchar_t, 64U> qBuf{};
    UnicodeString usOut{ 0U, static_cast<std::uint16_t>(qBuf.size() * sizeof(wchar_t)), qBuf.data() };
    std::uint32_t retBytes = 0U;
    ASSERT_TRUE(IsNtSuccess(InvokeNtQuerySymbolicLinkObject(hLink.Get(), &usOut, &retBytes).value()));
    EXPECT_EQ(usOut.length, usTarget.length);
    EXPECT_EQ(std::memcmp(usOut.buffer, usTarget.buffer, usTarget.length), 0);

    // Atom table add -> find -> query -> delete round-trip
    constexpr wchar_t kAtomName[] = L"CbNtProbeAtom_v050";
    constexpr std::uint32_t kAtomBytes = static_cast<std::uint32_t>((sizeof(kAtomName) - sizeof(wchar_t)));
    std::uint16_t atom = 0U;
    ASSERT_TRUE(IsNtSuccess(InvokeNtAddAtom(kAtomName, kAtomBytes, &atom).value()));
    ASSERT_NE(atom, 0U);
    std::uint16_t foundAtom = 0U;
    ASSERT_TRUE(IsNtSuccess(InvokeNtFindAtom(kAtomName, kAtomBytes, &foundAtom).value()));
    EXPECT_EQ(foundAtom, atom);
    std::array<std::uint8_t, 128U> atomInfo{};
    std::uint32_t atomRet = 0U;
    EXPECT_TRUE(IsNtSuccess(InvokeNtQueryInformationAtom(atom, static_cast<AtomInformationClass>(0U), atomInfo.data(), static_cast<std::uint32_t>(atomInfo.size()), &atomRet).value()));
    EXPECT_TRUE(IsNtSuccess(InvokeNtDeleteAtom(atom).value()));

    // Anonymous Job object
    ObjectAttributes oaJob{};
    oaJob.length = static_cast<std::uint32_t>(sizeof(ObjectAttributes));
    NtHandle rawJob = nullptr;
    ASSERT_TRUE(IsNtSuccess(InvokeNtCreateJobObject(&rawJob, 0x001F001FU, &oaJob).value()));
    const ScopedWinHandle hJob{ rawJob };
    ASSERT_TRUE(hJob.Valid());

    // Anonymous ALPC port
    ObjectAttributes oaPort{};
    oaPort.length = static_cast<std::uint32_t>(sizeof(ObjectAttributes));
    NtHandle rawPort = nullptr;
    ASSERT_TRUE(IsNtSuccess(InvokeNtAlpcCreatePort(&rawPort, &oaPort, nullptr).value()));
    const ScopedWinHandle hPort{ rawPort };
    ASSERT_TRUE(hPort.Valid());

    // Wait completion packet create + cancel
    NtHandle rawWcp = nullptr;
    ASSERT_TRUE(IsNtSuccess(InvokeNtCreateWaitCompletionPacket(&rawWcp, 0x001F0003U, nullptr).value()));
    const ScopedWinHandle hWcp{ rawWcp };
    ASSERT_TRUE(hWcp.Valid());
    // A fresh packet has no outstanding association in either removal mode.
    constexpr std::uint32_t cancelled = 0xC0000120U;
    EXPECT_EQ(static_cast<std::uint32_t>(InvokeNtCancelWaitCompletionPacket(hWcp.Get(), 0U).value()), cancelled);
    EXPECT_EQ(static_cast<std::uint32_t>(InvokeNtCancelWaitCompletionPacket(hWcp.Get(), 1U).value()), cancelled);
}

// ---------------------------------------------------------------------------
// 11. Extended NT Info-Class Upper-Bound Sweeps (+16 enums -> 33 NT enums total!)
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedNativeEnumDrift, ExtendedNtInfoClassUpperBounds)
{
    constexpr wchar_t kAtomNm[] = L"CbNtEnumSweepAtom";
    std::uint16_t atom = 0U;
    ASSERT_TRUE(IsNtSuccess(InvokeNtAddAtom(kAtomNm, static_cast<std::uint32_t>(sizeof(kAtomNm) - sizeof(wchar_t)), &atom).value()));

    ObjectAttributes oaPort{};
    oaPort.length = static_cast<std::uint32_t>(sizeof(ObjectAttributes));
    NtHandle rawPort = nullptr;
    ASSERT_TRUE(IsNtSuccess(InvokeNtAlpcCreatePort(&rawPort, &oaPort, nullptr).value()));
    const ScopedWinHandle hPort{ rawPort };

    ScopedVolatileRegKey regKey{ L"Software\\CBNT_Test_ExtEnumSweep" };
    ASSERT_TRUE(regKey.Valid());
    HANDLE hKey = std::bit_cast<HANDLE>(regKey.Get());

    alignas(8) std::array<std::uint8_t, 128U> aclBuf{};
    ASSERT_EQ(InvokeRtlCreateAcl(aclBuf.data(), static_cast<std::uint32_t>(aclBuf.size()), 2U).value(), 0);

    std::uint32_t totalProbes = 0U;
    auto badH = std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(0x12345678ULL));

    totalProbes += SweepNtEnumUpperBound("AtomInformationClass", "ntdll!NtQueryInformationAtom", 1U, 8U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t out = 0U;
            const auto r = InvokeNtQueryInformationAtom(*std::bit_cast<std::uint16_t*>(ctx), static_cast<AtomInformationClass>(ic), buf, sz, &out);
            *rl = out;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, &atom).probedCount;
    EXPECT_EQ(InvokeNtDeleteAtom(atom).value(), kNtSuccess);

    NtHandle hp = hPort.Get();
    totalProbes += SweepNtEnumUpperBound("AlpcPortInformationClass", "ntdll!NtAlpcQueryInformation", 12U, 10U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t out = 0U;
            const auto r = InvokeNtAlpcQueryInformation(*std::bit_cast<NtHandle*>(ctx), static_cast<AlpcPortInformationClass>(ic), buf, sz, &out);
            *rl = out;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, &hp).probedCount;

    totalProbes += SweepNtEnumUpperBound("AlpcMessageInformationClass", "ntdll!NtAlpcQueryInformationMessage", 3U, 8U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t out = 0U;
            PortMessage pm{};
            const auto r = InvokeNtAlpcQueryInformationMessage(*std::bit_cast<NtHandle*>(ctx), &pm, static_cast<AlpcMessageInformationClass>(ic), buf, sz, &out);
            *rl = out;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, &hp).probedCount;

    totalProbes += SweepNtEnumUpperBound("WorkerFactoryInfoClass", "ntdll!NtQueryInformationWorkerFactory", 16U, 10U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t out = 0U;
            const auto r = InvokeNtQueryInformationWorkerFactory(*std::bit_cast<NtHandle*>(ctx), static_cast<WorkerFactoryInfoClass>(ic), buf, sz, &out);
            *rl = out;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, &badH).probedCount;

    totalProbes += SweepNtEnumUpperBound("PortInformationClass", "ntdll!NtQueryInformationPort", 1U, 8U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t out = 0U;
            const auto r = InvokeNtQueryInformationPort(*std::bit_cast<NtHandle*>(ctx), static_cast<PortInformationClass>(ic), buf, sz, &out);
            *rl = out;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, &badH).probedCount;

    totalProbes += SweepNtEnumUpperBound("KeySetInformationClass", "ntdll!NtSetInformationKey", 7U, 8U,
        [](std::uint32_t ic, void*, std::uint32_t, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            *rl = 0U;
            const auto r = InvokeNtSetInformationKey(*std::bit_cast<HANDLE*>(ctx), static_cast<KeySetInformationClass>(ic), nullptr, 0U);
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, &hKey).probedCount;

    totalProbes += SweepNtEnumUpperBound("PowerInformationLevel", "ntdll!NtPowerInformation", 99U, 12U,
        [](std::uint32_t ic, void*, std::uint32_t, std::uint32_t* rl, void*) noexcept -> std::uint32_t
        {
            *rl = 0U;
            const auto r = InvokeNtPowerInformation(ic, nullptr, 0U, nullptr, 0U);
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, nullptr).probedCount;

    std::uint64_t sampleWnf = 0x41C6013DA3BC0875ULL;
    totalProbes += SweepNtEnumUpperBound("WnfStateNameInformation", "ntdll!NtQueryWnfStateNameInformation", 2U, 8U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            *rl = 0U;
            const auto r = InvokeNtQueryWnfStateNameInformation(ctx, static_cast<WnfStateNameInformation>(ic), nullptr, buf, sz);
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, &sampleWnf).probedCount;

    totalProbes += SweepNtEnumUpperBound("DebugObjectInformationClass", "ntdll!NtSetInformationDebugObject", 2U, 8U,
        [](std::uint32_t ic, void*, std::uint32_t, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t out = 0U;
            const auto r = InvokeNtSetInformationDebugObject(*std::bit_cast<NtHandle*>(ctx), static_cast<DebugObjectInformationClass>(ic), nullptr, 0U, &out);
            *rl = out;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, &badH).probedCount;

    totalProbes += SweepNtEnumUpperBound("DirectoryNotifyInformationClass", "ntdll!NtNotifyChangeDirectoryFileEx", 4U, 8U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            *rl = 0U;
            IoStatusBlock iosb{};
            const auto r = InvokeNtNotifyChangeDirectoryFileEx(*std::bit_cast<NtHandle*>(ctx), nullptr, nullptr, nullptr, &iosb, buf, sz, 1U, 0U, static_cast<DirectoryNotifyInformationClass>(ic));
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, &badH).probedCount;

    totalProbes += SweepNtEnumUpperBound("TimerSetInformationClass", "ntdll!NtSetTimerEx", 1U, 8U,
        [](std::uint32_t ic, void*, std::uint32_t, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            *rl = 0U;
            const auto r = InvokeNtSetTimerEx(*std::bit_cast<NtHandle*>(ctx), ic, nullptr, 0U);
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, &badH).probedCount;

    totalProbes += SweepNtEnumUpperBound("AclInformationClass", "ntdll!RtlQueryInformationAcl", 2U, 8U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            *rl = 0U;
            const auto r = InvokeRtlQueryInformationAcl(ctx, buf, sz, ic);
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, aclBuf.data()).probedCount;

    totalProbes += SweepNtEnumUpperBound("TransactionInformationClass", "ntdll!NtQueryInformationTransaction", 5U, 8U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t out = 0U;
            const auto r = InvokeNtQueryInformationTransaction(*std::bit_cast<NtHandle*>(ctx), static_cast<TransactionInformationClass>(ic), buf, sz, &out);
            *rl = out;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, &badH).probedCount;

    totalProbes += SweepNtEnumUpperBound("TransactionManagerInformationClass", "ntdll!NtQueryInformationTransactionManager", 5U, 8U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t out = 0U;
            const auto r = InvokeNtQueryInformationTransactionManager(*std::bit_cast<NtHandle*>(ctx), static_cast<TransactionManagerInformationClass>(ic), buf, sz, &out);
            *rl = out;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, &badH).probedCount;

    totalProbes += SweepNtEnumUpperBound("ResourceManagerInformationClass", "ntdll!NtQueryInformationResourceManager", 1U, 8U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t out = 0U;
            const auto r = InvokeNtQueryInformationResourceManager(*std::bit_cast<NtHandle*>(ctx), static_cast<ResourceManagerInformationClass>(ic), buf, sz, &out);
            *rl = out;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, &badH).probedCount;

    totalProbes += SweepNtEnumUpperBound("EnlistmentInformationClass", "ntdll!NtQueryInformationEnlistment", 2U, 8U,
        [](std::uint32_t ic, void* buf, std::uint32_t sz, std::uint32_t* rl, void* ctx) noexcept -> std::uint32_t
        {
            std::uint32_t out = 0U;
            const auto r = InvokeNtQueryInformationEnlistment(*std::bit_cast<NtHandle*>(ctx), static_cast<EnlistmentInformationClass>(ic), buf, sz, &out);
            *rl = out;
            return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000002U;
        }, &badH).probedCount;

    EXPECT_EQ(totalProbes, 136U);
    ::testing::Test::RecordProperty("nt_extended_enums_swept", 16);
}

} // namespace

// ---------------------------------------------------------------------------
// 13. Native RTL Strings, BitMap, TimeFields, IPv4/IPv6, GUID, Private Heap & Clock Round-Trips
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedNativeRoundTrip, RtlMemoryStringsBitsTimeAndMathRoundTrip)
{
    // UnicodeString / AnsiString comparison, hashing, case, numeric, and conversion round-trips
    UnicodeString uA{};
    UnicodeString uB{};
    UnicodeString uPref{};
    InvokeRtlInitUnicodeString(&uA, L"CbNt_RoundTrip_42").value();
    InvokeRtlInitUnicodeString(&uB, L"cbnt_roundtrip_42").value();
    InvokeRtlInitUnicodeString(&uPref, L"cbnt_").value();
    EXPECT_NE(InvokeRtlEqualUnicodeString(&uA, &uB, 1U).value(), 0U);
    EXPECT_EQ(InvokeRtlEqualUnicodeString(&uA, &uB, 0U).value(), 0U);
    EXPECT_EQ(InvokeRtlCompareUnicodeString(&uA, &uB, 1U).value(), 0);
    EXPECT_NE(InvokeRtlPrefixUnicodeString(&uPref, &uA, 1U).value(), 0U);

    std::uint32_t h1 = 0U;
    std::uint32_t h2 = 0U;
    EXPECT_EQ(InvokeRtlHashUnicodeString(&uA, 1U, 0U, &h1).value(), kNtSuccess);
    EXPECT_EQ(InvokeRtlHashUnicodeString(&uB, 1U, 0U, &h2).value(), kNtSuccess);
    EXPECT_EQ(h1, h2);

    UnicodeString uUp{};
    EXPECT_EQ(InvokeRtlUpcaseUnicodeString(&uUp, &uB, 1U).value(), kNtSuccess);
    UnicodeString uDn{};
    EXPECT_EQ(InvokeRtlDowncaseUnicodeString(&uDn, &uUp, 1U).value(), kNtSuccess);
    EXPECT_NE(InvokeRtlEqualUnicodeString(&uDn, &uB, 0U).value(), 0U);
    InvokeRtlFreeUnicodeString(&uUp).value();
    InvokeRtlFreeUnicodeString(&uDn).value();

    AnsiString aOut{};
    EXPECT_EQ(InvokeRtlUnicodeStringToAnsiString(&aOut, &uA, 1U).value(), kNtSuccess);
    UnicodeString uBack{};
    EXPECT_EQ(InvokeRtlAnsiStringToUnicodeString(&uBack, &aOut, 1U).value(), kNtSuccess);
    EXPECT_NE(InvokeRtlEqualUnicodeString(&uA, &uBack, 0U).value(), 0U);
    InvokeRtlFreeAnsiString(&aOut).value();
    InvokeRtlFreeUnicodeString(&uBack).value();

    // Fixed ABI RtlIntegerToUnicodeString + RtlUnicodeStringToInteger + RtlInt64ToUnicodeString
    std::array<wchar_t, 32U> numBuf{};
    UnicodeString uNum{ 0U, static_cast<std::uint16_t>(numBuf.size() * sizeof(wchar_t)), numBuf.data() };
    EXPECT_EQ(InvokeRtlIntegerToUnicodeString(26340U, 10U, &uNum).value(), kNtSuccess);
    std::uint32_t parsedU = 0U;
    EXPECT_EQ(InvokeRtlUnicodeStringToInteger(&uNum, 10U, &parsedU).value(), kNtSuccess);
    EXPECT_EQ(parsedU, 26340U);

    uNum.length = 0U;
    EXPECT_EQ(InvokeRtlInt64ToUnicodeString(0x123456789ULL, 16U, &uNum).value(), kNtSuccess);
    EXPECT_GT(uNum.length, 0U);

    // RtlBitmap exact bitset verification
    std::array<std::uint32_t, 4U> bmStorage{};
    RtlBitmap bm{};
    InvokeRtlInitializeBitMap(&bm, bmStorage.data(), 128U).value();
    InvokeRtlClearBits(&bm, 0U, 128U).value();
    EXPECT_EQ(InvokeRtlNumberOfSetBits(&bm).value(), 0U);
    EXPECT_EQ(InvokeRtlNumberOfClearBits(&bm).value(), 128U);
    InvokeRtlSetBits(&bm, 10U, 25U).value();
    EXPECT_EQ(InvokeRtlNumberOfSetBits(&bm).value(), 25U);
    EXPECT_EQ(InvokeRtlNumberOfClearBits(&bm).value(), 103U);
    EXPECT_NE(InvokeRtlAreBitsSet(&bm, 10U, 25U).value(), 0U);
    EXPECT_NE(InvokeRtlAreBitsClear(&bm, 40U, 40U).value(), 0U);
    EXPECT_EQ(InvokeRtlFindSetBits(&bm, 20U, 0U).value(), 10U);
    EXPECT_EQ(InvokeRtlFindClearBits(&bm, 30U, 0U).value(), 35U);
    std::uint32_t runStart = 0U;
    EXPECT_EQ(InvokeRtlFindLongestRunClear(&bm, &runStart).value(), 93U);
    EXPECT_EQ(runStart, 35U);

    // Fixed ABI RtlTimeFieldsToTime + RtlTimeToTimeFields + RtlSecondsSince1970ToTime + RtlTimeToSecondsSince1970!
    RtlTimeFields tfIn{ 2026, 12, 7, 15, 30, 45, 123, 0 };
    LARGE_INTEGER ntTime{};
    EXPECT_NE(InvokeRtlTimeFieldsToTime(&tfIn, &ntTime).value(), 0U);
    RtlTimeFields tfOut{};
    InvokeRtlTimeToTimeFields(&ntTime, &tfOut).value();
    EXPECT_EQ(tfOut.year, 2026);
    EXPECT_EQ(tfOut.month, 12);
    EXPECT_EQ(tfOut.day, 7);
    EXPECT_EQ(tfOut.hour, 15);
    EXPECT_EQ(tfOut.minute, 30);
    EXPECT_EQ(tfOut.second, 45);
    EXPECT_EQ(tfOut.milliseconds, 123);
    EXPECT_EQ(tfOut.weekday, 1);

    RtlTimeFields leap{ 2024, 2, 29, 23, 59, 59, 999, 0 };
    LARGE_INTEGER leapInstant{};
    ASSERT_EQ(InvokeRtlTimeFieldsToTime(&leap, &leapInstant).value(), 1U);
    RtlTimeFields back{};
    InvokeRtlTimeToTimeFields(&leapInstant, &back).value();
    EXPECT_EQ(back.year, leap.year);
    EXPECT_EQ(back.month, 2);
    EXPECT_EQ(back.day, 29);
    EXPECT_EQ(back.weekday, 4);
    EXPECT_EQ(back.milliseconds, 999);
    leap.year = 2023;
    EXPECT_EQ(InvokeRtlTimeFieldsToTime(&leap, &leapInstant).value(), 0U);
    leap.year = 2024;
    leap.milliseconds = 1000;
    EXPECT_EQ(InvokeRtlTimeFieldsToTime(&leap, &leapInstant).value(), 0U);

    LARGE_INTEGER epochTime{};
    InvokeRtlSecondsSince1970ToTime(1700000000U, &epochTime).value();
    std::uint32_t secBack = 0U;
    EXPECT_NE(InvokeRtlTimeToSecondsSince1970(&epochTime, &secBack).value(), 0U);
    EXPECT_EQ(secBack, 1700000000U);

    // Rtl IPv4 / IPv6 / GUID string round-trips
    const std::array<std::uint8_t, 4U> ip4In{ 192U, 0U, 2U, 42U };
    std::array<wchar_t, 32U> ip4Str{};
    EXPECT_NE(InvokeRtlIpv4AddressToStringW(ip4In.data(), ip4Str.data()).value(), nullptr);
    EXPECT_EQ(std::wstring_view(ip4Str.data()), L"192.0.2.42");
    std::array<std::uint8_t, 4U> ip4Back{};
    const wchar_t* term = nullptr;
    EXPECT_EQ(InvokeRtlIpv4StringToAddressW(ip4Str.data(), 1U, &term, ip4Back.data()).value(), kNtSuccess);
    EXPECT_EQ(ip4Back, ip4In);

    const std::array<std::uint8_t, 16U> ip6In{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1U };
    std::array<wchar_t, 64U> ip6Str{};
    EXPECT_NE(InvokeRtlIpv6AddressToStringW(ip6In.data(), ip6Str.data()).value(), nullptr);
    EXPECT_EQ(std::wstring_view(ip6Str.data()), L"::1");
    std::array<std::uint8_t, 16U> ip6Back{};
    EXPECT_EQ(InvokeRtlIpv6StringToAddressW(ip6Str.data(), &term, ip6Back.data()).value(), kNtSuccess);
    EXPECT_EQ(ip6Back, ip6In);

    constexpr GUID kTestGuid{ 0x11223344UL, 0x5566U, 0x7788U, { 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x01U } };
    UnicodeString uGuid{};
    EXPECT_EQ(InvokeRtlStringFromGUID(&kTestGuid, &uGuid).value(), kNtSuccess);
    GUID guidBack{};
    EXPECT_EQ(InvokeRtlGUIDFromString(&uGuid, &guidBack).value(), kNtSuccess);
    EXPECT_EQ(std::memcmp(&guidBack, &kTestGuid, sizeof(GUID)), 0);
    InvokeRtlFreeUnicodeString(&uGuid).value();

    // Private RtlCreateHeap / Allocate / ReAllocate / Size / Free / Destroy + CRC32 + Pointer + Clock
    void* const hHeap = InvokeRtlCreateHeap(0x00000002U /* HEAP_GROWABLE */, nullptr, 65536U, 4096U, nullptr, nullptr).value();
    ASSERT_NE(hHeap, nullptr);
    void* pMem = InvokeRtlAllocateHeap(hHeap, 0x00000008U /* HEAP_ZERO_MEMORY */, 48U).value();
    ASSERT_NE(pMem, nullptr);
    std::memset(pMem, 0x5CU, 48U);
    EXPECT_EQ(InvokeRtlSizeHeap(hHeap, 0U, pMem).value(), 48U);
    pMem = InvokeRtlReAllocateHeap(hHeap, 0x00000008U, pMem, 96U).value();
    ASSERT_NE(pMem, nullptr);
    EXPECT_EQ(InvokeRtlSizeHeap(hHeap, 0U, pMem).value(), 96U);
    EXPECT_NE(InvokeRtlFreeHeap(hHeap, 0U, pMem).value(), 0U);
    EXPECT_EQ(InvokeRtlDestroyHeap(hHeap).value(), nullptr);

    constexpr char kCrcInput[] = "123456789";
    EXPECT_EQ(InvokeRtlComputeCrc32(0U, kCrcInput, 9U).value(), 0xCBF43926U);

    int ptrTarget = 7;
    void* const encPtr = InvokeRtlEncodePointer(&ptrTarget).value();
    EXPECT_EQ(InvokeRtlDecodePointer(encPtr).value(), &ptrTarget);
    const auto peb = InvokeRtlGetCurrentPeb().value();
    ASSERT_NE(peb, nullptr);
    EXPECT_EQ(InvokeRtlGetCurrentPeb().value(), peb);

    std::uint32_t maj = 0U;
    std::uint32_t min = 0U;
    std::uint32_t bld = 0U;
    InvokeRtlGetNtVersionNumbers(&maj, &min, &bld).value();
    EXPECT_GE(maj, 10U);
    EXPECT_GE(bld & 0x0FFFFFFFU, 19041U);

    LARGE_INTEGER sysT1{};
    LARGE_INTEGER sysT2{};
    EXPECT_EQ(InvokeNtQuerySystemTime(&sysT1).value(), kNtSuccess);
    EXPECT_EQ(InvokeNtQuerySystemTime(&sysT2).value(), kNtSuccess);
    EXPECT_GE(sysT2.QuadPart, sysT1.QuadPart);
    LARGE_INTEGER pc1{};
    LARGE_INTEGER pf1{};
    EXPECT_EQ(InvokeNtQueryPerformanceCounter(&pc1, &pf1).value(), kNtSuccess);
    EXPECT_GT(pf1.QuadPart, 0LL);
}

// ---------------------------------------------------------------------------
// 14. Direct win32u.dll Syscall Round-Trips (DC, Bitmap, Pixels, Brush, Regions, Save/RestoreDC, User)
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedNativeRoundTrip, Win32uGdiRegionBitmapAndUserRoundTrip)
{
    const HDC hDc = InvokeNtGdiCreateCompatibleDC(nullptr).value();
    ASSERT_NE(hDc, nullptr);
    const HBITMAP hBmp = InvokeNtGdiCreateCompatibleBitmap(hDc, 16, 16).value();
    ASSERT_NE(hBmp, nullptr);
    const ULongPtr oldBmp = InvokeNtGdiSelectBitmap(hDc, hBmp).value();
    EXPECT_NE(oldBmp, 0U);

    const std::int32_t saved = InvokeNtGdiSaveDC(hDc).value();
    EXPECT_GT(saved, 0);
    EXPECT_GT(InvokeNtGdiGetDeviceCaps(hDc, BITSPIXEL).value(), 0);
    // A compatible memory DC may have a monochrome surface. Black and white
    // are representable exactly in either a monochrome or a color bitmap.
    EXPECT_EQ(InvokeNtGdiSetPixel(hDc, 3, 5, 0x00000000U).value(), 0x00000000U);
    EXPECT_EQ(InvokeNtGdiGetPixel(hDc, 3, 5).value(), 0x00000000U);
    EXPECT_EQ(InvokeNtGdiSetPixel(hDc, 3, 5, 0x00FFFFFFU).value(), 0x00FFFFFFU);
    EXPECT_EQ(InvokeNtGdiGetPixel(hDc, 3, 5).value(), 0x00FFFFFFU);
    EXPECT_EQ(InvokeNtGdiGetPixel(hDc, -1, -1).value(), 0xFFFFFFFFU);
    EXPECT_NE(InvokeNtGdiRestoreDC(hDc, saved).value(), 0);

    EXPECT_EQ(InvokeNtGdiSelectBitmap(hDc, std::bit_cast<void*>(oldBmp)).value(), std::bit_cast<ULongPtr>(hBmp));
    EXPECT_NE(InvokeNtGdiDeleteObjectApp(hBmp).value(), 0);
    EXPECT_NE(InvokeNtGdiDeleteObjectApp(hDc).value(), 0);

    const HBRUSH hBr = InvokeNtGdiCreateSolidBrush(0x004488CCU, nullptr).value();
    ASSERT_NE(hBr, nullptr);
    EXPECT_NE(InvokeNtGdiDeleteObjectApp(hBr).value(), 0);

    const ScopedGdiObject r1Obj{ ::CreateRectRgn(0, 0, 10, 10) };
    const ScopedGdiObject r2Obj{ ::CreateRectRgn(5, 5, 15, 15) };
    const ScopedGdiObject rDstObj{ ::CreateRectRgn(0, 0, 1, 1) };
    ASSERT_TRUE(r1Obj && r2Obj && rDstObj);
    const HRGN r1 = std::bit_cast<HRGN>(r1Obj.Get());
    const HRGN r2 = std::bit_cast<HRGN>(r2Obj.Get());
    const HRGN rDst = std::bit_cast<HRGN>(rDstObj.Get());
    EXPECT_NE(InvokeNtGdiCombineRgn(rDst, r1, r2, RGN_AND).value(), 0);
    EXPECT_NE(InvokeNtGdiPtInRegion(rDst, 7, 7).value(), 0);
    EXPECT_EQ(InvokeNtGdiPtInRegion(rDst, 1, 1).value(), 0);
    const RECT probeRect{ 6, 6, 9, 9 };
    EXPECT_NE(InvokeNtGdiRectInRegion(rDst, &probeRect).value(), 0);
    RECT box{};
    EXPECT_NE(InvokeNtGdiGetRgnBox(rDst, &box).value(), 0);
    EXPECT_EQ(box.left, 5);
    EXPECT_EQ(box.top, 5);
    EXPECT_EQ(box.right, 10);
    EXPECT_EQ(box.bottom, 10);
    EXPECT_NE(InvokeNtGdiOffsetRgn(rDst, 2, 3).value(), 0);
    EXPECT_EQ(InvokeNtGdiEqualRgn(r1, rDst).value(), 0);

    EXPECT_GT(InvokeNtUserGetDoubleClickTime().value(), 0U);
}

// ---------------------------------------------------------------------------
// 15. Extended Child-Isolated Native Termination & Win32u Tombstone Batch
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedNativeRoundTrip, ChildIsolatedNtAndTombstoneBatch)
{
    const auto rZwTerm = RunSelfChildProbe("ntdll!ZwTerminateProcess:0x1235");
    ASSERT_TRUE(rZwTerm.launched) << "launchError=" << rZwTerm.launchError;
    EXPECT_EQ(rZwTerm.exitCode, 0x1235U);

    auto runWorkerTerminate = [](const bool useZw, const std::int32_t code) -> DWORD
    {
        struct Ctx { bool zw; std::int32_t st; };
        Ctx ctx{ useZw, code };
        const ScopedWinHandle hThr{ ::CreateThread(
            nullptr, 0U,
            [](void* const p) noexcept -> DWORD
            {
                const auto* const c = std::bit_cast<const Ctx*>(p);
                const NtHandle curThr = std::bit_cast<NtHandle>(static_cast<std::intptr_t>(-2));
                if (c->zw)
                {
                    const auto failed = InvokeZwTerminateThread(curThr, static_cast<NtStatus>(c->st));
                    return failed ? static_cast<DWORD>(*failed) : ERROR_PROC_NOT_FOUND;
                }
                else
                {
                    const auto failed = InvokeNtTerminateThread(curThr, static_cast<NtStatus>(c->st));
                    return failed ? static_cast<DWORD>(*failed) : ERROR_PROC_NOT_FOUND;
                }
            },
            &ctx, 0U, nullptr) };
        if (!hThr.Valid())
        {
            return 0U;
        }
        ::WaitForSingleObject(hThr.Get(), 5000U);
        DWORD ec = 0U;
        ::GetExitCodeThread(hThr.Get(), &ec);
        return ec;
    };
    EXPECT_EQ(runWorkerTerminate(false, 91), 91U);
    EXPECT_EQ(runWorkerTerminate(true, 92), 92U);

    const auto rRtlExitP = RunSelfChildProbe("ntdll!RtlExitUserProcess:73");
    ASSERT_TRUE(rRtlExitP.launched);
    EXPECT_EQ(rRtlExitP.exitCode, 73U);

    const auto rRtlExitT = RunSelfChildProbe("ntdll!RtlExitUserThread:93", 15000U);
    ASSERT_TRUE(rRtlExitT.launched);
    EXPECT_FALSE(rRtlExitT.timedOut);
    EXPECT_EQ(rRtlExitT.exitCode, 93U);

    // These names share one retired entry in the 26340 image, except for
    // a tail-call variant. On 26100 four of the names still have live bodies.
    // Never dispatch a name that resolves to an unrelated active implementation.
    const auto reference = ResolveNtUserIsQueueAttached();
    ASSERT_TRUE(reference.has_value());
    ASSERT_NE(*reference, nullptr);
    const auto build = QueryLiveOsBuildInfo().buildNumber;
    const auto module = ::GetModuleHandleW(L"win32u.dll");
    ASSERT_NE(module, nullptr);
    constexpr std::array<const char*, 45U> retired{
        "NtCompositionInputThread",
        "NtDCompositionGetMaterialProperty",
        "NtDCompositionSetMaterialProperty",
        "NtRIMRegisterForInput",
        "NtUserAllowForegroundActivation",
        "NtUserCallHwnd",
        "NtUserCallHwndLock",
        "NtUserCallHwndLockSafe",
        "NtUserCallHwndOpt",
        "NtUserCallHwndParam",
        "NtUserCallHwndParamLock",
        "NtUserCallHwndParamLockSafe",
        "NtUserCallHwndSafe",
        "NtUserCallNoParam",
        "NtUserCallOneParam",
        "NtUserCallTwoParam",
        "NtUserCanBrokerForceForeground",
        "NtUserCheckAccessForIntegrityLevel",
        "NtUserDeferredDesktopRotation",
        "NtUserDirectedYield",
        "NtUserEnablePerMonitorMenuScaling",
        "NtUserForceMaxTouchpadSensitivityForCurrentProcess",
        "NtUserGetAltTabInfo",
        "NtUserGetInternalWindowPos",
        "NtUserGetPrecisionTouchPadConfiguration",
        "NtUserGetSuppressedWindowActions",
        "NtUserInitTask",
        "NtUserInitializePointerDeviceInjection",
        "NtUserInitializePointerDeviceInjectionEx",
        "NtUserInternalStartMoveSize",
        "NtUserIsQueueAttached",
        "NtUserPromotePrimaryPointerToDrag",
        "NtUserQuerySendMessage",
        "NtUserRegisterPrecisionTouchpadWindow",
        "NtUserRegisterShellPTPListener",
        "NtUserRegisterUserHungAppHandlers",
        "NtUserSetCursorContents",
        "NtUserSetFallbackForeground",
        "NtUserSetPrecisionTouchPadConfiguration",
        "NtUserSetWindowArrangement",
        "NtUserSuppressWindowActions",
        "NtUserWOWCleanup",
        "NtUserWOWModuleUnload",
        "NtUserWaitForMsgAndEvent",
        "NtUserYieldTask",
    };
    for (const char* name : retired)
    {
        SCOPED_TRACE(name);
        const auto resolved = ::GetProcAddress(module, name);
        ASSERT_NE(resolved, nullptr);
        const std::string_view symbol{ name };
        if (std::bit_cast<std::uintptr_t>(resolved) != std::bit_cast<std::uintptr_t>(*reference))
        {
            if (build == 26100U && (symbol == "NtUserDeferredDesktopRotation" || symbol == "NtUserGetAltTabInfo"
                || symbol == "NtUserPromotePrimaryPointerToDrag" || symbol == "NtUserQuerySendMessage"))
            {
                // The 26100 PE table identifies a syscall for each of these four exports.
                // None is called through the parameterless retired-entry ABI.
                continue;
            }
            ASSERT_EQ(symbol, "NtUserDeferredDesktopRotation");
            ASSERT_EQ(build, 26340U);
            ASSERT_EQ(std::bit_cast<std::uintptr_t>(resolved) - std::bit_cast<std::uintptr_t>(module), 0x1040U);
        }
        const std::string spec = std::string("win32u_tombstone!") + name;
        for (int invocation = 0; invocation < 2; ++invocation)
        {
            const auto result = RunSelfChildProbe(spec.c_str());
            ASSERT_TRUE(result.launched);
            ASSERT_FALSE(result.timedOut);
            EXPECT_EQ(result.exitCode, kStatusFailFastException);
        }
    }
}

// ---------------------------------------------------------------------------
// 16. Extended NT SetInformation & Directory Enum Upper-Bound Sweeps (+11 NT enums -> 44 NT total!)
// ---------------------------------------------------------------------------
TEST(Func_InstrumentedNativeEnumDrift, SetAndDirectoryNtInfoClassUpperBounds)
{
    ScopedTempDir dir{ L"cbnt_nt_setenum" };
    ScopedTempFile f{ dir, L"f.bin", "CBNT" };
    const ScopedWinHandle hf = f.OpenReadWrite();
    ASSERT_TRUE(hf.Valid());
    const ScopedWinHandle hJob{ ::CreateJobObjectW(nullptr, nullptr) };
    ASSERT_TRUE(hJob.Valid());
    HANDLE hTokRaw = nullptr;
    ASSERT_NE(::OpenProcessToken(::GetCurrentProcess(), TOKEN_QUERY, &hTokRaw), 0);
    const ScopedWinHandle hTok{ hTokRaw };

    // 34. FileInformationClass (NtSetInformationFile, max = 82)
    {
        const auto s = SweepNtEnumUpperBound(
            "FileInformationClass_Set", "ntdll!NtSetInformationFile", 85U, 6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t*, void* const ctx) noexcept -> std::uint32_t
            {
                IoStatusBlock iosb{};
                const auto r = InvokeNtSetInformationFile(std::bit_cast<NtHandle>(ctx), &iosb, buf, sz, static_cast<FileInformationClass>(cls));
                return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000003U;
            },
            hf.Get());
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 35. FsInformationClass (NtSetVolumeInformationFile, max = 20)
    {
        const auto s = SweepNtEnumUpperBound(
            "FsInformationClass_Set", "ntdll!NtSetVolumeInformationFile", 22U, 6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t*, void* const ctx) noexcept -> std::uint32_t
            {
                IoStatusBlock iosb{};
                const auto r = InvokeNtSetVolumeInformationFile(std::bit_cast<NtHandle>(ctx), &iosb, buf, sz, static_cast<FsInformationClass>(cls));
                return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000003U;
            },
            hf.Get());
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 36. ProcessInfoClass (NtSetInformationProcess, max = 122)
    {
        const auto s = SweepNtEnumUpperBound(
            "ProcessInfoClass_Set", "ntdll!NtSetInformationProcess", 126U, 6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t*, void*) noexcept -> std::uint32_t
            {
                const NtHandle badH = std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(0x12345678ULL));
                const auto r = InvokeNtSetInformationProcess(badH, static_cast<ProcessInfoClass>(cls), buf, sz);
                return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000003U;
            },
            nullptr);
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 37. ThreadInfoClass (NtSetInformationThread, max = 65)
    {
        const auto s = SweepNtEnumUpperBound(
            "ThreadInfoClass_Set", "ntdll!NtSetInformationThread", 68U, 6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t*, void*) noexcept -> std::uint32_t
            {
                const NtHandle badH = std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(0x12345678ULL));
                const auto r = InvokeNtSetInformationThread(badH, static_cast<ThreadInfoClass>(cls), buf, sz);
                return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000003U;
            },
            nullptr);
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 38. ObjectInformationClass (NtSetInformationObject, max = 8)
    {
        const auto s = SweepNtEnumUpperBound(
            "ObjectInformationClass_Set", "ntdll!NtSetInformationObject", 10U, 6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t*, void* const ctx) noexcept -> std::uint32_t
            {
                const auto r = InvokeNtSetInformationObject(std::bit_cast<NtHandle>(ctx), static_cast<ObjectInformationClass>(cls), buf, sz);
                return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000003U;
            },
            hJob.Get());
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 39. JobObjectInformationClass (NtSetInformationJobObject, max = 52)
    {
        const auto s = SweepNtEnumUpperBound(
            "JobObjectInformationClass_Set", "ntdll!NtSetInformationJobObject", 54U, 6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t*, void* const ctx) noexcept -> std::uint32_t
            {
                const auto r = InvokeNtSetInformationJobObject(std::bit_cast<NtHandle>(ctx), static_cast<JobObjectInformationClass>(cls), buf, sz);
                return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000003U;
            },
            hJob.Get());
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 40. TokenInformationClass (NtSetInformationToken, max = 58 / MaxTokenInfoClass = 59)
    {
        const auto s = SweepNtEnumUpperBound(
            "TokenInformationClass_Set", "ntdll!NtSetInformationToken", 59U, 6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t*, void* const ctx) noexcept -> std::uint32_t
            {
                const auto r = InvokeNtSetInformationToken(std::bit_cast<NtHandle>(ctx), static_cast<TokenInformationClass>(cls), buf, sz);
                return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000003U;
            },
            hTok.Get());
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 41. TransactionInformationClass (NtSetInformationTransaction, max = 6)
    {
        const auto s = SweepNtEnumUpperBound(
            "TransactionInformationClass_Set", "ntdll!NtSetInformationTransaction", 8U, 6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t*, void*) noexcept -> std::uint32_t
            {
                const NtHandle badH = std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(0x12345678ULL));
                const auto r = InvokeNtSetInformationTransaction(badH, static_cast<TransactionInformationClass>(cls), buf, sz);
                return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000003U;
            },
            nullptr);
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 42. TransactionManagerInformationClass (NtSetInformationTransactionManager, max = 8)
    {
        const auto s = SweepNtEnumUpperBound(
            "TransactionManagerInformationClass_Set", "ntdll!NtSetInformationTransactionManager", 10U, 6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t*, void*) noexcept -> std::uint32_t
            {
                const NtHandle badH = std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(0x12345678ULL));
                const auto r = InvokeNtSetInformationTransactionManager(badH, static_cast<TransactionManagerInformationClass>(cls), buf, sz);
                return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000003U;
            },
            nullptr);
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 43. ResourceManagerInformationClass (NtSetInformationResourceManager, max = 4)
    {
        const auto s = SweepNtEnumUpperBound(
            "ResourceManagerInformationClass_Set", "ntdll!NtSetInformationResourceManager", 6U, 6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t*, void*) noexcept -> std::uint32_t
            {
                const NtHandle badH = std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(0x12345678ULL));
                const auto r = InvokeNtSetInformationResourceManager(badH, static_cast<ResourceManagerInformationClass>(cls), buf, sz);
                return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000003U;
            },
            nullptr);
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 44. EnlistmentInformationClass (NtSetInformationEnlistment, max = 4)
    {
        const auto s = SweepNtEnumUpperBound(
            "EnlistmentInformationClass_Set", "ntdll!NtSetInformationEnlistment", 6U, 6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t*, void*) noexcept -> std::uint32_t
            {
                const NtHandle badH = std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(0x12345678ULL));
                const auto r = InvokeNtSetInformationEnlistment(badH, static_cast<EnlistmentInformationClass>(cls), buf, sz);
                return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000003U;
            },
            nullptr);
        EXPECT_EQ(s.probedCount, 6U);
    }

    // 45. Directory FileInformationClass (NtQueryDirectoryFile, max = 82)
    {
        const ScopedWinHandle hDir{ ::CreateFileW(
            dir.Path().c_str(),
            FILE_LIST_DIRECTORY | SYNCHRONIZE,
            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
            nullptr,
            OPEN_EXISTING,
            FILE_FLAG_BACKUP_SEMANTICS,
            nullptr) };
        ASSERT_TRUE(hDir.Valid());
        const auto s = SweepNtEnumUpperBound(
            "DirectoryFileInformationClass", "ntdll!NtQueryDirectoryFile", 85U, 6U,
            [](const std::uint32_t cls, void* const buf, const std::uint32_t sz, std::uint32_t*, void* const ctx) noexcept -> std::uint32_t
            {
                IoStatusBlock iosb{};
                const auto r = InvokeNtQueryDirectoryFile(
                    std::bit_cast<NtHandle>(ctx), nullptr, nullptr, nullptr, &iosb, buf, sz,
                    static_cast<FileInformationClass>(cls), 1U, nullptr, 1U);
                return r.has_value() ? static_cast<std::uint32_t>(*r) : 0xC0000003U;
            },
            hDir.Get());
        EXPECT_EQ(s.probedCount, 6U);
    }
}

} // namespace CbNt::Native::Tests
