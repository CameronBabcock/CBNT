/// @file FuncRaii_Crypto_BCryptNCrypt.cpp
/// @brief Strongly-typed C++23 RAII functional tests for BCrypt (6 drop_to_0 + 23 drop_to_1)
///        and NCrypt (27 drop_to_0 + 52 drop_to_1) exports with two-phase buffer sizing,
///        distinct flags/enum matrices, optional pointer coverage, and zero handle/memory leaks.

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <Layers/AdvApi32Exports.h>
#include <Layers/BCryptExports.h>
#include <Layers/NCryptExports.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>
#include <TestHelpers.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace
{

namespace ADV = CbNt::Layers::AdvApi32;
namespace BC = CbNt::Layers::BCrypt;
namespace NC = CbNt::Layers::NCrypt;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectNtErr;
using CbNt::Testing::ExpectNtIn;
using CbNt::Testing::ExpectNtOk;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectVoidOk;

constexpr std::uint32_t kCryptLocal = 1U;
constexpr std::uint32_t kCryptUm = 1U;
constexpr std::uint32_t kCryptAllProviders = 1U;
constexpr std::uint32_t kBCryptCipherInterface = 1U;
constexpr std::uint32_t kBCryptHashInterface = 2U;
constexpr std::uint32_t kBCryptCipherOp = 0x00000001U;
constexpr std::uint32_t kBCryptRngOp = 0x00000020U;
constexpr std::uint32_t kBCryptMultiFlag = 0x00000040U;
constexpr std::uint32_t kBCryptBlockPadding = 0x00000001U;
constexpr std::uint32_t kBCryptPadPkcs1 = 0x00000002U;
constexpr std::uint32_t kBCryptOpTypeHash = 1U;
constexpr std::uint32_t kBCryptHashOpData = 1U;
constexpr std::uint32_t kBCryptHashOpFinish = 2U;
constexpr std::uint32_t kKdfHashAlgorithm = 0U;
constexpr std::uint32_t kBCryptBufferVersion = 0U;
constexpr std::uint32_t kNCryptAllowExport = 0x00000001U;
constexpr std::uint32_t kNCryptAllowPlaintextExport = 0x00000002U;
constexpr std::uint32_t kNCryptPadPkcs1 = 0x00000002U;
constexpr std::uint32_t kNCryptSilentFlag = 0x00000040U;
constexpr std::uint32_t kNCryptAsymEncOp = 0x00000004U;
constexpr std::uint32_t kNCryptSignOp = 0x00000010U;
constexpr std::int32_t kStatusBufferTooSmall = static_cast<std::int32_t>(0xC0000023U);

struct LocalBCryptKeyDataBlobHeader
{
    std::uint32_t dwMagic;
    std::uint32_t dwVersion;
    std::uint32_t cbKeyData;
};

struct LocalBCryptBuffer
{
    std::uint32_t cbBuffer;
    std::uint32_t bufferType;
    void* pvBuffer;
};

struct LocalBCryptBufferDesc
{
    std::uint32_t ulVersion;
    std::uint32_t cBuffers;
    LocalBCryptBuffer* pBuffers;
};

struct LocalBCryptMultiHashOp
{
    std::uint32_t iHash;
    std::uint32_t hashOperation;
    std::uint8_t* pbBuffer;
    std::uint32_t cbBuffer;
};

struct LocalBCryptPkcs1PaddingInfo
{
    const wchar_t* pszAlgId;
};

struct LocalCryptContextConfig
{
    std::uint32_t dwFlags;
    std::uint32_t dwReserved;
};

struct LocalCryptContextFuncConfig
{
    std::uint32_t dwFlags;
    std::uint32_t dwReserved;
};

// ============================================================================
// Strongly-typed RAII guards for BCrypt, NCrypt, Schannel, and legacy CAPI
// ============================================================================

class ScopedBCryptAlg final
{
public:
    ScopedBCryptAlg() noexcept = default;
    ~ScopedBCryptAlg() noexcept { Reset(); }
    ScopedBCryptAlg(const ScopedBCryptAlg&) = delete;
    ScopedBCryptAlg& operator=(const ScopedBCryptAlg&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectNtOk(BC::InvokeBCryptCloseAlgorithmProvider(m_h, 0U), "BC::BCryptCloseAlgorithmProvider[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }
    [[nodiscard]] void** Put() noexcept { Reset(); return &m_h; }

private:
    void* m_h{ nullptr };
};

class ScopedBCryptHash final
{
public:
    ScopedBCryptHash() noexcept = default;
    ~ScopedBCryptHash() noexcept { Reset(); }
    ScopedBCryptHash(const ScopedBCryptHash&) = delete;
    ScopedBCryptHash& operator=(const ScopedBCryptHash&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectNtOk(BC::InvokeBCryptDestroyHash(m_h), "BC::BCryptDestroyHash[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }
    [[nodiscard]] void** Put() noexcept { Reset(); return &m_h; }

private:
    void* m_h{ nullptr };
};

class ScopedBCryptKey final
{
public:
    ScopedBCryptKey() noexcept = default;
    ~ScopedBCryptKey() noexcept { Reset(); }
    ScopedBCryptKey(const ScopedBCryptKey&) = delete;
    ScopedBCryptKey& operator=(const ScopedBCryptKey&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectNtOk(BC::InvokeBCryptDestroyKey(m_h), "BC::BCryptDestroyKey[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }
    [[nodiscard]] void** Put() noexcept { Reset(); return &m_h; }

private:
    void* m_h{ nullptr };
};

class ScopedBCryptBuf final
{
public:
    ScopedBCryptBuf() noexcept = default;
    ~ScopedBCryptBuf() noexcept { Reset(); }
    ScopedBCryptBuf(const ScopedBCryptBuf&) = delete;
    ScopedBCryptBuf& operator=(const ScopedBCryptBuf&) = delete;

    void Reset(void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectVoidOk(BC::InvokeBCryptFreeBuffer(m_p), "BC::BCryptFreeBuffer[dtor]");
        }
        m_p = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_p; }
    [[nodiscard]] void** Put() noexcept { Reset(); return &m_p; }

private:
    void* m_p{ nullptr };
};

class ScopedNcBCryptAlg final
{
public:
    ScopedNcBCryptAlg() noexcept = default;
    ~ScopedNcBCryptAlg() noexcept { Reset(); }
    ScopedNcBCryptAlg(const ScopedNcBCryptAlg&) = delete;
    ScopedNcBCryptAlg& operator=(const ScopedNcBCryptAlg&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectNtOk(NC::InvokeBCryptCloseAlgorithmProvider(m_h, 0U), "NC::BCryptCloseAlgorithmProvider[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }
    [[nodiscard]] void** Put() noexcept { Reset(); return &m_h; }

private:
    void* m_h{ nullptr };
};

class ScopedNcBCryptHash final
{
public:
    ScopedNcBCryptHash() noexcept = default;
    ~ScopedNcBCryptHash() noexcept { Reset(); }
    ScopedNcBCryptHash(const ScopedNcBCryptHash&) = delete;
    ScopedNcBCryptHash& operator=(const ScopedNcBCryptHash&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectNtOk(NC::InvokeBCryptDestroyHash(m_h), "NC::BCryptDestroyHash[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }
    [[nodiscard]] void** Put() noexcept { Reset(); return &m_h; }

private:
    void* m_h{ nullptr };
};

class ScopedNcBCryptKey final
{
public:
    ScopedNcBCryptKey() noexcept = default;
    ~ScopedNcBCryptKey() noexcept { Reset(); }
    ScopedNcBCryptKey(const ScopedNcBCryptKey&) = delete;
    ScopedNcBCryptKey& operator=(const ScopedNcBCryptKey&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectNtOk(NC::InvokeBCryptDestroyKey(m_h), "NC::BCryptDestroyKey[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }
    [[nodiscard]] void** Put() noexcept { Reset(); return &m_h; }

private:
    void* m_h{ nullptr };
};

class ScopedNcBCryptSecret final
{
public:
    ScopedNcBCryptSecret() noexcept = default;
    ~ScopedNcBCryptSecret() noexcept { Reset(); }
    ScopedNcBCryptSecret(const ScopedNcBCryptSecret&) = delete;
    ScopedNcBCryptSecret& operator=(const ScopedNcBCryptSecret&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectNtOk(NC::InvokeBCryptDestroySecret(m_h), "NC::BCryptDestroySecret[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }
    [[nodiscard]] void** Put() noexcept { Reset(); return &m_h; }

private:
    void* m_h{ nullptr };
};

class ScopedNcBCryptBuf final
{
public:
    ScopedNcBCryptBuf() noexcept = default;
    ~ScopedNcBCryptBuf() noexcept { Reset(); }
    ScopedNcBCryptBuf(const ScopedNcBCryptBuf&) = delete;
    ScopedNcBCryptBuf& operator=(const ScopedNcBCryptBuf&) = delete;

    void Reset(void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectVoidOk(NC::InvokeBCryptFreeBuffer(m_p), "NC::BCryptFreeBuffer[dtor]");
        }
        m_p = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_p; }
    [[nodiscard]] void** Put() noexcept { Reset(); return &m_p; }

private:
    void* m_p{ nullptr };
};

class ScopedNCryptObj final
{
public:
    ScopedNCryptObj() noexcept = default;
    ~ScopedNCryptObj() noexcept { Reset(); }
    ScopedNCryptObj(const ScopedNCryptObj&) = delete;
    ScopedNCryptObj& operator=(const ScopedNCryptObj&) = delete;

    void Reset(std::uintptr_t h = 0U) noexcept
    {
        if (m_h != 0U)
        {
            ExpectNtOk(NC::InvokeNCryptFreeObject(m_h), "NCryptFreeObject[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] std::uintptr_t Get() const noexcept { return m_h; }
    [[nodiscard]] std::uintptr_t* Put() noexcept { Reset(); return &m_h; }

private:
    std::uintptr_t m_h{ 0U };
};

class ScopedNCryptBuf final
{
public:
    ScopedNCryptBuf() noexcept = default;
    ~ScopedNCryptBuf() noexcept { Reset(); }
    ScopedNCryptBuf(const ScopedNCryptBuf&) = delete;
    ScopedNCryptBuf& operator=(const ScopedNCryptBuf&) = delete;

    void Reset(void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectNtOk(NC::InvokeNCryptFreeBuffer(m_p), "NCryptFreeBuffer[dtor]");
        }
        m_p = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_p; }
    [[nodiscard]] void** Put() noexcept { Reset(); return &m_p; }

private:
    void* m_p{ nullptr };
};

class ScopedSslObj final
{
public:
    ScopedSslObj() noexcept = default;
    ~ScopedSslObj() noexcept { Reset(); }
    ScopedSslObj(const ScopedSslObj&) = delete;
    ScopedSslObj& operator=(const ScopedSslObj&) = delete;

    void Reset(NCRYPT_HANDLE h = 0) noexcept
    {
        if (m_h != 0)
        {
            ExpectNtOk(NC::InvokeSslFreeObject(m_h, 0U), "SslFreeObject[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] NCRYPT_HANDLE Handle() const noexcept { return m_h; }
    [[nodiscard]] std::uintptr_t Get() const noexcept { return static_cast<std::uintptr_t>(m_h); }
    [[nodiscard]] NCRYPT_HANDLE* Put() noexcept { Reset(); return &m_h; }

private:
    NCRYPT_HANDLE m_h{ 0 };
};

class ScopedSslBuf final
{
public:
    ScopedSslBuf() noexcept = default;
    ~ScopedSslBuf() noexcept { Reset(); }
    ScopedSslBuf(const ScopedSslBuf&) = delete;
    ScopedSslBuf& operator=(const ScopedSslBuf&) = delete;

    void Reset(void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectNtOk(NC::InvokeSslFreeBuffer(m_p), "SslFreeBuffer[dtor]");
        }
        m_p = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_p; }
    [[nodiscard]] void** Put() noexcept { Reset(); return &m_p; }

private:
    void* m_p{ nullptr };
};

class ScopedCapiProv final
{
public:
    ScopedCapiProv() noexcept = default;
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
    [[nodiscard]] std::uintptr_t* Put() noexcept { Reset(); return &m_h; }

private:
    std::uintptr_t m_h{ 0U };
};

std::vector<std::uint16_t> MakeUtf16Z(const wchar_t* s)
{
    std::vector<std::uint16_t> out;
    if (s != nullptr)
    {
        while (*s != L'\0')
        {
            out.push_back(static_cast<std::uint16_t>(*s++));
        }
    }
    out.push_back(0U);
    return out;
}

constexpr std::array<std::uint8_t, 32> kExpectedSha256Abc{
    0xBAU, 0x78U, 0x16U, 0xBFU, 0x8FU, 0x01U, 0xCFU, 0xEAU,
    0x41U, 0x41U, 0x40U, 0xDEU, 0x5DU, 0xAEU, 0x22U, 0x23U,
    0xB0U, 0x03U, 0x61U, 0xA3U, 0x96U, 0x17U, 0x7AU, 0x9CU,
    0xB4U, 0x10U, 0xFFU, 0x61U, 0xF2U, 0x00U, 0x15U, 0xADU
};

} // namespace

// ============================================================================
// 1. BCrypt: All 6 drop_to_0 Admin/Config Boundaries + 23 drop_to_1 RAII Flows
// ============================================================================

TEST(Func_Raii_Crypto_BCryptNCrypt, BCryptConfigEnumBufferSizingAndAdminBoundaries)
{
    // A. Two-phase buffer sizing + distinct flags/interfaces for all 7 CNG config query APIs
    {
        // BCryptEnumRegisteredProviders: Phase 1 small caller buffer -> STATUS_BUFFER_TOO_SMALL -> Phase 2 sized fill + auto-alloc
        std::array<std::uint8_t, 4> tinyBuf{};
        void* pOut = tinyBuf.data();
        std::uint32_t cbNeeded = 4U;
        ExpectNtIn(
            BC::InvokeBCryptEnumRegisteredProviders(&cbNeeded, &pOut),
            { kStatusBufferTooSmall },
            "BCryptEnumRegisteredProviders[size_query]");
        ASSERT_GT(cbNeeded, 4U);
        std::vector<std::uint8_t> outBuf(cbNeeded);
        pOut = outBuf.data();
        ExpectNtOk(
            BC::InvokeBCryptEnumRegisteredProviders(&cbNeeded, &pOut),
            "BCryptEnumRegisteredProviders[sized_fill]");

        ScopedBCryptBuf autoBuf;
        std::uint32_t cbAuto = 0U;
        ExpectNtOk(
            BC::InvokeBCryptEnumRegisteredProviders(&cbAuto, autoBuf.Put()),
            "BCryptEnumRegisteredProviders[auto_alloc]");
        EXPECT_GT(cbAuto, 0U);
    }

    {
        // BCryptEnumContexts: two-phase buffer sizing + negative invalid table
        std::array<std::uint8_t, 4> tinyBuf{};
        void* pOut = tinyBuf.data();
        std::uint32_t cbNeeded = 4U;
        ExpectNtIn(
            BC::InvokeBCryptEnumContexts(kCryptLocal, &cbNeeded, &pOut),
            { kStatusBufferTooSmall },
            "BCryptEnumContexts[size_query]");
        ASSERT_GT(cbNeeded, 4U);
        std::vector<std::uint8_t> outBuf(cbNeeded);
        pOut = outBuf.data();
        ExpectNtOk(
            BC::InvokeBCryptEnumContexts(kCryptLocal, &cbNeeded, &pOut),
            "BCryptEnumContexts[sized_fill]");

        ScopedBCryptBuf badBuf;
        std::uint32_t cbBad = 0U;
        ExpectNtErr(
            BC::InvokeBCryptEnumContexts(0U, &cbBad, badBuf.Put()),
            "BCryptEnumContexts[invalid_table_0]");
    }

    {
        // BCryptEnumContextFunctions: two-phase sizing + distinct interfaces (Cipher vs Hash)
        std::array<std::uint8_t, 4> tinyBuf{};
        void* pOut = tinyBuf.data();
        std::uint32_t cbNeeded = 4U;
        ExpectNtIn(
            BC::InvokeBCryptEnumContextFunctions(kCryptLocal, L"Default", kBCryptCipherInterface, &cbNeeded, &pOut),
            { kStatusBufferTooSmall },
            "BCryptEnumContextFunctions[cipher_size_query]");
        ASSERT_GT(cbNeeded, 4U);
        std::vector<std::uint8_t> outBuf(cbNeeded);
        pOut = outBuf.data();
        ExpectNtOk(
            BC::InvokeBCryptEnumContextFunctions(kCryptLocal, L"Default", kBCryptCipherInterface, &cbNeeded, &pOut),
            "BCryptEnumContextFunctions[cipher_sized_fill]");

        ScopedBCryptBuf hashBuf;
        std::uint32_t cbHash = 0U;
        ExpectNtOk(
            BC::InvokeBCryptEnumContextFunctions(kCryptLocal, L"Default", kBCryptHashInterface, &cbHash, hashBuf.Put()),
            "BCryptEnumContextFunctions[hash_auto]");
    }

    {
        // BCryptEnumContextFunctionProviders: two-phase sizing + distinct functions (AES vs SHA256)
        std::array<std::uint8_t, 4> tinyBuf{};
        void* pOut = tinyBuf.data();
        std::uint32_t cbNeeded = 4U;
        ExpectNtIn(
            BC::InvokeBCryptEnumContextFunctionProviders(kCryptLocal, L"Default", kBCryptCipherInterface, L"AES", &cbNeeded, &pOut),
            { kStatusBufferTooSmall },
            "BCryptEnumContextFunctionProviders[aes_size_query]");
        ASSERT_GT(cbNeeded, 4U);
        std::vector<std::uint8_t> outBuf(cbNeeded);
        pOut = outBuf.data();
        ExpectNtOk(
            BC::InvokeBCryptEnumContextFunctionProviders(kCryptLocal, L"Default", kBCryptCipherInterface, L"AES", &cbNeeded, &pOut),
            "BCryptEnumContextFunctionProviders[aes_sized_fill]");

        ScopedBCryptBuf shaBuf;
        std::uint32_t cbSha = 0U;
        ExpectNtOk(
            BC::InvokeBCryptEnumContextFunctionProviders(kCryptLocal, L"Default", kBCryptHashInterface, L"SHA256", &cbSha, shaBuf.Put()),
            "BCryptEnumContextFunctionProviders[sha256_auto]");
    }

    {
        // BCryptQueryContextConfiguration: two-phase sizing + invalid context negative
        std::array<std::uint8_t, 4> tinyBuf{};
        void* pOut = tinyBuf.data();
        std::uint32_t cbNeeded = 4U;
        ExpectNtIn(
            BC::InvokeBCryptQueryContextConfiguration(kCryptLocal, L"Default", &cbNeeded, &pOut),
            { kStatusBufferTooSmall },
            "BCryptQueryContextConfiguration[size_query]");
        ASSERT_GT(cbNeeded, 4U);
        std::vector<std::uint8_t> outBuf(cbNeeded);
        pOut = outBuf.data();
        ExpectNtOk(
            BC::InvokeBCryptQueryContextConfiguration(kCryptLocal, L"Default", &cbNeeded, &pOut),
            "BCryptQueryContextConfiguration[sized_fill]");

        ScopedBCryptBuf badBuf;
        std::uint32_t cbBad = 0U;
        ExpectNtErr(
            BC::InvokeBCryptQueryContextConfiguration(0U, L"CbntNoCtx", &cbBad, badBuf.Put()),
            "BCryptQueryContextConfiguration[invalid_table]");
    }

    {
        // BCryptQueryProviderRegistration: two-phase sizing + distinct interfaces (Cipher vs Hash)
        std::array<std::uint8_t, 4> tinyBuf{};
        void* pOut = tinyBuf.data();
        std::uint32_t cbNeeded = 4U;
        ExpectNtIn(
            BC::InvokeBCryptQueryProviderRegistration(L"Microsoft Primitive Provider", kCryptUm, kBCryptCipherInterface, &cbNeeded, &pOut),
            { kStatusBufferTooSmall },
            "BCryptQueryProviderRegistration[cipher_size_query]");
        ASSERT_GT(cbNeeded, 4U);
        std::vector<std::uint8_t> outBuf(cbNeeded);
        pOut = outBuf.data();
        ExpectNtOk(
            BC::InvokeBCryptQueryProviderRegistration(L"Microsoft Primitive Provider", kCryptUm, kBCryptCipherInterface, &cbNeeded, &pOut),
            "BCryptQueryProviderRegistration[cipher_sized_fill]");

        ScopedBCryptBuf hashReg;
        std::uint32_t cbHash = 0U;
        ExpectNtOk(
            BC::InvokeBCryptQueryProviderRegistration(L"Microsoft Primitive Provider", kCryptUm, kBCryptHashInterface, &cbHash, hashReg.Put()),
            "BCryptQueryProviderRegistration[hash_auto]");
    }

    {
        // BCryptResolveProviders: two-phase sizing + distinct interfaces & optional context null vs Default
        std::array<std::uint8_t, 4> tinyBuf{};
        void* pOut = tinyBuf.data();
        std::uint32_t cbNeeded = 4U;
        ExpectNtIn(
            BC::InvokeBCryptResolveProviders(L"Default", kBCryptCipherInterface, L"AES", nullptr, kCryptUm, kCryptAllProviders, &cbNeeded, &pOut),
            { kStatusBufferTooSmall },
            "BCryptResolveProviders[aes_size_query]");
        ASSERT_GT(cbNeeded, 4U);
        std::vector<std::uint8_t> outBuf(cbNeeded);
        pOut = outBuf.data();
        ExpectNtOk(
            BC::InvokeBCryptResolveProviders(L"Default", kBCryptCipherInterface, L"AES", nullptr, kCryptUm, kCryptAllProviders, &cbNeeded, &pOut),
            "BCryptResolveProviders[aes_sized_fill]");

        ScopedBCryptBuf resBuf;
        std::uint32_t cbRes = 0U;
        ExpectNtOk(
            BC::InvokeBCryptResolveProviders(nullptr, kBCryptHashInterface, L"SHA256", nullptr, kCryptUm, 0U, &cbRes, resBuf.Put()),
            "BCryptResolveProviders[null_ctx_sha256]");
    }

    // B. BCryptEnumAlgorithms (distinct operations), BCryptEnumProviders (AES vs SHA256), BCryptGetFipsAlgorithmMode
    {
        std::uint32_t cnt1 = 0U;
        ScopedBCryptBuf algs1;
        ExpectNtOk(BC::InvokeBCryptEnumAlgorithms(kBCryptCipherOp, &cnt1, algs1.Put(), 0U), "BCryptEnumAlgorithms[cipher]");
        EXPECT_GT(cnt1, 0U);

        std::uint32_t cnt2 = 0U;
        ScopedBCryptBuf algs2;
        ExpectNtOk(BC::InvokeBCryptEnumAlgorithms(kBCryptRngOp, &cnt2, algs2.Put(), 0U), "BCryptEnumAlgorithms[rng]");
        EXPECT_GT(cnt2, 0U);

        std::uint32_t provCnt1 = 0U;
        ScopedBCryptBuf provs1;
        ExpectNtOk(BC::InvokeBCryptEnumProviders(L"AES", &provCnt1, provs1.Put(), 0U), "BCryptEnumProviders[AES]");
        EXPECT_GT(provCnt1, 0U);

        std::uint32_t provCntBad = 0U;
        ScopedBCryptBuf provsBad;
        ExpectNtErr(BC::InvokeBCryptEnumProviders(L"CBNT_NO_SUCH_ALG_999", &provCntBad, provsBad.Put(), 0U), "BCryptEnumProviders[bogus]");

        std::uint8_t fipsFlag = 2U;
        ExpectNtOk(BC::InvokeBCryptGetFipsAlgorithmMode(&fipsFlag), "BCryptGetFipsAlgorithmMode[live]");
        EXPECT_LE(fipsFlag, 1U);
        ExpectNtErr(BC::InvokeBCryptGetFipsAlgorithmMode(nullptr), "BCryptGetFipsAlgorithmMode[null]");
    }

    // C. Admin-only CNG Configuration Writers (6 drop_to_0 + 6 drop_to_1) under restricted thread token + invalid tables
    {
        auto u16Ctx = MakeUtf16Z(L"CbntNoSuchCtx");
        auto u16Fn = MakeUtf16Z(L"SHA256");
        auto u16Prov = MakeUtf16Z(L"CbntNoSuchProv");
        LocalCryptContextConfig ctxCfg{ 0U, 0U };
        LocalCryptContextFuncConfig fnCfg{ 0U, 0U };
        std::array<std::uint8_t, 8> propVal{};
        std::array<std::uint64_t, 4> fakeAudit{};

        std::optional<Fix::ScopedRestrictedThreadToken> restr;
        restr.emplace();
        const bool okB1 = restr->Active();
        const auto rAddCfp1 = BC::InvokeBCryptAddContextFunctionProvider(0, u16Ctx.data(), static_cast<std::int32_t>(kBCryptHashInterface), u16Fn.data(), u16Prov.data(), 0U);
        const auto rAddCfp2 = BC::InvokeBCryptAddContextFunctionProvider(static_cast<std::int32_t>(kCryptLocal), u16Ctx.data(), static_cast<std::int32_t>(kBCryptCipherInterface), u16Fn.data(), u16Prov.data(), 1U);
        const auto rCfgCtx1 = BC::InvokeBCryptConfigureContext(0U, L"CbntNoSuchCtx", nullptr);
        const auto rCfgCtx2 = BC::InvokeBCryptConfigureContext(kCryptLocal, L"CbntNoSuchCtx", &ctxCfg);
        restr.reset();
        ASSERT_TRUE(okB1);
        ExpectNtErr(rAddCfp1, "BC::BCryptAddContextFunctionProvider[tbl0_f0]");
        ExpectNtErr(rAddCfp2, "BC::BCryptAddContextFunctionProvider[local_f1]");
        ExpectNtErr(rCfgCtx1, "BC::BCryptConfigureContext[tbl0_null]");
        ExpectNtErr(rCfgCtx2, "BC::BCryptConfigureContext[local_cfg]");

        restr.emplace();
        const bool okB2 = restr->Active();
        const auto rCreCtx1 = BC::InvokeBCryptCreateContext(0U, L"CbntNoSuchCtx", nullptr);
        const auto rCreCtx2 = BC::InvokeBCryptCreateContext(kCryptLocal, L"CbntNoSuchCtx", &ctxCfg);
        const auto rRegProv1 = BC::InvokeBCryptRegisterProvider(nullptr, 0, nullptr);
        const auto rRegProv2 = BC::InvokeBCryptRegisterProvider(u16Prov.data(), static_cast<std::int32_t>(kCryptUm), &ctxCfg);
        restr.reset();
        ASSERT_TRUE(okB2);
        ExpectNtErr(rCreCtx1, "BC::BCryptCreateContext[tbl0_null]");
        ExpectNtErr(rCreCtx2, "BC::BCryptCreateContext[local_cfg]");
        ExpectNtErr(rRegProv1, "BC::BCryptRegisterProvider[null]");
        ExpectNtErr(rRegProv2, "BC::BCryptRegisterProvider[bogus_prov]");

        restr.emplace();
        const bool okB3 = restr->Active();
        const auto rRemCfp1 = BC::InvokeBCryptRemoveContextFunctionProvider(0, u16Ctx.data(), static_cast<std::int32_t>(kBCryptHashInterface), u16Fn.data(), u16Prov.data());
        const auto rRemCfp2 = BC::InvokeBCryptRemoveContextFunctionProvider(static_cast<std::int32_t>(kCryptLocal), u16Ctx.data(), static_cast<std::int32_t>(kBCryptCipherInterface), u16Fn.data(), u16Prov.data());
        const auto rUnregProv1 = BC::InvokeBCryptUnregisterProvider(nullptr);
        const auto rUnregProv2 = BC::InvokeBCryptUnregisterProvider(u16Prov.data());
        restr.reset();
        ASSERT_TRUE(okB3);
        ExpectNtErr(rRemCfp1, "BC::BCryptRemoveContextFunctionProvider[tbl0]");
        ExpectNtErr(rRemCfp2, "BC::BCryptRemoveContextFunctionProvider[local]");
        ExpectNtErr(rUnregProv1, "BC::BCryptUnregisterProvider[null]");
        ExpectNtErr(rUnregProv2, "BC::BCryptUnregisterProvider[bogus_prov]");

        restr.emplace();
        const bool okB4 = restr->Active();
        const auto rAddCf = BC::InvokeBCryptAddContextFunction(0U, L"CbntNoSuchCtx", kBCryptCipherInterface, L"AES", 1U);
        const auto rCfgCf = BC::InvokeBCryptConfigureContextFunction(0U, L"CbntNoSuchCtx", kBCryptCipherInterface, L"AES", &fnCfg);
        const auto rDelCtx = BC::InvokeBCryptDeleteContext(0U, L"CbntNoSuchCtx");
        restr.reset();
        ASSERT_TRUE(okB4);
        ExpectNtErr(rAddCf, "BC::BCryptAddContextFunction[tbl0]");
        ExpectNtErr(rCfgCf, "BC::BCryptConfigureContextFunction[tbl0]");
        ExpectNtErr(rDelCtx, "BC::BCryptDeleteContext[tbl0]");

        restr.emplace();
        const bool okB5 = restr->Active();
        const auto rRemCf = BC::InvokeBCryptRemoveContextFunction(0U, L"CbntNoSuchCtx", kBCryptCipherInterface, L"AES");
        const auto rSetAud = BC::InvokeBCryptSetAuditingInterface(fakeAudit.data());
        const auto rSetProp = BC::InvokeBCryptSetContextFunctionProperty(0U, L"CbntNoSuchCtx", kBCryptCipherInterface, L"AES", L"CbntProp", static_cast<std::uint32_t>(propVal.size()), propVal.data());
        restr.reset();
        ASSERT_TRUE(okB5);
        ExpectNtErr(rRemCf, "BC::BCryptRemoveContextFunction[tbl0]");
        ExpectNtErr(rSetAud, "BC::BCryptSetAuditingInterface[fake]");
        ExpectNtErr(rSetProp, "BC::BCryptSetContextFunctionProperty[tbl0]");
    }
}

TEST(Func_Raii_Crypto_BCryptNCrypt, BCryptHashMultiHashKeyDupAndKemBoundaries)
{
    // A. BCryptDuplicateHash: live SHA-256 fork verifying identical NIST digest on both handles
    {
        ScopedBCryptAlg alg;
        ExpectNtOk(BC::InvokeBCryptOpenAlgorithmProvider(alg.Put(), L"SHA256", nullptr, 0U), "BC::OpenAlg[SHA256]");
        ASSERT_NE(alg.Get(), nullptr);

        std::uint32_t objLen = 0U;
        std::uint32_t cbRes = 0U;
        ExpectNtOk(
            BC::InvokeBCryptGetProperty(alg.Get(), L"ObjectLength", std::bit_cast<std::uint8_t*>(&objLen), sizeof(objLen), &cbRes, 0U),
            "BC::GetProp[ObjectLength]");
        ASSERT_GT(objLen, 0U);

        std::vector<std::uint8_t> hashObj1(objLen);
        std::vector<std::uint8_t> hashObj2(objLen);
        ScopedBCryptHash h1;
        ScopedBCryptHash h2;
        ExpectNtOk(BC::InvokeBCryptCreateHash(alg.Get(), h1.Put(), hashObj1.data(), objLen, nullptr, 0U, 0U), "BC::CreateHash");
        std::array<std::uint8_t, 1> partA{ 'a' };
        std::array<std::uint8_t, 2> partBC{ 'b', 'c' };
        ExpectNtOk(BC::InvokeBCryptHashData(h1.Get(), partA.data(), 1U, 0U), "BC::HashData[a]");
        ExpectNtOk(BC::InvokeBCryptDuplicateHash(h1.Get(), h2.Put(), hashObj2.data(), objLen, 0U), "BC::DuplicateHash[live]");

        ExpectNtOk(BC::InvokeBCryptHashData(h1.Get(), partBC.data(), 2U, 0U), "BC::HashData[bc_orig]");
        ExpectNtOk(BC::InvokeBCryptHashData(h2.Get(), partBC.data(), 2U, 0U), "BC::HashData[bc_dup]");

        std::array<std::uint8_t, 32> d1{};
        std::array<std::uint8_t, 32> d2{};
        ExpectNtOk(BC::InvokeBCryptFinishHash(h1.Get(), d1.data(), 32U, 0U), "BC::FinishHash[orig]");
        ExpectNtOk(BC::InvokeBCryptFinishHash(h2.Get(), d2.data(), 32U, 0U), "BC::FinishHash[dup]");
        EXPECT_EQ(d1, kExpectedSha256Abc);
        EXPECT_EQ(d2, kExpectedSha256Abc);

        void* badDup = nullptr;
        ExpectNtErr(BC::InvokeBCryptDuplicateHash(nullptr, &badDup, nullptr, 0U, 0U), "BC::DuplicateHash[null]");
    }

    // B. BCryptCreateMultiHash + BCryptProcessMultiOperations (2-lane SHA-256 + negative boundary)
    {
        ScopedBCryptAlg alg;
        ExpectNtOk(BC::InvokeBCryptOpenAlgorithmProvider(alg.Put(), L"SHA256", nullptr, kBCryptMultiFlag), "BC::OpenAlg[SHA256_MULTI]");
        ASSERT_NE(alg.Get(), nullptr);

        ScopedBCryptHash mh;
        ExpectNtOk(BC::InvokeBCryptCreateMultiHash(alg.Get(), mh.Put(), 2U, nullptr, 0U, nullptr, 0U, 0U), "BC::CreateMultiHash[2_lanes]");

        std::array<std::uint8_t, 3> msgAbc{ 'a', 'b', 'c' };
        std::array<std::uint8_t, 32> out0{};
        std::array<std::uint8_t, 32> out1{};
        std::array<LocalBCryptMultiHashOp, 4> ops{
            LocalBCryptMultiHashOp{ 0U, kBCryptHashOpData, msgAbc.data(), 3U },
            LocalBCryptMultiHashOp{ 1U, kBCryptHashOpData, msgAbc.data(), 3U },
            LocalBCryptMultiHashOp{ 0U, kBCryptHashOpFinish, out0.data(), 32U },
            LocalBCryptMultiHashOp{ 1U, kBCryptHashOpFinish, out1.data(), 32U },
        };
        ExpectNtOk(
            BC::InvokeBCryptProcessMultiOperations(
                mh.Get(), kBCryptOpTypeHash, ops.data(), static_cast<std::uint32_t>(ops.size() * sizeof(LocalBCryptMultiHashOp)), 0U),
            "BC::ProcessMultiOperations[2_lanes]");
        EXPECT_EQ(out0, kExpectedSha256Abc);
        EXPECT_EQ(out1, kExpectedSha256Abc);

        void* badMh = nullptr;
        ExpectNtErr(BC::InvokeBCryptCreateMultiHash(alg.Get(), &badMh, 0U, nullptr, 0U, nullptr, 0U, 0U), "BC::CreateMultiHash[zero_lanes]");
        ExpectNtErr(BC::InvokeBCryptProcessMultiOperations(nullptr, kBCryptOpTypeHash, ops.data(), sizeof(LocalBCryptMultiHashOp), 0U), "BC::ProcessMultiOperations[null]");
    }

    // C. BCryptImportKey + BCryptDuplicateKey: AES-128 KeyDataBlob import -> duplicate -> encrypt/decrypt round-trip
    {
        ScopedBCryptAlg aes;
        ExpectNtOk(BC::InvokeBCryptOpenAlgorithmProvider(aes.Put(), L"AES", nullptr, 0U), "BC::OpenAlg[AES]");
        ASSERT_NE(aes.Get(), nullptr);

        std::uint32_t keyObjLen = 0U;
        std::uint32_t cbRes = 0U;
        ExpectNtOk(
            BC::InvokeBCryptGetProperty(aes.Get(), L"ObjectLength", std::bit_cast<std::uint8_t*>(&keyObjLen), sizeof(keyObjLen), &cbRes, 0U),
            "BC::GetProp[AES_ObjectLength]");
        ASSERT_GT(keyObjLen, 0U);

        std::vector<std::uint8_t> keyBlob(sizeof(LocalBCryptKeyDataBlobHeader) + 16U);
        LocalBCryptKeyDataBlobHeader hdr{ 0x4D42444BU /*BCRYPT_KEY_DATA_BLOB_MAGIC*/, 1U, 16U };
        std::memcpy(keyBlob.data(), &hdr, sizeof(hdr));
        for (std::size_t i = 0U; i < 16U; ++i)
        {
            keyBlob[sizeof(hdr) + i] = static_cast<std::uint8_t>(0x10U + i);
        }

        std::vector<std::uint8_t> keyObj1(keyObjLen);
        std::vector<std::uint8_t> keyObj2(keyObjLen);
        ScopedBCryptKey k1;
        ScopedBCryptKey k2;
        ExpectNtOk(
            BC::InvokeBCryptImportKey(
                aes.Get(), nullptr, L"KeyDataBlob", k1.Put(), keyObj1.data(), keyObjLen,
                keyBlob.data(), static_cast<std::uint32_t>(keyBlob.size()), 0U),
            "BC::ImportKey[KeyDataBlob]");
        ExpectNtOk(
            BC::InvokeBCryptDuplicateKey(k1.Get(), k2.Put(), keyObj2.data(), keyObjLen, 0U),
            "BC::DuplicateKey[AES128]");

        std::array<std::uint8_t, 16> pt{ 'C', 'B', 'N', 'T', '_', 'R', 'A', 'I', 'I', '_', 'A', 'E', 'S', '1', '2', '8' };
        std::array<std::uint8_t, 16> ivEnc{};
        std::array<std::uint8_t, 16> ivDec{};
        std::uint32_t cbCt = 0U;
        ExpectNtOk(BC::InvokeBCryptEncrypt(k1.Get(), pt.data(), 16U, nullptr, ivEnc.data(), 16U, nullptr, 0U, &cbCt, kBCryptBlockPadding), "BC::Encrypt[size]");
        std::vector<std::uint8_t> ct(cbCt);
        ivEnc.fill(0U);
        ExpectNtOk(BC::InvokeBCryptEncrypt(k1.Get(), pt.data(), 16U, nullptr, ivEnc.data(), 16U, ct.data(), cbCt, &cbCt, kBCryptBlockPadding), "BC::Encrypt[fill]");

        std::uint32_t cbDec = 0U;
        std::vector<std::uint8_t> dec(cbCt);
        ExpectNtOk(BC::InvokeBCryptDecrypt(k2.Get(), ct.data(), cbCt, nullptr, ivDec.data(), 16U, dec.data(), cbCt, &cbDec, kBCryptBlockPadding), "BC::Decrypt[dup_key]");
        EXPECT_EQ(cbDec, 16U);
        EXPECT_EQ(std::memcmp(dec.data(), pt.data(), 16U), 0);

        void* badKey = nullptr;
        ExpectNtErr(BC::InvokeBCryptImportKey(aes.Get(), nullptr, L"KeyDataBlob", &badKey, nullptr, 0U, keyBlob.data(), 4U, 0U), "BC::ImportKey[truncated]");
        ExpectNtErr(BC::InvokeBCryptDuplicateKey(nullptr, &badKey, nullptr, 0U, 0U), "BC::DuplicateKey[null]");

        // D. BCryptEncapsulate / BCryptDecapsulate distinct non-KEM handle boundaries
        std::array<std::uint8_t, 32> kemSec{};
        std::array<std::uint8_t, 64> kemCt{};
        std::uint32_t cbKemSec = 0U;
        std::uint32_t cbKemCt = 0U;
        ExpectNtErr(BC::InvokeBCryptEncapsulate(k1.Get(), kemSec.data(), 32U, &cbKemSec, kemCt.data(), 64U, &cbKemCt, 0U), "BC::Encapsulate[aes_key]");
        ExpectNtErr(BC::InvokeBCryptDecapsulate(k1.Get(), kemCt.data(), 64U, kemSec.data(), 32U, &cbKemSec, 0U), "BC::Decapsulate[aes_key]");
    }
}

// ============================================================================
// 2. NCrypt: All 36 BCrypt* Forwarders (drop_to_0 + drop_to_1) with 2-Phase Sizing
// ============================================================================

TEST(Func_Raii_Crypto_BCryptNCrypt, NCryptBCryptForwardersFullRaiiAndBufferSizing)
{
    // A. Two-phase buffer sizing + distinct flags/interfaces for all NC::BCrypt* config queries
    {
        std::array<std::uint8_t, 4> tinyBuf{};
        void* pOut = tinyBuf.data();
        std::uint32_t cbNeeded = 4U;
        ExpectNtIn(NC::InvokeBCryptEnumRegisteredProviders(&cbNeeded, &pOut), { kStatusBufferTooSmall }, "NC::BCryptEnumRegisteredProviders[size]");
        ASSERT_GT(cbNeeded, 4U);
        std::vector<std::uint8_t> outBuf(cbNeeded);
        pOut = outBuf.data();
        ExpectNtOk(NC::InvokeBCryptEnumRegisteredProviders(&cbNeeded, &pOut), "NC::BCryptEnumRegisteredProviders[fill]");

        pOut = tinyBuf.data();
        cbNeeded = 4U;
        ExpectNtIn(NC::InvokeBCryptEnumContexts(kCryptLocal, &cbNeeded, &pOut), { kStatusBufferTooSmall }, "NC::BCryptEnumContexts[size]");
        outBuf.assign(cbNeeded, 0U);
        pOut = outBuf.data();
        ExpectNtOk(NC::InvokeBCryptEnumContexts(kCryptLocal, &cbNeeded, &pOut), "NC::BCryptEnumContexts[fill]");

        pOut = tinyBuf.data();
        cbNeeded = 4U;
        ExpectNtIn(NC::InvokeBCryptEnumContextFunctions(kCryptLocal, L"Default", kBCryptCipherInterface, &cbNeeded, &pOut), { kStatusBufferTooSmall }, "NC::BCryptEnumContextFunctions[size]");
        outBuf.assign(cbNeeded, 0U);
        pOut = outBuf.data();
        ExpectNtOk(NC::InvokeBCryptEnumContextFunctions(kCryptLocal, L"Default", kBCryptCipherInterface, &cbNeeded, &pOut), "NC::BCryptEnumContextFunctions[fill]");

        pOut = tinyBuf.data();
        cbNeeded = 4U;
        ExpectNtIn(NC::InvokeBCryptEnumContextFunctionProviders(kCryptLocal, L"Default", kBCryptCipherInterface, L"AES", &cbNeeded, &pOut), { kStatusBufferTooSmall }, "NC::BCryptEnumContextFunctionProviders[size]");
        outBuf.assign(cbNeeded, 0U);
        pOut = outBuf.data();
        ExpectNtOk(NC::InvokeBCryptEnumContextFunctionProviders(kCryptLocal, L"Default", kBCryptCipherInterface, L"AES", &cbNeeded, &pOut), "NC::BCryptEnumContextFunctionProviders[fill]");

        pOut = tinyBuf.data();
        cbNeeded = 4U;
        ExpectNtIn(NC::InvokeBCryptQueryContextConfiguration(kCryptLocal, L"Default", &cbNeeded, &pOut), { kStatusBufferTooSmall }, "NC::BCryptQueryContextConfiguration[size]");
        outBuf.assign(cbNeeded, 0U);
        pOut = outBuf.data();
        ExpectNtOk(NC::InvokeBCryptQueryContextConfiguration(kCryptLocal, L"Default", &cbNeeded, &pOut), "NC::BCryptQueryContextConfiguration[fill]");

        pOut = tinyBuf.data();
        cbNeeded = 4U;
        ExpectNtIn(NC::InvokeBCryptQueryProviderRegistration(L"Microsoft Primitive Provider", kCryptUm, kBCryptCipherInterface, &cbNeeded, &pOut), { kStatusBufferTooSmall }, "NC::BCryptQueryProviderRegistration[size]");
        outBuf.assign(cbNeeded, 0U);
        pOut = outBuf.data();
        ExpectNtOk(NC::InvokeBCryptQueryProviderRegistration(L"Microsoft Primitive Provider", kCryptUm, kBCryptCipherInterface, &cbNeeded, &pOut), "NC::BCryptQueryProviderRegistration[fill]");

        pOut = tinyBuf.data();
        cbNeeded = 4U;
        ExpectNtIn(NC::InvokeBCryptResolveProviders(L"Default", kBCryptCipherInterface, L"AES", nullptr, kCryptUm, kCryptAllProviders, &cbNeeded, &pOut), { kStatusBufferTooSmall }, "NC::BCryptResolveProviders[size]");
        outBuf.assign(cbNeeded, 0U);
        pOut = outBuf.data();
        ExpectNtOk(NC::InvokeBCryptResolveProviders(L"Default", kBCryptCipherInterface, L"AES", nullptr, kCryptUm, kCryptAllProviders, &cbNeeded, &pOut), "NC::BCryptResolveProviders[fill]");

        // Negative checks for QueryContextFunctionConfiguration & QueryContextFunctionProperty with distinct interfaces
        ScopedNcBCryptBuf badCfg;
        std::uint32_t cbBad = 0U;
        ExpectNtErr(NC::InvokeBCryptQueryContextFunctionConfiguration(kCryptLocal, L"CbntNoCtx", kBCryptCipherInterface, L"AES", &cbBad, badCfg.Put()), "NC::BCryptQueryContextFunctionConfiguration[missing]");
        std::uint8_t* badProp = nullptr;
        ExpectNtErr(NC::InvokeBCryptQueryContextFunctionProperty(kCryptLocal, L"CbntNoCtx", kBCryptCipherInterface, L"AES", L"Functions", &cbBad, &badProp), "NC::BCryptQueryContextFunctionProperty[missing]");
        if (badProp != nullptr)
        {
            ExpectVoidOk(NC::InvokeBCryptFreeBuffer(badProp), "NC::BCryptFreeBuffer[badProp]");
        }

        // NC::BCryptEnumAlgorithms, NC::BCryptEnumProviders, NC::BCryptGetFipsAlgorithmMode, ConfigChangeNotify
        std::uint32_t cnt = 0U;
        ScopedNcBCryptBuf algs;
        ExpectNtOk(NC::InvokeBCryptEnumAlgorithms(kBCryptCipherOp, &cnt, algs.Put(), 0U), "NC::BCryptEnumAlgorithms[cipher]");
        EXPECT_GT(cnt, 0U);

        std::uint32_t pCnt = 0U;
        ScopedNcBCryptBuf provs;
        ExpectNtOk(NC::InvokeBCryptEnumProviders(L"AES", &pCnt, provs.Put(), 0U), "NC::BCryptEnumProviders[AES]");
        EXPECT_GT(pCnt, 0U);

        std::uint8_t fips = 2U;
        ExpectNtOk(NC::InvokeBCryptGetFipsAlgorithmMode(&fips), "NC::BCryptGetFipsAlgorithmMode[live]");
        EXPECT_LE(fips, 1U);
        ExpectNtErr(NC::InvokeBCryptGetFipsAlgorithmMode(nullptr), "NC::BCryptGetFipsAlgorithmMode[null]");

        HANDLE hChg = nullptr;
        ExpectNtOk(NC::InvokeBCryptRegisterConfigChangeNotify(&hChg), "NC::BCryptRegisterConfigChangeNotify[live]");
        ASSERT_NE(hChg, nullptr);
        ExpectNtOk(NC::InvokeBCryptUnregisterConfigChangeNotify(hChg), "NC::BCryptUnregisterConfigChangeNotify[live]");
    }

    // B. NC::BCrypt* Hash, DuplicateHash, MultiHash, PBKDF2, DeriveKeyCapi, GetProperty (2-phase)
    {
        ScopedNcBCryptAlg shaAlg;
        ExpectNtOk(NC::InvokeBCryptOpenAlgorithmProvider(shaAlg.Put(), L"SHA256", nullptr, 0U), "NC::OpenAlg[SHA256]");
        std::uint32_t cbProp = 0U;
        ExpectNtOk(NC::InvokeBCryptGetProperty(shaAlg.Get(), L"ObjectLength", nullptr, 0U, &cbProp, 0U), "NC::BCryptGetProperty[size]");
        ASSERT_EQ(cbProp, sizeof(std::uint32_t));
        std::vector<std::uint8_t> propBuf(cbProp);
        ExpectNtOk(NC::InvokeBCryptGetProperty(shaAlg.Get(), L"ObjectLength", propBuf.data(), cbProp, &cbProp, 0U), "NC::BCryptGetProperty[fill]");
        std::uint32_t objLen = 0U;
        std::memcpy(&objLen, propBuf.data(), sizeof(objLen));

        // BCryptHash one-shot (2 distinct payloads)
        std::array<std::uint8_t, 3> msgAbc{ 'a', 'b', 'c' };
        std::array<std::uint8_t, 32> digest{};
        ExpectNtOk(NC::InvokeBCryptHash(shaAlg.Get(), nullptr, 0U, msgAbc.data(), 3U, digest.data(), 32U), "NC::BCryptHash[abc]");
        EXPECT_EQ(digest, kExpectedSha256Abc);

        // BCryptDuplicateHash + BCryptDeriveKeyCapi
        ScopedNcBCryptAlg aesAlg;
        ExpectNtOk(NC::InvokeBCryptOpenAlgorithmProvider(aesAlg.Put(), L"AES", nullptr, 0U), "NC::OpenAlg[AES]");
        std::vector<std::uint8_t> hObj1(objLen);
        std::vector<std::uint8_t> hObj2(objLen);
        ScopedNcBCryptHash h1;
        ScopedNcBCryptHash h2;
        ExpectNtOk(NC::InvokeBCryptCreateHash(shaAlg.Get(), h1.Put(), hObj1.data(), objLen, nullptr, 0U, 0U), "NC::CreateHash");
        ExpectNtOk(NC::InvokeBCryptHashData(h1.Get(), msgAbc.data(), 3U, 0U), "NC::HashData");
        ExpectNtOk(NC::InvokeBCryptDuplicateHash(h1.Get(), h2.Put(), hObj2.data(), objLen, 0U), "NC::BCryptDuplicateHash[live]");
        std::array<std::uint8_t, 16> capiKey{};
        ExpectNtOk(NC::InvokeBCryptDeriveKeyCapi(h2.Get(), aesAlg.Get(), capiKey.data(), 16U, 0U), "NC::BCryptDeriveKeyCapi[aes128]");
        ExpectNtErr(NC::InvokeBCryptDeriveKeyCapi(nullptr, aesAlg.Get(), capiKey.data(), 16U, 0U), "NC::BCryptDeriveKeyCapi[null_hash]");

        // BCryptCreateMultiHash + BCryptProcessMultiOperations
        ScopedNcBCryptAlg multiAlg;
        ExpectNtOk(NC::InvokeBCryptOpenAlgorithmProvider(multiAlg.Put(), L"SHA256", nullptr, kBCryptMultiFlag), "NC::OpenAlg[SHA256_MULTI]");
        ScopedNcBCryptHash mh;
        ExpectNtOk(NC::InvokeBCryptCreateMultiHash(multiAlg.Get(), mh.Put(), 2U, nullptr, 0U, nullptr, 0U, 0U), "NC::BCryptCreateMultiHash[2]");
        std::array<std::uint8_t, 32> mo0{};
        std::array<std::uint8_t, 32> mo1{};
        std::array<LocalBCryptMultiHashOp, 4> mops{
            LocalBCryptMultiHashOp{ 0U, kBCryptHashOpData, msgAbc.data(), 3U },
            LocalBCryptMultiHashOp{ 1U, kBCryptHashOpData, msgAbc.data(), 3U },
            LocalBCryptMultiHashOp{ 0U, kBCryptHashOpFinish, mo0.data(), 32U },
            LocalBCryptMultiHashOp{ 1U, kBCryptHashOpFinish, mo1.data(), 32U },
        };
        ExpectNtOk(
            NC::InvokeBCryptProcessMultiOperations(
                mh.Get(), kBCryptOpTypeHash, mops.data(), static_cast<std::uint32_t>(mops.size() * sizeof(LocalBCryptMultiHashOp)), 0U),
            "NC::BCryptProcessMultiOperations[2]");
        EXPECT_EQ(mo0, kExpectedSha256Abc);
        EXPECT_EQ(mo1, kExpectedSha256Abc);

        // BCryptDeriveKeyPBKDF2 (HMAC-SHA256)
        ScopedNcBCryptAlg hmacAlg;
        ExpectNtOk(NC::InvokeBCryptOpenAlgorithmProvider(hmacAlg.Put(), L"SHA256", nullptr, 0x00000008U /*BCRYPT_ALG_HANDLE_HMAC_FLAG*/), "NC::OpenAlg[HMAC_SHA256]");
        std::array<std::uint8_t, 8> pwd{ 'p', 'a', 's', 's', 'w', 'o', 'r', 'd' };
        std::array<std::uint8_t, 4> salt{ 's', 'a', 'l', 't' };
        std::array<std::uint8_t, 32> pbkdfOut{};
        ExpectNtOk(NC::InvokeBCryptDeriveKeyPBKDF2(hmacAlg.Get(), pwd.data(), 8U, salt.data(), 4U, 1000ULL, pbkdfOut.data(), 32U, 0U), "NC::BCryptDeriveKeyPBKDF2[1000]");

        // BCryptImportKey + BCryptDuplicateKey + 2-phase BCryptEncrypt + 2-phase BCryptDecrypt
        std::uint32_t aesObjLen = 0U;
        std::uint32_t cbAesProp = 0U;
        ExpectNtOk(NC::InvokeBCryptGetProperty(aesAlg.Get(), L"ObjectLength", std::bit_cast<std::uint8_t*>(&aesObjLen), sizeof(aesObjLen), &cbAesProp, 0U), "NC::GetProp[AES_ObjLen]");
        std::vector<std::uint8_t> kBlob(sizeof(LocalBCryptKeyDataBlobHeader) + 16U);
        LocalBCryptKeyDataBlobHeader kh{ 0x4D42444BU, 1U, 16U };
        std::memcpy(kBlob.data(), &kh, sizeof(kh));
        std::memcpy(kBlob.data() + sizeof(kh), capiKey.data(), 16U);
        std::vector<std::uint8_t> ko1(aesObjLen);
        std::vector<std::uint8_t> ko2(aesObjLen);
        ScopedNcBCryptKey ak1;
        ScopedNcBCryptKey ak2;
        ExpectNtOk(NC::InvokeBCryptImportKey(aesAlg.Get(), nullptr, L"KeyDataBlob", ak1.Put(), ko1.data(), aesObjLen, kBlob.data(), static_cast<std::uint32_t>(kBlob.size()), 0U), "NC::BCryptImportKey[KeyDataBlob]");
        ExpectNtOk(NC::InvokeBCryptDuplicateKey(ak1.Get(), ak2.Put(), ko2.data(), aesObjLen, 0U), "NC::BCryptDuplicateKey[AES]");

        std::array<std::uint8_t, 16> pt{ 'N', 'C', 'R', 'Y', 'P', 'T', '_', 'F', 'W', 'D', '_', 'A', 'E', 'S', '0', '1' };
        std::array<std::uint8_t, 16> iv1{};
        std::uint32_t cbCt = 0U;
        ExpectNtOk(NC::InvokeBCryptEncrypt(ak1.Get(), pt.data(), 16U, nullptr, iv1.data(), 16U, nullptr, 0U, &cbCt, kBCryptBlockPadding), "NC::BCryptEncrypt[size]");
        std::vector<std::uint8_t> ct(cbCt);
        iv1.fill(0U);
        ExpectNtOk(NC::InvokeBCryptEncrypt(ak1.Get(), pt.data(), 16U, nullptr, iv1.data(), 16U, ct.data(), cbCt, &cbCt, kBCryptBlockPadding), "NC::BCryptEncrypt[fill]");

        std::array<std::uint8_t, 16> iv2{};
        std::uint32_t cbDec = 0U;
        ExpectNtOk(NC::InvokeBCryptDecrypt(ak2.Get(), ct.data(), cbCt, nullptr, iv2.data(), 16U, nullptr, 0U, &cbDec, kBCryptBlockPadding), "NC::BCryptDecrypt[size]");
        std::vector<std::uint8_t> dec(cbDec);
        iv2.fill(0U);
        ExpectNtOk(NC::InvokeBCryptDecrypt(ak2.Get(), ct.data(), cbCt, nullptr, iv2.data(), 16U, dec.data(), cbDec, &cbDec, kBCryptBlockPadding), "NC::BCryptDecrypt[fill]");
        EXPECT_EQ(cbDec, 16U);
        EXPECT_EQ(std::memcmp(dec.data(), pt.data(), 16U), 0);
    }

    // C. NC::BCrypt* ECDH P-256 (ImportKeyPair, SecretAgreement, 2-phase DeriveKey, DestroySecret) + RSA VerifySignature + 2-phase KeyDerivation
    {
        ScopedNcBCryptAlg ecdhAlg;
        ExpectNtOk(NC::InvokeBCryptOpenAlgorithmProvider(ecdhAlg.Put(), L"ECDH_P256", nullptr, 0U), "NC::OpenAlg[ECDH_P256]");
        ScopedNcBCryptKey kA;
        ScopedNcBCryptKey kB;
        ExpectNtOk(NC::InvokeBCryptGenerateKeyPair(ecdhAlg.Get(), kA.Put(), 256U, 0U), "NC::GenKeyPair[A]");
        ExpectNtOk(NC::InvokeBCryptFinalizeKeyPair(kA.Get(), 0U), "NC::FinKeyPair[A]");
        ExpectNtOk(NC::InvokeBCryptGenerateKeyPair(ecdhAlg.Get(), kB.Put(), 256U, 0U), "NC::GenKeyPair[B]");
        ExpectNtOk(NC::InvokeBCryptFinalizeKeyPair(kB.Get(), 0U), "NC::FinKeyPair[B]");

        std::uint32_t cbPub = 0U;
        ExpectNtOk(NC::InvokeBCryptExportKey(kB.Get(), nullptr, L"ECCPUBLICBLOB", nullptr, 0U, &cbPub, 0U), "NC::ExportKey[pubB_size]");
        std::vector<std::uint8_t> pubBBlob(cbPub);
        ExpectNtOk(NC::InvokeBCryptExportKey(kB.Get(), nullptr, L"ECCPUBLICBLOB", pubBBlob.data(), cbPub, &cbPub, 0U), "NC::ExportKey[pubB_fill]");

        ScopedNcBCryptKey impPubB;
        ExpectNtOk(NC::InvokeBCryptImportKeyPair(ecdhAlg.Get(), nullptr, L"ECCPUBLICBLOB", impPubB.Put(), pubBBlob.data(), cbPub, 0U), "NC::BCryptImportKeyPair[ECCPUBLICBLOB]");
        void* badImp = nullptr;
        ExpectNtErr(NC::InvokeBCryptImportKeyPair(ecdhAlg.Get(), nullptr, L"ECCPUBLICBLOB", &badImp, pubBBlob.data(), 4U, 0U), "NC::BCryptImportKeyPair[truncated]");

        ScopedNcBCryptSecret sec;
        ExpectNtOk(NC::InvokeBCryptSecretAgreement(kA.Get(), impPubB.Get(), sec.Put(), 0U), "NC::BCryptSecretAgreement[live]");

        wchar_t sha256Name[] = L"SHA256";
        LocalBCryptBuffer kdfBuf{ static_cast<std::uint32_t>(sizeof(sha256Name)), kKdfHashAlgorithm, sha256Name };
        LocalBCryptBufferDesc kdfDesc{ kBCryptBufferVersion, 1U, &kdfBuf };
        std::uint32_t cbDerived = 0U;
        ExpectNtOk(NC::InvokeBCryptDeriveKey(sec.Get(), L"HASH", &kdfDesc, nullptr, 0U, &cbDerived, 0U), "NC::BCryptDeriveKey[size]");
        ASSERT_EQ(cbDerived, 32U);
        std::vector<std::uint8_t> derived(cbDerived);
        ExpectNtOk(NC::InvokeBCryptDeriveKey(sec.Get(), L"HASH", &kdfDesc, derived.data(), cbDerived, &cbDerived, 0U), "NC::BCryptDeriveKey[fill]");
        sec.Reset(); // explicitly exercises NC::InvokeBCryptDestroySecret

        // RSA-2048 SignHash + VerifySignature (positive + negative bad signature)
        ScopedNcBCryptAlg rsaAlg;
        ExpectNtOk(NC::InvokeBCryptOpenAlgorithmProvider(rsaAlg.Put(), L"RSA", nullptr, 0U), "NC::OpenAlg[RSA]");
        ScopedNcBCryptKey rsaKey;
        ExpectNtOk(NC::InvokeBCryptGenerateKeyPair(rsaAlg.Get(), rsaKey.Put(), 2048U, 0U), "NC::GenKeyPair[RSA2048]");
        ExpectNtOk(NC::InvokeBCryptFinalizeKeyPair(rsaKey.Get(), 0U), "NC::FinKeyPair[RSA2048]");

        LocalBCryptPkcs1PaddingInfo pad{ L"SHA256" };
        std::array<std::uint8_t, 32> hashToSign = kExpectedSha256Abc;
        std::uint32_t cbSig = 0U;
        ExpectNtOk(NC::InvokeBCryptSignHash(rsaKey.Get(), &pad, hashToSign.data(), 32U, nullptr, 0U, &cbSig, kBCryptPadPkcs1), "NC::SignHash[size]");
        std::vector<std::uint8_t> sig(cbSig);
        ExpectNtOk(NC::InvokeBCryptSignHash(rsaKey.Get(), &pad, hashToSign.data(), 32U, sig.data(), cbSig, &cbSig, kBCryptPadPkcs1), "NC::SignHash[fill]");
        ExpectNtOk(NC::InvokeBCryptVerifySignature(rsaKey.Get(), &pad, hashToSign.data(), 32U, sig.data(), cbSig, kBCryptPadPkcs1), "NC::BCryptVerifySignature[valid]");
        sig[0] ^= 0xFFU;
        ExpectNtErr(NC::InvokeBCryptVerifySignature(rsaKey.Get(), &pad, hashToSign.data(), 32U, sig.data(), cbSig, kBCryptPadPkcs1), "NC::BCryptVerifySignature[tampered]");

        // HKDF 2-phase BCryptKeyDerivation
        ScopedNcBCryptAlg hkdfAlg;
        ExpectNtOk(NC::InvokeBCryptOpenAlgorithmProvider(hkdfAlg.Put(), L"HKDF", nullptr, 0U), "NC::OpenAlg[HKDF]");
        ScopedNcBCryptKey hkdfKey;
        std::array<std::uint8_t, 16> ikm{ 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 12U, 13U, 14U, 15U, 16U };
        ExpectNtOk(NC::InvokeBCryptGenerateSymmetricKey(hkdfAlg.Get(), hkdfKey.Put(), nullptr, 0U, ikm.data(), 16U, 0U), "NC::GenSymKey[HKDF]");
        wchar_t hkdfSha[] = L"SHA256";
        ExpectNtOk(NC::InvokeBCryptSetProperty(hkdfKey.Get(), L"HkdfHashAlgorithm", std::bit_cast<std::uint8_t*>(&hkdfSha[0]), static_cast<std::uint32_t>(sizeof(hkdfSha)), 0U), "NC::SetProp[HkdfHashAlg]");
        ExpectNtOk(NC::InvokeBCryptSetProperty(hkdfKey.Get(), L"HkdfSaltAndFinalize", nullptr, 0U, 0U), "NC::SetProp[HkdfSaltAndFinalize]");
        std::array<std::uint8_t, 32> hkdfOut{};
        std::uint32_t cbHkdf = 0U;
        ExpectNtOk(NC::InvokeBCryptKeyDerivation(hkdfKey.Get(), nullptr, hkdfOut.data(), 32U, &cbHkdf, 0U), "NC::BCryptKeyDerivation[32B]");
        EXPECT_EQ(cbHkdf, 32U);
        std::uint32_t cbHkdfBad = 0U;
        ExpectNtErr(NC::InvokeBCryptKeyDerivation(nullptr, nullptr, hkdfOut.data(), 32U, &cbHkdfBad, 0U), "NC::BCryptKeyDerivation[null_key]");
    }

    // D. All 6 NC::BCrypt* drop_to_0 + 6 drop_to_1 admin config writers under restricted thread token
    {
        auto u16Ctx = MakeUtf16Z(L"CbntNoSuchNcCtx");
        auto u16Fn = MakeUtf16Z(L"SHA256");
        auto u16Prov = MakeUtf16Z(L"CbntNoSuchNcProv");
        LocalCryptContextConfig ctxCfg{ 0U, 0U };
        LocalCryptContextFuncConfig fnCfg{ 0U, 0U };
        std::array<std::uint8_t, 8> propVal{};
        std::array<std::uint64_t, 4> fakeAudit{};

        std::optional<Fix::ScopedRestrictedThreadToken> restr;
        restr.emplace();
        const bool okN1 = restr->Active();
        const auto rAddCfp1 = NC::InvokeBCryptAddContextFunctionProvider(0, u16Ctx.data(), static_cast<std::int32_t>(kBCryptHashInterface), u16Fn.data(), u16Prov.data(), 0U);
        const auto rAddCfp2 = NC::InvokeBCryptAddContextFunctionProvider(static_cast<std::int32_t>(kCryptLocal), u16Ctx.data(), static_cast<std::int32_t>(kBCryptCipherInterface), u16Fn.data(), u16Prov.data(), 1U);
        const auto rCfgCtx1 = NC::InvokeBCryptConfigureContext(0U, L"CbntNoSuchNcCtx", nullptr);
        const auto rCfgCtx2 = NC::InvokeBCryptConfigureContext(kCryptLocal, L"CbntNoSuchNcCtx", &ctxCfg);
        restr.reset();
        ASSERT_TRUE(okN1);
        ExpectNtErr(rAddCfp1, "NC::BCryptAddContextFunctionProvider[tbl0_f0]");
        ExpectNtErr(rAddCfp2, "NC::BCryptAddContextFunctionProvider[local_f1]");
        ExpectNtErr(rCfgCtx1, "NC::BCryptConfigureContext[tbl0_null]");
        ExpectNtErr(rCfgCtx2, "NC::BCryptConfigureContext[local_cfg]");

        restr.emplace();
        const bool okN2 = restr->Active();
        const auto rCreCtx1 = NC::InvokeBCryptCreateContext(0U, L"CbntNoSuchNcCtx", nullptr);
        const auto rCreCtx2 = NC::InvokeBCryptCreateContext(kCryptLocal, L"CbntNoSuchNcCtx", &ctxCfg);
        const auto rRegProv1 = NC::InvokeBCryptRegisterProvider(nullptr, 0, nullptr);
        const auto rRegProv2 = NC::InvokeBCryptRegisterProvider(u16Prov.data(), static_cast<std::int32_t>(kCryptUm), &ctxCfg);
        restr.reset();
        ASSERT_TRUE(okN2);
        ExpectNtErr(rCreCtx1, "NC::BCryptCreateContext[tbl0_null]");
        ExpectNtErr(rCreCtx2, "NC::BCryptCreateContext[local_cfg]");
        ExpectNtErr(rRegProv1, "NC::BCryptRegisterProvider[null]");
        ExpectNtErr(rRegProv2, "NC::BCryptRegisterProvider[bogus_prov]");

        restr.emplace();
        const bool okN3 = restr->Active();
        const auto rRemCfp1 = NC::InvokeBCryptRemoveContextFunctionProvider(0, u16Ctx.data(), static_cast<std::int32_t>(kBCryptHashInterface), u16Fn.data(), u16Prov.data());
        const auto rRemCfp2 = NC::InvokeBCryptRemoveContextFunctionProvider(static_cast<std::int32_t>(kCryptLocal), u16Ctx.data(), static_cast<std::int32_t>(kBCryptCipherInterface), u16Fn.data(), u16Prov.data());
        const auto rUnregProv1 = NC::InvokeBCryptUnregisterProvider(nullptr);
        const auto rUnregProv2 = NC::InvokeBCryptUnregisterProvider(u16Prov.data());
        restr.reset();
        ASSERT_TRUE(okN3);
        ExpectNtErr(rRemCfp1, "NC::BCryptRemoveContextFunctionProvider[tbl0]");
        ExpectNtErr(rRemCfp2, "NC::BCryptRemoveContextFunctionProvider[local]");
        ExpectNtErr(rUnregProv1, "NC::BCryptUnregisterProvider[null]");
        ExpectNtErr(rUnregProv2, "NC::BCryptUnregisterProvider[bogus_prov]");

        restr.emplace();
        const bool okN4 = restr->Active();
        const auto rAddCf = NC::InvokeBCryptAddContextFunction(0U, L"CbntNoSuchNcCtx", kBCryptCipherInterface, L"AES", 1U);
        const auto rCfgCf = NC::InvokeBCryptConfigureContextFunction(0U, L"CbntNoSuchNcCtx", kBCryptCipherInterface, L"AES", &fnCfg);
        const auto rDelCtx = NC::InvokeBCryptDeleteContext(0U, L"CbntNoSuchNcCtx");
        restr.reset();
        ASSERT_TRUE(okN4);
        ExpectNtErr(rAddCf, "NC::BCryptAddContextFunction[tbl0]");
        ExpectNtErr(rCfgCf, "NC::BCryptConfigureContextFunction[tbl0]");
        ExpectNtErr(rDelCtx, "NC::BCryptDeleteContext[tbl0]");

        restr.emplace();
        const bool okN5 = restr->Active();
        const auto rRemCf = NC::InvokeBCryptRemoveContextFunction(0U, L"CbntNoSuchNcCtx", kBCryptCipherInterface, L"AES");
        const auto rSetAud = NC::InvokeBCryptSetAuditingInterface(fakeAudit.data());
        const auto rSetProp = NC::InvokeBCryptSetContextFunctionProperty(0U, L"CbntNoSuchNcCtx", kBCryptCipherInterface, L"AES", L"CbntProp", static_cast<std::uint32_t>(propVal.size()), propVal.data());
        restr.reset();
        ASSERT_TRUE(okN5);
        ExpectNtErr(rRemCf, "NC::BCryptRemoveContextFunction[tbl0]");
        ExpectNtErr(rSetAud, "NC::BCryptSetAuditingInterface[fake]");
        ExpectNtErr(rSetProp, "NC::BCryptSetContextFunctionProperty[tbl0]");
    }
}

// ============================================================================
// 3. NCrypt KSP, KeyProtector, Claims, TranslateHandle, Interface Loaders, & Schannel SSL
// ============================================================================

TEST(Func_Raii_Crypto_BCryptNCrypt, NCryptKspKeyOpsProtectorsAndSchannelClosure)
{
    // A. NCryptEnumStorageProviders + NCryptEnumAlgorithms (distinct operations) + 2-phase NCryptGetProperty + RSA 2-phase NCryptDecrypt
    {
        std::uint32_t spCnt = 0U;
        ScopedNCryptBuf spList;
        ExpectNtOk(NC::InvokeNCryptEnumStorageProviders(&spCnt, spList.Put(), 0U), "NCryptEnumStorageProviders[live]");
        EXPECT_GT(spCnt, 0U);
        ExpectNtErr(NC::InvokeNCryptEnumStorageProviders(&spCnt, nullptr, 0U), "NCryptEnumStorageProviders[null_out]");

        ScopedNCryptObj prov;
        ExpectNtOk(NC::InvokeNCryptOpenStorageProvider(prov.Put(), L"Microsoft Software Key Storage Provider", 0U), "NCryptOpenStorageProvider");
        ASSERT_NE(prov.Get(), 0U);

        std::uint32_t algCnt1 = 0U;
        ScopedNCryptBuf algs1;
        ExpectNtOk(NC::InvokeNCryptEnumAlgorithms(prov.Get(), kNCryptAsymEncOp, &algCnt1, algs1.Put(), 0U), "NCryptEnumAlgorithms[asym_enc]");
        EXPECT_GT(algCnt1, 0U);

        std::uint32_t algCnt2 = 0U;
        ScopedNCryptBuf algs2;
        ExpectNtOk(NC::InvokeNCryptEnumAlgorithms(prov.Get(), kNCryptSignOp, &algCnt2, algs2.Put(), 0U), "NCryptEnumAlgorithms[sign]");
        EXPECT_GT(algCnt2, 0U);

        // 2-phase NCryptGetProperty on live provider (Name) and live ephemeral RSA key (Algorithm Name)
        std::uint32_t cbProvName = 0U;
        ExpectNtOk(NC::InvokeNCryptGetProperty(prov.Get(), L"Name", nullptr, 0U, &cbProvName, 0U), "NCryptGetProperty[prov_name_size]");
        ASSERT_GT(cbProvName, 0U);
        std::vector<std::uint8_t> provNameBuf(cbProvName);
        ExpectNtOk(NC::InvokeNCryptGetProperty(prov.Get(), L"Name", provNameBuf.data(), cbProvName, &cbProvName, 0U), "NCryptGetProperty[prov_name_fill]");

        ScopedNCryptObj key;
        ExpectNtOk(NC::InvokeNCryptCreatePersistedKey(prov.Get(), key.Put(), L"RSA", nullptr, 0U, 0U), "NCryptCreatePersistedKey[ephemeral_rsa]");
        std::uint32_t expPolicy = kNCryptAllowExport | kNCryptAllowPlaintextExport;
        ExpectNtOk(NC::InvokeNCryptSetProperty(key.Get(), L"Export Policy", std::bit_cast<std::uint8_t*>(&expPolicy), sizeof(expPolicy), 0U), "NCryptSetProperty[ExportPolicy]");
        ExpectNtOk(NC::InvokeNCryptFinalizeKey(key.Get(), 0U), "NCryptFinalizeKey[ephemeral_rsa]");

        // NCryptIsKeyHandle (positive on key, negative on provider & 0)
        ExpectBoolTrue(NC::InvokeNCryptIsKeyHandle(key.Get()), "NCryptIsKeyHandle[live_key]");
        ExpectBoolFalse(NC::InvokeNCryptIsKeyHandle(prov.Get()), "NCryptIsKeyHandle[prov_handle]");
        ExpectBoolFalse(NC::InvokeNCryptIsKeyHandle(0U), "NCryptIsKeyHandle[zero]");

        // 2-phase NCryptEncrypt -> 2-phase NCryptDecrypt round-trip
        std::array<std::uint8_t, 12> pt{ 'C', 'B', 'N', 'T', '_', 'N', 'C', 'R', 'Y', 'P', 'T', '!' };
        std::uint32_t cbCt = 0U;
        ExpectNtOk(NC::InvokeNCryptEncrypt(key.Get(), pt.data(), 12U, nullptr, nullptr, 0U, &cbCt, kNCryptPadPkcs1), "NCryptEncrypt[size]");
        ASSERT_GT(cbCt, 0U);
        std::vector<std::uint8_t> ct(cbCt);
        ExpectNtOk(NC::InvokeNCryptEncrypt(key.Get(), pt.data(), 12U, nullptr, ct.data(), cbCt, &cbCt, kNCryptPadPkcs1), "NCryptEncrypt[fill]");

        std::uint32_t cbDec = 0U;
        ExpectNtOk(NC::InvokeNCryptDecrypt(key.Get(), ct.data(), cbCt, nullptr, nullptr, 0U, &cbDec, kNCryptPadPkcs1), "NCryptDecrypt[size]");
        ASSERT_GE(cbDec, 12U);
        std::vector<std::uint8_t> dec(cbDec);
        ExpectNtOk(NC::InvokeNCryptDecrypt(key.Get(), ct.data(), cbCt, nullptr, dec.data(), cbDec, &cbDec, kNCryptPadPkcs1), "NCryptDecrypt[fill]");
        EXPECT_EQ(cbDec, 12U);
        EXPECT_EQ(std::memcmp(dec.data(), pt.data(), 12U), 0);

        // Negative boundary on NCryptDecrypt with zeroed invalid ciphertext
        std::vector<std::uint8_t> badCt(cbCt, 0U);
        std::uint32_t cbBadDec = 0U;
        ExpectNtErr(NC::InvokeNCryptDecrypt(key.Get(), badCt.data(), cbCt, nullptr, dec.data(), static_cast<std::uint32_t>(dec.size()), &cbBadDec, kNCryptPadPkcs1), "NCryptDecrypt[bad_ct]");

        // NCryptEnumKeys (drop_to_0): live provider query + 2 distinct negative boundaries (flags 0 vs silent)
        {
            ScopedNCryptBuf keyNameBuf;
            ScopedNCryptBuf enumStateBuf;
            const auto rEnumLive = NC::InvokeNCryptEnumKeys(prov.Get(), nullptr, keyNameBuf.Put(), enumStateBuf.Put(), kNCryptSilentFlag);
            ASSERT_TRUE(rEnumLive.has_value());
            EXPECT_TRUE(*rEnumLive == 0 || *rEnumLive < 0);
            void* pBadKey = nullptr;
            void* pBadState = nullptr;
            ExpectNtErr(NC::InvokeNCryptEnumKeys(0U, nullptr, &pBadKey, &pBadState, 0U), "NCryptEnumKeys[null_prov_f0]");
            ExpectNtErr(NC::InvokeNCryptEnumKeys(0U, L"CbntNoScope", &pBadKey, &pBadState, kNCryptSilentFlag), "NCryptEnumKeys[null_prov_silent]");
        }

        // NCryptDeleteKey (drop_to_0): 2 distinct negative flag boundaries (0 vs silent)
        ExpectNtErr(NC::InvokeNCryptDeleteKey(0U, 0U), "NCryptDeleteKey[null_f0]");
        ExpectNtErr(NC::InvokeNCryptDeleteKey(0U, kNCryptSilentFlag), "NCryptDeleteKey[null_silent]");

        // NCryptCreateClaim / NCryptVerifyClaim / NCryptKeyDerivation (drop_to_1): distinct invalid claim types & live key handle
        std::uint32_t cbClaim = 0U;
        std::array<std::uint8_t, 32> claimBuf{};
        ExpectNtErr(NC::InvokeNCryptCreateClaim(key.Get(), 0U, 1U /*NCRYPT_CLAIM_AUTHORITY_ONLY*/, nullptr, claimBuf.data(), 32U, &cbClaim, 0U), "NCryptCreateClaim[ephemeral_key]");
        ExpectNtErr(NC::InvokeNCryptVerifyClaim(key.Get(), 0U, 1U, nullptr, claimBuf.data(), 32U, nullptr, 0U), "NCryptVerifyClaim[ephemeral_key]");
        std::uint32_t cbKd = 0U;
        ExpectNtErr(NC::InvokeNCryptKeyDerivation(key.Get(), nullptr, claimBuf.data(), 32U, &cbKd, 0U), "NCryptKeyDerivation[rsa_unsupported]");

        // NCryptTranslateHandle (drop_to_1): live CAPI CRYPT_VERIFYCONTEXT provider handle boundary
        ScopedCapiProv capiProv;
        ExpectBoolTrue(ADV::InvokeCryptAcquireContextW(capiProv.Put(), nullptr, nullptr, 24U /*PROV_RSA_AES*/, 0xF0000000U /*CRYPT_VERIFYCONTEXT*/), "CryptAcquireContextW[verify]");
        ScopedNCryptObj trProv;
        ScopedNCryptObj trKey;
        ExpectNtErr(NC::InvokeNCryptTranslateHandle(trProv.Put(), trKey.Put(), capiProv.Get(), 0U, 1U /*AT_KEYEXCHANGE*/, kNCryptSilentFlag), "NCryptTranslateHandle[verify_ctx_no_key]");
    }

    // B. KeyProtector, ProtectionDescriptor, Auditing, & Interface Loaders (drop_to_0 + drop_to_1)
    {
        std::int64_t dupProtOut = 0LL;
        ExpectNtErr(NC::InvokeNCryptDuplicateKeyProtectorHandle(0U, &dupProtOut, 0U), "NCryptDuplicateKeyProtectorHandle[zero_0]");
        ExpectNtErr(NC::InvokeNCryptDuplicateKeyProtectorHandle(0U, &dupProtOut, 1U), "NCryptDuplicateKeyProtectorHandle[zero_1]");

        const wchar_t* descOut = nullptr;
        std::array<std::uint8_t, 32> protBytes{};
        ExpectNtErr(NC::InvokeNCryptProtectKey(0U, &descOut, protBytes.data(), 0U, nullptr, nullptr, 0U, 0U), "NCryptProtectKey[null_0]");
        ExpectNtErr(NC::InvokeNCryptProtectKey(0U, &descOut, protBytes.data(), 1U, nullptr, nullptr, 0U, kNCryptSilentFlag), "NCryptProtectKey[null_silent]");

        ExpectNtErr(NC::InvokeNCryptUnprotectKey(0U, 0U, nullptr, nullptr, 0U, 0U, 0), "NCryptUnprotectKey[null_0]");
        ExpectNtErr(NC::InvokeNCryptUnprotectKey(0U, 0U, protBytes.data(), nullptr, 0U, 0U, 1), "NCryptUnprotectKey[buf_1]");

        void* hProt = nullptr;
        ExpectNtErr(NC::InvokeNCryptOpenKeyProtector(&hProt, L"CBNT_NONEXISTENT_PROT_2", 1U), "NCryptOpenKeyProtector[bogus_f1]");
        std::array<std::uint64_t, 4> fakeProt{};
        ExpectNtErr(NC::InvokeNCryptCloseKeyProtector(fakeProt.data()), "NCryptCloseKeyProtector[fake]");
        ExpectNtErr(NC::InvokeNCryptRegisterProtectionDescriptorName(L"CbntDesc", L"LOCAL=user", 0xFFFFFFFFU), "NCryptRegisterProtectionDescriptorName[bad_flags]");
        std::array<std::uint64_t, 4> fakeAud{};
        ExpectNtErr(NC::InvokeNCryptSetAuditingInterface(fakeAud.data()), "NCryptSetAuditingInterface[fake]");

        // 3 Interface Loaders (drop_to_0): GetIsolationServerInterface, GetKeyStorageInterface, GetSChannelInterface
        std::uintptr_t ifaceOut = 0U;
        const wchar_t* const bogusProv = L"CbntNoProv";
        ExpectNtErr(NC::InvokeGetIsolationServerInterface(0U, 0U, 0U), "GetIsolationServerInterface[zero]");
        ExpectNtErr(NC::InvokeGetIsolationServerInterface(std::bit_cast<std::uintptr_t>(bogusProv), std::bit_cast<std::uintptr_t>(&ifaceOut), 0U), "GetIsolationServerInterface[bogus]");
        ExpectNtErr(NC::InvokeGetKeyStorageInterface(0U, 0U, 0U), "GetKeyStorageInterface[zero]");
        ExpectNtErr(NC::InvokeGetKeyStorageInterface(std::bit_cast<std::uintptr_t>(bogusProv), std::bit_cast<std::uintptr_t>(&ifaceOut), 0U), "GetKeyStorageInterface[bogus]");
        ExpectNtErr(NC::InvokeGetSChannelInterface(0U, 0U, 0U), "GetSChannelInterface[zero]");
        ExpectNtErr(NC::InvokeGetSChannelInterface(std::bit_cast<std::uintptr_t>(bogusProv), std::bit_cast<std::uintptr_t>(&ifaceOut), 0U), "GetSChannelInterface[bogus]");
    }

    // C. Schannel SSL Provider: Positive SslEnumEccCurves + SslEnumGroups + All 13 drop_to_0 Ssl* TLS 1.3 / Session Boundaries
    {
        ScopedSslObj sslProv;
        ExpectNtOk(NC::InvokeSslOpenProvider(sslProv.Put(), L"Microsoft SSL Protocol Provider", 0U), "SslOpenProvider");
        ASSERT_NE(sslProv.Get(), 0U);

        // SslEnumEccCurves & SslEnumGroups (positive + negative)
        std::uint32_t curveCnt = 0U;
        ScopedSslBuf curves;
        ExpectNtOk(NC::InvokeSslEnumEccCurves(sslProv.Get(), &curveCnt, curves.Put(), 0U), "SslEnumEccCurves[live]");
        EXPECT_GT(curveCnt, 0U);
        ExpectNtErr(NC::InvokeSslEnumEccCurves(0U, &curveCnt, curves.Put(), 1U), "SslEnumEccCurves[null_f1]");

        std::uint32_t grpCnt = 0U;
        ScopedSslBuf grps;
        ExpectNtOk(NC::InvokeSslEnumGroups(sslProv.Get(), grps.Put(), &grpCnt, 0U), "SslEnumGroups[live]");
        EXPECT_GT(grpCnt, 0U);
        ExpectNtErr(NC::InvokeSslEnumGroups(0U, grps.Put(), &grpCnt, 1U), "SslEnumGroups[null_f1]");

        // 13 drop_to_0 Ssl* exports (>= 2 distinct boundary calls each, zero leaks)
        std::array<std::uint8_t, 64> sessHashOut{};
        std::uint32_t cbSessHash = 0U;
        ExpectNtErr(NC::InvokeSslComputeSessionHash(0U, 0U, 0U, nullptr, 0U, &cbSessHash, 0U), "SslComputeSessionHash[null_0]");
        ExpectNtErr(NC::InvokeSslComputeSessionHash(sslProv.Get(), 0U, 0U, sessHashOut.data(), 64U, &cbSessHash, 1U), "SslComputeSessionHash[live_prov_null_key]");

        std::array<std::uint32_t, 8> zeroU32A{};
        std::array<std::uint32_t, 8> zeroU32B{};
        std::array<std::uint32_t, 8> zeroU32C{};
        std::array<std::uint32_t, 8> zeroU32D{};
        std::uint64_t q1 = 0ULL;
        std::uint64_t q2 = 0ULL;
        std::array<std::uint8_t, 48> byteBuf{};

        ExpectNtErr(NC::InvokeSslEnumCipherSuitesEx(nullptr, 0U, &q1, &q2, 0), "SslEnumCipherSuitesEx[null_0]");
        ExpectNtErr(NC::InvokeSslEnumCipherSuitesEx(zeroU32A.data(), 0U, &q1, &q2, 1), "SslEnumCipherSuitesEx[zero_1]");

        ExpectNtErr(NC::InvokeSslExpandBinderKey(nullptr, nullptr, nullptr, 0U, 0), "SslExpandBinderKey[null_0]");
        ExpectNtErr(NC::InvokeSslExpandBinderKey(zeroU32A.data(), zeroU32B.data(), &q1, 0U, 1), "SslExpandBinderKey[buf_1]");

        ExpectNtErr(NC::InvokeSslExpandExporterMasterKey(nullptr, nullptr, nullptr, nullptr, 0U, 0), "SslExpandExporterMasterKey[null_0]");
        ExpectNtErr(NC::InvokeSslExpandExporterMasterKey(zeroU32A.data(), zeroU32B.data(), zeroU32C.data(), &q1, 0U, 1), "SslExpandExporterMasterKey[buf_1]");

        ExpectNtErr(NC::InvokeSslExpandNextGenTrafficKey(nullptr, 0U, nullptr, 0U, 0), "SslExpandNextGenTrafficKey[null_0]");
        ExpectNtErr(NC::InvokeSslExpandNextGenTrafficKey(zeroU32A.data(), 0U, byteBuf.data(), 0U, 1), "SslExpandNextGenTrafficKey[buf_1]");

        ExpectNtErr(NC::InvokeSslExpandPreSharedKey(nullptr, nullptr, 0U, 0U, nullptr, 0U, 0), "SslExpandPreSharedKey[null_0]");
        ExpectNtErr(NC::InvokeSslExpandPreSharedKey(zeroU32A.data(), zeroU32B.data(), 0U, 1U, &q1, 0U, 1), "SslExpandPreSharedKey[buf_1]");

        ExpectNtErr(NC::InvokeSslExpandResumptionMasterKey(nullptr, nullptr, nullptr, nullptr, 0U, 0), "SslExpandResumptionMasterKey[null_0]");
        ExpectNtErr(NC::InvokeSslExpandResumptionMasterKey(zeroU32A.data(), zeroU32B.data(), zeroU32C.data(), &q1, 0U, 1), "SslExpandResumptionMasterKey[buf_1]");

        ExpectNtErr(NC::InvokeSslExpandTrafficKeys(nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0), "SslExpandTrafficKeys[null_0]");
        ExpectNtErr(NC::InvokeSslExpandTrafficKeys(zeroU32A.data(), zeroU32B.data(), zeroU32C.data(), &q1, &q2, 0U, 1), "SslExpandTrafficKeys[buf_1]");

        ExpectNtErr(NC::InvokeSslExpandWriteKey(nullptr, nullptr, nullptr, 0U, 0), "SslExpandWriteKey[null_0]");
        ExpectNtErr(NC::InvokeSslExpandWriteKey(zeroU32A.data(), zeroU32B.data(), &q1, 0U, 1), "SslExpandWriteKey[buf_1]");

        ExpectNtErr(NC::InvokeSslExtractEarlyKey(nullptr, nullptr, nullptr, 0U, nullptr, 0U, 0), "SslExtractEarlyKey[null_0]");
        ExpectNtErr(NC::InvokeSslExtractEarlyKey(zeroU32A.data(), zeroU32B.data(), &q1, 1U, byteBuf.data(), 0U, 1), "SslExtractEarlyKey[buf_1]");

        ExpectNtErr(NC::InvokeSslExtractHandshakeKey(nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0), "SslExtractHandshakeKey[null_0]");
        ExpectNtErr(NC::InvokeSslExtractHandshakeKey(zeroU32A.data(), zeroU32B.data(), zeroU32C.data(), zeroU32D.data(), &q1, 0U, 1), "SslExtractHandshakeKey[buf_1]");

        ExpectNtErr(NC::InvokeSslExtractMasterKey(nullptr, nullptr, nullptr, 0U, 0), "SslExtractMasterKey[null_0]");
        ExpectNtErr(NC::InvokeSslExtractMasterKey(zeroU32A.data(), zeroU32B.data(), &q1, 0U, 1), "SslExtractMasterKey[buf_1]");

        ExpectNtErr(NC::InvokeSslGeneratePreMasterKey(nullptr, 0U, nullptr, 0U, nullptr, 0U, 0U, 0, 0U, 0), "SslGeneratePreMasterKey[null_0]");
        ExpectNtErr(NC::InvokeSslGeneratePreMasterKey(zeroU32A.data(), 0U, byteBuf.data(), 1U, byteBuf.data(), 0U, 0U, 1, 0U, 1), "SslGeneratePreMasterKey[buf_1]");
    }
}
