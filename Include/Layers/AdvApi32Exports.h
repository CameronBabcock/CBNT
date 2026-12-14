#pragma once
// clang-format off

/// @file AdvApi32Exports.h
/// @brief Complete Build 10.0.26340.10032 C++23 export catalog & oracle-verified dynamic resolvers for advapi32.dll.
/// @note Win32 advanced security/registry/SCM wrapper (above sechost.dll + kernelbase.dll + ntdll.dll).
///       Total exports: 854 | Typed wrappers: 854/854 (100.0%: 854 semantic + 0 guarded oracle slot-count) | SysWOW64 oracle-verified: 853 | Data: 0 | Untyped: 0 | Forwarded: 96 | Undocumented: 806 | Added in 26340: 2.

#include "LayerCommon.h"

#include "../CBNT/LegacyDigest.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

namespace CbNt::Layers::AdvApi32
{
inline constexpr const wchar_t* ModuleName = L"advapi32.dll";
inline constexpr std::string_view ModuleId = "advapi32";
inline constexpr std::size_t kExportCount = 854U;
inline constexpr std::size_t kTypedWrapperCount = 854U;
inline constexpr std::size_t kSemanticTypedCount = 854U;
inline constexpr std::size_t kOracleSlotCount = 0U;
inline constexpr std::size_t kOracleVerifiedCount = 853U;
inline constexpr std::size_t kDataExportCount = 0U;
inline constexpr std::size_t kRetiredForwarderCount = 0U;
inline constexpr std::size_t kUntypedExportCount = 0U;
inline constexpr std::size_t kForwardedCount = 96U;
inline constexpr std::size_t kUndocumentedCount = 806U;
inline constexpr std::size_t kAddedIn26340Count = 2U;

inline constexpr std::array<ExportDescriptor, 854U> kExports{{
    ExportDescriptor{ "", 1000U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "A_SHAFinal", 1002U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 2, true, "NTDLL.A_SHAFinal", "GeneralExports", AbiSource::NtdllForwarderVerified, 8, false },
    ExportDescriptor{ "A_SHAInit", 1003U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 1, true, "NTDLL.A_SHAInit", "GeneralExports", AbiSource::NtdllForwarderVerified, 4, false },
    ExportDescriptor{ "A_SHAUpdate", 1004U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 3, true, "NTDLL.A_SHAUpdate", "GeneralExports", AbiSource::NtdllForwarderVerified, 12, false },
    ExportDescriptor{ "AbortSystemShutdownA", 1005U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "AbortSystemShutdownW", 1006U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "AccessCheck", 1007U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "AccessCheckAndAuditAlarmA", 1008U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "AccessCheckAndAuditAlarmW", 1009U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "AccessCheckByType", 1010U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 44, false },
    ExportDescriptor{ "AccessCheckByTypeAndAuditAlarmA", 1011U, ExportKind::Function, DocStatus::Undocumented, 26100U, 16, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 64, false },
    ExportDescriptor{ "AccessCheckByTypeAndAuditAlarmW", 1012U, ExportKind::Function, DocStatus::Undocumented, 26100U, 16, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 64, false },
    ExportDescriptor{ "AccessCheckByTypeResultList", 1013U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 44, false },
    ExportDescriptor{ "AccessCheckByTypeResultListAndAuditAlarmA", 1014U, ExportKind::Function, DocStatus::Undocumented, 26100U, 16, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 64, false },
    ExportDescriptor{ "AccessCheckByTypeResultListAndAuditAlarmByHandleA", 1015U, ExportKind::Function, DocStatus::Undocumented, 26100U, 17, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 68, false },
    ExportDescriptor{ "AccessCheckByTypeResultListAndAuditAlarmByHandleW", 1016U, ExportKind::Function, DocStatus::Undocumented, 26100U, 17, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 68, false },
    ExportDescriptor{ "AccessCheckByTypeResultListAndAuditAlarmW", 1017U, ExportKind::Function, DocStatus::Undocumented, 26100U, 16, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 64, false },
    ExportDescriptor{ "AddAccessAllowedAce", 1018U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "AddAccessAllowedAceEx", 1019U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "AddAccessAllowedObjectAce", 1020U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "AddAccessDeniedAce", 1021U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "AddAccessDeniedAceEx", 1022U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "AddAccessDeniedObjectAce", 1023U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "AddAce", 1024U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "AddAuditAccessAce", 1025U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "AddAuditAccessAceEx", 1026U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "AddAuditAccessObjectAce", 1027U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "AddConditionalAce", 1028U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "AddMandatoryAce", 1029U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "KERNELBASE.AddMandatoryAce", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "AddUsersToEncryptedFile", 1030U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AddUsersToEncryptedFileEx", 1031U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "AdjustTokenGroups", 1032U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "AdjustTokenPrivileges", 1033U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "AllocateAndInitializeSid", 1034U, ExportKind::Function, DocStatus::Documented, 26100U, 11, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "AllocateLocallyUniqueId", 1035U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "AreAllAccessesGranted", 1036U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AreAnyAccessesGranted", 1037U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditComputeEffectivePolicyBySid", 1038U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "AuditComputeEffectivePolicyByToken", 1039U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "AuditEnumerateCategories", 1040U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "AuditEnumeratePerUserPolicy", 1041U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "AuditEnumerateSubCategories", 1042U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "AuditFree", 1043U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "AuditLookupCategoryGuidFromCategoryId", 1044U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditLookupCategoryIdFromCategoryGuid", 1045U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditLookupCategoryNameA", 1046U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditLookupCategoryNameW", 1047U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditLookupSubCategoryNameA", 1048U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditLookupSubCategoryNameW", 1049U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditQueryGlobalSaclA", 1050U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditQueryGlobalSaclW", 1051U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditQueryPerUserPolicy", 1052U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "AuditQuerySecurity", 1053U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditQuerySystemPolicy", 1054U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "AuditSetGlobalSaclA", 1055U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditSetGlobalSaclW", 1056U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditSetPerUserPolicy", 1057U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "AuditSetSecurity", 1058U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "AuditSetSystemPolicy", 1059U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "BackupEventLogA", 1060U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "BackupEventLogW", 1061U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "BaseRegCloseKey", 1062U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "BaseRegCreateKey", 1063U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "BaseRegDeleteKeyEx", 1064U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "BaseRegDeleteValue", 1065U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "BaseRegFlushKey", 1066U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "BaseRegGetVersion", 1067U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "BaseRegLoadKey", 1068U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "BaseRegOpenKey", 1069U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "BaseRegRestoreKey", 1070U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "BaseRegSaveKeyEx", 1071U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "BaseRegSetKeySecurity", 1072U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "BaseRegSetValue", 1073U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "BaseRegUnLoadKey", 1074U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "BuildExplicitAccessWithNameA", 1075U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BuildExplicitAccessWithNameW", 1076U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BuildImpersonateExplicitAccessWithNameA", 1077U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "BuildImpersonateExplicitAccessWithNameW", 1078U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "BuildImpersonateTrusteeA", 1079U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "BuildImpersonateTrusteeW", 1080U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "BuildSecurityDescriptorA", 1081U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "BuildSecurityDescriptorW", 1082U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "BuildTrusteeWithNameA", 1083U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "BuildTrusteeWithNameW", 1084U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "BuildTrusteeWithObjectsAndNameA", 1085U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "BuildTrusteeWithObjectsAndNameW", 1086U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "BuildTrusteeWithObjectsAndSidA", 1087U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BuildTrusteeWithObjectsAndSidW", 1088U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "BuildTrusteeWithSidA", 1089U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "BuildTrusteeWithSidW", 1090U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CancelOverlappedAccess", 1091U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "ChangeServiceConfig2A", 1092U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ChangeServiceConfig2W", 1093U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ChangeServiceConfigA", 1094U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "Services", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "ChangeServiceConfigW", 1095U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "Services", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "CheckForHiberboot", 1096U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CheckTokenMembership", 1097U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ClearEventLogA", 1098U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ClearEventLogW", 1099U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CloseCodeAuthzLevel", 1100U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CloseEncryptedFileRaw", 1101U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CloseEventLog", 1102U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CloseServiceHandle", 1103U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Services", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CloseThreadWaitChainSession", 1104U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CloseTrace", 1105U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CommandLineFromMsiDescriptor", 1106U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "ComputeAccessTokenFromCodeAuthzLevel", 1107U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "ControlService", 1108U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ControlServiceExA", 1109U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "ControlServiceExW", 1110U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "ControlTraceA", 1111U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "ControlTraceW", 1112U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "ConvertAccessToSecurityDescriptorA", 1113U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "ConvertAccessToSecurityDescriptorW", 1114U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "ConvertSDToStringSDDomainW", 1115U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "ConvertSDToStringSDRootDomainA", 1116U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "ConvertSDToStringSDRootDomainW", 1117U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "ConvertSecurityDescriptorToAccessA", 1118U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "ConvertSecurityDescriptorToAccessNamedA", 1119U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "ConvertSecurityDescriptorToAccessNamedW", 1120U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "ConvertSecurityDescriptorToAccessW", 1121U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "ConvertSecurityDescriptorToStringSecurityDescriptorA", 1122U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "ConvertSecurityDescriptorToStringSecurityDescriptorW", 1123U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "ConvertSidToStringSidA", 1124U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ConvertSidToStringSidW", 1125U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ConvertStringSDToSDDomainA", 1126U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "ConvertStringSDToSDDomainW", 1127U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "ConvertStringSDToSDRootDomainA", 1128U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "ConvertStringSDToSDRootDomainW", 1129U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "ConvertStringSecurityDescriptorToSecurityDescriptorA", 1130U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "ConvertStringSecurityDescriptorToSecurityDescriptorW", 1131U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "ConvertStringSidToSidA", 1132U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ConvertStringSidToSidW", 1133U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ConvertToAutoInheritPrivateObjectSecurity", 1134U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CopySid", 1135U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CreateCodeAuthzLevel", 1136U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CreatePrivateObjectSecurity", 1137U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CreatePrivateObjectSecurityEx", 1138U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "CreatePrivateObjectSecurityWithMultipleInheritance", 1139U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "CreateProcessAsUserA", 1140U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "CreateProcessAsUserW", 1141U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "CreateProcessWithLogonW", 1142U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "CreateProcessWithTokenW", 1143U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "CreateRestrictedToken", 1144U, ExportKind::Function, DocStatus::Documented, 26100U, 9, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "CreateServiceA", 1145U, ExportKind::Function, DocStatus::Undocumented, 26100U, 13, true, "", "Services", AbiSource::SdkOracleVerified, 52, false },
    ExportDescriptor{ "CreateServiceEx", 1146U, ExportKind::Function, DocStatus::Undocumented, 26100U, 14, true, "", "Services", AbiSource::CrossDllOracleVerified, 56, false },
    ExportDescriptor{ "CreateServiceW", 1147U, ExportKind::Function, DocStatus::Undocumented, 26100U, 13, true, "", "Services", AbiSource::SdkOracleVerified, 52, false },
    ExportDescriptor{ "CreateTraceInstanceId", 1148U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "ntdll.EtwCreateTraceInstanceId", "GeneralExports", AbiSource::NtdllForwarderVerified, 8, false },
    ExportDescriptor{ "CreateWellKnownSid", 1149U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredBackupCredentials", 1150U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CredDeleteA", 1151U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredDeleteW", 1152U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredEncryptAndMarshalBinaryBlob", 1153U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CredEnumerateA", 1154U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredEnumerateW", 1155U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredFindBestCredentialA", 1156U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CredFindBestCredentialW", 1157U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CredFree", 1158U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CredGetSessionTypes", 1159U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CredGetTargetInfoA", 1160U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredGetTargetInfoW", 1161U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredIsMarshaledCredentialA", 1162U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CredIsMarshaledCredentialW", 1163U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CredIsProtectedA", 1164U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CredIsProtectedW", 1165U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CredMarshalCredentialA", 1166U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredMarshalCredentialW", 1167U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredProfileLoaded", 1168U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "CredProfileLoadedEx", 1169U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CredProfileUnloaded", 1170U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "CredProtectA", 1171U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CredProtectW", 1172U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CredReadA", 1173U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CredReadByTokenHandle", 1174U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CredReadDomainCredentialsA", 1175U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredReadDomainCredentialsW", 1176U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredReadW", 1177U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CredRenameA", 1178U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CredRenameW", 1179U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CredRestoreCredentials", 1180U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredUnmarshalCredentialA", 1181U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredUnmarshalCredentialW", 1182U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredUnprotectA", 1183U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CredUnprotectW", 1184U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CredWriteA", 1185U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CredWriteDomainCredentialsA", 1186U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredWriteDomainCredentialsW", 1187U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CredWriteW", 1188U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CredpConvertCredential", 1189U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredpConvertOneCredentialSize", 1190U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CredpConvertTargetInfo", 1191U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CredpDecodeCredential", 1192U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CredpEncodeCredential", 1193U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CredpEncodeSecret", 1194U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CryptAcquireContextA", 1195U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CryptAcquireContextW", 1196U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CryptContextAddRef", 1197U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CryptCreateHash", 1198U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CryptDecrypt", 1199U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CryptDeriveKey", 1200U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CryptDestroyHash", 1201U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CryptDestroyKey", 1202U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CryptDuplicateHash", 1203U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptDuplicateKey", 1204U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptEncrypt", 1205U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CryptEnumProviderTypesA", 1206U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CryptEnumProviderTypesW", 1207U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CryptEnumProvidersA", 1208U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CryptEnumProvidersW", 1209U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CryptExportKey", 1210U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CryptGenKey", 1211U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptGenRandom", 1212U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CryptGetDefaultProviderA", 1213U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CryptGetDefaultProviderW", 1214U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CryptGetHashParam", 1215U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CryptGetKeyParam", 1216U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CryptGetProvParam", 1217U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CryptGetUserKey", 1218U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CryptHashData", 1219U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptHashSessionKey", 1220U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CryptImportKey", 1221U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CryptReleaseContext", 1222U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CryptSetHashParam", 1223U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptSetKeyParam", 1224U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptSetProvParam", 1225U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptSetProviderA", 1226U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CryptSetProviderExA", 1227U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptSetProviderExW", 1228U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CryptSetProviderW", 1229U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CryptSignHashA", 1230U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CryptSignHashW", 1231U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CryptVerifySignatureA", 1232U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CryptVerifySignatureW", 1233U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CveEventWrite", 1234U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "KERNELBASE.CveEventWrite", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DecryptFileA", 1235U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DecryptFileW", 1236U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DeleteAce", 1237U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DeleteService", 1238U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Services", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DeregisterEventSource", 1239U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DestroyPrivateObjectSecurity", 1240U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DuplicateEncryptionInfoFile", 1241U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "DuplicateToken", 1242U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DuplicateTokenEx", 1243U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "EnableTrace", 1244U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "EnableTraceEx", 1245U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 48, false },
    ExportDescriptor{ "EnableTraceEx2", 1246U, ExportKind::Function, DocStatus::Documented, 26100U, 8, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "EncryptFileA", 1247U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "EncryptFileW", 1248U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "EncryptedFileKeyInfo", 1249U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "EncryptionDisable", 1250U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "EnumDependentServicesA", 1251U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Services", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "EnumDependentServicesW", 1252U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Services", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "EnumDynamicTimeZoneInformation", 1253U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "EnumServiceGroupW", 1254U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "Services", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "EnumServicesStatusA", 1255U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "Services", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "EnumServicesStatusExA", 1256U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "Services", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "EnumServicesStatusExW", 1257U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "Services", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "EnumServicesStatusW", 1258U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "Services", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "EnumerateTraceGuids", 1259U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "EnumerateTraceGuidsEx", 1260U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "EqualDomainSid", 1261U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "EqualPrefixSid", 1262U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "EqualSid", 1263U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "EventAccessControl", 1264U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "EventAccessQuery", 1265U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "EventAccessRemove", 1266U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "EventActivityIdControl", 1267U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "ntdll.EtwEventActivityIdControl", "GeneralExports", AbiSource::NtdllForwarderVerified, 8, false },
    ExportDescriptor{ "EventEnabled", 1268U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "ntdll.EtwEventEnabled", "GeneralExports", AbiSource::NtdllForwarderVerified, 12, false },
    ExportDescriptor{ "EventProviderEnabled", 1269U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "ntdll.EtwEventProviderEnabled", "GeneralExports", AbiSource::NtdllForwarderVerified, 20, false },
    ExportDescriptor{ "EventRegister", 1270U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "ntdll.EtwEventRegister", "GeneralExports", AbiSource::NtdllForwarderVerified, 16, false },
    ExportDescriptor{ "EventSetInformation", 1271U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "ntdll.EtwEventSetInformation", "GeneralExports", AbiSource::NtdllForwarderVerified, 20, false },
    ExportDescriptor{ "EventUnregister", 1272U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "ntdll.EtwEventUnregister", "GeneralExports", AbiSource::NtdllForwarderVerified, 8, false },
    ExportDescriptor{ "EventWrite", 1273U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "ntdll.EtwEventWrite", "GeneralExports", AbiSource::NtdllForwarderVerified, 20, false },
    ExportDescriptor{ "EventWriteEndScenario", 1274U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "ntdll.EtwEventWriteEndScenario", "GeneralExports", AbiSource::NtdllForwarderVerified, 20, false },
    ExportDescriptor{ "EventWriteEx", 1275U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 8, true, "ntdll.EtwEventWriteEx", "GeneralExports", AbiSource::NtdllForwarderVerified, 40, false },
    ExportDescriptor{ "EventWriteStartScenario", 1276U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "ntdll.EtwEventWriteStartScenario", "GeneralExports", AbiSource::NtdllForwarderVerified, 20, false },
    ExportDescriptor{ "EventWriteString", 1277U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "ntdll.EtwEventWriteString", "GeneralExports", AbiSource::NtdllForwarderVerified, 24, false },
    ExportDescriptor{ "EventWriteTransfer", 1278U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 6, true, "ntdll.EtwEventWriteTransfer", "GeneralExports", AbiSource::NtdllForwarderVerified, 28, false },
    ExportDescriptor{ "FileEncryptionStatusA", 1279U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "FileEncryptionStatusW", 1280U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "FindFirstFreeAce", 1281U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "FlushEfsCache", 1282U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "FlushTraceA", 1283U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "FlushTraceW", 1284U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "FreeEncryptedFileKeyInfo", 1285U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "FreeEncryptedFileMetadata", 1286U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "FreeEncryptionCertificateHashList", 1287U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "FreeInheritedFromArray", 1288U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "FreeSid", 1289U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetAccessPermissionsForObjectA", 1290U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "GetAccessPermissionsForObjectW", 1291U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "GetAce", 1292U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "GetAclInformation", 1293U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "GetAuditedPermissionsFromAclA", 1294U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "GetAuditedPermissionsFromAclW", 1295U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "GetCurrentHwProfileA", 1296U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetCurrentHwProfileW", 1297U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetDynamicTimeZoneInformationEffectiveYears", 1298U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "GetEffectiveRightsFromAclA", 1299U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "GetEffectiveRightsFromAclW", 1300U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "GetEncryptedFileMetadata", 1301U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "GetEventLogInformation", 1302U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "GetExplicitEntriesFromAclA", 1303U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "GetExplicitEntriesFromAclW", 1304U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "GetFileSecurityA", 1305U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "GetFileSecurityW", 1306U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "GetInformationCodeAuthzLevelW", 1307U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "GetInformationCodeAuthzPolicyW", 1308U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "GetInheritanceSourceA", 1309U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "GetInheritanceSourceW", 1310U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "GetKernelObjectSecurity", 1311U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "GetLengthSid", 1312U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetLocalManagedApplicationData", 1313U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "GetLocalManagedApplications", 1314U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "GetManagedApplicationCategories", 1315U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "GetManagedApplications", 1316U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "GetMultipleTrusteeA", 1317U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetMultipleTrusteeOperationA", 1318U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetMultipleTrusteeOperationW", 1319U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetMultipleTrusteeW", 1320U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetNamedSecurityInfoA", 1321U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "GetNamedSecurityInfoExA", 1322U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "GetNamedSecurityInfoExW", 1323U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "GetNamedSecurityInfoW", 1324U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "GetNumberOfEventLogRecords", 1325U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "GetOldestEventLogRecord", 1326U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "GetOverlappedAccessResults", 1327U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "GetPrivateObjectSecurity", 1328U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "GetSecurityDescriptorControl", 1329U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "GetSecurityDescriptorDacl", 1330U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "GetSecurityDescriptorGroup", 1331U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "GetSecurityDescriptorLength", 1332U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetSecurityDescriptorOwner", 1333U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "GetSecurityDescriptorRMControl", 1334U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "GetSecurityDescriptorSacl", 1335U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "GetSecurityInfo", 1336U, ExportKind::Function, DocStatus::Documented, 26100U, 8, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "GetSecurityInfoExA", 1337U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "GetSecurityInfoExW", 1338U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "GetServiceDisplayNameA", 1339U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "GetServiceDisplayNameW", 1340U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "GetServiceKeyNameA", 1341U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "GetServiceKeyNameW", 1342U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "GetSidIdentifierAuthority", 1343U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetSidLengthRequired", 1344U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetSidSubAuthority", 1345U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "GetSidSubAuthorityCount", 1346U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetStringConditionFromBinary", 1347U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "GetThreadWaitChain", 1348U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "GetTokenInformation", 1349U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "GetTraceEnableFlags", 1350U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "ntdll.EtwGetTraceEnableFlags", "GeneralExports", AbiSource::NtdllForwarderVerified, 8, false },
    ExportDescriptor{ "GetTraceEnableLevel", 1351U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "ntdll.EtwGetTraceEnableLevel", "GeneralExports", AbiSource::NtdllForwarderVerified, 8, false },
    ExportDescriptor{ "GetTraceLoggerHandle", 1352U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "ntdll.EtwGetTraceLoggerHandle", "GeneralExports", AbiSource::NtdllForwarderVerified, 4, false },
    ExportDescriptor{ "GetTrusteeFormA", 1353U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetTrusteeFormW", 1354U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetTrusteeNameA", 1355U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetTrusteeNameW", 1356U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetTrusteeTypeA", 1357U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetTrusteeTypeW", 1358U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetUserNameA", 1359U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "GetUserNameW", 1360U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "GetWindowsAccountDomainSid", 1361U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "I_QueryTagInformation", 1362U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-service-private-l1-1-0.I_QueryTagInformation", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "I_ScGetCurrentGroupStateW", 1001U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "I_ScIsSecurityProcess", 1363U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 0, true, "api-ms-win-service-private-l1-1-0.I_ScIsSecurityProcess", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "I_ScPnPGetServiceName", 1364U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-service-private-l1-1-0.I_ScPnPGetServiceName", "Services", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "I_ScQueryServiceConfig", 1365U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-service-private-l1-1-0.I_ScQueryServiceConfig", "Services", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "I_ScRegisterPreshutdownRestart", 1366U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-service-private-l1-1-1.I_ScRegisterPreshutdownRestart", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "I_ScReparseServiceDatabase", 1367U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Services", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "I_ScSendPnPMessage", 1368U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 6, true, "api-ms-win-service-private-l1-1-0.I_ScSendPnPMessage", "GeneralExports", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "I_ScSendTSMessage", 1369U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "api-ms-win-service-private-l1-1-0.I_ScSendTSMessage", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "I_ScSetServiceBitsA", 1370U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Services", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "I_ScSetServiceBitsW", 1371U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Services", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "I_ScValidatePnPService", 1372U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "api-ms-win-service-private-l1-1-0.I_ScValidatePnPService", "Services", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "IdentifyCodeAuthzLevelW", 1373U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "ImpersonateAnonymousToken", 1374U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ImpersonateLoggedOnUser", 1375U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ImpersonateNamedPipeClient", 1376U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ImpersonateSelf", 1377U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "InitializeAcl", 1378U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "InitializeSecurityDescriptor", 1379U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "InitializeSid", 1380U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "InitiateShutdownA", 1381U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "InitiateShutdownW", 1382U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "InitiateSystemShutdownA", 1383U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "InitiateSystemShutdownExA", 1384U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "InitiateSystemShutdownExW", 1385U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "InitiateSystemShutdownW", 1386U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "InstallApplication", 1387U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "IsTextUnicode", 1388U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "IsTokenRestricted", 1389U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "IsTokenUntrusted", 1390U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "IsValidAcl", 1391U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "IsValidRelativeSecurityDescriptor", 1392U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "KERNELBASE.IsValidRelativeSecurityDescriptor", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "IsValidSecurityDescriptor", 1393U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "IsValidSid", 1394U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "IsWellKnownSid", 1395U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "LockServiceDatabase", 1396U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Services", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "LogoffSecondaryUserFromSessionW", 1397U, ExportKind::Function, DocStatus::Undocumented, 26340U, 0, true, "", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "LogonSecondaryUserIntoSessionW", 1398U, ExportKind::Function, DocStatus::Undocumented, 26340U, 0, true, "", "GeneralExports", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "LogonUserA", 1399U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "LogonUserExA", 1400U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 40, false },
    ExportDescriptor{ "LogonUserExExW", 1401U, ExportKind::Function, DocStatus::Documented, 26100U, 11, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 44, false },
    ExportDescriptor{ "LogonUserExW", 1402U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 40, false },
    ExportDescriptor{ "LogonUserW", 1403U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "LookupAccountNameA", 1404U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "LookupAccountNameW", 1405U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "LookupAccountSidA", 1406U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "LookupAccountSidW", 1407U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "LookupPrivilegeDisplayNameA", 1408U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "LookupPrivilegeDisplayNameW", 1409U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "LookupPrivilegeNameA", 1410U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "LookupPrivilegeNameW", 1411U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "LookupPrivilegeValueA", 1412U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LookupPrivilegeValueW", 1413U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LookupSecurityDescriptorPartsA", 1414U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "LookupSecurityDescriptorPartsW", 1415U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "LsaAddAccountRights", 1416U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaAddPrivilegesToAccount", 1417U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "LsaClearAuditLog", 1418U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "LsaClose", 1419U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "LsaConfigureAutoLogonCredentials", 1420U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "LsaCreateAccount", 1421U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaCreateSecret", 1422U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaCreateTrustedDomain", 1423U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaCreateTrustedDomainEx", 1424U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "LsaDelete", 1425U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "LsaDeleteTrustedDomain", 1426U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "LsaDisableUserArso", 1427U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "LsaEnableUserArso", 1428U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "LsaEnumerateAccountRights", 1429U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "LsaEnumerateAccounts", 1430U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "LsaEnumerateAccountsWithUserRight", 1431U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaEnumeratePrivileges", 1432U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "LsaEnumeratePrivilegesOfAccount", 1433U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "LsaEnumerateTrustedDomains", 1434U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "LsaEnumerateTrustedDomainsEx", 1435U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "LsaFreeMemory", 1436U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "LsaGetAppliedCAPIDs", 1437U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "LsaGetDeviceRegistrationInfo", 1438U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "LsaGetQuotasForAccount", 1439U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "LsaGetRemoteUserName", 1440U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "LsaGetSystemAccessAccount", 1441U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "LsaGetUserName", 1442U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "LsaICLookupNames", 1443U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 40, false },
    ExportDescriptor{ "LsaICLookupNamesWithCreds", 1444U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 48, false },
    ExportDescriptor{ "LsaICLookupSids", 1445U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "LsaICLookupSidsWithCreds", 1446U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 48, false },
    ExportDescriptor{ "LsaInvokeTrustScanner", 1447U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "LsaIsUserArsoAllowed", 1448U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "LsaIsUserArsoEnabled", 1449U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "LsaLookupNames", 1450U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "LsaLookupNames2", 1451U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "LsaLookupPrivilegeDisplayName", 1452U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaLookupPrivilegeName", 1453U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaLookupPrivilegeValue", 1454U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaLookupSids", 1455U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "LsaLookupSids2", 1456U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "LsaManageSidNameMapping", 1457U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "LsaNtStatusToWinError", 1458U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "LsaOpenAccount", 1459U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaOpenPolicy", 1460U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaOpenPolicySce", 1461U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaOpenSecret", 1462U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaOpenTrustedDomain", 1463U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaOpenTrustedDomainByName", 1464U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaProfileDeleted", 1465U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "LsaPurgeLocalSystemAccessTable", 1466U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "LsaQueryCAPs", 1467U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "LsaQueryDomainInformationPolicy", 1468U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaQueryForestTrustInformation", 1469U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaQueryForestTrustInformation2", 1470U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaQueryInfoTrustedDomain", 1471U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaQueryInformationPolicy", 1472U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaQueryLocalSystemAccess", 1473U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "LsaQueryLocalSystemAccessAll", 1474U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "LsaQuerySecret", 1475U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "LsaQuerySecurityObject", 1476U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaQueryTrustedDomainInfo", 1477U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaQueryTrustedDomainInfoByName", 1478U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaRemoveAccountRights", 1479U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "LsaRemovePrivilegesFromAccount", 1480U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaRetrievePrivateData", 1481U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaSetCAPs", 1482U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaSetDomainInformationPolicy", 1483U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaSetForestTrustInformation", 1484U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "LsaSetForestTrustInformation2", 1485U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "LsaSetInformationPolicy", 1486U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaSetInformationTrustedDomain", 1487U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaSetLocalSystemAccess", 1488U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "LsaSetQuotasForAccount", 1489U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "LsaSetSecret", 1490U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaSetSecurityObject", 1491U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaSetSystemAccessAccount", 1492U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "LsaSetTrustedDomainInfoByName", 1493U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaSetTrustedDomainInformation", 1494U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "LsaStorePrivateData", 1495U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "LsaValidateProcUniqueLuid", 1496U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "MD4Final", 1497U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "NTDLL.MD4Final", "GeneralExports", AbiSource::NtdllForwarderVerified, 4, false },
    ExportDescriptor{ "MD4Init", 1498U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "NTDLL.MD4Init", "GeneralExports", AbiSource::NtdllForwarderVerified, 4, false },
    ExportDescriptor{ "MD4Update", 1499U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "NTDLL.MD4Update", "GeneralExports", AbiSource::NtdllForwarderVerified, 12, false },
    ExportDescriptor{ "MD5Final", 1500U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "NTDLL.MD5Final", "GeneralExports", AbiSource::NtdllForwarderVerified, 4, false },
    ExportDescriptor{ "MD5Init", 1501U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "NTDLL.MD5Init", "GeneralExports", AbiSource::NtdllForwarderVerified, 4, false },
    ExportDescriptor{ "MD5Update", 1502U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "NTDLL.MD5Update", "GeneralExports", AbiSource::NtdllForwarderVerified, 12, false },
    ExportDescriptor{ "MIDL_user_free_Ext", 1503U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "MSChapSrvChangePassword", 1504U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "MSChapSrvChangePassword2", 1505U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "MakeAbsoluteSD", 1506U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 44, false },
    ExportDescriptor{ "MakeAbsoluteSD2", 1507U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "MakeSelfRelativeSD", 1508U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "MapGenericMask", 1509U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NotifyBootConfigStatus", 1510U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "NotifyChangeEventLog", 1511U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "NotifyServiceStatusChange", 1512U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NotifyServiceStatusChangeA", 1513U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NotifyServiceStatusChangeW", 1514U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "NpGetUserName", 1515U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "ObjectCloseAuditAlarmA", 1516U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ObjectCloseAuditAlarmW", 1517U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ObjectDeleteAuditAlarmA", 1518U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ObjectDeleteAuditAlarmW", 1519U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ObjectOpenAuditAlarmA", 1520U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 48, false },
    ExportDescriptor{ "ObjectOpenAuditAlarmW", 1521U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 48, false },
    ExportDescriptor{ "ObjectPrivilegeAuditAlarmA", 1522U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "ObjectPrivilegeAuditAlarmW", 1523U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "OpenBackupEventLogA", 1524U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "OpenBackupEventLogW", 1525U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "OpenEncryptedFileRawA", 1526U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OpenEncryptedFileRawW", 1527U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OpenEventLogA", 1528U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "OpenEventLogW", 1529U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "OpenProcessToken", 1530U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OpenSCManagerA", 1531U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OpenSCManagerW", 1532U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OpenServiceA", 1533U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OpenServiceW", 1534U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "OpenThreadToken", 1535U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "OpenThreadWaitChainSession", 1536U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "OpenTraceA", 1537U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "OpenTraceW", 1538U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "OperationEnd", 1539U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "OperationStart", 1540U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PerfAddCounters", 1541U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PerfCloseQueryHandle", 1542U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PerfCreateInstance", 1543U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "api-ms-win-core-perfcounters-l1-2-0.PerfCreateInstance", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "PerfDecrementULongCounterValue", 1544U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "api-ms-win-core-perfcounters-l1-2-0.PerfDecrementULongCounterValue", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "PerfDecrementULongLongCounterValue", 1545U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "api-ms-win-core-perfcounters-l1-2-0.PerfDecrementULongLongCounterValue", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "PerfDeleteCounters", 1546U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PerfDeleteInstance", 1547U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "api-ms-win-core-perfcounters-l1-2-0.PerfDeleteInstance", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PerfEnumerateCounterSet", 1548U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "PerfEnumerateCounterSetInstances", 1549U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "PerfIncrementULongCounterValue", 1550U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "api-ms-win-core-perfcounters-l1-2-0.PerfIncrementULongCounterValue", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "PerfIncrementULongLongCounterValue", 1551U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "api-ms-win-core-perfcounters-l1-2-0.PerfIncrementULongLongCounterValue", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "PerfOpenQueryHandle", 1552U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PerfQueryCounterData", 1553U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "PerfQueryCounterInfo", 1554U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "PerfQueryCounterSetRegistrationInfo", 1555U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "PerfQueryInstance", 1556U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "api-ms-win-core-perfcounters-l1-2-0.PerfQueryInstance", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "PerfRegCloseKey", 1557U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "PerfRegEnumKey", 1558U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "PerfRegEnumValue", 1559U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "PerfRegQueryInfoKey", 1560U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 44, false },
    ExportDescriptor{ "PerfRegQueryValue", 1561U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "PerfRegSetValue", 1562U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "PerfSetCounterRefValue", 1563U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "api-ms-win-core-perfcounters-l1-2-0.PerfSetCounterRefValue", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "PerfSetCounterSetInfo", 1564U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-perfcounters-l1-2-0.PerfSetCounterSetInfo", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PerfSetULongCounterValue", 1565U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "api-ms-win-core-perfcounters-l1-2-0.PerfSetULongCounterValue", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "PerfSetULongLongCounterValue", 1566U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "api-ms-win-core-perfcounters-l1-2-0.PerfSetULongLongCounterValue", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "PerfStartProvider", 1567U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-perfcounters-l1-2-0.PerfStartProvider", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PerfStartProviderEx", 1568U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "api-ms-win-core-perfcounters-l1-2-0.PerfStartProviderEx", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PerfStopProvider", 1569U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-perfcounters-l1-2-0.PerfStopProvider", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PrivilegeCheck", 1570U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PrivilegedServiceAuditAlarmA", 1571U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "PrivilegedServiceAuditAlarmW", 1572U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "ProcessIdleTasks", 1573U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ProcessIdleTasksW", 1574U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "ProcessTrace", 1575U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "QueryAllTracesA", 1576U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "QueryAllTracesW", 1577U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "QueryLocalUserServiceName", 1578U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "QueryRecoveryAgentsOnEncryptedFile", 1579U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "QuerySecurityAccessMask", 1580U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "QueryServiceConfig2A", 1581U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Services", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "QueryServiceConfig2W", 1582U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Services", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "QueryServiceConfigA", 1583U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "QueryServiceConfigW", 1584U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "QueryServiceDynamicInformation", 1585U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "QueryServiceLockStatusA", 1586U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "QueryServiceLockStatusW", 1587U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "QueryServiceObjectSecurity", 1588U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "QueryServiceStatus", 1589U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Services", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "QueryServiceStatusEx", 1590U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Services", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "QueryTraceA", 1591U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "QueryTraceProcessingHandle", 1592U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "QueryTraceW", 1593U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "QueryUserServiceName", 1594U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Services", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "QueryUserServiceNameForContext", 1595U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "QueryUsersOnEncryptedFile", 1596U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ReadEncryptedFileRaw", 1597U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ReadEventLogA", 1598U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "ReadEventLogW", 1599U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "RegCloseKey", 1600U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Registry", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RegConnectRegistryA", 1601U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegConnectRegistryExA", 1602U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Registry", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RegConnectRegistryExW", 1603U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Registry", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RegConnectRegistryW", 1604U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegCopyTreeA", 1605U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegCopyTreeW", 1606U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegCreateKeyA", 1607U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegCreateKeyExA", 1608U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "Registry", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "RegCreateKeyExW", 1609U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "Registry", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "RegCreateKeyTransactedA", 1610U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "Registry", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "RegCreateKeyTransactedW", 1611U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "Registry", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "RegCreateKeyW", 1612U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegDeleteKeyA", 1613U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegDeleteKeyExA", 1614U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Registry", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RegDeleteKeyExW", 1615U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Registry", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RegDeleteKeyTransactedA", 1616U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Registry", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RegDeleteKeyTransactedW", 1617U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Registry", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RegDeleteKeyValueA", 1618U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegDeleteKeyValueW", 1619U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegDeleteKeyW", 1620U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegDeleteTreeA", 1621U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegDeleteTreeW", 1622U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegDeleteValueA", 1623U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegDeleteValueW", 1624U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegDisablePredefinedCache", 1625U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "Registry", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RegDisablePredefinedCacheEx", 1626U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "Registry", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RegDisableReflectionKey", 1627U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Registry", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RegEnableReflectionKey", 1628U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Registry", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RegEnumKeyA", 1629U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Registry", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RegEnumKeyExA", 1630U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "Registry", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "RegEnumKeyExW", 1631U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "Registry", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "RegEnumKeyW", 1632U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Registry", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RegEnumValueA", 1633U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "Registry", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "RegEnumValueW", 1634U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "Registry", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "RegFlushKey", 1635U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Registry", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RegGetKeySecurity", 1636U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Registry", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "RegGetValueA", 1637U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Registry", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "RegGetValueW", 1638U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Registry", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "RegLoadAppKeyA", 1639U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Registry", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "RegLoadAppKeyW", 1640U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Registry", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "RegLoadKeyA", 1641U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegLoadKeyW", 1642U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegLoadMUIStringA", 1643U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Registry", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "RegLoadMUIStringW", 1644U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Registry", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "RegNotifyChangeKeyValue", 1645U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Registry", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "RegOpenCurrentUser", 1646U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegOpenKeyA", 1647U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegOpenKeyExA", 1648U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Registry", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "RegOpenKeyExW", 1649U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "Registry", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "RegOpenKeyTransactedA", 1650U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Registry", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "RegOpenKeyTransactedW", 1651U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "Registry", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "RegOpenKeyW", 1652U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegOpenUserClassesRoot", 1653U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Registry", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RegOverridePredefKey", 1654U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegQueryInfoKeyA", 1655U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "Registry", AbiSource::CrossDllOracleVerified, 48, false },
    ExportDescriptor{ "RegQueryInfoKeyW", 1656U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "Registry", AbiSource::CrossDllOracleVerified, 48, false },
    ExportDescriptor{ "RegQueryMultipleValuesA", 1657U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Registry", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "RegQueryMultipleValuesW", 1658U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Registry", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "RegQueryReflectionKey", 1659U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegQueryValueA", 1660U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Registry", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "RegQueryValueExA", 1661U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Registry", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "RegQueryValueExW", 1662U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "Registry", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "RegQueryValueW", 1663U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Registry", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "RegRenameKey", 1664U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegReplaceKeyA", 1665U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Registry", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RegReplaceKeyW", 1666U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Registry", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RegRestoreKeyA", 1667U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegRestoreKeyW", 1668U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegSaveKeyA", 1669U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegSaveKeyExA", 1670U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Registry", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RegSaveKeyExW", 1671U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Registry", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RegSaveKeyW", 1672U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegSetKeySecurity", 1673U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegSetKeyValueA", 1674U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Registry", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RegSetKeyValueW", 1675U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Registry", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RegSetValueA", 1676U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Registry", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "RegSetValueExA", 1677U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Registry", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RegSetValueExW", 1678U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "Registry", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "RegSetValueW", 1679U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "Registry", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "RegUnLoadKeyA", 1680U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegUnLoadKeyW", 1681U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegisterEventSourceA", 1682U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegisterEventSourceW", 1683U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegisterIdleTask", 1684U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Registry", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "RegisterServiceCtrlHandlerA", 1685U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegisterServiceCtrlHandlerExA", 1686U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegisterServiceCtrlHandlerExW", 1687U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Registry", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RegisterServiceCtrlHandlerW", 1688U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RegisterTraceGuidsA", 1689U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 8, true, "ntdll.EtwRegisterTraceGuidsA", "Registry", AbiSource::NtdllForwarderVerified, 32, false },
    ExportDescriptor{ "RegisterTraceGuidsW", 1690U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 8, true, "ntdll.EtwRegisterTraceGuidsW", "Registry", AbiSource::NtdllForwarderVerified, 32, false },
    ExportDescriptor{ "RegisterWaitChainCOMCallback", 1691U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Registry", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RemoteRegEnumKeyWrapper", 1692U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "RemoteRegEnumValueWrapper", 1693U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "RemoteRegQueryInfoKeyWrapper", 1694U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 40, false },
    ExportDescriptor{ "RemoteRegQueryMultipleValues2Wrapper", 1695U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "RemoteRegQueryMultipleValuesWrapper", 1696U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "RemoteRegQueryValueWrapper", 1697U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "RemoveTraceCallback", 1698U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "sechost.RemoveTraceCallback", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RemoveUsersFromEncryptedFile", 1699U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ReportEventA", 1700U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "ReportEventW", 1701U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "RevertToSelf", 1702U, ExportKind::Function, DocStatus::Documented, 26100U, 0, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "SafeBaseRegGetKeySecurity", 1703U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SaferCloseLevel", 1704U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SaferComputeTokenFromLevel", 1705U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SaferCreateLevel", 1706U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SaferGetLevelInformation", 1707U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SaferGetPolicyInformation", 1708U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SaferIdentifyLevel", 1709U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SaferRecordEventLogEntry", 1710U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SaferSetLevelInformation", 1711U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SaferSetPolicyInformation", 1712U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SaferiChangeRegistryScope", 1713U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SaferiCompareTokenLevels", 1714U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SaferiIsDllAllowed", 1715U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SaferiIsExecutableFileType", 1716U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SaferiPopulateDefaultsInRegistry", 1717U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SaferiRecordEventLogEntry", 1718U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SaferiSearchMatchingHashRules", 1719U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SetAclInformation", 1720U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SetEncryptedFileMetadata", 1721U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SetEntriesInAccessListA", 1722U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SetEntriesInAccessListW", 1723U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SetEntriesInAclA", 1724U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SetEntriesInAclW", 1725U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SetEntriesInAuditListA", 1726U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SetEntriesInAuditListW", 1727U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SetFileSecurityA", 1728U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SetFileSecurityW", 1729U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SetInformationCodeAuthzLevelW", 1730U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SetInformationCodeAuthzPolicyW", 1731U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SetKernelObjectSecurity", 1732U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SetNamedSecurityInfoA", 1733U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SetNamedSecurityInfoExA", 1734U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "SetNamedSecurityInfoExW", 1735U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "SetNamedSecurityInfoW", 1736U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SetPrivateObjectSecurity", 1737U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SetPrivateObjectSecurityEx", 1738U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SetSecurityAccessMask", 1739U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SetSecurityDescriptorControl", 1740U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SetSecurityDescriptorDacl", 1741U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SetSecurityDescriptorGroup", 1742U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SetSecurityDescriptorOwner", 1743U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SetSecurityDescriptorRMControl", 1744U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SetSecurityDescriptorSacl", 1745U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SetSecurityInfo", 1746U, ExportKind::Function, DocStatus::Documented, 26100U, 7, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SetSecurityInfoExA", 1747U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "SetSecurityInfoExW", 1748U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "SetServiceBits", 1749U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SetServiceObjectSecurity", 1750U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SetServiceStatus", 1751U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "Services", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SetThreadToken", 1752U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SetTokenInformation", 1753U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "SecurityAndEntropy", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SetTraceCallback", 1754U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "sechost.SetTraceCallback", "GeneralExports", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SetUserFileEncryptionKey", 1755U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SetUserFileEncryptionKeyEx", 1756U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StartServiceA", 1757U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StartServiceCtrlDispatcherA", 1758U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Services", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "StartServiceCtrlDispatcherW", 1759U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Services", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "StartServiceW", 1760U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "Services", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StartTraceA", 1761U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StartTraceW", 1762U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StopTraceA", 1763U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StopTraceW", 1764U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SystemFunction001", 1765U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTBASE.SystemFunction001", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction002", 1766U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTBASE.SystemFunction002", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction003", 1767U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "CRYPTBASE.SystemFunction003", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SystemFunction004", 1768U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTBASE.SystemFunction004", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction005", 1769U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTBASE.SystemFunction005", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction006", 1770U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "CRYPTSP.SystemFunction006", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SystemFunction007", 1771U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "CRYPTSP.SystemFunction007", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SystemFunction008", 1772U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction008", "SecurityAndEntropy", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction009", 1773U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction009", "SecurityAndEntropy", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction010", 1774U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction010", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction011", 1775U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction011", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction012", 1776U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction012", "SecurityAndEntropy", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction013", 1777U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction013", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction014", 1778U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction014", "SecurityAndEntropy", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction015", 1779U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction015", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction016", 1780U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction016", "SecurityAndEntropy", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction017", 1781U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction018", 1782U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction018", "SecurityAndEntropy", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction019", 1783U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction020", 1784U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction020", "SecurityAndEntropy", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction021", 1785U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction021", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction022", 1786U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction022", "SecurityAndEntropy", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction023", 1787U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction023", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction024", 1788U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction024", "SecurityAndEntropy", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction025", 1789U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction025", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction026", 1790U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction026", "SecurityAndEntropy", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction027", 1791U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTSP.SystemFunction027", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction028", 1792U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "CRYPTBASE.SystemFunction028", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SystemFunction029", 1793U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "CRYPTBASE.SystemFunction029", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SystemFunction030", 1794U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "CRYPTSP.SystemFunction030", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SystemFunction031", 1795U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "CRYPTSP.SystemFunction031", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SystemFunction032", 1796U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "CRYPTSP.SystemFunction032", "SecurityAndEntropy", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "SystemFunction033", 1797U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "CRYPTSP.SystemFunction033", "SecurityAndEntropy", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "SystemFunction034", 1798U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTBASE.SystemFunction034", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction035", 1799U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "CRYPTSP.CheckSignatureInFile", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SystemFunction036", 1800U, ExportKind::Forwarded, DocStatus::PartiallyDocumented, 26100U, 2, true, "CRYPTBASE.SystemFunction036", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SystemFunction040", 1801U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTBASE.SystemFunction040", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SystemFunction041", 1802U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 3, true, "CRYPTBASE.SystemFunction041", "SecurityAndEntropy", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "TraceEvent", 1803U, ExportKind::Forwarded, DocStatus::Documented, 26100U, 2, true, "ntdll.EtwLogTraceEvent", "GeneralExports", AbiSource::NtdllForwarderVerified, 12, false },
    ExportDescriptor{ "TraceEventInstance", 1804U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "ntdll.EtwTraceEventInstance", "GeneralExports", AbiSource::NtdllForwarderVerified, 20, false },
    ExportDescriptor{ "TraceMessage", 1805U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "ntdll.EtwTraceMessage", "GeneralExports", AbiSource::SdkVariadic, 0, true },
    ExportDescriptor{ "TraceMessageVa", 1806U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "ntdll.EtwTraceMessageVa", "GeneralExports", AbiSource::NtdllForwarderVerified, 24, false },
    ExportDescriptor{ "TraceQueryInformation", 1807U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "api-ms-win-eventing-controller-l1-1-0.TraceQueryInformation", "GeneralExports", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "TraceSetInformation", 1808U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "TreeResetNamedSecurityInfoA", 1809U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "SecurityAndEntropy", AbiSource::ManualOracleVerified, 44, false },
    ExportDescriptor{ "TreeResetNamedSecurityInfoW", 1810U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "SecurityAndEntropy", AbiSource::SiblingAwVerified, 44, false },
    ExportDescriptor{ "TreeSetNamedSecurityInfoA", 1811U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "SecurityAndEntropy", AbiSource::ManualOracleVerified, 44, false },
    ExportDescriptor{ "TreeSetNamedSecurityInfoW", 1812U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "SecurityAndEntropy", AbiSource::SiblingAwVerified, 44, false },
    ExportDescriptor{ "TrusteeAccessToObjectA", 1813U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "TrusteeAccessToObjectW", 1814U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "UninstallApplication", 1815U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "UnlockServiceDatabase", 1816U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "Services", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "UnregisterIdleTask", 1817U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "UnregisterTraceGuids", 1818U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 1, true, "ntdll.EtwUnregisterTraceGuids", "GeneralExports", AbiSource::NtdllForwarderVerified, 8, false },
    ExportDescriptor{ "UpdateTraceA", 1819U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "UpdateTraceW", 1820U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "UsePinForEncryptedFilesA", 1821U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "UsePinForEncryptedFilesW", 1822U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WaitServiceState", 1823U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "Services", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "WmiCloseBlock", 1824U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WmiDevInstToInstanceNameA", 1825U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "WmiDevInstToInstanceNameW", 1826U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "WmiEnumerateGuids", 1827U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WmiExecuteMethodA", 1828U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "WmiExecuteMethodW", 1829U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "WmiFileHandleToInstanceNameA", 1830U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WmiFileHandleToInstanceNameW", 1831U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WmiFreeBuffer", 1832U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WmiMofEnumerateResourcesA", 1833U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WmiMofEnumerateResourcesW", 1834U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WmiNotificationRegistrationA", 1835U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WmiNotificationRegistrationW", 1836U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WmiOpenBlock", 1837U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WmiQueryAllDataA", 1838U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "WmiQueryAllDataMultipleA", 1839U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WmiQueryAllDataMultipleW", 1840U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WmiQueryAllDataW", 1841U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "WmiQueryGuidInformation", 1842U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WmiQuerySingleInstanceA", 1843U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "WmiQuerySingleInstanceMultipleA", 1844U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WmiQuerySingleInstanceMultipleW", 1845U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WmiQuerySingleInstanceW", 1846U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "WmiReceiveNotificationsA", 1847U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WmiReceiveNotificationsW", 1848U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WmiSetSingleInstanceA", 1849U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WmiSetSingleInstanceW", 1850U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WmiSetSingleItemA", 1851U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "WmiSetSingleItemW", 1852U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "GeneralExports", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "WriteEncryptedFileRaw", 1853U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "GeneralExports", AbiSource::SdkOracleVerified, 12, false },
}};

/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=1000 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_1000 = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_1000, LoadError> ResolveOrdinal_1000() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1000>(s_cache, ModuleName, 1000U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_1000(std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_1000();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, value);
}
/// @brief Completes the SHA-1 digest of the bytes already supplied through A_SHAUpdate. Final padding is included internally. Read 20 bytes in the caller's digest buffer. The routine has no status return. (ord=1002 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=8B | fwd=NTDLL.A_SHAFinal)
using TFnA_SHAFinal = void(CBNT_WINAPI*)(Sha1Context* context, std::uint8_t* digest);
[[nodiscard]] inline std::expected<TFnA_SHAFinal, LoadError> ResolveA_SHAFinal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnA_SHAFinal>(s_cache, ModuleName, "A_SHAFinal");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeA_SHAFinal(Sha1Context* context, std::uint8_t* digest) noexcept
{
    const auto fn = ResolveA_SHAFinal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, digest);
    return {};
}
/// @brief Starts a new SHA-1 stream in the caller's Sha1Context. Resets the count to zero and installs the initial chaining words, discarding any partial message. There is no status result. (ord=1003 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=4B | fwd=NTDLL.A_SHAInit)
using TFnA_SHAInit = void(CBNT_WINAPI*)(Sha1Context* context);
[[nodiscard]] inline std::expected<TFnA_SHAInit, LoadError> ResolveA_SHAInit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnA_SHAInit>(s_cache, ModuleName, "A_SHAInit");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeA_SHAInit(Sha1Context* context) noexcept
{
    const auto fn = ResolveA_SHAInit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief Appends exactly byteCount bytes from data to the SHA-1 stream. It advances the byte count, processes full 64-byte blocks and keeps the remaining bytes in context. A zero-byte update leaves the message unchanged. No status is returned. (ord=1004 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=12B | fwd=NTDLL.A_SHAUpdate)
using TFnA_SHAUpdate = void(CBNT_WINAPI*)(Sha1Context* context, std::uint8_t* data, std::uint32_t byteCount);
[[nodiscard]] inline std::expected<TFnA_SHAUpdate, LoadError> ResolveA_SHAUpdate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnA_SHAUpdate>(s_cache, ModuleName, "A_SHAUpdate");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeA_SHAUpdate(Sha1Context* context, std::uint8_t* data, std::uint32_t byteCount) noexcept
{
    const auto fn = ResolveA_SHAUpdate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, data, byteCount);
    return {};
}
/// @brief Dynamic wrapper for `AbortSystemShutdownA` (ord=1005 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnAbortSystemShutdownA = std::int32_t(CBNT_WINAPI*)(char* machineName);
[[nodiscard]] inline std::expected<TFnAbortSystemShutdownA, LoadError> ResolveAbortSystemShutdownA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAbortSystemShutdownA>(s_cache, ModuleName, "AbortSystemShutdownA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAbortSystemShutdownA(char* machineName) noexcept
{
    const auto fn = ResolveAbortSystemShutdownA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineName);
}
/// @brief Dynamic wrapper for `AbortSystemShutdownW` (ord=1006 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnAbortSystemShutdownW = std::int32_t(CBNT_WINAPI*)(wchar_t* machineName);
[[nodiscard]] inline std::expected<TFnAbortSystemShutdownW, LoadError> ResolveAbortSystemShutdownW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAbortSystemShutdownW>(s_cache, ModuleName, "AbortSystemShutdownW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAbortSystemShutdownW(wchar_t* machineName) noexcept
{
    const auto fn = ResolveAbortSystemShutdownW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineName);
}
/// @brief Dynamic wrapper for `AccessCheck` (ord=1007 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnAccessCheck = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor, HANDLE clientToken, std::uint32_t desiredAccess, void* genericMapping, void* privilegeSet, std::uint32_t* privilegeSetLength, std::uint32_t* grantedAccess, std::int32_t* accessStatus);
[[nodiscard]] inline std::expected<TFnAccessCheck, LoadError> ResolveAccessCheck() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAccessCheck>(s_cache, ModuleName, "AccessCheck");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAccessCheck(void* pSecurityDescriptor, HANDLE clientToken, std::uint32_t desiredAccess, void* genericMapping, void* privilegeSet, std::uint32_t* privilegeSetLength, std::uint32_t* grantedAccess, std::int32_t* accessStatus) noexcept
{
    const auto fn = ResolveAccessCheck();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor, clientToken, desiredAccess, genericMapping, privilegeSet, privilegeSetLength, grantedAccess, accessStatus);
}
/// @brief Dynamic wrapper for `AccessCheckAndAuditAlarmA` (ord=1008 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnAccessCheckAndAuditAlarmA = std::int32_t(CBNT_WINAPI*)(const char* subsystemName, void* handleId, char* objectTypeName, char* objectName, void* securityDescriptor, std::uint32_t desiredAccess, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccess, std::int32_t* accessStatus, std::int32_t* pfGenerateOnClose);
[[nodiscard]] inline std::expected<TFnAccessCheckAndAuditAlarmA, LoadError> ResolveAccessCheckAndAuditAlarmA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAccessCheckAndAuditAlarmA>(s_cache, ModuleName, "AccessCheckAndAuditAlarmA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAccessCheckAndAuditAlarmA(const char* subsystemName, void* handleId, char* objectTypeName, char* objectName, void* securityDescriptor, std::uint32_t desiredAccess, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccess, std::int32_t* accessStatus, std::int32_t* pfGenerateOnClose) noexcept
{
    const auto fn = ResolveAccessCheckAndAuditAlarmA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, objectTypeName, objectName, securityDescriptor, desiredAccess, genericMapping, objectCreation, grantedAccess, accessStatus, pfGenerateOnClose);
}
/// @brief Dynamic wrapper for `AccessCheckAndAuditAlarmW` (ord=1009 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnAccessCheckAndAuditAlarmW = std::int32_t(CBNT_WINAPI*)(const wchar_t* subsystemName, void* handleId, wchar_t* objectTypeName, wchar_t* objectName, void* securityDescriptor, std::uint32_t desiredAccess, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccess, std::int32_t* accessStatus, std::int32_t* pfGenerateOnClose);
[[nodiscard]] inline std::expected<TFnAccessCheckAndAuditAlarmW, LoadError> ResolveAccessCheckAndAuditAlarmW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAccessCheckAndAuditAlarmW>(s_cache, ModuleName, "AccessCheckAndAuditAlarmW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAccessCheckAndAuditAlarmW(const wchar_t* subsystemName, void* handleId, wchar_t* objectTypeName, wchar_t* objectName, void* securityDescriptor, std::uint32_t desiredAccess, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccess, std::int32_t* accessStatus, std::int32_t* pfGenerateOnClose) noexcept
{
    const auto fn = ResolveAccessCheckAndAuditAlarmW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, objectTypeName, objectName, securityDescriptor, desiredAccess, genericMapping, objectCreation, grantedAccess, accessStatus, pfGenerateOnClose);
}
/// @brief Dynamic wrapper for `AccessCheckByType` (ord=1010 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=44B).
using TFnAccessCheckByType = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor, void* principalSelfSid, HANDLE clientToken, std::uint32_t desiredAccess, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, PRIVILEGE_SET* privilegeSet, std::uint32_t* privilegeSetLength, std::uint32_t* grantedAccess, std::int32_t* accessStatus);
[[nodiscard]] inline std::expected<TFnAccessCheckByType, LoadError> ResolveAccessCheckByType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAccessCheckByType>(s_cache, ModuleName, "AccessCheckByType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAccessCheckByType(void* pSecurityDescriptor, void* principalSelfSid, HANDLE clientToken, std::uint32_t desiredAccess, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, PRIVILEGE_SET* privilegeSet, std::uint32_t* privilegeSetLength, std::uint32_t* grantedAccess, std::int32_t* accessStatus) noexcept
{
    const auto fn = ResolveAccessCheckByType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor, principalSelfSid, clientToken, desiredAccess, objectTypeList, objectTypeListLength, genericMapping, privilegeSet, privilegeSetLength, grantedAccess, accessStatus);
}
/// @brief Dynamic wrapper for `AccessCheckByTypeAndAuditAlarmA` (ord=1011 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=64B).
using TFnAccessCheckByTypeAndAuditAlarmA = std::int32_t(CBNT_WINAPI*)(const char* subsystemName, void* handleId, const char* objectTypeName, const char* objectName, void* securityDescriptor, void* principalSelfSid, std::uint32_t desiredAccess, std::uint32_t auditType, std::uint32_t flags, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccess, std::int32_t* accessStatus, std::int32_t* pfGenerateOnClose);
[[nodiscard]] inline std::expected<TFnAccessCheckByTypeAndAuditAlarmA, LoadError> ResolveAccessCheckByTypeAndAuditAlarmA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAccessCheckByTypeAndAuditAlarmA>(s_cache, ModuleName, "AccessCheckByTypeAndAuditAlarmA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAccessCheckByTypeAndAuditAlarmA(const char* subsystemName, void* handleId, const char* objectTypeName, const char* objectName, void* securityDescriptor, void* principalSelfSid, std::uint32_t desiredAccess, std::uint32_t auditType, std::uint32_t flags, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccess, std::int32_t* accessStatus, std::int32_t* pfGenerateOnClose) noexcept
{
    const auto fn = ResolveAccessCheckByTypeAndAuditAlarmA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, objectTypeName, objectName, securityDescriptor, principalSelfSid, desiredAccess, auditType, flags, objectTypeList, objectTypeListLength, genericMapping, objectCreation, grantedAccess, accessStatus, pfGenerateOnClose);
}
/// @brief Dynamic wrapper for `AccessCheckByTypeAndAuditAlarmW` (ord=1012 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=64B).
using TFnAccessCheckByTypeAndAuditAlarmW = std::int32_t(CBNT_WINAPI*)(const wchar_t* subsystemName, void* handleId, const wchar_t* objectTypeName, const wchar_t* objectName, void* securityDescriptor, void* principalSelfSid, std::uint32_t desiredAccess, std::uint32_t auditType, std::uint32_t flags, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccess, std::int32_t* accessStatus, std::int32_t* pfGenerateOnClose);
[[nodiscard]] inline std::expected<TFnAccessCheckByTypeAndAuditAlarmW, LoadError> ResolveAccessCheckByTypeAndAuditAlarmW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAccessCheckByTypeAndAuditAlarmW>(s_cache, ModuleName, "AccessCheckByTypeAndAuditAlarmW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAccessCheckByTypeAndAuditAlarmW(const wchar_t* subsystemName, void* handleId, const wchar_t* objectTypeName, const wchar_t* objectName, void* securityDescriptor, void* principalSelfSid, std::uint32_t desiredAccess, std::uint32_t auditType, std::uint32_t flags, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccess, std::int32_t* accessStatus, std::int32_t* pfGenerateOnClose) noexcept
{
    const auto fn = ResolveAccessCheckByTypeAndAuditAlarmW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, objectTypeName, objectName, securityDescriptor, principalSelfSid, desiredAccess, auditType, flags, objectTypeList, objectTypeListLength, genericMapping, objectCreation, grantedAccess, accessStatus, pfGenerateOnClose);
}
/// @brief Dynamic wrapper for `AccessCheckByTypeResultList` (ord=1013 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=44B).
using TFnAccessCheckByTypeResultList = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor, void* principalSelfSid, HANDLE clientToken, std::uint32_t desiredAccess, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, PRIVILEGE_SET* privilegeSet, std::uint32_t* privilegeSetLength, std::uint32_t* grantedAccessList, std::uint32_t* accessStatusList);
[[nodiscard]] inline std::expected<TFnAccessCheckByTypeResultList, LoadError> ResolveAccessCheckByTypeResultList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAccessCheckByTypeResultList>(s_cache, ModuleName, "AccessCheckByTypeResultList");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAccessCheckByTypeResultList(void* pSecurityDescriptor, void* principalSelfSid, HANDLE clientToken, std::uint32_t desiredAccess, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, PRIVILEGE_SET* privilegeSet, std::uint32_t* privilegeSetLength, std::uint32_t* grantedAccessList, std::uint32_t* accessStatusList) noexcept
{
    const auto fn = ResolveAccessCheckByTypeResultList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor, principalSelfSid, clientToken, desiredAccess, objectTypeList, objectTypeListLength, genericMapping, privilegeSet, privilegeSetLength, grantedAccessList, accessStatusList);
}
/// @brief Dynamic wrapper for `AccessCheckByTypeResultListAndAuditAlarmA` (ord=1014 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=64B).
using TFnAccessCheckByTypeResultListAndAuditAlarmA = std::int32_t(CBNT_WINAPI*)(const char* subsystemName, void* handleId, const char* objectTypeName, const char* objectName, void* securityDescriptor, void* principalSelfSid, std::uint32_t desiredAccess, std::uint32_t auditType, std::uint32_t flags, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccess, std::uint32_t* accessStatusList, std::int32_t* pfGenerateOnClose);
[[nodiscard]] inline std::expected<TFnAccessCheckByTypeResultListAndAuditAlarmA, LoadError> ResolveAccessCheckByTypeResultListAndAuditAlarmA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAccessCheckByTypeResultListAndAuditAlarmA>(s_cache, ModuleName, "AccessCheckByTypeResultListAndAuditAlarmA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAccessCheckByTypeResultListAndAuditAlarmA(const char* subsystemName, void* handleId, const char* objectTypeName, const char* objectName, void* securityDescriptor, void* principalSelfSid, std::uint32_t desiredAccess, std::uint32_t auditType, std::uint32_t flags, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccess, std::uint32_t* accessStatusList, std::int32_t* pfGenerateOnClose) noexcept
{
    const auto fn = ResolveAccessCheckByTypeResultListAndAuditAlarmA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, objectTypeName, objectName, securityDescriptor, principalSelfSid, desiredAccess, auditType, flags, objectTypeList, objectTypeListLength, genericMapping, objectCreation, grantedAccess, accessStatusList, pfGenerateOnClose);
}
/// @brief Dynamic wrapper for `AccessCheckByTypeResultListAndAuditAlarmByHandleA` (ord=1015 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=68B).
using TFnAccessCheckByTypeResultListAndAuditAlarmByHandleA = std::int32_t(CBNT_WINAPI*)(const char* subsystemName, void* handleId, HANDLE clientToken, const char* objectTypeName, const char* objectName, void* securityDescriptor, void* principalSelfSid, std::uint32_t desiredAccess, std::uint32_t auditType, std::uint32_t flags, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccess, std::uint32_t* accessStatusList, std::int32_t* pfGenerateOnClose);
[[nodiscard]] inline std::expected<TFnAccessCheckByTypeResultListAndAuditAlarmByHandleA, LoadError> ResolveAccessCheckByTypeResultListAndAuditAlarmByHandleA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAccessCheckByTypeResultListAndAuditAlarmByHandleA>(s_cache, ModuleName, "AccessCheckByTypeResultListAndAuditAlarmByHandleA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAccessCheckByTypeResultListAndAuditAlarmByHandleA(const char* subsystemName, void* handleId, HANDLE clientToken, const char* objectTypeName, const char* objectName, void* securityDescriptor, void* principalSelfSid, std::uint32_t desiredAccess, std::uint32_t auditType, std::uint32_t flags, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccess, std::uint32_t* accessStatusList, std::int32_t* pfGenerateOnClose) noexcept
{
    const auto fn = ResolveAccessCheckByTypeResultListAndAuditAlarmByHandleA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, clientToken, objectTypeName, objectName, securityDescriptor, principalSelfSid, desiredAccess, auditType, flags, objectTypeList, objectTypeListLength, genericMapping, objectCreation, grantedAccess, accessStatusList, pfGenerateOnClose);
}
/// @brief Dynamic wrapper for `AccessCheckByTypeResultListAndAuditAlarmByHandleW` (ord=1016 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=68B).
using TFnAccessCheckByTypeResultListAndAuditAlarmByHandleW = std::int32_t(CBNT_WINAPI*)(const wchar_t* subsystemName, void* handleId, HANDLE clientToken, const wchar_t* objectTypeName, const wchar_t* objectName, void* securityDescriptor, void* principalSelfSid, std::uint32_t desiredAccess, std::uint32_t auditType, std::uint32_t flags, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccessList, std::uint32_t* accessStatusList, std::int32_t* pfGenerateOnClose);
[[nodiscard]] inline std::expected<TFnAccessCheckByTypeResultListAndAuditAlarmByHandleW, LoadError> ResolveAccessCheckByTypeResultListAndAuditAlarmByHandleW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAccessCheckByTypeResultListAndAuditAlarmByHandleW>(s_cache, ModuleName, "AccessCheckByTypeResultListAndAuditAlarmByHandleW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAccessCheckByTypeResultListAndAuditAlarmByHandleW(const wchar_t* subsystemName, void* handleId, HANDLE clientToken, const wchar_t* objectTypeName, const wchar_t* objectName, void* securityDescriptor, void* principalSelfSid, std::uint32_t desiredAccess, std::uint32_t auditType, std::uint32_t flags, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccessList, std::uint32_t* accessStatusList, std::int32_t* pfGenerateOnClose) noexcept
{
    const auto fn = ResolveAccessCheckByTypeResultListAndAuditAlarmByHandleW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, clientToken, objectTypeName, objectName, securityDescriptor, principalSelfSid, desiredAccess, auditType, flags, objectTypeList, objectTypeListLength, genericMapping, objectCreation, grantedAccessList, accessStatusList, pfGenerateOnClose);
}
/// @brief Dynamic wrapper for `AccessCheckByTypeResultListAndAuditAlarmW` (ord=1017 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=64B).
using TFnAccessCheckByTypeResultListAndAuditAlarmW = std::int32_t(CBNT_WINAPI*)(const wchar_t* subsystemName, void* handleId, const wchar_t* objectTypeName, const wchar_t* objectName, void* securityDescriptor, void* principalSelfSid, std::uint32_t desiredAccess, std::uint32_t auditType, std::uint32_t flags, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccessList, std::uint32_t* accessStatusList, std::int32_t* pfGenerateOnClose);
[[nodiscard]] inline std::expected<TFnAccessCheckByTypeResultListAndAuditAlarmW, LoadError> ResolveAccessCheckByTypeResultListAndAuditAlarmW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAccessCheckByTypeResultListAndAuditAlarmW>(s_cache, ModuleName, "AccessCheckByTypeResultListAndAuditAlarmW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAccessCheckByTypeResultListAndAuditAlarmW(const wchar_t* subsystemName, void* handleId, const wchar_t* objectTypeName, const wchar_t* objectName, void* securityDescriptor, void* principalSelfSid, std::uint32_t desiredAccess, std::uint32_t auditType, std::uint32_t flags, OBJECT_TYPE_LIST* objectTypeList, std::uint32_t objectTypeListLength, GENERIC_MAPPING* genericMapping, std::int32_t objectCreation, std::uint32_t* grantedAccessList, std::uint32_t* accessStatusList, std::int32_t* pfGenerateOnClose) noexcept
{
    const auto fn = ResolveAccessCheckByTypeResultListAndAuditAlarmW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, objectTypeName, objectName, securityDescriptor, principalSelfSid, desiredAccess, auditType, flags, objectTypeList, objectTypeListLength, genericMapping, objectCreation, grantedAccessList, accessStatusList, pfGenerateOnClose);
}
/// @brief Dynamic wrapper for `AddAccessAllowedAce` (ord=1018 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnAddAccessAllowedAce = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t accessMask, void* pSid);
[[nodiscard]] inline std::expected<TFnAddAccessAllowedAce, LoadError> ResolveAddAccessAllowedAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAddAccessAllowedAce>(s_cache, ModuleName, "AddAccessAllowedAce");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAddAccessAllowedAce(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t accessMask, void* pSid) noexcept
{
    const auto fn = ResolveAddAccessAllowedAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, dwAceRevision, accessMask, pSid);
}
/// @brief Dynamic wrapper for `AddAccessAllowedAceEx` (ord=1019 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnAddAccessAllowedAceEx = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint32_t accessMask, void* pSid);
[[nodiscard]] inline std::expected<TFnAddAccessAllowedAceEx, LoadError> ResolveAddAccessAllowedAceEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAddAccessAllowedAceEx>(s_cache, ModuleName, "AddAccessAllowedAceEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAddAccessAllowedAceEx(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint32_t accessMask, void* pSid) noexcept
{
    const auto fn = ResolveAddAccessAllowedAceEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, dwAceRevision, aceFlags, accessMask, pSid);
}
/// @brief Dynamic wrapper for `AddAccessAllowedObjectAce` (ord=1020 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnAddAccessAllowedObjectAce = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint32_t accessMask, GUID* objectTypeGuid, GUID* inheritedObjectTypeGuid, void* pSid);
[[nodiscard]] inline std::expected<TFnAddAccessAllowedObjectAce, LoadError> ResolveAddAccessAllowedObjectAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAddAccessAllowedObjectAce>(s_cache, ModuleName, "AddAccessAllowedObjectAce");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAddAccessAllowedObjectAce(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint32_t accessMask, GUID* objectTypeGuid, GUID* inheritedObjectTypeGuid, void* pSid) noexcept
{
    const auto fn = ResolveAddAccessAllowedObjectAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, dwAceRevision, aceFlags, accessMask, objectTypeGuid, inheritedObjectTypeGuid, pSid);
}
/// @brief Dynamic wrapper for `AddAccessDeniedAce` (ord=1021 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnAddAccessDeniedAce = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t accessMask, void* pSid);
[[nodiscard]] inline std::expected<TFnAddAccessDeniedAce, LoadError> ResolveAddAccessDeniedAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAddAccessDeniedAce>(s_cache, ModuleName, "AddAccessDeniedAce");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAddAccessDeniedAce(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t accessMask, void* pSid) noexcept
{
    const auto fn = ResolveAddAccessDeniedAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, dwAceRevision, accessMask, pSid);
}
/// @brief Dynamic wrapper for `AddAccessDeniedAceEx` (ord=1022 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnAddAccessDeniedAceEx = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint32_t accessMask, void* pSid);
[[nodiscard]] inline std::expected<TFnAddAccessDeniedAceEx, LoadError> ResolveAddAccessDeniedAceEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAddAccessDeniedAceEx>(s_cache, ModuleName, "AddAccessDeniedAceEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAddAccessDeniedAceEx(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint32_t accessMask, void* pSid) noexcept
{
    const auto fn = ResolveAddAccessDeniedAceEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, dwAceRevision, aceFlags, accessMask, pSid);
}
/// @brief Dynamic wrapper for `AddAccessDeniedObjectAce` (ord=1023 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnAddAccessDeniedObjectAce = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint32_t accessMask, GUID* objectTypeGuid, GUID* inheritedObjectTypeGuid, void* pSid);
[[nodiscard]] inline std::expected<TFnAddAccessDeniedObjectAce, LoadError> ResolveAddAccessDeniedObjectAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAddAccessDeniedObjectAce>(s_cache, ModuleName, "AddAccessDeniedObjectAce");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAddAccessDeniedObjectAce(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint32_t accessMask, GUID* objectTypeGuid, GUID* inheritedObjectTypeGuid, void* pSid) noexcept
{
    const auto fn = ResolveAddAccessDeniedObjectAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, dwAceRevision, aceFlags, accessMask, objectTypeGuid, inheritedObjectTypeGuid, pSid);
}
/// @brief Dynamic wrapper for `AddAce` (ord=1024 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnAddAce = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t dwStartingAceIndex, void* pAceList, std::uint32_t nAceListLength);
[[nodiscard]] inline std::expected<TFnAddAce, LoadError> ResolveAddAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAddAce>(s_cache, ModuleName, "AddAce");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAddAce(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t dwStartingAceIndex, void* pAceList, std::uint32_t nAceListLength) noexcept
{
    const auto fn = ResolveAddAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, dwAceRevision, dwStartingAceIndex, pAceList, nAceListLength);
}
/// @brief Dynamic wrapper for `AddAuditAccessAce` (ord=1025 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnAddAuditAccessAce = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t dwAccessMask, void* pSid, std::int32_t bAuditSuccess, std::int32_t bAuditFailure);
[[nodiscard]] inline std::expected<TFnAddAuditAccessAce, LoadError> ResolveAddAuditAccessAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAddAuditAccessAce>(s_cache, ModuleName, "AddAuditAccessAce");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAddAuditAccessAce(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t dwAccessMask, void* pSid, std::int32_t bAuditSuccess, std::int32_t bAuditFailure) noexcept
{
    const auto fn = ResolveAddAuditAccessAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, dwAceRevision, dwAccessMask, pSid, bAuditSuccess, bAuditFailure);
}
/// @brief Dynamic wrapper for `AddAuditAccessAceEx` (ord=1026 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnAddAuditAccessAceEx = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint32_t dwAccessMask, void* pSid, std::int32_t bAuditSuccess, std::int32_t bAuditFailure);
[[nodiscard]] inline std::expected<TFnAddAuditAccessAceEx, LoadError> ResolveAddAuditAccessAceEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAddAuditAccessAceEx>(s_cache, ModuleName, "AddAuditAccessAceEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAddAuditAccessAceEx(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint32_t dwAccessMask, void* pSid, std::int32_t bAuditSuccess, std::int32_t bAuditFailure) noexcept
{
    const auto fn = ResolveAddAuditAccessAceEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, dwAceRevision, aceFlags, dwAccessMask, pSid, bAuditSuccess, bAuditFailure);
}
/// @brief Dynamic wrapper for `AddAuditAccessObjectAce` (ord=1027 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnAddAuditAccessObjectAce = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint32_t accessMask, GUID* objectTypeGuid, GUID* inheritedObjectTypeGuid, void* pSid, std::int32_t bAuditSuccess, std::int32_t bAuditFailure);
[[nodiscard]] inline std::expected<TFnAddAuditAccessObjectAce, LoadError> ResolveAddAuditAccessObjectAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAddAuditAccessObjectAce>(s_cache, ModuleName, "AddAuditAccessObjectAce");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAddAuditAccessObjectAce(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint32_t accessMask, GUID* objectTypeGuid, GUID* inheritedObjectTypeGuid, void* pSid, std::int32_t bAuditSuccess, std::int32_t bAuditFailure) noexcept
{
    const auto fn = ResolveAddAuditAccessObjectAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, dwAceRevision, aceFlags, accessMask, objectTypeGuid, inheritedObjectTypeGuid, pSid, bAuditSuccess, bAuditFailure);
}
/// @brief Dynamic wrapper for `AddConditionalAce` (ord=1028 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnAddConditionalAce = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint8_t aceType, std::uint32_t accessMask, void* pSid, wchar_t* conditionStr, std::uint32_t* returnLength);
[[nodiscard]] inline std::expected<TFnAddConditionalAce, LoadError> ResolveAddConditionalAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAddConditionalAce>(s_cache, ModuleName, "AddConditionalAce");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAddConditionalAce(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint8_t aceType, std::uint32_t accessMask, void* pSid, wchar_t* conditionStr, std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveAddConditionalAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, dwAceRevision, aceFlags, aceType, accessMask, pSid, conditionStr, returnLength);
}
/// @brief Dynamic wrapper for `AddMandatoryAce` (ord=1029 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=KERNELBASE.AddMandatoryAce).
using TFnAddMandatoryAce = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint32_t mandatoryPolicy, void* pLabelSid);
[[nodiscard]] inline std::expected<TFnAddMandatoryAce, LoadError> ResolveAddMandatoryAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAddMandatoryAce>(s_cache, ModuleName, "AddMandatoryAce");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAddMandatoryAce(ACL* pAcl, std::uint32_t dwAceRevision, std::uint32_t aceFlags, std::uint32_t mandatoryPolicy, void* pLabelSid) noexcept
{
    const auto fn = ResolveAddMandatoryAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, dwAceRevision, aceFlags, mandatoryPolicy, pLabelSid);
}
/// @brief Dynamic wrapper for `AddUsersToEncryptedFile` (ord=1030 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAddUsersToEncryptedFile = std::uint32_t(CBNT_WINAPI*)(const wchar_t* fileName, void* pEncryptionCertificates);
[[nodiscard]] inline std::expected<TFnAddUsersToEncryptedFile, LoadError> ResolveAddUsersToEncryptedFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAddUsersToEncryptedFile>(s_cache, ModuleName, "AddUsersToEncryptedFile");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeAddUsersToEncryptedFile(const wchar_t* fileName, void* pEncryptionCertificates) noexcept
{
    const auto fn = ResolveAddUsersToEncryptedFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, pEncryptionCertificates);
}
/// @brief Dynamic wrapper for `AddUsersToEncryptedFileEx` (ord=1031 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnAddUsersToEncryptedFileEx = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t flags, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnAddUsersToEncryptedFileEx, LoadError> ResolveAddUsersToEncryptedFileEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAddUsersToEncryptedFileEx>(s_cache, ModuleName, "AddUsersToEncryptedFileEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeAddUsersToEncryptedFileEx(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t flags, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveAddUsersToEncryptedFileEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, flags, contextValue3);
}
/// @brief Dynamic wrapper for `AdjustTokenGroups` (ord=1032 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnAdjustTokenGroups = std::int32_t(CBNT_WINAPI*)(HANDLE tokenHandle, std::int32_t resetToDefault, void* newState, std::uint32_t bufferLength, void* previousState, std::uint32_t* returnLength);
[[nodiscard]] inline std::expected<TFnAdjustTokenGroups, LoadError> ResolveAdjustTokenGroups() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAdjustTokenGroups>(s_cache, ModuleName, "AdjustTokenGroups");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAdjustTokenGroups(HANDLE tokenHandle, std::int32_t resetToDefault, void* newState, std::uint32_t bufferLength, void* previousState, std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveAdjustTokenGroups();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, resetToDefault, newState, bufferLength, previousState, returnLength);
}
/// @brief Dynamic wrapper for `AdjustTokenPrivileges` (ord=1033 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnAdjustTokenPrivileges = std::int32_t(CBNT_WINAPI*)(HANDLE tokenHandle, std::int32_t disableAllPrivileges, void* newState, std::uint32_t bufferLength, void* previousState, std::uint32_t* returnLength);
[[nodiscard]] inline std::expected<TFnAdjustTokenPrivileges, LoadError> ResolveAdjustTokenPrivileges() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAdjustTokenPrivileges>(s_cache, ModuleName, "AdjustTokenPrivileges");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAdjustTokenPrivileges(HANDLE tokenHandle, std::int32_t disableAllPrivileges, void* newState, std::uint32_t bufferLength, void* previousState, std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveAdjustTokenPrivileges();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, disableAllPrivileges, newState, bufferLength, previousState, returnLength);
}
/// @brief Dynamic wrapper for `AllocateAndInitializeSid` (ord=1034 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnAllocateAndInitializeSid = std::int32_t(CBNT_WINAPI*)(void* pIdentifierAuthority, std::uint8_t nSubAuthorityCount, std::uint32_t nSubAuthority0, std::uint32_t nSubAuthority1, std::uint32_t nSubAuthority2, std::uint32_t nSubAuthority3, std::uint32_t nSubAuthority4, std::uint32_t nSubAuthority5, std::uint32_t nSubAuthority6, std::uint32_t nSubAuthority7, void* pSid);
[[nodiscard]] inline std::expected<TFnAllocateAndInitializeSid, LoadError> ResolveAllocateAndInitializeSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAllocateAndInitializeSid>(s_cache, ModuleName, "AllocateAndInitializeSid");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAllocateAndInitializeSid(void* pIdentifierAuthority, std::uint8_t nSubAuthorityCount, std::uint32_t nSubAuthority0, std::uint32_t nSubAuthority1, std::uint32_t nSubAuthority2, std::uint32_t nSubAuthority3, std::uint32_t nSubAuthority4, std::uint32_t nSubAuthority5, std::uint32_t nSubAuthority6, std::uint32_t nSubAuthority7, void* pSid) noexcept
{
    const auto fn = ResolveAllocateAndInitializeSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pIdentifierAuthority, nSubAuthorityCount, nSubAuthority0, nSubAuthority1, nSubAuthority2, nSubAuthority3, nSubAuthority4, nSubAuthority5, nSubAuthority6, nSubAuthority7, pSid);
}
/// @brief Dynamic wrapper for `AllocateLocallyUniqueId` (ord=1035 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnAllocateLocallyUniqueId = std::int32_t(CBNT_WINAPI*)(LUID* luid);
[[nodiscard]] inline std::expected<TFnAllocateLocallyUniqueId, LoadError> ResolveAllocateLocallyUniqueId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAllocateLocallyUniqueId>(s_cache, ModuleName, "AllocateLocallyUniqueId");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAllocateLocallyUniqueId(LUID* luid) noexcept
{
    const auto fn = ResolveAllocateLocallyUniqueId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(luid);
}
/// @brief Dynamic wrapper for `AreAllAccessesGranted` (ord=1036 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAreAllAccessesGranted = std::int32_t(CBNT_WINAPI*)(std::uint32_t grantedAccess, std::uint32_t desiredAccess);
[[nodiscard]] inline std::expected<TFnAreAllAccessesGranted, LoadError> ResolveAreAllAccessesGranted() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAreAllAccessesGranted>(s_cache, ModuleName, "AreAllAccessesGranted");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAreAllAccessesGranted(std::uint32_t grantedAccess, std::uint32_t desiredAccess) noexcept
{
    const auto fn = ResolveAreAllAccessesGranted();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(grantedAccess, desiredAccess);
}
/// @brief Dynamic wrapper for `AreAnyAccessesGranted` (ord=1037 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAreAnyAccessesGranted = std::int32_t(CBNT_WINAPI*)(std::uint32_t grantedAccess, std::uint32_t desiredAccess);
[[nodiscard]] inline std::expected<TFnAreAnyAccessesGranted, LoadError> ResolveAreAnyAccessesGranted() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAreAnyAccessesGranted>(s_cache, ModuleName, "AreAnyAccessesGranted");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAreAnyAccessesGranted(std::uint32_t grantedAccess, std::uint32_t desiredAccess) noexcept
{
    const auto fn = ResolveAreAnyAccessesGranted();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(grantedAccess, desiredAccess);
}
/// @brief Dynamic wrapper for `AuditComputeEffectivePolicyBySid` (ord=1038 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `AuditComputeEffectivePolicyByToken` (ord=1039 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnAuditComputeEffectivePolicyByToken = std::uint8_t(CBNT_WINAPI*)(HANDLE hTokenHandle, const GUID* pSubCategoryGuids, std::uint32_t dwPolicyCount, void* ppAuditPolicy);
[[nodiscard]] inline std::expected<TFnAuditComputeEffectivePolicyByToken, LoadError> ResolveAuditComputeEffectivePolicyByToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditComputeEffectivePolicyByToken>(s_cache, ModuleName, "AuditComputeEffectivePolicyByToken");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditComputeEffectivePolicyByToken(HANDLE hTokenHandle, const GUID* pSubCategoryGuids, std::uint32_t dwPolicyCount, void* ppAuditPolicy) noexcept
{
    const auto fn = ResolveAuditComputeEffectivePolicyByToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hTokenHandle, pSubCategoryGuids, dwPolicyCount, ppAuditPolicy);
}
/// @brief Dynamic wrapper for `AuditEnumerateCategories` (ord=1040 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `AuditEnumeratePerUserPolicy` (ord=1041 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `AuditEnumerateSubCategories` (ord=1042 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `AuditFree` (ord=1043 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `AuditLookupCategoryGuidFromCategoryId` (ord=1044 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAuditLookupCategoryGuidFromCategoryId = std::uint8_t(CBNT_WINAPI*)(std::uint32_t auditCategoryId, GUID* pAuditCategoryGuid);
[[nodiscard]] inline std::expected<TFnAuditLookupCategoryGuidFromCategoryId, LoadError> ResolveAuditLookupCategoryGuidFromCategoryId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditLookupCategoryGuidFromCategoryId>(s_cache, ModuleName, "AuditLookupCategoryGuidFromCategoryId");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditLookupCategoryGuidFromCategoryId(std::uint32_t auditCategoryId, GUID* pAuditCategoryGuid) noexcept
{
    const auto fn = ResolveAuditLookupCategoryGuidFromCategoryId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(auditCategoryId, pAuditCategoryGuid);
}
/// @brief Dynamic wrapper for `AuditLookupCategoryIdFromCategoryGuid` (ord=1045 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAuditLookupCategoryIdFromCategoryGuid = std::uint8_t(CBNT_WINAPI*)(const GUID* pAuditCategoryGuid, void* pAuditCategoryId);
[[nodiscard]] inline std::expected<TFnAuditLookupCategoryIdFromCategoryGuid, LoadError> ResolveAuditLookupCategoryIdFromCategoryGuid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditLookupCategoryIdFromCategoryGuid>(s_cache, ModuleName, "AuditLookupCategoryIdFromCategoryGuid");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditLookupCategoryIdFromCategoryGuid(const GUID* pAuditCategoryGuid, void* pAuditCategoryId) noexcept
{
    const auto fn = ResolveAuditLookupCategoryIdFromCategoryGuid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAuditCategoryGuid, pAuditCategoryId);
}
/// @brief Dynamic wrapper for `AuditLookupCategoryNameA` (ord=1046 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAuditLookupCategoryNameA = std::uint8_t(CBNT_WINAPI*)(const GUID* pAuditCategoryGuid, char** ppszCategoryName);
[[nodiscard]] inline std::expected<TFnAuditLookupCategoryNameA, LoadError> ResolveAuditLookupCategoryNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditLookupCategoryNameA>(s_cache, ModuleName, "AuditLookupCategoryNameA");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditLookupCategoryNameA(const GUID* pAuditCategoryGuid, char** ppszCategoryName) noexcept
{
    const auto fn = ResolveAuditLookupCategoryNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAuditCategoryGuid, ppszCategoryName);
}
/// @brief Dynamic wrapper for `AuditLookupCategoryNameW` (ord=1047 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `AuditLookupSubCategoryNameA` (ord=1048 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAuditLookupSubCategoryNameA = std::uint8_t(CBNT_WINAPI*)(const GUID* pAuditSubCategoryGuid, char** ppszSubCategoryName);
[[nodiscard]] inline std::expected<TFnAuditLookupSubCategoryNameA, LoadError> ResolveAuditLookupSubCategoryNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditLookupSubCategoryNameA>(s_cache, ModuleName, "AuditLookupSubCategoryNameA");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditLookupSubCategoryNameA(const GUID* pAuditSubCategoryGuid, char** ppszSubCategoryName) noexcept
{
    const auto fn = ResolveAuditLookupSubCategoryNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAuditSubCategoryGuid, ppszSubCategoryName);
}
/// @brief Dynamic wrapper for `AuditLookupSubCategoryNameW` (ord=1049 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `AuditQueryGlobalSaclA` (ord=1050 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAuditQueryGlobalSaclA = std::uint8_t(CBNT_WINAPI*)(const char* objectTypeName, ACL** acl);
[[nodiscard]] inline std::expected<TFnAuditQueryGlobalSaclA, LoadError> ResolveAuditQueryGlobalSaclA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditQueryGlobalSaclA>(s_cache, ModuleName, "AuditQueryGlobalSaclA");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditQueryGlobalSaclA(const char* objectTypeName, ACL** acl) noexcept
{
    const auto fn = ResolveAuditQueryGlobalSaclA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectTypeName, acl);
}
/// @brief Dynamic wrapper for `AuditQueryGlobalSaclW` (ord=1051 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `AuditQueryPerUserPolicy` (ord=1052 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `AuditQuerySecurity` (ord=1053 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `AuditQuerySystemPolicy` (ord=1054 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `AuditSetGlobalSaclA` (ord=1055 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnAuditSetGlobalSaclA = std::uint8_t(CBNT_WINAPI*)(const char* objectTypeName, ACL* acl);
[[nodiscard]] inline std::expected<TFnAuditSetGlobalSaclA, LoadError> ResolveAuditSetGlobalSaclA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAuditSetGlobalSaclA>(s_cache, ModuleName, "AuditSetGlobalSaclA");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeAuditSetGlobalSaclA(const char* objectTypeName, ACL* acl) noexcept
{
    const auto fn = ResolveAuditSetGlobalSaclA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectTypeName, acl);
}
/// @brief Dynamic wrapper for `AuditSetGlobalSaclW` (ord=1056 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `AuditSetPerUserPolicy` (ord=1057 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `AuditSetSecurity` (ord=1058 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `AuditSetSystemPolicy` (ord=1059 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `BackupEventLogA` (ord=1060 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnBackupEventLogA = std::int32_t(CBNT_WINAPI*)(HANDLE hEventLog, const char* backupFileName);
[[nodiscard]] inline std::expected<TFnBackupEventLogA, LoadError> ResolveBackupEventLogA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBackupEventLogA>(s_cache, ModuleName, "BackupEventLogA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBackupEventLogA(HANDLE hEventLog, const char* backupFileName) noexcept
{
    const auto fn = ResolveBackupEventLogA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEventLog, backupFileName);
}
/// @brief Dynamic wrapper for `BackupEventLogW` (ord=1061 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnBackupEventLogW = std::int32_t(CBNT_WINAPI*)(HANDLE hEventLog, const wchar_t* backupFileName);
[[nodiscard]] inline std::expected<TFnBackupEventLogW, LoadError> ResolveBackupEventLogW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBackupEventLogW>(s_cache, ModuleName, "BackupEventLogW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeBackupEventLogW(HANDLE hEventLog, const wchar_t* backupFileName) noexcept
{
    const auto fn = ResolveBackupEventLogW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEventLog, backupFileName);
}
/// @brief Dynamic wrapper for `BaseRegCloseKey` (ord=1062 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnBaseRegCloseKey = std::intptr_t(CBNT_WINAPI*)(HKEY* outKey);
[[nodiscard]] inline std::expected<TFnBaseRegCloseKey, LoadError> ResolveBaseRegCloseKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBaseRegCloseKey>(s_cache, ModuleName, "BaseRegCloseKey");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeBaseRegCloseKey(HKEY* outKey) noexcept
{
    const auto fn = ResolveBaseRegCloseKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outKey);
}
/// @brief Dynamic wrapper for `BaseRegCreateKey` (ord=1063 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnBaseRegCreateKey = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::int32_t value, std::int32_t value2, std::uintptr_t contextValue4, std::uintptr_t contextValue5, std::uintptr_t contextValue6);
[[nodiscard]] inline std::expected<TFnBaseRegCreateKey, LoadError> ResolveBaseRegCreateKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBaseRegCreateKey>(s_cache, ModuleName, "BaseRegCreateKey");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeBaseRegCreateKey(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::int32_t value, std::int32_t value2, std::uintptr_t contextValue4, std::uintptr_t contextValue5, std::uintptr_t contextValue6) noexcept
{
    const auto fn = ResolveBaseRegCreateKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3, value, value2, contextValue4, contextValue5, contextValue6);
}
/// @brief Dynamic wrapper for `BaseRegDeleteKeyEx` (ord=1064 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnBaseRegDeleteKeyEx = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnBaseRegDeleteKeyEx, LoadError> ResolveBaseRegDeleteKeyEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBaseRegDeleteKeyEx>(s_cache, ModuleName, "BaseRegDeleteKeyEx");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeBaseRegDeleteKeyEx(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, std::int32_t value2) noexcept
{
    const auto fn = ResolveBaseRegDeleteKeyEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, value, value2);
}
/// @brief Dynamic wrapper for `BaseRegDeleteValue` (ord=1065 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnBaseRegDeleteValue = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnBaseRegDeleteValue, LoadError> ResolveBaseRegDeleteValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBaseRegDeleteValue>(s_cache, ModuleName, "BaseRegDeleteValue");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeBaseRegDeleteValue(std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveBaseRegDeleteValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2);
}
/// @brief Dynamic wrapper for `BaseRegFlushKey` (ord=1066 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnBaseRegFlushKey = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnBaseRegFlushKey, LoadError> ResolveBaseRegFlushKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBaseRegFlushKey>(s_cache, ModuleName, "BaseRegFlushKey");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeBaseRegFlushKey(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveBaseRegFlushKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `BaseRegGetVersion` (ord=1067 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnBaseRegGetVersion = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnBaseRegGetVersion, LoadError> ResolveBaseRegGetVersion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBaseRegGetVersion>(s_cache, ModuleName, "BaseRegGetVersion");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeBaseRegGetVersion(std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveBaseRegGetVersion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2);
}
/// @brief Dynamic wrapper for `BaseRegLoadKey` (ord=1068 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnBaseRegLoadKey = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnBaseRegLoadKey, LoadError> ResolveBaseRegLoadKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBaseRegLoadKey>(s_cache, ModuleName, "BaseRegLoadKey");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeBaseRegLoadKey(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveBaseRegLoadKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3);
}
/// @brief Dynamic wrapper for `BaseRegOpenKey` (ord=1069 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnBaseRegOpenKey = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, std::int32_t value2, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnBaseRegOpenKey, LoadError> ResolveBaseRegOpenKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBaseRegOpenKey>(s_cache, ModuleName, "BaseRegOpenKey");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeBaseRegOpenKey(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, std::int32_t value2, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveBaseRegOpenKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, value, value2, contextValue3);
}
/// @brief Dynamic wrapper for `BaseRegRestoreKey` (ord=1070 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnBaseRegRestoreKey = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value);
[[nodiscard]] inline std::expected<TFnBaseRegRestoreKey, LoadError> ResolveBaseRegRestoreKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBaseRegRestoreKey>(s_cache, ModuleName, "BaseRegRestoreKey");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeBaseRegRestoreKey(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value) noexcept
{
    const auto fn = ResolveBaseRegRestoreKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, value);
}
/// @brief Dynamic wrapper for `BaseRegSaveKeyEx` (ord=1071 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnBaseRegSaveKeyEx = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::int32_t value);
[[nodiscard]] inline std::expected<TFnBaseRegSaveKeyEx, LoadError> ResolveBaseRegSaveKeyEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBaseRegSaveKeyEx>(s_cache, ModuleName, "BaseRegSaveKeyEx");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeBaseRegSaveKeyEx(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::int32_t value) noexcept
{
    const auto fn = ResolveBaseRegSaveKeyEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3, value);
}
/// @brief Dynamic wrapper for `BaseRegSetKeySecurity` (ord=1072 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnBaseRegSetKeySecurity = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int32_t value, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnBaseRegSetKeySecurity, LoadError> ResolveBaseRegSetKeySecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBaseRegSetKeySecurity>(s_cache, ModuleName, "BaseRegSetKeySecurity");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeBaseRegSetKeySecurity(std::uintptr_t contextValue, std::int32_t value, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveBaseRegSetKeySecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, value, contextValue2);
}
/// @brief Dynamic wrapper for `BaseRegSetValue` (ord=1073 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnBaseRegSetValue = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, std::uintptr_t contextValue3, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnBaseRegSetValue, LoadError> ResolveBaseRegSetValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBaseRegSetValue>(s_cache, ModuleName, "BaseRegSetValue");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeBaseRegSetValue(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, std::uintptr_t contextValue3, std::int32_t value2) noexcept
{
    const auto fn = ResolveBaseRegSetValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, value, contextValue3, value2);
}
/// @brief Dynamic wrapper for `BaseRegUnLoadKey` (ord=1074 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnBaseRegUnLoadKey = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnBaseRegUnLoadKey, LoadError> ResolveBaseRegUnLoadKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBaseRegUnLoadKey>(s_cache, ModuleName, "BaseRegUnLoadKey");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeBaseRegUnLoadKey(std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveBaseRegUnLoadKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2);
}
/// @brief Dynamic wrapper for `BuildExplicitAccessWithNameA` (ord=1075 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnBuildExplicitAccessWithNameA = void(CBNT_WINAPI*)(void* pExplicitAccess, char* pTrusteeName, std::uint32_t accessPermissions, std::uint32_t accessMode, std::uint32_t inheritance);
[[nodiscard]] inline std::expected<TFnBuildExplicitAccessWithNameA, LoadError> ResolveBuildExplicitAccessWithNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildExplicitAccessWithNameA>(s_cache, ModuleName, "BuildExplicitAccessWithNameA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBuildExplicitAccessWithNameA(void* pExplicitAccess, char* pTrusteeName, std::uint32_t accessPermissions, std::uint32_t accessMode, std::uint32_t inheritance) noexcept
{
    const auto fn = ResolveBuildExplicitAccessWithNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pExplicitAccess, pTrusteeName, accessPermissions, accessMode, inheritance);
    return {};
}
/// @brief Dynamic wrapper for `BuildExplicitAccessWithNameW` (ord=1076 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnBuildExplicitAccessWithNameW = void(CBNT_WINAPI*)(void* pExplicitAccess, wchar_t* pTrusteeName, std::uint32_t accessPermissions, std::uint32_t accessMode, std::uint32_t inheritance);
[[nodiscard]] inline std::expected<TFnBuildExplicitAccessWithNameW, LoadError> ResolveBuildExplicitAccessWithNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildExplicitAccessWithNameW>(s_cache, ModuleName, "BuildExplicitAccessWithNameW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBuildExplicitAccessWithNameW(void* pExplicitAccess, wchar_t* pTrusteeName, std::uint32_t accessPermissions, std::uint32_t accessMode, std::uint32_t inheritance) noexcept
{
    const auto fn = ResolveBuildExplicitAccessWithNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pExplicitAccess, pTrusteeName, accessPermissions, accessMode, inheritance);
    return {};
}
/// @brief Dynamic wrapper for `BuildImpersonateExplicitAccessWithNameA` (ord=1077 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnBuildImpersonateExplicitAccessWithNameA = void(CBNT_WINAPI*)(void* pExplicitAccess, char* pTrusteeName, void* pTrustee, std::uint32_t accessPermissions, std::uint32_t accessMode, std::uint32_t inheritance);
[[nodiscard]] inline std::expected<TFnBuildImpersonateExplicitAccessWithNameA, LoadError> ResolveBuildImpersonateExplicitAccessWithNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildImpersonateExplicitAccessWithNameA>(s_cache, ModuleName, "BuildImpersonateExplicitAccessWithNameA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBuildImpersonateExplicitAccessWithNameA(void* pExplicitAccess, char* pTrusteeName, void* pTrustee, std::uint32_t accessPermissions, std::uint32_t accessMode, std::uint32_t inheritance) noexcept
{
    const auto fn = ResolveBuildImpersonateExplicitAccessWithNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pExplicitAccess, pTrusteeName, pTrustee, accessPermissions, accessMode, inheritance);
    return {};
}
/// @brief Dynamic wrapper for `BuildImpersonateExplicitAccessWithNameW` (ord=1078 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnBuildImpersonateExplicitAccessWithNameW = void(CBNT_WINAPI*)(void* pExplicitAccess, wchar_t* pTrusteeName, void* pTrustee, std::uint32_t accessPermissions, std::uint32_t accessMode, std::uint32_t inheritance);
[[nodiscard]] inline std::expected<TFnBuildImpersonateExplicitAccessWithNameW, LoadError> ResolveBuildImpersonateExplicitAccessWithNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildImpersonateExplicitAccessWithNameW>(s_cache, ModuleName, "BuildImpersonateExplicitAccessWithNameW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBuildImpersonateExplicitAccessWithNameW(void* pExplicitAccess, wchar_t* pTrusteeName, void* pTrustee, std::uint32_t accessPermissions, std::uint32_t accessMode, std::uint32_t inheritance) noexcept
{
    const auto fn = ResolveBuildImpersonateExplicitAccessWithNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pExplicitAccess, pTrusteeName, pTrustee, accessPermissions, accessMode, inheritance);
    return {};
}
/// @brief Dynamic wrapper for `BuildImpersonateTrusteeA` (ord=1079 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnBuildImpersonateTrusteeA = void(CBNT_WINAPI*)(void* pTrustee, void* pImpersonateTrustee);
[[nodiscard]] inline std::expected<TFnBuildImpersonateTrusteeA, LoadError> ResolveBuildImpersonateTrusteeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildImpersonateTrusteeA>(s_cache, ModuleName, "BuildImpersonateTrusteeA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBuildImpersonateTrusteeA(void* pTrustee, void* pImpersonateTrustee) noexcept
{
    const auto fn = ResolveBuildImpersonateTrusteeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pTrustee, pImpersonateTrustee);
    return {};
}
/// @brief Dynamic wrapper for `BuildImpersonateTrusteeW` (ord=1080 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnBuildImpersonateTrusteeW = void(CBNT_WINAPI*)(void* pTrustee, void* pImpersonateTrustee);
[[nodiscard]] inline std::expected<TFnBuildImpersonateTrusteeW, LoadError> ResolveBuildImpersonateTrusteeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildImpersonateTrusteeW>(s_cache, ModuleName, "BuildImpersonateTrusteeW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBuildImpersonateTrusteeW(void* pTrustee, void* pImpersonateTrustee) noexcept
{
    const auto fn = ResolveBuildImpersonateTrusteeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pTrustee, pImpersonateTrustee);
    return {};
}
/// @brief Dynamic wrapper for `BuildSecurityDescriptorA` (ord=1081 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnBuildSecurityDescriptorA = std::uint32_t(CBNT_WINAPI*)(void* pOwner, void* pGroup, std::uint32_t cCountOfAccessEntries, void* pListOfAccessEntries, std::uint32_t cCountOfAuditEntries, void* pListOfAuditEntries, void* pOldSD, std::uint32_t* pSizeNewSD, void* pNewSD);
[[nodiscard]] inline std::expected<TFnBuildSecurityDescriptorA, LoadError> ResolveBuildSecurityDescriptorA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildSecurityDescriptorA>(s_cache, ModuleName, "BuildSecurityDescriptorA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeBuildSecurityDescriptorA(void* pOwner, void* pGroup, std::uint32_t cCountOfAccessEntries, void* pListOfAccessEntries, std::uint32_t cCountOfAuditEntries, void* pListOfAuditEntries, void* pOldSD, std::uint32_t* pSizeNewSD, void* pNewSD) noexcept
{
    const auto fn = ResolveBuildSecurityDescriptorA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pOwner, pGroup, cCountOfAccessEntries, pListOfAccessEntries, cCountOfAuditEntries, pListOfAuditEntries, pOldSD, pSizeNewSD, pNewSD);
}
/// @brief Dynamic wrapper for `BuildSecurityDescriptorW` (ord=1082 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnBuildSecurityDescriptorW = std::uint32_t(CBNT_WINAPI*)(void* pOwner, void* pGroup, std::uint32_t cCountOfAccessEntries, void* pListOfAccessEntries, std::uint32_t cCountOfAuditEntries, void* pListOfAuditEntries, void* pOldSD, std::uint32_t* pSizeNewSD, void* pNewSD);
[[nodiscard]] inline std::expected<TFnBuildSecurityDescriptorW, LoadError> ResolveBuildSecurityDescriptorW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildSecurityDescriptorW>(s_cache, ModuleName, "BuildSecurityDescriptorW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeBuildSecurityDescriptorW(void* pOwner, void* pGroup, std::uint32_t cCountOfAccessEntries, void* pListOfAccessEntries, std::uint32_t cCountOfAuditEntries, void* pListOfAuditEntries, void* pOldSD, std::uint32_t* pSizeNewSD, void* pNewSD) noexcept
{
    const auto fn = ResolveBuildSecurityDescriptorW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pOwner, pGroup, cCountOfAccessEntries, pListOfAccessEntries, cCountOfAuditEntries, pListOfAuditEntries, pOldSD, pSizeNewSD, pNewSD);
}
/// @brief Dynamic wrapper for `BuildTrusteeWithNameA` (ord=1083 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnBuildTrusteeWithNameA = void(CBNT_WINAPI*)(void* pTrustee, char* pName);
[[nodiscard]] inline std::expected<TFnBuildTrusteeWithNameA, LoadError> ResolveBuildTrusteeWithNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildTrusteeWithNameA>(s_cache, ModuleName, "BuildTrusteeWithNameA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBuildTrusteeWithNameA(void* pTrustee, char* pName) noexcept
{
    const auto fn = ResolveBuildTrusteeWithNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pTrustee, pName);
    return {};
}
/// @brief Dynamic wrapper for `BuildTrusteeWithNameW` (ord=1084 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnBuildTrusteeWithNameW = void(CBNT_WINAPI*)(void* pTrustee, wchar_t* pName);
[[nodiscard]] inline std::expected<TFnBuildTrusteeWithNameW, LoadError> ResolveBuildTrusteeWithNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildTrusteeWithNameW>(s_cache, ModuleName, "BuildTrusteeWithNameW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBuildTrusteeWithNameW(void* pTrustee, wchar_t* pName) noexcept
{
    const auto fn = ResolveBuildTrusteeWithNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pTrustee, pName);
    return {};
}
/// @brief Dynamic wrapper for `BuildTrusteeWithObjectsAndNameA` (ord=1085 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnBuildTrusteeWithObjectsAndNameA = void(CBNT_WINAPI*)(void* pTrustee, void* pObjName, std::uint32_t objectType, char* objectTypeName, char* inheritedObjectTypeName, char* name);
[[nodiscard]] inline std::expected<TFnBuildTrusteeWithObjectsAndNameA, LoadError> ResolveBuildTrusteeWithObjectsAndNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildTrusteeWithObjectsAndNameA>(s_cache, ModuleName, "BuildTrusteeWithObjectsAndNameA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBuildTrusteeWithObjectsAndNameA(void* pTrustee, void* pObjName, std::uint32_t objectType, char* objectTypeName, char* inheritedObjectTypeName, char* name) noexcept
{
    const auto fn = ResolveBuildTrusteeWithObjectsAndNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pTrustee, pObjName, objectType, objectTypeName, inheritedObjectTypeName, name);
    return {};
}
/// @brief Dynamic wrapper for `BuildTrusteeWithObjectsAndNameW` (ord=1086 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnBuildTrusteeWithObjectsAndNameW = void(CBNT_WINAPI*)(void* pTrustee, void* pObjName, std::uint32_t objectType, wchar_t* objectTypeName, wchar_t* inheritedObjectTypeName, wchar_t* name);
[[nodiscard]] inline std::expected<TFnBuildTrusteeWithObjectsAndNameW, LoadError> ResolveBuildTrusteeWithObjectsAndNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildTrusteeWithObjectsAndNameW>(s_cache, ModuleName, "BuildTrusteeWithObjectsAndNameW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBuildTrusteeWithObjectsAndNameW(void* pTrustee, void* pObjName, std::uint32_t objectType, wchar_t* objectTypeName, wchar_t* inheritedObjectTypeName, wchar_t* name) noexcept
{
    const auto fn = ResolveBuildTrusteeWithObjectsAndNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pTrustee, pObjName, objectType, objectTypeName, inheritedObjectTypeName, name);
    return {};
}
/// @brief Dynamic wrapper for `BuildTrusteeWithObjectsAndSidA` (ord=1087 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnBuildTrusteeWithObjectsAndSidA = void(CBNT_WINAPI*)(void* pTrustee, void* pObjSid, GUID* pObjectGuid, GUID* pInheritedObjectGuid, void* pSid);
[[nodiscard]] inline std::expected<TFnBuildTrusteeWithObjectsAndSidA, LoadError> ResolveBuildTrusteeWithObjectsAndSidA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildTrusteeWithObjectsAndSidA>(s_cache, ModuleName, "BuildTrusteeWithObjectsAndSidA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBuildTrusteeWithObjectsAndSidA(void* pTrustee, void* pObjSid, GUID* pObjectGuid, GUID* pInheritedObjectGuid, void* pSid) noexcept
{
    const auto fn = ResolveBuildTrusteeWithObjectsAndSidA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pTrustee, pObjSid, pObjectGuid, pInheritedObjectGuid, pSid);
    return {};
}
/// @brief Dynamic wrapper for `BuildTrusteeWithObjectsAndSidW` (ord=1088 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnBuildTrusteeWithObjectsAndSidW = void(CBNT_WINAPI*)(void* pTrustee, void* pObjSid, GUID* pObjectGuid, GUID* pInheritedObjectGuid, void* pSid);
[[nodiscard]] inline std::expected<TFnBuildTrusteeWithObjectsAndSidW, LoadError> ResolveBuildTrusteeWithObjectsAndSidW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildTrusteeWithObjectsAndSidW>(s_cache, ModuleName, "BuildTrusteeWithObjectsAndSidW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBuildTrusteeWithObjectsAndSidW(void* pTrustee, void* pObjSid, GUID* pObjectGuid, GUID* pInheritedObjectGuid, void* pSid) noexcept
{
    const auto fn = ResolveBuildTrusteeWithObjectsAndSidW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pTrustee, pObjSid, pObjectGuid, pInheritedObjectGuid, pSid);
    return {};
}
/// @brief Dynamic wrapper for `BuildTrusteeWithSidA` (ord=1089 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnBuildTrusteeWithSidA = void(CBNT_WINAPI*)(void* pTrustee, void* pSid);
[[nodiscard]] inline std::expected<TFnBuildTrusteeWithSidA, LoadError> ResolveBuildTrusteeWithSidA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildTrusteeWithSidA>(s_cache, ModuleName, "BuildTrusteeWithSidA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBuildTrusteeWithSidA(void* pTrustee, void* pSid) noexcept
{
    const auto fn = ResolveBuildTrusteeWithSidA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pTrustee, pSid);
    return {};
}
/// @brief Dynamic wrapper for `BuildTrusteeWithSidW` (ord=1090 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnBuildTrusteeWithSidW = void(CBNT_WINAPI*)(void* pTrustee, void* pSid);
[[nodiscard]] inline std::expected<TFnBuildTrusteeWithSidW, LoadError> ResolveBuildTrusteeWithSidW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBuildTrusteeWithSidW>(s_cache, ModuleName, "BuildTrusteeWithSidW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBuildTrusteeWithSidW(void* pTrustee, void* pSid) noexcept
{
    const auto fn = ResolveBuildTrusteeWithSidW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pTrustee, pSid);
    return {};
}
/// @brief Dynamic wrapper for `CancelOverlappedAccess` (ord=1091 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCancelOverlappedAccess = std::int32_t(CBNT_WINAPI*)(char* multiByteString);
[[nodiscard]] inline std::expected<TFnCancelOverlappedAccess, LoadError> ResolveCancelOverlappedAccess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCancelOverlappedAccess>(s_cache, ModuleName, "CancelOverlappedAccess");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCancelOverlappedAccess(char* multiByteString) noexcept
{
    const auto fn = ResolveCancelOverlappedAccess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(multiByteString);
}
/// @brief Dynamic wrapper for `ChangeServiceConfig2A` (ord=1092 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `ChangeServiceConfig2W` (ord=1093 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `ChangeServiceConfigA` (ord=1094 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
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
/// @brief Dynamic wrapper for `ChangeServiceConfigW` (ord=1095 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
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
/// @brief Dynamic wrapper for `CheckForHiberboot` (ord=1096 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCheckForHiberboot = std::uint32_t(CBNT_WINAPI*)(std::uint8_t* pHiberboot, std::uint8_t bClearFlag);
[[nodiscard]] inline std::expected<TFnCheckForHiberboot, LoadError> ResolveCheckForHiberboot() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCheckForHiberboot>(s_cache, ModuleName, "CheckForHiberboot");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCheckForHiberboot(std::uint8_t* pHiberboot, std::uint8_t bClearFlag) noexcept
{
    const auto fn = ResolveCheckForHiberboot();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pHiberboot, bClearFlag);
}
/// @brief Dynamic wrapper for `CheckTokenMembership` (ord=1097 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCheckTokenMembership = std::int32_t(CBNT_WINAPI*)(HANDLE tokenHandle, void* sidToCheck, std::int32_t* isMember);
[[nodiscard]] inline std::expected<TFnCheckTokenMembership, LoadError> ResolveCheckTokenMembership() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCheckTokenMembership>(s_cache, ModuleName, "CheckTokenMembership");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCheckTokenMembership(HANDLE tokenHandle, void* sidToCheck, std::int32_t* isMember) noexcept
{
    const auto fn = ResolveCheckTokenMembership();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, sidToCheck, isMember);
}
/// @brief Dynamic wrapper for `ClearEventLogA` (ord=1098 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnClearEventLogA = std::int32_t(CBNT_WINAPI*)(HANDLE hEventLog, const char* backupFileName);
[[nodiscard]] inline std::expected<TFnClearEventLogA, LoadError> ResolveClearEventLogA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnClearEventLogA>(s_cache, ModuleName, "ClearEventLogA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeClearEventLogA(HANDLE hEventLog, const char* backupFileName) noexcept
{
    const auto fn = ResolveClearEventLogA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEventLog, backupFileName);
}
/// @brief Dynamic wrapper for `ClearEventLogW` (ord=1099 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnClearEventLogW = std::int32_t(CBNT_WINAPI*)(HANDLE hEventLog, const wchar_t* backupFileName);
[[nodiscard]] inline std::expected<TFnClearEventLogW, LoadError> ResolveClearEventLogW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnClearEventLogW>(s_cache, ModuleName, "ClearEventLogW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeClearEventLogW(HANDLE hEventLog, const wchar_t* backupFileName) noexcept
{
    const auto fn = ResolveClearEventLogW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEventLog, backupFileName);
}
/// @brief Dynamic wrapper for `CloseCodeAuthzLevel` (ord=1100 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCloseCodeAuthzLevel = std::int32_t(CBNT_WINAPI*)(void* hLevelHandle);
[[nodiscard]] inline std::expected<TFnCloseCodeAuthzLevel, LoadError> ResolveCloseCodeAuthzLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCloseCodeAuthzLevel>(s_cache, ModuleName, "CloseCodeAuthzLevel");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCloseCodeAuthzLevel(void* hLevelHandle) noexcept
{
    const auto fn = ResolveCloseCodeAuthzLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hLevelHandle);
}
/// @brief Dynamic wrapper for `CloseEncryptedFileRaw` (ord=1101 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCloseEncryptedFileRaw = void(CBNT_WINAPI*)(void* pvContext);
[[nodiscard]] inline std::expected<TFnCloseEncryptedFileRaw, LoadError> ResolveCloseEncryptedFileRaw() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCloseEncryptedFileRaw>(s_cache, ModuleName, "CloseEncryptedFileRaw");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCloseEncryptedFileRaw(void* pvContext) noexcept
{
    const auto fn = ResolveCloseEncryptedFileRaw();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pvContext);
    return {};
}
/// @brief Dynamic wrapper for `CloseEventLog` (ord=1102 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCloseEventLog = std::int32_t(CBNT_WINAPI*)(HANDLE hEventLog);
[[nodiscard]] inline std::expected<TFnCloseEventLog, LoadError> ResolveCloseEventLog() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCloseEventLog>(s_cache, ModuleName, "CloseEventLog");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCloseEventLog(HANDLE hEventLog) noexcept
{
    const auto fn = ResolveCloseEventLog();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEventLog);
}
/// @brief Dynamic wrapper for `CloseServiceHandle` (ord=1103 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `CloseThreadWaitChainSession` (ord=1104 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCloseThreadWaitChainSession = void(CBNT_WINAPI*)(void* wctHandle);
[[nodiscard]] inline std::expected<TFnCloseThreadWaitChainSession, LoadError> ResolveCloseThreadWaitChainSession() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCloseThreadWaitChainSession>(s_cache, ModuleName, "CloseThreadWaitChainSession");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCloseThreadWaitChainSession(void* wctHandle) noexcept
{
    const auto fn = ResolveCloseThreadWaitChainSession();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(wctHandle);
    return {};
}
/// @brief Dynamic wrapper for `CloseTrace` (ord=1105 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `CommandLineFromMsiDescriptor` (ord=1106 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnCommandLineFromMsiDescriptor = std::uint32_t(CBNT_WINAPI*)(wchar_t* descriptor, wchar_t* commandLine, std::uint32_t* commandLineLength);
[[nodiscard]] inline std::expected<TFnCommandLineFromMsiDescriptor, LoadError> ResolveCommandLineFromMsiDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCommandLineFromMsiDescriptor>(s_cache, ModuleName, "CommandLineFromMsiDescriptor");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCommandLineFromMsiDescriptor(wchar_t* descriptor, wchar_t* commandLine, std::uint32_t* commandLineLength) noexcept
{
    const auto fn = ResolveCommandLineFromMsiDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(descriptor, commandLine, commandLineLength);
}
/// @brief Dynamic wrapper for `ComputeAccessTokenFromCodeAuthzLevel` (ord=1107 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnComputeAccessTokenFromCodeAuthzLevel = std::int32_t(CBNT_WINAPI*)(void* levelHandle, HANDLE inAccessToken, HANDLE* outAccessToken, std::uint32_t dwFlags, void* reserved);
[[nodiscard]] inline std::expected<TFnComputeAccessTokenFromCodeAuthzLevel, LoadError> ResolveComputeAccessTokenFromCodeAuthzLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnComputeAccessTokenFromCodeAuthzLevel>(s_cache, ModuleName, "ComputeAccessTokenFromCodeAuthzLevel");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeComputeAccessTokenFromCodeAuthzLevel(void* levelHandle, HANDLE inAccessToken, HANDLE* outAccessToken, std::uint32_t dwFlags, void* reserved) noexcept
{
    const auto fn = ResolveComputeAccessTokenFromCodeAuthzLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(levelHandle, inAccessToken, outAccessToken, dwFlags, reserved);
}
/// @brief Dynamic wrapper for `ControlService` (ord=1108 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `ControlServiceExA` (ord=1109 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `ControlServiceExW` (ord=1110 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `ControlTraceA` (ord=1111 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `ControlTraceW` (ord=1112 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `ConvertAccessToSecurityDescriptorA` (ord=1113 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnConvertAccessToSecurityDescriptorA = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, char* multiByteString, char* buffer, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnConvertAccessToSecurityDescriptorA, LoadError> ResolveConvertAccessToSecurityDescriptorA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertAccessToSecurityDescriptorA>(s_cache, ModuleName, "ConvertAccessToSecurityDescriptorA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertAccessToSecurityDescriptorA(void* context, void* context2, char* multiByteString, char* buffer, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveConvertAccessToSecurityDescriptorA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, multiByteString, buffer, contextValue);
}
/// @brief Dynamic wrapper for `ConvertAccessToSecurityDescriptorW` (ord=1114 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnConvertAccessToSecurityDescriptorW = std::int32_t(CBNT_WINAPI*)(char* multiByteString, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4);
[[nodiscard]] inline std::expected<TFnConvertAccessToSecurityDescriptorW, LoadError> ResolveConvertAccessToSecurityDescriptorW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertAccessToSecurityDescriptorW>(s_cache, ModuleName, "ConvertAccessToSecurityDescriptorW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertAccessToSecurityDescriptorW(char* multiByteString, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4) noexcept
{
    const auto fn = ResolveConvertAccessToSecurityDescriptorW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(multiByteString, contextValue, contextValue2, contextValue3, contextValue4);
}
/// @brief Dynamic wrapper for `ConvertSDToStringSDDomainW` (ord=1115 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnConvertSDToStringSDDomainW = std::uintptr_t(CBNT_WINAPI*)(void* context, void* sid, void* securityDescriptor, std::int32_t value, std::uint32_t securityInformation, wchar_t** stringSecurityDescriptor, std::uint32_t* stringSecurityDescriptorLen);
[[nodiscard]] inline std::expected<TFnConvertSDToStringSDDomainW, LoadError> ResolveConvertSDToStringSDDomainW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertSDToStringSDDomainW>(s_cache, ModuleName, "ConvertSDToStringSDDomainW");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeConvertSDToStringSDDomainW(void* context, void* sid, void* securityDescriptor, std::int32_t value, std::uint32_t securityInformation, wchar_t** stringSecurityDescriptor, std::uint32_t* stringSecurityDescriptorLen) noexcept
{
    const auto fn = ResolveConvertSDToStringSDDomainW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, sid, securityDescriptor, value, securityInformation, stringSecurityDescriptor, stringSecurityDescriptorLen);
}
/// @brief Dynamic wrapper for `ConvertSDToStringSDRootDomainA` (ord=1116 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnConvertSDToStringSDRootDomainA = std::int32_t(CBNT_WINAPI*)(void* sid, void* securityDescriptor, std::int32_t value, std::uint32_t securityInformation, void* context, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnConvertSDToStringSDRootDomainA, LoadError> ResolveConvertSDToStringSDRootDomainA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertSDToStringSDRootDomainA>(s_cache, ModuleName, "ConvertSDToStringSDRootDomainA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertSDToStringSDRootDomainA(void* sid, void* securityDescriptor, std::int32_t value, std::uint32_t securityInformation, void* context, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveConvertSDToStringSDRootDomainA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, securityDescriptor, value, securityInformation, context, outInt);
}
/// @brief Dynamic wrapper for `ConvertSDToStringSDRootDomainW` (ord=1117 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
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
/// @brief Dynamic wrapper for `ConvertSecurityDescriptorToAccessA` (ord=1118 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnConvertSecurityDescriptorToAccessA = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, void* context, void** outPointer, void** outPointer2, char** hMem, char** outBuffer);
[[nodiscard]] inline std::expected<TFnConvertSecurityDescriptorToAccessA, LoadError> ResolveConvertSecurityDescriptorToAccessA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertSecurityDescriptorToAccessA>(s_cache, ModuleName, "ConvertSecurityDescriptorToAccessA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertSecurityDescriptorToAccessA(std::uintptr_t contextValue, std::uint32_t flags, void* context, void** outPointer, void** outPointer2, char** hMem, char** outBuffer) noexcept
{
    const auto fn = ResolveConvertSecurityDescriptorToAccessA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, context, outPointer, outPointer2, hMem, outBuffer);
}
/// @brief Dynamic wrapper for `ConvertSecurityDescriptorToAccessNamedA` (ord=1119 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnConvertSecurityDescriptorToAccessNamedA = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, void* context, void** outPointer, void** outPointer2, char** hMem, char** outBuffer);
[[nodiscard]] inline std::expected<TFnConvertSecurityDescriptorToAccessNamedA, LoadError> ResolveConvertSecurityDescriptorToAccessNamedA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertSecurityDescriptorToAccessNamedA>(s_cache, ModuleName, "ConvertSecurityDescriptorToAccessNamedA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertSecurityDescriptorToAccessNamedA(std::uintptr_t contextValue, std::uint32_t flags, void* context, void** outPointer, void** outPointer2, char** hMem, char** outBuffer) noexcept
{
    const auto fn = ResolveConvertSecurityDescriptorToAccessNamedA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, context, outPointer, outPointer2, hMem, outBuffer);
}
/// @brief Dynamic wrapper for `ConvertSecurityDescriptorToAccessNamedW` (ord=1120 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnConvertSecurityDescriptorToAccessNamedW = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, void* context, void** outPointer, void** outPointer2, void** outPointer3, void** outPointer4);
[[nodiscard]] inline std::expected<TFnConvertSecurityDescriptorToAccessNamedW, LoadError> ResolveConvertSecurityDescriptorToAccessNamedW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertSecurityDescriptorToAccessNamedW>(s_cache, ModuleName, "ConvertSecurityDescriptorToAccessNamedW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertSecurityDescriptorToAccessNamedW(std::uintptr_t contextValue, std::uint32_t flags, void* context, void** outPointer, void** outPointer2, void** outPointer3, void** outPointer4) noexcept
{
    const auto fn = ResolveConvertSecurityDescriptorToAccessNamedW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, context, outPointer, outPointer2, outPointer3, outPointer4);
}
/// @brief Dynamic wrapper for `ConvertSecurityDescriptorToAccessW` (ord=1121 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnConvertSecurityDescriptorToAccessW = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, void* context, void** outPointer, void** outPointer2, void** outPointer3, void** outPointer4);
[[nodiscard]] inline std::expected<TFnConvertSecurityDescriptorToAccessW, LoadError> ResolveConvertSecurityDescriptorToAccessW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertSecurityDescriptorToAccessW>(s_cache, ModuleName, "ConvertSecurityDescriptorToAccessW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertSecurityDescriptorToAccessW(std::uintptr_t contextValue, std::uint32_t flags, void* context, void** outPointer, void** outPointer2, void** outPointer3, void** outPointer4) noexcept
{
    const auto fn = ResolveConvertSecurityDescriptorToAccessW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, context, outPointer, outPointer2, outPointer3, outPointer4);
}
/// @brief Dynamic wrapper for `ConvertSecurityDescriptorToStringSecurityDescriptorA` (ord=1122 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnConvertSecurityDescriptorToStringSecurityDescriptorA = std::int32_t(CBNT_WINAPI*)(void* securityDescriptor, std::uint32_t requestedStringSDRevision, std::uint32_t securityInformation, void* stringSecurityDescriptor, std::uint32_t* stringSecurityDescriptorLen);
[[nodiscard]] inline std::expected<TFnConvertSecurityDescriptorToStringSecurityDescriptorA, LoadError> ResolveConvertSecurityDescriptorToStringSecurityDescriptorA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertSecurityDescriptorToStringSecurityDescriptorA>(s_cache, ModuleName, "ConvertSecurityDescriptorToStringSecurityDescriptorA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertSecurityDescriptorToStringSecurityDescriptorA(void* securityDescriptor, std::uint32_t requestedStringSDRevision, std::uint32_t securityInformation, void* stringSecurityDescriptor, std::uint32_t* stringSecurityDescriptorLen) noexcept
{
    const auto fn = ResolveConvertSecurityDescriptorToStringSecurityDescriptorA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, requestedStringSDRevision, securityInformation, stringSecurityDescriptor, stringSecurityDescriptorLen);
}
/// @brief Dynamic wrapper for `ConvertSecurityDescriptorToStringSecurityDescriptorW` (ord=1123 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `ConvertSidToStringSidA` (ord=1124 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnConvertSidToStringSidA = std::int32_t(CBNT_WINAPI*)(void* sid, void* stringSid);
[[nodiscard]] inline std::expected<TFnConvertSidToStringSidA, LoadError> ResolveConvertSidToStringSidA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertSidToStringSidA>(s_cache, ModuleName, "ConvertSidToStringSidA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertSidToStringSidA(void* sid, void* stringSid) noexcept
{
    const auto fn = ResolveConvertSidToStringSidA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, stringSid);
}
/// @brief Dynamic wrapper for `ConvertSidToStringSidW` (ord=1125 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `ConvertStringSDToSDDomainA` (ord=1126 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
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
/// @brief Dynamic wrapper for `ConvertStringSDToSDDomainW` (ord=1127 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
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
/// @brief Dynamic wrapper for `ConvertStringSDToSDRootDomainA` (ord=1128 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnConvertStringSDToSDRootDomainA = std::int32_t(CBNT_WINAPI*)(void* context, const char* sourceString, std::int32_t value, void* securityDescriptor, std::uint32_t* securityDescriptorSize);
[[nodiscard]] inline std::expected<TFnConvertStringSDToSDRootDomainA, LoadError> ResolveConvertStringSDToSDRootDomainA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertStringSDToSDRootDomainA>(s_cache, ModuleName, "ConvertStringSDToSDRootDomainA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertStringSDToSDRootDomainA(void* context, const char* sourceString, std::int32_t value, void* securityDescriptor, std::uint32_t* securityDescriptorSize) noexcept
{
    const auto fn = ResolveConvertStringSDToSDRootDomainA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, sourceString, value, securityDescriptor, securityDescriptorSize);
}
/// @brief Dynamic wrapper for `ConvertStringSDToSDRootDomainW` (ord=1129 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `ConvertStringSecurityDescriptorToSecurityDescriptorA` (ord=1130 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnConvertStringSecurityDescriptorToSecurityDescriptorA = std::int32_t(CBNT_WINAPI*)(const char* stringSecurityDescriptor, std::uint32_t stringSDRevision, void** securityDescriptor, std::uint32_t* securityDescriptorSize);
[[nodiscard]] inline std::expected<TFnConvertStringSecurityDescriptorToSecurityDescriptorA, LoadError> ResolveConvertStringSecurityDescriptorToSecurityDescriptorA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertStringSecurityDescriptorToSecurityDescriptorA>(s_cache, ModuleName, "ConvertStringSecurityDescriptorToSecurityDescriptorA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertStringSecurityDescriptorToSecurityDescriptorA(const char* stringSecurityDescriptor, std::uint32_t stringSDRevision, void** securityDescriptor, std::uint32_t* securityDescriptorSize) noexcept
{
    const auto fn = ResolveConvertStringSecurityDescriptorToSecurityDescriptorA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stringSecurityDescriptor, stringSDRevision, securityDescriptor, securityDescriptorSize);
}
/// @brief Dynamic wrapper for `ConvertStringSecurityDescriptorToSecurityDescriptorW` (ord=1131 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `ConvertStringSidToSidA` (ord=1132 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnConvertStringSidToSidA = std::int32_t(CBNT_WINAPI*)(const char* stringSid, void* sid);
[[nodiscard]] inline std::expected<TFnConvertStringSidToSidA, LoadError> ResolveConvertStringSidToSidA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertStringSidToSidA>(s_cache, ModuleName, "ConvertStringSidToSidA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertStringSidToSidA(const char* stringSid, void* sid) noexcept
{
    const auto fn = ResolveConvertStringSidToSidA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stringSid, sid);
}
/// @brief Dynamic wrapper for `ConvertStringSidToSidW` (ord=1133 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `ConvertToAutoInheritPrivateObjectSecurity` (ord=1134 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnConvertToAutoInheritPrivateObjectSecurity = std::int32_t(CBNT_WINAPI*)(void* parentDescriptor, void* currentSecurityDescriptor, void** newSecurityDescriptor, GUID* objectType, std::uint8_t isDirectoryObject, GENERIC_MAPPING* genericMapping);
[[nodiscard]] inline std::expected<TFnConvertToAutoInheritPrivateObjectSecurity, LoadError> ResolveConvertToAutoInheritPrivateObjectSecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConvertToAutoInheritPrivateObjectSecurity>(s_cache, ModuleName, "ConvertToAutoInheritPrivateObjectSecurity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConvertToAutoInheritPrivateObjectSecurity(void* parentDescriptor, void* currentSecurityDescriptor, void** newSecurityDescriptor, GUID* objectType, std::uint8_t isDirectoryObject, GENERIC_MAPPING* genericMapping) noexcept
{
    const auto fn = ResolveConvertToAutoInheritPrivateObjectSecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parentDescriptor, currentSecurityDescriptor, newSecurityDescriptor, objectType, isDirectoryObject, genericMapping);
}
/// @brief Dynamic wrapper for `CopySid` (ord=1135 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCopySid = std::int32_t(CBNT_WINAPI*)(std::uint32_t nDestinationSidLength, void* pDestinationSid, void* pSourceSid);
[[nodiscard]] inline std::expected<TFnCopySid, LoadError> ResolveCopySid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCopySid>(s_cache, ModuleName, "CopySid");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCopySid(std::uint32_t nDestinationSidLength, void* pDestinationSid, void* pSourceSid) noexcept
{
    const auto fn = ResolveCopySid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nDestinationSidLength, pDestinationSid, pSourceSid);
}
/// @brief Dynamic wrapper for `CreateCodeAuthzLevel` (ord=1136 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCreateCodeAuthzLevel = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwScopeId, std::uint32_t dwLevelId, std::uint32_t openFlags, void* pLevelHandle, void* reserved);
[[nodiscard]] inline std::expected<TFnCreateCodeAuthzLevel, LoadError> ResolveCreateCodeAuthzLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateCodeAuthzLevel>(s_cache, ModuleName, "CreateCodeAuthzLevel");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateCodeAuthzLevel(std::uint32_t dwScopeId, std::uint32_t dwLevelId, std::uint32_t openFlags, void* pLevelHandle, void* reserved) noexcept
{
    const auto fn = ResolveCreateCodeAuthzLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwScopeId, dwLevelId, openFlags, pLevelHandle, reserved);
}
/// @brief Dynamic wrapper for `CreatePrivateObjectSecurity` (ord=1137 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCreatePrivateObjectSecurity = std::int32_t(CBNT_WINAPI*)(void* parentDescriptor, void* creatorDescriptor, void** newDescriptor, std::int32_t isDirectoryObject, HANDLE token, GENERIC_MAPPING* genericMapping);
[[nodiscard]] inline std::expected<TFnCreatePrivateObjectSecurity, LoadError> ResolveCreatePrivateObjectSecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreatePrivateObjectSecurity>(s_cache, ModuleName, "CreatePrivateObjectSecurity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreatePrivateObjectSecurity(void* parentDescriptor, void* creatorDescriptor, void** newDescriptor, std::int32_t isDirectoryObject, HANDLE token, GENERIC_MAPPING* genericMapping) noexcept
{
    const auto fn = ResolveCreatePrivateObjectSecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parentDescriptor, creatorDescriptor, newDescriptor, isDirectoryObject, token, genericMapping);
}
/// @brief Dynamic wrapper for `CreatePrivateObjectSecurityEx` (ord=1138 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnCreatePrivateObjectSecurityEx = std::int32_t(CBNT_WINAPI*)(void* parentDescriptor, void* creatorDescriptor, void** newDescriptor, GUID* objectType, std::int32_t isContainerObject, std::uint32_t autoInheritFlags, HANDLE token, GENERIC_MAPPING* genericMapping);
[[nodiscard]] inline std::expected<TFnCreatePrivateObjectSecurityEx, LoadError> ResolveCreatePrivateObjectSecurityEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreatePrivateObjectSecurityEx>(s_cache, ModuleName, "CreatePrivateObjectSecurityEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreatePrivateObjectSecurityEx(void* parentDescriptor, void* creatorDescriptor, void** newDescriptor, GUID* objectType, std::int32_t isContainerObject, std::uint32_t autoInheritFlags, HANDLE token, GENERIC_MAPPING* genericMapping) noexcept
{
    const auto fn = ResolveCreatePrivateObjectSecurityEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parentDescriptor, creatorDescriptor, newDescriptor, objectType, isContainerObject, autoInheritFlags, token, genericMapping);
}
/// @brief Dynamic wrapper for `CreatePrivateObjectSecurityWithMultipleInheritance` (ord=1139 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnCreatePrivateObjectSecurityWithMultipleInheritance = std::int32_t(CBNT_WINAPI*)(void* parentDescriptor, void* creatorDescriptor, void** newDescriptor, GUID** objectTypes, std::uint32_t guidCount, std::int32_t isContainerObject, std::uint32_t autoInheritFlags, HANDLE token, GENERIC_MAPPING* genericMapping);
[[nodiscard]] inline std::expected<TFnCreatePrivateObjectSecurityWithMultipleInheritance, LoadError> ResolveCreatePrivateObjectSecurityWithMultipleInheritance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreatePrivateObjectSecurityWithMultipleInheritance>(s_cache, ModuleName, "CreatePrivateObjectSecurityWithMultipleInheritance");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreatePrivateObjectSecurityWithMultipleInheritance(void* parentDescriptor, void* creatorDescriptor, void** newDescriptor, GUID** objectTypes, std::uint32_t guidCount, std::int32_t isContainerObject, std::uint32_t autoInheritFlags, HANDLE token, GENERIC_MAPPING* genericMapping) noexcept
{
    const auto fn = ResolveCreatePrivateObjectSecurityWithMultipleInheritance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parentDescriptor, creatorDescriptor, newDescriptor, objectTypes, guidCount, isContainerObject, autoInheritFlags, token, genericMapping);
}
/// @brief Dynamic wrapper for `CreateProcessAsUserA` (ord=1140 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnCreateProcessAsUserA = std::int32_t(CBNT_WINAPI*)(HANDLE hToken, const char* applicationName, char* commandLine, SECURITY_ATTRIBUTES* processAttributes, SECURITY_ATTRIBUTES* threadAttributes, std::int32_t bInheritHandles, std::uint32_t dwCreationFlags, void* environment, const char* currentDirectory, STARTUPINFOA* startupInfo, PROCESS_INFORMATION* processInformation);
[[nodiscard]] inline std::expected<TFnCreateProcessAsUserA, LoadError> ResolveCreateProcessAsUserA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateProcessAsUserA>(s_cache, ModuleName, "CreateProcessAsUserA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateProcessAsUserA(HANDLE hToken, const char* applicationName, char* commandLine, SECURITY_ATTRIBUTES* processAttributes, SECURITY_ATTRIBUTES* threadAttributes, std::int32_t bInheritHandles, std::uint32_t dwCreationFlags, void* environment, const char* currentDirectory, STARTUPINFOA* startupInfo, PROCESS_INFORMATION* processInformation) noexcept
{
    const auto fn = ResolveCreateProcessAsUserA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hToken, applicationName, commandLine, processAttributes, threadAttributes, bInheritHandles, dwCreationFlags, environment, currentDirectory, startupInfo, processInformation);
}
/// @brief Dynamic wrapper for `CreateProcessAsUserW` (ord=1141 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnCreateProcessAsUserW = std::int32_t(CBNT_WINAPI*)(HANDLE hToken, const wchar_t* applicationName, wchar_t* commandLine, SECURITY_ATTRIBUTES* processAttributes, SECURITY_ATTRIBUTES* threadAttributes, std::int32_t bInheritHandles, std::uint32_t dwCreationFlags, void* environment, const wchar_t* currentDirectory, STARTUPINFOW* startupInfo, PROCESS_INFORMATION* processInformation);
[[nodiscard]] inline std::expected<TFnCreateProcessAsUserW, LoadError> ResolveCreateProcessAsUserW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateProcessAsUserW>(s_cache, ModuleName, "CreateProcessAsUserW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateProcessAsUserW(HANDLE hToken, const wchar_t* applicationName, wchar_t* commandLine, SECURITY_ATTRIBUTES* processAttributes, SECURITY_ATTRIBUTES* threadAttributes, std::int32_t bInheritHandles, std::uint32_t dwCreationFlags, void* environment, const wchar_t* currentDirectory, STARTUPINFOW* startupInfo, PROCESS_INFORMATION* processInformation) noexcept
{
    const auto fn = ResolveCreateProcessAsUserW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hToken, applicationName, commandLine, processAttributes, threadAttributes, bInheritHandles, dwCreationFlags, environment, currentDirectory, startupInfo, processInformation);
}
/// @brief Dynamic wrapper for `CreateProcessWithLogonW` (ord=1142 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnCreateProcessWithLogonW = std::int32_t(CBNT_WINAPI*)(const wchar_t* username, const wchar_t* domain, const wchar_t* password, std::uint32_t dwLogonFlags, const wchar_t* applicationName, wchar_t* commandLine, std::uint32_t dwCreationFlags, void* environment, const wchar_t* currentDirectory, STARTUPINFOW* startupInfo, PROCESS_INFORMATION* processInformation);
[[nodiscard]] inline std::expected<TFnCreateProcessWithLogonW, LoadError> ResolveCreateProcessWithLogonW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateProcessWithLogonW>(s_cache, ModuleName, "CreateProcessWithLogonW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateProcessWithLogonW(const wchar_t* username, const wchar_t* domain, const wchar_t* password, std::uint32_t dwLogonFlags, const wchar_t* applicationName, wchar_t* commandLine, std::uint32_t dwCreationFlags, void* environment, const wchar_t* currentDirectory, STARTUPINFOW* startupInfo, PROCESS_INFORMATION* processInformation) noexcept
{
    const auto fn = ResolveCreateProcessWithLogonW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(username, domain, password, dwLogonFlags, applicationName, commandLine, dwCreationFlags, environment, currentDirectory, startupInfo, processInformation);
}
/// @brief Dynamic wrapper for `CreateProcessWithTokenW` (ord=1143 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnCreateProcessWithTokenW = std::int32_t(CBNT_WINAPI*)(HANDLE hToken, std::uint32_t dwLogonFlags, const wchar_t* applicationName, wchar_t* commandLine, std::uint32_t dwCreationFlags, void* environment, const wchar_t* currentDirectory, STARTUPINFOW* startupInfo, PROCESS_INFORMATION* processInformation);
[[nodiscard]] inline std::expected<TFnCreateProcessWithTokenW, LoadError> ResolveCreateProcessWithTokenW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateProcessWithTokenW>(s_cache, ModuleName, "CreateProcessWithTokenW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateProcessWithTokenW(HANDLE hToken, std::uint32_t dwLogonFlags, const wchar_t* applicationName, wchar_t* commandLine, std::uint32_t dwCreationFlags, void* environment, const wchar_t* currentDirectory, STARTUPINFOW* startupInfo, PROCESS_INFORMATION* processInformation) noexcept
{
    const auto fn = ResolveCreateProcessWithTokenW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hToken, dwLogonFlags, applicationName, commandLine, dwCreationFlags, environment, currentDirectory, startupInfo, processInformation);
}
/// @brief Dynamic wrapper for `CreateRestrictedToken` (ord=1144 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnCreateRestrictedToken = std::int32_t(CBNT_WINAPI*)(HANDLE existingTokenHandle, std::uint32_t flags, std::uint32_t disableSidCount, SID_AND_ATTRIBUTES* sidsToDisable, std::uint32_t deletePrivilegeCount, LUID_AND_ATTRIBUTES* privilegesToDelete, std::uint32_t restrictedSidCount, SID_AND_ATTRIBUTES* sidsToRestrict, HANDLE* newTokenHandle);
[[nodiscard]] inline std::expected<TFnCreateRestrictedToken, LoadError> ResolveCreateRestrictedToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateRestrictedToken>(s_cache, ModuleName, "CreateRestrictedToken");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateRestrictedToken(HANDLE existingTokenHandle, std::uint32_t flags, std::uint32_t disableSidCount, SID_AND_ATTRIBUTES* sidsToDisable, std::uint32_t deletePrivilegeCount, LUID_AND_ATTRIBUTES* privilegesToDelete, std::uint32_t restrictedSidCount, SID_AND_ATTRIBUTES* sidsToRestrict, HANDLE* newTokenHandle) noexcept
{
    const auto fn = ResolveCreateRestrictedToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(existingTokenHandle, flags, disableSidCount, sidsToDisable, deletePrivilegeCount, privilegesToDelete, restrictedSidCount, sidsToRestrict, newTokenHandle);
}
/// @brief Dynamic wrapper for `CreateServiceA` (ord=1145 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=52B).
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
/// @brief Dynamic wrapper for `CreateServiceEx` (ord=1146 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=56B).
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
/// @brief Dynamic wrapper for `CreateServiceW` (ord=1147 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=52B).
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
/// @brief Dynamic wrapper for `CreateTraceInstanceId` (ord=1148 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=8B | fwd=ntdll.EtwCreateTraceInstanceId).
using TFnCreateTraceInstanceId = std::uint32_t(CBNT_WINAPI*)(HANDLE regHandle, void* instInfo);
[[nodiscard]] inline std::expected<TFnCreateTraceInstanceId, LoadError> ResolveCreateTraceInstanceId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateTraceInstanceId>(s_cache, ModuleName, "CreateTraceInstanceId");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCreateTraceInstanceId(HANDLE regHandle, void* instInfo) noexcept
{
    const auto fn = ResolveCreateTraceInstanceId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, instInfo);
}
/// @brief Dynamic wrapper for `CreateWellKnownSid` (ord=1149 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCreateWellKnownSid = std::int32_t(CBNT_WINAPI*)(std::uint32_t wellKnownSidType, void* domainSid, void* pSid, std::uint32_t* cbSid);
[[nodiscard]] inline std::expected<TFnCreateWellKnownSid, LoadError> ResolveCreateWellKnownSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateWellKnownSid>(s_cache, ModuleName, "CreateWellKnownSid");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateWellKnownSid(std::uint32_t wellKnownSidType, void* domainSid, void* pSid, std::uint32_t* cbSid) noexcept
{
    const auto fn = ResolveCreateWellKnownSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wellKnownSidType, domainSid, pSid, cbSid);
}
/// @brief Dynamic wrapper for `CredBackupCredentials` (ord=1150 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `CredDeleteA` (ord=1151 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `CredDeleteW` (ord=1152 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `CredEncryptAndMarshalBinaryBlob` (ord=1153 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `CredEnumerateA` (ord=1154 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `CredEnumerateW` (ord=1155 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `CredFindBestCredentialA` (ord=1156 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `CredFindBestCredentialW` (ord=1157 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `CredFree` (ord=1158 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `CredGetSessionTypes` (ord=1159 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `CredGetTargetInfoA` (ord=1160 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `CredGetTargetInfoW` (ord=1161 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `CredIsMarshaledCredentialA` (ord=1162 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCredIsMarshaledCredentialA = std::int32_t(CBNT_WINAPI*)(const char* marshaledCredential);
[[nodiscard]] inline std::expected<TFnCredIsMarshaledCredentialA, LoadError> ResolveCredIsMarshaledCredentialA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredIsMarshaledCredentialA>(s_cache, ModuleName, "CredIsMarshaledCredentialA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredIsMarshaledCredentialA(const char* marshaledCredential) noexcept
{
    const auto fn = ResolveCredIsMarshaledCredentialA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(marshaledCredential);
}
/// @brief Dynamic wrapper for `CredIsMarshaledCredentialW` (ord=1163 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `CredIsProtectedA` (ord=1164 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `CredIsProtectedW` (ord=1165 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `CredMarshalCredentialA` (ord=1166 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `CredMarshalCredentialW` (ord=1167 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `CredProfileLoaded` (ord=1168 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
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
/// @brief Cross-DLL semantic thunk matching CredProfileLoadedEx (exact x86_bytes=4). (ord=1169 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B)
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
/// @brief Dynamic wrapper for `CredProfileUnloaded` (ord=1170 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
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
/// @brief Dynamic wrapper for `CredProtectA` (ord=1171 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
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
/// @brief Dynamic wrapper for `CredProtectW` (ord=1172 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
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
/// @brief Dynamic wrapper for `CredReadA` (ord=1173 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `CredReadByTokenHandle` (ord=1174 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `CredReadDomainCredentialsA` (ord=1175 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `CredReadDomainCredentialsW` (ord=1176 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `CredReadW` (ord=1177 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `CredRenameA` (ord=1178 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCredRenameA = std::int32_t(CBNT_WINAPI*)(const char* oldTargetName, const char* newTargetName, std::uint32_t type, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCredRenameA, LoadError> ResolveCredRenameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredRenameA>(s_cache, ModuleName, "CredRenameA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredRenameA(const char* oldTargetName, const char* newTargetName, std::uint32_t type, std::uint32_t flags) noexcept
{
    const auto fn = ResolveCredRenameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(oldTargetName, newTargetName, type, flags);
}
/// @brief Dynamic wrapper for `CredRenameW` (ord=1179 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCredRenameW = std::int32_t(CBNT_WINAPI*)(const wchar_t* oldTargetName, const wchar_t* newTargetName, std::uint32_t type, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCredRenameW, LoadError> ResolveCredRenameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCredRenameW>(s_cache, ModuleName, "CredRenameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCredRenameW(const wchar_t* oldTargetName, const wchar_t* newTargetName, std::uint32_t type, std::uint32_t flags) noexcept
{
    const auto fn = ResolveCredRenameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(oldTargetName, newTargetName, type, flags);
}
/// @brief Dynamic wrapper for `CredRestoreCredentials` (ord=1180 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `CredUnmarshalCredentialA` (ord=1181 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `CredUnmarshalCredentialW` (ord=1182 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `CredUnprotectA` (ord=1183 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `CredUnprotectW` (ord=1184 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `CredWriteA` (ord=1185 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `CredWriteDomainCredentialsA` (ord=1186 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `CredWriteDomainCredentialsW` (ord=1187 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `CredWriteW` (ord=1188 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `CredpConvertCredential` (ord=1189 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `CredpConvertOneCredentialSize` (ord=1190 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `CredpConvertTargetInfo` (ord=1191 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `CredpDecodeCredential` (ord=1192 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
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
/// @brief Cross-DLL semantic thunk matching CredpEncodeCredential (exact x86_bytes=4). (ord=1193 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B)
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
/// @brief Dynamic wrapper for `CredpEncodeSecret` (ord=1194 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `CryptAcquireContextA` (ord=1195 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCryptAcquireContextA = std::int32_t(CBNT_WINAPI*)(std::uintptr_t* phProv, const char* szContainer, const char* szProvider, std::uint32_t dwProvType, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptAcquireContextA, LoadError> ResolveCryptAcquireContextA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptAcquireContextA>(s_cache, ModuleName, "CryptAcquireContextA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptAcquireContextA(std::uintptr_t* phProv, const char* szContainer, const char* szProvider, std::uint32_t dwProvType, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptAcquireContextA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(phProv, szContainer, szProvider, dwProvType, dwFlags);
}
/// @brief Dynamic wrapper for `CryptAcquireContextW` (ord=1196 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCryptAcquireContextW = std::int32_t(CBNT_WINAPI*)(std::uintptr_t* phProv, const wchar_t* szContainer, const wchar_t* szProvider, std::uint32_t dwProvType, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptAcquireContextW, LoadError> ResolveCryptAcquireContextW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptAcquireContextW>(s_cache, ModuleName, "CryptAcquireContextW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptAcquireContextW(std::uintptr_t* phProv, const wchar_t* szContainer, const wchar_t* szProvider, std::uint32_t dwProvType, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptAcquireContextW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(phProv, szContainer, szProvider, dwProvType, dwFlags);
}
/// @brief Dynamic wrapper for `CryptContextAddRef` (ord=1197 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCryptContextAddRef = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProv, std::uint32_t* pdwReserved, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptContextAddRef, LoadError> ResolveCryptContextAddRef() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptContextAddRef>(s_cache, ModuleName, "CryptContextAddRef");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptContextAddRef(std::uintptr_t hProv, std::uint32_t* pdwReserved, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptContextAddRef();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProv, pdwReserved, dwFlags);
}
/// @brief Dynamic wrapper for `CryptCreateHash` (ord=1198 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCryptCreateHash = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProv, std::uint32_t algid, std::uintptr_t hKey, std::uint32_t dwFlags, std::uintptr_t* phHash);
[[nodiscard]] inline std::expected<TFnCryptCreateHash, LoadError> ResolveCryptCreateHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptCreateHash>(s_cache, ModuleName, "CryptCreateHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptCreateHash(std::uintptr_t hProv, std::uint32_t algid, std::uintptr_t hKey, std::uint32_t dwFlags, std::uintptr_t* phHash) noexcept
{
    const auto fn = ResolveCryptCreateHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProv, algid, hKey, dwFlags, phHash);
}
/// @brief Dynamic wrapper for `CryptDecrypt` (ord=1199 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCryptDecrypt = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, std::uintptr_t hHash, std::int32_t final, std::uint32_t dwFlags, std::uint8_t* pbData, std::uint32_t* pdwDataLen);
[[nodiscard]] inline std::expected<TFnCryptDecrypt, LoadError> ResolveCryptDecrypt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptDecrypt>(s_cache, ModuleName, "CryptDecrypt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptDecrypt(std::uintptr_t hKey, std::uintptr_t hHash, std::int32_t final, std::uint32_t dwFlags, std::uint8_t* pbData, std::uint32_t* pdwDataLen) noexcept
{
    const auto fn = ResolveCryptDecrypt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, hHash, final, dwFlags, pbData, pdwDataLen);
}
/// @brief Dynamic wrapper for `CryptDeriveKey` (ord=1200 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCryptDeriveKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProv, std::uint32_t algid, std::uintptr_t hBaseData, std::uint32_t dwFlags, std::uintptr_t* phKey);
[[nodiscard]] inline std::expected<TFnCryptDeriveKey, LoadError> ResolveCryptDeriveKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptDeriveKey>(s_cache, ModuleName, "CryptDeriveKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptDeriveKey(std::uintptr_t hProv, std::uint32_t algid, std::uintptr_t hBaseData, std::uint32_t dwFlags, std::uintptr_t* phKey) noexcept
{
    const auto fn = ResolveCryptDeriveKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProv, algid, hBaseData, dwFlags, phKey);
}
/// @brief Dynamic wrapper for `CryptDestroyHash` (ord=1201 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCryptDestroyHash = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hHash);
[[nodiscard]] inline std::expected<TFnCryptDestroyHash, LoadError> ResolveCryptDestroyHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptDestroyHash>(s_cache, ModuleName, "CryptDestroyHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptDestroyHash(std::uintptr_t hHash) noexcept
{
    const auto fn = ResolveCryptDestroyHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash);
}
/// @brief Dynamic wrapper for `CryptDestroyKey` (ord=1202 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCryptDestroyKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey);
[[nodiscard]] inline std::expected<TFnCryptDestroyKey, LoadError> ResolveCryptDestroyKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptDestroyKey>(s_cache, ModuleName, "CryptDestroyKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptDestroyKey(std::uintptr_t hKey) noexcept
{
    const auto fn = ResolveCryptDestroyKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey);
}
/// @brief Dynamic wrapper for `CryptDuplicateHash` (ord=1203 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptDuplicateHash = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hHash, std::uint32_t* pdwReserved, std::uint32_t dwFlags, std::uintptr_t* phHash);
[[nodiscard]] inline std::expected<TFnCryptDuplicateHash, LoadError> ResolveCryptDuplicateHash() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptDuplicateHash>(s_cache, ModuleName, "CryptDuplicateHash");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptDuplicateHash(std::uintptr_t hHash, std::uint32_t* pdwReserved, std::uint32_t dwFlags, std::uintptr_t* phHash) noexcept
{
    const auto fn = ResolveCryptDuplicateHash();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash, pdwReserved, dwFlags, phHash);
}
/// @brief Dynamic wrapper for `CryptDuplicateKey` (ord=1204 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptDuplicateKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, std::uint32_t* pdwReserved, std::uint32_t dwFlags, std::uintptr_t* phKey);
[[nodiscard]] inline std::expected<TFnCryptDuplicateKey, LoadError> ResolveCryptDuplicateKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptDuplicateKey>(s_cache, ModuleName, "CryptDuplicateKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptDuplicateKey(std::uintptr_t hKey, std::uint32_t* pdwReserved, std::uint32_t dwFlags, std::uintptr_t* phKey) noexcept
{
    const auto fn = ResolveCryptDuplicateKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pdwReserved, dwFlags, phKey);
}
/// @brief Dynamic wrapper for `CryptEncrypt` (ord=1205 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCryptEncrypt = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, std::uintptr_t hHash, std::int32_t final, std::uint32_t dwFlags, std::uint8_t* pbData, std::uint32_t* pdwDataLen, std::uint32_t dwBufLen);
[[nodiscard]] inline std::expected<TFnCryptEncrypt, LoadError> ResolveCryptEncrypt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptEncrypt>(s_cache, ModuleName, "CryptEncrypt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptEncrypt(std::uintptr_t hKey, std::uintptr_t hHash, std::int32_t final, std::uint32_t dwFlags, std::uint8_t* pbData, std::uint32_t* pdwDataLen, std::uint32_t dwBufLen) noexcept
{
    const auto fn = ResolveCryptEncrypt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, hHash, final, dwFlags, pbData, pdwDataLen, dwBufLen);
}
/// @brief Dynamic wrapper for `CryptEnumProviderTypesA` (ord=1206 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCryptEnumProviderTypesA = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwIndex, std::uint32_t* pdwReserved, std::uint32_t dwFlags, std::uint32_t* pdwProvType, char* szTypeName, std::uint32_t* pcbTypeName);
[[nodiscard]] inline std::expected<TFnCryptEnumProviderTypesA, LoadError> ResolveCryptEnumProviderTypesA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptEnumProviderTypesA>(s_cache, ModuleName, "CryptEnumProviderTypesA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptEnumProviderTypesA(std::uint32_t dwIndex, std::uint32_t* pdwReserved, std::uint32_t dwFlags, std::uint32_t* pdwProvType, char* szTypeName, std::uint32_t* pcbTypeName) noexcept
{
    const auto fn = ResolveCryptEnumProviderTypesA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwIndex, pdwReserved, dwFlags, pdwProvType, szTypeName, pcbTypeName);
}
/// @brief Dynamic wrapper for `CryptEnumProviderTypesW` (ord=1207 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCryptEnumProviderTypesW = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwIndex, std::uint32_t* pdwReserved, std::uint32_t dwFlags, std::uint32_t* pdwProvType, wchar_t* szTypeName, std::uint32_t* pcbTypeName);
[[nodiscard]] inline std::expected<TFnCryptEnumProviderTypesW, LoadError> ResolveCryptEnumProviderTypesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptEnumProviderTypesW>(s_cache, ModuleName, "CryptEnumProviderTypesW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptEnumProviderTypesW(std::uint32_t dwIndex, std::uint32_t* pdwReserved, std::uint32_t dwFlags, std::uint32_t* pdwProvType, wchar_t* szTypeName, std::uint32_t* pcbTypeName) noexcept
{
    const auto fn = ResolveCryptEnumProviderTypesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwIndex, pdwReserved, dwFlags, pdwProvType, szTypeName, pcbTypeName);
}
/// @brief Dynamic wrapper for `CryptEnumProvidersA` (ord=1208 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCryptEnumProvidersA = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwIndex, std::uint32_t* pdwReserved, std::uint32_t dwFlags, std::uint32_t* pdwProvType, char* szProvName, std::uint32_t* pcbProvName);
[[nodiscard]] inline std::expected<TFnCryptEnumProvidersA, LoadError> ResolveCryptEnumProvidersA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptEnumProvidersA>(s_cache, ModuleName, "CryptEnumProvidersA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptEnumProvidersA(std::uint32_t dwIndex, std::uint32_t* pdwReserved, std::uint32_t dwFlags, std::uint32_t* pdwProvType, char* szProvName, std::uint32_t* pcbProvName) noexcept
{
    const auto fn = ResolveCryptEnumProvidersA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwIndex, pdwReserved, dwFlags, pdwProvType, szProvName, pcbProvName);
}
/// @brief Dynamic wrapper for `CryptEnumProvidersW` (ord=1209 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCryptEnumProvidersW = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwIndex, std::uint32_t* pdwReserved, std::uint32_t dwFlags, std::uint32_t* pdwProvType, wchar_t* szProvName, std::uint32_t* pcbProvName);
[[nodiscard]] inline std::expected<TFnCryptEnumProvidersW, LoadError> ResolveCryptEnumProvidersW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptEnumProvidersW>(s_cache, ModuleName, "CryptEnumProvidersW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptEnumProvidersW(std::uint32_t dwIndex, std::uint32_t* pdwReserved, std::uint32_t dwFlags, std::uint32_t* pdwProvType, wchar_t* szProvName, std::uint32_t* pcbProvName) noexcept
{
    const auto fn = ResolveCryptEnumProvidersW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwIndex, pdwReserved, dwFlags, pdwProvType, szProvName, pcbProvName);
}
/// @brief Dynamic wrapper for `CryptExportKey` (ord=1210 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCryptExportKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, std::uintptr_t hExpKey, std::uint32_t dwBlobType, std::uint32_t dwFlags, std::uint8_t* pbData, std::uint32_t* pdwDataLen);
[[nodiscard]] inline std::expected<TFnCryptExportKey, LoadError> ResolveCryptExportKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptExportKey>(s_cache, ModuleName, "CryptExportKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptExportKey(std::uintptr_t hKey, std::uintptr_t hExpKey, std::uint32_t dwBlobType, std::uint32_t dwFlags, std::uint8_t* pbData, std::uint32_t* pdwDataLen) noexcept
{
    const auto fn = ResolveCryptExportKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, hExpKey, dwBlobType, dwFlags, pbData, pdwDataLen);
}
/// @brief Dynamic wrapper for `CryptGenKey` (ord=1211 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptGenKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProv, std::uint32_t algid, std::uint32_t dwFlags, std::uintptr_t* phKey);
[[nodiscard]] inline std::expected<TFnCryptGenKey, LoadError> ResolveCryptGenKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGenKey>(s_cache, ModuleName, "CryptGenKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptGenKey(std::uintptr_t hProv, std::uint32_t algid, std::uint32_t dwFlags, std::uintptr_t* phKey) noexcept
{
    const auto fn = ResolveCryptGenKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProv, algid, dwFlags, phKey);
}
/// @brief Dynamic wrapper for `CryptGenRandom` (ord=1212 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCryptGenRandom = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProv, std::uint32_t dwLen, std::uint8_t* pbBuffer);
[[nodiscard]] inline std::expected<TFnCryptGenRandom, LoadError> ResolveCryptGenRandom() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGenRandom>(s_cache, ModuleName, "CryptGenRandom");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptGenRandom(std::uintptr_t hProv, std::uint32_t dwLen, std::uint8_t* pbBuffer) noexcept
{
    const auto fn = ResolveCryptGenRandom();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProv, dwLen, pbBuffer);
}
/// @brief Dynamic wrapper for `CryptGetDefaultProviderA` (ord=1213 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCryptGetDefaultProviderA = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwProvType, std::uint32_t* pdwReserved, std::uint32_t dwFlags, char* pszProvName, std::uint32_t* pcbProvName);
[[nodiscard]] inline std::expected<TFnCryptGetDefaultProviderA, LoadError> ResolveCryptGetDefaultProviderA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGetDefaultProviderA>(s_cache, ModuleName, "CryptGetDefaultProviderA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptGetDefaultProviderA(std::uint32_t dwProvType, std::uint32_t* pdwReserved, std::uint32_t dwFlags, char* pszProvName, std::uint32_t* pcbProvName) noexcept
{
    const auto fn = ResolveCryptGetDefaultProviderA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwProvType, pdwReserved, dwFlags, pszProvName, pcbProvName);
}
/// @brief Dynamic wrapper for `CryptGetDefaultProviderW` (ord=1214 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCryptGetDefaultProviderW = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwProvType, std::uint32_t* pdwReserved, std::uint32_t dwFlags, wchar_t* pszProvName, std::uint32_t* pcbProvName);
[[nodiscard]] inline std::expected<TFnCryptGetDefaultProviderW, LoadError> ResolveCryptGetDefaultProviderW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGetDefaultProviderW>(s_cache, ModuleName, "CryptGetDefaultProviderW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptGetDefaultProviderW(std::uint32_t dwProvType, std::uint32_t* pdwReserved, std::uint32_t dwFlags, wchar_t* pszProvName, std::uint32_t* pcbProvName) noexcept
{
    const auto fn = ResolveCryptGetDefaultProviderW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwProvType, pdwReserved, dwFlags, pszProvName, pcbProvName);
}
/// @brief Dynamic wrapper for `CryptGetHashParam` (ord=1215 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCryptGetHashParam = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hHash, std::uint32_t dwParam, std::uint8_t* pbData, std::uint32_t* pdwDataLen, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptGetHashParam, LoadError> ResolveCryptGetHashParam() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGetHashParam>(s_cache, ModuleName, "CryptGetHashParam");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptGetHashParam(std::uintptr_t hHash, std::uint32_t dwParam, std::uint8_t* pbData, std::uint32_t* pdwDataLen, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptGetHashParam();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash, dwParam, pbData, pdwDataLen, dwFlags);
}
/// @brief Dynamic wrapper for `CryptGetKeyParam` (ord=1216 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCryptGetKeyParam = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, std::uint32_t dwParam, std::uint8_t* pbData, std::uint32_t* pdwDataLen, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptGetKeyParam, LoadError> ResolveCryptGetKeyParam() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGetKeyParam>(s_cache, ModuleName, "CryptGetKeyParam");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptGetKeyParam(std::uintptr_t hKey, std::uint32_t dwParam, std::uint8_t* pbData, std::uint32_t* pdwDataLen, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptGetKeyParam();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, dwParam, pbData, pdwDataLen, dwFlags);
}
/// @brief Dynamic wrapper for `CryptGetProvParam` (ord=1217 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCryptGetProvParam = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProv, std::uint32_t dwParam, std::uint8_t* pbData, std::uint32_t* pdwDataLen, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptGetProvParam, LoadError> ResolveCryptGetProvParam() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGetProvParam>(s_cache, ModuleName, "CryptGetProvParam");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptGetProvParam(std::uintptr_t hProv, std::uint32_t dwParam, std::uint8_t* pbData, std::uint32_t* pdwDataLen, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptGetProvParam();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProv, dwParam, pbData, pdwDataLen, dwFlags);
}
/// @brief Dynamic wrapper for `CryptGetUserKey` (ord=1218 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCryptGetUserKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProv, std::uint32_t dwKeySpec, std::uintptr_t* phUserKey);
[[nodiscard]] inline std::expected<TFnCryptGetUserKey, LoadError> ResolveCryptGetUserKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptGetUserKey>(s_cache, ModuleName, "CryptGetUserKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptGetUserKey(std::uintptr_t hProv, std::uint32_t dwKeySpec, std::uintptr_t* phUserKey) noexcept
{
    const auto fn = ResolveCryptGetUserKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProv, dwKeySpec, phUserKey);
}
/// @brief Dynamic wrapper for `CryptHashData` (ord=1219 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptHashData = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hHash, const std::uint8_t* pbData, std::uint32_t dwDataLen, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptHashData, LoadError> ResolveCryptHashData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptHashData>(s_cache, ModuleName, "CryptHashData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptHashData(std::uintptr_t hHash, const std::uint8_t* pbData, std::uint32_t dwDataLen, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptHashData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash, pbData, dwDataLen, dwFlags);
}
/// @brief Dynamic wrapper for `CryptHashSessionKey` (ord=1220 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCryptHashSessionKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hHash, std::uintptr_t hKey, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptHashSessionKey, LoadError> ResolveCryptHashSessionKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptHashSessionKey>(s_cache, ModuleName, "CryptHashSessionKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptHashSessionKey(std::uintptr_t hHash, std::uintptr_t hKey, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptHashSessionKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash, hKey, dwFlags);
}
/// @brief Dynamic wrapper for `CryptImportKey` (ord=1221 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCryptImportKey = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProv, const std::uint8_t* pbData, std::uint32_t dwDataLen, std::uintptr_t hPubKey, std::uint32_t dwFlags, std::uintptr_t* phKey);
[[nodiscard]] inline std::expected<TFnCryptImportKey, LoadError> ResolveCryptImportKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptImportKey>(s_cache, ModuleName, "CryptImportKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptImportKey(std::uintptr_t hProv, const std::uint8_t* pbData, std::uint32_t dwDataLen, std::uintptr_t hPubKey, std::uint32_t dwFlags, std::uintptr_t* phKey) noexcept
{
    const auto fn = ResolveCryptImportKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProv, pbData, dwDataLen, hPubKey, dwFlags, phKey);
}
/// @brief Dynamic wrapper for `CryptReleaseContext` (ord=1222 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCryptReleaseContext = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProv, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptReleaseContext, LoadError> ResolveCryptReleaseContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptReleaseContext>(s_cache, ModuleName, "CryptReleaseContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptReleaseContext(std::uintptr_t hProv, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptReleaseContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProv, dwFlags);
}
/// @brief Dynamic wrapper for `CryptSetHashParam` (ord=1223 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptSetHashParam = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hHash, std::uint32_t dwParam, const std::uint8_t* pbData, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptSetHashParam, LoadError> ResolveCryptSetHashParam() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSetHashParam>(s_cache, ModuleName, "CryptSetHashParam");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSetHashParam(std::uintptr_t hHash, std::uint32_t dwParam, const std::uint8_t* pbData, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptSetHashParam();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash, dwParam, pbData, dwFlags);
}
/// @brief Dynamic wrapper for `CryptSetKeyParam` (ord=1224 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptSetKeyParam = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hKey, std::uint32_t dwParam, const std::uint8_t* pbData, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptSetKeyParam, LoadError> ResolveCryptSetKeyParam() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSetKeyParam>(s_cache, ModuleName, "CryptSetKeyParam");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSetKeyParam(std::uintptr_t hKey, std::uint32_t dwParam, const std::uint8_t* pbData, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptSetKeyParam();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, dwParam, pbData, dwFlags);
}
/// @brief Dynamic wrapper for `CryptSetProvParam` (ord=1225 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptSetProvParam = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hProv, std::uint32_t dwParam, const std::uint8_t* pbData, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptSetProvParam, LoadError> ResolveCryptSetProvParam() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSetProvParam>(s_cache, ModuleName, "CryptSetProvParam");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSetProvParam(std::uintptr_t hProv, std::uint32_t dwParam, const std::uint8_t* pbData, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptSetProvParam();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProv, dwParam, pbData, dwFlags);
}
/// @brief Dynamic wrapper for `CryptSetProviderA` (ord=1226 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCryptSetProviderA = std::int32_t(CBNT_WINAPI*)(const char* pszProvName, std::uint32_t dwProvType);
[[nodiscard]] inline std::expected<TFnCryptSetProviderA, LoadError> ResolveCryptSetProviderA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSetProviderA>(s_cache, ModuleName, "CryptSetProviderA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSetProviderA(const char* pszProvName, std::uint32_t dwProvType) noexcept
{
    const auto fn = ResolveCryptSetProviderA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszProvName, dwProvType);
}
/// @brief Dynamic wrapper for `CryptSetProviderExA` (ord=1227 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptSetProviderExA = std::int32_t(CBNT_WINAPI*)(const char* pszProvName, std::uint32_t dwProvType, std::uint32_t* pdwReserved, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptSetProviderExA, LoadError> ResolveCryptSetProviderExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSetProviderExA>(s_cache, ModuleName, "CryptSetProviderExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSetProviderExA(const char* pszProvName, std::uint32_t dwProvType, std::uint32_t* pdwReserved, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptSetProviderExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszProvName, dwProvType, pdwReserved, dwFlags);
}
/// @brief Dynamic wrapper for `CryptSetProviderExW` (ord=1228 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCryptSetProviderExW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszProvName, std::uint32_t dwProvType, std::uint32_t* pdwReserved, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptSetProviderExW, LoadError> ResolveCryptSetProviderExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSetProviderExW>(s_cache, ModuleName, "CryptSetProviderExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSetProviderExW(const wchar_t* pszProvName, std::uint32_t dwProvType, std::uint32_t* pdwReserved, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptSetProviderExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszProvName, dwProvType, pdwReserved, dwFlags);
}
/// @brief Dynamic wrapper for `CryptSetProviderW` (ord=1229 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCryptSetProviderW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszProvName, std::uint32_t dwProvType);
[[nodiscard]] inline std::expected<TFnCryptSetProviderW, LoadError> ResolveCryptSetProviderW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSetProviderW>(s_cache, ModuleName, "CryptSetProviderW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSetProviderW(const wchar_t* pszProvName, std::uint32_t dwProvType) noexcept
{
    const auto fn = ResolveCryptSetProviderW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszProvName, dwProvType);
}
/// @brief Dynamic wrapper for `CryptSignHashA` (ord=1230 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCryptSignHashA = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hHash, std::uint32_t dwKeySpec, const char* szDescription, std::uint32_t dwFlags, std::uint8_t* pbSignature, std::uint32_t* pdwSigLen);
[[nodiscard]] inline std::expected<TFnCryptSignHashA, LoadError> ResolveCryptSignHashA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSignHashA>(s_cache, ModuleName, "CryptSignHashA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSignHashA(std::uintptr_t hHash, std::uint32_t dwKeySpec, const char* szDescription, std::uint32_t dwFlags, std::uint8_t* pbSignature, std::uint32_t* pdwSigLen) noexcept
{
    const auto fn = ResolveCryptSignHashA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash, dwKeySpec, szDescription, dwFlags, pbSignature, pdwSigLen);
}
/// @brief Dynamic wrapper for `CryptSignHashW` (ord=1231 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCryptSignHashW = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hHash, std::uint32_t dwKeySpec, const wchar_t* szDescription, std::uint32_t dwFlags, std::uint8_t* pbSignature, std::uint32_t* pdwSigLen);
[[nodiscard]] inline std::expected<TFnCryptSignHashW, LoadError> ResolveCryptSignHashW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptSignHashW>(s_cache, ModuleName, "CryptSignHashW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptSignHashW(std::uintptr_t hHash, std::uint32_t dwKeySpec, const wchar_t* szDescription, std::uint32_t dwFlags, std::uint8_t* pbSignature, std::uint32_t* pdwSigLen) noexcept
{
    const auto fn = ResolveCryptSignHashW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash, dwKeySpec, szDescription, dwFlags, pbSignature, pdwSigLen);
}
/// @brief Dynamic wrapper for `CryptVerifySignatureA` (ord=1232 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCryptVerifySignatureA = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hHash, const std::uint8_t* pbSignature, std::uint32_t dwSigLen, std::uintptr_t hPubKey, const char* szDescription, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptVerifySignatureA, LoadError> ResolveCryptVerifySignatureA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptVerifySignatureA>(s_cache, ModuleName, "CryptVerifySignatureA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptVerifySignatureA(std::uintptr_t hHash, const std::uint8_t* pbSignature, std::uint32_t dwSigLen, std::uintptr_t hPubKey, const char* szDescription, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptVerifySignatureA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash, pbSignature, dwSigLen, hPubKey, szDescription, dwFlags);
}
/// @brief Dynamic wrapper for `CryptVerifySignatureW` (ord=1233 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCryptVerifySignatureW = std::int32_t(CBNT_WINAPI*)(std::uintptr_t hHash, const std::uint8_t* pbSignature, std::uint32_t dwSigLen, std::uintptr_t hPubKey, const wchar_t* szDescription, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnCryptVerifySignatureW, LoadError> ResolveCryptVerifySignatureW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCryptVerifySignatureW>(s_cache, ModuleName, "CryptVerifySignatureW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCryptVerifySignatureW(std::uintptr_t hHash, const std::uint8_t* pbSignature, std::uint32_t dwSigLen, std::uintptr_t hPubKey, const wchar_t* szDescription, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveCryptVerifySignatureW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hHash, pbSignature, dwSigLen, hPubKey, szDescription, dwFlags);
}
/// @brief Dynamic wrapper for `CveEventWrite` (ord=1234 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=KERNELBASE.CveEventWrite).
using TFnCveEventWrite = std::int32_t(CBNT_WINAPI*)(const wchar_t* cveId, const wchar_t* additionalDetails);
[[nodiscard]] inline std::expected<TFnCveEventWrite, LoadError> ResolveCveEventWrite() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCveEventWrite>(s_cache, ModuleName, "CveEventWrite");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCveEventWrite(const wchar_t* cveId, const wchar_t* additionalDetails) noexcept
{
    const auto fn = ResolveCveEventWrite();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cveId, additionalDetails);
}
/// @brief Dynamic wrapper for `DecryptFileA` (ord=1235 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDecryptFileA = std::int32_t(CBNT_WINAPI*)(const char* fileName, std::uint32_t dwReserved);
[[nodiscard]] inline std::expected<TFnDecryptFileA, LoadError> ResolveDecryptFileA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDecryptFileA>(s_cache, ModuleName, "DecryptFileA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDecryptFileA(const char* fileName, std::uint32_t dwReserved) noexcept
{
    const auto fn = ResolveDecryptFileA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, dwReserved);
}
/// @brief Dynamic wrapper for `DecryptFileW` (ord=1236 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDecryptFileW = std::int32_t(CBNT_WINAPI*)(const wchar_t* fileName, std::uint32_t dwReserved);
[[nodiscard]] inline std::expected<TFnDecryptFileW, LoadError> ResolveDecryptFileW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDecryptFileW>(s_cache, ModuleName, "DecryptFileW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDecryptFileW(const wchar_t* fileName, std::uint32_t dwReserved) noexcept
{
    const auto fn = ResolveDecryptFileW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, dwReserved);
}
/// @brief Dynamic wrapper for `DeleteAce` (ord=1237 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDeleteAce = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, std::uint32_t dwAceIndex);
[[nodiscard]] inline std::expected<TFnDeleteAce, LoadError> ResolveDeleteAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDeleteAce>(s_cache, ModuleName, "DeleteAce");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDeleteAce(ACL* pAcl, std::uint32_t dwAceIndex) noexcept
{
    const auto fn = ResolveDeleteAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, dwAceIndex);
}
/// @brief Dynamic wrapper for `DeleteService` (ord=1238 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `DeregisterEventSource` (ord=1239 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDeregisterEventSource = std::int32_t(CBNT_WINAPI*)(HANDLE hEventLog);
[[nodiscard]] inline std::expected<TFnDeregisterEventSource, LoadError> ResolveDeregisterEventSource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDeregisterEventSource>(s_cache, ModuleName, "DeregisterEventSource");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDeregisterEventSource(HANDLE hEventLog) noexcept
{
    const auto fn = ResolveDeregisterEventSource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEventLog);
}
/// @brief Dynamic wrapper for `DestroyPrivateObjectSecurity` (ord=1240 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDestroyPrivateObjectSecurity = std::int32_t(CBNT_WINAPI*)(void** objectDescriptor);
[[nodiscard]] inline std::expected<TFnDestroyPrivateObjectSecurity, LoadError> ResolveDestroyPrivateObjectSecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDestroyPrivateObjectSecurity>(s_cache, ModuleName, "DestroyPrivateObjectSecurity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDestroyPrivateObjectSecurity(void** objectDescriptor) noexcept
{
    const auto fn = ResolveDestroyPrivateObjectSecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectDescriptor);
}
/// @brief Dynamic wrapper for `DuplicateEncryptionInfoFile` (ord=1241 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnDuplicateEncryptionInfoFile = std::uint32_t(CBNT_WINAPI*)(const wchar_t* srcFileName, const wchar_t* dstFileName, std::uint32_t dwCreationDistribution, std::uint32_t dwAttributes, const SECURITY_ATTRIBUTES* securityAttributes);
[[nodiscard]] inline std::expected<TFnDuplicateEncryptionInfoFile, LoadError> ResolveDuplicateEncryptionInfoFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDuplicateEncryptionInfoFile>(s_cache, ModuleName, "DuplicateEncryptionInfoFile");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDuplicateEncryptionInfoFile(const wchar_t* srcFileName, const wchar_t* dstFileName, std::uint32_t dwCreationDistribution, std::uint32_t dwAttributes, const SECURITY_ATTRIBUTES* securityAttributes) noexcept
{
    const auto fn = ResolveDuplicateEncryptionInfoFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(srcFileName, dstFileName, dwCreationDistribution, dwAttributes, securityAttributes);
}
/// @brief Dynamic wrapper for `DuplicateToken` (ord=1242 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnDuplicateToken = std::int32_t(CBNT_WINAPI*)(HANDLE existingTokenHandle, std::uint32_t impersonationLevel, HANDLE* duplicateTokenHandle);
[[nodiscard]] inline std::expected<TFnDuplicateToken, LoadError> ResolveDuplicateToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDuplicateToken>(s_cache, ModuleName, "DuplicateToken");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDuplicateToken(HANDLE existingTokenHandle, std::uint32_t impersonationLevel, HANDLE* duplicateTokenHandle) noexcept
{
    const auto fn = ResolveDuplicateToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(existingTokenHandle, impersonationLevel, duplicateTokenHandle);
}
/// @brief Dynamic wrapper for `DuplicateTokenEx` (ord=1243 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnDuplicateTokenEx = std::int32_t(CBNT_WINAPI*)(HANDLE hExistingToken, std::uint32_t dwDesiredAccess, SECURITY_ATTRIBUTES* tokenAttributes, std::uint32_t impersonationLevel, std::uint32_t tokenType, HANDLE* phNewToken);
[[nodiscard]] inline std::expected<TFnDuplicateTokenEx, LoadError> ResolveDuplicateTokenEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDuplicateTokenEx>(s_cache, ModuleName, "DuplicateTokenEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDuplicateTokenEx(HANDLE hExistingToken, std::uint32_t dwDesiredAccess, SECURITY_ATTRIBUTES* tokenAttributes, std::uint32_t impersonationLevel, std::uint32_t tokenType, HANDLE* phNewToken) noexcept
{
    const auto fn = ResolveDuplicateTokenEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hExistingToken, dwDesiredAccess, tokenAttributes, impersonationLevel, tokenType, phNewToken);
}
/// @brief Dynamic wrapper for `EnableTrace` (ord=1244 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnEnableTrace = std::uint32_t(CBNT_WINAPI*)(std::uint32_t enable, std::uint32_t enableFlag, std::uint32_t enableLevel, const GUID* controlGuid, std::uint64_t traceId);
[[nodiscard]] inline std::expected<TFnEnableTrace, LoadError> ResolveEnableTrace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnableTrace>(s_cache, ModuleName, "EnableTrace");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEnableTrace(std::uint32_t enable, std::uint32_t enableFlag, std::uint32_t enableLevel, const GUID* controlGuid, std::uint64_t traceId) noexcept
{
    const auto fn = ResolveEnableTrace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enable, enableFlag, enableLevel, controlGuid, traceId);
}
/// @brief Dynamic wrapper for `EnableTraceEx` (ord=1245 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=48B).
using TFnEnableTraceEx = std::uint32_t(CBNT_WINAPI*)(const GUID* providerId, const GUID* sourceId, std::uint64_t traceId, std::uint32_t isEnabled, std::uint8_t level, std::uint64_t matchAnyKeyword, std::uint64_t matchAllKeyword, std::uint32_t enableProperty, void* enableFilterDesc);
[[nodiscard]] inline std::expected<TFnEnableTraceEx, LoadError> ResolveEnableTraceEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnableTraceEx>(s_cache, ModuleName, "EnableTraceEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEnableTraceEx(const GUID* providerId, const GUID* sourceId, std::uint64_t traceId, std::uint32_t isEnabled, std::uint8_t level, std::uint64_t matchAnyKeyword, std::uint64_t matchAllKeyword, std::uint32_t enableProperty, void* enableFilterDesc) noexcept
{
    const auto fn = ResolveEnableTraceEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, sourceId, traceId, isEnabled, level, matchAnyKeyword, matchAllKeyword, enableProperty, enableFilterDesc);
}
/// @brief Dynamic wrapper for `EnableTraceEx2` (ord=1246 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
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
/// @brief Dynamic wrapper for `EncryptFileA` (ord=1247 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnEncryptFileA = std::int32_t(CBNT_WINAPI*)(const char* fileName);
[[nodiscard]] inline std::expected<TFnEncryptFileA, LoadError> ResolveEncryptFileA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEncryptFileA>(s_cache, ModuleName, "EncryptFileA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEncryptFileA(const char* fileName) noexcept
{
    const auto fn = ResolveEncryptFileA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName);
}
/// @brief Dynamic wrapper for `EncryptFileW` (ord=1248 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnEncryptFileW = std::int32_t(CBNT_WINAPI*)(const wchar_t* fileName);
[[nodiscard]] inline std::expected<TFnEncryptFileW, LoadError> ResolveEncryptFileW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEncryptFileW>(s_cache, ModuleName, "EncryptFileW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEncryptFileW(const wchar_t* fileName) noexcept
{
    const auto fn = ResolveEncryptFileW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName);
}
/// @brief Dynamic wrapper for `EncryptedFileKeyInfo` (ord=1249 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnEncryptedFileKeyInfo = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnEncryptedFileKeyInfo, LoadError> ResolveEncryptedFileKeyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEncryptedFileKeyInfo>(s_cache, ModuleName, "EncryptedFileKeyInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEncryptedFileKeyInfo(std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveEncryptedFileKeyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, contextValue2);
}
/// @brief Dynamic wrapper for `EncryptionDisable` (ord=1250 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnEncryptionDisable = std::int32_t(CBNT_WINAPI*)(const wchar_t* dirPath, std::int32_t disable);
[[nodiscard]] inline std::expected<TFnEncryptionDisable, LoadError> ResolveEncryptionDisable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEncryptionDisable>(s_cache, ModuleName, "EncryptionDisable");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEncryptionDisable(const wchar_t* dirPath, std::int32_t disable) noexcept
{
    const auto fn = ResolveEncryptionDisable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dirPath, disable);
}
/// @brief Dynamic wrapper for `EnumDependentServicesA` (ord=1251 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnEnumDependentServicesA = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hService, std::uint32_t dwServiceState, ENUM_SERVICE_STATUSA* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, std::uint32_t* servicesReturned);
[[nodiscard]] inline std::expected<TFnEnumDependentServicesA, LoadError> ResolveEnumDependentServicesA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumDependentServicesA>(s_cache, ModuleName, "EnumDependentServicesA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnumDependentServicesA(SC_HANDLE hService, std::uint32_t dwServiceState, ENUM_SERVICE_STATUSA* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, std::uint32_t* servicesReturned) noexcept
{
    const auto fn = ResolveEnumDependentServicesA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hService, dwServiceState, services, cbBufSize, pcbBytesNeeded, servicesReturned);
}
/// @brief Dynamic wrapper for `EnumDependentServicesW` (ord=1252 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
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
/// @brief Dynamic wrapper for `EnumDynamicTimeZoneInformation` (ord=1253 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnEnumDynamicTimeZoneInformation = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dwIndex, void* timeZoneInformation);
[[nodiscard]] inline std::expected<TFnEnumDynamicTimeZoneInformation, LoadError> ResolveEnumDynamicTimeZoneInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumDynamicTimeZoneInformation>(s_cache, ModuleName, "EnumDynamicTimeZoneInformation");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEnumDynamicTimeZoneInformation(std::uint32_t dwIndex, void* timeZoneInformation) noexcept
{
    const auto fn = ResolveEnumDynamicTimeZoneInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwIndex, timeZoneInformation);
}
/// @brief Dynamic wrapper for `EnumServiceGroupW` (ord=1254 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnEnumServiceGroupW = std::int32_t(CBNT_WINAPI*)(void* hSCManager, std::uint32_t dwErrCode, std::uint32_t dwServiceState, void* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, void* servicesReturned, std::uint32_t* resumeHandle, const char* text);
[[nodiscard]] inline std::expected<TFnEnumServiceGroupW, LoadError> ResolveEnumServiceGroupW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumServiceGroupW>(s_cache, ModuleName, "EnumServiceGroupW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnumServiceGroupW(void* hSCManager, std::uint32_t dwErrCode, std::uint32_t dwServiceState, void* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, void* servicesReturned, std::uint32_t* resumeHandle, const char* text) noexcept
{
    const auto fn = ResolveEnumServiceGroupW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager, dwErrCode, dwServiceState, services, cbBufSize, pcbBytesNeeded, servicesReturned, resumeHandle, text);
}
/// @brief Dynamic wrapper for `EnumServicesStatusA` (ord=1255 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnEnumServicesStatusA = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hSCManager, std::uint32_t dwServiceType, std::uint32_t dwServiceState, void* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, std::uint32_t* servicesReturned, std::uint32_t* resumeHandle);
[[nodiscard]] inline std::expected<TFnEnumServicesStatusA, LoadError> ResolveEnumServicesStatusA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumServicesStatusA>(s_cache, ModuleName, "EnumServicesStatusA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnumServicesStatusA(SC_HANDLE hSCManager, std::uint32_t dwServiceType, std::uint32_t dwServiceState, void* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, std::uint32_t* servicesReturned, std::uint32_t* resumeHandle) noexcept
{
    const auto fn = ResolveEnumServicesStatusA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager, dwServiceType, dwServiceState, services, cbBufSize, pcbBytesNeeded, servicesReturned, resumeHandle);
}
/// @brief Dynamic wrapper for `EnumServicesStatusExA` (ord=1256 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnEnumServicesStatusExA = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hSCManager, std::uint32_t infoLevel, std::uint32_t dwServiceType, std::uint32_t dwServiceState, std::uint8_t* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, std::uint32_t* servicesReturned, std::uint32_t* resumeHandle, const char* pszGroupName);
[[nodiscard]] inline std::expected<TFnEnumServicesStatusExA, LoadError> ResolveEnumServicesStatusExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumServicesStatusExA>(s_cache, ModuleName, "EnumServicesStatusExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnumServicesStatusExA(SC_HANDLE hSCManager, std::uint32_t infoLevel, std::uint32_t dwServiceType, std::uint32_t dwServiceState, std::uint8_t* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, std::uint32_t* servicesReturned, std::uint32_t* resumeHandle, const char* pszGroupName) noexcept
{
    const auto fn = ResolveEnumServicesStatusExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager, infoLevel, dwServiceType, dwServiceState, services, cbBufSize, pcbBytesNeeded, servicesReturned, resumeHandle, pszGroupName);
}
/// @brief Dynamic wrapper for `EnumServicesStatusExW` (ord=1257 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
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
/// @brief Dynamic wrapper for `EnumServicesStatusW` (ord=1258 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnEnumServicesStatusW = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hSCManager, std::uint32_t dwServiceType, std::uint32_t dwServiceState, ENUM_SERVICE_STATUSW* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, std::uint32_t* servicesReturned, std::uint32_t* resumeHandle);
[[nodiscard]] inline std::expected<TFnEnumServicesStatusW, LoadError> ResolveEnumServicesStatusW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumServicesStatusW>(s_cache, ModuleName, "EnumServicesStatusW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnumServicesStatusW(SC_HANDLE hSCManager, std::uint32_t dwServiceType, std::uint32_t dwServiceState, ENUM_SERVICE_STATUSW* services, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded, std::uint32_t* servicesReturned, std::uint32_t* resumeHandle) noexcept
{
    const auto fn = ResolveEnumServicesStatusW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager, dwServiceType, dwServiceState, services, cbBufSize, pcbBytesNeeded, servicesReturned, resumeHandle);
}
/// @brief Dynamic wrapper for `EnumerateTraceGuids` (ord=1259 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnEnumerateTraceGuids = std::uint32_t(CBNT_WINAPI*)(void* guidPropertiesArray, std::uint32_t propertyArrayCount, std::uint32_t* guidCount);
[[nodiscard]] inline std::expected<TFnEnumerateTraceGuids, LoadError> ResolveEnumerateTraceGuids() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumerateTraceGuids>(s_cache, ModuleName, "EnumerateTraceGuids");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEnumerateTraceGuids(void* guidPropertiesArray, std::uint32_t propertyArrayCount, std::uint32_t* guidCount) noexcept
{
    const auto fn = ResolveEnumerateTraceGuids();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(guidPropertiesArray, propertyArrayCount, guidCount);
}
/// @brief Dynamic wrapper for `EnumerateTraceGuidsEx` (ord=1260 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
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
/// @brief Dynamic wrapper for `EqualDomainSid` (ord=1261 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnEqualDomainSid = std::int32_t(CBNT_WINAPI*)(void* pSid1, void* pSid2, std::int32_t* pfEqual);
[[nodiscard]] inline std::expected<TFnEqualDomainSid, LoadError> ResolveEqualDomainSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEqualDomainSid>(s_cache, ModuleName, "EqualDomainSid");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEqualDomainSid(void* pSid1, void* pSid2, std::int32_t* pfEqual) noexcept
{
    const auto fn = ResolveEqualDomainSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSid1, pSid2, pfEqual);
}
/// @brief Dynamic wrapper for `EqualPrefixSid` (ord=1262 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnEqualPrefixSid = std::int32_t(CBNT_WINAPI*)(void* pSid1, void* pSid2);
[[nodiscard]] inline std::expected<TFnEqualPrefixSid, LoadError> ResolveEqualPrefixSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEqualPrefixSid>(s_cache, ModuleName, "EqualPrefixSid");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEqualPrefixSid(void* pSid1, void* pSid2) noexcept
{
    const auto fn = ResolveEqualPrefixSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSid1, pSid2);
}
/// @brief Dynamic wrapper for `EqualSid` (ord=1263 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnEqualSid = std::int32_t(CBNT_WINAPI*)(void* pSid1, void* pSid2);
[[nodiscard]] inline std::expected<TFnEqualSid, LoadError> ResolveEqualSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEqualSid>(s_cache, ModuleName, "EqualSid");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEqualSid(void* pSid1, void* pSid2) noexcept
{
    const auto fn = ResolveEqualSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSid1, pSid2);
}
/// @brief Dynamic wrapper for `EventAccessControl` (ord=1264 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `EventAccessQuery` (ord=1265 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `EventAccessRemove` (ord=1266 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `EventActivityIdControl` (ord=1267 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=8B | fwd=ntdll.EtwEventActivityIdControl).
using TFnEventActivityIdControl = std::int32_t(CBNT_WINAPI*)(std::uint32_t controlCode, GUID* guid);
[[nodiscard]] inline std::expected<TFnEventActivityIdControl, LoadError> ResolveEventActivityIdControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEventActivityIdControl>(s_cache, ModuleName, "EventActivityIdControl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEventActivityIdControl(std::uint32_t controlCode, GUID* guid) noexcept
{
    const auto fn = ResolveEventActivityIdControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(controlCode, guid);
}
/// @brief Dynamic wrapper for `EventEnabled` (ord=1268 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=12B | fwd=ntdll.EtwEventEnabled).
using TFnEventEnabled = std::uint8_t(CBNT_WINAPI*)(std::uint64_t unsignedlonglong, const void* eventDescriptor);
[[nodiscard]] inline std::expected<TFnEventEnabled, LoadError> ResolveEventEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEventEnabled>(s_cache, ModuleName, "EventEnabled");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeEventEnabled(std::uint64_t unsignedlonglong, const void* eventDescriptor) noexcept
{
    const auto fn = ResolveEventEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unsignedlonglong, eventDescriptor);
}
/// @brief Dynamic wrapper for `EventProviderEnabled` (ord=1269 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=20B | fwd=ntdll.EtwEventProviderEnabled).
using TFnEventProviderEnabled = std::uint8_t(CBNT_WINAPI*)(std::uint64_t regHandle, std::uint8_t level, std::uint64_t keyword);
[[nodiscard]] inline std::expected<TFnEventProviderEnabled, LoadError> ResolveEventProviderEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEventProviderEnabled>(s_cache, ModuleName, "EventProviderEnabled");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeEventProviderEnabled(std::uint64_t regHandle, std::uint8_t level, std::uint64_t keyword) noexcept
{
    const auto fn = ResolveEventProviderEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, level, keyword);
}
/// @brief Dynamic wrapper for `EventRegister` (ord=1270 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=16B | fwd=ntdll.EtwEventRegister).
using TFnEventRegister = std::int32_t(CBNT_WINAPI*)(const GUID* providerId, void* enableCallback, void* callbackContext, void* outputPointer);
[[nodiscard]] inline std::expected<TFnEventRegister, LoadError> ResolveEventRegister() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEventRegister>(s_cache, ModuleName, "EventRegister");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEventRegister(const GUID* providerId, void* enableCallback, void* callbackContext, void* outputPointer) noexcept
{
    const auto fn = ResolveEventRegister();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, enableCallback, callbackContext, outputPointer);
}
/// @brief Dynamic wrapper for `EventSetInformation` (ord=1271 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=20B | fwd=ntdll.EtwEventSetInformation).
using TFnEventSetInformation = std::uint32_t(CBNT_WINAPI*)(std::uint64_t regHandle, std::uint32_t informationClass, void* eventInformation, std::uint32_t informationLength);
[[nodiscard]] inline std::expected<TFnEventSetInformation, LoadError> ResolveEventSetInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEventSetInformation>(s_cache, ModuleName, "EventSetInformation");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEventSetInformation(std::uint64_t regHandle, std::uint32_t informationClass, void* eventInformation, std::uint32_t informationLength) noexcept
{
    const auto fn = ResolveEventSetInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, informationClass, eventInformation, informationLength);
}
/// @brief Dynamic wrapper for `EventUnregister` (ord=1272 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=8B | fwd=ntdll.EtwEventUnregister).
using TFnEventUnregister = std::uint32_t(CBNT_WINAPI*)(std::uint64_t regHandle);
[[nodiscard]] inline std::expected<TFnEventUnregister, LoadError> ResolveEventUnregister() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEventUnregister>(s_cache, ModuleName, "EventUnregister");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEventUnregister(std::uint64_t regHandle) noexcept
{
    const auto fn = ResolveEventUnregister();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle);
}
/// @brief Dynamic wrapper for `EventWrite` (ord=1273 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=20B | fwd=ntdll.EtwEventWrite).
using TFnEventWrite = std::uint32_t(CBNT_WINAPI*)(std::uint64_t regHandle, const void* eventDescriptor, std::uint32_t userDataCount, void* userData);
[[nodiscard]] inline std::expected<TFnEventWrite, LoadError> ResolveEventWrite() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEventWrite>(s_cache, ModuleName, "EventWrite");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEventWrite(std::uint64_t regHandle, const void* eventDescriptor, std::uint32_t userDataCount, void* userData) noexcept
{
    const auto fn = ResolveEventWrite();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, eventDescriptor, userDataCount, userData);
}
/// @brief Dynamic wrapper for `EventWriteEndScenario` (ord=1274 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=20B | fwd=ntdll.EtwEventWriteEndScenario).
using TFnEventWriteEndScenario = std::uint32_t(CBNT_WINAPI*)(std::uint64_t regHandle, const void* eventDescriptor, std::uint32_t userDataCount, void* userData);
[[nodiscard]] inline std::expected<TFnEventWriteEndScenario, LoadError> ResolveEventWriteEndScenario() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEventWriteEndScenario>(s_cache, ModuleName, "EventWriteEndScenario");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEventWriteEndScenario(std::uint64_t regHandle, const void* eventDescriptor, std::uint32_t userDataCount, void* userData) noexcept
{
    const auto fn = ResolveEventWriteEndScenario();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, eventDescriptor, userDataCount, userData);
}
/// @brief Dynamic wrapper for `EventWriteEx` (ord=1275 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=40B | fwd=ntdll.EtwEventWriteEx).
using TFnEventWriteEx = std::uint32_t(CBNT_WINAPI*)(std::uint64_t regHandle, const void* eventDescriptor, std::uint64_t filter, std::uint32_t flags, const GUID* activityId, const GUID* relatedActivityId, std::uint32_t userDataCount, void* userData);
[[nodiscard]] inline std::expected<TFnEventWriteEx, LoadError> ResolveEventWriteEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEventWriteEx>(s_cache, ModuleName, "EventWriteEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEventWriteEx(std::uint64_t regHandle, const void* eventDescriptor, std::uint64_t filter, std::uint32_t flags, const GUID* activityId, const GUID* relatedActivityId, std::uint32_t userDataCount, void* userData) noexcept
{
    const auto fn = ResolveEventWriteEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, eventDescriptor, filter, flags, activityId, relatedActivityId, userDataCount, userData);
}
/// @brief Dynamic wrapper for `EventWriteStartScenario` (ord=1276 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=20B | fwd=ntdll.EtwEventWriteStartScenario).
using TFnEventWriteStartScenario = std::uint32_t(CBNT_WINAPI*)(std::uint64_t regHandle, const void* eventDescriptor, std::uint32_t userDataCount, void* userData);
[[nodiscard]] inline std::expected<TFnEventWriteStartScenario, LoadError> ResolveEventWriteStartScenario() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEventWriteStartScenario>(s_cache, ModuleName, "EventWriteStartScenario");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEventWriteStartScenario(std::uint64_t regHandle, const void* eventDescriptor, std::uint32_t userDataCount, void* userData) noexcept
{
    const auto fn = ResolveEventWriteStartScenario();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, eventDescriptor, userDataCount, userData);
}
/// @brief Dynamic wrapper for `EventWriteString` (ord=1277 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=24B | fwd=ntdll.EtwEventWriteString).
using TFnEventWriteString = std::uint32_t(CBNT_WINAPI*)(std::uint64_t regHandle, std::uint8_t level, std::uint64_t keyword, const wchar_t* string);
[[nodiscard]] inline std::expected<TFnEventWriteString, LoadError> ResolveEventWriteString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEventWriteString>(s_cache, ModuleName, "EventWriteString");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEventWriteString(std::uint64_t regHandle, std::uint8_t level, std::uint64_t keyword, const wchar_t* string) noexcept
{
    const auto fn = ResolveEventWriteString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, level, keyword, string);
}
/// @brief Dynamic wrapper for `EventWriteTransfer` (ord=1278 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=28B | fwd=ntdll.EtwEventWriteTransfer).
using TFnEventWriteTransfer = std::uint32_t(CBNT_WINAPI*)(std::uint64_t regHandle, const void* eventDescriptor, const GUID* activityId, const GUID* relatedActivityId, std::uint32_t userDataCount, void* userData);
[[nodiscard]] inline std::expected<TFnEventWriteTransfer, LoadError> ResolveEventWriteTransfer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEventWriteTransfer>(s_cache, ModuleName, "EventWriteTransfer");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeEventWriteTransfer(std::uint64_t regHandle, const void* eventDescriptor, const GUID* activityId, const GUID* relatedActivityId, std::uint32_t userDataCount, void* userData) noexcept
{
    const auto fn = ResolveEventWriteTransfer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, eventDescriptor, activityId, relatedActivityId, userDataCount, userData);
}
/// @brief Dynamic wrapper for `FileEncryptionStatusA` (ord=1279 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnFileEncryptionStatusA = std::int32_t(CBNT_WINAPI*)(const char* fileName, std::uint32_t* status);
[[nodiscard]] inline std::expected<TFnFileEncryptionStatusA, LoadError> ResolveFileEncryptionStatusA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFileEncryptionStatusA>(s_cache, ModuleName, "FileEncryptionStatusA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeFileEncryptionStatusA(const char* fileName, std::uint32_t* status) noexcept
{
    const auto fn = ResolveFileEncryptionStatusA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, status);
}
/// @brief Dynamic wrapper for `FileEncryptionStatusW` (ord=1280 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnFileEncryptionStatusW = std::int32_t(CBNT_WINAPI*)(const wchar_t* fileName, std::uint32_t* status);
[[nodiscard]] inline std::expected<TFnFileEncryptionStatusW, LoadError> ResolveFileEncryptionStatusW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFileEncryptionStatusW>(s_cache, ModuleName, "FileEncryptionStatusW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeFileEncryptionStatusW(const wchar_t* fileName, std::uint32_t* status) noexcept
{
    const auto fn = ResolveFileEncryptionStatusW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, status);
}
/// @brief Dynamic wrapper for `FindFirstFreeAce` (ord=1281 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnFindFirstFreeAce = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, void** pAce);
[[nodiscard]] inline std::expected<TFnFindFirstFreeAce, LoadError> ResolveFindFirstFreeAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFindFirstFreeAce>(s_cache, ModuleName, "FindFirstFreeAce");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeFindFirstFreeAce(ACL* pAcl, void** pAce) noexcept
{
    const auto fn = ResolveFindFirstFreeAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, pAce);
}
/// @brief Dynamic wrapper for `FlushEfsCache` (ord=1282 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnFlushEfsCache = std::uint32_t(CBNT_WINAPI*)(wchar_t* p_pszDest);
[[nodiscard]] inline std::expected<TFnFlushEfsCache, LoadError> ResolveFlushEfsCache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFlushEfsCache>(s_cache, ModuleName, "FlushEfsCache");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeFlushEfsCache(wchar_t* p_pszDest) noexcept
{
    const auto fn = ResolveFlushEfsCache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(p_pszDest);
}
/// @brief Dynamic wrapper for `FlushTraceA` (ord=1283 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnFlushTraceA = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceId, const char* instanceName, void* properties);
[[nodiscard]] inline std::expected<TFnFlushTraceA, LoadError> ResolveFlushTraceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFlushTraceA>(s_cache, ModuleName, "FlushTraceA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeFlushTraceA(std::uint64_t traceId, const char* instanceName, void* properties) noexcept
{
    const auto fn = ResolveFlushTraceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, instanceName, properties);
}
/// @brief Dynamic wrapper for `FlushTraceW` (ord=1284 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnFlushTraceW = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceId, const wchar_t* instanceName, void* properties);
[[nodiscard]] inline std::expected<TFnFlushTraceW, LoadError> ResolveFlushTraceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFlushTraceW>(s_cache, ModuleName, "FlushTraceW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeFlushTraceW(std::uint64_t traceId, const wchar_t* instanceName, void* properties) noexcept
{
    const auto fn = ResolveFlushTraceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, instanceName, properties);
}
/// @brief Dynamic wrapper for `FreeEncryptedFileKeyInfo` (ord=1285 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnFreeEncryptedFileKeyInfo = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnFreeEncryptedFileKeyInfo, LoadError> ResolveFreeEncryptedFileKeyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFreeEncryptedFileKeyInfo>(s_cache, ModuleName, "FreeEncryptedFileKeyInfo");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeFreeEncryptedFileKeyInfo(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveFreeEncryptedFileKeyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `FreeEncryptedFileMetadata` (ord=1286 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnFreeEncryptedFileMetadata = void(CBNT_WINAPI*)(std::uint8_t* pbMetadata);
[[nodiscard]] inline std::expected<TFnFreeEncryptedFileMetadata, LoadError> ResolveFreeEncryptedFileMetadata() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFreeEncryptedFileMetadata>(s_cache, ModuleName, "FreeEncryptedFileMetadata");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeFreeEncryptedFileMetadata(std::uint8_t* pbMetadata) noexcept
{
    const auto fn = ResolveFreeEncryptedFileMetadata();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pbMetadata);
    return {};
}
/// @brief Dynamic wrapper for `FreeEncryptionCertificateHashList` (ord=1287 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnFreeEncryptionCertificateHashList = void(CBNT_WINAPI*)(void* pUsers);
[[nodiscard]] inline std::expected<TFnFreeEncryptionCertificateHashList, LoadError> ResolveFreeEncryptionCertificateHashList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFreeEncryptionCertificateHashList>(s_cache, ModuleName, "FreeEncryptionCertificateHashList");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeFreeEncryptionCertificateHashList(void* pUsers) noexcept
{
    const auto fn = ResolveFreeEncryptionCertificateHashList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pUsers);
    return {};
}
/// @brief Dynamic wrapper for `FreeInheritedFromArray` (ord=1288 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnFreeInheritedFromArray = std::uint32_t(CBNT_WINAPI*)(void* pInheritArray, std::uint16_t aceCnt, void* pfnArray);
[[nodiscard]] inline std::expected<TFnFreeInheritedFromArray, LoadError> ResolveFreeInheritedFromArray() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFreeInheritedFromArray>(s_cache, ModuleName, "FreeInheritedFromArray");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeFreeInheritedFromArray(void* pInheritArray, std::uint16_t aceCnt, void* pfnArray) noexcept
{
    const auto fn = ResolveFreeInheritedFromArray();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pInheritArray, aceCnt, pfnArray);
}
/// @brief Dynamic wrapper for `FreeSid` (ord=1289 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnFreeSid = void*(CBNT_WINAPI*)(void* pSid);
[[nodiscard]] inline std::expected<TFnFreeSid, LoadError> ResolveFreeSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFreeSid>(s_cache, ModuleName, "FreeSid");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeFreeSid(void* pSid) noexcept
{
    const auto fn = ResolveFreeSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSid);
}
/// @brief Dynamic wrapper for `GetAccessPermissionsForObjectA` (ord=1290 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnGetAccessPermissionsForObjectA = std::uint32_t(CBNT_WINAPI*)(char* multiByteString, std::uint32_t flags, char* buffer, char* buffer2, std::uint32_t* outValue, std::uint64_t* outQword, std::uintptr_t contextValue, std::uint64_t* outQword2, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnGetAccessPermissionsForObjectA, LoadError> ResolveGetAccessPermissionsForObjectA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetAccessPermissionsForObjectA>(s_cache, ModuleName, "GetAccessPermissionsForObjectA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetAccessPermissionsForObjectA(char* multiByteString, std::uint32_t flags, char* buffer, char* buffer2, std::uint32_t* outValue, std::uint64_t* outQword, std::uintptr_t contextValue, std::uint64_t* outQword2, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveGetAccessPermissionsForObjectA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(multiByteString, flags, buffer, buffer2, outValue, outQword, contextValue, outQword2, contextValue2);
}
/// @brief Dynamic wrapper for `GetAccessPermissionsForObjectW` (ord=1291 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnGetAccessPermissionsForObjectW = std::uint32_t(CBNT_WINAPI*)(char* hMem, std::uint32_t flags, std::uintptr_t contextValue, const wchar_t* str1, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5, std::uintptr_t contextValue6);
[[nodiscard]] inline std::expected<TFnGetAccessPermissionsForObjectW, LoadError> ResolveGetAccessPermissionsForObjectW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetAccessPermissionsForObjectW>(s_cache, ModuleName, "GetAccessPermissionsForObjectW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetAccessPermissionsForObjectW(char* hMem, std::uint32_t flags, std::uintptr_t contextValue, const wchar_t* str1, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5, std::uintptr_t contextValue6) noexcept
{
    const auto fn = ResolveGetAccessPermissionsForObjectW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMem, flags, contextValue, str1, contextValue2, contextValue3, contextValue4, contextValue5, contextValue6);
}
/// @brief Dynamic wrapper for `GetAce` (ord=1292 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnGetAce = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, std::uint32_t dwAceIndex, void** pAce);
[[nodiscard]] inline std::expected<TFnGetAce, LoadError> ResolveGetAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetAce>(s_cache, ModuleName, "GetAce");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetAce(ACL* pAcl, std::uint32_t dwAceIndex, void** pAce) noexcept
{
    const auto fn = ResolveGetAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, dwAceIndex, pAce);
}
/// @brief Dynamic wrapper for `GetAclInformation` (ord=1293 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnGetAclInformation = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, void* pAclInformation, std::uint32_t nAclInformationLength, std::uint32_t dwAclInformationClass);
[[nodiscard]] inline std::expected<TFnGetAclInformation, LoadError> ResolveGetAclInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetAclInformation>(s_cache, ModuleName, "GetAclInformation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetAclInformation(ACL* pAcl, void* pAclInformation, std::uint32_t nAclInformationLength, std::uint32_t dwAclInformationClass) noexcept
{
    const auto fn = ResolveGetAclInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, pAclInformation, nAclInformationLength, dwAclInformationClass);
}
/// @brief Dynamic wrapper for `GetAuditedPermissionsFromAclA` (ord=1294 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnGetAuditedPermissionsFromAclA = std::uint32_t(CBNT_WINAPI*)(ACL* pacl, void* pTrustee, std::uint32_t* pSuccessfulAuditedRights, std::uint32_t* pFailedAuditRights);
[[nodiscard]] inline std::expected<TFnGetAuditedPermissionsFromAclA, LoadError> ResolveGetAuditedPermissionsFromAclA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetAuditedPermissionsFromAclA>(s_cache, ModuleName, "GetAuditedPermissionsFromAclA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetAuditedPermissionsFromAclA(ACL* pacl, void* pTrustee, std::uint32_t* pSuccessfulAuditedRights, std::uint32_t* pFailedAuditRights) noexcept
{
    const auto fn = ResolveGetAuditedPermissionsFromAclA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pacl, pTrustee, pSuccessfulAuditedRights, pFailedAuditRights);
}
/// @brief Dynamic wrapper for `GetAuditedPermissionsFromAclW` (ord=1295 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnGetAuditedPermissionsFromAclW = std::uint32_t(CBNT_WINAPI*)(ACL* pacl, void* pTrustee, std::uint32_t* pSuccessfulAuditedRights, std::uint32_t* pFailedAuditRights);
[[nodiscard]] inline std::expected<TFnGetAuditedPermissionsFromAclW, LoadError> ResolveGetAuditedPermissionsFromAclW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetAuditedPermissionsFromAclW>(s_cache, ModuleName, "GetAuditedPermissionsFromAclW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetAuditedPermissionsFromAclW(ACL* pacl, void* pTrustee, std::uint32_t* pSuccessfulAuditedRights, std::uint32_t* pFailedAuditRights) noexcept
{
    const auto fn = ResolveGetAuditedPermissionsFromAclW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pacl, pTrustee, pSuccessfulAuditedRights, pFailedAuditRights);
}
/// @brief Dynamic wrapper for `GetCurrentHwProfileA` (ord=1296 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetCurrentHwProfileA = std::int32_t(CBNT_WINAPI*)(void* hwProfileInfo);
[[nodiscard]] inline std::expected<TFnGetCurrentHwProfileA, LoadError> ResolveGetCurrentHwProfileA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetCurrentHwProfileA>(s_cache, ModuleName, "GetCurrentHwProfileA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetCurrentHwProfileA(void* hwProfileInfo) noexcept
{
    const auto fn = ResolveGetCurrentHwProfileA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwProfileInfo);
}
/// @brief Dynamic wrapper for `GetCurrentHwProfileW` (ord=1297 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetCurrentHwProfileW = std::int32_t(CBNT_WINAPI*)(void* hwProfileInfo);
[[nodiscard]] inline std::expected<TFnGetCurrentHwProfileW, LoadError> ResolveGetCurrentHwProfileW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetCurrentHwProfileW>(s_cache, ModuleName, "GetCurrentHwProfileW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetCurrentHwProfileW(void* hwProfileInfo) noexcept
{
    const auto fn = ResolveGetCurrentHwProfileW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwProfileInfo);
}
/// @brief Dynamic wrapper for `GetDynamicTimeZoneInformationEffectiveYears` (ord=1298 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnGetDynamicTimeZoneInformationEffectiveYears = std::uint32_t(CBNT_WINAPI*)(void* timeZoneInformation, std::uint32_t* firstYear, std::uint32_t* lastYear);
[[nodiscard]] inline std::expected<TFnGetDynamicTimeZoneInformationEffectiveYears, LoadError> ResolveGetDynamicTimeZoneInformationEffectiveYears() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetDynamicTimeZoneInformationEffectiveYears>(s_cache, ModuleName, "GetDynamicTimeZoneInformationEffectiveYears");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetDynamicTimeZoneInformationEffectiveYears(void* timeZoneInformation, std::uint32_t* firstYear, std::uint32_t* lastYear) noexcept
{
    const auto fn = ResolveGetDynamicTimeZoneInformationEffectiveYears();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timeZoneInformation, firstYear, lastYear);
}
/// @brief Dynamic wrapper for `GetEffectiveRightsFromAclA` (ord=1299 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnGetEffectiveRightsFromAclA = std::uint32_t(CBNT_WINAPI*)(ACL* pacl, void* pTrustee, std::uint32_t* pAccessRights);
[[nodiscard]] inline std::expected<TFnGetEffectiveRightsFromAclA, LoadError> ResolveGetEffectiveRightsFromAclA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetEffectiveRightsFromAclA>(s_cache, ModuleName, "GetEffectiveRightsFromAclA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetEffectiveRightsFromAclA(ACL* pacl, void* pTrustee, std::uint32_t* pAccessRights) noexcept
{
    const auto fn = ResolveGetEffectiveRightsFromAclA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pacl, pTrustee, pAccessRights);
}
/// @brief Dynamic wrapper for `GetEffectiveRightsFromAclW` (ord=1300 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnGetEffectiveRightsFromAclW = std::uint32_t(CBNT_WINAPI*)(ACL* pacl, void* pTrustee, std::uint32_t* pAccessRights);
[[nodiscard]] inline std::expected<TFnGetEffectiveRightsFromAclW, LoadError> ResolveGetEffectiveRightsFromAclW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetEffectiveRightsFromAclW>(s_cache, ModuleName, "GetEffectiveRightsFromAclW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetEffectiveRightsFromAclW(ACL* pacl, void* pTrustee, std::uint32_t* pAccessRights) noexcept
{
    const auto fn = ResolveGetEffectiveRightsFromAclW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pacl, pTrustee, pAccessRights);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=1301 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnGetEncryptedFileMetadata = std::uint32_t(CBNT_WINAPI*)(const wchar_t* text, std::uint8_t* outputData, std::uint8_t* outputData2);
[[nodiscard]] inline std::expected<TFnGetEncryptedFileMetadata, LoadError> ResolveGetEncryptedFileMetadata() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetEncryptedFileMetadata>(s_cache, ModuleName, "GetEncryptedFileMetadata");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetEncryptedFileMetadata(const wchar_t* text, std::uint8_t* outputData, std::uint8_t* outputData2) noexcept
{
    const auto fn = ResolveGetEncryptedFileMetadata();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, outputData, outputData2);
}
/// @brief Dynamic wrapper for `GetEventLogInformation` (ord=1302 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnGetEventLogInformation = std::int32_t(CBNT_WINAPI*)(HANDLE hEventLog, std::uint32_t dwInfoLevel, void* buffer, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded);
[[nodiscard]] inline std::expected<TFnGetEventLogInformation, LoadError> ResolveGetEventLogInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetEventLogInformation>(s_cache, ModuleName, "GetEventLogInformation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetEventLogInformation(HANDLE hEventLog, std::uint32_t dwInfoLevel, void* buffer, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded) noexcept
{
    const auto fn = ResolveGetEventLogInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEventLog, dwInfoLevel, buffer, cbBufSize, pcbBytesNeeded);
}
/// @brief Dynamic wrapper for `GetExplicitEntriesFromAclA` (ord=1303 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnGetExplicitEntriesFromAclA = std::uint32_t(CBNT_WINAPI*)(ACL* pacl, std::uint32_t* pcCountOfExplicitEntries, void* pListOfExplicitEntries);
[[nodiscard]] inline std::expected<TFnGetExplicitEntriesFromAclA, LoadError> ResolveGetExplicitEntriesFromAclA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetExplicitEntriesFromAclA>(s_cache, ModuleName, "GetExplicitEntriesFromAclA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetExplicitEntriesFromAclA(ACL* pacl, std::uint32_t* pcCountOfExplicitEntries, void* pListOfExplicitEntries) noexcept
{
    const auto fn = ResolveGetExplicitEntriesFromAclA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pacl, pcCountOfExplicitEntries, pListOfExplicitEntries);
}
/// @brief Dynamic wrapper for `GetExplicitEntriesFromAclW` (ord=1304 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnGetExplicitEntriesFromAclW = std::uint32_t(CBNT_WINAPI*)(ACL* pacl, std::uint32_t* pcCountOfExplicitEntries, void* pListOfExplicitEntries);
[[nodiscard]] inline std::expected<TFnGetExplicitEntriesFromAclW, LoadError> ResolveGetExplicitEntriesFromAclW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetExplicitEntriesFromAclW>(s_cache, ModuleName, "GetExplicitEntriesFromAclW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetExplicitEntriesFromAclW(ACL* pacl, std::uint32_t* pcCountOfExplicitEntries, void* pListOfExplicitEntries) noexcept
{
    const auto fn = ResolveGetExplicitEntriesFromAclW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pacl, pcCountOfExplicitEntries, pListOfExplicitEntries);
}
/// @brief Dynamic wrapper for `GetFileSecurityA` (ord=1305 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnGetFileSecurityA = std::int32_t(CBNT_WINAPI*)(const char* fileName, std::uint32_t requestedInformation, void* pSecurityDescriptor, std::uint32_t nLength, std::uint32_t* lengthNeeded);
[[nodiscard]] inline std::expected<TFnGetFileSecurityA, LoadError> ResolveGetFileSecurityA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetFileSecurityA>(s_cache, ModuleName, "GetFileSecurityA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetFileSecurityA(const char* fileName, std::uint32_t requestedInformation, void* pSecurityDescriptor, std::uint32_t nLength, std::uint32_t* lengthNeeded) noexcept
{
    const auto fn = ResolveGetFileSecurityA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, requestedInformation, pSecurityDescriptor, nLength, lengthNeeded);
}
/// @brief Dynamic wrapper for `GetFileSecurityW` (ord=1306 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnGetFileSecurityW = std::int32_t(CBNT_WINAPI*)(const wchar_t* fileName, std::uint32_t requestedInformation, void* pSecurityDescriptor, std::uint32_t nLength, std::uint32_t* lengthNeeded);
[[nodiscard]] inline std::expected<TFnGetFileSecurityW, LoadError> ResolveGetFileSecurityW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetFileSecurityW>(s_cache, ModuleName, "GetFileSecurityW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetFileSecurityW(const wchar_t* fileName, std::uint32_t requestedInformation, void* pSecurityDescriptor, std::uint32_t nLength, std::uint32_t* lengthNeeded) noexcept
{
    const auto fn = ResolveGetFileSecurityW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, requestedInformation, pSecurityDescriptor, nLength, lengthNeeded);
}
/// @brief Dynamic wrapper for `GetInformationCodeAuthzLevelW` (ord=1307 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnGetInformationCodeAuthzLevelW = std::int32_t(CBNT_WINAPI*)(void* levelHandle, std::uint32_t dwInfoType, void* queryBuffer, std::uint32_t dwInBufferSize, std::uint32_t* outBufferSize);
[[nodiscard]] inline std::expected<TFnGetInformationCodeAuthzLevelW, LoadError> ResolveGetInformationCodeAuthzLevelW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetInformationCodeAuthzLevelW>(s_cache, ModuleName, "GetInformationCodeAuthzLevelW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetInformationCodeAuthzLevelW(void* levelHandle, std::uint32_t dwInfoType, void* queryBuffer, std::uint32_t dwInBufferSize, std::uint32_t* outBufferSize) noexcept
{
    const auto fn = ResolveGetInformationCodeAuthzLevelW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(levelHandle, dwInfoType, queryBuffer, dwInBufferSize, outBufferSize);
}
/// @brief Dynamic wrapper for `GetInformationCodeAuthzPolicyW` (ord=1308 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnGetInformationCodeAuthzPolicyW = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwScopeId, std::uint32_t saferPolicyInfoClass, std::uint32_t infoBufferSize, void* infoBuffer, std::uint32_t* infoBufferRetSize, void* reserved);
[[nodiscard]] inline std::expected<TFnGetInformationCodeAuthzPolicyW, LoadError> ResolveGetInformationCodeAuthzPolicyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetInformationCodeAuthzPolicyW>(s_cache, ModuleName, "GetInformationCodeAuthzPolicyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetInformationCodeAuthzPolicyW(std::uint32_t dwScopeId, std::uint32_t saferPolicyInfoClass, std::uint32_t infoBufferSize, void* infoBuffer, std::uint32_t* infoBufferRetSize, void* reserved) noexcept
{
    const auto fn = ResolveGetInformationCodeAuthzPolicyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwScopeId, saferPolicyInfoClass, infoBufferSize, infoBuffer, infoBufferRetSize, reserved);
}
/// @brief Dynamic wrapper for `GetInheritanceSourceA` (ord=1309 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnGetInheritanceSourceA = std::uint32_t(CBNT_WINAPI*)(char* pObjectName, std::uint32_t objectType, std::uint32_t securityInfo, std::int32_t container, void** pObjectClassGuids, std::uint32_t guidCount, ACL* pAcl, void* pfnArray, GENERIC_MAPPING* pGenericMapping, void* pInheritArray);
[[nodiscard]] inline std::expected<TFnGetInheritanceSourceA, LoadError> ResolveGetInheritanceSourceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetInheritanceSourceA>(s_cache, ModuleName, "GetInheritanceSourceA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetInheritanceSourceA(char* pObjectName, std::uint32_t objectType, std::uint32_t securityInfo, std::int32_t container, void** pObjectClassGuids, std::uint32_t guidCount, ACL* pAcl, void* pfnArray, GENERIC_MAPPING* pGenericMapping, void* pInheritArray) noexcept
{
    const auto fn = ResolveGetInheritanceSourceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pObjectName, objectType, securityInfo, container, pObjectClassGuids, guidCount, pAcl, pfnArray, pGenericMapping, pInheritArray);
}
/// @brief Dynamic wrapper for `GetInheritanceSourceW` (ord=1310 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnGetInheritanceSourceW = std::uint32_t(CBNT_WINAPI*)(wchar_t* pObjectName, std::uint32_t objectType, std::uint32_t securityInfo, std::int32_t container, GUID** pObjectClassGuids, std::uint32_t guidCount, ACL* pAcl, void* pfnArray, GENERIC_MAPPING* pGenericMapping, void* pInheritArray);
[[nodiscard]] inline std::expected<TFnGetInheritanceSourceW, LoadError> ResolveGetInheritanceSourceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetInheritanceSourceW>(s_cache, ModuleName, "GetInheritanceSourceW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetInheritanceSourceW(wchar_t* pObjectName, std::uint32_t objectType, std::uint32_t securityInfo, std::int32_t container, GUID** pObjectClassGuids, std::uint32_t guidCount, ACL* pAcl, void* pfnArray, GENERIC_MAPPING* pGenericMapping, void* pInheritArray) noexcept
{
    const auto fn = ResolveGetInheritanceSourceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pObjectName, objectType, securityInfo, container, pObjectClassGuids, guidCount, pAcl, pfnArray, pGenericMapping, pInheritArray);
}
/// @brief Dynamic wrapper for `GetKernelObjectSecurity` (ord=1311 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnGetKernelObjectSecurity = std::int32_t(CBNT_WINAPI*)(HANDLE handle, std::uint32_t requestedInformation, void* pSecurityDescriptor, std::uint32_t nLength, std::uint32_t* lengthNeeded);
[[nodiscard]] inline std::expected<TFnGetKernelObjectSecurity, LoadError> ResolveGetKernelObjectSecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetKernelObjectSecurity>(s_cache, ModuleName, "GetKernelObjectSecurity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetKernelObjectSecurity(HANDLE handle, std::uint32_t requestedInformation, void* pSecurityDescriptor, std::uint32_t nLength, std::uint32_t* lengthNeeded) noexcept
{
    const auto fn = ResolveGetKernelObjectSecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, requestedInformation, pSecurityDescriptor, nLength, lengthNeeded);
}
/// @brief Dynamic wrapper for `GetLengthSid` (ord=1312 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetLengthSid = std::uint32_t(CBNT_WINAPI*)(void* pSid);
[[nodiscard]] inline std::expected<TFnGetLengthSid, LoadError> ResolveGetLengthSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetLengthSid>(s_cache, ModuleName, "GetLengthSid");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetLengthSid(void* pSid) noexcept
{
    const auto fn = ResolveGetLengthSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSid);
}
/// @brief Dynamic wrapper for `GetLocalManagedApplicationData` (ord=1313 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnGetLocalManagedApplicationData = void(CBNT_WINAPI*)(wchar_t* productCode, void* displayName, void* supportUrl);
[[nodiscard]] inline std::expected<TFnGetLocalManagedApplicationData, LoadError> ResolveGetLocalManagedApplicationData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetLocalManagedApplicationData>(s_cache, ModuleName, "GetLocalManagedApplicationData");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeGetLocalManagedApplicationData(wchar_t* productCode, void* displayName, void* supportUrl) noexcept
{
    const auto fn = ResolveGetLocalManagedApplicationData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(productCode, displayName, supportUrl);
    return {};
}
/// @brief Dynamic wrapper for `GetLocalManagedApplications` (ord=1314 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnGetLocalManagedApplications = std::uint32_t(CBNT_WINAPI*)(std::int32_t bUserApps, std::uint32_t* pdwApps, void* prgLocalApps);
[[nodiscard]] inline std::expected<TFnGetLocalManagedApplications, LoadError> ResolveGetLocalManagedApplications() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetLocalManagedApplications>(s_cache, ModuleName, "GetLocalManagedApplications");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetLocalManagedApplications(std::int32_t bUserApps, std::uint32_t* pdwApps, void* prgLocalApps) noexcept
{
    const auto fn = ResolveGetLocalManagedApplications();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bUserApps, pdwApps, prgLocalApps);
}
/// @brief Dynamic wrapper for `GetManagedApplicationCategories` (ord=1315 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnGetManagedApplicationCategories = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dwReserved, void* pAppCategory);
[[nodiscard]] inline std::expected<TFnGetManagedApplicationCategories, LoadError> ResolveGetManagedApplicationCategories() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetManagedApplicationCategories>(s_cache, ModuleName, "GetManagedApplicationCategories");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetManagedApplicationCategories(std::uint32_t dwReserved, void* pAppCategory) noexcept
{
    const auto fn = ResolveGetManagedApplicationCategories();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwReserved, pAppCategory);
}
/// @brief Dynamic wrapper for `GetManagedApplications` (ord=1316 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnGetManagedApplications = std::uint32_t(CBNT_WINAPI*)(void* pCategory, std::uint32_t dwQueryFlags, std::uint32_t dwInfoLevel, std::uint32_t* pdwApps, void* prgManagedApps);
[[nodiscard]] inline std::expected<TFnGetManagedApplications, LoadError> ResolveGetManagedApplications() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetManagedApplications>(s_cache, ModuleName, "GetManagedApplications");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetManagedApplications(void* pCategory, std::uint32_t dwQueryFlags, std::uint32_t dwInfoLevel, std::uint32_t* pdwApps, void* prgManagedApps) noexcept
{
    const auto fn = ResolveGetManagedApplications();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCategory, dwQueryFlags, dwInfoLevel, pdwApps, prgManagedApps);
}
/// @brief Dynamic wrapper for `GetMultipleTrusteeA` (ord=1317 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetMultipleTrusteeA = void*(CBNT_WINAPI*)(void* pTrustee);
[[nodiscard]] inline std::expected<TFnGetMultipleTrusteeA, LoadError> ResolveGetMultipleTrusteeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetMultipleTrusteeA>(s_cache, ModuleName, "GetMultipleTrusteeA");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeGetMultipleTrusteeA(void* pTrustee) noexcept
{
    const auto fn = ResolveGetMultipleTrusteeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pTrustee);
}
/// @brief Dynamic wrapper for `GetMultipleTrusteeOperationA` (ord=1318 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetMultipleTrusteeOperationA = std::uint32_t(CBNT_WINAPI*)(void* pTrustee);
[[nodiscard]] inline std::expected<TFnGetMultipleTrusteeOperationA, LoadError> ResolveGetMultipleTrusteeOperationA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetMultipleTrusteeOperationA>(s_cache, ModuleName, "GetMultipleTrusteeOperationA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetMultipleTrusteeOperationA(void* pTrustee) noexcept
{
    const auto fn = ResolveGetMultipleTrusteeOperationA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pTrustee);
}
/// @brief Dynamic wrapper for `GetMultipleTrusteeOperationW` (ord=1319 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetMultipleTrusteeOperationW = std::uint32_t(CBNT_WINAPI*)(void* pTrustee);
[[nodiscard]] inline std::expected<TFnGetMultipleTrusteeOperationW, LoadError> ResolveGetMultipleTrusteeOperationW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetMultipleTrusteeOperationW>(s_cache, ModuleName, "GetMultipleTrusteeOperationW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetMultipleTrusteeOperationW(void* pTrustee) noexcept
{
    const auto fn = ResolveGetMultipleTrusteeOperationW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pTrustee);
}
/// @brief Dynamic wrapper for `GetMultipleTrusteeW` (ord=1320 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetMultipleTrusteeW = void*(CBNT_WINAPI*)(void* pTrustee);
[[nodiscard]] inline std::expected<TFnGetMultipleTrusteeW, LoadError> ResolveGetMultipleTrusteeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetMultipleTrusteeW>(s_cache, ModuleName, "GetMultipleTrusteeW");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeGetMultipleTrusteeW(void* pTrustee) noexcept
{
    const auto fn = ResolveGetMultipleTrusteeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pTrustee);
}
/// @brief Dynamic wrapper for `GetNamedSecurityInfoA` (ord=1321 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnGetNamedSecurityInfoA = std::uint32_t(CBNT_WINAPI*)(const char* pObjectName, std::uint32_t objectType, std::uint32_t securityInfo, void* ppsidOwner, void* ppsidGroup, void* ppDacl, void* ppSacl, void** ppSecurityDescriptor);
[[nodiscard]] inline std::expected<TFnGetNamedSecurityInfoA, LoadError> ResolveGetNamedSecurityInfoA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetNamedSecurityInfoA>(s_cache, ModuleName, "GetNamedSecurityInfoA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetNamedSecurityInfoA(const char* pObjectName, std::uint32_t objectType, std::uint32_t securityInfo, void* ppsidOwner, void* ppsidGroup, void* ppDacl, void* ppSacl, void** ppSecurityDescriptor) noexcept
{
    const auto fn = ResolveGetNamedSecurityInfoA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pObjectName, objectType, securityInfo, ppsidOwner, ppsidGroup, ppDacl, ppSacl, ppSecurityDescriptor);
}
/// @brief Dynamic wrapper for `GetNamedSecurityInfoExA` (ord=1322 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnGetNamedSecurityInfoExA = std::int32_t(CBNT_WINAPI*)(char* multiByteString, std::uint32_t flags, char ch, char* buffer, char* multiByteStringa, void* context, void* context2, char** outBuffer, char** outBuffer2);
[[nodiscard]] inline std::expected<TFnGetNamedSecurityInfoExA, LoadError> ResolveGetNamedSecurityInfoExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetNamedSecurityInfoExA>(s_cache, ModuleName, "GetNamedSecurityInfoExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetNamedSecurityInfoExA(char* multiByteString, std::uint32_t flags, char ch, char* buffer, char* multiByteStringa, void* context, void* context2, char** outBuffer, char** outBuffer2) noexcept
{
    const auto fn = ResolveGetNamedSecurityInfoExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(multiByteString, flags, ch, buffer, multiByteStringa, context, context2, outBuffer, outBuffer2);
}
/// @brief Dynamic wrapper for `GetNamedSecurityInfoExW` (ord=1323 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnGetNamedSecurityInfoExW = std::int32_t(CBNT_WINAPI*)(char* multiByteString, std::uint32_t flags, char ch, const wchar_t* str1, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, wchar_t** outWideBuffer, wchar_t** outWideBuffer2);
[[nodiscard]] inline std::expected<TFnGetNamedSecurityInfoExW, LoadError> ResolveGetNamedSecurityInfoExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetNamedSecurityInfoExW>(s_cache, ModuleName, "GetNamedSecurityInfoExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetNamedSecurityInfoExW(char* multiByteString, std::uint32_t flags, char ch, const wchar_t* str1, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, wchar_t** outWideBuffer, wchar_t** outWideBuffer2) noexcept
{
    const auto fn = ResolveGetNamedSecurityInfoExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(multiByteString, flags, ch, str1, contextValue, contextValue2, contextValue3, outWideBuffer, outWideBuffer2);
}
/// @brief Dynamic wrapper for `GetNamedSecurityInfoW` (ord=1324 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnGetNamedSecurityInfoW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pObjectName, std::uint32_t objectType, std::uint32_t securityInfo, void* ppsidOwner, void* ppsidGroup, ACL** ppDacl, ACL** ppSacl, void** ppSecurityDescriptor);
[[nodiscard]] inline std::expected<TFnGetNamedSecurityInfoW, LoadError> ResolveGetNamedSecurityInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetNamedSecurityInfoW>(s_cache, ModuleName, "GetNamedSecurityInfoW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetNamedSecurityInfoW(const wchar_t* pObjectName, std::uint32_t objectType, std::uint32_t securityInfo, void* ppsidOwner, void* ppsidGroup, ACL** ppDacl, ACL** ppSacl, void** ppSecurityDescriptor) noexcept
{
    const auto fn = ResolveGetNamedSecurityInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pObjectName, objectType, securityInfo, ppsidOwner, ppsidGroup, ppDacl, ppSacl, ppSecurityDescriptor);
}
/// @brief Dynamic wrapper for `GetNumberOfEventLogRecords` (ord=1325 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnGetNumberOfEventLogRecords = std::int32_t(CBNT_WINAPI*)(HANDLE hEventLog, std::uint32_t* numberOfRecords);
[[nodiscard]] inline std::expected<TFnGetNumberOfEventLogRecords, LoadError> ResolveGetNumberOfEventLogRecords() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetNumberOfEventLogRecords>(s_cache, ModuleName, "GetNumberOfEventLogRecords");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetNumberOfEventLogRecords(HANDLE hEventLog, std::uint32_t* numberOfRecords) noexcept
{
    const auto fn = ResolveGetNumberOfEventLogRecords();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEventLog, numberOfRecords);
}
/// @brief Dynamic wrapper for `GetOldestEventLogRecord` (ord=1326 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnGetOldestEventLogRecord = std::int32_t(CBNT_WINAPI*)(HANDLE hEventLog, std::uint32_t* oldestRecord);
[[nodiscard]] inline std::expected<TFnGetOldestEventLogRecord, LoadError> ResolveGetOldestEventLogRecord() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetOldestEventLogRecord>(s_cache, ModuleName, "GetOldestEventLogRecord");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetOldestEventLogRecord(HANDLE hEventLog, std::uint32_t* oldestRecord) noexcept
{
    const auto fn = ResolveGetOldestEventLogRecord();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEventLog, oldestRecord);
}
/// @brief Dynamic wrapper for `GetOverlappedAccessResults` (ord=1327 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnGetOverlappedAccessResults = std::int32_t(CBNT_WINAPI*)(void** multiByteString, std::int32_t value, std::uint32_t* outValue, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnGetOverlappedAccessResults, LoadError> ResolveGetOverlappedAccessResults() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetOverlappedAccessResults>(s_cache, ModuleName, "GetOverlappedAccessResults");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetOverlappedAccessResults(void** multiByteString, std::int32_t value, std::uint32_t* outValue, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveGetOverlappedAccessResults();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(multiByteString, value, outValue, outValue2);
}
/// @brief Dynamic wrapper for `GetPrivateObjectSecurity` (ord=1328 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnGetPrivateObjectSecurity = std::int32_t(CBNT_WINAPI*)(void* objectDescriptor, std::uint32_t securityInformation, void* resultantDescriptor, std::uint32_t descriptorLength, std::uint32_t* returnLength);
[[nodiscard]] inline std::expected<TFnGetPrivateObjectSecurity, LoadError> ResolveGetPrivateObjectSecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetPrivateObjectSecurity>(s_cache, ModuleName, "GetPrivateObjectSecurity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetPrivateObjectSecurity(void* objectDescriptor, std::uint32_t securityInformation, void* resultantDescriptor, std::uint32_t descriptorLength, std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveGetPrivateObjectSecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectDescriptor, securityInformation, resultantDescriptor, descriptorLength, returnLength);
}
/// @brief Dynamic wrapper for `GetSecurityDescriptorControl` (ord=1329 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnGetSecurityDescriptorControl = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor, void* pControl, std::uint32_t* revision);
[[nodiscard]] inline std::expected<TFnGetSecurityDescriptorControl, LoadError> ResolveGetSecurityDescriptorControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSecurityDescriptorControl>(s_cache, ModuleName, "GetSecurityDescriptorControl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetSecurityDescriptorControl(void* pSecurityDescriptor, void* pControl, std::uint32_t* revision) noexcept
{
    const auto fn = ResolveGetSecurityDescriptorControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor, pControl, revision);
}
/// @brief Dynamic wrapper for `GetSecurityDescriptorDacl` (ord=1330 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnGetSecurityDescriptorDacl = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor, std::int32_t* daclPresent, ACL** pDacl, std::int32_t* daclDefaulted);
[[nodiscard]] inline std::expected<TFnGetSecurityDescriptorDacl, LoadError> ResolveGetSecurityDescriptorDacl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSecurityDescriptorDacl>(s_cache, ModuleName, "GetSecurityDescriptorDacl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetSecurityDescriptorDacl(void* pSecurityDescriptor, std::int32_t* daclPresent, ACL** pDacl, std::int32_t* daclDefaulted) noexcept
{
    const auto fn = ResolveGetSecurityDescriptorDacl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor, daclPresent, pDacl, daclDefaulted);
}
/// @brief Dynamic wrapper for `GetSecurityDescriptorGroup` (ord=1331 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnGetSecurityDescriptorGroup = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor, void* pGroup, std::int32_t* groupDefaulted);
[[nodiscard]] inline std::expected<TFnGetSecurityDescriptorGroup, LoadError> ResolveGetSecurityDescriptorGroup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSecurityDescriptorGroup>(s_cache, ModuleName, "GetSecurityDescriptorGroup");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetSecurityDescriptorGroup(void* pSecurityDescriptor, void* pGroup, std::int32_t* groupDefaulted) noexcept
{
    const auto fn = ResolveGetSecurityDescriptorGroup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor, pGroup, groupDefaulted);
}
/// @brief Dynamic wrapper for `GetSecurityDescriptorLength` (ord=1332 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetSecurityDescriptorLength = std::uint32_t(CBNT_WINAPI*)(void* pSecurityDescriptor);
[[nodiscard]] inline std::expected<TFnGetSecurityDescriptorLength, LoadError> ResolveGetSecurityDescriptorLength() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSecurityDescriptorLength>(s_cache, ModuleName, "GetSecurityDescriptorLength");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetSecurityDescriptorLength(void* pSecurityDescriptor) noexcept
{
    const auto fn = ResolveGetSecurityDescriptorLength();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor);
}
/// @brief Dynamic wrapper for `GetSecurityDescriptorOwner` (ord=1333 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnGetSecurityDescriptorOwner = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor, void* pOwner, std::int32_t* ownerDefaulted);
[[nodiscard]] inline std::expected<TFnGetSecurityDescriptorOwner, LoadError> ResolveGetSecurityDescriptorOwner() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSecurityDescriptorOwner>(s_cache, ModuleName, "GetSecurityDescriptorOwner");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetSecurityDescriptorOwner(void* pSecurityDescriptor, void* pOwner, std::int32_t* ownerDefaulted) noexcept
{
    const auto fn = ResolveGetSecurityDescriptorOwner();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor, pOwner, ownerDefaulted);
}
/// @brief Dynamic wrapper for `GetSecurityDescriptorRMControl` (ord=1334 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnGetSecurityDescriptorRMControl = std::uint32_t(CBNT_WINAPI*)(void* securityDescriptor, std::uint8_t* RMControl);
[[nodiscard]] inline std::expected<TFnGetSecurityDescriptorRMControl, LoadError> ResolveGetSecurityDescriptorRMControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSecurityDescriptorRMControl>(s_cache, ModuleName, "GetSecurityDescriptorRMControl");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetSecurityDescriptorRMControl(void* securityDescriptor, std::uint8_t* RMControl) noexcept
{
    const auto fn = ResolveGetSecurityDescriptorRMControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, RMControl);
}
/// @brief Dynamic wrapper for `GetSecurityDescriptorSacl` (ord=1335 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnGetSecurityDescriptorSacl = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor, std::int32_t* saclPresent, ACL** pSacl, std::int32_t* saclDefaulted);
[[nodiscard]] inline std::expected<TFnGetSecurityDescriptorSacl, LoadError> ResolveGetSecurityDescriptorSacl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSecurityDescriptorSacl>(s_cache, ModuleName, "GetSecurityDescriptorSacl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetSecurityDescriptorSacl(void* pSecurityDescriptor, std::int32_t* saclPresent, ACL** pSacl, std::int32_t* saclDefaulted) noexcept
{
    const auto fn = ResolveGetSecurityDescriptorSacl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor, saclPresent, pSacl, saclDefaulted);
}
/// @brief Dynamic wrapper for `GetSecurityInfo` (ord=1336 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnGetSecurityInfo = std::uint32_t(CBNT_WINAPI*)(HANDLE handle, std::uint32_t objectType, std::uint32_t securityInfo, void* ppsidOwner, void* ppsidGroup, ACL** ppDacl, ACL** ppSacl, void** ppSecurityDescriptor);
[[nodiscard]] inline std::expected<TFnGetSecurityInfo, LoadError> ResolveGetSecurityInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSecurityInfo>(s_cache, ModuleName, "GetSecurityInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetSecurityInfo(HANDLE handle, std::uint32_t objectType, std::uint32_t securityInfo, void* ppsidOwner, void* ppsidGroup, ACL** ppDacl, ACL** ppSacl, void** ppSecurityDescriptor) noexcept
{
    const auto fn = ResolveGetSecurityInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, objectType, securityInfo, ppsidOwner, ppsidGroup, ppDacl, ppSacl, ppSecurityDescriptor);
}
/// @brief Dynamic wrapper for `GetSecurityInfoExA` (ord=1337 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnGetSecurityInfoExA = std::int32_t(CBNT_WINAPI*)(char* buffer, std::uint32_t flags, char ch, char* buffer2, char* multiByteString, void* context, void* context2, char** outBuffer, char** outBuffer2);
[[nodiscard]] inline std::expected<TFnGetSecurityInfoExA, LoadError> ResolveGetSecurityInfoExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSecurityInfoExA>(s_cache, ModuleName, "GetSecurityInfoExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetSecurityInfoExA(char* buffer, std::uint32_t flags, char ch, char* buffer2, char* multiByteString, void* context, void* context2, char** outBuffer, char** outBuffer2) noexcept
{
    const auto fn = ResolveGetSecurityInfoExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, flags, ch, buffer2, multiByteString, context, context2, outBuffer, outBuffer2);
}
/// @brief Dynamic wrapper for `GetSecurityInfoExW` (ord=1338 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnGetSecurityInfoExW = std::int32_t(CBNT_WINAPI*)(char* multiByteString, std::uint32_t flags, char ch, const wchar_t* str1, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, wchar_t** outWideBuffer, wchar_t** outWideBuffer2);
[[nodiscard]] inline std::expected<TFnGetSecurityInfoExW, LoadError> ResolveGetSecurityInfoExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSecurityInfoExW>(s_cache, ModuleName, "GetSecurityInfoExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetSecurityInfoExW(char* multiByteString, std::uint32_t flags, char ch, const wchar_t* str1, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, wchar_t** outWideBuffer, wchar_t** outWideBuffer2) noexcept
{
    const auto fn = ResolveGetSecurityInfoExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(multiByteString, flags, ch, str1, contextValue, contextValue2, contextValue3, outWideBuffer, outWideBuffer2);
}
/// @brief Dynamic wrapper for `GetServiceDisplayNameA` (ord=1339 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnGetServiceDisplayNameA = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hSCManager, const char* serviceName, char* displayName, std::uint32_t* buffer);
[[nodiscard]] inline std::expected<TFnGetServiceDisplayNameA, LoadError> ResolveGetServiceDisplayNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetServiceDisplayNameA>(s_cache, ModuleName, "GetServiceDisplayNameA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetServiceDisplayNameA(SC_HANDLE hSCManager, const char* serviceName, char* displayName, std::uint32_t* buffer) noexcept
{
    const auto fn = ResolveGetServiceDisplayNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager, serviceName, displayName, buffer);
}
/// @brief Dynamic wrapper for `GetServiceDisplayNameW` (ord=1340 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `GetServiceKeyNameA` (ord=1341 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnGetServiceKeyNameA = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hSCManager, const char* displayName, char* serviceName, std::uint32_t* buffer);
[[nodiscard]] inline std::expected<TFnGetServiceKeyNameA, LoadError> ResolveGetServiceKeyNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetServiceKeyNameA>(s_cache, ModuleName, "GetServiceKeyNameA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetServiceKeyNameA(SC_HANDLE hSCManager, const char* displayName, char* serviceName, std::uint32_t* buffer) noexcept
{
    const auto fn = ResolveGetServiceKeyNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager, displayName, serviceName, buffer);
}
/// @brief Dynamic wrapper for `GetServiceKeyNameW` (ord=1342 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `GetSidIdentifierAuthority` (ord=1343 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetSidIdentifierAuthority = void*(CBNT_WINAPI*)(void* pSid);
[[nodiscard]] inline std::expected<TFnGetSidIdentifierAuthority, LoadError> ResolveGetSidIdentifierAuthority() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSidIdentifierAuthority>(s_cache, ModuleName, "GetSidIdentifierAuthority");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeGetSidIdentifierAuthority(void* pSid) noexcept
{
    const auto fn = ResolveGetSidIdentifierAuthority();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSid);
}
/// @brief Dynamic wrapper for `GetSidLengthRequired` (ord=1344 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetSidLengthRequired = std::uint32_t(CBNT_WINAPI*)(std::uint8_t nSubAuthorityCount);
[[nodiscard]] inline std::expected<TFnGetSidLengthRequired, LoadError> ResolveGetSidLengthRequired() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSidLengthRequired>(s_cache, ModuleName, "GetSidLengthRequired");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetSidLengthRequired(std::uint8_t nSubAuthorityCount) noexcept
{
    const auto fn = ResolveGetSidLengthRequired();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nSubAuthorityCount);
}
/// @brief Dynamic wrapper for `GetSidSubAuthority` (ord=1345 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnGetSidSubAuthority = std::uint32_t*(CBNT_WINAPI*)(void* pSid, std::uint32_t nSubAuthority);
[[nodiscard]] inline std::expected<TFnGetSidSubAuthority, LoadError> ResolveGetSidSubAuthority() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSidSubAuthority>(s_cache, ModuleName, "GetSidSubAuthority");
}
[[nodiscard]] inline std::expected<std::uint32_t*, LoadError> InvokeGetSidSubAuthority(void* pSid, std::uint32_t nSubAuthority) noexcept
{
    const auto fn = ResolveGetSidSubAuthority();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSid, nSubAuthority);
}
/// @brief Dynamic wrapper for `GetSidSubAuthorityCount` (ord=1346 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetSidSubAuthorityCount = std::uint8_t*(CBNT_WINAPI*)(void* pSid);
[[nodiscard]] inline std::expected<TFnGetSidSubAuthorityCount, LoadError> ResolveGetSidSubAuthorityCount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSidSubAuthorityCount>(s_cache, ModuleName, "GetSidSubAuthorityCount");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeGetSidSubAuthorityCount(void* pSid) noexcept
{
    const auto fn = ResolveGetSidSubAuthorityCount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSid);
}
/// @brief Dynamic wrapper for `GetStringConditionFromBinary` (ord=1347 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnGetStringConditionFromBinary = std::int32_t(CBNT_WINAPI*)(std::uint8_t* outputBytes, std::uint32_t flags, std::uintptr_t contextValue, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnGetStringConditionFromBinary, LoadError> ResolveGetStringConditionFromBinary() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetStringConditionFromBinary>(s_cache, ModuleName, "GetStringConditionFromBinary");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetStringConditionFromBinary(std::uint8_t* outputBytes, std::uint32_t flags, std::uintptr_t contextValue, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveGetStringConditionFromBinary();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBytes, flags, contextValue, outQword);
}
/// @brief Dynamic wrapper for `GetThreadWaitChain` (ord=1348 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnGetThreadWaitChain = std::int32_t(CBNT_WINAPI*)(void* wctHandle, std::uintptr_t context, std::uint32_t flags, std::uint32_t threadId, std::uint32_t* nodeCount, void* nodeInfoArray, std::int32_t* isCycle);
[[nodiscard]] inline std::expected<TFnGetThreadWaitChain, LoadError> ResolveGetThreadWaitChain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetThreadWaitChain>(s_cache, ModuleName, "GetThreadWaitChain");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetThreadWaitChain(void* wctHandle, std::uintptr_t context, std::uint32_t flags, std::uint32_t threadId, std::uint32_t* nodeCount, void* nodeInfoArray, std::int32_t* isCycle) noexcept
{
    const auto fn = ResolveGetThreadWaitChain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wctHandle, context, flags, threadId, nodeCount, nodeInfoArray, isCycle);
}
/// @brief Dynamic wrapper for `GetTokenInformation` (ord=1349 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnGetTokenInformation = std::int32_t(CBNT_WINAPI*)(HANDLE tokenHandle, std::uint32_t tokenInformationClass, void* tokenInformation, std::uint32_t tokenInformationLength, std::uint32_t* returnLength);
[[nodiscard]] inline std::expected<TFnGetTokenInformation, LoadError> ResolveGetTokenInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetTokenInformation>(s_cache, ModuleName, "GetTokenInformation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetTokenInformation(HANDLE tokenHandle, std::uint32_t tokenInformationClass, void* tokenInformation, std::uint32_t tokenInformationLength, std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveGetTokenInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, tokenInformationClass, tokenInformation, tokenInformationLength, returnLength);
}
/// @brief Dynamic wrapper for `GetTraceEnableFlags` (ord=1350 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=8B | fwd=ntdll.EtwGetTraceEnableFlags).
using TFnGetTraceEnableFlags = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceHandle);
[[nodiscard]] inline std::expected<TFnGetTraceEnableFlags, LoadError> ResolveGetTraceEnableFlags() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetTraceEnableFlags>(s_cache, ModuleName, "GetTraceEnableFlags");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetTraceEnableFlags(std::uint64_t traceHandle) noexcept
{
    const auto fn = ResolveGetTraceEnableFlags();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceHandle);
}
/// @brief Dynamic wrapper for `GetTraceEnableLevel` (ord=1351 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=8B | fwd=ntdll.EtwGetTraceEnableLevel).
using TFnGetTraceEnableLevel = std::uint8_t(CBNT_WINAPI*)(std::uint64_t traceHandle);
[[nodiscard]] inline std::expected<TFnGetTraceEnableLevel, LoadError> ResolveGetTraceEnableLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetTraceEnableLevel>(s_cache, ModuleName, "GetTraceEnableLevel");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeGetTraceEnableLevel(std::uint64_t traceHandle) noexcept
{
    const auto fn = ResolveGetTraceEnableLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceHandle);
}
/// @brief Dynamic wrapper for `GetTraceLoggerHandle` (ord=1352 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=4B | fwd=ntdll.EtwGetTraceLoggerHandle).
using TFnGetTraceLoggerHandle = std::uint64_t(CBNT_WINAPI*)(void* buffer);
[[nodiscard]] inline std::expected<TFnGetTraceLoggerHandle, LoadError> ResolveGetTraceLoggerHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetTraceLoggerHandle>(s_cache, ModuleName, "GetTraceLoggerHandle");
}
[[nodiscard]] inline std::expected<std::uint64_t, LoadError> InvokeGetTraceLoggerHandle(void* buffer) noexcept
{
    const auto fn = ResolveGetTraceLoggerHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer);
}
/// @brief Dynamic wrapper for `GetTrusteeFormA` (ord=1353 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetTrusteeFormA = std::uint32_t(CBNT_WINAPI*)(void* pTrustee);
[[nodiscard]] inline std::expected<TFnGetTrusteeFormA, LoadError> ResolveGetTrusteeFormA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetTrusteeFormA>(s_cache, ModuleName, "GetTrusteeFormA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetTrusteeFormA(void* pTrustee) noexcept
{
    const auto fn = ResolveGetTrusteeFormA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pTrustee);
}
/// @brief Dynamic wrapper for `GetTrusteeFormW` (ord=1354 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetTrusteeFormW = std::uint32_t(CBNT_WINAPI*)(void* pTrustee);
[[nodiscard]] inline std::expected<TFnGetTrusteeFormW, LoadError> ResolveGetTrusteeFormW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetTrusteeFormW>(s_cache, ModuleName, "GetTrusteeFormW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetTrusteeFormW(void* pTrustee) noexcept
{
    const auto fn = ResolveGetTrusteeFormW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pTrustee);
}
/// @brief Dynamic wrapper for `GetTrusteeNameA` (ord=1355 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetTrusteeNameA = char*(CBNT_WINAPI*)(void* pTrustee);
[[nodiscard]] inline std::expected<TFnGetTrusteeNameA, LoadError> ResolveGetTrusteeNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetTrusteeNameA>(s_cache, ModuleName, "GetTrusteeNameA");
}
[[nodiscard]] inline std::expected<char*, LoadError> InvokeGetTrusteeNameA(void* pTrustee) noexcept
{
    const auto fn = ResolveGetTrusteeNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pTrustee);
}
/// @brief Dynamic wrapper for `GetTrusteeNameW` (ord=1356 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetTrusteeNameW = wchar_t*(CBNT_WINAPI*)(void* pTrustee);
[[nodiscard]] inline std::expected<TFnGetTrusteeNameW, LoadError> ResolveGetTrusteeNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetTrusteeNameW>(s_cache, ModuleName, "GetTrusteeNameW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeGetTrusteeNameW(void* pTrustee) noexcept
{
    const auto fn = ResolveGetTrusteeNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pTrustee);
}
/// @brief Dynamic wrapper for `GetTrusteeTypeA` (ord=1357 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetTrusteeTypeA = std::uint32_t(CBNT_WINAPI*)(void* pTrustee);
[[nodiscard]] inline std::expected<TFnGetTrusteeTypeA, LoadError> ResolveGetTrusteeTypeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetTrusteeTypeA>(s_cache, ModuleName, "GetTrusteeTypeA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetTrusteeTypeA(void* pTrustee) noexcept
{
    const auto fn = ResolveGetTrusteeTypeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pTrustee);
}
/// @brief Dynamic wrapper for `GetTrusteeTypeW` (ord=1358 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetTrusteeTypeW = std::uint32_t(CBNT_WINAPI*)(void* pTrustee);
[[nodiscard]] inline std::expected<TFnGetTrusteeTypeW, LoadError> ResolveGetTrusteeTypeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetTrusteeTypeW>(s_cache, ModuleName, "GetTrusteeTypeW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetTrusteeTypeW(void* pTrustee) noexcept
{
    const auto fn = ResolveGetTrusteeTypeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pTrustee);
}
/// @brief Dynamic wrapper for `GetUserNameA` (ord=1359 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnGetUserNameA = std::int32_t(CBNT_WINAPI*)(char* buffer, std::uint32_t* pcbBuffer);
[[nodiscard]] inline std::expected<TFnGetUserNameA, LoadError> ResolveGetUserNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetUserNameA>(s_cache, ModuleName, "GetUserNameA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetUserNameA(char* buffer, std::uint32_t* pcbBuffer) noexcept
{
    const auto fn = ResolveGetUserNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, pcbBuffer);
}
/// @brief Dynamic wrapper for `GetUserNameW` (ord=1360 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnGetUserNameW = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, std::uint32_t* pcbBuffer);
[[nodiscard]] inline std::expected<TFnGetUserNameW, LoadError> ResolveGetUserNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetUserNameW>(s_cache, ModuleName, "GetUserNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetUserNameW(wchar_t* buffer, std::uint32_t* pcbBuffer) noexcept
{
    const auto fn = ResolveGetUserNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, pcbBuffer);
}
/// @brief Dynamic wrapper for `GetWindowsAccountDomainSid` (ord=1361 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnGetWindowsAccountDomainSid = std::int32_t(CBNT_WINAPI*)(void* pSid, void* pDomainSid, std::uint32_t* cbDomainSid);
[[nodiscard]] inline std::expected<TFnGetWindowsAccountDomainSid, LoadError> ResolveGetWindowsAccountDomainSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetWindowsAccountDomainSid>(s_cache, ModuleName, "GetWindowsAccountDomainSid");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetWindowsAccountDomainSid(void* pSid, void* pDomainSid, std::uint32_t* cbDomainSid) noexcept
{
    const auto fn = ResolveGetWindowsAccountDomainSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSid, pDomainSid, cbDomainSid);
}
/// @brief Dynamic wrapper for `I_QueryTagInformation` (ord=1362 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-service-private-l1-1-0.I_QueryTagInformation).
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
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=1001 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnI_ScGetCurrentGroupStateW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* text, std::uint8_t* outputData, std::uint8_t* outputData2);
[[nodiscard]] inline std::expected<TFnI_ScGetCurrentGroupStateW, LoadError> ResolveI_ScGetCurrentGroupStateW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScGetCurrentGroupStateW>(s_cache, ModuleName, "I_ScGetCurrentGroupStateW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeI_ScGetCurrentGroupStateW(const wchar_t* text, std::uint8_t* outputData, std::uint8_t* outputData2) noexcept
{
    const auto fn = ResolveI_ScGetCurrentGroupStateW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, outputData, outputData2);
}
/// @brief Dynamic wrapper for `I_ScIsSecurityProcess` (ord=1363 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B | fwd=api-ms-win-service-private-l1-1-0.I_ScIsSecurityProcess).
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
/// @brief Enriched via 103-DLL clean-room SSA caller propagation. (ord=1364 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-service-private-l1-1-0.I_ScPnPGetServiceName)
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
/// @brief Dynamic wrapper for `I_ScQueryServiceConfig` (ord=1365 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-service-private-l1-1-0.I_ScQueryServiceConfig).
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
/// @brief Dynamic wrapper for `I_ScRegisterPreshutdownRestart` (ord=1366 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-service-private-l1-1-1.I_ScRegisterPreshutdownRestart).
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
/// @brief Dynamic wrapper for `I_ScReparseServiceDatabase` (ord=1367 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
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
/// @brief Forwards to `sechost!I_ScSendPnPMessage` (SysWOW64 `ret 0x1C` = 28B: 8B context + 5x4B). (ord=1368 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B | fwd=api-ms-win-service-private-l1-1-0.I_ScSendPnPMessage)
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
/// @brief Dynamic wrapper for `I_ScSendTSMessage` (ord=1369 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B | fwd=api-ms-win-service-private-l1-1-0.I_ScSendTSMessage).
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
/// @brief Official Win11 SDK advapi32.lib `_I_ScSetServiceBitsA@20` (matches I_ScSetServiceBitsW). (ord=1370 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnI_ScSetServiceBitsA = std::int32_t(CBNT_WINAPI*)(void* serviceStatusHandle, std::uint32_t serviceBits, std::int32_t setBitsOn, std::int32_t updateImmediately, char* reserved);
[[nodiscard]] inline std::expected<TFnI_ScSetServiceBitsA, LoadError> ResolveI_ScSetServiceBitsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnI_ScSetServiceBitsA>(s_cache, ModuleName, "I_ScSetServiceBitsA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeI_ScSetServiceBitsA(void* serviceStatusHandle, std::uint32_t serviceBits, std::int32_t setBitsOn, std::int32_t updateImmediately, char* reserved) noexcept
{
    const auto fn = ResolveI_ScSetServiceBitsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serviceStatusHandle, serviceBits, setBitsOn, updateImmediately, reserved);
}
/// @brief Dynamic wrapper for `I_ScSetServiceBitsW` (ord=1371 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `I_ScValidatePnPService` (ord=1372 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B | fwd=api-ms-win-service-private-l1-1-0.I_ScValidatePnPService).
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
/// @brief Dynamic wrapper for `IdentifyCodeAuthzLevelW` (ord=1373 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnIdentifyCodeAuthzLevelW = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwNumProperties, void* pCodeProperties, void* pLevelHandle, void* reserved);
[[nodiscard]] inline std::expected<TFnIdentifyCodeAuthzLevelW, LoadError> ResolveIdentifyCodeAuthzLevelW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIdentifyCodeAuthzLevelW>(s_cache, ModuleName, "IdentifyCodeAuthzLevelW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIdentifyCodeAuthzLevelW(std::uint32_t dwNumProperties, void* pCodeProperties, void* pLevelHandle, void* reserved) noexcept
{
    const auto fn = ResolveIdentifyCodeAuthzLevelW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwNumProperties, pCodeProperties, pLevelHandle, reserved);
}
/// @brief Dynamic wrapper for `ImpersonateAnonymousToken` (ord=1374 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnImpersonateAnonymousToken = std::int32_t(CBNT_WINAPI*)(HANDLE threadHandle);
[[nodiscard]] inline std::expected<TFnImpersonateAnonymousToken, LoadError> ResolveImpersonateAnonymousToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnImpersonateAnonymousToken>(s_cache, ModuleName, "ImpersonateAnonymousToken");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeImpersonateAnonymousToken(HANDLE threadHandle) noexcept
{
    const auto fn = ResolveImpersonateAnonymousToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle);
}
/// @brief Dynamic wrapper for `ImpersonateLoggedOnUser` (ord=1375 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnImpersonateLoggedOnUser = std::int32_t(CBNT_WINAPI*)(HANDLE hToken);
[[nodiscard]] inline std::expected<TFnImpersonateLoggedOnUser, LoadError> ResolveImpersonateLoggedOnUser() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnImpersonateLoggedOnUser>(s_cache, ModuleName, "ImpersonateLoggedOnUser");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeImpersonateLoggedOnUser(HANDLE hToken) noexcept
{
    const auto fn = ResolveImpersonateLoggedOnUser();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hToken);
}
/// @brief Dynamic wrapper for `ImpersonateNamedPipeClient` (ord=1376 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnImpersonateNamedPipeClient = std::int32_t(CBNT_WINAPI*)(HANDLE hNamedPipe);
[[nodiscard]] inline std::expected<TFnImpersonateNamedPipeClient, LoadError> ResolveImpersonateNamedPipeClient() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnImpersonateNamedPipeClient>(s_cache, ModuleName, "ImpersonateNamedPipeClient");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeImpersonateNamedPipeClient(HANDLE hNamedPipe) noexcept
{
    const auto fn = ResolveImpersonateNamedPipeClient();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hNamedPipe);
}
/// @brief Dynamic wrapper for `ImpersonateSelf` (ord=1377 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnImpersonateSelf = std::int32_t(CBNT_WINAPI*)(std::uint32_t impersonationLevel);
[[nodiscard]] inline std::expected<TFnImpersonateSelf, LoadError> ResolveImpersonateSelf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnImpersonateSelf>(s_cache, ModuleName, "ImpersonateSelf");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeImpersonateSelf(std::uint32_t impersonationLevel) noexcept
{
    const auto fn = ResolveImpersonateSelf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(impersonationLevel);
}
/// @brief Dynamic wrapper for `InitializeAcl` (ord=1378 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnInitializeAcl = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, std::uint32_t nAclLength, std::uint32_t dwAclRevision);
[[nodiscard]] inline std::expected<TFnInitializeAcl, LoadError> ResolveInitializeAcl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInitializeAcl>(s_cache, ModuleName, "InitializeAcl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInitializeAcl(ACL* pAcl, std::uint32_t nAclLength, std::uint32_t dwAclRevision) noexcept
{
    const auto fn = ResolveInitializeAcl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, nAclLength, dwAclRevision);
}
/// @brief Dynamic wrapper for `InitializeSecurityDescriptor` (ord=1379 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnInitializeSecurityDescriptor = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor, std::uint32_t dwRevision);
[[nodiscard]] inline std::expected<TFnInitializeSecurityDescriptor, LoadError> ResolveInitializeSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInitializeSecurityDescriptor>(s_cache, ModuleName, "InitializeSecurityDescriptor");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInitializeSecurityDescriptor(void* pSecurityDescriptor, std::uint32_t dwRevision) noexcept
{
    const auto fn = ResolveInitializeSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor, dwRevision);
}
/// @brief Dynamic wrapper for `InitializeSid` (ord=1380 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnInitializeSid = std::int32_t(CBNT_WINAPI*)(void* sid, SID_IDENTIFIER_AUTHORITY* pIdentifierAuthority, std::uint8_t nSubAuthorityCount);
[[nodiscard]] inline std::expected<TFnInitializeSid, LoadError> ResolveInitializeSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInitializeSid>(s_cache, ModuleName, "InitializeSid");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInitializeSid(void* sid, SID_IDENTIFIER_AUTHORITY* pIdentifierAuthority, std::uint8_t nSubAuthorityCount) noexcept
{
    const auto fn = ResolveInitializeSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, pIdentifierAuthority, nSubAuthorityCount);
}
/// @brief Dynamic wrapper for `InitiateShutdownA` (ord=1381 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnInitiateShutdownA = std::uint32_t(CBNT_WINAPI*)(char* machineName, char* message, std::uint32_t dwGracePeriod, std::uint32_t dwShutdownFlags, std::uint32_t dwReason);
[[nodiscard]] inline std::expected<TFnInitiateShutdownA, LoadError> ResolveInitiateShutdownA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInitiateShutdownA>(s_cache, ModuleName, "InitiateShutdownA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeInitiateShutdownA(char* machineName, char* message, std::uint32_t dwGracePeriod, std::uint32_t dwShutdownFlags, std::uint32_t dwReason) noexcept
{
    const auto fn = ResolveInitiateShutdownA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineName, message, dwGracePeriod, dwShutdownFlags, dwReason);
}
/// @brief Dynamic wrapper for `InitiateShutdownW` (ord=1382 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnInitiateShutdownW = std::uint32_t(CBNT_WINAPI*)(wchar_t* machineName, wchar_t* message, std::uint32_t dwGracePeriod, std::uint32_t dwShutdownFlags, std::uint32_t dwReason);
[[nodiscard]] inline std::expected<TFnInitiateShutdownW, LoadError> ResolveInitiateShutdownW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInitiateShutdownW>(s_cache, ModuleName, "InitiateShutdownW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeInitiateShutdownW(wchar_t* machineName, wchar_t* message, std::uint32_t dwGracePeriod, std::uint32_t dwShutdownFlags, std::uint32_t dwReason) noexcept
{
    const auto fn = ResolveInitiateShutdownW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineName, message, dwGracePeriod, dwShutdownFlags, dwReason);
}
/// @brief Dynamic wrapper for `InitiateSystemShutdownA` (ord=1383 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnInitiateSystemShutdownA = std::int32_t(CBNT_WINAPI*)(char* machineName, char* message, std::uint32_t dwTimeout, std::int32_t bForceAppsClosed, std::int32_t bRebootAfterShutdown);
[[nodiscard]] inline std::expected<TFnInitiateSystemShutdownA, LoadError> ResolveInitiateSystemShutdownA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInitiateSystemShutdownA>(s_cache, ModuleName, "InitiateSystemShutdownA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInitiateSystemShutdownA(char* machineName, char* message, std::uint32_t dwTimeout, std::int32_t bForceAppsClosed, std::int32_t bRebootAfterShutdown) noexcept
{
    const auto fn = ResolveInitiateSystemShutdownA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineName, message, dwTimeout, bForceAppsClosed, bRebootAfterShutdown);
}
/// @brief Dynamic wrapper for `InitiateSystemShutdownExA` (ord=1384 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnInitiateSystemShutdownExA = std::int32_t(CBNT_WINAPI*)(char* machineName, char* message, std::uint32_t dwTimeout, std::int32_t bForceAppsClosed, std::int32_t bRebootAfterShutdown, std::uint32_t dwReason);
[[nodiscard]] inline std::expected<TFnInitiateSystemShutdownExA, LoadError> ResolveInitiateSystemShutdownExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInitiateSystemShutdownExA>(s_cache, ModuleName, "InitiateSystemShutdownExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInitiateSystemShutdownExA(char* machineName, char* message, std::uint32_t dwTimeout, std::int32_t bForceAppsClosed, std::int32_t bRebootAfterShutdown, std::uint32_t dwReason) noexcept
{
    const auto fn = ResolveInitiateSystemShutdownExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineName, message, dwTimeout, bForceAppsClosed, bRebootAfterShutdown, dwReason);
}
/// @brief Dynamic wrapper for `InitiateSystemShutdownExW` (ord=1385 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnInitiateSystemShutdownExW = std::int32_t(CBNT_WINAPI*)(wchar_t* machineName, wchar_t* message, std::uint32_t dwTimeout, std::int32_t bForceAppsClosed, std::int32_t bRebootAfterShutdown, std::uint32_t dwReason);
[[nodiscard]] inline std::expected<TFnInitiateSystemShutdownExW, LoadError> ResolveInitiateSystemShutdownExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInitiateSystemShutdownExW>(s_cache, ModuleName, "InitiateSystemShutdownExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInitiateSystemShutdownExW(wchar_t* machineName, wchar_t* message, std::uint32_t dwTimeout, std::int32_t bForceAppsClosed, std::int32_t bRebootAfterShutdown, std::uint32_t dwReason) noexcept
{
    const auto fn = ResolveInitiateSystemShutdownExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineName, message, dwTimeout, bForceAppsClosed, bRebootAfterShutdown, dwReason);
}
/// @brief Dynamic wrapper for `InitiateSystemShutdownW` (ord=1386 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnInitiateSystemShutdownW = std::int32_t(CBNT_WINAPI*)(wchar_t* machineName, wchar_t* message, std::uint32_t dwTimeout, std::int32_t bForceAppsClosed, std::int32_t bRebootAfterShutdown);
[[nodiscard]] inline std::expected<TFnInitiateSystemShutdownW, LoadError> ResolveInitiateSystemShutdownW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInitiateSystemShutdownW>(s_cache, ModuleName, "InitiateSystemShutdownW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInitiateSystemShutdownW(wchar_t* machineName, wchar_t* message, std::uint32_t dwTimeout, std::int32_t bForceAppsClosed, std::int32_t bRebootAfterShutdown) noexcept
{
    const auto fn = ResolveInitiateSystemShutdownW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineName, message, dwTimeout, bForceAppsClosed, bRebootAfterShutdown);
}
/// @brief Dynamic wrapper for `InstallApplication` (ord=1387 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnInstallApplication = std::uint32_t(CBNT_WINAPI*)(void* pInstallInfo);
[[nodiscard]] inline std::expected<TFnInstallApplication, LoadError> ResolveInstallApplication() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInstallApplication>(s_cache, ModuleName, "InstallApplication");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeInstallApplication(void* pInstallInfo) noexcept
{
    const auto fn = ResolveInstallApplication();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pInstallInfo);
}
/// @brief Dynamic wrapper for `IsTextUnicode` (ord=1388 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnIsTextUnicode = std::int32_t(CBNT_WINAPI*)(const void* buffer, std::int32_t iSize, std::int32_t* result);
[[nodiscard]] inline std::expected<TFnIsTextUnicode, LoadError> ResolveIsTextUnicode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsTextUnicode>(s_cache, ModuleName, "IsTextUnicode");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsTextUnicode(const void* buffer, std::int32_t iSize, std::int32_t* result) noexcept
{
    const auto fn = ResolveIsTextUnicode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, iSize, result);
}
/// @brief Dynamic wrapper for `IsTokenRestricted` (ord=1389 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnIsTokenRestricted = std::int32_t(CBNT_WINAPI*)(HANDLE tokenHandle);
[[nodiscard]] inline std::expected<TFnIsTokenRestricted, LoadError> ResolveIsTokenRestricted() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsTokenRestricted>(s_cache, ModuleName, "IsTokenRestricted");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsTokenRestricted(HANDLE tokenHandle) noexcept
{
    const auto fn = ResolveIsTokenRestricted();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle);
}
/// @brief Dynamic wrapper for `IsTokenUntrusted` (ord=1390 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnIsTokenUntrusted = std::int32_t(CBNT_WINAPI*)(HANDLE tokenHandle);
[[nodiscard]] inline std::expected<TFnIsTokenUntrusted, LoadError> ResolveIsTokenUntrusted() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsTokenUntrusted>(s_cache, ModuleName, "IsTokenUntrusted");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsTokenUntrusted(HANDLE tokenHandle) noexcept
{
    const auto fn = ResolveIsTokenUntrusted();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle);
}
/// @brief Dynamic wrapper for `IsValidAcl` (ord=1391 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnIsValidAcl = std::int32_t(CBNT_WINAPI*)(ACL* pAcl);
[[nodiscard]] inline std::expected<TFnIsValidAcl, LoadError> ResolveIsValidAcl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsValidAcl>(s_cache, ModuleName, "IsValidAcl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsValidAcl(ACL* pAcl) noexcept
{
    const auto fn = ResolveIsValidAcl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl);
}
/// @brief Dynamic wrapper for `IsValidRelativeSecurityDescriptor` (ord=1392 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=KERNELBASE.IsValidRelativeSecurityDescriptor).
using TFnIsValidRelativeSecurityDescriptor = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor, std::uint32_t securityDescriptorLength, std::uint32_t requiredInformation);
[[nodiscard]] inline std::expected<TFnIsValidRelativeSecurityDescriptor, LoadError> ResolveIsValidRelativeSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsValidRelativeSecurityDescriptor>(s_cache, ModuleName, "IsValidRelativeSecurityDescriptor");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsValidRelativeSecurityDescriptor(void* pSecurityDescriptor, std::uint32_t securityDescriptorLength, std::uint32_t requiredInformation) noexcept
{
    const auto fn = ResolveIsValidRelativeSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor, securityDescriptorLength, requiredInformation);
}
/// @brief Dynamic wrapper for `IsValidSecurityDescriptor` (ord=1393 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnIsValidSecurityDescriptor = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor);
[[nodiscard]] inline std::expected<TFnIsValidSecurityDescriptor, LoadError> ResolveIsValidSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsValidSecurityDescriptor>(s_cache, ModuleName, "IsValidSecurityDescriptor");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsValidSecurityDescriptor(void* pSecurityDescriptor) noexcept
{
    const auto fn = ResolveIsValidSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor);
}
/// @brief Dynamic wrapper for `IsValidSid` (ord=1394 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnIsValidSid = std::int32_t(CBNT_WINAPI*)(void* pSid);
[[nodiscard]] inline std::expected<TFnIsValidSid, LoadError> ResolveIsValidSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsValidSid>(s_cache, ModuleName, "IsValidSid");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsValidSid(void* pSid) noexcept
{
    const auto fn = ResolveIsValidSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSid);
}
/// @brief Dynamic wrapper for `IsWellKnownSid` (ord=1395 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnIsWellKnownSid = std::int32_t(CBNT_WINAPI*)(void* pSid, std::uint32_t wellKnownSidType);
[[nodiscard]] inline std::expected<TFnIsWellKnownSid, LoadError> ResolveIsWellKnownSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsWellKnownSid>(s_cache, ModuleName, "IsWellKnownSid");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsWellKnownSid(void* pSid, std::uint32_t wellKnownSidType) noexcept
{
    const auto fn = ResolveIsWellKnownSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSid, wellKnownSidType);
}
/// @brief Dynamic wrapper for `LockServiceDatabase` (ord=1396 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnLockServiceDatabase = void*(CBNT_WINAPI*)(SC_HANDLE hSCManager);
[[nodiscard]] inline std::expected<TFnLockServiceDatabase, LoadError> ResolveLockServiceDatabase() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLockServiceDatabase>(s_cache, ModuleName, "LockServiceDatabase");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeLockServiceDatabase(SC_HANDLE hSCManager) noexcept
{
    const auto fn = ResolveLockServiceDatabase();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager);
}
/// @brief Verified Build 26340 stub calling `SetLastError(ERROR_NOT_SUPPORTED)` (RVA 0x5B780). (ord=1397 | minBuild=26340 | abi=manual_oracle_verified)
using TFnLogoffSecondaryUserFromSessionW = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnLogoffSecondaryUserFromSessionW, LoadError> ResolveLogoffSecondaryUserFromSessionW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLogoffSecondaryUserFromSessionW>(s_cache, ModuleName, "LogoffSecondaryUserFromSessionW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLogoffSecondaryUserFromSessionW() noexcept
{
    const auto fn = ResolveLogoffSecondaryUserFromSessionW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Verified Build 26340 0-arg export (RVA 0x5B800). (ord=1398 | minBuild=26340 | abi=manual_oracle_verified)
using TFnLogonSecondaryUserIntoSessionW = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnLogonSecondaryUserIntoSessionW, LoadError> ResolveLogonSecondaryUserIntoSessionW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLogonSecondaryUserIntoSessionW>(s_cache, ModuleName, "LogonSecondaryUserIntoSessionW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLogonSecondaryUserIntoSessionW() noexcept
{
    const auto fn = ResolveLogonSecondaryUserIntoSessionW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `LogonUserA` (ord=1399 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnLogonUserA = std::int32_t(CBNT_WINAPI*)(const char* username, const char* domain, const char* password, std::uint32_t dwLogonType, std::uint32_t dwLogonProvider, HANDLE* phToken);
[[nodiscard]] inline std::expected<TFnLogonUserA, LoadError> ResolveLogonUserA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLogonUserA>(s_cache, ModuleName, "LogonUserA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLogonUserA(const char* username, const char* domain, const char* password, std::uint32_t dwLogonType, std::uint32_t dwLogonProvider, HANDLE* phToken) noexcept
{
    const auto fn = ResolveLogonUserA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(username, domain, password, dwLogonType, dwLogonProvider, phToken);
}
/// @brief Dynamic wrapper for `LogonUserExA` (ord=1400 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=40B).
using TFnLogonUserExA = std::int32_t(CBNT_WINAPI*)(const char* username, const char* domain, const char* password, std::uint32_t dwLogonType, std::uint32_t dwLogonProvider, HANDLE* phToken, void* ppLogonSid, void* ppProfileBuffer, std::uint32_t* pdwProfileLength, QUOTA_LIMITS* pQuotaLimits);
[[nodiscard]] inline std::expected<TFnLogonUserExA, LoadError> ResolveLogonUserExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLogonUserExA>(s_cache, ModuleName, "LogonUserExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLogonUserExA(const char* username, const char* domain, const char* password, std::uint32_t dwLogonType, std::uint32_t dwLogonProvider, HANDLE* phToken, void* ppLogonSid, void* ppProfileBuffer, std::uint32_t* pdwProfileLength, QUOTA_LIMITS* pQuotaLimits) noexcept
{
    const auto fn = ResolveLogonUserExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(username, domain, password, dwLogonType, dwLogonProvider, phToken, ppLogonSid, ppProfileBuffer, pdwProfileLength, pQuotaLimits);
}
/// @brief Official MicrosoftDocs/win32 SecAuthN/logonuserexexw.md (44B stdcall). (ord=1401 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=44B)
using TFnLogonUserExExW = std::int32_t(CBNT_WINAPI*)(const wchar_t* userName, const wchar_t* domain, const wchar_t* password, std::uint32_t logonType, std::uint32_t logonProvider, void* tokenGroups, HANDLE* outToken, void** outLogonSid, void** outProfileBuffer, std::uint32_t* outProfileLength, void* quotaLimits);
[[nodiscard]] inline std::expected<TFnLogonUserExExW, LoadError> ResolveLogonUserExExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLogonUserExExW>(s_cache, ModuleName, "LogonUserExExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLogonUserExExW(const wchar_t* userName, const wchar_t* domain, const wchar_t* password, std::uint32_t logonType, std::uint32_t logonProvider, void* tokenGroups, HANDLE* outToken, void** outLogonSid, void** outProfileBuffer, std::uint32_t* outProfileLength, void* quotaLimits) noexcept
{
    const auto fn = ResolveLogonUserExExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userName, domain, password, logonType, logonProvider, tokenGroups, outToken, outLogonSid, outProfileBuffer, outProfileLength, quotaLimits);
}
/// @brief Dynamic wrapper for `LogonUserExW` (ord=1402 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=40B).
using TFnLogonUserExW = std::int32_t(CBNT_WINAPI*)(const wchar_t* username, const wchar_t* domain, const wchar_t* password, std::uint32_t dwLogonType, std::uint32_t dwLogonProvider, HANDLE* phToken, void* ppLogonSid, void* ppProfileBuffer, std::uint32_t* pdwProfileLength, QUOTA_LIMITS* pQuotaLimits);
[[nodiscard]] inline std::expected<TFnLogonUserExW, LoadError> ResolveLogonUserExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLogonUserExW>(s_cache, ModuleName, "LogonUserExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLogonUserExW(const wchar_t* username, const wchar_t* domain, const wchar_t* password, std::uint32_t dwLogonType, std::uint32_t dwLogonProvider, HANDLE* phToken, void* ppLogonSid, void* ppProfileBuffer, std::uint32_t* pdwProfileLength, QUOTA_LIMITS* pQuotaLimits) noexcept
{
    const auto fn = ResolveLogonUserExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(username, domain, password, dwLogonType, dwLogonProvider, phToken, ppLogonSid, ppProfileBuffer, pdwProfileLength, pQuotaLimits);
}
/// @brief Dynamic wrapper for `LogonUserW` (ord=1403 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnLogonUserW = std::int32_t(CBNT_WINAPI*)(const wchar_t* username, const wchar_t* domain, const wchar_t* password, std::uint32_t dwLogonType, std::uint32_t dwLogonProvider, HANDLE* phToken);
[[nodiscard]] inline std::expected<TFnLogonUserW, LoadError> ResolveLogonUserW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLogonUserW>(s_cache, ModuleName, "LogonUserW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLogonUserW(const wchar_t* username, const wchar_t* domain, const wchar_t* password, std::uint32_t dwLogonType, std::uint32_t dwLogonProvider, HANDLE* phToken) noexcept
{
    const auto fn = ResolveLogonUserW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(username, domain, password, dwLogonType, dwLogonProvider, phToken);
}
/// @brief Dynamic wrapper for `LookupAccountNameA` (ord=1404 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnLookupAccountNameA = std::int32_t(CBNT_WINAPI*)(const char* systemName, const char* accountName, void* sid, std::uint32_t* cbSid, char* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse);
[[nodiscard]] inline std::expected<TFnLookupAccountNameA, LoadError> ResolveLookupAccountNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupAccountNameA>(s_cache, ModuleName, "LookupAccountNameA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLookupAccountNameA(const char* systemName, const char* accountName, void* sid, std::uint32_t* cbSid, char* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse) noexcept
{
    const auto fn = ResolveLookupAccountNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemName, accountName, sid, cbSid, referencedDomainName, cchReferencedDomainName, peUse);
}
/// @brief Dynamic wrapper for `LookupAccountNameW` (ord=1405 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnLookupAccountNameW = std::int32_t(CBNT_WINAPI*)(const wchar_t* systemName, const wchar_t* accountName, void* sid, std::uint32_t* cbSid, wchar_t* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse);
[[nodiscard]] inline std::expected<TFnLookupAccountNameW, LoadError> ResolveLookupAccountNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupAccountNameW>(s_cache, ModuleName, "LookupAccountNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLookupAccountNameW(const wchar_t* systemName, const wchar_t* accountName, void* sid, std::uint32_t* cbSid, wchar_t* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse) noexcept
{
    const auto fn = ResolveLookupAccountNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemName, accountName, sid, cbSid, referencedDomainName, cchReferencedDomainName, peUse);
}
/// @brief Dynamic wrapper for `LookupAccountSidA` (ord=1406 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnLookupAccountSidA = std::int32_t(CBNT_WINAPI*)(const char* systemName, void* sid, char* name, std::uint32_t* cchName, char* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse);
[[nodiscard]] inline std::expected<TFnLookupAccountSidA, LoadError> ResolveLookupAccountSidA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupAccountSidA>(s_cache, ModuleName, "LookupAccountSidA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLookupAccountSidA(const char* systemName, void* sid, char* name, std::uint32_t* cchName, char* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse) noexcept
{
    const auto fn = ResolveLookupAccountSidA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemName, sid, name, cchName, referencedDomainName, cchReferencedDomainName, peUse);
}
/// @brief Dynamic wrapper for `LookupAccountSidW` (ord=1407 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnLookupAccountSidW = std::int32_t(CBNT_WINAPI*)(const wchar_t* systemName, void* sid, wchar_t* name, std::uint32_t* cchName, wchar_t* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse);
[[nodiscard]] inline std::expected<TFnLookupAccountSidW, LoadError> ResolveLookupAccountSidW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupAccountSidW>(s_cache, ModuleName, "LookupAccountSidW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLookupAccountSidW(const wchar_t* systemName, void* sid, wchar_t* name, std::uint32_t* cchName, wchar_t* referencedDomainName, std::uint32_t* cchReferencedDomainName, void* peUse) noexcept
{
    const auto fn = ResolveLookupAccountSidW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemName, sid, name, cchName, referencedDomainName, cchReferencedDomainName, peUse);
}
/// @brief Dynamic wrapper for `LookupPrivilegeDisplayNameA` (ord=1408 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnLookupPrivilegeDisplayNameA = std::int32_t(CBNT_WINAPI*)(const char* systemName, const char* name, char* displayName, std::uint32_t* cchDisplayName, std::uint32_t* languageId);
[[nodiscard]] inline std::expected<TFnLookupPrivilegeDisplayNameA, LoadError> ResolveLookupPrivilegeDisplayNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupPrivilegeDisplayNameA>(s_cache, ModuleName, "LookupPrivilegeDisplayNameA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLookupPrivilegeDisplayNameA(const char* systemName, const char* name, char* displayName, std::uint32_t* cchDisplayName, std::uint32_t* languageId) noexcept
{
    const auto fn = ResolveLookupPrivilegeDisplayNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemName, name, displayName, cchDisplayName, languageId);
}
/// @brief Dynamic wrapper for `LookupPrivilegeDisplayNameW` (ord=1409 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnLookupPrivilegeDisplayNameW = std::int32_t(CBNT_WINAPI*)(const wchar_t* systemName, const wchar_t* name, wchar_t* displayName, std::uint32_t* cchDisplayName, std::uint32_t* languageId);
[[nodiscard]] inline std::expected<TFnLookupPrivilegeDisplayNameW, LoadError> ResolveLookupPrivilegeDisplayNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupPrivilegeDisplayNameW>(s_cache, ModuleName, "LookupPrivilegeDisplayNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLookupPrivilegeDisplayNameW(const wchar_t* systemName, const wchar_t* name, wchar_t* displayName, std::uint32_t* cchDisplayName, std::uint32_t* languageId) noexcept
{
    const auto fn = ResolveLookupPrivilegeDisplayNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemName, name, displayName, cchDisplayName, languageId);
}
/// @brief Dynamic wrapper for `LookupPrivilegeNameA` (ord=1410 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnLookupPrivilegeNameA = std::int32_t(CBNT_WINAPI*)(const char* systemName, void* luid, char* name, std::uint32_t* cchName);
[[nodiscard]] inline std::expected<TFnLookupPrivilegeNameA, LoadError> ResolveLookupPrivilegeNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupPrivilegeNameA>(s_cache, ModuleName, "LookupPrivilegeNameA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLookupPrivilegeNameA(const char* systemName, void* luid, char* name, std::uint32_t* cchName) noexcept
{
    const auto fn = ResolveLookupPrivilegeNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemName, luid, name, cchName);
}
/// @brief Dynamic wrapper for `LookupPrivilegeNameW` (ord=1411 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnLookupPrivilegeNameW = std::int32_t(CBNT_WINAPI*)(const wchar_t* systemName, void* luid, wchar_t* name, std::uint32_t* cchName);
[[nodiscard]] inline std::expected<TFnLookupPrivilegeNameW, LoadError> ResolveLookupPrivilegeNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupPrivilegeNameW>(s_cache, ModuleName, "LookupPrivilegeNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLookupPrivilegeNameW(const wchar_t* systemName, void* luid, wchar_t* name, std::uint32_t* cchName) noexcept
{
    const auto fn = ResolveLookupPrivilegeNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemName, luid, name, cchName);
}
/// @brief Dynamic wrapper for `LookupPrivilegeValueA` (ord=1412 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLookupPrivilegeValueA = std::int32_t(CBNT_WINAPI*)(const char* systemName, const char* name, LUID* luid);
[[nodiscard]] inline std::expected<TFnLookupPrivilegeValueA, LoadError> ResolveLookupPrivilegeValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupPrivilegeValueA>(s_cache, ModuleName, "LookupPrivilegeValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLookupPrivilegeValueA(const char* systemName, const char* name, LUID* luid) noexcept
{
    const auto fn = ResolveLookupPrivilegeValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemName, name, luid);
}
/// @brief Dynamic wrapper for `LookupPrivilegeValueW` (ord=1413 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLookupPrivilegeValueW = std::int32_t(CBNT_WINAPI*)(const wchar_t* systemName, const wchar_t* name, LUID* luid);
[[nodiscard]] inline std::expected<TFnLookupPrivilegeValueW, LoadError> ResolveLookupPrivilegeValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupPrivilegeValueW>(s_cache, ModuleName, "LookupPrivilegeValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLookupPrivilegeValueW(const wchar_t* systemName, const wchar_t* name, LUID* luid) noexcept
{
    const auto fn = ResolveLookupPrivilegeValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemName, name, luid);
}
/// @brief Dynamic wrapper for `LookupSecurityDescriptorPartsA` (ord=1414 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnLookupSecurityDescriptorPartsA = std::uint32_t(CBNT_WINAPI*)(void* ppOwner, void* ppGroup, std::uint32_t* pcCountOfAccessEntries, void* ppListOfAccessEntries, std::uint32_t* pcCountOfAuditEntries, void* ppListOfAuditEntries, void* pSD);
[[nodiscard]] inline std::expected<TFnLookupSecurityDescriptorPartsA, LoadError> ResolveLookupSecurityDescriptorPartsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupSecurityDescriptorPartsA>(s_cache, ModuleName, "LookupSecurityDescriptorPartsA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeLookupSecurityDescriptorPartsA(void* ppOwner, void* ppGroup, std::uint32_t* pcCountOfAccessEntries, void* ppListOfAccessEntries, std::uint32_t* pcCountOfAuditEntries, void* ppListOfAuditEntries, void* pSD) noexcept
{
    const auto fn = ResolveLookupSecurityDescriptorPartsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppOwner, ppGroup, pcCountOfAccessEntries, ppListOfAccessEntries, pcCountOfAuditEntries, ppListOfAuditEntries, pSD);
}
/// @brief Dynamic wrapper for `LookupSecurityDescriptorPartsW` (ord=1415 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnLookupSecurityDescriptorPartsW = std::uint32_t(CBNT_WINAPI*)(void* ppOwner, void* ppGroup, std::uint32_t* pcCountOfAccessEntries, void* ppListOfAccessEntries, std::uint32_t* pcCountOfAuditEntries, void* ppListOfAuditEntries, void* pSD);
[[nodiscard]] inline std::expected<TFnLookupSecurityDescriptorPartsW, LoadError> ResolveLookupSecurityDescriptorPartsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLookupSecurityDescriptorPartsW>(s_cache, ModuleName, "LookupSecurityDescriptorPartsW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeLookupSecurityDescriptorPartsW(void* ppOwner, void* ppGroup, std::uint32_t* pcCountOfAccessEntries, void* ppListOfAccessEntries, std::uint32_t* pcCountOfAuditEntries, void* ppListOfAuditEntries, void* pSD) noexcept
{
    const auto fn = ResolveLookupSecurityDescriptorPartsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppOwner, ppGroup, pcCountOfAccessEntries, ppListOfAccessEntries, pcCountOfAuditEntries, ppListOfAuditEntries, pSD);
}
/// @brief Dynamic wrapper for `LsaAddAccountRights` (ord=1416 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `LsaAddPrivilegesToAccount` (ord=1417 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnLsaAddPrivilegesToAccount = std::int32_t(CBNT_WINAPI*)(void* accountHandle, PRIVILEGE_SET* privileges);
[[nodiscard]] inline std::expected<TFnLsaAddPrivilegesToAccount, LoadError> ResolveLsaAddPrivilegesToAccount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaAddPrivilegesToAccount>(s_cache, ModuleName, "LsaAddPrivilegesToAccount");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaAddPrivilegesToAccount(void* accountHandle, PRIVILEGE_SET* privileges) noexcept
{
    const auto fn = ResolveLsaAddPrivilegesToAccount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(accountHandle, privileges);
}
/// @brief Dynamic wrapper for `LsaClearAuditLog` (ord=1418 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnLsaClearAuditLog = std::int32_t(CBNT_WINAPI*)(void* policyHandle);
[[nodiscard]] inline std::expected<TFnLsaClearAuditLog, LoadError> ResolveLsaClearAuditLog() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaClearAuditLog>(s_cache, ModuleName, "LsaClearAuditLog");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaClearAuditLog(void* policyHandle) noexcept
{
    const auto fn = ResolveLsaClearAuditLog();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle);
}
/// @brief Dynamic wrapper for `LsaClose` (ord=1419 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `LsaConfigureAutoLogonCredentials` (ord=1420 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnLsaConfigureAutoLogonCredentials = std::intptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnLsaConfigureAutoLogonCredentials, LoadError> ResolveLsaConfigureAutoLogonCredentials() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaConfigureAutoLogonCredentials>(s_cache, ModuleName, "LsaConfigureAutoLogonCredentials");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeLsaConfigureAutoLogonCredentials() noexcept
{
    const auto fn = ResolveLsaConfigureAutoLogonCredentials();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `LsaCreateAccount` (ord=1421 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaCreateAccount = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* accountSid, std::uint32_t desiredAccess, void** accountHandle);
[[nodiscard]] inline std::expected<TFnLsaCreateAccount, LoadError> ResolveLsaCreateAccount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaCreateAccount>(s_cache, ModuleName, "LsaCreateAccount");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaCreateAccount(void* policyHandle, void* accountSid, std::uint32_t desiredAccess, void** accountHandle) noexcept
{
    const auto fn = ResolveLsaCreateAccount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, accountSid, desiredAccess, accountHandle);
}
/// @brief Dynamic wrapper for `LsaCreateSecret` (ord=1422 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `LsaCreateTrustedDomain` (ord=1423 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaCreateTrustedDomain = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* trustedDomainInformation, std::uint32_t desiredAccess, void** trustedDomainHandle);
[[nodiscard]] inline std::expected<TFnLsaCreateTrustedDomain, LoadError> ResolveLsaCreateTrustedDomain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaCreateTrustedDomain>(s_cache, ModuleName, "LsaCreateTrustedDomain");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaCreateTrustedDomain(void* policyHandle, void* trustedDomainInformation, std::uint32_t desiredAccess, void** trustedDomainHandle) noexcept
{
    const auto fn = ResolveLsaCreateTrustedDomain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, trustedDomainInformation, desiredAccess, trustedDomainHandle);
}
/// @brief Dynamic wrapper for `LsaCreateTrustedDomainEx` (ord=1424 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnLsaCreateTrustedDomainEx = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* trustedDomainInformation, void* authenticationInformation, std::uint32_t desiredAccess, void** trustedDomainHandle);
[[nodiscard]] inline std::expected<TFnLsaCreateTrustedDomainEx, LoadError> ResolveLsaCreateTrustedDomainEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaCreateTrustedDomainEx>(s_cache, ModuleName, "LsaCreateTrustedDomainEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaCreateTrustedDomainEx(void* policyHandle, void* trustedDomainInformation, void* authenticationInformation, std::uint32_t desiredAccess, void** trustedDomainHandle) noexcept
{
    const auto fn = ResolveLsaCreateTrustedDomainEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, trustedDomainInformation, authenticationInformation, desiredAccess, trustedDomainHandle);
}
/// @brief Dynamic wrapper for `LsaDelete` (ord=1425 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `LsaDeleteTrustedDomain` (ord=1426 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnLsaDeleteTrustedDomain = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* trustedDomainSid);
[[nodiscard]] inline std::expected<TFnLsaDeleteTrustedDomain, LoadError> ResolveLsaDeleteTrustedDomain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaDeleteTrustedDomain>(s_cache, ModuleName, "LsaDeleteTrustedDomain");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaDeleteTrustedDomain(void* policyHandle, void* trustedDomainSid) noexcept
{
    const auto fn = ResolveLsaDeleteTrustedDomain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, trustedDomainSid);
}
/// @brief LSA ARSO RPC client stub (NdrClientCall3, 4B stdcall). (ord=1427 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnLsaDisableUserArso = std::int32_t(CBNT_WINAPI*)(const void* userSid);
[[nodiscard]] inline std::expected<TFnLsaDisableUserArso, LoadError> ResolveLsaDisableUserArso() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaDisableUserArso>(s_cache, ModuleName, "LsaDisableUserArso");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaDisableUserArso(const void* userSid) noexcept
{
    const auto fn = ResolveLsaDisableUserArso();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userSid);
}
/// @brief LSA ARSO RPC client stub (NdrClientCall3, 4B stdcall). (ord=1428 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnLsaEnableUserArso = std::int32_t(CBNT_WINAPI*)(const void* userSid);
[[nodiscard]] inline std::expected<TFnLsaEnableUserArso, LoadError> ResolveLsaEnableUserArso() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaEnableUserArso>(s_cache, ModuleName, "LsaEnableUserArso");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaEnableUserArso(const void* userSid) noexcept
{
    const auto fn = ResolveLsaEnableUserArso();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userSid);
}
/// @brief Dynamic wrapper for `LsaEnumerateAccountRights` (ord=1429 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `LsaEnumerateAccounts` (ord=1430 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnLsaEnumerateAccounts = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* enumerationContext, void** buffer, std::uint32_t preferedMaximumLength, std::uint32_t* countReturned);
[[nodiscard]] inline std::expected<TFnLsaEnumerateAccounts, LoadError> ResolveLsaEnumerateAccounts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaEnumerateAccounts>(s_cache, ModuleName, "LsaEnumerateAccounts");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaEnumerateAccounts(void* policyHandle, void* enumerationContext, void** buffer, std::uint32_t preferedMaximumLength, std::uint32_t* countReturned) noexcept
{
    const auto fn = ResolveLsaEnumerateAccounts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, enumerationContext, buffer, preferedMaximumLength, countReturned);
}
/// @brief Dynamic wrapper for `LsaEnumerateAccountsWithUserRight` (ord=1431 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `LsaEnumeratePrivileges` (ord=1432 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnLsaEnumeratePrivileges = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* enumerationContext, void** buffer, std::uint32_t preferedMaximumLength, std::uint32_t* countReturned);
[[nodiscard]] inline std::expected<TFnLsaEnumeratePrivileges, LoadError> ResolveLsaEnumeratePrivileges() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaEnumeratePrivileges>(s_cache, ModuleName, "LsaEnumeratePrivileges");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaEnumeratePrivileges(void* policyHandle, void* enumerationContext, void** buffer, std::uint32_t preferedMaximumLength, std::uint32_t* countReturned) noexcept
{
    const auto fn = ResolveLsaEnumeratePrivileges();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, enumerationContext, buffer, preferedMaximumLength, countReturned);
}
/// @brief Dynamic wrapper for `LsaEnumeratePrivilegesOfAccount` (ord=1433 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnLsaEnumeratePrivilegesOfAccount = std::int32_t(CBNT_WINAPI*)(void* accountHandle, void* privileges);
[[nodiscard]] inline std::expected<TFnLsaEnumeratePrivilegesOfAccount, LoadError> ResolveLsaEnumeratePrivilegesOfAccount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaEnumeratePrivilegesOfAccount>(s_cache, ModuleName, "LsaEnumeratePrivilegesOfAccount");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaEnumeratePrivilegesOfAccount(void* accountHandle, void* privileges) noexcept
{
    const auto fn = ResolveLsaEnumeratePrivilegesOfAccount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(accountHandle, privileges);
}
/// @brief Dynamic wrapper for `LsaEnumerateTrustedDomains` (ord=1434 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnLsaEnumerateTrustedDomains = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* enumerationContext, void** buffer, std::uint32_t preferedMaximumLength, std::uint32_t* countReturned);
[[nodiscard]] inline std::expected<TFnLsaEnumerateTrustedDomains, LoadError> ResolveLsaEnumerateTrustedDomains() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaEnumerateTrustedDomains>(s_cache, ModuleName, "LsaEnumerateTrustedDomains");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaEnumerateTrustedDomains(void* policyHandle, void* enumerationContext, void** buffer, std::uint32_t preferedMaximumLength, std::uint32_t* countReturned) noexcept
{
    const auto fn = ResolveLsaEnumerateTrustedDomains();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, enumerationContext, buffer, preferedMaximumLength, countReturned);
}
/// @brief Dynamic wrapper for `LsaEnumerateTrustedDomainsEx` (ord=1435 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnLsaEnumerateTrustedDomainsEx = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* enumerationContext, void** buffer, std::uint32_t preferedMaximumLength, std::uint32_t* countReturned);
[[nodiscard]] inline std::expected<TFnLsaEnumerateTrustedDomainsEx, LoadError> ResolveLsaEnumerateTrustedDomainsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaEnumerateTrustedDomainsEx>(s_cache, ModuleName, "LsaEnumerateTrustedDomainsEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaEnumerateTrustedDomainsEx(void* policyHandle, void* enumerationContext, void** buffer, std::uint32_t preferedMaximumLength, std::uint32_t* countReturned) noexcept
{
    const auto fn = ResolveLsaEnumerateTrustedDomainsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, enumerationContext, buffer, preferedMaximumLength, countReturned);
}
/// @brief Dynamic wrapper for `LsaFreeMemory` (ord=1436 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `LsaGetAppliedCAPIDs` (ord=1437 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnLsaGetAppliedCAPIDs = std::int32_t(CBNT_WINAPI*)(void* systemName, void** CAPIDs, std::uint32_t* CAPIDCount);
[[nodiscard]] inline std::expected<TFnLsaGetAppliedCAPIDs, LoadError> ResolveLsaGetAppliedCAPIDs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaGetAppliedCAPIDs>(s_cache, ModuleName, "LsaGetAppliedCAPIDs");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaGetAppliedCAPIDs(void* systemName, void** CAPIDs, std::uint32_t* CAPIDCount) noexcept
{
    const auto fn = ResolveLsaGetAppliedCAPIDs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemName, CAPIDs, CAPIDCount);
}
/// @brief Dynamic wrapper for `LsaGetDeviceRegistrationInfo` (ord=1438 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnLsaGetDeviceRegistrationInfo = std::int32_t(CBNT_WINAPI*)(void* registrationInfo);
[[nodiscard]] inline std::expected<TFnLsaGetDeviceRegistrationInfo, LoadError> ResolveLsaGetDeviceRegistrationInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaGetDeviceRegistrationInfo>(s_cache, ModuleName, "LsaGetDeviceRegistrationInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaGetDeviceRegistrationInfo(void* registrationInfo) noexcept
{
    const auto fn = ResolveLsaGetDeviceRegistrationInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(registrationInfo);
}
/// @brief Dynamic wrapper for `LsaGetQuotasForAccount` (ord=1439 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnLsaGetQuotasForAccount = std::int32_t(CBNT_WINAPI*)(void* accountHandle, QUOTA_LIMITS* quotaLimits);
[[nodiscard]] inline std::expected<TFnLsaGetQuotasForAccount, LoadError> ResolveLsaGetQuotasForAccount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaGetQuotasForAccount>(s_cache, ModuleName, "LsaGetQuotasForAccount");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaGetQuotasForAccount(void* accountHandle, QUOTA_LIMITS* quotaLimits) noexcept
{
    const auto fn = ResolveLsaGetQuotasForAccount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(accountHandle, quotaLimits);
}
/// @brief Dynamic wrapper for `LsaGetRemoteUserName` (ord=1440 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnLsaGetRemoteUserName = std::int32_t(CBNT_WINAPI*)(void* systemName, void* userName, void* domainName);
[[nodiscard]] inline std::expected<TFnLsaGetRemoteUserName, LoadError> ResolveLsaGetRemoteUserName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaGetRemoteUserName>(s_cache, ModuleName, "LsaGetRemoteUserName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaGetRemoteUserName(void* systemName, void* userName, void* domainName) noexcept
{
    const auto fn = ResolveLsaGetRemoteUserName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemName, userName, domainName);
}
/// @brief Dynamic wrapper for `LsaGetSystemAccessAccount` (ord=1441 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnLsaGetSystemAccessAccount = std::int32_t(CBNT_WINAPI*)(void* accountHandle, std::uint32_t* systemAccess);
[[nodiscard]] inline std::expected<TFnLsaGetSystemAccessAccount, LoadError> ResolveLsaGetSystemAccessAccount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaGetSystemAccessAccount>(s_cache, ModuleName, "LsaGetSystemAccessAccount");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaGetSystemAccessAccount(void* accountHandle, std::uint32_t* systemAccess) noexcept
{
    const auto fn = ResolveLsaGetSystemAccessAccount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(accountHandle, systemAccess);
}
/// @brief Dynamic wrapper for `LsaGetUserName` (ord=1442 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnLsaGetUserName = std::int32_t(CBNT_WINAPI*)(void* userName, void* domainName);
[[nodiscard]] inline std::expected<TFnLsaGetUserName, LoadError> ResolveLsaGetUserName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaGetUserName>(s_cache, ModuleName, "LsaGetUserName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaGetUserName(void* userName, void* domainName) noexcept
{
    const auto fn = ResolveLsaGetUserName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userName, domainName);
}
/// @brief Dynamic wrapper for `LsaICLookupNames` (ord=1443 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=40B).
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
/// @brief Dynamic wrapper for `LsaICLookupNamesWithCreds` (ord=1444 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=48B).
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
/// @brief Dynamic wrapper for `LsaICLookupSids` (ord=1445 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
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
/// @brief Dynamic wrapper for `LsaICLookupSidsWithCreds` (ord=1446 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=48B).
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
/// @brief Dynamic wrapper for `LsaInvokeTrustScanner` (ord=1447 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnLsaInvokeTrustScanner = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, wchar_t* contextValue2, std::int32_t value, wchar_t* contextValue3);
[[nodiscard]] inline std::expected<TFnLsaInvokeTrustScanner, LoadError> ResolveLsaInvokeTrustScanner() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaInvokeTrustScanner>(s_cache, ModuleName, "LsaInvokeTrustScanner");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeLsaInvokeTrustScanner(std::uintptr_t contextValue, wchar_t* contextValue2, std::int32_t value, wchar_t* contextValue3) noexcept
{
    const auto fn = ResolveLsaInvokeTrustScanner();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, value, contextValue3);
}
/// @brief Dynamic wrapper for `LsaIsUserArsoAllowed` (ord=1448 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnLsaIsUserArsoAllowed = std::intptr_t(CBNT_WINAPI*)(std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnLsaIsUserArsoAllowed, LoadError> ResolveLsaIsUserArsoAllowed() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaIsUserArsoAllowed>(s_cache, ModuleName, "LsaIsUserArsoAllowed");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeLsaIsUserArsoAllowed(std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveLsaIsUserArsoAllowed();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue);
}
/// @brief Dynamic wrapper for `LsaIsUserArsoEnabled` (ord=1449 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnLsaIsUserArsoEnabled = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnLsaIsUserArsoEnabled, LoadError> ResolveLsaIsUserArsoEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaIsUserArsoEnabled>(s_cache, ModuleName, "LsaIsUserArsoEnabled");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeLsaIsUserArsoEnabled(std::uintptr_t contextValue, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveLsaIsUserArsoEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outValue);
}
/// @brief Dynamic wrapper for `LsaLookupNames` (ord=1450 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnLsaLookupNames = std::int32_t(CBNT_WINAPI*)(void* policyHandle, std::uint32_t count, void* names, void* referencedDomains, void* sids);
[[nodiscard]] inline std::expected<TFnLsaLookupNames, LoadError> ResolveLsaLookupNames() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaLookupNames>(s_cache, ModuleName, "LsaLookupNames");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaLookupNames(void* policyHandle, std::uint32_t count, void* names, void* referencedDomains, void* sids) noexcept
{
    const auto fn = ResolveLsaLookupNames();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, count, names, referencedDomains, sids);
}
/// @brief Dynamic wrapper for `LsaLookupNames2` (ord=1451 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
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
/// @brief Dynamic wrapper for `LsaLookupPrivilegeDisplayName` (ord=1452 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaLookupPrivilegeDisplayName = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* name, void* displayName, std::int16_t* languageReturned);
[[nodiscard]] inline std::expected<TFnLsaLookupPrivilegeDisplayName, LoadError> ResolveLsaLookupPrivilegeDisplayName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaLookupPrivilegeDisplayName>(s_cache, ModuleName, "LsaLookupPrivilegeDisplayName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaLookupPrivilegeDisplayName(void* policyHandle, void* name, void* displayName, std::int16_t* languageReturned) noexcept
{
    const auto fn = ResolveLsaLookupPrivilegeDisplayName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, name, displayName, languageReturned);
}
/// @brief Dynamic wrapper for `LsaLookupPrivilegeName` (ord=1453 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaLookupPrivilegeName = std::int32_t(CBNT_WINAPI*)(void* policyHandle, LUID* value, void* name);
[[nodiscard]] inline std::expected<TFnLsaLookupPrivilegeName, LoadError> ResolveLsaLookupPrivilegeName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaLookupPrivilegeName>(s_cache, ModuleName, "LsaLookupPrivilegeName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaLookupPrivilegeName(void* policyHandle, LUID* value, void* name) noexcept
{
    const auto fn = ResolveLsaLookupPrivilegeName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, value, name);
}
/// @brief Dynamic wrapper for `LsaLookupPrivilegeValue` (ord=1454 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaLookupPrivilegeValue = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* name, LUID* value);
[[nodiscard]] inline std::expected<TFnLsaLookupPrivilegeValue, LoadError> ResolveLsaLookupPrivilegeValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaLookupPrivilegeValue>(s_cache, ModuleName, "LsaLookupPrivilegeValue");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaLookupPrivilegeValue(void* policyHandle, void* name, LUID* value) noexcept
{
    const auto fn = ResolveLsaLookupPrivilegeValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, name, value);
}
/// @brief Dynamic wrapper for `LsaLookupSids` (ord=1455 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `LsaLookupSids2` (ord=1456 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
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
/// @brief Dynamic wrapper for `LsaManageSidNameMapping` (ord=1457 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnLsaManageSidNameMapping = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uintptr_t contextValue, void* context);
[[nodiscard]] inline std::expected<TFnLsaManageSidNameMapping, LoadError> ResolveLsaManageSidNameMapping() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaManageSidNameMapping>(s_cache, ModuleName, "LsaManageSidNameMapping");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaManageSidNameMapping(std::uint32_t flags, std::uintptr_t contextValue, void* context) noexcept
{
    const auto fn = ResolveLsaManageSidNameMapping();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, contextValue, context);
}
/// @brief Dynamic wrapper for `LsaNtStatusToWinError` (ord=1458 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnLsaNtStatusToWinError = std::uint32_t(CBNT_WINAPI*)(std::int32_t status);
[[nodiscard]] inline std::expected<TFnLsaNtStatusToWinError, LoadError> ResolveLsaNtStatusToWinError() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaNtStatusToWinError>(s_cache, ModuleName, "LsaNtStatusToWinError");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeLsaNtStatusToWinError(std::int32_t status) noexcept
{
    const auto fn = ResolveLsaNtStatusToWinError();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(status);
}
/// @brief Dynamic wrapper for `LsaOpenAccount` (ord=1459 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaOpenAccount = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* accountSid, std::uint32_t desiredAccess, void** accountHandle);
[[nodiscard]] inline std::expected<TFnLsaOpenAccount, LoadError> ResolveLsaOpenAccount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaOpenAccount>(s_cache, ModuleName, "LsaOpenAccount");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaOpenAccount(void* policyHandle, void* accountSid, std::uint32_t desiredAccess, void** accountHandle) noexcept
{
    const auto fn = ResolveLsaOpenAccount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, accountSid, desiredAccess, accountHandle);
}
/// @brief Dynamic wrapper for `LsaOpenPolicy` (ord=1460 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `LsaOpenPolicySce` (ord=1461 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaOpenPolicySce = std::int32_t(CBNT_WINAPI*)(void* systemName, void* objectAttributes, std::uint32_t desiredAccess, void** policyHandle);
[[nodiscard]] inline std::expected<TFnLsaOpenPolicySce, LoadError> ResolveLsaOpenPolicySce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaOpenPolicySce>(s_cache, ModuleName, "LsaOpenPolicySce");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaOpenPolicySce(void* systemName, void* objectAttributes, std::uint32_t desiredAccess, void** policyHandle) noexcept
{
    const auto fn = ResolveLsaOpenPolicySce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemName, objectAttributes, desiredAccess, policyHandle);
}
/// @brief Dynamic wrapper for `LsaOpenSecret` (ord=1462 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `LsaOpenTrustedDomain` (ord=1463 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaOpenTrustedDomain = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* trustedDomainSid, std::uint32_t desiredAccess, void** trustedDomainHandle);
[[nodiscard]] inline std::expected<TFnLsaOpenTrustedDomain, LoadError> ResolveLsaOpenTrustedDomain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaOpenTrustedDomain>(s_cache, ModuleName, "LsaOpenTrustedDomain");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaOpenTrustedDomain(void* policyHandle, void* trustedDomainSid, std::uint32_t desiredAccess, void** trustedDomainHandle) noexcept
{
    const auto fn = ResolveLsaOpenTrustedDomain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, trustedDomainSid, desiredAccess, trustedDomainHandle);
}
/// @brief Dynamic wrapper for `LsaOpenTrustedDomainByName` (ord=1464 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaOpenTrustedDomainByName = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* trustedDomainName, std::uint32_t desiredAccess, void** trustedDomainHandle);
[[nodiscard]] inline std::expected<TFnLsaOpenTrustedDomainByName, LoadError> ResolveLsaOpenTrustedDomainByName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaOpenTrustedDomainByName>(s_cache, ModuleName, "LsaOpenTrustedDomainByName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaOpenTrustedDomainByName(void* policyHandle, void* trustedDomainName, std::uint32_t desiredAccess, void** trustedDomainHandle) noexcept
{
    const auto fn = ResolveLsaOpenTrustedDomainByName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, trustedDomainName, desiredAccess, trustedDomainHandle);
}
/// @brief LSA profile cleanup RPC client stub (NdrClientCall3, 4B stdcall). (ord=1465 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnLsaProfileDeleted = std::int32_t(CBNT_WINAPI*)(const void* userSid);
[[nodiscard]] inline std::expected<TFnLsaProfileDeleted, LoadError> ResolveLsaProfileDeleted() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaProfileDeleted>(s_cache, ModuleName, "LsaProfileDeleted");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaProfileDeleted(const void* userSid) noexcept
{
    const auto fn = ResolveLsaProfileDeleted();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userSid);
}
/// @brief Dynamic wrapper for `LsaPurgeLocalSystemAccessTable` (ord=1466 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnLsaPurgeLocalSystemAccessTable = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnLsaPurgeLocalSystemAccessTable, LoadError> ResolveLsaPurgeLocalSystemAccessTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaPurgeLocalSystemAccessTable>(s_cache, ModuleName, "LsaPurgeLocalSystemAccessTable");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaPurgeLocalSystemAccessTable() noexcept
{
    const auto fn = ResolveLsaPurgeLocalSystemAccessTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `LsaQueryCAPs` (ord=1467 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnLsaQueryCAPs = std::int32_t(CBNT_WINAPI*)(void* CAPIDs, std::uint32_t CAPIDCount, void* CAPs, std::uint32_t* CAPCount);
[[nodiscard]] inline std::expected<TFnLsaQueryCAPs, LoadError> ResolveLsaQueryCAPs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaQueryCAPs>(s_cache, ModuleName, "LsaQueryCAPs");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaQueryCAPs(void* CAPIDs, std::uint32_t CAPIDCount, void* CAPs, std::uint32_t* CAPCount) noexcept
{
    const auto fn = ResolveLsaQueryCAPs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(CAPIDs, CAPIDCount, CAPs, CAPCount);
}
/// @brief Dynamic wrapper for `LsaQueryDomainInformationPolicy` (ord=1468 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaQueryDomainInformationPolicy = std::int32_t(CBNT_WINAPI*)(void* policyHandle, std::uint32_t informationClass, void** buffer);
[[nodiscard]] inline std::expected<TFnLsaQueryDomainInformationPolicy, LoadError> ResolveLsaQueryDomainInformationPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaQueryDomainInformationPolicy>(s_cache, ModuleName, "LsaQueryDomainInformationPolicy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaQueryDomainInformationPolicy(void* policyHandle, std::uint32_t informationClass, void** buffer) noexcept
{
    const auto fn = ResolveLsaQueryDomainInformationPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, informationClass, buffer);
}
/// @brief Dynamic wrapper for `LsaQueryForestTrustInformation` (ord=1469 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaQueryForestTrustInformation = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* trustedDomainName, void* forestTrustInfo);
[[nodiscard]] inline std::expected<TFnLsaQueryForestTrustInformation, LoadError> ResolveLsaQueryForestTrustInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaQueryForestTrustInformation>(s_cache, ModuleName, "LsaQueryForestTrustInformation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaQueryForestTrustInformation(void* policyHandle, void* trustedDomainName, void* forestTrustInfo) noexcept
{
    const auto fn = ResolveLsaQueryForestTrustInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, trustedDomainName, forestTrustInfo);
}
/// @brief Dynamic wrapper for `LsaQueryForestTrustInformation2` (ord=1470 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaQueryForestTrustInformation2 = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* trustedDomainName, std::uint32_t highestRecordType, void* forestTrustInfo);
[[nodiscard]] inline std::expected<TFnLsaQueryForestTrustInformation2, LoadError> ResolveLsaQueryForestTrustInformation2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaQueryForestTrustInformation2>(s_cache, ModuleName, "LsaQueryForestTrustInformation2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaQueryForestTrustInformation2(void* policyHandle, void* trustedDomainName, std::uint32_t highestRecordType, void* forestTrustInfo) noexcept
{
    const auto fn = ResolveLsaQueryForestTrustInformation2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, trustedDomainName, highestRecordType, forestTrustInfo);
}
/// @brief Dynamic wrapper for `LsaQueryInfoTrustedDomain` (ord=1471 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaQueryInfoTrustedDomain = std::int32_t(CBNT_WINAPI*)(void* trustedDomainHandle, std::uint32_t informationClass, void** buffer);
[[nodiscard]] inline std::expected<TFnLsaQueryInfoTrustedDomain, LoadError> ResolveLsaQueryInfoTrustedDomain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaQueryInfoTrustedDomain>(s_cache, ModuleName, "LsaQueryInfoTrustedDomain");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaQueryInfoTrustedDomain(void* trustedDomainHandle, std::uint32_t informationClass, void** buffer) noexcept
{
    const auto fn = ResolveLsaQueryInfoTrustedDomain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(trustedDomainHandle, informationClass, buffer);
}
/// @brief Dynamic wrapper for `LsaQueryInformationPolicy` (ord=1472 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `LsaQueryLocalSystemAccess` (ord=1473 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnLsaQueryLocalSystemAccess = std::int32_t(CBNT_WINAPI*)(void* accountSid, std::uint32_t* systemAccessLocal);
[[nodiscard]] inline std::expected<TFnLsaQueryLocalSystemAccess, LoadError> ResolveLsaQueryLocalSystemAccess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaQueryLocalSystemAccess>(s_cache, ModuleName, "LsaQueryLocalSystemAccess");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaQueryLocalSystemAccess(void* accountSid, std::uint32_t* systemAccessLocal) noexcept
{
    const auto fn = ResolveLsaQueryLocalSystemAccess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(accountSid, systemAccessLocal);
}
/// @brief Dynamic wrapper for `LsaQueryLocalSystemAccessAll` (ord=1474 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnLsaQueryLocalSystemAccessAll = std::int32_t(CBNT_WINAPI*)(void* ppLocalAccessRightAssignments);
[[nodiscard]] inline std::expected<TFnLsaQueryLocalSystemAccessAll, LoadError> ResolveLsaQueryLocalSystemAccessAll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaQueryLocalSystemAccessAll>(s_cache, ModuleName, "LsaQueryLocalSystemAccessAll");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaQueryLocalSystemAccessAll(void* ppLocalAccessRightAssignments) noexcept
{
    const auto fn = ResolveLsaQueryLocalSystemAccessAll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppLocalAccessRightAssignments);
}
/// @brief Dynamic wrapper for `LsaQuerySecret` (ord=1475 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `LsaQuerySecurityObject` (ord=1476 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaQuerySecurityObject = std::int32_t(CBNT_WINAPI*)(void* objectHandle, std::uint32_t securityInformation, void** securityDescriptor);
[[nodiscard]] inline std::expected<TFnLsaQuerySecurityObject, LoadError> ResolveLsaQuerySecurityObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaQuerySecurityObject>(s_cache, ModuleName, "LsaQuerySecurityObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaQuerySecurityObject(void* objectHandle, std::uint32_t securityInformation, void** securityDescriptor) noexcept
{
    const auto fn = ResolveLsaQuerySecurityObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, securityInformation, securityDescriptor);
}
/// @brief Dynamic wrapper for `LsaQueryTrustedDomainInfo` (ord=1477 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaQueryTrustedDomainInfo = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* trustedDomainSid, std::uint32_t informationClass, void** buffer);
[[nodiscard]] inline std::expected<TFnLsaQueryTrustedDomainInfo, LoadError> ResolveLsaQueryTrustedDomainInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaQueryTrustedDomainInfo>(s_cache, ModuleName, "LsaQueryTrustedDomainInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaQueryTrustedDomainInfo(void* policyHandle, void* trustedDomainSid, std::uint32_t informationClass, void** buffer) noexcept
{
    const auto fn = ResolveLsaQueryTrustedDomainInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, trustedDomainSid, informationClass, buffer);
}
/// @brief Dynamic wrapper for `LsaQueryTrustedDomainInfoByName` (ord=1478 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaQueryTrustedDomainInfoByName = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* trustedDomainName, std::uint32_t informationClass, void** buffer);
[[nodiscard]] inline std::expected<TFnLsaQueryTrustedDomainInfoByName, LoadError> ResolveLsaQueryTrustedDomainInfoByName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaQueryTrustedDomainInfoByName>(s_cache, ModuleName, "LsaQueryTrustedDomainInfoByName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaQueryTrustedDomainInfoByName(void* policyHandle, void* trustedDomainName, std::uint32_t informationClass, void** buffer) noexcept
{
    const auto fn = ResolveLsaQueryTrustedDomainInfoByName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, trustedDomainName, informationClass, buffer);
}
/// @brief Dynamic wrapper for `LsaRemoveAccountRights` (ord=1479 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `LsaRemovePrivilegesFromAccount` (ord=1480 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaRemovePrivilegesFromAccount = std::int32_t(CBNT_WINAPI*)(void* accountHandle, std::uint8_t allPrivileges, PRIVILEGE_SET* privileges);
[[nodiscard]] inline std::expected<TFnLsaRemovePrivilegesFromAccount, LoadError> ResolveLsaRemovePrivilegesFromAccount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaRemovePrivilegesFromAccount>(s_cache, ModuleName, "LsaRemovePrivilegesFromAccount");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaRemovePrivilegesFromAccount(void* accountHandle, std::uint8_t allPrivileges, PRIVILEGE_SET* privileges) noexcept
{
    const auto fn = ResolveLsaRemovePrivilegesFromAccount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(accountHandle, allPrivileges, privileges);
}
/// @brief Dynamic wrapper for `LsaRetrievePrivateData` (ord=1481 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `LsaSetCAPs` (ord=1482 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaSetCAPs = std::int32_t(CBNT_WINAPI*)(void* CAPDNs, std::uint32_t CAPDNCount, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnLsaSetCAPs, LoadError> ResolveLsaSetCAPs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaSetCAPs>(s_cache, ModuleName, "LsaSetCAPs");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaSetCAPs(void* CAPDNs, std::uint32_t CAPDNCount, std::uint32_t flags) noexcept
{
    const auto fn = ResolveLsaSetCAPs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(CAPDNs, CAPDNCount, flags);
}
/// @brief Dynamic wrapper for `LsaSetDomainInformationPolicy` (ord=1483 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaSetDomainInformationPolicy = std::int32_t(CBNT_WINAPI*)(void* policyHandle, std::uint32_t informationClass, void* buffer);
[[nodiscard]] inline std::expected<TFnLsaSetDomainInformationPolicy, LoadError> ResolveLsaSetDomainInformationPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaSetDomainInformationPolicy>(s_cache, ModuleName, "LsaSetDomainInformationPolicy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaSetDomainInformationPolicy(void* policyHandle, std::uint32_t informationClass, void* buffer) noexcept
{
    const auto fn = ResolveLsaSetDomainInformationPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, informationClass, buffer);
}
/// @brief Dynamic wrapper for `LsaSetForestTrustInformation` (ord=1484 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnLsaSetForestTrustInformation = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* trustedDomainName, void* forestTrustInfo, std::uint8_t checkOnly, void* collisionInfo);
[[nodiscard]] inline std::expected<TFnLsaSetForestTrustInformation, LoadError> ResolveLsaSetForestTrustInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaSetForestTrustInformation>(s_cache, ModuleName, "LsaSetForestTrustInformation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaSetForestTrustInformation(void* policyHandle, void* trustedDomainName, void* forestTrustInfo, std::uint8_t checkOnly, void* collisionInfo) noexcept
{
    const auto fn = ResolveLsaSetForestTrustInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, trustedDomainName, forestTrustInfo, checkOnly, collisionInfo);
}
/// @brief Dynamic wrapper for `LsaSetForestTrustInformation2` (ord=1485 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnLsaSetForestTrustInformation2 = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* trustedDomainName, std::uint32_t highestRecordType, void* forestTrustInfo, std::uint8_t checkOnly, void* collisionInfo);
[[nodiscard]] inline std::expected<TFnLsaSetForestTrustInformation2, LoadError> ResolveLsaSetForestTrustInformation2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaSetForestTrustInformation2>(s_cache, ModuleName, "LsaSetForestTrustInformation2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaSetForestTrustInformation2(void* policyHandle, void* trustedDomainName, std::uint32_t highestRecordType, void* forestTrustInfo, std::uint8_t checkOnly, void* collisionInfo) noexcept
{
    const auto fn = ResolveLsaSetForestTrustInformation2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, trustedDomainName, highestRecordType, forestTrustInfo, checkOnly, collisionInfo);
}
/// @brief Dynamic wrapper for `LsaSetInformationPolicy` (ord=1486 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `LsaSetInformationTrustedDomain` (ord=1487 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaSetInformationTrustedDomain = std::int32_t(CBNT_WINAPI*)(void* trustedDomainHandle, std::uint32_t informationClass, void* buffer);
[[nodiscard]] inline std::expected<TFnLsaSetInformationTrustedDomain, LoadError> ResolveLsaSetInformationTrustedDomain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaSetInformationTrustedDomain>(s_cache, ModuleName, "LsaSetInformationTrustedDomain");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaSetInformationTrustedDomain(void* trustedDomainHandle, std::uint32_t informationClass, void* buffer) noexcept
{
    const auto fn = ResolveLsaSetInformationTrustedDomain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(trustedDomainHandle, informationClass, buffer);
}
/// @brief Dynamic wrapper for `LsaSetLocalSystemAccess` (ord=1488 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnLsaSetLocalSystemAccess = std::int32_t(CBNT_WINAPI*)(void* pLocalAccessRightAssignments);
[[nodiscard]] inline std::expected<TFnLsaSetLocalSystemAccess, LoadError> ResolveLsaSetLocalSystemAccess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaSetLocalSystemAccess>(s_cache, ModuleName, "LsaSetLocalSystemAccess");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaSetLocalSystemAccess(void* pLocalAccessRightAssignments) noexcept
{
    const auto fn = ResolveLsaSetLocalSystemAccess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pLocalAccessRightAssignments);
}
/// @brief Dynamic wrapper for `LsaSetQuotasForAccount` (ord=1489 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnLsaSetQuotasForAccount = std::int32_t(CBNT_WINAPI*)(void* accountHandle, QUOTA_LIMITS* quotaLimits);
[[nodiscard]] inline std::expected<TFnLsaSetQuotasForAccount, LoadError> ResolveLsaSetQuotasForAccount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaSetQuotasForAccount>(s_cache, ModuleName, "LsaSetQuotasForAccount");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaSetQuotasForAccount(void* accountHandle, QUOTA_LIMITS* quotaLimits) noexcept
{
    const auto fn = ResolveLsaSetQuotasForAccount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(accountHandle, quotaLimits);
}
/// @brief Dynamic wrapper for `LsaSetSecret` (ord=1490 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `LsaSetSecurityObject` (ord=1491 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnLsaSetSecurityObject = std::int32_t(CBNT_WINAPI*)(void* objectHandle, std::uint32_t securityInformation, void* securityDescriptor);
[[nodiscard]] inline std::expected<TFnLsaSetSecurityObject, LoadError> ResolveLsaSetSecurityObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaSetSecurityObject>(s_cache, ModuleName, "LsaSetSecurityObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaSetSecurityObject(void* objectHandle, std::uint32_t securityInformation, void* securityDescriptor) noexcept
{
    const auto fn = ResolveLsaSetSecurityObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, securityInformation, securityDescriptor);
}
/// @brief Dynamic wrapper for `LsaSetSystemAccessAccount` (ord=1492 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnLsaSetSystemAccessAccount = std::int32_t(CBNT_WINAPI*)(void* accountHandle, std::uint32_t systemAccess);
[[nodiscard]] inline std::expected<TFnLsaSetSystemAccessAccount, LoadError> ResolveLsaSetSystemAccessAccount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaSetSystemAccessAccount>(s_cache, ModuleName, "LsaSetSystemAccessAccount");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaSetSystemAccessAccount(void* accountHandle, std::uint32_t systemAccess) noexcept
{
    const auto fn = ResolveLsaSetSystemAccessAccount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(accountHandle, systemAccess);
}
/// @brief Dynamic wrapper for `LsaSetTrustedDomainInfoByName` (ord=1493 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaSetTrustedDomainInfoByName = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* trustedDomainName, std::uint32_t informationClass, void* buffer);
[[nodiscard]] inline std::expected<TFnLsaSetTrustedDomainInfoByName, LoadError> ResolveLsaSetTrustedDomainInfoByName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaSetTrustedDomainInfoByName>(s_cache, ModuleName, "LsaSetTrustedDomainInfoByName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaSetTrustedDomainInfoByName(void* policyHandle, void* trustedDomainName, std::uint32_t informationClass, void* buffer) noexcept
{
    const auto fn = ResolveLsaSetTrustedDomainInfoByName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, trustedDomainName, informationClass, buffer);
}
/// @brief Dynamic wrapper for `LsaSetTrustedDomainInformation` (ord=1494 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnLsaSetTrustedDomainInformation = std::int32_t(CBNT_WINAPI*)(void* policyHandle, void* trustedDomainSid, std::uint32_t informationClass, void* buffer);
[[nodiscard]] inline std::expected<TFnLsaSetTrustedDomainInformation, LoadError> ResolveLsaSetTrustedDomainInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaSetTrustedDomainInformation>(s_cache, ModuleName, "LsaSetTrustedDomainInformation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaSetTrustedDomainInformation(void* policyHandle, void* trustedDomainSid, std::uint32_t informationClass, void* buffer) noexcept
{
    const auto fn = ResolveLsaSetTrustedDomainInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyHandle, trustedDomainSid, informationClass, buffer);
}
/// @brief Dynamic wrapper for `LsaStorePrivateData` (ord=1495 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief LSA RPC client stub (NdrClientCall3, 4B stdcall). (ord=1496 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnLsaValidateProcUniqueLuid = std::int32_t(CBNT_WINAPI*)(const void* processLuid);
[[nodiscard]] inline std::expected<TFnLsaValidateProcUniqueLuid, LoadError> ResolveLsaValidateProcUniqueLuid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLsaValidateProcUniqueLuid>(s_cache, ModuleName, "LsaValidateProcUniqueLuid");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLsaValidateProcUniqueLuid(const void* processLuid) noexcept
{
    const auto fn = ResolveLsaValidateProcUniqueLuid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processLuid);
}
/// @brief Completes the MD4 digest of the bytes already supplied through MD4Update. Final padding is included internally. Read 16 bytes in context->digest at offset 88. The routine has no status return. (ord=1497 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=4B | fwd=NTDLL.MD4Final)
using TFnMD4Final = void(CBNT_WINAPI*)(Md4Context* context);
[[nodiscard]] inline std::expected<TFnMD4Final, LoadError> ResolveMD4Final() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMD4Final>(s_cache, ModuleName, "MD4Final");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeMD4Final(Md4Context* context) noexcept
{
    const auto fn = ResolveMD4Final();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief Starts a new MD4 stream in the caller's Md4Context. Resets the count to zero and installs the initial chaining words, discarding any partial message. There is no status result. (ord=1498 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=4B | fwd=NTDLL.MD4Init)
using TFnMD4Init = void(CBNT_WINAPI*)(Md4Context* context);
[[nodiscard]] inline std::expected<TFnMD4Init, LoadError> ResolveMD4Init() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMD4Init>(s_cache, ModuleName, "MD4Init");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeMD4Init(Md4Context* context) noexcept
{
    const auto fn = ResolveMD4Init();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief Appends exactly byteCount bytes from data to the MD4 stream. It advances the bit count, processes full 64-byte blocks and keeps the remaining bytes in context. A zero-byte update leaves the message unchanged. No status is returned. (ord=1499 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=12B | fwd=NTDLL.MD4Update)
using TFnMD4Update = void(CBNT_WINAPI*)(Md4Context* context, const std::uint8_t* data, std::uint32_t byteCount);
[[nodiscard]] inline std::expected<TFnMD4Update, LoadError> ResolveMD4Update() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMD4Update>(s_cache, ModuleName, "MD4Update");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeMD4Update(Md4Context* context, const std::uint8_t* data, std::uint32_t byteCount) noexcept
{
    const auto fn = ResolveMD4Update();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, data, byteCount);
    return {};
}
/// @brief Completes the MD5 digest of the bytes already supplied through MD5Update. Final padding is included internally. Read 16 bytes in context->digest at offset 88. The routine has no status return. (ord=1500 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=4B | fwd=NTDLL.MD5Final)
using TFnMD5Final = void(CBNT_WINAPI*)(Md5Context* context);
[[nodiscard]] inline std::expected<TFnMD5Final, LoadError> ResolveMD5Final() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMD5Final>(s_cache, ModuleName, "MD5Final");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeMD5Final(Md5Context* context) noexcept
{
    const auto fn = ResolveMD5Final();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief Starts a new MD5 stream in the caller's Md5Context. Resets the count to zero and installs the initial chaining words, discarding any partial message. There is no status result. (ord=1501 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=4B | fwd=NTDLL.MD5Init)
using TFnMD5Init = void(CBNT_WINAPI*)(Md5Context* context);
[[nodiscard]] inline std::expected<TFnMD5Init, LoadError> ResolveMD5Init() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMD5Init>(s_cache, ModuleName, "MD5Init");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeMD5Init(Md5Context* context) noexcept
{
    const auto fn = ResolveMD5Init();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief Appends exactly byteCount bytes from data to the MD5 stream. It advances the bit count, processes full 64-byte blocks and keeps the remaining bytes in context. A zero-byte update leaves the message unchanged. No status is returned. (ord=1502 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=12B | fwd=NTDLL.MD5Update)
using TFnMD5Update = void(CBNT_WINAPI*)(Md5Context* context, const std::uint8_t* data, std::uint32_t byteCount);
[[nodiscard]] inline std::expected<TFnMD5Update, LoadError> ResolveMD5Update() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMD5Update>(s_cache, ModuleName, "MD5Update");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeMD5Update(Md5Context* context, const std::uint8_t* data, std::uint32_t byteCount) noexcept
{
    const auto fn = ResolveMD5Update();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, data, byteCount);
    return {};
}
/// @brief Dynamic wrapper for `MIDL_user_free_Ext` (ord=1503 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnMIDL_user_free_Ext = HLOCAL(CBNT_WINAPI*)(HLOCAL hMem);
[[nodiscard]] inline std::expected<TFnMIDL_user_free_Ext, LoadError> ResolveMIDL_user_free_Ext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMIDL_user_free_Ext>(s_cache, ModuleName, "MIDL_user_free_Ext");
}
[[nodiscard]] inline std::expected<HLOCAL, LoadError> InvokeMIDL_user_free_Ext(HLOCAL hMem) noexcept
{
    const auto fn = ResolveMIDL_user_free_Ext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMem);
}
/// @brief Dynamic wrapper for `MSChapSrvChangePassword` (ord=1504 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnMSChapSrvChangePassword = std::uint32_t(CBNT_WINAPI*)(wchar_t* serverName, wchar_t* userName, std::uint8_t lmOldPresent, void* lmOldOwfPassword, void* lmNewOwfPassword, void* ntOldOwfPassword, void* ntNewOwfPassword);
[[nodiscard]] inline std::expected<TFnMSChapSrvChangePassword, LoadError> ResolveMSChapSrvChangePassword() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMSChapSrvChangePassword>(s_cache, ModuleName, "MSChapSrvChangePassword");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeMSChapSrvChangePassword(wchar_t* serverName, wchar_t* userName, std::uint8_t lmOldPresent, void* lmOldOwfPassword, void* lmNewOwfPassword, void* ntOldOwfPassword, void* ntNewOwfPassword) noexcept
{
    const auto fn = ResolveMSChapSrvChangePassword();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverName, userName, lmOldPresent, lmOldOwfPassword, lmNewOwfPassword, ntOldOwfPassword, ntNewOwfPassword);
}
/// @brief Dynamic wrapper for `MSChapSrvChangePassword2` (ord=1505 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnMSChapSrvChangePassword2 = std::uint32_t(CBNT_WINAPI*)(wchar_t* serverName, wchar_t* userName, void* newPasswordEncryptedWithOldNt, void* oldNtOwfPasswordEncryptedWithNewNt, std::uint8_t lmPresent, void* newPasswordEncryptedWithOldLm, void* oldLmOwfPasswordEncryptedWithNewLmOrNt);
[[nodiscard]] inline std::expected<TFnMSChapSrvChangePassword2, LoadError> ResolveMSChapSrvChangePassword2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMSChapSrvChangePassword2>(s_cache, ModuleName, "MSChapSrvChangePassword2");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeMSChapSrvChangePassword2(wchar_t* serverName, wchar_t* userName, void* newPasswordEncryptedWithOldNt, void* oldNtOwfPasswordEncryptedWithNewNt, std::uint8_t lmPresent, void* newPasswordEncryptedWithOldLm, void* oldLmOwfPasswordEncryptedWithNewLmOrNt) noexcept
{
    const auto fn = ResolveMSChapSrvChangePassword2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverName, userName, newPasswordEncryptedWithOldNt, oldNtOwfPasswordEncryptedWithNewNt, lmPresent, newPasswordEncryptedWithOldLm, oldLmOwfPasswordEncryptedWithNewLmOrNt);
}
/// @brief Dynamic wrapper for `MakeAbsoluteSD` (ord=1506 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=44B).
using TFnMakeAbsoluteSD = std::int32_t(CBNT_WINAPI*)(void* pSelfRelativeSecurityDescriptor, void* pAbsoluteSecurityDescriptor, std::uint32_t* absoluteSecurityDescriptorSize, void* pDacl, std::uint32_t* daclSize, void* pSacl, std::uint32_t* saclSize, void* pOwner, std::uint32_t* ownerSize, void* pPrimaryGroup, std::uint32_t* primaryGroupSize);
[[nodiscard]] inline std::expected<TFnMakeAbsoluteSD, LoadError> ResolveMakeAbsoluteSD() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMakeAbsoluteSD>(s_cache, ModuleName, "MakeAbsoluteSD");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMakeAbsoluteSD(void* pSelfRelativeSecurityDescriptor, void* pAbsoluteSecurityDescriptor, std::uint32_t* absoluteSecurityDescriptorSize, void* pDacl, std::uint32_t* daclSize, void* pSacl, std::uint32_t* saclSize, void* pOwner, std::uint32_t* ownerSize, void* pPrimaryGroup, std::uint32_t* primaryGroupSize) noexcept
{
    const auto fn = ResolveMakeAbsoluteSD();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSelfRelativeSecurityDescriptor, pAbsoluteSecurityDescriptor, absoluteSecurityDescriptorSize, pDacl, daclSize, pSacl, saclSize, pOwner, ownerSize, pPrimaryGroup, primaryGroupSize);
}
/// @brief Dynamic wrapper for `MakeAbsoluteSD2` (ord=1507 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnMakeAbsoluteSD2 = std::int32_t(CBNT_WINAPI*)(void* pSelfRelativeSecurityDescriptor, std::uint32_t* bufferSize);
[[nodiscard]] inline std::expected<TFnMakeAbsoluteSD2, LoadError> ResolveMakeAbsoluteSD2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMakeAbsoluteSD2>(s_cache, ModuleName, "MakeAbsoluteSD2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMakeAbsoluteSD2(void* pSelfRelativeSecurityDescriptor, std::uint32_t* bufferSize) noexcept
{
    const auto fn = ResolveMakeAbsoluteSD2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSelfRelativeSecurityDescriptor, bufferSize);
}
/// @brief Dynamic wrapper for `MakeSelfRelativeSD` (ord=1508 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnMakeSelfRelativeSD = std::int32_t(CBNT_WINAPI*)(void* pAbsoluteSecurityDescriptor, void* pSelfRelativeSecurityDescriptor, std::uint32_t* bufferLength);
[[nodiscard]] inline std::expected<TFnMakeSelfRelativeSD, LoadError> ResolveMakeSelfRelativeSD() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMakeSelfRelativeSD>(s_cache, ModuleName, "MakeSelfRelativeSD");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMakeSelfRelativeSD(void* pAbsoluteSecurityDescriptor, void* pSelfRelativeSecurityDescriptor, std::uint32_t* bufferLength) noexcept
{
    const auto fn = ResolveMakeSelfRelativeSD();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAbsoluteSecurityDescriptor, pSelfRelativeSecurityDescriptor, bufferLength);
}
/// @brief Dynamic wrapper for `MapGenericMask` (ord=1509 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnMapGenericMask = void(CBNT_WINAPI*)(std::uint32_t* accessMask, GENERIC_MAPPING* genericMapping);
[[nodiscard]] inline std::expected<TFnMapGenericMask, LoadError> ResolveMapGenericMask() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMapGenericMask>(s_cache, ModuleName, "MapGenericMask");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeMapGenericMask(std::uint32_t* accessMask, GENERIC_MAPPING* genericMapping) noexcept
{
    const auto fn = ResolveMapGenericMask();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(accessMask, genericMapping);
    return {};
}
/// @brief Dynamic wrapper for `NotifyBootConfigStatus` (ord=1510 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnNotifyBootConfigStatus = std::int32_t(CBNT_WINAPI*)(std::int32_t bootAcceptable);
[[nodiscard]] inline std::expected<TFnNotifyBootConfigStatus, LoadError> ResolveNotifyBootConfigStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNotifyBootConfigStatus>(s_cache, ModuleName, "NotifyBootConfigStatus");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNotifyBootConfigStatus(std::int32_t bootAcceptable) noexcept
{
    const auto fn = ResolveNotifyBootConfigStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bootAcceptable);
}
/// @brief Dynamic wrapper for `NotifyChangeEventLog` (ord=1511 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnNotifyChangeEventLog = std::int32_t(CBNT_WINAPI*)(HANDLE hEventLog, HANDLE hEvent);
[[nodiscard]] inline std::expected<TFnNotifyChangeEventLog, LoadError> ResolveNotifyChangeEventLog() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNotifyChangeEventLog>(s_cache, ModuleName, "NotifyChangeEventLog");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNotifyChangeEventLog(HANDLE hEventLog, HANDLE hEvent) noexcept
{
    const auto fn = ResolveNotifyChangeEventLog();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEventLog, hEvent);
}
/// @brief Dynamic wrapper for `NotifyServiceStatusChange` (ord=1512 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `NotifyServiceStatusChangeA` (ord=1513 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `NotifyServiceStatusChangeW` (ord=1514 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `NpGetUserName` (ord=1515 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNpGetUserName = std::uint8_t(CBNT_WINAPI*)(HANDLE hNamedPipe, wchar_t* nameBuffer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnNpGetUserName, LoadError> ResolveNpGetUserName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNpGetUserName>(s_cache, ModuleName, "NpGetUserName");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeNpGetUserName(HANDLE hNamedPipe, wchar_t* nameBuffer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNpGetUserName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hNamedPipe, nameBuffer, flags);
}
/// @brief Dynamic wrapper for `ObjectCloseAuditAlarmA` (ord=1516 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnObjectCloseAuditAlarmA = std::int32_t(CBNT_WINAPI*)(const char* subsystemName, void* handleId, std::int32_t generateOnClose);
[[nodiscard]] inline std::expected<TFnObjectCloseAuditAlarmA, LoadError> ResolveObjectCloseAuditAlarmA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectCloseAuditAlarmA>(s_cache, ModuleName, "ObjectCloseAuditAlarmA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeObjectCloseAuditAlarmA(const char* subsystemName, void* handleId, std::int32_t generateOnClose) noexcept
{
    const auto fn = ResolveObjectCloseAuditAlarmA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, generateOnClose);
}
/// @brief Dynamic wrapper for `ObjectCloseAuditAlarmW` (ord=1517 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnObjectCloseAuditAlarmW = std::int32_t(CBNT_WINAPI*)(const wchar_t* subsystemName, void* handleId, std::int32_t generateOnClose);
[[nodiscard]] inline std::expected<TFnObjectCloseAuditAlarmW, LoadError> ResolveObjectCloseAuditAlarmW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectCloseAuditAlarmW>(s_cache, ModuleName, "ObjectCloseAuditAlarmW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeObjectCloseAuditAlarmW(const wchar_t* subsystemName, void* handleId, std::int32_t generateOnClose) noexcept
{
    const auto fn = ResolveObjectCloseAuditAlarmW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, generateOnClose);
}
/// @brief Dynamic wrapper for `ObjectDeleteAuditAlarmA` (ord=1518 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnObjectDeleteAuditAlarmA = std::int32_t(CBNT_WINAPI*)(const char* subsystemName, void* handleId, std::int32_t generateOnClose);
[[nodiscard]] inline std::expected<TFnObjectDeleteAuditAlarmA, LoadError> ResolveObjectDeleteAuditAlarmA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectDeleteAuditAlarmA>(s_cache, ModuleName, "ObjectDeleteAuditAlarmA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeObjectDeleteAuditAlarmA(const char* subsystemName, void* handleId, std::int32_t generateOnClose) noexcept
{
    const auto fn = ResolveObjectDeleteAuditAlarmA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, generateOnClose);
}
/// @brief Dynamic wrapper for `ObjectDeleteAuditAlarmW` (ord=1519 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnObjectDeleteAuditAlarmW = std::int32_t(CBNT_WINAPI*)(const wchar_t* subsystemName, void* handleId, std::int32_t generateOnClose);
[[nodiscard]] inline std::expected<TFnObjectDeleteAuditAlarmW, LoadError> ResolveObjectDeleteAuditAlarmW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectDeleteAuditAlarmW>(s_cache, ModuleName, "ObjectDeleteAuditAlarmW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeObjectDeleteAuditAlarmW(const wchar_t* subsystemName, void* handleId, std::int32_t generateOnClose) noexcept
{
    const auto fn = ResolveObjectDeleteAuditAlarmW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, generateOnClose);
}
/// @brief Dynamic wrapper for `ObjectOpenAuditAlarmA` (ord=1520 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=48B).
using TFnObjectOpenAuditAlarmA = std::int32_t(CBNT_WINAPI*)(const char* subsystemName, void* handleId, char* objectTypeName, char* objectName, void* pSecurityDescriptor, HANDLE clientToken, std::uint32_t desiredAccess, std::uint32_t grantedAccess, PRIVILEGE_SET* privileges, std::int32_t objectCreation, std::int32_t accessGranted, std::int32_t* generateOnClose);
[[nodiscard]] inline std::expected<TFnObjectOpenAuditAlarmA, LoadError> ResolveObjectOpenAuditAlarmA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectOpenAuditAlarmA>(s_cache, ModuleName, "ObjectOpenAuditAlarmA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeObjectOpenAuditAlarmA(const char* subsystemName, void* handleId, char* objectTypeName, char* objectName, void* pSecurityDescriptor, HANDLE clientToken, std::uint32_t desiredAccess, std::uint32_t grantedAccess, PRIVILEGE_SET* privileges, std::int32_t objectCreation, std::int32_t accessGranted, std::int32_t* generateOnClose) noexcept
{
    const auto fn = ResolveObjectOpenAuditAlarmA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, objectTypeName, objectName, pSecurityDescriptor, clientToken, desiredAccess, grantedAccess, privileges, objectCreation, accessGranted, generateOnClose);
}
/// @brief Dynamic wrapper for `ObjectOpenAuditAlarmW` (ord=1521 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=48B).
using TFnObjectOpenAuditAlarmW = std::int32_t(CBNT_WINAPI*)(const wchar_t* subsystemName, void* handleId, wchar_t* objectTypeName, wchar_t* objectName, void* pSecurityDescriptor, HANDLE clientToken, std::uint32_t desiredAccess, std::uint32_t grantedAccess, PRIVILEGE_SET* privileges, std::int32_t objectCreation, std::int32_t accessGranted, std::int32_t* generateOnClose);
[[nodiscard]] inline std::expected<TFnObjectOpenAuditAlarmW, LoadError> ResolveObjectOpenAuditAlarmW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectOpenAuditAlarmW>(s_cache, ModuleName, "ObjectOpenAuditAlarmW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeObjectOpenAuditAlarmW(const wchar_t* subsystemName, void* handleId, wchar_t* objectTypeName, wchar_t* objectName, void* pSecurityDescriptor, HANDLE clientToken, std::uint32_t desiredAccess, std::uint32_t grantedAccess, PRIVILEGE_SET* privileges, std::int32_t objectCreation, std::int32_t accessGranted, std::int32_t* generateOnClose) noexcept
{
    const auto fn = ResolveObjectOpenAuditAlarmW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, objectTypeName, objectName, pSecurityDescriptor, clientToken, desiredAccess, grantedAccess, privileges, objectCreation, accessGranted, generateOnClose);
}
/// @brief Dynamic wrapper for `ObjectPrivilegeAuditAlarmA` (ord=1522 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnObjectPrivilegeAuditAlarmA = std::int32_t(CBNT_WINAPI*)(const char* subsystemName, void* handleId, HANDLE clientToken, std::uint32_t desiredAccess, PRIVILEGE_SET* privileges, std::int32_t accessGranted);
[[nodiscard]] inline std::expected<TFnObjectPrivilegeAuditAlarmA, LoadError> ResolveObjectPrivilegeAuditAlarmA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectPrivilegeAuditAlarmA>(s_cache, ModuleName, "ObjectPrivilegeAuditAlarmA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeObjectPrivilegeAuditAlarmA(const char* subsystemName, void* handleId, HANDLE clientToken, std::uint32_t desiredAccess, PRIVILEGE_SET* privileges, std::int32_t accessGranted) noexcept
{
    const auto fn = ResolveObjectPrivilegeAuditAlarmA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, clientToken, desiredAccess, privileges, accessGranted);
}
/// @brief Dynamic wrapper for `ObjectPrivilegeAuditAlarmW` (ord=1523 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnObjectPrivilegeAuditAlarmW = std::int32_t(CBNT_WINAPI*)(const wchar_t* subsystemName, void* handleId, HANDLE clientToken, std::uint32_t desiredAccess, PRIVILEGE_SET* privileges, std::int32_t accessGranted);
[[nodiscard]] inline std::expected<TFnObjectPrivilegeAuditAlarmW, LoadError> ResolveObjectPrivilegeAuditAlarmW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectPrivilegeAuditAlarmW>(s_cache, ModuleName, "ObjectPrivilegeAuditAlarmW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeObjectPrivilegeAuditAlarmW(const wchar_t* subsystemName, void* handleId, HANDLE clientToken, std::uint32_t desiredAccess, PRIVILEGE_SET* privileges, std::int32_t accessGranted) noexcept
{
    const auto fn = ResolveObjectPrivilegeAuditAlarmW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, clientToken, desiredAccess, privileges, accessGranted);
}
/// @brief Dynamic wrapper for `OpenBackupEventLogA` (ord=1524 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnOpenBackupEventLogA = HANDLE(CBNT_WINAPI*)(const char* UNCServerName, const char* fileName);
[[nodiscard]] inline std::expected<TFnOpenBackupEventLogA, LoadError> ResolveOpenBackupEventLogA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenBackupEventLogA>(s_cache, ModuleName, "OpenBackupEventLogA");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOpenBackupEventLogA(const char* UNCServerName, const char* fileName) noexcept
{
    const auto fn = ResolveOpenBackupEventLogA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(UNCServerName, fileName);
}
/// @brief Dynamic wrapper for `OpenBackupEventLogW` (ord=1525 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnOpenBackupEventLogW = HANDLE(CBNT_WINAPI*)(const wchar_t* UNCServerName, const wchar_t* fileName);
[[nodiscard]] inline std::expected<TFnOpenBackupEventLogW, LoadError> ResolveOpenBackupEventLogW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenBackupEventLogW>(s_cache, ModuleName, "OpenBackupEventLogW");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOpenBackupEventLogW(const wchar_t* UNCServerName, const wchar_t* fileName) noexcept
{
    const auto fn = ResolveOpenBackupEventLogW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(UNCServerName, fileName);
}
/// @brief Dynamic wrapper for `OpenEncryptedFileRawA` (ord=1526 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOpenEncryptedFileRawA = std::uint32_t(CBNT_WINAPI*)(const char* fileName, std::uint32_t ulFlags, void** pvContext);
[[nodiscard]] inline std::expected<TFnOpenEncryptedFileRawA, LoadError> ResolveOpenEncryptedFileRawA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenEncryptedFileRawA>(s_cache, ModuleName, "OpenEncryptedFileRawA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOpenEncryptedFileRawA(const char* fileName, std::uint32_t ulFlags, void** pvContext) noexcept
{
    const auto fn = ResolveOpenEncryptedFileRawA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, ulFlags, pvContext);
}
/// @brief Dynamic wrapper for `OpenEncryptedFileRawW` (ord=1527 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOpenEncryptedFileRawW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* fileName, std::uint32_t ulFlags, void** pvContext);
[[nodiscard]] inline std::expected<TFnOpenEncryptedFileRawW, LoadError> ResolveOpenEncryptedFileRawW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenEncryptedFileRawW>(s_cache, ModuleName, "OpenEncryptedFileRawW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOpenEncryptedFileRawW(const wchar_t* fileName, std::uint32_t ulFlags, void** pvContext) noexcept
{
    const auto fn = ResolveOpenEncryptedFileRawW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, ulFlags, pvContext);
}
/// @brief Dynamic wrapper for `OpenEventLogA` (ord=1528 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnOpenEventLogA = HANDLE(CBNT_WINAPI*)(const char* UNCServerName, const char* sourceName);
[[nodiscard]] inline std::expected<TFnOpenEventLogA, LoadError> ResolveOpenEventLogA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenEventLogA>(s_cache, ModuleName, "OpenEventLogA");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOpenEventLogA(const char* UNCServerName, const char* sourceName) noexcept
{
    const auto fn = ResolveOpenEventLogA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(UNCServerName, sourceName);
}
/// @brief Dynamic wrapper for `OpenEventLogW` (ord=1529 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnOpenEventLogW = HANDLE(CBNT_WINAPI*)(const wchar_t* UNCServerName, const wchar_t* sourceName);
[[nodiscard]] inline std::expected<TFnOpenEventLogW, LoadError> ResolveOpenEventLogW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenEventLogW>(s_cache, ModuleName, "OpenEventLogW");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOpenEventLogW(const wchar_t* UNCServerName, const wchar_t* sourceName) noexcept
{
    const auto fn = ResolveOpenEventLogW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(UNCServerName, sourceName);
}
/// @brief Dynamic wrapper for `OpenProcessToken` (ord=1530 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnOpenProcessToken = std::int32_t(CBNT_WINAPI*)(HANDLE processHandle, std::uint32_t desiredAccess, HANDLE* tokenHandle);
[[nodiscard]] inline std::expected<TFnOpenProcessToken, LoadError> ResolveOpenProcessToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenProcessToken>(s_cache, ModuleName, "OpenProcessToken");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOpenProcessToken(HANDLE processHandle, std::uint32_t desiredAccess, HANDLE* tokenHandle) noexcept
{
    const auto fn = ResolveOpenProcessToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, desiredAccess, tokenHandle);
}
/// @brief Dynamic wrapper for `OpenSCManagerA` (ord=1531 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `OpenSCManagerW` (ord=1532 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `OpenServiceA` (ord=1533 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `OpenServiceW` (ord=1534 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `OpenThreadToken` (ord=1535 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnOpenThreadToken = std::int32_t(CBNT_WINAPI*)(HANDLE threadHandle, std::uint32_t desiredAccess, std::int32_t openAsSelf, HANDLE* tokenHandle);
[[nodiscard]] inline std::expected<TFnOpenThreadToken, LoadError> ResolveOpenThreadToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenThreadToken>(s_cache, ModuleName, "OpenThreadToken");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOpenThreadToken(HANDLE threadHandle, std::uint32_t desiredAccess, std::int32_t openAsSelf, HANDLE* tokenHandle) noexcept
{
    const auto fn = ResolveOpenThreadToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, desiredAccess, openAsSelf, tokenHandle);
}
/// @brief Dynamic wrapper for `OpenThreadWaitChainSession` (ord=1536 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnOpenThreadWaitChainSession = void*(CBNT_WINAPI*)(std::uint32_t flags, void* callback);
[[nodiscard]] inline std::expected<TFnOpenThreadWaitChainSession, LoadError> ResolveOpenThreadWaitChainSession() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenThreadWaitChainSession>(s_cache, ModuleName, "OpenThreadWaitChainSession");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeOpenThreadWaitChainSession(std::uint32_t flags, void* callback) noexcept
{
    const auto fn = ResolveOpenThreadWaitChainSession();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, callback);
}
/// @brief Dynamic wrapper for `OpenTraceA` (ord=1537 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnOpenTraceA = std::uint64_t(CBNT_WINAPI*)(void* logfile);
[[nodiscard]] inline std::expected<TFnOpenTraceA, LoadError> ResolveOpenTraceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenTraceA>(s_cache, ModuleName, "OpenTraceA");
}
[[nodiscard]] inline std::expected<std::uint64_t, LoadError> InvokeOpenTraceA(void* logfile) noexcept
{
    const auto fn = ResolveOpenTraceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(logfile);
}
/// @brief Dynamic wrapper for `OpenTraceW` (ord=1538 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `OperationEnd` (ord=1539 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnOperationEnd = std::int32_t(CBNT_WINAPI*)(void* operationEndParams);
[[nodiscard]] inline std::expected<TFnOperationEnd, LoadError> ResolveOperationEnd() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOperationEnd>(s_cache, ModuleName, "OperationEnd");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOperationEnd(void* operationEndParams) noexcept
{
    const auto fn = ResolveOperationEnd();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(operationEndParams);
}
/// @brief Dynamic wrapper for `OperationStart` (ord=1540 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnOperationStart = std::int32_t(CBNT_WINAPI*)(void* operationStartParams);
[[nodiscard]] inline std::expected<TFnOperationStart, LoadError> ResolveOperationStart() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOperationStart>(s_cache, ModuleName, "OperationStart");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOperationStart(void* operationStartParams) noexcept
{
    const auto fn = ResolveOperationStart();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(operationStartParams);
}
/// @brief Dynamic wrapper for `PerfAddCounters` (ord=1541 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPerfAddCounters = std::uint32_t(CBNT_WINAPI*)(HANDLE hQuery, void* pCounters, std::uint32_t cbCounters);
[[nodiscard]] inline std::expected<TFnPerfAddCounters, LoadError> ResolvePerfAddCounters() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfAddCounters>(s_cache, ModuleName, "PerfAddCounters");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfAddCounters(HANDLE hQuery, void* pCounters, std::uint32_t cbCounters) noexcept
{
    const auto fn = ResolvePerfAddCounters();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hQuery, pCounters, cbCounters);
}
/// @brief Dynamic wrapper for `PerfCloseQueryHandle` (ord=1542 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPerfCloseQueryHandle = std::uint32_t(CBNT_WINAPI*)(HANDLE hQuery);
[[nodiscard]] inline std::expected<TFnPerfCloseQueryHandle, LoadError> ResolvePerfCloseQueryHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfCloseQueryHandle>(s_cache, ModuleName, "PerfCloseQueryHandle");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfCloseQueryHandle(HANDLE hQuery) noexcept
{
    const auto fn = ResolvePerfCloseQueryHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hQuery);
}
/// @brief Dynamic wrapper for `PerfCreateInstance` (ord=1543 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=api-ms-win-core-perfcounters-l1-2-0.PerfCreateInstance).
using TFnPerfCreateInstance = void*(CBNT_WINAPI*)(HANDLE providerHandle, const GUID* counterSetGuid, const wchar_t* name, std::uint32_t id);
[[nodiscard]] inline std::expected<TFnPerfCreateInstance, LoadError> ResolvePerfCreateInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfCreateInstance>(s_cache, ModuleName, "PerfCreateInstance");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokePerfCreateInstance(HANDLE providerHandle, const GUID* counterSetGuid, const wchar_t* name, std::uint32_t id) noexcept
{
    const auto fn = ResolvePerfCreateInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerHandle, counterSetGuid, name, id);
}
/// @brief Dynamic wrapper for `PerfDecrementULongCounterValue` (ord=1544 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=api-ms-win-core-perfcounters-l1-2-0.PerfDecrementULongCounterValue).
using TFnPerfDecrementULongCounterValue = std::uint32_t(CBNT_WINAPI*)(HANDLE provider, void* instance, std::uint32_t counterId, std::uint32_t value);
[[nodiscard]] inline std::expected<TFnPerfDecrementULongCounterValue, LoadError> ResolvePerfDecrementULongCounterValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfDecrementULongCounterValue>(s_cache, ModuleName, "PerfDecrementULongCounterValue");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfDecrementULongCounterValue(HANDLE provider, void* instance, std::uint32_t counterId, std::uint32_t value) noexcept
{
    const auto fn = ResolvePerfDecrementULongCounterValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(provider, instance, counterId, value);
}
/// @brief Dynamic wrapper for `PerfDecrementULongLongCounterValue` (ord=1545 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=api-ms-win-core-perfcounters-l1-2-0.PerfDecrementULongLongCounterValue).
using TFnPerfDecrementULongLongCounterValue = std::uint32_t(CBNT_WINAPI*)(HANDLE provider, void* instance, std::uint32_t counterId, std::uint64_t value);
[[nodiscard]] inline std::expected<TFnPerfDecrementULongLongCounterValue, LoadError> ResolvePerfDecrementULongLongCounterValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfDecrementULongLongCounterValue>(s_cache, ModuleName, "PerfDecrementULongLongCounterValue");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfDecrementULongLongCounterValue(HANDLE provider, void* instance, std::uint32_t counterId, std::uint64_t value) noexcept
{
    const auto fn = ResolvePerfDecrementULongLongCounterValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(provider, instance, counterId, value);
}
/// @brief Dynamic wrapper for `PerfDeleteCounters` (ord=1546 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPerfDeleteCounters = std::uint32_t(CBNT_WINAPI*)(HANDLE hQuery, void* pCounters, std::uint32_t cbCounters);
[[nodiscard]] inline std::expected<TFnPerfDeleteCounters, LoadError> ResolvePerfDeleteCounters() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfDeleteCounters>(s_cache, ModuleName, "PerfDeleteCounters");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfDeleteCounters(HANDLE hQuery, void* pCounters, std::uint32_t cbCounters) noexcept
{
    const auto fn = ResolvePerfDeleteCounters();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hQuery, pCounters, cbCounters);
}
/// @brief Dynamic wrapper for `PerfDeleteInstance` (ord=1547 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=api-ms-win-core-perfcounters-l1-2-0.PerfDeleteInstance).
using TFnPerfDeleteInstance = std::uint32_t(CBNT_WINAPI*)(HANDLE provider, void* instanceBlock);
[[nodiscard]] inline std::expected<TFnPerfDeleteInstance, LoadError> ResolvePerfDeleteInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfDeleteInstance>(s_cache, ModuleName, "PerfDeleteInstance");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfDeleteInstance(HANDLE provider, void* instanceBlock) noexcept
{
    const auto fn = ResolvePerfDeleteInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(provider, instanceBlock);
}
/// @brief Dynamic wrapper for `PerfEnumerateCounterSet` (ord=1548 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnPerfEnumerateCounterSet = std::uint32_t(CBNT_WINAPI*)(const wchar_t* szMachine, GUID* pCounterSetIds, std::uint32_t cCounterSetIds, std::uint32_t* pcCounterSetIdsActual);
[[nodiscard]] inline std::expected<TFnPerfEnumerateCounterSet, LoadError> ResolvePerfEnumerateCounterSet() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfEnumerateCounterSet>(s_cache, ModuleName, "PerfEnumerateCounterSet");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfEnumerateCounterSet(const wchar_t* szMachine, GUID* pCounterSetIds, std::uint32_t cCounterSetIds, std::uint32_t* pcCounterSetIdsActual) noexcept
{
    const auto fn = ResolvePerfEnumerateCounterSet();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(szMachine, pCounterSetIds, cCounterSetIds, pcCounterSetIdsActual);
}
/// @brief Dynamic wrapper for `PerfEnumerateCounterSetInstances` (ord=1549 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnPerfEnumerateCounterSetInstances = std::uint32_t(CBNT_WINAPI*)(const wchar_t* szMachine, const GUID* pCounterSetId, void* pInstances, std::uint32_t cbInstances, std::uint32_t* pcbInstancesActual);
[[nodiscard]] inline std::expected<TFnPerfEnumerateCounterSetInstances, LoadError> ResolvePerfEnumerateCounterSetInstances() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfEnumerateCounterSetInstances>(s_cache, ModuleName, "PerfEnumerateCounterSetInstances");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfEnumerateCounterSetInstances(const wchar_t* szMachine, const GUID* pCounterSetId, void* pInstances, std::uint32_t cbInstances, std::uint32_t* pcbInstancesActual) noexcept
{
    const auto fn = ResolvePerfEnumerateCounterSetInstances();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(szMachine, pCounterSetId, pInstances, cbInstances, pcbInstancesActual);
}
/// @brief Dynamic wrapper for `PerfIncrementULongCounterValue` (ord=1550 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=api-ms-win-core-perfcounters-l1-2-0.PerfIncrementULongCounterValue).
using TFnPerfIncrementULongCounterValue = std::uint32_t(CBNT_WINAPI*)(HANDLE provider, void* instance, std::uint32_t counterId, std::uint32_t value);
[[nodiscard]] inline std::expected<TFnPerfIncrementULongCounterValue, LoadError> ResolvePerfIncrementULongCounterValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfIncrementULongCounterValue>(s_cache, ModuleName, "PerfIncrementULongCounterValue");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfIncrementULongCounterValue(HANDLE provider, void* instance, std::uint32_t counterId, std::uint32_t value) noexcept
{
    const auto fn = ResolvePerfIncrementULongCounterValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(provider, instance, counterId, value);
}
/// @brief Dynamic wrapper for `PerfIncrementULongLongCounterValue` (ord=1551 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=api-ms-win-core-perfcounters-l1-2-0.PerfIncrementULongLongCounterValue).
using TFnPerfIncrementULongLongCounterValue = std::uint32_t(CBNT_WINAPI*)(HANDLE provider, void* instance, std::uint32_t counterId, std::uint64_t value);
[[nodiscard]] inline std::expected<TFnPerfIncrementULongLongCounterValue, LoadError> ResolvePerfIncrementULongLongCounterValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfIncrementULongLongCounterValue>(s_cache, ModuleName, "PerfIncrementULongLongCounterValue");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfIncrementULongLongCounterValue(HANDLE provider, void* instance, std::uint32_t counterId, std::uint64_t value) noexcept
{
    const auto fn = ResolvePerfIncrementULongLongCounterValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(provider, instance, counterId, value);
}
/// @brief Dynamic wrapper for `PerfOpenQueryHandle` (ord=1552 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPerfOpenQueryHandle = std::uint32_t(CBNT_WINAPI*)(const wchar_t* szMachine, HANDLE* phQuery);
[[nodiscard]] inline std::expected<TFnPerfOpenQueryHandle, LoadError> ResolvePerfOpenQueryHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfOpenQueryHandle>(s_cache, ModuleName, "PerfOpenQueryHandle");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfOpenQueryHandle(const wchar_t* szMachine, HANDLE* phQuery) noexcept
{
    const auto fn = ResolvePerfOpenQueryHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(szMachine, phQuery);
}
/// @brief Dynamic wrapper for `PerfQueryCounterData` (ord=1553 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnPerfQueryCounterData = std::uint32_t(CBNT_WINAPI*)(HANDLE hQuery, void* pCounterBlock, std::uint32_t cbCounterBlock, std::uint32_t* pcbCounterBlockActual);
[[nodiscard]] inline std::expected<TFnPerfQueryCounterData, LoadError> ResolvePerfQueryCounterData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfQueryCounterData>(s_cache, ModuleName, "PerfQueryCounterData");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfQueryCounterData(HANDLE hQuery, void* pCounterBlock, std::uint32_t cbCounterBlock, std::uint32_t* pcbCounterBlockActual) noexcept
{
    const auto fn = ResolvePerfQueryCounterData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hQuery, pCounterBlock, cbCounterBlock, pcbCounterBlockActual);
}
/// @brief Dynamic wrapper for `PerfQueryCounterInfo` (ord=1554 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnPerfQueryCounterInfo = std::uint32_t(CBNT_WINAPI*)(HANDLE hQuery, void* pCounters, std::uint32_t cbCounters, std::uint32_t* pcbCountersActual);
[[nodiscard]] inline std::expected<TFnPerfQueryCounterInfo, LoadError> ResolvePerfQueryCounterInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfQueryCounterInfo>(s_cache, ModuleName, "PerfQueryCounterInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfQueryCounterInfo(HANDLE hQuery, void* pCounters, std::uint32_t cbCounters, std::uint32_t* pcbCountersActual) noexcept
{
    const auto fn = ResolvePerfQueryCounterInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hQuery, pCounters, cbCounters, pcbCountersActual);
}
/// @brief Dynamic wrapper for `PerfQueryCounterSetRegistrationInfo` (ord=1555 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnPerfQueryCounterSetRegistrationInfo = std::uint32_t(CBNT_WINAPI*)(const wchar_t* szMachine, const GUID* pCounterSetId, std::uint32_t requestCode, std::uint32_t requestLangId, std::uint8_t* pbRegInfo, std::uint32_t cbRegInfo, std::uint32_t* pcbRegInfoActual);
[[nodiscard]] inline std::expected<TFnPerfQueryCounterSetRegistrationInfo, LoadError> ResolvePerfQueryCounterSetRegistrationInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfQueryCounterSetRegistrationInfo>(s_cache, ModuleName, "PerfQueryCounterSetRegistrationInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfQueryCounterSetRegistrationInfo(const wchar_t* szMachine, const GUID* pCounterSetId, std::uint32_t requestCode, std::uint32_t requestLangId, std::uint8_t* pbRegInfo, std::uint32_t cbRegInfo, std::uint32_t* pcbRegInfoActual) noexcept
{
    const auto fn = ResolvePerfQueryCounterSetRegistrationInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(szMachine, pCounterSetId, requestCode, requestLangId, pbRegInfo, cbRegInfo, pcbRegInfoActual);
}
/// @brief Dynamic wrapper for `PerfQueryInstance` (ord=1556 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=api-ms-win-core-perfcounters-l1-2-0.PerfQueryInstance).
using TFnPerfQueryInstance = void*(CBNT_WINAPI*)(HANDLE providerHandle, const GUID* counterSetGuid, const wchar_t* name, std::uint32_t id);
[[nodiscard]] inline std::expected<TFnPerfQueryInstance, LoadError> ResolvePerfQueryInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfQueryInstance>(s_cache, ModuleName, "PerfQueryInstance");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokePerfQueryInstance(HANDLE providerHandle, const GUID* counterSetGuid, const wchar_t* name, std::uint32_t id) noexcept
{
    const auto fn = ResolvePerfQueryInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerHandle, counterSetGuid, name, id);
}
/// @brief Dynamic wrapper for `PerfRegCloseKey` (ord=1557 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnPerfRegCloseKey = std::uint32_t(CBNT_WINAPI*)(HKEY* outKey);
[[nodiscard]] inline std::expected<TFnPerfRegCloseKey, LoadError> ResolvePerfRegCloseKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfRegCloseKey>(s_cache, ModuleName, "PerfRegCloseKey");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfRegCloseKey(HKEY* outKey) noexcept
{
    const auto fn = ResolvePerfRegCloseKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outKey);
}
/// @brief Dynamic wrapper for `PerfRegEnumKey` (ord=1558 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnPerfRegEnumKey = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, std::uint16_t* outputWords, std::uintptr_t contextValue2, std::uint16_t* outputWords2, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnPerfRegEnumKey, LoadError> ResolvePerfRegEnumKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfRegEnumKey>(s_cache, ModuleName, "PerfRegEnumKey");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokePerfRegEnumKey(std::uintptr_t contextValue, std::uint32_t flags, std::uint16_t* outputWords, std::uintptr_t contextValue2, std::uint16_t* outputWords2, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolvePerfRegEnumKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, outputWords, contextValue2, outputWords2, outQword);
}
/// @brief Dynamic wrapper for `PerfRegEnumValue` (ord=1559 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnPerfRegEnumValue = std::uint32_t(CBNT_WINAPI*)(HKEY key, std::uint32_t flags, void* destinationString, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint8_t* outputBytes, std::uint32_t* outValue3, std::uint32_t* outValue4);
[[nodiscard]] inline std::expected<TFnPerfRegEnumValue, LoadError> ResolvePerfRegEnumValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfRegEnumValue>(s_cache, ModuleName, "PerfRegEnumValue");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfRegEnumValue(HKEY key, std::uint32_t flags, void* destinationString, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint8_t* outputBytes, std::uint32_t* outValue3, std::uint32_t* outValue4) noexcept
{
    const auto fn = ResolvePerfRegEnumValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, flags, destinationString, outValue, outValue2, outputBytes, outValue3, outValue4);
}
/// @brief Dynamic wrapper for `PerfRegQueryInfoKey` (ord=1560 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=44B).
using TFnPerfRegQueryInfoKey = std::uint32_t(CBNT_WINAPI*)(HKEY key, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint32_t* outValue4, std::uint32_t* outValue5, std::uint32_t* outValue6, std::uint32_t* lengthNeeded, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnPerfRegQueryInfoKey, LoadError> ResolvePerfRegQueryInfoKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfRegQueryInfoKey>(s_cache, ModuleName, "PerfRegQueryInfoKey");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfRegQueryInfoKey(HKEY key, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint32_t* outValue4, std::uint32_t* outValue5, std::uint32_t* outValue6, std::uint32_t* lengthNeeded, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolvePerfRegQueryInfoKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, contextValue, contextValue2, outValue, outValue2, outValue3, outValue4, outValue5, outValue6, lengthNeeded, outQword);
}
/// @brief Dynamic wrapper for `PerfRegQueryValue` (ord=1561 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnPerfRegQueryValue = std::uintptr_t(CBNT_WINAPI*)(HKEY key, const void* inputBuffer, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint8_t* outputBytes, std::uint32_t* outValue3, std::uint32_t* outValue4);
[[nodiscard]] inline std::expected<TFnPerfRegQueryValue, LoadError> ResolvePerfRegQueryValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfRegQueryValue>(s_cache, ModuleName, "PerfRegQueryValue");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokePerfRegQueryValue(HKEY key, const void* inputBuffer, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint8_t* outputBytes, std::uint32_t* outValue3, std::uint32_t* outValue4) noexcept
{
    const auto fn = ResolvePerfRegQueryValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, inputBuffer, outValue, outValue2, outputBytes, outValue3, outValue4);
}
/// @brief Dynamic wrapper for `PerfRegSetValue` (ord=1562 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnPerfRegSetValue = std::uintptr_t(CBNT_WINAPI*)(std::int32_t value, wchar_t* string1, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint8_t* outputBytes, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnPerfRegSetValue, LoadError> ResolvePerfRegSetValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfRegSetValue>(s_cache, ModuleName, "PerfRegSetValue");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokePerfRegSetValue(std::int32_t value, wchar_t* string1, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint8_t* outputBytes, std::uint32_t flags) noexcept
{
    const auto fn = ResolvePerfRegSetValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, string1, contextValue, contextValue2, outputBytes, flags);
}
/// @brief Dynamic wrapper for `PerfSetCounterRefValue` (ord=1563 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=api-ms-win-core-perfcounters-l1-2-0.PerfSetCounterRefValue).
using TFnPerfSetCounterRefValue = std::uint32_t(CBNT_WINAPI*)(HANDLE provider, void* instance, std::uint32_t counterId, void* address);
[[nodiscard]] inline std::expected<TFnPerfSetCounterRefValue, LoadError> ResolvePerfSetCounterRefValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfSetCounterRefValue>(s_cache, ModuleName, "PerfSetCounterRefValue");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfSetCounterRefValue(HANDLE provider, void* instance, std::uint32_t counterId, void* address) noexcept
{
    const auto fn = ResolvePerfSetCounterRefValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(provider, instance, counterId, address);
}
/// @brief Dynamic wrapper for `PerfSetCounterSetInfo` (ord=1564 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-core-perfcounters-l1-2-0.PerfSetCounterSetInfo).
using TFnPerfSetCounterSetInfo = std::uint32_t(CBNT_WINAPI*)(HANDLE providerHandle, void* context, std::uint32_t templateSize);
[[nodiscard]] inline std::expected<TFnPerfSetCounterSetInfo, LoadError> ResolvePerfSetCounterSetInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfSetCounterSetInfo>(s_cache, ModuleName, "PerfSetCounterSetInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfSetCounterSetInfo(HANDLE providerHandle, void* context, std::uint32_t templateSize) noexcept
{
    const auto fn = ResolvePerfSetCounterSetInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerHandle, context, templateSize);
}
/// @brief Dynamic wrapper for `PerfSetULongCounterValue` (ord=1565 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=api-ms-win-core-perfcounters-l1-2-0.PerfSetULongCounterValue).
using TFnPerfSetULongCounterValue = std::uint32_t(CBNT_WINAPI*)(HANDLE provider, void* instance, std::uint32_t counterId, std::uint32_t value);
[[nodiscard]] inline std::expected<TFnPerfSetULongCounterValue, LoadError> ResolvePerfSetULongCounterValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfSetULongCounterValue>(s_cache, ModuleName, "PerfSetULongCounterValue");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfSetULongCounterValue(HANDLE provider, void* instance, std::uint32_t counterId, std::uint32_t value) noexcept
{
    const auto fn = ResolvePerfSetULongCounterValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(provider, instance, counterId, value);
}
/// @brief Dynamic wrapper for `PerfSetULongLongCounterValue` (ord=1566 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=api-ms-win-core-perfcounters-l1-2-0.PerfSetULongLongCounterValue).
using TFnPerfSetULongLongCounterValue = std::uint32_t(CBNT_WINAPI*)(HANDLE provider, void* instance, std::uint32_t counterId, std::uint64_t value);
[[nodiscard]] inline std::expected<TFnPerfSetULongLongCounterValue, LoadError> ResolvePerfSetULongLongCounterValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfSetULongLongCounterValue>(s_cache, ModuleName, "PerfSetULongLongCounterValue");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfSetULongLongCounterValue(HANDLE provider, void* instance, std::uint32_t counterId, std::uint64_t value) noexcept
{
    const auto fn = ResolvePerfSetULongLongCounterValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(provider, instance, counterId, value);
}
/// @brief Dynamic wrapper for `PerfStartProvider` (ord=1567 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-core-perfcounters-l1-2-0.PerfStartProvider).
using TFnPerfStartProvider = std::uint32_t(CBNT_WINAPI*)(GUID* providerGuid, void* controlCallback, HANDLE* phProvider);
[[nodiscard]] inline std::expected<TFnPerfStartProvider, LoadError> ResolvePerfStartProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfStartProvider>(s_cache, ModuleName, "PerfStartProvider");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfStartProvider(GUID* providerGuid, void* controlCallback, HANDLE* phProvider) noexcept
{
    const auto fn = ResolvePerfStartProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerGuid, controlCallback, phProvider);
}
/// @brief Dynamic wrapper for `PerfStartProviderEx` (ord=1568 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=api-ms-win-core-perfcounters-l1-2-0.PerfStartProviderEx).
using TFnPerfStartProviderEx = std::uint32_t(CBNT_WINAPI*)(GUID* providerGuid, void* providerContext, HANDLE* provider);
[[nodiscard]] inline std::expected<TFnPerfStartProviderEx, LoadError> ResolvePerfStartProviderEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfStartProviderEx>(s_cache, ModuleName, "PerfStartProviderEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfStartProviderEx(GUID* providerGuid, void* providerContext, HANDLE* provider) noexcept
{
    const auto fn = ResolvePerfStartProviderEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerGuid, providerContext, provider);
}
/// @brief Dynamic wrapper for `PerfStopProvider` (ord=1569 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-perfcounters-l1-2-0.PerfStopProvider).
using TFnPerfStopProvider = std::uint32_t(CBNT_WINAPI*)(HANDLE providerHandle);
[[nodiscard]] inline std::expected<TFnPerfStopProvider, LoadError> ResolvePerfStopProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPerfStopProvider>(s_cache, ModuleName, "PerfStopProvider");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePerfStopProvider(HANDLE providerHandle) noexcept
{
    const auto fn = ResolvePerfStopProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerHandle);
}
/// @brief Dynamic wrapper for `PrivilegeCheck` (ord=1570 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPrivilegeCheck = std::int32_t(CBNT_WINAPI*)(HANDLE clientToken, PRIVILEGE_SET* requiredPrivileges, std::int32_t* pfResult);
[[nodiscard]] inline std::expected<TFnPrivilegeCheck, LoadError> ResolvePrivilegeCheck() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPrivilegeCheck>(s_cache, ModuleName, "PrivilegeCheck");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePrivilegeCheck(HANDLE clientToken, PRIVILEGE_SET* requiredPrivileges, std::int32_t* pfResult) noexcept
{
    const auto fn = ResolvePrivilegeCheck();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clientToken, requiredPrivileges, pfResult);
}
/// @brief Dynamic wrapper for `PrivilegedServiceAuditAlarmA` (ord=1571 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnPrivilegedServiceAuditAlarmA = std::int32_t(CBNT_WINAPI*)(const char* subsystemName, const char* serviceName, HANDLE clientToken, PRIVILEGE_SET* privileges, std::int32_t accessGranted);
[[nodiscard]] inline std::expected<TFnPrivilegedServiceAuditAlarmA, LoadError> ResolvePrivilegedServiceAuditAlarmA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPrivilegedServiceAuditAlarmA>(s_cache, ModuleName, "PrivilegedServiceAuditAlarmA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePrivilegedServiceAuditAlarmA(const char* subsystemName, const char* serviceName, HANDLE clientToken, PRIVILEGE_SET* privileges, std::int32_t accessGranted) noexcept
{
    const auto fn = ResolvePrivilegedServiceAuditAlarmA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, serviceName, clientToken, privileges, accessGranted);
}
/// @brief Dynamic wrapper for `PrivilegedServiceAuditAlarmW` (ord=1572 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnPrivilegedServiceAuditAlarmW = std::int32_t(CBNT_WINAPI*)(const wchar_t* subsystemName, const wchar_t* serviceName, HANDLE clientToken, PRIVILEGE_SET* privileges, std::int32_t accessGranted);
[[nodiscard]] inline std::expected<TFnPrivilegedServiceAuditAlarmW, LoadError> ResolvePrivilegedServiceAuditAlarmW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPrivilegedServiceAuditAlarmW>(s_cache, ModuleName, "PrivilegedServiceAuditAlarmW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePrivilegedServiceAuditAlarmW(const wchar_t* subsystemName, const wchar_t* serviceName, HANDLE clientToken, PRIVILEGE_SET* privileges, std::int32_t accessGranted) noexcept
{
    const auto fn = ResolvePrivilegedServiceAuditAlarmW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, serviceName, clientToken, privileges, accessGranted);
}
/// @brief Dynamic wrapper for `ProcessIdleTasks` (ord=1573 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnProcessIdleTasks = std::intptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnProcessIdleTasks, LoadError> ResolveProcessIdleTasks() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnProcessIdleTasks>(s_cache, ModuleName, "ProcessIdleTasks");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeProcessIdleTasks() noexcept
{
    const auto fn = ResolveProcessIdleTasks();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Standard rundll32W entry thunking to ProcessIdleTasks (16B stdcall). (ord=1574 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnProcessIdleTasksW = std::uint32_t(CBNT_WINAPI*)(HWND window, HINSTANCE instance, const wchar_t* commandLine, std::int32_t showCommand);
[[nodiscard]] inline std::expected<TFnProcessIdleTasksW, LoadError> ResolveProcessIdleTasksW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnProcessIdleTasksW>(s_cache, ModuleName, "ProcessIdleTasksW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeProcessIdleTasksW(HWND window, HINSTANCE instance, const wchar_t* commandLine, std::int32_t showCommand) noexcept
{
    const auto fn = ResolveProcessIdleTasksW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, instance, commandLine, showCommand);
}
/// @brief Dynamic wrapper for `ProcessTrace` (ord=1575 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `QueryAllTracesA` (ord=1576 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `QueryAllTracesW` (ord=1577 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `QueryLocalUserServiceName` (ord=1578 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `QueryRecoveryAgentsOnEncryptedFile` (ord=1579 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnQueryRecoveryAgentsOnEncryptedFile = std::uint32_t(CBNT_WINAPI*)(const wchar_t* fileName, void* pRecoveryAgents);
[[nodiscard]] inline std::expected<TFnQueryRecoveryAgentsOnEncryptedFile, LoadError> ResolveQueryRecoveryAgentsOnEncryptedFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryRecoveryAgentsOnEncryptedFile>(s_cache, ModuleName, "QueryRecoveryAgentsOnEncryptedFile");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeQueryRecoveryAgentsOnEncryptedFile(const wchar_t* fileName, void* pRecoveryAgents) noexcept
{
    const auto fn = ResolveQueryRecoveryAgentsOnEncryptedFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, pRecoveryAgents);
}
/// @brief Dynamic wrapper for `QuerySecurityAccessMask` (ord=1580 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnQuerySecurityAccessMask = void(CBNT_WINAPI*)(std::uint32_t securityInformation, std::uint32_t* desiredAccess);
[[nodiscard]] inline std::expected<TFnQuerySecurityAccessMask, LoadError> ResolveQuerySecurityAccessMask() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQuerySecurityAccessMask>(s_cache, ModuleName, "QuerySecurityAccessMask");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeQuerySecurityAccessMask(std::uint32_t securityInformation, std::uint32_t* desiredAccess) noexcept
{
    const auto fn = ResolveQuerySecurityAccessMask();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(securityInformation, desiredAccess);
    return {};
}
/// @brief Dynamic wrapper for `QueryServiceConfig2A` (ord=1581 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `QueryServiceConfig2W` (ord=1582 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `QueryServiceConfigA` (ord=1583 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `QueryServiceConfigW` (ord=1584 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `QueryServiceDynamicInformation` (ord=1585 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `QueryServiceLockStatusA` (ord=1586 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnQueryServiceLockStatusA = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hSCManager, void* lockStatus, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded);
[[nodiscard]] inline std::expected<TFnQueryServiceLockStatusA, LoadError> ResolveQueryServiceLockStatusA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryServiceLockStatusA>(s_cache, ModuleName, "QueryServiceLockStatusA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeQueryServiceLockStatusA(SC_HANDLE hSCManager, void* lockStatus, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded) noexcept
{
    const auto fn = ResolveQueryServiceLockStatusA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager, lockStatus, cbBufSize, pcbBytesNeeded);
}
/// @brief Dynamic wrapper for `QueryServiceLockStatusW` (ord=1587 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnQueryServiceLockStatusW = std::int32_t(CBNT_WINAPI*)(SC_HANDLE hSCManager, void* lockStatus, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded);
[[nodiscard]] inline std::expected<TFnQueryServiceLockStatusW, LoadError> ResolveQueryServiceLockStatusW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryServiceLockStatusW>(s_cache, ModuleName, "QueryServiceLockStatusW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeQueryServiceLockStatusW(SC_HANDLE hSCManager, void* lockStatus, std::uint32_t cbBufSize, std::uint32_t* pcbBytesNeeded) noexcept
{
    const auto fn = ResolveQueryServiceLockStatusW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSCManager, lockStatus, cbBufSize, pcbBytesNeeded);
}
/// @brief Dynamic wrapper for `QueryServiceObjectSecurity` (ord=1588 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `QueryServiceStatus` (ord=1589 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `QueryServiceStatusEx` (ord=1590 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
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
/// @brief Dynamic wrapper for `QueryTraceA` (ord=1591 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnQueryTraceA = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceId, const char* instanceName, void* properties);
[[nodiscard]] inline std::expected<TFnQueryTraceA, LoadError> ResolveQueryTraceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryTraceA>(s_cache, ModuleName, "QueryTraceA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeQueryTraceA(std::uint64_t traceId, const char* instanceName, void* properties) noexcept
{
    const auto fn = ResolveQueryTraceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, instanceName, properties);
}
/// @brief Dynamic wrapper for `QueryTraceProcessingHandle` (ord=1592 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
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
/// @brief Dynamic wrapper for `QueryTraceW` (ord=1593 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnQueryTraceW = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceId, const wchar_t* instanceName, void* properties);
[[nodiscard]] inline std::expected<TFnQueryTraceW, LoadError> ResolveQueryTraceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryTraceW>(s_cache, ModuleName, "QueryTraceW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeQueryTraceW(std::uint64_t traceId, const wchar_t* instanceName, void* properties) noexcept
{
    const auto fn = ResolveQueryTraceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, instanceName, properties);
}
/// @brief Dynamic wrapper for `QueryUserServiceName` (ord=1594 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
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
/// @brief Thunk to `sechost!QueryUserServiceNameForContext` (`_QueryUserServiceNameForContext@20`: 4+8+4+4=20B, LUID at [ebp+0Ch..10h]). (ord=1595 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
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
/// @brief Dynamic wrapper for `QueryUsersOnEncryptedFile` (ord=1596 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnQueryUsersOnEncryptedFile = std::uint32_t(CBNT_WINAPI*)(const wchar_t* fileName, void* pUsers);
[[nodiscard]] inline std::expected<TFnQueryUsersOnEncryptedFile, LoadError> ResolveQueryUsersOnEncryptedFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryUsersOnEncryptedFile>(s_cache, ModuleName, "QueryUsersOnEncryptedFile");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeQueryUsersOnEncryptedFile(const wchar_t* fileName, void* pUsers) noexcept
{
    const auto fn = ResolveQueryUsersOnEncryptedFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, pUsers);
}
/// @brief Dynamic wrapper for `ReadEncryptedFileRaw` (ord=1597 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnReadEncryptedFileRaw = std::uint32_t(CBNT_WINAPI*)(void* pfExportCallback, void* pvCallbackContext, void* pvContext);
[[nodiscard]] inline std::expected<TFnReadEncryptedFileRaw, LoadError> ResolveReadEncryptedFileRaw() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReadEncryptedFileRaw>(s_cache, ModuleName, "ReadEncryptedFileRaw");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeReadEncryptedFileRaw(void* pfExportCallback, void* pvCallbackContext, void* pvContext) noexcept
{
    const auto fn = ResolveReadEncryptedFileRaw();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfExportCallback, pvCallbackContext, pvContext);
}
/// @brief Dynamic wrapper for `ReadEventLogA` (ord=1598 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnReadEventLogA = std::int32_t(CBNT_WINAPI*)(HANDLE hEventLog, std::uint32_t dwReadFlags, std::uint32_t dwRecordOffset, void* buffer, std::uint32_t nNumberOfBytesToRead, std::uint32_t* pnBytesRead, std::uint32_t* pnMinNumberOfBytesNeeded);
[[nodiscard]] inline std::expected<TFnReadEventLogA, LoadError> ResolveReadEventLogA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReadEventLogA>(s_cache, ModuleName, "ReadEventLogA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeReadEventLogA(HANDLE hEventLog, std::uint32_t dwReadFlags, std::uint32_t dwRecordOffset, void* buffer, std::uint32_t nNumberOfBytesToRead, std::uint32_t* pnBytesRead, std::uint32_t* pnMinNumberOfBytesNeeded) noexcept
{
    const auto fn = ResolveReadEventLogA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEventLog, dwReadFlags, dwRecordOffset, buffer, nNumberOfBytesToRead, pnBytesRead, pnMinNumberOfBytesNeeded);
}
/// @brief Dynamic wrapper for `ReadEventLogW` (ord=1599 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnReadEventLogW = std::int32_t(CBNT_WINAPI*)(HANDLE hEventLog, std::uint32_t dwReadFlags, std::uint32_t dwRecordOffset, void* buffer, std::uint32_t nNumberOfBytesToRead, std::uint32_t* pnBytesRead, std::uint32_t* pnMinNumberOfBytesNeeded);
[[nodiscard]] inline std::expected<TFnReadEventLogW, LoadError> ResolveReadEventLogW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReadEventLogW>(s_cache, ModuleName, "ReadEventLogW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeReadEventLogW(HANDLE hEventLog, std::uint32_t dwReadFlags, std::uint32_t dwRecordOffset, void* buffer, std::uint32_t nNumberOfBytesToRead, std::uint32_t* pnBytesRead, std::uint32_t* pnMinNumberOfBytesNeeded) noexcept
{
    const auto fn = ResolveReadEventLogW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEventLog, dwReadFlags, dwRecordOffset, buffer, nNumberOfBytesToRead, pnBytesRead, pnMinNumberOfBytesNeeded);
}
/// @brief Dynamic wrapper for `RegCloseKey` (ord=1600 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRegCloseKey = std::int32_t(CBNT_WINAPI*)(HKEY hKey);
[[nodiscard]] inline std::expected<TFnRegCloseKey, LoadError> ResolveRegCloseKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegCloseKey>(s_cache, ModuleName, "RegCloseKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegCloseKey(HKEY hKey) noexcept
{
    const auto fn = ResolveRegCloseKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey);
}
/// @brief Dynamic wrapper for `RegConnectRegistryA` (ord=1601 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegConnectRegistryA = std::int32_t(CBNT_WINAPI*)(const char* machineName, HKEY hKey, HKEY* phkResult);
[[nodiscard]] inline std::expected<TFnRegConnectRegistryA, LoadError> ResolveRegConnectRegistryA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegConnectRegistryA>(s_cache, ModuleName, "RegConnectRegistryA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegConnectRegistryA(const char* machineName, HKEY hKey, HKEY* phkResult) noexcept
{
    const auto fn = ResolveRegConnectRegistryA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineName, hKey, phkResult);
}
/// @brief Dynamic wrapper for `RegConnectRegistryExA` (ord=1602 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRegConnectRegistryExA = std::int32_t(CBNT_WINAPI*)(const char* machineName, HKEY hKey, std::uint32_t flags, HKEY* phkResult);
[[nodiscard]] inline std::expected<TFnRegConnectRegistryExA, LoadError> ResolveRegConnectRegistryExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegConnectRegistryExA>(s_cache, ModuleName, "RegConnectRegistryExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegConnectRegistryExA(const char* machineName, HKEY hKey, std::uint32_t flags, HKEY* phkResult) noexcept
{
    const auto fn = ResolveRegConnectRegistryExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineName, hKey, flags, phkResult);
}
/// @brief Dynamic wrapper for `RegConnectRegistryExW` (ord=1603 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRegConnectRegistryExW = std::int32_t(CBNT_WINAPI*)(const wchar_t* machineName, HKEY hKey, std::uint32_t flags, HKEY* phkResult);
[[nodiscard]] inline std::expected<TFnRegConnectRegistryExW, LoadError> ResolveRegConnectRegistryExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegConnectRegistryExW>(s_cache, ModuleName, "RegConnectRegistryExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegConnectRegistryExW(const wchar_t* machineName, HKEY hKey, std::uint32_t flags, HKEY* phkResult) noexcept
{
    const auto fn = ResolveRegConnectRegistryExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineName, hKey, flags, phkResult);
}
/// @brief Dynamic wrapper for `RegConnectRegistryW` (ord=1604 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegConnectRegistryW = std::int32_t(CBNT_WINAPI*)(const wchar_t* machineName, HKEY hKey, HKEY* phkResult);
[[nodiscard]] inline std::expected<TFnRegConnectRegistryW, LoadError> ResolveRegConnectRegistryW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegConnectRegistryW>(s_cache, ModuleName, "RegConnectRegistryW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegConnectRegistryW(const wchar_t* machineName, HKEY hKey, HKEY* phkResult) noexcept
{
    const auto fn = ResolveRegConnectRegistryW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineName, hKey, phkResult);
}
/// @brief Dynamic wrapper for `RegCopyTreeA` (ord=1605 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegCopyTreeA = std::int32_t(CBNT_WINAPI*)(HKEY hKeySrc, const char* subKey, HKEY hKeyDest);
[[nodiscard]] inline std::expected<TFnRegCopyTreeA, LoadError> ResolveRegCopyTreeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegCopyTreeA>(s_cache, ModuleName, "RegCopyTreeA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegCopyTreeA(HKEY hKeySrc, const char* subKey, HKEY hKeyDest) noexcept
{
    const auto fn = ResolveRegCopyTreeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKeySrc, subKey, hKeyDest);
}
/// @brief Dynamic wrapper for `RegCopyTreeW` (ord=1606 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegCopyTreeW = std::int32_t(CBNT_WINAPI*)(HKEY hKeySrc, const wchar_t* subKey, HKEY hKeyDest);
[[nodiscard]] inline std::expected<TFnRegCopyTreeW, LoadError> ResolveRegCopyTreeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegCopyTreeW>(s_cache, ModuleName, "RegCopyTreeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegCopyTreeW(HKEY hKeySrc, const wchar_t* subKey, HKEY hKeyDest) noexcept
{
    const auto fn = ResolveRegCopyTreeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKeySrc, subKey, hKeyDest);
}
/// @brief Dynamic wrapper for `RegCreateKeyA` (ord=1607 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegCreateKeyA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, HKEY* phkResult);
[[nodiscard]] inline std::expected<TFnRegCreateKeyA, LoadError> ResolveRegCreateKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegCreateKeyA>(s_cache, ModuleName, "RegCreateKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegCreateKeyA(HKEY hKey, const char* subKey, HKEY* phkResult) noexcept
{
    const auto fn = ResolveRegCreateKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, phkResult);
}
/// @brief Dynamic wrapper for `RegCreateKeyExA` (ord=1608 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnRegCreateKeyExA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, std::uint32_t reserved, char* buffer, std::uint32_t dwOptions, std::uint32_t samDesired, const SECURITY_ATTRIBUTES* securityAttributes, HKEY* phkResult, std::uint32_t* disposition);
[[nodiscard]] inline std::expected<TFnRegCreateKeyExA, LoadError> ResolveRegCreateKeyExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegCreateKeyExA>(s_cache, ModuleName, "RegCreateKeyExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegCreateKeyExA(HKEY hKey, const char* subKey, std::uint32_t reserved, char* buffer, std::uint32_t dwOptions, std::uint32_t samDesired, const SECURITY_ATTRIBUTES* securityAttributes, HKEY* phkResult, std::uint32_t* disposition) noexcept
{
    const auto fn = ResolveRegCreateKeyExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, reserved, buffer, dwOptions, samDesired, securityAttributes, phkResult, disposition);
}
/// @brief Dynamic wrapper for `RegCreateKeyExW` (ord=1609 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnRegCreateKeyExW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, std::uint32_t reserved, wchar_t* wideBuffer, std::uint32_t dwOptions, std::uint32_t samDesired, const SECURITY_ATTRIBUTES* securityAttributes, HKEY* phkResult, std::uint32_t* disposition);
[[nodiscard]] inline std::expected<TFnRegCreateKeyExW, LoadError> ResolveRegCreateKeyExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegCreateKeyExW>(s_cache, ModuleName, "RegCreateKeyExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegCreateKeyExW(HKEY hKey, const wchar_t* subKey, std::uint32_t reserved, wchar_t* wideBuffer, std::uint32_t dwOptions, std::uint32_t samDesired, const SECURITY_ATTRIBUTES* securityAttributes, HKEY* phkResult, std::uint32_t* disposition) noexcept
{
    const auto fn = ResolveRegCreateKeyExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, reserved, wideBuffer, dwOptions, samDesired, securityAttributes, phkResult, disposition);
}
/// @brief Dynamic wrapper for `RegCreateKeyTransactedA` (ord=1610 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnRegCreateKeyTransactedA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, std::uint32_t reserved, char* buffer, std::uint32_t dwOptions, std::uint32_t samDesired, const SECURITY_ATTRIBUTES* securityAttributes, HKEY* phkResult, std::uint32_t* disposition, HANDLE hTransaction, void* pExtendedParemeter);
[[nodiscard]] inline std::expected<TFnRegCreateKeyTransactedA, LoadError> ResolveRegCreateKeyTransactedA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegCreateKeyTransactedA>(s_cache, ModuleName, "RegCreateKeyTransactedA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegCreateKeyTransactedA(HKEY hKey, const char* subKey, std::uint32_t reserved, char* buffer, std::uint32_t dwOptions, std::uint32_t samDesired, const SECURITY_ATTRIBUTES* securityAttributes, HKEY* phkResult, std::uint32_t* disposition, HANDLE hTransaction, void* pExtendedParemeter) noexcept
{
    const auto fn = ResolveRegCreateKeyTransactedA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, reserved, buffer, dwOptions, samDesired, securityAttributes, phkResult, disposition, hTransaction, pExtendedParemeter);
}
/// @brief Dynamic wrapper for `RegCreateKeyTransactedW` (ord=1611 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnRegCreateKeyTransactedW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, std::uint32_t reserved, wchar_t* wideBuffer, std::uint32_t dwOptions, std::uint32_t samDesired, const SECURITY_ATTRIBUTES* securityAttributes, HKEY* phkResult, std::uint32_t* disposition, HANDLE hTransaction, void* pExtendedParemeter);
[[nodiscard]] inline std::expected<TFnRegCreateKeyTransactedW, LoadError> ResolveRegCreateKeyTransactedW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegCreateKeyTransactedW>(s_cache, ModuleName, "RegCreateKeyTransactedW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegCreateKeyTransactedW(HKEY hKey, const wchar_t* subKey, std::uint32_t reserved, wchar_t* wideBuffer, std::uint32_t dwOptions, std::uint32_t samDesired, const SECURITY_ATTRIBUTES* securityAttributes, HKEY* phkResult, std::uint32_t* disposition, HANDLE hTransaction, void* pExtendedParemeter) noexcept
{
    const auto fn = ResolveRegCreateKeyTransactedW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, reserved, wideBuffer, dwOptions, samDesired, securityAttributes, phkResult, disposition, hTransaction, pExtendedParemeter);
}
/// @brief Dynamic wrapper for `RegCreateKeyW` (ord=1612 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegCreateKeyW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, HKEY* phkResult);
[[nodiscard]] inline std::expected<TFnRegCreateKeyW, LoadError> ResolveRegCreateKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegCreateKeyW>(s_cache, ModuleName, "RegCreateKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegCreateKeyW(HKEY hKey, const wchar_t* subKey, HKEY* phkResult) noexcept
{
    const auto fn = ResolveRegCreateKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, phkResult);
}
/// @brief Dynamic wrapper for `RegDeleteKeyA` (ord=1613 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegDeleteKeyA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey);
[[nodiscard]] inline std::expected<TFnRegDeleteKeyA, LoadError> ResolveRegDeleteKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegDeleteKeyA>(s_cache, ModuleName, "RegDeleteKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegDeleteKeyA(HKEY hKey, const char* subKey) noexcept
{
    const auto fn = ResolveRegDeleteKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey);
}
/// @brief Dynamic wrapper for `RegDeleteKeyExA` (ord=1614 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRegDeleteKeyExA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, std::uint32_t samDesired, std::uint32_t reserved);
[[nodiscard]] inline std::expected<TFnRegDeleteKeyExA, LoadError> ResolveRegDeleteKeyExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegDeleteKeyExA>(s_cache, ModuleName, "RegDeleteKeyExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegDeleteKeyExA(HKEY hKey, const char* subKey, std::uint32_t samDesired, std::uint32_t reserved) noexcept
{
    const auto fn = ResolveRegDeleteKeyExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, samDesired, reserved);
}
/// @brief Dynamic wrapper for `RegDeleteKeyExW` (ord=1615 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRegDeleteKeyExW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, std::uint32_t samDesired, std::uint32_t reserved);
[[nodiscard]] inline std::expected<TFnRegDeleteKeyExW, LoadError> ResolveRegDeleteKeyExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegDeleteKeyExW>(s_cache, ModuleName, "RegDeleteKeyExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegDeleteKeyExW(HKEY hKey, const wchar_t* subKey, std::uint32_t samDesired, std::uint32_t reserved) noexcept
{
    const auto fn = ResolveRegDeleteKeyExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, samDesired, reserved);
}
/// @brief Dynamic wrapper for `RegDeleteKeyTransactedA` (ord=1616 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRegDeleteKeyTransactedA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, std::uint32_t samDesired, std::uint32_t reserved, HANDLE hTransaction, void* pExtendedParameter);
[[nodiscard]] inline std::expected<TFnRegDeleteKeyTransactedA, LoadError> ResolveRegDeleteKeyTransactedA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegDeleteKeyTransactedA>(s_cache, ModuleName, "RegDeleteKeyTransactedA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegDeleteKeyTransactedA(HKEY hKey, const char* subKey, std::uint32_t samDesired, std::uint32_t reserved, HANDLE hTransaction, void* pExtendedParameter) noexcept
{
    const auto fn = ResolveRegDeleteKeyTransactedA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, samDesired, reserved, hTransaction, pExtendedParameter);
}
/// @brief Dynamic wrapper for `RegDeleteKeyTransactedW` (ord=1617 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRegDeleteKeyTransactedW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, std::uint32_t samDesired, std::uint32_t reserved, HANDLE hTransaction, void* pExtendedParameter);
[[nodiscard]] inline std::expected<TFnRegDeleteKeyTransactedW, LoadError> ResolveRegDeleteKeyTransactedW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegDeleteKeyTransactedW>(s_cache, ModuleName, "RegDeleteKeyTransactedW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegDeleteKeyTransactedW(HKEY hKey, const wchar_t* subKey, std::uint32_t samDesired, std::uint32_t reserved, HANDLE hTransaction, void* pExtendedParameter) noexcept
{
    const auto fn = ResolveRegDeleteKeyTransactedW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, samDesired, reserved, hTransaction, pExtendedParameter);
}
/// @brief Dynamic wrapper for `RegDeleteKeyValueA` (ord=1618 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegDeleteKeyValueA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, const char* valueName);
[[nodiscard]] inline std::expected<TFnRegDeleteKeyValueA, LoadError> ResolveRegDeleteKeyValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegDeleteKeyValueA>(s_cache, ModuleName, "RegDeleteKeyValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegDeleteKeyValueA(HKEY hKey, const char* subKey, const char* valueName) noexcept
{
    const auto fn = ResolveRegDeleteKeyValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, valueName);
}
/// @brief Dynamic wrapper for `RegDeleteKeyValueW` (ord=1619 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegDeleteKeyValueW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, const wchar_t* valueName);
[[nodiscard]] inline std::expected<TFnRegDeleteKeyValueW, LoadError> ResolveRegDeleteKeyValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegDeleteKeyValueW>(s_cache, ModuleName, "RegDeleteKeyValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegDeleteKeyValueW(HKEY hKey, const wchar_t* subKey, const wchar_t* valueName) noexcept
{
    const auto fn = ResolveRegDeleteKeyValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, valueName);
}
/// @brief Dynamic wrapper for `RegDeleteKeyW` (ord=1620 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegDeleteKeyW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey);
[[nodiscard]] inline std::expected<TFnRegDeleteKeyW, LoadError> ResolveRegDeleteKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegDeleteKeyW>(s_cache, ModuleName, "RegDeleteKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegDeleteKeyW(HKEY hKey, const wchar_t* subKey) noexcept
{
    const auto fn = ResolveRegDeleteKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey);
}
/// @brief Dynamic wrapper for `RegDeleteTreeA` (ord=1621 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegDeleteTreeA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey);
[[nodiscard]] inline std::expected<TFnRegDeleteTreeA, LoadError> ResolveRegDeleteTreeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegDeleteTreeA>(s_cache, ModuleName, "RegDeleteTreeA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegDeleteTreeA(HKEY hKey, const char* subKey) noexcept
{
    const auto fn = ResolveRegDeleteTreeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey);
}
/// @brief Dynamic wrapper for `RegDeleteTreeW` (ord=1622 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegDeleteTreeW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey);
[[nodiscard]] inline std::expected<TFnRegDeleteTreeW, LoadError> ResolveRegDeleteTreeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegDeleteTreeW>(s_cache, ModuleName, "RegDeleteTreeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegDeleteTreeW(HKEY hKey, const wchar_t* subKey) noexcept
{
    const auto fn = ResolveRegDeleteTreeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey);
}
/// @brief Dynamic wrapper for `RegDeleteValueA` (ord=1623 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegDeleteValueA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* valueName);
[[nodiscard]] inline std::expected<TFnRegDeleteValueA, LoadError> ResolveRegDeleteValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegDeleteValueA>(s_cache, ModuleName, "RegDeleteValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegDeleteValueA(HKEY hKey, const char* valueName) noexcept
{
    const auto fn = ResolveRegDeleteValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, valueName);
}
/// @brief Dynamic wrapper for `RegDeleteValueW` (ord=1624 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegDeleteValueW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* valueName);
[[nodiscard]] inline std::expected<TFnRegDeleteValueW, LoadError> ResolveRegDeleteValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegDeleteValueW>(s_cache, ModuleName, "RegDeleteValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegDeleteValueW(HKEY hKey, const wchar_t* valueName) noexcept
{
    const auto fn = ResolveRegDeleteValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, valueName);
}
/// @brief Dynamic wrapper for `RegDisablePredefinedCache` (ord=1625 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRegDisablePredefinedCache = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRegDisablePredefinedCache, LoadError> ResolveRegDisablePredefinedCache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegDisablePredefinedCache>(s_cache, ModuleName, "RegDisablePredefinedCache");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegDisablePredefinedCache() noexcept
{
    const auto fn = ResolveRegDisablePredefinedCache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `RegDisablePredefinedCacheEx` (ord=1626 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRegDisablePredefinedCacheEx = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRegDisablePredefinedCacheEx, LoadError> ResolveRegDisablePredefinedCacheEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegDisablePredefinedCacheEx>(s_cache, ModuleName, "RegDisablePredefinedCacheEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegDisablePredefinedCacheEx() noexcept
{
    const auto fn = ResolveRegDisablePredefinedCacheEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `RegDisableReflectionKey` (ord=1627 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRegDisableReflectionKey = std::int32_t(CBNT_WINAPI*)(HKEY hBase);
[[nodiscard]] inline std::expected<TFnRegDisableReflectionKey, LoadError> ResolveRegDisableReflectionKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegDisableReflectionKey>(s_cache, ModuleName, "RegDisableReflectionKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegDisableReflectionKey(HKEY hBase) noexcept
{
    const auto fn = ResolveRegDisableReflectionKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hBase);
}
/// @brief Dynamic wrapper for `RegEnableReflectionKey` (ord=1628 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRegEnableReflectionKey = std::int32_t(CBNT_WINAPI*)(HKEY hBase);
[[nodiscard]] inline std::expected<TFnRegEnableReflectionKey, LoadError> ResolveRegEnableReflectionKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegEnableReflectionKey>(s_cache, ModuleName, "RegEnableReflectionKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegEnableReflectionKey(HKEY hBase) noexcept
{
    const auto fn = ResolveRegEnableReflectionKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hBase);
}
/// @brief Dynamic wrapper for `RegEnumKeyA` (ord=1629 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRegEnumKeyA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, std::uint32_t dwIndex, char* name, std::uint32_t cchName);
[[nodiscard]] inline std::expected<TFnRegEnumKeyA, LoadError> ResolveRegEnumKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegEnumKeyA>(s_cache, ModuleName, "RegEnumKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegEnumKeyA(HKEY hKey, std::uint32_t dwIndex, char* name, std::uint32_t cchName) noexcept
{
    const auto fn = ResolveRegEnumKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, dwIndex, name, cchName);
}
/// @brief Dynamic wrapper for `RegEnumKeyExA` (ord=1630 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnRegEnumKeyExA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, std::uint32_t dwIndex, char* name, std::uint32_t* name2, std::uint32_t* reserved, char* buffer, std::uint32_t* outValue, FILETIME* lastWriteTime);
[[nodiscard]] inline std::expected<TFnRegEnumKeyExA, LoadError> ResolveRegEnumKeyExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegEnumKeyExA>(s_cache, ModuleName, "RegEnumKeyExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegEnumKeyExA(HKEY hKey, std::uint32_t dwIndex, char* name, std::uint32_t* name2, std::uint32_t* reserved, char* buffer, std::uint32_t* outValue, FILETIME* lastWriteTime) noexcept
{
    const auto fn = ResolveRegEnumKeyExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, dwIndex, name, name2, reserved, buffer, outValue, lastWriteTime);
}
/// @brief Dynamic wrapper for `RegEnumKeyExW` (ord=1631 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnRegEnumKeyExW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, std::uint32_t dwIndex, wchar_t* name, std::uint32_t* name2, std::uint32_t* reserved, wchar_t* wideBuffer, std::uint32_t* outValue, FILETIME* lastWriteTime);
[[nodiscard]] inline std::expected<TFnRegEnumKeyExW, LoadError> ResolveRegEnumKeyExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegEnumKeyExW>(s_cache, ModuleName, "RegEnumKeyExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegEnumKeyExW(HKEY hKey, std::uint32_t dwIndex, wchar_t* name, std::uint32_t* name2, std::uint32_t* reserved, wchar_t* wideBuffer, std::uint32_t* outValue, FILETIME* lastWriteTime) noexcept
{
    const auto fn = ResolveRegEnumKeyExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, dwIndex, name, name2, reserved, wideBuffer, outValue, lastWriteTime);
}
/// @brief Dynamic wrapper for `RegEnumKeyW` (ord=1632 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRegEnumKeyW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, std::uint32_t dwIndex, wchar_t* name, std::uint32_t cchName);
[[nodiscard]] inline std::expected<TFnRegEnumKeyW, LoadError> ResolveRegEnumKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegEnumKeyW>(s_cache, ModuleName, "RegEnumKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegEnumKeyW(HKEY hKey, std::uint32_t dwIndex, wchar_t* name, std::uint32_t cchName) noexcept
{
    const auto fn = ResolveRegEnumKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, dwIndex, name, cchName);
}
/// @brief Dynamic wrapper for `RegEnumValueA` (ord=1633 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnRegEnumValueA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, std::uint32_t dwIndex, char* valueName, std::uint32_t* valueName2, std::uint32_t* reserved, std::uint32_t* type, std::uint8_t* data, std::uint32_t* data2);
[[nodiscard]] inline std::expected<TFnRegEnumValueA, LoadError> ResolveRegEnumValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegEnumValueA>(s_cache, ModuleName, "RegEnumValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegEnumValueA(HKEY hKey, std::uint32_t dwIndex, char* valueName, std::uint32_t* valueName2, std::uint32_t* reserved, std::uint32_t* type, std::uint8_t* data, std::uint32_t* data2) noexcept
{
    const auto fn = ResolveRegEnumValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, dwIndex, valueName, valueName2, reserved, type, data, data2);
}
/// @brief Dynamic wrapper for `RegEnumValueW` (ord=1634 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnRegEnumValueW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, std::uint32_t dwIndex, wchar_t* valueName, std::uint32_t* valueName2, std::uint32_t* reserved, std::uint32_t* type, std::uint8_t* data, std::uint32_t* data2);
[[nodiscard]] inline std::expected<TFnRegEnumValueW, LoadError> ResolveRegEnumValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegEnumValueW>(s_cache, ModuleName, "RegEnumValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegEnumValueW(HKEY hKey, std::uint32_t dwIndex, wchar_t* valueName, std::uint32_t* valueName2, std::uint32_t* reserved, std::uint32_t* type, std::uint8_t* data, std::uint32_t* data2) noexcept
{
    const auto fn = ResolveRegEnumValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, dwIndex, valueName, valueName2, reserved, type, data, data2);
}
/// @brief Dynamic wrapper for `RegFlushKey` (ord=1635 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRegFlushKey = std::int32_t(CBNT_WINAPI*)(HKEY hKey);
[[nodiscard]] inline std::expected<TFnRegFlushKey, LoadError> ResolveRegFlushKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegFlushKey>(s_cache, ModuleName, "RegFlushKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegFlushKey(HKEY hKey) noexcept
{
    const auto fn = ResolveRegFlushKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey);
}
/// @brief Dynamic wrapper for `RegGetKeySecurity` (ord=1636 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnRegGetKeySecurity = std::int32_t(CBNT_WINAPI*)(HKEY hKey, std::uint32_t securityInformation, void* pSecurityDescriptor, std::uint32_t* securityDescriptor);
[[nodiscard]] inline std::expected<TFnRegGetKeySecurity, LoadError> ResolveRegGetKeySecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegGetKeySecurity>(s_cache, ModuleName, "RegGetKeySecurity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegGetKeySecurity(HKEY hKey, std::uint32_t securityInformation, void* pSecurityDescriptor, std::uint32_t* securityDescriptor) noexcept
{
    const auto fn = ResolveRegGetKeySecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, securityInformation, pSecurityDescriptor, securityDescriptor);
}
/// @brief Dynamic wrapper for `RegGetValueA` (ord=1637 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnRegGetValueA = std::int32_t(CBNT_WINAPI*)(HKEY hkey, const char* subKey, const char* value, std::uint32_t dwFlags, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData);
[[nodiscard]] inline std::expected<TFnRegGetValueA, LoadError> ResolveRegGetValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegGetValueA>(s_cache, ModuleName, "RegGetValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegGetValueA(HKEY hkey, const char* subKey, const char* value, std::uint32_t dwFlags, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData) noexcept
{
    const auto fn = ResolveRegGetValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, subKey, value, dwFlags, pdwType, pvData, pcbData);
}
/// @brief Dynamic wrapper for `RegGetValueW` (ord=1638 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnRegGetValueW = std::int32_t(CBNT_WINAPI*)(HKEY hkey, const wchar_t* subKey, const wchar_t* value, std::uint32_t dwFlags, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData);
[[nodiscard]] inline std::expected<TFnRegGetValueW, LoadError> ResolveRegGetValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegGetValueW>(s_cache, ModuleName, "RegGetValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegGetValueW(HKEY hkey, const wchar_t* subKey, const wchar_t* value, std::uint32_t dwFlags, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData) noexcept
{
    const auto fn = ResolveRegGetValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, subKey, value, dwFlags, pdwType, pvData, pcbData);
}
/// @brief Dynamic wrapper for `RegLoadAppKeyA` (ord=1639 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnRegLoadAppKeyA = std::int32_t(CBNT_WINAPI*)(const char* file, HKEY* phkResult, std::uint32_t samDesired, std::uint32_t dwOptions, std::uint32_t reserved);
[[nodiscard]] inline std::expected<TFnRegLoadAppKeyA, LoadError> ResolveRegLoadAppKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegLoadAppKeyA>(s_cache, ModuleName, "RegLoadAppKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegLoadAppKeyA(const char* file, HKEY* phkResult, std::uint32_t samDesired, std::uint32_t dwOptions, std::uint32_t reserved) noexcept
{
    const auto fn = ResolveRegLoadAppKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, phkResult, samDesired, dwOptions, reserved);
}
/// @brief Dynamic wrapper for `RegLoadAppKeyW` (ord=1640 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnRegLoadAppKeyW = std::int32_t(CBNT_WINAPI*)(const wchar_t* file, HKEY* phkResult, std::uint32_t samDesired, std::uint32_t dwOptions, std::uint32_t reserved);
[[nodiscard]] inline std::expected<TFnRegLoadAppKeyW, LoadError> ResolveRegLoadAppKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegLoadAppKeyW>(s_cache, ModuleName, "RegLoadAppKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegLoadAppKeyW(const wchar_t* file, HKEY* phkResult, std::uint32_t samDesired, std::uint32_t dwOptions, std::uint32_t reserved) noexcept
{
    const auto fn = ResolveRegLoadAppKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, phkResult, samDesired, dwOptions, reserved);
}
/// @brief Dynamic wrapper for `RegLoadKeyA` (ord=1641 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegLoadKeyA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, const char* file);
[[nodiscard]] inline std::expected<TFnRegLoadKeyA, LoadError> ResolveRegLoadKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegLoadKeyA>(s_cache, ModuleName, "RegLoadKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegLoadKeyA(HKEY hKey, const char* subKey, const char* file) noexcept
{
    const auto fn = ResolveRegLoadKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, file);
}
/// @brief Dynamic wrapper for `RegLoadKeyW` (ord=1642 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegLoadKeyW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, const wchar_t* file);
[[nodiscard]] inline std::expected<TFnRegLoadKeyW, LoadError> ResolveRegLoadKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegLoadKeyW>(s_cache, ModuleName, "RegLoadKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegLoadKeyW(HKEY hKey, const wchar_t* subKey, const wchar_t* file) noexcept
{
    const auto fn = ResolveRegLoadKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, file);
}
/// @brief Dynamic wrapper for `RegLoadMUIStringA` (ord=1643 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnRegLoadMUIStringA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* pszValue, char* pszOutBuf, std::uint32_t cbOutBuf, std::uint32_t* pcbData, std::uint32_t flags, const char* pszDirectory);
[[nodiscard]] inline std::expected<TFnRegLoadMUIStringA, LoadError> ResolveRegLoadMUIStringA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegLoadMUIStringA>(s_cache, ModuleName, "RegLoadMUIStringA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegLoadMUIStringA(HKEY hKey, const char* pszValue, char* pszOutBuf, std::uint32_t cbOutBuf, std::uint32_t* pcbData, std::uint32_t flags, const char* pszDirectory) noexcept
{
    const auto fn = ResolveRegLoadMUIStringA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pszValue, pszOutBuf, cbOutBuf, pcbData, flags, pszDirectory);
}
/// @brief Dynamic wrapper for `RegLoadMUIStringW` (ord=1644 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnRegLoadMUIStringW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* pszValue, wchar_t* pszOutBuf, std::uint32_t cbOutBuf, std::uint32_t* pcbData, std::uint32_t flags, const wchar_t* pszDirectory);
[[nodiscard]] inline std::expected<TFnRegLoadMUIStringW, LoadError> ResolveRegLoadMUIStringW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegLoadMUIStringW>(s_cache, ModuleName, "RegLoadMUIStringW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegLoadMUIStringW(HKEY hKey, const wchar_t* pszValue, wchar_t* pszOutBuf, std::uint32_t cbOutBuf, std::uint32_t* pcbData, std::uint32_t flags, const wchar_t* pszDirectory) noexcept
{
    const auto fn = ResolveRegLoadMUIStringW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pszValue, pszOutBuf, cbOutBuf, pcbData, flags, pszDirectory);
}
/// @brief Dynamic wrapper for `RegNotifyChangeKeyValue` (ord=1645 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnRegNotifyChangeKeyValue = std::int32_t(CBNT_WINAPI*)(HKEY hKey, std::int32_t bWatchSubtree, std::uint32_t dwNotifyFilter, HANDLE hEvent, std::int32_t fAsynchronous);
[[nodiscard]] inline std::expected<TFnRegNotifyChangeKeyValue, LoadError> ResolveRegNotifyChangeKeyValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegNotifyChangeKeyValue>(s_cache, ModuleName, "RegNotifyChangeKeyValue");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegNotifyChangeKeyValue(HKEY hKey, std::int32_t bWatchSubtree, std::uint32_t dwNotifyFilter, HANDLE hEvent, std::int32_t fAsynchronous) noexcept
{
    const auto fn = ResolveRegNotifyChangeKeyValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, bWatchSubtree, dwNotifyFilter, hEvent, fAsynchronous);
}
/// @brief Dynamic wrapper for `RegOpenCurrentUser` (ord=1646 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegOpenCurrentUser = std::int32_t(CBNT_WINAPI*)(std::uint32_t samDesired, HKEY* phkResult);
[[nodiscard]] inline std::expected<TFnRegOpenCurrentUser, LoadError> ResolveRegOpenCurrentUser() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegOpenCurrentUser>(s_cache, ModuleName, "RegOpenCurrentUser");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegOpenCurrentUser(std::uint32_t samDesired, HKEY* phkResult) noexcept
{
    const auto fn = ResolveRegOpenCurrentUser();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(samDesired, phkResult);
}
/// @brief Dynamic wrapper for `RegOpenKeyA` (ord=1647 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegOpenKeyA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, HKEY* phkResult);
[[nodiscard]] inline std::expected<TFnRegOpenKeyA, LoadError> ResolveRegOpenKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegOpenKeyA>(s_cache, ModuleName, "RegOpenKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegOpenKeyA(HKEY hKey, const char* subKey, HKEY* phkResult) noexcept
{
    const auto fn = ResolveRegOpenKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, phkResult);
}
/// @brief Dynamic wrapper for `RegOpenKeyExA` (ord=1648 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnRegOpenKeyExA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult);
[[nodiscard]] inline std::expected<TFnRegOpenKeyExA, LoadError> ResolveRegOpenKeyExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegOpenKeyExA>(s_cache, ModuleName, "RegOpenKeyExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegOpenKeyExA(HKEY hKey, const char* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult) noexcept
{
    const auto fn = ResolveRegOpenKeyExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, ulOptions, samDesired, phkResult);
}
/// @brief Dynamic wrapper for `RegOpenKeyExW` (ord=1649 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnRegOpenKeyExW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult);
[[nodiscard]] inline std::expected<TFnRegOpenKeyExW, LoadError> ResolveRegOpenKeyExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegOpenKeyExW>(s_cache, ModuleName, "RegOpenKeyExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegOpenKeyExW(HKEY hKey, const wchar_t* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult) noexcept
{
    const auto fn = ResolveRegOpenKeyExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, ulOptions, samDesired, phkResult);
}
/// @brief Dynamic wrapper for `RegOpenKeyTransactedA` (ord=1650 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnRegOpenKeyTransactedA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult, HANDLE hTransaction, void* pExtendedParemeter);
[[nodiscard]] inline std::expected<TFnRegOpenKeyTransactedA, LoadError> ResolveRegOpenKeyTransactedA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegOpenKeyTransactedA>(s_cache, ModuleName, "RegOpenKeyTransactedA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegOpenKeyTransactedA(HKEY hKey, const char* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult, HANDLE hTransaction, void* pExtendedParemeter) noexcept
{
    const auto fn = ResolveRegOpenKeyTransactedA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, ulOptions, samDesired, phkResult, hTransaction, pExtendedParemeter);
}
/// @brief Dynamic wrapper for `RegOpenKeyTransactedW` (ord=1651 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnRegOpenKeyTransactedW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult, HANDLE hTransaction, void* pExtendedParemeter);
[[nodiscard]] inline std::expected<TFnRegOpenKeyTransactedW, LoadError> ResolveRegOpenKeyTransactedW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegOpenKeyTransactedW>(s_cache, ModuleName, "RegOpenKeyTransactedW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegOpenKeyTransactedW(HKEY hKey, const wchar_t* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult, HANDLE hTransaction, void* pExtendedParemeter) noexcept
{
    const auto fn = ResolveRegOpenKeyTransactedW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, ulOptions, samDesired, phkResult, hTransaction, pExtendedParemeter);
}
/// @brief Dynamic wrapper for `RegOpenKeyW` (ord=1652 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegOpenKeyW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, HKEY* phkResult);
[[nodiscard]] inline std::expected<TFnRegOpenKeyW, LoadError> ResolveRegOpenKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegOpenKeyW>(s_cache, ModuleName, "RegOpenKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegOpenKeyW(HKEY hKey, const wchar_t* subKey, HKEY* phkResult) noexcept
{
    const auto fn = ResolveRegOpenKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, phkResult);
}
/// @brief Dynamic wrapper for `RegOpenUserClassesRoot` (ord=1653 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRegOpenUserClassesRoot = std::int32_t(CBNT_WINAPI*)(HANDLE hToken, std::uint32_t dwOptions, std::uint32_t samDesired, HKEY* phkResult);
[[nodiscard]] inline std::expected<TFnRegOpenUserClassesRoot, LoadError> ResolveRegOpenUserClassesRoot() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegOpenUserClassesRoot>(s_cache, ModuleName, "RegOpenUserClassesRoot");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegOpenUserClassesRoot(HANDLE hToken, std::uint32_t dwOptions, std::uint32_t samDesired, HKEY* phkResult) noexcept
{
    const auto fn = ResolveRegOpenUserClassesRoot();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hToken, dwOptions, samDesired, phkResult);
}
/// @brief Dynamic wrapper for `RegOverridePredefKey` (ord=1654 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegOverridePredefKey = std::int32_t(CBNT_WINAPI*)(HKEY hKey, HKEY hNewHKey);
[[nodiscard]] inline std::expected<TFnRegOverridePredefKey, LoadError> ResolveRegOverridePredefKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegOverridePredefKey>(s_cache, ModuleName, "RegOverridePredefKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegOverridePredefKey(HKEY hKey, HKEY hNewHKey) noexcept
{
    const auto fn = ResolveRegOverridePredefKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, hNewHKey);
}
/// @brief Dynamic wrapper for `RegQueryInfoKeyA` (ord=1655 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=48B).
using TFnRegQueryInfoKeyA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, char* buffer, std::uint32_t* outValue, std::uint32_t* reserved, std::uint32_t* cSubKeys, std::uint32_t* maxSubKeyLen, std::uint32_t* maxClassLen, std::uint32_t* cValues, std::uint32_t* maxValueNameLen, std::uint32_t* maxValueLen, std::uint32_t* securityDescriptor, void* lastWriteTime);
[[nodiscard]] inline std::expected<TFnRegQueryInfoKeyA, LoadError> ResolveRegQueryInfoKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegQueryInfoKeyA>(s_cache, ModuleName, "RegQueryInfoKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegQueryInfoKeyA(HKEY hKey, char* buffer, std::uint32_t* outValue, std::uint32_t* reserved, std::uint32_t* cSubKeys, std::uint32_t* maxSubKeyLen, std::uint32_t* maxClassLen, std::uint32_t* cValues, std::uint32_t* maxValueNameLen, std::uint32_t* maxValueLen, std::uint32_t* securityDescriptor, void* lastWriteTime) noexcept
{
    const auto fn = ResolveRegQueryInfoKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, buffer, outValue, reserved, cSubKeys, maxSubKeyLen, maxClassLen, cValues, maxValueNameLen, maxValueLen, securityDescriptor, lastWriteTime);
}
/// @brief Dynamic wrapper for `RegQueryInfoKeyW` (ord=1656 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=48B).
using TFnRegQueryInfoKeyW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, wchar_t* wideBuffer, std::uint32_t* outValue, std::uint32_t* reserved, std::uint32_t* cSubKeys, std::uint32_t* maxSubKeyLen, std::uint32_t* maxClassLen, std::uint32_t* cValues, std::uint32_t* maxValueNameLen, std::uint32_t* maxValueLen, std::uint32_t* securityDescriptor, FILETIME* lastWriteTime);
[[nodiscard]] inline std::expected<TFnRegQueryInfoKeyW, LoadError> ResolveRegQueryInfoKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegQueryInfoKeyW>(s_cache, ModuleName, "RegQueryInfoKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegQueryInfoKeyW(HKEY hKey, wchar_t* wideBuffer, std::uint32_t* outValue, std::uint32_t* reserved, std::uint32_t* cSubKeys, std::uint32_t* maxSubKeyLen, std::uint32_t* maxClassLen, std::uint32_t* cValues, std::uint32_t* maxValueNameLen, std::uint32_t* maxValueLen, std::uint32_t* securityDescriptor, FILETIME* lastWriteTime) noexcept
{
    const auto fn = ResolveRegQueryInfoKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, wideBuffer, outValue, reserved, cSubKeys, maxSubKeyLen, maxClassLen, cValues, maxValueNameLen, maxValueLen, securityDescriptor, lastWriteTime);
}
/// @brief Dynamic wrapper for `RegQueryMultipleValuesA` (ord=1657 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnRegQueryMultipleValuesA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, void* val_list, std::uint32_t num_vals, char* valueBuf, std::uint32_t* ldwTotsize);
[[nodiscard]] inline std::expected<TFnRegQueryMultipleValuesA, LoadError> ResolveRegQueryMultipleValuesA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegQueryMultipleValuesA>(s_cache, ModuleName, "RegQueryMultipleValuesA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegQueryMultipleValuesA(HKEY hKey, void* val_list, std::uint32_t num_vals, char* valueBuf, std::uint32_t* ldwTotsize) noexcept
{
    const auto fn = ResolveRegQueryMultipleValuesA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, val_list, num_vals, valueBuf, ldwTotsize);
}
/// @brief Dynamic wrapper for `RegQueryMultipleValuesW` (ord=1658 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnRegQueryMultipleValuesW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, void* val_list, std::uint32_t num_vals, wchar_t* valueBuf, std::uint32_t* ldwTotsize);
[[nodiscard]] inline std::expected<TFnRegQueryMultipleValuesW, LoadError> ResolveRegQueryMultipleValuesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegQueryMultipleValuesW>(s_cache, ModuleName, "RegQueryMultipleValuesW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegQueryMultipleValuesW(HKEY hKey, void* val_list, std::uint32_t num_vals, wchar_t* valueBuf, std::uint32_t* ldwTotsize) noexcept
{
    const auto fn = ResolveRegQueryMultipleValuesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, val_list, num_vals, valueBuf, ldwTotsize);
}
/// @brief Dynamic wrapper for `RegQueryReflectionKey` (ord=1659 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegQueryReflectionKey = std::int32_t(CBNT_WINAPI*)(HKEY hBase, std::int32_t* bIsReflectionDisabled);
[[nodiscard]] inline std::expected<TFnRegQueryReflectionKey, LoadError> ResolveRegQueryReflectionKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegQueryReflectionKey>(s_cache, ModuleName, "RegQueryReflectionKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegQueryReflectionKey(HKEY hBase, std::int32_t* bIsReflectionDisabled) noexcept
{
    const auto fn = ResolveRegQueryReflectionKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hBase, bIsReflectionDisabled);
}
/// @brief Dynamic wrapper for `RegQueryValueA` (ord=1660 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnRegQueryValueA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, char* data, std::int32_t* data2);
[[nodiscard]] inline std::expected<TFnRegQueryValueA, LoadError> ResolveRegQueryValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegQueryValueA>(s_cache, ModuleName, "RegQueryValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegQueryValueA(HKEY hKey, const char* subKey, char* data, std::int32_t* data2) noexcept
{
    const auto fn = ResolveRegQueryValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, data, data2);
}
/// @brief Dynamic wrapper for `RegQueryValueExA` (ord=1661 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnRegQueryValueExA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* valueName, std::uint32_t* reserved, std::uint32_t* type, std::uint8_t* data, std::uint32_t* data2);
[[nodiscard]] inline std::expected<TFnRegQueryValueExA, LoadError> ResolveRegQueryValueExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegQueryValueExA>(s_cache, ModuleName, "RegQueryValueExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegQueryValueExA(HKEY hKey, const char* valueName, std::uint32_t* reserved, std::uint32_t* type, std::uint8_t* data, std::uint32_t* data2) noexcept
{
    const auto fn = ResolveRegQueryValueExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, valueName, reserved, type, data, data2);
}
/// @brief Dynamic wrapper for `RegQueryValueExW` (ord=1662 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnRegQueryValueExW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* valueName, std::uint32_t* reserved, std::uint32_t* type, std::uint8_t* data, std::uint32_t* data2);
[[nodiscard]] inline std::expected<TFnRegQueryValueExW, LoadError> ResolveRegQueryValueExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegQueryValueExW>(s_cache, ModuleName, "RegQueryValueExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegQueryValueExW(HKEY hKey, const wchar_t* valueName, std::uint32_t* reserved, std::uint32_t* type, std::uint8_t* data, std::uint32_t* data2) noexcept
{
    const auto fn = ResolveRegQueryValueExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, valueName, reserved, type, data, data2);
}
/// @brief Dynamic wrapper for `RegQueryValueW` (ord=1663 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnRegQueryValueW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, wchar_t* data, std::int32_t* data2);
[[nodiscard]] inline std::expected<TFnRegQueryValueW, LoadError> ResolveRegQueryValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegQueryValueW>(s_cache, ModuleName, "RegQueryValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegQueryValueW(HKEY hKey, const wchar_t* subKey, wchar_t* data, std::int32_t* data2) noexcept
{
    const auto fn = ResolveRegQueryValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, data, data2);
}
/// @brief Dynamic wrapper for `RegRenameKey` (ord=1664 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegRenameKey = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKeyName, const wchar_t* newKeyName);
[[nodiscard]] inline std::expected<TFnRegRenameKey, LoadError> ResolveRegRenameKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegRenameKey>(s_cache, ModuleName, "RegRenameKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegRenameKey(HKEY hKey, const wchar_t* subKeyName, const wchar_t* newKeyName) noexcept
{
    const auto fn = ResolveRegRenameKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKeyName, newKeyName);
}
/// @brief Dynamic wrapper for `RegReplaceKeyA` (ord=1665 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRegReplaceKeyA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, const char* newFile, const char* oldFile);
[[nodiscard]] inline std::expected<TFnRegReplaceKeyA, LoadError> ResolveRegReplaceKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegReplaceKeyA>(s_cache, ModuleName, "RegReplaceKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegReplaceKeyA(HKEY hKey, const char* subKey, const char* newFile, const char* oldFile) noexcept
{
    const auto fn = ResolveRegReplaceKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, newFile, oldFile);
}
/// @brief Dynamic wrapper for `RegReplaceKeyW` (ord=1666 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRegReplaceKeyW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, const wchar_t* newFile, const wchar_t* oldFile);
[[nodiscard]] inline std::expected<TFnRegReplaceKeyW, LoadError> ResolveRegReplaceKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegReplaceKeyW>(s_cache, ModuleName, "RegReplaceKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegReplaceKeyW(HKEY hKey, const wchar_t* subKey, const wchar_t* newFile, const wchar_t* oldFile) noexcept
{
    const auto fn = ResolveRegReplaceKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, newFile, oldFile);
}
/// @brief Dynamic wrapper for `RegRestoreKeyA` (ord=1667 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegRestoreKeyA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* file, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnRegRestoreKeyA, LoadError> ResolveRegRestoreKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegRestoreKeyA>(s_cache, ModuleName, "RegRestoreKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegRestoreKeyA(HKEY hKey, const char* file, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveRegRestoreKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, file, dwFlags);
}
/// @brief Dynamic wrapper for `RegRestoreKeyW` (ord=1668 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegRestoreKeyW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* file, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnRegRestoreKeyW, LoadError> ResolveRegRestoreKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegRestoreKeyW>(s_cache, ModuleName, "RegRestoreKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegRestoreKeyW(HKEY hKey, const wchar_t* file, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveRegRestoreKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, file, dwFlags);
}
/// @brief Dynamic wrapper for `RegSaveKeyA` (ord=1669 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegSaveKeyA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* file, const SECURITY_ATTRIBUTES* securityAttributes);
[[nodiscard]] inline std::expected<TFnRegSaveKeyA, LoadError> ResolveRegSaveKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegSaveKeyA>(s_cache, ModuleName, "RegSaveKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegSaveKeyA(HKEY hKey, const char* file, const SECURITY_ATTRIBUTES* securityAttributes) noexcept
{
    const auto fn = ResolveRegSaveKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, file, securityAttributes);
}
/// @brief Dynamic wrapper for `RegSaveKeyExA` (ord=1670 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRegSaveKeyExA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* file, const SECURITY_ATTRIBUTES* securityAttributes, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnRegSaveKeyExA, LoadError> ResolveRegSaveKeyExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegSaveKeyExA>(s_cache, ModuleName, "RegSaveKeyExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegSaveKeyExA(HKEY hKey, const char* file, const SECURITY_ATTRIBUTES* securityAttributes, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRegSaveKeyExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, file, securityAttributes, flags);
}
/// @brief Dynamic wrapper for `RegSaveKeyExW` (ord=1671 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRegSaveKeyExW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* file, const SECURITY_ATTRIBUTES* securityAttributes, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnRegSaveKeyExW, LoadError> ResolveRegSaveKeyExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegSaveKeyExW>(s_cache, ModuleName, "RegSaveKeyExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegSaveKeyExW(HKEY hKey, const wchar_t* file, const SECURITY_ATTRIBUTES* securityAttributes, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRegSaveKeyExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, file, securityAttributes, flags);
}
/// @brief Dynamic wrapper for `RegSaveKeyW` (ord=1672 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegSaveKeyW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* file, const SECURITY_ATTRIBUTES* securityAttributes);
[[nodiscard]] inline std::expected<TFnRegSaveKeyW, LoadError> ResolveRegSaveKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegSaveKeyW>(s_cache, ModuleName, "RegSaveKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegSaveKeyW(HKEY hKey, const wchar_t* file, const SECURITY_ATTRIBUTES* securityAttributes) noexcept
{
    const auto fn = ResolveRegSaveKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, file, securityAttributes);
}
/// @brief Dynamic wrapper for `RegSetKeySecurity` (ord=1673 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRegSetKeySecurity = std::int32_t(CBNT_WINAPI*)(HKEY hKey, std::uint32_t securityInformation, void* pSecurityDescriptor);
[[nodiscard]] inline std::expected<TFnRegSetKeySecurity, LoadError> ResolveRegSetKeySecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegSetKeySecurity>(s_cache, ModuleName, "RegSetKeySecurity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegSetKeySecurity(HKEY hKey, std::uint32_t securityInformation, void* pSecurityDescriptor) noexcept
{
    const auto fn = ResolveRegSetKeySecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, securityInformation, pSecurityDescriptor);
}
/// @brief Dynamic wrapper for `RegSetKeyValueA` (ord=1674 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRegSetKeyValueA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, const char* valueName, std::uint32_t dwType, const void* data, std::uint32_t cbData);
[[nodiscard]] inline std::expected<TFnRegSetKeyValueA, LoadError> ResolveRegSetKeyValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegSetKeyValueA>(s_cache, ModuleName, "RegSetKeyValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegSetKeyValueA(HKEY hKey, const char* subKey, const char* valueName, std::uint32_t dwType, const void* data, std::uint32_t cbData) noexcept
{
    const auto fn = ResolveRegSetKeyValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, valueName, dwType, data, cbData);
}
/// @brief Dynamic wrapper for `RegSetKeyValueW` (ord=1675 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRegSetKeyValueW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, const wchar_t* valueName, std::uint32_t dwType, const void* data, std::uint32_t cbData);
[[nodiscard]] inline std::expected<TFnRegSetKeyValueW, LoadError> ResolveRegSetKeyValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegSetKeyValueW>(s_cache, ModuleName, "RegSetKeyValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegSetKeyValueW(HKEY hKey, const wchar_t* subKey, const wchar_t* valueName, std::uint32_t dwType, const void* data, std::uint32_t cbData) noexcept
{
    const auto fn = ResolveRegSetKeyValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, valueName, dwType, data, cbData);
}
/// @brief Dynamic wrapper for `RegSetValueA` (ord=1676 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnRegSetValueA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey, std::uint32_t dwType, const char* data, std::uint32_t cbData);
[[nodiscard]] inline std::expected<TFnRegSetValueA, LoadError> ResolveRegSetValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegSetValueA>(s_cache, ModuleName, "RegSetValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegSetValueA(HKEY hKey, const char* subKey, std::uint32_t dwType, const char* data, std::uint32_t cbData) noexcept
{
    const auto fn = ResolveRegSetValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, dwType, data, cbData);
}
/// @brief Dynamic wrapper for `RegSetValueExA` (ord=1677 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRegSetValueExA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* valueName, std::uint32_t reserved, std::uint32_t dwType, const std::uint8_t* data, std::uint32_t cbData);
[[nodiscard]] inline std::expected<TFnRegSetValueExA, LoadError> ResolveRegSetValueExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegSetValueExA>(s_cache, ModuleName, "RegSetValueExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegSetValueExA(HKEY hKey, const char* valueName, std::uint32_t reserved, std::uint32_t dwType, const std::uint8_t* data, std::uint32_t cbData) noexcept
{
    const auto fn = ResolveRegSetValueExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, valueName, reserved, dwType, data, cbData);
}
/// @brief Dynamic wrapper for `RegSetValueExW` (ord=1678 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnRegSetValueExW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* valueName, std::uint32_t reserved, std::uint32_t dwType, const std::uint8_t* data, std::uint32_t cbData);
[[nodiscard]] inline std::expected<TFnRegSetValueExW, LoadError> ResolveRegSetValueExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegSetValueExW>(s_cache, ModuleName, "RegSetValueExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegSetValueExW(HKEY hKey, const wchar_t* valueName, std::uint32_t reserved, std::uint32_t dwType, const std::uint8_t* data, std::uint32_t cbData) noexcept
{
    const auto fn = ResolveRegSetValueExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, valueName, reserved, dwType, data, cbData);
}
/// @brief Dynamic wrapper for `RegSetValueW` (ord=1679 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnRegSetValueW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, std::uint32_t dwType, const wchar_t* data, std::uint32_t cbData);
[[nodiscard]] inline std::expected<TFnRegSetValueW, LoadError> ResolveRegSetValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegSetValueW>(s_cache, ModuleName, "RegSetValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegSetValueW(HKEY hKey, const wchar_t* subKey, std::uint32_t dwType, const wchar_t* data, std::uint32_t cbData) noexcept
{
    const auto fn = ResolveRegSetValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, dwType, data, cbData);
}
/// @brief Dynamic wrapper for `RegUnLoadKeyA` (ord=1680 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegUnLoadKeyA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* subKey);
[[nodiscard]] inline std::expected<TFnRegUnLoadKeyA, LoadError> ResolveRegUnLoadKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegUnLoadKeyA>(s_cache, ModuleName, "RegUnLoadKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegUnLoadKeyA(HKEY hKey, const char* subKey) noexcept
{
    const auto fn = ResolveRegUnLoadKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey);
}
/// @brief Dynamic wrapper for `RegUnLoadKeyW` (ord=1681 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegUnLoadKeyW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey);
[[nodiscard]] inline std::expected<TFnRegUnLoadKeyW, LoadError> ResolveRegUnLoadKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegUnLoadKeyW>(s_cache, ModuleName, "RegUnLoadKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegUnLoadKeyW(HKEY hKey, const wchar_t* subKey) noexcept
{
    const auto fn = ResolveRegUnLoadKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey);
}
/// @brief Dynamic wrapper for `RegisterEventSourceA` (ord=1682 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegisterEventSourceA = HANDLE(CBNT_WINAPI*)(const char* UNCServerName, const char* sourceName);
[[nodiscard]] inline std::expected<TFnRegisterEventSourceA, LoadError> ResolveRegisterEventSourceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegisterEventSourceA>(s_cache, ModuleName, "RegisterEventSourceA");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeRegisterEventSourceA(const char* UNCServerName, const char* sourceName) noexcept
{
    const auto fn = ResolveRegisterEventSourceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(UNCServerName, sourceName);
}
/// @brief Dynamic wrapper for `RegisterEventSourceW` (ord=1683 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegisterEventSourceW = HANDLE(CBNT_WINAPI*)(const wchar_t* UNCServerName, const wchar_t* sourceName);
[[nodiscard]] inline std::expected<TFnRegisterEventSourceW, LoadError> ResolveRegisterEventSourceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegisterEventSourceW>(s_cache, ModuleName, "RegisterEventSourceW");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeRegisterEventSourceW(const wchar_t* UNCServerName, const wchar_t* sourceName) noexcept
{
    const auto fn = ResolveRegisterEventSourceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(UNCServerName, sourceName);
}
/// @brief Dynamic wrapper for `RegisterIdleTask` (ord=1684 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnRegisterIdleTask = std::uint32_t(CBNT_WINAPI*)(std::int32_t value, std::uintptr_t contextValue, HANDLE* outHandle, HANDLE* outHandle2);
[[nodiscard]] inline std::expected<TFnRegisterIdleTask, LoadError> ResolveRegisterIdleTask() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegisterIdleTask>(s_cache, ModuleName, "RegisterIdleTask");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeRegisterIdleTask(std::int32_t value, std::uintptr_t contextValue, HANDLE* outHandle, HANDLE* outHandle2) noexcept
{
    const auto fn = ResolveRegisterIdleTask();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, contextValue, outHandle, outHandle2);
}
/// @brief Dynamic wrapper for `RegisterServiceCtrlHandlerA` (ord=1685 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `RegisterServiceCtrlHandlerExA` (ord=1686 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `RegisterServiceCtrlHandlerExW` (ord=1687 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `RegisterServiceCtrlHandlerW` (ord=1688 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `RegisterTraceGuidsA` (ord=1689 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=32B | fwd=ntdll.EtwRegisterTraceGuidsA).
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
/// @brief Dynamic wrapper for `RegisterTraceGuidsW` (ord=1690 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=32B | fwd=ntdll.EtwRegisterTraceGuidsW).
using TFnRegisterTraceGuidsW = std::uint32_t(CBNT_WINAPI*)(void* requestAddress, void* requestContext, const GUID* controlGuid, std::uint32_t guidCount, void* traceGuidReg, const wchar_t* mofImagePath, const wchar_t* mofResourceName, std::uint64_t* registrationHandle);
[[nodiscard]] inline std::expected<TFnRegisterTraceGuidsW, LoadError> ResolveRegisterTraceGuidsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegisterTraceGuidsW>(s_cache, ModuleName, "RegisterTraceGuidsW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeRegisterTraceGuidsW(void* requestAddress, void* requestContext, const GUID* controlGuid, std::uint32_t guidCount, void* traceGuidReg, const wchar_t* mofImagePath, const wchar_t* mofResourceName, std::uint64_t* registrationHandle) noexcept
{
    const auto fn = ResolveRegisterTraceGuidsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(requestAddress, requestContext, controlGuid, guidCount, traceGuidReg, mofImagePath, mofResourceName, registrationHandle);
}
/// @brief Dynamic wrapper for `RegisterWaitChainCOMCallback` (ord=1691 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRegisterWaitChainCOMCallback = void(CBNT_WINAPI*)(const void* callStateCallback, const void* activationStateCallback);
[[nodiscard]] inline std::expected<TFnRegisterWaitChainCOMCallback, LoadError> ResolveRegisterWaitChainCOMCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegisterWaitChainCOMCallback>(s_cache, ModuleName, "RegisterWaitChainCOMCallback");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRegisterWaitChainCOMCallback(const void* callStateCallback, const void* activationStateCallback) noexcept
{
    const auto fn = ResolveRegisterWaitChainCOMCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(callStateCallback, activationStateCallback);
    return {};
}
/// @brief Dynamic wrapper for `RemoteRegEnumKeyWrapper` (ord=1692 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnRemoteRegEnumKeyWrapper = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2, std::uintptr_t contextValue3, void* context);
[[nodiscard]] inline std::expected<TFnRemoteRegEnumKeyWrapper, LoadError> ResolveRemoteRegEnumKeyWrapper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRemoteRegEnumKeyWrapper>(s_cache, ModuleName, "RemoteRegEnumKeyWrapper");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeRemoteRegEnumKeyWrapper(std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2, std::uintptr_t contextValue3, void* context) noexcept
{
    const auto fn = ResolveRemoteRegEnumKeyWrapper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, contextValue2, contextValue3, context);
}
/// @brief Dynamic wrapper for `RemoteRegEnumValueWrapper` (ord=1693 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnRemoteRegEnumValueWrapper = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5, std::uintptr_t contextValue6);
[[nodiscard]] inline std::expected<TFnRemoteRegEnumValueWrapper, LoadError> ResolveRemoteRegEnumValueWrapper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRemoteRegEnumValueWrapper>(s_cache, ModuleName, "RemoteRegEnumValueWrapper");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeRemoteRegEnumValueWrapper(std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5, std::uintptr_t contextValue6) noexcept
{
    const auto fn = ResolveRemoteRegEnumValueWrapper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, contextValue2, contextValue3, contextValue4, contextValue5, contextValue6);
}
/// @brief Enriched via 103-DLL clean-room SSA caller propagation. Exact-width types verified against SysWOW64 ret 40 & Build 26340 decomp (Rule-0). (ord=1694 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=40B)
using TFnRemoteRegQueryInfoKeyWrapper = std::uintptr_t(CBNT_WINAPI*)(void* keySrc, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5, std::uintptr_t contextValue6, std::uintptr_t contextValue7, std::uintptr_t contextValue8);
[[nodiscard]] inline std::expected<TFnRemoteRegQueryInfoKeyWrapper, LoadError> ResolveRemoteRegQueryInfoKeyWrapper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRemoteRegQueryInfoKeyWrapper>(s_cache, ModuleName, "RemoteRegQueryInfoKeyWrapper");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeRemoteRegQueryInfoKeyWrapper(void* keySrc, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5, std::uintptr_t contextValue6, std::uintptr_t contextValue7, std::uintptr_t contextValue8) noexcept
{
    const auto fn = ResolveRemoteRegQueryInfoKeyWrapper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keySrc, contextValue, contextValue2, contextValue22, contextValue3, contextValue4, contextValue5, contextValue6, contextValue7, contextValue8);
}
/// @brief Dynamic wrapper for `RemoteRegQueryMultipleValues2Wrapper` (ord=1695 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnRemoteRegQueryMultipleValues2Wrapper = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t flags, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5);
[[nodiscard]] inline std::expected<TFnRemoteRegQueryMultipleValues2Wrapper, LoadError> ResolveRemoteRegQueryMultipleValues2Wrapper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRemoteRegQueryMultipleValues2Wrapper>(s_cache, ModuleName, "RemoteRegQueryMultipleValues2Wrapper");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeRemoteRegQueryMultipleValues2Wrapper(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t flags, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5) noexcept
{
    const auto fn = ResolveRemoteRegQueryMultipleValues2Wrapper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, flags, contextValue3, contextValue4, contextValue5);
}
/// @brief Dynamic wrapper for `RemoteRegQueryMultipleValuesWrapper` (ord=1696 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnRemoteRegQueryMultipleValuesWrapper = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t flags, std::uintptr_t contextValue3, std::uintptr_t contextValue4);
[[nodiscard]] inline std::expected<TFnRemoteRegQueryMultipleValuesWrapper, LoadError> ResolveRemoteRegQueryMultipleValuesWrapper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRemoteRegQueryMultipleValuesWrapper>(s_cache, ModuleName, "RemoteRegQueryMultipleValuesWrapper");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeRemoteRegQueryMultipleValuesWrapper(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t flags, std::uintptr_t contextValue3, std::uintptr_t contextValue4) noexcept
{
    const auto fn = ResolveRemoteRegQueryMultipleValuesWrapper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, flags, contextValue3, contextValue4);
}
/// @brief Dynamic wrapper for `RemoteRegQueryValueWrapper` (ord=1697 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B).
using TFnRemoteRegQueryValueWrapper = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5, std::uintptr_t contextValue6);
[[nodiscard]] inline std::expected<TFnRemoteRegQueryValueWrapper, LoadError> ResolveRemoteRegQueryValueWrapper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRemoteRegQueryValueWrapper>(s_cache, ModuleName, "RemoteRegQueryValueWrapper");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRemoteRegQueryValueWrapper(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5, std::uintptr_t contextValue6) noexcept
{
    const auto fn = ResolveRemoteRegQueryValueWrapper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3, contextValue4, contextValue5, contextValue6);
}
/// @brief Dynamic wrapper for `RemoveTraceCallback` (ord=1698 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=sechost.RemoveTraceCallback).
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
/// @brief Dynamic wrapper for `RemoveUsersFromEncryptedFile` (ord=1699 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRemoveUsersFromEncryptedFile = std::uint32_t(CBNT_WINAPI*)(const wchar_t* fileName, void* pHashes);
[[nodiscard]] inline std::expected<TFnRemoveUsersFromEncryptedFile, LoadError> ResolveRemoveUsersFromEncryptedFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRemoveUsersFromEncryptedFile>(s_cache, ModuleName, "RemoveUsersFromEncryptedFile");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeRemoveUsersFromEncryptedFile(const wchar_t* fileName, void* pHashes) noexcept
{
    const auto fn = ResolveRemoveUsersFromEncryptedFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, pHashes);
}
/// @brief Dynamic wrapper for `ReportEventA` (ord=1700 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnReportEventA = std::int32_t(CBNT_WINAPI*)(HANDLE hEventLog, std::uint16_t wType, std::uint16_t wCategory, std::uint32_t dwEventID, void* userSid, std::uint16_t wNumStrings, std::uint32_t dwDataSize, void* strings, void* rawData);
[[nodiscard]] inline std::expected<TFnReportEventA, LoadError> ResolveReportEventA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReportEventA>(s_cache, ModuleName, "ReportEventA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeReportEventA(HANDLE hEventLog, std::uint16_t wType, std::uint16_t wCategory, std::uint32_t dwEventID, void* userSid, std::uint16_t wNumStrings, std::uint32_t dwDataSize, void* strings, void* rawData) noexcept
{
    const auto fn = ResolveReportEventA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEventLog, wType, wCategory, dwEventID, userSid, wNumStrings, dwDataSize, strings, rawData);
}
/// @brief Dynamic wrapper for `ReportEventW` (ord=1701 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnReportEventW = std::int32_t(CBNT_WINAPI*)(HANDLE hEventLog, std::uint16_t wType, std::uint16_t wCategory, std::uint32_t dwEventID, void* userSid, std::uint16_t wNumStrings, std::uint32_t dwDataSize, void* strings, void* rawData);
[[nodiscard]] inline std::expected<TFnReportEventW, LoadError> ResolveReportEventW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReportEventW>(s_cache, ModuleName, "ReportEventW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeReportEventW(HANDLE hEventLog, std::uint16_t wType, std::uint16_t wCategory, std::uint32_t dwEventID, void* userSid, std::uint16_t wNumStrings, std::uint32_t dwDataSize, void* strings, void* rawData) noexcept
{
    const auto fn = ResolveReportEventW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hEventLog, wType, wCategory, dwEventID, userSid, wNumStrings, dwDataSize, strings, rawData);
}
/// @brief Dynamic wrapper for `RevertToSelf` (ord=1702 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRevertToSelf = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRevertToSelf, LoadError> ResolveRevertToSelf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRevertToSelf>(s_cache, ModuleName, "RevertToSelf");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRevertToSelf() noexcept
{
    const auto fn = ResolveRevertToSelf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `SafeBaseRegGetKeySecurity` (ord=1703 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSafeBaseRegGetKeySecurity = std::intptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int32_t value, std::uintptr_t contextValue2, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnSafeBaseRegGetKeySecurity, LoadError> ResolveSafeBaseRegGetKeySecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSafeBaseRegGetKeySecurity>(s_cache, ModuleName, "SafeBaseRegGetKeySecurity");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeSafeBaseRegGetKeySecurity(std::uintptr_t contextValue, std::int32_t value, std::uintptr_t contextValue2, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveSafeBaseRegGetKeySecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, value, contextValue2, contextValue3);
}
/// @brief Dynamic wrapper for `SaferCloseLevel` (ord=1704 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSaferCloseLevel = std::int32_t(CBNT_WINAPI*)(void* hLevelHandle);
[[nodiscard]] inline std::expected<TFnSaferCloseLevel, LoadError> ResolveSaferCloseLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferCloseLevel>(s_cache, ModuleName, "SaferCloseLevel");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferCloseLevel(void* hLevelHandle) noexcept
{
    const auto fn = ResolveSaferCloseLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hLevelHandle);
}
/// @brief Dynamic wrapper for `SaferComputeTokenFromLevel` (ord=1705 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSaferComputeTokenFromLevel = std::int32_t(CBNT_WINAPI*)(void* levelHandle, HANDLE inAccessToken, HANDLE* outAccessToken, std::uint32_t dwFlags, void* reserved);
[[nodiscard]] inline std::expected<TFnSaferComputeTokenFromLevel, LoadError> ResolveSaferComputeTokenFromLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferComputeTokenFromLevel>(s_cache, ModuleName, "SaferComputeTokenFromLevel");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferComputeTokenFromLevel(void* levelHandle, HANDLE inAccessToken, HANDLE* outAccessToken, std::uint32_t dwFlags, void* reserved) noexcept
{
    const auto fn = ResolveSaferComputeTokenFromLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(levelHandle, inAccessToken, outAccessToken, dwFlags, reserved);
}
/// @brief Dynamic wrapper for `SaferCreateLevel` (ord=1706 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSaferCreateLevel = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwScopeId, std::uint32_t dwLevelId, std::uint32_t openFlags, void* pLevelHandle, void* reserved);
[[nodiscard]] inline std::expected<TFnSaferCreateLevel, LoadError> ResolveSaferCreateLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferCreateLevel>(s_cache, ModuleName, "SaferCreateLevel");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferCreateLevel(std::uint32_t dwScopeId, std::uint32_t dwLevelId, std::uint32_t openFlags, void* pLevelHandle, void* reserved) noexcept
{
    const auto fn = ResolveSaferCreateLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwScopeId, dwLevelId, openFlags, pLevelHandle, reserved);
}
/// @brief Dynamic wrapper for `SaferGetLevelInformation` (ord=1707 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSaferGetLevelInformation = std::int32_t(CBNT_WINAPI*)(void* levelHandle, std::uint32_t dwInfoType, void* queryBuffer, std::uint32_t dwInBufferSize, std::uint32_t* outBufferSize);
[[nodiscard]] inline std::expected<TFnSaferGetLevelInformation, LoadError> ResolveSaferGetLevelInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferGetLevelInformation>(s_cache, ModuleName, "SaferGetLevelInformation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferGetLevelInformation(void* levelHandle, std::uint32_t dwInfoType, void* queryBuffer, std::uint32_t dwInBufferSize, std::uint32_t* outBufferSize) noexcept
{
    const auto fn = ResolveSaferGetLevelInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(levelHandle, dwInfoType, queryBuffer, dwInBufferSize, outBufferSize);
}
/// @brief Dynamic wrapper for `SaferGetPolicyInformation` (ord=1708 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSaferGetPolicyInformation = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwScopeId, std::uint32_t saferPolicyInfoClass, std::uint32_t infoBufferSize, void* infoBuffer, std::uint32_t* infoBufferRetSize, void* reserved);
[[nodiscard]] inline std::expected<TFnSaferGetPolicyInformation, LoadError> ResolveSaferGetPolicyInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferGetPolicyInformation>(s_cache, ModuleName, "SaferGetPolicyInformation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferGetPolicyInformation(std::uint32_t dwScopeId, std::uint32_t saferPolicyInfoClass, std::uint32_t infoBufferSize, void* infoBuffer, std::uint32_t* infoBufferRetSize, void* reserved) noexcept
{
    const auto fn = ResolveSaferGetPolicyInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwScopeId, saferPolicyInfoClass, infoBufferSize, infoBuffer, infoBufferRetSize, reserved);
}
/// @brief Dynamic wrapper for `SaferIdentifyLevel` (ord=1709 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSaferIdentifyLevel = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwNumProperties, void* pCodeProperties, void* pLevelHandle, void* reserved);
[[nodiscard]] inline std::expected<TFnSaferIdentifyLevel, LoadError> ResolveSaferIdentifyLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferIdentifyLevel>(s_cache, ModuleName, "SaferIdentifyLevel");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferIdentifyLevel(std::uint32_t dwNumProperties, void* pCodeProperties, void* pLevelHandle, void* reserved) noexcept
{
    const auto fn = ResolveSaferIdentifyLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwNumProperties, pCodeProperties, pLevelHandle, reserved);
}
/// @brief Dynamic wrapper for `SaferRecordEventLogEntry` (ord=1710 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSaferRecordEventLogEntry = std::int32_t(CBNT_WINAPI*)(void* hLevel, const wchar_t* szTargetPath, void* reserved);
[[nodiscard]] inline std::expected<TFnSaferRecordEventLogEntry, LoadError> ResolveSaferRecordEventLogEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferRecordEventLogEntry>(s_cache, ModuleName, "SaferRecordEventLogEntry");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferRecordEventLogEntry(void* hLevel, const wchar_t* szTargetPath, void* reserved) noexcept
{
    const auto fn = ResolveSaferRecordEventLogEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hLevel, szTargetPath, reserved);
}
/// @brief Dynamic wrapper for `SaferSetLevelInformation` (ord=1711 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSaferSetLevelInformation = std::int32_t(CBNT_WINAPI*)(void* levelHandle, std::uint32_t dwInfoType, void* queryBuffer, std::uint32_t dwInBufferSize);
[[nodiscard]] inline std::expected<TFnSaferSetLevelInformation, LoadError> ResolveSaferSetLevelInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferSetLevelInformation>(s_cache, ModuleName, "SaferSetLevelInformation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferSetLevelInformation(void* levelHandle, std::uint32_t dwInfoType, void* queryBuffer, std::uint32_t dwInBufferSize) noexcept
{
    const auto fn = ResolveSaferSetLevelInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(levelHandle, dwInfoType, queryBuffer, dwInBufferSize);
}
/// @brief Dynamic wrapper for `SaferSetPolicyInformation` (ord=1712 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSaferSetPolicyInformation = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwScopeId, std::uint32_t saferPolicyInfoClass, std::uint32_t infoBufferSize, void* infoBuffer, void* reserved);
[[nodiscard]] inline std::expected<TFnSaferSetPolicyInformation, LoadError> ResolveSaferSetPolicyInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferSetPolicyInformation>(s_cache, ModuleName, "SaferSetPolicyInformation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferSetPolicyInformation(std::uint32_t dwScopeId, std::uint32_t saferPolicyInfoClass, std::uint32_t infoBufferSize, void* infoBuffer, void* reserved) noexcept
{
    const auto fn = ResolveSaferSetPolicyInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwScopeId, saferPolicyInfoClass, infoBufferSize, infoBuffer, reserved);
}
/// @brief Dynamic wrapper for `SaferiChangeRegistryScope` (ord=1713 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSaferiChangeRegistryScope = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSaferiChangeRegistryScope, LoadError> ResolveSaferiChangeRegistryScope() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferiChangeRegistryScope>(s_cache, ModuleName, "SaferiChangeRegistryScope");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferiChangeRegistryScope(void* context, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSaferiChangeRegistryScope();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, flags);
}
/// @brief Dynamic wrapper for `SaferiCompareTokenLevels` (ord=1714 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSaferiCompareTokenLevels = std::int32_t(CBNT_WINAPI*)(HANDLE tokenHandle, HANDLE handle, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnSaferiCompareTokenLevels, LoadError> ResolveSaferiCompareTokenLevels() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferiCompareTokenLevels>(s_cache, ModuleName, "SaferiCompareTokenLevels");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferiCompareTokenLevels(HANDLE tokenHandle, HANDLE handle, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveSaferiCompareTokenLevels();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, handle, outInt);
}
/// @brief Dynamic wrapper for `SaferiIsDllAllowed` (ord=1715 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSaferiIsDllAllowed = std::int32_t(CBNT_WINAPI*)(void* context, void** outPointer);
[[nodiscard]] inline std::expected<TFnSaferiIsDllAllowed, LoadError> ResolveSaferiIsDllAllowed() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferiIsDllAllowed>(s_cache, ModuleName, "SaferiIsDllAllowed");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferiIsDllAllowed(void* context, void** outPointer) noexcept
{
    const auto fn = ResolveSaferiIsDllAllowed();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outPointer);
}
/// @brief Dynamic wrapper for `SaferiIsExecutableFileType` (ord=1716 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSaferiIsExecutableFileType = std::int32_t(CBNT_WINAPI*)(const wchar_t* szFullPathname, std::uint8_t bFromShellExecute);
[[nodiscard]] inline std::expected<TFnSaferiIsExecutableFileType, LoadError> ResolveSaferiIsExecutableFileType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferiIsExecutableFileType>(s_cache, ModuleName, "SaferiIsExecutableFileType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferiIsExecutableFileType(const wchar_t* szFullPathname, std::uint8_t bFromShellExecute) noexcept
{
    const auto fn = ResolveSaferiIsExecutableFileType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(szFullPathname, bFromShellExecute);
}
/// @brief Dynamic wrapper for `SaferiPopulateDefaultsInRegistry` (ord=1717 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSaferiPopulateDefaultsInRegistry = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnSaferiPopulateDefaultsInRegistry, LoadError> ResolveSaferiPopulateDefaultsInRegistry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferiPopulateDefaultsInRegistry>(s_cache, ModuleName, "SaferiPopulateDefaultsInRegistry");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferiPopulateDefaultsInRegistry(void* context, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveSaferiPopulateDefaultsInRegistry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outValue);
}
/// @brief Dynamic wrapper for `SaferiRecordEventLogEntry` (ord=1718 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSaferiRecordEventLogEntry = std::int32_t(CBNT_WINAPI*)(void* hLevel, const wchar_t* szTargetPath, void* reserved);
[[nodiscard]] inline std::expected<TFnSaferiRecordEventLogEntry, LoadError> ResolveSaferiRecordEventLogEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferiRecordEventLogEntry>(s_cache, ModuleName, "SaferiRecordEventLogEntry");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferiRecordEventLogEntry(void* hLevel, const wchar_t* szTargetPath, void* reserved) noexcept
{
    const auto fn = ResolveSaferiRecordEventLogEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hLevel, szTargetPath, reserved);
}
/// @brief Dynamic wrapper for `SaferiSearchMatchingHashRules` (ord=1719 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnSaferiSearchMatchingHashRules = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint64_t* buf2, std::int32_t value, std::uint32_t flags2, std::uint32_t* outValue, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnSaferiSearchMatchingHashRules, LoadError> ResolveSaferiSearchMatchingHashRules() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSaferiSearchMatchingHashRules>(s_cache, ModuleName, "SaferiSearchMatchingHashRules");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSaferiSearchMatchingHashRules(std::uint32_t flags, std::uint64_t* buf2, std::int32_t value, std::uint32_t flags2, std::uint32_t* outValue, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveSaferiSearchMatchingHashRules();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, buf2, value, flags2, outValue, outValue2);
}
/// @brief Dynamic wrapper for `SetAclInformation` (ord=1720 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSetAclInformation = std::int32_t(CBNT_WINAPI*)(ACL* pAcl, void* pAclInformation, std::uint32_t nAclInformationLength, std::uint32_t dwAclInformationClass);
[[nodiscard]] inline std::expected<TFnSetAclInformation, LoadError> ResolveSetAclInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetAclInformation>(s_cache, ModuleName, "SetAclInformation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetAclInformation(ACL* pAcl, void* pAclInformation, std::uint32_t nAclInformationLength, std::uint32_t dwAclInformationClass) noexcept
{
    const auto fn = ResolveSetAclInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAcl, pAclInformation, nAclInformationLength, dwAclInformationClass);
}
/// @brief Dynamic wrapper for `SetEncryptedFileMetadata` (ord=1721 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSetEncryptedFileMetadata = std::uint32_t(CBNT_WINAPI*)(const wchar_t* fileName, std::uint8_t* pbOldMetadata, std::uint8_t* pbNewMetadata, void* pOwnerHash, std::uint32_t dwOperation, void* pCertificatesAdded);
[[nodiscard]] inline std::expected<TFnSetEncryptedFileMetadata, LoadError> ResolveSetEncryptedFileMetadata() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetEncryptedFileMetadata>(s_cache, ModuleName, "SetEncryptedFileMetadata");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSetEncryptedFileMetadata(const wchar_t* fileName, std::uint8_t* pbOldMetadata, std::uint8_t* pbNewMetadata, void* pOwnerHash, std::uint32_t dwOperation, void* pCertificatesAdded) noexcept
{
    const auto fn = ResolveSetEncryptedFileMetadata();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, pbOldMetadata, pbNewMetadata, pOwnerHash, dwOperation, pCertificatesAdded);
}
/// @brief Dynamic wrapper for `SetEntriesInAccessListA` (ord=1722 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnSetEntriesInAccessListA = std::int32_t(CBNT_WINAPI*)(char* buffer, void* context, std::uint32_t flags, char* multiByteString, void* context2, void** outPointer);
[[nodiscard]] inline std::expected<TFnSetEntriesInAccessListA, LoadError> ResolveSetEntriesInAccessListA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetEntriesInAccessListA>(s_cache, ModuleName, "SetEntriesInAccessListA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetEntriesInAccessListA(char* buffer, void* context, std::uint32_t flags, char* multiByteString, void* context2, void** outPointer) noexcept
{
    const auto fn = ResolveSetEntriesInAccessListA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, context, flags, multiByteString, context2, outPointer);
}
/// @brief Dynamic wrapper for `SetEntriesInAccessListW` (ord=1723 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnSetEntriesInAccessListW = std::int32_t(CBNT_WINAPI*)(char* buffer, void* context, std::uint32_t flags, const std::uint16_t* inputWords, void* context2, void** outPointer);
[[nodiscard]] inline std::expected<TFnSetEntriesInAccessListW, LoadError> ResolveSetEntriesInAccessListW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetEntriesInAccessListW>(s_cache, ModuleName, "SetEntriesInAccessListW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetEntriesInAccessListW(char* buffer, void* context, std::uint32_t flags, const std::uint16_t* inputWords, void* context2, void** outPointer) noexcept
{
    const auto fn = ResolveSetEntriesInAccessListW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, context, flags, inputWords, context2, outPointer);
}
/// @brief Dynamic wrapper for `SetEntriesInAclA` (ord=1724 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSetEntriesInAclA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t cCountOfExplicitEntries, void* pListOfExplicitEntries, ACL* oldAcl, ACL** newAcl);
[[nodiscard]] inline std::expected<TFnSetEntriesInAclA, LoadError> ResolveSetEntriesInAclA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetEntriesInAclA>(s_cache, ModuleName, "SetEntriesInAclA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSetEntriesInAclA(std::uint32_t cCountOfExplicitEntries, void* pListOfExplicitEntries, ACL* oldAcl, ACL** newAcl) noexcept
{
    const auto fn = ResolveSetEntriesInAclA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cCountOfExplicitEntries, pListOfExplicitEntries, oldAcl, newAcl);
}
/// @brief Dynamic wrapper for `SetEntriesInAclW` (ord=1725 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSetEntriesInAclW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t cCountOfExplicitEntries, void* pListOfExplicitEntries, ACL* oldAcl, ACL** newAcl);
[[nodiscard]] inline std::expected<TFnSetEntriesInAclW, LoadError> ResolveSetEntriesInAclW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetEntriesInAclW>(s_cache, ModuleName, "SetEntriesInAclW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSetEntriesInAclW(std::uint32_t cCountOfExplicitEntries, void* pListOfExplicitEntries, ACL* oldAcl, ACL** newAcl) noexcept
{
    const auto fn = ResolveSetEntriesInAclW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cCountOfExplicitEntries, pListOfExplicitEntries, oldAcl, newAcl);
}
/// @brief Dynamic wrapper for `SetEntriesInAuditListA` (ord=1726 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnSetEntriesInAuditListA = std::int32_t(CBNT_WINAPI*)(char* buffer, void* context, std::uint32_t flags, char* multiByteString, void* context2, void** outPointer);
[[nodiscard]] inline std::expected<TFnSetEntriesInAuditListA, LoadError> ResolveSetEntriesInAuditListA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetEntriesInAuditListA>(s_cache, ModuleName, "SetEntriesInAuditListA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetEntriesInAuditListA(char* buffer, void* context, std::uint32_t flags, char* multiByteString, void* context2, void** outPointer) noexcept
{
    const auto fn = ResolveSetEntriesInAuditListA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, context, flags, multiByteString, context2, outPointer);
}
/// @brief Dynamic wrapper for `SetEntriesInAuditListW` (ord=1727 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnSetEntriesInAuditListW = std::int32_t(CBNT_WINAPI*)(char* buffer, void* context, std::uint32_t flags, const std::uint16_t* inputWords, void* context2, void** outPointer);
[[nodiscard]] inline std::expected<TFnSetEntriesInAuditListW, LoadError> ResolveSetEntriesInAuditListW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetEntriesInAuditListW>(s_cache, ModuleName, "SetEntriesInAuditListW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetEntriesInAuditListW(char* buffer, void* context, std::uint32_t flags, const std::uint16_t* inputWords, void* context2, void** outPointer) noexcept
{
    const auto fn = ResolveSetEntriesInAuditListW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, context, flags, inputWords, context2, outPointer);
}
/// @brief Dynamic wrapper for `SetFileSecurityA` (ord=1728 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSetFileSecurityA = std::int32_t(CBNT_WINAPI*)(const char* fileName, std::uint32_t securityInformation, void* pSecurityDescriptor);
[[nodiscard]] inline std::expected<TFnSetFileSecurityA, LoadError> ResolveSetFileSecurityA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetFileSecurityA>(s_cache, ModuleName, "SetFileSecurityA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetFileSecurityA(const char* fileName, std::uint32_t securityInformation, void* pSecurityDescriptor) noexcept
{
    const auto fn = ResolveSetFileSecurityA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, securityInformation, pSecurityDescriptor);
}
/// @brief Dynamic wrapper for `SetFileSecurityW` (ord=1729 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSetFileSecurityW = std::int32_t(CBNT_WINAPI*)(const wchar_t* fileName, std::uint32_t securityInformation, void* pSecurityDescriptor);
[[nodiscard]] inline std::expected<TFnSetFileSecurityW, LoadError> ResolveSetFileSecurityW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetFileSecurityW>(s_cache, ModuleName, "SetFileSecurityW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetFileSecurityW(const wchar_t* fileName, std::uint32_t securityInformation, void* pSecurityDescriptor) noexcept
{
    const auto fn = ResolveSetFileSecurityW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, securityInformation, pSecurityDescriptor);
}
/// @brief Dynamic wrapper for `SetInformationCodeAuthzLevelW` (ord=1730 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSetInformationCodeAuthzLevelW = std::int32_t(CBNT_WINAPI*)(void* levelHandle, std::uint32_t dwInfoType, void* queryBuffer, std::uint32_t dwInBufferSize);
[[nodiscard]] inline std::expected<TFnSetInformationCodeAuthzLevelW, LoadError> ResolveSetInformationCodeAuthzLevelW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetInformationCodeAuthzLevelW>(s_cache, ModuleName, "SetInformationCodeAuthzLevelW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetInformationCodeAuthzLevelW(void* levelHandle, std::uint32_t dwInfoType, void* queryBuffer, std::uint32_t dwInBufferSize) noexcept
{
    const auto fn = ResolveSetInformationCodeAuthzLevelW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(levelHandle, dwInfoType, queryBuffer, dwInBufferSize);
}
/// @brief Dynamic wrapper for `SetInformationCodeAuthzPolicyW` (ord=1731 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSetInformationCodeAuthzPolicyW = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwScopeId, std::uint32_t saferPolicyInfoClass, std::uint32_t infoBufferSize, void* infoBuffer, void* reserved);
[[nodiscard]] inline std::expected<TFnSetInformationCodeAuthzPolicyW, LoadError> ResolveSetInformationCodeAuthzPolicyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetInformationCodeAuthzPolicyW>(s_cache, ModuleName, "SetInformationCodeAuthzPolicyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetInformationCodeAuthzPolicyW(std::uint32_t dwScopeId, std::uint32_t saferPolicyInfoClass, std::uint32_t infoBufferSize, void* infoBuffer, void* reserved) noexcept
{
    const auto fn = ResolveSetInformationCodeAuthzPolicyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwScopeId, saferPolicyInfoClass, infoBufferSize, infoBuffer, reserved);
}
/// @brief Dynamic wrapper for `SetKernelObjectSecurity` (ord=1732 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSetKernelObjectSecurity = std::int32_t(CBNT_WINAPI*)(HANDLE handle, std::uint32_t securityInformation, void* securityDescriptor);
[[nodiscard]] inline std::expected<TFnSetKernelObjectSecurity, LoadError> ResolveSetKernelObjectSecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetKernelObjectSecurity>(s_cache, ModuleName, "SetKernelObjectSecurity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetKernelObjectSecurity(HANDLE handle, std::uint32_t securityInformation, void* securityDescriptor) noexcept
{
    const auto fn = ResolveSetKernelObjectSecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, securityInformation, securityDescriptor);
}
/// @brief Dynamic wrapper for `SetNamedSecurityInfoA` (ord=1733 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnSetNamedSecurityInfoA = std::uint32_t(CBNT_WINAPI*)(char* pObjectName, std::uint32_t objectType, std::uint32_t securityInfo, void* psidOwner, void* psidGroup, ACL* pDacl, ACL* pSacl);
[[nodiscard]] inline std::expected<TFnSetNamedSecurityInfoA, LoadError> ResolveSetNamedSecurityInfoA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetNamedSecurityInfoA>(s_cache, ModuleName, "SetNamedSecurityInfoA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSetNamedSecurityInfoA(char* pObjectName, std::uint32_t objectType, std::uint32_t securityInfo, void* psidOwner, void* psidGroup, ACL* pDacl, ACL* pSacl) noexcept
{
    const auto fn = ResolveSetNamedSecurityInfoA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pObjectName, objectType, securityInfo, psidOwner, psidGroup, pDacl, pSacl);
}
/// @brief Dynamic wrapper for `SetNamedSecurityInfoExA` (ord=1734 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnSetNamedSecurityInfoExA = std::int32_t(CBNT_WINAPI*)(char* multiByteString, std::uint32_t flags, std::uint32_t flags2, char* buffer, void* context, void* context2, char* buffer2, char* multiByteStringa, void** outPointer);
[[nodiscard]] inline std::expected<TFnSetNamedSecurityInfoExA, LoadError> ResolveSetNamedSecurityInfoExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetNamedSecurityInfoExA>(s_cache, ModuleName, "SetNamedSecurityInfoExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetNamedSecurityInfoExA(char* multiByteString, std::uint32_t flags, std::uint32_t flags2, char* buffer, void* context, void* context2, char* buffer2, char* multiByteStringa, void** outPointer) noexcept
{
    const auto fn = ResolveSetNamedSecurityInfoExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(multiByteString, flags, flags2, buffer, context, context2, buffer2, multiByteStringa, outPointer);
}
/// @brief Dynamic wrapper for `SetNamedSecurityInfoExW` (ord=1735 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnSetNamedSecurityInfoExW = std::int32_t(CBNT_WINAPI*)(char* multiByteString, std::uint32_t flags, std::uint32_t flags2, const wchar_t* str1, void* context, void* context2, std::uintptr_t contextValue, std::uintptr_t contextValue2, void** outPointer);
[[nodiscard]] inline std::expected<TFnSetNamedSecurityInfoExW, LoadError> ResolveSetNamedSecurityInfoExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetNamedSecurityInfoExW>(s_cache, ModuleName, "SetNamedSecurityInfoExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetNamedSecurityInfoExW(char* multiByteString, std::uint32_t flags, std::uint32_t flags2, const wchar_t* str1, void* context, void* context2, std::uintptr_t contextValue, std::uintptr_t contextValue2, void** outPointer) noexcept
{
    const auto fn = ResolveSetNamedSecurityInfoExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(multiByteString, flags, flags2, str1, context, context2, contextValue, contextValue2, outPointer);
}
/// @brief Dynamic wrapper for `SetNamedSecurityInfoW` (ord=1736 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnSetNamedSecurityInfoW = std::uint32_t(CBNT_WINAPI*)(wchar_t* pObjectName, std::uint32_t objectType, std::uint32_t securityInfo, void* psidOwner, void* psidGroup, ACL* pDacl, ACL* pSacl);
[[nodiscard]] inline std::expected<TFnSetNamedSecurityInfoW, LoadError> ResolveSetNamedSecurityInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetNamedSecurityInfoW>(s_cache, ModuleName, "SetNamedSecurityInfoW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSetNamedSecurityInfoW(wchar_t* pObjectName, std::uint32_t objectType, std::uint32_t securityInfo, void* psidOwner, void* psidGroup, ACL* pDacl, ACL* pSacl) noexcept
{
    const auto fn = ResolveSetNamedSecurityInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pObjectName, objectType, securityInfo, psidOwner, psidGroup, pDacl, pSacl);
}
/// @brief Dynamic wrapper for `SetPrivateObjectSecurity` (ord=1737 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSetPrivateObjectSecurity = std::int32_t(CBNT_WINAPI*)(std::uint32_t securityInformation, void* modificationDescriptor, void** objectsSecurityDescriptor, GENERIC_MAPPING* genericMapping, HANDLE token);
[[nodiscard]] inline std::expected<TFnSetPrivateObjectSecurity, LoadError> ResolveSetPrivateObjectSecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetPrivateObjectSecurity>(s_cache, ModuleName, "SetPrivateObjectSecurity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetPrivateObjectSecurity(std::uint32_t securityInformation, void* modificationDescriptor, void** objectsSecurityDescriptor, GENERIC_MAPPING* genericMapping, HANDLE token) noexcept
{
    const auto fn = ResolveSetPrivateObjectSecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityInformation, modificationDescriptor, objectsSecurityDescriptor, genericMapping, token);
}
/// @brief Dynamic wrapper for `SetPrivateObjectSecurityEx` (ord=1738 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSetPrivateObjectSecurityEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t securityInformation, void* modificationDescriptor, void** objectsSecurityDescriptor, std::uint32_t autoInheritFlags, GENERIC_MAPPING* genericMapping, HANDLE token);
[[nodiscard]] inline std::expected<TFnSetPrivateObjectSecurityEx, LoadError> ResolveSetPrivateObjectSecurityEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetPrivateObjectSecurityEx>(s_cache, ModuleName, "SetPrivateObjectSecurityEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetPrivateObjectSecurityEx(std::uint32_t securityInformation, void* modificationDescriptor, void** objectsSecurityDescriptor, std::uint32_t autoInheritFlags, GENERIC_MAPPING* genericMapping, HANDLE token) noexcept
{
    const auto fn = ResolveSetPrivateObjectSecurityEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityInformation, modificationDescriptor, objectsSecurityDescriptor, autoInheritFlags, genericMapping, token);
}
/// @brief Dynamic wrapper for `SetSecurityAccessMask` (ord=1739 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSetSecurityAccessMask = void(CBNT_WINAPI*)(std::uint32_t securityInformation, std::uint32_t* desiredAccess);
[[nodiscard]] inline std::expected<TFnSetSecurityAccessMask, LoadError> ResolveSetSecurityAccessMask() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetSecurityAccessMask>(s_cache, ModuleName, "SetSecurityAccessMask");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSetSecurityAccessMask(std::uint32_t securityInformation, std::uint32_t* desiredAccess) noexcept
{
    const auto fn = ResolveSetSecurityAccessMask();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(securityInformation, desiredAccess);
    return {};
}
/// @brief Dynamic wrapper for `SetSecurityDescriptorControl` (ord=1740 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSetSecurityDescriptorControl = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor, std::uint16_t controlBitsOfInterest, std::uint16_t controlBitsToSet);
[[nodiscard]] inline std::expected<TFnSetSecurityDescriptorControl, LoadError> ResolveSetSecurityDescriptorControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetSecurityDescriptorControl>(s_cache, ModuleName, "SetSecurityDescriptorControl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetSecurityDescriptorControl(void* pSecurityDescriptor, std::uint16_t controlBitsOfInterest, std::uint16_t controlBitsToSet) noexcept
{
    const auto fn = ResolveSetSecurityDescriptorControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor, controlBitsOfInterest, controlBitsToSet);
}
/// @brief Dynamic wrapper for `SetSecurityDescriptorDacl` (ord=1741 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSetSecurityDescriptorDacl = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor, std::int32_t bDaclPresent, ACL* pDacl, std::int32_t bDaclDefaulted);
[[nodiscard]] inline std::expected<TFnSetSecurityDescriptorDacl, LoadError> ResolveSetSecurityDescriptorDacl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetSecurityDescriptorDacl>(s_cache, ModuleName, "SetSecurityDescriptorDacl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetSecurityDescriptorDacl(void* pSecurityDescriptor, std::int32_t bDaclPresent, ACL* pDacl, std::int32_t bDaclDefaulted) noexcept
{
    const auto fn = ResolveSetSecurityDescriptorDacl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor, bDaclPresent, pDacl, bDaclDefaulted);
}
/// @brief Dynamic wrapper for `SetSecurityDescriptorGroup` (ord=1742 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSetSecurityDescriptorGroup = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor, void* pGroup, std::int32_t bGroupDefaulted);
[[nodiscard]] inline std::expected<TFnSetSecurityDescriptorGroup, LoadError> ResolveSetSecurityDescriptorGroup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetSecurityDescriptorGroup>(s_cache, ModuleName, "SetSecurityDescriptorGroup");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetSecurityDescriptorGroup(void* pSecurityDescriptor, void* pGroup, std::int32_t bGroupDefaulted) noexcept
{
    const auto fn = ResolveSetSecurityDescriptorGroup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor, pGroup, bGroupDefaulted);
}
/// @brief Dynamic wrapper for `SetSecurityDescriptorOwner` (ord=1743 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSetSecurityDescriptorOwner = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor, void* pOwner, std::int32_t bOwnerDefaulted);
[[nodiscard]] inline std::expected<TFnSetSecurityDescriptorOwner, LoadError> ResolveSetSecurityDescriptorOwner() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetSecurityDescriptorOwner>(s_cache, ModuleName, "SetSecurityDescriptorOwner");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetSecurityDescriptorOwner(void* pSecurityDescriptor, void* pOwner, std::int32_t bOwnerDefaulted) noexcept
{
    const auto fn = ResolveSetSecurityDescriptorOwner();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor, pOwner, bOwnerDefaulted);
}
/// @brief Dynamic wrapper for `SetSecurityDescriptorRMControl` (ord=1744 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSetSecurityDescriptorRMControl = std::uint32_t(CBNT_WINAPI*)(void* securityDescriptor, std::uint8_t* RMControl);
[[nodiscard]] inline std::expected<TFnSetSecurityDescriptorRMControl, LoadError> ResolveSetSecurityDescriptorRMControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetSecurityDescriptorRMControl>(s_cache, ModuleName, "SetSecurityDescriptorRMControl");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSetSecurityDescriptorRMControl(void* securityDescriptor, std::uint8_t* RMControl) noexcept
{
    const auto fn = ResolveSetSecurityDescriptorRMControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, RMControl);
}
/// @brief Dynamic wrapper for `SetSecurityDescriptorSacl` (ord=1745 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSetSecurityDescriptorSacl = std::int32_t(CBNT_WINAPI*)(void* pSecurityDescriptor, std::int32_t bSaclPresent, ACL* pSacl, std::int32_t bSaclDefaulted);
[[nodiscard]] inline std::expected<TFnSetSecurityDescriptorSacl, LoadError> ResolveSetSecurityDescriptorSacl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetSecurityDescriptorSacl>(s_cache, ModuleName, "SetSecurityDescriptorSacl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetSecurityDescriptorSacl(void* pSecurityDescriptor, std::int32_t bSaclPresent, ACL* pSacl, std::int32_t bSaclDefaulted) noexcept
{
    const auto fn = ResolveSetSecurityDescriptorSacl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecurityDescriptor, bSaclPresent, pSacl, bSaclDefaulted);
}
/// @brief Dynamic wrapper for `SetSecurityInfo` (ord=1746 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnSetSecurityInfo = std::uint32_t(CBNT_WINAPI*)(HANDLE handle, std::uint32_t objectType, std::uint32_t securityInfo, void* psidOwner, void* psidGroup, ACL* pDacl, ACL* pSacl);
[[nodiscard]] inline std::expected<TFnSetSecurityInfo, LoadError> ResolveSetSecurityInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetSecurityInfo>(s_cache, ModuleName, "SetSecurityInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSetSecurityInfo(HANDLE handle, std::uint32_t objectType, std::uint32_t securityInfo, void* psidOwner, void* psidGroup, ACL* pDacl, ACL* pSacl) noexcept
{
    const auto fn = ResolveSetSecurityInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, objectType, securityInfo, psidOwner, psidGroup, pDacl, pSacl);
}
/// @brief Dynamic wrapper for `SetSecurityInfoExA` (ord=1747 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnSetSecurityInfoExA = std::int32_t(CBNT_WINAPI*)(char* buffer, std::uint32_t flags, std::uint32_t flags2, char* buffer2, void* context, void* context2, char* buffer3, char* multiByteString, void** outPointer);
[[nodiscard]] inline std::expected<TFnSetSecurityInfoExA, LoadError> ResolveSetSecurityInfoExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetSecurityInfoExA>(s_cache, ModuleName, "SetSecurityInfoExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetSecurityInfoExA(char* buffer, std::uint32_t flags, std::uint32_t flags2, char* buffer2, void* context, void* context2, char* buffer3, char* multiByteString, void** outPointer) noexcept
{
    const auto fn = ResolveSetSecurityInfoExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, flags, flags2, buffer2, context, context2, buffer3, multiByteString, outPointer);
}
/// @brief Dynamic wrapper for `SetSecurityInfoExW` (ord=1748 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnSetSecurityInfoExW = std::int32_t(CBNT_WINAPI*)(char* multiByteString, std::uint32_t flags, std::uint32_t flags2, const wchar_t* str1, void* context, void* context2, std::uintptr_t contextValue, std::uintptr_t contextValue2, void** outPointer);
[[nodiscard]] inline std::expected<TFnSetSecurityInfoExW, LoadError> ResolveSetSecurityInfoExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetSecurityInfoExW>(s_cache, ModuleName, "SetSecurityInfoExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetSecurityInfoExW(char* multiByteString, std::uint32_t flags, std::uint32_t flags2, const wchar_t* str1, void* context, void* context2, std::uintptr_t contextValue, std::uintptr_t contextValue2, void** outPointer) noexcept
{
    const auto fn = ResolveSetSecurityInfoExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(multiByteString, flags, flags2, str1, context, context2, contextValue, contextValue2, outPointer);
}
/// @brief Dynamic wrapper for `SetServiceBits` (ord=1749 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSetServiceBits = std::int32_t(CBNT_WINAPI*)(SERVICE_STATUS_HANDLE hServiceStatus, std::uint32_t dwServiceBits, std::int32_t bSetBitsOn, std::int32_t bUpdateImmediately);
[[nodiscard]] inline std::expected<TFnSetServiceBits, LoadError> ResolveSetServiceBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetServiceBits>(s_cache, ModuleName, "SetServiceBits");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetServiceBits(SERVICE_STATUS_HANDLE hServiceStatus, std::uint32_t dwServiceBits, std::int32_t bSetBitsOn, std::int32_t bUpdateImmediately) noexcept
{
    const auto fn = ResolveSetServiceBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hServiceStatus, dwServiceBits, bSetBitsOn, bUpdateImmediately);
}
/// @brief Dynamic wrapper for `SetServiceObjectSecurity` (ord=1750 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `SetServiceStatus` (ord=1751 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `SetThreadToken` (ord=1752 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSetThreadToken = std::int32_t(CBNT_WINAPI*)(HANDLE* thread, HANDLE token);
[[nodiscard]] inline std::expected<TFnSetThreadToken, LoadError> ResolveSetThreadToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetThreadToken>(s_cache, ModuleName, "SetThreadToken");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetThreadToken(HANDLE* thread, HANDLE token) noexcept
{
    const auto fn = ResolveSetThreadToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(thread, token);
}
/// @brief Dynamic wrapper for `SetTokenInformation` (ord=1753 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSetTokenInformation = std::int32_t(CBNT_WINAPI*)(HANDLE tokenHandle, std::uint32_t tokenInformationClass, void* tokenInformation, std::uint32_t tokenInformationLength);
[[nodiscard]] inline std::expected<TFnSetTokenInformation, LoadError> ResolveSetTokenInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetTokenInformation>(s_cache, ModuleName, "SetTokenInformation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetTokenInformation(HANDLE tokenHandle, std::uint32_t tokenInformationClass, void* tokenInformation, std::uint32_t tokenInformationLength) noexcept
{
    const auto fn = ResolveSetTokenInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, tokenInformationClass, tokenInformation, tokenInformationLength);
}
/// @brief Dynamic wrapper for `SetTraceCallback` (ord=1754 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=sechost.SetTraceCallback).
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
/// @brief Dynamic wrapper for `SetUserFileEncryptionKey` (ord=1755 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSetUserFileEncryptionKey = std::uint32_t(CBNT_WINAPI*)(void* pEncryptionCertificate);
[[nodiscard]] inline std::expected<TFnSetUserFileEncryptionKey, LoadError> ResolveSetUserFileEncryptionKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetUserFileEncryptionKey>(s_cache, ModuleName, "SetUserFileEncryptionKey");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSetUserFileEncryptionKey(void* pEncryptionCertificate) noexcept
{
    const auto fn = ResolveSetUserFileEncryptionKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pEncryptionCertificate);
}
/// @brief Dynamic wrapper for `SetUserFileEncryptionKeyEx` (ord=1756 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSetUserFileEncryptionKeyEx = std::uint32_t(CBNT_WINAPI*)(void* pEncryptionCertificate, std::uint32_t dwCapabilities, std::uint32_t dwFlags, void* pvReserved);
[[nodiscard]] inline std::expected<TFnSetUserFileEncryptionKeyEx, LoadError> ResolveSetUserFileEncryptionKeyEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetUserFileEncryptionKeyEx>(s_cache, ModuleName, "SetUserFileEncryptionKeyEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSetUserFileEncryptionKeyEx(void* pEncryptionCertificate, std::uint32_t dwCapabilities, std::uint32_t dwFlags, void* pvReserved) noexcept
{
    const auto fn = ResolveSetUserFileEncryptionKeyEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pEncryptionCertificate, dwCapabilities, dwFlags, pvReserved);
}
/// @brief Dynamic wrapper for `StartServiceA` (ord=1757 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `StartServiceCtrlDispatcherA` (ord=1758 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `StartServiceCtrlDispatcherW` (ord=1759 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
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
/// @brief Dynamic wrapper for `StartServiceW` (ord=1760 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `StartTraceA` (ord=1761 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `StartTraceW` (ord=1762 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `StopTraceA` (ord=1763 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStopTraceA = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceId, const char* instanceName, void* properties);
[[nodiscard]] inline std::expected<TFnStopTraceA, LoadError> ResolveStopTraceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStopTraceA>(s_cache, ModuleName, "StopTraceA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeStopTraceA(std::uint64_t traceId, const char* instanceName, void* properties) noexcept
{
    const auto fn = ResolveStopTraceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, instanceName, properties);
}
/// @brief Dynamic wrapper for `StopTraceW` (ord=1764 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `SystemFunction001` (ord=1765 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=CRYPTBASE.SystemFunction001).
using TFnSystemFunction001 = std::uintptr_t(CBNT_WINAPI*)(std::uint8_t* outputBytes, std::uint8_t* outputBytes2, std::uint8_t* outputBytes3);
[[nodiscard]] inline std::expected<TFnSystemFunction001, LoadError> ResolveSystemFunction001() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction001>(s_cache, ModuleName, "SystemFunction001");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSystemFunction001(std::uint8_t* outputBytes, std::uint8_t* outputBytes2, std::uint8_t* outputBytes3) noexcept
{
    const auto fn = ResolveSystemFunction001();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBytes, outputBytes2, outputBytes3);
}
/// @brief Dynamic wrapper for `SystemFunction002` (ord=1766 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=CRYPTBASE.SystemFunction002).
using TFnSystemFunction002 = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint8_t* outputBytes, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnSystemFunction002, LoadError> ResolveSystemFunction002() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction002>(s_cache, ModuleName, "SystemFunction002");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction002(std::uint32_t* outValue, std::uint8_t* outputBytes, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveSystemFunction002();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outputBytes, outValue2);
}
/// @brief Dynamic wrapper for `SystemFunction003` (ord=1767 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=CRYPTBASE.SystemFunction003).
using TFnSystemFunction003 = std::uintptr_t(CBNT_WINAPI*)(std::uint8_t* outputBytes, std::uint8_t* outputBytes2);
[[nodiscard]] inline std::expected<TFnSystemFunction003, LoadError> ResolveSystemFunction003() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction003>(s_cache, ModuleName, "SystemFunction003");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSystemFunction003(std::uint8_t* outputBytes, std::uint8_t* outputBytes2) noexcept
{
    const auto fn = ResolveSystemFunction003();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBytes, outputBytes2);
}
/// @brief Dynamic wrapper for `SystemFunction004` (ord=1768 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=CRYPTBASE.SystemFunction004).
using TFnSystemFunction004 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int64_t* outInt64, HLOCAL item);
[[nodiscard]] inline std::expected<TFnSystemFunction004, LoadError> ResolveSystemFunction004() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction004>(s_cache, ModuleName, "SystemFunction004");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction004(std::uintptr_t contextValue, std::int64_t* outInt64, HLOCAL item) noexcept
{
    const auto fn = ResolveSystemFunction004();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outInt64, item);
}
/// @brief Dynamic wrapper for `SystemFunction005` (ord=1769 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=CRYPTBASE.SystemFunction005).
using TFnSystemFunction005 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int64_t* outInt64, HLOCAL item);
[[nodiscard]] inline std::expected<TFnSystemFunction005, LoadError> ResolveSystemFunction005() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction005>(s_cache, ModuleName, "SystemFunction005");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction005(std::uintptr_t contextValue, std::int64_t* outInt64, HLOCAL item) noexcept
{
    const auto fn = ResolveSystemFunction005();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outInt64, item);
}
/// @brief Dynamic wrapper for `SystemFunction006` (ord=1770 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=CRYPTSP.SystemFunction006).
using TFnSystemFunction006 = std::int32_t(CBNT_WINAPI*)(std::uint8_t* outputBytes, std::uint8_t* outputBytes2);
[[nodiscard]] inline std::expected<TFnSystemFunction006, LoadError> ResolveSystemFunction006() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction006>(s_cache, ModuleName, "SystemFunction006");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction006(std::uint8_t* outputBytes, std::uint8_t* outputBytes2) noexcept
{
    const auto fn = ResolveSystemFunction006();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBytes, outputBytes2);
}
/// @brief Dynamic wrapper for `SystemFunction007` (ord=1771 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=CRYPTSP.SystemFunction007).
using TFnSystemFunction007 = std::int32_t(CBNT_WINAPI*)(std::uint16_t* outputWords, std::uint8_t* outputBytes);
[[nodiscard]] inline std::expected<TFnSystemFunction007, LoadError> ResolveSystemFunction007() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction007>(s_cache, ModuleName, "SystemFunction007");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction007(std::uint16_t* outputWords, std::uint8_t* outputBytes) noexcept
{
    const auto fn = ResolveSystemFunction007();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputWords, outputBytes);
}
/// @brief Forwarded to cryptsp!SystemFunction008 (LM response, 12B stdcall). (ord=1772 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction008)
using TFnSystemFunction008 = std::int32_t(CBNT_WINAPI*)(const void* challenge, const void* owfPassword, void* outResponse);
[[nodiscard]] inline std::expected<TFnSystemFunction008, LoadError> ResolveSystemFunction008() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction008>(s_cache, ModuleName, "SystemFunction008");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction008(const void* challenge, const void* owfPassword, void* outResponse) noexcept
{
    const auto fn = ResolveSystemFunction008();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(challenge, owfPassword, outResponse);
}
/// @brief Forwarded to cryptsp!SystemFunction009 (NT response, 12B stdcall). (ord=1773 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction009)
using TFnSystemFunction009 = std::int32_t(CBNT_WINAPI*)(const void* challenge, const void* owfPassword, void* outResponse);
[[nodiscard]] inline std::expected<TFnSystemFunction009, LoadError> ResolveSystemFunction009() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction009>(s_cache, ModuleName, "SystemFunction009");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction009(const void* challenge, const void* owfPassword, void* outResponse) noexcept
{
    const auto fn = ResolveSystemFunction009();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(challenge, owfPassword, outResponse);
}
/// @brief Dynamic wrapper for `SystemFunction010` (ord=1774 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction010).
using TFnSystemFunction010 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint8_t* outputBytes);
[[nodiscard]] inline std::expected<TFnSystemFunction010, LoadError> ResolveSystemFunction010() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction010>(s_cache, ModuleName, "SystemFunction010");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction010(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint8_t* outputBytes) noexcept
{
    const auto fn = ResolveSystemFunction010();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, outputBytes);
}
/// @brief Dynamic wrapper for `SystemFunction011` (ord=1775 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction011).
using TFnSystemFunction011 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint8_t* outputBytes);
[[nodiscard]] inline std::expected<TFnSystemFunction011, LoadError> ResolveSystemFunction011() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction011>(s_cache, ModuleName, "SystemFunction011");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction011(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint8_t* outputBytes) noexcept
{
    const auto fn = ResolveSystemFunction011();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, outputBytes);
}
/// @brief Forwarded to cryptsp!SystemFunction012 (DES encrypt block pair, 12B stdcall). (ord=1776 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction012)
using TFnSystemFunction012 = std::int32_t(CBNT_WINAPI*)(const void* clearData, const void* key, void* outCypher);
[[nodiscard]] inline std::expected<TFnSystemFunction012, LoadError> ResolveSystemFunction012() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction012>(s_cache, ModuleName, "SystemFunction012");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction012(const void* clearData, const void* key, void* outCypher) noexcept
{
    const auto fn = ResolveSystemFunction012();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clearData, key, outCypher);
}
/// @brief Dynamic wrapper for `SystemFunction013` (ord=1777 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction013).
using TFnSystemFunction013 = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint8_t* outputBytes, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnSystemFunction013, LoadError> ResolveSystemFunction013() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction013>(s_cache, ModuleName, "SystemFunction013");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction013(std::uint32_t* outValue, std::uint8_t* outputBytes, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveSystemFunction013();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outputBytes, outValue2);
}
/// @brief Forwarded to cryptsp!SystemFunction014 (DES encrypt block pair, 12B stdcall). (ord=1778 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction014)
using TFnSystemFunction014 = std::int32_t(CBNT_WINAPI*)(const void* clearData, const void* key, void* outCypher);
[[nodiscard]] inline std::expected<TFnSystemFunction014, LoadError> ResolveSystemFunction014() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction014>(s_cache, ModuleName, "SystemFunction014");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction014(const void* clearData, const void* key, void* outCypher) noexcept
{
    const auto fn = ResolveSystemFunction014();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clearData, key, outCypher);
}
/// @brief Dynamic wrapper for `SystemFunction015` (ord=1779 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction015).
using TFnSystemFunction015 = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint8_t* outputBytes, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnSystemFunction015, LoadError> ResolveSystemFunction015() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction015>(s_cache, ModuleName, "SystemFunction015");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction015(std::uint32_t* outValue, std::uint8_t* outputBytes, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveSystemFunction015();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outputBytes, outValue2);
}
/// @brief Forwarded to cryptsp!SystemFunction016 (DES encrypt block pair, 12B stdcall). (ord=1780 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction016)
using TFnSystemFunction016 = std::int32_t(CBNT_WINAPI*)(const void* clearData, const void* key, void* outCypher);
[[nodiscard]] inline std::expected<TFnSystemFunction016, LoadError> ResolveSystemFunction016() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction016>(s_cache, ModuleName, "SystemFunction016");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction016(const void* clearData, const void* key, void* outCypher) noexcept
{
    const auto fn = ResolveSystemFunction016();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clearData, key, outCypher);
}
/// @brief Dynamic wrapper for `SystemFunction017` (ord=1781 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSystemFunction017 = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint8_t* outputBytes, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnSystemFunction017, LoadError> ResolveSystemFunction017() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction017>(s_cache, ModuleName, "SystemFunction017");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction017(std::uint32_t* outValue, std::uint8_t* outputBytes, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveSystemFunction017();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outputBytes, outValue2);
}
/// @brief Forwarded to cryptsp!SystemFunction018 (DES encrypt block pair, 12B stdcall). (ord=1782 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction018)
using TFnSystemFunction018 = std::int32_t(CBNT_WINAPI*)(const void* clearData, const void* key, void* outCypher);
[[nodiscard]] inline std::expected<TFnSystemFunction018, LoadError> ResolveSystemFunction018() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction018>(s_cache, ModuleName, "SystemFunction018");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction018(const void* clearData, const void* key, void* outCypher) noexcept
{
    const auto fn = ResolveSystemFunction018();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clearData, key, outCypher);
}
/// @brief Dynamic wrapper for `SystemFunction019` (ord=1783 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSystemFunction019 = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint8_t* outputBytes, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnSystemFunction019, LoadError> ResolveSystemFunction019() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction019>(s_cache, ModuleName, "SystemFunction019");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction019(std::uint32_t* outValue, std::uint8_t* outputBytes, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveSystemFunction019();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outputBytes, outValue2);
}
/// @brief Forwarded to cryptsp!SystemFunction020 (DES encrypt block pair, 12B stdcall). (ord=1784 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction020)
using TFnSystemFunction020 = std::int32_t(CBNT_WINAPI*)(const void* clearData, const void* key, void* outCypher);
[[nodiscard]] inline std::expected<TFnSystemFunction020, LoadError> ResolveSystemFunction020() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction020>(s_cache, ModuleName, "SystemFunction020");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction020(const void* clearData, const void* key, void* outCypher) noexcept
{
    const auto fn = ResolveSystemFunction020();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clearData, key, outCypher);
}
/// @brief Dynamic wrapper for `SystemFunction021` (ord=1785 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction021).
using TFnSystemFunction021 = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint8_t* outputBytes, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnSystemFunction021, LoadError> ResolveSystemFunction021() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction021>(s_cache, ModuleName, "SystemFunction021");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction021(std::uint32_t* outValue, std::uint8_t* outputBytes, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveSystemFunction021();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outputBytes, outValue2);
}
/// @brief Forwarded to cryptsp!SystemFunction022 (DES encrypt block pair, 12B stdcall). (ord=1786 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction022)
using TFnSystemFunction022 = std::int32_t(CBNT_WINAPI*)(const void* clearData, const void* key, void* outCypher);
[[nodiscard]] inline std::expected<TFnSystemFunction022, LoadError> ResolveSystemFunction022() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction022>(s_cache, ModuleName, "SystemFunction022");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction022(const void* clearData, const void* key, void* outCypher) noexcept
{
    const auto fn = ResolveSystemFunction022();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clearData, key, outCypher);
}
/// @brief Dynamic wrapper for `SystemFunction023` (ord=1787 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction023).
using TFnSystemFunction023 = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint8_t* outputBytes, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnSystemFunction023, LoadError> ResolveSystemFunction023() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction023>(s_cache, ModuleName, "SystemFunction023");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction023(std::uint32_t* outValue, std::uint8_t* outputBytes, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveSystemFunction023();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outputBytes, outValue2);
}
/// @brief Forwarded to cryptsp!SystemFunction024 (DES encrypt OWF with RID, 12B stdcall). (ord=1788 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction024)
using TFnSystemFunction024 = std::int32_t(CBNT_WINAPI*)(const void* clearOwf, const std::uint32_t* index, void* outCypherOwf);
[[nodiscard]] inline std::expected<TFnSystemFunction024, LoadError> ResolveSystemFunction024() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction024>(s_cache, ModuleName, "SystemFunction024");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction024(const void* clearOwf, const std::uint32_t* index, void* outCypherOwf) noexcept
{
    const auto fn = ResolveSystemFunction024();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clearOwf, index, outCypherOwf);
}
/// @brief Dynamic wrapper for `SystemFunction025` (ord=1789 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction025).
using TFnSystemFunction025 = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, char* buffer, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnSystemFunction025, LoadError> ResolveSystemFunction025() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction025>(s_cache, ModuleName, "SystemFunction025");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction025(std::uint32_t* outValue, char* buffer, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveSystemFunction025();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, buffer, outValue2);
}
/// @brief Forwarded to cryptsp!SystemFunction026 (DES encrypt OWF with RID, 12B stdcall). (ord=1790 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction026)
using TFnSystemFunction026 = std::int32_t(CBNT_WINAPI*)(const void* clearOwf, const std::uint32_t* index, void* outCypherOwf);
[[nodiscard]] inline std::expected<TFnSystemFunction026, LoadError> ResolveSystemFunction026() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction026>(s_cache, ModuleName, "SystemFunction026");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction026(const void* clearOwf, const std::uint32_t* index, void* outCypherOwf) noexcept
{
    const auto fn = ResolveSystemFunction026();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clearOwf, index, outCypherOwf);
}
/// @brief Dynamic wrapper for `SystemFunction027` (ord=1791 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=CRYPTSP.SystemFunction027).
using TFnSystemFunction027 = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, char* buffer, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnSystemFunction027, LoadError> ResolveSystemFunction027() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction027>(s_cache, ModuleName, "SystemFunction027");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction027(std::uint32_t* outValue, char* buffer, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveSystemFunction027();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, buffer, outValue2);
}
/// @brief Dynamic wrapper for `SystemFunction028` (ord=1792 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=CRYPTBASE.SystemFunction028).
using TFnSystemFunction028 = std::int32_t(CBNT_WINAPI*)(void* CContext, void* source1);
[[nodiscard]] inline std::expected<TFnSystemFunction028, LoadError> ResolveSystemFunction028() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction028>(s_cache, ModuleName, "SystemFunction028");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction028(void* CContext, void* source1) noexcept
{
    const auto fn = ResolveSystemFunction028();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(CContext, source1);
}
/// @brief Dynamic wrapper for `SystemFunction029` (ord=1793 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=CRYPTBASE.SystemFunction029).
using TFnSystemFunction029 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, void* outputBuffer);
[[nodiscard]] inline std::expected<TFnSystemFunction029, LoadError> ResolveSystemFunction029() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction029>(s_cache, ModuleName, "SystemFunction029");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction029(std::uintptr_t contextValue, void* outputBuffer) noexcept
{
    const auto fn = ResolveSystemFunction029();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outputBuffer);
}
/// @brief Dynamic wrapper for `SystemFunction030` (ord=1794 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=CRYPTSP.SystemFunction030).
using TFnSystemFunction030 = bool(CBNT_WINAPI*)(const void* inputBuffer, const void* inputBuffer2);
[[nodiscard]] inline std::expected<TFnSystemFunction030, LoadError> ResolveSystemFunction030() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction030>(s_cache, ModuleName, "SystemFunction030");
}
[[nodiscard]] inline std::expected<bool, LoadError> InvokeSystemFunction030(const void* inputBuffer, const void* inputBuffer2) noexcept
{
    const auto fn = ResolveSystemFunction030();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBuffer2);
}
/// @brief Dynamic wrapper for `SystemFunction031` (ord=1795 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=CRYPTSP.SystemFunction031).
using TFnSystemFunction031 = bool(CBNT_WINAPI*)(const void* inputBuffer, const void* inputBuffer2);
[[nodiscard]] inline std::expected<TFnSystemFunction031, LoadError> ResolveSystemFunction031() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction031>(s_cache, ModuleName, "SystemFunction031");
}
[[nodiscard]] inline std::expected<bool, LoadError> InvokeSystemFunction031(const void* inputBuffer, const void* inputBuffer2) noexcept
{
    const auto fn = ResolveSystemFunction031();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBuffer2);
}
/// @brief Forwarded to cryptsp!SystemFunction032 (RC4 in-place USTRING cipher, 8B stdcall). (ord=1796 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B | fwd=CRYPTSP.SystemFunction032)
using TFnSystemFunction032 = std::int32_t(CBNT_WINAPI*)(void* data, const void* key);
[[nodiscard]] inline std::expected<TFnSystemFunction032, LoadError> ResolveSystemFunction032() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction032>(s_cache, ModuleName, "SystemFunction032");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction032(void* data, const void* key) noexcept
{
    const auto fn = ResolveSystemFunction032();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(data, key);
}
/// @brief Forwarded to cryptsp!SystemFunction033 (RC4 in-place USTRING cipher alias, 8B stdcall). (ord=1797 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B | fwd=CRYPTSP.SystemFunction033)
using TFnSystemFunction033 = std::int32_t(CBNT_WINAPI*)(void* data, const void* key);
[[nodiscard]] inline std::expected<TFnSystemFunction033, LoadError> ResolveSystemFunction033() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction033>(s_cache, ModuleName, "SystemFunction033");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction033(void* data, const void* key) noexcept
{
    const auto fn = ResolveSystemFunction033();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(data, key);
}
/// @brief Dynamic wrapper for `SystemFunction034` (ord=1798 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=CRYPTBASE.SystemFunction034).
using TFnSystemFunction034 = std::int32_t(CBNT_WINAPI*)(void* binding, HANDLE* fileHandle, void* source1);
[[nodiscard]] inline std::expected<TFnSystemFunction034, LoadError> ResolveSystemFunction034() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction034>(s_cache, ModuleName, "SystemFunction034");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction034(void* binding, HANDLE* fileHandle, void* source1) noexcept
{
    const auto fn = ResolveSystemFunction034();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(binding, fileHandle, source1);
}
/// @brief Dynamic wrapper for `SystemFunction035` (ord=1799 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=CRYPTSP.CheckSignatureInFile).
using TFnSystemFunction035 = std::int32_t(CBNT_WINAPI*)(const wchar_t* fileName);
[[nodiscard]] inline std::expected<TFnSystemFunction035, LoadError> ResolveSystemFunction035() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction035>(s_cache, ModuleName, "SystemFunction035");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction035(const wchar_t* fileName) noexcept
{
    const auto fn = ResolveSystemFunction035();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName);
}
/// @brief Dynamic wrapper for `SystemFunction036` (ord=1800 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=CRYPTBASE.SystemFunction036).
using TFnSystemFunction036 = std::uint8_t(CBNT_WINAPI*)(void* randomBuffer, std::uint32_t randomBufferLength);
[[nodiscard]] inline std::expected<TFnSystemFunction036, LoadError> ResolveSystemFunction036() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction036>(s_cache, ModuleName, "SystemFunction036");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeSystemFunction036(void* randomBuffer, std::uint32_t randomBufferLength) noexcept
{
    const auto fn = ResolveSystemFunction036();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(randomBuffer, randomBufferLength);
}
/// @brief Dynamic wrapper for `SystemFunction040` (ord=1801 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=CRYPTBASE.SystemFunction040).
using TFnSystemFunction040 = std::int32_t(CBNT_WINAPI*)(void* memory, std::uint32_t memorySize, std::uint32_t optionFlags);
[[nodiscard]] inline std::expected<TFnSystemFunction040, LoadError> ResolveSystemFunction040() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction040>(s_cache, ModuleName, "SystemFunction040");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction040(void* memory, std::uint32_t memorySize, std::uint32_t optionFlags) noexcept
{
    const auto fn = ResolveSystemFunction040();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(memory, memorySize, optionFlags);
}
/// @brief Dynamic wrapper for `SystemFunction041` (ord=1802 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=CRYPTBASE.SystemFunction041).
using TFnSystemFunction041 = std::int32_t(CBNT_WINAPI*)(void* memory, std::uint32_t memorySize, std::uint32_t optionFlags);
[[nodiscard]] inline std::expected<TFnSystemFunction041, LoadError> ResolveSystemFunction041() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSystemFunction041>(s_cache, ModuleName, "SystemFunction041");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSystemFunction041(void* memory, std::uint32_t memorySize, std::uint32_t optionFlags) noexcept
{
    const auto fn = ResolveSystemFunction041();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(memory, memorySize, optionFlags);
}
/// @brief Dynamic wrapper for `TraceEvent` (ord=1803 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=12B | fwd=ntdll.EtwLogTraceEvent).
using TFnTraceEvent = std::uint32_t(CBNT_WINAPI*)(std::uint64_t sessionHandle, void* eventTrace);
[[nodiscard]] inline std::expected<TFnTraceEvent, LoadError> ResolveTraceEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTraceEvent>(s_cache, ModuleName, "TraceEvent");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeTraceEvent(std::uint64_t sessionHandle, void* eventTrace) noexcept
{
    const auto fn = ResolveTraceEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sessionHandle, eventTrace);
}
/// @brief Dynamic wrapper for `TraceEventInstance` (ord=1804 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=20B | fwd=ntdll.EtwTraceEventInstance).
using TFnTraceEventInstance = std::uint32_t(CBNT_WINAPI*)(std::uint64_t sessionHandle, void* eventTrace, void* instInfo, void* parentInstInfo);
[[nodiscard]] inline std::expected<TFnTraceEventInstance, LoadError> ResolveTraceEventInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTraceEventInstance>(s_cache, ModuleName, "TraceEventInstance");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeTraceEventInstance(std::uint64_t sessionHandle, void* eventTrace, void* instInfo, void* parentInstInfo) noexcept
{
    const auto fn = ResolveTraceEventInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sessionHandle, eventTrace, instInfo, parentInstInfo);
}
/// @brief Dynamic wrapper for `TraceMessage` (ord=1805 | minBuild=26100 | abi=sdk_variadic | syswow64Ret=0B | fwd=ntdll.EtwTraceMessage).
using TFnTraceMessage = std::uint32_t(__cdecl*)(std::uint64_t loggerHandle, std::uint32_t messageFlags, const GUID* messageGuid, std::uint16_t messageNumber, ...);
[[nodiscard]] inline std::expected<TFnTraceMessage, LoadError> ResolveTraceMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTraceMessage>(s_cache, ModuleName, "TraceMessage");
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeTraceMessage(std::uint64_t loggerHandle, std::uint32_t messageFlags, const GUID* messageGuid, std::uint16_t messageNumber, TArgs... extraArgs) noexcept
{
    const auto fn = ResolveTraceMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(loggerHandle, messageFlags, messageGuid, messageNumber, extraArgs...);
}
/// @brief Dynamic wrapper for `TraceMessageVa` (ord=1806 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=24B | fwd=ntdll.EtwTraceMessageVa).
using TFnTraceMessageVa = std::uint32_t(CBNT_WINAPI*)(std::uint64_t sessionHandle, std::uint32_t messageFlags, const void* messageGuid, std::uint16_t messageNumber, void* messageArgList);
[[nodiscard]] inline std::expected<TFnTraceMessageVa, LoadError> ResolveTraceMessageVa() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTraceMessageVa>(s_cache, ModuleName, "TraceMessageVa");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeTraceMessageVa(std::uint64_t sessionHandle, std::uint32_t messageFlags, const void* messageGuid, std::uint16_t messageNumber, void* messageArgList) noexcept
{
    const auto fn = ResolveTraceMessageVa();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sessionHandle, messageFlags, messageGuid, messageNumber, messageArgList);
}
/// @brief Dynamic wrapper for `TraceQueryInformation` (ord=1807 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=api-ms-win-eventing-controller-l1-1-0.TraceQueryInformation).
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
/// @brief Dynamic wrapper for `TraceSetInformation` (ord=1808 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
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
/// @brief Official Win11 SDK um/aclapi.h + advapi32.lib `_TreeResetNamedSecurityInfoA@44`. (ord=1809 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=44B)
using TFnTreeResetNamedSecurityInfoA = std::uint32_t(CBNT_WINAPI*)(char* objectName, std::uint32_t objectType, std::uint32_t securityInfo, void* owner, void* group, ACL* dacl, ACL* sacl, std::int32_t keepExplicit, void* progressFn, std::uint32_t progressInvokeSetting, void* args);
[[nodiscard]] inline std::expected<TFnTreeResetNamedSecurityInfoA, LoadError> ResolveTreeResetNamedSecurityInfoA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTreeResetNamedSecurityInfoA>(s_cache, ModuleName, "TreeResetNamedSecurityInfoA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeTreeResetNamedSecurityInfoA(char* objectName, std::uint32_t objectType, std::uint32_t securityInfo, void* owner, void* group, ACL* dacl, ACL* sacl, std::int32_t keepExplicit, void* progressFn, std::uint32_t progressInvokeSetting, void* args) noexcept
{
    const auto fn = ResolveTreeResetNamedSecurityInfoA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectName, objectType, securityInfo, owner, group, dacl, sacl, keepExplicit, progressFn, progressInvokeSetting, args);
}
/// @brief Promoted from exact A/W sibling TreeResetNamedSecurityInfoA. (ord=1810 | minBuild=26100 | abi=sibling_aw_verified | syswow64Ret=44B)
using TFnTreeResetNamedSecurityInfoW = std::uint32_t(CBNT_WINAPI*)(wchar_t* objectName, std::uint32_t objectType, std::uint32_t securityInfo, void* owner, void* group, ACL* dacl, ACL* sacl, std::int32_t keepExplicit, void* progressFn, std::uint32_t progressInvokeSetting, void* args);
[[nodiscard]] inline std::expected<TFnTreeResetNamedSecurityInfoW, LoadError> ResolveTreeResetNamedSecurityInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTreeResetNamedSecurityInfoW>(s_cache, ModuleName, "TreeResetNamedSecurityInfoW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeTreeResetNamedSecurityInfoW(wchar_t* objectName, std::uint32_t objectType, std::uint32_t securityInfo, void* owner, void* group, ACL* dacl, ACL* sacl, std::int32_t keepExplicit, void* progressFn, std::uint32_t progressInvokeSetting, void* args) noexcept
{
    const auto fn = ResolveTreeResetNamedSecurityInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectName, objectType, securityInfo, owner, group, dacl, sacl, keepExplicit, progressFn, progressInvokeSetting, args);
}
/// @brief Official Win11 SDK um/aclapi.h + advapi32.lib `_TreeSetNamedSecurityInfoA@44`. (ord=1811 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=44B)
using TFnTreeSetNamedSecurityInfoA = std::uint32_t(CBNT_WINAPI*)(char* objectName, std::uint32_t objectType, std::uint32_t securityInfo, void* owner, void* group, ACL* dacl, ACL* sacl, std::uint32_t action, void* progressFn, std::uint32_t progressInvokeSetting, void* args);
[[nodiscard]] inline std::expected<TFnTreeSetNamedSecurityInfoA, LoadError> ResolveTreeSetNamedSecurityInfoA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTreeSetNamedSecurityInfoA>(s_cache, ModuleName, "TreeSetNamedSecurityInfoA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeTreeSetNamedSecurityInfoA(char* objectName, std::uint32_t objectType, std::uint32_t securityInfo, void* owner, void* group, ACL* dacl, ACL* sacl, std::uint32_t action, void* progressFn, std::uint32_t progressInvokeSetting, void* args) noexcept
{
    const auto fn = ResolveTreeSetNamedSecurityInfoA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectName, objectType, securityInfo, owner, group, dacl, sacl, action, progressFn, progressInvokeSetting, args);
}
/// @brief Promoted from exact A/W sibling TreeSetNamedSecurityInfoA. (ord=1812 | minBuild=26100 | abi=sibling_aw_verified | syswow64Ret=44B)
using TFnTreeSetNamedSecurityInfoW = std::uint32_t(CBNT_WINAPI*)(wchar_t* objectName, std::uint32_t objectType, std::uint32_t securityInfo, void* owner, void* group, ACL* dacl, ACL* sacl, std::uint32_t action, void* progressFn, std::uint32_t progressInvokeSetting, void* args);
[[nodiscard]] inline std::expected<TFnTreeSetNamedSecurityInfoW, LoadError> ResolveTreeSetNamedSecurityInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTreeSetNamedSecurityInfoW>(s_cache, ModuleName, "TreeSetNamedSecurityInfoW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeTreeSetNamedSecurityInfoW(wchar_t* objectName, std::uint32_t objectType, std::uint32_t securityInfo, void* owner, void* group, ACL* dacl, ACL* sacl, std::uint32_t action, void* progressFn, std::uint32_t progressInvokeSetting, void* args) noexcept
{
    const auto fn = ResolveTreeSetNamedSecurityInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectName, objectType, securityInfo, owner, group, dacl, sacl, action, progressFn, progressInvokeSetting, args);
}
/// @brief Dynamic wrapper for `TrusteeAccessToObjectA` (ord=1813 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnTrusteeAccessToObjectA = std::int32_t(CBNT_WINAPI*)(char* multiByteString, std::uint32_t flags, char* buffer, void* context, std::uint32_t flags2, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnTrusteeAccessToObjectA, LoadError> ResolveTrusteeAccessToObjectA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTrusteeAccessToObjectA>(s_cache, ModuleName, "TrusteeAccessToObjectA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeTrusteeAccessToObjectA(char* multiByteString, std::uint32_t flags, char* buffer, void* context, std::uint32_t flags2, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveTrusteeAccessToObjectA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(multiByteString, flags, buffer, context, flags2, contextValue);
}
/// @brief Dynamic wrapper for `TrusteeAccessToObjectW` (ord=1814 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnTrusteeAccessToObjectW = std::uint32_t(CBNT_WINAPI*)(char* multiByteString, std::uint32_t flags, const wchar_t* str1, std::uintptr_t contextValue, std::uint32_t flags2, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnTrusteeAccessToObjectW, LoadError> ResolveTrusteeAccessToObjectW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTrusteeAccessToObjectW>(s_cache, ModuleName, "TrusteeAccessToObjectW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeTrusteeAccessToObjectW(char* multiByteString, std::uint32_t flags, const wchar_t* str1, std::uintptr_t contextValue, std::uint32_t flags2, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveTrusteeAccessToObjectW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(multiByteString, flags, str1, contextValue, flags2, contextValue2);
}
/// @brief Dynamic wrapper for `UninstallApplication` (ord=1815 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnUninstallApplication = std::uint32_t(CBNT_WINAPI*)(wchar_t* productCode, std::uint32_t dwStatus);
[[nodiscard]] inline std::expected<TFnUninstallApplication, LoadError> ResolveUninstallApplication() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUninstallApplication>(s_cache, ModuleName, "UninstallApplication");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeUninstallApplication(wchar_t* productCode, std::uint32_t dwStatus) noexcept
{
    const auto fn = ResolveUninstallApplication();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(productCode, dwStatus);
}
/// @brief Dynamic wrapper for `UnlockServiceDatabase` (ord=1816 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnUnlockServiceDatabase = std::int32_t(CBNT_WINAPI*)(void* scLock);
[[nodiscard]] inline std::expected<TFnUnlockServiceDatabase, LoadError> ResolveUnlockServiceDatabase() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUnlockServiceDatabase>(s_cache, ModuleName, "UnlockServiceDatabase");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUnlockServiceDatabase(void* scLock) noexcept
{
    const auto fn = ResolveUnlockServiceDatabase();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(scLock);
}
/// @brief Dynamic wrapper for `UnregisterIdleTask` (ord=1817 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnUnregisterIdleTask = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, HANDLE hObject, HANDLE handle);
[[nodiscard]] inline std::expected<TFnUnregisterIdleTask, LoadError> ResolveUnregisterIdleTask() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUnregisterIdleTask>(s_cache, ModuleName, "UnregisterIdleTask");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeUnregisterIdleTask(std::uintptr_t contextValue, HANDLE hObject, HANDLE handle) noexcept
{
    const auto fn = ResolveUnregisterIdleTask();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, hObject, handle);
}
/// @brief Dynamic wrapper for `UnregisterTraceGuids` (ord=1818 | minBuild=26100 | abi=ntdll_forwarder_verified | syswow64Ret=8B | fwd=ntdll.EtwUnregisterTraceGuids).
using TFnUnregisterTraceGuids = std::uint32_t(CBNT_WINAPI*)(std::uint64_t registrationHandle);
[[nodiscard]] inline std::expected<TFnUnregisterTraceGuids, LoadError> ResolveUnregisterTraceGuids() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUnregisterTraceGuids>(s_cache, ModuleName, "UnregisterTraceGuids");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeUnregisterTraceGuids(std::uint64_t registrationHandle) noexcept
{
    const auto fn = ResolveUnregisterTraceGuids();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(registrationHandle);
}
/// @brief Dynamic wrapper for `UpdateTraceA` (ord=1819 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnUpdateTraceA = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceId, const char* instanceName, void* properties);
[[nodiscard]] inline std::expected<TFnUpdateTraceA, LoadError> ResolveUpdateTraceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUpdateTraceA>(s_cache, ModuleName, "UpdateTraceA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeUpdateTraceA(std::uint64_t traceId, const char* instanceName, void* properties) noexcept
{
    const auto fn = ResolveUpdateTraceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, instanceName, properties);
}
/// @brief Dynamic wrapper for `UpdateTraceW` (ord=1820 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnUpdateTraceW = std::uint32_t(CBNT_WINAPI*)(std::uint64_t traceId, const wchar_t* instanceName, void* properties);
[[nodiscard]] inline std::expected<TFnUpdateTraceW, LoadError> ResolveUpdateTraceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUpdateTraceW>(s_cache, ModuleName, "UpdateTraceW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeUpdateTraceW(std::uint64_t traceId, const wchar_t* instanceName, void* properties) noexcept
{
    const auto fn = ResolveUpdateTraceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceId, instanceName, properties);
}
/// @brief Dynamic wrapper for `UsePinForEncryptedFilesA` (ord=1821 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnUsePinForEncryptedFilesA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnUsePinForEncryptedFilesA, LoadError> ResolveUsePinForEncryptedFilesA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUsePinForEncryptedFilesA>(s_cache, ModuleName, "UsePinForEncryptedFilesA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeUsePinForEncryptedFilesA(std::uint32_t flags, std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveUsePinForEncryptedFilesA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, contextValue, contextValue2);
}
/// @brief Dynamic wrapper for `UsePinForEncryptedFilesW` (ord=1822 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnUsePinForEncryptedFilesW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uintptr_t contextValue, const wchar_t* sourceString);
[[nodiscard]] inline std::expected<TFnUsePinForEncryptedFilesW, LoadError> ResolveUsePinForEncryptedFilesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUsePinForEncryptedFilesW>(s_cache, ModuleName, "UsePinForEncryptedFilesW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeUsePinForEncryptedFilesW(std::uint32_t flags, std::uintptr_t contextValue, const wchar_t* sourceString) noexcept
{
    const auto fn = ResolveUsePinForEncryptedFilesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, contextValue, sourceString);
}
/// @brief Dynamic wrapper for `WaitServiceState` (ord=1823 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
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
/// @brief Dynamic wrapper for `WmiCloseBlock` (ord=1824 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWmiCloseBlock = std::uint32_t(CBNT_WINAPI*)(HANDLE handle);
[[nodiscard]] inline std::expected<TFnWmiCloseBlock, LoadError> ResolveWmiCloseBlock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiCloseBlock>(s_cache, ModuleName, "WmiCloseBlock");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiCloseBlock(HANDLE handle) noexcept
{
    const auto fn = ResolveWmiCloseBlock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle);
}
/// @brief WMI helper WmiDevInstToInstanceNameA (16B stdcall). (ord=1825 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnWmiDevInstToInstanceNameA = std::uint32_t(CBNT_WINAPI*)(char* instanceName, std::uint32_t instanceNameChars, const char* devInst, std::uint32_t instanceIndex);
[[nodiscard]] inline std::expected<TFnWmiDevInstToInstanceNameA, LoadError> ResolveWmiDevInstToInstanceNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiDevInstToInstanceNameA>(s_cache, ModuleName, "WmiDevInstToInstanceNameA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiDevInstToInstanceNameA(char* instanceName, std::uint32_t instanceNameChars, const char* devInst, std::uint32_t instanceIndex) noexcept
{
    const auto fn = ResolveWmiDevInstToInstanceNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instanceName, instanceNameChars, devInst, instanceIndex);
}
/// @brief WMI helper WmiDevInstToInstanceNameW (16B stdcall). (ord=1826 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnWmiDevInstToInstanceNameW = std::uint32_t(CBNT_WINAPI*)(wchar_t* instanceName, std::uint32_t instanceNameChars, const wchar_t* devInst, std::uint32_t instanceIndex);
[[nodiscard]] inline std::expected<TFnWmiDevInstToInstanceNameW, LoadError> ResolveWmiDevInstToInstanceNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiDevInstToInstanceNameW>(s_cache, ModuleName, "WmiDevInstToInstanceNameW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiDevInstToInstanceNameW(wchar_t* instanceName, std::uint32_t instanceNameChars, const wchar_t* devInst, std::uint32_t instanceIndex) noexcept
{
    const auto fn = ResolveWmiDevInstToInstanceNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instanceName, instanceNameChars, devInst, instanceIndex);
}
/// @brief Dynamic wrapper for `WmiEnumerateGuids` (ord=1827 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWmiEnumerateGuids = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnWmiEnumerateGuids, LoadError> ResolveWmiEnumerateGuids() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiEnumerateGuids>(s_cache, ModuleName, "WmiEnumerateGuids");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiEnumerateGuids(std::uintptr_t contextValue, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveWmiEnumerateGuids();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outValue);
}
/// @brief Dynamic wrapper for `WmiExecuteMethodA` (ord=1828 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnWmiExecuteMethodA = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const char* multiByteStr, std::uint32_t flags, std::size_t size, void* src, std::uint32_t* outValue, HLOCAL dst);
[[nodiscard]] inline std::expected<TFnWmiExecuteMethodA, LoadError> ResolveWmiExecuteMethodA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiExecuteMethodA>(s_cache, ModuleName, "WmiExecuteMethodA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiExecuteMethodA(std::uintptr_t contextValue, const char* multiByteStr, std::uint32_t flags, std::size_t size, void* src, std::uint32_t* outValue, HLOCAL dst) noexcept
{
    const auto fn = ResolveWmiExecuteMethodA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, multiByteStr, flags, size, src, outValue, dst);
}
/// @brief Dynamic wrapper for `WmiExecuteMethodW` (ord=1829 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnWmiExecuteMethodW = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint16_t* outputWords, std::uint32_t flags, std::size_t size, void* src, std::uint32_t* outValue, HLOCAL dst);
[[nodiscard]] inline std::expected<TFnWmiExecuteMethodW, LoadError> ResolveWmiExecuteMethodW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiExecuteMethodW>(s_cache, ModuleName, "WmiExecuteMethodW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiExecuteMethodW(std::uintptr_t contextValue, std::uint16_t* outputWords, std::uint32_t flags, std::size_t size, void* src, std::uint32_t* outValue, HLOCAL dst) noexcept
{
    const auto fn = ResolveWmiExecuteMethodW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outputWords, flags, size, src, outValue, dst);
}
/// @brief Dynamic wrapper for `WmiFileHandleToInstanceNameA` (ord=1830 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWmiFileHandleToInstanceNameA = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t* outValue, char* multiByteStr);
[[nodiscard]] inline std::expected<TFnWmiFileHandleToInstanceNameA, LoadError> ResolveWmiFileHandleToInstanceNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiFileHandleToInstanceNameA>(s_cache, ModuleName, "WmiFileHandleToInstanceNameA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiFileHandleToInstanceNameA(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t* outValue, char* multiByteStr) noexcept
{
    const auto fn = ResolveWmiFileHandleToInstanceNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, outValue, multiByteStr);
}
/// @brief Dynamic wrapper for `WmiFileHandleToInstanceNameW` (ord=1831 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWmiFileHandleToInstanceNameW = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t* outValue, wchar_t* pszDest);
[[nodiscard]] inline std::expected<TFnWmiFileHandleToInstanceNameW, LoadError> ResolveWmiFileHandleToInstanceNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiFileHandleToInstanceNameW>(s_cache, ModuleName, "WmiFileHandleToInstanceNameW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiFileHandleToInstanceNameW(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t* outValue, wchar_t* pszDest) noexcept
{
    const auto fn = ResolveWmiFileHandleToInstanceNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, outValue, pszDest);
}
/// @brief Dynamic wrapper for `WmiFreeBuffer` (ord=1832 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWmiFreeBuffer = std::uint8_t(CBNT_WINAPI*)(void* baseAddress);
[[nodiscard]] inline std::expected<TFnWmiFreeBuffer, LoadError> ResolveWmiFreeBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiFreeBuffer>(s_cache, ModuleName, "WmiFreeBuffer");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeWmiFreeBuffer(void* baseAddress) noexcept
{
    const auto fn = ResolveWmiFreeBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress);
}
/// @brief Dynamic wrapper for `WmiMofEnumerateResourcesA` (ord=1833 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWmiMofEnumerateResourcesA = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t* outValue, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnWmiMofEnumerateResourcesA, LoadError> ResolveWmiMofEnumerateResourcesA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiMofEnumerateResourcesA>(s_cache, ModuleName, "WmiMofEnumerateResourcesA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiMofEnumerateResourcesA(std::uintptr_t contextValue, std::uint32_t* outValue, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveWmiMofEnumerateResourcesA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outValue, outQword);
}
/// @brief Dynamic wrapper for `WmiMofEnumerateResourcesW` (ord=1834 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWmiMofEnumerateResourcesW = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t* outValue, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnWmiMofEnumerateResourcesW, LoadError> ResolveWmiMofEnumerateResourcesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiMofEnumerateResourcesW>(s_cache, ModuleName, "WmiMofEnumerateResourcesW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiMofEnumerateResourcesW(std::uintptr_t contextValue, std::uint32_t* outValue, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveWmiMofEnumerateResourcesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outValue, outQword);
}
/// @brief Dynamic wrapper for `WmiNotificationRegistrationA` (ord=1835 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWmiNotificationRegistrationA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* outValue, char ch, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value);
[[nodiscard]] inline std::expected<TFnWmiNotificationRegistrationA, LoadError> ResolveWmiNotificationRegistrationA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiNotificationRegistrationA>(s_cache, ModuleName, "WmiNotificationRegistrationA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiNotificationRegistrationA(std::uint32_t* outValue, char ch, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value) noexcept
{
    const auto fn = ResolveWmiNotificationRegistrationA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, ch, contextValue, contextValue2, value);
}
/// @brief Dynamic wrapper for `WmiNotificationRegistrationW` (ord=1836 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWmiNotificationRegistrationW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* outValue, char ch, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value);
[[nodiscard]] inline std::expected<TFnWmiNotificationRegistrationW, LoadError> ResolveWmiNotificationRegistrationW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiNotificationRegistrationW>(s_cache, ModuleName, "WmiNotificationRegistrationW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiNotificationRegistrationW(std::uint32_t* outValue, char ch, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value) noexcept
{
    const auto fn = ResolveWmiNotificationRegistrationW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, ch, contextValue, contextValue2, value);
}
/// @brief Dynamic wrapper for `WmiOpenBlock` (ord=1837 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWmiOpenBlock = std::uint32_t(CBNT_WINAPI*)(void* objectContext, std::uint32_t flags, HANDLE* outHandle);
[[nodiscard]] inline std::expected<TFnWmiOpenBlock, LoadError> ResolveWmiOpenBlock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiOpenBlock>(s_cache, ModuleName, "WmiOpenBlock");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiOpenBlock(void* objectContext, std::uint32_t flags, HANDLE* outHandle) noexcept
{
    const auto fn = ResolveWmiOpenBlock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, flags, outHandle);
}
/// @brief Official WMI SDK / advapi32.lib `_WmiQueryAllDataA@12`. (ord=1838 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnWmiQueryAllDataA = std::uint32_t(CBNT_WINAPI*)(void* dataBlockHandle, std::uint32_t* bufferSize, void* buffer);
[[nodiscard]] inline std::expected<TFnWmiQueryAllDataA, LoadError> ResolveWmiQueryAllDataA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiQueryAllDataA>(s_cache, ModuleName, "WmiQueryAllDataA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiQueryAllDataA(void* dataBlockHandle, std::uint32_t* bufferSize, void* buffer) noexcept
{
    const auto fn = ResolveWmiQueryAllDataA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dataBlockHandle, bufferSize, buffer);
}
/// @brief Dynamic wrapper for `WmiQueryAllDataMultipleA` (ord=1839 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWmiQueryAllDataMultipleA = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, std::size_t* outSize, std::uint32_t* outputBuffer);
[[nodiscard]] inline std::expected<TFnWmiQueryAllDataMultipleA, LoadError> ResolveWmiQueryAllDataMultipleA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiQueryAllDataMultipleA>(s_cache, ModuleName, "WmiQueryAllDataMultipleA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiQueryAllDataMultipleA(std::uintptr_t contextValue, std::uint32_t flags, std::size_t* outSize, std::uint32_t* outputBuffer) noexcept
{
    const auto fn = ResolveWmiQueryAllDataMultipleA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, outSize, outputBuffer);
}
/// @brief Dynamic wrapper for `WmiQueryAllDataMultipleW` (ord=1840 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWmiQueryAllDataMultipleW = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, std::size_t* outSize, std::uint32_t* outputBuffer);
[[nodiscard]] inline std::expected<TFnWmiQueryAllDataMultipleW, LoadError> ResolveWmiQueryAllDataMultipleW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiQueryAllDataMultipleW>(s_cache, ModuleName, "WmiQueryAllDataMultipleW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiQueryAllDataMultipleW(std::uintptr_t contextValue, std::uint32_t flags, std::size_t* outSize, std::uint32_t* outputBuffer) noexcept
{
    const auto fn = ResolveWmiQueryAllDataMultipleW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, outSize, outputBuffer);
}
/// @brief Official WMI SDK / advapi32.lib `_WmiQueryAllDataW@12`. (ord=1841 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnWmiQueryAllDataW = std::uint32_t(CBNT_WINAPI*)(void* dataBlockHandle, std::uint32_t* bufferSize, void* buffer);
[[nodiscard]] inline std::expected<TFnWmiQueryAllDataW, LoadError> ResolveWmiQueryAllDataW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiQueryAllDataW>(s_cache, ModuleName, "WmiQueryAllDataW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiQueryAllDataW(void* dataBlockHandle, std::uint32_t* bufferSize, void* buffer) noexcept
{
    const auto fn = ResolveWmiQueryAllDataW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dataBlockHandle, bufferSize, buffer);
}
/// @brief Dynamic wrapper for `WmiQueryGuidInformation` (ord=1842 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWmiQueryGuidInformation = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnWmiQueryGuidInformation, LoadError> ResolveWmiQueryGuidInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiQueryGuidInformation>(s_cache, ModuleName, "WmiQueryGuidInformation");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiQueryGuidInformation(std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveWmiQueryGuidInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2);
}
/// @brief Official WMI SDK / advapi32.lib `_WmiQuerySingleInstanceA@16`. (ord=1843 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnWmiQuerySingleInstanceA = std::uint32_t(CBNT_WINAPI*)(void* dataBlockHandle, const char* instanceName, std::uint32_t* bufferSize, void* buffer);
[[nodiscard]] inline std::expected<TFnWmiQuerySingleInstanceA, LoadError> ResolveWmiQuerySingleInstanceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiQuerySingleInstanceA>(s_cache, ModuleName, "WmiQuerySingleInstanceA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiQuerySingleInstanceA(void* dataBlockHandle, const char* instanceName, std::uint32_t* bufferSize, void* buffer) noexcept
{
    const auto fn = ResolveWmiQuerySingleInstanceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dataBlockHandle, instanceName, bufferSize, buffer);
}
/// @brief Dynamic wrapper for `WmiQuerySingleInstanceMultipleA` (ord=1844 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWmiQuerySingleInstanceMultipleA = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t flags, std::uint32_t* outValue, std::uintptr_t outputBuffer);
[[nodiscard]] inline std::expected<TFnWmiQuerySingleInstanceMultipleA, LoadError> ResolveWmiQuerySingleInstanceMultipleA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiQuerySingleInstanceMultipleA>(s_cache, ModuleName, "WmiQuerySingleInstanceMultipleA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiQuerySingleInstanceMultipleA(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t flags, std::uint32_t* outValue, std::uintptr_t outputBuffer) noexcept
{
    const auto fn = ResolveWmiQuerySingleInstanceMultipleA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, flags, outValue, outputBuffer);
}
/// @brief Dynamic wrapper for `WmiQuerySingleInstanceMultipleW` (ord=1845 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWmiQuerySingleInstanceMultipleW = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t flags, std::uint32_t* outValue, std::uintptr_t outputBuffer);
[[nodiscard]] inline std::expected<TFnWmiQuerySingleInstanceMultipleW, LoadError> ResolveWmiQuerySingleInstanceMultipleW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiQuerySingleInstanceMultipleW>(s_cache, ModuleName, "WmiQuerySingleInstanceMultipleW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiQuerySingleInstanceMultipleW(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t flags, std::uint32_t* outValue, std::uintptr_t outputBuffer) noexcept
{
    const auto fn = ResolveWmiQuerySingleInstanceMultipleW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, flags, outValue, outputBuffer);
}
/// @brief Official WMI SDK / advapi32.lib `_WmiQuerySingleInstanceW@16`. (ord=1846 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnWmiQuerySingleInstanceW = std::uint32_t(CBNT_WINAPI*)(void* dataBlockHandle, const wchar_t* instanceName, std::uint32_t* bufferSize, void* buffer);
[[nodiscard]] inline std::expected<TFnWmiQuerySingleInstanceW, LoadError> ResolveWmiQuerySingleInstanceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiQuerySingleInstanceW>(s_cache, ModuleName, "WmiQuerySingleInstanceW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiQuerySingleInstanceW(void* dataBlockHandle, const wchar_t* instanceName, std::uint32_t* bufferSize, void* buffer) noexcept
{
    const auto fn = ResolveWmiQuerySingleInstanceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dataBlockHandle, instanceName, bufferSize, buffer);
}
/// @brief Dynamic wrapper for `WmiReceiveNotificationsA` (ord=1847 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWmiReceiveNotificationsA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uintptr_t contextValue, void* callback3, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnWmiReceiveNotificationsA, LoadError> ResolveWmiReceiveNotificationsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiReceiveNotificationsA>(s_cache, ModuleName, "WmiReceiveNotificationsA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiReceiveNotificationsA(std::uint32_t flags, std::uintptr_t contextValue, void* callback3, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveWmiReceiveNotificationsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, contextValue, callback3, contextValue2);
}
/// @brief Dynamic wrapper for `WmiReceiveNotificationsW` (ord=1848 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWmiReceiveNotificationsW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uintptr_t contextValue, void* callback3, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnWmiReceiveNotificationsW, LoadError> ResolveWmiReceiveNotificationsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiReceiveNotificationsW>(s_cache, ModuleName, "WmiReceiveNotificationsW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiReceiveNotificationsW(std::uint32_t flags, std::uintptr_t contextValue, void* callback3, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveWmiReceiveNotificationsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, contextValue, callback3, contextValue2);
}
/// @brief Dynamic wrapper for `WmiSetSingleInstanceA` (ord=1849 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWmiSetSingleInstanceA = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const char* multiByteStr, std::uint32_t flags, std::size_t outputBufferLength, void* src);
[[nodiscard]] inline std::expected<TFnWmiSetSingleInstanceA, LoadError> ResolveWmiSetSingleInstanceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiSetSingleInstanceA>(s_cache, ModuleName, "WmiSetSingleInstanceA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiSetSingleInstanceA(std::uintptr_t contextValue, const char* multiByteStr, std::uint32_t flags, std::size_t outputBufferLength, void* src) noexcept
{
    const auto fn = ResolveWmiSetSingleInstanceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, multiByteStr, flags, outputBufferLength, src);
}
/// @brief Dynamic wrapper for `WmiSetSingleInstanceW` (ord=1850 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWmiSetSingleInstanceW = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint16_t* outputWords, std::uint32_t flags, std::size_t outputBufferLength, void* src);
[[nodiscard]] inline std::expected<TFnWmiSetSingleInstanceW, LoadError> ResolveWmiSetSingleInstanceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiSetSingleInstanceW>(s_cache, ModuleName, "WmiSetSingleInstanceW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiSetSingleInstanceW(std::uintptr_t contextValue, std::uint16_t* outputWords, std::uint32_t flags, std::size_t outputBufferLength, void* src) noexcept
{
    const auto fn = ResolveWmiSetSingleInstanceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outputWords, flags, outputBufferLength, src);
}
/// @brief Dynamic wrapper for `WmiSetSingleItemA` (ord=1851 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnWmiSetSingleItemA = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const char* multiByteStr, std::uint32_t flags, std::uint32_t flags2, std::int32_t value, void* src);
[[nodiscard]] inline std::expected<TFnWmiSetSingleItemA, LoadError> ResolveWmiSetSingleItemA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiSetSingleItemA>(s_cache, ModuleName, "WmiSetSingleItemA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiSetSingleItemA(std::uintptr_t contextValue, const char* multiByteStr, std::uint32_t flags, std::uint32_t flags2, std::int32_t value, void* src) noexcept
{
    const auto fn = ResolveWmiSetSingleItemA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, multiByteStr, flags, flags2, value, src);
}
/// @brief Dynamic wrapper for `WmiSetSingleItemW` (ord=1852 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnWmiSetSingleItemW = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint16_t* outputWords, std::uint32_t flags, std::uint32_t flags2, std::size_t outputBufferLength, void* src);
[[nodiscard]] inline std::expected<TFnWmiSetSingleItemW, LoadError> ResolveWmiSetSingleItemW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWmiSetSingleItemW>(s_cache, ModuleName, "WmiSetSingleItemW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWmiSetSingleItemW(std::uintptr_t contextValue, std::uint16_t* outputWords, std::uint32_t flags, std::uint32_t flags2, std::size_t outputBufferLength, void* src) noexcept
{
    const auto fn = ResolveWmiSetSingleItemW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outputWords, flags, flags2, outputBufferLength, src);
}
/// @brief Dynamic wrapper for `WriteEncryptedFileRaw` (ord=1853 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnWriteEncryptedFileRaw = std::uint32_t(CBNT_WINAPI*)(void* pfImportCallback, void* pvCallbackContext, void* pvContext);
[[nodiscard]] inline std::expected<TFnWriteEncryptedFileRaw, LoadError> ResolveWriteEncryptedFileRaw() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWriteEncryptedFileRaw>(s_cache, ModuleName, "WriteEncryptedFileRaw");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWriteEncryptedFileRaw(void* pfImportCallback, void* pvCallbackContext, void* pvContext) noexcept
{
    const auto fn = ResolveWriteEncryptedFileRaw();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfImportCallback, pvCallbackContext, pvContext);
}
} // namespace CbNt::Layers::AdvApi32
// clang-format on
