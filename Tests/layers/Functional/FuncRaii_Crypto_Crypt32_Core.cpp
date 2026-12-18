/// @file FuncRaii_Crypto_Crypt32_Core.cpp
/// @brief Strongly-typed C++23 RAII functional tests for Crypt32: all 57 drop_to_0 exports
///        (real self-signed cert/store/signing/PKCS8/CTL/PFX2 positive flows + safe boundaries)
///        and Part 1 of drop_to_1 exports (Stores, Certs, CRLs, CTLs, EKU, Names, Chains, Verify).

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <wincrypt.h>

#include <Layers/AdvApi32Exports.h>
#include <Layers/BCryptExports.h>
#include <Layers/Crypt32Exports.h>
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
namespace C32 = CbNt::Layers::Crypt32;
namespace NC = CbNt::Layers::NCrypt;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectNtOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;

constexpr std::uint32_t kX509Asn = X509_ASN_ENCODING;
constexpr std::uint32_t kPkcs7Asn = PKCS_7_ASN_ENCODING;
constexpr std::uint32_t kEncBoth = X509_ASN_ENCODING | PKCS_7_ASN_ENCODING;
constexpr std::uint32_t kCertStoreProvMem = 2U;
constexpr std::uint32_t kCertStoreProvCol = 11U;
constexpr std::uint32_t kCertAddReplace = CERT_STORE_ADD_REPLACE_EXISTING;
constexpr std::uint32_t kCertAddAlways = CERT_STORE_ADD_ALWAYS;

void* UnconstPtr(const void* p) noexcept
{
    return std::bit_cast<void*>(std::bit_cast<std::uintptr_t>(p));
}

const char* IntResourceAnsi(std::uintptr_t id) noexcept
{
    return std::bit_cast<const char*>(id);
}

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

// ============================================================================
// Strongly-typed RAII wrappers (zero cert/store/CRL/CTL/chain/key/heap leaks)
// ============================================================================

class ScopedCertStore final
{
public:
    ScopedCertStore() noexcept = default;
    explicit ScopedCertStore(void* h) noexcept : m_h{ h } {}
    ~ScopedCertStore() noexcept { Reset(); }
    ScopedCertStore(const ScopedCertStore&) = delete;
    ScopedCertStore& operator=(const ScopedCertStore&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectBoolTrue(C32::InvokeCertCloseStore(m_h, 0U), "CertCloseStore[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }
    [[nodiscard]] void** Put() noexcept { Reset(); return &m_h; }

private:
    void* m_h{ nullptr };
};

class ScopedCertCtx final
{
public:
    ScopedCertCtx() noexcept = default;
    explicit ScopedCertCtx(const void* p) noexcept : m_p{ p } {}
    ~ScopedCertCtx() noexcept { Reset(); }
    ScopedCertCtx(const ScopedCertCtx&) = delete;
    ScopedCertCtx& operator=(const ScopedCertCtx&) = delete;

    void Reset(const void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectBoolTrue(C32::InvokeCertFreeCertificateContext(m_p), "CertFreeCertificateContext[dtor]");
        }
        m_p = p;
    }

    const void* Release() noexcept { return std::exchange(m_p, nullptr); }
    [[nodiscard]] const void* Get() const noexcept { return m_p; }
    [[nodiscard]] const CERT_CONTEXT* AsCert() const noexcept { return static_cast<const CERT_CONTEXT*>(m_p); }

private:
    const void* m_p{ nullptr };
};

class ScopedCrlCtx final
{
public:
    ScopedCrlCtx() noexcept = default;
    explicit ScopedCrlCtx(const void* p) noexcept : m_p{ p } {}
    ~ScopedCrlCtx() noexcept { Reset(); }
    ScopedCrlCtx(const ScopedCrlCtx&) = delete;
    ScopedCrlCtx& operator=(const ScopedCrlCtx&) = delete;

    void Reset(const void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectBoolTrue(C32::InvokeCertFreeCRLContext(m_p), "CertFreeCRLContext[dtor]");
        }
        m_p = p;
    }

    const void* Release() noexcept { return std::exchange(m_p, nullptr); }
    [[nodiscard]] const void* Get() const noexcept { return m_p; }
    [[nodiscard]] const CRL_CONTEXT* AsCrl() const noexcept { return static_cast<const CRL_CONTEXT*>(m_p); }

private:
    const void* m_p{ nullptr };
};

class ScopedCtlCtx final
{
public:
    ScopedCtlCtx() noexcept = default;
    explicit ScopedCtlCtx(const void* p) noexcept : m_p{ p } {}
    ~ScopedCtlCtx() noexcept { Reset(); }
    ScopedCtlCtx(const ScopedCtlCtx&) = delete;
    ScopedCtlCtx& operator=(const ScopedCtlCtx&) = delete;

    void Reset(const void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectBoolTrue(C32::InvokeCertFreeCTLContext(m_p), "CertFreeCTLContext[dtor]");
        }
        m_p = p;
    }

    const void* Release() noexcept { return std::exchange(m_p, nullptr); }
    [[nodiscard]] const void* Get() const noexcept { return m_p; }
    [[nodiscard]] const CTL_CONTEXT* AsCtl() const noexcept { return static_cast<const CTL_CONTEXT*>(m_p); }

private:
    const void* m_p{ nullptr };
};

class ScopedChainEngine final
{
public:
    ScopedChainEngine() noexcept = default;
    ~ScopedChainEngine() noexcept { Reset(); }
    ScopedChainEngine(const ScopedChainEngine&) = delete;
    ScopedChainEngine& operator=(const ScopedChainEngine&) = delete;

    void Reset(void* h = nullptr) noexcept
    {
        if (m_h != nullptr)
        {
            ExpectVoidOk(C32::InvokeCertFreeCertificateChainEngine(m_h), "CertFreeCertificateChainEngine[dtor]");
        }
        m_h = h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_h; }
    [[nodiscard]] void** Put() noexcept { Reset(); return &m_h; }

private:
    void* m_h{ nullptr };
};

class ScopedChainCtx final
{
public:
    ScopedChainCtx() noexcept = default;
    explicit ScopedChainCtx(const void* p) noexcept : m_p{ p } {}
    ~ScopedChainCtx() noexcept { Reset(); }
    ScopedChainCtx(const ScopedChainCtx&) = delete;
    ScopedChainCtx& operator=(const ScopedChainCtx&) = delete;

    void Reset(const void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectVoidOk(C32::InvokeCertFreeCertificateChain(m_p), "CertFreeCertificateChain[dtor]");
        }
        m_p = p;
    }

    [[nodiscard]] const void* Get() const noexcept { return m_p; }

private:
    const void* m_p{ nullptr };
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

    [[nodiscard]] void* Get() const noexcept { return m_p; }

private:
    void* m_p{ nullptr };
};

/// @brief Undocumented per-bag PBE/HMAC entry passed as a 4-element table to PFXExportCertStore2
///        (identical to the internal table constructed on the stack by PFXExportCertStore/Ex).
struct Pfx2AlgPara final
{
    const char* pszOid;
    const void* pbPassword;
    std::uint32_t cbPassword;
    const void* pbIterCount;
    std::uint32_t cbIterCount;
};
static_assert(sizeof(Pfx2AlgPara) == (sizeof(void*) == 8U ? 0x28U : 0x14U));
static_assert(offsetof(Pfx2AlgPara, pbPassword) == (sizeof(void*) == 8U ? 0x08U : 0x04U));
static_assert(offsetof(Pfx2AlgPara, cbPassword) == (sizeof(void*) == 8U ? 0x10U : 0x08U));
static_assert(offsetof(Pfx2AlgPara, pbIterCount) == (sizeof(void*) == 8U ? 0x18U : 0x0cU));
static_assert(offsetof(Pfx2AlgPara, cbIterCount) == (sizeof(void*) == 8U ? 0x20U : 0x10U));

/// @brief Ephemeral RAII self-signed X.509 cert + memory store + ephemeral CAPI & CNG RSA-2048 keys.
struct ScopedRaiiCertFixture final
{
    ScopedCertStore store;
    ScopedCertCtx cert;
    std::uintptr_t hCapiProv{ 0U };
    std::uintptr_t hCapiKey{ 0U };
    std::uintptr_t hKsp{ 0U };
    std::uintptr_t hCertKey{ 0U };
    std::vector<std::uint8_t> encodedCrl;
    std::vector<std::uint8_t> encodedCtl;

    ScopedRaiiCertFixture()
    {
        if (const auto acq = ADV::InvokeCryptAcquireContextW(&hCapiProv, nullptr, nullptr, PROV_RSA_AES, CRYPT_VERIFYCONTEXT); acq && *acq != 0)
        {
            ExpectBoolTrue(ADV::InvokeCryptGenKey(hCapiProv, AT_KEYEXCHANGE, (2048U << 16U) | CRYPT_EXPORTABLE, &hCapiKey), "Fixture::CryptGenKey");
        }

        const auto op = NC::InvokeNCryptOpenStorageProvider(&hKsp, L"Microsoft Software Key Storage Provider", 0U);
        if (!op || *op < 0 || hKsp == 0U)
        {
            return;
        }
        const auto ck = NC::InvokeNCryptCreatePersistedKey(hKsp, &hCertKey, L"RSA", nullptr, 0U, 0U);
        if (!ck || *ck < 0 || hCertKey == 0U)
        {
            return;
        }
        std::uint32_t keyBits = 2048U;
        ExpectNtOk(NC::InvokeNCryptSetProperty(hCertKey, L"Length", std::bit_cast<std::uint8_t*>(&keyBits), sizeof(keyBits), 0U), "Fixture::SetLength");
        std::uint32_t expPolicy = 0x00000003U;
        ExpectNtOk(NC::InvokeNCryptSetProperty(hCertKey, L"Export Policy", std::bit_cast<std::uint8_t*>(&expPolicy), sizeof(expPolicy), 0U), "Fixture::SetExport");
        const auto fk = NC::InvokeNCryptFinalizeKey(hCertKey, 0U);
        if (!fk || *fk < 0)
        {
            return;
        }

        std::uint32_t cbName = 0U;
        const auto s1 = C32::InvokeCertStrToNameW(kX509Asn, L"CN=CBNT-Raii-Core, O=CbNtTest", CERT_X500_NAME_STR, nullptr, nullptr, &cbName, nullptr);
        if (!s1 || *s1 == 0 || cbName == 0U)
        {
            return;
        }
        std::vector<std::uint8_t> nameBuf(cbName);
        const auto s2 = C32::InvokeCertStrToNameW(kX509Asn, L"CN=CBNT-Raii-Core, O=CbNtTest", CERT_X500_NAME_STR, nullptr, nameBuf.data(), &cbName, nullptr);
        if (!s2 || *s2 == 0)
        {
            return;
        }

        CERT_NAME_BLOB subjectBlob{ cbName, nameBuf.data() };
        char sigOid[] = "1.2.840.113549.1.1.11";
        CRYPT_ALGORITHM_IDENTIFIER sigAlg{ sigOid, { 0U, nullptr } };

        const auto rCert = C32::InvokeCertCreateSelfSignCertificate(
            hCertKey, &subjectBlob, CERT_CREATE_SELFSIGN_NO_KEY_INFO, nullptr, &sigAlg, nullptr, nullptr, nullptr);
        if (!rCert || *rCert == nullptr)
        {
            return;
        }
        cert.Reset(*rCert);
        ExpectBoolTrue(
            C32::InvokeCertSetCertificateContextProperty(
                cert.Get(), CERT_NCRYPT_KEY_HANDLE_PROP_ID, CERT_STORE_NO_CRYPT_RELEASE_FLAG, std::bit_cast<const void*>(hCertKey)),
            "Fixture::SetCertKeyProp");

        const auto rStore = C32::InvokeCertOpenStore(IntResourceAnsi(kCertStoreProvMem), 0U, 0U, 0U, nullptr);
        if (!rStore || *rStore == nullptr)
        {
            return;
        }
        store.Reset(*rStore);
        void* pStoreCert = nullptr;
        ExpectBoolTrue(C32::InvokeCertAddCertificateContextToStore(store.Get(), cert.Get(), kCertAddReplace, &pStoreCert), "Fixture::AddCertToStore");
        if (pStoreCert != nullptr)
        {
            ExpectBoolTrue(
                C32::InvokeCertSetCertificateContextProperty(
                    pStoreCert, CERT_NCRYPT_KEY_HANDLE_PROP_ID, CERT_STORE_NO_CRYPT_RELEASE_FLAG, std::bit_cast<const void*>(hCertKey)),
                "Fixture::SetStoreCertKeyProp");
            ExpectBoolTrue(C32::InvokeCertFreeCertificateContext(pStoreCert), "Fixture::FreeStoreCert");
        }

        // Build a valid signed DER CRL using our ephemeral RSA-2048 key
        const CERT_CONTEXT* cctx = cert.AsCert();
        CRL_INFO crlInfo{};
        crlInfo.dwVersion = CRL_V2;
        crlInfo.SignatureAlgorithm = sigAlg;
        crlInfo.Issuer = cctx->pCertInfo->Subject;
        crlInfo.ThisUpdate = cctx->pCertInfo->NotBefore;
        crlInfo.NextUpdate = cctx->pCertInfo->NotAfter;
        std::uint32_t cbCrl = 0U;
        if (const auto rc1 = C32::InvokeCryptSignAndEncodeCertificate(
                hCertKey, CERT_NCRYPT_KEY_SPEC, kX509Asn, IntResourceAnsi(3U /*X509_CERT_CRL_TO_BE_SIGNED*/),
                &crlInfo, &sigAlg, nullptr, nullptr, &cbCrl);
            rc1 && *rc1 != 0 && cbCrl > 0U)
        {
            encodedCrl.resize(cbCrl);
            ExpectBoolTrue(
                C32::InvokeCryptSignAndEncodeCertificate(
                    hCertKey, CERT_NCRYPT_KEY_SPEC, kX509Asn, IntResourceAnsi(3U),
                    &crlInfo, &sigAlg, nullptr, encodedCrl.data(), &cbCrl),
                "Fixture::EncodeCrl");
            encodedCrl.resize(cbCrl);
        }

        // Build a valid signed PKCS#7 CTL using CryptMsgSignCTL
        char usageOid[] = "1.3.6.1.5.5.7.3.1";
        char* usageArr[1]{ usageOid };
        char sha256Oid[] = "2.16.840.1.101.3.4.2.1";
        std::array<std::uint8_t, 4> seqBytes{ 0x01U, 0x02U, 0x03U, 0x04U };
        std::array<std::uint8_t, 16> subjBytes{ 0x10U, 0x20U, 0x30U, 0x40U, 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 12U };
        CTL_ENTRY ctlEntry{};
        ctlEntry.SubjectIdentifier.cbData = static_cast<DWORD>(subjBytes.size());
        ctlEntry.SubjectIdentifier.pbData = subjBytes.data();

        CTL_INFO ctlInfo{};
        ctlInfo.dwVersion = CTL_V1;
        ctlInfo.SubjectUsage.cUsageIdentifier = 1U;
        ctlInfo.SubjectUsage.rgpszUsageIdentifier = usageArr;
        ctlInfo.SequenceNumber.cbData = static_cast<DWORD>(seqBytes.size());
        ctlInfo.SequenceNumber.pbData = seqBytes.data();
        ctlInfo.ThisUpdate = cctx->pCertInfo->NotBefore;
        ctlInfo.NextUpdate = cctx->pCertInfo->NotAfter;
        ctlInfo.SubjectAlgorithm.pszObjId = sha256Oid;
        ctlInfo.cCTLEntry = 1U;
        ctlInfo.rgCTLEntry = &ctlEntry;

        std::uint32_t cbCtlRaw = 0U;
        if (const auto re1 = C32::InvokeCryptEncodeObjectEx(
                kX509Asn, IntResourceAnsi(37U /*PKCS_CTL*/), &ctlInfo, 0U, nullptr, nullptr, &cbCtlRaw);
            re1 && *re1 != 0 && cbCtlRaw > 0U)
        {
            std::vector<std::uint8_t> rawCtl(cbCtlRaw);
            if (const auto re2 = C32::InvokeCryptEncodeObjectEx(
                    kX509Asn, IntResourceAnsi(37U), &ctlInfo, 0U, nullptr, rawCtl.data(), &cbCtlRaw);
                re2 && *re2 != 0)
            {
                CMSG_SIGNER_ENCODE_INFO signer{};
                signer.cbSize = sizeof(signer);
                signer.pCertInfo = cctx->pCertInfo;
                signer.hNCryptKey = hCertKey;
                signer.dwKeySpec = CERT_NCRYPT_KEY_SPEC;
                signer.HashAlgorithm.pszObjId = sha256Oid;
                CERT_BLOB certBlob{ cctx->cbCertEncoded, cctx->pbCertEncoded };
                CMSG_SIGNED_ENCODE_INFO signedInfo{};
                signedInfo.cbSize = sizeof(signedInfo);
                signedInfo.cSigners = 1U;
                signedInfo.rgSigners = &signer;
                signedInfo.cCertEncoded = 1U;
                signedInfo.rgCertEncoded = &certBlob;

                std::uint32_t cbSignedCtl = 0U;
                if (const auto rs1 = C32::InvokeCryptMsgSignCTL(kEncBoth, rawCtl.data(), cbCtlRaw, &signedInfo, 0U, nullptr, &cbSignedCtl);
                    rs1 && *rs1 != 0 && cbSignedCtl > 0U)
                {
                    encodedCtl.resize(cbSignedCtl);
                    ExpectBoolTrue(
                        C32::InvokeCryptMsgSignCTL(kEncBoth, rawCtl.data(), cbCtlRaw, &signedInfo, 0U, encodedCtl.data(), &cbSignedCtl),
                        "Fixture::CryptMsgSignCTL");
                    encodedCtl.resize(cbSignedCtl);
                }
            }
        }
    }

    ~ScopedRaiiCertFixture() noexcept
    {
        cert.Reset();
        store.Reset();
        if (hCertKey != 0U)
        {
            ExpectNtOk(NC::InvokeNCryptFreeObject(hCertKey), "Fixture::FreeCertKey");
        }
        if (hKsp != 0U)
        {
            ExpectNtOk(NC::InvokeNCryptFreeObject(hKsp), "Fixture::FreeKsp");
        }
        if (hCapiKey != 0U)
        {
            ExpectBoolTrue(ADV::InvokeCryptDestroyKey(hCapiKey), "Fixture::DestroyCapiKey");
        }
        if (hCapiProv != 0U)
        {
            ExpectBoolTrue(ADV::InvokeCryptReleaseContext(hCapiProv, 0U), "Fixture::ReleaseCapiProv");
        }
    }

    ScopedRaiiCertFixture(const ScopedRaiiCertFixture&) = delete;
    ScopedRaiiCertFixture& operator=(const ScopedRaiiCertFixture&) = delete;

    [[nodiscard]] bool Valid() const noexcept
    {
        return cert.Get() != nullptr && store.Get() != nullptr && hCertKey != 0U && hCapiProv != 0U && hCapiKey != 0U;
    }
};

} // namespace

// ============================================================================
// 1. Crypt32 Positive RAII Flows for Key/Cert/CTL/PFX2 drop_to_0 Exports
// ============================================================================

TEST(Func_Raii_Crypto_Crypt32, PositiveKeySignPkcs8CtlPfx2AndRdnDropToZero)
{
    ScopedRaiiCertFixture fx;
    ASSERT_TRUE(fx.Valid());
    const CERT_CONTEXT* cctx = fx.cert.AsCert();
    ASSERT_NE(cctx->pCertInfo, nullptr);

    // A. CertIsRDNAttrsInCertificateName (drop_to_0): positive match + case-insensitive + mismatch
    {
        std::uint32_t cbNameInfo = 0U;
        ExpectBoolTrue(
            C32::InvokeCryptDecodeObjectEx(
                kX509Asn, IntResourceAnsi(7U /*X509_NAME*/),
                cctx->pCertInfo->Subject.pbData, cctx->pCertInfo->Subject.cbData,
                0U, nullptr, nullptr, &cbNameInfo),
            "CryptDecodeObjectEx[X509_NAME_size]");
        ASSERT_GT(cbNameInfo, 0U);
        std::vector<std::uint8_t> nameInfoBuf(cbNameInfo);
        ExpectBoolTrue(
            C32::InvokeCryptDecodeObjectEx(
                kX509Asn, IntResourceAnsi(7U),
                cctx->pCertInfo->Subject.pbData, cctx->pCertInfo->Subject.cbData,
                0U, nullptr, nameInfoBuf.data(), &cbNameInfo),
            "CryptDecodeObjectEx[X509_NAME_fill]");
        const auto* nameInfo = std::bit_cast<const CERT_NAME_INFO*>(nameInfoBuf.data());
        ASSERT_GT(nameInfo->cRDN, 0U);

        ExpectBoolTrue(
            C32::InvokeCertIsRDNAttrsInCertificateName(kX509Asn, 0U, &cctx->pCertInfo->Subject, &nameInfo->rgRDN[0]),
            "CertIsRDNAttrsInCertificateName[exact_match]");
        ExpectBoolTrue(
            C32::InvokeCertIsRDNAttrsInCertificateName(kX509Asn, CERT_CASE_INSENSITIVE_IS_RDN_ATTRS_FLAG, &cctx->pCertInfo->Subject, &nameInfo->rgRDN[0]),
            "CertIsRDNAttrsInCertificateName[case_insensitive]");

        // Mismatch RDN attribute -> FALSE
        char cnOid[] = "2.5.4.3";
        std::array<std::uint8_t, 8> otherVal{ 'N', 'O', '_', 'M', 'A', 'T', 'C', 'H' };
        CERT_RDN_ATTR missAttr{ cnOid, CERT_RDN_PRINTABLE_STRING, { 8U, otherVal.data() } };
        CERT_RDN missRdn{ 1U, &missAttr };
        ExpectBoolFalse(
            C32::InvokeCertIsRDNAttrsInCertificateName(kX509Asn, 0U, &cctx->pCertInfo->Subject, &missRdn),
            "CertIsRDNAttrsInCertificateName[mismatch]");
    }

    // B. CertSetCertificateContextPropertiesFromCTLEntry (drop_to_0): positive 2 flags + negative bad length
    {
        std::array<std::uint8_t, 20> certSha1{};
        std::uint32_t cbSha1 = static_cast<std::uint32_t>(certSha1.size());
        ExpectBoolTrue(
            C32::InvokeCertGetCertificateContextProperty(fx.cert.Get(), CERT_SHA1_HASH_PROP_ID, certSha1.data(), &cbSha1),
            "CertGetCertificateContextProperty[sha1_for_ctl_entry]");
        ASSERT_EQ(cbSha1, 20U);

        CTL_ENTRY matchEntry{};
        matchEntry.SubjectIdentifier.cbData = cbSha1;
        matchEntry.SubjectIdentifier.pbData = certSha1.data();
        ExpectBoolTrue(
            C32::InvokeCertSetCertificateContextPropertiesFromCTLEntry(fx.cert.Get(), &matchEntry, 0U),
            "CertSetCertificateContextPropertiesFromCTLEntry[flags_0]");
        ExpectBoolTrue(
            C32::InvokeCertSetCertificateContextPropertiesFromCTLEntry(fx.cert.Get(), &matchEntry, CERT_SET_PROPERTY_IGNORE_PERSIST_ERROR_FLAG),
            "CertSetCertificateContextPropertiesFromCTLEntry[ignore_persist]");

        std::array<std::uint8_t, 16> badSubjId{ 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 12U, 13U, 14U, 15U, 16U };
        CTL_ENTRY badEntry{};
        badEntry.SubjectIdentifier.cbData = static_cast<std::uint32_t>(badSubjId.size());
        badEntry.SubjectIdentifier.pbData = badSubjId.data();
        ExpectBoolFalse(
            C32::InvokeCertSetCertificateContextPropertiesFromCTLEntry(fx.cert.Get(), &badEntry, 0U),
            "CertSetCertificateContextPropertiesFromCTLEntry[bad_hash_len]");
    }

    // C. CryptCreateKeyIdentifierFromCSP (drop_to_0): 2-phase buffer sizing with real CAPI PUBLICKEYBLOB + negative
    {
        std::uint32_t cbPubBlob = 0U;
        ExpectBoolTrue(ADV::InvokeCryptExportKey(fx.hCapiKey, 0U, PUBLICKEYBLOB, 0U, nullptr, &cbPubBlob), "CryptExportKey[pub_size]");
        ASSERT_GT(cbPubBlob, 0U);
        std::vector<std::uint8_t> pubBlob(cbPubBlob);
        ExpectBoolTrue(ADV::InvokeCryptExportKey(fx.hCapiKey, 0U, PUBLICKEYBLOB, 0U, pubBlob.data(), &cbPubBlob), "CryptExportKey[pub_fill]");

        std::uint32_t cbKeyId = 0U;
        ExpectBoolTrue(
            C32::InvokeCryptCreateKeyIdentifierFromCSP(
                kX509Asn, "1.2.840.113549.1.1.1", pubBlob.data(), cbPubBlob, 0U, nullptr, nullptr, &cbKeyId),
            "CryptCreateKeyIdentifierFromCSP[size]");
        ASSERT_EQ(cbKeyId, 20U);
        std::vector<std::uint8_t> keyIdBuf(cbKeyId);
        ExpectBoolTrue(
            C32::InvokeCryptCreateKeyIdentifierFromCSP(
                kX509Asn, "1.2.840.113549.1.1.1", pubBlob.data(), cbPubBlob, 0U, nullptr, keyIdBuf.data(), &cbKeyId),
            "CryptCreateKeyIdentifierFromCSP[fill]");
        std::array<std::uint8_t, 16> badPubBlob{};
        ExpectBoolFalse(
            C32::InvokeCryptCreateKeyIdentifierFromCSP(
                kX509Asn, "1.2.840.113549.1.1.1", badPubBlob.data(), static_cast<std::uint32_t>(badPubBlob.size()), 0U, nullptr, nullptr, &cbKeyId),
            "CryptCreateKeyIdentifierFromCSP[bad_blob]");
    }

    // D. CryptExportPKCS8 (drop_to_0): 2-phase buffer sizing with real exportable CAPI RSA-2048 key + negative
    {
        char rsaOid[] = "1.2.840.113549.1.1.1";
        std::uint32_t cbPkcs8 = 0U;
        ExpectBoolTrue(
            C32::InvokeCryptExportPKCS8(fx.hCapiProv, AT_KEYEXCHANGE, rsaOid, 0U, nullptr, nullptr, &cbPkcs8),
            "CryptExportPKCS8[size]");
        ASSERT_GT(cbPkcs8, 0U);
        std::vector<std::uint8_t> pkcs8Buf(cbPkcs8);
        ExpectBoolTrue(
            C32::InvokeCryptExportPKCS8(fx.hCapiProv, AT_KEYEXCHANGE, rsaOid, 0U, nullptr, pkcs8Buf.data(), &cbPkcs8),
            "CryptExportPKCS8[fill]");
        ExpectBoolFalse(
            C32::InvokeCryptExportPKCS8(0U, AT_KEYEXCHANGE, rsaOid, 0U, nullptr, nullptr, &cbPkcs8),
            "CryptExportPKCS8[null_prov]");
    }

    // E. CryptSignCertificate (drop_to_0): 2-phase buffer sizing with real ephemeral CNG RSA-2048 key + negative
    {
        char sigOid[] = "1.2.840.113549.1.1.11";
        CRYPT_ALGORITHM_IDENTIFIER sigAlg{ sigOid, { 0U, nullptr } };
        std::uint32_t cbSig = 0U;
        ExpectBoolTrue(
            C32::InvokeCryptSignCertificate(
                fx.hCertKey, CERT_NCRYPT_KEY_SPEC, kX509Asn,
                cctx->pbCertEncoded, cctx->cbCertEncoded, &sigAlg, nullptr, nullptr, &cbSig),
            "CryptSignCertificate[size]");
        ASSERT_GT(cbSig, 0U);
        std::vector<std::uint8_t> sigBuf(cbSig);
        ExpectBoolTrue(
            C32::InvokeCryptSignCertificate(
                fx.hCertKey, CERT_NCRYPT_KEY_SPEC, kX509Asn,
                cctx->pbCertEncoded, cctx->cbCertEncoded, &sigAlg, nullptr, sigBuf.data(), &cbSig),
            "CryptSignCertificate[fill]");
        ExpectBoolFalse(
            C32::InvokeCryptSignCertificate(0U, AT_KEYEXCHANGE, kX509Asn, nullptr, 0U, &sigAlg, nullptr, nullptr, &cbSig),
            "CryptSignCertificate[null_key]");
    }

    // F. CryptSignMessageWithKey + CryptVerifyMessageSignatureWithKey (both drop_to_0): 2-phase round-trip + tampered negative
    {
        char sha256Oid[] = "2.16.840.1.101.3.4.2.1";
        char rsaOid[] = "1.2.840.113549.1.1.1";
        CRYPT_KEY_SIGN_MESSAGE_PARA signPara{};
        signPara.cbSize = sizeof(signPara);
        signPara.dwMsgAndCertEncodingType = kEncBoth;
        signPara.hNCryptKey = fx.hCertKey;
        signPara.dwKeySpec = CERT_NCRYPT_KEY_SPEC;
        signPara.HashAlgorithm.pszObjId = sha256Oid;
        signPara.PubKeyAlgorithm.pszObjId = rsaOid;

        std::array<std::uint8_t, 19> payload{
            'C', 'B', 'N', 'T', '_', 'S', 'I', 'G', 'N', '_', 'M', 'S', 'G', '_', 'W', 'K', 'E', 'Y', '!'
        };
        std::uint32_t cbSigned = 0U;
        ExpectBoolTrue(
            C32::InvokeCryptSignMessageWithKey(&signPara, payload.data(), static_cast<std::uint32_t>(payload.size()), nullptr, &cbSigned),
            "CryptSignMessageWithKey[size]");
        ASSERT_GT(cbSigned, 4U);
        std::vector<std::uint8_t> signedBlob(cbSigned);
        ExpectBoolTrue(
            C32::InvokeCryptSignMessageWithKey(&signPara, payload.data(), static_cast<std::uint32_t>(payload.size()), signedBlob.data(), &cbSigned),
            "CryptSignMessageWithKey[fill]");
        ASSERT_GT(cbSigned, 4U);
        // Use a dedicated pcbSignedBlob out-slot: CryptSignMessageWithKey zeroes *pcbSignedBlob on E_INVALIDARG.
        CRYPT_KEY_SIGN_MESSAGE_PARA badSignPara{};
        std::uint32_t cbBadSigned = 0U;
        ExpectBoolFalse(
            C32::InvokeCryptSignMessageWithKey(&badSignPara, payload.data(), 4U, nullptr, &cbBadSigned),
            "CryptSignMessageWithKey[zero_para]");

        CRYPT_KEY_VERIFY_MESSAGE_PARA verPara{};
        verPara.cbSize = sizeof(verPara);
        verPara.dwMsgEncodingType = kEncBoth;
        std::uint32_t cbDecoded = 0U;
        ExpectBoolTrue(
            C32::InvokeCryptVerifyMessageSignatureWithKey(
                &verPara, &cctx->pCertInfo->SubjectPublicKeyInfo, signedBlob.data(), cbSigned, nullptr, &cbDecoded),
            "CryptVerifyMessageSignatureWithKey[size]");
        ASSERT_EQ(cbDecoded, payload.size());
        std::vector<std::uint8_t> decoded(cbDecoded);
        ExpectBoolTrue(
            C32::InvokeCryptVerifyMessageSignatureWithKey(
                &verPara, &cctx->pCertInfo->SubjectPublicKeyInfo, signedBlob.data(), cbSigned, decoded.data(), &cbDecoded),
            "CryptVerifyMessageSignatureWithKey[fill]");
        EXPECT_EQ(std::memcmp(decoded.data(), payload.data(), payload.size()), 0);

        signedBlob[cbSigned - 4U] ^= 0xFFU;
        ExpectBoolFalse(
            C32::InvokeCryptVerifyMessageSignatureWithKey(
                &verPara, &cctx->pCertInfo->SubjectPublicKeyInfo, signedBlob.data(), cbSigned, decoded.data(), &cbDecoded),
            "CryptVerifyMessageSignatureWithKey[tampered]");
    }

    // G. PFXExportCertStore2 (drop_to_0) -> PFXIsPFXBlob -> PFXImportCertStore (drop_to_1) round-trip
    {
        // PFXExportCertStore2 forwards arg3 directly to crypt32's internal PFX exporter as a
        // 4-entry Pfx2AlgPara table ([0]=keybag PBE, [1]=certbag PBE, [2]=extrabag PBE, [3]=MAC).
        static constexpr wchar_t kPfx2Pw[] = L"cbnt-raii-pfx2";
        constexpr std::uint32_t kCbPfx2Pw = static_cast<std::uint32_t>(sizeof(kPfx2Pw));
        static constexpr std::uint32_t kPfx2IterCount = 2000U;
        constexpr std::uint32_t kCbPfx2Iter = static_cast<std::uint32_t>(sizeof(kPfx2IterCount));
        const std::array<Pfx2AlgPara, 4> pfx2Para{ {
            { "1.2.840.113549.1.12.1.3", kPfx2Pw, kCbPfx2Pw, &kPfx2IterCount, kCbPfx2Iter },
            { "1.2.840.113549.1.12.1.3", kPfx2Pw, kCbPfx2Pw, &kPfx2IterCount, kCbPfx2Iter },
            { "1.2.840.113549.1.12.1.3", kPfx2Pw, kCbPfx2Pw, &kPfx2IterCount, kCbPfx2Iter },
            { "1.3.14.3.2.26", kPfx2Pw, kCbPfx2Pw, &kPfx2IterCount, kCbPfx2Iter },
        } };

        CRYPT_DATA_BLOB pfxBlob{ 0U, nullptr };
        ExpectBoolTrue(
            C32::InvokePFXExportCertStore2(fx.store.Get(), &pfxBlob, pfx2Para.data(), EXPORT_PRIVATE_KEYS),
            "PFXExportCertStore2[size]");
        ASSERT_GT(pfxBlob.cbData, 0U);
        std::vector<std::uint8_t> pfxBuf(pfxBlob.cbData);
        pfxBlob.pbData = pfxBuf.data();
        ExpectBoolTrue(
            C32::InvokePFXExportCertStore2(fx.store.Get(), &pfxBlob, pfx2Para.data(), EXPORT_PRIVATE_KEYS),
            "PFXExportCertStore2[fill]");
        CRYPT_DATA_BLOB badPfxBlob{ 0U, nullptr };
        ExpectBoolFalse(
            C32::InvokePFXExportCertStore2(nullptr, &badPfxBlob, pfx2Para.data(), 0),
            "PFXExportCertStore2[null_store]");

        ExpectBoolTrue(C32::InvokePFXIsPFXBlob(&pfxBlob), "PFXIsPFXBlob[valid_pfx2]");
        std::array<std::uint8_t, 4> junk{ 0x00U, 0x01U, 0x02U, 0x03U };
        CRYPT_DATA_BLOB junkBlob{ 4U, junk.data() };
        ExpectBoolFalse(C32::InvokePFXIsPFXBlob(&junkBlob), "PFXIsPFXBlob[junk]");

        const auto rImp = C32::InvokePFXImportCertStore(&pfxBlob, kPfx2Pw, PKCS12_NO_PERSIST_KEY);
        ExpectPtrNonNull(rImp, "PFXImportCertStore[valid_pfx2]");
        ScopedCertStore impStore(rImp.value_or(nullptr));
        ExpectPtrNull(C32::InvokePFXImportCertStore(&junkBlob, kPfx2Pw, PKCS12_NO_PERSIST_KEY), "PFXImportCertStore[junk]");
    }

    // H. CryptMsgSignCTL negative boundary (positive 2-phase already executed in fixture) + CryptFreeOIDFunctionAddress
    {
        std::uint32_t cbBad = 0U;
        CMSG_SIGNED_ENCODE_INFO badSignInfo{};
        ExpectBoolFalse(C32::InvokeCryptMsgSignCTL(0U, nullptr, 0U, &badSignInfo, 0U, nullptr, &cbBad), "CryptMsgSignCTL[invalid_enc]");
        ExpectBoolTrue(C32::InvokeCryptFreeOIDFunctionAddress(nullptr, 0U), "CryptFreeOIDFunctionAddress[null_0]");
        ExpectBoolTrue(C32::InvokeCryptFreeOIDFunctionAddress(nullptr, 1U), "CryptFreeOIDFunctionAddress[null_1]");
    }
}

// ============================================================================
// 2. Crypt32 Stores, Certs, CRLs, CTLs, EKU, Names, Chains & Verification (drop_to_1 + remaining drop_to_0)
// ============================================================================

TEST(Func_Raii_Crypto_Crypt32, StoresCertsCrlsCtlsEkuNamesChainsAndVerify)
{
    ScopedRaiiCertFixture fx;
    ASSERT_TRUE(fx.Valid());
    const CERT_CONTEXT* cctx = fx.cert.AsCert();
    ASSERT_NE(cctx->pCertInfo, nullptr);

    // A. Memory & Collection stores, CertCreateCertificateContext, CertCreateContext, Add/Link/Serialized/Duplicate/Enum/Find/Delete
    {
        const auto rMem = C32::InvokeCertOpenStore(IntResourceAnsi(kCertStoreProvMem), 0U, 0U, 0U, nullptr);
        ExpectPtrNonNull(rMem, "CertOpenStore[mem]");
        ScopedCertStore memStore(rMem.value_or(nullptr));

        const auto rCol = C32::InvokeCertOpenStore(IntResourceAnsi(kCertStoreProvCol), 0U, 0U, 0U, nullptr);
        ExpectPtrNonNull(rCol, "CertOpenStore[col]");
        ScopedCertStore colStore(rCol.value_or(nullptr));
        ExpectBoolTrue(C32::InvokeCertAddStoreToCollection(colStore.Get(), memStore.Get(), 0U, 0U), "CertAddStoreToCollection");

        // CertCreateCertificateContext & CertCreateContext (positive + negative)
        const auto rCc1 = C32::InvokeCertCreateCertificateContext(kX509Asn, cctx->pbCertEncoded, cctx->cbCertEncoded);
        ExpectPtrNonNull(rCc1, "CertCreateCertificateContext[live]");
        ScopedCertCtx cc1(rCc1.value_or(nullptr));
        ExpectPtrNull(C32::InvokeCertCreateCertificateContext(kX509Asn, nullptr, 0U), "CertCreateCertificateContext[null]");

        const auto rCc2 = C32::InvokeCertCreateContext(CERT_STORE_CERTIFICATE_CONTEXT, kX509Asn, cctx->pbCertEncoded, cctx->cbCertEncoded, 0U, nullptr);
        ExpectPtrNonNull(rCc2, "CertCreateContext[cert]");
        ScopedCertCtx cc2(rCc2.value_or(nullptr));
        ExpectPtrNull(C32::InvokeCertCreateContext(CERT_STORE_CERTIFICATE_CONTEXT, kX509Asn, nullptr, 0U, 0U, nullptr), "CertCreateContext[null]");

        // CertAddEncodedCertificateToStore, CertAddCertificateLinkToStore, CertAddSerializedElementToStore
        void* pAdded = nullptr;
        ExpectBoolTrue(
            C32::InvokeCertAddEncodedCertificateToStore(memStore.Get(), kX509Asn, cctx->pbCertEncoded, cctx->cbCertEncoded, kCertAddReplace, &pAdded),
            "CertAddEncodedCertificateToStore[replace]");
        ScopedCertCtx addedCert(pAdded);
        ExpectBoolFalse(
            C32::InvokeCertAddEncodedCertificateToStore(memStore.Get(), kX509Asn, nullptr, 0U, kCertAddAlways, nullptr),
            "CertAddEncodedCertificateToStore[null]");

        // CertAddCertificateLinkToStore requires a store-backed source context (hCertStore != nullptr);
        // addedCert belongs to memStore, whereas fx.cert was created standalone via CertCreateSelfSignCertificate.
        {
            const auto rLinkStore = C32::InvokeCertOpenStore(IntResourceAnsi(kCertStoreProvMem), 0U, 0U, 0U, nullptr);
            ExpectPtrNonNull(rLinkStore, "CertOpenStore[cert_link]");
            ScopedCertStore linkStore(rLinkStore.value_or(nullptr));
            void* pLinked = nullptr;
            ExpectBoolTrue(C32::InvokeCertAddCertificateLinkToStore(linkStore.Get(), addedCert.Get(), kCertAddAlways, &pLinked), "CertAddCertificateLinkToStore[always]");
            ScopedCertCtx linkedCert(pLinked);
        }

        std::uint32_t cbSer = 0U;
        ExpectBoolTrue(C32::InvokeCertSerializeCertificateStoreElement(fx.cert.Get(), 0U, nullptr, &cbSer), "CertSerializeCert[size]");
        std::vector<std::uint8_t> serBuf(cbSer);
        ExpectBoolTrue(C32::InvokeCertSerializeCertificateStoreElement(fx.cert.Get(), 0U, serBuf.data(), &cbSer), "CertSerializeCert[fill]");
        std::uint32_t ctxType = 0U;
        void* pDeser = nullptr;
        ExpectBoolTrue(
            C32::InvokeCertAddSerializedElementToStore(memStore.Get(), serBuf.data(), cbSer, kCertAddReplace, 0U, CERT_STORE_CERTIFICATE_CONTEXT_FLAG, &ctxType, &pDeser),
            "CertAddSerializedElementToStore[live]");
        ScopedCertCtx deserCert(pDeser);
        ExpectBoolFalse(
            C32::InvokeCertAddSerializedElementToStore(memStore.Get(), nullptr, 0U, kCertAddAlways, 0U, CERT_STORE_CERTIFICATE_CONTEXT_FLAG, &ctxType, nullptr),
            "CertAddSerializedElementToStore[null]");

        // CertDuplicateCertificateContext, CertFindCertificateInStore, CertGetSubjectCertificateFromStore, CertDeleteCertificateFromStore
        const auto rDup = C32::InvokeCertDuplicateCertificateContext(addedCert.Get());
        ExpectPtrNonNull(rDup, "CertDuplicateCertificateContext[live]");
        ScopedCertCtx dupCert(rDup.value_or(nullptr));

        const auto rFound = C32::InvokeCertFindCertificateInStore(colStore.Get(), kEncBoth, 0U, CERT_FIND_SUBJECT_STR_W, L"CBNT-Raii-Core", nullptr);
        ExpectPtrNonNull(rFound, "CertFindCertificateInStore[subject]");
        ScopedCertCtx foundCert(rFound.value_or(nullptr));
        ExpectPtrNull(C32::InvokeCertFindCertificateInStore(colStore.Get(), kEncBoth, 0U, CERT_FIND_SUBJECT_STR_W, L"CBNT-NONEXISTENT-999", nullptr), "CertFindCertificateInStore[missing]");

        const auto rSubj = C32::InvokeCertGetSubjectCertificateFromStore(memStore.Get(), kX509Asn, cctx->pCertInfo);
        ExpectPtrNonNull(rSubj, "CertGetSubjectCertificateFromStore[live]");
        ScopedCertCtx subjCert(rSubj.value_or(nullptr));
        // CertGetSubjectCertificateFromStore checks pCertId != nullptr but dereferences hCertStore without a null check.
        ExpectPtrNull(C32::InvokeCertGetSubjectCertificateFromStore(memStore.Get(), kX509Asn, nullptr), "CertGetSubjectCertificateFromStore[null_id]");

        // CertDeleteCertificateFromStore consumes the context reference on success
        const auto rDelRef = C32::InvokeCertDuplicateCertificateContext(addedCert.Get());
        ExpectPtrNonNull(rDelRef, "CertDuplicate[for_delete]");
        if (rDelRef && *rDelRef != nullptr)
        {
            ExpectBoolTrue(C32::InvokeCertDeleteCertificateFromStore(*rDelRef), "CertDeleteCertificateFromStore[live]");
        }

        // CertOpenSystemStoreA & CertControlStore: registry-backed system store ("MY") supports
        // CERT_STORE_CTRL_RESYNC (TRUE), whereas CERT_STORE_PROV_MEMORY has no control callback (FALSE).
        const auto rSysA = C32::InvokeCertOpenSystemStoreA(0U, "MY");
        ExpectPtrNonNull(rSysA, "CertOpenSystemStoreA[MY]");
        ScopedCertStore sysStoreA(rSysA.value_or(nullptr));
        ExpectPtrNull(C32::InvokeCertOpenSystemStoreA(0U, nullptr), "CertOpenSystemStoreA[null]");

        ExpectBoolTrue(C32::InvokeCertControlStore(sysStoreA.Get(), 0U, CERT_STORE_CTRL_RESYNC, nullptr), "CertControlStore[sys_resync]");
        ExpectBoolFalse(C32::InvokeCertControlStore(memStore.Get(), 0U, CERT_STORE_CTRL_RESYNC, nullptr), "CertControlStore[mem_unsupported]");
        ExpectBoolFalse(C32::InvokeCertControlStore(sysStoreA.Get(), 0U, 0xFFFFU, nullptr), "CertControlStore[invalid_ctrl]");

        ExpectVoidOk(C32::InvokeCertRemoveStoreFromCollection(colStore.Get(), memStore.Get()), "CertRemoveStoreFromCollection");
    }

    // B. CRL Lifecycle: AddEncoded, AddContext, AddLink, Duplicate, Enum, Find, GetFromStore, SetProperty, VerifyRevocation, VerifyTimeValidity, Delete
    if (!fx.encodedCrl.empty())
    {
        const auto rStore = C32::InvokeCertOpenStore(IntResourceAnsi(kCertStoreProvMem), 0U, 0U, 0U, nullptr);
        ExpectPtrNonNull(rStore, "CertOpenStore[crl]");
        ScopedCertStore crlStore(rStore.value_or(nullptr));

        const auto rCrl = C32::InvokeCertCreateCRLContext(kX509Asn, fx.encodedCrl.data(), static_cast<std::uint32_t>(fx.encodedCrl.size()));
        ExpectPtrNonNull(rCrl, "CertCreateCRLContext");
        ScopedCrlCtx crlCtx(rCrl.value_or(nullptr));
        ASSERT_NE(crlCtx.Get(), nullptr);

        void* pStoreCrl1 = nullptr;
        ExpectBoolTrue(
            C32::InvokeCertAddEncodedCRLToStore(crlStore.Get(), kX509Asn, fx.encodedCrl.data(), static_cast<std::uint32_t>(fx.encodedCrl.size()), kCertAddReplace, &pStoreCrl1),
            "CertAddEncodedCRLToStore[replace]");
        ScopedCrlCtx sc1(pStoreCrl1);
        ExpectBoolFalse(
            C32::InvokeCertAddEncodedCRLToStore(crlStore.Get(), kX509Asn, nullptr, 0U, kCertAddAlways, nullptr),
            "CertAddEncodedCRLToStore[null]");

        void* pStoreCrl2 = nullptr;
        ExpectBoolTrue(C32::InvokeCertAddCRLContextToStore(crlStore.Get(), crlCtx.Get(), kCertAddReplace, &pStoreCrl2), "CertAddCRLContextToStore[replace]");
        ScopedCrlCtx sc2(pStoreCrl2);

        // CertAddCRLLinkToStore requires a store-backed source context (sc2 in crlStore, not standalone crlCtx).
        {
            const auto rCrlLinkStore = C32::InvokeCertOpenStore(IntResourceAnsi(kCertStoreProvMem), 0U, 0U, 0U, nullptr);
            ExpectPtrNonNull(rCrlLinkStore, "CertOpenStore[crl_link]");
            ScopedCertStore crlLinkStore(rCrlLinkStore.value_or(nullptr));
            void* pLinkCrl = nullptr;
            ExpectBoolTrue(C32::InvokeCertAddCRLLinkToStore(crlLinkStore.Get(), sc2.Get(), kCertAddAlways, &pLinkCrl), "CertAddCRLLinkToStore[always]");
            ScopedCrlCtx scLink(pLinkCrl);
        }

        const auto rDupCrl = C32::InvokeCertDuplicateCRLContext(crlCtx.Get());
        ExpectPtrNonNull(rDupCrl, "CertDuplicateCRLContext[live]");
        ScopedCrlCtx dupCrl(rDupCrl.value_or(nullptr));

        std::wstring crlName = L"CbntTestCrl";
        CRYPT_DATA_BLOB crlNameBlob{ static_cast<DWORD>((crlName.size() + 1U) * sizeof(wchar_t)), std::bit_cast<std::uint8_t*>(crlName.data()) };
        ExpectBoolTrue(C32::InvokeCertSetCRLContextProperty(crlCtx.Get(), CERT_FRIENDLY_NAME_PROP_ID, 0U, &crlNameBlob), "CertSetCRLContextProperty[friendly]");

        const auto rEnumCrl = C32::InvokeCertEnumCRLsInStore(crlStore.Get(), nullptr);
        ExpectPtrNonNull(rEnumCrl, "CertEnumCRLsInStore[first]");
        ScopedCrlCtx enumCrl(rEnumCrl.value_or(nullptr));

        const auto rFindCrl = C32::InvokeCertFindCRLInStore(crlStore.Get(), kX509Asn, 0U, CRL_FIND_ANY, nullptr, nullptr);
        ExpectPtrNonNull(rFindCrl, "CertFindCRLInStore[any]");
        ScopedCrlCtx findCrl(rFindCrl.value_or(nullptr));

        std::uint32_t crlFlags = 0U;
        const auto rGetCrl = C32::InvokeCertGetCRLFromStore(crlStore.Get(), fx.cert.Get(), nullptr, &crlFlags);
        ExpectPtrNonNull(rGetCrl, "CertGetCRLFromStore[live]");
        ScopedCrlCtx gotCrl(rGetCrl.value_or(nullptr));

        void* crlInfoPtr = UnconstPtr(crlCtx.AsCrl()->pCrlInfo);
        ExpectBoolTrue(C32::InvokeCertVerifyCRLRevocation(kX509Asn, cctx->pCertInfo, 1U, &crlInfoPtr), "CertVerifyCRLRevocation[not_revoked]");
        ExpectValEq(C32::InvokeCertVerifyCRLTimeValidity(nullptr, crlCtx.AsCrl()->pCrlInfo), 0ULL, "CertVerifyCRLTimeValidity[now]");

        const auto rDelCrl = C32::InvokeCertDuplicateCRLContext(sc1.Get());
        ExpectPtrNonNull(rDelCrl, "CertDuplicateCRL[for_delete]");
        if (rDelCrl && *rDelCrl != nullptr)
        {
            ExpectBoolTrue(C32::InvokeCertDeleteCRLFromStore(*rDelCrl), "CertDeleteCRLFromStore[live]");
        }
    }

    // C. CTL Lifecycle: AddEncoded, AddContext, AddLink, Duplicate, Enum, Find, FindSubject, FindSubjectInSortedCTL (drop_to_0), EnumSubjectInSortedCTL, VerifyCTLUsage (drop_to_0), Delete
    EXPECT_FALSE(fx.encodedCtl.empty());
    if (!fx.encodedCtl.empty())
    {
        const auto rStore = C32::InvokeCertOpenStore(IntResourceAnsi(kCertStoreProvMem), 0U, 0U, 0U, nullptr);
        ExpectPtrNonNull(rStore, "CertOpenStore[ctl]");
        ScopedCertStore ctlStore(rStore.value_or(nullptr));

        const auto rCtl = C32::InvokeCertCreateCTLContext(kEncBoth, fx.encodedCtl.data(), static_cast<std::uint32_t>(fx.encodedCtl.size()));
        ExpectPtrNonNull(rCtl, "CertCreateCTLContext[live]");
        ScopedCtlCtx ctlCtx(rCtl.value_or(nullptr));
        ASSERT_NE(ctlCtx.Get(), nullptr);
        const std::array<std::uint8_t, 4> badCtlDer{ 0x30U, 0x00U, 0x00U, 0x00U };
        ExpectPtrNull(C32::InvokeCertCreateCTLContext(kEncBoth, badCtlDer.data(), static_cast<std::uint32_t>(badCtlDer.size())), "CertCreateCTLContext[bad_der]");

        void* pStoreCtl1 = nullptr;
        ExpectBoolTrue(
            C32::InvokeCertAddEncodedCTLToStore(ctlStore.Get(), kEncBoth, fx.encodedCtl.data(), static_cast<std::uint32_t>(fx.encodedCtl.size()), kCertAddReplace, &pStoreCtl1),
            "CertAddEncodedCTLToStore[replace]");
        ScopedCtlCtx stCtl1(pStoreCtl1);
        ExpectBoolFalse(
            C32::InvokeCertAddEncodedCTLToStore(ctlStore.Get(), kEncBoth, nullptr, 0U, kCertAddAlways, nullptr),
            "CertAddEncodedCTLToStore[null]");

        void* pStoreCtl2 = nullptr;
        ExpectBoolTrue(C32::InvokeCertAddCTLContextToStore(ctlStore.Get(), ctlCtx.Get(), kCertAddReplace, &pStoreCtl2), "CertAddCTLContextToStore[replace]");
        ScopedCtlCtx stCtl2(pStoreCtl2);

        // CertAddCTLLinkToStore requires a store-backed source context (stCtl2 in ctlStore, not standalone ctlCtx).
        {
            const auto rCtlLinkStore = C32::InvokeCertOpenStore(IntResourceAnsi(kCertStoreProvMem), 0U, 0U, 0U, nullptr);
            ExpectPtrNonNull(rCtlLinkStore, "CertOpenStore[ctl_link]");
            ScopedCertStore ctlLinkStore(rCtlLinkStore.value_or(nullptr));
            void* pLinkCtl = nullptr;
            ExpectBoolTrue(C32::InvokeCertAddCTLLinkToStore(ctlLinkStore.Get(), stCtl2.Get(), kCertAddAlways, &pLinkCtl), "CertAddCTLLinkToStore[always]");
            ScopedCtlCtx linkCtl(pLinkCtl);
        }

        const auto rDupCtl = C32::InvokeCertDuplicateCTLContext(ctlCtx.Get());
        ExpectPtrNonNull(rDupCtl, "CertDuplicateCTLContext[live]");
        ScopedCtlCtx dupCtl(rDupCtl.value_or(nullptr));

        const auto rEnumCtl = C32::InvokeCertEnumCTLsInStore(ctlStore.Get(), nullptr);
        ExpectPtrNonNull(rEnumCtl, "CertEnumCTLsInStore[first]");
        ScopedCtlCtx enumCtl(rEnumCtl.value_or(nullptr));

        const auto rFindCtl = C32::InvokeCertFindCTLInStore(ctlStore.Get(), kEncBoth, 0U, CTL_FIND_ANY, nullptr, nullptr);
        ExpectPtrNonNull(rFindCtl, "CertFindCTLInStore[any]");
        ScopedCtlCtx findCtl(rFindCtl.value_or(nullptr));

        char ctlSubjAlgOid[] = "2.16.840.1.101.3.4.2.1";
        std::array<std::uint8_t, 16> subjBytes{ 0x10U, 0x20U, 0x30U, 0x40U, 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 12U };
        CRYPT_DATA_BLOB subjBlob{ 16U, subjBytes.data() };
        CTL_ANY_SUBJECT_INFO anySubj{};
        anySubj.SubjectAlgorithm.pszObjId = ctlSubjAlgOid;
        anySubj.SubjectIdentifier = subjBlob;
        std::array<std::uint8_t, 16> missBytes{ 0xFFU, 0xEEU, 0xDDU, 0xCCU, 9U, 8U, 7U, 6U, 5U, 4U, 3U, 2U, 1U, 0U, 0U, 0U };
        CTL_ANY_SUBJECT_INFO missSubj{};
        missSubj.SubjectAlgorithm.pszObjId = ctlSubjAlgOid;
        missSubj.SubjectIdentifier = { 16U, missBytes.data() };
        ExpectPtrNonNull(C32::InvokeCertFindSubjectInCTL(kEncBoth, CTL_ANY_SUBJECT_TYPE, &anySubj, ctlCtx.Get(), 0U), "CertFindSubjectInCTL[match]");
        ExpectPtrNull(C32::InvokeCertFindSubjectInCTL(kEncBoth, CTL_ANY_SUBJECT_TYPE, &missSubj, ctlCtx.Get(), 0U), "CertFindSubjectInCTL[mismatch]");

        // CertFindSubjectInSortedCTL (drop_to_0): real CTL context (unsorted -> FALSE) + distinct flags
        CRYPT_DATA_BLOB encAttrs{};
        ExpectBoolFalse(C32::InvokeCertFindSubjectInSortedCTL(&subjBlob, ctlCtx.Get(), 0U, nullptr, &encAttrs), "CertFindSubjectInSortedCTL[unsorted_f0]");
        ExpectBoolFalse(C32::InvokeCertFindSubjectInSortedCTL(&subjBlob, ctlCtx.Get(), 1U, nullptr, nullptr), "CertFindSubjectInSortedCTL[unsorted_f1]");

        void* nextSubj = nullptr;
        ExpectBoolFalse(C32::InvokeCertEnumSubjectInSortedCTL(ctlCtx.Get(), &nextSubj, &subjBlob, &encAttrs), "CertEnumSubjectInSortedCTL[unsorted]");

        // CertVerifyCTLUsage (drop_to_0): 2 distinct boundary calls (null usage vs structured usage)
        char usageOid[] = "1.3.6.1.5.5.7.3.1";
        char* usageArr[1]{ usageOid };
        CTL_USAGE usage{ 1U, usageArr };
        CTL_VERIFY_USAGE_PARA vPara{};
        vPara.cbSize = sizeof(vPara);
        CTL_VERIFY_USAGE_STATUS vStat{};
        vStat.cbSize = sizeof(vStat);
        ExpectBoolFalse(C32::InvokeCertVerifyCTLUsage(kEncBoth, CTL_ANY_SUBJECT_TYPE, nullptr, nullptr, 0U, nullptr, nullptr), "CertVerifyCTLUsage[null_f0]");
        ExpectBoolFalse(C32::InvokeCertVerifyCTLUsage(kEncBoth, CTL_ANY_SUBJECT_TYPE, &anySubj, &usage, 1U, &vPara, &vStat), "CertVerifyCTLUsage[no_store_f1]");

        const auto rDelCtl = C32::InvokeCertDuplicateCTLContext(stCtl1.Get());
        ExpectPtrNonNull(rDelCtl, "CertDuplicateCTL[for_delete]");
        if (rDelCtl && *rDelCtl != nullptr)
        {
            ExpectBoolTrue(C32::InvokeCertDeleteCTLFromStore(*rDelCtl), "CertDeleteCTLFromStore[live]");
        }
    }

    // D. EKU, KeyUsage, Name/RDN 2-phase sizing, Compare, Attributes/Extensions, ValidUsages, StrongHash, Chains & Revocation
    {
        // EKU: Set, Add, Get (2-phase!), Remove
        char eku1[] = "1.3.6.1.5.5.7.3.1";
        char eku2[] = "1.3.6.1.5.5.7.3.2";
        char* ekuArr[1]{ eku1 };
        CERT_ENHKEY_USAGE eku{ 1U, ekuArr };
        ExpectBoolTrue(C32::InvokeCertSetEnhancedKeyUsage(fx.cert.Get(), &eku), "CertSetEnhancedKeyUsage[set]");
        ExpectBoolTrue(C32::InvokeCertAddEnhancedKeyUsageIdentifier(fx.cert.Get(), eku2), "CertAddEnhancedKeyUsageIdentifier[add]");

        std::uint32_t cbEku = 0U;
        ExpectBoolTrue(C32::InvokeCertGetEnhancedKeyUsage(fx.cert.Get(), 0U, nullptr, &cbEku), "CertGetEnhancedKeyUsage[size]");
        ASSERT_GT(cbEku, 0U);
        std::vector<std::uint8_t> ekuBuf(cbEku);
        ExpectBoolTrue(C32::InvokeCertGetEnhancedKeyUsage(fx.cert.Get(), 0U, ekuBuf.data(), &cbEku), "CertGetEnhancedKeyUsage[fill]");
        std::uint32_t cbEkuProp = 0U;
        ExpectBoolTrue(C32::InvokeCertGetEnhancedKeyUsage(fx.cert.Get(), CERT_FIND_PROP_ONLY_ENHKEY_USAGE_FLAG, nullptr, &cbEkuProp), "CertGetEnhancedKeyUsage[prop_only_size]");
        ASSERT_GT(cbEkuProp, 0U);
        std::vector<std::uint8_t> ekuPropBuf(cbEkuProp);
        ExpectBoolTrue(C32::InvokeCertGetEnhancedKeyUsage(fx.cert.Get(), CERT_FIND_PROP_ONLY_ENHKEY_USAGE_FLAG, ekuPropBuf.data(), &cbEkuProp), "CertGetEnhancedKeyUsage[prop_only]");
        ExpectBoolTrue(C32::InvokeCertRemoveEnhancedKeyUsageIdentifier(fx.cert.Get(), eku2), "CertRemoveEnhancedKeyUsageIdentifier[remove]");

        // CertGetIntendedKeyUsage (2 calls: valid cert info + small buffer)
        std::array<std::uint8_t, 2> keyUsageBytes{};
        ExpectBoolFalse(C32::InvokeCertGetIntendedKeyUsage(kX509Asn, cctx->pCertInfo, keyUsageBytes.data(), 2U), "CertGetIntendedKeyUsage[no_ext]");
        ExpectBoolFalse(C32::InvokeCertGetIntendedKeyUsage(kX509Asn, cctx->pCertInfo, nullptr, 0U), "CertGetIntendedKeyUsage[zero_len]");

        // CertGetNameStringA/W (2-phase buffer sizing + distinct dwType values!)
        const auto cchA = C32::InvokeCertGetNameStringA(fx.cert.Get(), CERT_NAME_SIMPLE_DISPLAY_TYPE, 0U, nullptr, nullptr, 0U);
        ASSERT_TRUE(cchA.has_value());
        EXPECT_GT(*cchA, 1U);
        std::vector<char> nameBufA(*cchA);
        const auto cchAFill = C32::InvokeCertGetNameStringA(fx.cert.Get(), CERT_NAME_SIMPLE_DISPLAY_TYPE, 0U, nullptr, nameBufA.data(), static_cast<std::uint32_t>(nameBufA.size()));
        ASSERT_TRUE(cchAFill.has_value());
        EXPECT_GT(*cchAFill, 1U);
        const auto cchAAttr = C32::InvokeCertGetNameStringA(fx.cert.Get(), CERT_NAME_ATTR_TYPE, CERT_NAME_ISSUER_FLAG, nullptr, nameBufA.data(), static_cast<std::uint32_t>(nameBufA.size()));
        ASSERT_TRUE(cchAAttr.has_value());
        EXPECT_GT(*cchAAttr, 0U);

        const auto cchW = C32::InvokeCertGetNameStringW(fx.cert.Get(), CERT_NAME_SIMPLE_DISPLAY_TYPE, 0U, nullptr, nullptr, 0U);
        ASSERT_TRUE(cchW.has_value());
        EXPECT_GT(*cchW, 1U);
        std::vector<wchar_t> nameBufW(*cchW);
        const auto cchWFill = C32::InvokeCertGetNameStringW(fx.cert.Get(), CERT_NAME_SIMPLE_DISPLAY_TYPE, 0U, nullptr, nameBufW.data(), static_cast<std::uint32_t>(nameBufW.size()));
        ASSERT_TRUE(cchWFill.has_value());
        EXPECT_GT(*cchWFill, 1U);
        const auto cchWRdn = C32::InvokeCertGetNameStringW(fx.cert.Get(), CERT_NAME_RDN_TYPE, CERT_NAME_ISSUER_FLAG, nullptr, nameBufW.data(), static_cast<std::uint32_t>(nameBufW.size()));
        ASSERT_TRUE(cchWRdn.has_value());
        EXPECT_GT(*cchWRdn, 0U);

        // CertNameToStrA (2-phase) + CertRDNValueToStrA/W (2-phase)
        const auto cchNameA = C32::InvokeCertNameToStrA(kX509Asn, &cctx->pCertInfo->Subject, CERT_X500_NAME_STR, nullptr, 0U);
        ASSERT_TRUE(cchNameA.has_value());
        EXPECT_GT(*cchNameA, 1U);
        std::vector<char> x500A(*cchNameA);
        const auto cchNameAFill = C32::InvokeCertNameToStrA(kX509Asn, &cctx->pCertInfo->Subject, CERT_X500_NAME_STR, x500A.data(), static_cast<std::uint32_t>(x500A.size()));
        ASSERT_TRUE(cchNameAFill.has_value());
        EXPECT_GT(*cchNameAFill, 1U);

        std::array<std::uint8_t, 8> rdnBytes{ 'C', 'b', 'N', 't', 'T', 'e', 's', 't' };
        CERT_RDN_VALUE_BLOB rdnVal{ 8U, rdnBytes.data() };
        const auto rdnLenA = C32::InvokeCertRDNValueToStrA(CERT_RDN_PRINTABLE_STRING, &rdnVal, nullptr, 0U);
        ASSERT_TRUE(rdnLenA.has_value());
        EXPECT_GT(*rdnLenA, 1U);
        std::vector<char> rdnStrA(*rdnLenA);
        const auto rdnLenAFill = C32::InvokeCertRDNValueToStrA(CERT_RDN_PRINTABLE_STRING, &rdnVal, rdnStrA.data(), static_cast<std::uint32_t>(rdnStrA.size()));
        ASSERT_TRUE(rdnLenAFill.has_value());
        EXPECT_GT(*rdnLenAFill, 1U);

        const auto rdnLenW = C32::InvokeCertRDNValueToStrW(CERT_RDN_PRINTABLE_STRING, &rdnVal, nullptr, 0U);
        ASSERT_TRUE(rdnLenW.has_value());
        EXPECT_GT(*rdnLenW, 1U);
        std::vector<wchar_t> rdnStrW(*rdnLenW);
        const auto rdnLenWFill = C32::InvokeCertRDNValueToStrW(CERT_RDN_PRINTABLE_STRING, &rdnVal, rdnStrW.data(), static_cast<std::uint32_t>(rdnStrW.size()));
        ASSERT_TRUE(rdnLenWFill.has_value());
        EXPECT_GT(*rdnLenWFill, 1U);

        // Compare & FindAttribute / FindExtension / FindRDNAttr / PublicKeyLength / ValidUsages / StrongHash
        ExpectBoolTrue(C32::InvokeCertCompareCertificate(kX509Asn, cctx->pCertInfo, cctx->pCertInfo), "CertCompareCertificate[self]");
        ExpectBoolTrue(C32::InvokeCertCompareCertificateName(kX509Asn, &cctx->pCertInfo->Subject, &cctx->pCertInfo->Issuer), "CertCompareCertificateName[self]");
        ExpectBoolTrue(C32::InvokeCertCompareIntegerBlob(&cctx->pCertInfo->SerialNumber, &cctx->pCertInfo->SerialNumber), "CertCompareIntegerBlob[self]");
        ExpectBoolTrue(C32::InvokeCertComparePublicKeyInfo(kX509Asn, &cctx->pCertInfo->SubjectPublicKeyInfo, &cctx->pCertInfo->SubjectPublicKeyInfo), "CertComparePublicKeyInfo[self]");
        const auto rKeyLen = C32::InvokeCertGetPublicKeyLength(kX509Asn, &cctx->pCertInfo->SubjectPublicKeyInfo);
        ASSERT_TRUE(rKeyLen.has_value());
        EXPECT_GE(*rKeyLen, 2048U);

        char attrOid[] = "1.2.840.113549.1.9.3";
        CRYPT_ATTRIBUTE attr{ attrOid, 0U, nullptr };
        ExpectPtrNonNull(C32::InvokeCertFindAttribute(attrOid, 1U, &attr), "CertFindAttribute[match]");
        char extOid[] = "2.5.29.15";
        CERT_EXTENSION ext{ extOid, 0, { 0U, nullptr } };
        ExpectPtrNonNull(C32::InvokeCertFindExtension(extOid, 1U, &ext), "CertFindExtension[match]");
        char cnOid[] = "2.5.4.3";
        CERT_RDN_ATTR rdnAttr{ cnOid, CERT_RDN_PRINTABLE_STRING, rdnVal };
        CERT_RDN rdn{ 1U, &rdnAttr };
        CERT_NAME_INFO ni{ 1U, &rdn };
        ExpectPtrNonNull(C32::InvokeCertFindRDNAttr(cnOid, &ni), "CertFindRDNAttr[match]");

        void* certArr[1]{ UnconstPtr(fx.cert.Get()) };
        std::int32_t cOids = 0;
        std::uint32_t cbOids = 0U;
        ExpectBoolTrue(C32::InvokeCertGetValidUsages(1U, certArr, &cOids, nullptr, &cbOids), "CertGetValidUsages[size]");
        std::vector<std::uint8_t> oidsBuf(cbOids > 0U ? cbOids : 16U);
        ExpectBoolTrue(C32::InvokeCertGetValidUsages(1U, certArr, &cOids, std::bit_cast<char**>(oidsBuf.data()), &cbOids), "CertGetValidUsages[fill]");

        char rsaSha256Oid[] = "1.2.840.113549.1.1.11";
        CERT_STRONG_SIGN_SERIALIZED_INFO strongSer{};
        wchar_t sigAlgList[] = L"RSA/SHA256";
        wchar_t keyLenList[] = L"RSA/2048";
        strongSer.dwFlags = 0U;
        strongSer.pwszCNGSignHashAlgids = sigAlgList;
        strongSer.pwszCNGPubKeyMinBitLengths = keyLenList;
        CERT_STRONG_SIGN_PARA strongPara{};
        strongPara.cbSize = sizeof(strongPara);
        strongPara.dwInfoChoice = CERT_STRONG_SIGN_SERIALIZED_INFO_CHOICE;
        strongPara.pSerializedInfo = &strongSer;
        ExpectBoolTrue(C32::InvokeCertIsStrongHashToSign(&strongPara, L"SHA256", fx.cert.Get()), "CertIsStrongHashToSign[rsa2048_sha256]");
        (void)rsaSha256Oid;

        // TimeValidity, ValidityNesting, SubjectCertificateContext, ChainEngine, ChainPolicy, SelectChains, VerifyRevocation
        ExpectValEq(C32::InvokeCertVerifyTimeValidity(nullptr, cctx->pCertInfo), 0ULL, "CertVerifyTimeValidity[now]");
        ExpectBoolTrue(C32::InvokeCertVerifyValidityNesting(cctx->pCertInfo, cctx->pCertInfo), "CertVerifyValidityNesting[self]");
        std::uint32_t verifyFlags = CERT_STORE_TIME_VALIDITY_FLAG;
        ExpectBoolTrue(C32::InvokeCertVerifySubjectCertificateContext(fx.cert.Get(), fx.cert.Get(), &verifyFlags), "CertVerifySubjectCertificateContext[self]");

        CERT_CHAIN_ENGINE_CONFIG engCfg{};
        engCfg.cbSize = sizeof(engCfg);
        HCERTSTORE addStore = static_cast<HCERTSTORE>(fx.store.Get());
        engCfg.cAdditionalStore = 1U;
        engCfg.rghAdditionalStore = &addStore;
        ScopedChainEngine engine;
        ExpectBoolTrue(C32::InvokeCertCreateCertificateChainEngine(&engCfg, engine.Put()), "CertCreateCertificateChainEngine[live]");
        ExpectBoolTrue(C32::InvokeCertResyncCertificateChainEngine(engine.Get()), "CertResyncCertificateChainEngine[live]");
        ExpectBoolTrue(C32::InvokeCertResyncCertificateChainEngine(nullptr), "CertResyncCertificateChainEngine[default]");

        CERT_CHAIN_PARA chainPara{};
        chainPara.cbSize = sizeof(chainPara);
        void* pChain = nullptr;
        ExpectBoolTrue(
            C32::InvokeCertGetCertificateChain(
                engine.Get(), fx.cert.Get(), nullptr, fx.store.Get(), &chainPara, CERT_CHAIN_CACHE_ONLY_URL_RETRIEVAL, nullptr, &pChain),
            "CertGetCertificateChain[offline]");
        ScopedChainCtx chainCtx(pChain);
        if (chainCtx.Get() != nullptr)
        {
            CERT_CHAIN_POLICY_PARA polPara{};
            polPara.cbSize = sizeof(polPara);
            CERT_CHAIN_POLICY_STATUS polStat{};
            polStat.cbSize = sizeof(polStat);
            ExpectBoolTrue(
                C32::InvokeCertVerifyCertificateChainPolicy(IntResourceAnsi(1U /*CERT_CHAIN_POLICY_BASE*/), chainCtx.Get(), &polPara, &polStat),
                "CertVerifyCertificateChainPolicy[base]");
        }

        std::uint32_t selCnt = 0U;
        void* selChains = nullptr;
        ExpectBoolTrue(C32::InvokeCertSelectCertificateChains(nullptr, 0U, nullptr, 0U, nullptr, fx.store.Get(), &selCnt, &selChains), "CertSelectCertificateChains[mem]");
        if (selChains != nullptr)
        {
            void** const chainsArr = static_cast<void**>(selChains);
            for (std::uint32_t idx = 0U; idx < selCnt; ++idx)
            {
                if (chainsArr[idx] != nullptr)
                {
                    ExpectVoidOk(C32::InvokeCertFreeCertificateChain(chainsArr[idx]), "CertFreeCertificateChain[sel]");
                }
            }
            ExpectVoidOk(C32::InvokeCertFreeCertificateChainList(chainsArr), "CertFreeCertificateChainList[live]");
        }
        ExpectVoidOk(C32::InvokeCertFreeCertificateChainList(nullptr), "CertFreeCertificateChainList[null]");

        CERT_REVOCATION_STATUS revStat{};
        revStat.cbSize = sizeof(revStat);
        ExpectBoolTrue(C32::InvokeCertVerifyRevocation(kX509Asn, CERT_CONTEXT_REVOCATION_TYPE, 0U, nullptr, 0U, nullptr, &revStat), "CertVerifyRevocation[empty]");
        ExpectBoolFalse(C32::InvokeCertVerifyRevocation(0U, 99U, 1U, certArr, 0U, nullptr, &revStat), "CertVerifyRevocation[invalid_type]");
    }
}

// ============================================================================
// 3. Crypt32 Remaining drop_to_0 Admin/OCSP/SIP/Timestamp/Internal/Ordinal Boundaries
// ============================================================================

TEST(Func_Raii_Crypto_Crypt32, AdminOcspSipTimestampAndOrdinalDropToZeroBoundaries)
{
    // A. System store add/register/unregister, OIDInfo register/unregister, KeyIdProperty get/set under restricted token
    {
        std::array<std::uint8_t, 4> badDer{ 0x30U, 0x00U, 0x00U, 0x00U };
        std::array<std::uint8_t, 20> fakeKeyId{};
        fakeKeyId[0] = 0xAAU;
        CRYPT_HASH_BLOB keyIdBlob{ 20U, fakeKeyId.data() };
        CRYPT_OID_INFO badOidInfo{};
        std::uint32_t cbKeyProp = 0U;

        std::optional<Fix::ScopedRestrictedThreadToken> restr;
        restr.emplace();
        const bool okC1 = restr->Active();
        const auto rAddSysA1 = C32::InvokeCertAddEncodedCertificateToSystemStoreA("CbntNoSuchSysA", badDer.data(), 4U);
        const auto rAddSysA2 = C32::InvokeCertAddEncodedCertificateToSystemStoreA("CbntNoSuchSysA", nullptr, 0U);
        const auto rAddSysW1 = C32::InvokeCertAddEncodedCertificateToSystemStoreW(L"CbntNoSuchSysW", badDer.data(), 4U);
        const auto rAddSysW2 = C32::InvokeCertAddEncodedCertificateToSystemStoreW(L"CbntNoSuchSysW", nullptr, 0U);
        restr.reset();
        ASSERT_TRUE(okC1);
        ExpectBoolFalse(rAddSysA1, "CertAddEncodedCertificateToSystemStoreA[bad_der]");
        ExpectBoolFalse(rAddSysA2, "CertAddEncodedCertificateToSystemStoreA[null]");
        ExpectBoolFalse(rAddSysW1, "CertAddEncodedCertificateToSystemStoreW[bad_der]");
        ExpectBoolFalse(rAddSysW2, "CertAddEncodedCertificateToSystemStoreW[null]");

        restr.emplace();
        const bool okC2 = restr->Active();
        const auto rRegPhys1 = C32::InvokeCertRegisterPhysicalStore(nullptr, 0U, nullptr, nullptr, nullptr);
        const auto rRegPhys2 = C32::InvokeCertRegisterPhysicalStore(L"CbntNoSys", 0U, L"CbntNoPhys", nullptr, nullptr);
        const auto rRegSys1 = C32::InvokeCertRegisterSystemStore(nullptr, 0U, nullptr, nullptr);
        const auto rRegSys2 = C32::InvokeCertRegisterSystemStore(L"CbntNoSys", 0U, nullptr, nullptr);
        restr.reset();
        ASSERT_TRUE(okC2);
        ExpectBoolFalse(rRegPhys1, "CertRegisterPhysicalStore[null]");
        ExpectBoolFalse(rRegPhys2, "CertRegisterPhysicalStore[bogus]");
        ExpectBoolFalse(rRegSys1, "CertRegisterSystemStore[null]");
        ExpectBoolFalse(rRegSys2, "CertRegisterSystemStore[bogus]");

        restr.emplace();
        const bool okC3 = restr->Active();
        const auto rUnregPhys1 = C32::InvokeCertUnregisterPhysicalStore(nullptr, 0U, nullptr);
        const auto rUnregPhys2 = C32::InvokeCertUnregisterPhysicalStore(L"CbntNoSys", 0U, L"CbntNoPhys");
        const auto rUnregSys1 = C32::InvokeCertUnregisterSystemStore(nullptr, 0U);
        const auto rUnregSys2 = C32::InvokeCertUnregisterSystemStore(L"CbntNoSys", 0U);
        restr.reset();
        ASSERT_TRUE(okC3);
        ExpectBoolFalse(rUnregPhys1, "CertUnregisterPhysicalStore[null]");
        ExpectBoolFalse(rUnregPhys2, "CertUnregisterPhysicalStore[bogus]");
        ExpectBoolFalse(rUnregSys1, "CertUnregisterSystemStore[null]");
        ExpectBoolFalse(rUnregSys2, "CertUnregisterSystemStore[bogus]");

        restr.emplace();
        const bool okC4 = restr->Active();
        const auto rGetKid1 = C32::InvokeCryptGetKeyIdentifierProperty(&keyIdBlob, CERT_FRIENDLY_NAME_PROP_ID, 0U, nullptr, nullptr, nullptr, &cbKeyProp);
        const auto rGetKid2 = C32::InvokeCryptGetKeyIdentifierProperty(&keyIdBlob, CERT_FRIENDLY_NAME_PROP_ID, CRYPT_KEYID_MACHINE_FLAG, nullptr, nullptr, nullptr, &cbKeyProp);
        const auto rSetKid1 = C32::InvokeCryptSetKeyIdentifierProperty(&keyIdBlob, 0U, 0U, nullptr, nullptr, nullptr);
        const auto rSetKid2 = C32::InvokeCryptSetKeyIdentifierProperty(&keyIdBlob, CERT_FRIENDLY_NAME_PROP_ID, CRYPT_KEYID_MACHINE_FLAG, nullptr, nullptr, nullptr);
        restr.reset();
        ASSERT_TRUE(okC4);
        ExpectBoolFalse(rGetKid1, "CryptGetKeyIdentifierProperty[user]");
        ExpectBoolFalse(rGetKid2, "CryptGetKeyIdentifierProperty[machine]");
        ExpectBoolFalse(rSetKid1, "CryptSetKeyIdentifierProperty[prop0]");
        ExpectBoolFalse(rSetKid2, "CryptSetKeyIdentifierProperty[machine]");

        restr.emplace();
        const bool okC5 = restr->Active();
        const auto rRegOid1 = C32::InvokeCryptRegisterOIDInfo(nullptr, 0U);
        const auto rRegOid2 = C32::InvokeCryptRegisterOIDInfo(&badOidInfo, 1U);
        const auto rUnregOid1 = C32::InvokeCryptUnregisterOIDInfo(nullptr);
        const auto rUnregOid2 = C32::InvokeCryptUnregisterOIDInfo(&badOidInfo);
        restr.reset();
        ASSERT_TRUE(okC5);
        ExpectBoolFalse(rRegOid1, "CryptRegisterOIDInfo[null]");
        ExpectBoolFalse(rRegOid2, "CryptRegisterOIDInfo[zero_size]");
        ExpectBoolFalse(rUnregOid1, "CryptUnregisterOIDInfo[null]");
        ExpectBoolFalse(rUnregOid2, "CryptUnregisterOIDInfo[zero_size]");
    }

    // B. Server OCSP Response, ObjectLocator, Countersign, Timestamp, UpdateProtectedState
    {
        ExpectPtrNull(C32::InvokeCertOpenServerOcspResponse(nullptr, 0U, nullptr), "CertOpenServerOcspResponse[null_0]");
        ExpectPtrNull(C32::InvokeCertOpenServerOcspResponse(nullptr, 1U, nullptr), "CertOpenServerOcspResponse[null_1]");
        ExpectVoidOk(C32::InvokeCertCloseServerOcspResponse(nullptr, 0U), "CertCloseServerOcspResponse[null_0]");
        ExpectVoidOk(C32::InvokeCertCloseServerOcspResponse(nullptr, 1U), "CertCloseServerOcspResponse[null_1]");

        alignas(16) std::array<std::uint64_t, 32> ocspDummy1{};
        alignas(16) std::array<std::uint64_t, 32> ocspDummy2{};
        ExpectVoidOk(C32::InvokeCertAddRefServerOcspResponse(ocspDummy1.data()), "CertAddRefServerOcspResponse[buf1]");
        ExpectVoidOk(C32::InvokeCertAddRefServerOcspResponse(ocspDummy2.data()), "CertAddRefServerOcspResponse[buf2]");
        ExpectVoidOk(C32::InvokeCertAddRefServerOcspResponseContext(ocspDummy1.data()), "CertAddRefServerOcspResponseContext[buf1]");
        ExpectVoidOk(C32::InvokeCertAddRefServerOcspResponseContext(ocspDummy2.data()), "CertAddRefServerOcspResponseContext[buf2]");

        // ObjectLocator (drop_to_0 + drop_to_1)
        std::array<std::uint64_t, 8> locScratch{};
        ExpectPtrNull(C32::InvokeCryptObjectLocatorInitialize(nullptr, 0U, 0U, nullptr, nullptr), "CryptObjectLocatorInitialize[null]");
        ExpectPtrNull(C32::InvokeCryptObjectLocatorInitialize("CbntNoLoc", 1U, 0U, locScratch.data(), nullptr), "CryptObjectLocatorInitialize[bogus]");
        ExpectPtrNull(C32::InvokeCryptObjectLocatorGetContent(nullptr), "CryptObjectLocatorGetContent[null]");
        ExpectPtrNull(C32::InvokeCryptObjectLocatorGetContent(locScratch.data()), "CryptObjectLocatorGetContent[zero]");
        ExpectPtrNull(C32::InvokeCryptObjectLocatorGetUpdated(nullptr), "CryptObjectLocatorGetUpdated[null]");
        ExpectPtrNull(C32::InvokeCryptObjectLocatorGetUpdated(locScratch.data()), "CryptObjectLocatorGetUpdated[zero]");

        // Countersignature boundaries
        std::array<std::uint8_t, 16> badSigner{ 0x30U, 0x00U };
        std::uint32_t cbCs = 0U;
        CMSG_SIGNER_ENCODE_INFO dummySigner{};
        dummySigner.cbSize = sizeof(dummySigner);
        ExpectBoolFalse(C32::InvokeCryptMsgCountersignEncoded(kEncBoth, badSigner.data(), 2U, 1U, &dummySigner, nullptr, &cbCs), "CryptMsgCountersignEncoded[bad_der]");
        ExpectBoolFalse(C32::InvokeCryptMsgCountersignEncoded(0U, nullptr, 0U, 0U, nullptr, nullptr, &cbCs), "CryptMsgCountersignEncoded[null]");

        CERT_INFO dummyCi{};
        ExpectBoolFalse(C32::InvokeCryptMsgVerifyCountersignatureEncoded(0U, kEncBoth, badSigner.data(), 2U, badSigner.data(), 2U, &dummyCi), "CryptMsgVerifyCountersignatureEncoded[bad]");
        ExpectBoolFalse(C32::InvokeCryptMsgVerifyCountersignatureEncoded(0U, 0U, nullptr, 0U, nullptr, 0U, nullptr), "CryptMsgVerifyCountersignatureEncoded[null]");

        ExpectBoolFalse(C32::InvokeCryptMsgVerifyCountersignatureEncodedEx(0U, kEncBoth, badSigner.data(), 2U, badSigner.data(), 2U, static_cast<std::uint32_t>(CMSG_VERIFY_SIGNER_PUBKEY), &dummyCi, 0U, nullptr), "CryptMsgVerifyCountersignatureEncodedEx[bad]");
        ExpectBoolFalse(C32::InvokeCryptMsgVerifyCountersignatureEncodedEx(0U, 0U, nullptr, 0U, nullptr, 0U, 0U, nullptr, 0U, nullptr), "CryptMsgVerifyCountersignatureEncodedEx[null]");

        // Timestamp (zero network I/O) & UpdateProtectedState
        void* pTsCtx = nullptr;
        ExpectBoolFalse(C32::InvokeCryptRetrieveTimeStamp(nullptr, 0U, 0U, nullptr, nullptr, nullptr, 0U, &pTsCtx, nullptr, nullptr), "CryptRetrieveTimeStamp[null]");
        ExpectBoolFalse(C32::InvokeCryptRetrieveTimeStamp(L"", 0x00020000U, 1U, nullptr, nullptr, badSigner.data(), 2U, &pTsCtx, nullptr, nullptr), "CryptRetrieveTimeStamp[empty_url]");

        ExpectBoolFalse(C32::InvokeCryptVerifyTimeStampSignature(nullptr, 0U, nullptr, 0U, nullptr, &pTsCtx, nullptr, nullptr), "CryptVerifyTimeStampSignature[null]");
        ExpectBoolFalse(C32::InvokeCryptVerifyTimeStampSignature(badSigner.data(), 2U, badSigner.data(), 2U, nullptr, &pTsCtx, nullptr, nullptr), "CryptVerifyTimeStampSignature[bad_der]");

        std::uint32_t updSucc = 0U;
        std::uint32_t updFail = 0U;
        std::array<std::uint8_t, 16> badSid{};
        ExpectBoolFalse(C32::InvokeCryptUpdateProtectedState(nullptr, nullptr, 0U, nullptr, nullptr), "CryptUpdateProtectedState[null]");
        ExpectBoolFalse(C32::InvokeCryptUpdateProtectedState(badSid.data(), L"", 1U, &updSucc, &updFail), "CryptUpdateProtectedState[bad_sid]");
    }

    // C. All 8 SIP drop_to_0 exports (zero registry mutation, zero AV)
    {
        std::array<std::uint8_t, 128> sipBuf{};
        std::array<std::uint8_t, 64> indBuf{};
        std::uint32_t cbOut = 0U;
        std::uint32_t encType = 0U;
        std::uint32_t sigIdx = 0U;
        GUID bogusSipGuid{ 0xFE112233U, 0x4455U, 0x6677U, { 0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU } };

        ExpectBoolFalse(C32::InvokeCryptSIPAddProvider(nullptr), "CryptSIPAddProvider[null]");
        ExpectBoolFalse(C32::InvokeCryptSIPAddProvider(sipBuf.data()), "CryptSIPAddProvider[zero_struct]");
        ExpectBoolFalse(C32::InvokeCryptSIPRemoveProvider(nullptr), "CryptSIPRemoveProvider[null]");
        ExpectBoolFalse(C32::InvokeCryptSIPRemoveProvider(&bogusSipGuid), "CryptSIPRemoveProvider[bogus_guid]");

        ExpectBoolFalse(C32::InvokeCryptSIPCreateIndirectData(nullptr, nullptr, nullptr), "CryptSIPCreateIndirectData[null]");
        ExpectBoolFalse(C32::InvokeCryptSIPCreateIndirectData(sipBuf.data(), &cbOut, indBuf.data()), "CryptSIPCreateIndirectData[zero_subj]");

        ExpectBoolFalse(C32::InvokeCryptSIPGetSealedDigest(nullptr, nullptr, 0U, nullptr, nullptr), "CryptSIPGetSealedDigest[null]");
        ExpectBoolFalse(C32::InvokeCryptSIPGetSealedDigest(sipBuf.data(), indBuf.data(), 4U, indBuf.data(), &cbOut), "CryptSIPGetSealedDigest[zero_subj]");

        ExpectBoolFalse(C32::InvokeCryptSIPGetSignedDataMsg(nullptr, nullptr, 0U, nullptr, nullptr), "CryptSIPGetSignedDataMsg[null]");
        ExpectBoolFalse(C32::InvokeCryptSIPGetSignedDataMsg(sipBuf.data(), &encType, 0U, &cbOut, indBuf.data()), "CryptSIPGetSignedDataMsg[zero_subj]");

        ExpectBoolFalse(C32::InvokeCryptSIPPutSignedDataMsg(nullptr, 0U, nullptr, 0U, nullptr), "CryptSIPPutSignedDataMsg[null]");
        ExpectBoolFalse(C32::InvokeCryptSIPPutSignedDataMsg(sipBuf.data(), kEncBoth, &sigIdx, 4U, indBuf.data()), "CryptSIPPutSignedDataMsg[zero_subj]");

        ExpectBoolFalse(C32::InvokeCryptSIPRemoveSignedDataMsg(nullptr, 0U), "CryptSIPRemoveSignedDataMsg[null]");
        ExpectBoolFalse(C32::InvokeCryptSIPRemoveSignedDataMsg(sipBuf.data(), 1U), "CryptSIPRemoveSignedDataMsg[zero_subj]");

        ExpectBoolFalse(C32::InvokeCryptSIPVerifyIndirectData(nullptr, nullptr), "CryptSIPVerifyIndirectData[null]");
        ExpectBoolFalse(C32::InvokeCryptSIPVerifyIndirectData(sipBuf.data(), indBuf.data()), "CryptSIPVerifyIndirectData[zero_subj]");
    }

    // D. Internal I_CertFinishSslHandshake, I_PFX*, and Ordinal_1003..1011, Ordinal_2000 (14 drop_to_0 exports)
    {
        std::array<std::uint8_t, 64> sslHsBuf{};
        ExpectBoolFalse(C32::InvokeI_CertFinishSslHandshake(sslHsBuf.data(), 0U, 0U, 0), "I_CertFinishSslHandshake[f0]");
        ExpectBoolFalse(C32::InvokeI_CertFinishSslHandshake(sslHsBuf.data(), 1U, 0U, 1), "I_CertFinishSslHandshake[f1]");

        std::uint32_t pfxCb = 0U;
        std::array<std::uint8_t, 16> pfxIn{};
        std::array<std::uint8_t, 16> pfxOut{};
        ExpectBoolFalse(C32::InvokeI_PFXDecrypt("1.2.840.113549.1.12.1.3", 0U, 0U, nullptr, 0U, nullptr, &pfxCb, L"", 0), "I_PFXDecrypt[null_in]");
        ExpectBoolFalse(C32::InvokeI_PFXDecrypt("", 0U, 1U, pfxIn.data(), 0U, pfxOut.data(), &pfxCb, L"pw", 0), "I_PFXDecrypt[empty_oid]");

        void* hmacOut = nullptr;
        std::size_t hmacSz = 0U;
        ExpectBoolFalse(C32::InvokeI_PFXHMAC("", L"", 0, nullptr, 0U, 0, nullptr, 0U, &hmacOut, &hmacSz), "I_PFXHMAC[empty]");
        ExpectBoolFalse(C32::InvokeI_PFXHMAC("1.3.14.3.2.26", L"pw", 0, nullptr, 0U, 0, pfxIn.data(), 0U, &hmacOut, &hmacSz), "I_PFXHMAC[zero_in]");

        CRYPT_DATA_BLOB emptyPfx{ 0U, nullptr };
        auto u16Pw = MakeUtf16Z(L"cbnt");
        ExpectPtrNull(C32::InvokeI_PFXImportCertStoreEx(&emptyPfx, nullptr, u16Pw.data(), 0U, nullptr), "I_PFXImportCertStoreEx[empty_0]");
        ExpectPtrNull(C32::InvokeI_PFXImportCertStoreEx(&emptyPfx, nullptr, u16Pw.data(), 1U, nullptr), "I_PFXImportCertStoreEx[empty_1]");

        // Ordinal_1003..1011 (internal Crypt32 registry wrappers) & Ordinal_2000
        const HKEY kBadKey = std::bit_cast<HKEY>(static_cast<std::uintptr_t>(0x0BAD0010U));
        auto u16Sub = MakeUtf16Z(L"CbntNoSub");
        void* outPtr = nullptr;
        HKEY outHk = nullptr;
        std::uint32_t disp = 0U;
        std::array<wchar_t, 16> clsW{};
        std::array<char, 16> clsA{};

        ExpectWin32Err(C32::InvokeOrdinal_1003(nullptr, u16Sub.data(), &outPtr), "Ordinal_1003[null]");
        ExpectWin32Err(C32::InvokeOrdinal_1003(kBadKey, u16Sub.data(), &outPtr), "Ordinal_1003[bad]");
        ExpectWin32Err(C32::InvokeOrdinal_1004(kBadKey, L"CbntNoSub", 0U, clsW.data(), 0U, KEY_READ, nullptr, &outHk, &disp), "Ordinal_1004[bad_0]");
        ExpectWin32Err(C32::InvokeOrdinal_1004(kBadKey, L"CbntNoSub", 0U, nullptr, REG_OPTION_VOLATILE, KEY_QUERY_VALUE, nullptr, &outHk, nullptr), "Ordinal_1004[bad_vol]");
        ExpectWin32Err(C32::InvokeOrdinal_1005(nullptr, u16Sub.data(), &outPtr), "Ordinal_1005[null]");
        ExpectWin32Err(C32::InvokeOrdinal_1005(kBadKey, u16Sub.data(), &outPtr), "Ordinal_1005[bad]");
        ExpectWin32Err(C32::InvokeOrdinal_1006(kBadKey, L"CbntNoSub", 0U, KEY_READ, &outHk), "Ordinal_1006[bad_read]");
        ExpectWin32Err(C32::InvokeOrdinal_1006(kBadKey, L"CbntNoSub", 0U, KEY_QUERY_VALUE, &outHk), "Ordinal_1006[bad_qval]");
        ExpectWin32Err(C32::InvokeOrdinal_1007(nullptr, "CbntNoSub", &outPtr), "Ordinal_1007[null]");
        ExpectWin32Err(C32::InvokeOrdinal_1007(kBadKey, "CbntNoSub", &outPtr), "Ordinal_1007[bad]");
        ExpectWin32Err(C32::InvokeOrdinal_1008(kBadKey, "CbntNoSub", 0U, clsA.data(), 0U, KEY_READ, nullptr, &outHk, &disp), "Ordinal_1008[bad_0]");
        ExpectWin32Err(C32::InvokeOrdinal_1008(kBadKey, "CbntNoSub", 0U, nullptr, REG_OPTION_VOLATILE, KEY_QUERY_VALUE, nullptr, &outHk, nullptr), "Ordinal_1008[bad_vol]");
        ExpectWin32Err(C32::InvokeOrdinal_1009(nullptr, "CbntNoSub", &outPtr), "Ordinal_1009[null]");
        ExpectWin32Err(C32::InvokeOrdinal_1009(kBadKey, "CbntNoSub", &outPtr), "Ordinal_1009[bad]");
        ExpectWin32Err(C32::InvokeOrdinal_1010(kBadKey, "CbntNoSub", 0U, KEY_READ, &outHk), "Ordinal_1010[bad_read]");
        ExpectWin32Err(C32::InvokeOrdinal_1010(kBadKey, "CbntNoSub", 0U, KEY_QUERY_VALUE, &outHk), "Ordinal_1010[bad_qval]");
        ExpectWin32Err(C32::InvokeOrdinal_1011(nullptr), "Ordinal_1011[null]");
        ExpectWin32Err(C32::InvokeOrdinal_1011(kBadKey), "Ordinal_1011[bad]");

        std::uint32_t ord2000Len = 0U;
        ExpectBoolFalse(C32::InvokeOrdinal_2000(0U, 0, &outPtr, &ord2000Len), "Ordinal_2000[0]");
        ExpectBoolFalse(C32::InvokeOrdinal_2000(0U, 1, &outPtr, &ord2000Len), "Ordinal_2000[1]");
    }
}
