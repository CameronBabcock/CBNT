#pragma once
// clang-format off

/// @file ComBaseExports.h
/// @brief Complete Build 10.0.26340.10032 C++23 export catalog & oracle-verified dynamic resolvers for combase.dll.
/// @note Modern COM / WinRT activation & apartment runtime (below ole32.dll).
///       Total exports: 608 | Typed wrappers: 607/607 (100.0%: 607 semantic + 0 guarded oracle slot-count) | SysWOW64 oracle-verified: 558 | Data: 1 | Untyped: 0 | Forwarded: 0 | Undocumented: 608 | Added in 26340: 2.

#include "LayerCommon.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

namespace CbNt::Layers::ComBase
{
/// @brief Opaque storage cleared by CoBeginProcessEvents on the inspected x64 and x86 builds.
/// @note Keep one instance on the calling thread between the begin and end operations.
struct alignas(void*) ModernStaWaitContext final
{
    std::array<std::byte, sizeof(void*) == 8U ? 96U : 64U> storage{};
};
static_assert(sizeof(ModernStaWaitContext) == (sizeof(void*) == 8U ? 96U : 64U));

inline constexpr const wchar_t* ModuleName = L"combase.dll";
inline constexpr std::string_view ModuleId = "combase";
inline constexpr std::size_t kExportCount = 608U;
inline constexpr std::size_t kTypedWrapperCount = 607U;
inline constexpr std::size_t kSemanticTypedCount = 607U;
inline constexpr std::size_t kOracleSlotCount = 0U;
inline constexpr std::size_t kOracleVerifiedCount = 558U;
inline constexpr std::size_t kDataExportCount = 1U;
inline constexpr std::size_t kRetiredForwarderCount = 0U;
inline constexpr std::size_t kUntypedExportCount = 0U;
inline constexpr std::size_t kForwardedCount = 0U;
inline constexpr std::size_t kUndocumentedCount = 608U;
inline constexpr std::size_t kAddedIn26340Count = 2U;

inline constexpr std::array<ExportDescriptor, 608U> kExports{{
    ExportDescriptor{ "", 1U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 63U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 64U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 65U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 66U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 67U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 68U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 69U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 70U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 71U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 79U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 80U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 81U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 86U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 87U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 88U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 90U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 92U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 93U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 95U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 96U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 97U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 98U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 99U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 100U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 101U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 102U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 103U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 104U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 110U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "", 111U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 112U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 120U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "", 121U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 122U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 123U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 124U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 125U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 126U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 127U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 128U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 129U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 130U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 133U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "", 134U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 135U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 136U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 137U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 138U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 139U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 140U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 141U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 142U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 143U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 145U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 146U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 147U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "", 148U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "", 149U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 150U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 151U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 152U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 153U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "", 154U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "", 155U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 156U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 157U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 158U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 159U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 160U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 161U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 162U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 163U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 164U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 165U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 166U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 167U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 168U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 169U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 170U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 171U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 172U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 173U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 174U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 175U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 176U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 177U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 178U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 179U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 180U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 181U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 182U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 183U, ExportKind::Data, DocStatus::Undocumented, 26100U, -1, false, "", "General", AbiSource::PeDataExport, -1, false },
    ExportDescriptor{ "", 184U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 185U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 186U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 187U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 188U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 189U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 190U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 191U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 192U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 193U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 194U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 195U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 196U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 197U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 198U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 199U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 200U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 201U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 202U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 203U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 204U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 205U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 206U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 207U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 208U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 209U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 210U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 211U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 212U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 213U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 214U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 215U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 216U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 217U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 218U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 219U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 220U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 221U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 222U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 223U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 224U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 225U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 226U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 227U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 228U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 229U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, 0, false },
    ExportDescriptor{ "", 230U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 231U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26340U, 2, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 232U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26340U, 4, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "CLIPFORMAT_UserFree", 85U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CLIPFORMAT_UserFree64", 89U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "CLIPFORMAT_UserMarshal", 91U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CLIPFORMAT_UserMarshal64", 94U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "CLIPFORMAT_UserSize", 105U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CLIPFORMAT_UserSize64", 106U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "CLIPFORMAT_UserUnmarshal", 107U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CLIPFORMAT_UserUnmarshal64", 108U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "CLSIDFromOle1Class", 109U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CLSIDFromProgID", 113U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CLSIDFromProgIDEx", 114U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CLSIDFromString", 115U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CStdAsyncStubBuffer2_Connect", 116U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CStdAsyncStubBuffer2_Disconnect", 117U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdAsyncStubBuffer2_Release", 118U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdAsyncStubBuffer_AddRef", 119U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdAsyncStubBuffer_Connect", 131U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CStdAsyncStubBuffer_Disconnect", 132U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdAsyncStubBuffer_Invoke", 144U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CStdAsyncStubBuffer_QueryInterface", 233U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CStdAsyncStubBuffer_Release", 234U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdStubBuffer2_Connect", 235U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CStdStubBuffer2_CountRefs", 236U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdStubBuffer2_Disconnect", 237U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdStubBuffer2_QueryInterface", 238U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CStdStubBuffer_AddRef", 239U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdStubBuffer_Connect", 240U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CStdStubBuffer_CountRefs", 241U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdStubBuffer_DebugServerQueryInterface", 242U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CStdStubBuffer_DebugServerRelease", 243U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CStdStubBuffer_Disconnect", 244U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CStdStubBuffer_Invoke", 245U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "CStdStubBuffer_IsIIDSupported", 246U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CStdStubBuffer_QueryInterface", 247U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CleanupComl2StateInAllTls", 248U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "CleanupOleStateInAllTls", 249U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "CleanupTlsComl2State", 250U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CleanupTlsOleState", 251U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "ClearCleanupFlag", 252U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CoAddComDependencyOnPackage", 253U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "CoAddRefServerProcess", 254U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoAllowUnmarshalerCLSID", 255U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoCancelCall", 256U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoCopyProxy", 257U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoCreateErrorInfo", 258U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "CoCreateFreeThreadedMarshaler", 259U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoCreateGuid", 260U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoCreateInstance", 261U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CoCreateInstanceEx", 262U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CoCreateInstanceExFromPackage", 263U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CoCreateInstanceFromApp", 264U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CoCreateInstanceFromPackage", 265U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CoCreateObjectInContext", 266U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CoDeactivateObject", 267U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoDecodeProxy", 268U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbIpiVerified, 16, false },
    ExportDescriptor{ "CoDecrementMTAUsage", 269U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoDisableCallCancellation", 270U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoDisconnectContext", 271U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoDisconnectObject", 272U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoEnableCallCancellation", 273U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoFileTimeNow", 274U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoFreeUnusedLibraries", 275U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoFreeUnusedLibrariesEx", 276U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoGetActivationState", 277U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbIpiVerified, 24, false },
    ExportDescriptor{ "CoGetApartmentID", 278U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoGetApartmentType", 279U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoGetCallContext", 280U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoGetCallState", 281U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoGetCallerTID", 282U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoGetCancelObject", 283U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CoGetClassObject", 284U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CoGetClassObjectFromPackage", 285U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CoGetClassVersion", 286U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "CoGetContextToken", 287U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoGetCurrentLogicalThreadId", 288U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoGetCurrentProcess", 289U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoGetDefaultContext", 290U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "CoGetErrorInfo", 291U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoGetInstanceFromFile", 292U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "CoGetInstanceFromIStorage", 293U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CoGetInterfaceAndReleaseStream", 294U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CoGetMalloc", 295U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoGetMarshalSizeMax", 296U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CoGetModuleArchitecture", 297U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoGetModuleType", 298U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoGetObjectContext", 299U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoGetPSClsid", 300U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoGetProcessIdentifier", 301U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CoGetStandardMarshal", 302U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CoGetStdMarshalEx", 303U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CoGetSystemSecurityPermissions", 304U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "CoGetTreatAsClass", 305U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoImpersonateClient", 306U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoIncrementMTAUsage", 307U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoInitializeEx", 308U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoInitializeSecurity", 309U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "CoInitializeWOW", 310U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "CoInvalidateRemoteMachineBindings", 311U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoIsHandlerConnected", 312U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoIsOle1Class", 313U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoLockObjectExternal", 314U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CoMarshalHresult", 315U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoMarshalInterThreadInterfaceInStream", 316U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CoMarshalInterface", 317U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CoPopServiceDomain", 318U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CoPushServiceDomain", 319U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CoQueryAuthenticationServices", 320U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoQueryClientBlanket", 321U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CoQueryProxyBlanket", 322U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "CoReactivateObject", 323U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoRegisterActivationFilter", 324U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoRegisterClassObject", 325U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CoRegisterConsoleHandles", 326U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CoRegisterDeviceCatalog", 327U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoRegisterInitializeSpy", 328U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoRegisterMallocSpy", 329U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoRegisterMessageFilter", 330U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoRegisterPSClsid", 331U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoRegisterRacActivationToken", 332U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "CoRegisterSurrogate", 333U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoRegisterSurrogateEx", 334U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoReleaseMarshalData", 335U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoReleaseServerProcess", 336U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoResumeClassObjects", 337U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoRetireServer", 338U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "CoRevertToSelf", 339U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoRevokeClassObject", 340U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoRevokeConsoleHandles", 341U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "CoRevokeDeviceCatalog", 342U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "CoRevokeInitializeSpy", 343U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoRevokeMallocSpy", 344U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoRevokeRacActivationToken", 345U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "CoSetCancelObject", 346U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoSetErrorInfo", 347U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoSetOutgoingCallState", 348U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoSetProxyBlanket", 349U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "CoSuspendClassObjects", 350U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoSwitchCallContext", 351U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoTaskMemAlloc", 352U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CoTaskMemFree", 353U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CoTaskMemRealloc", 354U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CoTestCancel", 355U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoTreatAsClass", 356U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoUninitialize", 357U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CoUnloadingWOW", 358U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "CoUnmarshalHresult", 359U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CoUnmarshalInterface", 360U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CoVrfCheckThreadState", 361U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "CoVrfGetThreadState", 362U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CoVrfReleaseThreadState", 363U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CoWaitForMultipleHandles", 364U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CoWaitForMultipleObjects", 365U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CreateErrorInfo", 366U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CreateStreamOnHGlobal", 367U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DcomChannelSetHResult", 368U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DllDebugObjectRPCHook", 369U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DllGetActivationFactory", 370U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DllGetClassObject", 371U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "EnableHookObject", 372U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "FreePropVariantArray", 373U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "FreePropVariantArrayWorker", 374U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "GetCatalogHelper", 375U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "GetErrorInfo", 376U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "GetFuncDescs", 377U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "GetHGlobalFromStream", 378U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "GetHookInterface", 379U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "GetRestrictedErrorInfo", 380U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "HACCEL_UserFree", 381U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HACCEL_UserFree64", 382U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HACCEL_UserMarshal", 383U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HACCEL_UserMarshal64", 384U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HACCEL_UserSize", 385U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HACCEL_UserSize64", 386U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HACCEL_UserUnmarshal", 387U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HACCEL_UserUnmarshal64", 388U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HBITMAP_UserFree", 389U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HBITMAP_UserFree64", 390U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HBITMAP_UserMarshal", 391U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HBITMAP_UserMarshal64", 392U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HBITMAP_UserSize", 393U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HBITMAP_UserSize64", 394U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HBITMAP_UserUnmarshal", 395U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HBITMAP_UserUnmarshal64", 396U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HBRUSH_UserFree", 397U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "HBRUSH_UserFree64", 398U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HBRUSH_UserMarshal", 399U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "HBRUSH_UserMarshal64", 400U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HBRUSH_UserSize", 401U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "HBRUSH_UserSize64", 402U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HBRUSH_UserUnmarshal", 403U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "HBRUSH_UserUnmarshal64", 404U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "HDC_UserFree", 405U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HDC_UserFree64", 406U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HDC_UserMarshal", 407U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HDC_UserMarshal64", 408U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HDC_UserSize", 409U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HDC_UserSize64", 410U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HDC_UserUnmarshal", 411U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HDC_UserUnmarshal64", 412U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HGLOBAL_UserFree", 413U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HGLOBAL_UserFree64", 414U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HGLOBAL_UserMarshal", 415U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HGLOBAL_UserMarshal64", 416U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HGLOBAL_UserSize", 417U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HGLOBAL_UserSize64", 418U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HGLOBAL_UserUnmarshal", 419U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HGLOBAL_UserUnmarshal64", 420U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HICON_UserFree", 421U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HICON_UserFree64", 422U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HICON_UserMarshal", 423U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HICON_UserMarshal64", 424U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HICON_UserSize", 425U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HICON_UserSize64", 426U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HICON_UserUnmarshal", 427U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HICON_UserUnmarshal64", 428U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMENU_UserFree", 429U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HMENU_UserFree64", 430U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMENU_UserMarshal", 431U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HMENU_UserMarshal64", 432U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMENU_UserSize", 433U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HMENU_UserSize64", 434U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMENU_UserUnmarshal", 435U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HMENU_UserUnmarshal64", 436U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMONITOR_UserFree", 437U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HMONITOR_UserFree64", 438U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMONITOR_UserMarshal", 439U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HMONITOR_UserMarshal64", 440U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMONITOR_UserSize", 441U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HMONITOR_UserSize64", 442U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HMONITOR_UserUnmarshal", 443U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HMONITOR_UserUnmarshal64", 444U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HPALETTE_UserFree", 445U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HPALETTE_UserFree64", 446U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HPALETTE_UserMarshal", 447U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HPALETTE_UserMarshal64", 448U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HPALETTE_UserSize", 449U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HPALETTE_UserSize64", 450U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HPALETTE_UserUnmarshal", 451U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HPALETTE_UserUnmarshal64", 452U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HRGN_UserFree", 72U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HRGN_UserFree64", 62U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HRGN_UserMarshal", 74U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HRGN_UserMarshal64", 73U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HRGN_UserSize", 76U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HRGN_UserSize64", 75U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HRGN_UserUnmarshal", 78U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HRGN_UserUnmarshal64", 77U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HSTRING_UserFree", 453U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HSTRING_UserFree64", 454U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HSTRING_UserMarshal", 455U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HSTRING_UserMarshal64", 456U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HSTRING_UserSize", 457U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HSTRING_UserSize64", 458U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HSTRING_UserUnmarshal", 459U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HSTRING_UserUnmarshal64", 460U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HWND_UserFree", 461U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HWND_UserFree64", 462U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HWND_UserMarshal", 463U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HWND_UserMarshal64", 464U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HWND_UserSize", 465U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HWND_UserSize64", 466U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HWND_UserUnmarshal", 467U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "HWND_UserUnmarshal64", 468U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "HkOleRegisterObject", 469U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "IIDFromString", 470U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "InternalAppInvokeExceptionFilter", 471U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "InternalCAggIdRelease", 472U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "InternalCAggIdSetHandler", 473U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "InternalCCFreeUnused", 474U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "InternalCCGetClassInformationForDde", 475U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "InternalCCGetClassInformationFromKey", 476U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "InternalCCSetDdeServerWindow", 477U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "InternalCMLSendReceive", 478U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbIpiVerified, 16, false },
    ExportDescriptor{ "InternalCMLSendReceive2", 479U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "InternalCStdIdentityGetIProxyManager", 480U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "InternalCStdIdentityGetInternalUnk", 481U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "InternalCStdIdentityUpdateFlags", 482U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "InternalCallAsProxyExceptionFilter", 483U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "InternalCallFrameExceptionFilter", 484U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "InternalCallerIsAppContainer", 485U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "InternalCanMakeOutCall", 486U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "InternalCanMakeOutCall2", 487U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "InternalCoIsSurrogateProcess", 488U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "InternalCoRegisterDisconnectCallback", 489U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "InternalCoRegisterSurrogatedObject", 490U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "InternalCoStdMarshalObject", 491U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::PdbIpiVerified, 28, false },
    ExportDescriptor{ "InternalCoUnregisterDisconnectCallback", 492U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "InternalCompleteObjRef", 493U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbIpiVerified, 16, false },
    ExportDescriptor{ "InternalCreateCAggId", 494U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "InternalCreateIdentityHandler", 495U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "InternalDoATClassCreate", 496U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "InternalFillLocalOXIDInfo", 497U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "InternalFreeObjRef", 498U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "InternalGetWindowPropInterface", 499U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::PdbIpiVerified, 20, false },
    ExportDescriptor{ "InternalGetWindowPropInterface2", 500U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "InternalIrotEnumRunning", 501U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "InternalIrotEnumRunning2", 502U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "InternalIrotGetObject", 503U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::PdbIpiVerified, 20, false },
    ExportDescriptor{ "InternalIrotGetObject2", 504U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::PdbIpiVerified, 24, false },
    ExportDescriptor{ "InternalIrotGetObject3", 505U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "InternalIrotGetTimeOfLastChange", 506U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "InternalIrotGetTimeOfLastChange2", 507U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "InternalIrotIsRunning", 508U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "InternalIrotIsRunning2", 509U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "InternalIrotNoteChangeTime", 510U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "InternalIrotRegister", 511U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "InternalIrotRevoke", 512U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "InternalIsApartmentInitialized", 513U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "InternalIsProcessInitialized", 514U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "InternalMarshalObjRef", 515U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::PdbIpiVerified, 24, false },
    ExportDescriptor{ "InternalNotifyDDStartOrStop", 516U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "InternalOle1ClassFromCLSID2", 517U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "InternalOleModalLoopBlockFn", 518U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "InternalRegOpenClassKey", 519U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "InternalRegisterWindowPropInterface", 520U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::PdbIpiVerified, 20, false },
    ExportDescriptor{ "InternalRegisterWindowPropInterface2", 521U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::PdbIpiVerified, 20, false },
    ExportDescriptor{ "InternalReleaseMarshalObjRef", 522U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "InternalRevokeWindowPropInterface", 523U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "InternalSTAInvoke", 524U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "InternalServerExceptionFilter", 525U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "InternalSetAptCallCtrlOnTlsIfRequired", 526U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "InternalSetOleThunkWowPtr", 527U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "InternalStubInvoke", 528U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::PdbIpiVerified, 24, false },
    ExportDescriptor{ "InternalTlsAllocData", 529U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "InternalUnmarshalObjRef", 530U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "IsErrorPropagationEnabled", 531U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "NdrCStdStubBuffer2_Release", 532U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "NdrCStdStubBuffer_Release", 533U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "NdrExtStubInitialize", 534U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "NdrOleDllGetClassObject", 535U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "NdrOleInitializeExtension", 536U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "NdrProxyForwardingFunction10", 39U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction11", 40U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction12", 41U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction13", 42U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction14", 43U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction15", 44U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction16", 45U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction17", 46U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction18", 47U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction19", 48U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction20", 49U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction21", 50U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction22", 51U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction23", 52U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction24", 53U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction25", 54U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction26", 55U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction27", 56U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction28", 57U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction29", 58U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction3", 32U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction30", 59U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction31", 60U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction32", 61U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction4", 33U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction5", 34U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction6", 35U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction7", 36U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction8", 37U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrProxyForwardingFunction9", 38U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "NdrpFindInterface", 537U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "ObjectStublessClient10", 9U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient11", 10U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient12", 11U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient13", 12U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient14", 13U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient15", 14U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient16", 15U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient17", 16U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient18", 17U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient19", 18U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient20", 19U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient21", 20U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient22", 21U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient23", 22U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient24", 23U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient25", 24U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient26", 25U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient27", 26U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient28", 27U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient29", 28U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient3", 2U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient30", 29U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient31", 30U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient32", 31U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient4", 3U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient5", 4U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient6", 5U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient7", 6U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient8", 7U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ObjectStublessClient9", 8U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "ProgIDFromCLSID", 538U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PropVariantClear", 539U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PropVariantCopy", 540U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ReleaseFuncDescs", 541U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "RoActivateInstance", 542U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "RoCaptureErrorContext", 543U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "RoClearError", 544U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "RoFailFastWithErrorContext", 545U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "RoFailFastWithErrorContextInternal", 83U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "RoFailFastWithErrorContextInternal2", 82U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "RoFreeParameterizedTypeExtra", 546U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "RoGetActivatableClassRegistration", 547U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "RoGetActivationFactory", 548U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "RoGetAgileReference", 549U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbIpiVerified, 16, false },
    ExportDescriptor{ "RoGetApartmentIdentifier", 550U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "RoGetErrorReportingFlags", 551U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "RoGetMatchingRestrictedErrorInfo", 552U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "RoGetParameterizedTypeInstanceIID", 553U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "RoGetServerActivatableClasses", 554U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "RoInitialize", 555U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "RoInspectCapturedStackBackTrace", 556U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "RoInspectThreadErrorInfo", 557U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "RoOriginateError", 558U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "RoOriginateErrorW", 559U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "RoOriginateLanguageException", 560U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "RoParameterizedTypeExtraGetTypeSignature", 561U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "RoRegisterActivationFactories", 562U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "RoRegisterForApartmentShutdown", 563U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::PdbIpiVerified, 12, false },
    ExportDescriptor{ "RoReportCapabilityCheckFailure", 564U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "RoReportFailedDelegate", 565U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "RoReportUnhandledError", 566U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "RoResolveRestrictedErrorInfoReference", 567U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "RoRevokeActivationFactories", 568U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "RoSetErrorReportingFlags", 569U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "RoTransformError", 570U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "RoTransformErrorW", 571U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "RoUninitialize", 572U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "RoUnregisterForApartmentShutdown", 573U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SetCleanupFlag", 574U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SetErrorInfo", 575U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SetRestrictedErrorInfo", 576U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, 4, false },
    ExportDescriptor{ "StringFromCLSID", 577U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StringFromGUID2", 578U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StringFromIID", 579U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "UpdateDCOMSettings", 580U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::PdbIpiVerified, 0, false },
    ExportDescriptor{ "UpdateProcessTracing", 84U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserFree", 581U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserFree64", 582U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserMarshal", 583U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserMarshal64", 584U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserSize", 585U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserSize64", 586U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserUnmarshal", 587U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WdtpInterfacePointer_UserUnmarshal64", 588U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::PdbIpiVerified, -1, false },
    ExportDescriptor{ "WindowsCompareStringOrdinal", 589U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WindowsConcatString", 590U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WindowsCreateString", 591U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WindowsCreateStringReference", 592U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WindowsDeleteString", 593U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WindowsDeleteStringBuffer", 594U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WindowsDuplicateString", 595U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WindowsGetStringLen", 596U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WindowsGetStringRawBuffer", 597U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WindowsInspectString", 598U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "WindowsInspectString2", 599U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::PdbIpiVerified, 28, false },
    ExportDescriptor{ "WindowsIsStringEmpty", 600U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "WindowsPreallocateStringBuffer", 601U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WindowsPromoteStringBuffer", 602U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WindowsReplaceString", 603U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WindowsStringHasEmbeddedNull", 604U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "WindowsSubstring", 605U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WindowsSubstringWithSpecifiedLength", 606U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WindowsTrimStringEnd", 607U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "WindowsTrimStringStart", 608U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
}};

/// @brief PDB-named `combase!WinRTNotifyChangedStore` (verified SysWOW64 `_WinRTNotifyChangedStore@0` / C++ `@@YAXXZ`). (ord=1 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_1 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_1, LoadError> ResolveOrdinal_1() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_1>(s_cache, ModuleName, 1U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_1() noexcept
{
    const auto fn = ResolveOrdinal_1();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=63 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_63 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_63, LoadError> ResolveOrdinal_63() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_63>(s_cache, ModuleName, 63U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_63(std::uintptr_t contextValue, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_63();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=64 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_64 = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_64, LoadError> ResolveOrdinal_64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_64>(s_cache, ModuleName, 64U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_64(std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=65 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_65 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, void* context3, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_65, LoadError> ResolveOrdinal_65() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_65>(s_cache, ModuleName, 65U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_65(void* context, void* context2, void* context3, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_65();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, context3, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=66 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_66 = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_66, LoadError> ResolveOrdinal_66() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_66>(s_cache, ModuleName, 66U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_66(std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_66();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=67 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_67 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_67, LoadError> ResolveOrdinal_67() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_67>(s_cache, ModuleName, 67U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_67(std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_67();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=68 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_68 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_68, LoadError> ResolveOrdinal_68() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_68>(s_cache, ModuleName, 68U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_68(std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_68();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=69 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_69 = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_69, LoadError> ResolveOrdinal_69() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_69>(s_cache, ModuleName, 69U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_69(void* context, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_69();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, flags);
}
/// @brief PDB-named `combase!CoGetMTAUsageInfo` (verified SysWOW64 `_CoGetMTAUsageInfo@0` / C++ `@@YAXXZ`). (ord=70 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_70 = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_70, LoadError> ResolveOrdinal_70() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_70>(s_cache, ModuleName, 70U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_70() noexcept
{
    const auto fn = ResolveOrdinal_70();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief PDB-named `combase!CoWaitMTACompletion` (verified SysWOW64 `_CoWaitMTACompletion@0` / C++ `@@YAXXZ`). (ord=71 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_71 = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_71, LoadError> ResolveOrdinal_71() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_71>(s_cache, ModuleName, 71U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_71() noexcept
{
    const auto fn = ResolveOrdinal_71();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=79 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_79 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_79, LoadError> ResolveOrdinal_79() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_79>(s_cache, ModuleName, 79U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_79(void* context, void* context2, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_79();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=80 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_80 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, wchar_t* buffer);
[[nodiscard]] inline std::expected<TFnOrdinal_80, LoadError> ResolveOrdinal_80() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_80>(s_cache, ModuleName, 80U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_80(void* context, void* context2, wchar_t* buffer) noexcept
{
    const auto fn = ResolveOrdinal_80();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, buffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=81 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_81 = std::int32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_81, LoadError> ResolveOrdinal_81() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_81>(s_cache, ModuleName, 81U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_81(void* context) noexcept
{
    const auto fn = ResolveOrdinal_81();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief CoBeginProcessEvents clears a wait context and, on a modern single-threaded apartment, starts event processing. Keep the context on that thread until CoEndProcessEvents. (ord=86 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_86 = void(CBNT_WINAPI*)(ModernStaWaitContext* context);
[[nodiscard]] inline std::expected<TFnOrdinal_86, LoadError> ResolveOrdinal_86() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_86>(s_cache, ModuleName, 86U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_86(ModernStaWaitContext* context) noexcept
{
    const auto fn = ResolveOrdinal_86();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief CoMsgWaitInProcessEvents waits for an object or queued input using an existing event-processing context. Outside a modern apartment it delegates to MsgWaitForMultipleObjectsEx after checking the count and flags. (ord=87 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_87 = DWORD(CBNT_WINAPI*)(ModernStaWaitContext* context, DWORD handleCount, const HANDLE* handles, DWORD timeoutMilliseconds, DWORD wakeMask, DWORD waitFlags);
[[nodiscard]] inline std::expected<TFnOrdinal_87, LoadError> ResolveOrdinal_87() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_87>(s_cache, ModuleName, 87U);
}
[[nodiscard]] inline std::expected<DWORD, LoadError> InvokeOrdinal_87(ModernStaWaitContext* context, DWORD handleCount, const HANDLE* handles, DWORD timeoutMilliseconds, DWORD wakeMask, DWORD waitFlags) noexcept
{
    const auto fn = ResolveOrdinal_87();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, handleCount, handles, timeoutMilliseconds, wakeMask, waitFlags);
}
/// @brief CoEndProcessEvents ends the wait scope opened by CoBeginProcessEvents. A modern apartment destroys the context under its lock. Other threads leave the supplied storage unchanged. (ord=88 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_88 = void(CBNT_WINAPI*)(ModernStaWaitContext* context);
[[nodiscard]] inline std::expected<TFnOrdinal_88, LoadError> ResolveOrdinal_88() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_88>(s_cache, ModuleName, 88U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_88(ModernStaWaitContext* context) noexcept
{
    const auto fn = ResolveOrdinal_88();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=90 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_90 = std::int32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_90, LoadError> ResolveOrdinal_90() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_90>(s_cache, ModuleName, 90U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_90(void* context) noexcept
{
    const auto fn = ResolveOrdinal_90();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=92 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_92 = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_92, LoadError> ResolveOrdinal_92() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_92>(s_cache, ModuleName, 92U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_92(std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_92();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=93 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_93 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_93, LoadError> ResolveOrdinal_93() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_93>(s_cache, ModuleName, 93U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_93(std::uintptr_t contextValue, std::uint32_t flags, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_93();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, outPointer);
}
/// @brief PDB-named `combase!CoSignalPendingGitRegistrationWaits` (verified SysWOW64 `_CoSignalPendingGitRegistrationWaits@0` / C++ `@@YAXXZ`). (ord=95 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_95 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_95, LoadError> ResolveOrdinal_95() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_95>(s_cache, ModuleName, 95U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_95() noexcept
{
    const auto fn = ResolveOrdinal_95();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief PDB-named `combase!CoEnableASTACallReentrancyGuardForSTA` (verified SysWOW64 `_CoEnableASTACallReentrancyGuardForSTA@0` / C++ `@@YAXXZ`). (ord=96 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_96 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_96, LoadError> ResolveOrdinal_96() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_96>(s_cache, ModuleName, 96U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_96() noexcept
{
    const auto fn = ResolveOrdinal_96();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief PDB-named `combase!CoIsHandlingIncomingTouchedASTACall` (verified SysWOW64 `_CoIsHandlingIncomingTouchedASTACall@0` / C++ `@@YAXXZ`). (ord=97 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_97 = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_97, LoadError> ResolveOrdinal_97() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_97>(s_cache, ModuleName, 97U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_97() noexcept
{
    const auto fn = ResolveOrdinal_97();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=98 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_98 = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_98, LoadError> ResolveOrdinal_98() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_98>(s_cache, ModuleName, 98U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_98(std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_98();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief PDB-named `combase!CoEnableASTACallReentrancyGuardForSTAByDefault` (verified SysWOW64 `_CoEnableASTACallReentrancyGuardForSTAByDefault@0` / C++ `@@YAXXZ`). (ord=99 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_99 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_99, LoadError> ResolveOrdinal_99() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_99>(s_cache, ModuleName, 99U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_99() noexcept
{
    const auto fn = ResolveOrdinal_99();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=100 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_100 = void(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_100, LoadError> ResolveOrdinal_100() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_100>(s_cache, ModuleName, 100U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_100(std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_100();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags);
    return {};
}
/// @brief PDB-named `combase!CoVrfNotifyOleInit` (verified SysWOW64 `_CoVrfNotifyOleInit@0` / C++ `@@YAXXZ`). (ord=101 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_101 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_101, LoadError> ResolveOrdinal_101() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_101>(s_cache, ModuleName, 101U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_101() noexcept
{
    const auto fn = ResolveOrdinal_101();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief PDB-named `combase!CoVrfNotifyOleUninit` (verified SysWOW64 `_CoVrfNotifyOleUninit@0` / C++ `@@YAXXZ`). (ord=102 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_102 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_102, LoadError> ResolveOrdinal_102() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_102>(s_cache, ModuleName, 102U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_102() noexcept
{
    const auto fn = ResolveOrdinal_102();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=103 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_103 = void(CBNT_WINAPI*)(char* ansiBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_103, LoadError> ResolveOrdinal_103() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_103>(s_cache, ModuleName, 103U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_103(char* ansiBuffer) noexcept
{
    const auto fn = ResolveOrdinal_103();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(ansiBuffer);
    return {};
}
/// @brief PDB-named `combase!CoVrfNotifyExtraOleUninit` (verified SysWOW64 `_CoVrfNotifyExtraOleUninit@0` / C++ `@@YAXXZ`). (ord=104 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_104 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_104, LoadError> ResolveOrdinal_104() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_104>(s_cache, ModuleName, 104U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_104() noexcept
{
    const auto fn = ResolveOrdinal_104();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief RSDS combase.pdb CoSetMessageDispatcher (4B stdcall). (ord=110 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_110 = void(CBNT_WINAPI*)(void* messageDispatcher);
[[nodiscard]] inline std::expected<TFnOrdinal_110, LoadError> ResolveOrdinal_110() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_110>(s_cache, ModuleName, 110U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_110(void* messageDispatcher) noexcept
{
    const auto fn = ResolveOrdinal_110();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(messageDispatcher);
    return {};
}
/// @brief PDB-named `combase!CoHandlePriorityEventsFromMessagePump` (verified SysWOW64 `_CoHandlePriorityEventsFromMessagePump@0` / C++ `@@YAXXZ`). (ord=111 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_111 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_111, LoadError> ResolveOrdinal_111() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_111>(s_cache, ModuleName, 111U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_111() noexcept
{
    const auto fn = ResolveOrdinal_111();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=112 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_112 = std::int32_t(CBNT_WINAPI*)(const GUID* inputBuffer, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_112, LoadError> ResolveOrdinal_112() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_112>(s_cache, ModuleName, 112U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_112(const GUID* inputBuffer, void* context) noexcept
{
    const auto fn = ResolveOrdinal_112();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, context);
}
/// @brief RSDS combase.pdb CoRegisterForApartmentShutdown (12B stdcall). (ord=120 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_120 = std::int32_t(CBNT_WINAPI*)(void* shutdownCallback, std::uint64_t* outApartmentIdentifier, void** outRegCookie);
[[nodiscard]] inline std::expected<TFnOrdinal_120, LoadError> ResolveOrdinal_120() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_120>(s_cache, ModuleName, 120U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_120(void* shutdownCallback, std::uint64_t* outApartmentIdentifier, void** outRegCookie) noexcept
{
    const auto fn = ResolveOrdinal_120();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(shutdownCallback, outApartmentIdentifier, outRegCookie);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=121 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_121 = std::int32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_121, LoadError> ResolveOrdinal_121() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_121>(s_cache, ModuleName, 121U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_121(void* context) noexcept
{
    const auto fn = ResolveOrdinal_121();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=122 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_122 = std::int32_t(CBNT_WINAPI*)(std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnOrdinal_122, LoadError> ResolveOrdinal_122() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_122>(s_cache, ModuleName, 122U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_122(std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveOrdinal_122();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outQword);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=123 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_123 = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_123, LoadError> ResolveOrdinal_123() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_123>(s_cache, ModuleName, 123U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_123(std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_123();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=124 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_124 = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_124, LoadError> ResolveOrdinal_124() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_124>(s_cache, ModuleName, 124U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_124(std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_124();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=125 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_125 = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_125, LoadError> ResolveOrdinal_125() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_125>(s_cache, ModuleName, 125U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_125(std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_125();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=126 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_126 = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_126, LoadError> ResolveOrdinal_126() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_126>(s_cache, ModuleName, 126U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_126(std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_126();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=127 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_127 = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_127, LoadError> ResolveOrdinal_127() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_127>(s_cache, ModuleName, 127U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_127(std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_127();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=128 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_128 = void(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_128, LoadError> ResolveOrdinal_128() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_128>(s_cache, ModuleName, 128U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_128(std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_128();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=129 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_129 = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_129, LoadError> ResolveOrdinal_129() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_129>(s_cache, ModuleName, 129U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_129(std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_129();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=130 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_130 = void(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_130, LoadError> ResolveOrdinal_130() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_130>(s_cache, ModuleName, 130U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_130(std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_130();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags);
    return {};
}
/// @brief RSDS combase.pdb RoIsASTAWorkScheduledAtPriorityOrHigher (4B stdcall). (ord=133 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_133 = std::int32_t(CBNT_WINAPI*)(std::int32_t priority);
[[nodiscard]] inline std::expected<TFnOrdinal_133, LoadError> ResolveOrdinal_133() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_133>(s_cache, ModuleName, 133U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_133(std::int32_t priority) noexcept
{
    const auto fn = ResolveOrdinal_133();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(priority);
}
/// @brief PDB-named `combase!RoInitializeASTA` (verified SysWOW64 `_RoInitializeASTA@0` / C++ `@@YAXXZ`). (ord=134 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_134 = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_134, LoadError> ResolveOrdinal_134() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_134>(s_cache, ModuleName, 134U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_134() noexcept
{
    const auto fn = ResolveOrdinal_134();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=135 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_135 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_135, LoadError> ResolveOrdinal_135() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_135>(s_cache, ModuleName, 135U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_135(void* context, void* context2, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_135();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=136 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_136 = std::uintptr_t(CBNT_WINAPI*)(void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_136, LoadError> ResolveOrdinal_136() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_136>(s_cache, ModuleName, 136U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_136(void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_136();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer);
}
/// @brief PDB-named `combase!CoDisableASTACallReentrancyGuardForSTAByDefault` (verified SysWOW64 `_CoDisableASTACallReentrancyGuardForSTAByDefault@0` / C++ `@@YAXXZ`). (ord=137 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_137 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_137, LoadError> ResolveOrdinal_137() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_137>(s_cache, ModuleName, 137U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_137() noexcept
{
    const auto fn = ResolveOrdinal_137();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=138 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_138 = void(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_138, LoadError> ResolveOrdinal_138() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_138>(s_cache, ModuleName, 138U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_138(void* context) noexcept
{
    const auto fn = ResolveOrdinal_138();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=139 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_139 = std::int32_t(CBNT_WINAPI*)(void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_139, LoadError> ResolveOrdinal_139() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_139>(s_cache, ModuleName, 139U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_139(void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_139();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=140 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_140 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_140, LoadError> ResolveOrdinal_140() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_140>(s_cache, ModuleName, 140U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_140(void* context, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_140();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=141 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_141 = void(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_141, LoadError> ResolveOrdinal_141() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_141>(s_cache, ModuleName, 141U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_141(void* context) noexcept
{
    const auto fn = ResolveOrdinal_141();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief ICF-folded constant-return/no-op stub verified by SysWOW64 ret 4 & Build 26340 body. (ord=142 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_142 = void(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnOrdinal_142, LoadError> ResolveOrdinal_142() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_142>(s_cache, ModuleName, 142U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_142(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveOrdinal_142();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=143 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_143 = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t* outValue, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_143, LoadError> ResolveOrdinal_143() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_143>(s_cache, ModuleName, 143U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_143(void* context, std::uint32_t* outValue, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_143();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outValue, context2);
}
/// @brief PDB-named `combase!CoVrfComVerifierIsEnabled` (verified SysWOW64 `_CoVrfComVerifierIsEnabled@0` / C++ `@@YAXXZ`). (ord=145 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_145 = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_145, LoadError> ResolveOrdinal_145() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_145>(s_cache, ModuleName, 145U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_145() noexcept
{
    const auto fn = ResolveOrdinal_145();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=146 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_146 = void(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_146, LoadError> ResolveOrdinal_146() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_146>(s_cache, ModuleName, 146U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_146(void* context) noexcept
{
    const auto fn = ResolveOrdinal_146();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief RSDS combase.pdb RoActivateInstanceAsUser (16B stdcall with 8B ULONGLONG userContext). (ord=147 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_147 = std::int32_t(CBNT_WINAPI*)(void* activatableClassId, std::uint64_t userContext, void** instance);
[[nodiscard]] inline std::expected<TFnOrdinal_147, LoadError> ResolveOrdinal_147() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_147>(s_cache, ModuleName, 147U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_147(void* activatableClassId, std::uint64_t userContext, void** instance) noexcept
{
    const auto fn = ResolveOrdinal_147();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(activatableClassId, userContext, instance);
}
/// @brief RSDS combase.pdb RoGetActivationFactoryAsUser (20B stdcall with 8B ULONGLONG userContext). (ord=148 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_148 = std::int32_t(CBNT_WINAPI*)(void* activatableClassId, std::uint64_t userContext, const GUID* iid, void** factory);
[[nodiscard]] inline std::expected<TFnOrdinal_148, LoadError> ResolveOrdinal_148() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_148>(s_cache, ModuleName, 148U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_148(void* activatableClassId, std::uint64_t userContext, const GUID* iid, void** factory) noexcept
{
    const auto fn = ResolveOrdinal_148();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(activatableClassId, userContext, iid, factory);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=149 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_149 = void(CBNT_WINAPI*)(void* context, std::uint16_t wordValue, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_149, LoadError> ResolveOrdinal_149() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_149>(s_cache, ModuleName, 149U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_149(void* context, std::uint16_t wordValue, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_149();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, wordValue, flags);
    return {};
}
/// @brief PDB-named `combase!CoSuppressExceptionReporting` (verified SysWOW64 `_CoSuppressExceptionReporting@0` / C++ `@@YAXXZ`). (ord=150 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_150 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_150, LoadError> ResolveOrdinal_150() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_150>(s_cache, ModuleName, 150U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_150() noexcept
{
    const auto fn = ResolveOrdinal_150();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief PDB-named `combase!CoReleaseCachedRuntimeBrokerReferences` (verified SysWOW64 `_CoReleaseCachedRuntimeBrokerReferences@0` / C++ `@@YAXXZ`). (ord=151 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_151 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_151, LoadError> ResolveOrdinal_151() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_151>(s_cache, ModuleName, 151U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_151() noexcept
{
    const auto fn = ResolveOrdinal_151();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=152 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_152 = void(CBNT_WINAPI*)(void* context, std::uint16_t wordValue, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_152, LoadError> ResolveOrdinal_152() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_152>(s_cache, ModuleName, 152U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_152(void* context, std::uint16_t wordValue, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_152();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, wordValue, flags);
    return {};
}
/// @brief RSDS combase.pdb RoGetRegistrationStoreContext (20B stdcall). (ord=153 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_153 = std::int32_t(CBNT_WINAPI*)(std::int32_t scope, HANDLE userToken, std::uint32_t flags, const GUID* iid, void** outContext);
[[nodiscard]] inline std::expected<TFnOrdinal_153, LoadError> ResolveOrdinal_153() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_153>(s_cache, ModuleName, 153U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_153(std::int32_t scope, HANDLE userToken, std::uint32_t flags, const GUID* iid, void** outContext) noexcept
{
    const auto fn = ResolveOrdinal_153();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(scope, userToken, flags, iid, outContext);
}
/// @brief RSDS combase.pdb CoCreateInstanceAsUser (28B stdcall with 8B ULONGLONG userContext). (ord=154 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_154 = std::int32_t(CBNT_WINAPI*)(const GUID* clsid, void* outerUnknown, std::uint32_t clsContext, std::uint64_t userContext, const GUID* iid, void** outObject);
[[nodiscard]] inline std::expected<TFnOrdinal_154, LoadError> ResolveOrdinal_154() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_154>(s_cache, ModuleName, 154U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_154(const GUID* clsid, void* outerUnknown, std::uint32_t clsContext, std::uint64_t userContext, const GUID* iid, void** outObject) noexcept
{
    const auto fn = ResolveOrdinal_154();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, outerUnknown, clsContext, userContext, iid, outObject);
}
/// @brief PDB-named `combase!CoIsExceptionReportingSuppressed` (verified SysWOW64 `_CoIsExceptionReportingSuppressed@0` / C++ `@@YAXXZ`). (ord=155 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_155 = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_155, LoadError> ResolveOrdinal_155() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_155>(s_cache, ModuleName, 155U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_155() noexcept
{
    const auto fn = ResolveOrdinal_155();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=156 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_156 = void(CBNT_WINAPI*)(std::int32_t value, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_156, LoadError> ResolveOrdinal_156() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_156>(s_cache, ModuleName, 156U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_156(std::int32_t value, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_156();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(value, flags);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=157 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_157 = std::int32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_157, LoadError> ResolveOrdinal_157() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_157>(s_cache, ModuleName, 157U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_157(void* context) noexcept
{
    const auto fn = ResolveOrdinal_157();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=158 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_158 = std::int32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_158, LoadError> ResolveOrdinal_158() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_158>(s_cache, ModuleName, 158U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_158(void* context) noexcept
{
    const auto fn = ResolveOrdinal_158();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=159 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_159 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, std::uint32_t flags, std::uintptr_t contextValue, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_159, LoadError> ResolveOrdinal_159() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_159>(s_cache, ModuleName, 159U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_159(void* context, void* context2, std::uint32_t flags, std::uintptr_t contextValue, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_159();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, flags, contextValue, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=160 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_160 = std::int32_t(CBNT_WINAPI*)(void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_160, LoadError> ResolveOrdinal_160() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_160>(s_cache, ModuleName, 160U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_160(void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_160();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer);
}
/// @brief PDB-named `combase!CoTestWaitForCallTracingEnabled` (verified SysWOW64 `_CoTestWaitForCallTracingEnabled@0` / C++ `@@YAXXZ`). (ord=161 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_161 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_161, LoadError> ResolveOrdinal_161() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_161>(s_cache, ModuleName, 161U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_161() noexcept
{
    const auto fn = ResolveOrdinal_161();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief PDB-named `combase!RoInitializeBridgeSTA` (verified SysWOW64 `_RoInitializeBridgeSTA@0` / C++ `@@YAXXZ`). (ord=162 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_162 = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_162, LoadError> ResolveOrdinal_162() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_162>(s_cache, ModuleName, 162U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_162() noexcept
{
    const auto fn = ResolveOrdinal_162();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief PDB-named `combase!CoEnableAutomaticClientDependencyCreation` (verified SysWOW64 `_CoEnableAutomaticClientDependencyCreation@0` / C++ `@@YAXXZ`). (ord=163 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_163 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_163, LoadError> ResolveOrdinal_163() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_163>(s_cache, ModuleName, 163U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_163() noexcept
{
    const auto fn = ResolveOrdinal_163();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=164 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_164 = const char*(CBNT_WINAPI*)(std::uintptr_t contextValue, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_164, LoadError> ResolveOrdinal_164() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_164>(s_cache, ModuleName, 164U);
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeOrdinal_164(std::uintptr_t contextValue, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_164();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=165 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_165 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_165, LoadError> ResolveOrdinal_165() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_165>(s_cache, ModuleName, 165U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_165(std::uintptr_t contextValue, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_165();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=166 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_166 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_166, LoadError> ResolveOrdinal_166() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_166>(s_cache, ModuleName, 166U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_166(std::uintptr_t contextValue, void* context) noexcept
{
    const auto fn = ResolveOrdinal_166();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=167 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_167 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_167, LoadError> ResolveOrdinal_167() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_167>(s_cache, ModuleName, 167U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_167(void* context, void* context2, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_167();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=168 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_168 = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_168, LoadError> ResolveOrdinal_168() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_168>(s_cache, ModuleName, 168U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_168(void* context, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_168();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=169 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_169 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, wchar_t* buffer, wchar_t* buffer2, wchar_t* buffer3);
[[nodiscard]] inline std::expected<TFnOrdinal_169, LoadError> ResolveOrdinal_169() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_169>(s_cache, ModuleName, 169U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_169(void* context, void* context2, wchar_t* buffer, wchar_t* buffer2, wchar_t* buffer3) noexcept
{
    const auto fn = ResolveOrdinal_169();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, buffer, buffer2, buffer3);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=170 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_170 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, wchar_t* buffer);
[[nodiscard]] inline std::expected<TFnOrdinal_170, LoadError> ResolveOrdinal_170() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_170>(s_cache, ModuleName, 170U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_170(void* context, void* context2, wchar_t* buffer) noexcept
{
    const auto fn = ResolveOrdinal_170();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, buffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=171 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_171 = void*(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_171, LoadError> ResolveOrdinal_171() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_171>(s_cache, ModuleName, 171U);
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeOrdinal_171(void* context) noexcept
{
    const auto fn = ResolveOrdinal_171();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=172 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_172 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, const void* inputBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_172, LoadError> ResolveOrdinal_172() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_172>(s_cache, ModuleName, 172U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_172(std::uint32_t flags, const void* inputBuffer) noexcept
{
    const auto fn = ResolveOrdinal_172();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, inputBuffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=173 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_173 = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnOrdinal_173, LoadError> ResolveOrdinal_173() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_173>(s_cache, ModuleName, 173U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_173(std::uint32_t* outValue, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveOrdinal_173();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outQword);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=174 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_174 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, const void* inputBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_174, LoadError> ResolveOrdinal_174() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_174>(s_cache, ModuleName, 174U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_174(std::uint32_t flags, const void* inputBuffer) noexcept
{
    const auto fn = ResolveOrdinal_174();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, inputBuffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=175 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_175 = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnOrdinal_175, LoadError> ResolveOrdinal_175() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_175>(s_cache, ModuleName, 175U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_175(std::uint32_t* outValue, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveOrdinal_175();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outQword);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=176 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_176 = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_176, LoadError> ResolveOrdinal_176() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_176>(s_cache, ModuleName, 176U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_176(std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_176();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief PDB-named `combase!SetChainRestrictedErrors` (verified SysWOW64 `_SetChainRestrictedErrors@0` / C++ `@@YAXXZ`). (ord=177 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_177 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_177, LoadError> ResolveOrdinal_177() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_177>(s_cache, ModuleName, 177U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_177() noexcept
{
    const auto fn = ResolveOrdinal_177();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief PDB-named `combase!ClearChainRestrictedErrors` (verified SysWOW64 `_ClearChainRestrictedErrors@0` / C++ `@@YAXXZ`). (ord=178 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_178 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_178, LoadError> ResolveOrdinal_178() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_178>(s_cache, ModuleName, 178U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_178() noexcept
{
    const auto fn = ResolveOrdinal_178();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=179 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_179 = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_179, LoadError> ResolveOrdinal_179() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_179>(s_cache, ModuleName, 179U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_179(std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_179();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=180 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_180 = std::uintptr_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_180, LoadError> ResolveOrdinal_180() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_180>(s_cache, ModuleName, 180U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_180(void* context) noexcept
{
    const auto fn = ResolveOrdinal_180();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=181 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_181 = std::uintptr_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_181, LoadError> ResolveOrdinal_181() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_181>(s_cache, ModuleName, 181U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_181(void* context) noexcept
{
    const auto fn = ResolveOrdinal_181();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief PDB-named `combase!CoTestSetUseContainerErrorInformationLocalPropagation` (verified SysWOW64 `_CoTestSetUseContainerErrorInformationLocalPropagation@0` / C++ `@@YAXXZ`). (ord=182 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_182 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_182, LoadError> ResolveOrdinal_182() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_182>(s_cache, ModuleName, 182U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_182() noexcept
{
    const auto fn = ResolveOrdinal_182();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `Ordinal #183` (ord=183 | minBuild=26100 | abi=pe_data_export).
[[nodiscard]] inline std::expected<const void*, LoadError> ResolveOrdinal_183Data() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<const void*>(s_cache, ModuleName, 183U);
}
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_183Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<void*>(s_cache, ModuleName, 183U);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=184 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_184 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_184, LoadError> ResolveOrdinal_184() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_184>(s_cache, ModuleName, 184U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_184(void* context, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_184();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=185 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_185 = std::uintptr_t(CBNT_WINAPI*)(std::uint8_t* outputData, std::uint32_t flags, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_185, LoadError> ResolveOrdinal_185() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_185>(s_cache, ModuleName, 185U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_185(std::uint8_t* outputData, std::uint32_t flags, void* context) noexcept
{
    const auto fn = ResolveOrdinal_185();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputData, flags, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=186 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_186 = std::uint8_t*(CBNT_WINAPI*)(std::uint8_t* outputData, std::uint32_t* outValue, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_186, LoadError> ResolveOrdinal_186() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_186>(s_cache, ModuleName, 186U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_186(std::uint8_t* outputData, std::uint32_t* outValue, void* context) noexcept
{
    const auto fn = ResolveOrdinal_186();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputData, outValue, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=187 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_187 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint8_t* outputData, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_187, LoadError> ResolveOrdinal_187() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_187>(s_cache, ModuleName, 187U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_187(std::uint32_t* outValue, std::uint8_t* outputData, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_187();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outputData, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=188 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_188 = std::uint8_t(CBNT_WINAPI*)(std::uint8_t* outputData, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_188, LoadError> ResolveOrdinal_188() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_188>(s_cache, ModuleName, 188U);
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeOrdinal_188(std::uint8_t* outputData, void* context) noexcept
{
    const auto fn = ResolveOrdinal_188();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputData, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=189 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_189 = std::uintptr_t(CBNT_WINAPI*)(std::uint8_t* outputData, std::uint32_t flags, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_189, LoadError> ResolveOrdinal_189() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_189>(s_cache, ModuleName, 189U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_189(std::uint8_t* outputData, std::uint32_t flags, void* context) noexcept
{
    const auto fn = ResolveOrdinal_189();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputData, flags, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=190 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_190 = std::uint8_t*(CBNT_WINAPI*)(std::uint8_t* outputData, std::uint8_t* outputData2, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_190, LoadError> ResolveOrdinal_190() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_190>(s_cache, ModuleName, 190U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_190(std::uint8_t* outputData, std::uint8_t* outputData2, void* context) noexcept
{
    const auto fn = ResolveOrdinal_190();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputData, outputData2, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=191 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_191 = std::uint32_t*(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint8_t* outputData, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_191, LoadError> ResolveOrdinal_191() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_191>(s_cache, ModuleName, 191U);
}
[[nodiscard]] inline std::expected<std::uint32_t*, LoadError> InvokeOrdinal_191(std::uint32_t* outValue, std::uint8_t* outputData, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_191();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outputData, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=192 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_192 = std::uint8_t(CBNT_WINAPI*)(std::uint8_t* outputData, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_192, LoadError> ResolveOrdinal_192() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_192>(s_cache, ModuleName, 192U);
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeOrdinal_192(std::uint8_t* outputData, void* context) noexcept
{
    const auto fn = ResolveOrdinal_192();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputData, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=193 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_193 = std::uintptr_t(CBNT_WINAPI*)(std::uint8_t* outputData, std::uint32_t flags, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_193, LoadError> ResolveOrdinal_193() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_193>(s_cache, ModuleName, 193U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_193(std::uint8_t* outputData, std::uint32_t flags, void* context) noexcept
{
    const auto fn = ResolveOrdinal_193();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputData, flags, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=194 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_194 = std::uint8_t*(CBNT_WINAPI*)(std::uint8_t* outputData, std::uint32_t* outValue, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_194, LoadError> ResolveOrdinal_194() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_194>(s_cache, ModuleName, 194U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_194(std::uint8_t* outputData, std::uint32_t* outValue, void* context) noexcept
{
    const auto fn = ResolveOrdinal_194();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputData, outValue, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=195 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_195 = const std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint8_t* outputData, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_195, LoadError> ResolveOrdinal_195() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_195>(s_cache, ModuleName, 195U);
}
[[nodiscard]] inline std::expected<const std::uint8_t*, LoadError> InvokeOrdinal_195(std::uint32_t* outValue, std::uint8_t* outputData, void* context) noexcept
{
    const auto fn = ResolveOrdinal_195();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outputData, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=196 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_196 = std::uint8_t(CBNT_WINAPI*)(std::uint8_t* outputData, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_196, LoadError> ResolveOrdinal_196() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_196>(s_cache, ModuleName, 196U);
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeOrdinal_196(std::uint8_t* outputData, void* context) noexcept
{
    const auto fn = ResolveOrdinal_196();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputData, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=197 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_197 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t flags, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_197, LoadError> ResolveOrdinal_197() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_197>(s_cache, ModuleName, 197U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_197(std::uint32_t* outValue, std::uint32_t flags, void* context) noexcept
{
    const auto fn = ResolveOrdinal_197();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, flags, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=198 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_198 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint8_t* outputData, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_198, LoadError> ResolveOrdinal_198() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_198>(s_cache, ModuleName, 198U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_198(std::uint32_t* outValue, std::uint8_t* outputData, void* context) noexcept
{
    const auto fn = ResolveOrdinal_198();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outputData, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=199 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_199 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint8_t* outputData, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_199, LoadError> ResolveOrdinal_199() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_199>(s_cache, ModuleName, 199U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_199(std::uint32_t* outValue, std::uint8_t* outputData, void* context) noexcept
{
    const auto fn = ResolveOrdinal_199();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outputData, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=200 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_200 = void(CBNT_WINAPI*)(std::uint32_t* outValue, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_200, LoadError> ResolveOrdinal_200() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_200>(s_cache, ModuleName, 200U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_200(std::uint32_t* outValue, void* context) noexcept
{
    const auto fn = ResolveOrdinal_200();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outValue, context);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=201 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_201 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t flags, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_201, LoadError> ResolveOrdinal_201() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_201>(s_cache, ModuleName, 201U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_201(std::uint32_t* outValue, std::uint32_t flags, void* context) noexcept
{
    const auto fn = ResolveOrdinal_201();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, flags, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=202 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_202 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint8_t* outputData, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_202, LoadError> ResolveOrdinal_202() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_202>(s_cache, ModuleName, 202U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_202(std::uint32_t* outValue, std::uint8_t* outputData, void* context) noexcept
{
    const auto fn = ResolveOrdinal_202();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outputData, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=203 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_203 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint8_t* outputData, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_203, LoadError> ResolveOrdinal_203() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_203>(s_cache, ModuleName, 203U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_203(std::uint32_t* outValue, std::uint8_t* outputData, void* context) noexcept
{
    const auto fn = ResolveOrdinal_203();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outputData, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=204 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_204 = void(CBNT_WINAPI*)(std::uint32_t* outValue, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_204, LoadError> ResolveOrdinal_204() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_204>(s_cache, ModuleName, 204U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_204(std::uint32_t* outValue, void* context) noexcept
{
    const auto fn = ResolveOrdinal_204();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outValue, context);
    return {};
}
/// @brief PDB-named `combase!HENHMETAFILE_UserSize64` (standard MIDL UserSize64 ABI). (ord=205 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_205 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* flags, std::uint32_t offset, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_205, LoadError> ResolveOrdinal_205() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_205>(s_cache, ModuleName, 205U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_205(std::uint32_t* flags, std::uint32_t offset, void* value) noexcept
{
    const auto fn = ResolveOrdinal_205();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, offset, value);
}
/// @brief PDB-named `combase!HENHMETAFILE_UserMarshal64` (standard MIDL UserMarshal/Unmarshal64 ABI). (ord=206 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_206 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* flags, std::uint8_t* buffer, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_206, LoadError> ResolveOrdinal_206() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_206>(s_cache, ModuleName, 206U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_206(std::uint32_t* flags, std::uint8_t* buffer, void* value) noexcept
{
    const auto fn = ResolveOrdinal_206();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, buffer, value);
}
/// @brief PDB-named `combase!HENHMETAFILE_UserUnmarshal64` (standard MIDL UserMarshal/Unmarshal64 ABI). (ord=207 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_207 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* flags, std::uint8_t* buffer, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_207, LoadError> ResolveOrdinal_207() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_207>(s_cache, ModuleName, 207U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_207(std::uint32_t* flags, std::uint8_t* buffer, void* value) noexcept
{
    const auto fn = ResolveOrdinal_207();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, buffer, value);
}
/// @brief PDB-named `combase!HENHMETAFILE_UserFree` (standard MIDL UserFree/UserFree64 ABI). (ord=208 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_208 = void(CBNT_WINAPI*)(std::uint32_t* flags, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_208, LoadError> ResolveOrdinal_208() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_208>(s_cache, ModuleName, 208U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_208(std::uint32_t* flags, void* value) noexcept
{
    const auto fn = ResolveOrdinal_208();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags, value);
    return {};
}
/// @brief PDB-named `combase!HMETAFILEPICT_UserSize64` (standard MIDL UserSize64 ABI). (ord=209 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_209 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* flags, std::uint32_t offset, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_209, LoadError> ResolveOrdinal_209() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_209>(s_cache, ModuleName, 209U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_209(std::uint32_t* flags, std::uint32_t offset, void* value) noexcept
{
    const auto fn = ResolveOrdinal_209();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, offset, value);
}
/// @brief PDB-named `combase!HMETAFILEPICT_UserMarshal64` (standard MIDL UserMarshal/Unmarshal64 ABI). (ord=210 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_210 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* flags, std::uint8_t* buffer, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_210, LoadError> ResolveOrdinal_210() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_210>(s_cache, ModuleName, 210U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_210(std::uint32_t* flags, std::uint8_t* buffer, void* value) noexcept
{
    const auto fn = ResolveOrdinal_210();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, buffer, value);
}
/// @brief PDB-named `combase!HMETAFILEPICT_UserUnmarshal64` (standard MIDL UserMarshal/Unmarshal64 ABI). (ord=211 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_211 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* flags, std::uint8_t* buffer, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_211, LoadError> ResolveOrdinal_211() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_211>(s_cache, ModuleName, 211U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_211(std::uint32_t* flags, std::uint8_t* buffer, void* value) noexcept
{
    const auto fn = ResolveOrdinal_211();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, buffer, value);
}
/// @brief PDB-named `combase!HMETAFILEPICT_UserFree` (standard MIDL UserFree/UserFree64 ABI). (ord=212 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_212 = void(CBNT_WINAPI*)(std::uint32_t* flags, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_212, LoadError> ResolveOrdinal_212() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_212>(s_cache, ModuleName, 212U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_212(std::uint32_t* flags, void* value) noexcept
{
    const auto fn = ResolveOrdinal_212();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags, value);
    return {};
}
/// @brief PDB-named `combase!HMETAFILE_UserSize64` (standard MIDL UserSize64 ABI). (ord=213 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_213 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* flags, std::uint32_t offset, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_213, LoadError> ResolveOrdinal_213() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_213>(s_cache, ModuleName, 213U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_213(std::uint32_t* flags, std::uint32_t offset, void* value) noexcept
{
    const auto fn = ResolveOrdinal_213();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, offset, value);
}
/// @brief PDB-named `combase!HMETAFILE_UserMarshal64` (standard MIDL UserMarshal/Unmarshal64 ABI). (ord=214 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_214 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* flags, std::uint8_t* buffer, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_214, LoadError> ResolveOrdinal_214() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_214>(s_cache, ModuleName, 214U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_214(std::uint32_t* flags, std::uint8_t* buffer, void* value) noexcept
{
    const auto fn = ResolveOrdinal_214();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, buffer, value);
}
/// @brief PDB-named `combase!HMETAFILE_UserUnmarshal64` (standard MIDL UserMarshal/Unmarshal64 ABI). (ord=215 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_215 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* flags, std::uint8_t* buffer, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_215, LoadError> ResolveOrdinal_215() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_215>(s_cache, ModuleName, 215U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_215(std::uint32_t* flags, std::uint8_t* buffer, void* value) noexcept
{
    const auto fn = ResolveOrdinal_215();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, buffer, value);
}
/// @brief PDB-named `combase!HMETAFILE_UserFree64` (standard MIDL UserFree/UserFree64 ABI). (ord=216 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_216 = void(CBNT_WINAPI*)(std::uint32_t* flags, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_216, LoadError> ResolveOrdinal_216() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_216>(s_cache, ModuleName, 216U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_216(std::uint32_t* flags, void* value) noexcept
{
    const auto fn = ResolveOrdinal_216();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags, value);
    return {};
}
/// @brief PDB-named `combase!SNB_UserSize64` (standard MIDL UserSize64 ABI). (ord=217 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_217 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* flags, std::uint32_t offset, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_217, LoadError> ResolveOrdinal_217() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_217>(s_cache, ModuleName, 217U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_217(std::uint32_t* flags, std::uint32_t offset, void* value) noexcept
{
    const auto fn = ResolveOrdinal_217();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, offset, value);
}
/// @brief PDB-named `combase!SNB_UserMarshal64` (standard MIDL UserMarshal/Unmarshal64 ABI). (ord=218 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_218 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* flags, std::uint8_t* buffer, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_218, LoadError> ResolveOrdinal_218() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_218>(s_cache, ModuleName, 218U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_218(std::uint32_t* flags, std::uint8_t* buffer, void* value) noexcept
{
    const auto fn = ResolveOrdinal_218();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, buffer, value);
}
/// @brief PDB-named `combase!SNB_UserUnmarshal64` (standard MIDL UserMarshal/Unmarshal64 ABI). (ord=219 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_219 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* flags, std::uint8_t* buffer, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_219, LoadError> ResolveOrdinal_219() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_219>(s_cache, ModuleName, 219U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_219(std::uint32_t* flags, std::uint8_t* buffer, void* value) noexcept
{
    const auto fn = ResolveOrdinal_219();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, buffer, value);
}
/// @brief PDB-named `combase!SNB_UserFree64` (standard MIDL UserFree/UserFree64 ABI). (ord=220 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_220 = void(CBNT_WINAPI*)(std::uint32_t* flags, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_220, LoadError> ResolveOrdinal_220() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_220>(s_cache, ModuleName, 220U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_220(std::uint32_t* flags, void* value) noexcept
{
    const auto fn = ResolveOrdinal_220();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags, value);
    return {};
}
/// @brief PDB-named `combase!STGMEDIUM_UserSize64` (standard MIDL UserSize64 ABI). (ord=221 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_221 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* flags, std::uint32_t offset, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_221, LoadError> ResolveOrdinal_221() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_221>(s_cache, ModuleName, 221U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_221(std::uint32_t* flags, std::uint32_t offset, void* value) noexcept
{
    const auto fn = ResolveOrdinal_221();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, offset, value);
}
/// @brief PDB-named `combase!STGMEDIUM_UserMarshal64` (standard MIDL UserMarshal/Unmarshal64 ABI). (ord=222 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_222 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* flags, std::uint8_t* buffer, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_222, LoadError> ResolveOrdinal_222() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_222>(s_cache, ModuleName, 222U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_222(std::uint32_t* flags, std::uint8_t* buffer, void* value) noexcept
{
    const auto fn = ResolveOrdinal_222();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, buffer, value);
}
/// @brief PDB-named `combase!STGMEDIUM_UserUnmarshal64` (standard MIDL UserMarshal/Unmarshal64 ABI). (ord=223 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_223 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* flags, std::uint8_t* buffer, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_223, LoadError> ResolveOrdinal_223() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_223>(s_cache, ModuleName, 223U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_223(std::uint32_t* flags, std::uint8_t* buffer, void* value) noexcept
{
    const auto fn = ResolveOrdinal_223();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, buffer, value);
}
/// @brief PDB-named `combase!STGMEDIUM_UserFree64` (standard MIDL UserFree/UserFree64 ABI). (ord=224 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_224 = void(CBNT_WINAPI*)(std::uint32_t* flags, void* value);
[[nodiscard]] inline std::expected<TFnOrdinal_224, LoadError> ResolveOrdinal_224() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_224>(s_cache, ModuleName, 224U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_224(std::uint32_t* flags, void* value) noexcept
{
    const auto fn = ResolveOrdinal_224();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags, value);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=225 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_225 = void(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_225, LoadError> ResolveOrdinal_225() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_225>(s_cache, ModuleName, 225U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_225(void* context) noexcept
{
    const auto fn = ResolveOrdinal_225();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=226 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_226 = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_226, LoadError> ResolveOrdinal_226() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_226>(s_cache, ModuleName, 226U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_226(void* context, std::int32_t value, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_226();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=227 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_227 = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, void* context, std::uint32_t flags, void* context2, void* context3, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_227, LoadError> ResolveOrdinal_227() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_227>(s_cache, ModuleName, 227U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_227(wchar_t* buffer, void* context, std::uint32_t flags, void* context2, void* context3, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_227();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, context, flags, context2, context3, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=228 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_228 = void(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_228, LoadError> ResolveOrdinal_228() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_228>(s_cache, ModuleName, 228U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_228(std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_228();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags);
    return {};
}
/// @brief PDB-named `combase!CoTestDisableCatalogPackageRegistrationChecks` (verified SysWOW64 `_CoTestDisableCatalogPackageRegistrationChecks@0` / C++ `@@YAXXZ`). (ord=229 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_229 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_229, LoadError> ResolveOrdinal_229() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_229>(s_cache, ModuleName, 229U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_229() noexcept
{
    const auto fn = ResolveOrdinal_229();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=230 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_230 = const char*(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_230, LoadError> ResolveOrdinal_230() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_230>(s_cache, ModuleName, 230U);
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeOrdinal_230(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_230();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Verified via combase.pdb `?GetInternalSourceMarshalingContextAttribute@@YAJW4CO_MARSHALING_CONTEXT_ATTRIBUTES@@PEA_K@Z`. (ord=231 | minBuild=26340 | abi=manual_oracle_verified)
using TFnOrdinal_231 = std::int32_t(CBNT_WINAPI*)(std::uint32_t attribute, std::uint64_t* attributeValue);
[[nodiscard]] inline std::expected<TFnOrdinal_231, LoadError> ResolveOrdinal_231() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_231>(s_cache, ModuleName, 231U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_231(std::uint32_t attribute, std::uint64_t* attributeValue) noexcept
{
    const auto fn = ResolveOrdinal_231();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(attribute, attributeValue);
}
/// @brief Verified via combase.pdb `?FindMarshalingContextAttribute@@YA_N_KPEBUMarshalingContextAttributeValue@@W4CO_MARSHALING_CONTEXT_ATTRIBUTES@@PEA_K@Z`. (ord=232 | minBuild=26340 | abi=manual_oracle_verified)
using TFnOrdinal_232 = bool(CBNT_WINAPI*)(std::uint64_t count, const void* attributes, std::uint32_t attribute, std::uint64_t* attributeValue);
[[nodiscard]] inline std::expected<TFnOrdinal_232, LoadError> ResolveOrdinal_232() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_232>(s_cache, ModuleName, 232U);
}
[[nodiscard]] inline std::expected<bool, LoadError> InvokeOrdinal_232(std::uint64_t count, const void* attributes, std::uint32_t attribute, std::uint64_t* attributeValue) noexcept
{
    const auto fn = ResolveOrdinal_232();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(count, attributes, attribute, attributeValue);
}
/// @brief Dynamic wrapper for `CLIPFORMAT_UserFree` (ord=85 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCLIPFORMAT_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint16_t* userObject);
[[nodiscard]] inline std::expected<TFnCLIPFORMAT_UserFree, LoadError> ResolveCLIPFORMAT_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLIPFORMAT_UserFree>(s_cache, ModuleName, "CLIPFORMAT_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCLIPFORMAT_UserFree(std::uint32_t* rpcFlags, std::uint16_t* userObject) noexcept
{
    const auto fn = ResolveCLIPFORMAT_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `CLIPFORMAT_UserFree64` (ord=89 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnCLIPFORMAT_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint16_t* userObject);
[[nodiscard]] inline std::expected<TFnCLIPFORMAT_UserFree64, LoadError> ResolveCLIPFORMAT_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLIPFORMAT_UserFree64>(s_cache, ModuleName, "CLIPFORMAT_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCLIPFORMAT_UserFree64(std::uint32_t* rpcFlags, std::uint16_t* userObject) noexcept
{
    const auto fn = ResolveCLIPFORMAT_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `CLIPFORMAT_UserMarshal` (ord=91 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCLIPFORMAT_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject);
[[nodiscard]] inline std::expected<TFnCLIPFORMAT_UserMarshal, LoadError> ResolveCLIPFORMAT_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLIPFORMAT_UserMarshal>(s_cache, ModuleName, "CLIPFORMAT_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeCLIPFORMAT_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject) noexcept
{
    const auto fn = ResolveCLIPFORMAT_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `CLIPFORMAT_UserMarshal64` (ord=94 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnCLIPFORMAT_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject);
[[nodiscard]] inline std::expected<TFnCLIPFORMAT_UserMarshal64, LoadError> ResolveCLIPFORMAT_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLIPFORMAT_UserMarshal64>(s_cache, ModuleName, "CLIPFORMAT_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeCLIPFORMAT_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject) noexcept
{
    const auto fn = ResolveCLIPFORMAT_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `CLIPFORMAT_UserSize` (ord=105 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCLIPFORMAT_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, std::uint16_t* userObject);
[[nodiscard]] inline std::expected<TFnCLIPFORMAT_UserSize, LoadError> ResolveCLIPFORMAT_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLIPFORMAT_UserSize>(s_cache, ModuleName, "CLIPFORMAT_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCLIPFORMAT_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, std::uint16_t* userObject) noexcept
{
    const auto fn = ResolveCLIPFORMAT_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `CLIPFORMAT_UserSize64` (ord=106 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnCLIPFORMAT_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, std::uint16_t* userObject);
[[nodiscard]] inline std::expected<TFnCLIPFORMAT_UserSize64, LoadError> ResolveCLIPFORMAT_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLIPFORMAT_UserSize64>(s_cache, ModuleName, "CLIPFORMAT_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCLIPFORMAT_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, std::uint16_t* userObject) noexcept
{
    const auto fn = ResolveCLIPFORMAT_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `CLIPFORMAT_UserUnmarshal` (ord=107 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCLIPFORMAT_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject);
[[nodiscard]] inline std::expected<TFnCLIPFORMAT_UserUnmarshal, LoadError> ResolveCLIPFORMAT_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLIPFORMAT_UserUnmarshal>(s_cache, ModuleName, "CLIPFORMAT_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeCLIPFORMAT_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject) noexcept
{
    const auto fn = ResolveCLIPFORMAT_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `CLIPFORMAT_UserUnmarshal64` (ord=108 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnCLIPFORMAT_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject);
[[nodiscard]] inline std::expected<TFnCLIPFORMAT_UserUnmarshal64, LoadError> ResolveCLIPFORMAT_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLIPFORMAT_UserUnmarshal64>(s_cache, ModuleName, "CLIPFORMAT_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeCLIPFORMAT_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, std::uint16_t* userObject) noexcept
{
    const auto fn = ResolveCLIPFORMAT_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `CLSIDFromOle1Class` (ord=109 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnCLSIDFromOle1Class = std::int32_t(CBNT_WINAPI*)(wchar_t* str, void* clsid, std::int32_t fForceAssign);
[[nodiscard]] inline std::expected<TFnCLSIDFromOle1Class, LoadError> ResolveCLSIDFromOle1Class() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLSIDFromOle1Class>(s_cache, ModuleName, "CLSIDFromOle1Class");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCLSIDFromOle1Class(wchar_t* str, void* clsid, std::int32_t fForceAssign) noexcept
{
    const auto fn = ResolveCLSIDFromOle1Class();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, clsid, fForceAssign);
}
/// @brief Dynamic wrapper for `CLSIDFromProgID` (ord=113 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCLSIDFromProgID = std::int32_t(CBNT_WINAPI*)(const wchar_t* progID, GUID* clsid);
[[nodiscard]] inline std::expected<TFnCLSIDFromProgID, LoadError> ResolveCLSIDFromProgID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLSIDFromProgID>(s_cache, ModuleName, "CLSIDFromProgID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCLSIDFromProgID(const wchar_t* progID, GUID* clsid) noexcept
{
    const auto fn = ResolveCLSIDFromProgID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(progID, clsid);
}
/// @brief Dynamic wrapper for `CLSIDFromProgIDEx` (ord=114 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCLSIDFromProgIDEx = std::int32_t(CBNT_WINAPI*)(const wchar_t* progID, GUID* clsid);
[[nodiscard]] inline std::expected<TFnCLSIDFromProgIDEx, LoadError> ResolveCLSIDFromProgIDEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLSIDFromProgIDEx>(s_cache, ModuleName, "CLSIDFromProgIDEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCLSIDFromProgIDEx(const wchar_t* progID, GUID* clsid) noexcept
{
    const auto fn = ResolveCLSIDFromProgIDEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(progID, clsid);
}
/// @brief Dynamic wrapper for `CLSIDFromString` (ord=115 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCLSIDFromString = std::int32_t(CBNT_WINAPI*)(const wchar_t* str, GUID* pclsid);
[[nodiscard]] inline std::expected<TFnCLSIDFromString, LoadError> ResolveCLSIDFromString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCLSIDFromString>(s_cache, ModuleName, "CLSIDFromString");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCLSIDFromString(const wchar_t* str, GUID* pclsid) noexcept
{
    const auto fn = ResolveCLSIDFromString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, pclsid);
}
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer2_Connect` (ord=116 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCStdAsyncStubBuffer2_Connect = std::int32_t(CBNT_WINAPI*)(void* pthis, void* pUnkServer);
[[nodiscard]] inline std::expected<TFnCStdAsyncStubBuffer2_Connect, LoadError> ResolveCStdAsyncStubBuffer2_Connect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdAsyncStubBuffer2_Connect>(s_cache, ModuleName, "CStdAsyncStubBuffer2_Connect");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCStdAsyncStubBuffer2_Connect(void* pthis, void* pUnkServer) noexcept
{
    const auto fn = ResolveCStdAsyncStubBuffer2_Connect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pthis, pUnkServer);
}
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer2_Disconnect` (ord=117 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCStdAsyncStubBuffer2_Disconnect = void(CBNT_WINAPI*)(void* pthis);
[[nodiscard]] inline std::expected<TFnCStdAsyncStubBuffer2_Disconnect, LoadError> ResolveCStdAsyncStubBuffer2_Disconnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdAsyncStubBuffer2_Disconnect>(s_cache, ModuleName, "CStdAsyncStubBuffer2_Disconnect");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCStdAsyncStubBuffer2_Disconnect(void* pthis) noexcept
{
    const auto fn = ResolveCStdAsyncStubBuffer2_Disconnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pthis);
    return {};
}
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer2_Release` (ord=118 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCStdAsyncStubBuffer2_Release = std::uint32_t(CBNT_WINAPI*)(void* pthis);
[[nodiscard]] inline std::expected<TFnCStdAsyncStubBuffer2_Release, LoadError> ResolveCStdAsyncStubBuffer2_Release() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdAsyncStubBuffer2_Release>(s_cache, ModuleName, "CStdAsyncStubBuffer2_Release");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCStdAsyncStubBuffer2_Release(void* pthis) noexcept
{
    const auto fn = ResolveCStdAsyncStubBuffer2_Release();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pthis);
}
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer_AddRef` (ord=119 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCStdAsyncStubBuffer_AddRef = std::uint32_t(CBNT_WINAPI*)(void* pthis);
[[nodiscard]] inline std::expected<TFnCStdAsyncStubBuffer_AddRef, LoadError> ResolveCStdAsyncStubBuffer_AddRef() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdAsyncStubBuffer_AddRef>(s_cache, ModuleName, "CStdAsyncStubBuffer_AddRef");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCStdAsyncStubBuffer_AddRef(void* pthis) noexcept
{
    const auto fn = ResolveCStdAsyncStubBuffer_AddRef();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pthis);
}
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer_Connect` (ord=131 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCStdAsyncStubBuffer_Connect = std::int32_t(CBNT_WINAPI*)(void* pthis, void* pUnkServer);
[[nodiscard]] inline std::expected<TFnCStdAsyncStubBuffer_Connect, LoadError> ResolveCStdAsyncStubBuffer_Connect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdAsyncStubBuffer_Connect>(s_cache, ModuleName, "CStdAsyncStubBuffer_Connect");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCStdAsyncStubBuffer_Connect(void* pthis, void* pUnkServer) noexcept
{
    const auto fn = ResolveCStdAsyncStubBuffer_Connect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pthis, pUnkServer);
}
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer_Disconnect` (ord=132 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCStdAsyncStubBuffer_Disconnect = void(CBNT_WINAPI*)(void* pthis);
[[nodiscard]] inline std::expected<TFnCStdAsyncStubBuffer_Disconnect, LoadError> ResolveCStdAsyncStubBuffer_Disconnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdAsyncStubBuffer_Disconnect>(s_cache, ModuleName, "CStdAsyncStubBuffer_Disconnect");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCStdAsyncStubBuffer_Disconnect(void* pthis) noexcept
{
    const auto fn = ResolveCStdAsyncStubBuffer_Disconnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pthis);
    return {};
}
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer_Invoke` (ord=144 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnCStdAsyncStubBuffer_Invoke = std::int32_t(CBNT_WINAPI*)(void* pthis, void* prpcmsg, void* pRpcChannelBuffer);
[[nodiscard]] inline std::expected<TFnCStdAsyncStubBuffer_Invoke, LoadError> ResolveCStdAsyncStubBuffer_Invoke() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdAsyncStubBuffer_Invoke>(s_cache, ModuleName, "CStdAsyncStubBuffer_Invoke");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCStdAsyncStubBuffer_Invoke(void* pthis, void* prpcmsg, void* pRpcChannelBuffer) noexcept
{
    const auto fn = ResolveCStdAsyncStubBuffer_Invoke();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pthis, prpcmsg, pRpcChannelBuffer);
}
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer_QueryInterface` (ord=233 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnCStdAsyncStubBuffer_QueryInterface = std::int32_t(CBNT_WINAPI*)(void* pthis, const void* riid, void** ppvObject);
[[nodiscard]] inline std::expected<TFnCStdAsyncStubBuffer_QueryInterface, LoadError> ResolveCStdAsyncStubBuffer_QueryInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdAsyncStubBuffer_QueryInterface>(s_cache, ModuleName, "CStdAsyncStubBuffer_QueryInterface");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCStdAsyncStubBuffer_QueryInterface(void* pthis, const void* riid, void** ppvObject) noexcept
{
    const auto fn = ResolveCStdAsyncStubBuffer_QueryInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pthis, riid, ppvObject);
}
/// @brief Dynamic wrapper for `CStdAsyncStubBuffer_Release` (ord=234 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCStdAsyncStubBuffer_Release = std::uint32_t(CBNT_WINAPI*)(void* pthis);
[[nodiscard]] inline std::expected<TFnCStdAsyncStubBuffer_Release, LoadError> ResolveCStdAsyncStubBuffer_Release() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdAsyncStubBuffer_Release>(s_cache, ModuleName, "CStdAsyncStubBuffer_Release");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCStdAsyncStubBuffer_Release(void* pthis) noexcept
{
    const auto fn = ResolveCStdAsyncStubBuffer_Release();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pthis);
}
/// @brief Dynamic wrapper for `CStdStubBuffer2_Connect` (ord=235 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCStdStubBuffer2_Connect = std::int32_t(CBNT_WINAPI*)(void* pthis, void* pUnkServer);
[[nodiscard]] inline std::expected<TFnCStdStubBuffer2_Connect, LoadError> ResolveCStdStubBuffer2_Connect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdStubBuffer2_Connect>(s_cache, ModuleName, "CStdStubBuffer2_Connect");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCStdStubBuffer2_Connect(void* pthis, void* pUnkServer) noexcept
{
    const auto fn = ResolveCStdStubBuffer2_Connect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pthis, pUnkServer);
}
/// @brief Dynamic wrapper for `CStdStubBuffer2_CountRefs` (ord=236 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCStdStubBuffer2_CountRefs = std::uint32_t(CBNT_WINAPI*)(void* pthis);
[[nodiscard]] inline std::expected<TFnCStdStubBuffer2_CountRefs, LoadError> ResolveCStdStubBuffer2_CountRefs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdStubBuffer2_CountRefs>(s_cache, ModuleName, "CStdStubBuffer2_CountRefs");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCStdStubBuffer2_CountRefs(void* pthis) noexcept
{
    const auto fn = ResolveCStdStubBuffer2_CountRefs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pthis);
}
/// @brief Dynamic wrapper for `CStdStubBuffer2_Disconnect` (ord=237 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCStdStubBuffer2_Disconnect = void(CBNT_WINAPI*)(void* pthis);
[[nodiscard]] inline std::expected<TFnCStdStubBuffer2_Disconnect, LoadError> ResolveCStdStubBuffer2_Disconnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdStubBuffer2_Disconnect>(s_cache, ModuleName, "CStdStubBuffer2_Disconnect");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCStdStubBuffer2_Disconnect(void* pthis) noexcept
{
    const auto fn = ResolveCStdStubBuffer2_Disconnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pthis);
    return {};
}
/// @brief Dynamic wrapper for `CStdStubBuffer2_QueryInterface` (ord=238 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnCStdStubBuffer2_QueryInterface = std::int32_t(CBNT_WINAPI*)(void* objectContext, const void* riid, void** ppvObject);
[[nodiscard]] inline std::expected<TFnCStdStubBuffer2_QueryInterface, LoadError> ResolveCStdStubBuffer2_QueryInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdStubBuffer2_QueryInterface>(s_cache, ModuleName, "CStdStubBuffer2_QueryInterface");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCStdStubBuffer2_QueryInterface(void* objectContext, const void* riid, void** ppvObject) noexcept
{
    const auto fn = ResolveCStdStubBuffer2_QueryInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, riid, ppvObject);
}
/// @brief Dynamic wrapper for `CStdStubBuffer_AddRef` (ord=239 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCStdStubBuffer_AddRef = std::uint32_t(CBNT_WINAPI*)(void* stubBuffer);
[[nodiscard]] inline std::expected<TFnCStdStubBuffer_AddRef, LoadError> ResolveCStdStubBuffer_AddRef() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdStubBuffer_AddRef>(s_cache, ModuleName, "CStdStubBuffer_AddRef");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCStdStubBuffer_AddRef(void* stubBuffer) noexcept
{
    const auto fn = ResolveCStdStubBuffer_AddRef();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stubBuffer);
}
/// @brief Dynamic wrapper for `CStdStubBuffer_Connect` (ord=240 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCStdStubBuffer_Connect = std::int32_t(CBNT_WINAPI*)(void* stubBuffer, void* pUnkServer);
[[nodiscard]] inline std::expected<TFnCStdStubBuffer_Connect, LoadError> ResolveCStdStubBuffer_Connect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdStubBuffer_Connect>(s_cache, ModuleName, "CStdStubBuffer_Connect");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCStdStubBuffer_Connect(void* stubBuffer, void* pUnkServer) noexcept
{
    const auto fn = ResolveCStdStubBuffer_Connect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stubBuffer, pUnkServer);
}
/// @brief Dynamic wrapper for `CStdStubBuffer_CountRefs` (ord=241 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCStdStubBuffer_CountRefs = std::uint32_t(CBNT_WINAPI*)(void* stubBuffer);
[[nodiscard]] inline std::expected<TFnCStdStubBuffer_CountRefs, LoadError> ResolveCStdStubBuffer_CountRefs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdStubBuffer_CountRefs>(s_cache, ModuleName, "CStdStubBuffer_CountRefs");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCStdStubBuffer_CountRefs(void* stubBuffer) noexcept
{
    const auto fn = ResolveCStdStubBuffer_CountRefs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stubBuffer);
}
/// @brief Dynamic wrapper for `CStdStubBuffer_DebugServerQueryInterface` (ord=242 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCStdStubBuffer_DebugServerQueryInterface = std::int32_t(CBNT_WINAPI*)(void* stubBuffer, void** ppv);
[[nodiscard]] inline std::expected<TFnCStdStubBuffer_DebugServerQueryInterface, LoadError> ResolveCStdStubBuffer_DebugServerQueryInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdStubBuffer_DebugServerQueryInterface>(s_cache, ModuleName, "CStdStubBuffer_DebugServerQueryInterface");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCStdStubBuffer_DebugServerQueryInterface(void* stubBuffer, void** ppv) noexcept
{
    const auto fn = ResolveCStdStubBuffer_DebugServerQueryInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stubBuffer, ppv);
}
/// @brief Dynamic wrapper for `CStdStubBuffer_DebugServerRelease` (ord=243 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCStdStubBuffer_DebugServerRelease = void(CBNT_WINAPI*)(void* stubBuffer, void* pv);
[[nodiscard]] inline std::expected<TFnCStdStubBuffer_DebugServerRelease, LoadError> ResolveCStdStubBuffer_DebugServerRelease() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdStubBuffer_DebugServerRelease>(s_cache, ModuleName, "CStdStubBuffer_DebugServerRelease");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCStdStubBuffer_DebugServerRelease(void* stubBuffer, void* pv) noexcept
{
    const auto fn = ResolveCStdStubBuffer_DebugServerRelease();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(stubBuffer, pv);
    return {};
}
/// @brief Dynamic wrapper for `CStdStubBuffer_Disconnect` (ord=244 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCStdStubBuffer_Disconnect = void(CBNT_WINAPI*)(void* stubBuffer);
[[nodiscard]] inline std::expected<TFnCStdStubBuffer_Disconnect, LoadError> ResolveCStdStubBuffer_Disconnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdStubBuffer_Disconnect>(s_cache, ModuleName, "CStdStubBuffer_Disconnect");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCStdStubBuffer_Disconnect(void* stubBuffer) noexcept
{
    const auto fn = ResolveCStdStubBuffer_Disconnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(stubBuffer);
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=245 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnCStdStubBuffer_Invoke = std::int32_t(CBNT_WINAPI*)(void* iRpcStubBuffer, void* pRpcMsg, void* iRpcChannelBuffer);
[[nodiscard]] inline std::expected<TFnCStdStubBuffer_Invoke, LoadError> ResolveCStdStubBuffer_Invoke() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdStubBuffer_Invoke>(s_cache, ModuleName, "CStdStubBuffer_Invoke");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCStdStubBuffer_Invoke(void* iRpcStubBuffer, void* pRpcMsg, void* iRpcChannelBuffer) noexcept
{
    const auto fn = ResolveCStdStubBuffer_Invoke();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iRpcStubBuffer, pRpcMsg, iRpcChannelBuffer);
}
/// @brief Dynamic wrapper for `CStdStubBuffer_IsIIDSupported` (ord=246 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCStdStubBuffer_IsIIDSupported = void*(CBNT_WINAPI*)(void* stubBuffer, const void* riid);
[[nodiscard]] inline std::expected<TFnCStdStubBuffer_IsIIDSupported, LoadError> ResolveCStdStubBuffer_IsIIDSupported() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdStubBuffer_IsIIDSupported>(s_cache, ModuleName, "CStdStubBuffer_IsIIDSupported");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCStdStubBuffer_IsIIDSupported(void* stubBuffer, const void* riid) noexcept
{
    const auto fn = ResolveCStdStubBuffer_IsIIDSupported();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stubBuffer, riid);
}
/// @brief Dynamic wrapper for `CStdStubBuffer_QueryInterface` (ord=247 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnCStdStubBuffer_QueryInterface = std::int32_t(CBNT_WINAPI*)(void* stubBuffer, const void* riid, void** ppvObject);
[[nodiscard]] inline std::expected<TFnCStdStubBuffer_QueryInterface, LoadError> ResolveCStdStubBuffer_QueryInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCStdStubBuffer_QueryInterface>(s_cache, ModuleName, "CStdStubBuffer_QueryInterface");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCStdStubBuffer_QueryInterface(void* stubBuffer, const void* riid, void** ppvObject) noexcept
{
    const auto fn = ResolveCStdStubBuffer_QueryInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stubBuffer, riid, ppvObject);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=248 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnCleanupComl2StateInAllTls = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCleanupComl2StateInAllTls, LoadError> ResolveCleanupComl2StateInAllTls() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCleanupComl2StateInAllTls>(s_cache, ModuleName, "CleanupComl2StateInAllTls");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCleanupComl2StateInAllTls() noexcept
{
    const auto fn = ResolveCleanupComl2StateInAllTls();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=249 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnCleanupOleStateInAllTls = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCleanupOleStateInAllTls, LoadError> ResolveCleanupOleStateInAllTls() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCleanupOleStateInAllTls>(s_cache, ModuleName, "CleanupOleStateInAllTls");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCleanupOleStateInAllTls() noexcept
{
    const auto fn = ResolveCleanupOleStateInAllTls();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `CleanupTlsComl2State` (ord=250 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCleanupTlsComl2State = std::uintptr_t(CBNT_WINAPI*)(void* tls);
[[nodiscard]] inline std::expected<TFnCleanupTlsComl2State, LoadError> ResolveCleanupTlsComl2State() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCleanupTlsComl2State>(s_cache, ModuleName, "CleanupTlsComl2State");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeCleanupTlsComl2State(void* tls) noexcept
{
    const auto fn = ResolveCleanupTlsComl2State();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tls);
}
/// @brief Dynamic wrapper for `CleanupTlsOleState` (ord=251 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCleanupTlsOleState = std::uintptr_t(CBNT_WINAPI*)(void* tls);
[[nodiscard]] inline std::expected<TFnCleanupTlsOleState, LoadError> ResolveCleanupTlsOleState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCleanupTlsOleState>(s_cache, ModuleName, "CleanupTlsOleState");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeCleanupTlsOleState(void* tls) noexcept
{
    const auto fn = ResolveCleanupTlsOleState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tls);
}
/// @brief Dynamic wrapper for `ClearCleanupFlag` (ord=252 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnClearCleanupFlag = void(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnClearCleanupFlag, LoadError> ResolveClearCleanupFlag() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnClearCleanupFlag>(s_cache, ModuleName, "ClearCleanupFlag");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeClearCleanupFlag(std::int32_t value) noexcept
{
    const auto fn = ResolveClearCleanupFlag();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(value);
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=253 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnCoAddComDependencyOnPackage = std::int32_t(CBNT_WINAPI*)(const wchar_t* str);
[[nodiscard]] inline std::expected<TFnCoAddComDependencyOnPackage, LoadError> ResolveCoAddComDependencyOnPackage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoAddComDependencyOnPackage>(s_cache, ModuleName, "CoAddComDependencyOnPackage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoAddComDependencyOnPackage(const wchar_t* str) noexcept
{
    const auto fn = ResolveCoAddComDependencyOnPackage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str);
}
/// @brief Dynamic wrapper for `CoAddRefServerProcess` (ord=254 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnCoAddRefServerProcess = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCoAddRefServerProcess, LoadError> ResolveCoAddRefServerProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoAddRefServerProcess>(s_cache, ModuleName, "CoAddRefServerProcess");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCoAddRefServerProcess() noexcept
{
    const auto fn = ResolveCoAddRefServerProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `CoAllowUnmarshalerCLSID` (ord=255 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoAllowUnmarshalerCLSID = std::int32_t(CBNT_WINAPI*)(const GUID* clsid);
[[nodiscard]] inline std::expected<TFnCoAllowUnmarshalerCLSID, LoadError> ResolveCoAllowUnmarshalerCLSID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoAllowUnmarshalerCLSID>(s_cache, ModuleName, "CoAllowUnmarshalerCLSID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoAllowUnmarshalerCLSID(const GUID* clsid) noexcept
{
    const auto fn = ResolveCoAllowUnmarshalerCLSID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid);
}
/// @brief Dynamic wrapper for `CoCancelCall` (ord=256 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoCancelCall = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwThreadId, std::uint32_t ulTimeout);
[[nodiscard]] inline std::expected<TFnCoCancelCall, LoadError> ResolveCoCancelCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoCancelCall>(s_cache, ModuleName, "CoCancelCall");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoCancelCall(std::uint32_t dwThreadId, std::uint32_t ulTimeout) noexcept
{
    const auto fn = ResolveCoCancelCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwThreadId, ulTimeout);
}
/// @brief Dynamic wrapper for `CoCopyProxy` (ord=257 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoCopyProxy = std::int32_t(CBNT_WINAPI*)(void* pProxy, void** ppCopy);
[[nodiscard]] inline std::expected<TFnCoCopyProxy, LoadError> ResolveCoCopyProxy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoCopyProxy>(s_cache, ModuleName, "CoCopyProxy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoCopyProxy(void* pProxy, void** ppCopy) noexcept
{
    const auto fn = ResolveCoCopyProxy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pProxy, ppCopy);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=258 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnCoCreateErrorInfo = std::int32_t(CBNT_WINAPI*)(void** iCreateErrorInfo);
[[nodiscard]] inline std::expected<TFnCoCreateErrorInfo, LoadError> ResolveCoCreateErrorInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoCreateErrorInfo>(s_cache, ModuleName, "CoCreateErrorInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoCreateErrorInfo(void** iCreateErrorInfo) noexcept
{
    const auto fn = ResolveCoCreateErrorInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iCreateErrorInfo);
}
/// @brief Dynamic wrapper for `CoCreateFreeThreadedMarshaler` (ord=259 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoCreateFreeThreadedMarshaler = std::int32_t(CBNT_WINAPI*)(void* punkOuter, void* ppunkMarshal);
[[nodiscard]] inline std::expected<TFnCoCreateFreeThreadedMarshaler, LoadError> ResolveCoCreateFreeThreadedMarshaler() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoCreateFreeThreadedMarshaler>(s_cache, ModuleName, "CoCreateFreeThreadedMarshaler");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoCreateFreeThreadedMarshaler(void* punkOuter, void* ppunkMarshal) noexcept
{
    const auto fn = ResolveCoCreateFreeThreadedMarshaler();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(punkOuter, ppunkMarshal);
}
/// @brief Dynamic wrapper for `CoCreateGuid` (ord=260 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoCreateGuid = std::int32_t(CBNT_WINAPI*)(GUID* pguid);
[[nodiscard]] inline std::expected<TFnCoCreateGuid, LoadError> ResolveCoCreateGuid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoCreateGuid>(s_cache, ModuleName, "CoCreateGuid");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoCreateGuid(GUID* pguid) noexcept
{
    const auto fn = ResolveCoCreateGuid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pguid);
}
/// @brief Dynamic wrapper for `CoCreateInstance` (ord=261 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCoCreateInstance = std::int32_t(CBNT_WINAPI*)(const void* rclsid, void* pUnkOuter, std::uint32_t dwClsContext, const void* riid, void* ppv);
[[nodiscard]] inline std::expected<TFnCoCreateInstance, LoadError> ResolveCoCreateInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoCreateInstance>(s_cache, ModuleName, "CoCreateInstance");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoCreateInstance(const void* rclsid, void* pUnkOuter, std::uint32_t dwClsContext, const void* riid, void* ppv) noexcept
{
    const auto fn = ResolveCoCreateInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, pUnkOuter, dwClsContext, riid, ppv);
}
/// @brief Dynamic wrapper for `CoCreateInstanceEx` (ord=262 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCoCreateInstanceEx = std::int32_t(CBNT_WINAPI*)(const GUID* clsid, void* punkOuter, std::uint32_t dwClsCtx, void* pServerInfo, std::uint32_t dwCount, void* pResults);
[[nodiscard]] inline std::expected<TFnCoCreateInstanceEx, LoadError> ResolveCoCreateInstanceEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoCreateInstanceEx>(s_cache, ModuleName, "CoCreateInstanceEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoCreateInstanceEx(const GUID* clsid, void* punkOuter, std::uint32_t dwClsCtx, void* pServerInfo, std::uint32_t dwCount, void* pResults) noexcept
{
    const auto fn = ResolveCoCreateInstanceEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, punkOuter, dwClsCtx, pServerInfo, dwCount, pResults);
}
/// @brief Dynamic wrapper for `CoCreateInstanceExFromPackage` (ord=263 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCoCreateInstanceExFromPackage = std::int32_t(CBNT_WINAPI*)(void* clsid, wchar_t* packageFamilyName, void* punkOuter, std::uintptr_t classContext, std::uint32_t resultCount, void* results);
[[nodiscard]] inline std::expected<TFnCoCreateInstanceExFromPackage, LoadError> ResolveCoCreateInstanceExFromPackage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoCreateInstanceExFromPackage>(s_cache, ModuleName, "CoCreateInstanceExFromPackage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoCreateInstanceExFromPackage(void* clsid, wchar_t* packageFamilyName, void* punkOuter, std::uintptr_t classContext, std::uint32_t resultCount, void* results) noexcept
{
    const auto fn = ResolveCoCreateInstanceExFromPackage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, packageFamilyName, punkOuter, classContext, resultCount, results);
}
/// @brief Dynamic wrapper for `CoCreateInstanceFromApp` (ord=264 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCoCreateInstanceFromApp = std::int32_t(CBNT_WINAPI*)(const GUID* clsid, void* punkOuter, std::uint32_t dwClsCtx, void* reserved, std::uint32_t dwCount, void* pResults);
[[nodiscard]] inline std::expected<TFnCoCreateInstanceFromApp, LoadError> ResolveCoCreateInstanceFromApp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoCreateInstanceFromApp>(s_cache, ModuleName, "CoCreateInstanceFromApp");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoCreateInstanceFromApp(const GUID* clsid, void* punkOuter, std::uint32_t dwClsCtx, void* reserved, std::uint32_t dwCount, void* pResults) noexcept
{
    const auto fn = ResolveCoCreateInstanceFromApp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, punkOuter, dwClsCtx, reserved, dwCount, pResults);
}
/// @brief Dynamic wrapper for `CoCreateInstanceFromPackage` (ord=265 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCoCreateInstanceFromPackage = std::int32_t(CBNT_WINAPI*)(void* clsid, wchar_t* packageFamilyName, void* punkOuter, std::uintptr_t classContext, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnCoCreateInstanceFromPackage, LoadError> ResolveCoCreateInstanceFromPackage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoCreateInstanceFromPackage>(s_cache, ModuleName, "CoCreateInstanceFromPackage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoCreateInstanceFromPackage(void* clsid, wchar_t* packageFamilyName, void* punkOuter, std::uintptr_t classContext, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveCoCreateInstanceFromPackage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, packageFamilyName, punkOuter, classContext, inputBuffer, outPointer);
}
/// @brief Dynamic wrapper for `CoCreateObjectInContext` (ord=266 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCoCreateObjectInContext = std::int32_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue, const void* riid, void** outPointer);
[[nodiscard]] inline std::expected<TFnCoCreateObjectInContext, LoadError> ResolveCoCreateObjectInContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoCreateObjectInContext>(s_cache, ModuleName, "CoCreateObjectInContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoCreateObjectInContext(void* context, std::uintptr_t contextValue, const void* riid, void** outPointer) noexcept
{
    const auto fn = ResolveCoCreateObjectInContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue, riid, outPointer);
}
/// @brief Dynamic wrapper for `CoDeactivateObject` (ord=267 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCoDeactivateObject = std::int32_t(CBNT_WINAPI*)(void* context, void** outPointer);
[[nodiscard]] inline std::expected<TFnCoDeactivateObject, LoadError> ResolveCoDeactivateObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoDeactivateObject>(s_cache, ModuleName, "CoDeactivateObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoDeactivateObject(void* context, void** outPointer) noexcept
{
    const auto fn = ResolveCoDeactivateObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outPointer);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=268 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=16B)
using TFnCoDecodeProxy = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwClientPid, std::uint64_t ui64ProxyAddress, void* pServerInformation);
[[nodiscard]] inline std::expected<TFnCoDecodeProxy, LoadError> ResolveCoDecodeProxy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoDecodeProxy>(s_cache, ModuleName, "CoDecodeProxy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoDecodeProxy(std::uint32_t dwClientPid, std::uint64_t ui64ProxyAddress, void* pServerInformation) noexcept
{
    const auto fn = ResolveCoDecodeProxy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwClientPid, ui64ProxyAddress, pServerInformation);
}
/// @brief Dynamic wrapper for `CoDecrementMTAUsage` (ord=269 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoDecrementMTAUsage = std::int32_t(CBNT_WINAPI*)(void* cookie);
[[nodiscard]] inline std::expected<TFnCoDecrementMTAUsage, LoadError> ResolveCoDecrementMTAUsage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoDecrementMTAUsage>(s_cache, ModuleName, "CoDecrementMTAUsage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoDecrementMTAUsage(void* cookie) noexcept
{
    const auto fn = ResolveCoDecrementMTAUsage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cookie);
}
/// @brief Dynamic wrapper for `CoDisableCallCancellation` (ord=270 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoDisableCallCancellation = std::int32_t(CBNT_WINAPI*)(void* pReserved);
[[nodiscard]] inline std::expected<TFnCoDisableCallCancellation, LoadError> ResolveCoDisableCallCancellation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoDisableCallCancellation>(s_cache, ModuleName, "CoDisableCallCancellation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoDisableCallCancellation(void* pReserved) noexcept
{
    const auto fn = ResolveCoDisableCallCancellation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pReserved);
}
/// @brief Dynamic wrapper for `CoDisconnectContext` (ord=271 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoDisconnectContext = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwTimeout);
[[nodiscard]] inline std::expected<TFnCoDisconnectContext, LoadError> ResolveCoDisconnectContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoDisconnectContext>(s_cache, ModuleName, "CoDisconnectContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoDisconnectContext(std::uint32_t dwTimeout) noexcept
{
    const auto fn = ResolveCoDisconnectContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTimeout);
}
/// @brief Dynamic wrapper for `CoDisconnectObject` (ord=272 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoDisconnectObject = std::int32_t(CBNT_WINAPI*)(void* pUnk, std::uint32_t dwReserved);
[[nodiscard]] inline std::expected<TFnCoDisconnectObject, LoadError> ResolveCoDisconnectObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoDisconnectObject>(s_cache, ModuleName, "CoDisconnectObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoDisconnectObject(void* pUnk, std::uint32_t dwReserved) noexcept
{
    const auto fn = ResolveCoDisconnectObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pUnk, dwReserved);
}
/// @brief Dynamic wrapper for `CoEnableCallCancellation` (ord=273 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoEnableCallCancellation = std::int32_t(CBNT_WINAPI*)(void* pReserved);
[[nodiscard]] inline std::expected<TFnCoEnableCallCancellation, LoadError> ResolveCoEnableCallCancellation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoEnableCallCancellation>(s_cache, ModuleName, "CoEnableCallCancellation");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoEnableCallCancellation(void* pReserved) noexcept
{
    const auto fn = ResolveCoEnableCallCancellation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pReserved);
}
/// @brief Dynamic wrapper for `CoFileTimeNow` (ord=274 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoFileTimeNow = std::int32_t(CBNT_WINAPI*)(FILETIME* fileTime);
[[nodiscard]] inline std::expected<TFnCoFileTimeNow, LoadError> ResolveCoFileTimeNow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoFileTimeNow>(s_cache, ModuleName, "CoFileTimeNow");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoFileTimeNow(FILETIME* fileTime) noexcept
{
    const auto fn = ResolveCoFileTimeNow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileTime);
}
/// @brief Dynamic wrapper for `CoFreeUnusedLibraries` (ord=275 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnCoFreeUnusedLibraries = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCoFreeUnusedLibraries, LoadError> ResolveCoFreeUnusedLibraries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoFreeUnusedLibraries>(s_cache, ModuleName, "CoFreeUnusedLibraries");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCoFreeUnusedLibraries() noexcept
{
    const auto fn = ResolveCoFreeUnusedLibraries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `CoFreeUnusedLibrariesEx` (ord=276 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoFreeUnusedLibrariesEx = void(CBNT_WINAPI*)(std::uint32_t dwUnloadDelay, std::uint32_t dwReserved);
[[nodiscard]] inline std::expected<TFnCoFreeUnusedLibrariesEx, LoadError> ResolveCoFreeUnusedLibrariesEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoFreeUnusedLibrariesEx>(s_cache, ModuleName, "CoFreeUnusedLibrariesEx");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCoFreeUnusedLibrariesEx(std::uint32_t dwUnloadDelay, std::uint32_t dwReserved) noexcept
{
    const auto fn = ResolveCoFreeUnusedLibrariesEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(dwUnloadDelay, dwReserved);
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=277 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=24B)
using TFnCoGetActivationState = std::int32_t(CBNT_WINAPI*)(GUID gUID, std::uint32_t flags, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnCoGetActivationState, LoadError> ResolveCoGetActivationState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetActivationState>(s_cache, ModuleName, "CoGetActivationState");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetActivationState(GUID gUID, std::uint32_t flags, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveCoGetActivationState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(gUID, flags, outValue);
}
/// @brief Dynamic wrapper for `CoGetApartmentID` (ord=278 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCoGetApartmentID = std::int32_t(CBNT_WINAPI*)(std::int32_t value, std::uint32_t* hCOMActivator);
[[nodiscard]] inline std::expected<TFnCoGetApartmentID, LoadError> ResolveCoGetApartmentID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetApartmentID>(s_cache, ModuleName, "CoGetApartmentID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetApartmentID(std::int32_t value, std::uint32_t* hCOMActivator) noexcept
{
    const auto fn = ResolveCoGetApartmentID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, hCOMActivator);
}
/// @brief Dynamic wrapper for `CoGetApartmentType` (ord=279 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoGetApartmentType = std::int32_t(CBNT_WINAPI*)(void* pAptType, void* pAptQualifier);
[[nodiscard]] inline std::expected<TFnCoGetApartmentType, LoadError> ResolveCoGetApartmentType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetApartmentType>(s_cache, ModuleName, "CoGetApartmentType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetApartmentType(void* pAptType, void* pAptQualifier) noexcept
{
    const auto fn = ResolveCoGetApartmentType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAptType, pAptQualifier);
}
/// @brief Dynamic wrapper for `CoGetCallContext` (ord=280 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoGetCallContext = std::int32_t(CBNT_WINAPI*)(const GUID* riid, void** ppInterface);
[[nodiscard]] inline std::expected<TFnCoGetCallContext, LoadError> ResolveCoGetCallContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetCallContext>(s_cache, ModuleName, "CoGetCallContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetCallContext(const GUID* riid, void** ppInterface) noexcept
{
    const auto fn = ResolveCoGetCallContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(riid, ppInterface);
}
/// @brief Dynamic wrapper for `CoGetCallState` (ord=281 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCoGetCallState = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnCoGetCallState, LoadError> ResolveCoGetCallState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetCallState>(s_cache, ModuleName, "CoGetCallState");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetCallState(std::uint32_t flags, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveCoGetCallState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outValue);
}
/// @brief Dynamic wrapper for `CoGetCallerTID` (ord=282 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoGetCallerTID = std::int32_t(CBNT_WINAPI*)(std::uint32_t* tid);
[[nodiscard]] inline std::expected<TFnCoGetCallerTID, LoadError> ResolveCoGetCallerTID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetCallerTID>(s_cache, ModuleName, "CoGetCallerTID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetCallerTID(std::uint32_t* tid) noexcept
{
    const auto fn = ResolveCoGetCallerTID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tid);
}
/// @brief Dynamic wrapper for `CoGetCancelObject` (ord=283 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCoGetCancelObject = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwThreadId, const GUID* iid, void** ppUnk);
[[nodiscard]] inline std::expected<TFnCoGetCancelObject, LoadError> ResolveCoGetCancelObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetCancelObject>(s_cache, ModuleName, "CoGetCancelObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetCancelObject(std::uint32_t dwThreadId, const GUID* iid, void** ppUnk) noexcept
{
    const auto fn = ResolveCoGetCancelObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwThreadId, iid, ppUnk);
}
/// @brief Dynamic wrapper for `CoGetClassObject` (ord=284 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCoGetClassObject = std::int32_t(CBNT_WINAPI*)(const GUID* rclsid, std::uint32_t dwClsContext, void* pvReserved, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnCoGetClassObject, LoadError> ResolveCoGetClassObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetClassObject>(s_cache, ModuleName, "CoGetClassObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetClassObject(const GUID* rclsid, std::uint32_t dwClsContext, void* pvReserved, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveCoGetClassObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, dwClsContext, pvReserved, riid, ppv);
}
/// @brief Dynamic wrapper for `CoGetClassObjectFromPackage` (ord=285 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCoGetClassObjectFromPackage = std::int32_t(CBNT_WINAPI*)(void* rclsid, wchar_t* packageFamilyName, std::uintptr_t contextValue, const void* riid, void** ppvClassObj);
[[nodiscard]] inline std::expected<TFnCoGetClassObjectFromPackage, LoadError> ResolveCoGetClassObjectFromPackage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetClassObjectFromPackage>(s_cache, ModuleName, "CoGetClassObjectFromPackage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetClassObjectFromPackage(void* rclsid, wchar_t* packageFamilyName, std::uintptr_t contextValue, const void* riid, void** ppvClassObj) noexcept
{
    const auto fn = ResolveCoGetClassObjectFromPackage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, packageFamilyName, contextValue, riid, ppvClassObj);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=286 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B)
using TFnCoGetClassVersion = std::int32_t(CBNT_WINAPI*)(void* objectContext, std::uint32_t* outValue, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnCoGetClassVersion, LoadError> ResolveCoGetClassVersion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetClassVersion>(s_cache, ModuleName, "CoGetClassVersion");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetClassVersion(void* objectContext, std::uint32_t* outValue, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveCoGetClassVersion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, outValue, outValue2);
}
/// @brief Dynamic wrapper for `CoGetContextToken` (ord=287 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoGetContextToken = std::int32_t(CBNT_WINAPI*)(std::uintptr_t* pToken);
[[nodiscard]] inline std::expected<TFnCoGetContextToken, LoadError> ResolveCoGetContextToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetContextToken>(s_cache, ModuleName, "CoGetContextToken");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetContextToken(std::uintptr_t* pToken) noexcept
{
    const auto fn = ResolveCoGetContextToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pToken);
}
/// @brief Dynamic wrapper for `CoGetCurrentLogicalThreadId` (ord=288 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoGetCurrentLogicalThreadId = std::int32_t(CBNT_WINAPI*)(GUID* pguid);
[[nodiscard]] inline std::expected<TFnCoGetCurrentLogicalThreadId, LoadError> ResolveCoGetCurrentLogicalThreadId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetCurrentLogicalThreadId>(s_cache, ModuleName, "CoGetCurrentLogicalThreadId");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetCurrentLogicalThreadId(GUID* pguid) noexcept
{
    const auto fn = ResolveCoGetCurrentLogicalThreadId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pguid);
}
/// @brief Dynamic wrapper for `CoGetCurrentProcess` (ord=289 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnCoGetCurrentProcess = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCoGetCurrentProcess, LoadError> ResolveCoGetCurrentProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetCurrentProcess>(s_cache, ModuleName, "CoGetCurrentProcess");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCoGetCurrentProcess() noexcept
{
    const auto fn = ResolveCoGetCurrentProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=290 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B)
using TFnCoGetDefaultContext = std::int32_t(CBNT_WINAPI*)(std::int32_t aptType, const GUID* gUID, void** ppv);
[[nodiscard]] inline std::expected<TFnCoGetDefaultContext, LoadError> ResolveCoGetDefaultContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetDefaultContext>(s_cache, ModuleName, "CoGetDefaultContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetDefaultContext(std::int32_t aptType, const GUID* gUID, void** ppv) noexcept
{
    const auto fn = ResolveCoGetDefaultContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(aptType, gUID, ppv);
}
/// @brief Dynamic wrapper for `CoGetErrorInfo` (ord=291 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCoGetErrorInfo = std::int32_t(CBNT_WINAPI*)(std::int32_t value, void** ppvObject);
[[nodiscard]] inline std::expected<TFnCoGetErrorInfo, LoadError> ResolveCoGetErrorInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetErrorInfo>(s_cache, ModuleName, "CoGetErrorInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetErrorInfo(std::int32_t value, void** ppvObject) noexcept
{
    const auto fn = ResolveCoGetErrorInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, ppvObject);
}
/// @brief Dynamic wrapper for `CoGetInstanceFromFile` (ord=292 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnCoGetInstanceFromFile = std::int32_t(CBNT_WINAPI*)(void* pServerInfo, GUID* pClsid, void* punkOuter, std::uint32_t dwClsCtx, std::uint32_t grfMode, wchar_t* pwszName, std::uint32_t dwCount, void* pResults);
[[nodiscard]] inline std::expected<TFnCoGetInstanceFromFile, LoadError> ResolveCoGetInstanceFromFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetInstanceFromFile>(s_cache, ModuleName, "CoGetInstanceFromFile");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetInstanceFromFile(void* pServerInfo, GUID* pClsid, void* punkOuter, std::uint32_t dwClsCtx, std::uint32_t grfMode, wchar_t* pwszName, std::uint32_t dwCount, void* pResults) noexcept
{
    const auto fn = ResolveCoGetInstanceFromFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pServerInfo, pClsid, punkOuter, dwClsCtx, grfMode, pwszName, dwCount, pResults);
}
/// @brief Dynamic wrapper for `CoGetInstanceFromIStorage` (ord=293 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCoGetInstanceFromIStorage = std::int32_t(CBNT_WINAPI*)(void* pServerInfo, GUID* pClsid, void* punkOuter, std::uint32_t dwClsCtx, void* pstg, std::uint32_t dwCount, void* pResults);
[[nodiscard]] inline std::expected<TFnCoGetInstanceFromIStorage, LoadError> ResolveCoGetInstanceFromIStorage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetInstanceFromIStorage>(s_cache, ModuleName, "CoGetInstanceFromIStorage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetInstanceFromIStorage(void* pServerInfo, GUID* pClsid, void* punkOuter, std::uint32_t dwClsCtx, void* pstg, std::uint32_t dwCount, void* pResults) noexcept
{
    const auto fn = ResolveCoGetInstanceFromIStorage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pServerInfo, pClsid, punkOuter, dwClsCtx, pstg, dwCount, pResults);
}
/// @brief Dynamic wrapper for `CoGetInterfaceAndReleaseStream` (ord=294 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCoGetInterfaceAndReleaseStream = std::int32_t(CBNT_WINAPI*)(void* pStm, const GUID* iid, void** ppv);
[[nodiscard]] inline std::expected<TFnCoGetInterfaceAndReleaseStream, LoadError> ResolveCoGetInterfaceAndReleaseStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetInterfaceAndReleaseStream>(s_cache, ModuleName, "CoGetInterfaceAndReleaseStream");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetInterfaceAndReleaseStream(void* pStm, const GUID* iid, void** ppv) noexcept
{
    const auto fn = ResolveCoGetInterfaceAndReleaseStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStm, iid, ppv);
}
/// @brief Dynamic wrapper for `CoGetMalloc` (ord=295 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoGetMalloc = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwMemContext, void* ppMalloc);
[[nodiscard]] inline std::expected<TFnCoGetMalloc, LoadError> ResolveCoGetMalloc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetMalloc>(s_cache, ModuleName, "CoGetMalloc");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetMalloc(std::uint32_t dwMemContext, void* ppMalloc) noexcept
{
    const auto fn = ResolveCoGetMalloc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwMemContext, ppMalloc);
}
/// @brief Dynamic wrapper for `CoGetMarshalSizeMax` (ord=296 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCoGetMarshalSizeMax = std::int32_t(CBNT_WINAPI*)(std::uint32_t* pulSize, const GUID* riid, void* pUnk, std::uint32_t dwDestContext, void* pvDestContext, std::uint32_t mshlflags);
[[nodiscard]] inline std::expected<TFnCoGetMarshalSizeMax, LoadError> ResolveCoGetMarshalSizeMax() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetMarshalSizeMax>(s_cache, ModuleName, "CoGetMarshalSizeMax");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetMarshalSizeMax(std::uint32_t* pulSize, const GUID* riid, void* pUnk, std::uint32_t dwDestContext, void* pvDestContext, std::uint32_t mshlflags) noexcept
{
    const auto fn = ResolveCoGetMarshalSizeMax();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulSize, riid, pUnk, dwDestContext, pvDestContext, mshlflags);
}
/// @brief Dynamic wrapper for `CoGetModuleArchitecture` (ord=297 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCoGetModuleArchitecture = std::int32_t(CBNT_WINAPI*)(wchar_t* fileName, const void* pExeArchitecture);
[[nodiscard]] inline std::expected<TFnCoGetModuleArchitecture, LoadError> ResolveCoGetModuleArchitecture() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetModuleArchitecture>(s_cache, ModuleName, "CoGetModuleArchitecture");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetModuleArchitecture(wchar_t* fileName, const void* pExeArchitecture) noexcept
{
    const auto fn = ResolveCoGetModuleArchitecture();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, pExeArchitecture);
}
/// @brief Dynamic wrapper for `CoGetModuleType` (ord=298 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCoGetModuleType = std::int32_t(CBNT_WINAPI*)(wchar_t* fileName, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnCoGetModuleType, LoadError> ResolveCoGetModuleType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetModuleType>(s_cache, ModuleName, "CoGetModuleType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetModuleType(wchar_t* fileName, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveCoGetModuleType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, outValue);
}
/// @brief Dynamic wrapper for `CoGetObjectContext` (ord=299 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoGetObjectContext = std::int32_t(CBNT_WINAPI*)(const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnCoGetObjectContext, LoadError> ResolveCoGetObjectContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetObjectContext>(s_cache, ModuleName, "CoGetObjectContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetObjectContext(const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveCoGetObjectContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(riid, ppv);
}
/// @brief Dynamic wrapper for `CoGetPSClsid` (ord=300 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoGetPSClsid = std::int32_t(CBNT_WINAPI*)(const GUID* riid, GUID* pClsid);
[[nodiscard]] inline std::expected<TFnCoGetPSClsid, LoadError> ResolveCoGetPSClsid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetPSClsid>(s_cache, ModuleName, "CoGetPSClsid");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetPSClsid(const GUID* riid, GUID* pClsid) noexcept
{
    const auto fn = ResolveCoGetPSClsid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(riid, pClsid);
}
/// @brief Dynamic wrapper for `CoGetProcessIdentifier` (ord=301 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCoGetProcessIdentifier = std::int32_t(CBNT_WINAPI*)(void* objectContext);
[[nodiscard]] inline std::expected<TFnCoGetProcessIdentifier, LoadError> ResolveCoGetProcessIdentifier() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetProcessIdentifier>(s_cache, ModuleName, "CoGetProcessIdentifier");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetProcessIdentifier(void* objectContext) noexcept
{
    const auto fn = ResolveCoGetProcessIdentifier();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext);
}
/// @brief Dynamic wrapper for `CoGetStandardMarshal` (ord=302 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCoGetStandardMarshal = std::int32_t(CBNT_WINAPI*)(const GUID* riid, void* pUnk, std::uint32_t dwDestContext, void* pvDestContext, std::uint32_t mshlflags, void* ppMarshal);
[[nodiscard]] inline std::expected<TFnCoGetStandardMarshal, LoadError> ResolveCoGetStandardMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetStandardMarshal>(s_cache, ModuleName, "CoGetStandardMarshal");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetStandardMarshal(const GUID* riid, void* pUnk, std::uint32_t dwDestContext, void* pvDestContext, std::uint32_t mshlflags, void* ppMarshal) noexcept
{
    const auto fn = ResolveCoGetStandardMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(riid, pUnk, dwDestContext, pvDestContext, mshlflags, ppMarshal);
}
/// @brief Dynamic wrapper for `CoGetStdMarshalEx` (ord=303 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCoGetStdMarshalEx = std::int32_t(CBNT_WINAPI*)(void* pUnkOuter, std::uint32_t smexflags, void* ppUnkInner);
[[nodiscard]] inline std::expected<TFnCoGetStdMarshalEx, LoadError> ResolveCoGetStdMarshalEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetStdMarshalEx>(s_cache, ModuleName, "CoGetStdMarshalEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetStdMarshalEx(void* pUnkOuter, std::uint32_t smexflags, void* ppUnkInner) noexcept
{
    const auto fn = ResolveCoGetStdMarshalEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pUnkOuter, smexflags, ppUnkInner);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=304 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnCoGetSystemSecurityPermissions = std::int32_t(CBNT_WINAPI*)(std::int32_t comSDType, void** ppSD);
[[nodiscard]] inline std::expected<TFnCoGetSystemSecurityPermissions, LoadError> ResolveCoGetSystemSecurityPermissions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetSystemSecurityPermissions>(s_cache, ModuleName, "CoGetSystemSecurityPermissions");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetSystemSecurityPermissions(std::int32_t comSDType, void** ppSD) noexcept
{
    const auto fn = ResolveCoGetSystemSecurityPermissions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(comSDType, ppSD);
}
/// @brief Dynamic wrapper for `CoGetTreatAsClass` (ord=305 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoGetTreatAsClass = std::int32_t(CBNT_WINAPI*)(const GUID* clsidOld, GUID* pClsidNew);
[[nodiscard]] inline std::expected<TFnCoGetTreatAsClass, LoadError> ResolveCoGetTreatAsClass() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoGetTreatAsClass>(s_cache, ModuleName, "CoGetTreatAsClass");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoGetTreatAsClass(const GUID* clsidOld, GUID* pClsidNew) noexcept
{
    const auto fn = ResolveCoGetTreatAsClass();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsidOld, pClsidNew);
}
/// @brief Dynamic wrapper for `CoImpersonateClient` (ord=306 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnCoImpersonateClient = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCoImpersonateClient, LoadError> ResolveCoImpersonateClient() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoImpersonateClient>(s_cache, ModuleName, "CoImpersonateClient");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoImpersonateClient() noexcept
{
    const auto fn = ResolveCoImpersonateClient();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `CoIncrementMTAUsage` (ord=307 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoIncrementMTAUsage = std::int32_t(CBNT_WINAPI*)(void* pCookie);
[[nodiscard]] inline std::expected<TFnCoIncrementMTAUsage, LoadError> ResolveCoIncrementMTAUsage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoIncrementMTAUsage>(s_cache, ModuleName, "CoIncrementMTAUsage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoIncrementMTAUsage(void* pCookie) noexcept
{
    const auto fn = ResolveCoIncrementMTAUsage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCookie);
}
/// @brief Dynamic wrapper for `CoInitializeEx` (ord=308 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoInitializeEx = std::int32_t(CBNT_WINAPI*)(void* pvReserved, std::uint32_t dwCoInit);
[[nodiscard]] inline std::expected<TFnCoInitializeEx, LoadError> ResolveCoInitializeEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoInitializeEx>(s_cache, ModuleName, "CoInitializeEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoInitializeEx(void* pvReserved, std::uint32_t dwCoInit) noexcept
{
    const auto fn = ResolveCoInitializeEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvReserved, dwCoInit);
}
/// @brief Dynamic wrapper for `CoInitializeSecurity` (ord=309 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnCoInitializeSecurity = std::int32_t(CBNT_WINAPI*)(void* pSecDesc, std::int32_t cAuthSvc, void* asAuthSvc, void* pReserved1, std::uint32_t dwAuthnLevel, std::uint32_t dwImpLevel, void* pAuthList, std::uint32_t dwCapabilities, void* pReserved3);
[[nodiscard]] inline std::expected<TFnCoInitializeSecurity, LoadError> ResolveCoInitializeSecurity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoInitializeSecurity>(s_cache, ModuleName, "CoInitializeSecurity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoInitializeSecurity(void* pSecDesc, std::int32_t cAuthSvc, void* asAuthSvc, void* pReserved1, std::uint32_t dwAuthnLevel, std::uint32_t dwImpLevel, void* pAuthList, std::uint32_t dwCapabilities, void* pReserved3) noexcept
{
    const auto fn = ResolveCoInitializeSecurity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSecDesc, cAuthSvc, asAuthSvc, pReserved1, dwAuthnLevel, dwImpLevel, pAuthList, dwCapabilities, pReserved3);
}
/// @brief COM 16-bit WOW initialization thunk (8B stdcall). (ord=310 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnCoInitializeWOW = std::int32_t(CBNT_WINAPI*)(void* mallocInterface, void* wowThunk);
[[nodiscard]] inline std::expected<TFnCoInitializeWOW, LoadError> ResolveCoInitializeWOW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoInitializeWOW>(s_cache, ModuleName, "CoInitializeWOW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoInitializeWOW(void* mallocInterface, void* wowThunk) noexcept
{
    const auto fn = ResolveCoInitializeWOW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mallocInterface, wowThunk);
}
/// @brief Dynamic wrapper for `CoInvalidateRemoteMachineBindings` (ord=311 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoInvalidateRemoteMachineBindings = std::int32_t(CBNT_WINAPI*)(wchar_t* pszMachineName);
[[nodiscard]] inline std::expected<TFnCoInvalidateRemoteMachineBindings, LoadError> ResolveCoInvalidateRemoteMachineBindings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoInvalidateRemoteMachineBindings>(s_cache, ModuleName, "CoInvalidateRemoteMachineBindings");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoInvalidateRemoteMachineBindings(wchar_t* pszMachineName) noexcept
{
    const auto fn = ResolveCoInvalidateRemoteMachineBindings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszMachineName);
}
/// @brief Dynamic wrapper for `CoIsHandlerConnected` (ord=312 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoIsHandlerConnected = std::int32_t(CBNT_WINAPI*)(void* pUnk);
[[nodiscard]] inline std::expected<TFnCoIsHandlerConnected, LoadError> ResolveCoIsHandlerConnected() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoIsHandlerConnected>(s_cache, ModuleName, "CoIsHandlerConnected");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoIsHandlerConnected(void* pUnk) noexcept
{
    const auto fn = ResolveCoIsHandlerConnected();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pUnk);
}
/// @brief Dynamic wrapper for `CoIsOle1Class` (ord=313 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoIsOle1Class = std::int32_t(CBNT_WINAPI*)(const GUID* rclsid);
[[nodiscard]] inline std::expected<TFnCoIsOle1Class, LoadError> ResolveCoIsOle1Class() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoIsOle1Class>(s_cache, ModuleName, "CoIsOle1Class");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoIsOle1Class(const GUID* rclsid) noexcept
{
    const auto fn = ResolveCoIsOle1Class();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid);
}
/// @brief Dynamic wrapper for `CoLockObjectExternal` (ord=314 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCoLockObjectExternal = std::int32_t(CBNT_WINAPI*)(void* pUnk, std::int32_t fLock, std::int32_t fLastUnlockReleases);
[[nodiscard]] inline std::expected<TFnCoLockObjectExternal, LoadError> ResolveCoLockObjectExternal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoLockObjectExternal>(s_cache, ModuleName, "CoLockObjectExternal");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoLockObjectExternal(void* pUnk, std::int32_t fLock, std::int32_t fLastUnlockReleases) noexcept
{
    const auto fn = ResolveCoLockObjectExternal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pUnk, fLock, fLastUnlockReleases);
}
/// @brief Dynamic wrapper for `CoMarshalHresult` (ord=315 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoMarshalHresult = std::int32_t(CBNT_WINAPI*)(void* pstm, std::int32_t hresult);
[[nodiscard]] inline std::expected<TFnCoMarshalHresult, LoadError> ResolveCoMarshalHresult() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoMarshalHresult>(s_cache, ModuleName, "CoMarshalHresult");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoMarshalHresult(void* pstm, std::int32_t hresult) noexcept
{
    const auto fn = ResolveCoMarshalHresult();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstm, hresult);
}
/// @brief Dynamic wrapper for `CoMarshalInterThreadInterfaceInStream` (ord=316 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCoMarshalInterThreadInterfaceInStream = std::int32_t(CBNT_WINAPI*)(const GUID* riid, void* pUnk, void* ppStm);
[[nodiscard]] inline std::expected<TFnCoMarshalInterThreadInterfaceInStream, LoadError> ResolveCoMarshalInterThreadInterfaceInStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoMarshalInterThreadInterfaceInStream>(s_cache, ModuleName, "CoMarshalInterThreadInterfaceInStream");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoMarshalInterThreadInterfaceInStream(const GUID* riid, void* pUnk, void* ppStm) noexcept
{
    const auto fn = ResolveCoMarshalInterThreadInterfaceInStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(riid, pUnk, ppStm);
}
/// @brief Dynamic wrapper for `CoMarshalInterface` (ord=317 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCoMarshalInterface = std::int32_t(CBNT_WINAPI*)(void* pStm, const GUID* riid, void* pUnk, std::uint32_t dwDestContext, void* pvDestContext, std::uint32_t mshlflags);
[[nodiscard]] inline std::expected<TFnCoMarshalInterface, LoadError> ResolveCoMarshalInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoMarshalInterface>(s_cache, ModuleName, "CoMarshalInterface");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoMarshalInterface(void* pStm, const GUID* riid, void* pUnk, std::uint32_t dwDestContext, void* pvDestContext, std::uint32_t mshlflags) noexcept
{
    const auto fn = ResolveCoMarshalInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStm, riid, pUnk, dwDestContext, pvDestContext, mshlflags);
}
/// @brief Dynamic wrapper for `CoPopServiceDomain` (ord=318 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCoPopServiceDomain = std::int32_t(CBNT_WINAPI*)(void** ppObjContext);
[[nodiscard]] inline std::expected<TFnCoPopServiceDomain, LoadError> ResolveCoPopServiceDomain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoPopServiceDomain>(s_cache, ModuleName, "CoPopServiceDomain");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoPopServiceDomain(void** ppObjContext) noexcept
{
    const auto fn = ResolveCoPopServiceDomain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppObjContext);
}
/// @brief Dynamic wrapper for `CoPushServiceDomain` (ord=319 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCoPushServiceDomain = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnCoPushServiceDomain, LoadError> ResolveCoPushServiceDomain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoPushServiceDomain>(s_cache, ModuleName, "CoPushServiceDomain");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoPushServiceDomain(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveCoPushServiceDomain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `CoQueryAuthenticationServices` (ord=320 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCoQueryAuthenticationServices = std::int32_t(CBNT_WINAPI*)(std::uint32_t* pcAuthSvc, void** asAuthSvc);
[[nodiscard]] inline std::expected<TFnCoQueryAuthenticationServices, LoadError> ResolveCoQueryAuthenticationServices() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoQueryAuthenticationServices>(s_cache, ModuleName, "CoQueryAuthenticationServices");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoQueryAuthenticationServices(std::uint32_t* pcAuthSvc, void** asAuthSvc) noexcept
{
    const auto fn = ResolveCoQueryAuthenticationServices();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pcAuthSvc, asAuthSvc);
}
/// @brief Dynamic wrapper for `CoQueryClientBlanket` (ord=321 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCoQueryClientBlanket = std::int32_t(CBNT_WINAPI*)(std::uint32_t* pAuthnSvc, std::uint32_t* pAuthzSvc, wchar_t** pServerPrincName, std::uint32_t* pAuthnLevel, std::uint32_t* pImpLevel, void* pPrivs, std::uint32_t* pCapabilities);
[[nodiscard]] inline std::expected<TFnCoQueryClientBlanket, LoadError> ResolveCoQueryClientBlanket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoQueryClientBlanket>(s_cache, ModuleName, "CoQueryClientBlanket");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoQueryClientBlanket(std::uint32_t* pAuthnSvc, std::uint32_t* pAuthzSvc, wchar_t** pServerPrincName, std::uint32_t* pAuthnLevel, std::uint32_t* pImpLevel, void* pPrivs, std::uint32_t* pCapabilities) noexcept
{
    const auto fn = ResolveCoQueryClientBlanket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAuthnSvc, pAuthzSvc, pServerPrincName, pAuthnLevel, pImpLevel, pPrivs, pCapabilities);
}
/// @brief Dynamic wrapper for `CoQueryProxyBlanket` (ord=322 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnCoQueryProxyBlanket = std::int32_t(CBNT_WINAPI*)(void* pProxy, std::uint32_t* pwAuthnSvc, std::uint32_t* pAuthzSvc, wchar_t** pServerPrincName, std::uint32_t* pAuthnLevel, std::uint32_t* pImpLevel, void* pAuthInfo, std::uint32_t* pCapabilites);
[[nodiscard]] inline std::expected<TFnCoQueryProxyBlanket, LoadError> ResolveCoQueryProxyBlanket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoQueryProxyBlanket>(s_cache, ModuleName, "CoQueryProxyBlanket");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoQueryProxyBlanket(void* pProxy, std::uint32_t* pwAuthnSvc, std::uint32_t* pAuthzSvc, wchar_t** pServerPrincName, std::uint32_t* pAuthnLevel, std::uint32_t* pImpLevel, void* pAuthInfo, std::uint32_t* pCapabilites) noexcept
{
    const auto fn = ResolveCoQueryProxyBlanket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pProxy, pwAuthnSvc, pAuthzSvc, pServerPrincName, pAuthnLevel, pImpLevel, pAuthInfo, pCapabilites);
}
/// @brief Dynamic wrapper for `CoReactivateObject` (ord=323 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCoReactivateObject = std::int32_t(CBNT_WINAPI*)(void* context, void* context2);
[[nodiscard]] inline std::expected<TFnCoReactivateObject, LoadError> ResolveCoReactivateObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoReactivateObject>(s_cache, ModuleName, "CoReactivateObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoReactivateObject(void* context, void* context2) noexcept
{
    const auto fn = ResolveCoReactivateObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2);
}
/// @brief Dynamic wrapper for `CoRegisterActivationFilter` (ord=324 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoRegisterActivationFilter = std::int32_t(CBNT_WINAPI*)(void* pActivationFilter);
[[nodiscard]] inline std::expected<TFnCoRegisterActivationFilter, LoadError> ResolveCoRegisterActivationFilter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRegisterActivationFilter>(s_cache, ModuleName, "CoRegisterActivationFilter");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRegisterActivationFilter(void* pActivationFilter) noexcept
{
    const auto fn = ResolveCoRegisterActivationFilter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pActivationFilter);
}
/// @brief Dynamic wrapper for `CoRegisterClassObject` (ord=325 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCoRegisterClassObject = std::int32_t(CBNT_WINAPI*)(const GUID* rclsid, void* pUnk, std::uint32_t dwClsContext, std::uint32_t flags, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnCoRegisterClassObject, LoadError> ResolveCoRegisterClassObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRegisterClassObject>(s_cache, ModuleName, "CoRegisterClassObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRegisterClassObject(const GUID* rclsid, void* pUnk, std::uint32_t dwClsContext, std::uint32_t flags, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveCoRegisterClassObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, pUnk, dwClsContext, flags, outValue);
}
/// @brief Dynamic wrapper for `CoRegisterConsoleHandles` (ord=326 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCoRegisterConsoleHandles = std::int32_t(CBNT_WINAPI*)(HANDLE stdInputHandle, HANDLE stdOutputHandle, void* stdErrorHandle, std::uint64_t* consoleHandlesId);
[[nodiscard]] inline std::expected<TFnCoRegisterConsoleHandles, LoadError> ResolveCoRegisterConsoleHandles() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRegisterConsoleHandles>(s_cache, ModuleName, "CoRegisterConsoleHandles");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRegisterConsoleHandles(HANDLE stdInputHandle, HANDLE stdOutputHandle, void* stdErrorHandle, std::uint64_t* consoleHandlesId) noexcept
{
    const auto fn = ResolveCoRegisterConsoleHandles();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stdInputHandle, stdOutputHandle, stdErrorHandle, consoleHandlesId);
}
/// @brief Dynamic wrapper for `CoRegisterDeviceCatalog` (ord=327 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoRegisterDeviceCatalog = std::int32_t(CBNT_WINAPI*)(const wchar_t* deviceInstanceId, void* cookie);
[[nodiscard]] inline std::expected<TFnCoRegisterDeviceCatalog, LoadError> ResolveCoRegisterDeviceCatalog() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRegisterDeviceCatalog>(s_cache, ModuleName, "CoRegisterDeviceCatalog");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRegisterDeviceCatalog(const wchar_t* deviceInstanceId, void* cookie) noexcept
{
    const auto fn = ResolveCoRegisterDeviceCatalog();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(deviceInstanceId, cookie);
}
/// @brief Dynamic wrapper for `CoRegisterInitializeSpy` (ord=328 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoRegisterInitializeSpy = std::int32_t(CBNT_WINAPI*)(void* pSpy, ULARGE_INTEGER* puliCookie);
[[nodiscard]] inline std::expected<TFnCoRegisterInitializeSpy, LoadError> ResolveCoRegisterInitializeSpy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRegisterInitializeSpy>(s_cache, ModuleName, "CoRegisterInitializeSpy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRegisterInitializeSpy(void* pSpy, ULARGE_INTEGER* puliCookie) noexcept
{
    const auto fn = ResolveCoRegisterInitializeSpy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSpy, puliCookie);
}
/// @brief Dynamic wrapper for `CoRegisterMallocSpy` (ord=329 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoRegisterMallocSpy = std::int32_t(CBNT_WINAPI*)(void* pMallocSpy);
[[nodiscard]] inline std::expected<TFnCoRegisterMallocSpy, LoadError> ResolveCoRegisterMallocSpy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRegisterMallocSpy>(s_cache, ModuleName, "CoRegisterMallocSpy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRegisterMallocSpy(void* pMallocSpy) noexcept
{
    const auto fn = ResolveCoRegisterMallocSpy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pMallocSpy);
}
/// @brief Dynamic wrapper for `CoRegisterMessageFilter` (ord=330 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoRegisterMessageFilter = std::int32_t(CBNT_WINAPI*)(void* messageFilter, void* messageFilter2);
[[nodiscard]] inline std::expected<TFnCoRegisterMessageFilter, LoadError> ResolveCoRegisterMessageFilter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRegisterMessageFilter>(s_cache, ModuleName, "CoRegisterMessageFilter");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRegisterMessageFilter(void* messageFilter, void* messageFilter2) noexcept
{
    const auto fn = ResolveCoRegisterMessageFilter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(messageFilter, messageFilter2);
}
/// @brief Dynamic wrapper for `CoRegisterPSClsid` (ord=331 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoRegisterPSClsid = std::int32_t(CBNT_WINAPI*)(const GUID* riid, const GUID* rclsid);
[[nodiscard]] inline std::expected<TFnCoRegisterPSClsid, LoadError> ResolveCoRegisterPSClsid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRegisterPSClsid>(s_cache, ModuleName, "CoRegisterPSClsid");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRegisterPSClsid(const GUID* riid, const GUID* rclsid) noexcept
{
    const auto fn = ResolveCoRegisterPSClsid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(riid, rclsid);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=332 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnCoRegisterRacActivationToken = std::int32_t(CBNT_WINAPI*)(void* context, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnCoRegisterRacActivationToken, LoadError> ResolveCoRegisterRacActivationToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRegisterRacActivationToken>(s_cache, ModuleName, "CoRegisterRacActivationToken");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRegisterRacActivationToken(void* context, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveCoRegisterRacActivationToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outQword);
}
/// @brief Dynamic wrapper for `CoRegisterSurrogate` (ord=333 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoRegisterSurrogate = std::int32_t(CBNT_WINAPI*)(void* pSurrogate);
[[nodiscard]] inline std::expected<TFnCoRegisterSurrogate, LoadError> ResolveCoRegisterSurrogate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRegisterSurrogate>(s_cache, ModuleName, "CoRegisterSurrogate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRegisterSurrogate(void* pSurrogate) noexcept
{
    const auto fn = ResolveCoRegisterSurrogate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSurrogate);
}
/// @brief Dynamic wrapper for `CoRegisterSurrogateEx` (ord=334 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCoRegisterSurrogateEx = std::int32_t(CBNT_WINAPI*)(void* rguidProcessID, void* pISurrogate);
[[nodiscard]] inline std::expected<TFnCoRegisterSurrogateEx, LoadError> ResolveCoRegisterSurrogateEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRegisterSurrogateEx>(s_cache, ModuleName, "CoRegisterSurrogateEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRegisterSurrogateEx(void* rguidProcessID, void* pISurrogate) noexcept
{
    const auto fn = ResolveCoRegisterSurrogateEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rguidProcessID, pISurrogate);
}
/// @brief Dynamic wrapper for `CoReleaseMarshalData` (ord=335 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoReleaseMarshalData = std::int32_t(CBNT_WINAPI*)(void* pStm);
[[nodiscard]] inline std::expected<TFnCoReleaseMarshalData, LoadError> ResolveCoReleaseMarshalData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoReleaseMarshalData>(s_cache, ModuleName, "CoReleaseMarshalData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoReleaseMarshalData(void* pStm) noexcept
{
    const auto fn = ResolveCoReleaseMarshalData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStm);
}
/// @brief Dynamic wrapper for `CoReleaseServerProcess` (ord=336 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnCoReleaseServerProcess = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCoReleaseServerProcess, LoadError> ResolveCoReleaseServerProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoReleaseServerProcess>(s_cache, ModuleName, "CoReleaseServerProcess");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCoReleaseServerProcess() noexcept
{
    const auto fn = ResolveCoReleaseServerProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `CoResumeClassObjects` (ord=337 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnCoResumeClassObjects = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCoResumeClassObjects, LoadError> ResolveCoResumeClassObjects() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoResumeClassObjects>(s_cache, ModuleName, "CoResumeClassObjects");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoResumeClassObjects() noexcept
{
    const auto fn = ResolveCoResumeClassObjects();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=338 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnCoRetireServer = std::int32_t(CBNT_WINAPI*)(void* gUID);
[[nodiscard]] inline std::expected<TFnCoRetireServer, LoadError> ResolveCoRetireServer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRetireServer>(s_cache, ModuleName, "CoRetireServer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRetireServer(void* gUID) noexcept
{
    const auto fn = ResolveCoRetireServer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(gUID);
}
/// @brief Dynamic wrapper for `CoRevertToSelf` (ord=339 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnCoRevertToSelf = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCoRevertToSelf, LoadError> ResolveCoRevertToSelf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRevertToSelf>(s_cache, ModuleName, "CoRevertToSelf");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRevertToSelf() noexcept
{
    const auto fn = ResolveCoRevertToSelf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `CoRevokeClassObject` (ord=340 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoRevokeClassObject = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwRegister);
[[nodiscard]] inline std::expected<TFnCoRevokeClassObject, LoadError> ResolveCoRevokeClassObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRevokeClassObject>(s_cache, ModuleName, "CoRevokeClassObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRevokeClassObject(std::uint32_t dwRegister) noexcept
{
    const auto fn = ResolveCoRevokeClassObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwRegister);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=341 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnCoRevokeConsoleHandles = std::int32_t(CBNT_WINAPI*)(std::uint64_t value64);
[[nodiscard]] inline std::expected<TFnCoRevokeConsoleHandles, LoadError> ResolveCoRevokeConsoleHandles() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRevokeConsoleHandles>(s_cache, ModuleName, "CoRevokeConsoleHandles");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRevokeConsoleHandles(std::uint64_t value64) noexcept
{
    const auto fn = ResolveCoRevokeConsoleHandles();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value64);
}
/// @brief Official Win11 SDK um/combaseapi.h WINOLEAPI CoRevokeDeviceCatalog (caught by Proof Layer 3). (ord=342 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnCoRevokeDeviceCatalog = std::int32_t(CBNT_WINAPI*)(void* cookie);
[[nodiscard]] inline std::expected<TFnCoRevokeDeviceCatalog, LoadError> ResolveCoRevokeDeviceCatalog() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRevokeDeviceCatalog>(s_cache, ModuleName, "CoRevokeDeviceCatalog");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRevokeDeviceCatalog(void* cookie) noexcept
{
    const auto fn = ResolveCoRevokeDeviceCatalog();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cookie);
}
/// @brief Dynamic wrapper for `CoRevokeInitializeSpy` (ord=343 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoRevokeInitializeSpy = std::int32_t(CBNT_WINAPI*)(ULARGE_INTEGER uliCookie);
[[nodiscard]] inline std::expected<TFnCoRevokeInitializeSpy, LoadError> ResolveCoRevokeInitializeSpy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRevokeInitializeSpy>(s_cache, ModuleName, "CoRevokeInitializeSpy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRevokeInitializeSpy(ULARGE_INTEGER uliCookie) noexcept
{
    const auto fn = ResolveCoRevokeInitializeSpy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uliCookie);
}
/// @brief Dynamic wrapper for `CoRevokeMallocSpy` (ord=344 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnCoRevokeMallocSpy = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCoRevokeMallocSpy, LoadError> ResolveCoRevokeMallocSpy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRevokeMallocSpy>(s_cache, ModuleName, "CoRevokeMallocSpy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRevokeMallocSpy() noexcept
{
    const auto fn = ResolveCoRevokeMallocSpy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=345 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnCoRevokeRacActivationToken = std::int32_t(CBNT_WINAPI*)(std::uint64_t value64);
[[nodiscard]] inline std::expected<TFnCoRevokeRacActivationToken, LoadError> ResolveCoRevokeRacActivationToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoRevokeRacActivationToken>(s_cache, ModuleName, "CoRevokeRacActivationToken");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoRevokeRacActivationToken(std::uint64_t value64) noexcept
{
    const auto fn = ResolveCoRevokeRacActivationToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value64);
}
/// @brief Dynamic wrapper for `CoSetCancelObject` (ord=346 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoSetCancelObject = std::int32_t(CBNT_WINAPI*)(void* pUnk);
[[nodiscard]] inline std::expected<TFnCoSetCancelObject, LoadError> ResolveCoSetCancelObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoSetCancelObject>(s_cache, ModuleName, "CoSetCancelObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoSetCancelObject(void* pUnk) noexcept
{
    const auto fn = ResolveCoSetCancelObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pUnk);
}
/// @brief Dynamic wrapper for `CoSetErrorInfo` (ord=347 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCoSetErrorInfo = std::int32_t(CBNT_WINAPI*)(std::int32_t value, void* context);
[[nodiscard]] inline std::expected<TFnCoSetErrorInfo, LoadError> ResolveCoSetErrorInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoSetErrorInfo>(s_cache, ModuleName, "CoSetErrorInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoSetErrorInfo(std::int32_t value, void* context) noexcept
{
    const auto fn = ResolveCoSetErrorInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, context);
}
/// @brief Dynamic wrapper for `CoSetOutgoingCallState` (ord=348 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCoSetOutgoingCallState = std::int32_t(CBNT_WINAPI*)(std::uint64_t* outQword, std::uint64_t* outQword2);
[[nodiscard]] inline std::expected<TFnCoSetOutgoingCallState, LoadError> ResolveCoSetOutgoingCallState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoSetOutgoingCallState>(s_cache, ModuleName, "CoSetOutgoingCallState");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoSetOutgoingCallState(std::uint64_t* outQword, std::uint64_t* outQword2) noexcept
{
    const auto fn = ResolveCoSetOutgoingCallState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outQword, outQword2);
}
/// @brief Dynamic wrapper for `CoSetProxyBlanket` (ord=349 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnCoSetProxyBlanket = std::int32_t(CBNT_WINAPI*)(void* pProxy, std::uint32_t dwAuthnSvc, std::uint32_t dwAuthzSvc, wchar_t* pServerPrincName, std::uint32_t dwAuthnLevel, std::uint32_t dwImpLevel, void* pAuthInfo, std::uint32_t dwCapabilities);
[[nodiscard]] inline std::expected<TFnCoSetProxyBlanket, LoadError> ResolveCoSetProxyBlanket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoSetProxyBlanket>(s_cache, ModuleName, "CoSetProxyBlanket");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoSetProxyBlanket(void* pProxy, std::uint32_t dwAuthnSvc, std::uint32_t dwAuthzSvc, wchar_t* pServerPrincName, std::uint32_t dwAuthnLevel, std::uint32_t dwImpLevel, void* pAuthInfo, std::uint32_t dwCapabilities) noexcept
{
    const auto fn = ResolveCoSetProxyBlanket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pProxy, dwAuthnSvc, dwAuthzSvc, pServerPrincName, dwAuthnLevel, dwImpLevel, pAuthInfo, dwCapabilities);
}
/// @brief Dynamic wrapper for `CoSuspendClassObjects` (ord=350 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnCoSuspendClassObjects = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCoSuspendClassObjects, LoadError> ResolveCoSuspendClassObjects() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoSuspendClassObjects>(s_cache, ModuleName, "CoSuspendClassObjects");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoSuspendClassObjects() noexcept
{
    const auto fn = ResolveCoSuspendClassObjects();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `CoSwitchCallContext` (ord=351 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoSwitchCallContext = std::int32_t(CBNT_WINAPI*)(void* pNewObject, void** ppOldObject);
[[nodiscard]] inline std::expected<TFnCoSwitchCallContext, LoadError> ResolveCoSwitchCallContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoSwitchCallContext>(s_cache, ModuleName, "CoSwitchCallContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoSwitchCallContext(void* pNewObject, void** ppOldObject) noexcept
{
    const auto fn = ResolveCoSwitchCallContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pNewObject, ppOldObject);
}
/// @brief Dynamic wrapper for `CoTaskMemAlloc` (ord=352 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCoTaskMemAlloc = void*(CBNT_WINAPI*)(std::size_t cb);
[[nodiscard]] inline std::expected<TFnCoTaskMemAlloc, LoadError> ResolveCoTaskMemAlloc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoTaskMemAlloc>(s_cache, ModuleName, "CoTaskMemAlloc");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCoTaskMemAlloc(std::size_t cb) noexcept
{
    const auto fn = ResolveCoTaskMemAlloc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cb);
}
/// @brief Dynamic wrapper for `CoTaskMemFree` (ord=353 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCoTaskMemFree = void(CBNT_WINAPI*)(void* pv);
[[nodiscard]] inline std::expected<TFnCoTaskMemFree, LoadError> ResolveCoTaskMemFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoTaskMemFree>(s_cache, ModuleName, "CoTaskMemFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCoTaskMemFree(void* pv) noexcept
{
    const auto fn = ResolveCoTaskMemFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pv);
    return {};
}
/// @brief Dynamic wrapper for `CoTaskMemRealloc` (ord=354 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCoTaskMemRealloc = void*(CBNT_WINAPI*)(void* pv, std::size_t cb);
[[nodiscard]] inline std::expected<TFnCoTaskMemRealloc, LoadError> ResolveCoTaskMemRealloc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoTaskMemRealloc>(s_cache, ModuleName, "CoTaskMemRealloc");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeCoTaskMemRealloc(void* pv, std::size_t cb) noexcept
{
    const auto fn = ResolveCoTaskMemRealloc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pv, cb);
}
/// @brief Dynamic wrapper for `CoTestCancel` (ord=355 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnCoTestCancel = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCoTestCancel, LoadError> ResolveCoTestCancel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoTestCancel>(s_cache, ModuleName, "CoTestCancel");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoTestCancel() noexcept
{
    const auto fn = ResolveCoTestCancel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `CoTreatAsClass` (ord=356 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoTreatAsClass = std::int32_t(CBNT_WINAPI*)(const GUID* clsidOld, const GUID* clsidNew);
[[nodiscard]] inline std::expected<TFnCoTreatAsClass, LoadError> ResolveCoTreatAsClass() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoTreatAsClass>(s_cache, ModuleName, "CoTreatAsClass");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoTreatAsClass(const GUID* clsidOld, const GUID* clsidNew) noexcept
{
    const auto fn = ResolveCoTreatAsClass();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsidOld, clsidNew);
}
/// @brief Dynamic wrapper for `CoUninitialize` (ord=357 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnCoUninitialize = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCoUninitialize, LoadError> ResolveCoUninitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoUninitialize>(s_cache, ModuleName, "CoUninitialize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCoUninitialize() noexcept
{
    const auto fn = ResolveCoUninitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=358 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnCoUnloadingWOW = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnCoUnloadingWOW, LoadError> ResolveCoUnloadingWOW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoUnloadingWOW>(s_cache, ModuleName, "CoUnloadingWOW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoUnloadingWOW(std::int32_t value) noexcept
{
    const auto fn = ResolveCoUnloadingWOW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Dynamic wrapper for `CoUnmarshalHresult` (ord=359 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCoUnmarshalHresult = std::int32_t(CBNT_WINAPI*)(void* pstm, std::int32_t* phresult);
[[nodiscard]] inline std::expected<TFnCoUnmarshalHresult, LoadError> ResolveCoUnmarshalHresult() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoUnmarshalHresult>(s_cache, ModuleName, "CoUnmarshalHresult");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoUnmarshalHresult(void* pstm, std::int32_t* phresult) noexcept
{
    const auto fn = ResolveCoUnmarshalHresult();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstm, phresult);
}
/// @brief Dynamic wrapper for `CoUnmarshalInterface` (ord=360 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCoUnmarshalInterface = std::int32_t(CBNT_WINAPI*)(void* pStm, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnCoUnmarshalInterface, LoadError> ResolveCoUnmarshalInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoUnmarshalInterface>(s_cache, ModuleName, "CoUnmarshalInterface");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoUnmarshalInterface(void* pStm, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveCoUnmarshalInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pStm, riid, ppv);
}
/// @brief Official combase.pdb LF_FUNC_ID (aligned with ole32 forwarder, caught by Proof Layer 3). (ord=361 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnCoVrfCheckThreadState = std::int32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnCoVrfCheckThreadState, LoadError> ResolveCoVrfCheckThreadState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoVrfCheckThreadState>(s_cache, ModuleName, "CoVrfCheckThreadState");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoVrfCheckThreadState(void* context) noexcept
{
    const auto fn = ResolveCoVrfCheckThreadState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Dynamic wrapper for `CoVrfGetThreadState` (ord=362 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCoVrfGetThreadState = std::int32_t(CBNT_WINAPI*)(std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnCoVrfGetThreadState, LoadError> ResolveCoVrfGetThreadState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoVrfGetThreadState>(s_cache, ModuleName, "CoVrfGetThreadState");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoVrfGetThreadState(std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveCoVrfGetThreadState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outQword);
}
/// @brief Dynamic wrapper for `CoVrfReleaseThreadState` (ord=363 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCoVrfReleaseThreadState = void(CBNT_WINAPI*)(void* block);
[[nodiscard]] inline std::expected<TFnCoVrfReleaseThreadState, LoadError> ResolveCoVrfReleaseThreadState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoVrfReleaseThreadState>(s_cache, ModuleName, "CoVrfReleaseThreadState");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCoVrfReleaseThreadState(void* block) noexcept
{
    const auto fn = ResolveCoVrfReleaseThreadState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(block);
    return {};
}
/// @brief Dynamic wrapper for `CoWaitForMultipleHandles` (ord=364 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCoWaitForMultipleHandles = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwFlags, std::uint32_t dwTimeout, std::uint32_t cHandles, HANDLE* pHandles, std::uint32_t* dwindex);
[[nodiscard]] inline std::expected<TFnCoWaitForMultipleHandles, LoadError> ResolveCoWaitForMultipleHandles() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoWaitForMultipleHandles>(s_cache, ModuleName, "CoWaitForMultipleHandles");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoWaitForMultipleHandles(std::uint32_t dwFlags, std::uint32_t dwTimeout, std::uint32_t cHandles, HANDLE* pHandles, std::uint32_t* dwindex) noexcept
{
    const auto fn = ResolveCoWaitForMultipleHandles();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwFlags, dwTimeout, cHandles, pHandles, dwindex);
}
/// @brief Dynamic wrapper for `CoWaitForMultipleObjects` (ord=365 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCoWaitForMultipleObjects = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwFlags, std::uint32_t dwTimeout, std::uint32_t cHandles, const HANDLE* pHandles, std::uint32_t* dwindex);
[[nodiscard]] inline std::expected<TFnCoWaitForMultipleObjects, LoadError> ResolveCoWaitForMultipleObjects() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoWaitForMultipleObjects>(s_cache, ModuleName, "CoWaitForMultipleObjects");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCoWaitForMultipleObjects(std::uint32_t dwFlags, std::uint32_t dwTimeout, std::uint32_t cHandles, const HANDLE* pHandles, std::uint32_t* dwindex) noexcept
{
    const auto fn = ResolveCoWaitForMultipleObjects();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwFlags, dwTimeout, cHandles, pHandles, dwindex);
}
/// @brief Dynamic wrapper for `CreateErrorInfo` (ord=366 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCreateErrorInfo = std::int32_t(CBNT_WINAPI*)(void** pperrinfo);
[[nodiscard]] inline std::expected<TFnCreateErrorInfo, LoadError> ResolveCreateErrorInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateErrorInfo>(s_cache, ModuleName, "CreateErrorInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateErrorInfo(void** pperrinfo) noexcept
{
    const auto fn = ResolveCreateErrorInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pperrinfo);
}
/// @brief Dynamic wrapper for `CreateStreamOnHGlobal` (ord=367 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCreateStreamOnHGlobal = std::int32_t(CBNT_WINAPI*)(HGLOBAL hGlobal, std::int32_t fDeleteOnRelease, void* ppstm);
[[nodiscard]] inline std::expected<TFnCreateStreamOnHGlobal, LoadError> ResolveCreateStreamOnHGlobal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateStreamOnHGlobal>(s_cache, ModuleName, "CreateStreamOnHGlobal");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateStreamOnHGlobal(HGLOBAL hGlobal, std::int32_t fDeleteOnRelease, void* ppstm) noexcept
{
    const auto fn = ResolveCreateStreamOnHGlobal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hGlobal, fDeleteOnRelease, ppstm);
}
/// @brief Dynamic wrapper for `DcomChannelSetHResult` (ord=368 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnDcomChannelSetHResult = std::int32_t(CBNT_WINAPI*)(void* pvReserved, std::uint32_t* pulReserved, std::int32_t appsHR);
[[nodiscard]] inline std::expected<TFnDcomChannelSetHResult, LoadError> ResolveDcomChannelSetHResult() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDcomChannelSetHResult>(s_cache, ModuleName, "DcomChannelSetHResult");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDcomChannelSetHResult(void* pvReserved, std::uint32_t* pulReserved, std::int32_t appsHR) noexcept
{
    const auto fn = ResolveDcomChannelSetHResult();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvReserved, pulReserved, appsHR);
}
/// @brief Dynamic wrapper for `DllDebugObjectRPCHook` (ord=369 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDllDebugObjectRPCHook = std::uintptr_t(CBNT_WINAPI*)(std::int32_t value, void* context);
[[nodiscard]] inline std::expected<TFnDllDebugObjectRPCHook, LoadError> ResolveDllDebugObjectRPCHook() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDllDebugObjectRPCHook>(s_cache, ModuleName, "DllDebugObjectRPCHook");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDllDebugObjectRPCHook(std::int32_t value, void* context) noexcept
{
    const auto fn = ResolveDllDebugObjectRPCHook();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, context);
}
/// @brief Dynamic wrapper for `DllGetActivationFactory` (ord=370 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `DllGetClassObject` (ord=371 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `EnableHookObject` (ord=372 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnEnableHookObject = std::int32_t(CBNT_WINAPI*)(std::int32_t value, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnEnableHookObject, LoadError> ResolveEnableHookObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnEnableHookObject>(s_cache, ModuleName, "EnableHookObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeEnableHookObject(std::int32_t value, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveEnableHookObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, outInt);
}
/// @brief Dynamic wrapper for `FreePropVariantArray` (ord=373 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnFreePropVariantArray = std::int32_t(CBNT_WINAPI*)(std::uint32_t cVariants, void* rgvars);
[[nodiscard]] inline std::expected<TFnFreePropVariantArray, LoadError> ResolveFreePropVariantArray() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFreePropVariantArray>(s_cache, ModuleName, "FreePropVariantArray");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeFreePropVariantArray(std::uint32_t cVariants, void* rgvars) noexcept
{
    const auto fn = ResolveFreePropVariantArray();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cVariants, rgvars);
}
/// @brief Dynamic wrapper for `FreePropVariantArrayWorker` (ord=374 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnFreePropVariantArrayWorker = std::int32_t(CBNT_WINAPI*)(std::uint32_t cVariants, void* pvarg, std::int32_t value);
[[nodiscard]] inline std::expected<TFnFreePropVariantArrayWorker, LoadError> ResolveFreePropVariantArrayWorker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFreePropVariantArrayWorker>(s_cache, ModuleName, "FreePropVariantArrayWorker");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeFreePropVariantArrayWorker(std::uint32_t cVariants, void* pvarg, std::int32_t value) noexcept
{
    const auto fn = ResolveFreePropVariantArrayWorker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cVariants, pvarg, value);
}
/// @brief Dynamic wrapper for `GetCatalogHelper` (ord=375 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnGetCatalogHelper = std::int32_t(CBNT_WINAPI*)(void* riid, void** ppvObj);
[[nodiscard]] inline std::expected<TFnGetCatalogHelper, LoadError> ResolveGetCatalogHelper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetCatalogHelper>(s_cache, ModuleName, "GetCatalogHelper");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetCatalogHelper(void* riid, void** ppvObj) noexcept
{
    const auto fn = ResolveGetCatalogHelper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(riid, ppvObj);
}
/// @brief Dynamic wrapper for `GetErrorInfo` (ord=376 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnGetErrorInfo = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwReserved, void** pperrinfo);
[[nodiscard]] inline std::expected<TFnGetErrorInfo, LoadError> ResolveGetErrorInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetErrorInfo>(s_cache, ModuleName, "GetErrorInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetErrorInfo(std::uint32_t dwReserved, void** pperrinfo) noexcept
{
    const auto fn = ResolveGetErrorInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwReserved, pperrinfo);
}
/// @brief Dynamic wrapper for `GetFuncDescs` (ord=377 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnGetFuncDescs = std::uintptr_t(CBNT_WINAPI*)(void* pRefTypeInfo, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnGetFuncDescs, LoadError> ResolveGetFuncDescs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetFuncDescs>(s_cache, ModuleName, "GetFuncDescs");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeGetFuncDescs(void* pRefTypeInfo, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveGetFuncDescs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRefTypeInfo, contextValue);
}
/// @brief Dynamic wrapper for `GetHGlobalFromStream` (ord=378 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnGetHGlobalFromStream = std::int32_t(CBNT_WINAPI*)(void* pstm, HGLOBAL* phglobal);
[[nodiscard]] inline std::expected<TFnGetHGlobalFromStream, LoadError> ResolveGetHGlobalFromStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetHGlobalFromStream>(s_cache, ModuleName, "GetHGlobalFromStream");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetHGlobalFromStream(void* pstm, HGLOBAL* phglobal) noexcept
{
    const auto fn = ResolveGetHGlobalFromStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstm, phglobal);
}
/// @brief COM channel hook interface getter (4B stdcall). (ord=379 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnGetHookInterface = std::int32_t(CBNT_WINAPI*)(void** outHookInterface);
[[nodiscard]] inline std::expected<TFnGetHookInterface, LoadError> ResolveGetHookInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetHookInterface>(s_cache, ModuleName, "GetHookInterface");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetHookInterface(void** outHookInterface) noexcept
{
    const auto fn = ResolveGetHookInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outHookInterface);
}
/// @brief Dynamic wrapper for `GetRestrictedErrorInfo` (ord=380 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnGetRestrictedErrorInfo = std::int32_t(CBNT_WINAPI*)(void** ppRestrictedErrorInfo);
[[nodiscard]] inline std::expected<TFnGetRestrictedErrorInfo, LoadError> ResolveGetRestrictedErrorInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetRestrictedErrorInfo>(s_cache, ModuleName, "GetRestrictedErrorInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetRestrictedErrorInfo(void** ppRestrictedErrorInfo) noexcept
{
    const auto fn = ResolveGetRestrictedErrorInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppRestrictedErrorInfo);
}
/// @brief Dynamic wrapper for `HACCEL_UserFree` (ord=381 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnHACCEL_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HACCEL* userObject);
[[nodiscard]] inline std::expected<TFnHACCEL_UserFree, LoadError> ResolveHACCEL_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHACCEL_UserFree>(s_cache, ModuleName, "HACCEL_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHACCEL_UserFree(std::uint32_t* rpcFlags, HACCEL* userObject) noexcept
{
    const auto fn = ResolveHACCEL_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HACCEL_UserFree64` (ord=382 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHACCEL_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HACCEL* userObject);
[[nodiscard]] inline std::expected<TFnHACCEL_UserFree64, LoadError> ResolveHACCEL_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHACCEL_UserFree64>(s_cache, ModuleName, "HACCEL_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHACCEL_UserFree64(std::uint32_t* rpcFlags, HACCEL* userObject) noexcept
{
    const auto fn = ResolveHACCEL_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HACCEL_UserMarshal` (ord=383 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHACCEL_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HACCEL* userObject);
[[nodiscard]] inline std::expected<TFnHACCEL_UserMarshal, LoadError> ResolveHACCEL_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHACCEL_UserMarshal>(s_cache, ModuleName, "HACCEL_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHACCEL_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HACCEL* userObject) noexcept
{
    const auto fn = ResolveHACCEL_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HACCEL_UserMarshal64` (ord=384 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHACCEL_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HACCEL* userObject);
[[nodiscard]] inline std::expected<TFnHACCEL_UserMarshal64, LoadError> ResolveHACCEL_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHACCEL_UserMarshal64>(s_cache, ModuleName, "HACCEL_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHACCEL_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HACCEL* userObject) noexcept
{
    const auto fn = ResolveHACCEL_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HACCEL_UserSize` (ord=385 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHACCEL_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HACCEL* userObject);
[[nodiscard]] inline std::expected<TFnHACCEL_UserSize, LoadError> ResolveHACCEL_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHACCEL_UserSize>(s_cache, ModuleName, "HACCEL_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHACCEL_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HACCEL* userObject) noexcept
{
    const auto fn = ResolveHACCEL_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HACCEL_UserSize64` (ord=386 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHACCEL_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HACCEL* userObject);
[[nodiscard]] inline std::expected<TFnHACCEL_UserSize64, LoadError> ResolveHACCEL_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHACCEL_UserSize64>(s_cache, ModuleName, "HACCEL_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHACCEL_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HACCEL* userObject) noexcept
{
    const auto fn = ResolveHACCEL_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HACCEL_UserUnmarshal` (ord=387 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHACCEL_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HACCEL* userObject);
[[nodiscard]] inline std::expected<TFnHACCEL_UserUnmarshal, LoadError> ResolveHACCEL_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHACCEL_UserUnmarshal>(s_cache, ModuleName, "HACCEL_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHACCEL_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HACCEL* userObject) noexcept
{
    const auto fn = ResolveHACCEL_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HACCEL_UserUnmarshal64` (ord=388 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHACCEL_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HACCEL* userObject);
[[nodiscard]] inline std::expected<TFnHACCEL_UserUnmarshal64, LoadError> ResolveHACCEL_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHACCEL_UserUnmarshal64>(s_cache, ModuleName, "HACCEL_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHACCEL_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HACCEL* userObject) noexcept
{
    const auto fn = ResolveHACCEL_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HBITMAP_UserFree` (ord=389 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnHBITMAP_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HBITMAP* userObject);
[[nodiscard]] inline std::expected<TFnHBITMAP_UserFree, LoadError> ResolveHBITMAP_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBITMAP_UserFree>(s_cache, ModuleName, "HBITMAP_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHBITMAP_UserFree(std::uint32_t* rpcFlags, HBITMAP* userObject) noexcept
{
    const auto fn = ResolveHBITMAP_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HBITMAP_UserFree64` (ord=390 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHBITMAP_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HBITMAP* userObject);
[[nodiscard]] inline std::expected<TFnHBITMAP_UserFree64, LoadError> ResolveHBITMAP_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBITMAP_UserFree64>(s_cache, ModuleName, "HBITMAP_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHBITMAP_UserFree64(std::uint32_t* rpcFlags, HBITMAP* userObject) noexcept
{
    const auto fn = ResolveHBITMAP_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HBITMAP_UserMarshal` (ord=391 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHBITMAP_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HBITMAP* userObject);
[[nodiscard]] inline std::expected<TFnHBITMAP_UserMarshal, LoadError> ResolveHBITMAP_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBITMAP_UserMarshal>(s_cache, ModuleName, "HBITMAP_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHBITMAP_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HBITMAP* userObject) noexcept
{
    const auto fn = ResolveHBITMAP_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HBITMAP_UserMarshal64` (ord=392 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHBITMAP_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HBITMAP* userObject);
[[nodiscard]] inline std::expected<TFnHBITMAP_UserMarshal64, LoadError> ResolveHBITMAP_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBITMAP_UserMarshal64>(s_cache, ModuleName, "HBITMAP_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHBITMAP_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HBITMAP* userObject) noexcept
{
    const auto fn = ResolveHBITMAP_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HBITMAP_UserSize` (ord=393 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHBITMAP_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HBITMAP* userObject);
[[nodiscard]] inline std::expected<TFnHBITMAP_UserSize, LoadError> ResolveHBITMAP_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBITMAP_UserSize>(s_cache, ModuleName, "HBITMAP_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHBITMAP_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HBITMAP* userObject) noexcept
{
    const auto fn = ResolveHBITMAP_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HBITMAP_UserSize64` (ord=394 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHBITMAP_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HBITMAP* userObject);
[[nodiscard]] inline std::expected<TFnHBITMAP_UserSize64, LoadError> ResolveHBITMAP_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBITMAP_UserSize64>(s_cache, ModuleName, "HBITMAP_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHBITMAP_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HBITMAP* userObject) noexcept
{
    const auto fn = ResolveHBITMAP_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HBITMAP_UserUnmarshal` (ord=395 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHBITMAP_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HBITMAP* userObject);
[[nodiscard]] inline std::expected<TFnHBITMAP_UserUnmarshal, LoadError> ResolveHBITMAP_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBITMAP_UserUnmarshal>(s_cache, ModuleName, "HBITMAP_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHBITMAP_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HBITMAP* userObject) noexcept
{
    const auto fn = ResolveHBITMAP_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HBITMAP_UserUnmarshal64` (ord=396 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHBITMAP_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HBITMAP* userObject);
[[nodiscard]] inline std::expected<TFnHBITMAP_UserUnmarshal64, LoadError> ResolveHBITMAP_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBITMAP_UserUnmarshal64>(s_cache, ModuleName, "HBITMAP_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHBITMAP_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HBITMAP* userObject) noexcept
{
    const auto fn = ResolveHBITMAP_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=397 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnHBRUSH_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void** hBRUSH);
[[nodiscard]] inline std::expected<TFnHBRUSH_UserFree, LoadError> ResolveHBRUSH_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBRUSH_UserFree>(s_cache, ModuleName, "HBRUSH_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHBRUSH_UserFree(std::uint32_t* rpcFlags, void** hBRUSH) noexcept
{
    const auto fn = ResolveHBRUSH_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, hBRUSH);
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=398 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHBRUSH_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void** hBRUSH);
[[nodiscard]] inline std::expected<TFnHBRUSH_UserFree64, LoadError> ResolveHBRUSH_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBRUSH_UserFree64>(s_cache, ModuleName, "HBRUSH_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHBRUSH_UserFree64(std::uint32_t* rpcFlags, void** hBRUSH) noexcept
{
    const auto fn = ResolveHBRUSH_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, hBRUSH);
    return {};
}
/// @brief Dynamic wrapper for `HBRUSH_UserMarshal` (ord=399 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnHBRUSH_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject);
[[nodiscard]] inline std::expected<TFnHBRUSH_UserMarshal, LoadError> ResolveHBRUSH_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBRUSH_UserMarshal>(s_cache, ModuleName, "HBRUSH_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHBRUSH_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject) noexcept
{
    const auto fn = ResolveHBRUSH_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=400 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHBRUSH_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hBRUSH);
[[nodiscard]] inline std::expected<TFnHBRUSH_UserMarshal64, LoadError> ResolveHBRUSH_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBRUSH_UserMarshal64>(s_cache, ModuleName, "HBRUSH_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHBRUSH_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hBRUSH) noexcept
{
    const auto fn = ResolveHBRUSH_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, hBRUSH);
}
/// @brief Dynamic wrapper for `HBRUSH_UserSize` (ord=401 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnHBRUSH_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject);
[[nodiscard]] inline std::expected<TFnHBRUSH_UserSize, LoadError> ResolveHBRUSH_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBRUSH_UserSize>(s_cache, ModuleName, "HBRUSH_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHBRUSH_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject) noexcept
{
    const auto fn = ResolveHBRUSH_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=402 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHBRUSH_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hBRUSH);
[[nodiscard]] inline std::expected<TFnHBRUSH_UserSize64, LoadError> ResolveHBRUSH_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBRUSH_UserSize64>(s_cache, ModuleName, "HBRUSH_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHBRUSH_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, void** hBRUSH) noexcept
{
    const auto fn = ResolveHBRUSH_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, hBRUSH);
}
/// @brief Dynamic wrapper for `HBRUSH_UserUnmarshal` (ord=403 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnHBRUSH_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject);
[[nodiscard]] inline std::expected<TFnHBRUSH_UserUnmarshal, LoadError> ResolveHBRUSH_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBRUSH_UserUnmarshal>(s_cache, ModuleName, "HBRUSH_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHBRUSH_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject) noexcept
{
    const auto fn = ResolveHBRUSH_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=404 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnHBRUSH_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hBRUSH);
[[nodiscard]] inline std::expected<TFnHBRUSH_UserUnmarshal64, LoadError> ResolveHBRUSH_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHBRUSH_UserUnmarshal64>(s_cache, ModuleName, "HBRUSH_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHBRUSH_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void** hBRUSH) noexcept
{
    const auto fn = ResolveHBRUSH_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, hBRUSH);
}
/// @brief Dynamic wrapper for `HDC_UserFree` (ord=405 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnHDC_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HDC* userObject);
[[nodiscard]] inline std::expected<TFnHDC_UserFree, LoadError> ResolveHDC_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHDC_UserFree>(s_cache, ModuleName, "HDC_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHDC_UserFree(std::uint32_t* rpcFlags, HDC* userObject) noexcept
{
    const auto fn = ResolveHDC_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HDC_UserFree64` (ord=406 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHDC_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HDC* userObject);
[[nodiscard]] inline std::expected<TFnHDC_UserFree64, LoadError> ResolveHDC_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHDC_UserFree64>(s_cache, ModuleName, "HDC_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHDC_UserFree64(std::uint32_t* rpcFlags, HDC* userObject) noexcept
{
    const auto fn = ResolveHDC_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HDC_UserMarshal` (ord=407 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHDC_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HDC* userObject);
[[nodiscard]] inline std::expected<TFnHDC_UserMarshal, LoadError> ResolveHDC_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHDC_UserMarshal>(s_cache, ModuleName, "HDC_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHDC_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HDC* userObject) noexcept
{
    const auto fn = ResolveHDC_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HDC_UserMarshal64` (ord=408 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHDC_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HDC* userObject);
[[nodiscard]] inline std::expected<TFnHDC_UserMarshal64, LoadError> ResolveHDC_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHDC_UserMarshal64>(s_cache, ModuleName, "HDC_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHDC_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HDC* userObject) noexcept
{
    const auto fn = ResolveHDC_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HDC_UserSize` (ord=409 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHDC_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HDC* userObject);
[[nodiscard]] inline std::expected<TFnHDC_UserSize, LoadError> ResolveHDC_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHDC_UserSize>(s_cache, ModuleName, "HDC_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHDC_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HDC* userObject) noexcept
{
    const auto fn = ResolveHDC_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HDC_UserSize64` (ord=410 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHDC_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HDC* userObject);
[[nodiscard]] inline std::expected<TFnHDC_UserSize64, LoadError> ResolveHDC_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHDC_UserSize64>(s_cache, ModuleName, "HDC_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHDC_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HDC* userObject) noexcept
{
    const auto fn = ResolveHDC_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HDC_UserUnmarshal` (ord=411 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHDC_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HDC* userObject);
[[nodiscard]] inline std::expected<TFnHDC_UserUnmarshal, LoadError> ResolveHDC_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHDC_UserUnmarshal>(s_cache, ModuleName, "HDC_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHDC_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HDC* userObject) noexcept
{
    const auto fn = ResolveHDC_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HDC_UserUnmarshal64` (ord=412 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHDC_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HDC* userObject);
[[nodiscard]] inline std::expected<TFnHDC_UserUnmarshal64, LoadError> ResolveHDC_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHDC_UserUnmarshal64>(s_cache, ModuleName, "HDC_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHDC_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HDC* userObject) noexcept
{
    const auto fn = ResolveHDC_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HGLOBAL_UserFree` (ord=413 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnHGLOBAL_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HGLOBAL* userObject);
[[nodiscard]] inline std::expected<TFnHGLOBAL_UserFree, LoadError> ResolveHGLOBAL_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHGLOBAL_UserFree>(s_cache, ModuleName, "HGLOBAL_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHGLOBAL_UserFree(std::uint32_t* rpcFlags, HGLOBAL* userObject) noexcept
{
    const auto fn = ResolveHGLOBAL_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HGLOBAL_UserFree64` (ord=414 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHGLOBAL_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HGLOBAL* userObject);
[[nodiscard]] inline std::expected<TFnHGLOBAL_UserFree64, LoadError> ResolveHGLOBAL_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHGLOBAL_UserFree64>(s_cache, ModuleName, "HGLOBAL_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHGLOBAL_UserFree64(std::uint32_t* rpcFlags, HGLOBAL* userObject) noexcept
{
    const auto fn = ResolveHGLOBAL_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HGLOBAL_UserMarshal` (ord=415 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHGLOBAL_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HGLOBAL* userObject);
[[nodiscard]] inline std::expected<TFnHGLOBAL_UserMarshal, LoadError> ResolveHGLOBAL_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHGLOBAL_UserMarshal>(s_cache, ModuleName, "HGLOBAL_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHGLOBAL_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HGLOBAL* userObject) noexcept
{
    const auto fn = ResolveHGLOBAL_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HGLOBAL_UserMarshal64` (ord=416 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHGLOBAL_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HGLOBAL* userObject);
[[nodiscard]] inline std::expected<TFnHGLOBAL_UserMarshal64, LoadError> ResolveHGLOBAL_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHGLOBAL_UserMarshal64>(s_cache, ModuleName, "HGLOBAL_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHGLOBAL_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HGLOBAL* userObject) noexcept
{
    const auto fn = ResolveHGLOBAL_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HGLOBAL_UserSize` (ord=417 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHGLOBAL_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HGLOBAL* userObject);
[[nodiscard]] inline std::expected<TFnHGLOBAL_UserSize, LoadError> ResolveHGLOBAL_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHGLOBAL_UserSize>(s_cache, ModuleName, "HGLOBAL_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHGLOBAL_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HGLOBAL* userObject) noexcept
{
    const auto fn = ResolveHGLOBAL_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HGLOBAL_UserSize64` (ord=418 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHGLOBAL_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HGLOBAL* userObject);
[[nodiscard]] inline std::expected<TFnHGLOBAL_UserSize64, LoadError> ResolveHGLOBAL_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHGLOBAL_UserSize64>(s_cache, ModuleName, "HGLOBAL_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHGLOBAL_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HGLOBAL* userObject) noexcept
{
    const auto fn = ResolveHGLOBAL_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HGLOBAL_UserUnmarshal` (ord=419 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHGLOBAL_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HGLOBAL* userObject);
[[nodiscard]] inline std::expected<TFnHGLOBAL_UserUnmarshal, LoadError> ResolveHGLOBAL_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHGLOBAL_UserUnmarshal>(s_cache, ModuleName, "HGLOBAL_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHGLOBAL_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HGLOBAL* userObject) noexcept
{
    const auto fn = ResolveHGLOBAL_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HGLOBAL_UserUnmarshal64` (ord=420 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHGLOBAL_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HGLOBAL* userObject);
[[nodiscard]] inline std::expected<TFnHGLOBAL_UserUnmarshal64, LoadError> ResolveHGLOBAL_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHGLOBAL_UserUnmarshal64>(s_cache, ModuleName, "HGLOBAL_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHGLOBAL_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HGLOBAL* userObject) noexcept
{
    const auto fn = ResolveHGLOBAL_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HICON_UserFree` (ord=421 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnHICON_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HICON* userObject);
[[nodiscard]] inline std::expected<TFnHICON_UserFree, LoadError> ResolveHICON_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHICON_UserFree>(s_cache, ModuleName, "HICON_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHICON_UserFree(std::uint32_t* rpcFlags, HICON* userObject) noexcept
{
    const auto fn = ResolveHICON_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HICON_UserFree64` (ord=422 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHICON_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HICON* userObject);
[[nodiscard]] inline std::expected<TFnHICON_UserFree64, LoadError> ResolveHICON_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHICON_UserFree64>(s_cache, ModuleName, "HICON_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHICON_UserFree64(std::uint32_t* rpcFlags, HICON* userObject) noexcept
{
    const auto fn = ResolveHICON_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HICON_UserMarshal` (ord=423 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHICON_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HICON* userObject);
[[nodiscard]] inline std::expected<TFnHICON_UserMarshal, LoadError> ResolveHICON_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHICON_UserMarshal>(s_cache, ModuleName, "HICON_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHICON_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HICON* userObject) noexcept
{
    const auto fn = ResolveHICON_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HICON_UserMarshal64` (ord=424 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHICON_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HICON* userObject);
[[nodiscard]] inline std::expected<TFnHICON_UserMarshal64, LoadError> ResolveHICON_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHICON_UserMarshal64>(s_cache, ModuleName, "HICON_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHICON_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HICON* userObject) noexcept
{
    const auto fn = ResolveHICON_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HICON_UserSize` (ord=425 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHICON_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HICON* userObject);
[[nodiscard]] inline std::expected<TFnHICON_UserSize, LoadError> ResolveHICON_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHICON_UserSize>(s_cache, ModuleName, "HICON_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHICON_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HICON* userObject) noexcept
{
    const auto fn = ResolveHICON_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HICON_UserSize64` (ord=426 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHICON_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HICON* userObject);
[[nodiscard]] inline std::expected<TFnHICON_UserSize64, LoadError> ResolveHICON_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHICON_UserSize64>(s_cache, ModuleName, "HICON_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHICON_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HICON* userObject) noexcept
{
    const auto fn = ResolveHICON_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HICON_UserUnmarshal` (ord=427 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHICON_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HICON* userObject);
[[nodiscard]] inline std::expected<TFnHICON_UserUnmarshal, LoadError> ResolveHICON_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHICON_UserUnmarshal>(s_cache, ModuleName, "HICON_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHICON_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HICON* userObject) noexcept
{
    const auto fn = ResolveHICON_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HICON_UserUnmarshal64` (ord=428 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHICON_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HICON* userObject);
[[nodiscard]] inline std::expected<TFnHICON_UserUnmarshal64, LoadError> ResolveHICON_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHICON_UserUnmarshal64>(s_cache, ModuleName, "HICON_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHICON_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HICON* userObject) noexcept
{
    const auto fn = ResolveHICON_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HMENU_UserFree` (ord=429 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnHMENU_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HMENU* userObject);
[[nodiscard]] inline std::expected<TFnHMENU_UserFree, LoadError> ResolveHMENU_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMENU_UserFree>(s_cache, ModuleName, "HMENU_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHMENU_UserFree(std::uint32_t* rpcFlags, HMENU* userObject) noexcept
{
    const auto fn = ResolveHMENU_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HMENU_UserFree64` (ord=430 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHMENU_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HMENU* userObject);
[[nodiscard]] inline std::expected<TFnHMENU_UserFree64, LoadError> ResolveHMENU_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMENU_UserFree64>(s_cache, ModuleName, "HMENU_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHMENU_UserFree64(std::uint32_t* rpcFlags, HMENU* userObject) noexcept
{
    const auto fn = ResolveHMENU_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HMENU_UserMarshal` (ord=431 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHMENU_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMENU* userObject);
[[nodiscard]] inline std::expected<TFnHMENU_UserMarshal, LoadError> ResolveHMENU_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMENU_UserMarshal>(s_cache, ModuleName, "HMENU_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMENU_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMENU* userObject) noexcept
{
    const auto fn = ResolveHMENU_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HMENU_UserMarshal64` (ord=432 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHMENU_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMENU* userObject);
[[nodiscard]] inline std::expected<TFnHMENU_UserMarshal64, LoadError> ResolveHMENU_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMENU_UserMarshal64>(s_cache, ModuleName, "HMENU_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMENU_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMENU* userObject) noexcept
{
    const auto fn = ResolveHMENU_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HMENU_UserSize` (ord=433 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHMENU_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HMENU* userObject);
[[nodiscard]] inline std::expected<TFnHMENU_UserSize, LoadError> ResolveHMENU_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMENU_UserSize>(s_cache, ModuleName, "HMENU_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHMENU_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HMENU* userObject) noexcept
{
    const auto fn = ResolveHMENU_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HMENU_UserSize64` (ord=434 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHMENU_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HMENU* userObject);
[[nodiscard]] inline std::expected<TFnHMENU_UserSize64, LoadError> ResolveHMENU_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMENU_UserSize64>(s_cache, ModuleName, "HMENU_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHMENU_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HMENU* userObject) noexcept
{
    const auto fn = ResolveHMENU_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HMENU_UserUnmarshal` (ord=435 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHMENU_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMENU* userObject);
[[nodiscard]] inline std::expected<TFnHMENU_UserUnmarshal, LoadError> ResolveHMENU_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMENU_UserUnmarshal>(s_cache, ModuleName, "HMENU_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMENU_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMENU* userObject) noexcept
{
    const auto fn = ResolveHMENU_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HMENU_UserUnmarshal64` (ord=436 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHMENU_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMENU* userObject);
[[nodiscard]] inline std::expected<TFnHMENU_UserUnmarshal64, LoadError> ResolveHMENU_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMENU_UserUnmarshal64>(s_cache, ModuleName, "HMENU_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMENU_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMENU* userObject) noexcept
{
    const auto fn = ResolveHMENU_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HMONITOR_UserFree` (ord=437 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnHMONITOR_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HMONITOR* userObject);
[[nodiscard]] inline std::expected<TFnHMONITOR_UserFree, LoadError> ResolveHMONITOR_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMONITOR_UserFree>(s_cache, ModuleName, "HMONITOR_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHMONITOR_UserFree(std::uint32_t* rpcFlags, HMONITOR* userObject) noexcept
{
    const auto fn = ResolveHMONITOR_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HMONITOR_UserFree64` (ord=438 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHMONITOR_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HMONITOR* userObject);
[[nodiscard]] inline std::expected<TFnHMONITOR_UserFree64, LoadError> ResolveHMONITOR_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMONITOR_UserFree64>(s_cache, ModuleName, "HMONITOR_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHMONITOR_UserFree64(std::uint32_t* rpcFlags, HMONITOR* userObject) noexcept
{
    const auto fn = ResolveHMONITOR_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HMONITOR_UserMarshal` (ord=439 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHMONITOR_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMONITOR* userObject);
[[nodiscard]] inline std::expected<TFnHMONITOR_UserMarshal, LoadError> ResolveHMONITOR_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMONITOR_UserMarshal>(s_cache, ModuleName, "HMONITOR_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMONITOR_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMONITOR* userObject) noexcept
{
    const auto fn = ResolveHMONITOR_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HMONITOR_UserMarshal64` (ord=440 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHMONITOR_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMONITOR* userObject);
[[nodiscard]] inline std::expected<TFnHMONITOR_UserMarshal64, LoadError> ResolveHMONITOR_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMONITOR_UserMarshal64>(s_cache, ModuleName, "HMONITOR_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMONITOR_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMONITOR* userObject) noexcept
{
    const auto fn = ResolveHMONITOR_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HMONITOR_UserSize` (ord=441 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHMONITOR_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HMONITOR* userObject);
[[nodiscard]] inline std::expected<TFnHMONITOR_UserSize, LoadError> ResolveHMONITOR_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMONITOR_UserSize>(s_cache, ModuleName, "HMONITOR_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHMONITOR_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HMONITOR* userObject) noexcept
{
    const auto fn = ResolveHMONITOR_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HMONITOR_UserSize64` (ord=442 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHMONITOR_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HMONITOR* userObject);
[[nodiscard]] inline std::expected<TFnHMONITOR_UserSize64, LoadError> ResolveHMONITOR_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMONITOR_UserSize64>(s_cache, ModuleName, "HMONITOR_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHMONITOR_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HMONITOR* userObject) noexcept
{
    const auto fn = ResolveHMONITOR_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HMONITOR_UserUnmarshal` (ord=443 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHMONITOR_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMONITOR* userObject);
[[nodiscard]] inline std::expected<TFnHMONITOR_UserUnmarshal, LoadError> ResolveHMONITOR_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMONITOR_UserUnmarshal>(s_cache, ModuleName, "HMONITOR_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMONITOR_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMONITOR* userObject) noexcept
{
    const auto fn = ResolveHMONITOR_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HMONITOR_UserUnmarshal64` (ord=444 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHMONITOR_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMONITOR* userObject);
[[nodiscard]] inline std::expected<TFnHMONITOR_UserUnmarshal64, LoadError> ResolveHMONITOR_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHMONITOR_UserUnmarshal64>(s_cache, ModuleName, "HMONITOR_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHMONITOR_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HMONITOR* userObject) noexcept
{
    const auto fn = ResolveHMONITOR_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HPALETTE_UserFree` (ord=445 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnHPALETTE_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HPALETTE* userObject);
[[nodiscard]] inline std::expected<TFnHPALETTE_UserFree, LoadError> ResolveHPALETTE_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHPALETTE_UserFree>(s_cache, ModuleName, "HPALETTE_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHPALETTE_UserFree(std::uint32_t* rpcFlags, HPALETTE* userObject) noexcept
{
    const auto fn = ResolveHPALETTE_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HPALETTE_UserFree64` (ord=446 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHPALETTE_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HPALETTE* userObject);
[[nodiscard]] inline std::expected<TFnHPALETTE_UserFree64, LoadError> ResolveHPALETTE_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHPALETTE_UserFree64>(s_cache, ModuleName, "HPALETTE_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHPALETTE_UserFree64(std::uint32_t* rpcFlags, HPALETTE* userObject) noexcept
{
    const auto fn = ResolveHPALETTE_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HPALETTE_UserMarshal` (ord=447 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHPALETTE_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HPALETTE* userObject);
[[nodiscard]] inline std::expected<TFnHPALETTE_UserMarshal, LoadError> ResolveHPALETTE_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHPALETTE_UserMarshal>(s_cache, ModuleName, "HPALETTE_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHPALETTE_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HPALETTE* userObject) noexcept
{
    const auto fn = ResolveHPALETTE_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HPALETTE_UserMarshal64` (ord=448 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHPALETTE_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HPALETTE* userObject);
[[nodiscard]] inline std::expected<TFnHPALETTE_UserMarshal64, LoadError> ResolveHPALETTE_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHPALETTE_UserMarshal64>(s_cache, ModuleName, "HPALETTE_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHPALETTE_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HPALETTE* userObject) noexcept
{
    const auto fn = ResolveHPALETTE_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HPALETTE_UserSize` (ord=449 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHPALETTE_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HPALETTE* userObject);
[[nodiscard]] inline std::expected<TFnHPALETTE_UserSize, LoadError> ResolveHPALETTE_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHPALETTE_UserSize>(s_cache, ModuleName, "HPALETTE_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHPALETTE_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HPALETTE* userObject) noexcept
{
    const auto fn = ResolveHPALETTE_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HPALETTE_UserSize64` (ord=450 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHPALETTE_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HPALETTE* userObject);
[[nodiscard]] inline std::expected<TFnHPALETTE_UserSize64, LoadError> ResolveHPALETTE_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHPALETTE_UserSize64>(s_cache, ModuleName, "HPALETTE_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHPALETTE_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HPALETTE* userObject) noexcept
{
    const auto fn = ResolveHPALETTE_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HPALETTE_UserUnmarshal` (ord=451 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHPALETTE_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HPALETTE* userObject);
[[nodiscard]] inline std::expected<TFnHPALETTE_UserUnmarshal, LoadError> ResolveHPALETTE_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHPALETTE_UserUnmarshal>(s_cache, ModuleName, "HPALETTE_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHPALETTE_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HPALETTE* userObject) noexcept
{
    const auto fn = ResolveHPALETTE_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HPALETTE_UserUnmarshal64` (ord=452 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHPALETTE_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HPALETTE* userObject);
[[nodiscard]] inline std::expected<TFnHPALETTE_UserUnmarshal64, LoadError> ResolveHPALETTE_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHPALETTE_UserUnmarshal64>(s_cache, ModuleName, "HPALETTE_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHPALETTE_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HPALETTE* userObject) noexcept
{
    const auto fn = ResolveHPALETTE_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HRGN_UserFree` (ord=72 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnHRGN_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HRGN* userObject);
[[nodiscard]] inline std::expected<TFnHRGN_UserFree, LoadError> ResolveHRGN_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHRGN_UserFree>(s_cache, ModuleName, "HRGN_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHRGN_UserFree(std::uint32_t* rpcFlags, HRGN* userObject) noexcept
{
    const auto fn = ResolveHRGN_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HRGN_UserFree64` (ord=62 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHRGN_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HRGN* userObject);
[[nodiscard]] inline std::expected<TFnHRGN_UserFree64, LoadError> ResolveHRGN_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHRGN_UserFree64>(s_cache, ModuleName, "HRGN_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHRGN_UserFree64(std::uint32_t* rpcFlags, HRGN* userObject) noexcept
{
    const auto fn = ResolveHRGN_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HRGN_UserMarshal` (ord=74 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHRGN_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HRGN* userObject);
[[nodiscard]] inline std::expected<TFnHRGN_UserMarshal, LoadError> ResolveHRGN_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHRGN_UserMarshal>(s_cache, ModuleName, "HRGN_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHRGN_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HRGN* userObject) noexcept
{
    const auto fn = ResolveHRGN_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HRGN_UserMarshal64` (ord=73 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHRGN_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HRGN* userObject);
[[nodiscard]] inline std::expected<TFnHRGN_UserMarshal64, LoadError> ResolveHRGN_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHRGN_UserMarshal64>(s_cache, ModuleName, "HRGN_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHRGN_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HRGN* userObject) noexcept
{
    const auto fn = ResolveHRGN_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HRGN_UserSize` (ord=76 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHRGN_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HRGN* userObject);
[[nodiscard]] inline std::expected<TFnHRGN_UserSize, LoadError> ResolveHRGN_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHRGN_UserSize>(s_cache, ModuleName, "HRGN_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHRGN_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HRGN* userObject) noexcept
{
    const auto fn = ResolveHRGN_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HRGN_UserSize64` (ord=75 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHRGN_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HRGN* userObject);
[[nodiscard]] inline std::expected<TFnHRGN_UserSize64, LoadError> ResolveHRGN_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHRGN_UserSize64>(s_cache, ModuleName, "HRGN_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHRGN_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HRGN* userObject) noexcept
{
    const auto fn = ResolveHRGN_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HRGN_UserUnmarshal` (ord=78 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHRGN_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HRGN* userObject);
[[nodiscard]] inline std::expected<TFnHRGN_UserUnmarshal, LoadError> ResolveHRGN_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHRGN_UserUnmarshal>(s_cache, ModuleName, "HRGN_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHRGN_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HRGN* userObject) noexcept
{
    const auto fn = ResolveHRGN_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HRGN_UserUnmarshal64` (ord=77 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHRGN_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HRGN* userObject);
[[nodiscard]] inline std::expected<TFnHRGN_UserUnmarshal64, LoadError> ResolveHRGN_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHRGN_UserUnmarshal64>(s_cache, ModuleName, "HRGN_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHRGN_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HRGN* userObject) noexcept
{
    const auto fn = ResolveHRGN_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HSTRING_UserFree` (ord=453 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnHSTRING_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void* userObject);
[[nodiscard]] inline std::expected<TFnHSTRING_UserFree, LoadError> ResolveHSTRING_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHSTRING_UserFree>(s_cache, ModuleName, "HSTRING_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHSTRING_UserFree(std::uint32_t* rpcFlags, void* userObject) noexcept
{
    const auto fn = ResolveHSTRING_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HSTRING_UserFree64` (ord=454 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHSTRING_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, void* userObject);
[[nodiscard]] inline std::expected<TFnHSTRING_UserFree64, LoadError> ResolveHSTRING_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHSTRING_UserFree64>(s_cache, ModuleName, "HSTRING_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHSTRING_UserFree64(std::uint32_t* rpcFlags, void* userObject) noexcept
{
    const auto fn = ResolveHSTRING_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HSTRING_UserMarshal` (ord=455 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHSTRING_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject);
[[nodiscard]] inline std::expected<TFnHSTRING_UserMarshal, LoadError> ResolveHSTRING_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHSTRING_UserMarshal>(s_cache, ModuleName, "HSTRING_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHSTRING_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject) noexcept
{
    const auto fn = ResolveHSTRING_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HSTRING_UserMarshal64` (ord=456 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHSTRING_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject);
[[nodiscard]] inline std::expected<TFnHSTRING_UserMarshal64, LoadError> ResolveHSTRING_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHSTRING_UserMarshal64>(s_cache, ModuleName, "HSTRING_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHSTRING_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject) noexcept
{
    const auto fn = ResolveHSTRING_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HSTRING_UserSize` (ord=457 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHSTRING_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject);
[[nodiscard]] inline std::expected<TFnHSTRING_UserSize, LoadError> ResolveHSTRING_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHSTRING_UserSize>(s_cache, ModuleName, "HSTRING_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHSTRING_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject) noexcept
{
    const auto fn = ResolveHSTRING_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HSTRING_UserSize64` (ord=458 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHSTRING_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject);
[[nodiscard]] inline std::expected<TFnHSTRING_UserSize64, LoadError> ResolveHSTRING_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHSTRING_UserSize64>(s_cache, ModuleName, "HSTRING_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHSTRING_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, void* userObject) noexcept
{
    const auto fn = ResolveHSTRING_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HSTRING_UserUnmarshal` (ord=459 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHSTRING_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject);
[[nodiscard]] inline std::expected<TFnHSTRING_UserUnmarshal, LoadError> ResolveHSTRING_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHSTRING_UserUnmarshal>(s_cache, ModuleName, "HSTRING_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHSTRING_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject) noexcept
{
    const auto fn = ResolveHSTRING_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HSTRING_UserUnmarshal64` (ord=460 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHSTRING_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject);
[[nodiscard]] inline std::expected<TFnHSTRING_UserUnmarshal64, LoadError> ResolveHSTRING_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHSTRING_UserUnmarshal64>(s_cache, ModuleName, "HSTRING_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHSTRING_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, void* userObject) noexcept
{
    const auto fn = ResolveHSTRING_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HWND_UserFree` (ord=461 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnHWND_UserFree = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HWND* userObject);
[[nodiscard]] inline std::expected<TFnHWND_UserFree, LoadError> ResolveHWND_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserFree>(s_cache, ModuleName, "HWND_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHWND_UserFree(std::uint32_t* rpcFlags, HWND* userObject) noexcept
{
    const auto fn = ResolveHWND_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HWND_UserFree64` (ord=462 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHWND_UserFree64 = void(CBNT_WINAPI*)(std::uint32_t* rpcFlags, HWND* userObject);
[[nodiscard]] inline std::expected<TFnHWND_UserFree64, LoadError> ResolveHWND_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserFree64>(s_cache, ModuleName, "HWND_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHWND_UserFree64(std::uint32_t* rpcFlags, HWND* userObject) noexcept
{
    const auto fn = ResolveHWND_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rpcFlags, userObject);
    return {};
}
/// @brief Dynamic wrapper for `HWND_UserMarshal` (ord=463 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHWND_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject);
[[nodiscard]] inline std::expected<TFnHWND_UserMarshal, LoadError> ResolveHWND_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserMarshal>(s_cache, ModuleName, "HWND_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHWND_UserMarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject) noexcept
{
    const auto fn = ResolveHWND_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HWND_UserMarshal64` (ord=464 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHWND_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject);
[[nodiscard]] inline std::expected<TFnHWND_UserMarshal64, LoadError> ResolveHWND_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserMarshal64>(s_cache, ModuleName, "HWND_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHWND_UserMarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject) noexcept
{
    const auto fn = ResolveHWND_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HWND_UserSize` (ord=465 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHWND_UserSize = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HWND* userObject);
[[nodiscard]] inline std::expected<TFnHWND_UserSize, LoadError> ResolveHWND_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserSize>(s_cache, ModuleName, "HWND_UserSize");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHWND_UserSize(std::uint32_t* rpcFlags, std::uint32_t wireSize, HWND* userObject) noexcept
{
    const auto fn = ResolveHWND_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HWND_UserSize64` (ord=466 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHWND_UserSize64 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint32_t wireSize, HWND* userObject);
[[nodiscard]] inline std::expected<TFnHWND_UserSize64, LoadError> ResolveHWND_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserSize64>(s_cache, ModuleName, "HWND_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeHWND_UserSize64(std::uint32_t* rpcFlags, std::uint32_t wireSize, HWND* userObject) noexcept
{
    const auto fn = ResolveHWND_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireSize, userObject);
}
/// @brief Dynamic wrapper for `HWND_UserUnmarshal` (ord=467 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnHWND_UserUnmarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject);
[[nodiscard]] inline std::expected<TFnHWND_UserUnmarshal, LoadError> ResolveHWND_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserUnmarshal>(s_cache, ModuleName, "HWND_UserUnmarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHWND_UserUnmarshal(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject) noexcept
{
    const auto fn = ResolveHWND_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HWND_UserUnmarshal64` (ord=468 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnHWND_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject);
[[nodiscard]] inline std::expected<TFnHWND_UserUnmarshal64, LoadError> ResolveHWND_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHWND_UserUnmarshal64>(s_cache, ModuleName, "HWND_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeHWND_UserUnmarshal64(std::uint32_t* rpcFlags, std::uint8_t* wireBuffer, HWND* userObject) noexcept
{
    const auto fn = ResolveHWND_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, wireBuffer, userObject);
}
/// @brief Dynamic wrapper for `HkOleRegisterObject` (ord=469 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnHkOleRegisterObject = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, const void* inputBuffer2, void* context, std::int32_t value);
[[nodiscard]] inline std::expected<TFnHkOleRegisterObject, LoadError> ResolveHkOleRegisterObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHkOleRegisterObject>(s_cache, ModuleName, "HkOleRegisterObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeHkOleRegisterObject(const void* inputBuffer, const void* inputBuffer2, void* context, std::int32_t value) noexcept
{
    const auto fn = ResolveHkOleRegisterObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBuffer2, context, value);
}
/// @brief Dynamic wrapper for `IIDFromString` (ord=470 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnIIDFromString = std::int32_t(CBNT_WINAPI*)(const wchar_t* str, GUID* iid);
[[nodiscard]] inline std::expected<TFnIIDFromString, LoadError> ResolveIIDFromString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIIDFromString>(s_cache, ModuleName, "IIDFromString");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIIDFromString(const wchar_t* str, GUID* iid) noexcept
{
    const auto fn = ResolveIIDFromString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, iid);
}
/// @brief Dynamic wrapper for `InternalAppInvokeExceptionFilter` (ord=471 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnInternalAppInvokeExceptionFilter = std::uintptr_t(CBNT_WINAPI*)(void* ep, void* pvObject, void* riid, std::uint32_t dwMethod);
[[nodiscard]] inline std::expected<TFnInternalAppInvokeExceptionFilter, LoadError> ResolveInternalAppInvokeExceptionFilter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalAppInvokeExceptionFilter>(s_cache, ModuleName, "InternalAppInvokeExceptionFilter");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeInternalAppInvokeExceptionFilter(void* ep, void* pvObject, void* riid, std::uint32_t dwMethod) noexcept
{
    const auto fn = ResolveInternalAppInvokeExceptionFilter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ep, pvObject, riid, dwMethod);
}
/// @brief Dynamic wrapper for `InternalCAggIdRelease` (ord=472 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnInternalCAggIdRelease = void(CBNT_WINAPI*)(std::uint8_t* pMemory);
[[nodiscard]] inline std::expected<TFnInternalCAggIdRelease, LoadError> ResolveInternalCAggIdRelease() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCAggIdRelease>(s_cache, ModuleName, "InternalCAggIdRelease");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeInternalCAggIdRelease(std::uint8_t* pMemory) noexcept
{
    const auto fn = ResolveInternalCAggIdRelease();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pMemory);
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=473 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnInternalCAggIdSetHandler = std::int32_t(CBNT_WINAPI*)(void* cAggId, void* iUnknown);
[[nodiscard]] inline std::expected<TFnInternalCAggIdSetHandler, LoadError> ResolveInternalCAggIdSetHandler() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCAggIdSetHandler>(s_cache, ModuleName, "InternalCAggIdSetHandler");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCAggIdSetHandler(void* cAggId, void* iUnknown) noexcept
{
    const auto fn = ResolveInternalCAggIdSetHandler();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cAggId, iUnknown);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=474 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnInternalCCFreeUnused = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnInternalCCFreeUnused, LoadError> ResolveInternalCCFreeUnused() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCCFreeUnused>(s_cache, ModuleName, "InternalCCFreeUnused");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCCFreeUnused(std::uint32_t flags) noexcept
{
    const auto fn = ResolveInternalCCFreeUnused();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Dynamic wrapper for `InternalCCGetClassInformationForDde` (ord=475 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnInternalCCGetClassInformationForDde = std::int32_t(CBNT_WINAPI*)(const void* clsid, void* ddeInfo);
[[nodiscard]] inline std::expected<TFnInternalCCGetClassInformationForDde, LoadError> ResolveInternalCCGetClassInformationForDde() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCCGetClassInformationForDde>(s_cache, ModuleName, "InternalCCGetClassInformationForDde");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCCGetClassInformationForDde(const void* clsid, void* ddeInfo) noexcept
{
    const auto fn = ResolveInternalCCGetClassInformationForDde();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, ddeInfo);
}
/// @brief Dynamic wrapper for `InternalCCGetClassInformationFromKey` (ord=476 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnInternalCCGetClassInformationFromKey = std::int32_t(CBNT_WINAPI*)(void* ddeInfo);
[[nodiscard]] inline std::expected<TFnInternalCCGetClassInformationFromKey, LoadError> ResolveInternalCCGetClassInformationFromKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCCGetClassInformationFromKey>(s_cache, ModuleName, "InternalCCGetClassInformationFromKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCCGetClassInformationFromKey(void* ddeInfo) noexcept
{
    const auto fn = ResolveInternalCCGetClassInformationFromKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ddeInfo);
}
/// @brief Dynamic wrapper for `InternalCCSetDdeServerWindow` (ord=477 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnInternalCCSetDdeServerWindow = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t dwRegister, void* context);
[[nodiscard]] inline std::expected<TFnInternalCCSetDdeServerWindow, LoadError> ResolveInternalCCSetDdeServerWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCCSetDdeServerWindow>(s_cache, ModuleName, "InternalCCSetDdeServerWindow");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeInternalCCSetDdeServerWindow(std::uint32_t dwRegister, void* context) noexcept
{
    const auto fn = ResolveInternalCCSetDdeServerWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwRegister, context);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=478 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=16B)
using TFnInternalCMLSendReceive = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, void* context, std::uint32_t* outValue, void* iInternalChannelBuffer);
[[nodiscard]] inline std::expected<TFnInternalCMLSendReceive, LoadError> ResolveInternalCMLSendReceive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCMLSendReceive>(s_cache, ModuleName, "InternalCMLSendReceive");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCMLSendReceive(std::uint32_t flags, void* context, std::uint32_t* outValue, void* iInternalChannelBuffer) noexcept
{
    const auto fn = ResolveInternalCMLSendReceive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, context, outValue, iInternalChannelBuffer);
}
/// @brief Dynamic wrapper for `InternalCMLSendReceive2` (ord=479 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnInternalCMLSendReceive2 = std::uintptr_t(CBNT_WINAPI*)(const void* inputBuffer, std::uintptr_t contextValue, std::int64_t* outInt64);
[[nodiscard]] inline std::expected<TFnInternalCMLSendReceive2, LoadError> ResolveInternalCMLSendReceive2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCMLSendReceive2>(s_cache, ModuleName, "InternalCMLSendReceive2");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeInternalCMLSendReceive2(const void* inputBuffer, std::uintptr_t contextValue, std::int64_t* outInt64) noexcept
{
    const auto fn = ResolveInternalCMLSendReceive2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, contextValue, outInt64);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=480 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnInternalCStdIdentityGetIProxyManager = void*(CBNT_WINAPI*)(void* cStdIdentity);
[[nodiscard]] inline std::expected<TFnInternalCStdIdentityGetIProxyManager, LoadError> ResolveInternalCStdIdentityGetIProxyManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCStdIdentityGetIProxyManager>(s_cache, ModuleName, "InternalCStdIdentityGetIProxyManager");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeInternalCStdIdentityGetIProxyManager(void* cStdIdentity) noexcept
{
    const auto fn = ResolveInternalCStdIdentityGetIProxyManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cStdIdentity);
}
/// @brief Dynamic wrapper for `InternalCStdIdentityGetInternalUnk` (ord=481 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnInternalCStdIdentityGetInternalUnk = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnInternalCStdIdentityGetInternalUnk, LoadError> ResolveInternalCStdIdentityGetInternalUnk() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCStdIdentityGetInternalUnk>(s_cache, ModuleName, "InternalCStdIdentityGetInternalUnk");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeInternalCStdIdentityGetInternalUnk(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveInternalCStdIdentityGetInternalUnk();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=482 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnInternalCStdIdentityUpdateFlags = std::uint32_t(CBNT_WINAPI*)(void* cStdIdentity, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnInternalCStdIdentityUpdateFlags, LoadError> ResolveInternalCStdIdentityUpdateFlags() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCStdIdentityUpdateFlags>(s_cache, ModuleName, "InternalCStdIdentityUpdateFlags");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeInternalCStdIdentityUpdateFlags(void* cStdIdentity, std::uint32_t flags) noexcept
{
    const auto fn = ResolveInternalCStdIdentityUpdateFlags();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cStdIdentity, flags);
}
/// @brief Dynamic wrapper for `InternalCallAsProxyExceptionFilter` (ord=483 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnInternalCallAsProxyExceptionFilter = std::int32_t(CBNT_WINAPI*)(void* ep);
[[nodiscard]] inline std::expected<TFnInternalCallAsProxyExceptionFilter, LoadError> ResolveInternalCallAsProxyExceptionFilter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCallAsProxyExceptionFilter>(s_cache, ModuleName, "InternalCallAsProxyExceptionFilter");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCallAsProxyExceptionFilter(void* ep) noexcept
{
    const auto fn = ResolveInternalCallAsProxyExceptionFilter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ep);
}
/// @brief Dynamic wrapper for `InternalCallFrameExceptionFilter` (ord=484 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnInternalCallFrameExceptionFilter = std::int32_t(CBNT_WINAPI*)(void* ep, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnInternalCallFrameExceptionFilter, LoadError> ResolveInternalCallFrameExceptionFilter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCallFrameExceptionFilter>(s_cache, ModuleName, "InternalCallFrameExceptionFilter");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCallFrameExceptionFilter(void* ep, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveInternalCallFrameExceptionFilter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ep, outInt);
}
/// @brief Dynamic wrapper for `InternalCallerIsAppContainer` (ord=485 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnInternalCallerIsAppContainer = std::int32_t(CBNT_WINAPI*)(std::int32_t* pfCallerIsAppContainer);
[[nodiscard]] inline std::expected<TFnInternalCallerIsAppContainer, LoadError> ResolveInternalCallerIsAppContainer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCallerIsAppContainer>(s_cache, ModuleName, "InternalCallerIsAppContainer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCallerIsAppContainer(std::int32_t* pfCallerIsAppContainer) noexcept
{
    const auto fn = ResolveInternalCallerIsAppContainer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfCallerIsAppContainer);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=486 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnInternalCanMakeOutCall = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnInternalCanMakeOutCall, LoadError> ResolveInternalCanMakeOutCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCanMakeOutCall>(s_cache, ModuleName, "InternalCanMakeOutCall");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCanMakeOutCall(std::int32_t value) noexcept
{
    const auto fn = ResolveInternalCanMakeOutCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Dynamic wrapper for `InternalCanMakeOutCall2` (ord=487 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnInternalCanMakeOutCall2 = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnInternalCanMakeOutCall2, LoadError> ResolveInternalCanMakeOutCall2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCanMakeOutCall2>(s_cache, ModuleName, "InternalCanMakeOutCall2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCanMakeOutCall2(std::int32_t value) noexcept
{
    const auto fn = ResolveInternalCanMakeOutCall2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=488 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnInternalCoIsSurrogateProcess = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnInternalCoIsSurrogateProcess, LoadError> ResolveInternalCoIsSurrogateProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCoIsSurrogateProcess>(s_cache, ModuleName, "InternalCoIsSurrogateProcess");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCoIsSurrogateProcess() noexcept
{
    const auto fn = ResolveInternalCoIsSurrogateProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `InternalCoRegisterDisconnectCallback` (ord=489 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnInternalCoRegisterDisconnectCallback = std::int32_t(CBNT_WINAPI*)(void* punk, std::uint32_t dwMarshalFlags, void* pSink, void* pvSinkCookie, void** ppvRegisterCookie);
[[nodiscard]] inline std::expected<TFnInternalCoRegisterDisconnectCallback, LoadError> ResolveInternalCoRegisterDisconnectCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCoRegisterDisconnectCallback>(s_cache, ModuleName, "InternalCoRegisterDisconnectCallback");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCoRegisterDisconnectCallback(void* punk, std::uint32_t dwMarshalFlags, void* pSink, void* pvSinkCookie, void** ppvRegisterCookie) noexcept
{
    const auto fn = ResolveInternalCoRegisterDisconnectCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(punk, dwMarshalFlags, pSink, pvSinkCookie, ppvRegisterCookie);
}
/// @brief Dynamic wrapper for `InternalCoRegisterSurrogatedObject` (ord=490 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnInternalCoRegisterSurrogatedObject = std::int32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnInternalCoRegisterSurrogatedObject, LoadError> ResolveInternalCoRegisterSurrogatedObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCoRegisterSurrogatedObject>(s_cache, ModuleName, "InternalCoRegisterSurrogatedObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCoRegisterSurrogatedObject(void* context) noexcept
{
    const auto fn = ResolveInternalCoRegisterSurrogatedObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=491 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=28B)
using TFnInternalCoStdMarshalObject = std::int32_t(CBNT_WINAPI*)(void* iStream, const void* gUID, void* iUnknown, void* context, std::uint32_t flags, void* context2, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnInternalCoStdMarshalObject, LoadError> ResolveInternalCoStdMarshalObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCoStdMarshalObject>(s_cache, ModuleName, "InternalCoStdMarshalObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCoStdMarshalObject(void* iStream, const void* gUID, void* iUnknown, void* context, std::uint32_t flags, void* context2, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveInternalCoStdMarshalObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iStream, gUID, iUnknown, context, flags, context2, flags2);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=492 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnInternalCoUnregisterDisconnectCallback = std::int32_t(CBNT_WINAPI*)(void* objectContext);
[[nodiscard]] inline std::expected<TFnInternalCoUnregisterDisconnectCallback, LoadError> ResolveInternalCoUnregisterDisconnectCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCoUnregisterDisconnectCallback>(s_cache, ModuleName, "InternalCoUnregisterDisconnectCallback");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCoUnregisterDisconnectCallback(void* objectContext) noexcept
{
    const auto fn = ResolveInternalCoUnregisterDisconnectCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=493 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=16B)
using TFnInternalCompleteObjRef = std::int32_t(CBNT_WINAPI*)(void* objectContext, const void* inputBuffer, const void* gUID, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnInternalCompleteObjRef, LoadError> ResolveInternalCompleteObjRef() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCompleteObjRef>(s_cache, ModuleName, "InternalCompleteObjRef");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCompleteObjRef(void* objectContext, const void* inputBuffer, const void* gUID, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveInternalCompleteObjRef();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, inputBuffer, gUID, outInt);
}
/// @brief Dynamic wrapper for `InternalCreateCAggId` (ord=494 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnInternalCreateCAggId = std::int32_t(CBNT_WINAPI*)(void* clsid, void** outPointer);
[[nodiscard]] inline std::expected<TFnInternalCreateCAggId, LoadError> ResolveInternalCreateCAggId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCreateCAggId>(s_cache, ModuleName, "InternalCreateCAggId");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCreateCAggId(void* clsid, void** outPointer) noexcept
{
    const auto fn = ResolveInternalCreateCAggId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, outPointer);
}
/// @brief Dynamic wrapper for `InternalCreateIdentityHandler` (ord=495 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnInternalCreateIdentityHandler = std::int32_t(CBNT_WINAPI*)(void* pUnkOuter, void* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnInternalCreateIdentityHandler, LoadError> ResolveInternalCreateIdentityHandler() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalCreateIdentityHandler>(s_cache, ModuleName, "InternalCreateIdentityHandler");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalCreateIdentityHandler(void* pUnkOuter, void* riid, void** ppv) noexcept
{
    const auto fn = ResolveInternalCreateIdentityHandler();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pUnkOuter, riid, ppv);
}
/// @brief Dynamic wrapper for `InternalDoATClassCreate` (ord=496 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnInternalDoATClassCreate = std::int32_t(CBNT_WINAPI*)(std::uintptr_t smuggledHandleOrPointer, void* clsid, void* iid, void** ppv);
[[nodiscard]] inline std::expected<TFnInternalDoATClassCreate, LoadError> ResolveInternalDoATClassCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalDoATClassCreate>(s_cache, ModuleName, "InternalDoATClassCreate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalDoATClassCreate(std::uintptr_t smuggledHandleOrPointer, void* clsid, void* iid, void** ppv) noexcept
{
    const auto fn = ResolveInternalDoATClassCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(smuggledHandleOrPointer, clsid, iid, ppv);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=497 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnInternalFillLocalOXIDInfo = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, void* context);
[[nodiscard]] inline std::expected<TFnInternalFillLocalOXIDInfo, LoadError> ResolveInternalFillLocalOXIDInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalFillLocalOXIDInfo>(s_cache, ModuleName, "InternalFillLocalOXIDInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalFillLocalOXIDInfo(const void* inputBuffer, void* context) noexcept
{
    const auto fn = ResolveInternalFillLocalOXIDInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, context);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=498 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnInternalFreeObjRef = void(CBNT_WINAPI*)(void* targetObject);
[[nodiscard]] inline std::expected<TFnInternalFreeObjRef, LoadError> ResolveInternalFreeObjRef() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalFreeObjRef>(s_cache, ModuleName, "InternalFreeObjRef");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeInternalFreeObjRef(void* targetObject) noexcept
{
    const auto fn = ResolveInternalFreeObjRef();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(targetObject);
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=499 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=20B)
using TFnInternalGetWindowPropInterface = std::int32_t(CBNT_WINAPI*)(void* hWND, std::size_t count, std::int32_t value, void* context, void* context2);
[[nodiscard]] inline std::expected<TFnInternalGetWindowPropInterface, LoadError> ResolveInternalGetWindowPropInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalGetWindowPropInterface>(s_cache, ModuleName, "InternalGetWindowPropInterface");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalGetWindowPropInterface(void* hWND, std::size_t count, std::int32_t value, void* context, void* context2) noexcept
{
    const auto fn = ResolveInternalGetWindowPropInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWND, count, value, context, context2);
}
/// @brief Dynamic wrapper for `InternalGetWindowPropInterface2` (ord=500 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnInternalGetWindowPropInterface2 = std::int32_t(CBNT_WINAPI*)(void* hWnd, std::uintptr_t dwCookie, std::int32_t value, const void* iid, void** ppv, std::int32_t* isLocalOxid);
[[nodiscard]] inline std::expected<TFnInternalGetWindowPropInterface2, LoadError> ResolveInternalGetWindowPropInterface2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalGetWindowPropInterface2>(s_cache, ModuleName, "InternalGetWindowPropInterface2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalGetWindowPropInterface2(void* hWnd, std::uintptr_t dwCookie, std::int32_t value, const void* iid, void** ppv, std::int32_t* isLocalOxid) noexcept
{
    const auto fn = ResolveInternalGetWindowPropInterface2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, dwCookie, value, iid, ppv, isLocalOxid);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=501 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnInternalIrotEnumRunning = std::int32_t(CBNT_WINAPI*)(void** mkInterfaceList);
[[nodiscard]] inline std::expected<TFnInternalIrotEnumRunning, LoadError> ResolveInternalIrotEnumRunning() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalIrotEnumRunning>(s_cache, ModuleName, "InternalIrotEnumRunning");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalIrotEnumRunning(void** mkInterfaceList) noexcept
{
    const auto fn = ResolveInternalIrotEnumRunning();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mkInterfaceList);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=502 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnInternalIrotEnumRunning2 = std::int32_t(CBNT_WINAPI*)(void** mkInterfaceList, std::int32_t value);
[[nodiscard]] inline std::expected<TFnInternalIrotEnumRunning2, LoadError> ResolveInternalIrotEnumRunning2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalIrotEnumRunning2>(s_cache, ModuleName, "InternalIrotEnumRunning2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalIrotEnumRunning2(void** mkInterfaceList, std::int32_t value) noexcept
{
    const auto fn = ResolveInternalIrotEnumRunning2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mkInterfaceList, value);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=503 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=20B)
using TFnInternalIrotGetObject = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, void* mnkEqBuf, void* sCMREGKEY, void** outPointer, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnInternalIrotGetObject, LoadError> ResolveInternalIrotGetObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalIrotGetObject>(s_cache, ModuleName, "InternalIrotGetObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalIrotGetObject(std::uint32_t flags, void* mnkEqBuf, void* sCMREGKEY, void** outPointer, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveInternalIrotGetObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, mnkEqBuf, sCMREGKEY, outPointer, outInt);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=504 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=24B)
using TFnInternalIrotGetObject2 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, void* mnkEqBuf, void* sCMREGKEY, void** outPointer, std::int32_t* outInt, std::int32_t value);
[[nodiscard]] inline std::expected<TFnInternalIrotGetObject2, LoadError> ResolveInternalIrotGetObject2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalIrotGetObject2>(s_cache, ModuleName, "InternalIrotGetObject2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalIrotGetObject2(std::uint32_t flags, void* mnkEqBuf, void* sCMREGKEY, void** outPointer, std::int32_t* outInt, std::int32_t value) noexcept
{
    const auto fn = ResolveInternalIrotGetObject2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, mnkEqBuf, sCMREGKEY, outPointer, outInt, value);
}
/// @brief Dynamic wrapper for `InternalIrotGetObject3` (ord=505 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnInternalIrotGetObject3 = std::int32_t(CBNT_WINAPI*)(void* dwProcessID, void* pmkeqbuf, void* psrkRegister, void** pifdObject, std::int32_t* pfRegisteredByAppContainer, std::uint32_t* pRegisteringPid, std::int32_t bTrustedOnly);
[[nodiscard]] inline std::expected<TFnInternalIrotGetObject3, LoadError> ResolveInternalIrotGetObject3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalIrotGetObject3>(s_cache, ModuleName, "InternalIrotGetObject3");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalIrotGetObject3(void* dwProcessID, void* pmkeqbuf, void* psrkRegister, void** pifdObject, std::int32_t* pfRegisteredByAppContainer, std::uint32_t* pRegisteringPid, std::int32_t bTrustedOnly) noexcept
{
    const auto fn = ResolveInternalIrotGetObject3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwProcessID, pmkeqbuf, psrkRegister, pifdObject, pfRegisteredByAppContainer, pRegisteringPid, bTrustedOnly);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=506 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnInternalIrotGetTimeOfLastChange = std::int32_t(CBNT_WINAPI*)(void* mnkEqBuf, void* fILETIME);
[[nodiscard]] inline std::expected<TFnInternalIrotGetTimeOfLastChange, LoadError> ResolveInternalIrotGetTimeOfLastChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalIrotGetTimeOfLastChange>(s_cache, ModuleName, "InternalIrotGetTimeOfLastChange");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalIrotGetTimeOfLastChange(void* mnkEqBuf, void* fILETIME) noexcept
{
    const auto fn = ResolveInternalIrotGetTimeOfLastChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mnkEqBuf, fILETIME);
}
/// @brief Dynamic wrapper for `InternalIrotGetTimeOfLastChange2` (ord=507 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnInternalIrotGetTimeOfLastChange2 = std::int32_t(CBNT_WINAPI*)(void* pmkeqbuf, void* pfiletime, std::uint32_t bTrustedOnly);
[[nodiscard]] inline std::expected<TFnInternalIrotGetTimeOfLastChange2, LoadError> ResolveInternalIrotGetTimeOfLastChange2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalIrotGetTimeOfLastChange2>(s_cache, ModuleName, "InternalIrotGetTimeOfLastChange2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalIrotGetTimeOfLastChange2(void* pmkeqbuf, void* pfiletime, std::uint32_t bTrustedOnly) noexcept
{
    const auto fn = ResolveInternalIrotGetTimeOfLastChange2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pmkeqbuf, pfiletime, bTrustedOnly);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=508 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnInternalIrotIsRunning = std::int32_t(CBNT_WINAPI*)(void* mnkEqBuf);
[[nodiscard]] inline std::expected<TFnInternalIrotIsRunning, LoadError> ResolveInternalIrotIsRunning() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalIrotIsRunning>(s_cache, ModuleName, "InternalIrotIsRunning");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalIrotIsRunning(void* mnkEqBuf) noexcept
{
    const auto fn = ResolveInternalIrotIsRunning();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mnkEqBuf);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=509 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnInternalIrotIsRunning2 = std::int32_t(CBNT_WINAPI*)(const void* mnkEqBuf, std::int32_t value);
[[nodiscard]] inline std::expected<TFnInternalIrotIsRunning2, LoadError> ResolveInternalIrotIsRunning2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalIrotIsRunning2>(s_cache, ModuleName, "InternalIrotIsRunning2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalIrotIsRunning2(const void* mnkEqBuf, std::int32_t value) noexcept
{
    const auto fn = ResolveInternalIrotIsRunning2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mnkEqBuf, value);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=510 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnInternalIrotNoteChangeTime = std::int32_t(CBNT_WINAPI*)(const void* sCMREGKEY, const void* fILETIME);
[[nodiscard]] inline std::expected<TFnInternalIrotNoteChangeTime, LoadError> ResolveInternalIrotNoteChangeTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalIrotNoteChangeTime>(s_cache, ModuleName, "InternalIrotNoteChangeTime");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalIrotNoteChangeTime(const void* sCMREGKEY, const void* fILETIME) noexcept
{
    const auto fn = ResolveInternalIrotNoteChangeTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sCMREGKEY, fILETIME);
}
/// @brief Dynamic wrapper for `InternalIrotRegister` (ord=511 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnInternalIrotRegister = std::int32_t(CBNT_WINAPI*)(void* pmkeqbuf, void* pifdObject, void* pifdObjectName, void* pfiletime, std::uint32_t dwProcessID, std::uint32_t dwFlags, void* psrkRegister);
[[nodiscard]] inline std::expected<TFnInternalIrotRegister, LoadError> ResolveInternalIrotRegister() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalIrotRegister>(s_cache, ModuleName, "InternalIrotRegister");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalIrotRegister(void* pmkeqbuf, void* pifdObject, void* pifdObjectName, void* pfiletime, std::uint32_t dwProcessID, std::uint32_t dwFlags, void* psrkRegister) noexcept
{
    const auto fn = ResolveInternalIrotRegister();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pmkeqbuf, pifdObject, pifdObjectName, pfiletime, dwProcessID, dwFlags, psrkRegister);
}
/// @brief Dynamic wrapper for `InternalIrotRevoke` (ord=512 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnInternalIrotRevoke = std::int32_t(CBNT_WINAPI*)(void* psrkRegister, void** ppifdObject, void** ppifdName, std::int32_t* pfRegisteredByAppContainer);
[[nodiscard]] inline std::expected<TFnInternalIrotRevoke, LoadError> ResolveInternalIrotRevoke() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalIrotRevoke>(s_cache, ModuleName, "InternalIrotRevoke");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalIrotRevoke(void* psrkRegister, void** ppifdObject, void** ppifdName, std::int32_t* pfRegisteredByAppContainer) noexcept
{
    const auto fn = ResolveInternalIrotRevoke();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psrkRegister, ppifdObject, ppifdName, pfRegisteredByAppContainer);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=513 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnInternalIsApartmentInitialized = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnInternalIsApartmentInitialized, LoadError> ResolveInternalIsApartmentInitialized() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalIsApartmentInitialized>(s_cache, ModuleName, "InternalIsApartmentInitialized");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalIsApartmentInitialized() noexcept
{
    const auto fn = ResolveInternalIsApartmentInitialized();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=514 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnInternalIsProcessInitialized = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnInternalIsProcessInitialized, LoadError> ResolveInternalIsProcessInitialized() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalIsProcessInitialized>(s_cache, ModuleName, "InternalIsProcessInitialized");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalIsProcessInitialized() noexcept
{
    const auto fn = ResolveInternalIsProcessInitialized();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=515 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=24B)
using TFnInternalMarshalObjRef = std::int32_t(CBNT_WINAPI*)(void* objectContext, const void* gUID, void* context, std::uint32_t flags, std::uint32_t flags2, void* context2);
[[nodiscard]] inline std::expected<TFnInternalMarshalObjRef, LoadError> ResolveInternalMarshalObjRef() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalMarshalObjRef>(s_cache, ModuleName, "InternalMarshalObjRef");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalMarshalObjRef(void* objectContext, const void* gUID, void* context, std::uint32_t flags, std::uint32_t flags2, void* context2) noexcept
{
    const auto fn = ResolveInternalMarshalObjRef();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, gUID, context, flags, flags2, context2);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=516 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnInternalNotifyDDStartOrStop = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnInternalNotifyDDStartOrStop, LoadError> ResolveInternalNotifyDDStartOrStop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalNotifyDDStartOrStop>(s_cache, ModuleName, "InternalNotifyDDStartOrStop");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalNotifyDDStartOrStop(std::int32_t value) noexcept
{
    const auto fn = ResolveInternalNotifyDDStartOrStop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Dynamic wrapper for `InternalOle1ClassFromCLSID2` (ord=517 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnInternalOle1ClassFromCLSID2 = std::int32_t(CBNT_WINAPI*)(void* clsid, wchar_t* szOut, std::int32_t cb);
[[nodiscard]] inline std::expected<TFnInternalOle1ClassFromCLSID2, LoadError> ResolveInternalOle1ClassFromCLSID2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalOle1ClassFromCLSID2>(s_cache, ModuleName, "InternalOle1ClassFromCLSID2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalOle1ClassFromCLSID2(void* clsid, wchar_t* szOut, std::int32_t cb) noexcept
{
    const auto fn = ResolveInternalOle1ClassFromCLSID2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, szOut, cb);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=518 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnInternalOleModalLoopBlockFn = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnInternalOleModalLoopBlockFn, LoadError> ResolveInternalOleModalLoopBlockFn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalOleModalLoopBlockFn>(s_cache, ModuleName, "InternalOleModalLoopBlockFn");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalOleModalLoopBlockFn() noexcept
{
    const auto fn = ResolveInternalOleModalLoopBlockFn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `InternalRegOpenClassKey` (ord=519 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnInternalRegOpenClassKey = std::int32_t(CBNT_WINAPI*)(void* rguid, std::uint32_t samDesired, void** phkResult);
[[nodiscard]] inline std::expected<TFnInternalRegOpenClassKey, LoadError> ResolveInternalRegOpenClassKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalRegOpenClassKey>(s_cache, ModuleName, "InternalRegOpenClassKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalRegOpenClassKey(void* rguid, std::uint32_t samDesired, void** phkResult) noexcept
{
    const auto fn = ResolveInternalRegOpenClassKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rguid, samDesired, phkResult);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=520 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=20B)
using TFnInternalRegisterWindowPropInterface = std::int32_t(CBNT_WINAPI*)(void* hWND, const void* inputBuffer, const void* inputBuffer2, std::int32_t value, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnInternalRegisterWindowPropInterface, LoadError> ResolveInternalRegisterWindowPropInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalRegisterWindowPropInterface>(s_cache, ModuleName, "InternalRegisterWindowPropInterface");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalRegisterWindowPropInterface(void* hWND, const void* inputBuffer, const void* inputBuffer2, std::int32_t value, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveInternalRegisterWindowPropInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWND, inputBuffer, inputBuffer2, value, outQword);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=521 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=20B)
using TFnInternalRegisterWindowPropInterface2 = std::int32_t(CBNT_WINAPI*)(void* hWND, const void* gUID, void* iUnknown, std::int32_t value, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnInternalRegisterWindowPropInterface2, LoadError> ResolveInternalRegisterWindowPropInterface2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalRegisterWindowPropInterface2>(s_cache, ModuleName, "InternalRegisterWindowPropInterface2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalRegisterWindowPropInterface2(void* hWND, const void* gUID, void* iUnknown, std::int32_t value, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveInternalRegisterWindowPropInterface2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWND, gUID, iUnknown, value, outQword);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=522 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnInternalReleaseMarshalObjRef = std::int32_t(CBNT_WINAPI*)(void* targetObject);
[[nodiscard]] inline std::expected<TFnInternalReleaseMarshalObjRef, LoadError> ResolveInternalReleaseMarshalObjRef() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalReleaseMarshalObjRef>(s_cache, ModuleName, "InternalReleaseMarshalObjRef");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalReleaseMarshalObjRef(void* targetObject) noexcept
{
    const auto fn = ResolveInternalReleaseMarshalObjRef();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetObject);
}
/// @brief Dynamic wrapper for `InternalRevokeWindowPropInterface` (ord=523 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnInternalRevokeWindowPropInterface = std::int32_t(CBNT_WINAPI*)(void* hWnd, std::uintptr_t dwCookie, void* iid, std::uint32_t* outValue, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnInternalRevokeWindowPropInterface, LoadError> ResolveInternalRevokeWindowPropInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalRevokeWindowPropInterface>(s_cache, ModuleName, "InternalRevokeWindowPropInterface");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalRevokeWindowPropInterface(void* hWnd, std::uintptr_t dwCookie, void* iid, std::uint32_t* outValue, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveInternalRevokeWindowPropInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, dwCookie, iid, outValue, outValue2);
}
/// @brief Dynamic wrapper for `InternalSTAInvoke` (ord=524 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnInternalSTAInvoke = std::int32_t(CBNT_WINAPI*)(void* pMsg, std::uint32_t callCatIn, void* pStub, void* pChnl, void* pv, void* pIPIDEntry, std::uint32_t* pdwFault);
[[nodiscard]] inline std::expected<TFnInternalSTAInvoke, LoadError> ResolveInternalSTAInvoke() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalSTAInvoke>(s_cache, ModuleName, "InternalSTAInvoke");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalSTAInvoke(void* pMsg, std::uint32_t callCatIn, void* pStub, void* pChnl, void* pv, void* pIPIDEntry, std::uint32_t* pdwFault) noexcept
{
    const auto fn = ResolveInternalSTAInvoke();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pMsg, callCatIn, pStub, pChnl, pv, pIPIDEntry, pdwFault);
}
/// @brief Dynamic wrapper for `InternalServerExceptionFilter` (ord=525 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnInternalServerExceptionFilter = std::int32_t(CBNT_WINAPI*)(void* ep);
[[nodiscard]] inline std::expected<TFnInternalServerExceptionFilter, LoadError> ResolveInternalServerExceptionFilter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalServerExceptionFilter>(s_cache, ModuleName, "InternalServerExceptionFilter");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalServerExceptionFilter(void* ep) noexcept
{
    const auto fn = ResolveInternalServerExceptionFilter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ep);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=526 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnInternalSetAptCallCtrlOnTlsIfRequired = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnInternalSetAptCallCtrlOnTlsIfRequired, LoadError> ResolveInternalSetAptCallCtrlOnTlsIfRequired() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalSetAptCallCtrlOnTlsIfRequired>(s_cache, ModuleName, "InternalSetAptCallCtrlOnTlsIfRequired");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalSetAptCallCtrlOnTlsIfRequired() noexcept
{
    const auto fn = ResolveInternalSetAptCallCtrlOnTlsIfRequired();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=527 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnInternalSetOleThunkWowPtr = void(CBNT_WINAPI*)(void* oleThunkWOW);
[[nodiscard]] inline std::expected<TFnInternalSetOleThunkWowPtr, LoadError> ResolveInternalSetOleThunkWowPtr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalSetOleThunkWowPtr>(s_cache, ModuleName, "InternalSetOleThunkWowPtr");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeInternalSetOleThunkWowPtr(void* oleThunkWOW) noexcept
{
    const auto fn = ResolveInternalSetOleThunkWowPtr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(oleThunkWOW);
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=528 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=24B)
using TFnInternalStubInvoke = std::int32_t(CBNT_WINAPI*)(void* objectContext, void* cStdIdentity, void* iRpcStubBuffer, void* iRpcChannelBuffer, void* context, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnInternalStubInvoke, LoadError> ResolveInternalStubInvoke() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalStubInvoke>(s_cache, ModuleName, "InternalStubInvoke");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalStubInvoke(void* objectContext, void* cStdIdentity, void* iRpcStubBuffer, void* iRpcChannelBuffer, void* context, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveInternalStubInvoke();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, cStdIdentity, iRpcStubBuffer, iRpcChannelBuffer, context, outValue);
}
/// @brief Dynamic wrapper for `InternalTlsAllocData` (ord=529 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnInternalTlsAllocData = std::int32_t(CBNT_WINAPI*)(void** outPointer);
[[nodiscard]] inline std::expected<TFnInternalTlsAllocData, LoadError> ResolveInternalTlsAllocData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalTlsAllocData>(s_cache, ModuleName, "InternalTlsAllocData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalTlsAllocData(void** outPointer) noexcept
{
    const auto fn = ResolveInternalTlsAllocData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=530 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B)
using TFnInternalUnmarshalObjRef = std::int32_t(CBNT_WINAPI*)(void* objectContext, void** outPointer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnInternalUnmarshalObjRef, LoadError> ResolveInternalUnmarshalObjRef() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnInternalUnmarshalObjRef>(s_cache, ModuleName, "InternalUnmarshalObjRef");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeInternalUnmarshalObjRef(void* objectContext, void** outPointer, std::int32_t value) noexcept
{
    const auto fn = ResolveInternalUnmarshalObjRef();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, outPointer, value);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=531 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnIsErrorPropagationEnabled = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnIsErrorPropagationEnabled, LoadError> ResolveIsErrorPropagationEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsErrorPropagationEnabled>(s_cache, ModuleName, "IsErrorPropagationEnabled");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsErrorPropagationEnabled() noexcept
{
    const auto fn = ResolveIsErrorPropagationEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `NdrCStdStubBuffer2_Release` (ord=532 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnNdrCStdStubBuffer2_Release = std::uint32_t(CBNT_WINAPI*)(void* targetObject, void* pPSF);
[[nodiscard]] inline std::expected<TFnNdrCStdStubBuffer2_Release, LoadError> ResolveNdrCStdStubBuffer2_Release() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrCStdStubBuffer2_Release>(s_cache, ModuleName, "NdrCStdStubBuffer2_Release");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrCStdStubBuffer2_Release(void* targetObject, void* pPSF) noexcept
{
    const auto fn = ResolveNdrCStdStubBuffer2_Release();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetObject, pPSF);
}
/// @brief Dynamic wrapper for `NdrCStdStubBuffer_Release` (ord=533 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnNdrCStdStubBuffer_Release = std::uint32_t(CBNT_WINAPI*)(void* targetObject, void* pPSF);
[[nodiscard]] inline std::expected<TFnNdrCStdStubBuffer_Release, LoadError> ResolveNdrCStdStubBuffer_Release() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrCStdStubBuffer_Release>(s_cache, ModuleName, "NdrCStdStubBuffer_Release");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrCStdStubBuffer_Release(void* targetObject, void* pPSF) noexcept
{
    const auto fn = ResolveNdrCStdStubBuffer_Release();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetObject, pPSF);
}
/// @brief Dynamic wrapper for `NdrExtStubInitialize` (ord=534 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnNdrExtStubInitialize = std::uintptr_t(CBNT_WINAPI*)(void* pRpcMsg, void* pStubMsg, const void* pStubDescriptor, void* pChannel);
[[nodiscard]] inline std::expected<TFnNdrExtStubInitialize, LoadError> ResolveNdrExtStubInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrExtStubInitialize>(s_cache, ModuleName, "NdrExtStubInitialize");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeNdrExtStubInitialize(void* pRpcMsg, void* pStubMsg, const void* pStubDescriptor, void* pChannel) noexcept
{
    const auto fn = ResolveNdrExtStubInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRpcMsg, pStubMsg, pStubDescriptor, pChannel);
}
/// @brief Dynamic wrapper for `NdrOleDllGetClassObject` (ord=535 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnNdrOleDllGetClassObject = std::int32_t(CBNT_WINAPI*)(const void* buf2, const void* inputBuffer, void** outPointer, void** pProxyFileList, std::uint64_t* outQword, void* pPSFactoryBuffer);
[[nodiscard]] inline std::expected<TFnNdrOleDllGetClassObject, LoadError> ResolveNdrOleDllGetClassObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrOleDllGetClassObject>(s_cache, ModuleName, "NdrOleDllGetClassObject");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNdrOleDllGetClassObject(const void* buf2, const void* inputBuffer, void** outPointer, void** pProxyFileList, std::uint64_t* outQword, void* pPSFactoryBuffer) noexcept
{
    const auto fn = ResolveNdrOleDllGetClassObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buf2, inputBuffer, outPointer, pProxyFileList, outQword, pPSFactoryBuffer);
}
/// @brief Dynamic wrapper for `NdrOleInitializeExtension` (ord=536 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnNdrOleInitializeExtension = std::uint32_t(CBNT_WINAPI*)(void** outPointer, void** outPointer2);
[[nodiscard]] inline std::expected<TFnNdrOleInitializeExtension, LoadError> ResolveNdrOleInitializeExtension() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrOleInitializeExtension>(s_cache, ModuleName, "NdrOleInitializeExtension");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNdrOleInitializeExtension(void** outPointer, void** outPointer2) noexcept
{
    const auto fn = ResolveNdrOleInitializeExtension();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer, outPointer2);
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction10(void)` (`@0`). (ord=39 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction10 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction10, LoadError> ResolveNdrProxyForwardingFunction10() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction10>(s_cache, ModuleName, "NdrProxyForwardingFunction10");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction10() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction10();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction11(void)` (`@0`). (ord=40 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction11 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction11, LoadError> ResolveNdrProxyForwardingFunction11() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction11>(s_cache, ModuleName, "NdrProxyForwardingFunction11");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction11() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction11();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction12(void)` (`@0`). (ord=41 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction12 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction12, LoadError> ResolveNdrProxyForwardingFunction12() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction12>(s_cache, ModuleName, "NdrProxyForwardingFunction12");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction12() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction12();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction13(void)` (`@0`). (ord=42 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction13 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction13, LoadError> ResolveNdrProxyForwardingFunction13() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction13>(s_cache, ModuleName, "NdrProxyForwardingFunction13");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction13() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction13();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction14(void)` (`@0`). (ord=43 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction14 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction14, LoadError> ResolveNdrProxyForwardingFunction14() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction14>(s_cache, ModuleName, "NdrProxyForwardingFunction14");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction14() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction14();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction15(void)` (`@0`). (ord=44 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction15 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction15, LoadError> ResolveNdrProxyForwardingFunction15() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction15>(s_cache, ModuleName, "NdrProxyForwardingFunction15");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction15() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction15();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction16(void)` (`@0`). (ord=45 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction16 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction16, LoadError> ResolveNdrProxyForwardingFunction16() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction16>(s_cache, ModuleName, "NdrProxyForwardingFunction16");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction16() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction16();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction17(void)` (`@0`). (ord=46 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction17 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction17, LoadError> ResolveNdrProxyForwardingFunction17() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction17>(s_cache, ModuleName, "NdrProxyForwardingFunction17");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction17() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction17();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction18(void)` (`@0`). (ord=47 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction18 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction18, LoadError> ResolveNdrProxyForwardingFunction18() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction18>(s_cache, ModuleName, "NdrProxyForwardingFunction18");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction18() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction18();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction19(void)` (`@0`). (ord=48 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction19 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction19, LoadError> ResolveNdrProxyForwardingFunction19() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction19>(s_cache, ModuleName, "NdrProxyForwardingFunction19");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction19() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction19();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction20(void)` (`@0`). (ord=49 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction20 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction20, LoadError> ResolveNdrProxyForwardingFunction20() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction20>(s_cache, ModuleName, "NdrProxyForwardingFunction20");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction20() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction20();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction21(void)` (`@0`). (ord=50 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction21 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction21, LoadError> ResolveNdrProxyForwardingFunction21() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction21>(s_cache, ModuleName, "NdrProxyForwardingFunction21");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction21() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction21();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction22(void)` (`@0`). (ord=51 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction22 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction22, LoadError> ResolveNdrProxyForwardingFunction22() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction22>(s_cache, ModuleName, "NdrProxyForwardingFunction22");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction22() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction22();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction23(void)` (`@0`). (ord=52 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction23 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction23, LoadError> ResolveNdrProxyForwardingFunction23() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction23>(s_cache, ModuleName, "NdrProxyForwardingFunction23");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction23() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction23();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction24(void)` (`@0`). (ord=53 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction24 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction24, LoadError> ResolveNdrProxyForwardingFunction24() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction24>(s_cache, ModuleName, "NdrProxyForwardingFunction24");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction24() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction24();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction25(void)` (`@0`). (ord=54 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction25 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction25, LoadError> ResolveNdrProxyForwardingFunction25() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction25>(s_cache, ModuleName, "NdrProxyForwardingFunction25");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction25() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction25();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction26(void)` (`@0`). (ord=55 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction26 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction26, LoadError> ResolveNdrProxyForwardingFunction26() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction26>(s_cache, ModuleName, "NdrProxyForwardingFunction26");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction26() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction26();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction27(void)` (`@0`). (ord=56 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction27 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction27, LoadError> ResolveNdrProxyForwardingFunction27() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction27>(s_cache, ModuleName, "NdrProxyForwardingFunction27");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction27() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction27();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction28(void)` (`@0`). (ord=57 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction28 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction28, LoadError> ResolveNdrProxyForwardingFunction28() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction28>(s_cache, ModuleName, "NdrProxyForwardingFunction28");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction28() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction28();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction29(void)` (`@0`). (ord=58 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction29 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction29, LoadError> ResolveNdrProxyForwardingFunction29() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction29>(s_cache, ModuleName, "NdrProxyForwardingFunction29");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction29() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction29();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction3(void)` (`@0`). (ord=32 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction3 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction3, LoadError> ResolveNdrProxyForwardingFunction3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction3>(s_cache, ModuleName, "NdrProxyForwardingFunction3");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction3() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction30(void)` (`@0`). (ord=59 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction30 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction30, LoadError> ResolveNdrProxyForwardingFunction30() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction30>(s_cache, ModuleName, "NdrProxyForwardingFunction30");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction30() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction30();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction31(void)` (`@0`). (ord=60 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction31 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction31, LoadError> ResolveNdrProxyForwardingFunction31() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction31>(s_cache, ModuleName, "NdrProxyForwardingFunction31");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction31() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction31();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction32(void)` (`@0`). (ord=61 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction32 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction32, LoadError> ResolveNdrProxyForwardingFunction32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction32>(s_cache, ModuleName, "NdrProxyForwardingFunction32");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction32() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction4(void)` (`@0`). (ord=33 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction4 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction4, LoadError> ResolveNdrProxyForwardingFunction4() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction4>(s_cache, ModuleName, "NdrProxyForwardingFunction4");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction4() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction4();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction5(void)` (`@0`). (ord=34 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction5 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction5, LoadError> ResolveNdrProxyForwardingFunction5() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction5>(s_cache, ModuleName, "NdrProxyForwardingFunction5");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction5() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction5();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction6(void)` (`@0`). (ord=35 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction6 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction6, LoadError> ResolveNdrProxyForwardingFunction6() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction6>(s_cache, ModuleName, "NdrProxyForwardingFunction6");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction6() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction6();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction7(void)` (`@0`). (ord=36 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction7 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction7, LoadError> ResolveNdrProxyForwardingFunction7() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction7>(s_cache, ModuleName, "NdrProxyForwardingFunction7");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction7() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction7();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction8(void)` (`@0`). (ord=37 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction8 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction8, LoadError> ResolveNdrProxyForwardingFunction8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction8>(s_cache, ModuleName, "NdrProxyForwardingFunction8");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction8() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Win11 SDK um/RpcProxy.h `void __stdcall NdrProxyForwardingFunction9(void)` (`@0`). (ord=38 | minBuild=26100 | abi=manual_oracle_verified)
using TFnNdrProxyForwardingFunction9 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnNdrProxyForwardingFunction9, LoadError> ResolveNdrProxyForwardingFunction9() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrProxyForwardingFunction9>(s_cache, ModuleName, "NdrProxyForwardingFunction9");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNdrProxyForwardingFunction9() noexcept
{
    const auto fn = ResolveNdrProxyForwardingFunction9();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `NdrpFindInterface` (ord=537 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnNdrpFindInterface = std::uintptr_t(CBNT_WINAPI*)(std::uint64_t* outQword, void* riid, void** outPointer, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnNdrpFindInterface, LoadError> ResolveNdrpFindInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNdrpFindInterface>(s_cache, ModuleName, "NdrpFindInterface");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeNdrpFindInterface(std::uint64_t* outQword, void* riid, void** outPointer, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveNdrpFindInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outQword, riid, outPointer, outInt);
}
/// @brief Dynamic wrapper for `ObjectStublessClient10` (ord=9 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient10 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient10, LoadError> ResolveObjectStublessClient10() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient10>(s_cache, ModuleName, "ObjectStublessClient10");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient10() noexcept
{
    const auto fn = ResolveObjectStublessClient10();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient11` (ord=10 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient11 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient11, LoadError> ResolveObjectStublessClient11() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient11>(s_cache, ModuleName, "ObjectStublessClient11");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient11() noexcept
{
    const auto fn = ResolveObjectStublessClient11();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient12` (ord=11 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient12 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient12, LoadError> ResolveObjectStublessClient12() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient12>(s_cache, ModuleName, "ObjectStublessClient12");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient12() noexcept
{
    const auto fn = ResolveObjectStublessClient12();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient13` (ord=12 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient13 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient13, LoadError> ResolveObjectStublessClient13() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient13>(s_cache, ModuleName, "ObjectStublessClient13");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient13() noexcept
{
    const auto fn = ResolveObjectStublessClient13();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient14` (ord=13 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient14 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient14, LoadError> ResolveObjectStublessClient14() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient14>(s_cache, ModuleName, "ObjectStublessClient14");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient14() noexcept
{
    const auto fn = ResolveObjectStublessClient14();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient15` (ord=14 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient15 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient15, LoadError> ResolveObjectStublessClient15() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient15>(s_cache, ModuleName, "ObjectStublessClient15");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient15() noexcept
{
    const auto fn = ResolveObjectStublessClient15();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient16` (ord=15 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient16 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient16, LoadError> ResolveObjectStublessClient16() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient16>(s_cache, ModuleName, "ObjectStublessClient16");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient16() noexcept
{
    const auto fn = ResolveObjectStublessClient16();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient17` (ord=16 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient17 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient17, LoadError> ResolveObjectStublessClient17() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient17>(s_cache, ModuleName, "ObjectStublessClient17");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient17() noexcept
{
    const auto fn = ResolveObjectStublessClient17();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient18` (ord=17 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient18 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient18, LoadError> ResolveObjectStublessClient18() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient18>(s_cache, ModuleName, "ObjectStublessClient18");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient18() noexcept
{
    const auto fn = ResolveObjectStublessClient18();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient19` (ord=18 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient19 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient19, LoadError> ResolveObjectStublessClient19() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient19>(s_cache, ModuleName, "ObjectStublessClient19");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient19() noexcept
{
    const auto fn = ResolveObjectStublessClient19();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient20` (ord=19 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient20 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient20, LoadError> ResolveObjectStublessClient20() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient20>(s_cache, ModuleName, "ObjectStublessClient20");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient20() noexcept
{
    const auto fn = ResolveObjectStublessClient20();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient21` (ord=20 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient21 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient21, LoadError> ResolveObjectStublessClient21() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient21>(s_cache, ModuleName, "ObjectStublessClient21");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient21() noexcept
{
    const auto fn = ResolveObjectStublessClient21();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient22` (ord=21 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient22 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient22, LoadError> ResolveObjectStublessClient22() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient22>(s_cache, ModuleName, "ObjectStublessClient22");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient22() noexcept
{
    const auto fn = ResolveObjectStublessClient22();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient23` (ord=22 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient23 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient23, LoadError> ResolveObjectStublessClient23() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient23>(s_cache, ModuleName, "ObjectStublessClient23");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient23() noexcept
{
    const auto fn = ResolveObjectStublessClient23();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient24` (ord=23 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient24 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient24, LoadError> ResolveObjectStublessClient24() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient24>(s_cache, ModuleName, "ObjectStublessClient24");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient24() noexcept
{
    const auto fn = ResolveObjectStublessClient24();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient25` (ord=24 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient25 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient25, LoadError> ResolveObjectStublessClient25() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient25>(s_cache, ModuleName, "ObjectStublessClient25");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient25() noexcept
{
    const auto fn = ResolveObjectStublessClient25();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient26` (ord=25 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient26 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient26, LoadError> ResolveObjectStublessClient26() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient26>(s_cache, ModuleName, "ObjectStublessClient26");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient26() noexcept
{
    const auto fn = ResolveObjectStublessClient26();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient27` (ord=26 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient27 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient27, LoadError> ResolveObjectStublessClient27() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient27>(s_cache, ModuleName, "ObjectStublessClient27");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient27() noexcept
{
    const auto fn = ResolveObjectStublessClient27();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient28` (ord=27 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient28 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient28, LoadError> ResolveObjectStublessClient28() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient28>(s_cache, ModuleName, "ObjectStublessClient28");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient28() noexcept
{
    const auto fn = ResolveObjectStublessClient28();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient29` (ord=28 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient29 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient29, LoadError> ResolveObjectStublessClient29() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient29>(s_cache, ModuleName, "ObjectStublessClient29");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient29() noexcept
{
    const auto fn = ResolveObjectStublessClient29();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient3` (ord=2 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient3 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient3, LoadError> ResolveObjectStublessClient3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient3>(s_cache, ModuleName, "ObjectStublessClient3");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient3() noexcept
{
    const auto fn = ResolveObjectStublessClient3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient30` (ord=29 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient30 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient30, LoadError> ResolveObjectStublessClient30() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient30>(s_cache, ModuleName, "ObjectStublessClient30");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient30() noexcept
{
    const auto fn = ResolveObjectStublessClient30();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient31` (ord=30 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient31 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient31, LoadError> ResolveObjectStublessClient31() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient31>(s_cache, ModuleName, "ObjectStublessClient31");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient31() noexcept
{
    const auto fn = ResolveObjectStublessClient31();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient32` (ord=31 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient32 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient32, LoadError> ResolveObjectStublessClient32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient32>(s_cache, ModuleName, "ObjectStublessClient32");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient32() noexcept
{
    const auto fn = ResolveObjectStublessClient32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient4` (ord=3 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient4 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient4, LoadError> ResolveObjectStublessClient4() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient4>(s_cache, ModuleName, "ObjectStublessClient4");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient4() noexcept
{
    const auto fn = ResolveObjectStublessClient4();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient5` (ord=4 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient5 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient5, LoadError> ResolveObjectStublessClient5() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient5>(s_cache, ModuleName, "ObjectStublessClient5");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient5() noexcept
{
    const auto fn = ResolveObjectStublessClient5();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient6` (ord=5 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient6 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient6, LoadError> ResolveObjectStublessClient6() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient6>(s_cache, ModuleName, "ObjectStublessClient6");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient6() noexcept
{
    const auto fn = ResolveObjectStublessClient6();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient7` (ord=6 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient7 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient7, LoadError> ResolveObjectStublessClient7() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient7>(s_cache, ModuleName, "ObjectStublessClient7");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient7() noexcept
{
    const auto fn = ResolveObjectStublessClient7();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient8` (ord=7 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient8 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient8, LoadError> ResolveObjectStublessClient8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient8>(s_cache, ModuleName, "ObjectStublessClient8");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient8() noexcept
{
    const auto fn = ResolveObjectStublessClient8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ObjectStublessClient9` (ord=8 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnObjectStublessClient9 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnObjectStublessClient9, LoadError> ResolveObjectStublessClient9() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnObjectStublessClient9>(s_cache, ModuleName, "ObjectStublessClient9");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeObjectStublessClient9() noexcept
{
    const auto fn = ResolveObjectStublessClient9();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `ProgIDFromCLSID` (ord=538 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnProgIDFromCLSID = std::int32_t(CBNT_WINAPI*)(const GUID* clsid, void* progID);
[[nodiscard]] inline std::expected<TFnProgIDFromCLSID, LoadError> ResolveProgIDFromCLSID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnProgIDFromCLSID>(s_cache, ModuleName, "ProgIDFromCLSID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeProgIDFromCLSID(const GUID* clsid, void* progID) noexcept
{
    const auto fn = ResolveProgIDFromCLSID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, progID);
}
/// @brief Dynamic wrapper for `PropVariantClear` (ord=539 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPropVariantClear = std::int32_t(CBNT_WINAPI*)(void* pvar);
[[nodiscard]] inline std::expected<TFnPropVariantClear, LoadError> ResolvePropVariantClear() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPropVariantClear>(s_cache, ModuleName, "PropVariantClear");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePropVariantClear(void* pvar) noexcept
{
    const auto fn = ResolvePropVariantClear();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvar);
}
/// @brief Dynamic wrapper for `PropVariantCopy` (ord=540 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPropVariantCopy = std::int32_t(CBNT_WINAPI*)(void* pvarDest, const void* pvarSrc);
[[nodiscard]] inline std::expected<TFnPropVariantCopy, LoadError> ResolvePropVariantCopy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPropVariantCopy>(s_cache, ModuleName, "PropVariantCopy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePropVariantCopy(void* pvarDest, const void* pvarSrc) noexcept
{
    const auto fn = ResolvePropVariantCopy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvarDest, pvarSrc);
}
/// @brief Dynamic wrapper for `ReleaseFuncDescs` (ord=541 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B).
using TFnReleaseFuncDescs = std::uintptr_t(CBNT_WINAPI*)(std::uint16_t numMethods, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnReleaseFuncDescs, LoadError> ResolveReleaseFuncDescs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReleaseFuncDescs>(s_cache, ModuleName, "ReleaseFuncDescs");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeReleaseFuncDescs(std::uint16_t numMethods, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveReleaseFuncDescs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(numMethods, contextValue);
}
/// @brief Dynamic wrapper for `RoActivateInstance` (ord=542 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnRoActivateInstance = std::int32_t(CBNT_WINAPI*)(void* activatableClassId, void** activatableClassId_0);
[[nodiscard]] inline std::expected<TFnRoActivateInstance, LoadError> ResolveRoActivateInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoActivateInstance>(s_cache, ModuleName, "RoActivateInstance");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoActivateInstance(void* activatableClassId, void** activatableClassId_0) noexcept
{
    const auto fn = ResolveRoActivateInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(activatableClassId, activatableClassId_0);
}
/// @brief Dynamic wrapper for `RoCaptureErrorContext` (ord=543 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnRoCaptureErrorContext = std::int32_t(CBNT_WINAPI*)(std::uint32_t hrError);
[[nodiscard]] inline std::expected<TFnRoCaptureErrorContext, LoadError> ResolveRoCaptureErrorContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoCaptureErrorContext>(s_cache, ModuleName, "RoCaptureErrorContext");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoCaptureErrorContext(std::uint32_t hrError) noexcept
{
    const auto fn = ResolveRoCaptureErrorContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hrError);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=544 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnRoClearError = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRoClearError, LoadError> ResolveRoClearError() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoClearError>(s_cache, ModuleName, "RoClearError");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRoClearError() noexcept
{
    const auto fn = ResolveRoClearError();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `RoFailFastWithErrorContext` (ord=545 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnRoFailFastWithErrorContext = void(CBNT_WINAPI*)(std::int32_t hrError);
[[nodiscard]] inline std::expected<TFnRoFailFastWithErrorContext, LoadError> ResolveRoFailFastWithErrorContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoFailFastWithErrorContext>(s_cache, ModuleName, "RoFailFastWithErrorContext");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRoFailFastWithErrorContext(std::int32_t hrError) noexcept
{
    const auto fn = ResolveRoFailFastWithErrorContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hrError);
    return {};
}
/// @brief Dynamic wrapper for `RoFailFastWithErrorContextInternal` (ord=83 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnRoFailFastWithErrorContextInternal = void(CBNT_WINAPI*)(std::int32_t hrError, std::uint32_t cStowedExceptions, void** aStowedExceptionPointers);
[[nodiscard]] inline std::expected<TFnRoFailFastWithErrorContextInternal, LoadError> ResolveRoFailFastWithErrorContextInternal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoFailFastWithErrorContextInternal>(s_cache, ModuleName, "RoFailFastWithErrorContextInternal");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRoFailFastWithErrorContextInternal(std::int32_t hrError, std::uint32_t cStowedExceptions, void** aStowedExceptionPointers) noexcept
{
    const auto fn = ResolveRoFailFastWithErrorContextInternal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hrError, cStowedExceptions, aStowedExceptionPointers);
    return {};
}
/// @brief Dynamic wrapper for `RoFailFastWithErrorContextInternal2` (ord=82 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnRoFailFastWithErrorContextInternal2 = void(CBNT_WINAPI*)(std::int32_t hrError, std::uint32_t cStowedExceptions, void** aStowedExceptionPointers);
[[nodiscard]] inline std::expected<TFnRoFailFastWithErrorContextInternal2, LoadError> ResolveRoFailFastWithErrorContextInternal2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoFailFastWithErrorContextInternal2>(s_cache, ModuleName, "RoFailFastWithErrorContextInternal2");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRoFailFastWithErrorContextInternal2(std::int32_t hrError, std::uint32_t cStowedExceptions, void** aStowedExceptionPointers) noexcept
{
    const auto fn = ResolveRoFailFastWithErrorContextInternal2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hrError, cStowedExceptions, aStowedExceptionPointers);
    return {};
}
/// @brief Dynamic wrapper for `RoFreeParameterizedTypeExtra` (ord=546 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnRoFreeParameterizedTypeExtra = void(CBNT_WINAPI*)(void* block);
[[nodiscard]] inline std::expected<TFnRoFreeParameterizedTypeExtra, LoadError> ResolveRoFreeParameterizedTypeExtra() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoFreeParameterizedTypeExtra>(s_cache, ModuleName, "RoFreeParameterizedTypeExtra");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRoFreeParameterizedTypeExtra(void* block) noexcept
{
    const auto fn = ResolveRoFreeParameterizedTypeExtra();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(block);
    return {};
}
/// @brief Dynamic wrapper for `RoGetActivatableClassRegistration` (ord=547 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnRoGetActivatableClassRegistration = std::int32_t(CBNT_WINAPI*)(void* activatableClassId, void** activatableClassRegistration);
[[nodiscard]] inline std::expected<TFnRoGetActivatableClassRegistration, LoadError> ResolveRoGetActivatableClassRegistration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoGetActivatableClassRegistration>(s_cache, ModuleName, "RoGetActivatableClassRegistration");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoGetActivatableClassRegistration(void* activatableClassId, void** activatableClassRegistration) noexcept
{
    const auto fn = ResolveRoGetActivatableClassRegistration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(activatableClassId, activatableClassRegistration);
}
/// @brief Dynamic wrapper for `RoGetActivationFactory` (ord=548 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnRoGetActivationFactory = std::int32_t(CBNT_WINAPI*)(void* activatableClassId, void* iid, void* factory);
[[nodiscard]] inline std::expected<TFnRoGetActivationFactory, LoadError> ResolveRoGetActivationFactory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoGetActivationFactory>(s_cache, ModuleName, "RoGetActivationFactory");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoGetActivationFactory(void* activatableClassId, void* iid, void* factory) noexcept
{
    const auto fn = ResolveRoGetActivationFactory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(activatableClassId, iid, factory);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=549 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=16B)
using TFnRoGetAgileReference = std::int32_t(CBNT_WINAPI*)(std::int32_t options, const GUID* gUID, void* iUnknown, void** iAgileReference);
[[nodiscard]] inline std::expected<TFnRoGetAgileReference, LoadError> ResolveRoGetAgileReference() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoGetAgileReference>(s_cache, ModuleName, "RoGetAgileReference");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoGetAgileReference(std::int32_t options, const GUID* gUID, void* iUnknown, void** iAgileReference) noexcept
{
    const auto fn = ResolveRoGetAgileReference();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(options, gUID, iUnknown, iAgileReference);
}
/// @brief Dynamic wrapper for `RoGetApartmentIdentifier` (ord=550 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnRoGetApartmentIdentifier = std::int32_t(CBNT_WINAPI*)(std::uint64_t* apartmentIdentifier);
[[nodiscard]] inline std::expected<TFnRoGetApartmentIdentifier, LoadError> ResolveRoGetApartmentIdentifier() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoGetApartmentIdentifier>(s_cache, ModuleName, "RoGetApartmentIdentifier");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoGetApartmentIdentifier(std::uint64_t* apartmentIdentifier) noexcept
{
    const auto fn = ResolveRoGetApartmentIdentifier();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(apartmentIdentifier);
}
/// @brief Dynamic wrapper for `RoGetErrorReportingFlags` (ord=551 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnRoGetErrorReportingFlags = std::int32_t(CBNT_WINAPI*)(std::uint32_t* pflags);
[[nodiscard]] inline std::expected<TFnRoGetErrorReportingFlags, LoadError> ResolveRoGetErrorReportingFlags() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoGetErrorReportingFlags>(s_cache, ModuleName, "RoGetErrorReportingFlags");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoGetErrorReportingFlags(std::uint32_t* pflags) noexcept
{
    const auto fn = ResolveRoGetErrorReportingFlags();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pflags);
}
/// @brief Dynamic wrapper for `RoGetMatchingRestrictedErrorInfo` (ord=552 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnRoGetMatchingRestrictedErrorInfo = std::int32_t(CBNT_WINAPI*)(std::int32_t error, void** outPointer);
[[nodiscard]] inline std::expected<TFnRoGetMatchingRestrictedErrorInfo, LoadError> ResolveRoGetMatchingRestrictedErrorInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoGetMatchingRestrictedErrorInfo>(s_cache, ModuleName, "RoGetMatchingRestrictedErrorInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoGetMatchingRestrictedErrorInfo(std::int32_t error, void** outPointer) noexcept
{
    const auto fn = ResolveRoGetMatchingRestrictedErrorInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(error, outPointer);
}
/// @brief Dynamic wrapper for `RoGetParameterizedTypeInstanceIID` (ord=553 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnRoGetParameterizedTypeInstanceIID = std::int32_t(CBNT_WINAPI*)(std::uint32_t nameElementCount, const wchar_t** nameElements, const void* metaDataLocator, void* guidNamespace, void** pExtra);
[[nodiscard]] inline std::expected<TFnRoGetParameterizedTypeInstanceIID, LoadError> ResolveRoGetParameterizedTypeInstanceIID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoGetParameterizedTypeInstanceIID>(s_cache, ModuleName, "RoGetParameterizedTypeInstanceIID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoGetParameterizedTypeInstanceIID(std::uint32_t nameElementCount, const wchar_t** nameElements, const void* metaDataLocator, void* guidNamespace, void** pExtra) noexcept
{
    const auto fn = ResolveRoGetParameterizedTypeInstanceIID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nameElementCount, nameElements, metaDataLocator, guidNamespace, pExtra);
}
/// @brief Dynamic wrapper for `RoGetServerActivatableClasses` (ord=554 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnRoGetServerActivatableClasses = std::int32_t(CBNT_WINAPI*)(void* serverId, void** stringArray, std::uint32_t* count);
[[nodiscard]] inline std::expected<TFnRoGetServerActivatableClasses, LoadError> ResolveRoGetServerActivatableClasses() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoGetServerActivatableClasses>(s_cache, ModuleName, "RoGetServerActivatableClasses");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoGetServerActivatableClasses(void* serverId, void** stringArray, std::uint32_t* count) noexcept
{
    const auto fn = ResolveRoGetServerActivatableClasses();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverId, stringArray, count);
}
/// @brief Dynamic wrapper for `RoInitialize` (ord=555 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnRoInitialize = std::int32_t(CBNT_WINAPI*)(std::int32_t initType);
[[nodiscard]] inline std::expected<TFnRoInitialize, LoadError> ResolveRoInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoInitialize>(s_cache, ModuleName, "RoInitialize");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoInitialize(std::int32_t initType) noexcept
{
    const auto fn = ResolveRoInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(initType);
}
/// @brief Dynamic wrapper for `RoInspectCapturedStackBackTrace` (ord=556 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnRoInspectCapturedStackBackTrace = std::int32_t(CBNT_WINAPI*)(std::uintptr_t targetErrorInfoAddress, std::uint16_t machine, void* readMemoryCallback, void* context, std::uint32_t* frameCount, std::uint8_t* targetBackTraceAddress);
[[nodiscard]] inline std::expected<TFnRoInspectCapturedStackBackTrace, LoadError> ResolveRoInspectCapturedStackBackTrace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoInspectCapturedStackBackTrace>(s_cache, ModuleName, "RoInspectCapturedStackBackTrace");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoInspectCapturedStackBackTrace(std::uintptr_t targetErrorInfoAddress, std::uint16_t machine, void* readMemoryCallback, void* context, std::uint32_t* frameCount, std::uint8_t* targetBackTraceAddress) noexcept
{
    const auto fn = ResolveRoInspectCapturedStackBackTrace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetErrorInfoAddress, machine, readMemoryCallback, context, frameCount, targetBackTraceAddress);
}
/// @brief Dynamic wrapper for `RoInspectThreadErrorInfo` (ord=557 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnRoInspectThreadErrorInfo = std::int32_t(CBNT_WINAPI*)(std::uintptr_t targetTebAddress, std::int16_t machine, void* readMemoryCallback, std::uintptr_t context, std::uint64_t* targetErrorInfoAddress);
[[nodiscard]] inline std::expected<TFnRoInspectThreadErrorInfo, LoadError> ResolveRoInspectThreadErrorInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoInspectThreadErrorInfo>(s_cache, ModuleName, "RoInspectThreadErrorInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoInspectThreadErrorInfo(std::uintptr_t targetTebAddress, std::int16_t machine, void* readMemoryCallback, std::uintptr_t context, std::uint64_t* targetErrorInfoAddress) noexcept
{
    const auto fn = ResolveRoInspectThreadErrorInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetTebAddress, machine, readMemoryCallback, context, targetErrorInfoAddress);
}
/// @brief Dynamic wrapper for `RoOriginateError` (ord=558 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnRoOriginateError = std::uintptr_t(CBNT_WINAPI*)(std::int32_t error, void* string);
[[nodiscard]] inline std::expected<TFnRoOriginateError, LoadError> ResolveRoOriginateError() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoOriginateError>(s_cache, ModuleName, "RoOriginateError");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeRoOriginateError(std::int32_t error, void* string) noexcept
{
    const auto fn = ResolveRoOriginateError();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(error, string);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=559 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B)
using TFnRoOriginateErrorW = std::int32_t(CBNT_WINAPI*)(std::int32_t error, std::uint32_t cchMax, const wchar_t* str);
[[nodiscard]] inline std::expected<TFnRoOriginateErrorW, LoadError> ResolveRoOriginateErrorW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoOriginateErrorW>(s_cache, ModuleName, "RoOriginateErrorW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoOriginateErrorW(std::int32_t error, std::uint32_t cchMax, const wchar_t* str) noexcept
{
    const auto fn = ResolveRoOriginateErrorW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(error, cchMax, str);
}
/// @brief Dynamic wrapper for `RoOriginateLanguageException` (ord=560 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnRoOriginateLanguageException = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t error, void** string, void* error_0);
[[nodiscard]] inline std::expected<TFnRoOriginateLanguageException, LoadError> ResolveRoOriginateLanguageException() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoOriginateLanguageException>(s_cache, ModuleName, "RoOriginateLanguageException");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeRoOriginateLanguageException(std::uint32_t error, void** string, void* error_0) noexcept
{
    const auto fn = ResolveRoOriginateLanguageException();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(error, string, error_0);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=561 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnRoParameterizedTypeExtraGetTypeSignature = const char*(CBNT_WINAPI*)(void* rOPARAMIIDHANDLE);
[[nodiscard]] inline std::expected<TFnRoParameterizedTypeExtraGetTypeSignature, LoadError> ResolveRoParameterizedTypeExtraGetTypeSignature() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoParameterizedTypeExtraGetTypeSignature>(s_cache, ModuleName, "RoParameterizedTypeExtraGetTypeSignature");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeRoParameterizedTypeExtraGetTypeSignature(void* rOPARAMIIDHANDLE) noexcept
{
    const auto fn = ResolveRoParameterizedTypeExtraGetTypeSignature();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rOPARAMIIDHANDLE);
}
/// @brief Dynamic wrapper for `RoRegisterActivationFactories` (ord=562 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnRoRegisterActivationFactories = std::int32_t(CBNT_WINAPI*)(std::uintptr_t activatableClassIds, void* activationFactoryCallbacks, std::uint32_t count, void** cookie);
[[nodiscard]] inline std::expected<TFnRoRegisterActivationFactories, LoadError> ResolveRoRegisterActivationFactories() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoRegisterActivationFactories>(s_cache, ModuleName, "RoRegisterActivationFactories");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoRegisterActivationFactories(std::uintptr_t activatableClassIds, void* activationFactoryCallbacks, std::uint32_t count, void** cookie) noexcept
{
    const auto fn = ResolveRoRegisterActivationFactories();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(activatableClassIds, activationFactoryCallbacks, count, cookie);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=563 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=12B)
using TFnRoRegisterForApartmentShutdown = std::int32_t(CBNT_WINAPI*)(void* iApartmentShutdown, std::uint64_t* apartmentIdentifier, void** regCookie);
[[nodiscard]] inline std::expected<TFnRoRegisterForApartmentShutdown, LoadError> ResolveRoRegisterForApartmentShutdown() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoRegisterForApartmentShutdown>(s_cache, ModuleName, "RoRegisterForApartmentShutdown");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoRegisterForApartmentShutdown(void* iApartmentShutdown, std::uint64_t* apartmentIdentifier, void** regCookie) noexcept
{
    const auto fn = ResolveRoRegisterForApartmentShutdown();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iApartmentShutdown, apartmentIdentifier, regCookie);
}
/// @brief Dynamic wrapper for `RoReportCapabilityCheckFailure` (ord=564 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnRoReportCapabilityCheckFailure = std::int32_t(CBNT_WINAPI*)(std::uint32_t error, std::uint32_t cchMax, void* message, void* pExceptionObject);
[[nodiscard]] inline std::expected<TFnRoReportCapabilityCheckFailure, LoadError> ResolveRoReportCapabilityCheckFailure() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoReportCapabilityCheckFailure>(s_cache, ModuleName, "RoReportCapabilityCheckFailure");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoReportCapabilityCheckFailure(std::uint32_t error, std::uint32_t cchMax, void* message, void* pExceptionObject) noexcept
{
    const auto fn = ResolveRoReportCapabilityCheckFailure();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(error, cchMax, message, pExceptionObject);
}
/// @brief Dynamic wrapper for `RoReportFailedDelegate` (ord=565 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnRoReportFailedDelegate = std::int32_t(CBNT_WINAPI*)(void* handler, void* pRestrictedErrorInfo);
[[nodiscard]] inline std::expected<TFnRoReportFailedDelegate, LoadError> ResolveRoReportFailedDelegate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoReportFailedDelegate>(s_cache, ModuleName, "RoReportFailedDelegate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoReportFailedDelegate(void* handler, void* pRestrictedErrorInfo) noexcept
{
    const auto fn = ResolveRoReportFailedDelegate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handler, pRestrictedErrorInfo);
}
/// @brief Dynamic wrapper for `RoReportUnhandledError` (ord=566 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnRoReportUnhandledError = std::int32_t(CBNT_WINAPI*)(void* pRestrictedErrorInfo);
[[nodiscard]] inline std::expected<TFnRoReportUnhandledError, LoadError> ResolveRoReportUnhandledError() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoReportUnhandledError>(s_cache, ModuleName, "RoReportUnhandledError");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoReportUnhandledError(void* pRestrictedErrorInfo) noexcept
{
    const auto fn = ResolveRoReportUnhandledError();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRestrictedErrorInfo);
}
/// @brief Dynamic wrapper for `RoResolveRestrictedErrorInfoReference` (ord=567 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnRoResolveRestrictedErrorInfoReference = std::int32_t(CBNT_WINAPI*)(const wchar_t* reference, void** ppRestrictedErrorInfo);
[[nodiscard]] inline std::expected<TFnRoResolveRestrictedErrorInfoReference, LoadError> ResolveRoResolveRestrictedErrorInfoReference() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoResolveRestrictedErrorInfoReference>(s_cache, ModuleName, "RoResolveRestrictedErrorInfoReference");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoResolveRestrictedErrorInfoReference(const wchar_t* reference, void** ppRestrictedErrorInfo) noexcept
{
    const auto fn = ResolveRoResolveRestrictedErrorInfoReference();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reference, ppRestrictedErrorInfo);
}
/// @brief Dynamic wrapper for `RoRevokeActivationFactories` (ord=568 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnRoRevokeActivationFactories = std::int32_t(CBNT_WINAPI*)(void* cookie);
[[nodiscard]] inline std::expected<TFnRoRevokeActivationFactories, LoadError> ResolveRoRevokeActivationFactories() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoRevokeActivationFactories>(s_cache, ModuleName, "RoRevokeActivationFactories");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoRevokeActivationFactories(void* cookie) noexcept
{
    const auto fn = ResolveRoRevokeActivationFactories();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cookie);
}
/// @brief Dynamic wrapper for `RoSetErrorReportingFlags` (ord=569 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnRoSetErrorReportingFlags = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnRoSetErrorReportingFlags, LoadError> ResolveRoSetErrorReportingFlags() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoSetErrorReportingFlags>(s_cache, ModuleName, "RoSetErrorReportingFlags");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeRoSetErrorReportingFlags(std::uint32_t flags) noexcept
{
    const auto fn = ResolveRoSetErrorReportingFlags();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Dynamic wrapper for `RoTransformError` (ord=570 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnRoTransformError = std::uintptr_t(CBNT_WINAPI*)(std::int32_t oldError, std::uint32_t newError, void* string);
[[nodiscard]] inline std::expected<TFnRoTransformError, LoadError> ResolveRoTransformError() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoTransformError>(s_cache, ModuleName, "RoTransformError");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeRoTransformError(std::int32_t oldError, std::uint32_t newError, void* string) noexcept
{
    const auto fn = ResolveRoTransformError();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(oldError, newError, string);
}
/// @brief Dynamic wrapper for `RoTransformErrorW` (ord=571 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnRoTransformErrorW = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t oldError, std::uintptr_t newError, const void* cchMax, const wchar_t* message);
[[nodiscard]] inline std::expected<TFnRoTransformErrorW, LoadError> ResolveRoTransformErrorW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoTransformErrorW>(s_cache, ModuleName, "RoTransformErrorW");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeRoTransformErrorW(std::uintptr_t oldError, std::uintptr_t newError, const void* cchMax, const wchar_t* message) noexcept
{
    const auto fn = ResolveRoTransformErrorW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(oldError, newError, cchMax, message);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=572 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnRoUninitialize = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnRoUninitialize, LoadError> ResolveRoUninitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoUninitialize>(s_cache, ModuleName, "RoUninitialize");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeRoUninitialize() noexcept
{
    const auto fn = ResolveRoUninitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `RoUnregisterForApartmentShutdown` (ord=573 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnRoUnregisterForApartmentShutdown = std::int32_t(CBNT_WINAPI*)(void* cookie);
[[nodiscard]] inline std::expected<TFnRoUnregisterForApartmentShutdown, LoadError> ResolveRoUnregisterForApartmentShutdown() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnRoUnregisterForApartmentShutdown>(s_cache, ModuleName, "RoUnregisterForApartmentShutdown");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeRoUnregisterForApartmentShutdown(void* cookie) noexcept
{
    const auto fn = ResolveRoUnregisterForApartmentShutdown();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cookie);
}
/// @brief Dynamic wrapper for `SetCleanupFlag` (ord=574 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSetCleanupFlag = void(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSetCleanupFlag, LoadError> ResolveSetCleanupFlag() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetCleanupFlag>(s_cache, ModuleName, "SetCleanupFlag");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSetCleanupFlag(std::uint32_t flags) noexcept
{
    const auto fn = ResolveSetCleanupFlag();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags);
    return {};
}
/// @brief Dynamic wrapper for `SetErrorInfo` (ord=575 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSetErrorInfo = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwReserved, void* perrinfo);
[[nodiscard]] inline std::expected<TFnSetErrorInfo, LoadError> ResolveSetErrorInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetErrorInfo>(s_cache, ModuleName, "SetErrorInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetErrorInfo(std::uint32_t dwReserved, void* perrinfo) noexcept
{
    const auto fn = ResolveSetErrorInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwReserved, perrinfo);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=576 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=4B)
using TFnSetRestrictedErrorInfo = std::int32_t(CBNT_WINAPI*)(void* iRestrictedErrorInfo);
[[nodiscard]] inline std::expected<TFnSetRestrictedErrorInfo, LoadError> ResolveSetRestrictedErrorInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSetRestrictedErrorInfo>(s_cache, ModuleName, "SetRestrictedErrorInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSetRestrictedErrorInfo(void* iRestrictedErrorInfo) noexcept
{
    const auto fn = ResolveSetRestrictedErrorInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(iRestrictedErrorInfo);
}
/// @brief Dynamic wrapper for `StringFromCLSID` (ord=577 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStringFromCLSID = std::int32_t(CBNT_WINAPI*)(const GUID* rclsid, void* outStr);
[[nodiscard]] inline std::expected<TFnStringFromCLSID, LoadError> ResolveStringFromCLSID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStringFromCLSID>(s_cache, ModuleName, "StringFromCLSID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStringFromCLSID(const GUID* rclsid, void* outStr) noexcept
{
    const auto fn = ResolveStringFromCLSID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, outStr);
}
/// @brief Dynamic wrapper for `StringFromGUID2` (ord=578 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStringFromGUID2 = std::int32_t(CBNT_WINAPI*)(const GUID* rguid, wchar_t* str, std::int32_t cchMax);
[[nodiscard]] inline std::expected<TFnStringFromGUID2, LoadError> ResolveStringFromGUID2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStringFromGUID2>(s_cache, ModuleName, "StringFromGUID2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStringFromGUID2(const GUID* rguid, wchar_t* str, std::int32_t cchMax) noexcept
{
    const auto fn = ResolveStringFromGUID2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rguid, str, cchMax);
}
/// @brief Dynamic wrapper for `StringFromIID` (ord=579 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStringFromIID = std::int32_t(CBNT_WINAPI*)(const GUID* rclsid, wchar_t** outStr);
[[nodiscard]] inline std::expected<TFnStringFromIID, LoadError> ResolveStringFromIID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStringFromIID>(s_cache, ModuleName, "StringFromIID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStringFromIID(const GUID* rclsid, wchar_t** outStr) noexcept
{
    const auto fn = ResolveStringFromIID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rclsid, outStr);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=580 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=0B)
using TFnUpdateDCOMSettings = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnUpdateDCOMSettings, LoadError> ResolveUpdateDCOMSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUpdateDCOMSettings>(s_cache, ModuleName, "UpdateDCOMSettings");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeUpdateDCOMSettings() noexcept
{
    const auto fn = ResolveUpdateDCOMSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=84 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnUpdateProcessTracing = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::int32_t value);
[[nodiscard]] inline std::expected<TFnUpdateProcessTracing, LoadError> ResolveUpdateProcessTracing() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUpdateProcessTracing>(s_cache, ModuleName, "UpdateProcessTracing");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUpdateProcessTracing(std::uint32_t flags, std::int32_t value) noexcept
{
    const auto fn = ResolveUpdateProcessTracing();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, value);
}
/// @brief Official combase.pdb LF_FUNC_ID (aligned with ole32 forwarder, caught by Proof Layer 3). (ord=581 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnWdtpInterfacePointer_UserFree = void(CBNT_WINAPI*)(void* iUnknown);
[[nodiscard]] inline std::expected<TFnWdtpInterfacePointer_UserFree, LoadError> ResolveWdtpInterfacePointer_UserFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWdtpInterfacePointer_UserFree>(s_cache, ModuleName, "WdtpInterfacePointer_UserFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeWdtpInterfacePointer_UserFree(void* iUnknown) noexcept
{
    const auto fn = ResolveWdtpInterfacePointer_UserFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(iUnknown);
    return {};
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=582 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnWdtpInterfacePointer_UserFree64 = void(CBNT_WINAPI*)(void* iUnknown);
[[nodiscard]] inline std::expected<TFnWdtpInterfacePointer_UserFree64, LoadError> ResolveWdtpInterfacePointer_UserFree64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWdtpInterfacePointer_UserFree64>(s_cache, ModuleName, "WdtpInterfacePointer_UserFree64");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeWdtpInterfacePointer_UserFree64(void* iUnknown) noexcept
{
    const auto fn = ResolveWdtpInterfacePointer_UserFree64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(iUnknown);
    return {};
}
/// @brief Dynamic wrapper for `WdtpInterfacePointer_UserMarshal` (ord=583 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWdtpInterfacePointer_UserMarshal = std::uint8_t*(CBNT_WINAPI*)(std::uint32_t* pFlags, std::uint32_t dwDestContext, std::uint8_t* pContext, void* pUnk, void* riid);
[[nodiscard]] inline std::expected<TFnWdtpInterfacePointer_UserMarshal, LoadError> ResolveWdtpInterfacePointer_UserMarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWdtpInterfacePointer_UserMarshal>(s_cache, ModuleName, "WdtpInterfacePointer_UserMarshal");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeWdtpInterfacePointer_UserMarshal(std::uint32_t* pFlags, std::uint32_t dwDestContext, std::uint8_t* pContext, void* pUnk, void* riid) noexcept
{
    const auto fn = ResolveWdtpInterfacePointer_UserMarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pFlags, dwDestContext, pContext, pUnk, riid);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=584 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnWdtpInterfacePointer_UserMarshal64 = std::uint8_t*(CBNT_WINAPI*)(void* uSER_MARSHAL_CB, std::uint32_t wireBuffer, std::uint8_t* userObject, void* iUnknown, const void* gUID);
[[nodiscard]] inline std::expected<TFnWdtpInterfacePointer_UserMarshal64, LoadError> ResolveWdtpInterfacePointer_UserMarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWdtpInterfacePointer_UserMarshal64>(s_cache, ModuleName, "WdtpInterfacePointer_UserMarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeWdtpInterfacePointer_UserMarshal64(void* uSER_MARSHAL_CB, std::uint32_t wireBuffer, std::uint8_t* userObject, void* iUnknown, const void* gUID) noexcept
{
    const auto fn = ResolveWdtpInterfacePointer_UserMarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uSER_MARSHAL_CB, wireBuffer, userObject, iUnknown, gUID);
}
/// @brief Dynamic wrapper for `WdtpInterfacePointer_UserSize` (ord=585 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnWdtpInterfacePointer_UserSize = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t rpcFlags, std::uint8_t dwDestCtx, std::uint32_t userObject, void* pUnk, void* riid);
[[nodiscard]] inline std::expected<TFnWdtpInterfacePointer_UserSize, LoadError> ResolveWdtpInterfacePointer_UserSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWdtpInterfacePointer_UserSize>(s_cache, ModuleName, "WdtpInterfacePointer_UserSize");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeWdtpInterfacePointer_UserSize(std::uintptr_t rpcFlags, std::uint8_t dwDestCtx, std::uint32_t userObject, void* pUnk, void* riid) noexcept
{
    const auto fn = ResolveWdtpInterfacePointer_UserSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rpcFlags, dwDestCtx, userObject, pUnk, riid);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=586 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnWdtpInterfacePointer_UserSize64 = std::uint32_t(CBNT_WINAPI*)(void* uSER_MARSHAL_CB, std::uint32_t wireSize, std::uint32_t userObject, void* iUnknown, const void* gUID);
[[nodiscard]] inline std::expected<TFnWdtpInterfacePointer_UserSize64, LoadError> ResolveWdtpInterfacePointer_UserSize64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWdtpInterfacePointer_UserSize64>(s_cache, ModuleName, "WdtpInterfacePointer_UserSize64");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWdtpInterfacePointer_UserSize64(void* uSER_MARSHAL_CB, std::uint32_t wireSize, std::uint32_t userObject, void* iUnknown, const void* gUID) noexcept
{
    const auto fn = ResolveWdtpInterfacePointer_UserSize64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uSER_MARSHAL_CB, wireSize, userObject, iUnknown, gUID);
}
/// @brief Dynamic wrapper for `WdtpInterfacePointer_UserUnmarshal` (ord=587 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWdtpInterfacePointer_UserUnmarshal = const std::uint8_t*(CBNT_WINAPI*)(void* pContext, const std::uint8_t* pBuffer, void** ppIf, void* IId);
[[nodiscard]] inline std::expected<TFnWdtpInterfacePointer_UserUnmarshal, LoadError> ResolveWdtpInterfacePointer_UserUnmarshal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWdtpInterfacePointer_UserUnmarshal>(s_cache, ModuleName, "WdtpInterfacePointer_UserUnmarshal");
}
[[nodiscard]] inline std::expected<const std::uint8_t*, LoadError> InvokeWdtpInterfacePointer_UserUnmarshal(void* pContext, const std::uint8_t* pBuffer, void** ppIf, void* IId) noexcept
{
    const auto fn = ResolveWdtpInterfacePointer_UserUnmarshal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pContext, pBuffer, ppIf, IId);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=588 | minBuild=26100 | abi=pdb_ipi_verified)
using TFnWdtpInterfacePointer_UserUnmarshal64 = std::uint8_t*(CBNT_WINAPI*)(void* uSER_MARSHAL_CB, std::uint8_t* wireBuffer, void** iUnknown, const void* gUID);
[[nodiscard]] inline std::expected<TFnWdtpInterfacePointer_UserUnmarshal64, LoadError> ResolveWdtpInterfacePointer_UserUnmarshal64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWdtpInterfacePointer_UserUnmarshal64>(s_cache, ModuleName, "WdtpInterfacePointer_UserUnmarshal64");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeWdtpInterfacePointer_UserUnmarshal64(void* uSER_MARSHAL_CB, std::uint8_t* wireBuffer, void** iUnknown, const void* gUID) noexcept
{
    const auto fn = ResolveWdtpInterfacePointer_UserUnmarshal64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uSER_MARSHAL_CB, wireBuffer, iUnknown, gUID);
}
/// @brief Dynamic wrapper for `WindowsCompareStringOrdinal` (ord=589 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWindowsCompareStringOrdinal = std::int32_t(CBNT_WINAPI*)(void* string1, void* string2, std::int32_t* result);
[[nodiscard]] inline std::expected<TFnWindowsCompareStringOrdinal, LoadError> ResolveWindowsCompareStringOrdinal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsCompareStringOrdinal>(s_cache, ModuleName, "WindowsCompareStringOrdinal");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsCompareStringOrdinal(void* string1, void* string2, std::int32_t* result) noexcept
{
    const auto fn = ResolveWindowsCompareStringOrdinal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2, result);
}
/// @brief Dynamic wrapper for `WindowsConcatString` (ord=590 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWindowsConcatString = std::int32_t(CBNT_WINAPI*)(void* string1, void* string2, void* newString);
[[nodiscard]] inline std::expected<TFnWindowsConcatString, LoadError> ResolveWindowsConcatString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsConcatString>(s_cache, ModuleName, "WindowsConcatString");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsConcatString(void* string1, void* string2, void* newString) noexcept
{
    const auto fn = ResolveWindowsConcatString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2, newString);
}
/// @brief Dynamic wrapper for `WindowsCreateString` (ord=591 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWindowsCreateString = std::int32_t(CBNT_WINAPI*)(const wchar_t* sourceString, std::uint32_t length, void* string);
[[nodiscard]] inline std::expected<TFnWindowsCreateString, LoadError> ResolveWindowsCreateString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsCreateString>(s_cache, ModuleName, "WindowsCreateString");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsCreateString(const wchar_t* sourceString, std::uint32_t length, void* string) noexcept
{
    const auto fn = ResolveWindowsCreateString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceString, length, string);
}
/// @brief Dynamic wrapper for `WindowsCreateStringReference` (ord=592 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWindowsCreateStringReference = std::int32_t(CBNT_WINAPI*)(const wchar_t* sourceString, std::uint32_t length, void* hstringHeader, void* string);
[[nodiscard]] inline std::expected<TFnWindowsCreateStringReference, LoadError> ResolveWindowsCreateStringReference() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsCreateStringReference>(s_cache, ModuleName, "WindowsCreateStringReference");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsCreateStringReference(const wchar_t* sourceString, std::uint32_t length, void* hstringHeader, void* string) noexcept
{
    const auto fn = ResolveWindowsCreateStringReference();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceString, length, hstringHeader, string);
}
/// @brief Dynamic wrapper for `WindowsDeleteString` (ord=593 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWindowsDeleteString = std::int32_t(CBNT_WINAPI*)(void* string);
[[nodiscard]] inline std::expected<TFnWindowsDeleteString, LoadError> ResolveWindowsDeleteString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsDeleteString>(s_cache, ModuleName, "WindowsDeleteString");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsDeleteString(void* string) noexcept
{
    const auto fn = ResolveWindowsDeleteString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}
/// @brief Dynamic wrapper for `WindowsDeleteStringBuffer` (ord=594 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWindowsDeleteStringBuffer = std::int32_t(CBNT_WINAPI*)(void* bufferHandle);
[[nodiscard]] inline std::expected<TFnWindowsDeleteStringBuffer, LoadError> ResolveWindowsDeleteStringBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsDeleteStringBuffer>(s_cache, ModuleName, "WindowsDeleteStringBuffer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsDeleteStringBuffer(void* bufferHandle) noexcept
{
    const auto fn = ResolveWindowsDeleteStringBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bufferHandle);
}
/// @brief Dynamic wrapper for `WindowsDuplicateString` (ord=595 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWindowsDuplicateString = std::int32_t(CBNT_WINAPI*)(void* string, void* newString);
[[nodiscard]] inline std::expected<TFnWindowsDuplicateString, LoadError> ResolveWindowsDuplicateString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsDuplicateString>(s_cache, ModuleName, "WindowsDuplicateString");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsDuplicateString(void* string, void* newString) noexcept
{
    const auto fn = ResolveWindowsDuplicateString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, newString);
}
/// @brief Dynamic wrapper for `WindowsGetStringLen` (ord=596 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWindowsGetStringLen = std::uint32_t(CBNT_WINAPI*)(void* string);
[[nodiscard]] inline std::expected<TFnWindowsGetStringLen, LoadError> ResolveWindowsGetStringLen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsGetStringLen>(s_cache, ModuleName, "WindowsGetStringLen");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWindowsGetStringLen(void* string) noexcept
{
    const auto fn = ResolveWindowsGetStringLen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}
/// @brief Dynamic wrapper for `WindowsGetStringRawBuffer` (ord=597 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWindowsGetStringRawBuffer = const wchar_t*(CBNT_WINAPI*)(void* string, std::uint32_t* length);
[[nodiscard]] inline std::expected<TFnWindowsGetStringRawBuffer, LoadError> ResolveWindowsGetStringRawBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsGetStringRawBuffer>(s_cache, ModuleName, "WindowsGetStringRawBuffer");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeWindowsGetStringRawBuffer(void* string, std::uint32_t* length) noexcept
{
    const auto fn = ResolveWindowsGetStringRawBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, length);
}
/// @brief Dynamic wrapper for `WindowsInspectString` (ord=598 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnWindowsInspectString = std::int32_t(CBNT_WINAPI*)(std::uintptr_t targetHString, std::uint16_t machine, void* callback, void* context, std::uint32_t* length, std::uintptr_t* targetStringAddress);
[[nodiscard]] inline std::expected<TFnWindowsInspectString, LoadError> ResolveWindowsInspectString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsInspectString>(s_cache, ModuleName, "WindowsInspectString");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsInspectString(std::uintptr_t targetHString, std::uint16_t machine, void* callback, void* context, std::uint32_t* length, std::uintptr_t* targetStringAddress) noexcept
{
    const auto fn = ResolveWindowsInspectString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetHString, machine, callback, context, length, targetStringAddress);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (combase.pdb). (ord=599 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=28B)
using TFnWindowsInspectString2 = std::int32_t(CBNT_WINAPI*)(std::uint64_t targetHString, std::uint16_t machine, void* callback, void* context, std::uint32_t* length, std::uint64_t* targetStringAddress);
[[nodiscard]] inline std::expected<TFnWindowsInspectString2, LoadError> ResolveWindowsInspectString2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsInspectString2>(s_cache, ModuleName, "WindowsInspectString2");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsInspectString2(std::uint64_t targetHString, std::uint16_t machine, void* callback, void* context, std::uint32_t* length, std::uint64_t* targetStringAddress) noexcept
{
    const auto fn = ResolveWindowsInspectString2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetHString, machine, callback, context, length, targetStringAddress);
}
/// @brief Dynamic wrapper for `WindowsIsStringEmpty` (ord=600 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnWindowsIsStringEmpty = std::int32_t(CBNT_WINAPI*)(void* string);
[[nodiscard]] inline std::expected<TFnWindowsIsStringEmpty, LoadError> ResolveWindowsIsStringEmpty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsIsStringEmpty>(s_cache, ModuleName, "WindowsIsStringEmpty");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsIsStringEmpty(void* string) noexcept
{
    const auto fn = ResolveWindowsIsStringEmpty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}
/// @brief Dynamic wrapper for `WindowsPreallocateStringBuffer` (ord=601 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWindowsPreallocateStringBuffer = std::int32_t(CBNT_WINAPI*)(std::uint32_t length, wchar_t** charBuffer, void* bufferHandle);
[[nodiscard]] inline std::expected<TFnWindowsPreallocateStringBuffer, LoadError> ResolveWindowsPreallocateStringBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsPreallocateStringBuffer>(s_cache, ModuleName, "WindowsPreallocateStringBuffer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsPreallocateStringBuffer(std::uint32_t length, wchar_t** charBuffer, void* bufferHandle) noexcept
{
    const auto fn = ResolveWindowsPreallocateStringBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(length, charBuffer, bufferHandle);
}
/// @brief Dynamic wrapper for `WindowsPromoteStringBuffer` (ord=602 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWindowsPromoteStringBuffer = std::int32_t(CBNT_WINAPI*)(void* bufferHandle, void* string);
[[nodiscard]] inline std::expected<TFnWindowsPromoteStringBuffer, LoadError> ResolveWindowsPromoteStringBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsPromoteStringBuffer>(s_cache, ModuleName, "WindowsPromoteStringBuffer");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsPromoteStringBuffer(void* bufferHandle, void* string) noexcept
{
    const auto fn = ResolveWindowsPromoteStringBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bufferHandle, string);
}
/// @brief Dynamic wrapper for `WindowsReplaceString` (ord=603 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWindowsReplaceString = std::int32_t(CBNT_WINAPI*)(void* string, void* stringReplaced, void* stringReplaceWith, void* newString);
[[nodiscard]] inline std::expected<TFnWindowsReplaceString, LoadError> ResolveWindowsReplaceString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsReplaceString>(s_cache, ModuleName, "WindowsReplaceString");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsReplaceString(void* string, void* stringReplaced, void* stringReplaceWith, void* newString) noexcept
{
    const auto fn = ResolveWindowsReplaceString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, stringReplaced, stringReplaceWith, newString);
}
/// @brief Dynamic wrapper for `WindowsStringHasEmbeddedNull` (ord=604 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnWindowsStringHasEmbeddedNull = std::int32_t(CBNT_WINAPI*)(void* string, std::int32_t* hasEmbedNull);
[[nodiscard]] inline std::expected<TFnWindowsStringHasEmbeddedNull, LoadError> ResolveWindowsStringHasEmbeddedNull() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsStringHasEmbeddedNull>(s_cache, ModuleName, "WindowsStringHasEmbeddedNull");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsStringHasEmbeddedNull(void* string, std::int32_t* hasEmbedNull) noexcept
{
    const auto fn = ResolveWindowsStringHasEmbeddedNull();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, hasEmbedNull);
}
/// @brief Dynamic wrapper for `WindowsSubstring` (ord=605 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWindowsSubstring = std::int32_t(CBNT_WINAPI*)(void* string, std::uint32_t startIndex, void* newString);
[[nodiscard]] inline std::expected<TFnWindowsSubstring, LoadError> ResolveWindowsSubstring() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsSubstring>(s_cache, ModuleName, "WindowsSubstring");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsSubstring(void* string, std::uint32_t startIndex, void* newString) noexcept
{
    const auto fn = ResolveWindowsSubstring();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, startIndex, newString);
}
/// @brief Dynamic wrapper for `WindowsSubstringWithSpecifiedLength` (ord=606 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnWindowsSubstringWithSpecifiedLength = std::int32_t(CBNT_WINAPI*)(void* string, std::uint32_t startIndex, std::uint32_t length, void* newString);
[[nodiscard]] inline std::expected<TFnWindowsSubstringWithSpecifiedLength, LoadError> ResolveWindowsSubstringWithSpecifiedLength() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsSubstringWithSpecifiedLength>(s_cache, ModuleName, "WindowsSubstringWithSpecifiedLength");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsSubstringWithSpecifiedLength(void* string, std::uint32_t startIndex, std::uint32_t length, void* newString) noexcept
{
    const auto fn = ResolveWindowsSubstringWithSpecifiedLength();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, startIndex, length, newString);
}
/// @brief Dynamic wrapper for `WindowsTrimStringEnd` (ord=607 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWindowsTrimStringEnd = std::int32_t(CBNT_WINAPI*)(void* string, void* trimString, void* newString);
[[nodiscard]] inline std::expected<TFnWindowsTrimStringEnd, LoadError> ResolveWindowsTrimStringEnd() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsTrimStringEnd>(s_cache, ModuleName, "WindowsTrimStringEnd");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsTrimStringEnd(void* string, void* trimString, void* newString) noexcept
{
    const auto fn = ResolveWindowsTrimStringEnd();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, trimString, newString);
}
/// @brief Dynamic wrapper for `WindowsTrimStringStart` (ord=608 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnWindowsTrimStringStart = std::int32_t(CBNT_WINAPI*)(void* string, void* trimString, void* newString);
[[nodiscard]] inline std::expected<TFnWindowsTrimStringStart, LoadError> ResolveWindowsTrimStringStart() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWindowsTrimStringStart>(s_cache, ModuleName, "WindowsTrimStringStart");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWindowsTrimStringStart(void* string, void* trimString, void* newString) noexcept
{
    const auto fn = ResolveWindowsTrimStringStart();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, trimString, newString);
}
} // namespace CbNt::Layers::ComBase
// clang-format on
