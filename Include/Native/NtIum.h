#pragma once

/// @file NtIum.h
/// @brief Macro-free ISO C++23 VTL1 Isolated User Mode (IUM) trustlet & Secure Kernel Code
///        Integrity (`skci.dll`) clean-room catalog for Windows 11 Build 10.0.26340.10032 (x64).
/// @note Covers 100% of retail PE exports across four VTL1 binaries (91 total exports):
///       - `iumdll.dll`:   25 VTL1 trustlet syscall stubs (`0x08000000`-`0x08000018`, 25/25 matched to `securekernel.pdb`)
///       - `iumbase.dll`:  37 VTL1 trustlet Win32 base APIs (37/37 PDB-verified)
///       - `iumcrypt.dll`: 10 VTL1 trustlet crypto APIs (10/10 PDB-verified, 10/10 typed via `wincrypt.h` parity)
///       - `skci.dll`:     19 VTL1 Secure Kernel Code Integrity APIs (19/19 PDB-verified)
/// @warning VTL1 trustlet / Isolated User Mode (`iumdll`, `iumbase`, `iumcrypt`) and VTL1 kernel
///          (`skci.dll`) reference interfaces. Trustlet syscalls (`0x080000XX`) require a VTL1
///          trustlet process context and are NOT callable from VTL0 Ring 3.

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

#if !defined(CBNT_NTAPI)
    #define CBNT_NTAPI __stdcall
#endif

#include "NtMacroGuardPush.inc"

namespace CbNt::Native
{
/// @brief Read-only descriptor for one VTL1 trustlet syscall exported by `iumdll.dll`.
struct IumSyscallDescriptor
{
    std::uint32_t ssn{ 0U };
    std::uint16_t ordinal{ 0U };
    std::string_view name{};
    std::uint32_t iumdllRva{ 0U };
    std::string_view secureKernelHandler{};
    std::uint32_t secureKernelRva{ 0U };
    std::int32_t arity{ -1 };
    bool isPdbVerified{ false };
    bool isHandlerPdbVerified{ false };
};

/// @brief Read-only descriptor for one VTL1 export (`iumbase.dll`, `iumcrypt.dll`, or `skci.dll`).
struct IumExportDescriptor
{
    std::uint16_t ordinal{ 0U };
    std::string_view name{};
    std::uint32_t rva{ 0U };
    std::int32_t arity{ -1 };
    bool isPdbVerified{ false };
    std::string_view relatedSymbol{};
};

/// @brief Typed calling-convention-verified function pointers for all 10 `iumcrypt.dll` exports.
namespace IumCrypt
{
/// @brief SDK `wincrypt.h` (`crypt32!CryptEncodeObject`) 1:1 VTL1 trustlet typedef for `iumcrypt!iumCryptEncodeObject`.
using TFniumCryptEncodeObject = std::int32_t(CBNT_NTAPI*)(std::uint32_t dwCertEncodingType, const char* structType, const void* pvStructInfo, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded);
/// @brief SDK `wincrypt.h` (`crypt32!CryptEncodeObjectEx`) 1:1 VTL1 trustlet typedef for `iumcrypt!iumCryptEncodeObjectEx`.
using TFniumCryptEncodeObjectEx = std::int32_t(CBNT_NTAPI*)(std::uint32_t dwCertEncodingType, const char* structType, const void* pvStructInfo, std::uint32_t dwFlags, const void* pEncodePara, void* pvEncoded, std::uint32_t* pcbEncoded);
/// @brief SDK `wincrypt.h` (`crypt32!CryptExportPublicKeyInfoFromBCryptKeyHandle`) 1:1 VTL1 trustlet typedef for `iumcrypt!iumCryptExportPublicKeyInfoFromBCryptKeyHandle`.
using TFniumCryptExportPublicKeyInfoFromBCryptKeyHandle = std::int32_t(CBNT_NTAPI*)(void* hBCryptKey, std::uint32_t dwCertEncodingType, char* pszPublicKeyObjId, std::uint32_t dwFlags, void* pvAuxInfo, void* pInfo, std::uint32_t* pcbInfo);
/// @brief SDK `wincrypt.h` (`crypt32!CryptFindOIDInfo`) 1:1 VTL1 trustlet typedef for `iumcrypt!iumCryptFindOIDInfo`.
using TFniumCryptFindOIDInfo = const void*(CBNT_NTAPI*)(std::uint32_t dwKeyType, void* pvKey, std::uint32_t dwGroupId);
/// @brief SDK `wincrypt.h` (`crypt32!CryptMsgClose`) 1:1 VTL1 trustlet typedef for `iumcrypt!iumCryptMsgClose`.
using TFniumCryptMsgClose = std::int32_t(CBNT_NTAPI*)(void* hCryptMsg);
/// @brief SDK `wincrypt.h` (`crypt32!CryptMsgDuplicate`) 1:1 VTL1 trustlet typedef for `iumcrypt!iumCryptMsgDuplicate`.
using TFniumCryptMsgDuplicate = void*(CBNT_NTAPI*)(void* hCryptMsg);
/// @brief SDK `wincrypt.h` (`crypt32!CryptMsgGetParam`) 1:1 VTL1 trustlet typedef for `iumcrypt!iumCryptMsgGetParam`.
using TFniumCryptMsgGetParam = std::int32_t(CBNT_NTAPI*)(void* hCryptMsg, std::uint32_t dwParamType, std::uint32_t dwIndex, void* pvData, std::uint32_t* pcbData);
/// @brief SDK `wincrypt.h` (`crypt32!CryptMsgOpenToEncode`) 1:1 VTL1 trustlet typedef for `iumcrypt!iumCryptMsgOpenToEncode`.
using TFniumCryptMsgOpenToEncode = void*(CBNT_NTAPI*)(std::uint32_t dwMsgEncodingType, std::uint32_t dwFlags, std::uint32_t dwMsgType, const void* pvMsgEncodeInfo, char* pszInnerContentObjID, const void* pStreamInfo);
/// @brief SDK `wincrypt.h` (`crypt32!CryptMsgUpdate`) 1:1 VTL1 trustlet typedef for `iumcrypt!iumCryptMsgUpdate`.
using TFniumCryptMsgUpdate = std::int32_t(CBNT_NTAPI*)(void* hCryptMsg, const std::uint8_t* pbData, std::uint32_t cbData, std::int32_t fFinal);
/// @brief SDK `wincrypt.h` (`crypt32!CryptSignAndEncodeCertificate`) 1:1 VTL1 trustlet typedef for `iumcrypt!iumCryptSignAndEncodeCertificate`.
using TFniumCryptSignAndEncodeCertificate = std::int32_t(CBNT_NTAPI*)(void* hCryptProvOrNCryptKey, std::uint32_t dwKeySpec, std::uint32_t dwCertEncodingType, const char* structType, const void* pvStructInfo, const void* pSignatureAlgorithm, const void* pvHashAuxInfo, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded);
} // namespace IumCrypt
} // namespace CbNt::Native

namespace CbNt::Native::Builds::Win11_26340_10032
{
/// @brief Summary counts for the Build 10.0.26340.10032 x64 VTL1 IUM trustlet & SKCI catalogs.
struct IumSummary
{
    constexpr static std::size_t TotalExports = 91U;
    constexpr static std::size_t IumDllSyscalls = 25U;
    constexpr static std::size_t IumDllHandlersPdbVerified = 25U;
    constexpr static std::size_t IumBaseExports = 37U;
    constexpr static std::size_t IumCryptExports = 10U;
    constexpr static std::size_t SkciExports = 19U;
    constexpr static std::uint32_t FirstIumSsn = 0x08000000U;
    constexpr static std::uint32_t LastIumSsn = 0x08000018U;
};

/// @brief Strongly-typed enum of all 25 `iumdll.dll` VTL1 trustlet syscall numbers (Build 10.0.26340.10032).
enum class IumSyscallNumber : std::uint32_t
{
    IumAssignMemoryToSocDomain = 0x08000000U,
    IumAwaitSmc = 0x08000001U,
    IumCreateSecureDevice = 0x08000002U,
    IumCreateSecureSection = 0x08000003U,
    IumCreateSecureSectionSpecifyPages = 0x08000004U,
    IumCrypto = 0x08000005U,
    IumDmaMapMemory = 0x08000006U,
    IumEmitSmc = 0x08000007U,
    IumFlushSecureSectionBuffers = 0x08000008U,
    IumGetDmaEnabler = 0x08000009U,
    IumGetExposedSecureSection = 0x0800000AU,
    IumGetIdk = 0x0800000BU,
    IumMapSecureIo = 0x0800000CU,
    IumOpenCurrentExtension = 0x0800000DU,
    IumOpenSecureSection = 0x0800000EU,
    IumPostMailbox = 0x0800000FU,
    IumProtectSecureIo = 0x08000010U,
    IumQuerySecureDeviceInformation = 0x08000011U,
    IumSecureStorageGet = 0x08000012U,
    IumSecureStoragePut = 0x08000013U,
    IumSetDmaTargetProperties = 0x08000014U,
    IumSetPolicyExtension = 0x08000015U,
    IumUnmapSecureIo = 0x08000016U,
    IumUpdateSecureDeviceState = 0x08000017U,
    IumEnclaveUsesAttestedKeys = 0x08000018U,
};

/// @brief Scoped `constexpr` uint32_t VTL1 trustlet syscall constants (`iumdll.dll`).
struct IumSsn
{
    constexpr static std::uint32_t IumAssignMemoryToSocDomain = 0x08000000U;
    constexpr static std::uint32_t IumAwaitSmc = 0x08000001U;
    constexpr static std::uint32_t IumCreateSecureDevice = 0x08000002U;
    constexpr static std::uint32_t IumCreateSecureSection = 0x08000003U;
    constexpr static std::uint32_t IumCreateSecureSectionSpecifyPages = 0x08000004U;
    constexpr static std::uint32_t IumCrypto = 0x08000005U;
    constexpr static std::uint32_t IumDmaMapMemory = 0x08000006U;
    constexpr static std::uint32_t IumEmitSmc = 0x08000007U;
    constexpr static std::uint32_t IumFlushSecureSectionBuffers = 0x08000008U;
    constexpr static std::uint32_t IumGetDmaEnabler = 0x08000009U;
    constexpr static std::uint32_t IumGetExposedSecureSection = 0x0800000AU;
    constexpr static std::uint32_t IumGetIdk = 0x0800000BU;
    constexpr static std::uint32_t IumMapSecureIo = 0x0800000CU;
    constexpr static std::uint32_t IumOpenCurrentExtension = 0x0800000DU;
    constexpr static std::uint32_t IumOpenSecureSection = 0x0800000EU;
    constexpr static std::uint32_t IumPostMailbox = 0x0800000FU;
    constexpr static std::uint32_t IumProtectSecureIo = 0x08000010U;
    constexpr static std::uint32_t IumQuerySecureDeviceInformation = 0x08000011U;
    constexpr static std::uint32_t IumSecureStorageGet = 0x08000012U;
    constexpr static std::uint32_t IumSecureStoragePut = 0x08000013U;
    constexpr static std::uint32_t IumSetDmaTargetProperties = 0x08000014U;
    constexpr static std::uint32_t IumSetPolicyExtension = 0x08000015U;
    constexpr static std::uint32_t IumUnmapSecureIo = 0x08000016U;
    constexpr static std::uint32_t IumUpdateSecureDeviceState = 0x08000017U;
    constexpr static std::uint32_t IumEnclaveUsesAttestedKeys = 0x08000018U;
};

/// @brief Sorted catalog of all 25 `iumdll.dll` VTL1 trustlet syscalls (ascending by `ssn`).
inline constexpr std::array<IumSyscallDescriptor, IumSummary::IumDllSyscalls> IumSyscalls = {{
    IumSyscallDescriptor{ 0x08000000U, 1U, "IumAssignMemoryToSocDomain", 0x1120U, "securekernel!IumAssignMemoryToSocDomain", 0x7D768U, -1, true, true },
    IumSyscallDescriptor{ 0x08000001U, 2U, "IumAwaitSmc", 0x1130U, "securekernel!IumAwaitSmc", 0x7D768U, -1, true, true },
    IumSyscallDescriptor{ 0x08000002U, 3U, "IumCreateSecureDevice", 0x1140U, "securekernel!IumCreateSecureDevice", 0xABBD0U, 2, true, true },
    IumSyscallDescriptor{ 0x08000003U, 4U, "IumCreateSecureSection", 0x1150U, "securekernel!IumCreateSecureSection", 0x468A4U, 6, true, true },
    IumSyscallDescriptor{ 0x08000004U, 5U, "IumCreateSecureSectionSpecifyPages", 0x1160U, "securekernel!IumCreateSecureSectionSpecifyPages", 0x46CF0U, 7, true, true },
    IumSyscallDescriptor{ 0x08000005U, 6U, "IumCrypto", 0x1170U, "securekernel!IumCrypto", 0xB9AE4U, 1, true, true },
    IumSyscallDescriptor{ 0x08000006U, 7U, "IumDmaMapMemory", 0x1180U, "securekernel!IumDmaMapMemory", 0x7DE84U, 8, true, true },
    IumSyscallDescriptor{ 0x08000007U, 8U, "IumEmitSmc", 0x1190U, "securekernel!IumEmitSmc", 0x7D768U, 0, true, true },
    IumSyscallDescriptor{ 0x08000008U, 10U, "IumFlushSecureSectionBuffers", 0x11A0U, "securekernel!IumFlushSecureSectionBuffers", 0x474C8U, 3, true, true },
    IumSyscallDescriptor{ 0x08000009U, 11U, "IumGetDmaEnabler", 0x11B0U, "securekernel!IumGetDmaEnabler", 0x7E32CU, 3, true, true },
    IumSyscallDescriptor{ 0x0800000AU, 12U, "IumGetExposedSecureSection", 0x11C0U, "securekernel!IumGetExposedSecureSection", 0x47584U, 2, true, true },
    IumSyscallDescriptor{ 0x0800000BU, 13U, "IumGetIdk", 0x11D0U, "securekernel!IumGetIdk", 0xB9BC8U, 3, true, true },
    IumSyscallDescriptor{ 0x0800000CU, 14U, "IumMapSecureIo", 0x11E0U, "securekernel!IumMapSecureIo", 0x7A518U, 6, true, true },
    IumSyscallDescriptor{ 0x0800000DU, 15U, "IumOpenCurrentExtension", 0x11F0U, "securekernel!IumOpenCurrentExtension", 0x7D768U, -1, true, true },
    IumSyscallDescriptor{ 0x0800000EU, 16U, "IumOpenSecureSection", 0x1200U, "securekernel!IumOpenSecureSection", 0x47678U, 2, true, true },
    IumSyscallDescriptor{ 0x0800000FU, 17U, "IumPostMailbox", 0x1210U, "securekernel!IumPostMailbox", 0xA8CC0U, 3, true, true },
    IumSyscallDescriptor{ 0x08000010U, 18U, "IumProtectSecureIo", 0x1220U, "securekernel!IumProtectSecureIo", 0x7A6B4U, 3, true, true },
    IumSyscallDescriptor{ 0x08000011U, 19U, "IumQuerySecureDeviceInformation", 0x1230U, "securekernel!IumQuerySecureDeviceInformation", 0xABD14U, 4, true, true },
    IumSyscallDescriptor{ 0x08000012U, 20U, "IumSecureStorageGet", 0x1240U, "securekernel!IumSecureStorageGet", 0xB3394U, 3, true, true },
    IumSyscallDescriptor{ 0x08000013U, 21U, "IumSecureStoragePut", 0x1250U, "securekernel!IumSecureStoragePut", 0xB34BCU, 3, true, true },
    IumSyscallDescriptor{ 0x08000014U, 22U, "IumSetDmaTargetProperties", 0x1260U, "securekernel!IumSetDmaTargetProperties", 0xAB038U, 3, true, true },
    IumSyscallDescriptor{ 0x08000015U, 23U, "IumSetPolicyExtension", 0x1270U, "securekernel!IumSetPolicyExtension", 0xA8E5CU, 1, true, true },
    IumSyscallDescriptor{ 0x08000016U, 24U, "IumUnmapSecureIo", 0x1280U, "securekernel!IumUnmapSecureIo", 0x7AA94U, 1, true, true },
    IumSyscallDescriptor{ 0x08000017U, 25U, "IumUpdateSecureDeviceState", 0x1290U, "securekernel!IumUpdateSecureDeviceState", 0xABB48U, 2, true, true },
    IumSyscallDescriptor{ 0x08000018U, 9U, "IumEnclaveUsesAttestedKeys", 0x12A0U, "securekernel!IumEnclaveUsesAttestedKeys", 0xAC758U, 0, true, true },
}};

/// @brief Secondary index into `IumSyscalls`, sorted ascending by `name`.
inline constexpr std::array<std::uint16_t, IumSummary::IumDllSyscalls> IumSyscallsNameOrder = {{
    0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U, 24U, 8U, 9U, 10U, 11U, 12U, 13U, 14U,
    15U, 16U, 17U, 18U, 19U, 20U, 21U, 22U, 23U,
}};

/// @brief Sorted catalog of all 37 `iumbase.dll` exports (ascending by `name`).
inline constexpr std::array<IumExportDescriptor, IumSummary::IumBaseExports> IumBaseExports = {{
    IumExportDescriptor{ 1U, "AssignMemoryToSocDomain", 0x12C0U, 7, true, "IumAssignMemoryToSocDomain" },
    IumExportDescriptor{ 2U, "AwaitSmc", 0x1340U, 0, true, "IumAwaitSmc" },
    IumExportDescriptor{ 3U, "CreateSecureDevice", 0x1380U, 1, true, "IumCreateSecureDevice" },
    IumExportDescriptor{ 4U, "CreateSecureSection", 0x13D0U, 5, true, "IumCreateSecureSection" },
    IumExportDescriptor{ 5U, "CreateSecureSectionSpecifyPages", 0x1430U, 6, true, "IumCreateSecureSectionSpecifyPages" },
    IumExportDescriptor{ 6U, "DecryptData", 0x14A0U, 6, true, "IumCrypto" },
    IumExportDescriptor{ 7U, "DecryptISKBoundData", 0x1570U, 5, true, "IumCrypto" },
    IumExportDescriptor{ 8U, "DmaMapMemory", 0x1620U, 7, true, "IumDmaMapMemory" },
    IumExportDescriptor{ 9U, "EmitSmc", 0x16D0U, 0, true, "IumEmitSmc" },
    IumExportDescriptor{ 10U, "EncryptData", 0x1710U, 8, true, "IumCrypto" },
    IumExportDescriptor{ 11U, "FlushSecureSectionBuffers", 0x17E0U, 0, true, "IumFlushSecureSectionBuffers" },
    IumExportDescriptor{ 12U, "GetDmaEnabler", 0x1820U, 2, true, "IumGetDmaEnabler" },
    IumExportDescriptor{ 13U, "GetExposedSecureSection", 0x1890U, 1, true, "IumGetExposedSecureSection" },
    IumExportDescriptor{ 14U, "GetFipsModeFromIumKernelState", 0x18E0U, 1, true, "IumCrypto" },
    IumExportDescriptor{ 15U, "GetSecureIdentityKey", 0x1980U, 2, true, "IumGetIdk" },
    IumExportDescriptor{ 16U, "GetSecureIdentitySigningKey", 0x1A00U, 2, true, "IumGetIdk" },
    IumExportDescriptor{ 17U, "GetSeedFromIumKernelState", 0x1A80U, 3, true, "IumCrypto" },
    IumExportDescriptor{ 18U, "GetSignedReport", 0x1B50U, 9, true, "IumCrypto" },
    IumExportDescriptor{ 19U, "GetTaggedData", 0x1C50U, 1, true, "" },
    IumExportDescriptor{ 20U, "GetTaggedDataSize", 0x1C60U, 1, true, "" },
    IumExportDescriptor{ 21U, "GetTpmBindingInfo", 0x1C70U, 2, true, "IumCrypto" },
    IumExportDescriptor{ 22U, "IsSecureProcess", 0x1D20U, 0, true, "" },
    IumExportDescriptor{ 23U, "MapSecureIo", 0x1D40U, 5, true, "IumMapSecureIo" },
    IumExportDescriptor{ 24U, "OpenCurrentExtension", 0x1DA0U, 0, true, "IumOpenCurrentExtension" },
    IumExportDescriptor{ 25U, "OpenSecureSection", 0x1DF0U, 1, true, "IumOpenSecureSection" },
    IumExportDescriptor{ 26U, "PostMailbox", 0x1E40U, 0, true, "IumPostMailbox" },
    IumExportDescriptor{ 27U, "ProtectSecureIo", 0x1E90U, 2, true, "IumProtectSecureIo" },
    IumExportDescriptor{ 28U, "QuerySecureDeviceInformation", 0x1EE0U, 3, true, "IumQuerySecureDeviceInformation" },
    IumExportDescriptor{ 29U, "SecureProcessUsesAttestedKeys", 0x1F40U, 0, true, "IumEnclaveUsesAttestedKeys" },
    IumExportDescriptor{ 30U, "SecureStorageGet", 0x1F60U, 0, true, "IumSecureStorageGet" },
    IumExportDescriptor{ 31U, "SecureStoragePut", 0x1FB0U, 0, true, "IumSecureStoragePut" },
    IumExportDescriptor{ 32U, "SetDmaTargetProperties", 0x2000U, 2, true, "IumSetDmaTargetProperties" },
    IumExportDescriptor{ 33U, "SetPolicyExtension", 0x2060U, 0, true, "IumSetPolicyExtension" },
    IumExportDescriptor{ 34U, "UnmapSecureIo", 0x20A0U, 0, true, "IumUnmapSecureIo" },
    IumExportDescriptor{ 35U, "UpdateSecureDeviceState", 0x20E0U, 0, true, "IumUpdateSecureDeviceState" },
    IumExportDescriptor{ 36U, "VbsVmSysCall", 0x2120U, 5, true, "IumCrypto" },
    IumExportDescriptor{ 37U, "VerifyEnclaveAttestationReport", 0x21C0U, 3, true, "IumCrypto" },
}};

/// @brief Sorted catalog of all 10 `iumcrypt.dll` exports (ascending by `name`).
inline constexpr std::array<IumExportDescriptor, IumSummary::IumCryptExports> IumCryptExports = {{
    IumExportDescriptor{ 1U, "iumCryptEncodeObject", 0x84B0U, 5, true, "CryptEncodeObject" },
    IumExportDescriptor{ 2U, "iumCryptEncodeObjectEx", 0x84E0U, 7, true, "CryptEncodeObjectEx" },
    IumExportDescriptor{ 3U, "iumCryptExportPublicKeyInfoFromBCryptKeyHandle", 0x9920U, 7, true, "CryptExportPublicKeyInfoFromBCryptKeyHandle" },
    IumExportDescriptor{ 4U, "iumCryptFindOIDInfo", 0x8CD0U, 3, true, "CryptFindOIDInfo" },
    IumExportDescriptor{ 5U, "iumCryptMsgClose", 0x6B40U, 1, true, "CryptMsgClose" },
    IumExportDescriptor{ 6U, "iumCryptMsgDuplicate", 0x6EF0U, 1, true, "CryptMsgDuplicate" },
    IumExportDescriptor{ 7U, "iumCryptMsgGetParam", 0x6F10U, 5, true, "CryptMsgGetParam" },
    IumExportDescriptor{ 8U, "iumCryptMsgOpenToEncode", 0x7310U, 6, true, "CryptMsgOpenToEncode" },
    IumExportDescriptor{ 9U, "iumCryptMsgUpdate", 0x73B0U, 4, true, "CryptMsgUpdate" },
    IumExportDescriptor{ 10U, "iumCryptSignAndEncodeCertificate", 0x9AB0U, 9, true, "CryptSignAndEncodeCertificate" },
}};

/// @brief Sorted catalog of all 19 `skci.dll` VTL1 Code Integrity exports (ascending by `name`).
inline constexpr std::array<IumExportDescriptor, IumSummary::SkciExports> SkciExports = {{
    IumExportDescriptor{ 1U, "SkciBuildAttestationReport", 0xDF90U, 4, true, "" },
    IumExportDescriptor{ 2U, "SkciCompareSigningLevels", 0x43750U, 2, true, "" },
    IumExportDescriptor{ 3U, "SkciCreateCodeCatalog", 0xE140U, 4, true, "" },
    IumExportDescriptor{ 4U, "SkciCreateSecureImage", 0xEBE0U, 6, true, "" },
    IumExportDescriptor{ 5U, "SkciFinalizeSecureImageHash", 0xF290U, 2, true, "" },
    IumExportDescriptor{ 6U, "SkciFinishImageValidation", 0xF380U, 10, true, "" },
    IumExportDescriptor{ 7U, "SkciFreeImageContext", 0xF9B0U, 1, true, "" },
    IumExportDescriptor{ 8U, "SkciInitialize", 0xDD50U, 3, true, "" },
    IumExportDescriptor{ 9U, "SkciMatchHotPatch", 0xFB00U, 4, true, "" },
    IumExportDescriptor{ 10U, "SkciQueryImageAttestationData", 0xFB50U, 5, true, "" },
    IumExportDescriptor{ 11U, "SkciQueryImageAuthorID", 0xFCD0U, 2, true, "" },
    IumExportDescriptor{ 12U, "SkciQueryImageUniqueID", 0xFD00U, 2, true, "" },
    IumExportDescriptor{ 13U, "SkciQueryInformation", 0x47B60U, 4, true, "" },
    IumExportDescriptor{ 14U, "SkciSetCodeIntegrityPolicy", 0x48000U, 3, true, "" },
    IumExportDescriptor{ 15U, "SkciTransferVersionResource", 0xFE30U, 7, true, "" },
    IumExportDescriptor{ 16U, "SkciValidateAmeCertChain", 0xE2D0U, 4, true, "" },
    IumExportDescriptor{ 17U, "SkciValidateCertChain", 0xE450U, 6, true, "" },
    IumExportDescriptor{ 18U, "SkciValidateDynamicCodePages", 0x10260U, 4, true, "" },
    IumExportDescriptor{ 19U, "SkciValidateImageData", 0x102B0U, 5, true, "" },
}};

/// @brief O(log N) compile-time/runtime lookup in a name-sorted `IumExportDescriptor` array.
template <std::size_t Count>
[[nodiscard]] constexpr const IumExportDescriptor* FindIumExportByName(
    const std::array<IumExportDescriptor, Count>& table,
    const std::string_view name) noexcept
{
    std::size_t low = 0U;
    std::size_t high = Count;
    while (low < high)
    {
        const std::size_t mid = low + ((high - low) / 2U);
        if (table[mid].name == name)
        {
            return &table[mid];
        }
        if (table[mid].name < name)
        {
            low = mid + 1U;
        }
        else
        {
            high = mid;
        }
    }
    return nullptr;
}

/// @brief O(log N) compile-time/runtime lookup of an `iumdll.dll` VTL1 trustlet syscall by SSN (`0x080000XX`).
[[nodiscard]] constexpr const IumSyscallDescriptor* FindIumSyscallBySsn(const std::uint32_t ssn) noexcept
{
    std::size_t low = 0U;
    std::size_t high = IumSyscalls.size();
    while (low < high)
    {
        const std::size_t mid = low + ((high - low) / 2U);
        if (IumSyscalls[mid].ssn == ssn)
        {
            return &IumSyscalls[mid];
        }
        if (IumSyscalls[mid].ssn < ssn)
        {
            low = mid + 1U;
        }
        else
        {
            high = mid;
        }
    }
    return nullptr;
}

/// @brief O(log N) compile-time/runtime lookup of an `iumdll.dll` VTL1 trustlet syscall by exact name.
[[nodiscard]] constexpr const IumSyscallDescriptor* FindIumSyscallByName(const std::string_view name) noexcept
{
    std::size_t low = 0U;
    std::size_t high = IumSyscallsNameOrder.size();
    while (low < high)
    {
        const std::size_t mid = low + ((high - low) / 2U);
        const IumSyscallDescriptor& entry = IumSyscalls[IumSyscallsNameOrder[mid]];
        if (entry.name == name)
        {
            return &entry;
        }
        if (entry.name < name)
        {
            low = mid + 1U;
        }
        else
        {
            high = mid;
        }
    }
    return nullptr;
}

[[nodiscard]] constexpr const IumExportDescriptor* FindIumBaseExportByName(const std::string_view name) noexcept
{
    return FindIumExportByName(IumBaseExports, name);
}

[[nodiscard]] constexpr const IumExportDescriptor* FindIumCryptExportByName(const std::string_view name) noexcept
{
    return FindIumExportByName(IumCryptExports, name);
}

[[nodiscard]] constexpr const IumExportDescriptor* FindSkciExportByName(const std::string_view name) noexcept
{
    return FindIumExportByName(SkciExports, name);
}

static_assert(IumSyscalls.size() == IumSummary::IumDllSyscalls);
static_assert(IumBaseExports.size() == IumSummary::IumBaseExports);
static_assert(IumCryptExports.size() == IumSummary::IumCryptExports);
static_assert(SkciExports.size() == IumSummary::SkciExports);
static_assert(FindIumSyscallBySsn(IumSsn::IumCrypto) != nullptr);
static_assert(FindIumSyscallByName("IumCreateSecureSection") != nullptr);
static_assert(FindIumBaseExportByName("IsSecureProcess") != nullptr);
static_assert(FindIumCryptExportByName("iumCryptEncodeObject") != nullptr);
static_assert(FindSkciExportByName("SkciInitialize") != nullptr);
} // namespace CbNt::Native::Builds::Win11_26340_10032

#include "NtMacroGuardPop.inc"
