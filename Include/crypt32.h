#pragma once

/// @file crypt32.h
/// @brief Verified C++23 declarations and resolvers for crypt32.dll (CryptoAPI, DPAPI, Base64/Hex, Certificates).

#include "CBNT/Common.h"

#include <cstdint>

namespace CbNt::Crypt32
{
    inline constexpr const wchar_t* ModuleName = L"crypt32.dll";

    using CertStoreHandle = void*;

    inline constexpr std::uint32_t CryptStringBase64 = 0x00000001U;
    inline constexpr std::uint32_t CryptStringNoCrLf = 0x40000000U;
    inline constexpr std::uint32_t CryptProtectUiForbidden = 0x00000001U;
    inline constexpr std::uintptr_t CertStoreProvMemory = 2U;

    /// @brief ABI-exact mirror of DATA_BLOB / CRYPTOAPI_BLOB.
    struct CryptoApiBlob
    {
        std::uint32_t cbData{ 0 };
        std::uint8_t* pbData{ nullptr };
    };

#if CBNT_TARGET_64BIT
    static_assert(sizeof(CryptoApiBlob) == 16, "CryptoApiBlob x64 ABI size mismatch");
#else
    static_assert(sizeof(CryptoApiBlob) == 8, "CryptoApiBlob x86 ABI size mismatch");
#endif

    // --- Family: Encoding & Formatting ---
    using TFnCryptBinaryToStringW = BOOL(CBNT_WINAPI*)(
        const std::uint8_t* binary,
        std::uint32_t cbBinary,
        std::uint32_t flags,
        wchar_t* outString,
        std::uint32_t* pcchString);
    using TFnCryptStringToBinaryW = BOOL(CBNT_WINAPI*)(
        const wchar_t* inString,
        std::uint32_t cchString,
        std::uint32_t flags,
        std::uint8_t* binary,
        std::uint32_t* pcbBinary,
        std::uint32_t* pdwSkip,
        std::uint32_t* pdwFlags);

    // --- Family: DPAPI Data Protection ---
    using TFnCryptProtectData = BOOL(CBNT_WINAPI*)(
        CryptoApiBlob* dataIn,
        const wchar_t* dataDescr,
        CryptoApiBlob* optionalEntropy,
        void* reserved,
        void* promptStruct,
        std::uint32_t flags,
        CryptoApiBlob* dataOut);
    using TFnCryptUnprotectData = BOOL(CBNT_WINAPI*)(
        CryptoApiBlob* dataIn,
        wchar_t** dataDescrOut,
        CryptoApiBlob* optionalEntropy,
        void* reserved,
        void* promptStruct,
        std::uint32_t flags,
        CryptoApiBlob* dataOut);

    // --- Family: Certificate Stores ---
    using TFnCertOpenStore = CertStoreHandle(CBNT_WINAPI*)(
        const char* storeProvider,
        std::uint32_t encodingType,
        std::uintptr_t cryptProv,
        std::uint32_t flags,
        const void* para);
    using TFnCertCloseStore = BOOL(CBNT_WINAPI*)(CertStoreHandle certStore, std::uint32_t flags);

    template <typename TFn>
    [[nodiscard]] std::expected<TFn, LoadError> Resolve(const char* exportName)
    {
        return ResolveExport<TFn>(ModuleName, exportName);
    }
} // namespace CbNt::Crypt32
