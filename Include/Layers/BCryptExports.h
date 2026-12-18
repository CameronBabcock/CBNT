#pragma once
// clang-format off

/// @file BCryptExports.h
/// @brief Complete Build 10.0.26340.10032 C++23 export catalog & oracle-verified dynamic resolvers for bcrypt.dll.
/// @note CNG cryptographic API router (above bcryptprimitives.dll + ntdll.dll).
///       Total exports: 60 | Typed wrappers: 60/60 (100.0%: 60 semantic + 0 guarded oracle slot-count) | SysWOW64 oracle-verified: 58 | Data: 0 | Untyped: 0 | Forwarded: 0 | Undocumented: 5 | Added in 26340: 2.

#include "LayerCommon.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

namespace CbNt::Layers::BCrypt
{
inline constexpr const wchar_t* ModuleName = L"bcrypt.dll";
inline constexpr std::string_view ModuleId = "bcrypt";
inline constexpr std::size_t kExportCount = 60U;
inline constexpr std::size_t kTypedWrapperCount = 60U;
inline constexpr std::size_t kSemanticTypedCount = 60U;
inline constexpr std::size_t kOracleSlotCount = 0U;
inline constexpr std::size_t kOracleVerifiedCount = 58U;
inline constexpr std::size_t kDataExportCount = 0U;
inline constexpr std::size_t kRetiredForwarderCount = 0U;
inline constexpr std::size_t kUntypedExportCount = 0U;
inline constexpr std::size_t kForwardedCount = 0U;
inline constexpr std::size_t kUndocumentedCount = 5U;
inline constexpr std::size_t kAddedIn26340Count = 2U;

inline constexpr std::array<ExportDescriptor, 60U> kExports{{
    ExportDescriptor{ "BCryptAddContextFunction", 1U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "Crypto", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BCryptAddContextFunctionProvider", 2U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Crypto", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "BCryptCloseAlgorithmProvider", 3U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "Crypto", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "BCryptConfigureContext", 4U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "Crypto", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "BCryptConfigureContextFunction", 5U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "Crypto", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BCryptCreateContext", 6U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "Crypto", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "BCryptCreateHash", 7U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "Crypto", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "BCryptCreateMultiHash", 8U, ExportKind::Function, DocStatus::Documented, 26100U, 8, true, "", "Crypto", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "BCryptDecapsulate", 9U, ExportKind::Function, DocStatus::Documented, 26340U, 7, true, "", "Crypto", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "BCryptDecrypt", 10U, ExportKind::Function, DocStatus::Documented, 26100U, 10, true, "", "Crypto", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "BCryptDeleteContext", 11U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "Crypto", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "BCryptDeriveKey", 12U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "Crypto", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "BCryptDeriveKeyCapi", 13U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "Crypto", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BCryptDeriveKeyPBKDF2", 14U, ExportKind::Function, DocStatus::Documented, 26100U, 9, true, "", "Crypto", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "BCryptDestroyHash", 15U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "Crypto", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "BCryptDestroyKey", 16U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "Crypto", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "BCryptDestroySecret", 17U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "Crypto", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "BCryptDuplicateHash", 18U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "Crypto", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BCryptDuplicateKey", 19U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "Crypto", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BCryptEncapsulate", 20U, ExportKind::Function, DocStatus::Documented, 26340U, 8, true, "", "Crypto", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "BCryptEncrypt", 21U, ExportKind::Function, DocStatus::Documented, 26100U, 10, true, "", "Crypto", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "BCryptEnumAlgorithms", 22U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "Crypto", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptEnumContextFunctionProviders", 23U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "Crypto", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "BCryptEnumContextFunctions", 24U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "Crypto", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "BCryptEnumContexts", 25U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "Crypto", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "BCryptEnumProviders", 26U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "Crypto", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptEnumRegisteredProviders", 27U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "Crypto", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "BCryptExportKey", 28U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "Crypto", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "BCryptFinalizeKeyPair", 29U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "Crypto", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "BCryptFinishHash", 30U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "Crypto", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptFreeBuffer", 31U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "Crypto", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "BCryptGenRandom", 32U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "Crypto", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptGenerateKeyPair", 33U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "Crypto", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptGenerateSymmetricKey", 34U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "Crypto", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "BCryptGetFipsAlgorithmMode", 35U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "Crypto", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "BCryptGetProperty", 36U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "Crypto", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "BCryptHash", 37U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "Crypto", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "BCryptHashData", 38U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "Crypto", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptImportKey", 39U, ExportKind::Function, DocStatus::Documented, 26100U, 9, true, "", "Crypto", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "BCryptImportKeyPair", 40U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "Crypto", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "BCryptKeyDerivation", 41U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "Crypto", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "BCryptOpenAlgorithmProvider", 42U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "Crypto", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptProcessMultiOperations", 43U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "Crypto", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BCryptQueryContextConfiguration", 44U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "Crypto", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "BCryptQueryContextFunctionConfiguration", 45U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "Crypto", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "BCryptQueryContextFunctionProperty", 46U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "Crypto", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "BCryptQueryProviderRegistration", 47U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "Crypto", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "BCryptRegisterConfigChangeNotify", 48U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "Crypto", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "BCryptRegisterProvider", 49U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Crypto", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "BCryptRemoveContextFunction", 50U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "Crypto", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptRemoveContextFunctionProvider", 51U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Crypto", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "BCryptResolveProviders", 52U, ExportKind::Function, DocStatus::Documented, 26100U, 8, true, "", "Crypto", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "BCryptSecretAgreement", 53U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "Crypto", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptSetAuditingInterface", 54U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Crypto", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "BCryptSetContextFunctionProperty", 55U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "Crypto", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "BCryptSetProperty", 56U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "Crypto", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BCryptSignHash", 57U, ExportKind::Function, DocStatus::Documented, 26100U, 8, true, "", "Crypto", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "BCryptUnregisterConfigChangeNotify", 58U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "Crypto", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "BCryptUnregisterProvider", 59U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Crypto", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "BCryptVerifySignature", 60U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "Crypto", AbiSource::SdkOracleVerified, 28, false },
}};

/// @brief Dynamic wrapper for `BCryptAddContextFunction` (ord=1 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnBCryptAddContextFunction = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, std::uint32_t dwPosition);
[[nodiscard]] inline std::expected<TFnBCryptAddContextFunction, LoadError> ResolveBCryptAddContextFunction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptAddContextFunction>(s_cache, ModuleName, "BCryptAddContextFunction");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptAddContextFunction(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, std::uint32_t dwPosition) noexcept
{
    const auto fn = ResolveBCryptAddContextFunction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, dwInterface, pszFunction, dwPosition);
}
/// @brief Dynamic wrapper for `BCryptAddContextFunctionProvider` (ord=2 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnBCryptAddContextFunctionProvider = std::int32_t(CBNT_WINAPI*)(std::int32_t value, const std::uint16_t* inputWords, std::int32_t value2, std::uint16_t* outputWords, std::uint16_t* outputWords2, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnBCryptAddContextFunctionProvider, LoadError> ResolveBCryptAddContextFunctionProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptAddContextFunctionProvider>(s_cache, ModuleName, "BCryptAddContextFunctionProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptAddContextFunctionProvider(std::int32_t value, const std::uint16_t* inputWords, std::int32_t value2, std::uint16_t* outputWords, std::uint16_t* outputWords2, std::uint32_t flags) noexcept
{
    const auto fn = ResolveBCryptAddContextFunctionProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, inputWords, value2, outputWords, outputWords2, flags);
}
/// @brief Dynamic wrapper for `BCryptCloseAlgorithmProvider` (ord=3 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnBCryptCloseAlgorithmProvider = std::int32_t(CBNT_WINAPI*)(void* hAlgorithm, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptCloseAlgorithmProvider, LoadError> ResolveBCryptCloseAlgorithmProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptCloseAlgorithmProvider>(s_cache, ModuleName, "BCryptCloseAlgorithmProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptCloseAlgorithmProvider(void* hAlgorithm, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptCloseAlgorithmProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAlgorithm, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptConfigureContext` (ord=4 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnBCryptConfigureContext = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, const void* pConfig);
[[nodiscard]] inline std::expected<TFnBCryptConfigureContext, LoadError> ResolveBCryptConfigureContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptConfigureContext>(s_cache, ModuleName, "BCryptConfigureContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptConfigureContext(std::uint32_t dwTable, const wchar_t* pszContext, const void* pConfig) noexcept
{
    const auto fn = ResolveBCryptConfigureContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, pConfig);
}
/// @brief Dynamic wrapper for `BCryptConfigureContextFunction` (ord=5 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnBCryptConfigureContextFunction = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const void* pConfig);
[[nodiscard]] inline std::expected<TFnBCryptConfigureContextFunction, LoadError> ResolveBCryptConfigureContextFunction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptConfigureContextFunction>(s_cache, ModuleName, "BCryptConfigureContextFunction");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptConfigureContextFunction(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const void* pConfig) noexcept
{
    const auto fn = ResolveBCryptConfigureContextFunction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, dwInterface, pszFunction, pConfig);
}
/// @brief Dynamic wrapper for `BCryptCreateContext` (ord=6 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnBCryptCreateContext = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, const void* pConfig);
[[nodiscard]] inline std::expected<TFnBCryptCreateContext, LoadError> ResolveBCryptCreateContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptCreateContext>(s_cache, ModuleName, "BCryptCreateContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptCreateContext(std::uint32_t dwTable, const wchar_t* pszContext, const void* pConfig) noexcept
{
    const auto fn = ResolveBCryptCreateContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, pConfig);
}
/// @brief Dynamic wrapper for `BCryptCreateHash` (ord=7 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnBCryptCreateHash = std::int32_t(CBNT_WINAPI*)(void* hAlgorithm, void** phHash, std::uint8_t* pbHashObject, std::uint32_t cbHashObject, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptCreateHash, LoadError> ResolveBCryptCreateHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptCreateHash>(s_cache, ModuleName, "BCryptCreateHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptCreateHash(void* hAlgorithm, void** phHash, std::uint8_t* pbHashObject, std::uint32_t cbHashObject, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptCreateHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAlgorithm, phHash, pbHashObject, cbHashObject, pbSecret, cbSecret, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptCreateMultiHash` (ord=8 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnBCryptCreateMultiHash = std::int32_t(CBNT_WINAPI*)(void* hAlgorithm, void** phHash, std::uint32_t nHashes, std::uint8_t* pbHashObject, std::uint32_t cbHashObject, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptCreateMultiHash, LoadError> ResolveBCryptCreateMultiHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptCreateMultiHash>(s_cache, ModuleName, "BCryptCreateMultiHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptCreateMultiHash(void* hAlgorithm, void** phHash, std::uint32_t nHashes, std::uint8_t* pbHashObject, std::uint32_t cbHashObject, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptCreateMultiHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAlgorithm, phHash, nHashes, pbHashObject, cbHashObject, pbSecret, cbSecret, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptDecapsulate` (ord=9 | minBuild=26340 | abi=sdk_header_no_wow).
using TFnBCryptDecapsulate = std::int32_t(CBNT_WINAPI*)(void* hKey, std::uint8_t* pbCipherText, std::uint32_t cbCipherText, std::uint8_t* pbSecretKey, std::uint32_t cbSecretKey, std::uint32_t* pcbSecretKey, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptDecapsulate, LoadError> ResolveBCryptDecapsulate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptDecapsulate>(s_cache, ModuleName, "BCryptDecapsulate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptDecapsulate(void* hKey, std::uint8_t* pbCipherText, std::uint32_t cbCipherText, std::uint8_t* pbSecretKey, std::uint32_t cbSecretKey, std::uint32_t* pcbSecretKey, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptDecapsulate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pbCipherText, cbCipherText, pbSecretKey, cbSecretKey, pcbSecretKey, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptDecrypt` (ord=10 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnBCryptDecrypt = std::int32_t(CBNT_WINAPI*)(void* hKey, std::uint8_t* pbInput, std::uint32_t cbInput, void* pPaddingInfo, std::uint8_t* pbIV, std::uint32_t cbIV, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptDecrypt, LoadError> ResolveBCryptDecrypt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptDecrypt>(s_cache, ModuleName, "BCryptDecrypt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptDecrypt(void* hKey, std::uint8_t* pbInput, std::uint32_t cbInput, void* pPaddingInfo, std::uint8_t* pbIV, std::uint32_t cbIV, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptDecrypt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pbInput, cbInput, pPaddingInfo, pbIV, cbIV, pbOutput, cbOutput, pcbResult, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptDeleteContext` (ord=11 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnBCryptDeleteContext = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext);
[[nodiscard]] inline std::expected<TFnBCryptDeleteContext, LoadError> ResolveBCryptDeleteContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptDeleteContext>(s_cache, ModuleName, "BCryptDeleteContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptDeleteContext(std::uint32_t dwTable, const wchar_t* pszContext) noexcept
{
    const auto fn = ResolveBCryptDeleteContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext);
}
/// @brief Dynamic wrapper for `BCryptDeriveKey` (ord=12 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnBCryptDeriveKey = std::int32_t(CBNT_WINAPI*)(void* hSharedSecret, const wchar_t* pwszKDF, void* pParameterList, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t* pcbResult, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptDeriveKey, LoadError> ResolveBCryptDeriveKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptDeriveKey>(s_cache, ModuleName, "BCryptDeriveKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptDeriveKey(void* hSharedSecret, const wchar_t* pwszKDF, void* pParameterList, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t* pcbResult, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptDeriveKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSharedSecret, pwszKDF, pParameterList, pbDerivedKey, cbDerivedKey, pcbResult, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptDeriveKeyCapi` (ord=13 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnBCryptDeriveKeyCapi = std::int32_t(CBNT_WINAPI*)(void* hHash, void* hTargetAlg, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptDeriveKeyCapi, LoadError> ResolveBCryptDeriveKeyCapi() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptDeriveKeyCapi>(s_cache, ModuleName, "BCryptDeriveKeyCapi");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptDeriveKeyCapi(void* hHash, void* hTargetAlg, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptDeriveKeyCapi();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash, hTargetAlg, pbDerivedKey, cbDerivedKey, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptDeriveKeyPBKDF2` (ord=14 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnBCryptDeriveKeyPBKDF2 = std::int32_t(CBNT_WINAPI*)(void* hPrf, std::uint8_t* pbPassword, std::uint32_t cbPassword, std::uint8_t* pbSalt, std::uint32_t cbSalt, std::uint64_t cIterations, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptDeriveKeyPBKDF2, LoadError> ResolveBCryptDeriveKeyPBKDF2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptDeriveKeyPBKDF2>(s_cache, ModuleName, "BCryptDeriveKeyPBKDF2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptDeriveKeyPBKDF2(void* hPrf, std::uint8_t* pbPassword, std::uint32_t cbPassword, std::uint8_t* pbSalt, std::uint32_t cbSalt, std::uint64_t cIterations, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptDeriveKeyPBKDF2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hPrf, pbPassword, cbPassword, pbSalt, cbSalt, cIterations, pbDerivedKey, cbDerivedKey, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptDestroyHash` (ord=15 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnBCryptDestroyHash = std::int32_t(CBNT_WINAPI*)(void* hHash);
[[nodiscard]] inline std::expected<TFnBCryptDestroyHash, LoadError> ResolveBCryptDestroyHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptDestroyHash>(s_cache, ModuleName, "BCryptDestroyHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptDestroyHash(void* hHash) noexcept
{
    const auto fn = ResolveBCryptDestroyHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash);
}
/// @brief Dynamic wrapper for `BCryptDestroyKey` (ord=16 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnBCryptDestroyKey = std::int32_t(CBNT_WINAPI*)(void* hKey);
[[nodiscard]] inline std::expected<TFnBCryptDestroyKey, LoadError> ResolveBCryptDestroyKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptDestroyKey>(s_cache, ModuleName, "BCryptDestroyKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptDestroyKey(void* hKey) noexcept
{
    const auto fn = ResolveBCryptDestroyKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey);
}
/// @brief Dynamic wrapper for `BCryptDestroySecret` (ord=17 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnBCryptDestroySecret = std::int32_t(CBNT_WINAPI*)(void* hSecret);
[[nodiscard]] inline std::expected<TFnBCryptDestroySecret, LoadError> ResolveBCryptDestroySecret() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptDestroySecret>(s_cache, ModuleName, "BCryptDestroySecret");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptDestroySecret(void* hSecret) noexcept
{
    const auto fn = ResolveBCryptDestroySecret();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSecret);
}
/// @brief Dynamic wrapper for `BCryptDuplicateHash` (ord=18 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnBCryptDuplicateHash = std::int32_t(CBNT_WINAPI*)(void* hHash, void** phNewHash, std::uint8_t* pbHashObject, std::uint32_t cbHashObject, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptDuplicateHash, LoadError> ResolveBCryptDuplicateHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptDuplicateHash>(s_cache, ModuleName, "BCryptDuplicateHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptDuplicateHash(void* hHash, void** phNewHash, std::uint8_t* pbHashObject, std::uint32_t cbHashObject, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptDuplicateHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash, phNewHash, pbHashObject, cbHashObject, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptDuplicateKey` (ord=19 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnBCryptDuplicateKey = std::int32_t(CBNT_WINAPI*)(void* hKey, void** phNewKey, std::uint8_t* pbKeyObject, std::uint32_t cbKeyObject, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptDuplicateKey, LoadError> ResolveBCryptDuplicateKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptDuplicateKey>(s_cache, ModuleName, "BCryptDuplicateKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptDuplicateKey(void* hKey, void** phNewKey, std::uint8_t* pbKeyObject, std::uint32_t cbKeyObject, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptDuplicateKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, phNewKey, pbKeyObject, cbKeyObject, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptEncapsulate` (ord=20 | minBuild=26340 | abi=sdk_header_no_wow).
using TFnBCryptEncapsulate = std::int32_t(CBNT_WINAPI*)(void* hKey, std::uint8_t* pbSecretKey, std::uint32_t cbSecretKey, std::uint32_t* pcbSecretKey, std::uint8_t* pbCipherText, std::uint32_t cbCipherText, std::uint32_t* pcbCipherText, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptEncapsulate, LoadError> ResolveBCryptEncapsulate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptEncapsulate>(s_cache, ModuleName, "BCryptEncapsulate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptEncapsulate(void* hKey, std::uint8_t* pbSecretKey, std::uint32_t cbSecretKey, std::uint32_t* pcbSecretKey, std::uint8_t* pbCipherText, std::uint32_t cbCipherText, std::uint32_t* pcbCipherText, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptEncapsulate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pbSecretKey, cbSecretKey, pcbSecretKey, pbCipherText, cbCipherText, pcbCipherText, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptEncrypt` (ord=21 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnBCryptEncrypt = std::int32_t(CBNT_WINAPI*)(void* hKey, std::uint8_t* pbInput, std::uint32_t cbInput, void* pPaddingInfo, std::uint8_t* pbIV, std::uint32_t cbIV, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptEncrypt, LoadError> ResolveBCryptEncrypt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptEncrypt>(s_cache, ModuleName, "BCryptEncrypt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptEncrypt(void* hKey, std::uint8_t* pbInput, std::uint32_t cbInput, void* pPaddingInfo, std::uint8_t* pbIV, std::uint32_t cbIV, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptEncrypt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pbInput, cbInput, pPaddingInfo, pbIV, cbIV, pbOutput, cbOutput, pcbResult, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptEnumAlgorithms` (ord=22 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnBCryptEnumAlgorithms = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwAlgOperations, std::uint32_t* pAlgCount, void** ppAlgList, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptEnumAlgorithms, LoadError> ResolveBCryptEnumAlgorithms() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptEnumAlgorithms>(s_cache, ModuleName, "BCryptEnumAlgorithms");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptEnumAlgorithms(std::uint32_t dwAlgOperations, std::uint32_t* pAlgCount, void** ppAlgList, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptEnumAlgorithms();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwAlgOperations, pAlgCount, ppAlgList, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptEnumContextFunctionProviders` (ord=23 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B).
using TFnBCryptEnumContextFunctionProviders = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, std::uint32_t* pcbBuffer, void** ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptEnumContextFunctionProviders, LoadError> ResolveBCryptEnumContextFunctionProviders() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptEnumContextFunctionProviders>(s_cache, ModuleName, "BCryptEnumContextFunctionProviders");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptEnumContextFunctionProviders(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, std::uint32_t* pcbBuffer, void** ppBuffer) noexcept
{
    const auto fn = ResolveBCryptEnumContextFunctionProviders();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, dwInterface, pszFunction, pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptEnumContextFunctions` (ord=24 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B).
using TFnBCryptEnumContextFunctions = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, std::uint32_t* pcbBuffer, void** ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptEnumContextFunctions, LoadError> ResolveBCryptEnumContextFunctions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptEnumContextFunctions>(s_cache, ModuleName, "BCryptEnumContextFunctions");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptEnumContextFunctions(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, std::uint32_t* pcbBuffer, void** ppBuffer) noexcept
{
    const auto fn = ResolveBCryptEnumContextFunctions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, dwInterface, pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptEnumContexts` (ord=25 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B).
using TFnBCryptEnumContexts = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, std::uint32_t* pcbBuffer, void** ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptEnumContexts, LoadError> ResolveBCryptEnumContexts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptEnumContexts>(s_cache, ModuleName, "BCryptEnumContexts");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptEnumContexts(std::uint32_t dwTable, std::uint32_t* pcbBuffer, void** ppBuffer) noexcept
{
    const auto fn = ResolveBCryptEnumContexts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptEnumProviders` (ord=26 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnBCryptEnumProviders = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszAlgId, std::uint32_t* pImplCount, void** ppImplList, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptEnumProviders, LoadError> ResolveBCryptEnumProviders() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptEnumProviders>(s_cache, ModuleName, "BCryptEnumProviders");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptEnumProviders(const wchar_t* pszAlgId, std::uint32_t* pImplCount, void** ppImplList, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptEnumProviders();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszAlgId, pImplCount, ppImplList, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptEnumRegisteredProviders` (ord=27 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnBCryptEnumRegisteredProviders = std::int32_t(CBNT_WINAPI*)(std::uint32_t* pcbBuffer, void** ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptEnumRegisteredProviders, LoadError> ResolveBCryptEnumRegisteredProviders() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptEnumRegisteredProviders>(s_cache, ModuleName, "BCryptEnumRegisteredProviders");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptEnumRegisteredProviders(std::uint32_t* pcbBuffer, void** ppBuffer) noexcept
{
    const auto fn = ResolveBCryptEnumRegisteredProviders();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptExportKey` (ord=28 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnBCryptExportKey = std::int32_t(CBNT_WINAPI*)(void* hKey, void* hExportKey, const wchar_t* pszBlobType, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptExportKey, LoadError> ResolveBCryptExportKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptExportKey>(s_cache, ModuleName, "BCryptExportKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptExportKey(void* hKey, void* hExportKey, const wchar_t* pszBlobType, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptExportKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, hExportKey, pszBlobType, pbOutput, cbOutput, pcbResult, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptFinalizeKeyPair` (ord=29 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnBCryptFinalizeKeyPair = std::int32_t(CBNT_WINAPI*)(void* hKey, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptFinalizeKeyPair, LoadError> ResolveBCryptFinalizeKeyPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptFinalizeKeyPair>(s_cache, ModuleName, "BCryptFinalizeKeyPair");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptFinalizeKeyPair(void* hKey, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptFinalizeKeyPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptFinishHash` (ord=30 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnBCryptFinishHash = std::int32_t(CBNT_WINAPI*)(void* hHash, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptFinishHash, LoadError> ResolveBCryptFinishHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptFinishHash>(s_cache, ModuleName, "BCryptFinishHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptFinishHash(void* hHash, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptFinishHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash, pbOutput, cbOutput, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptFreeBuffer` (ord=31 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnBCryptFreeBuffer = void(CBNT_WINAPI*)(void* pvBuffer);
[[nodiscard]] inline std::expected<TFnBCryptFreeBuffer, LoadError> ResolveBCryptFreeBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptFreeBuffer>(s_cache, ModuleName, "BCryptFreeBuffer");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBCryptFreeBuffer(void* pvBuffer) noexcept
{
    const auto fn = ResolveBCryptFreeBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pvBuffer);
    return {};
}
/// @brief Dynamic wrapper for `BCryptGenRandom` (ord=32 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnBCryptGenRandom = std::int32_t(CBNT_WINAPI*)(void* hAlgorithm, std::uint8_t* pbBuffer, std::uint32_t cbBuffer, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptGenRandom, LoadError> ResolveBCryptGenRandom() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptGenRandom>(s_cache, ModuleName, "BCryptGenRandom");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptGenRandom(void* hAlgorithm, std::uint8_t* pbBuffer, std::uint32_t cbBuffer, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptGenRandom();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAlgorithm, pbBuffer, cbBuffer, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptGenerateKeyPair` (ord=33 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnBCryptGenerateKeyPair = std::int32_t(CBNT_WINAPI*)(void* hAlgorithm, void** phKey, std::uint32_t dwLength, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptGenerateKeyPair, LoadError> ResolveBCryptGenerateKeyPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptGenerateKeyPair>(s_cache, ModuleName, "BCryptGenerateKeyPair");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptGenerateKeyPair(void* hAlgorithm, void** phKey, std::uint32_t dwLength, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptGenerateKeyPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAlgorithm, phKey, dwLength, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptGenerateSymmetricKey` (ord=34 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnBCryptGenerateSymmetricKey = std::int32_t(CBNT_WINAPI*)(void* hAlgorithm, void** phKey, std::uint8_t* pbKeyObject, std::uint32_t cbKeyObject, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptGenerateSymmetricKey, LoadError> ResolveBCryptGenerateSymmetricKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptGenerateSymmetricKey>(s_cache, ModuleName, "BCryptGenerateSymmetricKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptGenerateSymmetricKey(void* hAlgorithm, void** phKey, std::uint8_t* pbKeyObject, std::uint32_t cbKeyObject, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptGenerateSymmetricKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAlgorithm, phKey, pbKeyObject, cbKeyObject, pbSecret, cbSecret, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptGetFipsAlgorithmMode` (ord=35 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnBCryptGetFipsAlgorithmMode = std::int32_t(CBNT_WINAPI*)(std::uint8_t* pfEnabled);
[[nodiscard]] inline std::expected<TFnBCryptGetFipsAlgorithmMode, LoadError> ResolveBCryptGetFipsAlgorithmMode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptGetFipsAlgorithmMode>(s_cache, ModuleName, "BCryptGetFipsAlgorithmMode");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptGetFipsAlgorithmMode(std::uint8_t* pfEnabled) noexcept
{
    const auto fn = ResolveBCryptGetFipsAlgorithmMode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfEnabled);
}
/// @brief Dynamic wrapper for `BCryptGetProperty` (ord=36 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnBCryptGetProperty = std::int32_t(CBNT_WINAPI*)(void* hObject, const wchar_t* pszProperty, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptGetProperty, LoadError> ResolveBCryptGetProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptGetProperty>(s_cache, ModuleName, "BCryptGetProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptGetProperty(void* hObject, const wchar_t* pszProperty, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptGetProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hObject, pszProperty, pbOutput, cbOutput, pcbResult, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptHash` (ord=37 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnBCryptHash = std::int32_t(CBNT_WINAPI*)(void* hAlgorithm, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint8_t* pbOutput, std::uint32_t cbOutput);
[[nodiscard]] inline std::expected<TFnBCryptHash, LoadError> ResolveBCryptHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptHash>(s_cache, ModuleName, "BCryptHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptHash(void* hAlgorithm, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint8_t* pbOutput, std::uint32_t cbOutput) noexcept
{
    const auto fn = ResolveBCryptHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAlgorithm, pbSecret, cbSecret, pbInput, cbInput, pbOutput, cbOutput);
}
/// @brief Dynamic wrapper for `BCryptHashData` (ord=38 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnBCryptHashData = std::int32_t(CBNT_WINAPI*)(void* hHash, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptHashData, LoadError> ResolveBCryptHashData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptHashData>(s_cache, ModuleName, "BCryptHashData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptHashData(void* hHash, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptHashData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash, pbInput, cbInput, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptImportKey` (ord=39 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnBCryptImportKey = std::int32_t(CBNT_WINAPI*)(void* hAlgorithm, void* hImportKey, const wchar_t* pszBlobType, void** phKey, std::uint8_t* pbKeyObject, std::uint32_t cbKeyObject, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptImportKey, LoadError> ResolveBCryptImportKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptImportKey>(s_cache, ModuleName, "BCryptImportKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptImportKey(void* hAlgorithm, void* hImportKey, const wchar_t* pszBlobType, void** phKey, std::uint8_t* pbKeyObject, std::uint32_t cbKeyObject, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptImportKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAlgorithm, hImportKey, pszBlobType, phKey, pbKeyObject, cbKeyObject, pbInput, cbInput, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptImportKeyPair` (ord=40 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnBCryptImportKeyPair = std::int32_t(CBNT_WINAPI*)(void* hAlgorithm, void* hImportKey, const wchar_t* pszBlobType, void** phKey, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptImportKeyPair, LoadError> ResolveBCryptImportKeyPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptImportKeyPair>(s_cache, ModuleName, "BCryptImportKeyPair");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptImportKeyPair(void* hAlgorithm, void* hImportKey, const wchar_t* pszBlobType, void** phKey, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptImportKeyPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAlgorithm, hImportKey, pszBlobType, phKey, pbInput, cbInput, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptKeyDerivation` (ord=41 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnBCryptKeyDerivation = std::int32_t(CBNT_WINAPI*)(void* hKey, void* pParameterList, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t* pcbResult, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptKeyDerivation, LoadError> ResolveBCryptKeyDerivation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptKeyDerivation>(s_cache, ModuleName, "BCryptKeyDerivation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptKeyDerivation(void* hKey, void* pParameterList, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t* pcbResult, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptKeyDerivation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pParameterList, pbDerivedKey, cbDerivedKey, pcbResult, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptOpenAlgorithmProvider` (ord=42 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnBCryptOpenAlgorithmProvider = std::int32_t(CBNT_WINAPI*)(void** phAlgorithm, const wchar_t* pszAlgId, const wchar_t* pszImplementation, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptOpenAlgorithmProvider, LoadError> ResolveBCryptOpenAlgorithmProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptOpenAlgorithmProvider>(s_cache, ModuleName, "BCryptOpenAlgorithmProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptOpenAlgorithmProvider(void** phAlgorithm, const wchar_t* pszAlgId, const wchar_t* pszImplementation, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptOpenAlgorithmProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(phAlgorithm, pszAlgId, pszImplementation, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptProcessMultiOperations` (ord=43 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnBCryptProcessMultiOperations = std::int32_t(CBNT_WINAPI*)(void* hObject, std::uint32_t operationType, void* pOperations, std::uint32_t cbOperations, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptProcessMultiOperations, LoadError> ResolveBCryptProcessMultiOperations() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptProcessMultiOperations>(s_cache, ModuleName, "BCryptProcessMultiOperations");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptProcessMultiOperations(void* hObject, std::uint32_t operationType, void* pOperations, std::uint32_t cbOperations, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptProcessMultiOperations();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hObject, operationType, pOperations, cbOperations, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptQueryContextConfiguration` (ord=44 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B).
using TFnBCryptQueryContextConfiguration = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t* pcbBuffer, void** ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptQueryContextConfiguration, LoadError> ResolveBCryptQueryContextConfiguration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptQueryContextConfiguration>(s_cache, ModuleName, "BCryptQueryContextConfiguration");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptQueryContextConfiguration(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t* pcbBuffer, void** ppBuffer) noexcept
{
    const auto fn = ResolveBCryptQueryContextConfiguration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptQueryContextFunctionConfiguration` (ord=45 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B).
using TFnBCryptQueryContextFunctionConfiguration = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, std::uint32_t* pcbBuffer, void** ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptQueryContextFunctionConfiguration, LoadError> ResolveBCryptQueryContextFunctionConfiguration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptQueryContextFunctionConfiguration>(s_cache, ModuleName, "BCryptQueryContextFunctionConfiguration");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptQueryContextFunctionConfiguration(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, std::uint32_t* pcbBuffer, void** ppBuffer) noexcept
{
    const auto fn = ResolveBCryptQueryContextFunctionConfiguration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, dwInterface, pszFunction, pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptQueryContextFunctionProperty` (ord=46 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnBCryptQueryContextFunctionProperty = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const wchar_t* pszProperty, std::uint32_t* pcbValue, std::uint8_t** ppbValue);
[[nodiscard]] inline std::expected<TFnBCryptQueryContextFunctionProperty, LoadError> ResolveBCryptQueryContextFunctionProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptQueryContextFunctionProperty>(s_cache, ModuleName, "BCryptQueryContextFunctionProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptQueryContextFunctionProperty(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const wchar_t* pszProperty, std::uint32_t* pcbValue, std::uint8_t** ppbValue) noexcept
{
    const auto fn = ResolveBCryptQueryContextFunctionProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, dwInterface, pszFunction, pszProperty, pcbValue, ppbValue);
}
/// @brief Dynamic wrapper for `BCryptQueryProviderRegistration` (ord=47 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnBCryptQueryProviderRegistration = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszProvider, std::uint32_t dwMode, std::uint32_t dwInterface, std::uint32_t* pcbBuffer, void** ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptQueryProviderRegistration, LoadError> ResolveBCryptQueryProviderRegistration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptQueryProviderRegistration>(s_cache, ModuleName, "BCryptQueryProviderRegistration");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptQueryProviderRegistration(const wchar_t* pszProvider, std::uint32_t dwMode, std::uint32_t dwInterface, std::uint32_t* pcbBuffer, void** ppBuffer) noexcept
{
    const auto fn = ResolveBCryptQueryProviderRegistration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszProvider, dwMode, dwInterface, pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptRegisterConfigChangeNotify` (ord=48 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnBCryptRegisterConfigChangeNotify = std::int32_t(CBNT_WINAPI*)(HANDLE* pEvent);
[[nodiscard]] inline std::expected<TFnBCryptRegisterConfigChangeNotify, LoadError> ResolveBCryptRegisterConfigChangeNotify() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptRegisterConfigChangeNotify>(s_cache, ModuleName, "BCryptRegisterConfigChangeNotify");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptRegisterConfigChangeNotify(HANDLE* pEvent) noexcept
{
    const auto fn = ResolveBCryptRegisterConfigChangeNotify();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pEvent);
}
/// @brief Dynamic wrapper for `BCryptRegisterProvider` (ord=49 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnBCryptRegisterProvider = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, std::int32_t value, void* context);
[[nodiscard]] inline std::expected<TFnBCryptRegisterProvider, LoadError> ResolveBCryptRegisterProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptRegisterProvider>(s_cache, ModuleName, "BCryptRegisterProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptRegisterProvider(const std::uint16_t* inputWords, std::int32_t value, void* context) noexcept
{
    const auto fn = ResolveBCryptRegisterProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, value, context);
}
/// @brief Dynamic wrapper for `BCryptRemoveContextFunction` (ord=50 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnBCryptRemoveContextFunction = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction);
[[nodiscard]] inline std::expected<TFnBCryptRemoveContextFunction, LoadError> ResolveBCryptRemoveContextFunction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptRemoveContextFunction>(s_cache, ModuleName, "BCryptRemoveContextFunction");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptRemoveContextFunction(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction) noexcept
{
    const auto fn = ResolveBCryptRemoveContextFunction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, dwInterface, pszFunction);
}
/// @brief Dynamic wrapper for `BCryptRemoveContextFunctionProvider` (ord=51 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnBCryptRemoveContextFunctionProvider = std::int32_t(CBNT_WINAPI*)(std::int32_t value, const std::uint16_t* inputWords, std::int32_t value2, std::uint16_t* outputWords, std::uint16_t* outputWords2);
[[nodiscard]] inline std::expected<TFnBCryptRemoveContextFunctionProvider, LoadError> ResolveBCryptRemoveContextFunctionProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptRemoveContextFunctionProvider>(s_cache, ModuleName, "BCryptRemoveContextFunctionProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptRemoveContextFunctionProvider(std::int32_t value, const std::uint16_t* inputWords, std::int32_t value2, std::uint16_t* outputWords, std::uint16_t* outputWords2) noexcept
{
    const auto fn = ResolveBCryptRemoveContextFunctionProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, inputWords, value2, outputWords, outputWords2);
}
/// @brief Dynamic wrapper for `BCryptResolveProviders` (ord=52 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnBCryptResolveProviders = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const wchar_t* pszProvider, std::uint32_t dwMode, std::uint32_t dwFlags, std::uint32_t* pcbBuffer, void** ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptResolveProviders, LoadError> ResolveBCryptResolveProviders() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptResolveProviders>(s_cache, ModuleName, "BCryptResolveProviders");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptResolveProviders(const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const wchar_t* pszProvider, std::uint32_t dwMode, std::uint32_t dwFlags, std::uint32_t* pcbBuffer, void** ppBuffer) noexcept
{
    const auto fn = ResolveBCryptResolveProviders();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszContext, dwInterface, pszFunction, pszProvider, dwMode, dwFlags, pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptSecretAgreement` (ord=53 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnBCryptSecretAgreement = std::int32_t(CBNT_WINAPI*)(void* hPrivKey, void* hPubKey, void** phAgreedSecret, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptSecretAgreement, LoadError> ResolveBCryptSecretAgreement() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptSecretAgreement>(s_cache, ModuleName, "BCryptSecretAgreement");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptSecretAgreement(void* hPrivKey, void* hPubKey, void** phAgreedSecret, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptSecretAgreement();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hPrivKey, hPubKey, phAgreedSecret, dwFlags);
}
/// @brief Internal CNG auditing interface registration + SysWOW64 ret 4 (4B stdcall). (ord=54 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnBCryptSetAuditingInterface = std::int32_t(CBNT_WINAPI*)(const void* auditingInterface);
[[nodiscard]] inline std::expected<TFnBCryptSetAuditingInterface, LoadError> ResolveBCryptSetAuditingInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptSetAuditingInterface>(s_cache, ModuleName, "BCryptSetAuditingInterface");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptSetAuditingInterface(const void* auditingInterface) noexcept
{
    const auto fn = ResolveBCryptSetAuditingInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(auditingInterface);
}
/// @brief Dynamic wrapper for `BCryptSetContextFunctionProperty` (ord=55 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnBCryptSetContextFunctionProperty = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const wchar_t* pszProperty, std::uint32_t cbValue, std::uint8_t* pbValue);
[[nodiscard]] inline std::expected<TFnBCryptSetContextFunctionProperty, LoadError> ResolveBCryptSetContextFunctionProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptSetContextFunctionProperty>(s_cache, ModuleName, "BCryptSetContextFunctionProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptSetContextFunctionProperty(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const wchar_t* pszProperty, std::uint32_t cbValue, std::uint8_t* pbValue) noexcept
{
    const auto fn = ResolveBCryptSetContextFunctionProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, dwInterface, pszFunction, pszProperty, cbValue, pbValue);
}
/// @brief Dynamic wrapper for `BCryptSetProperty` (ord=56 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnBCryptSetProperty = std::int32_t(CBNT_WINAPI*)(void* hObject, const wchar_t* pszProperty, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptSetProperty, LoadError> ResolveBCryptSetProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptSetProperty>(s_cache, ModuleName, "BCryptSetProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptSetProperty(void* hObject, const wchar_t* pszProperty, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptSetProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hObject, pszProperty, pbInput, cbInput, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptSignHash` (ord=57 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnBCryptSignHash = std::int32_t(CBNT_WINAPI*)(void* hKey, void* pPaddingInfo, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptSignHash, LoadError> ResolveBCryptSignHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptSignHash>(s_cache, ModuleName, "BCryptSignHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptSignHash(void* hKey, void* pPaddingInfo, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptSignHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pPaddingInfo, pbInput, cbInput, pbOutput, cbOutput, pcbResult, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptUnregisterConfigChangeNotify` (ord=58 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnBCryptUnregisterConfigChangeNotify = std::int32_t(CBNT_WINAPI*)(void* pEvent);
[[nodiscard]] inline std::expected<TFnBCryptUnregisterConfigChangeNotify, LoadError> ResolveBCryptUnregisterConfigChangeNotify() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptUnregisterConfigChangeNotify>(s_cache, ModuleName, "BCryptUnregisterConfigChangeNotify");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptUnregisterConfigChangeNotify(void* pEvent) noexcept
{
    const auto fn = ResolveBCryptUnregisterConfigChangeNotify();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pEvent);
}
/// @brief Dynamic wrapper for `BCryptUnregisterProvider` (ord=59 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnBCryptUnregisterProvider = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnBCryptUnregisterProvider, LoadError> ResolveBCryptUnregisterProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptUnregisterProvider>(s_cache, ModuleName, "BCryptUnregisterProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptUnregisterProvider(const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveBCryptUnregisterProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords);
}
/// @brief Dynamic wrapper for `BCryptVerifySignature` (ord=60 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnBCryptVerifySignature = std::int32_t(CBNT_WINAPI*)(void* hKey, void* pPaddingInfo, std::uint8_t* pbHash, std::uint32_t cbHash, std::uint8_t* pbSignature, std::uint32_t cbSignature, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptVerifySignature, LoadError> ResolveBCryptVerifySignature() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptVerifySignature>(s_cache, ModuleName, "BCryptVerifySignature");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptVerifySignature(void* hKey, void* pPaddingInfo, std::uint8_t* pbHash, std::uint32_t cbHash, std::uint8_t* pbSignature, std::uint32_t cbSignature, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptVerifySignature();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pPaddingInfo, pbHash, cbHash, pbSignature, cbSignature, dwFlags);
}
} // namespace CbNt::Layers::BCrypt
// clang-format on
