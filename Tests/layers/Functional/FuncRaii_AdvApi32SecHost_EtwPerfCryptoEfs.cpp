/// @file FuncRaii_AdvApi32SecHost_EtwPerfCryptoEfs.cpp
/// @brief Strongly-typed RAII functional verification for `advapi32.dll` ETW/Trace/CveEventWrite,
///        Read-Only EventLog, PerfLib v2, Safer/CodeAuthz, Legacy CryptoAPI & SystemFunction001..041,
///        Credentials, EFS, WMI, Thread Wait Chain, Hiberboot, Dynamic TimeZone, AppMgmt/MSI, and Misc.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/AdvApi32Exports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <wmistr.h>
#include <evntrace.h>
#include <wincrypt.h>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace
{

namespace ADV = CbNt::Layers::AdvApi32;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectNtErr;
using CbNt::Testing::ExpectNtOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;
using CbNt::Testing::ExpectWin32Ok;

// ============================================================================
// Local ABI-matched structs, SEH guard & strict RAII resource wrappers
// ============================================================================
struct LocalEventDescriptor
{
    std::uint16_t id;
    std::uint8_t version;
    std::uint8_t channel;
    std::uint8_t level;
    std::uint8_t opcode;
    std::uint16_t task;
    std::uint64_t keyword;
};

struct LocalEventDataDescriptor
{
    std::uint64_t ptr;
    std::uint32_t size;
    std::uint32_t reserved;
};

struct LocalLsaUnicodeString
{
    std::uint16_t length;
    std::uint16_t maximumLength;
    wchar_t* buffer;
};

struct LocalUString
{
    std::uint32_t length;
    std::uint32_t maximumLength;
    std::uint8_t* buffer;
};

struct LocalSaferPropsV1
{
    std::uint32_t cbSize;
    std::uint32_t dwCheckFlags;
    const wchar_t* imagePath;
    HANDLE hImageFileHandle;
    std::uint32_t urlZoneId;
    std::uint8_t imageHash[64];
    std::uint32_t dwImageHashSize;
    LARGE_INTEGER imageSize;
    std::uint32_t hashAlgorithm;
    std::uint8_t* pByteBlock;
    HWND hWndParent;
    std::uint32_t dwWvtUiChoice;
};

struct LocalUsernameTargetA
{
    const char* userName;
};

struct LocalUsernameTargetW
{
    const wchar_t* userName;
};

struct LocalEfsCert
{
    std::uint32_t cbTotalLength;
    void* pUserSid;
    void* pCertBlob;
};

#pragma pack(push, 1)
struct LocalPlaintextAes128Blob
{
    BLOBHEADER hdr;
    DWORD cbKeySize;
    std::uint8_t rgbKeyData[16];
};
#pragma pack(pop)

class ScopedWinHandle final
{
public:
    ScopedWinHandle() noexcept = default;
    explicit ScopedWinHandle(HANDLE h) noexcept : m_h{ h } {}
    ~ScopedWinHandle() noexcept { Reset(); }
    ScopedWinHandle(const ScopedWinHandle&) = delete;
    ScopedWinHandle& operator=(const ScopedWinHandle&) = delete;

    void Reset(HANDLE h = nullptr) noexcept
    {
        if (m_h != nullptr && m_h != INVALID_HANDLE_VALUE)
        {
            ::CloseHandle(m_h);
        }
        m_h = h;
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_h; }

private:
    HANDLE m_h{ nullptr };
};

class ScopedLocalMem final
{
public:
    ScopedLocalMem() noexcept = default;
    explicit ScopedLocalMem(void* p) noexcept : m_p{ p } {}
    ~ScopedLocalMem() noexcept { Reset(); }
    ScopedLocalMem(const ScopedLocalMem&) = delete;
    ScopedLocalMem& operator=(const ScopedLocalMem&) = delete;

    void Reset(void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ::LocalFree(m_p);
        }
        m_p = p;
    }

private:
    void* m_p{ nullptr };
};

class ScopedEtwProvider final
{
public:
    ScopedEtwProvider() noexcept = default;
    explicit ScopedEtwProvider(std::uint64_t h) noexcept : m_h{ h } {}
    ~ScopedEtwProvider() noexcept { Reset(); }
    ScopedEtwProvider(const ScopedEtwProvider&) = delete;
    ScopedEtwProvider& operator=(const ScopedEtwProvider&) = delete;

    void Reset(std::uint64_t h = 0ULL) noexcept
    {
        if (m_h != 0ULL)
        {
            ExpectWin32Ok(ADV::InvokeEventUnregister(m_h), "EventUnregister[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] std::uint64_t Get() const noexcept { return m_h; }

private:
    std::uint64_t m_h{ 0ULL };
};

class ScopedEventLog final
{
public:
    ScopedEventLog() noexcept = default;
    explicit ScopedEventLog(HANDLE h) noexcept : m_h{ h } {}
    ~ScopedEventLog() noexcept { Reset(); }
    ScopedEventLog(const ScopedEventLog&) = delete;
    ScopedEventLog& operator=(const ScopedEventLog&) = delete;

    void Reset(HANDLE h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectBoolTrue(ADV::InvokeCloseEventLog(m_h), "CloseEventLog[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_h; }

private:
    HANDLE m_h{ nullptr };
};

class ScopedEventSource final
{
public:
    ScopedEventSource() noexcept = default;
    explicit ScopedEventSource(HANDLE h) noexcept : m_h{ h } {}
    ~ScopedEventSource() noexcept { Reset(); }
    ScopedEventSource(const ScopedEventSource&) = delete;
    ScopedEventSource& operator=(const ScopedEventSource&) = delete;

    void Reset(HANDLE h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectBoolTrue(ADV::InvokeDeregisterEventSource(m_h), "DeregisterEventSource[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_h; }

private:
    HANDLE m_h{ nullptr };
};

class ScopedPerfQuery final
{
public:
    ScopedPerfQuery() noexcept = default;
    explicit ScopedPerfQuery(HANDLE h) noexcept : m_h{ h } {}
    ~ScopedPerfQuery() noexcept { Reset(); }
    ScopedPerfQuery(const ScopedPerfQuery&) = delete;
    ScopedPerfQuery& operator=(const ScopedPerfQuery&) = delete;

    void Reset(HANDLE h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectWin32Ok(ADV::InvokePerfCloseQueryHandle(m_h), "PerfCloseQueryHandle[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_h; }

private:
    HANDLE m_h{ nullptr };
};

class ScopedPerfProvider final
{
public:
    ScopedPerfProvider() noexcept = default;
    explicit ScopedPerfProvider(HANDLE h) noexcept : m_h{ h } {}
    ~ScopedPerfProvider() noexcept { Reset(); }
    ScopedPerfProvider(const ScopedPerfProvider&) = delete;
    ScopedPerfProvider& operator=(const ScopedPerfProvider&) = delete;

    void Reset(HANDLE h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectWin32Ok(ADV::InvokePerfStopProvider(m_h), "PerfStopProvider[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_h; }

private:
    HANDLE m_h{ nullptr };
};

class ScopedCodeAuthzLevel final
{
public:
    ScopedCodeAuthzLevel() noexcept = default;
    explicit ScopedCodeAuthzLevel(void* h) noexcept : m_h{ h } {}
    ~ScopedCodeAuthzLevel() noexcept { Reset(); }
    ScopedCodeAuthzLevel(const ScopedCodeAuthzLevel&) = delete;
    ScopedCodeAuthzLevel& operator=(const ScopedCodeAuthzLevel&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectBoolTrue(ADV::InvokeCloseCodeAuthzLevel(m_h), "CloseCodeAuthzLevel[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }

private:
    void* m_h{ nullptr };
};

class ScopedCapiProv final
{
public:
    ScopedCapiProv() noexcept = default;
    explicit ScopedCapiProv(std::uintptr_t h) noexcept : m_h{ h } {}
    ~ScopedCapiProv() noexcept { Reset(); }
    ScopedCapiProv(const ScopedCapiProv&) = delete;
    ScopedCapiProv& operator=(const ScopedCapiProv&) = delete;

    void Reset(std::uintptr_t h = 0U) noexcept
    {
        if (m_h != 0U)
        {
            ExpectBoolTrue(ADV::InvokeCryptReleaseContext(m_h, 0U), "CryptReleaseContext[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] std::uintptr_t Get() const noexcept { return m_h; }

private:
    std::uintptr_t m_h{ 0U };
};

class ScopedCapiKey final
{
public:
    ScopedCapiKey() noexcept = default;
    explicit ScopedCapiKey(std::uintptr_t h) noexcept : m_h{ h } {}
    ~ScopedCapiKey() noexcept { Reset(); }
    ScopedCapiKey(const ScopedCapiKey&) = delete;
    ScopedCapiKey& operator=(const ScopedCapiKey&) = delete;

    void Reset(std::uintptr_t h = 0U) noexcept
    {
        if (m_h != 0U)
        {
            ExpectBoolTrue(ADV::InvokeCryptDestroyKey(m_h), "CryptDestroyKey[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] std::uintptr_t Get() const noexcept { return m_h; }

private:
    std::uintptr_t m_h{ 0U };
};

class ScopedCapiHash final
{
public:
    ScopedCapiHash() noexcept = default;
    explicit ScopedCapiHash(std::uintptr_t h) noexcept : m_h{ h } {}
    ~ScopedCapiHash() noexcept { Reset(); }
    ScopedCapiHash(const ScopedCapiHash&) = delete;
    ScopedCapiHash& operator=(const ScopedCapiHash&) = delete;

    void Reset(std::uintptr_t h = 0U) noexcept
    {
        if (m_h != 0U)
        {
            ExpectBoolTrue(ADV::InvokeCryptDestroyHash(m_h), "CryptDestroyHash[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] std::uintptr_t Get() const noexcept { return m_h; }

private:
    std::uintptr_t m_h{ 0U };
};

class ScopedCredMem final
{
public:
    ScopedCredMem() noexcept = default;
    explicit ScopedCredMem(void* p) noexcept : m_p{ p } {}
    ~ScopedCredMem() noexcept { Reset(); }
    ScopedCredMem(const ScopedCredMem&) = delete;
    ScopedCredMem& operator=(const ScopedCredMem&) = delete;

    void Reset(void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectVoidOk(ADV::InvokeCredFree(m_p), "CredFree[dtor]");
        }
        m_p = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_p; }

private:
    void* m_p{ nullptr };
};

class ScopedWctSession final
{
public:
    ScopedWctSession() noexcept = default;
    explicit ScopedWctSession(void* h) noexcept : m_h{ h } {}
    ~ScopedWctSession() noexcept { Reset(); }
    ScopedWctSession(const ScopedWctSession&) = delete;
    ScopedWctSession& operator=(const ScopedWctSession&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectVoidOk(ADV::InvokeCloseThreadWaitChainSession(m_h), "CloseThreadWaitChainSession[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }

private:
    void* m_h{ nullptr };
};

std::uint32_t WINAPI AdvEtwCtrlCb(std::uint32_t, void*, std::uint32_t*, void*) noexcept
{
    return 0U;
}

bool RunSfRpcSeh(void(*tramp)(void*) noexcept, void* ctx, DWORD* outExCode) noexcept
{
    __try
    {
        tramp(ctx);
        if (outExCode != nullptr)
        {
            *outExCode = 0U;
        }
        return true;
    }
    __except (GetExceptionCode() == 6U || GetExceptionCode() == 1722U || GetExceptionCode() == 1727U
        || GetExceptionCode() == 1775U || GetExceptionCode() == 1780U
        ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        if (outExCode != nullptr)
        {
            *outExCode = GetExceptionCode();
        }
        return true;
    }
}

template <typename Fn>
bool RunSfRpcGuard(Fn&& fn) noexcept
{
    auto thunk = [](void* p) noexcept { (*static_cast<Fn*>(p))(); };
    DWORD exCode = 0U;
    if (!RunSfRpcSeh(thunk, &fn, &exCode))
    {
        return false;
    }
    return exCode == 0U || exCode == 6U || exCode == 1722U || exCode == 1727U
        || exCode == 1775U || exCode == 1780U;
}

std::string NarrowAscii(const std::wstring& w)
{
    std::string out;
    out.reserve(w.size());
    for (const wchar_t ch : w)
    {
        out.push_back(static_cast<char>(ch & 0x7FU));
    }
    return out;
}

} // namespace

// ============================================================================
// 1. ETW Provider & Trace Enumeration, EventLog Read-Only, and PerfLib v2 RAII
// ============================================================================
TEST(Func_Raii_AdvApi32, EtwEventLogAndPerfLibRaii)
{
    // A. Live ETW Provider RAII + EventWrite* + EventActivityIdControl + CveEventWrite + EventAccess*
    GUID provGuid{ 0x8D112233U, 0x4455U, 0x4677U, { 0x88U, 0x99U, 0x10U, 0x20U, 0x30U, 0x40U, 0x50U, 0x60U } };
    {
        std::uint64_t rawReg = 0ULL;
        ExpectWin32Ok(ADV::InvokeEventRegister(&provGuid, nullptr, nullptr, &rawReg), "EventRegister[live]");
        ScopedEtwProvider etwProv{ rawReg };
        ASSERT_NE(etwProv.Get(), 0ULL);

        LocalEventDescriptor ed{ 1U, 0U, 0U, 4U, 0U, 0U, 0ULL };
        std::uint32_t payload = 0x12345678U;
        LocalEventDataDescriptor edd{ std::bit_cast<std::uintptr_t>(&payload), sizeof(payload), 0U };

        const auto rEn = ADV::InvokeEventEnabled(etwProv.Get(), &ed);
        ASSERT_TRUE(rEn.has_value());
        EXPECT_LE(*rEn, 1U);
        const auto rProvEn = ADV::InvokeEventProviderEnabled(etwProv.Get(), 4U, 0ULL);
        ASSERT_TRUE(rProvEn.has_value());
        EXPECT_LE(*rProvEn, 1U);

        ExpectWin32Ok(ADV::InvokeEventSetInformation(etwProv.Get(), 0U, nullptr, 0U), "EventSetInformation[class0]");
        ExpectWin32Ok(ADV::InvokeEventWrite(etwProv.Get(), &ed, 1U, &edd), "EventWrite[live]");
        // ntdll!EtwEventWriteStartScenario / EtwEventWriteEndScenario check EtwEventEnabled first and return
        // ERROR_INVALID_HANDLE (6) when no session has enabled our ephemeral provGuid, and ERROR_INVALID_PARAMETER (87) on null descriptor.
        if (*rEn != 0)
        {
            ExpectWin32Ok(ADV::InvokeEventWriteStartScenario(etwProv.Get(), &ed, 1U, &edd), "EventWriteStartScenario[live_enabled]");
            ExpectWin32Ok(ADV::InvokeEventWriteEndScenario(etwProv.Get(), &ed, 1U, &edd), "EventWriteEndScenario[live_enabled]");
        }
        else
        {
            ExpectValEq(ADV::InvokeEventWriteStartScenario(etwProv.Get(), &ed, 1U, &edd), static_cast<std::uint64_t>(ERROR_INVALID_HANDLE), "EventWriteStartScenario[disabled]");
            ExpectValEq(ADV::InvokeEventWriteEndScenario(etwProv.Get(), &ed, 1U, &edd), static_cast<std::uint64_t>(ERROR_INVALID_HANDLE), "EventWriteEndScenario[disabled]");
        }
        ExpectValEq(ADV::InvokeEventWriteStartScenario(etwProv.Get(), nullptr, 0U, nullptr), static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER), "EventWriteStartScenario[null_desc]");
        ExpectValEq(ADV::InvokeEventWriteEndScenario(etwProv.Get(), nullptr, 0U, nullptr), static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER), "EventWriteEndScenario[null_desc]");
        ExpectWin32Ok(ADV::InvokeEventWriteTransfer(etwProv.Get(), &ed, nullptr, nullptr, 1U, &edd), "EventWriteTransfer[live]");
        ExpectWin32Ok(ADV::InvokeEventWriteEx(etwProv.Get(), &ed, 0ULL, 0U, nullptr, nullptr, 1U, &edd), "EventWriteEx[live]");
        ExpectWin32Ok(ADV::InvokeEventWriteString(etwProv.Get(), 4U, 0ULL, L"CbntRaiiEtwMsg"), "EventWriteString[live]");

        GUID actGuid{};
        ExpectWin32Ok(ADV::InvokeEventActivityIdControl(3U /*EVENT_ACTIVITY_CTRL_CREATE_ID*/, &actGuid), "EventActivityIdControl[create]");

        // CveEventWrite (drop_to_0, >= 2 calls)
        ExpectValEq(ADV::InvokeCveEventWrite(L"CVE-2025-00001", L"CbntRaiiCheck"), 0ULL, "CveEventWrite[sample]");
        ExpectValEq(ADV::InvokeCveEventWrite(L"", L""), 0ULL, "CveEventWrite[empty]");

        // CreateTraceInstanceId (drop_to_0, >= 2 calls)
        std::array<std::uint8_t, 64> instInfo{};
        ExpectWin32Err(ADV::InvokeCreateTraceInstanceId(nullptr, nullptr), "CreateTraceInstanceId[null]");
        ExpectWin32Err(ADV::InvokeCreateTraceInstanceId(nullptr, instInfo.data()), "CreateTraceInstanceId[null_reg]");

        // EventAccessControl (drop_to_0, >= 2 calls) + EventAccessRemove
        std::array<std::uint8_t, 32> badSid{};
        ExpectWin32Err(ADV::InvokeEventAccessControl(&provGuid, 0U, nullptr, 0U, 0U), "EventAccessControl[null_sid]");
        ExpectWin32Err(ADV::InvokeEventAccessControl(&provGuid, 1U, badSid.data(), 0U, 1U), "EventAccessControl[bad_sid]");
        ExpectWin32Err(ADV::InvokeEventAccessRemove(&provGuid), "EventAccessRemove[missing]");
    }

    // B. Two-phase EnumerateTraceGuids / EnumerateTraceGuidsEx + Live QueryAllTracesA/W + Trace* boundaries
    {
        // EnumerateTraceGuids (2-phase: 1-slot query -> ERROR_MORE_DATA + count -> full fill!)
        TRACE_GUID_PROPERTIES oneProp{};
        void* onePtr = &oneProp;
        std::uint32_t guidCount = 0U;
        const auto rEtg1 = ADV::InvokeEnumerateTraceGuids(&onePtr, 1U, &guidCount);
        ASSERT_TRUE(rEtg1.has_value());
        if (*rEtg1 == ERROR_MORE_DATA && guidCount > 1U && guidCount <= 8192U)
        {
            const std::uint32_t cap = guidCount + 64U;
            std::vector<TRACE_GUID_PROPERTIES> props(cap);
            std::vector<void*> ptrs(cap);
            for (std::uint32_t i = 0U; i < cap; ++i)
            {
                ptrs[i] = &props[i];
            }
            std::uint32_t outCount = 0U;
            ExpectWin32Ok(ADV::InvokeEnumerateTraceGuids(ptrs.data(), cap, &outCount), "EnumerateTraceGuids[fill]");
            EXPECT_GT(outCount, 0U);
        }
        else
        {
            ExpectWin32Ok(rEtg1, "EnumerateTraceGuids[single]");
        }

        // EnumerateTraceGuidsEx (2-phase!)
        std::uint32_t cbEx = 0U;
        ExpectWin32Err(ADV::InvokeEnumerateTraceGuidsEx(0U, nullptr, 0U, nullptr, 0U, &cbEx), "EnumerateTraceGuidsEx[size]");
        if (cbEx > 0U && cbEx <= 4U * 1024U * 1024U)
        {
            std::vector<std::uint8_t> exBuf(static_cast<std::size_t>(cbEx) + 512U, 0U);
            std::uint32_t cbExOut = 0U;
            ExpectWin32Ok(
                ADV::InvokeEnumerateTraceGuidsEx(0U, nullptr, 0U, exBuf.data(), static_cast<std::uint32_t>(exBuf.size()), &cbExOut),
                "EnumerateTraceGuidsEx[fill]");
        }

        // QueryAllTracesA/W live positive + null boundary
        constexpr std::size_t kSlotBytes = 2048U;
        constexpr std::uint32_t kInitSlots = 64U;
        auto initSlots = [](std::vector<std::array<std::uint8_t, kSlotBytes>>& storage, std::vector<void*>& ptrs, std::uint32_t count)
        {
            storage.assign(count, {});
            ptrs.resize(count);
            for (std::uint32_t i = 0U; i < count; ++i)
            {
                auto* p = std::bit_cast<EVENT_TRACE_PROPERTIES*>(storage[i].data());
                p->Wnode.BufferSize = static_cast<ULONG>(kSlotBytes);
                p->LoggerNameOffset = sizeof(EVENT_TRACE_PROPERTIES);
                p->LogFileNameOffset = sizeof(EVENT_TRACE_PROPERTIES) + 512U;
                ptrs[i] = p;
            }
        };

        std::vector<std::array<std::uint8_t, kSlotBytes>> slotsA;
        std::vector<void*> ptrsA;
        initSlots(slotsA, ptrsA, kInitSlots);
        std::uint32_t cntA = 0U;
        const auto rAllA = ADV::InvokeQueryAllTracesA(ptrsA.data(), kInitSlots, &cntA);
        ASSERT_TRUE(rAllA.has_value());
        if (*rAllA == ERROR_MORE_DATA && cntA > kInitSlots && cntA <= 512U)
        {
            initSlots(slotsA, ptrsA, cntA);
            std::uint32_t cntA2 = 0U;
            ExpectWin32Ok(ADV::InvokeQueryAllTracesA(ptrsA.data(), cntA, &cntA2), "QueryAllTracesA[resized]");
        }
        else
        {
            ExpectWin32Ok(rAllA, "QueryAllTracesA[live]");
        }

        std::vector<std::array<std::uint8_t, kSlotBytes>> slotsW;
        std::vector<void*> ptrsW;
        initSlots(slotsW, ptrsW, kInitSlots);
        std::uint32_t cntW = 0U;
        const auto rAllW = ADV::InvokeQueryAllTracesW(ptrsW.data(), kInitSlots, &cntW);
        ASSERT_TRUE(rAllW.has_value());
        if (*rAllW == ERROR_MORE_DATA && cntW > kInitSlots && cntW <= 512U)
        {
            initSlots(slotsW, ptrsW, cntW);
            std::uint32_t cntW2 = 0U;
            ExpectWin32Ok(ADV::InvokeQueryAllTracesW(ptrsW.data(), cntW, &cntW2), "QueryAllTracesW[resized]");
        }
        else
        {
            ExpectWin32Ok(rAllW, "QueryAllTracesW[live]");
        }

        // RegisterTraceGuidsA/W live positive + UnregisterTraceGuids
        std::uint64_t rTrA = 0ULL;
        ExpectWin32Ok(ADV::InvokeRegisterTraceGuidsA(std::bit_cast<void*>(&AdvEtwCtrlCb), nullptr, &provGuid, 0U, nullptr, nullptr, nullptr, &rTrA), "RegisterTraceGuidsA[live]");
        if (rTrA != 0ULL) ExpectWin32Ok(ADV::InvokeUnregisterTraceGuids(rTrA), "UnregisterTraceGuids[A]");

        std::uint64_t rTrW = 0ULL;
        ExpectWin32Ok(ADV::InvokeRegisterTraceGuidsW(std::bit_cast<void*>(&AdvEtwCtrlCb), nullptr, &provGuid, 0U, nullptr, nullptr, nullptr, &rTrW), "RegisterTraceGuidsW[live]");
        if (rTrW != 0ULL) ExpectWin32Ok(ADV::InvokeUnregisterTraceGuids(rTrW), "UnregisterTraceGuids[W]");

        // QueryTraceA/W (drop_to_0, >= 2 calls each) & TraceQueryInformation (drop_to_0, >= 2 calls)
        std::array<std::uint8_t, 256> trBuf{};
        ExpectWin32Err(ADV::InvokeQueryTraceA(0ULL, "CbntNoSession", nullptr), "QueryTraceA[null_props]");
        ExpectWin32Err(ADV::InvokeQueryTraceA(0ULL, "", trBuf.data()), "QueryTraceA[empty]");
        ExpectWin32Err(ADV::InvokeQueryTraceW(0ULL, L"CbntNoSession", nullptr), "QueryTraceW[null_props]");
        ExpectWin32Err(ADV::InvokeQueryTraceW(0ULL, L"", trBuf.data()), "QueryTraceW[empty]");

        std::uint32_t trRetLen = 0U;
        ExpectWin32Err(ADV::InvokeTraceQueryInformation(0ULL, 0U, nullptr, 0U, nullptr), "TraceQueryInformation[null_ret]");
        ExpectWin32Err(ADV::InvokeTraceQueryInformation(0ULL, 0U, nullptr, 0U, &trRetLen), "TraceQueryInformation[with_ret]");

        // Remaining drop_to_1 Trace* 2nd boundaries
        constexpr std::uint64_t kBadTr = static_cast<std::uintptr_t>(~static_cast<std::uintptr_t>(0U));
        ExpectWin32Err(ADV::InvokeCloseTrace(0ULL), "CloseTrace[zero]");
        ExpectWin32Err(ADV::InvokeControlTraceA(0ULL, "CbntNone", trBuf.data(), 0U), "ControlTraceA[none]");
        ExpectWin32Err(ADV::InvokeControlTraceW(0ULL, L"CbntNone", trBuf.data(), 0U), "ControlTraceW[none]");
        ExpectWin32Err(ADV::InvokeEnableTrace(1U, 0U, 4U, &provGuid, 0ULL), "EnableTrace[en1]");
        ExpectWin32Err(ADV::InvokeEnableTraceEx(&provGuid, nullptr, 0ULL, 1U, 4U, 0ULL, 0ULL, 0U, nullptr), "EnableTraceEx[en1]");
        ExpectWin32Err(ADV::InvokeEnableTraceEx2(0ULL, &provGuid, 1U, 4U, 0ULL, 0ULL, 0U, nullptr), "EnableTraceEx2[en1]");
        ExpectWin32Err(ADV::InvokeFlushTraceA(0ULL, "CbntNone", trBuf.data()), "FlushTraceA[none]");
        ExpectWin32Err(ADV::InvokeFlushTraceW(0ULL, L"CbntNone", trBuf.data()), "FlushTraceW[none]");
        ExpectValIn(ADV::InvokeOpenTraceA(trBuf.data()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceA[empty]");
        ExpectValIn(ADV::InvokeOpenTraceW(trBuf.data()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceW[empty]");
        FILETIME ft0{};
        ExpectWin32Err(ADV::InvokeProcessTrace(nullptr, 0U, &ft0, &ft0), "ProcessTrace[zero]");
        ExpectWin32Err(ADV::InvokeQueryTraceProcessingHandle(kBadTr, 1U, nullptr, 0U, nullptr, 0U, &trRetLen), "QueryTraceProcessingHandle[c1]");
        std::uint64_t stH = 0ULL;
        ExpectWin32Err(ADV::InvokeStartTraceA(&stH, "CbntNone", nullptr), "StartTraceA[none]");
        ExpectWin32Err(ADV::InvokeStartTraceW(&stH, L"CbntNone", nullptr), "StartTraceW[none]");
        ExpectWin32Err(ADV::InvokeStopTraceA(0ULL, "CbntNone", nullptr), "StopTraceA[none]");
        ExpectWin32Err(ADV::InvokeStopTraceW(0ULL, L"CbntNone", nullptr), "StopTraceW[none]");
        ExpectWin32Err(ADV::InvokeUpdateTraceA(0ULL, "CbntNone", nullptr), "UpdateTraceA[none]");
        ExpectWin32Err(ADV::InvokeUpdateTraceW(0ULL, L"CbntNone", nullptr), "UpdateTraceW[none]");
        ExpectWin32Err(ADV::InvokeTraceEvent(0ULL, trBuf.data()), "TraceEvent[zero]");
        ExpectWin32Err(ADV::InvokeTraceEventInstance(0ULL, trBuf.data(), nullptr, nullptr), "TraceEventInstance[zero]");
        std::array<std::uintptr_t, 4> vaBuf{};
        ExpectWin32Err(ADV::InvokeTraceMessageVa(0ULL, 1U, &provGuid, 2U, vaBuf.data()), "TraceMessageVa[zero]");
        ExpectWin32Err(ADV::InvokeTraceSetInformation(0ULL, 1U, nullptr, 0U), "TraceSetInformation[c1]");
    }

    // C. Read-only EventLog RAII + 2-phase ReadEventLogA/W + EventSource RAII + boundaries
    {
        const auto rEvLog = ADV::InvokeOpenEventLogW(nullptr, L"Application");
        ExpectPtrNonNull(rEvLog, "OpenEventLogW[Application]");
        ScopedEventLog evLog{ *rEvLog };

        std::uint32_t numRecs = 0U;
        std::uint32_t oldestRec = 0U;
        ExpectBoolTrue(ADV::InvokeGetNumberOfEventLogRecords(evLog.Get(), &numRecs), "GetNumberOfEventLogRecords[App]");
        ExpectBoolTrue(ADV::InvokeGetOldestEventLogRecord(evLog.Get(), &oldestRec), "GetOldestEventLogRecord[App]");

        std::uint32_t bytesRead = 0U;
        std::uint32_t minNeeded = 0U;
        std::array<std::uint8_t, 4> tinyBuf{};
        if (numRecs > 0U)
        {
            ExpectBoolFalse(
                ADV::InvokeReadEventLogA(evLog.Get(), EVENTLOG_SEQUENTIAL_READ | EVENTLOG_BACKWARDS_READ, 0U, tinyBuf.data(), 4U, &bytesRead, &minNeeded),
                "ReadEventLogA[size]");
            if (minNeeded > 0U && minNeeded <= 1024U * 1024U)
            {
                std::vector<std::uint8_t> recBufA(static_cast<std::size_t>(minNeeded) + 256U, 0U);
                ExpectBoolTrue(
                    ADV::InvokeReadEventLogA(evLog.Get(), EVENTLOG_SEQUENTIAL_READ | EVENTLOG_BACKWARDS_READ, 0U, recBufA.data(), static_cast<std::uint32_t>(recBufA.size()), &bytesRead, &minNeeded),
                    "ReadEventLogA[fill]");
            }

            minNeeded = 0U;
            ExpectBoolFalse(
                ADV::InvokeReadEventLogW(evLog.Get(), EVENTLOG_SEQUENTIAL_READ | EVENTLOG_BACKWARDS_READ, 0U, tinyBuf.data(), 4U, &bytesRead, &minNeeded),
                "ReadEventLogW[size]");
            if (minNeeded > 0U && minNeeded <= 1024U * 1024U)
            {
                std::vector<std::uint8_t> recBufW(static_cast<std::size_t>(minNeeded) + 256U, 0U);
                ExpectBoolTrue(
                    ADV::InvokeReadEventLogW(evLog.Get(), EVENTLOG_SEQUENTIAL_READ | EVENTLOG_BACKWARDS_READ, 0U, recBufW.data(), static_cast<std::uint32_t>(recBufW.size()), &bytesRead, &minNeeded),
                    "ReadEventLogW[fill]");
            }
        }
        else
        {
            ExpectBoolFalse(ADV::InvokeReadEventLogA(nullptr, 0U, 0U, nullptr, 0U, &bytesRead, &minNeeded), "ReadEventLogA[null]");
            ExpectBoolFalse(ADV::InvokeReadEventLogW(nullptr, 0U, 0U, nullptr, 0U, &bytesRead, &minNeeded), "ReadEventLogW[null]");
        }

        const auto rSrcA = ADV::InvokeRegisterEventSourceA(nullptr, "Application");
        ExpectPtrNonNull(rSrcA, "RegisterEventSourceA[App]");
        ScopedEventSource srcAGuard{ *rSrcA };

        const auto rSrcW = ADV::InvokeRegisterEventSourceW(nullptr, L"Application");
        ExpectPtrNonNull(rSrcW, "RegisterEventSourceW[App]");
        ScopedEventSource srcWGuard{ *rSrcW };

        ExpectBoolFalse(ADV::InvokeBackupEventLogA(INVALID_HANDLE_VALUE, "Z:\\cbnt_none.evtx"), "BackupEventLogA[inv]");
        ExpectBoolFalse(ADV::InvokeBackupEventLogW(INVALID_HANDLE_VALUE, L"Z:\\cbnt_none.evtx"), "BackupEventLogW[inv]");
        ExpectBoolFalse(ADV::InvokeClearEventLogA(INVALID_HANDLE_VALUE, nullptr), "ClearEventLogA[inv]");
        ExpectBoolFalse(ADV::InvokeClearEventLogW(INVALID_HANDLE_VALUE, nullptr), "ClearEventLogW[inv]");
        ExpectBoolFalse(ADV::InvokeNotifyChangeEventLog(INVALID_HANDLE_VALUE, nullptr), "NotifyChangeEventLog[inv]");
        ExpectBoolFalse(ADV::InvokeReportEventA(INVALID_HANDLE_VALUE, EVENTLOG_INFORMATION_TYPE, 0U, 1U, nullptr, 0U, 0U, nullptr, nullptr), "ReportEventA[inv]");
        ExpectBoolFalse(ADV::InvokeReportEventW(INVALID_HANDLE_VALUE, EVENTLOG_INFORMATION_TYPE, 0U, 1U, nullptr, 0U, 0U, nullptr, nullptr), "ReportEventW[inv]");
    }

    // D. Live PerfLib v2 RAII: PerfOpenQueryHandle / PerfEnumerateCounterSet (2-phase) /
    //    PerfQueryCounterSetRegistrationInfo (drop_to_0, 2-phase!) + all Perf* drop_to_0 boundaries
    {
        HANDLE rawQuery = nullptr;
        ExpectWin32Ok(ADV::InvokePerfOpenQueryHandle(nullptr, &rawQuery), "PerfOpenQueryHandle[local]");
        ScopedPerfQuery perfQuery{ rawQuery };
        ASSERT_NE(perfQuery.Get(), nullptr);

        std::uint32_t cSets = 0U;
        ExpectWin32Err(ADV::InvokePerfEnumerateCounterSet(nullptr, nullptr, 0U, &cSets), "PerfEnumerateCounterSet[size]");
        ASSERT_GT(cSets, 0U);
        std::vector<GUID> counterSets(static_cast<std::size_t>(cSets) + 32U);
        std::uint32_t cSetsActual = 0U;
        ExpectWin32Ok(
            ADV::InvokePerfEnumerateCounterSet(nullptr, counterSets.data(), static_cast<std::uint32_t>(counterSets.size()), &cSetsActual),
            "PerfEnumerateCounterSet[fill]");
        ASSERT_GT(cSetsActual, 0U);

        // PerfQueryCounterSetRegistrationInfo (drop_to_0): 2-phase positive on live counterSets[0] + invalid boundary!
        std::uint32_t cbRegInfo = 0U;
        ExpectWin32Err(
            ADV::InvokePerfQueryCounterSetRegistrationInfo(nullptr, &counterSets[0], 1U /*PERF_REG_COUNTERSET_STRUCT*/, 0U, nullptr, 0U, &cbRegInfo),
            "PerfQueryCounterSetRegistrationInfo[size]");
        if (cbRegInfo > 0U && cbRegInfo <= 1024U * 1024U)
        {
            std::vector<std::uint8_t> regBuf(static_cast<std::size_t>(cbRegInfo) + 256U, 0U);
            std::uint32_t cbRegOut = 0U;
            ExpectWin32Ok(
                ADV::InvokePerfQueryCounterSetRegistrationInfo(nullptr, &counterSets[0], 1U, 0U, regBuf.data(), static_cast<std::uint32_t>(regBuf.size()), &cbRegOut),
                "PerfQueryCounterSetRegistrationInfo[fill]");
        }
        GUID badPerfGuid{};
        ExpectWin32Err(
            ADV::InvokePerfQueryCounterSetRegistrationInfo(nullptr, &badPerfGuid, 0xFFFFFFFFU, 0U, nullptr, 0U, &cbRegInfo),
            "PerfQueryCounterSetRegistrationInfo[invalid]");

        // PerfEnumerateCounterSetInstances (2nd flow)
        std::uint32_t cbInst = 0U;
        ExpectWin32Err(ADV::InvokePerfEnumerateCounterSetInstances(nullptr, &badPerfGuid, nullptr, 0U, &cbInst), "PerfEnumerateCounterSetInstances[missing]");

        // PerfStartProvider (live positive + RAII PerfStopProvider!) & PerfStartProviderEx (drop_to_0, >= 2 calls)
        GUID myPerfProv{ 0x9E223344U, 0x5566U, 0x4788U, { 0x89U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0x11U, 0x22U } };
        HANDLE hPerfProv = nullptr;
        const auto rPStart = ADV::InvokePerfStartProvider(&myPerfProv, nullptr, &hPerfProv);
        ASSERT_TRUE(rPStart.has_value());
        ScopedPerfProvider perfProv{ (*rPStart == 0U) ? hPerfProv : nullptr };
        if (*rPStart != 0U)
        {
            EXPECT_EQ(hPerfProv, nullptr);
        }

        ExpectWin32Err(ADV::InvokePerfStartProviderEx(nullptr, nullptr, nullptr), "PerfStartProviderEx[null]");
        ExpectWin32Err(ADV::InvokePerfStartProviderEx(&myPerfProv, nullptr, nullptr), "PerfStartProviderEx[null_out]");

        // All remaining Perf* drop_to_0 APIs (>= 2 distinct calls each; never pass INVALID_HANDLE_VALUE
        // because PerfQueryInstance dereferences non-null ProviderHandle as an in-process PPERF_PROVIDER pointer!)
        std::array<std::uint8_t, 32> pBuf{};
        std::uint32_t pActual = 0U;
        ExpectWin32Err(ADV::InvokePerfAddCounters(nullptr, nullptr, 0U), "PerfAddCounters[null]");
        ExpectWin32Err(ADV::InvokePerfAddCounters(perfQuery.Get(), pBuf.data(), 16U), "PerfAddCounters[small]");

        ExpectWin32Err(ADV::InvokePerfDeleteCounters(nullptr, nullptr, 0U), "PerfDeleteCounters[null]");
        ExpectWin32Err(ADV::InvokePerfDeleteCounters(perfQuery.Get(), pBuf.data(), 0U), "PerfDeleteCounters[small]");

        ExpectWin32Err(ADV::InvokePerfQueryCounterData(nullptr, nullptr, 0U, nullptr), "PerfQueryCounterData[null]");
        ExpectWin32Err(ADV::InvokePerfQueryCounterData(nullptr, pBuf.data(), 16U, &pActual), "PerfQueryCounterData[buf]");

        ExpectWin32Err(ADV::InvokePerfQueryCounterInfo(nullptr, nullptr, 0U, nullptr), "PerfQueryCounterInfo[null]");
        ExpectWin32Err(ADV::InvokePerfQueryCounterInfo(nullptr, pBuf.data(), 16U, &pActual), "PerfQueryCounterInfo[buf]");

        ExpectWin32Err(ADV::InvokePerfSetCounterSetInfo(nullptr, nullptr, 0U), "PerfSetCounterSetInfo[null]");
        ExpectWin32Err(ADV::InvokePerfSetCounterSetInfo(perfProv.Get(), pBuf.data(), 0U), "PerfSetCounterSetInfo[small]");

        ExpectPtrNull(ADV::InvokePerfQueryInstance(nullptr, nullptr, nullptr, 0U), "PerfQueryInstance[null]");
        ExpectPtrNull(ADV::InvokePerfQueryInstance(perfProv.Get(), &myPerfProv, L"Inst", 1U), "PerfQueryInstance[missing]");

        ExpectWin32Err(ADV::InvokePerfDeleteInstance(nullptr, nullptr), "PerfDeleteInstance[null]");
        ExpectWin32Err(ADV::InvokePerfDeleteInstance(perfProv.Get(), nullptr), "PerfDeleteInstance[null_inst]");

        ExpectWin32Err(ADV::InvokePerfSetULongCounterValue(nullptr, nullptr, 0U, 0U), "PerfSetULongCounterValue[null]");
        ExpectWin32Err(ADV::InvokePerfSetULongCounterValue(perfProv.Get(), nullptr, 1U, 10U), "PerfSetULongCounterValue[null_inst]");

        ExpectWin32Err(ADV::InvokePerfSetULongLongCounterValue(nullptr, nullptr, 0U, 0ULL), "PerfSetULongLongCounterValue[null]");
        ExpectWin32Err(ADV::InvokePerfSetULongLongCounterValue(perfProv.Get(), nullptr, 1U, 10ULL), "PerfSetULongLongCounterValue[null_inst]");

        ExpectWin32Err(ADV::InvokePerfIncrementULongCounterValue(nullptr, nullptr, 0U, 0U), "PerfIncrementULongCounterValue[null]");
        ExpectWin32Err(ADV::InvokePerfIncrementULongCounterValue(perfProv.Get(), nullptr, 1U, 1U), "PerfIncrementULongCounterValue[null_inst]");

        ExpectWin32Err(ADV::InvokePerfIncrementULongLongCounterValue(nullptr, nullptr, 0U, 0ULL), "PerfIncrementULongLongCounterValue[null]");
        ExpectWin32Err(ADV::InvokePerfIncrementULongLongCounterValue(perfProv.Get(), nullptr, 1U, 1ULL), "PerfIncrementULongLongCounterValue[null_inst]");

        ExpectWin32Err(ADV::InvokePerfDecrementULongCounterValue(nullptr, nullptr, 0U, 0U), "PerfDecrementULongCounterValue[null]");
        ExpectWin32Err(ADV::InvokePerfDecrementULongCounterValue(perfProv.Get(), nullptr, 1U, 1U), "PerfDecrementULongCounterValue[null_inst]");

        ExpectWin32Err(ADV::InvokePerfDecrementULongLongCounterValue(nullptr, nullptr, 0U, 0ULL), "PerfDecrementULongLongCounterValue[null]");
        ExpectWin32Err(ADV::InvokePerfDecrementULongLongCounterValue(perfProv.Get(), nullptr, 1U, 1ULL), "PerfDecrementULongLongCounterValue[null_inst]");

        ExpectWin32Err(ADV::InvokePerfSetCounterRefValue(nullptr, nullptr, 0U, nullptr), "PerfSetCounterRefValue[null]");
        ExpectWin32Err(ADV::InvokePerfSetCounterRefValue(nullptr, pBuf.data(), 16U, pBuf.data()), "PerfSetCounterRefValue[buf]");
    }
}

// ============================================================================
// 2. Safer / CodeAuthz RAII + Legacy CryptoAPI + SystemFunction001..041 Crypto
// ============================================================================
TEST(Func_Raii_AdvApi32, SaferCryptoApiAndSystemFunctionsRaii)
{
    // A. Live Safer / CodeAuthz RAII: CreateCodeAuthzLevel -> SaferGetLevelInformation (2-phase) ->
    //    GetInformationCodeAuthzLevelW (2-phase) -> SaferGetPolicyInformation (2-phase) ->
    //    GetInformationCodeAuthzPolicyW (2-phase) -> SaferComputeTokenFromLevel ->
    //    ComputeAccessTokenFromCodeAuthzLevel -> SaferIdentifyLevel -> CloseCodeAuthzLevel
    {
        void* rawLvl = nullptr;
        ExpectBoolTrue(
            ADV::InvokeCreateCodeAuthzLevel(1U /*SAFER_SCOPEID_MACHINE*/, 0x40000U /*UNRESTRICTED*/, 1U /*OPEN*/, &rawLvl, nullptr),
            "CreateCodeAuthzLevel[unrestricted]");
        ScopedCodeAuthzLevel lvl{ rawLvl };
        ASSERT_NE(lvl.Get(), nullptr);

        // SaferGetLevelInformation (drop_to_0): 2-phase positive + null negative
        std::uint32_t cbLvlInfo = 0U;
        ExpectBoolFalse(ADV::InvokeSaferGetLevelInformation(lvl.Get(), 1U /*SaferObjectLevelId*/, nullptr, 0U, &cbLvlInfo), "SaferGetLevelInformation[size]");
        ASSERT_EQ(cbLvlInfo, sizeof(std::uint32_t));
        std::uint32_t lvlIdVal = 0U;
        ExpectBoolTrue(ADV::InvokeSaferGetLevelInformation(lvl.Get(), 1U, &lvlIdVal, sizeof(lvlIdVal), &cbLvlInfo), "SaferGetLevelInformation[fill]");
        EXPECT_EQ(lvlIdVal, 0x40000U);
        ExpectBoolFalse(ADV::InvokeSaferGetLevelInformation(nullptr, 0U, nullptr, 0U, nullptr), "SaferGetLevelInformation[null]");

        // GetInformationCodeAuthzLevelW (drop_to_0): 2-phase positive + null negative
        cbLvlInfo = 0U;
        ExpectBoolFalse(ADV::InvokeGetInformationCodeAuthzLevelW(lvl.Get(), 1U, nullptr, 0U, &cbLvlInfo), "GetInformationCodeAuthzLevelW[size]");
        ASSERT_EQ(cbLvlInfo, sizeof(std::uint32_t));
        lvlIdVal = 0U;
        ExpectBoolTrue(ADV::InvokeGetInformationCodeAuthzLevelW(lvl.Get(), 1U, &lvlIdVal, sizeof(lvlIdVal), &cbLvlInfo), "GetInformationCodeAuthzLevelW[fill]");
        EXPECT_EQ(lvlIdVal, 0x40000U);
        ExpectBoolFalse(ADV::InvokeGetInformationCodeAuthzLevelW(INVALID_HANDLE_VALUE, 0U, nullptr, 0U, nullptr), "GetInformationCodeAuthzLevelW[inv]");

        // SaferGetPolicyInformation (drop_to_0): 2-phase positive + invalid scope negative
        std::uint32_t cbPolInfo = 0U;
        ExpectBoolFalse(ADV::InvokeSaferGetPolicyInformation(1U, 1U /*SaferPolicyLevelList*/, 0U, nullptr, &cbPolInfo, nullptr), "SaferGetPolicyInformation[size]");
        ASSERT_GT(cbPolInfo, 0U);
        std::vector<std::uint8_t> polBuf(cbPolInfo, 0U);
        ExpectBoolTrue(
            ADV::InvokeSaferGetPolicyInformation(1U, 1U, static_cast<std::uint32_t>(polBuf.size()), polBuf.data(), &cbPolInfo, nullptr),
            "SaferGetPolicyInformation[fill]");
        ExpectBoolFalse(ADV::InvokeSaferGetPolicyInformation(0U, 0U, 0U, nullptr, nullptr, nullptr), "SaferGetPolicyInformation[null]");

        // GetInformationCodeAuthzPolicyW (drop_to_0): 2-phase positive + invalid scope negative
        cbPolInfo = 0U;
        ExpectBoolFalse(ADV::InvokeGetInformationCodeAuthzPolicyW(1U, 1U, 0U, nullptr, &cbPolInfo, nullptr), "GetInformationCodeAuthzPolicyW[size]");
        ASSERT_GT(cbPolInfo, 0U);
        polBuf.assign(cbPolInfo, 0U);
        ExpectBoolTrue(
            ADV::InvokeGetInformationCodeAuthzPolicyW(1U, 1U, static_cast<std::uint32_t>(polBuf.size()), polBuf.data(), &cbPolInfo, nullptr),
            "GetInformationCodeAuthzPolicyW[fill]");
        ExpectBoolFalse(ADV::InvokeGetInformationCodeAuthzPolicyW(0U, 0U, 0U, nullptr, nullptr, nullptr), "GetInformationCodeAuthzPolicyW[null]");

        // SaferComputeTokenFromLevel & ComputeAccessTokenFromCodeAuthzLevel (drop_to_0): live positive + invalid negative
        HANDLE rawSaferTok1 = nullptr;
        ExpectBoolTrue(ADV::InvokeSaferComputeTokenFromLevel(lvl.Get(), nullptr, &rawSaferTok1, 0U, nullptr), "SaferComputeTokenFromLevel[live]");
        ScopedWinHandle saferTok1{ rawSaferTok1 };
        ASSERT_NE(saferTok1.Get(), nullptr);
        ExpectBoolFalse(ADV::InvokeSaferComputeTokenFromLevel(INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, nullptr, 0U, nullptr), "SaferComputeTokenFromLevel[inv]");

        HANDLE rawSaferTok2 = nullptr;
        ExpectBoolTrue(ADV::InvokeComputeAccessTokenFromCodeAuthzLevel(lvl.Get(), nullptr, &rawSaferTok2, 0U, nullptr), "ComputeAccessTokenFromCodeAuthzLevel[live]");
        ScopedWinHandle saferTok2{ rawSaferTok2 };
        ASSERT_NE(saferTok2.Get(), nullptr);
        ExpectBoolFalse(ADV::InvokeComputeAccessTokenFromCodeAuthzLevel(INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, nullptr, 0U, nullptr), "ComputeAccessTokenFromCodeAuthzLevel[inv]");

        // SaferiCompareTokenLevels on our two real Safer tokens
        std::int32_t cmpRes = 99;
        ExpectBoolTrue(ADV::InvokeSaferiCompareTokenLevels(saferTok1.Get(), saferTok2.Get(), &cmpRes), "SaferiCompareTokenLevels[same]");
        EXPECT_EQ(cmpRes, 0);

        // SaferIdentifyLevel -> CloseCodeAuthzLevel (2nd live positive for drop_to_0 CloseCodeAuthzLevel!)
        LocalSaferPropsV1 props{};
        props.cbSize = sizeof(props);
        void* rawIdLvl = nullptr;
        ExpectBoolTrue(ADV::InvokeSaferIdentifyLevel(1U, &props, &rawIdLvl, nullptr), "SaferIdentifyLevel[live]");
        ScopedCodeAuthzLevel idLvl{ rawIdLvl };
        ExpectBoolFalse(ADV::InvokeCloseCodeAuthzLevel(nullptr), "CloseCodeAuthzLevel[null]");

        // Remaining Safer* drop_to_0 boundaries (>= 2 calls each)
        ExpectBoolFalse(ADV::InvokeSaferRecordEventLogEntry(nullptr, nullptr, nullptr), "SaferRecordEventLogEntry[null]");
        ExpectBoolFalse(ADV::InvokeSaferRecordEventLogEntry(INVALID_HANDLE_VALUE, L"Z:\\cbnt_none.exe", nullptr), "SaferRecordEventLogEntry[inv]");
        ExpectBoolFalse(ADV::InvokeSaferiRecordEventLogEntry(nullptr, nullptr, nullptr), "SaferiRecordEventLogEntry[null]");
        ExpectBoolFalse(ADV::InvokeSaferiRecordEventLogEntry(INVALID_HANDLE_VALUE, L"Z:\\cbnt_none.exe", nullptr), "SaferiRecordEventLogEntry[inv]");
        ExpectBoolFalse(ADV::InvokeSaferSetLevelInformation(nullptr, 0U, nullptr, 0U), "SaferSetLevelInformation[null]");
        ExpectBoolFalse(ADV::InvokeSaferSetLevelInformation(INVALID_HANDLE_VALUE, 1U, nullptr, 0U), "SaferSetLevelInformation[inv]");
        ExpectBoolFalse(ADV::InvokeSetInformationCodeAuthzLevelW(nullptr, 0U, nullptr, 0U), "SetInformationCodeAuthzLevelW[null]");
        ExpectBoolFalse(ADV::InvokeSetInformationCodeAuthzLevelW(INVALID_HANDLE_VALUE, 1U, nullptr, 0U), "SetInformationCodeAuthzLevelW[inv]");
        ExpectBoolFalse(ADV::InvokeSaferSetPolicyInformation(0U, 0U, 0U, nullptr, nullptr), "SaferSetPolicyInformation[zero]");
        ExpectBoolFalse(ADV::InvokeSaferSetPolicyInformation(1U, 1U, 1U, nullptr, nullptr), "SaferSetPolicyInformation[null_buf]");

        std::array<std::uint64_t, 4> hashRuleBuf{};
        std::uint32_t outLvl = 0U;
        std::uint32_t outFlags = 0U;
        ExpectBoolFalse(ADV::InvokeSaferiSearchMatchingHashRules(0U, nullptr, 0, 0U, nullptr, nullptr), "SaferiSearchMatchingHashRules[null]");
        ExpectBoolFalse(ADV::InvokeSaferiSearchMatchingHashRules(1U, hashRuleBuf.data(), 1, 1U, &outLvl, &outFlags), "SaferiSearchMatchingHashRules[bad]");
    }

    // B. Legacy CryptoAPI ephemeral CRYPT_VERIFYCONTEXT RAII:
    //    CryptAcquireContextA, CryptEnumProvidersA/W (2-phase), CryptEnumProviderTypesA/W (2-phase),
    //    CryptGenRandom, CryptDeriveKey, CryptImportKey, CryptEncrypt (2-phase), CryptDecrypt,
    //    CryptSetProvParam (d0), CryptSetProviderA/W (d0), CryptSetProviderExA/W
    {
        std::uintptr_t rawProv = 0U;
        ExpectBoolTrue(
            ADV::InvokeCryptAcquireContextA(&rawProv, nullptr, nullptr, PROV_RSA_AES, CRYPT_VERIFYCONTEXT),
            "CryptAcquireContextA[verify_ctx]");
        ScopedCapiProv prov{ rawProv };
        ASSERT_NE(prov.Get(), 0U);

        // Two-phase CryptEnumProvidersA/W and CryptEnumProviderTypesA/W
        std::uint32_t pType = 0U;
        std::uint32_t cbName = 0U;
        ExpectBoolTrue(ADV::InvokeCryptEnumProvidersA(0U, nullptr, 0U, &pType, nullptr, &cbName), "CryptEnumProvidersA[size]");
        ASSERT_GT(cbName, 0U);
        std::vector<char> provNameA(cbName, '\0');
        ExpectBoolTrue(ADV::InvokeCryptEnumProvidersA(0U, nullptr, 0U, &pType, provNameA.data(), &cbName), "CryptEnumProvidersA[fill]");

        cbName = 0U;
        ExpectBoolTrue(ADV::InvokeCryptEnumProvidersW(0U, nullptr, 0U, &pType, nullptr, &cbName), "CryptEnumProvidersW[size]");
        ASSERT_GT(cbName, 0U);
        std::vector<wchar_t> provNameW(static_cast<std::size_t>(cbName / sizeof(wchar_t)) + 1U, L'\0');
        ExpectBoolTrue(ADV::InvokeCryptEnumProvidersW(0U, nullptr, 0U, &pType, provNameW.data(), &cbName), "CryptEnumProvidersW[fill]");

        cbName = 0U;
        ExpectBoolTrue(ADV::InvokeCryptEnumProviderTypesA(0U, nullptr, 0U, &pType, nullptr, &cbName), "CryptEnumProviderTypesA[size]");
        ASSERT_GT(cbName, 0U);
        std::vector<char> typeNameA(cbName, '\0');
        ExpectBoolTrue(ADV::InvokeCryptEnumProviderTypesA(0U, nullptr, 0U, &pType, typeNameA.data(), &cbName), "CryptEnumProviderTypesA[fill]");

        cbName = 0U;
        ExpectBoolTrue(ADV::InvokeCryptEnumProviderTypesW(0U, nullptr, 0U, &pType, nullptr, &cbName), "CryptEnumProviderTypesW[size]");
        ASSERT_GT(cbName, 0U);
        std::vector<wchar_t> typeNameW(static_cast<std::size_t>(cbName / sizeof(wchar_t)) + 1U, L'\0');
        ExpectBoolTrue(ADV::InvokeCryptEnumProviderTypesW(0U, nullptr, 0U, &pType, typeNameW.data(), &cbName), "CryptEnumProviderTypesW[fill]");

        // CryptGenRandom + CryptDeriveKey (from SHA-256 hash) + CryptImportKey (PLAINTEXTKEYBLOB AES-128) + CryptEncrypt/CryptDecrypt
        std::array<std::uint8_t, 16> randKey{};
        ExpectBoolTrue(ADV::InvokeCryptGenRandom(prov.Get(), static_cast<std::uint32_t>(randKey.size()), randKey.data()), "CryptGenRandom[16]");

        std::uintptr_t rawHash = 0U;
        ExpectBoolTrue(ADV::InvokeCryptCreateHash(prov.Get(), CALG_SHA_256, 0U, 0U, &rawHash), "CryptCreateHash[sha256]");
        ScopedCapiHash hHash{ rawHash };
        ExpectBoolTrue(ADV::InvokeCryptHashData(hHash.Get(), randKey.data(), static_cast<std::uint32_t>(randKey.size()), 0U), "CryptHashData[key]");
        std::uintptr_t rawDerKey = 0U;
        ExpectBoolTrue(ADV::InvokeCryptDeriveKey(prov.Get(), CALG_AES_128, hHash.Get(), 0U, &rawDerKey), "CryptDeriveKey[aes128]");
        ScopedCapiKey derKey{ rawDerKey };

        LocalPlaintextAes128Blob ptBlob{};
        ptBlob.hdr.bType = PLAINTEXTKEYBLOB;
        ptBlob.hdr.bVersion = CUR_BLOB_VERSION;
        ptBlob.hdr.reserved = 0U;
        ptBlob.hdr.aiKeyAlg = CALG_AES_128;
        ptBlob.cbKeySize = 16U;
        std::memcpy(ptBlob.rgbKeyData, randKey.data(), 16U);
        std::uintptr_t rawImpKey = 0U;
        ExpectBoolTrue(
            ADV::InvokeCryptImportKey(prov.Get(), std::bit_cast<const std::uint8_t*>(&ptBlob), sizeof(ptBlob), 0U, 0U, &rawImpKey),
            "CryptImportKey[aes128_plaintext]");
        ScopedCapiKey impKey{ rawImpKey };

        // Two-phase CryptEncrypt -> CryptDecrypt round-trip
        const std::array<std::uint8_t, 15> origPlain{ 'C', 'B', 'N', 'T', '-', 'A', 'E', 'S', '1', '2', '8', '-', 'O', 'K', '!' };
        std::uint32_t encLen = static_cast<std::uint32_t>(origPlain.size());
        ExpectBoolTrue(ADV::InvokeCryptEncrypt(impKey.Get(), 0U, 1, 0U, nullptr, &encLen, 0U), "CryptEncrypt[size]");
        ASSERT_GE(encLen, origPlain.size());
        std::vector<std::uint8_t> cipherBuf(encLen, 0U);
        std::memcpy(cipherBuf.data(), origPlain.data(), origPlain.size());
        std::uint32_t dataLen = static_cast<std::uint32_t>(origPlain.size());
        ExpectBoolTrue(
            ADV::InvokeCryptEncrypt(impKey.Get(), 0U, 1, 0U, cipherBuf.data(), &dataLen, static_cast<std::uint32_t>(cipherBuf.size())),
            "CryptEncrypt[fill]");
        ExpectBoolTrue(ADV::InvokeCryptDecrypt(impKey.Get(), 0U, 1, 0U, cipherBuf.data(), &dataLen), "CryptDecrypt[roundtrip]");
        EXPECT_EQ(dataLen, origPlain.size());
        EXPECT_EQ(std::memcmp(cipherBuf.data(), origPlain.data(), origPlain.size()), 0);

        // CryptSetProvParam (d0), CryptSetProviderA/W (d0), CryptSetProviderExA/W boundaries
        ExpectBoolFalse(ADV::InvokeCryptSetProvParam(0U, 0U, nullptr, 0U), "CryptSetProvParam[null]");
        ExpectBoolFalse(ADV::InvokeCryptSetProvParam(prov.Get(), 0U, nullptr, 0U), "CryptSetProvParam[invalid_param]");
        ExpectBoolFalse(ADV::InvokeCryptSetProviderA(nullptr, 0U), "CryptSetProviderA[null]");
        ExpectBoolFalse(ADV::InvokeCryptSetProviderA("CbntMissingCsp", 0U), "CryptSetProviderA[missing]");
        ExpectBoolFalse(ADV::InvokeCryptSetProviderW(nullptr, 0U), "CryptSetProviderW[null]");
        ExpectBoolFalse(ADV::InvokeCryptSetProviderW(L"CbntMissingCsp", 0U), "CryptSetProviderW[missing]");
        ExpectBoolFalse(ADV::InvokeCryptSetProviderExA("CbntMissingCsp", 0U, nullptr, 0U), "CryptSetProviderExA[missing]");
        ExpectBoolFalse(ADV::InvokeCryptSetProviderExW(L"CbntMissingCsp", 0U, nullptr, 0U), "CryptSetProviderExW[missing]");
    }

    // C. SystemFunction001..041 Pure Deterministic Crypto Round-Trips (2nd distinct vectors!)
    {
        std::array<std::uint8_t, 8> desPlain{ 0x11U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U };
        std::array<std::uint8_t, 7> desKey{ 0xA1U, 0xB2U, 0xC3U, 0xD4U, 0xE5U, 0xF6U, 0x07U };
        std::array<std::uint8_t, 8> desEnc{};
        std::array<std::uint8_t, 8> desDec{};
        ExpectValEq(ADV::InvokeSystemFunction001(desPlain.data(), desKey.data(), desEnc.data()), 0ULL, "SystemFunction001[enc]");
        ExpectNtOk(
            ADV::InvokeSystemFunction002(std::bit_cast<std::uint32_t*>(desEnc.data()), desKey.data(), std::bit_cast<std::uint32_t*>(desDec.data())),
            "SystemFunction002[dec]");
        EXPECT_EQ(desDec, desPlain);

        std::array<std::uint8_t, 8> sf3Out{};
        ExpectValEq(ADV::InvokeSystemFunction003(desKey.data(), sf3Out.data()), 0ULL, "SystemFunction003[live]");

        std::array<std::uint8_t, 16> lmIn{ 'R', 'A', 'I', 'I', 0U };
        std::array<std::uint8_t, 16> lmOut{};
        ExpectNtOk(ADV::InvokeSystemFunction006(lmIn.data(), lmOut.data()), "SystemFunction006[lm]");

        wchar_t ntPass[] = L"Raii26100";
        LocalLsaUnicodeString ntUs{ static_cast<std::uint16_t>(9U * sizeof(wchar_t)), static_cast<std::uint16_t>(10U * sizeof(wchar_t)), ntPass };
        std::array<std::uint8_t, 16> ntOut{};
        ExpectNtOk(ADV::InvokeSystemFunction007(std::bit_cast<std::uint16_t*>(&ntUs), ntOut.data()), "SystemFunction007[nt]");

        std::array<std::uint8_t, 24> resp24{};
        ExpectNtOk(ADV::InvokeSystemFunction008(desPlain.data(), ntOut.data(), resp24.data()), "SystemFunction008[chal]");
        ExpectNtOk(ADV::InvokeSystemFunction009(desPlain.data(), lmOut.data(), resp24.data()), "SystemFunction009[chal]");

        std::array<std::uint8_t, 16> blk16{ 0xFEU, 0xDCU, 0xBAU, 0x98U, 0x76U, 0x54U, 0x32U, 0x10U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U, 0x08U };
        std::array<std::uint8_t, 16> key16{ 0x21U, 0x43U, 0x65U, 0x87U, 0xA9U, 0xCBU, 0xEDU, 0x0FU, 0x19U, 0x28U, 0x37U, 0x46U, 0x55U, 0x64U, 0x73U, 0x82U };
        std::array<std::uint8_t, 16> enc16{};
        std::array<std::uint8_t, 16> dec16{};

        ExpectNtOk(ADV::InvokeSystemFunction012(blk16.data(), key16.data(), enc16.data()), "SystemFunction012[enc]");
        ExpectNtOk(ADV::InvokeSystemFunction013(std::bit_cast<std::uint32_t*>(enc16.data()), key16.data(), std::bit_cast<std::uint32_t*>(dec16.data())), "SystemFunction013[dec]");
        EXPECT_EQ(dec16, blk16);

        ExpectNtOk(ADV::InvokeSystemFunction014(blk16.data(), key16.data(), enc16.data()), "SystemFunction014[enc]");
        ExpectNtOk(ADV::InvokeSystemFunction015(std::bit_cast<std::uint32_t*>(enc16.data()), key16.data(), std::bit_cast<std::uint32_t*>(dec16.data())), "SystemFunction015[dec]");
        EXPECT_EQ(dec16, blk16);

        ExpectNtOk(ADV::InvokeSystemFunction016(blk16.data(), key16.data(), enc16.data()), "SystemFunction016[enc]");
        ExpectNtOk(ADV::InvokeSystemFunction017(std::bit_cast<std::uint32_t*>(enc16.data()), key16.data(), std::bit_cast<std::uint32_t*>(dec16.data())), "SystemFunction017[dec]");
        EXPECT_EQ(dec16, blk16);

        ExpectNtOk(ADV::InvokeSystemFunction018(blk16.data(), key16.data(), enc16.data()), "SystemFunction018[enc]");
        ExpectNtOk(ADV::InvokeSystemFunction019(std::bit_cast<std::uint32_t*>(enc16.data()), key16.data(), std::bit_cast<std::uint32_t*>(dec16.data())), "SystemFunction019[dec]");
        EXPECT_EQ(dec16, blk16);

        ExpectNtOk(ADV::InvokeSystemFunction020(blk16.data(), key16.data(), enc16.data()), "SystemFunction020[enc]");
        ExpectNtOk(ADV::InvokeSystemFunction021(std::bit_cast<std::uint32_t*>(enc16.data()), key16.data(), std::bit_cast<std::uint32_t*>(dec16.data())), "SystemFunction021[dec]");
        EXPECT_EQ(dec16, blk16);

        ExpectNtOk(ADV::InvokeSystemFunction022(blk16.data(), key16.data(), enc16.data()), "SystemFunction022[enc]");
        ExpectNtOk(ADV::InvokeSystemFunction023(std::bit_cast<std::uint32_t*>(enc16.data()), key16.data(), std::bit_cast<std::uint32_t*>(dec16.data())), "SystemFunction023[dec]");
        EXPECT_EQ(dec16, blk16);

        std::uint32_t rid = 2002U;
        std::array<std::uint8_t, 16> ridEnc{};
        std::array<std::uint8_t, 16> ridDec{};
        ExpectNtOk(ADV::InvokeSystemFunction024(blk16.data(), &rid, ridEnc.data()), "SystemFunction024[rid]");
        ExpectNtOk(ADV::InvokeSystemFunction025(std::bit_cast<std::uint32_t*>(ridEnc.data()), std::bit_cast<char*>(&rid), std::bit_cast<std::uint32_t*>(ridDec.data())), "SystemFunction025[rid]");
        EXPECT_EQ(ridDec, blk16);

        ExpectNtOk(ADV::InvokeSystemFunction026(blk16.data(), &rid, ridEnc.data()), "SystemFunction026[rid]");
        ExpectNtOk(ADV::InvokeSystemFunction027(std::bit_cast<std::uint32_t*>(ridEnc.data()), std::bit_cast<char*>(&rid), std::bit_cast<std::uint32_t*>(ridDec.data())), "SystemFunction027[rid]");
        EXPECT_EQ(ridDec, blk16);

        const auto rEq = ADV::InvokeSystemFunction031(blk16.data(), blk16.data());
        ASSERT_TRUE(rEq.has_value());
        EXPECT_TRUE(*rEq);

        std::array<std::uint8_t, 16> rc4Buf = blk16;
        LocalUString rc4Data{ 16U, 16U, rc4Buf.data() };
        LocalUString rc4Key{ 16U, 16U, key16.data() };
        ExpectNtOk(ADV::InvokeSystemFunction032(&rc4Data, &rc4Key), "SystemFunction032[rc4]");
        EXPECT_NE(rc4Buf, blk16);
        ExpectNtOk(ADV::InvokeSystemFunction033(&rc4Data, &rc4Key), "SystemFunction033[rc4]");
        EXPECT_EQ(rc4Buf, blk16);

        HANDLE sf34H = nullptr;
        std::array<std::uint8_t, 16> sf34Out{};
        EXPECT_TRUE(RunSfRpcGuard([&] { ExpectWin32Err(ADV::InvokeSystemFunction034(nullptr, &sf34H, sf34Out.data()), "SystemFunction034[null]"); }));

        std::array<std::uint8_t, 16> protMem = blk16;
        ExpectNtOk(ADV::InvokeSystemFunction040(protMem.data(), 16U, 0U), "SystemFunction040[prot]");
        EXPECT_NE(protMem, blk16);
        ExpectNtOk(ADV::InvokeSystemFunction041(protMem.data(), 16U, 0U), "SystemFunction041[unprot]");
        EXPECT_EQ(protMem, blk16);
    }
}

// ============================================================================
// 3. Credentials, EFS, WMI, Thread Wait Chain, Hiberboot, TimeZone & Misc
// ============================================================================
TEST(Func_Raii_AdvApi32, CredEfsWmiWaitChainAndMiscRaii)
{
    // A. Credentials: Marshal/IsMarshaled/Unmarshal + Protect/Unprotect + CredReadByTokenHandle (d0) + boundaries
    {
        LocalUsernameTargetA utA{ "cbnt_adv_user_a" };
        char* rawMarshA = nullptr;
        ExpectBoolTrue(ADV::InvokeCredMarshalCredentialA(2U, &utA, &rawMarshA), "CredMarshalCredentialA[live]");
        ScopedCredMem marshAGuard{ rawMarshA };
        ASSERT_NE(rawMarshA, nullptr);
        ExpectBoolTrue(ADV::InvokeCredIsMarshaledCredentialA(rawMarshA), "CredIsMarshaledCredentialA[true]");
        ExpectBoolFalse(ADV::InvokeCredIsMarshaledCredentialA("plain_text_user"), "CredIsMarshaledCredentialA[false]");
        std::uint32_t credTypeA = 0U;
        void* rawUnmA = nullptr;
        ExpectBoolTrue(ADV::InvokeCredUnmarshalCredentialA(rawMarshA, &credTypeA, &rawUnmA), "CredUnmarshalCredentialA[live]");
        ScopedCredMem unmAGuard{ rawUnmA };
        EXPECT_EQ(credTypeA, 2U);

        LocalUsernameTargetW utW{ L"cbnt_adv_user_w" };
        wchar_t* rawMarshW = nullptr;
        ExpectBoolTrue(ADV::InvokeCredMarshalCredentialW(2U, &utW, &rawMarshW), "CredMarshalCredentialW[live]");
        ScopedCredMem marshWGuard{ rawMarshW };
        ASSERT_NE(rawMarshW, nullptr);
        ExpectBoolTrue(ADV::InvokeCredIsMarshaledCredentialW(rawMarshW), "CredIsMarshaledCredentialW[true]");

        // CredProtectA/W -> CredUnprotectA/W (2-phase!)
        char clrA[] = "CbntAdvProtA";
        std::uint32_t protLenA = 0U;
        std::uint32_t protTypeA = 0U;
        ExpectBoolFalse(ADV::InvokeCredProtectA(0, clrA, 12U, nullptr, &protLenA, &protTypeA), "CredProtectA[size]");
        if (protLenA > 0U && protLenA < 4096U)
        {
            std::vector<char> pBufA(static_cast<std::size_t>(protLenA) + 1U, '\0');
            std::uint32_t pCapA = protLenA + 1U;
            if (ADV::InvokeCredProtectA(0, clrA, 12U, pBufA.data(), &pCapA, &protTypeA).value_or(0) != 0)
            {
                std::uint32_t uLenA = 64U;
                std::array<char, 64> uBufA{};
                ExpectBoolTrue(ADV::InvokeCredUnprotectA(0, pBufA.data(), pCapA, uBufA.data(), &uLenA), "CredUnprotectA[live]");
            }
            else
            {
                std::uint32_t z = 0U;
                ExpectBoolFalse(ADV::InvokeCredUnprotectA(0, nullptr, 0U, nullptr, &z), "CredUnprotectA[null]");
            }
        }
        else
        {
            std::uint32_t z = 0U;
            ExpectBoolFalse(ADV::InvokeCredUnprotectA(0, nullptr, 0U, nullptr, &z), "CredUnprotectA[null_fb]");
        }

        wchar_t clrW[] = L"CbntAdvProtW";
        std::uint32_t protLenW = 0U;
        std::uint32_t protTypeW = 0U;
        ExpectBoolFalse(ADV::InvokeCredProtectW(0, clrW, 12U, nullptr, &protLenW, &protTypeW), "CredProtectW[size]");
        if (protLenW > 0U && protLenW < 4096U)
        {
            std::vector<wchar_t> pBufW(static_cast<std::size_t>(protLenW) + 1U, L'\0');
            std::uint32_t pCapW = protLenW + 1U;
            if (ADV::InvokeCredProtectW(0, clrW, 12U, pBufW.data(), &pCapW, &protTypeW).value_or(0) != 0)
            {
                std::uint32_t uLenW = 64U;
                std::array<wchar_t, 64> uBufW{};
                ExpectBoolTrue(ADV::InvokeCredUnprotectW(0, pBufW.data(), pCapW, uBufW.data(), &uLenW), "CredUnprotectW[live]");
            }
            else
            {
                std::uint32_t z = 0U;
                ExpectBoolFalse(ADV::InvokeCredUnprotectW(0, nullptr, 0U, nullptr, &z), "CredUnprotectW[null]");
            }
        }
        else
        {
            std::uint32_t z = 0U;
            ExpectBoolFalse(ADV::InvokeCredUnprotectW(0, nullptr, 0U, nullptr, &z), "CredUnprotectW[null_fb]");
        }

        // CredReadByTokenHandle (drop_to_0, >= 2 calls) + drop_to_1 Cred* 2nd boundaries
        void* credOut = nullptr;
        ExpectBoolFalse(ADV::InvokeCredReadByTokenHandle(0U, "CbntAdvTokMissing1", 1, 0, &credOut), "CredReadByTokenHandle[m1]");
        ExpectBoolFalse(ADV::InvokeCredReadByTokenHandle(0U, "CbntAdvTokMissing2", 1, 0, &credOut), "CredReadByTokenHandle[m2]");

        ExpectBoolFalse(ADV::InvokeCredBackupCredentials(0U, "CbntNone", nullptr, 0U, 0), "CredBackupCredentials[none]");
        ExpectBoolFalse(ADV::InvokeCredRestoreCredentials("CbntNone", nullptr, 0U, 0), "CredRestoreCredentials[none]");
        ExpectBoolFalse(ADV::InvokeCredDeleteA("CBNT_ADV_MISS_A", 1U, 0U), "CredDeleteA[miss]");
        ExpectBoolFalse(ADV::InvokeCredDeleteW(L"CBNT_ADV_MISS_W", 1U, 0U), "CredDeleteW[miss]");
        ExpectBoolFalse(ADV::InvokeCredFindBestCredentialA("CBNT_ADV_MISS_A", 1U, 0U, &credOut), "CredFindBestCredentialA[miss]");
        ExpectBoolFalse(ADV::InvokeCredFindBestCredentialW(L"CBNT_ADV_MISS_W", 1U, 0U, &credOut), "CredFindBestCredentialW[miss]");
        ExpectBoolFalse(ADV::InvokeCredGetTargetInfoA("CBNT_ADV_TI_A", 0U, &credOut), "CredGetTargetInfoA[miss]");
        ExpectBoolFalse(ADV::InvokeCredGetTargetInfoW(L"CBNT_ADV_TI_W", 0U, &credOut), "CredGetTargetInfoW[miss]");
        ExpectBoolFalse(ADV::InvokeCredReadA("CBNT_ADV_RD_A", 1U, 0U, &credOut), "CredReadA[miss]");
        ExpectBoolFalse(ADV::InvokeCredReadW(L"CBNT_ADV_RD_W", 1U, 0U, &credOut), "CredReadW[miss]");
        ExpectBoolFalse(ADV::InvokeCredRenameA("CBNT_OLD_A", "CBNT_NEW_A", 1U, 0U), "CredRenameA[miss]");
        ExpectBoolFalse(ADV::InvokeCredRenameW(L"CBNT_OLD_W", L"CBNT_NEW_W", 1U, 0U), "CredRenameW[miss]");
        ExpectBoolFalse(ADV::InvokeCredWriteA(nullptr, 1U), "CredWriteA[f1]");
        ExpectBoolFalse(ADV::InvokeCredWriteW(nullptr, 1U), "CredWriteW[f1]");
        ExpectBoolFalse(ADV::InvokeCredWriteDomainCredentialsA(nullptr, nullptr, 1U), "CredWriteDomainCredentialsA[f1]");
        ExpectBoolFalse(ADV::InvokeCredWriteDomainCredentialsW(nullptr, nullptr, 1U), "CredWriteDomainCredentialsW[f1]");
    }

    // B. EFS: live FileEncryptionStatusA/W on ScopedTempDir file + all EFS drop_to_0 & drop_to_1 boundaries
    {
        Fix::ScopedTempDir tempDir;
        ASSERT_TRUE(tempDir.Valid());
        const std::wstring fPathW = tempDir.ChildPath(L"efs_probe.dat");
        {
            ScopedWinHandle hf{ ::CreateFileW(fPathW.c_str(), GENERIC_WRITE, 0U, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr) };
            ASSERT_NE(hf.Get(), INVALID_HANDLE_VALUE);
        }
        const std::string fPathA = NarrowAscii(fPathW);

        // FileEncryptionStatusA/W (drop_to_0): live positive + null/empty negative!
        std::uint32_t efsStA = 0xFFFFFFFFU;
        ExpectBoolTrue(ADV::InvokeFileEncryptionStatusA(fPathA.c_str(), &efsStA), "FileEncryptionStatusA[live]");
        ExpectBoolFalse(ADV::InvokeFileEncryptionStatusA(fPathA.c_str(), nullptr), "FileEncryptionStatusA[null_out]");

        std::uint32_t efsStW = 0xFFFFFFFFU;
        ExpectBoolTrue(ADV::InvokeFileEncryptionStatusW(fPathW.c_str(), &efsStW), "FileEncryptionStatusW[live]");
        ExpectBoolFalse(ADV::InvokeFileEncryptionStatusW(fPathW.c_str(), nullptr), "FileEncryptionStatusW[null_out]");

        // Remaining EFS drop_to_0 (>= 2 calls each)
        std::array<std::uint8_t, 64> efsBuf{};
        ExpectWin32Err(ADV::InvokeAddUsersToEncryptedFile(L"Z:\\cbnt_efs_none.bin", nullptr), "AddUsersToEncryptedFile[null_certs]");
        ExpectWin32Err(ADV::InvokeAddUsersToEncryptedFile(L"", efsBuf.data()), "AddUsersToEncryptedFile[empty]");

        ExpectBoolFalse(ADV::InvokeDecryptFileA(nullptr, 0U), "DecryptFileA[null0]");
        ExpectBoolFalse(ADV::InvokeDecryptFileA(nullptr, 1U), "DecryptFileA[null1]");
        ExpectBoolFalse(ADV::InvokeDecryptFileW(nullptr, 0U), "DecryptFileW[null0]");
        ExpectBoolFalse(ADV::InvokeDecryptFileW(nullptr, 1U), "DecryptFileW[null1]");

        SECURITY_ATTRIBUTES emptySa{};
        ExpectWin32Err(ADV::InvokeDuplicateEncryptionInfoFile(L"Z:\\cbnt_efs_src.bin", L"Z:\\cbnt_efs_dst.bin", 0U, 0U, nullptr), "DuplicateEncryptionInfoFile[missing]");
        ExpectWin32Err(ADV::InvokeDuplicateEncryptionInfoFile(L"", L"", 0U, 0U, &emptySa), "DuplicateEncryptionInfoFile[empty]");

        ExpectBoolFalse(ADV::InvokeEncryptionDisable(nullptr, 0), "EncryptionDisable[null0]");
        ExpectBoolFalse(ADV::InvokeEncryptionDisable(nullptr, 1), "EncryptionDisable[null1]");

        ExpectWin32Err(ADV::InvokeGetEncryptedFileMetadata(nullptr, nullptr, nullptr), "GetEncryptedFileMetadata[null]");
        ExpectWin32Err(ADV::InvokeGetEncryptedFileMetadata(L"", efsBuf.data(), efsBuf.data()), "GetEncryptedFileMetadata[empty]");

        // EFS drop_to_1 2nd boundaries
        ExpectWin32Err(ADV::InvokeAddUsersToEncryptedFileEx(0U, 0U, 1U, 0U), "AddUsersToEncryptedFileEx[f1]");
        ExpectBoolFalse(ADV::InvokeEncryptFileA("Z:\\cbnt_efs_none.bin"), "EncryptFileA[missing]");
        ExpectBoolFalse(ADV::InvokeEncryptFileW(L"Z:\\cbnt_efs_none.bin"), "EncryptFileW[missing]");
        ExpectWin32Err(ADV::InvokeEncryptedFileKeyInfo(0U, 1U, 0U), "EncryptedFileKeyInfo[f1]");
        ExpectWin32Ok(ADV::InvokeFlushEfsCache(nullptr), "FlushEfsCache[local]");
        ExpectVoidOk(ADV::InvokeFreeEncryptedFileMetadata(nullptr), "FreeEncryptedFileMetadata[null]");
        ExpectVoidOk(ADV::InvokeFreeEncryptionCertificateHashList(nullptr), "FreeEncryptionCertificateHashList[null]");
        void* rawEfsCtx = nullptr;
        ExpectWin32Err(ADV::InvokeOpenEncryptedFileRawA("Z:\\cbnt_efs_raw.bin", 0U, &rawEfsCtx), "OpenEncryptedFileRawA[missing]");
        void* efsOutList = nullptr;
        ExpectWin32Err(ADV::InvokeQueryRecoveryAgentsOnEncryptedFile(L"Z:\\cbnt_efs_raw.bin", &efsOutList), "QueryRecoveryAgentsOnEncryptedFile[missing]");
        ExpectWin32Err(ADV::InvokeQueryUsersOnEncryptedFile(L"Z:\\cbnt_efs_raw.bin", &efsOutList), "QueryUsersOnEncryptedFile[missing]");
        ExpectWin32Err(ADV::InvokeReadEncryptedFileRaw(nullptr, nullptr, nullptr), "ReadEncryptedFileRaw[null]");
        ExpectWin32Err(ADV::InvokeRemoveUsersFromEncryptedFile(L"Z:\\cbnt_efs_raw.bin", nullptr), "RemoveUsersFromEncryptedFile[missing]");
        ExpectWin32Err(ADV::InvokeSetEncryptedFileMetadata(L"Z:\\cbnt_efs_raw.bin", nullptr, nullptr, nullptr, 1U, nullptr), "SetEncryptedFileMetadata[missing]");
        {
            std::optional<Fix::ScopedRestrictedThreadToken> restr;
            restr.emplace();
            const bool restrOk = restr->Active();
            LocalEfsCert badCert{ sizeof(LocalEfsCert), nullptr, nullptr };
            const auto rSetKeyEx = ADV::InvokeSetUserFileEncryptionKeyEx(&badCert, 0U, 1U, nullptr);
            restr.reset();
            ASSERT_TRUE(restrOk);
            ExpectWin32Err(rSetKeyEx, "SetUserFileEncryptionKeyEx[restricted]");
        }
        ExpectWin32Err(ADV::InvokeUsePinForEncryptedFilesA(1U, 0U, 0U), "UsePinForEncryptedFilesA[f1]");
        ExpectWin32Err(ADV::InvokeUsePinForEncryptedFilesW(1U, 0U, L""), "UsePinForEncryptedFilesW[f1]");
    }

    // C. WMI: positive DevInstToInstanceNameA/W + 2-phase WmiEnumerateGuids + all Wmi* drop_to_0 & drop_to_1
    {
        std::array<char, 64> instA{};
        std::array<wchar_t, 64> instW{};
        ExpectValEq(ADV::InvokeWmiDevInstToInstanceNameA(instA.data(), 64U, "ROOT\\RAII\\0001", 1U), 17ULL, "WmiDevInstToInstanceNameA[live]");
        ExpectValEq(ADV::InvokeWmiDevInstToInstanceNameW(instW.data(), 64U, L"ROOT\\RAII\\0001", 1U), 17ULL, "WmiDevInstToInstanceNameW[live]");

        // WmiEnumerateGuids (2-phase!)
        std::uint32_t wmiCnt = 0U;
        ExpectWin32Err(ADV::InvokeWmiEnumerateGuids(0U, &wmiCnt), "WmiEnumerateGuids[size]");
        if (wmiCnt > 0U && wmiCnt <= 8192U)
        {
            std::vector<GUID> wmiGuids(static_cast<std::size_t>(wmiCnt) + 64U);
            std::uint32_t wmiCap = static_cast<std::uint32_t>(wmiGuids.size());
            ExpectWin32Ok(ADV::InvokeWmiEnumerateGuids(std::bit_cast<std::uintptr_t>(wmiGuids.data()), &wmiCap), "WmiEnumerateGuids[fill]");
            EXPECT_GT(wmiCap, 0U);
        }

        // WMI drop_to_0 (>= 2 calls each)
        // Note: advapi32!WmiCloseBlock calls NtClose directly and returns GetLastError() on failure without
        // setting LastError, so with LastError cleared it deterministically returns ERROR_SUCCESS (0) on null/invalid.
        ::SetLastError(0U);
        ExpectWin32Ok(ADV::InvokeWmiCloseBlock(nullptr), "WmiCloseBlock[null]");
        ::SetLastError(0U);
        ExpectWin32Ok(ADV::InvokeWmiCloseBlock(INVALID_HANDLE_VALUE), "WmiCloseBlock[inv]");

        ExpectWin32Err(ADV::InvokeWmiOpenBlock(nullptr, 0U, nullptr), "WmiOpenBlock[null0]");
        ExpectWin32Err(ADV::InvokeWmiOpenBlock(nullptr, 1U, nullptr), "WmiOpenBlock[null1]");

        std::array<std::uint32_t, 8> wmiGuidBuf{};
        ExpectWin32Err(ADV::InvokeWmiNotificationRegistrationA(wmiGuidBuf.data(), 1, 1U, 1U, 1), "WmiNotificationRegistrationA[f1]");
        ExpectWin32Err(ADV::InvokeWmiNotificationRegistrationA(wmiGuidBuf.data(), 0, 0U, 0U, 0), "WmiNotificationRegistrationA[f0]");
        ExpectWin32Err(ADV::InvokeWmiNotificationRegistrationW(wmiGuidBuf.data(), 1, 1U, 1U, 1), "WmiNotificationRegistrationW[f1]");
        ExpectWin32Err(ADV::InvokeWmiNotificationRegistrationW(wmiGuidBuf.data(), 0, 0U, 0U, 0), "WmiNotificationRegistrationW[f0]");

        std::uint32_t wmiSz = 0U;
        std::array<std::uint8_t, 64> wmiBuf{};
        ExpectWin32Err(ADV::InvokeWmiQuerySingleInstanceA(nullptr, nullptr, nullptr, nullptr), "WmiQuerySingleInstanceA[null]");
        ExpectWin32Err(ADV::InvokeWmiQuerySingleInstanceA(INVALID_HANDLE_VALUE, "", &wmiSz, wmiBuf.data()), "WmiQuerySingleInstanceA[inv]");
        ExpectWin32Err(ADV::InvokeWmiQuerySingleInstanceW(nullptr, nullptr, nullptr, nullptr), "WmiQuerySingleInstanceW[null]");
        ExpectWin32Err(ADV::InvokeWmiQuerySingleInstanceW(INVALID_HANDLE_VALUE, L"Sample", &wmiSz, wmiBuf.data()), "WmiQuerySingleInstanceW[inv]");

        // WMI drop_to_1 2nd boundaries
        std::size_t wmiAllSz = 0U;
        std::array<std::uint32_t, 4> wmiOut32{};
        ExpectWin32Err(ADV::InvokeWmiExecuteMethodA(0U, "Inst", 1U, 0U, nullptr, &wmiSz, nullptr), "WmiExecuteMethodA[f1]");
        std::array<std::uint16_t, 8> wmiInstU16{ L'I', 0U };
        ExpectWin32Err(ADV::InvokeWmiExecuteMethodW(0U, wmiInstU16.data(), 1U, 0U, nullptr, &wmiSz, nullptr), "WmiExecuteMethodW[f1]");
        ExpectWin32Err(ADV::InvokeWmiFileHandleToInstanceNameA(0U, 1U, &wmiSz, instA.data()), "WmiFileHandleToInstanceNameA[inv]");
        ExpectWin32Err(ADV::InvokeWmiFileHandleToInstanceNameW(0U, 1U, &wmiSz, instW.data()), "WmiFileHandleToInstanceNameW[inv]");
        ExpectWin32Err(ADV::InvokeWmiQueryAllDataMultipleA(0U, 1U, &wmiAllSz, wmiOut32.data()), "WmiQueryAllDataMultipleA[inv]");
        ExpectWin32Err(ADV::InvokeWmiQueryAllDataMultipleW(0U, 1U, &wmiAllSz, wmiOut32.data()), "WmiQueryAllDataMultipleW[inv]");
        ExpectWin32Err(ADV::InvokeWmiQueryGuidInformation(1U, 0U), "WmiQueryGuidInformation[inv]");
        ExpectWin32Err(ADV::InvokeWmiSetSingleInstanceA(0U, "Inst", 1U, 0U, nullptr), "WmiSetSingleInstanceA[inv]");
        ExpectWin32Err(ADV::InvokeWmiSetSingleInstanceW(0U, wmiInstU16.data(), 1U, 0U, nullptr), "WmiSetSingleInstanceW[inv]");
        ExpectWin32Err(ADV::InvokeWmiSetSingleItemA(0U, "Inst", 1U, 1U, 0, nullptr), "WmiSetSingleItemA[inv]");
        ExpectWin32Err(ADV::InvokeWmiSetSingleItemW(0U, wmiInstU16.data(), 1U, 1U, 0U, nullptr), "WmiSetSingleItemW[inv]");
    }

    // D. Live Thread Wait Chain (GetThreadWaitChain d0!) + CheckForHiberboot (d0!) +
    //    EnumDynamicTimeZoneInformation + GetLocalManagedApplicationData (d0!) + CommandLineFromMsiDescriptor + MIDL + Ordinal_1000
    {
        const auto rWct = ADV::InvokeOpenThreadWaitChainSession(0U, nullptr);
        ExpectPtrNonNull(rWct, "OpenThreadWaitChainSession[sync]");
        ScopedWctSession wct{ *rWct };

        std::uint32_t nodeCount = 16U;
        std::array<std::uint8_t, 16U * 320U> nodeBuf{};
        std::int32_t isCycle = 0;
        ExpectBoolTrue(
            ADV::InvokeGetThreadWaitChain(wct.Get(), 0U, 0U, ::GetCurrentThreadId(), &nodeCount, nodeBuf.data(), &isCycle),
            "GetThreadWaitChain[current_thread]");
        EXPECT_GE(nodeCount, 1U);
        ExpectBoolFalse(
            ADV::InvokeGetThreadWaitChain(INVALID_HANDLE_VALUE, 0U, 0U, 0U, nullptr, nullptr, nullptr),
            "GetThreadWaitChain[inv]");

        // CheckForHiberboot (drop_to_0): valid pointer -> 0, nullptr -> error
        std::uint8_t hiberFlag = 0U;
        ExpectWin32Ok(ADV::InvokeCheckForHiberboot(&hiberFlag, 0U), "CheckForHiberboot[query]");
        ExpectWin32Err(ADV::InvokeCheckForHiberboot(nullptr, 0U), "CheckForHiberboot[null]");

        // EnumDynamicTimeZoneInformation (index 1U distinct from index 0U)
        std::array<std::uint8_t, 512> dtziBuf{};
        ExpectWin32Ok(ADV::InvokeEnumDynamicTimeZoneInformation(1U, dtziBuf.data()), "EnumDynamicTimeZoneInformation[idx1]");

        // GetLocalManagedApplicationData (drop_to_0, >= 2 calls, RAII LocalFree guard)
        wchar_t fakeProd1[] = L"{00000000-0000-0000-0000-000000000001}";
        wchar_t fakeProd2[] = L"{00000000-0000-0000-0000-000000000002}";
        wchar_t* dispOut1 = nullptr;
        wchar_t* urlOut1 = nullptr;
        ExpectVoidOk(ADV::InvokeGetLocalManagedApplicationData(fakeProd1, &dispOut1, &urlOut1), "GetLocalManagedApplicationData[fake1]");
        ScopedLocalMem d1Guard{ dispOut1 };
        ScopedLocalMem u1Guard{ urlOut1 };
        wchar_t* dispOut2 = nullptr;
        wchar_t* urlOut2 = nullptr;
        ExpectVoidOk(ADV::InvokeGetLocalManagedApplicationData(fakeProd2, &dispOut2, &urlOut2), "GetLocalManagedApplicationData[fake2]");
        ScopedLocalMem d2Guard{ dispOut2 };
        ScopedLocalMem u2Guard{ urlOut2 };

        // CommandLineFromMsiDescriptor, MIDL_user_free_Ext, Ordinal_1000
        wchar_t badMsi[] = L"CbntInvalidMsiDesc";
        std::uint32_t msiLen = 0U;
        ExpectWin32Err(ADV::InvokeCommandLineFromMsiDescriptor(badMsi, nullptr, &msiLen), "CommandLineFromMsiDescriptor[bad]");
        ExpectPtrNull(ADV::InvokeMIDL_user_free_Ext(nullptr), "MIDL_user_free_Ext[null]");
        ExpectValNe(ADV::InvokeOrdinal_1000(0U, 1), 0ULL, "Ordinal_1000[1]");
    }
}
