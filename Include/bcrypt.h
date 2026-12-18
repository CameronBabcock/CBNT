/// @file bcrypt.h
/// @brief Verified C++23 declarations and resolvers for bcrypt.dll (CNG Cryptography Primitives).
/// @note Because `Include/` may precede Windows SDK `shared/` on consumer include paths,
///       this header transparently forwards to the official Windows SDK `<../shared/bcrypt.h>`
///       so `#include <bcrypt.h>` and `#include <wincrypt.h>` never lose SDK CNG declarations.

#if !defined(__cplusplus) || (defined(__WINCRYPT_H__) && !defined(CERT_FILE_HASH_USE_TYPE))
    #if !defined(__BCRYPT_H__)
        #if defined(__has_include)
            #if __has_include(<../shared/bcrypt.h>)
                #include <../shared/bcrypt.h>
            #endif
        #endif
    #endif
#elif !defined(CBNT_BCRYPT_CURATED_INCLUDED)
#define CBNT_BCRYPT_CURATED_INCLUDED 1

#include "CBNT/Common.h"

#if !defined(__BCRYPT_H__)
    #if defined(__has_include)
        #if __has_include(<../shared/bcrypt.h>)
            #include <../shared/bcrypt.h>
        #endif
    #endif
#endif

#include <cstdint>

namespace CbNt::BCrypt
{
    inline constexpr const wchar_t* ModuleName = L"bcrypt.dll";

    using AlgHandle = void*;
    using HashHandle = void*;

    inline constexpr const wchar_t* Sha256Algorithm = L"SHA256";
    inline constexpr const wchar_t* Sha512Algorithm = L"SHA512";
    inline constexpr const wchar_t* RngAlgorithm = L"RNG";
    inline constexpr const wchar_t* PropObjectLength = L"ObjectLength";
    inline constexpr const wchar_t* PropHashDigestLength = L"HashDigestLength";

    inline constexpr std::uint32_t UseSystemPreferredRngFlag = 0x00000002U;
    inline constexpr std::uint32_t AlgHandleHmacFlag = 0x00000008U;
    inline constexpr std::uint32_t HashOperationType = 0x00000002U;

    /// @brief ABI-exact mirror of BCRYPT_ALGORITHM_IDENTIFIER.
    struct AlgorithmIdentifier
    {
        wchar_t* name{ nullptr };
        std::uint32_t classId{ 0 };
        std::uint32_t flags{ 0 };
    };

#if CBNT_TARGET_64BIT
    static_assert(sizeof(AlgorithmIdentifier) == 16, "AlgorithmIdentifier x64 ABI size mismatch");
#else
    static_assert(sizeof(AlgorithmIdentifier) == 12, "AlgorithmIdentifier x86 ABI size mismatch");
#endif

    // --- Family: Provider & Properties ---
    using TFnBCryptOpenAlgorithmProvider = NtStatus(CBNT_WINAPI*)(
        AlgHandle* algorithm,
        const wchar_t* algId,
        const wchar_t* implementation,
        std::uint32_t flags);
    using TFnBCryptCloseAlgorithmProvider = NtStatus(CBNT_WINAPI*)(AlgHandle algorithm, std::uint32_t flags);
    using TFnBCryptGetProperty = NtStatus(CBNT_WINAPI*)(
        void* objectHandle,
        const wchar_t* propertyName,
        std::uint8_t* output,
        std::uint32_t outputSize,
        std::uint32_t* resultSize,
        std::uint32_t flags);
    using TFnBCryptEnumAlgorithms = NtStatus(CBNT_WINAPI*)(
        std::uint32_t algOperations,
        std::uint32_t* algCount,
        AlgorithmIdentifier** algList,
        std::uint32_t flags);
    using TFnBCryptFreeBuffer = void(CBNT_WINAPI*)(void* buffer);

    // --- Family: Hashing & KDF ---
    using TFnBCryptCreateHash = NtStatus(CBNT_WINAPI*)(
        AlgHandle algorithm,
        HashHandle* hash,
        std::uint8_t* hashObject,
        std::uint32_t hashObjectSize,
        std::uint8_t* secret,
        std::uint32_t secretSize,
        std::uint32_t flags);
    using TFnBCryptHashData = NtStatus(CBNT_WINAPI*)(
        HashHandle hash,
        std::uint8_t* input,
        std::uint32_t inputSize,
        std::uint32_t flags);
    using TFnBCryptFinishHash = NtStatus(CBNT_WINAPI*)(
        HashHandle hash,
        std::uint8_t* output,
        std::uint32_t outputSize,
        std::uint32_t flags);
    using TFnBCryptDestroyHash = NtStatus(CBNT_WINAPI*)(HashHandle hash);
    using TFnBCryptHash = NtStatus(CBNT_WINAPI*)(
        AlgHandle algorithm,
        std::uint8_t* secret,
        std::uint32_t secretSize,
        std::uint8_t* input,
        std::uint32_t inputSize,
        std::uint8_t* output,
        std::uint32_t outputSize);
    using TFnBCryptDeriveKeyPBKDF2 = NtStatus(CBNT_WINAPI*)(
        AlgHandle prf,
        std::uint8_t* password,
        std::uint32_t passwordSize,
        std::uint8_t* salt,
        std::uint32_t saltSize,
        std::uint64_t iterations,
        std::uint8_t* derivedKey,
        std::uint32_t derivedKeySize,
        std::uint32_t flags);

    // --- Family: Random Number Generation ---
    using TFnBCryptGenRandom = NtStatus(CBNT_WINAPI*)(
        AlgHandle algorithm,
        std::uint8_t* buffer,
        std::uint32_t bufferSize,
        std::uint32_t flags);

    // --- Family: Post-Quantum KEM (Build 26340+) ---
    using TFnBCryptEncapsulate = NtStatus(CBNT_WINAPI*)(
        void* keyHandle,
        std::uint8_t* secretKey,
        std::uint32_t secretKeySize,
        std::uint32_t* secretKeyResult,
        std::uint8_t* cipherText,
        std::uint32_t cipherTextSize,
        std::uint32_t* cipherTextResult,
        std::uint32_t flags);
    using TFnBCryptDecapsulate = NtStatus(CBNT_WINAPI*)(
        void* keyHandle,
        const std::uint8_t* cipherText,
        std::uint32_t cipherTextSize,
        std::uint8_t* secretKey,
        std::uint32_t secretKeySize,
        std::uint32_t* secretKeyResult,
        std::uint32_t flags);

    template <typename TFn>
    [[nodiscard]] std::expected<TFn, LoadError> Resolve(const char* exportName)
    {
        return ResolveExport<TFn>(ModuleName, exportName);
    }
} // namespace CbNt::BCrypt

#endif // !defined(CBNT_BCRYPT_CURATED_INCLUDED)
