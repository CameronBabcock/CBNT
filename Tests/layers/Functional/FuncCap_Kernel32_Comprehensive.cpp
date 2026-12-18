/// @file FuncCap_Kernel32_Comprehensive.cpp
/// @brief Comprehensive multi-flow capability tests for remaining kernel32.dll exports:
///        Mailslots, NamedPipes (A/W), Local/Global Atoms, lstr*, PrivateProfile INI,
///        legacy _l*/_h*/OpenFile & BackupRead/Seek/Write, Sync/Fibers/TimerQueue/Jobs,
///        IsBad*Ptr/Global/Local/Heap/ActCtx/PrivateNs/WER/AppPolicy/NUMA/XState,
///        Files/Volumes/Paths/NLS/Currency/Number/Date/Time/Duration/DosDateTime/TZ,
///        and --child-exec isolated mutators/terminators.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/Kernel32Exports.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

namespace
{

namespace K32 = CbNt::Layers::Kernel32;
namespace Fix = CbNt::Testing;

struct K32SListItem
{
    SLIST_ENTRY entry;
    std::uint32_t tag;
};

struct K32FiberCtx
{
    void* mainFib;
    std::uint32_t hits;
};

void WINAPI K32FiberProc(void* p)
{
    auto* ctx = static_cast<K32FiberCtx*>(p);
    if (ctx != nullptr)
    {
        ctx->hits += 10U;
        static_cast<void>(K32::InvokeSwitchToFiber(ctx->mainFib));
    }
}

void WINAPI K32TqCb(void* p, BOOLEAN /*fired*/)
{
    auto* a = static_cast<std::atomic<std::uint32_t>*>(p);
    if (a != nullptr) a->fetch_add(1U);
}

std::atomic<std::uint32_t> g_k32NlsHits{ 0U };
BOOL CALLBACK K32EnumStopA(char*) { g_k32NlsHits.fetch_add(1U); return FALSE; }
BOOL CALLBACK K32EnumStopW(wchar_t*) { g_k32NlsHits.fetch_add(1U); return FALSE; }
BOOL CALLBACK K32EnumExStopW(wchar_t*, DWORD, LPARAM lp) { if (auto* c = std::bit_cast<std::uint32_t*>(lp)) ++(*c); return FALSE; }
BOOL CALLBACK K32EnumLangGrpA(LGRPID, char*, char*, DWORD, LONG_PTR lp) { if (auto* c = std::bit_cast<std::uint32_t*>(lp)) ++(*c); return FALSE; }
BOOL CALLBACK K32EnumLangGrpW(LGRPID, wchar_t*, wchar_t*, DWORD, LONG_PTR lp) { if (auto* c = std::bit_cast<std::uint32_t*>(lp)) ++(*c); return FALSE; }
BOOL CALLBACK K32EnumUiLangA(char*, LONG_PTR lp) { if (auto* c = std::bit_cast<std::uint32_t*>(lp)) ++(*c); return FALSE; }
BOOL CALLBACK K32EnumUiLangW(wchar_t*, LONG_PTR lp) { if (auto* c = std::bit_cast<std::uint32_t*>(lp)) ++(*c); return FALSE; }
BOOL CALLBACK K32EnumCalExA(char*, CALID) { g_k32NlsHits.fetch_add(1U); return FALSE; }
BOOL CALLBACK K32EnumCalExW(wchar_t*, CALID) { g_k32NlsHits.fetch_add(1U); return FALSE; }
BOOL CALLBACK K32EnumCalExExW(wchar_t*, CALID, wchar_t*, LPARAM lp) { if (auto* c = std::bit_cast<std::uint32_t*>(lp)) ++(*c); return FALSE; }
BOOL CALLBACK K32EnumDateExA(char*, CALID) { g_k32NlsHits.fetch_add(1U); return FALSE; }
BOOL CALLBACK K32EnumDateExW(wchar_t*, CALID) { g_k32NlsHits.fetch_add(1U); return FALSE; }
BOOL CALLBACK K32EnumDateExExW(wchar_t*, CALID, LPARAM lp) { if (auto* c = std::bit_cast<std::uint32_t*>(lp)) ++(*c); return FALSE; }
BOOL CALLBACK K32EnumTimeExW(wchar_t*, LPARAM lp) { if (auto* c = std::bit_cast<std::uint32_t*>(lp)) ++(*c); return FALSE; }
BOOL CALLBACK K32EnumGeoId(GEOID) { g_k32NlsHits.fetch_add(1U); return FALSE; }
BOOL CALLBACK K32EnumGeoName(wchar_t*, LPARAM lp) { if (auto* c = std::bit_cast<std::uint32_t*>(lp)) ++(*c); return FALSE; }

int ChildK32ExitProcess()
{
    static_cast<void>(K32::InvokeExitProcess(81U));
    return 1;
}

int ChildK32TerminateProcess()
{
    const auto rTerm = K32::InvokeTerminateProcess(::GetCurrentProcess(), 82U);
    return (rTerm.has_value() && *rTerm != 0) ? 99 : 1;
}

int ChildK32FatalExit()
{
    static_cast<void>(K32::InvokeFatalExit(83));
    return 1;
}

int ChildK32FailFast()
{
    EXCEPTION_RECORD er{};
    er.ExceptionCode = static_cast<DWORD>(0xE000C002U);
    static_cast<void>(K32::InvokeRaiseFailFastException(&er, nullptr, 0U));
    return 1;
}

int ChildK32Mutators()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    std::array<wchar_t, MAX_PATH> tmpW{};
    if (::GetTempPathW(MAX_PATH, tmpW.data()) == 0U) return 10;
    if (K32::InvokeSetCurrentDirectoryW(tmpW.data()).value_or(0) == 0) return 11;
    std::array<char, MAX_PATH> tmpA{};
    if (::GetTempPathA(MAX_PATH, tmpA.data()) == 0U) return 12;
    if (K32::InvokeSetCurrentDirectoryA(tmpA.data()).value_or(0) == 0) return 13;

    if (K32::InvokeSetEnvironmentVariableA("CBNT_K32_A", "V1").value_or(0) == 0) return 14;
    if (K32::InvokeSetEnvironmentVariableW(L"CBNT_K32_W", L"V2").value_or(0) == 0) return 15;
    if (K32::InvokeSetPriorityClass(::GetCurrentProcess(), NORMAL_PRIORITY_CLASS).value_or(0) == 0) return 16;
    if (K32::InvokeGetPriorityClass(::GetCurrentProcess()).value_or(0U) == 0U) return 17;

    const std::uint32_t prevErr = K32::InvokeSetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX).value_or(0U);
    const std::uint32_t curErr = K32::InvokeGetErrorMode().value_or(0U);
    if ((curErr & SEM_FAILCRITICALERRORS) == 0U) return 18;
    childVerify.VerifyWin32Err(K32::InvokeSetErrorMode(prevErr), "InvokeSetErrorMode");

    HANDLE hJob = K32::InvokeCreateJobObjectW(nullptr, nullptr).value_or(nullptr);
    if (hJob != nullptr)
    {
        childVerify.VerifyBoolTrue(K32::InvokeAssignProcessToJobObject(hJob, ::GetCurrentProcess()), "InvokeAssignProcessToJobObject");
        ::CloseHandle(hJob);
    }
    return 84;
}

const Fix::ChildSpecRegistrar g_regK32Exit("cap_k32_exit_process", &ChildK32ExitProcess);
const Fix::ChildSpecRegistrar g_regK32Term("cap_k32_terminate_process", &ChildK32TerminateProcess);
const Fix::ChildSpecRegistrar g_regK32Fatal("cap_k32_fatal_exit", &ChildK32FatalExit);
const Fix::ChildSpecRegistrar g_regK32FailFast("cap_k32_failfast", &ChildK32FailFast);
const Fix::ChildSpecRegistrar g_regK32Mut("cap_k32_mutators", &ChildK32Mutators);

} // namespace

// ============================================================================
// 1. Mailslots, NamedPipes (A/W), Atoms, lstr*, INI Profiles, _l* & Backup*
// ============================================================================
TEST(Func_CapKernel32, MailslotsNamedPipesAtomsLstrIniLegacyFileIoAndBackup)
{
    const std::string pidStr = std::to_string(::GetCurrentProcessId()) + "_" + std::to_string(::GetTickCount64());
    const std::wstring pidW(pidStr.begin(), pidStr.end());

    // A. Mailslots A & W + live write/read round-trip
    const std::string msNameA = "\\\\.\\mailslot\\cbnt_ms_a_" + pidStr;
    HANDLE hMsA = K32::InvokeCreateMailslotA(msNameA.c_str(), 256U, 0U, nullptr).value_or(INVALID_HANDLE_VALUE);
    if (hMsA != INVALID_HANDLE_VALUE)
    {
        EXPECT_NE(K32::InvokeSetMailslotInfo(hMsA, 50U).value_or(0), 0);
        std::uint32_t maxMsg = 0U, nextSz = 0U, msgCnt = 0U, rdTo = 0U;
        EXPECT_NE(K32::InvokeGetMailslotInfo(hMsA, &maxMsg, &nextSz, &msgCnt, &rdTo).value_or(0), 0);
        EXPECT_EQ(rdTo, 50U);
        ::CloseHandle(hMsA);
    }

    const std::wstring msNameW = L"\\\\.\\mailslot\\cbnt_ms_w_" + pidW;
    HANDLE hMsW = K32::InvokeCreateMailslotW(msNameW.c_str(), 256U, 100U, nullptr).value_or(INVALID_HANDLE_VALUE);
    if (hMsW != INVALID_HANDLE_VALUE)
    {
        HANDLE hCli = ::CreateFileW(msNameW.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (hCli != INVALID_HANDLE_VALUE)
        {
            DWORD wr = 0U;
            EXPECT_NE(::WriteFile(hCli, "MS_OK", 5U, &wr, nullptr), 0);
            ::CloseHandle(hCli);
            std::array<char, 32> rdBuf{};
            DWORD rd = 0U;
            EXPECT_NE(::ReadFile(hMsW, rdBuf.data(), 32U, &rd, nullptr), 0);
            EXPECT_EQ(rd, 5U);
            EXPECT_EQ(std::memcmp(rdBuf.data(), "MS_OK", 5U), 0);
        }
        ::CloseHandle(hMsW);
    }

    // B. NamedPipe A & W + CallNamedPipeW + TransactNamedPipe
    const std::string pipeA = "\\\\.\\pipe\\cbnt_k32_pa_" + pidStr;
    HANDLE hPa = K32::InvokeCreateNamedPipeA(pipeA.c_str(), PIPE_ACCESS_DUPLEX, PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT, 1U, 256U, 256U, 500U, nullptr).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hPa, INVALID_HANDLE_VALUE);
    std::uint32_t pf = 0U, po = 0U, pi = 0U, pm = 0U;
    EXPECT_NE(K32::InvokeGetNamedPipeInfo(hPa, &pf, &po, &pi, &pm).value_or(0), 0);
    std::uint32_t stA = 0U, instA = 0U;
    EXPECT_NE(K32::InvokeGetNamedPipeHandleStateA(hPa, &stA, &instA, nullptr, nullptr, nullptr, 0U).value_or(0), 0);
    EXPECT_NE(K32::InvokeWaitNamedPipeA(pipeA.c_str(), 500U).value_or(0), 0);
    std::thread echoA([hPa]()
    {
        if (K32::InvokeConnectNamedPipe(hPa, nullptr).value_or(0) != 0 || ::GetLastError() == ERROR_PIPE_CONNECTED)
        {
            std::array<char, 32> buf{};
            DWORD n = 0U;
            if (::ReadFile(hPa, buf.data(), 32U, &n, nullptr) != 0 && n > 0U)
            {
                DWORD w = 0U;
                ::WriteFile(hPa, buf.data(), n, &w, nullptr);
            }
            ::FlushFileBuffers(hPa);
            CbNt::Testing::ExpectBoolTrue(K32::InvokeDisconnectNamedPipe(hPa), "InvokeDisconnectNamedPipe");
        }
    });
    char callInA[8] = "CALL_A!";
    std::array<char, 32> callOutA{};
    std::uint32_t callRdA = 0U;
    EXPECT_NE(K32::InvokeCallNamedPipeA(pipeA.c_str(), callInA, 7U, callOutA.data(), 32U, &callRdA, 2000U).value_or(0), 0);
    EXPECT_EQ(callRdA, 7U);
    EXPECT_EQ(std::memcmp(callOutA.data(), "CALL_A!", 7U), 0);
    echoA.join();
    ::CloseHandle(hPa);

    const std::wstring pipeW = L"\\\\.\\pipe\\cbnt_k32_pw_" + pidW;
    HANDLE hPw = K32::InvokeCreateNamedPipeW(pipeW.c_str(), PIPE_ACCESS_DUPLEX, PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT, 1U, 256U, 256U, 500U, nullptr).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hPw, INVALID_HANDLE_VALUE);
    EXPECT_NE(K32::InvokeWaitNamedPipeW(pipeW.c_str(), 500U).value_or(0), 0);
    std::thread echoW([hPw]()
    {
        if (K32::InvokeConnectNamedPipe(hPw, nullptr).value_or(0) != 0 || ::GetLastError() == ERROR_PIPE_CONNECTED)
        {
            std::array<char, 32> buf{};
            DWORD n = 0U;
            if (::ReadFile(hPw, buf.data(), 32U, &n, nullptr) != 0 && n > 0U)
            {
                DWORD w = 0U;
                ::WriteFile(hPw, buf.data(), n, &w, nullptr);
            }
            ::FlushFileBuffers(hPw);
            CbNt::Testing::ExpectBoolTrue(K32::InvokeDisconnectNamedPipe(hPw), "InvokeDisconnectNamedPipe");
        }
    });
    char callInW[8] = "CALL_W!";
    std::array<char, 32> callOutW{};
    std::uint32_t callRdW = 0U;
    EXPECT_NE(K32::InvokeCallNamedPipeW(pipeW.c_str(), callInW, 7U, callOutW.data(), 32U, &callRdW, 2000U).value_or(0), 0);
    EXPECT_EQ(callRdW, 7U);
    echoW.join();
    ::CloseHandle(hPw);

    // C. Local & Global Atom tables (A & W)
    EXPECT_NE(K32::InvokeInitAtomTable(37U).value_or(0), 0);
    const std::uint16_t aLocA = K32::InvokeAddAtomA("CbntLocAtomA").value_or(std::uint16_t{ 0 });
    ASSERT_NE(aLocA, 0U);
    EXPECT_EQ(K32::InvokeFindAtomA("CbntLocAtomA").value_or(std::uint16_t{ 0 }), aLocA);
    std::array<char, 64> atomBufA{};
    EXPECT_GT(K32::InvokeGetAtomNameA(aLocA, atomBufA.data(), 64).value_or(0U), 0U);
    EXPECT_EQ(std::string(atomBufA.data()), "CbntLocAtomA");
    EXPECT_EQ(K32::InvokeDeleteAtom(aLocA).value_or(std::uint16_t{ 1 }), 0U);

    const std::uint16_t aLocW = K32::InvokeAddAtomW(L"CbntLocAtomW").value_or(std::uint16_t{ 0 });
    ASSERT_NE(aLocW, 0U);
    EXPECT_EQ(K32::InvokeFindAtomW(L"CbntLocAtomW").value_or(std::uint16_t{ 0 }), aLocW);
    std::array<wchar_t, 64> atomBufW{};
    EXPECT_GT(K32::InvokeGetAtomNameW(aLocW, atomBufW.data(), 64).value_or(0U), 0U);
    EXPECT_EQ(std::wstring(atomBufW.data()), L"CbntLocAtomW");
    EXPECT_EQ(K32::InvokeDeleteAtom(aLocW).value_or(std::uint16_t{ 1 }), 0U);

    const std::string gAtomStrA = "CbntGlobAtomA_" + pidStr;
    const std::uint16_t gA = K32::InvokeGlobalAddAtomA(gAtomStrA.c_str()).value_or(std::uint16_t{ 0 });
    ASSERT_NE(gA, 0U);
    EXPECT_EQ(K32::InvokeGlobalFindAtomA(gAtomStrA.c_str()).value_or(std::uint16_t{ 0 }), gA);
    EXPECT_GT(K32::InvokeGlobalGetAtomNameA(gA, atomBufA.data(), 64).value_or(0U), 0U);
    EXPECT_EQ(K32::InvokeGlobalDeleteAtom(gA).value_or(std::uint16_t{ 1 }), 0U);

    const std::wstring gAtomStrW = L"CbntGlobAtomW_" + pidW;
    const std::uint16_t gW = K32::InvokeGlobalAddAtomW(gAtomStrW.c_str()).value_or(std::uint16_t{ 0 });
    ASSERT_NE(gW, 0U);
    EXPECT_EQ(K32::InvokeGlobalFindAtomW(gAtomStrW.c_str()).value_or(std::uint16_t{ 0 }), gW);
    EXPECT_GT(K32::InvokeGlobalGetAtomNameW(gW, atomBufW.data(), 64).value_or(0U), 0U);
    EXPECT_EQ(K32::InvokeGlobalDeleteAtom(gW).value_or(std::uint16_t{ 1 }), 0U);

    // D. lstr* A & W + MulDiv
    std::array<char, 32> sA{};
    EXPECT_EQ(K32::InvokelstrcpyA(sA.data(), "Hi").value_or(nullptr), sA.data());
    EXPECT_EQ(K32::InvokelstrcatA(sA.data(), "!").value_or(nullptr), sA.data());
    EXPECT_EQ(K32::InvokelstrlenA(sA.data()).value_or(0), 3);
    EXPECT_EQ(K32::InvokelstrcmpA(sA.data(), "Hi!").value_or(1), 0);
    EXPECT_EQ(K32::InvokelstrcmpiA(sA.data(), "hi!").value_or(1), 0);
    std::array<char, 8> snA{};
    EXPECT_EQ(K32::InvokelstrcpynA(snA.data(), "ABCDEF", 4).value_or(nullptr), snA.data());
    EXPECT_EQ(std::string(snA.data()), "ABC");

    std::array<wchar_t, 32> sW{};
    EXPECT_EQ(K32::InvokelstrcpyW(sW.data(), L"Hi").value_or(nullptr), sW.data());
    EXPECT_EQ(K32::InvokelstrcatW(sW.data(), L"!").value_or(nullptr), sW.data());
    EXPECT_EQ(K32::InvokelstrlenW(sW.data()).value_or(0), 3);
    EXPECT_EQ(K32::InvokelstrcmpW(sW.data(), L"Hi!").value_or(1), 0);
    EXPECT_EQ(K32::InvokelstrcmpiW(sW.data(), L"hi!").value_or(1), 0);
    std::array<wchar_t, 8> snW{};
    EXPECT_EQ(K32::InvokelstrcpynW(snW.data(), L"ABCDEF", 4).value_or(nullptr), snW.data());
    EXPECT_EQ(std::wstring(snW.data()), L"ABC");
    EXPECT_EQ(K32::InvokeMulDiv(12, 5, 4).value_or(0), 15);

    // E. PrivateProfile INI A & W + Struct
    Fix::ScopedTempDir td(L"cbnt_k32_io");
    ASSERT_TRUE(td.Valid());
    const std::wstring iniW = td.Path() + L"\\cfg.ini";
    std::string iniA(iniW.size(), '\0');
    for (std::size_t i = 0U; i < iniW.size(); ++i) iniA[i] = static_cast<char>(iniW[i]);

    EXPECT_NE(K32::InvokeWritePrivateProfileStringA("SecA", "KeyA", "42", iniA.c_str()).value_or(0), 0);
    std::array<char, 64> iniOutA{};
    EXPECT_EQ(K32::InvokeGetPrivateProfileStringA("SecA", "KeyA", "", iniOutA.data(), 64U, iniA.c_str()).value_or(0U), 2U);
    EXPECT_EQ(K32::InvokeGetPrivateProfileIntA("SecA", "KeyA", 0, iniA.c_str()).value_or(0U), 42U);
    EXPECT_GT(K32::InvokeGetPrivateProfileSectionA("SecA", iniOutA.data(), 64U, iniA.c_str()).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetPrivateProfileSectionNamesA(iniOutA.data(), 64U, iniA.c_str()).value_or(0U), 0U);
    std::uint32_t stVal = 0x11223344U, stRead = 0U;
    EXPECT_NE(K32::InvokeWritePrivateProfileStructA("SecA", "StA", &stVal, sizeof(stVal), iniA.c_str()).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetPrivateProfileStructA("SecA", "StA", &stRead, sizeof(stRead), iniA.c_str()).value_or(0), 0);
    EXPECT_EQ(stRead, stVal);

    EXPECT_NE(K32::InvokeWritePrivateProfileStringW(L"SecW", L"KeyW", L"99", iniW.c_str()).value_or(0), 0);
    std::array<wchar_t, 64> iniOutW{};
    EXPECT_EQ(K32::InvokeGetPrivateProfileStringW(L"SecW", L"KeyW", L"", iniOutW.data(), 64U, iniW.c_str()).value_or(0U), 2U);
    EXPECT_EQ(K32::InvokeGetPrivateProfileIntW(L"SecW", L"KeyW", 0, iniW.c_str()).value_or(0U), 99U);
    EXPECT_GT(K32::InvokeGetPrivateProfileSectionW(L"SecW", iniOutW.data(), 64U, iniW.c_str()).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetPrivateProfileSectionNamesW(iniOutW.data(), 64U, iniW.c_str()).value_or(0U), 0U);
    stRead = 0U;
    EXPECT_NE(K32::InvokeWritePrivateProfileStructW(L"SecW", L"StW", &stVal, sizeof(stVal), iniW.c_str()).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetPrivateProfileStructW(L"SecW", L"StW", &stRead, sizeof(stRead), iniW.c_str()).value_or(0), 0);
    EXPECT_EQ(stRead, stVal);

    // F. Legacy _lcreat/_lwrite/_llseek/_lread/_hwrite/_hread/_lopen/_lclose/OpenFile & BackupRead/Seek/Write
    const std::string legPath = iniA + ".leg";
    const std::int32_t hf = K32::Invoke_lcreat(legPath.c_str(), 0).value_or(-1);
    ASSERT_NE(hf, -1);
    EXPECT_EQ(K32::Invoke_lwrite(hf, "LEGACY", 6U).value_or(0U), 6U);
    EXPECT_EQ(K32::Invoke_hwrite(hf, "_OK", 3U).value_or(0U), 3U);
    EXPECT_EQ(K32::Invoke_lclose(hf).value_or(-1), 0);

    const std::int32_t hf2 = K32::Invoke_lopen(legPath.c_str(), OF_READ).value_or(-1);
    ASSERT_NE(hf2, -1);
    std::array<char, 16> lbuf{};
    EXPECT_EQ(K32::Invoke_lread(hf2, lbuf.data(), 6U).value_or(0U), 6U);
    EXPECT_EQ(K32::Invoke_llseek(hf2, 0, FILE_BEGIN).value_or(-1), 0);
    EXPECT_EQ(K32::Invoke_hread(hf2, lbuf.data(), 9U).value_or(0U), 9U);
    EXPECT_EQ(std::memcmp(lbuf.data(), "LEGACY_OK", 9U), 0);
    EXPECT_EQ(K32::Invoke_lclose(hf2).value_or(-1), 0);

    OFSTRUCT ofs{};
    const std::int32_t hf3 = K32::InvokeOpenFile(legPath.c_str(), &ofs, OF_READ).value_or(-1);
    ASSERT_NE(hf3, -1);
    EXPECT_EQ(K32::Invoke_lclose(hf3).value_or(-1), 0);

    HANDLE hBkSrc = ::CreateFileA(legPath.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    ASSERT_NE(hBkSrc, INVALID_HANDLE_VALUE);
    std::array<std::uint8_t, 512> bkBuf{};
    std::uint32_t bkRead = 0U;
    void* bkCtx = nullptr;
    EXPECT_NE(K32::InvokeBackupRead(hBkSrc, bkBuf.data(), static_cast<std::uint32_t>(bkBuf.size()), &bkRead, 0, 0, &bkCtx).value_or(0), 0);
    std::uint32_t sLo = 0U, sHi = 0U;
    CbNt::Testing::ExpectValEq(K32::InvokeBackupSeek(hBkSrc, 0U, 0U, &sLo, &sHi, &bkCtx), 0ULL, "InvokeBackupSeek");
    EXPECT_NE(K32::InvokeBackupRead(hBkSrc, nullptr, 0U, &bkRead, 1 /*bAbort*/, 0, &bkCtx).value_or(0), 0);
    ::CloseHandle(hBkSrc);

    const std::string bkDst = iniA + ".bkdst";
    HANDLE hBkDst = ::CreateFileA(bkDst.c_str(), GENERIC_WRITE, 0U, nullptr, CREATE_ALWAYS, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    if (hBkDst != INVALID_HANDLE_VALUE && bkRead > 0U)
    {
        std::uint32_t bkWr = 0U;
        void* wCtx = nullptr;
        CbNt::Testing::ExpectBoolTrue(K32::InvokeBackupWrite(hBkDst, bkBuf.data(), bkRead, &bkWr, 0, 0, &wCtx), "InvokeBackupWrite");
        CbNt::Testing::ExpectBoolTrue(K32::InvokeBackupWrite(hBkDst, nullptr, 0U, &bkWr, 1, 0, &wCtx), "InvokeBackupWrite");
        ::CloseHandle(hBkDst);
    }
}

// ============================================================================
// 2. Sync, Fibers, TimerQueue, Jobs, Mem, IsBad*, ActCtx, PrivateNs, WER, Policy
// ============================================================================
TEST(Func_CapKernel32, SyncFibersTimerQueueJobsMemIsBadActCtxPrivateNsWerAppPolicy)
{
    const std::string tagA = "Local\\CbntK32_" + std::to_string(::GetCurrentProcessId());
    const std::wstring tagW = L"Local\\CbntK32W_" + std::to_wstring(::GetCurrentProcessId());

    // A. Named Sync objects A/W/Ex
    HANDLE hEvA = K32::InvokeCreateEventExA(nullptr, (tagA + "_e").c_str(), CREATE_EVENT_INITIAL_SET, EVENT_ALL_ACCESS).value_or(nullptr);
    ASSERT_NE(hEvA, nullptr);
    HANDLE hEvAO = K32::InvokeOpenEventA(SYNCHRONIZE, 0, (tagA + "_e").c_str()).value_or(nullptr);
    ASSERT_NE(hEvAO, nullptr);
    ::CloseHandle(hEvAO);
    ::CloseHandle(hEvA);

    HANDLE hEvW = K32::InvokeCreateEventExW(nullptr, (tagW + L"_e").c_str(), 0U, EVENT_ALL_ACCESS).value_or(nullptr);
    ASSERT_NE(hEvW, nullptr);
    HANDLE hEvWO = K32::InvokeOpenEventW(SYNCHRONIZE, 0, (tagW + L"_e").c_str()).value_or(nullptr);
    ASSERT_NE(hEvWO, nullptr);
    ::CloseHandle(hEvWO);
    ::CloseHandle(hEvW);

    HANDLE hMxA = K32::InvokeCreateMutexA(nullptr, 0, (tagA + "_m1").c_str()).value_or(nullptr);
    ASSERT_NE(hMxA, nullptr);
    HANDLE hMxAO = K32::InvokeOpenMutexA(SYNCHRONIZE, 0, (tagA + "_m1").c_str()).value_or(nullptr);
    ASSERT_NE(hMxAO, nullptr);
    ::CloseHandle(hMxAO);
    ::CloseHandle(hMxA);

    HANDLE hMxExA = K32::InvokeCreateMutexExA(nullptr, (tagA + "_m2").c_str(), 0U, MUTEX_ALL_ACCESS).value_or(nullptr);
    ASSERT_NE(hMxExA, nullptr);
    ::CloseHandle(hMxExA);
    HANDLE hMxExW = K32::InvokeCreateMutexExW(nullptr, (tagW + L"_m2").c_str(), 0U, MUTEX_ALL_ACCESS).value_or(nullptr);
    ASSERT_NE(hMxExW, nullptr);
    HANDLE hMxWO = K32::InvokeOpenMutexW(SYNCHRONIZE, 0, (tagW + L"_m2").c_str()).value_or(nullptr);
    ASSERT_NE(hMxWO, nullptr);
    ::CloseHandle(hMxWO);
    ::CloseHandle(hMxExW);

    HANDLE hSemA = K32::InvokeCreateSemaphoreA(nullptr, 1, 2, (tagA + "_s").c_str()).value_or(nullptr);
    ASSERT_NE(hSemA, nullptr);
    HANDLE hSemAO = K32::InvokeOpenSemaphoreA(SYNCHRONIZE, 0, (tagA + "_s").c_str()).value_or(nullptr);
    ASSERT_NE(hSemAO, nullptr);
    ::CloseHandle(hSemAO);
    ::CloseHandle(hSemA);

    HANDLE hSemW = K32::InvokeCreateSemaphoreW(nullptr, 1, 2, (tagW + L"_s").c_str()).value_or(nullptr);
    ASSERT_NE(hSemW, nullptr);
    HANDLE hSemWO = K32::InvokeOpenSemaphoreW(SYNCHRONIZE, 0, (tagW + L"_s").c_str()).value_or(nullptr);
    ASSERT_NE(hSemWO, nullptr);
    ::CloseHandle(hSemWO);
    ::CloseHandle(hSemW);

    HANDLE hSemExW = K32::InvokeCreateSemaphoreExW(nullptr, 1, 2, nullptr, 0U, SEMAPHORE_ALL_ACCESS).value_or(nullptr);
    ASSERT_NE(hSemExW, nullptr);
    ::CloseHandle(hSemExW);

    HANDLE hWtA = K32::InvokeCreateWaitableTimerA(nullptr, 1, (tagA + "_t").c_str()).value_or(nullptr);
    ASSERT_NE(hWtA, nullptr);
    ::CloseHandle(hWtA);
    HANDLE hWtW = K32::InvokeCreateWaitableTimerW(nullptr, 1, (tagW + L"_t").c_str()).value_or(nullptr);
    ASSERT_NE(hWtW, nullptr);
    HANDLE hWtWO = K32::InvokeOpenWaitableTimerW(SYNCHRONIZE, 0, (tagW + L"_t").c_str()).value_or(nullptr);
    ASSERT_NE(hWtWO, nullptr);
    ::CloseHandle(hWtWO);
    ::CloseHandle(hWtW);
    HANDLE hWtExW = K32::InvokeCreateWaitableTimerExW(nullptr, nullptr, 0U, TIMER_ALL_ACCESS).value_or(nullptr);
    ASSERT_NE(hWtExW, nullptr);
    ::CloseHandle(hWtExW);

    // B. SRW, CS, Barrier, SList, Fibers, TimerQueue, Jobs
    SRWLOCK srw = SRWLOCK_INIT;
    EXPECT_TRUE(K32::InvokeAcquireSRWLockShared(&srw).has_value());
    EXPECT_NE(K32::InvokeTryAcquireSRWLockShared(&srw).value_or(std::uint8_t{ 0 }), 0U);
    EXPECT_TRUE(K32::InvokeReleaseSRWLockShared(&srw).has_value());
    EXPECT_TRUE(K32::InvokeReleaseSRWLockShared(&srw).has_value());

    CRITICAL_SECTION cs{};
    ASSERT_NE(K32::InvokeInitializeCriticalSectionAndSpinCount(&cs, 200U).value_or(0), 0);
    CbNt::Testing::ExpectVoidOk(K32::InvokeEnterCriticalSection(&cs), "InvokeEnterCriticalSection");
    CbNt::Testing::ExpectVoidOk(K32::InvokeLeaveCriticalSection(&cs), "InvokeLeaveCriticalSection");
    ::DeleteCriticalSection(&cs);

    SYNCHRONIZATION_BARRIER bar{};
    ASSERT_NE(K32::InvokeInitializeSynchronizationBarrier(&bar, 1, 50).value_or(0), 0);
    EXPECT_NE(K32::InvokeEnterSynchronizationBarrier(&bar, 0U).value_or(0), 0);
    EXPECT_NE(K32::InvokeDeleteSynchronizationBarrier(&bar).value_or(0), 0);

    SLIST_HEADER sl{};
    EXPECT_TRUE(K32::InvokeInitializeSListHead(&sl).has_value());
    K32SListItem e1{ {}, 1U };
    CbNt::Testing::ExpectPtrNull(K32::InvokeInterlockedPushEntrySList(&sl, &e1.entry), "InvokeInterlockedPushEntrySList");
    EXPECT_EQ(K32::InvokeQueryDepthSList(&sl).value_or(std::uint16_t{ 0 }), 1U);
    EXPECT_EQ(K32::InvokeInterlockedPopEntrySList(&sl).value_or(nullptr), &e1.entry);
    CbNt::Testing::ExpectPtrNull(K32::InvokeInterlockedFlushSList(&sl), "InvokeInterlockedFlushSList");

    K32FiberCtx fctx{ nullptr, 0U };
    void* mf = K32::InvokeConvertThreadToFiberEx(&fctx, FIBER_FLAG_FLOAT_SWITCH).value_or(nullptr);
    ASSERT_NE(mf, nullptr);
    fctx.mainFib = mf;
    void* cf1 = K32::InvokeCreateFiber(0U, std::bit_cast<void*>(&K32FiberProc), &fctx).value_or(nullptr);
    ASSERT_NE(cf1, nullptr);
    EXPECT_TRUE(K32::InvokeSwitchToFiber(cf1).has_value());
    EXPECT_EQ(fctx.hits, 10U);
    EXPECT_TRUE(K32::InvokeDeleteFiber(cf1).has_value());
    void* cf2 = K32::InvokeCreateFiberEx(0U, 0U, 0U, std::bit_cast<void*>(&K32FiberProc), &fctx).value_or(nullptr);
    ASSERT_NE(cf2, nullptr);
    EXPECT_TRUE(K32::InvokeSwitchToFiber(cf2).has_value());
    EXPECT_EQ(fctx.hits, 20U);
    EXPECT_TRUE(K32::InvokeDeleteFiber(cf2).has_value());
    EXPECT_NE(K32::InvokeConvertFiberToThread().value_or(0), 0);
    void* mf2 = K32::InvokeConvertThreadToFiber(nullptr).value_or(nullptr);
    ASSERT_NE(mf2, nullptr);
    EXPECT_NE(K32::InvokeConvertFiberToThread().value_or(0), 0);

    HANDLE hTq = K32::InvokeCreateTimerQueue().value_or(nullptr);
    ASSERT_NE(hTq, nullptr);
    std::atomic<std::uint32_t> tqHits{ 0U };
    HANDLE hTqt = nullptr;
    ASSERT_NE(K32::InvokeCreateTimerQueueTimer(&hTqt, hTq, std::bit_cast<void*>(&K32TqCb), &tqHits, 100U, 0U, WT_EXECUTEONLYONCE).value_or(0), 0);
    EXPECT_NE(K32::InvokeChangeTimerQueueTimer(hTq, hTqt, 200U, 0U).value_or(0), 0);
    EXPECT_NE(K32::InvokeDeleteTimerQueueTimer(hTq, hTqt, INVALID_HANDLE_VALUE).value_or(0), 0);
    EXPECT_NE(K32::InvokeDeleteTimerQueueEx(hTq, INVALID_HANDLE_VALUE).value_or(0), 0);
    HANDLE hTq2 = K32::InvokeCreateTimerQueue().value_or(nullptr);
    ASSERT_NE(hTq2, nullptr);
    EXPECT_NE(K32::InvokeDeleteTimerQueue(hTq2).value_or(0), 0);

    HANDLE hJobA = K32::InvokeCreateJobObjectA(nullptr, nullptr).value_or(nullptr);
    ASSERT_NE(hJobA, nullptr);
    JOBOBJECT_BASIC_LIMIT_INFORMATION jbli{};
    std::uint32_t jRet = 0U;
    EXPECT_NE(K32::InvokeQueryInformationJobObject(hJobA, JobObjectBasicLimitInformation, &jbli, sizeof(jbli), &jRet).value_or(0), 0);
    EXPECT_NE(K32::InvokeSetInformationJobObject(hJobA, JobObjectBasicLimitInformation, &jbli, sizeof(jbli)).value_or(0), 0);
    std::int32_t inJob = -1;
    EXPECT_NE(K32::InvokeIsProcessInJob(::GetCurrentProcess(), hJobA, &inJob).value_or(0), 0);
    ::CloseHandle(hJobA);

    // C. EncodePointer, IsBad*Ptr, Global/Local/Heap, ActCtx, PrivateNs, WER, AppPolicy, NUMA, XState, Firmware
    int val = 7;
    EXPECT_EQ(K32::InvokeDecodePointer(K32::InvokeEncodePointer(&val).value_or(nullptr)).value_or(nullptr), &val);
    EXPECT_EQ(K32::InvokeDecodeSystemPointer(K32::InvokeEncodeSystemPointer(&val).value_or(nullptr)).value_or(nullptr), &val);
    EXPECT_EQ(K32::InvokeIsBadReadPtr(&val, sizeof(val)).value_or(1), 0);
    EXPECT_EQ(K32::InvokeIsBadWritePtr(&val, sizeof(val)).value_or(1), 0);
    EXPECT_EQ(K32::InvokeIsBadStringPtrA("ok", 4U).value_or(1), 0);
    EXPECT_EQ(K32::InvokeIsBadStringPtrW(L"ok", 4U).value_or(1), 0);
    EXPECT_EQ(K32::InvokeIsBadCodePtr(std::bit_cast<void*>(&K32FiberProc)).value_or(1), 0);

    HGLOBAL hg = ::GlobalAlloc(GMEM_MOVEABLE, 16U);
    ASSERT_NE(hg, nullptr);
    HGLOBAL hg2 = K32::InvokeGlobalReAlloc(hg, 32U, GMEM_MOVEABLE).value_or(nullptr);
    ASSERT_NE(hg2, nullptr);
    EXPECT_GE(K32::InvokeGlobalSize(hg2).value_or(0U), 32U);
    CbNt::Testing::ExpectValEq(K32::InvokeGlobalFlags(hg2), 0ULL, "InvokeGlobalFlags");
    void* gp = ::GlobalLock(hg2);
    ASSERT_NE(gp, nullptr);
    EXPECT_EQ(K32::InvokeGlobalHandle(gp).value_or(nullptr), hg2);
    EXPECT_EQ(K32::InvokeGlobalUnlock(hg2).value_or(1), 0);
    ::GlobalFree(hg2);

    HLOCAL hl = ::LocalAlloc(LMEM_MOVEABLE, 16U);
    ASSERT_NE(hl, nullptr);
    HLOCAL hl2 = K32::InvokeLocalReAlloc(hl, 32U, LMEM_MOVEABLE).value_or(nullptr);
    ASSERT_NE(hl2, nullptr);
    EXPECT_GE(K32::InvokeLocalSize(hl2).value_or(0U), 32U);
    CbNt::Testing::ExpectValEq(K32::InvokeLocalFlags(hl2), 0ULL, "InvokeLocalFlags");
    void* lp = ::LocalLock(hl2);
    ASSERT_NE(lp, nullptr);
    EXPECT_EQ(K32::InvokeLocalHandle(lp).value_or(nullptr), hl2);
    EXPECT_EQ(K32::InvokeLocalUnlock(hl2).value_or(1), 0);
    ::LocalFree(hl2);

    HANDLE ph = ::HeapCreate(0U, 4096U, 0U);
    ASSERT_NE(ph, nullptr);
    EXPECT_NE(K32::InvokeHeapValidate(ph, 0U, nullptr).value_or(0), 0);
    { ::SetLastError(0U); const auto hc = K32::InvokeHeapCompact(ph, 0U); ASSERT_TRUE(hc.has_value()) << "InvokeHeapCompact"; EXPECT_TRUE(*hc != 0U || ::GetLastError() == 0U); EXPECT_EQ(*hc & 7U, 0U); }
    PROCESS_HEAP_ENTRY phe{};
    CbNt::Testing::ExpectBoolFlag(K32::InvokeHeapWalk(ph, &phe), "InvokeHeapWalk");
    EXPECT_NE(K32::InvokeHeapDestroy(ph).value_or(0), 0);

    // ActCtx A & W + BoundaryDescriptor A & W + PrivateNamespace A & W
    Fix::ScopedTempDir mfDir(L"cbnt_k32_ac");
    ASSERT_TRUE(mfDir.Valid());
    Fix::ScopedTempFile mfFile(mfDir, L"cbnt_k32_ac.manifest",
                               "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>"
                               "<assembly xmlns=\"urn:schemas-microsoft-com:asm.v1\" manifestVersion=\"1.0\">"
                               "<assemblyIdentity version=\"1.0.0.0\" name=\"CBNT.K32\" type=\"win32\"/></assembly>");
    ASSERT_TRUE(mfFile.Valid());
    std::string mfA = mfFile.PathAnsi();
    ACTCTXA acA{};
    acA.cbSize = sizeof(acA);
    acA.lpSource = mfA.c_str();
    HANDLE hAcA = K32::InvokeCreateActCtxA(&acA).value_or(INVALID_HANDLE_VALUE);
    if (hAcA != INVALID_HANDLE_VALUE) CbNt::Testing::ExpectVoidOk(K32::InvokeReleaseActCtx(hAcA), "ReleaseActCtx[ansi]");

    ACTCTXW acW{};
    acW.cbSize = sizeof(acW);
    acW.lpSource = mfFile.Path().c_str();
    HANDLE hAcW = K32::InvokeCreateActCtxW(&acW).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hAcW, INVALID_HANDLE_VALUE);
    EXPECT_TRUE(K32::InvokeAddRefActCtx(hAcW).has_value());
    std::uintptr_t cookie = 0U;
    ASSERT_NE(K32::InvokeActivateActCtx(hAcW, &cookie).value_or(0), 0);
    HANDLE curAc = nullptr;
    EXPECT_NE(K32::InvokeGetCurrentActCtx(&curAc).value_or(0), 0);
    if (curAc != nullptr) CbNt::Testing::ExpectVoidOk(K32::InvokeReleaseActCtx(curAc), "ReleaseActCtx[current]");
    ACTIVATION_CONTEXT_BASIC_INFORMATION acbi{};
    std::size_t wrAc = 0U;
    EXPECT_NE(K32::InvokeQueryActCtxW(0U, hAcW, nullptr, ActivationContextBasicInformation, &acbi, sizeof(acbi), &wrAc).value_or(0), 0);
    EXPECT_NE(K32::InvokeDeactivateActCtx(0U, cookie).value_or(0), 0);
    CbNt::Testing::ExpectVoidOk(K32::InvokeReleaseActCtx(hAcW), "ReleaseActCtx[wide_1]");
    CbNt::Testing::ExpectVoidOk(K32::InvokeReleaseActCtx(hAcW), "ReleaseActCtx[wide_2]");

    HANDLE hBdA = K32::InvokeCreateBoundaryDescriptorA(("CbntBdA_" + std::to_string(::GetCurrentProcessId())).c_str(), 0U).value_or(nullptr);
    if (hBdA != nullptr) static_cast<void>(K32::InvokeDeleteBoundaryDescriptor(hBdA));
    HANDLE hBdW = K32::InvokeCreateBoundaryDescriptorW((L"CbntBdW_" + std::to_wstring(::GetCurrentProcessId())).c_str(), 0U).value_or(nullptr);
    ASSERT_NE(hBdW, nullptr);
    SID_IDENTIFIER_AUTHORITY worldAuth = SECURITY_WORLD_SID_AUTHORITY;
    PSID wSid = nullptr;
    if (::AllocateAndInitializeSid(&worldAuth, 1, SECURITY_WORLD_RID, 0, 0, 0, 0, 0, 0, 0, &wSid) != 0)
    {
        if (K32::InvokeAddSIDToBoundaryDescriptor(&hBdW, wSid).value_or(0) != 0)
        {
            const std::string nsA = "CbntK32NsA_" + std::to_string(::GetCurrentProcessId());
            if (HANDLE hNsA = K32::InvokeCreatePrivateNamespaceA(nullptr, hBdW, nsA.c_str()).value_or(nullptr); hNsA != nullptr)
            {
                if (HANDLE hO = K32::InvokeOpenPrivateNamespaceA(hBdW, nsA.c_str()).value_or(nullptr); hO != nullptr)
                {
                    CbNt::Testing::ExpectBoolFlag(K32::InvokeClosePrivateNamespace(hO, 0U), "InvokeClosePrivateNamespace");
                }
                CbNt::Testing::ExpectBoolTrue(K32::InvokeClosePrivateNamespace(hNsA, PRIVATE_NAMESPACE_FLAG_DESTROY), "InvokeClosePrivateNamespace");
            }
            const std::wstring nsW = L"CbntK32NsW_" + std::to_wstring(::GetCurrentProcessId());
            if (HANDLE hNsW = K32::InvokeCreatePrivateNamespaceW(nullptr, hBdW, nsW.c_str()).value_or(nullptr); hNsW != nullptr)
            {
                if (HANDLE hO = K32::InvokeOpenPrivateNamespaceW(hBdW, nsW.c_str()).value_or(nullptr); hO != nullptr)
                {
                    CbNt::Testing::ExpectBoolFlag(K32::InvokeClosePrivateNamespace(hO, 0U), "InvokeClosePrivateNamespace");
                }
                CbNt::Testing::ExpectBoolTrue(K32::InvokeClosePrivateNamespace(hNsW, PRIVATE_NAMESPACE_FLAG_DESTROY), "InvokeClosePrivateNamespace");
            }
        }
        ::FreeSid(wSid);
    }
    EXPECT_TRUE(K32::InvokeDeleteBoundaryDescriptor(hBdW).has_value());

    // WER, AppPolicy, NUMA, XState, MemoryResourceNotif, Firmware, RemoteDebugger, Build-26340 resolve
    std::uint32_t wf = 0U;
    EXPECT_EQ(K32::InvokeWerSetFlags(0U).value_or(-1), S_OK);
    EXPECT_EQ(K32::InvokeWerGetFlags(::GetCurrentProcess(), &wf).value_or(-1), S_OK);
    std::array<std::uint8_t, 32> wm{};
    EXPECT_EQ(K32::InvokeWerRegisterMemoryBlock(wm.data(), 32U).value_or(-1), S_OK);
    EXPECT_EQ(K32::InvokeWerUnregisterMemoryBlock(wm.data()).value_or(-1), S_OK);
    EXPECT_EQ(K32::InvokeWerRegisterExcludedMemoryBlock(wm.data(), 32U).value_or(-1), S_OK);
    EXPECT_EQ(K32::InvokeWerUnregisterExcludedMemoryBlock(wm.data()).value_or(-1), S_OK);
    EXPECT_EQ(K32::InvokeWerRegisterFile(mfFile.Path().c_str(), 2U, 0U).value_or(-1), S_OK);
    EXPECT_EQ(K32::InvokeWerUnregisterFile(mfFile.Path().c_str()).value_or(-1), S_OK);

    HANDLE pTok = std::bit_cast<HANDLE>(static_cast<std::intptr_t>(-4));
    std::int32_t pv = 0;
    EXPECT_EQ(K32::InvokeAppPolicyGetClrCompat(pTok, &pv).value_or(-1), 0);
    EXPECT_EQ(K32::InvokeAppPolicyGetCreateFileAccess(pTok, &pv).value_or(-1), 0);
    EXPECT_EQ(K32::InvokeAppPolicyGetLifecycleManagement(pTok, &pv).value_or(-1), 0);
    EXPECT_EQ(K32::InvokeAppPolicyGetMediaFoundationCodecLoading(pTok, &pv).value_or(-1), 0);
    EXPECT_EQ(K32::InvokeAppPolicyGetProcessTerminationMethod(pTok, &pv).value_or(-1), 0);
    EXPECT_EQ(K32::InvokeAppPolicyGetShowDeveloperDiagnostic(pTok, &pv).value_or(-1), 0);
    EXPECT_EQ(K32::InvokeAppPolicyGetThreadInitializationType(pTok, &pv).value_or(-1), 0);
    EXPECT_EQ(K32::InvokeAppPolicyGetWindowingModel(pTok, &pv).value_or(-1), 0);

    std::uint32_t hn = 0U;
    EXPECT_NE(K32::InvokeGetNumaHighestNodeNumber(&hn).value_or(0), 0);
    GROUP_AFFINITY ga{};
    EXPECT_NE(K32::InvokeGetNumaNodeProcessorMaskEx(0U, &ga).value_or(0), 0);
    std::uint64_t availNode = 0ULL;
    CbNt::Testing::ExpectBoolTrue(K32::InvokeGetNumaAvailableMemoryNodeEx(0U, &availNode), "InvokeGetNumaAvailableMemoryNodeEx");
    std::uint16_t prox = 0U;
    CbNt::Testing::ExpectBoolTrue(K32::InvokeGetNumaProximityNodeEx(0U, &prox), "InvokeGetNumaProximityNodeEx");
    EXPECT_GT(K32::InvokeGetEnabledXStateFeatures().value_or(0ULL), 0ULL);
    std::uint32_t cLen = 0U;
    CbNt::Testing::ExpectValEq(K32::InvokeInitializeContext(nullptr, CONTEXT_ALL, nullptr, &cLen), 0ULL, "InvokeInitializeContext");
    if (cLen > 0U)
    {
        std::vector<std::uint8_t> cb(cLen + 64U);
        void* pcRaw = nullptr;
        if (K32::InvokeInitializeContext(cb.data(), CONTEXT_ALL, &pcRaw, &cLen).value_or(0) != 0 && pcRaw != nullptr)
        {
            auto* pc = static_cast<PCONTEXT>(pcRaw);
            std::uint64_t fm = 0ULL;
            CbNt::Testing::ExpectBoolTrue(K32::InvokeGetXStateFeaturesMask(pc, &fm), "InvokeGetXStateFeaturesMask");
            std::uint32_t fl = 0U;
            CbNt::Testing::ExpectValNe(K32::InvokeLocateXStateFeature(pc, 0U, &fl), 0ULL, "InvokeLocateXStateFeature");
        }
        std::uint32_t cLen2 = static_cast<std::uint32_t>(cb.size());
        void* pc2 = nullptr;
        CbNt::Testing::ExpectBoolTrue(K32::InvokeInitializeContext2(cb.data(), CONTEXT_ALL, &pc2, &cLen2, 0ULL), "InvokeInitializeContext2");
    }

    HANDLE hMr = K32::InvokeCreateMemoryResourceNotification(LowMemoryResourceNotification).value_or(nullptr);
    ASSERT_NE(hMr, nullptr);
    std::int32_t mSt = -1;
    EXPECT_NE(K32::InvokeQueryMemoryResourceNotification(hMr, &mSt).value_or(0), 0);
    ::CloseHandle(hMr);

    const std::uint32_t fwSz = K32::InvokeEnumSystemFirmwareTables(0x52534D42U, nullptr, 0U).value_or(0U);
    if (fwSz >= 4U)
    {
        std::vector<std::uint32_t> ids(fwSz / 4U);
        EXPECT_EQ(K32::InvokeEnumSystemFirmwareTables(0x52534D42U, ids.data(), fwSz).value_or(0U), fwSz);
        EXPECT_GT(K32::InvokeGetSystemFirmwareTable(0x52534D42U, ids[0], nullptr, 0U).value_or(0U), 0U);
    }
    std::uint64_t physKb = 0ULL;
    CbNt::Testing::ExpectBoolTrue(K32::InvokeGetPhysicallyInstalledSystemMemory(&physKb), "InvokeGetPhysicallyInstalledSystemMemory");
    std::int32_t dbgP = -1;
    EXPECT_NE(K32::InvokeCheckRemoteDebuggerPresent(::GetCurrentProcess(), &dbgP).value_or(0), 0);
    static_cast<void>(K32::ResolveGetSystemPowerStatus2());
}

// ============================================================================
// 3. Files, Volumes, Paths, NLS, Formats, Time & Child-Isolated Mutators
// ============================================================================
TEST(Func_CapKernel32, FilesVolumesPathsNlsFormatsTimeAndChildIsolatedMutators)
{
    Fix::ScopedTempDir td(L"cbnt_k32_fs");
    ASSERT_TRUE(td.Valid());
    const std::wstring dirW = td.Path();
    std::string dirA(dirW.size(), '\0');
    for (std::size_t i = 0U; i < dirW.size(); ++i) dirA[i] = static_cast<char>(dirW[i]);

    // A. Copy/Move/HardLink/FindEx/Streams/Links/ChangeNotif/Volume/Disk/Paths (A & W)
    const std::wstring f1W = dirW + L"\\f1.txt";
    const std::string f1A = dirA + "\\f1.txt";
    HANDLE hf = ::CreateFileW(f1W.c_str(), GENERIC_WRITE, 0U, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    ASSERT_NE(hf, INVALID_HANDLE_VALUE);
    DWORD wr = 0U;
    ::WriteFile(hf, "K32_DATA", 8U, &wr, nullptr);
    ::CloseHandle(hf);

    EXPECT_NE(K32::InvokeCopyFileA(f1A.c_str(), (dirA + "\\cA.txt").c_str(), 0).value_or(0), 0);
    EXPECT_NE(K32::InvokeCopyFileW(f1W.c_str(), (dirW + L"\\cW.txt").c_str(), 0).value_or(0), 0);
    EXPECT_NE(K32::InvokeCopyFileExA(f1A.c_str(), (dirA + "\\ceA.txt").c_str(), nullptr, nullptr, nullptr, 0U).value_or(0), 0);
    EXPECT_NE(K32::InvokeCopyFileExW(f1W.c_str(), (dirW + L"\\ceW.txt").c_str(), nullptr, nullptr, nullptr, 0U).value_or(0), 0);
    EXPECT_NE(K32::InvokeMoveFileA((dirA + "\\cA.txt").c_str(), (dirA + "\\mA.txt").c_str()).value_or(0), 0);
    EXPECT_NE(K32::InvokeMoveFileW((dirW + L"\\cW.txt").c_str(), (dirW + L"\\mW.txt").c_str()).value_or(0), 0);
    EXPECT_NE(K32::InvokeMoveFileExA((dirA + "\\ceA.txt").c_str(), (dirA + "\\mA.txt").c_str(), MOVEFILE_REPLACE_EXISTING).value_or(0), 0);
    EXPECT_NE(K32::InvokeMoveFileExW((dirW + L"\\ceW.txt").c_str(), (dirW + L"\\mW.txt").c_str(), MOVEFILE_REPLACE_EXISTING).value_or(0), 0);
    EXPECT_NE(K32::InvokeCreateHardLinkA((dirA + "\\hlA.txt").c_str(), f1A.c_str(), nullptr).value_or(0), 0);
    EXPECT_NE(K32::InvokeCreateHardLinkW((dirW + L"\\hlW.txt").c_str(), f1W.c_str(), nullptr).value_or(0), 0);

    WIN32_FIND_DATAA fdA{};
    HANDLE hFfA = K32::InvokeFindFirstFileExA((dirA + "\\*").c_str(), FindExInfoBasic, &fdA, FindExSearchNameMatch, nullptr, 0U).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hFfA, INVALID_HANDLE_VALUE);
    ::FindClose(hFfA);
    WIN32_FIND_DATAW fdW{};
    HANDLE hFfW = K32::InvokeFindFirstFileExW((dirW + L"\\*").c_str(), FindExInfoBasic, &fdW, FindExSearchNameMatch, nullptr, 0U).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hFfW, INVALID_HANDLE_VALUE);
    ::FindClose(hFfW);

    WIN32_FIND_STREAM_DATA fsd{};
    if (HANDLE hFs = K32::InvokeFindFirstStreamW(f1W.c_str(), FindStreamInfoStandard, &fsd, 0U).value_or(INVALID_HANDLE_VALUE); hFs != INVALID_HANDLE_VALUE)
    {
        CbNt::Testing::ExpectValEq(K32::InvokeFindNextStreamW(hFs, &fsd), 0ULL, "InvokeFindNextStreamW");
        ::FindClose(hFs);
    }
    std::uint32_t lnLen = MAX_PATH;
    std::array<wchar_t, MAX_PATH> lnBuf{};
    if (HANDLE hFn = K32::InvokeFindFirstFileNameW(f1W.c_str(), 0U, &lnLen, lnBuf.data()).value_or(INVALID_HANDLE_VALUE); hFn != INVALID_HANDLE_VALUE)
    {
        lnLen = MAX_PATH;
        CbNt::Testing::ExpectBoolTrue(K32::InvokeFindNextFileNameW(hFn, &lnLen, lnBuf.data()), "InvokeFindNextFileNameW");
        ::FindClose(hFn);
    }
    HANDLE hChA = K32::InvokeFindFirstChangeNotificationA(dirA.c_str(), 0, FILE_NOTIFY_CHANGE_FILE_NAME).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hChA, INVALID_HANDLE_VALUE);
    EXPECT_NE(K32::InvokeFindNextChangeNotification(hChA).value_or(0), 0);
    EXPECT_NE(K32::InvokeFindCloseChangeNotification(hChA).value_or(0), 0);
    HANDLE hChW = K32::InvokeFindFirstChangeNotificationW(dirW.c_str(), 0, FILE_NOTIFY_CHANGE_FILE_NAME).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hChW, INVALID_HANDLE_VALUE);
    EXPECT_NE(K32::InvokeFindCloseChangeNotification(hChW).value_or(0), 0);

    std::uint32_t spc = 0U, bps = 0U, fc = 0U, tc = 0U;
    EXPECT_NE(K32::InvokeGetDiskFreeSpaceA("C:\\", &spc, &bps, &fc, &tc).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetDiskFreeSpaceW(L"C:\\", &spc, &bps, &fc, &tc).value_or(0), 0);
    ULARGE_INTEGER av{}, to{}, tf{};
    EXPECT_NE(K32::InvokeGetDiskFreeSpaceExA("C:\\", &av, &to, &tf).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetDiskFreeSpaceExW(L"C:\\", &av, &to, &tf).value_or(0), 0);
    std::array<char, 64> vnA{}, fsA{};
    std::uint32_t ser = 0U, mc = 0U, fl = 0U;
    EXPECT_NE(K32::InvokeGetVolumeInformationA("C:\\", vnA.data(), 64U, &ser, &mc, &fl, fsA.data(), 64U).value_or(0), 0);
    std::array<wchar_t, 64> vnW{}, fsW{};
    EXPECT_NE(K32::InvokeGetVolumeInformationW(L"C:\\", vnW.data(), 64U, &ser, &mc, &fl, fsW.data(), 64U).value_or(0), 0);
    HANDLE hF1 = ::CreateFileW(f1W.c_str(), FILE_READ_ATTRIBUTES, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0U, nullptr);
    if (hF1 != INVALID_HANDLE_VALUE)
    {
        EXPECT_NE(K32::InvokeGetVolumeInformationByHandleW(hF1, vnW.data(), 64U, &ser, &mc, &fl, fsW.data(), 64U).value_or(0), 0);
        ::CloseHandle(hF1);
    }
    std::array<char, MAX_PATH> evA{};
    if (HANDLE hFvA = K32::InvokeFindFirstVolumeA(evA.data(), MAX_PATH).value_or(INVALID_HANDLE_VALUE); hFvA != INVALID_HANDLE_VALUE)
    {
        CbNt::Testing::ExpectBoolTrue(K32::InvokeFindNextVolumeA(hFvA, evA.data(), MAX_PATH), "InvokeFindNextVolumeA");
        EXPECT_NE(K32::InvokeFindVolumeClose(hFvA).value_or(0), 0);
    }
    std::array<wchar_t, MAX_PATH> evW{};
    if (HANDLE hFvW = K32::InvokeFindFirstVolumeW(evW.data(), MAX_PATH).value_or(INVALID_HANDLE_VALUE); hFvW != INVALID_HANDLE_VALUE)
    {
        CbNt::Testing::ExpectBoolTrue(K32::InvokeFindNextVolumeW(hFvW, evW.data(), MAX_PATH), "InvokeFindNextVolumeW");
        EXPECT_NE(K32::InvokeFindVolumeClose(hFvW).value_or(0), 0);
    }

    std::array<char, MAX_PATH> pBufA{};
    std::array<wchar_t, MAX_PATH> pBufW{};
    EXPECT_GT(K32::InvokeSearchPathA(dirA.c_str(), "f1.txt", nullptr, MAX_PATH, pBufA.data(), nullptr).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeSearchPathW(dirW.c_str(), L"f1.txt", nullptr, MAX_PATH, pBufW.data(), nullptr).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetFullPathNameA(f1A.c_str(), MAX_PATH, pBufA.data(), nullptr).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetFullPathNameW(f1W.c_str(), MAX_PATH, pBufW.data(), nullptr).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetShortPathNameA(f1A.c_str(), pBufA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetShortPathNameW(f1W.c_str(), pBufW.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetLongPathNameA(f1A.c_str(), pBufA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetLongPathNameW(f1W.c_str(), pBufW.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetTempPathA(MAX_PATH, pBufA.data()).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetTempPathW(MAX_PATH, pBufW.data()).value_or(0U), 0U);
    EXPECT_NE(K32::InvokeGetTempFileNameA(dirA.c_str(), "cb", 0U, pBufA.data()).value_or(0U), 0U);
    EXPECT_NE(K32::InvokeGetTempFileNameW(dirW.c_str(), L"cw", 0U, pBufW.data()).value_or(0U), 0U);

    // B. NLS, Formatting (Currency/Number/Date/Time/Duration), Enums, Version, Time Conversions
    EXPECT_GT(K32::InvokeFormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, ERROR_SUCCESS, 0U, pBufA.data(), MAX_PATH, nullptr).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeFormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, ERROR_SUCCESS, 0U, pBufW.data(), MAX_PATH, nullptr).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeExpandEnvironmentStringsA("%SystemRoot%", pBufA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeExpandEnvironmentStringsW(L"%SystemRoot%", pBufW.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_EQ(K32::InvokeCompareStringA(LOCALE_INVARIANT, NORM_IGNORECASE, "ab", 2, "AB", 2).value_or(0), CSTR_EQUAL);
    EXPECT_EQ(K32::InvokeCompareStringW(LOCALE_INVARIANT, NORM_IGNORECASE, L"ab", 2, L"AB", 2).value_or(0), CSTR_EQUAL);
    EXPECT_EQ(K32::InvokeCompareStringEx(L"en-US", NORM_IGNORECASE, L"ab", 2, L"AB", 2, nullptr, nullptr, 0).value_or(0), CSTR_EQUAL);
    EXPECT_EQ(K32::InvokeCompareStringOrdinal(L"ab", 2, L"AB", 2, 1).value_or(0), CSTR_EQUAL);
    EXPECT_GT(K32::InvokeLCMapStringA(LOCALE_INVARIANT, LCMAP_UPPERCASE, "ab", 2, pBufA.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeLCMapStringW(LOCALE_INVARIANT, LCMAP_UPPERCASE, L"ab", 2, pBufW.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeLCMapStringEx(L"en-US", LCMAP_UPPERCASE, L"ab", 2, pBufW.data(), MAX_PATH, nullptr, nullptr, 0).value_or(0), 0);
    EXPECT_GT(K32::InvokeFoldStringA(MAP_FOLDDIGITS, "12", 2, pBufA.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeFoldStringW(MAP_FOLDDIGITS, L"12", 2, pBufW.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeNormalizeString(NormalizationC, L"e\u0301", 2, pBufW.data(), MAX_PATH).value_or(0), 0);
    EXPECT_NE(K32::InvokeIsNormalizedString(NormalizationC, L"ABC", 3).value_or(0), 0);
    EXPECT_GT(K32::InvokeIdnToAscii(0U, L"b\u00FCcher.example", -1, pBufW.data(), MAX_PATH).value_or(0), 0);
    std::array<wchar_t, MAX_PATH> idnUni{};
    EXPECT_GT(K32::InvokeIdnToUnicode(0U, pBufW.data(), -1, idnUni.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeIdnToNameprepUnicode(0U, L"EXAMPLE.COM", -1, idnUni.data(), MAX_PATH).value_or(0), 0);

    std::array<std::uint16_t, 4> ct{};
    EXPECT_NE(K32::InvokeGetStringTypeA(LOCALE_USER_DEFAULT, CT_CTYPE1, "A1", 2, ct.data()).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetStringTypeW(CT_CTYPE1, L"A1", 2, ct.data()).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetStringTypeExA(LOCALE_USER_DEFAULT, CT_CTYPE1, "A1", 2, ct.data()).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetStringTypeExW(LOCALE_USER_DEFAULT, CT_CTYPE1, L"A1", 2, ct.data()).value_or(0), 0);

    EXPECT_GT(K32::InvokeGetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_SISO639LANGNAME, pBufA.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetLocaleInfoW(LOCALE_USER_DEFAULT, LOCALE_SISO639LANGNAME, pBufW.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetLocaleInfoEx(L"en-US", LOCALE_SISO639LANGNAME, pBufW.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetCurrencyFormatA(LOCALE_USER_DEFAULT, 0U, "123.45", nullptr, pBufA.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetCurrencyFormatW(LOCALE_USER_DEFAULT, 0U, L"123.45", nullptr, pBufW.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetCurrencyFormatEx(L"en-US", 0U, L"123.45", nullptr, pBufW.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetNumberFormatA(LOCALE_USER_DEFAULT, 0U, "12345.67", nullptr, pBufA.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetNumberFormatW(LOCALE_USER_DEFAULT, 0U, L"12345.67", nullptr, pBufW.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetNumberFormatEx(L"en-US", 0U, L"12345.67", nullptr, pBufW.data(), MAX_PATH).value_or(0), 0);
    SYSTEMTIME stNow{};
    ::GetSystemTime(&stNow);
    EXPECT_GT(K32::InvokeGetDateFormatA(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &stNow, nullptr, pBufA.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetDateFormatW(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &stNow, nullptr, pBufW.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetDateFormatEx(L"en-US", DATE_SHORTDATE, &stNow, nullptr, pBufW.data(), MAX_PATH, nullptr).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetTimeFormatA(LOCALE_USER_DEFAULT, 0U, &stNow, nullptr, pBufA.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetTimeFormatW(LOCALE_USER_DEFAULT, 0U, &stNow, nullptr, pBufW.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetTimeFormatEx(L"en-US", 0U, &stNow, nullptr, pBufW.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetDurationFormat(LOCALE_USER_DEFAULT, 0U, nullptr, 36000000000ULL, L"hh:mm:ss", pBufW.data(), MAX_PATH).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetDurationFormatEx(L"en-US", 0U, nullptr, 36000000000ULL, L"hh:mm:ss", pBufW.data(), MAX_PATH).value_or(0), 0);

    std::uint32_t exCnt = 0U;
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumSystemLocalesA(std::bit_cast<void*>(&K32EnumStopA), LCID_INSTALLED), "InvokeEnumSystemLocalesA");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumSystemLocalesW(std::bit_cast<void*>(&K32EnumStopW), LCID_INSTALLED), "InvokeEnumSystemLocalesW");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumSystemLocalesEx(std::bit_cast<void*>(&K32EnumExStopW), LOCALE_ALL, std::bit_cast<std::intptr_t>(&exCnt), nullptr), "InvokeEnumSystemLocalesEx");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumSystemCodePagesA(std::bit_cast<void*>(&K32EnumStopA), CP_INSTALLED), "InvokeEnumSystemCodePagesA");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumSystemCodePagesW(std::bit_cast<void*>(&K32EnumStopW), CP_INSTALLED), "InvokeEnumSystemCodePagesW");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumSystemLanguageGroupsA(std::bit_cast<void*>(&K32EnumLangGrpA), LGRPID_INSTALLED, std::bit_cast<std::intptr_t>(&exCnt)), "InvokeEnumSystemLanguageGroupsA");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumSystemLanguageGroupsW(std::bit_cast<void*>(&K32EnumLangGrpW), LGRPID_INSTALLED, std::bit_cast<std::intptr_t>(&exCnt)), "InvokeEnumSystemLanguageGroupsW");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumUILanguagesA(std::bit_cast<void*>(&K32EnumUiLangA), 0U, std::bit_cast<std::intptr_t>(&exCnt)), "InvokeEnumUILanguagesA");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumUILanguagesW(std::bit_cast<void*>(&K32EnumUiLangW), 0U, std::bit_cast<std::intptr_t>(&exCnt)), "InvokeEnumUILanguagesW");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumDateFormatsA(std::bit_cast<void*>(&K32EnumStopA), LOCALE_USER_DEFAULT, DATE_SHORTDATE), "InvokeEnumDateFormatsA");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumDateFormatsW(std::bit_cast<void*>(&K32EnumStopW), LOCALE_USER_DEFAULT, DATE_SHORTDATE), "InvokeEnumDateFormatsW");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumDateFormatsExA(std::bit_cast<void*>(&K32EnumDateExA), LOCALE_USER_DEFAULT, DATE_SHORTDATE), "InvokeEnumDateFormatsExA");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumDateFormatsExW(std::bit_cast<void*>(&K32EnumDateExW), LOCALE_USER_DEFAULT, DATE_SHORTDATE), "InvokeEnumDateFormatsExW");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumDateFormatsExEx(std::bit_cast<void*>(&K32EnumDateExExW), L"en-US", DATE_SHORTDATE, std::bit_cast<std::intptr_t>(&exCnt)), "InvokeEnumDateFormatsExEx");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumTimeFormatsA(std::bit_cast<void*>(&K32EnumStopA), LOCALE_USER_DEFAULT, 0U), "InvokeEnumTimeFormatsA");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumTimeFormatsW(std::bit_cast<void*>(&K32EnumStopW), LOCALE_USER_DEFAULT, 0U), "InvokeEnumTimeFormatsW");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumTimeFormatsEx(std::bit_cast<void*>(&K32EnumTimeExW), L"en-US", 0U, std::bit_cast<std::intptr_t>(&exCnt)), "InvokeEnumTimeFormatsEx");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumCalendarInfoA(std::bit_cast<void*>(&K32EnumStopA), LOCALE_USER_DEFAULT, ENUM_ALL_CALENDARS, CAL_SCALNAME), "InvokeEnumCalendarInfoA");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumCalendarInfoW(std::bit_cast<void*>(&K32EnumStopW), LOCALE_USER_DEFAULT, ENUM_ALL_CALENDARS, CAL_SCALNAME), "InvokeEnumCalendarInfoW");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumCalendarInfoExA(std::bit_cast<void*>(&K32EnumCalExA), LOCALE_USER_DEFAULT, ENUM_ALL_CALENDARS, CAL_SCALNAME), "InvokeEnumCalendarInfoExA");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumCalendarInfoExW(std::bit_cast<void*>(&K32EnumCalExW), LOCALE_USER_DEFAULT, ENUM_ALL_CALENDARS, CAL_SCALNAME), "InvokeEnumCalendarInfoExW");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumCalendarInfoExEx(std::bit_cast<void*>(&K32EnumCalExExW), L"en-US", ENUM_ALL_CALENDARS, nullptr, CAL_SCALNAME, std::bit_cast<std::intptr_t>(&exCnt)), "InvokeEnumCalendarInfoExEx");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumSystemGeoID(GEOCLASS_NATION, 0, std::bit_cast<void*>(&K32EnumGeoId)), "InvokeEnumSystemGeoID");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumSystemGeoNames(GEOCLASS_NATION, std::bit_cast<void*>(&K32EnumGeoName), std::bit_cast<std::intptr_t>(&exCnt)), "InvokeEnumSystemGeoNames");
    EXPECT_GT(exCnt, 0U);

    OSVERSIONINFOEXA viA{};
    viA.dwOSVersionInfoSize = sizeof(viA);
    viA.dwMajorVersion = 6U;
    const std::uint64_t cond = K32::InvokeVerSetConditionMask(0ULL, VER_MAJORVERSION, VER_GREATER_EQUAL).value_or(0ULL);
    EXPECT_NE(K32::InvokeVerifyVersionInfoA(&viA, VER_MAJORVERSION, cond).value_or(0), 0);
    OSVERSIONINFOEXW viW{};
    viW.dwOSVersionInfoSize = sizeof(viW);
    viW.dwMajorVersion = 6U;
    EXPECT_NE(K32::InvokeVerifyVersionInfoW(&viW, VER_MAJORVERSION, cond).value_or(0), 0);

    FILETIME ftNow{}, ftLoc{}, ftBack{};
    ::GetSystemTimeAsFileTime(&ftNow);
    std::uint16_t dosDate = 0U, dosTime = 0U;
    EXPECT_NE(K32::InvokeFileTimeToDosDateTime(&ftNow, &dosDate, &dosTime).value_or(0), 0);
    EXPECT_NE(K32::InvokeDosDateTimeToFileTime(dosDate, dosTime, &ftBack).value_or(0), 0);
    EXPECT_NE(K32::InvokeFileTimeToLocalFileTime(&ftNow, &ftLoc).value_or(0), 0);
    EXPECT_NE(K32::InvokeLocalFileTimeToFileTime(&ftLoc, &ftBack).value_or(0), 0);
    DYNAMIC_TIME_ZONE_INFORMATION dtzi{};
    EXPECT_NE(K32::InvokeGetDynamicTimeZoneInformation(&dtzi).value_or(TIME_ZONE_ID_INVALID), TIME_ZONE_ID_INVALID);
    SYSTEMTIME stLoc{}, stUtc{};
    EXPECT_NE(K32::InvokeSystemTimeToTzSpecificLocalTime(nullptr, &stNow, &stLoc).value_or(0), 0);
    EXPECT_NE(K32::InvokeTzSpecificLocalTimeToSystemTime(nullptr, &stLoc, &stUtc).value_or(0), 0);

    // Additional pure local Kernel32 queries (ProcessorFeature, IsWow64Process2, timeGetTime/Period, uaw_wcs*)
    CbNt::Testing::ExpectBoolTrue(K32::InvokeIsProcessorFeaturePresent(PF_XMMI64_INSTRUCTIONS_AVAILABLE), "InvokeIsProcessorFeaturePresent");
    std::uint16_t procMach = 0U, natMach = 0U;
    EXPECT_NE(K32::InvokeIsWow64Process2(::GetCurrentProcess(), &procMach, &natMach).value_or(0), 0);
    EXPECT_NE(natMach, 0U);
    EXPECT_GT(K32::InvoketimeGetTime().value_or(0U), 0U);
    struct LocalMmTime { std::uint32_t wType; std::uint32_t ms; std::uint32_t pad[2]; };
    LocalMmTime mmt{ 1U /*TIME_MS*/, 0U, {} };
    EXPECT_EQ(K32::InvoketimeGetSystemTime(&mmt, sizeof(mmt)).value_or(1U), 0U);
    if (K32::InvoketimeBeginPeriod(16U).value_or(1U) == 0U)
    {
        EXPECT_EQ(K32::InvoketimeEndPeriod(16U).value_or(1U), 0U);
    }
    std::array<wchar_t, 16> uawBuf{};
    if (const auto rUaw = K32::Invokeuaw_wcscpy(uawBuf.data(), L"CBNT_UAW"); rUaw.has_value())
    {
        EXPECT_NE(K32::Invokeuaw_wcschr(uawBuf.data(), L'U').value_or(nullptr), nullptr);
        EXPECT_NE(K32::Invokeuaw_wcsrchr(uawBuf.data(), L'W').value_or(nullptr), nullptr);
    }

    // C. Isolated subprocesses for process-terminating & process-mutating Kernel32 APIs
    const auto rExit = Fix::RunSelfChildProbe("cap_k32_exit_process", 15000U);
    ASSERT_TRUE(rExit.launched);
    EXPECT_EQ(rExit.exitCode, 81U);

    const auto rTerm = Fix::RunSelfChildProbe("cap_k32_terminate_process", 15000U);
    ASSERT_TRUE(rTerm.launched);
    EXPECT_EQ(rTerm.exitCode, 82U);

    const auto rFatal = Fix::RunSelfChildProbe("cap_k32_fatal_exit", 15000U);
    ASSERT_TRUE(rFatal.launched);
    EXPECT_EQ(rFatal.exitCode, 83U);

    const auto rFf = Fix::RunSelfChildProbe("cap_k32_failfast", 15000U);
    ASSERT_TRUE(rFf.launched);
    EXPECT_NE(rFf.exitCode, 0U);

    const auto rMut = Fix::RunSelfChildProbe("cap_k32_mutators", 15000U);
    ASSERT_TRUE(rMut.launched);
    EXPECT_EQ(rMut.exitCode, 84U);
}
