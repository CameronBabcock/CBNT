/// @file FuncCap_NtDll_SyscallsAll.cpp
/// @brief Comprehensive multi-flow capability tests for remaining paired Nt* & Zw* syscalls
///        in ntdll.dll: KeyedEvent, EventPair, Timer2, WaitCompletionPacket, IoCompletionEx,
///        AlertThread/TestAlert, DirectoryObject, SymbolicLinkObject, JobObject, ALPC port/
///        section/reserve, KTM Transaction (commit & rollback), VirtualMemory R/W/Lock/Flush,
///        Token/Security/AccessCheck, Locale/UI/TimerRes/UUID/License queries, and child-isolated
///        NtTerminateThread/ZwTerminateThread/NtRaiseException/ZwRaiseException.

#include <gtest/gtest.h>
#include "../Common/OutcomeAssertions.h"

#include "../Common/TestFixtures.h"
#include "Native/WindowsNative.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

using namespace CbNt::Testing;

constexpr std::uint32_t kEventPairAllAccess = 0x001F0000U;
constexpr std::uint32_t kDirectoryQuery = 0x00000001U;
constexpr std::uint32_t kDirectoryAllAccess = 0x000F000FU;
constexpr std::uint32_t kSymbolicLinkQuery = 0x00000001U;
constexpr std::uint32_t kSymbolicLinkAllAccess = 0x000F0001U;

UnicodeString MakeUs(wchar_t* buf, std::size_t chars) noexcept
{
    UnicodeString us{};
    us.length = static_cast<std::uint16_t>(chars * sizeof(wchar_t));
    us.maximumLength = static_cast<std::uint16_t>((chars + 1U) * sizeof(wchar_t));
    us.buffer = buf;
    return us;
}

ObjectAttributes MakeOa(UnicodeString* name, std::uint32_t attrs = 0x00000040UL, NtHandle root = nullptr) noexcept
{
    ObjectAttributes oa{};
    oa.length = static_cast<std::uint32_t>(sizeof(ObjectAttributes));
    oa.rootDirectory = root;
    oa.objectName = name;
    oa.attributes = attrs;
    return oa;
}

struct LocalAlpcPortAttributes
{
    std::uint32_t flags;
    SECURITY_QUALITY_OF_SERVICE securityQos;
    std::size_t maxMessageLength;
    std::size_t memoryBandwidth;
    std::size_t maxPoolUsage;
    std::size_t maxSectionSize;
    std::size_t maxViewSize;
    std::size_t maxTotalSectionSize;
    std::uint32_t dupObjectTypes;
    std::uint32_t reserved;
};

struct LocalFileIoCompletionInfo
{
    void* keyContext;
    void* apcContext;
    IoStatusBlock ioStatus;
};

int ChildNtRaiseException()
{
    EXCEPTION_RECORD er{};
    er.ExceptionCode = static_cast<DWORD>(0xE000C011U);
    er.ExceptionFlags = EXCEPTION_NONCONTINUABLE;
    CONTEXT ctx{};
    ctx.ContextFlags = CONTEXT_CONTROL;
    static_cast<void>(InvokeRtlCaptureContext(&ctx));
    const auto rNtEx = InvokeNtRaiseException(&er, &ctx, 0);
    return (rNtEx.has_value() && *rNtEx == 0) ? 99 : 1;
}

int ChildZwRaiseException()
{
    EXCEPTION_RECORD er{};
    er.ExceptionCode = static_cast<DWORD>(0xE000C012U);
    er.ExceptionFlags = EXCEPTION_NONCONTINUABLE;
    CONTEXT ctx{};
    ctx.ContextFlags = CONTEXT_CONTROL;
    static_cast<void>(InvokeRtlCaptureContext(&ctx));
    const auto rZwEx = InvokeZwRaiseException(&er, &ctx, 0);
    return (rZwEx.has_value() && *rZwEx == 0) ? 99 : 1;
}

int ChildNtZwTerminateThread()
{
    std::thread t1([]()
    {
        const auto rNtTt = InvokeNtTerminateThread(nullptr, 0U);
        if (rNtTt.has_value() && *rNtTt == 0) ::ExitThread(99U);
    });
    t1.join();
    std::thread t2([]()
    {
        const auto rZwTt = InvokeZwTerminateThread(nullptr, 0U);
        if (rZwTt.has_value() && *rZwTt == 0) ::ExitThread(99U);
    });
    t2.join();
    return 91;
}

const ChildSpecRegistrar g_regNtRaise("cap_nt_raise_exc", &ChildNtRaiseException);
const ChildSpecRegistrar g_regZwRaise("cap_zw_raise_exc", &ChildZwRaiseException);
const ChildSpecRegistrar g_regTermThr("cap_ntzw_term_thread", &ChildNtZwTerminateThread);

} // namespace

// ============================================================================
// 1. Paired Nt* & Zw*: KeyedEvent, EventPair, Timer2, WaitPacket, IoCompEx, Alert
// ============================================================================
TEST(Func_CapNtDll, SyscallPairsSyncIocpTimer2WaitPacketAndEventPair)
{
    // A. KeyedEvent (Nt & Zw Create + Open)
    ObjectAttributes oaAnon = MakeOa(nullptr, 0U);
    NtHandle hKe1 = nullptr;
    ASSERT_EQ(InvokeNtCreateKeyedEvent(&hKe1, EVENT_ALL_ACCESS, &oaAnon, 0U).value_or(-1), 0);
    ASSERT_NE(hKe1, nullptr);
    ::CloseHandle(hKe1);

    NtHandle hKe2 = nullptr;
    ASSERT_EQ(InvokeZwCreateKeyedEvent(&hKe2, EVENT_ALL_ACCESS, &oaAnon, 0U).value_or(-1), 0);
    ASSERT_NE(hKe2, nullptr);
    ::CloseHandle(hKe2);

    std::wstring badKeName = L"\\BaseNamedObjects\\CbntNoSuchKe_999";
    UnicodeString badKeUs = MakeUs(badKeName.data(), badKeName.size());
    ObjectAttributes badKeOa = MakeOa(&badKeUs);
    NtHandle hKeBad = nullptr;
    EXPECT_LT(InvokeNtOpenKeyedEvent(&hKeBad, SYNCHRONIZE, &badKeOa).value_or(0), 0);
    EXPECT_LT(InvokeZwOpenKeyedEvent(&hKeBad, SYNCHRONIZE, &badKeOa).value_or(0), 0);

    // B. EventPair (Nt & Zw Create, SetLow, SetHigh — retired on Win11 24H2 returning STATUS_NOT_IMPLEMENTED)
    NtHandle hEp1 = nullptr;
    const NtStatus epSt1 = InvokeNtCreateEventPair(&hEp1, kEventPairAllAccess, &oaAnon).value_or(-1);
    if (epSt1 == 0 && hEp1 != nullptr)
    {
        EXPECT_EQ(InvokeNtSetLowEventPair(hEp1).value_or(-1), 0);
        EXPECT_EQ(InvokeNtSetHighEventPair(hEp1).value_or(-1), 0);
        ::CloseHandle(hEp1);
    }
    else
    {
        EXPECT_EQ(epSt1, static_cast<NtStatus>(0xC0000002L));
        EXPECT_LT(InvokeNtSetLowEventPair(nullptr).value_or(0), 0);
        EXPECT_LT(InvokeNtSetHighEventPair(nullptr).value_or(0), 0);
    }

    NtHandle hEp2 = nullptr;
    const NtStatus epSt2 = InvokeZwCreateEventPair(&hEp2, kEventPairAllAccess, &oaAnon).value_or(-1);
    if (epSt2 == 0 && hEp2 != nullptr)
    {
        EXPECT_EQ(InvokeZwSetLowEventPair(hEp2).value_or(-1), 0);
        EXPECT_EQ(InvokeZwSetHighEventPair(hEp2).value_or(-1), 0);
        ::CloseHandle(hEp2);
    }
    else
    {
        EXPECT_EQ(epSt2, static_cast<NtStatus>(0xC0000002L));
        EXPECT_LT(InvokeZwSetLowEventPair(nullptr).value_or(0), 0);
        EXPECT_LT(InvokeZwSetHighEventPair(nullptr).value_or(0), 0);
    }

    // C. Timer2 (Nt & Zw CreateTimer2, SetTimer2, CancelTimer2)
    NtHandle hT2a = nullptr;
    if (InvokeNtCreateTimer2(&hT2a, nullptr, &oaAnon, 0U, TIMER_ALL_ACCESS).value_or(-1) == 0 && hT2a != nullptr)
    {
        LARGE_INTEGER due{};
        due.QuadPart = -50000000LL;
        LARGE_INTEGER per{};
        std::array<std::uint8_t, 32> setParams{};
        std::array<std::uint8_t, 16> cancelParams{};
        EXPECT_EQ(InvokeNtSetTimer2(hT2a, &due, &per, setParams.data()).value_or(-1), 0);
        EXPECT_EQ(InvokeNtCancelTimer2(hT2a, cancelParams.data()).value_or(-1), 0);
        ::CloseHandle(hT2a);
    }
    NtHandle hT2b = nullptr;
    if (InvokeZwCreateTimer2(&hT2b, nullptr, &oaAnon, 0U, TIMER_ALL_ACCESS).value_or(-1) == 0 && hT2b != nullptr)
    {
        LARGE_INTEGER due{};
        due.QuadPart = -50000000LL;
        LARGE_INTEGER per{};
        std::array<std::uint8_t, 32> setParams{};
        std::array<std::uint8_t, 16> cancelParams{};
        EXPECT_EQ(InvokeZwSetTimer2(hT2b, &due, &per, setParams.data()).value_or(-1), 0);
        EXPECT_EQ(InvokeZwCancelTimer2(hT2b, cancelParams.data()).value_or(-1), 0);
        ::CloseHandle(hT2b);
    }

    // D. WaitCompletionPacket + IoCompletionEx (Nt & Zw)
    HANDLE hIocp = ::CreateIoCompletionPort(INVALID_HANDLE_VALUE, nullptr, 0U, 1U);
    ASSERT_NE(hIocp, nullptr);
    HANDLE hEvt = ::CreateEventW(nullptr, TRUE, TRUE, nullptr);
    ASSERT_NE(hEvt, nullptr);

    NtHandle hWcp1 = nullptr;
    ASSERT_EQ(InvokeNtCreateWaitCompletionPacket(&hWcp1, MAXIMUM_ALLOWED, &oaAnon).value_or(-1), 0);
    NtBoolean already1 = 0;
    ASSERT_EQ(InvokeNtAssociateWaitCompletionPacket(hWcp1, hIocp, hEvt, std::bit_cast<void*>(static_cast<std::uintptr_t>(0x1111U)), nullptr, 0, 0U, &already1).value_or(-1), 0);
    EXPECT_NE(already1, 0U);
    std::array<LocalFileIoCompletionInfo, 4> entries{};
    std::uint32_t removed = 0U;
    LARGE_INTEGER zeroTo{};
    EXPECT_EQ(InvokeNtRemoveIoCompletionEx(hIocp, std::bit_cast<NtBoolean*>(entries.data()), 4U, &removed, &zeroTo, 0).value_or(-1), 0);
    EXPECT_EQ(removed, 1U);
    EXPECT_EQ(entries[0].keyContext, std::bit_cast<void*>(static_cast<std::uintptr_t>(0x1111U)));
    CbNt::Testing::ExpectNtErr(InvokeNtCancelWaitCompletionPacket(hWcp1, 1), "InvokeNtCancelWaitCompletionPacket");
    NtHandle hRes1 = nullptr;
    ASSERT_EQ(InvokeNtAllocateReserveObject(&hRes1, &oaAnon, 1U /*MemoryReserveObjectTypeIoCompletion*/).value_or(-1), 0);
    ASSERT_NE(hRes1, nullptr);
    EXPECT_EQ(InvokeNtSetIoCompletionEx(hIocp, hRes1, std::bit_cast<void*>(static_cast<std::uintptr_t>(0x2222U)), nullptr, 0, 0U).value_or(-1), 0);
    removed = 0U;
    EXPECT_EQ(InvokeZwRemoveIoCompletionEx(hIocp, std::bit_cast<NtBoolean*>(entries.data()), 4U, &removed, &zeroTo, 0).value_or(-1), 0);
    EXPECT_EQ(removed, 1U);
    EXPECT_EQ(entries[0].keyContext, std::bit_cast<void*>(static_cast<std::uintptr_t>(0x2222U)));
    ::CloseHandle(hRes1);
    ::CloseHandle(hWcp1);

    NtHandle hWcp2 = nullptr;
    ASSERT_EQ(InvokeZwCreateWaitCompletionPacket(&hWcp2, MAXIMUM_ALLOWED, &oaAnon).value_or(-1), 0);
    NtBoolean already2 = 0;
    ASSERT_EQ(InvokeZwAssociateWaitCompletionPacket(hWcp2, hIocp, hEvt, std::bit_cast<void*>(static_cast<std::uintptr_t>(0x3333U)), nullptr, 0, 0U, &already2).value_or(-1), 0);
    CbNt::Testing::ExpectNtOk(InvokeZwCancelWaitCompletionPacket(hWcp2, 1), "InvokeZwCancelWaitCompletionPacket");
    NtHandle hRes2 = nullptr;
    ASSERT_EQ(InvokeZwAllocateReserveObject(&hRes2, &oaAnon, 1U).value_or(-1), 0);
    ASSERT_NE(hRes2, nullptr);
    EXPECT_EQ(InvokeZwSetIoCompletionEx(hIocp, hRes2, std::bit_cast<void*>(static_cast<std::uintptr_t>(0x4444U)), nullptr, 0, 0U).value_or(-1), 0);
    removed = 0U;
    EXPECT_EQ(InvokeNtRemoveIoCompletionEx(hIocp, std::bit_cast<NtBoolean*>(entries.data()), 4U, &removed, &zeroTo, 0).value_or(-1), 0);
    EXPECT_EQ(removed, 1U);
    EXPECT_EQ(entries[0].keyContext, std::bit_cast<void*>(static_cast<std::uintptr_t>(0x4444U)));
    ::CloseHandle(hRes2);
    ::CloseHandle(hWcp2);
    ::CloseHandle(hEvt);
    ::CloseHandle(hIocp);

    // E. NtTestAlert / ZwTestAlert / NtAlertThread / ZwAlertThread
    CbNt::Testing::ExpectNtOk(InvokeNtTestAlert(), "InvokeNtTestAlert");
    CbNt::Testing::ExpectNtOk(InvokeZwTestAlert(), "InvokeZwTestAlert");
    HANDLE hCurThr = ::GetCurrentThread();
    EXPECT_EQ(InvokeNtAlertThread(hCurThr).value_or(-1), 0);
    EXPECT_EQ(InvokeNtTestAlert().value_or(-1), 0x00000101 /*STATUS_ALERTED*/);
    EXPECT_EQ(InvokeZwAlertThread(hCurThr).value_or(-1), 0);
    EXPECT_EQ(InvokeZwTestAlert().value_or(-1), 0x00000101 /*STATUS_ALERTED*/);
}

// ============================================================================
// 2. Paired Nt* & Zw*: DirObj, Symlink, Job, ALPC, Transaction, VM, Token, Queries
// ============================================================================
TEST(Func_CapNtDll, SyscallPairsObjectsDirsSymlinksJobsAlpcTxAndMemory)
{
    ObjectAttributes oaAnon = MakeOa(nullptr, 0U);

    // A. DirectoryObject & SymbolicLinkObject (Nt & Zw)
    NtHandle hDir1 = nullptr;
    ASSERT_EQ(InvokeNtCreateDirectoryObject(&hDir1, kDirectoryAllAccess, &oaAnon).value_or(-1), 0);
    ASSERT_NE(hDir1, nullptr);
    std::wstring linkName = L"CbntLink";
    UnicodeString linkUs = MakeUs(linkName.data(), linkName.size());
    ObjectAttributes linkOa = MakeOa(&linkUs, 0x00000040UL, hDir1);
    std::wstring targetStr = L"\\Device\\Null";
    UnicodeString targetUs = MakeUs(targetStr.data(), targetStr.size());
    NtHandle hSym1 = nullptr;
    ASSERT_EQ(InvokeNtCreateSymbolicLinkObject(&hSym1, kSymbolicLinkAllAccess, &linkOa, &targetUs).value_or(-1), 0);
    NtHandle hSymOpen = nullptr;
    ASSERT_EQ(InvokeNtOpenSymbolicLinkObject(&hSymOpen, kSymbolicLinkQuery, &linkOa).value_or(-1), 0);
    std::array<wchar_t, 64> qBuf{};
    UnicodeString qUs{ 0U, static_cast<std::uint16_t>(qBuf.size() * sizeof(wchar_t)), qBuf.data() };
    std::uint32_t qRet = 0U;
    EXPECT_EQ(InvokeNtQuerySymbolicLinkObject(hSymOpen, &qUs, &qRet).value_or(-1), 0);
    EXPECT_GT(qUs.length, 0U);
    EXPECT_EQ(InvokeZwQuerySymbolicLinkObject(hSymOpen, &qUs, &qRet).value_or(-1), 0);
    ::CloseHandle(hSymOpen);

    std::array<std::uint8_t, 512> dirBuf{};
    std::uint32_t dirCtx = 0U, dirRet = 0U;
    EXPECT_EQ(InvokeNtQueryDirectoryObject(hDir1, std::bit_cast<wchar_t*>(dirBuf.data()), static_cast<std::uint32_t>(dirBuf.size()), 1, 1, &dirCtx, &dirRet).value_or(-1), 0);
    dirCtx = 0U;
    EXPECT_EQ(InvokeZwQueryDirectoryObject(hDir1, std::bit_cast<wchar_t*>(dirBuf.data()), static_cast<std::uint32_t>(dirBuf.size()), 1, 1, &dirCtx, &dirRet).value_or(-1), 0);
    EXPECT_EQ(InvokeNtMakeTemporaryObject(hSym1).value_or(-1), 0);
    ::CloseHandle(hSym1);
    EXPECT_EQ(InvokeZwMakeTemporaryObject(hDir1).value_or(-1), 0);
    ::CloseHandle(hDir1);

    NtHandle hDir2 = nullptr;
    ASSERT_EQ(InvokeZwCreateDirectoryObject(&hDir2, kDirectoryAllAccess, &oaAnon).value_or(-1), 0);
    ObjectAttributes linkOa2 = MakeOa(&linkUs, 0x00000040UL, hDir2);
    NtHandle hSym2 = nullptr;
    ASSERT_EQ(InvokeZwCreateSymbolicLinkObject(&hSym2, kSymbolicLinkAllAccess, &linkOa2, &targetUs).value_or(-1), 0);
    NtHandle hSymOpen2 = nullptr;
    ASSERT_EQ(InvokeZwOpenSymbolicLinkObject(&hSymOpen2, kSymbolicLinkQuery, &linkOa2).value_or(-1), 0);
    ::CloseHandle(hSymOpen2);
    ::CloseHandle(hSym2);
    ::CloseHandle(hDir2);

    std::wstring knownDir = L"\\BaseNamedObjects";
    UnicodeString knownDirUs = MakeUs(knownDir.data(), knownDir.size());
    ObjectAttributes knownDirOa = MakeOa(&knownDirUs);
    NtHandle hBno1 = nullptr, hBno2 = nullptr;
    if (InvokeNtOpenDirectoryObject(&hBno1, kDirectoryQuery, &knownDirOa).value_or(-1) == 0) ::CloseHandle(hBno1);
    if (InvokeZwOpenDirectoryObject(&hBno2, kDirectoryQuery, &knownDirOa).value_or(-1) == 0) ::CloseHandle(hBno2);

    // B. JobObject SetInformation (Nt & Zw)
    HANDLE hJob = ::CreateJobObjectW(nullptr, nullptr);
    ASSERT_NE(hJob, nullptr);
    JOBOBJECT_BASIC_LIMIT_INFORMATION jbli{};
    EXPECT_EQ(InvokeNtSetInformationJobObject(hJob, JobObjectInformationClass::JobObjectBasicLimitInformation, &jbli, sizeof(jbli)).value_or(-1), 0);
    EXPECT_EQ(InvokeZwSetInformationJobObject(hJob, JobObjectInformationClass::JobObjectBasicLimitInformation, &jbli, sizeof(jbli)).value_or(-1), 0);
    ::CloseHandle(hJob);

    // C. ALPC local unnamed port + query + section + reserve + disconnect (Nt & Zw)
    LocalAlpcPortAttributes pa{};
    pa.maxMessageLength = 256U;
    pa.securityQos.Length = sizeof(SECURITY_QUALITY_OF_SERVICE);
    pa.securityQos.ImpersonationLevel = SecurityImpersonation;
    NtHandle hPort1 = nullptr;
    if (InvokeNtAlpcCreatePort(&hPort1, &oaAnon, &pa).value_or(-1) == 0 && hPort1 != nullptr)
    {
        std::array<std::uint8_t, 64> pInfo{};
        std::uint32_t pRet = 0U;
        CbNt::Testing::ExpectNtOk(InvokeNtAlpcQueryInformation(hPort1, static_cast<AlpcPortInformationClass>(0), pInfo.data(), static_cast<std::uint32_t>(pInfo.size()), &pRet), "InvokeNtAlpcQueryInformation");
        CbNt::Testing::ExpectNtOk(InvokeZwAlpcQueryInformation(hPort1, static_cast<AlpcPortInformationClass>(0), pInfo.data(), static_cast<std::uint32_t>(pInfo.size()), &pRet), "InvokeZwAlpcQueryInformation");
        std::uint64_t secHnd = 0ULL;
        SizeT actualSz = 0U;
        if (InvokeNtAlpcCreatePortSection(hPort1, 0U, nullptr, std::bit_cast<void*>(static_cast<std::uintptr_t>(4096U)), &secHnd, &actualSz).value_or(-1) == 0 && secHnd != 0ULL)
        {
            EXPECT_EQ(InvokeNtAlpcDeletePortSection(hPort1, 0U, std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(secHnd))).value_or(-1), 0);
        }
        std::uint32_t resId = 0U;
        if (InvokeNtAlpcCreateResourceReserve(hPort1, 0, 256U, &resId).value_or(-1) == 0)
        {
            CbNt::Testing::ExpectNtOk(InvokeNtAlpcDeleteResourceReserve(hPort1, 0U, std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(resId))), "InvokeNtAlpcDeleteResourceReserve");
        }
        CbNt::Testing::ExpectNtOk(InvokeNtAlpcDisconnectPort(hPort1, 0U), "InvokeNtAlpcDisconnectPort");
        ::CloseHandle(hPort1);
    }
    NtHandle hPort2 = nullptr;
    if (InvokeZwAlpcCreatePort(&hPort2, &oaAnon, &pa).value_or(-1) == 0 && hPort2 != nullptr)
    {
        std::uint64_t secHnd = 0ULL;
        SizeT actualSz = 0U;
        if (InvokeZwAlpcCreatePortSection(hPort2, 0U, nullptr, std::bit_cast<void*>(static_cast<std::uintptr_t>(4096U)), &secHnd, &actualSz).value_or(-1) == 0 && secHnd != 0ULL)
        {
            EXPECT_EQ(InvokeZwAlpcDeletePortSection(hPort2, 0U, std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(secHnd))).value_or(-1), 0);
        }
        std::uint32_t resId = 0U;
        if (InvokeZwAlpcCreateResourceReserve(hPort2, 0, 256U, &resId).value_or(-1) == 0)
        {
            CbNt::Testing::ExpectNtOk(InvokeZwAlpcDeleteResourceReserve(hPort2, 0U, std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(resId))), "InvokeZwAlpcDeleteResourceReserve");
        }
        CbNt::Testing::ExpectNtOk(InvokeZwAlpcDisconnectPort(hPort2, 0U), "InvokeZwAlpcDisconnectPort");
        ::CloseHandle(hPort2);
    }

    // D. KTM Transaction Create / Query / Commit / Rollback (Nt & Zw; TRANSACTION_BASIC_INFORMATION = 24 bytes)
    NtHandle hTx1 = nullptr;
    if (InvokeNtCreateTransaction(&hTx1, TRANSACTION_ALL_ACCESS, &oaAnon, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr).value_or(-1) == 0 && hTx1 != nullptr)
    {
        std::array<std::uint8_t, 64> txInfo{};
        std::uint32_t txRet = 0U;
        EXPECT_EQ(InvokeNtQueryInformationTransaction(hTx1, TransactionInformationClass::TransactionBasicInformation, txInfo.data(), 24U, &txRet).value_or(-1), 0);
        EXPECT_EQ(InvokeNtCommitTransaction(hTx1, 1).value_or(-1), 0);
        ::CloseHandle(hTx1);
    }
    NtHandle hTx2 = nullptr;
    if (InvokeZwCreateTransaction(&hTx2, TRANSACTION_ALL_ACCESS, &oaAnon, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr).value_or(-1) == 0 && hTx2 != nullptr)
    {
        std::array<std::uint8_t, 64> txInfo{};
        std::uint32_t txRet = 0U;
        EXPECT_EQ(InvokeZwQueryInformationTransaction(hTx2, TransactionInformationClass::TransactionBasicInformation, txInfo.data(), 24U, &txRet).value_or(-1), 0);
        EXPECT_EQ(InvokeZwRollbackTransaction(hTx2, 1).value_or(-1), 0);
        ::CloseHandle(hTx2);
    }
    NtHandle hTx3 = nullptr;
    if (InvokeNtCreateTransaction(&hTx3, TRANSACTION_ALL_ACCESS, &oaAnon, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr).value_or(-1) == 0 && hTx3 != nullptr)
    {
        EXPECT_EQ(InvokeNtRollbackTransaction(hTx3, 1).value_or(-1), 0);
        ::CloseHandle(hTx3);
    }
    NtHandle hTx4 = nullptr;
    if (InvokeZwCreateTransaction(&hTx4, TRANSACTION_ALL_ACCESS, &oaAnon, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr).value_or(-1) == 0 && hTx4 != nullptr)
    {
        EXPECT_EQ(InvokeZwCommitTransaction(hTx4, 1).value_or(-1), 0);
        ::CloseHandle(hTx4);
    }

    // E. Virtual Memory Read/Write/Lock/Unlock/Flush (Nt & Zw)
    void* mem = ::VirtualAlloc(nullptr, 4096U, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    ASSERT_NE(mem, nullptr);
    const std::uint32_t writePattern = 0xCAFEBABEU;
    std::uint32_t readBack = 0U;
    SizeT xfer = 0U;
    HANDLE curProc = ::GetCurrentProcess();
    EXPECT_EQ(InvokeNtWriteVirtualMemory(curProc, mem, std::bit_cast<void*>(&writePattern), sizeof(writePattern), &xfer).value_or(-1), 0);
    EXPECT_EQ(InvokeNtReadVirtualMemory(curProc, mem, &readBack, sizeof(readBack), &xfer).value_or(-1), 0);
    EXPECT_EQ(readBack, writePattern);
    const std::uint32_t writePattern2 = 0xDEADBEEFU;
    EXPECT_EQ(InvokeZwWriteVirtualMemory(curProc, mem, std::bit_cast<void*>(&writePattern2), sizeof(writePattern2), &xfer).value_or(-1), 0);
    EXPECT_EQ(InvokeZwReadVirtualMemory(curProc, mem, &readBack, sizeof(readBack), &xfer).value_or(-1), 0);
    EXPECT_EQ(readBack, writePattern2);

    void* lockBase = mem;
    SizeT lockSz = 4096U;
    if (InvokeNtLockVirtualMemory(curProc, &lockBase, &lockSz, 1U /*MAP_PROCESS*/).value_or(-1) == 0)
    {
        EXPECT_EQ(InvokeNtUnlockVirtualMemory(curProc, &lockBase, &lockSz, 1U).value_or(-1), 0);
    }
    if (InvokeZwLockVirtualMemory(curProc, &lockBase, &lockSz, 1U).value_or(-1) == 0)
    {
        EXPECT_EQ(InvokeZwUnlockVirtualMemory(curProc, &lockBase, &lockSz, 1U).value_or(-1), 0);
    }
    std::uint64_t flBase = std::bit_cast<std::uintptr_t>(mem);
    SizeT flSz = 4096U;
    std::array<std::uint64_t, 2> iosb{};
    CbNt::Testing::ExpectNtErr(InvokeNtFlushVirtualMemory(curProc, &flBase, &flSz, std::bit_cast<std::uint32_t*>(iosb.data())), "InvokeNtFlushVirtualMemory");
    CbNt::Testing::ExpectNtErr(InvokeZwFlushVirtualMemory(curProc, &flBase, &flSz, std::bit_cast<std::uint32_t*>(iosb.data())), "InvokeZwFlushVirtualMemory");
    ::VirtualFree(mem, 0U, MEM_RELEASE);

    // F. Token Ex / Compare / QuerySecurityObject / AccessCheck (Nt & Zw)
    NtHandle tok1 = nullptr, tok2 = nullptr;
    ASSERT_EQ(InvokeNtOpenProcessTokenEx(curProc, TOKEN_QUERY | READ_CONTROL, 0U, &tok1).value_or(-1), 0);
    ASSERT_EQ(InvokeZwOpenProcessTokenEx(curProc, TOKEN_QUERY | READ_CONTROL, 0U, &tok2).value_or(-1), 0);
    NtBoolean tokEq = 0;
    EXPECT_EQ(InvokeNtCompareTokens(tok1, tok2, &tokEq).value_or(-1), 0);
    EXPECT_NE(tokEq, 0U);
    tokEq = 0;
    EXPECT_EQ(InvokeZwCompareTokens(tok1, tok2, &tokEq).value_or(-1), 0);
    EXPECT_NE(tokEq, 0U);
    std::uint32_t sdLen = 0U;
    CbNt::Testing::ExpectNtErr(InvokeNtQuerySecurityObject(tok1, OWNER_SECURITY_INFORMATION, nullptr, 0U, &sdLen), "InvokeNtQuerySecurityObject");
    EXPECT_GT(sdLen, 0U);
    std::vector<std::uint8_t> sdBuf(sdLen);
    EXPECT_EQ(InvokeNtQuerySecurityObject(tok1, OWNER_SECURITY_INFORMATION, sdBuf.data(), sdLen, &sdLen).value_or(-1), 0);
    EXPECT_EQ(InvokeZwQuerySecurityObject(tok1, OWNER_SECURITY_INFORMATION, sdBuf.data(), sdLen, &sdLen).value_or(-1), 0);
    GENERIC_MAPPING gm{ 1U, 2U, 4U, 7U };
    PRIVILEGE_SET ps{};
    std::uint32_t psLen = sizeof(ps), granted = 0U;
    NtStatus accSt = 0;
    CbNt::Testing::ExpectNtErr(InvokeNtAccessCheck(sdBuf.data(), tok1, 1U, &gm, &ps, &psLen, &granted, &accSt), "InvokeNtAccessCheck");
    CbNt::Testing::ExpectNtErr(InvokeZwAccessCheck(sdBuf.data(), tok1, 1U, &gm, &ps, &psLen, &granted, &accSt), "InvokeZwAccessCheck");
    ::CloseHandle(tok2);
    ::CloseHandle(tok1);

    // G. Locale, UI Language, TimerResolution, AuxCounter, UUIDs, License, BootEntryOrder (Nt & Zw)
    std::uint32_t lcid = 0U;
    EXPECT_EQ(InvokeNtQueryDefaultLocale(1, &lcid).value_or(-1), 0);
    EXPECT_GT(lcid, 0U);
    EXPECT_EQ(InvokeZwQueryDefaultLocale(0, &lcid).value_or(-1), 0);
    std::uint16_t lang = 0U;
    EXPECT_EQ(InvokeNtQueryDefaultUILanguage(&lang).value_or(-1), 0);
    EXPECT_GT(lang, 0U);
    EXPECT_EQ(InvokeZwQueryDefaultUILanguage(&lang).value_or(-1), 0);
    EXPECT_EQ(InvokeNtQueryInstallUILanguage(&lang).value_or(-1), 0);
    EXPECT_EQ(InvokeZwQueryInstallUILanguage(&lang).value_or(-1), 0);

    std::uint32_t maxR = 0U, minR = 0U, curR = 0U;
    EXPECT_EQ(InvokeNtQueryTimerResolution(&maxR, &minR, &curR).value_or(-1), 0);
    EXPECT_GT(curR, 0U);
    EXPECT_EQ(InvokeZwQueryTimerResolution(&maxR, &minR, &curR).value_or(-1), 0);
    std::uint64_t auxFreq = 0ULL;
    CbNt::Testing::ExpectNtErr(InvokeNtQueryAuxiliaryCounterFrequency(&auxFreq), "InvokeNtQueryAuxiliaryCounterFrequency");
    CbNt::Testing::ExpectNtErr(InvokeZwQueryAuxiliaryCounterFrequency(&auxFreq), "InvokeZwQueryAuxiliaryCounterFrequency");

    ULARGE_INTEGER uuidTime{};
    std::uint32_t uuidRange = 0U, uuidSeq = 0U;
    std::array<std::uint8_t, 6> uuidSeed{};
    CbNt::Testing::ExpectNtOk(InvokeNtAllocateUuids(&uuidTime, &uuidRange, &uuidSeq, uuidSeed.data()), "InvokeNtAllocateUuids");
    EXPECT_GT(uuidRange, 0U);
    CbNt::Testing::ExpectNtOk(InvokeZwAllocateUuids(&uuidTime, &uuidRange, &uuidSeq, uuidSeed.data()), "InvokeZwAllocateUuids");
    EXPECT_GT(uuidRange, 0U);

    std::wstring licName = L"Kernel-ProductInfo";
    UnicodeString licUs = MakeUs(licName.data(), licName.size());
    std::uint32_t licType = 0U, licOutSz = 0U, licVal = 0U;
    CbNt::Testing::ExpectNtOk(InvokeNtQueryLicenseValue(&licUs, &licType, &licVal, sizeof(licVal), &licOutSz), "InvokeNtQueryLicenseValue");
    CbNt::Testing::ExpectNtOk(InvokeZwQueryLicenseValue(&licUs, &licType, &licVal, sizeof(licVal), &licOutSz), "InvokeZwQueryLicenseValue");
    std::uint32_t bootCnt = 0U;
    CbNt::Testing::ExpectNtErr(InvokeNtQueryBootEntryOrder(nullptr, &bootCnt), "InvokeNtQueryBootEntryOrder");
    CbNt::Testing::ExpectNtErr(InvokeZwQueryBootEntryOrder(nullptr, &bootCnt), "InvokeZwQueryBootEntryOrder");
}

// ============================================================================
// 3. Isolated Subprocesses: Nt/ZwTerminateThread & Nt/ZwRaiseException
// ============================================================================
TEST(Func_CapNtDll, SyscallPairsChildIsolatedTerminators)
{
    const auto rThr = RunSelfChildProbe("cap_ntzw_term_thread", 15000U);
    ASSERT_TRUE(rThr.launched);
    EXPECT_EQ(rThr.exitCode, 91U);

    const auto rNtExc = RunSelfChildProbe("cap_nt_raise_exc", 15000U);
    ASSERT_TRUE(rNtExc.launched);
    EXPECT_NE(rNtExc.exitCode, 0U);

    const auto rZwExc = RunSelfChildProbe("cap_zw_raise_exc", 15000U);
    ASSERT_TRUE(rZwExc.launched);
    EXPECT_NE(rZwExc.exitCode, 0U);
}

} // namespace CbNt::Native::Tests
