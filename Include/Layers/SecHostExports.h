#pragma once
// clang-format off

/// @file SecHostExports.h
/// @brief Complete Build 10.0.26340.10032 C++23 export catalog & oracle-verified dynamic resolvers for sechost.dll.
/// @note SCM / LSA / ETW / SDDL host layer (directly above ntdll.dll / RPC).
///       Total exports: 246 | Typed wrappers: 246/246 (100.0%: 246 semantic + 0 guarded oracle slot-count) | SysWOW64 oracle-verified: 246 | Data: 0 | Untyped: 0 | Forwarded: 1 | Undocumented: 234 | Added in 26340: 0.

#include "LayerCommon.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

namespace CbNt::Layers::SecHost
{
inline constexpr const wchar_t* ModuleName = L"sechost.dll";
inline constexpr std::string_view ModuleId = "sechost";
inline constexpr std::size_t kExportCount = 246U;
inline constexpr std::size_t kTypedWrapperCount = 246U;
inline constexpr std::size_t kSemanticTypedCount = 246U;
inline constexpr std::size_t kOracleSlotCount = 0U;
inline constexpr std::size_t kOracleVerifiedCount = 246U;
inline constexpr std::size_t kDataExportCount = 0U;
inline constexpr std::size_t kRetiredForwarderCount = 0U;
inline constexpr std::size_t kUntypedExportCount = 0U;
inline constexpr std::size_t kForwardedCount = 1U;
inline constexpr std::size_t kUndocumentedCount = 234U;
inline constexpr std::size_t kAddedIn26340Count = 0U;

inline constexpr std::array<ExportDescriptor, 246U> kExports{{
    ExportDescriptor{ "", 1000U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "", 1001U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 1002U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "AuditComputeEffectivePolicyBySid", 1005U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "AuditEnumerateCategories", 1006U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "EtwAndAudit", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "AuditEnumeratePerUserPolicy", 1007U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "AuditEnumerateSubCategories", 1008U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "EtwAndAudit", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "AuditFree", 1009U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "AuditLookupCategoryNameW", 1010U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditLookupSubCategoryNameW", 1011U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditQueryGlobalSaclW", 1012U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditQueryPerUserPolicy", 1013U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "AuditQuerySecurity", 1014U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditQuerySystemPolicy", 1015U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "AuditSetGlobalSaclW", 1016U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditSetPerUserPolicy", 1017U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "AuditSetSecurity", 1018U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditSetSystemPolicy", 1019U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "BuildSecurityDescriptorForSharingAccess", 1020U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "BuildSecurityDescriptorForSharingAccessEx", 1021U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CapabilityCheck", 1022U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CapabilityCheckForSingleSessionSku", 1023U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "ChangeServiceConfig2A", 1024U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ChangeServiceConfig2W", 1025U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ChangeServiceConfigA", 1026U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "Services", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "ChangeServiceConfigW", 1027U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "Services", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "CloseServiceHandle", 1028U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "Services", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CloseTrace", 1029U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "EtwAndAudit", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "ControlService", 1030U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ControlServiceExA", 1031U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "ControlServiceExW", 1032U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "ControlTraceA", 1033U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "ControlTraceW", 1034U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "ConvertSDToStringSDRootDomainW", 1035U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "ConvertSecurityDescriptorToStringSecurityDescriptorW", 1036U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "ConvertSidToStringSidW", 1037U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "SecurityAndLsa", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ConvertStringSDToSDDomainA", 1038U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "ConvertStringSDToSDDomainW", 1039U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "ConvertStringSDToSDRootDomainW", 1040U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "ConvertStringSecurityDescriptorToSecurityDescriptorW", 1041U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "ConvertStringSidToSidW", 1042U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "SecurityAndLsa", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CreateIsolatedProcess", 1043U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CreateIsolationContainer", 1044U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CreateServiceA", 1045U, ExportKind::Function, DocStatus::Undocumented, 26100U, 13, true, "", "Services", AbiSource::SdkOracleVerified, 52, false },
    ExportDescriptor{ "CreateServiceEx", 1046U, ExportKind::Function, DocStatus::Undocumented, 26100U, 14, true, "", "Services", AbiSource::CrossDllOracleVerified, 56, false },
    ExportDescriptor{ "CreateServiceW", 1047U, ExportKind::Function, DocStatus::Undocumented, 26100U, 13, true, "", "Services", AbiSource::SdkOracleVerified, 52, false },
    ExportDescriptor{ "CredBackupCredentials", 1048U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CredDeleteA", 1049U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredDeleteW", 1050U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredEncryptAndMarshalBinaryBlob", 1051U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CredEnumerateA", 1052U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredEnumerateW", 1053U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredFindBestCredentialA", 1054U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CredFindBestCredentialW", 1055U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CredFree", 1056U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CredGetSessionTypes", 1057U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CredGetTargetInfoA", 1058U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredGetTargetInfoW", 1059U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredIsMarshaledCredentialW", 1060U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CredIsProtectedA", 1061U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CredIsProtectedW", 1062U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CredMarshalCredentialA", 1063U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredMarshalCredentialW", 1064U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredParseUserNameWithType", 1065U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredProfileLoaded", 1066U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "CredProfileLoadedEx", 1067U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "LsaAndSecurity", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "CredProfileUnloaded", 1068U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "CredProtectA", 1069U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CredProtectEx", 1070U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CredProtectW", 1071U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CredReadA", 1072U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CredReadByTokenHandle", 1073U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CredReadDomainCredentialsA", 1074U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredReadDomainCredentialsW", 1075U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredReadW", 1076U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CredRestoreCredentials", 1077U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredUnmarshalCredentialA", 1078U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredUnmarshalCredentialW", 1079U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredUnprotectA", 1080U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CredUnprotectEx", 1081U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CredUnprotectW", 1082U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CredWriteA", 1083U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CredWriteDomainCredentialsA", 1084U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredWriteDomainCredentialsW", 1085U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredWriteW", 1086U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CredpConvertCredential", 1087U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredpConvertOneCredentialSize", 1088U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CredpConvertTargetInfo", 1089U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredpDecodeCredential", 1090U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CredpEncodeCredential", 1091U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "LsaAndSecurity", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "CredpEncodeSecret", 1092U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "DecodeAttributeName", 1093U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DeleteIsolationContainer", 1094U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DeleteService", 1095U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Services", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "EnableTraceEx2", 1096U, ExportKind::Function, DocStatus::Documented, 26100U, 8, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "EncodeAttributeName", 1097U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "EnumDependentServicesW", 1098U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Services", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "EnumServicesStatusExW", 1099U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "Services", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "EnumerateIdentityProviders", 1100U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "EnumerateTraceGuidsEx", 1101U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "EventAccessControl", 1102U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "EventAccessQuery", 1103U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "EventAccessRemove", 1104U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "FreeContainer", 1105U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "FreeOperandValue", 1106U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "FreeTransientObjectSecurityDescriptor", 1107U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "GetCharFromDigit", 1108U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "GetDefaultIdentityProvider", 1109U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "GetDigitFromChar", 1110U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "GetEmbeddedContainerIsolationPolicy", 1111U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "GetEmbeddedImageMitigationPolicy", 1112U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "GetIdentityProviderInfoByGUID", 1113U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "GetIdentityProviderInfoByName", 1114U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "GetOperandValue", 1115U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "GetOperatorCodeAtIndex", 1116U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "GetOperatorIndexByToken", 1117U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "GetOperatorUnaryAtIndex", 1118U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "GetPrintableOperandValue", 1119U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "GetServiceDirectory", 1120U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Services", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "GetServiceDisplayNameW", 1121U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "GetServiceKeyNameW", 1122U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "GetServiceProcessToken", 1123U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "GetServiceRegistryStateKey", 1124U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "GetSharedServiceDirectory", 1125U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Services", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "GetSharedServiceRegistryStateKey", 1126U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "I_QueryTagInformation", 1127U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "I_RegisterSvchostNotificationCallback", 1128U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_ScBroadcastServiceControlMessage", 1129U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "I_ScIsSecurityProcess", 1130U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "I_ScPnPGetServiceName", 1131U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "I_ScQueryServiceConfig", 1132U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "I_ScRegisterDeviceNotification", 1133U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "I_ScRegisterPreshutdownRestart", 1134U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_ScReparseServiceDatabase", 1135U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Services", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_ScRpcBindA", 1136U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "I_ScRpcBindW", 1137U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SiblingAwVerified, 4, false },
    ExportDescriptor{ "I_ScSendPnPMessage", 1138U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "I_ScSendTSMessage", 1139U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "I_ScSetServiceBitsA", 1003U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Services", AbiSource::PdbCppOracleVerified, 20, false },
    ExportDescriptor{ "I_ScSetServiceBitsW", 1004U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Services", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "I_ScUnregisterDeviceNotification", 1140U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "I_ScValidatePnPService", 1141U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "IsArrayType", 1142U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "IsValueSizeFixed", 1143U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "LocalGetConditionForString", 1144U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "LocalGetReferencedTokenTypesForCondition", 1145U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "LocalGetSidForString", 1146U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "LocalGetStringForCondition", 1147U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "LocalGetStringForRelativeAttribute", 1148U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "LocalRpcBindingCreateWithSecurity", 1149U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "LocalRpcBindingSetAuthInfoEx", 1150U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "LookupAccountNameLocalA", 1151U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "LookupAccountNameLocalW", 1152U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "LookupAccountSidLocalA", 1153U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "LookupAccountSidLocalW", 1154U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "SecurityAndLsa", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "LsaAddAccountRights", 1155U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaClose", 1156U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "SecurityAndLsa", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "LsaCreateSecret", 1157U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaDelete", 1158U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "LsaEnumerateAccountRights", 1159U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "LsaEnumerateAccountsWithUserRight", 1160U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaFreeMemory", 1161U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "LsaICLookupNames", 1162U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 40, false },
    ExportDescriptor{ "LsaICLookupNamesWithCreds", 1163U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 48, false },
    ExportDescriptor{ "LsaICLookupSids", 1164U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "LsaICLookupSidsWithCreds", 1165U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 48, false },
    ExportDescriptor{ "LsaIOpenPolicyWithCreds", 1166U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "LsaLookupClose", 1167U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "LsaAndSecurity", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "LsaLookupFreeMemory", 1168U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "LsaLookupGetDomainInfo", 1169U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "LsaLookupManageSidNameMapping", 1170U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "LsaLookupNames2", 1171U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "LsaLookupOpenLocalPolicy", 1172U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "LsaLookupSids", 1173U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "LsaLookupSids2", 1174U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "LsaLookupTranslateNames", 1175U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "LsaAndSecurity", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "LsaLookupTranslateSids", 1176U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "LsaAndSecurity", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "LsaLookupUserAccountType", 1177U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "LsaOpenPolicy", 1178U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "SecurityAndLsa", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaOpenSecret", 1179U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaQueryInformationPolicy", 1180U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaQuerySecret", 1181U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "LsaRemoveAccountRights", 1182U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "LsaRetrievePrivateData", 1183U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaSetInformationPolicy", 1184U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaSetSecret", 1185U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaStorePrivateData", 1186U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NotifyServiceStatusChange", 1187U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NotifyServiceStatusChangeA", 1188U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NotifyServiceStatusChangeW", 1189U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OpenSCManagerA", 1190U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OpenSCManagerW", 1191U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OpenServiceA", 1192U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OpenServiceW", 1193U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OpenTraceFromBufferStream", 1194U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OpenTraceFromFile", 1195U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OpenTraceFromRealTimeLogger", 1196U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OpenTraceFromRealTimeLoggerWithAllocationOptions", 1197U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "OpenTraceW", 1198U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "EtwAndAudit", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "ProcessTrace", 1199U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "EtwAndAudit", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "ProcessTraceAddBufferToBufferStream", 1200U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "ProcessTraceBufferDecrementReference", 1201U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ProcessTraceBufferIncrementReference", 1202U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "QueryAllTracesA", 1203U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "QueryAllTracesW", 1204U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "QueryLocalUserServiceName", 1205U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "QueryServiceConfig2A", 1206U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Services", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "QueryServiceConfig2W", 1207U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Services", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "QueryServiceConfigA", 1208U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "QueryServiceConfigW", 1209U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "QueryServiceDynamicInformation", 1210U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "QueryServiceObjectSecurity", 1211U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Services", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "QueryServiceStatus", 1212U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Services", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "QueryServiceStatusEx", 1213U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Services", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "QueryTraceProcessingHandle", 1214U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "EtwAndAudit", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "QueryTransientObjectSecurityDescriptor", 1215U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "QueryUserServiceName", 1216U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Services", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "QueryUserServiceNameForContext", 1217U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "RegisterServiceCtrlHandlerA", 1218U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Services", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegisterServiceCtrlHandlerExA", 1219U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegisterServiceCtrlHandlerExW", 1220U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegisterServiceCtrlHandlerW", 1221U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Services", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegisterTraceGuidsA", 1222U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 8, true, "NTDLL.EtwRegisterTraceGuidsA", "EtwAndAudit", AbiSource::NtdllForwarderVerified, 32, false },
    ExportDescriptor{ "ReleaseIdentityProviderEnumContext", 1223U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "RemoveTraceCallback", 1224U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ReparseServiceConfig", 1225U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "RpcClientCapabilityCheck", 1226U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "ScSendSynchronousPowerMessage", 1227U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "SetLocalRpcServerInterfaceSecurity", 1228U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "LsaAndSecurity", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SetLocalRpcServerProtseqSecurity", 1229U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "LsaAndSecurity", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "SetServiceObjectSecurity", 1230U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SetServiceStatus", 1231U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Services", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SetTraceCallback", 1232U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StartServiceA", 1233U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StartServiceCtrlDispatcherA", 1234U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Services", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "StartServiceCtrlDispatcherW", 1235U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Services", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "StartServiceW", 1236U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StartTraceA", 1237U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StartTraceW", 1238U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StopTraceW", 1239U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SubscribeServiceChangeNotifications", 1240U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "Services", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "TraceConfigureLastBranchRecord", 1241U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "EtwAndAudit", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "TraceQueryInformation", 1242U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "TraceSetInformation", 1243U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "EtwAndAudit", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "UnsubscribeServiceChangeNotifications", 1244U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "Services", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WaitServiceState", 1245U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::SdkOracleVerified, 16, false },
}};

/// @brief RSDS sechost.pdb EtwQueryRealtimeConsumer + SysWOW64 [ebp+8..+0Ch] 8B TRACEHANDLE (16B stdcall). (ord=1000 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_1000 = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceHandle, std::uint32_t* eventsLostCount, std::uint32_t* buffersLostCount);
[[nodiscard]] inline std::expected<TFnOrdinal_1000, LoadError> ResolveOrdinal_1000() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1000>(s_cache, ModuleName, 1000U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_1000(std::uint64_t traceHandle, std::uint32_t* eventsLostCount, std::uint32_t* buffersLostCount) noexcept
{
    const auto fn = ResolveOrdinal_1000();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceHandle, eventsLostCount, buffersLostCount);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=1001 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_1001 = std::uintptr_t(CBNT_WINAPI*)(void* context, std::uint32_t flags, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_1001, LoadError> ResolveOrdinal_1001() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1001>(s_cache, ModuleName, 1001U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_1001(void* context, std::uint32_t flags, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_1001();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, flags, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=1002 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_1002 = std::uint32_t(CBNT_WINAPI*)(void* context, std::uint8_t* outputData, std::int32_t value, void* context2, void* context3);
[[nodiscard]] inline std::expected<TFnOrdinal_1002, LoadError> ResolveOrdinal_1002() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1002>(s_cache, ModuleName, 1002U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_1002(void* context, std::uint8_t* outputData, std::int32_t value, void* context2, void* context3) noexcept
{
    const auto fn = ResolveOrdinal_1002();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outputData, value, context2, context3);
}
/// @brief Dynamic wrapper for `AuditComputeEffectivePolicyBySid` (ord=1005 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnAuditComputeEffectivePolicyBySid = std::uint8_t(CBNT_WINAPI*)(void* pSid, const GUID* pSubCategoryGuids, std::uint32_t dwPolicyCount, void* ppAuditPolicy);
[[nodiscard]] inline std::expected<TFnAuditComputeEffectivePolicyBySid, LoadError> ResolveAuditComputeEffectivePolicyBySid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditComputeEffectivePolicyBySid>(s_cache, ModuleName, "AuditComputeEffectivePolicyBySid");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditComputeEffectivePolicyBySid(void* pSid, const GUID* pSubCategoryGuids, std::uint32_t dwPolicyCount, void* ppAuditPolicy) noexcept
{
    const auto fn = ResolveAuditComputeEffectivePolicyBySid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSid, pSubCategoryGuids, dwPolicyCount, ppAuditPolicy);
}
/// @brief Dynamic wrapper for `AuditEnumerateCategories` (ord=1006 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnAuditEnumerateCategories = std::uint8_t(CBNT_WINAPI*)(GUID** ppAuditCategoriesArray, std::uint32_t* pdwCountReturned);
[[nodiscard]] inline std::expected<TFnAuditEnumerateCategories, LoadError> ResolveAuditEnumerateCategories() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditEnumerateCategories>(s_cache, ModuleName, "AuditEnumerateCategories");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditEnumerateCategories(GUID** ppAuditCategoriesArray, std::uint32_t* pdwCountReturned) noexcept
{
    const auto fn = ResolveAuditEnumerateCategories();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppAuditCategoriesArray, pdwCountReturned);
}
/// @brief Dynamic wrapper for `AuditEnumeratePerUserPolicy` (ord=1007 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnAuditEnumeratePerUserPolicy = std::uint8_t(CBNT_WINAPI*)(void* ppAuditSidArray);
[[nodiscard]] inline std::expected<TFnAuditEnumeratePerUserPolicy, LoadError> ResolveAuditEnumeratePerUserPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditEnumeratePerUserPolicy>(s_cache, ModuleName, "AuditEnumeratePerUserPolicy");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditEnumeratePerUserPolicy(void* ppAuditSidArray) noexcept
{
    const auto fn = ResolveAuditEnumeratePerUserPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppAuditSidArray);
}
/// @brief Dynamic wrapper for `AuditEnumerateSubCategories` (ord=1008 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnAuditEnumerateSubCategories = std::uint8_t(CBNT_WINAPI*)(const GUID* pAuditCategoryGuid, std::uint8_t bRetrieveAllSubCategories, GUID** ppAuditSubCategoriesArray, std::uint32_t* pdwCountReturned);
[[nodiscard]] inline std::expected<TFnAuditEnumerateSubCategories, LoadError> ResolveAuditEnumerateSubCategories() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditEnumerateSubCategories>(s_cache, ModuleName, "AuditEnumerateSubCategories");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditEnumerateSubCategories(const GUID* pAuditCategoryGuid, std::uint8_t bRetrieveAllSubCategories, GUID** ppAuditSubCategoriesArray, std::uint32_t* pdwCountReturned) noexcept
{
    const auto fn = ResolveAuditEnumerateSubCategories();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAuditCategoryGuid, bRetrieveAllSubCategories, ppAuditSubCategoriesArray, pdwCountReturned);
}
/// @brief Dynamic wrapper for `AuditFree` (ord=1009 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnAuditFree = void(CBNT_WINAPI*)(void* buffer);
[[nodiscard]] inline std::expected<TFnAuditFree, LoadError> ResolveAuditFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditFree>(s_cache, ModuleName, "AuditFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeAuditFree(void* buffer) noexcept
{
    const auto fn = ResolveAuditFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(buffer);
    return {};
}
/// @brief Dynamic wrapper for `AuditLookupCategoryNameW` (ord=1010 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAuditLookupCategoryNameW = std::uint8_t(CBNT_WINAPI*)(const GUID* pAuditCategoryGuid, wchar_t** ppszCategoryName);
[[nodiscard]] inline std::expected<TFnAuditLookupCategoryNameW, LoadError> ResolveAuditLookupCategoryNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditLookupCategoryNameW>(s_cache, ModuleName, "AuditLookupCategoryNameW");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditLookupCategoryNameW(const GUID* pAuditCategoryGuid, wchar_t** ppszCategoryName) noexcept
{
    const auto fn = ResolveAuditLookupCategoryNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAuditCategoryGuid, ppszCategoryName);
}
/// @brief Dynamic wrapper for `AuditLookupSubCategoryNameW` (ord=1011 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAuditLookupSubCategoryNameW = std::uint8_t(CBNT_WINAPI*)(const GUID* pAuditSubCategoryGuid, wchar_t** ppszSubCategoryName);
[[nodiscard]] inline std::expected<TFnAuditLookupSubCategoryNameW, LoadError> ResolveAuditLookupSubCategoryNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditLookupSubCategoryNameW>(s_cache, ModuleName, "AuditLookupSubCategoryNameW");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditLookupSubCategoryNameW(const GUID* pAuditSubCategoryGuid, wchar_t** ppszSubCategoryName) noexcept
{
    const auto fn = ResolveAuditLookupSubCategoryNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAuditSubCategoryGuid, ppszSubCategoryName);
}
/// @brief Dynamic wrapper for `AuditQueryGlobalSaclW` (ord=1012 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAuditQueryGlobalSaclW = std::uint8_t(CBNT_WINAPI*)(const wchar_t* objectTypeName, ACL** acl);
[[nodiscard]] inline std::expected<TFnAuditQueryGlobalSaclW, LoadError> ResolveAuditQueryGlobalSaclW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditQueryGlobalSaclW>(s_cache, ModuleName, "AuditQueryGlobalSaclW");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditQueryGlobalSaclW(const wchar_t* objectTypeName, ACL** acl) noexcept
{
    const auto fn = ResolveAuditQueryGlobalSaclW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectTypeName, acl);
}
/// @brief Dynamic wrapper for `AuditQueryPerUserPolicy` (ord=1013 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnAuditQueryPerUserPolicy = std::uint8_t(CBNT_WINAPI*)(void* pSid, const GUID* pSubCategoryGuids, std::uint32_t dwPolicyCount, void* ppAuditPolicy);
[[nodiscard]] inline std::expected<TFnAuditQueryPerUserPolicy, LoadError> ResolveAuditQueryPerUserPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditQueryPerUserPolicy>(s_cache, ModuleName, "AuditQueryPerUserPolicy");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditQueryPerUserPolicy(void* pSid, const GUID* pSubCategoryGuids, std::uint32_t dwPolicyCount, void* ppAuditPolicy) noexcept
{
    const auto fn = ResolveAuditQueryPerUserPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSid, pSubCategoryGuids, dwPolicyCount, ppAuditPolicy);
}
/// @brief Dynamic wrapper for `AuditQuerySecurity` (ord=1014 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAuditQuerySecurity = std::uint8_t(CBNT_WINAPI*)(std::uint32_t securityInformation, void** ppSecurityDescriptor);
[[nodiscard]] inline std::expected<TFnAuditQuerySecurity, LoadError> ResolveAuditQuerySecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditQuerySecurity>(s_cache, ModuleName, "AuditQuerySecurity");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditQuerySecurity(std::uint32_t securityInformation, void** ppSecurityDescriptor) noexcept
{
    const auto fn = ResolveAuditQuerySecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityInformation, ppSecurityDescriptor);
}
/// @brief Dynamic wrapper for `AuditQuerySystemPolicy` (ord=1015 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnAuditQuerySystemPolicy = std::uint8_t(CBNT_WINAPI*)(const GUID* pSubCategoryGuids, std::uint32_t dwPolicyCount, void* ppAuditPolicy);
[[nodiscard]] inline std::expected<TFnAuditQuerySystemPolicy, LoadError> ResolveAuditQuerySystemPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditQuerySystemPolicy>(s_cache, ModuleName, "AuditQuerySystemPolicy");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditQuerySystemPolicy(const GUID* pSubCategoryGuids, std::uint32_t dwPolicyCount, void* ppAuditPolicy) noexcept
{
    const auto fn = ResolveAuditQuerySystemPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSubCategoryGuids, dwPolicyCount, ppAuditPolicy);
}
/// @brief Dynamic wrapper for `AuditSetGlobalSaclW` (ord=1016 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAuditSetGlobalSaclW = std::uint8_t(CBNT_WINAPI*)(const wchar_t* objectTypeName, ACL* acl);
[[nodiscard]] inline std::expected<TFnAuditSetGlobalSaclW, LoadError> ResolveAuditSetGlobalSaclW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditSetGlobalSaclW>(s_cache, ModuleName, "AuditSetGlobalSaclW");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditSetGlobalSaclW(const wchar_t* objectTypeName, ACL* acl) noexcept
{
    const auto fn = ResolveAuditSetGlobalSaclW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectTypeName, acl);
}
/// @brief Dynamic wrapper for `AuditSetPerUserPolicy` (ord=1017 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnAuditSetPerUserPolicy = std::uint8_t(CBNT_WINAPI*)(void* pSid, const void* pAuditPolicy, std::uint32_t dwPolicyCount);
[[nodiscard]] inline std::expected<TFnAuditSetPerUserPolicy, LoadError> ResolveAuditSetPerUserPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditSetPerUserPolicy>(s_cache, ModuleName, "AuditSetPerUserPolicy");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditSetPerUserPolicy(void* pSid, const void* pAuditPolicy, std::uint32_t dwPolicyCount) noexcept
{
    const auto fn = ResolveAuditSetPerUserPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSid, pAuditPolicy, dwPolicyCount);
}
/// @brief Dynamic wrapper for `AuditSetSecurity` (ord=1018 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAuditSetSecurity = std::uint8_t(CBNT_WINAPI*)(std::uint32_t securityInformation, void* pSecurityDescriptor);
[[nodiscard]] inline std::expected<TFnAuditSetSecurity, LoadError> ResolveAuditSetSecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditSetSecurity>(s_cache, ModuleName, "AuditSetSecurity");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditSetSecurity(std::uint32_t securityInformation, void* pSecurityDescriptor) noexcept
{
    const auto fn = ResolveAuditSetSecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityInformation, pSecurityDescriptor);
}
/// @brief Dynamic wrapper for `AuditSetSystemPolicy` (ord=1019 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAuditSetSystemPolicy = std::uint8_t(CBNT_WINAPI*)(const void* pAuditPolicy, std::uint32_t dwPolicyCount);
[[nodiscard]] inline std::expected<TFnAuditSetSystemPolicy, LoadError> ResolveAuditSetSystemPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditSetSystemPolicy>(s_cache, ModuleName, "AuditSetSystemPolicy");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditSetSystemPolicy(const void* pAuditPolicy, std::uint32_t dwPolicyCount) noexcept
{
    const auto fn = ResolveAuditSetSystemPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAuditPolicy, dwPolicyCount);
}
/// @brief Dynamic wrapper for `BuildSecurityDescriptorForSharingAccess` (ord=1020 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnBuildSecurityDescriptorForSharingAccess = std::int32_t(CBNT_WINAPI*)(HANDLE tokenHandle, HANDLE handle, std::uint32_t accessMask, void* context);
[[nodiscard]] inline std::expected<TFnBuildSecurityDescriptorForSharingAccess, LoadError> ResolveBuildSecurityDescriptorForSharingAccess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildSecurityDescriptorForSharingAccess>(s_cache, ModuleName, "BuildSecurityDescriptorForSharingAccess");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBuildSecurityDescriptorForSharingAccess(HANDLE tokenHandle, HANDLE handle, std::uint32_t accessMask, void* context) noexcept
{
    const auto fn = ResolveBuildSecurityDescriptorForSharingAccess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, handle, accessMask, context);
}
/// @brief Dynamic wrapper for `BuildSecurityDescriptorForSharingAccessEx` (ord=1021 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnBuildSecurityDescriptorForSharingAccessEx = std::int32_t(CBNT_WINAPI*)(HANDLE tokenHandle, HANDLE handle, std::uint32_t accessMask, std::int32_t value, void* context);
[[nodiscard]] inline std::expected<TFnBuildSecurityDescriptorForSharingAccessEx, LoadError> ResolveBuildSecurityDescriptorForSharingAccessEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildSecurityDescriptorForSharingAccessEx>(s_cache, ModuleName, "BuildSecurityDescriptorForSharingAccessEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBuildSecurityDescriptorForSharingAccessEx(HANDLE tokenHandle, HANDLE handle, std::uint32_t accessMask, std::int32_t value, void* context) noexcept
{
    const auto fn = ResolveBuildSecurityDescriptorForSharingAccessEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, handle, accessMask, value, context);
}
/// @brief Dynamic wrapper for `CapabilityCheck` (ord=1022 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnCapabilityCheck = std::int32_t(CBNT_WINAPI*)(HANDLE tokenHandle, wchar_t* wideBuffer, std::uint8_t* hasCapability);
[[nodiscard]] inline std::expected<TFnCapabilityCheck, LoadError> ResolveCapabilityCheck() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCapabilityCheck>(s_cache, ModuleName, "CapabilityCheck");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCapabilityCheck(HANDLE tokenHandle, wchar_t* wideBuffer, std::uint8_t* hasCapability) noexcept
{
    const auto fn = ResolveCapabilityCheck();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, wideBuffer, hasCapability);
}
/// @brief Dynamic wrapper for `CapabilityCheckForSingleSessionSku` (ord=1023 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnCapabilityCheckForSingleSessionSku = std::int32_t(CBNT_WINAPI*)(HANDLE tokenHandle, wchar_t* wideBuffer, std::uint8_t* hasCapability);
[[nodiscard]] inline std::expected<TFnCapabilityCheckForSingleSessionSku, LoadError> ResolveCapabilityCheckForSingleSessionSku() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCapabilityCheckForSingleSessionSku>(s_cache, ModuleName, "CapabilityCheckForSingleSessionSku");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCapabilityCheckForSingleSessionSku(HANDLE tokenHandle, wchar_t* wideBuffer, std::uint8_t* hasCapability) noexcept
{
    const auto fn = ResolveCapabilityCheckForSingleSessionSku();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, wideBuffer, hasCapability);
}
/// @brief Dynamic wrapper for `ChangeServiceConfig2A` (ord=1024 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnChangeServiceConfig2A = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwInfoLevel, void* info);
[[nodiscard]] inline std::expected<TFnChangeServiceConfig2A, LoadError> ResolveChangeServiceConfig2A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnChangeServiceConfig2A>(s_cache, ModuleName, "ChangeServiceConfig2A");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeChangeServiceConfig2A(SC_HANDLE hService, std::uint32_t dwInfoLevel, void* info) noexcept
{
    const auto fn = ResolveChangeServiceConfig2A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwInfoLevel, info);
}
/// @brief Dynamic wrapper for `ChangeServiceConfig2W` (ord=1025 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnChangeServiceConfig2W = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwInfoLevel, void* info);
[[nodiscard]] inline std::expected<TFnChangeServiceConfig2W, LoadError> ResolveChangeServiceConfig2W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnChangeServiceConfig2W>(s_cache, ModuleName, "ChangeServiceConfig2W");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeChangeServiceConfig2W(SC_HANDLE hService, std::uint32_t dwInfoLevel, void* info) noexcept
{
    const auto fn = ResolveChangeServiceConfig2W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwInfoLevel, info);
}
/// @brief Dynamic wrapper for `ChangeServiceConfigA` (ord=1026 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnChangeServiceConfigA = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwServiceType, std::uint32_t dwStartType, std::uint32_t dwErrorControl, const char* binaryPathName, const char* loadOrderGroup, std::uint32_t* tagId, const char* dependencies, const char* serviceStartName, const char* password, const char* displayName);
[[nodiscard]] inline std::expected<TFnChangeServiceConfigA, LoadError> ResolveChangeServiceConfigA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnChangeServiceConfigA>(s_cache, ModuleName, "ChangeServiceConfigA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeChangeServiceConfigA(SC_HANDLE hService, std::uint32_t dwServiceType, std::uint32_t dwStartType, std::uint32_t dwErrorControl, const char* binaryPathName, const char* loadOrderGroup, std::uint32_t* tagId, const char* dependencies, const char* serviceStartName, const char* password, const char* displayName) noexcept
{
    const auto fn = ResolveChangeServiceConfigA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwServiceType, dwStartType, dwErrorControl, binaryPathName, loadOrderGroup, tagId, dependencies, serviceStartName, password, displayName);
}
/// @brief Dynamic wrapper for `ChangeServiceConfigW` (ord=1027 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnChangeServiceConfigW = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwServiceType, std::uint32_t dwStartType, std::uint32_t dwErrorControl, const wchar_t* binaryPathName, const wchar_t* loadOrderGroup, std::uint32_t* tagId, const wchar_t* dependencies, const wchar_t* serviceStartName, const wchar_t* password, const wchar_t* displayName);
[[nodiscard]] inline std::expected<TFnChangeServiceConfigW, LoadError> ResolveChangeServiceConfigW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnChangeServiceConfigW>(s_cache, ModuleName, "ChangeServiceConfigW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeChangeServiceConfigW(SC_HANDLE hService, std::uint32_t dwServiceType, std::uint32_t dwStartType, std::uint32_t dwErrorControl, const wchar_t* binaryPathName, const wchar_t* loadOrderGroup, std::uint32_t* tagId, const wchar_t* dependencies, const wchar_t* serviceStartName, const wchar_t* password, const wchar_t* displayName) noexcept
{
    const auto fn = ResolveChangeServiceConfigW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwServiceType, dwStartType, dwErrorControl, binaryPathName, loadOrderGroup, tagId, dependencies, serviceStartName, password, displayName);
}
/// @brief Dynamic wrapper for `CloseServiceHandle` (ord=1028 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCloseServiceHandle = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hSCObject);
[[nodiscard]] inline std::expected<TFnCloseServiceHandle, LoadError> ResolveCloseServiceHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCloseServiceHandle>(s_cache, ModuleName, "CloseServiceHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCloseServiceHandle(SC_HANDLE hSCObject) noexcept
{
    const auto fn = ResolveCloseServiceHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCObject);
}
/// @brief Dynamic wrapper for `CloseTrace` (ord=1029 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCloseTrace = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceHandle);
[[nodiscard]] inline std::expected<TFnCloseTrace, LoadError> ResolveCloseTrace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCloseTrace>(s_cache, ModuleName, "CloseTrace");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCloseTrace(std::uint64_t traceHandle) noexcept
{
    const auto fn = ResolveCloseTrace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceHandle);
}
/// @brief Dynamic wrapper for `ControlService` (ord=1030 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnControlService = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwControl, SERVICE_STATUS* serviceStatus);
[[nodiscard]] inline std::expected<TFnControlService, LoadError> ResolveControlService() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnControlService>(s_cache, ModuleName, "ControlService");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeControlService(SC_HANDLE hService, std::uint32_t dwControl, SERVICE_STATUS* serviceStatus) noexcept
{
    const auto fn = ResolveControlService();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwControl, serviceStatus);
}
/// @brief Dynamic wrapper for `ControlServiceExA` (ord=1031 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnControlServiceExA = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwControl, std::uint32_t dwInfoLevel, void* pControlParams);
[[nodiscard]] inline std::expected<TFnControlServiceExA, LoadError> ResolveControlServiceExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnControlServiceExA>(s_cache, ModuleName, "ControlServiceExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeControlServiceExA(SC_HANDLE hService, std::uint32_t dwControl, std::uint32_t dwInfoLevel, void* pControlParams) noexcept
{
    const auto fn = ResolveControlServiceExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwControl, dwInfoLevel, pControlParams);
}
/// @brief Dynamic wrapper for `ControlServiceExW` (ord=1032 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnControlServiceExW = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwControl, std::uint32_t dwInfoLevel, void* pControlParams);
[[nodiscard]] inline std::expected<TFnControlServiceExW, LoadError> ResolveControlServiceExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnControlServiceExW>(s_cache, ModuleName, "ControlServiceExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeControlServiceExW(SC_HANDLE hService, std::uint32_t dwControl, std::uint32_t dwInfoLevel, void* pControlParams) noexcept
{
    const auto fn = ResolveControlServiceExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwControl, dwInfoLevel, pControlParams);
}
/// @brief Dynamic wrapper for `ControlTraceA` (ord=1033 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnControlTraceA = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceId, const char* instanceName, void* properties, std::uint32_t controlCode);
[[nodiscard]] inline std::expected<TFnControlTraceA, LoadError> ResolveControlTraceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnControlTraceA>(s_cache, ModuleName, "ControlTraceA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeControlTraceA(std::uint64_t traceId, const char* instanceName, void* properties, std::uint32_t controlCode) noexcept
{
    const auto fn = ResolveControlTraceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, instanceName, properties, controlCode);
}
/// @brief Dynamic wrapper for `ControlTraceW` (ord=1034 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnControlTraceW = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceId, const wchar_t* instanceName, void* properties, std::uint32_t controlCode);
[[nodiscard]] inline std::expected<TFnControlTraceW, LoadError> ResolveControlTraceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnControlTraceW>(s_cache, ModuleName, "ControlTraceW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeControlTraceW(std::uint64_t traceId, const wchar_t* instanceName, void* properties, std::uint32_t controlCode) noexcept
{
    const auto fn = ResolveControlTraceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, instanceName, properties, controlCode);
}
/// @brief Dynamic wrapper for `ConvertSDToStringSDRootDomainW` (ord=1035 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnConvertSDToStringSDRootDomainW = std::uintptr_t(CBNT_WINAPI*)(void* sid, void* securityDescriptor, std::uintptr_t contextValue, std::uint32_t securityInformation, wchar_t** stringSecurityDescriptor, std::uint32_t* stringSecurityDescriptorLen);
[[nodiscard]] inline std::expected<TFnConvertSDToStringSDRootDomainW, LoadError> ResolveConvertSDToStringSDRootDomainW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertSDToStringSDRootDomainW>(s_cache, ModuleName, "ConvertSDToStringSDRootDomainW");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeConvertSDToStringSDRootDomainW(void* sid, void* securityDescriptor, std::uintptr_t contextValue, std::uint32_t securityInformation, wchar_t** stringSecurityDescriptor, std::uint32_t* stringSecurityDescriptorLen) noexcept
{
    const auto fn = ResolveConvertSDToStringSDRootDomainW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, securityDescriptor, contextValue, securityInformation, stringSecurityDescriptor, stringSecurityDescriptorLen);
}
/// @brief Dynamic wrapper for `ConvertSecurityDescriptorToStringSecurityDescriptorW` (ord=1036 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnConvertSecurityDescriptorToStringSecurityDescriptorW = std::int32_t(CBNT_WINAPI*)(void* securityDescriptor, std::uint32_t requestedStringSDRevision, std::uint32_t securityInformation, void* stringSecurityDescriptor, std::uint32_t* stringSecurityDescriptorLen);
[[nodiscard]] inline std::expected<TFnConvertSecurityDescriptorToStringSecurityDescriptorW, LoadError> ResolveConvertSecurityDescriptorToStringSecurityDescriptorW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertSecurityDescriptorToStringSecurityDescriptorW>(s_cache, ModuleName, "ConvertSecurityDescriptorToStringSecurityDescriptorW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertSecurityDescriptorToStringSecurityDescriptorW(void* securityDescriptor, std::uint32_t requestedStringSDRevision, std::uint32_t securityInformation, void* stringSecurityDescriptor, std::uint32_t* stringSecurityDescriptorLen) noexcept
{
    const auto fn = ResolveConvertSecurityDescriptorToStringSecurityDescriptorW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, requestedStringSDRevision, securityInformation, stringSecurityDescriptor, stringSecurityDescriptorLen);
}
/// @brief Dynamic wrapper for `ConvertSidToStringSidW` (ord=1037 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnConvertSidToStringSidW = std::int32_t(CBNT_WINAPI*)(void* sid, void* stringSid);
[[nodiscard]] inline std::expected<TFnConvertSidToStringSidW, LoadError> ResolveConvertSidToStringSidW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertSidToStringSidW>(s_cache, ModuleName, "ConvertSidToStringSidW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertSidToStringSidW(void* sid, void* stringSid) noexcept
{
    const auto fn = ResolveConvertSidToStringSidW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, stringSid);
}
/// @brief Dynamic wrapper for `ConvertStringSDToSDDomainA` (ord=1038 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnConvertStringSDToSDDomainA = std::int32_t(CBNT_WINAPI*)(void* sid, void* context, const char* sourceString, std::int32_t value, void* securityDescriptor, std::uint32_t* securityDescriptorSize);
[[nodiscard]] inline std::expected<TFnConvertStringSDToSDDomainA, LoadError> ResolveConvertStringSDToSDDomainA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertStringSDToSDDomainA>(s_cache, ModuleName, "ConvertStringSDToSDDomainA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertStringSDToSDDomainA(void* sid, void* context, const char* sourceString, std::int32_t value, void* securityDescriptor, std::uint32_t* securityDescriptorSize) noexcept
{
    const auto fn = ResolveConvertStringSDToSDDomainA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, context, sourceString, value, securityDescriptor, securityDescriptorSize);
}
/// @brief Dynamic wrapper for `ConvertStringSDToSDDomainW` (ord=1039 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnConvertStringSDToSDDomainW = std::int32_t(CBNT_WINAPI*)(void* sid, void* context, wchar_t* stringSecurityDescriptor, std::int32_t value, void* securityDescriptor, std::uint32_t* securityDescriptorSize);
[[nodiscard]] inline std::expected<TFnConvertStringSDToSDDomainW, LoadError> ResolveConvertStringSDToSDDomainW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertStringSDToSDDomainW>(s_cache, ModuleName, "ConvertStringSDToSDDomainW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertStringSDToSDDomainW(void* sid, void* context, wchar_t* stringSecurityDescriptor, std::int32_t value, void* securityDescriptor, std::uint32_t* securityDescriptorSize) noexcept
{
    const auto fn = ResolveConvertStringSDToSDDomainW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, context, stringSecurityDescriptor, value, securityDescriptor, securityDescriptorSize);
}
/// @brief Dynamic wrapper for `ConvertStringSDToSDRootDomainW` (ord=1040 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnConvertStringSDToSDRootDomainW = std::uintptr_t(CBNT_WINAPI*)(void* context, wchar_t* stringSecurityDescriptor, std::int32_t value, void* securityDescriptor, std::uint32_t* securityDescriptorSize);
[[nodiscard]] inline std::expected<TFnConvertStringSDToSDRootDomainW, LoadError> ResolveConvertStringSDToSDRootDomainW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertStringSDToSDRootDomainW>(s_cache, ModuleName, "ConvertStringSDToSDRootDomainW");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeConvertStringSDToSDRootDomainW(void* context, wchar_t* stringSecurityDescriptor, std::int32_t value, void* securityDescriptor, std::uint32_t* securityDescriptorSize) noexcept
{
    const auto fn = ResolveConvertStringSDToSDRootDomainW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, stringSecurityDescriptor, value, securityDescriptor, securityDescriptorSize);
}
/// @brief Dynamic wrapper for `ConvertStringSecurityDescriptorToSecurityDescriptorW` (ord=1041 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnConvertStringSecurityDescriptorToSecurityDescriptorW = std::int32_t(CBNT_WINAPI*)(const wchar_t* stringSecurityDescriptor, std::uint32_t stringSDRevision, void** securityDescriptor, std::uint32_t* securityDescriptorSize);
[[nodiscard]] inline std::expected<TFnConvertStringSecurityDescriptorToSecurityDescriptorW, LoadError> ResolveConvertStringSecurityDescriptorToSecurityDescriptorW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertStringSecurityDescriptorToSecurityDescriptorW>(s_cache, ModuleName, "ConvertStringSecurityDescriptorToSecurityDescriptorW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertStringSecurityDescriptorToSecurityDescriptorW(const wchar_t* stringSecurityDescriptor, std::uint32_t stringSDRevision, void** securityDescriptor, std::uint32_t* securityDescriptorSize) noexcept
{
    const auto fn = ResolveConvertStringSecurityDescriptorToSecurityDescriptorW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stringSecurityDescriptor, stringSDRevision, securityDescriptor, securityDescriptorSize);
}
/// @brief Dynamic wrapper for `ConvertStringSidToSidW` (ord=1042 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnConvertStringSidToSidW = std::int32_t(CBNT_WINAPI*)(const wchar_t* stringSid, void* sid);
[[nodiscard]] inline std::expected<TFnConvertStringSidToSidW, LoadError> ResolveConvertStringSidToSidW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertStringSidToSidW>(s_cache, ModuleName, "ConvertStringSidToSidW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertStringSidToSidW(const wchar_t* stringSid, void* sid) noexcept
{
    const auto fn = ResolveConvertStringSidToSidW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stringSid, sid);
}
/// @brief Dynamic wrapper for `CreateIsolatedProcess` (ord=1043 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCreateIsolatedProcess = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const std::uint16_t* inputWords3, wchar_t* wideBuffer, void* context, void* context2, void* context3);
[[nodiscard]] inline std::expected<TFnCreateIsolatedProcess, LoadError> ResolveCreateIsolatedProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateIsolatedProcess>(s_cache, ModuleName, "CreateIsolatedProcess");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateIsolatedProcess(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const std::uint16_t* inputWords3, wchar_t* wideBuffer, void* context, void* context2, void* context3) noexcept
{
    const auto fn = ResolveCreateIsolatedProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, inputWords2, inputWords3, wideBuffer, context, context2, context3);
}
/// @brief Dynamic wrapper for `CreateIsolationContainer` (ord=1044 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCreateIsolationContainer = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const std::uint16_t* inputWords3, void* context);
[[nodiscard]] inline std::expected<TFnCreateIsolationContainer, LoadError> ResolveCreateIsolationContainer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateIsolationContainer>(s_cache, ModuleName, "CreateIsolationContainer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateIsolationContainer(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const std::uint16_t* inputWords3, void* context) noexcept
{
    const auto fn = ResolveCreateIsolationContainer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, inputWords2, inputWords3, context);
}
/// @brief Dynamic wrapper for `CreateServiceA` (ord=1045 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=52B).
using TFnCreateServiceA = SC_HANDLE(CBNT_WINAPI*)(SC_HANDLE hSCManager, const char* serviceName, const char* displayName, std::uint32_t dwDesiredAccess, std::uint32_t dwServiceType, std::uint32_t dwStartType, std::uint32_t dwErrorControl, const char* binaryPathName, const char* loadOrderGroup, std::uint32_t* tagId, const char* dependencies, const char* serviceStartName, const char* password);
[[nodiscard]] inline std::expected<TFnCreateServiceA, LoadError> ResolveCreateServiceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateServiceA>(s_cache, ModuleName, "CreateServiceA");
}
[[nodiscard]] inline std::expected<SC_HANDLE, LoadError> InvokeCreateServiceA(SC_HANDLE hSCManager, const char* serviceName, const char* displayName, std::uint32_t dwDesiredAccess, std::uint32_t dwServiceType, std::uint32_t dwStartType, std::uint32_t dwErrorControl, const char* binaryPathName, const char* loadOrderGroup, std::uint32_t* tagId, const char* dependencies, const char* serviceStartName, const char* password) noexcept
{
    const auto fn = ResolveCreateServiceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager, serviceName, displayName, dwDesiredAccess, dwServiceType, dwStartType, dwErrorControl, binaryPathName, loadOrderGroup, tagId, dependencies, serviceStartName, password);
}
/// @brief Dynamic wrapper for `CreateServiceEx` (ord=1046 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=56B).
using TFnCreateServiceEx = std::int32_t(CBNT_WINAPI*)(void* contextHandle, const wchar_t* serviceName, const wchar_t* displayName, std::uint32_t dwDesiredAccess, std::uint32_t dwServiceType, std::uint32_t dwStartType, std::uint32_t dwErrorControl, const wchar_t* binaryPathName, const wchar_t* loadOrderGroup, std::uint32_t* tagId, wchar_t* dependencies, const wchar_t* serviceStartName, const wchar_t* hMem, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnCreateServiceEx, LoadError> ResolveCreateServiceEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateServiceEx>(s_cache, ModuleName, "CreateServiceEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateServiceEx(void* contextHandle, const wchar_t* serviceName, const wchar_t* displayName, std::uint32_t dwDesiredAccess, std::uint32_t dwServiceType, std::uint32_t dwStartType, std::uint32_t dwErrorControl, const wchar_t* binaryPathName, const wchar_t* loadOrderGroup, std::uint32_t* tagId, wchar_t* dependencies, const wchar_t* serviceStartName, const wchar_t* hMem, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveCreateServiceEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextHandle, serviceName, displayName, dwDesiredAccess, dwServiceType, dwStartType, dwErrorControl, binaryPathName, loadOrderGroup, tagId, dependencies, serviceStartName, hMem, contextValue);
}
/// @brief Dynamic wrapper for `CreateServiceW` (ord=1047 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=52B).
using TFnCreateServiceW = SC_HANDLE(CBNT_WINAPI*)(SC_HANDLE hSCManager, const wchar_t* serviceName, const wchar_t* displayName, std::uint32_t dwDesiredAccess, std::uint32_t dwServiceType, std::uint32_t dwStartType, std::uint32_t dwErrorControl, const wchar_t* binaryPathName, const wchar_t* loadOrderGroup, std::uint32_t* tagId, const wchar_t* dependencies, const wchar_t* serviceStartName, const wchar_t* password);
[[nodiscard]] inline std::expected<TFnCreateServiceW, LoadError> ResolveCreateServiceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateServiceW>(s_cache, ModuleName, "CreateServiceW");
}
[[nodiscard]] inline std::expected<SC_HANDLE, LoadError> InvokeCreateServiceW(SC_HANDLE hSCManager, const wchar_t* serviceName, const wchar_t* displayName, std::uint32_t dwDesiredAccess, std::uint32_t dwServiceType, std::uint32_t dwStartType, std::uint32_t dwErrorControl, const wchar_t* binaryPathName, const wchar_t* loadOrderGroup, std::uint32_t* tagId, const wchar_t* dependencies, const wchar_t* serviceStartName, const wchar_t* password) noexcept
{
    const auto fn = ResolveCreateServiceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager, serviceName, displayName, dwDesiredAccess, dwServiceType, dwStartType, dwErrorControl, binaryPathName, loadOrderGroup, tagId, dependencies, serviceStartName, password);
}
/// @brief Dynamic wrapper for `CredBackupCredentials` (ord=1048 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCredBackupCredentials = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const char* sourceString, HLOCAL hMem, std::size_t size, char ch);
[[nodiscard]] inline std::expected<TFnCredBackupCredentials, LoadError> ResolveCredBackupCredentials() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredBackupCredentials>(s_cache, ModuleName, "CredBackupCredentials");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredBackupCredentials(std::uintptr_t contextValue, const char* sourceString, HLOCAL hMem, std::size_t size, char ch) noexcept
{
    const auto fn = ResolveCredBackupCredentials();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, sourceString, hMem, size, ch);
}
/// @brief Dynamic wrapper for `CredDeleteA` (ord=1049 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCredDeleteA = std::int32_t(CBNT_WINAPI*)(const char* targetName, std::uint32_t type, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCredDeleteA, LoadError> ResolveCredDeleteA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredDeleteA>(s_cache, ModuleName, "CredDeleteA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredDeleteA(const char* targetName, std::uint32_t type, std::uint32_t flags) noexcept
{
    const auto fn = ResolveCredDeleteA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetName, type, flags);
}
/// @brief Dynamic wrapper for `CredDeleteW` (ord=1050 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCredDeleteW = std::int32_t(CBNT_WINAPI*)(const wchar_t* targetName, std::uint32_t type, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCredDeleteW, LoadError> ResolveCredDeleteW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredDeleteW>(s_cache, ModuleName, "CredDeleteW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredDeleteW(const wchar_t* targetName, std::uint32_t type, std::uint32_t flags) noexcept
{
    const auto fn = ResolveCredDeleteW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetName, type, flags);
}
/// @brief Dynamic wrapper for `CredEncryptAndMarshalBinaryBlob` (ord=1051 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnCredEncryptAndMarshalBinaryBlob = std::int32_t(CBNT_WINAPI*)(wchar_t* src, wchar_t* pszCredentials, void* context);
[[nodiscard]] inline std::expected<TFnCredEncryptAndMarshalBinaryBlob, LoadError> ResolveCredEncryptAndMarshalBinaryBlob() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredEncryptAndMarshalBinaryBlob>(s_cache, ModuleName, "CredEncryptAndMarshalBinaryBlob");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredEncryptAndMarshalBinaryBlob(wchar_t* src, wchar_t* pszCredentials, void* context) noexcept
{
    const auto fn = ResolveCredEncryptAndMarshalBinaryBlob();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(src, pszCredentials, context);
}
/// @brief Dynamic wrapper for `CredEnumerateA` (ord=1052 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCredEnumerateA = std::int32_t(CBNT_WINAPI*)(const char* filter, std::uint32_t flags, std::uint32_t* count, void** credential);
[[nodiscard]] inline std::expected<TFnCredEnumerateA, LoadError> ResolveCredEnumerateA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredEnumerateA>(s_cache, ModuleName, "CredEnumerateA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredEnumerateA(const char* filter, std::uint32_t flags, std::uint32_t* count, void** credential) noexcept
{
    const auto fn = ResolveCredEnumerateA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(filter, flags, count, credential);
}
/// @brief Dynamic wrapper for `CredEnumerateW` (ord=1053 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCredEnumerateW = std::int32_t(CBNT_WINAPI*)(const wchar_t* filter, std::uint32_t flags, std::uint32_t* count, void** credential);
[[nodiscard]] inline std::expected<TFnCredEnumerateW, LoadError> ResolveCredEnumerateW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredEnumerateW>(s_cache, ModuleName, "CredEnumerateW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredEnumerateW(const wchar_t* filter, std::uint32_t flags, std::uint32_t* count, void** credential) noexcept
{
    const auto fn = ResolveCredEnumerateW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(filter, flags, count, credential);
}
/// @brief Dynamic wrapper for `CredFindBestCredentialA` (ord=1054 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCredFindBestCredentialA = std::int32_t(CBNT_WINAPI*)(const char* targetName, std::uint32_t type, std::uint32_t flags, void* credential);
[[nodiscard]] inline std::expected<TFnCredFindBestCredentialA, LoadError> ResolveCredFindBestCredentialA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredFindBestCredentialA>(s_cache, ModuleName, "CredFindBestCredentialA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredFindBestCredentialA(const char* targetName, std::uint32_t type, std::uint32_t flags, void* credential) noexcept
{
    const auto fn = ResolveCredFindBestCredentialA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetName, type, flags, credential);
}
/// @brief Dynamic wrapper for `CredFindBestCredentialW` (ord=1055 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCredFindBestCredentialW = std::int32_t(CBNT_WINAPI*)(const wchar_t* targetName, std::uint32_t type, std::uint32_t flags, void* credential);
[[nodiscard]] inline std::expected<TFnCredFindBestCredentialW, LoadError> ResolveCredFindBestCredentialW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredFindBestCredentialW>(s_cache, ModuleName, "CredFindBestCredentialW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredFindBestCredentialW(const wchar_t* targetName, std::uint32_t type, std::uint32_t flags, void* credential) noexcept
{
    const auto fn = ResolveCredFindBestCredentialW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetName, type, flags, credential);
}
/// @brief Dynamic wrapper for `CredFree` (ord=1056 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCredFree = void(CBNT_WINAPI*)(void* buffer);
[[nodiscard]] inline std::expected<TFnCredFree, LoadError> ResolveCredFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredFree>(s_cache, ModuleName, "CredFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCredFree(void* buffer) noexcept
{
    const auto fn = ResolveCredFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(buffer);
    return {};
}
/// @brief Dynamic wrapper for `CredGetSessionTypes` (ord=1057 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCredGetSessionTypes = std::int32_t(CBNT_WINAPI*)(std::uint32_t maximumPersistCount, std::uint32_t* maximumPersist);
[[nodiscard]] inline std::expected<TFnCredGetSessionTypes, LoadError> ResolveCredGetSessionTypes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredGetSessionTypes>(s_cache, ModuleName, "CredGetSessionTypes");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredGetSessionTypes(std::uint32_t maximumPersistCount, std::uint32_t* maximumPersist) noexcept
{
    const auto fn = ResolveCredGetSessionTypes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(maximumPersistCount, maximumPersist);
}
/// @brief Dynamic wrapper for `CredGetTargetInfoA` (ord=1058 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCredGetTargetInfoA = std::int32_t(CBNT_WINAPI*)(const char* targetName, std::uint32_t flags, void* targetInfo);
[[nodiscard]] inline std::expected<TFnCredGetTargetInfoA, LoadError> ResolveCredGetTargetInfoA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredGetTargetInfoA>(s_cache, ModuleName, "CredGetTargetInfoA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredGetTargetInfoA(const char* targetName, std::uint32_t flags, void* targetInfo) noexcept
{
    const auto fn = ResolveCredGetTargetInfoA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetName, flags, targetInfo);
}
/// @brief Dynamic wrapper for `CredGetTargetInfoW` (ord=1059 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCredGetTargetInfoW = std::int32_t(CBNT_WINAPI*)(const wchar_t* targetName, std::uint32_t flags, void* targetInfo);
[[nodiscard]] inline std::expected<TFnCredGetTargetInfoW, LoadError> ResolveCredGetTargetInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredGetTargetInfoW>(s_cache, ModuleName, "CredGetTargetInfoW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredGetTargetInfoW(const wchar_t* targetName, std::uint32_t flags, void* targetInfo) noexcept
{
    const auto fn = ResolveCredGetTargetInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetName, flags, targetInfo);
}
/// @brief Dynamic wrapper for `CredIsMarshaledCredentialW` (ord=1060 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCredIsMarshaledCredentialW = std::int32_t(CBNT_WINAPI*)(const wchar_t* marshaledCredential);
[[nodiscard]] inline std::expected<TFnCredIsMarshaledCredentialW, LoadError> ResolveCredIsMarshaledCredentialW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredIsMarshaledCredentialW>(s_cache, ModuleName, "CredIsMarshaledCredentialW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredIsMarshaledCredentialW(const wchar_t* marshaledCredential) noexcept
{
    const auto fn = ResolveCredIsMarshaledCredentialW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(marshaledCredential);
}
/// @brief Dynamic wrapper for `CredIsProtectedA` (ord=1061 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCredIsProtectedA = std::int32_t(CBNT_WINAPI*)(char* pszProtectedCredentials, void* pProtectionType);
[[nodiscard]] inline std::expected<TFnCredIsProtectedA, LoadError> ResolveCredIsProtectedA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredIsProtectedA>(s_cache, ModuleName, "CredIsProtectedA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredIsProtectedA(char* pszProtectedCredentials, void* pProtectionType) noexcept
{
    const auto fn = ResolveCredIsProtectedA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszProtectedCredentials, pProtectionType);
}
/// @brief Dynamic wrapper for `CredIsProtectedW` (ord=1062 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCredIsProtectedW = std::int32_t(CBNT_WINAPI*)(wchar_t* pszProtectedCredentials, void* pProtectionType);
[[nodiscard]] inline std::expected<TFnCredIsProtectedW, LoadError> ResolveCredIsProtectedW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredIsProtectedW>(s_cache, ModuleName, "CredIsProtectedW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredIsProtectedW(wchar_t* pszProtectedCredentials, void* pProtectionType) noexcept
{
    const auto fn = ResolveCredIsProtectedW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszProtectedCredentials, pProtectionType);
}
/// @brief Dynamic wrapper for `CredMarshalCredentialA` (ord=1063 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCredMarshalCredentialA = std::int32_t(CBNT_WINAPI*)(std::uint32_t credType, void* credential, char** marshaledCredential);
[[nodiscard]] inline std::expected<TFnCredMarshalCredentialA, LoadError> ResolveCredMarshalCredentialA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredMarshalCredentialA>(s_cache, ModuleName, "CredMarshalCredentialA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredMarshalCredentialA(std::uint32_t credType, void* credential, char** marshaledCredential) noexcept
{
    const auto fn = ResolveCredMarshalCredentialA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(credType, credential, marshaledCredential);
}
/// @brief Dynamic wrapper for `CredMarshalCredentialW` (ord=1064 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCredMarshalCredentialW = std::int32_t(CBNT_WINAPI*)(std::uint32_t credType, void* credential, wchar_t** marshaledCredential);
[[nodiscard]] inline std::expected<TFnCredMarshalCredentialW, LoadError> ResolveCredMarshalCredentialW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredMarshalCredentialW>(s_cache, ModuleName, "CredMarshalCredentialW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredMarshalCredentialW(std::uint32_t credType, void* credential, wchar_t** marshaledCredential) noexcept
{
    const auto fn = ResolveCredMarshalCredentialW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(credType, credential, marshaledCredential);
}
/// @brief Dynamic wrapper for `CredParseUserNameWithType` (ord=1065 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCredParseUserNameWithType = std::int32_t(CBNT_WINAPI*)(const wchar_t* sourceString, void* destinationString, void* context, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnCredParseUserNameWithType, LoadError> ResolveCredParseUserNameWithType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredParseUserNameWithType>(s_cache, ModuleName, "CredParseUserNameWithType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredParseUserNameWithType(const wchar_t* sourceString, void* destinationString, void* context, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveCredParseUserNameWithType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceString, destinationString, context, outInt);
}
/// @brief Dynamic wrapper for `CredProfileLoaded` (ord=1066 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnCredProfileLoaded = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCredProfileLoaded, LoadError> ResolveCredProfileLoaded() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredProfileLoaded>(s_cache, ModuleName, "CredProfileLoaded");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredProfileLoaded() noexcept
{
    const auto fn = ResolveCredProfileLoaded();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief RSDS sechost.pdb CredProfileLoadedEx + SysWOW64 ret 4 (4B stdcall). (ord=1067 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnCredProfileLoadedEx = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCredProfileLoadedEx, LoadError> ResolveCredProfileLoadedEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredProfileLoadedEx>(s_cache, ModuleName, "CredProfileLoadedEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCredProfileLoadedEx(std::uint32_t flags) noexcept
{
    const auto fn = ResolveCredProfileLoadedEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Dynamic wrapper for `CredProfileUnloaded` (ord=1068 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnCredProfileUnloaded = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCredProfileUnloaded, LoadError> ResolveCredProfileUnloaded() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredProfileUnloaded>(s_cache, ModuleName, "CredProfileUnloaded");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredProfileUnloaded() noexcept
{
    const auto fn = ResolveCredProfileUnloaded();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `CredProtectA` (ord=1069 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCredProtectA = std::int32_t(CBNT_WINAPI*)(std::int32_t fAsSelf, char* pszCredentials, std::uint32_t cchCredentials, char* pszProtectedCredentials, std::uint32_t* pcchMaxChars, void* protectionType);
[[nodiscard]] inline std::expected<TFnCredProtectA, LoadError> ResolveCredProtectA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredProtectA>(s_cache, ModuleName, "CredProtectA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredProtectA(std::int32_t fAsSelf, char* pszCredentials, std::uint32_t cchCredentials, char* pszProtectedCredentials, std::uint32_t* pcchMaxChars, void* protectionType) noexcept
{
    const auto fn = ResolveCredProtectA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fAsSelf, pszCredentials, cchCredentials, pszProtectedCredentials, pcchMaxChars, protectionType);
}
/// @brief Dynamic wrapper for `CredProtectEx` (ord=1070 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCredProtectEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, wchar_t* pszCredentials, std::uint32_t cchCredentials, wchar_t* pszProtectedCredentials, std::uint32_t* pcchMaxChars, void* protectionType);
[[nodiscard]] inline std::expected<TFnCredProtectEx, LoadError> ResolveCredProtectEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredProtectEx>(s_cache, ModuleName, "CredProtectEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredProtectEx(std::uint32_t flags, wchar_t* pszCredentials, std::uint32_t cchCredentials, wchar_t* pszProtectedCredentials, std::uint32_t* pcchMaxChars, void* protectionType) noexcept
{
    const auto fn = ResolveCredProtectEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, pszCredentials, cchCredentials, pszProtectedCredentials, pcchMaxChars, protectionType);
}
/// @brief Dynamic wrapper for `CredProtectW` (ord=1071 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCredProtectW = std::int32_t(CBNT_WINAPI*)(std::int32_t fAsSelf, wchar_t* pszCredentials, std::uint32_t cchCredentials, wchar_t* pszProtectedCredentials, std::uint32_t* pcchMaxChars, void* protectionType);
[[nodiscard]] inline std::expected<TFnCredProtectW, LoadError> ResolveCredProtectW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredProtectW>(s_cache, ModuleName, "CredProtectW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredProtectW(std::int32_t fAsSelf, wchar_t* pszCredentials, std::uint32_t cchCredentials, wchar_t* pszProtectedCredentials, std::uint32_t* pcchMaxChars, void* protectionType) noexcept
{
    const auto fn = ResolveCredProtectW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fAsSelf, pszCredentials, cchCredentials, pszProtectedCredentials, pcchMaxChars, protectionType);
}
/// @brief Dynamic wrapper for `CredReadA` (ord=1072 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCredReadA = std::int32_t(CBNT_WINAPI*)(const char* targetName, std::uint32_t type, std::uint32_t flags, void* credential);
[[nodiscard]] inline std::expected<TFnCredReadA, LoadError> ResolveCredReadA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredReadA>(s_cache, ModuleName, "CredReadA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredReadA(const char* targetName, std::uint32_t type, std::uint32_t flags, void* credential) noexcept
{
    const auto fn = ResolveCredReadA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetName, type, flags, credential);
}
/// @brief Dynamic wrapper for `CredReadByTokenHandle` (ord=1073 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCredReadByTokenHandle = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const char* sourceString, std::int32_t value, std::int32_t value2, void* credential);
[[nodiscard]] inline std::expected<TFnCredReadByTokenHandle, LoadError> ResolveCredReadByTokenHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredReadByTokenHandle>(s_cache, ModuleName, "CredReadByTokenHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredReadByTokenHandle(std::uintptr_t contextValue, const char* sourceString, std::int32_t value, std::int32_t value2, void* credential) noexcept
{
    const auto fn = ResolveCredReadByTokenHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, sourceString, value, value2, credential);
}
/// @brief Dynamic wrapper for `CredReadDomainCredentialsA` (ord=1074 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCredReadDomainCredentialsA = std::int32_t(CBNT_WINAPI*)(const void* targetInfo, std::uint32_t flags, std::uint32_t* count, void** credential);
[[nodiscard]] inline std::expected<TFnCredReadDomainCredentialsA, LoadError> ResolveCredReadDomainCredentialsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredReadDomainCredentialsA>(s_cache, ModuleName, "CredReadDomainCredentialsA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredReadDomainCredentialsA(const void* targetInfo, std::uint32_t flags, std::uint32_t* count, void** credential) noexcept
{
    const auto fn = ResolveCredReadDomainCredentialsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetInfo, flags, count, credential);
}
/// @brief Dynamic wrapper for `CredReadDomainCredentialsW` (ord=1075 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCredReadDomainCredentialsW = std::int32_t(CBNT_WINAPI*)(const void* targetInfo, std::uint32_t flags, std::uint32_t* count, void** credential);
[[nodiscard]] inline std::expected<TFnCredReadDomainCredentialsW, LoadError> ResolveCredReadDomainCredentialsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredReadDomainCredentialsW>(s_cache, ModuleName, "CredReadDomainCredentialsW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredReadDomainCredentialsW(const void* targetInfo, std::uint32_t flags, std::uint32_t* count, void** credential) noexcept
{
    const auto fn = ResolveCredReadDomainCredentialsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetInfo, flags, count, credential);
}
/// @brief Dynamic wrapper for `CredReadW` (ord=1076 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCredReadW = std::int32_t(CBNT_WINAPI*)(const wchar_t* targetName, std::uint32_t type, std::uint32_t flags, void* credential);
[[nodiscard]] inline std::expected<TFnCredReadW, LoadError> ResolveCredReadW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredReadW>(s_cache, ModuleName, "CredReadW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredReadW(const wchar_t* targetName, std::uint32_t type, std::uint32_t flags, void* credential) noexcept
{
    const auto fn = ResolveCredReadW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetName, type, flags, credential);
}
/// @brief Dynamic wrapper for `CredRestoreCredentials` (ord=1077 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCredRestoreCredentials = std::int32_t(CBNT_WINAPI*)(const char* sourceString, HLOCAL hMem, std::size_t size, char ch);
[[nodiscard]] inline std::expected<TFnCredRestoreCredentials, LoadError> ResolveCredRestoreCredentials() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredRestoreCredentials>(s_cache, ModuleName, "CredRestoreCredentials");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredRestoreCredentials(const char* sourceString, HLOCAL hMem, std::size_t size, char ch) noexcept
{
    const auto fn = ResolveCredRestoreCredentials();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceString, hMem, size, ch);
}
/// @brief Dynamic wrapper for `CredUnmarshalCredentialA` (ord=1078 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCredUnmarshalCredentialA = std::int32_t(CBNT_WINAPI*)(const char* marshaledCredential, const void* credType, void** credential);
[[nodiscard]] inline std::expected<TFnCredUnmarshalCredentialA, LoadError> ResolveCredUnmarshalCredentialA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredUnmarshalCredentialA>(s_cache, ModuleName, "CredUnmarshalCredentialA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredUnmarshalCredentialA(const char* marshaledCredential, const void* credType, void** credential) noexcept
{
    const auto fn = ResolveCredUnmarshalCredentialA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(marshaledCredential, credType, credential);
}
/// @brief Dynamic wrapper for `CredUnmarshalCredentialW` (ord=1079 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCredUnmarshalCredentialW = std::int32_t(CBNT_WINAPI*)(const wchar_t* marshaledCredential, const void* credType, void** credential);
[[nodiscard]] inline std::expected<TFnCredUnmarshalCredentialW, LoadError> ResolveCredUnmarshalCredentialW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredUnmarshalCredentialW>(s_cache, ModuleName, "CredUnmarshalCredentialW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredUnmarshalCredentialW(const wchar_t* marshaledCredential, const void* credType, void** credential) noexcept
{
    const auto fn = ResolveCredUnmarshalCredentialW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(marshaledCredential, credType, credential);
}
/// @brief Dynamic wrapper for `CredUnprotectA` (ord=1080 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCredUnprotectA = std::int32_t(CBNT_WINAPI*)(std::int32_t fAsSelf, char* pszProtectedCredentials, std::uint32_t cchProtectedCredentials, char* pszCredentials, std::uint32_t* pcchMaxChars);
[[nodiscard]] inline std::expected<TFnCredUnprotectA, LoadError> ResolveCredUnprotectA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredUnprotectA>(s_cache, ModuleName, "CredUnprotectA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredUnprotectA(std::int32_t fAsSelf, char* pszProtectedCredentials, std::uint32_t cchProtectedCredentials, char* pszCredentials, std::uint32_t* pcchMaxChars) noexcept
{
    const auto fn = ResolveCredUnprotectA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fAsSelf, pszProtectedCredentials, cchProtectedCredentials, pszCredentials, pcchMaxChars);
}
/// @brief Dynamic wrapper for `CredUnprotectEx` (ord=1081 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCredUnprotectEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, wchar_t* pszProtectedCredentials, std::uint32_t cchProtectedCredentials, wchar_t* pszCredentials, std::uint32_t* pcchMaxChars);
[[nodiscard]] inline std::expected<TFnCredUnprotectEx, LoadError> ResolveCredUnprotectEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredUnprotectEx>(s_cache, ModuleName, "CredUnprotectEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredUnprotectEx(std::uint32_t flags, wchar_t* pszProtectedCredentials, std::uint32_t cchProtectedCredentials, wchar_t* pszCredentials, std::uint32_t* pcchMaxChars) noexcept
{
    const auto fn = ResolveCredUnprotectEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, pszProtectedCredentials, cchProtectedCredentials, pszCredentials, pcchMaxChars);
}
/// @brief Dynamic wrapper for `CredUnprotectW` (ord=1082 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCredUnprotectW = std::int32_t(CBNT_WINAPI*)(std::int32_t fAsSelf, wchar_t* pszProtectedCredentials, std::uint32_t cchProtectedCredentials, wchar_t* pszCredentials, std::uint32_t* pcchMaxChars);
[[nodiscard]] inline std::expected<TFnCredUnprotectW, LoadError> ResolveCredUnprotectW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredUnprotectW>(s_cache, ModuleName, "CredUnprotectW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredUnprotectW(std::int32_t fAsSelf, wchar_t* pszProtectedCredentials, std::uint32_t cchProtectedCredentials, wchar_t* pszCredentials, std::uint32_t* pcchMaxChars) noexcept
{
    const auto fn = ResolveCredUnprotectW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fAsSelf, pszProtectedCredentials, cchProtectedCredentials, pszCredentials, pcchMaxChars);
}
/// @brief Dynamic wrapper for `CredWriteA` (ord=1083 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCredWriteA = std::int32_t(CBNT_WINAPI*)(const void* credential, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCredWriteA, LoadError> ResolveCredWriteA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredWriteA>(s_cache, ModuleName, "CredWriteA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredWriteA(const void* credential, std::uint32_t flags) noexcept
{
    const auto fn = ResolveCredWriteA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(credential, flags);
}
/// @brief Dynamic wrapper for `CredWriteDomainCredentialsA` (ord=1084 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCredWriteDomainCredentialsA = std::int32_t(CBNT_WINAPI*)(const void* targetInfo, const void* credential, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCredWriteDomainCredentialsA, LoadError> ResolveCredWriteDomainCredentialsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredWriteDomainCredentialsA>(s_cache, ModuleName, "CredWriteDomainCredentialsA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredWriteDomainCredentialsA(const void* targetInfo, const void* credential, std::uint32_t flags) noexcept
{
    const auto fn = ResolveCredWriteDomainCredentialsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetInfo, credential, flags);
}
/// @brief Dynamic wrapper for `CredWriteDomainCredentialsW` (ord=1085 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCredWriteDomainCredentialsW = std::int32_t(CBNT_WINAPI*)(const void* targetInfo, const void* credential, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCredWriteDomainCredentialsW, LoadError> ResolveCredWriteDomainCredentialsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredWriteDomainCredentialsW>(s_cache, ModuleName, "CredWriteDomainCredentialsW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredWriteDomainCredentialsW(const void* targetInfo, const void* credential, std::uint32_t flags) noexcept
{
    const auto fn = ResolveCredWriteDomainCredentialsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetInfo, credential, flags);
}
/// @brief Dynamic wrapper for `CredWriteW` (ord=1086 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCredWriteW = std::int32_t(CBNT_WINAPI*)(const void* credential, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCredWriteW, LoadError> ResolveCredWriteW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredWriteW>(s_cache, ModuleName, "CredWriteW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredWriteW(const void* credential, std::uint32_t flags) noexcept
{
    const auto fn = ResolveCredWriteW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(credential, flags);
}
/// @brief Dynamic wrapper for `CredpConvertCredential` (ord=1087 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCredpConvertCredential = std::uint32_t(CBNT_WINAPI*)(std::int32_t value, std::int32_t value2, const void* inputBuffer, void* credential);
[[nodiscard]] inline std::expected<TFnCredpConvertCredential, LoadError> ResolveCredpConvertCredential() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredpConvertCredential>(s_cache, ModuleName, "CredpConvertCredential");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCredpConvertCredential(std::int32_t value, std::int32_t value2, const void* inputBuffer, void* credential) noexcept
{
    const auto fn = ResolveCredpConvertCredential();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, value2, inputBuffer, credential);
}
/// @brief Dynamic wrapper for `CredpConvertOneCredentialSize` (ord=1088 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCredpConvertOneCredentialSize = std::size_t(CBNT_WINAPI*)(std::int32_t value, const void* inputBuffer);
[[nodiscard]] inline std::expected<TFnCredpConvertOneCredentialSize, LoadError> ResolveCredpConvertOneCredentialSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredpConvertOneCredentialSize>(s_cache, ModuleName, "CredpConvertOneCredentialSize");
}
[[nodiscard]] inline std::expected<std::size_t, LoadError> InvokeCredpConvertOneCredentialSize(std::int32_t value, const void* inputBuffer) noexcept
{
    const auto fn = ResolveCredpConvertOneCredentialSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, inputBuffer);
}
/// @brief Dynamic wrapper for `CredpConvertTargetInfo` (ord=1089 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCredpConvertTargetInfo = std::uint32_t(CBNT_WINAPI*)(std::int32_t value, const void* inputBuffer, void* targetInfo, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnCredpConvertTargetInfo, LoadError> ResolveCredpConvertTargetInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredpConvertTargetInfo>(s_cache, ModuleName, "CredpConvertTargetInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCredpConvertTargetInfo(std::int32_t value, const void* inputBuffer, void* targetInfo, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveCredpConvertTargetInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, inputBuffer, targetInfo, outValue);
}
/// @brief Dynamic wrapper for `CredpDecodeCredential` (ord=1090 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCredpDecodeCredential = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnCredpDecodeCredential, LoadError> ResolveCredpDecodeCredential() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredpDecodeCredential>(s_cache, ModuleName, "CredpDecodeCredential");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredpDecodeCredential(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveCredpDecodeCredential();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `CredpEncodeCredential` (ord=1091 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnCredpEncodeCredential = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnCredpEncodeCredential, LoadError> ResolveCredpEncodeCredential() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredpEncodeCredential>(s_cache, ModuleName, "CredpEncodeCredential");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeCredpEncodeCredential(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveCredpEncodeCredential();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `CredpEncodeSecret` (ord=1092 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCredpEncodeSecret = std::int32_t(CBNT_WINAPI*)(std::int32_t value, void* src, std::size_t size, void* context, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnCredpEncodeSecret, LoadError> ResolveCredpEncodeSecret() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredpEncodeSecret>(s_cache, ModuleName, "CredpEncodeSecret");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredpEncodeSecret(std::int32_t value, void* src, std::size_t size, void* context, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveCredpEncodeSecret();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, src, size, context, outValue);
}
/// @brief Dynamic wrapper for `DecodeAttributeName` (ord=1093 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDecodeAttributeName = std::uint32_t(CBNT_WINAPI*)(wchar_t* string1, std::uint32_t flags, void* context);
[[nodiscard]] inline std::expected<TFnDecodeAttributeName, LoadError> ResolveDecodeAttributeName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDecodeAttributeName>(s_cache, ModuleName, "DecodeAttributeName");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDecodeAttributeName(wchar_t* string1, std::uint32_t flags, void* context) noexcept
{
    const auto fn = ResolveDecodeAttributeName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, flags, context);
}
/// @brief Dynamic wrapper for `DeleteIsolationContainer` (ord=1094 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDeleteIsolationContainer = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const std::uint16_t* inputWords3);
[[nodiscard]] inline std::expected<TFnDeleteIsolationContainer, LoadError> ResolveDeleteIsolationContainer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDeleteIsolationContainer>(s_cache, ModuleName, "DeleteIsolationContainer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDeleteIsolationContainer(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const std::uint16_t* inputWords3) noexcept
{
    const auto fn = ResolveDeleteIsolationContainer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, inputWords2, inputWords3);
}
/// @brief Dynamic wrapper for `DeleteService` (ord=1095 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDeleteService = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService);
[[nodiscard]] inline std::expected<TFnDeleteService, LoadError> ResolveDeleteService() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDeleteService>(s_cache, ModuleName, "DeleteService");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDeleteService(SC_HANDLE hService) noexcept
{
    const auto fn = ResolveDeleteService();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService);
}
/// @brief Dynamic wrapper for `EnableTraceEx2` (ord=1096 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnEnableTraceEx2 = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceId, const GUID* providerId, std::uint32_t controlCode, std::uint8_t level, std::uint64_t matchAnyKeyword, std::uint64_t matchAllKeyword, std::uint32_t timeout, void* enableParameters);
[[nodiscard]] inline std::expected<TFnEnableTraceEx2, LoadError> ResolveEnableTraceEx2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnableTraceEx2>(s_cache, ModuleName, "EnableTraceEx2");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEnableTraceEx2(std::uint64_t traceId, const GUID* providerId, std::uint32_t controlCode, std::uint8_t level, std::uint64_t matchAnyKeyword, std::uint64_t matchAllKeyword, std::uint32_t timeout, void* enableParameters) noexcept
{
    const auto fn = ResolveEnableTraceEx2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, providerId, controlCode, level, matchAnyKeyword, matchAllKeyword, timeout, enableParameters);
}
/// @brief Dynamic wrapper for `EncodeAttributeName` (ord=1097 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnEncodeAttributeName = std::uint32_t(CBNT_WINAPI*)(std::uint16_t* outputWords, std::size_t count, void* context);
[[nodiscard]] inline std::expected<TFnEncodeAttributeName, LoadError> ResolveEncodeAttributeName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEncodeAttributeName>(s_cache, ModuleName, "EncodeAttributeName");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEncodeAttributeName(std::uint16_t* outputWords, std::size_t count, void* context) noexcept
{
    const auto fn = ResolveEncodeAttributeName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputWords, count, context);
}
/// @brief Dynamic wrapper for `EnumDependentServicesW` (ord=1098 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnEnumDependentServicesW = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwServiceState, ENUM_SERVICE_STATUSW* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, std::uint32_t* servicesReturned);
[[nodiscard]] inline std::expected<TFnEnumDependentServicesW, LoadError> ResolveEnumDependentServicesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumDependentServicesW>(s_cache, ModuleName, "EnumDependentServicesW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnumDependentServicesW(SC_HANDLE hService, std::uint32_t dwServiceState, ENUM_SERVICE_STATUSW* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, std::uint32_t* servicesReturned) noexcept
{
    const auto fn = ResolveEnumDependentServicesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwServiceState, services, cbBufSize, pcbBytesNeeded, servicesReturned);
}
/// @brief Dynamic wrapper for `EnumServicesStatusExW` (ord=1099 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnEnumServicesStatusExW = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hSCManager, std::uint32_t infoLevel, std::uint32_t dwServiceType, std::uint32_t dwServiceState, std::uint8_t* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, std::uint32_t* servicesReturned, std::uint32_t* resumeHandle, const wchar_t* pszGroupName);
[[nodiscard]] inline std::expected<TFnEnumServicesStatusExW, LoadError> ResolveEnumServicesStatusExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumServicesStatusExW>(s_cache, ModuleName, "EnumServicesStatusExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnumServicesStatusExW(SC_HANDLE hSCManager, std::uint32_t infoLevel, std::uint32_t dwServiceType, std::uint32_t dwServiceState, std::uint8_t* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, std::uint32_t* servicesReturned, std::uint32_t* resumeHandle, const wchar_t* pszGroupName) noexcept
{
    const auto fn = ResolveEnumServicesStatusExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager, infoLevel, dwServiceType, dwServiceState, services, cbBufSize, pcbBytesNeeded, servicesReturned, resumeHandle, pszGroupName);
}
/// @brief Dynamic wrapper for `EnumerateIdentityProviders` (ord=1100 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnEnumerateIdentityProviders = std::int32_t(CBNT_WINAPI*)(std::uint64_t* outQword, std::uint32_t flags, void* context);
[[nodiscard]] inline std::expected<TFnEnumerateIdentityProviders, LoadError> ResolveEnumerateIdentityProviders() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumerateIdentityProviders>(s_cache, ModuleName, "EnumerateIdentityProviders");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnumerateIdentityProviders(std::uint64_t* outQword, std::uint32_t flags, void* context) noexcept
{
    const auto fn = ResolveEnumerateIdentityProviders();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outQword, flags, context);
}
/// @brief Dynamic wrapper for `EnumerateTraceGuidsEx` (ord=1101 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnEnumerateTraceGuidsEx = std::uint32_t(CBNT_WINAPI*)(std::uint32_t traceQueryInfoClass, void* inBuffer, std::uint32_t inBufferSize, void* outBuffer, std::uint32_t outBufferSize, std::uint32_t* returnLength);
[[nodiscard]] inline std::expected<TFnEnumerateTraceGuidsEx, LoadError> ResolveEnumerateTraceGuidsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumerateTraceGuidsEx>(s_cache, ModuleName, "EnumerateTraceGuidsEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEnumerateTraceGuidsEx(std::uint32_t traceQueryInfoClass, void* inBuffer, std::uint32_t inBufferSize, void* outBuffer, std::uint32_t outBufferSize, std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveEnumerateTraceGuidsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceQueryInfoClass, inBuffer, inBufferSize, outBuffer, outBufferSize, returnLength);
}
/// @brief Dynamic wrapper for `EventAccessControl` (ord=1102 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnEventAccessControl = std::uint32_t(CBNT_WINAPI*)(GUID* guid, std::uint32_t operation, void* sid, std::uint32_t rights, std::uint8_t allowOrDeny);
[[nodiscard]] inline std::expected<TFnEventAccessControl, LoadError> ResolveEventAccessControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEventAccessControl>(s_cache, ModuleName, "EventAccessControl");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEventAccessControl(GUID* guid, std::uint32_t operation, void* sid, std::uint32_t rights, std::uint8_t allowOrDeny) noexcept
{
    const auto fn = ResolveEventAccessControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(guid, operation, sid, rights, allowOrDeny);
}
/// @brief Dynamic wrapper for `EventAccessQuery` (ord=1103 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnEventAccessQuery = std::uint32_t(CBNT_WINAPI*)(GUID* guid, void* buffer, std::uint32_t* bufferSize);
[[nodiscard]] inline std::expected<TFnEventAccessQuery, LoadError> ResolveEventAccessQuery() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEventAccessQuery>(s_cache, ModuleName, "EventAccessQuery");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEventAccessQuery(GUID* guid, void* buffer, std::uint32_t* bufferSize) noexcept
{
    const auto fn = ResolveEventAccessQuery();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(guid, buffer, bufferSize);
}
/// @brief Dynamic wrapper for `EventAccessRemove` (ord=1104 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnEventAccessRemove = std::uint32_t(CBNT_WINAPI*)(GUID* guid);
[[nodiscard]] inline std::expected<TFnEventAccessRemove, LoadError> ResolveEventAccessRemove() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEventAccessRemove>(s_cache, ModuleName, "EventAccessRemove");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEventAccessRemove(GUID* guid) noexcept
{
    const auto fn = ResolveEventAccessRemove();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(guid);
}
/// @brief Dynamic wrapper for `FreeContainer` (ord=1105 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnFreeContainer = std::uintptr_t(CBNT_WINAPI*)(void* targetObject);
[[nodiscard]] inline std::expected<TFnFreeContainer, LoadError> ResolveFreeContainer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFreeContainer>(s_cache, ModuleName, "FreeContainer");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeFreeContainer(void* targetObject) noexcept
{
    const auto fn = ResolveFreeContainer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetObject);
}
/// @brief Dynamic wrapper for `FreeOperandValue` (ord=1106 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnFreeOperandValue = HLOCAL(CBNT_WINAPI*)(HLOCAL hMem);
[[nodiscard]] inline std::expected<TFnFreeOperandValue, LoadError> ResolveFreeOperandValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFreeOperandValue>(s_cache, ModuleName, "FreeOperandValue");
}
[[nodiscard]] inline std::expected<HLOCAL, LoadError> InvokeFreeOperandValue(HLOCAL hMem) noexcept
{
    const auto fn = ResolveFreeOperandValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMem);
}
/// @brief Dynamic wrapper for `FreeTransientObjectSecurityDescriptor` (ord=1107 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnFreeTransientObjectSecurityDescriptor = std::uint32_t(CBNT_WINAPI*)(void* baseAddress);
[[nodiscard]] inline std::expected<TFnFreeTransientObjectSecurityDescriptor, LoadError> ResolveFreeTransientObjectSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFreeTransientObjectSecurityDescriptor>(s_cache, ModuleName, "FreeTransientObjectSecurityDescriptor");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeFreeTransientObjectSecurityDescriptor(void* baseAddress) noexcept
{
    const auto fn = ResolveFreeTransientObjectSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress);
}
/// @brief Dynamic wrapper for `GetCharFromDigit` (ord=1108 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B).
using TFnGetCharFromDigit = std::uintptr_t(CBNT_WINAPI*)(std::uint8_t byteValue, std::uint16_t* outputWords);
[[nodiscard]] inline std::expected<TFnGetCharFromDigit, LoadError> ResolveGetCharFromDigit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetCharFromDigit>(s_cache, ModuleName, "GetCharFromDigit");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeGetCharFromDigit(std::uint8_t byteValue, std::uint16_t* outputWords) noexcept
{
    const auto fn = ResolveGetCharFromDigit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(byteValue, outputWords);
}
/// @brief Dynamic wrapper for `GetDefaultIdentityProvider` (ord=1109 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnGetDefaultIdentityProvider = std::int32_t(CBNT_WINAPI*)(void* objectContext);
[[nodiscard]] inline std::expected<TFnGetDefaultIdentityProvider, LoadError> ResolveGetDefaultIdentityProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetDefaultIdentityProvider>(s_cache, ModuleName, "GetDefaultIdentityProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetDefaultIdentityProvider(void* objectContext) noexcept
{
    const auto fn = ResolveGetDefaultIdentityProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext);
}
/// @brief Dynamic wrapper for `GetDigitFromChar` (ord=1110 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnGetDigitFromChar = std::uint8_t(CBNT_WINAPI*)(std::uint16_t codeUnit, std::uint8_t* outputBytes);
[[nodiscard]] inline std::expected<TFnGetDigitFromChar, LoadError> ResolveGetDigitFromChar() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetDigitFromChar>(s_cache, ModuleName, "GetDigitFromChar");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeGetDigitFromChar(std::uint16_t codeUnit, std::uint8_t* outputBytes) noexcept
{
    const auto fn = ResolveGetDigitFromChar();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(codeUnit, outputBytes);
}
/// @brief Dynamic wrapper for `GetEmbeddedContainerIsolationPolicy` (ord=1111 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnGetEmbeddedContainerIsolationPolicy = std::int32_t(CBNT_WINAPI*)(void* hstringHeader, void* context);
[[nodiscard]] inline std::expected<TFnGetEmbeddedContainerIsolationPolicy, LoadError> ResolveGetEmbeddedContainerIsolationPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetEmbeddedContainerIsolationPolicy>(s_cache, ModuleName, "GetEmbeddedContainerIsolationPolicy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetEmbeddedContainerIsolationPolicy(void* hstringHeader, void* context) noexcept
{
    const auto fn = ResolveGetEmbeddedContainerIsolationPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hstringHeader, context);
}
/// @brief Dynamic wrapper for `GetEmbeddedImageMitigationPolicy` (ord=1112 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnGetEmbeddedImageMitigationPolicy = std::int32_t(CBNT_WINAPI*)(void* objectContext, void* context, void* context2, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnGetEmbeddedImageMitigationPolicy, LoadError> ResolveGetEmbeddedImageMitigationPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetEmbeddedImageMitigationPolicy>(s_cache, ModuleName, "GetEmbeddedImageMitigationPolicy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetEmbeddedImageMitigationPolicy(void* objectContext, void* context, void* context2, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveGetEmbeddedImageMitigationPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, context, context2, outInt);
}
/// @brief Dynamic wrapper for `GetIdentityProviderInfoByGUID` (ord=1113 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnGetIdentityProviderInfoByGUID = std::uint32_t(CBNT_WINAPI*)(std::uint64_t* outQword, HLOCAL dst, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnGetIdentityProviderInfoByGUID, LoadError> ResolveGetIdentityProviderInfoByGUID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetIdentityProviderInfoByGUID>(s_cache, ModuleName, "GetIdentityProviderInfoByGUID");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetIdentityProviderInfoByGUID(std::uint64_t* outQword, HLOCAL dst, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveGetIdentityProviderInfoByGUID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outQword, dst, outValue);
}
/// @brief Dynamic wrapper for `GetIdentityProviderInfoByName` (ord=1114 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnGetIdentityProviderInfoByName = std::uint32_t(CBNT_WINAPI*)(wchar_t* string2, HLOCAL dst, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnGetIdentityProviderInfoByName, LoadError> ResolveGetIdentityProviderInfoByName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetIdentityProviderInfoByName>(s_cache, ModuleName, "GetIdentityProviderInfoByName");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetIdentityProviderInfoByName(wchar_t* string2, HLOCAL dst, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveGetIdentityProviderInfoByName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string2, dst, outValue);
}
/// @brief Dynamic wrapper for `GetOperandValue` (ord=1115 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnGetOperandValue = std::uint32_t(CBNT_WINAPI*)(wchar_t* string1, char ch, char ch2, void* context, std::uint32_t* outValue, void* context2, void* sid, HLOCAL item, char ch3);
[[nodiscard]] inline std::expected<TFnGetOperandValue, LoadError> ResolveGetOperandValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetOperandValue>(s_cache, ModuleName, "GetOperandValue");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetOperandValue(wchar_t* string1, char ch, char ch2, void* context, std::uint32_t* outValue, void* context2, void* sid, HLOCAL item, char ch3) noexcept
{
    const auto fn = ResolveGetOperandValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, ch, ch2, context, outValue, context2, sid, item, ch3);
}
/// @brief Dynamic wrapper for `GetOperatorCodeAtIndex` (ord=1116 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnGetOperatorCodeAtIndex = char(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnGetOperatorCodeAtIndex, LoadError> ResolveGetOperatorCodeAtIndex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetOperatorCodeAtIndex>(s_cache, ModuleName, "GetOperatorCodeAtIndex");
}
[[nodiscard]] inline std::expected<char, LoadError> InvokeGetOperatorCodeAtIndex(std::int32_t value) noexcept
{
    const auto fn = ResolveGetOperatorCodeAtIndex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Dynamic wrapper for `GetOperatorIndexByToken` (ord=1117 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnGetOperatorIndexByToken = std::uintptr_t(CBNT_WINAPI*)(char ch);
[[nodiscard]] inline std::expected<TFnGetOperatorIndexByToken, LoadError> ResolveGetOperatorIndexByToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetOperatorIndexByToken>(s_cache, ModuleName, "GetOperatorIndexByToken");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeGetOperatorIndexByToken(char ch) noexcept
{
    const auto fn = ResolveGetOperatorIndexByToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ch);
}
/// @brief Dynamic wrapper for `GetOperatorUnaryAtIndex` (ord=1118 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnGetOperatorUnaryAtIndex = char(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnGetOperatorUnaryAtIndex, LoadError> ResolveGetOperatorUnaryAtIndex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetOperatorUnaryAtIndex>(s_cache, ModuleName, "GetOperatorUnaryAtIndex");
}
[[nodiscard]] inline std::expected<char, LoadError> InvokeGetOperatorUnaryAtIndex(std::int32_t value) noexcept
{
    const auto fn = ResolveGetOperatorUnaryAtIndex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Dynamic wrapper for `GetPrintableOperandValue` (ord=1119 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnGetPrintableOperandValue = std::uint32_t(CBNT_WINAPI*)(std::uint8_t* outputBytes, std::int32_t value, void* context, std::int32_t* outInt, void* context2, void* sid, HLOCAL item, char ch);
[[nodiscard]] inline std::expected<TFnGetPrintableOperandValue, LoadError> ResolveGetPrintableOperandValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetPrintableOperandValue>(s_cache, ModuleName, "GetPrintableOperandValue");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetPrintableOperandValue(std::uint8_t* outputBytes, std::int32_t value, void* context, std::int32_t* outInt, void* context2, void* sid, HLOCAL item, char ch) noexcept
{
    const auto fn = ResolveGetPrintableOperandValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBytes, value, context, outInt, context2, sid, item, ch);
}
/// @brief Dynamic wrapper for `GetServiceDirectory` (ord=1120 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnGetServiceDirectory = std::uint32_t(CBNT_WINAPI*)(SERVICE_STATUS_HANDLE hServiceStatus, std::uint32_t eDirectoryType, wchar_t* pathBuffer, std::uint32_t cchPathBufferLength, std::uint32_t* requiredBufferLength);
[[nodiscard]] inline std::expected<TFnGetServiceDirectory, LoadError> ResolveGetServiceDirectory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetServiceDirectory>(s_cache, ModuleName, "GetServiceDirectory");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetServiceDirectory(SERVICE_STATUS_HANDLE hServiceStatus, std::uint32_t eDirectoryType, wchar_t* pathBuffer, std::uint32_t cchPathBufferLength, std::uint32_t* requiredBufferLength) noexcept
{
    const auto fn = ResolveGetServiceDirectory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hServiceStatus, eDirectoryType, pathBuffer, cchPathBufferLength, requiredBufferLength);
}
/// @brief Dynamic wrapper for `GetServiceDisplayNameW` (ord=1121 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnGetServiceDisplayNameW = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hSCManager, const wchar_t* serviceName, wchar_t* displayName, std::uint32_t* buffer);
[[nodiscard]] inline std::expected<TFnGetServiceDisplayNameW, LoadError> ResolveGetServiceDisplayNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetServiceDisplayNameW>(s_cache, ModuleName, "GetServiceDisplayNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetServiceDisplayNameW(SC_HANDLE hSCManager, const wchar_t* serviceName, wchar_t* displayName, std::uint32_t* buffer) noexcept
{
    const auto fn = ResolveGetServiceDisplayNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager, serviceName, displayName, buffer);
}
/// @brief Dynamic wrapper for `GetServiceKeyNameW` (ord=1122 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnGetServiceKeyNameW = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hSCManager, const wchar_t* displayName, wchar_t* serviceName, std::uint32_t* buffer);
[[nodiscard]] inline std::expected<TFnGetServiceKeyNameW, LoadError> ResolveGetServiceKeyNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetServiceKeyNameW>(s_cache, ModuleName, "GetServiceKeyNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetServiceKeyNameW(SC_HANDLE hSCManager, const wchar_t* displayName, wchar_t* serviceName, std::uint32_t* buffer) noexcept
{
    const auto fn = ResolveGetServiceKeyNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager, displayName, serviceName, buffer);
}
/// @brief Dynamic wrapper for `GetServiceProcessToken` (ord=1123 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnGetServiceProcessToken = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnGetServiceProcessToken, LoadError> ResolveGetServiceProcessToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetServiceProcessToken>(s_cache, ModuleName, "GetServiceProcessToken");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeGetServiceProcessToken(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveGetServiceProcessToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3);
}
/// @brief Dynamic wrapper for `GetServiceRegistryStateKey` (ord=1124 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnGetServiceRegistryStateKey = std::uint32_t(CBNT_WINAPI*)(SERVICE_STATUS_HANDLE serviceStatusHandle, std::uint32_t stateType, std::uint32_t accessMask, HKEY* serviceStateKey);
[[nodiscard]] inline std::expected<TFnGetServiceRegistryStateKey, LoadError> ResolveGetServiceRegistryStateKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetServiceRegistryStateKey>(s_cache, ModuleName, "GetServiceRegistryStateKey");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetServiceRegistryStateKey(SERVICE_STATUS_HANDLE serviceStatusHandle, std::uint32_t stateType, std::uint32_t accessMask, HKEY* serviceStateKey) noexcept
{
    const auto fn = ResolveGetServiceRegistryStateKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceStatusHandle, stateType, accessMask, serviceStateKey);
}
/// @brief Dynamic wrapper for `GetSharedServiceDirectory` (ord=1125 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnGetSharedServiceDirectory = std::uint32_t(CBNT_WINAPI*)(SC_HANDLE serviceHandle, std::uint32_t directoryType, wchar_t* pathBuffer, std::uint32_t pathBufferLength, std::uint32_t* requiredBufferLength);
[[nodiscard]] inline std::expected<TFnGetSharedServiceDirectory, LoadError> ResolveGetSharedServiceDirectory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSharedServiceDirectory>(s_cache, ModuleName, "GetSharedServiceDirectory");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetSharedServiceDirectory(SC_HANDLE serviceHandle, std::uint32_t directoryType, wchar_t* pathBuffer, std::uint32_t pathBufferLength, std::uint32_t* requiredBufferLength) noexcept
{
    const auto fn = ResolveGetSharedServiceDirectory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceHandle, directoryType, pathBuffer, pathBufferLength, requiredBufferLength);
}
/// @brief Dynamic wrapper for `GetSharedServiceRegistryStateKey` (ord=1126 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnGetSharedServiceRegistryStateKey = std::uint32_t(CBNT_WINAPI*)(SC_HANDLE serviceHandle, std::uint32_t stateType, std::uint32_t accessMask, HKEY* serviceStateKey);
[[nodiscard]] inline std::expected<TFnGetSharedServiceRegistryStateKey, LoadError> ResolveGetSharedServiceRegistryStateKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSharedServiceRegistryStateKey>(s_cache, ModuleName, "GetSharedServiceRegistryStateKey");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetSharedServiceRegistryStateKey(SC_HANDLE serviceHandle, std::uint32_t stateType, std::uint32_t accessMask, HKEY* serviceStateKey) noexcept
{
    const auto fn = ResolveGetSharedServiceRegistryStateKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceHandle, stateType, accessMask, serviceStateKey);
}
/// @brief Dynamic wrapper for `I_QueryTagInformation` (ord=1127 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnI_QueryTagInformation = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnI_QueryTagInformation, LoadError> ResolveI_QueryTagInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_QueryTagInformation>(s_cache, ModuleName, "I_QueryTagInformation");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_QueryTagInformation(std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveI_QueryTagInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, contextValue2);
}
/// @brief Dynamic wrapper for `I_RegisterSvchostNotificationCallback` (ord=1128 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnI_RegisterSvchostNotificationCallback = std::uintptr_t(CBNT_WINAPI*)(void* callback1);
[[nodiscard]] inline std::expected<TFnI_RegisterSvchostNotificationCallback, LoadError> ResolveI_RegisterSvchostNotificationCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_RegisterSvchostNotificationCallback>(s_cache, ModuleName, "I_RegisterSvchostNotificationCallback");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_RegisterSvchostNotificationCallback(void* callback1) noexcept
{
    const auto fn = ResolveI_RegisterSvchostNotificationCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(callback1);
}
/// @brief Dynamic wrapper for `I_ScBroadcastServiceControlMessage` (ord=1129 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnI_ScBroadcastServiceControlMessage = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags, std::int32_t value, std::int32_t value2, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnI_ScBroadcastServiceControlMessage, LoadError> ResolveI_ScBroadcastServiceControlMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScBroadcastServiceControlMessage>(s_cache, ModuleName, "I_ScBroadcastServiceControlMessage");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_ScBroadcastServiceControlMessage(std::uint32_t flags, std::int32_t value, std::int32_t value2, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveI_ScBroadcastServiceControlMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, value, value2, contextValue);
}
/// @brief Dynamic wrapper for `I_ScIsSecurityProcess` (ord=1130 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnI_ScIsSecurityProcess = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnI_ScIsSecurityProcess, LoadError> ResolveI_ScIsSecurityProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScIsSecurityProcess>(s_cache, ModuleName, "I_ScIsSecurityProcess");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeI_ScIsSecurityProcess() noexcept
{
    const auto fn = ResolveI_ScIsSecurityProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `I_ScPnPGetServiceName` (ord=1131 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B).
using TFnI_ScPnPGetServiceName = std::uintptr_t(CBNT_WINAPI*)(char* buffer, char* buffer2, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnI_ScPnPGetServiceName, LoadError> ResolveI_ScPnPGetServiceName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScPnPGetServiceName>(s_cache, ModuleName, "I_ScPnPGetServiceName");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_ScPnPGetServiceName(char* buffer, char* buffer2, std::uint32_t flags) noexcept
{
    const auto fn = ResolveI_ScPnPGetServiceName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, buffer2, flags);
}
/// @brief Dynamic wrapper for `I_ScQueryServiceConfig` (ord=1132 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnI_ScQueryServiceConfig = std::uint32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t flags, void* context);
[[nodiscard]] inline std::expected<TFnI_ScQueryServiceConfig, LoadError> ResolveI_ScQueryServiceConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScQueryServiceConfig>(s_cache, ModuleName, "I_ScQueryServiceConfig");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_ScQueryServiceConfig(SC_HANDLE hService, std::uint32_t flags, void* context) noexcept
{
    const auto fn = ResolveI_ScQueryServiceConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, flags, context);
}
/// @brief Dynamic wrapper for `I_ScRegisterDeviceNotification` (ord=1133 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B).
using TFnI_ScRegisterDeviceNotification = std::uint32_t*(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnI_ScRegisterDeviceNotification, LoadError> ResolveI_ScRegisterDeviceNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScRegisterDeviceNotification>(s_cache, ModuleName, "I_ScRegisterDeviceNotification");
}
[[nodiscard]] inline std::expected<std::uint32_t*, LoadError> InvokeI_ScRegisterDeviceNotification(void* context, std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveI_ScRegisterDeviceNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue, value);
}
/// @brief Dynamic wrapper for `I_ScRegisterPreshutdownRestart` (ord=1134 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnI_ScRegisterPreshutdownRestart = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnI_ScRegisterPreshutdownRestart, LoadError> ResolveI_ScRegisterPreshutdownRestart() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScRegisterPreshutdownRestart>(s_cache, ModuleName, "I_ScRegisterPreshutdownRestart");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_ScRegisterPreshutdownRestart(std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveI_ScRegisterPreshutdownRestart();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, value);
}
/// @brief Dynamic wrapper for `I_ScReparseServiceDatabase` (ord=1135 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnI_ScReparseServiceDatabase = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnI_ScReparseServiceDatabase, LoadError> ResolveI_ScReparseServiceDatabase() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScReparseServiceDatabase>(s_cache, ModuleName, "I_ScReparseServiceDatabase");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_ScReparseServiceDatabase(std::uint32_t flags) noexcept
{
    const auto fn = ResolveI_ScReparseServiceDatabase();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Dynamic wrapper for `I_ScRpcBindA` (ord=1136 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnI_ScRpcBindA = void*(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnI_ScRpcBindA, LoadError> ResolveI_ScRpcBindA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScRpcBindA>(s_cache, ModuleName, "I_ScRpcBindA");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeI_ScRpcBindA(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveI_ScRpcBindA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Promoted from exact A/W sibling I_ScRpcBindA. (ord=1137 | minBuild=26100 | abi=sibling_aw_verified | syswow64Ret=4B)
using TFnI_ScRpcBindW = void*(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnI_ScRpcBindW, LoadError> ResolveI_ScRpcBindW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScRpcBindW>(s_cache, ModuleName, "I_ScRpcBindW");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeI_ScRpcBindW(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveI_ScRpcBindW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Verified against SysWOW64 `ret 0x1C` (28B = 8B context + 5x4B) & x64 6-arg body. (ord=1138 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnI_ScSendPnPMessage = std::uint32_t(CBNT_WINAPI*)(std::uint64_t serviceContext, const char* serviceName, std::uint32_t control, std::uint32_t eventType, void* eventData, std::uint32_t* resultOut);
[[nodiscard]] inline std::expected<TFnI_ScSendPnPMessage, LoadError> ResolveI_ScSendPnPMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScSendPnPMessage>(s_cache, ModuleName, "I_ScSendPnPMessage");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_ScSendPnPMessage(std::uint64_t serviceContext, const char* serviceName, std::uint32_t control, std::uint32_t eventType, void* eventData, std::uint32_t* resultOut) noexcept
{
    const auto fn = ResolveI_ScSendPnPMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceContext, serviceName, control, eventType, eventData, resultOut);
}
/// @brief Dynamic wrapper for `I_ScSendTSMessage` (ord=1139 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnI_ScSendTSMessage = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags, std::int32_t value, std::int32_t value2, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnI_ScSendTSMessage, LoadError> ResolveI_ScSendTSMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScSendTSMessage>(s_cache, ModuleName, "I_ScSendTSMessage");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_ScSendTSMessage(std::uint32_t flags, std::int32_t value, std::int32_t value2, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveI_ScSendTSMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, value, value2, contextValue);
}
/// @brief Dynamic wrapper for `I_ScSetServiceBitsA` (ord=1003 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=20B).
using TFnI_ScSetServiceBitsA = std::int32_t(CBNT_WINAPI*)(void* objectContext, std::uint32_t flags, std::int32_t value, std::int32_t value2, char* buffer);
[[nodiscard]] inline std::expected<TFnI_ScSetServiceBitsA, LoadError> ResolveI_ScSetServiceBitsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScSetServiceBitsA>(s_cache, ModuleName, "I_ScSetServiceBitsA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_ScSetServiceBitsA(void* objectContext, std::uint32_t flags, std::int32_t value, std::int32_t value2, char* buffer) noexcept
{
    const auto fn = ResolveI_ScSetServiceBitsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, flags, value, value2, buffer);
}
/// @brief Dynamic wrapper for `I_ScSetServiceBitsW` (ord=1004 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnI_ScSetServiceBitsW = std::uintptr_t(CBNT_WINAPI*)(void* objectContext, std::uint32_t flags, std::int32_t value, std::int32_t value2, std::uint16_t* outputWords);
[[nodiscard]] inline std::expected<TFnI_ScSetServiceBitsW, LoadError> ResolveI_ScSetServiceBitsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScSetServiceBitsW>(s_cache, ModuleName, "I_ScSetServiceBitsW");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_ScSetServiceBitsW(void* objectContext, std::uint32_t flags, std::int32_t value, std::int32_t value2, std::uint16_t* outputWords) noexcept
{
    const auto fn = ResolveI_ScSetServiceBitsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, flags, value, value2, outputWords);
}
/// @brief Dynamic wrapper for `I_ScUnregisterDeviceNotification` (ord=1140 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnI_ScUnregisterDeviceNotification = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnI_ScUnregisterDeviceNotification, LoadError> ResolveI_ScUnregisterDeviceNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScUnregisterDeviceNotification>(s_cache, ModuleName, "I_ScUnregisterDeviceNotification");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_ScUnregisterDeviceNotification(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveI_ScUnregisterDeviceNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `I_ScValidatePnPService` (ord=1141 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B).
using TFnI_ScValidatePnPService = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnI_ScValidatePnPService, LoadError> ResolveI_ScValidatePnPService() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScValidatePnPService>(s_cache, ModuleName, "I_ScValidatePnPService");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeI_ScValidatePnPService(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveI_ScValidatePnPService();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, value, outQword);
}
/// @brief Dynamic wrapper for `IsArrayType` (ord=1142 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnIsArrayType = std::uint8_t(CBNT_WINAPI*)(std::uint8_t byteValue);
[[nodiscard]] inline std::expected<TFnIsArrayType, LoadError> ResolveIsArrayType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsArrayType>(s_cache, ModuleName, "IsArrayType");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeIsArrayType(std::uint8_t byteValue) noexcept
{
    const auto fn = ResolveIsArrayType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(byteValue);
}
/// @brief Dynamic wrapper for `IsValueSizeFixed` (ord=1143 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnIsValueSizeFixed = std::uint8_t(CBNT_WINAPI*)(std::uint8_t byteValue);
[[nodiscard]] inline std::expected<TFnIsValueSizeFixed, LoadError> ResolveIsValueSizeFixed() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsValueSizeFixed>(s_cache, ModuleName, "IsValueSizeFixed");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeIsValueSizeFixed(std::uint8_t byteValue) noexcept
{
    const auto fn = ResolveIsValueSizeFixed();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(byteValue);
}
/// @brief Dynamic wrapper for `LocalGetConditionForString` (ord=1144 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnLocalGetConditionForString = std::uint32_t(CBNT_WINAPI*)(wchar_t* string1, std::uintptr_t contextValue, void** outPointer, std::size_t* outSize, void* context, void* sid, HLOCAL item, char ch, char ch2);
[[nodiscard]] inline std::expected<TFnLocalGetConditionForString, LoadError> ResolveLocalGetConditionForString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLocalGetConditionForString>(s_cache, ModuleName, "LocalGetConditionForString");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeLocalGetConditionForString(wchar_t* string1, std::uintptr_t contextValue, void** outPointer, std::size_t* outSize, void* context, void* sid, HLOCAL item, char ch, char ch2) noexcept
{
    const auto fn = ResolveLocalGetConditionForString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, contextValue, outPointer, outSize, context, sid, item, ch, ch2);
}
/// @brief Dynamic wrapper for `LocalGetReferencedTokenTypesForCondition` (ord=1145 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnLocalGetReferencedTokenTypesForCondition = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t flags, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnLocalGetReferencedTokenTypesForCondition, LoadError> ResolveLocalGetReferencedTokenTypesForCondition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLocalGetReferencedTokenTypesForCondition>(s_cache, ModuleName, "LocalGetReferencedTokenTypesForCondition");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeLocalGetReferencedTokenTypesForCondition(std::uint32_t* outValue, std::uint32_t flags, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveLocalGetReferencedTokenTypesForCondition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, flags, outValue2);
}
/// @brief Dynamic wrapper for `LocalGetSidForString` (ord=1146 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnLocalGetSidForString = std::uint32_t(CBNT_WINAPI*)(wchar_t* string1, void* context, wchar_t** outWideBuffer, std::uint8_t* outputBytes, void* context2, void* sid, const wchar_t* wideText, char ch);
[[nodiscard]] inline std::expected<TFnLocalGetSidForString, LoadError> ResolveLocalGetSidForString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLocalGetSidForString>(s_cache, ModuleName, "LocalGetSidForString");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeLocalGetSidForString(wchar_t* string1, void* context, wchar_t** outWideBuffer, std::uint8_t* outputBytes, void* context2, void* sid, const wchar_t* wideText, char ch) noexcept
{
    const auto fn = ResolveLocalGetSidForString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, context, outWideBuffer, outputBytes, context2, sid, wideText, ch);
}
/// @brief Dynamic wrapper for `LocalGetStringForCondition` (ord=1147 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnLocalGetStringForCondition = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t flags, wchar_t* wideBuffer, void* context, void* sid, HLOCAL item, char ch);
[[nodiscard]] inline std::expected<TFnLocalGetStringForCondition, LoadError> ResolveLocalGetStringForCondition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLocalGetStringForCondition>(s_cache, ModuleName, "LocalGetStringForCondition");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeLocalGetStringForCondition(std::uint32_t* outValue, std::uint32_t flags, wchar_t* wideBuffer, void* context, void* sid, HLOCAL item, char ch) noexcept
{
    const auto fn = ResolveLocalGetStringForCondition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, flags, wideBuffer, context, sid, item, ch);
}
/// @brief Dynamic wrapper for `LocalGetStringForRelativeAttribute` (ord=1148 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnLocalGetStringForRelativeAttribute = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t flags, void* context, void* sid, HLOCAL item, char ch, std::size_t* outSize);
[[nodiscard]] inline std::expected<TFnLocalGetStringForRelativeAttribute, LoadError> ResolveLocalGetStringForRelativeAttribute() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLocalGetStringForRelativeAttribute>(s_cache, ModuleName, "LocalGetStringForRelativeAttribute");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeLocalGetStringForRelativeAttribute(std::uint32_t* outValue, std::uint32_t flags, void* context, void* sid, HLOCAL item, char ch, std::size_t* outSize) noexcept
{
    const auto fn = ResolveLocalGetStringForRelativeAttribute();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, flags, context, sid, item, ch, outSize);
}
/// @brief Dynamic wrapper for `LocalRpcBindingCreateWithSecurity` (ord=1149 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnLocalRpcBindingCreateWithSecurity = std::int32_t(CBNT_WINAPI*)(void* context, void* options, void* ifSpec, const wchar_t* psz, void* context2);
[[nodiscard]] inline std::expected<TFnLocalRpcBindingCreateWithSecurity, LoadError> ResolveLocalRpcBindingCreateWithSecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLocalRpcBindingCreateWithSecurity>(s_cache, ModuleName, "LocalRpcBindingCreateWithSecurity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLocalRpcBindingCreateWithSecurity(void* context, void* options, void* ifSpec, const wchar_t* psz, void* context2) noexcept
{
    const auto fn = ResolveLocalRpcBindingCreateWithSecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, options, ifSpec, psz, context2);
}
/// @brief Dynamic wrapper for `LocalRpcBindingSetAuthInfoEx` (ord=1150 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnLocalRpcBindingSetAuthInfoEx = std::int32_t(CBNT_WINAPI*)(void* binding, const wchar_t* psz);
[[nodiscard]] inline std::expected<TFnLocalRpcBindingSetAuthInfoEx, LoadError> ResolveLocalRpcBindingSetAuthInfoEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLocalRpcBindingSetAuthInfoEx>(s_cache, ModuleName, "LocalRpcBindingSetAuthInfoEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLocalRpcBindingSetAuthInfoEx(void* binding, const wchar_t* psz) noexcept
{
    const auto fn = ResolveLocalRpcBindingSetAuthInfoEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, psz);
}
/// @brief Dynamic wrapper for `LookupAccountNameLocalA` (ord=1151 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnLookupAccountNameLocalA = std::int32_t(CBNT_WINAPI*)(const char* accountName, void* sid, std::uint32_t* cbSid, char* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse);
[[nodiscard]] inline std::expected<TFnLookupAccountNameLocalA, LoadError> ResolveLookupAccountNameLocalA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupAccountNameLocalA>(s_cache, ModuleName, "LookupAccountNameLocalA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLookupAccountNameLocalA(const char* accountName, void* sid, std::uint32_t* cbSid, char* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse) noexcept
{
    const auto fn = ResolveLookupAccountNameLocalA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(accountName, sid, cbSid, referencedDomainName, cchReferencedDomainName, peUse);
}
/// @brief Dynamic wrapper for `LookupAccountNameLocalW` (ord=1152 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnLookupAccountNameLocalW = std::int32_t(CBNT_WINAPI*)(const wchar_t* accountName, void* sid, std::uint32_t* cbSid, wchar_t* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse);
[[nodiscard]] inline std::expected<TFnLookupAccountNameLocalW, LoadError> ResolveLookupAccountNameLocalW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupAccountNameLocalW>(s_cache, ModuleName, "LookupAccountNameLocalW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLookupAccountNameLocalW(const wchar_t* accountName, void* sid, std::uint32_t* cbSid, wchar_t* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse) noexcept
{
    const auto fn = ResolveLookupAccountNameLocalW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(accountName, sid, cbSid, referencedDomainName, cchReferencedDomainName, peUse);
}
/// @brief Dynamic wrapper for `LookupAccountSidLocalA` (ord=1153 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnLookupAccountSidLocalA = std::int32_t(CBNT_WINAPI*)(void* sid, char* name, std::uint32_t* cchName, char* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse);
[[nodiscard]] inline std::expected<TFnLookupAccountSidLocalA, LoadError> ResolveLookupAccountSidLocalA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupAccountSidLocalA>(s_cache, ModuleName, "LookupAccountSidLocalA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLookupAccountSidLocalA(void* sid, char* name, std::uint32_t* cchName, char* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse) noexcept
{
    const auto fn = ResolveLookupAccountSidLocalA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, name, cchName, referencedDomainName, cchReferencedDomainName, peUse);
}
/// @brief Dynamic wrapper for `LookupAccountSidLocalW` (ord=1154 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnLookupAccountSidLocalW = std::int32_t(CBNT_WINAPI*)(void* sid, wchar_t* name, std::uint32_t* cchName, wchar_t* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse);
[[nodiscard]] inline std::expected<TFnLookupAccountSidLocalW, LoadError> ResolveLookupAccountSidLocalW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupAccountSidLocalW>(s_cache, ModuleName, "LookupAccountSidLocalW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLookupAccountSidLocalW(void* sid, wchar_t* name, std::uint32_t* cchName, wchar_t* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse) noexcept
{
    const auto fn = ResolveLookupAccountSidLocalW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, name, cchName, referencedDomainName, cchReferencedDomainName, peUse);
}
/// @brief Dynamic wrapper for `LsaAddAccountRights` (ord=1155 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaAddAccountRights = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* accountSid, void* userRights, std::uint32_t countOfRights);
[[nodiscard]] inline std::expected<TFnLsaAddAccountRights, LoadError> ResolveLsaAddAccountRights() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaAddAccountRights>(s_cache, ModuleName, "LsaAddAccountRights");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaAddAccountRights(void* policyHandle, void* accountSid, void* userRights, std::uint32_t countOfRights) noexcept
{
    const auto fn = ResolveLsaAddAccountRights();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, accountSid, userRights, countOfRights);
}
/// @brief Dynamic wrapper for `LsaClose` (ord=1156 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnLsaClose = std::int32_t(CBNT_WINAPI*)(void* objectHandle);
[[nodiscard]] inline std::expected<TFnLsaClose, LoadError> ResolveLsaClose() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaClose>(s_cache, ModuleName, "LsaClose");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaClose(void* objectHandle) noexcept
{
    const auto fn = ResolveLsaClose();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}
/// @brief Dynamic wrapper for `LsaCreateSecret` (ord=1157 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaCreateSecret = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* secretName, std::uint32_t desiredAccess, void** secretHandle);
[[nodiscard]] inline std::expected<TFnLsaCreateSecret, LoadError> ResolveLsaCreateSecret() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaCreateSecret>(s_cache, ModuleName, "LsaCreateSecret");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaCreateSecret(void* policyHandle, void* secretName, std::uint32_t desiredAccess, void** secretHandle) noexcept
{
    const auto fn = ResolveLsaCreateSecret();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, secretName, desiredAccess, secretHandle);
}
/// @brief Dynamic wrapper for `LsaDelete` (ord=1158 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnLsaDelete = std::int32_t(CBNT_WINAPI*)(void* objectHandle);
[[nodiscard]] inline std::expected<TFnLsaDelete, LoadError> ResolveLsaDelete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaDelete>(s_cache, ModuleName, "LsaDelete");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaDelete(void* objectHandle) noexcept
{
    const auto fn = ResolveLsaDelete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}
/// @brief Dynamic wrapper for `LsaEnumerateAccountRights` (ord=1159 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnLsaEnumerateAccountRights = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* accountSid, void* userRights, std::uint32_t* countOfRights);
[[nodiscard]] inline std::expected<TFnLsaEnumerateAccountRights, LoadError> ResolveLsaEnumerateAccountRights() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaEnumerateAccountRights>(s_cache, ModuleName, "LsaEnumerateAccountRights");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaEnumerateAccountRights(void* policyHandle, void* accountSid, void* userRights, std::uint32_t* countOfRights) noexcept
{
    const auto fn = ResolveLsaEnumerateAccountRights();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, accountSid, userRights, countOfRights);
}
/// @brief Dynamic wrapper for `LsaEnumerateAccountsWithUserRight` (ord=1160 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaEnumerateAccountsWithUserRight = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* userRight, void** buffer, std::uint32_t* countReturned);
[[nodiscard]] inline std::expected<TFnLsaEnumerateAccountsWithUserRight, LoadError> ResolveLsaEnumerateAccountsWithUserRight() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaEnumerateAccountsWithUserRight>(s_cache, ModuleName, "LsaEnumerateAccountsWithUserRight");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaEnumerateAccountsWithUserRight(void* policyHandle, void* userRight, void** buffer, std::uint32_t* countReturned) noexcept
{
    const auto fn = ResolveLsaEnumerateAccountsWithUserRight();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, userRight, buffer, countReturned);
}
/// @brief Dynamic wrapper for `LsaFreeMemory` (ord=1161 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnLsaFreeMemory = std::int32_t(CBNT_WINAPI*)(void* buffer);
[[nodiscard]] inline std::expected<TFnLsaFreeMemory, LoadError> ResolveLsaFreeMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaFreeMemory>(s_cache, ModuleName, "LsaFreeMemory");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaFreeMemory(void* buffer) noexcept
{
    const auto fn = ResolveLsaFreeMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer);
}
/// @brief Dynamic wrapper for `LsaICLookupNames` (ord=1162 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=40B).
using TFnLsaICLookupNames = std::int32_t(CBNT_WINAPI*)(void* policyHandle, std::int32_t flags, std::uint32_t count, void* names, void* referencedDomains, void* sids, std::int32_t value, char ch, std::uintptr_t contextValue, void* destinationSid);
[[nodiscard]] inline std::expected<TFnLsaICLookupNames, LoadError> ResolveLsaICLookupNames() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaICLookupNames>(s_cache, ModuleName, "LsaICLookupNames");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaICLookupNames(void* policyHandle, std::int32_t flags, std::uint32_t count, void* names, void* referencedDomains, void* sids, std::int32_t value, char ch, std::uintptr_t contextValue, void* destinationSid) noexcept
{
    const auto fn = ResolveLsaICLookupNames();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, flags, count, names, referencedDomains, sids, value, ch, contextValue, destinationSid);
}
/// @brief Dynamic wrapper for `LsaICLookupNamesWithCreds` (ord=1163 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=48B).
using TFnLsaICLookupNamesWithCreds = std::int32_t(CBNT_WINAPI*)(const wchar_t* wideText, std::uint16_t* outputWords, std::uint32_t flags, std::uint32_t flags2, void* context, std::uint32_t authzSvc, std::int32_t value, std::uintptr_t contextValue, std::uint64_t* outQword, std::uint64_t* outQword2, std::int32_t value2, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnLsaICLookupNamesWithCreds, LoadError> ResolveLsaICLookupNamesWithCreds() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaICLookupNamesWithCreds>(s_cache, ModuleName, "LsaICLookupNamesWithCreds");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaICLookupNamesWithCreds(const wchar_t* wideText, std::uint16_t* outputWords, std::uint32_t flags, std::uint32_t flags2, void* context, std::uint32_t authzSvc, std::int32_t value, std::uintptr_t contextValue, std::uint64_t* outQword, std::uint64_t* outQword2, std::int32_t value2, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveLsaICLookupNamesWithCreds();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideText, outputWords, flags, flags2, context, authzSvc, value, contextValue, outQword, outQword2, value2, outValue);
}
/// @brief Dynamic wrapper for `LsaICLookupSids` (ord=1164 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnLsaICLookupSids = std::int32_t(CBNT_WINAPI*)(void* policyHandle, std::uint32_t count, void* sids, void* referencedDomains, void* context, std::int32_t value, std::int32_t lookupOptions, std::uintptr_t contextValue, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnLsaICLookupSids, LoadError> ResolveLsaICLookupSids() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaICLookupSids>(s_cache, ModuleName, "LsaICLookupSids");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaICLookupSids(void* policyHandle, std::uint32_t count, void* sids, void* referencedDomains, void* context, std::int32_t value, std::int32_t lookupOptions, std::uintptr_t contextValue, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveLsaICLookupSids();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, count, sids, referencedDomains, context, value, lookupOptions, contextValue, outValue);
}
/// @brief Dynamic wrapper for `LsaICLookupSidsWithCreds` (ord=1165 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=48B).
using TFnLsaICLookupSidsWithCreds = std::int32_t(CBNT_WINAPI*)(const wchar_t* wideText, std::uint16_t* outputWords, std::uint32_t flags, std::uint32_t flags2, void* context, std::uint32_t authzSvc, std::int32_t value, std::uintptr_t contextValue, void* context2, void* context3, std::int32_t value2, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnLsaICLookupSidsWithCreds, LoadError> ResolveLsaICLookupSidsWithCreds() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaICLookupSidsWithCreds>(s_cache, ModuleName, "LsaICLookupSidsWithCreds");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaICLookupSidsWithCreds(const wchar_t* wideText, std::uint16_t* outputWords, std::uint32_t flags, std::uint32_t flags2, void* context, std::uint32_t authzSvc, std::int32_t value, std::uintptr_t contextValue, void* context2, void* context3, std::int32_t value2, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveLsaICLookupSidsWithCreds();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideText, outputWords, flags, flags2, context, authzSvc, value, contextValue, context2, context3, value2, outValue);
}
/// @brief Dynamic wrapper for `LsaIOpenPolicyWithCreds` (ord=1166 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnLsaIOpenPolicyWithCreds = std::int32_t(CBNT_WINAPI*)(wchar_t** systemName, std::uint16_t* outputWords, void* context, std::uintptr_t contextValue, std::int32_t value, void* context2);
[[nodiscard]] inline std::expected<TFnLsaIOpenPolicyWithCreds, LoadError> ResolveLsaIOpenPolicyWithCreds() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaIOpenPolicyWithCreds>(s_cache, ModuleName, "LsaIOpenPolicyWithCreds");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaIOpenPolicyWithCreds(wchar_t** systemName, std::uint16_t* outputWords, void* context, std::uintptr_t contextValue, std::int32_t value, void* context2) noexcept
{
    const auto fn = ResolveLsaIOpenPolicyWithCreds();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemName, outputWords, context, contextValue, value, context2);
}
/// @brief Official Win11 SDK um/LsaLookup.h LsaLookupClose (4B stdcall). (ord=1167 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnLsaLookupClose = std::int32_t(CBNT_WINAPI*)(void* objectHandle);
[[nodiscard]] inline std::expected<TFnLsaLookupClose, LoadError> ResolveLsaLookupClose() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaLookupClose>(s_cache, ModuleName, "LsaLookupClose");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaLookupClose(void* objectHandle) noexcept
{
    const auto fn = ResolveLsaLookupClose();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}
/// @brief Dynamic wrapper for `LsaLookupFreeMemory` (ord=1168 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnLsaLookupFreeMemory = std::int32_t(CBNT_WINAPI*)(void* buffer);
[[nodiscard]] inline std::expected<TFnLsaLookupFreeMemory, LoadError> ResolveLsaLookupFreeMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaLookupFreeMemory>(s_cache, ModuleName, "LsaLookupFreeMemory");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaLookupFreeMemory(void* buffer) noexcept
{
    const auto fn = ResolveLsaLookupFreeMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer);
}
/// @brief Official Win11 SDK um/LsaLookup.h LsaLookupGetDomainInfo (12B stdcall). (ord=1169 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnLsaLookupGetDomainInfo = std::int32_t(CBNT_WINAPI*)(void* policyHandle, std::int32_t domainInfoClass, void** domainInfo);
[[nodiscard]] inline std::expected<TFnLsaLookupGetDomainInfo, LoadError> ResolveLsaLookupGetDomainInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaLookupGetDomainInfo>(s_cache, ModuleName, "LsaLookupGetDomainInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaLookupGetDomainInfo(void* policyHandle, std::int32_t domainInfoClass, void** domainInfo) noexcept
{
    const auto fn = ResolveLsaLookupGetDomainInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, domainInfoClass, domainInfo);
}
/// @brief Dynamic wrapper for `LsaLookupManageSidNameMapping` (ord=1170 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnLsaLookupManageSidNameMapping = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, void* context);
[[nodiscard]] inline std::expected<TFnLsaLookupManageSidNameMapping, LoadError> ResolveLsaLookupManageSidNameMapping() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaLookupManageSidNameMapping>(s_cache, ModuleName, "LsaLookupManageSidNameMapping");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaLookupManageSidNameMapping(std::uintptr_t contextValue, std::uintptr_t contextValue2, void* context) noexcept
{
    const auto fn = ResolveLsaLookupManageSidNameMapping();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, context);
}
/// @brief Dynamic wrapper for `LsaLookupNames2` (ord=1171 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnLsaLookupNames2 = std::int32_t(CBNT_WINAPI*)(void* policyHandle, std::uint32_t flags, std::uint32_t count, void* names, void* referencedDomains, void* sids);
[[nodiscard]] inline std::expected<TFnLsaLookupNames2, LoadError> ResolveLsaLookupNames2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaLookupNames2>(s_cache, ModuleName, "LsaLookupNames2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaLookupNames2(void* policyHandle, std::uint32_t flags, std::uint32_t count, void* names, void* referencedDomains, void* sids) noexcept
{
    const auto fn = ResolveLsaLookupNames2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, flags, count, names, referencedDomains, sids);
}
/// @brief Dynamic wrapper for `LsaLookupOpenLocalPolicy` (ord=1172 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnLsaLookupOpenLocalPolicy = std::int32_t(CBNT_WINAPI*)(void* objectAttributes, std::uint32_t accessMask, void* policyHandle);
[[nodiscard]] inline std::expected<TFnLsaLookupOpenLocalPolicy, LoadError> ResolveLsaLookupOpenLocalPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaLookupOpenLocalPolicy>(s_cache, ModuleName, "LsaLookupOpenLocalPolicy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaLookupOpenLocalPolicy(void* objectAttributes, std::uint32_t accessMask, void* policyHandle) noexcept
{
    const auto fn = ResolveLsaLookupOpenLocalPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, accessMask, policyHandle);
}
/// @brief Dynamic wrapper for `LsaLookupSids` (ord=1173 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnLsaLookupSids = std::int32_t(CBNT_WINAPI*)(void* policyHandle, std::uint32_t count, void* sids, void* referencedDomains, void* names);
[[nodiscard]] inline std::expected<TFnLsaLookupSids, LoadError> ResolveLsaLookupSids() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaLookupSids>(s_cache, ModuleName, "LsaLookupSids");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaLookupSids(void* policyHandle, std::uint32_t count, void* sids, void* referencedDomains, void* names) noexcept
{
    const auto fn = ResolveLsaLookupSids();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, count, sids, referencedDomains, names);
}
/// @brief Dynamic wrapper for `LsaLookupSids2` (ord=1174 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnLsaLookupSids2 = std::int32_t(CBNT_WINAPI*)(void* policyHandle, std::uint32_t lookupOptions, std::uint32_t count, void* sids, void* referencedDomains, void* names);
[[nodiscard]] inline std::expected<TFnLsaLookupSids2, LoadError> ResolveLsaLookupSids2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaLookupSids2>(s_cache, ModuleName, "LsaLookupSids2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaLookupSids2(void* policyHandle, std::uint32_t lookupOptions, std::uint32_t count, void* sids, void* referencedDomains, void* names) noexcept
{
    const auto fn = ResolveLsaLookupSids2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, lookupOptions, count, sids, referencedDomains, names);
}
/// @brief Official Win11 SDK um/LsaLookup.h LsaLookupTranslateNames (24B stdcall). (ord=1175 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnLsaLookupTranslateNames = std::int32_t(CBNT_WINAPI*)(void* policyHandle, std::uint32_t flags, std::uint32_t count, const void* names, void** referencedDomains, void** sids);
[[nodiscard]] inline std::expected<TFnLsaLookupTranslateNames, LoadError> ResolveLsaLookupTranslateNames() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaLookupTranslateNames>(s_cache, ModuleName, "LsaLookupTranslateNames");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaLookupTranslateNames(void* policyHandle, std::uint32_t flags, std::uint32_t count, const void* names, void** referencedDomains, void** sids) noexcept
{
    const auto fn = ResolveLsaLookupTranslateNames();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, flags, count, names, referencedDomains, sids);
}
/// @brief Official Win11 SDK um/LsaLookup.h LsaLookupTranslateSids (20B stdcall). (ord=1176 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnLsaLookupTranslateSids = std::int32_t(CBNT_WINAPI*)(void* policyHandle, std::uint32_t count, void** sids, void** referencedDomains, void** names);
[[nodiscard]] inline std::expected<TFnLsaLookupTranslateSids, LoadError> ResolveLsaLookupTranslateSids() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaLookupTranslateSids>(s_cache, ModuleName, "LsaLookupTranslateSids");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaLookupTranslateSids(void* policyHandle, std::uint32_t count, void** sids, void** referencedDomains, void** names) noexcept
{
    const auto fn = ResolveLsaLookupTranslateSids();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, count, sids, referencedDomains, names);
}
/// @brief Dynamic wrapper for `LsaLookupUserAccountType` (ord=1177 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnLsaLookupUserAccountType = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnLsaLookupUserAccountType, LoadError> ResolveLsaLookupUserAccountType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaLookupUserAccountType>(s_cache, ModuleName, "LsaLookupUserAccountType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaLookupUserAccountType(void* context, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveLsaLookupUserAccountType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outValue);
}
/// @brief Dynamic wrapper for `LsaOpenPolicy` (ord=1178 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaOpenPolicy = std::int32_t(CBNT_WINAPI*)(void* systemName, void* objectAttributes, std::uint32_t desiredAccess, void** policyHandle);
[[nodiscard]] inline std::expected<TFnLsaOpenPolicy, LoadError> ResolveLsaOpenPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaOpenPolicy>(s_cache, ModuleName, "LsaOpenPolicy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaOpenPolicy(void* systemName, void* objectAttributes, std::uint32_t desiredAccess, void** policyHandle) noexcept
{
    const auto fn = ResolveLsaOpenPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemName, objectAttributes, desiredAccess, policyHandle);
}
/// @brief Dynamic wrapper for `LsaOpenSecret` (ord=1179 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaOpenSecret = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* secretName, std::uint32_t desiredAccess, void** secretHandle);
[[nodiscard]] inline std::expected<TFnLsaOpenSecret, LoadError> ResolveLsaOpenSecret() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaOpenSecret>(s_cache, ModuleName, "LsaOpenSecret");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaOpenSecret(void* policyHandle, void* secretName, std::uint32_t desiredAccess, void** secretHandle) noexcept
{
    const auto fn = ResolveLsaOpenSecret();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, secretName, desiredAccess, secretHandle);
}
/// @brief Dynamic wrapper for `LsaQueryInformationPolicy` (ord=1180 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaQueryInformationPolicy = std::int32_t(CBNT_WINAPI*)(void* policyHandle, std::uint32_t informationClass, void** buffer);
[[nodiscard]] inline std::expected<TFnLsaQueryInformationPolicy, LoadError> ResolveLsaQueryInformationPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaQueryInformationPolicy>(s_cache, ModuleName, "LsaQueryInformationPolicy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaQueryInformationPolicy(void* policyHandle, std::uint32_t informationClass, void** buffer) noexcept
{
    const auto fn = ResolveLsaQueryInformationPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, informationClass, buffer);
}
/// @brief Dynamic wrapper for `LsaQuerySecret` (ord=1181 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnLsaQuerySecret = std::int32_t(CBNT_WINAPI*)(void* secretHandle, void* currentValue, LARGE_INTEGER* currentValueSetTime, void* oldValue, LARGE_INTEGER* oldValueSetTime);
[[nodiscard]] inline std::expected<TFnLsaQuerySecret, LoadError> ResolveLsaQuerySecret() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaQuerySecret>(s_cache, ModuleName, "LsaQuerySecret");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaQuerySecret(void* secretHandle, void* currentValue, LARGE_INTEGER* currentValueSetTime, void* oldValue, LARGE_INTEGER* oldValueSetTime) noexcept
{
    const auto fn = ResolveLsaQuerySecret();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(secretHandle, currentValue, currentValueSetTime, oldValue, oldValueSetTime);
}
/// @brief Dynamic wrapper for `LsaRemoveAccountRights` (ord=1182 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnLsaRemoveAccountRights = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* accountSid, std::uint8_t allRights, void* userRights, std::uint32_t countOfRights);
[[nodiscard]] inline std::expected<TFnLsaRemoveAccountRights, LoadError> ResolveLsaRemoveAccountRights() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaRemoveAccountRights>(s_cache, ModuleName, "LsaRemoveAccountRights");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaRemoveAccountRights(void* policyHandle, void* accountSid, std::uint8_t allRights, void* userRights, std::uint32_t countOfRights) noexcept
{
    const auto fn = ResolveLsaRemoveAccountRights();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, accountSid, allRights, userRights, countOfRights);
}
/// @brief Dynamic wrapper for `LsaRetrievePrivateData` (ord=1183 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaRetrievePrivateData = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* keyName, void* privateData);
[[nodiscard]] inline std::expected<TFnLsaRetrievePrivateData, LoadError> ResolveLsaRetrievePrivateData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaRetrievePrivateData>(s_cache, ModuleName, "LsaRetrievePrivateData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaRetrievePrivateData(void* policyHandle, void* keyName, void* privateData) noexcept
{
    const auto fn = ResolveLsaRetrievePrivateData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, keyName, privateData);
}
/// @brief Dynamic wrapper for `LsaSetInformationPolicy` (ord=1184 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaSetInformationPolicy = std::int32_t(CBNT_WINAPI*)(void* policyHandle, std::uint32_t informationClass, void* buffer);
[[nodiscard]] inline std::expected<TFnLsaSetInformationPolicy, LoadError> ResolveLsaSetInformationPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaSetInformationPolicy>(s_cache, ModuleName, "LsaSetInformationPolicy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaSetInformationPolicy(void* policyHandle, std::uint32_t informationClass, void* buffer) noexcept
{
    const auto fn = ResolveLsaSetInformationPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, informationClass, buffer);
}
/// @brief Dynamic wrapper for `LsaSetSecret` (ord=1185 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaSetSecret = std::int32_t(CBNT_WINAPI*)(void* secretHandle, void* currentValue, void* oldValue);
[[nodiscard]] inline std::expected<TFnLsaSetSecret, LoadError> ResolveLsaSetSecret() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaSetSecret>(s_cache, ModuleName, "LsaSetSecret");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaSetSecret(void* secretHandle, void* currentValue, void* oldValue) noexcept
{
    const auto fn = ResolveLsaSetSecret();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(secretHandle, currentValue, oldValue);
}
/// @brief Dynamic wrapper for `LsaStorePrivateData` (ord=1186 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaStorePrivateData = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* keyName, void* privateData);
[[nodiscard]] inline std::expected<TFnLsaStorePrivateData, LoadError> ResolveLsaStorePrivateData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaStorePrivateData>(s_cache, ModuleName, "LsaStorePrivateData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaStorePrivateData(void* policyHandle, void* keyName, void* privateData) noexcept
{
    const auto fn = ResolveLsaStorePrivateData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, keyName, privateData);
}
/// @brief Dynamic wrapper for `NotifyServiceStatusChange` (ord=1187 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNotifyServiceStatusChange = std::uint32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwNotifyMask, void* pNotifyBuffer);
[[nodiscard]] inline std::expected<TFnNotifyServiceStatusChange, LoadError> ResolveNotifyServiceStatusChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNotifyServiceStatusChange>(s_cache, ModuleName, "NotifyServiceStatusChange");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNotifyServiceStatusChange(SC_HANDLE hService, std::uint32_t dwNotifyMask, void* pNotifyBuffer) noexcept
{
    const auto fn = ResolveNotifyServiceStatusChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwNotifyMask, pNotifyBuffer);
}
/// @brief Dynamic wrapper for `NotifyServiceStatusChangeA` (ord=1188 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNotifyServiceStatusChangeA = std::uint32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwNotifyMask, void* pNotifyBuffer);
[[nodiscard]] inline std::expected<TFnNotifyServiceStatusChangeA, LoadError> ResolveNotifyServiceStatusChangeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNotifyServiceStatusChangeA>(s_cache, ModuleName, "NotifyServiceStatusChangeA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNotifyServiceStatusChangeA(SC_HANDLE hService, std::uint32_t dwNotifyMask, void* pNotifyBuffer) noexcept
{
    const auto fn = ResolveNotifyServiceStatusChangeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwNotifyMask, pNotifyBuffer);
}
/// @brief Dynamic wrapper for `NotifyServiceStatusChangeW` (ord=1189 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnNotifyServiceStatusChangeW = std::uint32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwNotifyMask, void* pNotifyBuffer);
[[nodiscard]] inline std::expected<TFnNotifyServiceStatusChangeW, LoadError> ResolveNotifyServiceStatusChangeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNotifyServiceStatusChangeW>(s_cache, ModuleName, "NotifyServiceStatusChangeW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNotifyServiceStatusChangeW(SC_HANDLE hService, std::uint32_t dwNotifyMask, void* pNotifyBuffer) noexcept
{
    const auto fn = ResolveNotifyServiceStatusChangeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwNotifyMask, pNotifyBuffer);
}
/// @brief Dynamic wrapper for `OpenSCManagerA` (ord=1190 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOpenSCManagerA = SC_HANDLE(CBNT_WINAPI*)(const char* machineName, const char* databaseName, std::uint32_t dwDesiredAccess);
[[nodiscard]] inline std::expected<TFnOpenSCManagerA, LoadError> ResolveOpenSCManagerA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenSCManagerA>(s_cache, ModuleName, "OpenSCManagerA");
}
[[nodiscard]] inline std::expected<SC_HANDLE, LoadError> InvokeOpenSCManagerA(const char* machineName, const char* databaseName, std::uint32_t dwDesiredAccess) noexcept
{
    const auto fn = ResolveOpenSCManagerA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineName, databaseName, dwDesiredAccess);
}
/// @brief Dynamic wrapper for `OpenSCManagerW` (ord=1191 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOpenSCManagerW = SC_HANDLE(CBNT_WINAPI*)(const wchar_t* machineName, const wchar_t* databaseName, std::uint32_t dwDesiredAccess);
[[nodiscard]] inline std::expected<TFnOpenSCManagerW, LoadError> ResolveOpenSCManagerW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenSCManagerW>(s_cache, ModuleName, "OpenSCManagerW");
}
[[nodiscard]] inline std::expected<SC_HANDLE, LoadError> InvokeOpenSCManagerW(const wchar_t* machineName, const wchar_t* databaseName, std::uint32_t dwDesiredAccess) noexcept
{
    const auto fn = ResolveOpenSCManagerW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineName, databaseName, dwDesiredAccess);
}
/// @brief Dynamic wrapper for `OpenServiceA` (ord=1192 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOpenServiceA = SC_HANDLE(CBNT_WINAPI*)(SC_HANDLE hSCManager, const char* serviceName, std::uint32_t dwDesiredAccess);
[[nodiscard]] inline std::expected<TFnOpenServiceA, LoadError> ResolveOpenServiceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenServiceA>(s_cache, ModuleName, "OpenServiceA");
}
[[nodiscard]] inline std::expected<SC_HANDLE, LoadError> InvokeOpenServiceA(SC_HANDLE hSCManager, const char* serviceName, std::uint32_t dwDesiredAccess) noexcept
{
    const auto fn = ResolveOpenServiceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager, serviceName, dwDesiredAccess);
}
/// @brief Dynamic wrapper for `OpenServiceW` (ord=1193 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOpenServiceW = SC_HANDLE(CBNT_WINAPI*)(SC_HANDLE hSCManager, const wchar_t* serviceName, std::uint32_t dwDesiredAccess);
[[nodiscard]] inline std::expected<TFnOpenServiceW, LoadError> ResolveOpenServiceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenServiceW>(s_cache, ModuleName, "OpenServiceW");
}
[[nodiscard]] inline std::expected<SC_HANDLE, LoadError> InvokeOpenServiceW(SC_HANDLE hSCManager, const wchar_t* serviceName, std::uint32_t dwDesiredAccess) noexcept
{
    const auto fn = ResolveOpenServiceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager, serviceName, dwDesiredAccess);
}
/// @brief Dynamic wrapper for `OpenTraceFromBufferStream` (ord=1194 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOpenTraceFromBufferStream = std::uint64_t(CBNT_WINAPI*)(const void* options, void* bufferCompletionCallback, void* bufferCompletionContext);
[[nodiscard]] inline std::expected<TFnOpenTraceFromBufferStream, LoadError> ResolveOpenTraceFromBufferStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenTraceFromBufferStream>(s_cache, ModuleName, "OpenTraceFromBufferStream");
}
[[nodiscard]] inline std::expected<std::uint64_t, LoadError> InvokeOpenTraceFromBufferStream(const void* options, void* bufferCompletionCallback, void* bufferCompletionContext) noexcept
{
    const auto fn = ResolveOpenTraceFromBufferStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(options, bufferCompletionCallback, bufferCompletionContext);
}
/// @brief Dynamic wrapper for `OpenTraceFromFile` (ord=1195 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOpenTraceFromFile = std::uint64_t(CBNT_WINAPI*)(const wchar_t* logFileName, const void* options, void* logFileHeader);
[[nodiscard]] inline std::expected<TFnOpenTraceFromFile, LoadError> ResolveOpenTraceFromFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenTraceFromFile>(s_cache, ModuleName, "OpenTraceFromFile");
}
[[nodiscard]] inline std::expected<std::uint64_t, LoadError> InvokeOpenTraceFromFile(const wchar_t* logFileName, const void* options, void* logFileHeader) noexcept
{
    const auto fn = ResolveOpenTraceFromFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(logFileName, options, logFileHeader);
}
/// @brief Dynamic wrapper for `OpenTraceFromRealTimeLogger` (ord=1196 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOpenTraceFromRealTimeLogger = std::uint64_t(CBNT_WINAPI*)(const wchar_t* loggerName, const void* options, void* logFileHeader);
[[nodiscard]] inline std::expected<TFnOpenTraceFromRealTimeLogger, LoadError> ResolveOpenTraceFromRealTimeLogger() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenTraceFromRealTimeLogger>(s_cache, ModuleName, "OpenTraceFromRealTimeLogger");
}
[[nodiscard]] inline std::expected<std::uint64_t, LoadError> InvokeOpenTraceFromRealTimeLogger(const wchar_t* loggerName, const void* options, void* logFileHeader) noexcept
{
    const auto fn = ResolveOpenTraceFromRealTimeLogger();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(loggerName, options, logFileHeader);
}
/// @brief Dynamic wrapper for `OpenTraceFromRealTimeLoggerWithAllocationOptions` (ord=1197 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnOpenTraceFromRealTimeLoggerWithAllocationOptions = std::uint64_t(CBNT_WINAPI*)(const wchar_t* loggerName, const void* options, std::uintptr_t allocationSize, HANDLE memoryPartitionHandle, void* logFileHeader);
[[nodiscard]] inline std::expected<TFnOpenTraceFromRealTimeLoggerWithAllocationOptions, LoadError> ResolveOpenTraceFromRealTimeLoggerWithAllocationOptions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenTraceFromRealTimeLoggerWithAllocationOptions>(s_cache, ModuleName, "OpenTraceFromRealTimeLoggerWithAllocationOptions");
}
[[nodiscard]] inline std::expected<std::uint64_t, LoadError> InvokeOpenTraceFromRealTimeLoggerWithAllocationOptions(const wchar_t* loggerName, const void* options, std::uintptr_t allocationSize, HANDLE memoryPartitionHandle, void* logFileHeader) noexcept
{
    const auto fn = ResolveOpenTraceFromRealTimeLoggerWithAllocationOptions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(loggerName, options, allocationSize, memoryPartitionHandle, logFileHeader);
}
/// @brief Dynamic wrapper for `OpenTraceW` (ord=1198 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnOpenTraceW = std::uint64_t(CBNT_WINAPI*)(void* logfile);
[[nodiscard]] inline std::expected<TFnOpenTraceW, LoadError> ResolveOpenTraceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenTraceW>(s_cache, ModuleName, "OpenTraceW");
}
[[nodiscard]] inline std::expected<std::uint64_t, LoadError> InvokeOpenTraceW(void* logfile) noexcept
{
    const auto fn = ResolveOpenTraceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(logfile);
}
/// @brief Dynamic wrapper for `ProcessTrace` (ord=1199 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnProcessTrace = std::uint32_t(CBNT_WINAPI*)(void* handleArray, std::uint32_t handleCount, FILETIME* startTime, FILETIME* endTime);
[[nodiscard]] inline std::expected<TFnProcessTrace, LoadError> ResolveProcessTrace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnProcessTrace>(s_cache, ModuleName, "ProcessTrace");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeProcessTrace(void* handleArray, std::uint32_t handleCount, FILETIME* startTime, FILETIME* endTime) noexcept
{
    const auto fn = ResolveProcessTrace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handleArray, handleCount, startTime, endTime);
}
/// @brief Dynamic wrapper for `ProcessTraceAddBufferToBufferStream` (ord=1200 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnProcessTraceAddBufferToBufferStream = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceHandle, const void* buffer, std::uint32_t bufferSize);
[[nodiscard]] inline std::expected<TFnProcessTraceAddBufferToBufferStream, LoadError> ResolveProcessTraceAddBufferToBufferStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnProcessTraceAddBufferToBufferStream>(s_cache, ModuleName, "ProcessTraceAddBufferToBufferStream");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeProcessTraceAddBufferToBufferStream(std::uint64_t traceHandle, const void* buffer, std::uint32_t bufferSize) noexcept
{
    const auto fn = ResolveProcessTraceAddBufferToBufferStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceHandle, buffer, bufferSize);
}
/// @brief Dynamic wrapper for `ProcessTraceBufferDecrementReference` (ord=1201 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnProcessTraceBufferDecrementReference = std::uint32_t(CBNT_WINAPI*)(const void* buffer);
[[nodiscard]] inline std::expected<TFnProcessTraceBufferDecrementReference, LoadError> ResolveProcessTraceBufferDecrementReference() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnProcessTraceBufferDecrementReference>(s_cache, ModuleName, "ProcessTraceBufferDecrementReference");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeProcessTraceBufferDecrementReference(const void* buffer) noexcept
{
    const auto fn = ResolveProcessTraceBufferDecrementReference();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer);
}
/// @brief Dynamic wrapper for `ProcessTraceBufferIncrementReference` (ord=1202 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnProcessTraceBufferIncrementReference = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceHandle, const void* buffer);
[[nodiscard]] inline std::expected<TFnProcessTraceBufferIncrementReference, LoadError> ResolveProcessTraceBufferIncrementReference() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnProcessTraceBufferIncrementReference>(s_cache, ModuleName, "ProcessTraceBufferIncrementReference");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeProcessTraceBufferIncrementReference(std::uint64_t traceHandle, const void* buffer) noexcept
{
    const auto fn = ResolveProcessTraceBufferIncrementReference();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceHandle, buffer);
}
/// @brief Dynamic wrapper for `QueryAllTracesA` (ord=1203 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnQueryAllTracesA = std::uint32_t(CBNT_WINAPI*)(void* propertyArray, std::uint32_t propertyArrayCount, std::uint32_t* loggerCount);
[[nodiscard]] inline std::expected<TFnQueryAllTracesA, LoadError> ResolveQueryAllTracesA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryAllTracesA>(s_cache, ModuleName, "QueryAllTracesA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeQueryAllTracesA(void* propertyArray, std::uint32_t propertyArrayCount, std::uint32_t* loggerCount) noexcept
{
    const auto fn = ResolveQueryAllTracesA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(propertyArray, propertyArrayCount, loggerCount);
}
/// @brief Dynamic wrapper for `QueryAllTracesW` (ord=1204 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnQueryAllTracesW = std::uint32_t(CBNT_WINAPI*)(void* propertyArray, std::uint32_t propertyArrayCount, std::uint32_t* loggerCount);
[[nodiscard]] inline std::expected<TFnQueryAllTracesW, LoadError> ResolveQueryAllTracesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryAllTracesW>(s_cache, ModuleName, "QueryAllTracesW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeQueryAllTracesW(void* propertyArray, std::uint32_t propertyArrayCount, std::uint32_t* loggerCount) noexcept
{
    const auto fn = ResolveQueryAllTracesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(propertyArray, propertyArrayCount, loggerCount);
}
/// @brief Dynamic wrapper for `QueryLocalUserServiceName` (ord=1205 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnQueryLocalUserServiceName = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, char* buffer, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnQueryLocalUserServiceName, LoadError> ResolveQueryLocalUserServiceName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryLocalUserServiceName>(s_cache, ModuleName, "QueryLocalUserServiceName");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeQueryLocalUserServiceName(std::uintptr_t contextValue, char* buffer, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveQueryLocalUserServiceName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, buffer, outValue);
}
/// @brief Dynamic wrapper for `QueryServiceConfig2A` (ord=1206 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnQueryServiceConfig2A = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwInfoLevel, std::uint8_t* buffer, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded);
[[nodiscard]] inline std::expected<TFnQueryServiceConfig2A, LoadError> ResolveQueryServiceConfig2A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryServiceConfig2A>(s_cache, ModuleName, "QueryServiceConfig2A");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeQueryServiceConfig2A(SC_HANDLE hService, std::uint32_t dwInfoLevel, std::uint8_t* buffer, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded) noexcept
{
    const auto fn = ResolveQueryServiceConfig2A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwInfoLevel, buffer, cbBufSize, pcbBytesNeeded);
}
/// @brief Dynamic wrapper for `QueryServiceConfig2W` (ord=1207 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnQueryServiceConfig2W = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwInfoLevel, std::uint8_t* buffer, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded);
[[nodiscard]] inline std::expected<TFnQueryServiceConfig2W, LoadError> ResolveQueryServiceConfig2W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryServiceConfig2W>(s_cache, ModuleName, "QueryServiceConfig2W");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeQueryServiceConfig2W(SC_HANDLE hService, std::uint32_t dwInfoLevel, std::uint8_t* buffer, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded) noexcept
{
    const auto fn = ResolveQueryServiceConfig2W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwInfoLevel, buffer, cbBufSize, pcbBytesNeeded);
}
/// @brief Dynamic wrapper for `QueryServiceConfigA` (ord=1208 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnQueryServiceConfigA = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, QUERY_SERVICE_CONFIGA* serviceConfig, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded);
[[nodiscard]] inline std::expected<TFnQueryServiceConfigA, LoadError> ResolveQueryServiceConfigA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryServiceConfigA>(s_cache, ModuleName, "QueryServiceConfigA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeQueryServiceConfigA(SC_HANDLE hService, QUERY_SERVICE_CONFIGA* serviceConfig, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded) noexcept
{
    const auto fn = ResolveQueryServiceConfigA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, serviceConfig, cbBufSize, pcbBytesNeeded);
}
/// @brief Dynamic wrapper for `QueryServiceConfigW` (ord=1209 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnQueryServiceConfigW = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, QUERY_SERVICE_CONFIGW* serviceConfig, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded);
[[nodiscard]] inline std::expected<TFnQueryServiceConfigW, LoadError> ResolveQueryServiceConfigW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryServiceConfigW>(s_cache, ModuleName, "QueryServiceConfigW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeQueryServiceConfigW(SC_HANDLE hService, QUERY_SERVICE_CONFIGW* serviceConfig, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded) noexcept
{
    const auto fn = ResolveQueryServiceConfigW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, serviceConfig, cbBufSize, pcbBytesNeeded);
}
/// @brief Dynamic wrapper for `QueryServiceDynamicInformation` (ord=1210 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnQueryServiceDynamicInformation = std::int32_t(CBNT_WINAPI*)(SERVICE_STATUS_HANDLE hServiceStatus, std::uint32_t dwInfoLevel, void** ppDynamicInfo);
[[nodiscard]] inline std::expected<TFnQueryServiceDynamicInformation, LoadError> ResolveQueryServiceDynamicInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryServiceDynamicInformation>(s_cache, ModuleName, "QueryServiceDynamicInformation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeQueryServiceDynamicInformation(SERVICE_STATUS_HANDLE hServiceStatus, std::uint32_t dwInfoLevel, void** ppDynamicInfo) noexcept
{
    const auto fn = ResolveQueryServiceDynamicInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hServiceStatus, dwInfoLevel, ppDynamicInfo);
}
/// @brief Dynamic wrapper for `QueryServiceObjectSecurity` (ord=1211 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnQueryServiceObjectSecurity = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwSecurityInformation, void* securityDescriptor, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded);
[[nodiscard]] inline std::expected<TFnQueryServiceObjectSecurity, LoadError> ResolveQueryServiceObjectSecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryServiceObjectSecurity>(s_cache, ModuleName, "QueryServiceObjectSecurity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeQueryServiceObjectSecurity(SC_HANDLE hService, std::uint32_t dwSecurityInformation, void* securityDescriptor, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded) noexcept
{
    const auto fn = ResolveQueryServiceObjectSecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwSecurityInformation, securityDescriptor, cbBufSize, pcbBytesNeeded);
}
/// @brief Dynamic wrapper for `QueryServiceStatus` (ord=1212 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnQueryServiceStatus = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, SERVICE_STATUS* serviceStatus);
[[nodiscard]] inline std::expected<TFnQueryServiceStatus, LoadError> ResolveQueryServiceStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryServiceStatus>(s_cache, ModuleName, "QueryServiceStatus");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeQueryServiceStatus(SC_HANDLE hService, SERVICE_STATUS* serviceStatus) noexcept
{
    const auto fn = ResolveQueryServiceStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, serviceStatus);
}
/// @brief Dynamic wrapper for `QueryServiceStatusEx` (ord=1213 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnQueryServiceStatusEx = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t infoLevel, std::uint8_t* buffer, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded);
[[nodiscard]] inline std::expected<TFnQueryServiceStatusEx, LoadError> ResolveQueryServiceStatusEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryServiceStatusEx>(s_cache, ModuleName, "QueryServiceStatusEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeQueryServiceStatusEx(SC_HANDLE hService, std::uint32_t infoLevel, std::uint8_t* buffer, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded) noexcept
{
    const auto fn = ResolveQueryServiceStatusEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, infoLevel, buffer, cbBufSize, pcbBytesNeeded);
}
/// @brief Dynamic wrapper for `QueryTraceProcessingHandle` (ord=1214 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnQueryTraceProcessingHandle = std::uint32_t(CBNT_WINAPI*)(std::uint64_t processingHandle, std::uint32_t informationClass, void* inBuffer, std::uint32_t inBufferSize, void* outBuffer, std::uint32_t outBufferSize, std::uint32_t* returnLength);
[[nodiscard]] inline std::expected<TFnQueryTraceProcessingHandle, LoadError> ResolveQueryTraceProcessingHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryTraceProcessingHandle>(s_cache, ModuleName, "QueryTraceProcessingHandle");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeQueryTraceProcessingHandle(std::uint64_t processingHandle, std::uint32_t informationClass, void* inBuffer, std::uint32_t inBufferSize, void* outBuffer, std::uint32_t outBufferSize, std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveQueryTraceProcessingHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processingHandle, informationClass, inBuffer, inBufferSize, outBuffer, outBufferSize, returnLength);
}
/// @brief Dynamic wrapper for `QueryTransientObjectSecurityDescriptor` (ord=1215 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnQueryTransientObjectSecurityDescriptor = std::int32_t(CBNT_WINAPI*)(std::int32_t value, const wchar_t* psz, void* outputSecurityDescriptor);
[[nodiscard]] inline std::expected<TFnQueryTransientObjectSecurityDescriptor, LoadError> ResolveQueryTransientObjectSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryTransientObjectSecurityDescriptor>(s_cache, ModuleName, "QueryTransientObjectSecurityDescriptor");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeQueryTransientObjectSecurityDescriptor(std::int32_t value, const wchar_t* psz, void* outputSecurityDescriptor) noexcept
{
    const auto fn = ResolveQueryTransientObjectSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, psz, outputSecurityDescriptor);
}
/// @brief Dynamic wrapper for `QueryUserServiceName` (ord=1216 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnQueryUserServiceName = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, char* buffer, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnQueryUserServiceName, LoadError> ResolveQueryUserServiceName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryUserServiceName>(s_cache, ModuleName, "QueryUserServiceName");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeQueryUserServiceName(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, char* buffer, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveQueryUserServiceName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, value, buffer, outValue);
}
/// @brief Verified against SysWOW64 `_QueryUserServiceNameForContext@20` (LUID `or eax, [ebp+10h]` = 8B). (ord=1217 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnQueryUserServiceNameForContext = std::int32_t(CBNT_WINAPI*)(const wchar_t* serviceName, std::uint64_t userContext, wchar_t* buffer, std::uint32_t* bufferLength);
[[nodiscard]] inline std::expected<TFnQueryUserServiceNameForContext, LoadError> ResolveQueryUserServiceNameForContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryUserServiceNameForContext>(s_cache, ModuleName, "QueryUserServiceNameForContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeQueryUserServiceNameForContext(const wchar_t* serviceName, std::uint64_t userContext, wchar_t* buffer, std::uint32_t* bufferLength) noexcept
{
    const auto fn = ResolveQueryUserServiceNameForContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceName, userContext, buffer, bufferLength);
}
/// @brief Dynamic wrapper for `RegisterServiceCtrlHandlerA` (ord=1218 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegisterServiceCtrlHandlerA = SERVICE_STATUS_HANDLE(CBNT_WINAPI*)(const char* serviceName, void* handlerProc);
[[nodiscard]] inline std::expected<TFnRegisterServiceCtrlHandlerA, LoadError> ResolveRegisterServiceCtrlHandlerA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegisterServiceCtrlHandlerA>(s_cache, ModuleName, "RegisterServiceCtrlHandlerA");
}
[[nodiscard]] inline std::expected<SERVICE_STATUS_HANDLE, LoadError> InvokeRegisterServiceCtrlHandlerA(const char* serviceName, void* handlerProc) noexcept
{
    const auto fn = ResolveRegisterServiceCtrlHandlerA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceName, handlerProc);
}
/// @brief Dynamic wrapper for `RegisterServiceCtrlHandlerExA` (ord=1219 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegisterServiceCtrlHandlerExA = SERVICE_STATUS_HANDLE(CBNT_WINAPI*)(const char* serviceName, void* handlerProc, void* context);
[[nodiscard]] inline std::expected<TFnRegisterServiceCtrlHandlerExA, LoadError> ResolveRegisterServiceCtrlHandlerExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegisterServiceCtrlHandlerExA>(s_cache, ModuleName, "RegisterServiceCtrlHandlerExA");
}
[[nodiscard]] inline std::expected<SERVICE_STATUS_HANDLE, LoadError> InvokeRegisterServiceCtrlHandlerExA(const char* serviceName, void* handlerProc, void* context) noexcept
{
    const auto fn = ResolveRegisterServiceCtrlHandlerExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceName, handlerProc, context);
}
/// @brief Dynamic wrapper for `RegisterServiceCtrlHandlerExW` (ord=1220 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegisterServiceCtrlHandlerExW = SERVICE_STATUS_HANDLE(CBNT_WINAPI*)(const wchar_t* serviceName, void* handlerProc, void* context);
[[nodiscard]] inline std::expected<TFnRegisterServiceCtrlHandlerExW, LoadError> ResolveRegisterServiceCtrlHandlerExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegisterServiceCtrlHandlerExW>(s_cache, ModuleName, "RegisterServiceCtrlHandlerExW");
}
[[nodiscard]] inline std::expected<SERVICE_STATUS_HANDLE, LoadError> InvokeRegisterServiceCtrlHandlerExW(const wchar_t* serviceName, void* handlerProc, void* context) noexcept
{
    const auto fn = ResolveRegisterServiceCtrlHandlerExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceName, handlerProc, context);
}
/// @brief Dynamic wrapper for `RegisterServiceCtrlHandlerW` (ord=1221 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegisterServiceCtrlHandlerW = SERVICE_STATUS_HANDLE(CBNT_WINAPI*)(const wchar_t* serviceName, void* handlerProc);
[[nodiscard]] inline std::expected<TFnRegisterServiceCtrlHandlerW, LoadError> ResolveRegisterServiceCtrlHandlerW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegisterServiceCtrlHandlerW>(s_cache, ModuleName, "RegisterServiceCtrlHandlerW");
}
[[nodiscard]] inline std::expected<SERVICE_STATUS_HANDLE, LoadError> InvokeRegisterServiceCtrlHandlerW(const wchar_t* serviceName, void* handlerProc) noexcept
{
    const auto fn = ResolveRegisterServiceCtrlHandlerW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceName, handlerProc);
}
/// @brief Dynamic wrapper for `RegisterTraceGuidsA` (ord=1222 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=32B | fwd=NTDLL.EtwRegisterTraceGuidsA).
using TFnRegisterTraceGuidsA = std::uint32_t(CBNT_WINAPI*)(void* requestAddress, void* requestContext, const GUID* controlGuid, std::uint32_t guidCount, void* traceGuidReg, const char* mofImagePath, const char* mofResourceName, std::uint64_t* registrationHandle);
[[nodiscard]] inline std::expected<TFnRegisterTraceGuidsA, LoadError> ResolveRegisterTraceGuidsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegisterTraceGuidsA>(s_cache, ModuleName, "RegisterTraceGuidsA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeRegisterTraceGuidsA(void* requestAddress, void* requestContext, const GUID* controlGuid, std::uint32_t guidCount, void* traceGuidReg, const char* mofImagePath, const char* mofResourceName, std::uint64_t* registrationHandle) noexcept
{
    const auto fn = ResolveRegisterTraceGuidsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(requestAddress, requestContext, controlGuid, guidCount, traceGuidReg, mofImagePath, mofResourceName, registrationHandle);
}
/// @brief Dynamic wrapper for `ReleaseIdentityProviderEnumContext` (ord=1223 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnReleaseIdentityProviderEnumContext = void(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnReleaseIdentityProviderEnumContext, LoadError> ResolveReleaseIdentityProviderEnumContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReleaseIdentityProviderEnumContext>(s_cache, ModuleName, "ReleaseIdentityProviderEnumContext");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeReleaseIdentityProviderEnumContext(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveReleaseIdentityProviderEnumContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contextValue);
    return {};
}
/// @brief Dynamic wrapper for `RemoveTraceCallback` (ord=1224 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRemoveTraceCallback = std::uint32_t(CBNT_WINAPI*)(const GUID* pGuid);
[[nodiscard]] inline std::expected<TFnRemoveTraceCallback, LoadError> ResolveRemoveTraceCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRemoveTraceCallback>(s_cache, ModuleName, "RemoveTraceCallback");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeRemoveTraceCallback(const GUID* pGuid) noexcept
{
    const auto fn = ResolveRemoveTraceCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pGuid);
}
/// @brief Dynamic wrapper for `ReparseServiceConfig` (ord=1225 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnReparseServiceConfig = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnReparseServiceConfig, LoadError> ResolveReparseServiceConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReparseServiceConfig>(s_cache, ModuleName, "ReparseServiceConfig");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeReparseServiceConfig(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveReparseServiceConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3);
}
/// @brief Dynamic wrapper for `RpcClientCapabilityCheck` (ord=1226 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnRpcClientCapabilityCheck = std::int32_t(CBNT_WINAPI*)(wchar_t* wideBuffer);
[[nodiscard]] inline std::expected<TFnRpcClientCapabilityCheck, LoadError> ResolveRpcClientCapabilityCheck() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRpcClientCapabilityCheck>(s_cache, ModuleName, "RpcClientCapabilityCheck");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRpcClientCapabilityCheck(wchar_t* wideBuffer) noexcept
{
    const auto fn = ResolveRpcClientCapabilityCheck();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideBuffer);
}
/// @brief Verified against SysWOW64 `_ScSendSynchronousPowerMessage@20` (`[ebp+8..0Ch]` 8B + 3x4B = 20B). (ord=1227 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnScSendSynchronousPowerMessage = std::uint32_t(CBNT_WINAPI*)(std::uint64_t serviceContext, std::uint32_t eventType, const void* eventData, void* resultOut);
[[nodiscard]] inline std::expected<TFnScSendSynchronousPowerMessage, LoadError> ResolveScSendSynchronousPowerMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnScSendSynchronousPowerMessage>(s_cache, ModuleName, "ScSendSynchronousPowerMessage");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeScSendSynchronousPowerMessage(std::uint64_t serviceContext, std::uint32_t eventType, const void* eventData, void* resultOut) noexcept
{
    const auto fn = ResolveScSendSynchronousPowerMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceContext, eventType, eventData, resultOut);
}
/// @brief Dynamic wrapper for `SetLocalRpcServerInterfaceSecurity` (ord=1228 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSetLocalRpcServerInterfaceSecurity = std::int32_t(CBNT_WINAPI*)(void* ifSpec, const wchar_t* psz, void* ifCallback);
[[nodiscard]] inline std::expected<TFnSetLocalRpcServerInterfaceSecurity, LoadError> ResolveSetLocalRpcServerInterfaceSecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetLocalRpcServerInterfaceSecurity>(s_cache, ModuleName, "SetLocalRpcServerInterfaceSecurity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetLocalRpcServerInterfaceSecurity(void* ifSpec, const wchar_t* psz, void* ifCallback) noexcept
{
    const auto fn = ResolveSetLocalRpcServerInterfaceSecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ifSpec, psz, ifCallback);
}
/// @brief Dynamic wrapper for `SetLocalRpcServerProtseqSecurity` (ord=1229 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnSetLocalRpcServerProtseqSecurity = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSetLocalRpcServerProtseqSecurity, LoadError> ResolveSetLocalRpcServerProtseqSecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetLocalRpcServerProtseqSecurity>(s_cache, ModuleName, "SetLocalRpcServerProtseqSecurity");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSetLocalRpcServerProtseqSecurity() noexcept
{
    const auto fn = ResolveSetLocalRpcServerProtseqSecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `SetServiceObjectSecurity` (ord=1230 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSetServiceObjectSecurity = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwSecurityInformation, void* securityDescriptor);
[[nodiscard]] inline std::expected<TFnSetServiceObjectSecurity, LoadError> ResolveSetServiceObjectSecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetServiceObjectSecurity>(s_cache, ModuleName, "SetServiceObjectSecurity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetServiceObjectSecurity(SC_HANDLE hService, std::uint32_t dwSecurityInformation, void* securityDescriptor) noexcept
{
    const auto fn = ResolveSetServiceObjectSecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwSecurityInformation, securityDescriptor);
}
/// @brief Dynamic wrapper for `SetServiceStatus` (ord=1231 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSetServiceStatus = std::int32_t(CBNT_WINAPI*)(SERVICE_STATUS_HANDLE hServiceStatus, SERVICE_STATUS* serviceStatus);
[[nodiscard]] inline std::expected<TFnSetServiceStatus, LoadError> ResolveSetServiceStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetServiceStatus>(s_cache, ModuleName, "SetServiceStatus");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetServiceStatus(SERVICE_STATUS_HANDLE hServiceStatus, SERVICE_STATUS* serviceStatus) noexcept
{
    const auto fn = ResolveSetServiceStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hServiceStatus, serviceStatus);
}
/// @brief Dynamic wrapper for `SetTraceCallback` (ord=1232 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSetTraceCallback = std::uint32_t(CBNT_WINAPI*)(const GUID* pGuid, void* eventCallback);
[[nodiscard]] inline std::expected<TFnSetTraceCallback, LoadError> ResolveSetTraceCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetTraceCallback>(s_cache, ModuleName, "SetTraceCallback");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSetTraceCallback(const GUID* pGuid, void* eventCallback) noexcept
{
    const auto fn = ResolveSetTraceCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pGuid, eventCallback);
}
/// @brief Dynamic wrapper for `StartServiceA` (ord=1233 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStartServiceA = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwNumServiceArgs, const char** serviceArgVectors);
[[nodiscard]] inline std::expected<TFnStartServiceA, LoadError> ResolveStartServiceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStartServiceA>(s_cache, ModuleName, "StartServiceA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStartServiceA(SC_HANDLE hService, std::uint32_t dwNumServiceArgs, const char** serviceArgVectors) noexcept
{
    const auto fn = ResolveStartServiceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwNumServiceArgs, serviceArgVectors);
}
/// @brief Dynamic wrapper for `StartServiceCtrlDispatcherA` (ord=1234 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnStartServiceCtrlDispatcherA = std::int32_t(CBNT_WINAPI*)(const void* serviceStartTable);
[[nodiscard]] inline std::expected<TFnStartServiceCtrlDispatcherA, LoadError> ResolveStartServiceCtrlDispatcherA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStartServiceCtrlDispatcherA>(s_cache, ModuleName, "StartServiceCtrlDispatcherA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStartServiceCtrlDispatcherA(const void* serviceStartTable) noexcept
{
    const auto fn = ResolveStartServiceCtrlDispatcherA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceStartTable);
}
/// @brief Dynamic wrapper for `StartServiceCtrlDispatcherW` (ord=1235 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnStartServiceCtrlDispatcherW = std::int32_t(CBNT_WINAPI*)(const void* serviceStartTable);
[[nodiscard]] inline std::expected<TFnStartServiceCtrlDispatcherW, LoadError> ResolveStartServiceCtrlDispatcherW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStartServiceCtrlDispatcherW>(s_cache, ModuleName, "StartServiceCtrlDispatcherW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStartServiceCtrlDispatcherW(const void* serviceStartTable) noexcept
{
    const auto fn = ResolveStartServiceCtrlDispatcherW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceStartTable);
}
/// @brief Dynamic wrapper for `StartServiceW` (ord=1236 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStartServiceW = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwNumServiceArgs, const wchar_t** serviceArgVectors);
[[nodiscard]] inline std::expected<TFnStartServiceW, LoadError> ResolveStartServiceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStartServiceW>(s_cache, ModuleName, "StartServiceW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStartServiceW(SC_HANDLE hService, std::uint32_t dwNumServiceArgs, const wchar_t** serviceArgVectors) noexcept
{
    const auto fn = ResolveStartServiceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwNumServiceArgs, serviceArgVectors);
}
/// @brief Dynamic wrapper for `StartTraceA` (ord=1237 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStartTraceA = std::uint32_t(CBNT_WINAPI*)(std::uint64_t* traceId, const char* instanceName, void* properties);
[[nodiscard]] inline std::expected<TFnStartTraceA, LoadError> ResolveStartTraceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStartTraceA>(s_cache, ModuleName, "StartTraceA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeStartTraceA(std::uint64_t* traceId, const char* instanceName, void* properties) noexcept
{
    const auto fn = ResolveStartTraceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, instanceName, properties);
}
/// @brief Dynamic wrapper for `StartTraceW` (ord=1238 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStartTraceW = std::uint32_t(CBNT_WINAPI*)(std::uint64_t* traceId, const wchar_t* instanceName, void* properties);
[[nodiscard]] inline std::expected<TFnStartTraceW, LoadError> ResolveStartTraceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStartTraceW>(s_cache, ModuleName, "StartTraceW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeStartTraceW(std::uint64_t* traceId, const wchar_t* instanceName, void* properties) noexcept
{
    const auto fn = ResolveStartTraceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, instanceName, properties);
}
/// @brief Dynamic wrapper for `StopTraceW` (ord=1239 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStopTraceW = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceId, const wchar_t* instanceName, void* properties);
[[nodiscard]] inline std::expected<TFnStopTraceW, LoadError> ResolveStopTraceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStopTraceW>(s_cache, ModuleName, "StopTraceW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeStopTraceW(std::uint64_t traceId, const wchar_t* instanceName, void* properties) noexcept
{
    const auto fn = ResolveStopTraceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, instanceName, properties);
}
/// @brief Dynamic wrapper for `SubscribeServiceChangeNotifications` (ord=1240 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSubscribeServiceChangeNotifications = std::uint32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t eEventType, void* pCallback, void* pCallbackContext, void* pSubscription);
[[nodiscard]] inline std::expected<TFnSubscribeServiceChangeNotifications, LoadError> ResolveSubscribeServiceChangeNotifications() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSubscribeServiceChangeNotifications>(s_cache, ModuleName, "SubscribeServiceChangeNotifications");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSubscribeServiceChangeNotifications(SC_HANDLE hService, std::uint32_t eEventType, void* pCallback, void* pCallbackContext, void* pSubscription) noexcept
{
    const auto fn = ResolveSubscribeServiceChangeNotifications();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, eEventType, pCallback, pCallbackContext, pSubscription);
}
/// @brief Official Win11 SDK shared/evntrace.h TraceConfigureLastBranchRecord (20B stdcall with 8B CONTROLTRACE_ID). (ord=1241 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnTraceConfigureLastBranchRecord = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceId, std::uint32_t lbrConfiguration, const void* events, std::uint32_t eventCount);
[[nodiscard]] inline std::expected<TFnTraceConfigureLastBranchRecord, LoadError> ResolveTraceConfigureLastBranchRecord() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTraceConfigureLastBranchRecord>(s_cache, ModuleName, "TraceConfigureLastBranchRecord");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeTraceConfigureLastBranchRecord(std::uint64_t traceId, std::uint32_t lbrConfiguration, const void* events, std::uint32_t eventCount) noexcept
{
    const auto fn = ResolveTraceConfigureLastBranchRecord();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, lbrConfiguration, events, eventCount);
}
/// @brief Dynamic wrapper for `TraceQueryInformation` (ord=1242 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnTraceQueryInformation = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceId, std::uint32_t informationClass, void* traceInformation, std::uint32_t informationLength, std::uint32_t* returnLength);
[[nodiscard]] inline std::expected<TFnTraceQueryInformation, LoadError> ResolveTraceQueryInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTraceQueryInformation>(s_cache, ModuleName, "TraceQueryInformation");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeTraceQueryInformation(std::uint64_t traceId, std::uint32_t informationClass, void* traceInformation, std::uint32_t informationLength, std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveTraceQueryInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, informationClass, traceInformation, informationLength, returnLength);
}
/// @brief Dynamic wrapper for `TraceSetInformation` (ord=1243 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnTraceSetInformation = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceId, std::uint32_t informationClass, void* traceInformation, std::uint32_t informationLength);
[[nodiscard]] inline std::expected<TFnTraceSetInformation, LoadError> ResolveTraceSetInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTraceSetInformation>(s_cache, ModuleName, "TraceSetInformation");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeTraceSetInformation(std::uint64_t traceId, std::uint32_t informationClass, void* traceInformation, std::uint32_t informationLength) noexcept
{
    const auto fn = ResolveTraceSetInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, informationClass, traceInformation, informationLength);
}
/// @brief Dynamic wrapper for `UnsubscribeServiceChangeNotifications` (ord=1244 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnUnsubscribeServiceChangeNotifications = void(CBNT_WINAPI*)(void* pSubscription);
[[nodiscard]] inline std::expected<TFnUnsubscribeServiceChangeNotifications, LoadError> ResolveUnsubscribeServiceChangeNotifications() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUnsubscribeServiceChangeNotifications>(s_cache, ModuleName, "UnsubscribeServiceChangeNotifications");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeUnsubscribeServiceChangeNotifications(void* pSubscription) noexcept
{
    const auto fn = ResolveUnsubscribeServiceChangeNotifications();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pSubscription);
    return {};
}
/// @brief Dynamic wrapper for `WaitServiceState` (ord=1245 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnWaitServiceState = std::uint32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwNotify, std::uint32_t dwTimeout, HANDLE hCancelEvent);
[[nodiscard]] inline std::expected<TFnWaitServiceState, LoadError> ResolveWaitServiceState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWaitServiceState>(s_cache, ModuleName, "WaitServiceState");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWaitServiceState(SC_HANDLE hService, std::uint32_t dwNotify, std::uint32_t dwTimeout, HANDLE hCancelEvent) noexcept
{
    const auto fn = ResolveWaitServiceState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwNotify, dwTimeout, hCancelEvent);
}
} // namespace CbNt::Layers::SecHost
// clang-format on
