/// @file FuncBatch5_Crypto.cpp
/// @brief End-to-end functional Google Tests for bcrypt.dll, ncrypt.dll, and crypt32.dll:
///        BCrypt (enum/config, RNG, SHA-256/HMAC/MultiHash/PBKDF2, AES-GCM with tamper check,
///        ECDSA P-256 sign/verify + export/import, ECDH P-256 key agreement),
///        NCrypt (ephemeral in-memory ECDSA P-256, RSA-1024 encrypt/decrypt),
///        Crypt32 (memory store, self-signed cert, X.500 names, Base64/Hex, ASN.1, DPAPI, PFX, PKCS#7).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/BCryptExports.h>
#include <Layers/Crypt32Exports.h>
#include <Layers/NCryptExports.h>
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
#include <vector>

namespace
{

namespace BC = CbNt::Layers::BCrypt;
namespace NC = CbNt::Layers::NCrypt;
namespace C32 = CbNt::Layers::Crypt32;

constexpr bool NtOk(std::int32_t st) noexcept
{
    return st >= 0;
}

// Self-contained clean-room CNG / CryptoAPI ABI structs & constants (avoiding SDK header collision with Include/bcrypt.h)
constexpr std::uint32_t kCryptLocal = 1U;
constexpr std::uint32_t kCryptUm = 1U;
constexpr std::uint32_t kCryptAllProviders = 1U;
constexpr std::uint32_t kBCryptHashInterface = 2U;
constexpr std::uint32_t kBCryptHashOp = 0x00000002U;
constexpr std::uint32_t kBCryptAlgHmacFlag = 0x00000008U;
constexpr std::uint32_t kBCryptMultiFlag = 0x00000040U;
constexpr std::uint32_t kBCryptUseSystemRng = 0x00000002U;
constexpr std::uint32_t kBCryptOpTypeHash = 1U;
constexpr std::uint32_t kBCryptHashOpData = 1U;
constexpr std::uint32_t kBCryptHashOpFinish = 2U;
constexpr std::uint32_t kKdfHashAlgorithm = 0U;
constexpr std::uint32_t kBCryptBufferVersion = 0U;

constexpr std::uint32_t kNCryptSigOp = 0x00000010U;
constexpr std::uint32_t kNCryptPadPkcs1 = 0x00000002U;
constexpr std::uint32_t kNCryptAllowExport = 0x00000001U;
constexpr std::uint32_t kNCryptAllowPlaintextExport = 0x00000002U;

constexpr std::uint32_t kX509AsnEncoding = 0x00000001U;
constexpr std::uint32_t kPkcs7AsnEncoding = 0x00010000U;
constexpr std::uint32_t kCryptStringBase64 = 0x00000001U;
constexpr std::uint32_t kCryptStringHexRaw = 0x0000000CU;
constexpr std::uint32_t kCryptStringNoCrlf = 0x40000000U;
constexpr std::uint32_t kCryptProtectUiForbidden = 0x00000001U;
constexpr std::uint32_t kCryptProtectMemSameProcess = 0x00000000U;
constexpr std::uint32_t kCertX500NameStr = 3U;
constexpr std::uint32_t kCertStoreAddReplaceExisting = 3U;
constexpr std::uint32_t kCertNameSimpleDisplay = 4U;
constexpr std::uint32_t kCertFriendlyNamePropId = 11U;
constexpr std::uint32_t kCertNCryptKeyHandlePropId = 78U;
constexpr std::uint32_t kCertCreateSelfSignNoKeyInfo = 2U;
constexpr std::uint32_t kCertStoreNoCryptReleaseFlag = 1U;
constexpr std::uint32_t kCalgSha256 = 0x0000800CU;
constexpr std::uint32_t kExportPrivateKeys = 0x00000004U;
constexpr std::uint32_t kPkcs12NoPersistKey = 0x00008000U;
constexpr std::uint32_t kCmsgData = 1U;
constexpr std::uint32_t kCmsgContentParam = 2U;

struct LocalCryptoBlob
{
    std::uint32_t cbData;
    std::uint8_t* pbData;
};

struct LocalBitBlob
{
    std::uint32_t cbData;
    std::uint8_t* pbData;
    std::uint32_t cUnusedBits;
};

struct LocalAlgId
{
    char* pszObjId;
    LocalCryptoBlob parameters;
};

struct LocalPubKeyInfo
{
    LocalAlgId algorithm;
    LocalBitBlob publicKey;
};

struct LocalCertInfo
{
    std::uint32_t dwVersion;
    LocalCryptoBlob serialNumber;
    LocalAlgId signatureAlgorithm;
    LocalCryptoBlob issuer;
    FILETIME notBefore;
    FILETIME notAfter;
    LocalCryptoBlob subject;
    LocalPubKeyInfo subjectPublicKeyInfo;
    LocalBitBlob issuerUniqueId;
    LocalBitBlob subjectUniqueId;
    std::uint32_t cExtension;
    void* rgExtension;
};

struct LocalCertContext
{
    std::uint32_t dwCertEncodingType;
    std::uint8_t* pbCertEncoded;
    std::uint32_t cbCertEncoded;
    LocalCertInfo* pCertInfo;
    void* hCertStore;
};

struct LocalMultiHashOp
{
    std::uint32_t iHash;
    std::uint32_t hashOperation;
    std::uint8_t* pbBuffer;
    std::uint32_t cbBuffer;
};

struct LocalAuthCipherModeInfo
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

} // namespace

TEST(Func_Crypto_BCrypt, EnumHashPbkdf2AesGcmEcdsaAndEcdhRoundTrips)
{
    // 1. Provider/Algorithm/Context read-only enumeration & FIPS query
    {
        std::uint8_t fips = 0U;
        EXPECT_TRUE(NtOk(BC::InvokeBCryptGetFipsAlgorithmMode(&fips).value()));

        std::uint32_t algCnt = 0U;
        void* algList = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptEnumAlgorithms(kBCryptHashOp, &algCnt, &algList, 0U).value()));
        EXPECT_GT(algCnt, 0U);
        CbNt::Testing::ExpectVoidOk(BC::InvokeBCryptFreeBuffer(algList), "BCryptFreeBuffer[algList]");

        std::uint32_t provCnt = 0U;
        void* provList = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptEnumProviders(L"SHA256", &provCnt, &provList, 0U).value()));
        EXPECT_GT(provCnt, 0U);
        CbNt::Testing::ExpectVoidOk(BC::InvokeBCryptFreeBuffer(provList), "BCryptFreeBuffer[provList]");

        std::uint32_t cb = 0U;
        void* regBuf = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptEnumRegisteredProviders(&cb, &regBuf).value()));
        CbNt::Testing::ExpectVoidOk(BC::InvokeBCryptFreeBuffer(regBuf), "BCryptFreeBuffer[regBuf]");

        cb = 0U;
        void* ctxBuf = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptEnumContexts(kCryptLocal, &cb, &ctxBuf).value()));
        CbNt::Testing::ExpectVoidOk(BC::InvokeBCryptFreeBuffer(ctxBuf), "BCryptFreeBuffer[ctxBuf]");

        cb = 0U;
        void* cfBuf = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptEnumContextFunctions(kCryptLocal, L"Default", kBCryptHashInterface, &cb, &cfBuf).value()));
        CbNt::Testing::ExpectVoidOk(BC::InvokeBCryptFreeBuffer(cfBuf), "BCryptFreeBuffer[cfBuf]");

        cb = 0U;
        void* cfpBuf = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptEnumContextFunctionProviders(kCryptLocal, L"Default", kBCryptHashInterface, L"SHA256", &cb, &cfpBuf).value()));
        CbNt::Testing::ExpectVoidOk(BC::InvokeBCryptFreeBuffer(cfpBuf), "BCryptFreeBuffer[cfpBuf]");

        cb = 0U;
        void* ccBuf = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptQueryContextConfiguration(kCryptLocal, L"Default", &cb, &ccBuf).value()));
        CbNt::Testing::ExpectVoidOk(BC::InvokeBCryptFreeBuffer(ccBuf), "BCryptFreeBuffer[ccBuf]");

        cb = 0U;
        void* prBuf = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptQueryProviderRegistration(L"Microsoft Primitive Provider", kCryptUm, kBCryptHashInterface, &cb, &prBuf).value()));
        CbNt::Testing::ExpectVoidOk(BC::InvokeBCryptFreeBuffer(prBuf), "BCryptFreeBuffer[prBuf]");

        cb = 0U;
        void* resBuf = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptResolveProviders(L"Default", kBCryptHashInterface, L"SHA256", nullptr, kCryptUm, kCryptAllProviders, &cb, &resBuf).value()));
        CbNt::Testing::ExpectVoidOk(BC::InvokeBCryptFreeBuffer(resBuf), "BCryptFreeBuffer[resBuf]");
    }

    // 2. RNG, SHA-256 (streaming + duplicate + single-shot), MultiHash, PBKDF2
    {
        std::array<std::uint8_t, 32U> r1{}, r2{};
        ASSERT_TRUE(NtOk(BC::InvokeBCryptGenRandom(nullptr, r1.data(), 32U, kBCryptUseSystemRng).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptGenRandom(nullptr, r2.data(), 32U, kBCryptUseSystemRng).value()));
        EXPECT_NE(std::memcmp(r1.data(), r2.data(), 32U), 0);

        void* hShaAlg = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptOpenAlgorithmProvider(&hShaAlg, L"SHA256", nullptr, kBCryptAlgHmacFlag).value()));
        std::uint8_t pw[] = "password";
        std::uint8_t salt[] = "salt";
        std::array<std::uint8_t, 32U> dk1{}, dk2{};
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDeriveKeyPBKDF2(hShaAlg, pw, 8U, salt, 4U, 1ULL, dk1.data(), 32U, 0U).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDeriveKeyPBKDF2(hShaAlg, pw, 8U, salt, 4U, 1ULL, dk2.data(), 32U, 0U).value()));
        EXPECT_EQ(std::memcmp(dk1.data(), dk2.data(), 32U), 0);
        EXPECT_EQ(dk1[0], 0x12U);
        EXPECT_EQ(dk1[1], 0x0FU);
        EXPECT_EQ(dk1[2], 0xB6U);
        EXPECT_EQ(dk1[3], 0xCFU);
        ASSERT_TRUE(NtOk(BC::InvokeBCryptCloseAlgorithmProvider(hShaAlg, 0U).value()));

        void* hSha = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptOpenAlgorithmProvider(&hSha, L"SHA256", nullptr, 0U).value()));
        std::uint32_t objLen = 0U, resLen = 0U;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptGetProperty(hSha, L"ObjectLength", std::bit_cast<std::uint8_t*>(&objLen), sizeof(objLen), &resLen, 0U).value()));
        std::vector<std::uint8_t> hObj1(objLen), hObj2(objLen);
        void* hh1 = nullptr;
        void* hh2 = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptCreateHash(hSha, &hh1, hObj1.data(), objLen, nullptr, 0U, 0U).value()));
        std::uint8_t abc[] = "abc";
        ASSERT_TRUE(NtOk(BC::InvokeBCryptHashData(hh1, abc, 1U, 0U).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDuplicateHash(hh1, &hh2, hObj2.data(), objLen, 0U).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptHashData(hh1, abc + 1, 2U, 0U).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptHashData(hh2, abc + 1, 2U, 0U).value()));
        std::array<std::uint8_t, 32U> d1{}, d2{}, d3{};
        ASSERT_TRUE(NtOk(BC::InvokeBCryptFinishHash(hh1, d1.data(), 32U, 0U).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptFinishHash(hh2, d2.data(), 32U, 0U).value()));
        EXPECT_EQ(d1[0], 0xBAU);
        EXPECT_EQ(d1[1], 0x78U);
        EXPECT_EQ(std::memcmp(d1.data(), d2.data(), 32U), 0);
        ASSERT_TRUE(NtOk(BC::InvokeBCryptHash(hSha, nullptr, 0U, abc, 3U, d3.data(), 32U).value()));
        EXPECT_EQ(std::memcmp(d1.data(), d3.data(), 32U), 0);
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDestroyHash(hh1).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDestroyHash(hh2).value()));

        void* hMhAlg = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptOpenAlgorithmProvider(&hMhAlg, L"SHA256", nullptr, kBCryptMultiFlag).value()));
        void* hMh = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptCreateMultiHash(hMhAlg, &hMh, 2U, nullptr, 0U, nullptr, 0U, 0U).value()));
        std::array<std::uint8_t, 32U> mhOut0{}, mhOut1{};
        LocalMultiHashOp ops[4]{
            { 0U, kBCryptHashOpData, abc, 3U },
            { 1U, kBCryptHashOpData, abc, 3U },
            { 0U, kBCryptHashOpFinish, mhOut0.data(), 32U },
            { 1U, kBCryptHashOpFinish, mhOut1.data(), 32U },
        };
        ASSERT_TRUE(NtOk(BC::InvokeBCryptProcessMultiOperations(hMh, kBCryptOpTypeHash, ops, sizeof(ops), 0U).value()));
        EXPECT_EQ(std::memcmp(mhOut0.data(), d1.data(), 32U), 0);
        EXPECT_EQ(std::memcmp(mhOut1.data(), d1.data(), 32U), 0);
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDestroyHash(hMh).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptCloseAlgorithmProvider(hMhAlg, 0U).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptCloseAlgorithmProvider(hSha, 0U).value()));
    }

    // 3. AES-128-GCM Authenticated Encrypt/Decrypt + Tamper Detection + Key Duplicate/Export/Import
    {
        void* hAes = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptOpenAlgorithmProvider(&hAes, L"AES", nullptr, 0U).value()));
        wchar_t gcmMode[] = L"ChainingModeGCM";
        ASSERT_TRUE(NtOk(BC::InvokeBCryptSetProperty(
            hAes, L"ChainingMode", std::bit_cast<std::uint8_t*>(&gcmMode[0]), sizeof(gcmMode), 0U).value()));
        std::array<std::uint8_t, 16U> keyBytes{ 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16 };
        void* hKey = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptGenerateSymmetricKey(hAes, &hKey, nullptr, 0U, keyBytes.data(), 16U, 0U).value()));

        std::array<std::uint8_t, 12U> nonce{ 0xA,0xB,0xC,0xD,1,2,3,4,5,6,7,8 };
        std::array<std::uint8_t, 16U> tag{};
        std::uint8_t pt[] = "CBNT_AES_GCM_PAYLOAD";
        std::array<std::uint8_t, 20U> ct{}, dec{};
        LocalAuthCipherModeInfo authInfo{};
        authInfo.cbSize = sizeof(authInfo);
        authInfo.dwInfoVersion = 1U;
        authInfo.pbNonce = nonce.data();
        authInfo.cbNonce = static_cast<std::uint32_t>(nonce.size());
        authInfo.pbTag = tag.data();
        authInfo.cbTag = static_cast<std::uint32_t>(tag.size());
        std::uint32_t outLen = 0U;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptEncrypt(hKey, pt, 20U, &authInfo, nullptr, 0U, ct.data(), 20U, &outLen, 0U).value()));
        EXPECT_EQ(outLen, 20U);
        EXPECT_NE(std::memcmp(ct.data(), pt, 20U), 0);

        std::uint32_t expLen = 0U;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptExportKey(hKey, nullptr, L"KeyDataBlob", nullptr, 0U, &expLen, 0U).value()));
        std::vector<std::uint8_t> kBlob(expLen);
        ASSERT_TRUE(NtOk(BC::InvokeBCryptExportKey(hKey, nullptr, L"KeyDataBlob", kBlob.data(), expLen, &expLen, 0U).value()));
        void* hImp = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptImportKey(hAes, nullptr, L"KeyDataBlob", &hImp, nullptr, 0U, kBlob.data(), expLen, 0U).value()));
        void* hDup = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDuplicateKey(hImp, &hDup, nullptr, 0U, 0U).value()));

        ASSERT_TRUE(NtOk(BC::InvokeBCryptDecrypt(hDup, ct.data(), 20U, &authInfo, nullptr, 0U, dec.data(), 20U, &outLen, 0U).value()));
        EXPECT_EQ(std::memcmp(dec.data(), pt, 20U), 0);

        // Negative tamper check: flipping 1 bit in tag MUST fail!
        tag[0] ^= 0x01U;
        EXPECT_FALSE(NtOk(BC::InvokeBCryptDecrypt(hDup, ct.data(), 20U, &authInfo, nullptr, 0U, dec.data(), 20U, &outLen, 0U).value()));

        ASSERT_TRUE(NtOk(BC::InvokeBCryptDestroyKey(hDup).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDestroyKey(hImp).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDestroyKey(hKey).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptCloseAlgorithmProvider(hAes, 0U).value()));
    }

    // 4. ECDSA P-256 Sign/Verify + Export/Import + ECDH P-256 Secret Agreement + DeriveKey
    {
        void* hEcdsa = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptOpenAlgorithmProvider(&hEcdsa, L"ECDSA_P256", nullptr, 0U).value()));
        void* hSignKey = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptGenerateKeyPair(hEcdsa, &hSignKey, 256U, 0U).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptFinalizeKeyPair(hSignKey, 0U).value()));

        std::array<std::uint8_t, 32U> hashVal{};
        hashVal.fill(0x42U);
        std::uint32_t sigLen = 0U;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptSignHash(hSignKey, nullptr, hashVal.data(), 32U, nullptr, 0U, &sigLen, 0U).value()));
        std::vector<std::uint8_t> sig(sigLen);
        ASSERT_TRUE(NtOk(BC::InvokeBCryptSignHash(hSignKey, nullptr, hashVal.data(), 32U, sig.data(), sigLen, &sigLen, 0U).value()));

        std::uint32_t pubLen = 0U;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptExportKey(hSignKey, nullptr, L"ECCPUBLICBLOB", nullptr, 0U, &pubLen, 0U).value()));
        std::vector<std::uint8_t> pubBlob(pubLen);
        ASSERT_TRUE(NtOk(BC::InvokeBCryptExportKey(hSignKey, nullptr, L"ECCPUBLICBLOB", pubBlob.data(), pubLen, &pubLen, 0U).value()));
        void* hPubKey = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptImportKeyPair(hEcdsa, nullptr, L"ECCPUBLICBLOB", &hPubKey, pubBlob.data(), pubLen, 0U).value()));

        EXPECT_TRUE(NtOk(BC::InvokeBCryptVerifySignature(hPubKey, nullptr, hashVal.data(), 32U, sig.data(), sigLen, 0U).value()));
        hashVal[0] ^= 0xFFU;
        EXPECT_FALSE(NtOk(BC::InvokeBCryptVerifySignature(hPubKey, nullptr, hashVal.data(), 32U, sig.data(), sigLen, 0U).value()));

        ASSERT_TRUE(NtOk(BC::InvokeBCryptDestroyKey(hPubKey).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDestroyKey(hSignKey).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptCloseAlgorithmProvider(hEcdsa, 0U).value()));

        void* hEcdh = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptOpenAlgorithmProvider(&hEcdh, L"ECDH_P256", nullptr, 0U).value()));
        void* kA = nullptr;
        void* kB = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptGenerateKeyPair(hEcdh, &kA, 256U, 0U).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptFinalizeKeyPair(kA, 0U).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptGenerateKeyPair(hEcdh, &kB, 256U, 0U).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptFinalizeKeyPair(kB, 0U).value()));

        std::uint32_t pbLen = 0U;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptExportKey(kA, nullptr, L"ECCPUBLICBLOB", nullptr, 0U, &pbLen, 0U).value()));
        std::vector<std::uint8_t> pubA(pbLen), pubB(pbLen);
        ASSERT_TRUE(NtOk(BC::InvokeBCryptExportKey(kA, nullptr, L"ECCPUBLICBLOB", pubA.data(), pbLen, &pbLen, 0U).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptExportKey(kB, nullptr, L"ECCPUBLICBLOB", pubB.data(), pbLen, &pbLen, 0U).value()));
        void* hPubA = nullptr;
        void* hPubB = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptImportKeyPair(hEcdh, nullptr, L"ECCPUBLICBLOB", &hPubA, pubA.data(), pbLen, 0U).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptImportKeyPair(hEcdh, nullptr, L"ECCPUBLICBLOB", &hPubB, pubB.data(), pbLen, 0U).value()));

        void* secA = nullptr;
        void* secB = nullptr;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptSecretAgreement(kA, hPubB, &secA, 0U).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptSecretAgreement(kB, hPubA, &secB, 0U).value()));
        wchar_t kdfSha[] = L"SHA256";
        LocalBCryptBuffer algParam{ sizeof(kdfSha), kKdfHashAlgorithm, kdfSha };
        LocalBCryptBufferDesc pDesc{ kBCryptBufferVersion, 1U, &algParam };
        std::array<std::uint8_t, 32U> outA{}, outB{};
        std::uint32_t resA = 0U, resB = 0U;
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDeriveKey(secA, L"HASH", &pDesc, outA.data(), 32U, &resA, 0U).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDeriveKey(secB, L"HASH", &pDesc, outB.data(), 32U, &resB, 0U).value()));
        EXPECT_EQ(resA, 32U);
        EXPECT_EQ(std::memcmp(outA.data(), outB.data(), 32U), 0);

        ASSERT_TRUE(NtOk(BC::InvokeBCryptDestroySecret(secA).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDestroySecret(secB).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDestroyKey(hPubA).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDestroyKey(hPubB).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDestroyKey(kA).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptDestroyKey(kB).value()));
        ASSERT_TRUE(NtOk(BC::InvokeBCryptCloseAlgorithmProvider(hEcdh, 0U).value()));
    }
}

TEST(Func_Crypto_NCryptAndCrypt32, EphemeralNCryptKeysAndCrypt32CertsDpapiPfxPkcs7)
{
    // 1. NCrypt ephemeral (unnamed, zero disk persistence!) ECDSA & RSA round-trips
    {
        std::uint32_t pCnt = 0U;
        void* pList = nullptr;
        ASSERT_EQ(NC::InvokeNCryptEnumStorageProviders(&pCnt, &pList, 0U).value(), ERROR_SUCCESS);
        EXPECT_GT(pCnt, 0U);
        CbNt::Testing::ExpectValEq(NC::InvokeNCryptFreeBuffer(pList), 0ULL, "InvokeNCryptFreeBuffer");

        std::uintptr_t hProv = 0U;
        ASSERT_EQ(NC::InvokeNCryptOpenStorageProvider(&hProv, L"Microsoft Software Key Storage Provider", 0U).value(), ERROR_SUCCESS);
        std::uint32_t aCnt = 0U;
        void* aList = nullptr;
        ASSERT_EQ(NC::InvokeNCryptEnumAlgorithms(hProv, kNCryptSigOp, &aCnt, &aList, 0U).value(), ERROR_SUCCESS);
        EXPECT_GT(aCnt, 0U);
        CbNt::Testing::ExpectValEq(NC::InvokeNCryptFreeBuffer(aList), 0ULL, "InvokeNCryptFreeBuffer");
        EXPECT_EQ(NC::InvokeNCryptIsAlgSupported(hProv, L"ECDSA_P256", 0U).value(), ERROR_SUCCESS);

        std::uintptr_t hEc = 0U;
        ASSERT_EQ(NC::InvokeNCryptCreatePersistedKey(hProv, &hEc, L"ECDSA_P256", nullptr, 0U, 0U).value(), ERROR_SUCCESS);
        ASSERT_EQ(NC::InvokeNCryptFinalizeKey(hEc, 0U).value(), ERROR_SUCCESS);
        EXPECT_NE(NC::InvokeNCryptIsKeyHandle(hEc).value(), 0);
        std::uint32_t keyBits = 0U, propRes = 0U;
        EXPECT_EQ(NC::InvokeNCryptGetProperty(hEc, L"Length", std::bit_cast<std::uint8_t*>(&keyBits), sizeof(keyBits), &propRes, 0U).value(), ERROR_SUCCESS);
        EXPECT_EQ(keyBits, 256U);

        std::array<std::uint8_t, 32U> hval{};
        hval.fill(0x77U);
        std::uint32_t sigLen = 0U;
        ASSERT_EQ(NC::InvokeNCryptSignHash(hEc, nullptr, hval.data(), 32U, nullptr, 0U, &sigLen, 0U).value(), ERROR_SUCCESS);
        std::vector<std::uint8_t> sig(sigLen);
        ASSERT_EQ(NC::InvokeNCryptSignHash(hEc, nullptr, hval.data(), 32U, sig.data(), sigLen, &sigLen, 0U).value(), ERROR_SUCCESS);
        EXPECT_EQ(NC::InvokeNCryptVerifySignature(hEc, nullptr, hval.data(), 32U, sig.data(), sigLen, 0U).value(), ERROR_SUCCESS);

        std::uint32_t pubLen = 0U;
        ASSERT_EQ(NC::InvokeNCryptExportKey(hEc, 0U, L"ECCPUBLICBLOB", nullptr, nullptr, 0U, &pubLen, 0U).value(), ERROR_SUCCESS);
        std::vector<std::uint8_t> pub(pubLen);
        ASSERT_EQ(NC::InvokeNCryptExportKey(hEc, 0U, L"ECCPUBLICBLOB", nullptr, pub.data(), pubLen, &pubLen, 0U).value(), ERROR_SUCCESS);
        std::uintptr_t hImp = 0U;
        ASSERT_EQ(NC::InvokeNCryptImportKey(hProv, 0U, L"ECCPUBLICBLOB", nullptr, &hImp, pub.data(), pubLen, 0U).value(), ERROR_SUCCESS);
        EXPECT_EQ(NC::InvokeNCryptVerifySignature(hImp, nullptr, hval.data(), 32U, sig.data(), sigLen, 0U).value(), ERROR_SUCCESS);
        EXPECT_EQ(NC::InvokeNCryptFreeObject(hImp).value(), ERROR_SUCCESS);
        EXPECT_EQ(NC::InvokeNCryptFreeObject(hEc).value(), ERROR_SUCCESS);

        std::uintptr_t hRsa = 0U;
        ASSERT_EQ(NC::InvokeNCryptCreatePersistedKey(hProv, &hRsa, L"RSA", nullptr, 0U, 0U).value(), ERROR_SUCCESS);
        std::uint32_t rsaLen = 1024U;
        EXPECT_EQ(NC::InvokeNCryptSetProperty(hRsa, L"Length", std::bit_cast<std::uint8_t*>(&rsaLen), sizeof(rsaLen), 0U).value(), ERROR_SUCCESS);
        ASSERT_EQ(NC::InvokeNCryptFinalizeKey(hRsa, 0U).value(), ERROR_SUCCESS);
        std::uint8_t msg[] = "NCrypt_RSA_OK";
        std::uint32_t ctLen = 0U;
        ASSERT_EQ(NC::InvokeNCryptEncrypt(hRsa, msg, 13U, nullptr, nullptr, 0U, &ctLen, kNCryptPadPkcs1).value(), ERROR_SUCCESS);
        std::vector<std::uint8_t> ct(ctLen), pt(ctLen);
        ASSERT_EQ(NC::InvokeNCryptEncrypt(hRsa, msg, 13U, nullptr, ct.data(), ctLen, &ctLen, kNCryptPadPkcs1).value(), ERROR_SUCCESS);
        std::uint32_t ptLen = 0U;
        ASSERT_EQ(NC::InvokeNCryptDecrypt(hRsa, ct.data(), ctLen, nullptr, pt.data(), ctLen, &ptLen, kNCryptPadPkcs1).value(), ERROR_SUCCESS);
        EXPECT_EQ(ptLen, 13U);
        EXPECT_EQ(std::memcmp(pt.data(), msg, 13U), 0);
        EXPECT_EQ(NC::InvokeNCryptFreeObject(hRsa).value(), ERROR_SUCCESS);
        EXPECT_EQ(NC::InvokeNCryptFreeObject(hProv).value(), ERROR_SUCCESS);
    }

    // 2. Crypt32: Base64/Hex, DPAPI, X.500 Name, Memory Store, Self-Signed Cert, PFX, ASN.1, PKCS#7
    {
        const std::uint8_t raw[] = { 0x43U, 0x42U, 0x4EU, 0x54U };
        wchar_t b64W[32]{};
        std::uint32_t cchW = 32U;
        ASSERT_NE(C32::InvokeCryptBinaryToStringW(raw, 4U, kCryptStringBase64 | kCryptStringNoCrlf, b64W, &cchW).value(), 0);
        EXPECT_STREQ(b64W, L"Q0JOVA==");
        std::uint8_t back[16]{};
        std::uint32_t cbBack = 16U;
        ASSERT_NE(C32::InvokeCryptStringToBinaryW(b64W, 0U, kCryptStringBase64, back, &cbBack, nullptr, nullptr).value(), 0);
        EXPECT_EQ(cbBack, 4U);
        EXPECT_EQ(std::memcmp(back, raw, 4U), 0);

        char hexA[32]{};
        std::uint32_t cchA = 32U;
        ASSERT_NE(C32::InvokeCryptBinaryToStringA(raw, 4U, kCryptStringHexRaw | kCryptStringNoCrlf, hexA, &cchA).value(), 0);
        cbBack = 16U;
        ASSERT_NE(C32::InvokeCryptStringToBinaryA(hexA, 0U, kCryptStringHexRaw, back, &cbBack, nullptr, nullptr).value(), 0);
        EXPECT_EQ(std::memcmp(back, raw, 4U), 0);

        std::uint8_t secret[] = "CBNT_DPAPI_SECRET_123";
        LocalCryptoBlob inBlob{ 21U, secret };
        LocalCryptoBlob encBlob{}, decBlob{};
        constexpr std::uint32_t kCryptProtectLocalMachine = 0x00000004U;
        std::uint32_t dpapiFlags = kCryptProtectUiForbidden;
        auto rProt = C32::InvokeCryptProtectData(&inBlob, L"CbNtTest", nullptr, nullptr, nullptr, dpapiFlags, &encBlob);
        if (!rProt.has_value() || *rProt == 0)
        {
            dpapiFlags |= kCryptProtectLocalMachine;
            rProt = C32::InvokeCryptProtectData(&inBlob, L"CbNtTest", nullptr, nullptr, nullptr, dpapiFlags, &encBlob);
            CbNt::Testing::ExpectBoolTrue(rProt, "CryptProtectData[machine_fallback]");
        }
        ASSERT_NE(rProt.value(), 0);
        wchar_t* descOut = nullptr;
        ASSERT_NE(C32::InvokeCryptUnprotectData(&encBlob, &descOut, nullptr, nullptr, nullptr, dpapiFlags, &decBlob).value(), 0);
        EXPECT_EQ(decBlob.cbData, 21U);
        EXPECT_EQ(std::memcmp(decBlob.pbData, secret, 21U), 0);
        ::LocalFree(encBlob.pbData);
        ::LocalFree(decBlob.pbData);
        ::LocalFree(descOut);

        std::array<std::uint8_t, 32U> memBlk{};
        std::memcpy(memBlk.data(), "16ByteBlockTest!", 16U);
        ASSERT_NE(C32::InvokeCryptProtectMemory(memBlk.data(), 32U, kCryptProtectMemSameProcess).value(), 0);
        EXPECT_NE(std::memcmp(memBlk.data(), "16ByteBlockTest!", 16U), 0);
        ASSERT_NE(C32::InvokeCryptUnprotectMemory(memBlk.data(), 32U, kCryptProtectMemSameProcess).value(), 0);
        EXPECT_EQ(std::memcmp(memBlk.data(), "16ByteBlockTest!", 16U), 0);

        std::uint32_t nameCb = 0U;
        ASSERT_NE(C32::InvokeCertStrToNameW(kX509AsnEncoding, L"CN=CbNtTestCert", kCertX500NameStr, nullptr, nullptr, &nameCb, nullptr).value(), 0);
        std::vector<std::uint8_t> nameBytes(nameCb);
        ASSERT_NE(C32::InvokeCertStrToNameW(kX509AsnEncoding, L"CN=CbNtTestCert", kCertX500NameStr, nullptr, nameBytes.data(), &nameCb, nullptr).value(), 0);
        LocalCryptoBlob nameBlob{ nameCb, nameBytes.data() };
        wchar_t nameBack[64]{};
        EXPECT_GT(C32::InvokeCertNameToStrW(kX509AsnEncoding, &nameBlob, kCertX500NameStr, nameBack, 64U).value(), 0U);
        EXPECT_NE(std::wcsstr(nameBack, L"CbNtTestCert"), nullptr);

        std::uintptr_t hKsp = 0U, hCertKey = 0U;
        ASSERT_EQ(NC::InvokeNCryptOpenStorageProvider(&hKsp, L"Microsoft Software Key Storage Provider", 0U).value(), ERROR_SUCCESS);
        ASSERT_EQ(NC::InvokeNCryptCreatePersistedKey(hKsp, &hCertKey, L"RSA", nullptr, 0U, 0U).value(), ERROR_SUCCESS);
        std::uint32_t expPolicy = kNCryptAllowExport | kNCryptAllowPlaintextExport;
        CbNt::Testing::ExpectValEq(NC::InvokeNCryptSetProperty(hCertKey, L"Export Policy", std::bit_cast<std::uint8_t*>(&expPolicy), sizeof(expPolicy), 0U), 0ULL, "InvokeNCryptSetProperty");
        ASSERT_EQ(NC::InvokeNCryptFinalizeKey(hCertKey, 0U).value(), ERROR_SUCCESS);

        char rsaSha256Oid[] = "1.2.840.113549.1.1.11";
        LocalAlgId sigAlg{ &rsaSha256Oid[0], LocalCryptoBlob{ 0U, nullptr } };
        const auto rCert = C32::InvokeCertCreateSelfSignCertificate(
            hCertKey, &nameBlob, kCertCreateSelfSignNoKeyInfo, nullptr, &sigAlg, nullptr, nullptr, nullptr);
        CbNt::Testing::ExpectPtrNonNull(rCert, "CertCreateSelfSignCertificate");
        const auto* cert = static_cast<const LocalCertContext*>(rCert.value());
        ASSERT_NE(cert, nullptr);

        const auto* memStoreProv = std::bit_cast<const char*>(static_cast<std::uintptr_t>(2U)); // CERT_STORE_PROV_MEMORY
        void* hStore = C32::InvokeCertOpenStore(memStoreProv, 0U, 0U, 0U, nullptr).value();
        ASSERT_NE(hStore, nullptr);
        void* hDupStore = C32::InvokeCertDuplicateStore(hStore).value();
        ASSERT_NE(hDupStore, nullptr);
        EXPECT_NE(C32::InvokeCertAddCertificateContextToStore(hStore, cert, kCertStoreAddReplaceExisting, nullptr).value(), 0);

        const auto rEnumCert = C32::InvokeCertEnumCertificatesInStore(hStore, nullptr);
        CbNt::Testing::ExpectPtrNonNull(rEnumCert, "CertEnumCertificatesInStore");
        const auto* enumCert = static_cast<const LocalCertContext*>(rEnumCert.value());
        ASSERT_NE(enumCert, nullptr);
        EXPECT_NE(C32::InvokeCertSetCertificateContextProperty(
            enumCert, kCertNCryptKeyHandlePropId, kCertStoreNoCryptReleaseFlag, std::bit_cast<const void*>(hCertKey)).value(), 0);
        const auto rDupCert = C32::InvokeCertDuplicateCertificateContext(enumCert);
        CbNt::Testing::ExpectPtrNonNull(rDupCert, "CertDuplicateCertificateContext");
        const auto* dupCert = static_cast<const LocalCertContext*>(rDupCert.value());
        ASSERT_NE(dupCert, nullptr);
        EXPECT_NE(C32::InvokeCertCompareCertificate(kX509AsnEncoding, cert->pCertInfo, dupCert->pCertInfo).value(), 0);
        EXPECT_NE(C32::InvokeCertCompareCertificateName(kX509AsnEncoding, &cert->pCertInfo->subject, &dupCert->pCertInfo->subject).value(), 0);
        EXPECT_NE(C32::InvokeCertComparePublicKeyInfo(kX509AsnEncoding, &cert->pCertInfo->subjectPublicKeyInfo, &dupCert->pCertInfo->subjectPublicKeyInfo).value(), 0);
        EXPECT_EQ(C32::InvokeCertVerifyTimeValidity(nullptr, cert->pCertInfo).value(), 0);

        wchar_t cnW[64]{};
        char cnA[64]{};
        EXPECT_GT(C32::InvokeCertGetNameStringW(cert, kCertNameSimpleDisplay, 0U, nullptr, cnW, 64U).value(), 1U);
        EXPECT_STREQ(cnW, L"CbNtTestCert");
        EXPECT_GT(C32::InvokeCertGetNameStringA(cert, kCertNameSimpleDisplay, 0U, nullptr, cnA, 64U).value(), 1U);
        EXPECT_STREQ(cnA, "CbNtTestCert");

        std::array<std::uint8_t, 32U> cHash1{}, cHash2{}, pkHash{};
        std::uint32_t hl1 = 32U, hl2 = 32U, hl3 = 32U;
        EXPECT_NE(C32::InvokeCryptHashCertificate(0U, kCalgSha256, 0U, cert->pbCertEncoded, cert->cbCertEncoded, cHash1.data(), &hl1).value(), 0);
        EXPECT_NE(C32::InvokeCryptHashCertificate2(L"SHA256", 0U, nullptr, cert->pbCertEncoded, cert->cbCertEncoded, cHash2.data(), &hl2).value(), 0);
        EXPECT_EQ(std::memcmp(cHash1.data(), cHash2.data(), 32U), 0);
        EXPECT_NE(C32::InvokeCryptHashPublicKeyInfo(0U, kCalgSha256, 0U, kX509AsnEncoding, &cert->pCertInfo->subjectPublicKeyInfo, pkHash.data(), &hl3).value(), 0);

        wchar_t friendly[] = L"CbNtFriendly";
        LocalCryptoBlob fBlob{ sizeof(friendly), std::bit_cast<std::uint8_t*>(&friendly[0]) };
        EXPECT_NE(C32::InvokeCertSetCertificateContextProperty(enumCert, kCertFriendlyNamePropId, 0U, &fBlob).value(), 0);
        std::uint32_t propLen = 0U;
        EXPECT_NE(C32::InvokeCertGetCertificateContextProperty(enumCert, kCertFriendlyNamePropId, nullptr, &propLen).value(), 0);
        EXPECT_EQ(propLen, sizeof(friendly));

        LocalCryptoBlob pfxBlob{};
        ASSERT_NE(C32::InvokePFXExportCertStoreEx(hStore, &pfxBlob, L"CbNtPwd!", nullptr, kExportPrivateKeys).value(), 0);
        std::vector<std::uint8_t> pfxBytes(pfxBlob.cbData);
        pfxBlob.pbData = pfxBytes.data();
        ASSERT_NE(C32::InvokePFXExportCertStoreEx(hStore, &pfxBlob, L"CbNtPwd!", nullptr, kExportPrivateKeys).value(), 0);
        EXPECT_NE(C32::InvokePFXIsPFXBlob(&pfxBlob).value(), 0);
        EXPECT_NE(C32::InvokePFXVerifyPassword(&pfxBlob, L"CbNtPwd!", 0U).value(), 0);
        EXPECT_EQ(C32::InvokePFXVerifyPassword(&pfxBlob, L"WrongPwd", 0U).value(), 0);
        void* hImpStore = C32::InvokePFXImportCertStore(&pfxBlob, L"CbNtPwd!", kPkcs12NoPersistKey).value();
        ASSERT_NE(hImpStore, nullptr);
        EXPECT_NE(C32::InvokeCertCloseStore(hImpStore, 0U).value(), 0);

        EXPECT_NE(C32::InvokeCertFreeCertificateContext(dupCert).value(), 0);
        EXPECT_NE(C32::InvokeCertDeleteCertificateFromStore(enumCert).value(), 0);
        EXPECT_NE(C32::InvokeCertFreeCertificateContext(cert).value(), 0);
        EXPECT_NE(C32::InvokeCertCloseStore(hDupStore, 0U).value(), 0);
        EXPECT_NE(C32::InvokeCertCloseStore(hStore, 0U).value(), 0);
        EXPECT_EQ(NC::InvokeNCryptFreeObject(hCertKey).value(), ERROR_SUCCESS);
        EXPECT_EQ(NC::InvokeNCryptFreeObject(hKsp).value(), ERROR_SUCCESS);

        FILETIME ftNow{};
        ::GetSystemTimeAsFileTime(&ftNow);
        const auto* choiceOfTime = std::bit_cast<const char*>(static_cast<std::uintptr_t>(30U)); // X509_CHOICE_OF_TIME
        std::uint32_t encCb = 0U;
        ASSERT_NE(C32::InvokeCryptEncodeObjectEx(kX509AsnEncoding, choiceOfTime, &ftNow, 0U, nullptr, nullptr, &encCb).value(), 0);
        std::vector<std::uint8_t> asnBuf(encCb);
        ASSERT_NE(C32::InvokeCryptEncodeObjectEx(kX509AsnEncoding, choiceOfTime, &ftNow, 0U, nullptr, asnBuf.data(), &encCb).value(), 0);
        FILETIME ftBack{};
        std::uint32_t decCb = sizeof(ftBack);
        ASSERT_NE(C32::InvokeCryptDecodeObjectEx(kX509AsnEncoding, choiceOfTime, asnBuf.data(), encCb, 0U, nullptr, &ftBack, &decCb).value(), 0);

        void* hMsg = C32::InvokeCryptMsgOpenToEncode(kPkcs7AsnEncoding | kX509AsnEncoding, 0U, kCmsgData, nullptr, nullptr, nullptr).value();
        ASSERT_NE(hMsg, nullptr);
        const std::uint8_t msgData[8] = { 'P','K','C','S','7','_','O','K' };
        ASSERT_NE(C32::InvokeCryptMsgUpdate(hMsg, msgData, 8U, TRUE).value(), 0);
        std::uint32_t msgLen = 0U;
        ASSERT_NE(C32::InvokeCryptMsgGetParam(hMsg, kCmsgContentParam, 0U, nullptr, &msgLen).value(), 0);
        std::vector<std::uint8_t> msgBytes(msgLen);
        ASSERT_NE(C32::InvokeCryptMsgGetParam(hMsg, kCmsgContentParam, 0U, msgBytes.data(), &msgLen).value(), 0);
        EXPECT_NE(C32::InvokeCryptMsgClose(hMsg).value(), 0);

        void* hDecMsg = C32::InvokeCryptMsgOpenToDecode(kPkcs7AsnEncoding | kX509AsnEncoding, 0U, 0U, 0U, nullptr, nullptr).value();
        ASSERT_NE(hDecMsg, nullptr);
        ASSERT_NE(C32::InvokeCryptMsgUpdate(hDecMsg, msgBytes.data(), msgLen, TRUE).value(), 0);
        std::uint32_t outLen = 0U;
        ASSERT_NE(C32::InvokeCryptMsgGetParam(hDecMsg, kCmsgContentParam, 0U, nullptr, &outLen).value(), 0);
        std::vector<std::uint8_t> outPayload(outLen);
        ASSERT_NE(C32::InvokeCryptMsgGetParam(hDecMsg, kCmsgContentParam, 0U, outPayload.data(), &outLen).value(), 0);
        EXPECT_EQ(outLen, 8U);
        EXPECT_EQ(std::memcmp(outPayload.data(), msgData, 8U), 0);
        EXPECT_NE(C32::InvokeCryptMsgClose(hDecMsg).value(), 0);
    }
}
