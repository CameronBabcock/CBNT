#pragma once
// clang-format off

/// @file Crypt32Exports.h
/// @brief Complete Build 10.0.26340.10032 C++23 export catalog & oracle-verified dynamic resolvers for crypt32.dll.
/// @note CryptoAPI / X.509 certificate & ASN.1 layer.
///       Total exports: 307 | Typed wrappers: 307/307 (100.0%: 307 semantic + 0 guarded oracle slot-count) | SysWOW64 oracle-verified: 307 | Data: 0 | Untyped: 0 | Forwarded: 3 | Undocumented: 294 | Added in 26340: 0.

#include "LayerCommon.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

namespace CbNt::Layers::Crypt32
{
inline constexpr const wchar_t* ModuleName = L"crypt32.dll";
inline constexpr std::string_view ModuleId = "crypt32";
inline constexpr std::size_t kExportCount = 307U;
inline constexpr std::size_t kTypedWrapperCount = 307U;
inline constexpr std::size_t kSemanticTypedCount = 307U;
inline constexpr std::size_t kOracleSlotCount = 0U;
inline constexpr std::size_t kOracleVerifiedCount = 307U;
inline constexpr std::size_t kDataExportCount = 0U;
inline constexpr std::size_t kRetiredForwarderCount = 0U;
inline constexpr std::size_t kUntypedExportCount = 0U;
inline constexpr std::size_t kForwardedCount = 3U;
inline constexpr std::size_t kUndocumentedCount = 294U;
inline constexpr std::size_t kAddedIn26340Count = 0U;

inline constexpr std::array<ExportDescriptor, 307U> kExports{{
    ExportDescriptor{ "", 1001U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 1002U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 1003U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbCppOracleVerified, 12, false },
    ExportDescriptor{ "", 1004U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "", 1005U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbCppOracleVerified, 12, false },
    ExportDescriptor{ "", 1006U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 1007U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbCppOracleVerified, 12, false },
    ExportDescriptor{ "", 1008U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "", 1009U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbCppOracleVerified, 12, false },
    ExportDescriptor{ "", 1010U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 1011U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 2000U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "CertAddCRLContextToStore", 1020U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertAddCRLLinkToStore", 1021U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertAddCTLContextToStore", 1022U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertAddCTLLinkToStore", 1023U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertAddCertificateContextToStore", 1024U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertAddCertificateLinkToStore", 1025U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertAddEncodedCRLToStore", 1026U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Certificates", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CertAddEncodedCTLToStore", 1027U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Certificates", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CertAddEncodedCertificateToStore", 1028U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Certificates", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CertAddEncodedCertificateToSystemStoreA", 1029U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertAddEncodedCertificateToSystemStoreW", 1030U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertAddEnhancedKeyUsageIdentifier", 1031U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertAddRefServerOcspResponse", 1032U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertAddRefServerOcspResponseContext", 1033U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertAddSerializedElementToStore", 1034U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "Certificates", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "CertAddStoreToCollection", 1035U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertAlgIdToOID", 1036U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertCloseServerOcspResponse", 1037U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertCloseStore", 1038U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertCompareCertificate", 1039U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertCompareCertificateName", 1040U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertCompareIntegerBlob", 1041U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertComparePublicKeyInfo", 1042U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertControlStore", 1043U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertCreateCRLContext", 1044U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertCreateCTLContext", 1045U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertCreateCTLEntryFromCertificateContextProperties", 1046U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Certificates", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "CertCreateCertificateChainEngine", 1047U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertCreateCertificateContext", 1048U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertCreateContext", 1049U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Certificates", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CertCreateSelfSignCertificate", 1050U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "Certificates", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "CertDeleteCRLFromStore", 1051U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertDeleteCTLFromStore", 1052U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertDeleteCertificateFromStore", 1053U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertDuplicateCRLContext", 1054U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertDuplicateCTLContext", 1055U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertDuplicateCertificateChain", 1056U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertDuplicateCertificateContext", 1057U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertDuplicateStore", 1058U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertEnumCRLContextProperties", 1059U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertEnumCRLsInStore", 1060U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertEnumCTLContextProperties", 1061U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertEnumCTLsInStore", 1062U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertEnumCertificateContextProperties", 1063U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertEnumCertificatesInStore", 1064U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertEnumPhysicalStore", 1065U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertEnumSubjectInSortedCTL", 1066U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertEnumSystemStore", 1067U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertEnumSystemStoreLocation", 1068U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertFindAttribute", 1069U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertFindCRLInStore", 1070U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Certificates", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CertFindCTLInStore", 1071U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Certificates", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CertFindCertificateInCRL", 1072U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Certificates", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CertFindCertificateInStore", 1073U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Certificates", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CertFindChainInStore", 1074U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Certificates", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CertFindExtension", 1075U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertFindRDNAttr", 1076U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertFindSubjectInCTL", 1077U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Certificates", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CertFindSubjectInSortedCTL", 1078U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Certificates", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CertFreeCRLContext", 1079U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertFreeCTLContext", 1080U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertFreeCertificateChain", 1081U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertFreeCertificateChainEngine", 1082U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertFreeCertificateChainList", 1083U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertFreeCertificateContext", 1084U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertFreeServerOcspResponseContext", 1085U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertGetCRLContextProperty", 1086U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "Certificates", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "CertGetCRLFromStore", 1087U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertGetCTLContextProperty", 1088U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "CertGetCertificateChain", 1089U, ExportKind::Function, DocStatus::Documented, 26100U, 8, true, "", "Certificates", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "CertGetCertificateContextProperty", 1090U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "Certificates", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "CertGetEnhancedKeyUsage", 1091U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "CertGetIntendedKeyUsage", 1092U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertGetIssuerCertificateFromStore", 1093U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertGetNameStringA", 1094U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Certificates", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CertGetNameStringW", 1095U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Certificates", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CertGetPublicKeyLength", 1096U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertGetServerOcspResponseContext", 1097U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertGetStoreProperty", 1098U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CertGetSubjectCertificateFromStore", 1099U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertGetValidUsages", 1100U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Certificates", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "CertIsRDNAttrsInCertificateName", 1101U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertIsStrongHashToSign", 1102U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertIsValidCRLForCertificate", 1103U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertIsWeakHash", 1104U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Certificates", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CertNameToStrA", 1105U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Certificates", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CertNameToStrW", 1106U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Certificates", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CertOIDToAlgId", 1107U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertOpenServerOcspResponse", 1108U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertOpenStore", 1109U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "Certificates", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CertOpenSystemStoreA", 1110U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertOpenSystemStoreW", 1111U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertRDNValueToStrA", 1112U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertRDNValueToStrW", 1113U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertRegisterPhysicalStore", 1114U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Certificates", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CertRegisterSystemStore", 1115U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertRemoveEnhancedKeyUsageIdentifier", 1116U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertRemoveStoreFromCollection", 1117U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertResyncCertificateChainEngine", 1118U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Certificates", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CertRetrieveLogoOrBiometricInfo", 1119U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "Certificates", AbiSource::DecompOracleVerified, 36, false },
    ExportDescriptor{ "CertSaveStore", 1120U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Certificates", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CertSelectCertificateChains", 1121U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "Certificates", AbiSource::DecompOracleVerified, 32, false },
    ExportDescriptor{ "CertSerializeCRLStoreElement", 1122U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "CertSerializeCTLStoreElement", 1123U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "CertSerializeCertificateStoreElement", 1124U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "CertSetCRLContextProperty", 1125U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertSetCTLContextProperty", 1126U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertSetCertificateContextPropertiesFromCTLEntry", 1127U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertSetCertificateContextProperty", 1128U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertSetEnhancedKeyUsage", 1129U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertSetStoreProperty", 1130U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertStrToNameA", 1131U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Certificates", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CertStrToNameW", 1132U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Certificates", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CertUnregisterPhysicalStore", 1133U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertUnregisterSystemStore", 1134U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertVerifyCRLRevocation", 1135U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertVerifyCRLTimeValidity", 1136U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertVerifyCTLUsage", 1137U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Certificates", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CertVerifyCertificateChainPolicy", 1138U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Certificates", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CertVerifyRevocation", 1139U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Certificates", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CertVerifySubjectCertificateContext", 1140U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Certificates", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CertVerifyTimeValidity", 1141U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CertVerifyValidityNesting", 1142U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Certificates", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CryptAcquireCertificatePrivateKey", 1143U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CryptBinaryToStringA", 1144U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Encoding", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CryptBinaryToStringW", 1145U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "EncodingAndDpapi", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CryptCloseAsyncHandle", 1146U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CryptCreateAsyncHandle", 1147U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CryptCreateKeyIdentifierFromCSP", 1148U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "CryptDecodeMessage", 1149U, ExportKind::Function, DocStatus::Undocumented, 26100U, 13, true, "", "Encoding", AbiSource::DecompOracleVerified, 52, false },
    ExportDescriptor{ "CryptDecodeObject", 1150U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Encoding", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptDecodeObjectEx", 1151U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "Encoding", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "CryptDecryptAndVerifyMessageSignature", 1152U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 36, false },
    ExportDescriptor{ "CryptDecryptMessage", 1153U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "CryptEncodeObject", 1154U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Encoding", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CryptEncodeObjectEx", 1155U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Encoding", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CryptEncryptMessage", 1156U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "CryptEnumKeyIdentifierProperties", 1157U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CryptEnumOIDFunction", 1158U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CryptEnumOIDInfo", 1159U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptExportPKCS8", 1160U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptExportPublicKeyInfo", 1161U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CryptExportPublicKeyInfoEx", 1162U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "CryptExportPublicKeyInfoFromBCryptKeyHandle", 1163U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptFindCertificateKeyProvInfo", 1164U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CryptFindLocalizedName", 1165U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CryptFindOIDInfo", 1166U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CryptFormatObject", 1167U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "Encoding", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "CryptFreeOIDFunctionAddress", 1168U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CryptGetAsyncParam", 1169U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptGetDefaultOIDDllList", 1170U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CryptGetDefaultOIDFunctionAddress", 1171U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CryptGetKeyIdentifierProperty", 1172U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptGetMessageCertificates", 1173U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CryptGetMessageSignerCount", 1174U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CryptGetOIDFunctionAddress", 1175U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CryptGetOIDFunctionValue", 1176U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptHashCertificate", 1177U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptHashCertificate2", 1178U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptHashMessage", 1179U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "CryptHashPublicKeyInfo", 1180U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptHashToBeSigned", 1181U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CryptImportPKCS8", 1182U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 36, false },
    ExportDescriptor{ "CryptImportPublicKeyInfo", 1183U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptImportPublicKeyInfoEx", 1184U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CryptImportPublicKeyInfoEx2", 1185U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CryptInitOIDFunctionSet", 1186U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CryptInstallDefaultContext", 1187U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CryptInstallOIDFunctionAddress", 1188U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CryptLoadSip", 1189U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CryptMemAlloc", 1190U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CryptMemFree", 1191U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CryptMemRealloc", 1192U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CryptMsgCalculateEncodedLength", 1193U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Encoding", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CryptMsgClose", 1194U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "DataProtection", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CryptMsgControl", 1195U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "DataProtection", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptMsgCountersign", 1196U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "DataProtection", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptMsgCountersignEncoded", 1197U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Encoding", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptMsgDuplicate", 1198U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "DataProtection", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CryptMsgEncodeAndSignCTL", 1199U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Encoding", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CryptMsgGetAndVerifySigner", 1200U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "DataProtection", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CryptMsgGetParam", 1201U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "DataProtection", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CryptMsgOpenToDecode", 1202U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Encoding", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CryptMsgOpenToEncode", 1203U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Encoding", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CryptMsgSignCTL", 1204U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "DataProtection", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptMsgUpdate", 1205U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "DataProtection", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptMsgVerifyCountersignatureEncoded", 1206U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Encoding", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CryptMsgVerifyCountersignatureEncodedEx", 1207U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "Encoding", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "CryptObjectLocatorFree", 1012U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Encoding", AbiSource::PdbCppOracleVerified, 4, false },
    ExportDescriptor{ "CryptObjectLocatorGet", 1013U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Encoding", AbiSource::PdbCppOracleVerified, 12, false },
    ExportDescriptor{ "CryptObjectLocatorGetContent", 1014U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Encoding", AbiSource::PdbCppOracleVerified, 4, false },
    ExportDescriptor{ "CryptObjectLocatorGetUpdated", 1015U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Encoding", AbiSource::PdbCppOracleVerified, 4, false },
    ExportDescriptor{ "CryptObjectLocatorInitialize", 1016U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Encoding", AbiSource::PdbCppOracleVerified, 20, false },
    ExportDescriptor{ "CryptObjectLocatorIsChanged", 1017U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Encoding", AbiSource::PdbCppOracleVerified, 4, false },
    ExportDescriptor{ "CryptObjectLocatorRelease", 1018U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Encoding", AbiSource::PdbCppOracleVerified, 8, false },
    ExportDescriptor{ "CryptProtectData", 1208U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "EncodingAndDpapi", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptProtectMemory", 1209U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "DPAPI.CryptProtectMemory", "DataProtection", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CryptQueryObject", 1210U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "Encoding", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "CryptRegisterDefaultOIDFunction", 1211U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptRegisterOIDFunction", 1212U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CryptRegisterOIDInfo", 1213U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CryptRetrieveTimeStamp", 1214U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "CryptSIPAddProvider", 1215U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CryptSIPCreateIndirectData", 1216U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CryptSIPGetCaps", 1217U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CryptSIPGetSealedDigest", 1218U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CryptSIPGetSignedDataMsg", 1219U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CryptSIPLoad", 1220U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CryptSIPPutSignedDataMsg", 1221U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CryptSIPRemoveProvider", 1222U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CryptSIPRemoveSignedDataMsg", 1223U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CryptSIPRetrieveSubjectGuid", 1224U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CryptSIPRetrieveSubjectGuidForCatalogFile", 1225U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CryptSIPVerifyIndirectData", 1226U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CryptSetAsyncParam", 1227U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptSetKeyIdentifierProperty", 1228U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CryptSetOIDFunctionValue", 1229U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CryptSignAndEncodeCertificate", 1230U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "Encoding", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "CryptSignAndEncryptMessage", 1231U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "DataProtection", AbiSource::DecompOracleVerified, 32, false },
    ExportDescriptor{ "CryptSignCertificate", 1232U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "DataProtection", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "CryptSignMessage", 1233U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "DataProtection", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptSignMessageWithKey", 1234U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "DataProtection", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CryptStringToBinaryA", 1235U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Encoding", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptStringToBinaryW", 1236U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "EncodingAndDpapi", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptUninstallDefaultContext", 1237U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CryptUnprotectData", 1238U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "EncodingAndDpapi", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptUnprotectMemory", 1239U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "DPAPI.CryptUnprotectMemory", "DataProtection", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CryptUnregisterDefaultOIDFunction", 1240U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CryptUnregisterOIDFunction", 1241U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CryptUnregisterOIDInfo", 1242U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CryptUpdateProtectedState", 1243U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "DPAPI.CryptUpdateProtectedState", "DataProtection", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CryptVerifyCertificateSignature", 1244U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "DataProtection", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CryptVerifyCertificateSignatureEx", 1245U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "DataProtection", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "CryptVerifyDetachedMessageHash", 1246U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "DataProtection", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "CryptVerifyDetachedMessageSignature", 1247U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "DataProtection", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "CryptVerifyMessageHash", 1248U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "DataProtection", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CryptVerifyMessageSignature", 1249U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "DataProtection", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "CryptVerifyMessageSignatureWithKey", 1250U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "DataProtection", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CryptVerifyTimeStampSignature", 1251U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "DataProtection", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "I_CertChainEngineIsDisallowedCertificate", 1252U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "I_CertDiagControl", 1253U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "I_CertFinishSslHandshake", 1254U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "I_CertProcessSslHandshake", 1255U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "I_CertProtectFunction", 1256U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "DataProtection", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "I_CertSrvProtectFunction", 1257U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "DataProtection", AbiSource::ManualOracleVerified, 40, false },
    ExportDescriptor{ "I_CertSyncStore", 1258U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_CertUpdateStore", 1259U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "I_CertWnfEnableFlushCache", 1260U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "I_CryptAddRefLruEntry", 1261U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptAddSmartCardCertToStore", 1262U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "I_CryptAllocTls", 1263U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "I_CryptAllocTlsEx", 1264U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptCreateLruCache", 1265U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_CryptCreateLruEntry", 1266U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "I_CryptDetachTls", 1267U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptDisableLruOfEntries", 1268U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptEnableLruOfEntries", 1269U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_CryptEnumMatchingLruEntries", 1270U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptFindLruEntry", 1271U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_CryptFindLruEntryData", 1272U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "I_CryptFindSmartCardCertInStore", 1273U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "I_CryptFlushLruCache", 1274U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "I_CryptFreeLruCache", 1275U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "I_CryptFreeTls", 1276U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_CryptGetAsn1Decoder", 1277U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Encoding", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptGetAsn1Encoder", 1278U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Encoding", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptGetDefaultCryptProv", 1279U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptGetDefaultCryptProvForEncrypt", 1280U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "I_CryptGetFileVersion", 1281U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "I_CryptGetLruEntryData", 1282U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptGetLruEntryIdentifier", 1283U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptGetOssGlobal", 1284U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptGetTls", 1285U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptInsertLruEntry", 1286U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_CryptInstallAsn1Module", 1287U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "I_CryptInstallOssGlobal", 1288U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "I_CryptReadTrustedPublisherDWORDValueFromRegistry", 1289U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_CryptRegisterSmartCardStore", 1290U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "I_CryptReleaseLruEntry", 1291U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptRemoveLruEntry", 1292U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "I_CryptSetTls", 1293U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_CryptTouchLruEntry", 1294U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_CryptUninstallAsn1Module", 1295U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptUninstallOssGlobal", 1296U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptUnregisterSmartCardStore", 1297U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "I_CryptWalkAllLruCacheEntries", 1298U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "I_PFXDecrypt", 1299U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "DataProtection", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "I_PFXHMAC", 1300U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "DataProtection", AbiSource::CrossDllOracleVerified, 40, false },
    ExportDescriptor{ "I_PFXImportCertStoreEx", 1019U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "DataProtection", AbiSource::PdbCppOracleVerified, 20, false },
    ExportDescriptor{ "PFXExportCertStore", 1301U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "DataProtection", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "PFXExportCertStore2", 1302U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "DataProtection", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "PFXExportCertStoreEx", 1303U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "DataProtection", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "PFXImportCertStore", 1304U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "DataProtection", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PFXIsPFXBlob", 1305U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "DataProtection", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PFXVerifyPassword", 1306U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "DataProtection", AbiSource::SdkOracleVerified, 12, false },
}};

/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=1001 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_1001 = std::uintptr_t(CBNT_WINAPI*)(HINSTANCE instance);
[[nodiscard]] inline std::expected<TFnOrdinal_1001, LoadError> ResolveOrdinal_1001() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1001>(s_cache, ModuleName, 1001U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_1001(HINSTANCE instance) noexcept
{
    const auto fn = ResolveOrdinal_1001();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instance);
}
/// @brief PDB-named `crypt32!DbgPrintf` retail no-op stub returning 0 (SysWOW64 `ret`, RVA 0xC2300). (ord=1002 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_1002 = std::int32_t(__cdecl*)();
[[nodiscard]] inline std::expected<TFnOrdinal_1002, LoadError> ResolveOrdinal_1002() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1002>(s_cache, ModuleName, 1002U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1002() noexcept
{
    const auto fn = ResolveOrdinal_1002();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `Ordinal #1003` (ord=1003 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=12B).
using TFnOrdinal_1003 = std::int32_t(CBNT_WINAPI*)(void* context, const std::uint16_t* inputWords, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_1003, LoadError> ResolveOrdinal_1003() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1003>(s_cache, ModuleName, 1003U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1003(void* context, const std::uint16_t* inputWords, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_1003();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputWords, outPointer);
}
/// @brief Dynamic wrapper for `Ordinal #1004` (ord=1004 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnOrdinal_1004 = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, std::uint32_t reserved, wchar_t* wideBuffer, std::uint32_t dwOptions, std::uint32_t samDesired, void* securityAttributes, HKEY* phkResult, std::uint32_t* disposition);
[[nodiscard]] inline std::expected<TFnOrdinal_1004, LoadError> ResolveOrdinal_1004() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1004>(s_cache, ModuleName, 1004U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1004(HKEY hKey, const wchar_t* subKey, std::uint32_t reserved, wchar_t* wideBuffer, std::uint32_t dwOptions, std::uint32_t samDesired, void* securityAttributes, HKEY* phkResult, std::uint32_t* disposition) noexcept
{
    const auto fn = ResolveOrdinal_1004();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, reserved, wideBuffer, dwOptions, samDesired, securityAttributes, phkResult, disposition);
}
/// @brief Dynamic wrapper for `Ordinal #1005` (ord=1005 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=12B).
using TFnOrdinal_1005 = std::int32_t(CBNT_WINAPI*)(void* context, const std::uint16_t* inputWords, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_1005, LoadError> ResolveOrdinal_1005() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1005>(s_cache, ModuleName, 1005U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1005(void* context, const std::uint16_t* inputWords, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_1005();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputWords, outPointer);
}
/// @brief Dynamic wrapper for `Ordinal #1006` (ord=1006 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnOrdinal_1006 = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult);
[[nodiscard]] inline std::expected<TFnOrdinal_1006, LoadError> ResolveOrdinal_1006() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1006>(s_cache, ModuleName, 1006U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1006(HKEY hKey, const wchar_t* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult) noexcept
{
    const auto fn = ResolveOrdinal_1006();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, ulOptions, samDesired, phkResult);
}
/// @brief Dynamic wrapper for `Ordinal #1007` (ord=1007 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=12B).
using TFnOrdinal_1007 = std::int32_t(CBNT_WINAPI*)(void* context, const char* text, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_1007, LoadError> ResolveOrdinal_1007() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1007>(s_cache, ModuleName, 1007U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1007(void* context, const char* text, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_1007();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, outPointer);
}
/// @brief Dynamic wrapper for `Ordinal #1008` (ord=1008 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnOrdinal_1008 = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, std::uint32_t reserved, char* buffer, std::uint32_t dwOptions, std::uint32_t samDesired, void* securityAttributes, HKEY* phkResult, std::uint32_t* disposition);
[[nodiscard]] inline std::expected<TFnOrdinal_1008, LoadError> ResolveOrdinal_1008() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1008>(s_cache, ModuleName, 1008U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1008(HKEY hKey, const char* subKey, std::uint32_t reserved, char* buffer, std::uint32_t dwOptions, std::uint32_t samDesired, void* securityAttributes, HKEY* phkResult, std::uint32_t* disposition) noexcept
{
    const auto fn = ResolveOrdinal_1008();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, reserved, buffer, dwOptions, samDesired, securityAttributes, phkResult, disposition);
}
/// @brief Dynamic wrapper for `Ordinal #1009` (ord=1009 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=12B).
using TFnOrdinal_1009 = std::int32_t(CBNT_WINAPI*)(void* context, const char* text, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_1009, LoadError> ResolveOrdinal_1009() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1009>(s_cache, ModuleName, 1009U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1009(void* context, const char* text, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_1009();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, outPointer);
}
/// @brief Dynamic wrapper for `Ordinal #1010` (ord=1010 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnOrdinal_1010 = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult);
[[nodiscard]] inline std::expected<TFnOrdinal_1010, LoadError> ResolveOrdinal_1010() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1010>(s_cache, ModuleName, 1010U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1010(HKEY hKey, const char* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult) noexcept
{
    const auto fn = ResolveOrdinal_1010();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, ulOptions, samDesired, phkResult);
}
/// @brief Dynamic wrapper for `Ordinal #1011` (ord=1011 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnOrdinal_1011 = std::int32_t(CBNT_WINAPI*)(HKEY hKey);
[[nodiscard]] inline std::expected<TFnOrdinal_1011, LoadError> ResolveOrdinal_1011() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1011>(s_cache, ModuleName, 1011U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1011(HKEY hKey) noexcept
{
    const auto fn = ResolveOrdinal_1011();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=2000 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_2000 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t param, std::int32_t value, void** outPointer, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_2000, LoadError> ResolveOrdinal_2000() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_2000>(s_cache, ModuleName, 2000U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_2000(std::uintptr_t param, std::int32_t value, void** outPointer, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_2000();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(param, value, outPointer, outValue);
}
/// @brief Dynamic wrapper for `CertAddCRLContextToStore` (ord=1020 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertAddCRLContextToStore = std::int32_t(CBNT_WINAPI*)(void* hCertStore, const void* pCrlContext, std::uint32_t dwAddDisposition, void* ppStoreContext);
[[nodiscard]] inline std::expected<TFnCertAddCRLContextToStore, LoadError> ResolveCertAddCRLContextToStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddCRLContextToStore>(s_cache, ModuleName, "CertAddCRLContextToStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertAddCRLContextToStore(void* hCertStore, const void* pCrlContext, std::uint32_t dwAddDisposition, void* ppStoreContext) noexcept
{
    const auto fn = ResolveCertAddCRLContextToStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, pCrlContext, dwAddDisposition, ppStoreContext);
}
/// @brief Dynamic wrapper for `CertAddCRLLinkToStore` (ord=1021 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertAddCRLLinkToStore = std::int32_t(CBNT_WINAPI*)(void* hCertStore, const void* pCrlContext, std::uint32_t dwAddDisposition, void* ppStoreContext);
[[nodiscard]] inline std::expected<TFnCertAddCRLLinkToStore, LoadError> ResolveCertAddCRLLinkToStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddCRLLinkToStore>(s_cache, ModuleName, "CertAddCRLLinkToStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertAddCRLLinkToStore(void* hCertStore, const void* pCrlContext, std::uint32_t dwAddDisposition, void* ppStoreContext) noexcept
{
    const auto fn = ResolveCertAddCRLLinkToStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, pCrlContext, dwAddDisposition, ppStoreContext);
}
/// @brief Dynamic wrapper for `CertAddCTLContextToStore` (ord=1022 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertAddCTLContextToStore = std::int32_t(CBNT_WINAPI*)(void* hCertStore, const void* pCtlContext, std::uint32_t dwAddDisposition, void* ppStoreContext);
[[nodiscard]] inline std::expected<TFnCertAddCTLContextToStore, LoadError> ResolveCertAddCTLContextToStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddCTLContextToStore>(s_cache, ModuleName, "CertAddCTLContextToStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertAddCTLContextToStore(void* hCertStore, const void* pCtlContext, std::uint32_t dwAddDisposition, void* ppStoreContext) noexcept
{
    const auto fn = ResolveCertAddCTLContextToStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, pCtlContext, dwAddDisposition, ppStoreContext);
}
/// @brief Dynamic wrapper for `CertAddCTLLinkToStore` (ord=1023 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertAddCTLLinkToStore = std::int32_t(CBNT_WINAPI*)(void* hCertStore, const void* pCtlContext, std::uint32_t dwAddDisposition, void* ppStoreContext);
[[nodiscard]] inline std::expected<TFnCertAddCTLLinkToStore, LoadError> ResolveCertAddCTLLinkToStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddCTLLinkToStore>(s_cache, ModuleName, "CertAddCTLLinkToStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertAddCTLLinkToStore(void* hCertStore, const void* pCtlContext, std::uint32_t dwAddDisposition, void* ppStoreContext) noexcept
{
    const auto fn = ResolveCertAddCTLLinkToStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, pCtlContext, dwAddDisposition, ppStoreContext);
}
/// @brief Dynamic wrapper for `CertAddCertificateContextToStore` (ord=1024 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertAddCertificateContextToStore = std::int32_t(CBNT_WINAPI*)(void* hCertStore, const void* pCertContext, std::uint32_t dwAddDisposition, void* ppStoreContext);
[[nodiscard]] inline std::expected<TFnCertAddCertificateContextToStore, LoadError> ResolveCertAddCertificateContextToStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddCertificateContextToStore>(s_cache, ModuleName, "CertAddCertificateContextToStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertAddCertificateContextToStore(void* hCertStore, const void* pCertContext, std::uint32_t dwAddDisposition, void* ppStoreContext) noexcept
{
    const auto fn = ResolveCertAddCertificateContextToStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, pCertContext, dwAddDisposition, ppStoreContext);
}
/// @brief Dynamic wrapper for `CertAddCertificateLinkToStore` (ord=1025 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertAddCertificateLinkToStore = std::int32_t(CBNT_WINAPI*)(void* hCertStore, const void* pCertContext, std::uint32_t dwAddDisposition, void* ppStoreContext);
[[nodiscard]] inline std::expected<TFnCertAddCertificateLinkToStore, LoadError> ResolveCertAddCertificateLinkToStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddCertificateLinkToStore>(s_cache, ModuleName, "CertAddCertificateLinkToStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertAddCertificateLinkToStore(void* hCertStore, const void* pCertContext, std::uint32_t dwAddDisposition, void* ppStoreContext) noexcept
{
    const auto fn = ResolveCertAddCertificateLinkToStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, pCertContext, dwAddDisposition, ppStoreContext);
}
/// @brief Dynamic wrapper for `CertAddEncodedCRLToStore` (ord=1026 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCertAddEncodedCRLToStore = std::int32_t(CBNT_WINAPI*)(void* hCertStore, std::uint32_t dwCertEncodingType, const std::uint8_t* pbCrlEncoded, std::uint32_t cbCrlEncoded, std::uint32_t dwAddDisposition, void* ppCrlContext);
[[nodiscard]] inline std::expected<TFnCertAddEncodedCRLToStore, LoadError> ResolveCertAddEncodedCRLToStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddEncodedCRLToStore>(s_cache, ModuleName, "CertAddEncodedCRLToStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertAddEncodedCRLToStore(void* hCertStore, std::uint32_t dwCertEncodingType, const std::uint8_t* pbCrlEncoded, std::uint32_t cbCrlEncoded, std::uint32_t dwAddDisposition, void* ppCrlContext) noexcept
{
    const auto fn = ResolveCertAddEncodedCRLToStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, dwCertEncodingType, pbCrlEncoded, cbCrlEncoded, dwAddDisposition, ppCrlContext);
}
/// @brief Dynamic wrapper for `CertAddEncodedCTLToStore` (ord=1027 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCertAddEncodedCTLToStore = std::int32_t(CBNT_WINAPI*)(void* hCertStore, std::uint32_t dwMsgAndCertEncodingType, const std::uint8_t* pbCtlEncoded, std::uint32_t cbCtlEncoded, std::uint32_t dwAddDisposition, void* ppCtlContext);
[[nodiscard]] inline std::expected<TFnCertAddEncodedCTLToStore, LoadError> ResolveCertAddEncodedCTLToStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddEncodedCTLToStore>(s_cache, ModuleName, "CertAddEncodedCTLToStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertAddEncodedCTLToStore(void* hCertStore, std::uint32_t dwMsgAndCertEncodingType, const std::uint8_t* pbCtlEncoded, std::uint32_t cbCtlEncoded, std::uint32_t dwAddDisposition, void* ppCtlContext) noexcept
{
    const auto fn = ResolveCertAddEncodedCTLToStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, dwMsgAndCertEncodingType, pbCtlEncoded, cbCtlEncoded, dwAddDisposition, ppCtlContext);
}
/// @brief Dynamic wrapper for `CertAddEncodedCertificateToStore` (ord=1028 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCertAddEncodedCertificateToStore = std::int32_t(CBNT_WINAPI*)(void* hCertStore, std::uint32_t dwCertEncodingType, const std::uint8_t* pbCertEncoded, std::uint32_t cbCertEncoded, std::uint32_t dwAddDisposition, void* ppCertContext);
[[nodiscard]] inline std::expected<TFnCertAddEncodedCertificateToStore, LoadError> ResolveCertAddEncodedCertificateToStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddEncodedCertificateToStore>(s_cache, ModuleName, "CertAddEncodedCertificateToStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertAddEncodedCertificateToStore(void* hCertStore, std::uint32_t dwCertEncodingType, const std::uint8_t* pbCertEncoded, std::uint32_t cbCertEncoded, std::uint32_t dwAddDisposition, void* ppCertContext) noexcept
{
    const auto fn = ResolveCertAddEncodedCertificateToStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, dwCertEncodingType, pbCertEncoded, cbCertEncoded, dwAddDisposition, ppCertContext);
}
/// @brief Dynamic wrapper for `CertAddEncodedCertificateToSystemStoreA` (ord=1029 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertAddEncodedCertificateToSystemStoreA = std::int32_t(CBNT_WINAPI*)(const char* szCertStoreName, const std::uint8_t* pbCertEncoded, std::uint32_t cbCertEncoded);
[[nodiscard]] inline std::expected<TFnCertAddEncodedCertificateToSystemStoreA, LoadError> ResolveCertAddEncodedCertificateToSystemStoreA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddEncodedCertificateToSystemStoreA>(s_cache, ModuleName, "CertAddEncodedCertificateToSystemStoreA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertAddEncodedCertificateToSystemStoreA(const char* szCertStoreName, const std::uint8_t* pbCertEncoded, std::uint32_t cbCertEncoded) noexcept
{
    const auto fn = ResolveCertAddEncodedCertificateToSystemStoreA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(szCertStoreName, pbCertEncoded, cbCertEncoded);
}
/// @brief Dynamic wrapper for `CertAddEncodedCertificateToSystemStoreW` (ord=1030 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertAddEncodedCertificateToSystemStoreW = std::int32_t(CBNT_WINAPI*)(const wchar_t* szCertStoreName, const std::uint8_t* pbCertEncoded, std::uint32_t cbCertEncoded);
[[nodiscard]] inline std::expected<TFnCertAddEncodedCertificateToSystemStoreW, LoadError> ResolveCertAddEncodedCertificateToSystemStoreW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddEncodedCertificateToSystemStoreW>(s_cache, ModuleName, "CertAddEncodedCertificateToSystemStoreW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertAddEncodedCertificateToSystemStoreW(const wchar_t* szCertStoreName, const std::uint8_t* pbCertEncoded, std::uint32_t cbCertEncoded) noexcept
{
    const auto fn = ResolveCertAddEncodedCertificateToSystemStoreW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(szCertStoreName, pbCertEncoded, cbCertEncoded);
}
/// @brief Dynamic wrapper for `CertAddEnhancedKeyUsageIdentifier` (ord=1031 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertAddEnhancedKeyUsageIdentifier = std::int32_t(CBNT_WINAPI*)(const void* pCertContext, const char* pszUsageIdentifier);
[[nodiscard]] inline std::expected<TFnCertAddEnhancedKeyUsageIdentifier, LoadError> ResolveCertAddEnhancedKeyUsageIdentifier() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddEnhancedKeyUsageIdentifier>(s_cache, ModuleName, "CertAddEnhancedKeyUsageIdentifier");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertAddEnhancedKeyUsageIdentifier(const void* pCertContext, const char* pszUsageIdentifier) noexcept
{
    const auto fn = ResolveCertAddEnhancedKeyUsageIdentifier();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCertContext, pszUsageIdentifier);
}
/// @brief Dynamic wrapper for `CertAddRefServerOcspResponse` (ord=1032 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertAddRefServerOcspResponse = void(CBNT_WINAPI*)(void* hServerOcspResponse);
[[nodiscard]] inline std::expected<TFnCertAddRefServerOcspResponse, LoadError> ResolveCertAddRefServerOcspResponse() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddRefServerOcspResponse>(s_cache, ModuleName, "CertAddRefServerOcspResponse");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCertAddRefServerOcspResponse(void* hServerOcspResponse) noexcept
{
    const auto fn = ResolveCertAddRefServerOcspResponse();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hServerOcspResponse);
    return {};
}
/// @brief Dynamic wrapper for `CertAddRefServerOcspResponseContext` (ord=1033 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertAddRefServerOcspResponseContext = void(CBNT_WINAPI*)(const void* pServerOcspResponseContext);
[[nodiscard]] inline std::expected<TFnCertAddRefServerOcspResponseContext, LoadError> ResolveCertAddRefServerOcspResponseContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddRefServerOcspResponseContext>(s_cache, ModuleName, "CertAddRefServerOcspResponseContext");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCertAddRefServerOcspResponseContext(const void* pServerOcspResponseContext) noexcept
{
    const auto fn = ResolveCertAddRefServerOcspResponseContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pServerOcspResponseContext);
    return {};
}
/// @brief Dynamic wrapper for `CertAddSerializedElementToStore` (ord=1034 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnCertAddSerializedElementToStore = std::int32_t(CBNT_WINAPI*)(void* hCertStore, const std::uint8_t* pbElement, std::uint32_t cbElement, std::uint32_t dwAddDisposition, std::uint32_t dwFlags, std::uint32_t dwContextTypeFlags, std::uint32_t* pdwContextType, void** ppvContext);
[[nodiscard]] inline std::expected<TFnCertAddSerializedElementToStore, LoadError> ResolveCertAddSerializedElementToStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddSerializedElementToStore>(s_cache, ModuleName, "CertAddSerializedElementToStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertAddSerializedElementToStore(void* hCertStore, const std::uint8_t* pbElement, std::uint32_t cbElement, std::uint32_t dwAddDisposition, std::uint32_t dwFlags, std::uint32_t dwContextTypeFlags, std::uint32_t* pdwContextType, void** ppvContext) noexcept
{
    const auto fn = ResolveCertAddSerializedElementToStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, pbElement, cbElement, dwAddDisposition, dwFlags, dwContextTypeFlags, pdwContextType, ppvContext);
}
/// @brief Dynamic wrapper for `CertAddStoreToCollection` (ord=1035 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertAddStoreToCollection = std::int32_t(CBNT_WINAPI*)(void* hCollectionStore, void* hSiblingStore, std::uint32_t dwUpdateFlags, std::uint32_t dwPriority);
[[nodiscard]] inline std::expected<TFnCertAddStoreToCollection, LoadError> ResolveCertAddStoreToCollection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAddStoreToCollection>(s_cache, ModuleName, "CertAddStoreToCollection");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertAddStoreToCollection(void* hCollectionStore, void* hSiblingStore, std::uint32_t dwUpdateFlags, std::uint32_t dwPriority) noexcept
{
    const auto fn = ResolveCertAddStoreToCollection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCollectionStore, hSiblingStore, dwUpdateFlags, dwPriority);
}
/// @brief Dynamic wrapper for `CertAlgIdToOID` (ord=1036 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertAlgIdToOID = const char*(CBNT_WINAPI*)(std::uint32_t dwAlgId);
[[nodiscard]] inline std::expected<TFnCertAlgIdToOID, LoadError> ResolveCertAlgIdToOID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertAlgIdToOID>(s_cache, ModuleName, "CertAlgIdToOID");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeCertAlgIdToOID(std::uint32_t dwAlgId) noexcept
{
    const auto fn = ResolveCertAlgIdToOID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwAlgId);
}
/// @brief Dynamic wrapper for `CertCloseServerOcspResponse` (ord=1037 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertCloseServerOcspResponse = void(CBNT_WINAPI*)(void* hServerOcspResponse, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCertCloseServerOcspResponse, LoadError> ResolveCertCloseServerOcspResponse() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertCloseServerOcspResponse>(s_cache, ModuleName, "CertCloseServerOcspResponse");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCertCloseServerOcspResponse(void* hServerOcspResponse, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCertCloseServerOcspResponse();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hServerOcspResponse, dwFlags);
    return {};
}
/// @brief Dynamic wrapper for `CertCloseStore` (ord=1038 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertCloseStore = std::int32_t(CBNT_WINAPI*)(void* hCertStore, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCertCloseStore, LoadError> ResolveCertCloseStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertCloseStore>(s_cache, ModuleName, "CertCloseStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertCloseStore(void* hCertStore, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCertCloseStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, dwFlags);
}
/// @brief Dynamic wrapper for `CertCompareCertificate` (ord=1039 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertCompareCertificate = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const void* pCertId1, const void* pCertId2);
[[nodiscard]] inline std::expected<TFnCertCompareCertificate, LoadError> ResolveCertCompareCertificate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertCompareCertificate>(s_cache, ModuleName, "CertCompareCertificate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertCompareCertificate(std::uint32_t dwCertEncodingType, const void* pCertId1, const void* pCertId2) noexcept
{
    const auto fn = ResolveCertCompareCertificate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, pCertId1, pCertId2);
}
/// @brief Dynamic wrapper for `CertCompareCertificateName` (ord=1040 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertCompareCertificateName = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const void* pCertName1, const void* pCertName2);
[[nodiscard]] inline std::expected<TFnCertCompareCertificateName, LoadError> ResolveCertCompareCertificateName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertCompareCertificateName>(s_cache, ModuleName, "CertCompareCertificateName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertCompareCertificateName(std::uint32_t dwCertEncodingType, const void* pCertName1, const void* pCertName2) noexcept
{
    const auto fn = ResolveCertCompareCertificateName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, pCertName1, pCertName2);
}
/// @brief Dynamic wrapper for `CertCompareIntegerBlob` (ord=1041 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertCompareIntegerBlob = std::int32_t(CBNT_WINAPI*)(const void* pInt1, const void* pInt2);
[[nodiscard]] inline std::expected<TFnCertCompareIntegerBlob, LoadError> ResolveCertCompareIntegerBlob() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertCompareIntegerBlob>(s_cache, ModuleName, "CertCompareIntegerBlob");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertCompareIntegerBlob(const void* pInt1, const void* pInt2) noexcept
{
    const auto fn = ResolveCertCompareIntegerBlob();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pInt1, pInt2);
}
/// @brief Dynamic wrapper for `CertComparePublicKeyInfo` (ord=1042 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertComparePublicKeyInfo = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const void* pPublicKey1, const void* pPublicKey2);
[[nodiscard]] inline std::expected<TFnCertComparePublicKeyInfo, LoadError> ResolveCertComparePublicKeyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertComparePublicKeyInfo>(s_cache, ModuleName, "CertComparePublicKeyInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertComparePublicKeyInfo(std::uint32_t dwCertEncodingType, const void* pPublicKey1, const void* pPublicKey2) noexcept
{
    const auto fn = ResolveCertComparePublicKeyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, pPublicKey1, pPublicKey2);
}
/// @brief Dynamic wrapper for `CertControlStore` (ord=1043 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertControlStore = std::int32_t(CBNT_WINAPI*)(void* hCertStore, std::uint32_t dwFlags, std::uint32_t dwCtrlType, const void* pvCtrlPara);
[[nodiscard]] inline std::expected<TFnCertControlStore, LoadError> ResolveCertControlStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertControlStore>(s_cache, ModuleName, "CertControlStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertControlStore(void* hCertStore, std::uint32_t dwFlags, std::uint32_t dwCtrlType, const void* pvCtrlPara) noexcept
{
    const auto fn = ResolveCertControlStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, dwFlags, dwCtrlType, pvCtrlPara);
}
/// @brief Dynamic wrapper for `CertCreateCRLContext` (ord=1044 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertCreateCRLContext = const void*(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const std::uint8_t* pbCrlEncoded, std::uint32_t cbCrlEncoded);
[[nodiscard]] inline std::expected<TFnCertCreateCRLContext, LoadError> ResolveCertCreateCRLContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertCreateCRLContext>(s_cache, ModuleName, "CertCreateCRLContext");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertCreateCRLContext(std::uint32_t dwCertEncodingType, const std::uint8_t* pbCrlEncoded, std::uint32_t cbCrlEncoded) noexcept
{
    const auto fn = ResolveCertCreateCRLContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, pbCrlEncoded, cbCrlEncoded);
}
/// @brief Dynamic wrapper for `CertCreateCTLContext` (ord=1045 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertCreateCTLContext = const void*(CBNT_WINAPI*)(std::uint32_t dwMsgAndCertEncodingType, const std::uint8_t* pbCtlEncoded, std::uint32_t cbCtlEncoded);
[[nodiscard]] inline std::expected<TFnCertCreateCTLContext, LoadError> ResolveCertCreateCTLContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertCreateCTLContext>(s_cache, ModuleName, "CertCreateCTLContext");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertCreateCTLContext(std::uint32_t dwMsgAndCertEncodingType, const std::uint8_t* pbCtlEncoded, std::uint32_t cbCtlEncoded) noexcept
{
    const auto fn = ResolveCertCreateCTLContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwMsgAndCertEncodingType, pbCtlEncoded, cbCtlEncoded);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=1046 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnCertCreateCTLEntryFromCertificateContextProperties = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, std::uint32_t flags, const void* inputBuffer2, std::uint32_t flags2, void* context, const void* inputBuffer3, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnCertCreateCTLEntryFromCertificateContextProperties, LoadError> ResolveCertCreateCTLEntryFromCertificateContextProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertCreateCTLEntryFromCertificateContextProperties>(s_cache, ModuleName, "CertCreateCTLEntryFromCertificateContextProperties");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertCreateCTLEntryFromCertificateContextProperties(const void* inputBuffer, std::uint32_t flags, const void* inputBuffer2, std::uint32_t flags2, void* context, const void* inputBuffer3, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveCertCreateCTLEntryFromCertificateContextProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, flags, inputBuffer2, flags2, context, inputBuffer3, outValue);
}
/// @brief Dynamic wrapper for `CertCreateCertificateChainEngine` (ord=1047 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertCreateCertificateChainEngine = std::int32_t(CBNT_WINAPI*)(const void* pConfig, void* phChainEngine);
[[nodiscard]] inline std::expected<TFnCertCreateCertificateChainEngine, LoadError> ResolveCertCreateCertificateChainEngine() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertCreateCertificateChainEngine>(s_cache, ModuleName, "CertCreateCertificateChainEngine");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertCreateCertificateChainEngine(const void* pConfig, void* phChainEngine) noexcept
{
    const auto fn = ResolveCertCreateCertificateChainEngine();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pConfig, phChainEngine);
}
/// @brief Dynamic wrapper for `CertCreateCertificateContext` (ord=1048 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertCreateCertificateContext = const void*(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const std::uint8_t* pbCertEncoded, std::uint32_t cbCertEncoded);
[[nodiscard]] inline std::expected<TFnCertCreateCertificateContext, LoadError> ResolveCertCreateCertificateContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertCreateCertificateContext>(s_cache, ModuleName, "CertCreateCertificateContext");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertCreateCertificateContext(std::uint32_t dwCertEncodingType, const std::uint8_t* pbCertEncoded, std::uint32_t cbCertEncoded) noexcept
{
    const auto fn = ResolveCertCreateCertificateContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, pbCertEncoded, cbCertEncoded);
}
/// @brief Dynamic wrapper for `CertCreateContext` (ord=1049 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCertCreateContext = const void*(CBNT_WINAPI*)(std::uint32_t dwContextType, std::uint32_t dwEncodingType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint32_t dwFlags, const void* pCreatePara);
[[nodiscard]] inline std::expected<TFnCertCreateContext, LoadError> ResolveCertCreateContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertCreateContext>(s_cache, ModuleName, "CertCreateContext");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertCreateContext(std::uint32_t dwContextType, std::uint32_t dwEncodingType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint32_t dwFlags, const void* pCreatePara) noexcept
{
    const auto fn = ResolveCertCreateContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwContextType, dwEncodingType, pbEncoded, cbEncoded, dwFlags, pCreatePara);
}
/// @brief Dynamic wrapper for `CertCreateSelfSignCertificate` (ord=1050 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnCertCreateSelfSignCertificate = const void*(CBNT_WINAPI*)(std::uintptr_t hCryptProvOrNCryptKey, const void* pSubjectIssuerBlob, std::uint32_t dwFlags, const void* pKeyProvInfo, const void* pSignatureAlgorithm, void* pStartTime, void* pEndTime, const void* pExtensions);
[[nodiscard]] inline std::expected<TFnCertCreateSelfSignCertificate, LoadError> ResolveCertCreateSelfSignCertificate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertCreateSelfSignCertificate>(s_cache, ModuleName, "CertCreateSelfSignCertificate");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertCreateSelfSignCertificate(std::uintptr_t hCryptProvOrNCryptKey, const void* pSubjectIssuerBlob, std::uint32_t dwFlags, const void* pKeyProvInfo, const void* pSignatureAlgorithm, void* pStartTime, void* pEndTime, const void* pExtensions) noexcept
{
    const auto fn = ResolveCertCreateSelfSignCertificate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProvOrNCryptKey, pSubjectIssuerBlob, dwFlags, pKeyProvInfo, pSignatureAlgorithm, pStartTime, pEndTime, pExtensions);
}
/// @brief Dynamic wrapper for `CertDeleteCRLFromStore` (ord=1051 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertDeleteCRLFromStore = std::int32_t(CBNT_WINAPI*)(const void* pCrlContext);
[[nodiscard]] inline std::expected<TFnCertDeleteCRLFromStore, LoadError> ResolveCertDeleteCRLFromStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertDeleteCRLFromStore>(s_cache, ModuleName, "CertDeleteCRLFromStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertDeleteCRLFromStore(const void* pCrlContext) noexcept
{
    const auto fn = ResolveCertDeleteCRLFromStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCrlContext);
}
/// @brief Dynamic wrapper for `CertDeleteCTLFromStore` (ord=1052 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertDeleteCTLFromStore = std::int32_t(CBNT_WINAPI*)(const void* pCtlContext);
[[nodiscard]] inline std::expected<TFnCertDeleteCTLFromStore, LoadError> ResolveCertDeleteCTLFromStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertDeleteCTLFromStore>(s_cache, ModuleName, "CertDeleteCTLFromStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertDeleteCTLFromStore(const void* pCtlContext) noexcept
{
    const auto fn = ResolveCertDeleteCTLFromStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCtlContext);
}
/// @brief Dynamic wrapper for `CertDeleteCertificateFromStore` (ord=1053 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertDeleteCertificateFromStore = std::int32_t(CBNT_WINAPI*)(const void* pCertContext);
[[nodiscard]] inline std::expected<TFnCertDeleteCertificateFromStore, LoadError> ResolveCertDeleteCertificateFromStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertDeleteCertificateFromStore>(s_cache, ModuleName, "CertDeleteCertificateFromStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertDeleteCertificateFromStore(const void* pCertContext) noexcept
{
    const auto fn = ResolveCertDeleteCertificateFromStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCertContext);
}
/// @brief Dynamic wrapper for `CertDuplicateCRLContext` (ord=1054 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertDuplicateCRLContext = const void*(CBNT_WINAPI*)(const void* pCrlContext);
[[nodiscard]] inline std::expected<TFnCertDuplicateCRLContext, LoadError> ResolveCertDuplicateCRLContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertDuplicateCRLContext>(s_cache, ModuleName, "CertDuplicateCRLContext");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertDuplicateCRLContext(const void* pCrlContext) noexcept
{
    const auto fn = ResolveCertDuplicateCRLContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCrlContext);
}
/// @brief Dynamic wrapper for `CertDuplicateCTLContext` (ord=1055 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertDuplicateCTLContext = const void*(CBNT_WINAPI*)(const void* pCtlContext);
[[nodiscard]] inline std::expected<TFnCertDuplicateCTLContext, LoadError> ResolveCertDuplicateCTLContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertDuplicateCTLContext>(s_cache, ModuleName, "CertDuplicateCTLContext");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertDuplicateCTLContext(const void* pCtlContext) noexcept
{
    const auto fn = ResolveCertDuplicateCTLContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCtlContext);
}
/// @brief Dynamic wrapper for `CertDuplicateCertificateChain` (ord=1056 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertDuplicateCertificateChain = const void*(CBNT_WINAPI*)(const void* pChainContext);
[[nodiscard]] inline std::expected<TFnCertDuplicateCertificateChain, LoadError> ResolveCertDuplicateCertificateChain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertDuplicateCertificateChain>(s_cache, ModuleName, "CertDuplicateCertificateChain");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertDuplicateCertificateChain(const void* pChainContext) noexcept
{
    const auto fn = ResolveCertDuplicateCertificateChain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pChainContext);
}
/// @brief Dynamic wrapper for `CertDuplicateCertificateContext` (ord=1057 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertDuplicateCertificateContext = const void*(CBNT_WINAPI*)(const void* pCertContext);
[[nodiscard]] inline std::expected<TFnCertDuplicateCertificateContext, LoadError> ResolveCertDuplicateCertificateContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertDuplicateCertificateContext>(s_cache, ModuleName, "CertDuplicateCertificateContext");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertDuplicateCertificateContext(const void* pCertContext) noexcept
{
    const auto fn = ResolveCertDuplicateCertificateContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCertContext);
}
/// @brief Dynamic wrapper for `CertDuplicateStore` (ord=1058 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertDuplicateStore = void*(CBNT_WINAPI*)(void* hCertStore);
[[nodiscard]] inline std::expected<TFnCertDuplicateStore, LoadError> ResolveCertDuplicateStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertDuplicateStore>(s_cache, ModuleName, "CertDuplicateStore");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCertDuplicateStore(void* hCertStore) noexcept
{
    const auto fn = ResolveCertDuplicateStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore);
}
/// @brief Dynamic wrapper for `CertEnumCRLContextProperties` (ord=1059 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertEnumCRLContextProperties = std::uint32_t(CBNT_WINAPI*)(const void* pCrlContext, std::uint32_t dwPropId);
[[nodiscard]] inline std::expected<TFnCertEnumCRLContextProperties, LoadError> ResolveCertEnumCRLContextProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertEnumCRLContextProperties>(s_cache, ModuleName, "CertEnumCRLContextProperties");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCertEnumCRLContextProperties(const void* pCrlContext, std::uint32_t dwPropId) noexcept
{
    const auto fn = ResolveCertEnumCRLContextProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCrlContext, dwPropId);
}
/// @brief Dynamic wrapper for `CertEnumCRLsInStore` (ord=1060 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertEnumCRLsInStore = const void*(CBNT_WINAPI*)(void* hCertStore, const void* pPrevCrlContext);
[[nodiscard]] inline std::expected<TFnCertEnumCRLsInStore, LoadError> ResolveCertEnumCRLsInStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertEnumCRLsInStore>(s_cache, ModuleName, "CertEnumCRLsInStore");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertEnumCRLsInStore(void* hCertStore, const void* pPrevCrlContext) noexcept
{
    const auto fn = ResolveCertEnumCRLsInStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, pPrevCrlContext);
}
/// @brief Dynamic wrapper for `CertEnumCTLContextProperties` (ord=1061 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertEnumCTLContextProperties = std::uint32_t(CBNT_WINAPI*)(const void* pCtlContext, std::uint32_t dwPropId);
[[nodiscard]] inline std::expected<TFnCertEnumCTLContextProperties, LoadError> ResolveCertEnumCTLContextProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertEnumCTLContextProperties>(s_cache, ModuleName, "CertEnumCTLContextProperties");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCertEnumCTLContextProperties(const void* pCtlContext, std::uint32_t dwPropId) noexcept
{
    const auto fn = ResolveCertEnumCTLContextProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCtlContext, dwPropId);
}
/// @brief Dynamic wrapper for `CertEnumCTLsInStore` (ord=1062 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertEnumCTLsInStore = const void*(CBNT_WINAPI*)(void* hCertStore, const void* pPrevCtlContext);
[[nodiscard]] inline std::expected<TFnCertEnumCTLsInStore, LoadError> ResolveCertEnumCTLsInStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertEnumCTLsInStore>(s_cache, ModuleName, "CertEnumCTLsInStore");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertEnumCTLsInStore(void* hCertStore, const void* pPrevCtlContext) noexcept
{
    const auto fn = ResolveCertEnumCTLsInStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, pPrevCtlContext);
}
/// @brief Dynamic wrapper for `CertEnumCertificateContextProperties` (ord=1063 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertEnumCertificateContextProperties = std::uint32_t(CBNT_WINAPI*)(const void* pCertContext, std::uint32_t dwPropId);
[[nodiscard]] inline std::expected<TFnCertEnumCertificateContextProperties, LoadError> ResolveCertEnumCertificateContextProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertEnumCertificateContextProperties>(s_cache, ModuleName, "CertEnumCertificateContextProperties");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCertEnumCertificateContextProperties(const void* pCertContext, std::uint32_t dwPropId) noexcept
{
    const auto fn = ResolveCertEnumCertificateContextProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCertContext, dwPropId);
}
/// @brief Dynamic wrapper for `CertEnumCertificatesInStore` (ord=1064 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertEnumCertificatesInStore = const void*(CBNT_WINAPI*)(void* hCertStore, const void* pPrevCertContext);
[[nodiscard]] inline std::expected<TFnCertEnumCertificatesInStore, LoadError> ResolveCertEnumCertificatesInStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertEnumCertificatesInStore>(s_cache, ModuleName, "CertEnumCertificatesInStore");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertEnumCertificatesInStore(void* hCertStore, const void* pPrevCertContext) noexcept
{
    const auto fn = ResolveCertEnumCertificatesInStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, pPrevCertContext);
}
/// @brief Dynamic wrapper for `CertEnumPhysicalStore` (ord=1065 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertEnumPhysicalStore = std::int32_t(CBNT_WINAPI*)(const void* pvSystemStore, std::uint32_t dwFlags, void* pvArg, void* pfnEnum);
[[nodiscard]] inline std::expected<TFnCertEnumPhysicalStore, LoadError> ResolveCertEnumPhysicalStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertEnumPhysicalStore>(s_cache, ModuleName, "CertEnumPhysicalStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertEnumPhysicalStore(const void* pvSystemStore, std::uint32_t dwFlags, void* pvArg, void* pfnEnum) noexcept
{
    const auto fn = ResolveCertEnumPhysicalStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvSystemStore, dwFlags, pvArg, pfnEnum);
}
/// @brief Dynamic wrapper for `CertEnumSubjectInSortedCTL` (ord=1066 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertEnumSubjectInSortedCTL = std::int32_t(CBNT_WINAPI*)(const void* pCtlContext, void** ppvNextSubject, const void* pSubjectIdentifier, const void* pEncodedAttributes);
[[nodiscard]] inline std::expected<TFnCertEnumSubjectInSortedCTL, LoadError> ResolveCertEnumSubjectInSortedCTL() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertEnumSubjectInSortedCTL>(s_cache, ModuleName, "CertEnumSubjectInSortedCTL");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertEnumSubjectInSortedCTL(const void* pCtlContext, void** ppvNextSubject, const void* pSubjectIdentifier, const void* pEncodedAttributes) noexcept
{
    const auto fn = ResolveCertEnumSubjectInSortedCTL();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCtlContext, ppvNextSubject, pSubjectIdentifier, pEncodedAttributes);
}
/// @brief Dynamic wrapper for `CertEnumSystemStore` (ord=1067 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertEnumSystemStore = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwFlags, void* pvSystemStoreLocationPara, void* pvArg, void* pfnEnum);
[[nodiscard]] inline std::expected<TFnCertEnumSystemStore, LoadError> ResolveCertEnumSystemStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertEnumSystemStore>(s_cache, ModuleName, "CertEnumSystemStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertEnumSystemStore(std::uint32_t dwFlags, void* pvSystemStoreLocationPara, void* pvArg, void* pfnEnum) noexcept
{
    const auto fn = ResolveCertEnumSystemStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwFlags, pvSystemStoreLocationPara, pvArg, pfnEnum);
}
/// @brief Dynamic wrapper for `CertEnumSystemStoreLocation` (ord=1068 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertEnumSystemStoreLocation = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwFlags, void* pvArg, void* pfnEnum);
[[nodiscard]] inline std::expected<TFnCertEnumSystemStoreLocation, LoadError> ResolveCertEnumSystemStoreLocation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertEnumSystemStoreLocation>(s_cache, ModuleName, "CertEnumSystemStoreLocation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertEnumSystemStoreLocation(std::uint32_t dwFlags, void* pvArg, void* pfnEnum) noexcept
{
    const auto fn = ResolveCertEnumSystemStoreLocation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwFlags, pvArg, pfnEnum);
}
/// @brief Dynamic wrapper for `CertFindAttribute` (ord=1069 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertFindAttribute = const void*(CBNT_WINAPI*)(const char* pszObjId, std::uint32_t cAttr, void* rgAttr);
[[nodiscard]] inline std::expected<TFnCertFindAttribute, LoadError> ResolveCertFindAttribute() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFindAttribute>(s_cache, ModuleName, "CertFindAttribute");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertFindAttribute(const char* pszObjId, std::uint32_t cAttr, void* rgAttr) noexcept
{
    const auto fn = ResolveCertFindAttribute();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszObjId, cAttr, rgAttr);
}
/// @brief Dynamic wrapper for `CertFindCRLInStore` (ord=1070 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCertFindCRLInStore = const void*(CBNT_WINAPI*)(void* hCertStore, std::uint32_t dwCertEncodingType, std::uint32_t dwFindFlags, std::uint32_t dwFindType, const void* pvFindPara, const void* pPrevCrlContext);
[[nodiscard]] inline std::expected<TFnCertFindCRLInStore, LoadError> ResolveCertFindCRLInStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFindCRLInStore>(s_cache, ModuleName, "CertFindCRLInStore");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertFindCRLInStore(void* hCertStore, std::uint32_t dwCertEncodingType, std::uint32_t dwFindFlags, std::uint32_t dwFindType, const void* pvFindPara, const void* pPrevCrlContext) noexcept
{
    const auto fn = ResolveCertFindCRLInStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, dwCertEncodingType, dwFindFlags, dwFindType, pvFindPara, pPrevCrlContext);
}
/// @brief Dynamic wrapper for `CertFindCTLInStore` (ord=1071 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCertFindCTLInStore = const void*(CBNT_WINAPI*)(void* hCertStore, std::uint32_t dwMsgAndCertEncodingType, std::uint32_t dwFindFlags, std::uint32_t dwFindType, const void* pvFindPara, const void* pPrevCtlContext);
[[nodiscard]] inline std::expected<TFnCertFindCTLInStore, LoadError> ResolveCertFindCTLInStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFindCTLInStore>(s_cache, ModuleName, "CertFindCTLInStore");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertFindCTLInStore(void* hCertStore, std::uint32_t dwMsgAndCertEncodingType, std::uint32_t dwFindFlags, std::uint32_t dwFindType, const void* pvFindPara, const void* pPrevCtlContext) noexcept
{
    const auto fn = ResolveCertFindCTLInStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, dwMsgAndCertEncodingType, dwFindFlags, dwFindType, pvFindPara, pPrevCtlContext);
}
/// @brief Dynamic wrapper for `CertFindCertificateInCRL` (ord=1072 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCertFindCertificateInCRL = std::int32_t(CBNT_WINAPI*)(const void* pCert, const void* pCrlContext, std::uint32_t dwFlags, void* pvReserved, void* ppCrlEntry);
[[nodiscard]] inline std::expected<TFnCertFindCertificateInCRL, LoadError> ResolveCertFindCertificateInCRL() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFindCertificateInCRL>(s_cache, ModuleName, "CertFindCertificateInCRL");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertFindCertificateInCRL(const void* pCert, const void* pCrlContext, std::uint32_t dwFlags, void* pvReserved, void* ppCrlEntry) noexcept
{
    const auto fn = ResolveCertFindCertificateInCRL();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCert, pCrlContext, dwFlags, pvReserved, ppCrlEntry);
}
/// @brief Dynamic wrapper for `CertFindCertificateInStore` (ord=1073 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCertFindCertificateInStore = const void*(CBNT_WINAPI*)(void* hCertStore, std::uint32_t dwCertEncodingType, std::uint32_t dwFindFlags, std::uint32_t dwFindType, const void* pvFindPara, const void* pPrevCertContext);
[[nodiscard]] inline std::expected<TFnCertFindCertificateInStore, LoadError> ResolveCertFindCertificateInStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFindCertificateInStore>(s_cache, ModuleName, "CertFindCertificateInStore");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertFindCertificateInStore(void* hCertStore, std::uint32_t dwCertEncodingType, std::uint32_t dwFindFlags, std::uint32_t dwFindType, const void* pvFindPara, const void* pPrevCertContext) noexcept
{
    const auto fn = ResolveCertFindCertificateInStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, dwCertEncodingType, dwFindFlags, dwFindType, pvFindPara, pPrevCertContext);
}
/// @brief Dynamic wrapper for `CertFindChainInStore` (ord=1074 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCertFindChainInStore = const void*(CBNT_WINAPI*)(void* hCertStore, std::uint32_t dwCertEncodingType, std::uint32_t dwFindFlags, std::uint32_t dwFindType, const void* pvFindPara, const void* pPrevChainContext);
[[nodiscard]] inline std::expected<TFnCertFindChainInStore, LoadError> ResolveCertFindChainInStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFindChainInStore>(s_cache, ModuleName, "CertFindChainInStore");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertFindChainInStore(void* hCertStore, std::uint32_t dwCertEncodingType, std::uint32_t dwFindFlags, std::uint32_t dwFindType, const void* pvFindPara, const void* pPrevChainContext) noexcept
{
    const auto fn = ResolveCertFindChainInStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, dwCertEncodingType, dwFindFlags, dwFindType, pvFindPara, pPrevChainContext);
}
/// @brief Dynamic wrapper for `CertFindExtension` (ord=1075 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertFindExtension = const void*(CBNT_WINAPI*)(const char* pszObjId, std::uint32_t cExtensions, void* rgExtensions);
[[nodiscard]] inline std::expected<TFnCertFindExtension, LoadError> ResolveCertFindExtension() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFindExtension>(s_cache, ModuleName, "CertFindExtension");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertFindExtension(const char* pszObjId, std::uint32_t cExtensions, void* rgExtensions) noexcept
{
    const auto fn = ResolveCertFindExtension();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszObjId, cExtensions, rgExtensions);
}
/// @brief Dynamic wrapper for `CertFindRDNAttr` (ord=1076 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertFindRDNAttr = const void*(CBNT_WINAPI*)(const char* pszObjId, const void* pName);
[[nodiscard]] inline std::expected<TFnCertFindRDNAttr, LoadError> ResolveCertFindRDNAttr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFindRDNAttr>(s_cache, ModuleName, "CertFindRDNAttr");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertFindRDNAttr(const char* pszObjId, const void* pName) noexcept
{
    const auto fn = ResolveCertFindRDNAttr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszObjId, pName);
}
/// @brief Dynamic wrapper for `CertFindSubjectInCTL` (ord=1077 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCertFindSubjectInCTL = const void*(CBNT_WINAPI*)(std::uint32_t dwEncodingType, std::uint32_t dwSubjectType, void* pvSubject, const void* pCtlContext, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCertFindSubjectInCTL, LoadError> ResolveCertFindSubjectInCTL() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFindSubjectInCTL>(s_cache, ModuleName, "CertFindSubjectInCTL");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertFindSubjectInCTL(std::uint32_t dwEncodingType, std::uint32_t dwSubjectType, void* pvSubject, const void* pCtlContext, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCertFindSubjectInCTL();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwEncodingType, dwSubjectType, pvSubject, pCtlContext, dwFlags);
}
/// @brief Dynamic wrapper for `CertFindSubjectInSortedCTL` (ord=1078 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCertFindSubjectInSortedCTL = std::int32_t(CBNT_WINAPI*)(const void* pSubjectIdentifier, const void* pCtlContext, std::uint32_t dwFlags, void* pvReserved, const void* pEncodedAttributes);
[[nodiscard]] inline std::expected<TFnCertFindSubjectInSortedCTL, LoadError> ResolveCertFindSubjectInSortedCTL() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFindSubjectInSortedCTL>(s_cache, ModuleName, "CertFindSubjectInSortedCTL");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertFindSubjectInSortedCTL(const void* pSubjectIdentifier, const void* pCtlContext, std::uint32_t dwFlags, void* pvReserved, const void* pEncodedAttributes) noexcept
{
    const auto fn = ResolveCertFindSubjectInSortedCTL();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSubjectIdentifier, pCtlContext, dwFlags, pvReserved, pEncodedAttributes);
}
/// @brief Dynamic wrapper for `CertFreeCRLContext` (ord=1079 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertFreeCRLContext = std::int32_t(CBNT_WINAPI*)(const void* pCrlContext);
[[nodiscard]] inline std::expected<TFnCertFreeCRLContext, LoadError> ResolveCertFreeCRLContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFreeCRLContext>(s_cache, ModuleName, "CertFreeCRLContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertFreeCRLContext(const void* pCrlContext) noexcept
{
    const auto fn = ResolveCertFreeCRLContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCrlContext);
}
/// @brief Dynamic wrapper for `CertFreeCTLContext` (ord=1080 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertFreeCTLContext = std::int32_t(CBNT_WINAPI*)(const void* pCtlContext);
[[nodiscard]] inline std::expected<TFnCertFreeCTLContext, LoadError> ResolveCertFreeCTLContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFreeCTLContext>(s_cache, ModuleName, "CertFreeCTLContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertFreeCTLContext(const void* pCtlContext) noexcept
{
    const auto fn = ResolveCertFreeCTLContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCtlContext);
}
/// @brief Dynamic wrapper for `CertFreeCertificateChain` (ord=1081 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertFreeCertificateChain = void(CBNT_WINAPI*)(const void* pChainContext);
[[nodiscard]] inline std::expected<TFnCertFreeCertificateChain, LoadError> ResolveCertFreeCertificateChain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFreeCertificateChain>(s_cache, ModuleName, "CertFreeCertificateChain");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCertFreeCertificateChain(const void* pChainContext) noexcept
{
    const auto fn = ResolveCertFreeCertificateChain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pChainContext);
    return {};
}
/// @brief Dynamic wrapper for `CertFreeCertificateChainEngine` (ord=1082 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertFreeCertificateChainEngine = void(CBNT_WINAPI*)(void* hChainEngine);
[[nodiscard]] inline std::expected<TFnCertFreeCertificateChainEngine, LoadError> ResolveCertFreeCertificateChainEngine() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFreeCertificateChainEngine>(s_cache, ModuleName, "CertFreeCertificateChainEngine");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCertFreeCertificateChainEngine(void* hChainEngine) noexcept
{
    const auto fn = ResolveCertFreeCertificateChainEngine();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hChainEngine);
    return {};
}
/// @brief Dynamic wrapper for `CertFreeCertificateChainList` (ord=1083 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertFreeCertificateChainList = void(CBNT_WINAPI*)(void* prgpSelection);
[[nodiscard]] inline std::expected<TFnCertFreeCertificateChainList, LoadError> ResolveCertFreeCertificateChainList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFreeCertificateChainList>(s_cache, ModuleName, "CertFreeCertificateChainList");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCertFreeCertificateChainList(void* prgpSelection) noexcept
{
    const auto fn = ResolveCertFreeCertificateChainList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(prgpSelection);
    return {};
}
/// @brief Dynamic wrapper for `CertFreeCertificateContext` (ord=1084 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertFreeCertificateContext = std::int32_t(CBNT_WINAPI*)(const void* pCertContext);
[[nodiscard]] inline std::expected<TFnCertFreeCertificateContext, LoadError> ResolveCertFreeCertificateContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFreeCertificateContext>(s_cache, ModuleName, "CertFreeCertificateContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertFreeCertificateContext(const void* pCertContext) noexcept
{
    const auto fn = ResolveCertFreeCertificateContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCertContext);
}
/// @brief Dynamic wrapper for `CertFreeServerOcspResponseContext` (ord=1085 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertFreeServerOcspResponseContext = void(CBNT_WINAPI*)(const void* pServerOcspResponseContext);
[[nodiscard]] inline std::expected<TFnCertFreeServerOcspResponseContext, LoadError> ResolveCertFreeServerOcspResponseContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertFreeServerOcspResponseContext>(s_cache, ModuleName, "CertFreeServerOcspResponseContext");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCertFreeServerOcspResponseContext(const void* pServerOcspResponseContext) noexcept
{
    const auto fn = ResolveCertFreeServerOcspResponseContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pServerOcspResponseContext);
    return {};
}
/// @brief Enriched via 103-DLL clean-room SSA caller propagation. Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=1086 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnCertGetCRLContextProperty = std::int32_t(CBNT_WINAPI*)(const wchar_t* CNGHashAlgid, std::uint32_t flags, void* context, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnCertGetCRLContextProperty, LoadError> ResolveCertGetCRLContextProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertGetCRLContextProperty>(s_cache, ModuleName, "CertGetCRLContextProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertGetCRLContextProperty(const wchar_t* CNGHashAlgid, std::uint32_t flags, void* context, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveCertGetCRLContextProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(CNGHashAlgid, flags, context, outValue);
}
/// @brief Dynamic wrapper for `CertGetCRLFromStore` (ord=1087 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertGetCRLFromStore = const void*(CBNT_WINAPI*)(void* hCertStore, const void* pIssuerContext, const void* pPrevCrlContext, std::uint32_t* pdwFlags);
[[nodiscard]] inline std::expected<TFnCertGetCRLFromStore, LoadError> ResolveCertGetCRLFromStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertGetCRLFromStore>(s_cache, ModuleName, "CertGetCRLFromStore");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertGetCRLFromStore(void* hCertStore, const void* pIssuerContext, const void* pPrevCrlContext, std::uint32_t* pdwFlags) noexcept
{
    const auto fn = ResolveCertGetCRLFromStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, pIssuerContext, pPrevCrlContext, pdwFlags);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=1088 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnCertGetCTLContextProperty = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, std::uint32_t flags, void* context, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnCertGetCTLContextProperty, LoadError> ResolveCertGetCTLContextProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertGetCTLContextProperty>(s_cache, ModuleName, "CertGetCTLContextProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertGetCTLContextProperty(const void* inputBuffer, std::uint32_t flags, void* context, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveCertGetCTLContextProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, flags, context, outValue);
}
/// @brief Dynamic wrapper for `CertGetCertificateChain` (ord=1089 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnCertGetCertificateChain = std::int32_t(CBNT_WINAPI*)(void* hChainEngine, const void* pCertContext, void* pTime, void* hAdditionalStore, const void* pChainPara, std::uint32_t dwFlags, void* pvReserved, void* ppChainContext);
[[nodiscard]] inline std::expected<TFnCertGetCertificateChain, LoadError> ResolveCertGetCertificateChain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertGetCertificateChain>(s_cache, ModuleName, "CertGetCertificateChain");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertGetCertificateChain(void* hChainEngine, const void* pCertContext, void* pTime, void* hAdditionalStore, const void* pChainPara, std::uint32_t dwFlags, void* pvReserved, void* ppChainContext) noexcept
{
    const auto fn = ResolveCertGetCertificateChain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hChainEngine, pCertContext, pTime, hAdditionalStore, pChainPara, dwFlags, pvReserved, ppChainContext);
}
/// @brief Dynamic wrapper for `CertGetCertificateContextProperty` (ord=1090 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B).
using TFnCertGetCertificateContextProperty = std::int32_t(CBNT_WINAPI*)(const void* pCertContext, std::uint32_t dwPropId, void* pvData, std::uint32_t* pcbData);
[[nodiscard]] inline std::expected<TFnCertGetCertificateContextProperty, LoadError> ResolveCertGetCertificateContextProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertGetCertificateContextProperty>(s_cache, ModuleName, "CertGetCertificateContextProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertGetCertificateContextProperty(const void* pCertContext, std::uint32_t dwPropId, void* pvData, std::uint32_t* pcbData) noexcept
{
    const auto fn = ResolveCertGetCertificateContextProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCertContext, dwPropId, pvData, pcbData);
}
/// @brief Dynamic wrapper for `CertGetEnhancedKeyUsage` (ord=1091 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B).
using TFnCertGetEnhancedKeyUsage = std::int32_t(CBNT_WINAPI*)(const void* pCertContext, std::uint32_t dwFlags, const void* pUsage, std::uint32_t* pcbUsage);
[[nodiscard]] inline std::expected<TFnCertGetEnhancedKeyUsage, LoadError> ResolveCertGetEnhancedKeyUsage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertGetEnhancedKeyUsage>(s_cache, ModuleName, "CertGetEnhancedKeyUsage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertGetEnhancedKeyUsage(const void* pCertContext, std::uint32_t dwFlags, const void* pUsage, std::uint32_t* pcbUsage) noexcept
{
    const auto fn = ResolveCertGetEnhancedKeyUsage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCertContext, dwFlags, pUsage, pcbUsage);
}
/// @brief Dynamic wrapper for `CertGetIntendedKeyUsage` (ord=1092 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertGetIntendedKeyUsage = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const void* pCertInfo, std::uint8_t* pbKeyUsage, std::uint32_t cbKeyUsage);
[[nodiscard]] inline std::expected<TFnCertGetIntendedKeyUsage, LoadError> ResolveCertGetIntendedKeyUsage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertGetIntendedKeyUsage>(s_cache, ModuleName, "CertGetIntendedKeyUsage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertGetIntendedKeyUsage(std::uint32_t dwCertEncodingType, const void* pCertInfo, std::uint8_t* pbKeyUsage, std::uint32_t cbKeyUsage) noexcept
{
    const auto fn = ResolveCertGetIntendedKeyUsage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, pCertInfo, pbKeyUsage, cbKeyUsage);
}
/// @brief Dynamic wrapper for `CertGetIssuerCertificateFromStore` (ord=1093 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertGetIssuerCertificateFromStore = const void*(CBNT_WINAPI*)(void* hCertStore, const void* pSubjectContext, const void* pPrevIssuerContext, std::uint32_t* pdwFlags);
[[nodiscard]] inline std::expected<TFnCertGetIssuerCertificateFromStore, LoadError> ResolveCertGetIssuerCertificateFromStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertGetIssuerCertificateFromStore>(s_cache, ModuleName, "CertGetIssuerCertificateFromStore");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertGetIssuerCertificateFromStore(void* hCertStore, const void* pSubjectContext, const void* pPrevIssuerContext, std::uint32_t* pdwFlags) noexcept
{
    const auto fn = ResolveCertGetIssuerCertificateFromStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, pSubjectContext, pPrevIssuerContext, pdwFlags);
}
/// @brief Dynamic wrapper for `CertGetNameStringA` (ord=1094 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCertGetNameStringA = std::uint32_t(CBNT_WINAPI*)(const void* pCertContext, std::uint32_t dwType, std::uint32_t dwFlags, void* pvTypePara, char* pszNameString, std::uint32_t cchNameString);
[[nodiscard]] inline std::expected<TFnCertGetNameStringA, LoadError> ResolveCertGetNameStringA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertGetNameStringA>(s_cache, ModuleName, "CertGetNameStringA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCertGetNameStringA(const void* pCertContext, std::uint32_t dwType, std::uint32_t dwFlags, void* pvTypePara, char* pszNameString, std::uint32_t cchNameString) noexcept
{
    const auto fn = ResolveCertGetNameStringA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCertContext, dwType, dwFlags, pvTypePara, pszNameString, cchNameString);
}
/// @brief Dynamic wrapper for `CertGetNameStringW` (ord=1095 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCertGetNameStringW = std::uint32_t(CBNT_WINAPI*)(const void* pCertContext, std::uint32_t dwType, std::uint32_t dwFlags, void* pvTypePara, wchar_t* pszNameString, std::uint32_t cchNameString);
[[nodiscard]] inline std::expected<TFnCertGetNameStringW, LoadError> ResolveCertGetNameStringW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertGetNameStringW>(s_cache, ModuleName, "CertGetNameStringW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCertGetNameStringW(const void* pCertContext, std::uint32_t dwType, std::uint32_t dwFlags, void* pvTypePara, wchar_t* pszNameString, std::uint32_t cchNameString) noexcept
{
    const auto fn = ResolveCertGetNameStringW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCertContext, dwType, dwFlags, pvTypePara, pszNameString, cchNameString);
}
/// @brief Dynamic wrapper for `CertGetPublicKeyLength` (ord=1096 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertGetPublicKeyLength = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const void* pPublicKey);
[[nodiscard]] inline std::expected<TFnCertGetPublicKeyLength, LoadError> ResolveCertGetPublicKeyLength() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertGetPublicKeyLength>(s_cache, ModuleName, "CertGetPublicKeyLength");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCertGetPublicKeyLength(std::uint32_t dwCertEncodingType, const void* pPublicKey) noexcept
{
    const auto fn = ResolveCertGetPublicKeyLength();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, pPublicKey);
}
/// @brief Dynamic wrapper for `CertGetServerOcspResponseContext` (ord=1097 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertGetServerOcspResponseContext = const void*(CBNT_WINAPI*)(void* hServerOcspResponse, std::uint32_t dwFlags, void* pvReserved);
[[nodiscard]] inline std::expected<TFnCertGetServerOcspResponseContext, LoadError> ResolveCertGetServerOcspResponseContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertGetServerOcspResponseContext>(s_cache, ModuleName, "CertGetServerOcspResponseContext");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertGetServerOcspResponseContext(void* hServerOcspResponse, std::uint32_t dwFlags, void* pvReserved) noexcept
{
    const auto fn = ResolveCertGetServerOcspResponseContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hServerOcspResponse, dwFlags, pvReserved);
}
/// @brief Dynamic wrapper for `CertGetStoreProperty` (ord=1098 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCertGetStoreProperty = std::int32_t(CBNT_WINAPI*)(void* hCertStore, std::uint32_t dwPropId, void* pvData, std::uint32_t* pcbData);
[[nodiscard]] inline std::expected<TFnCertGetStoreProperty, LoadError> ResolveCertGetStoreProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertGetStoreProperty>(s_cache, ModuleName, "CertGetStoreProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertGetStoreProperty(void* hCertStore, std::uint32_t dwPropId, void* pvData, std::uint32_t* pcbData) noexcept
{
    const auto fn = ResolveCertGetStoreProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, dwPropId, pvData, pcbData);
}
/// @brief Dynamic wrapper for `CertGetSubjectCertificateFromStore` (ord=1099 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertGetSubjectCertificateFromStore = const void*(CBNT_WINAPI*)(void* hCertStore, std::uint32_t dwCertEncodingType, const void* pCertId);
[[nodiscard]] inline std::expected<TFnCertGetSubjectCertificateFromStore, LoadError> ResolveCertGetSubjectCertificateFromStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertGetSubjectCertificateFromStore>(s_cache, ModuleName, "CertGetSubjectCertificateFromStore");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCertGetSubjectCertificateFromStore(void* hCertStore, std::uint32_t dwCertEncodingType, const void* pCertId) noexcept
{
    const auto fn = ResolveCertGetSubjectCertificateFromStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, dwCertEncodingType, pCertId);
}
/// @brief Dynamic wrapper for `CertGetValidUsages` (ord=1100 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B).
using TFnCertGetValidUsages = std::int32_t(CBNT_WINAPI*)(std::uint32_t cCerts, void* rghCerts, std::int32_t* cNumOIDs, void* rghOIDs, std::uint32_t* pcbOIDs);
[[nodiscard]] inline std::expected<TFnCertGetValidUsages, LoadError> ResolveCertGetValidUsages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertGetValidUsages>(s_cache, ModuleName, "CertGetValidUsages");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertGetValidUsages(std::uint32_t cCerts, void* rghCerts, std::int32_t* cNumOIDs, void* rghOIDs, std::uint32_t* pcbOIDs) noexcept
{
    const auto fn = ResolveCertGetValidUsages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cCerts, rghCerts, cNumOIDs, rghOIDs, pcbOIDs);
}
/// @brief Dynamic wrapper for `CertIsRDNAttrsInCertificateName` (ord=1101 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertIsRDNAttrsInCertificateName = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, std::uint32_t dwFlags, const void* pCertName, const void* pRDN);
[[nodiscard]] inline std::expected<TFnCertIsRDNAttrsInCertificateName, LoadError> ResolveCertIsRDNAttrsInCertificateName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertIsRDNAttrsInCertificateName>(s_cache, ModuleName, "CertIsRDNAttrsInCertificateName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertIsRDNAttrsInCertificateName(std::uint32_t dwCertEncodingType, std::uint32_t dwFlags, const void* pCertName, const void* pRDN) noexcept
{
    const auto fn = ResolveCertIsRDNAttrsInCertificateName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, dwFlags, pCertName, pRDN);
}
/// @brief Dynamic wrapper for `CertIsStrongHashToSign` (ord=1102 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertIsStrongHashToSign = std::int32_t(CBNT_WINAPI*)(const void* pStrongSignPara, const wchar_t* pwszCNGHashAlgid, const void* pSigningCert);
[[nodiscard]] inline std::expected<TFnCertIsStrongHashToSign, LoadError> ResolveCertIsStrongHashToSign() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertIsStrongHashToSign>(s_cache, ModuleName, "CertIsStrongHashToSign");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertIsStrongHashToSign(const void* pStrongSignPara, const wchar_t* pwszCNGHashAlgid, const void* pSigningCert) noexcept
{
    const auto fn = ResolveCertIsStrongHashToSign();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStrongSignPara, pwszCNGHashAlgid, pSigningCert);
}
/// @brief Dynamic wrapper for `CertIsValidCRLForCertificate` (ord=1103 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertIsValidCRLForCertificate = std::int32_t(CBNT_WINAPI*)(const void* pCert, const void* pCrl, std::uint32_t dwFlags, void* pvReserved);
[[nodiscard]] inline std::expected<TFnCertIsValidCRLForCertificate, LoadError> ResolveCertIsValidCRLForCertificate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertIsValidCRLForCertificate>(s_cache, ModuleName, "CertIsValidCRLForCertificate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertIsValidCRLForCertificate(const void* pCert, const void* pCrl, std::uint32_t dwFlags, void* pvReserved) noexcept
{
    const auto fn = ResolveCertIsValidCRLForCertificate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCert, pCrl, dwFlags, pvReserved);
}
/// @brief Dynamic wrapper for `CertIsWeakHash` (ord=1104 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCertIsWeakHash = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwHashUseType, const wchar_t* pwszCNGHashAlgid, std::uint32_t dwChainFlags, const void* pSignerChainContext, void* pTimeStamp, const wchar_t* pwszFileName);
[[nodiscard]] inline std::expected<TFnCertIsWeakHash, LoadError> ResolveCertIsWeakHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertIsWeakHash>(s_cache, ModuleName, "CertIsWeakHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertIsWeakHash(std::uint32_t dwHashUseType, const wchar_t* pwszCNGHashAlgid, std::uint32_t dwChainFlags, const void* pSignerChainContext, void* pTimeStamp, const wchar_t* pwszFileName) noexcept
{
    const auto fn = ResolveCertIsWeakHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwHashUseType, pwszCNGHashAlgid, dwChainFlags, pSignerChainContext, pTimeStamp, pwszFileName);
}
/// @brief Dynamic wrapper for `CertNameToStrA` (ord=1105 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCertNameToStrA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const void* pName, std::uint32_t dwStrType, char* psz, std::uint32_t csz);
[[nodiscard]] inline std::expected<TFnCertNameToStrA, LoadError> ResolveCertNameToStrA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertNameToStrA>(s_cache, ModuleName, "CertNameToStrA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCertNameToStrA(std::uint32_t dwCertEncodingType, const void* pName, std::uint32_t dwStrType, char* psz, std::uint32_t csz) noexcept
{
    const auto fn = ResolveCertNameToStrA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, pName, dwStrType, psz, csz);
}
/// @brief Dynamic wrapper for `CertNameToStrW` (ord=1106 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCertNameToStrW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const void* pName, std::uint32_t dwStrType, wchar_t* psz, std::uint32_t csz);
[[nodiscard]] inline std::expected<TFnCertNameToStrW, LoadError> ResolveCertNameToStrW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertNameToStrW>(s_cache, ModuleName, "CertNameToStrW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCertNameToStrW(std::uint32_t dwCertEncodingType, const void* pName, std::uint32_t dwStrType, wchar_t* psz, std::uint32_t csz) noexcept
{
    const auto fn = ResolveCertNameToStrW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, pName, dwStrType, psz, csz);
}
/// @brief Dynamic wrapper for `CertOIDToAlgId` (ord=1107 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertOIDToAlgId = std::uint32_t(CBNT_WINAPI*)(const char* pszObjId);
[[nodiscard]] inline std::expected<TFnCertOIDToAlgId, LoadError> ResolveCertOIDToAlgId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertOIDToAlgId>(s_cache, ModuleName, "CertOIDToAlgId");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCertOIDToAlgId(const char* pszObjId) noexcept
{
    const auto fn = ResolveCertOIDToAlgId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszObjId);
}
/// @brief Dynamic wrapper for `CertOpenServerOcspResponse` (ord=1108 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertOpenServerOcspResponse = void*(CBNT_WINAPI*)(const void* pChainContext, std::uint32_t dwFlags, const void* pOpenPara);
[[nodiscard]] inline std::expected<TFnCertOpenServerOcspResponse, LoadError> ResolveCertOpenServerOcspResponse() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertOpenServerOcspResponse>(s_cache, ModuleName, "CertOpenServerOcspResponse");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCertOpenServerOcspResponse(const void* pChainContext, std::uint32_t dwFlags, const void* pOpenPara) noexcept
{
    const auto fn = ResolveCertOpenServerOcspResponse();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pChainContext, dwFlags, pOpenPara);
}
/// @brief Dynamic wrapper for `CertOpenStore` (ord=1109 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCertOpenStore = void*(CBNT_WINAPI*)(const char* storeProvider, std::uint32_t dwEncodingType, std::uintptr_t hCryptProv, std::uint32_t dwFlags, const void* pvPara);
[[nodiscard]] inline std::expected<TFnCertOpenStore, LoadError> ResolveCertOpenStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertOpenStore>(s_cache, ModuleName, "CertOpenStore");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCertOpenStore(const char* storeProvider, std::uint32_t dwEncodingType, std::uintptr_t hCryptProv, std::uint32_t dwFlags, const void* pvPara) noexcept
{
    const auto fn = ResolveCertOpenStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(storeProvider, dwEncodingType, hCryptProv, dwFlags, pvPara);
}
/// @brief Dynamic wrapper for `CertOpenSystemStoreA` (ord=1110 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertOpenSystemStoreA = void*(CBNT_WINAPI*)(std::uintptr_t hProv, const char* szSubsystemProtocol);
[[nodiscard]] inline std::expected<TFnCertOpenSystemStoreA, LoadError> ResolveCertOpenSystemStoreA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertOpenSystemStoreA>(s_cache, ModuleName, "CertOpenSystemStoreA");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCertOpenSystemStoreA(std::uintptr_t hProv, const char* szSubsystemProtocol) noexcept
{
    const auto fn = ResolveCertOpenSystemStoreA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProv, szSubsystemProtocol);
}
/// @brief Dynamic wrapper for `CertOpenSystemStoreW` (ord=1111 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertOpenSystemStoreW = void*(CBNT_WINAPI*)(std::uintptr_t hProv, const wchar_t* szSubsystemProtocol);
[[nodiscard]] inline std::expected<TFnCertOpenSystemStoreW, LoadError> ResolveCertOpenSystemStoreW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertOpenSystemStoreW>(s_cache, ModuleName, "CertOpenSystemStoreW");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCertOpenSystemStoreW(std::uintptr_t hProv, const wchar_t* szSubsystemProtocol) noexcept
{
    const auto fn = ResolveCertOpenSystemStoreW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProv, szSubsystemProtocol);
}
/// @brief Dynamic wrapper for `CertRDNValueToStrA` (ord=1112 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertRDNValueToStrA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dwValueType, const void* pValue, char* psz, std::uint32_t csz);
[[nodiscard]] inline std::expected<TFnCertRDNValueToStrA, LoadError> ResolveCertRDNValueToStrA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertRDNValueToStrA>(s_cache, ModuleName, "CertRDNValueToStrA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCertRDNValueToStrA(std::uint32_t dwValueType, const void* pValue, char* psz, std::uint32_t csz) noexcept
{
    const auto fn = ResolveCertRDNValueToStrA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwValueType, pValue, psz, csz);
}
/// @brief Dynamic wrapper for `CertRDNValueToStrW` (ord=1113 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertRDNValueToStrW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dwValueType, const void* pValue, wchar_t* psz, std::uint32_t csz);
[[nodiscard]] inline std::expected<TFnCertRDNValueToStrW, LoadError> ResolveCertRDNValueToStrW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertRDNValueToStrW>(s_cache, ModuleName, "CertRDNValueToStrW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCertRDNValueToStrW(std::uint32_t dwValueType, const void* pValue, wchar_t* psz, std::uint32_t csz) noexcept
{
    const auto fn = ResolveCertRDNValueToStrW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwValueType, pValue, psz, csz);
}
/// @brief Dynamic wrapper for `CertRegisterPhysicalStore` (ord=1114 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCertRegisterPhysicalStore = std::int32_t(CBNT_WINAPI*)(const void* pvSystemStore, std::uint32_t dwFlags, const wchar_t* pwszStoreName, const void* pStoreInfo, void* pvReserved);
[[nodiscard]] inline std::expected<TFnCertRegisterPhysicalStore, LoadError> ResolveCertRegisterPhysicalStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertRegisterPhysicalStore>(s_cache, ModuleName, "CertRegisterPhysicalStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertRegisterPhysicalStore(const void* pvSystemStore, std::uint32_t dwFlags, const wchar_t* pwszStoreName, const void* pStoreInfo, void* pvReserved) noexcept
{
    const auto fn = ResolveCertRegisterPhysicalStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvSystemStore, dwFlags, pwszStoreName, pStoreInfo, pvReserved);
}
/// @brief Dynamic wrapper for `CertRegisterSystemStore` (ord=1115 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertRegisterSystemStore = std::int32_t(CBNT_WINAPI*)(const void* pvSystemStore, std::uint32_t dwFlags, const void* pStoreInfo, void* pvReserved);
[[nodiscard]] inline std::expected<TFnCertRegisterSystemStore, LoadError> ResolveCertRegisterSystemStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertRegisterSystemStore>(s_cache, ModuleName, "CertRegisterSystemStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertRegisterSystemStore(const void* pvSystemStore, std::uint32_t dwFlags, const void* pStoreInfo, void* pvReserved) noexcept
{
    const auto fn = ResolveCertRegisterSystemStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvSystemStore, dwFlags, pStoreInfo, pvReserved);
}
/// @brief Dynamic wrapper for `CertRemoveEnhancedKeyUsageIdentifier` (ord=1116 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertRemoveEnhancedKeyUsageIdentifier = std::int32_t(CBNT_WINAPI*)(const void* pCertContext, const char* pszUsageIdentifier);
[[nodiscard]] inline std::expected<TFnCertRemoveEnhancedKeyUsageIdentifier, LoadError> ResolveCertRemoveEnhancedKeyUsageIdentifier() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertRemoveEnhancedKeyUsageIdentifier>(s_cache, ModuleName, "CertRemoveEnhancedKeyUsageIdentifier");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertRemoveEnhancedKeyUsageIdentifier(const void* pCertContext, const char* pszUsageIdentifier) noexcept
{
    const auto fn = ResolveCertRemoveEnhancedKeyUsageIdentifier();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCertContext, pszUsageIdentifier);
}
/// @brief Dynamic wrapper for `CertRemoveStoreFromCollection` (ord=1117 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertRemoveStoreFromCollection = void(CBNT_WINAPI*)(void* hCollectionStore, void* hSiblingStore);
[[nodiscard]] inline std::expected<TFnCertRemoveStoreFromCollection, LoadError> ResolveCertRemoveStoreFromCollection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertRemoveStoreFromCollection>(s_cache, ModuleName, "CertRemoveStoreFromCollection");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCertRemoveStoreFromCollection(void* hCollectionStore, void* hSiblingStore) noexcept
{
    const auto fn = ResolveCertRemoveStoreFromCollection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hCollectionStore, hSiblingStore);
    return {};
}
/// @brief Dynamic wrapper for `CertResyncCertificateChainEngine` (ord=1118 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCertResyncCertificateChainEngine = std::int32_t(CBNT_WINAPI*)(void* hChainEngine);
[[nodiscard]] inline std::expected<TFnCertResyncCertificateChainEngine, LoadError> ResolveCertResyncCertificateChainEngine() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertResyncCertificateChainEngine>(s_cache, ModuleName, "CertResyncCertificateChainEngine");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertResyncCertificateChainEngine(void* hChainEngine) noexcept
{
    const auto fn = ResolveCertResyncCertificateChainEngine();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hChainEngine);
}
/// @brief Exact-width types verified against SysWOW64 ret 36 & Build 26340 decomp (Rule-0). (ord=1119 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=36B)
using TFnCertRetrieveLogoOrBiometricInfo = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, const char* ansiText, std::uint32_t flags, std::uint32_t flags2, std::uint32_t flags3, void* context, void** outPointer, std::uint32_t* outValue, void* context2);
[[nodiscard]] inline std::expected<TFnCertRetrieveLogoOrBiometricInfo, LoadError> ResolveCertRetrieveLogoOrBiometricInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertRetrieveLogoOrBiometricInfo>(s_cache, ModuleName, "CertRetrieveLogoOrBiometricInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertRetrieveLogoOrBiometricInfo(const void* inputBuffer, const char* ansiText, std::uint32_t flags, std::uint32_t flags2, std::uint32_t flags3, void* context, void** outPointer, std::uint32_t* outValue, void* context2) noexcept
{
    const auto fn = ResolveCertRetrieveLogoOrBiometricInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, ansiText, flags, flags2, flags3, context, outPointer, outValue, context2);
}
/// @brief Dynamic wrapper for `CertSaveStore` (ord=1120 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCertSaveStore = std::int32_t(CBNT_WINAPI*)(void* hCertStore, std::uint32_t dwEncodingType, std::uint32_t dwSaveAs, std::uint32_t dwSaveTo, void* pvSaveToPara, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCertSaveStore, LoadError> ResolveCertSaveStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertSaveStore>(s_cache, ModuleName, "CertSaveStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertSaveStore(void* hCertStore, std::uint32_t dwEncodingType, std::uint32_t dwSaveAs, std::uint32_t dwSaveTo, void* pvSaveToPara, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCertSaveStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, dwEncodingType, dwSaveAs, dwSaveTo, pvSaveToPara, dwFlags);
}
/// @brief Exact-width types verified against SysWOW64 ret 32 & Build 26340 decomp (Rule-0). (ord=1121 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=32B)
using TFnCertSelectCertificateChains = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, std::uint32_t flags, const void* inputBuffer2, std::uint32_t flags2, const void* inputBuffer3, void* context, std::uint32_t* outValue, void** outPointer);
[[nodiscard]] inline std::expected<TFnCertSelectCertificateChains, LoadError> ResolveCertSelectCertificateChains() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertSelectCertificateChains>(s_cache, ModuleName, "CertSelectCertificateChains");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertSelectCertificateChains(const void* inputBuffer, std::uint32_t flags, const void* inputBuffer2, std::uint32_t flags2, const void* inputBuffer3, void* context, std::uint32_t* outValue, void** outPointer) noexcept
{
    const auto fn = ResolveCertSelectCertificateChains();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, flags, inputBuffer2, flags2, inputBuffer3, context, outValue, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=1122 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnCertSerializeCRLStoreElement = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, std::uint32_t flags, std::uint8_t* outputData, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnCertSerializeCRLStoreElement, LoadError> ResolveCertSerializeCRLStoreElement() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertSerializeCRLStoreElement>(s_cache, ModuleName, "CertSerializeCRLStoreElement");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertSerializeCRLStoreElement(const void* inputBuffer, std::uint32_t flags, std::uint8_t* outputData, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveCertSerializeCRLStoreElement();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, flags, outputData, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=1123 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnCertSerializeCTLStoreElement = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, std::uint32_t flags, std::uint8_t* outputData, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnCertSerializeCTLStoreElement, LoadError> ResolveCertSerializeCTLStoreElement() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertSerializeCTLStoreElement>(s_cache, ModuleName, "CertSerializeCTLStoreElement");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertSerializeCTLStoreElement(const void* inputBuffer, std::uint32_t flags, std::uint8_t* outputData, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveCertSerializeCTLStoreElement();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, flags, outputData, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=1124 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnCertSerializeCertificateStoreElement = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, std::uint32_t flags, std::uint8_t* outputData, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnCertSerializeCertificateStoreElement, LoadError> ResolveCertSerializeCertificateStoreElement() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertSerializeCertificateStoreElement>(s_cache, ModuleName, "CertSerializeCertificateStoreElement");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertSerializeCertificateStoreElement(const void* inputBuffer, std::uint32_t flags, std::uint8_t* outputData, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveCertSerializeCertificateStoreElement();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, flags, outputData, outValue);
}
/// @brief Dynamic wrapper for `CertSetCRLContextProperty` (ord=1125 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertSetCRLContextProperty = std::int32_t(CBNT_WINAPI*)(const void* pCrlContext, std::uint32_t dwPropId, std::uint32_t dwFlags, const void* pvData);
[[nodiscard]] inline std::expected<TFnCertSetCRLContextProperty, LoadError> ResolveCertSetCRLContextProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertSetCRLContextProperty>(s_cache, ModuleName, "CertSetCRLContextProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertSetCRLContextProperty(const void* pCrlContext, std::uint32_t dwPropId, std::uint32_t dwFlags, const void* pvData) noexcept
{
    const auto fn = ResolveCertSetCRLContextProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCrlContext, dwPropId, dwFlags, pvData);
}
/// @brief Dynamic wrapper for `CertSetCTLContextProperty` (ord=1126 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertSetCTLContextProperty = std::int32_t(CBNT_WINAPI*)(const void* pCtlContext, std::uint32_t dwPropId, std::uint32_t dwFlags, const void* pvData);
[[nodiscard]] inline std::expected<TFnCertSetCTLContextProperty, LoadError> ResolveCertSetCTLContextProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertSetCTLContextProperty>(s_cache, ModuleName, "CertSetCTLContextProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertSetCTLContextProperty(const void* pCtlContext, std::uint32_t dwPropId, std::uint32_t dwFlags, const void* pvData) noexcept
{
    const auto fn = ResolveCertSetCTLContextProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCtlContext, dwPropId, dwFlags, pvData);
}
/// @brief Dynamic wrapper for `CertSetCertificateContextPropertiesFromCTLEntry` (ord=1127 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertSetCertificateContextPropertiesFromCTLEntry = std::int32_t(CBNT_WINAPI*)(const void* pCertContext, const void* pCtlEntry, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCertSetCertificateContextPropertiesFromCTLEntry, LoadError> ResolveCertSetCertificateContextPropertiesFromCTLEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertSetCertificateContextPropertiesFromCTLEntry>(s_cache, ModuleName, "CertSetCertificateContextPropertiesFromCTLEntry");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertSetCertificateContextPropertiesFromCTLEntry(const void* pCertContext, const void* pCtlEntry, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCertSetCertificateContextPropertiesFromCTLEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCertContext, pCtlEntry, dwFlags);
}
/// @brief Dynamic wrapper for `CertSetCertificateContextProperty` (ord=1128 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertSetCertificateContextProperty = std::int32_t(CBNT_WINAPI*)(const void* pCertContext, std::uint32_t dwPropId, std::uint32_t dwFlags, const void* pvData);
[[nodiscard]] inline std::expected<TFnCertSetCertificateContextProperty, LoadError> ResolveCertSetCertificateContextProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertSetCertificateContextProperty>(s_cache, ModuleName, "CertSetCertificateContextProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertSetCertificateContextProperty(const void* pCertContext, std::uint32_t dwPropId, std::uint32_t dwFlags, const void* pvData) noexcept
{
    const auto fn = ResolveCertSetCertificateContextProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCertContext, dwPropId, dwFlags, pvData);
}
/// @brief Dynamic wrapper for `CertSetEnhancedKeyUsage` (ord=1129 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertSetEnhancedKeyUsage = std::int32_t(CBNT_WINAPI*)(const void* pCertContext, const void* pUsage);
[[nodiscard]] inline std::expected<TFnCertSetEnhancedKeyUsage, LoadError> ResolveCertSetEnhancedKeyUsage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertSetEnhancedKeyUsage>(s_cache, ModuleName, "CertSetEnhancedKeyUsage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertSetEnhancedKeyUsage(const void* pCertContext, const void* pUsage) noexcept
{
    const auto fn = ResolveCertSetEnhancedKeyUsage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCertContext, pUsage);
}
/// @brief Dynamic wrapper for `CertSetStoreProperty` (ord=1130 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertSetStoreProperty = std::int32_t(CBNT_WINAPI*)(void* hCertStore, std::uint32_t dwPropId, std::uint32_t dwFlags, const void* pvData);
[[nodiscard]] inline std::expected<TFnCertSetStoreProperty, LoadError> ResolveCertSetStoreProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertSetStoreProperty>(s_cache, ModuleName, "CertSetStoreProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertSetStoreProperty(void* hCertStore, std::uint32_t dwPropId, std::uint32_t dwFlags, const void* pvData) noexcept
{
    const auto fn = ResolveCertSetStoreProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, dwPropId, dwFlags, pvData);
}
/// @brief Dynamic wrapper for `CertStrToNameA` (ord=1131 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCertStrToNameA = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const char* pszX500, std::uint32_t dwStrType, void* pvReserved, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded, void* ppszError);
[[nodiscard]] inline std::expected<TFnCertStrToNameA, LoadError> ResolveCertStrToNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertStrToNameA>(s_cache, ModuleName, "CertStrToNameA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertStrToNameA(std::uint32_t dwCertEncodingType, const char* pszX500, std::uint32_t dwStrType, void* pvReserved, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded, void* ppszError) noexcept
{
    const auto fn = ResolveCertStrToNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, pszX500, dwStrType, pvReserved, pbEncoded, pcbEncoded, ppszError);
}
/// @brief Dynamic wrapper for `CertStrToNameW` (ord=1132 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCertStrToNameW = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const wchar_t* pszX500, std::uint32_t dwStrType, void* pvReserved, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded, void* ppszError);
[[nodiscard]] inline std::expected<TFnCertStrToNameW, LoadError> ResolveCertStrToNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertStrToNameW>(s_cache, ModuleName, "CertStrToNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertStrToNameW(std::uint32_t dwCertEncodingType, const wchar_t* pszX500, std::uint32_t dwStrType, void* pvReserved, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded, void* ppszError) noexcept
{
    const auto fn = ResolveCertStrToNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, pszX500, dwStrType, pvReserved, pbEncoded, pcbEncoded, ppszError);
}
/// @brief Dynamic wrapper for `CertUnregisterPhysicalStore` (ord=1133 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertUnregisterPhysicalStore = std::int32_t(CBNT_WINAPI*)(const void* pvSystemStore, std::uint32_t dwFlags, const wchar_t* pwszStoreName);
[[nodiscard]] inline std::expected<TFnCertUnregisterPhysicalStore, LoadError> ResolveCertUnregisterPhysicalStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertUnregisterPhysicalStore>(s_cache, ModuleName, "CertUnregisterPhysicalStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertUnregisterPhysicalStore(const void* pvSystemStore, std::uint32_t dwFlags, const wchar_t* pwszStoreName) noexcept
{
    const auto fn = ResolveCertUnregisterPhysicalStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvSystemStore, dwFlags, pwszStoreName);
}
/// @brief Dynamic wrapper for `CertUnregisterSystemStore` (ord=1134 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertUnregisterSystemStore = std::int32_t(CBNT_WINAPI*)(const void* pvSystemStore, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCertUnregisterSystemStore, LoadError> ResolveCertUnregisterSystemStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertUnregisterSystemStore>(s_cache, ModuleName, "CertUnregisterSystemStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertUnregisterSystemStore(const void* pvSystemStore, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCertUnregisterSystemStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvSystemStore, dwFlags);
}
/// @brief Dynamic wrapper for `CertVerifyCRLRevocation` (ord=1135 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertVerifyCRLRevocation = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const void* pCertId, std::uint32_t cCrlInfo, void* rgpCrlInfo);
[[nodiscard]] inline std::expected<TFnCertVerifyCRLRevocation, LoadError> ResolveCertVerifyCRLRevocation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertVerifyCRLRevocation>(s_cache, ModuleName, "CertVerifyCRLRevocation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertVerifyCRLRevocation(std::uint32_t dwCertEncodingType, const void* pCertId, std::uint32_t cCrlInfo, void* rgpCrlInfo) noexcept
{
    const auto fn = ResolveCertVerifyCRLRevocation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, pCertId, cCrlInfo, rgpCrlInfo);
}
/// @brief Dynamic wrapper for `CertVerifyCRLTimeValidity` (ord=1136 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertVerifyCRLTimeValidity = std::int32_t(CBNT_WINAPI*)(void* pTimeToVerify, const void* pCrlInfo);
[[nodiscard]] inline std::expected<TFnCertVerifyCRLTimeValidity, LoadError> ResolveCertVerifyCRLTimeValidity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertVerifyCRLTimeValidity>(s_cache, ModuleName, "CertVerifyCRLTimeValidity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertVerifyCRLTimeValidity(void* pTimeToVerify, const void* pCrlInfo) noexcept
{
    const auto fn = ResolveCertVerifyCRLTimeValidity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pTimeToVerify, pCrlInfo);
}
/// @brief Dynamic wrapper for `CertVerifyCTLUsage` (ord=1137 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCertVerifyCTLUsage = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwEncodingType, std::uint32_t dwSubjectType, void* pvSubject, const void* pSubjectUsage, std::uint32_t dwFlags, const void* pVerifyUsagePara, const void* pVerifyUsageStatus);
[[nodiscard]] inline std::expected<TFnCertVerifyCTLUsage, LoadError> ResolveCertVerifyCTLUsage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertVerifyCTLUsage>(s_cache, ModuleName, "CertVerifyCTLUsage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertVerifyCTLUsage(std::uint32_t dwEncodingType, std::uint32_t dwSubjectType, void* pvSubject, const void* pSubjectUsage, std::uint32_t dwFlags, const void* pVerifyUsagePara, const void* pVerifyUsageStatus) noexcept
{
    const auto fn = ResolveCertVerifyCTLUsage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwEncodingType, dwSubjectType, pvSubject, pSubjectUsage, dwFlags, pVerifyUsagePara, pVerifyUsageStatus);
}
/// @brief Dynamic wrapper for `CertVerifyCertificateChainPolicy` (ord=1138 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCertVerifyCertificateChainPolicy = std::int32_t(CBNT_WINAPI*)(const char* pszPolicyOID, const void* pChainContext, const void* pPolicyPara, const void* pPolicyStatus);
[[nodiscard]] inline std::expected<TFnCertVerifyCertificateChainPolicy, LoadError> ResolveCertVerifyCertificateChainPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertVerifyCertificateChainPolicy>(s_cache, ModuleName, "CertVerifyCertificateChainPolicy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertVerifyCertificateChainPolicy(const char* pszPolicyOID, const void* pChainContext, const void* pPolicyPara, const void* pPolicyStatus) noexcept
{
    const auto fn = ResolveCertVerifyCertificateChainPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPolicyOID, pChainContext, pPolicyPara, pPolicyStatus);
}
/// @brief Dynamic wrapper for `CertVerifyRevocation` (ord=1139 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCertVerifyRevocation = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwEncodingType, std::uint32_t dwRevType, std::uint32_t cContext, void* rgpvContext, std::uint32_t dwFlags, const void* pRevPara, const void* pRevStatus);
[[nodiscard]] inline std::expected<TFnCertVerifyRevocation, LoadError> ResolveCertVerifyRevocation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertVerifyRevocation>(s_cache, ModuleName, "CertVerifyRevocation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertVerifyRevocation(std::uint32_t dwEncodingType, std::uint32_t dwRevType, std::uint32_t cContext, void* rgpvContext, std::uint32_t dwFlags, const void* pRevPara, const void* pRevStatus) noexcept
{
    const auto fn = ResolveCertVerifyRevocation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwEncodingType, dwRevType, cContext, rgpvContext, dwFlags, pRevPara, pRevStatus);
}
/// @brief Dynamic wrapper for `CertVerifySubjectCertificateContext` (ord=1140 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCertVerifySubjectCertificateContext = std::int32_t(CBNT_WINAPI*)(const void* pSubject, const void* pIssuer, std::uint32_t* pdwFlags);
[[nodiscard]] inline std::expected<TFnCertVerifySubjectCertificateContext, LoadError> ResolveCertVerifySubjectCertificateContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertVerifySubjectCertificateContext>(s_cache, ModuleName, "CertVerifySubjectCertificateContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertVerifySubjectCertificateContext(const void* pSubject, const void* pIssuer, std::uint32_t* pdwFlags) noexcept
{
    const auto fn = ResolveCertVerifySubjectCertificateContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSubject, pIssuer, pdwFlags);
}
/// @brief Dynamic wrapper for `CertVerifyTimeValidity` (ord=1141 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertVerifyTimeValidity = std::int32_t(CBNT_WINAPI*)(void* pTimeToVerify, const void* pCertInfo);
[[nodiscard]] inline std::expected<TFnCertVerifyTimeValidity, LoadError> ResolveCertVerifyTimeValidity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertVerifyTimeValidity>(s_cache, ModuleName, "CertVerifyTimeValidity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertVerifyTimeValidity(void* pTimeToVerify, const void* pCertInfo) noexcept
{
    const auto fn = ResolveCertVerifyTimeValidity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pTimeToVerify, pCertInfo);
}
/// @brief Dynamic wrapper for `CertVerifyValidityNesting` (ord=1142 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCertVerifyValidityNesting = std::int32_t(CBNT_WINAPI*)(const void* pSubjectInfo, const void* pIssuerInfo);
[[nodiscard]] inline std::expected<TFnCertVerifyValidityNesting, LoadError> ResolveCertVerifyValidityNesting() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCertVerifyValidityNesting>(s_cache, ModuleName, "CertVerifyValidityNesting");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCertVerifyValidityNesting(const void* pSubjectInfo, const void* pIssuerInfo) noexcept
{
    const auto fn = ResolveCertVerifyValidityNesting();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSubjectInfo, pIssuerInfo);
}
/// @brief Dynamic wrapper for `CryptAcquireCertificatePrivateKey` (ord=1143 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCryptAcquireCertificatePrivateKey = std::int32_t(CBNT_WINAPI*)(const void* pCert, std::uint32_t dwFlags, void* pvParameters, std::uintptr_t* phCryptProvOrNCryptKey, std::uint32_t* pdwKeySpec, std::int32_t* pfCallerFreeProvOrNCryptKey);
[[nodiscard]] inline std::expected<TFnCryptAcquireCertificatePrivateKey, LoadError> ResolveCryptAcquireCertificatePrivateKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptAcquireCertificatePrivateKey>(s_cache, ModuleName, "CryptAcquireCertificatePrivateKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptAcquireCertificatePrivateKey(const void* pCert, std::uint32_t dwFlags, void* pvParameters, std::uintptr_t* phCryptProvOrNCryptKey, std::uint32_t* pdwKeySpec, std::int32_t* pfCallerFreeProvOrNCryptKey) noexcept
{
    const auto fn = ResolveCryptAcquireCertificatePrivateKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCert, dwFlags, pvParameters, phCryptProvOrNCryptKey, pdwKeySpec, pfCallerFreeProvOrNCryptKey);
}
/// @brief Dynamic wrapper for `CryptBinaryToStringA` (ord=1144 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCryptBinaryToStringA = std::int32_t(CBNT_WINAPI*)(const std::uint8_t* pbBinary, std::uint32_t cbBinary, std::uint32_t dwFlags, char* pszString, std::uint32_t* pcchString);
[[nodiscard]] inline std::expected<TFnCryptBinaryToStringA, LoadError> ResolveCryptBinaryToStringA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptBinaryToStringA>(s_cache, ModuleName, "CryptBinaryToStringA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptBinaryToStringA(const std::uint8_t* pbBinary, std::uint32_t cbBinary, std::uint32_t dwFlags, char* pszString, std::uint32_t* pcchString) noexcept
{
    const auto fn = ResolveCryptBinaryToStringA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pbBinary, cbBinary, dwFlags, pszString, pcchString);
}
/// @brief Dynamic wrapper for `CryptBinaryToStringW` (ord=1145 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCryptBinaryToStringW = std::int32_t(CBNT_WINAPI*)(const std::uint8_t* pbBinary, std::uint32_t cbBinary, std::uint32_t dwFlags, wchar_t* pszString, std::uint32_t* pcchString);
[[nodiscard]] inline std::expected<TFnCryptBinaryToStringW, LoadError> ResolveCryptBinaryToStringW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptBinaryToStringW>(s_cache, ModuleName, "CryptBinaryToStringW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptBinaryToStringW(const std::uint8_t* pbBinary, std::uint32_t cbBinary, std::uint32_t dwFlags, wchar_t* pszString, std::uint32_t* pcchString) noexcept
{
    const auto fn = ResolveCryptBinaryToStringW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pbBinary, cbBinary, dwFlags, pszString, pcchString);
}
/// @brief Dynamic wrapper for `CryptCloseAsyncHandle` (ord=1146 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCryptCloseAsyncHandle = std::int32_t(CBNT_WINAPI*)(void* hAsync);
[[nodiscard]] inline std::expected<TFnCryptCloseAsyncHandle, LoadError> ResolveCryptCloseAsyncHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptCloseAsyncHandle>(s_cache, ModuleName, "CryptCloseAsyncHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptCloseAsyncHandle(void* hAsync) noexcept
{
    const auto fn = ResolveCryptCloseAsyncHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAsync);
}
/// @brief Dynamic wrapper for `CryptCreateAsyncHandle` (ord=1147 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCryptCreateAsyncHandle = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwFlags, void* phAsync);
[[nodiscard]] inline std::expected<TFnCryptCreateAsyncHandle, LoadError> ResolveCryptCreateAsyncHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptCreateAsyncHandle>(s_cache, ModuleName, "CryptCreateAsyncHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptCreateAsyncHandle(std::uint32_t dwFlags, void* phAsync) noexcept
{
    const auto fn = ResolveCryptCreateAsyncHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwFlags, phAsync);
}
/// @brief Dynamic wrapper for `CryptCreateKeyIdentifierFromCSP` (ord=1148 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnCryptCreateKeyIdentifierFromCSP = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const char* pszPubKeyOID, const void* pPubKeyStruc, std::uint32_t cbPubKeyStruc, std::uint32_t dwFlags, void* pvReserved, std::uint8_t* pbHash, std::uint32_t* pcbHash);
[[nodiscard]] inline std::expected<TFnCryptCreateKeyIdentifierFromCSP, LoadError> ResolveCryptCreateKeyIdentifierFromCSP() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptCreateKeyIdentifierFromCSP>(s_cache, ModuleName, "CryptCreateKeyIdentifierFromCSP");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptCreateKeyIdentifierFromCSP(std::uint32_t dwCertEncodingType, const char* pszPubKeyOID, const void* pPubKeyStruc, std::uint32_t cbPubKeyStruc, std::uint32_t dwFlags, void* pvReserved, std::uint8_t* pbHash, std::uint32_t* pcbHash) noexcept
{
    const auto fn = ResolveCryptCreateKeyIdentifierFromCSP();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, pszPubKeyOID, pPubKeyStruc, cbPubKeyStruc, dwFlags, pvReserved, pbHash, pcbHash);
}
/// @brief Exact-width types verified against SysWOW64 ret 52 & Build 26340 decomp (Rule-0). (ord=1149 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=52B)
using TFnCryptDecodeMessage = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, const void* inputBuffer, const void* inputBuffer2, std::uint32_t flags2, const std::uint8_t* inputData, std::uint32_t flags3, std::uint32_t flags4, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint8_t* outputData, std::uint32_t* outValue3, void* context, void* context2);
[[nodiscard]] inline std::expected<TFnCryptDecodeMessage, LoadError> ResolveCryptDecodeMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptDecodeMessage>(s_cache, ModuleName, "CryptDecodeMessage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptDecodeMessage(std::uint32_t flags, const void* inputBuffer, const void* inputBuffer2, std::uint32_t flags2, const std::uint8_t* inputData, std::uint32_t flags3, std::uint32_t flags4, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint8_t* outputData, std::uint32_t* outValue3, void* context, void* context2) noexcept
{
    const auto fn = ResolveCryptDecodeMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, inputBuffer, inputBuffer2, flags2, inputData, flags3, flags4, outValue, outValue2, outputData, outValue3, context, context2);
}
/// @brief Dynamic wrapper for `CryptDecodeObject` (ord=1150 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptDecodeObject = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const char* structType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint32_t dwFlags, void* pvStructInfo, std::uint32_t* pcbStructInfo);
[[nodiscard]] inline std::expected<TFnCryptDecodeObject, LoadError> ResolveCryptDecodeObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptDecodeObject>(s_cache, ModuleName, "CryptDecodeObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptDecodeObject(std::uint32_t dwCertEncodingType, const char* structType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint32_t dwFlags, void* pvStructInfo, std::uint32_t* pcbStructInfo) noexcept
{
    const auto fn = ResolveCryptDecodeObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, structType, pbEncoded, cbEncoded, dwFlags, pvStructInfo, pcbStructInfo);
}
/// @brief Dynamic wrapper for `CryptDecodeObjectEx` (ord=1151 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnCryptDecodeObjectEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const char* structType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint32_t dwFlags, const void* pDecodePara, void* pvStructInfo, std::uint32_t* pcbStructInfo);
[[nodiscard]] inline std::expected<TFnCryptDecodeObjectEx, LoadError> ResolveCryptDecodeObjectEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptDecodeObjectEx>(s_cache, ModuleName, "CryptDecodeObjectEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptDecodeObjectEx(std::uint32_t dwCertEncodingType, const char* structType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint32_t dwFlags, const void* pDecodePara, void* pvStructInfo, std::uint32_t* pcbStructInfo) noexcept
{
    const auto fn = ResolveCryptDecodeObjectEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, structType, pbEncoded, cbEncoded, dwFlags, pDecodePara, pvStructInfo, pcbStructInfo);
}
/// @brief Exact-width types verified against SysWOW64 ret 36 & Build 26340 decomp (Rule-0). (ord=1152 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=36B)
using TFnCryptDecryptAndVerifyMessageSignature = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, const void* inputBuffer2, std::uint32_t flags, const std::uint8_t* inputData, std::uint32_t flags2, std::uint8_t* outputData, std::uint32_t* outValue, void* context, void* context2);
[[nodiscard]] inline std::expected<TFnCryptDecryptAndVerifyMessageSignature, LoadError> ResolveCryptDecryptAndVerifyMessageSignature() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptDecryptAndVerifyMessageSignature>(s_cache, ModuleName, "CryptDecryptAndVerifyMessageSignature");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptDecryptAndVerifyMessageSignature(const void* inputBuffer, const void* inputBuffer2, std::uint32_t flags, const std::uint8_t* inputData, std::uint32_t flags2, std::uint8_t* outputData, std::uint32_t* outValue, void* context, void* context2) noexcept
{
    const auto fn = ResolveCryptDecryptAndVerifyMessageSignature();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBuffer2, flags, inputData, flags2, outputData, outValue, context, context2);
}
/// @brief Dynamic wrapper for `CryptDecryptMessage` (ord=1153 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B).
using TFnCryptDecryptMessage = std::int32_t(CBNT_WINAPI*)(const void* pDecryptPara, const std::uint8_t* pbEncryptedBlob, std::uint32_t cbEncryptedBlob, std::uint8_t* pbDecrypted, std::uint32_t* pcbDecrypted, void* ppXchgCert);
[[nodiscard]] inline std::expected<TFnCryptDecryptMessage, LoadError> ResolveCryptDecryptMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptDecryptMessage>(s_cache, ModuleName, "CryptDecryptMessage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptDecryptMessage(const void* pDecryptPara, const std::uint8_t* pbEncryptedBlob, std::uint32_t cbEncryptedBlob, std::uint8_t* pbDecrypted, std::uint32_t* pcbDecrypted, void* ppXchgCert) noexcept
{
    const auto fn = ResolveCryptDecryptMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDecryptPara, pbEncryptedBlob, cbEncryptedBlob, pbDecrypted, pcbDecrypted, ppXchgCert);
}
/// @brief Dynamic wrapper for `CryptEncodeObject` (ord=1154 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCryptEncodeObject = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const char* structType, const void* pvStructInfo, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded);
[[nodiscard]] inline std::expected<TFnCryptEncodeObject, LoadError> ResolveCryptEncodeObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptEncodeObject>(s_cache, ModuleName, "CryptEncodeObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptEncodeObject(std::uint32_t dwCertEncodingType, const char* structType, const void* pvStructInfo, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded) noexcept
{
    const auto fn = ResolveCryptEncodeObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, structType, pvStructInfo, pbEncoded, pcbEncoded);
}
/// @brief Dynamic wrapper for `CryptEncodeObjectEx` (ord=1155 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCryptEncodeObjectEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const char* structType, const void* pvStructInfo, std::uint32_t dwFlags, const void* pEncodePara, void* pvEncoded, std::uint32_t* pcbEncoded);
[[nodiscard]] inline std::expected<TFnCryptEncodeObjectEx, LoadError> ResolveCryptEncodeObjectEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptEncodeObjectEx>(s_cache, ModuleName, "CryptEncodeObjectEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptEncodeObjectEx(std::uint32_t dwCertEncodingType, const char* structType, const void* pvStructInfo, std::uint32_t dwFlags, const void* pEncodePara, void* pvEncoded, std::uint32_t* pcbEncoded) noexcept
{
    const auto fn = ResolveCryptEncodeObjectEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, structType, pvStructInfo, dwFlags, pEncodePara, pvEncoded, pcbEncoded);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=1156 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnCryptEncryptMessage = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, std::uint32_t flags, void* context, const std::uint8_t* inputData, std::uint32_t flags2, std::uint8_t* outputData, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnCryptEncryptMessage, LoadError> ResolveCryptEncryptMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptEncryptMessage>(s_cache, ModuleName, "CryptEncryptMessage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptEncryptMessage(const void* inputBuffer, std::uint32_t flags, void* context, const std::uint8_t* inputData, std::uint32_t flags2, std::uint8_t* outputData, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveCryptEncryptMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, flags, context, inputData, flags2, outputData, outValue);
}
/// @brief Dynamic wrapper for `CryptEnumKeyIdentifierProperties` (ord=1157 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCryptEnumKeyIdentifierProperties = std::int32_t(CBNT_WINAPI*)(const void* pKeyIdentifier, std::uint32_t dwPropId, std::uint32_t dwFlags, const wchar_t* pwszComputerName, void* pvReserved, void* pvArg, void* pfnEnum);
[[nodiscard]] inline std::expected<TFnCryptEnumKeyIdentifierProperties, LoadError> ResolveCryptEnumKeyIdentifierProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptEnumKeyIdentifierProperties>(s_cache, ModuleName, "CryptEnumKeyIdentifierProperties");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptEnumKeyIdentifierProperties(const void* pKeyIdentifier, std::uint32_t dwPropId, std::uint32_t dwFlags, const wchar_t* pwszComputerName, void* pvReserved, void* pvArg, void* pfnEnum) noexcept
{
    const auto fn = ResolveCryptEnumKeyIdentifierProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pKeyIdentifier, dwPropId, dwFlags, pwszComputerName, pvReserved, pvArg, pfnEnum);
}
/// @brief Dynamic wrapper for `CryptEnumOIDFunction` (ord=1158 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCryptEnumOIDFunction = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwEncodingType, const char* pszFuncName, const char* pszOID, std::uint32_t dwFlags, void* pvArg, void* pfnEnumOIDFunc);
[[nodiscard]] inline std::expected<TFnCryptEnumOIDFunction, LoadError> ResolveCryptEnumOIDFunction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptEnumOIDFunction>(s_cache, ModuleName, "CryptEnumOIDFunction");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptEnumOIDFunction(std::uint32_t dwEncodingType, const char* pszFuncName, const char* pszOID, std::uint32_t dwFlags, void* pvArg, void* pfnEnumOIDFunc) noexcept
{
    const auto fn = ResolveCryptEnumOIDFunction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwEncodingType, pszFuncName, pszOID, dwFlags, pvArg, pfnEnumOIDFunc);
}
/// @brief Dynamic wrapper for `CryptEnumOIDInfo` (ord=1159 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptEnumOIDInfo = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwGroupId, std::uint32_t dwFlags, void* pvArg, void* pfnEnumOIDInfo);
[[nodiscard]] inline std::expected<TFnCryptEnumOIDInfo, LoadError> ResolveCryptEnumOIDInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptEnumOIDInfo>(s_cache, ModuleName, "CryptEnumOIDInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptEnumOIDInfo(std::uint32_t dwGroupId, std::uint32_t dwFlags, void* pvArg, void* pfnEnumOIDInfo) noexcept
{
    const auto fn = ResolveCryptEnumOIDInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwGroupId, dwFlags, pvArg, pfnEnumOIDInfo);
}
/// @brief Dynamic wrapper for `CryptExportPKCS8` (ord=1160 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptExportPKCS8 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hCryptProv, std::uint32_t dwKeySpec, char* pszPrivateKeyObjId, std::uint32_t dwFlags, void* pvAuxInfo, std::uint8_t* pbPrivateKeyBlob, std::uint32_t* pcbPrivateKeyBlob);
[[nodiscard]] inline std::expected<TFnCryptExportPKCS8, LoadError> ResolveCryptExportPKCS8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptExportPKCS8>(s_cache, ModuleName, "CryptExportPKCS8");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptExportPKCS8(std::uintptr_t hCryptProv, std::uint32_t dwKeySpec, char* pszPrivateKeyObjId, std::uint32_t dwFlags, void* pvAuxInfo, std::uint8_t* pbPrivateKeyBlob, std::uint32_t* pcbPrivateKeyBlob) noexcept
{
    const auto fn = ResolveCryptExportPKCS8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProv, dwKeySpec, pszPrivateKeyObjId, dwFlags, pvAuxInfo, pbPrivateKeyBlob, pcbPrivateKeyBlob);
}
/// @brief Dynamic wrapper for `CryptExportPublicKeyInfo` (ord=1161 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCryptExportPublicKeyInfo = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hCryptProvOrNCryptKey, std::uint32_t dwKeySpec, std::uint32_t dwCertEncodingType, const void* pInfo, std::uint32_t* pcbInfo);
[[nodiscard]] inline std::expected<TFnCryptExportPublicKeyInfo, LoadError> ResolveCryptExportPublicKeyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptExportPublicKeyInfo>(s_cache, ModuleName, "CryptExportPublicKeyInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptExportPublicKeyInfo(std::uintptr_t hCryptProvOrNCryptKey, std::uint32_t dwKeySpec, std::uint32_t dwCertEncodingType, const void* pInfo, std::uint32_t* pcbInfo) noexcept
{
    const auto fn = ResolveCryptExportPublicKeyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProvOrNCryptKey, dwKeySpec, dwCertEncodingType, pInfo, pcbInfo);
}
/// @brief Dynamic wrapper for `CryptExportPublicKeyInfoEx` (ord=1162 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnCryptExportPublicKeyInfoEx = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hCryptProvOrNCryptKey, std::uint32_t dwKeySpec, std::uint32_t dwCertEncodingType, char* pszPublicKeyObjId, std::uint32_t dwFlags, void* pvAuxInfo, const void* pInfo, std::uint32_t* pcbInfo);
[[nodiscard]] inline std::expected<TFnCryptExportPublicKeyInfoEx, LoadError> ResolveCryptExportPublicKeyInfoEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptExportPublicKeyInfoEx>(s_cache, ModuleName, "CryptExportPublicKeyInfoEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptExportPublicKeyInfoEx(std::uintptr_t hCryptProvOrNCryptKey, std::uint32_t dwKeySpec, std::uint32_t dwCertEncodingType, char* pszPublicKeyObjId, std::uint32_t dwFlags, void* pvAuxInfo, const void* pInfo, std::uint32_t* pcbInfo) noexcept
{
    const auto fn = ResolveCryptExportPublicKeyInfoEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProvOrNCryptKey, dwKeySpec, dwCertEncodingType, pszPublicKeyObjId, dwFlags, pvAuxInfo, pInfo, pcbInfo);
}
/// @brief Dynamic wrapper for `CryptExportPublicKeyInfoFromBCryptKeyHandle` (ord=1163 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptExportPublicKeyInfoFromBCryptKeyHandle = std::int32_t(CBNT_WINAPI*)(void* hBCryptKey, std::uint32_t dwCertEncodingType, char* pszPublicKeyObjId, std::uint32_t dwFlags, void* pvAuxInfo, const void* pInfo, std::uint32_t* pcbInfo);
[[nodiscard]] inline std::expected<TFnCryptExportPublicKeyInfoFromBCryptKeyHandle, LoadError> ResolveCryptExportPublicKeyInfoFromBCryptKeyHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptExportPublicKeyInfoFromBCryptKeyHandle>(s_cache, ModuleName, "CryptExportPublicKeyInfoFromBCryptKeyHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptExportPublicKeyInfoFromBCryptKeyHandle(void* hBCryptKey, std::uint32_t dwCertEncodingType, char* pszPublicKeyObjId, std::uint32_t dwFlags, void* pvAuxInfo, const void* pInfo, std::uint32_t* pcbInfo) noexcept
{
    const auto fn = ResolveCryptExportPublicKeyInfoFromBCryptKeyHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hBCryptKey, dwCertEncodingType, pszPublicKeyObjId, dwFlags, pvAuxInfo, pInfo, pcbInfo);
}
/// @brief Dynamic wrapper for `CryptFindCertificateKeyProvInfo` (ord=1164 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCryptFindCertificateKeyProvInfo = std::int32_t(CBNT_WINAPI*)(const void* pCert, std::uint32_t dwFlags, void* pvReserved);
[[nodiscard]] inline std::expected<TFnCryptFindCertificateKeyProvInfo, LoadError> ResolveCryptFindCertificateKeyProvInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptFindCertificateKeyProvInfo>(s_cache, ModuleName, "CryptFindCertificateKeyProvInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptFindCertificateKeyProvInfo(const void* pCert, std::uint32_t dwFlags, void* pvReserved) noexcept
{
    const auto fn = ResolveCryptFindCertificateKeyProvInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCert, dwFlags, pvReserved);
}
/// @brief Dynamic wrapper for `CryptFindLocalizedName` (ord=1165 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCryptFindLocalizedName = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pwszCryptName);
[[nodiscard]] inline std::expected<TFnCryptFindLocalizedName, LoadError> ResolveCryptFindLocalizedName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptFindLocalizedName>(s_cache, ModuleName, "CryptFindLocalizedName");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeCryptFindLocalizedName(const wchar_t* pwszCryptName) noexcept
{
    const auto fn = ResolveCryptFindLocalizedName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszCryptName);
}
/// @brief Dynamic wrapper for `CryptFindOIDInfo` (ord=1166 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCryptFindOIDInfo = const void*(CBNT_WINAPI*)(std::uint32_t dwKeyType, void* pvKey, std::uint32_t dwGroupId);
[[nodiscard]] inline std::expected<TFnCryptFindOIDInfo, LoadError> ResolveCryptFindOIDInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptFindOIDInfo>(s_cache, ModuleName, "CryptFindOIDInfo");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeCryptFindOIDInfo(std::uint32_t dwKeyType, void* pvKey, std::uint32_t dwGroupId) noexcept
{
    const auto fn = ResolveCryptFindOIDInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwKeyType, pvKey, dwGroupId);
}
/// @brief Dynamic wrapper for `CryptFormatObject` (ord=1167 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnCryptFormatObject = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, std::uint32_t dwFormatType, std::uint32_t dwFormatStrType, void* pFormatStruct, const char* structType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, void* pbFormat, std::uint32_t* pcbFormat);
[[nodiscard]] inline std::expected<TFnCryptFormatObject, LoadError> ResolveCryptFormatObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptFormatObject>(s_cache, ModuleName, "CryptFormatObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptFormatObject(std::uint32_t dwCertEncodingType, std::uint32_t dwFormatType, std::uint32_t dwFormatStrType, void* pFormatStruct, const char* structType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, void* pbFormat, std::uint32_t* pcbFormat) noexcept
{
    const auto fn = ResolveCryptFormatObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, dwFormatType, dwFormatStrType, pFormatStruct, structType, pbEncoded, cbEncoded, pbFormat, pcbFormat);
}
/// @brief Dynamic wrapper for `CryptFreeOIDFunctionAddress` (ord=1168 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCryptFreeOIDFunctionAddress = std::int32_t(CBNT_WINAPI*)(void* hFuncAddr, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptFreeOIDFunctionAddress, LoadError> ResolveCryptFreeOIDFunctionAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptFreeOIDFunctionAddress>(s_cache, ModuleName, "CryptFreeOIDFunctionAddress");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptFreeOIDFunctionAddress(void* hFuncAddr, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptFreeOIDFunctionAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hFuncAddr, dwFlags);
}
/// @brief Dynamic wrapper for `CryptGetAsyncParam` (ord=1169 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptGetAsyncParam = std::int32_t(CBNT_WINAPI*)(void* hAsync, char* pszParamOid, void* ppvParam, void* ppfnFree);
[[nodiscard]] inline std::expected<TFnCryptGetAsyncParam, LoadError> ResolveCryptGetAsyncParam() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGetAsyncParam>(s_cache, ModuleName, "CryptGetAsyncParam");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptGetAsyncParam(void* hAsync, char* pszParamOid, void* ppvParam, void* ppfnFree) noexcept
{
    const auto fn = ResolveCryptGetAsyncParam();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAsync, pszParamOid, ppvParam, ppfnFree);
}
/// @brief Dynamic wrapper for `CryptGetDefaultOIDDllList` (ord=1170 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCryptGetDefaultOIDDllList = std::int32_t(CBNT_WINAPI*)(void* hFuncSet, std::uint32_t dwEncodingType, wchar_t* pwszDllList, std::uint32_t* pcchDllList);
[[nodiscard]] inline std::expected<TFnCryptGetDefaultOIDDllList, LoadError> ResolveCryptGetDefaultOIDDllList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGetDefaultOIDDllList>(s_cache, ModuleName, "CryptGetDefaultOIDDllList");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptGetDefaultOIDDllList(void* hFuncSet, std::uint32_t dwEncodingType, wchar_t* pwszDllList, std::uint32_t* pcchDllList) noexcept
{
    const auto fn = ResolveCryptGetDefaultOIDDllList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hFuncSet, dwEncodingType, pwszDllList, pcchDllList);
}
/// @brief Dynamic wrapper for `CryptGetDefaultOIDFunctionAddress` (ord=1171 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCryptGetDefaultOIDFunctionAddress = std::int32_t(CBNT_WINAPI*)(void* hFuncSet, std::uint32_t dwEncodingType, const wchar_t* pwszDll, std::uint32_t dwFlags, void** ppvFuncAddr, void* phFuncAddr);
[[nodiscard]] inline std::expected<TFnCryptGetDefaultOIDFunctionAddress, LoadError> ResolveCryptGetDefaultOIDFunctionAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGetDefaultOIDFunctionAddress>(s_cache, ModuleName, "CryptGetDefaultOIDFunctionAddress");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptGetDefaultOIDFunctionAddress(void* hFuncSet, std::uint32_t dwEncodingType, const wchar_t* pwszDll, std::uint32_t dwFlags, void** ppvFuncAddr, void* phFuncAddr) noexcept
{
    const auto fn = ResolveCryptGetDefaultOIDFunctionAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hFuncSet, dwEncodingType, pwszDll, dwFlags, ppvFuncAddr, phFuncAddr);
}
/// @brief Dynamic wrapper for `CryptGetKeyIdentifierProperty` (ord=1172 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptGetKeyIdentifierProperty = std::int32_t(CBNT_WINAPI*)(const void* pKeyIdentifier, std::uint32_t dwPropId, std::uint32_t dwFlags, const wchar_t* pwszComputerName, void* pvReserved, void* pvData, std::uint32_t* pcbData);
[[nodiscard]] inline std::expected<TFnCryptGetKeyIdentifierProperty, LoadError> ResolveCryptGetKeyIdentifierProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGetKeyIdentifierProperty>(s_cache, ModuleName, "CryptGetKeyIdentifierProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptGetKeyIdentifierProperty(const void* pKeyIdentifier, std::uint32_t dwPropId, std::uint32_t dwFlags, const wchar_t* pwszComputerName, void* pvReserved, void* pvData, std::uint32_t* pcbData) noexcept
{
    const auto fn = ResolveCryptGetKeyIdentifierProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pKeyIdentifier, dwPropId, dwFlags, pwszComputerName, pvReserved, pvData, pcbData);
}
/// @brief Dynamic wrapper for `CryptGetMessageCertificates` (ord=1173 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCryptGetMessageCertificates = void*(CBNT_WINAPI*)(std::uint32_t dwMsgAndCertEncodingType, std::uintptr_t hCryptProv, std::uint32_t dwFlags, const std::uint8_t* pbSignedBlob, std::uint32_t cbSignedBlob);
[[nodiscard]] inline std::expected<TFnCryptGetMessageCertificates, LoadError> ResolveCryptGetMessageCertificates() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGetMessageCertificates>(s_cache, ModuleName, "CryptGetMessageCertificates");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCryptGetMessageCertificates(std::uint32_t dwMsgAndCertEncodingType, std::uintptr_t hCryptProv, std::uint32_t dwFlags, const std::uint8_t* pbSignedBlob, std::uint32_t cbSignedBlob) noexcept
{
    const auto fn = ResolveCryptGetMessageCertificates();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwMsgAndCertEncodingType, hCryptProv, dwFlags, pbSignedBlob, cbSignedBlob);
}
/// @brief Dynamic wrapper for `CryptGetMessageSignerCount` (ord=1174 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCryptGetMessageSignerCount = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwMsgEncodingType, const std::uint8_t* pbSignedBlob, std::uint32_t cbSignedBlob);
[[nodiscard]] inline std::expected<TFnCryptGetMessageSignerCount, LoadError> ResolveCryptGetMessageSignerCount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGetMessageSignerCount>(s_cache, ModuleName, "CryptGetMessageSignerCount");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptGetMessageSignerCount(std::uint32_t dwMsgEncodingType, const std::uint8_t* pbSignedBlob, std::uint32_t cbSignedBlob) noexcept
{
    const auto fn = ResolveCryptGetMessageSignerCount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwMsgEncodingType, pbSignedBlob, cbSignedBlob);
}
/// @brief Dynamic wrapper for `CryptGetOIDFunctionAddress` (ord=1175 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCryptGetOIDFunctionAddress = std::int32_t(CBNT_WINAPI*)(void* hFuncSet, std::uint32_t dwEncodingType, const char* pszOID, std::uint32_t dwFlags, void** ppvFuncAddr, void* phFuncAddr);
[[nodiscard]] inline std::expected<TFnCryptGetOIDFunctionAddress, LoadError> ResolveCryptGetOIDFunctionAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGetOIDFunctionAddress>(s_cache, ModuleName, "CryptGetOIDFunctionAddress");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptGetOIDFunctionAddress(void* hFuncSet, std::uint32_t dwEncodingType, const char* pszOID, std::uint32_t dwFlags, void** ppvFuncAddr, void* phFuncAddr) noexcept
{
    const auto fn = ResolveCryptGetOIDFunctionAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hFuncSet, dwEncodingType, pszOID, dwFlags, ppvFuncAddr, phFuncAddr);
}
/// @brief Dynamic wrapper for `CryptGetOIDFunctionValue` (ord=1176 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptGetOIDFunctionValue = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwEncodingType, const char* pszFuncName, const char* pszOID, const wchar_t* pwszValueName, std::uint32_t* pdwValueType, std::uint8_t* pbValueData, std::uint32_t* pcbValueData);
[[nodiscard]] inline std::expected<TFnCryptGetOIDFunctionValue, LoadError> ResolveCryptGetOIDFunctionValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGetOIDFunctionValue>(s_cache, ModuleName, "CryptGetOIDFunctionValue");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptGetOIDFunctionValue(std::uint32_t dwEncodingType, const char* pszFuncName, const char* pszOID, const wchar_t* pwszValueName, std::uint32_t* pdwValueType, std::uint8_t* pbValueData, std::uint32_t* pcbValueData) noexcept
{
    const auto fn = ResolveCryptGetOIDFunctionValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwEncodingType, pszFuncName, pszOID, pwszValueName, pdwValueType, pbValueData, pcbValueData);
}
/// @brief Dynamic wrapper for `CryptHashCertificate` (ord=1177 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptHashCertificate = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hCryptProv, std::uint32_t algid, std::uint32_t dwFlags, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash);
[[nodiscard]] inline std::expected<TFnCryptHashCertificate, LoadError> ResolveCryptHashCertificate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptHashCertificate>(s_cache, ModuleName, "CryptHashCertificate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptHashCertificate(std::uintptr_t hCryptProv, std::uint32_t algid, std::uint32_t dwFlags, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash) noexcept
{
    const auto fn = ResolveCryptHashCertificate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProv, algid, dwFlags, pbEncoded, cbEncoded, pbComputedHash, pcbComputedHash);
}
/// @brief Dynamic wrapper for `CryptHashCertificate2` (ord=1178 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptHashCertificate2 = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwszCNGHashAlgid, std::uint32_t dwFlags, void* pvReserved, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash);
[[nodiscard]] inline std::expected<TFnCryptHashCertificate2, LoadError> ResolveCryptHashCertificate2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptHashCertificate2>(s_cache, ModuleName, "CryptHashCertificate2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptHashCertificate2(const wchar_t* pwszCNGHashAlgid, std::uint32_t dwFlags, void* pvReserved, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash) noexcept
{
    const auto fn = ResolveCryptHashCertificate2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszCNGHashAlgid, dwFlags, pvReserved, pbEncoded, cbEncoded, pbComputedHash, pcbComputedHash);
}
/// @brief Dynamic wrapper for `CryptHashMessage` (ord=1179 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnCryptHashMessage = std::int32_t(CBNT_WINAPI*)(const void* pHashPara, std::int32_t fDetachedHash, std::uint32_t cToBeHashed, const void* rgpbToBeHashed, void* rgcbToBeHashed, std::uint8_t* pbHashedBlob, std::uint32_t* pcbHashedBlob, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash);
[[nodiscard]] inline std::expected<TFnCryptHashMessage, LoadError> ResolveCryptHashMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptHashMessage>(s_cache, ModuleName, "CryptHashMessage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptHashMessage(const void* pHashPara, std::int32_t fDetachedHash, std::uint32_t cToBeHashed, const void* rgpbToBeHashed, void* rgcbToBeHashed, std::uint8_t* pbHashedBlob, std::uint32_t* pcbHashedBlob, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash) noexcept
{
    const auto fn = ResolveCryptHashMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pHashPara, fDetachedHash, cToBeHashed, rgpbToBeHashed, rgcbToBeHashed, pbHashedBlob, pcbHashedBlob, pbComputedHash, pcbComputedHash);
}
/// @brief Dynamic wrapper for `CryptHashPublicKeyInfo` (ord=1180 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptHashPublicKeyInfo = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hCryptProv, std::uint32_t algid, std::uint32_t dwFlags, std::uint32_t dwCertEncodingType, const void* pInfo, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash);
[[nodiscard]] inline std::expected<TFnCryptHashPublicKeyInfo, LoadError> ResolveCryptHashPublicKeyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptHashPublicKeyInfo>(s_cache, ModuleName, "CryptHashPublicKeyInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptHashPublicKeyInfo(std::uintptr_t hCryptProv, std::uint32_t algid, std::uint32_t dwFlags, std::uint32_t dwCertEncodingType, const void* pInfo, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash) noexcept
{
    const auto fn = ResolveCryptHashPublicKeyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProv, algid, dwFlags, dwCertEncodingType, pInfo, pbComputedHash, pcbComputedHash);
}
/// @brief Dynamic wrapper for `CryptHashToBeSigned` (ord=1181 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCryptHashToBeSigned = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hCryptProv, std::uint32_t dwCertEncodingType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash);
[[nodiscard]] inline std::expected<TFnCryptHashToBeSigned, LoadError> ResolveCryptHashToBeSigned() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptHashToBeSigned>(s_cache, ModuleName, "CryptHashToBeSigned");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptHashToBeSigned(std::uintptr_t hCryptProv, std::uint32_t dwCertEncodingType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash) noexcept
{
    const auto fn = ResolveCryptHashToBeSigned();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProv, dwCertEncodingType, pbEncoded, cbEncoded, pbComputedHash, pcbComputedHash);
}
/// @brief Official Win11 SDK um/wincrypt.h + crypt32.lib `_CryptImportPKCS8@36` (CRYPT_PKCS8_IMPORT_PARAMS flattened 24B + 3*4B = 36B). (ord=1182 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=36B)
using TFnCryptImportPKCS8 = std::int32_t(CBNT_WINAPI*)(std::uint32_t privateKeySize, void* privateKeyData, void* resolveHProvFunc, void* resolveVoidArg, void* decryptPrivateKeyFunc, void* decryptVoidArg, std::uint32_t flags, void* auxInfo, void* cryptProvOut);
[[nodiscard]] inline std::expected<TFnCryptImportPKCS8, LoadError> ResolveCryptImportPKCS8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptImportPKCS8>(s_cache, ModuleName, "CryptImportPKCS8");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptImportPKCS8(std::uint32_t privateKeySize, void* privateKeyData, void* resolveHProvFunc, void* resolveVoidArg, void* decryptPrivateKeyFunc, void* decryptVoidArg, std::uint32_t flags, void* auxInfo, void* cryptProvOut) noexcept
{
    const auto fn = ResolveCryptImportPKCS8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(privateKeySize, privateKeyData, resolveHProvFunc, resolveVoidArg, decryptPrivateKeyFunc, decryptVoidArg, flags, auxInfo, cryptProvOut);
}
/// @brief Dynamic wrapper for `CryptImportPublicKeyInfo` (ord=1183 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptImportPublicKeyInfo = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hCryptProv, std::uint32_t dwCertEncodingType, const void* pInfo, std::uintptr_t* phKey);
[[nodiscard]] inline std::expected<TFnCryptImportPublicKeyInfo, LoadError> ResolveCryptImportPublicKeyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptImportPublicKeyInfo>(s_cache, ModuleName, "CryptImportPublicKeyInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptImportPublicKeyInfo(std::uintptr_t hCryptProv, std::uint32_t dwCertEncodingType, const void* pInfo, std::uintptr_t* phKey) noexcept
{
    const auto fn = ResolveCryptImportPublicKeyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProv, dwCertEncodingType, pInfo, phKey);
}
/// @brief Dynamic wrapper for `CryptImportPublicKeyInfoEx` (ord=1184 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCryptImportPublicKeyInfoEx = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hCryptProv, std::uint32_t dwCertEncodingType, const void* pInfo, std::uint32_t aiKeyAlg, std::uint32_t dwFlags, void* pvAuxInfo, std::uintptr_t* phKey);
[[nodiscard]] inline std::expected<TFnCryptImportPublicKeyInfoEx, LoadError> ResolveCryptImportPublicKeyInfoEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptImportPublicKeyInfoEx>(s_cache, ModuleName, "CryptImportPublicKeyInfoEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptImportPublicKeyInfoEx(std::uintptr_t hCryptProv, std::uint32_t dwCertEncodingType, const void* pInfo, std::uint32_t aiKeyAlg, std::uint32_t dwFlags, void* pvAuxInfo, std::uintptr_t* phKey) noexcept
{
    const auto fn = ResolveCryptImportPublicKeyInfoEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProv, dwCertEncodingType, pInfo, aiKeyAlg, dwFlags, pvAuxInfo, phKey);
}
/// @brief Dynamic wrapper for `CryptImportPublicKeyInfoEx2` (ord=1185 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCryptImportPublicKeyInfoEx2 = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwCertEncodingType, const void* pInfo, std::uint32_t dwFlags, void* pvAuxInfo, void* phKey);
[[nodiscard]] inline std::expected<TFnCryptImportPublicKeyInfoEx2, LoadError> ResolveCryptImportPublicKeyInfoEx2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptImportPublicKeyInfoEx2>(s_cache, ModuleName, "CryptImportPublicKeyInfoEx2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptImportPublicKeyInfoEx2(std::uint32_t dwCertEncodingType, const void* pInfo, std::uint32_t dwFlags, void* pvAuxInfo, void* phKey) noexcept
{
    const auto fn = ResolveCryptImportPublicKeyInfoEx2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwCertEncodingType, pInfo, dwFlags, pvAuxInfo, phKey);
}
/// @brief Dynamic wrapper for `CryptInitOIDFunctionSet` (ord=1186 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCryptInitOIDFunctionSet = void*(CBNT_WINAPI*)(const char* pszFuncName, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptInitOIDFunctionSet, LoadError> ResolveCryptInitOIDFunctionSet() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptInitOIDFunctionSet>(s_cache, ModuleName, "CryptInitOIDFunctionSet");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCryptInitOIDFunctionSet(const char* pszFuncName, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptInitOIDFunctionSet();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFuncName, dwFlags);
}
/// @brief Dynamic wrapper for `CryptInstallDefaultContext` (ord=1187 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCryptInstallDefaultContext = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hCryptProv, std::uint32_t dwDefaultType, const void* pvDefaultPara, std::uint32_t dwFlags, void* pvReserved, void* phDefaultContext);
[[nodiscard]] inline std::expected<TFnCryptInstallDefaultContext, LoadError> ResolveCryptInstallDefaultContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptInstallDefaultContext>(s_cache, ModuleName, "CryptInstallDefaultContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptInstallDefaultContext(std::uintptr_t hCryptProv, std::uint32_t dwDefaultType, const void* pvDefaultPara, std::uint32_t dwFlags, void* pvReserved, void* phDefaultContext) noexcept
{
    const auto fn = ResolveCryptInstallDefaultContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProv, dwDefaultType, pvDefaultPara, dwFlags, pvReserved, phDefaultContext);
}
/// @brief Dynamic wrapper for `CryptInstallOIDFunctionAddress` (ord=1188 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCryptInstallOIDFunctionAddress = std::int32_t(CBNT_WINAPI*)(HMODULE hModule, std::uint32_t dwEncodingType, const char* pszFuncName, std::uint32_t cFuncEntry, const void* rgFuncEntry, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptInstallOIDFunctionAddress, LoadError> ResolveCryptInstallOIDFunctionAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptInstallOIDFunctionAddress>(s_cache, ModuleName, "CryptInstallOIDFunctionAddress");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptInstallOIDFunctionAddress(HMODULE hModule, std::uint32_t dwEncodingType, const char* pszFuncName, std::uint32_t cFuncEntry, const void* rgFuncEntry, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptInstallOIDFunctionAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hModule, dwEncodingType, pszFuncName, cFuncEntry, rgFuncEntry, dwFlags);
}
/// @brief Dynamic wrapper for `CryptLoadSip` (ord=1189 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnCryptLoadSip = std::int32_t(CBNT_WINAPI*)(const void* pgSubject, std::uint32_t dwFlags, void* pSipDispatch);
[[nodiscard]] inline std::expected<TFnCryptLoadSip, LoadError> ResolveCryptLoadSip() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptLoadSip>(s_cache, ModuleName, "CryptLoadSip");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptLoadSip(const void* pgSubject, std::uint32_t dwFlags, void* pSipDispatch) noexcept
{
    const auto fn = ResolveCryptLoadSip();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pgSubject, dwFlags, pSipDispatch);
}
/// @brief Dynamic wrapper for `CryptMemAlloc` (ord=1190 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCryptMemAlloc = void*(CBNT_WINAPI*)(std::uint32_t cbSize);
[[nodiscard]] inline std::expected<TFnCryptMemAlloc, LoadError> ResolveCryptMemAlloc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMemAlloc>(s_cache, ModuleName, "CryptMemAlloc");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCryptMemAlloc(std::uint32_t cbSize) noexcept
{
    const auto fn = ResolveCryptMemAlloc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cbSize);
}
/// @brief Dynamic wrapper for `CryptMemFree` (ord=1191 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCryptMemFree = void(CBNT_WINAPI*)(void* pv);
[[nodiscard]] inline std::expected<TFnCryptMemFree, LoadError> ResolveCryptMemFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMemFree>(s_cache, ModuleName, "CryptMemFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCryptMemFree(void* pv) noexcept
{
    const auto fn = ResolveCryptMemFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pv);
    return {};
}
/// @brief Dynamic wrapper for `CryptMemRealloc` (ord=1192 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCryptMemRealloc = void*(CBNT_WINAPI*)(void* pv, std::uint32_t cbSize);
[[nodiscard]] inline std::expected<TFnCryptMemRealloc, LoadError> ResolveCryptMemRealloc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMemRealloc>(s_cache, ModuleName, "CryptMemRealloc");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCryptMemRealloc(void* pv, std::uint32_t cbSize) noexcept
{
    const auto fn = ResolveCryptMemRealloc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pv, cbSize);
}
/// @brief Dynamic wrapper for `CryptMsgCalculateEncodedLength` (ord=1193 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCryptMsgCalculateEncodedLength = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dwMsgEncodingType, std::uint32_t dwFlags, std::uint32_t dwMsgType, const void* pvMsgEncodeInfo, char* pszInnerContentObjID, std::uint32_t cbData);
[[nodiscard]] inline std::expected<TFnCryptMsgCalculateEncodedLength, LoadError> ResolveCryptMsgCalculateEncodedLength() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMsgCalculateEncodedLength>(s_cache, ModuleName, "CryptMsgCalculateEncodedLength");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCryptMsgCalculateEncodedLength(std::uint32_t dwMsgEncodingType, std::uint32_t dwFlags, std::uint32_t dwMsgType, const void* pvMsgEncodeInfo, char* pszInnerContentObjID, std::uint32_t cbData) noexcept
{
    const auto fn = ResolveCryptMsgCalculateEncodedLength();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwMsgEncodingType, dwFlags, dwMsgType, pvMsgEncodeInfo, pszInnerContentObjID, cbData);
}
/// @brief Dynamic wrapper for `CryptMsgClose` (ord=1194 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCryptMsgClose = std::int32_t(CBNT_WINAPI*)(void* hCryptMsg);
[[nodiscard]] inline std::expected<TFnCryptMsgClose, LoadError> ResolveCryptMsgClose() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMsgClose>(s_cache, ModuleName, "CryptMsgClose");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptMsgClose(void* hCryptMsg) noexcept
{
    const auto fn = ResolveCryptMsgClose();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptMsg);
}
/// @brief Dynamic wrapper for `CryptMsgControl` (ord=1195 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptMsgControl = std::int32_t(CBNT_WINAPI*)(void* hCryptMsg, std::uint32_t dwFlags, std::uint32_t dwCtrlType, const void* pvCtrlPara);
[[nodiscard]] inline std::expected<TFnCryptMsgControl, LoadError> ResolveCryptMsgControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMsgControl>(s_cache, ModuleName, "CryptMsgControl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptMsgControl(void* hCryptMsg, std::uint32_t dwFlags, std::uint32_t dwCtrlType, const void* pvCtrlPara) noexcept
{
    const auto fn = ResolveCryptMsgControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptMsg, dwFlags, dwCtrlType, pvCtrlPara);
}
/// @brief Dynamic wrapper for `CryptMsgCountersign` (ord=1196 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptMsgCountersign = std::int32_t(CBNT_WINAPI*)(void* hCryptMsg, std::uint32_t dwIndex, std::uint32_t cCountersigners, const void* rgCountersigners);
[[nodiscard]] inline std::expected<TFnCryptMsgCountersign, LoadError> ResolveCryptMsgCountersign() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMsgCountersign>(s_cache, ModuleName, "CryptMsgCountersign");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptMsgCountersign(void* hCryptMsg, std::uint32_t dwIndex, std::uint32_t cCountersigners, const void* rgCountersigners) noexcept
{
    const auto fn = ResolveCryptMsgCountersign();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptMsg, dwIndex, cCountersigners, rgCountersigners);
}
/// @brief Dynamic wrapper for `CryptMsgCountersignEncoded` (ord=1197 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptMsgCountersignEncoded = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwEncodingType, std::uint8_t* pbSignerInfo, std::uint32_t cbSignerInfo, std::uint32_t cCountersigners, const void* rgCountersigners, std::uint8_t* pbCountersignature, std::uint32_t* pcbCountersignature);
[[nodiscard]] inline std::expected<TFnCryptMsgCountersignEncoded, LoadError> ResolveCryptMsgCountersignEncoded() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMsgCountersignEncoded>(s_cache, ModuleName, "CryptMsgCountersignEncoded");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptMsgCountersignEncoded(std::uint32_t dwEncodingType, std::uint8_t* pbSignerInfo, std::uint32_t cbSignerInfo, std::uint32_t cCountersigners, const void* rgCountersigners, std::uint8_t* pbCountersignature, std::uint32_t* pcbCountersignature) noexcept
{
    const auto fn = ResolveCryptMsgCountersignEncoded();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwEncodingType, pbSignerInfo, cbSignerInfo, cCountersigners, rgCountersigners, pbCountersignature, pcbCountersignature);
}
/// @brief Dynamic wrapper for `CryptMsgDuplicate` (ord=1198 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCryptMsgDuplicate = void*(CBNT_WINAPI*)(void* hCryptMsg);
[[nodiscard]] inline std::expected<TFnCryptMsgDuplicate, LoadError> ResolveCryptMsgDuplicate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMsgDuplicate>(s_cache, ModuleName, "CryptMsgDuplicate");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCryptMsgDuplicate(void* hCryptMsg) noexcept
{
    const auto fn = ResolveCryptMsgDuplicate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptMsg);
}
/// @brief Dynamic wrapper for `CryptMsgEncodeAndSignCTL` (ord=1199 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCryptMsgEncodeAndSignCTL = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwMsgEncodingType, const void* pCtlInfo, const void* pSignInfo, std::uint32_t dwFlags, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded);
[[nodiscard]] inline std::expected<TFnCryptMsgEncodeAndSignCTL, LoadError> ResolveCryptMsgEncodeAndSignCTL() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMsgEncodeAndSignCTL>(s_cache, ModuleName, "CryptMsgEncodeAndSignCTL");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptMsgEncodeAndSignCTL(std::uint32_t dwMsgEncodingType, const void* pCtlInfo, const void* pSignInfo, std::uint32_t dwFlags, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded) noexcept
{
    const auto fn = ResolveCryptMsgEncodeAndSignCTL();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwMsgEncodingType, pCtlInfo, pSignInfo, dwFlags, pbEncoded, pcbEncoded);
}
/// @brief Dynamic wrapper for `CryptMsgGetAndVerifySigner` (ord=1200 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCryptMsgGetAndVerifySigner = std::int32_t(CBNT_WINAPI*)(void* hCryptMsg, std::uint32_t cSignerStore, void* rghSignerStore, std::uint32_t dwFlags, void* ppSigner, std::uint32_t* pdwSignerIndex);
[[nodiscard]] inline std::expected<TFnCryptMsgGetAndVerifySigner, LoadError> ResolveCryptMsgGetAndVerifySigner() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMsgGetAndVerifySigner>(s_cache, ModuleName, "CryptMsgGetAndVerifySigner");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptMsgGetAndVerifySigner(void* hCryptMsg, std::uint32_t cSignerStore, void* rghSignerStore, std::uint32_t dwFlags, void* ppSigner, std::uint32_t* pdwSignerIndex) noexcept
{
    const auto fn = ResolveCryptMsgGetAndVerifySigner();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptMsg, cSignerStore, rghSignerStore, dwFlags, ppSigner, pdwSignerIndex);
}
/// @brief Dynamic wrapper for `CryptMsgGetParam` (ord=1201 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCryptMsgGetParam = std::int32_t(CBNT_WINAPI*)(void* hCryptMsg, std::uint32_t dwParamType, std::uint32_t dwIndex, void* pvData, std::uint32_t* pcbData);
[[nodiscard]] inline std::expected<TFnCryptMsgGetParam, LoadError> ResolveCryptMsgGetParam() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMsgGetParam>(s_cache, ModuleName, "CryptMsgGetParam");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptMsgGetParam(void* hCryptMsg, std::uint32_t dwParamType, std::uint32_t dwIndex, void* pvData, std::uint32_t* pcbData) noexcept
{
    const auto fn = ResolveCryptMsgGetParam();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptMsg, dwParamType, dwIndex, pvData, pcbData);
}
/// @brief Dynamic wrapper for `CryptMsgOpenToDecode` (ord=1202 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCryptMsgOpenToDecode = void*(CBNT_WINAPI*)(std::uint32_t dwMsgEncodingType, std::uint32_t dwFlags, std::uint32_t dwMsgType, std::uintptr_t hCryptProv, const void* pRecipientInfo, const void* pStreamInfo);
[[nodiscard]] inline std::expected<TFnCryptMsgOpenToDecode, LoadError> ResolveCryptMsgOpenToDecode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMsgOpenToDecode>(s_cache, ModuleName, "CryptMsgOpenToDecode");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCryptMsgOpenToDecode(std::uint32_t dwMsgEncodingType, std::uint32_t dwFlags, std::uint32_t dwMsgType, std::uintptr_t hCryptProv, const void* pRecipientInfo, const void* pStreamInfo) noexcept
{
    const auto fn = ResolveCryptMsgOpenToDecode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwMsgEncodingType, dwFlags, dwMsgType, hCryptProv, pRecipientInfo, pStreamInfo);
}
/// @brief Dynamic wrapper for `CryptMsgOpenToEncode` (ord=1203 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCryptMsgOpenToEncode = void*(CBNT_WINAPI*)(std::uint32_t dwMsgEncodingType, std::uint32_t dwFlags, std::uint32_t dwMsgType, const void* pvMsgEncodeInfo, char* pszInnerContentObjID, const void* pStreamInfo);
[[nodiscard]] inline std::expected<TFnCryptMsgOpenToEncode, LoadError> ResolveCryptMsgOpenToEncode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMsgOpenToEncode>(s_cache, ModuleName, "CryptMsgOpenToEncode");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCryptMsgOpenToEncode(std::uint32_t dwMsgEncodingType, std::uint32_t dwFlags, std::uint32_t dwMsgType, const void* pvMsgEncodeInfo, char* pszInnerContentObjID, const void* pStreamInfo) noexcept
{
    const auto fn = ResolveCryptMsgOpenToEncode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwMsgEncodingType, dwFlags, dwMsgType, pvMsgEncodeInfo, pszInnerContentObjID, pStreamInfo);
}
/// @brief Dynamic wrapper for `CryptMsgSignCTL` (ord=1204 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptMsgSignCTL = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwMsgEncodingType, std::uint8_t* pbCtlContent, std::uint32_t cbCtlContent, const void* pSignInfo, std::uint32_t dwFlags, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded);
[[nodiscard]] inline std::expected<TFnCryptMsgSignCTL, LoadError> ResolveCryptMsgSignCTL() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMsgSignCTL>(s_cache, ModuleName, "CryptMsgSignCTL");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptMsgSignCTL(std::uint32_t dwMsgEncodingType, std::uint8_t* pbCtlContent, std::uint32_t cbCtlContent, const void* pSignInfo, std::uint32_t dwFlags, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded) noexcept
{
    const auto fn = ResolveCryptMsgSignCTL();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwMsgEncodingType, pbCtlContent, cbCtlContent, pSignInfo, dwFlags, pbEncoded, pcbEncoded);
}
/// @brief Dynamic wrapper for `CryptMsgUpdate` (ord=1205 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptMsgUpdate = std::int32_t(CBNT_WINAPI*)(void* hCryptMsg, const std::uint8_t* pbData, std::uint32_t cbData, std::int32_t fFinal);
[[nodiscard]] inline std::expected<TFnCryptMsgUpdate, LoadError> ResolveCryptMsgUpdate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMsgUpdate>(s_cache, ModuleName, "CryptMsgUpdate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptMsgUpdate(void* hCryptMsg, const std::uint8_t* pbData, std::uint32_t cbData, std::int32_t fFinal) noexcept
{
    const auto fn = ResolveCryptMsgUpdate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptMsg, pbData, cbData, fFinal);
}
/// @brief Dynamic wrapper for `CryptMsgVerifyCountersignatureEncoded` (ord=1206 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCryptMsgVerifyCountersignatureEncoded = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hCryptProv, std::uint32_t dwEncodingType, std::uint8_t* pbSignerInfo, std::uint32_t cbSignerInfo, std::uint8_t* pbSignerInfoCountersignature, std::uint32_t cbSignerInfoCountersignature, const void* pciCountersigner);
[[nodiscard]] inline std::expected<TFnCryptMsgVerifyCountersignatureEncoded, LoadError> ResolveCryptMsgVerifyCountersignatureEncoded() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMsgVerifyCountersignatureEncoded>(s_cache, ModuleName, "CryptMsgVerifyCountersignatureEncoded");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptMsgVerifyCountersignatureEncoded(std::uintptr_t hCryptProv, std::uint32_t dwEncodingType, std::uint8_t* pbSignerInfo, std::uint32_t cbSignerInfo, std::uint8_t* pbSignerInfoCountersignature, std::uint32_t cbSignerInfoCountersignature, const void* pciCountersigner) noexcept
{
    const auto fn = ResolveCryptMsgVerifyCountersignatureEncoded();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProv, dwEncodingType, pbSignerInfo, cbSignerInfo, pbSignerInfoCountersignature, cbSignerInfoCountersignature, pciCountersigner);
}
/// @brief Dynamic wrapper for `CryptMsgVerifyCountersignatureEncodedEx` (ord=1207 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnCryptMsgVerifyCountersignatureEncodedEx = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hCryptProv, std::uint32_t dwEncodingType, std::uint8_t* pbSignerInfo, std::uint32_t cbSignerInfo, std::uint8_t* pbSignerInfoCountersignature, std::uint32_t cbSignerInfoCountersignature, std::uint32_t dwSignerType, void* pvSigner, std::uint32_t dwFlags, void* pvExtra);
[[nodiscard]] inline std::expected<TFnCryptMsgVerifyCountersignatureEncodedEx, LoadError> ResolveCryptMsgVerifyCountersignatureEncodedEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptMsgVerifyCountersignatureEncodedEx>(s_cache, ModuleName, "CryptMsgVerifyCountersignatureEncodedEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptMsgVerifyCountersignatureEncodedEx(std::uintptr_t hCryptProv, std::uint32_t dwEncodingType, std::uint8_t* pbSignerInfo, std::uint32_t cbSignerInfo, std::uint8_t* pbSignerInfoCountersignature, std::uint32_t cbSignerInfoCountersignature, std::uint32_t dwSignerType, void* pvSigner, std::uint32_t dwFlags, void* pvExtra) noexcept
{
    const auto fn = ResolveCryptMsgVerifyCountersignatureEncodedEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProv, dwEncodingType, pbSignerInfo, cbSignerInfo, pbSignerInfoCountersignature, cbSignerInfoCountersignature, dwSignerType, pvSigner, dwFlags, pvExtra);
}
/// @brief Dynamic wrapper for `CryptObjectLocatorFree` (ord=1012 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=4B).
using TFnCryptObjectLocatorFree = void(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnCryptObjectLocatorFree, LoadError> ResolveCryptObjectLocatorFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptObjectLocatorFree>(s_cache, ModuleName, "CryptObjectLocatorFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCryptObjectLocatorFree(void* context) noexcept
{
    const auto fn = ResolveCryptObjectLocatorFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief Dynamic wrapper for `CryptObjectLocatorGet` (ord=1013 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=12B).
using TFnCryptObjectLocatorGet = void*(CBNT_WINAPI*)(void* context, std::uint32_t flags, void* context2);
[[nodiscard]] inline std::expected<TFnCryptObjectLocatorGet, LoadError> ResolveCryptObjectLocatorGet() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptObjectLocatorGet>(s_cache, ModuleName, "CryptObjectLocatorGet");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCryptObjectLocatorGet(void* context, std::uint32_t flags, void* context2) noexcept
{
    const auto fn = ResolveCryptObjectLocatorGet();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, flags, context2);
}
/// @brief Dynamic wrapper for `CryptObjectLocatorGetContent` (ord=1014 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=4B).
using TFnCryptObjectLocatorGetContent = void*(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnCryptObjectLocatorGetContent, LoadError> ResolveCryptObjectLocatorGetContent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptObjectLocatorGetContent>(s_cache, ModuleName, "CryptObjectLocatorGetContent");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCryptObjectLocatorGetContent(void* context) noexcept
{
    const auto fn = ResolveCryptObjectLocatorGetContent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Dynamic wrapper for `CryptObjectLocatorGetUpdated` (ord=1015 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=4B).
using TFnCryptObjectLocatorGetUpdated = void*(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnCryptObjectLocatorGetUpdated, LoadError> ResolveCryptObjectLocatorGetUpdated() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptObjectLocatorGetUpdated>(s_cache, ModuleName, "CryptObjectLocatorGetUpdated");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCryptObjectLocatorGetUpdated(void* context) noexcept
{
    const auto fn = ResolveCryptObjectLocatorGetUpdated();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Dynamic wrapper for `CryptObjectLocatorInitialize` (ord=1016 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=20B).
using TFnCryptObjectLocatorInitialize = void*(CBNT_WINAPI*)(const char* text, std::uint32_t flags, std::uint32_t flags2, void* context, void* context2);
[[nodiscard]] inline std::expected<TFnCryptObjectLocatorInitialize, LoadError> ResolveCryptObjectLocatorInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptObjectLocatorInitialize>(s_cache, ModuleName, "CryptObjectLocatorInitialize");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCryptObjectLocatorInitialize(const char* text, std::uint32_t flags, std::uint32_t flags2, void* context, void* context2) noexcept
{
    const auto fn = ResolveCryptObjectLocatorInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, flags, flags2, context, context2);
}
/// @brief Dynamic wrapper for `CryptObjectLocatorIsChanged` (ord=1017 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=4B).
using TFnCryptObjectLocatorIsChanged = std::int32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnCryptObjectLocatorIsChanged, LoadError> ResolveCryptObjectLocatorIsChanged() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptObjectLocatorIsChanged>(s_cache, ModuleName, "CryptObjectLocatorIsChanged");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptObjectLocatorIsChanged(void* context) noexcept
{
    const auto fn = ResolveCryptObjectLocatorIsChanged();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Dynamic wrapper for `CryptObjectLocatorRelease` (ord=1018 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=8B).
using TFnCryptObjectLocatorRelease = void(CBNT_WINAPI*)(std::uint32_t flags, void* context);
[[nodiscard]] inline std::expected<TFnCryptObjectLocatorRelease, LoadError> ResolveCryptObjectLocatorRelease() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptObjectLocatorRelease>(s_cache, ModuleName, "CryptObjectLocatorRelease");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCryptObjectLocatorRelease(std::uint32_t flags, void* context) noexcept
{
    const auto fn = ResolveCryptObjectLocatorRelease();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags, context);
    return {};
}
/// @brief Dynamic wrapper for `CryptProtectData` (ord=1208 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptProtectData = std::int32_t(CBNT_WINAPI*)(void* pDataIn, const wchar_t* szDataDescr, void* pOptionalEntropy, void* pvReserved, void* pPromptStruct, std::uint32_t dwFlags, void* pDataOut);
[[nodiscard]] inline std::expected<TFnCryptProtectData, LoadError> ResolveCryptProtectData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptProtectData>(s_cache, ModuleName, "CryptProtectData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptProtectData(void* pDataIn, const wchar_t* szDataDescr, void* pOptionalEntropy, void* pvReserved, void* pPromptStruct, std::uint32_t dwFlags, void* pDataOut) noexcept
{
    const auto fn = ResolveCryptProtectData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDataIn, szDataDescr, pOptionalEntropy, pvReserved, pPromptStruct, dwFlags, pDataOut);
}
/// @brief Dynamic wrapper for `CryptProtectMemory` (ord=1209 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=DPAPI.CryptProtectMemory).
using TFnCryptProtectMemory = std::int32_t(CBNT_WINAPI*)(void* pDataIn, std::uint32_t cbDataIn, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptProtectMemory, LoadError> ResolveCryptProtectMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptProtectMemory>(s_cache, ModuleName, "CryptProtectMemory");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptProtectMemory(void* pDataIn, std::uint32_t cbDataIn, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptProtectMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDataIn, cbDataIn, dwFlags);
}
/// @brief Dynamic wrapper for `CryptQueryObject` (ord=1210 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnCryptQueryObject = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwObjectType, const void* pvObject, std::uint32_t dwExpectedContentTypeFlags, std::uint32_t dwExpectedFormatTypeFlags, std::uint32_t dwFlags, std::uint32_t* pdwMsgAndCertEncodingType, std::uint32_t* pdwContentType, std::uint32_t* pdwFormatType, void* phCertStore, void* phMsg, void** ppvContext);
[[nodiscard]] inline std::expected<TFnCryptQueryObject, LoadError> ResolveCryptQueryObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptQueryObject>(s_cache, ModuleName, "CryptQueryObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptQueryObject(std::uint32_t dwObjectType, const void* pvObject, std::uint32_t dwExpectedContentTypeFlags, std::uint32_t dwExpectedFormatTypeFlags, std::uint32_t dwFlags, std::uint32_t* pdwMsgAndCertEncodingType, std::uint32_t* pdwContentType, std::uint32_t* pdwFormatType, void* phCertStore, void* phMsg, void** ppvContext) noexcept
{
    const auto fn = ResolveCryptQueryObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwObjectType, pvObject, dwExpectedContentTypeFlags, dwExpectedFormatTypeFlags, dwFlags, pdwMsgAndCertEncodingType, pdwContentType, pdwFormatType, phCertStore, phMsg, ppvContext);
}
/// @brief Dynamic wrapper for `CryptRegisterDefaultOIDFunction` (ord=1211 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptRegisterDefaultOIDFunction = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwEncodingType, const char* pszFuncName, std::uint32_t dwIndex, const wchar_t* pwszDll);
[[nodiscard]] inline std::expected<TFnCryptRegisterDefaultOIDFunction, LoadError> ResolveCryptRegisterDefaultOIDFunction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptRegisterDefaultOIDFunction>(s_cache, ModuleName, "CryptRegisterDefaultOIDFunction");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptRegisterDefaultOIDFunction(std::uint32_t dwEncodingType, const char* pszFuncName, std::uint32_t dwIndex, const wchar_t* pwszDll) noexcept
{
    const auto fn = ResolveCryptRegisterDefaultOIDFunction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwEncodingType, pszFuncName, dwIndex, pwszDll);
}
/// @brief Dynamic wrapper for `CryptRegisterOIDFunction` (ord=1212 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCryptRegisterOIDFunction = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwEncodingType, const char* pszFuncName, const char* pszOID, const wchar_t* pwszDll, const char* pszOverrideFuncName);
[[nodiscard]] inline std::expected<TFnCryptRegisterOIDFunction, LoadError> ResolveCryptRegisterOIDFunction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptRegisterOIDFunction>(s_cache, ModuleName, "CryptRegisterOIDFunction");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptRegisterOIDFunction(std::uint32_t dwEncodingType, const char* pszFuncName, const char* pszOID, const wchar_t* pwszDll, const char* pszOverrideFuncName) noexcept
{
    const auto fn = ResolveCryptRegisterOIDFunction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwEncodingType, pszFuncName, pszOID, pwszDll, pszOverrideFuncName);
}
/// @brief Dynamic wrapper for `CryptRegisterOIDInfo` (ord=1213 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCryptRegisterOIDInfo = std::int32_t(CBNT_WINAPI*)(const void* pInfo, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptRegisterOIDInfo, LoadError> ResolveCryptRegisterOIDInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptRegisterOIDInfo>(s_cache, ModuleName, "CryptRegisterOIDInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptRegisterOIDInfo(const void* pInfo, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptRegisterOIDInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pInfo, dwFlags);
}
/// @brief Dynamic wrapper for `CryptRetrieveTimeStamp` (ord=1214 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnCryptRetrieveTimeStamp = std::int32_t(CBNT_WINAPI*)(const wchar_t* wszUrl, std::uint32_t dwRetrievalFlags, std::uint32_t dwTimeout, const char* pszHashId, const void* pPara, const std::uint8_t* pbData, std::uint32_t cbData, void* ppTsContext, void* ppTsSigner, void* phStore);
[[nodiscard]] inline std::expected<TFnCryptRetrieveTimeStamp, LoadError> ResolveCryptRetrieveTimeStamp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptRetrieveTimeStamp>(s_cache, ModuleName, "CryptRetrieveTimeStamp");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptRetrieveTimeStamp(const wchar_t* wszUrl, std::uint32_t dwRetrievalFlags, std::uint32_t dwTimeout, const char* pszHashId, const void* pPara, const std::uint8_t* pbData, std::uint32_t cbData, void* ppTsContext, void* ppTsSigner, void* phStore) noexcept
{
    const auto fn = ResolveCryptRetrieveTimeStamp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wszUrl, dwRetrievalFlags, dwTimeout, pszHashId, pPara, pbData, cbData, ppTsContext, ppTsSigner, phStore);
}
/// @brief Dynamic wrapper for `CryptSIPAddProvider` (ord=1215 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCryptSIPAddProvider = std::int32_t(CBNT_WINAPI*)(void* psNewProv);
[[nodiscard]] inline std::expected<TFnCryptSIPAddProvider, LoadError> ResolveCryptSIPAddProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSIPAddProvider>(s_cache, ModuleName, "CryptSIPAddProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSIPAddProvider(void* psNewProv) noexcept
{
    const auto fn = ResolveCryptSIPAddProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psNewProv);
}
/// @brief Dynamic wrapper for `CryptSIPCreateIndirectData` (ord=1216 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCryptSIPCreateIndirectData = std::int32_t(CBNT_WINAPI*)(void* pSubjectInfo, std::uint32_t* pcbIndirectData, void* pIndirectData);
[[nodiscard]] inline std::expected<TFnCryptSIPCreateIndirectData, LoadError> ResolveCryptSIPCreateIndirectData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSIPCreateIndirectData>(s_cache, ModuleName, "CryptSIPCreateIndirectData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSIPCreateIndirectData(void* pSubjectInfo, std::uint32_t* pcbIndirectData, void* pIndirectData) noexcept
{
    const auto fn = ResolveCryptSIPCreateIndirectData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSubjectInfo, pcbIndirectData, pIndirectData);
}
/// @brief Dynamic wrapper for `CryptSIPGetCaps` (ord=1217 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCryptSIPGetCaps = std::int32_t(CBNT_WINAPI*)(void* pSubjInfo, void* pCaps);
[[nodiscard]] inline std::expected<TFnCryptSIPGetCaps, LoadError> ResolveCryptSIPGetCaps() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSIPGetCaps>(s_cache, ModuleName, "CryptSIPGetCaps");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSIPGetCaps(void* pSubjInfo, void* pCaps) noexcept
{
    const auto fn = ResolveCryptSIPGetCaps();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSubjInfo, pCaps);
}
/// @brief Dynamic wrapper for `CryptSIPGetSealedDigest` (ord=1218 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCryptSIPGetSealedDigest = std::int32_t(CBNT_WINAPI*)(void* pSubjectInfo, const std::uint8_t* pSig, std::uint32_t dwSig, std::uint8_t* pbDigest, std::uint32_t* pcbDigest);
[[nodiscard]] inline std::expected<TFnCryptSIPGetSealedDigest, LoadError> ResolveCryptSIPGetSealedDigest() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSIPGetSealedDigest>(s_cache, ModuleName, "CryptSIPGetSealedDigest");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSIPGetSealedDigest(void* pSubjectInfo, const std::uint8_t* pSig, std::uint32_t dwSig, std::uint8_t* pbDigest, std::uint32_t* pcbDigest) noexcept
{
    const auto fn = ResolveCryptSIPGetSealedDigest();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSubjectInfo, pSig, dwSig, pbDigest, pcbDigest);
}
/// @brief Dynamic wrapper for `CryptSIPGetSignedDataMsg` (ord=1219 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCryptSIPGetSignedDataMsg = std::int32_t(CBNT_WINAPI*)(void* pSubjectInfo, std::uint32_t* pdwEncodingType, std::uint32_t dwIndex, std::uint32_t* pcbSignedDataMsg, std::uint8_t* pbSignedDataMsg);
[[nodiscard]] inline std::expected<TFnCryptSIPGetSignedDataMsg, LoadError> ResolveCryptSIPGetSignedDataMsg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSIPGetSignedDataMsg>(s_cache, ModuleName, "CryptSIPGetSignedDataMsg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSIPGetSignedDataMsg(void* pSubjectInfo, std::uint32_t* pdwEncodingType, std::uint32_t dwIndex, std::uint32_t* pcbSignedDataMsg, std::uint8_t* pbSignedDataMsg) noexcept
{
    const auto fn = ResolveCryptSIPGetSignedDataMsg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSubjectInfo, pdwEncodingType, dwIndex, pcbSignedDataMsg, pbSignedDataMsg);
}
/// @brief Dynamic wrapper for `CryptSIPLoad` (ord=1220 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCryptSIPLoad = std::int32_t(CBNT_WINAPI*)(const void* pgSubject, std::uint32_t dwFlags, void* pSipDispatch);
[[nodiscard]] inline std::expected<TFnCryptSIPLoad, LoadError> ResolveCryptSIPLoad() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSIPLoad>(s_cache, ModuleName, "CryptSIPLoad");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSIPLoad(const void* pgSubject, std::uint32_t dwFlags, void* pSipDispatch) noexcept
{
    const auto fn = ResolveCryptSIPLoad();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pgSubject, dwFlags, pSipDispatch);
}
/// @brief Dynamic wrapper for `CryptSIPPutSignedDataMsg` (ord=1221 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCryptSIPPutSignedDataMsg = std::int32_t(CBNT_WINAPI*)(void* pSubjectInfo, std::uint32_t dwEncodingType, std::uint32_t* pdwIndex, std::uint32_t cbSignedDataMsg, std::uint8_t* pbSignedDataMsg);
[[nodiscard]] inline std::expected<TFnCryptSIPPutSignedDataMsg, LoadError> ResolveCryptSIPPutSignedDataMsg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSIPPutSignedDataMsg>(s_cache, ModuleName, "CryptSIPPutSignedDataMsg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSIPPutSignedDataMsg(void* pSubjectInfo, std::uint32_t dwEncodingType, std::uint32_t* pdwIndex, std::uint32_t cbSignedDataMsg, std::uint8_t* pbSignedDataMsg) noexcept
{
    const auto fn = ResolveCryptSIPPutSignedDataMsg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSubjectInfo, dwEncodingType, pdwIndex, cbSignedDataMsg, pbSignedDataMsg);
}
/// @brief Dynamic wrapper for `CryptSIPRemoveProvider` (ord=1222 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCryptSIPRemoveProvider = std::int32_t(CBNT_WINAPI*)(void* pgProv);
[[nodiscard]] inline std::expected<TFnCryptSIPRemoveProvider, LoadError> ResolveCryptSIPRemoveProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSIPRemoveProvider>(s_cache, ModuleName, "CryptSIPRemoveProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSIPRemoveProvider(void* pgProv) noexcept
{
    const auto fn = ResolveCryptSIPRemoveProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pgProv);
}
/// @brief Dynamic wrapper for `CryptSIPRemoveSignedDataMsg` (ord=1223 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCryptSIPRemoveSignedDataMsg = std::int32_t(CBNT_WINAPI*)(void* pSubjectInfo, std::uint32_t dwIndex);
[[nodiscard]] inline std::expected<TFnCryptSIPRemoveSignedDataMsg, LoadError> ResolveCryptSIPRemoveSignedDataMsg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSIPRemoveSignedDataMsg>(s_cache, ModuleName, "CryptSIPRemoveSignedDataMsg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSIPRemoveSignedDataMsg(void* pSubjectInfo, std::uint32_t dwIndex) noexcept
{
    const auto fn = ResolveCryptSIPRemoveSignedDataMsg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSubjectInfo, dwIndex);
}
/// @brief Dynamic wrapper for `CryptSIPRetrieveSubjectGuid` (ord=1224 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCryptSIPRetrieveSubjectGuid = std::int32_t(CBNT_WINAPI*)(const wchar_t* fileName, HANDLE hFileIn, void* pgSubject);
[[nodiscard]] inline std::expected<TFnCryptSIPRetrieveSubjectGuid, LoadError> ResolveCryptSIPRetrieveSubjectGuid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSIPRetrieveSubjectGuid>(s_cache, ModuleName, "CryptSIPRetrieveSubjectGuid");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSIPRetrieveSubjectGuid(const wchar_t* fileName, HANDLE hFileIn, void* pgSubject) noexcept
{
    const auto fn = ResolveCryptSIPRetrieveSubjectGuid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, hFileIn, pgSubject);
}
/// @brief Dynamic wrapper for `CryptSIPRetrieveSubjectGuidForCatalogFile` (ord=1225 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCryptSIPRetrieveSubjectGuidForCatalogFile = std::int32_t(CBNT_WINAPI*)(const wchar_t* fileName, HANDLE hFileIn, void* pgSubject);
[[nodiscard]] inline std::expected<TFnCryptSIPRetrieveSubjectGuidForCatalogFile, LoadError> ResolveCryptSIPRetrieveSubjectGuidForCatalogFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSIPRetrieveSubjectGuidForCatalogFile>(s_cache, ModuleName, "CryptSIPRetrieveSubjectGuidForCatalogFile");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSIPRetrieveSubjectGuidForCatalogFile(const wchar_t* fileName, HANDLE hFileIn, void* pgSubject) noexcept
{
    const auto fn = ResolveCryptSIPRetrieveSubjectGuidForCatalogFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, hFileIn, pgSubject);
}
/// @brief Dynamic wrapper for `CryptSIPVerifyIndirectData` (ord=1226 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCryptSIPVerifyIndirectData = std::int32_t(CBNT_WINAPI*)(void* pSubjectInfo, void* pIndirectData);
[[nodiscard]] inline std::expected<TFnCryptSIPVerifyIndirectData, LoadError> ResolveCryptSIPVerifyIndirectData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSIPVerifyIndirectData>(s_cache, ModuleName, "CryptSIPVerifyIndirectData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSIPVerifyIndirectData(void* pSubjectInfo, void* pIndirectData) noexcept
{
    const auto fn = ResolveCryptSIPVerifyIndirectData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSubjectInfo, pIndirectData);
}
/// @brief Dynamic wrapper for `CryptSetAsyncParam` (ord=1227 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptSetAsyncParam = std::int32_t(CBNT_WINAPI*)(void* hAsync, char* pszParamOid, void* pvParam, void* pfnFree);
[[nodiscard]] inline std::expected<TFnCryptSetAsyncParam, LoadError> ResolveCryptSetAsyncParam() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSetAsyncParam>(s_cache, ModuleName, "CryptSetAsyncParam");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSetAsyncParam(void* hAsync, char* pszParamOid, void* pvParam, void* pfnFree) noexcept
{
    const auto fn = ResolveCryptSetAsyncParam();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAsync, pszParamOid, pvParam, pfnFree);
}
/// @brief Dynamic wrapper for `CryptSetKeyIdentifierProperty` (ord=1228 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCryptSetKeyIdentifierProperty = std::int32_t(CBNT_WINAPI*)(const void* pKeyIdentifier, std::uint32_t dwPropId, std::uint32_t dwFlags, const wchar_t* pwszComputerName, void* pvReserved, const void* pvData);
[[nodiscard]] inline std::expected<TFnCryptSetKeyIdentifierProperty, LoadError> ResolveCryptSetKeyIdentifierProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSetKeyIdentifierProperty>(s_cache, ModuleName, "CryptSetKeyIdentifierProperty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSetKeyIdentifierProperty(const void* pKeyIdentifier, std::uint32_t dwPropId, std::uint32_t dwFlags, const wchar_t* pwszComputerName, void* pvReserved, const void* pvData) noexcept
{
    const auto fn = ResolveCryptSetKeyIdentifierProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pKeyIdentifier, dwPropId, dwFlags, pwszComputerName, pvReserved, pvData);
}
/// @brief Dynamic wrapper for `CryptSetOIDFunctionValue` (ord=1229 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCryptSetOIDFunctionValue = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwEncodingType, const char* pszFuncName, const char* pszOID, const wchar_t* pwszValueName, std::uint32_t dwValueType, const std::uint8_t* pbValueData, std::uint32_t cbValueData);
[[nodiscard]] inline std::expected<TFnCryptSetOIDFunctionValue, LoadError> ResolveCryptSetOIDFunctionValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSetOIDFunctionValue>(s_cache, ModuleName, "CryptSetOIDFunctionValue");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSetOIDFunctionValue(std::uint32_t dwEncodingType, const char* pszFuncName, const char* pszOID, const wchar_t* pwszValueName, std::uint32_t dwValueType, const std::uint8_t* pbValueData, std::uint32_t cbValueData) noexcept
{
    const auto fn = ResolveCryptSetOIDFunctionValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwEncodingType, pszFuncName, pszOID, pwszValueName, dwValueType, pbValueData, cbValueData);
}
/// @brief Dynamic wrapper for `CryptSignAndEncodeCertificate` (ord=1230 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnCryptSignAndEncodeCertificate = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hCryptProvOrNCryptKey, std::uint32_t dwKeySpec, std::uint32_t dwCertEncodingType, const char* structType, const void* pvStructInfo, const void* pSignatureAlgorithm, const void* pvHashAuxInfo, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded);
[[nodiscard]] inline std::expected<TFnCryptSignAndEncodeCertificate, LoadError> ResolveCryptSignAndEncodeCertificate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSignAndEncodeCertificate>(s_cache, ModuleName, "CryptSignAndEncodeCertificate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSignAndEncodeCertificate(std::uintptr_t hCryptProvOrNCryptKey, std::uint32_t dwKeySpec, std::uint32_t dwCertEncodingType, const char* structType, const void* pvStructInfo, const void* pSignatureAlgorithm, const void* pvHashAuxInfo, std::uint8_t* pbEncoded, std::uint32_t* pcbEncoded) noexcept
{
    const auto fn = ResolveCryptSignAndEncodeCertificate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProvOrNCryptKey, dwKeySpec, dwCertEncodingType, structType, pvStructInfo, pSignatureAlgorithm, pvHashAuxInfo, pbEncoded, pcbEncoded);
}
/// @brief Exact-width types verified against SysWOW64 ret 32 & Build 26340 decomp (Rule-0). (ord=1231 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=32B)
using TFnCryptSignAndEncryptMessage = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, const void* inputBuffer2, std::uint32_t flags, void* context, const std::uint8_t* inputData, std::uint32_t flags2, std::uint8_t* outputData, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnCryptSignAndEncryptMessage, LoadError> ResolveCryptSignAndEncryptMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSignAndEncryptMessage>(s_cache, ModuleName, "CryptSignAndEncryptMessage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSignAndEncryptMessage(const void* inputBuffer, const void* inputBuffer2, std::uint32_t flags, void* context, const std::uint8_t* inputData, std::uint32_t flags2, std::uint8_t* outputData, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveCryptSignAndEncryptMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBuffer2, flags, context, inputData, flags2, outputData, outValue);
}
/// @brief Dynamic wrapper for `CryptSignCertificate` (ord=1232 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnCryptSignCertificate = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hCryptProvOrNCryptKey, std::uint32_t dwKeySpec, std::uint32_t dwCertEncodingType, const std::uint8_t* pbEncodedToBeSigned, std::uint32_t cbEncodedToBeSigned, const void* pSignatureAlgorithm, const void* pvHashAuxInfo, std::uint8_t* pbSignature, std::uint32_t* pcbSignature);
[[nodiscard]] inline std::expected<TFnCryptSignCertificate, LoadError> ResolveCryptSignCertificate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSignCertificate>(s_cache, ModuleName, "CryptSignCertificate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSignCertificate(std::uintptr_t hCryptProvOrNCryptKey, std::uint32_t dwKeySpec, std::uint32_t dwCertEncodingType, const std::uint8_t* pbEncodedToBeSigned, std::uint32_t cbEncodedToBeSigned, const void* pSignatureAlgorithm, const void* pvHashAuxInfo, std::uint8_t* pbSignature, std::uint32_t* pcbSignature) noexcept
{
    const auto fn = ResolveCryptSignCertificate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProvOrNCryptKey, dwKeySpec, dwCertEncodingType, pbEncodedToBeSigned, cbEncodedToBeSigned, pSignatureAlgorithm, pvHashAuxInfo, pbSignature, pcbSignature);
}
/// @brief Dynamic wrapper for `CryptSignMessage` (ord=1233 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptSignMessage = std::int32_t(CBNT_WINAPI*)(const void* pSignPara, std::int32_t fDetachedSignature, std::uint32_t cToBeSigned, const void* rgpbToBeSigned, void* rgcbToBeSigned, std::uint8_t* pbSignedBlob, std::uint32_t* pcbSignedBlob);
[[nodiscard]] inline std::expected<TFnCryptSignMessage, LoadError> ResolveCryptSignMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSignMessage>(s_cache, ModuleName, "CryptSignMessage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSignMessage(const void* pSignPara, std::int32_t fDetachedSignature, std::uint32_t cToBeSigned, const void* rgpbToBeSigned, void* rgcbToBeSigned, std::uint8_t* pbSignedBlob, std::uint32_t* pcbSignedBlob) noexcept
{
    const auto fn = ResolveCryptSignMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSignPara, fDetachedSignature, cToBeSigned, rgpbToBeSigned, rgcbToBeSigned, pbSignedBlob, pcbSignedBlob);
}
/// @brief Dynamic wrapper for `CryptSignMessageWithKey` (ord=1234 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCryptSignMessageWithKey = std::int32_t(CBNT_WINAPI*)(const void* pSignPara, const std::uint8_t* pbToBeSigned, std::uint32_t cbToBeSigned, std::uint8_t* pbSignedBlob, std::uint32_t* pcbSignedBlob);
[[nodiscard]] inline std::expected<TFnCryptSignMessageWithKey, LoadError> ResolveCryptSignMessageWithKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSignMessageWithKey>(s_cache, ModuleName, "CryptSignMessageWithKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSignMessageWithKey(const void* pSignPara, const std::uint8_t* pbToBeSigned, std::uint32_t cbToBeSigned, std::uint8_t* pbSignedBlob, std::uint32_t* pcbSignedBlob) noexcept
{
    const auto fn = ResolveCryptSignMessageWithKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSignPara, pbToBeSigned, cbToBeSigned, pbSignedBlob, pcbSignedBlob);
}
/// @brief Dynamic wrapper for `CryptStringToBinaryA` (ord=1235 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptStringToBinaryA = std::int32_t(CBNT_WINAPI*)(const char* pszString, std::uint32_t cchString, std::uint32_t dwFlags, std::uint8_t* pbBinary, std::uint32_t* pcbBinary, std::uint32_t* pdwSkip, std::uint32_t* pdwFlags);
[[nodiscard]] inline std::expected<TFnCryptStringToBinaryA, LoadError> ResolveCryptStringToBinaryA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptStringToBinaryA>(s_cache, ModuleName, "CryptStringToBinaryA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptStringToBinaryA(const char* pszString, std::uint32_t cchString, std::uint32_t dwFlags, std::uint8_t* pbBinary, std::uint32_t* pcbBinary, std::uint32_t* pdwSkip, std::uint32_t* pdwFlags) noexcept
{
    const auto fn = ResolveCryptStringToBinaryA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszString, cchString, dwFlags, pbBinary, pcbBinary, pdwSkip, pdwFlags);
}
/// @brief Dynamic wrapper for `CryptStringToBinaryW` (ord=1236 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptStringToBinaryW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszString, std::uint32_t cchString, std::uint32_t dwFlags, std::uint8_t* pbBinary, std::uint32_t* pcbBinary, std::uint32_t* pdwSkip, std::uint32_t* pdwFlags);
[[nodiscard]] inline std::expected<TFnCryptStringToBinaryW, LoadError> ResolveCryptStringToBinaryW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptStringToBinaryW>(s_cache, ModuleName, "CryptStringToBinaryW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptStringToBinaryW(const wchar_t* pszString, std::uint32_t cchString, std::uint32_t dwFlags, std::uint8_t* pbBinary, std::uint32_t* pcbBinary, std::uint32_t* pdwSkip, std::uint32_t* pdwFlags) noexcept
{
    const auto fn = ResolveCryptStringToBinaryW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszString, cchString, dwFlags, pbBinary, pcbBinary, pdwSkip, pdwFlags);
}
/// @brief Dynamic wrapper for `CryptUninstallDefaultContext` (ord=1237 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCryptUninstallDefaultContext = std::int32_t(CBNT_WINAPI*)(void* hDefaultContext, std::uint32_t dwFlags, void* pvReserved);
[[nodiscard]] inline std::expected<TFnCryptUninstallDefaultContext, LoadError> ResolveCryptUninstallDefaultContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptUninstallDefaultContext>(s_cache, ModuleName, "CryptUninstallDefaultContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptUninstallDefaultContext(void* hDefaultContext, std::uint32_t dwFlags, void* pvReserved) noexcept
{
    const auto fn = ResolveCryptUninstallDefaultContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDefaultContext, dwFlags, pvReserved);
}
/// @brief Dynamic wrapper for `CryptUnprotectData` (ord=1238 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptUnprotectData = std::int32_t(CBNT_WINAPI*)(void* pDataIn, void* ppszDataDescr, void* pOptionalEntropy, void* pvReserved, void* pPromptStruct, std::uint32_t dwFlags, void* pDataOut);
[[nodiscard]] inline std::expected<TFnCryptUnprotectData, LoadError> ResolveCryptUnprotectData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptUnprotectData>(s_cache, ModuleName, "CryptUnprotectData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptUnprotectData(void* pDataIn, void* ppszDataDescr, void* pOptionalEntropy, void* pvReserved, void* pPromptStruct, std::uint32_t dwFlags, void* pDataOut) noexcept
{
    const auto fn = ResolveCryptUnprotectData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDataIn, ppszDataDescr, pOptionalEntropy, pvReserved, pPromptStruct, dwFlags, pDataOut);
}
/// @brief Dynamic wrapper for `CryptUnprotectMemory` (ord=1239 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=DPAPI.CryptUnprotectMemory).
using TFnCryptUnprotectMemory = std::int32_t(CBNT_WINAPI*)(void* pDataIn, std::uint32_t cbDataIn, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptUnprotectMemory, LoadError> ResolveCryptUnprotectMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptUnprotectMemory>(s_cache, ModuleName, "CryptUnprotectMemory");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptUnprotectMemory(void* pDataIn, std::uint32_t cbDataIn, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptUnprotectMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDataIn, cbDataIn, dwFlags);
}
/// @brief Dynamic wrapper for `CryptUnregisterDefaultOIDFunction` (ord=1240 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCryptUnregisterDefaultOIDFunction = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwEncodingType, const char* pszFuncName, const wchar_t* pwszDll);
[[nodiscard]] inline std::expected<TFnCryptUnregisterDefaultOIDFunction, LoadError> ResolveCryptUnregisterDefaultOIDFunction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptUnregisterDefaultOIDFunction>(s_cache, ModuleName, "CryptUnregisterDefaultOIDFunction");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptUnregisterDefaultOIDFunction(std::uint32_t dwEncodingType, const char* pszFuncName, const wchar_t* pwszDll) noexcept
{
    const auto fn = ResolveCryptUnregisterDefaultOIDFunction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwEncodingType, pszFuncName, pwszDll);
}
/// @brief Dynamic wrapper for `CryptUnregisterOIDFunction` (ord=1241 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCryptUnregisterOIDFunction = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwEncodingType, const char* pszFuncName, const char* pszOID);
[[nodiscard]] inline std::expected<TFnCryptUnregisterOIDFunction, LoadError> ResolveCryptUnregisterOIDFunction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptUnregisterOIDFunction>(s_cache, ModuleName, "CryptUnregisterOIDFunction");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptUnregisterOIDFunction(std::uint32_t dwEncodingType, const char* pszFuncName, const char* pszOID) noexcept
{
    const auto fn = ResolveCryptUnregisterOIDFunction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwEncodingType, pszFuncName, pszOID);
}
/// @brief Dynamic wrapper for `CryptUnregisterOIDInfo` (ord=1242 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCryptUnregisterOIDInfo = std::int32_t(CBNT_WINAPI*)(const void* pInfo);
[[nodiscard]] inline std::expected<TFnCryptUnregisterOIDInfo, LoadError> ResolveCryptUnregisterOIDInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptUnregisterOIDInfo>(s_cache, ModuleName, "CryptUnregisterOIDInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptUnregisterOIDInfo(const void* pInfo) noexcept
{
    const auto fn = ResolveCryptUnregisterOIDInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pInfo);
}
/// @brief Dynamic wrapper for `CryptUpdateProtectedState` (ord=1243 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B | fwd=DPAPI.CryptUpdateProtectedState).
using TFnCryptUpdateProtectedState = std::int32_t(CBNT_WINAPI*)(void* pOldSid, const wchar_t* pwszOldPassword, std::uint32_t dwFlags, std::uint32_t* pdwSuccessCount, std::uint32_t* pdwFailureCount);
[[nodiscard]] inline std::expected<TFnCryptUpdateProtectedState, LoadError> ResolveCryptUpdateProtectedState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptUpdateProtectedState>(s_cache, ModuleName, "CryptUpdateProtectedState");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptUpdateProtectedState(void* pOldSid, const wchar_t* pwszOldPassword, std::uint32_t dwFlags, std::uint32_t* pdwSuccessCount, std::uint32_t* pdwFailureCount) noexcept
{
    const auto fn = ResolveCryptUpdateProtectedState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pOldSid, pwszOldPassword, dwFlags, pdwSuccessCount, pdwFailureCount);
}
/// @brief Dynamic wrapper for `CryptVerifyCertificateSignature` (ord=1244 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCryptVerifyCertificateSignature = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hCryptProv, std::uint32_t dwCertEncodingType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, const void* pPublicKey);
[[nodiscard]] inline std::expected<TFnCryptVerifyCertificateSignature, LoadError> ResolveCryptVerifyCertificateSignature() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptVerifyCertificateSignature>(s_cache, ModuleName, "CryptVerifyCertificateSignature");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptVerifyCertificateSignature(std::uintptr_t hCryptProv, std::uint32_t dwCertEncodingType, const std::uint8_t* pbEncoded, std::uint32_t cbEncoded, const void* pPublicKey) noexcept
{
    const auto fn = ResolveCryptVerifyCertificateSignature();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProv, dwCertEncodingType, pbEncoded, cbEncoded, pPublicKey);
}
/// @brief Dynamic wrapper for `CryptVerifyCertificateSignatureEx` (ord=1245 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnCryptVerifyCertificateSignatureEx = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hCryptProv, std::uint32_t dwCertEncodingType, std::uint32_t dwSubjectType, void* pvSubject, std::uint32_t dwIssuerType, void* pvIssuer, std::uint32_t dwFlags, void* pvExtra);
[[nodiscard]] inline std::expected<TFnCryptVerifyCertificateSignatureEx, LoadError> ResolveCryptVerifyCertificateSignatureEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptVerifyCertificateSignatureEx>(s_cache, ModuleName, "CryptVerifyCertificateSignatureEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptVerifyCertificateSignatureEx(std::uintptr_t hCryptProv, std::uint32_t dwCertEncodingType, std::uint32_t dwSubjectType, void* pvSubject, std::uint32_t dwIssuerType, void* pvIssuer, std::uint32_t dwFlags, void* pvExtra) noexcept
{
    const auto fn = ResolveCryptVerifyCertificateSignatureEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCryptProv, dwCertEncodingType, dwSubjectType, pvSubject, dwIssuerType, pvIssuer, dwFlags, pvExtra);
}
/// @brief Dynamic wrapper for `CryptVerifyDetachedMessageHash` (ord=1246 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnCryptVerifyDetachedMessageHash = std::int32_t(CBNT_WINAPI*)(const void* pHashPara, std::uint8_t* pbDetachedHashBlob, std::uint32_t cbDetachedHashBlob, std::uint32_t cToBeHashed, const void* rgpbToBeHashed, void* rgcbToBeHashed, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash);
[[nodiscard]] inline std::expected<TFnCryptVerifyDetachedMessageHash, LoadError> ResolveCryptVerifyDetachedMessageHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptVerifyDetachedMessageHash>(s_cache, ModuleName, "CryptVerifyDetachedMessageHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptVerifyDetachedMessageHash(const void* pHashPara, std::uint8_t* pbDetachedHashBlob, std::uint32_t cbDetachedHashBlob, std::uint32_t cToBeHashed, const void* rgpbToBeHashed, void* rgcbToBeHashed, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash) noexcept
{
    const auto fn = ResolveCryptVerifyDetachedMessageHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pHashPara, pbDetachedHashBlob, cbDetachedHashBlob, cToBeHashed, rgpbToBeHashed, rgcbToBeHashed, pbComputedHash, pcbComputedHash);
}
/// @brief Dynamic wrapper for `CryptVerifyDetachedMessageSignature` (ord=1247 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnCryptVerifyDetachedMessageSignature = std::int32_t(CBNT_WINAPI*)(const void* pVerifyPara, std::uint32_t dwSignerIndex, const std::uint8_t* pbDetachedSignBlob, std::uint32_t cbDetachedSignBlob, std::uint32_t cToBeSigned, void** rgpbToBeSigned, std::uint32_t* rgcbToBeSigned, void* ppSignerCert);
[[nodiscard]] inline std::expected<TFnCryptVerifyDetachedMessageSignature, LoadError> ResolveCryptVerifyDetachedMessageSignature() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptVerifyDetachedMessageSignature>(s_cache, ModuleName, "CryptVerifyDetachedMessageSignature");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptVerifyDetachedMessageSignature(const void* pVerifyPara, std::uint32_t dwSignerIndex, const std::uint8_t* pbDetachedSignBlob, std::uint32_t cbDetachedSignBlob, std::uint32_t cToBeSigned, void** rgpbToBeSigned, std::uint32_t* rgcbToBeSigned, void* ppSignerCert) noexcept
{
    const auto fn = ResolveCryptVerifyDetachedMessageSignature();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pVerifyPara, dwSignerIndex, pbDetachedSignBlob, cbDetachedSignBlob, cToBeSigned, rgpbToBeSigned, rgcbToBeSigned, ppSignerCert);
}
/// @brief Dynamic wrapper for `CryptVerifyMessageHash` (ord=1248 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCryptVerifyMessageHash = std::int32_t(CBNT_WINAPI*)(const void* pHashPara, std::uint8_t* pbHashedBlob, std::uint32_t cbHashedBlob, std::uint8_t* pbToBeHashed, std::uint32_t* pcbToBeHashed, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash);
[[nodiscard]] inline std::expected<TFnCryptVerifyMessageHash, LoadError> ResolveCryptVerifyMessageHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptVerifyMessageHash>(s_cache, ModuleName, "CryptVerifyMessageHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptVerifyMessageHash(const void* pHashPara, std::uint8_t* pbHashedBlob, std::uint32_t cbHashedBlob, std::uint8_t* pbToBeHashed, std::uint32_t* pcbToBeHashed, std::uint8_t* pbComputedHash, std::uint32_t* pcbComputedHash) noexcept
{
    const auto fn = ResolveCryptVerifyMessageHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pHashPara, pbHashedBlob, cbHashedBlob, pbToBeHashed, pcbToBeHashed, pbComputedHash, pcbComputedHash);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=1249 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnCryptVerifyMessageSignature = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, std::uint32_t flags, const std::uint8_t* inputData, std::uint32_t flags2, std::uint8_t* outputData, std::uint32_t* outValue, void* context);
[[nodiscard]] inline std::expected<TFnCryptVerifyMessageSignature, LoadError> ResolveCryptVerifyMessageSignature() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptVerifyMessageSignature>(s_cache, ModuleName, "CryptVerifyMessageSignature");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptVerifyMessageSignature(const void* inputBuffer, std::uint32_t flags, const std::uint8_t* inputData, std::uint32_t flags2, std::uint8_t* outputData, std::uint32_t* outValue, void* context) noexcept
{
    const auto fn = ResolveCryptVerifyMessageSignature();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, flags, inputData, flags2, outputData, outValue, context);
}
/// @brief Dynamic wrapper for `CryptVerifyMessageSignatureWithKey` (ord=1250 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCryptVerifyMessageSignatureWithKey = std::int32_t(CBNT_WINAPI*)(const void* pVerifyPara, const void* pPublicKeyInfo, const std::uint8_t* pbSignedBlob, std::uint32_t cbSignedBlob, std::uint8_t* pbDecoded, std::uint32_t* pcbDecoded);
[[nodiscard]] inline std::expected<TFnCryptVerifyMessageSignatureWithKey, LoadError> ResolveCryptVerifyMessageSignatureWithKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptVerifyMessageSignatureWithKey>(s_cache, ModuleName, "CryptVerifyMessageSignatureWithKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptVerifyMessageSignatureWithKey(const void* pVerifyPara, const void* pPublicKeyInfo, const std::uint8_t* pbSignedBlob, std::uint32_t cbSignedBlob, std::uint8_t* pbDecoded, std::uint32_t* pcbDecoded) noexcept
{
    const auto fn = ResolveCryptVerifyMessageSignatureWithKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pVerifyPara, pPublicKeyInfo, pbSignedBlob, cbSignedBlob, pbDecoded, pcbDecoded);
}
/// @brief Dynamic wrapper for `CryptVerifyTimeStampSignature` (ord=1251 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnCryptVerifyTimeStampSignature = std::int32_t(CBNT_WINAPI*)(const std::uint8_t* pbTSContentInfo, std::uint32_t cbTSContentInfo, const std::uint8_t* pbData, std::uint32_t cbData, void* hAdditionalStore, void* ppTsContext, void* ppTsSigner, void* phStore);
[[nodiscard]] inline std::expected<TFnCryptVerifyTimeStampSignature, LoadError> ResolveCryptVerifyTimeStampSignature() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptVerifyTimeStampSignature>(s_cache, ModuleName, "CryptVerifyTimeStampSignature");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptVerifyTimeStampSignature(const std::uint8_t* pbTSContentInfo, std::uint32_t cbTSContentInfo, const std::uint8_t* pbData, std::uint32_t cbData, void* hAdditionalStore, void* ppTsContext, void* ppTsSigner, void* phStore) noexcept
{
    const auto fn = ResolveCryptVerifyTimeStampSignature();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pbTSContentInfo, cbTSContentInfo, pbData, cbData, hAdditionalStore, ppTsContext, ppTsSigner, phStore);
}
/// @brief Dynamic wrapper for `I_CertChainEngineIsDisallowedCertificate` (ord=1252 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B).
using TFnI_CertChainEngineIsDisallowedCertificate = std::uintptr_t(CBNT_WINAPI*)(void* context, const void* pCertContext);
[[nodiscard]] inline std::expected<TFnI_CertChainEngineIsDisallowedCertificate, LoadError> ResolveI_CertChainEngineIsDisallowedCertificate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CertChainEngineIsDisallowedCertificate>(s_cache, ModuleName, "I_CertChainEngineIsDisallowedCertificate");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_CertChainEngineIsDisallowedCertificate(void* context, const void* pCertContext) noexcept
{
    const auto fn = ResolveI_CertChainEngineIsDisallowedCertificate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, pCertContext);
}
/// @brief Dynamic wrapper for `I_CertDiagControl` (ord=1253 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnI_CertDiagControl = void(CBNT_WINAPI*)(std::uint32_t flags, void* context, std::int64_t* outInt64);
[[nodiscard]] inline std::expected<TFnI_CertDiagControl, LoadError> ResolveI_CertDiagControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CertDiagControl>(s_cache, ModuleName, "I_CertDiagControl");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_CertDiagControl(std::uint32_t flags, void* context, std::int64_t* outInt64) noexcept
{
    const auto fn = ResolveI_CertDiagControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags, context, outInt64);
    return {};
}
/// @brief Dynamic wrapper for `I_CertFinishSslHandshake` (ord=1254 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnI_CertFinishSslHandshake = std::uintptr_t(CBNT_WINAPI*)(const void* inputBuffer, std::uint32_t flags, std::uint32_t flags2, std::int32_t value);
[[nodiscard]] inline std::expected<TFnI_CertFinishSslHandshake, LoadError> ResolveI_CertFinishSslHandshake() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CertFinishSslHandshake>(s_cache, ModuleName, "I_CertFinishSslHandshake");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_CertFinishSslHandshake(const void* inputBuffer, std::uint32_t flags, std::uint32_t flags2, std::int32_t value) noexcept
{
    const auto fn = ResolveI_CertFinishSslHandshake();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, flags, flags2, value);
}
/// @brief Dynamic wrapper for `I_CertProcessSslHandshake` (ord=1255 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnI_CertProcessSslHandshake = std::uintptr_t(CBNT_WINAPI*)(std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint8_t* outputBytes, std::uint32_t flags, void* context, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnI_CertProcessSslHandshake, LoadError> ResolveI_CertProcessSslHandshake() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CertProcessSslHandshake>(s_cache, ModuleName, "I_CertProcessSslHandshake");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_CertProcessSslHandshake(std::uint8_t* pbEncoded, std::uint32_t cbEncoded, std::uint8_t* outputBytes, std::uint32_t flags, void* context, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveI_CertProcessSslHandshake();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pbEncoded, cbEncoded, outputBytes, flags, context, contextValue);
}
/// @brief Dynamic wrapper for `I_CertProtectFunction` (ord=1256 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnI_CertProtectFunction = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint32_t flags2, const wchar_t* wideText, HLOCAL pvData, std::int32_t pcbData, void* context, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnI_CertProtectFunction, LoadError> ResolveI_CertProtectFunction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CertProtectFunction>(s_cache, ModuleName, "I_CertProtectFunction");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_CertProtectFunction(std::uint32_t flags, std::uint32_t flags2, const wchar_t* wideText, HLOCAL pvData, std::int32_t pcbData, void* context, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveI_CertProtectFunction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, flags2, wideText, pvData, pcbData, context, outValue);
}
/// @brief Verified against SysWOW64 `_I_CertSrvProtectFunction@40` (10x4B = 40B). (ord=1257 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=40B)
using TFnI_CertSrvProtectFunction = std::uint32_t(CBNT_WINAPI*)(void* bindingHandle, std::uint32_t funcId, std::uint32_t flags, const wchar_t* inString, const std::uint8_t* inData, std::size_t inBytes, std::uint8_t** outData, std::uint32_t* outBytes, void* allocCallback, void* freeCallback);
[[nodiscard]] inline std::expected<TFnI_CertSrvProtectFunction, LoadError> ResolveI_CertSrvProtectFunction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CertSrvProtectFunction>(s_cache, ModuleName, "I_CertSrvProtectFunction");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_CertSrvProtectFunction(void* bindingHandle, std::uint32_t funcId, std::uint32_t flags, const wchar_t* inString, const std::uint8_t* inData, std::size_t inBytes, std::uint8_t** outData, std::uint32_t* outBytes, void* allocCallback, void* freeCallback) noexcept
{
    const auto fn = ResolveI_CertSrvProtectFunction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bindingHandle, funcId, flags, inString, inData, inBytes, outData, outBytes, allocCallback, freeCallback);
}
/// @brief Dynamic wrapper for `I_CertSyncStore` (ord=1258 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_CertSyncStore = std::int32_t(CBNT_WINAPI*)(void* context, void* hCertStore);
[[nodiscard]] inline std::expected<TFnI_CertSyncStore, LoadError> ResolveI_CertSyncStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CertSyncStore>(s_cache, ModuleName, "I_CertSyncStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_CertSyncStore(void* context, void* hCertStore) noexcept
{
    const auto fn = ResolveI_CertSyncStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, hCertStore);
}
/// @brief Verified against SysWOW64 `ret 0x10` (4x4B = 16B). (ord=1259 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnI_CertUpdateStore = std::int32_t(CBNT_WINAPI*)(void* destStore, void* sourceStore, std::uint32_t flags, void* reserved);
[[nodiscard]] inline std::expected<TFnI_CertUpdateStore, LoadError> ResolveI_CertUpdateStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CertUpdateStore>(s_cache, ModuleName, "I_CertUpdateStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_CertUpdateStore(void* destStore, void* sourceStore, std::uint32_t flags, void* reserved) noexcept
{
    const auto fn = ResolveI_CertUpdateStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destStore, sourceStore, flags, reserved);
}
/// @brief Dynamic wrapper for `I_CertWnfEnableFlushCache` (ord=1260 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnI_CertWnfEnableFlushCache = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_CertWnfEnableFlushCache, LoadError> ResolveI_CertWnfEnableFlushCache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CertWnfEnableFlushCache>(s_cache, ModuleName, "I_CertWnfEnableFlushCache");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_CertWnfEnableFlushCache() noexcept
{
    const auto fn = ResolveI_CertWnfEnableFlushCache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `I_CryptAddRefLruEntry` (ord=1261 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnI_CryptAddRefLruEntry = void(CBNT_WINAPI*)(std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnI_CryptAddRefLruEntry, LoadError> ResolveI_CryptAddRefLruEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptAddRefLruEntry>(s_cache, ModuleName, "I_CryptAddRefLruEntry");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_CryptAddRefLruEntry(std::int32_t* outInt) noexcept
{
    const auto fn = ResolveI_CryptAddRefLruEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outInt);
    return {};
}
/// @brief Dynamic wrapper for `I_CryptAddSmartCardCertToStore` (ord=1262 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnI_CryptAddSmartCardCertToStore = std::int32_t(CBNT_WINAPI*)(void* hCertStore, std::uintptr_t contextValue, std::uintptr_t contextValue2, const void* pvData, void* context);
[[nodiscard]] inline std::expected<TFnI_CryptAddSmartCardCertToStore, LoadError> ResolveI_CryptAddSmartCardCertToStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptAddSmartCardCertToStore>(s_cache, ModuleName, "I_CryptAddSmartCardCertToStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_CryptAddSmartCardCertToStore(void* hCertStore, std::uintptr_t contextValue, std::uintptr_t contextValue2, const void* pvData, void* context) noexcept
{
    const auto fn = ResolveI_CryptAddSmartCardCertToStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, contextValue, contextValue2, pvData, context);
}
/// @brief Dynamic wrapper for `I_CryptAllocTls` (ord=1263 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnI_CryptAllocTls = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_CryptAllocTls, LoadError> ResolveI_CryptAllocTls() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptAllocTls>(s_cache, ModuleName, "I_CryptAllocTls");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_CryptAllocTls() noexcept
{
    const auto fn = ResolveI_CryptAllocTls();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `I_CryptAllocTlsEx` (ord=1264 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnI_CryptAllocTlsEx = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnI_CryptAllocTlsEx, LoadError> ResolveI_CryptAllocTlsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptAllocTlsEx>(s_cache, ModuleName, "I_CryptAllocTlsEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_CryptAllocTlsEx(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveI_CryptAllocTlsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `I_CryptCreateLruCache` (ord=1265 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_CryptCreateLruCache = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, void* context);
[[nodiscard]] inline std::expected<TFnI_CryptCreateLruCache, LoadError> ResolveI_CryptCreateLruCache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptCreateLruCache>(s_cache, ModuleName, "I_CryptCreateLruCache");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_CryptCreateLruCache(std::uintptr_t contextValue, void* context) noexcept
{
    const auto fn = ResolveI_CryptCreateLruCache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, context);
}
/// @brief Dynamic wrapper for `I_CryptCreateLruEntry` (ord=1266 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnI_CryptCreateLruEntry = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, void** pv, void* context, void* context2);
[[nodiscard]] inline std::expected<TFnI_CryptCreateLruEntry, LoadError> ResolveI_CryptCreateLruEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptCreateLruEntry>(s_cache, ModuleName, "I_CryptCreateLruEntry");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_CryptCreateLruEntry(std::uintptr_t contextValue, void** pv, void* context, void* context2) noexcept
{
    const auto fn = ResolveI_CryptCreateLruEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, pv, context, context2);
}
/// @brief Dynamic wrapper for `I_CryptDetachTls` (ord=1267 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnI_CryptDetachTls = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnI_CryptDetachTls, LoadError> ResolveI_CryptDetachTls() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptDetachTls>(s_cache, ModuleName, "I_CryptDetachTls");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_CryptDetachTls(std::int32_t value) noexcept
{
    const auto fn = ResolveI_CryptDetachTls();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Dynamic wrapper for `I_CryptDisableLruOfEntries` (ord=1268 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnI_CryptDisableLruOfEntries = void(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnI_CryptDisableLruOfEntries, LoadError> ResolveI_CryptDisableLruOfEntries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptDisableLruOfEntries>(s_cache, ModuleName, "I_CryptDisableLruOfEntries");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_CryptDisableLruOfEntries(void* context) noexcept
{
    const auto fn = ResolveI_CryptDisableLruOfEntries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief Dynamic wrapper for `I_CryptEnableLruOfEntries` (ord=1269 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_CryptEnableLruOfEntries = void(CBNT_WINAPI*)(void* context, void* context2);
[[nodiscard]] inline std::expected<TFnI_CryptEnableLruOfEntries, LoadError> ResolveI_CryptEnableLruOfEntries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptEnableLruOfEntries>(s_cache, ModuleName, "I_CryptEnableLruOfEntries");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_CryptEnableLruOfEntries(void* context, void* context2) noexcept
{
    const auto fn = ResolveI_CryptEnableLruOfEntries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, context2);
    return {};
}
/// @brief Dynamic wrapper for `I_CryptEnumMatchingLruEntries` (ord=1270 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnI_CryptEnumMatchingLruEntries = void*(CBNT_WINAPI*)(void** entry);
[[nodiscard]] inline std::expected<TFnI_CryptEnumMatchingLruEntries, LoadError> ResolveI_CryptEnumMatchingLruEntries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptEnumMatchingLruEntries>(s_cache, ModuleName, "I_CryptEnumMatchingLruEntries");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeI_CryptEnumMatchingLruEntries(void** entry) noexcept
{
    const auto fn = ResolveI_CryptEnumMatchingLruEntries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(entry);
}
/// @brief Dynamic wrapper for `I_CryptFindLruEntry` (ord=1271 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_CryptFindLruEntry = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, void** outPointer);
[[nodiscard]] inline std::expected<TFnI_CryptFindLruEntry, LoadError> ResolveI_CryptFindLruEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptFindLruEntry>(s_cache, ModuleName, "I_CryptFindLruEntry");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_CryptFindLruEntry(std::uintptr_t contextValue, void** outPointer) noexcept
{
    const auto fn = ResolveI_CryptFindLruEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outPointer);
}
/// @brief Dynamic wrapper for `I_CryptFindLruEntryData` (ord=1272 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnI_CryptFindLruEntryData = void*(CBNT_WINAPI*)(void* context, void* context2, void** outPointer);
[[nodiscard]] inline std::expected<TFnI_CryptFindLruEntryData, LoadError> ResolveI_CryptFindLruEntryData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptFindLruEntryData>(s_cache, ModuleName, "I_CryptFindLruEntryData");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeI_CryptFindLruEntryData(void* context, void* context2, void** outPointer) noexcept
{
    const auto fn = ResolveI_CryptFindLruEntryData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, outPointer);
}
/// @brief Dynamic wrapper for `I_CryptFindSmartCardCertInStore` (ord=1273 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B).
using TFnI_CryptFindSmartCardCertInStore = const void*(CBNT_WINAPI*)(void* hCertStore, const void* pPrevCertContext, std::uintptr_t contextValue, void* context);
[[nodiscard]] inline std::expected<TFnI_CryptFindSmartCardCertInStore, LoadError> ResolveI_CryptFindSmartCardCertInStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptFindSmartCardCertInStore>(s_cache, ModuleName, "I_CryptFindSmartCardCertInStore");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeI_CryptFindSmartCardCertInStore(void* hCertStore, const void* pPrevCertContext, std::uintptr_t contextValue, void* context) noexcept
{
    const auto fn = ResolveI_CryptFindSmartCardCertInStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hCertStore, pPrevCertContext, contextValue, context);
}
/// @brief Dynamic wrapper for `I_CryptFlushLruCache` (ord=1274 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnI_CryptFlushLruCache = void(CBNT_WINAPI*)(std::uintptr_t contextValue, char ch, void* context);
[[nodiscard]] inline std::expected<TFnI_CryptFlushLruCache, LoadError> ResolveI_CryptFlushLruCache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptFlushLruCache>(s_cache, ModuleName, "I_CryptFlushLruCache");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_CryptFlushLruCache(std::uintptr_t contextValue, char ch, void* context) noexcept
{
    const auto fn = ResolveI_CryptFlushLruCache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contextValue, ch, context);
    return {};
}
/// @brief Dynamic wrapper for `I_CryptFreeLruCache` (ord=1275 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnI_CryptFreeLruCache = void*(CBNT_WINAPI*)(void* hMem, std::int32_t value, void* context);
[[nodiscard]] inline std::expected<TFnI_CryptFreeLruCache, LoadError> ResolveI_CryptFreeLruCache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptFreeLruCache>(s_cache, ModuleName, "I_CryptFreeLruCache");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeI_CryptFreeLruCache(void* hMem, std::int32_t value, void* context) noexcept
{
    const auto fn = ResolveI_CryptFreeLruCache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMem, value, context);
}
/// @brief Dynamic wrapper for `I_CryptFreeTls` (ord=1276 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_CryptFreeTls = std::int32_t(CBNT_WINAPI*)(std::uint32_t hAsn1Module, void* context);
[[nodiscard]] inline std::expected<TFnI_CryptFreeTls, LoadError> ResolveI_CryptFreeTls() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptFreeTls>(s_cache, ModuleName, "I_CryptFreeTls");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_CryptFreeTls(std::uint32_t hAsn1Module, void* context) noexcept
{
    const auto fn = ResolveI_CryptFreeTls();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAsn1Module, context);
}
/// @brief Dynamic wrapper for `I_CryptGetAsn1Decoder` (ord=1277 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_CryptGetAsn1Decoder = void*(CBNT_WINAPI*)(std::uint32_t hAsn1Module);
[[nodiscard]] inline std::expected<TFnI_CryptGetAsn1Decoder, LoadError> ResolveI_CryptGetAsn1Decoder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptGetAsn1Decoder>(s_cache, ModuleName, "I_CryptGetAsn1Decoder");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeI_CryptGetAsn1Decoder(std::uint32_t hAsn1Module) noexcept
{
    const auto fn = ResolveI_CryptGetAsn1Decoder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAsn1Module);
}
/// @brief Dynamic wrapper for `I_CryptGetAsn1Encoder` (ord=1278 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_CryptGetAsn1Encoder = void*(CBNT_WINAPI*)(std::uint32_t hAsn1Module);
[[nodiscard]] inline std::expected<TFnI_CryptGetAsn1Encoder, LoadError> ResolveI_CryptGetAsn1Encoder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptGetAsn1Encoder>(s_cache, ModuleName, "I_CryptGetAsn1Encoder");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeI_CryptGetAsn1Encoder(std::uint32_t hAsn1Module) noexcept
{
    const auto fn = ResolveI_CryptGetAsn1Encoder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAsn1Module);
}
/// @brief Dynamic wrapper for `I_CryptGetDefaultCryptProv` (ord=1279 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnI_CryptGetDefaultCryptProv = std::uintptr_t(CBNT_WINAPI*)(std::int32_t dwValue);
[[nodiscard]] inline std::expected<TFnI_CryptGetDefaultCryptProv, LoadError> ResolveI_CryptGetDefaultCryptProv() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptGetDefaultCryptProv>(s_cache, ModuleName, "I_CryptGetDefaultCryptProv");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_CryptGetDefaultCryptProv(std::int32_t dwValue) noexcept
{
    const auto fn = ResolveI_CryptGetDefaultCryptProv();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwValue);
}
/// @brief Dynamic wrapper for `I_CryptGetDefaultCryptProvForEncrypt` (ord=1280 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnI_CryptGetDefaultCryptProvForEncrypt = std::uintptr_t(CBNT_WINAPI*)(std::int32_t value, std::int32_t dwValue, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnI_CryptGetDefaultCryptProvForEncrypt, LoadError> ResolveI_CryptGetDefaultCryptProvForEncrypt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptGetDefaultCryptProvForEncrypt>(s_cache, ModuleName, "I_CryptGetDefaultCryptProvForEncrypt");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_CryptGetDefaultCryptProvForEncrypt(std::int32_t value, std::int32_t dwValue, std::uint32_t flags) noexcept
{
    const auto fn = ResolveI_CryptGetDefaultCryptProvForEncrypt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, dwValue, flags);
}
/// @brief Dynamic wrapper for `I_CryptGetFileVersion` (ord=1281 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnI_CryptGetFileVersion = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* lpwstrFilename, std::uint32_t* outValue, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnI_CryptGetFileVersion, LoadError> ResolveI_CryptGetFileVersion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptGetFileVersion>(s_cache, ModuleName, "I_CryptGetFileVersion");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_CryptGetFileVersion(const wchar_t* lpwstrFilename, std::uint32_t* outValue, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveI_CryptGetFileVersion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lpwstrFilename, outValue, outValue2);
}
/// @brief Dynamic wrapper for `I_CryptGetLruEntryData` (ord=1282 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnI_CryptGetLruEntryData = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnI_CryptGetLruEntryData, LoadError> ResolveI_CryptGetLruEntryData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptGetLruEntryData>(s_cache, ModuleName, "I_CryptGetLruEntryData");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_CryptGetLruEntryData(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveI_CryptGetLruEntryData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `I_CryptGetLruEntryIdentifier` (ord=1283 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnI_CryptGetLruEntryIdentifier = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnI_CryptGetLruEntryIdentifier, LoadError> ResolveI_CryptGetLruEntryIdentifier() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptGetLruEntryIdentifier>(s_cache, ModuleName, "I_CryptGetLruEntryIdentifier");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_CryptGetLruEntryIdentifier(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveI_CryptGetLruEntryIdentifier();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Retired OSS ASN.1 compatibility stub returning nullptr + SysWOW64 ret 4. (ord=1284 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnI_CryptGetOssGlobal = void*(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnI_CryptGetOssGlobal, LoadError> ResolveI_CryptGetOssGlobal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptGetOssGlobal>(s_cache, ModuleName, "I_CryptGetOssGlobal");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeI_CryptGetOssGlobal(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveI_CryptGetOssGlobal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Dynamic wrapper for `I_CryptGetTls` (ord=1285 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnI_CryptGetTls = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnI_CryptGetTls, LoadError> ResolveI_CryptGetTls() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptGetTls>(s_cache, ModuleName, "I_CryptGetTls");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_CryptGetTls(std::int32_t value) noexcept
{
    const auto fn = ResolveI_CryptGetTls();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Dynamic wrapper for `I_CryptInsertLruEntry` (ord=1286 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_CryptInsertLruEntry = void(CBNT_WINAPI*)(std::int32_t* entry, void* context);
[[nodiscard]] inline std::expected<TFnI_CryptInsertLruEntry, LoadError> ResolveI_CryptInsertLruEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptInsertLruEntry>(s_cache, ModuleName, "I_CryptInsertLruEntry");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_CryptInsertLruEntry(std::int32_t* entry, void* context) noexcept
{
    const auto fn = ResolveI_CryptInsertLruEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(entry, context);
    return {};
}
/// @brief Dynamic wrapper for `I_CryptInstallAsn1Module` (ord=1287 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnI_CryptInstallAsn1Module = std::uint32_t(CBNT_WINAPI*)(void* pMod, std::uint32_t dwFlags, void* pvReserved);
[[nodiscard]] inline std::expected<TFnI_CryptInstallAsn1Module, LoadError> ResolveI_CryptInstallAsn1Module() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptInstallAsn1Module>(s_cache, ModuleName, "I_CryptInstallAsn1Module");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_CryptInstallAsn1Module(void* pMod, std::uint32_t dwFlags, void* pvReserved) noexcept
{
    const auto fn = ResolveI_CryptInstallAsn1Module();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pMod, dwFlags, pvReserved);
}
/// @brief Retired OSS ASN.1 compatibility stub returning 0 + SysWOW64 ret 0x0C. (ord=1288 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnI_CryptInstallOssGlobal = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnI_CryptInstallOssGlobal, LoadError> ResolveI_CryptInstallOssGlobal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptInstallOssGlobal>(s_cache, ModuleName, "I_CryptInstallOssGlobal");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_CryptInstallOssGlobal(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveI_CryptInstallOssGlobal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Dynamic wrapper for `I_CryptReadTrustedPublisherDWORDValueFromRegistry` (ord=1289 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_CryptReadTrustedPublisherDWORDValueFromRegistry = std::uintptr_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnI_CryptReadTrustedPublisherDWORDValueFromRegistry, LoadError> ResolveI_CryptReadTrustedPublisherDWORDValueFromRegistry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptReadTrustedPublisherDWORDValueFromRegistry>(s_cache, ModuleName, "I_CryptReadTrustedPublisherDWORDValueFromRegistry");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_CryptReadTrustedPublisherDWORDValueFromRegistry(const std::uint16_t* inputWords, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveI_CryptReadTrustedPublisherDWORDValueFromRegistry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, outValue);
}
/// @brief Retired SmartCardStore registration stub returning FALSE + SysWOW64 ret 0x14. (ord=1290 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnI_CryptRegisterSmartCardStore = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5);
[[nodiscard]] inline std::expected<TFnI_CryptRegisterSmartCardStore, LoadError> ResolveI_CryptRegisterSmartCardStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptRegisterSmartCardStore>(s_cache, ModuleName, "I_CryptRegisterSmartCardStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_CryptRegisterSmartCardStore(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5) noexcept
{
    const auto fn = ResolveI_CryptRegisterSmartCardStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5);
}
/// @brief Dynamic wrapper for `I_CryptReleaseLruEntry` (ord=1291 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnI_CryptReleaseLruEntry = void(CBNT_WINAPI*)(HLOCAL item);
[[nodiscard]] inline std::expected<TFnI_CryptReleaseLruEntry, LoadError> ResolveI_CryptReleaseLruEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptReleaseLruEntry>(s_cache, ModuleName, "I_CryptReleaseLruEntry");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_CryptReleaseLruEntry(HLOCAL item) noexcept
{
    const auto fn = ResolveI_CryptReleaseLruEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(item);
    return {};
}
/// @brief Dynamic wrapper for `I_CryptRemoveLruEntry` (ord=1292 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnI_CryptRemoveLruEntry = void(CBNT_WINAPI*)(void** outPointer, char ch, void* context);
[[nodiscard]] inline std::expected<TFnI_CryptRemoveLruEntry, LoadError> ResolveI_CryptRemoveLruEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptRemoveLruEntry>(s_cache, ModuleName, "I_CryptRemoveLruEntry");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_CryptRemoveLruEntry(void** outPointer, char ch, void* context) noexcept
{
    const auto fn = ResolveI_CryptRemoveLruEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outPointer, ch, context);
    return {};
}
/// @brief Dynamic wrapper for `I_CryptSetTls` (ord=1293 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_CryptSetTls = std::int32_t(CBNT_WINAPI*)(std::int32_t value, HLOCAL started);
[[nodiscard]] inline std::expected<TFnI_CryptSetTls, LoadError> ResolveI_CryptSetTls() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptSetTls>(s_cache, ModuleName, "I_CryptSetTls");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_CryptSetTls(std::int32_t value, HLOCAL started) noexcept
{
    const auto fn = ResolveI_CryptSetTls();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, started);
}
/// @brief Dynamic wrapper for `I_CryptTouchLruEntry` (ord=1294 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_CryptTouchLruEntry = void(CBNT_WINAPI*)(void* entry, char ch);
[[nodiscard]] inline std::expected<TFnI_CryptTouchLruEntry, LoadError> ResolveI_CryptTouchLruEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptTouchLruEntry>(s_cache, ModuleName, "I_CryptTouchLruEntry");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_CryptTouchLruEntry(void* entry, char ch) noexcept
{
    const auto fn = ResolveI_CryptTouchLruEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(entry, ch);
    return {};
}
/// @brief Dynamic wrapper for `I_CryptUninstallAsn1Module` (ord=1295 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnI_CryptUninstallAsn1Module = std::int32_t(CBNT_WINAPI*)(std::uint32_t hAsn1Module);
[[nodiscard]] inline std::expected<TFnI_CryptUninstallAsn1Module, LoadError> ResolveI_CryptUninstallAsn1Module() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptUninstallAsn1Module>(s_cache, ModuleName, "I_CryptUninstallAsn1Module");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_CryptUninstallAsn1Module(std::uint32_t hAsn1Module) noexcept
{
    const auto fn = ResolveI_CryptUninstallAsn1Module();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAsn1Module);
}
/// @brief Retired OSS ASN.1 compatibility stub returning 0 + SysWOW64 ret 4. (ord=1296 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnI_CryptUninstallOssGlobal = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnI_CryptUninstallOssGlobal, LoadError> ResolveI_CryptUninstallOssGlobal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptUninstallOssGlobal>(s_cache, ModuleName, "I_CryptUninstallOssGlobal");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_CryptUninstallOssGlobal(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveI_CryptUninstallOssGlobal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Retired SmartCardStore unregistration stub returning FALSE + SysWOW64 ret 4. (ord=1297 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnI_CryptUnregisterSmartCardStore = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnI_CryptUnregisterSmartCardStore, LoadError> ResolveI_CryptUnregisterSmartCardStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptUnregisterSmartCardStore>(s_cache, ModuleName, "I_CryptUnregisterSmartCardStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_CryptUnregisterSmartCardStore(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveI_CryptUnregisterSmartCardStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Dynamic wrapper for `I_CryptWalkAllLruCacheEntries` (ord=1298 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnI_CryptWalkAllLruCacheEntries = void**(CBNT_WINAPI*)(std::uintptr_t contextValue, void* callback2, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnI_CryptWalkAllLruCacheEntries, LoadError> ResolveI_CryptWalkAllLruCacheEntries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_CryptWalkAllLruCacheEntries>(s_cache, ModuleName, "I_CryptWalkAllLruCacheEntries");
}
[[nodiscard]] inline std::expected<void**, LoadError> InvokeI_CryptWalkAllLruCacheEntries(std::uintptr_t contextValue, void* callback2, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveI_CryptWalkAllLruCacheEntries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, callback2, contextValue2);
}
/// @brief Dynamic wrapper for `I_PFXDecrypt` (ord=1299 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnI_PFXDecrypt = std::uintptr_t(CBNT_WINAPI*)(const char* pszOID, std::uintptr_t contextValue, std::uint32_t flags, std::uint8_t* pbInput, std::size_t uBytes, std::uint8_t* pbOutput, std::uint32_t* pcbResult, const wchar_t* wideCharStr, std::int32_t value);
[[nodiscard]] inline std::expected<TFnI_PFXDecrypt, LoadError> ResolveI_PFXDecrypt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_PFXDecrypt>(s_cache, ModuleName, "I_PFXDecrypt");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_PFXDecrypt(const char* pszOID, std::uintptr_t contextValue, std::uint32_t flags, std::uint8_t* pbInput, std::size_t uBytes, std::uint8_t* pbOutput, std::uint32_t* pcbResult, const wchar_t* wideCharStr, std::int32_t value) noexcept
{
    const auto fn = ResolveI_PFXDecrypt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszOID, contextValue, flags, pbInput, uBytes, pbOutput, pcbResult, wideCharStr, value);
}
/// @brief Dynamic wrapper for `I_PFXHMAC` (ord=1300 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=40B).
using TFnI_PFXHMAC = std::uintptr_t(CBNT_WINAPI*)(const char* pszOID, const wchar_t* wideCharStr, std::int32_t value, HLOCAL item, std::uintptr_t contextValue, std::int32_t value2, std::uint8_t* pbInput, std::size_t cbInput, void** outPointer, std::size_t* size);
[[nodiscard]] inline std::expected<TFnI_PFXHMAC, LoadError> ResolveI_PFXHMAC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_PFXHMAC>(s_cache, ModuleName, "I_PFXHMAC");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_PFXHMAC(const char* pszOID, const wchar_t* wideCharStr, std::int32_t value, HLOCAL item, std::uintptr_t contextValue, std::int32_t value2, std::uint8_t* pbInput, std::size_t cbInput, void** outPointer, std::size_t* size) noexcept
{
    const auto fn = ResolveI_PFXHMAC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszOID, wideCharStr, value, item, contextValue, value2, pbInput, cbInput, outPointer, size);
}
/// @brief Dynamic wrapper for `I_PFXImportCertStoreEx` (ord=1019 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=20B).
using TFnI_PFXImportCertStoreEx = void*(CBNT_WINAPI*)(void* context, void* context2, const std::uint16_t* inputWords, std::uint32_t flags, void* context3);
[[nodiscard]] inline std::expected<TFnI_PFXImportCertStoreEx, LoadError> ResolveI_PFXImportCertStoreEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_PFXImportCertStoreEx>(s_cache, ModuleName, "I_PFXImportCertStoreEx");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeI_PFXImportCertStoreEx(void* context, void* context2, const std::uint16_t* inputWords, std::uint32_t flags, void* context3) noexcept
{
    const auto fn = ResolveI_PFXImportCertStoreEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, inputWords, flags, context3);
}
/// @brief Dynamic wrapper for `PFXExportCertStore` (ord=1301 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnPFXExportCertStore = std::int32_t(CBNT_WINAPI*)(void* hStore, void* pPFX, const wchar_t* szPassword, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnPFXExportCertStore, LoadError> ResolvePFXExportCertStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPFXExportCertStore>(s_cache, ModuleName, "PFXExportCertStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePFXExportCertStore(void* hStore, void* pPFX, const wchar_t* szPassword, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolvePFXExportCertStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hStore, pPFX, szPassword, dwFlags);
}
/// @brief Dynamic wrapper for `PFXExportCertStore2` (ord=1302 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnPFXExportCertStore2 = std::uintptr_t(CBNT_WINAPI*)(void* context, void* context2, const void* inputBuffer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnPFXExportCertStore2, LoadError> ResolvePFXExportCertStore2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPFXExportCertStore2>(s_cache, ModuleName, "PFXExportCertStore2");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokePFXExportCertStore2(void* context, void* context2, const void* inputBuffer, std::int32_t value) noexcept
{
    const auto fn = ResolvePFXExportCertStore2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, inputBuffer, value);
}
/// @brief Dynamic wrapper for `PFXExportCertStoreEx` (ord=1303 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnPFXExportCertStoreEx = std::int32_t(CBNT_WINAPI*)(void* hStore, void* pPFX, const wchar_t* szPassword, void* pvPara, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnPFXExportCertStoreEx, LoadError> ResolvePFXExportCertStoreEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPFXExportCertStoreEx>(s_cache, ModuleName, "PFXExportCertStoreEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePFXExportCertStoreEx(void* hStore, void* pPFX, const wchar_t* szPassword, void* pvPara, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolvePFXExportCertStoreEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hStore, pPFX, szPassword, pvPara, dwFlags);
}
/// @brief Dynamic wrapper for `PFXImportCertStore` (ord=1304 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPFXImportCertStore = void*(CBNT_WINAPI*)(void* pPFX, const wchar_t* szPassword, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnPFXImportCertStore, LoadError> ResolvePFXImportCertStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPFXImportCertStore>(s_cache, ModuleName, "PFXImportCertStore");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokePFXImportCertStore(void* pPFX, const wchar_t* szPassword, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolvePFXImportCertStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pPFX, szPassword, dwFlags);
}
/// @brief Dynamic wrapper for `PFXIsPFXBlob` (ord=1305 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPFXIsPFXBlob = std::int32_t(CBNT_WINAPI*)(void* pPFX);
[[nodiscard]] inline std::expected<TFnPFXIsPFXBlob, LoadError> ResolvePFXIsPFXBlob() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPFXIsPFXBlob>(s_cache, ModuleName, "PFXIsPFXBlob");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePFXIsPFXBlob(void* pPFX) noexcept
{
    const auto fn = ResolvePFXIsPFXBlob();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pPFX);
}
/// @brief Dynamic wrapper for `PFXVerifyPassword` (ord=1306 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPFXVerifyPassword = std::int32_t(CBNT_WINAPI*)(void* pPFX, const wchar_t* szPassword, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnPFXVerifyPassword, LoadError> ResolvePFXVerifyPassword() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPFXVerifyPassword>(s_cache, ModuleName, "PFXVerifyPassword");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePFXVerifyPassword(void* pPFX, const wchar_t* szPassword, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolvePFXVerifyPassword();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pPFX, szPassword, dwFlags);
}
} // namespace CbNt::Layers::Crypt32
// clang-format on
