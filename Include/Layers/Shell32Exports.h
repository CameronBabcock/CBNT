#pragma once
// clang-format off

/// @file Shell32Exports.h
/// @brief Complete Build 10.0.26340.10032 C++23 export catalog & oracle-verified dynamic resolvers for shell32.dll.
/// @note Windows Shell namespace, known folders & execution API.
///       Total exports: 843 | Typed wrappers: 703/703 (100.0%: 703 semantic + 0 guarded oracle slot-count) | SysWOW64 oracle-verified: 703 | Data: 0 | Untyped: 0 | Forwarded: 4 | Undocumented: 843 | Added in 26340: 1.

#include "LayerCommon.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

namespace CbNt::Layers::Shell32
{
inline constexpr const wchar_t* ModuleName = L"shell32.dll";
inline constexpr std::string_view ModuleId = "shell32";
inline constexpr std::size_t kExportCount = 843U;
inline constexpr std::size_t kTypedWrapperCount = 703U;
inline constexpr std::size_t kSemanticTypedCount = 703U;
inline constexpr std::size_t kOracleSlotCount = 0U;
inline constexpr std::size_t kOracleVerifiedCount = 703U;
inline constexpr std::size_t kDataExportCount = 0U;
inline constexpr std::size_t kRetiredForwarderCount = 140U;
inline constexpr std::size_t kUntypedExportCount = 0U;
inline constexpr std::size_t kForwardedCount = 4U;
inline constexpr std::size_t kUndocumentedCount = 843U;
inline constexpr std::size_t kAddedIn26340Count = 1U;

inline constexpr std::array<ExportDescriptor, 843U> kExports{{
    ExportDescriptor{ "", 5U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#35", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 7U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#192", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 8U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#193", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 12U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 15U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 20U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 26U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#36", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 29U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 30U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "shlwapi.PathBuildRootW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 31U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathFindExtensionW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 32U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathAddBackslashW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 33U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathRemoveBlanksW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 34U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathFindFileNameW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 35U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 36U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 37U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "shlwapi.PathCombineW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 38U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathStripPathW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 39U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathIsUNCW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 40U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathIsRelativeW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 44U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 45U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 46U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "shlwapi.PathMatchSpecW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 48U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "shlwapi.PathSetDlgItemPathW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 50U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathStripToRootW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 52U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathGetArgsW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 53U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#388", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 54U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 55U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathQuoteSpacesW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 56U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathUnquoteSpacesW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 57U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathGetDriveNumberW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 58U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 60U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 61U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 65U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "", 69U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 70U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "", 76U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 78U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#37", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 79U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#38", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 82U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#39", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 84U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#40", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 86U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#41", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 87U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#42", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 91U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "", 93U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "shcore.Win32CreateDirectory", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 94U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 95U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 96U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#43", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 97U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 99U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 101U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#1", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 104U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#2", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 105U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#3", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 106U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#4", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 107U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#5", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 108U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#6", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 109U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#7", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 110U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#8", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 111U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#9", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 112U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#10", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 113U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#11", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 114U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#12", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 115U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#13", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 116U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#14", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 117U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#15", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 118U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#16", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 120U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#17", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 121U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#44", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 122U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#45", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 123U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#46", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 124U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#18", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 126U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#47", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 127U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#371", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 128U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 130U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#48", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 140U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#19", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 141U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#20", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 142U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#21", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 143U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#22", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 144U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#23", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 145U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "shlwapi.PathFindOnPathW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 146U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#49", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 148U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#50", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 151U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#51", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 156U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 158U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#389", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 159U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathIsDirectoryW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 160U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 161U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#214", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 163U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#52", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 166U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#53", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 172U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 175U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "", 177U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#54", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 181U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 184U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "", 185U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#390", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 186U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 187U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#235", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 188U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 194U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 197U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#55", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 198U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#56", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 200U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 201U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 202U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#57", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 203U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "", 204U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 205U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 206U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 209U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "", 210U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 211U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "", 212U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 213U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 214U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 215U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 216U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#24", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 217U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#25", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 218U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#26", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 219U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#27", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 220U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#28", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 221U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#29", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 222U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#30", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 223U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#31", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 224U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#32", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 225U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#33", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 227U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#34", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 230U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#372", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 233U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#58", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 234U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#59", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 235U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#212", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 236U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 237U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "", 241U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 242U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#373", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 243U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#374", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 244U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 246U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#375", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 247U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#376", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 248U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#377", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 249U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathParseIconLocationW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 250U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathRemoveExtensionW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 251U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "shlwapi.PathRemoveArgsW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 252U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "api-ms-win-core-url-l1-1-0.PathIsURLW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 253U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#378", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 254U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 257U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 258U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "", 259U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 260U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 261U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 262U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 264U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 265U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 266U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 270U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 271U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 520U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#60", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 521U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#61", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 522U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#62", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 523U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#63", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 525U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#234", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 640U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#64", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 641U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#65", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 643U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#66", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 646U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#67", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 648U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#379", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 650U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "shlwapi.PathIsSameRootW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 651U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "", 653U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#68", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 660U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 681U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#428", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 683U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "", 684U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "", 690U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "", 691U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#216", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 700U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#380", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 702U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 703U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "SHLWAPI.#269", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "", 704U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "SHLWAPI.#270", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 707U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#69", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 708U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#70", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 711U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "", 712U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#71", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 713U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 714U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 715U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#191", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 719U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#478", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 720U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#72", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 721U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#73", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 722U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#236", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 723U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 724U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#381", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 725U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#74", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 726U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#75", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 731U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#479", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 732U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#480", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 733U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 740U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "", 744U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 745U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#382", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 748U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 749U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#76", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 751U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 752U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 753U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 754U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 755U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 756U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#77", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 757U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 758U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 759U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 760U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 761U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 762U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#383", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 763U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 764U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 765U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "", 766U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#385", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 767U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "", 777U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 778U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 779U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 781U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "", 782U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::DecompOracleVerified, 32, false },
    ExportDescriptor{ "", 786U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#237", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 787U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "", 788U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 789U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 790U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 791U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 792U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "", 810U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "", 811U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 812U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 813U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 814U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 11, true, "", "General", AbiSource::PdbCppOracleVerified, 44, false },
    ExportDescriptor{ "", 815U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 816U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 817U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::PdbCppOracleVerified, 24, false },
    ExportDescriptor{ "", 818U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::PdbCppOracleVerified, 28, false },
    ExportDescriptor{ "", 819U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbCppOracleVerified, 12, false },
    ExportDescriptor{ "", 820U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#249", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 821U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#250", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 822U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#251", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 823U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 824U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 825U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 826U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#252", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 827U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#253", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 828U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 829U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 830U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 831U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 832U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#387", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 833U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 834U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#254", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 835U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#255", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 836U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#256", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 837U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#257", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 838U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#258", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 839U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#259", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 840U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 841U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#424", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 842U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#425", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 843U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#386", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 844U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "", 845U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::DecompOracleVerified, 32, false },
    ExportDescriptor{ "", 847U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 848U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "", 849U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbCppOracleVerified, 8, false },
    ExportDescriptor{ "", 850U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 851U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 852U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#391", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 853U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 854U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#260", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 856U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#423", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 857U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#426", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 858U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#392", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 859U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 860U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 861U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#261", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 862U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "", 863U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#262", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 864U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 865U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 866U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 867U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#263", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 868U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#264", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 869U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#384", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 870U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbCppOracleVerified, 0, false },
    ExportDescriptor{ "", 871U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbCppOracleVerified, 0, false },
    ExportDescriptor{ "", 872U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#265", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 873U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 874U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 875U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 876U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 877U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 878U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "", 880U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "", 881U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 882U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "", 883U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "", 884U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 885U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 886U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 887U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "", 888U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 889U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#474", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 890U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#475", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 891U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 892U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#476", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 893U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 894U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "", 895U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 896U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "", 897U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 898U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "", 899U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "", 900U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 901U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbCppOracleVerified, 8, false },
    ExportDescriptor{ "", 902U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#473", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 903U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::DecompOracleVerified, 32, false },
    ExportDescriptor{ "", 904U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 905U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 906U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "", 907U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 909U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#477", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 910U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "", 911U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbCppOracleVerified, -1, false },
    ExportDescriptor{ "", 912U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 913U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "", 914U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbCppOracleVerified, -1, false },
    ExportDescriptor{ "", 915U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 916U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 922U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 923U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 924U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 927U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 928U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "", 930U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 932U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 933U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 938U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "", 939U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 940U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 943U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "", 944U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 945U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 946U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 947U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "", 948U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "", 949U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "", 950U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 951U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "", 952U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 953U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "", 970U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 971U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 972U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 2000U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "", 2001U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "", 2002U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "AppCompat_RunDLLW", 255U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "AssocCreateForClasses", 263U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "AssocElemCreateForKey", 267U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "AssocGetDetailsOfPropKey", 268U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CDefFolderMenu_Create2", 701U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "CIDLData_CreateFromIDArray", 83U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CStorageItem_GetValidatedStorageItemObject", 937U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CallFileCopyHook", 269U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "CheckEscapesW", 272U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CommandLineToArgvW", 273U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "Control_RunDLL", 274U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "Control_RunDLLA", 275U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "Control_RunDLLAsUserW", 276U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "Control_RunDLLW", 277U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CreateStorageItemFromPath_FullTrustCaller", 935U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CreateStorageItemFromPath_FullTrustCaller_ForPackage", 936U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CreateStorageItemFromPath_PartialTrustCaller", 920U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CreateStorageItemFromShellItem_FullTrustCaller", 921U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CreateStorageItemFromShellItem_FullTrustCaller_ForPackage", 925U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CreateStorageItemFromShellItem_FullTrustCaller_ForPackage_WithProcessHandle", 929U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CreateStorageItemFromShellItem_FullTrustCaller_UseImplicitFlagsAndPackage", 931U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "DAD_AutoScroll", 129U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DAD_DragEnterEx", 131U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DAD_DragEnterEx2", 22U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "DAD_DragLeave", 132U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "DAD_DragMove", 134U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DAD_SetDragImage", 136U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DAD_ShowDragImage", 137U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DllCanUnloadNow", 278U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "DllGetActivationFactory", 279U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DllGetClassObject", 280U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DllGetVersion", 281U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DllInstall", 282U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DllRegisterServer", 283U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "DllUnregisterServer", 284U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "DoEnvironmentSubstA", 285U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DoEnvironmentSubstW", 286U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DragAcceptFiles", 287U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DragFinish", 288U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DragQueryFile", 289U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "DragQueryFileA", 290U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "DragQueryFileAorW", 291U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "DragQueryFileW", 292U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "DragQueryPoint", 293U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DriveType", 64U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DuplicateIcon", 294U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ExtractAssociatedIconA", 295U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ExtractAssociatedIconExA", 296U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "ExtractAssociatedIconExW", 297U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "ExtractAssociatedIconW", 298U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ExtractIconA", 299U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ExtractIconEx", 300U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "ExtractIconExA", 301U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "ExtractIconExW", 302U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "ExtractIconW", 303U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "FindExecutableA", 304U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "FindExecutableW", 305U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "FreeIconList", 306U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "GetCurrentProcessExplicitAppUserModelID", 307U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "GetFileNameFromBrowse", 63U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "GetSystemPersistedStorageItemList", 919U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "ILAppendID", 154U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ILClone", 18U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ILCloneFirst", 19U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ILCombine", 25U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ILCreateFromPath", 157U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ILCreateFromPathA", 189U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ILCreateFromPathW", 190U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ILFindChild", 24U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ILFindLastID", 16U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ILFree", 155U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ILGetNext", 153U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ILGetSize", 152U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ILIsEqual", 21U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ILIsParent", 23U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ILLoadFromStreamEx", 846U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ILRemoveLastID", 17U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ILSaveToStream", 27U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "InitNetworkAddressControl", 308U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "InternalExtractIconListA", 309U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "InternalExtractIconListW", 310U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "IsDesktopExplorerProcess", 942U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "IsLFNDrive", 119U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "IsLFNDriveA", 41U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "IsLFNDriveW", 42U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "IsNetDrive", 66U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "IsProcessAnExplorer", 941U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "IsUserAnAdmin", 680U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "LaunchMSHelp_RunDLLW", 311U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "OpenAs_RunDLL", 81U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "OpenAs_RunDLLA", 125U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "OpenAs_RunDLLW", 133U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "OpenRegStream", 85U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "Options_RunDLL", 312U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "Options_RunDLLA", 313U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "Options_RunDLLW", 314U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "PathCleanupSpec", 171U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathGetShortPath", 92U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsExe", 43U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsSlowA", 240U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathIsSlowW", 239U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathMakeUniqueName", 47U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "PathQualify", 49U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathResolve", 51U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathYetAnotherMakeUniqueName", 75U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "PickIconDlg", 62U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "PifMgr_CloseProperties", 13U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PifMgr_GetProperties", 10U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "PifMgr_OpenProperties", 9U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "PifMgr_SetProperties", 11U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "PrepareDiscForBurnRunDllW", 135U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "PrintersGetCommand_RunDLL", 138U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "PrintersGetCommand_RunDLLA", 139U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "PrintersGetCommand_RunDLLW", 150U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "ReadCabinetState", 654U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RealDriveType", 524U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "RealShellExecuteA", 199U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "General", AbiSource::PdbCppOracleVerified, -1, false },
    ExportDescriptor{ "RealShellExecuteExA", 207U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "General", AbiSource::PdbCppOracleVerified, -1, false },
    ExportDescriptor{ "RealShellExecuteExW", 208U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "General", AbiSource::PdbCppOracleVerified, -1, false },
    ExportDescriptor{ "RealShellExecuteW", 226U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "General", AbiSource::PdbCppOracleVerified, -1, false },
    ExportDescriptor{ "RegenerateUserEnvironment", 315U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "RestartDialog", 59U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "RestartDialogEx", 730U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "RunAsNewUser_RunDLLW", 316U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHAddDefaultPropertiesByExt", 317U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHAddFromPropSheetExtArray", 167U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHAddToRecentDocs", 318U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHAlloc", 196U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHAppBarMessage", 319U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHAssocEnumHandlers", 320U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "SHAssocEnumHandlersForProtocolByApplication", 321U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHBindToFolderIDListParent", 322U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHBindToFolderIDListParentEx", 323U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHBindToObject", 324U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHBindToParent", 325U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHBrowseForFolder", 326U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHBrowseForFolderA", 327U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHBrowseForFolderW", 328U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHCLSIDFromString", 147U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHChangeNotification_Lock", 644U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHChangeNotification_Unlock", 645U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHChangeNotify", 329U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHChangeNotifyDeregister", 4U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHChangeNotifyRegister", 2U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHChangeNotifyRegisterThread", 330U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHChangeNotifySuspendResume", 331U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "SHCloneSpecialIDList", 89U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHCoCreateInstance", 102U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "api-ms-win-shell-shellcom-l1-1-0.SHCoCreateInstance", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHCoCreateInstanceWorker", 332U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "ext-ms-win-shell32-shellcom-l1-1-0.SHCoCreateInstanceWorker", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "SHCreateAssociationRegistration", 333U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHCreateCategoryEnum", 334U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "General", AbiSource::CrossDllOracleVerified, 44, false },
    ExportDescriptor{ "SHCreateDataObject", 335U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHCreateDefaultContextMenu", 336U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHCreateDefaultExtractIcon", 337U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHCreateDefaultPropertiesOp", 338U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHCreateDirectory", 165U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHCreateDirectoryExA", 339U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHCreateDirectoryExW", 340U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHCreateDrvExtIcon", 341U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHCreateFileExtractIconW", 743U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHCreateItemFromIDList", 342U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHCreateItemFromParsingName", 343U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHCreateItemFromRelativeName", 344U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHCreateItemInKnownFolder", 345U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHCreateItemWithParent", 346U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHCreateLocalServerRunDll", 347U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "SHCreateProcessAsUserW", 348U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHCreatePropSheetExtArray", 168U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHCreateQueryCancelAutoPlayMoniker", 349U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHCreateShellFolderView", 256U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHCreateShellFolderViewEx", 174U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHCreateShellItem", 350U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHCreateShellItemArray", 351U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHCreateShellItemArrayFromDataObject", 352U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHCreateShellItemArrayFromIDLists", 353U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHCreateShellItemArrayFromShellItem", 354U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHCreateStdEnumFmtEtc", 74U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHDefExtractIconA", 3U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHDefExtractIconW", 6U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHDestroyPropSheetExtArray", 169U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHDoDragDrop", 88U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHELL32_AddToBackIconTable", 355U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_AddToFrontIconTable", 356U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_AreAllItemsAvailable", 357U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_CCommonPlacesFolder_CreateInstance", 358U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_CDBurn_CloseSession", 359U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_CDBurn_DriveSupportedForDataBurn", 360U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_CDBurn_Erase", 361U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_CDBurn_GetCDInfo", 362U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_CDBurn_GetLiveFSDiscInfo", 363U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_CDBurn_GetStagingPathOrNormalPath", 364U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_CDBurn_GetTaskInfo", 365U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SHELL32_CDBurn_IsBlankDisc", 366U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_CDBurn_IsBlankDisc2", 367U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_CDBurn_IsLiveFS", 368U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_CDBurn_OnDeviceChange", 369U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_CDBurn_OnEject", 370U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_CDBurn_OnMediaChange", 371U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_CDefFolderMenu_Create2", 372U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "SHELL32_CDefFolderMenu_Create2Ex", 373U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "SHELL32_CDefFolderMenu_MergeMenu", 374U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_CDrivesContextMenu_Create", 375U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SHELL32_CDrivesDropTarget_Create", 376U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_CDrives_CreateSFVCB", 377U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_CFSDropTarget_CreateInstance", 378U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_CFSFolderCallback_Create", 379U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_CFillPropertiesTask_CreateInstance", 380U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_CLibraryDropTarget_CreateInstance", 381U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_CLocationContextMenu_Create", 382U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::RetiredStubOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_CLocationFolderUI_CreateInstance", 383U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_CMountPoint_DoAutorun", 384U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_CMountPoint_DoAutorunPrompt", 385U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_CMountPoint_IsAutoRunDriveAndEnabledByPolicy", 386U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_CMountPoint_ProcessAutoRunFile", 387U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_CMountPoint_WantAutorunUI", 388U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_CMountPoint_WantAutorunUIGetReady", 389U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_CNetFolderUI_CreateInstance", 390U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_CPL_CategoryIdArrayFromVariant", 391U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_CPL_IsLegacyCanonicalNameListedUnderKey", 392U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_CPL_ModifyWowDisplayName", 393U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_CRecentDocsContextMenu_CreateInstance", 394U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_CTransferConfirmation_CreateInstance", 395U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_CallFileCopyHooks", 396U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "SHELL32_CanDisplayWin8CopyDialog", 397U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "SHELL32_CloseAutoplayPrompt", 398U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_CommandLineFromMsiDescriptor", 399U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_CopySecondaryTiles", 400U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_CreateConfirmationInterrupt", 401U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_CreateConflictInterrupt", 402U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SHELL32_CreateDefaultOperationDataProvider", 403U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_CreateFileFolderContextMenu", 404U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SHELL32_CreateLinkInfoW", 405U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_CreateQosRecorder", 406U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_CreateSharePointView", 407U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_Create_IEnumUICommand", 408U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_DestroyLinkInfo", 409U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_EncryptDirectory", 410U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_EncryptedFileKeyInfo", 411U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_EnumCommonTasks", 412U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_FreeEncryptedFileKeyInfo", 413U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_GenerateAppID", 414U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_GetAppIDRoot", 415U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_GetCommandProviderForFolderType", 416U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_GetDPIAdjustedLogicalSize", 417U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_GetDiskCleanupPath", 418U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_GetFileNameFromBrowse", 419U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "SHELL32_GetIconOverlayManager", 420U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_GetLinkInfoData", 421U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_GetRatingBucket", 422U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_GetSqmableFileName", 423U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_GetThumbnailAdornerFromFactory", 424U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_GetThumbnailAdornerFromFactory2", 425U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_HandleUnrecognizedFileSystem", 426U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_IconCacheCreate", 427U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "SHELL32_IconCacheDestroy", 428U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_IconCacheHandleAssociationChanged", 429U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "SHELL32_IconCacheRestore", 430U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_IconCache_AboutToExtractIcons", 431U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "SHELL32_IconCache_DoneExtractingIcons", 432U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "SHELL32_IconCache_ExpandEnvAndSearchPath", 433U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_IconCache_RememberRecentlyExtractedIconsW", 434U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SHELL32_IconOverlayManagerInit", 435U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "SHELL32_IsGetKeyboardLayoutPresent", 436U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "SHELL32_IsSystemUpgradeInProgress", 437U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "SHELL32_IsValidLinkInfo", 438U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_LegacyEnumSpecialTasksByType", 439U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_LegacyEnumTasks", 440U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_LookupBackIconIndex", 441U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_LookupFrontIconIndex", 442U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_NormalizeRating", 443U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_NotifyLinkTrackingServiceOfMove", 444U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_PifMgr_CloseProperties", 445U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_PifMgr_GetProperties", 446U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "SHELL32_PifMgr_OpenProperties", 447U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_PifMgr_SetProperties", 448U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "SHELL32_Printers_CreateBindInfo", 449U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SHELL32_Printjob_GetPidl", 450U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_PurgeSystemIcon", 451U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_RefreshOverlayImages", 452U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "SHELL32_RegenerateUserEnvironment", 453U, ExportKind::Function, DocStatus::Undocumented, 26340U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, -1, false },
    ExportDescriptor{ "SHELL32_ResolveLinkInfoW", 454U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SHELL32_SHAddSparseIcon", 455U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_SHCreateByValueOperationInterrupt", 456U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_SHCreateDefaultContextMenu", 457U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_SHCreateLocalServer", 458U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_SHCreateShellFolderView", 459U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_SHDuplicateEncryptionInfoFile", 460U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SHELL32_SHEncryptFile", 461U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_SHFormatDriveAsync", 462U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_SHGetThreadUndoManager", 463U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_SHGetUserNameW", 464U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_SHIsVirtualDevice", 465U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_SHLaunchPropSheet", 466U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_SHLogILFromFSIL", 467U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_SHOpenWithDialog", 468U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHELL32_SHStartNetConnectionDialogW", 469U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_SHUICommandFromGUID", 470U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_SendToMenu_InvokeTargetedCommand", 471U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_SendToMenu_VerifyTargetedCommand", 472U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "SHELL32_ShowHideIconOnlyOnDesktop", 473U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_SimpleRatingToFilterCondition", 474U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_StampIconForFile", 475U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_SuspendUndo", 476U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "SHELL32_TryVirtualDiscImageDriveEject", 477U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHELL32_VerifySaferTrust", 478U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHEmptyRecycleBinA", 479U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHEmptyRecycleBinW", 480U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHEnableServiceObject", 481U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHEnumerateUnreadMailAccountsW", 482U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHEvaluateSystemCommandTemplate", 483U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHExecuteErrorMessageBox", 484U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SHExtractIconsW", 485U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "SHFileOperation", 486U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHFileOperationA", 487U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHFileOperationW", 488U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHFindFiles", 90U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHFind_InitMenuPopup", 149U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHFlushSFCache", 526U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "SHFormatDrive", 489U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHFree", 195U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHFreeNameMappings", 490U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHGetAttributesFromDataObject", 750U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHGetDataFromIDListA", 491U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHGetDataFromIDListW", 492U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHGetDesktopFolder", 493U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHGetDiskFreeSpaceA", 494U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHGetDiskFreeSpaceExA", 495U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHGetDiskFreeSpaceExW", 496U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHGetDriveMedia", 497U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHGetFileInfo", 498U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SHGetFileInfoA", 499U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHGetFileInfoW", 500U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHGetFolderLocation", 501U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHGetFolderPathA", 502U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SHGetFolderPathAndSubDirA", 503U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHGetFolderPathAndSubDirW", 504U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHGetFolderPathEx", 505U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SHGetFolderPathW", 506U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SHGetIDListFromObject", 507U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHGetIconOverlayIndexA", 508U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHGetIconOverlayIndexW", 509U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHGetImageList", 727U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHGetInstanceExplorer", 510U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHGetItemFromDataObject", 511U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHGetItemFromObject", 512U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHGetKnownFolderIDList", 513U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHGetKnownFolderItem", 514U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHGetKnownFolderPath", 515U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHGetLocalizedName", 516U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHGetMalloc", 517U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHGetNameFromIDList", 518U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHGetNewLinkInfo", 519U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SHGetNewLinkInfoA", 179U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHGetNewLinkInfoW", 180U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHGetPathFromIDList", 527U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHGetPathFromIDListA", 528U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHGetPathFromIDListEx", 529U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHGetPathFromIDListW", 530U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHGetPropertyStoreForWindow", 531U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHGetPropertyStoreFromIDList", 532U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHGetPropertyStoreFromParsingName", 533U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHGetRealIDL", 98U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHGetSetFolderCustomSettings", 709U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHGetSetSettings", 68U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHGetSettings", 534U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHGetSpecialFolderLocation", 535U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHGetSpecialFolderPathA", 536U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHGetSpecialFolderPathW", 537U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHGetStockIconInfo", 538U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHGetTemporaryPropertyForItem", 539U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHGetUnreadMailCountW", 540U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHHandleUpdateImage", 193U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHHelpShortcuts_RunDLL", 228U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "SHHelpShortcuts_RunDLLA", 229U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "SHHelpShortcuts_RunDLLW", 238U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbCppOracleVerified, 16, false },
    ExportDescriptor{ "SHILCreateFromPath", 28U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHInvokePrinterCommandA", 541U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHInvokePrinterCommandW", 542U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHIsFileAvailableOffline", 543U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHLimitInputEdit", 747U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHLoadInProc", 544U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHLoadNonloadedIconOverlayIdentifiers", 545U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "SHMapPIDLToSystemImageListIndex", 77U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHMultiFileProperties", 716U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHObjectProperties", 178U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHOpenFolderAndSelectItems", 546U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHOpenOrGetFolderView", 547U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHOpenPropSheetW", 80U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SHOpenWithDialog", 548U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHParseDisplayName", 549U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHPathPrepareForWriteA", 550U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHPathPrepareForWriteW", 551U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHPropStgCreate", 685U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "SHPropStgReadMultiple", 688U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHPropStgWriteMultiple", 689U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHQueryRecycleBinA", 552U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHQueryRecycleBinW", 553U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHQueryUserNotificationState", 554U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHRemoveLocalizedName", 555U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHReplaceFromPropSheetExtArray", 170U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHResolveLibrary", 556U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHRestricted", 100U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHSetDefaultProperties", 557U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHSetFolderPathA", 231U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHSetFolderPathW", 232U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHSetInstanceExplorer", 176U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHSetKnownFolderPath", 558U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHSetLocalizedName", 559U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHSetTemporaryPropertyForItem", 560U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHSetUnreadMailCountW", 561U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHShellFolderView_Message", 73U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHShowManageLibraryUI", 562U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "SHSimpleIDListFromPath", 162U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHStartNetConnectionDialogW", 14U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHTestTokenMembership", 245U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHUpdateImageA", 191U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHUpdateImageW", 192U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHUpdateRecycleBinIcon", 563U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "SHValidateUNC", 173U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SetCurrentProcessExplicitAppUserModelID", 564U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SheChangeDirA", 565U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SheChangeDirExW", 566U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SheGetDirA", 567U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SheSetCurDrive", 568U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "ShellAboutA", 569U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "ShellAboutW", 570U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "ShellExec_RunDLL", 571U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "ShellExec_RunDLLA", 572U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "ShellExec_RunDLLW", 573U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "ShellExecuteA", 574U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "ShellExecuteEx", 575U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "ShellExecuteExA", 576U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ShellExecuteExW", 577U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ShellExecuteW", 578U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "ShellHookProc", 579U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "ShellMessageBoxA", 183U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "shlwapi.ShellMessageBoxA", "General", AbiSource::ManualOracleVerified, 0, true },
    ExportDescriptor{ "ShellMessageBoxW", 182U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 5, true, "shlwapi.ShellMessageBoxW", "General", AbiSource::ManualOracleVerified, 0, true },
    ExportDescriptor{ "Shell_GetCachedImageIndex", 72U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "Shell_GetCachedImageIndexA", 580U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "Shell_GetCachedImageIndexW", 581U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "Shell_GetImageLists", 71U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "Shell_MergeMenus", 67U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "Shell_NotifyIcon", 582U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "Shell_NotifyIconA", 583U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "Shell_NotifyIconGetRect", 584U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "Shell_NotifyIconW", 585U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SignalFileOpen", 103U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "StateRepoNewMenuCache_EnsureCacheAsync", 586U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "StateRepoNewMenuCache_RebuildCacheAsync", 587U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "StgMakeUniqueName", 682U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "StrChrA", 588U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrChrIA", 589U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrChrIW", 590U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrChrW", 591U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrCmpNA", 592U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrCmpNIA", 593U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrCmpNIW", 594U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrCmpNW", 595U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrNCmpA", 596U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "StrNCmpIA", 597U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "StrNCmpIW", 598U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "StrNCmpW", 599U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "StrRChrA", 600U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrRChrIA", 601U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrRChrIW", 602U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrRChrW", 603U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrRStrA", 604U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "StrRStrIA", 605U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrRStrIW", 606U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrRStrW", 607U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "StrStrA", 608U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrStrIA", 609U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrStrIW", 610U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrStrW", 611U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "UsersLibrariesFolderUI_CreateInstance", 612U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "WOWShellExecute", 613U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "WaitForExplorerRestartW", 614U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "Win32DeleteFile", 164U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "WriteCabinetState", 652U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
}};

/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#35); intentionally absent from live runtime. (ord=5 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#35)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_5Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 5U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#192); intentionally absent from live runtime. (ord=7 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#192)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_7Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 7U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#193); intentionally absent from live runtime. (ord=8 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#193)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_8Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 8U);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=12 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_12 = std::int32_t(CBNT_WINAPI*)(HWND window, const char* ansiText, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_12, LoadError> ResolveOrdinal_12() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_12>(s_cache, ModuleName, 12U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_12(HWND window, const char* ansiText, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_12();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, ansiText, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=15 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_15 = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, wchar_t* buffer);
[[nodiscard]] inline std::expected<TFnOrdinal_15, LoadError> ResolveOrdinal_15() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_15>(s_cache, ModuleName, 15U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_15(const void* inputBuffer, wchar_t* buffer) noexcept
{
    const auto fn = ResolveOrdinal_15();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, buffer);
}
/// @brief Cross-DLL semantic thunk matching ILClone (exact x86_bytes=4). (ord=20 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_20 = void*(CBNT_WINAPI*)(const void* pidl);
[[nodiscard]] inline std::expected<TFnOrdinal_20, LoadError> ResolveOrdinal_20() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_20>(s_cache, ModuleName, 20U);
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeOrdinal_20(const void* pidl) noexcept
{
    const auto fn = ResolveOrdinal_20();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#36); intentionally absent from live runtime. (ord=26 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#36)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_26Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 26U);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=29 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_29 = std::int32_t(CBNT_WINAPI*)(const char* ansiText);
[[nodiscard]] inline std::expected<TFnOrdinal_29, LoadError> ResolveOrdinal_29() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_29>(s_cache, ModuleName, 29U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_29(const char* ansiText) noexcept
{
    const auto fn = ResolveOrdinal_29();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiText);
}
/// @brief Dynamic wrapper for `Ordinal #30` (ord=30 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=shlwapi.PathBuildRootW).
using TFnOrdinal_30 = wchar_t*(CBNT_WINAPI*)(wchar_t* pszRoot, std::int32_t iDrive);
[[nodiscard]] inline std::expected<TFnOrdinal_30, LoadError> ResolveOrdinal_30() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_30>(s_cache, ModuleName, 30U);
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeOrdinal_30(wchar_t* pszRoot, std::int32_t iDrive) noexcept
{
    const auto fn = ResolveOrdinal_30();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszRoot, iDrive);
}
/// @brief Dynamic wrapper for `Ordinal #31` (ord=31 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathFindExtensionW).
using TFnOrdinal_31 = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_31, LoadError> ResolveOrdinal_31() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_31>(s_cache, ModuleName, 31U);
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeOrdinal_31(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_31();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `Ordinal #32` (ord=32 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathAddBackslashW).
using TFnOrdinal_32 = wchar_t*(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_32, LoadError> ResolveOrdinal_32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_32>(s_cache, ModuleName, 32U);
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeOrdinal_32(wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `Ordinal #33` (ord=33 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathRemoveBlanksW).
using TFnOrdinal_33 = void(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_33, LoadError> ResolveOrdinal_33() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_33>(s_cache, ModuleName, 33U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_33(wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_33();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszPath);
    return {};
}
/// @brief Dynamic wrapper for `Ordinal #34` (ord=34 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathFindFileNameW).
using TFnOrdinal_34 = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_34, LoadError> ResolveOrdinal_34() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_34>(s_cache, ModuleName, 34U);
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeOrdinal_34(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_34();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=35 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_35 = std::int32_t(CBNT_WINAPI*)(char* ansiBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_35, LoadError> ResolveOrdinal_35() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_35>(s_cache, ModuleName, 35U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_35(char* ansiBuffer) noexcept
{
    const auto fn = ResolveOrdinal_35();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiBuffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=36 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_36 = std::int32_t(CBNT_WINAPI*)(char* ansiBuffer, const char* ansiText);
[[nodiscard]] inline std::expected<TFnOrdinal_36, LoadError> ResolveOrdinal_36() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_36>(s_cache, ModuleName, 36U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_36(char* ansiBuffer, const char* ansiText) noexcept
{
    const auto fn = ResolveOrdinal_36();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiBuffer, ansiText);
}
/// @brief Dynamic wrapper for `Ordinal #37` (ord=37 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=shlwapi.PathCombineW).
using TFnOrdinal_37 = wchar_t*(CBNT_WINAPI*)(wchar_t* pszDest, const wchar_t* pszDir, const wchar_t* pszFile);
[[nodiscard]] inline std::expected<TFnOrdinal_37, LoadError> ResolveOrdinal_37() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_37>(s_cache, ModuleName, 37U);
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeOrdinal_37(wchar_t* pszDest, const wchar_t* pszDir, const wchar_t* pszFile) noexcept
{
    const auto fn = ResolveOrdinal_37();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDest, pszDir, pszFile);
}
/// @brief Dynamic wrapper for `Ordinal #38` (ord=38 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathStripPathW).
using TFnOrdinal_38 = void(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_38, LoadError> ResolveOrdinal_38() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_38>(s_cache, ModuleName, 38U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_38(wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_38();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszPath);
    return {};
}
/// @brief Dynamic wrapper for `Ordinal #39` (ord=39 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathIsUNCW).
using TFnOrdinal_39 = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_39, LoadError> ResolveOrdinal_39() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_39>(s_cache, ModuleName, 39U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_39(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_39();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `Ordinal #40` (ord=40 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathIsRelativeW).
using TFnOrdinal_40 = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_40, LoadError> ResolveOrdinal_40() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_40>(s_cache, ModuleName, 40U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_40(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_40();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=44 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_44 = std::uintptr_t(CBNT_WINAPI*)(HWND window, HINSTANCE instance, std::uint16_t* outputWords, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_44, LoadError> ResolveOrdinal_44() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_44>(s_cache, ModuleName, 44U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_44(HWND window, HINSTANCE instance, std::uint16_t* outputWords, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_44();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, instance, outputWords, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=45 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_45 = std::uintptr_t(CBNT_WINAPI*)(wchar_t* buffer);
[[nodiscard]] inline std::expected<TFnOrdinal_45, LoadError> ResolveOrdinal_45() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_45>(s_cache, ModuleName, 45U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_45(wchar_t* buffer) noexcept
{
    const auto fn = ResolveOrdinal_45();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer);
}
/// @brief Dynamic wrapper for `Ordinal #46` (ord=46 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=shlwapi.PathMatchSpecW).
using TFnOrdinal_46 = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszFile, const wchar_t* pszSpec);
[[nodiscard]] inline std::expected<TFnOrdinal_46, LoadError> ResolveOrdinal_46() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_46>(s_cache, ModuleName, 46U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_46(const wchar_t* pszFile, const wchar_t* pszSpec) noexcept
{
    const auto fn = ResolveOrdinal_46();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFile, pszSpec);
}
/// @brief Dynamic wrapper for `Ordinal #48` (ord=48 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=shlwapi.PathSetDlgItemPathW).
using TFnOrdinal_48 = void(CBNT_WINAPI*)(HWND hDlg, std::int32_t id, const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_48, LoadError> ResolveOrdinal_48() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_48>(s_cache, ModuleName, 48U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_48(HWND hDlg, std::int32_t id, const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_48();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hDlg, id, pszPath);
    return {};
}
/// @brief Dynamic wrapper for `Ordinal #50` (ord=50 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathStripToRootW).
using TFnOrdinal_50 = std::int32_t(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_50, LoadError> ResolveOrdinal_50() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_50>(s_cache, ModuleName, 50U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_50(wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_50();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `Ordinal #52` (ord=52 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathGetArgsW).
using TFnOrdinal_52 = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_52, LoadError> ResolveOrdinal_52() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_52>(s_cache, ModuleName, 52U);
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeOrdinal_52(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_52();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#388); intentionally absent from live runtime. (ord=53 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#388)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_53Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 53U);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=54 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_54 = std::uintptr_t(CBNT_WINAPI*)(HWND window);
[[nodiscard]] inline std::expected<TFnOrdinal_54, LoadError> ResolveOrdinal_54() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_54>(s_cache, ModuleName, 54U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_54(HWND window) noexcept
{
    const auto fn = ResolveOrdinal_54();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window);
}
/// @brief Dynamic wrapper for `Ordinal #55` (ord=55 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathQuoteSpacesW).
using TFnOrdinal_55 = std::int32_t(CBNT_WINAPI*)(wchar_t* str);
[[nodiscard]] inline std::expected<TFnOrdinal_55, LoadError> ResolveOrdinal_55() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_55>(s_cache, ModuleName, 55U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_55(wchar_t* str) noexcept
{
    const auto fn = ResolveOrdinal_55();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str);
}
/// @brief Dynamic wrapper for `Ordinal #56` (ord=56 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathUnquoteSpacesW).
using TFnOrdinal_56 = std::int32_t(CBNT_WINAPI*)(wchar_t* str);
[[nodiscard]] inline std::expected<TFnOrdinal_56, LoadError> ResolveOrdinal_56() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_56>(s_cache, ModuleName, 56U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_56(wchar_t* str) noexcept
{
    const auto fn = ResolveOrdinal_56();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str);
}
/// @brief Dynamic wrapper for `Ordinal #57` (ord=57 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathGetDriveNumberW).
using TFnOrdinal_57 = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_57, LoadError> ResolveOrdinal_57() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_57>(s_cache, ModuleName, 57U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_57(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_57();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=58 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_58 = std::int32_t(CBNT_WINAPI*)(std::uint16_t* outputWords, std::int32_t value, std::uint16_t* outputWords2, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnOrdinal_58, LoadError> ResolveOrdinal_58() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_58>(s_cache, ModuleName, 58U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_58(std::uint16_t* outputWords, std::int32_t value, std::uint16_t* outputWords2, std::int32_t value2) noexcept
{
    const auto fn = ResolveOrdinal_58();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputWords, value, outputWords2, value2);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=60 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_60 = std::uintptr_t(CBNT_WINAPI*)(HWND window, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_60, LoadError> ResolveOrdinal_60() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_60>(s_cache, ModuleName, 60U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_60(HWND window, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_60();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=61 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_61 = std::uintptr_t(CBNT_WINAPI*)(HWND window, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_61, LoadError> ResolveOrdinal_61() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_61>(s_cache, ModuleName, 61U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_61(HWND window, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_61();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, contextValue, contextValue2, contextValue22, contextValue3, value);
}
/// @brief RSDS shell32.pdb InvalidateDriveType (4B stdcall). (ord=65 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_65 = void(CBNT_WINAPI*)(std::int32_t driveIndex);
[[nodiscard]] inline std::expected<TFnOrdinal_65, LoadError> ResolveOrdinal_65() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_65>(s_cache, ModuleName, 65U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_65(std::int32_t driveIndex) noexcept
{
    const auto fn = ResolveOrdinal_65();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(driveIndex);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=69 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_69 = std::uintptr_t(CBNT_WINAPI*)(HGLOBAL item, std::uint32_t flags, HLOCAL item2, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnOrdinal_69, LoadError> ResolveOrdinal_69() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_69>(s_cache, ModuleName, 69U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_69(HGLOBAL item, std::uint32_t flags, HLOCAL item2, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveOrdinal_69();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(item, flags, item2, flags2);
}
/// @brief RSDS shell32.pdb SHCreateDefClassObject (20B stdcall). (ord=70 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_70 = std::int32_t(CBNT_WINAPI*)(const GUID* iid, void** outObject, void* callback, std::uint32_t* refCount, const GUID* riidInstance);
[[nodiscard]] inline std::expected<TFnOrdinal_70, LoadError> ResolveOrdinal_70() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_70>(s_cache, ModuleName, 70U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_70(const GUID* iid, void** outObject, void* callback, std::uint32_t* refCount, const GUID* riidInstance) noexcept
{
    const auto fn = ResolveOrdinal_70();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iid, outObject, callback, refCount, riidInstance);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=76 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_76 = std::uintptr_t(CBNT_WINAPI*)(HGLOBAL item, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_76, LoadError> ResolveOrdinal_76() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_76>(s_cache, ModuleName, 76U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_76(HGLOBAL item, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_76();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(item, contextValue);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#37); intentionally absent from live runtime. (ord=78 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#37)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_78Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 78U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#38); intentionally absent from live runtime. (ord=79 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#38)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_79Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 79U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#39); intentionally absent from live runtime. (ord=82 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#39)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_82Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 82U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#40); intentionally absent from live runtime. (ord=84 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#40)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_84Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 84U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#41); intentionally absent from live runtime. (ord=86 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#41)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_86Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 86U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#42); intentionally absent from live runtime. (ord=87 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#42)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_87Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 87U);
}
/// @brief RSDS shell32.pdb SHFindComputer (8B stdcall). (ord=91 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_91 = std::int32_t(CBNT_WINAPI*)(const void* pidlFolder, const void* pidlSaveFile);
[[nodiscard]] inline std::expected<TFnOrdinal_91, LoadError> ResolveOrdinal_91() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_91>(s_cache, ModuleName, 91U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_91(const void* pidlFolder, const void* pidlSaveFile) noexcept
{
    const auto fn = ResolveOrdinal_91();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidlFolder, pidlSaveFile);
}
/// @brief Retired Windows shell sentinel forwarder (shcore.Win32CreateDirectory); intentionally absent from live runtime. (ord=93 | minBuild=26100 | abi=retired_forwarder | fwd=shcore.Win32CreateDirectory)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_93Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 93U);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=94 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_94 = std::int32_t(CBNT_WINAPI*)(const wchar_t* text);
[[nodiscard]] inline std::expected<TFnOrdinal_94, LoadError> ResolveOrdinal_94() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_94>(s_cache, ModuleName, 94U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_94(const wchar_t* text) noexcept
{
    const auto fn = ResolveOrdinal_94();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=95 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_95 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_95, LoadError> ResolveOrdinal_95() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_95>(s_cache, ModuleName, 95U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_95(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_95();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#43); intentionally absent from live runtime. (ord=96 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#43)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_96Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 96U);
}
/// @brief ICF-folded constant-return/no-op stub verified by SysWOW64 ret 12 & Build 26340 body. (ord=97 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_97 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnOrdinal_97, LoadError> ResolveOrdinal_97() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_97>(s_cache, ModuleName, 97U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_97(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveOrdinal_97();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=99 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_99 = void(CBNT_WINAPI*)(HWND window, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_99, LoadError> ResolveOrdinal_99() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_99>(s_cache, ModuleName, 99U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_99(HWND window, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_99();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(window, value);
    return {};
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#1); intentionally absent from live runtime. (ord=101 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#1)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_101Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 101U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#2); intentionally absent from live runtime. (ord=104 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#2)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_104Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 104U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#3); intentionally absent from live runtime. (ord=105 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#3)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_105Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 105U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#4); intentionally absent from live runtime. (ord=106 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#4)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_106Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 106U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#5); intentionally absent from live runtime. (ord=107 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#5)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_107Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 107U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#6); intentionally absent from live runtime. (ord=108 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#6)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_108Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 108U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#7); intentionally absent from live runtime. (ord=109 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#7)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_109Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 109U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#8); intentionally absent from live runtime. (ord=110 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#8)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_110Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 110U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#9); intentionally absent from live runtime. (ord=111 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#9)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_111Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 111U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#10); intentionally absent from live runtime. (ord=112 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#10)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_112Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 112U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#11); intentionally absent from live runtime. (ord=113 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#11)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_113Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 113U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#12); intentionally absent from live runtime. (ord=114 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#12)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_114Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 114U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#13); intentionally absent from live runtime. (ord=115 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#13)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_115Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 115U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#14); intentionally absent from live runtime. (ord=116 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#14)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_116Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 116U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#15); intentionally absent from live runtime. (ord=117 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#15)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_117Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 117U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#16); intentionally absent from live runtime. (ord=118 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#16)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_118Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 118U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#17); intentionally absent from live runtime. (ord=120 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#17)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_120Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 120U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#44); intentionally absent from live runtime. (ord=121 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#44)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_121Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 121U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#45); intentionally absent from live runtime. (ord=122 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#45)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_122Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 122U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#46); intentionally absent from live runtime. (ord=123 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#46)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_123Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 123U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#18); intentionally absent from live runtime. (ord=124 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#18)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_124Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 124U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#47); intentionally absent from live runtime. (ord=126 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#47)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_126Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 126U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#371); intentionally absent from live runtime. (ord=127 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#371)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_127Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 127U);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=128 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_128 = std::int32_t(CBNT_WINAPI*)(const GUID* inputBuffer, const GUID* inputBuffer2, void** context);
[[nodiscard]] inline std::expected<TFnOrdinal_128, LoadError> ResolveOrdinal_128() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_128>(s_cache, ModuleName, 128U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_128(const GUID* inputBuffer, const GUID* inputBuffer2, void** context) noexcept
{
    const auto fn = ResolveOrdinal_128();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBuffer2, context);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#48); intentionally absent from live runtime. (ord=130 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#48)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_130Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 130U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#19); intentionally absent from live runtime. (ord=140 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#19)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_140Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 140U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#20); intentionally absent from live runtime. (ord=141 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#20)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_141Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 141U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#21); intentionally absent from live runtime. (ord=142 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#21)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_142Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 142U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#22); intentionally absent from live runtime. (ord=143 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#22)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_143Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 143U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#23); intentionally absent from live runtime. (ord=144 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#23)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_144Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 144U);
}
/// @brief Dynamic wrapper for `Ordinal #145` (ord=145 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=shlwapi.PathFindOnPathW).
using TFnOrdinal_145 = std::int32_t(CBNT_WINAPI*)(wchar_t* pszPath, void* ppszOtherDirs);
[[nodiscard]] inline std::expected<TFnOrdinal_145, LoadError> ResolveOrdinal_145() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_145>(s_cache, ModuleName, 145U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_145(wchar_t* pszPath, void* ppszOtherDirs) noexcept
{
    const auto fn = ResolveOrdinal_145();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, ppszOtherDirs);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#49); intentionally absent from live runtime. (ord=146 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#49)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_146Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 146U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#50); intentionally absent from live runtime. (ord=148 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#50)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_148Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 148U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#51); intentionally absent from live runtime. (ord=151 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#51)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_151Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 151U);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=156 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_156 = void(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_156, LoadError> ResolveOrdinal_156() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_156>(s_cache, ModuleName, 156U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_156(void* context) noexcept
{
    const auto fn = ResolveOrdinal_156();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#389); intentionally absent from live runtime. (ord=158 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#389)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_158Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 158U);
}
/// @brief Dynamic wrapper for `Ordinal #159` (ord=159 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathIsDirectoryW).
using TFnOrdinal_159 = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_159, LoadError> ResolveOrdinal_159() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_159>(s_cache, ModuleName, 159U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_159(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_159();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=160 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_160 = std::uint32_t(CBNT_WINAPI*)(HWND window, std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_160, LoadError> ResolveOrdinal_160() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_160>(s_cache, ModuleName, 160U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_160(HWND window, std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_160();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, contextValue, value);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#214); intentionally absent from live runtime. (ord=161 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#214)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_161Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 161U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#52); intentionally absent from live runtime. (ord=163 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#52)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_163Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 163U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#53); intentionally absent from live runtime. (ord=166 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#53)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_166Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 166U);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=172 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_172 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3, std::uintptr_t contextValue4);
[[nodiscard]] inline std::expected<TFnOrdinal_172, LoadError> ResolveOrdinal_172() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_172>(s_cache, ModuleName, 172U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_172(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3, std::uintptr_t contextValue4) noexcept
{
    const auto fn = ResolveOrdinal_172();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue22, contextValue3, contextValue4);
}
/// @brief Cross-DLL semantic thunk matching SHGetSpecialFolderPathW (exact x86_bytes=16). (ord=175 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_175 = std::int32_t(CBNT_WINAPI*)(HWND hwnd, wchar_t* pszPath, std::int32_t csidl, std::int32_t fCreate);
[[nodiscard]] inline std::expected<TFnOrdinal_175, LoadError> ResolveOrdinal_175() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_175>(s_cache, ModuleName, 175U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_175(HWND hwnd, wchar_t* pszPath, std::int32_t csidl, std::int32_t fCreate) noexcept
{
    const auto fn = ResolveOrdinal_175();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszPath, csidl, fCreate);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#54); intentionally absent from live runtime. (ord=177 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#54)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_177Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 177U);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=181 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_181 = std::uintptr_t(CBNT_WINAPI*)(HWND window, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_181, LoadError> ResolveOrdinal_181() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_181>(s_cache, ModuleName, 181U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_181(HWND window, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_181();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, value);
}
/// @brief RSDS shell32.pdb ArrangeWindows (20B stdcall). (ord=184 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_184 = std::uint16_t(CBNT_WINAPI*)(HWND parentWindow, std::uint32_t flags, const void* rect, std::uint32_t windowCount, const HWND* windows);
[[nodiscard]] inline std::expected<TFnOrdinal_184, LoadError> ResolveOrdinal_184() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_184>(s_cache, ModuleName, 184U);
}
[[nodiscard]] inline std::expected<std::uint16_t, LoadError> InvokeOrdinal_184(HWND parentWindow, std::uint32_t flags, const void* rect, std::uint32_t windowCount, const HWND* windows) noexcept
{
    const auto fn = ResolveOrdinal_184();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parentWindow, flags, rect, windowCount, windows);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#390); intentionally absent from live runtime. (ord=185 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#390)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_185Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 185U);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=186 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_186 = std::int32_t(CBNT_WINAPI*)(void* context, const void* inputBuffer, wchar_t* buffer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_186, LoadError> ResolveOrdinal_186() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_186>(s_cache, ModuleName, 186U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_186(void* context, const void* inputBuffer, wchar_t* buffer, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_186();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputBuffer, buffer, value);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#235); intentionally absent from live runtime. (ord=187 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#235)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_187Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 187U);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=188 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_188 = void(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_188, LoadError> ResolveOrdinal_188() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_188>(s_cache, ModuleName, 188U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_188(std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_188();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(value);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=194 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_194 = void*(CBNT_WINAPI*)(HKEY key, const wchar_t* text, std::uint32_t flags, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_194, LoadError> ResolveOrdinal_194() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_194>(s_cache, ModuleName, 194U);
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeOrdinal_194(HKEY key, const wchar_t* text, std::uint32_t flags, void* context) noexcept
{
    const auto fn = ResolveOrdinal_194();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, text, flags, context);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#55); intentionally absent from live runtime. (ord=197 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#55)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_197Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 197U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#56); intentionally absent from live runtime. (ord=198 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#56)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_198Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 198U);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=200 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_200 = void*(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_200, LoadError> ResolveOrdinal_200() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_200>(s_cache, ModuleName, 200U);
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeOrdinal_200(void* context) noexcept
{
    const auto fn = ResolveOrdinal_200();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=201 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_201 = std::uintptr_t(CBNT_WINAPI*)(HWND* outWindow);
[[nodiscard]] inline std::expected<TFnOrdinal_201, LoadError> ResolveOrdinal_201() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_201>(s_cache, ModuleName, 201U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_201(HWND* outWindow) noexcept
{
    const auto fn = ResolveOrdinal_201();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outWindow);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#57); intentionally absent from live runtime. (ord=202 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#57)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_202Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 202U);
}
/// @brief Thunk resolved to AddCommasExportW (exact x86_bytes=8, Rule-0). (ord=203 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_203 = char*(CBNT_WINAPI*)(std::uint32_t flags, char* ansiBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_203, LoadError> ResolveOrdinal_203() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_203>(s_cache, ModuleName, 203U);
}
[[nodiscard]] inline std::expected<char*, LoadError> InvokeOrdinal_203(std::uint32_t flags, char* ansiBuffer) noexcept
{
    const auto fn = ResolveOrdinal_203();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, ansiBuffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=204 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_204 = wchar_t*(CBNT_WINAPI*)(std::uintptr_t contextValue, wchar_t* buffer);
[[nodiscard]] inline std::expected<TFnOrdinal_204, LoadError> ResolveOrdinal_204() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_204>(s_cache, ModuleName, 204U);
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeOrdinal_204(std::uintptr_t contextValue, wchar_t* buffer) noexcept
{
    const auto fn = ResolveOrdinal_204();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, buffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=205 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_205 = void(CBNT_WINAPI*)(const wchar_t* text, void* context, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_205, LoadError> ResolveOrdinal_205() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_205>(s_cache, ModuleName, 205U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_205(const wchar_t* text, void* context, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_205();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(text, context, context2);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=206 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_206 = std::uintptr_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_206, LoadError> ResolveOrdinal_206() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_206>(s_cache, ModuleName, 206U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_206(void* context) noexcept
{
    const auto fn = ResolveOrdinal_206();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief RSDS shell32.pdb Int64ToString (28B stdcall with 8B int64_t value). (ord=209 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_209 = std::int32_t(CBNT_WINAPI*)(std::int64_t value, wchar_t* buffer, std::uint32_t bufferChars, std::int32_t useFormat, const void* numberFormat, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_209, LoadError> ResolveOrdinal_209() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_209>(s_cache, ModuleName, 209U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_209(std::int64_t value, wchar_t* buffer, std::uint32_t bufferChars, std::int32_t useFormat, const void* numberFormat, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_209();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, bufferChars, useFormat, numberFormat, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=210 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_210 = std::uintptr_t(CBNT_WINAPI*)(std::int64_t* outInt64, wchar_t* buffer, std::uint32_t flags, std::int32_t value, void* context, char ch);
[[nodiscard]] inline std::expected<TFnOrdinal_210, LoadError> ResolveOrdinal_210() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_210>(s_cache, ModuleName, 210U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_210(std::int64_t* outInt64, wchar_t* buffer, std::uint32_t flags, std::int32_t value, void* context, char ch) noexcept
{
    const auto fn = ResolveOrdinal_210();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outInt64, buffer, flags, value, context, ch);
}
/// @brief ICF-folded retired stub returning E_FAIL (16B stdcall). (ord=211 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_211 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnOrdinal_211, LoadError> ResolveOrdinal_211() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_211>(s_cache, ModuleName, 211U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_211(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveOrdinal_211();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=212 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_212 = std::int32_t(CBNT_WINAPI*)(const wchar_t* text, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_212, LoadError> ResolveOrdinal_212() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_212>(s_cache, ModuleName, 212U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_212(const wchar_t* text, void* context) noexcept
{
    const auto fn = ResolveOrdinal_212();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=213 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_213 = std::int32_t(CBNT_WINAPI*)(const wchar_t* text, std::int32_t value, std::uint64_t* outQword, HWND* outWindow);
[[nodiscard]] inline std::expected<TFnOrdinal_213, LoadError> ResolveOrdinal_213() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_213>(s_cache, ModuleName, 213U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_213(const wchar_t* text, std::int32_t value, std::uint64_t* outQword, HWND* outWindow) noexcept
{
    const auto fn = ResolveOrdinal_213();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, value, outQword, outWindow);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=214 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_214 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, HWND window);
[[nodiscard]] inline std::expected<TFnOrdinal_214, LoadError> ResolveOrdinal_214() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_214>(s_cache, ModuleName, 214U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_214(std::uintptr_t contextValue, HWND window) noexcept
{
    const auto fn = ResolveOrdinal_214();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, window);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=215 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_215 = std::int32_t(CBNT_WINAPI*)(HWND window, const wchar_t* text, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_215, LoadError> ResolveOrdinal_215() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_215>(s_cache, ModuleName, 215U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_215(HWND window, const wchar_t* text, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_215();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, text, flags);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#24); intentionally absent from live runtime. (ord=216 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#24)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_216Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 216U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#25); intentionally absent from live runtime. (ord=217 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#25)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_217Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 217U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#26); intentionally absent from live runtime. (ord=218 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#26)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_218Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 218U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#27); intentionally absent from live runtime. (ord=219 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#27)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_219Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 219U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#28); intentionally absent from live runtime. (ord=220 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#28)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_220Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 220U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#29); intentionally absent from live runtime. (ord=221 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#29)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_221Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 221U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#30); intentionally absent from live runtime. (ord=222 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#30)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_222Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 222U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#31); intentionally absent from live runtime. (ord=223 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#31)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_223Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 223U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#32); intentionally absent from live runtime. (ord=224 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#32)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_224Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 224U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#33); intentionally absent from live runtime. (ord=225 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#33)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_225Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 225U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#34); intentionally absent from live runtime. (ord=227 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#34)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_227Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 227U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#372); intentionally absent from live runtime. (ord=230 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#372)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_230Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 230U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#58); intentionally absent from live runtime. (ord=233 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#58)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_233Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 233U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#59); intentionally absent from live runtime. (ord=234 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#59)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_234Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 234U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#212); intentionally absent from live runtime. (ord=235 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#212)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_235Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 235U);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=236 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_236 = std::uintptr_t(CBNT_WINAPI*)(HANDLE handle, const wchar_t* text);
[[nodiscard]] inline std::expected<TFnOrdinal_236, LoadError> ResolveOrdinal_236() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_236>(s_cache, ModuleName, 236U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_236(HANDLE handle, const wchar_t* text) noexcept
{
    const auto fn = ResolveOrdinal_236();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, text);
}
/// @brief RSDS shell32.pdb SHShouldShowWizards (4B stdcall). (ord=237 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_237 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_237, LoadError> ResolveOrdinal_237() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_237>(s_cache, ModuleName, 237U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_237(std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_237();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=241 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_241 = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_241, LoadError> ResolveOrdinal_241() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_241>(s_cache, ModuleName, 241U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_241(wchar_t* buffer, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_241();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, outValue);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#373); intentionally absent from live runtime. (ord=242 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#373)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_242Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 242U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#374); intentionally absent from live runtime. (ord=243 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#374)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_243Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 243U);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=244 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_244 = void(CBNT_WINAPI*)(std::uintptr_t contextValue, const wchar_t* text);
[[nodiscard]] inline std::expected<TFnOrdinal_244, LoadError> ResolveOrdinal_244() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_244>(s_cache, ModuleName, 244U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_244(std::uintptr_t contextValue, const wchar_t* text) noexcept
{
    const auto fn = ResolveOrdinal_244();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contextValue, text);
    return {};
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#375); intentionally absent from live runtime. (ord=246 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#375)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_246Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 246U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#376); intentionally absent from live runtime. (ord=247 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#376)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_247Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 247U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#377); intentionally absent from live runtime. (ord=248 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#377)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_248Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 248U);
}
/// @brief Dynamic wrapper for `Ordinal #249` (ord=249 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathParseIconLocationW).
using TFnOrdinal_249 = std::int32_t(CBNT_WINAPI*)(wchar_t* pszIconFile);
[[nodiscard]] inline std::expected<TFnOrdinal_249, LoadError> ResolveOrdinal_249() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_249>(s_cache, ModuleName, 249U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_249(wchar_t* pszIconFile) noexcept
{
    const auto fn = ResolveOrdinal_249();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIconFile);
}
/// @brief Dynamic wrapper for `Ordinal #250` (ord=250 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathRemoveExtensionW).
using TFnOrdinal_250 = void(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_250, LoadError> ResolveOrdinal_250() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_250>(s_cache, ModuleName, 250U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_250(wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_250();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszPath);
    return {};
}
/// @brief Dynamic wrapper for `Ordinal #251` (ord=251 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=shlwapi.PathRemoveArgsW).
using TFnOrdinal_251 = void(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_251, LoadError> ResolveOrdinal_251() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_251>(s_cache, ModuleName, 251U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_251(wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_251();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszPath);
    return {};
}
/// @brief Dynamic wrapper for `Ordinal #252` (ord=252 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=api-ms-win-core-url-l1-1-0.PathIsURLW).
using TFnOrdinal_252 = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_252, LoadError> ResolveOrdinal_252() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_252>(s_cache, ModuleName, 252U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_252(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_252();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#378); intentionally absent from live runtime. (ord=253 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#378)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_253Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 253U);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=254 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_254 = std::uintptr_t(CBNT_WINAPI*)(HWND window);
[[nodiscard]] inline std::expected<TFnOrdinal_254, LoadError> ResolveOrdinal_254() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_254>(s_cache, ModuleName, 254U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_254(HWND window) noexcept
{
    const auto fn = ResolveOrdinal_254();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window);
}
/// @brief ICF-folded constant-return/no-op stub verified by SysWOW64 ret 4 & Build 26340 body. (ord=257 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_257 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnOrdinal_257, LoadError> ResolveOrdinal_257() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_257>(s_cache, ModuleName, 257U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_257(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveOrdinal_257();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=258 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_258 = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_258, LoadError> ResolveOrdinal_258() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_258>(s_cache, ModuleName, 258U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_258() noexcept
{
    const auto fn = ResolveOrdinal_258();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief ICF-folded constant-return/no-op stub verified by SysWOW64 ret 4 & Build 26340 body. (ord=259 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_259 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnOrdinal_259, LoadError> ResolveOrdinal_259() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_259>(s_cache, ModuleName, 259U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_259(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveOrdinal_259();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=260 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_260 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const void* inputBuffer, char* ansiBuffer, void* context, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_260, LoadError> ResolveOrdinal_260() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_260>(s_cache, ModuleName, 260U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_260(std::uintptr_t contextValue, const void* inputBuffer, char* ansiBuffer, void* context, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_260();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, inputBuffer, ansiBuffer, context, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=261 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_261 = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, std::int32_t value, char* ansiBuffer, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnOrdinal_261, LoadError> ResolveOrdinal_261() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_261>(s_cache, ModuleName, 261U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_261(wchar_t* buffer, std::int32_t value, char* ansiBuffer, std::int32_t value2) noexcept
{
    const auto fn = ResolveOrdinal_261();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, value, ansiBuffer, value2);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=262 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_262 = std::int32_t(CBNT_WINAPI*)(char* ansiBuffer, std::int32_t value, wchar_t* buffer);
[[nodiscard]] inline std::expected<TFnOrdinal_262, LoadError> ResolveOrdinal_262() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_262>(s_cache, ModuleName, 262U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_262(char* ansiBuffer, std::int32_t value, wchar_t* buffer) noexcept
{
    const auto fn = ResolveOrdinal_262();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiBuffer, value, buffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=264 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_264 = const char*(CBNT_WINAPI*)(std::uintptr_t contextValue, void* context, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3, std::uintptr_t contextValue4);
[[nodiscard]] inline std::expected<TFnOrdinal_264, LoadError> ResolveOrdinal_264() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_264>(s_cache, ModuleName, 264U);
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeOrdinal_264(std::uintptr_t contextValue, void* context, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3, std::uintptr_t contextValue4) noexcept
{
    const auto fn = ResolveOrdinal_264();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, context, contextValue2, contextValue22, contextValue3, contextValue4);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=265 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_265 = std::int32_t(CBNT_WINAPI*)(HWND window, wchar_t* buffer, const std::uint16_t* inputWords, std::int32_t value, std::uintptr_t contextValue, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_265, LoadError> ResolveOrdinal_265() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_265>(s_cache, ModuleName, 265U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_265(HWND window, wchar_t* buffer, const std::uint16_t* inputWords, std::int32_t value, std::uintptr_t contextValue, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_265();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, buffer, inputWords, value, contextValue, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=266 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_266 = std::int32_t(CBNT_WINAPI*)(HWND window, void* context, const std::uint16_t* inputWords, std::int32_t value, std::uintptr_t contextValue, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_266, LoadError> ResolveOrdinal_266() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_266>(s_cache, ModuleName, 266U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_266(HWND window, void* context, const std::uint16_t* inputWords, std::int32_t value, std::uintptr_t contextValue, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_266();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, context, inputWords, value, contextValue, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=270 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_270 = std::int32_t(CBNT_WINAPI*)(const wchar_t* text, std::uint16_t* outputWords, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_270, LoadError> ResolveOrdinal_270() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_270>(s_cache, ModuleName, 270U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_270(const wchar_t* text, std::uint16_t* outputWords, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_270();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, outputWords, contextValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=271 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_271 = std::int32_t(CBNT_WINAPI*)(HWND window, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_271, LoadError> ResolveOrdinal_271() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_271>(s_cache, ModuleName, 271U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_271(HWND window, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_271();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, flags);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#60); intentionally absent from live runtime. (ord=520 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#60)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_520Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 520U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#61); intentionally absent from live runtime. (ord=521 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#61)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_521Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 521U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#62); intentionally absent from live runtime. (ord=522 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#62)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_522Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 522U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#63); intentionally absent from live runtime. (ord=523 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#63)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_523Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 523U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#234); intentionally absent from live runtime. (ord=525 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#234)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_525Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 525U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#64); intentionally absent from live runtime. (ord=640 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#64)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_640Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 640U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#65); intentionally absent from live runtime. (ord=641 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#65)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_641Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 641U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#66); intentionally absent from live runtime. (ord=643 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#66)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_643Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 643U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#67); intentionally absent from live runtime. (ord=646 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#67)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_646Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 646U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#379); intentionally absent from live runtime. (ord=648 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#379)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_648Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 648U);
}
/// @brief Dynamic wrapper for `Ordinal #650` (ord=650 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=shlwapi.PathIsSameRootW).
using TFnOrdinal_650 = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath1, const wchar_t* pszPath2);
[[nodiscard]] inline std::expected<TFnOrdinal_650, LoadError> ResolveOrdinal_650() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_650>(s_cache, ModuleName, 650U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_650(const wchar_t* pszPath1, const wchar_t* pszPath2) noexcept
{
    const auto fn = ResolveOrdinal_650();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath1, pszPath2);
}
/// @brief RSDS shell32.pdb OldReadCabinetState (8B stdcall). (ord=651 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_651 = std::int32_t(CBNT_WINAPI*)(void* cabinetState, std::int32_t sizeBytes);
[[nodiscard]] inline std::expected<TFnOrdinal_651, LoadError> ResolveOrdinal_651() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_651>(s_cache, ModuleName, 651U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_651(void* cabinetState, std::int32_t sizeBytes) noexcept
{
    const auto fn = ResolveOrdinal_651();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cabinetState, sizeBytes);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#68); intentionally absent from live runtime. (ord=653 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#68)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_653Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 653U);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=660 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_660 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_660, LoadError> ResolveOrdinal_660() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_660>(s_cache, ModuleName, 660U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_660(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_660();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#428); intentionally absent from live runtime. (ord=681 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#428)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_681Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 681U);
}
/// @brief ICF-folded retired stub returning E_NOTIMPL (24B stdcall). (ord=683 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_683 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6);
[[nodiscard]] inline std::expected<TFnOrdinal_683, LoadError> ResolveOrdinal_683() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_683>(s_cache, ModuleName, 683U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_683(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6) noexcept
{
    const auto fn = ResolveOrdinal_683();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5, unused6);
}
/// @brief ICF-folded retired stub returning E_NOTIMPL (24B stdcall). (ord=684 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_684 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6);
[[nodiscard]] inline std::expected<TFnOrdinal_684, LoadError> ResolveOrdinal_684() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_684>(s_cache, ModuleName, 684U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_684(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6) noexcept
{
    const auto fn = ResolveOrdinal_684();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5, unused6);
}
/// @brief RSDS shell32.pdb SHIsLegacyAnsiProperty (12B stdcall). (ord=690 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_690 = std::int32_t(CBNT_WINAPI*)(const GUID* fmtid, std::uint32_t propId, std::int32_t* outIsAnsi);
[[nodiscard]] inline std::expected<TFnOrdinal_690, LoadError> ResolveOrdinal_690() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_690>(s_cache, ModuleName, 690U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_690(const GUID* fmtid, std::uint32_t propId, std::int32_t* outIsAnsi) noexcept
{
    const auto fn = ResolveOrdinal_690();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fmtid, propId, outIsAnsi);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#216); intentionally absent from live runtime. (ord=691 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#216)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_691Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 691U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#380); intentionally absent from live runtime. (ord=700 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#380)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_700Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 700U);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=702 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_702 = std::int32_t(CBNT_WINAPI*)(HINSTANCE instance, std::int32_t value, std::int32_t value2, std::intptr_t signedParam);
[[nodiscard]] inline std::expected<TFnOrdinal_702, LoadError> ResolveOrdinal_702() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_702>(s_cache, ModuleName, 702U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_702(HINSTANCE instance, std::int32_t value, std::int32_t value2, std::intptr_t signedParam) noexcept
{
    const auto fn = ResolveOrdinal_702();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instance, value, value2, signedParam);
}
/// @brief Ordinal forwarder matching shlwapi!#269 (exact x86_bytes=8). (ord=703 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=SHLWAPI.#269)
using TFnOrdinal_703 = std::uintptr_t(CBNT_WINAPI*)(const char* ansiText, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_703, LoadError> ResolveOrdinal_703() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_703>(s_cache, ModuleName, 703U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_703(const char* ansiText, void* context) noexcept
{
    const auto fn = ResolveOrdinal_703();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiText, context);
}
/// @brief Forwards to `SHLWAPI.#270` (`GUIDFromStringW`). (ord=704 | minBuild=26100 | abi=manual_oracle_verified | fwd=SHLWAPI.#270)
using TFnOrdinal_704 = std::int32_t(CBNT_WINAPI*)(const wchar_t* string, void* guid);
[[nodiscard]] inline std::expected<TFnOrdinal_704, LoadError> ResolveOrdinal_704() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_704>(s_cache, ModuleName, 704U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_704(const wchar_t* string, void* guid) noexcept
{
    const auto fn = ResolveOrdinal_704();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, guid);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#69); intentionally absent from live runtime. (ord=707 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#69)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_707Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 707U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#70); intentionally absent from live runtime. (ord=708 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#70)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_708Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 708U);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=711 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_711 = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_711, LoadError> ResolveOrdinal_711() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_711>(s_cache, ModuleName, 711U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_711() noexcept
{
    const auto fn = ResolveOrdinal_711();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#71); intentionally absent from live runtime. (ord=712 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#71)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_712Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 712U);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=713 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_713 = std::uintptr_t(CBNT_WINAPI*)(const char* ansiText);
[[nodiscard]] inline std::expected<TFnOrdinal_713, LoadError> ResolveOrdinal_713() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_713>(s_cache, ModuleName, 713U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_713(const char* ansiText) noexcept
{
    const auto fn = ResolveOrdinal_713();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiText);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=714 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_714 = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* text);
[[nodiscard]] inline std::expected<TFnOrdinal_714, LoadError> ResolveOrdinal_714() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_714>(s_cache, ModuleName, 714U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_714(const wchar_t* text) noexcept
{
    const auto fn = ResolveOrdinal_714();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#191); intentionally absent from live runtime. (ord=715 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#191)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_715Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 715U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#478); intentionally absent from live runtime. (ord=719 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#478)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_719Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 719U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#72); intentionally absent from live runtime. (ord=720 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#72)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_720Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 720U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#73); intentionally absent from live runtime. (ord=721 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#73)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_721Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 721U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#236); intentionally absent from live runtime. (ord=722 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#236)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_722Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 722U);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=723 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_723 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, HKEY* outKey);
[[nodiscard]] inline std::expected<TFnOrdinal_723, LoadError> ResolveOrdinal_723() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_723>(s_cache, ModuleName, 723U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_723(std::uint32_t flags, HKEY* outKey) noexcept
{
    const auto fn = ResolveOrdinal_723();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outKey);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#381); intentionally absent from live runtime. (ord=724 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#381)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_724Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 724U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#74); intentionally absent from live runtime. (ord=725 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#74)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_725Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 725U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#75); intentionally absent from live runtime. (ord=726 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#75)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_726Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 726U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#479); intentionally absent from live runtime. (ord=731 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#479)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_731Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 731U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#480); intentionally absent from live runtime. (ord=732 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#480)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_732Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 732U);
}
/// @brief PDB-named `shell32!CheckDiskSpace` (SysWOW64 `_CheckDiskSpace@0`). (ord=733 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_733 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_733, LoadError> ResolveOrdinal_733() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_733>(s_cache, ModuleName, 733U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_733() noexcept
{
    const auto fn = ResolveOrdinal_733();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Thunk resolved to SHCreateFileDataObject (exact x86_bytes=20, Rule-0). (ord=740 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_740 = const char*(CBNT_WINAPI*)(void* context, std::uint32_t flags, void** outPointer, void* context2, void** outPointer2);
[[nodiscard]] inline std::expected<TFnOrdinal_740, LoadError> ResolveOrdinal_740() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_740>(s_cache, ModuleName, 740U);
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeOrdinal_740(void* context, std::uint32_t flags, void** outPointer, void* context2, void** outPointer2) noexcept
{
    const auto fn = ResolveOrdinal_740();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, flags, outPointer, context2, outPointer2);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=744 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_744 = std::int32_t(CBNT_WINAPI*)(void* context, const void* inputBuffer, std::uint32_t flags, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_744, LoadError> ResolveOrdinal_744() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_744>(s_cache, ModuleName, 744U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_744(void* context, const void* inputBuffer, std::uint32_t flags, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_744();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputBuffer, flags, outPointer);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#382); intentionally absent from live runtime. (ord=745 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#382)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_745Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 745U);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=748 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_748 = std::uintptr_t(CBNT_WINAPI*)(HWND window, std::intptr_t signedParam);
[[nodiscard]] inline std::expected<TFnOrdinal_748, LoadError> ResolveOrdinal_748() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_748>(s_cache, ModuleName, 748U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_748(HWND window, std::intptr_t signedParam) noexcept
{
    const auto fn = ResolveOrdinal_748();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, signedParam);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#76); intentionally absent from live runtime. (ord=749 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#76)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_749Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 749U);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=751 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_751 = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t flags, void* context2, void* context3);
[[nodiscard]] inline std::expected<TFnOrdinal_751, LoadError> ResolveOrdinal_751() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_751>(s_cache, ModuleName, 751U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_751(void* context, std::uint32_t flags, void* context2, void* context3) noexcept
{
    const auto fn = ResolveOrdinal_751();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, flags, context2, context3);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=752 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_752 = std::int32_t(CBNT_WINAPI*)(const wchar_t* text, char* ansiBuffer, std::int32_t value, std::uint16_t* outputWords, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_752, LoadError> ResolveOrdinal_752() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_752>(s_cache, ModuleName, 752U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_752(const wchar_t* text, char* ansiBuffer, std::int32_t value, std::uint16_t* outputWords, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_752();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, ansiBuffer, value, outputWords, contextValue);
}
/// @brief PDB-named `shell32!CheckStagingArea` (SysWOW64 `_CheckStagingArea@0`). (ord=753 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_753 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_753, LoadError> ResolveOrdinal_753() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_753>(s_cache, ModuleName, 753U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_753() noexcept
{
    const auto fn = ResolveOrdinal_753();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=754 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_754 = std::int32_t(CBNT_WINAPI*)(HWND window, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_754, LoadError> ResolveOrdinal_754() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_754>(s_cache, ModuleName, 754U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_754(HWND window, void* context) noexcept
{
    const auto fn = ResolveOrdinal_754();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=755 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_755 = std::uintptr_t(CBNT_WINAPI*)(wchar_t* buffer, const wchar_t* text);
[[nodiscard]] inline std::expected<TFnOrdinal_755, LoadError> ResolveOrdinal_755() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_755>(s_cache, ModuleName, 755U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_755(wchar_t* buffer, const wchar_t* text) noexcept
{
    const auto fn = ResolveOrdinal_755();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, text);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#77); intentionally absent from live runtime. (ord=756 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#77)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_756Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 756U);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=757 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_757 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const void* inputBuffer, std::uint32_t flags, wchar_t* buffer, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnOrdinal_757, LoadError> ResolveOrdinal_757() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_757>(s_cache, ModuleName, 757U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_757(std::uintptr_t contextValue, const void* inputBuffer, std::uint32_t flags, wchar_t* buffer, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveOrdinal_757();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, inputBuffer, flags, buffer, flags2);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=758 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_758 = std::int32_t(CBNT_WINAPI*)(void** outPointer, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_758, LoadError> ResolveOrdinal_758() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_758>(s_cache, ModuleName, 758U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_758(void** outPointer, void* context) noexcept
{
    const auto fn = ResolveOrdinal_758();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=759 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_759 = std::int32_t(CBNT_WINAPI*)(void** outPointer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_759, LoadError> ResolveOrdinal_759() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_759>(s_cache, ModuleName, 759U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_759(void** outPointer, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_759();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=760 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_760 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22);
[[nodiscard]] inline std::expected<TFnOrdinal_760, LoadError> ResolveOrdinal_760() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_760>(s_cache, ModuleName, 760U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_760(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22) noexcept
{
    const auto fn = ResolveOrdinal_760();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue22);
}
/// @brief Thunk resolved to SHChangeNotifyDeregisterWindow (exact x86_bytes=4, Rule-0). (ord=761 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_761 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_761, LoadError> ResolveOrdinal_761() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_761>(s_cache, ModuleName, 761U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_761(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_761();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#383); intentionally absent from live runtime. (ord=762 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#383)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_762Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 762U);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=763 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_763 = std::int32_t(CBNT_WINAPI*)(void* context, const void* inputBuffer, std::uint32_t flags, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_763, LoadError> ResolveOrdinal_763() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_763>(s_cache, ModuleName, 763U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_763(void* context, const void* inputBuffer, std::uint32_t flags, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_763();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputBuffer, flags, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=764 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_764 = const char*(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_764, LoadError> ResolveOrdinal_764() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_764>(s_cache, ModuleName, 764U);
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeOrdinal_764(std::uintptr_t contextValue, std::uintptr_t contextValue2, void* context) noexcept
{
    const auto fn = ResolveOrdinal_764();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, context);
}
/// @brief RSDS shell32.pdb SHCreateAssocHandler (16B stdcall). (ord=765 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_765 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, const wchar_t* extension, const wchar_t* progId, void** outAssocHandler);
[[nodiscard]] inline std::expected<TFnOrdinal_765, LoadError> ResolveOrdinal_765() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_765>(s_cache, ModuleName, 765U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_765(std::uint32_t flags, const wchar_t* extension, const wchar_t* progId, void** outAssocHandler) noexcept
{
    const auto fn = ResolveOrdinal_765();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, extension, progId, outAssocHandler);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#385); intentionally absent from live runtime. (ord=766 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#385)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_766Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 766U);
}
/// @brief RSDS shell32.pdb AssocCreateListForClasses (16B stdcall). (ord=767 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_767 = std::int32_t(CBNT_WINAPI*)(const void* classes, std::uint32_t classCount, const GUID* iid, void** outAssocList);
[[nodiscard]] inline std::expected<TFnOrdinal_767, LoadError> ResolveOrdinal_767() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_767>(s_cache, ModuleName, 767U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_767(const void* classes, std::uint32_t classCount, const GUID* iid, void** outAssocList) noexcept
{
    const auto fn = ResolveOrdinal_767();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classes, classCount, iid, outAssocList);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=777 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_777 = std::uint32_t(CBNT_WINAPI*)(void* context, HKEY* outKey, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_777, LoadError> ResolveOrdinal_777() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_777>(s_cache, ModuleName, 777U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_777(void* context, HKEY* outKey, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_777();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outKey, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=778 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_778 = std::int32_t(CBNT_WINAPI*)(const wchar_t* text, const void* inputBuffer, const void* inputBuffer2, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_778, LoadError> ResolveOrdinal_778() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_778>(s_cache, ModuleName, 778U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_778(const wchar_t* text, const void* inputBuffer, const void* inputBuffer2, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_778();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, inputBuffer, inputBuffer2, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=779 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_779 = std::uintptr_t(CBNT_WINAPI*)(const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnOrdinal_779, LoadError> ResolveOrdinal_779() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_779>(s_cache, ModuleName, 779U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_779(const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveOrdinal_779();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords);
}
/// @brief Thunk resolved to SHApplyPropertiesToItem (exact x86_bytes=16, Rule-0). (ord=781 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_781 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, void* context3, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_781, LoadError> ResolveOrdinal_781() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_781>(s_cache, ModuleName, 781U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_781(void* context, void* context2, void* context3, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_781();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, context3, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 32 & Build 26340 decomp (Rule-0). (ord=782 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=32B)
using TFnOrdinal_782 = std::int32_t(CBNT_WINAPI*)(HWND window, wchar_t* buffer, std::uint32_t flags, const wchar_t* text, const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const std::uint16_t* inputWords22, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_782, LoadError> ResolveOrdinal_782() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_782>(s_cache, ModuleName, 782U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_782(HWND window, wchar_t* buffer, std::uint32_t flags, const wchar_t* text, const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const std::uint16_t* inputWords22, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_782();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, buffer, flags, text, inputWords, inputWords2, inputWords22, value);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#237); intentionally absent from live runtime. (ord=786 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#237)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_786Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 786U);
}
/// @brief Thunk resolved to SHMapIDListToSystemImageListIndexAsync (exact x86_bytes=32, Rule-0). (ord=787 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B)
using TFnOrdinal_787 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5, std::int32_t* outStatus, std::int32_t* outStatus2);
[[nodiscard]] inline std::expected<TFnOrdinal_787, LoadError> ResolveOrdinal_787() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_787>(s_cache, ModuleName, 787U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_787(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5, std::int32_t* outStatus, std::int32_t* outStatus2) noexcept
{
    const auto fn = ResolveOrdinal_787();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue22, contextValue3, contextValue4, contextValue5, outStatus, outStatus2);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=788 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_788 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22);
[[nodiscard]] inline std::expected<TFnOrdinal_788, LoadError> ResolveOrdinal_788() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_788>(s_cache, ModuleName, 788U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_788(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22) noexcept
{
    const auto fn = ResolveOrdinal_788();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue22);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=789 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_789 = std::uintptr_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22);
[[nodiscard]] inline std::expected<TFnOrdinal_789, LoadError> ResolveOrdinal_789() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_789>(s_cache, ModuleName, 789U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_789(void* context, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22) noexcept
{
    const auto fn = ResolveOrdinal_789();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue, contextValue2, contextValue22);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=790 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_790 = std::int32_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue, std::int32_t* outStatus, std::int32_t* outStatus2);
[[nodiscard]] inline std::expected<TFnOrdinal_790, LoadError> ResolveOrdinal_790() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_790>(s_cache, ModuleName, 790U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_790(void* context, std::uintptr_t contextValue, std::int32_t* outStatus, std::int32_t* outStatus2) noexcept
{
    const auto fn = ResolveOrdinal_790();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue, outStatus, outStatus2);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=791 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_791 = std::uintptr_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_791, LoadError> ResolveOrdinal_791() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_791>(s_cache, ModuleName, 791U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_791(void* context, std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveOrdinal_791();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue, contextValue2);
}
/// @brief Thunk resolved to SHMapIDListToSystemImageListIndexAsync2 (exact x86_bytes=12, Rule-0). (ord=792 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_792 = std::uintptr_t(CBNT_WINAPI*)(const std::uint64_t* inputQwords, std::int32_t* outStatus, std::int32_t* outStatus2);
[[nodiscard]] inline std::expected<TFnOrdinal_792, LoadError> ResolveOrdinal_792() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_792>(s_cache, ModuleName, 792U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_792(const std::uint64_t* inputQwords, std::int32_t* outStatus, std::int32_t* outStatus2) noexcept
{
    const auto fn = ResolveOrdinal_792();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputQwords, outStatus, outStatus2);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=810 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_810 = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, std::int32_t value, const wchar_t* text, char* ansiBuffer, std::uintptr_t contextValue, std::uint16_t* outputWords, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_810, LoadError> ResolveOrdinal_810() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_810>(s_cache, ModuleName, 810U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_810(wchar_t* buffer, std::int32_t value, const wchar_t* text, char* ansiBuffer, std::uintptr_t contextValue, std::uint16_t* outputWords, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveOrdinal_810();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, value, text, ansiBuffer, contextValue, outputWords, contextValue2);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=811 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_811 = std::int32_t(CBNT_WINAPI*)(char* ansiBuffer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_811, LoadError> ResolveOrdinal_811() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_811>(s_cache, ModuleName, 811U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_811(char* ansiBuffer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_811();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiBuffer, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=812 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_812 = std::int32_t(CBNT_WINAPI*)(std::uint16_t* outputWords, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_812, LoadError> ResolveOrdinal_812() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_812>(s_cache, ModuleName, 812U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_812(std::uint16_t* outputWords, void* context) noexcept
{
    const auto fn = ResolveOrdinal_812();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputWords, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=813 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_813 = std::int32_t(CBNT_WINAPI*)(std::uint16_t* outputWords, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_813, LoadError> ResolveOrdinal_813() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_813>(s_cache, ModuleName, 813U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_813(std::uint16_t* outputWords, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_813();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputWords, contextValue);
}
/// @brief Dynamic wrapper for `Ordinal #814` (ord=814 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=44B).
using TFnOrdinal_814 = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, std::int32_t value, const void* inputBuffer2, const std::uint16_t* inputWords, const std::uint16_t* inputWords2, void* context, void* context2, void* context3, void* context4, const void* inputBuffer3, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_814, LoadError> ResolveOrdinal_814() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_814>(s_cache, ModuleName, 814U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_814(const void* inputBuffer, std::int32_t value, const void* inputBuffer2, const std::uint16_t* inputWords, const std::uint16_t* inputWords2, void* context, void* context2, void* context3, void* context4, const void* inputBuffer3, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_814();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, value, inputBuffer2, inputWords, inputWords2, context, context2, context3, context4, inputBuffer3, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=815 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_815 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, void* context, void* context2, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_815, LoadError> ResolveOrdinal_815() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_815>(s_cache, ModuleName, 815U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_815(std::uint32_t flags, void* context, void* context2, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_815();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, context, context2, inputBuffer, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=816 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_816 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, void* context, void* context2, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_816, LoadError> ResolveOrdinal_816() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_816>(s_cache, ModuleName, 816U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_816(std::uint32_t flags, void* context, void* context2, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_816();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, context, context2, outPointer);
}
/// @brief Dynamic wrapper for `Ordinal #817` (ord=817 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=24B).
using TFnOrdinal_817 = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, std::int32_t value, const void* inputBuffer2, const std::uint16_t* inputWords, const void* inputBuffer3, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_817, LoadError> ResolveOrdinal_817() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_817>(s_cache, ModuleName, 817U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_817(const void* inputBuffer, std::int32_t value, const void* inputBuffer2, const std::uint16_t* inputWords, const void* inputBuffer3, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_817();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, value, inputBuffer2, inputWords, inputBuffer3, outPointer);
}
/// @brief Dynamic wrapper for `Ordinal #818` (ord=818 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=28B).
using TFnOrdinal_818 = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const void* inputBuffer, std::uint32_t flags, void* context, const void* inputBuffer2, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_818, LoadError> ResolveOrdinal_818() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_818>(s_cache, ModuleName, 818U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_818(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const void* inputBuffer, std::uint32_t flags, void* context, const void* inputBuffer2, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_818();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, inputWords2, inputBuffer, flags, context, inputBuffer2, outPointer);
}
/// @brief Dynamic wrapper for `Ordinal #819` (ord=819 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=12B).
using TFnOrdinal_819 = std::int32_t(CBNT_WINAPI*)(void* context, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_819, LoadError> ResolveOrdinal_819() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_819>(s_cache, ModuleName, 819U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_819(void* context, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_819();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputBuffer, outPointer);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#249); intentionally absent from live runtime. (ord=820 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#249)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_820Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 820U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#250); intentionally absent from live runtime. (ord=821 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#250)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_821Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 821U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#251); intentionally absent from live runtime. (ord=822 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#251)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_822Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 822U);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=823 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_823 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22);
[[nodiscard]] inline std::expected<TFnOrdinal_823, LoadError> ResolveOrdinal_823() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_823>(s_cache, ModuleName, 823U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_823(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22) noexcept
{
    const auto fn = ResolveOrdinal_823();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue22);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=824 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_824 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_824, LoadError> ResolveOrdinal_824() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_824>(s_cache, ModuleName, 824U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_824(std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveOrdinal_824();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=825 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_825 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, void** outPointer, std::uint32_t flags2, const void* inputBuffer, void** outPointer2);
[[nodiscard]] inline std::expected<TFnOrdinal_825, LoadError> ResolveOrdinal_825() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_825>(s_cache, ModuleName, 825U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_825(std::uint32_t flags, void** outPointer, std::uint32_t flags2, const void* inputBuffer, void** outPointer2) noexcept
{
    const auto fn = ResolveOrdinal_825();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outPointer, flags2, inputBuffer, outPointer2);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#252); intentionally absent from live runtime. (ord=826 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#252)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_826Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 826U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#253); intentionally absent from live runtime. (ord=827 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#253)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_827Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 827U);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=828 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_828 = void(CBNT_WINAPI*)(std::intptr_t signedParam, const wchar_t* text, std::int32_t value, void* context, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnOrdinal_828, LoadError> ResolveOrdinal_828() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_828>(s_cache, ModuleName, 828U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_828(std::intptr_t signedParam, const wchar_t* text, std::int32_t value, void* context, std::int32_t value2) noexcept
{
    const auto fn = ResolveOrdinal_828();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(signedParam, text, value, context, value2);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=829 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_829 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const wchar_t* text, std::int32_t value, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_829, LoadError> ResolveOrdinal_829() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_829>(s_cache, ModuleName, 829U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_829(std::uintptr_t contextValue, const wchar_t* text, std::int32_t value, void* context) noexcept
{
    const auto fn = ResolveOrdinal_829();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, text, value, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=830 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_830 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, void* context3, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_830, LoadError> ResolveOrdinal_830() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_830>(s_cache, ModuleName, 830U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_830(void* context, void* context2, void* context3, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_830();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, context3, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=831 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_831 = std::int32_t(CBNT_WINAPI*)(void* context, const std::uint16_t* inputWords, const std::uint16_t* inputWords2, void* context2, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_831, LoadError> ResolveOrdinal_831() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_831>(s_cache, ModuleName, 831U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_831(void* context, const std::uint16_t* inputWords, const std::uint16_t* inputWords2, void* context2, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_831();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputWords, inputWords2, context2, outPointer);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#387); intentionally absent from live runtime. (ord=832 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#387)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_832Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 832U);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=833 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_833 = const char*(CBNT_WINAPI*)(std::int32_t value, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_833, LoadError> ResolveOrdinal_833() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_833>(s_cache, ModuleName, 833U);
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeOrdinal_833(std::int32_t value, void* context) noexcept
{
    const auto fn = ResolveOrdinal_833();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, context);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#254); intentionally absent from live runtime. (ord=834 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#254)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_834Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 834U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#255); intentionally absent from live runtime. (ord=835 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#255)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_835Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 835U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#256); intentionally absent from live runtime. (ord=836 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#256)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_836Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 836U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#257); intentionally absent from live runtime. (ord=837 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#257)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_837Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 837U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#258); intentionally absent from live runtime. (ord=838 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#258)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_838Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 838U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#259); intentionally absent from live runtime. (ord=839 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#259)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_839Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 839U);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=840 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_840 = std::int32_t(CBNT_WINAPI*)(const wchar_t* text, char* ansiBuffer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_840, LoadError> ResolveOrdinal_840() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_840>(s_cache, ModuleName, 840U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_840(const wchar_t* text, char* ansiBuffer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_840();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, ansiBuffer, flags);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#424); intentionally absent from live runtime. (ord=841 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#424)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_841Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 841U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#425); intentionally absent from live runtime. (ord=842 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#425)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_842Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 842U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#386); intentionally absent from live runtime. (ord=843 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#386)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_843Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 843U);
}
/// @brief Thunk resolved to SHCreateNotCondition (exact x86_bytes=12, Rule-0). (ord=844 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_844 = std::int32_t(CBNT_WINAPI*)(void* context, const void* inputBuffer, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_844, LoadError> ResolveOrdinal_844() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_844>(s_cache, ModuleName, 844U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_844(void* context, const void* inputBuffer, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_844();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputBuffer, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 32 & Build 26340 decomp (Rule-0). (ord=845 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=32B)
using TFnOrdinal_845 = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value, void* context2, std::uint32_t flags, void* context3, const wchar_t* text, const std::uint16_t* inputWords, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_845, LoadError> ResolveOrdinal_845() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_845>(s_cache, ModuleName, 845U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_845(void* context, std::int32_t value, void* context2, std::uint32_t flags, void* context3, const wchar_t* text, const std::uint16_t* inputWords, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_845();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value, context2, flags, context3, text, inputWords, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=847 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_847 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, void** outPointer, std::uint32_t flags, void* context, const void* inputBuffer, void** outPointer2);
[[nodiscard]] inline std::expected<TFnOrdinal_847, LoadError> ResolveOrdinal_847() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_847>(s_cache, ModuleName, 847U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_847(std::uintptr_t contextValue, void** outPointer, std::uint32_t flags, void* context, const void* inputBuffer, void** outPointer2) noexcept
{
    const auto fn = ResolveOrdinal_847();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outPointer, flags, context, inputBuffer, outPointer2);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=848 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_848 = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_848, LoadError> ResolveOrdinal_848() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_848>(s_cache, ModuleName, 848U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_848() noexcept
{
    const auto fn = ResolveOrdinal_848();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `Ordinal #849` (ord=849 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=8B).
using TFnOrdinal_849 = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_849, LoadError> ResolveOrdinal_849() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_849>(s_cache, ModuleName, 849U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_849(const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_849();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=850 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_850 = std::uintptr_t(CBNT_WINAPI*)(wchar_t* buffer, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_850, LoadError> ResolveOrdinal_850() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_850>(s_cache, ModuleName, 850U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_850(wchar_t* buffer, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_850();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, contextValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=851 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_851 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22);
[[nodiscard]] inline std::expected<TFnOrdinal_851, LoadError> ResolveOrdinal_851() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_851>(s_cache, ModuleName, 851U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_851(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22) noexcept
{
    const auto fn = ResolveOrdinal_851();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue22);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#391); intentionally absent from live runtime. (ord=852 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#391)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_852Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 852U);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=853 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_853 = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, void* context, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_853, LoadError> ResolveOrdinal_853() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_853>(s_cache, ModuleName, 853U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_853(const void* inputBuffer, void* context, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_853();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, context, value);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#260); intentionally absent from live runtime. (ord=854 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#260)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_854Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 854U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#423); intentionally absent from live runtime. (ord=856 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#423)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_856Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 856U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#426); intentionally absent from live runtime. (ord=857 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#426)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_857Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 857U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#392); intentionally absent from live runtime. (ord=858 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#392)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_858Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 858U);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=859 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_859 = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_859, LoadError> ResolveOrdinal_859() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_859>(s_cache, ModuleName, 859U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_859(std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_859();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=860 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_860 = std::int32_t(CBNT_WINAPI*)(const wchar_t* text, void* context, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_860, LoadError> ResolveOrdinal_860() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_860>(s_cache, ModuleName, 860U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_860(const wchar_t* text, void* context, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_860();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, context, outPointer);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#261); intentionally absent from live runtime. (ord=861 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#261)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_861Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 861U);
}
/// @brief Thunk resolved to SHCompareIDsFull (exact x86_bytes=16, Rule-0). (ord=862 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_862 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, void* context, void* context2, std::int32_t* outStatus);
[[nodiscard]] inline std::expected<TFnOrdinal_862, LoadError> ResolveOrdinal_862() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_862>(s_cache, ModuleName, 862U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_862(std::uintptr_t contextValue, void* context, void* context2, std::int32_t* outStatus) noexcept
{
    const auto fn = ResolveOrdinal_862();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, context, context2, outStatus);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#262); intentionally absent from live runtime. (ord=863 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#262)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_863Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 863U);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=864 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_864 = std::int32_t(CBNT_WINAPI*)(HICON icon, std::int32_t value, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_864, LoadError> ResolveOrdinal_864() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_864>(s_cache, ModuleName, 864U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_864(HICON icon, std::int32_t value, void* context) noexcept
{
    const auto fn = ResolveOrdinal_864();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(icon, value, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=865 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_865 = std::int32_t(CBNT_WINAPI*)(const wchar_t* text);
[[nodiscard]] inline std::expected<TFnOrdinal_865, LoadError> ResolveOrdinal_865() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_865>(s_cache, ModuleName, 865U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_865(const wchar_t* text) noexcept
{
    const auto fn = ResolveOrdinal_865();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=866 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_866 = const char*(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5);
[[nodiscard]] inline std::expected<TFnOrdinal_866, LoadError> ResolveOrdinal_866() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_866>(s_cache, ModuleName, 866U);
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeOrdinal_866(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5) noexcept
{
    const auto fn = ResolveOrdinal_866();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue22, contextValue3, contextValue4, contextValue5);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#263); intentionally absent from live runtime. (ord=867 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#263)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_867Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 867U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#264); intentionally absent from live runtime. (ord=868 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#264)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_868Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 868U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#384); intentionally absent from live runtime. (ord=869 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#384)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_869Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 869U);
}
/// @brief Dynamic wrapper for `Ordinal #870` (ord=870 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=0B).
using TFnOrdinal_870 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_870, LoadError> ResolveOrdinal_870() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_870>(s_cache, ModuleName, 870U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_870() noexcept
{
    const auto fn = ResolveOrdinal_870();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `Ordinal #871` (ord=871 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=0B).
using TFnOrdinal_871 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_871, LoadError> ResolveOrdinal_871() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_871>(s_cache, ModuleName, 871U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_871() noexcept
{
    const auto fn = ResolveOrdinal_871();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#265); intentionally absent from live runtime. (ord=872 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#265)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_872Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 872U);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=873 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_873 = std::uintptr_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22);
[[nodiscard]] inline std::expected<TFnOrdinal_873, LoadError> ResolveOrdinal_873() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_873>(s_cache, ModuleName, 873U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_873(void* context, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22) noexcept
{
    const auto fn = ResolveOrdinal_873();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue, contextValue2, contextValue22);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=874 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_874 = std::int32_t(CBNT_WINAPI*)(void** outPointer, std::uint32_t flags, void** outPointer2);
[[nodiscard]] inline std::expected<TFnOrdinal_874, LoadError> ResolveOrdinal_874() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_874>(s_cache, ModuleName, 874U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_874(void** outPointer, std::uint32_t flags, void** outPointer2) noexcept
{
    const auto fn = ResolveOrdinal_874();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer, flags, outPointer2);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=875 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_875 = std::int32_t(CBNT_WINAPI*)(std::int32_t value, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_875, LoadError> ResolveOrdinal_875() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_875>(s_cache, ModuleName, 875U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_875(std::int32_t value, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_875();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=876 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_876 = std::int32_t(CBNT_WINAPI*)(void* context, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_876, LoadError> ResolveOrdinal_876() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_876>(s_cache, ModuleName, 876U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_876(void* context, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_876();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=877 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_877 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, std::int32_t value, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_877, LoadError> ResolveOrdinal_877() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_877>(s_cache, ModuleName, 877U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_877(void* context, void* context2, std::int32_t value, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_877();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, value, outPointer);
}
/// @brief RSDS shell32.pdb GetDataIndexFromFolderType + SysWOW64 lea esi,[ebp+10h] by-value GUID (28B stdcall). (ord=878 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_878 = std::int32_t(CBNT_WINAPI*)(void* folderData, std::int32_t flags, GUID folderTypeId, std::int32_t* outIndex);
[[nodiscard]] inline std::expected<TFnOrdinal_878, LoadError> ResolveOrdinal_878() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_878>(s_cache, ModuleName, 878U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_878(void* folderData, std::int32_t flags, GUID folderTypeId, std::int32_t* outIndex) noexcept
{
    const auto fn = ResolveOrdinal_878();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(folderData, flags, folderTypeId, outIndex);
}
/// @brief Thunk resolved to CreateAutoListParser (exact x86_bytes=8, Rule-0). (ord=880 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_880 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_880, LoadError> ResolveOrdinal_880() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_880>(s_cache, ModuleName, 880U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_880(void* context, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_880();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=881 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_881 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, void* context, std::uint32_t flags2, void* context2, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_881, LoadError> ResolveOrdinal_881() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_881>(s_cache, ModuleName, 881U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_881(std::uint32_t flags, void* context, std::uint32_t flags2, void* context2, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_881();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, context, flags2, context2, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=882 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_882 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, void* context, std::uint32_t flags2, void* context2, std::int32_t value, std::int32_t value2, HANDLE handle);
[[nodiscard]] inline std::expected<TFnOrdinal_882, LoadError> ResolveOrdinal_882() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_882>(s_cache, ModuleName, 882U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_882(std::uint32_t flags, void* context, std::uint32_t flags2, void* context2, std::int32_t value, std::int32_t value2, HANDLE handle) noexcept
{
    const auto fn = ResolveOrdinal_882();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, context, flags2, context2, value, value2, handle);
}
/// @brief Dynamic wrapper for `Ordinal #883` (ord=883 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnOrdinal_883 = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, std::uint16_t* outputWords, std::uint32_t* outValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_883, LoadError> ResolveOrdinal_883() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_883>(s_cache, ModuleName, 883U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_883(const std::uint16_t* inputWords, std::uint16_t* outputWords, std::uint32_t* outValue, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_883();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, outputWords, outValue, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=884 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_884 = std::int32_t(CBNT_WINAPI*)(HWND window, void* context, const void* inputBuffer, std::int32_t value, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_884, LoadError> ResolveOrdinal_884() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_884>(s_cache, ModuleName, 884U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_884(HWND window, void* context, const void* inputBuffer, std::int32_t value, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_884();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, context, inputBuffer, value, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=885 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_885 = void(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_885, LoadError> ResolveOrdinal_885() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_885>(s_cache, ModuleName, 885U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_885(void* context) noexcept
{
    const auto fn = ResolveOrdinal_885();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=886 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_886 = std::int32_t(CBNT_WINAPI*)(HWND window, void* context, const void* inputBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_886, LoadError> ResolveOrdinal_886() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_886>(s_cache, ModuleName, 886U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_886(HWND window, void* context, const void* inputBuffer) noexcept
{
    const auto fn = ResolveOrdinal_886();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, context, inputBuffer);
}
/// @brief Thunk resolved to SHExtCoCreateInstanceCheckCategory (exact x86_bytes=28, Rule-0). (ord=887 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_887 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, void* context3, std::uint32_t flags, std::int32_t value, void* context4, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_887, LoadError> ResolveOrdinal_887() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_887>(s_cache, ModuleName, 887U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_887(void* context, void* context2, void* context3, std::uint32_t flags, std::int32_t value, void* context4, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_887();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, context3, flags, value, context4, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=888 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_888 = std::uintptr_t(CBNT_WINAPI*)(HWND window);
[[nodiscard]] inline std::expected<TFnOrdinal_888, LoadError> ResolveOrdinal_888() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_888>(s_cache, ModuleName, 888U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_888(HWND window) noexcept
{
    const auto fn = ResolveOrdinal_888();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#474); intentionally absent from live runtime. (ord=889 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#474)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_889Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 889U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#475); intentionally absent from live runtime. (ord=890 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#475)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_890Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 890U);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=891 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_891 = std::int32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_891, LoadError> ResolveOrdinal_891() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_891>(s_cache, ModuleName, 891U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_891(void* context) noexcept
{
    const auto fn = ResolveOrdinal_891();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#476); intentionally absent from live runtime. (ord=892 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#476)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_892Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 892U);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=893 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_893 = std::int32_t(CBNT_WINAPI*)(HWND window, const wchar_t* text, const wchar_t* text2, const wchar_t* text3, const wchar_t* text4, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_893, LoadError> ResolveOrdinal_893() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_893>(s_cache, ModuleName, 893U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_893(HWND window, const wchar_t* text, const wchar_t* text2, const wchar_t* text3, const wchar_t* text4, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_893();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, text, text2, text3, text4, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=894 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_894 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, const std::uint16_t* inputWords, std::int32_t value, const std::uint16_t* inputWords2, std::uint32_t flags, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_894, LoadError> ResolveOrdinal_894() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_894>(s_cache, ModuleName, 894U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_894(void* context, void* context2, const std::uint16_t* inputWords, std::int32_t value, const std::uint16_t* inputWords2, std::uint32_t flags, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_894();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, inputWords, value, inputWords2, flags, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=895 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_895 = std::int32_t(CBNT_WINAPI*)(void* context, char* ansiBuffer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_895, LoadError> ResolveOrdinal_895() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_895>(s_cache, ModuleName, 895U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_895(void* context, char* ansiBuffer, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_895();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, ansiBuffer, value);
}
/// @brief RSDS shell32.pdb ClearDestinationsForAllApps (4B stdcall). (ord=896 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_896 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_896, LoadError> ResolveOrdinal_896() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_896>(s_cache, ModuleName, 896U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_896(std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_896();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=897 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_897 = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_897, LoadError> ResolveOrdinal_897() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_897>(s_cache, ModuleName, 897U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_897(void* context, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_897();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=898 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_898 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, wchar_t* buffer, std::uintptr_t contextValue22, std::int32_t value, std::uintptr_t contextValue3, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnOrdinal_898, LoadError> ResolveOrdinal_898() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_898>(s_cache, ModuleName, 898U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_898(std::uintptr_t contextValue, std::uintptr_t contextValue2, wchar_t* buffer, std::uintptr_t contextValue22, std::int32_t value, std::uintptr_t contextValue3, std::int32_t value2) noexcept
{
    const auto fn = ResolveOrdinal_898();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, buffer, contextValue22, value, contextValue3, value2);
}
/// @brief RSDS shell32.pdb SetExplorerServerMode (4B stdcall). (ord=899 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_899 = std::int32_t(CBNT_WINAPI*)(std::int32_t mode);
[[nodiscard]] inline std::expected<TFnOrdinal_899, LoadError> ResolveOrdinal_899() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_899>(s_cache, ModuleName, 899U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_899(std::int32_t mode) noexcept
{
    const auto fn = ResolveOrdinal_899();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mode);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=900 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_900 = std::int32_t(CBNT_WINAPI*)(std::uint64_t* outQword, std::uintptr_t contextValue, std::uint64_t* outQword2, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_900, LoadError> ResolveOrdinal_900() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_900>(s_cache, ModuleName, 900U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_900(std::uint64_t* outQword, std::uintptr_t contextValue, std::uint64_t* outQword2, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveOrdinal_900();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outQword, contextValue, outQword2, contextValue2);
}
/// @brief Dynamic wrapper for `Ordinal #901` (ord=901 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=8B).
using TFnOrdinal_901 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_901, LoadError> ResolveOrdinal_901() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_901>(s_cache, ModuleName, 901U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_901(std::uint32_t flags, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_901();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, value);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#473); intentionally absent from live runtime. (ord=902 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#473)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_902Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 902U);
}
/// @brief Exact-width types verified against SysWOW64 ret 32 & Build 26340 decomp (Rule-0). (ord=903 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=32B)
using TFnOrdinal_903 = std::int32_t(CBNT_WINAPI*)(std::uint16_t* outputWords, const wchar_t* text, const wchar_t* text2, wchar_t* buffer, std::int32_t value, std::int32_t value2, std::int32_t value3, std::int32_t value4);
[[nodiscard]] inline std::expected<TFnOrdinal_903, LoadError> ResolveOrdinal_903() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_903>(s_cache, ModuleName, 903U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_903(std::uint16_t* outputWords, const wchar_t* text, const wchar_t* text2, wchar_t* buffer, std::int32_t value, std::int32_t value2, std::int32_t value3, std::int32_t value4) noexcept
{
    const auto fn = ResolveOrdinal_903();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputWords, text, text2, buffer, value, value2, value3, value4);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=904 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_904 = std::int32_t(CBNT_WINAPI*)(std::int32_t value, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnOrdinal_904, LoadError> ResolveOrdinal_904() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_904>(s_cache, ModuleName, 904U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_904(std::int32_t value, std::int32_t value2) noexcept
{
    const auto fn = ResolveOrdinal_904();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, value2);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=905 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_905 = std::int32_t(CBNT_WINAPI*)(std::int32_t value, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_905, LoadError> ResolveOrdinal_905() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_905>(s_cache, ModuleName, 905U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_905(std::int32_t value, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_905();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, outValue);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=906 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_906 = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_906, LoadError> ResolveOrdinal_906() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_906>(s_cache, ModuleName, 906U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_906() noexcept
{
    const auto fn = ResolveOrdinal_906();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=907 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_907 = std::int32_t(CBNT_WINAPI*)(std::int32_t value, std::size_t size, std::uint16_t* outputWords, std::int32_t* outStatus, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_907, LoadError> ResolveOrdinal_907() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_907>(s_cache, ModuleName, 907U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_907(std::int32_t value, std::size_t size, std::uint16_t* outputWords, std::int32_t* outStatus, void* context) noexcept
{
    const auto fn = ResolveOrdinal_907();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, size, outputWords, outStatus, context);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#477); intentionally absent from live runtime. (ord=909 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#477)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_909Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 909U);
}
/// @brief RSDS shell32.pdb CreateDateGroupDescription (20B stdcall). (ord=910 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_910 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, const FILETIME* startFileTime, const FILETIME* endFileTime, const GUID* iid, void** outGroupDesc);
[[nodiscard]] inline std::expected<TFnOrdinal_910, LoadError> ResolveOrdinal_910() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_910>(s_cache, ModuleName, 910U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_910(std::uint32_t flags, const FILETIME* startFileTime, const FILETIME* endFileTime, const GUID* iid, void** outGroupDesc) noexcept
{
    const auto fn = ResolveOrdinal_910();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, startFileTime, endFileTime, iid, outGroupDesc);
}
/// @brief Dynamic wrapper for `Ordinal #911` (ord=911 | minBuild=26100 | abi=pdb_cpp_oracle_verified).
using TFnOrdinal_911 = std::int32_t(CBNT_WINAPI*)(void* objectContext, void* context, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_911, LoadError> ResolveOrdinal_911() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_911>(s_cache, ModuleName, 911U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_911(void* objectContext, void* context, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_911();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, context, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=912 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_912 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, const std::uint16_t* inputWords, wchar_t* buffer, void* context, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnOrdinal_912, LoadError> ResolveOrdinal_912() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_912>(s_cache, ModuleName, 912U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_912(std::uint32_t flags, const std::uint16_t* inputWords, wchar_t* buffer, void* context, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveOrdinal_912();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, inputWords, buffer, context, outQword);
}
/// @brief Thunk resolved to CreateUniqueName (exact x86_bytes=20, Rule-0). (ord=913 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_913 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, char ch, std::uint32_t flags, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_913, LoadError> ResolveOrdinal_913() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_913>(s_cache, ModuleName, 913U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_913(void* context, const wchar_t* text, char ch, std::uint32_t flags, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_913();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, ch, flags, outPointer);
}
/// @brief Dynamic wrapper for `Ordinal #914` (ord=914 | minBuild=26100 | abi=pdb_cpp_oracle_verified).
using TFnOrdinal_914 = std::int32_t(CBNT_WINAPI*)(void* context, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_914, LoadError> ResolveOrdinal_914() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_914>(s_cache, ModuleName, 914U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_914(void* context, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_914();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=915 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_915 = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value, const void* inputBuffer, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_915, LoadError> ResolveOrdinal_915() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_915>(s_cache, ModuleName, 915U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_915(void* context, std::int32_t value, const void* inputBuffer, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_915();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value, inputBuffer, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=916 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_916 = std::int32_t(CBNT_WINAPI*)(std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnOrdinal_916, LoadError> ResolveOrdinal_916() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_916>(s_cache, ModuleName, 916U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_916(std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveOrdinal_916();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outQword);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=922 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_922 = std::uintptr_t(CBNT_WINAPI*)(void* context, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_922, LoadError> ResolveOrdinal_922() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_922>(s_cache, ModuleName, 922U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_922(void* context, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_922();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=923 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_923 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, void* context3);
[[nodiscard]] inline std::expected<TFnOrdinal_923, LoadError> ResolveOrdinal_923() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_923>(s_cache, ModuleName, 923U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_923(void* context, void* context2, void* context3) noexcept
{
    const auto fn = ResolveOrdinal_923();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, context3);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=924 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_924 = std::int32_t(CBNT_WINAPI*)(void* context, const std::uint16_t* inputWords, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_924, LoadError> ResolveOrdinal_924() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_924>(s_cache, ModuleName, 924U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_924(void* context, const std::uint16_t* inputWords, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_924();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputWords, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=927 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_927 = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value, std::uintptr_t contextValue, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_927, LoadError> ResolveOrdinal_927() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_927>(s_cache, ModuleName, 927U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_927(void* context, std::int32_t value, std::uintptr_t contextValue, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_927();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value, contextValue, inputBuffer, outPointer);
}
/// @brief Thunk resolved to SHCreateTransferFallback (exact x86_bytes=12, Rule-0). (ord=928 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_928 = std::int32_t(CBNT_WINAPI*)(void* context, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_928, LoadError> ResolveOrdinal_928() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_928>(s_cache, ModuleName, 928U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_928(void* context, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_928();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputBuffer, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=930 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_930 = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* text);
[[nodiscard]] inline std::expected<TFnOrdinal_930, LoadError> ResolveOrdinal_930() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_930>(s_cache, ModuleName, 930U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_930(const wchar_t* text) noexcept
{
    const auto fn = ResolveOrdinal_930();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=932 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_932 = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnOrdinal_932, LoadError> ResolveOrdinal_932() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_932>(s_cache, ModuleName, 932U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_932(const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveOrdinal_932();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=933 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_933 = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_933, LoadError> ResolveOrdinal_933() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_933>(s_cache, ModuleName, 933U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_933(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_933();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, inputWords2, outPointer);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=938 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_938 = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_938, LoadError> ResolveOrdinal_938() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_938>(s_cache, ModuleName, 938U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_938() noexcept
{
    const auto fn = ResolveOrdinal_938();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=939 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_939 = std::int32_t(CBNT_WINAPI*)(std::int32_t value, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_939, LoadError> ResolveOrdinal_939() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_939>(s_cache, ModuleName, 939U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_939(std::int32_t value, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_939();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, inputBuffer, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=940 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_940 = void(CBNT_WINAPI*)(const std::uint16_t* inputWords, void* context, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_940, LoadError> ResolveOrdinal_940() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_940>(s_cache, ModuleName, 940U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_940(const std::uint16_t* inputWords, void* context, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_940();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(inputWords, context, value);
    return {};
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=943 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_943 = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_943, LoadError> ResolveOrdinal_943() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_943>(s_cache, ModuleName, 943U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_943() noexcept
{
    const auto fn = ResolveOrdinal_943();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=944 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_944 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, void* context, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_944, LoadError> ResolveOrdinal_944() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_944>(s_cache, ModuleName, 944U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_944(std::uint32_t flags, void* context, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_944();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, context, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=945 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_945 = std::int32_t(CBNT_WINAPI*)(void* context, HWND window);
[[nodiscard]] inline std::expected<TFnOrdinal_945, LoadError> ResolveOrdinal_945() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_945>(s_cache, ModuleName, 945U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_945(void* context, HWND window) noexcept
{
    const auto fn = ResolveOrdinal_945();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, window);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=946 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_946 = std::int32_t(CBNT_WINAPI*)(const wchar_t* text, std::uint64_t* outQword, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_946, LoadError> ResolveOrdinal_946() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_946>(s_cache, ModuleName, 946U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_946(const wchar_t* text, std::uint64_t* outQword, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_946();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, outQword, outValue);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=947 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_947 = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_947, LoadError> ResolveOrdinal_947() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_947>(s_cache, ModuleName, 947U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_947() noexcept
{
    const auto fn = ResolveOrdinal_947();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=948 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_948 = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_948, LoadError> ResolveOrdinal_948() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_948>(s_cache, ModuleName, 948U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_948() noexcept
{
    const auto fn = ResolveOrdinal_948();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=949 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_949 = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_949, LoadError> ResolveOrdinal_949() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_949>(s_cache, ModuleName, 949U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_949() noexcept
{
    const auto fn = ResolveOrdinal_949();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=950 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_950 = std::uintptr_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_950, LoadError> ResolveOrdinal_950() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_950>(s_cache, ModuleName, 950U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_950(void* context) noexcept
{
    const auto fn = ResolveOrdinal_950();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=951 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_951 = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_951, LoadError> ResolveOrdinal_951() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_951>(s_cache, ModuleName, 951U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_951() noexcept
{
    const auto fn = ResolveOrdinal_951();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=952 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_952 = std::uintptr_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_952, LoadError> ResolveOrdinal_952() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_952>(s_cache, ModuleName, 952U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_952(void* context) noexcept
{
    const auto fn = ResolveOrdinal_952();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=953 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_953 = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_953, LoadError> ResolveOrdinal_953() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_953>(s_cache, ModuleName, 953U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_953() noexcept
{
    const auto fn = ResolveOrdinal_953();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=970 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_970 = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, char* ansiBuffer, std::uint32_t flags, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_970, LoadError> ResolveOrdinal_970() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_970>(s_cache, ModuleName, 970U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_970(wchar_t* buffer, char* ansiBuffer, std::uint32_t flags, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_970();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, ansiBuffer, flags, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=971 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_971 = std::int32_t(CBNT_WINAPI*)(char* ansiBuffer, const std::uint16_t* inputWords, std::int32_t value, const wchar_t* text, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_971, LoadError> ResolveOrdinal_971() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_971>(s_cache, ModuleName, 971U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_971(char* ansiBuffer, const std::uint16_t* inputWords, std::int32_t value, const wchar_t* text, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_971();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiBuffer, inputWords, value, text, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=972 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_972 = std::int32_t(CBNT_WINAPI*)(std::int32_t value, void* context, std::int32_t value2, std::int32_t value3, void* context2, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_972, LoadError> ResolveOrdinal_972() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_972>(s_cache, ModuleName, 972U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_972(std::int32_t value, void* context, std::int32_t value2, std::int32_t value3, void* context2, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_972();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, context, value2, value3, context2, outPointer);
}
/// @brief RSDS shell32.pdb TestHook_SimpleShellMessageBox (16B stdcall). (ord=2000 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_2000 = std::int32_t(CBNT_WINAPI*)(HWND ownerWindow, const wchar_t* text, const wchar_t* caption, std::uint32_t type);
[[nodiscard]] inline std::expected<TFnOrdinal_2000, LoadError> ResolveOrdinal_2000() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_2000>(s_cache, ModuleName, 2000U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_2000(HWND ownerWindow, const wchar_t* text, const wchar_t* caption, std::uint32_t type) noexcept
{
    const auto fn = ResolveOrdinal_2000();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ownerWindow, text, caption, type);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=2001 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_2001 = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_2001, LoadError> ResolveOrdinal_2001() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_2001>(s_cache, ModuleName, 2001U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_2001() noexcept
{
    const auto fn = ResolveOrdinal_2001();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief PDB-named `shell32!IconOverlayManagerTerminate` (SysWOW64 `_IconOverlayManagerTerminate@0`). (ord=2002 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_2002 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_2002, LoadError> ResolveOrdinal_2002() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_2002>(s_cache, ModuleName, 2002U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_2002() noexcept
{
    const auto fn = ResolveOrdinal_2002();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Standard RunDLL32 entry verified via SysWOW64 `_AppCompat_RunDLLW@16`. (ord=255 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnAppCompat_RunDLLW = void(CBNT_WINAPI*)(HWND hwnd, HINSTANCE instance, const wchar_t* cmdLine, std::int32_t cmdShow);
[[nodiscard]] inline std::expected<TFnAppCompat_RunDLLW, LoadError> ResolveAppCompat_RunDLLW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAppCompat_RunDLLW>(s_cache, ModuleName, "AppCompat_RunDLLW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeAppCompat_RunDLLW(HWND hwnd, HINSTANCE instance, const wchar_t* cmdLine, std::int32_t cmdShow) noexcept
{
    const auto fn = ResolveAppCompat_RunDLLW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hwnd, instance, cmdLine, cmdShow);
    return {};
}
/// @brief Dynamic wrapper for `AssocCreateForClasses` (ord=263 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnAssocCreateForClasses = std::int32_t(CBNT_WINAPI*)(const void* rgClasses, std::uint32_t cClasses, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnAssocCreateForClasses, LoadError> ResolveAssocCreateForClasses() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAssocCreateForClasses>(s_cache, ModuleName, "AssocCreateForClasses");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAssocCreateForClasses(const void* rgClasses, std::uint32_t cClasses, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveAssocCreateForClasses();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rgClasses, cClasses, riid, ppv);
}
/// @brief Dynamic wrapper for `AssocElemCreateForKey` (ord=267 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnAssocElemCreateForKey = const char*(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, void** outPointer);
[[nodiscard]] inline std::expected<TFnAssocElemCreateForKey, LoadError> ResolveAssocElemCreateForKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAssocElemCreateForKey>(s_cache, ModuleName, "AssocElemCreateForKey");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeAssocElemCreateForKey(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, void** outPointer) noexcept
{
    const auto fn = ResolveAssocElemCreateForKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3, outPointer);
}
/// @brief Dynamic wrapper for `AssocGetDetailsOfPropKey` (ord=268 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnAssocGetDetailsOfPropKey = std::int32_t(CBNT_WINAPI*)(void* psf, const void* pidl, const void* pkey, void* pv, std::int32_t* pfFoundPropKey);
[[nodiscard]] inline std::expected<TFnAssocGetDetailsOfPropKey, LoadError> ResolveAssocGetDetailsOfPropKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAssocGetDetailsOfPropKey>(s_cache, ModuleName, "AssocGetDetailsOfPropKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAssocGetDetailsOfPropKey(void* psf, const void* pidl, const void* pkey, void* pv, std::int32_t* pfFoundPropKey) noexcept
{
    const auto fn = ResolveAssocGetDetailsOfPropKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psf, pidl, pkey, pv, pfFoundPropKey);
}
/// @brief Dynamic wrapper for `CDefFolderMenu_Create2` (ord=701 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnCDefFolderMenu_Create2 = std::int32_t(CBNT_WINAPI*)(const void* pidlFolder, HWND hwnd, std::uint32_t cidl, const void* apidl, void* psf, void* pfn, std::uint32_t nKeys, const HKEY* ahkeys, void** ppcm);
[[nodiscard]] inline std::expected<TFnCDefFolderMenu_Create2, LoadError> ResolveCDefFolderMenu_Create2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCDefFolderMenu_Create2>(s_cache, ModuleName, "CDefFolderMenu_Create2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCDefFolderMenu_Create2(const void* pidlFolder, HWND hwnd, std::uint32_t cidl, const void* apidl, void* psf, void* pfn, std::uint32_t nKeys, const HKEY* ahkeys, void** ppcm) noexcept
{
    const auto fn = ResolveCDefFolderMenu_Create2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidlFolder, hwnd, cidl, apidl, psf, pfn, nKeys, ahkeys, ppcm);
}
/// @brief Dynamic wrapper for `CIDLData_CreateFromIDArray` (ord=83 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCIDLData_CreateFromIDArray = std::int32_t(CBNT_WINAPI*)(const void* pidlFolder, std::uint32_t cidl, const void* apidl, void** ppdtobj);
[[nodiscard]] inline std::expected<TFnCIDLData_CreateFromIDArray, LoadError> ResolveCIDLData_CreateFromIDArray() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCIDLData_CreateFromIDArray>(s_cache, ModuleName, "CIDLData_CreateFromIDArray");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCIDLData_CreateFromIDArray(const void* pidlFolder, std::uint32_t cidl, const void* apidl, void** ppdtobj) noexcept
{
    const auto fn = ResolveCIDLData_CreateFromIDArray();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidlFolder, cidl, apidl, ppdtobj);
}
/// @brief Dynamic wrapper for `CStorageItem_GetValidatedStorageItemObject` (ord=937 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCStorageItem_GetValidatedStorageItemObject = std::int32_t(CBNT_WINAPI*)(void* objectContext, const std::uint16_t* inputWords, void* context, void** outPointer);
[[nodiscard]] inline std::expected<TFnCStorageItem_GetValidatedStorageItemObject, LoadError> ResolveCStorageItem_GetValidatedStorageItemObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStorageItem_GetValidatedStorageItemObject>(s_cache, ModuleName, "CStorageItem_GetValidatedStorageItemObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCStorageItem_GetValidatedStorageItemObject(void* objectContext, const std::uint16_t* inputWords, void* context, void** outPointer) noexcept
{
    const auto fn = ResolveCStorageItem_GetValidatedStorageItemObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, inputWords, context, outPointer);
}
/// @brief Dynamic wrapper for `CallFileCopyHook` (ord=269 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnCallFileCopyHook = std::uint32_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue, std::uint32_t flags, std::uint16_t codeUnit, const wchar_t* pwszSrc, std::int32_t value, const wchar_t* wideText, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnCallFileCopyHook, LoadError> ResolveCallFileCopyHook() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCallFileCopyHook>(s_cache, ModuleName, "CallFileCopyHook");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCallFileCopyHook(void* context, std::uintptr_t contextValue, std::uint32_t flags, std::uint16_t codeUnit, const wchar_t* pwszSrc, std::int32_t value, const wchar_t* wideText, std::int32_t value2) noexcept
{
    const auto fn = ResolveCallFileCopyHook();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue, flags, codeUnit, pwszSrc, value, wideText, value2);
}
/// @brief Dynamic wrapper for `CheckEscapesW` (ord=272 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCheckEscapesW = void(CBNT_WINAPI*)(char* buffer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCheckEscapesW, LoadError> ResolveCheckEscapesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCheckEscapesW>(s_cache, ModuleName, "CheckEscapesW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCheckEscapesW(char* buffer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveCheckEscapesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(buffer, flags);
    return {};
}
/// @brief Dynamic wrapper for `CommandLineToArgvW` (ord=273 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCommandLineToArgvW = void*(CBNT_WINAPI*)(const wchar_t* cmdLine, std::int32_t* pNumArgs);
[[nodiscard]] inline std::expected<TFnCommandLineToArgvW, LoadError> ResolveCommandLineToArgvW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCommandLineToArgvW>(s_cache, ModuleName, "CommandLineToArgvW");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCommandLineToArgvW(const wchar_t* cmdLine, std::int32_t* pNumArgs) noexcept
{
    const auto fn = ResolveCommandLineToArgvW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cmdLine, pNumArgs);
}
/// @brief Dynamic wrapper for `Control_RunDLL` (ord=274 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnControl_RunDLL = void(CBNT_WINAPI*)(HWND window, HINSTANCE instance, const char* pszSrc, std::int32_t value);
[[nodiscard]] inline std::expected<TFnControl_RunDLL, LoadError> ResolveControl_RunDLL() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnControl_RunDLL>(s_cache, ModuleName, "Control_RunDLL");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeControl_RunDLL(HWND window, HINSTANCE instance, const char* pszSrc, std::int32_t value) noexcept
{
    const auto fn = ResolveControl_RunDLL();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(window, instance, pszSrc, value);
    return {};
}
/// @brief Dynamic wrapper for `Control_RunDLLA` (ord=275 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnControl_RunDLLA = void(CBNT_WINAPI*)(HWND window, HINSTANCE instance, const char* pszSrc, std::int32_t value);
[[nodiscard]] inline std::expected<TFnControl_RunDLLA, LoadError> ResolveControl_RunDLLA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnControl_RunDLLA>(s_cache, ModuleName, "Control_RunDLLA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeControl_RunDLLA(HWND window, HINSTANCE instance, const char* pszSrc, std::int32_t value) noexcept
{
    const auto fn = ResolveControl_RunDLLA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(window, instance, pszSrc, value);
    return {};
}
/// @brief Dynamic wrapper for `Control_RunDLLAsUserW` (ord=276 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnControl_RunDLLAsUserW = std::uintptr_t(CBNT_WINAPI*)(HWND window, HINSTANCE instance, std::uint16_t* outputWords, std::int32_t value);
[[nodiscard]] inline std::expected<TFnControl_RunDLLAsUserW, LoadError> ResolveControl_RunDLLAsUserW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnControl_RunDLLAsUserW>(s_cache, ModuleName, "Control_RunDLLAsUserW");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeControl_RunDLLAsUserW(HWND window, HINSTANCE instance, std::uint16_t* outputWords, std::int32_t value) noexcept
{
    const auto fn = ResolveControl_RunDLLAsUserW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, instance, outputWords, value);
}
/// @brief Dynamic wrapper for `Control_RunDLLW` (ord=277 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnControl_RunDLLW = void(CBNT_WINAPI*)(HWND window, HINSTANCE instance, std::uint16_t* pwszDst, std::int32_t value);
[[nodiscard]] inline std::expected<TFnControl_RunDLLW, LoadError> ResolveControl_RunDLLW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnControl_RunDLLW>(s_cache, ModuleName, "Control_RunDLLW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeControl_RunDLLW(HWND window, HINSTANCE instance, std::uint16_t* pwszDst, std::int32_t value) noexcept
{
    const auto fn = ResolveControl_RunDLLW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(window, instance, pwszDst, value);
    return {};
}
/// @brief Dynamic wrapper for `CreateStorageItemFromPath_FullTrustCaller` (ord=935 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCreateStorageItemFromPath_FullTrustCaller = std::int32_t(CBNT_WINAPI*)(wchar_t* wideBuffer, std::uint32_t flags, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnCreateStorageItemFromPath_FullTrustCaller, LoadError> ResolveCreateStorageItemFromPath_FullTrustCaller() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateStorageItemFromPath_FullTrustCaller>(s_cache, ModuleName, "CreateStorageItemFromPath_FullTrustCaller");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateStorageItemFromPath_FullTrustCaller(wchar_t* wideBuffer, std::uint32_t flags, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveCreateStorageItemFromPath_FullTrustCaller();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideBuffer, flags, inputBuffer, outPointer);
}
/// @brief Dynamic wrapper for `CreateStorageItemFromPath_FullTrustCaller_ForPackage` (ord=936 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCreateStorageItemFromPath_FullTrustCaller_ForPackage = std::int32_t(CBNT_WINAPI*)(wchar_t* wideBuffer, std::uint32_t flags, const std::uint16_t* inputWords, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnCreateStorageItemFromPath_FullTrustCaller_ForPackage, LoadError> ResolveCreateStorageItemFromPath_FullTrustCaller_ForPackage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateStorageItemFromPath_FullTrustCaller_ForPackage>(s_cache, ModuleName, "CreateStorageItemFromPath_FullTrustCaller_ForPackage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateStorageItemFromPath_FullTrustCaller_ForPackage(wchar_t* wideBuffer, std::uint32_t flags, const std::uint16_t* inputWords, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveCreateStorageItemFromPath_FullTrustCaller_ForPackage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideBuffer, flags, inputWords, inputBuffer, outPointer);
}
/// @brief Dynamic wrapper for `CreateStorageItemFromPath_PartialTrustCaller` (ord=920 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCreateStorageItemFromPath_PartialTrustCaller = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, std::uint32_t flags, void* context, void** outPointer);
[[nodiscard]] inline std::expected<TFnCreateStorageItemFromPath_PartialTrustCaller, LoadError> ResolveCreateStorageItemFromPath_PartialTrustCaller() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateStorageItemFromPath_PartialTrustCaller>(s_cache, ModuleName, "CreateStorageItemFromPath_PartialTrustCaller");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateStorageItemFromPath_PartialTrustCaller(const std::uint16_t* inputWords, std::uint32_t flags, void* context, void** outPointer) noexcept
{
    const auto fn = ResolveCreateStorageItemFromPath_PartialTrustCaller();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, flags, context, outPointer);
}
/// @brief Dynamic wrapper for `CreateStorageItemFromShellItem_FullTrustCaller` (ord=921 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCreateStorageItemFromShellItem_FullTrustCaller = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnCreateStorageItemFromShellItem_FullTrustCaller, LoadError> ResolveCreateStorageItemFromShellItem_FullTrustCaller() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateStorageItemFromShellItem_FullTrustCaller>(s_cache, ModuleName, "CreateStorageItemFromShellItem_FullTrustCaller");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateStorageItemFromShellItem_FullTrustCaller(void* context, std::int32_t value, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveCreateStorageItemFromShellItem_FullTrustCaller();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value, inputBuffer, outPointer);
}
/// @brief Dynamic wrapper for `CreateStorageItemFromShellItem_FullTrustCaller_ForPackage` (ord=925 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCreateStorageItemFromShellItem_FullTrustCaller_ForPackage = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value, const std::uint16_t* inputWords, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnCreateStorageItemFromShellItem_FullTrustCaller_ForPackage, LoadError> ResolveCreateStorageItemFromShellItem_FullTrustCaller_ForPackage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateStorageItemFromShellItem_FullTrustCaller_ForPackage>(s_cache, ModuleName, "CreateStorageItemFromShellItem_FullTrustCaller_ForPackage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateStorageItemFromShellItem_FullTrustCaller_ForPackage(void* context, std::int32_t value, const std::uint16_t* inputWords, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveCreateStorageItemFromShellItem_FullTrustCaller_ForPackage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value, inputWords, inputBuffer, outPointer);
}
/// @brief Dynamic wrapper for `CreateStorageItemFromShellItem_FullTrustCaller_ForPackage_WithProcessHandle` (ord=929 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCreateStorageItemFromShellItem_FullTrustCaller_ForPackage_WithProcessHandle = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value, std::uintptr_t contextValue, HANDLE handle, void* context2, void** outPointer);
[[nodiscard]] inline std::expected<TFnCreateStorageItemFromShellItem_FullTrustCaller_ForPackage_WithProcessHandle, LoadError> ResolveCreateStorageItemFromShellItem_FullTrustCaller_ForPackage_WithProcessHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateStorageItemFromShellItem_FullTrustCaller_ForPackage_WithProcessHandle>(s_cache, ModuleName, "CreateStorageItemFromShellItem_FullTrustCaller_ForPackage_WithProcessHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateStorageItemFromShellItem_FullTrustCaller_ForPackage_WithProcessHandle(void* context, std::int32_t value, std::uintptr_t contextValue, HANDLE handle, void* context2, void** outPointer) noexcept
{
    const auto fn = ResolveCreateStorageItemFromShellItem_FullTrustCaller_ForPackage_WithProcessHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value, contextValue, handle, context2, outPointer);
}
/// @brief Dynamic wrapper for `CreateStorageItemFromShellItem_FullTrustCaller_UseImplicitFlagsAndPackage` (ord=931 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCreateStorageItemFromShellItem_FullTrustCaller_UseImplicitFlagsAndPackage = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnCreateStorageItemFromShellItem_FullTrustCaller_UseImplicitFlagsAndPackage, LoadError> ResolveCreateStorageItemFromShellItem_FullTrustCaller_UseImplicitFlagsAndPackage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateStorageItemFromShellItem_FullTrustCaller_UseImplicitFlagsAndPackage>(s_cache, ModuleName, "CreateStorageItemFromShellItem_FullTrustCaller_UseImplicitFlagsAndPackage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateStorageItemFromShellItem_FullTrustCaller_UseImplicitFlagsAndPackage(void* context, std::int32_t value, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveCreateStorageItemFromShellItem_FullTrustCaller_UseImplicitFlagsAndPackage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value, inputBuffer, outPointer);
}
/// @brief Dynamic wrapper for `DAD_AutoScroll` (ord=129 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnDAD_AutoScroll = std::int32_t(CBNT_WINAPI*)(HWND hwnd, void* pad, const POINT* pptNow);
[[nodiscard]] inline std::expected<TFnDAD_AutoScroll, LoadError> ResolveDAD_AutoScroll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDAD_AutoScroll>(s_cache, ModuleName, "DAD_AutoScroll");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDAD_AutoScroll(HWND hwnd, void* pad, const POINT* pptNow) noexcept
{
    const auto fn = ResolveDAD_AutoScroll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pad, pptNow);
}
/// @brief Dynamic wrapper for `DAD_DragEnterEx` (ord=131 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnDAD_DragEnterEx = std::int32_t(CBNT_WINAPI*)(HWND hwndTarget, POINT ptStart);
[[nodiscard]] inline std::expected<TFnDAD_DragEnterEx, LoadError> ResolveDAD_DragEnterEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDAD_DragEnterEx>(s_cache, ModuleName, "DAD_DragEnterEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDAD_DragEnterEx(HWND hwndTarget, POINT ptStart) noexcept
{
    const auto fn = ResolveDAD_DragEnterEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwndTarget, ptStart);
}
/// @brief Dynamic wrapper for `DAD_DragEnterEx2` (ord=22 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnDAD_DragEnterEx2 = std::int32_t(CBNT_WINAPI*)(HWND hwndTarget, POINT ptStart, void* pdtObject);
[[nodiscard]] inline std::expected<TFnDAD_DragEnterEx2, LoadError> ResolveDAD_DragEnterEx2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDAD_DragEnterEx2>(s_cache, ModuleName, "DAD_DragEnterEx2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDAD_DragEnterEx2(HWND hwndTarget, POINT ptStart, void* pdtObject) noexcept
{
    const auto fn = ResolveDAD_DragEnterEx2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwndTarget, ptStart, pdtObject);
}
/// @brief Dynamic wrapper for `DAD_DragLeave` (ord=132 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnDAD_DragLeave = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDAD_DragLeave, LoadError> ResolveDAD_DragLeave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDAD_DragLeave>(s_cache, ModuleName, "DAD_DragLeave");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDAD_DragLeave() noexcept
{
    const auto fn = ResolveDAD_DragLeave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `DAD_DragMove` (ord=134 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDAD_DragMove = std::int32_t(CBNT_WINAPI*)(POINT pt);
[[nodiscard]] inline std::expected<TFnDAD_DragMove, LoadError> ResolveDAD_DragMove() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDAD_DragMove>(s_cache, ModuleName, "DAD_DragMove");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDAD_DragMove(POINT pt) noexcept
{
    const auto fn = ResolveDAD_DragMove();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pt);
}
/// @brief Dynamic wrapper for `DAD_SetDragImage` (ord=136 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDAD_SetDragImage = std::int32_t(CBNT_WINAPI*)(void* him, POINT* pptOffset);
[[nodiscard]] inline std::expected<TFnDAD_SetDragImage, LoadError> ResolveDAD_SetDragImage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDAD_SetDragImage>(s_cache, ModuleName, "DAD_SetDragImage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDAD_SetDragImage(void* him, POINT* pptOffset) noexcept
{
    const auto fn = ResolveDAD_SetDragImage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(him, pptOffset);
}
/// @brief Dynamic wrapper for `DAD_ShowDragImage` (ord=137 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDAD_ShowDragImage = std::int32_t(CBNT_WINAPI*)(std::int32_t fShow);
[[nodiscard]] inline std::expected<TFnDAD_ShowDragImage, LoadError> ResolveDAD_ShowDragImage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDAD_ShowDragImage>(s_cache, ModuleName, "DAD_ShowDragImage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDAD_ShowDragImage(std::int32_t fShow) noexcept
{
    const auto fn = ResolveDAD_ShowDragImage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fShow);
}
/// @brief Dynamic wrapper for `DllCanUnloadNow` (ord=278 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnDllCanUnloadNow = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDllCanUnloadNow, LoadError> ResolveDllCanUnloadNow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDllCanUnloadNow>(s_cache, ModuleName, "DllCanUnloadNow");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDllCanUnloadNow() noexcept
{
    const auto fn = ResolveDllCanUnloadNow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `DllGetActivationFactory` (ord=279 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDllGetActivationFactory = std::int32_t(CBNT_WINAPI*)(std::uint32_t* ppFactory, void** outPointer);
[[nodiscard]] inline std::expected<TFnDllGetActivationFactory, LoadError> ResolveDllGetActivationFactory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDllGetActivationFactory>(s_cache, ModuleName, "DllGetActivationFactory");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDllGetActivationFactory(std::uint32_t* ppFactory, void** outPointer) noexcept
{
    const auto fn = ResolveDllGetActivationFactory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppFactory, outPointer);
}
/// @brief Dynamic wrapper for `DllGetClassObject` (ord=280 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnDllGetClassObject = std::int32_t(CBNT_WINAPI*)(const GUID* rclsid, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnDllGetClassObject, LoadError> ResolveDllGetClassObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDllGetClassObject>(s_cache, ModuleName, "DllGetClassObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDllGetClassObject(const GUID* rclsid, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveDllGetClassObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, riid, ppv);
}
/// @brief Dynamic wrapper for `DllGetVersion` (ord=281 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDllGetVersion = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnDllGetVersion, LoadError> ResolveDllGetVersion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDllGetVersion>(s_cache, ModuleName, "DllGetVersion");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDllGetVersion(std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveDllGetVersion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue);
}
/// @brief Dynamic wrapper for `DllInstall` (ord=282 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDllInstall = std::int32_t(CBNT_WINAPI*)(std::int32_t bInstall, const wchar_t* pszCmdLine);
[[nodiscard]] inline std::expected<TFnDllInstall, LoadError> ResolveDllInstall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDllInstall>(s_cache, ModuleName, "DllInstall");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDllInstall(std::int32_t bInstall, const wchar_t* pszCmdLine) noexcept
{
    const auto fn = ResolveDllInstall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bInstall, pszCmdLine);
}
/// @brief Dynamic wrapper for `DllRegisterServer` (ord=283 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnDllRegisterServer = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDllRegisterServer, LoadError> ResolveDllRegisterServer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDllRegisterServer>(s_cache, ModuleName, "DllRegisterServer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDllRegisterServer() noexcept
{
    const auto fn = ResolveDllRegisterServer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `DllUnregisterServer` (ord=284 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnDllUnregisterServer = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDllUnregisterServer, LoadError> ResolveDllUnregisterServer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDllUnregisterServer>(s_cache, ModuleName, "DllUnregisterServer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDllUnregisterServer() noexcept
{
    const auto fn = ResolveDllUnregisterServer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `DoEnvironmentSubstA` (ord=285 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDoEnvironmentSubstA = std::uint32_t(CBNT_WINAPI*)(char* pszSrc, std::uint32_t cchSrc);
[[nodiscard]] inline std::expected<TFnDoEnvironmentSubstA, LoadError> ResolveDoEnvironmentSubstA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDoEnvironmentSubstA>(s_cache, ModuleName, "DoEnvironmentSubstA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDoEnvironmentSubstA(char* pszSrc, std::uint32_t cchSrc) noexcept
{
    const auto fn = ResolveDoEnvironmentSubstA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSrc, cchSrc);
}
/// @brief Dynamic wrapper for `DoEnvironmentSubstW` (ord=286 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDoEnvironmentSubstW = std::uint32_t(CBNT_WINAPI*)(wchar_t* pszSrc, std::uint32_t cchSrc);
[[nodiscard]] inline std::expected<TFnDoEnvironmentSubstW, LoadError> ResolveDoEnvironmentSubstW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDoEnvironmentSubstW>(s_cache, ModuleName, "DoEnvironmentSubstW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDoEnvironmentSubstW(wchar_t* pszSrc, std::uint32_t cchSrc) noexcept
{
    const auto fn = ResolveDoEnvironmentSubstW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSrc, cchSrc);
}
/// @brief Dynamic wrapper for `DragAcceptFiles` (ord=287 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDragAcceptFiles = void(CBNT_WINAPI*)(HWND hWnd, std::int32_t fAccept);
[[nodiscard]] inline std::expected<TFnDragAcceptFiles, LoadError> ResolveDragAcceptFiles() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDragAcceptFiles>(s_cache, ModuleName, "DragAcceptFiles");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDragAcceptFiles(HWND hWnd, std::int32_t fAccept) noexcept
{
    const auto fn = ResolveDragAcceptFiles();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hWnd, fAccept);
    return {};
}
/// @brief Dynamic wrapper for `DragFinish` (ord=288 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDragFinish = void(CBNT_WINAPI*)(void* hDrop);
[[nodiscard]] inline std::expected<TFnDragFinish, LoadError> ResolveDragFinish() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDragFinish>(s_cache, ModuleName, "DragFinish");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDragFinish(void* hDrop) noexcept
{
    const auto fn = ResolveDragFinish();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hDrop);
    return {};
}
/// @brief Dynamic wrapper for `DragQueryFile` (ord=289 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnDragQueryFile = std::uint32_t(CBNT_WINAPI*)(void* hDrop, std::uint32_t iFile, char* file, std::uint32_t cch);
[[nodiscard]] inline std::expected<TFnDragQueryFile, LoadError> ResolveDragQueryFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDragQueryFile>(s_cache, ModuleName, "DragQueryFile");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDragQueryFile(void* hDrop, std::uint32_t iFile, char* file, std::uint32_t cch) noexcept
{
    const auto fn = ResolveDragQueryFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDrop, iFile, file, cch);
}
/// @brief Dynamic wrapper for `DragQueryFileA` (ord=290 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnDragQueryFileA = std::uint32_t(CBNT_WINAPI*)(void* hDrop, std::uint32_t iFile, char* file, std::uint32_t cch);
[[nodiscard]] inline std::expected<TFnDragQueryFileA, LoadError> ResolveDragQueryFileA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDragQueryFileA>(s_cache, ModuleName, "DragQueryFileA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDragQueryFileA(void* hDrop, std::uint32_t iFile, char* file, std::uint32_t cch) noexcept
{
    const auto fn = ResolveDragQueryFileA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDrop, iFile, file, cch);
}
/// @brief Dynamic wrapper for `DragQueryFileAorW` (ord=291 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnDragQueryFileAorW = std::uint32_t(CBNT_WINAPI*)(HGLOBAL hMem, std::uint32_t flags, char* buffer, std::size_t count, std::int32_t value, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnDragQueryFileAorW, LoadError> ResolveDragQueryFileAorW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDragQueryFileAorW>(s_cache, ModuleName, "DragQueryFileAorW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDragQueryFileAorW(HGLOBAL hMem, std::uint32_t flags, char* buffer, std::size_t count, std::int32_t value, std::int32_t value2) noexcept
{
    const auto fn = ResolveDragQueryFileAorW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMem, flags, buffer, count, value, value2);
}
/// @brief Dynamic wrapper for `DragQueryFileW` (ord=292 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnDragQueryFileW = std::uint32_t(CBNT_WINAPI*)(void* hDrop, std::uint32_t iFile, wchar_t* file, std::uint32_t cch);
[[nodiscard]] inline std::expected<TFnDragQueryFileW, LoadError> ResolveDragQueryFileW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDragQueryFileW>(s_cache, ModuleName, "DragQueryFileW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDragQueryFileW(void* hDrop, std::uint32_t iFile, wchar_t* file, std::uint32_t cch) noexcept
{
    const auto fn = ResolveDragQueryFileW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDrop, iFile, file, cch);
}
/// @brief Dynamic wrapper for `DragQueryPoint` (ord=293 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDragQueryPoint = std::int32_t(CBNT_WINAPI*)(void* hDrop, POINT* ppt);
[[nodiscard]] inline std::expected<TFnDragQueryPoint, LoadError> ResolveDragQueryPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDragQueryPoint>(s_cache, ModuleName, "DragQueryPoint");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDragQueryPoint(void* hDrop, POINT* ppt) noexcept
{
    const auto fn = ResolveDragQueryPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDrop, ppt);
}
/// @brief Dynamic wrapper for `DriveType` (ord=64 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDriveType = std::int32_t(CBNT_WINAPI*)(std::int32_t iDrive);
[[nodiscard]] inline std::expected<TFnDriveType, LoadError> ResolveDriveType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDriveType>(s_cache, ModuleName, "DriveType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDriveType(std::int32_t iDrive) noexcept
{
    const auto fn = ResolveDriveType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iDrive);
}
/// @brief Dynamic wrapper for `DuplicateIcon` (ord=294 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDuplicateIcon = HICON(CBNT_WINAPI*)(HINSTANCE hInst, HICON hIcon);
[[nodiscard]] inline std::expected<TFnDuplicateIcon, LoadError> ResolveDuplicateIcon() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDuplicateIcon>(s_cache, ModuleName, "DuplicateIcon");
}
[[nodiscard]] inline std::expected<HICON, LoadError> InvokeDuplicateIcon(HINSTANCE hInst, HICON hIcon) noexcept
{
    const auto fn = ResolveDuplicateIcon();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInst, hIcon);
}
/// @brief Dynamic wrapper for `ExtractAssociatedIconA` (ord=295 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnExtractAssociatedIconA = HICON(CBNT_WINAPI*)(HINSTANCE hInst, char* pszIconPath, std::uint16_t* piIcon);
[[nodiscard]] inline std::expected<TFnExtractAssociatedIconA, LoadError> ResolveExtractAssociatedIconA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnExtractAssociatedIconA>(s_cache, ModuleName, "ExtractAssociatedIconA");
}
[[nodiscard]] inline std::expected<HICON, LoadError> InvokeExtractAssociatedIconA(HINSTANCE hInst, char* pszIconPath, std::uint16_t* piIcon) noexcept
{
    const auto fn = ResolveExtractAssociatedIconA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInst, pszIconPath, piIcon);
}
/// @brief Dynamic wrapper for `ExtractAssociatedIconExA` (ord=296 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnExtractAssociatedIconExA = HICON(CBNT_WINAPI*)(HINSTANCE hInst, char* pszIconPath, std::uint16_t* piIconIndex, std::uint16_t* piIconId);
[[nodiscard]] inline std::expected<TFnExtractAssociatedIconExA, LoadError> ResolveExtractAssociatedIconExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnExtractAssociatedIconExA>(s_cache, ModuleName, "ExtractAssociatedIconExA");
}
[[nodiscard]] inline std::expected<HICON, LoadError> InvokeExtractAssociatedIconExA(HINSTANCE hInst, char* pszIconPath, std::uint16_t* piIconIndex, std::uint16_t* piIconId) noexcept
{
    const auto fn = ResolveExtractAssociatedIconExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInst, pszIconPath, piIconIndex, piIconId);
}
/// @brief Dynamic wrapper for `ExtractAssociatedIconExW` (ord=297 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnExtractAssociatedIconExW = HICON(CBNT_WINAPI*)(HINSTANCE hInst, wchar_t* pszIconPath, std::uint16_t* piIconIndex, std::uint16_t* piIconId);
[[nodiscard]] inline std::expected<TFnExtractAssociatedIconExW, LoadError> ResolveExtractAssociatedIconExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnExtractAssociatedIconExW>(s_cache, ModuleName, "ExtractAssociatedIconExW");
}
[[nodiscard]] inline std::expected<HICON, LoadError> InvokeExtractAssociatedIconExW(HINSTANCE hInst, wchar_t* pszIconPath, std::uint16_t* piIconIndex, std::uint16_t* piIconId) noexcept
{
    const auto fn = ResolveExtractAssociatedIconExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInst, pszIconPath, piIconIndex, piIconId);
}
/// @brief Dynamic wrapper for `ExtractAssociatedIconW` (ord=298 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnExtractAssociatedIconW = HICON(CBNT_WINAPI*)(HINSTANCE hInst, wchar_t* pszIconPath, std::uint16_t* piIcon);
[[nodiscard]] inline std::expected<TFnExtractAssociatedIconW, LoadError> ResolveExtractAssociatedIconW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnExtractAssociatedIconW>(s_cache, ModuleName, "ExtractAssociatedIconW");
}
[[nodiscard]] inline std::expected<HICON, LoadError> InvokeExtractAssociatedIconW(HINSTANCE hInst, wchar_t* pszIconPath, std::uint16_t* piIcon) noexcept
{
    const auto fn = ResolveExtractAssociatedIconW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInst, pszIconPath, piIcon);
}
/// @brief Dynamic wrapper for `ExtractIconA` (ord=299 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnExtractIconA = HICON(CBNT_WINAPI*)(HINSTANCE hInst, const char* pszExeFileName, std::uint32_t nIconIndex);
[[nodiscard]] inline std::expected<TFnExtractIconA, LoadError> ResolveExtractIconA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnExtractIconA>(s_cache, ModuleName, "ExtractIconA");
}
[[nodiscard]] inline std::expected<HICON, LoadError> InvokeExtractIconA(HINSTANCE hInst, const char* pszExeFileName, std::uint32_t nIconIndex) noexcept
{
    const auto fn = ResolveExtractIconA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInst, pszExeFileName, nIconIndex);
}
/// @brief Dynamic wrapper for `ExtractIconEx` (ord=300 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnExtractIconEx = std::uint32_t(CBNT_WINAPI*)(const char* file, std::int32_t nIconIndex, void* phiconLarge, void* phiconSmall, std::uint32_t nIcons);
[[nodiscard]] inline std::expected<TFnExtractIconEx, LoadError> ResolveExtractIconEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnExtractIconEx>(s_cache, ModuleName, "ExtractIconEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeExtractIconEx(const char* file, std::int32_t nIconIndex, void* phiconLarge, void* phiconSmall, std::uint32_t nIcons) noexcept
{
    const auto fn = ResolveExtractIconEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, nIconIndex, phiconLarge, phiconSmall, nIcons);
}
/// @brief Dynamic wrapper for `ExtractIconExA` (ord=301 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnExtractIconExA = std::uint32_t(CBNT_WINAPI*)(const char* file, std::int32_t nIconIndex, HICON* phiconLarge, HICON* phiconSmall, std::uint32_t nIcons);
[[nodiscard]] inline std::expected<TFnExtractIconExA, LoadError> ResolveExtractIconExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnExtractIconExA>(s_cache, ModuleName, "ExtractIconExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeExtractIconExA(const char* file, std::int32_t nIconIndex, HICON* phiconLarge, HICON* phiconSmall, std::uint32_t nIcons) noexcept
{
    const auto fn = ResolveExtractIconExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, nIconIndex, phiconLarge, phiconSmall, nIcons);
}
/// @brief Dynamic wrapper for `ExtractIconExW` (ord=302 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnExtractIconExW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* file, std::int32_t nIconIndex, HICON* phiconLarge, HICON* phiconSmall, std::uint32_t nIcons);
[[nodiscard]] inline std::expected<TFnExtractIconExW, LoadError> ResolveExtractIconExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnExtractIconExW>(s_cache, ModuleName, "ExtractIconExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeExtractIconExW(const wchar_t* file, std::int32_t nIconIndex, HICON* phiconLarge, HICON* phiconSmall, std::uint32_t nIcons) noexcept
{
    const auto fn = ResolveExtractIconExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, nIconIndex, phiconLarge, phiconSmall, nIcons);
}
/// @brief Dynamic wrapper for `ExtractIconW` (ord=303 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnExtractIconW = HICON(CBNT_WINAPI*)(HINSTANCE hInst, const wchar_t* pszExeFileName, std::uint32_t nIconIndex);
[[nodiscard]] inline std::expected<TFnExtractIconW, LoadError> ResolveExtractIconW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnExtractIconW>(s_cache, ModuleName, "ExtractIconW");
}
[[nodiscard]] inline std::expected<HICON, LoadError> InvokeExtractIconW(HINSTANCE hInst, const wchar_t* pszExeFileName, std::uint32_t nIconIndex) noexcept
{
    const auto fn = ResolveExtractIconW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInst, pszExeFileName, nIconIndex);
}
/// @brief Dynamic wrapper for `FindExecutableA` (ord=304 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnFindExecutableA = HINSTANCE(CBNT_WINAPI*)(const char* file, const char* directory, char* result);
[[nodiscard]] inline std::expected<TFnFindExecutableA, LoadError> ResolveFindExecutableA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFindExecutableA>(s_cache, ModuleName, "FindExecutableA");
}
[[nodiscard]] inline std::expected<HINSTANCE, LoadError> InvokeFindExecutableA(const char* file, const char* directory, char* result) noexcept
{
    const auto fn = ResolveFindExecutableA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, directory, result);
}
/// @brief Dynamic wrapper for `FindExecutableW` (ord=305 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnFindExecutableW = HINSTANCE(CBNT_WINAPI*)(const wchar_t* file, const wchar_t* directory, wchar_t* result);
[[nodiscard]] inline std::expected<TFnFindExecutableW, LoadError> ResolveFindExecutableW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFindExecutableW>(s_cache, ModuleName, "FindExecutableW");
}
[[nodiscard]] inline std::expected<HINSTANCE, LoadError> InvokeFindExecutableW(const wchar_t* file, const wchar_t* directory, wchar_t* result) noexcept
{
    const auto fn = ResolveFindExecutableW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, directory, result);
}
/// @brief Internal shell icon list releaser (8B stdcall). (ord=306 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnFreeIconList = void(CBNT_WINAPI*)(void* iconList, std::int32_t count);
[[nodiscard]] inline std::expected<TFnFreeIconList, LoadError> ResolveFreeIconList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFreeIconList>(s_cache, ModuleName, "FreeIconList");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeFreeIconList(void* iconList, std::int32_t count) noexcept
{
    const auto fn = ResolveFreeIconList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(iconList, count);
    return {};
}
/// @brief Dynamic wrapper for `GetCurrentProcessExplicitAppUserModelID` (ord=307 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnGetCurrentProcessExplicitAppUserModelID = std::int32_t(CBNT_WINAPI*)(wchar_t** appID);
[[nodiscard]] inline std::expected<TFnGetCurrentProcessExplicitAppUserModelID, LoadError> ResolveGetCurrentProcessExplicitAppUserModelID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetCurrentProcessExplicitAppUserModelID>(s_cache, ModuleName, "GetCurrentProcessExplicitAppUserModelID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetCurrentProcessExplicitAppUserModelID(wchar_t** appID) noexcept
{
    const auto fn = ResolveGetCurrentProcessExplicitAppUserModelID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(appID);
}
/// @brief Dynamic wrapper for `GetFileNameFromBrowse` (ord=63 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnGetFileNameFromBrowse = std::int32_t(CBNT_WINAPI*)(HWND hwnd, wchar_t* pszFilePath, std::uint32_t cchFilePath, const wchar_t* pszWorkingDir, const wchar_t* pszDefExt, const wchar_t* pszFilters, const wchar_t* pszTitle);
[[nodiscard]] inline std::expected<TFnGetFileNameFromBrowse, LoadError> ResolveGetFileNameFromBrowse() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetFileNameFromBrowse>(s_cache, ModuleName, "GetFileNameFromBrowse");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetFileNameFromBrowse(HWND hwnd, wchar_t* pszFilePath, std::uint32_t cchFilePath, const wchar_t* pszWorkingDir, const wchar_t* pszDefExt, const wchar_t* pszFilters, const wchar_t* pszTitle) noexcept
{
    const auto fn = ResolveGetFileNameFromBrowse();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszFilePath, cchFilePath, pszWorkingDir, pszDefExt, pszFilters, pszTitle);
}
/// @brief Dynamic wrapper for `GetSystemPersistedStorageItemList` (ord=919 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnGetSystemPersistedStorageItemList = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnGetSystemPersistedStorageItemList, LoadError> ResolveGetSystemPersistedStorageItemList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetSystemPersistedStorageItemList>(s_cache, ModuleName, "GetSystemPersistedStorageItemList");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetSystemPersistedStorageItemList(std::uintptr_t contextValue, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveGetSystemPersistedStorageItemList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outQword);
}
/// @brief Dynamic wrapper for `ILAppendID` (ord=154 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnILAppendID = void*(CBNT_WINAPI*)(void* pidl, const void* pmkid, std::int32_t fAppend);
[[nodiscard]] inline std::expected<TFnILAppendID, LoadError> ResolveILAppendID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILAppendID>(s_cache, ModuleName, "ILAppendID");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeILAppendID(void* pidl, const void* pmkid, std::int32_t fAppend) noexcept
{
    const auto fn = ResolveILAppendID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl, pmkid, fAppend);
}
/// @brief Dynamic wrapper for `ILClone` (ord=18 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnILClone = void*(CBNT_WINAPI*)(const void* pidl);
[[nodiscard]] inline std::expected<TFnILClone, LoadError> ResolveILClone() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILClone>(s_cache, ModuleName, "ILClone");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeILClone(const void* pidl) noexcept
{
    const auto fn = ResolveILClone();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl);
}
/// @brief Dynamic wrapper for `ILCloneFirst` (ord=19 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnILCloneFirst = void*(CBNT_WINAPI*)(const void* pidl);
[[nodiscard]] inline std::expected<TFnILCloneFirst, LoadError> ResolveILCloneFirst() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILCloneFirst>(s_cache, ModuleName, "ILCloneFirst");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeILCloneFirst(const void* pidl) noexcept
{
    const auto fn = ResolveILCloneFirst();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl);
}
/// @brief Dynamic wrapper for `ILCombine` (ord=25 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnILCombine = void*(CBNT_WINAPI*)(const void* pidl1, const void* pidl2);
[[nodiscard]] inline std::expected<TFnILCombine, LoadError> ResolveILCombine() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILCombine>(s_cache, ModuleName, "ILCombine");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeILCombine(const void* pidl1, const void* pidl2) noexcept
{
    const auto fn = ResolveILCombine();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl1, pidl2);
}
/// @brief Dynamic wrapper for `ILCreateFromPath` (ord=157 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnILCreateFromPath = void*(CBNT_WINAPI*)(const void* pszPath);
[[nodiscard]] inline std::expected<TFnILCreateFromPath, LoadError> ResolveILCreateFromPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILCreateFromPath>(s_cache, ModuleName, "ILCreateFromPath");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeILCreateFromPath(const void* pszPath) noexcept
{
    const auto fn = ResolveILCreateFromPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `ILCreateFromPathA` (ord=189 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnILCreateFromPathA = void*(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnILCreateFromPathA, LoadError> ResolveILCreateFromPathA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILCreateFromPathA>(s_cache, ModuleName, "ILCreateFromPathA");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeILCreateFromPathA(const char* pszPath) noexcept
{
    const auto fn = ResolveILCreateFromPathA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `ILCreateFromPathW` (ord=190 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnILCreateFromPathW = void*(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnILCreateFromPathW, LoadError> ResolveILCreateFromPathW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILCreateFromPathW>(s_cache, ModuleName, "ILCreateFromPathW");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeILCreateFromPathW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveILCreateFromPathW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `ILFindChild` (ord=24 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnILFindChild = void*(CBNT_WINAPI*)(void* pidlParent, const void* pidlChild);
[[nodiscard]] inline std::expected<TFnILFindChild, LoadError> ResolveILFindChild() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILFindChild>(s_cache, ModuleName, "ILFindChild");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeILFindChild(void* pidlParent, const void* pidlChild) noexcept
{
    const auto fn = ResolveILFindChild();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidlParent, pidlChild);
}
/// @brief Dynamic wrapper for `ILFindLastID` (ord=16 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnILFindLastID = void*(CBNT_WINAPI*)(const void* pidl);
[[nodiscard]] inline std::expected<TFnILFindLastID, LoadError> ResolveILFindLastID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILFindLastID>(s_cache, ModuleName, "ILFindLastID");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeILFindLastID(const void* pidl) noexcept
{
    const auto fn = ResolveILFindLastID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl);
}
/// @brief Dynamic wrapper for `ILFree` (ord=155 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnILFree = void(CBNT_WINAPI*)(void* pidl);
[[nodiscard]] inline std::expected<TFnILFree, LoadError> ResolveILFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILFree>(s_cache, ModuleName, "ILFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeILFree(void* pidl) noexcept
{
    const auto fn = ResolveILFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pidl);
    return {};
}
/// @brief Dynamic wrapper for `ILGetNext` (ord=153 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnILGetNext = void*(CBNT_WINAPI*)(const void* pidl);
[[nodiscard]] inline std::expected<TFnILGetNext, LoadError> ResolveILGetNext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILGetNext>(s_cache, ModuleName, "ILGetNext");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeILGetNext(const void* pidl) noexcept
{
    const auto fn = ResolveILGetNext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl);
}
/// @brief Dynamic wrapper for `ILGetSize` (ord=152 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnILGetSize = std::uint32_t(CBNT_WINAPI*)(const void* pidl);
[[nodiscard]] inline std::expected<TFnILGetSize, LoadError> ResolveILGetSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILGetSize>(s_cache, ModuleName, "ILGetSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeILGetSize(const void* pidl) noexcept
{
    const auto fn = ResolveILGetSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl);
}
/// @brief Dynamic wrapper for `ILIsEqual` (ord=21 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnILIsEqual = std::int32_t(CBNT_WINAPI*)(const void* pidl1, const void* pidl2);
[[nodiscard]] inline std::expected<TFnILIsEqual, LoadError> ResolveILIsEqual() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILIsEqual>(s_cache, ModuleName, "ILIsEqual");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeILIsEqual(const void* pidl1, const void* pidl2) noexcept
{
    const auto fn = ResolveILIsEqual();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl1, pidl2);
}
/// @brief Dynamic wrapper for `ILIsParent` (ord=23 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnILIsParent = std::int32_t(CBNT_WINAPI*)(const void* pidl1, const void* pidl2, std::int32_t fImmediate);
[[nodiscard]] inline std::expected<TFnILIsParent, LoadError> ResolveILIsParent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILIsParent>(s_cache, ModuleName, "ILIsParent");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeILIsParent(const void* pidl1, const void* pidl2, std::int32_t fImmediate) noexcept
{
    const auto fn = ResolveILIsParent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl1, pidl2, fImmediate);
}
/// @brief Dynamic wrapper for `ILLoadFromStreamEx` (ord=846 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnILLoadFromStreamEx = std::int32_t(CBNT_WINAPI*)(void* pstm, void* pidl);
[[nodiscard]] inline std::expected<TFnILLoadFromStreamEx, LoadError> ResolveILLoadFromStreamEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILLoadFromStreamEx>(s_cache, ModuleName, "ILLoadFromStreamEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeILLoadFromStreamEx(void* pstm, void* pidl) noexcept
{
    const auto fn = ResolveILLoadFromStreamEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstm, pidl);
}
/// @brief Dynamic wrapper for `ILRemoveLastID` (ord=17 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnILRemoveLastID = std::int32_t(CBNT_WINAPI*)(void* pidl);
[[nodiscard]] inline std::expected<TFnILRemoveLastID, LoadError> ResolveILRemoveLastID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILRemoveLastID>(s_cache, ModuleName, "ILRemoveLastID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeILRemoveLastID(void* pidl) noexcept
{
    const auto fn = ResolveILRemoveLastID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl);
}
/// @brief Dynamic wrapper for `ILSaveToStream` (ord=27 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnILSaveToStream = std::int32_t(CBNT_WINAPI*)(void* pstm, const void* pidl);
[[nodiscard]] inline std::expected<TFnILSaveToStream, LoadError> ResolveILSaveToStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnILSaveToStream>(s_cache, ModuleName, "ILSaveToStream");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeILSaveToStream(void* pstm, const void* pidl) noexcept
{
    const auto fn = ResolveILSaveToStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstm, pidl);
}
/// @brief Dynamic wrapper for `InitNetworkAddressControl` (ord=308 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnInitNetworkAddressControl = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnInitNetworkAddressControl, LoadError> ResolveInitNetworkAddressControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInitNetworkAddressControl>(s_cache, ModuleName, "InitNetworkAddressControl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInitNetworkAddressControl() noexcept
{
    const auto fn = ResolveInitNetworkAddressControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Internal shell ANSI icon list extractor (12B stdcall). (ord=309 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnInternalExtractIconListA = void*(CBNT_WINAPI*)(HANDLE instance, const char* fileName, std::int32_t* outIconCount);
[[nodiscard]] inline std::expected<TFnInternalExtractIconListA, LoadError> ResolveInternalExtractIconListA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalExtractIconListA>(s_cache, ModuleName, "InternalExtractIconListA");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeInternalExtractIconListA(HANDLE instance, const char* fileName, std::int32_t* outIconCount) noexcept
{
    const auto fn = ResolveInternalExtractIconListA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instance, fileName, outIconCount);
}
/// @brief Internal shell Unicode icon list extractor (12B stdcall). (ord=310 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnInternalExtractIconListW = void*(CBNT_WINAPI*)(HANDLE instance, const wchar_t* fileName, std::int32_t* outIconCount);
[[nodiscard]] inline std::expected<TFnInternalExtractIconListW, LoadError> ResolveInternalExtractIconListW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalExtractIconListW>(s_cache, ModuleName, "InternalExtractIconListW");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeInternalExtractIconListW(HANDLE instance, const wchar_t* fileName, std::int32_t* outIconCount) noexcept
{
    const auto fn = ResolveInternalExtractIconListW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instance, fileName, outIconCount);
}
/// @brief Dynamic wrapper for `IsDesktopExplorerProcess` (ord=942 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnIsDesktopExplorerProcess = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnIsDesktopExplorerProcess, LoadError> ResolveIsDesktopExplorerProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsDesktopExplorerProcess>(s_cache, ModuleName, "IsDesktopExplorerProcess");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsDesktopExplorerProcess() noexcept
{
    const auto fn = ResolveIsDesktopExplorerProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `IsLFNDrive` (ord=119 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnIsLFNDrive = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnIsLFNDrive, LoadError> ResolveIsLFNDrive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsLFNDrive>(s_cache, ModuleName, "IsLFNDrive");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsLFNDrive(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveIsLFNDrive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `IsLFNDriveA` (ord=41 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnIsLFNDriveA = std::int32_t(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnIsLFNDriveA, LoadError> ResolveIsLFNDriveA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsLFNDriveA>(s_cache, ModuleName, "IsLFNDriveA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsLFNDriveA(const char* pszPath) noexcept
{
    const auto fn = ResolveIsLFNDriveA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `IsLFNDriveW` (ord=42 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnIsLFNDriveW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnIsLFNDriveW, LoadError> ResolveIsLFNDriveW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsLFNDriveW>(s_cache, ModuleName, "IsLFNDriveW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsLFNDriveW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveIsLFNDriveW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `IsNetDrive` (ord=66 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnIsNetDrive = std::int32_t(CBNT_WINAPI*)(std::int32_t iDrive);
[[nodiscard]] inline std::expected<TFnIsNetDrive, LoadError> ResolveIsNetDrive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsNetDrive>(s_cache, ModuleName, "IsNetDrive");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsNetDrive(std::int32_t iDrive) noexcept
{
    const auto fn = ResolveIsNetDrive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iDrive);
}
/// @brief Dynamic wrapper for `IsProcessAnExplorer` (ord=941 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnIsProcessAnExplorer = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnIsProcessAnExplorer, LoadError> ResolveIsProcessAnExplorer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsProcessAnExplorer>(s_cache, ModuleName, "IsProcessAnExplorer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsProcessAnExplorer() noexcept
{
    const auto fn = ResolveIsProcessAnExplorer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `IsUserAnAdmin` (ord=680 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnIsUserAnAdmin = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnIsUserAnAdmin, LoadError> ResolveIsUserAnAdmin() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsUserAnAdmin>(s_cache, ModuleName, "IsUserAnAdmin");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsUserAnAdmin() noexcept
{
    const auto fn = ResolveIsUserAnAdmin();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Standard RunDLL32 entry verified via SysWOW64 `_LaunchMSHelp_RunDLLW@16`. (ord=311 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnLaunchMSHelp_RunDLLW = void(CBNT_WINAPI*)(HWND hwnd, HINSTANCE instance, const wchar_t* cmdLine, std::int32_t cmdShow);
[[nodiscard]] inline std::expected<TFnLaunchMSHelp_RunDLLW, LoadError> ResolveLaunchMSHelp_RunDLLW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLaunchMSHelp_RunDLLW>(s_cache, ModuleName, "LaunchMSHelp_RunDLLW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeLaunchMSHelp_RunDLLW(HWND hwnd, HINSTANCE instance, const wchar_t* cmdLine, std::int32_t cmdShow) noexcept
{
    const auto fn = ResolveLaunchMSHelp_RunDLLW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hwnd, instance, cmdLine, cmdShow);
    return {};
}
/// @brief Dynamic wrapper for `OpenAs_RunDLL` (ord=81 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnOpenAs_RunDLL = void(CBNT_WINAPI*)(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, std::int32_t value, void* context);
[[nodiscard]] inline std::expected<TFnOpenAs_RunDLL, LoadError> ResolveOpenAs_RunDLL() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenAs_RunDLL>(s_cache, ModuleName, "OpenAs_RunDLL");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOpenAs_RunDLL(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, std::int32_t value, void* context) noexcept
{
    const auto fn = ResolveOpenAs_RunDLL();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(inputWords, inputWords2, value, context);
    return {};
}
/// @brief Dynamic wrapper for `OpenAs_RunDLLA` (ord=125 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnOpenAs_RunDLLA = void(CBNT_WINAPI*)(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, std::int32_t value, void* context);
[[nodiscard]] inline std::expected<TFnOpenAs_RunDLLA, LoadError> ResolveOpenAs_RunDLLA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenAs_RunDLLA>(s_cache, ModuleName, "OpenAs_RunDLLA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOpenAs_RunDLLA(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, std::int32_t value, void* context) noexcept
{
    const auto fn = ResolveOpenAs_RunDLLA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(inputWords, inputWords2, value, context);
    return {};
}
/// @brief Dynamic wrapper for `OpenAs_RunDLLW` (ord=133 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnOpenAs_RunDLLW = void(CBNT_WINAPI*)(void* context, void* context2, const std::uint16_t* inputWords, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOpenAs_RunDLLW, LoadError> ResolveOpenAs_RunDLLW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenAs_RunDLLW>(s_cache, ModuleName, "OpenAs_RunDLLW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOpenAs_RunDLLW(void* context, void* context2, const std::uint16_t* inputWords, std::int32_t value) noexcept
{
    const auto fn = ResolveOpenAs_RunDLLW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, context2, inputWords, value);
    return {};
}
/// @brief Dynamic wrapper for `OpenRegStream` (ord=85 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnOpenRegStream = void*(CBNT_WINAPI*)(HKEY hkey, const wchar_t* pszSubkey, const wchar_t* pszValue, std::uint32_t grfMode);
[[nodiscard]] inline std::expected<TFnOpenRegStream, LoadError> ResolveOpenRegStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOpenRegStream>(s_cache, ModuleName, "OpenRegStream");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeOpenRegStream(HKEY hkey, const wchar_t* pszSubkey, const wchar_t* pszValue, std::uint32_t grfMode) noexcept
{
    const auto fn = ResolveOpenRegStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszSubkey, pszValue, grfMode);
}
/// @brief Standard RunDLL32 entry verified via SysWOW64 `_Options_RunDLLA@16`. (ord=312 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnOptions_RunDLL = void(CBNT_WINAPI*)(HWND hwnd, HINSTANCE instance, const char* cmdLine, std::int32_t cmdShow);
[[nodiscard]] inline std::expected<TFnOptions_RunDLL, LoadError> ResolveOptions_RunDLL() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOptions_RunDLL>(s_cache, ModuleName, "Options_RunDLL");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOptions_RunDLL(HWND hwnd, HINSTANCE instance, const char* cmdLine, std::int32_t cmdShow) noexcept
{
    const auto fn = ResolveOptions_RunDLL();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hwnd, instance, cmdLine, cmdShow);
    return {};
}
/// @brief Standard RunDLL32 entry verified via SysWOW64 `_Options_RunDLLA@16`. (ord=313 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnOptions_RunDLLA = void(CBNT_WINAPI*)(HWND hwnd, HINSTANCE instance, const char* cmdLine, std::int32_t cmdShow);
[[nodiscard]] inline std::expected<TFnOptions_RunDLLA, LoadError> ResolveOptions_RunDLLA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOptions_RunDLLA>(s_cache, ModuleName, "Options_RunDLLA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOptions_RunDLLA(HWND hwnd, HINSTANCE instance, const char* cmdLine, std::int32_t cmdShow) noexcept
{
    const auto fn = ResolveOptions_RunDLLA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hwnd, instance, cmdLine, cmdShow);
    return {};
}
/// @brief Standard RunDLL32 entry verified via SysWOW64 `_Options_RunDLLW@16`. (ord=314 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnOptions_RunDLLW = void(CBNT_WINAPI*)(HWND hwnd, HINSTANCE instance, const wchar_t* cmdLine, std::int32_t cmdShow);
[[nodiscard]] inline std::expected<TFnOptions_RunDLLW, LoadError> ResolveOptions_RunDLLW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnOptions_RunDLLW>(s_cache, ModuleName, "Options_RunDLLW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOptions_RunDLLW(HWND hwnd, HINSTANCE instance, const wchar_t* cmdLine, std::int32_t cmdShow) noexcept
{
    const auto fn = ResolveOptions_RunDLLW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hwnd, instance, cmdLine, cmdShow);
    return {};
}
/// @brief Dynamic wrapper for `PathCleanupSpec` (ord=171 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathCleanupSpec = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszDir, wchar_t* pszSpec);
[[nodiscard]] inline std::expected<TFnPathCleanupSpec, LoadError> ResolvePathCleanupSpec() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathCleanupSpec>(s_cache, ModuleName, "PathCleanupSpec");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathCleanupSpec(const wchar_t* pszDir, wchar_t* pszSpec) noexcept
{
    const auto fn = ResolvePathCleanupSpec();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDir, pszSpec);
}
/// @brief Dynamic wrapper for `PathGetShortPath` (ord=92 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathGetShortPath = void(CBNT_WINAPI*)(wchar_t* pszLongPath);
[[nodiscard]] inline std::expected<TFnPathGetShortPath, LoadError> ResolvePathGetShortPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathGetShortPath>(s_cache, ModuleName, "PathGetShortPath");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePathGetShortPath(wchar_t* pszLongPath) noexcept
{
    const auto fn = ResolvePathGetShortPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszLongPath);
    return {};
}
/// @brief Dynamic wrapper for `PathIsExe` (ord=43 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsExe = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsExe, LoadError> ResolvePathIsExe() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsExe>(s_cache, ModuleName, "PathIsExe");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsExe(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathIsExe();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsSlowA` (ord=240 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathIsSlowA = std::int32_t(CBNT_WINAPI*)(const char* pszFile, std::uint32_t dwAttr);
[[nodiscard]] inline std::expected<TFnPathIsSlowA, LoadError> ResolvePathIsSlowA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsSlowA>(s_cache, ModuleName, "PathIsSlowA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsSlowA(const char* pszFile, std::uint32_t dwAttr) noexcept
{
    const auto fn = ResolvePathIsSlowA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFile, dwAttr);
}
/// @brief Dynamic wrapper for `PathIsSlowW` (ord=239 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathIsSlowW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszFile, std::uint32_t dwAttr);
[[nodiscard]] inline std::expected<TFnPathIsSlowW, LoadError> ResolvePathIsSlowW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsSlowW>(s_cache, ModuleName, "PathIsSlowW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsSlowW(const wchar_t* pszFile, std::uint32_t dwAttr) noexcept
{
    const auto fn = ResolvePathIsSlowW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFile, dwAttr);
}
/// @brief Dynamic wrapper for `PathMakeUniqueName` (ord=47 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnPathMakeUniqueName = std::int32_t(CBNT_WINAPI*)(wchar_t* pszUniqueName, std::uint32_t cchMax, const wchar_t* pszTemplate, const wchar_t* pszLongPlate, const wchar_t* pszDir);
[[nodiscard]] inline std::expected<TFnPathMakeUniqueName, LoadError> ResolvePathMakeUniqueName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathMakeUniqueName>(s_cache, ModuleName, "PathMakeUniqueName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathMakeUniqueName(wchar_t* pszUniqueName, std::uint32_t cchMax, const wchar_t* pszTemplate, const wchar_t* pszLongPlate, const wchar_t* pszDir) noexcept
{
    const auto fn = ResolvePathMakeUniqueName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszUniqueName, cchMax, pszTemplate, pszLongPlate, pszDir);
}
/// @brief Dynamic wrapper for `PathQualify` (ord=49 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathQualify = void(CBNT_WINAPI*)(wchar_t* psz);
[[nodiscard]] inline std::expected<TFnPathQualify, LoadError> ResolvePathQualify() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathQualify>(s_cache, ModuleName, "PathQualify");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePathQualify(wchar_t* psz) noexcept
{
    const auto fn = ResolvePathQualify();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(psz);
    return {};
}
/// @brief Dynamic wrapper for `PathResolve` (ord=51 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathResolve = std::int32_t(CBNT_WINAPI*)(wchar_t* pszPath, void* dirs, std::uint32_t fFlags);
[[nodiscard]] inline std::expected<TFnPathResolve, LoadError> ResolvePathResolve() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathResolve>(s_cache, ModuleName, "PathResolve");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathResolve(wchar_t* pszPath, void* dirs, std::uint32_t fFlags) noexcept
{
    const auto fn = ResolvePathResolve();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, dirs, fFlags);
}
/// @brief Dynamic wrapper for `PathYetAnotherMakeUniqueName` (ord=75 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnPathYetAnotherMakeUniqueName = std::int32_t(CBNT_WINAPI*)(wchar_t* pszUniqueName, const wchar_t* pszPath, const wchar_t* pszShort, const wchar_t* pszFileSpec);
[[nodiscard]] inline std::expected<TFnPathYetAnotherMakeUniqueName, LoadError> ResolvePathYetAnotherMakeUniqueName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathYetAnotherMakeUniqueName>(s_cache, ModuleName, "PathYetAnotherMakeUniqueName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathYetAnotherMakeUniqueName(wchar_t* pszUniqueName, const wchar_t* pszPath, const wchar_t* pszShort, const wchar_t* pszFileSpec) noexcept
{
    const auto fn = ResolvePathYetAnotherMakeUniqueName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszUniqueName, pszPath, pszShort, pszFileSpec);
}
/// @brief Dynamic wrapper for `PickIconDlg` (ord=62 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnPickIconDlg = std::int32_t(CBNT_WINAPI*)(HWND hwnd, wchar_t* pszIconPath, std::uint32_t cchIconPath, std::int32_t* piIconIndex);
[[nodiscard]] inline std::expected<TFnPickIconDlg, LoadError> ResolvePickIconDlg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPickIconDlg>(s_cache, ModuleName, "PickIconDlg");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePickIconDlg(HWND hwnd, wchar_t* pszIconPath, std::uint32_t cchIconPath, std::int32_t* piIconIndex) noexcept
{
    const auto fn = ResolvePickIconDlg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszIconPath, cchIconPath, piIconIndex);
}
/// @brief Dynamic wrapper for `PifMgr_CloseProperties` (ord=13 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPifMgr_CloseProperties = HANDLE(CBNT_WINAPI*)(HANDLE hProps, std::uint32_t flOpt);
[[nodiscard]] inline std::expected<TFnPifMgr_CloseProperties, LoadError> ResolvePifMgr_CloseProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPifMgr_CloseProperties>(s_cache, ModuleName, "PifMgr_CloseProperties");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokePifMgr_CloseProperties(HANDLE hProps, std::uint32_t flOpt) noexcept
{
    const auto fn = ResolvePifMgr_CloseProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProps, flOpt);
}
/// @brief Dynamic wrapper for `PifMgr_GetProperties` (ord=10 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnPifMgr_GetProperties = std::int32_t(CBNT_WINAPI*)(HANDLE hProps, const char* pszGroup, void* props, std::int32_t cbProps, std::uint32_t flOpt);
[[nodiscard]] inline std::expected<TFnPifMgr_GetProperties, LoadError> ResolvePifMgr_GetProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPifMgr_GetProperties>(s_cache, ModuleName, "PifMgr_GetProperties");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePifMgr_GetProperties(HANDLE hProps, const char* pszGroup, void* props, std::int32_t cbProps, std::uint32_t flOpt) noexcept
{
    const auto fn = ResolvePifMgr_GetProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProps, pszGroup, props, cbProps, flOpt);
}
/// @brief Dynamic wrapper for `PifMgr_OpenProperties` (ord=9 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnPifMgr_OpenProperties = HANDLE(CBNT_WINAPI*)(const wchar_t* pszApp, const wchar_t* pszPIF, std::uint32_t hInf, std::uint32_t flOpt);
[[nodiscard]] inline std::expected<TFnPifMgr_OpenProperties, LoadError> ResolvePifMgr_OpenProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPifMgr_OpenProperties>(s_cache, ModuleName, "PifMgr_OpenProperties");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokePifMgr_OpenProperties(const wchar_t* pszApp, const wchar_t* pszPIF, std::uint32_t hInf, std::uint32_t flOpt) noexcept
{
    const auto fn = ResolvePifMgr_OpenProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszApp, pszPIF, hInf, flOpt);
}
/// @brief Dynamic wrapper for `PifMgr_SetProperties` (ord=11 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnPifMgr_SetProperties = std::int32_t(CBNT_WINAPI*)(HANDLE hProps, const char* pszGroup, const void* props, std::int32_t cbProps, std::uint32_t flOpt);
[[nodiscard]] inline std::expected<TFnPifMgr_SetProperties, LoadError> ResolvePifMgr_SetProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPifMgr_SetProperties>(s_cache, ModuleName, "PifMgr_SetProperties");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePifMgr_SetProperties(HANDLE hProps, const char* pszGroup, const void* props, std::int32_t cbProps, std::uint32_t flOpt) noexcept
{
    const auto fn = ResolvePifMgr_SetProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProps, pszGroup, props, cbProps, flOpt);
}
/// @brief Dynamic wrapper for `PrepareDiscForBurnRunDllW` (ord=135 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnPrepareDiscForBurnRunDllW = void(CBNT_WINAPI*)(void* context, void* context2, std::uint16_t* outputWords, std::int32_t value);
[[nodiscard]] inline std::expected<TFnPrepareDiscForBurnRunDllW, LoadError> ResolvePrepareDiscForBurnRunDllW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPrepareDiscForBurnRunDllW>(s_cache, ModuleName, "PrepareDiscForBurnRunDllW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePrepareDiscForBurnRunDllW(void* context, void* context2, std::uint16_t* outputWords, std::int32_t value) noexcept
{
    const auto fn = ResolvePrepareDiscForBurnRunDllW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, context2, outputWords, value);
    return {};
}
/// @brief Dynamic wrapper for `PrintersGetCommand_RunDLL` (ord=138 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnPrintersGetCommand_RunDLL = void(CBNT_WINAPI*)(void* objectContext, void* context, const char* text, std::int32_t value);
[[nodiscard]] inline std::expected<TFnPrintersGetCommand_RunDLL, LoadError> ResolvePrintersGetCommand_RunDLL() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPrintersGetCommand_RunDLL>(s_cache, ModuleName, "PrintersGetCommand_RunDLL");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePrintersGetCommand_RunDLL(void* objectContext, void* context, const char* text, std::int32_t value) noexcept
{
    const auto fn = ResolvePrintersGetCommand_RunDLL();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectContext, context, text, value);
    return {};
}
/// @brief Dynamic wrapper for `PrintersGetCommand_RunDLLA` (ord=139 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnPrintersGetCommand_RunDLLA = void(CBNT_WINAPI*)(void* objectContext, void* context, const char* text, std::int32_t value);
[[nodiscard]] inline std::expected<TFnPrintersGetCommand_RunDLLA, LoadError> ResolvePrintersGetCommand_RunDLLA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPrintersGetCommand_RunDLLA>(s_cache, ModuleName, "PrintersGetCommand_RunDLLA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePrintersGetCommand_RunDLLA(void* objectContext, void* context, const char* text, std::int32_t value) noexcept
{
    const auto fn = ResolvePrintersGetCommand_RunDLLA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectContext, context, text, value);
    return {};
}
/// @brief Dynamic wrapper for `PrintersGetCommand_RunDLLW` (ord=150 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnPrintersGetCommand_RunDLLW = void(CBNT_WINAPI*)(void* objectContext, void* context, std::uint16_t* outputWords, std::int32_t value);
[[nodiscard]] inline std::expected<TFnPrintersGetCommand_RunDLLW, LoadError> ResolvePrintersGetCommand_RunDLLW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPrintersGetCommand_RunDLLW>(s_cache, ModuleName, "PrintersGetCommand_RunDLLW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePrintersGetCommand_RunDLLW(void* objectContext, void* context, std::uint16_t* outputWords, std::int32_t value) noexcept
{
    const auto fn = ResolvePrintersGetCommand_RunDLLW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectContext, context, outputWords, value);
    return {};
}
/// @brief Dynamic wrapper for `ReadCabinetState` (ord=654 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnReadCabinetState = std::int32_t(CBNT_WINAPI*)(void* pcs, std::int32_t cLength);
[[nodiscard]] inline std::expected<TFnReadCabinetState, LoadError> ResolveReadCabinetState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReadCabinetState>(s_cache, ModuleName, "ReadCabinetState");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeReadCabinetState(void* pcs, std::int32_t cLength) noexcept
{
    const auto fn = ResolveReadCabinetState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pcs, cLength);
}
/// @brief Dynamic wrapper for `RealDriveType` (ord=524 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnRealDriveType = std::int32_t(CBNT_WINAPI*)(std::int32_t iDrive, std::int32_t fOKToHitNet);
[[nodiscard]] inline std::expected<TFnRealDriveType, LoadError> ResolveRealDriveType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRealDriveType>(s_cache, ModuleName, "RealDriveType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRealDriveType(std::int32_t iDrive, std::int32_t fOKToHitNet) noexcept
{
    const auto fn = ResolveRealDriveType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iDrive, fOKToHitNet);
}
/// @brief Dynamic wrapper for `RealShellExecuteA` (ord=199 | minBuild=26100 | abi=pdb_cpp_oracle_verified).
using TFnRealShellExecuteA = void*(CBNT_WINAPI*)(void* context, const char* text, const char* text2, const char* text3, const char* text4, char* buffer, const char* text5, char* buffer2, std::uint16_t codeUnit, void** outPointer);
[[nodiscard]] inline std::expected<TFnRealShellExecuteA, LoadError> ResolveRealShellExecuteA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRealShellExecuteA>(s_cache, ModuleName, "RealShellExecuteA");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeRealShellExecuteA(void* context, const char* text, const char* text2, const char* text3, const char* text4, char* buffer, const char* text5, char* buffer2, std::uint16_t codeUnit, void** outPointer) noexcept
{
    const auto fn = ResolveRealShellExecuteA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, text2, text3, text4, buffer, text5, buffer2, codeUnit, outPointer);
}
/// @brief Dynamic wrapper for `RealShellExecuteExA` (ord=207 | minBuild=26100 | abi=pdb_cpp_oracle_verified).
using TFnRealShellExecuteExA = void*(CBNT_WINAPI*)(void* context, const char* text, const char* text2, const char* text3, const char* text4, char* buffer, const char* text5, char* buffer2, std::uint16_t codeUnit, void** outPointer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnRealShellExecuteExA, LoadError> ResolveRealShellExecuteExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRealShellExecuteExA>(s_cache, ModuleName, "RealShellExecuteExA");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeRealShellExecuteExA(void* context, const char* text, const char* text2, const char* text3, const char* text4, char* buffer, const char* text5, char* buffer2, std::uint16_t codeUnit, void** outPointer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRealShellExecuteExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, text2, text3, text4, buffer, text5, buffer2, codeUnit, outPointer, flags);
}
/// @brief Dynamic wrapper for `RealShellExecuteExW` (ord=208 | minBuild=26100 | abi=pdb_cpp_oracle_verified).
using TFnRealShellExecuteExW = void*(CBNT_WINAPI*)(void* context, const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const std::uint16_t* inputWords3, const std::uint16_t* inputWords4, std::uint16_t* outputWords, const std::uint16_t* inputWords5, std::uint16_t* outputWords2, std::uint16_t codeUnit, void** outPointer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnRealShellExecuteExW, LoadError> ResolveRealShellExecuteExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRealShellExecuteExW>(s_cache, ModuleName, "RealShellExecuteExW");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeRealShellExecuteExW(void* context, const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const std::uint16_t* inputWords3, const std::uint16_t* inputWords4, std::uint16_t* outputWords, const std::uint16_t* inputWords5, std::uint16_t* outputWords2, std::uint16_t codeUnit, void** outPointer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRealShellExecuteExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputWords, inputWords2, inputWords3, inputWords4, outputWords, inputWords5, outputWords2, codeUnit, outPointer, flags);
}
/// @brief Dynamic wrapper for `RealShellExecuteW` (ord=226 | minBuild=26100 | abi=pdb_cpp_oracle_verified).
using TFnRealShellExecuteW = void*(CBNT_WINAPI*)(void* context, const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const std::uint16_t* inputWords3, const std::uint16_t* inputWords4, std::uint16_t* outputWords, const std::uint16_t* inputWords5, std::uint16_t* outputWords2, std::uint16_t codeUnit, void** outPointer);
[[nodiscard]] inline std::expected<TFnRealShellExecuteW, LoadError> ResolveRealShellExecuteW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRealShellExecuteW>(s_cache, ModuleName, "RealShellExecuteW");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeRealShellExecuteW(void* context, const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const std::uint16_t* inputWords3, const std::uint16_t* inputWords4, std::uint16_t* outputWords, const std::uint16_t* inputWords5, std::uint16_t* outputWords2, std::uint16_t codeUnit, void** outPointer) noexcept
{
    const auto fn = ResolveRealShellExecuteW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputWords, inputWords2, inputWords3, inputWords4, outputWords, inputWords5, outputWords2, codeUnit, outPointer);
}
/// @brief Dynamic wrapper for `RegenerateUserEnvironment` (ord=315 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnRegenerateUserEnvironment = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value);
[[nodiscard]] inline std::expected<TFnRegenerateUserEnvironment, LoadError> ResolveRegenerateUserEnvironment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRegenerateUserEnvironment>(s_cache, ModuleName, "RegenerateUserEnvironment");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRegenerateUserEnvironment(void* context, std::int32_t value) noexcept
{
    const auto fn = ResolveRegenerateUserEnvironment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value);
}
/// @brief Dynamic wrapper for `RestartDialog` (ord=59 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnRestartDialog = std::int32_t(CBNT_WINAPI*)(HWND hwnd, const wchar_t* pszPrompt, std::uint32_t dwReturn);
[[nodiscard]] inline std::expected<TFnRestartDialog, LoadError> ResolveRestartDialog() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRestartDialog>(s_cache, ModuleName, "RestartDialog");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRestartDialog(HWND hwnd, const wchar_t* pszPrompt, std::uint32_t dwReturn) noexcept
{
    const auto fn = ResolveRestartDialog();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszPrompt, dwReturn);
}
/// @brief Dynamic wrapper for `RestartDialogEx` (ord=730 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnRestartDialogEx = std::int32_t(CBNT_WINAPI*)(HWND hwnd, const wchar_t* pszPrompt, std::uint32_t dwReturn, std::uint32_t dwReasonCode);
[[nodiscard]] inline std::expected<TFnRestartDialogEx, LoadError> ResolveRestartDialogEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRestartDialogEx>(s_cache, ModuleName, "RestartDialogEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRestartDialogEx(HWND hwnd, const wchar_t* pszPrompt, std::uint32_t dwReturn, std::uint32_t dwReasonCode) noexcept
{
    const auto fn = ResolveRestartDialogEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszPrompt, dwReturn, dwReasonCode);
}
/// @brief Dynamic wrapper for `RunAsNewUser_RunDLLW` (ord=316 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnRunAsNewUser_RunDLLW = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, const wchar_t* name, std::int32_t value);
[[nodiscard]] inline std::expected<TFnRunAsNewUser_RunDLLW, LoadError> ResolveRunAsNewUser_RunDLLW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRunAsNewUser_RunDLLW>(s_cache, ModuleName, "RunAsNewUser_RunDLLW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRunAsNewUser_RunDLLW(std::uintptr_t contextValue, std::uintptr_t contextValue2, const wchar_t* name, std::int32_t value) noexcept
{
    const auto fn = ResolveRunAsNewUser_RunDLLW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, name, value);
}
/// @brief Dynamic wrapper for `SHAddDefaultPropertiesByExt` (ord=317 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHAddDefaultPropertiesByExt = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszExt, void* pPropStore);
[[nodiscard]] inline std::expected<TFnSHAddDefaultPropertiesByExt, LoadError> ResolveSHAddDefaultPropertiesByExt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHAddDefaultPropertiesByExt>(s_cache, ModuleName, "SHAddDefaultPropertiesByExt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHAddDefaultPropertiesByExt(const wchar_t* pszExt, void* pPropStore) noexcept
{
    const auto fn = ResolveSHAddDefaultPropertiesByExt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszExt, pPropStore);
}
/// @brief Dynamic wrapper for `SHAddFromPropSheetExtArray` (ord=167 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHAddFromPropSheetExtArray = std::uint32_t(CBNT_WINAPI*)(void* hpsxa, void* addPage, std::intptr_t lParam);
[[nodiscard]] inline std::expected<TFnSHAddFromPropSheetExtArray, LoadError> ResolveSHAddFromPropSheetExtArray() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHAddFromPropSheetExtArray>(s_cache, ModuleName, "SHAddFromPropSheetExtArray");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSHAddFromPropSheetExtArray(void* hpsxa, void* addPage, std::intptr_t lParam) noexcept
{
    const auto fn = ResolveSHAddFromPropSheetExtArray();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hpsxa, addPage, lParam);
}
/// @brief Dynamic wrapper for `SHAddToRecentDocs` (ord=318 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHAddToRecentDocs = void(CBNT_WINAPI*)(std::uint32_t uFlags, const void* pv);
[[nodiscard]] inline std::expected<TFnSHAddToRecentDocs, LoadError> ResolveSHAddToRecentDocs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHAddToRecentDocs>(s_cache, ModuleName, "SHAddToRecentDocs");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHAddToRecentDocs(std::uint32_t uFlags, const void* pv) noexcept
{
    const auto fn = ResolveSHAddToRecentDocs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(uFlags, pv);
    return {};
}
/// @brief Dynamic wrapper for `SHAlloc` (ord=196 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHAlloc = void*(CBNT_WINAPI*)(std::size_t cb);
[[nodiscard]] inline std::expected<TFnSHAlloc, LoadError> ResolveSHAlloc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHAlloc>(s_cache, ModuleName, "SHAlloc");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHAlloc(std::size_t cb) noexcept
{
    const auto fn = ResolveSHAlloc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cb);
}
/// @brief Dynamic wrapper for `SHAppBarMessage` (ord=319 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHAppBarMessage = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t dwMessage, void* pData);
[[nodiscard]] inline std::expected<TFnSHAppBarMessage, LoadError> ResolveSHAppBarMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHAppBarMessage>(s_cache, ModuleName, "SHAppBarMessage");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHAppBarMessage(std::uint32_t dwMessage, void* pData) noexcept
{
    const auto fn = ResolveSHAppBarMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwMessage, pData);
}
/// @brief Win11 SDK um/ShObjIdl_core.h HRESULT SHAssocEnumHandlers(PCWSTR, ASSOC_FILTER, IEnumAssocHandlers**) (@12). (ord=320 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnSHAssocEnumHandlers = std::int32_t(CBNT_WINAPI*)(const wchar_t* extra, std::uint32_t filter, void** enumHandler);
[[nodiscard]] inline std::expected<TFnSHAssocEnumHandlers, LoadError> ResolveSHAssocEnumHandlers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHAssocEnumHandlers>(s_cache, ModuleName, "SHAssocEnumHandlers");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHAssocEnumHandlers(const wchar_t* extra, std::uint32_t filter, void** enumHandler) noexcept
{
    const auto fn = ResolveSHAssocEnumHandlers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(extra, filter, enumHandler);
}
/// @brief Dynamic wrapper for `SHAssocEnumHandlersForProtocolByApplication` (ord=321 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHAssocEnumHandlersForProtocolByApplication = std::int32_t(CBNT_WINAPI*)(const wchar_t* protocol, const GUID* riid, void** enumHandlers);
[[nodiscard]] inline std::expected<TFnSHAssocEnumHandlersForProtocolByApplication, LoadError> ResolveSHAssocEnumHandlersForProtocolByApplication() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHAssocEnumHandlersForProtocolByApplication>(s_cache, ModuleName, "SHAssocEnumHandlersForProtocolByApplication");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHAssocEnumHandlersForProtocolByApplication(const wchar_t* protocol, const GUID* riid, void** enumHandlers) noexcept
{
    const auto fn = ResolveSHAssocEnumHandlersForProtocolByApplication();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protocol, riid, enumHandlers);
}
/// @brief Dynamic wrapper for `SHBindToFolderIDListParent` (ord=322 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHBindToFolderIDListParent = std::int32_t(CBNT_WINAPI*)(void* psfRoot, const void* pidl, const GUID* riid, void** ppv, void* ppidlLast);
[[nodiscard]] inline std::expected<TFnSHBindToFolderIDListParent, LoadError> ResolveSHBindToFolderIDListParent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHBindToFolderIDListParent>(s_cache, ModuleName, "SHBindToFolderIDListParent");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHBindToFolderIDListParent(void* psfRoot, const void* pidl, const GUID* riid, void** ppv, void* ppidlLast) noexcept
{
    const auto fn = ResolveSHBindToFolderIDListParent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psfRoot, pidl, riid, ppv, ppidlLast);
}
/// @brief Dynamic wrapper for `SHBindToFolderIDListParentEx` (ord=323 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHBindToFolderIDListParentEx = std::int32_t(CBNT_WINAPI*)(void* psfRoot, const void* pidl, void* ppbc, const GUID* riid, void** ppv, void* ppidlLast);
[[nodiscard]] inline std::expected<TFnSHBindToFolderIDListParentEx, LoadError> ResolveSHBindToFolderIDListParentEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHBindToFolderIDListParentEx>(s_cache, ModuleName, "SHBindToFolderIDListParentEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHBindToFolderIDListParentEx(void* psfRoot, const void* pidl, void* ppbc, const GUID* riid, void** ppv, void* ppidlLast) noexcept
{
    const auto fn = ResolveSHBindToFolderIDListParentEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psfRoot, pidl, ppbc, riid, ppv, ppidlLast);
}
/// @brief Dynamic wrapper for `SHBindToObject` (ord=324 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHBindToObject = std::int32_t(CBNT_WINAPI*)(void* psf, const void* pidl, void* pbc, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHBindToObject, LoadError> ResolveSHBindToObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHBindToObject>(s_cache, ModuleName, "SHBindToObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHBindToObject(void* psf, const void* pidl, void* pbc, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHBindToObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psf, pidl, pbc, riid, ppv);
}
/// @brief Dynamic wrapper for `SHBindToParent` (ord=325 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHBindToParent = std::int32_t(CBNT_WINAPI*)(const void* pidl, const GUID* riid, void** ppv, void* ppidlLast);
[[nodiscard]] inline std::expected<TFnSHBindToParent, LoadError> ResolveSHBindToParent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHBindToParent>(s_cache, ModuleName, "SHBindToParent");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHBindToParent(const void* pidl, const GUID* riid, void** ppv, void* ppidlLast) noexcept
{
    const auto fn = ResolveSHBindToParent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl, riid, ppv, ppidlLast);
}
/// @brief Dynamic wrapper for `SHBrowseForFolder` (ord=326 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHBrowseForFolder = void*(CBNT_WINAPI*)(void* bitmapInfo);
[[nodiscard]] inline std::expected<TFnSHBrowseForFolder, LoadError> ResolveSHBrowseForFolder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHBrowseForFolder>(s_cache, ModuleName, "SHBrowseForFolder");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHBrowseForFolder(void* bitmapInfo) noexcept
{
    const auto fn = ResolveSHBrowseForFolder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bitmapInfo);
}
/// @brief Dynamic wrapper for `SHBrowseForFolderA` (ord=327 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHBrowseForFolderA = void*(CBNT_WINAPI*)(void* bitmapInfo);
[[nodiscard]] inline std::expected<TFnSHBrowseForFolderA, LoadError> ResolveSHBrowseForFolderA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHBrowseForFolderA>(s_cache, ModuleName, "SHBrowseForFolderA");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHBrowseForFolderA(void* bitmapInfo) noexcept
{
    const auto fn = ResolveSHBrowseForFolderA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bitmapInfo);
}
/// @brief Dynamic wrapper for `SHBrowseForFolderW` (ord=328 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHBrowseForFolderW = void*(CBNT_WINAPI*)(void* bitmapInfo);
[[nodiscard]] inline std::expected<TFnSHBrowseForFolderW, LoadError> ResolveSHBrowseForFolderW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHBrowseForFolderW>(s_cache, ModuleName, "SHBrowseForFolderW");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHBrowseForFolderW(void* bitmapInfo) noexcept
{
    const auto fn = ResolveSHBrowseForFolderW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bitmapInfo);
}
/// @brief Dynamic wrapper for `SHCLSIDFromString` (ord=147 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHCLSIDFromString = std::int32_t(CBNT_WINAPI*)(const wchar_t* psz, GUID* pclsid);
[[nodiscard]] inline std::expected<TFnSHCLSIDFromString, LoadError> ResolveSHCLSIDFromString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCLSIDFromString>(s_cache, ModuleName, "SHCLSIDFromString");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCLSIDFromString(const wchar_t* psz, GUID* pclsid) noexcept
{
    const auto fn = ResolveSHCLSIDFromString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz, pclsid);
}
/// @brief Dynamic wrapper for `SHChangeNotification_Lock` (ord=644 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHChangeNotification_Lock = HANDLE(CBNT_WINAPI*)(HANDLE hChange, std::uint32_t dwProcId, void** pppidl, std::int32_t* plEvent);
[[nodiscard]] inline std::expected<TFnSHChangeNotification_Lock, LoadError> ResolveSHChangeNotification_Lock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHChangeNotification_Lock>(s_cache, ModuleName, "SHChangeNotification_Lock");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeSHChangeNotification_Lock(HANDLE hChange, std::uint32_t dwProcId, void** pppidl, std::int32_t* plEvent) noexcept
{
    const auto fn = ResolveSHChangeNotification_Lock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hChange, dwProcId, pppidl, plEvent);
}
/// @brief Dynamic wrapper for `SHChangeNotification_Unlock` (ord=645 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHChangeNotification_Unlock = std::int32_t(CBNT_WINAPI*)(HANDLE hLock);
[[nodiscard]] inline std::expected<TFnSHChangeNotification_Unlock, LoadError> ResolveSHChangeNotification_Unlock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHChangeNotification_Unlock>(s_cache, ModuleName, "SHChangeNotification_Unlock");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHChangeNotification_Unlock(HANDLE hLock) noexcept
{
    const auto fn = ResolveSHChangeNotification_Unlock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hLock);
}
/// @brief Dynamic wrapper for `SHChangeNotify` (ord=329 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHChangeNotify = void(CBNT_WINAPI*)(std::int32_t wEventId, std::uint32_t uFlags, const void* dwItem1, const void* dwItem2);
[[nodiscard]] inline std::expected<TFnSHChangeNotify, LoadError> ResolveSHChangeNotify() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHChangeNotify>(s_cache, ModuleName, "SHChangeNotify");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHChangeNotify(std::int32_t wEventId, std::uint32_t uFlags, const void* dwItem1, const void* dwItem2) noexcept
{
    const auto fn = ResolveSHChangeNotify();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(wEventId, uFlags, dwItem1, dwItem2);
    return {};
}
/// @brief Dynamic wrapper for `SHChangeNotifyDeregister` (ord=4 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHChangeNotifyDeregister = std::int32_t(CBNT_WINAPI*)(std::uint32_t ulID);
[[nodiscard]] inline std::expected<TFnSHChangeNotifyDeregister, LoadError> ResolveSHChangeNotifyDeregister() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHChangeNotifyDeregister>(s_cache, ModuleName, "SHChangeNotifyDeregister");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHChangeNotifyDeregister(std::uint32_t ulID) noexcept
{
    const auto fn = ResolveSHChangeNotifyDeregister();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ulID);
}
/// @brief Dynamic wrapper for `SHChangeNotifyRegister` (ord=2 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHChangeNotifyRegister = std::uint32_t(CBNT_WINAPI*)(HWND hwnd, std::int32_t fSources, std::int32_t fEvents, std::uint32_t wMsg, std::int32_t cEntries, const void* pshcne);
[[nodiscard]] inline std::expected<TFnSHChangeNotifyRegister, LoadError> ResolveSHChangeNotifyRegister() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHChangeNotifyRegister>(s_cache, ModuleName, "SHChangeNotifyRegister");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSHChangeNotifyRegister(HWND hwnd, std::int32_t fSources, std::int32_t fEvents, std::uint32_t wMsg, std::int32_t cEntries, const void* pshcne) noexcept
{
    const auto fn = ResolveSHChangeNotifyRegister();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, fSources, fEvents, wMsg, cEntries, pshcne);
}
/// @brief Dynamic wrapper for `SHChangeNotifyRegisterThread` (ord=330 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHChangeNotifyRegisterThread = void(CBNT_WINAPI*)(std::uint32_t status);
[[nodiscard]] inline std::expected<TFnSHChangeNotifyRegisterThread, LoadError> ResolveSHChangeNotifyRegisterThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHChangeNotifyRegisterThread>(s_cache, ModuleName, "SHChangeNotifyRegisterThread");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHChangeNotifyRegisterThread(std::uint32_t status) noexcept
{
    const auto fn = ResolveSHChangeNotifyRegisterThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(status);
    return {};
}
/// @brief Verified via SysWOW64 `_SHChangeNotifySuspendResumeStub@16` (4x4B = 16B). (ord=331 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnSHChangeNotifySuspendResume = std::int32_t(CBNT_WINAPI*)(std::int32_t suspend, const void* pidl, std::int32_t recursive, std::uint32_t reserved);
[[nodiscard]] inline std::expected<TFnSHChangeNotifySuspendResume, LoadError> ResolveSHChangeNotifySuspendResume() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHChangeNotifySuspendResume>(s_cache, ModuleName, "SHChangeNotifySuspendResume");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHChangeNotifySuspendResume(std::int32_t suspend, const void* pidl, std::int32_t recursive, std::uint32_t reserved) noexcept
{
    const auto fn = ResolveSHChangeNotifySuspendResume();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(suspend, pidl, recursive, reserved);
}
/// @brief Dynamic wrapper for `SHCloneSpecialIDList` (ord=89 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHCloneSpecialIDList = void*(CBNT_WINAPI*)(HWND hwnd, std::int32_t csidl, std::int32_t fCreate);
[[nodiscard]] inline std::expected<TFnSHCloneSpecialIDList, LoadError> ResolveSHCloneSpecialIDList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCloneSpecialIDList>(s_cache, ModuleName, "SHCloneSpecialIDList");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHCloneSpecialIDList(HWND hwnd, std::int32_t csidl, std::int32_t fCreate) noexcept
{
    const auto fn = ResolveSHCloneSpecialIDList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, csidl, fCreate);
}
/// @brief Dynamic wrapper for `SHCoCreateInstance` (ord=102 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=api-ms-win-shell-shellcom-l1-1-0.SHCoCreateInstance).
using TFnSHCoCreateInstance = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszCLSID, const GUID* pclsid, void* pUnkOuter, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHCoCreateInstance, LoadError> ResolveSHCoCreateInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCoCreateInstance>(s_cache, ModuleName, "SHCoCreateInstance");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCoCreateInstance(const wchar_t* pszCLSID, const GUID* pclsid, void* pUnkOuter, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHCoCreateInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszCLSID, pclsid, pUnkOuter, riid, ppv);
}
/// @brief Forwarded to ext-ms-win-shell32-shellcom-l1-1-0 (matches SHCoCreateInstance, 20B stdcall). (ord=332 | minBuild=26100 | abi=manual_oracle_verified | fwd=ext-ms-win-shell32-shellcom-l1-1-0.SHCoCreateInstanceWorker)
using TFnSHCoCreateInstanceWorker = std::int32_t(CBNT_WINAPI*)(const wchar_t* clsidString, const GUID* clsid, void* outerUnknown, const GUID* iid, void** outObject);
[[nodiscard]] inline std::expected<TFnSHCoCreateInstanceWorker, LoadError> ResolveSHCoCreateInstanceWorker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCoCreateInstanceWorker>(s_cache, ModuleName, "SHCoCreateInstanceWorker");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCoCreateInstanceWorker(const wchar_t* clsidString, const GUID* clsid, void* outerUnknown, const GUID* iid, void** outObject) noexcept
{
    const auto fn = ResolveSHCoCreateInstanceWorker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsidString, clsid, outerUnknown, iid, outObject);
}
/// @brief Dynamic wrapper for `SHCreateAssociationRegistration` (ord=333 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHCreateAssociationRegistration = std::int32_t(CBNT_WINAPI*)(const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHCreateAssociationRegistration, LoadError> ResolveSHCreateAssociationRegistration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateAssociationRegistration>(s_cache, ModuleName, "SHCreateAssociationRegistration");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateAssociationRegistration(const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHCreateAssociationRegistration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(riid, ppv);
}
/// @brief Dynamic wrapper for `SHCreateCategoryEnum` (ord=334 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=44B).
using TFnSHCreateCategoryEnum = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::int32_t value, std::int32_t value2, std::int32_t value3, std::int32_t value4, std::uintptr_t contextValue4, void* punkSite, std::uintptr_t contextValue5, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnSHCreateCategoryEnum, LoadError> ResolveSHCreateCategoryEnum() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateCategoryEnum>(s_cache, ModuleName, "SHCreateCategoryEnum");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateCategoryEnum(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::int32_t value, std::int32_t value2, std::int32_t value3, std::int32_t value4, std::uintptr_t contextValue4, void* punkSite, std::uintptr_t contextValue5, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveSHCreateCategoryEnum();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3, value, value2, value3, value4, contextValue4, punkSite, contextValue5, outQword);
}
/// @brief Dynamic wrapper for `SHCreateDataObject` (ord=335 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHCreateDataObject = std::int32_t(CBNT_WINAPI*)(const void* pidlFolder, std::uint32_t cidl, const void* apidl, void* pdtInner, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHCreateDataObject, LoadError> ResolveSHCreateDataObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateDataObject>(s_cache, ModuleName, "SHCreateDataObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateDataObject(const void* pidlFolder, std::uint32_t cidl, const void* apidl, void* pdtInner, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHCreateDataObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidlFolder, cidl, apidl, pdtInner, riid, ppv);
}
/// @brief Dynamic wrapper for `SHCreateDefaultContextMenu` (ord=336 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHCreateDefaultContextMenu = std::int32_t(CBNT_WINAPI*)(const void* pdcm, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHCreateDefaultContextMenu, LoadError> ResolveSHCreateDefaultContextMenu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateDefaultContextMenu>(s_cache, ModuleName, "SHCreateDefaultContextMenu");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateDefaultContextMenu(const void* pdcm, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHCreateDefaultContextMenu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdcm, riid, ppv);
}
/// @brief Dynamic wrapper for `SHCreateDefaultExtractIcon` (ord=337 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHCreateDefaultExtractIcon = std::int32_t(CBNT_WINAPI*)(const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHCreateDefaultExtractIcon, LoadError> ResolveSHCreateDefaultExtractIcon() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateDefaultExtractIcon>(s_cache, ModuleName, "SHCreateDefaultExtractIcon");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateDefaultExtractIcon(const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHCreateDefaultExtractIcon();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(riid, ppv);
}
/// @brief Dynamic wrapper for `SHCreateDefaultPropertiesOp` (ord=338 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHCreateDefaultPropertiesOp = std::int32_t(CBNT_WINAPI*)(void* psi, void** ppFileOp);
[[nodiscard]] inline std::expected<TFnSHCreateDefaultPropertiesOp, LoadError> ResolveSHCreateDefaultPropertiesOp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateDefaultPropertiesOp>(s_cache, ModuleName, "SHCreateDefaultPropertiesOp");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateDefaultPropertiesOp(void* psi, void** ppFileOp) noexcept
{
    const auto fn = ResolveSHCreateDefaultPropertiesOp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psi, ppFileOp);
}
/// @brief Dynamic wrapper for `SHCreateDirectory` (ord=165 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHCreateDirectory = std::int32_t(CBNT_WINAPI*)(HWND hwnd, const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnSHCreateDirectory, LoadError> ResolveSHCreateDirectory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateDirectory>(s_cache, ModuleName, "SHCreateDirectory");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateDirectory(HWND hwnd, const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveSHCreateDirectory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszPath);
}
/// @brief Dynamic wrapper for `SHCreateDirectoryExA` (ord=339 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHCreateDirectoryExA = std::int32_t(CBNT_WINAPI*)(HWND hwnd, const char* pszPath, const SECURITY_ATTRIBUTES* psa);
[[nodiscard]] inline std::expected<TFnSHCreateDirectoryExA, LoadError> ResolveSHCreateDirectoryExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateDirectoryExA>(s_cache, ModuleName, "SHCreateDirectoryExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateDirectoryExA(HWND hwnd, const char* pszPath, const SECURITY_ATTRIBUTES* psa) noexcept
{
    const auto fn = ResolveSHCreateDirectoryExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszPath, psa);
}
/// @brief Dynamic wrapper for `SHCreateDirectoryExW` (ord=340 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHCreateDirectoryExW = std::int32_t(CBNT_WINAPI*)(HWND hwnd, const wchar_t* pszPath, const SECURITY_ATTRIBUTES* psa);
[[nodiscard]] inline std::expected<TFnSHCreateDirectoryExW, LoadError> ResolveSHCreateDirectoryExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateDirectoryExW>(s_cache, ModuleName, "SHCreateDirectoryExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateDirectoryExW(HWND hwnd, const wchar_t* pszPath, const SECURITY_ATTRIBUTES* psa) noexcept
{
    const auto fn = ResolveSHCreateDirectoryExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszPath, psa);
}
/// @brief Dynamic wrapper for `SHCreateDrvExtIcon` (ord=341 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHCreateDrvExtIcon = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszSrch, void* context, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHCreateDrvExtIcon, LoadError> ResolveSHCreateDrvExtIcon() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateDrvExtIcon>(s_cache, ModuleName, "SHCreateDrvExtIcon");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateDrvExtIcon(const wchar_t* pszSrch, void* context, void** outPointer) noexcept
{
    const auto fn = ResolveSHCreateDrvExtIcon();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSrch, context, outPointer);
}
/// @brief Dynamic wrapper for `SHCreateFileExtractIconW` (ord=743 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHCreateFileExtractIconW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszFile, std::uint32_t dwFileAttributes, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHCreateFileExtractIconW, LoadError> ResolveSHCreateFileExtractIconW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateFileExtractIconW>(s_cache, ModuleName, "SHCreateFileExtractIconW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateFileExtractIconW(const wchar_t* pszFile, std::uint32_t dwFileAttributes, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHCreateFileExtractIconW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFile, dwFileAttributes, riid, ppv);
}
/// @brief Dynamic wrapper for `SHCreateItemFromIDList` (ord=342 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHCreateItemFromIDList = std::int32_t(CBNT_WINAPI*)(const void* pidl, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHCreateItemFromIDList, LoadError> ResolveSHCreateItemFromIDList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateItemFromIDList>(s_cache, ModuleName, "SHCreateItemFromIDList");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateItemFromIDList(const void* pidl, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHCreateItemFromIDList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl, riid, ppv);
}
/// @brief Dynamic wrapper for `SHCreateItemFromParsingName` (ord=343 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHCreateItemFromParsingName = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath, void* pbc, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHCreateItemFromParsingName, LoadError> ResolveSHCreateItemFromParsingName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateItemFromParsingName>(s_cache, ModuleName, "SHCreateItemFromParsingName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateItemFromParsingName(const wchar_t* pszPath, void* pbc, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHCreateItemFromParsingName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pbc, riid, ppv);
}
/// @brief Dynamic wrapper for `SHCreateItemFromRelativeName` (ord=344 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHCreateItemFromRelativeName = std::int32_t(CBNT_WINAPI*)(void* psiParent, const wchar_t* pszName, void* pbc, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHCreateItemFromRelativeName, LoadError> ResolveSHCreateItemFromRelativeName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateItemFromRelativeName>(s_cache, ModuleName, "SHCreateItemFromRelativeName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateItemFromRelativeName(void* psiParent, const wchar_t* pszName, void* pbc, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHCreateItemFromRelativeName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psiParent, pszName, pbc, riid, ppv);
}
/// @brief Dynamic wrapper for `SHCreateItemInKnownFolder` (ord=345 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHCreateItemInKnownFolder = std::int32_t(CBNT_WINAPI*)(const void* kfid, std::uint32_t dwKFFlags, const wchar_t* pszItem, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHCreateItemInKnownFolder, LoadError> ResolveSHCreateItemInKnownFolder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateItemInKnownFolder>(s_cache, ModuleName, "SHCreateItemInKnownFolder");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateItemInKnownFolder(const void* kfid, std::uint32_t dwKFFlags, const wchar_t* pszItem, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHCreateItemInKnownFolder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(kfid, dwKFFlags, pszItem, riid, ppv);
}
/// @brief Dynamic wrapper for `SHCreateItemWithParent` (ord=346 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHCreateItemWithParent = std::int32_t(CBNT_WINAPI*)(const void* pidlParent, void* psfParent, const void* pidl, const GUID* riid, void** ppvItem);
[[nodiscard]] inline std::expected<TFnSHCreateItemWithParent, LoadError> ResolveSHCreateItemWithParent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateItemWithParent>(s_cache, ModuleName, "SHCreateItemWithParent");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateItemWithParent(const void* pidlParent, void* psfParent, const void* pidl, const GUID* riid, void** ppvItem) noexcept
{
    const auto fn = ResolveSHCreateItemWithParent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidlParent, psfParent, pidl, riid, ppvItem);
}
/// @brief Standard RunDLL32 entry verified via SysWOW64 `_SHCreateLocalServerRunDll@16`. (ord=347 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnSHCreateLocalServerRunDll = void(CBNT_WINAPI*)(HWND hwnd, HINSTANCE instance, const wchar_t* cmdLine, std::int32_t cmdShow);
[[nodiscard]] inline std::expected<TFnSHCreateLocalServerRunDll, LoadError> ResolveSHCreateLocalServerRunDll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateLocalServerRunDll>(s_cache, ModuleName, "SHCreateLocalServerRunDll");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHCreateLocalServerRunDll(HWND hwnd, HINSTANCE instance, const wchar_t* cmdLine, std::int32_t cmdShow) noexcept
{
    const auto fn = ResolveSHCreateLocalServerRunDll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hwnd, instance, cmdLine, cmdShow);
    return {};
}
/// @brief Dynamic wrapper for `SHCreateProcessAsUserW` (ord=348 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHCreateProcessAsUserW = std::int32_t(CBNT_WINAPI*)(void* pscpi);
[[nodiscard]] inline std::expected<TFnSHCreateProcessAsUserW, LoadError> ResolveSHCreateProcessAsUserW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateProcessAsUserW>(s_cache, ModuleName, "SHCreateProcessAsUserW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateProcessAsUserW(void* pscpi) noexcept
{
    const auto fn = ResolveSHCreateProcessAsUserW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pscpi);
}
/// @brief Dynamic wrapper for `SHCreatePropSheetExtArray` (ord=168 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHCreatePropSheetExtArray = void*(CBNT_WINAPI*)(HKEY hKey, const wchar_t* pszSubKey, std::uint32_t max_iface);
[[nodiscard]] inline std::expected<TFnSHCreatePropSheetExtArray, LoadError> ResolveSHCreatePropSheetExtArray() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreatePropSheetExtArray>(s_cache, ModuleName, "SHCreatePropSheetExtArray");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHCreatePropSheetExtArray(HKEY hKey, const wchar_t* pszSubKey, std::uint32_t max_iface) noexcept
{
    const auto fn = ResolveSHCreatePropSheetExtArray();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pszSubKey, max_iface);
}
/// @brief Dynamic wrapper for `SHCreateQueryCancelAutoPlayMoniker` (ord=349 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHCreateQueryCancelAutoPlayMoniker = std::int32_t(CBNT_WINAPI*)(void** ppmoniker);
[[nodiscard]] inline std::expected<TFnSHCreateQueryCancelAutoPlayMoniker, LoadError> ResolveSHCreateQueryCancelAutoPlayMoniker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateQueryCancelAutoPlayMoniker>(s_cache, ModuleName, "SHCreateQueryCancelAutoPlayMoniker");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateQueryCancelAutoPlayMoniker(void** ppmoniker) noexcept
{
    const auto fn = ResolveSHCreateQueryCancelAutoPlayMoniker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppmoniker);
}
/// @brief Dynamic wrapper for `SHCreateShellFolderView` (ord=256 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHCreateShellFolderView = std::int32_t(CBNT_WINAPI*)(const void* pcsfv, void** ppsv);
[[nodiscard]] inline std::expected<TFnSHCreateShellFolderView, LoadError> ResolveSHCreateShellFolderView() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateShellFolderView>(s_cache, ModuleName, "SHCreateShellFolderView");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateShellFolderView(const void* pcsfv, void** ppsv) noexcept
{
    const auto fn = ResolveSHCreateShellFolderView();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pcsfv, ppsv);
}
/// @brief Dynamic wrapper for `SHCreateShellFolderViewEx` (ord=174 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHCreateShellFolderViewEx = std::int32_t(CBNT_WINAPI*)(void* pcsfv, void** ppsv);
[[nodiscard]] inline std::expected<TFnSHCreateShellFolderViewEx, LoadError> ResolveSHCreateShellFolderViewEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateShellFolderViewEx>(s_cache, ModuleName, "SHCreateShellFolderViewEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateShellFolderViewEx(void* pcsfv, void** ppsv) noexcept
{
    const auto fn = ResolveSHCreateShellFolderViewEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pcsfv, ppsv);
}
/// @brief Dynamic wrapper for `SHCreateShellItem` (ord=350 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHCreateShellItem = std::int32_t(CBNT_WINAPI*)(const void* pidlParent, void* psfParent, const void* pidl, void** ppsi);
[[nodiscard]] inline std::expected<TFnSHCreateShellItem, LoadError> ResolveSHCreateShellItem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateShellItem>(s_cache, ModuleName, "SHCreateShellItem");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateShellItem(const void* pidlParent, void* psfParent, const void* pidl, void** ppsi) noexcept
{
    const auto fn = ResolveSHCreateShellItem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidlParent, psfParent, pidl, ppsi);
}
/// @brief Dynamic wrapper for `SHCreateShellItemArray` (ord=351 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHCreateShellItemArray = std::int32_t(CBNT_WINAPI*)(const void* pidlParent, void* psf, std::uint32_t cidl, const void* ppidl, void** ppsiItemArray);
[[nodiscard]] inline std::expected<TFnSHCreateShellItemArray, LoadError> ResolveSHCreateShellItemArray() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateShellItemArray>(s_cache, ModuleName, "SHCreateShellItemArray");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateShellItemArray(const void* pidlParent, void* psf, std::uint32_t cidl, const void* ppidl, void** ppsiItemArray) noexcept
{
    const auto fn = ResolveSHCreateShellItemArray();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidlParent, psf, cidl, ppidl, ppsiItemArray);
}
/// @brief Dynamic wrapper for `SHCreateShellItemArrayFromDataObject` (ord=352 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHCreateShellItemArrayFromDataObject = std::int32_t(CBNT_WINAPI*)(void* pdo, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHCreateShellItemArrayFromDataObject, LoadError> ResolveSHCreateShellItemArrayFromDataObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateShellItemArrayFromDataObject>(s_cache, ModuleName, "SHCreateShellItemArrayFromDataObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateShellItemArrayFromDataObject(void* pdo, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHCreateShellItemArrayFromDataObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdo, riid, ppv);
}
/// @brief Dynamic wrapper for `SHCreateShellItemArrayFromIDLists` (ord=353 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHCreateShellItemArrayFromIDLists = std::int32_t(CBNT_WINAPI*)(std::uint32_t cidl, const void* rgpidl, void** ppsiItemArray);
[[nodiscard]] inline std::expected<TFnSHCreateShellItemArrayFromIDLists, LoadError> ResolveSHCreateShellItemArrayFromIDLists() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateShellItemArrayFromIDLists>(s_cache, ModuleName, "SHCreateShellItemArrayFromIDLists");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateShellItemArrayFromIDLists(std::uint32_t cidl, const void* rgpidl, void** ppsiItemArray) noexcept
{
    const auto fn = ResolveSHCreateShellItemArrayFromIDLists();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cidl, rgpidl, ppsiItemArray);
}
/// @brief Dynamic wrapper for `SHCreateShellItemArrayFromShellItem` (ord=354 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHCreateShellItemArrayFromShellItem = std::int32_t(CBNT_WINAPI*)(void* psi, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHCreateShellItemArrayFromShellItem, LoadError> ResolveSHCreateShellItemArrayFromShellItem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateShellItemArrayFromShellItem>(s_cache, ModuleName, "SHCreateShellItemArrayFromShellItem");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateShellItemArrayFromShellItem(void* psi, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHCreateShellItemArrayFromShellItem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psi, riid, ppv);
}
/// @brief Dynamic wrapper for `SHCreateStdEnumFmtEtc` (ord=74 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHCreateStdEnumFmtEtc = std::int32_t(CBNT_WINAPI*)(std::uint32_t cfmt, const void* afmt, void** ppenumFormatEtc);
[[nodiscard]] inline std::expected<TFnSHCreateStdEnumFmtEtc, LoadError> ResolveSHCreateStdEnumFmtEtc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateStdEnumFmtEtc>(s_cache, ModuleName, "SHCreateStdEnumFmtEtc");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateStdEnumFmtEtc(std::uint32_t cfmt, const void* afmt, void** ppenumFormatEtc) noexcept
{
    const auto fn = ResolveSHCreateStdEnumFmtEtc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cfmt, afmt, ppenumFormatEtc);
}
/// @brief Dynamic wrapper for `SHDefExtractIconA` (ord=3 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHDefExtractIconA = std::int32_t(CBNT_WINAPI*)(const char* pszIconFile, std::int32_t iIndex, std::uint32_t uFlags, HICON* phiconLarge, HICON* phiconSmall, std::uint32_t nIconSize);
[[nodiscard]] inline std::expected<TFnSHDefExtractIconA, LoadError> ResolveSHDefExtractIconA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHDefExtractIconA>(s_cache, ModuleName, "SHDefExtractIconA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHDefExtractIconA(const char* pszIconFile, std::int32_t iIndex, std::uint32_t uFlags, HICON* phiconLarge, HICON* phiconSmall, std::uint32_t nIconSize) noexcept
{
    const auto fn = ResolveSHDefExtractIconA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIconFile, iIndex, uFlags, phiconLarge, phiconSmall, nIconSize);
}
/// @brief Dynamic wrapper for `SHDefExtractIconW` (ord=6 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHDefExtractIconW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszIconFile, std::int32_t iIndex, std::uint32_t uFlags, HICON* phiconLarge, HICON* phiconSmall, std::uint32_t nIconSize);
[[nodiscard]] inline std::expected<TFnSHDefExtractIconW, LoadError> ResolveSHDefExtractIconW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHDefExtractIconW>(s_cache, ModuleName, "SHDefExtractIconW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHDefExtractIconW(const wchar_t* pszIconFile, std::int32_t iIndex, std::uint32_t uFlags, HICON* phiconLarge, HICON* phiconSmall, std::uint32_t nIconSize) noexcept
{
    const auto fn = ResolveSHDefExtractIconW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIconFile, iIndex, uFlags, phiconLarge, phiconSmall, nIconSize);
}
/// @brief Dynamic wrapper for `SHDestroyPropSheetExtArray` (ord=169 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHDestroyPropSheetExtArray = void(CBNT_WINAPI*)(void* hpsxa);
[[nodiscard]] inline std::expected<TFnSHDestroyPropSheetExtArray, LoadError> ResolveSHDestroyPropSheetExtArray() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHDestroyPropSheetExtArray>(s_cache, ModuleName, "SHDestroyPropSheetExtArray");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHDestroyPropSheetExtArray(void* hpsxa) noexcept
{
    const auto fn = ResolveSHDestroyPropSheetExtArray();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hpsxa);
    return {};
}
/// @brief Dynamic wrapper for `SHDoDragDrop` (ord=88 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHDoDragDrop = std::int32_t(CBNT_WINAPI*)(HWND hwnd, void* pdata, void* pdsrc, std::uint32_t dwEffect, std::uint32_t* pdwEffect);
[[nodiscard]] inline std::expected<TFnSHDoDragDrop, LoadError> ResolveSHDoDragDrop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHDoDragDrop>(s_cache, ModuleName, "SHDoDragDrop");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHDoDragDrop(HWND hwnd, void* pdata, void* pdsrc, std::uint32_t dwEffect, std::uint32_t* pdwEffect) noexcept
{
    const auto fn = ResolveSHDoDragDrop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pdata, pdsrc, dwEffect, pdwEffect);
}
/// @brief Dynamic wrapper for `SHELL32_AddToBackIconTable` (ord=355 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_AddToBackIconTable = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnSHELL32_AddToBackIconTable, LoadError> ResolveSHELL32_AddToBackIconTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_AddToBackIconTable>(s_cache, ModuleName, "SHELL32_AddToBackIconTable");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_AddToBackIconTable(void* context, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveSHELL32_AddToBackIconTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outInt);
}
/// @brief Dynamic wrapper for `SHELL32_AddToFrontIconTable` (ord=356 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHELL32_AddToFrontIconTable = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, std::int32_t value, std::uint32_t flags, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnSHELL32_AddToFrontIconTable, LoadError> ResolveSHELL32_AddToFrontIconTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_AddToFrontIconTable>(s_cache, ModuleName, "SHELL32_AddToFrontIconTable");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_AddToFrontIconTable(const std::uint16_t* inputWords, std::int32_t value, std::uint32_t flags, std::int32_t value2) noexcept
{
    const auto fn = ResolveSHELL32_AddToFrontIconTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, value, flags, value2);
}
/// @brief Dynamic wrapper for `SHELL32_AreAllItemsAvailable` (ord=357 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHELL32_AreAllItemsAvailable = std::uintptr_t(CBNT_WINAPI*)(std::int32_t value, HWND window, void* context, void* context2);
[[nodiscard]] inline std::expected<TFnSHELL32_AreAllItemsAvailable, LoadError> ResolveSHELL32_AreAllItemsAvailable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_AreAllItemsAvailable>(s_cache, ModuleName, "SHELL32_AreAllItemsAvailable");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_AreAllItemsAvailable(std::int32_t value, HWND window, void* context, void* context2) noexcept
{
    const auto fn = ResolveSHELL32_AreAllItemsAvailable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, window, context, context2);
}
/// @brief Dynamic wrapper for `SHELL32_CCommonPlacesFolder_CreateInstance` (ord=358 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_CCommonPlacesFolder_CreateInstance = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnSHELL32_CCommonPlacesFolder_CreateInstance, LoadError> ResolveSHELL32_CCommonPlacesFolder_CreateInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CCommonPlacesFolder_CreateInstance>(s_cache, ModuleName, "SHELL32_CCommonPlacesFolder_CreateInstance");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CCommonPlacesFolder_CreateInstance(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveSHELL32_CCommonPlacesFolder_CreateInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, outQword);
}
/// @brief Dynamic wrapper for `SHELL32_CDBurn_CloseSession` (ord=359 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_CDBurn_CloseSession = void(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnSHELL32_CDBurn_CloseSession, LoadError> ResolveSHELL32_CDBurn_CloseSession() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDBurn_CloseSession>(s_cache, ModuleName, "SHELL32_CDBurn_CloseSession");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHELL32_CDBurn_CloseSession(std::int32_t value) noexcept
{
    const auto fn = ResolveSHELL32_CDBurn_CloseSession();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(value);
    return {};
}
/// @brief Dynamic wrapper for `SHELL32_CDBurn_DriveSupportedForDataBurn` (ord=360 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_CDBurn_DriveSupportedForDataBurn = std::uintptr_t(CBNT_WINAPI*)(const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnSHELL32_CDBurn_DriveSupportedForDataBurn, LoadError> ResolveSHELL32_CDBurn_DriveSupportedForDataBurn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDBurn_DriveSupportedForDataBurn>(s_cache, ModuleName, "SHELL32_CDBurn_DriveSupportedForDataBurn");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_CDBurn_DriveSupportedForDataBurn(const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveSHELL32_CDBurn_DriveSupportedForDataBurn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords);
}
/// @brief Dynamic wrapper for `SHELL32_CDBurn_Erase` (ord=361 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_CDBurn_Erase = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSHELL32_CDBurn_Erase, LoadError> ResolveSHELL32_CDBurn_Erase() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDBurn_Erase>(s_cache, ModuleName, "SHELL32_CDBurn_Erase");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CDBurn_Erase(std::uint32_t flags) noexcept
{
    const auto fn = ResolveSHELL32_CDBurn_Erase();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Dynamic wrapper for `SHELL32_CDBurn_GetCDInfo` (ord=362 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_CDBurn_GetCDInfo = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, std::uint32_t* outValue, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnSHELL32_CDBurn_GetCDInfo, LoadError> ResolveSHELL32_CDBurn_GetCDInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDBurn_GetCDInfo>(s_cache, ModuleName, "SHELL32_CDBurn_GetCDInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CDBurn_GetCDInfo(const std::uint16_t* inputWords, std::uint32_t* outValue, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveSHELL32_CDBurn_GetCDInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, outValue, outValue2);
}
/// @brief Dynamic wrapper for `SHELL32_CDBurn_GetLiveFSDiscInfo` (ord=363 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_CDBurn_GetLiveFSDiscInfo = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::int32_t* outInt, std::int32_t* outInt2);
[[nodiscard]] inline std::expected<TFnSHELL32_CDBurn_GetLiveFSDiscInfo, LoadError> ResolveSHELL32_CDBurn_GetLiveFSDiscInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDBurn_GetLiveFSDiscInfo>(s_cache, ModuleName, "SHELL32_CDBurn_GetLiveFSDiscInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CDBurn_GetLiveFSDiscInfo(std::uint32_t flags, std::int32_t* outInt, std::int32_t* outInt2) noexcept
{
    const auto fn = ResolveSHELL32_CDBurn_GetLiveFSDiscInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outInt, outInt2);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=364 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnSHELL32_CDBurn_GetStagingPathOrNormalPath = std::uintptr_t(CBNT_WINAPI*)(std::int64_t* outInt64, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnSHELL32_CDBurn_GetStagingPathOrNormalPath, LoadError> ResolveSHELL32_CDBurn_GetStagingPathOrNormalPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDBurn_GetStagingPathOrNormalPath>(s_cache, ModuleName, "SHELL32_CDBurn_GetStagingPathOrNormalPath");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_CDBurn_GetStagingPathOrNormalPath(std::int64_t* outInt64, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveSHELL32_CDBurn_GetStagingPathOrNormalPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outInt64, outQword);
}
/// @brief Dynamic wrapper for `SHELL32_CDBurn_GetTaskInfo` (ord=365 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSHELL32_CDBurn_GetTaskInfo = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::int32_t* outInt, std::int32_t* outInt2, std::int32_t* outInt3, std::int32_t* outInt4);
[[nodiscard]] inline std::expected<TFnSHELL32_CDBurn_GetTaskInfo, LoadError> ResolveSHELL32_CDBurn_GetTaskInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDBurn_GetTaskInfo>(s_cache, ModuleName, "SHELL32_CDBurn_GetTaskInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CDBurn_GetTaskInfo(std::uint32_t flags, std::int32_t* outInt, std::int32_t* outInt2, std::int32_t* outInt3, std::int32_t* outInt4) noexcept
{
    const auto fn = ResolveSHELL32_CDBurn_GetTaskInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outInt, outInt2, outInt3, outInt4);
}
/// @brief Dynamic wrapper for `SHELL32_CDBurn_IsBlankDisc` (ord=366 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_CDBurn_IsBlankDisc = std::uintptr_t(CBNT_WINAPI*)(const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnSHELL32_CDBurn_IsBlankDisc, LoadError> ResolveSHELL32_CDBurn_IsBlankDisc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDBurn_IsBlankDisc>(s_cache, ModuleName, "SHELL32_CDBurn_IsBlankDisc");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_CDBurn_IsBlankDisc(const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveSHELL32_CDBurn_IsBlankDisc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords);
}
/// @brief Dynamic wrapper for `SHELL32_CDBurn_IsBlankDisc2` (ord=367 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_CDBurn_IsBlankDisc2 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnSHELL32_CDBurn_IsBlankDisc2, LoadError> ResolveSHELL32_CDBurn_IsBlankDisc2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDBurn_IsBlankDisc2>(s_cache, ModuleName, "SHELL32_CDBurn_IsBlankDisc2");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_CDBurn_IsBlankDisc2(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveSHELL32_CDBurn_IsBlankDisc2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `SHELL32_CDBurn_IsLiveFS` (ord=368 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_CDBurn_IsLiveFS = void(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnSHELL32_CDBurn_IsLiveFS, LoadError> ResolveSHELL32_CDBurn_IsLiveFS() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDBurn_IsLiveFS>(s_cache, ModuleName, "SHELL32_CDBurn_IsLiveFS");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHELL32_CDBurn_IsLiveFS(std::uintptr_t contextValue, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveSHELL32_CDBurn_IsLiveFS();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contextValue, outInt);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=369 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnSHELL32_CDBurn_OnDeviceChange = std::uintptr_t(CBNT_WINAPI*)(std::int32_t value, std::uint16_t* outputWords);
[[nodiscard]] inline std::expected<TFnSHELL32_CDBurn_OnDeviceChange, LoadError> ResolveSHELL32_CDBurn_OnDeviceChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDBurn_OnDeviceChange>(s_cache, ModuleName, "SHELL32_CDBurn_OnDeviceChange");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_CDBurn_OnDeviceChange(std::int32_t value, std::uint16_t* outputWords) noexcept
{
    const auto fn = ResolveSHELL32_CDBurn_OnDeviceChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, outputWords);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=370 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnSHELL32_CDBurn_OnEject = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSHELL32_CDBurn_OnEject, LoadError> ResolveSHELL32_CDBurn_OnEject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDBurn_OnEject>(s_cache, ModuleName, "SHELL32_CDBurn_OnEject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CDBurn_OnEject(std::uintptr_t contextValue, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSHELL32_CDBurn_OnEject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags);
}
/// @brief Dynamic wrapper for `SHELL32_CDBurn_OnMediaChange` (ord=371 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_CDBurn_OnMediaChange = std::int32_t(CBNT_WINAPI*)(std::int32_t value, const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnSHELL32_CDBurn_OnMediaChange, LoadError> ResolveSHELL32_CDBurn_OnMediaChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDBurn_OnMediaChange>(s_cache, ModuleName, "SHELL32_CDBurn_OnMediaChange");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CDBurn_OnMediaChange(std::int32_t value, const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveSHELL32_CDBurn_OnMediaChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, inputWords);
}
/// @brief Dynamic wrapper for `SHELL32_CDefFolderMenu_Create2` (ord=372 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnSHELL32_CDefFolderMenu_Create2 = std::int32_t(CBNT_WINAPI*)(const void* pidlFolder, HWND hwnd, std::uint32_t cidl, void* apidl, void* psf, void* pfn, std::uint32_t nKeys, const HKEY* ahkeys, void** ppcm);
[[nodiscard]] inline std::expected<TFnSHELL32_CDefFolderMenu_Create2, LoadError> ResolveSHELL32_CDefFolderMenu_Create2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDefFolderMenu_Create2>(s_cache, ModuleName, "SHELL32_CDefFolderMenu_Create2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CDefFolderMenu_Create2(const void* pidlFolder, HWND hwnd, std::uint32_t cidl, void* apidl, void* psf, void* pfn, std::uint32_t nKeys, const HKEY* ahkeys, void** ppcm) noexcept
{
    const auto fn = ResolveSHELL32_CDefFolderMenu_Create2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidlFolder, hwnd, cidl, apidl, psf, pfn, nKeys, ahkeys, ppcm);
}
/// @brief Dynamic wrapper for `SHELL32_CDefFolderMenu_Create2Ex` (ord=373 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnSHELL32_CDefFolderMenu_Create2Ex = std::int32_t(CBNT_WINAPI*)(const void* pidlFolder, HWND hwnd, std::uint32_t cidl, void* apidl, void* psf, void* context, std::uint32_t nKeys, const HKEY* ahkeys, void** ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_CDefFolderMenu_Create2Ex, LoadError> ResolveSHELL32_CDefFolderMenu_Create2Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDefFolderMenu_Create2Ex>(s_cache, ModuleName, "SHELL32_CDefFolderMenu_Create2Ex");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CDefFolderMenu_Create2Ex(const void* pidlFolder, HWND hwnd, std::uint32_t cidl, void* apidl, void* psf, void* context, std::uint32_t nKeys, const HKEY* ahkeys, void** ppv) noexcept
{
    const auto fn = ResolveSHELL32_CDefFolderMenu_Create2Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidlFolder, hwnd, cidl, apidl, psf, context, nKeys, ahkeys, ppv);
}
/// @brief Dynamic wrapper for `SHELL32_CDefFolderMenu_MergeMenu` (ord=374 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHELL32_CDefFolderMenu_MergeMenu = std::int32_t(CBNT_WINAPI*)(HINSTANCE hInstance, std::int32_t value, std::int32_t menuName, std::intptr_t lParam);
[[nodiscard]] inline std::expected<TFnSHELL32_CDefFolderMenu_MergeMenu, LoadError> ResolveSHELL32_CDefFolderMenu_MergeMenu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDefFolderMenu_MergeMenu>(s_cache, ModuleName, "SHELL32_CDefFolderMenu_MergeMenu");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CDefFolderMenu_MergeMenu(HINSTANCE hInstance, std::int32_t value, std::int32_t menuName, std::intptr_t lParam) noexcept
{
    const auto fn = ResolveSHELL32_CDefFolderMenu_MergeMenu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInstance, value, menuName, lParam);
}
/// @brief Dynamic wrapper for `SHELL32_CDrivesContextMenu_Create` (ord=375 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSHELL32_CDrivesContextMenu_Create = std::int32_t(CBNT_WINAPI*)(void* psf, const void* pidl, HWND hwnd, std::uintptr_t contextValue, void** ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_CDrivesContextMenu_Create, LoadError> ResolveSHELL32_CDrivesContextMenu_Create() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDrivesContextMenu_Create>(s_cache, ModuleName, "SHELL32_CDrivesContextMenu_Create");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CDrivesContextMenu_Create(void* psf, const void* pidl, HWND hwnd, std::uintptr_t contextValue, void** ppv) noexcept
{
    const auto fn = ResolveSHELL32_CDrivesContextMenu_Create();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psf, pidl, hwnd, contextValue, ppv);
}
/// @brief Dynamic wrapper for `SHELL32_CDrivesDropTarget_Create` (ord=376 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_CDrivesDropTarget_Create = std::int32_t(CBNT_WINAPI*)(HWND window, const void* inputBuffer, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnSHELL32_CDrivesDropTarget_Create, LoadError> ResolveSHELL32_CDrivesDropTarget_Create() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDrivesDropTarget_Create>(s_cache, ModuleName, "SHELL32_CDrivesDropTarget_Create");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CDrivesDropTarget_Create(HWND window, const void* inputBuffer, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveSHELL32_CDrivesDropTarget_Create();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, inputBuffer, outQword);
}
/// @brief Dynamic wrapper for `SHELL32_CDrives_CreateSFVCB` (ord=377 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_CDrives_CreateSFVCB = std::uintptr_t(CBNT_WINAPI*)(void* context, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_CDrives_CreateSFVCB, LoadError> ResolveSHELL32_CDrives_CreateSFVCB() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CDrives_CreateSFVCB>(s_cache, ModuleName, "SHELL32_CDrives_CreateSFVCB");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_CDrives_CreateSFVCB(void* context, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_CDrives_CreateSFVCB();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outPointer);
}
/// @brief Dynamic wrapper for `SHELL32_CFSDropTarget_CreateInstance` (ord=378 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_CFSDropTarget_CreateInstance = std::uintptr_t(CBNT_WINAPI*)(void* objectContext, HWND window, std::int64_t* outInt64);
[[nodiscard]] inline std::expected<TFnSHELL32_CFSDropTarget_CreateInstance, LoadError> ResolveSHELL32_CFSDropTarget_CreateInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CFSDropTarget_CreateInstance>(s_cache, ModuleName, "SHELL32_CFSDropTarget_CreateInstance");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_CFSDropTarget_CreateInstance(void* objectContext, HWND window, std::int64_t* outInt64) noexcept
{
    const auto fn = ResolveSHELL32_CFSDropTarget_CreateInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, window, outInt64);
}
/// @brief Dynamic wrapper for `SHELL32_CFSFolderCallback_Create` (ord=379 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_CFSFolderCallback_Create = std::int32_t(CBNT_WINAPI*)(void* callback1, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_CFSFolderCallback_Create, LoadError> ResolveSHELL32_CFSFolderCallback_Create() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CFSFolderCallback_Create>(s_cache, ModuleName, "SHELL32_CFSFolderCallback_Create");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CFSFolderCallback_Create(void* callback1, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_CFSFolderCallback_Create();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(callback1, outPointer);
}
/// @brief Dynamic wrapper for `SHELL32_CFillPropertiesTask_CreateInstance` (ord=380 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHELL32_CFillPropertiesTask_CreateInstance = std::int32_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue, std::uintptr_t contextValue2, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_CFillPropertiesTask_CreateInstance, LoadError> ResolveSHELL32_CFillPropertiesTask_CreateInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CFillPropertiesTask_CreateInstance>(s_cache, ModuleName, "SHELL32_CFillPropertiesTask_CreateInstance");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CFillPropertiesTask_CreateInstance(void* context, std::uintptr_t contextValue, std::uintptr_t contextValue2, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_CFillPropertiesTask_CreateInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue, contextValue2, outPointer);
}
/// @brief Dynamic wrapper for `SHELL32_CLibraryDropTarget_CreateInstance` (ord=381 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHELL32_CLibraryDropTarget_CreateInstance = std::int32_t(CBNT_WINAPI*)(HWND window, std::uintptr_t contextValue, const void* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_CLibraryDropTarget_CreateInstance, LoadError> ResolveSHELL32_CLibraryDropTarget_CreateInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CLibraryDropTarget_CreateInstance>(s_cache, ModuleName, "SHELL32_CLibraryDropTarget_CreateInstance");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CLibraryDropTarget_CreateInstance(HWND window, std::uintptr_t contextValue, const void* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHELL32_CLibraryDropTarget_CreateInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, contextValue, riid, ppv);
}
/// @brief Exact x86 ABI verified via shell32.lib:_SHELL32_CLocationContextMenu_Create@16. Constant-return/SetLastError stub (reads 0 args; SysWOW64 ret 16). (ord=382 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=16B)
using TFnSHELL32_CLocationContextMenu_Create = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnSHELL32_CLocationContextMenu_Create, LoadError> ResolveSHELL32_CLocationContextMenu_Create() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CLocationContextMenu_Create>(s_cache, ModuleName, "SHELL32_CLocationContextMenu_Create");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CLocationContextMenu_Create(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveSHELL32_CLocationContextMenu_Create();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Dynamic wrapper for `SHELL32_CLocationFolderUI_CreateInstance` (ord=383 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHELL32_CLocationFolderUI_CreateInstance = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_CLocationFolderUI_CreateInstance, LoadError> ResolveSHELL32_CLocationFolderUI_CreateInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CLocationFolderUI_CreateInstance>(s_cache, ModuleName, "SHELL32_CLocationFolderUI_CreateInstance");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CLocationFolderUI_CreateInstance(void* context, void* context2, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_CLocationFolderUI_CreateInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, inputBuffer, outPointer);
}
/// @brief Dynamic wrapper for `SHELL32_CMountPoint_DoAutorun` (ord=384 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_CMountPoint_DoAutorun = void(CBNT_WINAPI*)(wchar_t* wideBuffer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSHELL32_CMountPoint_DoAutorun, LoadError> ResolveSHELL32_CMountPoint_DoAutorun() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CMountPoint_DoAutorun>(s_cache, ModuleName, "SHELL32_CMountPoint_DoAutorun");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHELL32_CMountPoint_DoAutorun(wchar_t* wideBuffer, std::int32_t value) noexcept
{
    const auto fn = ResolveSHELL32_CMountPoint_DoAutorun();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(wideBuffer, value);
    return {};
}
/// @brief Dynamic wrapper for `SHELL32_CMountPoint_DoAutorunPrompt` (ord=385 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_CMountPoint_DoAutorunPrompt = std::int32_t(CBNT_WINAPI*)(void* pData);
[[nodiscard]] inline std::expected<TFnSHELL32_CMountPoint_DoAutorunPrompt, LoadError> ResolveSHELL32_CMountPoint_DoAutorunPrompt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CMountPoint_DoAutorunPrompt>(s_cache, ModuleName, "SHELL32_CMountPoint_DoAutorunPrompt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CMountPoint_DoAutorunPrompt(void* pData) noexcept
{
    const auto fn = ResolveSHELL32_CMountPoint_DoAutorunPrompt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pData);
}
/// @brief Dynamic wrapper for `SHELL32_CMountPoint_IsAutoRunDriveAndEnabledByPolicy` (ord=386 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_CMountPoint_IsAutoRunDriveAndEnabledByPolicy = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* wideText);
[[nodiscard]] inline std::expected<TFnSHELL32_CMountPoint_IsAutoRunDriveAndEnabledByPolicy, LoadError> ResolveSHELL32_CMountPoint_IsAutoRunDriveAndEnabledByPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CMountPoint_IsAutoRunDriveAndEnabledByPolicy>(s_cache, ModuleName, "SHELL32_CMountPoint_IsAutoRunDriveAndEnabledByPolicy");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_CMountPoint_IsAutoRunDriveAndEnabledByPolicy(const wchar_t* wideText) noexcept
{
    const auto fn = ResolveSHELL32_CMountPoint_IsAutoRunDriveAndEnabledByPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideText);
}
/// @brief Dynamic wrapper for `SHELL32_CMountPoint_ProcessAutoRunFile` (ord=387 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_CMountPoint_ProcessAutoRunFile = std::uintptr_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnSHELL32_CMountPoint_ProcessAutoRunFile, LoadError> ResolveSHELL32_CMountPoint_ProcessAutoRunFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CMountPoint_ProcessAutoRunFile>(s_cache, ModuleName, "SHELL32_CMountPoint_ProcessAutoRunFile");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_CMountPoint_ProcessAutoRunFile(void* context) noexcept
{
    const auto fn = ResolveSHELL32_CMountPoint_ProcessAutoRunFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Dynamic wrapper for `SHELL32_CMountPoint_WantAutorunUI` (ord=388 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_CMountPoint_WantAutorunUI = void(CBNT_WINAPI*)(const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnSHELL32_CMountPoint_WantAutorunUI, LoadError> ResolveSHELL32_CMountPoint_WantAutorunUI() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CMountPoint_WantAutorunUI>(s_cache, ModuleName, "SHELL32_CMountPoint_WantAutorunUI");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHELL32_CMountPoint_WantAutorunUI(const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveSHELL32_CMountPoint_WantAutorunUI();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(inputWords);
    return {};
}
/// @brief Dynamic wrapper for `SHELL32_CMountPoint_WantAutorunUIGetReady` (ord=389 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_CMountPoint_WantAutorunUIGetReady = void*(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnSHELL32_CMountPoint_WantAutorunUIGetReady, LoadError> ResolveSHELL32_CMountPoint_WantAutorunUIGetReady() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CMountPoint_WantAutorunUIGetReady>(s_cache, ModuleName, "SHELL32_CMountPoint_WantAutorunUIGetReady");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHELL32_CMountPoint_WantAutorunUIGetReady(std::int32_t value) noexcept
{
    const auto fn = ResolveSHELL32_CMountPoint_WantAutorunUIGetReady();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Dynamic wrapper for `SHELL32_CNetFolderUI_CreateInstance` (ord=390 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_CNetFolderUI_CreateInstance = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_CNetFolderUI_CreateInstance, LoadError> ResolveSHELL32_CNetFolderUI_CreateInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CNetFolderUI_CreateInstance>(s_cache, ModuleName, "SHELL32_CNetFolderUI_CreateInstance");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CNetFolderUI_CreateInstance(void* context, void* context2, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_CNetFolderUI_CreateInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=391 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnSHELL32_CPL_CategoryIdArrayFromVariant = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, void* context);
[[nodiscard]] inline std::expected<TFnSHELL32_CPL_CategoryIdArrayFromVariant, LoadError> ResolveSHELL32_CPL_CategoryIdArrayFromVariant() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CPL_CategoryIdArrayFromVariant>(s_cache, ModuleName, "SHELL32_CPL_CategoryIdArrayFromVariant");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CPL_CategoryIdArrayFromVariant(const void* inputBuffer, void* context) noexcept
{
    const auto fn = ResolveSHELL32_CPL_CategoryIdArrayFromVariant();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, context);
}
/// @brief Dynamic wrapper for `SHELL32_CPL_IsLegacyCanonicalNameListedUnderKey` (ord=392 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_CPL_IsLegacyCanonicalNameListedUnderKey = std::int32_t(CBNT_WINAPI*)(const wchar_t* string2, const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnSHELL32_CPL_IsLegacyCanonicalNameListedUnderKey, LoadError> ResolveSHELL32_CPL_IsLegacyCanonicalNameListedUnderKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CPL_IsLegacyCanonicalNameListedUnderKey>(s_cache, ModuleName, "SHELL32_CPL_IsLegacyCanonicalNameListedUnderKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CPL_IsLegacyCanonicalNameListedUnderKey(const wchar_t* string2, const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveSHELL32_CPL_IsLegacyCanonicalNameListedUnderKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string2, inputWords);
}
/// @brief Dynamic wrapper for `SHELL32_CPL_ModifyWowDisplayName` (ord=393 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_CPL_ModifyWowDisplayName = std::int32_t(CBNT_WINAPI*)(char* buffer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSHELL32_CPL_ModifyWowDisplayName, LoadError> ResolveSHELL32_CPL_ModifyWowDisplayName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CPL_ModifyWowDisplayName>(s_cache, ModuleName, "SHELL32_CPL_ModifyWowDisplayName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CPL_ModifyWowDisplayName(char* buffer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSHELL32_CPL_ModifyWowDisplayName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, flags);
}
/// @brief Dynamic wrapper for `SHELL32_CRecentDocsContextMenu_CreateInstance` (ord=394 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_CRecentDocsContextMenu_CreateInstance = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_CRecentDocsContextMenu_CreateInstance, LoadError> ResolveSHELL32_CRecentDocsContextMenu_CreateInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CRecentDocsContextMenu_CreateInstance>(s_cache, ModuleName, "SHELL32_CRecentDocsContextMenu_CreateInstance");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CRecentDocsContextMenu_CreateInstance(std::uintptr_t contextValue, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_CRecentDocsContextMenu_CreateInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, inputBuffer, outPointer);
}
/// @brief Dynamic wrapper for `SHELL32_CTransferConfirmation_CreateInstance` (ord=395 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_CTransferConfirmation_CreateInstance = std::int32_t(CBNT_WINAPI*)(void* context, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_CTransferConfirmation_CreateInstance, LoadError> ResolveSHELL32_CTransferConfirmation_CreateInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CTransferConfirmation_CreateInstance>(s_cache, ModuleName, "SHELL32_CTransferConfirmation_CreateInstance");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CTransferConfirmation_CreateInstance(void* context, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_CTransferConfirmation_CreateInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputBuffer, outPointer);
}
/// @brief Dynamic wrapper for `SHELL32_CallFileCopyHooks` (ord=396 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnSHELL32_CallFileCopyHooks = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, std::uint16_t codeUnit, const wchar_t* pwszSrc, std::int32_t value, const wchar_t* wideText, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnSHELL32_CallFileCopyHooks, LoadError> ResolveSHELL32_CallFileCopyHooks() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CallFileCopyHooks>(s_cache, ModuleName, "SHELL32_CallFileCopyHooks");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSHELL32_CallFileCopyHooks(std::uintptr_t contextValue, std::uint32_t flags, std::uint16_t codeUnit, const wchar_t* pwszSrc, std::int32_t value, const wchar_t* wideText, std::int32_t value2) noexcept
{
    const auto fn = ResolveSHELL32_CallFileCopyHooks();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, codeUnit, pwszSrc, value, wideText, value2);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=397 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnSHELL32_CanDisplayWin8CopyDialog = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSHELL32_CanDisplayWin8CopyDialog, LoadError> ResolveSHELL32_CanDisplayWin8CopyDialog() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CanDisplayWin8CopyDialog>(s_cache, ModuleName, "SHELL32_CanDisplayWin8CopyDialog");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_CanDisplayWin8CopyDialog() noexcept
{
    const auto fn = ResolveSHELL32_CanDisplayWin8CopyDialog();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `SHELL32_CloseAutoplayPrompt` (ord=398 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_CloseAutoplayPrompt = void(CBNT_WINAPI*)(const wchar_t* string2);
[[nodiscard]] inline std::expected<TFnSHELL32_CloseAutoplayPrompt, LoadError> ResolveSHELL32_CloseAutoplayPrompt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CloseAutoplayPrompt>(s_cache, ModuleName, "SHELL32_CloseAutoplayPrompt");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHELL32_CloseAutoplayPrompt(const wchar_t* string2) noexcept
{
    const auto fn = ResolveSHELL32_CloseAutoplayPrompt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(string2);
    return {};
}
/// @brief Dynamic wrapper for `SHELL32_CommandLineFromMsiDescriptor` (ord=399 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_CommandLineFromMsiDescriptor = std::uint32_t(CBNT_WINAPI*)(wchar_t* descriptor, wchar_t* commandLine, std::uint32_t* commandLineLength);
[[nodiscard]] inline std::expected<TFnSHELL32_CommandLineFromMsiDescriptor, LoadError> ResolveSHELL32_CommandLineFromMsiDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CommandLineFromMsiDescriptor>(s_cache, ModuleName, "SHELL32_CommandLineFromMsiDescriptor");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSHELL32_CommandLineFromMsiDescriptor(wchar_t* descriptor, wchar_t* commandLine, std::uint32_t* commandLineLength) noexcept
{
    const auto fn = ResolveSHELL32_CommandLineFromMsiDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(descriptor, commandLine, commandLineLength);
}
/// @brief Dynamic wrapper for `SHELL32_CopySecondaryTiles` (ord=400 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_CopySecondaryTiles = std::uintptr_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnSHELL32_CopySecondaryTiles, LoadError> ResolveSHELL32_CopySecondaryTiles() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CopySecondaryTiles>(s_cache, ModuleName, "SHELL32_CopySecondaryTiles");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_CopySecondaryTiles(void* context) noexcept
{
    const auto fn = ResolveSHELL32_CopySecondaryTiles();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Dynamic wrapper for `SHELL32_CreateConfirmationInterrupt` (ord=401 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_CreateConfirmationInterrupt = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, const void* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_CreateConfirmationInterrupt, LoadError> ResolveSHELL32_CreateConfirmationInterrupt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CreateConfirmationInterrupt>(s_cache, ModuleName, "SHELL32_CreateConfirmationInterrupt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CreateConfirmationInterrupt(const void* inputBuffer, const void* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHELL32_CreateConfirmationInterrupt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, riid, ppv);
}
/// @brief Dynamic wrapper for `SHELL32_CreateConflictInterrupt` (ord=402 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSHELL32_CreateConflictInterrupt = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, void* context, void* context2, const void* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_CreateConflictInterrupt, LoadError> ResolveSHELL32_CreateConflictInterrupt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CreateConflictInterrupt>(s_cache, ModuleName, "SHELL32_CreateConflictInterrupt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CreateConflictInterrupt(const void* inputBuffer, void* context, void* context2, const void* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHELL32_CreateConflictInterrupt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, context, context2, riid, ppv);
}
/// @brief Dynamic wrapper for `SHELL32_CreateDefaultOperationDataProvider` (ord=403 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_CreateDefaultOperationDataProvider = std::int32_t(CBNT_WINAPI*)(void* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_CreateDefaultOperationDataProvider, LoadError> ResolveSHELL32_CreateDefaultOperationDataProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CreateDefaultOperationDataProvider>(s_cache, ModuleName, "SHELL32_CreateDefaultOperationDataProvider");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CreateDefaultOperationDataProvider(void* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHELL32_CreateDefaultOperationDataProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(riid, ppv);
}
/// @brief Dynamic wrapper for `SHELL32_CreateFileFolderContextMenu` (ord=404 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSHELL32_CreateFileFolderContextMenu = std::int32_t(CBNT_WINAPI*)(void* context, const void* inputBuffer, HWND window, const void* inputBuffer2, void** ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_CreateFileFolderContextMenu, LoadError> ResolveSHELL32_CreateFileFolderContextMenu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CreateFileFolderContextMenu>(s_cache, ModuleName, "SHELL32_CreateFileFolderContextMenu");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CreateFileFolderContextMenu(void* context, const void* inputBuffer, HWND window, const void* inputBuffer2, void** ppv) noexcept
{
    const auto fn = ResolveSHELL32_CreateFileFolderContextMenu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputBuffer, window, inputBuffer2, ppv);
}
/// @brief Dynamic wrapper for `SHELL32_CreateLinkInfoW` (ord=405 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_CreateLinkInfoW = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_CreateLinkInfoW, LoadError> ResolveSHELL32_CreateLinkInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CreateLinkInfoW>(s_cache, ModuleName, "SHELL32_CreateLinkInfoW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CreateLinkInfoW(const std::uint16_t* inputWords, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_CreateLinkInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, outPointer);
}
/// @brief Dynamic wrapper for `SHELL32_CreateQosRecorder` (ord=406 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_CreateQosRecorder = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_CreateQosRecorder, LoadError> ResolveSHELL32_CreateQosRecorder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CreateQosRecorder>(s_cache, ModuleName, "SHELL32_CreateQosRecorder");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CreateQosRecorder(void* context, void* context2, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_CreateQosRecorder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, outPointer);
}
/// @brief Dynamic wrapper for `SHELL32_CreateSharePointView` (ord=407 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_CreateSharePointView = std::int32_t(CBNT_WINAPI*)(wchar_t* wideBuffer, void* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_CreateSharePointView, LoadError> ResolveSHELL32_CreateSharePointView() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_CreateSharePointView>(s_cache, ModuleName, "SHELL32_CreateSharePointView");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_CreateSharePointView(wchar_t* wideBuffer, void* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHELL32_CreateSharePointView();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideBuffer, riid, ppv);
}
/// @brief Dynamic wrapper for `SHELL32_Create_IEnumUICommand` (ord=408 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHELL32_Create_IEnumUICommand = std::int32_t(CBNT_WINAPI*)(void* context, const void* inputBuffer, std::uint32_t flags, void** ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_Create_IEnumUICommand, LoadError> ResolveSHELL32_Create_IEnumUICommand() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_Create_IEnumUICommand>(s_cache, ModuleName, "SHELL32_Create_IEnumUICommand");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_Create_IEnumUICommand(void* context, const void* inputBuffer, std::uint32_t flags, void** ppv) noexcept
{
    const auto fn = ResolveSHELL32_Create_IEnumUICommand();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputBuffer, flags, ppv);
}
/// @brief Dynamic wrapper for `SHELL32_DestroyLinkInfo` (ord=409 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_DestroyLinkInfo = HLOCAL(CBNT_WINAPI*)(HLOCAL item);
[[nodiscard]] inline std::expected<TFnSHELL32_DestroyLinkInfo, LoadError> ResolveSHELL32_DestroyLinkInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_DestroyLinkInfo>(s_cache, ModuleName, "SHELL32_DestroyLinkInfo");
}
[[nodiscard]] inline std::expected<HLOCAL, LoadError> InvokeSHELL32_DestroyLinkInfo(HLOCAL item) noexcept
{
    const auto fn = ResolveSHELL32_DestroyLinkInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(item);
}
/// @brief Dynamic wrapper for `SHELL32_EncryptDirectory` (ord=410 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_EncryptDirectory = std::uintptr_t(CBNT_WINAPI*)(const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnSHELL32_EncryptDirectory, LoadError> ResolveSHELL32_EncryptDirectory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_EncryptDirectory>(s_cache, ModuleName, "SHELL32_EncryptDirectory");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_EncryptDirectory(const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveSHELL32_EncryptDirectory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords);
}
/// @brief Dynamic wrapper for `SHELL32_EncryptedFileKeyInfo` (ord=411 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_EncryptedFileKeyInfo = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnSHELL32_EncryptedFileKeyInfo, LoadError> ResolveSHELL32_EncryptedFileKeyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_EncryptedFileKeyInfo>(s_cache, ModuleName, "SHELL32_EncryptedFileKeyInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSHELL32_EncryptedFileKeyInfo(std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveSHELL32_EncryptedFileKeyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, contextValue2);
}
/// @brief Dynamic wrapper for `SHELL32_EnumCommonTasks` (ord=412 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_EnumCommonTasks = std::int32_t(CBNT_WINAPI*)(void* context, void** ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_EnumCommonTasks, LoadError> ResolveSHELL32_EnumCommonTasks() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_EnumCommonTasks>(s_cache, ModuleName, "SHELL32_EnumCommonTasks");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_EnumCommonTasks(void* context, void** ppv) noexcept
{
    const auto fn = ResolveSHELL32_EnumCommonTasks();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, ppv);
}
/// @brief Cross-DLL semantic thunk matching FreeEncryptedFileKeyInfo (exact x86_bytes=4). (ord=413 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B)
using TFnSHELL32_FreeEncryptedFileKeyInfo = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnSHELL32_FreeEncryptedFileKeyInfo, LoadError> ResolveSHELL32_FreeEncryptedFileKeyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_FreeEncryptedFileKeyInfo>(s_cache, ModuleName, "SHELL32_FreeEncryptedFileKeyInfo");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_FreeEncryptedFileKeyInfo(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveSHELL32_FreeEncryptedFileKeyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `SHELL32_GenerateAppID` (ord=414 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHELL32_GenerateAppID = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const std::uint16_t* inputWords3, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_GenerateAppID, LoadError> ResolveSHELL32_GenerateAppID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_GenerateAppID>(s_cache, ModuleName, "SHELL32_GenerateAppID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_GenerateAppID(const std::uint16_t* inputWords, const std::uint16_t* inputWords2, const std::uint16_t* inputWords3, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_GenerateAppID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, inputWords2, inputWords3, outPointer);
}
/// @brief Dynamic wrapper for `SHELL32_GetAppIDRoot` (ord=415 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHELL32_GetAppIDRoot = std::int32_t(CBNT_WINAPI*)(std::uint64_t* outQword, std::uintptr_t contextValue, std::uint64_t* outQword2, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnSHELL32_GetAppIDRoot, LoadError> ResolveSHELL32_GetAppIDRoot() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_GetAppIDRoot>(s_cache, ModuleName, "SHELL32_GetAppIDRoot");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_GetAppIDRoot(std::uint64_t* outQword, std::uintptr_t contextValue, std::uint64_t* outQword2, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveSHELL32_GetAppIDRoot();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outQword, contextValue, outQword2, contextValue2);
}
/// @brief Dynamic wrapper for `SHELL32_GetCommandProviderForFolderType` (ord=416 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_GetCommandProviderForFolderType = std::int32_t(CBNT_WINAPI*)(void* objectContext, void** ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_GetCommandProviderForFolderType, LoadError> ResolveSHELL32_GetCommandProviderForFolderType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_GetCommandProviderForFolderType>(s_cache, ModuleName, "SHELL32_GetCommandProviderForFolderType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_GetCommandProviderForFolderType(void* objectContext, void** ppv) noexcept
{
    const auto fn = ResolveSHELL32_GetCommandProviderForFolderType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, ppv);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=417 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnSHELL32_GetDPIAdjustedLogicalSize = std::uintptr_t(CBNT_WINAPI*)(HWND window, std::int32_t value, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSHELL32_GetDPIAdjustedLogicalSize, LoadError> ResolveSHELL32_GetDPIAdjustedLogicalSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_GetDPIAdjustedLogicalSize>(s_cache, ModuleName, "SHELL32_GetDPIAdjustedLogicalSize");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_GetDPIAdjustedLogicalSize(HWND window, std::int32_t value, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSHELL32_GetDPIAdjustedLogicalSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, value, flags);
}
/// @brief Dynamic wrapper for `SHELL32_GetDiskCleanupPath` (ord=418 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_GetDiskCleanupPath = std::int32_t(CBNT_WINAPI*)(std::uint16_t* outputWords, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSHELL32_GetDiskCleanupPath, LoadError> ResolveSHELL32_GetDiskCleanupPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_GetDiskCleanupPath>(s_cache, ModuleName, "SHELL32_GetDiskCleanupPath");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_GetDiskCleanupPath(std::uint16_t* outputWords, std::int32_t value) noexcept
{
    const auto fn = ResolveSHELL32_GetDiskCleanupPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputWords, value);
}
/// @brief Dynamic wrapper for `SHELL32_GetFileNameFromBrowse` (ord=419 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnSHELL32_GetFileNameFromBrowse = std::int32_t(CBNT_WINAPI*)(HWND hwnd, wchar_t* pszFilePath, std::uint32_t cchFilePath, const wchar_t* pszWorkingDir, const wchar_t* pszDefExt, const wchar_t* pszFilters, const wchar_t* pszTitle);
[[nodiscard]] inline std::expected<TFnSHELL32_GetFileNameFromBrowse, LoadError> ResolveSHELL32_GetFileNameFromBrowse() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_GetFileNameFromBrowse>(s_cache, ModuleName, "SHELL32_GetFileNameFromBrowse");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_GetFileNameFromBrowse(HWND hwnd, wchar_t* pszFilePath, std::uint32_t cchFilePath, const wchar_t* pszWorkingDir, const wchar_t* pszDefExt, const wchar_t* pszFilters, const wchar_t* pszTitle) noexcept
{
    const auto fn = ResolveSHELL32_GetFileNameFromBrowse();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszFilePath, cchFilePath, pszWorkingDir, pszDefExt, pszFilters, pszTitle);
}
/// @brief Dynamic wrapper for `SHELL32_GetIconOverlayManager` (ord=420 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_GetIconOverlayManager = std::int32_t(CBNT_WINAPI*)(std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnSHELL32_GetIconOverlayManager, LoadError> ResolveSHELL32_GetIconOverlayManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_GetIconOverlayManager>(s_cache, ModuleName, "SHELL32_GetIconOverlayManager");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_GetIconOverlayManager(std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveSHELL32_GetIconOverlayManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outQword);
}
/// @brief Dynamic wrapper for `SHELL32_GetLinkInfoData` (ord=421 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_GetLinkInfoData = std::uintptr_t(CBNT_WINAPI*)(void* objectContext, std::int32_t value, char** outBuffer);
[[nodiscard]] inline std::expected<TFnSHELL32_GetLinkInfoData, LoadError> ResolveSHELL32_GetLinkInfoData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_GetLinkInfoData>(s_cache, ModuleName, "SHELL32_GetLinkInfoData");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_GetLinkInfoData(void* objectContext, std::int32_t value, char** outBuffer) noexcept
{
    const auto fn = ResolveSHELL32_GetLinkInfoData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, value, outBuffer);
}
/// @brief Shell media rating bucket helper (8B stdcall). (ord=422 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnSHELL32_GetRatingBucket = std::int32_t(CBNT_WINAPI*)(std::uint32_t rating, std::uint32_t* outBucket);
[[nodiscard]] inline std::expected<TFnSHELL32_GetRatingBucket, LoadError> ResolveSHELL32_GetRatingBucket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_GetRatingBucket>(s_cache, ModuleName, "SHELL32_GetRatingBucket");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_GetRatingBucket(std::uint32_t rating, std::uint32_t* outBucket) noexcept
{
    const auto fn = ResolveSHELL32_GetRatingBucket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rating, outBucket);
}
/// @brief Shell SQM filename helper (12B stdcall). (ord=423 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnSHELL32_GetSqmableFileName = std::int32_t(CBNT_WINAPI*)(const wchar_t* fileName, wchar_t* outBuffer, std::uint32_t bufferChars);
[[nodiscard]] inline std::expected<TFnSHELL32_GetSqmableFileName, LoadError> ResolveSHELL32_GetSqmableFileName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_GetSqmableFileName>(s_cache, ModuleName, "SHELL32_GetSqmableFileName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_GetSqmableFileName(const wchar_t* fileName, wchar_t* outBuffer, std::uint32_t bufferChars) noexcept
{
    const auto fn = ResolveSHELL32_GetSqmableFileName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, outBuffer, bufferChars);
}
/// @brief Dynamic wrapper for `SHELL32_GetThumbnailAdornerFromFactory` (ord=424 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_GetThumbnailAdornerFromFactory = std::int32_t(CBNT_WINAPI*)(void* objectContext, std::int32_t value, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_GetThumbnailAdornerFromFactory, LoadError> ResolveSHELL32_GetThumbnailAdornerFromFactory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_GetThumbnailAdornerFromFactory>(s_cache, ModuleName, "SHELL32_GetThumbnailAdornerFromFactory");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_GetThumbnailAdornerFromFactory(void* objectContext, std::int32_t value, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_GetThumbnailAdornerFromFactory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, value, outPointer);
}
/// @brief Dynamic wrapper for `SHELL32_GetThumbnailAdornerFromFactory2` (ord=425 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHELL32_GetThumbnailAdornerFromFactory2 = std::int32_t(CBNT_WINAPI*)(void* psfParent, const void* pidl, std::int32_t value, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_GetThumbnailAdornerFromFactory2, LoadError> ResolveSHELL32_GetThumbnailAdornerFromFactory2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_GetThumbnailAdornerFromFactory2>(s_cache, ModuleName, "SHELL32_GetThumbnailAdornerFromFactory2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_GetThumbnailAdornerFromFactory2(void* psfParent, const void* pidl, std::int32_t value, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_GetThumbnailAdornerFromFactory2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psfParent, pidl, value, outPointer);
}
/// @brief Dynamic wrapper for `SHELL32_HandleUnrecognizedFileSystem` (ord=426 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHELL32_HandleUnrecognizedFileSystem = std::int32_t(CBNT_WINAPI*)(HWND hwnd, void* context, char ch, void* context2);
[[nodiscard]] inline std::expected<TFnSHELL32_HandleUnrecognizedFileSystem, LoadError> ResolveSHELL32_HandleUnrecognizedFileSystem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_HandleUnrecognizedFileSystem>(s_cache, ModuleName, "SHELL32_HandleUnrecognizedFileSystem");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_HandleUnrecognizedFileSystem(HWND hwnd, void* context, char ch, void* context2) noexcept
{
    const auto fn = ResolveSHELL32_HandleUnrecognizedFileSystem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, context, ch, context2);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=427 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnSHELL32_IconCacheCreate = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSHELL32_IconCacheCreate, LoadError> ResolveSHELL32_IconCacheCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_IconCacheCreate>(s_cache, ModuleName, "SHELL32_IconCacheCreate");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_IconCacheCreate() noexcept
{
    const auto fn = ResolveSHELL32_IconCacheCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=428 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnSHELL32_IconCacheDestroy = std::uintptr_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnSHELL32_IconCacheDestroy, LoadError> ResolveSHELL32_IconCacheDestroy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_IconCacheDestroy>(s_cache, ModuleName, "SHELL32_IconCacheDestroy");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_IconCacheDestroy(void* context) noexcept
{
    const auto fn = ResolveSHELL32_IconCacheDestroy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Dynamic wrapper for `SHELL32_IconCacheHandleAssociationChanged` (ord=429 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnSHELL32_IconCacheHandleAssociationChanged = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSHELL32_IconCacheHandleAssociationChanged, LoadError> ResolveSHELL32_IconCacheHandleAssociationChanged() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_IconCacheHandleAssociationChanged>(s_cache, ModuleName, "SHELL32_IconCacheHandleAssociationChanged");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHELL32_IconCacheHandleAssociationChanged() noexcept
{
    const auto fn = ResolveSHELL32_IconCacheHandleAssociationChanged();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `SHELL32_IconCacheRestore` (ord=430 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_IconCacheRestore = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSHELL32_IconCacheRestore, LoadError> ResolveSHELL32_IconCacheRestore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_IconCacheRestore>(s_cache, ModuleName, "SHELL32_IconCacheRestore");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_IconCacheRestore(std::uint32_t flags) noexcept
{
    const auto fn = ResolveSHELL32_IconCacheRestore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Dynamic wrapper for `SHELL32_IconCache_AboutToExtractIcons` (ord=431 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnSHELL32_IconCache_AboutToExtractIcons = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSHELL32_IconCache_AboutToExtractIcons, LoadError> ResolveSHELL32_IconCache_AboutToExtractIcons() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_IconCache_AboutToExtractIcons>(s_cache, ModuleName, "SHELL32_IconCache_AboutToExtractIcons");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHELL32_IconCache_AboutToExtractIcons() noexcept
{
    const auto fn = ResolveSHELL32_IconCache_AboutToExtractIcons();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `SHELL32_IconCache_DoneExtractingIcons` (ord=432 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnSHELL32_IconCache_DoneExtractingIcons = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSHELL32_IconCache_DoneExtractingIcons, LoadError> ResolveSHELL32_IconCache_DoneExtractingIcons() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_IconCache_DoneExtractingIcons>(s_cache, ModuleName, "SHELL32_IconCache_DoneExtractingIcons");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHELL32_IconCache_DoneExtractingIcons() noexcept
{
    const auto fn = ResolveSHELL32_IconCache_DoneExtractingIcons();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `SHELL32_IconCache_ExpandEnvAndSearchPath` (ord=433 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_IconCache_ExpandEnvAndSearchPath = std::uint32_t(CBNT_WINAPI*)(const wchar_t* str, wchar_t* buffer, std::uint32_t nBufferLength);
[[nodiscard]] inline std::expected<TFnSHELL32_IconCache_ExpandEnvAndSearchPath, LoadError> ResolveSHELL32_IconCache_ExpandEnvAndSearchPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_IconCache_ExpandEnvAndSearchPath>(s_cache, ModuleName, "SHELL32_IconCache_ExpandEnvAndSearchPath");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSHELL32_IconCache_ExpandEnvAndSearchPath(const wchar_t* str, wchar_t* buffer, std::uint32_t nBufferLength) noexcept
{
    const auto fn = ResolveSHELL32_IconCache_ExpandEnvAndSearchPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, buffer, nBufferLength);
}
/// @brief Dynamic wrapper for `SHELL32_IconCache_RememberRecentlyExtractedIconsW` (ord=434 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSHELL32_IconCache_RememberRecentlyExtractedIconsW = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, std::int32_t value, void** outPointer, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnSHELL32_IconCache_RememberRecentlyExtractedIconsW, LoadError> ResolveSHELL32_IconCache_RememberRecentlyExtractedIconsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_IconCache_RememberRecentlyExtractedIconsW>(s_cache, ModuleName, "SHELL32_IconCache_RememberRecentlyExtractedIconsW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_IconCache_RememberRecentlyExtractedIconsW(std::uintptr_t contextValue, std::uint32_t flags, std::int32_t value, void** outPointer, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveSHELL32_IconCache_RememberRecentlyExtractedIconsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, value, outPointer, flags2);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=435 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnSHELL32_IconOverlayManagerInit = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSHELL32_IconOverlayManagerInit, LoadError> ResolveSHELL32_IconOverlayManagerInit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_IconOverlayManagerInit>(s_cache, ModuleName, "SHELL32_IconOverlayManagerInit");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_IconOverlayManagerInit() noexcept
{
    const auto fn = ResolveSHELL32_IconOverlayManagerInit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=436 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnSHELL32_IsGetKeyboardLayoutPresent = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSHELL32_IsGetKeyboardLayoutPresent, LoadError> ResolveSHELL32_IsGetKeyboardLayoutPresent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_IsGetKeyboardLayoutPresent>(s_cache, ModuleName, "SHELL32_IsGetKeyboardLayoutPresent");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_IsGetKeyboardLayoutPresent() noexcept
{
    const auto fn = ResolveSHELL32_IsGetKeyboardLayoutPresent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=437 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnSHELL32_IsSystemUpgradeInProgress = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSHELL32_IsSystemUpgradeInProgress, LoadError> ResolveSHELL32_IsSystemUpgradeInProgress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_IsSystemUpgradeInProgress>(s_cache, ModuleName, "SHELL32_IsSystemUpgradeInProgress");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_IsSystemUpgradeInProgress() noexcept
{
    const auto fn = ResolveSHELL32_IsSystemUpgradeInProgress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=438 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnSHELL32_IsValidLinkInfo = std::int32_t(CBNT_WINAPI*)(HLOCAL item);
[[nodiscard]] inline std::expected<TFnSHELL32_IsValidLinkInfo, LoadError> ResolveSHELL32_IsValidLinkInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_IsValidLinkInfo>(s_cache, ModuleName, "SHELL32_IsValidLinkInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_IsValidLinkInfo(HLOCAL item) noexcept
{
    const auto fn = ResolveSHELL32_IsValidLinkInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(item);
}
/// @brief Dynamic wrapper for `SHELL32_LegacyEnumSpecialTasksByType` (ord=439 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_LegacyEnumSpecialTasksByType = std::int32_t(CBNT_WINAPI*)(std::int32_t value, void** ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_LegacyEnumSpecialTasksByType, LoadError> ResolveSHELL32_LegacyEnumSpecialTasksByType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_LegacyEnumSpecialTasksByType>(s_cache, ModuleName, "SHELL32_LegacyEnumSpecialTasksByType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_LegacyEnumSpecialTasksByType(std::int32_t value, void** ppv) noexcept
{
    const auto fn = ResolveSHELL32_LegacyEnumSpecialTasksByType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, ppv);
}
/// @brief Dynamic wrapper for `SHELL32_LegacyEnumTasks` (ord=440 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_LegacyEnumTasks = std::int32_t(CBNT_WINAPI*)(void** outPointer, std::uint32_t flags, void** ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_LegacyEnumTasks, LoadError> ResolveSHELL32_LegacyEnumTasks() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_LegacyEnumTasks>(s_cache, ModuleName, "SHELL32_LegacyEnumTasks");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_LegacyEnumTasks(void** outPointer, std::uint32_t flags, void** ppv) noexcept
{
    const auto fn = ResolveSHELL32_LegacyEnumTasks();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer, flags, ppv);
}
/// @brief Dynamic wrapper for `SHELL32_LookupBackIconIndex` (ord=441 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_LookupBackIconIndex = HANDLE(CBNT_WINAPI*)(const std::uint16_t* inputWords, std::uint32_t flags, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnSHELL32_LookupBackIconIndex, LoadError> ResolveSHELL32_LookupBackIconIndex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_LookupBackIconIndex>(s_cache, ModuleName, "SHELL32_LookupBackIconIndex");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeSHELL32_LookupBackIconIndex(const std::uint16_t* inputWords, std::uint32_t flags, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveSHELL32_LookupBackIconIndex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, flags, flags2);
}
/// @brief Dynamic wrapper for `SHELL32_LookupFrontIconIndex` (ord=442 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_LookupFrontIconIndex = std::uintptr_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, std::uint32_t flags, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnSHELL32_LookupFrontIconIndex, LoadError> ResolveSHELL32_LookupFrontIconIndex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_LookupFrontIconIndex>(s_cache, ModuleName, "SHELL32_LookupFrontIconIndex");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_LookupFrontIconIndex(const std::uint16_t* inputWords, std::uint32_t flags, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveSHELL32_LookupFrontIconIndex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, flags, flags2);
}
/// @brief Shell media rating normalizer (8B stdcall). (ord=443 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnSHELL32_NormalizeRating = std::int32_t(CBNT_WINAPI*)(std::uint32_t rating, std::uint32_t* outNormalized);
[[nodiscard]] inline std::expected<TFnSHELL32_NormalizeRating, LoadError> ResolveSHELL32_NormalizeRating() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_NormalizeRating>(s_cache, ModuleName, "SHELL32_NormalizeRating");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_NormalizeRating(std::uint32_t rating, std::uint32_t* outNormalized) noexcept
{
    const auto fn = ResolveSHELL32_NormalizeRating();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rating, outNormalized);
}
/// @brief Dynamic wrapper for `SHELL32_NotifyLinkTrackingServiceOfMove` (ord=444 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHELL32_NotifyLinkTrackingServiceOfMove = std::int32_t(CBNT_WINAPI*)(HANDLE hSourceHandle, const wchar_t* dosFileName, HANDLE handle, const wchar_t* wideText);
[[nodiscard]] inline std::expected<TFnSHELL32_NotifyLinkTrackingServiceOfMove, LoadError> ResolveSHELL32_NotifyLinkTrackingServiceOfMove() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_NotifyLinkTrackingServiceOfMove>(s_cache, ModuleName, "SHELL32_NotifyLinkTrackingServiceOfMove");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_NotifyLinkTrackingServiceOfMove(HANDLE hSourceHandle, const wchar_t* dosFileName, HANDLE handle, const wchar_t* wideText) noexcept
{
    const auto fn = ResolveSHELL32_NotifyLinkTrackingServiceOfMove();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSourceHandle, dosFileName, handle, wideText);
}
/// @brief Dynamic wrapper for `SHELL32_PifMgr_CloseProperties` (ord=445 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_PifMgr_CloseProperties = HANDLE(CBNT_WINAPI*)(HANDLE hProps, std::uint32_t flOpt);
[[nodiscard]] inline std::expected<TFnSHELL32_PifMgr_CloseProperties, LoadError> ResolveSHELL32_PifMgr_CloseProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_PifMgr_CloseProperties>(s_cache, ModuleName, "SHELL32_PifMgr_CloseProperties");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeSHELL32_PifMgr_CloseProperties(HANDLE hProps, std::uint32_t flOpt) noexcept
{
    const auto fn = ResolveSHELL32_PifMgr_CloseProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hProps, flOpt);
}
/// @brief Exact x86 ABI verified via shell32.lib:_SHELL32_PifMgr_GetProperties@20. ICF-folded constant-return/no-op stub verified by SysWOW64 ret 20 & Build 26340 body. (ord=446 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnSHELL32_PifMgr_GetProperties = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5);
[[nodiscard]] inline std::expected<TFnSHELL32_PifMgr_GetProperties, LoadError> ResolveSHELL32_PifMgr_GetProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_PifMgr_GetProperties>(s_cache, ModuleName, "SHELL32_PifMgr_GetProperties");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_PifMgr_GetProperties(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5) noexcept
{
    const auto fn = ResolveSHELL32_PifMgr_GetProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5);
}
/// @brief Exact x86 ABI verified via shell32.lib:_SHELL32_PifMgr_OpenProperties@16. ICF-folded constant-return/no-op stub verified by SysWOW64 ret 16 & Build 26340 body. (ord=447 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnSHELL32_PifMgr_OpenProperties = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnSHELL32_PifMgr_OpenProperties, LoadError> ResolveSHELL32_PifMgr_OpenProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_PifMgr_OpenProperties>(s_cache, ModuleName, "SHELL32_PifMgr_OpenProperties");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_PifMgr_OpenProperties(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveSHELL32_PifMgr_OpenProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Exact x86 ABI verified via shell32.lib:_SHELL32_PifMgr_SetProperties@20. ICF-folded constant-return/no-op stub verified by SysWOW64 ret 20 & Build 26340 body. (ord=448 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnSHELL32_PifMgr_SetProperties = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5);
[[nodiscard]] inline std::expected<TFnSHELL32_PifMgr_SetProperties, LoadError> ResolveSHELL32_PifMgr_SetProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_PifMgr_SetProperties>(s_cache, ModuleName, "SHELL32_PifMgr_SetProperties");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_PifMgr_SetProperties(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5) noexcept
{
    const auto fn = ResolveSHELL32_PifMgr_SetProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5);
}
/// @brief Dynamic wrapper for `SHELL32_Printers_CreateBindInfo` (ord=449 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSHELL32_Printers_CreateBindInfo = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszName, std::int32_t value, std::int32_t value2, void* context, void** ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_Printers_CreateBindInfo, LoadError> ResolveSHELL32_Printers_CreateBindInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_Printers_CreateBindInfo>(s_cache, ModuleName, "SHELL32_Printers_CreateBindInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_Printers_CreateBindInfo(const wchar_t* pszName, std::int32_t value, std::int32_t value2, void* context, void** ppv) noexcept
{
    const auto fn = ResolveSHELL32_Printers_CreateBindInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszName, value, value2, context, ppv);
}
/// @brief Dynamic wrapper for `SHELL32_Printjob_GetPidl` (ord=450 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_Printjob_GetPidl = void*(CBNT_WINAPI*)(const wchar_t* wideText, void* context);
[[nodiscard]] inline std::expected<TFnSHELL32_Printjob_GetPidl, LoadError> ResolveSHELL32_Printjob_GetPidl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_Printjob_GetPidl>(s_cache, ModuleName, "SHELL32_Printjob_GetPidl");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHELL32_Printjob_GetPidl(const wchar_t* wideText, void* context) noexcept
{
    const auto fn = ResolveSHELL32_Printjob_GetPidl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideText, context);
}
/// @brief Dynamic wrapper for `SHELL32_PurgeSystemIcon` (ord=451 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_PurgeSystemIcon = void(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSHELL32_PurgeSystemIcon, LoadError> ResolveSHELL32_PurgeSystemIcon() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_PurgeSystemIcon>(s_cache, ModuleName, "SHELL32_PurgeSystemIcon");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHELL32_PurgeSystemIcon(std::uint32_t flags) noexcept
{
    const auto fn = ResolveSHELL32_PurgeSystemIcon();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags);
    return {};
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=452 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnSHELL32_RefreshOverlayImages = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSHELL32_RefreshOverlayImages, LoadError> ResolveSHELL32_RefreshOverlayImages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_RefreshOverlayImages>(s_cache, ModuleName, "SHELL32_RefreshOverlayImages");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_RefreshOverlayImages() noexcept
{
    const auto fn = ResolveSHELL32_RefreshOverlayImages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact x86 ABI verified via shell32.lib:_SHELL32_RegenerateUserEnvironment@8. Cross-DLL semantic thunk matching RegenerateUserEnvironment (exact x86_bytes=8). (ord=453 | minBuild=26340 | abi=cross_dll_oracle_verified)
using TFnSHELL32_RegenerateUserEnvironment = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSHELL32_RegenerateUserEnvironment, LoadError> ResolveSHELL32_RegenerateUserEnvironment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_RegenerateUserEnvironment>(s_cache, ModuleName, "SHELL32_RegenerateUserEnvironment");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_RegenerateUserEnvironment(void* context, std::int32_t value) noexcept
{
    const auto fn = ResolveSHELL32_RegenerateUserEnvironment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value);
}
/// @brief Dynamic wrapper for `SHELL32_ResolveLinkInfoW` (ord=454 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnSHELL32_ResolveLinkInfoW = std::int32_t(CBNT_WINAPI*)(void* context, const std::uint16_t* inputWords, std::uintptr_t contextValue, HWND window, std::uint32_t* outValue, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_ResolveLinkInfoW, LoadError> ResolveSHELL32_ResolveLinkInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_ResolveLinkInfoW>(s_cache, ModuleName, "SHELL32_ResolveLinkInfoW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_ResolveLinkInfoW(void* context, const std::uint16_t* inputWords, std::uintptr_t contextValue, HWND window, std::uint32_t* outValue, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_ResolveLinkInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputWords, contextValue, window, outValue, outPointer);
}
/// @brief Dynamic wrapper for `SHELL32_SHAddSparseIcon` (ord=455 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_SHAddSparseIcon = std::uintptr_t(CBNT_WINAPI*)(const void* inputBuffer, std::int32_t value, std::int16_t shortValue);
[[nodiscard]] inline std::expected<TFnSHELL32_SHAddSparseIcon, LoadError> ResolveSHELL32_SHAddSparseIcon() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHAddSparseIcon>(s_cache, ModuleName, "SHELL32_SHAddSparseIcon");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_SHAddSparseIcon(const void* inputBuffer, std::int32_t value, std::int16_t shortValue) noexcept
{
    const auto fn = ResolveSHELL32_SHAddSparseIcon();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, value, shortValue);
}
/// @brief Dynamic wrapper for `SHELL32_SHCreateByValueOperationInterrupt` (ord=456 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_SHCreateByValueOperationInterrupt = std::int32_t(CBNT_WINAPI*)(void* callback1, std::uintptr_t contextValue, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnSHELL32_SHCreateByValueOperationInterrupt, LoadError> ResolveSHELL32_SHCreateByValueOperationInterrupt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHCreateByValueOperationInterrupt>(s_cache, ModuleName, "SHELL32_SHCreateByValueOperationInterrupt");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SHCreateByValueOperationInterrupt(void* callback1, std::uintptr_t contextValue, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveSHELL32_SHCreateByValueOperationInterrupt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(callback1, contextValue, outQword);
}
/// @brief Dynamic wrapper for `SHELL32_SHCreateDefaultContextMenu` (ord=457 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_SHCreateDefaultContextMenu = std::int32_t(CBNT_WINAPI*)(const void* pdcm, const void* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_SHCreateDefaultContextMenu, LoadError> ResolveSHELL32_SHCreateDefaultContextMenu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHCreateDefaultContextMenu>(s_cache, ModuleName, "SHELL32_SHCreateDefaultContextMenu");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SHCreateDefaultContextMenu(const void* pdcm, const void* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHELL32_SHCreateDefaultContextMenu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdcm, riid, ppv);
}
/// @brief Dynamic wrapper for `SHELL32_SHCreateLocalServer` (ord=458 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHELL32_SHCreateLocalServer = std::int32_t(CBNT_WINAPI*)(void* rclsid, std::int32_t value, const void* riid, void* ppv);
[[nodiscard]] inline std::expected<TFnSHELL32_SHCreateLocalServer, LoadError> ResolveSHELL32_SHCreateLocalServer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHCreateLocalServer>(s_cache, ModuleName, "SHELL32_SHCreateLocalServer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SHCreateLocalServer(void* rclsid, std::int32_t value, const void* riid, void* ppv) noexcept
{
    const auto fn = ResolveSHELL32_SHCreateLocalServer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, value, riid, ppv);
}
/// @brief Dynamic wrapper for `SHELL32_SHCreateShellFolderView` (ord=459 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_SHCreateShellFolderView = std::int32_t(CBNT_WINAPI*)(const void* pcsfv, void** ppsv);
[[nodiscard]] inline std::expected<TFnSHELL32_SHCreateShellFolderView, LoadError> ResolveSHELL32_SHCreateShellFolderView() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHCreateShellFolderView>(s_cache, ModuleName, "SHELL32_SHCreateShellFolderView");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SHCreateShellFolderView(const void* pcsfv, void** ppsv) noexcept
{
    const auto fn = ResolveSHELL32_SHCreateShellFolderView();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pcsfv, ppsv);
}
/// @brief Dynamic wrapper for `SHELL32_SHDuplicateEncryptionInfoFile` (ord=460 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSHELL32_SHDuplicateEncryptionInfoFile = std::uint32_t(CBNT_WINAPI*)(const wchar_t* srcFileName, const wchar_t* dstFileName, std::uint32_t dwCreationDistribution, std::uint32_t dwAttributes, void* securityAttributes);
[[nodiscard]] inline std::expected<TFnSHELL32_SHDuplicateEncryptionInfoFile, LoadError> ResolveSHELL32_SHDuplicateEncryptionInfoFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHDuplicateEncryptionInfoFile>(s_cache, ModuleName, "SHELL32_SHDuplicateEncryptionInfoFile");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSHELL32_SHDuplicateEncryptionInfoFile(const wchar_t* srcFileName, const wchar_t* dstFileName, std::uint32_t dwCreationDistribution, std::uint32_t dwAttributes, void* securityAttributes) noexcept
{
    const auto fn = ResolveSHELL32_SHDuplicateEncryptionInfoFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(srcFileName, dstFileName, dwCreationDistribution, dwAttributes, securityAttributes);
}
/// @brief Dynamic wrapper for `SHELL32_SHEncryptFile` (ord=461 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHELL32_SHEncryptFile = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath, std::int32_t value, std::int32_t value2, HWND window);
[[nodiscard]] inline std::expected<TFnSHELL32_SHEncryptFile, LoadError> ResolveSHELL32_SHEncryptFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHEncryptFile>(s_cache, ModuleName, "SHELL32_SHEncryptFile");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SHEncryptFile(const wchar_t* pszPath, std::int32_t value, std::int32_t value2, HWND window) noexcept
{
    const auto fn = ResolveSHELL32_SHEncryptFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, value, value2, window);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=462 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnSHELL32_SHFormatDriveAsync = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int32_t value, std::int32_t value2, std::int32_t value3);
[[nodiscard]] inline std::expected<TFnSHELL32_SHFormatDriveAsync, LoadError> ResolveSHELL32_SHFormatDriveAsync() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHFormatDriveAsync>(s_cache, ModuleName, "SHELL32_SHFormatDriveAsync");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SHFormatDriveAsync(std::uintptr_t contextValue, std::int32_t value, std::int32_t value2, std::int32_t value3) noexcept
{
    const auto fn = ResolveSHELL32_SHFormatDriveAsync();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, value, value2, value3);
}
/// @brief Dynamic wrapper for `SHELL32_SHGetThreadUndoManager` (ord=463 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_SHGetThreadUndoManager = std::int32_t(CBNT_WINAPI*)(void** ppv, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSHELL32_SHGetThreadUndoManager, LoadError> ResolveSHELL32_SHGetThreadUndoManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHGetThreadUndoManager>(s_cache, ModuleName, "SHELL32_SHGetThreadUndoManager");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SHGetThreadUndoManager(void** ppv, std::int32_t value) noexcept
{
    const auto fn = ResolveSHELL32_SHGetThreadUndoManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppv, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=464 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnSHELL32_SHGetUserNameW = std::int32_t(CBNT_WINAPI*)(std::uint16_t* outputWords, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnSHELL32_SHGetUserNameW, LoadError> ResolveSHELL32_SHGetUserNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHGetUserNameW>(s_cache, ModuleName, "SHELL32_SHGetUserNameW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SHGetUserNameW(std::uint16_t* outputWords, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveSHELL32_SHGetUserNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputWords, outValue);
}
/// @brief Dynamic wrapper for `SHELL32_SHIsVirtualDevice` (ord=465 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_SHIsVirtualDevice = std::int32_t(CBNT_WINAPI*)(HANDLE handleWithAccessAndShareMode);
[[nodiscard]] inline std::expected<TFnSHELL32_SHIsVirtualDevice, LoadError> ResolveSHELL32_SHIsVirtualDevice() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHIsVirtualDevice>(s_cache, ModuleName, "SHELL32_SHIsVirtualDevice");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SHIsVirtualDevice(HANDLE handleWithAccessAndShareMode) noexcept
{
    const auto fn = ResolveSHELL32_SHIsVirtualDevice();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handleWithAccessAndShareMode);
}
/// @brief Dynamic wrapper for `SHELL32_SHLaunchPropSheet` (ord=466 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_SHLaunchPropSheet = std::int32_t(CBNT_WINAPI*)(void* pdtobj, const std::uint16_t* inputWords, void* context);
[[nodiscard]] inline std::expected<TFnSHELL32_SHLaunchPropSheet, LoadError> ResolveSHELL32_SHLaunchPropSheet() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHLaunchPropSheet>(s_cache, ModuleName, "SHELL32_SHLaunchPropSheet");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SHLaunchPropSheet(void* pdtobj, const std::uint16_t* inputWords, void* context) noexcept
{
    const auto fn = ResolveSHELL32_SHLaunchPropSheet();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdtobj, inputWords, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=467 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnSHELL32_SHLogILFromFSIL = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnSHELL32_SHLogILFromFSIL, LoadError> ResolveSHELL32_SHLogILFromFSIL() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHLogILFromFSIL>(s_cache, ModuleName, "SHELL32_SHLogILFromFSIL");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_SHLogILFromFSIL(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveSHELL32_SHLogILFromFSIL();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `SHELL32_SHOpenWithDialog` (ord=468 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_SHOpenWithDialog = std::int32_t(CBNT_WINAPI*)(HWND hwndParent, const void* poainfo);
[[nodiscard]] inline std::expected<TFnSHELL32_SHOpenWithDialog, LoadError> ResolveSHELL32_SHOpenWithDialog() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHOpenWithDialog>(s_cache, ModuleName, "SHELL32_SHOpenWithDialog");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SHOpenWithDialog(HWND hwndParent, const void* poainfo) noexcept
{
    const auto fn = ResolveSHELL32_SHOpenWithDialog();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwndParent, poainfo);
}
/// @brief Dynamic wrapper for `SHELL32_SHStartNetConnectionDialogW` (ord=469 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_SHStartNetConnectionDialogW = std::int32_t(CBNT_WINAPI*)(HWND hwnd, const wchar_t* pszRemoteName, std::uint32_t dwType);
[[nodiscard]] inline std::expected<TFnSHELL32_SHStartNetConnectionDialogW, LoadError> ResolveSHELL32_SHStartNetConnectionDialogW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHStartNetConnectionDialogW>(s_cache, ModuleName, "SHELL32_SHStartNetConnectionDialogW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SHStartNetConnectionDialogW(HWND hwnd, const wchar_t* pszRemoteName, std::uint32_t dwType) noexcept
{
    const auto fn = ResolveSHELL32_SHStartNetConnectionDialogW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszRemoteName, dwType);
}
/// @brief Dynamic wrapper for `SHELL32_SHUICommandFromGUID` (ord=470 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_SHUICommandFromGUID = std::int32_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnSHELL32_SHUICommandFromGUID, LoadError> ResolveSHELL32_SHUICommandFromGUID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SHUICommandFromGUID>(s_cache, ModuleName, "SHELL32_SHUICommandFromGUID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SHUICommandFromGUID(void* context, std::uintptr_t contextValue, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveSHELL32_SHUICommandFromGUID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue, outQword);
}
/// @brief Shell SendTo menu command invoker (16B stdcall). (ord=471 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnSHELL32_SendToMenu_InvokeTargetedCommand = std::int32_t(CBNT_WINAPI*)(void* menu, void* targetItem, void* invokeInfo, const wchar_t* verb);
[[nodiscard]] inline std::expected<TFnSHELL32_SendToMenu_InvokeTargetedCommand, LoadError> ResolveSHELL32_SendToMenu_InvokeTargetedCommand() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SendToMenu_InvokeTargetedCommand>(s_cache, ModuleName, "SHELL32_SendToMenu_InvokeTargetedCommand");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SendToMenu_InvokeTargetedCommand(void* menu, void* targetItem, void* invokeInfo, const wchar_t* verb) noexcept
{
    const auto fn = ResolveSHELL32_SendToMenu_InvokeTargetedCommand();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menu, targetItem, invokeInfo, verb);
}
/// @brief Shell SendTo menu command verifier (16B stdcall). (ord=472 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnSHELL32_SendToMenu_VerifyTargetedCommand = std::int32_t(CBNT_WINAPI*)(void* menu, void* targetItem, const wchar_t* verb, std::int32_t* outAllowed);
[[nodiscard]] inline std::expected<TFnSHELL32_SendToMenu_VerifyTargetedCommand, LoadError> ResolveSHELL32_SendToMenu_VerifyTargetedCommand() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SendToMenu_VerifyTargetedCommand>(s_cache, ModuleName, "SHELL32_SendToMenu_VerifyTargetedCommand");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SendToMenu_VerifyTargetedCommand(void* menu, void* targetItem, const wchar_t* verb, std::int32_t* outAllowed) noexcept
{
    const auto fn = ResolveSHELL32_SendToMenu_VerifyTargetedCommand();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menu, targetItem, verb, outAllowed);
}
/// @brief Dynamic wrapper for `SHELL32_ShowHideIconOnlyOnDesktop` (ord=473 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_ShowHideIconOnlyOnDesktop = std::int32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnSHELL32_ShowHideIconOnlyOnDesktop, LoadError> ResolveSHELL32_ShowHideIconOnlyOnDesktop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_ShowHideIconOnlyOnDesktop>(s_cache, ModuleName, "SHELL32_ShowHideIconOnlyOnDesktop");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_ShowHideIconOnlyOnDesktop(void* context) noexcept
{
    const auto fn = ResolveSHELL32_ShowHideIconOnlyOnDesktop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Dynamic wrapper for `SHELL32_SimpleRatingToFilterCondition` (ord=474 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_SimpleRatingToFilterCondition = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint32_t flags2, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_SimpleRatingToFilterCondition, LoadError> ResolveSHELL32_SimpleRatingToFilterCondition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SimpleRatingToFilterCondition>(s_cache, ModuleName, "SHELL32_SimpleRatingToFilterCondition");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_SimpleRatingToFilterCondition(std::uint32_t flags, std::uint32_t flags2, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_SimpleRatingToFilterCondition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, flags2, outPointer);
}
/// @brief Dynamic wrapper for `SHELL32_StampIconForFile` (ord=475 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_StampIconForFile = std::int32_t(CBNT_WINAPI*)(std::int16_t shortValue, HICON icon, void* context);
[[nodiscard]] inline std::expected<TFnSHELL32_StampIconForFile, LoadError> ResolveSHELL32_StampIconForFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_StampIconForFile>(s_cache, ModuleName, "SHELL32_StampIconForFile");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_StampIconForFile(std::int16_t shortValue, HICON icon, void* context) noexcept
{
    const auto fn = ResolveSHELL32_StampIconForFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(shortValue, icon, context);
}
/// @brief Dynamic wrapper for `SHELL32_SuspendUndo` (ord=476 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnSHELL32_SuspendUndo = std::uintptr_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnSHELL32_SuspendUndo, LoadError> ResolveSHELL32_SuspendUndo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_SuspendUndo>(s_cache, ModuleName, "SHELL32_SuspendUndo");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHELL32_SuspendUndo(std::int32_t value) noexcept
{
    const auto fn = ResolveSHELL32_SuspendUndo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Dynamic wrapper for `SHELL32_TryVirtualDiscImageDriveEject` (ord=477 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHELL32_TryVirtualDiscImageDriveEject = std::int32_t(CBNT_WINAPI*)(void* context, HWND window, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_TryVirtualDiscImageDriveEject, LoadError> ResolveSHELL32_TryVirtualDiscImageDriveEject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_TryVirtualDiscImageDriveEject>(s_cache, ModuleName, "SHELL32_TryVirtualDiscImageDriveEject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_TryVirtualDiscImageDriveEject(void* context, HWND window, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_TryVirtualDiscImageDriveEject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, window, outPointer);
}
/// @brief Dynamic wrapper for `SHELL32_VerifySaferTrust` (ord=478 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHELL32_VerifySaferTrust = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, void** outPointer);
[[nodiscard]] inline std::expected<TFnSHELL32_VerifySaferTrust, LoadError> ResolveSHELL32_VerifySaferTrust() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHELL32_VerifySaferTrust>(s_cache, ModuleName, "SHELL32_VerifySaferTrust");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHELL32_VerifySaferTrust(const std::uint16_t* inputWords, void** outPointer) noexcept
{
    const auto fn = ResolveSHELL32_VerifySaferTrust();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, outPointer);
}
/// @brief Dynamic wrapper for `SHEmptyRecycleBinA` (ord=479 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHEmptyRecycleBinA = std::int32_t(CBNT_WINAPI*)(HWND hwnd, const char* pszRootPath, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHEmptyRecycleBinA, LoadError> ResolveSHEmptyRecycleBinA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHEmptyRecycleBinA>(s_cache, ModuleName, "SHEmptyRecycleBinA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHEmptyRecycleBinA(HWND hwnd, const char* pszRootPath, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHEmptyRecycleBinA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszRootPath, dwFlags);
}
/// @brief Dynamic wrapper for `SHEmptyRecycleBinW` (ord=480 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHEmptyRecycleBinW = std::int32_t(CBNT_WINAPI*)(HWND hwnd, const wchar_t* pszRootPath, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHEmptyRecycleBinW, LoadError> ResolveSHEmptyRecycleBinW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHEmptyRecycleBinW>(s_cache, ModuleName, "SHEmptyRecycleBinW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHEmptyRecycleBinW(HWND hwnd, const wchar_t* pszRootPath, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHEmptyRecycleBinW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszRootPath, dwFlags);
}
/// @brief Dynamic wrapper for `SHEnableServiceObject` (ord=481 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHEnableServiceObject = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSHEnableServiceObject, LoadError> ResolveSHEnableServiceObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHEnableServiceObject>(s_cache, ModuleName, "SHEnableServiceObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHEnableServiceObject(void* context, std::int32_t value) noexcept
{
    const auto fn = ResolveSHEnableServiceObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value);
}
/// @brief Dynamic wrapper for `SHEnumerateUnreadMailAccountsW` (ord=482 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHEnumerateUnreadMailAccountsW = std::int32_t(CBNT_WINAPI*)(HKEY hKeyUser, std::uint32_t dwIndex, wchar_t* pszMailAddress, std::int32_t cchMailAddress);
[[nodiscard]] inline std::expected<TFnSHEnumerateUnreadMailAccountsW, LoadError> ResolveSHEnumerateUnreadMailAccountsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHEnumerateUnreadMailAccountsW>(s_cache, ModuleName, "SHEnumerateUnreadMailAccountsW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHEnumerateUnreadMailAccountsW(HKEY hKeyUser, std::uint32_t dwIndex, wchar_t* pszMailAddress, std::int32_t cchMailAddress) noexcept
{
    const auto fn = ResolveSHEnumerateUnreadMailAccountsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKeyUser, dwIndex, pszMailAddress, cchMailAddress);
}
/// @brief Dynamic wrapper for `SHEvaluateSystemCommandTemplate` (ord=483 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHEvaluateSystemCommandTemplate = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszCmdTemplate, wchar_t** ppszApplication, wchar_t** ppszCommandLine, wchar_t** ppszParameters);
[[nodiscard]] inline std::expected<TFnSHEvaluateSystemCommandTemplate, LoadError> ResolveSHEvaluateSystemCommandTemplate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHEvaluateSystemCommandTemplate>(s_cache, ModuleName, "SHEvaluateSystemCommandTemplate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHEvaluateSystemCommandTemplate(const wchar_t* pszCmdTemplate, wchar_t** ppszApplication, wchar_t** ppszCommandLine, wchar_t** ppszParameters) noexcept
{
    const auto fn = ResolveSHEvaluateSystemCommandTemplate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszCmdTemplate, ppszApplication, ppszCommandLine, ppszParameters);
}
/// @brief Dynamic wrapper for `SHExecuteErrorMessageBox` (ord=484 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSHExecuteErrorMessageBox = void(CBNT_WINAPI*)(std::int32_t value, HWND hwnd, std::uint32_t error, const std::uint16_t* inputWords, const std::uint16_t* inputWords2);
[[nodiscard]] inline std::expected<TFnSHExecuteErrorMessageBox, LoadError> ResolveSHExecuteErrorMessageBox() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHExecuteErrorMessageBox>(s_cache, ModuleName, "SHExecuteErrorMessageBox");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHExecuteErrorMessageBox(std::int32_t value, HWND hwnd, std::uint32_t error, const std::uint16_t* inputWords, const std::uint16_t* inputWords2) noexcept
{
    const auto fn = ResolveSHExecuteErrorMessageBox();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(value, hwnd, error, inputWords, inputWords2);
    return {};
}
/// @brief Dynamic wrapper for `SHExtractIconsW` (ord=485 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnSHExtractIconsW = std::uint32_t(CBNT_WINAPI*)(wchar_t* wideBuffer, std::uint32_t flags, std::int32_t value, std::int32_t value2, void* context, std::uint32_t* outValue, std::uint32_t flags2, std::uint32_t flags3);
[[nodiscard]] inline std::expected<TFnSHExtractIconsW, LoadError> ResolveSHExtractIconsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHExtractIconsW>(s_cache, ModuleName, "SHExtractIconsW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSHExtractIconsW(wchar_t* wideBuffer, std::uint32_t flags, std::int32_t value, std::int32_t value2, void* context, std::uint32_t* outValue, std::uint32_t flags2, std::uint32_t flags3) noexcept
{
    const auto fn = ResolveSHExtractIconsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideBuffer, flags, value, value2, context, outValue, flags2, flags3);
}
/// @brief Dynamic wrapper for `SHFileOperation` (ord=486 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHFileOperation = std::int32_t(CBNT_WINAPI*)(void* fileOp);
[[nodiscard]] inline std::expected<TFnSHFileOperation, LoadError> ResolveSHFileOperation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHFileOperation>(s_cache, ModuleName, "SHFileOperation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHFileOperation(void* fileOp) noexcept
{
    const auto fn = ResolveSHFileOperation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileOp);
}
/// @brief Dynamic wrapper for `SHFileOperationA` (ord=487 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHFileOperationA = std::int32_t(CBNT_WINAPI*)(void* fileOp);
[[nodiscard]] inline std::expected<TFnSHFileOperationA, LoadError> ResolveSHFileOperationA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHFileOperationA>(s_cache, ModuleName, "SHFileOperationA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHFileOperationA(void* fileOp) noexcept
{
    const auto fn = ResolveSHFileOperationA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileOp);
}
/// @brief Dynamic wrapper for `SHFileOperationW` (ord=488 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHFileOperationW = std::int32_t(CBNT_WINAPI*)(void* fileOp);
[[nodiscard]] inline std::expected<TFnSHFileOperationW, LoadError> ResolveSHFileOperationW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHFileOperationW>(s_cache, ModuleName, "SHFileOperationW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHFileOperationW(void* fileOp) noexcept
{
    const auto fn = ResolveSHFileOperationW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileOp);
}
/// @brief Dynamic wrapper for `SHFindFiles` (ord=90 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHFindFiles = std::int32_t(CBNT_WINAPI*)(const void* pidlFolder, const void* pidlSaveFile);
[[nodiscard]] inline std::expected<TFnSHFindFiles, LoadError> ResolveSHFindFiles() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHFindFiles>(s_cache, ModuleName, "SHFindFiles");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHFindFiles(const void* pidlFolder, const void* pidlSaveFile) noexcept
{
    const auto fn = ResolveSHFindFiles();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidlFolder, pidlSaveFile);
}
/// @brief Dynamic wrapper for `SHFind_InitMenuPopup` (ord=149 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHFind_InitMenuPopup = void*(CBNT_WINAPI*)(HMENU hmenu, HWND hwndOwner, std::uint32_t idCmdFirst, std::uint32_t idCmdLast);
[[nodiscard]] inline std::expected<TFnSHFind_InitMenuPopup, LoadError> ResolveSHFind_InitMenuPopup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHFind_InitMenuPopup>(s_cache, ModuleName, "SHFind_InitMenuPopup");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHFind_InitMenuPopup(HMENU hmenu, HWND hwndOwner, std::uint32_t idCmdFirst, std::uint32_t idCmdLast) noexcept
{
    const auto fn = ResolveSHFind_InitMenuPopup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hmenu, hwndOwner, idCmdFirst, idCmdLast);
}
/// @brief Dynamic wrapper for `SHFlushSFCache` (ord=526 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnSHFlushSFCache = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSHFlushSFCache, LoadError> ResolveSHFlushSFCache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHFlushSFCache>(s_cache, ModuleName, "SHFlushSFCache");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHFlushSFCache() noexcept
{
    const auto fn = ResolveSHFlushSFCache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `SHFormatDrive` (ord=489 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHFormatDrive = std::uint32_t(CBNT_WINAPI*)(HWND hwnd, std::uint32_t drive, std::uint32_t fmtID, std::uint32_t options);
[[nodiscard]] inline std::expected<TFnSHFormatDrive, LoadError> ResolveSHFormatDrive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHFormatDrive>(s_cache, ModuleName, "SHFormatDrive");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSHFormatDrive(HWND hwnd, std::uint32_t drive, std::uint32_t fmtID, std::uint32_t options) noexcept
{
    const auto fn = ResolveSHFormatDrive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, drive, fmtID, options);
}
/// @brief Dynamic wrapper for `SHFree` (ord=195 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHFree = void(CBNT_WINAPI*)(void* pv);
[[nodiscard]] inline std::expected<TFnSHFree, LoadError> ResolveSHFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHFree>(s_cache, ModuleName, "SHFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHFree(void* pv) noexcept
{
    const auto fn = ResolveSHFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pv);
    return {};
}
/// @brief Dynamic wrapper for `SHFreeNameMappings` (ord=490 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHFreeNameMappings = void(CBNT_WINAPI*)(HANDLE hNameMappings);
[[nodiscard]] inline std::expected<TFnSHFreeNameMappings, LoadError> ResolveSHFreeNameMappings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHFreeNameMappings>(s_cache, ModuleName, "SHFreeNameMappings");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHFreeNameMappings(HANDLE hNameMappings) noexcept
{
    const auto fn = ResolveSHFreeNameMappings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hNameMappings);
    return {};
}
/// @brief Dynamic wrapper for `SHGetAttributesFromDataObject` (ord=750 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHGetAttributesFromDataObject = std::int32_t(CBNT_WINAPI*)(void* pdo, std::uint32_t dwAttributeMask, std::uint32_t* pdwAttributes, std::uint32_t* pcItems);
[[nodiscard]] inline std::expected<TFnSHGetAttributesFromDataObject, LoadError> ResolveSHGetAttributesFromDataObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetAttributesFromDataObject>(s_cache, ModuleName, "SHGetAttributesFromDataObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetAttributesFromDataObject(void* pdo, std::uint32_t dwAttributeMask, std::uint32_t* pdwAttributes, std::uint32_t* pcItems) noexcept
{
    const auto fn = ResolveSHGetAttributesFromDataObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdo, dwAttributeMask, pdwAttributes, pcItems);
}
/// @brief Dynamic wrapper for `SHGetDataFromIDListA` (ord=491 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHGetDataFromIDListA = std::int32_t(CBNT_WINAPI*)(void* psf, const void* pidl, std::int32_t nFormat, void* pv, std::int32_t cb);
[[nodiscard]] inline std::expected<TFnSHGetDataFromIDListA, LoadError> ResolveSHGetDataFromIDListA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetDataFromIDListA>(s_cache, ModuleName, "SHGetDataFromIDListA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetDataFromIDListA(void* psf, const void* pidl, std::int32_t nFormat, void* pv, std::int32_t cb) noexcept
{
    const auto fn = ResolveSHGetDataFromIDListA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psf, pidl, nFormat, pv, cb);
}
/// @brief Dynamic wrapper for `SHGetDataFromIDListW` (ord=492 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHGetDataFromIDListW = std::int32_t(CBNT_WINAPI*)(void* psf, const void* pidl, std::int32_t nFormat, void* pv, std::int32_t cb);
[[nodiscard]] inline std::expected<TFnSHGetDataFromIDListW, LoadError> ResolveSHGetDataFromIDListW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetDataFromIDListW>(s_cache, ModuleName, "SHGetDataFromIDListW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetDataFromIDListW(void* psf, const void* pidl, std::int32_t nFormat, void* pv, std::int32_t cb) noexcept
{
    const auto fn = ResolveSHGetDataFromIDListW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psf, pidl, nFormat, pv, cb);
}
/// @brief Dynamic wrapper for `SHGetDesktopFolder` (ord=493 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHGetDesktopFolder = std::int32_t(CBNT_WINAPI*)(void** ppshf);
[[nodiscard]] inline std::expected<TFnSHGetDesktopFolder, LoadError> ResolveSHGetDesktopFolder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetDesktopFolder>(s_cache, ModuleName, "SHGetDesktopFolder");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetDesktopFolder(void** ppshf) noexcept
{
    const auto fn = ResolveSHGetDesktopFolder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppshf);
}
/// @brief Dynamic wrapper for `SHGetDiskFreeSpaceA` (ord=494 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHGetDiskFreeSpaceA = std::int32_t(CBNT_WINAPI*)(const char* pszDirectoryName, void* pulFreeBytesAvailableToCaller, void* pulTotalNumberOfBytes, void* pulTotalNumberOfFreeBytes);
[[nodiscard]] inline std::expected<TFnSHGetDiskFreeSpaceA, LoadError> ResolveSHGetDiskFreeSpaceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetDiskFreeSpaceA>(s_cache, ModuleName, "SHGetDiskFreeSpaceA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetDiskFreeSpaceA(const char* pszDirectoryName, void* pulFreeBytesAvailableToCaller, void* pulTotalNumberOfBytes, void* pulTotalNumberOfFreeBytes) noexcept
{
    const auto fn = ResolveSHGetDiskFreeSpaceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDirectoryName, pulFreeBytesAvailableToCaller, pulTotalNumberOfBytes, pulTotalNumberOfFreeBytes);
}
/// @brief Dynamic wrapper for `SHGetDiskFreeSpaceExA` (ord=495 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHGetDiskFreeSpaceExA = std::int32_t(CBNT_WINAPI*)(const char* pszDirectoryName, ULARGE_INTEGER* pulFreeBytesAvailableToCaller, ULARGE_INTEGER* pulTotalNumberOfBytes, ULARGE_INTEGER* pulTotalNumberOfFreeBytes);
[[nodiscard]] inline std::expected<TFnSHGetDiskFreeSpaceExA, LoadError> ResolveSHGetDiskFreeSpaceExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetDiskFreeSpaceExA>(s_cache, ModuleName, "SHGetDiskFreeSpaceExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetDiskFreeSpaceExA(const char* pszDirectoryName, ULARGE_INTEGER* pulFreeBytesAvailableToCaller, ULARGE_INTEGER* pulTotalNumberOfBytes, ULARGE_INTEGER* pulTotalNumberOfFreeBytes) noexcept
{
    const auto fn = ResolveSHGetDiskFreeSpaceExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDirectoryName, pulFreeBytesAvailableToCaller, pulTotalNumberOfBytes, pulTotalNumberOfFreeBytes);
}
/// @brief Dynamic wrapper for `SHGetDiskFreeSpaceExW` (ord=496 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHGetDiskFreeSpaceExW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszDirectoryName, ULARGE_INTEGER* pulFreeBytesAvailableToCaller, ULARGE_INTEGER* pulTotalNumberOfBytes, ULARGE_INTEGER* pulTotalNumberOfFreeBytes);
[[nodiscard]] inline std::expected<TFnSHGetDiskFreeSpaceExW, LoadError> ResolveSHGetDiskFreeSpaceExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetDiskFreeSpaceExW>(s_cache, ModuleName, "SHGetDiskFreeSpaceExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetDiskFreeSpaceExW(const wchar_t* pszDirectoryName, ULARGE_INTEGER* pulFreeBytesAvailableToCaller, ULARGE_INTEGER* pulTotalNumberOfBytes, ULARGE_INTEGER* pulTotalNumberOfFreeBytes) noexcept
{
    const auto fn = ResolveSHGetDiskFreeSpaceExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDirectoryName, pulFreeBytesAvailableToCaller, pulTotalNumberOfBytes, pulTotalNumberOfFreeBytes);
}
/// @brief Dynamic wrapper for `SHGetDriveMedia` (ord=497 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHGetDriveMedia = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszDrive, std::uint32_t* pdwMediaContent);
[[nodiscard]] inline std::expected<TFnSHGetDriveMedia, LoadError> ResolveSHGetDriveMedia() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetDriveMedia>(s_cache, ModuleName, "SHGetDriveMedia");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetDriveMedia(const wchar_t* pszDrive, std::uint32_t* pdwMediaContent) noexcept
{
    const auto fn = ResolveSHGetDriveMedia();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDrive, pdwMediaContent);
}
/// @brief Dynamic wrapper for `SHGetFileInfo` (ord=498 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSHGetFileInfo = std::uintptr_t(CBNT_WINAPI*)(const char* pszPath, std::uint32_t dwFileAttributes, void* psfi, std::uint32_t cbFileInfo, std::uint32_t uFlags);
[[nodiscard]] inline std::expected<TFnSHGetFileInfo, LoadError> ResolveSHGetFileInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetFileInfo>(s_cache, ModuleName, "SHGetFileInfo");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHGetFileInfo(const char* pszPath, std::uint32_t dwFileAttributes, void* psfi, std::uint32_t cbFileInfo, std::uint32_t uFlags) noexcept
{
    const auto fn = ResolveSHGetFileInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, dwFileAttributes, psfi, cbFileInfo, uFlags);
}
/// @brief Dynamic wrapper for `SHGetFileInfoA` (ord=499 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHGetFileInfoA = std::uintptr_t(CBNT_WINAPI*)(const char* pszPath, std::uint32_t dwFileAttributes, void* psfi, std::uint32_t cbFileInfo, std::uint32_t uFlags);
[[nodiscard]] inline std::expected<TFnSHGetFileInfoA, LoadError> ResolveSHGetFileInfoA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetFileInfoA>(s_cache, ModuleName, "SHGetFileInfoA");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHGetFileInfoA(const char* pszPath, std::uint32_t dwFileAttributes, void* psfi, std::uint32_t cbFileInfo, std::uint32_t uFlags) noexcept
{
    const auto fn = ResolveSHGetFileInfoA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, dwFileAttributes, psfi, cbFileInfo, uFlags);
}
/// @brief Dynamic wrapper for `SHGetFileInfoW` (ord=500 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHGetFileInfoW = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* pszPath, std::uint32_t dwFileAttributes, void* psfi, std::uint32_t cbFileInfo, std::uint32_t uFlags);
[[nodiscard]] inline std::expected<TFnSHGetFileInfoW, LoadError> ResolveSHGetFileInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetFileInfoW>(s_cache, ModuleName, "SHGetFileInfoW");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHGetFileInfoW(const wchar_t* pszPath, std::uint32_t dwFileAttributes, void* psfi, std::uint32_t cbFileInfo, std::uint32_t uFlags) noexcept
{
    const auto fn = ResolveSHGetFileInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, dwFileAttributes, psfi, cbFileInfo, uFlags);
}
/// @brief Dynamic wrapper for `SHGetFolderLocation` (ord=501 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHGetFolderLocation = std::int32_t(CBNT_WINAPI*)(HWND hwnd, std::int32_t csidl, HANDLE hToken, std::uint32_t dwFlags, void* ppidl);
[[nodiscard]] inline std::expected<TFnSHGetFolderLocation, LoadError> ResolveSHGetFolderLocation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetFolderLocation>(s_cache, ModuleName, "SHGetFolderLocation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetFolderLocation(HWND hwnd, std::int32_t csidl, HANDLE hToken, std::uint32_t dwFlags, void* ppidl) noexcept
{
    const auto fn = ResolveSHGetFolderLocation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, csidl, hToken, dwFlags, ppidl);
}
/// @brief Dynamic wrapper for `SHGetFolderPathA` (ord=502 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSHGetFolderPathA = std::int32_t(CBNT_WINAPI*)(HWND hwnd, std::int32_t csidl, HANDLE hToken, std::uint32_t dwFlags, char* pszPath);
[[nodiscard]] inline std::expected<TFnSHGetFolderPathA, LoadError> ResolveSHGetFolderPathA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetFolderPathA>(s_cache, ModuleName, "SHGetFolderPathA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetFolderPathA(HWND hwnd, std::int32_t csidl, HANDLE hToken, std::uint32_t dwFlags, char* pszPath) noexcept
{
    const auto fn = ResolveSHGetFolderPathA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, csidl, hToken, dwFlags, pszPath);
}
/// @brief Dynamic wrapper for `SHGetFolderPathAndSubDirA` (ord=503 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHGetFolderPathAndSubDirA = std::int32_t(CBNT_WINAPI*)(HWND hwnd, std::int32_t csidl, HANDLE hToken, std::uint32_t dwFlags, const char* pszSubDir, char* pszPath);
[[nodiscard]] inline std::expected<TFnSHGetFolderPathAndSubDirA, LoadError> ResolveSHGetFolderPathAndSubDirA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetFolderPathAndSubDirA>(s_cache, ModuleName, "SHGetFolderPathAndSubDirA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetFolderPathAndSubDirA(HWND hwnd, std::int32_t csidl, HANDLE hToken, std::uint32_t dwFlags, const char* pszSubDir, char* pszPath) noexcept
{
    const auto fn = ResolveSHGetFolderPathAndSubDirA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, csidl, hToken, dwFlags, pszSubDir, pszPath);
}
/// @brief Dynamic wrapper for `SHGetFolderPathAndSubDirW` (ord=504 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHGetFolderPathAndSubDirW = std::int32_t(CBNT_WINAPI*)(HWND hwnd, std::int32_t csidl, HANDLE hToken, std::uint32_t dwFlags, const wchar_t* pszSubDir, wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnSHGetFolderPathAndSubDirW, LoadError> ResolveSHGetFolderPathAndSubDirW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetFolderPathAndSubDirW>(s_cache, ModuleName, "SHGetFolderPathAndSubDirW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetFolderPathAndSubDirW(HWND hwnd, std::int32_t csidl, HANDLE hToken, std::uint32_t dwFlags, const wchar_t* pszSubDir, wchar_t* pszPath) noexcept
{
    const auto fn = ResolveSHGetFolderPathAndSubDirW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, csidl, hToken, dwFlags, pszSubDir, pszPath);
}
/// @brief Dynamic wrapper for `SHGetFolderPathEx` (ord=505 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSHGetFolderPathEx = std::int32_t(CBNT_WINAPI*)(void* objectContext, std::int32_t value, HANDLE handle, std::uint16_t* outputWords, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSHGetFolderPathEx, LoadError> ResolveSHGetFolderPathEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetFolderPathEx>(s_cache, ModuleName, "SHGetFolderPathEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetFolderPathEx(void* objectContext, std::int32_t value, HANDLE handle, std::uint16_t* outputWords, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSHGetFolderPathEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, value, handle, outputWords, flags);
}
/// @brief Dynamic wrapper for `SHGetFolderPathW` (ord=506 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSHGetFolderPathW = std::int32_t(CBNT_WINAPI*)(HWND hwnd, std::int32_t csidl, HANDLE hToken, std::uint32_t dwFlags, wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnSHGetFolderPathW, LoadError> ResolveSHGetFolderPathW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetFolderPathW>(s_cache, ModuleName, "SHGetFolderPathW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetFolderPathW(HWND hwnd, std::int32_t csidl, HANDLE hToken, std::uint32_t dwFlags, wchar_t* pszPath) noexcept
{
    const auto fn = ResolveSHGetFolderPathW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, csidl, hToken, dwFlags, pszPath);
}
/// @brief Dynamic wrapper for `SHGetIDListFromObject` (ord=507 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHGetIDListFromObject = std::int32_t(CBNT_WINAPI*)(void* punk, void* ppidl);
[[nodiscard]] inline std::expected<TFnSHGetIDListFromObject, LoadError> ResolveSHGetIDListFromObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetIDListFromObject>(s_cache, ModuleName, "SHGetIDListFromObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetIDListFromObject(void* punk, void* ppidl) noexcept
{
    const auto fn = ResolveSHGetIDListFromObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(punk, ppidl);
}
/// @brief Dynamic wrapper for `SHGetIconOverlayIndexA` (ord=508 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHGetIconOverlayIndexA = std::int32_t(CBNT_WINAPI*)(const char* pszIconPath, std::int32_t iIconIndex);
[[nodiscard]] inline std::expected<TFnSHGetIconOverlayIndexA, LoadError> ResolveSHGetIconOverlayIndexA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetIconOverlayIndexA>(s_cache, ModuleName, "SHGetIconOverlayIndexA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetIconOverlayIndexA(const char* pszIconPath, std::int32_t iIconIndex) noexcept
{
    const auto fn = ResolveSHGetIconOverlayIndexA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIconPath, iIconIndex);
}
/// @brief Dynamic wrapper for `SHGetIconOverlayIndexW` (ord=509 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHGetIconOverlayIndexW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszIconPath, std::int32_t iIconIndex);
[[nodiscard]] inline std::expected<TFnSHGetIconOverlayIndexW, LoadError> ResolveSHGetIconOverlayIndexW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetIconOverlayIndexW>(s_cache, ModuleName, "SHGetIconOverlayIndexW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetIconOverlayIndexW(const wchar_t* pszIconPath, std::int32_t iIconIndex) noexcept
{
    const auto fn = ResolveSHGetIconOverlayIndexW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIconPath, iIconIndex);
}
/// @brief Dynamic wrapper for `SHGetImageList` (ord=727 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHGetImageList = std::int32_t(CBNT_WINAPI*)(std::int32_t iImageList, const GUID* riid, void** ppvObj);
[[nodiscard]] inline std::expected<TFnSHGetImageList, LoadError> ResolveSHGetImageList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetImageList>(s_cache, ModuleName, "SHGetImageList");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetImageList(std::int32_t iImageList, const GUID* riid, void** ppvObj) noexcept
{
    const auto fn = ResolveSHGetImageList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iImageList, riid, ppvObj);
}
/// @brief Dynamic wrapper for `SHGetInstanceExplorer` (ord=510 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHGetInstanceExplorer = std::int32_t(CBNT_WINAPI*)(void** ppunk);
[[nodiscard]] inline std::expected<TFnSHGetInstanceExplorer, LoadError> ResolveSHGetInstanceExplorer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetInstanceExplorer>(s_cache, ModuleName, "SHGetInstanceExplorer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetInstanceExplorer(void** ppunk) noexcept
{
    const auto fn = ResolveSHGetInstanceExplorer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppunk);
}
/// @brief Dynamic wrapper for `SHGetItemFromDataObject` (ord=511 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHGetItemFromDataObject = std::int32_t(CBNT_WINAPI*)(void* pdtobj, std::uint32_t dwFlags, const void* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHGetItemFromDataObject, LoadError> ResolveSHGetItemFromDataObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetItemFromDataObject>(s_cache, ModuleName, "SHGetItemFromDataObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetItemFromDataObject(void* pdtobj, std::uint32_t dwFlags, const void* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHGetItemFromDataObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdtobj, dwFlags, riid, ppv);
}
/// @brief Dynamic wrapper for `SHGetItemFromObject` (ord=512 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHGetItemFromObject = std::int32_t(CBNT_WINAPI*)(void* punk, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHGetItemFromObject, LoadError> ResolveSHGetItemFromObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetItemFromObject>(s_cache, ModuleName, "SHGetItemFromObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetItemFromObject(void* punk, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHGetItemFromObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(punk, riid, ppv);
}
/// @brief Dynamic wrapper for `SHGetKnownFolderIDList` (ord=513 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHGetKnownFolderIDList = std::int32_t(CBNT_WINAPI*)(const void* rfid, std::uint32_t dwFlags, HANDLE hToken, void* ppidl);
[[nodiscard]] inline std::expected<TFnSHGetKnownFolderIDList, LoadError> ResolveSHGetKnownFolderIDList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetKnownFolderIDList>(s_cache, ModuleName, "SHGetKnownFolderIDList");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetKnownFolderIDList(const void* rfid, std::uint32_t dwFlags, HANDLE hToken, void* ppidl) noexcept
{
    const auto fn = ResolveSHGetKnownFolderIDList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rfid, dwFlags, hToken, ppidl);
}
/// @brief Dynamic wrapper for `SHGetKnownFolderItem` (ord=514 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHGetKnownFolderItem = std::int32_t(CBNT_WINAPI*)(const void* rfid, std::uint32_t flags, HANDLE hToken, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHGetKnownFolderItem, LoadError> ResolveSHGetKnownFolderItem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetKnownFolderItem>(s_cache, ModuleName, "SHGetKnownFolderItem");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetKnownFolderItem(const void* rfid, std::uint32_t flags, HANDLE hToken, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHGetKnownFolderItem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rfid, flags, hToken, riid, ppv);
}
/// @brief Dynamic wrapper for `SHGetKnownFolderPath` (ord=515 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHGetKnownFolderPath = std::int32_t(CBNT_WINAPI*)(const void* rfid, std::uint32_t dwFlags, HANDLE hToken, wchar_t** ppszPath);
[[nodiscard]] inline std::expected<TFnSHGetKnownFolderPath, LoadError> ResolveSHGetKnownFolderPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetKnownFolderPath>(s_cache, ModuleName, "SHGetKnownFolderPath");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetKnownFolderPath(const void* rfid, std::uint32_t dwFlags, HANDLE hToken, wchar_t** ppszPath) noexcept
{
    const auto fn = ResolveSHGetKnownFolderPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rfid, dwFlags, hToken, ppszPath);
}
/// @brief Dynamic wrapper for `SHGetLocalizedName` (ord=516 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHGetLocalizedName = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath, wchar_t* pszResModule, std::uint32_t cch, std::int32_t* pidsRes);
[[nodiscard]] inline std::expected<TFnSHGetLocalizedName, LoadError> ResolveSHGetLocalizedName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetLocalizedName>(s_cache, ModuleName, "SHGetLocalizedName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetLocalizedName(const wchar_t* pszPath, wchar_t* pszResModule, std::uint32_t cch, std::int32_t* pidsRes) noexcept
{
    const auto fn = ResolveSHGetLocalizedName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszResModule, cch, pidsRes);
}
/// @brief Dynamic wrapper for `SHGetMalloc` (ord=517 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHGetMalloc = std::int32_t(CBNT_WINAPI*)(void** ppMalloc);
[[nodiscard]] inline std::expected<TFnSHGetMalloc, LoadError> ResolveSHGetMalloc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetMalloc>(s_cache, ModuleName, "SHGetMalloc");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetMalloc(void** ppMalloc) noexcept
{
    const auto fn = ResolveSHGetMalloc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppMalloc);
}
/// @brief Dynamic wrapper for `SHGetNameFromIDList` (ord=518 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHGetNameFromIDList = std::int32_t(CBNT_WINAPI*)(const void* pidl, std::uint32_t sigdnName, wchar_t** ppszName);
[[nodiscard]] inline std::expected<TFnSHGetNameFromIDList, LoadError> ResolveSHGetNameFromIDList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetNameFromIDList>(s_cache, ModuleName, "SHGetNameFromIDList");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetNameFromIDList(const void* pidl, std::uint32_t sigdnName, wchar_t** ppszName) noexcept
{
    const auto fn = ResolveSHGetNameFromIDList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl, sigdnName, ppszName);
}
/// @brief Dynamic wrapper for `SHGetNewLinkInfo` (ord=519 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSHGetNewLinkInfo = std::int32_t(CBNT_WINAPI*)(const char* pszLinkTo, const char* pszDir, char* pszName, std::int32_t* pfMustCopy, std::uint32_t uFlags);
[[nodiscard]] inline std::expected<TFnSHGetNewLinkInfo, LoadError> ResolveSHGetNewLinkInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetNewLinkInfo>(s_cache, ModuleName, "SHGetNewLinkInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetNewLinkInfo(const char* pszLinkTo, const char* pszDir, char* pszName, std::int32_t* pfMustCopy, std::uint32_t uFlags) noexcept
{
    const auto fn = ResolveSHGetNewLinkInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszLinkTo, pszDir, pszName, pfMustCopy, uFlags);
}
/// @brief Dynamic wrapper for `SHGetNewLinkInfoA` (ord=179 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHGetNewLinkInfoA = std::int32_t(CBNT_WINAPI*)(const char* pszLinkTo, const char* pszDir, char* pszName, std::int32_t* pfMustCopy, std::uint32_t uFlags);
[[nodiscard]] inline std::expected<TFnSHGetNewLinkInfoA, LoadError> ResolveSHGetNewLinkInfoA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetNewLinkInfoA>(s_cache, ModuleName, "SHGetNewLinkInfoA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetNewLinkInfoA(const char* pszLinkTo, const char* pszDir, char* pszName, std::int32_t* pfMustCopy, std::uint32_t uFlags) noexcept
{
    const auto fn = ResolveSHGetNewLinkInfoA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszLinkTo, pszDir, pszName, pfMustCopy, uFlags);
}
/// @brief Dynamic wrapper for `SHGetNewLinkInfoW` (ord=180 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHGetNewLinkInfoW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszLinkTo, const wchar_t* pszDir, wchar_t* pszName, std::int32_t* pfMustCopy, std::uint32_t uFlags);
[[nodiscard]] inline std::expected<TFnSHGetNewLinkInfoW, LoadError> ResolveSHGetNewLinkInfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetNewLinkInfoW>(s_cache, ModuleName, "SHGetNewLinkInfoW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetNewLinkInfoW(const wchar_t* pszLinkTo, const wchar_t* pszDir, wchar_t* pszName, std::int32_t* pfMustCopy, std::uint32_t uFlags) noexcept
{
    const auto fn = ResolveSHGetNewLinkInfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszLinkTo, pszDir, pszName, pfMustCopy, uFlags);
}
/// @brief Dynamic wrapper for `SHGetPathFromIDList` (ord=527 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHGetPathFromIDList = std::int32_t(CBNT_WINAPI*)(const void* pidl, char* pszPath);
[[nodiscard]] inline std::expected<TFnSHGetPathFromIDList, LoadError> ResolveSHGetPathFromIDList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetPathFromIDList>(s_cache, ModuleName, "SHGetPathFromIDList");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetPathFromIDList(const void* pidl, char* pszPath) noexcept
{
    const auto fn = ResolveSHGetPathFromIDList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl, pszPath);
}
/// @brief Dynamic wrapper for `SHGetPathFromIDListA` (ord=528 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHGetPathFromIDListA = std::int32_t(CBNT_WINAPI*)(const void* pidl, char* pszPath);
[[nodiscard]] inline std::expected<TFnSHGetPathFromIDListA, LoadError> ResolveSHGetPathFromIDListA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetPathFromIDListA>(s_cache, ModuleName, "SHGetPathFromIDListA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetPathFromIDListA(const void* pidl, char* pszPath) noexcept
{
    const auto fn = ResolveSHGetPathFromIDListA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl, pszPath);
}
/// @brief Dynamic wrapper for `SHGetPathFromIDListEx` (ord=529 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHGetPathFromIDListEx = std::int32_t(CBNT_WINAPI*)(const void* pidl, wchar_t* pszPath, std::uint32_t cchPath, std::uint32_t uOpts);
[[nodiscard]] inline std::expected<TFnSHGetPathFromIDListEx, LoadError> ResolveSHGetPathFromIDListEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetPathFromIDListEx>(s_cache, ModuleName, "SHGetPathFromIDListEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetPathFromIDListEx(const void* pidl, wchar_t* pszPath, std::uint32_t cchPath, std::uint32_t uOpts) noexcept
{
    const auto fn = ResolveSHGetPathFromIDListEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl, pszPath, cchPath, uOpts);
}
/// @brief Dynamic wrapper for `SHGetPathFromIDListW` (ord=530 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHGetPathFromIDListW = std::int32_t(CBNT_WINAPI*)(const void* pidl, wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnSHGetPathFromIDListW, LoadError> ResolveSHGetPathFromIDListW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetPathFromIDListW>(s_cache, ModuleName, "SHGetPathFromIDListW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetPathFromIDListW(const void* pidl, wchar_t* pszPath) noexcept
{
    const auto fn = ResolveSHGetPathFromIDListW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl, pszPath);
}
/// @brief Dynamic wrapper for `SHGetPropertyStoreForWindow` (ord=531 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHGetPropertyStoreForWindow = std::int32_t(CBNT_WINAPI*)(HWND hwnd, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHGetPropertyStoreForWindow, LoadError> ResolveSHGetPropertyStoreForWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetPropertyStoreForWindow>(s_cache, ModuleName, "SHGetPropertyStoreForWindow");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetPropertyStoreForWindow(HWND hwnd, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHGetPropertyStoreForWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, riid, ppv);
}
/// @brief Dynamic wrapper for `SHGetPropertyStoreFromIDList` (ord=532 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHGetPropertyStoreFromIDList = std::int32_t(CBNT_WINAPI*)(const void* pidl, std::uint32_t flags, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHGetPropertyStoreFromIDList, LoadError> ResolveSHGetPropertyStoreFromIDList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetPropertyStoreFromIDList>(s_cache, ModuleName, "SHGetPropertyStoreFromIDList");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetPropertyStoreFromIDList(const void* pidl, std::uint32_t flags, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHGetPropertyStoreFromIDList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl, flags, riid, ppv);
}
/// @brief Dynamic wrapper for `SHGetPropertyStoreFromParsingName` (ord=533 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHGetPropertyStoreFromParsingName = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath, void* pbc, std::uint32_t flags, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHGetPropertyStoreFromParsingName, LoadError> ResolveSHGetPropertyStoreFromParsingName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetPropertyStoreFromParsingName>(s_cache, ModuleName, "SHGetPropertyStoreFromParsingName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetPropertyStoreFromParsingName(const wchar_t* pszPath, void* pbc, std::uint32_t flags, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHGetPropertyStoreFromParsingName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pbc, flags, riid, ppv);
}
/// @brief Dynamic wrapper for `SHGetRealIDL` (ord=98 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHGetRealIDL = std::int32_t(CBNT_WINAPI*)(void* psf, const void* pidlSimple, void* ppidlReal);
[[nodiscard]] inline std::expected<TFnSHGetRealIDL, LoadError> ResolveSHGetRealIDL() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetRealIDL>(s_cache, ModuleName, "SHGetRealIDL");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetRealIDL(void* psf, const void* pidlSimple, void* ppidlReal) noexcept
{
    const auto fn = ResolveSHGetRealIDL();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psf, pidlSimple, ppidlReal);
}
/// @brief Dynamic wrapper for `SHGetSetFolderCustomSettings` (ord=709 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHGetSetFolderCustomSettings = std::int32_t(CBNT_WINAPI*)(void* pfcs, const wchar_t* pszPath, std::uint32_t dwReadWrite);
[[nodiscard]] inline std::expected<TFnSHGetSetFolderCustomSettings, LoadError> ResolveSHGetSetFolderCustomSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetSetFolderCustomSettings>(s_cache, ModuleName, "SHGetSetFolderCustomSettings");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetSetFolderCustomSettings(void* pfcs, const wchar_t* pszPath, std::uint32_t dwReadWrite) noexcept
{
    const auto fn = ResolveSHGetSetFolderCustomSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfcs, pszPath, dwReadWrite);
}
/// @brief Dynamic wrapper for `SHGetSetSettings` (ord=68 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHGetSetSettings = void(CBNT_WINAPI*)(void* stateStruct, std::uint32_t dwMask, std::int32_t bSet);
[[nodiscard]] inline std::expected<TFnSHGetSetSettings, LoadError> ResolveSHGetSetSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetSetSettings>(s_cache, ModuleName, "SHGetSetSettings");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHGetSetSettings(void* stateStruct, std::uint32_t dwMask, std::int32_t bSet) noexcept
{
    const auto fn = ResolveSHGetSetSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(stateStruct, dwMask, bSet);
    return {};
}
/// @brief Dynamic wrapper for `SHGetSettings` (ord=534 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHGetSettings = void(CBNT_WINAPI*)(void* psfs, std::uint32_t dwMask);
[[nodiscard]] inline std::expected<TFnSHGetSettings, LoadError> ResolveSHGetSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetSettings>(s_cache, ModuleName, "SHGetSettings");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHGetSettings(void* psfs, std::uint32_t dwMask) noexcept
{
    const auto fn = ResolveSHGetSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(psfs, dwMask);
    return {};
}
/// @brief Dynamic wrapper for `SHGetSpecialFolderLocation` (ord=535 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHGetSpecialFolderLocation = std::int32_t(CBNT_WINAPI*)(HWND hwnd, std::int32_t csidl, void* ppidl);
[[nodiscard]] inline std::expected<TFnSHGetSpecialFolderLocation, LoadError> ResolveSHGetSpecialFolderLocation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetSpecialFolderLocation>(s_cache, ModuleName, "SHGetSpecialFolderLocation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetSpecialFolderLocation(HWND hwnd, std::int32_t csidl, void* ppidl) noexcept
{
    const auto fn = ResolveSHGetSpecialFolderLocation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, csidl, ppidl);
}
/// @brief Dynamic wrapper for `SHGetSpecialFolderPathA` (ord=536 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHGetSpecialFolderPathA = std::int32_t(CBNT_WINAPI*)(HWND hwnd, char* pszPath, std::int32_t csidl, std::int32_t fCreate);
[[nodiscard]] inline std::expected<TFnSHGetSpecialFolderPathA, LoadError> ResolveSHGetSpecialFolderPathA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetSpecialFolderPathA>(s_cache, ModuleName, "SHGetSpecialFolderPathA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetSpecialFolderPathA(HWND hwnd, char* pszPath, std::int32_t csidl, std::int32_t fCreate) noexcept
{
    const auto fn = ResolveSHGetSpecialFolderPathA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszPath, csidl, fCreate);
}
/// @brief Dynamic wrapper for `SHGetSpecialFolderPathW` (ord=537 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHGetSpecialFolderPathW = std::int32_t(CBNT_WINAPI*)(HWND hwnd, wchar_t* pszPath, std::int32_t csidl, std::int32_t fCreate);
[[nodiscard]] inline std::expected<TFnSHGetSpecialFolderPathW, LoadError> ResolveSHGetSpecialFolderPathW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetSpecialFolderPathW>(s_cache, ModuleName, "SHGetSpecialFolderPathW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetSpecialFolderPathW(HWND hwnd, wchar_t* pszPath, std::int32_t csidl, std::int32_t fCreate) noexcept
{
    const auto fn = ResolveSHGetSpecialFolderPathW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszPath, csidl, fCreate);
}
/// @brief Dynamic wrapper for `SHGetStockIconInfo` (ord=538 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHGetStockIconInfo = std::int32_t(CBNT_WINAPI*)(std::uint32_t siid, std::uint32_t uFlags, void* psii);
[[nodiscard]] inline std::expected<TFnSHGetStockIconInfo, LoadError> ResolveSHGetStockIconInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetStockIconInfo>(s_cache, ModuleName, "SHGetStockIconInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetStockIconInfo(std::uint32_t siid, std::uint32_t uFlags, void* psii) noexcept
{
    const auto fn = ResolveSHGetStockIconInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(siid, uFlags, psii);
}
/// @brief Dynamic wrapper for `SHGetTemporaryPropertyForItem` (ord=539 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHGetTemporaryPropertyForItem = std::int32_t(CBNT_WINAPI*)(void* psi, const void* propkey, void* ppropvar);
[[nodiscard]] inline std::expected<TFnSHGetTemporaryPropertyForItem, LoadError> ResolveSHGetTemporaryPropertyForItem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetTemporaryPropertyForItem>(s_cache, ModuleName, "SHGetTemporaryPropertyForItem");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetTemporaryPropertyForItem(void* psi, const void* propkey, void* ppropvar) noexcept
{
    const auto fn = ResolveSHGetTemporaryPropertyForItem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psi, propkey, ppropvar);
}
/// @brief Dynamic wrapper for `SHGetUnreadMailCountW` (ord=540 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHGetUnreadMailCountW = std::int32_t(CBNT_WINAPI*)(HKEY hKeyUser, const wchar_t* pszMailAddress, std::uint32_t* pdwCount, FILETIME* pFileTime, wchar_t* pszShellExecuteCommand, std::int32_t cchShellExecuteCommand);
[[nodiscard]] inline std::expected<TFnSHGetUnreadMailCountW, LoadError> ResolveSHGetUnreadMailCountW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetUnreadMailCountW>(s_cache, ModuleName, "SHGetUnreadMailCountW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetUnreadMailCountW(HKEY hKeyUser, const wchar_t* pszMailAddress, std::uint32_t* pdwCount, FILETIME* pFileTime, wchar_t* pszShellExecuteCommand, std::int32_t cchShellExecuteCommand) noexcept
{
    const auto fn = ResolveSHGetUnreadMailCountW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKeyUser, pszMailAddress, pdwCount, pFileTime, pszShellExecuteCommand, cchShellExecuteCommand);
}
/// @brief Dynamic wrapper for `SHHandleUpdateImage` (ord=193 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHHandleUpdateImage = std::int32_t(CBNT_WINAPI*)(const void* pidlExtra);
[[nodiscard]] inline std::expected<TFnSHHandleUpdateImage, LoadError> ResolveSHHandleUpdateImage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHHandleUpdateImage>(s_cache, ModuleName, "SHHandleUpdateImage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHHandleUpdateImage(const void* pidlExtra) noexcept
{
    const auto fn = ResolveSHHandleUpdateImage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidlExtra);
}
/// @brief Dynamic wrapper for `SHHelpShortcuts_RunDLL` (ord=228 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnSHHelpShortcuts_RunDLL = void(CBNT_WINAPI*)(void* context, void* context2, const char* text, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSHHelpShortcuts_RunDLL, LoadError> ResolveSHHelpShortcuts_RunDLL() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHHelpShortcuts_RunDLL>(s_cache, ModuleName, "SHHelpShortcuts_RunDLL");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHHelpShortcuts_RunDLL(void* context, void* context2, const char* text, std::int32_t value) noexcept
{
    const auto fn = ResolveSHHelpShortcuts_RunDLL();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, context2, text, value);
    return {};
}
/// @brief Dynamic wrapper for `SHHelpShortcuts_RunDLLA` (ord=229 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnSHHelpShortcuts_RunDLLA = void(CBNT_WINAPI*)(void* context, void* context2, const char* text, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSHHelpShortcuts_RunDLLA, LoadError> ResolveSHHelpShortcuts_RunDLLA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHHelpShortcuts_RunDLLA>(s_cache, ModuleName, "SHHelpShortcuts_RunDLLA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHHelpShortcuts_RunDLLA(void* context, void* context2, const char* text, std::int32_t value) noexcept
{
    const auto fn = ResolveSHHelpShortcuts_RunDLLA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, context2, text, value);
    return {};
}
/// @brief Dynamic wrapper for `SHHelpShortcuts_RunDLLW` (ord=238 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=16B).
using TFnSHHelpShortcuts_RunDLLW = void(CBNT_WINAPI*)(void* context, void* context2, const std::uint16_t* inputWords, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSHHelpShortcuts_RunDLLW, LoadError> ResolveSHHelpShortcuts_RunDLLW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHHelpShortcuts_RunDLLW>(s_cache, ModuleName, "SHHelpShortcuts_RunDLLW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHHelpShortcuts_RunDLLW(void* context, void* context2, const std::uint16_t* inputWords, std::int32_t value) noexcept
{
    const auto fn = ResolveSHHelpShortcuts_RunDLLW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, context2, inputWords, value);
    return {};
}
/// @brief Dynamic wrapper for `SHILCreateFromPath` (ord=28 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHILCreateFromPath = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath, void* ppidl, std::uint32_t* rgfInOut);
[[nodiscard]] inline std::expected<TFnSHILCreateFromPath, LoadError> ResolveSHILCreateFromPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHILCreateFromPath>(s_cache, ModuleName, "SHILCreateFromPath");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHILCreateFromPath(const wchar_t* pszPath, void* ppidl, std::uint32_t* rgfInOut) noexcept
{
    const auto fn = ResolveSHILCreateFromPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, ppidl, rgfInOut);
}
/// @brief Dynamic wrapper for `SHInvokePrinterCommandA` (ord=541 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHInvokePrinterCommandA = std::int32_t(CBNT_WINAPI*)(HWND hwnd, std::uint32_t uAction, const char* buf1, const char* buf2, std::int32_t fModal);
[[nodiscard]] inline std::expected<TFnSHInvokePrinterCommandA, LoadError> ResolveSHInvokePrinterCommandA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHInvokePrinterCommandA>(s_cache, ModuleName, "SHInvokePrinterCommandA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHInvokePrinterCommandA(HWND hwnd, std::uint32_t uAction, const char* buf1, const char* buf2, std::int32_t fModal) noexcept
{
    const auto fn = ResolveSHInvokePrinterCommandA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, uAction, buf1, buf2, fModal);
}
/// @brief Dynamic wrapper for `SHInvokePrinterCommandW` (ord=542 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHInvokePrinterCommandW = std::int32_t(CBNT_WINAPI*)(HWND hwnd, std::uint32_t uAction, const wchar_t* buf1, const wchar_t* buf2, std::int32_t fModal);
[[nodiscard]] inline std::expected<TFnSHInvokePrinterCommandW, LoadError> ResolveSHInvokePrinterCommandW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHInvokePrinterCommandW>(s_cache, ModuleName, "SHInvokePrinterCommandW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHInvokePrinterCommandW(HWND hwnd, std::uint32_t uAction, const wchar_t* buf1, const wchar_t* buf2, std::int32_t fModal) noexcept
{
    const auto fn = ResolveSHInvokePrinterCommandW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, uAction, buf1, buf2, fModal);
}
/// @brief Dynamic wrapper for `SHIsFileAvailableOffline` (ord=543 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHIsFileAvailableOffline = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwszPath, std::uint32_t* pdwStatus);
[[nodiscard]] inline std::expected<TFnSHIsFileAvailableOffline, LoadError> ResolveSHIsFileAvailableOffline() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHIsFileAvailableOffline>(s_cache, ModuleName, "SHIsFileAvailableOffline");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHIsFileAvailableOffline(const wchar_t* pwszPath, std::uint32_t* pdwStatus) noexcept
{
    const auto fn = ResolveSHIsFileAvailableOffline();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszPath, pdwStatus);
}
/// @brief Dynamic wrapper for `SHLimitInputEdit` (ord=747 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHLimitInputEdit = std::int32_t(CBNT_WINAPI*)(HWND hwndEdit, void* psf);
[[nodiscard]] inline std::expected<TFnSHLimitInputEdit, LoadError> ResolveSHLimitInputEdit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHLimitInputEdit>(s_cache, ModuleName, "SHLimitInputEdit");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHLimitInputEdit(HWND hwndEdit, void* psf) noexcept
{
    const auto fn = ResolveSHLimitInputEdit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwndEdit, psf);
}
/// @brief Dynamic wrapper for `SHLoadInProc` (ord=544 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHLoadInProc = std::int32_t(CBNT_WINAPI*)(const GUID* rclsid);
[[nodiscard]] inline std::expected<TFnSHLoadInProc, LoadError> ResolveSHLoadInProc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHLoadInProc>(s_cache, ModuleName, "SHLoadInProc");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHLoadInProc(const GUID* rclsid) noexcept
{
    const auto fn = ResolveSHLoadInProc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid);
}
/// @brief Dynamic wrapper for `SHLoadNonloadedIconOverlayIdentifiers` (ord=545 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnSHLoadNonloadedIconOverlayIdentifiers = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSHLoadNonloadedIconOverlayIdentifiers, LoadError> ResolveSHLoadNonloadedIconOverlayIdentifiers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHLoadNonloadedIconOverlayIdentifiers>(s_cache, ModuleName, "SHLoadNonloadedIconOverlayIdentifiers");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHLoadNonloadedIconOverlayIdentifiers() noexcept
{
    const auto fn = ResolveSHLoadNonloadedIconOverlayIdentifiers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `SHMapPIDLToSystemImageListIndex` (ord=77 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHMapPIDLToSystemImageListIndex = std::int32_t(CBNT_WINAPI*)(void* pshf, const void* pidl, std::int32_t* piIndexSel);
[[nodiscard]] inline std::expected<TFnSHMapPIDLToSystemImageListIndex, LoadError> ResolveSHMapPIDLToSystemImageListIndex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHMapPIDLToSystemImageListIndex>(s_cache, ModuleName, "SHMapPIDLToSystemImageListIndex");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHMapPIDLToSystemImageListIndex(void* pshf, const void* pidl, std::int32_t* piIndexSel) noexcept
{
    const auto fn = ResolveSHMapPIDLToSystemImageListIndex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pshf, pidl, piIndexSel);
}
/// @brief Dynamic wrapper for `SHMultiFileProperties` (ord=716 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHMultiFileProperties = std::int32_t(CBNT_WINAPI*)(void* pdtobj, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHMultiFileProperties, LoadError> ResolveSHMultiFileProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHMultiFileProperties>(s_cache, ModuleName, "SHMultiFileProperties");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHMultiFileProperties(void* pdtobj, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHMultiFileProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdtobj, dwFlags);
}
/// @brief Dynamic wrapper for `SHObjectProperties` (ord=178 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHObjectProperties = std::int32_t(CBNT_WINAPI*)(HWND hwnd, std::uint32_t shopObjectType, const wchar_t* pszObjectName, const wchar_t* pszPropertyPage);
[[nodiscard]] inline std::expected<TFnSHObjectProperties, LoadError> ResolveSHObjectProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHObjectProperties>(s_cache, ModuleName, "SHObjectProperties");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHObjectProperties(HWND hwnd, std::uint32_t shopObjectType, const wchar_t* pszObjectName, const wchar_t* pszPropertyPage) noexcept
{
    const auto fn = ResolveSHObjectProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, shopObjectType, pszObjectName, pszPropertyPage);
}
/// @brief Dynamic wrapper for `SHOpenFolderAndSelectItems` (ord=546 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHOpenFolderAndSelectItems = std::int32_t(CBNT_WINAPI*)(const void* pidlFolder, std::uint32_t cidl, const void* apidl, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHOpenFolderAndSelectItems, LoadError> ResolveSHOpenFolderAndSelectItems() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHOpenFolderAndSelectItems>(s_cache, ModuleName, "SHOpenFolderAndSelectItems");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHOpenFolderAndSelectItems(const void* pidlFolder, std::uint32_t cidl, const void* apidl, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHOpenFolderAndSelectItems();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidlFolder, cidl, apidl, dwFlags);
}
/// @brief Dynamic wrapper for `SHOpenOrGetFolderView` (ord=547 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHOpenOrGetFolderView = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, void* pidl, const void* riid, void** ppvOut);
[[nodiscard]] inline std::expected<TFnSHOpenOrGetFolderView, LoadError> ResolveSHOpenOrGetFolderView() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHOpenOrGetFolderView>(s_cache, ModuleName, "SHOpenOrGetFolderView");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHOpenOrGetFolderView(std::uint32_t flags, void* pidl, const void* riid, void** ppvOut) noexcept
{
    const auto fn = ResolveSHOpenOrGetFolderView();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, pidl, riid, ppvOut);
}
/// @brief Dynamic wrapper for `SHOpenPropSheetW` (ord=80 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnSHOpenPropSheetW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszCaption, HKEY* ahkeys, std::uint32_t ckeys, const GUID* pclsidDefault, void* pdtobj, void* psb, const wchar_t* pStartPage);
[[nodiscard]] inline std::expected<TFnSHOpenPropSheetW, LoadError> ResolveSHOpenPropSheetW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHOpenPropSheetW>(s_cache, ModuleName, "SHOpenPropSheetW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHOpenPropSheetW(const wchar_t* pszCaption, HKEY* ahkeys, std::uint32_t ckeys, const GUID* pclsidDefault, void* pdtobj, void* psb, const wchar_t* pStartPage) noexcept
{
    const auto fn = ResolveSHOpenPropSheetW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszCaption, ahkeys, ckeys, pclsidDefault, pdtobj, psb, pStartPage);
}
/// @brief Dynamic wrapper for `SHOpenWithDialog` (ord=548 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHOpenWithDialog = std::int32_t(CBNT_WINAPI*)(HWND hwndParent, const void* poainfo);
[[nodiscard]] inline std::expected<TFnSHOpenWithDialog, LoadError> ResolveSHOpenWithDialog() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHOpenWithDialog>(s_cache, ModuleName, "SHOpenWithDialog");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHOpenWithDialog(HWND hwndParent, const void* poainfo) noexcept
{
    const auto fn = ResolveSHOpenWithDialog();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwndParent, poainfo);
}
/// @brief Dynamic wrapper for `SHParseDisplayName` (ord=549 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHParseDisplayName = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszName, void* pbc, void* ppidl, std::uint32_t sfgaoIn, std::uint32_t* psfgaoOut);
[[nodiscard]] inline std::expected<TFnSHParseDisplayName, LoadError> ResolveSHParseDisplayName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHParseDisplayName>(s_cache, ModuleName, "SHParseDisplayName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHParseDisplayName(const wchar_t* pszName, void* pbc, void* ppidl, std::uint32_t sfgaoIn, std::uint32_t* psfgaoOut) noexcept
{
    const auto fn = ResolveSHParseDisplayName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszName, pbc, ppidl, sfgaoIn, psfgaoOut);
}
/// @brief Dynamic wrapper for `SHPathPrepareForWriteA` (ord=550 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHPathPrepareForWriteA = std::int32_t(CBNT_WINAPI*)(HWND hwnd, void* punkEnableModless, const char* pszPath, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHPathPrepareForWriteA, LoadError> ResolveSHPathPrepareForWriteA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHPathPrepareForWriteA>(s_cache, ModuleName, "SHPathPrepareForWriteA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHPathPrepareForWriteA(HWND hwnd, void* punkEnableModless, const char* pszPath, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHPathPrepareForWriteA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, punkEnableModless, pszPath, dwFlags);
}
/// @brief Dynamic wrapper for `SHPathPrepareForWriteW` (ord=551 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHPathPrepareForWriteW = std::int32_t(CBNT_WINAPI*)(HWND hwnd, void* punkEnableModless, const wchar_t* pszPath, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHPathPrepareForWriteW, LoadError> ResolveSHPathPrepareForWriteW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHPathPrepareForWriteW>(s_cache, ModuleName, "SHPathPrepareForWriteW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHPathPrepareForWriteW(HWND hwnd, void* punkEnableModless, const wchar_t* pszPath, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHPathPrepareForWriteW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, punkEnableModless, pszPath, dwFlags);
}
/// @brief Dynamic wrapper for `SHPropStgCreate` (ord=685 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnSHPropStgCreate = std::int32_t(CBNT_WINAPI*)(void* psstg, const void* fmtid, const GUID* pclsid, std::uint32_t grfFlags, std::uint32_t grfMode, std::uint32_t dwDisposition, void** ppstg, std::uint32_t* puCodePage);
[[nodiscard]] inline std::expected<TFnSHPropStgCreate, LoadError> ResolveSHPropStgCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHPropStgCreate>(s_cache, ModuleName, "SHPropStgCreate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHPropStgCreate(void* psstg, const void* fmtid, const GUID* pclsid, std::uint32_t grfFlags, std::uint32_t grfMode, std::uint32_t dwDisposition, void** ppstg, std::uint32_t* puCodePage) noexcept
{
    const auto fn = ResolveSHPropStgCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psstg, fmtid, pclsid, grfFlags, grfMode, dwDisposition, ppstg, puCodePage);
}
/// @brief Dynamic wrapper for `SHPropStgReadMultiple` (ord=688 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHPropStgReadMultiple = std::int32_t(CBNT_WINAPI*)(void* pps, std::uint32_t uCodePage, std::uint32_t cpspec, const void* rgpspec, void* rgvar);
[[nodiscard]] inline std::expected<TFnSHPropStgReadMultiple, LoadError> ResolveSHPropStgReadMultiple() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHPropStgReadMultiple>(s_cache, ModuleName, "SHPropStgReadMultiple");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHPropStgReadMultiple(void* pps, std::uint32_t uCodePage, std::uint32_t cpspec, const void* rgpspec, void* rgvar) noexcept
{
    const auto fn = ResolveSHPropStgReadMultiple();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pps, uCodePage, cpspec, rgpspec, rgvar);
}
/// @brief Dynamic wrapper for `SHPropStgWriteMultiple` (ord=689 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHPropStgWriteMultiple = std::int32_t(CBNT_WINAPI*)(void* pps, std::uint32_t* puCodePage, std::uint32_t cpspec, const void* rgpspec, void* rgvar, std::uint32_t propidNameFirst);
[[nodiscard]] inline std::expected<TFnSHPropStgWriteMultiple, LoadError> ResolveSHPropStgWriteMultiple() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHPropStgWriteMultiple>(s_cache, ModuleName, "SHPropStgWriteMultiple");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHPropStgWriteMultiple(void* pps, std::uint32_t* puCodePage, std::uint32_t cpspec, const void* rgpspec, void* rgvar, std::uint32_t propidNameFirst) noexcept
{
    const auto fn = ResolveSHPropStgWriteMultiple();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pps, puCodePage, cpspec, rgpspec, rgvar, propidNameFirst);
}
/// @brief Dynamic wrapper for `SHQueryRecycleBinA` (ord=552 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHQueryRecycleBinA = std::int32_t(CBNT_WINAPI*)(const char* pszRootPath, void* pSHQueryRBInfo);
[[nodiscard]] inline std::expected<TFnSHQueryRecycleBinA, LoadError> ResolveSHQueryRecycleBinA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHQueryRecycleBinA>(s_cache, ModuleName, "SHQueryRecycleBinA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHQueryRecycleBinA(const char* pszRootPath, void* pSHQueryRBInfo) noexcept
{
    const auto fn = ResolveSHQueryRecycleBinA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszRootPath, pSHQueryRBInfo);
}
/// @brief Dynamic wrapper for `SHQueryRecycleBinW` (ord=553 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHQueryRecycleBinW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszRootPath, void* pSHQueryRBInfo);
[[nodiscard]] inline std::expected<TFnSHQueryRecycleBinW, LoadError> ResolveSHQueryRecycleBinW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHQueryRecycleBinW>(s_cache, ModuleName, "SHQueryRecycleBinW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHQueryRecycleBinW(const wchar_t* pszRootPath, void* pSHQueryRBInfo) noexcept
{
    const auto fn = ResolveSHQueryRecycleBinW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszRootPath, pSHQueryRBInfo);
}
/// @brief Dynamic wrapper for `SHQueryUserNotificationState` (ord=554 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHQueryUserNotificationState = std::int32_t(CBNT_WINAPI*)(void* pquns);
[[nodiscard]] inline std::expected<TFnSHQueryUserNotificationState, LoadError> ResolveSHQueryUserNotificationState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHQueryUserNotificationState>(s_cache, ModuleName, "SHQueryUserNotificationState");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHQueryUserNotificationState(void* pquns) noexcept
{
    const auto fn = ResolveSHQueryUserNotificationState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pquns);
}
/// @brief Dynamic wrapper for `SHRemoveLocalizedName` (ord=555 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHRemoveLocalizedName = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnSHRemoveLocalizedName, LoadError> ResolveSHRemoveLocalizedName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRemoveLocalizedName>(s_cache, ModuleName, "SHRemoveLocalizedName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRemoveLocalizedName(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveSHRemoveLocalizedName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `SHReplaceFromPropSheetExtArray` (ord=170 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHReplaceFromPropSheetExtArray = std::uint32_t(CBNT_WINAPI*)(void* hpsxa, std::uint32_t uPageID, void* replaceWith, std::intptr_t lParam);
[[nodiscard]] inline std::expected<TFnSHReplaceFromPropSheetExtArray, LoadError> ResolveSHReplaceFromPropSheetExtArray() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHReplaceFromPropSheetExtArray>(s_cache, ModuleName, "SHReplaceFromPropSheetExtArray");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSHReplaceFromPropSheetExtArray(void* hpsxa, std::uint32_t uPageID, void* replaceWith, std::intptr_t lParam) noexcept
{
    const auto fn = ResolveSHReplaceFromPropSheetExtArray();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hpsxa, uPageID, replaceWith, lParam);
}
/// @brief Dynamic wrapper for `SHResolveLibrary` (ord=556 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHResolveLibrary = std::int32_t(CBNT_WINAPI*)(void* psiLibrary);
[[nodiscard]] inline std::expected<TFnSHResolveLibrary, LoadError> ResolveSHResolveLibrary() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHResolveLibrary>(s_cache, ModuleName, "SHResolveLibrary");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHResolveLibrary(void* psiLibrary) noexcept
{
    const auto fn = ResolveSHResolveLibrary();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psiLibrary);
}
/// @brief Dynamic wrapper for `SHRestricted` (ord=100 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHRestricted = std::uint32_t(CBNT_WINAPI*)(std::uint32_t rest);
[[nodiscard]] inline std::expected<TFnSHRestricted, LoadError> ResolveSHRestricted() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRestricted>(s_cache, ModuleName, "SHRestricted");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSHRestricted(std::uint32_t rest) noexcept
{
    const auto fn = ResolveSHRestricted();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rest);
}
/// @brief Dynamic wrapper for `SHSetDefaultProperties` (ord=557 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHSetDefaultProperties = std::int32_t(CBNT_WINAPI*)(HWND hwnd, void* psi, std::uint32_t dwFileOpFlags, void* pfops);
[[nodiscard]] inline std::expected<TFnSHSetDefaultProperties, LoadError> ResolveSHSetDefaultProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHSetDefaultProperties>(s_cache, ModuleName, "SHSetDefaultProperties");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHSetDefaultProperties(HWND hwnd, void* psi, std::uint32_t dwFileOpFlags, void* pfops) noexcept
{
    const auto fn = ResolveSHSetDefaultProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, psi, dwFileOpFlags, pfops);
}
/// @brief Dynamic wrapper for `SHSetFolderPathA` (ord=231 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHSetFolderPathA = std::int32_t(CBNT_WINAPI*)(std::int32_t csidl, HANDLE hToken, std::uint32_t dwFlags, const char* pszPath);
[[nodiscard]] inline std::expected<TFnSHSetFolderPathA, LoadError> ResolveSHSetFolderPathA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHSetFolderPathA>(s_cache, ModuleName, "SHSetFolderPathA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHSetFolderPathA(std::int32_t csidl, HANDLE hToken, std::uint32_t dwFlags, const char* pszPath) noexcept
{
    const auto fn = ResolveSHSetFolderPathA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(csidl, hToken, dwFlags, pszPath);
}
/// @brief Dynamic wrapper for `SHSetFolderPathW` (ord=232 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHSetFolderPathW = std::int32_t(CBNT_WINAPI*)(std::int32_t csidl, HANDLE hToken, std::uint32_t dwFlags, const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnSHSetFolderPathW, LoadError> ResolveSHSetFolderPathW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHSetFolderPathW>(s_cache, ModuleName, "SHSetFolderPathW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHSetFolderPathW(std::int32_t csidl, HANDLE hToken, std::uint32_t dwFlags, const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveSHSetFolderPathW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(csidl, hToken, dwFlags, pszPath);
}
/// @brief Dynamic wrapper for `SHSetInstanceExplorer` (ord=176 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHSetInstanceExplorer = void(CBNT_WINAPI*)(void* punk);
[[nodiscard]] inline std::expected<TFnSHSetInstanceExplorer, LoadError> ResolveSHSetInstanceExplorer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHSetInstanceExplorer>(s_cache, ModuleName, "SHSetInstanceExplorer");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHSetInstanceExplorer(void* punk) noexcept
{
    const auto fn = ResolveSHSetInstanceExplorer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(punk);
    return {};
}
/// @brief Dynamic wrapper for `SHSetKnownFolderPath` (ord=558 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHSetKnownFolderPath = std::int32_t(CBNT_WINAPI*)(const void* rfid, std::uint32_t dwFlags, HANDLE hToken, const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnSHSetKnownFolderPath, LoadError> ResolveSHSetKnownFolderPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHSetKnownFolderPath>(s_cache, ModuleName, "SHSetKnownFolderPath");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHSetKnownFolderPath(const void* rfid, std::uint32_t dwFlags, HANDLE hToken, const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveSHSetKnownFolderPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rfid, dwFlags, hToken, pszPath);
}
/// @brief Dynamic wrapper for `SHSetLocalizedName` (ord=559 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHSetLocalizedName = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath, const wchar_t* pszResModule, std::int32_t idsRes);
[[nodiscard]] inline std::expected<TFnSHSetLocalizedName, LoadError> ResolveSHSetLocalizedName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHSetLocalizedName>(s_cache, ModuleName, "SHSetLocalizedName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHSetLocalizedName(const wchar_t* pszPath, const wchar_t* pszResModule, std::int32_t idsRes) noexcept
{
    const auto fn = ResolveSHSetLocalizedName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszResModule, idsRes);
}
/// @brief Dynamic wrapper for `SHSetTemporaryPropertyForItem` (ord=560 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHSetTemporaryPropertyForItem = std::int32_t(CBNT_WINAPI*)(void* psi, const void* propkey, const void* propvar);
[[nodiscard]] inline std::expected<TFnSHSetTemporaryPropertyForItem, LoadError> ResolveSHSetTemporaryPropertyForItem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHSetTemporaryPropertyForItem>(s_cache, ModuleName, "SHSetTemporaryPropertyForItem");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHSetTemporaryPropertyForItem(void* psi, const void* propkey, const void* propvar) noexcept
{
    const auto fn = ResolveSHSetTemporaryPropertyForItem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psi, propkey, propvar);
}
/// @brief Dynamic wrapper for `SHSetUnreadMailCountW` (ord=561 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHSetUnreadMailCountW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszMailAddress, std::uint32_t dwCount, const wchar_t* pszShellExecuteCommand);
[[nodiscard]] inline std::expected<TFnSHSetUnreadMailCountW, LoadError> ResolveSHSetUnreadMailCountW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHSetUnreadMailCountW>(s_cache, ModuleName, "SHSetUnreadMailCountW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHSetUnreadMailCountW(const wchar_t* pszMailAddress, std::uint32_t dwCount, const wchar_t* pszShellExecuteCommand) noexcept
{
    const auto fn = ResolveSHSetUnreadMailCountW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszMailAddress, dwCount, pszShellExecuteCommand);
}
/// @brief Dynamic wrapper for `SHShellFolderView_Message` (ord=73 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHShellFolderView_Message = std::intptr_t(CBNT_WINAPI*)(HWND hwndMain, std::uint32_t uMsg, std::intptr_t lParam);
[[nodiscard]] inline std::expected<TFnSHShellFolderView_Message, LoadError> ResolveSHShellFolderView_Message() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHShellFolderView_Message>(s_cache, ModuleName, "SHShellFolderView_Message");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeSHShellFolderView_Message(HWND hwndMain, std::uint32_t uMsg, std::intptr_t lParam) noexcept
{
    const auto fn = ResolveSHShellFolderView_Message();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwndMain, uMsg, lParam);
}
/// @brief Official Win11 SDK um/ShObjIdl_core.h SHShowManageLibraryUI (20B stdcall). (ord=562 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnSHShowManageLibraryUI = std::int32_t(CBNT_WINAPI*)(void* library, HWND ownerWindow, const wchar_t* title, const wchar_t* instruction, std::uint32_t options);
[[nodiscard]] inline std::expected<TFnSHShowManageLibraryUI, LoadError> ResolveSHShowManageLibraryUI() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHShowManageLibraryUI>(s_cache, ModuleName, "SHShowManageLibraryUI");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHShowManageLibraryUI(void* library, HWND ownerWindow, const wchar_t* title, const wchar_t* instruction, std::uint32_t options) noexcept
{
    const auto fn = ResolveSHShowManageLibraryUI();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(library, ownerWindow, title, instruction, options);
}
/// @brief Dynamic wrapper for `SHSimpleIDListFromPath` (ord=162 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHSimpleIDListFromPath = void*(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnSHSimpleIDListFromPath, LoadError> ResolveSHSimpleIDListFromPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHSimpleIDListFromPath>(s_cache, ModuleName, "SHSimpleIDListFromPath");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHSimpleIDListFromPath(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveSHSimpleIDListFromPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `SHStartNetConnectionDialogW` (ord=14 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHStartNetConnectionDialogW = std::int32_t(CBNT_WINAPI*)(HWND hwnd, const wchar_t* pszRemoteName, std::uint32_t dwType);
[[nodiscard]] inline std::expected<TFnSHStartNetConnectionDialogW, LoadError> ResolveSHStartNetConnectionDialogW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHStartNetConnectionDialogW>(s_cache, ModuleName, "SHStartNetConnectionDialogW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHStartNetConnectionDialogW(HWND hwnd, const wchar_t* pszRemoteName, std::uint32_t dwType) noexcept
{
    const auto fn = ResolveSHStartNetConnectionDialogW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszRemoteName, dwType);
}
/// @brief Dynamic wrapper for `SHTestTokenMembership` (ord=245 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHTestTokenMembership = std::int32_t(CBNT_WINAPI*)(HANDLE hToken, std::uint32_t ulRID);
[[nodiscard]] inline std::expected<TFnSHTestTokenMembership, LoadError> ResolveSHTestTokenMembership() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHTestTokenMembership>(s_cache, ModuleName, "SHTestTokenMembership");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHTestTokenMembership(HANDLE hToken, std::uint32_t ulRID) noexcept
{
    const auto fn = ResolveSHTestTokenMembership();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hToken, ulRID);
}
/// @brief Dynamic wrapper for `SHUpdateImageA` (ord=191 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHUpdateImageA = void(CBNT_WINAPI*)(const char* pszHashItem, std::int32_t iIndex, std::uint32_t uFlags, std::int32_t iImageIndex);
[[nodiscard]] inline std::expected<TFnSHUpdateImageA, LoadError> ResolveSHUpdateImageA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHUpdateImageA>(s_cache, ModuleName, "SHUpdateImageA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHUpdateImageA(const char* pszHashItem, std::int32_t iIndex, std::uint32_t uFlags, std::int32_t iImageIndex) noexcept
{
    const auto fn = ResolveSHUpdateImageA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszHashItem, iIndex, uFlags, iImageIndex);
    return {};
}
/// @brief Dynamic wrapper for `SHUpdateImageW` (ord=192 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHUpdateImageW = void(CBNT_WINAPI*)(const wchar_t* pszHashItem, std::int32_t iIndex, std::uint32_t uFlags, std::int32_t iImageIndex);
[[nodiscard]] inline std::expected<TFnSHUpdateImageW, LoadError> ResolveSHUpdateImageW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHUpdateImageW>(s_cache, ModuleName, "SHUpdateImageW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSHUpdateImageW(const wchar_t* pszHashItem, std::int32_t iIndex, std::uint32_t uFlags, std::int32_t iImageIndex) noexcept
{
    const auto fn = ResolveSHUpdateImageW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszHashItem, iIndex, uFlags, iImageIndex);
    return {};
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=563 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnSHUpdateRecycleBinIcon = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSHUpdateRecycleBinIcon, LoadError> ResolveSHUpdateRecycleBinIcon() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHUpdateRecycleBinIcon>(s_cache, ModuleName, "SHUpdateRecycleBinIcon");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSHUpdateRecycleBinIcon() noexcept
{
    const auto fn = ResolveSHUpdateRecycleBinIcon();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `SHValidateUNC` (ord=173 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHValidateUNC = std::int32_t(CBNT_WINAPI*)(HWND hwndOwner, wchar_t* pszFile, std::uint32_t fConnect);
[[nodiscard]] inline std::expected<TFnSHValidateUNC, LoadError> ResolveSHValidateUNC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHValidateUNC>(s_cache, ModuleName, "SHValidateUNC");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHValidateUNC(HWND hwndOwner, wchar_t* pszFile, std::uint32_t fConnect) noexcept
{
    const auto fn = ResolveSHValidateUNC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwndOwner, pszFile, fConnect);
}
/// @brief Dynamic wrapper for `SetCurrentProcessExplicitAppUserModelID` (ord=564 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSetCurrentProcessExplicitAppUserModelID = std::int32_t(CBNT_WINAPI*)(const wchar_t* appID);
[[nodiscard]] inline std::expected<TFnSetCurrentProcessExplicitAppUserModelID, LoadError> ResolveSetCurrentProcessExplicitAppUserModelID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetCurrentProcessExplicitAppUserModelID>(s_cache, ModuleName, "SetCurrentProcessExplicitAppUserModelID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetCurrentProcessExplicitAppUserModelID(const wchar_t* appID) noexcept
{
    const auto fn = ResolveSetCurrentProcessExplicitAppUserModelID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(appID);
}
/// @brief Dynamic wrapper for `SheChangeDirA` (ord=565 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSheChangeDirA = std::uint32_t(CBNT_WINAPI*)(const char* multiByteStr);
[[nodiscard]] inline std::expected<TFnSheChangeDirA, LoadError> ResolveSheChangeDirA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSheChangeDirA>(s_cache, ModuleName, "SheChangeDirA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSheChangeDirA(const char* multiByteStr) noexcept
{
    const auto fn = ResolveSheChangeDirA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(multiByteStr);
}
/// @brief Dynamic wrapper for `SheChangeDirExW` (ord=566 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSheChangeDirExW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszSrc);
[[nodiscard]] inline std::expected<TFnSheChangeDirExW, LoadError> ResolveSheChangeDirExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSheChangeDirExW>(s_cache, ModuleName, "SheChangeDirExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSheChangeDirExW(const wchar_t* pszSrc) noexcept
{
    const auto fn = ResolveSheChangeDirExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSrc);
}
/// @brief Dynamic wrapper for `SheGetDirA` (ord=567 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSheGetDirA = std::int32_t(CBNT_WINAPI*)(std::int32_t value, char* multiByteStr);
[[nodiscard]] inline std::expected<TFnSheGetDirA, LoadError> ResolveSheGetDirA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSheGetDirA>(s_cache, ModuleName, "SheGetDirA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSheGetDirA(std::int32_t value, char* multiByteStr) noexcept
{
    const auto fn = ResolveSheGetDirA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, multiByteStr);
}
/// @brief Dynamic wrapper for `SheSetCurDrive` (ord=568 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSheSetCurDrive = std::uint32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnSheSetCurDrive, LoadError> ResolveSheSetCurDrive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSheSetCurDrive>(s_cache, ModuleName, "SheSetCurDrive");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSheSetCurDrive(std::int32_t value) noexcept
{
    const auto fn = ResolveSheSetCurDrive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Dynamic wrapper for `ShellAboutA` (ord=569 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnShellAboutA = std::int32_t(CBNT_WINAPI*)(HWND hWnd, const char* szApp, const char* szOtherStuff, HICON hIcon);
[[nodiscard]] inline std::expected<TFnShellAboutA, LoadError> ResolveShellAboutA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShellAboutA>(s_cache, ModuleName, "ShellAboutA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShellAboutA(HWND hWnd, const char* szApp, const char* szOtherStuff, HICON hIcon) noexcept
{
    const auto fn = ResolveShellAboutA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, szApp, szOtherStuff, hIcon);
}
/// @brief Dynamic wrapper for `ShellAboutW` (ord=570 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnShellAboutW = std::int32_t(CBNT_WINAPI*)(HWND hWnd, const wchar_t* szApp, const wchar_t* szOtherStuff, HICON hIcon);
[[nodiscard]] inline std::expected<TFnShellAboutW, LoadError> ResolveShellAboutW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShellAboutW>(s_cache, ModuleName, "ShellAboutW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShellAboutW(HWND hWnd, const wchar_t* szApp, const wchar_t* szOtherStuff, HICON hIcon) noexcept
{
    const auto fn = ResolveShellAboutW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, szApp, szOtherStuff, hIcon);
}
/// @brief Dynamic wrapper for `ShellExec_RunDLL` (ord=571 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnShellExec_RunDLL = void(CBNT_WINAPI*)(HWND window, std::uintptr_t contextValue, const char* text, std::int32_t value);
[[nodiscard]] inline std::expected<TFnShellExec_RunDLL, LoadError> ResolveShellExec_RunDLL() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShellExec_RunDLL>(s_cache, ModuleName, "ShellExec_RunDLL");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeShellExec_RunDLL(HWND window, std::uintptr_t contextValue, const char* text, std::int32_t value) noexcept
{
    const auto fn = ResolveShellExec_RunDLL();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(window, contextValue, text, value);
    return {};
}
/// @brief Dynamic wrapper for `ShellExec_RunDLLA` (ord=572 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnShellExec_RunDLLA = void(CBNT_WINAPI*)(HWND window, std::uintptr_t contextValue, const char* text, std::int32_t value);
[[nodiscard]] inline std::expected<TFnShellExec_RunDLLA, LoadError> ResolveShellExec_RunDLLA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShellExec_RunDLLA>(s_cache, ModuleName, "ShellExec_RunDLLA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeShellExec_RunDLLA(HWND window, std::uintptr_t contextValue, const char* text, std::int32_t value) noexcept
{
    const auto fn = ResolveShellExec_RunDLLA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(window, contextValue, text, value);
    return {};
}
/// @brief Dynamic wrapper for `ShellExec_RunDLLW` (ord=573 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnShellExec_RunDLLW = void(CBNT_WINAPI*)(HWND window, std::uintptr_t contextValue, const std::uint16_t* inputWords, std::int32_t value);
[[nodiscard]] inline std::expected<TFnShellExec_RunDLLW, LoadError> ResolveShellExec_RunDLLW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShellExec_RunDLLW>(s_cache, ModuleName, "ShellExec_RunDLLW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeShellExec_RunDLLW(HWND window, std::uintptr_t contextValue, const std::uint16_t* inputWords, std::int32_t value) noexcept
{
    const auto fn = ResolveShellExec_RunDLLW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(window, contextValue, inputWords, value);
    return {};
}
/// @brief Dynamic wrapper for `ShellExecuteA` (ord=574 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnShellExecuteA = HINSTANCE(CBNT_WINAPI*)(HWND hwnd, const char* operation, const char* file, const char* parameters, const char* directory, std::int32_t nShowCmd);
[[nodiscard]] inline std::expected<TFnShellExecuteA, LoadError> ResolveShellExecuteA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShellExecuteA>(s_cache, ModuleName, "ShellExecuteA");
}
[[nodiscard]] inline std::expected<HINSTANCE, LoadError> InvokeShellExecuteA(HWND hwnd, const char* operation, const char* file, const char* parameters, const char* directory, std::int32_t nShowCmd) noexcept
{
    const auto fn = ResolveShellExecuteA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, operation, file, parameters, directory, nShowCmd);
}
/// @brief Dynamic wrapper for `ShellExecuteEx` (ord=575 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnShellExecuteEx = std::int32_t(CBNT_WINAPI*)(void* pExecInfo);
[[nodiscard]] inline std::expected<TFnShellExecuteEx, LoadError> ResolveShellExecuteEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShellExecuteEx>(s_cache, ModuleName, "ShellExecuteEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShellExecuteEx(void* pExecInfo) noexcept
{
    const auto fn = ResolveShellExecuteEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pExecInfo);
}
/// @brief Dynamic wrapper for `ShellExecuteExA` (ord=576 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnShellExecuteExA = std::int32_t(CBNT_WINAPI*)(void* pExecInfo);
[[nodiscard]] inline std::expected<TFnShellExecuteExA, LoadError> ResolveShellExecuteExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShellExecuteExA>(s_cache, ModuleName, "ShellExecuteExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShellExecuteExA(void* pExecInfo) noexcept
{
    const auto fn = ResolveShellExecuteExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pExecInfo);
}
/// @brief Dynamic wrapper for `ShellExecuteExW` (ord=577 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnShellExecuteExW = std::int32_t(CBNT_WINAPI*)(void* pExecInfo);
[[nodiscard]] inline std::expected<TFnShellExecuteExW, LoadError> ResolveShellExecuteExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShellExecuteExW>(s_cache, ModuleName, "ShellExecuteExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShellExecuteExW(void* pExecInfo) noexcept
{
    const auto fn = ResolveShellExecuteExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pExecInfo);
}
/// @brief Dynamic wrapper for `ShellExecuteW` (ord=578 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnShellExecuteW = HINSTANCE(CBNT_WINAPI*)(HWND hwnd, const wchar_t* operation, const wchar_t* file, const wchar_t* parameters, const wchar_t* directory, std::int32_t nShowCmd);
[[nodiscard]] inline std::expected<TFnShellExecuteW, LoadError> ResolveShellExecuteW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShellExecuteW>(s_cache, ModuleName, "ShellExecuteW");
}
[[nodiscard]] inline std::expected<HINSTANCE, LoadError> InvokeShellExecuteW(HWND hwnd, const wchar_t* operation, const wchar_t* file, const wchar_t* parameters, const wchar_t* directory, std::int32_t nShowCmd) noexcept
{
    const auto fn = ResolveShellExecuteW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, operation, file, parameters, directory, nShowCmd);
}
/// @brief Exact x86 ABI verified via shell32.lib:_ShellHookProc@12. ICF-folded constant-return/no-op stub verified by SysWOW64 ret 12 & Build 26340 body. (ord=579 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnShellHookProc = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnShellHookProc, LoadError> ResolveShellHookProc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShellHookProc>(s_cache, ModuleName, "ShellHookProc");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShellHookProc(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveShellHookProc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Forwards to `shlwapi!ShellMessageBoxA` (official Win11 SDK um/shellapi.h). (ord=183 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B | fwd=shlwapi.ShellMessageBoxA)
using TFnShellMessageBoxA = std::int32_t(__cdecl*)(HINSTANCE appInst, HWND hwnd, const char* text, const char* title, std::uint32_t style, ...);
[[nodiscard]] inline std::expected<TFnShellMessageBoxA, LoadError> ResolveShellMessageBoxA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShellMessageBoxA>(s_cache, ModuleName, "ShellMessageBoxA");
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShellMessageBoxA(HINSTANCE appInst, HWND hwnd, const char* text, const char* title, std::uint32_t style, TArgs... extraArgs) noexcept
{
    const auto fn = ResolveShellMessageBoxA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(appInst, hwnd, text, title, style, extraArgs...);
}
/// @brief Forwards to `shlwapi!ShellMessageBoxW` (official Win11 SDK um/shellapi.h). (ord=182 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B | fwd=shlwapi.ShellMessageBoxW)
using TFnShellMessageBoxW = std::int32_t(__cdecl*)(HINSTANCE appInst, HWND hwnd, const wchar_t* text, const wchar_t* title, std::uint32_t style, ...);
[[nodiscard]] inline std::expected<TFnShellMessageBoxW, LoadError> ResolveShellMessageBoxW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShellMessageBoxW>(s_cache, ModuleName, "ShellMessageBoxW");
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShellMessageBoxW(HINSTANCE appInst, HWND hwnd, const wchar_t* text, const wchar_t* title, std::uint32_t style, TArgs... extraArgs) noexcept
{
    const auto fn = ResolveShellMessageBoxW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(appInst, hwnd, text, title, style, extraArgs...);
}
/// @brief Dynamic wrapper for `Shell_GetCachedImageIndex` (ord=72 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnShell_GetCachedImageIndex = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwszIconPath, std::int32_t iIconIndex, std::uint32_t uIconFlags);
[[nodiscard]] inline std::expected<TFnShell_GetCachedImageIndex, LoadError> ResolveShell_GetCachedImageIndex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShell_GetCachedImageIndex>(s_cache, ModuleName, "Shell_GetCachedImageIndex");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShell_GetCachedImageIndex(const wchar_t* pwszIconPath, std::int32_t iIconIndex, std::uint32_t uIconFlags) noexcept
{
    const auto fn = ResolveShell_GetCachedImageIndex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszIconPath, iIconIndex, uIconFlags);
}
/// @brief Dynamic wrapper for `Shell_GetCachedImageIndexA` (ord=580 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnShell_GetCachedImageIndexA = std::int32_t(CBNT_WINAPI*)(const char* pszIconPath, std::int32_t iIconIndex, std::uint32_t uIconFlags);
[[nodiscard]] inline std::expected<TFnShell_GetCachedImageIndexA, LoadError> ResolveShell_GetCachedImageIndexA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShell_GetCachedImageIndexA>(s_cache, ModuleName, "Shell_GetCachedImageIndexA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShell_GetCachedImageIndexA(const char* pszIconPath, std::int32_t iIconIndex, std::uint32_t uIconFlags) noexcept
{
    const auto fn = ResolveShell_GetCachedImageIndexA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIconPath, iIconIndex, uIconFlags);
}
/// @brief Dynamic wrapper for `Shell_GetCachedImageIndexW` (ord=581 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnShell_GetCachedImageIndexW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszIconPath, std::int32_t iIconIndex, std::uint32_t uIconFlags);
[[nodiscard]] inline std::expected<TFnShell_GetCachedImageIndexW, LoadError> ResolveShell_GetCachedImageIndexW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShell_GetCachedImageIndexW>(s_cache, ModuleName, "Shell_GetCachedImageIndexW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShell_GetCachedImageIndexW(const wchar_t* pszIconPath, std::int32_t iIconIndex, std::uint32_t uIconFlags) noexcept
{
    const auto fn = ResolveShell_GetCachedImageIndexW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIconPath, iIconIndex, uIconFlags);
}
/// @brief Dynamic wrapper for `Shell_GetImageLists` (ord=71 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnShell_GetImageLists = std::int32_t(CBNT_WINAPI*)(void* phiml, void* phimlSmall);
[[nodiscard]] inline std::expected<TFnShell_GetImageLists, LoadError> ResolveShell_GetImageLists() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShell_GetImageLists>(s_cache, ModuleName, "Shell_GetImageLists");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShell_GetImageLists(void* phiml, void* phimlSmall) noexcept
{
    const auto fn = ResolveShell_GetImageLists();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(phiml, phimlSmall);
}
/// @brief Dynamic wrapper for `Shell_MergeMenus` (ord=67 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnShell_MergeMenus = std::uint32_t(CBNT_WINAPI*)(HMENU hmDst, HMENU hmSrc, std::uint32_t uInsert, std::uint32_t uIDAdjust, std::uint32_t uIDAdjustMax, std::uint32_t uFlags);
[[nodiscard]] inline std::expected<TFnShell_MergeMenus, LoadError> ResolveShell_MergeMenus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShell_MergeMenus>(s_cache, ModuleName, "Shell_MergeMenus");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeShell_MergeMenus(HMENU hmDst, HMENU hmSrc, std::uint32_t uInsert, std::uint32_t uIDAdjust, std::uint32_t uIDAdjustMax, std::uint32_t uFlags) noexcept
{
    const auto fn = ResolveShell_MergeMenus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hmDst, hmSrc, uInsert, uIDAdjust, uIDAdjustMax, uFlags);
}
/// @brief Dynamic wrapper for `Shell_NotifyIcon` (ord=582 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnShell_NotifyIcon = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwMessage, void* data);
[[nodiscard]] inline std::expected<TFnShell_NotifyIcon, LoadError> ResolveShell_NotifyIcon() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShell_NotifyIcon>(s_cache, ModuleName, "Shell_NotifyIcon");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShell_NotifyIcon(std::uint32_t dwMessage, void* data) noexcept
{
    const auto fn = ResolveShell_NotifyIcon();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwMessage, data);
}
/// @brief Dynamic wrapper for `Shell_NotifyIconA` (ord=583 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnShell_NotifyIconA = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwMessage, void* data);
[[nodiscard]] inline std::expected<TFnShell_NotifyIconA, LoadError> ResolveShell_NotifyIconA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShell_NotifyIconA>(s_cache, ModuleName, "Shell_NotifyIconA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShell_NotifyIconA(std::uint32_t dwMessage, void* data) noexcept
{
    const auto fn = ResolveShell_NotifyIconA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwMessage, data);
}
/// @brief Dynamic wrapper for `Shell_NotifyIconGetRect` (ord=584 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnShell_NotifyIconGetRect = std::int32_t(CBNT_WINAPI*)(const void* identifier, RECT* iconLocation);
[[nodiscard]] inline std::expected<TFnShell_NotifyIconGetRect, LoadError> ResolveShell_NotifyIconGetRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShell_NotifyIconGetRect>(s_cache, ModuleName, "Shell_NotifyIconGetRect");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShell_NotifyIconGetRect(const void* identifier, RECT* iconLocation) noexcept
{
    const auto fn = ResolveShell_NotifyIconGetRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(identifier, iconLocation);
}
/// @brief Dynamic wrapper for `Shell_NotifyIconW` (ord=585 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnShell_NotifyIconW = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwMessage, void* data);
[[nodiscard]] inline std::expected<TFnShell_NotifyIconW, LoadError> ResolveShell_NotifyIconW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShell_NotifyIconW>(s_cache, ModuleName, "Shell_NotifyIconW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShell_NotifyIconW(std::uint32_t dwMessage, void* data) noexcept
{
    const auto fn = ResolveShell_NotifyIconW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwMessage, data);
}
/// @brief Dynamic wrapper for `SignalFileOpen` (ord=103 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSignalFileOpen = std::int32_t(CBNT_WINAPI*)(const void* pidl);
[[nodiscard]] inline std::expected<TFnSignalFileOpen, LoadError> ResolveSignalFileOpen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSignalFileOpen>(s_cache, ModuleName, "SignalFileOpen");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSignalFileOpen(const void* pidl) noexcept
{
    const auto fn = ResolveSignalFileOpen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl);
}
/// @brief Dynamic wrapper for `StateRepoNewMenuCache_EnsureCacheAsync` (ord=586 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnStateRepoNewMenuCache_EnsureCacheAsync = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnStateRepoNewMenuCache_EnsureCacheAsync, LoadError> ResolveStateRepoNewMenuCache_EnsureCacheAsync() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStateRepoNewMenuCache_EnsureCacheAsync>(s_cache, ModuleName, "StateRepoNewMenuCache_EnsureCacheAsync");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStateRepoNewMenuCache_EnsureCacheAsync() noexcept
{
    const auto fn = ResolveStateRepoNewMenuCache_EnsureCacheAsync();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `StateRepoNewMenuCache_RebuildCacheAsync` (ord=587 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnStateRepoNewMenuCache_RebuildCacheAsync = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnStateRepoNewMenuCache_RebuildCacheAsync, LoadError> ResolveStateRepoNewMenuCache_RebuildCacheAsync() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStateRepoNewMenuCache_RebuildCacheAsync>(s_cache, ModuleName, "StateRepoNewMenuCache_RebuildCacheAsync");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStateRepoNewMenuCache_RebuildCacheAsync() noexcept
{
    const auto fn = ResolveStateRepoNewMenuCache_RebuildCacheAsync();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `StgMakeUniqueName` (ord=682 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnStgMakeUniqueName = std::int32_t(CBNT_WINAPI*)(void* pstgParent, const wchar_t* pszFileSpec, std::uint32_t grfMode, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnStgMakeUniqueName, LoadError> ResolveStgMakeUniqueName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStgMakeUniqueName>(s_cache, ModuleName, "StgMakeUniqueName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStgMakeUniqueName(void* pstgParent, const wchar_t* pszFileSpec, std::uint32_t grfMode, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveStgMakeUniqueName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstgParent, pszFileSpec, grfMode, riid, ppv);
}
/// @brief Dynamic wrapper for `StrChrA` (ord=588 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrChrA = const char*(CBNT_WINAPI*)(const char* pszStart, std::uint16_t wMatch);
[[nodiscard]] inline std::expected<TFnStrChrA, LoadError> ResolveStrChrA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrChrA>(s_cache, ModuleName, "StrChrA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeStrChrA(const char* pszStart, std::uint16_t wMatch) noexcept
{
    const auto fn = ResolveStrChrA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStart, wMatch);
}
/// @brief Dynamic wrapper for `StrChrIA` (ord=589 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrChrIA = const char*(CBNT_WINAPI*)(const char* pszStart, std::uint16_t wMatch);
[[nodiscard]] inline std::expected<TFnStrChrIA, LoadError> ResolveStrChrIA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrChrIA>(s_cache, ModuleName, "StrChrIA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeStrChrIA(const char* pszStart, std::uint16_t wMatch) noexcept
{
    const auto fn = ResolveStrChrIA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStart, wMatch);
}
/// @brief Dynamic wrapper for `StrChrIW` (ord=590 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrChrIW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszStart, wchar_t wMatch);
[[nodiscard]] inline std::expected<TFnStrChrIW, LoadError> ResolveStrChrIW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrChrIW>(s_cache, ModuleName, "StrChrIW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeStrChrIW(const wchar_t* pszStart, wchar_t wMatch) noexcept
{
    const auto fn = ResolveStrChrIW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStart, wMatch);
}
/// @brief Dynamic wrapper for `StrChrW` (ord=591 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrChrW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszStart, wchar_t wMatch);
[[nodiscard]] inline std::expected<TFnStrChrW, LoadError> ResolveStrChrW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrChrW>(s_cache, ModuleName, "StrChrW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeStrChrW(const wchar_t* pszStart, wchar_t wMatch) noexcept
{
    const auto fn = ResolveStrChrW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStart, wMatch);
}
/// @brief Dynamic wrapper for `StrCmpNA` (ord=592 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrCmpNA = std::int32_t(CBNT_WINAPI*)(const char* psz1, const char* psz2, std::int32_t nChar);
[[nodiscard]] inline std::expected<TFnStrCmpNA, LoadError> ResolveStrCmpNA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCmpNA>(s_cache, ModuleName, "StrCmpNA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCmpNA(const char* psz1, const char* psz2, std::int32_t nChar) noexcept
{
    const auto fn = ResolveStrCmpNA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz1, psz2, nChar);
}
/// @brief Dynamic wrapper for `StrCmpNIA` (ord=593 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrCmpNIA = std::int32_t(CBNT_WINAPI*)(const char* psz1, const char* psz2, std::int32_t nChar);
[[nodiscard]] inline std::expected<TFnStrCmpNIA, LoadError> ResolveStrCmpNIA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCmpNIA>(s_cache, ModuleName, "StrCmpNIA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCmpNIA(const char* psz1, const char* psz2, std::int32_t nChar) noexcept
{
    const auto fn = ResolveStrCmpNIA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz1, psz2, nChar);
}
/// @brief Dynamic wrapper for `StrCmpNIW` (ord=594 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrCmpNIW = std::int32_t(CBNT_WINAPI*)(const wchar_t* psz1, const wchar_t* psz2, std::int32_t nChar);
[[nodiscard]] inline std::expected<TFnStrCmpNIW, LoadError> ResolveStrCmpNIW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCmpNIW>(s_cache, ModuleName, "StrCmpNIW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCmpNIW(const wchar_t* psz1, const wchar_t* psz2, std::int32_t nChar) noexcept
{
    const auto fn = ResolveStrCmpNIW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz1, psz2, nChar);
}
/// @brief Dynamic wrapper for `StrCmpNW` (ord=595 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrCmpNW = std::int32_t(CBNT_WINAPI*)(const wchar_t* psz1, const wchar_t* psz2, std::int32_t nChar);
[[nodiscard]] inline std::expected<TFnStrCmpNW, LoadError> ResolveStrCmpNW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCmpNW>(s_cache, ModuleName, "StrCmpNW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCmpNW(const wchar_t* psz1, const wchar_t* psz2, std::int32_t nChar) noexcept
{
    const auto fn = ResolveStrCmpNW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz1, psz2, nChar);
}
/// @brief Dynamic wrapper for `StrNCmpA` (ord=596 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnStrNCmpA = std::int32_t(CBNT_WINAPI*)(char* string1, char* string2, std::int32_t value);
[[nodiscard]] inline std::expected<TFnStrNCmpA, LoadError> ResolveStrNCmpA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrNCmpA>(s_cache, ModuleName, "StrNCmpA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrNCmpA(char* string1, char* string2, std::int32_t value) noexcept
{
    const auto fn = ResolveStrNCmpA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2, value);
}
/// @brief Dynamic wrapper for `StrNCmpIA` (ord=597 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnStrNCmpIA = std::int32_t(CBNT_WINAPI*)(char* string1, char* string2, std::int32_t value);
[[nodiscard]] inline std::expected<TFnStrNCmpIA, LoadError> ResolveStrNCmpIA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrNCmpIA>(s_cache, ModuleName, "StrNCmpIA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrNCmpIA(char* string1, char* string2, std::int32_t value) noexcept
{
    const auto fn = ResolveStrNCmpIA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=598 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnStrNCmpIW = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, wchar_t* buffer2, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnStrNCmpIW, LoadError> ResolveStrNCmpIW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrNCmpIW>(s_cache, ModuleName, "StrNCmpIW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrNCmpIW(wchar_t* buffer, wchar_t* buffer2, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveStrNCmpIW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, buffer2, contextValue);
}
/// @brief Dynamic wrapper for `StrNCmpW` (ord=599 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnStrNCmpW = std::uintptr_t(CBNT_WINAPI*)(wchar_t* str, wchar_t* wideBuffer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnStrNCmpW, LoadError> ResolveStrNCmpW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrNCmpW>(s_cache, ModuleName, "StrNCmpW");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeStrNCmpW(wchar_t* str, wchar_t* wideBuffer, std::int32_t value) noexcept
{
    const auto fn = ResolveStrNCmpW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, wideBuffer, value);
}
/// @brief Dynamic wrapper for `StrRChrA` (ord=600 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrRChrA = const char*(CBNT_WINAPI*)(const char* pszStart, const char* pszEnd, std::uint16_t wMatch);
[[nodiscard]] inline std::expected<TFnStrRChrA, LoadError> ResolveStrRChrA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrRChrA>(s_cache, ModuleName, "StrRChrA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeStrRChrA(const char* pszStart, const char* pszEnd, std::uint16_t wMatch) noexcept
{
    const auto fn = ResolveStrRChrA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStart, pszEnd, wMatch);
}
/// @brief Dynamic wrapper for `StrRChrIA` (ord=601 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrRChrIA = const char*(CBNT_WINAPI*)(const char* pszStart, const char* pszEnd, std::uint16_t wMatch);
[[nodiscard]] inline std::expected<TFnStrRChrIA, LoadError> ResolveStrRChrIA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrRChrIA>(s_cache, ModuleName, "StrRChrIA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeStrRChrIA(const char* pszStart, const char* pszEnd, std::uint16_t wMatch) noexcept
{
    const auto fn = ResolveStrRChrIA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStart, pszEnd, wMatch);
}
/// @brief Dynamic wrapper for `StrRChrIW` (ord=602 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrRChrIW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszStart, const wchar_t* pszEnd, wchar_t wMatch);
[[nodiscard]] inline std::expected<TFnStrRChrIW, LoadError> ResolveStrRChrIW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrRChrIW>(s_cache, ModuleName, "StrRChrIW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeStrRChrIW(const wchar_t* pszStart, const wchar_t* pszEnd, wchar_t wMatch) noexcept
{
    const auto fn = ResolveStrRChrIW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStart, pszEnd, wMatch);
}
/// @brief Dynamic wrapper for `StrRChrW` (ord=603 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrRChrW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszStart, const wchar_t* pszEnd, wchar_t wMatch);
[[nodiscard]] inline std::expected<TFnStrRChrW, LoadError> ResolveStrRChrW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrRChrW>(s_cache, ModuleName, "StrRChrW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeStrRChrW(const wchar_t* pszStart, const wchar_t* pszEnd, wchar_t wMatch) noexcept
{
    const auto fn = ResolveStrRChrW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStart, pszEnd, wMatch);
}
/// @brief Dynamic wrapper for `StrRStrA` (ord=604 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnStrRStrA = const char*(CBNT_WINAPI*)(const char* str, const char* text, const char* string);
[[nodiscard]] inline std::expected<TFnStrRStrA, LoadError> ResolveStrRStrA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrRStrA>(s_cache, ModuleName, "StrRStrA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeStrRStrA(const char* str, const char* text, const char* string) noexcept
{
    const auto fn = ResolveStrRStrA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, text, string);
}
/// @brief Dynamic wrapper for `StrRStrIA` (ord=605 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrRStrIA = const char*(CBNT_WINAPI*)(const char* pszSource, const char* pszLast, const char* pszSrch);
[[nodiscard]] inline std::expected<TFnStrRStrIA, LoadError> ResolveStrRStrIA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrRStrIA>(s_cache, ModuleName, "StrRStrIA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeStrRStrIA(const char* pszSource, const char* pszLast, const char* pszSrch) noexcept
{
    const auto fn = ResolveStrRStrIA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSource, pszLast, pszSrch);
}
/// @brief Dynamic wrapper for `StrRStrIW` (ord=606 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrRStrIW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszSource, const wchar_t* pszLast, const wchar_t* pszSrch);
[[nodiscard]] inline std::expected<TFnStrRStrIW, LoadError> ResolveStrRStrIW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrRStrIW>(s_cache, ModuleName, "StrRStrIW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeStrRStrIW(const wchar_t* pszSource, const wchar_t* pszLast, const wchar_t* pszSrch) noexcept
{
    const auto fn = ResolveStrRStrIW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSource, pszLast, pszSrch);
}
/// @brief Dynamic wrapper for `StrRStrW` (ord=607 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnStrRStrW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* str, const wchar_t* wideText, const wchar_t* string);
[[nodiscard]] inline std::expected<TFnStrRStrW, LoadError> ResolveStrRStrW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrRStrW>(s_cache, ModuleName, "StrRStrW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeStrRStrW(const wchar_t* str, const wchar_t* wideText, const wchar_t* string) noexcept
{
    const auto fn = ResolveStrRStrW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, wideText, string);
}
/// @brief Dynamic wrapper for `StrStrA` (ord=608 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrStrA = const char*(CBNT_WINAPI*)(const char* pszFirst, const char* pszSrch);
[[nodiscard]] inline std::expected<TFnStrStrA, LoadError> ResolveStrStrA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrStrA>(s_cache, ModuleName, "StrStrA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeStrStrA(const char* pszFirst, const char* pszSrch) noexcept
{
    const auto fn = ResolveStrStrA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFirst, pszSrch);
}
/// @brief Dynamic wrapper for `StrStrIA` (ord=609 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrStrIA = const char*(CBNT_WINAPI*)(const char* pszFirst, const char* pszSrch);
[[nodiscard]] inline std::expected<TFnStrStrIA, LoadError> ResolveStrStrIA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrStrIA>(s_cache, ModuleName, "StrStrIA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeStrStrIA(const char* pszFirst, const char* pszSrch) noexcept
{
    const auto fn = ResolveStrStrIA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFirst, pszSrch);
}
/// @brief Dynamic wrapper for `StrStrIW` (ord=610 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrStrIW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszFirst, const wchar_t* pszSrch);
[[nodiscard]] inline std::expected<TFnStrStrIW, LoadError> ResolveStrStrIW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrStrIW>(s_cache, ModuleName, "StrStrIW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeStrStrIW(const wchar_t* pszFirst, const wchar_t* pszSrch) noexcept
{
    const auto fn = ResolveStrStrIW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFirst, pszSrch);
}
/// @brief Dynamic wrapper for `StrStrW` (ord=611 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrStrW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszFirst, const wchar_t* pszSrch);
[[nodiscard]] inline std::expected<TFnStrStrW, LoadError> ResolveStrStrW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrStrW>(s_cache, ModuleName, "StrStrW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeStrStrW(const wchar_t* pszFirst, const wchar_t* pszSrch) noexcept
{
    const auto fn = ResolveStrStrW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFirst, pszSrch);
}
/// @brief Exact x86 ABI verified via shell32.lib:_UsersLibrariesFolderUI_CreateInstance@16. Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=612 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnUsersLibrariesFolderUI_CreateInstance = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, void* context3, void** outPointer);
[[nodiscard]] inline std::expected<TFnUsersLibrariesFolderUI_CreateInstance, LoadError> ResolveUsersLibrariesFolderUI_CreateInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUsersLibrariesFolderUI_CreateInstance>(s_cache, ModuleName, "UsersLibrariesFolderUI_CreateInstance");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUsersLibrariesFolderUI_CreateInstance(void* context, void* context2, void* context3, void** outPointer) noexcept
{
    const auto fn = ResolveUsersLibrariesFolderUI_CreateInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, context3, outPointer);
}
/// @brief Dynamic wrapper for `WOWShellExecute` (ord=613 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnWOWShellExecute = std::uintptr_t(CBNT_WINAPI*)(HWND window, const char* text, const char* text2, const char* text3, const char* text4, std::int32_t value, void* context);
[[nodiscard]] inline std::expected<TFnWOWShellExecute, LoadError> ResolveWOWShellExecute() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWOWShellExecute>(s_cache, ModuleName, "WOWShellExecute");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWOWShellExecute(HWND window, const char* text, const char* text2, const char* text3, const char* text4, std::int32_t value, void* context) noexcept
{
    const auto fn = ResolveWOWShellExecute();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, text, text2, text3, text4, value, context);
}
/// @brief Standard RunDLL32 entry verified via SysWOW64 `_WaitForExplorerRestartW@16`. (ord=614 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnWaitForExplorerRestartW = void(CBNT_WINAPI*)(HWND hwnd, HINSTANCE instance, const wchar_t* cmdLine, std::int32_t cmdShow);
[[nodiscard]] inline std::expected<TFnWaitForExplorerRestartW, LoadError> ResolveWaitForExplorerRestartW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWaitForExplorerRestartW>(s_cache, ModuleName, "WaitForExplorerRestartW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeWaitForExplorerRestartW(HWND hwnd, HINSTANCE instance, const wchar_t* cmdLine, std::int32_t cmdShow) noexcept
{
    const auto fn = ResolveWaitForExplorerRestartW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hwnd, instance, cmdLine, cmdShow);
    return {};
}
/// @brief Dynamic wrapper for `Win32DeleteFile` (ord=164 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWin32DeleteFile = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnWin32DeleteFile, LoadError> ResolveWin32DeleteFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWin32DeleteFile>(s_cache, ModuleName, "Win32DeleteFile");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWin32DeleteFile(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolveWin32DeleteFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `WriteCabinetState` (ord=652 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnWriteCabinetState = std::int32_t(CBNT_WINAPI*)(void* pcs);
[[nodiscard]] inline std::expected<TFnWriteCabinetState, LoadError> ResolveWriteCabinetState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWriteCabinetState>(s_cache, ModuleName, "WriteCabinetState");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWriteCabinetState(void* pcs) noexcept
{
    const auto fn = ResolveWriteCabinetState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pcs);
}
} // namespace CbNt::Layers::Shell32
// clang-format on
