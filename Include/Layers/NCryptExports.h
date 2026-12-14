#pragma once
// clang-format off

/// @file NCryptExports.h
/// @brief Complete Build 10.0.26340.10032 C++23 export catalog & oracle-verified dynamic resolvers for ncrypt.dll.
/// @note CNG key storage & cryptographic provider router.
///       Total exports: 162 | Typed wrappers: 162/162 (100.0%: 162 semantic + 0 guarded oracle slot-count) | SysWOW64 oracle-verified: 158 | Data: 0 | Untyped: 0 | Forwarded: 60 | Undocumented: 121 | Added in 26340: 6.

#include "LayerCommon.h"

// The standalone SDK also ships a C++ header named bcrypt.h. Load it
// outside wincrypt.h's C linkage block if it precedes the Windows SDK.
#include <bcrypt.h>
#if !defined(__BCRYPT_H__)
#include <../shared/bcrypt.h>
#endif
#include <wincrypt.h>
#include <ncrypt.h>
#include <ncryptprotect.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

namespace CbNt::Layers::NCrypt
{
// Sslprovider.h names these objects. No layout is assumed here.
struct NCRYPT_SSL_CIPHER_SUITE;
struct NCRYPT_SSL_CIPHER_LENGTHS;

inline constexpr const wchar_t* ModuleName = L"ncrypt.dll";
inline constexpr std::string_view ModuleId = "ncrypt";
inline constexpr std::size_t kExportCount = 162U;
inline constexpr std::size_t kTypedWrapperCount = 162U;
inline constexpr std::size_t kSemanticTypedCount = 162U;
inline constexpr std::size_t kOracleSlotCount = 0U;
inline constexpr std::size_t kOracleVerifiedCount = 158U;
inline constexpr std::size_t kDataExportCount = 0U;
inline constexpr std::size_t kRetiredForwarderCount = 0U;
inline constexpr std::size_t kUntypedExportCount = 0U;
inline constexpr std::size_t kForwardedCount = 60U;
inline constexpr std::size_t kUndocumentedCount = 121U;
inline constexpr std::size_t kAddedIn26340Count = 6U;

inline constexpr std::array<ExportDescriptor, 162U> kExports{{
    ExportDescriptor{ "BCryptAddContextFunction", 1U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "BCRYPT.BCryptAddContextFunction", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BCryptAddContextFunctionProvider", 2U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 6, true, "BCRYPT.BCryptAddContextFunctionProvider", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "BCryptCloseAlgorithmProvider", 3U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "BCRYPT.BCryptCloseAlgorithmProvider", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "BCryptConfigureContext", 4U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "BCRYPT.BCryptConfigureContext", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "BCryptConfigureContextFunction", 5U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "BCRYPT.BCryptConfigureContextFunction", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BCryptCreateContext", 6U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "BCRYPT.BCryptCreateContext", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "BCryptCreateHash", 7U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 7, true, "BCRYPT.BCryptCreateHash", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "BCryptCreateMultiHash", 8U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 8, true, "BCRYPT.BCryptCreateMultiHash", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "BCryptDecapsulate", 9U, ExportKind::Forwarded, DocStatus::Undocumented, 26340U, 7, true, "BCRYPT.BCryptDecapsulate", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "BCryptDecrypt", 10U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 10, true, "BCRYPT.BCryptDecrypt", "General", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "BCryptDeleteContext", 11U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "BCRYPT.BCryptDeleteContext", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "BCryptDeriveKey", 12U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 7, true, "BCRYPT.BCryptDeriveKey", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "BCryptDeriveKeyCapi", 13U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "BCRYPT.BCryptDeriveKeyCapi", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BCryptDeriveKeyPBKDF2", 14U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 9, true, "BCRYPT.BCryptDeriveKeyPBKDF2", "General", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "BCryptDestroyHash", 15U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "BCRYPT.BCryptDestroyHash", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "BCryptDestroyKey", 16U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "BCRYPT.BCryptDestroyKey", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "BCryptDestroySecret", 17U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "BCRYPT.BCryptDestroySecret", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "BCryptDuplicateHash", 18U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "BCRYPT.BCryptDuplicateHash", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BCryptDuplicateKey", 19U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "BCRYPT.BCryptDuplicateKey", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BCryptEncapsulate", 20U, ExportKind::Forwarded, DocStatus::Undocumented, 26340U, 8, true, "BCRYPT.BCryptEncapsulate", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "BCryptEncrypt", 21U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 10, true, "BCRYPT.BCryptEncrypt", "General", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "BCryptEnumAlgorithms", 22U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "BCRYPT.BCryptEnumAlgorithms", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptEnumContextFunctionProviders", 23U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 6, true, "BCRYPT.BCryptEnumContextFunctionProviders", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "BCryptEnumContextFunctions", 24U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "BCRYPT.BCryptEnumContextFunctions", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "BCryptEnumContexts", 25U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "BCRYPT.BCryptEnumContexts", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "BCryptEnumProviders", 26U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "BCRYPT.BCryptEnumProviders", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptEnumRegisteredProviders", 27U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "BCRYPT.BCryptEnumRegisteredProviders", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "BCryptExportKey", 28U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 7, true, "BCRYPT.BCryptExportKey", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "BCryptFinalizeKeyPair", 29U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "BCRYPT.BCryptFinalizeKeyPair", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "BCryptFinishHash", 30U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "BCRYPT.BCryptFinishHash", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptFreeBuffer", 31U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "BCRYPT.BCryptFreeBuffer", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "BCryptGenRandom", 32U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "BCRYPT.BCryptGenRandom", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptGenerateKeyPair", 33U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "BCRYPT.BCryptGenerateKeyPair", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptGenerateSymmetricKey", 34U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 7, true, "BCRYPT.BCryptGenerateSymmetricKey", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "BCryptGetFipsAlgorithmMode", 35U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "BCRYPT.BCryptGetFipsAlgorithmMode", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "BCryptGetProperty", 36U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 6, true, "BCRYPT.BCryptGetProperty", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "BCryptHash", 37U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 7, true, "BCRYPT.BCryptHash", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "BCryptHashData", 38U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "BCRYPT.BCryptHashData", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptImportKey", 39U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 9, true, "BCRYPT.BCryptImportKey", "General", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "BCryptImportKeyPair", 40U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 7, true, "BCRYPT.BCryptImportKeyPair", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "BCryptKeyDerivation", 41U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 6, true, "BCRYPT.BCryptKeyDerivation", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "BCryptOpenAlgorithmProvider", 42U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "BCRYPT.BCryptOpenAlgorithmProvider", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptProcessMultiOperations", 43U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "BCRYPT.BCryptProcessMultiOperations", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BCryptQueryContextConfiguration", 44U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "BCRYPT.BCryptQueryContextConfiguration", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "BCryptQueryContextFunctionConfiguration", 45U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 6, true, "BCRYPT.BCryptQueryContextFunctionConfiguration", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "BCryptQueryContextFunctionProperty", 46U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 7, true, "BCRYPT.BCryptQueryContextFunctionProperty", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "BCryptQueryProviderRegistration", 47U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "BCRYPT.BCryptQueryProviderRegistration", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "BCryptRegisterConfigChangeNotify", 48U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "BCRYPT.BCryptRegisterConfigChangeNotify", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "BCryptRegisterProvider", 49U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "BCRYPT.BCryptRegisterProvider", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "BCryptRemoveContextFunction", 50U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "BCRYPT.BCryptRemoveContextFunction", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptRemoveContextFunctionProvider", 51U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "BCRYPT.BCryptRemoveContextFunctionProvider", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "BCryptResolveProviders", 52U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 8, true, "BCRYPT.BCryptResolveProviders", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "BCryptSecretAgreement", 53U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "BCRYPT.BCryptSecretAgreement", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "BCryptSetAuditingInterface", 54U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "BCRYPT.BCryptSetAuditingInterface", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "BCryptSetContextFunctionProperty", 55U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 7, true, "BCRYPT.BCryptSetContextFunctionProperty", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "BCryptSetProperty", 56U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "BCRYPT.BCryptSetProperty", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BCryptSignHash", 57U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 8, true, "BCRYPT.BCryptSignHash", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "BCryptUnregisterConfigChangeNotify", 58U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "BCRYPT.BCryptUnregisterConfigChangeNotify", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "BCryptUnregisterProvider", 59U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "BCRYPT.BCryptUnregisterProvider", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "BCryptVerifySignature", 60U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 7, true, "BCRYPT.BCryptVerifySignature", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "GetIsolationServerInterface", 61U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "GetKeyStorageInterface", 62U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "GetSChannelInterface", 63U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "NCryptCloseKeyProtector", 64U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "NCryptCloseProtectionDescriptor", 65U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NCryptCreateClaim", 66U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "NCryptCreatePersistedKey", 67U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "NCryptCreateProtectionDescriptor", 68U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NCryptDecapsulate", 69U, ExportKind::Function, DocStatus::Undocumented, 26340U, 7, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "NCryptDecrypt", 70U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "NCryptDeleteKey", 71U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NCryptDeriveKey", 72U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "NCryptDuplicateKeyProtectorHandle", 73U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NCryptEncapsulate", 74U, ExportKind::Function, DocStatus::Undocumented, 26340U, 8, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "NCryptEncrypt", 75U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "NCryptEnumAlgorithms", 76U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "NCryptEnumKeys", 77U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "NCryptEnumStorageProviders", 78U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NCryptExportKey", 79U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "NCryptFinalizeKey", 80U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NCryptFreeBuffer", 81U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NCryptFreeObject", 82U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NCryptGetProperty", 83U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "NCryptGetProtectionDescriptorInfo", 84U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "NCryptImportKey", 85U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "NCryptIsAlgSupported", 86U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NCryptIsKeyHandle", 87U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NCryptKeyDerivation", 88U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "NCryptNotifyChangeKey", 89U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NCryptOpenKey", 90U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "NCryptOpenKeyProtector", 91U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NCryptOpenStorageProvider", 92U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NCryptProtectKey", 93U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "NCryptProtectSecret", 94U, ExportKind::Function, DocStatus::Documented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "NCryptQueryProtectionDescriptorName", 95U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "NCryptRegisterProtectionDescriptorName", 96U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NCryptSecretAgreement", 97U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NCryptSetAuditingInterface", 98U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "NCryptSetProperty", 99U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "NCryptSignHash", 100U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "NCryptStreamClose", 101U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NCryptStreamOpenToProtect", 102U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "NCryptStreamOpenToUnprotect", 103U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NCryptStreamOpenToUnprotectEx", 104U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NCryptStreamUpdate", 105U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "NCryptTranslateHandle", 106U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "NCryptUnprotectKey", 107U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "NCryptUnprotectSecret", 108U, ExportKind::Function, DocStatus::Documented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "NCryptVerifyClaim", 109U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "NCryptVerifySignature", 110U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SslChangeNotify", 111U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "SslCombineKeys", 112U, ExportKind::Function, DocStatus::Undocumented, 26340U, 6, true, "", "General", AbiSource::DecompOracleVerified, -1, false },
    ExportDescriptor{ "SslComputeClientAuthHash", 113U, ExportKind::Function, DocStatus::Documented, 26100U, 8, true, "", "General", AbiSource::ManualOracleVerified, 32, false },
    ExportDescriptor{ "SslComputeEapKeyBlock", 114U, ExportKind::Function, DocStatus::Documented, 26100U, 8, true, "", "General", AbiSource::ManualOracleVerified, 32, false },
    ExportDescriptor{ "SslComputeFinishedHash", 115U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "SslComputeSessionHash", 116U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "SslCreateClientAuthHash", 117U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SslCreateEphemeralKey", 118U, ExportKind::Function, DocStatus::Documented, 26100U, 9, true, "", "General", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "SslCreateHandshakeHash", 119U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SslDecrementProviderReferenceCount", 120U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "SslDecryptPacket", 121U, ExportKind::Function, DocStatus::Documented, 26100U, 9, true, "", "General", AbiSource::ManualOracleVerified, 40, false },
    ExportDescriptor{ "SslDeriveSessionTicketKey", 122U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "SslDuplicateTranscriptHash", 123U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "SslEncryptPacket", 124U, ExportKind::Function, DocStatus::Documented, 26100U, 10, true, "", "General", AbiSource::ManualOracleVerified, 44, false },
    ExportDescriptor{ "SslEnumCipherSuites", 125U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SslEnumCipherSuitesEx", 126U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SslEnumEccCurves", 127U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "SslEnumGroups", 128U, ExportKind::Function, DocStatus::Undocumented, 26340U, 4, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "SslEnumProtocolProviders", 129U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SslExpandBinderKey", 130U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SslExpandExporterMasterKey", 131U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SslExpandNextGenTrafficKey", 132U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SslExpandPreSharedKey", 133U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "SslExpandResumptionMasterKey", 134U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SslExpandTrafficKeys", 135U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "SslExpandWriteKey", 136U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SslExportKey", 137U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "SslExportKeyingMaterial", 138U, ExportKind::Function, DocStatus::Documented, 26100U, 10, true, "", "General", AbiSource::ManualOracleVerified, 40, false },
    ExportDescriptor{ "SslExtractEarlyKey", 139U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "SslExtractHandshakeKey", 140U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "SslExtractMasterKey", 141U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SslFreeBuffer", 142U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SslFreeObject", 143U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SslGenerateMasterKey", 144U, ExportKind::Function, DocStatus::Documented, 26100U, 11, true, "", "General", AbiSource::CrossDllOracleVerified, 44, false },
    ExportDescriptor{ "SslGeneratePreMasterKey", 145U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "General", AbiSource::CrossDllOracleVerified, 40, false },
    ExportDescriptor{ "SslGenerateSessionKeys", 146U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SslGetCipherSuitePRFHashAlgorithm", 147U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "SslGetKeyProperty", 148U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "SslGetProviderProperty", 149U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SslGetSessionTicketProtectionHeaderSize", 150U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "SslHashHandshake", 151U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "SslImportKey", 152U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SslImportMasterKey", 153U, ExportKind::Function, DocStatus::Documented, 26100U, 9, true, "", "General", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "SslIncrementProviderReferenceCount", 154U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SslLookupCipherLengths", 155U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "SslLookupCipherSuiteInfo", 156U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SslOpenPrivateKey", 157U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SslOpenProvider", 158U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SslProtectSessionTicket", 159U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "SslSignHash", 160U, ExportKind::Function, DocStatus::Documented, 26100U, 8, true, "", "General", AbiSource::ManualOracleVerified, 32, false },
    ExportDescriptor{ "SslUnprotectSessionTicket", 161U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "SslVerifySignature", 162U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
}};

/// @brief Dynamic wrapper for `BCryptAddContextFunction` (ord=1 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=BCRYPT.BCryptAddContextFunction).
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
/// @brief Dynamic wrapper for `BCryptAddContextFunctionProvider` (ord=2 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B | fwd=BCRYPT.BCryptAddContextFunctionProvider).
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
/// @brief Dynamic wrapper for `BCryptCloseAlgorithmProvider` (ord=3 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=BCRYPT.BCryptCloseAlgorithmProvider).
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
/// @brief Dynamic wrapper for `BCryptConfigureContext` (ord=4 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=BCRYPT.BCryptConfigureContext).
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
/// @brief Dynamic wrapper for `BCryptConfigureContextFunction` (ord=5 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=BCRYPT.BCryptConfigureContextFunction).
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
/// @brief Dynamic wrapper for `BCryptCreateContext` (ord=6 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=BCRYPT.BCryptCreateContext).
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
/// @brief Dynamic wrapper for `BCryptCreateHash` (ord=7 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B | fwd=BCRYPT.BCryptCreateHash).
using TFnBCryptCreateHash = std::int32_t(CBNT_WINAPI*)(void* hAlgorithm, void* phHash, std::uint8_t* pbHashObject, std::uint32_t cbHashObject, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptCreateHash, LoadError> ResolveBCryptCreateHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptCreateHash>(s_cache, ModuleName, "BCryptCreateHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptCreateHash(void* hAlgorithm, void* phHash, std::uint8_t* pbHashObject, std::uint32_t cbHashObject, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptCreateHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAlgorithm, phHash, pbHashObject, cbHashObject, pbSecret, cbSecret, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptCreateMultiHash` (ord=8 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B | fwd=BCRYPT.BCryptCreateMultiHash).
using TFnBCryptCreateMultiHash = std::int32_t(CBNT_WINAPI*)(void* hAlgorithm, void* phHash, std::uint32_t nHashes, std::uint8_t* pbHashObject, std::uint32_t cbHashObject, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptCreateMultiHash, LoadError> ResolveBCryptCreateMultiHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptCreateMultiHash>(s_cache, ModuleName, "BCryptCreateMultiHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptCreateMultiHash(void* hAlgorithm, void* phHash, std::uint32_t nHashes, std::uint8_t* pbHashObject, std::uint32_t cbHashObject, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptCreateMultiHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAlgorithm, phHash, nHashes, pbHashObject, cbHashObject, pbSecret, cbSecret, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptDecapsulate` (ord=9 | minBuild=26340 | abi=sdk_header_no_wow | fwd=BCRYPT.BCryptDecapsulate).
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
/// @brief Dynamic wrapper for `BCryptDecrypt` (ord=10 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B | fwd=BCRYPT.BCryptDecrypt).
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
/// @brief Dynamic wrapper for `BCryptDeleteContext` (ord=11 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=BCRYPT.BCryptDeleteContext).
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
/// @brief Dynamic wrapper for `BCryptDeriveKey` (ord=12 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B | fwd=BCRYPT.BCryptDeriveKey).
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
/// @brief Dynamic wrapper for `BCryptDeriveKeyCapi` (ord=13 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=BCRYPT.BCryptDeriveKeyCapi).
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
/// @brief Dynamic wrapper for `BCryptDeriveKeyPBKDF2` (ord=14 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B | fwd=BCRYPT.BCryptDeriveKeyPBKDF2).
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
/// @brief Dynamic wrapper for `BCryptDestroyHash` (ord=15 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=BCRYPT.BCryptDestroyHash).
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
/// @brief Dynamic wrapper for `BCryptDestroyKey` (ord=16 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=BCRYPT.BCryptDestroyKey).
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
/// @brief Dynamic wrapper for `BCryptDestroySecret` (ord=17 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=BCRYPT.BCryptDestroySecret).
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
/// @brief Dynamic wrapper for `BCryptDuplicateHash` (ord=18 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=BCRYPT.BCryptDuplicateHash).
using TFnBCryptDuplicateHash = std::int32_t(CBNT_WINAPI*)(void* hHash, void* phNewHash, std::uint8_t* pbHashObject, std::uint32_t cbHashObject, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptDuplicateHash, LoadError> ResolveBCryptDuplicateHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptDuplicateHash>(s_cache, ModuleName, "BCryptDuplicateHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptDuplicateHash(void* hHash, void* phNewHash, std::uint8_t* pbHashObject, std::uint32_t cbHashObject, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptDuplicateHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash, phNewHash, pbHashObject, cbHashObject, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptDuplicateKey` (ord=19 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=BCRYPT.BCryptDuplicateKey).
using TFnBCryptDuplicateKey = std::int32_t(CBNT_WINAPI*)(void* hKey, void* phNewKey, std::uint8_t* pbKeyObject, std::uint32_t cbKeyObject, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptDuplicateKey, LoadError> ResolveBCryptDuplicateKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptDuplicateKey>(s_cache, ModuleName, "BCryptDuplicateKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptDuplicateKey(void* hKey, void* phNewKey, std::uint8_t* pbKeyObject, std::uint32_t cbKeyObject, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptDuplicateKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, phNewKey, pbKeyObject, cbKeyObject, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptEncapsulate` (ord=20 | minBuild=26340 | abi=sdk_header_no_wow | fwd=BCRYPT.BCryptEncapsulate).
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
/// @brief Dynamic wrapper for `BCryptEncrypt` (ord=21 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B | fwd=BCRYPT.BCryptEncrypt).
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
/// @brief Dynamic wrapper for `BCryptEnumAlgorithms` (ord=22 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=BCRYPT.BCryptEnumAlgorithms).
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
/// @brief Dynamic wrapper for `BCryptEnumContextFunctionProviders` (ord=23 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B | fwd=BCRYPT.BCryptEnumContextFunctionProviders).
using TFnBCryptEnumContextFunctionProviders = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, std::uint32_t* pcbBuffer, void* ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptEnumContextFunctionProviders, LoadError> ResolveBCryptEnumContextFunctionProviders() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptEnumContextFunctionProviders>(s_cache, ModuleName, "BCryptEnumContextFunctionProviders");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptEnumContextFunctionProviders(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, std::uint32_t* pcbBuffer, void* ppBuffer) noexcept
{
    const auto fn = ResolveBCryptEnumContextFunctionProviders();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, dwInterface, pszFunction, pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptEnumContextFunctions` (ord=24 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B | fwd=BCRYPT.BCryptEnumContextFunctions).
using TFnBCryptEnumContextFunctions = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, std::uint32_t* pcbBuffer, void* ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptEnumContextFunctions, LoadError> ResolveBCryptEnumContextFunctions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptEnumContextFunctions>(s_cache, ModuleName, "BCryptEnumContextFunctions");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptEnumContextFunctions(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, std::uint32_t* pcbBuffer, void* ppBuffer) noexcept
{
    const auto fn = ResolveBCryptEnumContextFunctions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, dwInterface, pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptEnumContexts` (ord=25 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=BCRYPT.BCryptEnumContexts).
using TFnBCryptEnumContexts = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, std::uint32_t* pcbBuffer, void* ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptEnumContexts, LoadError> ResolveBCryptEnumContexts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptEnumContexts>(s_cache, ModuleName, "BCryptEnumContexts");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptEnumContexts(std::uint32_t dwTable, std::uint32_t* pcbBuffer, void* ppBuffer) noexcept
{
    const auto fn = ResolveBCryptEnumContexts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptEnumProviders` (ord=26 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=BCRYPT.BCryptEnumProviders).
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
/// @brief Dynamic wrapper for `BCryptEnumRegisteredProviders` (ord=27 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=BCRYPT.BCryptEnumRegisteredProviders).
using TFnBCryptEnumRegisteredProviders = std::int32_t(CBNT_WINAPI*)(std::uint32_t* pcbBuffer, void* ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptEnumRegisteredProviders, LoadError> ResolveBCryptEnumRegisteredProviders() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptEnumRegisteredProviders>(s_cache, ModuleName, "BCryptEnumRegisteredProviders");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptEnumRegisteredProviders(std::uint32_t* pcbBuffer, void* ppBuffer) noexcept
{
    const auto fn = ResolveBCryptEnumRegisteredProviders();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptExportKey` (ord=28 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B | fwd=BCRYPT.BCryptExportKey).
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
/// @brief Dynamic wrapper for `BCryptFinalizeKeyPair` (ord=29 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=BCRYPT.BCryptFinalizeKeyPair).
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
/// @brief Dynamic wrapper for `BCryptFinishHash` (ord=30 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=BCRYPT.BCryptFinishHash).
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
/// @brief Dynamic wrapper for `BCryptFreeBuffer` (ord=31 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=BCRYPT.BCryptFreeBuffer).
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
/// @brief Dynamic wrapper for `BCryptGenRandom` (ord=32 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=BCRYPT.BCryptGenRandom).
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
/// @brief Dynamic wrapper for `BCryptGenerateKeyPair` (ord=33 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=BCRYPT.BCryptGenerateKeyPair).
using TFnBCryptGenerateKeyPair = std::int32_t(CBNT_WINAPI*)(void* hAlgorithm, void* phKey, std::uint32_t dwLength, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptGenerateKeyPair, LoadError> ResolveBCryptGenerateKeyPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptGenerateKeyPair>(s_cache, ModuleName, "BCryptGenerateKeyPair");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptGenerateKeyPair(void* hAlgorithm, void* phKey, std::uint32_t dwLength, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptGenerateKeyPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAlgorithm, phKey, dwLength, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptGenerateSymmetricKey` (ord=34 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B | fwd=BCRYPT.BCryptGenerateSymmetricKey).
using TFnBCryptGenerateSymmetricKey = std::int32_t(CBNT_WINAPI*)(void* hAlgorithm, void* phKey, std::uint8_t* pbKeyObject, std::uint32_t cbKeyObject, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptGenerateSymmetricKey, LoadError> ResolveBCryptGenerateSymmetricKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptGenerateSymmetricKey>(s_cache, ModuleName, "BCryptGenerateSymmetricKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptGenerateSymmetricKey(void* hAlgorithm, void* phKey, std::uint8_t* pbKeyObject, std::uint32_t cbKeyObject, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptGenerateSymmetricKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAlgorithm, phKey, pbKeyObject, cbKeyObject, pbSecret, cbSecret, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptGetFipsAlgorithmMode` (ord=35 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=BCRYPT.BCryptGetFipsAlgorithmMode).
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
/// @brief Dynamic wrapper for `BCryptGetProperty` (ord=36 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=BCRYPT.BCryptGetProperty).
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
/// @brief Dynamic wrapper for `BCryptHash` (ord=37 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B | fwd=BCRYPT.BCryptHash).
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
/// @brief Dynamic wrapper for `BCryptHashData` (ord=38 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=BCRYPT.BCryptHashData).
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
/// @brief Dynamic wrapper for `BCryptImportKey` (ord=39 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B | fwd=BCRYPT.BCryptImportKey).
using TFnBCryptImportKey = std::int32_t(CBNT_WINAPI*)(void* hAlgorithm, void* hImportKey, const wchar_t* pszBlobType, void* phKey, std::uint8_t* pbKeyObject, std::uint32_t cbKeyObject, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptImportKey, LoadError> ResolveBCryptImportKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptImportKey>(s_cache, ModuleName, "BCryptImportKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptImportKey(void* hAlgorithm, void* hImportKey, const wchar_t* pszBlobType, void* phKey, std::uint8_t* pbKeyObject, std::uint32_t cbKeyObject, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptImportKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAlgorithm, hImportKey, pszBlobType, phKey, pbKeyObject, cbKeyObject, pbInput, cbInput, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptImportKeyPair` (ord=40 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B | fwd=BCRYPT.BCryptImportKeyPair).
using TFnBCryptImportKeyPair = std::int32_t(CBNT_WINAPI*)(void* hAlgorithm, void* hImportKey, const wchar_t* pszBlobType, void* phKey, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptImportKeyPair, LoadError> ResolveBCryptImportKeyPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptImportKeyPair>(s_cache, ModuleName, "BCryptImportKeyPair");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptImportKeyPair(void* hAlgorithm, void* hImportKey, const wchar_t* pszBlobType, void* phKey, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptImportKeyPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAlgorithm, hImportKey, pszBlobType, phKey, pbInput, cbInput, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptKeyDerivation` (ord=41 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=BCRYPT.BCryptKeyDerivation).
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
/// @brief Dynamic wrapper for `BCryptOpenAlgorithmProvider` (ord=42 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=BCRYPT.BCryptOpenAlgorithmProvider).
using TFnBCryptOpenAlgorithmProvider = std::int32_t(CBNT_WINAPI*)(void* phAlgorithm, const wchar_t* pszAlgId, const wchar_t* pszImplementation, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptOpenAlgorithmProvider, LoadError> ResolveBCryptOpenAlgorithmProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptOpenAlgorithmProvider>(s_cache, ModuleName, "BCryptOpenAlgorithmProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptOpenAlgorithmProvider(void* phAlgorithm, const wchar_t* pszAlgId, const wchar_t* pszImplementation, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptOpenAlgorithmProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(phAlgorithm, pszAlgId, pszImplementation, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptProcessMultiOperations` (ord=43 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=BCRYPT.BCryptProcessMultiOperations).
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
/// @brief Dynamic wrapper for `BCryptQueryContextConfiguration` (ord=44 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B | fwd=BCRYPT.BCryptQueryContextConfiguration).
using TFnBCryptQueryContextConfiguration = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t* pcbBuffer, void* ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptQueryContextConfiguration, LoadError> ResolveBCryptQueryContextConfiguration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptQueryContextConfiguration>(s_cache, ModuleName, "BCryptQueryContextConfiguration");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptQueryContextConfiguration(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t* pcbBuffer, void* ppBuffer) noexcept
{
    const auto fn = ResolveBCryptQueryContextConfiguration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptQueryContextFunctionConfiguration` (ord=45 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B | fwd=BCRYPT.BCryptQueryContextFunctionConfiguration).
using TFnBCryptQueryContextFunctionConfiguration = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, std::uint32_t* pcbBuffer, void* ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptQueryContextFunctionConfiguration, LoadError> ResolveBCryptQueryContextFunctionConfiguration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptQueryContextFunctionConfiguration>(s_cache, ModuleName, "BCryptQueryContextFunctionConfiguration");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptQueryContextFunctionConfiguration(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, std::uint32_t* pcbBuffer, void* ppBuffer) noexcept
{
    const auto fn = ResolveBCryptQueryContextFunctionConfiguration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, dwInterface, pszFunction, pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptQueryContextFunctionProperty` (ord=46 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B | fwd=BCRYPT.BCryptQueryContextFunctionProperty).
using TFnBCryptQueryContextFunctionProperty = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const wchar_t* pszProperty, std::uint32_t* pcbValue, void* ppbValue);
[[nodiscard]] inline std::expected<TFnBCryptQueryContextFunctionProperty, LoadError> ResolveBCryptQueryContextFunctionProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptQueryContextFunctionProperty>(s_cache, ModuleName, "BCryptQueryContextFunctionProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptQueryContextFunctionProperty(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const wchar_t* pszProperty, std::uint32_t* pcbValue, void* ppbValue) noexcept
{
    const auto fn = ResolveBCryptQueryContextFunctionProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTable, pszContext, dwInterface, pszFunction, pszProperty, pcbValue, ppbValue);
}
/// @brief Dynamic wrapper for `BCryptQueryProviderRegistration` (ord=47 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B | fwd=BCRYPT.BCryptQueryProviderRegistration).
using TFnBCryptQueryProviderRegistration = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszProvider, std::uint32_t dwMode, std::uint32_t dwInterface, std::uint32_t* pcbBuffer, void* ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptQueryProviderRegistration, LoadError> ResolveBCryptQueryProviderRegistration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptQueryProviderRegistration>(s_cache, ModuleName, "BCryptQueryProviderRegistration");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptQueryProviderRegistration(const wchar_t* pszProvider, std::uint32_t dwMode, std::uint32_t dwInterface, std::uint32_t* pcbBuffer, void* ppBuffer) noexcept
{
    const auto fn = ResolveBCryptQueryProviderRegistration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszProvider, dwMode, dwInterface, pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptRegisterConfigChangeNotify` (ord=48 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=BCRYPT.BCryptRegisterConfigChangeNotify).
using TFnBCryptRegisterConfigChangeNotify = std::int32_t(CBNT_WINAPI*)(void* pEvent);
[[nodiscard]] inline std::expected<TFnBCryptRegisterConfigChangeNotify, LoadError> ResolveBCryptRegisterConfigChangeNotify() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptRegisterConfigChangeNotify>(s_cache, ModuleName, "BCryptRegisterConfigChangeNotify");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptRegisterConfigChangeNotify(void* pEvent) noexcept
{
    const auto fn = ResolveBCryptRegisterConfigChangeNotify();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pEvent);
}
/// @brief Dynamic wrapper for `BCryptRegisterProvider` (ord=49 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=BCRYPT.BCryptRegisterProvider).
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
/// @brief Dynamic wrapper for `BCryptRemoveContextFunction` (ord=50 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=BCRYPT.BCryptRemoveContextFunction).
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
/// @brief Dynamic wrapper for `BCryptRemoveContextFunctionProvider` (ord=51 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B | fwd=BCRYPT.BCryptRemoveContextFunctionProvider).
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
/// @brief Dynamic wrapper for `BCryptResolveProviders` (ord=52 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B | fwd=BCRYPT.BCryptResolveProviders).
using TFnBCryptResolveProviders = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const wchar_t* pszProvider, std::uint32_t dwMode, std::uint32_t dwFlags, std::uint32_t* pcbBuffer, void* ppBuffer);
[[nodiscard]] inline std::expected<TFnBCryptResolveProviders, LoadError> ResolveBCryptResolveProviders() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptResolveProviders>(s_cache, ModuleName, "BCryptResolveProviders");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptResolveProviders(const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const wchar_t* pszProvider, std::uint32_t dwMode, std::uint32_t dwFlags, std::uint32_t* pcbBuffer, void* ppBuffer) noexcept
{
    const auto fn = ResolveBCryptResolveProviders();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszContext, dwInterface, pszFunction, pszProvider, dwMode, dwFlags, pcbBuffer, ppBuffer);
}
/// @brief Dynamic wrapper for `BCryptSecretAgreement` (ord=53 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=BCRYPT.BCryptSecretAgreement).
using TFnBCryptSecretAgreement = std::int32_t(CBNT_WINAPI*)(void* hPrivKey, void* hPubKey, void* phAgreedSecret, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnBCryptSecretAgreement, LoadError> ResolveBCryptSecretAgreement() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBCryptSecretAgreement>(s_cache, ModuleName, "BCryptSecretAgreement");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBCryptSecretAgreement(void* hPrivKey, void* hPubKey, void* phAgreedSecret, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveBCryptSecretAgreement();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hPrivKey, hPubKey, phAgreedSecret, dwFlags);
}
/// @brief Dynamic wrapper for `BCryptSetAuditingInterface` (ord=54 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=BCRYPT.BCryptSetAuditingInterface).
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
/// @brief Dynamic wrapper for `BCryptSetContextFunctionProperty` (ord=55 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B | fwd=BCRYPT.BCryptSetContextFunctionProperty).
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
/// @brief Dynamic wrapper for `BCryptSetProperty` (ord=56 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=BCRYPT.BCryptSetProperty).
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
/// @brief Dynamic wrapper for `BCryptSignHash` (ord=57 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B | fwd=BCRYPT.BCryptSignHash).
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
/// @brief Dynamic wrapper for `BCryptUnregisterConfigChangeNotify` (ord=58 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=BCRYPT.BCryptUnregisterConfigChangeNotify).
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
/// @brief Dynamic wrapper for `BCryptUnregisterProvider` (ord=59 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=BCRYPT.BCryptUnregisterProvider).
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
/// @brief Dynamic wrapper for `BCryptVerifySignature` (ord=60 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B | fwd=BCRYPT.BCryptVerifySignature).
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
/// @brief ICF-folded constant-return/no-op stub verified by SysWOW64 ret 12 & Build 26340 body. (ord=61 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnGetIsolationServerInterface = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnGetIsolationServerInterface, LoadError> ResolveGetIsolationServerInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetIsolationServerInterface>(s_cache, ModuleName, "GetIsolationServerInterface");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetIsolationServerInterface(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveGetIsolationServerInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief ICF-folded constant-return/no-op stub verified by SysWOW64 ret 12 & Build 26340 body. (ord=62 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnGetKeyStorageInterface = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnGetKeyStorageInterface, LoadError> ResolveGetKeyStorageInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetKeyStorageInterface>(s_cache, ModuleName, "GetKeyStorageInterface");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetKeyStorageInterface(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveGetKeyStorageInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief ICF-folded constant-return/no-op stub verified by SysWOW64 ret 12 & Build 26340 body. (ord=63 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnGetSChannelInterface = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnGetSChannelInterface, LoadError> ResolveGetSChannelInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSChannelInterface>(s_cache, ModuleName, "GetSChannelInterface");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetSChannelInterface(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveGetSChannelInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief RSDS ncrypt.pdb NCryptCloseKeyProtector + SysWOW64 ret 4 (4B stdcall). (ord=64 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnNCryptCloseKeyProtector = std::int32_t(CBNT_WINAPI*)(void* keyProtector);
[[nodiscard]] inline std::expected<TFnNCryptCloseKeyProtector, LoadError> ResolveNCryptCloseKeyProtector() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptCloseKeyProtector>(s_cache, ModuleName, "NCryptCloseKeyProtector");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptCloseKeyProtector(void* keyProtector) noexcept
{
    const auto fn = ResolveNCryptCloseKeyProtector();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyProtector);
}
/// @brief Releases a protection descriptor previously created or returned while decrypting. A successful close ends the descriptor's lifetime. (ord=65 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B)
using TFnNCryptCloseProtectionDescriptor = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_DESCRIPTOR_HANDLE hDescriptor);
[[nodiscard]] inline std::expected<TFnNCryptCloseProtectionDescriptor, LoadError> ResolveNCryptCloseProtectionDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptCloseProtectionDescriptor>(s_cache, ModuleName, "NCryptCloseProtectionDescriptor");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeNCryptCloseProtectionDescriptor(NCRYPT_DESCRIPTOR_HANDLE hDescriptor) noexcept
{
    const auto fn = ResolveNCryptCloseProtectionDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDescriptor);
}
/// @brief Dynamic wrapper for `NCryptCreateClaim` (ord=66 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnNCryptCreateClaim = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hSubjectKey, std::uintptr_t hAuthorityKey, std::uint32_t dwClaimType, void* pParameterList, std::uint8_t* pbClaimBlob, std::uint32_t cbClaimBlob, std::uint32_t* pcbResult, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptCreateClaim, LoadError> ResolveNCryptCreateClaim() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptCreateClaim>(s_cache, ModuleName, "NCryptCreateClaim");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptCreateClaim(std::uintptr_t hSubjectKey, std::uintptr_t hAuthorityKey, std::uint32_t dwClaimType, void* pParameterList, std::uint8_t* pbClaimBlob, std::uint32_t cbClaimBlob, std::uint32_t* pcbResult, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptCreateClaim();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSubjectKey, hAuthorityKey, dwClaimType, pParameterList, pbClaimBlob, cbClaimBlob, pcbResult, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptCreatePersistedKey` (ord=67 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnNCryptCreatePersistedKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProvider, std::uintptr_t* phKey, const wchar_t* pszAlgId, const wchar_t* pszKeyName, std::uint32_t dwLegacyKeySpec, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptCreatePersistedKey, LoadError> ResolveNCryptCreatePersistedKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptCreatePersistedKey>(s_cache, ModuleName, "NCryptCreatePersistedKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptCreatePersistedKey(std::uintptr_t hProvider, std::uintptr_t* phKey, const wchar_t* pszAlgId, const wchar_t* pszKeyName, std::uint32_t dwLegacyKeySpec, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptCreatePersistedKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProvider, phKey, pszAlgId, pszKeyName, dwLegacyKeySpec, dwFlags);
}
/// @brief Parses a recipient rule or looks up a named rule and returns a protection descriptor for subsequent protection operations. (ord=68 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B)
using TFnNCryptCreateProtectionDescriptor = SECURITY_STATUS(CBNT_WINAPI*)(LPCWSTR pwszDescriptorString, DWORD dwFlags, NCRYPT_DESCRIPTOR_HANDLE* phDescriptor);
[[nodiscard]] inline std::expected<TFnNCryptCreateProtectionDescriptor, LoadError> ResolveNCryptCreateProtectionDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptCreateProtectionDescriptor>(s_cache, ModuleName, "NCryptCreateProtectionDescriptor");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeNCryptCreateProtectionDescriptor(LPCWSTR pwszDescriptorString, DWORD dwFlags, NCRYPT_DESCRIPTOR_HANDLE* phDescriptor) noexcept
{
    const auto fn = ResolveNCryptCreateProtectionDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszDescriptorString, dwFlags, phDescriptor);
}
/// @brief Dynamic wrapper for `NCryptDecapsulate` (ord=69 | minBuild=26340 | abi=sdk_header_no_wow).
using TFnNCryptDecapsulate = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, std::uint8_t* pbCipherText, std::uint32_t cbCipherText, std::uint8_t* pbSecretKey, std::uint32_t cbSecretKey, std::uint32_t* pcbSecretKey, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptDecapsulate, LoadError> ResolveNCryptDecapsulate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptDecapsulate>(s_cache, ModuleName, "NCryptDecapsulate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptDecapsulate(std::uintptr_t hKey, std::uint8_t* pbCipherText, std::uint32_t cbCipherText, std::uint8_t* pbSecretKey, std::uint32_t cbSecretKey, std::uint32_t* pcbSecretKey, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptDecapsulate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pbCipherText, cbCipherText, pbSecretKey, cbSecretKey, pcbSecretKey, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptDecrypt` (ord=70 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnNCryptDecrypt = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, std::uint8_t* pbInput, std::uint32_t cbInput, void* pPaddingInfo, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptDecrypt, LoadError> ResolveNCryptDecrypt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptDecrypt>(s_cache, ModuleName, "NCryptDecrypt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptDecrypt(std::uintptr_t hKey, std::uint8_t* pbInput, std::uint32_t cbInput, void* pPaddingInfo, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptDecrypt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pbInput, cbInput, pPaddingInfo, pbOutput, cbOutput, pcbResult, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptDeleteKey` (ord=71 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNCryptDeleteKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptDeleteKey, LoadError> ResolveNCryptDeleteKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptDeleteKey>(s_cache, ModuleName, "NCryptDeleteKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptDeleteKey(std::uintptr_t hKey, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptDeleteKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptDeriveKey` (ord=72 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnNCryptDeriveKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hSharedSecret, const wchar_t* pwszKDF, void* pParameterList, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t* pcbResult, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptDeriveKey, LoadError> ResolveNCryptDeriveKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptDeriveKey>(s_cache, ModuleName, "NCryptDeriveKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptDeriveKey(std::uintptr_t hSharedSecret, const wchar_t* pwszKDF, void* pParameterList, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t* pcbResult, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptDeriveKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSharedSecret, pwszKDF, pParameterList, pbDerivedKey, cbDerivedKey, pcbResult, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptDuplicateKeyProtectorHandle` (ord=73 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNCryptDuplicateKeyProtectorHandle = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int64_t* outInt64, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnNCryptDuplicateKeyProtectorHandle, LoadError> ResolveNCryptDuplicateKeyProtectorHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptDuplicateKeyProtectorHandle>(s_cache, ModuleName, "NCryptDuplicateKeyProtectorHandle");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNCryptDuplicateKeyProtectorHandle(std::uintptr_t contextValue, std::int64_t* outInt64, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveNCryptDuplicateKeyProtectorHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outInt64, contextValue2);
}
/// @brief Dynamic wrapper for `NCryptEncapsulate` (ord=74 | minBuild=26340 | abi=sdk_header_no_wow).
using TFnNCryptEncapsulate = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, std::uint8_t* pbSecretKey, std::uint32_t cbSecretKey, std::uint32_t* pcbSecretKey, std::uint8_t* pbCipherText, std::uint32_t cbCipherText, std::uint32_t* pcbCipherText, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptEncapsulate, LoadError> ResolveNCryptEncapsulate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptEncapsulate>(s_cache, ModuleName, "NCryptEncapsulate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptEncapsulate(std::uintptr_t hKey, std::uint8_t* pbSecretKey, std::uint32_t cbSecretKey, std::uint32_t* pcbSecretKey, std::uint8_t* pbCipherText, std::uint32_t cbCipherText, std::uint32_t* pcbCipherText, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptEncapsulate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pbSecretKey, cbSecretKey, pcbSecretKey, pbCipherText, cbCipherText, pcbCipherText, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptEncrypt` (ord=75 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnNCryptEncrypt = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, std::uint8_t* pbInput, std::uint32_t cbInput, void* pPaddingInfo, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptEncrypt, LoadError> ResolveNCryptEncrypt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptEncrypt>(s_cache, ModuleName, "NCryptEncrypt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptEncrypt(std::uintptr_t hKey, std::uint8_t* pbInput, std::uint32_t cbInput, void* pPaddingInfo, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptEncrypt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pbInput, cbInput, pPaddingInfo, pbOutput, cbOutput, pcbResult, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptEnumAlgorithms` (ord=76 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnNCryptEnumAlgorithms = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProvider, std::uint32_t dwAlgOperations, std::uint32_t* pdwAlgCount, void** ppAlgList, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptEnumAlgorithms, LoadError> ResolveNCryptEnumAlgorithms() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptEnumAlgorithms>(s_cache, ModuleName, "NCryptEnumAlgorithms");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptEnumAlgorithms(std::uintptr_t hProvider, std::uint32_t dwAlgOperations, std::uint32_t* pdwAlgCount, void** ppAlgList, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptEnumAlgorithms();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProvider, dwAlgOperations, pdwAlgCount, ppAlgList, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptEnumKeys` (ord=77 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnNCryptEnumKeys = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProvider, const wchar_t* pszScope, void** ppKeyName, void** ppEnumState, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptEnumKeys, LoadError> ResolveNCryptEnumKeys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptEnumKeys>(s_cache, ModuleName, "NCryptEnumKeys");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptEnumKeys(std::uintptr_t hProvider, const wchar_t* pszScope, void** ppKeyName, void** ppEnumState, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptEnumKeys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProvider, pszScope, ppKeyName, ppEnumState, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptEnumStorageProviders` (ord=78 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNCryptEnumStorageProviders = std::int32_t(CBNT_WINAPI*)(std::uint32_t* pdwProviderCount, void** ppProviderList, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptEnumStorageProviders, LoadError> ResolveNCryptEnumStorageProviders() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptEnumStorageProviders>(s_cache, ModuleName, "NCryptEnumStorageProviders");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptEnumStorageProviders(std::uint32_t* pdwProviderCount, void** ppProviderList, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptEnumStorageProviders();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdwProviderCount, ppProviderList, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptExportKey` (ord=79 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnNCryptExportKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, std::uintptr_t hExportKey, const wchar_t* pszBlobType, void* pParameterList, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptExportKey, LoadError> ResolveNCryptExportKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptExportKey>(s_cache, ModuleName, "NCryptExportKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptExportKey(std::uintptr_t hKey, std::uintptr_t hExportKey, const wchar_t* pszBlobType, void* pParameterList, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptExportKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, hExportKey, pszBlobType, pParameterList, pbOutput, cbOutput, pcbResult, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptFinalizeKey` (ord=80 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNCryptFinalizeKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptFinalizeKey, LoadError> ResolveNCryptFinalizeKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptFinalizeKey>(s_cache, ModuleName, "NCryptFinalizeKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptFinalizeKey(std::uintptr_t hKey, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptFinalizeKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptFreeBuffer` (ord=81 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNCryptFreeBuffer = std::int32_t(CBNT_WINAPI*)(void* pvInput);
[[nodiscard]] inline std::expected<TFnNCryptFreeBuffer, LoadError> ResolveNCryptFreeBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptFreeBuffer>(s_cache, ModuleName, "NCryptFreeBuffer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptFreeBuffer(void* pvInput) noexcept
{
    const auto fn = ResolveNCryptFreeBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvInput);
}
/// @brief Dynamic wrapper for `NCryptFreeObject` (ord=82 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNCryptFreeObject = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hObject);
[[nodiscard]] inline std::expected<TFnNCryptFreeObject, LoadError> ResolveNCryptFreeObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptFreeObject>(s_cache, ModuleName, "NCryptFreeObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptFreeObject(std::uintptr_t hObject) noexcept
{
    const auto fn = ResolveNCryptFreeObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hObject);
}
/// @brief Dynamic wrapper for `NCryptGetProperty` (ord=83 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnNCryptGetProperty = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hObject, const wchar_t* pszProperty, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptGetProperty, LoadError> ResolveNCryptGetProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptGetProperty>(s_cache, ModuleName, "NCryptGetProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptGetProperty(std::uintptr_t hObject, const wchar_t* pszProperty, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptGetProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hObject, pszProperty, pbOutput, cbOutput, pcbResult, dwFlags);
}
/// @brief Reads the requested representation of a protection rule. For descriptor strings it returns an allocated, null-terminated wide string. (ord=84 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B)
using TFnNCryptGetProtectionDescriptorInfo = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_DESCRIPTOR_HANDLE hDescriptor, const NCRYPT_ALLOC_PARA* pMemPara, DWORD dwInfoType, void** ppvInfo);
[[nodiscard]] inline std::expected<TFnNCryptGetProtectionDescriptorInfo, LoadError> ResolveNCryptGetProtectionDescriptorInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptGetProtectionDescriptorInfo>(s_cache, ModuleName, "NCryptGetProtectionDescriptorInfo");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeNCryptGetProtectionDescriptorInfo(NCRYPT_DESCRIPTOR_HANDLE hDescriptor, const NCRYPT_ALLOC_PARA* pMemPara, DWORD dwInfoType, void** ppvInfo) noexcept
{
    const auto fn = ResolveNCryptGetProtectionDescriptorInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDescriptor, pMemPara, dwInfoType, ppvInfo);
}
/// @brief Dynamic wrapper for `NCryptImportKey` (ord=85 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnNCryptImportKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProvider, std::uintptr_t hImportKey, const wchar_t* pszBlobType, void* pParameterList, std::uintptr_t* phKey, std::uint8_t* pbData, std::uint32_t cbData, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptImportKey, LoadError> ResolveNCryptImportKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptImportKey>(s_cache, ModuleName, "NCryptImportKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptImportKey(std::uintptr_t hProvider, std::uintptr_t hImportKey, const wchar_t* pszBlobType, void* pParameterList, std::uintptr_t* phKey, std::uint8_t* pbData, std::uint32_t cbData, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptImportKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProvider, hImportKey, pszBlobType, pParameterList, phKey, pbData, cbData, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptIsAlgSupported` (ord=86 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNCryptIsAlgSupported = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProvider, const wchar_t* pszAlgId, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptIsAlgSupported, LoadError> ResolveNCryptIsAlgSupported() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptIsAlgSupported>(s_cache, ModuleName, "NCryptIsAlgSupported");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptIsAlgSupported(std::uintptr_t hProvider, const wchar_t* pszAlgId, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptIsAlgSupported();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProvider, pszAlgId, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptIsKeyHandle` (ord=87 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNCryptIsKeyHandle = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey);
[[nodiscard]] inline std::expected<TFnNCryptIsKeyHandle, LoadError> ResolveNCryptIsKeyHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptIsKeyHandle>(s_cache, ModuleName, "NCryptIsKeyHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptIsKeyHandle(std::uintptr_t hKey) noexcept
{
    const auto fn = ResolveNCryptIsKeyHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey);
}
/// @brief Dynamic wrapper for `NCryptKeyDerivation` (ord=88 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnNCryptKeyDerivation = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, void* pParameterList, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t* pcbResult, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptKeyDerivation, LoadError> ResolveNCryptKeyDerivation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptKeyDerivation>(s_cache, ModuleName, "NCryptKeyDerivation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptKeyDerivation(std::uintptr_t hKey, void* pParameterList, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t* pcbResult, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptKeyDerivation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pParameterList, pbDerivedKey, cbDerivedKey, pcbResult, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptNotifyChangeKey` (ord=89 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNCryptNotifyChangeKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProvider, HANDLE* phEvent, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptNotifyChangeKey, LoadError> ResolveNCryptNotifyChangeKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptNotifyChangeKey>(s_cache, ModuleName, "NCryptNotifyChangeKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptNotifyChangeKey(std::uintptr_t hProvider, HANDLE* phEvent, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptNotifyChangeKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProvider, phEvent, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptOpenKey` (ord=90 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnNCryptOpenKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProvider, std::uintptr_t* phKey, const wchar_t* pszKeyName, std::uint32_t dwLegacyKeySpec, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptOpenKey, LoadError> ResolveNCryptOpenKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptOpenKey>(s_cache, ModuleName, "NCryptOpenKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptOpenKey(std::uintptr_t hProvider, std::uintptr_t* phKey, const wchar_t* pszKeyName, std::uint32_t dwLegacyKeySpec, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptOpenKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProvider, phKey, pszKeyName, dwLegacyKeySpec, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptOpenKeyProtector` (ord=91 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNCryptOpenKeyProtector = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* pszFunction, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnNCryptOpenKeyProtector, LoadError> ResolveNCryptOpenKeyProtector() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptOpenKeyProtector>(s_cache, ModuleName, "NCryptOpenKeyProtector");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptOpenKeyProtector(void* context, const wchar_t* pszFunction, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNCryptOpenKeyProtector();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, pszFunction, flags);
}
/// @brief Dynamic wrapper for `NCryptOpenStorageProvider` (ord=92 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNCryptOpenStorageProvider = std::int32_t(CBNT_WINAPI*)(std::uintptr_t* phProvider, const wchar_t* pszProviderName, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptOpenStorageProvider, LoadError> ResolveNCryptOpenStorageProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptOpenStorageProvider>(s_cache, ModuleName, "NCryptOpenStorageProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptOpenStorageProvider(std::uintptr_t* phProvider, const wchar_t* pszProviderName, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptOpenStorageProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(phProvider, pszProviderName, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptProtectKey` (ord=93 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnNCryptProtectKey = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const wchar_t** outWideText, std::uint8_t* outputBytes, std::uint32_t flags, void* pMemPara, HWND hWnd, std::uintptr_t contextValue2, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptProtectKey, LoadError> ResolveNCryptProtectKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptProtectKey>(s_cache, ModuleName, "NCryptProtectKey");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNCryptProtectKey(std::uintptr_t contextValue, const wchar_t** outWideText, std::uint8_t* outputBytes, std::uint32_t flags, void* pMemPara, HWND hWnd, std::uintptr_t contextValue2, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptProtectKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outWideText, outputBytes, flags, pMemPara, hWnd, contextValue2, dwFlags);
}
/// @brief Protects the input bytes for the recipients described by the rule and allocates the encoded result. (ord=94 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B)
using TFnNCryptProtectSecret = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_DESCRIPTOR_HANDLE hDescriptor, DWORD dwFlags, const BYTE* pbData, ULONG cbData, const NCRYPT_ALLOC_PARA* pMemPara, HWND hWnd, BYTE** ppbProtectedBlob, ULONG* pcbProtectedBlob);
[[nodiscard]] inline std::expected<TFnNCryptProtectSecret, LoadError> ResolveNCryptProtectSecret() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptProtectSecret>(s_cache, ModuleName, "NCryptProtectSecret");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeNCryptProtectSecret(NCRYPT_DESCRIPTOR_HANDLE hDescriptor, DWORD dwFlags, const BYTE* pbData, ULONG cbData, const NCRYPT_ALLOC_PARA* pMemPara, HWND hWnd, BYTE** ppbProtectedBlob, ULONG* pcbProtectedBlob) noexcept
{
    const auto fn = ResolveNCryptProtectSecret();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDescriptor, dwFlags, pbData, cbData, pMemPara, hWnd, ppbProtectedBlob, pcbProtectedBlob);
}
/// @brief Dynamic wrapper for `NCryptQueryProtectionDescriptorName` (ord=95 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnNCryptQueryProtectionDescriptorName = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwszName, wchar_t* pwszDescriptorString, std::size_t* pcDescriptorString, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptQueryProtectionDescriptorName, LoadError> ResolveNCryptQueryProtectionDescriptorName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptQueryProtectionDescriptorName>(s_cache, ModuleName, "NCryptQueryProtectionDescriptorName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptQueryProtectionDescriptorName(const wchar_t* pwszName, wchar_t* pwszDescriptorString, std::size_t* pcDescriptorString, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptQueryProtectionDescriptorName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszName, pwszDescriptorString, pcDescriptorString, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptRegisterProtectionDescriptorName` (ord=96 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNCryptRegisterProtectionDescriptorName = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwszName, const wchar_t* pwszDescriptorString, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptRegisterProtectionDescriptorName, LoadError> ResolveNCryptRegisterProtectionDescriptorName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptRegisterProtectionDescriptorName>(s_cache, ModuleName, "NCryptRegisterProtectionDescriptorName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptRegisterProtectionDescriptorName(const wchar_t* pwszName, const wchar_t* pwszDescriptorString, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptRegisterProtectionDescriptorName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszName, pwszDescriptorString, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptSecretAgreement` (ord=97 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnNCryptSecretAgreement = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hPrivKey, std::uintptr_t hPubKey, std::uintptr_t* phAgreedSecret, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptSecretAgreement, LoadError> ResolveNCryptSecretAgreement() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptSecretAgreement>(s_cache, ModuleName, "NCryptSecretAgreement");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptSecretAgreement(std::uintptr_t hPrivKey, std::uintptr_t hPubKey, std::uintptr_t* phAgreedSecret, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptSecretAgreement();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hPrivKey, hPubKey, phAgreedSecret, dwFlags);
}
/// @brief Thunk to CngSetAuditingInterface + SysWOW64 ret 4 (4B stdcall). (ord=98 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnNCryptSetAuditingInterface = std::uint32_t(CBNT_WINAPI*)(const void* auditingInterface);
[[nodiscard]] inline std::expected<TFnNCryptSetAuditingInterface, LoadError> ResolveNCryptSetAuditingInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptSetAuditingInterface>(s_cache, ModuleName, "NCryptSetAuditingInterface");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNCryptSetAuditingInterface(const void* auditingInterface) noexcept
{
    const auto fn = ResolveNCryptSetAuditingInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(auditingInterface);
}
/// @brief Dynamic wrapper for `NCryptSetProperty` (ord=99 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnNCryptSetProperty = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hObject, const wchar_t* pszProperty, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptSetProperty, LoadError> ResolveNCryptSetProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptSetProperty>(s_cache, ModuleName, "NCryptSetProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptSetProperty(std::uintptr_t hObject, const wchar_t* pszProperty, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptSetProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hObject, pszProperty, pbInput, cbInput, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptSignHash` (ord=100 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnNCryptSignHash = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, void* pPaddingInfo, std::uint8_t* pbHashValue, std::uint32_t cbHashValue, std::uint8_t* pbSignature, std::uint32_t cbSignature, std::uint32_t* pcbResult, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptSignHash, LoadError> ResolveNCryptSignHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptSignHash>(s_cache, ModuleName, "NCryptSignHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptSignHash(std::uintptr_t hKey, void* pPaddingInfo, std::uint8_t* pbHashValue, std::uint32_t cbHashValue, std::uint8_t* pbSignature, std::uint32_t cbSignature, std::uint32_t* pcbResult, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptSignHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pPaddingInfo, pbHashValue, cbHashValue, pbSignature, cbSignature, pcbResult, dwFlags);
}
/// @brief Disposes of a protection or unprotection stream and its buffered state. Send the final update before closing when output is required. (ord=101 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B)
using TFnNCryptStreamClose = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_STREAM_HANDLE hStream);
[[nodiscard]] inline std::expected<TFnNCryptStreamClose, LoadError> ResolveNCryptStreamClose() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptStreamClose>(s_cache, ModuleName, "NCryptStreamClose");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeNCryptStreamClose(NCRYPT_STREAM_HANDLE hStream) noexcept
{
    const auto fn = ResolveNCryptStreamClose();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hStream);
}
/// @brief Opens a stream that protects successive input blocks and sends the encoded output to the supplied callback. (ord=102 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B)
using TFnNCryptStreamOpenToProtect = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_DESCRIPTOR_HANDLE hDescriptor, DWORD dwFlags, HWND hWnd, NCRYPT_PROTECT_STREAM_INFO* pStreamInfo, NCRYPT_STREAM_HANDLE* phStream);
[[nodiscard]] inline std::expected<TFnNCryptStreamOpenToProtect, LoadError> ResolveNCryptStreamOpenToProtect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptStreamOpenToProtect>(s_cache, ModuleName, "NCryptStreamOpenToProtect");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeNCryptStreamOpenToProtect(NCRYPT_DESCRIPTOR_HANDLE hDescriptor, DWORD dwFlags, HWND hWnd, NCRYPT_PROTECT_STREAM_INFO* pStreamInfo, NCRYPT_STREAM_HANDLE* phStream) noexcept
{
    const auto fn = ResolveNCryptStreamOpenToProtect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDescriptor, dwFlags, hWnd, pStreamInfo, phStream);
}
/// @brief Opens a stream that delivers recovered bytes to the caller's output callback. (ord=103 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B)
using TFnNCryptStreamOpenToUnprotect = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROTECT_STREAM_INFO* pStreamInfo, DWORD dwFlags, HWND hWnd, NCRYPT_STREAM_HANDLE* phStream);
[[nodiscard]] inline std::expected<TFnNCryptStreamOpenToUnprotect, LoadError> ResolveNCryptStreamOpenToUnprotect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptStreamOpenToUnprotect>(s_cache, ModuleName, "NCryptStreamOpenToUnprotect");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeNCryptStreamOpenToUnprotect(NCRYPT_PROTECT_STREAM_INFO* pStreamInfo, DWORD dwFlags, HWND hWnd, NCRYPT_STREAM_HANDLE* phStream) noexcept
{
    const auto fn = ResolveNCryptStreamOpenToUnprotect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStreamInfo, dwFlags, hWnd, phStream);
}
/// @brief Opens a stream that delivers recovered bytes to the caller's extended callback together with the protection descriptor. (ord=104 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B)
using TFnNCryptStreamOpenToUnprotectEx = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROTECT_STREAM_INFO_EX* pStreamInfo, DWORD dwFlags, HWND hWnd, NCRYPT_STREAM_HANDLE* phStream);
[[nodiscard]] inline std::expected<TFnNCryptStreamOpenToUnprotectEx, LoadError> ResolveNCryptStreamOpenToUnprotectEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptStreamOpenToUnprotectEx>(s_cache, ModuleName, "NCryptStreamOpenToUnprotectEx");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeNCryptStreamOpenToUnprotectEx(NCRYPT_PROTECT_STREAM_INFO_EX* pStreamInfo, DWORD dwFlags, HWND hWnd, NCRYPT_STREAM_HANDLE* phStream) noexcept
{
    const auto fn = ResolveNCryptStreamOpenToUnprotectEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStreamInfo, dwFlags, hWnd, phStream);
}
/// @brief Processes a chunk on an open stream and delivers available output to the registered callback. A final update finishes the message. (ord=105 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B)
using TFnNCryptStreamUpdate = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_STREAM_HANDLE hStream, const BYTE* pbData, SIZE_T cbData, BOOL fFinal);
[[nodiscard]] inline std::expected<TFnNCryptStreamUpdate, LoadError> ResolveNCryptStreamUpdate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptStreamUpdate>(s_cache, ModuleName, "NCryptStreamUpdate");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeNCryptStreamUpdate(NCRYPT_STREAM_HANDLE hStream, const BYTE* pbData, SIZE_T cbData, BOOL fFinal) noexcept
{
    const auto fn = ResolveNCryptStreamUpdate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hStream, pbData, cbData, fFinal);
}
/// @brief Dynamic wrapper for `NCryptTranslateHandle` (ord=106 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnNCryptTranslateHandle = std::int32_t(CBNT_WINAPI*)(std::uintptr_t* phProvider, std::uintptr_t* phKey, std::uintptr_t hLegacyProv, std::uintptr_t hLegacyKey, std::uint32_t dwLegacyKeySpec, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptTranslateHandle, LoadError> ResolveNCryptTranslateHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptTranslateHandle>(s_cache, ModuleName, "NCryptTranslateHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptTranslateHandle(std::uintptr_t* phProvider, std::uintptr_t* phKey, std::uintptr_t hLegacyProv, std::uintptr_t hLegacyKey, std::uint32_t dwLegacyKeySpec, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptTranslateHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(phProvider, phKey, hLegacyProv, hLegacyKey, dwLegacyKeySpec, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptUnprotectKey` (ord=107 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnNCryptUnprotectKey = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, void* context, HWND window, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::int32_t value);
[[nodiscard]] inline std::expected<TFnNCryptUnprotectKey, LoadError> ResolveNCryptUnprotectKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptUnprotectKey>(s_cache, ModuleName, "NCryptUnprotectKey");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNCryptUnprotectKey(std::uintptr_t contextValue, std::uintptr_t contextValue2, void* context, HWND window, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::int32_t value) noexcept
{
    const auto fn = ResolveNCryptUnprotectKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, context, window, contextValue3, contextValue4, value);
}
/// @brief Reads the protection rule from an encoded blob and, when requested, recovers the original bytes for an authorized recipient. (ord=108 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B)
using TFnNCryptUnprotectSecret = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_DESCRIPTOR_HANDLE* phDescriptor, DWORD dwFlags, const BYTE* pbProtectedBlob, ULONG cbProtectedBlob, const NCRYPT_ALLOC_PARA* pMemPara, HWND hWnd, BYTE** ppbData, ULONG* pcbData);
[[nodiscard]] inline std::expected<TFnNCryptUnprotectSecret, LoadError> ResolveNCryptUnprotectSecret() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptUnprotectSecret>(s_cache, ModuleName, "NCryptUnprotectSecret");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeNCryptUnprotectSecret(NCRYPT_DESCRIPTOR_HANDLE* phDescriptor, DWORD dwFlags, const BYTE* pbProtectedBlob, ULONG cbProtectedBlob, const NCRYPT_ALLOC_PARA* pMemPara, HWND hWnd, BYTE** ppbData, ULONG* pcbData) noexcept
{
    const auto fn = ResolveNCryptUnprotectSecret();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(phDescriptor, dwFlags, pbProtectedBlob, cbProtectedBlob, pMemPara, hWnd, ppbData, pcbData);
}
/// @brief Dynamic wrapper for `NCryptVerifyClaim` (ord=109 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnNCryptVerifyClaim = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hSubjectKey, std::uintptr_t hAuthorityKey, std::uint32_t dwClaimType, void* pParameterList, std::uint8_t* pbClaimBlob, std::uint32_t cbClaimBlob, void* pOutput, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptVerifyClaim, LoadError> ResolveNCryptVerifyClaim() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptVerifyClaim>(s_cache, ModuleName, "NCryptVerifyClaim");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptVerifyClaim(std::uintptr_t hSubjectKey, std::uintptr_t hAuthorityKey, std::uint32_t dwClaimType, void* pParameterList, std::uint8_t* pbClaimBlob, std::uint32_t cbClaimBlob, void* pOutput, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptVerifyClaim();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSubjectKey, hAuthorityKey, dwClaimType, pParameterList, pbClaimBlob, cbClaimBlob, pOutput, dwFlags);
}
/// @brief Dynamic wrapper for `NCryptVerifySignature` (ord=110 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnNCryptVerifySignature = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, void* pPaddingInfo, std::uint8_t* pbHashValue, std::uint32_t cbHashValue, std::uint8_t* pbSignature, std::uint32_t cbSignature, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnNCryptVerifySignature, LoadError> ResolveNCryptVerifySignature() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNCryptVerifySignature>(s_cache, ModuleName, "NCryptVerifySignature");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNCryptVerifySignature(std::uintptr_t hKey, void* pPaddingInfo, std::uint8_t* pbHashValue, std::uint32_t cbHashValue, std::uint8_t* pbSignature, std::uint32_t cbSignature, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveNCryptVerifySignature();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pPaddingInfo, pbHashValue, cbHashValue, pbSignature, cbSignature, dwFlags);
}
/// @brief Accepts an event and a flags word for a provider change notification. The inspected implementation returns NTE_NOT_SUPPORTED immediately, even for a valid event. No notification is registered. (ord=111 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnSslChangeNotify = SECURITY_STATUS(CBNT_WINAPI*)(HANDLE hEvent, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslChangeNotify, LoadError> ResolveSslChangeNotify() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslChangeNotify>(s_cache, ModuleName, "SslChangeNotify");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslChangeNotify(HANDLE hEvent, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslChangeNotify();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEvent, dwFlags);
}
/// @brief Exact x86 ABI verified via OneCore.Lib:_SslCombineKeys@24. Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=112 | minBuild=26340 | abi=decomp_oracle_verified)
using TFnSslCombineKeys = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint16_t wordValue, std::uintptr_t contextValue, std::uintptr_t contextValue2, void* context, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSslCombineKeys, LoadError> ResolveSslCombineKeys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslCombineKeys>(s_cache, ModuleName, "SslCombineKeys");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslCombineKeys(std::uint32_t* outValue, std::uint16_t wordValue, std::uintptr_t contextValue, std::uintptr_t contextValue2, void* context, std::int32_t value) noexcept
{
    const auto fn = ResolveSslCombineKeys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, wordValue, contextValue, contextValue2, context, value);
}
/// @brief Finishes a client authentication hash using the accumulated handshake transcript, the specified master key and hash algorithm. The result byte count describes the output, not the input transcript. (ord=113 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=32B)
using TFnSslComputeClientAuthHash = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hMasterKey, NCRYPT_HASH_HANDLE hHandshakeHash, LPCWSTR pszAlgId, PBYTE pbOutput, DWORD cbOutput, DWORD* pcbResult, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslComputeClientAuthHash, LoadError> ResolveSslComputeClientAuthHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslComputeClientAuthHash>(s_cache, ModuleName, "SslComputeClientAuthHash");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslComputeClientAuthHash(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hMasterKey, NCRYPT_HASH_HANDLE hHandshakeHash, LPCWSTR pszAlgId, PBYTE pbOutput, DWORD cbOutput, DWORD* pcbResult, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslComputeClientAuthHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, hMasterKey, hHandshakeHash, pszAlgId, pbOutput, cbOutput, pcbResult, dwFlags);
}
/// @brief Requests the EAP key block for an established master key and supplied random values. The caller supplies the output capacity and receives the result length separately. (ord=114 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=32B)
using TFnSslComputeEapKeyBlock = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hMasterKey, PBYTE pbRandoms, DWORD cbRandoms, PBYTE pbOutput, DWORD cbOutput, DWORD* pcbResult, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslComputeEapKeyBlock, LoadError> ResolveSslComputeEapKeyBlock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslComputeEapKeyBlock>(s_cache, ModuleName, "SslComputeEapKeyBlock");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslComputeEapKeyBlock(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hMasterKey, PBYTE pbRandoms, DWORD cbRandoms, PBYTE pbOutput, DWORD cbOutput, DWORD* pcbResult, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslComputeEapKeyBlock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, hMasterKey, pbRandoms, cbRandoms, pbOutput, cbOutput, pcbResult, dwFlags);
}
/// @brief Computes the verification bytes for a Finished message from a handshake hash and a master key. The flags distinguish the endpoint whose transcript is being checked. (ord=115 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnSslComputeFinishedHash = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hMasterKey, NCRYPT_HASH_HANDLE hHandshakeHash, PBYTE pbOutput, DWORD cbOutput, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslComputeFinishedHash, LoadError> ResolveSslComputeFinishedHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslComputeFinishedHash>(s_cache, ModuleName, "SslComputeFinishedHash");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslComputeFinishedHash(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hMasterKey, NCRYPT_HASH_HANDLE hHandshakeHash, PBYTE pbOutput, DWORD cbOutput, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslComputeFinishedHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, hMasterKey, hHandshakeHash, pbOutput, cbOutput, dwFlags);
}
/// @brief CNG SSL provider vtable dispatch + SysWOW64 ret 0x1C (28B stdcall). (ord=116 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnSslComputeSessionHash = std::int32_t(CBNT_WINAPI*)(std::uintptr_t sslProvider, std::uintptr_t masterKey, std::uintptr_t handshakeHash, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t* resultBytes, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSslComputeSessionHash, LoadError> ResolveSslComputeSessionHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslComputeSessionHash>(s_cache, ModuleName, "SslComputeSessionHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslComputeSessionHash(std::uintptr_t sslProvider, std::uintptr_t masterKey, std::uintptr_t handshakeHash, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t* resultBytes, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSslComputeSessionHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sslProvider, masterKey, handshakeHash, output, outputBytes, resultBytes, flags);
}
/// @brief Creates a hash object for client authentication. The protocol, cipher suite and algorithm identifier determine the transcript hash. Release a successful handle with SslFreeObject. (ord=117 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B)
using TFnSslCreateClientAuthHash = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_HASH_HANDLE* phHandshakeHash, DWORD dwProtocol, DWORD dwCipherSuite, LPCWSTR pszHashAlgId, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslCreateClientAuthHash, LoadError> ResolveSslCreateClientAuthHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslCreateClientAuthHash>(s_cache, ModuleName, "SslCreateClientAuthHash");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslCreateClientAuthHash(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_HASH_HANDLE* phHandshakeHash, DWORD dwProtocol, DWORD dwCipherSuite, LPCWSTR pszHashAlgId, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslCreateClientAuthHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, phHandshakeHash, dwProtocol, dwCipherSuite, pszHashAlgId, dwFlags);
}
/// @brief Requests an ephemeral key for a protocol and cipher suite. The requested key type, bit length and provider parameters must be compatible. The caller owns the returned key handle. (ord=118 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B)
using TFnSslCreateEphemeralKey = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE* phEphemeralKey, DWORD dwProtocol, DWORD dwCipherSuite, DWORD dwKeyType, DWORD dwKeyBitLen, PBYTE pbParams, DWORD cbParams, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslCreateEphemeralKey, LoadError> ResolveSslCreateEphemeralKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslCreateEphemeralKey>(s_cache, ModuleName, "SslCreateEphemeralKey");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslCreateEphemeralKey(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE* phEphemeralKey, DWORD dwProtocol, DWORD dwCipherSuite, DWORD dwKeyType, DWORD dwKeyBitLen, PBYTE pbParams, DWORD cbParams, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslCreateEphemeralKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, phEphemeralKey, dwProtocol, dwCipherSuite, dwKeyType, dwKeyBitLen, pbParams, cbParams, dwFlags);
}
/// @brief Starts a transcript for the selected protocol and cipher suite. Pass the returned handle to SslHashHandshake to record messages and to SslFreeObject when the transcript is no longer needed. (ord=119 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B)
using TFnSslCreateHandshakeHash = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_HASH_HANDLE* phHandshakeHash, DWORD dwProtocol, DWORD dwCipherSuite, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslCreateHandshakeHash, LoadError> ResolveSslCreateHandshakeHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslCreateHandshakeHash>(s_cache, ModuleName, "SslCreateHandshakeHash");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslCreateHandshakeHash(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_HASH_HANDLE* phHandshakeHash, DWORD dwProtocol, DWORD dwCipherSuite, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslCreateHandshakeHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, phHandshakeHash, dwProtocol, dwCipherSuite, dwFlags);
}
/// @brief Drops one reference acquired on a protocol provider. Balance each successful increment and keep the original provider handle alive until all users have finished. (ord=120 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnSslDecrementProviderReferenceCount = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider);
[[nodiscard]] inline std::expected<TFnSslDecrementProviderReferenceCount, LoadError> ResolveSslDecrementProviderReferenceCount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslDecrementProviderReferenceCount>(s_cache, ModuleName, "SslDecrementProviderReferenceCount");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslDecrementProviderReferenceCount(NCRYPT_PROV_HANDLE hSslProvider) noexcept
{
    const auto fn = ResolveSslDecrementProviderReferenceCount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider);
}
/// @brief Processes one incoming protocol record with the read key and sequence number. The output count describes the recovered record bytes. Treat the output as invalid on a failing status. (ord=121 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=40B)
using TFnSslDecryptPacket = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hKey, PBYTE* pbInput, DWORD cbInput, PBYTE pbOutput, DWORD cbOutput, DWORD* pcbResult, ULONGLONG sequenceNumber, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslDecryptPacket, LoadError> ResolveSslDecryptPacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslDecryptPacket>(s_cache, ModuleName, "SslDecryptPacket");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslDecryptPacket(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hKey, PBYTE* pbInput, DWORD cbInput, PBYTE pbOutput, DWORD cbOutput, DWORD* pcbResult, ULONGLONG sequenceNumber, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslDecryptPacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, hKey, pbInput, cbInput, pbOutput, cbOutput, pcbResult, sequenceNumber, dwFlags);
}
/// @brief Dynamic wrapper for `SslDeriveSessionTicketKey` (ord=122 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnSslDeriveSessionTicketKey = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t flags, std::uintptr_t contextValue, std::uint32_t flags2, std::uintptr_t contextValue2, std::int32_t value, void* context, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnSslDeriveSessionTicketKey, LoadError> ResolveSslDeriveSessionTicketKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslDeriveSessionTicketKey>(s_cache, ModuleName, "SslDeriveSessionTicketKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslDeriveSessionTicketKey(std::uint32_t* outValue, std::uint32_t flags, std::uintptr_t contextValue, std::uint32_t flags2, std::uintptr_t contextValue2, std::int32_t value, void* context, std::int32_t value2) noexcept
{
    const auto fn = ResolveSslDeriveSessionTicketKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, flags, contextValue, flags2, contextValue2, value, context, value2);
}
/// @brief CNG SSL provider vtable dispatch + SysWOW64 ret 0x10 (16B stdcall). (ord=123 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnSslDuplicateTranscriptHash = std::int32_t(CBNT_WINAPI*)(std::uintptr_t sslProvider, std::uintptr_t sourceHash, std::uintptr_t* outDuplicateHash, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSslDuplicateTranscriptHash, LoadError> ResolveSslDuplicateTranscriptHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslDuplicateTranscriptHash>(s_cache, ModuleName, "SslDuplicateTranscriptHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslDuplicateTranscriptHash(std::uintptr_t sslProvider, std::uintptr_t sourceHash, std::uintptr_t* outDuplicateHash, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSslDuplicateTranscriptHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sslProvider, sourceHash, outDuplicateHash, flags);
}
/// @brief Produces one protocol record for the supplied write key, content type and sequence number. The result count includes the record data written by the provider. (ord=124 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=44B)
using TFnSslEncryptPacket = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hKey, PBYTE* pbInput, DWORD cbInput, PBYTE pbOutput, DWORD cbOutput, DWORD* pcbResult, ULONGLONG sequenceNumber, DWORD dwContentType, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslEncryptPacket, LoadError> ResolveSslEncryptPacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslEncryptPacket>(s_cache, ModuleName, "SslEncryptPacket");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslEncryptPacket(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hKey, PBYTE* pbInput, DWORD cbInput, PBYTE pbOutput, DWORD cbOutput, DWORD* pcbResult, ULONGLONG sequenceNumber, DWORD dwContentType, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslEncryptPacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, hKey, pbInput, cbInput, pbOutput, cbOutput, pcbResult, sequenceNumber, dwContentType, dwFlags);
}
/// @brief Advances a provider's list of cipher suites. A null enumeration state starts the list. Keep the state between calls and release the returned suite and state with SslFreeBuffer. (ord=125 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B)
using TFnSslEnumCipherSuites = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hPrivateKey, NCRYPT_SSL_CIPHER_SUITE** ppCipherSuite, PVOID* ppEnumState, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslEnumCipherSuites, LoadError> ResolveSslEnumCipherSuites() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslEnumCipherSuites>(s_cache, ModuleName, "SslEnumCipherSuites");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslEnumCipherSuites(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hPrivateKey, NCRYPT_SSL_CIPHER_SUITE** ppCipherSuite, PVOID* ppEnumState, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslEnumCipherSuites();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, hPrivateKey, ppCipherSuite, ppEnumState, dwFlags);
}
/// @brief Dynamic wrapper for `SslEnumCipherSuitesEx` (ord=126 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSslEnumCipherSuitesEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uintptr_t contextValue, std::uint64_t* outQword, std::uint64_t* outQword2, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSslEnumCipherSuitesEx, LoadError> ResolveSslEnumCipherSuitesEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslEnumCipherSuitesEx>(s_cache, ModuleName, "SslEnumCipherSuitesEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslEnumCipherSuitesEx(std::uint32_t* outValue, std::uintptr_t contextValue, std::uint64_t* outQword, std::uint64_t* outQword2, std::int32_t value) noexcept
{
    const auto fn = ResolveSslEnumCipherSuitesEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, contextValue, outQword, outQword2, value);
}
/// @brief CNG SSL provider vtable dispatch + SysWOW64 ret 0x10 (16B stdcall). (ord=127 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnSslEnumEccCurves = std::int32_t(CBNT_WINAPI*)(std::uintptr_t sslProvider, std::uint32_t* outCurveCount, void** outCurves, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSslEnumEccCurves, LoadError> ResolveSslEnumEccCurves() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslEnumEccCurves>(s_cache, ModuleName, "SslEnumEccCurves");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslEnumEccCurves(std::uintptr_t sslProvider, std::uint32_t* outCurveCount, void** outCurves, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSslEnumEccCurves();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sslProvider, outCurveCount, outCurves, flags);
}
/// @brief CNG SSL provider vtable[52] dispatch (16B stdcall, Build 26340 ncrypt.dll). (ord=128 | minBuild=26340 | abi=manual_oracle_verified)
using TFnSslEnumGroups = std::int32_t(CBNT_WINAPI*)(std::uintptr_t sslProvider, void** outGroups, std::uint32_t* outGroupCount, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSslEnumGroups, LoadError> ResolveSslEnumGroups() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslEnumGroups>(s_cache, ModuleName, "SslEnumGroups");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslEnumGroups(std::uintptr_t sslProvider, void** outGroups, std::uint32_t* outGroupCount, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSslEnumGroups();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sslProvider, outGroups, outGroupCount, flags);
}
/// @brief Enumerates installed protocol providers and returns the element count and a provider-allocated array of names. Release the array once with SslFreeBuffer. (ord=129 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B)
using TFnSslEnumProtocolProviders = SECURITY_STATUS(CBNT_WINAPI*)(DWORD* pdwProviderCount, NCryptProviderName** ppProviderList, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslEnumProtocolProviders, LoadError> ResolveSslEnumProtocolProviders() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslEnumProtocolProviders>(s_cache, ModuleName, "SslEnumProtocolProviders");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslEnumProtocolProviders(DWORD* pdwProviderCount, NCryptProviderName** ppProviderList, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslEnumProtocolProviders();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdwProviderCount, ppProviderList, dwFlags);
}
/// @brief Dynamic wrapper for `SslExpandBinderKey` (ord=130 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSslExpandBinderKey = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSslExpandBinderKey, LoadError> ResolveSslExpandBinderKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslExpandBinderKey>(s_cache, ModuleName, "SslExpandBinderKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslExpandBinderKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveSslExpandBinderKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outValue2, outQword, contextValue, value);
}
/// @brief Dynamic wrapper for `SslExpandExporterMasterKey` (ord=131 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnSslExpandExporterMasterKey = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSslExpandExporterMasterKey, LoadError> ResolveSslExpandExporterMasterKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslExpandExporterMasterKey>(s_cache, ModuleName, "SslExpandExporterMasterKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslExpandExporterMasterKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveSslExpandExporterMasterKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outValue2, outValue3, outQword, contextValue, value);
}
/// @brief Dynamic wrapper for `SslExpandNextGenTrafficKey` (ord=132 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSslExpandNextGenTrafficKey = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uintptr_t contextValue, void* context, std::uintptr_t contextValue2, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSslExpandNextGenTrafficKey, LoadError> ResolveSslExpandNextGenTrafficKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslExpandNextGenTrafficKey>(s_cache, ModuleName, "SslExpandNextGenTrafficKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslExpandNextGenTrafficKey(std::uint32_t* outValue, std::uintptr_t contextValue, void* context, std::uintptr_t contextValue2, std::int32_t value) noexcept
{
    const auto fn = ResolveSslExpandNextGenTrafficKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, contextValue, context, contextValue2, value);
}
/// @brief Dynamic wrapper for `SslExpandPreSharedKey` (ord=133 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnSslExpandPreSharedKey = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t* outValue2, std::uintptr_t contextValue, std::uint32_t flags, std::uint64_t* outQword, std::uintptr_t contextValue2, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSslExpandPreSharedKey, LoadError> ResolveSslExpandPreSharedKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslExpandPreSharedKey>(s_cache, ModuleName, "SslExpandPreSharedKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslExpandPreSharedKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uintptr_t contextValue, std::uint32_t flags, std::uint64_t* outQword, std::uintptr_t contextValue2, std::int32_t value) noexcept
{
    const auto fn = ResolveSslExpandPreSharedKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outValue2, contextValue, flags, outQword, contextValue2, value);
}
/// @brief Dynamic wrapper for `SslExpandResumptionMasterKey` (ord=134 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnSslExpandResumptionMasterKey = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSslExpandResumptionMasterKey, LoadError> ResolveSslExpandResumptionMasterKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslExpandResumptionMasterKey>(s_cache, ModuleName, "SslExpandResumptionMasterKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslExpandResumptionMasterKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveSslExpandResumptionMasterKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outValue2, outValue3, outQword, contextValue, value);
}
/// @brief Dynamic wrapper for `SslExpandTrafficKeys` (ord=135 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnSslExpandTrafficKeys = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint64_t* outQword, std::uint64_t* outQword2, std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSslExpandTrafficKeys, LoadError> ResolveSslExpandTrafficKeys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslExpandTrafficKeys>(s_cache, ModuleName, "SslExpandTrafficKeys");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslExpandTrafficKeys(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint64_t* outQword, std::uint64_t* outQword2, std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveSslExpandTrafficKeys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outValue2, outValue3, outQword, outQword2, contextValue, value);
}
/// @brief Dynamic wrapper for `SslExpandWriteKey` (ord=136 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSslExpandWriteKey = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSslExpandWriteKey, LoadError> ResolveSslExpandWriteKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslExpandWriteKey>(s_cache, ModuleName, "SslExpandWriteKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslExpandWriteKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveSslExpandWriteKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outValue2, outQword, contextValue, value);
}
/// @brief Asks the protocol provider for a key blob in the requested format. The result length supports a capacity query before allocating the destination. (ord=137 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnSslExportKey = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hKey, LPCWSTR pszBlobType, PBYTE pbOutput, DWORD cbOutput, DWORD* pcbResult, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslExportKey, LoadError> ResolveSslExportKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslExportKey>(s_cache, ModuleName, "SslExportKey");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslExportKey(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hKey, LPCWSTR pszBlobType, PBYTE pbOutput, DWORD cbOutput, DWORD* pcbResult, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslExportKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, hKey, pszBlobType, pbOutput, cbOutput, pcbResult, dwFlags);
}
/// @brief Requests protocol-specific output for a session using the label, random values and optional context. The requested output size is expressed in bytes. (ord=138 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=40B)
using TFnSslExportKeyingMaterial = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hMasterKey, PCHAR sLabel, PBYTE pbRandoms, DWORD cbRandoms, PBYTE pbContextValue, WORD cbContextValue, PBYTE pbOutput, DWORD cbOutput, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslExportKeyingMaterial, LoadError> ResolveSslExportKeyingMaterial() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslExportKeyingMaterial>(s_cache, ModuleName, "SslExportKeyingMaterial");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslExportKeyingMaterial(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hMasterKey, PCHAR sLabel, PBYTE pbRandoms, DWORD cbRandoms, PBYTE pbContextValue, WORD cbContextValue, PBYTE pbOutput, DWORD cbOutput, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslExportKeyingMaterial();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, hMasterKey, sLabel, pbRandoms, cbRandoms, pbContextValue, cbContextValue, pbOutput, cbOutput, dwFlags);
}
/// @brief Dynamic wrapper for `SslExtractEarlyKey` (ord=139 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnSslExtractEarlyKey = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint64_t* outQword, std::uint32_t flags, std::uint8_t* outputBytes, std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSslExtractEarlyKey, LoadError> ResolveSslExtractEarlyKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslExtractEarlyKey>(s_cache, ModuleName, "SslExtractEarlyKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslExtractEarlyKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint64_t* outQword, std::uint32_t flags, std::uint8_t* outputBytes, std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveSslExtractEarlyKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outValue2, outQword, flags, outputBytes, contextValue, value);
}
/// @brief Dynamic wrapper for `SslExtractHandshakeKey` (ord=140 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnSslExtractHandshakeKey = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint32_t* outValue4, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSslExtractHandshakeKey, LoadError> ResolveSslExtractHandshakeKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslExtractHandshakeKey>(s_cache, ModuleName, "SslExtractHandshakeKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslExtractHandshakeKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint32_t* outValue4, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveSslExtractHandshakeKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outValue2, outValue3, outValue4, outQword, contextValue, value);
}
/// @brief Dynamic wrapper for `SslExtractMasterKey` (ord=141 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSslExtractMasterKey = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSslExtractMasterKey, LoadError> ResolveSslExtractMasterKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslExtractMasterKey>(s_cache, ModuleName, "SslExtractMasterKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslExtractMasterKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveSslExtractMasterKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outValue2, outQword, contextValue, value);
}
/// @brief Releases memory that the protocol provider allocated for an enumeration or property query. A pointer must come from the matching provider API. It cannot be reused after a successful release. (ord=142 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B)
using TFnSslFreeBuffer = SECURITY_STATUS(CBNT_WINAPI*)(PVOID pvInput);
[[nodiscard]] inline std::expected<TFnSslFreeBuffer, LoadError> ResolveSslFreeBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslFreeBuffer>(s_cache, ModuleName, "SslFreeBuffer");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslFreeBuffer(PVOID pvInput) noexcept
{
    const auto fn = ResolveSslFreeBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvInput);
}
/// @brief Releases a handle returned by a protocol provider, including a provider, key or transcript hash. A successful release ends the caller's ownership of that handle. (ord=143 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B)
using TFnSslFreeObject = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_HANDLE hObject, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslFreeObject, LoadError> ResolveSslFreeObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslFreeObject>(s_cache, ModuleName, "SslFreeObject");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslFreeObject(NCRYPT_HANDLE hObject, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslFreeObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hObject, dwFlags);
}
/// @brief Asks a protocol provider to create the session master key from the supplied protocol, suite and key parameters. It returns a handle separately from any output message bytes. (ord=144 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=44B)
using TFnSslGenerateMasterKey = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hPrivateKey, NCRYPT_KEY_HANDLE hPublicKey, NCRYPT_KEY_HANDLE* phMasterKey, DWORD dwProtocol, DWORD dwCipherSuite, PNCryptBufferDesc pParameterList, PBYTE pbOutput, DWORD cbOutput, DWORD* pcbResult, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslGenerateMasterKey, LoadError> ResolveSslGenerateMasterKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslGenerateMasterKey>(s_cache, ModuleName, "SslGenerateMasterKey");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslGenerateMasterKey(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hPrivateKey, NCRYPT_KEY_HANDLE hPublicKey, NCRYPT_KEY_HANDLE* phMasterKey, DWORD dwProtocol, DWORD dwCipherSuite, PNCryptBufferDesc pParameterList, PBYTE pbOutput, DWORD cbOutput, DWORD* pcbResult, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslGenerateMasterKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, hPrivateKey, hPublicKey, phMasterKey, dwProtocol, dwCipherSuite, pParameterList, pbOutput, cbOutput, pcbResult, dwFlags);
}
/// @brief Dynamic wrapper for `SslGeneratePreMasterKey` (ord=145 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=40B).
using TFnSslGeneratePreMasterKey = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uintptr_t contextValue, void* context, std::uint32_t flags, std::uint8_t* outputBytes, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::int32_t value, std::uintptr_t contextValue4, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnSslGeneratePreMasterKey, LoadError> ResolveSslGeneratePreMasterKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslGeneratePreMasterKey>(s_cache, ModuleName, "SslGeneratePreMasterKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslGeneratePreMasterKey(std::uint32_t* outValue, std::uintptr_t contextValue, void* context, std::uint32_t flags, std::uint8_t* outputBytes, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::int32_t value, std::uintptr_t contextValue4, std::int32_t value2) noexcept
{
    const auto fn = ResolveSslGeneratePreMasterKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, contextValue, context, flags, outputBytes, contextValue2, contextValue3, value, contextValue4, value2);
}
/// @brief Creates the pair of session handles associated with a master key and protocol parameters. The read and write handles have distinct roles and both require cleanup. (ord=146 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B)
using TFnSslGenerateSessionKeys = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hMasterKey, NCRYPT_KEY_HANDLE* phReadKey, NCRYPT_KEY_HANDLE* phWriteKey, PNCryptBufferDesc pParameterList, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslGenerateSessionKeys, LoadError> ResolveSslGenerateSessionKeys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslGenerateSessionKeys>(s_cache, ModuleName, "SslGenerateSessionKeys");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslGenerateSessionKeys(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hMasterKey, NCRYPT_KEY_HANDLE* phReadKey, NCRYPT_KEY_HANDLE* phWriteKey, PNCryptBufferDesc pParameterList, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslGenerateSessionKeys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, hMasterKey, phReadKey, phWriteKey, pParameterList, dwFlags);
}
/// @brief Returns the Unicode algorithm identifier used by the cipher suite's pseudorandom function. The protocol and key type participate in the lookup. (ord=147 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnSslGetCipherSuitePRFHashAlgorithm = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, DWORD dwProtocol, DWORD dwCipherSuite, DWORD dwKeyType, WCHAR* szPRFHash, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslGetCipherSuitePRFHashAlgorithm, LoadError> ResolveSslGetCipherSuitePRFHashAlgorithm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslGetCipherSuitePRFHashAlgorithm>(s_cache, ModuleName, "SslGetCipherSuitePRFHashAlgorithm");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslGetCipherSuitePRFHashAlgorithm(NCRYPT_PROV_HANDLE hSslProvider, DWORD dwProtocol, DWORD dwCipherSuite, DWORD dwKeyType, WCHAR* szPRFHash, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslGetCipherSuitePRFHashAlgorithm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, dwProtocol, dwCipherSuite, dwKeyType, szPRFHash, dwFlags);
}
/// @brief Reads a named property of a protocol key. The property name selects the result format and the size output reports its length in bytes. (ord=148 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnSslGetKeyProperty = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_KEY_HANDLE hKey, LPCWSTR pszProperty, PBYTE ppbOutput, DWORD* pcbOutput, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslGetKeyProperty, LoadError> ResolveSslGetKeyProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslGetKeyProperty>(s_cache, ModuleName, "SslGetKeyProperty");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslGetKeyProperty(NCRYPT_KEY_HANDLE hKey, LPCWSTR pszProperty, PBYTE ppbOutput, DWORD* pcbOutput, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslGetKeyProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pszProperty, ppbOutput, pcbOutput, dwFlags);
}
/// @brief Looks up a property on a provider handle. Properties that return a sequence use the enumeration state to continue from the previous result. (ord=149 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B)
using TFnSslGetProviderProperty = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, LPCWSTR pszProperty, PBYTE ppbOutput, DWORD* pcbOutput, PVOID* ppEnumState, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslGetProviderProperty, LoadError> ResolveSslGetProviderProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslGetProviderProperty>(s_cache, ModuleName, "SslGetProviderProperty");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslGetProviderProperty(NCRYPT_PROV_HANDLE hSslProvider, LPCWSTR pszProperty, PBYTE ppbOutput, DWORD* pcbOutput, PVOID* ppEnumState, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslGetProviderProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, pszProperty, ppbOutput, pcbOutput, ppEnumState, dwFlags);
}
/// @brief CNG SSL provider vtable[48] dispatch (16B stdcall). (ord=150 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnSslGetSessionTicketProtectionHeaderSize = std::int32_t(CBNT_WINAPI*)(std::uintptr_t sslProvider, std::uintptr_t key, std::uint32_t* outHeaderBytes, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSslGetSessionTicketProtectionHeaderSize, LoadError> ResolveSslGetSessionTicketProtectionHeaderSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslGetSessionTicketProtectionHeaderSize>(s_cache, ModuleName, "SslGetSessionTicketProtectionHeaderSize");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslGetSessionTicketProtectionHeaderSize(std::uintptr_t sslProvider, std::uintptr_t key, std::uint32_t* outHeaderBytes, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSslGetSessionTicketProtectionHeaderSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sslProvider, key, outHeaderBytes, flags);
}
/// @brief Adds the specified number of message bytes to a handshake hash. Repeated successful calls extend the same transcript in call order. (ord=151 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnSslHashHandshake = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_HASH_HANDLE hHandshakeHash, PBYTE pbInput, DWORD cbInput, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslHashHandshake, LoadError> ResolveSslHashHandshake() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslHashHandshake>(s_cache, ModuleName, "SslHashHandshake");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslHashHandshake(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_HASH_HANDLE hHandshakeHash, PBYTE pbInput, DWORD cbInput, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslHashHandshake();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, hHandshakeHash, pbInput, cbInput, dwFlags);
}
/// @brief Creates a provider key object from an input blob in a named format. The caller keeps ownership of the input bytes and releases the returned handle with SslFreeObject. (ord=152 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B)
using TFnSslImportKey = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE* phKey, LPCWSTR pszBlobType, PBYTE pbKeyBlob, DWORD cbKeyBlob, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslImportKey, LoadError> ResolveSslImportKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslImportKey>(s_cache, ModuleName, "SslImportKey");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslImportKey(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE* phKey, LPCWSTR pszBlobType, PBYTE pbKeyBlob, DWORD cbKeyBlob, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslImportKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, phKey, pszBlobType, pbKeyBlob, cbKeyBlob, dwFlags);
}
/// @brief Imports a protocol master key using the provider, private key, selected suite and encrypted input. A successful call returns a separate master-key handle. (ord=153 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B)
using TFnSslImportMasterKey = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hPrivateKey, NCRYPT_KEY_HANDLE* phMasterKey, DWORD dwProtocol, DWORD dwCipherSuite, PNCryptBufferDesc pParameterList, PBYTE pbEncryptedKey, DWORD cbEncryptedKey, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslImportMasterKey, LoadError> ResolveSslImportMasterKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslImportMasterKey>(s_cache, ModuleName, "SslImportMasterKey");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslImportMasterKey(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hPrivateKey, NCRYPT_KEY_HANDLE* phMasterKey, DWORD dwProtocol, DWORD dwCipherSuite, PNCryptBufferDesc pParameterList, PBYTE pbEncryptedKey, DWORD cbEncryptedKey, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslImportMasterKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, hPrivateKey, phMasterKey, dwProtocol, dwCipherSuite, pParameterList, pbEncryptedKey, cbEncryptedKey, dwFlags);
}
/// @brief Retains an open provider across another use. Match a successful call with SslDecrementProviderReferenceCount before releasing the original handle. (ord=154 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B)
using TFnSslIncrementProviderReferenceCount = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider);
[[nodiscard]] inline std::expected<TFnSslIncrementProviderReferenceCount, LoadError> ResolveSslIncrementProviderReferenceCount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslIncrementProviderReferenceCount>(s_cache, ModuleName, "SslIncrementProviderReferenceCount");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslIncrementProviderReferenceCount(NCRYPT_PROV_HANDLE hSslProvider) noexcept
{
    const auto fn = ResolveSslIncrementProviderReferenceCount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider);
}
/// @brief Looks up the record sizes associated with a protocol, cipher suite and key type. The caller supplies storage and its byte length for the result structure. (ord=155 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B)
using TFnSslLookupCipherLengths = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, DWORD dwProtocol, DWORD dwCipherSuite, DWORD dwKeyType, NCRYPT_SSL_CIPHER_LENGTHS* pCipherLengths, DWORD cbCipherLengths, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslLookupCipherLengths, LoadError> ResolveSslLookupCipherLengths() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslLookupCipherLengths>(s_cache, ModuleName, "SslLookupCipherLengths");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslLookupCipherLengths(NCRYPT_PROV_HANDLE hSslProvider, DWORD dwProtocol, DWORD dwCipherSuite, DWORD dwKeyType, NCRYPT_SSL_CIPHER_LENGTHS* pCipherLengths, DWORD cbCipherLengths, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslLookupCipherLengths();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, dwProtocol, dwCipherSuite, dwKeyType, pCipherLengths, cbCipherLengths, dwFlags);
}
/// @brief Writes the provider's description of the selected protocol, cipher suite and key type into caller-owned storage. This lookup does not advance an enumeration. (ord=156 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B)
using TFnSslLookupCipherSuiteInfo = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, DWORD dwProtocol, DWORD dwCipherSuite, DWORD dwKeyType, NCRYPT_SSL_CIPHER_SUITE* pCipherSuite, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslLookupCipherSuiteInfo, LoadError> ResolveSslLookupCipherSuiteInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslLookupCipherSuiteInfo>(s_cache, ModuleName, "SslLookupCipherSuiteInfo");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslLookupCipherSuiteInfo(NCRYPT_PROV_HANDLE hSslProvider, DWORD dwProtocol, DWORD dwCipherSuite, DWORD dwKeyType, NCRYPT_SSL_CIPHER_SUITE* pCipherSuite, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslLookupCipherSuiteInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, dwProtocol, dwCipherSuite, dwKeyType, pCipherSuite, dwFlags);
}
/// @brief Opens the private key associated with a supplied certificate context through the selected provider. The certificate is borrowed and the resulting handle belongs to the caller. (ord=157 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B)
using TFnSslOpenPrivateKey = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE* phPrivateKey, PCCERT_CONTEXT pCertContext, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslOpenPrivateKey, LoadError> ResolveSslOpenPrivateKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslOpenPrivateKey>(s_cache, ModuleName, "SslOpenPrivateKey");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslOpenPrivateKey(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE* phPrivateKey, PCCERT_CONTEXT pCertContext, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslOpenPrivateKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, phPrivateKey, pCertContext, dwFlags);
}
/// @brief Opens the named protocol provider. On success, the output holds a reference to the provider and must eventually be released with SslFreeObject. The reserved flags must be zero. (ord=158 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B)
using TFnSslOpenProvider = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE* phSslProvider, LPCWSTR pszProviderName, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslOpenProvider, LoadError> ResolveSslOpenProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslOpenProvider>(s_cache, ModuleName, "SslOpenProvider");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslOpenProvider(NCRYPT_PROV_HANDLE* phSslProvider, LPCWSTR pszProviderName, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslOpenProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(phSslProvider, pszProviderName, dwFlags);
}
/// @brief CNG SSL provider vtable[49] dispatch (28B stdcall). (ord=159 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnSslProtectSessionTicket = std::int32_t(CBNT_WINAPI*)(std::uintptr_t sslProvider, std::uintptr_t key, const std::uint8_t* input, std::uint32_t inputBytes, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t* resultBytes);
[[nodiscard]] inline std::expected<TFnSslProtectSessionTicket, LoadError> ResolveSslProtectSessionTicket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslProtectSessionTicket>(s_cache, ModuleName, "SslProtectSessionTicket");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslProtectSessionTicket(std::uintptr_t sslProvider, std::uintptr_t key, const std::uint8_t* input, std::uint32_t inputBytes, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t* resultBytes) noexcept
{
    const auto fn = ResolveSslProtectSessionTicket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sslProvider, key, input, inputBytes, output, outputBytes, resultBytes);
}
/// @brief Asks the provider to sign an existing hash value. The input length describes the digest and the separate result length describes the signature. (ord=160 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=32B)
using TFnSslSignHash = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hPrivateKey, PBYTE pbHashValue, DWORD cbHashValue, PBYTE pbSignature, DWORD cbSignature, DWORD* pcbResult, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslSignHash, LoadError> ResolveSslSignHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslSignHash>(s_cache, ModuleName, "SslSignHash");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslSignHash(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hPrivateKey, PBYTE pbHashValue, DWORD cbHashValue, PBYTE pbSignature, DWORD cbSignature, DWORD* pcbResult, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslSignHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, hPrivateKey, pbHashValue, cbHashValue, pbSignature, cbSignature, pcbResult, dwFlags);
}
/// @brief CNG SSL provider vtable[50] dispatch (28B stdcall). (ord=161 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnSslUnprotectSessionTicket = std::int32_t(CBNT_WINAPI*)(std::uintptr_t sslProvider, std::uintptr_t key, const std::uint8_t* input, std::uint32_t inputBytes, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t* resultBytes);
[[nodiscard]] inline std::expected<TFnSslUnprotectSessionTicket, LoadError> ResolveSslUnprotectSessionTicket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslUnprotectSessionTicket>(s_cache, ModuleName, "SslUnprotectSessionTicket");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSslUnprotectSessionTicket(std::uintptr_t sslProvider, std::uintptr_t key, const std::uint8_t* input, std::uint32_t inputBytes, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t* resultBytes) noexcept
{
    const auto fn = ResolveSslUnprotectSessionTicket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sslProvider, key, input, inputBytes, output, outputBytes, resultBytes);
}
/// @brief Checks the supplied signature over an existing digest with the supplied public key. Success is reported by the returned status and no output buffer is needed. (ord=162 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnSslVerifySignature = SECURITY_STATUS(CBNT_WINAPI*)(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hPublicKey, PBYTE pbHashValue, DWORD cbHashValue, PBYTE pbSignature, DWORD cbSignature, DWORD dwFlags);
[[nodiscard]] inline std::expected<TFnSslVerifySignature, LoadError> ResolveSslVerifySignature() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSslVerifySignature>(s_cache, ModuleName, "SslVerifySignature");
}
[[nodiscard]] inline std::expected<SECURITY_STATUS, LoadError> InvokeSslVerifySignature(NCRYPT_PROV_HANDLE hSslProvider, NCRYPT_KEY_HANDLE hPublicKey, PBYTE pbHashValue, DWORD cbHashValue, PBYTE pbSignature, DWORD cbSignature, DWORD dwFlags) noexcept
{
    const auto fn = ResolveSslVerifySignature();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSslProvider, hPublicKey, pbHashValue, cbHashValue, pbSignature, cbSignature, dwFlags);
}
} // namespace CbNt::Layers::NCrypt
// clang-format on
