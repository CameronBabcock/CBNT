/// @file FuncMulti_Wave4_Kernel32_Part1.cpp
/// @brief Production-grade C++23 RAII and child-isolated functional verification closing 100%
///        of the 269 Wave 4 `kernel32.dll` Part 1 gap exports (`AcquireSRWLockExclusive`..`RaiseFailFastException`)
///        on Windows 11 Build 26340 and Windows Server 2022/2025 CI (x64 & Win32 x86,
///        Session-0 & interactive, Admin & Standard User, Full Page Heap & handle-audit clean).

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <winioctl.h>

#include <Layers/Kernel32Exports.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <expected>
#include <initializer_list>
#include <limits>
#include <string>
#include <string_view>
#include <vector>

namespace
{

namespace K32 = CbNt::Layers::Kernel32;
namespace Fix = CbNt::Testing;

using CbNt::Layers::IoRingBufferRef;
using CbNt::Layers::IoRingHandleRef;
using CbNt::LoadError;
using CbNt::LoadErrorCode;
using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectHrOk;
using CbNt::Testing::ExpectLowByteBoolFlag;
using CbNt::Testing::ExpectNonZeroOrLastError;
using CbNt::Testing::ExpectNtOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidAbiCall;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;
using CbNt::Testing::ExpectWin32Ok;

// ============================================================================
// Pure C++23 Utility Helpers (Zero reinterpret_cast, Zero const_cast)
// ============================================================================

[[nodiscard]] inline std::uintptr_t PtrBits(const void* const p) noexcept
{
    return std::bit_cast<std::uintptr_t>(p);
}

[[nodiscard]] inline std::uint64_t PtrBits64(const void* const p) noexcept
{
    return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(p));
}

[[nodiscard]] inline const char* MakeIntResA(const std::uint16_t id) noexcept
{
    return std::bit_cast<const char*>(static_cast<std::uintptr_t>(id));
}

[[nodiscard]] inline const wchar_t* MakeIntResW(const std::uint16_t id) noexcept
{
    return std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(id));
}

[[nodiscard]] inline HANDLE BogusKernelHandle() noexcept
{
    // Distinct from nullptr and from INVALID_HANDLE_VALUE ((HANDLE)-1 == GetCurrentProcess()).
    return std::bit_cast<HANDLE>(std::uintptr_t{ 0x0000DEADU });
}

[[nodiscard]] inline std::string WideToAnsi(const std::wstring_view wide)
{
    if (wide.empty())
    {
        return {};
    }
    const int needed = ::WideCharToMultiByte(
        CP_ACP, 0U, wide.data(), static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0)
    {
        return {};
    }
    std::string out(static_cast<std::size_t>(needed), '\0');
    const int written = ::WideCharToMultiByte(
        CP_ACP, 0U, wide.data(), static_cast<int>(wide.size()), out.data(), needed, nullptr, nullptr);
    if (written != needed)
    {
        return {};
    }
    return out;
}

[[nodiscard]] inline std::string UniqueTagA(const char* prefix)
{
    return std::string(prefix) + "_" + std::to_string(::GetCurrentProcessId()) + "_" +
           std::to_string(Fix::NextFixtureSequence());
}

[[nodiscard]] inline std::wstring UniqueTagW(const wchar_t* prefix)
{
    return std::wstring(prefix) + L"_" + std::to_wstring(::GetCurrentProcessId()) + L"_" +
           std::to_wstring(Fix::NextFixtureSequence());
}

[[nodiscard]] inline std::wstring CurrentExePathW()
{
    std::wstring buf(512U, L'\0');
    for (;;)
    {
        const DWORD len = ::GetModuleFileNameW(nullptr, buf.data(), static_cast<DWORD>(buf.size()));
        if (len == 0U)
        {
            return {};
        }
        if (len < buf.size() - 1U)
        {
            buf.resize(len);
            return buf;
        }
        buf.resize(buf.size() * 2U);
    }
}

[[nodiscard]] inline std::wstring System32DllPathW(const wchar_t* dllName)
{
    std::array<wchar_t, MAX_PATH> sysDir{};
    const UINT n = ::GetSystemDirectoryW(sysDir.data(), static_cast<UINT>(sysDir.size()));
    if (n == 0U || n >= sysDir.size())
    {
        return {};
    }
    std::wstring path(sysDir.data(), n);
    if (!path.empty() && path.back() != L'\\')
    {
        path.push_back(L'\\');
    }
    path.append(dllName);
    return path;
}

// ============================================================================
// ABI-Exact POD Structs (x64 & Win32 x86 Verified via static_assert)
// ============================================================================

struct LocalAnsiString
{
    std::uint16_t length{ 0U };
    std::uint16_t maximumLength{ 0U };
    char* buffer{ nullptr };
};
static_assert(sizeof(LocalAnsiString) == (sizeof(void*) == 8U ? 16U : 8U));

struct LocalUnicodeString
{
    std::uint16_t length{ 0U };
    std::uint16_t maximumLength{ 0U };
    wchar_t* buffer{ nullptr };
};
static_assert(sizeof(LocalUnicodeString) == (sizeof(void*) == 8U ? 16U : 8U));

struct LocalObjectAttributes
{
    std::uint32_t length{ sizeof(LocalObjectAttributes) };
    HANDLE rootDirectory{ nullptr };
    LocalUnicodeString* objectName{ nullptr };
    std::uint32_t attributes{ 0U };
    void* securityDescriptor{ nullptr };
    void* securityQualityOfService{ nullptr };
};
static_assert(sizeof(LocalObjectAttributes) == (sizeof(void*) == 8U ? 48U : 24U));

struct LocalAllocConsoleOptions
{
    std::uint32_t mode{ 2U }; // ALLOC_CONSOLE_MODE_NO_WINDOW
    std::int32_t useShowWindow{ 0 };
    std::uint16_t showWindow{ 0U };
};

struct LocalIoRingCapabilities
{
    std::uint32_t maxVersion{ 0U };
    std::uint32_t maxSubmissionQueueSize{ 0U };
    std::uint32_t maxCompletionQueueSize{ 0U };
    std::uint32_t featureFlags{ 0U };
};
static_assert(sizeof(LocalIoRingCapabilities) == 16U);

struct LocalIoRingBufferInfo
{
    void* address{ nullptr };
    std::uint32_t length{ 0U };
};
static_assert(sizeof(LocalIoRingBufferInfo) == (sizeof(void*) == 8U ? 16U : 8U));

struct LocalIoRingCqe
{
    std::uintptr_t userData{ 0U };
    std::int32_t resultCode{ 0 };
    std::uintptr_t information{ 0U };
};
static_assert(sizeof(LocalIoRingCqe) == (sizeof(void*) == 8U ? 24U : 12U));

struct LocalDiskSpaceInfo
{
    std::uint64_t actualTotalAllocationUnits{ 0ULL };
    std::uint64_t actualAvailableAllocationUnits{ 0ULL };
    std::uint64_t actualPoolUnavailableAllocationUnits{ 0ULL };
    std::uint64_t callerTotalAllocationUnits{ 0ULL };
    std::uint64_t callerAvailableAllocationUnits{ 0ULL };
    std::uint64_t callerPoolUnavailableAllocationUnits{ 0ULL };
    std::uint64_t usedAllocationUnits{ 0ULL };
    std::uint64_t totalReservedAllocationUnits{ 0ULL };
    std::uint64_t volumeStorageReserveAllocationUnits{ 0ULL };
    std::uint64_t availableCommittedAllocationUnits{ 0ULL };
    std::uint64_t poolAvailableAllocationUnits{ 0ULL };
    std::uint32_t sectorsPerAllocationUnit{ 0U };
    std::uint32_t bytesPerSector{ 0U };
};
static_assert(sizeof(LocalDiskSpaceInfo) == 96U);

struct LocalLoadParms32
{
    void* envAddress{ nullptr };
    const char* cmdLine{ nullptr };
    const char* cmdShow{ nullptr };
    std::uint32_t reserved{ 0U };
};

struct LocalEnclaveCreateInfoVbs
{
    std::uint32_t flags{ 0U };
    std::uint8_t ownerId[32]{};
};
static_assert(sizeof(LocalEnclaveCreateInfoVbs) == 36U);

struct LocalCopyFile2ExtParams
{
    std::uint32_t dwSize{ sizeof(LocalCopyFile2ExtParams) };
    std::uint32_t dwCopyFlags{ 0U };
    std::int32_t* pfCancel{ nullptr };
    void* pProgressRoutine{ nullptr };
    void* pvCallbackContext{ nullptr };
};

// ============================================================================
// RAII Resource Guards (Zero Leaked Handles, Atoms, Memory, Modules, or State)
// ============================================================================

class ScopedLocalAtom final
{
public:
    explicit ScopedLocalAtom(const std::uint16_t atom = 0U) noexcept : m_atom(atom) {}
    ScopedLocalAtom(const ScopedLocalAtom&) = delete;
    ScopedLocalAtom& operator=(const ScopedLocalAtom&) = delete;
    ~ScopedLocalAtom() noexcept { Reset(); }

    void Reset(const std::uint16_t next = 0U) noexcept
    {
        if (m_atom != 0U)
        {
            ::CbNt::Testing::ExpectValEq(K32::InvokeDeleteAtom(m_atom), 0U, "DeleteAtom");
        }
        m_atom = next;
    }

    [[nodiscard]] std::uint16_t Get() const noexcept { return m_atom; }

private:
    std::uint16_t m_atom{ 0U };
};

class ScopedGlobalAtom final
{
public:
    explicit ScopedGlobalAtom(const std::uint16_t atom = 0U) noexcept : m_atom(atom) {}
    ScopedGlobalAtom(const ScopedGlobalAtom&) = delete;
    ScopedGlobalAtom& operator=(const ScopedGlobalAtom&) = delete;
    ~ScopedGlobalAtom() noexcept { Reset(); }

    void Reset(const std::uint16_t next = 0U) noexcept
    {
        if (m_atom != 0U)
        {
            ::CbNt::Testing::ExpectValEq(K32::InvokeGlobalDeleteAtom(m_atom), 0U, "GlobalDeleteAtom");
        }
        m_atom = next;
    }

    [[nodiscard]] std::uint16_t Get() const noexcept { return m_atom; }

private:
    std::uint16_t m_atom{ 0U };
};

class ScopedActCtx final
{
public:
    explicit ScopedActCtx(HANDLE h = INVALID_HANDLE_VALUE) noexcept : m_h(h) {}
    ScopedActCtx(const ScopedActCtx&) = delete;
    ScopedActCtx& operator=(const ScopedActCtx&) = delete;
    ~ScopedActCtx() noexcept
    {
        if (Valid())
        {
            CbNt::Testing::ChildOutcomeTracker acV;
            acV.VerifyVoid(K32::InvokeReleaseActCtx(m_h), "ReleaseActCtx[raii]");
        }
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_h; }
    [[nodiscard]] bool Valid() const noexcept { return m_h != nullptr && m_h != INVALID_HANDLE_VALUE; }

private:
    HANDLE m_h{ INVALID_HANDLE_VALUE };
};

class ScopedK32Module final
{
public:
    explicit ScopedK32Module(HMODULE mod = nullptr) noexcept : m_mod(mod) {}
    ScopedK32Module(const ScopedK32Module&) = delete;
    ScopedK32Module& operator=(const ScopedK32Module&) = delete;
    ~ScopedK32Module() noexcept { Reset(); }

    void Reset(HMODULE next = nullptr) noexcept
    {
        if (m_mod != nullptr)
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeFreeLibrary(m_mod), "FreeLibrary");
        }
        m_mod = next;
    }

    [[nodiscard]] HMODULE Get() const noexcept { return m_mod; }
    [[nodiscard]] HMODULE Release() noexcept
    {
        HMODULE const out = m_mod;
        m_mod = nullptr;
        return out;
    }

private:
    HMODULE m_mod{ nullptr };
};

class ScopedDllDirCookie final
{
public:
    explicit ScopedDllDirCookie(void* cookie = nullptr) noexcept : m_cookie(cookie) {}
    ScopedDllDirCookie(const ScopedDllDirCookie&) = delete;
    ScopedDllDirCookie& operator=(const ScopedDllDirCookie&) = delete;
    ~ScopedDllDirCookie() noexcept { Reset(); }

    void Reset(void* next = nullptr) noexcept
    {
        if (m_cookie != nullptr)
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeRemoveDllDirectory(m_cookie), "RemoveDllDirectory");
        }
        m_cookie = next;
    }

    [[nodiscard]] void* Release() noexcept
    {
        void* const out = m_cookie;
        m_cookie = nullptr;
        return out;
    }

private:
    void* m_cookie{ nullptr };
};

class ScopedFindHandle final
{
public:
    explicit ScopedFindHandle(HANDLE h = INVALID_HANDLE_VALUE) noexcept : m_h(h) {}
    ScopedFindHandle(const ScopedFindHandle&) = delete;
    ScopedFindHandle& operator=(const ScopedFindHandle&) = delete;
    ~ScopedFindHandle() noexcept
    {
        if (Valid())
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeFindClose(m_h), "FindClose");
        }
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_h; }
    [[nodiscard]] bool Valid() const noexcept { return m_h != nullptr && m_h != INVALID_HANDLE_VALUE; }

private:
    HANDLE m_h{ INVALID_HANDLE_VALUE };
};

class ScopedFindVolumeHandle final
{
public:
    explicit ScopedFindVolumeHandle(HANDLE h = INVALID_HANDLE_VALUE) noexcept : m_h(h) {}
    ScopedFindVolumeHandle(const ScopedFindVolumeHandle&) = delete;
    ScopedFindVolumeHandle& operator=(const ScopedFindVolumeHandle&) = delete;
    ~ScopedFindVolumeHandle() noexcept
    {
        if (Valid())
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeFindVolumeClose(m_h), "FindVolumeClose");
        }
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_h; }
    [[nodiscard]] bool Valid() const noexcept { return m_h != nullptr && m_h != INVALID_HANDLE_VALUE; }

private:
    HANDLE m_h{ INVALID_HANDLE_VALUE };
};

class ScopedBackupContext final
{
public:
    ScopedBackupContext(HANDLE fileHandle, void*& ctx) noexcept
        : m_file(fileHandle)
        , m_ctx(ctx)
    {
    }
    ScopedBackupContext(const ScopedBackupContext&) = delete;
    ScopedBackupContext& operator=(const ScopedBackupContext&) = delete;
    ~ScopedBackupContext() noexcept
    {
        if (m_ctx != nullptr && m_file != nullptr && m_file != INVALID_HANDLE_VALUE)
        {
            std::uint32_t dummyRead = 0U;
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeBackupRead(m_file, nullptr, 0U, &dummyRead, 1, 0, &m_ctx), "BackupRead");
        }
    }

private:
    HANDLE m_file{ INVALID_HANDLE_VALUE };
    void*& m_ctx;
};

class ScopedFlsSlot final
{
public:
    explicit ScopedFlsSlot(const std::uint32_t slot = FLS_OUT_OF_INDEXES) noexcept : m_slot(slot) {}
    ScopedFlsSlot(const ScopedFlsSlot&) = delete;
    ScopedFlsSlot& operator=(const ScopedFlsSlot&) = delete;
    ~ScopedFlsSlot() noexcept
    {
        if (Valid())
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeFlsFree(m_slot), "FlsFree");
        }
    }

    [[nodiscard]] std::uint32_t Get() const noexcept { return m_slot; }
    [[nodiscard]] bool Valid() const noexcept { return m_slot != FLS_OUT_OF_INDEXES; }

private:
    std::uint32_t m_slot{ FLS_OUT_OF_INDEXES };
};

class ScopedPrivateK32Heap final
{
public:
    explicit ScopedPrivateK32Heap(HANDLE h = nullptr) noexcept : m_h(h) {}
    ScopedPrivateK32Heap(const ScopedPrivateK32Heap&) = delete;
    ScopedPrivateK32Heap& operator=(const ScopedPrivateK32Heap&) = delete;
    ~ScopedPrivateK32Heap() noexcept
    {
        if (m_h != nullptr)
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeHeapDestroy(m_h), "HeapDestroy");
        }
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_h; }
    [[nodiscard]] bool Valid() const noexcept { return m_h != nullptr; }

private:
    HANDLE m_h{ nullptr };
};

class ScopedGlobalMem final
{
public:
    explicit ScopedGlobalMem(HGLOBAL h = nullptr) noexcept : m_h(h) {}
    ScopedGlobalMem(const ScopedGlobalMem&) = delete;
    ScopedGlobalMem& operator=(const ScopedGlobalMem&) = delete;
    ~ScopedGlobalMem() noexcept { Reset(); }

    void Reset(HGLOBAL next = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ::CbNt::Testing::ExpectPtrNull(K32::InvokeGlobalFree(m_h), "GlobalFree");
        }
        m_h = next;
    }

    [[nodiscard]] HGLOBAL Get() const noexcept { return m_h; }
    [[nodiscard]] HGLOBAL Release() noexcept
    {
        HGLOBAL const out = m_h;
        m_h = nullptr;
        return out;
    }

private:
    HGLOBAL m_h{ nullptr };
};

class ScopedLocalMem final
{
public:
    explicit ScopedLocalMem(HLOCAL h = nullptr) noexcept : m_h(h) {}
    ScopedLocalMem(const ScopedLocalMem&) = delete;
    ScopedLocalMem& operator=(const ScopedLocalMem&) = delete;
    ~ScopedLocalMem() noexcept { Reset(); }

    void Reset(HLOCAL next = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ::CbNt::Testing::ExpectPtrNull(K32::InvokeLocalFree(m_h), "LocalFree");
        }
        m_h = next;
    }

    [[nodiscard]] HLOCAL Get() const noexcept { return m_h; }

private:
    HLOCAL m_h{ nullptr };
};

class ScopedIoRing final
{
public:
    explicit ScopedIoRing(void* ring = nullptr) noexcept : m_ring(ring) {}
    ScopedIoRing(const ScopedIoRing&) = delete;
    ScopedIoRing& operator=(const ScopedIoRing&) = delete;
    ~ScopedIoRing() noexcept { Reset(); }

    void Reset(void* next = nullptr) noexcept
    {
        if (m_ring != nullptr)
        {
            ::CbNt::Testing::ExpectValEq(K32::InvokeCloseIoRing(m_ring), 0U, "CloseIoRing");
        }
        m_ring = next;
    }

    [[nodiscard]] void* Get() const noexcept { return m_ring; }

private:
    void* m_ring{ nullptr };
};

class ScopedPssWalkMarker final
{
public:
    explicit ScopedPssWalkMarker(void* marker = nullptr) noexcept : m_marker(marker) {}
    ScopedPssWalkMarker(const ScopedPssWalkMarker&) = delete;
    ScopedPssWalkMarker& operator=(const ScopedPssWalkMarker&) = delete;
    ~ScopedPssWalkMarker() noexcept { Reset(); }

    void Reset(void* next = nullptr) noexcept
    {
        if (m_marker != nullptr)
        {
            ::CbNt::Testing::ExpectValEq(K32::InvokePssWalkMarkerFree(m_marker), 0U, "PssWalkMarkerFree");
        }
        m_marker = next;
    }

    [[nodiscard]] void* Get() const noexcept { return m_marker; }

private:
    void* m_marker{ nullptr };
};

class ScopedTimerQueue final
{
public:
    explicit ScopedTimerQueue(HANDLE hq = nullptr) noexcept : m_hq(hq) {}
    ScopedTimerQueue(const ScopedTimerQueue&) = delete;
    ScopedTimerQueue& operator=(const ScopedTimerQueue&) = delete;
    ~ScopedTimerQueue() noexcept
    {
        if (m_hq != nullptr)
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeDeleteTimerQueueEx(m_hq, INVALID_HANDLE_VALUE), "DeleteTimerQueueEx");
        }
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_hq; }

private:
    HANDLE m_hq{ nullptr };
};

class ScopedDosDeviceA final
{
public:
    ScopedDosDeviceA(std::string name, std::string target)
        : m_name(std::move(name))
        , m_target(std::move(target))
    {
    }
    ScopedDosDeviceA(const ScopedDosDeviceA&) = delete;
    ScopedDosDeviceA& operator=(const ScopedDosDeviceA&) = delete;
    ~ScopedDosDeviceA() noexcept { Remove(); }

    void Arm() noexcept { m_active = true; }
    void Remove() noexcept
    {
        if (m_active)
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeDefineDosDeviceA(DDD_REMOVE_DEFINITION, m_name.c_str(), m_target.c_str()), "DefineDosDeviceA");
            m_active = false;
        }
    }

private:
    std::string m_name;
    std::string m_target;
    bool m_active{ false };
};

class ScopedDosDeviceW final
{
public:
    ScopedDosDeviceW(std::wstring name, std::wstring target)
        : m_name(std::move(name))
        , m_target(std::move(target))
    {
    }
    ScopedDosDeviceW(const ScopedDosDeviceW&) = delete;
    ScopedDosDeviceW& operator=(const ScopedDosDeviceW&) = delete;
    ~ScopedDosDeviceW() noexcept { Remove(); }

    void Arm() noexcept { m_active = true; }
    void Remove() noexcept
    {
        if (m_active)
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeDefineDosDeviceW(DDD_REMOVE_DEFINITION, m_name.c_str(), m_target.c_str()), "DefineDosDeviceW");
            m_active = false;
        }
    }

private:
    std::wstring m_name;
    std::wstring m_target;
    bool m_active{ false };
};

/// @brief Dynamically acquires a real KTM transaction via ktmw32.dll and rolls it back in ~dtor.
class ScopedKtmTransaction final
{
public:
    using FnCreateTx = HANDLE(WINAPI*)(SECURITY_ATTRIBUTES*, GUID*, DWORD, DWORD, DWORD, DWORD, wchar_t*);
    using FnRollbackTx = BOOL(WINAPI*)(HANDLE);

    ScopedKtmTransaction() noexcept
    {
        m_ktm.Reset(::LoadLibraryExW(L"ktmw32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32));
        if (m_ktm.Get() == nullptr)
        {
            return;
        }
        const FARPROC pCreate = ::GetProcAddress(m_ktm.Get(), "CreateTransaction");
        const FARPROC pRollback = ::GetProcAddress(m_ktm.Get(), "RollbackTransaction");
        if (pCreate == nullptr || pRollback == nullptr)
        {
            return;
        }
        const auto fnCreate = std::bit_cast<FnCreateTx>(pCreate);
        m_fnRollback = std::bit_cast<FnRollbackTx>(pRollback);
        std::wstring desc = L"CbNtW4KtmTx";
        HANDLE const hTx = fnCreate(nullptr, nullptr, 0U, 0U, 0U, 0U, desc.data());
        if (hTx != nullptr && hTx != INVALID_HANDLE_VALUE)
        {
            m_tx.Reset(hTx);
        }
    }

    ScopedKtmTransaction(const ScopedKtmTransaction&) = delete;
    ScopedKtmTransaction& operator=(const ScopedKtmTransaction&) = delete;

    ~ScopedKtmTransaction() noexcept
    {
        if (m_tx.Valid() && m_fnRollback != nullptr)
        {
            static_cast<void>(m_fnRollback(m_tx.Get()));
        }
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_tx.Get(); }
    [[nodiscard]] bool Valid() const noexcept { return m_tx.Valid(); }

private:
    ScopedK32Module m_ktm;
    FnRollbackTx m_fnRollback{ nullptr };
    Fix::ScopedWinHandle m_tx;
};

// ============================================================================
// Deterministic Callback Functions (Pure Win32 ABI, Zero Leaks)
// ============================================================================

struct InitOncePayload
{
    std::atomic<std::uint32_t> calls{ 0U };
    std::int32_t shouldSucceed{ 1 };
    int value{ 0x5A5A };
};

BOOL WINAPI W4InitOnceCb(PINIT_ONCE /*initOnce*/, PVOID param, PVOID* context) noexcept
{
    auto* const p = static_cast<InitOncePayload*>(param);
    if (p == nullptr)
    {
        return FALSE;
    }
    p->calls.fetch_add(1U, std::memory_order_relaxed);
    if (p->shouldSucceed == 0)
    {
        return FALSE;
    }
    if (context != nullptr)
    {
        *context = &p->value;
    }
    return TRUE;
}

BOOL WINAPI W4EnumPageFileCbA(LPVOID ctx, void* /*pPageFileInfo*/, LPCSTR /*filename*/) noexcept
{
    if (ctx != nullptr)
    {
        static_cast<std::atomic<std::uint32_t>*>(ctx)->fetch_add(1U, std::memory_order_relaxed);
    }
    return TRUE;
}

BOOL WINAPI W4EnumPageFileCbW(LPVOID ctx, void* /*pPageFileInfo*/, LPCWSTR /*filename*/) noexcept
{
    if (ctx != nullptr)
    {
        static_cast<std::atomic<std::uint32_t>*>(ctx)->fetch_add(1U, std::memory_order_relaxed);
    }
    return TRUE;
}

DWORD WINAPI W4CopyProgressCb(
    LARGE_INTEGER /*totalFileSize*/,
    LARGE_INTEGER /*totalBytesTransferred*/,
    LARGE_INTEGER /*streamSize*/,
    LARGE_INTEGER /*streamBytesTransferred*/,
    DWORD /*dwStreamNumber*/,
    DWORD /*dwCallbackReason*/,
    HANDLE /*hSourceFile*/,
    HANDLE /*hDestinationFile*/,
    LPVOID lpData) noexcept
{
    if (lpData != nullptr)
    {
        static_cast<std::atomic<std::uint32_t>*>(lpData)->fetch_add(1U, std::memory_order_relaxed);
    }
    return PROGRESS_CONTINUE;
}

struct TpCallbackContext
{
    CRITICAL_SECTION* cs{ nullptr };
    HANDLE doneEvent{ nullptr };
    std::atomic<std::uint32_t> runs{ 0U };
    std::atomic<std::int32_t> mayRunLongResult{ -1 };
    std::atomic<std::uint32_t> leaveCsOk{ 0U };
    std::atomic<std::uint32_t> freeLibOk{ 0U };
};

void WINAPI W4TpWorkFullCb(PTP_CALLBACK_INSTANCE inst, PVOID ctx, PTP_WORK /*work*/) noexcept
{
    auto* const c = static_cast<TpCallbackContext*>(ctx);
    if (c == nullptr)
    {
        return;
    }
    const auto rLong = K32::InvokeCallbackMayRunLong(inst);
    if (rLong.has_value())
    {
        c->mayRunLongResult.store(*rLong, std::memory_order_relaxed);
    }
    if (c->cs != nullptr)
    {
        ::EnterCriticalSection(c->cs);
        const auto rLeave = K32::InvokeLeaveCriticalSectionWhenCallbackReturns(inst, c->cs);
        if (rLeave.has_value())
        {
            c->leaveCsOk.store(1U, std::memory_order_relaxed);
        }
    }
    const auto rMod = K32::InvokeLoadLibraryExW(L"version.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (rMod.has_value() && *rMod != nullptr)
    {
        const auto rFree = K32::InvokeFreeLibraryWhenCallbackReturns(inst, *rMod);
        if (rFree.has_value())
        {
            c->freeLibOk.store(1U, std::memory_order_relaxed);
        }
        else
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeFreeLibrary(*rMod), "FreeLibrary");
        }
    }
    c->runs.fetch_add(1U, std::memory_order_release);
    if (c->doneEvent != nullptr)
    {
        static_cast<void>(::SetEvent(c->doneEvent));
    }
}

std::atomic<std::uint32_t> g_w4TpDisassocOk{ 0U };
std::atomic<HANDLE> g_w4TpDisassocEvent{ nullptr };

void WINAPI W4TpWorkDisassocCb(PTP_CALLBACK_INSTANCE inst, PVOID /*ctx*/, PTP_WORK /*work*/) noexcept
{
    const auto rDis = K32::InvokeDisassociateCurrentThreadFromCallback(inst);
    if (rDis.has_value())
    {
        g_w4TpDisassocOk.store(1U, std::memory_order_release);
    }
    HANDLE const ev = g_w4TpDisassocEvent.load(std::memory_order_acquire);
    if (ev != nullptr)
    {
        static_cast<void>(::SetEvent(ev));
    }
}

void WINAPI W4TpWorkSimpleCb(PTP_CALLBACK_INSTANCE /*inst*/, PVOID ctx, PTP_WORK /*work*/) noexcept
{
    if (ctx != nullptr)
    {
        static_cast<std::atomic<std::uint32_t>*>(ctx)->fetch_add(1U, std::memory_order_release);
    }
}

void WINAPI W4TpTimerCb(PTP_CALLBACK_INSTANCE /*inst*/, PVOID ctx, PTP_TIMER /*timer*/) noexcept
{
    auto* const ev = static_cast<HANDLE*>(ctx);
    if (ev != nullptr && *ev != nullptr)
    {
        static_cast<void>(::SetEvent(*ev));
    }
}

void WINAPI W4TpWaitCb(PTP_CALLBACK_INSTANCE /*inst*/, PVOID ctx, PTP_WAIT /*wait*/, TP_WAIT_RESULT /*res*/) noexcept
{
    auto* const ev = static_cast<HANDLE*>(ctx);
    if (ev != nullptr && *ev != nullptr)
    {
        static_cast<void>(::SetEvent(*ev));
    }
}

void WINAPI W4TpIoCb(
    PTP_CALLBACK_INSTANCE /*inst*/,
    PVOID /*ctx*/,
    PVOID /*overlapped*/,
    ULONG /*ioResult*/,
    ULONG_PTR /*bytesTransferred*/,
    PTP_IO /*io*/) noexcept
{
}

struct BindIoCompCtx
{
    HANDLE doneEvent{ nullptr };
    std::atomic<std::uint32_t> errorCode{ 0xFFFFFFFFU };
    std::atomic<std::uint32_t> bytesTransferred{ 0U };
};

BindIoCompCtx g_w4BindIoCtx{};

void WINAPI W4BindIoCompCb(DWORD dwErrorCode, DWORD dwNumberOfBytesTransferred, LPOVERLAPPED /*ov*/) noexcept
{
    g_w4BindIoCtx.errorCode.store(dwErrorCode, std::memory_order_relaxed);
    g_w4BindIoCtx.bytesTransferred.store(dwNumberOfBytesTransferred, std::memory_order_relaxed);
    if (g_w4BindIoCtx.doneEvent != nullptr)
    {
        static_cast<void>(::SetEvent(g_w4BindIoCtx.doneEvent));
    }
}

void WINAPI W4TimerQueueCb(PVOID param, BOOLEAN /*timerOrWaitFired*/) noexcept
{
    auto* const ev = static_cast<HANDLE*>(param);
    if (ev != nullptr && *ev != nullptr)
    {
        static_cast<void>(::SetEvent(*ev));
    }
}

std::atomic<std::uintptr_t> g_w4ApcLastData{ 0U };
std::atomic<std::uint32_t> g_w4ApcHits{ 0U };

void WINAPI W4UserApcCb(ULONG_PTR dwData) noexcept
{
    g_w4ApcLastData.store(dwData, std::memory_order_relaxed);
    g_w4ApcHits.fetch_add(1U, std::memory_order_release);
}

struct WorkItemCtx
{
    HANDLE doneEvent{ nullptr };
    std::atomic<std::uint32_t> hits{ 0U };
};

DWORD WINAPI W4QueueWorkItemProc(LPVOID param) noexcept
{
    auto* const c = static_cast<WorkItemCtx*>(param);
    if (c != nullptr)
    {
        c->hits.fetch_add(1U, std::memory_order_release);
        if (c->doneEvent != nullptr)
        {
            static_cast<void>(::SetEvent(c->doneEvent));
        }
    }
    return 0U;
}

DWORD WINAPI W4SimpleThreadProc(LPVOID param) noexcept
{
    if (param != nullptr)
    {
        static_cast<std::atomic<std::uint32_t>*>(param)->fetch_add(1U, std::memory_order_release);
    }
    return 0x42U;
}

DWORD WINAPI W4ExitThreadWorkerProc(LPVOID param) noexcept
{
    const std::uint32_t code = static_cast<std::uint32_t>(PtrBits(param));
    CbNt::Testing::ChildOutcomeTracker exV;
    const auto r = K32::InvokeExitThread(code);
    exV.VerifyVoid(r, "ExitThread");
    return r.has_value() ? 0xBAD0U : 0xDEADU;
}

struct FreeLibExitCtx
{
    HMODULE mod{ nullptr };
    std::uint32_t exitCode{ 0x3333U };
};

DWORD WINAPI W4FreeLibExitThreadProc(LPVOID param) noexcept
{
    auto* const c = static_cast<FreeLibExitCtx*>(param);
    if (c == nullptr)
    {
        return 0xBAD1U;
    }
    const HMODULE m = c->mod;
    const std::uint32_t code = c->exitCode;
    CbNt::Testing::ChildOutcomeTracker flV;
    flV.VerifyVoid(K32::InvokeFreeLibraryAndExitThread(m, code), "FreeLibraryAndExitThread");
    return 0xBAD2U;
}

struct FiberTestCtx
{
    void* mainFiber{ nullptr };
    std::atomic<std::uint32_t> subRuns{ 0U };
    std::atomic<std::int32_t> beforeConvert{ -1 };
    std::atomic<std::int32_t> duringFiber{ -1 };
    std::atomic<std::int32_t> afterConvertBack{ -1 };
    std::atomic<std::uint32_t> ok{ 0U };
    bool useExConvert{ false };
};

void WINAPI W4SubFiberProc(LPVOID param) noexcept
{
    auto* const c = static_cast<FiberTestCtx*>(param);
    if (c != nullptr)
    {
        c->subRuns.fetch_add(1U, std::memory_order_relaxed);
        if (c->mainFiber != nullptr)
        {
            static_cast<void>(K32::InvokeSwitchToFiber(c->mainFiber));
        }
    }
}

DWORD WINAPI W4FiberThreadProc(LPVOID param) noexcept
{
    auto* const c = static_cast<FiberTestCtx*>(param);
    if (c == nullptr)
    {
        return 1U;
    }
    const auto rBefore = K32::InvokeIsThreadAFiber();
    if (!rBefore.has_value())
    {
        return 2U;
    }
    c->beforeConvert.store(*rBefore, std::memory_order_relaxed);

    const auto rMain = c->useExConvert
        ? K32::InvokeConvertThreadToFiberEx(c, FIBER_FLAG_FLOAT_SWITCH)
        : K32::InvokeConvertThreadToFiber(c);
    if (!rMain.has_value() || *rMain == nullptr)
    {
        return 3U;
    }
    c->mainFiber = *rMain;

    const auto rDuring = K32::InvokeIsThreadAFiber();
    if (!rDuring.has_value())
    {
        ::CbNt::Testing::ExpectBoolTrue(K32::InvokeConvertFiberToThread(), "ConvertFiberToThread");
        return 4U;
    }
    c->duringFiber.store(*rDuring, std::memory_order_relaxed);

    if (!c->useExConvert)
    {
        const auto rSub1 = K32::InvokeCreateFiber(0U, std::bit_cast<void*>(&W4SubFiberProc), c);
        if (!rSub1.has_value() || *rSub1 == nullptr)
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeConvertFiberToThread(), "ConvertFiberToThread");
            return 5U;
        }
        static_cast<void>(K32::InvokeSwitchToFiber(*rSub1));
        static_cast<void>(K32::InvokeDeleteFiber(*rSub1));

        const auto rSub2 = K32::InvokeCreateFiberEx(4096U, 65536U, FIBER_FLAG_FLOAT_SWITCH, std::bit_cast<void*>(&W4SubFiberProc), c);
        if (!rSub2.has_value() || *rSub2 == nullptr)
        {
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeConvertFiberToThread(), "ConvertFiberToThread");
            return 6U;
        }
        static_cast<void>(K32::InvokeSwitchToFiber(*rSub2));
        static_cast<void>(K32::InvokeDeleteFiber(*rSub2));
    }

    const auto rBack = K32::InvokeConvertFiberToThread();
    if (!rBack.has_value() || *rBack == 0)
    {
        return 7U;
    }
    const auto rAfter = K32::InvokeIsThreadAFiber();
    if (!rAfter.has_value())
    {
        return 8U;
    }
    c->afterConvertBack.store(*rAfter, std::memory_order_relaxed);
    c->ok.store(1U, std::memory_order_release);
    return 0U;
}

BOOL WINAPI W4EnumResTypesA(HMODULE /*mod*/, LPSTR /*type*/, LONG_PTR lParam) noexcept
{
    auto* const cnt = std::bit_cast<std::atomic<std::uint32_t>*>(lParam);
    if (cnt != nullptr)
    {
        cnt->fetch_add(1U, std::memory_order_relaxed);
    }
    return TRUE;
}

BOOL WINAPI W4EnumResTypesW(HMODULE /*mod*/, LPWSTR /*type*/, LONG_PTR lParam) noexcept
{
    auto* const cnt = std::bit_cast<std::atomic<std::uint32_t>*>(lParam);
    if (cnt != nullptr)
    {
        cnt->fetch_add(1U, std::memory_order_relaxed);
    }
    return TRUE;
}

BOOL WINAPI W4EnumResNamesA(HMODULE /*mod*/, LPCSTR /*type*/, LPSTR /*name*/, LONG_PTR lParam) noexcept
{
    auto* const cnt = std::bit_cast<std::atomic<std::uint32_t>*>(lParam);
    if (cnt != nullptr)
    {
        cnt->fetch_add(1U, std::memory_order_relaxed);
    }
    return TRUE;
}

BOOL WINAPI W4EnumResNamesW(HMODULE /*mod*/, LPCWSTR /*type*/, LPWSTR /*name*/, LONG_PTR lParam) noexcept
{
    auto* const cnt = std::bit_cast<std::atomic<std::uint32_t>*>(lParam);
    if (cnt != nullptr)
    {
        cnt->fetch_add(1U, std::memory_order_relaxed);
    }
    return TRUE;
}

BOOL WINAPI W4EnumResLangsA(HMODULE /*mod*/, LPCSTR /*type*/, LPCSTR /*name*/, WORD /*lang*/, LONG_PTR lParam) noexcept
{
    auto* const cnt = std::bit_cast<std::atomic<std::uint32_t>*>(lParam);
    if (cnt != nullptr)
    {
        cnt->fetch_add(1U, std::memory_order_relaxed);
    }
    return TRUE;
}

BOOL WINAPI W4EnumResLangsW(HMODULE /*mod*/, LPCWSTR /*type*/, LPCWSTR /*name*/, WORD /*lang*/, LONG_PTR lParam) noexcept
{
    auto* const cnt = std::bit_cast<std::atomic<std::uint32_t>*>(lParam);
    if (cnt != nullptr)
    {
        cnt->fetch_add(1U, std::memory_order_relaxed);
    }
    return TRUE;
}

struct LocalPssAllocator
{
    void* context{ nullptr };
    void*(WINAPI* allocRoutine)(void* context, DWORD size){ nullptr };
    void(WINAPI* freeRoutine)(void* context, void* address){ nullptr };
};
static_assert(sizeof(LocalPssAllocator) == (sizeof(void*) == 8U ? 24U : 12U));

void* WINAPI W4FailPssAlloc(void* /*ctx*/, DWORD /*size*/) noexcept
{
    return nullptr;
}

void WINAPI W4NoopPssFree(void* /*ctx*/, void* /*addr*/) noexcept
{
}

class ScopedLow4GbPage final
{
public:
    ScopedLow4GbPage() noexcept
    {
        if constexpr (sizeof(void*) == 8U)
        {
            for (std::uintptr_t addr = 0x10000000U; addr < 0x70000000U; addr += 0x01000000U)
            {
                void* const p = ::VirtualAlloc(
                    std::bit_cast<void*>(addr), 4096U, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
                if (p != nullptr)
                {
                    const std::uintptr_t bits = PtrBits(p);
                    if (bits > 0U && bits <= 0xFFFFF000ULL)
                    {
                        m_ptr = p;
                        break;
                    }
                    static_cast<void>(::VirtualFree(p, 0U, MEM_RELEASE));
                }
            }
        }
    }
    ~ScopedLow4GbPage() noexcept
    {
        if (m_ptr != nullptr)
        {
            static_cast<void>(::VirtualFree(m_ptr, 0U, MEM_RELEASE));
        }
    }
    ScopedLow4GbPage(const ScopedLow4GbPage&) = delete;
    ScopedLow4GbPage& operator=(const ScopedLow4GbPage&) = delete;

    [[nodiscard]] void* Get() const noexcept { return m_ptr; }

private:
    void* m_ptr{ nullptr };
};

__declspec(noinline) void ZeroOutgoingStackScratchForSxs() noexcept
{
    volatile std::uint64_t pad[512];
    for (std::size_t i = 0U; i < 512U; ++i)
    {
        pad[i] = 0ULL;
    }
}

__declspec(noinline) std::expected<std::int32_t, LoadError> CallConstructSxsViaK32NoInline(
    const void* ntPath,
    const void* win32Path,
    const wchar_t* assemblyDir,
    const std::size_t slot16,
    void* slot17,
    const std::uint32_t slot18,
    void* slot19,
    void* slot20) noexcept
{
    const auto rSxs = K32::InvokeBasepConstructSxsCreateProcessMessage(
        ntPath,
        win32Path,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        0U,
        0U,
        nullptr,
        0U,
        0U,
        assemblyDir,
        nullptr,
        nullptr,
        nullptr,
        slot16,
        slot17,
        slot18,
        slot19,
        slot20);
    CbNt::Testing::ChildOutcomeTracker sxsV;
    sxsV.VerifyNtErr(rSxs, "BasepConstructSxsCreateProcessMessage[invalid_dir]");
    return rSxs;
}

__declspec(noinline) std::expected<std::int32_t, LoadError> InvokeBasepConstructSxsPortable(
    const LocalUnicodeString* ntPath,
    const LocalUnicodeString* win32Path,
    const wchar_t* assemblyDir,
    std::uint32_t* outFlags,
    void* outMsg,
    void* outUtil,
    void* low4GbUtilPage) noexcept
{
    if constexpr (sizeof(void*) == 8U)
    {
        // Kernel32Exports.h declares 20 params matching x86 ret 50h (two 64-bit params split into four 32-bit
        // slots), whereas x64 kernel32.dll reads 18 slots: slot16=PULONG outFlags, slot17=outMsg, slot18=outUtil.
        // Pre-warm resolver cache and zero outgoing stack frame so the 32-bit low4GbUtilPage in slot18 has
        // zeroed upper 32 bits when kernel32.dll loads it as a 64-bit pointer.
        static_cast<void>(K32::ResolveBasepConstructSxsCreateProcessMessage());
        const std::uint32_t lowUtil32 = static_cast<std::uint32_t>(PtrBits(low4GbUtilPage));
        ZeroOutgoingStackScratchForSxs();
        return CallConstructSxsViaK32NoInline(
            ntPath, win32Path, assemblyDir, PtrBits(outFlags), outMsg, lowUtil32, outMsg, outUtil);
    }
    else
    {
        const std::uint32_t outFlags32 = static_cast<std::uint32_t>(PtrBits(outFlags));
        return CallConstructSxsViaK32NoInline(
            ntPath, win32Path, assemblyDir, 0U, nullptr, outFlags32, outMsg, outUtil);
    }
}

BOOLEAN CALLBACK W4SecureMemCacheCb(PVOID /*addr*/, SIZE_T /*range*/) noexcept
{
    return TRUE;
}

BOOLEAN CALLBACK W4SecureMemCacheCb2(PVOID /*addr*/, SIZE_T /*range*/) noexcept
{
    return TRUE;
}

constexpr std::uint32_t kW4CustomExcCode = 0x20C80001U;
std::atomic<bool> g_w4VehArmed{ false };
std::atomic<std::uint32_t> g_w4VehHits{ 0U };
std::atomic<std::uint32_t> g_w4VchHits{ 0U };

LONG WINAPI W4SafeVehHandler(PEXCEPTION_POINTERS ep) noexcept
{
    if (g_w4VehArmed.load(std::memory_order_acquire) &&
        ep != nullptr &&
        ep->ExceptionRecord != nullptr &&
        ep->ExceptionRecord->ExceptionCode == kW4CustomExcCode)
    {
        if (ep->ExceptionRecord->NumberParameters >= 1U &&
            ep->ExceptionRecord->ExceptionInformation[0] == 0xCAFEU)
        {
            g_w4VehHits.fetch_add(1U, std::memory_order_release);
        }
    }
    // Always return EXCEPTION_CONTINUE_SEARCH (avoids NtContinue / CET shadow-stack hazards);
    // TryRaiseCustomExceptionSeh catches kW4CustomExcCode cleanly.
    return EXCEPTION_CONTINUE_SEARCH;
}

__declspec(noinline) void CallRaiseCustomExceptionRaw(
    const std::uint32_t code,
    const std::uintptr_t arg0,
    bool* outResolved)
{
    const auto r = K32::InvokeRaiseException(code, 0U, 1U, &arg0);
    *outResolved = r.has_value();
}

bool TryRaiseCustomExceptionSeh(
    const std::uint32_t code,
    const std::uintptr_t arg0,
    bool* outResolved,
    std::uint32_t* outCaughtCode)
{
    *outResolved = false;
    *outCaughtCode = 0U;
    __try
    {
        CallRaiseCustomExceptionRaw(code, arg0, outResolved);
        return false;
    }
    __except (GetExceptionCode() == code ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        *outCaughtCode = GetExceptionCode();
        *outResolved = true;
        return true;
    }
}

LONG WINAPI W4SafeVchHandler(PEXCEPTION_POINTERS ep) noexcept
{
    if (ep != nullptr &&
        ep->ExceptionRecord != nullptr &&
        ep->ExceptionRecord->ExceptionCode == kW4CustomExcCode)
    {
        g_w4VchHits.fetch_add(1U, std::memory_order_release);
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

std::atomic<std::uint32_t> g_w4CtrlHandlerHits{ 0U };

BOOL WINAPI W4SafeCtrlHandler(DWORD /*ctrlType*/) noexcept
{
    g_w4CtrlHandlerHits.fetch_add(1U, std::memory_order_release);
    return TRUE;
}

DWORD WINAPI W4BaseThreadInitInnerProc(LPVOID param) noexcept
{
    if (param != nullptr)
    {
        static_cast<std::atomic<std::uint32_t>*>(param)->store(1U, std::memory_order_release);
    }
    return 0x5A5AU;
}

DWORD WINAPI W4BaseThreadInitLauncherProc(LPVOID param) noexcept
{
    static_cast<void>(K32::InvokeBaseThreadInitThunk(
        0U,
        std::bit_cast<void*>(&W4BaseThreadInitInnerProc),
        param));
    return 0xBAD3U;
}

__declspec(noinline) void CallDelayLoadFailureHookRaw(
    const char* dllName,
    const char* procName,
    void** outPtr,
    bool* outResolved)
{
    const auto r = K32::InvokeDelayLoadFailureHook(dllName, procName);
    *outResolved = r.has_value();
    *outPtr = r.has_value() ? *r : nullptr;
}

bool TryDelayLoadFailureHookSeh(
    const char* dllName,
    const char* procName,
    void** outPtr,
    bool* outResolved,
    std::uint32_t* outExceptionCode)
{
    *outPtr = nullptr;
    *outResolved = false;
    *outExceptionCode = 0U;
    __try
    {
        CallDelayLoadFailureHookRaw(dllName, procName, outPtr, outResolved);
        return true;
    }
    __except (
        (GetExceptionCode() == 0x00000505U || // ERROR_DELAY_LOAD_FAILED raised by kernelbase!DelayLoadFailureHook
         GetExceptionCode() == 0xC06D007EU ||
         GetExceptionCode() == 0xC06D007FU)
            ? EXCEPTION_EXECUTE_HANDLER
            : EXCEPTION_CONTINUE_SEARCH)
    {
        *outExceptionCode = GetExceptionCode();
        *outResolved = true;
        return true;
    }
}

// ============================================================================
// Child-Isolated Workers (--child-exec=w4_k32_p1_*)
// ============================================================================

int ChildNoop()
{
    return 0;
}

int ChildFatalAppExitA()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    Fix::ScopedAutoCloseModalHook modalGuard;
    static_cast<void>(modalGuard.Active());
    static_cast<void>(K32::InvokeFatalAppExitA(0U, "cbnt_w4_k32_p1_fatal_a"));
    // FatalAppExitA terminates via ExitProcess(0); returning 99 signals unexpected return.
    return 99;
}

int ChildFatalAppExitW()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    Fix::ScopedAutoCloseModalHook modalGuard;
    static_cast<void>(modalGuard.Active());
    static_cast<void>(K32::InvokeFatalAppExitW(0U, L"cbnt_w4_k32_p1_fatal_w"));
    // FatalAppExitW terminates via ExitProcess(0); returning 99 signals unexpected return.
    return 99;
}

int ChildFatalExit()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    static_cast<void>(K32::InvokeFatalExit(42));
    return 99;
}

int ChildRaiseFailFast()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    EXCEPTION_RECORD rec{};
    rec.ExceptionCode = 0xC0000409U;
    rec.ExceptionFlags = EXCEPTION_NONCONTINUABLE;
    static_cast<void>(K32::InvokeRaiseFailFastException(&rec, nullptr, FAIL_FAST_GENERATE_EXCEPTION_ADDRESS));
    return 99;
}

int ChildCtrlRoutine()
{
    ChildOutcomeTracker v;
    g_w4CtrlHandlerHits.store(0U, std::memory_order_relaxed);
    // Clear inherited CONSOLE_IGNORE_CTRL_C flag if set, then dispatch CTRL_BREAK_EVENT
    // (which kernelbase!CtrlRoutine always dispatches to registered handlers).
    static_cast<void>(::SetConsoleCtrlHandler(nullptr, FALSE));
    const BOOL added = ::SetConsoleCtrlHandler(&W4SafeCtrlHandler, TRUE);
    v.VerifyCond(added != 0, "SetConsoleCtrlHandler[add]");
    if (added != 0)
    {
        const auto rCtrl = K32::InvokeCtrlRoutine(CTRL_BREAK_EVENT);
        v.VerifyCond(rCtrl.has_value() && (*rCtrl == 0 || *rCtrl == 1), "CtrlRoutine[ok_ret]");
        v.VerifyCond(g_w4CtrlHandlerHits.load(std::memory_order_acquire) >= 1U, "CtrlRoutine[handler_invoked]");
        static_cast<void>(::SetConsoleCtrlHandler(&W4SafeCtrlHandler, FALSE));
    }
    return v.ExitCode();
}

int ChildConsoleApis()
{
    ChildOutcomeTracker v;

    // 1. GetConsoleInputExeNameA (2 modes: valid buffer + 0-length overflow) & GetConsoleInputExeNameW
    {
        std::array<char, 260> exeA{};
        v.VerifyBoolTrue(K32::InvokeGetConsoleInputExeNameA(static_cast<std::uint16_t>(exeA.size()), exeA.data()),
            "GetConsoleInputExeNameA[ok]");

        std::array<char, 4> tinyA{};
        ::SetLastError(ERROR_SUCCESS);
        // Historic kernelbase quirk: returns 0 or 2 with GLE=ERROR_BUFFER_OVERFLOW on insufficient buffer.
        const auto rExeZero = K32::InvokeGetConsoleInputExeNameA(0U, tinyA.data());
        v.VerifyCond(rExeZero.has_value() && (*rExeZero == 0 || *rExeZero == 2),
            "GetConsoleInputExeNameA[zero_len]");
        v.VerifyCond(::GetLastError() == ERROR_BUFFER_OVERFLOW || ::GetLastError() == ERROR_INVALID_PARAMETER,
            "GetConsoleInputExeNameA[zero_len_gle]");

        std::array<wchar_t, 260> exeW{};
        v.VerifyBoolTrue(K32::InvokeGetConsoleInputExeNameW(
            static_cast<std::uint32_t>(exeW.size()),
            std::bit_cast<char*>(exeW.data())),
            "GetConsoleInputExeNameW[ok]");
    }

    // 2. Detach any inherited console, test negative AttachConsole, allocate headless console
    ::CbNt::Testing::ExpectBoolTrue(K32::InvokeFreeConsole(), "FreeConsole");

    ::SetLastError(ERROR_SUCCESS);
    v.VerifyBoolFalse(K32::InvokeAttachConsole(0xFFFFFFFEU), "AttachConsole[invalid_pid]");
    v.VerifyCond(::GetLastError() != ERROR_SUCCESS, "AttachConsole[invalid_pid_gle]");

    {
        ALLOC_CONSOLE_OPTIONS opts{};
        opts.mode = ALLOC_CONSOLE_MODE_NO_WINDOW;
        opts.useShowWindow = FALSE;
        opts.showWindow = 0U;
        ALLOC_CONSOLE_RESULT allocRes = ALLOC_CONSOLE_RESULT_NO_CONSOLE;
        const auto rAllocOpt = K32::InvokeAllocConsoleWithOptions(&opts, &allocRes);
        if (rAllocOpt.has_value())
        {
            v.VerifyCond(*rAllocOpt >= 0, "AllocConsoleWithOptions[hr_ok]");
            v.VerifyCond(static_cast<int>(allocRes) >= 0 && static_cast<int>(allocRes) <= 2, "AllocConsoleWithOptions[result_range]");
        }
        else
        {
            v.VerifyCond(rAllocOpt.error().code == LoadErrorCode::ExportNotFound,
                "AllocConsoleWithOptions[export_not_found_on_pre_24h2]");
            ::CbNt::Testing::ExpectBoolTrue(K32::InvokeAllocConsole(), "AllocConsole");
        }
    }

    // 3. Create off-screen console screen buffer + FillConsoleOutput* (2 modes each)
    Fix::ScopedWinHandle conBuf;
    {
        const auto rBuf = K32::InvokeCreateConsoleScreenBuffer(
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr,
            CONSOLE_TEXTMODE_BUFFER,
            nullptr);
        if (rBuf.has_value() && *rBuf != nullptr && *rBuf != INVALID_HANDLE_VALUE)
        {
            conBuf.Reset(*rBuf);
        }
    }

    std::uint32_t written = 0U;
    if (conBuf.Valid())
    {
        written = 0U;
        v.VerifyBoolTrue(K32::InvokeFillConsoleOutputCharacterA(conBuf.Get(), 'A', 16U, COORD{ 0, 0 }, &written),
            "FillConsoleOutputCharacterA[pos]");
        v.VerifyCond(written == 16U, "FillConsoleOutputCharacterA[written_16]");

        written = 0U;
        v.VerifyBoolTrue(K32::InvokeFillConsoleOutputCharacterW(conBuf.Get(), L'W', 16U, COORD{ 0, 1 }, &written),
            "FillConsoleOutputCharacterW[pos]");
        v.VerifyCond(written == 16U, "FillConsoleOutputCharacterW[written_16]");

        written = 0U;
        v.VerifyBoolTrue(K32::InvokeFillConsoleOutputAttribute(conBuf.Get(), FOREGROUND_GREEN, 16U, COORD{ 0, 0 }, &written),
            "FillConsoleOutputAttribute[pos]");
        v.VerifyCond(written == 16U, "FillConsoleOutputAttribute[written_16]");
    }
    else
    {
        v.VerifyBoolFalse(K32::InvokeFillConsoleOutputCharacterA(nullptr, 'A', 4U, COORD{ 0, 0 }, &written),
            "FillConsoleOutputCharacterA[null]");
        v.VerifyBoolFalse(K32::InvokeFillConsoleOutputCharacterW(nullptr, L'W', 4U, COORD{ 0, 0 }, &written),
            "FillConsoleOutputCharacterW[null]");
        v.VerifyBoolFalse(K32::InvokeFillConsoleOutputAttribute(nullptr, FOREGROUND_GREEN, 4U, COORD{ 0, 0 }, &written),
            "FillConsoleOutputAttribute[null]");
    }

    v.VerifyBoolFalse(K32::InvokeFillConsoleOutputCharacterA(INVALID_HANDLE_VALUE, 'X', 4U, COORD{ 0, 0 }, &written),
        "FillConsoleOutputCharacterA[invalid_handle]");
    v.VerifyBoolFalse(K32::InvokeFillConsoleOutputCharacterW(INVALID_HANDLE_VALUE, L'X', 4U, COORD{ 0, 0 }, &written),
        "FillConsoleOutputCharacterW[invalid_handle]");
    v.VerifyBoolFalse(K32::InvokeFillConsoleOutputAttribute(INVALID_HANDLE_VALUE, 7U, 4U, COORD{ 0, 0 }, &written),
        "FillConsoleOutputAttribute[invalid_handle]");

    // 4. GetNumberOfConsoleFonts + GetNumberOfConsoleMouseButtons (2 idempotent calls)
    {
        const auto rFonts = K32::InvokeGetNumberOfConsoleFonts();
        v.VerifyCond(rFonts.has_value() && *rFonts >= 0, "GetNumberOfConsoleFonts[non_neg]");

        std::uint32_t btns1 = 0xFFFFFFFFU;
        std::uint32_t btns2 = 0xEEEEEEEEU;
        const auto rBtn1 = K32::InvokeGetNumberOfConsoleMouseButtons(&btns1);
        const auto rBtn2 = K32::InvokeGetNumberOfConsoleMouseButtons(&btns2);
        v.VerifyCond(rBtn1.has_value() && rBtn2.has_value() && *rBtn1 == *rBtn2,
            "GetNumberOfConsoleMouseButtons[consistent]");
        if (rBtn1.has_value() && *rBtn1 != 0)
        {
            v.VerifyCond(btns1 == btns2 && btns1 <= 64U, "GetNumberOfConsoleMouseButtons[val]");
        }
    }

    // 5. GenerateConsoleCtrlEvent with guaranteed-invalid process group ID (never signals parent)
    {
        static_cast<void>(::SetConsoleCtrlHandler(&W4SafeCtrlHandler, TRUE));
        ::SetLastError(ERROR_SUCCESS);
        v.VerifyBoolFalse(K32::InvokeGenerateConsoleCtrlEvent(CTRL_BREAK_EVENT, 0xFFFFFFFEU),
            "GenerateConsoleCtrlEvent[invalid_group]");
        v.VerifyCond(::GetLastError() != ERROR_SUCCESS, "GenerateConsoleCtrlEvent[invalid_group_gle]");
        static_cast<void>(::SetConsoleCtrlHandler(&W4SafeCtrlHandler, FALSE));
    }

    // 6. CmdBatNotification (start + end pair; void-returning ABI on Windows 10/11)
    {
        { const auto r1 = K32::InvokeCmdBatNotification(1); v.VerifyCond(r1.has_value() && *r1 >= 0, "CmdBatNotification[start]"); }
        { const auto r0 = K32::InvokeCmdBatNotification(0); v.VerifyCond(r0.has_value() && *r0 >= 0, "CmdBatNotification[end]"); }
    }

    conBuf.Reset();
    ::CbNt::Testing::ExpectBoolTrue(K32::InvokeFreeConsole(), "FreeConsole");
    return v.ExitCode();
}

int ChildProcGlobalApis()
{
    ChildOutcomeTracker v;

    Fix::ScopedTempDir tmpDir(L"w4_k32_p1_pg");
    v.VerifyCond(tmpDir.Valid(), "ScopedTempDir[proc_global]");
    if (!tmpDir.Valid())
    {
        return v.ExitCode();
    }

    // 1. AddDllDirectory + RemoveDllDirectory (positive + negative relative path)
    {
        const auto rCookie = K32::InvokeAddDllDirectory(tmpDir.Path().c_str());
        v.VerifyNonNull(rCookie, "AddDllDirectory[valid_abs]");
        if (rCookie.has_value() && *rCookie != nullptr)
        {
            ScopedDllDirCookie guard(*rCookie);
            v.VerifyBoolTrue(K32::InvokeRemoveDllDirectory(guard.Release()), "RemoveDllDirectory[valid]");
        }
        v.VerifyNull(K32::InvokeAddDllDirectory(L"relative\\not_absolute"), "AddDllDirectory[relative_fail]");
    }

    // 2. AddSecureMemoryCacheCallback + RemoveSecureMemoryCacheCallback
    //    (Never register nullptr: Win11 registers NULL into RtlpSecMemListHead and CFG-failfasts 0xC0000409 on FreeLibrary!)
    {
        void* const cbPtr1 = std::bit_cast<void*>(&W4SecureMemCacheCb);
        const auto rAdd1 = K32::InvokeAddSecureMemoryCacheCallback(cbPtr1);
        v.VerifyBoolTrue(rAdd1, "AddSecureMemoryCacheCallback[valid_1]");
        if (rAdd1.has_value() && *rAdd1 != 0)
        {
            v.VerifyBoolTrue(K32::InvokeRemoveSecureMemoryCacheCallback(cbPtr1),
                "RemoveSecureMemoryCacheCallback[valid_1]");
        }

        void* const cbPtr2 = std::bit_cast<void*>(&W4SecureMemCacheCb2);
        const auto rAdd2 = K32::InvokeAddSecureMemoryCacheCallback(cbPtr2);
        v.VerifyBoolTrue(rAdd2, "AddSecureMemoryCacheCallback[valid_2]");
        if (rAdd2.has_value() && *rAdd2 != 0)
        {
            v.VerifyBoolTrue(K32::InvokeRemoveSecureMemoryCacheCallback(cbPtr2),
                "RemoveSecureMemoryCacheCallback[valid_2]");
            v.VerifyBoolFalse(K32::InvokeRemoveSecureMemoryCacheCallback(cbPtr2),
                "RemoveSecureMemoryCacheCallback[already_removed]");
        }
    }

    // 3. AddVectoredExceptionHandler + AddVectoredContinueHandler + RaiseException (CET-safe SEH catch)
    {
        g_w4VehHits.store(0U, std::memory_order_relaxed);
        g_w4VchHits.store(0U, std::memory_order_relaxed);
        const auto rVeh = K32::InvokeAddVectoredExceptionHandler(1U, std::bit_cast<void*>(&W4SafeVehHandler));
        v.VerifyNonNull(rVeh, "AddVectoredExceptionHandler[install]");
        const auto rVch = K32::InvokeAddVectoredContinueHandler(1U, std::bit_cast<void*>(&W4SafeVchHandler));
        v.VerifyNonNull(rVch, "AddVectoredContinueHandler[install]");

        bool excResolved = false;
        std::uint32_t caughtCode = 0U;
        g_w4VehArmed.store(true, std::memory_order_release);
        const bool caught = TryRaiseCustomExceptionSeh(kW4CustomExcCode, 0xCAFEU, &excResolved, &caughtCode);
        g_w4VehArmed.store(false, std::memory_order_release);

        if (rVch.has_value() && *rVch != nullptr)
        {
            v.VerifyCond(::RemoveVectoredContinueHandler(*rVch) != 0U, "RemoveVectoredContinueHandler[cleanup]");
        }
        if (rVeh.has_value() && *rVeh != nullptr)
        {
            v.VerifyCond(::RemoveVectoredExceptionHandler(*rVeh) != 0U, "RemoveVectoredExceptionHandler[cleanup]");
        }

        v.VerifyCond(caught && excResolved && caughtCode == kW4CustomExcCode, "RaiseException[caught_custom]");
        v.VerifyCond(g_w4VehHits.load(std::memory_order_acquire) == 1U, "RaiseException[veh_observed_once]");
    }

    // 4. DefineDosDeviceA / DefineDosDeviceW (RAII immediate removal + QueryDosDevice verification + negative)
    {
        const std::string devA = UniqueTagA("CBNT_W4_DOSA");
        const std::string tgtA = WideToAnsi(tmpDir.Path());
        v.VerifyCond(!tgtA.empty(), "WideToAnsi[dos_target]");
        if (!tgtA.empty())
        {
            ScopedDosDeviceA guardA(devA, tgtA);
            const auto rDefA = K32::InvokeDefineDosDeviceA(0U, devA.c_str(), tgtA.c_str());
            v.VerifyBoolTrue(rDefA, "DefineDosDeviceA[create]");
            if (rDefA.has_value() && *rDefA != 0)
            {
                guardA.Arm();
                std::array<char, 512> qBuf{};
                v.VerifyCond(::QueryDosDeviceA(devA.c_str(), qBuf.data(), static_cast<DWORD>(qBuf.size())) > 0U,
                    "QueryDosDeviceA[exists]");
                guardA.Remove();
            }
            v.VerifyBoolFalse(K32::InvokeDefineDosDeviceA(0xFFFFFFFFU, devA.c_str(), tgtA.c_str()),
                "DefineDosDeviceA[bad_flags]");
        }

        const std::wstring devW = UniqueTagW(L"CBNT_W4_DOSW");
        ScopedDosDeviceW guardW(devW, tmpDir.Path());
        const auto rDefW = K32::InvokeDefineDosDeviceW(0U, devW.c_str(), tmpDir.Path().c_str());
        v.VerifyBoolTrue(rDefW, "DefineDosDeviceW[create]");
        if (rDefW.has_value() && *rDefW != 0)
        {
            guardW.Arm();
            std::array<wchar_t, 512> qBuf{};
            v.VerifyCond(::QueryDosDeviceW(devW.c_str(), qBuf.data(), static_cast<DWORD>(qBuf.size())) > 0U,
                "QueryDosDeviceW[exists]");
            guardW.Remove();
        }
        v.VerifyBoolFalse(K32::InvokeDefineDosDeviceW(0xFFFFFFFFU, devW.c_str(), tmpDir.Path().c_str()),
            "DefineDosDeviceW[bad_flags]");
    }

    // 5. DisableThreadLibraryCalls (2 modes: live DLL + nullptr negative)
    {
        ScopedK32Module mod(::LoadLibraryExW(L"version.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32));
        v.VerifyCond(mod.Get() != nullptr, "LoadLibraryExW[version_for_dtlc]");
        if (mod.Get() != nullptr)
        {
            v.VerifyBoolTrue(K32::InvokeDisableThreadLibraryCalls(mod.Get()),
                "DisableThreadLibraryCalls[version_dll]");
        }
        v.VerifyBoolFalse(K32::InvokeDisableThreadLibraryCalls(nullptr),
            "DisableThreadLibraryCalls[null]");
    }

    // 6. EnableProcessOptionalXStateFeatures (invalid mask rejected cleanly, handles ExportNotFound)
    {
        const auto rXst = K32::InvokeEnableProcessOptionalXStateFeatures(0ULL);
        if (rXst.has_value())
        {
            v.VerifyCond(*rXst == 0 || *rXst == 1, "EnableProcessOptionalXStateFeatures[bool_flag]");
        }
        else
        {
            v.VerifyCond(rXst.error().code == LoadErrorCode::ExportNotFound,
                "EnableProcessOptionalXStateFeatures[export_not_found]");
        }
    }

    // 7. PackageVirtualizationContext APIs:
    //    daxexec.dll calls WIL _FailFast_Hr(E_INVALIDARG) (0xC0000409) on null/invalid handles or cookies,
    //    so create a real unvirtualized context via CreatePackageVirtualizationContext(nullptr, &ctx),
    //    activate it, observe the active handle via GetCurrentPackageVirtualizationContext (releasing the
    //    duplicated handle it returns), deactivate with the live cookie, and release the created handle via RAII.
    {
        struct ScopedPkgVirtCtx final
        {
            HANDLE handle = nullptr;
            ~ScopedPkgVirtCtx() noexcept
            {
                if (handle != nullptr)
                {
                    static_cast<void>(K32::InvokeReleasePackageVirtualizationContext(handle));
                }
            }
        };

        const auto rCurBefore = K32::InvokeGetCurrentPackageVirtualizationContext();
        if (rCurBefore.has_value())
        {
            v.VerifyCond(*rCurBefore == nullptr, "GetCurrentPackageVirtualizationContext[unpackaged_zero]");
            if (*rCurBefore != nullptr)
            {
                static_cast<void>(K32::InvokeReleasePackageVirtualizationContext(*rCurBefore));
            }

            ScopedPkgVirtCtx ctxGuard{};
            const auto rCreate = K32::InvokeCreatePackageVirtualizationContext(nullptr, &ctxGuard.handle);
            v.VerifyCond(rCreate.has_value() && *rCreate == 0 && ctxGuard.handle != nullptr,
                "CreatePackageVirtualizationContext[unvirtualized_ok]");

            if (rCreate.has_value() && *rCreate == 0 && ctxGuard.handle != nullptr)
            {
                std::uintptr_t pkgCookie = 0U;
                const auto rAct = K32::InvokeActivatePackageVirtualizationContext(
                    ctxGuard.handle, &pkgCookie);
                v.VerifyCond(rAct.has_value() && *rAct == 0 && pkgCookie != 0U,
                    "ActivatePackageVirtualizationContext[valid_ctx_ok]");

                if (rAct.has_value() && *rAct == 0 && pkgCookie != 0U)
                {
                    const auto rCurActive = K32::InvokeGetCurrentPackageVirtualizationContext();
                    v.VerifyCond(rCurActive.has_value() && *rCurActive != nullptr,
                        "GetCurrentPackageVirtualizationContext[active_nonzero]");
                    if (rCurActive.has_value() && *rCurActive != nullptr)
                    {
                        static_cast<void>(K32::InvokeReleasePackageVirtualizationContext(*rCurActive));
                    }

                    const auto rDeact = K32::InvokeDeactivatePackageVirtualizationContext(pkgCookie);
                    v.VerifyVoid(rDeact, "DeactivatePackageVirtualizationContext[valid_cookie_ok]");

                    const auto rCurAfter = K32::InvokeGetCurrentPackageVirtualizationContext();
                    v.VerifyCond(rCurAfter.has_value() && *rCurAfter == nullptr,
                        "GetCurrentPackageVirtualizationContext[restored_zero]");
                    if (rCurAfter.has_value() && *rCurAfter != nullptr)
                    {
                        static_cast<void>(K32::InvokeReleasePackageVirtualizationContext(*rCurAfter));
                    }
                }
            }
        }
        else
        {
            v.VerifyCond(rCurBefore.error().code == LoadErrorCode::ExportNotFound,
                "GetCurrentPackageVirtualizationContext[export_not_found]");
        }
    }

    // 8. LogUnexpectedCodepath (ntdll!RtlLogUnexpectedCodepath reads 3 DWORDs from the pointer argument)
    {
        alignas(8) std::array<std::uint32_t, 8> codepathInfo{ 0x57344B33U, 1U, 1U, 0U, 0U, 0U, 0U, 0U };
        const HDC infoPtr = std::bit_cast<HDC>(static_cast<void*>(codepathInfo.data()));
        const auto rLog = K32::InvokeLogUnexpectedCodepath(infoPtr);
        if (rLog.has_value())
        {
            v.VerifyVoid(rLog, "LogUnexpectedCodepath[valid_info]");
        }
        else
        {
            v.VerifyCond(rLog.error().code == LoadErrorCode::ExportNotFound,
                "LogUnexpectedCodepath[export_not_found]");
        }
    }

    // 9. DelayLoadFailureHook (guarded by POD-only SEH for ERROR_DELAY_LOAD_FAILED 0x505 / VcppException 0xC06D007E/7F)
    {
        void* dlPtr = nullptr;
        bool dlResolved = false;
        std::uint32_t dlExc = 0U;
        const bool ok = TryDelayLoadFailureHookSeh(
            "cbnt_nonexistent_w4_delay.dll", "CbNtMissingProc", &dlPtr, &dlResolved, &dlExc);
        v.VerifyCond(ok && dlResolved, "DelayLoadFailureHook[resolved_or_delayload_exc]");
        if (dlExc != 0U)
        {
            v.VerifyCond(
                dlExc == 0x00000505U || dlExc == 0xC06D007EU || dlExc == 0xC06D007FU,
                "DelayLoadFailureHook[expected_exception_code]");
        }
    }

    return v.ExitCode();
}

int ChildProcessApis()
{
    ChildOutcomeTracker v;

    Fix::ScopedTempDir tmpDir(L"w4_k32_p1_proc");
    v.VerifyCond(tmpDir.Valid(), "ScopedTempDir[proc_apis]");
    if (!tmpDir.Valid())
    {
        return v.ExitCode();
    }

    const std::wstring missingW = tmpDir.ChildPath(L"cbnt_no_such_proc_w4.exe");
    const std::string missingA = WideToAnsi(missingW);
    v.VerifyCond(!missingA.empty(), "WideToAnsi[missing_exe]");

    // 1. CreateProcessW positive (CREATE_SUSPENDED dummy child + DebugBreakProcess + immediate terminate)
    {
        const std::wstring selfExe = CurrentExePathW();
        v.VerifyCond(!selfExe.empty(), "CurrentExePathW");
        if (!selfExe.empty())
        {
            std::wstring cmdLine = L"\"" + selfExe + L"\" --child-exec=w4_k32_p1_noop";
            STARTUPINFOW si{};
            si.cb = sizeof(si);
            PROCESS_INFORMATION pi{};
            const auto rCp = K32::InvokeCreateProcessW(
                selfExe.c_str(),
                cmdLine.data(),
                nullptr,
                nullptr,
                FALSE,
                CREATE_SUSPENDED | CREATE_NO_WINDOW,
                nullptr,
                tmpDir.Path().c_str(),
                &si,
                &pi);
            v.VerifyBoolTrue(rCp, "CreateProcessW[suspended_self]");
            if (rCp.has_value() && *rCp != 0)
            {
                Fix::ScopedWinHandle hProc(pi.hProcess);
                Fix::ScopedWinHandle hThread(pi.hThread);
                v.VerifyCond(pi.dwProcessId != 0U && hProc.Valid() && hThread.Valid(),
                    "CreateProcessW[pi_valid]");

                // DebugBreakProcess positive on live suspended child, then immediate terminate
                v.VerifyBoolTrue(K32::InvokeDebugBreakProcess(hProc.Get()),
                    "DebugBreakProcess[suspended_child]");

                static_cast<void>(::TerminateProcess(hProc.Get(), 0U));
                static_cast<void>(::WaitForSingleObject(hProc.Get(), 5000U));
            }
        }
    }

    // 2. DebugBreakProcess negative (null handle)
    {
        ::SetLastError(ERROR_SUCCESS);
        v.VerifyBoolFalse(K32::InvokeDebugBreakProcess(nullptr), "DebugBreakProcess[null]");
        v.VerifyCond(::GetLastError() == ERROR_INVALID_HANDLE, "DebugBreakProcess[null_gle]");
    }

    // 3. CreateProcessA / CreateProcessAsUserA / CreateProcessAsUserW / CreateProcessInternalA / W (missing exe)
    {
        STARTUPINFOA siA{};
        siA.cb = sizeof(siA);
        STARTUPINFOW siW{};
        siW.cb = sizeof(siW);
        PROCESS_INFORMATION pi{};

        ::SetLastError(ERROR_SUCCESS);
        v.VerifyBoolFalse(K32::InvokeCreateProcessA(
            missingA.c_str(), nullptr, nullptr, nullptr, FALSE, 0U, nullptr, nullptr, &siA, &pi),
            "CreateProcessA[missing]");
        v.VerifyCond(::GetLastError() == ERROR_FILE_NOT_FOUND || ::GetLastError() == ERROR_PATH_NOT_FOUND,
            "CreateProcessA[missing_gle]");

        ::SetLastError(ERROR_SUCCESS);
        v.VerifyBoolFalse(K32::InvokeCreateProcessAsUserA(
            nullptr, missingA.c_str(), nullptr, nullptr, nullptr, FALSE, 0U, nullptr, nullptr, &siA, &pi),
            "CreateProcessAsUserA[missing]");
        v.VerifyCond(::GetLastError() != ERROR_SUCCESS, "CreateProcessAsUserA[missing_gle]");

        ::SetLastError(ERROR_SUCCESS);
        v.VerifyBoolFalse(K32::InvokeCreateProcessAsUserW(
            nullptr, missingW.c_str(), nullptr, nullptr, nullptr, FALSE, 0U, nullptr, nullptr, &siW, &pi),
            "CreateProcessAsUserW[missing]");
        v.VerifyCond(::GetLastError() != ERROR_SUCCESS, "CreateProcessAsUserW[missing_gle]");

        void* newTokA = nullptr;
        ::SetLastError(ERROR_SUCCESS);
        v.VerifyBoolFalse(K32::InvokeCreateProcessInternalA(
            nullptr, missingA.c_str(), nullptr, nullptr, nullptr, FALSE, 0U, nullptr, nullptr, &siA, &pi, &newTokA),
            "CreateProcessInternalA[missing]");
        v.VerifyCond(::GetLastError() != ERROR_SUCCESS, "CreateProcessInternalA[missing_gle]");

        void* newTokW = nullptr;
        ::SetLastError(ERROR_SUCCESS);
        v.VerifyBoolFalse(K32::InvokeCreateProcessInternalW(
            nullptr, missingW.c_str(), nullptr, nullptr, nullptr, FALSE, 0U, nullptr, nullptr, &siW, &pi, &newTokW),
            "CreateProcessInternalW[missing]");
        v.VerifyCond(::GetLastError() != ERROR_SUCCESS, "CreateProcessInternalW[missing_gle]");
    }

    // 4. LoadModule (legacy Win16 compat entry point against nonexistent image -> ERROR_FILE_NOT_FOUND == 2)
    {
        const char emptyCmd[2] = { 0, '\r' };
        const std::uint16_t showCmd[2] = { 2U, SW_HIDE };
        LocalLoadParms32 parms{};
        parms.envAddress = nullptr;
        parms.cmdLine = emptyCmd;
        parms.cmdShow = std::bit_cast<const char*>(&showCmd[0]);
        parms.reserved = 0U;
        const auto rLm = K32::InvokeLoadModule(missingA.c_str(), &parms);
        v.VerifyCond(rLm.has_value() && *rLm < 32U, "LoadModule[missing_err_lt_32]");
    }

    // 5. BaseThreadInitThunk (live worker thread invoking BaseThreadInitThunk -> InnerProc -> RtlExitUserThread)
    {
        std::atomic<std::uint32_t> ran{ 0U };
        std::uint32_t tid = 0U;
        const auto rThr = K32::InvokeCreateThread(
            nullptr,
            0U,
            std::bit_cast<void*>(&W4BaseThreadInitLauncherProc),
            &ran,
            0U,
            &tid);
        v.VerifyNonNull(rThr, "CreateThread[for_BaseThreadInitThunk]");
        if (rThr.has_value() && *rThr != nullptr)
        {
            Fix::ScopedWinHandle hThr(*rThr);
            v.VerifyCond(::WaitForSingleObject(hThr.Get(), 5000U) == WAIT_OBJECT_0,
                "BaseThreadInitThunk[thread_joined]");
            DWORD exitCode = 0U;
            v.VerifyCond(::GetExitCodeThread(hThr.Get(), &exitCode) != 0 && exitCode == 0x5A5AU,
                "BaseThreadInitThunk[exit_code_0x5A5A]");
            v.VerifyCond(ran.load(std::memory_order_acquire) == 1U, "BaseThreadInitThunk[inner_ran]");
        }
    }

    return v.ExitCode();
}

int ChildBasepInternals()
{
    ChildOutcomeTracker v;

    // 1. BaseCleanupAppcompatCacheSupport (null shim handle under restricted token)
    {
        Fix::ScopedRestrictedThreadToken restr;
        static_cast<void>(restr.Active());
        const auto rClean = K32::InvokeBaseCleanupAppcompatCacheSupport(0U);
        if (rClean.has_value())
        {
            v.VerifyCond(*rClean <= 1U || static_cast<std::int32_t>(*rClean) <= 0,
                "BaseCleanupAppcompatCacheSupport[null]");
        }
        else
        {
            v.VerifyCond(rClean.error().code == LoadErrorCode::ExportNotFound,
                "BaseCleanupAppcompatCacheSupport[export_not_found]");
        }
    }

    // 2. BaseDestroyVDMEnvironment (valid zeroed ANSI_STRING + UNICODE_STRING -> zero frees, returns TRUE)
    {
        LocalAnsiString ansi{};
        LocalUnicodeString uni{};
        const auto rVdm = K32::InvokeBaseDestroyVDMEnvironment(&ansi, PtrBits(&uni));
        v.VerifyBoolTrue(rVdm, "BaseDestroyVDMEnvironment[empty_strings]");
    }

    // 3. BaseFormatObjectAttributes (unnamed null SA + unnamed inherit SA)
    {
        alignas(8) std::array<std::uint8_t, 64> oaBuf1{};
        void* outOa1 = std::bit_cast<void*>(std::uintptr_t{ 0x1U });
        v.VerifyNtOk(K32::InvokeBaseFormatObjectAttributes(PtrBits(oaBuf1.data()), nullptr, nullptr, &outOa1),
            "BaseFormatObjectAttributes[null_sa_null_name]");
        v.VerifyCond(outOa1 == nullptr, "BaseFormatObjectAttributes[outOa1_null]");

        alignas(8) std::array<std::uint8_t, 64> oaBuf2{};
        SECURITY_ATTRIBUTES sa{};
        sa.nLength = sizeof(sa);
        sa.lpSecurityDescriptor = nullptr;
        sa.bInheritHandle = TRUE;
        void* outOa2 = nullptr;
        v.VerifyNtOk(K32::InvokeBaseFormatObjectAttributes(PtrBits(oaBuf2.data()), &sa, nullptr, &outOa2),
            "BaseFormatObjectAttributes[inherit_sa]");
        v.VerifyCond(outOa2 == oaBuf2.data(), "BaseFormatObjectAttributes[outOa2_eq_buf]");
    }

    // 4. BaseFreeAppCompatDataForProcessWorker / BasepFreeActivationContextActivationBlock /
    //    BasepFreeActivationTokenInfo / BasepFreeAppCompatData / BasepReleaseAppXContext /
    //    BasepReleasePackagedAppInfo (x2) / BasepReleaseSxsCreateProcessUtilityStruct
    {
        v.VerifyVoid(K32::InvokeBaseFreeAppCompatDataForProcessWorker(nullptr),
            "BaseFreeAppCompatDataForProcessWorker[null]");
        v.VerifyVoid(K32::InvokeBasepFreeActivationContextActivationBlock(nullptr),
            "BasepFreeActivationContextActivationBlock[null]");

        // BasepFreeActivationTokenInfo unconditionally dereferences arg1 as { HANDLE token; void* pkgInfo; }.
        alignas(16) std::array<std::uintptr_t, 4> zeroTokInfo{};
        v.VerifyHrOk(K32::InvokeBasepFreeActivationTokenInfo(PtrBits(zeroTokInfo.data())),
            "BasepFreeActivationTokenInfo[zeroed_struct]");
        v.VerifyCond(zeroTokInfo[0] == 0U && zeroTokInfo[1] == 0U,
            "BasepFreeActivationTokenInfo[remains_zeroed]");

        v.VerifyVoid(K32::InvokeBasepFreeAppCompatData(nullptr, nullptr, nullptr),
            "BasepFreeAppCompatData[nulls]");

        // BasepReleaseAppXContext (-> AppXReleaseAppXContext) unconditionally dereferences arg1:
        // reads child ptr at +0x20/+0x10 (0 -> skipped) and atomically decrements refcount at +0x30/+0x18
        // (0 -> -1 != 1 -> returns immediately without calling HeapFree).
        alignas(16) std::array<std::uint64_t, 32> zeroAppxCtx{};
        v.VerifyVoid(K32::InvokeBasepReleaseAppXContext(zeroAppxCtx.data()),
            "BasepReleaseAppXContext[zeroed_ctx]");

        v.VerifyVoid(K32::InvokeBasepReleasePackagedAppInfo(nullptr),
            "BasepReleasePackagedAppInfo[null_1]");
        v.VerifyVoid(K32::InvokeBasepReleasePackagedAppInfo(nullptr),
            "BasepReleasePackagedAppInfo[null_2]");

        std::array<std::uint64_t, 64> zeroUtil{};
#if defined(_M_X64)
        HANDLE hSxsEv = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (hSxsEv != nullptr) { zeroUtil[10] = static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(hSxsEv)); }
#endif
        v.VerifyNtOk(K32::InvokeBasepReleaseSxsCreateProcessUtilityStruct(zeroUtil.data()),
            "BasepReleaseSxsCreateProcessUtilityStruct[live_handle_close]");
#if defined(_M_X64)
        if (hSxsEv != nullptr)
        {
            DWORD hFlags = 0U;
            v.VerifyCond(::GetHandleInformation(hSxsEv, &hFlags) == 0,
                "BasepReleaseSxsCreateProcessUtilityStruct[handle_closed]");
        }
#endif
    }

    // 5. BaseWriteErrorElevationRequiredEvent
    {
        const auto rEv = K32::InvokeBaseWriteErrorElevationRequiredEvent();
        v.VerifyCond(rEv.has_value() &&
            (*rEv == 0 || *rEv < 0 || static_cast<std::uint32_t>(*rEv) <= 0xFFFFU),
            "BaseWriteErrorElevationRequiredEvent");
    }

    // 6. BasepConstructSxsCreateProcessMessage (trailing-backslash assemblyDir -> immediate STATUS_INVALID_PARAMETER)
    {
        wchar_t emptyW[2] = { L'\0', L'\0' };
        LocalUnicodeString ntPath{ 0U, 2U, emptyW };
        LocalUnicodeString win32Path{ 0U, 2U, emptyW };
        std::uint32_t sxsOutFlags = 0U;
        std::array<std::uint64_t, 128> outMsg{};
        std::array<std::uint64_t, 64> outUtil{};
        ScopedLow4GbPage lowUtilPage;
        const bool pageReady = (sizeof(void*) == 4U) || (lowUtilPage.Get() != nullptr);
        v.VerifyCond(pageReady, "BasepConstructSxsCreateProcessMessage[low_4gb_page]");
        if (pageReady)
        {
            const auto rSxs = InvokeBasepConstructSxsPortable(
                &ntPath,
                &win32Path,
                L"\\",
                &sxsOutFlags,
                outMsg.data(),
                outUtil.data(),
                lowUtilPage.Get());
            v.VerifyCond(rSxs.has_value() && *rSxs == static_cast<std::int32_t>(0xC000000DL),
                "BasepConstructSxsCreateProcessMessage[trailing_backslash_invalid_param]");
            if (rSxs.has_value() && *rSxs >= 0)
            {
                void* const utilPtr = (sizeof(void*) == 8U) ? lowUtilPage.Get() : static_cast<void*>(outUtil.data());
                v.VerifyNtOk(K32::InvokeBasepReleaseSxsCreateProcessUtilityStruct(
                    static_cast<std::uint64_t*>(utilPtr)), "BasepReleaseSxsCreateProcessUtilityStruct[cleanup]");
            }
        }
    }

    // 7. BasepFinishPackageActivation (x2) & BasepFinishPackageActivationForSxS (x2)
    //    (AppInfo RPC wrappers returning Win32/RPC status codes, e.g. RPC_X_NULL_REF_POINTER = 1780)
    {
        std::uint32_t out1 = 0xAAAAAAAAU;
        std::uint32_t out2 = 0x55555555U;
        const auto rFin1 = K32::InvokeBasepFinishPackageActivation(0U, 0U, 0, 0U, 0U, 0U, &out1);
        const auto rFin2 = K32::InvokeBasepFinishPackageActivation(0U, 0U, 1, 0U, 0U, 0U, &out2);
        if (rFin1.has_value())
        {
            v.VerifyWin32Err(rFin1, "BasepFinishPackageActivation[mode0_err]");
            v.VerifyCond(out1 == 0U, "BasepFinishPackageActivation[out1_zeroed]");
        }
        else
        {
            v.VerifyCond(rFin1.error().code == LoadErrorCode::ExportNotFound,
                "BasepFinishPackageActivation[mode0_not_found]");
        }
        if (rFin2.has_value())
        {
            v.VerifyWin32Err(rFin2, "BasepFinishPackageActivation[mode1_err]");
            v.VerifyCond(out2 == 0U, "BasepFinishPackageActivation[out2_zeroed]");
        }
        else
        {
            v.VerifyCond(rFin2.error().code == LoadErrorCode::ExportNotFound,
                "BasepFinishPackageActivation[mode1_not_found]");
        }

        std::uint32_t sxsOut1 = 0x11111111U;
        std::uint32_t sxsOut2 = 0x22222222U;
        const auto rFinSxs1 = K32::InvokeBasepFinishPackageActivationForSxS(0U, 0U, 0U, 0U, 0U, &sxsOut1);
        const auto rFinSxs2 = K32::InvokeBasepFinishPackageActivationForSxS(0U, 0U, 0U, 0U, 0U, &sxsOut2);
        if (rFinSxs1.has_value() && rFinSxs2.has_value())
        {
            v.VerifyWin32Err(rFinSxs1, "BasepFinishPackageActivationForSxS[call1_err]");
            v.VerifyCond(*rFinSxs1 == *rFinSxs2, "BasepFinishPackageActivationForSxS[deterministic]");
            v.VerifyCond(sxsOut1 == 0U && sxsOut2 == 0U, "BasepFinishPackageActivationForSxS[outs_zeroed]");
        }
        else
        {
            v.VerifyCond(!rFinSxs1.has_value() && rFinSxs1.error().code == LoadErrorCode::ExportNotFound,
                "BasepFinishPackageActivationForSxS[export_not_found]");
        }
    }

    // 8. BasepGetPackageActivationTokenForFilePath2 (x2) & BasepGetPackageActivationTokenForSxS2 (x2)
    //    (AppInfo RPC wrappers returning Win32/RPC status codes; zeroed input buffer is safe for both string & struct)
    {
        alignas(16) std::array<std::uint64_t, 32> zeroArg{};

        alignas(16) std::array<std::uintptr_t, 16> tokOut1{};
        alignas(16) std::array<std::uintptr_t, 16> tokOut2{};
        const auto rFp1 = K32::InvokeBasepGetPackageActivationTokenForFilePath2(0U, nullptr, tokOut1.data());
        const auto rFp2 = K32::InvokeBasepGetPackageActivationTokenForFilePath2(PtrBits(zeroArg.data()), nullptr, tokOut2.data());
        if (rFp1.has_value())
        {
            v.VerifyWin32Err(rFp1, "BasepGetPackageActivationTokenForFilePath2[null_err]");
            if (*rFp1 == 0U)
            {
                v.VerifyHrOk(K32::InvokeBasepFreeActivationTokenInfo(PtrBits(tokOut1.data())), "BasepFreeActivationTokenInfo[tok1]");
            }
        }
        else
        {
            v.VerifyCond(rFp1.error().code == LoadErrorCode::ExportNotFound,
                "BasepGetPackageActivationTokenForFilePath2[not_found_1]");
        }
        if (rFp2.has_value())
        {
            v.VerifyCond(*rFp2 <= 0xFFFFU || static_cast<std::int32_t>(*rFp2) < 0,
                "BasepGetPackageActivationTokenForFilePath2[empty_status]");
            if (*rFp2 == 0U)
            {
                v.VerifyHrOk(K32::InvokeBasepFreeActivationTokenInfo(PtrBits(tokOut2.data())), "BasepFreeActivationTokenInfo[tok2]");
            }
        }
        else
        {
            v.VerifyCond(rFp2.error().code == LoadErrorCode::ExportNotFound,
                "BasepGetPackageActivationTokenForFilePath2[not_found_2]");
        }

        alignas(16) std::array<std::uintptr_t, 16> sxsTok1{};
        alignas(16) std::array<std::uintptr_t, 16> sxsTok2{};
        const auto rSxsT1 = K32::InvokeBasepGetPackageActivationTokenForSxS2(0U, 0U, sxsTok1.data());
        const auto rSxsT2 = K32::InvokeBasepGetPackageActivationTokenForSxS2(
            PtrBits(zeroArg.data()), PtrBits(zeroArg.data()), sxsTok2.data());
        if (rSxsT1.has_value())
        {
            v.VerifyWin32Err(rSxsT1, "BasepGetPackageActivationTokenForSxS2[null_err]");
            if (*rSxsT1 == 0U)
            {
                v.VerifyHrOk(K32::InvokeBasepFreeActivationTokenInfo(PtrBits(sxsTok1.data())), "BasepFreeActivationTokenInfo[sxs1]");
            }
        }
        else
        {
            v.VerifyCond(rSxsT1.error().code == LoadErrorCode::ExportNotFound,
                "BasepGetPackageActivationTokenForSxS2[not_found_1]");
        }
        if (rSxsT2.has_value())
        {
            v.VerifyCond(*rSxsT2 <= 0xFFFFU || static_cast<std::int32_t>(*rSxsT2) < 0,
                "BasepGetPackageActivationTokenForSxS2[empty_status]");
            if (*rSxsT2 == 0U)
            {
                v.VerifyHrOk(K32::InvokeBasepFreeActivationTokenInfo(PtrBits(sxsTok2.data())), "BasepFreeActivationTokenInfo[sxs2]");
            }
        }
        else
        {
            v.VerifyCond(rSxsT2.error().code == LoadErrorCode::ExportNotFound,
                "BasepGetPackageActivationTokenForSxS2[not_found_2]");
        }
    }

    // 9. BasepPostSuccessAppXExtension (-> AppXPostSuccessExtension unconditionally dereferences arg2)
    {
        alignas(16) std::array<std::uint64_t, 32> zeroAppxExt{};
        v.VerifyNtOk(K32::InvokeBasepPostSuccessAppXExtension(nullptr, PtrBits(zeroAppxExt.data())),
            "BasepPostSuccessAppXExtension[zeroed_ctx]");
    }

    // 10. BasepProcessInvalidImage (STATUS_INVALID_PARAMETER hits default case -> FALSE, zero allocs)
    {
        wchar_t emptyW[2] = { L'\0', L'\0' };
        wchar_t* outW1 = nullptr;
        wchar_t* outW2 = nullptr;
        wchar_t* outW3 = nullptr;
        std::int32_t outI1 = 0;
        std::int32_t outI2 = 0;
        std::int32_t outI3 = 0;
        std::uint32_t outU1 = 0U;
        std::uint32_t outU2 = 0U;
        std::uint32_t outU3 = 0U;
        std::uint16_t outWrd = 0U;
        std::uint8_t outByt = 0U;
        std::uint64_t outQ = 0ULL;
        std::array<std::uint64_t, 32> apiMsg{};
        LocalUnicodeString uni1{ 0U, 2U, emptyW };
        LocalUnicodeString uni2{ 0U, 2U, emptyW };
        LocalUnicodeString uni3{ 0U, 2U, emptyW };

        const auto rInvImg = K32::InvokeBasepProcessInvalidImage(
            static_cast<std::int32_t>(0xC000000DL) /*STATUS_INVALID_PARAMETER*/,
            nullptr,
            emptyW,
            &outW1,
            &outW2,
            emptyW,
            &outI1,
            &outU1,
            &outWrd,
            &outByt,
            &outW3,
            0U,
            apiMsg.data(),
            &outI2,
            &uni1,
            &uni2,
            &uni3,
            &outU2,
            &outI3,
            &outU3,
            &outQ);
        v.VerifyBoolFalse(rInvImg, "BasepProcessInvalidImage[invalid_param_status]");
    }

    // 11. BasepQueryAppCompat (nullptr PSECTION_IMAGE_INFORMATION + nullptr dosFileName -> FALSE cleanly)
    {
        std::uint16_t w2 = 0U;
        void* p1 = nullptr;
        void* p2 = nullptr;
        std::int32_t i1 = 0;
        std::uint32_t u1 = 0U;
        std::uint32_t u2 = 0U;
        std::uint32_t u3 = 0U;
        std::uint32_t u4 = 0U;
        std::int64_t i64_1 = 0;
        std::int64_t i64_2 = 0;
        const auto rQac = K32::InvokeBasepQueryAppCompat(
            nullptr, 0, 0, 0U, nullptr, nullptr, 0U, 0U,
            &p1, &i1, &p2, &u1, &u2, &i64_1, &u3, &w2, &i64_2, &u4);
        v.VerifyBoolFalse(rQac, "BasepQueryAppCompat[null_inputs]");
        if (p1 != nullptr || p2 != nullptr)
        {
            v.VerifyVoid(K32::InvokeBasepFreeAppCompatData(p1, p2, nullptr), "BasepFreeAppCompatData[cleanup]");
        }
    }

    // 12. BasepSetFileEncryptionCompression (returns BOOL: TRUE on no-op attrs, FALSE on compressed invalid handle)
    {
        LocalObjectAttributes oa1{};
        HANDLE outH1 = nullptr;
        const auto rEnc1 = K32::InvokeBasepSetFileEncryptionCompression(
            nullptr, &outH1, &oa1, 0U, 0U, 0, 0, 0);
        if (outH1 != nullptr && outH1 != INVALID_HANDLE_VALUE)
        {
            static_cast<void>(::CloseHandle(outH1));
        }
        v.VerifyBoolTrue(rEnc1, "BasepSetFileEncryptionCompression[noop_zero_attrs]");

        LocalObjectAttributes oa2{};
        HANDLE outH2 = INVALID_HANDLE_VALUE;
        const auto rEnc2 = K32::InvokeBasepSetFileEncryptionCompression(
            INVALID_HANDLE_VALUE, &outH2, &oa2, 0U, 0U, 0, static_cast<std::int32_t>(FILE_ATTRIBUTE_COMPRESSED), 0);
        if (outH2 != nullptr && outH2 != INVALID_HANDLE_VALUE)
        {
            static_cast<void>(::CloseHandle(outH2));
        }
        v.VerifyBoolFalse(rEnc2, "BasepSetFileEncryptionCompression[compressed_invalid_handle]");
    }

    return v.ExitCode();
}

static const Fix::ChildSpecRegistrar kRegNoop("w4_k32_p1_noop", &ChildNoop);
static const Fix::ChildSpecRegistrar kRegFatalAppExitA("w4_k32_p1_fatal_app_exit_a", &ChildFatalAppExitA);
static const Fix::ChildSpecRegistrar kRegFatalAppExitW("w4_k32_p1_fatal_app_exit_w", &ChildFatalAppExitW);
static const Fix::ChildSpecRegistrar kRegFatalExit("w4_k32_p1_fatal_exit", &ChildFatalExit);
static const Fix::ChildSpecRegistrar kRegRaiseFailFast("w4_k32_p1_failfast", &ChildRaiseFailFast);
static const Fix::ChildSpecRegistrar kRegCtrlRoutine("w4_k32_p1_ctrl_routine", &ChildCtrlRoutine);
static const Fix::ChildSpecRegistrar kRegConsoleApis("w4_k32_p1_console", &ChildConsoleApis);
static const Fix::ChildSpecRegistrar kRegProcGlobalApis("w4_k32_p1_proc_global", &ChildProcGlobalApis);
static const Fix::ChildSpecRegistrar kRegProcessApis("w4_k32_p1_process_apis", &ChildProcessApis);
static const Fix::ChildSpecRegistrar kRegBasepInternals("w4_k32_p1_basep_internals", &ChildBasepInternals);

} // namespace

// ============================================================================
// 1. Synchronization: SRWLocks, Critical Sections, InitOnce, InterlockedSList
// ============================================================================
TEST(Func_Wave4_Kernel32_Part1, SynchronizationLocksInitOnceAndSList)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // A. InitializeSRWLock + AcquireSRWLockExclusive (+ ReleaseSRWLockExclusive)
        SRWLOCK srw1{};
        srw1.Ptr = std::bit_cast<void*>(std::uintptr_t{ 0x10U });
        ExpectVoidOk(K32::InvokeInitializeSRWLock(&srw1), "InitializeSRWLock[1]");
        EXPECT_EQ(srw1.Ptr, nullptr);

        ExpectVoidOk(K32::InvokeAcquireSRWLockExclusive(&srw1), "AcquireSRWLockExclusive[1]");
        EXPECT_NE(srw1.Ptr, nullptr);
        EXPECT_EQ(::TryAcquireSRWLockExclusive(&srw1), 0);
        ExpectVoidOk(K32::InvokeReleaseSRWLockExclusive(&srw1), "ReleaseSRWLockExclusive[1]");
        EXPECT_EQ(srw1.Ptr, nullptr);

        SRWLOCK srw2{};
        ExpectVoidOk(K32::InvokeInitializeSRWLock(&srw2), "InitializeSRWLock[2]");
        ExpectVoidOk(K32::InvokeAcquireSRWLockExclusive(&srw2), "AcquireSRWLockExclusive[2]");
        EXPECT_NE(srw2.Ptr, nullptr);
        ExpectVoidOk(K32::InvokeReleaseSRWLockExclusive(&srw2), "ReleaseSRWLockExclusive[2]");
        EXPECT_EQ(srw2.Ptr, nullptr);

        // B. InitializeCriticalSection / InitializeCriticalSectionEx / DeleteCriticalSection
        CRITICAL_SECTION cs1{};
        CbNt::Testing::ExpectVoidOk(K32::InvokeInitializeCriticalSection(&cs1), "InitializeCriticalSection[1]");
        ::EnterCriticalSection(&cs1);
        EXPECT_EQ(cs1.RecursionCount, 1);
        ::LeaveCriticalSection(&cs1);
        CbNt::Testing::ExpectVoidOk(K32::InvokeDeleteCriticalSection(&cs1), "DeleteCriticalSection[1]");

        CRITICAL_SECTION cs2{};
        ExpectBoolTrue(
            K32::InvokeInitializeCriticalSectionEx(&cs2, 2048U, CRITICAL_SECTION_NO_DEBUG_INFO),
            "InitializeCriticalSectionEx[no_debug_info]");
        ::EnterCriticalSection(&cs2);
        EXPECT_EQ(cs2.RecursionCount, 1);
        ::LeaveCriticalSection(&cs2);
        CbNt::Testing::ExpectVoidOk(K32::InvokeDeleteCriticalSection(&cs2), "DeleteCriticalSection[2]");

        CRITICAL_SECTION csBad{};
        ::SetLastError(ERROR_SUCCESS);
        ExpectBoolFalse(
            K32::InvokeInitializeCriticalSectionEx(&csBad, 0U, 0xFFFFFFFFU),
            "InitializeCriticalSectionEx[invalid_flags]");
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_PARAMETER));

        // C. InitOnceInitialize / InitOnceBeginInitialize / InitOnceComplete / InitOnceExecuteOnce
        INIT_ONCE ioSync{};
        ioSync.Ptr = std::bit_cast<void*>(std::uintptr_t{ 0x20U });
        ExpectVoidOk(K32::InvokeInitOnceInitialize(&ioSync), "InitOnceInitialize[sync]");
        EXPECT_EQ(ioSync.Ptr, nullptr);

        std::int32_t pending = 0;
        void* outCtx = nullptr;
        int sentinelVal = 0x1357;
        ExpectBoolTrue(
            K32::InvokeInitOnceBeginInitialize(&ioSync, 0U, &pending, &outCtx),
            "InitOnceBeginInitialize[initial]");
        EXPECT_NE(pending, 0);
        ExpectBoolTrue(
            K32::InvokeInitOnceComplete(&ioSync, 0U, &sentinelVal),
            "InitOnceComplete[publish]");

        pending = 1;
        outCtx = nullptr;
        ExpectBoolTrue(
            K32::InvokeInitOnceBeginInitialize(&ioSync, INIT_ONCE_CHECK_ONLY, &pending, &outCtx),
            "InitOnceBeginInitialize[check_only]");
        EXPECT_EQ(pending, 0);
        EXPECT_EQ(outCtx, &sentinelVal);

        INIT_ONCE ioUninit{};
        ExpectVoidOk(K32::InvokeInitOnceInitialize(&ioUninit), "InitOnceInitialize[neg]");
        ExpectBoolFalse(
            K32::InvokeInitOnceComplete(&ioUninit, 0U, nullptr),
            "InitOnceComplete[not_in_progress]");

        INIT_ONCE ioExec{};
        ExpectVoidOk(K32::InvokeInitOnceInitialize(&ioExec), "InitOnceInitialize[exec]");
        InitOncePayload okPayload{};
        void* execCtx1 = nullptr;
        void* execCtx2 = nullptr;
        ExpectBoolTrue(
            K32::InvokeInitOnceExecuteOnce(&ioExec, std::bit_cast<void*>(&W4InitOnceCb), &okPayload, &execCtx1),
            "InitOnceExecuteOnce[first]");
        EXPECT_EQ(okPayload.calls.load(), 1U);
        EXPECT_EQ(execCtx1, &okPayload.value);
        ExpectBoolTrue(
            K32::InvokeInitOnceExecuteOnce(&ioExec, std::bit_cast<void*>(&W4InitOnceCb), &okPayload, &execCtx2),
            "InitOnceExecuteOnce[second_cached]");
        EXPECT_EQ(okPayload.calls.load(), 1U);
        EXPECT_EQ(execCtx2, &okPayload.value);

        INIT_ONCE ioFail{};
        ExpectVoidOk(K32::InvokeInitOnceInitialize(&ioFail), "InitOnceInitialize[exec_fail]");
        InitOncePayload failPayload{};
        failPayload.shouldSucceed = 0;
        void* failCtx = nullptr;
        ExpectBoolFalse(
            K32::InvokeInitOnceExecuteOnce(&ioFail, std::bit_cast<void*>(&W4InitOnceCb), &failPayload, &failCtx),
            "InitOnceExecuteOnce[cb_returns_false]");
        EXPECT_EQ(failPayload.calls.load(), 1U);

        // D. InterlockedPushListSList (2 live batches + LIFO pop verification)
        alignas(MEMORY_ALLOCATION_ALIGNMENT) SLIST_HEADER slistHead{};
        ::InitializeSListHead(&slistHead);
        alignas(MEMORY_ALLOCATION_ALIGNMENT) SLIST_ENTRY nodes[4]{};
        nodes[0].Next = &nodes[1];
        nodes[1].Next = nullptr;
        ExpectPtrNull(
            K32::InvokeInterlockedPushListSList(&slistHead, &nodes[0], &nodes[1], 2U),
            "InterlockedPushListSList[first_batch]");
        EXPECT_EQ(::QueryDepthSList(&slistHead), 2U);

        nodes[2].Next = &nodes[3];
        nodes[3].Next = nullptr;
        ExpectValEq(
            K32::InvokeInterlockedPushListSList(&slistHead, &nodes[2], &nodes[3], 2U),
            &nodes[0],
            "InterlockedPushListSList[second_batch]");
        EXPECT_EQ(::QueryDepthSList(&slistHead), 4U);

        EXPECT_EQ(::InterlockedPopEntrySList(&slistHead), &nodes[2]);
        EXPECT_EQ(::InterlockedPopEntrySList(&slistHead), &nodes[3]);
        EXPECT_EQ(::InterlockedPopEntrySList(&slistHead), &nodes[0]);
        EXPECT_EQ(::InterlockedPopEntrySList(&slistHead), &nodes[1]);
        EXPECT_EQ(::InterlockedPopEntrySList(&slistHead), nullptr);
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

// ============================================================================
// 2. Sync Objects (Events/Mutexes/Timers/Jobs/IOCP), Atoms, & Pointer Encoding
// ============================================================================
TEST(Func_Wave4_Kernel32_Part1, SyncObjectsEventsMutexesTimersJobsIocpAtomsAndPointers)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // A. CreateEventA / CreateEventExA / CreateEventW
        {
            const std::string evNameA = UniqueTagA("Local\\CbNtW4EvA");
            const auto rEvA = K32::InvokeCreateEventA(nullptr, TRUE, TRUE, evNameA.c_str());
            ASSERT_TRUE(rEvA.has_value());
            Fix::ScopedWinHandle hEvA(*rEvA);
            ASSERT_TRUE(hEvA.Valid());
            EXPECT_EQ(::WaitForSingleObject(hEvA.Get(), 0U), WAIT_OBJECT_0);

            const std::string evExNameA = UniqueTagA("Local\\CbNtW4EvExA");
            const auto rEvExA = K32::InvokeCreateEventExA(
                nullptr, evExNameA.c_str(), CREATE_EVENT_MANUAL_RESET | CREATE_EVENT_INITIAL_SET, EVENT_ALL_ACCESS);
            ASSERT_TRUE(rEvExA.has_value());
            Fix::ScopedWinHandle hEvExA(*rEvExA);
            ASSERT_TRUE(hEvExA.Valid());
            EXPECT_EQ(::WaitForSingleObject(hEvExA.Get(), 0U), WAIT_OBJECT_0);

            ::SetLastError(ERROR_SUCCESS);
            ExpectPtrNull(
                K32::InvokeCreateEventExA(nullptr, nullptr, 0xFFFFFFFFU, EVENT_ALL_ACCESS),
                "CreateEventExA[bad_flags]");
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_PARAMETER));

            const std::wstring evNameW = UniqueTagW(L"Local\\CbNtW4EvW");
            const auto rEvW = K32::InvokeCreateEventW(nullptr, TRUE, FALSE, evNameW.c_str());
            ASSERT_TRUE(rEvW.has_value());
            Fix::ScopedWinHandle hEvW(*rEvW);
            ASSERT_TRUE(hEvW.Valid());
            EXPECT_EQ(::WaitForSingleObject(hEvW.Get(), 0U), static_cast<DWORD>(WAIT_TIMEOUT));
        }

        // B. CreateMutexA / CreateMutexExA / CreateMutexW
        {
            const std::string mtxNameA = UniqueTagA("Local\\CbNtW4MtxA");
            const auto rMtxA = K32::InvokeCreateMutexA(nullptr, TRUE, mtxNameA.c_str());
            ASSERT_TRUE(rMtxA.has_value());
            Fix::ScopedWinHandle hMtxA(*rMtxA);
            ASSERT_TRUE(hMtxA.Valid());
            EXPECT_NE(::ReleaseMutex(hMtxA.Get()), 0);

            const std::string mtxExNameA = UniqueTagA("Local\\CbNtW4MtxExA");
            const auto rMtxExA = K32::InvokeCreateMutexExA(
                nullptr, mtxExNameA.c_str(), CREATE_MUTEX_INITIAL_OWNER, MUTEX_ALL_ACCESS);
            ASSERT_TRUE(rMtxExA.has_value());
            Fix::ScopedWinHandle hMtxExA(*rMtxExA);
            ASSERT_TRUE(hMtxExA.Valid());
            EXPECT_NE(::ReleaseMutex(hMtxExA.Get()), 0);

            ::SetLastError(ERROR_SUCCESS);
            ExpectPtrNull(
                K32::InvokeCreateMutexExA(nullptr, nullptr, 0xFFFFFFFFU, MUTEX_ALL_ACCESS),
                "CreateMutexExA[bad_flags]");
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_PARAMETER));

            const std::wstring mtxNameW = UniqueTagW(L"Local\\CbNtW4MtxW");
            const auto rMtxW = K32::InvokeCreateMutexW(nullptr, FALSE, mtxNameW.c_str());
            ASSERT_TRUE(rMtxW.has_value());
            Fix::ScopedWinHandle hMtxW(*rMtxW);
            ASSERT_TRUE(hMtxW.Valid());
            EXPECT_EQ(::WaitForSingleObject(hMtxW.Get(), 0U), WAIT_OBJECT_0);
            EXPECT_NE(::ReleaseMutex(hMtxW.Get()), 0);
        }

        // C. CreateWaitableTimerA / CreateWaitableTimerW
        {
            const std::string tmNameA = UniqueTagA("Local\\CbNtW4TmA");
            const auto rTmA = K32::InvokeCreateWaitableTimerA(nullptr, TRUE, tmNameA.c_str());
            ASSERT_TRUE(rTmA.has_value());
            Fix::ScopedWinHandle hTmA(*rTmA);
            ASSERT_TRUE(hTmA.Valid());
            EXPECT_EQ(::WaitForSingleObject(hTmA.Get(), 0U), static_cast<DWORD>(WAIT_TIMEOUT));

            const std::wstring tmNameW = UniqueTagW(L"Local\\CbNtW4TmW");
            const auto rTmW = K32::InvokeCreateWaitableTimerW(nullptr, TRUE, tmNameW.c_str());
            ASSERT_TRUE(rTmW.has_value());
            Fix::ScopedWinHandle hTmW(*rTmW);
            ASSERT_TRUE(hTmW.Valid());
            LARGE_INTEGER due{};
            due.QuadPart = -1LL;
            EXPECT_NE(::SetWaitableTimer(hTmW.Get(), &due, 0, nullptr, nullptr, FALSE), 0);
            EXPECT_EQ(::WaitForSingleObject(hTmW.Get(), 2000U), WAIT_OBJECT_0);
        }

        // D. CreateJobObjectA + QueryIoRateControlInformationJobObject
        {
            const std::string jobNameA = UniqueTagA("Local\\CbNtW4JobA");
            const auto rJob = K32::InvokeCreateJobObjectA(nullptr, jobNameA.c_str());
            ASSERT_TRUE(rJob.has_value());
            Fix::ScopedWinHandle hJob(*rJob);
            ASSERT_TRUE(hJob.Valid());

            JOBOBJECT_BASIC_ACCOUNTING_INFORMATION acct{};
            EXPECT_NE(::QueryInformationJobObject(
                hJob.Get(), JobObjectBasicAccountingInformation, &acct, sizeof(acct), nullptr), 0);

            ExpectPtrNull(
                K32::InvokeCreateJobObjectA(nullptr, "Invalid\\Nested\\JobName"),
                "CreateJobObjectA[invalid_backslash_name]");

            // QueryIoRateControlInformationJobObject returns DWORD with BOOL semantics (nonzero=ok, 0=fail + GLE)
            void* infoBlocks = nullptr;
            std::uint32_t blockCount = 0xFFFFFFFFU;
            ::SetLastError(ERROR_SUCCESS);
            const auto rIoRate = K32::InvokeQueryIoRateControlInformationJobObject(
                hJob.Get(), nullptr, &infoBlocks, &blockCount);
            ASSERT_TRUE(rIoRate.has_value());
            if (infoBlocks != nullptr)
            {
                static_cast<void>(K32::InvokeFreeMemoryJobObject(infoBlocks));
                infoBlocks = nullptr;
            }
            EXPECT_TRUE(*rIoRate == 0U || *rIoRate == 1U);
            if (*rIoRate == 0U)
            {
                EXPECT_NE(::GetLastError(), static_cast<DWORD>(ERROR_SUCCESS));
            }

            void* badBlocks = nullptr;
            std::uint32_t badCount = 0U;
            ::SetLastError(ERROR_SUCCESS);
            ExpectBoolFalse(
                K32::InvokeQueryIoRateControlInformationJobObject(BogusKernelHandle(), nullptr, &badBlocks, &badCount),
                "QueryIoRateControlInformationJobObject[invalid_job]");
            EXPECT_NE(::GetLastError(), static_cast<DWORD>(ERROR_SUCCESS));
            if (badBlocks != nullptr)
            {
                static_cast<void>(K32::InvokeFreeMemoryJobObject(badBlocks));
            }
        }

        // E. PostQueuedCompletionStatus + GetQueuedCompletionStatus + GetQueuedCompletionStatusEx (x2)
        {
            Fix::ScopedIoCompletionPort iocp(1U);
            ASSERT_TRUE(iocp.Valid());

            OVERLAPPED ov1{};
            ExpectBoolTrue(
                K32::InvokePostQueuedCompletionStatus(iocp.Get(), 1234U, 0xCAFEU, &ov1),
                "PostQueuedCompletionStatus[1]");

            std::uint32_t xfer = 0U;
            std::uintptr_t key = 0U;
            OVERLAPPED* pOv = nullptr;
            ExpectBoolTrue(
                K32::InvokeGetQueuedCompletionStatus(iocp.Get(), &xfer, &key, &pOv, 2000U),
                "GetQueuedCompletionStatus[pop]");
            EXPECT_EQ(xfer, 1234U);
            EXPECT_EQ(key, 0xCAFEU);
            EXPECT_EQ(pOv, &ov1);

            OVERLAPPED ov2{};
            ExpectBoolTrue(
                K32::InvokePostQueuedCompletionStatus(iocp.Get(), 567U, 0xBEEFU, &ov2),
                "PostQueuedCompletionStatus[2]");

            std::array<OVERLAPPED_ENTRY, 4> entries{};
            std::uint32_t removed = 0U;
            ExpectBoolTrue(
                K32::InvokeGetQueuedCompletionStatusEx(
                    iocp.Get(), entries.data(), static_cast<std::uint32_t>(entries.size()), &removed, 2000U, FALSE),
                "GetQueuedCompletionStatusEx[pop]");
            ASSERT_EQ(removed, 1U);
            EXPECT_EQ(entries[0].dwNumberOfBytesTransferred, 567U);
            EXPECT_EQ(entries[0].lpCompletionKey, 0xBEEFU);
            EXPECT_EQ(entries[0].lpOverlapped, &ov2);

            // Second mode: immediate timeout on empty IOCP
            removed = 99U;
            ::SetLastError(ERROR_SUCCESS);
            ExpectBoolFalse(
                K32::InvokeGetQueuedCompletionStatusEx(
                    iocp.Get(), entries.data(), static_cast<std::uint32_t>(entries.size()), &removed, 0U, FALSE),
                "GetQueuedCompletionStatusEx[timeout]");
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(WAIT_TIMEOUT));

            ExpectBoolFalse(
                K32::InvokePostQueuedCompletionStatus(BogusKernelHandle(), 0U, 0U, nullptr),
                "PostQueuedCompletionStatus[invalid_handle]");
            ExpectBoolFalse(
                K32::InvokeGetQueuedCompletionStatus(BogusKernelHandle(), &xfer, &key, &pOv, 0U),
                "GetQueuedCompletionStatus[invalid_handle]");
        }

        // F. Local & Global Atoms (RAII DeleteAtom / GlobalDeleteAtom -> zero leaks)
        {
            const std::string localName = UniqueTagA("cbnt_w4_la");
            const auto rLa = K32::InvokeAddAtomA(localName.c_str());
            ASSERT_TRUE(rLa.has_value());
            ASSERT_NE(*rLa, 0U);
            ScopedLocalAtom localGuard(*rLa);
            ExpectValEq(K32::InvokeFindAtomA(localName.c_str()), localGuard.Get(), "FindAtomA[hit]");
            ExpectValEq(K32::InvokeFindAtomA("cbnt_w4_no_such_local_atom_99999"), 0U, "FindAtomA[miss]");
            ExpectValEq(K32::InvokeAddAtomA(""), 0U, "AddAtomA[empty_fail]");

            const std::string gNameA = UniqueTagA("cbnt_w4_ga");
            const auto rGa = K32::InvokeGlobalAddAtomA(gNameA.c_str());
            ASSERT_TRUE(rGa.has_value());
            ASSERT_NE(*rGa, 0U);
            ScopedGlobalAtom gGuardA(*rGa);
            ExpectValEq(K32::InvokeGlobalFindAtomA(gNameA.c_str()), gGuardA.Get(), "GlobalFindAtomA[hit]");
            ExpectValEq(K32::InvokeGlobalFindAtomA("cbnt_w4_no_such_global_atom_99999"), 0U, "GlobalFindAtomA[miss]");

            const std::string gExNameA = UniqueTagA("cbnt_w4_gexa");
            const auto rGexA = K32::InvokeGlobalAddAtomExA(gExNameA.c_str(), 0U);
            ASSERT_TRUE(rGexA.has_value());
            ASSERT_NE(*rGexA, 0U);
            ScopedGlobalAtom gGuardExA(*rGexA);
            ExpectValEq(K32::InvokeGlobalFindAtomA(gExNameA.c_str()), gGuardExA.Get(), "GlobalFindAtomA[ex_hit]");
            ExpectValEq(K32::InvokeGlobalAddAtomExA(gExNameA.c_str(), 0xFFFFFFFFU), 0U, "GlobalAddAtomExA[bad_flags]");

            const std::wstring gExNameW = UniqueTagW(L"cbnt_w4_gexw");
            const auto rGexW = K32::InvokeGlobalAddAtomExW(gExNameW.c_str(), 0U);
            ASSERT_TRUE(rGexW.has_value());
            ASSERT_NE(*rGexW, 0U);
            ScopedGlobalAtom gGuardExW(*rGexW);
            ExpectValEq(K32::InvokeGlobalAddAtomExW(gExNameW.c_str(), 0xFFFFFFFFU), 0U, "GlobalAddAtomExW[bad_flags]");
        }

        // G. EncodePointer / DecodePointer / EncodeSystemPointer / DecodeSystemPointer
        {
            int target = 0x4242;
            const auto rEnc = K32::InvokeEncodePointer(&target);
            ASSERT_TRUE(rEnc.has_value());
            EXPECT_NE(*rEnc, &target);
            ExpectValEq(K32::InvokeDecodePointer(*rEnc), &target, "DecodePointer[roundtrip]");

            const auto rEncNull = K32::InvokeEncodePointer(nullptr);
            ASSERT_TRUE(rEncNull.has_value());
            ExpectPtrNull(K32::InvokeDecodePointer(*rEncNull), "DecodePointer[null]");

            const auto rSysEnc = K32::InvokeEncodeSystemPointer(&target);
            ASSERT_TRUE(rSysEnc.has_value());
            EXPECT_NE(*rSysEnc, &target);
            ExpectValEq(K32::InvokeDecodeSystemPointer(*rSysEnc), &target, "DecodeSystemPointer[roundtrip]");

            const auto rSysNull = K32::InvokeEncodeSystemPointer(nullptr);
            ASSERT_TRUE(rSysNull.has_value());
            ExpectPtrNull(K32::InvokeDecodeSystemPointer(*rSysNull), "DecodeSystemPointer[null]");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

// ============================================================================
// 3. Activation Contexts, Global/Local/Heap Memory, Enclaves, & K32 PSAPI
// ============================================================================
TEST(Func_Wave4_Kernel32_Part1, ActivationContextsHeapGlobalLocalMemoryEnclavesAndPsapi)
{
    // A. ActivateActCtx / DeactivateActCtx / ActivateActCtxWorker / DeactivateActCtxWorker
    {
        Fix::ScopedTempDir dir(L"w4_k32_actctx");
        ASSERT_TRUE(dir.Valid());
        constexpr std::string_view kManifest =
            "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\r\n"
            "<assembly xmlns=\"urn:schemas-microsoft-com:asm.v1\" manifestVersion=\"1.0\">\r\n"
            "  <assemblyIdentity type=\"win32\" name=\"CbNt.Wave4.ActCtx\" version=\"1.0.0.0\"/>\r\n"
            "</assembly>\r\n";
        Fix::ScopedTempFile manFile(dir, L"w4_test.manifest", kManifest);
        ASSERT_TRUE(manFile.Valid());

        ACTCTXW act{};
        act.cbSize = sizeof(act);
        act.lpSource = manFile.Path().c_str();
        const auto rCtx = K32::InvokeCreateActCtxW(&act);
        ASSERT_TRUE(rCtx.has_value());
        ScopedActCtx ctxGuard(*rCtx);
        ASSERT_TRUE(ctxGuard.Valid());

        std::uintptr_t cookie1 = 0U;
        ExpectBoolTrue(K32::InvokeActivateActCtx(ctxGuard.Get(), &cookie1), "ActivateActCtx[valid]");
        EXPECT_NE(cookie1, 0U);
        ExpectBoolTrue(K32::InvokeDeactivateActCtx(0U, cookie1), "DeactivateActCtx[valid]");

        std::uintptr_t cookie2 = 0U;
        ExpectBoolTrue(K32::InvokeActivateActCtxWorker(ctxGuard.Get(), &cookie2), "ActivateActCtxWorker[valid]");
        EXPECT_NE(cookie2, 0U);
        ExpectBoolTrue(K32::InvokeDeactivateActCtxWorker(0, cookie2), "DeactivateActCtxWorker[valid]");

        std::uintptr_t badCookie = 0U;
        ExpectBoolFalse(K32::InvokeActivateActCtx(INVALID_HANDLE_VALUE, &badCookie), "ActivateActCtx[invalid]");
        ExpectBoolFalse(K32::InvokeActivateActCtxWorker(INVALID_HANDLE_VALUE, &badCookie), "ActivateActCtxWorker[invalid]");
        ExpectBoolFalse(K32::InvokeDeactivateActCtx(0xFFFFFFFFU, 0U), "DeactivateActCtx[bad_flags]");
        ExpectBoolFalse(K32::InvokeDeactivateActCtxWorker(0x7FFFFFFF, 0U), "DeactivateActCtxWorker[bad_flags]");
    }

    Fix::ScopedHandleLeakGuard handleGuard;
    {

        // B. GlobalAlloc (x2), GlobalLock, GlobalWire (x2), GlobalFree, GlobalCompact, GlobalMemoryStatusEx
        {
            const auto rGm1 = K32::InvokeGlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 256U);
            ASSERT_TRUE(rGm1.has_value());
            ASSERT_NE(*rGm1, nullptr);
            ScopedGlobalMem g1(*rGm1);

            const auto rLock1 = K32::InvokeGlobalLock(g1.Get());
            ASSERT_TRUE(rLock1.has_value());
            ASSERT_NE(*rLock1, nullptr);
            auto* const p1 = static_cast<std::uint8_t*>(*rLock1);
            EXPECT_EQ(p1[0], 0U);
            p1[0] = 0xABU;
            p1[255] = 0xCDU;
            ::SetLastError(ERROR_SUCCESS);
            const auto unlockAfterLock = K32::InvokeGlobalUnlock(g1.Get());
            const DWORD unlockAfterLockError = ::GetLastError();
            ::CbNt::Testing::ExpectBoolFalse(unlockAfterLock, "GlobalUnlock");
            EXPECT_EQ(unlockAfterLockError, static_cast<DWORD>(NO_ERROR));

            const auto rWire1 = K32::InvokeGlobalWire(g1.Get());
            ASSERT_TRUE(rWire1.has_value());
            ASSERT_NE(*rWire1, nullptr);
            EXPECT_EQ(static_cast<const std::uint8_t*>(*rWire1)[0], 0xABU);
            EXPECT_EQ(static_cast<const std::uint8_t*>(*rWire1)[255], 0xCDU);
            ::SetLastError(ERROR_SUCCESS);
            const auto unlockAfterWire = K32::InvokeGlobalUnlock(g1.Get());
            const DWORD unlockAfterWireError = ::GetLastError();
            ::CbNt::Testing::ExpectBoolFalse(unlockAfterWire, "GlobalUnlock");
            EXPECT_EQ(unlockAfterWireError, static_cast<DWORD>(NO_ERROR));

            ExpectPtrNull(K32::InvokeGlobalFree(g1.Release()), "GlobalFree[moveable]");

            const auto rGm2 = K32::InvokeGlobalAlloc(GMEM_FIXED | GMEM_ZEROINIT, 128U);
            ASSERT_TRUE(rGm2.has_value());
            ASSERT_NE(*rGm2, nullptr);
            ScopedGlobalMem g2(*rGm2);
            ExpectValEq(K32::InvokeGlobalWire(g2.Get()), g2.Get(), "GlobalWire[fixed_self_ptr]");
            ExpectPtrNull(K32::InvokeGlobalFree(g2.Release()), "GlobalFree[fixed]");

            ExpectPtrNull(K32::InvokeGlobalLock(nullptr), "GlobalLock[null]");
            ExpectPtrNull(K32::InvokeGlobalFree(nullptr), "GlobalFree[null]");

            ExpectValNe(K32::InvokeGlobalCompact(0U), static_cast<std::size_t>(-1), "GlobalCompact[0]");

            MEMORYSTATUSEX ms{};
            ms.dwLength = sizeof(ms);
            ExpectBoolTrue(K32::InvokeGlobalMemoryStatusEx(&ms), "GlobalMemoryStatusEx[valid]");
            EXPECT_GT(ms.ullTotalPhys, 0ULL);
            EXPECT_GT(ms.ullTotalVirtual, 0ULL);

            MEMORYSTATUSEX msBad{};
            msBad.dwLength = 0U;
            ExpectBoolFalse(K32::InvokeGlobalMemoryStatusEx(&msBad), "GlobalMemoryStatusEx[zero_len]");
        }

        // C. LocalAlloc, LocalLock (x2), LocalShrink, LocalCompact
        {
            const auto rLm1 = K32::InvokeLocalAlloc(LMEM_MOVEABLE | LMEM_ZEROINIT, 128U);
            ASSERT_TRUE(rLm1.has_value());
            ASSERT_NE(*rLm1, nullptr);
            ScopedLocalMem l1(*rLm1);

            const auto rLlock1 = K32::InvokeLocalLock(l1.Get());
            ASSERT_TRUE(rLlock1.has_value());
            ASSERT_NE(*rLlock1, nullptr);
            static_cast<std::uint8_t*>(*rLlock1)[0] = 0x5AU;
            ::SetLastError(ERROR_SUCCESS);
            const auto unlockLocal = K32::InvokeLocalUnlock(l1.Get());
            const DWORD unlockLocalError = ::GetLastError();
            ::CbNt::Testing::ExpectBoolFalse(unlockLocal, "LocalUnlock");
            EXPECT_EQ(unlockLocalError, static_cast<DWORD>(NO_ERROR));

            // LocalShrink delegates to HeapCompact(GetProcessHeap(), 0) and returns largest free block size.
            ExpectValNe(K32::InvokeLocalShrink(l1.Get(), 64U), static_cast<std::size_t>(-1), "LocalShrink[moveable]");

            const auto rLm2 = K32::InvokeLocalAlloc(LMEM_FIXED | LMEM_ZEROINIT, 64U);
            ASSERT_TRUE(rLm2.has_value());
            ASSERT_NE(*rLm2, nullptr);
            ScopedLocalMem l2(*rLm2);
            ExpectValEq(K32::InvokeLocalLock(l2.Get()), l2.Get(), "LocalLock[fixed_self_ptr]");
            ExpectPtrNull(K32::InvokeLocalLock(nullptr), "LocalLock[null]");
            ExpectValNe(K32::InvokeLocalCompact(0U), static_cast<std::size_t>(-1), "LocalCompact[0]");
        }

        // D. HeapCreate (x2), HeapAlloc (x2), HeapLock, HeapUnlock, HeapReAlloc, HeapSize
        {
            const auto rH1 = K32::InvokeHeapCreate(0U, 4096U, 0U);
            ASSERT_TRUE(rH1.has_value());
            ASSERT_NE(*rH1, nullptr);
            ScopedPrivateK32Heap heap1(*rH1);

            ExpectBoolTrue(K32::InvokeHeapLock(heap1.Get()), "HeapLock[private]");
            const auto rBlk1 = K32::InvokeHeapAlloc(heap1.Get(), HEAP_ZERO_MEMORY, 128U);
            ASSERT_TRUE(rBlk1.has_value());
            ASSERT_NE(*rBlk1, nullptr);
            ExpectValEq(K32::InvokeHeapSize(heap1.Get(), 0U, *rBlk1), 128U, "HeapSize[128]");
            std::memset(*rBlk1, 0x3C, 128U);

            const auto rBlk2 = K32::InvokeHeapReAlloc(heap1.Get(), HEAP_ZERO_MEMORY, *rBlk1, 512U);
            ASSERT_TRUE(rBlk2.has_value());
            ASSERT_NE(*rBlk2, nullptr);
            ExpectValEq(K32::InvokeHeapSize(heap1.Get(), 0U, *rBlk2), 512U, "HeapSize[512]");
            const auto* const bytes = static_cast<const std::uint8_t*>(*rBlk2);
            EXPECT_EQ(bytes[0], 0x3CU);
            EXPECT_EQ(bytes[127], 0x3CU);
            EXPECT_EQ(bytes[128], 0x00U);
            ExpectBoolTrue(K32::InvokeHeapFree(heap1.Get(), 0U, *rBlk2), "HeapFree[512]");
            ExpectBoolTrue(K32::InvokeHeapUnlock(heap1.Get()), "HeapUnlock[private]");

            const auto rH2 = K32::InvokeHeapCreate(HEAP_NO_SERIALIZE, 4096U, 65536U);
            ASSERT_TRUE(rH2.has_value());
            ASSERT_NE(*rH2, nullptr);
            ScopedPrivateK32Heap heap2(*rH2);

            const auto rBlk3 = K32::InvokeHeapAlloc(heap2.Get(), HEAP_NO_SERIALIZE | HEAP_ZERO_MEMORY, 256U);
            ASSERT_TRUE(rBlk3.has_value());
            ASSERT_NE(*rBlk3, nullptr);
            ExpectValEq(K32::InvokeHeapSize(heap2.Get(), HEAP_NO_SERIALIZE, *rBlk3), 256U, "HeapSize[256]");
            ExpectBoolTrue(K32::InvokeHeapFree(heap2.Get(), HEAP_NO_SERIALIZE, *rBlk3), "HeapFree[256]");
        }

        // E. CreateEnclave / LoadEnclaveData / InitializeEnclave (invalid enclave params cleanly rejected)
        {
            std::uint32_t encErr = 0U;
            LocalEnclaveCreateInfoVbs vbsInfo{};
            ::SetLastError(ERROR_SUCCESS);
            ExpectPtrNull(
                K32::InvokeCreateEnclave(
                    ::GetCurrentProcess(), nullptr, 0U, 0U, 0U, &vbsInfo, sizeof(vbsInfo), &encErr),
                "CreateEnclave[invalid_type_and_zero_size]");
            EXPECT_NE(::GetLastError(), static_cast<DWORD>(ERROR_SUCCESS));

            std::size_t written = 0U;
            ::SetLastError(ERROR_SUCCESS);
            ExpectBoolFalse(
                K32::InvokeLoadEnclaveData(
                    ::GetCurrentProcess(), nullptr, nullptr, 0U, PAGE_READONLY, nullptr, 0U, &written, &encErr),
                "LoadEnclaveData[null_addr]");
            EXPECT_NE(::GetLastError(), static_cast<DWORD>(ERROR_SUCCESS));

            ::SetLastError(ERROR_SUCCESS);
            ExpectBoolFalse(
                K32::InvokeInitializeEnclave(::GetCurrentProcess(), nullptr, nullptr, 0U, &encErr),
                "InitializeEnclave[null_addr]");
            EXPECT_NE(::GetLastError(), static_cast<DWORD>(ERROR_SUCCESS));
        }

        // F. K32EnumPageFilesA/W, K32EnumProcesses, K32GetMappedFileNameA/W
        {
            std::atomic<std::uint32_t> pfCountA{ 0U };
            ExpectBoolTrue(
                K32::InvokeK32EnumPageFilesA(std::bit_cast<void*>(&W4EnumPageFileCbA), &pfCountA),
                "K32EnumPageFilesA");

            std::atomic<std::uint32_t> pfCountW{ 0U };
            ExpectBoolTrue(
                K32::InvokeK32EnumPageFilesW(std::bit_cast<void*>(&W4EnumPageFileCbW), &pfCountW),
                "K32EnumPageFilesW");
            EXPECT_EQ(pfCountA.load(), pfCountW.load());

            std::vector<std::uint32_t> pids(4096U, 0U);
            std::uint32_t bytesNeeded = 0U;
            ExpectBoolTrue(
                K32::InvokeK32EnumProcesses(
                    pids.data(), static_cast<std::uint32_t>(pids.size() * sizeof(std::uint32_t)), &bytesNeeded),
                "K32EnumProcesses");
            EXPECT_GT(bytesNeeded, 0U);
            const std::uint32_t selfPid = ::GetCurrentProcessId();
            const std::size_t pidCount = bytesNeeded / sizeof(std::uint32_t);
            bool foundSelf = false;
            for (std::size_t i = 0U; i < pidCount && i < pids.size(); ++i)
            {
                if (pids[i] == selfPid)
                {
                    foundSelf = true;
                    break;
                }
            }
            EXPECT_TRUE(foundSelf);

            HMODULE const selfMod = ::GetModuleHandleW(nullptr);
            std::array<char, 512> mapNameA{};
            const auto rMapA = K32::InvokeK32GetMappedFileNameA(
                ::GetCurrentProcess(), selfMod, mapNameA.data(), static_cast<std::uint32_t>(mapNameA.size()));
            ASSERT_TRUE(rMapA.has_value());
            EXPECT_GT(*rMapA, 0U);
            EXPECT_NE(mapNameA[0], '\0');

            std::array<wchar_t, 512> mapNameW{};
            const auto rMapW = K32::InvokeK32GetMappedFileNameW(
                ::GetCurrentProcess(), selfMod, mapNameW.data(), static_cast<std::uint32_t>(mapNameW.size()));
            ASSERT_TRUE(rMapW.has_value());
            EXPECT_GT(*rMapW, 0U);
            EXPECT_NE(mapNameW[0], L'\0');

            ExpectValEq(
                K32::InvokeK32GetMappedFileNameW(
                    BogusKernelHandle(), selfMod, mapNameW.data(), static_cast<std::uint32_t>(mapNameW.size())),
                0U,
                "K32GetMappedFileNameW[invalid_proc]");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

// ============================================================================
// 4. Files, Directories, Links, Copy/Move/Delete, BackupSeek, Locks, FindNext
// ============================================================================
TEST(Func_Wave4_Kernel32_Part1, FileDirectoriesCopyMoveDeleteLinksBackupLocksFindAndCancelIo)
{
    // A first CopyFile2 in a fresh process retains process-wide handles.
    // Initialize that path independently. A second copy and all wrapper calls
    // below must leave the handle count unchanged after their own cleanup.
    {
        Fix::ScopedTempDir warmDir(L"w4_copy_init");
        ASSERT_TRUE(warmDir.Valid());
        Fix::ScopedTempFile input(warmDir, L"input.bin", "copy");
        ASSERT_TRUE(input.Valid());
        const auto destination = warmDir.Path() + L"\\copy.bin";
        ASSERT_EQ(::CopyFile2(input.Path().c_str(), destination.c_str(), nullptr), S_OK);
        ASSERT_NE(::DeleteFileW(destination.c_str()), FALSE);
    }
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        Fix::ScopedTempDir dir(L"w4_k32_files");
        ASSERT_TRUE(dir.Valid());
        const std::string dirA = WideToAnsi(dir.Path());
        ASSERT_FALSE(dirA.empty());

        std::string payload(256U, 'Z');
        for (std::size_t i = 0U; i < payload.size(); ++i)
        {
            payload[i] = static_cast<char>('A' + (i % 26U));
        }
        Fix::ScopedTempFile srcFile(dir, L"src_main.bin", payload);
        ASSERT_TRUE(srcFile.Valid());
        const std::string srcA = srcFile.PathAnsi();

        // A. AreShortNamesEnabled (2 modes: live temp dir handle + INVALID_HANDLE_VALUE)
        {
            Fix::ScopedWinHandle hDir(::CreateFileW(
                dir.Path().c_str(),
                FILE_READ_ATTRIBUTES,
                FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                nullptr,
                OPEN_EXISTING,
                FILE_FLAG_BACKUP_SEMANTICS,
                nullptr));
            ASSERT_TRUE(hDir.Valid());

            std::int32_t shortEnabled = -1;
            const auto rSn1 = K32::InvokeAreShortNamesEnabled(hDir.Get(), &shortEnabled);
            ASSERT_TRUE(rSn1.has_value());
            if (*rSn1 != 0)
            {
                EXPECT_TRUE(shortEnabled == 0 || shortEnabled == 1);
            }
            else
            {
                EXPECT_NE(::GetLastError(), static_cast<DWORD>(ERROR_SUCCESS));
            }

            std::int32_t badShort = -1;
            ::SetLastError(ERROR_SUCCESS);
            ExpectBoolFalse(K32::InvokeAreShortNamesEnabled(INVALID_HANDLE_VALUE, &badShort),
                "AreShortNamesEnabled[invalid_handle]");
            const DWORD shortGle = ::GetLastError();
            EXPECT_TRUE(
                shortGle == static_cast<DWORD>(ERROR_INVALID_HANDLE) ||
                shortGle == static_cast<DWORD>(ERROR_INVALID_PARAMETER))
                << "AreShortNamesEnabled[invalid_handle] gle=" << shortGle;
        }

        // B. BackupSeek (live BackupRead + BackupSeek + RAII BackupRead abort to prevent context leak)
        {
            Fix::ScopedWinHandle hRead = srcFile.OpenRead(FILE_FLAG_BACKUP_SEMANTICS);
            ASSERT_TRUE(hRead.Valid());
            void* backupCtx = nullptr;
            ScopedBackupContext ctxGuard(hRead.Get(), backupCtx);

            std::array<std::uint8_t, 32> chunk{};
            std::uint32_t readBytes = 0U;
            ExpectBoolTrue(
                K32::InvokeBackupRead(
                    hRead.Get(), chunk.data(), static_cast<std::uint32_t>(chunk.size()), &readBytes, 0, 0, &backupCtx),
                "BackupRead[initial]");
            EXPECT_GT(readBytes, 0U);
            EXPECT_NE(backupCtx, nullptr);

            std::uint32_t lowSeeked = 0U;
            std::uint32_t highSeeked = 0U;
            ExpectBoolTrue(
                K32::InvokeBackupSeek(hRead.Get(), 16U, 0U, &lowSeeked, &highSeeked, &backupCtx),
                "BackupSeek[16_bytes]");
            EXPECT_EQ(lowSeeked, 16U);
            EXPECT_EQ(highSeeked, 0U);

            void* nullCtx = nullptr;
            ExpectBoolFalse(
                K32::InvokeBackupSeek(INVALID_HANDLE_VALUE, 8U, 0U, &lowSeeked, &highSeeked, &nullCtx),
                "BackupSeek[invalid_handle]");
        }

        // C. CancelIo, CancelIoEx (live pending overlapped named-pipe read), CancelSynchronousIo (x2)
        {
            Fix::ScopedWinHandle hOv = srcFile.OpenOverlapped();
            ASSERT_TRUE(hOv.Valid());
            ExpectBoolTrue(K32::InvokeCancelIo(hOv.Get()), "CancelIo[valid_handle]");
            ExpectBoolFalse(K32::InvokeCancelIo(INVALID_HANDLE_VALUE), "CancelIo[invalid_handle]");

            Fix::ScopedNamedPipePair pipe(true /*overlapped*/);
            ASSERT_TRUE(pipe.Valid());
            Fix::ScopedSyncEvent ioEv(true, false);
            ASSERT_TRUE(ioEv.Valid());
            OVERLAPPED ov{};
            ov.hEvent = ioEv.Get();
            std::array<std::uint8_t, 32> pipeBuf{};
            DWORD pipeRead = 0U;
            const BOOL rPend = ::ReadFile(
                pipe.Server(), pipeBuf.data(), static_cast<DWORD>(pipeBuf.size()), &pipeRead, &ov);
            if (rPend == 0 && ::GetLastError() == ERROR_IO_PENDING)
            {
                ExpectBoolTrue(K32::InvokeCancelIoEx(pipe.Server(), &ov), "CancelIoEx[pending_pipe_read]");
                DWORD xfer = 0U;
                const BOOL rRes = ::GetOverlappedResult(pipe.Server(), &ov, &xfer, TRUE);
                EXPECT_EQ(rRes, 0);
                EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_OPERATION_ABORTED));
            }
            else
            {
                ExpectBoolFalse(K32::InvokeCancelIoEx(INVALID_HANDLE_VALUE, nullptr), "CancelIoEx[invalid]");
            }

            ::SetLastError(ERROR_SUCCESS);
            ExpectBoolFalse(K32::InvokeCancelSynchronousIo(::GetCurrentThread()), "CancelSynchronousIo[self_idle]");
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_NOT_FOUND));

            ::SetLastError(ERROR_SUCCESS);
            ExpectBoolFalse(K32::InvokeCancelSynchronousIo(BogusKernelHandle()), "CancelSynchronousIo[invalid_handle]");
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_HANDLE));
        }

        // D. CreateDirectoryA/W, CreateDirectoryExA/W
        {
            const std::wstring subW = dir.ChildPath(L"dir_w");
            const std::wstring subExW = dir.ChildPath(L"dir_ex_w");
            const std::string subA = dirA + "\\dir_a";
            const std::string subExA = dirA + "\\dir_ex_a";

            ExpectBoolTrue(K32::InvokeCreateDirectoryA(subA.c_str(), nullptr), "CreateDirectoryA[new]");
            ExpectBoolFalse(K32::InvokeCreateDirectoryA(subA.c_str(), nullptr), "CreateDirectoryA[exists]");

            ExpectBoolTrue(K32::InvokeCreateDirectoryW(subW.c_str(), nullptr), "CreateDirectoryW[new]");
            ExpectBoolFalse(K32::InvokeCreateDirectoryW(subW.c_str(), nullptr), "CreateDirectoryW[exists]");

            ExpectBoolTrue(K32::InvokeCreateDirectoryExA(subA.c_str(), subExA.c_str(), nullptr), "CreateDirectoryExA[new]");
            ExpectBoolTrue(K32::InvokeCreateDirectoryExW(subW.c_str(), subExW.c_str(), nullptr), "CreateDirectoryExW[new]");
            EXPECT_NE(::GetFileAttributesW(subExW.c_str()) & FILE_ATTRIBUTE_DIRECTORY, 0U);
        }

        // E. CopyFile2, CopyFileExA, MoveFileA/W, MoveFileExW, MoveFileWithProgressA/W, DeleteFileA/W, DeleteFile2A/W
        {
            const std::wstring cp2DstW = dir.ChildPath(L"cp2_dst.bin");
            LocalCopyFile2ExtParams ext{};
            ext.dwCopyFlags = COPY_FILE_FAIL_IF_EXISTS;
            ExpectHrOk(K32::InvokeCopyFile2(srcFile.Path().c_str(), cp2DstW.c_str(), &ext), "CopyFile2[new]");
            ExpectHrErr(K32::InvokeCopyFile2(srcFile.Path().c_str(), cp2DstW.c_str(), &ext), "CopyFile2[exists_fail]");

            const std::string cpExDstA = dirA + "\\cpex_dst.bin";
            std::atomic<std::uint32_t> progHits{ 0U };
            std::int32_t cancelFlag = 0;
            ExpectBoolTrue(
                K32::InvokeCopyFileExA(
                    srcA.c_str(), cpExDstA.c_str(), std::bit_cast<void*>(&W4CopyProgressCb), &progHits, &cancelFlag, 0U),
                "CopyFileExA[pos]");
            EXPECT_GE(progHits.load(), 1U);

            const std::string mvA1 = dirA + "\\mv_a1.bin";
            const std::string mvA2 = dirA + "\\mv_a2.bin";
            ExpectBoolTrue(K32::InvokeMoveFileA(cpExDstA.c_str(), mvA1.c_str()), "MoveFileA[pos]");
            std::atomic<std::uint32_t> mvProgA{ 0U };
            ExpectBoolTrue(
                K32::InvokeMoveFileWithProgressA(
                    mvA1.c_str(), mvA2.c_str(), std::bit_cast<void*>(&W4CopyProgressCb), &mvProgA, MOVEFILE_REPLACE_EXISTING),
                "MoveFileWithProgressA[pos]");

            const std::wstring mvW1 = dir.ChildPath(L"mv_w1.bin");
            const std::wstring mvW2 = dir.ChildPath(L"mv_w2.bin");
            const std::wstring mvW3 = dir.ChildPath(L"mv_w3.bin");
            ExpectBoolTrue(K32::InvokeMoveFileW(cp2DstW.c_str(), mvW1.c_str()), "MoveFileW[pos]");
            ExpectBoolTrue(K32::InvokeMoveFileExW(mvW1.c_str(), mvW2.c_str(), MOVEFILE_REPLACE_EXISTING), "MoveFileExW[pos]");
            std::atomic<std::uint32_t> mvProgW{ 0U };
            ExpectBoolTrue(
                K32::InvokeMoveFileWithProgressW(
                    mvW2.c_str(), mvW3.c_str(), std::bit_cast<void*>(&W4CopyProgressCb), &mvProgW, MOVEFILE_REPLACE_EXISTING),
                "MoveFileWithProgressW[pos]");

            ExpectBoolTrue(K32::InvokeDeleteFileA(mvA2.c_str()), "DeleteFileA[pos]");
            ExpectBoolFalse(K32::InvokeDeleteFileA(mvA2.c_str()), "DeleteFileA[missing]");

            ExpectBoolTrue(K32::InvokeDeleteFileW(mvW3.c_str()), "DeleteFileW[pos]");
            ExpectBoolFalse(K32::InvokeDeleteFileW(mvW3.c_str()), "DeleteFileW[missing]");

            // DeleteFile2A / DeleteFile2W (Windows 11 24H2+; clean ExportNotFound fallback on Server 2022)
            {
                Fix::ScopedTempFile df2a(dir, L"del2a.bin", "df2a");
                ASSERT_TRUE(df2a.Valid());
                const std::string df2aPath = df2a.PathAnsi();
                const auto rDel2A = K32::InvokeDeleteFile2A(df2aPath.c_str(), 0U);
                if (rDel2A.has_value())
                {
                    EXPECT_NE(*rDel2A, 0);
                }
                else
                {
                    EXPECT_EQ(rDel2A.error().code, LoadErrorCode::ExportNotFound);
                }

                Fix::ScopedTempFile df2w(dir, L"del2w.bin", "df2w");
                ASSERT_TRUE(df2w.Valid());
                const auto rDel2W = K32::InvokeDeleteFile2W(df2w.Path().c_str(), 0U);
                if (rDel2W.has_value())
                {
                    EXPECT_NE(*rDel2W, 0);
                }
                else
                {
                    EXPECT_EQ(rDel2W.error().code, LoadErrorCode::ExportNotFound);
                }
            }
        }

        // F. CreateHardLinkW + FindNextFileNameW + CreateSymbolicLinkA/W
        {
            const std::wstring hlPath = dir.ChildPath(L"hardlink_src.bin");
            ExpectBoolTrue(K32::InvokeCreateHardLinkW(hlPath.c_str(), srcFile.Path().c_str(), nullptr),
                "CreateHardLinkW[pos]");
            ExpectBoolFalse(
                K32::InvokeCreateHardLinkW(dir.ChildPath(L"hl_bad.bin").c_str(), dir.ChildPath(L"no_such.bin").c_str(), nullptr),
                "CreateHardLinkW[missing_target]");

            // FindNextFileNameW across the 2 hard links to srcFile
            std::array<wchar_t, 512> linkBuf{};
            std::uint32_t linkLen = static_cast<std::uint32_t>(linkBuf.size());
            const auto rFfn = K32::InvokeFindFirstFileNameW(srcFile.Path().c_str(), 0U, &linkLen, linkBuf.data());
            ASSERT_TRUE(rFfn.has_value());
            ScopedFindHandle hFfn(*rFfn);
            ASSERT_TRUE(hFfn.Valid());

            linkLen = static_cast<std::uint32_t>(linkBuf.size());
            ExpectBoolTrue(K32::InvokeFindNextFileNameW(hFfn.Get(), &linkLen, linkBuf.data()),
                "FindNextFileNameW[second_link]");
            linkLen = static_cast<std::uint32_t>(linkBuf.size());
            ExpectBoolFalse(K32::InvokeFindNextFileNameW(hFfn.Get(), &linkLen, linkBuf.data()),
                "FindNextFileNameW[eof]");

            // CreateSymbolicLinkA / CreateSymbolicLinkW (unprivileged flag; accepts ERROR_PRIVILEGE_NOT_HELD)
            constexpr std::uint32_t kSymFlags = 0x2U; // SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE
            const std::string symA = dirA + "\\sym_a.bin";
            ::SetLastError(ERROR_SUCCESS);
            const auto rSymA = K32::InvokeCreateSymbolicLinkA(symA.c_str(), srcA.c_str(), kSymFlags);
            ASSERT_TRUE(rSymA.has_value());
            if (*rSymA != 0U)
            {
                EXPECT_NE(::DeleteFileA(symA.c_str()), 0);
            }
            else
            {
                EXPECT_NE(::GetLastError(), static_cast<DWORD>(ERROR_SUCCESS));
            }
            ExpectValEq(K32::InvokeCreateSymbolicLinkA("", srcA.c_str(), 0U), 0U, "CreateSymbolicLinkA[empty]");

            const std::wstring symW = dir.ChildPath(L"sym_w.bin");
            ::SetLastError(ERROR_SUCCESS);
            const auto rSymW = K32::InvokeCreateSymbolicLinkW(symW.c_str(), srcFile.Path().c_str(), kSymFlags);
            ASSERT_TRUE(rSymW.has_value());
            if (*rSymW != 0U)
            {
                EXPECT_NE(::DeleteFileW(symW.c_str()), 0);
            }
            else
            {
                EXPECT_NE(::GetLastError(), static_cast<DWORD>(ERROR_SUCCESS));
            }
            ExpectValEq(K32::InvokeCreateSymbolicLinkW(L"", srcFile.Path().c_str(), 0U), 0U, "CreateSymbolicLinkW[empty]");
        }

        // G. FindNextFileA/W, FindNextStreamW, FindNextVolumeA/W
        {
            const std::string patA = dirA + "\\*";
            WIN32_FIND_DATAA fda{};
            const auto rFa = K32::InvokeFindFirstFileA(patA.c_str(), &fda);
            ASSERT_TRUE(rFa.has_value());
            ScopedFindHandle hFa(*rFa);
            ASSERT_TRUE(hFa.Valid());
            std::uint32_t cntA = 1U;
            for (;;)
            {
                const auto rNext = K32::InvokeFindNextFileA(hFa.Get(), &fda);
                ASSERT_TRUE(rNext.has_value());
                if (*rNext == 0)
                {
                    break;
                }
                ++cntA;
            }
            EXPECT_GE(cntA, 2U);

            const std::wstring patW = dir.Path() + L"\\*";
            WIN32_FIND_DATAW fdw{};
            const auto rFw = K32::InvokeFindFirstFileW(patW.c_str(), &fdw);
            ASSERT_TRUE(rFw.has_value());
            ScopedFindHandle hFw(*rFw);
            ASSERT_TRUE(hFw.Valid());
            std::uint32_t cntW = 1U;
            for (;;)
            {
                const auto rNext = K32::InvokeFindNextFileW(hFw.Get(), &fdw);
                ASSERT_TRUE(rNext.has_value());
                if (*rNext == 0)
                {
                    break;
                }
                ++cntW;
            }
            EXPECT_GE(cntW, 2U);

            // FindNextStreamW (add ADS on NTFS when supported, enumerate through EOF)
            {
                const std::wstring adsPath = srcFile.Path() + L":cbnt_ads";
                Fix::ScopedWinHandle hAds(::CreateFileW(
                    adsPath.c_str(), GENERIC_WRITE, 0U, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr));
                if (hAds.Valid())
                {
                    DWORD wr = 0U;
                    static_cast<void>(::WriteFile(hAds.Get(), "ads", 3U, &wr, nullptr));
                    hAds.Reset();
                }

                WIN32_FIND_STREAM_DATA fsd{};
                const auto rFs = K32::InvokeFindFirstStreamW(srcFile.Path().c_str(), 0U, &fsd, 0U);
                ASSERT_TRUE(rFs.has_value());
                ScopedFindHandle hFs(*rFs);
                ASSERT_TRUE(hFs.Valid());
                std::uint32_t streamCount = 1U;
                for (;;)
                {
                    const auto rNs = K32::InvokeFindNextStreamW(hFs.Get(), &fsd);
                    ASSERT_TRUE(rNs.has_value());
                    if (*rNs == 0)
                    {
                        break;
                    }
                    ++streamCount;
                }
                EXPECT_GE(streamCount, 1U);
            }

            // FindNextVolumeA / FindNextVolumeW
            {
                std::array<char, 260> volA{};
                const auto rFvA = K32::InvokeFindFirstVolumeA(volA.data(), static_cast<std::uint32_t>(volA.size()));
                ASSERT_TRUE(rFvA.has_value());
                ScopedFindVolumeHandle hFvA(*rFvA);
                if (hFvA.Valid())
                {
                    const auto rNvA = K32::InvokeFindNextVolumeA(hFvA.Get(), volA.data(), static_cast<std::uint32_t>(volA.size()));
                    ASSERT_TRUE(rNvA.has_value());
                    EXPECT_TRUE(*rNvA != 0 || ::GetLastError() == ERROR_NO_MORE_FILES);
                }
                else
                {
                    ExpectBoolFalse(
                        K32::InvokeFindNextVolumeA(INVALID_HANDLE_VALUE, volA.data(), static_cast<std::uint32_t>(volA.size())),
                        "FindNextVolumeA[invalid]");
                }

                std::array<wchar_t, 260> volW{};
                const auto rFvW = K32::InvokeFindFirstVolumeW(volW.data(), static_cast<std::uint32_t>(volW.size()));
                ASSERT_TRUE(rFvW.has_value());
                ScopedFindVolumeHandle hFvW(*rFvW);
                if (hFvW.Valid())
                {
                    const auto rNvW = K32::InvokeFindNextVolumeW(hFvW.Get(), volW.data(), static_cast<std::uint32_t>(volW.size()));
                    ASSERT_TRUE(rNvW.has_value());
                    EXPECT_TRUE(*rNvW != 0 || ::GetLastError() == ERROR_NO_MORE_FILES);
                }
                else
                {
                    ExpectBoolFalse(
                        K32::InvokeFindNextVolumeW(INVALID_HANDLE_VALUE, volW.data(), static_cast<std::uint32_t>(volW.size())),
                        "FindNextVolumeW[invalid]");
                }
            }
        }

        // H. DeviceIoControl (x2), GetDiskSpaceInformationA (x2) / W, GetFileInformationByHandleEx, GetTempFileNameW, LockFile/Ex, OpenFile
        {
            Fix::ScopedWinHandle hRw = srcFile.OpenReadWrite();
            ASSERT_TRUE(hRw.Valid());

            FILE_ALLOCATED_RANGE_BUFFER queryRange{};
            queryRange.FileOffset.QuadPart = 0LL;
            queryRange.Length.QuadPart = 1024LL;
            std::array<FILE_ALLOCATED_RANGE_BUFFER, 4> outRanges{};
            std::uint32_t ioRet = 0U;
            ExpectBoolTrue(
                K32::InvokeDeviceIoControl(
                    hRw.Get(),
                    FSCTL_QUERY_ALLOCATED_RANGES,
                    &queryRange,
                    static_cast<std::uint32_t>(sizeof(queryRange)),
                    outRanges.data(),
                    static_cast<std::uint32_t>(sizeof(outRanges)),
                    &ioRet,
                    nullptr),
                "DeviceIoControl[FSCTL_QUERY_ALLOCATED_RANGES]");

            ::SetLastError(ERROR_SUCCESS);
            ExpectBoolFalse(
                K32::InvokeDeviceIoControl(
                    INVALID_HANDLE_VALUE, FSCTL_QUERY_ALLOCATED_RANGES, &queryRange, sizeof(queryRange),
                    outRanges.data(), sizeof(outRanges), &ioRet, nullptr),
                "DeviceIoControl[invalid_handle]");
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_HANDLE));

            // LockFile + overlap check + UnlockFile
            ExpectBoolTrue(K32::InvokeLockFile(hRw.Get(), 0U, 0U, 32U, 0U), "LockFile[acquire]");
            ExpectBoolFalse(K32::InvokeLockFile(hRw.Get(), 0U, 0U, 32U, 0U), "LockFile[conflict]");
            ExpectBoolTrue(K32::InvokeUnlockFile(hRw.Get(), 0U, 0U, 32U, 0U), "UnlockFile[release]");

            // LockFileEx + overlap check + UnlockFileEx
            OVERLAPPED lockOv{};
            ExpectBoolTrue(
                K32::InvokeLockFileEx(hRw.Get(), LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY, 0U, 32U, 0U, &lockOv),
                "LockFileEx[acquire]");
            ExpectBoolFalse(
                K32::InvokeLockFileEx(hRw.Get(), LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY, 0U, 32U, 0U, &lockOv),
                "LockFileEx[conflict]");
            ExpectBoolTrue(K32::InvokeUnlockFileEx(hRw.Get(), 0U, 32U, 0U, &lockOv), "UnlockFileEx[release]");

            // GetFileInformationByHandleEx
            FILE_STANDARD_INFO fsi{};
            ExpectBoolTrue(
                K32::InvokeGetFileInformationByHandleEx(hRw.Get(), FileStandardInfo, &fsi, sizeof(fsi)),
                "GetFileInformationByHandleEx[FileStandardInfo]");
            EXPECT_EQ(fsi.EndOfFile.QuadPart, 256LL);
            ExpectBoolFalse(
                K32::InvokeGetFileInformationByHandleEx(hRw.Get(), FileStandardInfo, &fsi, 4U),
                "GetFileInformationByHandleEx[tiny_buf]");

            // GetDiskSpaceInformationA (x2: valid dir + nullptr current volume) & GetDiskSpaceInformationW
            DISK_SPACE_INFORMATION dsiA1{};
            ExpectHrOk(K32::InvokeGetDiskSpaceInformationA(dirA.c_str(), &dsiA1), "GetDiskSpaceInformationA[dir]");
            EXPECT_GT(dsiA1.BytesPerSector, 0U);
            EXPECT_GT(dsiA1.ActualTotalAllocationUnits, 0ULL);

            DISK_SPACE_INFORMATION dsiA2{};
            ExpectHrOk(K32::InvokeGetDiskSpaceInformationA(nullptr, &dsiA2), "GetDiskSpaceInformationA[null_cur]");
            EXPECT_GT(dsiA2.BytesPerSector, 0U);

            DISK_SPACE_INFORMATION dsiW{};
            ExpectHrOk(K32::InvokeGetDiskSpaceInformationW(dir.Path().c_str(), &dsiW), "GetDiskSpaceInformationW[dir]");
            EXPECT_EQ(dsiW.BytesPerSector, dsiA1.BytesPerSector);

            // GetTempFileNameW (non-creating unique ID + live temp file creation cleaned up immediately)
            std::array<wchar_t, MAX_PATH> tmpOut{};
            ExpectValEq(
                K32::InvokeGetTempFileNameW(dir.Path().c_str(), L"w4t", 0x1234U, tmpOut.data()),
                0x1234U,
                "GetTempFileNameW[unique_nonzero]");
            EXPECT_NE(tmpOut[0], L'\0');

            std::array<wchar_t, MAX_PATH> tmpReal{};
            const auto rTmp0 = K32::InvokeGetTempFileNameW(dir.Path().c_str(), L"w4r", 0U, tmpReal.data());
            ASSERT_TRUE(rTmp0.has_value());
            EXPECT_NE(*rTmp0, 0U);
            EXPECT_NE(::DeleteFileW(tmpReal.data()), 0);

            // OpenFile (OF_EXIST + OF_READ with _lclose + negative missing)
            OFSTRUCT ofs1{};
            ofs1.cBytes = sizeof(ofs1);
            ExpectValNe(K32::InvokeOpenFile(srcA.c_str(), &ofs1, OF_EXIST), HFILE_ERROR, "OpenFile[OF_EXIST]");

            OFSTRUCT ofs2{};
            ofs2.cBytes = sizeof(ofs2);
            const auto rHf = K32::InvokeOpenFile(srcA.c_str(), &ofs2, OF_READ);
            ASSERT_TRUE(rHf.has_value());
            ASSERT_NE(*rHf, HFILE_ERROR);
            ExpectValEq(K32::Invoke_lclose(*rHf), 0, "_lclose[OpenFile]");

            OFSTRUCT ofsBad{};
            ofsBad.cBytes = sizeof(ofsBad);
            const std::string missingA = dirA + "\\no_such_openfile.bin";
            ExpectValEq(K32::InvokeOpenFile(missingA.c_str(), &ofsBad, OF_EXIST), HFILE_ERROR, "OpenFile[missing]");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

// ============================================================================
// 5. Transacted File/Directory/Link/Copy/Move/Delete (Live KTM Rollback + Neg)
// ============================================================================
TEST(Func_Wave4_Kernel32_Part1, TransactedFileDirectoryLinkCopyMoveAndDeleteOperations)
{
    Fix::ScopedTempDir dir(L"w4_k32_tx");
    ASSERT_TRUE(dir.Valid());
    const std::string dirA = WideToAnsi(dir.Path());
    ASSERT_FALSE(dirA.empty());

    Fix::ScopedTempFile srcFile(dir, L"tx_src.bin", "transacted_payload_0123456789");
    ASSERT_TRUE(srcFile.Valid());
    const std::string srcA = srcFile.PathAnsi();

    ScopedKtmTransaction tx;
    const HANDLE hTx = tx.Valid() ? tx.Get() : INVALID_HANDLE_VALUE;

    auto expectTxOrNotSupported = [&](const std::expected<std::int32_t, LoadError>& r, const char* label) {
        ASSERT_TRUE(r.has_value()) << label;
        if (*r == 0)
        {
            EXPECT_NE(::GetLastError(), static_cast<DWORD>(ERROR_SUCCESS)) << label;
        }
    };

    // Positive (rolled back on ~ScopedKtmTransaction) + Negative (INVALID_HANDLE_VALUE) for all 12
    const std::string txDirA = dirA + "\\tx_dir_a";
    const std::wstring txDirW = dir.ChildPath(L"tx_dir_w");
    expectTxOrNotSupported(K32::InvokeCreateDirectoryTransactedA(dirA.c_str(), txDirA.c_str(), nullptr, hTx),
        "CreateDirectoryTransactedA[tx]");
    ExpectBoolFalse(K32::InvokeCreateDirectoryTransactedA(dirA.c_str(), txDirA.c_str(), nullptr, INVALID_HANDLE_VALUE),
        "CreateDirectoryTransactedA[invalid_tx]");

    expectTxOrNotSupported(K32::InvokeCreateDirectoryTransactedW(dir.Path().c_str(), txDirW.c_str(), nullptr, hTx),
        "CreateDirectoryTransactedW[tx]");
    ExpectBoolFalse(K32::InvokeCreateDirectoryTransactedW(dir.Path().c_str(), txDirW.c_str(), nullptr, INVALID_HANDLE_VALUE),
        "CreateDirectoryTransactedW[invalid_tx]");

    const std::string txCpA = dirA + "\\tx_cp_a.bin";
    const std::wstring txCpW = dir.ChildPath(L"tx_cp_w.bin");
    std::int32_t cancel = 0;
    expectTxOrNotSupported(K32::InvokeCopyFileTransactedA(srcA.c_str(), txCpA.c_str(), nullptr, nullptr, &cancel, 0U, hTx),
        "CopyFileTransactedA[tx]");
    ExpectBoolFalse(K32::InvokeCopyFileTransactedA(srcA.c_str(), txCpA.c_str(), nullptr, nullptr, &cancel, 0U, INVALID_HANDLE_VALUE),
        "CopyFileTransactedA[invalid_tx]");

    expectTxOrNotSupported(K32::InvokeCopyFileTransactedW(srcFile.Path().c_str(), txCpW.c_str(), nullptr, nullptr, &cancel, 0U, hTx),
        "CopyFileTransactedW[tx]");
    ExpectBoolFalse(K32::InvokeCopyFileTransactedW(srcFile.Path().c_str(), txCpW.c_str(), nullptr, nullptr, &cancel, 0U, INVALID_HANDLE_VALUE),
        "CopyFileTransactedW[invalid_tx]");

    const std::string txMvA = dirA + "\\tx_mv_a.bin";
    const std::wstring txMvW = dir.ChildPath(L"tx_mv_w.bin");
    expectTxOrNotSupported(K32::InvokeMoveFileTransactedA(txCpA.c_str(), txMvA.c_str(), nullptr, nullptr, MOVEFILE_REPLACE_EXISTING, hTx),
        "MoveFileTransactedA[tx]");
    ExpectBoolFalse(K32::InvokeMoveFileTransactedA(srcA.c_str(), txMvA.c_str(), nullptr, nullptr, 0U, INVALID_HANDLE_VALUE),
        "MoveFileTransactedA[invalid_tx]");

    expectTxOrNotSupported(K32::InvokeMoveFileTransactedW(txCpW.c_str(), txMvW.c_str(), nullptr, nullptr, MOVEFILE_REPLACE_EXISTING, hTx),
        "MoveFileTransactedW[tx]");
    ExpectBoolFalse(K32::InvokeMoveFileTransactedW(srcFile.Path().c_str(), txMvW.c_str(), nullptr, nullptr, 0U, INVALID_HANDLE_VALUE),
        "MoveFileTransactedW[invalid_tx]");

    const std::string txHlA = dirA + "\\tx_hl_a.bin";
    const std::wstring txHlW = dir.ChildPath(L"tx_hl_w.bin");
    expectTxOrNotSupported(K32::InvokeCreateHardLinkTransactedA(txHlA.c_str(), srcA.c_str(), nullptr, hTx),
        "CreateHardLinkTransactedA[tx]");
    ExpectBoolFalse(K32::InvokeCreateHardLinkTransactedA(txHlA.c_str(), srcA.c_str(), nullptr, INVALID_HANDLE_VALUE),
        "CreateHardLinkTransactedA[invalid_tx]");

    expectTxOrNotSupported(K32::InvokeCreateHardLinkTransactedW(txHlW.c_str(), srcFile.Path().c_str(), nullptr, hTx),
        "CreateHardLinkTransactedW[tx]");
    ExpectBoolFalse(K32::InvokeCreateHardLinkTransactedW(txHlW.c_str(), srcFile.Path().c_str(), nullptr, INVALID_HANDLE_VALUE),
        "CreateHardLinkTransactedW[invalid_tx]");

    constexpr std::uint32_t kSymFlags = 0x2U; // SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE
    const std::string txSymA = dirA + "\\tx_sym_a.bin";
    const std::wstring txSymW = dir.ChildPath(L"tx_sym_w.bin");
    {
        ::SetLastError(ERROR_SUCCESS);
        const auto rSa = K32::InvokeCreateSymbolicLinkTransactedA(txSymA.c_str(), srcA.c_str(), kSymFlags, hTx);
        ASSERT_TRUE(rSa.has_value());
        if (*rSa == 0U)
        {
            EXPECT_NE(::GetLastError(), static_cast<DWORD>(ERROR_SUCCESS));
        }
        ExpectValEq(K32::InvokeCreateSymbolicLinkTransactedA(txSymA.c_str(), srcA.c_str(), 0U, INVALID_HANDLE_VALUE),
            0U, "CreateSymbolicLinkTransactedA[invalid_tx]");

        ::SetLastError(ERROR_SUCCESS);
        const auto rSw = K32::InvokeCreateSymbolicLinkTransactedW(txSymW.c_str(), srcFile.Path().c_str(), kSymFlags, hTx);
        ASSERT_TRUE(rSw.has_value());
        if (*rSw == 0U)
        {
            EXPECT_NE(::GetLastError(), static_cast<DWORD>(ERROR_SUCCESS));
        }
        ExpectValEq(K32::InvokeCreateSymbolicLinkTransactedW(txSymW.c_str(), srcFile.Path().c_str(), 0U, INVALID_HANDLE_VALUE),
            0U, "CreateSymbolicLinkTransactedW[invalid_tx]");
    }

    expectTxOrNotSupported(K32::InvokeDeleteFileTransactedA(txMvA.c_str(), hTx), "DeleteFileTransactedA[tx]");
    ExpectBoolFalse(K32::InvokeDeleteFileTransactedA(srcA.c_str(), INVALID_HANDLE_VALUE), "DeleteFileTransactedA[invalid_tx]");

    expectTxOrNotSupported(K32::InvokeDeleteFileTransactedW(txMvW.c_str(), hTx), "DeleteFileTransactedW[tx]");
    ExpectBoolFalse(K32::InvokeDeleteFileTransactedW(srcFile.Path().c_str(), INVALID_HANDLE_VALUE), "DeleteFileTransactedW[invalid_tx]");
}

// ============================================================================
// 6. Windows IoRing Builders & Live End-to-End Round-Trip (Server 2022 Safe)
// ============================================================================
TEST(Func_Wave4_Kernel32_Part1, IoRingSubmissionBuildersAndEndToEndRoundTrip)
{
    Fix::ScopedTempDir dir(L"w4_k32_ioring");
    ASSERT_TRUE(dir.Valid());
    std::vector<std::uint8_t> initBytes(4096U, 0x22U);
    Fix::ScopedTempFile ioFile(dir, L"ioring_data.bin", initBytes);
    ASSERT_TRUE(ioFile.Valid());

    Fix::ScopedWinHandle hFile(::CreateFileW(
        ioFile.Path().c_str(),
        GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr,
        OPEN_EXISTING,
        FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING,
        nullptr));
    ASSERT_TRUE(hFile.Valid());

    Fix::ScopedVirtualBuffer writeBuf(4096U, PAGE_READWRITE);
    Fix::ScopedVirtualBuffer readBuf(4096U, PAGE_READWRITE);
    ASSERT_TRUE(writeBuf.Valid());
    ASSERT_TRUE(readBuf.Valid());
    std::memset(writeBuf.Data(), 0x5AU, 4096U);
    std::memset(readBuf.Data(), 0x00U, 4096U);

    IoRingHandleRef rawHandleRef{};
    rawHandleRef.kind = 0U; // IORING_REF_RAW
    rawHandleRef.value.handle = hFile.Get();

    IoRingBufferRef writeBufRef{};
    writeBufRef.kind = 0U; // IORING_REF_RAW
    writeBufRef.value.address = writeBuf.Data();

    IoRingBufferRef readBufRef{};
    readBufRef.kind = 0U; // IORING_REF_RAW
    readBufRef.value.address = readBuf.Data();

    std::uint64_t writeSeg = PtrBits64(writeBuf.Data());
    std::uint64_t readSeg = PtrBits64(readBuf.Data());
    HANDLE regHandles[1] = { hFile.Get() };
    LocalIoRingBufferInfo regBufs[1] = { LocalIoRingBufferInfo{ readBuf.Data(), 4096U } };

    auto expectHrErrOrNotFound = [](const std::expected<std::int32_t, LoadError>& r, const char* label) {
        if (r.has_value())
        {
            EXPECT_LT(*r, 0) << label;
        }
        else
        {
            EXPECT_EQ(r.error().code, LoadErrorCode::ExportNotFound) << label;
        }
    };

    // Negative null-ring checks for all 8 builders (also covers Server 2022 ExportNotFound cleanly)
    expectHrErrOrNotFound(K32::InvokeBuildIoRingRegisterFileHandles(nullptr, 1U, regHandles, 1U),
        "BuildIoRingRegisterFileHandles[null]");
    expectHrErrOrNotFound(K32::InvokeBuildIoRingRegisterBuffers(nullptr, 1U, regBufs, 2U),
        "BuildIoRingRegisterBuffers[null]");
    expectHrErrOrNotFound(K32::InvokeBuildIoRingReadFile(nullptr, rawHandleRef, readBufRef, 4096U, 0ULL, 3U, 0U),
        "BuildIoRingReadFile[null]");
    expectHrErrOrNotFound(K32::InvokeBuildIoRingWriteFile(nullptr, rawHandleRef, writeBufRef, 4096U, 0ULL, 0U, 4U, 0U),
        "BuildIoRingWriteFile[null]");
    expectHrErrOrNotFound(K32::InvokeBuildIoRingFlushFile(nullptr, rawHandleRef, 0U, 5U, 0U),
        "BuildIoRingFlushFile[null]");
    expectHrErrOrNotFound(K32::InvokeBuildIoRingCancelRequest(nullptr, rawHandleRef, 99U, 6U),
        "BuildIoRingCancelRequest[null]");
    expectHrErrOrNotFound(K32::InvokeBuildIoRingReadFileScatter(nullptr, rawHandleRef, 1U, &readSeg, 4096U, 0ULL, 7U, 0U),
        "BuildIoRingReadFileScatter[null]");
    expectHrErrOrNotFound(K32::InvokeBuildIoRingWriteFileGather(nullptr, rawHandleRef, 1U, &writeSeg, 4096U, 0ULL, 0U, 8U, 0U),
        "BuildIoRingWriteFileGather[null]");

    // Live IoRing round-trip when supported by host OS (Windows 11 / Server 2025)
    LocalIoRingCapabilities caps{};
    const auto rCaps = K32::InvokeQueryIoRingCapabilities(&caps);
    if (!rCaps.has_value())
    {
        EXPECT_EQ(rCaps.error().code, LoadErrorCode::ExportNotFound);
        return;
    }
    if (*rCaps < 0 || caps.maxVersion == 0U)
    {
        return;
    }

    void* ringHandle = nullptr;
    const auto rCreate = K32::InvokeCreateIoRing(caps.maxVersion, 0ULL, 16U, 32U, &ringHandle);
    ASSERT_TRUE(rCreate.has_value());
    if (*rCreate < 0 || ringHandle == nullptr)
    {
        return;
    }
    ScopedIoRing ring(ringHandle);

    auto submitAndDrain = [&](const std::uint32_t expectedOps) {
        std::uint32_t submitted = 0U;
        const auto rSub = K32::InvokeSubmitIoRing(ring.Get(), expectedOps, 5000U, &submitted);
        ASSERT_TRUE(rSub.has_value());
        EXPECT_GE(*rSub, 0);
        for (std::uint32_t i = 0U; i < submitted; ++i)
        {
            LocalIoRingCqe cqe{};
            const auto rPop = K32::InvokePopIoRingCompletion(ring.Get(), &cqe);
            ASSERT_TRUE(rPop.has_value());
            if (*rPop < 0)
            {
                break;
            }
        }
    };

    ExpectHrOk(K32::InvokeBuildIoRingRegisterFileHandles(ring.Get(), 1U, regHandles, 0x101U),
        "BuildIoRingRegisterFileHandles[live]");
    ExpectHrOk(K32::InvokeBuildIoRingRegisterBuffers(ring.Get(), 1U, regBufs, 0x102U),
        "BuildIoRingRegisterBuffers[live]");
    submitAndDrain(2U);

    if (caps.maxVersion >= 300U)
    {
        ExpectHrOk(K32::InvokeBuildIoRingWriteFile(ring.Get(), rawHandleRef, writeBufRef, 4096U, 0ULL, 0U, 0x103U, 0U),
            "BuildIoRingWriteFile[live]");
        ExpectHrOk(K32::InvokeBuildIoRingFlushFile(ring.Get(), rawHandleRef, 0U, 0x104U, 0U),
            "BuildIoRingFlushFile[live]");
        submitAndDrain(2U);
    }

    ExpectHrOk(K32::InvokeBuildIoRingReadFile(ring.Get(), rawHandleRef, readBufRef, 4096U, 0ULL, 0x105U, 0U),
        "BuildIoRingReadFile[live]");
    ExpectHrOk(K32::InvokeBuildIoRingCancelRequest(ring.Get(), rawHandleRef, 0x9999U, 0x106U),
        "BuildIoRingCancelRequest[live]");
    submitAndDrain(2U);
    if (caps.maxVersion >= 300U)
    {
        EXPECT_EQ(readBuf.Bytes()[0], 0x5AU);
        EXPECT_EQ(readBuf.Bytes()[4095], 0x5AU);
    }

    if (caps.maxVersion >= 400U)
    {
        std::memset(writeBuf.Data(), 0x7CU, 4096U);
        std::memset(readBuf.Data(), 0x00U, 4096U);
        const auto rWg = K32::InvokeBuildIoRingWriteFileGather(
            ring.Get(), rawHandleRef, 1U, &writeSeg, 4096U, 0ULL, 0U, 0x107U, 0U);
        if (rWg.has_value())
        {
            if (*rWg >= 0)
            {
                submitAndDrain(1U);
                const auto rRs = K32::InvokeBuildIoRingReadFileScatter(
                    ring.Get(), rawHandleRef, 1U, &readSeg, 4096U, 0ULL, 0x108U, 0U);
                if (rRs.has_value() && *rRs >= 0)
                {
                    submitAndDrain(1U);
                    EXPECT_EQ(readBuf.Bytes()[0], 0x7CU);
                }
            }
        }
        else
        {
            EXPECT_EQ(rWg.error().code, LoadErrorCode::ExportNotFound);
        }
    }

    // Unregister handles & buffers cleanly before CloseIoRing
    ExpectHrOk(K32::InvokeBuildIoRingRegisterBuffers(ring.Get(), 0U, nullptr, 0x109U),
        "BuildIoRingRegisterBuffers[unreg]");
    ExpectHrOk(K32::InvokeBuildIoRingRegisterFileHandles(ring.Get(), 0U, nullptr, 0x10AU),
        "BuildIoRingRegisterFileHandles[unreg]");
    submitAndDrain(2U);
}

// ============================================================================
// 7. Threadpool Lifecycle, TimerQueue, BindIoCompletionCallback, APC, WorkItem
// ============================================================================
TEST(Func_Wave4_Kernel32_Part1, ThreadpoolTimerQueueApcAndWorkItemLifecycle)
{
    // A. Private Threadpool + CleanupGroup + Work + CallbackMayRunLong + LeaveCS/FreeLib/Disassociate
    {
        const auto rPool = K32::InvokeCreateThreadpool(nullptr);
        ASSERT_TRUE(rPool.has_value());
        ASSERT_NE(*rPool, nullptr);

        const auto rCg = K32::InvokeCreateThreadpoolCleanupGroup();
        ASSERT_TRUE(rCg.has_value());
        ASSERT_NE(*rCg, nullptr);

        TP_CALLBACK_ENVIRON env{};
        ::InitializeThreadpoolEnvironment(&env);
        ::SetThreadpoolCallbackPool(&env, static_cast<PTP_POOL>(*rPool));
        ::SetThreadpoolCallbackCleanupGroup(&env, static_cast<PTP_CLEANUP_GROUP>(*rCg), nullptr);

        CRITICAL_SECTION cbCs{};
        CbNt::Testing::ExpectVoidOk(K32::InvokeInitializeCriticalSection(&cbCs), "InitCS[tp_cb]");
        Fix::ScopedSyncEvent doneEv(true, false);
        ASSERT_TRUE(doneEv.Valid());

        TpCallbackContext tpCtx{};
        tpCtx.cs = &cbCs;
        tpCtx.doneEvent = doneEv.Get();

        const auto rWork1 = K32::InvokeCreateThreadpoolWork(std::bit_cast<void*>(&W4TpWorkFullCb), &tpCtx, &env);
        ASSERT_TRUE(rWork1.has_value());
        ASSERT_NE(*rWork1, nullptr);

        ExpectVoidOk(K32::InvokeSubmitThreadpoolWork(*rWork1), "SubmitThreadpoolWork[full]");
        EXPECT_EQ(::WaitForSingleObject(doneEv.Get(), 5000U), WAIT_OBJECT_0);
        ExpectVoidOk(K32::InvokeWaitForThreadpoolWorkCallbacks(*rWork1, 0U), "WaitForThreadpoolWorkCallbacks[full]");

        EXPECT_EQ(tpCtx.runs.load(), 1U);
        const std::int32_t mrl = tpCtx.mayRunLongResult.load();
        EXPECT_TRUE(mrl == 0 || mrl == 1);
        EXPECT_EQ(tpCtx.leaveCsOk.load(), 1U);
        EXPECT_EQ(tpCtx.freeLibOk.load(), 1U);

        // Verify LeaveCriticalSectionWhenCallbackReturns released cbCs cleanly (zero race: no disassociate on work1)
        EXPECT_NE(::TryEnterCriticalSection(&cbCs), 0);
        ::LeaveCriticalSection(&cbCs);
        CbNt::Testing::ExpectVoidOk(K32::InvokeDeleteCriticalSection(&cbCs), "DeleteCS[tp_cb]");

        // Separate work item for DisassociateCurrentThreadFromCallback (uses static state, zero UAF risk)
        Fix::ScopedSyncEvent disEv(true, false);
        ASSERT_TRUE(disEv.Valid());
        g_w4TpDisassocOk.store(0U, std::memory_order_relaxed);
        g_w4TpDisassocEvent.store(disEv.Get(), std::memory_order_release);
        const auto rWorkDis = K32::InvokeCreateThreadpoolWork(std::bit_cast<void*>(&W4TpWorkDisassocCb), nullptr, &env);
        ASSERT_TRUE(rWorkDis.has_value());
        ASSERT_NE(*rWorkDis, nullptr);
        ExpectVoidOk(K32::InvokeSubmitThreadpoolWork(*rWorkDis), "SubmitThreadpoolWork[disassoc]");
        EXPECT_EQ(::WaitForSingleObject(disEv.Get(), 5000U), WAIT_OBJECT_0);
        ExpectVoidOk(K32::InvokeWaitForThreadpoolWorkCallbacks(*rWorkDis, 0U), "WaitForThreadpoolWorkCallbacks[disassoc]");
        EXPECT_EQ(g_w4TpDisassocOk.load(std::memory_order_acquire), 1U);
        g_w4TpDisassocEvent.store(nullptr, std::memory_order_release);

        ExpectVoidOk(K32::InvokeCloseThreadpoolCleanupGroupMembers(*rCg, FALSE, nullptr), "CloseThreadpoolCleanupGroupMembers");
        ExpectVoidOk(K32::InvokeCloseThreadpoolCleanupGroup(*rCg), "CloseThreadpoolCleanupGroup");
        ::DestroyThreadpoolEnvironment(&env);
        ExpectVoidOk(K32::InvokeCloseThreadpool(*rPool), "CloseThreadpool");
    }

    // B. Standalone CreateThreadpoolWork / CloseThreadpoolWork (x2 explicit close modes)
    {
        std::atomic<std::uint32_t> hits{ 0U };
        const auto rW1 = K32::InvokeCreateThreadpoolWork(std::bit_cast<void*>(&W4TpWorkSimpleCb), &hits, nullptr);
        ASSERT_TRUE(rW1.has_value());
        ASSERT_NE(*rW1, nullptr);
        ExpectVoidOk(K32::InvokeSubmitThreadpoolWork(*rW1), "SubmitThreadpoolWork[simple]");
        ExpectVoidOk(K32::InvokeWaitForThreadpoolWorkCallbacks(*rW1, 0U), "WaitForThreadpoolWorkCallbacks[simple]");
        EXPECT_EQ(hits.load(), 1U);
        ExpectVoidOk(K32::InvokeCloseThreadpoolWork(*rW1), "CloseThreadpoolWork[1]");

        const auto rW2 = K32::InvokeCreateThreadpoolWork(std::bit_cast<void*>(&W4TpWorkSimpleCb), &hits, nullptr);
        ASSERT_TRUE(rW2.has_value());
        ASSERT_NE(*rW2, nullptr);
        ExpectVoidOk(K32::InvokeCloseThreadpoolWork(*rW2), "CloseThreadpoolWork[2_unsubmitted]");
    }

    // C. CreateThreadpoolTimer + IsThreadpoolTimerSet + CloseThreadpoolTimer
    {
        Fix::ScopedSyncEvent timerEv(true, false);
        ASSERT_TRUE(timerEv.Valid());
        HANDLE hTimerEv = timerEv.Get();
        const auto rTm = K32::InvokeCreateThreadpoolTimer(std::bit_cast<void*>(&W4TpTimerCb), &hTimerEv, nullptr);
        ASSERT_TRUE(rTm.has_value());
        ASSERT_NE(*rTm, nullptr);

        const auto rSetBefore = K32::InvokeIsThreadpoolTimerSet(*rTm);
        ASSERT_TRUE(rSetBefore.has_value());
        EXPECT_EQ(*rSetBefore & 0xFFU, 0U);

        ULARGE_INTEGER due{};
        due.QuadPart = static_cast<ULONGLONG>(-100000LL); // 10ms relative
        FILETIME ft{};
        ft.dwLowDateTime = due.LowPart;
        ft.dwHighDateTime = due.HighPart;
        ExpectVoidOk(K32::InvokeSetThreadpoolTimer(*rTm, &ft, 1000U, 0U), "SetThreadpoolTimer[arm]");

        const auto rSetDuring = K32::InvokeIsThreadpoolTimerSet(*rTm);
        ASSERT_TRUE(rSetDuring.has_value());
        EXPECT_NE(*rSetDuring & 0xFFU, 0U);

        EXPECT_EQ(::WaitForSingleObject(timerEv.Get(), 5000U), WAIT_OBJECT_0);
        ExpectVoidOk(K32::InvokeSetThreadpoolTimer(*rTm, nullptr, 0U, 0U), "SetThreadpoolTimer[disarm]");
        ExpectVoidOk(K32::InvokeWaitForThreadpoolTimerCallbacks(*rTm, TRUE), "WaitForThreadpoolTimerCallbacks");
        const auto rSetAfter = K32::InvokeIsThreadpoolTimerSet(*rTm);
        ASSERT_TRUE(rSetAfter.has_value());
        EXPECT_EQ(*rSetAfter & 0xFFU, 0U);
        ExpectVoidOk(K32::InvokeCloseThreadpoolTimer(*rTm), "CloseThreadpoolTimer");
    }

    // D. CreateThreadpoolWait + CloseThreadpoolWait
    {
        Fix::ScopedSyncEvent trigEv(true, false);
        Fix::ScopedSyncEvent doneEv(true, false);
        ASSERT_TRUE(trigEv.Valid() && doneEv.Valid());
        HANDLE hDone = doneEv.Get();
        const auto rWait = K32::InvokeCreateThreadpoolWait(std::bit_cast<void*>(&W4TpWaitCb), &hDone, nullptr);
        ASSERT_TRUE(rWait.has_value());
        ASSERT_NE(*rWait, nullptr);

        ExpectVoidOk(K32::InvokeSetThreadpoolWait(*rWait, trigEv.Get(), nullptr), "SetThreadpoolWait[arm]");
        EXPECT_NE(::SetEvent(trigEv.Get()), 0);
        EXPECT_EQ(::WaitForSingleObject(doneEv.Get(), 5000U), WAIT_OBJECT_0);
        ExpectVoidOk(K32::InvokeSetThreadpoolWait(*rWait, nullptr, nullptr), "SetThreadpoolWait[disarm]");
        ExpectVoidOk(K32::InvokeWaitForThreadpoolWaitCallbacks(*rWait, TRUE), "WaitForThreadpoolWaitCallbacks");
        ExpectVoidOk(K32::InvokeCloseThreadpoolWait(*rWait), "CloseThreadpoolWait");
    }

    // E. CreateThreadpoolIo + CancelThreadpoolIo + CloseThreadpoolIo
    {
        Fix::ScopedTempDir dir(L"w4_k32_tpio");
        ASSERT_TRUE(dir.Valid());
        Fix::ScopedTempFile f(dir, L"tpio.bin", "tpio_data");
        ASSERT_TRUE(f.Valid());
        Fix::ScopedWinHandle hOv = f.OpenOverlapped();
        ASSERT_TRUE(hOv.Valid());

        const auto rTpIo = K32::InvokeCreateThreadpoolIo(hOv.Get(), std::bit_cast<void*>(&W4TpIoCb), nullptr, nullptr);
        ASSERT_TRUE(rTpIo.has_value());
        ASSERT_NE(*rTpIo, nullptr);
        ExpectVoidOk(K32::InvokeStartThreadpoolIo(*rTpIo), "StartThreadpoolIo");
        ExpectVoidOk(K32::InvokeCancelThreadpoolIo(*rTpIo), "CancelThreadpoolIo");
        ExpectVoidOk(K32::InvokeWaitForThreadpoolIoCallbacks(*rTpIo, TRUE), "WaitForThreadpoolIoCallbacks");
        ExpectVoidOk(K32::InvokeCloseThreadpoolIo(*rTpIo), "CloseThreadpoolIo");
    }

    // F. BindIoCompletionCallback (live overlapped write completion)
    {
        Fix::ScopedTempDir dir(L"w4_k32_bindio");
        ASSERT_TRUE(dir.Valid());
        Fix::ScopedTempFile f(dir, L"bindio.bin", "0123456789abcdef");
        ASSERT_TRUE(f.Valid());
        Fix::ScopedWinHandle hOv = f.OpenOverlapped();
        ASSERT_TRUE(hOv.Valid());
        Fix::ScopedSyncEvent doneEv(true, false);
        ASSERT_TRUE(doneEv.Valid());

        g_w4BindIoCtx.doneEvent = doneEv.Get();
        g_w4BindIoCtx.errorCode.store(0xFFFFFFFFU, std::memory_order_relaxed);
        g_w4BindIoCtx.bytesTransferred.store(0U, std::memory_order_relaxed);

        ExpectBoolTrue(
            K32::InvokeBindIoCompletionCallback(hOv.Get(), std::bit_cast<void*>(&W4BindIoCompCb), 0U),
            "BindIoCompletionCallback[valid]");
        OVERLAPPED ov{};
        constexpr char kBuf[8] = { 'W', '4', 'B', 'I', 'N', 'D', 'I', 'O' };
        const BOOL wOk = ::WriteFile(hOv.Get(), kBuf, 8U, nullptr, &ov);
        EXPECT_TRUE(wOk != 0 || ::GetLastError() == ERROR_IO_PENDING);
        EXPECT_EQ(::WaitForSingleObject(doneEv.Get(), 5000U), WAIT_OBJECT_0);
        EXPECT_EQ(g_w4BindIoCtx.errorCode.load(), 0U);
        EXPECT_EQ(g_w4BindIoCtx.bytesTransferred.load(), 8U);
        g_w4BindIoCtx.doneEvent = nullptr;

        ExpectBoolFalse(
            K32::InvokeBindIoCompletionCallback(INVALID_HANDLE_VALUE, std::bit_cast<void*>(&W4BindIoCompCb), 0U),
            "BindIoCompletionCallback[invalid]");
    }

    // G. CreateTimerQueueTimer (private timer queue, RAII DeleteTimerQueueEx)
    {
        const auto rTq = K32::InvokeCreateTimerQueue();
        ASSERT_TRUE(rTq.has_value());
        ASSERT_NE(*rTq, nullptr);
        ScopedTimerQueue tq(*rTq);

        Fix::ScopedSyncEvent tqEv(true, false);
        ASSERT_TRUE(tqEv.Valid());
        HANDLE hEv = tqEv.Get();
        HANDLE hTimer = nullptr;
        ExpectBoolTrue(
            K32::InvokeCreateTimerQueueTimer(
                &hTimer, tq.Get(), std::bit_cast<void*>(&W4TimerQueueCb), &hEv, 10U, 0U, WT_EXECUTEONLYONCE),
            "CreateTimerQueueTimer[once]");
        ASSERT_NE(hTimer, nullptr);
        EXPECT_EQ(::WaitForSingleObject(tqEv.Get(), 5000U), WAIT_OBJECT_0);
        ::CbNt::Testing::ExpectBoolTrue(K32::InvokeDeleteTimerQueueTimer(tq.Get(), hTimer, INVALID_HANDLE_VALUE), "DeleteTimerQueueTimer");
    }

    // H. QueueUserAPC, QueueUserAPC2, QueueUserWorkItem (x2)
    {
        g_w4ApcHits.store(0U, std::memory_order_relaxed);
        g_w4ApcLastData.store(0U, std::memory_order_relaxed);
        ExpectValNe(
            K32::InvokeQueueUserAPC(std::bit_cast<void*>(&W4UserApcCb), ::GetCurrentThread(), 0x1234U),
            0U,
            "QueueUserAPC[self]");
        EXPECT_EQ(::SleepEx(0U, TRUE), WAIT_IO_COMPLETION);
        EXPECT_EQ(g_w4ApcHits.load(), 1U);
        EXPECT_EQ(g_w4ApcLastData.load(), 0x1234U);

        const auto rApc2 = K32::InvokeQueueUserAPC2(
            std::bit_cast<void*>(&W4UserApcCb), ::GetCurrentThread(), 0x5678U, 0U /*QUEUE_USER_APC_FLAGS_NONE*/);
        if (rApc2.has_value())
        {
            EXPECT_NE(*rApc2, 0);
            EXPECT_EQ(::SleepEx(0U, TRUE), WAIT_IO_COMPLETION);
            EXPECT_EQ(g_w4ApcHits.load(), 2U);
            EXPECT_EQ(g_w4ApcLastData.load(), 0x5678U);
        }
        else
        {
            EXPECT_EQ(rApc2.error().code, LoadErrorCode::ExportNotFound);
        }

        Fix::ScopedSyncEvent wiEv1(true, false);
        Fix::ScopedSyncEvent wiEv2(true, false);
        ASSERT_TRUE(wiEv1.Valid() && wiEv2.Valid());
        WorkItemCtx wi1{ wiEv1.Get(), {} };
        WorkItemCtx wi2{ wiEv2.Get(), {} };
        ExpectBoolTrue(
            K32::InvokeQueueUserWorkItem(std::bit_cast<void*>(&W4QueueWorkItemProc), &wi1, WT_EXECUTEDEFAULT),
            "QueueUserWorkItem[default]");
        ExpectBoolTrue(
            K32::InvokeQueueUserWorkItem(std::bit_cast<void*>(&W4QueueWorkItemProc), &wi2, WT_EXECUTELONGFUNCTION),
            "QueueUserWorkItem[long_fn]");
        EXPECT_EQ(::WaitForSingleObject(wiEv1.Get(), 5000U), WAIT_OBJECT_0);
        EXPECT_EQ(::WaitForSingleObject(wiEv2.Get(), 5000U), WAIT_OBJECT_0);
        EXPECT_EQ(wi1.hits.load(), 1U);
        EXPECT_EQ(wi2.hits.load(), 1U);
    }
}

// ============================================================================
// 8. Threads, Fibers, FLS, Profiling, Libraries, & PE Resources
// ============================================================================
TEST(Func_Wave4_Kernel32_Part1, ThreadsFibersFlsProfilingLibrariesAndResources)
{
    // A. CreateThread / CreateRemoteThread / CreateRemoteThreadEx
    {
        std::atomic<std::uint32_t> hits{ 0U };
        std::uint32_t tid1 = 0U;
        const auto rT1 = K32::InvokeCreateThread(nullptr, 0U, std::bit_cast<void*>(&W4SimpleThreadProc), &hits, 0U, &tid1);
        ASSERT_TRUE(rT1.has_value());
        Fix::ScopedWinHandle hT1(*rT1);
        ASSERT_TRUE(hT1.Valid());
        EXPECT_NE(tid1, 0U);
        EXPECT_EQ(::WaitForSingleObject(hT1.Get(), 5000U), WAIT_OBJECT_0);
        DWORD ec1 = 0U;
        EXPECT_NE(::GetExitCodeThread(hT1.Get(), &ec1), 0);
        EXPECT_EQ(ec1, 0x42U);

        std::uint32_t tid2 = 0U;
        const auto rT2 = K32::InvokeCreateRemoteThread(
            ::GetCurrentProcess(), nullptr, 0U, std::bit_cast<void*>(&W4SimpleThreadProc), &hits, 0U, &tid2);
        ASSERT_TRUE(rT2.has_value());
        Fix::ScopedWinHandle hT2(*rT2);
        ASSERT_TRUE(hT2.Valid());
        EXPECT_EQ(::WaitForSingleObject(hT2.Get(), 5000U), WAIT_OBJECT_0);

        std::uint32_t tid3 = 0U;
        const auto rT3 = K32::InvokeCreateRemoteThreadEx(
            ::GetCurrentProcess(), nullptr, 0U, std::bit_cast<void*>(&W4SimpleThreadProc), &hits, 0U, nullptr, &tid3);
        ASSERT_TRUE(rT3.has_value());
        Fix::ScopedWinHandle hT3(*rT3);
        ASSERT_TRUE(hT3.Valid());
        EXPECT_EQ(::WaitForSingleObject(hT3.Get(), 5000U), WAIT_OBJECT_0);
        EXPECT_EQ(hits.load(), 3U);

        ExpectPtrNull(
            K32::InvokeCreateRemoteThreadEx(
                BogusKernelHandle(), nullptr, 0U, std::bit_cast<void*>(&W4SimpleThreadProc), nullptr, 0U, nullptr, nullptr),
            "CreateRemoteThreadEx[invalid_proc]");
    }

    // B. ExitThread (2 distinct worker exit codes) & FreeLibraryAndExitThread
    {
        auto runExitWorker = [](const std::uint32_t code, const bool useSecondSite) {
            auto workerFn = useSecondSite
                ? static_cast<DWORD(WINAPI*)(LPVOID)>([](LPVOID p) noexcept -> DWORD {
                    const std::uint32_t c = static_cast<std::uint32_t>(PtrBits(p));
                    CbNt::Testing::ChildOutcomeTracker exV;
                    const auto r = K32::InvokeExitThread(c);
                    exV.VerifyVoid(r, "ExitThread[lambda]");
                    return r.has_value() ? 0xBAD0U : 0xDEADU;
                })
                : &W4ExitThreadWorkerProc;
            std::uint32_t tid = 0U;
            const auto rT = K32::InvokeCreateThread(
                nullptr, 0U, std::bit_cast<void*>(workerFn), std::bit_cast<void*>(static_cast<std::uintptr_t>(code)), 0U, &tid);
            ASSERT_TRUE(rT.has_value());
            Fix::ScopedWinHandle hT(*rT);
            ASSERT_TRUE(hT.Valid());
            EXPECT_EQ(::WaitForSingleObject(hT.Get(), 5000U), WAIT_OBJECT_0);
            DWORD ec = 0U;
            EXPECT_NE(::GetExitCodeThread(hT.Get(), &ec), 0);
            EXPECT_EQ(ec, code);
        };
        runExitWorker(0x1111U, false);
        runExitWorker(0x2222U, true);

        const auto rMod = K32::InvokeLoadLibraryExW(L"version.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        ASSERT_TRUE(rMod.has_value());
        ASSERT_NE(*rMod, nullptr);
        FreeLibExitCtx flCtx{ *rMod, 0x3333U };
        std::uint32_t tid = 0U;
        const auto rFlThr = K32::InvokeCreateThread(
            nullptr, 0U, std::bit_cast<void*>(&W4FreeLibExitThreadProc), &flCtx, 0U, &tid);
        ASSERT_TRUE(rFlThr.has_value());
        Fix::ScopedWinHandle hFlThr(*rFlThr);
        ASSERT_TRUE(hFlThr.Valid());
        EXPECT_EQ(::WaitForSingleObject(hFlThr.Get(), 5000U), WAIT_OBJECT_0);
        DWORD ec = 0U;
        EXPECT_NE(::GetExitCodeThread(hFlThr.Get(), &ec), 0);
        EXPECT_EQ(ec, 0x3333U);
    }

    // C. Fibers on dedicated worker threads (ConvertThreadToFiber/Ex, CreateFiber/Ex, IsThreadAFiber)
    {
        FiberTestCtx f1{};
        f1.useExConvert = false;
        const auto rT1 = K32::InvokeCreateThread(nullptr, 0U, std::bit_cast<void*>(&W4FiberThreadProc), &f1, 0U, nullptr);
        ASSERT_TRUE(rT1.has_value());
        Fix::ScopedWinHandle hT1(*rT1);
        ASSERT_TRUE(hT1.Valid());
        EXPECT_EQ(::WaitForSingleObject(hT1.Get(), 5000U), WAIT_OBJECT_0);
        EXPECT_EQ(f1.ok.load(), 1U);
        EXPECT_EQ(f1.beforeConvert.load(), 0);
        EXPECT_NE(f1.duringFiber.load(), 0);
        EXPECT_EQ(f1.afterConvertBack.load(), 0);
        EXPECT_EQ(f1.subRuns.load(), 2U);

        FiberTestCtx f2{};
        f2.useExConvert = true;
        const auto rT2 = K32::InvokeCreateThread(nullptr, 0U, std::bit_cast<void*>(&W4FiberThreadProc), &f2, 0U, nullptr);
        ASSERT_TRUE(rT2.has_value());
        Fix::ScopedWinHandle hT2(*rT2);
        ASSERT_TRUE(hT2.Valid());
        EXPECT_EQ(::WaitForSingleObject(hT2.Get(), 5000U), WAIT_OBJECT_0);
        EXPECT_EQ(f2.ok.load(), 1U);
        EXPECT_EQ(f2.beforeConvert.load(), 0);
        EXPECT_NE(f2.duringFiber.load(), 0);
        EXPECT_EQ(f2.afterConvertBack.load(), 0);
    }

    // D. FlsAlloc + FlsGetValue2 (2 modes: zero init + 31-bit sentinel value, ExportNotFound safe)
    {
        const auto rSlot = K32::InvokeFlsAlloc(nullptr);
        ASSERT_TRUE(rSlot.has_value());
        ASSERT_NE(*rSlot, FLS_OUT_OF_INDEXES);
        ScopedFlsSlot fls(*rSlot);

        const auto rVal0 = K32::InvokeFlsGetValue2(fls.Get());
        if (rVal0.has_value())
        {
            EXPECT_EQ(*rVal0, nullptr);
            ExpectBoolTrue(
                K32::InvokeFlsSetValue(fls.Get(), std::bit_cast<void*>(std::uintptr_t{ 0x002468ACU })),
                "FlsSetValue[sentinel]");
            ExpectValEq(K32::InvokeFlsGetValue2(fls.Get()), std::bit_cast<void*>(std::uintptr_t{ 0x002468ACU }), "FlsGetValue2[sentinel]");
            ExpectBoolTrue(K32::InvokeFlsSetValue(fls.Get(), nullptr), "FlsSetValue[clear]");
        }
        else
        {
            EXPECT_EQ(rVal0.error().code, LoadErrorCode::ExportNotFound);
            const auto rVal2 = K32::InvokeFlsGetValue2(fls.Get());
            ASSERT_FALSE(rVal2.has_value());
            EXPECT_EQ(rVal2.error().code, LoadErrorCode::ExportNotFound);
        }
    }

    // E. DisableThreadProfiling (2 modes: live EnableThreadProfiling + DisableThreadProfiling, plus nullptr)
    {
        HANDLE perfHandle = nullptr;
        const auto rEn = K32::InvokeEnableThreadProfiling(::GetCurrentThread(), 0U, 0ULL, &perfHandle);
        ASSERT_TRUE(rEn.has_value());
        if (*rEn == ERROR_SUCCESS && perfHandle != nullptr)
        {
            ExpectWin32Ok(K32::InvokeDisableThreadProfiling(perfHandle), "DisableThreadProfiling[live]");
        }
        else
        {
            ExpectWin32Err(K32::InvokeDisableThreadProfiling(nullptr), "DisableThreadProfiling[fallback_null]");
        }
        ExpectWin32Err(K32::InvokeDisableThreadProfiling(nullptr), "DisableThreadProfiling[null]");
    }

    // F. LoadLibraryA/W, LoadLibraryExA/W, FreeLibrary, BasepMapModuleHandle (x2)
    {
        const auto rLA = K32::InvokeLoadLibraryA("version.dll");
        ASSERT_TRUE(rLA.has_value());
        ASSERT_NE(*rLA, nullptr);
        ExpectBoolTrue(K32::InvokeFreeLibrary(*rLA), "FreeLibrary[LoadLibraryA]");

        const auto rLW = K32::InvokeLoadLibraryW(L"version.dll");
        ASSERT_TRUE(rLW.has_value());
        ASSERT_NE(*rLW, nullptr);
        ExpectBoolTrue(K32::InvokeFreeLibrary(*rLW), "FreeLibrary[LoadLibraryW]");

        const auto rLExA = K32::InvokeLoadLibraryExA("version.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        ASSERT_TRUE(rLExA.has_value());
        ASSERT_NE(*rLExA, nullptr);
        ExpectBoolTrue(K32::InvokeFreeLibrary(*rLExA), "FreeLibrary[LoadLibraryExA]");

        const auto rLExW = K32::InvokeLoadLibraryExW(L"version.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        ASSERT_TRUE(rLExW.has_value());
        ASSERT_NE(*rLExW, nullptr);
        ExpectBoolTrue(K32::InvokeFreeLibrary(*rLExW), "FreeLibrary[LoadLibraryExW]");

        ExpectPtrNull(
            K32::InvokeLoadLibraryExW(L"cbnt_nonexistent_w4_dll_99999.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32),
            "LoadLibraryExW[missing]");
        ExpectBoolFalse(K32::InvokeFreeLibrary(nullptr), "FreeLibrary[null]");

        // BasepMapModuleHandle (x2+: null -> self exe, kernel32 -> kernel32, datafile -> null/self)
        ExpectValEq(K32::InvokeBasepMapModuleHandle(nullptr, 0), ::GetModuleHandleW(nullptr),
            "BasepMapModuleHandle[null_self]");
        HMODULE const k32Mod = ::GetModuleHandleW(L"kernel32.dll");
        ExpectValEq(K32::InvokeBasepMapModuleHandle(k32Mod, 0), k32Mod,
            "BasepMapModuleHandle[kernel32]");
    }

    // G. EndUpdateResourceA/W (x2 each: real PE copy discard + null handle)
    {
        Fix::ScopedTempDir dir(L"w4_k32_resupd");
        ASSERT_TRUE(dir.Valid());
        const std::wstring sysVer = System32DllPathW(L"version.dll");
        ASSERT_FALSE(sysVer.empty());

        const std::wstring peCopyA_W = dir.ChildPath(L"ver_upd_a.dll");
        const std::wstring peCopyW = dir.ChildPath(L"ver_upd_w.dll");
        ASSERT_NE(::CopyFileW(sysVer.c_str(), peCopyA_W.c_str(), FALSE), 0);
        ASSERT_NE(::CopyFileW(sysVer.c_str(), peCopyW.c_str(), FALSE), 0);
        static_cast<void>(::SetFileAttributesW(peCopyA_W.c_str(), FILE_ATTRIBUTE_NORMAL));
        static_cast<void>(::SetFileAttributesW(peCopyW.c_str(), FILE_ATTRIBUTE_NORMAL));
        const std::string peCopyA = WideToAnsi(peCopyA_W);
        ASSERT_FALSE(peCopyA.empty());

        const auto rBegA = K32::InvokeBeginUpdateResourceA(peCopyA.c_str(), FALSE);
        ASSERT_TRUE(rBegA.has_value());
        ASSERT_NE(*rBegA, nullptr);
        ExpectBoolTrue(K32::InvokeEndUpdateResourceA(*rBegA, TRUE), "EndUpdateResourceA[discard]");
        ExpectBoolFalse(K32::InvokeEndUpdateResourceA(nullptr, TRUE), "EndUpdateResourceA[null]");

        const auto rBegW = K32::InvokeBeginUpdateResourceW(peCopyW.c_str(), FALSE);
        ASSERT_TRUE(rBegW.has_value());
        ASSERT_NE(*rBegW, nullptr);
        ExpectBoolTrue(K32::InvokeEndUpdateResourceW(*rBegW, TRUE), "EndUpdateResourceW[discard]");
        ExpectBoolFalse(K32::InvokeEndUpdateResourceW(nullptr, TRUE), "EndUpdateResourceW[null]");
    }

    // H. All 12 EnumResource* APIs + LockResource (x2) + LoadStringBaseW / LoadStringBaseExW
    {
        const auto rDataMod = K32::InvokeLoadLibraryExW(
            L"version.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32 | LOAD_LIBRARY_AS_DATAFILE);
        ASSERT_TRUE(rDataMod.has_value());
        ScopedK32Module dataMod(*rDataMod);
        ASSERT_NE(dataMod.Get(), nullptr);

        constexpr std::uint32_t kResEnumFlags = RESOURCE_ENUM_LN | RESOURCE_ENUM_MUI;
        const char* const rtVerA = MakeIntResA(16U);
        const wchar_t* const rtVerW = MakeIntResW(16U);
        const char* const resId1A = MakeIntResA(1U);
        const wchar_t* const resId1W = MakeIntResW(1U);

        std::atomic<std::uint32_t> cTypesA{ 0U };
        ExpectBoolTrue(
            K32::InvokeEnumResourceTypesA(dataMod.Get(), std::bit_cast<void*>(&W4EnumResTypesA), static_cast<std::intptr_t>(PtrBits(&cTypesA))),
            "EnumResourceTypesA");
        EXPECT_GE(cTypesA.load(), 1U);

        std::atomic<std::uint32_t> cTypesW{ 0U };
        ExpectBoolTrue(
            K32::InvokeEnumResourceTypesW(dataMod.Get(), std::bit_cast<void*>(&W4EnumResTypesW), static_cast<std::intptr_t>(PtrBits(&cTypesW))),
            "EnumResourceTypesW");
        EXPECT_GE(cTypesW.load(), 1U);

        std::atomic<std::uint32_t> cTypesExA{ 0U };
        ExpectBoolTrue(
            K32::InvokeEnumResourceTypesExA(dataMod.Get(), std::bit_cast<void*>(&W4EnumResTypesA), static_cast<std::intptr_t>(PtrBits(&cTypesExA)), kResEnumFlags, 0U),
            "EnumResourceTypesExA");
        EXPECT_GE(cTypesExA.load(), 1U);

        std::atomic<std::uint32_t> cTypesExW{ 0U };
        ExpectBoolTrue(
            K32::InvokeEnumResourceTypesExW(dataMod.Get(), std::bit_cast<void*>(&W4EnumResTypesW), static_cast<std::intptr_t>(PtrBits(&cTypesExW)), kResEnumFlags, 0U),
            "EnumResourceTypesExW");
        EXPECT_GE(cTypesExW.load(), 1U);

        std::atomic<std::uint32_t> cNamesA{ 0U };
        ExpectBoolTrue(
            K32::InvokeEnumResourceNamesA(dataMod.Get(), rtVerA, std::bit_cast<void*>(&W4EnumResNamesA), static_cast<std::intptr_t>(PtrBits(&cNamesA))),
            "EnumResourceNamesA");
        EXPECT_GE(cNamesA.load(), 1U);

        std::atomic<std::uint32_t> cNamesW{ 0U };
        ExpectBoolTrue(
            K32::InvokeEnumResourceNamesW(dataMod.Get(), rtVerW, std::bit_cast<void*>(&W4EnumResNamesW), static_cast<std::intptr_t>(PtrBits(&cNamesW))),
            "EnumResourceNamesW");
        EXPECT_GE(cNamesW.load(), 1U);

        std::atomic<std::uint32_t> cNamesExA{ 0U };
        ExpectBoolTrue(
            K32::InvokeEnumResourceNamesExA(dataMod.Get(), rtVerA, std::bit_cast<void*>(&W4EnumResNamesA), static_cast<std::intptr_t>(PtrBits(&cNamesExA)), kResEnumFlags, 0U),
            "EnumResourceNamesExA");
        EXPECT_GE(cNamesExA.load(), 1U);

        std::atomic<std::uint32_t> cNamesExW{ 0U };
        ExpectBoolTrue(
            K32::InvokeEnumResourceNamesExW(dataMod.Get(), rtVerW, std::bit_cast<void*>(&W4EnumResNamesW), static_cast<std::intptr_t>(PtrBits(&cNamesExW)), kResEnumFlags, 0U),
            "EnumResourceNamesExW");
        EXPECT_GE(cNamesExW.load(), 1U);

        std::atomic<std::uint32_t> cLangsA{ 0U };
        ExpectBoolTrue(
            K32::InvokeEnumResourceLanguagesA(dataMod.Get(), rtVerA, resId1A, std::bit_cast<void*>(&W4EnumResLangsA), static_cast<std::intptr_t>(PtrBits(&cLangsA))),
            "EnumResourceLanguagesA");
        EXPECT_GE(cLangsA.load(), 1U);

        std::atomic<std::uint32_t> cLangsW{ 0U };
        ExpectBoolTrue(
            K32::InvokeEnumResourceLanguagesW(dataMod.Get(), rtVerW, resId1W, std::bit_cast<void*>(&W4EnumResLangsW), static_cast<std::intptr_t>(PtrBits(&cLangsW))),
            "EnumResourceLanguagesW");
        EXPECT_GE(cLangsW.load(), 1U);

        std::atomic<std::uint32_t> cLangsExA{ 0U };
        ExpectBoolTrue(
            K32::InvokeEnumResourceLanguagesExA(dataMod.Get(), rtVerA, resId1A, std::bit_cast<void*>(&W4EnumResLangsA), static_cast<std::intptr_t>(PtrBits(&cLangsExA)), kResEnumFlags, 0U),
            "EnumResourceLanguagesExA");
        EXPECT_GE(cLangsExA.load(), 1U);

        std::atomic<std::uint32_t> cLangsExW{ 0U };
        ExpectBoolTrue(
            K32::InvokeEnumResourceLanguagesExW(dataMod.Get(), rtVerW, resId1W, std::bit_cast<void*>(&W4EnumResLangsW), static_cast<std::intptr_t>(PtrBits(&cLangsExW)), kResEnumFlags, 0U),
            "EnumResourceLanguagesExW");
        EXPECT_GE(cLangsExW.load(), 1U);

        // LockResource (x2: real RT_VERSION resource + nullptr)
        const auto rFindRes = K32::InvokeFindResourceW(dataMod.Get(), resId1W, rtVerW);
        ASSERT_TRUE(rFindRes.has_value());
        ASSERT_NE(*rFindRes, nullptr);
        const auto rSizeRes = K32::InvokeSizeofResource(dataMod.Get(), *rFindRes);
        ASSERT_TRUE(rSizeRes.has_value());
        EXPECT_GT(*rSizeRes, 0U);
        const auto rLoadRes = K32::InvokeLoadResource(dataMod.Get(), *rFindRes);
        ASSERT_TRUE(rLoadRes.has_value());
        ASSERT_NE(*rLoadRes, nullptr);
        ExpectPtrNonNull(K32::InvokeLockResource(*rLoadRes), "LockResource[version_res]");
        ExpectPtrNull(K32::InvokeLockResource(nullptr), "LockResource[null]");

        // LoadStringBaseW / LoadStringBaseExW (read-only pointer mode cchBufferMax=0)
        void* strPtrW = nullptr;
        ExpectValEq(K32::InvokeLoadStringBaseW(dataMod.Get(), 0xFFFFU, &strPtrW, 0), 0U,
            "LoadStringBaseW[missing_id]");
        void* strPtrExW = nullptr;
        ExpectValEq(K32::InvokeLoadStringBaseExW(dataMod.Get(), 0xFFFFU, &strPtrExW, 0, nullptr), 0U,
            "LoadStringBaseExW[missing_id]");
    }
}

// ============================================================================
// 9. System Info, Locale, TimeZone, NLS, PSS, Elevation, & Read-Only Queries
// ============================================================================
TEST(Func_Wave4_Kernel32_Part1, SystemInfoLocaleTimeZoneNlsPssElevationAndQueries)
{
    // Warm up one-time process-global NLS / TimeZone / UI-language registry & section cache handles before strict leak check.
    {
        TIME_ZONE_INFORMATION warmTzi{};
        static_cast<void>(::GetTimeZoneInformationForYear(2025U, nullptr, &warmTzi));
        static_cast<void>(::GetSystemDefaultUILanguage());
        EXPECT_EQ(K32::InvokeNlsGetCacheUpdateCount().value(), K32::InvokeNlsGetCacheUpdateCount().value());
        EXPECT_EQ(K32::InvokeCheckAllowDecryptedRemoteDestinationPolicy().value(), K32::InvokeCheckAllowDecryptedRemoteDestinationPolicy().value());
        alignas(8) std::array<std::uint32_t, 32> warmCal{};
        ::CbNt::Testing::ExpectPtrNonNull(K32::InvokeGetEraNameCountedString(CAL_TAIWAN, PtrBits(warmCal.data()), 1, CAL_SERASTRING), "GetEraNameCountedString");
    }
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // A. Core system & locale queries
        ExpectValNe(K32::InvokeGetACP(), 0U, "GetACP");
        const auto rGrp = K32::InvokeGetActiveProcessorGroupCount();
        ASSERT_TRUE(rGrp.has_value());
        EXPECT_GE(*rGrp, 1U);

        ExpectValEq(K32::InvokeGetCurrentProcess(), ::GetCurrentProcess(), "GetCurrentProcess");

        PROCESSOR_NUMBER pn{};
        pn.Group = 0xFFFFU;
        ExpectVoidOk(K32::InvokeGetCurrentProcessorNumberEx(&pn), "GetCurrentProcessorNumberEx");
        EXPECT_LT(pn.Group, *rGrp);

        std::uint16_t numaNode = 0xFFFFU;
        ExpectBoolTrue(K32::InvokeGetNumaProcessorNodeEx(&pn, &numaNode), "GetNumaProcessorNodeEx");
        EXPECT_NE(numaNode, 0xFFFFU);

        // GetCurrentDirectoryA/W (size query + full fetch)
        const auto rCwdLenA = K32::InvokeGetCurrentDirectoryA(0U, nullptr);
        ASSERT_TRUE(rCwdLenA.has_value());
        EXPECT_GT(*rCwdLenA, 0U);
        std::vector<char> cwdA(static_cast<std::size_t>(*rCwdLenA) + 2U, '\0');
        const auto rCwdA = K32::InvokeGetCurrentDirectoryA(static_cast<std::uint32_t>(cwdA.size()), cwdA.data());
        ASSERT_TRUE(rCwdA.has_value());
        EXPECT_GT(*rCwdA, 0U);

        const auto rCwdLenW = K32::InvokeGetCurrentDirectoryW(0U, nullptr);
        ASSERT_TRUE(rCwdLenW.has_value());
        EXPECT_GT(*rCwdLenW, 0U);
        std::vector<wchar_t> cwdW(static_cast<std::size_t>(*rCwdLenW) + 2U, L'\0');
        const auto rCwdW = K32::InvokeGetCurrentDirectoryW(static_cast<std::uint32_t>(cwdW.size()), cwdW.data());
        ASSERT_TRUE(rCwdW.has_value());
        EXPECT_GT(*rCwdW, 0U);

        // GetProcessHeaps (size query + full list containing GetProcessHeap())
        const auto rHeapCnt = K32::InvokeGetProcessHeaps(0U, nullptr);
        ASSERT_TRUE(rHeapCnt.has_value());
        EXPECT_GE(*rHeapCnt, 1U);
        std::vector<HANDLE> heaps(static_cast<std::size_t>(*rHeapCnt) + 16U, nullptr);
        const auto rHeapGot = K32::InvokeGetProcessHeaps(static_cast<std::uint32_t>(heaps.size()), heaps.data());
        ASSERT_TRUE(rHeapGot.has_value());
        EXPECT_GE(*rHeapGot, 1U);

        std::uint32_t shutLevel = 0xFFFFFFFFU;
        std::uint32_t shutFlags = 0xFFFFFFFFU;
        ExpectBoolTrue(K32::InvokeGetProcessShutdownParameters(&shutLevel, &shutFlags),
            "GetProcessShutdownParameters");
        EXPECT_LE(shutLevel, 0x4FFU);

        STARTUPINFOA siA{};
        ExpectVoidOk(K32::InvokeGetStartupInfoA(&siA), "GetStartupInfoA");
        EXPECT_GE(siA.cb, sizeof(STARTUPINFOA));

        STARTUPINFOW siW{};
        ExpectVoidOk(K32::InvokeGetStartupInfoW(&siW), "GetStartupInfoW");
        EXPECT_GE(siW.cb, sizeof(STARTUPINFOW));

        const auto rDep = K32::InvokeGetSystemDEPPolicy();
        ASSERT_TRUE(rDep.has_value());
        EXPECT_LE(*rDep, 3U);

        ExpectValNe(K32::InvokeGetSystemDefaultLCID(), 0U, "GetSystemDefaultLCID");
        ExpectValNe(K32::InvokeGetSystemDefaultUILanguage(), 0U, "GetSystemDefaultUILanguage");
        ExpectValNe(K32::InvokeGetThreadLocale(), 0U, "GetThreadLocale");
        ExpectValNe(K32::InvokeGetThreadUILanguage(), 0U, "GetThreadUILanguage");
        ExpectValNe(K32::InvokeGetUserDefaultUILanguage(), 0U, "GetUserDefaultUILanguage");

        const auto rVer = K32::InvokeGetVersion();
        ASSERT_TRUE(rVer.has_value());
        EXPECT_GE(*rVer & 0xFFU, 6U);

        const auto rXst = K32::InvokeGetThreadEnabledXStateFeatures();
        if (rXst.has_value())
        {
            EXPECT_NE(*rXst, 0ULL);
        }
        else
        {
            EXPECT_EQ(rXst.error().code, LoadErrorCode::ExportNotFound);
        }

        ExpectValEq(K32::InvokeIsDebuggerPresent(), ::IsDebuggerPresent(), "IsDebuggerPresent[matches_win32]");
        ExpectValEq(K32::InvokeIsSystemResumeAutomatic(), ::IsSystemResumeAutomatic(), "IsSystemResumeAutomatic[matches_win32]");

        // B. GetThreadSelectorEntry (x2: x64 native rejects with ERROR_NOT_SUPPORTED; Win32 WoW64 emulates flat GDT)
        {
            LDT_ENTRY ldt1{};
            ::SetLastError(ERROR_SUCCESS);
            const auto rSel1 = K32::InvokeGetThreadSelectorEntry(::GetCurrentThread(), 0U, &ldt1);
            if constexpr (sizeof(void*) == 8U)
            {
                ExpectBoolFalse(rSel1, "GetThreadSelectorEntry[zero_sel_x64]");
                EXPECT_NE(::GetLastError(), static_cast<DWORD>(ERROR_SUCCESS));
            }
            else
            {
                ExpectBoolFlag(rSel1, "GetThreadSelectorEntry[zero_sel_x86]");
                if (rSel1.has_value() && *rSel1 == 0)
                {
                    EXPECT_NE(::GetLastError(), static_cast<DWORD>(ERROR_SUCCESS));
                }
            }

            LDT_ENTRY ldt2{};
            ::SetLastError(ERROR_SUCCESS);
            const auto rSel2 = K32::InvokeGetThreadSelectorEntry(BogusKernelHandle(), 0x23U, &ldt2);
            if constexpr (sizeof(void*) == 8U)
            {
                ExpectBoolFalse(rSel2, "GetThreadSelectorEntry[invalid_thread_x64]");
                EXPECT_NE(::GetLastError(), static_cast<DWORD>(ERROR_SUCCESS));
            }
            else
            {
                ExpectBoolFlag(rSel2, "GetThreadSelectorEntry[invalid_thread_x86]");
                if (rSel2.has_value() && *rSel2 == 0)
                {
                    EXPECT_NE(::GetLastError(), static_cast<DWORD>(ERROR_SUCCESS));
                }
            }
        }

        // C. TimeZone queries (works in both UTC CI runners and local timezones)
        {
            TIME_ZONE_INFORMATION tzi{};
            ExpectValIn(
                K32::InvokeGetTimeZoneInformation(&tzi),
                { TIME_ZONE_ID_UNKNOWN, TIME_ZONE_ID_STANDARD, TIME_ZONE_ID_DAYLIGHT },
                "GetTimeZoneInformation");

            TIME_ZONE_INFORMATION tziYear{};
            ExpectBoolTrue(K32::InvokeGetTimeZoneInformationForYear(2025U, nullptr, &tziYear),
                "GetTimeZoneInformationForYear[2025]");
        }

        // D. PssWalkMarkerCreate (+ RAII PssWalkMarkerFree; never pass nullptr out-param because it writes *out=0 first)
        {
            void* marker = nullptr;
            ExpectWin32Ok(K32::InvokePssWalkMarkerCreate(nullptr, &marker), "PssWalkMarkerCreate[ok]");
            ASSERT_NE(marker, nullptr);
            ScopedPssWalkMarker guard(marker);

            LocalPssAllocator failAlloc{ nullptr, &W4FailPssAlloc, &W4NoopPssFree };
            void* failMarker = std::bit_cast<void*>(std::uintptr_t{ 0x1U });
            ExpectValEq(
                K32::InvokePssWalkMarkerCreate(&failAlloc, &failMarker),
                static_cast<std::uint64_t>(ERROR_NOT_ENOUGH_MEMORY),
                "PssWalkMarkerCreate[oom_allocator]");
            EXPECT_EQ(failMarker, nullptr);
        }

        // E. GetExpandedNameW (x3: real uncompressed file, nonexistent file, and >262-char overflow path)
        //    Note: Windows 10/11 kernel32!GetExpandedNameW overwrites GetExpandedNameA's return value (1 or -7)
        //    with StringCchCopyA's S_OK (0) whenever GetExpandedNameA != -1, while >262-char wide paths fail
        //    RtlUnicodeStringToOemString directly and return -5 (LZERROR_GLOBALLOC).
        {
            Fix::ScopedTempDir dir(L"w4_k32_exp");
            ASSERT_TRUE(dir.Valid());
            Fix::ScopedTempFile f(dir, L"plain.txt", "uncompressed_text");
            ASSERT_TRUE(f.Valid());

            std::wstring srcMut = f.Path();
            std::array<wchar_t, MAX_PATH> expOut{};
            const auto rExp1 = K32::InvokeGetExpandedNameW(srcMut.data(), expOut.data());
            ASSERT_TRUE(rExp1.has_value());
            EXPECT_TRUE(*rExp1 == 0 || *rExp1 >= 1);
            EXPECT_NE(expOut[0], L'\0');
            EXPECT_NE(std::wstring_view(expOut.data()).find(L"plain.txt"), std::wstring_view::npos);

            std::wstring missingMut = dir.ChildPath(L"no_such_lz.tx_");
            std::array<wchar_t, MAX_PATH> expBad{};
            const auto rExp2 = K32::InvokeGetExpandedNameW(missingMut.data(), expBad.data());
            ASSERT_TRUE(rExp2.has_value());
            EXPECT_LE(*rExp2, 0);
            EXPECT_EQ(expBad[0], L'\0');

            std::wstring overLongMut(300U, L'a');
            std::array<wchar_t, MAX_PATH> expOver{};
            const auto rExp3 = K32::InvokeGetExpandedNameW(overLongMut.data(), expOver.data());
            ASSERT_TRUE(rExp3.has_value());
            EXPECT_LT(*rExp3, 0);
        }

        // F. NLS, Policy, Elevation, & Quirk queries
        {
            ExpectValEq(K32::InvokeConvertNLSDayOfWeekToWin32DayOfWeek(0U), 1U, "ConvertNLSDayOfWeek[mon]");
            ExpectValEq(K32::InvokeConvertNLSDayOfWeekToWin32DayOfWeek(6U), 0U, "ConvertNLSDayOfWeek[sun]");
            ExpectValEq(K32::InvokeConvertNLSDayOfWeekToWin32DayOfWeek(2U), 3U, "ConvertNLSDayOfWeek[wed]");

            // CAL_TAIWAN (4) looks up built-in zh-TW locale era data directly; zeroed calHdr is belt-and-suspenders.
            alignas(8) std::array<std::uint32_t, 32> calHdr{};
            ExpectPtrNonNull(
                K32::InvokeGetEraNameCountedString(CAL_TAIWAN, PtrBits(calHdr.data()), 1, CAL_SERASTRING),
                "GetEraNameCountedString[cal_taiwan]");

            const auto rNls1 = K32::InvokeNlsGetCacheUpdateCount();
            const auto rNls2 = K32::InvokeNlsGetCacheUpdateCount();
            ASSERT_TRUE(rNls1.has_value() && rNls2.has_value());
            EXPECT_GE(*rNls2, *rNls1);

            const auto rPol1 = K32::InvokeCheckAllowDecryptedRemoteDestinationPolicy();
            const auto rPol2 = K32::InvokeCheckAllowDecryptedRemoteDestinationPolicy();
            ASSERT_TRUE(rPol1.has_value() && rPol2.has_value());
            EXPECT_EQ(*rPol1, *rPol2);

            ExpectLowByteBoolFlag(K32::InvokeQuirkIsEnabledWorker(0), "QuirkIsEnabledWorker[0]");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 16);
    EXPECT_LE(handleGuard.DeltaGdi(), 0);
    EXPECT_LE(handleGuard.DeltaUser(), 0);

    // G. CheckElevation / CheckElevationEnabled (separate from handle delta due to first-call AppInfo/SxS caching)
    {
        std::int32_t elevEn1 = -1;
        std::int32_t elevEn2 = -1;
        ExpectWin32Ok(K32::InvokeCheckElevationEnabled(&elevEn1), "CheckElevationEnabled[1]");
        ExpectWin32Ok(K32::InvokeCheckElevationEnabled(&elevEn2), "CheckElevationEnabled[2]");
        EXPECT_EQ(elevEn1, elevEn2);
        EXPECT_TRUE(elevEn1 == 0 || elevEn1 == 1);

        std::wstring selfExe = CurrentExePathW();
        ASSERT_FALSE(selfExe.empty());
        std::int32_t flags1 = 0;
        std::int32_t out1 = 0;
        std::int32_t reason1 = 0;
        ExpectWin32Ok(
            K32::InvokeCheckElevation(selfExe.data(), &flags1, nullptr, &out1, &reason1),
            "CheckElevation[self_exe]");

        Fix::ScopedTempDir elevDir(L"w4_k32_elev");
        ASSERT_TRUE(elevDir.Valid());
        std::wstring missingExe = elevDir.ChildPath(L"no_such_elev.exe");
        std::int32_t flags2 = 0;
        std::int32_t out2 = 0;
        std::int32_t reason2 = 0;
        ExpectWin32Err(
            K32::InvokeCheckElevation(missingExe.data(), &flags2, nullptr, &out2, &reason2),
            "CheckElevation[missing_exe]");
    }
}

// ============================================================================
// 10. Child-Isolated Console, Process-Global, Basep, CtrlRoutine, & Fatal APIs
// ============================================================================
TEST(Func_Wave4_Kernel32_Part1, ChildIsolatedConsoleProcessGlobalBasepAndTerminatingApis)
{
    auto runOkChild = [](const char* spec) {
        const auto r = Fix::RunSelfChildProbe(spec, 20000U);
        ASSERT_TRUE(r.launched) << spec << " err=" << r.launchError << " out=" << r.output;
        EXPECT_FALSE(r.timedOut) << spec << " out=" << r.output;
        EXPECT_EQ(r.exitCode, 0U) << spec << " out=" << r.output;
    };

    auto runFatalAppExitChild = [](const char* spec) {
        const auto r = Fix::RunSelfChildProbe(spec, 20000U);
        ASSERT_TRUE(r.launched) << spec << " err=" << r.launchError << " out=" << r.output;
        EXPECT_FALSE(r.timedOut) << spec << " out=" << r.output;
        // FatalAppExitA/W terminate via ExitProcess(0); child returns sentinel 99 if API ever returned.
        EXPECT_NE(r.exitCode, 99U) << spec << " returned instead of terminating";
    };

    auto runTerminatingChild = [](const char* spec) {
        const auto r = Fix::RunSelfChildProbe(spec, 20000U);
        ASSERT_TRUE(r.launched) << spec << " err=" << r.launchError << " out=" << r.output;
        EXPECT_FALSE(r.timedOut) << spec << " out=" << r.output;
        EXPECT_NE(r.exitCode, 0U) << spec << " expected non-zero termination exit code";
        EXPECT_NE(r.exitCode, 99U) << spec << " returned instead of terminating";
    };

    runOkChild("w4_k32_p1_console");
    runOkChild("w4_k32_p1_proc_global");
    runOkChild("w4_k32_p1_process_apis");
    runOkChild("w4_k32_p1_basep_internals");
    runOkChild("w4_k32_p1_ctrl_routine");

    runFatalAppExitChild("w4_k32_p1_fatal_app_exit_a");
    runFatalAppExitChild("w4_k32_p1_fatal_app_exit_w");
    runTerminatingChild("w4_k32_p1_fatal_exit");
    runTerminatingChild("w4_k32_p1_failfast");
}
