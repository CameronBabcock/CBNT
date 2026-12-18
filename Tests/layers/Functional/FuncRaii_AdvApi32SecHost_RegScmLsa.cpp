/// @file FuncRaii_AdvApi32SecHost_RegScmLsa.cpp
/// @brief Strongly-typed RAII functional verification for `advapi32.dll` Registry (volatile HKCU CRUD,
///        two-phase queries, reflection, transacted/save/MUI, BaseReg/RemoteReg/PerfReg), Read-Only SCM
///        & Service enumeration/lock-status/boundaries, and LSA policy, lookup, privilege & secret APIs.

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

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace
{

namespace ADV = CbNt::Layers::AdvApi32;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectNtErr;
using CbNt::Testing::ExpectNtOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;
using CbNt::Testing::ExpectWin32Ok;

// ============================================================================
// Local ABI-matched structs, SEH RPC boundary guard & strict RAII guards
// ============================================================================
struct LocalValEntA
{
    char* ve_valuename;
    std::uint32_t ve_valuelen;
    std::uintptr_t ve_valueptr;
    std::uint32_t ve_type;
};

struct LocalValEntW
{
    wchar_t* ve_valuename;
    std::uint32_t ve_valuelen;
    std::uintptr_t ve_valueptr;
    std::uint32_t ve_type;
};

struct LocalLsaUnicodeString
{
    std::uint16_t length;
    std::uint16_t maximumLength;
    wchar_t* buffer;
};

struct LocalLsaObjectAttributes
{
    std::uint32_t length;
    HANDLE rootDirectory;
    LocalLsaUnicodeString* objectName;
    std::uint32_t attributes;
    void* securityDescriptor;
    void* securityQualityOfService;
};

class ScopedRegKey final
{
public:
    ScopedRegKey() noexcept = default;
    explicit ScopedRegKey(HKEY h) noexcept : m_h{ h } {}
    ~ScopedRegKey() noexcept { Reset(); }
    ScopedRegKey(const ScopedRegKey&) = delete;
    ScopedRegKey& operator=(const ScopedRegKey&) = delete;

    void Reset(HKEY h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectWin32Ok(ADV::InvokeRegCloseKey(m_h), "RegCloseKey[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] HKEY Get() const noexcept { return m_h; }

private:
    HKEY m_h{ nullptr };
};

class ScopedScHandle final
{
public:
    ScopedScHandle() noexcept = default;
    explicit ScopedScHandle(SC_HANDLE h) noexcept : m_h{ h } {}
    ~ScopedScHandle() noexcept { Reset(); }
    ScopedScHandle(const ScopedScHandle&) = delete;
    ScopedScHandle& operator=(const ScopedScHandle&) = delete;

    void Reset(SC_HANDLE h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectBoolTrue(ADV::InvokeCloseServiceHandle(m_h), "CloseServiceHandle[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] SC_HANDLE Get() const noexcept { return m_h; }

private:
    SC_HANDLE m_h{ nullptr };
};

class ScopedLsaPolicy final
{
public:
    ScopedLsaPolicy() noexcept = default;
    explicit ScopedLsaPolicy(void* h) noexcept : m_h{ h } {}
    ~ScopedLsaPolicy() noexcept { Reset(); }
    ScopedLsaPolicy(const ScopedLsaPolicy&) = delete;
    ScopedLsaPolicy& operator=(const ScopedLsaPolicy&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectNtOk(ADV::InvokeLsaClose(m_h), "LsaClose[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }

private:
    void* m_h{ nullptr };
};

class ScopedLsaMem final
{
public:
    ScopedLsaMem() noexcept = default;
    explicit ScopedLsaMem(void* p) noexcept : m_p{ p } {}
    ~ScopedLsaMem() noexcept { Reset(); }
    ScopedLsaMem(const ScopedLsaMem&) = delete;
    ScopedLsaMem& operator=(const ScopedLsaMem&) = delete;

    void Reset(void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectNtOk(ADV::InvokeLsaFreeMemory(m_p), "LsaFreeMemory[dtor]");
        }
        m_p = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_p; }

private:
    void* m_p{ nullptr };
};

bool RunRegRpcSeh(void(*tramp)(void*) noexcept, void* ctx, DWORD* outExCode) noexcept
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
bool RunRpcBoundaryGuard(Fn&& fn) noexcept
{
    auto thunk = [](void* p) noexcept { (*static_cast<Fn*>(p))(); };
    DWORD exCode = 0U;
    if (!RunRegRpcSeh(thunk, &fn, &exCode))
    {
        return false;
    }
    return exCode == 0U || exCode == 6U || exCode == 1722U || exCode == 1727U
        || exCode == 1775U || exCode == 1780U;
}

class ScopedTempHkcuKey final
{
public:
    explicit ScopedTempHkcuKey(const wchar_t* tag)
    {
        m_subPath = L"Software\\CbntTestTemp_";
        m_subPath += tag;
        m_subPath += L"_";
        m_subPath += std::to_wstring(::GetCurrentProcessId());
        m_subPath += L"_";
        m_subPath += std::to_wstring(::GetTickCount64());
        HKEY raw = nullptr;
        DWORD disp = 0U;
        if (::RegCreateKeyExW(
                HKEY_CURRENT_USER,
                m_subPath.c_str(),
                0U,
                nullptr,
                REG_OPTION_NON_VOLATILE,
                KEY_ALL_ACCESS,
                nullptr,
                &raw,
                &disp) == ERROR_SUCCESS)
        {
            m_h = raw;
        }
    }

    ~ScopedTempHkcuKey() noexcept
    {
        if (m_h != nullptr)
        {
            ::RegCloseKey(m_h);
            m_h = nullptr;
        }
        if (!m_subPath.empty())
        {
            ::RegDeleteTreeW(HKEY_CURRENT_USER, m_subPath.c_str());
        }
    }

    ScopedTempHkcuKey(const ScopedTempHkcuKey&) = delete;
    ScopedTempHkcuKey& operator=(const ScopedTempHkcuKey&) = delete;

    [[nodiscard]] bool Valid() const noexcept { return m_h != nullptr; }
    [[nodiscard]] HKEY Get() const noexcept { return m_h; }

private:
    std::wstring m_subPath;
    HKEY m_h{ nullptr };
};

HKEY InvalidRegKey() noexcept
{
    return std::bit_cast<HKEY>(static_cast<std::uintptr_t>(~static_cast<std::uintptr_t>(0U)));
}

} // namespace

// ============================================================================
// 1. Volatile HKCU Registry CRUD, Two-Phase Queries, Reflection & Base/Remote/PerfReg
// ============================================================================
TEST(Func_Raii_AdvApi32, RegistryVolatileCrudAndRpcBoundaries)
{
    // A. Live volatile HKCU key lifecycle with 2-phase sizing & zero residue
    Fix::ScopedVolatileRegKey root;
    ASSERT_TRUE(root.Valid());

    // RegOpenCurrentUser
    {
        HKEY rawCu = nullptr;
        ExpectWin32Ok(ADV::InvokeRegOpenCurrentUser(KEY_READ, &rawCu), "RegOpenCurrentUser[read]");
        ScopedRegKey cuGuard{ rawCu };
        EXPECT_NE(cuGuard.Get(), nullptr);
    }

    // RegDisableReflectionKey / RegEnableReflectionKey (drop_to_0: >= 2 calls each!)
    ExpectWin32Ok(ADV::InvokeRegDisableReflectionKey(root.Get()), "RegDisableReflectionKey[volatile]");
    ExpectWin32Ok(ADV::InvokeRegDisableReflectionKey(nullptr), "RegDisableReflectionKey[null]");
    ExpectWin32Ok(ADV::InvokeRegEnableReflectionKey(root.Get()), "RegEnableReflectionKey[volatile]");
    ExpectWin32Ok(ADV::InvokeRegEnableReflectionKey(nullptr), "RegEnableReflectionKey[null]");

    // ANSI subkey: RegCreateKeyExA -> RegSetValueA -> RegQueryValueA (2-phase) -> RegQueryValueExA (2-phase)
    //           -> RegGetValueA (2-phase) -> RegQueryMultipleValuesA (2-phase) -> RegOpenKeyA / RegOpenKeyExA
    //           -> RegEnumKeyA / RegEnumKeyExA -> RegCopyTreeA -> RegDeleteValueA / RegDeleteKeyA / RegDeleteKeyExA
    {
        HKEY rawSubA = nullptr;
        std::uint32_t dispA = 0U;
        ExpectWin32Ok(
            ADV::InvokeRegCreateKeyExA(root.Get(), "SubA", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &rawSubA, &dispA),
            "RegCreateKeyExA[SubA]");
        ScopedRegKey subA{ rawSubA };
        ASSERT_NE(subA.Get(), nullptr);

        ExpectWin32Ok(ADV::InvokeRegSetValueA(subA.Get(), nullptr, REG_SZ, "HelloRaiiA", 11U), "RegSetValueA[default]");
        const char extraA[] = "ExtraValA";
        ASSERT_EQ(::RegSetValueExA(subA.Get(), "ValA", 0U, REG_SZ, std::bit_cast<const BYTE*>(&extraA[0]), static_cast<DWORD>(sizeof(extraA))), ERROR_SUCCESS);

        // RegQueryValueA 2-phase
        std::int32_t cbDefA = 0;
        ExpectWin32Ok(ADV::InvokeRegQueryValueA(subA.Get(), nullptr, nullptr, &cbDefA), "RegQueryValueA[size]");
        ASSERT_GT(cbDefA, 0);
        std::vector<char> defBufA(static_cast<std::size_t>(cbDefA) + 1U, '\0');
        ExpectWin32Ok(ADV::InvokeRegQueryValueA(subA.Get(), nullptr, defBufA.data(), &cbDefA), "RegQueryValueA[fill]");
        EXPECT_STREQ(defBufA.data(), "HelloRaiiA");

        // RegQueryValueExA 2-phase
        std::uint32_t regType = 0U;
        std::uint32_t cbValA = 0U;
        ExpectWin32Ok(ADV::InvokeRegQueryValueExA(subA.Get(), "ValA", nullptr, &regType, nullptr, &cbValA), "RegQueryValueExA[size]");
        ASSERT_GT(cbValA, 0U);
        std::vector<std::uint8_t> valBufA(cbValA, 0U);
        ExpectWin32Ok(ADV::InvokeRegQueryValueExA(subA.Get(), "ValA", nullptr, &regType, valBufA.data(), &cbValA), "RegQueryValueExA[fill]");

        // RegGetValueA 2-phase
        std::uint32_t cbGetA = 0U;
        ExpectWin32Ok(ADV::InvokeRegGetValueA(root.Get(), "SubA", "ValA", RRF_RT_REG_SZ, &regType, nullptr, &cbGetA), "RegGetValueA[size]");
        ASSERT_GT(cbGetA, 0U);
        std::vector<char> getBufA(cbGetA, '\0');
        ExpectWin32Ok(ADV::InvokeRegGetValueA(root.Get(), "SubA", "ValA", RRF_RT_REG_SZ, &regType, getBufA.data(), &cbGetA), "RegGetValueA[fill]");
        EXPECT_STREQ(getBufA.data(), "ExtraValA");

        // RegQueryMultipleValuesA 2-phase
        char vnA[] = "ValA";
        LocalValEntA veA{ vnA, 0U, 0U, 0U };
        std::uint32_t cbMvA = 0U;
        ExpectWin32Err(ADV::InvokeRegQueryMultipleValuesA(subA.Get(), &veA, 1U, nullptr, &cbMvA), "RegQueryMultipleValuesA[size]");
        ASSERT_GT(cbMvA, 0U);
        std::vector<char> mvBufA(cbMvA, '\0');
        ExpectWin32Ok(ADV::InvokeRegQueryMultipleValuesA(subA.Get(), &veA, 1U, mvBufA.data(), &cbMvA), "RegQueryMultipleValuesA[fill]");

        // RegOpenKeyA & RegOpenKeyExA
        HKEY rawOpenA1 = nullptr;
        ExpectWin32Ok(ADV::InvokeRegOpenKeyA(root.Get(), "SubA", &rawOpenA1), "RegOpenKeyA[SubA]");
        ScopedRegKey openA1{ rawOpenA1 };
        HKEY rawOpenA2 = nullptr;
        ExpectWin32Ok(ADV::InvokeRegOpenKeyExA(root.Get(), "SubA", 0U, KEY_READ, &rawOpenA2), "RegOpenKeyExA[SubA]");
        ScopedRegKey openA2{ rawOpenA2 };

        // RegEnumKeyA & RegEnumKeyExA
        std::array<char, 64> enumNameA{};
        ExpectWin32Ok(ADV::InvokeRegEnumKeyA(root.Get(), 0U, enumNameA.data(), static_cast<std::uint32_t>(enumNameA.size())), "RegEnumKeyA[0]");
        std::uint32_t enumLenA = static_cast<std::uint32_t>(enumNameA.size());
        FILETIME ftA{};
        ExpectWin32Ok(ADV::InvokeRegEnumKeyExA(root.Get(), 0U, enumNameA.data(), &enumLenA, nullptr, nullptr, nullptr, &ftA), "RegEnumKeyExA[0]");

        // RegCopyTreeA into volatile CopyA
        HKEY rawCopyA = nullptr;
        ExpectWin32Ok(
            ADV::InvokeRegCreateKeyExA(root.Get(), "CopyA", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &rawCopyA, nullptr),
            "RegCreateKeyExA[CopyA]");
        ScopedRegKey copyA{ rawCopyA };
        ExpectWin32Ok(ADV::InvokeRegCopyTreeA(root.Get(), "SubA", copyA.Get()), "RegCopyTreeA[SubA]");
        ExpectWin32Ok(ADV::InvokeRegDeleteValueA(copyA.Get(), "ValA"), "RegDeleteValueA[ValA]");

        openA1.Reset();
        openA2.Reset();
        copyA.Reset();
        subA.Reset();
        ExpectWin32Ok(ADV::InvokeRegDeleteKeyA(root.Get(), "CopyA"), "RegDeleteKeyA[CopyA]");
        ExpectWin32Ok(ADV::InvokeRegDeleteKeyExA(root.Get(), "SubA", 0U, 0U), "RegDeleteKeyExA[SubA]");
    }

    // Wide subkey (non-volatile RAII HKCU root so legacy RegCreateKeyW works without ERROR_CHILD_MUST_BE_VOLATILE;
    // cleaned up completely via RegDeleteTreeW in ScopedTempHkcuKey dtor!):
    // RegCreateKeyW / RegCreateKeyExW -> RegSetValueW -> RegQueryValueW (2-phase) -> RegGetValueW (2-phase)
    // -> RegQueryMultipleValuesW (2-phase) -> RegQueryInfoKeyW -> RegEnumKeyW / RegEnumKeyExW / RegEnumValueW
    // -> RegOpenKeyW / RegOpenKeyExW -> RegCopyTreeW -> RegNotifyChangeKeyValue -> RegSetKeySecurity
    // -> RegDeleteValueW -> RegDeleteKeyExW / RegDeleteTreeW
    {
        ScopedTempHkcuKey nvRoot(L"RaiiRegW");
        ASSERT_TRUE(nvRoot.Valid());

        HKEY rawSubW = nullptr;
        std::uint32_t dispW = 0U;
        ExpectWin32Ok(
            ADV::InvokeRegCreateKeyExW(nvRoot.Get(), L"SubW", 0U, nullptr, REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, nullptr, &rawSubW, &dispW),
            "RegCreateKeyExW[SubW]");
        ScopedRegKey subW{ rawSubW };
        ASSERT_NE(subW.Get(), nullptr);

        HKEY rawChildW = nullptr;
        ExpectWin32Ok(ADV::InvokeRegCreateKeyW(subW.Get(), L"LeafW", &rawChildW), "RegCreateKeyW[LeafW]");
        ScopedRegKey childW{ rawChildW };

        ExpectWin32Ok(ADV::InvokeRegSetValueW(subW.Get(), nullptr, REG_SZ, L"HelloRaiiW", 22U), "RegSetValueW[default]");
        const wchar_t extraW[] = L"ExtraValW";
        ASSERT_EQ(::RegSetValueExW(subW.Get(), L"ValW", 0U, REG_SZ, std::bit_cast<const BYTE*>(&extraW[0]), static_cast<DWORD>(sizeof(extraW))), ERROR_SUCCESS);

        // RegQueryValueW 2-phase
        std::int32_t cbDefW = 0;
        ExpectWin32Ok(ADV::InvokeRegQueryValueW(subW.Get(), nullptr, nullptr, &cbDefW), "RegQueryValueW[size]");
        ASSERT_GT(cbDefW, 0);
        std::vector<wchar_t> defBufW(static_cast<std::size_t>(cbDefW / 2) + 2U, L'\0');
        ExpectWin32Ok(ADV::InvokeRegQueryValueW(subW.Get(), nullptr, defBufW.data(), &cbDefW), "RegQueryValueW[fill]");
        EXPECT_STREQ(defBufW.data(), L"HelloRaiiW");

        // RegGetValueW 2-phase
        std::uint32_t regTypeW = 0U;
        std::uint32_t cbGetW = 0U;
        ExpectWin32Ok(ADV::InvokeRegGetValueW(nvRoot.Get(), L"SubW", L"ValW", RRF_RT_REG_SZ, &regTypeW, nullptr, &cbGetW), "RegGetValueW[size]");
        ASSERT_GT(cbGetW, 0U);
        std::vector<wchar_t> getBufW(static_cast<std::size_t>(cbGetW / 2) + 2U, L'\0');
        ExpectWin32Ok(ADV::InvokeRegGetValueW(nvRoot.Get(), L"SubW", L"ValW", RRF_RT_REG_SZ, &regTypeW, getBufW.data(), &cbGetW), "RegGetValueW[fill]");
        EXPECT_STREQ(getBufW.data(), L"ExtraValW");

        // RegQueryMultipleValuesW 2-phase
        wchar_t vnW[] = L"ValW";
        LocalValEntW veW{ vnW, 0U, 0U, 0U };
        std::uint32_t cbMvW = 0U;
        ExpectWin32Err(ADV::InvokeRegQueryMultipleValuesW(subW.Get(), &veW, 1U, nullptr, &cbMvW), "RegQueryMultipleValuesW[size]");
        ASSERT_GT(cbMvW, 0U);
        std::vector<wchar_t> mvBufW(static_cast<std::size_t>(cbMvW / 2) + 2U, L'\0');
        ExpectWin32Ok(ADV::InvokeRegQueryMultipleValuesW(subW.Get(), &veW, 1U, mvBufW.data(), &cbMvW), "RegQueryMultipleValuesW[fill]");

        // RegQueryInfoKeyW
        std::uint32_t cSub = 0U;
        std::uint32_t cVal = 0U;
        FILETIME ftW{};
        ExpectWin32Ok(
            ADV::InvokeRegQueryInfoKeyW(subW.Get(), nullptr, nullptr, nullptr, &cSub, nullptr, nullptr, &cVal, nullptr, nullptr, nullptr, &ftW),
            "RegQueryInfoKeyW[SubW]");
        EXPECT_GE(cSub, 1U);
        EXPECT_GE(cVal, 2U);

        // RegEnumKeyW / RegEnumKeyExW / RegEnumValueW
        std::array<wchar_t, 64> enumNameW{};
        ExpectWin32Ok(ADV::InvokeRegEnumKeyW(subW.Get(), 0U, enumNameW.data(), static_cast<std::uint32_t>(enumNameW.size())), "RegEnumKeyW[0]");
        std::uint32_t enumLenW = static_cast<std::uint32_t>(enumNameW.size());
        ExpectWin32Ok(ADV::InvokeRegEnumKeyExW(subW.Get(), 0U, enumNameW.data(), &enumLenW, nullptr, nullptr, nullptr, &ftW), "RegEnumKeyExW[0]");

        std::array<wchar_t, 64> valNameW{};
        std::uint32_t valNameLen = static_cast<std::uint32_t>(valNameW.size());
        std::uint32_t valDataLen = 0U;
        ExpectWin32Ok(ADV::InvokeRegEnumValueW(subW.Get(), 0U, valNameW.data(), &valNameLen, nullptr, &regTypeW, nullptr, &valDataLen), "RegEnumValueW[0]");

        // RegOpenKeyW / RegOpenKeyExW
        HKEY rawOpenW1 = nullptr;
        ExpectWin32Ok(ADV::InvokeRegOpenKeyW(nvRoot.Get(), L"SubW", &rawOpenW1), "RegOpenKeyW[SubW]");
        ScopedRegKey openW1{ rawOpenW1 };
        HKEY rawOpenW2 = nullptr;
        ExpectWin32Ok(ADV::InvokeRegOpenKeyExW(nvRoot.Get(), L"SubW", 0U, KEY_READ, &rawOpenW2), "RegOpenKeyExW[SubW]");
        ScopedRegKey openW2{ rawOpenW2 };

        // RegNotifyChangeKeyValue (async with ScopedSyncEvent) + RegSetKeySecurity
        Fix::ScopedSyncEvent regEv(true, false);
        ASSERT_TRUE(regEv.Valid());
        ExpectWin32Ok(ADV::InvokeRegNotifyChangeKeyValue(subW.Get(), 1, REG_NOTIFY_CHANGE_LAST_SET, regEv.Get(), 1), "RegNotifyChangeKeyValue[async]");

        SECURITY_DESCRIPTOR regSd{};
        ASSERT_NE(::InitializeSecurityDescriptor(&regSd, SECURITY_DESCRIPTOR_REVISION), 0);
        ASSERT_NE(::SetSecurityDescriptorDacl(&regSd, TRUE, nullptr, FALSE), 0);
        ExpectWin32Ok(ADV::InvokeRegSetKeySecurity(subW.Get(), DACL_SECURITY_INFORMATION, &regSd), "RegSetKeySecurity[dacl]");

        // RegCopyTreeW -> RegDeleteValueW -> RegDeleteKeyExW -> RegDeleteTreeW
        HKEY rawCopyW = nullptr;
        ExpectWin32Ok(
            ADV::InvokeRegCreateKeyExW(nvRoot.Get(), L"CopyW", 0U, nullptr, REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, nullptr, &rawCopyW, nullptr),
            "RegCreateKeyExW[CopyW]");
        ScopedRegKey copyW{ rawCopyW };
        ExpectWin32Ok(ADV::InvokeRegCopyTreeW(nvRoot.Get(), L"SubW", copyW.Get()), "RegCopyTreeW[SubW]");
        ExpectWin32Ok(ADV::InvokeRegDeleteValueW(copyW.Get(), L"ValW"), "RegDeleteValueW[ValW]");

        childW.Reset();
        openW1.Reset();
        openW2.Reset();
        copyW.Reset();
        ExpectWin32Ok(ADV::InvokeRegDeleteKeyExW(subW.Get(), L"LeafW", 0U, 0U), "RegDeleteKeyExW[LeafW]");
        subW.Reset();
        ExpectWin32Ok(ADV::InvokeRegDeleteTreeW(nvRoot.Get(), L"CopyW"), "RegDeleteTreeW[CopyW]");
        ExpectWin32Ok(ADV::InvokeRegDeleteTreeW(nvRoot.Get(), L"SubW"), "RegDeleteTreeW[SubW]");
    }

    // B. Transacted, MUI, SaveKey boundaries (drop_to_0: RegDeleteKeyTransactedA/W >= 2 calls; drop_to_1 >= 1 call)
    {
        std::array<std::uint8_t, 32> extBuf{};
        ExpectWin32Err(ADV::InvokeRegDeleteKeyTransactedA(InvalidRegKey(), "CbntTxA", 0U, 0U, INVALID_HANDLE_VALUE, nullptr), "RegDeleteKeyTransactedA[inv1]");
        ExpectWin32Err(ADV::InvokeRegDeleteKeyTransactedA(InvalidRegKey(), "CbntTxA2", KEY_WOW64_64KEY, 0U, INVALID_HANDLE_VALUE, extBuf.data()), "RegDeleteKeyTransactedA[inv2]");
        ExpectWin32Err(ADV::InvokeRegDeleteKeyTransactedW(InvalidRegKey(), L"CbntTxW", 0U, 0U, INVALID_HANDLE_VALUE, nullptr), "RegDeleteKeyTransactedW[inv1]");
        ExpectWin32Err(ADV::InvokeRegDeleteKeyTransactedW(InvalidRegKey(), L"CbntTxW2", KEY_WOW64_64KEY, 0U, INVALID_HANDLE_VALUE, extBuf.data()), "RegDeleteKeyTransactedW[inv2]");

        HKEY hTx = nullptr;
        ExpectWin32Err(ADV::InvokeRegCreateKeyTransactedA(root.Get(), "TxA", 0U, nullptr, 0U, KEY_READ, nullptr, &hTx, nullptr, INVALID_HANDLE_VALUE, nullptr), "RegCreateKeyTransactedA[inv]");
        ExpectWin32Err(ADV::InvokeRegCreateKeyTransactedW(root.Get(), L"TxW", 0U, nullptr, 0U, KEY_READ, nullptr, &hTx, nullptr, INVALID_HANDLE_VALUE, nullptr), "RegCreateKeyTransactedW[inv]");
        ExpectWin32Err(ADV::InvokeRegOpenKeyTransactedA(root.Get(), "TxA", 0U, KEY_READ, &hTx, INVALID_HANDLE_VALUE, nullptr), "RegOpenKeyTransactedA[inv]");
        ExpectWin32Err(ADV::InvokeRegOpenKeyTransactedW(root.Get(), L"TxW", 0U, KEY_READ, &hTx, INVALID_HANDLE_VALUE, nullptr), "RegOpenKeyTransactedW[inv]");

        std::array<char, 64> muiA{};
        std::array<wchar_t, 64> muiW{};
        std::uint32_t muiCb = 0U;
        ExpectWin32Err(ADV::InvokeRegLoadMUIStringA(root.Get(), "MissingMuiA", muiA.data(), 64U, &muiCb, REG_MUI_STRING_TRUNCATE, nullptr), "RegLoadMUIStringA[missing]");
        ExpectWin32Err(ADV::InvokeRegLoadMUIStringW(root.Get(), L"MissingMuiW", muiW.data(), 128U, &muiCb, REG_MUI_STRING_TRUNCATE, nullptr), "RegLoadMUIStringW[missing]");

        ExpectWin32Err(ADV::InvokeRegSaveKeyA(InvalidRegKey(), "Z:\\cbnt_raii_none.hiv", nullptr), "RegSaveKeyA[inv]");
        ExpectWin32Err(ADV::InvokeRegSaveKeyW(InvalidRegKey(), L"Z:\\cbnt_raii_none.hiv", nullptr), "RegSaveKeyW[inv]");
        ExpectWin32Err(ADV::InvokeRegSaveKeyExA(InvalidRegKey(), "Z:\\cbnt_raii_none.hiv", nullptr, 2U), "RegSaveKeyExA[inv]");
        ExpectWin32Err(ADV::InvokeRegSaveKeyExW(InvalidRegKey(), L"Z:\\cbnt_raii_none.hiv", nullptr, 2U), "RegSaveKeyExW[inv]");
    }

    // C. BaseReg* (drop_to_0 & drop_to_1), SafeBaseReg*, RemoteReg* (SEH-guarded!) & PerfReg*
    {
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeBaseRegDeleteValue(0x41U, 1U), "BaseRegDeleteValue[a]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeBaseRegDeleteValue(0U, 0U), "BaseRegDeleteValue[0]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeBaseRegFlushKey(0x37U), "BaseRegFlushKey[7]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeBaseRegFlushKey(0x41U), "BaseRegFlushKey[a]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeBaseRegGetVersion(0x37U, 2U), "BaseRegGetVersion[7]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeBaseRegGetVersion(0x41U, 1U), "BaseRegGetVersion[a]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeBaseRegSetKeySecurity(0x37U, 2, 2U), "BaseRegSetKeySecurity[7]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeBaseRegSetKeySecurity(0x41U, 1, 1U), "BaseRegSetKeySecurity[a]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeBaseRegSetValue(0x37U, 2U, 2, 2U, 2), "BaseRegSetValue[7]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeBaseRegSetValue(0x41U, 1U, 1, 1U, 1), "BaseRegSetValue[a]"); }));

        // drop_to_1 BaseReg / SafeBaseReg / RemoteReg (distinct non-zero args)
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeBaseRegCreateKey(0x41U, 0U, 0U, 0, 0, 0U, 0U, 0U), "BaseRegCreateKey[a]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeBaseRegLoadKey(0x41U, 0U, 0U), "BaseRegLoadKey[a]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeBaseRegOpenKey(0x41U, 0U, 0, 0, 0U), "BaseRegOpenKey[a]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeBaseRegRestoreKey(0x41U, 0U, 0), "BaseRegRestoreKey[a]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeBaseRegUnLoadKey(0x41U, 0U), "BaseRegUnLoadKey[a]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeSafeBaseRegGetKeySecurity(0x41U, 1, 0U, 0U), "SafeBaseRegGetKeySecurity[a]"); }));

        std::array<std::uint8_t, 64> remCtx{};
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeRemoteRegQueryInfoKeyWrapper(remCtx.data(), 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U), "RemoteRegQueryInfoKeyWrapper[0]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeRemoteRegQueryInfoKeyWrapper(remCtx.data(), 1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U), "RemoteRegQueryInfoKeyWrapper[1]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeRemoteRegEnumKeyWrapper(1U, 1U, 0U, 0U, remCtx.data()), "RemoteRegEnumKeyWrapper[1]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeRemoteRegEnumValueWrapper(1U, 1U, 0U, 0U, 0U, 0U, 0U), "RemoteRegEnumValueWrapper[1]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeRemoteRegQueryMultipleValuesWrapper(1U, 0U, 1U, 0U, 0U), "RemoteRegQueryMultipleValuesWrapper[1]"); }));
        EXPECT_TRUE(RunRpcBoundaryGuard([&] { ExpectWin32Err(ADV::InvokeRemoteRegQueryValueWrapper(1U, 0U, 0U, 0U, 0U, 0U), "RemoteRegQueryValueWrapper[1]"); }));

        // PerfRegEnumValue (drop_to_0), PerfRegQueryValue (drop_to_0), PerfRegEnumKey (drop_to_1), PerfRegSetValue (drop_to_1)
        std::array<std::uint8_t, 64> perfBuf{};
        std::uint32_t pv1 = 64U;
        std::uint32_t pv2 = 64U;
        std::uint32_t pv3 = 64U;
        std::uint32_t pv4 = 64U;
        ExpectWin32Err(ADV::InvokePerfRegEnumValue(InvalidRegKey(), 0U, perfBuf.data(), &pv1, &pv2, perfBuf.data(), &pv3, &pv4), "PerfRegEnumValue[inv64]");
        pv1 = 32U;
        pv2 = 32U;
        ExpectWin32Err(ADV::InvokePerfRegEnumValue(InvalidRegKey(), 1U, perfBuf.data(), &pv1, &pv2, perfBuf.data(), &pv3, &pv4), "PerfRegEnumValue[inv32]");

        ExpectWin32Err(ADV::InvokePerfRegQueryValue(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "PerfRegQueryValue[null]");
        ExpectWin32Err(ADV::InvokePerfRegQueryValue(InvalidRegKey(), perfBuf.data(), &pv1, &pv2, perfBuf.data(), &pv3, &pv4), "PerfRegQueryValue[inv64]");

        std::array<std::uint16_t, 64> perfEnumW{};
        std::uint64_t perfFt = 0ULL;
        ExpectWin32Err(ADV::InvokePerfRegEnumKey(0U, 1U, perfEnumW.data(), 0U, nullptr, &perfFt), "PerfRegEnumKey[idx1]");
        wchar_t perfSetW[] = L"CbntPerfVal";
        ExpectWin32Err(ADV::InvokePerfRegSetValue(1, perfSetW, 0U, 0U, perfBuf.data(), 4U), "PerfRegSetValue[inv]");
    }
}

// ============================================================================
// 2. Read-Only SCM Enumeration, Two-Phase Queries, LockStatus & Boundaries
// ============================================================================
TEST(Func_Raii_AdvApi32, ScmReadOnlyTwoPhaseAndBoundaries)
{
    const auto rScm = ADV::InvokeOpenSCManagerW(
        nullptr,
        nullptr,
        SC_MANAGER_CONNECT | SC_MANAGER_ENUMERATE_SERVICE | SC_MANAGER_QUERY_LOCK_STATUS);
    ExpectPtrNonNull(rScm, "OpenSCManagerW[read_only]");
    ScopedScHandle scm{ *rScm };

    const auto rSvc = ADV::InvokeOpenServiceW(scm.Get(), L"EventLog", SERVICE_QUERY_CONFIG | SERVICE_QUERY_STATUS);
    ExpectPtrNonNull(rSvc, "OpenServiceW[EventLog]");
    ScopedScHandle svc{ *rSvc };

    // A. Two-phase QueryServiceConfigW / QueryServiceConfig2W / QueryServiceStatus / QueryServiceStatusEx
    {
        std::uint32_t cbNeeded = 0U;
        ExpectBoolFalse(ADV::InvokeQueryServiceConfigW(svc.Get(), nullptr, 0U, &cbNeeded), "QueryServiceConfigW[size]");
        ASSERT_GT(cbNeeded, 0U);
        std::vector<std::uint8_t> buf(cbNeeded, 0U);
        std::uint32_t cbOut = 0U;
        ExpectBoolTrue(
            ADV::InvokeQueryServiceConfigW(svc.Get(), std::bit_cast<QUERY_SERVICE_CONFIGW*>(buf.data()), static_cast<std::uint32_t>(buf.size()), &cbOut),
            "QueryServiceConfigW[fill]");

        cbNeeded = 0U;
        ExpectBoolFalse(ADV::InvokeQueryServiceConfig2W(svc.Get(), SERVICE_CONFIG_DESCRIPTION, nullptr, 0U, &cbNeeded), "QueryServiceConfig2W[size]");
        ASSERT_GT(cbNeeded, 0U);
        buf.assign(cbNeeded, 0U);
        ExpectBoolTrue(
            ADV::InvokeQueryServiceConfig2W(svc.Get(), SERVICE_CONFIG_DESCRIPTION, buf.data(), static_cast<std::uint32_t>(buf.size()), &cbOut),
            "QueryServiceConfig2W[fill]");

        SERVICE_STATUS st{};
        ExpectBoolTrue(ADV::InvokeQueryServiceStatus(svc.Get(), &st), "QueryServiceStatus[EventLog]");

        cbNeeded = 0U;
        ExpectBoolFalse(ADV::InvokeQueryServiceStatusEx(svc.Get(), 0U, nullptr, 0U, &cbNeeded), "QueryServiceStatusEx[size]");
        ASSERT_GT(cbNeeded, 0U);
        buf.assign(cbNeeded, 0U);
        ExpectBoolTrue(
            ADV::InvokeQueryServiceStatusEx(svc.Get(), 0U, buf.data(), static_cast<std::uint32_t>(buf.size()), &cbOut),
            "QueryServiceStatusEx[fill]");
    }

    // B. Two-phase QueryServiceLockStatusA/W (drop_to_0!) + LockServiceDatabase / UnlockServiceDatabase (drop_to_0!)
    {
        std::uint32_t cbNeeded = 0U;
        ExpectBoolFalse(ADV::InvokeQueryServiceLockStatusA(scm.Get(), nullptr, 0U, &cbNeeded), "QueryServiceLockStatusA[size]");
        ASSERT_GT(cbNeeded, 0U);
        std::vector<std::uint8_t> lockBufA(cbNeeded, 0U);
        std::uint32_t cbOut = 0U;
        ExpectBoolTrue(
            ADV::InvokeQueryServiceLockStatusA(scm.Get(), lockBufA.data(), static_cast<std::uint32_t>(lockBufA.size()), &cbOut),
            "QueryServiceLockStatusA[fill]");
        ExpectBoolFalse(ADV::InvokeQueryServiceLockStatusA(nullptr, nullptr, 0U, &cbOut), "QueryServiceLockStatusA[null]");

        cbNeeded = 0U;
        ExpectBoolFalse(ADV::InvokeQueryServiceLockStatusW(scm.Get(), nullptr, 0U, &cbNeeded), "QueryServiceLockStatusW[size]");
        ASSERT_GT(cbNeeded, 0U);
        std::vector<std::uint8_t> lockBufW(cbNeeded, 0U);
        ExpectBoolTrue(
            ADV::InvokeQueryServiceLockStatusW(scm.Get(), lockBufW.data(), static_cast<std::uint32_t>(lockBufW.size()), &cbOut),
            "QueryServiceLockStatusW[fill]");
        ExpectBoolFalse(ADV::InvokeQueryServiceLockStatusW(nullptr, nullptr, 0U, &cbOut), "QueryServiceLockStatusW[null]");

        // Never lock real SCM DB — verify null handle + read-only scm handle lacking SC_MANAGER_LOCK (ERROR_ACCESS_DENIED)
        ExpectPtrNull(ADV::InvokeLockServiceDatabase(nullptr), "LockServiceDatabase[null]");
        ExpectPtrNull(ADV::InvokeLockServiceDatabase(scm.Get()), "LockServiceDatabase[no_lock_right]");
        // UnlockServiceDatabase passes ScLock as an RPC context handle; nullptr triggers clean ERROR_INVALID_SERVICE_LOCK (1071)
        ::SetLastError(0U);
        ExpectBoolFalse(ADV::InvokeUnlockServiceDatabase(nullptr), "UnlockServiceDatabase[null1]");
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_SERVICE_LOCK));
        ::SetLastError(0U);
        ExpectBoolFalse(ADV::InvokeUnlockServiceDatabase(nullptr), "UnlockServiceDatabase[null2]");
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_SERVICE_LOCK));
    }

    // C. Two-phase EnumServicesStatusA/W / ExA/ExW + EnumServiceGroupW + GetServiceDisplayNameA/W + GetServiceKeyNameA
    {
        std::uint32_t cbNeeded = 0U;
        std::uint32_t retCnt = 0U;
        std::uint32_t resume = 0U;
        ExpectBoolFalse(ADV::InvokeEnumServicesStatusA(scm.Get(), SERVICE_WIN32, SERVICE_STATE_ALL, nullptr, 0U, &cbNeeded, &retCnt, &resume), "EnumServicesStatusA[size]");
        ASSERT_GT(cbNeeded, 0U);
        std::vector<std::uint8_t> enumBuf(cbNeeded + 4096U, 0U);
        resume = 0U;
        ExpectBoolTrue(ADV::InvokeEnumServicesStatusA(scm.Get(), SERVICE_WIN32, SERVICE_STATE_ALL, enumBuf.data(), static_cast<std::uint32_t>(enumBuf.size()), &cbNeeded, &retCnt, &resume), "EnumServicesStatusA[fill]");
        EXPECT_GT(retCnt, 0U);

        cbNeeded = 0U;
        resume = 0U;
        ExpectBoolFalse(ADV::InvokeEnumServicesStatusW(scm.Get(), SERVICE_WIN32, SERVICE_STATE_ALL, nullptr, 0U, &cbNeeded, &retCnt, &resume), "EnumServicesStatusW[size]");
        ASSERT_GT(cbNeeded, 0U);
        enumBuf.assign(cbNeeded + 4096U, 0U);
        resume = 0U;
        ExpectBoolTrue(
            ADV::InvokeEnumServicesStatusW(scm.Get(), SERVICE_WIN32, SERVICE_STATE_ALL, std::bit_cast<ENUM_SERVICE_STATUSW*>(enumBuf.data()), static_cast<std::uint32_t>(enumBuf.size()), &cbNeeded, &retCnt, &resume),
            "EnumServicesStatusW[fill]");

        cbNeeded = 0U;
        resume = 0U;
        ExpectBoolFalse(ADV::InvokeEnumServicesStatusExA(scm.Get(), 0U, SERVICE_WIN32, SERVICE_STATE_ALL, nullptr, 0U, &cbNeeded, &retCnt, &resume, nullptr), "EnumServicesStatusExA[size]");
        ASSERT_GT(cbNeeded, 0U);
        enumBuf.assign(cbNeeded + 4096U, 0U);
        resume = 0U;
        ExpectBoolTrue(ADV::InvokeEnumServicesStatusExA(scm.Get(), 0U, SERVICE_WIN32, SERVICE_STATE_ALL, enumBuf.data(), static_cast<std::uint32_t>(enumBuf.size()), &cbNeeded, &retCnt, &resume, nullptr), "EnumServicesStatusExA[fill]");

        cbNeeded = 0U;
        resume = 0U;
        ExpectBoolFalse(ADV::InvokeEnumServicesStatusExW(scm.Get(), 0U, SERVICE_WIN32, SERVICE_STATE_ALL, nullptr, 0U, &cbNeeded, &retCnt, &resume, nullptr), "EnumServicesStatusExW[size]");
        ASSERT_GT(cbNeeded, 0U);
        enumBuf.assign(cbNeeded + 4096U, 0U);
        resume = 0U;
        ExpectBoolTrue(ADV::InvokeEnumServicesStatusExW(scm.Get(), 0U, SERVICE_WIN32, SERVICE_STATE_ALL, enumBuf.data(), static_cast<std::uint32_t>(enumBuf.size()), &cbNeeded, &retCnt, &resume, nullptr), "EnumServicesStatusExW[fill]");

        cbNeeded = 0U;
        retCnt = 0U;
        ExpectBoolFalse(ADV::InvokeEnumServiceGroupW(nullptr, SERVICE_WIN32, SERVICE_STATE_ALL, nullptr, 0U, &cbNeeded, &retCnt, nullptr, nullptr), "EnumServiceGroupW[null]");

        // GetServiceDisplayNameA -> GetServiceKeyNameA (2-phase) + GetServiceDisplayNameW (2-phase)
        std::uint32_t cchDispA = 0U;
        ExpectBoolFalse(ADV::InvokeGetServiceDisplayNameA(scm.Get(), "EventLog", nullptr, &cchDispA), "GetServiceDisplayNameA[size]");
        ASSERT_GT(cchDispA, 0U);
        std::vector<char> dispA(static_cast<std::size_t>(cchDispA) + 1U, '\0');
        std::uint32_t cchDispAOut = cchDispA + 1U;
        ExpectBoolTrue(ADV::InvokeGetServiceDisplayNameA(scm.Get(), "EventLog", dispA.data(), &cchDispAOut), "GetServiceDisplayNameA[fill]");

        std::uint32_t cchKeyA = 0U;
        ExpectBoolFalse(ADV::InvokeGetServiceKeyNameA(scm.Get(), dispA.data(), nullptr, &cchKeyA), "GetServiceKeyNameA[size]");
        ASSERT_GT(cchKeyA, 0U);
        std::vector<char> keyA(static_cast<std::size_t>(cchKeyA) + 1U, '\0');
        std::uint32_t cchKeyAOut = cchKeyA + 1U;
        ExpectBoolTrue(ADV::InvokeGetServiceKeyNameA(scm.Get(), dispA.data(), keyA.data(), &cchKeyAOut), "GetServiceKeyNameA[fill]");

        std::uint32_t cchDispW = 0U;
        ExpectBoolFalse(ADV::InvokeGetServiceDisplayNameW(scm.Get(), L"EventLog", nullptr, &cchDispW), "GetServiceDisplayNameW[size]");
        ASSERT_GT(cchDispW, 0U);
        std::vector<wchar_t> dispW(static_cast<std::size_t>(cchDispW) + 1U, L'\0');
        std::uint32_t cchDispWOut = cchDispW + 1U;
        ExpectBoolTrue(ADV::InvokeGetServiceDisplayNameW(scm.Get(), L"EventLog", dispW.data(), &cchDispWOut), "GetServiceDisplayNameW[fill]");
    }

    // D. SCM drop_to_0 (I_ScQueryServiceConfig, Query*UserServiceName*) & drop_to_1 mutator/I_Sc* boundaries
    //    (SC_HANDLE & SERVICE_STATUS_HANDLE are RPC context handles; always pass nullptr, never ~0ULL which AVs in NdrClientCall2!)
    {
        std::array<std::uint8_t, 256> iscBuf{};
        ExpectWin32Err(ADV::InvokeI_ScQueryServiceConfig(nullptr, 0U, iscBuf.data()), "I_ScQueryServiceConfig[f0]");
        ExpectWin32Err(ADV::InvokeI_ScQueryServiceConfig(nullptr, 1U, iscBuf.data()), "I_ScQueryServiceConfig[f1]");

        // sechost!QueryLocalUserServiceName & QueryUserServiceName unconditionally write *pcchBuffer
        // on the ERROR_INVALID_PARAMETER exit path; always pass a valid pcchBuffer pointer.
        std::array<char, 64> uSvcA{};
        std::uint32_t uLen = 0U;
        ExpectWin32Err(ADV::InvokeQueryLocalUserServiceName(0U, nullptr, &uLen), "QueryLocalUserServiceName[null_name]");
        uLen = static_cast<std::uint32_t>(uSvcA.size());
        ExpectWin32Err(ADV::InvokeQueryLocalUserServiceName(0U, uSvcA.data(), &uLen), "QueryLocalUserServiceName[buf]");
        uLen = 0U;
        ExpectWin32Err(ADV::InvokeQueryUserServiceName(0U, 0U, 0, nullptr, &uLen), "QueryUserServiceName[null_name]");
        uLen = static_cast<std::uint32_t>(uSvcA.size());
        ExpectWin32Err(ADV::InvokeQueryUserServiceName(0U, 0U, 1, uSvcA.data(), &uLen), "QueryUserServiceName[buf]");
        std::array<wchar_t, 64> uSvcW{};
        uLen = 0U;
        ExpectWin32Err(ADV::InvokeQueryUserServiceNameForContext(nullptr, 0ULL, nullptr, nullptr), "QueryUserServiceNameForContext[null]");
        ExpectWin32Err(ADV::InvokeQueryUserServiceNameForContext(L"", 0ULL, uSvcW.data(), &uLen), "QueryUserServiceNameForContext[empty]");

        SERVICE_STATUS st{};
        SERVICE_DESCRIPTIONA descA{ nullptr };
        SERVICE_DESCRIPTIONW descW{ nullptr };
        ExpectBoolFalse(ADV::InvokeChangeServiceConfig2A(nullptr, 1U, &descA), "ChangeServiceConfig2A[null]");
        ExpectBoolFalse(ADV::InvokeChangeServiceConfig2W(nullptr, 1U, &descW), "ChangeServiceConfig2W[null]");
        ExpectBoolFalse(ADV::InvokeChangeServiceConfigA(nullptr, SERVICE_NO_CHANGE, SERVICE_NO_CHANGE, SERVICE_NO_CHANGE, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "ChangeServiceConfigA[null]");
        ExpectBoolFalse(ADV::InvokeChangeServiceConfigW(nullptr, SERVICE_NO_CHANGE, SERVICE_NO_CHANGE, SERVICE_NO_CHANGE, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "ChangeServiceConfigW[null]");
        ExpectBoolFalse(ADV::InvokeControlService(nullptr, SERVICE_CONTROL_INTERROGATE, &st), "ControlService[null]");
        ExpectBoolFalse(ADV::InvokeControlServiceExA(nullptr, SERVICE_CONTROL_INTERROGATE, 1U, nullptr), "ControlServiceExA[null]");
        ExpectBoolFalse(ADV::InvokeControlServiceExW(nullptr, SERVICE_CONTROL_INTERROGATE, 1U, nullptr), "ControlServiceExW[null]");
        ExpectPtrNull(ADV::InvokeCreateServiceA(nullptr, "CbntNone", "CbntNone", 0U, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "CreateServiceA[null]");
        ExpectPtrNull(ADV::InvokeCreateServiceW(nullptr, L"CbntNone", L"CbntNone", 0U, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "CreateServiceW[null]");
        ExpectBoolFalse(ADV::InvokeCreateServiceEx(nullptr, L"CbntNone", L"CbntNone", 0U, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "CreateServiceEx[null]");
        ExpectBoolFalse(ADV::InvokeDeleteService(nullptr), "DeleteService[null]");
        ExpectWin32Err(ADV::InvokeNotifyServiceStatusChange(nullptr, SERVICE_NOTIFY_RUNNING, nullptr), "NotifyServiceStatusChange[null]");
        ExpectWin32Err(ADV::InvokeNotifyServiceStatusChangeA(nullptr, SERVICE_NOTIFY_RUNNING, nullptr), "NotifyServiceStatusChangeA[null]");
        ExpectWin32Err(ADV::InvokeNotifyServiceStatusChangeW(nullptr, SERVICE_NOTIFY_RUNNING, nullptr), "NotifyServiceStatusChangeW[null]");
        ExpectBoolFalse(ADV::InvokeSetServiceBits(nullptr, 1U, 0, 0), "SetServiceBits[null]");
        ExpectBoolFalse(ADV::InvokeSetServiceStatus(nullptr, &st), "SetServiceStatus[null]");
        ExpectBoolFalse(ADV::InvokeStartServiceA(nullptr, 0U, nullptr), "StartServiceA[null]");
        ExpectBoolFalse(ADV::InvokeStartServiceW(nullptr, 0U, nullptr), "StartServiceW[null]");
        ExpectValEq(ADV::InvokeWaitServiceState(nullptr, SERVICE_NOTIFY_RUNNING, 0U, nullptr), 0ULL, "WaitServiceState[null]");

        ExpectWin32Err(ADV::InvokeI_QueryTagInformation(0U, 1U, 0U), "I_QueryTagInformation[f1]");
        std::array<std::uint8_t, 16> g1{};
        std::array<std::uint8_t, 16> g2{};
        ExpectWin32Err(ADV::InvokeI_ScGetCurrentGroupStateW(L"CBNT_RAII_NO_GROUP", g1.data(), g2.data()), "I_ScGetCurrentGroupStateW[missing]");
        ExpectVoidOk(ADV::InvokeI_ScIsSecurityProcess(), "I_ScIsSecurityProcess[call2]");
        ExpectBoolFalse(ADV::InvokeI_ScSetServiceBitsA(nullptr, 1U, 0, 0, nullptr), "I_ScSetServiceBitsA[f1]");
        ExpectValEq(ADV::InvokeI_ScSetServiceBitsW(nullptr, 1U, 0, 0, nullptr), 0ULL, "I_ScSetServiceBitsW[f1]");
    }
}

// ============================================================================
// 3. LSA Read-Only Policy, SID/Name/Privilege Lookups, ARSO/DeviceReg & Boundaries
// ============================================================================
TEST(Func_Raii_AdvApi32, LsaPolicyLookupsAndBoundaries)
{
    // A. Live read-only LSA policy + LsaLookupNames/2 (d0!) + LsaLookupSids/2 (d0!) + Privilege & Domain Queries
    DWORD cbWorld = SECURITY_MAX_SID_SIZE;
    std::vector<std::uint8_t> worldSid(cbWorld, 0U);
    ASSERT_NE(::CreateWellKnownSid(WinWorldSid, nullptr, worldSid.data(), &cbWorld), 0);
    worldSid.resize(cbWorld);

    LocalLsaObjectAttributes oa{};
    oa.length = sizeof(oa);
    void* rawPol = nullptr;
    ExpectNtOk(
        ADV::InvokeLsaOpenPolicy(
            nullptr,
            &oa,
            0x00000001U /*VIEW_LOCAL_INFORMATION*/ | 0x00000800U /*LOOKUP_NAMES*/ | static_cast<std::uint32_t>(READ_CONTROL),
            &rawPol),
        "LsaOpenPolicy[live]");
    ScopedLsaPolicy pol{ rawPol };
    ASSERT_NE(pol.Get(), nullptr);

    {
        void* pPrimDom = nullptr;
        ExpectNtOk(ADV::InvokeLsaQueryInformationPolicy(pol.Get(), 3U /*PolicyPrimaryDomainInformation*/, &pPrimDom), "LsaQueryInformationPolicy[prim]");
        ScopedLsaMem primGuard{ pPrimDom };

        void* pPolSd = nullptr;
        ExpectNtOk(ADV::InvokeLsaQuerySecurityObject(pol.Get(), OWNER_SECURITY_INFORMATION, &pPolSd), "LsaQuerySecurityObject[owner]");
        ScopedLsaMem polSdGuard{ pPolSd };

        // LsaLookupNames / LsaLookupNames2 (drop_to_0!): live positive + null negative
        wchar_t evStr[] = L"Everyone";
        LocalLsaUnicodeString luEv{ static_cast<std::uint16_t>(8U * sizeof(wchar_t)), static_cast<std::uint16_t>(9U * sizeof(wchar_t)), evStr };
        void* refDom1 = nullptr;
        void* sids1 = nullptr;
        ExpectNtOk(ADV::InvokeLsaLookupNames(pol.Get(), 1U, &luEv, &refDom1, &sids1), "LsaLookupNames[Everyone]");
        ScopedLsaMem rG1{ refDom1 };
        ScopedLsaMem sG1{ sids1 };
        ExpectNtErr(ADV::InvokeLsaLookupNames(nullptr, 0U, nullptr, nullptr, nullptr), "LsaLookupNames[null]");

        void* refDom2 = nullptr;
        void* sids2 = nullptr;
        ExpectNtOk(ADV::InvokeLsaLookupNames2(pol.Get(), 0U, 1U, &luEv, &refDom2, &sids2), "LsaLookupNames2[Everyone]");
        ScopedLsaMem rG2{ refDom2 };
        ScopedLsaMem sG2{ sids2 };
        ExpectNtErr(ADV::InvokeLsaLookupNames2(nullptr, 0U, 0U, nullptr, nullptr, nullptr), "LsaLookupNames2[null]");

        // LsaLookupSids / LsaLookupSids2 (drop_to_0!): live positive + null negative
        void* sidArr[1] = { worldSid.data() };
        void* refDom3 = nullptr;
        void* names3 = nullptr;
        ExpectNtOk(ADV::InvokeLsaLookupSids(pol.Get(), 1U, sidArr, &refDom3, &names3), "LsaLookupSids[world]");
        ScopedLsaMem rG3{ refDom3 };
        ScopedLsaMem nG3{ names3 };
        ExpectNtErr(ADV::InvokeLsaLookupSids(nullptr, 0U, nullptr, nullptr, nullptr), "LsaLookupSids[null]");

        void* refDom4 = nullptr;
        void* names4 = nullptr;
        ExpectNtOk(ADV::InvokeLsaLookupSids2(pol.Get(), 0U, 1U, sidArr, &refDom4, &names4), "LsaLookupSids2[world]");
        ScopedLsaMem rG4{ refDom4 };
        ScopedLsaMem nG4{ names4 };
        ExpectNtErr(ADV::InvokeLsaLookupSids2(nullptr, 0U, 0U, nullptr, nullptr, nullptr), "LsaLookupSids2[null]");

        // LsaLookupPrivilegeValue / Name / DisplayName (live positive!)
        wchar_t privStr[] = L"SeChangeNotifyPrivilege";
        LocalLsaUnicodeString luPriv{ static_cast<std::uint16_t>(23U * sizeof(wchar_t)), static_cast<std::uint16_t>(24U * sizeof(wchar_t)), privStr };
        LUID privLuid{};
        ExpectNtOk(ADV::InvokeLsaLookupPrivilegeValue(pol.Get(), &luPriv, &privLuid), "LsaLookupPrivilegeValue[SeChangeNotify]");
        void* privNameOut = nullptr;
        ExpectNtOk(ADV::InvokeLsaLookupPrivilegeName(pol.Get(), &privLuid, &privNameOut), "LsaLookupPrivilegeName[SeChangeNotify]");
        ScopedLsaMem pnGuard{ privNameOut };
        void* privDispOut = nullptr;
        std::int16_t privLang = 0;
        ExpectNtOk(ADV::InvokeLsaLookupPrivilegeDisplayName(pol.Get(), &luPriv, &privDispOut, &privLang), "LsaLookupPrivilegeDisplayName[SeChangeNotify]");
        ScopedLsaMem pdGuard{ privDispOut };
    }

    // B. LsaGetUserName + LsaGetRemoteUserName (d0) + LsaGetDeviceRegistrationInfo (d0) + LsaIsUserArsoAllowed (d0)
    {
        void* uName = nullptr;
        void* dName = nullptr;
        ExpectNtOk(ADV::InvokeLsaGetUserName(&uName, &dName), "LsaGetUserName[live]");
        ScopedLsaMem uG{ uName };
        ScopedLsaMem dG{ dName };

        void* remUser1 = nullptr;
        void* remDom1 = nullptr;
        ExpectNtOk(ADV::InvokeLsaGetRemoteUserName(nullptr, &remUser1, &remDom1), "LsaGetRemoteUserName[local_both]");
        ScopedLsaMem ruG1{ remUser1 };
        ScopedLsaMem rdG1{ remDom1 };

        void* remUser2 = nullptr;
        ExpectNtOk(ADV::InvokeLsaGetRemoteUserName(nullptr, &remUser2, nullptr), "LsaGetRemoteUserName[local_user_only]");
        ScopedLsaMem ruG2{ remUser2 };

        void* devRegInfo = nullptr;
        ExpectNtOk(ADV::InvokeLsaGetDeviceRegistrationInfo(&devRegInfo), "LsaGetDeviceRegistrationInfo[live]");
        ScopedLsaMem devRegGuard{ devRegInfo };
        ExpectNtErr(ADV::InvokeLsaGetDeviceRegistrationInfo(nullptr), "LsaGetDeviceRegistrationInfo[null]");

        std::uint32_t arso1 = 0U;
        ExpectValEq(ADV::InvokeLsaIsUserArsoAllowed(&arso1), 0ULL, "LsaIsUserArsoAllowed[call1]");
        std::uint32_t arso2 = 1U;
        ExpectValEq(ADV::InvokeLsaIsUserArsoAllowed(&arso2), 0ULL, "LsaIsUserArsoAllowed[call2]");
    }

    // C. Remaining LSA drop_to_0 (>= 2 calls each) & drop_to_1 (>= 1 call each) boundaries
    {
        std::array<std::uint64_t, 8> fakePol{};
        std::uint32_t enumCtx = 0U;
        std::uint32_t cntRet = 0U;
        void* outBuf = nullptr;

        ExpectNtErr(ADV::InvokeLsaEnumerateTrustedDomains(nullptr, nullptr, nullptr, 0U, nullptr), "LsaEnumerateTrustedDomains[null]");
        ExpectNtErr(ADV::InvokeLsaEnumerateTrustedDomains(fakePol.data(), &enumCtx, &outBuf, 0U, &cntRet), "LsaEnumerateTrustedDomains[fake]");
        ExpectNtErr(ADV::InvokeLsaEnumerateTrustedDomainsEx(nullptr, nullptr, nullptr, 0U, nullptr), "LsaEnumerateTrustedDomainsEx[null]");
        ExpectNtErr(ADV::InvokeLsaEnumerateTrustedDomainsEx(fakePol.data(), &enumCtx, &outBuf, 0U, &cntRet), "LsaEnumerateTrustedDomainsEx[fake]");

        std::array<std::uint16_t, 32> credW{};
        std::array<std::uint8_t, 64> ctxBuf{};
        void* icRef = nullptr;
        void* icOut = nullptr;
        std::uint32_t icU32 = 0U;
        ExpectNtErr(ADV::InvokeLsaICLookupSids(nullptr, 0U, nullptr, nullptr, nullptr, 0, 0, 0U, nullptr), "LsaICLookupSids[null]");
        ExpectNtErr(ADV::InvokeLsaICLookupSids(nullptr, 0U, ctxBuf.data(), &icRef, &icOut, 0, 0, 0U, &icU32), "LsaICLookupSids[empty]");
        ExpectNtErr(ADV::InvokeLsaICLookupSidsWithCreds(nullptr, nullptr, 0U, 0U, nullptr, 0U, 0, 0U, nullptr, nullptr, 0, nullptr), "LsaICLookupSidsWithCreds[null]");
        ExpectNtErr(ADV::InvokeLsaICLookupSidsWithCreds(L"", credW.data(), 0U, 0U, ctxBuf.data(), 0U, 0, 0U, &icRef, &icOut, 0, &icU32), "LsaICLookupSidsWithCreds[empty]");

        ExpectNtErr(ADV::InvokeLsaManageSidNameMapping(0U, 0U, nullptr), "LsaManageSidNameMapping[null]");
        ExpectNtErr(ADV::InvokeLsaManageSidNameMapping(0xFFFFFFFFU, 0U, ctxBuf.data()), "LsaManageSidNameMapping[inv]");

        void* scePol = nullptr;
        ExpectNtErr(ADV::InvokeLsaOpenPolicySce(ctxBuf.data(), &oa, 1U, &scePol), "LsaOpenPolicySce[f1]");
        ExpectNtErr(ADV::InvokeLsaOpenPolicySce(ctxBuf.data(), &oa, 0xFFFFFFFFU, &scePol), "LsaOpenPolicySce[fall]");

        ExpectNtErr(ADV::InvokeLsaPurgeLocalSystemAccessTable(), "LsaPurgeLocalSystemAccessTable[call1]");
        ExpectNtErr(ADV::InvokeLsaPurgeLocalSystemAccessTable(), "LsaPurgeLocalSystemAccessTable[call2]");

        void* capIn[1]{ nullptr };
        ExpectNtErr(ADV::InvokeLsaQueryCAPs(nullptr, 0U, nullptr, &cntRet), "LsaQueryCAPs[null]");
        ExpectNtErr(ADV::InvokeLsaQueryCAPs(capIn, 0U, &outBuf, &cntRet), "LsaQueryCAPs[empty]");

        ExpectNtErr(ADV::InvokeLsaQueryForestTrustInformation(nullptr, nullptr, nullptr), "LsaQueryForestTrustInformation[null]");
        ExpectNtErr(ADV::InvokeLsaQueryForestTrustInformation(fakePol.data(), ctxBuf.data(), &outBuf), "LsaQueryForestTrustInformation[fake]");
        ExpectNtErr(ADV::InvokeLsaQueryForestTrustInformation2(nullptr, nullptr, 0U, nullptr), "LsaQueryForestTrustInformation2[null]");
        ExpectNtErr(ADV::InvokeLsaQueryForestTrustInformation2(fakePol.data(), ctxBuf.data(), 0U, &outBuf), "LsaQueryForestTrustInformation2[fake]");

        std::uint32_t sysAcc = 0U;
        ExpectNtErr(ADV::InvokeLsaQueryLocalSystemAccess(worldSid.data(), &sysAcc), "LsaQueryLocalSystemAccess[world]");
        ExpectNtErr(ADV::InvokeLsaQueryLocalSystemAccess(ctxBuf.data(), &sysAcc), "LsaQueryLocalSystemAccess[empty]");
        ExpectNtErr(ADV::InvokeLsaQueryLocalSystemAccessAll(&outBuf), "LsaQueryLocalSystemAccessAll[call1]");
        ExpectNtErr(ADV::InvokeLsaQueryLocalSystemAccessAll(&icOut), "LsaQueryLocalSystemAccessAll[call2]");

        // drop_to_1 LSA boundaries (LSA_HANDLE is dereferenced at [handle+8]; pass nullptr for clean STATUS_INVALID_HANDLE!)
        void* hTmp = nullptr;
        QUOTA_LIMITS ql{};
        LARGE_INTEGER t1{};
        LARGE_INTEGER t2{};
        LUID badLuid{ 0x1234U, 0 };
        ExpectNtErr(ADV::InvokeLsaAddAccountRights(nullptr, worldSid.data(), nullptr, 0U), "LsaAddAccountRights[null]");
        ExpectNtErr(ADV::InvokeLsaAddPrivilegesToAccount(nullptr, nullptr), "LsaAddPrivilegesToAccount[null]");
        ExpectNtErr(ADV::InvokeLsaClearAuditLog(nullptr), "LsaClearAuditLog[null]");
        ExpectNtErr(ADV::InvokeLsaCreateAccount(nullptr, worldSid.data(), 0U, &hTmp), "LsaCreateAccount[null]");
        ExpectNtErr(ADV::InvokeLsaCreateSecret(nullptr, nullptr, 0U, &hTmp), "LsaCreateSecret[null]");
        ExpectNtErr(ADV::InvokeLsaCreateTrustedDomain(nullptr, nullptr, 0U, &hTmp), "LsaCreateTrustedDomain[null]");
        ExpectNtErr(ADV::InvokeLsaCreateTrustedDomainEx(nullptr, nullptr, nullptr, 0U, &hTmp), "LsaCreateTrustedDomainEx[null]");
        ExpectNtErr(ADV::InvokeLsaDelete(nullptr), "LsaDelete[null]");
        ExpectNtErr(ADV::InvokeLsaDeleteTrustedDomain(nullptr, worldSid.data()), "LsaDeleteTrustedDomain[null]");
        ExpectNtErr(ADV::InvokeLsaEnumerateAccountRights(nullptr, worldSid.data(), &outBuf, &cntRet), "LsaEnumerateAccountRights[null]");
        ExpectNtErr(ADV::InvokeLsaEnumerateAccounts(nullptr, &enumCtx, &outBuf, 0U, &cntRet), "LsaEnumerateAccounts[null]");
        ExpectNtErr(ADV::InvokeLsaEnumerateAccountsWithUserRight(nullptr, nullptr, &outBuf, &cntRet), "LsaEnumerateAccountsWithUserRight[null]");
        ExpectNtErr(ADV::InvokeLsaEnumeratePrivileges(nullptr, &enumCtx, &outBuf, 0U, &cntRet), "LsaEnumeratePrivileges[null]");
        ExpectNtErr(ADV::InvokeLsaEnumeratePrivilegesOfAccount(nullptr, &outBuf), "LsaEnumeratePrivilegesOfAccount[null]");
        void** capIds = nullptr;
        ExpectNtErr(ADV::InvokeLsaGetAppliedCAPIDs(nullptr, &capIds, nullptr), "LsaGetAppliedCAPIDs[null_cnt]");
        ExpectNtErr(ADV::InvokeLsaGetQuotasForAccount(nullptr, &ql), "LsaGetQuotasForAccount[null]");
        ExpectNtErr(ADV::InvokeLsaGetSystemAccessAccount(nullptr, &sysAcc), "LsaGetSystemAccessAccount[null]");
        ExpectNtErr(ADV::InvokeLsaICLookupNames(nullptr, 0, 0U, nullptr, &icRef, &icOut, 0, 0, 0U, nullptr), "LsaICLookupNames[null]");
        ExpectNtErr(ADV::InvokeLsaOpenAccount(nullptr, worldSid.data(), 0U, &hTmp), "LsaOpenAccount[null]");
        ExpectNtErr(ADV::InvokeLsaOpenSecret(nullptr, nullptr, 0U, &hTmp), "LsaOpenSecret[null]");
        ExpectNtErr(ADV::InvokeLsaOpenTrustedDomain(nullptr, worldSid.data(), 0U, &hTmp), "LsaOpenTrustedDomain[null]");
        ExpectNtErr(ADV::InvokeLsaOpenTrustedDomainByName(nullptr, nullptr, 0U, &hTmp), "LsaOpenTrustedDomainByName[null]");
        ExpectNtErr(ADV::InvokeLsaQueryDomainInformationPolicy(nullptr, 2U, &outBuf), "LsaQueryDomainInformationPolicy[null]");
        ExpectNtErr(ADV::InvokeLsaQueryInfoTrustedDomain(nullptr, 1U, &outBuf), "LsaQueryInfoTrustedDomain[null]");
        ExpectNtErr(ADV::InvokeLsaQuerySecret(nullptr, &icRef, &t1, &icOut, &t2), "LsaQuerySecret[null]");
        ExpectNtErr(ADV::InvokeLsaQueryTrustedDomainInfo(nullptr, worldSid.data(), 1U, &outBuf), "LsaQueryTrustedDomainInfo[null]");
        ExpectNtErr(ADV::InvokeLsaQueryTrustedDomainInfoByName(nullptr, nullptr, 1U, &outBuf), "LsaQueryTrustedDomainInfoByName[null]");
        ExpectNtErr(ADV::InvokeLsaRemoveAccountRights(nullptr, worldSid.data(), 1U, nullptr, 0U), "LsaRemoveAccountRights[null]");
        ExpectNtErr(ADV::InvokeLsaRemovePrivilegesFromAccount(nullptr, 1U, nullptr), "LsaRemovePrivilegesFromAccount[null]");
        ExpectNtErr(ADV::InvokeLsaRetrievePrivateData(nullptr, nullptr, &outBuf), "LsaRetrievePrivateData[null]");
        ExpectNtErr(ADV::InvokeLsaSetDomainInformationPolicy(nullptr, 2U, nullptr), "LsaSetDomainInformationPolicy[null]");
        ExpectNtErr(ADV::InvokeLsaSetForestTrustInformation(nullptr, nullptr, nullptr, 1U, &outBuf), "LsaSetForestTrustInformation[null]");
        ExpectNtErr(ADV::InvokeLsaSetForestTrustInformation2(nullptr, nullptr, 0U, nullptr, 1U, &outBuf), "LsaSetForestTrustInformation2[null]");
        ExpectNtErr(ADV::InvokeLsaSetInformationPolicy(nullptr, 3U, nullptr), "LsaSetInformationPolicy[null]");
        ExpectNtErr(ADV::InvokeLsaSetInformationTrustedDomain(nullptr, 1U, nullptr), "LsaSetInformationTrustedDomain[null]");
        ExpectNtErr(ADV::InvokeLsaSetQuotasForAccount(nullptr, &ql), "LsaSetQuotasForAccount[null]");
        ExpectNtErr(ADV::InvokeLsaSetSecret(nullptr, nullptr, nullptr), "LsaSetSecret[null]");
        ExpectNtErr(ADV::InvokeLsaSetSecurityObject(nullptr, OWNER_SECURITY_INFORMATION, nullptr), "LsaSetSecurityObject[null]");
        ExpectNtErr(ADV::InvokeLsaSetSystemAccessAccount(nullptr, 0U), "LsaSetSystemAccessAccount[null]");
        ExpectNtErr(ADV::InvokeLsaSetTrustedDomainInfoByName(nullptr, nullptr, 1U, nullptr), "LsaSetTrustedDomainInfoByName[null]");
        ExpectNtErr(ADV::InvokeLsaSetTrustedDomainInformation(nullptr, worldSid.data(), 1U, nullptr), "LsaSetTrustedDomainInformation[null]");
        ExpectNtErr(ADV::InvokeLsaStorePrivateData(nullptr, nullptr, nullptr), "LsaStorePrivateData[null]");
        ExpectHrErr(ADV::InvokeLsaValidateProcUniqueLuid(&badLuid), "LsaValidateProcUniqueLuid[bad]");
    }
}
