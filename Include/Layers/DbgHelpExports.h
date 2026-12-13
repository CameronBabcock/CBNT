#pragma once
// clang-format off

/// @file DbgHelpExports.h
/// @brief Complete Build 10.0.26340.10032 C++23 export catalog & oracle-verified dynamic resolvers for dbghelp.dll.
/// @note Windows Image / Symbol / Minidump debugging helper API.
///       Total exports: 268 | Typed wrappers: 268/268 (100.0%: 268 semantic + 0 guarded oracle slot-count) | SysWOW64 oracle-verified: 266 | Data: 0 | Untyped: 0 | Forwarded: 2 | Undocumented: 268 | Added in 26340: 0.

#include "LayerCommon.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

namespace CbNt::Layers::DbgHelp
{
inline constexpr const wchar_t* ModuleName = L"dbghelp.dll";
inline constexpr std::string_view ModuleId = "dbghelp";
inline constexpr std::size_t kExportCount = 268U;
inline constexpr std::size_t kTypedWrapperCount = 268U;
inline constexpr std::size_t kSemanticTypedCount = 268U;
inline constexpr std::size_t kOracleSlotCount = 0U;
inline constexpr std::size_t kOracleVerifiedCount = 266U;
inline constexpr std::size_t kDataExportCount = 0U;
inline constexpr std::size_t kRetiredForwarderCount = 0U;
inline constexpr std::size_t kUntypedExportCount = 0U;
inline constexpr std::size_t kForwardedCount = 2U;
inline constexpr std::size_t kUndocumentedCount = 268U;
inline constexpr std::size_t kAddedIn26340Count = 0U;

inline constexpr std::array<ExportDescriptor, 268U> kExports{{
    ExportDescriptor{ "", 1101U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::ManualOracleVerified, 40, false },
    ExportDescriptor{ "", 1102U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::ManualOracleVerified, 40, false },
    ExportDescriptor{ "", 1103U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::PdbCppOracleVerified, 24, false },
    ExportDescriptor{ "", 1104U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::PdbCppOracleVerified, 28, false },
    ExportDescriptor{ "", 1105U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbCppOracleVerified, 12, false },
    ExportDescriptor{ "", 1106U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbCppOracleVerified, 12, false },
    ExportDescriptor{ "", 1107U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::PdbCppOracleVerified, 24, false },
    ExportDescriptor{ "", 1108U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::PdbCppOracleVerified, 28, false },
    ExportDescriptor{ "", 1109U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbCppOracleVerified, 12, false },
    ExportDescriptor{ "", 1110U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbCppOracleVerified, 12, false },
    ExportDescriptor{ "", 1115U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::PdbCppOracleVerified, 36, false },
    ExportDescriptor{ "", 1116U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::PdbCppOracleVerified, 36, false },
    ExportDescriptor{ "", 1117U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "", 1118U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "", 1119U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "", 1120U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "DbgHelpCreateUserDump", 1131U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DbgHelpCreateUserDumpW", 1132U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "EnumDirTree", 1133U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "EnumDirTreeW", 1134U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "EnumerateLoadedModules", 1135U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "EnumerateLoadedModules64", 1136U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "EnumerateLoadedModulesEx", 1137U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "EnumerateLoadedModulesExW", 1138U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "EnumerateLoadedModulesW64", 1139U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ExtensionApiVersion", 1140U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "FindDebugInfoFile", 1141U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "FindDebugInfoFileEx", 1142U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "FindDebugInfoFileExW", 1143U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "FindExecutableImage", 1144U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "FindExecutableImageEx", 1145U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "FindExecutableImageExW", 1146U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "FindFileInPath", 1147U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "FindFileInSearchPath", 1148U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "GetSymLoadError", 1149U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "GetTimestampForLoadedLibrary", 1150U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ImageDirectoryEntryToData", 1151U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "ImageDirectoryEntryToDataEx", 1152U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "ImageNtHeader", 1153U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ImageRvaToSection", 1154U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ImageRvaToVa", 1155U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "ImagehlpApiVersion", 1156U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "ImagehlpApiVersionEx", 1157U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "MakeSureDirectoryPathExists", 1158U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "MiniDumpReadDumpStream", 1159U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "dbgcore.MiniDumpReadDumpStream", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "MiniDumpWriteDump", 1160U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 7, true, "dbgcore.MiniDumpWriteDump", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "RangeMapAddPeImageSections", 1161U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "RangeMapCreate", 1162U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "RangeMapFree", 1163U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "RangeMapRead", 1164U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "RangeMapRemove", 1165U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RangeMapWrite", 1166U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "RemoveInvalidModuleList", 1167U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ReportSymbolLoadSummary", 1168U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SearchTreeForFile", 1169U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SearchTreeForFileW", 1170U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SetCheckUserInterruptShared", 1171U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SetSymLoadError", 1172U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "StackWalk", 1173U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "StackWalk2", 1174U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "General", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "StackWalk64", 1175U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "StackWalkEx", 1176U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "General", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "SymAddSourceStream", 1177U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymAddSourceStreamA", 1178U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymAddSourceStreamW", 1179U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymAddSymbol", 1180U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "SymAddSymbolW", 1181U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "SymAddrIncludeInlineTrace", 1182U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymAllocDiaString", 1111U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbCppOracleVerified, 4, false },
    ExportDescriptor{ "SymCleanup", 1183U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SymCompareInlineTrace", 1184U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "SymDeleteSymbol", 1185U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SymDeleteSymbolW", 1186U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SymEnumLines", 1187U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SymEnumLinesW", 1188U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SymEnumProcesses", 1189U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymEnumSourceFileTokens", 1190U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymEnumSourceFiles", 1191U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymEnumSourceFilesW", 1192U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymEnumSourceLines", 1193U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "SymEnumSourceLinesW", 1194U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "SymEnumSym", 1195U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymEnumSymbols", 1196U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymEnumSymbolsEx", 1197U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SymEnumSymbolsExW", 1198U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SymEnumSymbolsForAddr", 1199U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymEnumSymbolsForAddrW", 1200U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymEnumSymbolsW", 1201U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymEnumTypes", 1202U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymEnumTypesByName", 1203U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymEnumTypesByNameW", 1204U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymEnumTypesW", 1205U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymEnumerateModules", 1206U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymEnumerateModules64", 1207U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymEnumerateModulesW64", 1208U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymEnumerateSymbols", 1209U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymEnumerateSymbols64", 1210U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymEnumerateSymbolsW", 1211U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymEnumerateSymbolsW64", 1212U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymFindDebugInfoFile", 1213U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymFindDebugInfoFileW", 1214U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymFindExecutableImage", 1215U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymFindExecutableImageW", 1216U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymFindFileInPath", 1217U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "General", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "SymFindFileInPathW", 1218U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "General", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "SymFreeDiaString", 1112U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbCppOracleVerified, 4, false },
    ExportDescriptor{ "SymFromAddr", 1219U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymFromAddrW", 1220U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymFromIndex", 1221U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymFromIndexW", 1222U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymFromInlineContext", 1223U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymFromInlineContextW", 1224U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymFromName", 1225U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymFromNameW", 1226U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymFromToken", 1227U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymFromTokenW", 1228U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymFunctionTableAccess", 1229U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymFunctionTableAccess64", 1230U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymFunctionTableAccess64AccessRoutines", 1231U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymGetDiaSession", 1113U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "SymGetDiaSource", 1114U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "SymGetExtendedOption", 1232U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SymGetFileLineOffsets64", 1233U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymGetHomeDirectory", 1234U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymGetHomeDirectoryW", 1235U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymGetLineFromAddr", 1236U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymGetLineFromAddr64", 1237U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymGetLineFromAddrEx", 1121U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "SymGetLineFromAddrW64", 1238U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymGetLineFromInlineContext", 1239U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "SymGetLineFromInlineContextW", 1240U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "SymGetLineFromName", 1241U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymGetLineFromName64", 1242U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymGetLineFromNameEx", 1122U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "SymGetLineFromNameW64", 1243U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymGetLineNext", 1244U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymGetLineNext64", 1245U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymGetLineNextEx", 1123U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "SymGetLineNextW64", 1246U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymGetLinePrev", 1247U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymGetLinePrev64", 1248U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymGetLinePrevEx", 1124U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "SymGetLinePrevW64", 1249U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymGetModuleBase", 1250U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymGetModuleBase64", 1251U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymGetModuleInfo", 1252U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymGetModuleInfo64", 1253U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymGetModuleInfoW", 1254U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymGetModuleInfoW64", 1255U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymGetOmapBlockBase", 1125U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "SymGetOmaps", 1256U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SymGetOptions", 1257U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "SymGetParentWindow", 1258U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SymGetScope", 1259U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymGetScopeW", 1260U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymGetSearchPath", 1261U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymGetSearchPathW", 1262U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymGetSourceFile", 1263U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SymGetSourceFileChecksum", 1264U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "SymGetSourceFileChecksumW", 1265U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "SymGetSourceFileFromToken", 1266U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymGetSourceFileFromTokenByTokenName", 1267U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymGetSourceFileFromTokenByTokenNameW", 1268U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymGetSourceFileFromTokenW", 1269U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymGetSourceFileToken", 1270U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymGetSourceFileTokenByTokenName", 1271U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "SymGetSourceFileTokenByTokenNameW", 1272U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "SymGetSourceFileTokenW", 1273U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymGetSourceFileW", 1274U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SymGetSourceVarFromToken", 1275U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymGetSourceVarFromTokenW", 1276U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymGetSymFromAddr", 1277U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymGetSymFromAddr64", 1278U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymGetSymFromName", 1279U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymGetSymFromName64", 1280U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymGetSymNext", 1281U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymGetSymNext64", 1282U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymGetSymPrev", 1283U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymGetSymPrev64", 1284U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymGetSymbolFile", 1285U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "SymGetSymbolFileW", 1286U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "SymGetTypeFromName", 1287U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymGetTypeFromNameW", 1288U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymGetTypeInfo", 1289U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymGetTypeInfoEx", 1290U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymGetUnwindInfo", 1291U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SymInitialize", 1292U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymInitializeW", 1293U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymLoadModule", 1294U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymLoadModule64", 1295U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SymLoadModuleEx", 1296U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "SymLoadModuleExW", 1297U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "SymMatchFileName", 1298U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymMatchFileNameW", 1299U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymMatchString", 1300U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymMatchStringA", 1301U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymMatchStringW", 1302U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymNext", 1303U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymNextW", 1304U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymPrev", 1305U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymPrevW", 1306U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymQueryInlineTrace", 1307U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "SymRefreshModuleList", 1308U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SymRegisterCallback", 1309U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymRegisterCallback64", 1310U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymRegisterCallbackW64", 1311U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymRegisterFunctionEntryCallback", 1312U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymRegisterFunctionEntryCallback64", 1313U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymRegisterGetSourcePathPartCallback", 1126U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SymRegisterSourceFileUrlListCallback", 1127U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SymSearch", 1314U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "SymSearchW", 1315U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "SymSetContext", 1316U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymSetDiaSession", 1128U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "SymSetExtendedOption", 1317U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymSetHomeDirectory", 1318U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymSetHomeDirectoryW", 1319U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymSetOptions", 1320U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SymSetParentWindow", 1321U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SymSetScopeFromAddr", 1322U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymSetScopeFromIndex", 1323U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymSetScopeFromInlineContext", 1324U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymSetSearchPath", 1325U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymSetSearchPathW", 1326U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymSetServiceManager", 1129U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbCppOracleVerified, 8, false },
    ExportDescriptor{ "SymSrvDeltaName", 1327U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymSrvDeltaNameW", 1328U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymSrvGetFileIndexInfo", 1329U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymSrvGetFileIndexInfoW", 1330U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymSrvGetFileIndexString", 1331U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymSrvGetFileIndexStringW", 1332U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SymSrvGetFileIndexes", 1333U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymSrvGetFileIndexesW", 1334U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymSrvGetSupplement", 1335U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymSrvGetSupplementW", 1336U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymSrvIsStore", 1337U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymSrvIsStoreW", 1338U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymSrvStoreFile", 1339U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymSrvStoreFileW", 1340U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SymSrvStoreSupplement", 1341U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymSrvStoreSupplementW", 1342U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SymUnDName", 1343U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymUnDName64", 1344U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SymUnloadModule", 1345U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SymUnloadModule64", 1346U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "UnDecorateSymbolName", 1347U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "UnDecorateSymbolNameW", 1348U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "WinDbgExtensionDllInit", 1349U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "_EFN_DumpImage", 1130U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbCppOracleVerified, 12, false },
    ExportDescriptor{ "block", 1350U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "chksym", 1351U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "dbghelp", 1352U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "dh", 1353U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "fptr", 1354U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "homedir", 1355U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "inlinedbg", 1356U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "itoldyouso", 1357U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "lmi", 1358U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "lminfo", 1359U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "lmsourcesinfo", 1360U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "omap", 1361U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "optdbgdump", 1362U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "optdbgdumpaddr", 1363U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "srcfiles", 1364U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "stack_force_ebp", 1365U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "stackdbg", 1366U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "sym", 1367U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "vc7fpo", 1368U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
}};

/// @brief RSDS dbghelp.pdb S_PUB32 SymEnumSourceLinesEx (40B stdcall with 8B baseOfDll). (ord=1101 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=40B)
using TFnOrdinal_1101 = std::int32_t(CBNT_WINAPI*)(HANDLE process, std::uint64_t baseOfDll, const char* objName, const char* fileName, std::uint32_t lineNumber, void* remappingPrefs, std::uint32_t flags, void* callback, void* userContext);
[[nodiscard]] inline std::expected<TFnOrdinal_1101, LoadError> ResolveOrdinal_1101() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1101>(s_cache, ModuleName, 1101U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1101(HANDLE process, std::uint64_t baseOfDll, const char* objName, const char* fileName, std::uint32_t lineNumber, void* remappingPrefs, std::uint32_t flags, void* callback, void* userContext) noexcept
{
    const auto fn = ResolveOrdinal_1101();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process, baseOfDll, objName, fileName, lineNumber, remappingPrefs, flags, callback, userContext);
}
/// @brief RSDS dbghelp.pdb S_PUB32 SymEnumSourceLinesExW (40B stdcall with 8B baseOfDll). (ord=1102 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=40B)
using TFnOrdinal_1102 = std::int32_t(CBNT_WINAPI*)(HANDLE process, std::uint64_t baseOfDll, const wchar_t* objName, const wchar_t* fileName, std::uint32_t lineNumber, void* remappingPrefs, std::uint32_t flags, void* callback, void* userContext);
[[nodiscard]] inline std::expected<TFnOrdinal_1102, LoadError> ResolveOrdinal_1102() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1102>(s_cache, ModuleName, 1102U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1102(HANDLE process, std::uint64_t baseOfDll, const wchar_t* objName, const wchar_t* fileName, std::uint32_t lineNumber, void* remappingPrefs, std::uint32_t flags, void* callback, void* userContext) noexcept
{
    const auto fn = ResolveOrdinal_1102();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process, baseOfDll, objName, fileName, lineNumber, remappingPrefs, flags, callback, userContext);
}
/// @brief Dynamic wrapper for `Ordinal #1103` (ord=1103 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=24B).
using TFnOrdinal_1103 = std::int32_t(CBNT_WINAPI*)(void* objectContext, std::uint64_t value64, void* context, std::uint32_t* outValue, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_1103, LoadError> ResolveOrdinal_1103() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1103>(s_cache, ModuleName, 1103U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1103(void* objectContext, std::uint64_t value64, void* context, std::uint32_t* outValue, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_1103();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, value64, context, outValue, context2);
}
/// @brief Dynamic wrapper for `Ordinal #1104` (ord=1104 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=28B).
using TFnOrdinal_1104 = std::int32_t(CBNT_WINAPI*)(void* objectContext, const std::uint16_t* inputWords, const std::uint16_t* inputWords2, std::uint32_t flags, void* context, std::int32_t* outInt, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_1104, LoadError> ResolveOrdinal_1104() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1104>(s_cache, ModuleName, 1104U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1104(void* objectContext, const std::uint16_t* inputWords, const std::uint16_t* inputWords2, std::uint32_t flags, void* context, std::int32_t* outInt, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_1104();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, inputWords, inputWords2, flags, context, outInt, context2);
}
/// @brief Dynamic wrapper for `Ordinal #1105` (ord=1105 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=12B).
using TFnOrdinal_1105 = std::int32_t(CBNT_WINAPI*)(void* objectContext, void* context, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_1105, LoadError> ResolveOrdinal_1105() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1105>(s_cache, ModuleName, 1105U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1105(void* objectContext, void* context, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_1105();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, context, context2);
}
/// @brief Dynamic wrapper for `Ordinal #1106` (ord=1106 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=12B).
using TFnOrdinal_1106 = std::int32_t(CBNT_WINAPI*)(void* objectContext, void* context, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_1106, LoadError> ResolveOrdinal_1106() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1106>(s_cache, ModuleName, 1106U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1106(void* objectContext, void* context, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_1106();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, context, context2);
}
/// @brief Dynamic wrapper for `Ordinal #1107` (ord=1107 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=24B).
using TFnOrdinal_1107 = std::int32_t(CBNT_WINAPI*)(void* objectContext, std::uint64_t value64, void* context, std::uint32_t* outValue, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_1107, LoadError> ResolveOrdinal_1107() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1107>(s_cache, ModuleName, 1107U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1107(void* objectContext, std::uint64_t value64, void* context, std::uint32_t* outValue, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_1107();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, value64, context, outValue, context2);
}
/// @brief Dynamic wrapper for `Ordinal #1108` (ord=1108 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=28B).
using TFnOrdinal_1108 = std::int32_t(CBNT_WINAPI*)(void* objectContext, const char* text, const char* text2, std::uint32_t flags, void* context, std::int32_t* outInt, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_1108, LoadError> ResolveOrdinal_1108() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1108>(s_cache, ModuleName, 1108U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1108(void* objectContext, const char* text, const char* text2, std::uint32_t flags, void* context, std::int32_t* outInt, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_1108();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, text, text2, flags, context, outInt, context2);
}
/// @brief Dynamic wrapper for `Ordinal #1109` (ord=1109 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=12B).
using TFnOrdinal_1109 = std::int32_t(CBNT_WINAPI*)(void* objectContext, void* context, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_1109, LoadError> ResolveOrdinal_1109() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1109>(s_cache, ModuleName, 1109U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1109(void* objectContext, void* context, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_1109();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, context, context2);
}
/// @brief Dynamic wrapper for `Ordinal #1110` (ord=1110 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=12B).
using TFnOrdinal_1110 = std::int32_t(CBNT_WINAPI*)(void* objectContext, void* context, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_1110, LoadError> ResolveOrdinal_1110() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1110>(s_cache, ModuleName, 1110U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1110(void* objectContext, void* context, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_1110();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, context, context2);
}
/// @brief Dynamic wrapper for `Ordinal #1115` (ord=1115 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=36B).
using TFnOrdinal_1115 = std::int32_t(CBNT_WINAPI*)(void* objectContext, std::uint64_t value64, std::uint32_t flags, void* context, std::uint64_t value642, std::uint32_t* outValue, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_1115, LoadError> ResolveOrdinal_1115() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1115>(s_cache, ModuleName, 1115U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1115(void* objectContext, std::uint64_t value64, std::uint32_t flags, void* context, std::uint64_t value642, std::uint32_t* outValue, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_1115();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, value64, flags, context, value642, outValue, context2);
}
/// @brief Dynamic wrapper for `Ordinal #1116` (ord=1116 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=36B).
using TFnOrdinal_1116 = std::int32_t(CBNT_WINAPI*)(void* objectContext, std::uint64_t value64, std::uint32_t flags, void* context, std::uint64_t value642, std::uint32_t* outValue, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_1116, LoadError> ResolveOrdinal_1116() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1116>(s_cache, ModuleName, 1116U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1116(void* objectContext, std::uint64_t value64, std::uint32_t flags, void* context, std::uint64_t value642, std::uint32_t* outValue, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_1116();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, value64, flags, context, value642, outValue, context2);
}
/// @brief RSDS dbghelp.pdb S_PUB32 SymEnumSourceFilesEx (28B stdcall with 8B baseOfDll). (ord=1117 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_1117 = std::int32_t(CBNT_WINAPI*)(HANDLE process, std::uint64_t baseOfDll, const char* mask, void* remappingPrefs, void* callback, void* userContext);
[[nodiscard]] inline std::expected<TFnOrdinal_1117, LoadError> ResolveOrdinal_1117() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1117>(s_cache, ModuleName, 1117U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1117(HANDLE process, std::uint64_t baseOfDll, const char* mask, void* remappingPrefs, void* callback, void* userContext) noexcept
{
    const auto fn = ResolveOrdinal_1117();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process, baseOfDll, mask, remappingPrefs, callback, userContext);
}
/// @brief RSDS dbghelp.pdb S_PUB32 SymEnumSourceFilesExW (28B stdcall with 8B baseOfDll). (ord=1118 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_1118 = std::int32_t(CBNT_WINAPI*)(HANDLE process, std::uint64_t baseOfDll, const wchar_t* mask, void* remappingPrefs, void* callback, void* userContext);
[[nodiscard]] inline std::expected<TFnOrdinal_1118, LoadError> ResolveOrdinal_1118() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1118>(s_cache, ModuleName, 1118U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1118(HANDLE process, std::uint64_t baseOfDll, const wchar_t* mask, void* remappingPrefs, void* callback, void* userContext) noexcept
{
    const auto fn = ResolveOrdinal_1118();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process, baseOfDll, mask, remappingPrefs, callback, userContext);
}
/// @brief RSDS dbghelp.pdb S_PUB32 SymFindNextMatchingInlineFrame (20B stdcall with 8B address). (ord=1119 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_1119 = std::uint32_t(CBNT_WINAPI*)(HANDLE process, std::uint64_t address, std::uint32_t inlineContext, std::int32_t* outHasMore);
[[nodiscard]] inline std::expected<TFnOrdinal_1119, LoadError> ResolveOrdinal_1119() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1119>(s_cache, ModuleName, 1119U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_1119(HANDLE process, std::uint64_t address, std::uint32_t inlineContext, std::int32_t* outHasMore) noexcept
{
    const auto fn = ResolveOrdinal_1119();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process, address, inlineContext, outHasMore);
}
/// @brief RSDS dbghelp.pdb S_PUB32 SymEnumSymbolsForXfgHashW (28B stdcall with two 8B uint64_t args). (ord=1120 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_1120 = std::int32_t(CBNT_WINAPI*)(HANDLE process, std::uint64_t baseOfDll, std::uint64_t xfgHash, void* callback, void* userContext);
[[nodiscard]] inline std::expected<TFnOrdinal_1120, LoadError> ResolveOrdinal_1120() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1120>(s_cache, ModuleName, 1120U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_1120(HANDLE process, std::uint64_t baseOfDll, std::uint64_t xfgHash, void* callback, void* userContext) noexcept
{
    const auto fn = ResolveOrdinal_1120();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process, baseOfDll, xfgHash, callback, userContext);
}
/// @brief Dynamic wrapper for `DbgHelpCreateUserDump` (ord=1131 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnDbgHelpCreateUserDump = std::int32_t(CBNT_WINAPI*)(const char* fileName, void* callback, void* userData);
[[nodiscard]] inline std::expected<TFnDbgHelpCreateUserDump, LoadError> ResolveDbgHelpCreateUserDump() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDbgHelpCreateUserDump>(s_cache, ModuleName, "DbgHelpCreateUserDump");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDbgHelpCreateUserDump(const char* fileName, void* callback, void* userData) noexcept
{
    const auto fn = ResolveDbgHelpCreateUserDump();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, callback, userData);
}
/// @brief Dynamic wrapper for `DbgHelpCreateUserDumpW` (ord=1132 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnDbgHelpCreateUserDumpW = std::int32_t(CBNT_WINAPI*)(const wchar_t* fileName, void* callback, void* userData);
[[nodiscard]] inline std::expected<TFnDbgHelpCreateUserDumpW, LoadError> ResolveDbgHelpCreateUserDumpW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDbgHelpCreateUserDumpW>(s_cache, ModuleName, "DbgHelpCreateUserDumpW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDbgHelpCreateUserDumpW(const wchar_t* fileName, void* callback, void* userData) noexcept
{
    const auto fn = ResolveDbgHelpCreateUserDumpW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, callback, userData);
}
/// @brief Dynamic wrapper for `EnumDirTree` (ord=1133 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnEnumDirTree = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const char* rootPath, const char* inputPathName, char* outputPathBuffer, void* cb, void* data);
[[nodiscard]] inline std::expected<TFnEnumDirTree, LoadError> ResolveEnumDirTree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumDirTree>(s_cache, ModuleName, "EnumDirTree");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnumDirTree(HANDLE hProcess, const char* rootPath, const char* inputPathName, char* outputPathBuffer, void* cb, void* data) noexcept
{
    const auto fn = ResolveEnumDirTree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, rootPath, inputPathName, outputPathBuffer, cb, data);
}
/// @brief Dynamic wrapper for `EnumDirTreeW` (ord=1134 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnEnumDirTreeW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* rootPath, const wchar_t* inputPathName, wchar_t* outputPathBuffer, void* cb, void* data);
[[nodiscard]] inline std::expected<TFnEnumDirTreeW, LoadError> ResolveEnumDirTreeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumDirTreeW>(s_cache, ModuleName, "EnumDirTreeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnumDirTreeW(HANDLE hProcess, const wchar_t* rootPath, const wchar_t* inputPathName, wchar_t* outputPathBuffer, void* cb, void* data) noexcept
{
    const auto fn = ResolveEnumDirTreeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, rootPath, inputPathName, outputPathBuffer, cb, data);
}
/// @brief Dynamic wrapper for `EnumerateLoadedModules` (ord=1135 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnEnumerateLoadedModules = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* enumLoadedModulesCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnEnumerateLoadedModules, LoadError> ResolveEnumerateLoadedModules() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumerateLoadedModules>(s_cache, ModuleName, "EnumerateLoadedModules");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnumerateLoadedModules(HANDLE hProcess, void* enumLoadedModulesCallback, void* userContext) noexcept
{
    const auto fn = ResolveEnumerateLoadedModules();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, enumLoadedModulesCallback, userContext);
}
/// @brief Dynamic wrapper for `EnumerateLoadedModules64` (ord=1136 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnEnumerateLoadedModules64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* enumLoadedModulesCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnEnumerateLoadedModules64, LoadError> ResolveEnumerateLoadedModules64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumerateLoadedModules64>(s_cache, ModuleName, "EnumerateLoadedModules64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnumerateLoadedModules64(HANDLE hProcess, void* enumLoadedModulesCallback, void* userContext) noexcept
{
    const auto fn = ResolveEnumerateLoadedModules64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, enumLoadedModulesCallback, userContext);
}
/// @brief Dynamic wrapper for `EnumerateLoadedModulesEx` (ord=1137 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnEnumerateLoadedModulesEx = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* enumLoadedModulesCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnEnumerateLoadedModulesEx, LoadError> ResolveEnumerateLoadedModulesEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumerateLoadedModulesEx>(s_cache, ModuleName, "EnumerateLoadedModulesEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnumerateLoadedModulesEx(HANDLE hProcess, void* enumLoadedModulesCallback, void* userContext) noexcept
{
    const auto fn = ResolveEnumerateLoadedModulesEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, enumLoadedModulesCallback, userContext);
}
/// @brief Dynamic wrapper for `EnumerateLoadedModulesExW` (ord=1138 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnEnumerateLoadedModulesExW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* enumLoadedModulesCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnEnumerateLoadedModulesExW, LoadError> ResolveEnumerateLoadedModulesExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumerateLoadedModulesExW>(s_cache, ModuleName, "EnumerateLoadedModulesExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnumerateLoadedModulesExW(HANDLE hProcess, void* enumLoadedModulesCallback, void* userContext) noexcept
{
    const auto fn = ResolveEnumerateLoadedModulesExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, enumLoadedModulesCallback, userContext);
}
/// @brief Dynamic wrapper for `EnumerateLoadedModulesW64` (ord=1139 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnEnumerateLoadedModulesW64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* enumLoadedModulesCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnEnumerateLoadedModulesW64, LoadError> ResolveEnumerateLoadedModulesW64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnumerateLoadedModulesW64>(s_cache, ModuleName, "EnumerateLoadedModulesW64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnumerateLoadedModulesW64(HANDLE hProcess, void* enumLoadedModulesCallback, void* userContext) noexcept
{
    const auto fn = ResolveEnumerateLoadedModulesW64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, enumLoadedModulesCallback, userContext);
}
/// @brief Dynamic wrapper for `ExtensionApiVersion` (ord=1140 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnExtensionApiVersion = void*(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnExtensionApiVersion, LoadError> ResolveExtensionApiVersion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnExtensionApiVersion>(s_cache, ModuleName, "ExtensionApiVersion");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeExtensionApiVersion() noexcept
{
    const auto fn = ResolveExtensionApiVersion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `FindDebugInfoFile` (ord=1141 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnFindDebugInfoFile = HANDLE(CBNT_WINAPI*)(const char* fileName, const char* symbolPath, char* debugFilePath);
[[nodiscard]] inline std::expected<TFnFindDebugInfoFile, LoadError> ResolveFindDebugInfoFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFindDebugInfoFile>(s_cache, ModuleName, "FindDebugInfoFile");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeFindDebugInfoFile(const char* fileName, const char* symbolPath, char* debugFilePath) noexcept
{
    const auto fn = ResolveFindDebugInfoFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, symbolPath, debugFilePath);
}
/// @brief Dynamic wrapper for `FindDebugInfoFileEx` (ord=1142 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnFindDebugInfoFileEx = HANDLE(CBNT_WINAPI*)(const char* fileName, const char* symbolPath, char* debugFilePath, void* callback, void* callerData);
[[nodiscard]] inline std::expected<TFnFindDebugInfoFileEx, LoadError> ResolveFindDebugInfoFileEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFindDebugInfoFileEx>(s_cache, ModuleName, "FindDebugInfoFileEx");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeFindDebugInfoFileEx(const char* fileName, const char* symbolPath, char* debugFilePath, void* callback, void* callerData) noexcept
{
    const auto fn = ResolveFindDebugInfoFileEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, symbolPath, debugFilePath, callback, callerData);
}
/// @brief Dynamic wrapper for `FindDebugInfoFileExW` (ord=1143 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnFindDebugInfoFileExW = HANDLE(CBNT_WINAPI*)(const wchar_t* fileName, const wchar_t* symbolPath, wchar_t* debugFilePath, void* callback, void* callerData);
[[nodiscard]] inline std::expected<TFnFindDebugInfoFileExW, LoadError> ResolveFindDebugInfoFileExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFindDebugInfoFileExW>(s_cache, ModuleName, "FindDebugInfoFileExW");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeFindDebugInfoFileExW(const wchar_t* fileName, const wchar_t* symbolPath, wchar_t* debugFilePath, void* callback, void* callerData) noexcept
{
    const auto fn = ResolveFindDebugInfoFileExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, symbolPath, debugFilePath, callback, callerData);
}
/// @brief Dynamic wrapper for `FindExecutableImage` (ord=1144 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnFindExecutableImage = HANDLE(CBNT_WINAPI*)(const char* fileName, const char* symbolPath, char* imageFilePath);
[[nodiscard]] inline std::expected<TFnFindExecutableImage, LoadError> ResolveFindExecutableImage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFindExecutableImage>(s_cache, ModuleName, "FindExecutableImage");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeFindExecutableImage(const char* fileName, const char* symbolPath, char* imageFilePath) noexcept
{
    const auto fn = ResolveFindExecutableImage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, symbolPath, imageFilePath);
}
/// @brief Dynamic wrapper for `FindExecutableImageEx` (ord=1145 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnFindExecutableImageEx = HANDLE(CBNT_WINAPI*)(const char* fileName, const char* symbolPath, char* imageFilePath, void* callback, void* callerData);
[[nodiscard]] inline std::expected<TFnFindExecutableImageEx, LoadError> ResolveFindExecutableImageEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFindExecutableImageEx>(s_cache, ModuleName, "FindExecutableImageEx");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeFindExecutableImageEx(const char* fileName, const char* symbolPath, char* imageFilePath, void* callback, void* callerData) noexcept
{
    const auto fn = ResolveFindExecutableImageEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, symbolPath, imageFilePath, callback, callerData);
}
/// @brief Dynamic wrapper for `FindExecutableImageExW` (ord=1146 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnFindExecutableImageExW = HANDLE(CBNT_WINAPI*)(const wchar_t* fileName, const wchar_t* symbolPath, wchar_t* imageFilePath, void* callback, void* callerData);
[[nodiscard]] inline std::expected<TFnFindExecutableImageExW, LoadError> ResolveFindExecutableImageExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFindExecutableImageExW>(s_cache, ModuleName, "FindExecutableImageExW");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeFindExecutableImageExW(const wchar_t* fileName, const wchar_t* symbolPath, wchar_t* imageFilePath, void* callback, void* callerData) noexcept
{
    const auto fn = ResolveFindExecutableImageExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, symbolPath, imageFilePath, callback, callerData);
}
/// @brief Dynamic wrapper for `FindFileInPath` (ord=1147 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnFindFileInPath = std::int32_t(CBNT_WINAPI*)(HANDLE hprocess, const char* searchPath, const char* fileName, void* id, std::uint32_t two, std::uint32_t three, std::uint32_t flags, char* filePath);
[[nodiscard]] inline std::expected<TFnFindFileInPath, LoadError> ResolveFindFileInPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFindFileInPath>(s_cache, ModuleName, "FindFileInPath");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeFindFileInPath(HANDLE hprocess, const char* searchPath, const char* fileName, void* id, std::uint32_t two, std::uint32_t three, std::uint32_t flags, char* filePath) noexcept
{
    const auto fn = ResolveFindFileInPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hprocess, searchPath, fileName, id, two, three, flags, filePath);
}
/// @brief Dynamic wrapper for `FindFileInSearchPath` (ord=1148 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnFindFileInSearchPath = std::int32_t(CBNT_WINAPI*)(HANDLE hprocess, const char* searchPath, const char* fileName, std::uint32_t one, std::uint32_t two, std::uint32_t three, char* filePath);
[[nodiscard]] inline std::expected<TFnFindFileInSearchPath, LoadError> ResolveFindFileInSearchPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFindFileInSearchPath>(s_cache, ModuleName, "FindFileInSearchPath");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeFindFileInSearchPath(HANDLE hprocess, const char* searchPath, const char* fileName, std::uint32_t one, std::uint32_t two, std::uint32_t three, char* filePath) noexcept
{
    const auto fn = ResolveFindFileInSearchPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hprocess, searchPath, fileName, one, two, three, filePath);
}
/// @brief Dynamic wrapper for `GetSymLoadError` (ord=1149 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnGetSymLoadError = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnGetSymLoadError, LoadError> ResolveGetSymLoadError() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSymLoadError>(s_cache, ModuleName, "GetSymLoadError");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetSymLoadError() noexcept
{
    const auto fn = ResolveGetSymLoadError();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `GetTimestampForLoadedLibrary` (ord=1150 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetTimestampForLoadedLibrary = std::uint32_t(CBNT_WINAPI*)(HMODULE module);
[[nodiscard]] inline std::expected<TFnGetTimestampForLoadedLibrary, LoadError> ResolveGetTimestampForLoadedLibrary() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetTimestampForLoadedLibrary>(s_cache, ModuleName, "GetTimestampForLoadedLibrary");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeGetTimestampForLoadedLibrary(HMODULE module) noexcept
{
    const auto fn = ResolveGetTimestampForLoadedLibrary();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(module);
}
/// @brief Dynamic wrapper for `ImageDirectoryEntryToData` (ord=1151 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnImageDirectoryEntryToData = void*(CBNT_WINAPI*)(void* base, std::uint8_t mappedAsImage, std::uint16_t directoryEntry, std::uint32_t* size);
[[nodiscard]] inline std::expected<TFnImageDirectoryEntryToData, LoadError> ResolveImageDirectoryEntryToData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnImageDirectoryEntryToData>(s_cache, ModuleName, "ImageDirectoryEntryToData");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeImageDirectoryEntryToData(void* base, std::uint8_t mappedAsImage, std::uint16_t directoryEntry, std::uint32_t* size) noexcept
{
    const auto fn = ResolveImageDirectoryEntryToData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(base, mappedAsImage, directoryEntry, size);
}
/// @brief Dynamic wrapper for `ImageDirectoryEntryToDataEx` (ord=1152 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnImageDirectoryEntryToDataEx = void*(CBNT_WINAPI*)(void* base, std::uint8_t mappedAsImage, std::uint16_t directoryEntry, std::uint32_t* size, IMAGE_SECTION_HEADER** foundHeader);
[[nodiscard]] inline std::expected<TFnImageDirectoryEntryToDataEx, LoadError> ResolveImageDirectoryEntryToDataEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnImageDirectoryEntryToDataEx>(s_cache, ModuleName, "ImageDirectoryEntryToDataEx");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeImageDirectoryEntryToDataEx(void* base, std::uint8_t mappedAsImage, std::uint16_t directoryEntry, std::uint32_t* size, IMAGE_SECTION_HEADER** foundHeader) noexcept
{
    const auto fn = ResolveImageDirectoryEntryToDataEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(base, mappedAsImage, directoryEntry, size, foundHeader);
}
/// @brief Dynamic wrapper for `ImageNtHeader` (ord=1153 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnImageNtHeader = IMAGE_NT_HEADERS*(CBNT_WINAPI*)(void* base);
[[nodiscard]] inline std::expected<TFnImageNtHeader, LoadError> ResolveImageNtHeader() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnImageNtHeader>(s_cache, ModuleName, "ImageNtHeader");
}
[[nodiscard]] inline std::expected<IMAGE_NT_HEADERS*, LoadError> InvokeImageNtHeader(void* base) noexcept
{
    const auto fn = ResolveImageNtHeader();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(base);
}
/// @brief Dynamic wrapper for `ImageRvaToSection` (ord=1154 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnImageRvaToSection = void*(CBNT_WINAPI*)(IMAGE_NT_HEADERS* ntHeaders, void* base, std::uint32_t rva);
[[nodiscard]] inline std::expected<TFnImageRvaToSection, LoadError> ResolveImageRvaToSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnImageRvaToSection>(s_cache, ModuleName, "ImageRvaToSection");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeImageRvaToSection(IMAGE_NT_HEADERS* ntHeaders, void* base, std::uint32_t rva) noexcept
{
    const auto fn = ResolveImageRvaToSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ntHeaders, base, rva);
}
/// @brief Dynamic wrapper for `ImageRvaToVa` (ord=1155 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnImageRvaToVa = void*(CBNT_WINAPI*)(IMAGE_NT_HEADERS* ntHeaders, void* base, std::uint32_t rva, IMAGE_SECTION_HEADER** lastRvaSection);
[[nodiscard]] inline std::expected<TFnImageRvaToVa, LoadError> ResolveImageRvaToVa() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnImageRvaToVa>(s_cache, ModuleName, "ImageRvaToVa");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeImageRvaToVa(IMAGE_NT_HEADERS* ntHeaders, void* base, std::uint32_t rva, IMAGE_SECTION_HEADER** lastRvaSection) noexcept
{
    const auto fn = ResolveImageRvaToVa();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ntHeaders, base, rva, lastRvaSection);
}
/// @brief Dynamic wrapper for `ImagehlpApiVersion` (ord=1156 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnImagehlpApiVersion = void*(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnImagehlpApiVersion, LoadError> ResolveImagehlpApiVersion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnImagehlpApiVersion>(s_cache, ModuleName, "ImagehlpApiVersion");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeImagehlpApiVersion() noexcept
{
    const auto fn = ResolveImagehlpApiVersion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `ImagehlpApiVersionEx` (ord=1157 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnImagehlpApiVersionEx = void*(CBNT_WINAPI*)(void* appVersion);
[[nodiscard]] inline std::expected<TFnImagehlpApiVersionEx, LoadError> ResolveImagehlpApiVersionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnImagehlpApiVersionEx>(s_cache, ModuleName, "ImagehlpApiVersionEx");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeImagehlpApiVersionEx(void* appVersion) noexcept
{
    const auto fn = ResolveImagehlpApiVersionEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(appVersion);
}
/// @brief Dynamic wrapper for `MakeSureDirectoryPathExists` (ord=1158 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnMakeSureDirectoryPathExists = std::int32_t(CBNT_WINAPI*)(const char* dirPath);
[[nodiscard]] inline std::expected<TFnMakeSureDirectoryPathExists, LoadError> ResolveMakeSureDirectoryPathExists() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMakeSureDirectoryPathExists>(s_cache, ModuleName, "MakeSureDirectoryPathExists");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMakeSureDirectoryPathExists(const char* dirPath) noexcept
{
    const auto fn = ResolveMakeSureDirectoryPathExists();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dirPath);
}
/// @brief Dynamic wrapper for `MiniDumpReadDumpStream` (ord=1159 | minBuild=26100 | abi=sdk_header_no_wow | fwd=dbgcore.MiniDumpReadDumpStream).
using TFnMiniDumpReadDumpStream = std::int32_t(CBNT_WINAPI*)(void* baseOfDump, std::uint32_t streamNumber, void* dir, void** streamPointer, std::uint32_t* streamSize);
[[nodiscard]] inline std::expected<TFnMiniDumpReadDumpStream, LoadError> ResolveMiniDumpReadDumpStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMiniDumpReadDumpStream>(s_cache, ModuleName, "MiniDumpReadDumpStream");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMiniDumpReadDumpStream(void* baseOfDump, std::uint32_t streamNumber, void* dir, void** streamPointer, std::uint32_t* streamSize) noexcept
{
    const auto fn = ResolveMiniDumpReadDumpStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseOfDump, streamNumber, dir, streamPointer, streamSize);
}
/// @brief Dynamic wrapper for `MiniDumpWriteDump` (ord=1160 | minBuild=26100 | abi=sdk_header_no_wow | fwd=dbgcore.MiniDumpWriteDump).
using TFnMiniDumpWriteDump = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint32_t processId, HANDLE hFile, std::uint32_t dumpType, void* exceptionParam, void* userStreamParam, void* callbackParam);
[[nodiscard]] inline std::expected<TFnMiniDumpWriteDump, LoadError> ResolveMiniDumpWriteDump() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMiniDumpWriteDump>(s_cache, ModuleName, "MiniDumpWriteDump");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeMiniDumpWriteDump(HANDLE hProcess, std::uint32_t processId, HANDLE hFile, std::uint32_t dumpType, void* exceptionParam, void* userStreamParam, void* callbackParam) noexcept
{
    const auto fn = ResolveMiniDumpWriteDump();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, processId, hFile, dumpType, exceptionParam, userStreamParam, callbackParam);
}
/// @brief Dynamic wrapper for `RangeMapAddPeImageSections` (ord=1161 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnRangeMapAddPeImageSections = std::int32_t(CBNT_WINAPI*)(void* rmapHandle, const wchar_t* imageName, void* mappedImage, std::uint32_t mappingBytes, std::uint64_t imageBase, std::uint64_t userTag, std::uint32_t mappingFlags);
[[nodiscard]] inline std::expected<TFnRangeMapAddPeImageSections, LoadError> ResolveRangeMapAddPeImageSections() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRangeMapAddPeImageSections>(s_cache, ModuleName, "RangeMapAddPeImageSections");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRangeMapAddPeImageSections(void* rmapHandle, const wchar_t* imageName, void* mappedImage, std::uint32_t mappingBytes, std::uint64_t imageBase, std::uint64_t userTag, std::uint32_t mappingFlags) noexcept
{
    const auto fn = ResolveRangeMapAddPeImageSections();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rmapHandle, imageName, mappedImage, mappingBytes, imageBase, userTag, mappingFlags);
}
/// @brief Dynamic wrapper for `RangeMapCreate` (ord=1162 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnRangeMapCreate = void*(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRangeMapCreate, LoadError> ResolveRangeMapCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRangeMapCreate>(s_cache, ModuleName, "RangeMapCreate");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeRangeMapCreate() noexcept
{
    const auto fn = ResolveRangeMapCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `RangeMapFree` (ord=1163 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRangeMapFree = void(CBNT_WINAPI*)(void* rmapHandle);
[[nodiscard]] inline std::expected<TFnRangeMapFree, LoadError> ResolveRangeMapFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRangeMapFree>(s_cache, ModuleName, "RangeMapFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRangeMapFree(void* rmapHandle) noexcept
{
    const auto fn = ResolveRangeMapFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rmapHandle);
    return {};
}
/// @brief Dynamic wrapper for `RangeMapRead` (ord=1164 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnRangeMapRead = std::int32_t(CBNT_WINAPI*)(void* rmapHandle, std::uint64_t offset, void* buffer, std::uint32_t requestBytes, std::uint32_t flags, std::uint32_t* doneBytes);
[[nodiscard]] inline std::expected<TFnRangeMapRead, LoadError> ResolveRangeMapRead() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRangeMapRead>(s_cache, ModuleName, "RangeMapRead");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRangeMapRead(void* rmapHandle, std::uint64_t offset, void* buffer, std::uint32_t requestBytes, std::uint32_t flags, std::uint32_t* doneBytes) noexcept
{
    const auto fn = ResolveRangeMapRead();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rmapHandle, offset, buffer, requestBytes, flags, doneBytes);
}
/// @brief Dynamic wrapper for `RangeMapRemove` (ord=1165 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRangeMapRemove = std::int32_t(CBNT_WINAPI*)(void* rmapHandle, std::uint64_t userTag);
[[nodiscard]] inline std::expected<TFnRangeMapRemove, LoadError> ResolveRangeMapRemove() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRangeMapRemove>(s_cache, ModuleName, "RangeMapRemove");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRangeMapRemove(void* rmapHandle, std::uint64_t userTag) noexcept
{
    const auto fn = ResolveRangeMapRemove();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rmapHandle, userTag);
}
/// @brief Dynamic wrapper for `RangeMapWrite` (ord=1166 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnRangeMapWrite = std::int32_t(CBNT_WINAPI*)(void* rmapHandle, std::uint64_t offset, void* buffer, std::uint32_t requestBytes, std::uint32_t flags, std::uint32_t* doneBytes);
[[nodiscard]] inline std::expected<TFnRangeMapWrite, LoadError> ResolveRangeMapWrite() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRangeMapWrite>(s_cache, ModuleName, "RangeMapWrite");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRangeMapWrite(void* rmapHandle, std::uint64_t offset, void* buffer, std::uint32_t requestBytes, std::uint32_t flags, std::uint32_t* doneBytes) noexcept
{
    const auto fn = ResolveRangeMapWrite();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rmapHandle, offset, buffer, requestBytes, flags, doneBytes);
}
/// @brief Dynamic wrapper for `RemoveInvalidModuleList` (ord=1167 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnRemoveInvalidModuleList = void(CBNT_WINAPI*)(HANDLE hProcess);
[[nodiscard]] inline std::expected<TFnRemoveInvalidModuleList, LoadError> ResolveRemoveInvalidModuleList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRemoveInvalidModuleList>(s_cache, ModuleName, "RemoveInvalidModuleList");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRemoveInvalidModuleList(HANDLE hProcess) noexcept
{
    const auto fn = ResolveRemoveInvalidModuleList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hProcess);
    return {};
}
/// @brief Dynamic wrapper for `ReportSymbolLoadSummary` (ord=1168 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnReportSymbolLoadSummary = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* pLoadModule, void* pSymbolData);
[[nodiscard]] inline std::expected<TFnReportSymbolLoadSummary, LoadError> ResolveReportSymbolLoadSummary() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReportSymbolLoadSummary>(s_cache, ModuleName, "ReportSymbolLoadSummary");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeReportSymbolLoadSummary(HANDLE hProcess, const wchar_t* pLoadModule, void* pSymbolData) noexcept
{
    const auto fn = ResolveReportSymbolLoadSummary();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, pLoadModule, pSymbolData);
}
/// @brief Dynamic wrapper for `SearchTreeForFile` (ord=1169 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSearchTreeForFile = std::int32_t(CBNT_WINAPI*)(const char* rootPath, const char* inputPathName, char* outputPathBuffer);
[[nodiscard]] inline std::expected<TFnSearchTreeForFile, LoadError> ResolveSearchTreeForFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSearchTreeForFile>(s_cache, ModuleName, "SearchTreeForFile");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSearchTreeForFile(const char* rootPath, const char* inputPathName, char* outputPathBuffer) noexcept
{
    const auto fn = ResolveSearchTreeForFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rootPath, inputPathName, outputPathBuffer);
}
/// @brief Dynamic wrapper for `SearchTreeForFileW` (ord=1170 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSearchTreeForFileW = std::int32_t(CBNT_WINAPI*)(const wchar_t* rootPath, const wchar_t* inputPathName, wchar_t* outputPathBuffer);
[[nodiscard]] inline std::expected<TFnSearchTreeForFileW, LoadError> ResolveSearchTreeForFileW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSearchTreeForFileW>(s_cache, ModuleName, "SearchTreeForFileW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSearchTreeForFileW(const wchar_t* rootPath, const wchar_t* inputPathName, wchar_t* outputPathBuffer) noexcept
{
    const auto fn = ResolveSearchTreeForFileW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rootPath, inputPathName, outputPathBuffer);
}
/// @brief Dynamic wrapper for `SetCheckUserInterruptShared` (ord=1171 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSetCheckUserInterruptShared = void(CBNT_WINAPI*)(void* startAddress);
[[nodiscard]] inline std::expected<TFnSetCheckUserInterruptShared, LoadError> ResolveSetCheckUserInterruptShared() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetCheckUserInterruptShared>(s_cache, ModuleName, "SetCheckUserInterruptShared");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSetCheckUserInterruptShared(void* startAddress) noexcept
{
    const auto fn = ResolveSetCheckUserInterruptShared();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(startAddress);
    return {};
}
/// @brief Dynamic wrapper for `SetSymLoadError` (ord=1172 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSetSymLoadError = void(CBNT_WINAPI*)(std::uint32_t error);
[[nodiscard]] inline std::expected<TFnSetSymLoadError, LoadError> ResolveSetSymLoadError() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetSymLoadError>(s_cache, ModuleName, "SetSymLoadError");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSetSymLoadError(std::uint32_t error) noexcept
{
    const auto fn = ResolveSetSymLoadError();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(error);
    return {};
}
/// @brief Dynamic wrapper for `StackWalk` (ord=1173 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnStackWalk = std::int32_t(CBNT_WINAPI*)(std::uint32_t machineType, HANDLE hProcess, HANDLE hThread, void* stackFrame, void* contextRecord, void* readMemoryRoutine, void* functionTableAccessRoutine, void* getModuleBaseRoutine, void* translateAddress);
[[nodiscard]] inline std::expected<TFnStackWalk, LoadError> ResolveStackWalk() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStackWalk>(s_cache, ModuleName, "StackWalk");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStackWalk(std::uint32_t machineType, HANDLE hProcess, HANDLE hThread, void* stackFrame, void* contextRecord, void* readMemoryRoutine, void* functionTableAccessRoutine, void* getModuleBaseRoutine, void* translateAddress) noexcept
{
    const auto fn = ResolveStackWalk();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineType, hProcess, hThread, stackFrame, contextRecord, readMemoryRoutine, functionTableAccessRoutine, getModuleBaseRoutine, translateAddress);
}
/// @brief Dynamic wrapper for `StackWalk2` (ord=1174 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnStackWalk2 = std::int32_t(CBNT_WINAPI*)(std::uint32_t machineType, HANDLE hProcess, HANDLE hThread, void* stackFrame, void* contextRecord, void* readMemoryRoutine, void* functionTableAccessRoutine, void* getModuleBaseRoutine, void* translateAddress, void* getTargetAttributeValue, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnStackWalk2, LoadError> ResolveStackWalk2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStackWalk2>(s_cache, ModuleName, "StackWalk2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStackWalk2(std::uint32_t machineType, HANDLE hProcess, HANDLE hThread, void* stackFrame, void* contextRecord, void* readMemoryRoutine, void* functionTableAccessRoutine, void* getModuleBaseRoutine, void* translateAddress, void* getTargetAttributeValue, std::uint32_t flags) noexcept
{
    const auto fn = ResolveStackWalk2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineType, hProcess, hThread, stackFrame, contextRecord, readMemoryRoutine, functionTableAccessRoutine, getModuleBaseRoutine, translateAddress, getTargetAttributeValue, flags);
}
/// @brief Dynamic wrapper for `StackWalk64` (ord=1175 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnStackWalk64 = std::int32_t(CBNT_WINAPI*)(std::uint32_t machineType, HANDLE hProcess, HANDLE hThread, void* stackFrame, void* contextRecord, void* readMemoryRoutine, void* functionTableAccessRoutine, void* getModuleBaseRoutine, void* translateAddress);
[[nodiscard]] inline std::expected<TFnStackWalk64, LoadError> ResolveStackWalk64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStackWalk64>(s_cache, ModuleName, "StackWalk64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStackWalk64(std::uint32_t machineType, HANDLE hProcess, HANDLE hThread, void* stackFrame, void* contextRecord, void* readMemoryRoutine, void* functionTableAccessRoutine, void* getModuleBaseRoutine, void* translateAddress) noexcept
{
    const auto fn = ResolveStackWalk64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineType, hProcess, hThread, stackFrame, contextRecord, readMemoryRoutine, functionTableAccessRoutine, getModuleBaseRoutine, translateAddress);
}
/// @brief Dynamic wrapper for `StackWalkEx` (ord=1176 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnStackWalkEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t machineType, HANDLE hProcess, HANDLE hThread, void* stackFrame, void* contextRecord, void* readMemoryRoutine, void* functionTableAccessRoutine, void* getModuleBaseRoutine, void* translateAddress, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnStackWalkEx, LoadError> ResolveStackWalkEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStackWalkEx>(s_cache, ModuleName, "StackWalkEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStackWalkEx(std::uint32_t machineType, HANDLE hProcess, HANDLE hThread, void* stackFrame, void* contextRecord, void* readMemoryRoutine, void* functionTableAccessRoutine, void* getModuleBaseRoutine, void* translateAddress, std::uint32_t flags) noexcept
{
    const auto fn = ResolveStackWalkEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(machineType, hProcess, hThread, stackFrame, contextRecord, readMemoryRoutine, functionTableAccessRoutine, getModuleBaseRoutine, translateAddress, flags);
}
/// @brief Dynamic wrapper for `SymAddSourceStream` (ord=1177 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymAddSourceStream = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, const char* streamFile, std::uint8_t* buffer, std::size_t size);
[[nodiscard]] inline std::expected<TFnSymAddSourceStream, LoadError> ResolveSymAddSourceStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymAddSourceStream>(s_cache, ModuleName, "SymAddSourceStream");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymAddSourceStream(HANDLE hProcess, std::uint64_t base, const char* streamFile, std::uint8_t* buffer, std::size_t size) noexcept
{
    const auto fn = ResolveSymAddSourceStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, streamFile, buffer, size);
}
/// @brief Dynamic wrapper for `SymAddSourceStreamA` (ord=1178 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymAddSourceStreamA = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, const char* streamFile, std::uint8_t* buffer, std::size_t size);
[[nodiscard]] inline std::expected<TFnSymAddSourceStreamA, LoadError> ResolveSymAddSourceStreamA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymAddSourceStreamA>(s_cache, ModuleName, "SymAddSourceStreamA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymAddSourceStreamA(HANDLE hProcess, std::uint64_t base, const char* streamFile, std::uint8_t* buffer, std::size_t size) noexcept
{
    const auto fn = ResolveSymAddSourceStreamA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, streamFile, buffer, size);
}
/// @brief Dynamic wrapper for `SymAddSourceStreamW` (ord=1179 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymAddSourceStreamW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, const wchar_t* fileSpec, std::uint8_t* buffer, std::size_t size);
[[nodiscard]] inline std::expected<TFnSymAddSourceStreamW, LoadError> ResolveSymAddSourceStreamW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymAddSourceStreamW>(s_cache, ModuleName, "SymAddSourceStreamW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymAddSourceStreamW(HANDLE hProcess, std::uint64_t base, const wchar_t* fileSpec, std::uint8_t* buffer, std::size_t size) noexcept
{
    const auto fn = ResolveSymAddSourceStreamW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, fileSpec, buffer, size);
}
/// @brief Dynamic wrapper for `SymAddSymbol` (ord=1180 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnSymAddSymbol = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, const char* name, std::uint64_t address, std::uint32_t size, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymAddSymbol, LoadError> ResolveSymAddSymbol() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymAddSymbol>(s_cache, ModuleName, "SymAddSymbol");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymAddSymbol(HANDLE hProcess, std::uint64_t baseOfDll, const char* name, std::uint64_t address, std::uint32_t size, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymAddSymbol();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, name, address, size, flags);
}
/// @brief Dynamic wrapper for `SymAddSymbolW` (ord=1181 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnSymAddSymbolW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* name, std::uint64_t address, std::uint32_t size, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymAddSymbolW, LoadError> ResolveSymAddSymbolW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymAddSymbolW>(s_cache, ModuleName, "SymAddSymbolW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymAddSymbolW(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* name, std::uint64_t address, std::uint32_t size, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymAddSymbolW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, name, address, size, flags);
}
/// @brief Dynamic wrapper for `SymAddrIncludeInlineTrace` (ord=1182 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymAddrIncludeInlineTrace = std::uint32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t address);
[[nodiscard]] inline std::expected<TFnSymAddrIncludeInlineTrace, LoadError> ResolveSymAddrIncludeInlineTrace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymAddrIncludeInlineTrace>(s_cache, ModuleName, "SymAddrIncludeInlineTrace");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSymAddrIncludeInlineTrace(HANDLE hProcess, std::uint64_t address) noexcept
{
    const auto fn = ResolveSymAddrIncludeInlineTrace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, address);
}
/// @brief Dynamic wrapper for `SymAllocDiaString` (ord=1111 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=4B).
using TFnSymAllocDiaString = std::uint16_t*(CBNT_WINAPI*)(const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnSymAllocDiaString, LoadError> ResolveSymAllocDiaString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymAllocDiaString>(s_cache, ModuleName, "SymAllocDiaString");
}
[[nodiscard]] inline std::expected<std::uint16_t*, LoadError> InvokeSymAllocDiaString(const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveSymAllocDiaString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords);
}
/// @brief Dynamic wrapper for `SymCleanup` (ord=1183 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSymCleanup = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess);
[[nodiscard]] inline std::expected<TFnSymCleanup, LoadError> ResolveSymCleanup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymCleanup>(s_cache, ModuleName, "SymCleanup");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymCleanup(HANDLE hProcess) noexcept
{
    const auto fn = ResolveSymCleanup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess);
}
/// @brief Dynamic wrapper for `SymCompareInlineTrace` (ord=1184 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnSymCompareInlineTrace = std::uint32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t address1, std::uint32_t inlineContext1, std::uint64_t retAddress1, std::uint64_t address2, std::uint64_t retAddress2);
[[nodiscard]] inline std::expected<TFnSymCompareInlineTrace, LoadError> ResolveSymCompareInlineTrace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymCompareInlineTrace>(s_cache, ModuleName, "SymCompareInlineTrace");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSymCompareInlineTrace(HANDLE hProcess, std::uint64_t address1, std::uint32_t inlineContext1, std::uint64_t retAddress1, std::uint64_t address2, std::uint64_t retAddress2) noexcept
{
    const auto fn = ResolveSymCompareInlineTrace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, address1, inlineContext1, retAddress1, address2, retAddress2);
}
/// @brief Dynamic wrapper for `SymDeleteSymbol` (ord=1185 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnSymDeleteSymbol = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, const char* name, std::uint64_t address, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymDeleteSymbol, LoadError> ResolveSymDeleteSymbol() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymDeleteSymbol>(s_cache, ModuleName, "SymDeleteSymbol");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymDeleteSymbol(HANDLE hProcess, std::uint64_t baseOfDll, const char* name, std::uint64_t address, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymDeleteSymbol();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, name, address, flags);
}
/// @brief Dynamic wrapper for `SymDeleteSymbolW` (ord=1186 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnSymDeleteSymbolW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* name, std::uint64_t address, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymDeleteSymbolW, LoadError> ResolveSymDeleteSymbolW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymDeleteSymbolW>(s_cache, ModuleName, "SymDeleteSymbolW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymDeleteSymbolW(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* name, std::uint64_t address, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymDeleteSymbolW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, name, address, flags);
}
/// @brief Dynamic wrapper for `SymEnumLines` (ord=1187 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnSymEnumLines = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, const char* obj, const char* file, void* enumLinesCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumLines, LoadError> ResolveSymEnumLines() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumLines>(s_cache, ModuleName, "SymEnumLines");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumLines(HANDLE hProcess, std::uint64_t base, const char* obj, const char* file, void* enumLinesCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumLines();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, obj, file, enumLinesCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumLinesW` (ord=1188 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnSymEnumLinesW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, const wchar_t* obj, const wchar_t* file, void* enumLinesCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumLinesW, LoadError> ResolveSymEnumLinesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumLinesW>(s_cache, ModuleName, "SymEnumLinesW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumLinesW(HANDLE hProcess, std::uint64_t base, const wchar_t* obj, const wchar_t* file, void* enumLinesCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumLinesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, obj, file, enumLinesCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumProcesses` (ord=1189 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymEnumProcesses = std::int32_t(CBNT_WINAPI*)(void* enumProcessesCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumProcesses, LoadError> ResolveSymEnumProcesses() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumProcesses>(s_cache, ModuleName, "SymEnumProcesses");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumProcesses(void* enumProcessesCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumProcesses();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enumProcessesCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumSourceFileTokens` (ord=1190 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymEnumSourceFileTokens = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, void* callback);
[[nodiscard]] inline std::expected<TFnSymEnumSourceFileTokens, LoadError> ResolveSymEnumSourceFileTokens() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumSourceFileTokens>(s_cache, ModuleName, "SymEnumSourceFileTokens");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumSourceFileTokens(HANDLE hProcess, std::uint64_t base, void* callback) noexcept
{
    const auto fn = ResolveSymEnumSourceFileTokens();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, callback);
}
/// @brief Dynamic wrapper for `SymEnumSourceFiles` (ord=1191 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymEnumSourceFiles = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t modBase, const char* mask, void* cbSrcFiles, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumSourceFiles, LoadError> ResolveSymEnumSourceFiles() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumSourceFiles>(s_cache, ModuleName, "SymEnumSourceFiles");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumSourceFiles(HANDLE hProcess, std::uint64_t modBase, const char* mask, void* cbSrcFiles, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumSourceFiles();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, modBase, mask, cbSrcFiles, userContext);
}
/// @brief Dynamic wrapper for `SymEnumSourceFilesW` (ord=1192 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymEnumSourceFilesW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t modBase, const wchar_t* mask, void* cbSrcFiles, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumSourceFilesW, LoadError> ResolveSymEnumSourceFilesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumSourceFilesW>(s_cache, ModuleName, "SymEnumSourceFilesW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumSourceFilesW(HANDLE hProcess, std::uint64_t modBase, const wchar_t* mask, void* cbSrcFiles, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumSourceFilesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, modBase, mask, cbSrcFiles, userContext);
}
/// @brief Dynamic wrapper for `SymEnumSourceLines` (ord=1193 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnSymEnumSourceLines = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, const char* obj, const char* file, std::uint32_t line, std::uint32_t flags, void* enumLinesCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumSourceLines, LoadError> ResolveSymEnumSourceLines() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumSourceLines>(s_cache, ModuleName, "SymEnumSourceLines");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumSourceLines(HANDLE hProcess, std::uint64_t base, const char* obj, const char* file, std::uint32_t line, std::uint32_t flags, void* enumLinesCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumSourceLines();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, obj, file, line, flags, enumLinesCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumSourceLinesW` (ord=1194 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnSymEnumSourceLinesW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, const wchar_t* obj, const wchar_t* file, std::uint32_t line, std::uint32_t flags, void* enumLinesCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumSourceLinesW, LoadError> ResolveSymEnumSourceLinesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumSourceLinesW>(s_cache, ModuleName, "SymEnumSourceLinesW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumSourceLinesW(HANDLE hProcess, std::uint64_t base, const wchar_t* obj, const wchar_t* file, std::uint32_t line, std::uint32_t flags, void* enumLinesCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumSourceLinesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, obj, file, line, flags, enumLinesCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumSym` (ord=1195 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymEnumSym = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, void* enumSymbolsCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumSym, LoadError> ResolveSymEnumSym() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumSym>(s_cache, ModuleName, "SymEnumSym");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumSym(HANDLE hProcess, std::uint64_t baseOfDll, void* enumSymbolsCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumSym();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, enumSymbolsCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumSymbols` (ord=1196 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymEnumSymbols = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, const char* mask, void* enumSymbolsCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumSymbols, LoadError> ResolveSymEnumSymbols() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumSymbols>(s_cache, ModuleName, "SymEnumSymbols");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumSymbols(HANDLE hProcess, std::uint64_t baseOfDll, const char* mask, void* enumSymbolsCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumSymbols();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, mask, enumSymbolsCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumSymbolsEx` (ord=1197 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnSymEnumSymbolsEx = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, const char* mask, void* enumSymbolsCallback, void* userContext, std::uint32_t options);
[[nodiscard]] inline std::expected<TFnSymEnumSymbolsEx, LoadError> ResolveSymEnumSymbolsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumSymbolsEx>(s_cache, ModuleName, "SymEnumSymbolsEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumSymbolsEx(HANDLE hProcess, std::uint64_t baseOfDll, const char* mask, void* enumSymbolsCallback, void* userContext, std::uint32_t options) noexcept
{
    const auto fn = ResolveSymEnumSymbolsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, mask, enumSymbolsCallback, userContext, options);
}
/// @brief Dynamic wrapper for `SymEnumSymbolsExW` (ord=1198 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnSymEnumSymbolsExW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* mask, void* enumSymbolsCallback, void* userContext, std::uint32_t options);
[[nodiscard]] inline std::expected<TFnSymEnumSymbolsExW, LoadError> ResolveSymEnumSymbolsExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumSymbolsExW>(s_cache, ModuleName, "SymEnumSymbolsExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumSymbolsExW(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* mask, void* enumSymbolsCallback, void* userContext, std::uint32_t options) noexcept
{
    const auto fn = ResolveSymEnumSymbolsExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, mask, enumSymbolsCallback, userContext, options);
}
/// @brief Dynamic wrapper for `SymEnumSymbolsForAddr` (ord=1199 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymEnumSymbolsForAddr = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t address, void* enumSymbolsCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumSymbolsForAddr, LoadError> ResolveSymEnumSymbolsForAddr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumSymbolsForAddr>(s_cache, ModuleName, "SymEnumSymbolsForAddr");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumSymbolsForAddr(HANDLE hProcess, std::uint64_t address, void* enumSymbolsCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumSymbolsForAddr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, address, enumSymbolsCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumSymbolsForAddrW` (ord=1200 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymEnumSymbolsForAddrW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t address, void* enumSymbolsCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumSymbolsForAddrW, LoadError> ResolveSymEnumSymbolsForAddrW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumSymbolsForAddrW>(s_cache, ModuleName, "SymEnumSymbolsForAddrW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumSymbolsForAddrW(HANDLE hProcess, std::uint64_t address, void* enumSymbolsCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumSymbolsForAddrW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, address, enumSymbolsCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumSymbolsW` (ord=1201 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymEnumSymbolsW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* mask, void* enumSymbolsCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumSymbolsW, LoadError> ResolveSymEnumSymbolsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumSymbolsW>(s_cache, ModuleName, "SymEnumSymbolsW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumSymbolsW(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* mask, void* enumSymbolsCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumSymbolsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, mask, enumSymbolsCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumTypes` (ord=1202 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymEnumTypes = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, void* enumSymbolsCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumTypes, LoadError> ResolveSymEnumTypes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumTypes>(s_cache, ModuleName, "SymEnumTypes");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumTypes(HANDLE hProcess, std::uint64_t baseOfDll, void* enumSymbolsCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumTypes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, enumSymbolsCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumTypesByName` (ord=1203 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymEnumTypesByName = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, const char* mask, void* enumSymbolsCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumTypesByName, LoadError> ResolveSymEnumTypesByName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumTypesByName>(s_cache, ModuleName, "SymEnumTypesByName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumTypesByName(HANDLE hProcess, std::uint64_t baseOfDll, const char* mask, void* enumSymbolsCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumTypesByName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, mask, enumSymbolsCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumTypesByNameW` (ord=1204 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymEnumTypesByNameW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* mask, void* enumSymbolsCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumTypesByNameW, LoadError> ResolveSymEnumTypesByNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumTypesByNameW>(s_cache, ModuleName, "SymEnumTypesByNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumTypesByNameW(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* mask, void* enumSymbolsCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumTypesByNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, mask, enumSymbolsCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumTypesW` (ord=1205 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymEnumTypesW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, void* enumSymbolsCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumTypesW, LoadError> ResolveSymEnumTypesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumTypesW>(s_cache, ModuleName, "SymEnumTypesW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumTypesW(HANDLE hProcess, std::uint64_t baseOfDll, void* enumSymbolsCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumTypesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, enumSymbolsCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumerateModules` (ord=1206 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymEnumerateModules = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* enumModulesCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumerateModules, LoadError> ResolveSymEnumerateModules() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumerateModules>(s_cache, ModuleName, "SymEnumerateModules");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumerateModules(HANDLE hProcess, void* enumModulesCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumerateModules();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, enumModulesCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumerateModules64` (ord=1207 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymEnumerateModules64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* enumModulesCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumerateModules64, LoadError> ResolveSymEnumerateModules64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumerateModules64>(s_cache, ModuleName, "SymEnumerateModules64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumerateModules64(HANDLE hProcess, void* enumModulesCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumerateModules64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, enumModulesCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumerateModulesW64` (ord=1208 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymEnumerateModulesW64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* enumModulesCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumerateModulesW64, LoadError> ResolveSymEnumerateModulesW64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumerateModulesW64>(s_cache, ModuleName, "SymEnumerateModulesW64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumerateModulesW64(HANDLE hProcess, void* enumModulesCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumerateModulesW64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, enumModulesCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumerateSymbols` (ord=1209 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymEnumerateSymbols = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint32_t baseOfDll, void* enumSymbolsCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumerateSymbols, LoadError> ResolveSymEnumerateSymbols() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumerateSymbols>(s_cache, ModuleName, "SymEnumerateSymbols");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumerateSymbols(HANDLE hProcess, std::uint32_t baseOfDll, void* enumSymbolsCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumerateSymbols();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, enumSymbolsCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumerateSymbols64` (ord=1210 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymEnumerateSymbols64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, void* enumSymbolsCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumerateSymbols64, LoadError> ResolveSymEnumerateSymbols64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumerateSymbols64>(s_cache, ModuleName, "SymEnumerateSymbols64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumerateSymbols64(HANDLE hProcess, std::uint64_t baseOfDll, void* enumSymbolsCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumerateSymbols64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, enumSymbolsCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumerateSymbolsW` (ord=1211 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymEnumerateSymbolsW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint32_t baseOfDll, void* enumSymbolsCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumerateSymbolsW, LoadError> ResolveSymEnumerateSymbolsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumerateSymbolsW>(s_cache, ModuleName, "SymEnumerateSymbolsW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumerateSymbolsW(HANDLE hProcess, std::uint32_t baseOfDll, void* enumSymbolsCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumerateSymbolsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, enumSymbolsCallback, userContext);
}
/// @brief Dynamic wrapper for `SymEnumerateSymbolsW64` (ord=1212 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymEnumerateSymbolsW64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, void* enumSymbolsCallback, void* userContext);
[[nodiscard]] inline std::expected<TFnSymEnumerateSymbolsW64, LoadError> ResolveSymEnumerateSymbolsW64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymEnumerateSymbolsW64>(s_cache, ModuleName, "SymEnumerateSymbolsW64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymEnumerateSymbolsW64(HANDLE hProcess, std::uint64_t baseOfDll, void* enumSymbolsCallback, void* userContext) noexcept
{
    const auto fn = ResolveSymEnumerateSymbolsW64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, enumSymbolsCallback, userContext);
}
/// @brief Dynamic wrapper for `SymFindDebugInfoFile` (ord=1213 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymFindDebugInfoFile = HANDLE(CBNT_WINAPI*)(HANDLE hProcess, const char* fileName, char* debugFilePath, void* callback, void* callerData);
[[nodiscard]] inline std::expected<TFnSymFindDebugInfoFile, LoadError> ResolveSymFindDebugInfoFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFindDebugInfoFile>(s_cache, ModuleName, "SymFindDebugInfoFile");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeSymFindDebugInfoFile(HANDLE hProcess, const char* fileName, char* debugFilePath, void* callback, void* callerData) noexcept
{
    const auto fn = ResolveSymFindDebugInfoFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, fileName, debugFilePath, callback, callerData);
}
/// @brief Dynamic wrapper for `SymFindDebugInfoFileW` (ord=1214 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymFindDebugInfoFileW = HANDLE(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* fileName, wchar_t* debugFilePath, void* callback, void* callerData);
[[nodiscard]] inline std::expected<TFnSymFindDebugInfoFileW, LoadError> ResolveSymFindDebugInfoFileW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFindDebugInfoFileW>(s_cache, ModuleName, "SymFindDebugInfoFileW");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeSymFindDebugInfoFileW(HANDLE hProcess, const wchar_t* fileName, wchar_t* debugFilePath, void* callback, void* callerData) noexcept
{
    const auto fn = ResolveSymFindDebugInfoFileW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, fileName, debugFilePath, callback, callerData);
}
/// @brief Dynamic wrapper for `SymFindExecutableImage` (ord=1215 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymFindExecutableImage = HANDLE(CBNT_WINAPI*)(HANDLE hProcess, const char* fileName, char* imageFilePath, void* callback, void* callerData);
[[nodiscard]] inline std::expected<TFnSymFindExecutableImage, LoadError> ResolveSymFindExecutableImage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFindExecutableImage>(s_cache, ModuleName, "SymFindExecutableImage");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeSymFindExecutableImage(HANDLE hProcess, const char* fileName, char* imageFilePath, void* callback, void* callerData) noexcept
{
    const auto fn = ResolveSymFindExecutableImage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, fileName, imageFilePath, callback, callerData);
}
/// @brief Dynamic wrapper for `SymFindExecutableImageW` (ord=1216 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymFindExecutableImageW = HANDLE(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* fileName, wchar_t* imageFilePath, void* callback, void* callerData);
[[nodiscard]] inline std::expected<TFnSymFindExecutableImageW, LoadError> ResolveSymFindExecutableImageW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFindExecutableImageW>(s_cache, ModuleName, "SymFindExecutableImageW");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeSymFindExecutableImageW(HANDLE hProcess, const wchar_t* fileName, wchar_t* imageFilePath, void* callback, void* callerData) noexcept
{
    const auto fn = ResolveSymFindExecutableImageW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, fileName, imageFilePath, callback, callerData);
}
/// @brief Dynamic wrapper for `SymFindFileInPath` (ord=1217 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnSymFindFileInPath = std::int32_t(CBNT_WINAPI*)(HANDLE hprocess, const char* searchPath, const char* fileName, void* id, std::uint32_t two, std::uint32_t three, std::uint32_t flags, char* foundFile, void* callback, void* context);
[[nodiscard]] inline std::expected<TFnSymFindFileInPath, LoadError> ResolveSymFindFileInPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFindFileInPath>(s_cache, ModuleName, "SymFindFileInPath");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymFindFileInPath(HANDLE hprocess, const char* searchPath, const char* fileName, void* id, std::uint32_t two, std::uint32_t three, std::uint32_t flags, char* foundFile, void* callback, void* context) noexcept
{
    const auto fn = ResolveSymFindFileInPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hprocess, searchPath, fileName, id, two, three, flags, foundFile, callback, context);
}
/// @brief Dynamic wrapper for `SymFindFileInPathW` (ord=1218 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnSymFindFileInPathW = std::int32_t(CBNT_WINAPI*)(HANDLE hprocess, const wchar_t* searchPath, const wchar_t* fileName, void* id, std::uint32_t two, std::uint32_t three, std::uint32_t flags, wchar_t* foundFile, void* callback, void* context);
[[nodiscard]] inline std::expected<TFnSymFindFileInPathW, LoadError> ResolveSymFindFileInPathW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFindFileInPathW>(s_cache, ModuleName, "SymFindFileInPathW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymFindFileInPathW(HANDLE hprocess, const wchar_t* searchPath, const wchar_t* fileName, void* id, std::uint32_t two, std::uint32_t three, std::uint32_t flags, wchar_t* foundFile, void* callback, void* context) noexcept
{
    const auto fn = ResolveSymFindFileInPathW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hprocess, searchPath, fileName, id, two, three, flags, foundFile, callback, context);
}
/// @brief Dynamic wrapper for `SymFreeDiaString` (ord=1112 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=4B).
using TFnSymFreeDiaString = void(CBNT_WINAPI*)(std::uint16_t* outputWords);
[[nodiscard]] inline std::expected<TFnSymFreeDiaString, LoadError> ResolveSymFreeDiaString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFreeDiaString>(s_cache, ModuleName, "SymFreeDiaString");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSymFreeDiaString(std::uint16_t* outputWords) noexcept
{
    const auto fn = ResolveSymFreeDiaString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outputWords);
    return {};
}
/// @brief Dynamic wrapper for `SymFromAddr` (ord=1219 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymFromAddr = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t address, std::uint64_t* displacement, void* symbol);
[[nodiscard]] inline std::expected<TFnSymFromAddr, LoadError> ResolveSymFromAddr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFromAddr>(s_cache, ModuleName, "SymFromAddr");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymFromAddr(HANDLE hProcess, std::uint64_t address, std::uint64_t* displacement, void* symbol) noexcept
{
    const auto fn = ResolveSymFromAddr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, address, displacement, symbol);
}
/// @brief Dynamic wrapper for `SymFromAddrW` (ord=1220 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymFromAddrW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t address, std::uint64_t* displacement, void* symbol);
[[nodiscard]] inline std::expected<TFnSymFromAddrW, LoadError> ResolveSymFromAddrW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFromAddrW>(s_cache, ModuleName, "SymFromAddrW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymFromAddrW(HANDLE hProcess, std::uint64_t address, std::uint64_t* displacement, void* symbol) noexcept
{
    const auto fn = ResolveSymFromAddrW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, address, displacement, symbol);
}
/// @brief Dynamic wrapper for `SymFromIndex` (ord=1221 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymFromIndex = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, void* symbol);
[[nodiscard]] inline std::expected<TFnSymFromIndex, LoadError> ResolveSymFromIndex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFromIndex>(s_cache, ModuleName, "SymFromIndex");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymFromIndex(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, void* symbol) noexcept
{
    const auto fn = ResolveSymFromIndex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, index, symbol);
}
/// @brief Dynamic wrapper for `SymFromIndexW` (ord=1222 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymFromIndexW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, void* symbol);
[[nodiscard]] inline std::expected<TFnSymFromIndexW, LoadError> ResolveSymFromIndexW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFromIndexW>(s_cache, ModuleName, "SymFromIndexW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymFromIndexW(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, void* symbol) noexcept
{
    const auto fn = ResolveSymFromIndexW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, index, symbol);
}
/// @brief Dynamic wrapper for `SymFromInlineContext` (ord=1223 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymFromInlineContext = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t address, std::uint32_t inlineContext, std::uint64_t* displacement, void* symbol);
[[nodiscard]] inline std::expected<TFnSymFromInlineContext, LoadError> ResolveSymFromInlineContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFromInlineContext>(s_cache, ModuleName, "SymFromInlineContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymFromInlineContext(HANDLE hProcess, std::uint64_t address, std::uint32_t inlineContext, std::uint64_t* displacement, void* symbol) noexcept
{
    const auto fn = ResolveSymFromInlineContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, address, inlineContext, displacement, symbol);
}
/// @brief Dynamic wrapper for `SymFromInlineContextW` (ord=1224 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymFromInlineContextW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t address, std::uint32_t inlineContext, std::uint64_t* displacement, void* symbol);
[[nodiscard]] inline std::expected<TFnSymFromInlineContextW, LoadError> ResolveSymFromInlineContextW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFromInlineContextW>(s_cache, ModuleName, "SymFromInlineContextW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymFromInlineContextW(HANDLE hProcess, std::uint64_t address, std::uint32_t inlineContext, std::uint64_t* displacement, void* symbol) noexcept
{
    const auto fn = ResolveSymFromInlineContextW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, address, inlineContext, displacement, symbol);
}
/// @brief Dynamic wrapper for `SymFromName` (ord=1225 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymFromName = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const char* name, void* symbol);
[[nodiscard]] inline std::expected<TFnSymFromName, LoadError> ResolveSymFromName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFromName>(s_cache, ModuleName, "SymFromName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymFromName(HANDLE hProcess, const char* name, void* symbol) noexcept
{
    const auto fn = ResolveSymFromName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, name, symbol);
}
/// @brief Dynamic wrapper for `SymFromNameW` (ord=1226 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymFromNameW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* name, void* symbol);
[[nodiscard]] inline std::expected<TFnSymFromNameW, LoadError> ResolveSymFromNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFromNameW>(s_cache, ModuleName, "SymFromNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymFromNameW(HANDLE hProcess, const wchar_t* name, void* symbol) noexcept
{
    const auto fn = ResolveSymFromNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, name, symbol);
}
/// @brief Dynamic wrapper for `SymFromToken` (ord=1227 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymFromToken = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, std::uint32_t token, void* symbol);
[[nodiscard]] inline std::expected<TFnSymFromToken, LoadError> ResolveSymFromToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFromToken>(s_cache, ModuleName, "SymFromToken");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymFromToken(HANDLE hProcess, std::uint64_t base, std::uint32_t token, void* symbol) noexcept
{
    const auto fn = ResolveSymFromToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, token, symbol);
}
/// @brief Dynamic wrapper for `SymFromTokenW` (ord=1228 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymFromTokenW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, std::uint32_t token, void* symbol);
[[nodiscard]] inline std::expected<TFnSymFromTokenW, LoadError> ResolveSymFromTokenW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFromTokenW>(s_cache, ModuleName, "SymFromTokenW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymFromTokenW(HANDLE hProcess, std::uint64_t base, std::uint32_t token, void* symbol) noexcept
{
    const auto fn = ResolveSymFromTokenW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, token, symbol);
}
/// @brief Dynamic wrapper for `SymFunctionTableAccess` (ord=1229 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymFunctionTableAccess = void*(CBNT_WINAPI*)(HANDLE hProcess, std::uint32_t addrBase);
[[nodiscard]] inline std::expected<TFnSymFunctionTableAccess, LoadError> ResolveSymFunctionTableAccess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFunctionTableAccess>(s_cache, ModuleName, "SymFunctionTableAccess");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSymFunctionTableAccess(HANDLE hProcess, std::uint32_t addrBase) noexcept
{
    const auto fn = ResolveSymFunctionTableAccess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, addrBase);
}
/// @brief Dynamic wrapper for `SymFunctionTableAccess64` (ord=1230 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymFunctionTableAccess64 = void*(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t addrBase);
[[nodiscard]] inline std::expected<TFnSymFunctionTableAccess64, LoadError> ResolveSymFunctionTableAccess64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFunctionTableAccess64>(s_cache, ModuleName, "SymFunctionTableAccess64");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSymFunctionTableAccess64(HANDLE hProcess, std::uint64_t addrBase) noexcept
{
    const auto fn = ResolveSymFunctionTableAccess64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, addrBase);
}
/// @brief Dynamic wrapper for `SymFunctionTableAccess64AccessRoutines` (ord=1231 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymFunctionTableAccess64AccessRoutines = void*(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t addrBase, void* readMemoryRoutine, void* getModuleBaseRoutine);
[[nodiscard]] inline std::expected<TFnSymFunctionTableAccess64AccessRoutines, LoadError> ResolveSymFunctionTableAccess64AccessRoutines() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymFunctionTableAccess64AccessRoutines>(s_cache, ModuleName, "SymFunctionTableAccess64AccessRoutines");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSymFunctionTableAccess64AccessRoutines(HANDLE hProcess, std::uint64_t addrBase, void* readMemoryRoutine, void* getModuleBaseRoutine) noexcept
{
    const auto fn = ResolveSymFunctionTableAccess64AccessRoutines();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, addrBase, readMemoryRoutine, getModuleBaseRoutine);
}
/// @brief Dynamic wrapper for `SymGetDiaSession` (ord=1113 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnSymGetDiaSession = std::int32_t(CBNT_WINAPI*)(void* objectContext, std::uint64_t value64, void** outPointer);
[[nodiscard]] inline std::expected<TFnSymGetDiaSession, LoadError> ResolveSymGetDiaSession() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetDiaSession>(s_cache, ModuleName, "SymGetDiaSession");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetDiaSession(void* objectContext, std::uint64_t value64, void** outPointer) noexcept
{
    const auto fn = ResolveSymGetDiaSession();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, value64, outPointer);
}
/// @brief Dynamic wrapper for `SymGetDiaSource` (ord=1114 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnSymGetDiaSource = std::int32_t(CBNT_WINAPI*)(void* objectContext, std::uint64_t value64, void** outPointer);
[[nodiscard]] inline std::expected<TFnSymGetDiaSource, LoadError> ResolveSymGetDiaSource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetDiaSource>(s_cache, ModuleName, "SymGetDiaSource");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetDiaSource(void* objectContext, std::uint64_t value64, void** outPointer) noexcept
{
    const auto fn = ResolveSymGetDiaSource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, value64, outPointer);
}
/// @brief Dynamic wrapper for `SymGetExtendedOption` (ord=1232 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSymGetExtendedOption = std::int32_t(CBNT_WINAPI*)(std::uint32_t option);
[[nodiscard]] inline std::expected<TFnSymGetExtendedOption, LoadError> ResolveSymGetExtendedOption() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetExtendedOption>(s_cache, ModuleName, "SymGetExtendedOption");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetExtendedOption(std::uint32_t option) noexcept
{
    const auto fn = ResolveSymGetExtendedOption();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(option);
}
/// @brief Dynamic wrapper for `SymGetFileLineOffsets64` (ord=1233 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymGetFileLineOffsets64 = std::uint32_t(CBNT_WINAPI*)(HANDLE hProcess, const char* moduleName, const char* fileName, std::uint64_t* buffer, std::uint32_t bufferLines);
[[nodiscard]] inline std::expected<TFnSymGetFileLineOffsets64, LoadError> ResolveSymGetFileLineOffsets64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetFileLineOffsets64>(s_cache, ModuleName, "SymGetFileLineOffsets64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSymGetFileLineOffsets64(HANDLE hProcess, const char* moduleName, const char* fileName, std::uint64_t* buffer, std::uint32_t bufferLines) noexcept
{
    const auto fn = ResolveSymGetFileLineOffsets64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, moduleName, fileName, buffer, bufferLines);
}
/// @brief Dynamic wrapper for `SymGetHomeDirectory` (ord=1234 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymGetHomeDirectory = const void*(CBNT_WINAPI*)(std::uint32_t type, char* dir, std::size_t size);
[[nodiscard]] inline std::expected<TFnSymGetHomeDirectory, LoadError> ResolveSymGetHomeDirectory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetHomeDirectory>(s_cache, ModuleName, "SymGetHomeDirectory");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeSymGetHomeDirectory(std::uint32_t type, char* dir, std::size_t size) noexcept
{
    const auto fn = ResolveSymGetHomeDirectory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(type, dir, size);
}
/// @brief Dynamic wrapper for `SymGetHomeDirectoryW` (ord=1235 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymGetHomeDirectoryW = wchar_t*(CBNT_WINAPI*)(std::uint32_t type, wchar_t* dir, std::size_t size);
[[nodiscard]] inline std::expected<TFnSymGetHomeDirectoryW, LoadError> ResolveSymGetHomeDirectoryW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetHomeDirectoryW>(s_cache, ModuleName, "SymGetHomeDirectoryW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeSymGetHomeDirectoryW(std::uint32_t type, wchar_t* dir, std::size_t size) noexcept
{
    const auto fn = ResolveSymGetHomeDirectoryW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(type, dir, size);
}
/// @brief Dynamic wrapper for `SymGetLineFromAddr` (ord=1236 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymGetLineFromAddr = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint32_t dwAddr, std::uint32_t* pdwDisplacement, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLineFromAddr, LoadError> ResolveSymGetLineFromAddr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLineFromAddr>(s_cache, ModuleName, "SymGetLineFromAddr");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLineFromAddr(HANDLE hProcess, std::uint32_t dwAddr, std::uint32_t* pdwDisplacement, void* line) noexcept
{
    const auto fn = ResolveSymGetLineFromAddr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, dwAddr, pdwDisplacement, line);
}
/// @brief Dynamic wrapper for `SymGetLineFromAddr64` (ord=1237 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymGetLineFromAddr64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t qwAddr, std::uint32_t* pdwDisplacement, void* line64);
[[nodiscard]] inline std::expected<TFnSymGetLineFromAddr64, LoadError> ResolveSymGetLineFromAddr64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLineFromAddr64>(s_cache, ModuleName, "SymGetLineFromAddr64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLineFromAddr64(HANDLE hProcess, std::uint64_t qwAddr, std::uint32_t* pdwDisplacement, void* line64) noexcept
{
    const auto fn = ResolveSymGetLineFromAddr64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, qwAddr, pdwDisplacement, line64);
}
/// @brief Verified via dbghelp.pdb `?SymGetLineFromAddrEx64@@YGHPAX_KPAU_IMAGEHLP_SOURCEREMAPPINGTOOLPREFS@@PAKPAU_IMAGEHLP_LINE64@@@Z`. (ord=1121 | minBuild=26100 | abi=manual_oracle_verified)
using TFnSymGetLineFromAddrEx = std::int32_t(CBNT_WINAPI*)(HANDLE process, std::uint64_t addr, void* remappingPrefs, std::uint32_t* displacement, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLineFromAddrEx, LoadError> ResolveSymGetLineFromAddrEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLineFromAddrEx>(s_cache, ModuleName, "SymGetLineFromAddrEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLineFromAddrEx(HANDLE process, std::uint64_t addr, void* remappingPrefs, std::uint32_t* displacement, void* line) noexcept
{
    const auto fn = ResolveSymGetLineFromAddrEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process, addr, remappingPrefs, displacement, line);
}
/// @brief Dynamic wrapper for `SymGetLineFromAddrW64` (ord=1238 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymGetLineFromAddrW64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t dwAddr, std::uint32_t* pdwDisplacement, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLineFromAddrW64, LoadError> ResolveSymGetLineFromAddrW64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLineFromAddrW64>(s_cache, ModuleName, "SymGetLineFromAddrW64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLineFromAddrW64(HANDLE hProcess, std::uint64_t dwAddr, std::uint32_t* pdwDisplacement, void* line) noexcept
{
    const auto fn = ResolveSymGetLineFromAddrW64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, dwAddr, pdwDisplacement, line);
}
/// @brief Dynamic wrapper for `SymGetLineFromInlineContext` (ord=1239 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnSymGetLineFromInlineContext = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t qwAddr, std::uint32_t inlineContext, std::uint64_t qwModuleBaseAddress, std::uint32_t* pdwDisplacement, void* line64);
[[nodiscard]] inline std::expected<TFnSymGetLineFromInlineContext, LoadError> ResolveSymGetLineFromInlineContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLineFromInlineContext>(s_cache, ModuleName, "SymGetLineFromInlineContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLineFromInlineContext(HANDLE hProcess, std::uint64_t qwAddr, std::uint32_t inlineContext, std::uint64_t qwModuleBaseAddress, std::uint32_t* pdwDisplacement, void* line64) noexcept
{
    const auto fn = ResolveSymGetLineFromInlineContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, qwAddr, inlineContext, qwModuleBaseAddress, pdwDisplacement, line64);
}
/// @brief Dynamic wrapper for `SymGetLineFromInlineContextW` (ord=1240 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnSymGetLineFromInlineContextW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t dwAddr, std::uint32_t inlineContext, std::uint64_t qwModuleBaseAddress, std::uint32_t* pdwDisplacement, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLineFromInlineContextW, LoadError> ResolveSymGetLineFromInlineContextW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLineFromInlineContextW>(s_cache, ModuleName, "SymGetLineFromInlineContextW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLineFromInlineContextW(HANDLE hProcess, std::uint64_t dwAddr, std::uint32_t inlineContext, std::uint64_t qwModuleBaseAddress, std::uint32_t* pdwDisplacement, void* line) noexcept
{
    const auto fn = ResolveSymGetLineFromInlineContextW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, dwAddr, inlineContext, qwModuleBaseAddress, pdwDisplacement, line);
}
/// @brief Dynamic wrapper for `SymGetLineFromName` (ord=1241 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymGetLineFromName = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const char* moduleName, const char* fileName, std::uint32_t dwLineNumber, std::int32_t* plDisplacement, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLineFromName, LoadError> ResolveSymGetLineFromName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLineFromName>(s_cache, ModuleName, "SymGetLineFromName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLineFromName(HANDLE hProcess, const char* moduleName, const char* fileName, std::uint32_t dwLineNumber, std::int32_t* plDisplacement, void* line) noexcept
{
    const auto fn = ResolveSymGetLineFromName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, moduleName, fileName, dwLineNumber, plDisplacement, line);
}
/// @brief Dynamic wrapper for `SymGetLineFromName64` (ord=1242 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymGetLineFromName64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const char* moduleName, const char* fileName, std::uint32_t dwLineNumber, std::int32_t* plDisplacement, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLineFromName64, LoadError> ResolveSymGetLineFromName64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLineFromName64>(s_cache, ModuleName, "SymGetLineFromName64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLineFromName64(HANDLE hProcess, const char* moduleName, const char* fileName, std::uint32_t dwLineNumber, std::int32_t* plDisplacement, void* line) noexcept
{
    const auto fn = ResolveSymGetLineFromName64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, moduleName, fileName, dwLineNumber, plDisplacement, line);
}
/// @brief Verified via dbghelp.pdb `?SymGetLineFromNameEx64@@YGHPAXPBD1KPAU_IMAGEHLP_SOURCEREMAPPINGTOOLPREFS@@PAJPAU_IMAGEHLP_LINE64@@@Z`. (ord=1122 | minBuild=26100 | abi=manual_oracle_verified)
using TFnSymGetLineFromNameEx = std::int32_t(CBNT_WINAPI*)(HANDLE process, const char* moduleName, const char* fileName, std::uint32_t lineNumber, void* remappingPrefs, std::int32_t* displacement, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLineFromNameEx, LoadError> ResolveSymGetLineFromNameEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLineFromNameEx>(s_cache, ModuleName, "SymGetLineFromNameEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLineFromNameEx(HANDLE process, const char* moduleName, const char* fileName, std::uint32_t lineNumber, void* remappingPrefs, std::int32_t* displacement, void* line) noexcept
{
    const auto fn = ResolveSymGetLineFromNameEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process, moduleName, fileName, lineNumber, remappingPrefs, displacement, line);
}
/// @brief Dynamic wrapper for `SymGetLineFromNameW64` (ord=1243 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymGetLineFromNameW64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* moduleName, const wchar_t* fileName, std::uint32_t dwLineNumber, std::int32_t* plDisplacement, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLineFromNameW64, LoadError> ResolveSymGetLineFromNameW64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLineFromNameW64>(s_cache, ModuleName, "SymGetLineFromNameW64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLineFromNameW64(HANDLE hProcess, const wchar_t* moduleName, const wchar_t* fileName, std::uint32_t dwLineNumber, std::int32_t* plDisplacement, void* line) noexcept
{
    const auto fn = ResolveSymGetLineFromNameW64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, moduleName, fileName, dwLineNumber, plDisplacement, line);
}
/// @brief Dynamic wrapper for `SymGetLineNext` (ord=1244 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymGetLineNext = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLineNext, LoadError> ResolveSymGetLineNext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLineNext>(s_cache, ModuleName, "SymGetLineNext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLineNext(HANDLE hProcess, void* line) noexcept
{
    const auto fn = ResolveSymGetLineNext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, line);
}
/// @brief Dynamic wrapper for `SymGetLineNext64` (ord=1245 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymGetLineNext64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLineNext64, LoadError> ResolveSymGetLineNext64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLineNext64>(s_cache, ModuleName, "SymGetLineNext64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLineNext64(HANDLE hProcess, void* line) noexcept
{
    const auto fn = ResolveSymGetLineNext64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, line);
}
/// @brief Verified via dbghelp.pdb `?SymGetLineNextEx64@@YGHPAXPAU_IMAGEHLP_SOURCEREMAPPINGTOOLPREFS@@PAU_IMAGEHLP_LINE64@@@Z`. (ord=1123 | minBuild=26100 | abi=manual_oracle_verified)
using TFnSymGetLineNextEx = std::int32_t(CBNT_WINAPI*)(HANDLE process, void* remappingPrefs, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLineNextEx, LoadError> ResolveSymGetLineNextEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLineNextEx>(s_cache, ModuleName, "SymGetLineNextEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLineNextEx(HANDLE process, void* remappingPrefs, void* line) noexcept
{
    const auto fn = ResolveSymGetLineNextEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process, remappingPrefs, line);
}
/// @brief Dynamic wrapper for `SymGetLineNextW64` (ord=1246 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymGetLineNextW64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLineNextW64, LoadError> ResolveSymGetLineNextW64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLineNextW64>(s_cache, ModuleName, "SymGetLineNextW64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLineNextW64(HANDLE hProcess, void* line) noexcept
{
    const auto fn = ResolveSymGetLineNextW64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, line);
}
/// @brief Dynamic wrapper for `SymGetLinePrev` (ord=1247 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymGetLinePrev = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLinePrev, LoadError> ResolveSymGetLinePrev() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLinePrev>(s_cache, ModuleName, "SymGetLinePrev");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLinePrev(HANDLE hProcess, void* line) noexcept
{
    const auto fn = ResolveSymGetLinePrev();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, line);
}
/// @brief Dynamic wrapper for `SymGetLinePrev64` (ord=1248 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymGetLinePrev64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLinePrev64, LoadError> ResolveSymGetLinePrev64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLinePrev64>(s_cache, ModuleName, "SymGetLinePrev64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLinePrev64(HANDLE hProcess, void* line) noexcept
{
    const auto fn = ResolveSymGetLinePrev64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, line);
}
/// @brief Verified via dbghelp.pdb `?SymGetLinePrevEx64@@YGHPAXPAU_IMAGEHLP_SOURCEREMAPPINGTOOLPREFS@@PAU_IMAGEHLP_LINE64@@@Z`. (ord=1124 | minBuild=26100 | abi=manual_oracle_verified)
using TFnSymGetLinePrevEx = std::int32_t(CBNT_WINAPI*)(HANDLE process, void* remappingPrefs, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLinePrevEx, LoadError> ResolveSymGetLinePrevEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLinePrevEx>(s_cache, ModuleName, "SymGetLinePrevEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLinePrevEx(HANDLE process, void* remappingPrefs, void* line) noexcept
{
    const auto fn = ResolveSymGetLinePrevEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process, remappingPrefs, line);
}
/// @brief Dynamic wrapper for `SymGetLinePrevW64` (ord=1249 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymGetLinePrevW64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* line);
[[nodiscard]] inline std::expected<TFnSymGetLinePrevW64, LoadError> ResolveSymGetLinePrevW64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetLinePrevW64>(s_cache, ModuleName, "SymGetLinePrevW64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetLinePrevW64(HANDLE hProcess, void* line) noexcept
{
    const auto fn = ResolveSymGetLinePrevW64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, line);
}
/// @brief Dynamic wrapper for `SymGetModuleBase` (ord=1250 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymGetModuleBase = std::uint32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint32_t dwAddr);
[[nodiscard]] inline std::expected<TFnSymGetModuleBase, LoadError> ResolveSymGetModuleBase() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetModuleBase>(s_cache, ModuleName, "SymGetModuleBase");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSymGetModuleBase(HANDLE hProcess, std::uint32_t dwAddr) noexcept
{
    const auto fn = ResolveSymGetModuleBase();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, dwAddr);
}
/// @brief Dynamic wrapper for `SymGetModuleBase64` (ord=1251 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymGetModuleBase64 = std::uint64_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t qwAddr);
[[nodiscard]] inline std::expected<TFnSymGetModuleBase64, LoadError> ResolveSymGetModuleBase64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetModuleBase64>(s_cache, ModuleName, "SymGetModuleBase64");
}
[[nodiscard]] inline std::expected<std::uint64_t, LoadError> InvokeSymGetModuleBase64(HANDLE hProcess, std::uint64_t qwAddr) noexcept
{
    const auto fn = ResolveSymGetModuleBase64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, qwAddr);
}
/// @brief Dynamic wrapper for `SymGetModuleInfo` (ord=1252 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymGetModuleInfo = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint32_t dwAddr, void* moduleInfo);
[[nodiscard]] inline std::expected<TFnSymGetModuleInfo, LoadError> ResolveSymGetModuleInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetModuleInfo>(s_cache, ModuleName, "SymGetModuleInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetModuleInfo(HANDLE hProcess, std::uint32_t dwAddr, void* moduleInfo) noexcept
{
    const auto fn = ResolveSymGetModuleInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, dwAddr, moduleInfo);
}
/// @brief Dynamic wrapper for `SymGetModuleInfo64` (ord=1253 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymGetModuleInfo64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t qwAddr, void* moduleInfo);
[[nodiscard]] inline std::expected<TFnSymGetModuleInfo64, LoadError> ResolveSymGetModuleInfo64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetModuleInfo64>(s_cache, ModuleName, "SymGetModuleInfo64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetModuleInfo64(HANDLE hProcess, std::uint64_t qwAddr, void* moduleInfo) noexcept
{
    const auto fn = ResolveSymGetModuleInfo64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, qwAddr, moduleInfo);
}
/// @brief Dynamic wrapper for `SymGetModuleInfoW` (ord=1254 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymGetModuleInfoW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint32_t dwAddr, void* moduleInfo);
[[nodiscard]] inline std::expected<TFnSymGetModuleInfoW, LoadError> ResolveSymGetModuleInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetModuleInfoW>(s_cache, ModuleName, "SymGetModuleInfoW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetModuleInfoW(HANDLE hProcess, std::uint32_t dwAddr, void* moduleInfo) noexcept
{
    const auto fn = ResolveSymGetModuleInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, dwAddr, moduleInfo);
}
/// @brief Dynamic wrapper for `SymGetModuleInfoW64` (ord=1255 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymGetModuleInfoW64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t qwAddr, void* moduleInfo);
[[nodiscard]] inline std::expected<TFnSymGetModuleInfoW64, LoadError> ResolveSymGetModuleInfoW64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetModuleInfoW64>(s_cache, ModuleName, "SymGetModuleInfoW64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetModuleInfoW64(HANDLE hProcess, std::uint64_t qwAddr, void* moduleInfo) noexcept
{
    const auto fn = ResolveSymGetModuleInfoW64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, qwAddr, moduleInfo);
}
/// @brief Dynamic wrapper for `SymGetOmapBlockBase` (ord=1125 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnSymGetOmapBlockBase = std::int32_t(CBNT_WINAPI*)(void* objectContext, std::uint64_t value64, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnSymGetOmapBlockBase, LoadError> ResolveSymGetOmapBlockBase() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetOmapBlockBase>(s_cache, ModuleName, "SymGetOmapBlockBase");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetOmapBlockBase(void* objectContext, std::uint64_t value64, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveSymGetOmapBlockBase();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, value64, outQword);
}
/// @brief Dynamic wrapper for `SymGetOmaps` (ord=1256 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnSymGetOmaps = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, void* omapTo, std::uint64_t* cOmapTo, void* omapFrom, std::uint64_t* cOmapFrom);
[[nodiscard]] inline std::expected<TFnSymGetOmaps, LoadError> ResolveSymGetOmaps() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetOmaps>(s_cache, ModuleName, "SymGetOmaps");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetOmaps(HANDLE hProcess, std::uint64_t baseOfDll, void* omapTo, std::uint64_t* cOmapTo, void* omapFrom, std::uint64_t* cOmapFrom) noexcept
{
    const auto fn = ResolveSymGetOmaps();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, omapTo, cOmapTo, omapFrom, cOmapFrom);
}
/// @brief Dynamic wrapper for `SymGetOptions` (ord=1257 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnSymGetOptions = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSymGetOptions, LoadError> ResolveSymGetOptions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetOptions>(s_cache, ModuleName, "SymGetOptions");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSymGetOptions() noexcept
{
    const auto fn = ResolveSymGetOptions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `SymGetParentWindow` (ord=1258 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSymGetParentWindow = std::int32_t(CBNT_WINAPI*)(HWND* pHwnd);
[[nodiscard]] inline std::expected<TFnSymGetParentWindow, LoadError> ResolveSymGetParentWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetParentWindow>(s_cache, ModuleName, "SymGetParentWindow");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetParentWindow(HWND* pHwnd) noexcept
{
    const auto fn = ResolveSymGetParentWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pHwnd);
}
/// @brief Dynamic wrapper for `SymGetScope` (ord=1259 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymGetScope = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, void* symbol);
[[nodiscard]] inline std::expected<TFnSymGetScope, LoadError> ResolveSymGetScope() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetScope>(s_cache, ModuleName, "SymGetScope");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetScope(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, void* symbol) noexcept
{
    const auto fn = ResolveSymGetScope();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, index, symbol);
}
/// @brief Dynamic wrapper for `SymGetScopeW` (ord=1260 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymGetScopeW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, void* symbol);
[[nodiscard]] inline std::expected<TFnSymGetScopeW, LoadError> ResolveSymGetScopeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetScopeW>(s_cache, ModuleName, "SymGetScopeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetScopeW(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, void* symbol) noexcept
{
    const auto fn = ResolveSymGetScopeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, index, symbol);
}
/// @brief Dynamic wrapper for `SymGetSearchPath` (ord=1261 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymGetSearchPath = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, char* searchPath, std::uint32_t searchPathLength);
[[nodiscard]] inline std::expected<TFnSymGetSearchPath, LoadError> ResolveSymGetSearchPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSearchPath>(s_cache, ModuleName, "SymGetSearchPath");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSearchPath(HANDLE hProcess, char* searchPath, std::uint32_t searchPathLength) noexcept
{
    const auto fn = ResolveSymGetSearchPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, searchPath, searchPathLength);
}
/// @brief Dynamic wrapper for `SymGetSearchPathW` (ord=1262 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymGetSearchPathW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, wchar_t* searchPath, std::uint32_t searchPathLength);
[[nodiscard]] inline std::expected<TFnSymGetSearchPathW, LoadError> ResolveSymGetSearchPathW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSearchPathW>(s_cache, ModuleName, "SymGetSearchPathW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSearchPathW(HANDLE hProcess, wchar_t* searchPath, std::uint32_t searchPathLength) noexcept
{
    const auto fn = ResolveSymGetSearchPathW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, searchPath, searchPathLength);
}
/// @brief Dynamic wrapper for `SymGetSourceFile` (ord=1263 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnSymGetSourceFile = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, const char* params, const char* fileSpec, char* filePath, std::uint32_t size);
[[nodiscard]] inline std::expected<TFnSymGetSourceFile, LoadError> ResolveSymGetSourceFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSourceFile>(s_cache, ModuleName, "SymGetSourceFile");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSourceFile(HANDLE hProcess, std::uint64_t base, const char* params, const char* fileSpec, char* filePath, std::uint32_t size) noexcept
{
    const auto fn = ResolveSymGetSourceFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, params, fileSpec, filePath, size);
}
/// @brief Dynamic wrapper for `SymGetSourceFileChecksum` (ord=1264 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnSymGetSourceFileChecksum = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, const char* fileSpec, std::uint32_t* pCheckSumType, std::uint8_t* pChecksum, std::uint32_t checksumSize, std::uint32_t* pActualBytesWritten);
[[nodiscard]] inline std::expected<TFnSymGetSourceFileChecksum, LoadError> ResolveSymGetSourceFileChecksum() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSourceFileChecksum>(s_cache, ModuleName, "SymGetSourceFileChecksum");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSourceFileChecksum(HANDLE hProcess, std::uint64_t base, const char* fileSpec, std::uint32_t* pCheckSumType, std::uint8_t* pChecksum, std::uint32_t checksumSize, std::uint32_t* pActualBytesWritten) noexcept
{
    const auto fn = ResolveSymGetSourceFileChecksum();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, fileSpec, pCheckSumType, pChecksum, checksumSize, pActualBytesWritten);
}
/// @brief Dynamic wrapper for `SymGetSourceFileChecksumW` (ord=1265 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnSymGetSourceFileChecksumW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, const wchar_t* fileSpec, std::uint32_t* pCheckSumType, std::uint8_t* pChecksum, std::uint32_t checksumSize, std::uint32_t* pActualBytesWritten);
[[nodiscard]] inline std::expected<TFnSymGetSourceFileChecksumW, LoadError> ResolveSymGetSourceFileChecksumW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSourceFileChecksumW>(s_cache, ModuleName, "SymGetSourceFileChecksumW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSourceFileChecksumW(HANDLE hProcess, std::uint64_t base, const wchar_t* fileSpec, std::uint32_t* pCheckSumType, std::uint8_t* pChecksum, std::uint32_t checksumSize, std::uint32_t* pActualBytesWritten) noexcept
{
    const auto fn = ResolveSymGetSourceFileChecksumW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, fileSpec, pCheckSumType, pChecksum, checksumSize, pActualBytesWritten);
}
/// @brief Dynamic wrapper for `SymGetSourceFileFromToken` (ord=1266 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymGetSourceFileFromToken = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* token, const char* params, char* filePath, std::uint32_t size);
[[nodiscard]] inline std::expected<TFnSymGetSourceFileFromToken, LoadError> ResolveSymGetSourceFileFromToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSourceFileFromToken>(s_cache, ModuleName, "SymGetSourceFileFromToken");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSourceFileFromToken(HANDLE hProcess, void* token, const char* params, char* filePath, std::uint32_t size) noexcept
{
    const auto fn = ResolveSymGetSourceFileFromToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, token, params, filePath, size);
}
/// @brief Dynamic wrapper for `SymGetSourceFileFromTokenByTokenName` (ord=1267 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymGetSourceFileFromTokenByTokenName = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* token, const char* tokenName, const char* params, char* filePath, std::uint32_t size);
[[nodiscard]] inline std::expected<TFnSymGetSourceFileFromTokenByTokenName, LoadError> ResolveSymGetSourceFileFromTokenByTokenName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSourceFileFromTokenByTokenName>(s_cache, ModuleName, "SymGetSourceFileFromTokenByTokenName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSourceFileFromTokenByTokenName(HANDLE hProcess, void* token, const char* tokenName, const char* params, char* filePath, std::uint32_t size) noexcept
{
    const auto fn = ResolveSymGetSourceFileFromTokenByTokenName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, token, tokenName, params, filePath, size);
}
/// @brief Dynamic wrapper for `SymGetSourceFileFromTokenByTokenNameW` (ord=1268 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymGetSourceFileFromTokenByTokenNameW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* token, const wchar_t* tokenName, const wchar_t* params, wchar_t* filePath, std::uint32_t size);
[[nodiscard]] inline std::expected<TFnSymGetSourceFileFromTokenByTokenNameW, LoadError> ResolveSymGetSourceFileFromTokenByTokenNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSourceFileFromTokenByTokenNameW>(s_cache, ModuleName, "SymGetSourceFileFromTokenByTokenNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSourceFileFromTokenByTokenNameW(HANDLE hProcess, void* token, const wchar_t* tokenName, const wchar_t* params, wchar_t* filePath, std::uint32_t size) noexcept
{
    const auto fn = ResolveSymGetSourceFileFromTokenByTokenNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, token, tokenName, params, filePath, size);
}
/// @brief Dynamic wrapper for `SymGetSourceFileFromTokenW` (ord=1269 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymGetSourceFileFromTokenW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* token, const wchar_t* params, wchar_t* filePath, std::uint32_t size);
[[nodiscard]] inline std::expected<TFnSymGetSourceFileFromTokenW, LoadError> ResolveSymGetSourceFileFromTokenW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSourceFileFromTokenW>(s_cache, ModuleName, "SymGetSourceFileFromTokenW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSourceFileFromTokenW(HANDLE hProcess, void* token, const wchar_t* params, wchar_t* filePath, std::uint32_t size) noexcept
{
    const auto fn = ResolveSymGetSourceFileFromTokenW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, token, params, filePath, size);
}
/// @brief Dynamic wrapper for `SymGetSourceFileToken` (ord=1270 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymGetSourceFileToken = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, const char* fileSpec, void** token, std::uint32_t* size);
[[nodiscard]] inline std::expected<TFnSymGetSourceFileToken, LoadError> ResolveSymGetSourceFileToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSourceFileToken>(s_cache, ModuleName, "SymGetSourceFileToken");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSourceFileToken(HANDLE hProcess, std::uint64_t base, const char* fileSpec, void** token, std::uint32_t* size) noexcept
{
    const auto fn = ResolveSymGetSourceFileToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, fileSpec, token, size);
}
/// @brief Dynamic wrapper for `SymGetSourceFileTokenByTokenName` (ord=1271 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnSymGetSourceFileTokenByTokenName = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, const char* fileSpec, const char* tokenName, const char* tokenParameters, void** token, std::uint32_t* size);
[[nodiscard]] inline std::expected<TFnSymGetSourceFileTokenByTokenName, LoadError> ResolveSymGetSourceFileTokenByTokenName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSourceFileTokenByTokenName>(s_cache, ModuleName, "SymGetSourceFileTokenByTokenName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSourceFileTokenByTokenName(HANDLE hProcess, std::uint64_t base, const char* fileSpec, const char* tokenName, const char* tokenParameters, void** token, std::uint32_t* size) noexcept
{
    const auto fn = ResolveSymGetSourceFileTokenByTokenName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, fileSpec, tokenName, tokenParameters, token, size);
}
/// @brief Dynamic wrapper for `SymGetSourceFileTokenByTokenNameW` (ord=1272 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnSymGetSourceFileTokenByTokenNameW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, const wchar_t* fileSpec, const wchar_t* tokenName, const wchar_t* tokenParameters, void** token, std::uint32_t* size);
[[nodiscard]] inline std::expected<TFnSymGetSourceFileTokenByTokenNameW, LoadError> ResolveSymGetSourceFileTokenByTokenNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSourceFileTokenByTokenNameW>(s_cache, ModuleName, "SymGetSourceFileTokenByTokenNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSourceFileTokenByTokenNameW(HANDLE hProcess, std::uint64_t base, const wchar_t* fileSpec, const wchar_t* tokenName, const wchar_t* tokenParameters, void** token, std::uint32_t* size) noexcept
{
    const auto fn = ResolveSymGetSourceFileTokenByTokenNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, fileSpec, tokenName, tokenParameters, token, size);
}
/// @brief Dynamic wrapper for `SymGetSourceFileTokenW` (ord=1273 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymGetSourceFileTokenW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, const wchar_t* fileSpec, void** token, std::uint32_t* size);
[[nodiscard]] inline std::expected<TFnSymGetSourceFileTokenW, LoadError> ResolveSymGetSourceFileTokenW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSourceFileTokenW>(s_cache, ModuleName, "SymGetSourceFileTokenW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSourceFileTokenW(HANDLE hProcess, std::uint64_t base, const wchar_t* fileSpec, void** token, std::uint32_t* size) noexcept
{
    const auto fn = ResolveSymGetSourceFileTokenW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, fileSpec, token, size);
}
/// @brief Dynamic wrapper for `SymGetSourceFileW` (ord=1274 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnSymGetSourceFileW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t base, const wchar_t* params, const wchar_t* fileSpec, wchar_t* filePath, std::uint32_t size);
[[nodiscard]] inline std::expected<TFnSymGetSourceFileW, LoadError> ResolveSymGetSourceFileW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSourceFileW>(s_cache, ModuleName, "SymGetSourceFileW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSourceFileW(HANDLE hProcess, std::uint64_t base, const wchar_t* params, const wchar_t* fileSpec, wchar_t* filePath, std::uint32_t size) noexcept
{
    const auto fn = ResolveSymGetSourceFileW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, base, params, fileSpec, filePath, size);
}
/// @brief Dynamic wrapper for `SymGetSourceVarFromToken` (ord=1275 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymGetSourceVarFromToken = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* token, const char* params, const char* varName, char* value, std::uint32_t size);
[[nodiscard]] inline std::expected<TFnSymGetSourceVarFromToken, LoadError> ResolveSymGetSourceVarFromToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSourceVarFromToken>(s_cache, ModuleName, "SymGetSourceVarFromToken");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSourceVarFromToken(HANDLE hProcess, void* token, const char* params, const char* varName, char* value, std::uint32_t size) noexcept
{
    const auto fn = ResolveSymGetSourceVarFromToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, token, params, varName, value, size);
}
/// @brief Dynamic wrapper for `SymGetSourceVarFromTokenW` (ord=1276 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymGetSourceVarFromTokenW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* token, const wchar_t* params, const wchar_t* varName, wchar_t* value, std::uint32_t size);
[[nodiscard]] inline std::expected<TFnSymGetSourceVarFromTokenW, LoadError> ResolveSymGetSourceVarFromTokenW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSourceVarFromTokenW>(s_cache, ModuleName, "SymGetSourceVarFromTokenW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSourceVarFromTokenW(HANDLE hProcess, void* token, const wchar_t* params, const wchar_t* varName, wchar_t* value, std::uint32_t size) noexcept
{
    const auto fn = ResolveSymGetSourceVarFromTokenW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, token, params, varName, value, size);
}
/// @brief Dynamic wrapper for `SymGetSymFromAddr` (ord=1277 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymGetSymFromAddr = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint32_t dwAddr, std::uint32_t* pdwDisplacement, void* symbol);
[[nodiscard]] inline std::expected<TFnSymGetSymFromAddr, LoadError> ResolveSymGetSymFromAddr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSymFromAddr>(s_cache, ModuleName, "SymGetSymFromAddr");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSymFromAddr(HANDLE hProcess, std::uint32_t dwAddr, std::uint32_t* pdwDisplacement, void* symbol) noexcept
{
    const auto fn = ResolveSymGetSymFromAddr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, dwAddr, pdwDisplacement, symbol);
}
/// @brief Dynamic wrapper for `SymGetSymFromAddr64` (ord=1278 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymGetSymFromAddr64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t qwAddr, std::uint64_t* pdwDisplacement, void* symbol);
[[nodiscard]] inline std::expected<TFnSymGetSymFromAddr64, LoadError> ResolveSymGetSymFromAddr64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSymFromAddr64>(s_cache, ModuleName, "SymGetSymFromAddr64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSymFromAddr64(HANDLE hProcess, std::uint64_t qwAddr, std::uint64_t* pdwDisplacement, void* symbol) noexcept
{
    const auto fn = ResolveSymGetSymFromAddr64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, qwAddr, pdwDisplacement, symbol);
}
/// @brief Dynamic wrapper for `SymGetSymFromName` (ord=1279 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymGetSymFromName = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const char* name, void* symbol);
[[nodiscard]] inline std::expected<TFnSymGetSymFromName, LoadError> ResolveSymGetSymFromName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSymFromName>(s_cache, ModuleName, "SymGetSymFromName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSymFromName(HANDLE hProcess, const char* name, void* symbol) noexcept
{
    const auto fn = ResolveSymGetSymFromName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, name, symbol);
}
/// @brief Dynamic wrapper for `SymGetSymFromName64` (ord=1280 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymGetSymFromName64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const char* name, void* symbol);
[[nodiscard]] inline std::expected<TFnSymGetSymFromName64, LoadError> ResolveSymGetSymFromName64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSymFromName64>(s_cache, ModuleName, "SymGetSymFromName64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSymFromName64(HANDLE hProcess, const char* name, void* symbol) noexcept
{
    const auto fn = ResolveSymGetSymFromName64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, name, symbol);
}
/// @brief Dynamic wrapper for `SymGetSymNext` (ord=1281 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymGetSymNext = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* symbol);
[[nodiscard]] inline std::expected<TFnSymGetSymNext, LoadError> ResolveSymGetSymNext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSymNext>(s_cache, ModuleName, "SymGetSymNext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSymNext(HANDLE hProcess, void* symbol) noexcept
{
    const auto fn = ResolveSymGetSymNext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, symbol);
}
/// @brief Dynamic wrapper for `SymGetSymNext64` (ord=1282 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymGetSymNext64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* symbol);
[[nodiscard]] inline std::expected<TFnSymGetSymNext64, LoadError> ResolveSymGetSymNext64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSymNext64>(s_cache, ModuleName, "SymGetSymNext64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSymNext64(HANDLE hProcess, void* symbol) noexcept
{
    const auto fn = ResolveSymGetSymNext64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, symbol);
}
/// @brief Dynamic wrapper for `SymGetSymPrev` (ord=1283 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymGetSymPrev = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* symbol);
[[nodiscard]] inline std::expected<TFnSymGetSymPrev, LoadError> ResolveSymGetSymPrev() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSymPrev>(s_cache, ModuleName, "SymGetSymPrev");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSymPrev(HANDLE hProcess, void* symbol) noexcept
{
    const auto fn = ResolveSymGetSymPrev();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, symbol);
}
/// @brief Dynamic wrapper for `SymGetSymPrev64` (ord=1284 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymGetSymPrev64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* symbol);
[[nodiscard]] inline std::expected<TFnSymGetSymPrev64, LoadError> ResolveSymGetSymPrev64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSymPrev64>(s_cache, ModuleName, "SymGetSymPrev64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSymPrev64(HANDLE hProcess, void* symbol) noexcept
{
    const auto fn = ResolveSymGetSymPrev64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, symbol);
}
/// @brief Dynamic wrapper for `SymGetSymbolFile` (ord=1285 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnSymGetSymbolFile = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const char* symPath, const char* imageFile, std::uint32_t type, char* symbolFile, std::size_t cSymbolFile, char* dbgFile, std::size_t cDbgFile);
[[nodiscard]] inline std::expected<TFnSymGetSymbolFile, LoadError> ResolveSymGetSymbolFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSymbolFile>(s_cache, ModuleName, "SymGetSymbolFile");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSymbolFile(HANDLE hProcess, const char* symPath, const char* imageFile, std::uint32_t type, char* symbolFile, std::size_t cSymbolFile, char* dbgFile, std::size_t cDbgFile) noexcept
{
    const auto fn = ResolveSymGetSymbolFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, symPath, imageFile, type, symbolFile, cSymbolFile, dbgFile, cDbgFile);
}
/// @brief Dynamic wrapper for `SymGetSymbolFileW` (ord=1286 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnSymGetSymbolFileW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* symPath, const wchar_t* imageFile, std::uint32_t type, wchar_t* symbolFile, std::size_t cSymbolFile, wchar_t* dbgFile, std::size_t cDbgFile);
[[nodiscard]] inline std::expected<TFnSymGetSymbolFileW, LoadError> ResolveSymGetSymbolFileW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetSymbolFileW>(s_cache, ModuleName, "SymGetSymbolFileW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetSymbolFileW(HANDLE hProcess, const wchar_t* symPath, const wchar_t* imageFile, std::uint32_t type, wchar_t* symbolFile, std::size_t cSymbolFile, wchar_t* dbgFile, std::size_t cDbgFile) noexcept
{
    const auto fn = ResolveSymGetSymbolFileW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, symPath, imageFile, type, symbolFile, cSymbolFile, dbgFile, cDbgFile);
}
/// @brief Dynamic wrapper for `SymGetTypeFromName` (ord=1287 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymGetTypeFromName = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, const char* name, void* symbol);
[[nodiscard]] inline std::expected<TFnSymGetTypeFromName, LoadError> ResolveSymGetTypeFromName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetTypeFromName>(s_cache, ModuleName, "SymGetTypeFromName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetTypeFromName(HANDLE hProcess, std::uint64_t baseOfDll, const char* name, void* symbol) noexcept
{
    const auto fn = ResolveSymGetTypeFromName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, name, symbol);
}
/// @brief Dynamic wrapper for `SymGetTypeFromNameW` (ord=1288 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymGetTypeFromNameW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* name, void* symbol);
[[nodiscard]] inline std::expected<TFnSymGetTypeFromNameW, LoadError> ResolveSymGetTypeFromNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetTypeFromNameW>(s_cache, ModuleName, "SymGetTypeFromNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetTypeFromNameW(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* name, void* symbol) noexcept
{
    const auto fn = ResolveSymGetTypeFromNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, name, symbol);
}
/// @brief Dynamic wrapper for `SymGetTypeInfo` (ord=1289 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymGetTypeInfo = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t modBase, std::uint32_t typeId, std::uint32_t getType, void* pInfo);
[[nodiscard]] inline std::expected<TFnSymGetTypeInfo, LoadError> ResolveSymGetTypeInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetTypeInfo>(s_cache, ModuleName, "SymGetTypeInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetTypeInfo(HANDLE hProcess, std::uint64_t modBase, std::uint32_t typeId, std::uint32_t getType, void* pInfo) noexcept
{
    const auto fn = ResolveSymGetTypeInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, modBase, typeId, getType, pInfo);
}
/// @brief Dynamic wrapper for `SymGetTypeInfoEx` (ord=1290 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymGetTypeInfoEx = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t modBase, void* params);
[[nodiscard]] inline std::expected<TFnSymGetTypeInfoEx, LoadError> ResolveSymGetTypeInfoEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetTypeInfoEx>(s_cache, ModuleName, "SymGetTypeInfoEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetTypeInfoEx(HANDLE hProcess, std::uint64_t modBase, void* params) noexcept
{
    const auto fn = ResolveSymGetTypeInfoEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, modBase, params);
}
/// @brief Dynamic wrapper for `SymGetUnwindInfo` (ord=1291 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSymGetUnwindInfo = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t address, void* buffer, std::uint32_t* size);
[[nodiscard]] inline std::expected<TFnSymGetUnwindInfo, LoadError> ResolveSymGetUnwindInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymGetUnwindInfo>(s_cache, ModuleName, "SymGetUnwindInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymGetUnwindInfo(HANDLE hProcess, std::uint64_t address, void* buffer, std::uint32_t* size) noexcept
{
    const auto fn = ResolveSymGetUnwindInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, address, buffer, size);
}
/// @brief Dynamic wrapper for `SymInitialize` (ord=1292 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymInitialize = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const char* userSearchPath, std::int32_t fInvadeProcess);
[[nodiscard]] inline std::expected<TFnSymInitialize, LoadError> ResolveSymInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymInitialize>(s_cache, ModuleName, "SymInitialize");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymInitialize(HANDLE hProcess, const char* userSearchPath, std::int32_t fInvadeProcess) noexcept
{
    const auto fn = ResolveSymInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, userSearchPath, fInvadeProcess);
}
/// @brief Dynamic wrapper for `SymInitializeW` (ord=1293 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymInitializeW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* userSearchPath, std::int32_t fInvadeProcess);
[[nodiscard]] inline std::expected<TFnSymInitializeW, LoadError> ResolveSymInitializeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymInitializeW>(s_cache, ModuleName, "SymInitializeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymInitializeW(HANDLE hProcess, const wchar_t* userSearchPath, std::int32_t fInvadeProcess) noexcept
{
    const auto fn = ResolveSymInitializeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, userSearchPath, fInvadeProcess);
}
/// @brief Dynamic wrapper for `SymLoadModule` (ord=1294 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymLoadModule = std::uint32_t(CBNT_WINAPI*)(HANDLE hProcess, HANDLE hFile, const char* imageName, const char* moduleName, std::uint32_t baseOfDll, std::uint32_t sizeOfDll);
[[nodiscard]] inline std::expected<TFnSymLoadModule, LoadError> ResolveSymLoadModule() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymLoadModule>(s_cache, ModuleName, "SymLoadModule");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSymLoadModule(HANDLE hProcess, HANDLE hFile, const char* imageName, const char* moduleName, std::uint32_t baseOfDll, std::uint32_t sizeOfDll) noexcept
{
    const auto fn = ResolveSymLoadModule();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, hFile, imageName, moduleName, baseOfDll, sizeOfDll);
}
/// @brief Dynamic wrapper for `SymLoadModule64` (ord=1295 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnSymLoadModule64 = std::uint64_t(CBNT_WINAPI*)(HANDLE hProcess, HANDLE hFile, const char* imageName, const char* moduleName, std::uint64_t baseOfDll, std::uint32_t sizeOfDll);
[[nodiscard]] inline std::expected<TFnSymLoadModule64, LoadError> ResolveSymLoadModule64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymLoadModule64>(s_cache, ModuleName, "SymLoadModule64");
}
[[nodiscard]] inline std::expected<std::uint64_t, LoadError> InvokeSymLoadModule64(HANDLE hProcess, HANDLE hFile, const char* imageName, const char* moduleName, std::uint64_t baseOfDll, std::uint32_t sizeOfDll) noexcept
{
    const auto fn = ResolveSymLoadModule64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, hFile, imageName, moduleName, baseOfDll, sizeOfDll);
}
/// @brief Dynamic wrapper for `SymLoadModuleEx` (ord=1296 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnSymLoadModuleEx = std::uint64_t(CBNT_WINAPI*)(HANDLE hProcess, HANDLE hFile, const char* imageName, const char* moduleName, std::uint64_t baseOfDll, std::uint32_t dllSize, void* data, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymLoadModuleEx, LoadError> ResolveSymLoadModuleEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymLoadModuleEx>(s_cache, ModuleName, "SymLoadModuleEx");
}
[[nodiscard]] inline std::expected<std::uint64_t, LoadError> InvokeSymLoadModuleEx(HANDLE hProcess, HANDLE hFile, const char* imageName, const char* moduleName, std::uint64_t baseOfDll, std::uint32_t dllSize, void* data, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymLoadModuleEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, hFile, imageName, moduleName, baseOfDll, dllSize, data, flags);
}
/// @brief Dynamic wrapper for `SymLoadModuleExW` (ord=1297 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnSymLoadModuleExW = std::uint64_t(CBNT_WINAPI*)(HANDLE hProcess, HANDLE hFile, const wchar_t* imageName, const wchar_t* moduleName, std::uint64_t baseOfDll, std::uint32_t dllSize, void* data, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymLoadModuleExW, LoadError> ResolveSymLoadModuleExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymLoadModuleExW>(s_cache, ModuleName, "SymLoadModuleExW");
}
[[nodiscard]] inline std::expected<std::uint64_t, LoadError> InvokeSymLoadModuleExW(HANDLE hProcess, HANDLE hFile, const wchar_t* imageName, const wchar_t* moduleName, std::uint64_t baseOfDll, std::uint32_t dllSize, void* data, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymLoadModuleExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, hFile, imageName, moduleName, baseOfDll, dllSize, data, flags);
}
/// @brief Dynamic wrapper for `SymMatchFileName` (ord=1298 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymMatchFileName = std::int32_t(CBNT_WINAPI*)(const char* fileName, const char* match, char** fileNameStop, char** matchStop);
[[nodiscard]] inline std::expected<TFnSymMatchFileName, LoadError> ResolveSymMatchFileName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymMatchFileName>(s_cache, ModuleName, "SymMatchFileName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymMatchFileName(const char* fileName, const char* match, char** fileNameStop, char** matchStop) noexcept
{
    const auto fn = ResolveSymMatchFileName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, match, fileNameStop, matchStop);
}
/// @brief Dynamic wrapper for `SymMatchFileNameW` (ord=1299 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymMatchFileNameW = std::int32_t(CBNT_WINAPI*)(const wchar_t* fileName, const wchar_t* match, wchar_t** fileNameStop, wchar_t** matchStop);
[[nodiscard]] inline std::expected<TFnSymMatchFileNameW, LoadError> ResolveSymMatchFileNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymMatchFileNameW>(s_cache, ModuleName, "SymMatchFileNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymMatchFileNameW(const wchar_t* fileName, const wchar_t* match, wchar_t** fileNameStop, wchar_t** matchStop) noexcept
{
    const auto fn = ResolveSymMatchFileNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, match, fileNameStop, matchStop);
}
/// @brief Dynamic wrapper for `SymMatchString` (ord=1300 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymMatchString = std::int32_t(CBNT_WINAPI*)(const char* string, const char* expression, std::int32_t fCase);
[[nodiscard]] inline std::expected<TFnSymMatchString, LoadError> ResolveSymMatchString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymMatchString>(s_cache, ModuleName, "SymMatchString");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymMatchString(const char* string, const char* expression, std::int32_t fCase) noexcept
{
    const auto fn = ResolveSymMatchString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, expression, fCase);
}
/// @brief Dynamic wrapper for `SymMatchStringA` (ord=1301 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymMatchStringA = std::int32_t(CBNT_WINAPI*)(const char* string, const char* expression, std::int32_t fCase);
[[nodiscard]] inline std::expected<TFnSymMatchStringA, LoadError> ResolveSymMatchStringA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymMatchStringA>(s_cache, ModuleName, "SymMatchStringA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymMatchStringA(const char* string, const char* expression, std::int32_t fCase) noexcept
{
    const auto fn = ResolveSymMatchStringA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, expression, fCase);
}
/// @brief Dynamic wrapper for `SymMatchStringW` (ord=1302 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymMatchStringW = std::int32_t(CBNT_WINAPI*)(const wchar_t* string, const wchar_t* expression, std::int32_t fCase);
[[nodiscard]] inline std::expected<TFnSymMatchStringW, LoadError> ResolveSymMatchStringW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymMatchStringW>(s_cache, ModuleName, "SymMatchStringW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymMatchStringW(const wchar_t* string, const wchar_t* expression, std::int32_t fCase) noexcept
{
    const auto fn = ResolveSymMatchStringW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, expression, fCase);
}
/// @brief Dynamic wrapper for `SymNext` (ord=1303 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymNext = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* si);
[[nodiscard]] inline std::expected<TFnSymNext, LoadError> ResolveSymNext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymNext>(s_cache, ModuleName, "SymNext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymNext(HANDLE hProcess, void* si) noexcept
{
    const auto fn = ResolveSymNext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, si);
}
/// @brief Dynamic wrapper for `SymNextW` (ord=1304 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymNextW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* siw);
[[nodiscard]] inline std::expected<TFnSymNextW, LoadError> ResolveSymNextW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymNextW>(s_cache, ModuleName, "SymNextW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymNextW(HANDLE hProcess, void* siw) noexcept
{
    const auto fn = ResolveSymNextW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, siw);
}
/// @brief Dynamic wrapper for `SymPrev` (ord=1305 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymPrev = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* si);
[[nodiscard]] inline std::expected<TFnSymPrev, LoadError> ResolveSymPrev() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymPrev>(s_cache, ModuleName, "SymPrev");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymPrev(HANDLE hProcess, void* si) noexcept
{
    const auto fn = ResolveSymPrev();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, si);
}
/// @brief Dynamic wrapper for `SymPrevW` (ord=1306 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymPrevW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* siw);
[[nodiscard]] inline std::expected<TFnSymPrevW, LoadError> ResolveSymPrevW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymPrevW>(s_cache, ModuleName, "SymPrevW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymPrevW(HANDLE hProcess, void* siw) noexcept
{
    const auto fn = ResolveSymPrevW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, siw);
}
/// @brief Dynamic wrapper for `SymQueryInlineTrace` (ord=1307 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnSymQueryInlineTrace = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t startAddress, std::uint32_t startContext, std::uint64_t startRetAddress, std::uint64_t curAddress, std::uint32_t* curContext, std::uint32_t* curFrameIndex);
[[nodiscard]] inline std::expected<TFnSymQueryInlineTrace, LoadError> ResolveSymQueryInlineTrace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymQueryInlineTrace>(s_cache, ModuleName, "SymQueryInlineTrace");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymQueryInlineTrace(HANDLE hProcess, std::uint64_t startAddress, std::uint32_t startContext, std::uint64_t startRetAddress, std::uint64_t curAddress, std::uint32_t* curContext, std::uint32_t* curFrameIndex) noexcept
{
    const auto fn = ResolveSymQueryInlineTrace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, startAddress, startContext, startRetAddress, curAddress, curContext, curFrameIndex);
}
/// @brief Dynamic wrapper for `SymRefreshModuleList` (ord=1308 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSymRefreshModuleList = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess);
[[nodiscard]] inline std::expected<TFnSymRefreshModuleList, LoadError> ResolveSymRefreshModuleList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymRefreshModuleList>(s_cache, ModuleName, "SymRefreshModuleList");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymRefreshModuleList(HANDLE hProcess) noexcept
{
    const auto fn = ResolveSymRefreshModuleList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess);
}
/// @brief Dynamic wrapper for `SymRegisterCallback` (ord=1309 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymRegisterCallback = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* callbackFunction, void* userContext);
[[nodiscard]] inline std::expected<TFnSymRegisterCallback, LoadError> ResolveSymRegisterCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymRegisterCallback>(s_cache, ModuleName, "SymRegisterCallback");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymRegisterCallback(HANDLE hProcess, void* callbackFunction, void* userContext) noexcept
{
    const auto fn = ResolveSymRegisterCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, callbackFunction, userContext);
}
/// @brief Dynamic wrapper for `SymRegisterCallback64` (ord=1310 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymRegisterCallback64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* callbackFunction, std::uint64_t userContext);
[[nodiscard]] inline std::expected<TFnSymRegisterCallback64, LoadError> ResolveSymRegisterCallback64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymRegisterCallback64>(s_cache, ModuleName, "SymRegisterCallback64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymRegisterCallback64(HANDLE hProcess, void* callbackFunction, std::uint64_t userContext) noexcept
{
    const auto fn = ResolveSymRegisterCallback64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, callbackFunction, userContext);
}
/// @brief Dynamic wrapper for `SymRegisterCallbackW64` (ord=1311 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymRegisterCallbackW64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* callbackFunction, std::uint64_t userContext);
[[nodiscard]] inline std::expected<TFnSymRegisterCallbackW64, LoadError> ResolveSymRegisterCallbackW64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymRegisterCallbackW64>(s_cache, ModuleName, "SymRegisterCallbackW64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymRegisterCallbackW64(HANDLE hProcess, void* callbackFunction, std::uint64_t userContext) noexcept
{
    const auto fn = ResolveSymRegisterCallbackW64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, callbackFunction, userContext);
}
/// @brief Dynamic wrapper for `SymRegisterFunctionEntryCallback` (ord=1312 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymRegisterFunctionEntryCallback = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* callbackFunction, void* userContext);
[[nodiscard]] inline std::expected<TFnSymRegisterFunctionEntryCallback, LoadError> ResolveSymRegisterFunctionEntryCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymRegisterFunctionEntryCallback>(s_cache, ModuleName, "SymRegisterFunctionEntryCallback");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymRegisterFunctionEntryCallback(HANDLE hProcess, void* callbackFunction, void* userContext) noexcept
{
    const auto fn = ResolveSymRegisterFunctionEntryCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, callbackFunction, userContext);
}
/// @brief Dynamic wrapper for `SymRegisterFunctionEntryCallback64` (ord=1313 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymRegisterFunctionEntryCallback64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* callbackFunction, std::uint64_t userContext);
[[nodiscard]] inline std::expected<TFnSymRegisterFunctionEntryCallback64, LoadError> ResolveSymRegisterFunctionEntryCallback64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymRegisterFunctionEntryCallback64>(s_cache, ModuleName, "SymRegisterFunctionEntryCallback64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymRegisterFunctionEntryCallback64(HANDLE hProcess, void* callbackFunction, std::uint64_t userContext) noexcept
{
    const auto fn = ResolveSymRegisterFunctionEntryCallback64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, callbackFunction, userContext);
}
/// @brief Dynamic wrapper for `SymRegisterGetSourcePathPartCallback` (ord=1126 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSymRegisterGetSourcePathPartCallback = void(CBNT_WINAPI*)(void* callback1, void* callback2);
[[nodiscard]] inline std::expected<TFnSymRegisterGetSourcePathPartCallback, LoadError> ResolveSymRegisterGetSourcePathPartCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymRegisterGetSourcePathPartCallback>(s_cache, ModuleName, "SymRegisterGetSourcePathPartCallback");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSymRegisterGetSourcePathPartCallback(void* callback1, void* callback2) noexcept
{
    const auto fn = ResolveSymRegisterGetSourcePathPartCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(callback1, callback2);
    return {};
}
/// @brief Dynamic wrapper for `SymRegisterSourceFileUrlListCallback` (ord=1127 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSymRegisterSourceFileUrlListCallback = void(CBNT_WINAPI*)(void* callback1, void* callback2);
[[nodiscard]] inline std::expected<TFnSymRegisterSourceFileUrlListCallback, LoadError> ResolveSymRegisterSourceFileUrlListCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymRegisterSourceFileUrlListCallback>(s_cache, ModuleName, "SymRegisterSourceFileUrlListCallback");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSymRegisterSourceFileUrlListCallback(void* callback1, void* callback2) noexcept
{
    const auto fn = ResolveSymRegisterSourceFileUrlListCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(callback1, callback2);
    return {};
}
/// @brief Dynamic wrapper for `SymSearch` (ord=1314 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnSymSearch = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, std::uint32_t symTag, const char* mask, std::uint64_t address, void* enumSymbolsCallback, void* userContext, std::uint32_t options);
[[nodiscard]] inline std::expected<TFnSymSearch, LoadError> ResolveSymSearch() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSearch>(s_cache, ModuleName, "SymSearch");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSearch(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, std::uint32_t symTag, const char* mask, std::uint64_t address, void* enumSymbolsCallback, void* userContext, std::uint32_t options) noexcept
{
    const auto fn = ResolveSymSearch();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, index, symTag, mask, address, enumSymbolsCallback, userContext, options);
}
/// @brief Dynamic wrapper for `SymSearchW` (ord=1315 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnSymSearchW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, std::uint32_t symTag, const wchar_t* mask, std::uint64_t address, void* enumSymbolsCallback, void* userContext, std::uint32_t options);
[[nodiscard]] inline std::expected<TFnSymSearchW, LoadError> ResolveSymSearchW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSearchW>(s_cache, ModuleName, "SymSearchW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSearchW(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, std::uint32_t symTag, const wchar_t* mask, std::uint64_t address, void* enumSymbolsCallback, void* userContext, std::uint32_t options) noexcept
{
    const auto fn = ResolveSymSearchW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, index, symTag, mask, address, enumSymbolsCallback, userContext, options);
}
/// @brief Dynamic wrapper for `SymSetContext` (ord=1316 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymSetContext = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, void* stackFrame, void* context);
[[nodiscard]] inline std::expected<TFnSymSetContext, LoadError> ResolveSymSetContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSetContext>(s_cache, ModuleName, "SymSetContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSetContext(HANDLE hProcess, void* stackFrame, void* context) noexcept
{
    const auto fn = ResolveSymSetContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, stackFrame, context);
}
/// @brief Dynamic wrapper for `SymSetDiaSession` (ord=1128 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnSymSetDiaSession = std::int32_t(CBNT_WINAPI*)(void* objectContext, std::uint64_t value64, void* context);
[[nodiscard]] inline std::expected<TFnSymSetDiaSession, LoadError> ResolveSymSetDiaSession() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSetDiaSession>(s_cache, ModuleName, "SymSetDiaSession");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSetDiaSession(void* objectContext, std::uint64_t value64, void* context) noexcept
{
    const auto fn = ResolveSymSetDiaSession();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, value64, context);
}
/// @brief Dynamic wrapper for `SymSetExtendedOption` (ord=1317 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymSetExtendedOption = std::int32_t(CBNT_WINAPI*)(std::uint32_t option, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSymSetExtendedOption, LoadError> ResolveSymSetExtendedOption() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSetExtendedOption>(s_cache, ModuleName, "SymSetExtendedOption");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSetExtendedOption(std::uint32_t option, std::int32_t value) noexcept
{
    const auto fn = ResolveSymSetExtendedOption();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(option, value);
}
/// @brief Dynamic wrapper for `SymSetHomeDirectory` (ord=1318 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymSetHomeDirectory = const void*(CBNT_WINAPI*)(HANDLE hProcess, const char* dir);
[[nodiscard]] inline std::expected<TFnSymSetHomeDirectory, LoadError> ResolveSymSetHomeDirectory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSetHomeDirectory>(s_cache, ModuleName, "SymSetHomeDirectory");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeSymSetHomeDirectory(HANDLE hProcess, const char* dir) noexcept
{
    const auto fn = ResolveSymSetHomeDirectory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, dir);
}
/// @brief Dynamic wrapper for `SymSetHomeDirectoryW` (ord=1319 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymSetHomeDirectoryW = wchar_t*(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* dir);
[[nodiscard]] inline std::expected<TFnSymSetHomeDirectoryW, LoadError> ResolveSymSetHomeDirectoryW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSetHomeDirectoryW>(s_cache, ModuleName, "SymSetHomeDirectoryW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeSymSetHomeDirectoryW(HANDLE hProcess, const wchar_t* dir) noexcept
{
    const auto fn = ResolveSymSetHomeDirectoryW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, dir);
}
/// @brief Dynamic wrapper for `SymSetOptions` (ord=1320 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSymSetOptions = std::uint32_t(CBNT_WINAPI*)(std::uint32_t symOptions);
[[nodiscard]] inline std::expected<TFnSymSetOptions, LoadError> ResolveSymSetOptions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSetOptions>(s_cache, ModuleName, "SymSetOptions");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSymSetOptions(std::uint32_t symOptions) noexcept
{
    const auto fn = ResolveSymSetOptions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(symOptions);
}
/// @brief Dynamic wrapper for `SymSetParentWindow` (ord=1321 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSymSetParentWindow = std::int32_t(CBNT_WINAPI*)(HWND hwnd);
[[nodiscard]] inline std::expected<TFnSymSetParentWindow, LoadError> ResolveSymSetParentWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSetParentWindow>(s_cache, ModuleName, "SymSetParentWindow");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSetParentWindow(HWND hwnd) noexcept
{
    const auto fn = ResolveSymSetParentWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd);
}
/// @brief Dynamic wrapper for `SymSetScopeFromAddr` (ord=1322 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymSetScopeFromAddr = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t address);
[[nodiscard]] inline std::expected<TFnSymSetScopeFromAddr, LoadError> ResolveSymSetScopeFromAddr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSetScopeFromAddr>(s_cache, ModuleName, "SymSetScopeFromAddr");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSetScopeFromAddr(HANDLE hProcess, std::uint64_t address) noexcept
{
    const auto fn = ResolveSymSetScopeFromAddr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, address);
}
/// @brief Dynamic wrapper for `SymSetScopeFromIndex` (ord=1323 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymSetScopeFromIndex = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index);
[[nodiscard]] inline std::expected<TFnSymSetScopeFromIndex, LoadError> ResolveSymSetScopeFromIndex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSetScopeFromIndex>(s_cache, ModuleName, "SymSetScopeFromIndex");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSetScopeFromIndex(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index) noexcept
{
    const auto fn = ResolveSymSetScopeFromIndex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll, index);
}
/// @brief Dynamic wrapper for `SymSetScopeFromInlineContext` (ord=1324 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymSetScopeFromInlineContext = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t address, std::uint32_t inlineContext);
[[nodiscard]] inline std::expected<TFnSymSetScopeFromInlineContext, LoadError> ResolveSymSetScopeFromInlineContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSetScopeFromInlineContext>(s_cache, ModuleName, "SymSetScopeFromInlineContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSetScopeFromInlineContext(HANDLE hProcess, std::uint64_t address, std::uint32_t inlineContext) noexcept
{
    const auto fn = ResolveSymSetScopeFromInlineContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, address, inlineContext);
}
/// @brief Dynamic wrapper for `SymSetSearchPath` (ord=1325 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymSetSearchPath = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const char* searchPath);
[[nodiscard]] inline std::expected<TFnSymSetSearchPath, LoadError> ResolveSymSetSearchPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSetSearchPath>(s_cache, ModuleName, "SymSetSearchPath");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSetSearchPath(HANDLE hProcess, const char* searchPath) noexcept
{
    const auto fn = ResolveSymSetSearchPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, searchPath);
}
/// @brief Dynamic wrapper for `SymSetSearchPathW` (ord=1326 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymSetSearchPathW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* searchPath);
[[nodiscard]] inline std::expected<TFnSymSetSearchPathW, LoadError> ResolveSymSetSearchPathW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSetSearchPathW>(s_cache, ModuleName, "SymSetSearchPathW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSetSearchPathW(HANDLE hProcess, const wchar_t* searchPath) noexcept
{
    const auto fn = ResolveSymSetSearchPathW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, searchPath);
}
/// @brief Dynamic wrapper for `SymSetServiceManager` (ord=1129 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=8B).
using TFnSymSetServiceManager = std::int32_t(CBNT_WINAPI*)(void* objectContext, void* context);
[[nodiscard]] inline std::expected<TFnSymSetServiceManager, LoadError> ResolveSymSetServiceManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSetServiceManager>(s_cache, ModuleName, "SymSetServiceManager");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSetServiceManager(void* objectContext, void* context) noexcept
{
    const auto fn = ResolveSymSetServiceManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, context);
}
/// @brief Dynamic wrapper for `SymSrvDeltaName` (ord=1327 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymSrvDeltaName = const char*(CBNT_WINAPI*)(HANDLE hProcess, const char* symPath, const char* type, const char* file1, const char* file2);
[[nodiscard]] inline std::expected<TFnSymSrvDeltaName, LoadError> ResolveSymSrvDeltaName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvDeltaName>(s_cache, ModuleName, "SymSrvDeltaName");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeSymSrvDeltaName(HANDLE hProcess, const char* symPath, const char* type, const char* file1, const char* file2) noexcept
{
    const auto fn = ResolveSymSrvDeltaName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, symPath, type, file1, file2);
}
/// @brief Dynamic wrapper for `SymSrvDeltaNameW` (ord=1328 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymSrvDeltaNameW = const wchar_t*(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* symPath, const wchar_t* type, const wchar_t* file1, const wchar_t* file2);
[[nodiscard]] inline std::expected<TFnSymSrvDeltaNameW, LoadError> ResolveSymSrvDeltaNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvDeltaNameW>(s_cache, ModuleName, "SymSrvDeltaNameW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeSymSrvDeltaNameW(HANDLE hProcess, const wchar_t* symPath, const wchar_t* type, const wchar_t* file1, const wchar_t* file2) noexcept
{
    const auto fn = ResolveSymSrvDeltaNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, symPath, type, file1, file2);
}
/// @brief Dynamic wrapper for `SymSrvGetFileIndexInfo` (ord=1329 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymSrvGetFileIndexInfo = std::int32_t(CBNT_WINAPI*)(const char* file, void* info, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymSrvGetFileIndexInfo, LoadError> ResolveSymSrvGetFileIndexInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvGetFileIndexInfo>(s_cache, ModuleName, "SymSrvGetFileIndexInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSrvGetFileIndexInfo(const char* file, void* info, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymSrvGetFileIndexInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, info, flags);
}
/// @brief Dynamic wrapper for `SymSrvGetFileIndexInfoW` (ord=1330 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymSrvGetFileIndexInfoW = std::int32_t(CBNT_WINAPI*)(const wchar_t* file, void* info, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymSrvGetFileIndexInfoW, LoadError> ResolveSymSrvGetFileIndexInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvGetFileIndexInfoW>(s_cache, ModuleName, "SymSrvGetFileIndexInfoW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSrvGetFileIndexInfoW(const wchar_t* file, void* info, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymSrvGetFileIndexInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, info, flags);
}
/// @brief Dynamic wrapper for `SymSrvGetFileIndexString` (ord=1331 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymSrvGetFileIndexString = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const char* srvPath, const char* file, char* index, std::size_t size, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymSrvGetFileIndexString, LoadError> ResolveSymSrvGetFileIndexString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvGetFileIndexString>(s_cache, ModuleName, "SymSrvGetFileIndexString");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSrvGetFileIndexString(HANDLE hProcess, const char* srvPath, const char* file, char* index, std::size_t size, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymSrvGetFileIndexString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, srvPath, file, index, size, flags);
}
/// @brief Dynamic wrapper for `SymSrvGetFileIndexStringW` (ord=1332 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSymSrvGetFileIndexStringW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* srvPath, const wchar_t* file, wchar_t* index, std::size_t size, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymSrvGetFileIndexStringW, LoadError> ResolveSymSrvGetFileIndexStringW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvGetFileIndexStringW>(s_cache, ModuleName, "SymSrvGetFileIndexStringW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSrvGetFileIndexStringW(HANDLE hProcess, const wchar_t* srvPath, const wchar_t* file, wchar_t* index, std::size_t size, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymSrvGetFileIndexStringW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, srvPath, file, index, size, flags);
}
/// @brief Dynamic wrapper for `SymSrvGetFileIndexes` (ord=1333 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymSrvGetFileIndexes = std::int32_t(CBNT_WINAPI*)(const char* file, GUID* id, std::uint32_t* val1, std::uint32_t* val2, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymSrvGetFileIndexes, LoadError> ResolveSymSrvGetFileIndexes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvGetFileIndexes>(s_cache, ModuleName, "SymSrvGetFileIndexes");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSrvGetFileIndexes(const char* file, GUID* id, std::uint32_t* val1, std::uint32_t* val2, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymSrvGetFileIndexes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, id, val1, val2, flags);
}
/// @brief Dynamic wrapper for `SymSrvGetFileIndexesW` (ord=1334 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymSrvGetFileIndexesW = std::int32_t(CBNT_WINAPI*)(const wchar_t* file, GUID* id, std::uint32_t* val1, std::uint32_t* val2, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymSrvGetFileIndexesW, LoadError> ResolveSymSrvGetFileIndexesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvGetFileIndexesW>(s_cache, ModuleName, "SymSrvGetFileIndexesW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSrvGetFileIndexesW(const wchar_t* file, GUID* id, std::uint32_t* val1, std::uint32_t* val2, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymSrvGetFileIndexesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, id, val1, val2, flags);
}
/// @brief Dynamic wrapper for `SymSrvGetSupplement` (ord=1335 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymSrvGetSupplement = const char*(CBNT_WINAPI*)(HANDLE hProcess, const char* symPath, const char* node, const char* file);
[[nodiscard]] inline std::expected<TFnSymSrvGetSupplement, LoadError> ResolveSymSrvGetSupplement() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvGetSupplement>(s_cache, ModuleName, "SymSrvGetSupplement");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeSymSrvGetSupplement(HANDLE hProcess, const char* symPath, const char* node, const char* file) noexcept
{
    const auto fn = ResolveSymSrvGetSupplement();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, symPath, node, file);
}
/// @brief Dynamic wrapper for `SymSrvGetSupplementW` (ord=1336 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymSrvGetSupplementW = const wchar_t*(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* symPath, const wchar_t* node, const wchar_t* file);
[[nodiscard]] inline std::expected<TFnSymSrvGetSupplementW, LoadError> ResolveSymSrvGetSupplementW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvGetSupplementW>(s_cache, ModuleName, "SymSrvGetSupplementW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeSymSrvGetSupplementW(HANDLE hProcess, const wchar_t* symPath, const wchar_t* node, const wchar_t* file) noexcept
{
    const auto fn = ResolveSymSrvGetSupplementW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, symPath, node, file);
}
/// @brief Dynamic wrapper for `SymSrvIsStore` (ord=1337 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymSrvIsStore = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const char* path);
[[nodiscard]] inline std::expected<TFnSymSrvIsStore, LoadError> ResolveSymSrvIsStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvIsStore>(s_cache, ModuleName, "SymSrvIsStore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSrvIsStore(HANDLE hProcess, const char* path) noexcept
{
    const auto fn = ResolveSymSrvIsStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, path);
}
/// @brief Dynamic wrapper for `SymSrvIsStoreW` (ord=1338 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymSrvIsStoreW = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* path);
[[nodiscard]] inline std::expected<TFnSymSrvIsStoreW, LoadError> ResolveSymSrvIsStoreW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvIsStoreW>(s_cache, ModuleName, "SymSrvIsStoreW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymSrvIsStoreW(HANDLE hProcess, const wchar_t* path) noexcept
{
    const auto fn = ResolveSymSrvIsStoreW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, path);
}
/// @brief Dynamic wrapper for `SymSrvStoreFile` (ord=1339 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymSrvStoreFile = const char*(CBNT_WINAPI*)(HANDLE hProcess, const char* srvPath, const char* file, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymSrvStoreFile, LoadError> ResolveSymSrvStoreFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvStoreFile>(s_cache, ModuleName, "SymSrvStoreFile");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeSymSrvStoreFile(HANDLE hProcess, const char* srvPath, const char* file, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymSrvStoreFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, srvPath, file, flags);
}
/// @brief Dynamic wrapper for `SymSrvStoreFileW` (ord=1340 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSymSrvStoreFileW = const wchar_t*(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* srvPath, const wchar_t* file, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymSrvStoreFileW, LoadError> ResolveSymSrvStoreFileW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvStoreFileW>(s_cache, ModuleName, "SymSrvStoreFileW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeSymSrvStoreFileW(HANDLE hProcess, const wchar_t* srvPath, const wchar_t* file, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymSrvStoreFileW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, srvPath, file, flags);
}
/// @brief Dynamic wrapper for `SymSrvStoreSupplement` (ord=1341 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymSrvStoreSupplement = const char*(CBNT_WINAPI*)(HANDLE hProcess, const char* srvPath, const char* node, const char* file, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymSrvStoreSupplement, LoadError> ResolveSymSrvStoreSupplement() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvStoreSupplement>(s_cache, ModuleName, "SymSrvStoreSupplement");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeSymSrvStoreSupplement(HANDLE hProcess, const char* srvPath, const char* node, const char* file, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymSrvStoreSupplement();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, srvPath, node, file, flags);
}
/// @brief Dynamic wrapper for `SymSrvStoreSupplementW` (ord=1342 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSymSrvStoreSupplementW = const wchar_t*(CBNT_WINAPI*)(HANDLE hProcess, const wchar_t* symPath, const wchar_t* node, const wchar_t* file, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSymSrvStoreSupplementW, LoadError> ResolveSymSrvStoreSupplementW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymSrvStoreSupplementW>(s_cache, ModuleName, "SymSrvStoreSupplementW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeSymSrvStoreSupplementW(HANDLE hProcess, const wchar_t* symPath, const wchar_t* node, const wchar_t* file, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSymSrvStoreSupplementW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, symPath, node, file, flags);
}
/// @brief Dynamic wrapper for `SymUnDName` (ord=1343 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymUnDName = std::int32_t(CBNT_WINAPI*)(void* sym, char* unDecName, std::uint32_t unDecNameLength);
[[nodiscard]] inline std::expected<TFnSymUnDName, LoadError> ResolveSymUnDName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymUnDName>(s_cache, ModuleName, "SymUnDName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymUnDName(void* sym, char* unDecName, std::uint32_t unDecNameLength) noexcept
{
    const auto fn = ResolveSymUnDName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sym, unDecName, unDecNameLength);
}
/// @brief Dynamic wrapper for `SymUnDName64` (ord=1344 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymUnDName64 = std::int32_t(CBNT_WINAPI*)(void* sym, char* unDecName, std::uint32_t unDecNameLength);
[[nodiscard]] inline std::expected<TFnSymUnDName64, LoadError> ResolveSymUnDName64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymUnDName64>(s_cache, ModuleName, "SymUnDName64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymUnDName64(void* sym, char* unDecName, std::uint32_t unDecNameLength) noexcept
{
    const auto fn = ResolveSymUnDName64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sym, unDecName, unDecNameLength);
}
/// @brief Dynamic wrapper for `SymUnloadModule` (ord=1345 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSymUnloadModule = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint32_t baseOfDll);
[[nodiscard]] inline std::expected<TFnSymUnloadModule, LoadError> ResolveSymUnloadModule() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymUnloadModule>(s_cache, ModuleName, "SymUnloadModule");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymUnloadModule(HANDLE hProcess, std::uint32_t baseOfDll) noexcept
{
    const auto fn = ResolveSymUnloadModule();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll);
}
/// @brief Dynamic wrapper for `SymUnloadModule64` (ord=1346 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSymUnloadModule64 = std::int32_t(CBNT_WINAPI*)(HANDLE hProcess, std::uint64_t baseOfDll);
[[nodiscard]] inline std::expected<TFnSymUnloadModule64, LoadError> ResolveSymUnloadModule64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSymUnloadModule64>(s_cache, ModuleName, "SymUnloadModule64");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSymUnloadModule64(HANDLE hProcess, std::uint64_t baseOfDll) noexcept
{
    const auto fn = ResolveSymUnloadModule64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProcess, baseOfDll);
}
/// @brief Dynamic wrapper for `UnDecorateSymbolName` (ord=1347 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnUnDecorateSymbolName = std::uint32_t(CBNT_WINAPI*)(const char* name, char* outputString, std::uint32_t maxStringLength, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnUnDecorateSymbolName, LoadError> ResolveUnDecorateSymbolName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUnDecorateSymbolName>(s_cache, ModuleName, "UnDecorateSymbolName");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeUnDecorateSymbolName(const char* name, char* outputString, std::uint32_t maxStringLength, std::uint32_t flags) noexcept
{
    const auto fn = ResolveUnDecorateSymbolName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(name, outputString, maxStringLength, flags);
}
/// @brief Dynamic wrapper for `UnDecorateSymbolNameW` (ord=1348 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnUnDecorateSymbolNameW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* name, wchar_t* outputString, std::uint32_t maxStringLength, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnUnDecorateSymbolNameW, LoadError> ResolveUnDecorateSymbolNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUnDecorateSymbolNameW>(s_cache, ModuleName, "UnDecorateSymbolNameW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeUnDecorateSymbolNameW(const wchar_t* name, wchar_t* outputString, std::uint32_t maxStringLength, std::uint32_t flags) noexcept
{
    const auto fn = ResolveUnDecorateSymbolNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(name, outputString, maxStringLength, flags);
}
/// @brief Official WinDbg WinDbgExtensionDllInit (um/wdbgexts.h, 12B stdcall). (ord=1349 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnWinDbgExtensionDllInit = void(CBNT_WINAPI*)(void* extensionApis, std::uint16_t majorVersion, std::uint16_t minorVersion);
[[nodiscard]] inline std::expected<TFnWinDbgExtensionDllInit, LoadError> ResolveWinDbgExtensionDllInit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWinDbgExtensionDllInit>(s_cache, ModuleName, "WinDbgExtensionDllInit");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeWinDbgExtensionDllInit(void* extensionApis, std::uint16_t majorVersion, std::uint16_t minorVersion) noexcept
{
    const auto fn = ResolveWinDbgExtensionDllInit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(extensionApis, majorVersion, minorVersion);
    return {};
}
/// @brief Dynamic wrapper for `_EFN_DumpImage` (ord=1130 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=12B).
using TFn_EFN_DumpImage = void(CBNT_WINAPI*)(std::uint64_t value64, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFn_EFN_DumpImage, LoadError> Resolve_EFN_DumpImage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFn_EFN_DumpImage>(s_cache, ModuleName, "_EFN_DumpImage");
}
[[nodiscard]] inline std::expected<void, LoadError> Invoke_EFN_DumpImage(std::uint64_t value64, std::uint32_t flags) noexcept
{
    const auto fn = Resolve_EFN_DumpImage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(value64, flags);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B x86 stdcall with 8B ULONG64 currentPc). (ord=1350 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnblock = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnblock, LoadError> Resolveblock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnblock>(s_cache, ModuleName, "block");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokeblock(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolveblock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B x86 stdcall with 8B ULONG64 currentPc). (ord=1351 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnchksym = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnchksym, LoadError> Resolvechksym() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnchksym>(s_cache, ModuleName, "chksym");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokechksym(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolvechksym();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Dynamic wrapper for `dbghelp` (ord=1352 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFndbghelp = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, void* context);
[[nodiscard]] inline std::expected<TFndbghelp, LoadError> Resolvedbghelp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFndbghelp>(s_cache, ModuleName, "dbghelp");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> Invokedbghelp(std::uintptr_t contextValue, void* context) noexcept
{
    const auto fn = Resolvedbghelp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, context);
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B x86 stdcall with 8B ULONG64 currentPc). (ord=1353 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFndh = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFndh, LoadError> Resolvedh() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFndh>(s_cache, ModuleName, "dh");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokedh(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolvedh();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B x86 stdcall with 8B ULONG64 currentPc). (ord=1354 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnfptr = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnfptr, LoadError> Resolvefptr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnfptr>(s_cache, ModuleName, "fptr");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokefptr(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolvefptr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B x86 stdcall with 8B ULONG64 currentPc). (ord=1355 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnhomedir = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnhomedir, LoadError> Resolvehomedir() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnhomedir>(s_cache, ModuleName, "homedir");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokehomedir(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolvehomedir();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B x86 stdcall with 8B ULONG64 currentPc). (ord=1356 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFninlinedbg = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFninlinedbg, LoadError> Resolveinlinedbg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFninlinedbg>(s_cache, ModuleName, "inlinedbg");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokeinlinedbg(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolveinlinedbg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B x86 stdcall with 8B ULONG64 currentPc). (ord=1357 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnitoldyouso = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnitoldyouso, LoadError> Resolveitoldyouso() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnitoldyouso>(s_cache, ModuleName, "itoldyouso");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokeitoldyouso(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolveitoldyouso();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B x86 stdcall with 8B ULONG64 currentPc). (ord=1358 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnlmi = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnlmi, LoadError> Resolvelmi() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnlmi>(s_cache, ModuleName, "lmi");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokelmi(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolvelmi();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B stdcall). (ord=1359 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnlminfo = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnlminfo, LoadError> Resolvelminfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnlminfo>(s_cache, ModuleName, "lminfo");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokelminfo(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolvelminfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B x86 stdcall with 8B ULONG64 currentPc). (ord=1360 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnlmsourcesinfo = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnlmsourcesinfo, LoadError> Resolvelmsourcesinfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnlmsourcesinfo>(s_cache, ModuleName, "lmsourcesinfo");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokelmsourcesinfo(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolvelmsourcesinfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B x86 stdcall with 8B ULONG64 currentPc). (ord=1361 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnomap = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnomap, LoadError> Resolveomap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnomap>(s_cache, ModuleName, "omap");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokeomap(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolveomap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B stdcall). (ord=1362 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnoptdbgdump = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnoptdbgdump, LoadError> Resolveoptdbgdump() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnoptdbgdump>(s_cache, ModuleName, "optdbgdump");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokeoptdbgdump(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolveoptdbgdump();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B x86 stdcall with 8B ULONG64 currentPc). (ord=1363 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnoptdbgdumpaddr = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnoptdbgdumpaddr, LoadError> Resolveoptdbgdumpaddr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnoptdbgdumpaddr>(s_cache, ModuleName, "optdbgdumpaddr");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokeoptdbgdumpaddr(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolveoptdbgdumpaddr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B x86 stdcall with 8B ULONG64 currentPc). (ord=1364 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnsrcfiles = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnsrcfiles, LoadError> Resolvesrcfiles() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnsrcfiles>(s_cache, ModuleName, "srcfiles");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokesrcfiles(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolvesrcfiles();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B x86 stdcall with 8B ULONG64 currentPc). (ord=1365 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnstack_force_ebp = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnstack_force_ebp, LoadError> Resolvestack_force_ebp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnstack_force_ebp>(s_cache, ModuleName, "stack_force_ebp");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokestack_force_ebp(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolvestack_force_ebp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B x86 stdcall with 8B ULONG64 currentPc). (ord=1366 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnstackdbg = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnstackdbg, LoadError> Resolvestackdbg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnstackdbg>(s_cache, ModuleName, "stackdbg");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokestackdbg(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolvestackdbg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B x86 stdcall with 8B ULONG64 currentPc). (ord=1367 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnsym = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnsym, LoadError> Resolvesym() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnsym>(s_cache, ModuleName, "sym");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokesym(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolvesym();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
/// @brief Official WinDbg PWINDBG_EXTENSION_ROUTINE64 (um/wdbgexts.h, 24B stdcall). (ord=1368 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnvc7fpo = void(CBNT_WINAPI*)(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args);
[[nodiscard]] inline std::expected<TFnvc7fpo, LoadError> Resolvevc7fpo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnvc7fpo>(s_cache, ModuleName, "vc7fpo");
}
[[nodiscard]] inline std::expected<void, LoadError> Invokevc7fpo(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args) noexcept
{
    const auto fn = Resolvevc7fpo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(currentProcess, currentThread, currentPc, processor, args);
    return {};
}
} // namespace CbNt::Layers::DbgHelp
// clang-format on
