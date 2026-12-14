#pragma once
// clang-format off

/// @file ShlwApiExports.h
/// @brief Complete Build 10.0.26340.10032 C++23 export catalog & oracle-verified dynamic resolvers for shlwapi.dll.
/// @note Shell lightweight utility & path/URL/registry helper API.
///       Total exports: 931 | Typed wrappers: 807/807 (100.0%: 807 semantic + 0 guarded oracle slot-count) | SysWOW64 oracle-verified: 806 | Data: 0 | Untyped: 0 | Forwarded: 2 | Undocumented: 931 | Added in 26340: 0.

#include "LayerCommon.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

namespace CbNt::Layers::ShlwApi
{
inline constexpr const wchar_t* ModuleName = L"shlwapi.dll";
inline constexpr std::string_view ModuleId = "shlwapi";
inline constexpr std::size_t kExportCount = 931U;
inline constexpr std::size_t kTypedWrapperCount = 807U;
inline constexpr std::size_t kSemanticTypedCount = 807U;
inline constexpr std::size_t kOracleSlotCount = 0U;
inline constexpr std::size_t kOracleVerifiedCount = 806U;
inline constexpr std::size_t kDataExportCount = 0U;
inline constexpr std::size_t kRetiredForwarderCount = 124U;
inline constexpr std::size_t kUntypedExportCount = 0U;
inline constexpr std::size_t kForwardedCount = 2U;
inline constexpr std::size_t kUndocumentedCount = 931U;
inline constexpr std::size_t kAddedIn26340Count = 0U;

inline constexpr std::array<ExportDescriptor, 931U> kExports{{
    ExportDescriptor{ "", 3U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 4U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 5U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 6U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 11U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "", 13U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#429", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 17U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 18U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 19U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 20U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 21U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 22U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 23U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 24U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 25U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "user32.IsCharAlphaW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 26U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "user32.IsCharUpperW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 27U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "user32.IsCharLowerW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 28U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "user32.IsCharAlphaNumericW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 30U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 31U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 32U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 33U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 34U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 35U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 36U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.AppendMenuW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 37U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "USER32.CallWindowProcW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 38U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "USER32.CharLowerW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 39U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.CharLowerBuffW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 40U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "USER32.CharNextW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 41U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.CharPrevW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 42U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.CharToOemW", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "", 43U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "USER32.CharUpperW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 44U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.CharUpperBuffW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 45U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "KERNEL32.CompareStringW", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "", 46U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "USER32.CopyAcceleratorTableW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 47U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.CreateAcceleratorTableW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 48U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "GDI32.CreateDCW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 49U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "USER32.CreateDialogParamW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 50U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "KERNEL32.CreateDirectoryW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 51U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "KERNEL32.CreateEventW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 52U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "KERNEL32.CreateFileW", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "", 53U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "GDI32.CreateFontIndirectW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 54U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "GDI32.CreateICW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 55U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 12, true, "USER32.CreateWindowExW", "General", AbiSource::SdkOracleVerified, 48, false },
    ExportDescriptor{ "", 56U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.DefWindowProcW", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "", 57U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "KERNEL32.DeleteFileW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 58U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "USER32.DialogBoxIndirectParamW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 59U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "USER32.DialogBoxParamW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 60U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "USER32.DispatchMessageW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 61U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "USER32.DrawTextW", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "", 62U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "GDI32.EnumFontFamiliesW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 63U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "GDI32.EnumFontFamiliesExW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 64U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "KERNEL32.EnumResourceNamesW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 65U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "KERNEL32.FindFirstFileW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 66U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "KERNEL32.FindResourceW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 67U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.FindWindowW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 68U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "KERNEL32.FormatMessageW", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "", 69U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "USER32.GetClassInfoW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 70U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.GetClassLongW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 71U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "USER32.GetClassNameW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 72U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "USER32.GetClipboardFormatNameW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 73U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "KERNEL32.GetCurrentDirectoryW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 74U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.GetDlgItemTextW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 75U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "KERNEL32.GetFileAttributesW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 76U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "KERNEL32.GetFullPathNameW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 77U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "KERNEL32.GetLocaleInfoW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 78U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "USER32.GetMenuStringW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 79U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.GetMessageW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 80U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "KERNEL32.GetModuleFileNameW", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "", 81U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "KERNEL32.GetSystemDirectoryW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 82U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "KERNEL32.SearchPathW", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "", 83U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "KERNEL32.GetModuleHandleW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 84U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "GDI32.GetObjectW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 85U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "KERNEL32.GetPrivateProfileIntW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 86U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "KERNEL32.GetProfileStringW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 87U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.GetPropW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 88U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "KERNEL32.GetStringTypeExW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 89U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "KERNEL32.GetTempFileNameW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 90U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "KERNEL32.GetTempPathW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 91U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "GDI32.GetTextExtentPoint32W", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 92U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "GDI32.GetTextFaceW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 93U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "GDI32.GetTextMetricsW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 94U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.GetWindowLongW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 95U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "USER32.GetWindowTextW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 96U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "USER32.GetWindowTextLengthW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 97U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "KERNEL32.GetWindowsDirectoryW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 98U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "USER32.InsertMenuW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 99U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.IsDialogMessageW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 100U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.LoadAcceleratorsW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 101U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.LoadBitmapW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 102U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.LoadCursorW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 103U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.LoadIconW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 104U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "USER32.LoadImageW", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "", 105U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "KERNEL32.LoadLibraryExW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 106U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.LoadMenuW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 107U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.LoadStringW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 108U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "USER32.MessageBoxIndirectW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 109U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "USER32.ModifyMenuW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 110U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "GDI32.GetCharWidth32W", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 111U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "GDI32.GetCharacterPlacementW", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "", 112U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "KERNEL32.CopyFileW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 113U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "KERNEL32.MoveFileW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 114U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.OemToCharW", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "", 115U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "KERNEL32.OutputDebugStringW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 116U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "USER32.PeekMessageW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 117U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.PostMessageW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 118U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.PostThreadMessageW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 119U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#448", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 120U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::DecompOracleVerified, 36, false },
    ExportDescriptor{ "", 121U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 122U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#449", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 123U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "", 124U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 125U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "", 126U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 12, true, "", "General", AbiSource::DecompOracleVerified, 48, false },
    ExportDescriptor{ "", 127U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "", 128U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "", 129U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#450", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 130U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "", 131U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "USER32.RegisterClassW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 132U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "USER32.RegisterClipboardFormatW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 133U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "USER32.RegisterWindowMessageW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 134U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.RemovePropW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 135U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "USER32.SendDlgItemMessageW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 136U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.SendMessageW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 137U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "KERNEL32.SetCurrentDirectoryW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 138U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "USER32.SetDlgItemTextW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 139U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.SetMenuItemInfoW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 140U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "USER32.SetPropW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 141U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "USER32.SetWindowLongW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 142U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.SetWindowsHookExW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 143U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.SetWindowTextW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 144U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "GDI32.StartDocW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 145U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.SystemParametersInfoW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 146U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "USER32.TranslateAcceleratorW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 147U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.UnregisterClassW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 148U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "USER32.VkKeyScanW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 149U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.WinHelpW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 150U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "USER32.wvsprintfW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 159U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "KERNEL32.CompareStringW", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "", 160U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbCppOracleVerified, 8, false },
    ExportDescriptor{ "", 161U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#472", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 162U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "", 165U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 166U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "SHCORE.#102", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 167U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 170U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 171U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#246", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 173U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 175U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "SHCORE.#142", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "", 177U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 178U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 179U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 180U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 181U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "", 182U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "", 183U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 186U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 187U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 188U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#451", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 189U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#452", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 190U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 192U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 193U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "", 194U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "SHCORE.#160", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "", 195U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 196U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#243", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 197U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 198U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 200U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 201U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "", 202U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 205U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "SHCORE.#124", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "", 206U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "SHCORE.#125", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "", 207U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#453", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 208U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 209U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 210U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 211U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 216U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "SHCORE.#150", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "", 220U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 221U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 222U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#139", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 223U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#140", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 224U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#141", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 226U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#244", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 227U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#245", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 228U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 229U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 230U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::DecompOracleVerified, 32, false },
    ExportDescriptor{ "", 231U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::DecompOracleVerified, 32, false },
    ExportDescriptor{ "", 232U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::DecompOracleVerified, 36, false },
    ExportDescriptor{ "", 233U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::DecompOracleVerified, 36, false },
    ExportDescriptor{ "", 234U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 235U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "", 237U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "", 238U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 239U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 240U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 241U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#142", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 242U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#143", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 243U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#144", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 244U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#145", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 245U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#146", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 246U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#147", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 247U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#148", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 248U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#149", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 249U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#150", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 250U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#152", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 251U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#153", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 252U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#154", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 253U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#155", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 254U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#156", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 255U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#157", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 257U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 258U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#158", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 259U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#159", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 260U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "SHCORE.#162", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "", 261U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#160", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 262U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#161", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 263U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "", 264U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#162", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 265U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 266U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 267U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 268U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 269U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 271U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 272U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#163", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 273U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#164", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 274U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#316", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 275U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#317", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 277U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#240", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 279U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 282U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 0, true },
    ExportDescriptor{ "", 283U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 284U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 285U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 286U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 0, true },
    ExportDescriptor{ "", 287U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 288U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 289U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "WINMM.PlaySoundW", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 290U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#247", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 291U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "", 292U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "", 293U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#165", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 294U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 295U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 296U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#314", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 297U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#315", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 298U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "KERNEL32.WritePrivateProfileStringW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 299U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 8, true, "GDI32.ExtTextOutW", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "", 300U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 14, true, "GDI32.CreateFontW", "General", AbiSource::SdkOracleVerified, 56, false },
    ExportDescriptor{ "", 301U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "USER32.DrawTextExW", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "", 302U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.GetMenuItemInfoW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 303U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.InsertMenuItemW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 304U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "GDI32.CreateMetaFileW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 305U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "KERNEL32.CreateMutexW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 306U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "KERNEL32.ExpandEnvironmentStringsW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 307U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "KERNEL32.CreateSemaphoreW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 308U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "KERNEL32.IsBadStringPtrW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 309U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "KERNEL32.LoadLibraryW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 310U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "KERNEL32.GetTimeFormatW", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "", 311U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "KERNEL32.GetDateFormatW", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "", 312U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "KERNEL32.GetPrivateProfileStringW", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "", 313U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "SHELL32.SHGetFileInfoW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 314U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "USER32.RegisterClassExW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 315U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "USER32.GetClassInfoExW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 316U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 317U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "", 318U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "SHELL32.DragQueryFileW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 319U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.FindWindowExW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 320U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#454", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 321U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#455", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 322U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#456", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 323U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#457", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 324U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#458", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 325U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#459", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 326U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#460", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 327U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#461", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 328U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#462", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 329U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#463", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 330U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#464", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 331U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 332U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.CallMsgFilterW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 333U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "SHELL32.SHBrowseForFolderW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 334U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "SHELL32.SHGetPathFromIDListW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 335U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "SHELL32.ShellExecuteExW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 336U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "SHELL32.SHFileOperationW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 337U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "SHELL32.ExtractIconExW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 338U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "KERNEL32.SetFileAttributesW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 339U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "KERNEL32.GetNumberFormatW", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "", 340U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.MessageBoxW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 341U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "KERNEL32.FindNextFileW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 342U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 343U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#166", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 344U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "", 347U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "", 348U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 349U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 350U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 351U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 352U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "", 355U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 356U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#167", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 357U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "SHELL32.SHGetNewLinkInfoW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 358U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "SHELL32.SHDefExtractIconW", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "", 359U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "KERNEL32.OpenEventW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 360U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "KERNEL32.RemoveDirectoryW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 361U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "KERNEL32.GetShortPathNameW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 362U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#465", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 363U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 364U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 365U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 366U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "", 367U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "KERNEL32.WritePrivateProfileStructW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 368U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "KERNEL32.GetPrivateProfileStructW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 369U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 10, true, "KERNEL32.CreateProcessW", "General", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "", 370U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "SHELL32.ExtractIconW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 371U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.DdeInitializeW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 372U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "USER32.DdeCreateStringHandleW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 373U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "USER32.DdeQueryStringW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 374U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#344", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 375U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#345", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 376U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "KERNEL32.GetThreadUILanguage", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "", 379U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "SHELL32.Shell_GetCachedImageIndexW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 380U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "SHELL32.Shell_GetCachedImageIndexA", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 381U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 382U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 383U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 384U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 385U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#338", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 386U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#339", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 387U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#340", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 389U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "COMDLG32.GetSaveFileNameW", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 390U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#209", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 391U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "MPR.WNetGetLastErrorW", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "", 392U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "USER32.EndDialog", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 393U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "USER32.CreateDialogIndirectParamW", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "", 394U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "SHELL32.SHChangeNotify", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 395U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.WinHelpA", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 396U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#320", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 397U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "USER32.WinHelpW", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "", 398U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#321", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 399U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "", 400U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "", 401U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "COMDLG32.PageSetupDlgW", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 402U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "COMDLG32.PrintDlgW", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 403U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "COMDLG32.GetOpenFileNameW", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 404U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#313", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 405U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#466", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 406U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#467", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 407U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 408U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 409U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 410U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 411U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#238", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 412U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#239", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 413U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 414U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#323", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 415U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#322", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 416U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#325", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 417U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#324", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 418U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#468", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 419U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "SHELL32.SHFlushSFCache", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "", 420U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#241", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 421U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#242", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 422U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#168", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 423U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#169", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 424U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#170", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 425U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "USER32.DeleteMenu", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 426U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "USER32.DestroyMenu", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 427U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "USER32.TrackPopupMenu", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "", 428U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "USER32.TrackPopupMenuEx", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "", 429U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#331", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 430U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#332", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 431U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#333", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 434U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "USER32.SendMessageTimeoutW", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "", 435U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "", 436U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "", 438U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 439U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "SHCORE.#126", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "", 440U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#469", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 441U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#470", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 442U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "KERNEL32.GetEnvironmentVariableW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 443U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "KERNEL32.GetSystemWindowsDirectoryA", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 444U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "KERNEL32.GetSystemWindowsDirectoryW", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "", 445U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 447U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 448U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 449U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 450U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 451U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 452U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 453U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 454U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 455U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "", 456U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 457U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "KERNEL32.GetLongPathNameW", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 458U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "KERNEL32.GetLongPathNameA", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "", 459U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "", 460U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "", 461U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#428", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 463U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 464U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 465U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 466U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 468U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 469U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 470U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#346", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 471U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 472U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 473U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#171", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 474U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#172", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 475U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#211", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 476U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "SHCORE.#193", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "", 477U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 478U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 479U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 480U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#341", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 481U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 482U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#369", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 483U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#370", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 484U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "", 485U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "SHCORE.#103", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 486U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "SHCORE.#104", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "", 488U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#347", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 489U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "KERNEL32.GlobalAddAtomW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 490U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "KERNEL32.GlobalFindAtomW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 491U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 492U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#357", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 493U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 494U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 495U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 496U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 497U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 498U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#348", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 499U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 500U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "SHCORE.#210", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 501U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "SHCORE.#211", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 502U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "SHCORE.#212", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 503U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "SHCORE.#213", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 504U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "", 505U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 506U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 507U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 508U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 509U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 510U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "", 511U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 514U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "SHCORE.#140", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "", 516U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 517U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 518U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 519U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 520U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 521U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 522U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 523U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 524U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 525U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 526U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 527U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 528U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 529U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 530U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 531U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 532U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 533U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 534U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 535U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 536U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 537U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 538U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 539U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 540U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 541U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 542U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "", 543U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "GDI32.CreateColorSpaceW", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "", 544U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 545U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 546U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "", 547U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#173", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 548U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 549U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 550U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#174", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 551U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#175", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 552U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#176", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 554U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#177", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 555U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#178", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 556U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#179", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 557U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#180", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 558U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#181", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 559U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#443", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 560U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "SHCORE.#191", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "", 561U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "", 562U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "", 563U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#167", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 564U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#182", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 565U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#183", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 566U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#180", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 571U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "", 572U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 573U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#349", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 574U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#350", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 575U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::DecompOracleVerified, 24, false },
    ExportDescriptor{ "", 576U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 6, true, "SHCORE.#127", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "", 577U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 578U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "", 580U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::DecompOracleVerified, 32, false },
    ExportDescriptor{ "", 581U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 582U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 12, true, "", "General", AbiSource::ManualOracleVerified, 48, false },
    ExportDescriptor{ "", 583U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "", 598U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#210", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 599U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "SHCORE.#152", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "", 600U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "SHCORE.#153", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "", 601U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#352", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 602U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#351", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 603U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#353", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 604U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#354", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 605U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#355", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 606U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#356", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 611U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "SHCORE.#141", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 613U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 614U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 616U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 617U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 618U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "SHCORE.#190", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 619U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "SHCORE.#192", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 621U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 626U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::DecompOracleVerified, 20, false },
    ExportDescriptor{ "", 627U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "SHCORE.#110", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "", 628U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "SHCORE.#109", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "", 631U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "", 632U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "SHCORE.#130", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 633U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "SHCORE.#131", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 634U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "SHCORE.#132", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "", 635U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 636U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "", 637U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 638U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "", 639U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::DecompOracleVerified, 28, false },
    ExportDescriptor{ "", 640U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::DecompOracleVerified, 32, false },
    ExportDescriptor{ "", 641U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 4, false },
    ExportDescriptor{ "", 642U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#442", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "", 643U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "", 644U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "SHCORE.#107", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "", 645U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 2, true, "SHCORE.#108", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "", 646U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "SHCORE.#101", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "", 647U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 7, true, "SHCORE.#100", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "", 648U, ExportKind::OrdinalOnly, DocStatus::Undocumented, 26100U, 3, true, "SHCORE.#161", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "AssocCreate", 579U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "AssocGetPerceivedType", 584U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "AssocIsDangerous", 585U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "AssocQueryKeyA", 586U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "AssocQueryKeyW", 587U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "AssocQueryStringA", 588U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "AssocQueryStringByKeyA", 589U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "AssocQueryStringByKeyW", 590U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "AssocQueryStringW", 591U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "ChrCmpIA", 592U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ChrCmpIW", 593U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ColorAdjustLuma", 594U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ColorHLSToRGB", 595U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "ColorRGBToHLS", 607U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "ConnectToConnectionPoint", 168U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "DelayLoadFailureHook", 569U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::PdbIpiVerified, 8, false },
    ExportDescriptor{ "DllGetClassObject", 608U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DllGetVersion", 609U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "GUIDFromStringW", 270U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 2, true, "SHCORE.#200", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "GetAcceptLanguagesA", 14U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "GetAcceptLanguagesW", 15U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "GetMenuPosFromID", 610U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "HashData", 612U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "IStream_Copy", 568U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "IStream_Read", 184U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "IStream_ReadPidl", 512U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "IStream_ReadStr", 596U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "IStream_Reset", 213U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "IStream_Size", 214U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "IStream_Write", 212U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "IStream_WritePidl", 513U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "IStream_WriteStr", 597U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "IUnknown_AtomicRelease", 169U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "IUnknown_Exec", 164U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "IUnknown_GetSite", 256U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "IUnknown_GetWindow", 172U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "IUnknown_QueryService", 176U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "IUnknown_QueryStatus", 163U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "IUnknown_Set", 199U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "IUnknown_SetSite", 174U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "IntlStrEqWorkerA", 620U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "IntlStrEqWorkerW", 622U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "IsCharSpaceA", 623U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "IsCharSpaceW", 29U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "IsInternetESCEnabled", 553U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "IsOS", 437U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "MLLoadLibraryA", 377U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "MLLoadLibraryW", 378U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "ParseURLA", 1U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "ParseURLW", 2U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathAddBackslashA", 624U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathAddBackslashW", 625U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathAddExtensionA", 649U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathAddExtensionW", 650U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathAppendA", 651U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathAppendW", 652U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathBuildRootA", 653U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathBuildRootW", 654U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathCanonicalizeA", 655U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathCanonicalizeW", 656U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathCombineA", 657U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathCombineW", 658U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathCommonPrefixA", 659U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathCommonPrefixW", 660U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathCompactPathA", 661U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathCompactPathExA", 662U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "PathCompactPathExW", 663U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "PathCompactPathW", 664U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathCreateFromUrlA", 665U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "PathCreateFromUrlAlloc", 666U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathCreateFromUrlW", 667U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "PathFileExistsA", 668U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathFileExistsAndAttributesW", 446U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "PathFileExistsW", 669U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathFindExtensionA", 670U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathFindExtensionW", 671U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathFindFileNameA", 672U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathFindFileNameW", 673U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathFindNextComponentA", 674U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathFindNextComponentW", 675U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathFindOnPathA", 676U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathFindOnPathW", 677U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathFindSuffixArrayA", 678U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathFindSuffixArrayW", 679U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathGetArgsA", 680U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathGetArgsW", 681U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathGetCharTypeA", 682U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathGetCharTypeW", 683U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathGetDriveNumberA", 684U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathGetDriveNumberW", 685U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsContentTypeA", 686U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathIsContentTypeW", 687U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathIsDirectoryA", 688U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsDirectoryEmptyA", 689U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsDirectoryEmptyW", 690U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsDirectoryW", 691U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsFileSpecA", 692U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsFileSpecW", 693U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsLFNFileSpecA", 694U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsLFNFileSpecW", 695U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsNetworkPathA", 696U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsNetworkPathW", 697U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsPrefixA", 698U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathIsPrefixW", 699U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathIsRelativeA", 700U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsRelativeW", 701U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsRootA", 702U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsRootW", 703U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsSameRootA", 704U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathIsSameRootW", 705U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathIsSystemFolderA", 706U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathIsSystemFolderW", 707U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathIsUNCA", 708U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsUNCServerA", 709U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsUNCServerShareA", 710U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsUNCServerShareW", 711U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsUNCServerW", 712U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsUNCW", 713U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsURLA", 714U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathIsURLW", 715U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathMakePrettyA", 716U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathMakePrettyW", 717U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathMakeSystemFolderA", 718U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathMakeSystemFolderW", 719U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathMatchSpecA", 720U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathMatchSpecExA", 721U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathMatchSpecExW", 722U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathMatchSpecW", 723U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathParseIconLocationA", 724U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathParseIconLocationW", 725U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathQuoteSpacesA", 726U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathQuoteSpacesW", 727U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathRelativePathToA", 728U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "PathRelativePathToW", 729U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "PathRemoveArgsA", 730U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathRemoveArgsW", 731U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathRemoveBackslashA", 732U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathRemoveBackslashW", 733U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathRemoveBlanksA", 734U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathRemoveBlanksW", 735U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathRemoveExtensionA", 736U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathRemoveExtensionW", 737U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathRemoveFileSpecA", 738U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathRemoveFileSpecW", 739U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathRenameExtensionA", 740U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathRenameExtensionW", 741U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "PathSearchAndQualifyA", 742U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathSearchAndQualifyW", 743U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathSetDlgItemPathA", 744U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathSetDlgItemPathW", 745U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathSkipRootA", 746U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathSkipRootW", 747U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathStripPathA", 748U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathStripPathW", 749U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathStripToRootA", 750U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathStripToRootW", 751U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathUnExpandEnvStringsA", 752U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathUnExpandEnvStringsW", 753U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "PathUndecorateA", 754U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathUndecorateW", 755U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathUnmakeSystemFolderA", 756U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathUnmakeSystemFolderW", 757U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathUnquoteSpacesA", 758U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "PathUnquoteSpacesW", 759U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "QISearch", 219U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHAllocShared", 7U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHAnsiToAnsi", 345U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHAnsiToUnicode", 215U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHAutoComplete", 760U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHCopyKeyA", 761U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHCopyKeyW", 762U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHCreateMemStream", 12U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHCreateShellPalette", 763U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHCreateStreamOnFileA", 764U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHCreateStreamOnFileEx", 765U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHCreateStreamOnFileW", 766U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHCreateStreamWrapper", 767U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#471", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "SHCreateThread", 16U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHCreateThreadRef", 768U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHCreateThreadWithHandle", 615U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHCreateWorkerWindowW", 278U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "SHDeleteEmptyKeyA", 769U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHDeleteEmptyKeyW", 770U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHDeleteKeyA", 771U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHDeleteKeyW", 772U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHDeleteOrphanKeyA", 773U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#446", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "SHDeleteOrphanKeyW", 774U, ExportKind::RetiredForwarder, DocStatus::Undocumented, 26100U, -1, false, "SHUNIMPL.#447", "General", AbiSource::RetiredForwarder, -1, false },
    ExportDescriptor{ "SHDeleteValueA", 775U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHDeleteValueW", 776U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHEnumKeyExA", 777U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHEnumKeyExW", 778U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHEnumValueA", 779U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "SHEnumValueW", 780U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "SHFormatDateTimeA", 353U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHFormatDateTimeW", 354U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHFreeShared", 10U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHGetInverseCMAP", 781U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHGetThreadRef", 782U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHGetValueA", 783U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SHGetValueW", 784U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SHGetViewStatePropertyBag", 515U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHIsChildOrSelf", 204U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHIsLowMemoryMachine", 785U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHLoadIndirectString", 487U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHLockShared", 8U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHMessageBoxCheckA", 185U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHMessageBoxCheckW", 191U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHOpenRegStream2A", 786U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHOpenRegStream2W", 787U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHOpenRegStreamA", 788U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHOpenRegStreamW", 789U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHPackDispParamsV", 281U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHPinDllOfCLSID", 236U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "SHPropertyBag_ReadStrAlloc", 567U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHPropertyBag_WriteBSTR", 570U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "SHQueryInfoKeyA", 790U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHQueryInfoKeyW", 791U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHQueryValueExA", 792U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SHQueryValueExW", 793U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "SHRegCloseUSKey", 794U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHRegCreateUSKeyA", 795U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHRegCreateUSKeyW", 796U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHRegDeleteEmptyUSKeyA", 797U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHRegDeleteEmptyUSKeyW", 798U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHRegDeleteUSValueA", 799U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHRegDeleteUSValueW", 800U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHRegDuplicateHKey", 801U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHRegEnumUSKeyA", 802U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SHRegEnumUSKeyW", 803U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "SHRegEnumUSValueA", 804U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "SHRegEnumUSValueW", 805U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "SHRegGetBoolUSValueA", 806U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHRegGetBoolUSValueW", 807U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SHRegGetBoolValueFromHKCUHKLM", 630U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHRegGetIntW", 280U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHRegGetPathA", 808U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHRegGetPathW", 809U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHRegGetUSValueA", 810U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "SHRegGetUSValueW", 811U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "SHRegGetValueA", 812U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "SHRegGetValueFromHKCUHKLM", 629U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "SHRegGetValueW", 813U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "SHRegOpenUSKeyA", 814U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHRegOpenUSKeyW", 815U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHRegQueryInfoUSKeyA", 816U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHRegQueryInfoUSKeyW", 817U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHRegQueryUSValueA", 818U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "SHRegQueryUSValueW", 819U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "SHRegSetPathA", 820U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHRegSetPathW", 821U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "SHRegSetUSValueA", 822U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHRegSetUSValueW", 823U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHRegWriteUSValueA", 824U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHRegWriteUSValueW", 825U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHRegisterValidateTemplate", 826U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "SHReleaseThreadRef", 827U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "SHRunIndirectRegClientCommand", 467U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SHSendMessageBroadcastA", 432U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHSendMessageBroadcastW", 433U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHSetThreadRef", 828U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHSetValueA", 829U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHSetValueW", 830U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "SHSkipJunction", 831U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHStrDupA", 832U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHStrDupW", 833U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SHStripMneumonicA", 203U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHStripMneumonicW", 225U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SHUnicodeToAnsi", 217U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHUnicodeToAnsiCP", 218U, ExportKind::Forwarded, DocStatus::Undocumented, 26100U, 4, true, "SHCORE.#151", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "SHUnicodeToUnicode", 346U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SHUnlockShared", 9U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "ShellMessageBoxA", 834U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 0, true },
    ExportDescriptor{ "ShellMessageBoxInternal", 835U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 0, true },
    ExportDescriptor{ "ShellMessageBoxW", 388U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 0, true },
    ExportDescriptor{ "StrCSpnA", 836U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrCSpnIA", 837U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrCSpnIW", 838U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrCSpnW", 839U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrCatBuffA", 840U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrCatBuffW", 841U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrCatChainW", 842U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StrCatW", 843U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrChrA", 844U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrChrIA", 845U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrChrIW", 846U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrChrNIW", 847U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrChrNW", 848U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrChrW", 849U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrCmpCA", 155U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrCmpCW", 156U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrCmpICA", 157U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrCmpICW", 158U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrCmpIW", 850U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrCmpLogicalW", 851U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrCmpNA", 852U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrCmpNCA", 151U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrCmpNCW", 152U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrCmpNIA", 853U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrCmpNICA", 153U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrCmpNICW", 154U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrCmpNIW", 854U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrCmpNW", 855U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrCmpW", 856U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrCpyNW", 857U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrCpyW", 858U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrDupA", 859U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "StrDupW", 860U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "StrFormatByteSize64A", 861U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StrFormatByteSizeA", 862U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrFormatByteSizeEx", 863U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "StrFormatByteSizeW", 864U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StrFormatKBSizeA", 865U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StrFormatKBSizeW", 866U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StrFromTimeIntervalA", 867U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StrFromTimeIntervalW", 868U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StrIsIntlEqualA", 869U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StrIsIntlEqualW", 870U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StrNCatA", 871U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrNCatW", 872U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrPBrkA", 873U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrPBrkW", 874U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrRChrA", 875U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrRChrIA", 876U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrRChrIW", 877U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrRChrW", 878U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrRStrIA", 879U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrRStrIW", 880U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrRetToBSTR", 881U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrRetToBufA", 882U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StrRetToBufW", 883U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "StrRetToStrA", 884U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrRetToStrW", 885U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrSpnA", 886U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrSpnW", 887U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrStrA", 888U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrStrIA", 889U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrStrIW", 890U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrStrNIW", 891U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrStrNW", 892U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrStrW", 893U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrToInt64ExA", 894U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrToInt64ExW", 895U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrToIntA", 896U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "StrToIntExA", 897U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrToIntExW", 898U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "StrToIntW", 899U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "StrTrimA", 900U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "StrTrimW", 901U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "UrlApplySchemeA", 902U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "UrlApplySchemeW", 903U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "UrlCanonicalizeA", 904U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "UrlCanonicalizeW", 905U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "UrlCombineA", 906U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "UrlCombineW", 907U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "UrlCompareA", 908U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "UrlCompareW", 909U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "UrlCreateFromPathA", 910U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "UrlCreateFromPathW", 911U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "UrlEscapeA", 912U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "UrlEscapeW", 913U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "UrlFixupW", 462U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "UrlGetLocationA", 914U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "UrlGetLocationW", 915U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "UrlGetPartA", 916U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "UrlGetPartW", 917U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "UrlHashA", 918U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "UrlHashW", 919U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "UrlIsA", 920U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "UrlIsNoHistoryA", 921U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "UrlIsNoHistoryW", 922U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "UrlIsOpaqueA", 923U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "UrlIsOpaqueW", 924U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "UrlIsW", 925U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "UrlUnescapeA", 926U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "UrlUnescapeW", 927U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "WhichPlatform", 276U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "wnsprintfA", 928U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 0, true },
    ExportDescriptor{ "wnsprintfW", 929U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 0, true },
    ExportDescriptor{ "wvnsprintfA", 930U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "wvnsprintfW", 931U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
}};

/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=3 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_3 = std::int32_t(CBNT_WINAPI*)(char* ansiBuffer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_3, LoadError> ResolveOrdinal_3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_3>(s_cache, ModuleName, 3U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_3(char* ansiBuffer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiBuffer, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=4 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_4 = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_4, LoadError> ResolveOrdinal_4() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_4>(s_cache, ModuleName, 4U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_4(wchar_t* buffer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_4();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=5 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_5 = std::int32_t(CBNT_WINAPI*)(char* ansiBuffer, const char** outText, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_5, LoadError> ResolveOrdinal_5() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_5>(s_cache, ModuleName, 5U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_5(char* ansiBuffer, const char** outText, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_5();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiBuffer, outText, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=6 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_6 = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, const wchar_t** outWideText, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_6, LoadError> ResolveOrdinal_6() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_6>(s_cache, ModuleName, 6U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_6(wchar_t* buffer, const wchar_t** outWideText, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_6();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, outWideText, flags);
}
/// @brief RSDS shlwapi.pdb SHMapHandle (20B stdcall). (ord=11 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_11 = HANDLE(CBNT_WINAPI*)(HANDLE sourceHandle, std::uint32_t sourceProcessId, std::uint32_t targetProcessId, std::uint32_t desiredAccess, std::uint32_t options);
[[nodiscard]] inline std::expected<TFnOrdinal_11, LoadError> ResolveOrdinal_11() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_11>(s_cache, ModuleName, 11U);
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOrdinal_11(HANDLE sourceHandle, std::uint32_t sourceProcessId, std::uint32_t targetProcessId, std::uint32_t desiredAccess, std::uint32_t options) noexcept
{
    const auto fn = ResolveOrdinal_11();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceHandle, sourceProcessId, targetProcessId, desiredAccess, options);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#429); intentionally absent from live runtime. (ord=13 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#429)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_13Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 13U);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=17 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_17 = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_17, LoadError> ResolveOrdinal_17() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_17>(s_cache, ModuleName, 17U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_17(void* context, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_17();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=18 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_18 = std::int32_t(CBNT_WINAPI*)(std::int64_t* outInt64, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_18, LoadError> ResolveOrdinal_18() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_18>(s_cache, ModuleName, 18U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_18(std::int64_t* outInt64, void* context) noexcept
{
    const auto fn = ResolveOrdinal_18();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outInt64, context);
}
/// @brief Cross-DLL semantic thunk matching LocalFree (exact x86_bytes=4). (ord=19 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_19 = HLOCAL(CBNT_WINAPI*)(HLOCAL hMem);
[[nodiscard]] inline std::expected<TFnOrdinal_19, LoadError> ResolveOrdinal_19() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_19>(s_cache, ModuleName, 19U);
}
[[nodiscard]] inline std::expected<HLOCAL, LoadError> InvokeOrdinal_19(HLOCAL hMem) noexcept
{
    const auto fn = ResolveOrdinal_19();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMem);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=20 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_20 = std::int32_t(CBNT_WINAPI*)(void** outPointer, const wchar_t* text);
[[nodiscard]] inline std::expected<TFnOrdinal_20, LoadError> ResolveOrdinal_20() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_20>(s_cache, ModuleName, 20U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_20(void** outPointer, const wchar_t* text) noexcept
{
    const auto fn = ResolveOrdinal_20();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer, text);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=21 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_21 = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_21, LoadError> ResolveOrdinal_21() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_21>(s_cache, ModuleName, 21U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_21(void* context, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_21();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=22 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_22 = std::uint32_t*(CBNT_WINAPI*)(std::uint32_t* outValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_22, LoadError> ResolveOrdinal_22() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_22>(s_cache, ModuleName, 22U);
}
[[nodiscard]] inline std::expected<std::uint32_t*, LoadError> InvokeOrdinal_22(std::uint32_t* outValue, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_22();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=23 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_23 = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, char* ansiBuffer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_23, LoadError> ResolveOrdinal_23() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_23>(s_cache, ModuleName, 23U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_23(const void* inputBuffer, char* ansiBuffer, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_23();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, ansiBuffer, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=24 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_24 = std::int32_t(CBNT_WINAPI*)(const void* inputBuffer, std::uint16_t* outputWords, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_24, LoadError> ResolveOrdinal_24() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_24>(s_cache, ModuleName, 24U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_24(const void* inputBuffer, std::uint16_t* outputWords, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_24();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, outputWords, value);
}
/// @brief Dynamic wrapper for `Ordinal #25` (ord=25 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=user32.IsCharAlphaW).
using TFnOrdinal_25 = std::int32_t(CBNT_WINAPI*)(wchar_t ch);
[[nodiscard]] inline std::expected<TFnOrdinal_25, LoadError> ResolveOrdinal_25() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_25>(s_cache, ModuleName, 25U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_25(wchar_t ch) noexcept
{
    const auto fn = ResolveOrdinal_25();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ch);
}
/// @brief Dynamic wrapper for `Ordinal #26` (ord=26 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=user32.IsCharUpperW).
using TFnOrdinal_26 = std::int32_t(CBNT_WINAPI*)(wchar_t ch);
[[nodiscard]] inline std::expected<TFnOrdinal_26, LoadError> ResolveOrdinal_26() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_26>(s_cache, ModuleName, 26U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_26(wchar_t ch) noexcept
{
    const auto fn = ResolveOrdinal_26();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ch);
}
/// @brief Dynamic wrapper for `Ordinal #27` (ord=27 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=user32.IsCharLowerW).
using TFnOrdinal_27 = std::int32_t(CBNT_WINAPI*)(wchar_t ch);
[[nodiscard]] inline std::expected<TFnOrdinal_27, LoadError> ResolveOrdinal_27() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_27>(s_cache, ModuleName, 27U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_27(wchar_t ch) noexcept
{
    const auto fn = ResolveOrdinal_27();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ch);
}
/// @brief Dynamic wrapper for `Ordinal #28` (ord=28 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=user32.IsCharAlphaNumericW).
using TFnOrdinal_28 = std::int32_t(CBNT_WINAPI*)(wchar_t ch);
[[nodiscard]] inline std::expected<TFnOrdinal_28, LoadError> ResolveOrdinal_28() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_28>(s_cache, ModuleName, 28U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_28(wchar_t ch) noexcept
{
    const auto fn = ResolveOrdinal_28();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ch);
}
/// @brief Cross-DLL semantic thunk matching IsCharBlankW (exact x86_bytes=4). (ord=30 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_30 = std::int32_t(CBNT_WINAPI*)(std::int16_t shortValue);
[[nodiscard]] inline std::expected<TFnOrdinal_30, LoadError> ResolveOrdinal_30() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_30>(s_cache, ModuleName, 30U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_30(std::int16_t shortValue) noexcept
{
    const auto fn = ResolveOrdinal_30();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(shortValue);
}
/// @brief Cross-DLL semantic thunk matching IsCharPunctW (exact x86_bytes=4). (ord=31 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_31 = std::uintptr_t(CBNT_WINAPI*)(std::uint16_t codeUnit);
[[nodiscard]] inline std::expected<TFnOrdinal_31, LoadError> ResolveOrdinal_31() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_31>(s_cache, ModuleName, 31U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_31(std::uint16_t codeUnit) noexcept
{
    const auto fn = ResolveOrdinal_31();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(codeUnit);
}
/// @brief Cross-DLL semantic thunk matching IsCharCntrlW (exact x86_bytes=4). (ord=32 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_32 = std::int32_t(CBNT_WINAPI*)(std::uint16_t codeUnit);
[[nodiscard]] inline std::expected<TFnOrdinal_32, LoadError> ResolveOrdinal_32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_32>(s_cache, ModuleName, 32U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_32(std::uint16_t codeUnit) noexcept
{
    const auto fn = ResolveOrdinal_32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(codeUnit);
}
/// @brief Cross-DLL semantic thunk matching IsCharDigitW (exact x86_bytes=4). (ord=33 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_33 = std::uintptr_t(CBNT_WINAPI*)(std::uint16_t codeUnit);
[[nodiscard]] inline std::expected<TFnOrdinal_33, LoadError> ResolveOrdinal_33() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_33>(s_cache, ModuleName, 33U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_33(std::uint16_t codeUnit) noexcept
{
    const auto fn = ResolveOrdinal_33();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(codeUnit);
}
/// @brief Cross-DLL semantic thunk matching IsCharXDigitW (exact x86_bytes=4). (ord=34 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_34 = std::uintptr_t(CBNT_WINAPI*)(std::uint16_t codeUnit);
[[nodiscard]] inline std::expected<TFnOrdinal_34, LoadError> ResolveOrdinal_34() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_34>(s_cache, ModuleName, 34U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_34(std::uint16_t codeUnit) noexcept
{
    const auto fn = ResolveOrdinal_34();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(codeUnit);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=35 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_35 = std::uintptr_t(CBNT_WINAPI*)(std::uint16_t* outputWords, std::int32_t value, std::uint16_t* outputWords2);
[[nodiscard]] inline std::expected<TFnOrdinal_35, LoadError> ResolveOrdinal_35() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_35>(s_cache, ModuleName, 35U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_35(std::uint16_t* outputWords, std::int32_t value, std::uint16_t* outputWords2) noexcept
{
    const auto fn = ResolveOrdinal_35();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputWords, value, outputWords2);
}
/// @brief Dynamic wrapper for `Ordinal #36` (ord=36 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.AppendMenuW).
using TFnOrdinal_36 = std::int32_t(CBNT_WINAPI*)(HMENU hMenu, std::uint32_t uFlags, std::uintptr_t uIDNewItem, const wchar_t* newItem);
[[nodiscard]] inline std::expected<TFnOrdinal_36, LoadError> ResolveOrdinal_36() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_36>(s_cache, ModuleName, 36U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_36(HMENU hMenu, std::uint32_t uFlags, std::uintptr_t uIDNewItem, const wchar_t* newItem) noexcept
{
    const auto fn = ResolveOrdinal_36();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMenu, uFlags, uIDNewItem, newItem);
}
/// @brief Dynamic wrapper for `Ordinal #37` (ord=37 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=USER32.CallWindowProcW).
using TFnOrdinal_37 = std::intptr_t(CBNT_WINAPI*)(void* prevWndFunc, HWND hWnd, std::uint32_t msg, std::uintptr_t wParam, std::intptr_t lParam);
[[nodiscard]] inline std::expected<TFnOrdinal_37, LoadError> ResolveOrdinal_37() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_37>(s_cache, ModuleName, 37U);
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeOrdinal_37(void* prevWndFunc, HWND hWnd, std::uint32_t msg, std::uintptr_t wParam, std::intptr_t lParam) noexcept
{
    const auto fn = ResolveOrdinal_37();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(prevWndFunc, hWnd, msg, wParam, lParam);
}
/// @brief Dynamic wrapper for `Ordinal #38` (ord=38 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=USER32.CharLowerW).
using TFnOrdinal_38 = wchar_t*(CBNT_WINAPI*)(wchar_t* str);
[[nodiscard]] inline std::expected<TFnOrdinal_38, LoadError> ResolveOrdinal_38() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_38>(s_cache, ModuleName, 38U);
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeOrdinal_38(wchar_t* str) noexcept
{
    const auto fn = ResolveOrdinal_38();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str);
}
/// @brief Dynamic wrapper for `Ordinal #39` (ord=39 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.CharLowerBuffW).
using TFnOrdinal_39 = std::uint32_t(CBNT_WINAPI*)(wchar_t* str, std::uint32_t cchLength);
[[nodiscard]] inline std::expected<TFnOrdinal_39, LoadError> ResolveOrdinal_39() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_39>(s_cache, ModuleName, 39U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_39(wchar_t* str, std::uint32_t cchLength) noexcept
{
    const auto fn = ResolveOrdinal_39();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, cchLength);
}
/// @brief Dynamic wrapper for `Ordinal #40` (ord=40 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=USER32.CharNextW).
using TFnOrdinal_40 = wchar_t*(CBNT_WINAPI*)(const wchar_t* str);
[[nodiscard]] inline std::expected<TFnOrdinal_40, LoadError> ResolveOrdinal_40() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_40>(s_cache, ModuleName, 40U);
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeOrdinal_40(const wchar_t* str) noexcept
{
    const auto fn = ResolveOrdinal_40();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str);
}
/// @brief Dynamic wrapper for `Ordinal #41` (ord=41 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.CharPrevW).
using TFnOrdinal_41 = wchar_t*(CBNT_WINAPI*)(const wchar_t* start, const wchar_t* current);
[[nodiscard]] inline std::expected<TFnOrdinal_41, LoadError> ResolveOrdinal_41() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_41>(s_cache, ModuleName, 41U);
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeOrdinal_41(const wchar_t* start, const wchar_t* current) noexcept
{
    const auto fn = ResolveOrdinal_41();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(start, current);
}
/// @brief Dynamic wrapper for `Ordinal #42` (ord=42 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=USER32.CharToOemW).
using TFnOrdinal_42 = std::int32_t(CBNT_WINAPI*)(const wchar_t* pSrc, char* pDst);
[[nodiscard]] inline std::expected<TFnOrdinal_42, LoadError> ResolveOrdinal_42() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_42>(s_cache, ModuleName, 42U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_42(const wchar_t* pSrc, char* pDst) noexcept
{
    const auto fn = ResolveOrdinal_42();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSrc, pDst);
}
/// @brief Dynamic wrapper for `Ordinal #43` (ord=43 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=USER32.CharUpperW).
using TFnOrdinal_43 = wchar_t*(CBNT_WINAPI*)(wchar_t* str);
[[nodiscard]] inline std::expected<TFnOrdinal_43, LoadError> ResolveOrdinal_43() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_43>(s_cache, ModuleName, 43U);
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeOrdinal_43(wchar_t* str) noexcept
{
    const auto fn = ResolveOrdinal_43();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str);
}
/// @brief Dynamic wrapper for `Ordinal #44` (ord=44 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.CharUpperBuffW).
using TFnOrdinal_44 = std::uint32_t(CBNT_WINAPI*)(wchar_t* str, std::uint32_t cchLength);
[[nodiscard]] inline std::expected<TFnOrdinal_44, LoadError> ResolveOrdinal_44() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_44>(s_cache, ModuleName, 44U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_44(wchar_t* str, std::uint32_t cchLength) noexcept
{
    const auto fn = ResolveOrdinal_44();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, cchLength);
}
/// @brief Dynamic wrapper for `Ordinal #45` (ord=45 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=KERNEL32.CompareStringW).
using TFnOrdinal_45 = std::int32_t(CBNT_WINAPI*)(std::uint32_t locale, std::uint32_t dwCmpFlags, const wchar_t* string1, std::int32_t cchCount1, const wchar_t* string2, std::int32_t cchCount2);
[[nodiscard]] inline std::expected<TFnOrdinal_45, LoadError> ResolveOrdinal_45() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_45>(s_cache, ModuleName, 45U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_45(std::uint32_t locale, std::uint32_t dwCmpFlags, const wchar_t* string1, std::int32_t cchCount1, const wchar_t* string2, std::int32_t cchCount2) noexcept
{
    const auto fn = ResolveOrdinal_45();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(locale, dwCmpFlags, string1, cchCount1, string2, cchCount2);
}
/// @brief Dynamic wrapper for `Ordinal #46` (ord=46 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=USER32.CopyAcceleratorTableW).
using TFnOrdinal_46 = std::int32_t(CBNT_WINAPI*)(HACCEL hAccelSrc, void* accelDst, std::int32_t cAccelEntries);
[[nodiscard]] inline std::expected<TFnOrdinal_46, LoadError> ResolveOrdinal_46() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_46>(s_cache, ModuleName, 46U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_46(HACCEL hAccelSrc, void* accelDst, std::int32_t cAccelEntries) noexcept
{
    const auto fn = ResolveOrdinal_46();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hAccelSrc, accelDst, cAccelEntries);
}
/// @brief Dynamic wrapper for `Ordinal #47` (ord=47 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.CreateAcceleratorTableW).
using TFnOrdinal_47 = HACCEL(CBNT_WINAPI*)(void* paccel, std::int32_t cAccel);
[[nodiscard]] inline std::expected<TFnOrdinal_47, LoadError> ResolveOrdinal_47() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_47>(s_cache, ModuleName, 47U);
}
[[nodiscard]] inline std::expected<HACCEL, LoadError> InvokeOrdinal_47(void* paccel, std::int32_t cAccel) noexcept
{
    const auto fn = ResolveOrdinal_47();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(paccel, cAccel);
}
/// @brief Dynamic wrapper for `Ordinal #48` (ord=48 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=GDI32.CreateDCW).
using TFnOrdinal_48 = HDC(CBNT_WINAPI*)(const wchar_t* pwszDriver, const wchar_t* pwszDevice, const wchar_t* pszPort, const void* pdm);
[[nodiscard]] inline std::expected<TFnOrdinal_48, LoadError> ResolveOrdinal_48() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_48>(s_cache, ModuleName, 48U);
}
[[nodiscard]] inline std::expected<HDC, LoadError> InvokeOrdinal_48(const wchar_t* pwszDriver, const wchar_t* pwszDevice, const wchar_t* pszPort, const void* pdm) noexcept
{
    const auto fn = ResolveOrdinal_48();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszDriver, pwszDevice, pszPort, pdm);
}
/// @brief Dynamic wrapper for `Ordinal #49` (ord=49 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=USER32.CreateDialogParamW).
using TFnOrdinal_49 = HWND(CBNT_WINAPI*)(HINSTANCE hInstance, const wchar_t* templateName, HWND hWndParent, void* dialogFunc, std::intptr_t dwInitParam);
[[nodiscard]] inline std::expected<TFnOrdinal_49, LoadError> ResolveOrdinal_49() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_49>(s_cache, ModuleName, 49U);
}
[[nodiscard]] inline std::expected<HWND, LoadError> InvokeOrdinal_49(HINSTANCE hInstance, const wchar_t* templateName, HWND hWndParent, void* dialogFunc, std::intptr_t dwInitParam) noexcept
{
    const auto fn = ResolveOrdinal_49();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInstance, templateName, hWndParent, dialogFunc, dwInitParam);
}
/// @brief Dynamic wrapper for `Ordinal #50` (ord=50 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=KERNEL32.CreateDirectoryW).
using TFnOrdinal_50 = std::int32_t(CBNT_WINAPI*)(const wchar_t* pathName, void* securityAttributes);
[[nodiscard]] inline std::expected<TFnOrdinal_50, LoadError> ResolveOrdinal_50() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_50>(s_cache, ModuleName, 50U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_50(const wchar_t* pathName, void* securityAttributes) noexcept
{
    const auto fn = ResolveOrdinal_50();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pathName, securityAttributes);
}
/// @brief Dynamic wrapper for `Ordinal #51` (ord=51 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=KERNEL32.CreateEventW).
using TFnOrdinal_51 = HANDLE(CBNT_WINAPI*)(void* eventAttributes, std::int32_t bManualReset, std::int32_t bInitialState, const wchar_t* name);
[[nodiscard]] inline std::expected<TFnOrdinal_51, LoadError> ResolveOrdinal_51() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_51>(s_cache, ModuleName, 51U);
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOrdinal_51(void* eventAttributes, std::int32_t bManualReset, std::int32_t bInitialState, const wchar_t* name) noexcept
{
    const auto fn = ResolveOrdinal_51();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventAttributes, bManualReset, bInitialState, name);
}
/// @brief Dynamic wrapper for `Ordinal #52` (ord=52 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B | fwd=KERNEL32.CreateFileW).
using TFnOrdinal_52 = HANDLE(CBNT_WINAPI*)(const wchar_t* fileName, std::uint32_t dwDesiredAccess, std::uint32_t dwShareMode, void* securityAttributes, std::uint32_t dwCreationDisposition, std::uint32_t dwFlagsAndAttributes, HANDLE hTemplateFile);
[[nodiscard]] inline std::expected<TFnOrdinal_52, LoadError> ResolveOrdinal_52() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_52>(s_cache, ModuleName, 52U);
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOrdinal_52(const wchar_t* fileName, std::uint32_t dwDesiredAccess, std::uint32_t dwShareMode, void* securityAttributes, std::uint32_t dwCreationDisposition, std::uint32_t dwFlagsAndAttributes, HANDLE hTemplateFile) noexcept
{
    const auto fn = ResolveOrdinal_52();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, dwDesiredAccess, dwShareMode, securityAttributes, dwCreationDisposition, dwFlagsAndAttributes, hTemplateFile);
}
/// @brief Dynamic wrapper for `Ordinal #53` (ord=53 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=GDI32.CreateFontIndirectW).
using TFnOrdinal_53 = HFONT(CBNT_WINAPI*)(const void* logFont);
[[nodiscard]] inline std::expected<TFnOrdinal_53, LoadError> ResolveOrdinal_53() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_53>(s_cache, ModuleName, 53U);
}
[[nodiscard]] inline std::expected<HFONT, LoadError> InvokeOrdinal_53(const void* logFont) noexcept
{
    const auto fn = ResolveOrdinal_53();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(logFont);
}
/// @brief Dynamic wrapper for `Ordinal #54` (ord=54 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=GDI32.CreateICW).
using TFnOrdinal_54 = HDC(CBNT_WINAPI*)(const wchar_t* pszDriver, const wchar_t* pszDevice, const wchar_t* pszPort, const void* pdm);
[[nodiscard]] inline std::expected<TFnOrdinal_54, LoadError> ResolveOrdinal_54() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_54>(s_cache, ModuleName, 54U);
}
[[nodiscard]] inline std::expected<HDC, LoadError> InvokeOrdinal_54(const wchar_t* pszDriver, const wchar_t* pszDevice, const wchar_t* pszPort, const void* pdm) noexcept
{
    const auto fn = ResolveOrdinal_54();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDriver, pszDevice, pszPort, pdm);
}
/// @brief Dynamic wrapper for `Ordinal #55` (ord=55 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=48B | fwd=USER32.CreateWindowExW).
using TFnOrdinal_55 = HWND(CBNT_WINAPI*)(std::uint32_t dwExStyle, const wchar_t* className, const wchar_t* windowName, std::uint32_t dwStyle, std::int32_t x, std::int32_t y, std::int32_t nWidth, std::int32_t nHeight, HWND hWndParent, HMENU hMenu, HINSTANCE hInstance, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_55, LoadError> ResolveOrdinal_55() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_55>(s_cache, ModuleName, 55U);
}
[[nodiscard]] inline std::expected<HWND, LoadError> InvokeOrdinal_55(std::uint32_t dwExStyle, const wchar_t* className, const wchar_t* windowName, std::uint32_t dwStyle, std::int32_t x, std::int32_t y, std::int32_t nWidth, std::int32_t nHeight, HWND hWndParent, HMENU hMenu, HINSTANCE hInstance, void* context) noexcept
{
    const auto fn = ResolveOrdinal_55();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwExStyle, className, windowName, dwStyle, x, y, nWidth, nHeight, hWndParent, hMenu, hInstance, context);
}
/// @brief Dynamic wrapper for `Ordinal #56` (ord=56 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B | fwd=USER32.DefWindowProcW).
using TFnOrdinal_56 = std::intptr_t(CBNT_WINAPI*)(HWND hWnd, std::uint32_t msg, std::uintptr_t wParam, std::intptr_t lParam);
[[nodiscard]] inline std::expected<TFnOrdinal_56, LoadError> ResolveOrdinal_56() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_56>(s_cache, ModuleName, 56U);
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeOrdinal_56(HWND hWnd, std::uint32_t msg, std::uintptr_t wParam, std::intptr_t lParam) noexcept
{
    const auto fn = ResolveOrdinal_56();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, msg, wParam, lParam);
}
/// @brief Dynamic wrapper for `Ordinal #57` (ord=57 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=KERNEL32.DeleteFileW).
using TFnOrdinal_57 = std::int32_t(CBNT_WINAPI*)(const wchar_t* fileName);
[[nodiscard]] inline std::expected<TFnOrdinal_57, LoadError> ResolveOrdinal_57() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_57>(s_cache, ModuleName, 57U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_57(const wchar_t* fileName) noexcept
{
    const auto fn = ResolveOrdinal_57();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName);
}
/// @brief Dynamic wrapper for `Ordinal #58` (ord=58 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=USER32.DialogBoxIndirectParamW).
using TFnOrdinal_58 = std::intptr_t(CBNT_WINAPI*)(HINSTANCE hInstance, const void* hDialogTemplate, HWND hWndParent, void* dialogFunc, std::intptr_t dwInitParam);
[[nodiscard]] inline std::expected<TFnOrdinal_58, LoadError> ResolveOrdinal_58() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_58>(s_cache, ModuleName, 58U);
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeOrdinal_58(HINSTANCE hInstance, const void* hDialogTemplate, HWND hWndParent, void* dialogFunc, std::intptr_t dwInitParam) noexcept
{
    const auto fn = ResolveOrdinal_58();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInstance, hDialogTemplate, hWndParent, dialogFunc, dwInitParam);
}
/// @brief Dynamic wrapper for `Ordinal #59` (ord=59 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=USER32.DialogBoxParamW).
using TFnOrdinal_59 = std::intptr_t(CBNT_WINAPI*)(HINSTANCE hInstance, const wchar_t* templateName, HWND hWndParent, void* dialogFunc, std::intptr_t dwInitParam);
[[nodiscard]] inline std::expected<TFnOrdinal_59, LoadError> ResolveOrdinal_59() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_59>(s_cache, ModuleName, 59U);
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeOrdinal_59(HINSTANCE hInstance, const wchar_t* templateName, HWND hWndParent, void* dialogFunc, std::intptr_t dwInitParam) noexcept
{
    const auto fn = ResolveOrdinal_59();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInstance, templateName, hWndParent, dialogFunc, dwInitParam);
}
/// @brief Dynamic wrapper for `Ordinal #60` (ord=60 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=USER32.DispatchMessageW).
using TFnOrdinal_60 = std::intptr_t(CBNT_WINAPI*)(const void* msg);
[[nodiscard]] inline std::expected<TFnOrdinal_60, LoadError> ResolveOrdinal_60() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_60>(s_cache, ModuleName, 60U);
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeOrdinal_60(const void* msg) noexcept
{
    const auto fn = ResolveOrdinal_60();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(msg);
}
/// @brief Dynamic wrapper for `Ordinal #61` (ord=61 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B | fwd=USER32.DrawTextW).
using TFnOrdinal_61 = std::int32_t(CBNT_WINAPI*)(HDC hdc, const wchar_t* text, std::int32_t cchText, void* rect, std::uint32_t format);
[[nodiscard]] inline std::expected<TFnOrdinal_61, LoadError> ResolveOrdinal_61() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_61>(s_cache, ModuleName, 61U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_61(HDC hdc, const wchar_t* text, std::int32_t cchText, void* rect, std::uint32_t format) noexcept
{
    const auto fn = ResolveOrdinal_61();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, text, cchText, rect, format);
}
/// @brief Dynamic wrapper for `Ordinal #62` (ord=62 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=GDI32.EnumFontFamiliesW).
using TFnOrdinal_62 = std::int32_t(CBNT_WINAPI*)(HDC hdc, const wchar_t* logfont, void* proc, std::intptr_t lParam);
[[nodiscard]] inline std::expected<TFnOrdinal_62, LoadError> ResolveOrdinal_62() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_62>(s_cache, ModuleName, 62U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_62(HDC hdc, const wchar_t* logfont, void* proc, std::intptr_t lParam) noexcept
{
    const auto fn = ResolveOrdinal_62();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, logfont, proc, lParam);
}
/// @brief Dynamic wrapper for `Ordinal #63` (ord=63 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=GDI32.EnumFontFamiliesExW).
using TFnOrdinal_63 = std::int32_t(CBNT_WINAPI*)(HDC hdc, void* logfont, void* proc, std::intptr_t lParam, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnOrdinal_63, LoadError> ResolveOrdinal_63() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_63>(s_cache, ModuleName, 63U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_63(HDC hdc, void* logfont, void* proc, std::intptr_t lParam, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveOrdinal_63();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, logfont, proc, lParam, dwFlags);
}
/// @brief Dynamic wrapper for `Ordinal #64` (ord=64 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=KERNEL32.EnumResourceNamesW).
using TFnOrdinal_64 = std::int32_t(CBNT_WINAPI*)(HMODULE hModule, const wchar_t* type, void* enumFunc, std::intptr_t lParam);
[[nodiscard]] inline std::expected<TFnOrdinal_64, LoadError> ResolveOrdinal_64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_64>(s_cache, ModuleName, 64U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_64(HMODULE hModule, const wchar_t* type, void* enumFunc, std::intptr_t lParam) noexcept
{
    const auto fn = ResolveOrdinal_64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hModule, type, enumFunc, lParam);
}
/// @brief Dynamic wrapper for `Ordinal #65` (ord=65 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=KERNEL32.FindFirstFileW).
using TFnOrdinal_65 = HANDLE(CBNT_WINAPI*)(const wchar_t* fileName, void* findFileData);
[[nodiscard]] inline std::expected<TFnOrdinal_65, LoadError> ResolveOrdinal_65() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_65>(s_cache, ModuleName, 65U);
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOrdinal_65(const wchar_t* fileName, void* findFileData) noexcept
{
    const auto fn = ResolveOrdinal_65();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, findFileData);
}
/// @brief Dynamic wrapper for `Ordinal #66` (ord=66 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=KERNEL32.FindResourceW).
using TFnOrdinal_66 = HRSRC(CBNT_WINAPI*)(HMODULE hModule, const wchar_t* name, const wchar_t* type);
[[nodiscard]] inline std::expected<TFnOrdinal_66, LoadError> ResolveOrdinal_66() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_66>(s_cache, ModuleName, 66U);
}
[[nodiscard]] inline std::expected<HRSRC, LoadError> InvokeOrdinal_66(HMODULE hModule, const wchar_t* name, const wchar_t* type) noexcept
{
    const auto fn = ResolveOrdinal_66();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hModule, name, type);
}
/// @brief Dynamic wrapper for `Ordinal #67` (ord=67 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.FindWindowW).
using TFnOrdinal_67 = HWND(CBNT_WINAPI*)(const wchar_t* className, const wchar_t* windowName);
[[nodiscard]] inline std::expected<TFnOrdinal_67, LoadError> ResolveOrdinal_67() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_67>(s_cache, ModuleName, 67U);
}
[[nodiscard]] inline std::expected<HWND, LoadError> InvokeOrdinal_67(const wchar_t* className, const wchar_t* windowName) noexcept
{
    const auto fn = ResolveOrdinal_67();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(className, windowName);
}
/// @brief Dynamic wrapper for `Ordinal #68` (ord=68 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B | fwd=KERNEL32.FormatMessageW).
using TFnOrdinal_68 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dwFlags, const void* source, std::uint32_t dwMessageId, std::uint32_t dwLanguageId, wchar_t* buffer, std::uint32_t nSize, void* arguments);
[[nodiscard]] inline std::expected<TFnOrdinal_68, LoadError> ResolveOrdinal_68() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_68>(s_cache, ModuleName, 68U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_68(std::uint32_t dwFlags, const void* source, std::uint32_t dwMessageId, std::uint32_t dwLanguageId, wchar_t* buffer, std::uint32_t nSize, void* arguments) noexcept
{
    const auto fn = ResolveOrdinal_68();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwFlags, source, dwMessageId, dwLanguageId, buffer, nSize, arguments);
}
/// @brief Dynamic wrapper for `Ordinal #69` (ord=69 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=USER32.GetClassInfoW).
using TFnOrdinal_69 = std::int32_t(CBNT_WINAPI*)(HINSTANCE hInstance, const wchar_t* className, void* wndClass);
[[nodiscard]] inline std::expected<TFnOrdinal_69, LoadError> ResolveOrdinal_69() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_69>(s_cache, ModuleName, 69U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_69(HINSTANCE hInstance, const wchar_t* className, void* wndClass) noexcept
{
    const auto fn = ResolveOrdinal_69();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInstance, className, wndClass);
}
/// @brief Dynamic wrapper for `Ordinal #70` (ord=70 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.GetClassLongW).
using TFnOrdinal_70 = std::uint32_t(CBNT_WINAPI*)(HWND hWnd, std::int32_t nIndex);
[[nodiscard]] inline std::expected<TFnOrdinal_70, LoadError> ResolveOrdinal_70() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_70>(s_cache, ModuleName, 70U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_70(HWND hWnd, std::int32_t nIndex) noexcept
{
    const auto fn = ResolveOrdinal_70();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, nIndex);
}
/// @brief Dynamic wrapper for `Ordinal #71` (ord=71 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=USER32.GetClassNameW).
using TFnOrdinal_71 = std::int32_t(CBNT_WINAPI*)(HWND hWnd, wchar_t* className, std::int32_t nMaxCount);
[[nodiscard]] inline std::expected<TFnOrdinal_71, LoadError> ResolveOrdinal_71() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_71>(s_cache, ModuleName, 71U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_71(HWND hWnd, wchar_t* className, std::int32_t nMaxCount) noexcept
{
    const auto fn = ResolveOrdinal_71();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, className, nMaxCount);
}
/// @brief Dynamic wrapper for `Ordinal #72` (ord=72 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=USER32.GetClipboardFormatNameW).
using TFnOrdinal_72 = std::int32_t(CBNT_WINAPI*)(std::uint32_t format, wchar_t* formatName, std::int32_t cchMaxCount);
[[nodiscard]] inline std::expected<TFnOrdinal_72, LoadError> ResolveOrdinal_72() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_72>(s_cache, ModuleName, 72U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_72(std::uint32_t format, wchar_t* formatName, std::int32_t cchMaxCount) noexcept
{
    const auto fn = ResolveOrdinal_72();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(format, formatName, cchMaxCount);
}
/// @brief Dynamic wrapper for `Ordinal #73` (ord=73 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=KERNEL32.GetCurrentDirectoryW).
using TFnOrdinal_73 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t nBufferLength, wchar_t* buffer);
[[nodiscard]] inline std::expected<TFnOrdinal_73, LoadError> ResolveOrdinal_73() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_73>(s_cache, ModuleName, 73U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_73(std::uint32_t nBufferLength, wchar_t* buffer) noexcept
{
    const auto fn = ResolveOrdinal_73();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nBufferLength, buffer);
}
/// @brief Dynamic wrapper for `Ordinal #74` (ord=74 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.GetDlgItemTextW).
using TFnOrdinal_74 = std::uint32_t(CBNT_WINAPI*)(HWND hDlg, std::int32_t nIDDlgItem, wchar_t* string, std::int32_t cchMax);
[[nodiscard]] inline std::expected<TFnOrdinal_74, LoadError> ResolveOrdinal_74() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_74>(s_cache, ModuleName, 74U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_74(HWND hDlg, std::int32_t nIDDlgItem, wchar_t* string, std::int32_t cchMax) noexcept
{
    const auto fn = ResolveOrdinal_74();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDlg, nIDDlgItem, string, cchMax);
}
/// @brief Dynamic wrapper for `Ordinal #75` (ord=75 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=KERNEL32.GetFileAttributesW).
using TFnOrdinal_75 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* fileName);
[[nodiscard]] inline std::expected<TFnOrdinal_75, LoadError> ResolveOrdinal_75() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_75>(s_cache, ModuleName, 75U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_75(const wchar_t* fileName) noexcept
{
    const auto fn = ResolveOrdinal_75();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName);
}
/// @brief Dynamic wrapper for `Ordinal #76` (ord=76 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=KERNEL32.GetFullPathNameW).
using TFnOrdinal_76 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* fileName, std::uint32_t nBufferLength, wchar_t* buffer, void* filePart);
[[nodiscard]] inline std::expected<TFnOrdinal_76, LoadError> ResolveOrdinal_76() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_76>(s_cache, ModuleName, 76U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_76(const wchar_t* fileName, std::uint32_t nBufferLength, wchar_t* buffer, void* filePart) noexcept
{
    const auto fn = ResolveOrdinal_76();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, nBufferLength, buffer, filePart);
}
/// @brief Dynamic wrapper for `Ordinal #77` (ord=77 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=KERNEL32.GetLocaleInfoW).
using TFnOrdinal_77 = std::int32_t(CBNT_WINAPI*)(std::uint32_t locale, std::uint32_t LCType, wchar_t* LCData, std::int32_t cchData);
[[nodiscard]] inline std::expected<TFnOrdinal_77, LoadError> ResolveOrdinal_77() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_77>(s_cache, ModuleName, 77U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_77(std::uint32_t locale, std::uint32_t LCType, wchar_t* LCData, std::int32_t cchData) noexcept
{
    const auto fn = ResolveOrdinal_77();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(locale, LCType, LCData, cchData);
}
/// @brief Dynamic wrapper for `Ordinal #78` (ord=78 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=USER32.GetMenuStringW).
using TFnOrdinal_78 = std::int32_t(CBNT_WINAPI*)(HMENU hMenu, std::uint32_t uIDItem, wchar_t* string, std::int32_t cchMax, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_78, LoadError> ResolveOrdinal_78() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_78>(s_cache, ModuleName, 78U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_78(HMENU hMenu, std::uint32_t uIDItem, wchar_t* string, std::int32_t cchMax, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_78();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMenu, uIDItem, string, cchMax, flags);
}
/// @brief Dynamic wrapper for `Ordinal #79` (ord=79 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.GetMessageW).
using TFnOrdinal_79 = std::int32_t(CBNT_WINAPI*)(void* msg, HWND hWnd, std::uint32_t wMsgFilterMin, std::uint32_t wMsgFilterMax);
[[nodiscard]] inline std::expected<TFnOrdinal_79, LoadError> ResolveOrdinal_79() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_79>(s_cache, ModuleName, 79U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_79(void* msg, HWND hWnd, std::uint32_t wMsgFilterMin, std::uint32_t wMsgFilterMax) noexcept
{
    const auto fn = ResolveOrdinal_79();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(msg, hWnd, wMsgFilterMin, wMsgFilterMax);
}
/// @brief Dynamic wrapper for `Ordinal #80` (ord=80 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=KERNEL32.GetModuleFileNameW).
using TFnOrdinal_80 = std::uint32_t(CBNT_WINAPI*)(HMODULE hModule, wchar_t* filename, std::uint32_t nSize);
[[nodiscard]] inline std::expected<TFnOrdinal_80, LoadError> ResolveOrdinal_80() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_80>(s_cache, ModuleName, 80U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_80(HMODULE hModule, wchar_t* filename, std::uint32_t nSize) noexcept
{
    const auto fn = ResolveOrdinal_80();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hModule, filename, nSize);
}
/// @brief Dynamic wrapper for `Ordinal #81` (ord=81 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=KERNEL32.GetSystemDirectoryW).
using TFnOrdinal_81 = std::uint32_t(CBNT_WINAPI*)(wchar_t* buffer, std::uint32_t uSize);
[[nodiscard]] inline std::expected<TFnOrdinal_81, LoadError> ResolveOrdinal_81() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_81>(s_cache, ModuleName, 81U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_81(wchar_t* buffer, std::uint32_t uSize) noexcept
{
    const auto fn = ResolveOrdinal_81();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, uSize);
}
/// @brief Dynamic wrapper for `Ordinal #82` (ord=82 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=KERNEL32.SearchPathW).
using TFnOrdinal_82 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* path, const wchar_t* fileName, const wchar_t* extension, std::uint32_t nBufferLength, wchar_t* buffer, void* filePart);
[[nodiscard]] inline std::expected<TFnOrdinal_82, LoadError> ResolveOrdinal_82() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_82>(s_cache, ModuleName, 82U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_82(const wchar_t* path, const wchar_t* fileName, const wchar_t* extension, std::uint32_t nBufferLength, wchar_t* buffer, void* filePart) noexcept
{
    const auto fn = ResolveOrdinal_82();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(path, fileName, extension, nBufferLength, buffer, filePart);
}
/// @brief Dynamic wrapper for `Ordinal #83` (ord=83 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=KERNEL32.GetModuleHandleW).
using TFnOrdinal_83 = HMODULE(CBNT_WINAPI*)(const wchar_t* moduleName);
[[nodiscard]] inline std::expected<TFnOrdinal_83, LoadError> ResolveOrdinal_83() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_83>(s_cache, ModuleName, 83U);
}
[[nodiscard]] inline std::expected<HMODULE, LoadError> InvokeOrdinal_83(const wchar_t* moduleName) noexcept
{
    const auto fn = ResolveOrdinal_83();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(moduleName);
}
/// @brief Dynamic wrapper for `Ordinal #84` (ord=84 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=GDI32.GetObjectW).
using TFnOrdinal_84 = std::int32_t(CBNT_WINAPI*)(HANDLE h, std::int32_t c, void* pv);
[[nodiscard]] inline std::expected<TFnOrdinal_84, LoadError> ResolveOrdinal_84() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_84>(s_cache, ModuleName, 84U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_84(HANDLE h, std::int32_t c, void* pv) noexcept
{
    const auto fn = ResolveOrdinal_84();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(h, c, pv);
}
/// @brief Dynamic wrapper for `Ordinal #85` (ord=85 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=KERNEL32.GetPrivateProfileIntW).
using TFnOrdinal_85 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* appName, const wchar_t* keyName, std::int32_t nDefault, const wchar_t* fileName);
[[nodiscard]] inline std::expected<TFnOrdinal_85, LoadError> ResolveOrdinal_85() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_85>(s_cache, ModuleName, 85U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_85(const wchar_t* appName, const wchar_t* keyName, std::int32_t nDefault, const wchar_t* fileName) noexcept
{
    const auto fn = ResolveOrdinal_85();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(appName, keyName, nDefault, fileName);
}
/// @brief Dynamic wrapper for `Ordinal #86` (ord=86 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=KERNEL32.GetProfileStringW).
using TFnOrdinal_86 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* appName, const wchar_t* keyName, const wchar_t* wideText, wchar_t* returnedString, std::uint32_t nSize);
[[nodiscard]] inline std::expected<TFnOrdinal_86, LoadError> ResolveOrdinal_86() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_86>(s_cache, ModuleName, 86U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_86(const wchar_t* appName, const wchar_t* keyName, const wchar_t* wideText, wchar_t* returnedString, std::uint32_t nSize) noexcept
{
    const auto fn = ResolveOrdinal_86();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(appName, keyName, wideText, returnedString, nSize);
}
/// @brief Dynamic wrapper for `Ordinal #87` (ord=87 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.GetPropW).
using TFnOrdinal_87 = HANDLE(CBNT_WINAPI*)(HWND hWnd, const wchar_t* string);
[[nodiscard]] inline std::expected<TFnOrdinal_87, LoadError> ResolveOrdinal_87() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_87>(s_cache, ModuleName, 87U);
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOrdinal_87(HWND hWnd, const wchar_t* string) noexcept
{
    const auto fn = ResolveOrdinal_87();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, string);
}
/// @brief Dynamic wrapper for `Ordinal #88` (ord=88 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=KERNEL32.GetStringTypeExW).
using TFnOrdinal_88 = std::int32_t(CBNT_WINAPI*)(std::uint32_t locale, std::uint32_t dwInfoType, const wchar_t* srcStr, std::int32_t cchSrc, std::uint16_t* charType);
[[nodiscard]] inline std::expected<TFnOrdinal_88, LoadError> ResolveOrdinal_88() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_88>(s_cache, ModuleName, 88U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_88(std::uint32_t locale, std::uint32_t dwInfoType, const wchar_t* srcStr, std::int32_t cchSrc, std::uint16_t* charType) noexcept
{
    const auto fn = ResolveOrdinal_88();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(locale, dwInfoType, srcStr, cchSrc, charType);
}
/// @brief Dynamic wrapper for `Ordinal #89` (ord=89 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=KERNEL32.GetTempFileNameW).
using TFnOrdinal_89 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pathName, const wchar_t* prefixString, std::uint32_t uUnique, wchar_t* tempFileName);
[[nodiscard]] inline std::expected<TFnOrdinal_89, LoadError> ResolveOrdinal_89() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_89>(s_cache, ModuleName, 89U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_89(const wchar_t* pathName, const wchar_t* prefixString, std::uint32_t uUnique, wchar_t* tempFileName) noexcept
{
    const auto fn = ResolveOrdinal_89();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pathName, prefixString, uUnique, tempFileName);
}
/// @brief Dynamic wrapper for `Ordinal #90` (ord=90 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=KERNEL32.GetTempPathW).
using TFnOrdinal_90 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t nBufferLength, wchar_t* buffer);
[[nodiscard]] inline std::expected<TFnOrdinal_90, LoadError> ResolveOrdinal_90() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_90>(s_cache, ModuleName, 90U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_90(std::uint32_t nBufferLength, wchar_t* buffer) noexcept
{
    const auto fn = ResolveOrdinal_90();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nBufferLength, buffer);
}
/// @brief Dynamic wrapper for `Ordinal #91` (ord=91 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=GDI32.GetTextExtentPoint32W).
using TFnOrdinal_91 = std::int32_t(CBNT_WINAPI*)(HDC hdc, const wchar_t* string, std::int32_t c, void* psizl);
[[nodiscard]] inline std::expected<TFnOrdinal_91, LoadError> ResolveOrdinal_91() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_91>(s_cache, ModuleName, 91U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_91(HDC hdc, const wchar_t* string, std::int32_t c, void* psizl) noexcept
{
    const auto fn = ResolveOrdinal_91();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, string, c, psizl);
}
/// @brief Dynamic wrapper for `Ordinal #92` (ord=92 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=GDI32.GetTextFaceW).
using TFnOrdinal_92 = std::int32_t(CBNT_WINAPI*)(HDC hdc, std::int32_t c, wchar_t* name);
[[nodiscard]] inline std::expected<TFnOrdinal_92, LoadError> ResolveOrdinal_92() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_92>(s_cache, ModuleName, 92U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_92(HDC hdc, std::int32_t c, wchar_t* name) noexcept
{
    const auto fn = ResolveOrdinal_92();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, c, name);
}
/// @brief Dynamic wrapper for `Ordinal #93` (ord=93 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=GDI32.GetTextMetricsW).
using TFnOrdinal_93 = std::int32_t(CBNT_WINAPI*)(HDC hdc, void* textMetric);
[[nodiscard]] inline std::expected<TFnOrdinal_93, LoadError> ResolveOrdinal_93() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_93>(s_cache, ModuleName, 93U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_93(HDC hdc, void* textMetric) noexcept
{
    const auto fn = ResolveOrdinal_93();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, textMetric);
}
/// @brief Dynamic wrapper for `Ordinal #94` (ord=94 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.GetWindowLongW).
using TFnOrdinal_94 = std::int32_t(CBNT_WINAPI*)(HWND hWnd, std::int32_t nIndex);
[[nodiscard]] inline std::expected<TFnOrdinal_94, LoadError> ResolveOrdinal_94() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_94>(s_cache, ModuleName, 94U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_94(HWND hWnd, std::int32_t nIndex) noexcept
{
    const auto fn = ResolveOrdinal_94();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, nIndex);
}
/// @brief Dynamic wrapper for `Ordinal #95` (ord=95 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=USER32.GetWindowTextW).
using TFnOrdinal_95 = std::int32_t(CBNT_WINAPI*)(HWND hWnd, wchar_t* string, std::int32_t nMaxCount);
[[nodiscard]] inline std::expected<TFnOrdinal_95, LoadError> ResolveOrdinal_95() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_95>(s_cache, ModuleName, 95U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_95(HWND hWnd, wchar_t* string, std::int32_t nMaxCount) noexcept
{
    const auto fn = ResolveOrdinal_95();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, string, nMaxCount);
}
/// @brief Dynamic wrapper for `Ordinal #96` (ord=96 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=USER32.GetWindowTextLengthW).
using TFnOrdinal_96 = std::int32_t(CBNT_WINAPI*)(HWND hWnd);
[[nodiscard]] inline std::expected<TFnOrdinal_96, LoadError> ResolveOrdinal_96() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_96>(s_cache, ModuleName, 96U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_96(HWND hWnd) noexcept
{
    const auto fn = ResolveOrdinal_96();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd);
}
/// @brief Dynamic wrapper for `Ordinal #97` (ord=97 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=KERNEL32.GetWindowsDirectoryW).
using TFnOrdinal_97 = std::uint32_t(CBNT_WINAPI*)(wchar_t* buffer, std::uint32_t uSize);
[[nodiscard]] inline std::expected<TFnOrdinal_97, LoadError> ResolveOrdinal_97() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_97>(s_cache, ModuleName, 97U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_97(wchar_t* buffer, std::uint32_t uSize) noexcept
{
    const auto fn = ResolveOrdinal_97();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, uSize);
}
/// @brief Dynamic wrapper for `Ordinal #98` (ord=98 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=USER32.InsertMenuW).
using TFnOrdinal_98 = std::int32_t(CBNT_WINAPI*)(HMENU hMenu, std::uint32_t uPosition, std::uint32_t uFlags, std::uintptr_t uIDNewItem, const wchar_t* newItem);
[[nodiscard]] inline std::expected<TFnOrdinal_98, LoadError> ResolveOrdinal_98() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_98>(s_cache, ModuleName, 98U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_98(HMENU hMenu, std::uint32_t uPosition, std::uint32_t uFlags, std::uintptr_t uIDNewItem, const wchar_t* newItem) noexcept
{
    const auto fn = ResolveOrdinal_98();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMenu, uPosition, uFlags, uIDNewItem, newItem);
}
/// @brief Dynamic wrapper for `Ordinal #99` (ord=99 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.IsDialogMessageW).
using TFnOrdinal_99 = std::int32_t(CBNT_WINAPI*)(HWND hDlg, void* msg);
[[nodiscard]] inline std::expected<TFnOrdinal_99, LoadError> ResolveOrdinal_99() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_99>(s_cache, ModuleName, 99U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_99(HWND hDlg, void* msg) noexcept
{
    const auto fn = ResolveOrdinal_99();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDlg, msg);
}
/// @brief Dynamic wrapper for `Ordinal #100` (ord=100 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.LoadAcceleratorsW).
using TFnOrdinal_100 = HACCEL(CBNT_WINAPI*)(HINSTANCE hInstance, const wchar_t* tableName);
[[nodiscard]] inline std::expected<TFnOrdinal_100, LoadError> ResolveOrdinal_100() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_100>(s_cache, ModuleName, 100U);
}
[[nodiscard]] inline std::expected<HACCEL, LoadError> InvokeOrdinal_100(HINSTANCE hInstance, const wchar_t* tableName) noexcept
{
    const auto fn = ResolveOrdinal_100();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInstance, tableName);
}
/// @brief Dynamic wrapper for `Ordinal #101` (ord=101 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.LoadBitmapW).
using TFnOrdinal_101 = HBITMAP(CBNT_WINAPI*)(HINSTANCE hInstance, const wchar_t* bitmapName);
[[nodiscard]] inline std::expected<TFnOrdinal_101, LoadError> ResolveOrdinal_101() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_101>(s_cache, ModuleName, 101U);
}
[[nodiscard]] inline std::expected<HBITMAP, LoadError> InvokeOrdinal_101(HINSTANCE hInstance, const wchar_t* bitmapName) noexcept
{
    const auto fn = ResolveOrdinal_101();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInstance, bitmapName);
}
/// @brief Dynamic wrapper for `Ordinal #102` (ord=102 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.LoadCursorW).
using TFnOrdinal_102 = HCURSOR(CBNT_WINAPI*)(HINSTANCE hInstance, const wchar_t* cursorName);
[[nodiscard]] inline std::expected<TFnOrdinal_102, LoadError> ResolveOrdinal_102() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_102>(s_cache, ModuleName, 102U);
}
[[nodiscard]] inline std::expected<HCURSOR, LoadError> InvokeOrdinal_102(HINSTANCE hInstance, const wchar_t* cursorName) noexcept
{
    const auto fn = ResolveOrdinal_102();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInstance, cursorName);
}
/// @brief Dynamic wrapper for `Ordinal #103` (ord=103 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.LoadIconW).
using TFnOrdinal_103 = HICON(CBNT_WINAPI*)(HINSTANCE hInstance, const wchar_t* iconName);
[[nodiscard]] inline std::expected<TFnOrdinal_103, LoadError> ResolveOrdinal_103() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_103>(s_cache, ModuleName, 103U);
}
[[nodiscard]] inline std::expected<HICON, LoadError> InvokeOrdinal_103(HINSTANCE hInstance, const wchar_t* iconName) noexcept
{
    const auto fn = ResolveOrdinal_103();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInstance, iconName);
}
/// @brief Dynamic wrapper for `Ordinal #104` (ord=104 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=USER32.LoadImageW).
using TFnOrdinal_104 = HANDLE(CBNT_WINAPI*)(HINSTANCE hInst, const wchar_t* name, std::uint32_t type, std::int32_t cx, std::int32_t cy, std::uint32_t fuLoad);
[[nodiscard]] inline std::expected<TFnOrdinal_104, LoadError> ResolveOrdinal_104() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_104>(s_cache, ModuleName, 104U);
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOrdinal_104(HINSTANCE hInst, const wchar_t* name, std::uint32_t type, std::int32_t cx, std::int32_t cy, std::uint32_t fuLoad) noexcept
{
    const auto fn = ResolveOrdinal_104();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInst, name, type, cx, cy, fuLoad);
}
/// @brief Dynamic wrapper for `Ordinal #105` (ord=105 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=KERNEL32.LoadLibraryExW).
using TFnOrdinal_105 = HMODULE(CBNT_WINAPI*)(const wchar_t* libFileName, HANDLE hFile, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnOrdinal_105, LoadError> ResolveOrdinal_105() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_105>(s_cache, ModuleName, 105U);
}
[[nodiscard]] inline std::expected<HMODULE, LoadError> InvokeOrdinal_105(const wchar_t* libFileName, HANDLE hFile, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveOrdinal_105();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(libFileName, hFile, dwFlags);
}
/// @brief Dynamic wrapper for `Ordinal #106` (ord=106 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.LoadMenuW).
using TFnOrdinal_106 = HMENU(CBNT_WINAPI*)(HINSTANCE hInstance, const wchar_t* menuName);
[[nodiscard]] inline std::expected<TFnOrdinal_106, LoadError> ResolveOrdinal_106() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_106>(s_cache, ModuleName, 106U);
}
[[nodiscard]] inline std::expected<HMENU, LoadError> InvokeOrdinal_106(HINSTANCE hInstance, const wchar_t* menuName) noexcept
{
    const auto fn = ResolveOrdinal_106();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInstance, menuName);
}
/// @brief Dynamic wrapper for `Ordinal #107` (ord=107 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.LoadStringW).
using TFnOrdinal_107 = std::int32_t(CBNT_WINAPI*)(HINSTANCE hInstance, std::uint32_t uID, wchar_t* buffer, std::int32_t cchBufferMax);
[[nodiscard]] inline std::expected<TFnOrdinal_107, LoadError> ResolveOrdinal_107() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_107>(s_cache, ModuleName, 107U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_107(HINSTANCE hInstance, std::uint32_t uID, wchar_t* buffer, std::int32_t cchBufferMax) noexcept
{
    const auto fn = ResolveOrdinal_107();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInstance, uID, buffer, cchBufferMax);
}
/// @brief Dynamic wrapper for `Ordinal #108` (ord=108 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=USER32.MessageBoxIndirectW).
using TFnOrdinal_108 = std::int32_t(CBNT_WINAPI*)(const void* mbp);
[[nodiscard]] inline std::expected<TFnOrdinal_108, LoadError> ResolveOrdinal_108() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_108>(s_cache, ModuleName, 108U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_108(const void* mbp) noexcept
{
    const auto fn = ResolveOrdinal_108();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mbp);
}
/// @brief Dynamic wrapper for `Ordinal #109` (ord=109 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=USER32.ModifyMenuW).
using TFnOrdinal_109 = std::int32_t(CBNT_WINAPI*)(HMENU hMnu, std::uint32_t uPosition, std::uint32_t uFlags, std::uintptr_t uIDNewItem, const wchar_t* newItem);
[[nodiscard]] inline std::expected<TFnOrdinal_109, LoadError> ResolveOrdinal_109() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_109>(s_cache, ModuleName, 109U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_109(HMENU hMnu, std::uint32_t uPosition, std::uint32_t uFlags, std::uintptr_t uIDNewItem, const wchar_t* newItem) noexcept
{
    const auto fn = ResolveOrdinal_109();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMnu, uPosition, uFlags, uIDNewItem, newItem);
}
/// @brief Dynamic wrapper for `Ordinal #110` (ord=110 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=GDI32.GetCharWidth32W).
using TFnOrdinal_110 = std::int32_t(CBNT_WINAPI*)(HDC hdc, std::uint32_t iFirst, std::uint32_t iLast, std::int32_t* buffer);
[[nodiscard]] inline std::expected<TFnOrdinal_110, LoadError> ResolveOrdinal_110() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_110>(s_cache, ModuleName, 110U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_110(HDC hdc, std::uint32_t iFirst, std::uint32_t iLast, std::int32_t* buffer) noexcept
{
    const auto fn = ResolveOrdinal_110();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, iFirst, iLast, buffer);
}
/// @brief Dynamic wrapper for `Ordinal #111` (ord=111 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=GDI32.GetCharacterPlacementW).
using TFnOrdinal_111 = std::uint32_t(CBNT_WINAPI*)(HDC hdc, const wchar_t* string, std::int32_t nCount, std::int32_t nMexExtent, void* results, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnOrdinal_111, LoadError> ResolveOrdinal_111() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_111>(s_cache, ModuleName, 111U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_111(HDC hdc, const wchar_t* string, std::int32_t nCount, std::int32_t nMexExtent, void* results, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveOrdinal_111();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, string, nCount, nMexExtent, results, dwFlags);
}
/// @brief Dynamic wrapper for `Ordinal #112` (ord=112 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=KERNEL32.CopyFileW).
using TFnOrdinal_112 = std::int32_t(CBNT_WINAPI*)(const wchar_t* existingFileName, const wchar_t* newFileName, std::int32_t bFailIfExists);
[[nodiscard]] inline std::expected<TFnOrdinal_112, LoadError> ResolveOrdinal_112() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_112>(s_cache, ModuleName, 112U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_112(const wchar_t* existingFileName, const wchar_t* newFileName, std::int32_t bFailIfExists) noexcept
{
    const auto fn = ResolveOrdinal_112();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(existingFileName, newFileName, bFailIfExists);
}
/// @brief Dynamic wrapper for `Ordinal #113` (ord=113 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=KERNEL32.MoveFileW).
using TFnOrdinal_113 = std::int32_t(CBNT_WINAPI*)(const wchar_t* existingFileName, const wchar_t* newFileName);
[[nodiscard]] inline std::expected<TFnOrdinal_113, LoadError> ResolveOrdinal_113() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_113>(s_cache, ModuleName, 113U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_113(const wchar_t* existingFileName, const wchar_t* newFileName) noexcept
{
    const auto fn = ResolveOrdinal_113();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(existingFileName, newFileName);
}
/// @brief Dynamic wrapper for `Ordinal #114` (ord=114 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=USER32.OemToCharW).
using TFnOrdinal_114 = std::int32_t(CBNT_WINAPI*)(const char* pSrc, wchar_t* pDst);
[[nodiscard]] inline std::expected<TFnOrdinal_114, LoadError> ResolveOrdinal_114() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_114>(s_cache, ModuleName, 114U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_114(const char* pSrc, wchar_t* pDst) noexcept
{
    const auto fn = ResolveOrdinal_114();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pSrc, pDst);
}
/// @brief Dynamic wrapper for `Ordinal #115` (ord=115 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=KERNEL32.OutputDebugStringW).
using TFnOrdinal_115 = void(CBNT_WINAPI*)(const wchar_t* outputString);
[[nodiscard]] inline std::expected<TFnOrdinal_115, LoadError> ResolveOrdinal_115() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_115>(s_cache, ModuleName, 115U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_115(const wchar_t* outputString) noexcept
{
    const auto fn = ResolveOrdinal_115();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outputString);
    return {};
}
/// @brief Dynamic wrapper for `Ordinal #116` (ord=116 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=USER32.PeekMessageW).
using TFnOrdinal_116 = std::int32_t(CBNT_WINAPI*)(void* msg, HWND hWnd, std::uint32_t wMsgFilterMin, std::uint32_t wMsgFilterMax, std::uint32_t wRemoveMsg);
[[nodiscard]] inline std::expected<TFnOrdinal_116, LoadError> ResolveOrdinal_116() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_116>(s_cache, ModuleName, 116U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_116(void* msg, HWND hWnd, std::uint32_t wMsgFilterMin, std::uint32_t wMsgFilterMax, std::uint32_t wRemoveMsg) noexcept
{
    const auto fn = ResolveOrdinal_116();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(msg, hWnd, wMsgFilterMin, wMsgFilterMax, wRemoveMsg);
}
/// @brief Dynamic wrapper for `Ordinal #117` (ord=117 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.PostMessageW).
using TFnOrdinal_117 = std::int32_t(CBNT_WINAPI*)(HWND hWnd, std::uint32_t msg, std::uintptr_t wParam, std::intptr_t lParam);
[[nodiscard]] inline std::expected<TFnOrdinal_117, LoadError> ResolveOrdinal_117() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_117>(s_cache, ModuleName, 117U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_117(HWND hWnd, std::uint32_t msg, std::uintptr_t wParam, std::intptr_t lParam) noexcept
{
    const auto fn = ResolveOrdinal_117();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, msg, wParam, lParam);
}
/// @brief Dynamic wrapper for `Ordinal #118` (ord=118 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.PostThreadMessageW).
using TFnOrdinal_118 = std::int32_t(CBNT_WINAPI*)(std::uint32_t idThread, std::uint32_t msg, std::uintptr_t wParam, std::intptr_t lParam);
[[nodiscard]] inline std::expected<TFnOrdinal_118, LoadError> ResolveOrdinal_118() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_118>(s_cache, ModuleName, 118U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_118(std::uint32_t idThread, std::uint32_t msg, std::uintptr_t wParam, std::intptr_t lParam) noexcept
{
    const auto fn = ResolveOrdinal_118();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(idThread, msg, wParam, lParam);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#448); intentionally absent from live runtime. (ord=119 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#448)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_119Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 119U);
}
/// @brief Exact-width types verified against SysWOW64 ret 36 & Build 26340 decomp (Rule-0). (ord=120 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=36B)
using TFnOrdinal_120 = std::int32_t(CBNT_WINAPI*)(HKEY key, const wchar_t* text, std::uint32_t flags, wchar_t* buffer, std::uint32_t flags2, std::uint32_t flags3, void* context, HKEY* outKey, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_120, LoadError> ResolveOrdinal_120() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_120>(s_cache, ModuleName, 120U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_120(HKEY key, const wchar_t* text, std::uint32_t flags, wchar_t* buffer, std::uint32_t flags2, std::uint32_t flags3, void* context, HKEY* outKey, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_120();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, text, flags, buffer, flags2, flags3, context, outKey, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=121 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_121 = std::int32_t(CBNT_WINAPI*)(HKEY key, const wchar_t* text);
[[nodiscard]] inline std::expected<TFnOrdinal_121, LoadError> ResolveOrdinal_121() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_121>(s_cache, ModuleName, 121U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_121(HKEY key, const wchar_t* text) noexcept
{
    const auto fn = ResolveOrdinal_121();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, text);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#449); intentionally absent from live runtime. (ord=122 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#449)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_122Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 122U);
}
/// @brief Cross-DLL semantic thunk matching RegEnumKeyExW (exact x86_bytes=32). (ord=123 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B)
using TFnOrdinal_123 = std::int32_t(CBNT_WINAPI*)(HKEY hKey, std::uint32_t dwIndex, wchar_t* name, std::uint32_t* name2, std::uint32_t* reserved, wchar_t* wideBuffer, std::uint32_t* outValue, void* lastWriteTime);
[[nodiscard]] inline std::expected<TFnOrdinal_123, LoadError> ResolveOrdinal_123() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_123>(s_cache, ModuleName, 123U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_123(HKEY hKey, std::uint32_t dwIndex, wchar_t* name, std::uint32_t* name2, std::uint32_t* reserved, wchar_t* wideBuffer, std::uint32_t* outValue, void* lastWriteTime) noexcept
{
    const auto fn = ResolveOrdinal_123();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, dwIndex, name, name2, reserved, wideBuffer, outValue, lastWriteTime);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=124 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_124 = std::int32_t(CBNT_WINAPI*)(HKEY key, const wchar_t* text, HKEY* outKey);
[[nodiscard]] inline std::expected<TFnOrdinal_124, LoadError> ResolveOrdinal_124() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_124>(s_cache, ModuleName, 124U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_124(HKEY key, const wchar_t* text, HKEY* outKey) noexcept
{
    const auto fn = ResolveOrdinal_124();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, text, outKey);
}
/// @brief Cross-DLL semantic thunk matching RegOpenKeyExW (exact x86_bytes=20). (ord=125 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_125 = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult);
[[nodiscard]] inline std::expected<TFnOrdinal_125, LoadError> ResolveOrdinal_125() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_125>(s_cache, ModuleName, 125U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_125(HKEY hKey, const wchar_t* subKey, std::uint32_t ulOptions, std::uint32_t samDesired, HKEY* phkResult) noexcept
{
    const auto fn = ResolveOrdinal_125();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, ulOptions, samDesired, phkResult);
}
/// @brief Exact-width types verified against SysWOW64 ret 48 & Build 26340 decomp (Rule-0). (ord=126 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=48B)
using TFnOrdinal_126 = std::int32_t(CBNT_WINAPI*)(HKEY key, wchar_t* buffer, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint32_t* outValue4, std::uint32_t* outValue5, std::uint32_t* outValue6, std::uint32_t* outValue7, std::uint32_t* outValue8, std::uint32_t* outValue9, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_126, LoadError> ResolveOrdinal_126() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_126>(s_cache, ModuleName, 126U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_126(HKEY key, wchar_t* buffer, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint32_t* outValue4, std::uint32_t* outValue5, std::uint32_t* outValue6, std::uint32_t* outValue7, std::uint32_t* outValue8, std::uint32_t* outValue9, void* context) noexcept
{
    const auto fn = ResolveOrdinal_126();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, buffer, outValue, outValue2, outValue3, outValue4, outValue5, outValue6, outValue7, outValue8, outValue9, context);
}
/// @brief Cross-DLL semantic thunk matching RegQueryValueW (exact x86_bytes=16). (ord=127 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_127 = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* subKey, wchar_t* data, std::int32_t* data2);
[[nodiscard]] inline std::expected<TFnOrdinal_127, LoadError> ResolveOrdinal_127() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_127>(s_cache, ModuleName, 127U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_127(HKEY hKey, const wchar_t* subKey, wchar_t* data, std::int32_t* data2) noexcept
{
    const auto fn = ResolveOrdinal_127();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, subKey, data, data2);
}
/// @brief Cross-DLL semantic thunk matching RegQueryValueExW (exact x86_bytes=24). (ord=128 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_128 = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* valueName, std::uint32_t* reserved, std::uint32_t* type, std::uint8_t* data, std::uint32_t* data2);
[[nodiscard]] inline std::expected<TFnOrdinal_128, LoadError> ResolveOrdinal_128() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_128>(s_cache, ModuleName, 128U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_128(HKEY hKey, const wchar_t* valueName, std::uint32_t* reserved, std::uint32_t* type, std::uint8_t* data, std::uint32_t* data2) noexcept
{
    const auto fn = ResolveOrdinal_128();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, valueName, reserved, type, data, data2);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#450); intentionally absent from live runtime. (ord=129 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#450)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_129Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 129U);
}
/// @brief Cross-DLL semantic thunk matching RegSetValueExW (exact x86_bytes=24). (ord=130 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_130 = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* valueName, std::uint32_t reserved, std::uint32_t dwType, const std::uint8_t* data, std::uint32_t cbData);
[[nodiscard]] inline std::expected<TFnOrdinal_130, LoadError> ResolveOrdinal_130() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_130>(s_cache, ModuleName, 130U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_130(HKEY hKey, const wchar_t* valueName, std::uint32_t reserved, std::uint32_t dwType, const std::uint8_t* data, std::uint32_t cbData) noexcept
{
    const auto fn = ResolveOrdinal_130();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, valueName, reserved, dwType, data, cbData);
}
/// @brief Dynamic wrapper for `Ordinal #131` (ord=131 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=USER32.RegisterClassW).
using TFnOrdinal_131 = std::uint16_t(CBNT_WINAPI*)(const void* wndClass);
[[nodiscard]] inline std::expected<TFnOrdinal_131, LoadError> ResolveOrdinal_131() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_131>(s_cache, ModuleName, 131U);
}
[[nodiscard]] inline std::expected<std::uint16_t, LoadError> InvokeOrdinal_131(const void* wndClass) noexcept
{
    const auto fn = ResolveOrdinal_131();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wndClass);
}
/// @brief Dynamic wrapper for `Ordinal #132` (ord=132 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=USER32.RegisterClipboardFormatW).
using TFnOrdinal_132 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* format);
[[nodiscard]] inline std::expected<TFnOrdinal_132, LoadError> ResolveOrdinal_132() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_132>(s_cache, ModuleName, 132U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_132(const wchar_t* format) noexcept
{
    const auto fn = ResolveOrdinal_132();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(format);
}
/// @brief Dynamic wrapper for `Ordinal #133` (ord=133 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=USER32.RegisterWindowMessageW).
using TFnOrdinal_133 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* string);
[[nodiscard]] inline std::expected<TFnOrdinal_133, LoadError> ResolveOrdinal_133() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_133>(s_cache, ModuleName, 133U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_133(const wchar_t* string) noexcept
{
    const auto fn = ResolveOrdinal_133();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}
/// @brief Dynamic wrapper for `Ordinal #134` (ord=134 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.RemovePropW).
using TFnOrdinal_134 = HANDLE(CBNT_WINAPI*)(HWND hWnd, const wchar_t* string);
[[nodiscard]] inline std::expected<TFnOrdinal_134, LoadError> ResolveOrdinal_134() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_134>(s_cache, ModuleName, 134U);
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOrdinal_134(HWND hWnd, const wchar_t* string) noexcept
{
    const auto fn = ResolveOrdinal_134();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, string);
}
/// @brief Dynamic wrapper for `Ordinal #135` (ord=135 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=USER32.SendDlgItemMessageW).
using TFnOrdinal_135 = std::intptr_t(CBNT_WINAPI*)(HWND hDlg, std::int32_t nIDDlgItem, std::uint32_t msg, std::uintptr_t wParam, std::intptr_t lParam);
[[nodiscard]] inline std::expected<TFnOrdinal_135, LoadError> ResolveOrdinal_135() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_135>(s_cache, ModuleName, 135U);
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeOrdinal_135(HWND hDlg, std::int32_t nIDDlgItem, std::uint32_t msg, std::uintptr_t wParam, std::intptr_t lParam) noexcept
{
    const auto fn = ResolveOrdinal_135();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDlg, nIDDlgItem, msg, wParam, lParam);
}
/// @brief Dynamic wrapper for `Ordinal #136` (ord=136 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.SendMessageW).
using TFnOrdinal_136 = std::intptr_t(CBNT_WINAPI*)(HWND hWnd, std::uint32_t msg, std::uintptr_t wParam, std::intptr_t lParam);
[[nodiscard]] inline std::expected<TFnOrdinal_136, LoadError> ResolveOrdinal_136() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_136>(s_cache, ModuleName, 136U);
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeOrdinal_136(HWND hWnd, std::uint32_t msg, std::uintptr_t wParam, std::intptr_t lParam) noexcept
{
    const auto fn = ResolveOrdinal_136();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, msg, wParam, lParam);
}
/// @brief Dynamic wrapper for `Ordinal #137` (ord=137 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=KERNEL32.SetCurrentDirectoryW).
using TFnOrdinal_137 = std::int32_t(CBNT_WINAPI*)(const wchar_t* pathName);
[[nodiscard]] inline std::expected<TFnOrdinal_137, LoadError> ResolveOrdinal_137() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_137>(s_cache, ModuleName, 137U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_137(const wchar_t* pathName) noexcept
{
    const auto fn = ResolveOrdinal_137();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pathName);
}
/// @brief Dynamic wrapper for `Ordinal #138` (ord=138 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=USER32.SetDlgItemTextW).
using TFnOrdinal_138 = std::int32_t(CBNT_WINAPI*)(HWND hDlg, std::int32_t nIDDlgItem, const wchar_t* string);
[[nodiscard]] inline std::expected<TFnOrdinal_138, LoadError> ResolveOrdinal_138() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_138>(s_cache, ModuleName, 138U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_138(HWND hDlg, std::int32_t nIDDlgItem, const wchar_t* string) noexcept
{
    const auto fn = ResolveOrdinal_138();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDlg, nIDDlgItem, string);
}
/// @brief Dynamic wrapper for `Ordinal #139` (ord=139 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.SetMenuItemInfoW).
using TFnOrdinal_139 = std::int32_t(CBNT_WINAPI*)(HMENU hmenu, std::uint32_t item, std::int32_t fByPositon, const void* mii);
[[nodiscard]] inline std::expected<TFnOrdinal_139, LoadError> ResolveOrdinal_139() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_139>(s_cache, ModuleName, 139U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_139(HMENU hmenu, std::uint32_t item, std::int32_t fByPositon, const void* mii) noexcept
{
    const auto fn = ResolveOrdinal_139();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hmenu, item, fByPositon, mii);
}
/// @brief Dynamic wrapper for `Ordinal #140` (ord=140 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=USER32.SetPropW).
using TFnOrdinal_140 = std::int32_t(CBNT_WINAPI*)(HWND hWnd, const wchar_t* string, HANDLE hData);
[[nodiscard]] inline std::expected<TFnOrdinal_140, LoadError> ResolveOrdinal_140() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_140>(s_cache, ModuleName, 140U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_140(HWND hWnd, const wchar_t* string, HANDLE hData) noexcept
{
    const auto fn = ResolveOrdinal_140();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, string, hData);
}
/// @brief Dynamic wrapper for `Ordinal #141` (ord=141 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=USER32.SetWindowLongW).
using TFnOrdinal_141 = std::int32_t(CBNT_WINAPI*)(HWND hWnd, std::int32_t nIndex, std::int32_t dwNewLong);
[[nodiscard]] inline std::expected<TFnOrdinal_141, LoadError> ResolveOrdinal_141() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_141>(s_cache, ModuleName, 141U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_141(HWND hWnd, std::int32_t nIndex, std::int32_t dwNewLong) noexcept
{
    const auto fn = ResolveOrdinal_141();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, nIndex, dwNewLong);
}
/// @brief Dynamic wrapper for `Ordinal #142` (ord=142 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.SetWindowsHookExW).
using TFnOrdinal_142 = HHOOK(CBNT_WINAPI*)(std::int32_t idHook, void* callback, HINSTANCE hmod, std::uint32_t dwThreadId);
[[nodiscard]] inline std::expected<TFnOrdinal_142, LoadError> ResolveOrdinal_142() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_142>(s_cache, ModuleName, 142U);
}
[[nodiscard]] inline std::expected<HHOOK, LoadError> InvokeOrdinal_142(std::int32_t idHook, void* callback, HINSTANCE hmod, std::uint32_t dwThreadId) noexcept
{
    const auto fn = ResolveOrdinal_142();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(idHook, callback, hmod, dwThreadId);
}
/// @brief Dynamic wrapper for `Ordinal #143` (ord=143 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.SetWindowTextW).
using TFnOrdinal_143 = std::int32_t(CBNT_WINAPI*)(HWND hWnd, const wchar_t* string);
[[nodiscard]] inline std::expected<TFnOrdinal_143, LoadError> ResolveOrdinal_143() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_143>(s_cache, ModuleName, 143U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_143(HWND hWnd, const wchar_t* string) noexcept
{
    const auto fn = ResolveOrdinal_143();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, string);
}
/// @brief Dynamic wrapper for `Ordinal #144` (ord=144 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=GDI32.StartDocW).
using TFnOrdinal_144 = std::int32_t(CBNT_WINAPI*)(HDC hdc, const void* di);
[[nodiscard]] inline std::expected<TFnOrdinal_144, LoadError> ResolveOrdinal_144() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_144>(s_cache, ModuleName, 144U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_144(HDC hdc, const void* di) noexcept
{
    const auto fn = ResolveOrdinal_144();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, di);
}
/// @brief Dynamic wrapper for `Ordinal #145` (ord=145 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.SystemParametersInfoW).
using TFnOrdinal_145 = std::int32_t(CBNT_WINAPI*)(std::uint32_t uiAction, std::uint32_t uiParam, void* pvParam, std::uint32_t fWinIni);
[[nodiscard]] inline std::expected<TFnOrdinal_145, LoadError> ResolveOrdinal_145() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_145>(s_cache, ModuleName, 145U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_145(std::uint32_t uiAction, std::uint32_t uiParam, void* pvParam, std::uint32_t fWinIni) noexcept
{
    const auto fn = ResolveOrdinal_145();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uiAction, uiParam, pvParam, fWinIni);
}
/// @brief Dynamic wrapper for `Ordinal #146` (ord=146 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=USER32.TranslateAcceleratorW).
using TFnOrdinal_146 = std::int32_t(CBNT_WINAPI*)(HWND hWnd, HACCEL hAccTable, void* msg);
[[nodiscard]] inline std::expected<TFnOrdinal_146, LoadError> ResolveOrdinal_146() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_146>(s_cache, ModuleName, 146U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_146(HWND hWnd, HACCEL hAccTable, void* msg) noexcept
{
    const auto fn = ResolveOrdinal_146();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, hAccTable, msg);
}
/// @brief Dynamic wrapper for `Ordinal #147` (ord=147 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.UnregisterClassW).
using TFnOrdinal_147 = std::int32_t(CBNT_WINAPI*)(const wchar_t* className, HINSTANCE hInstance);
[[nodiscard]] inline std::expected<TFnOrdinal_147, LoadError> ResolveOrdinal_147() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_147>(s_cache, ModuleName, 147U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_147(const wchar_t* className, HINSTANCE hInstance) noexcept
{
    const auto fn = ResolveOrdinal_147();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(className, hInstance);
}
/// @brief Dynamic wrapper for `Ordinal #148` (ord=148 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=USER32.VkKeyScanW).
using TFnOrdinal_148 = std::int16_t(CBNT_WINAPI*)(wchar_t ch);
[[nodiscard]] inline std::expected<TFnOrdinal_148, LoadError> ResolveOrdinal_148() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_148>(s_cache, ModuleName, 148U);
}
[[nodiscard]] inline std::expected<std::int16_t, LoadError> InvokeOrdinal_148(wchar_t ch) noexcept
{
    const auto fn = ResolveOrdinal_148();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ch);
}
/// @brief Dynamic wrapper for `Ordinal #149` (ord=149 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.WinHelpW).
using TFnOrdinal_149 = std::int32_t(CBNT_WINAPI*)(HWND hWndMain, const wchar_t* help, std::uint32_t uCommand, std::uintptr_t dwData);
[[nodiscard]] inline std::expected<TFnOrdinal_149, LoadError> ResolveOrdinal_149() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_149>(s_cache, ModuleName, 149U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_149(HWND hWndMain, const wchar_t* help, std::uint32_t uCommand, std::uintptr_t dwData) noexcept
{
    const auto fn = ResolveOrdinal_149();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWndMain, help, uCommand, dwData);
}
/// @brief Dynamic wrapper for `Ordinal #150` (ord=150 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=USER32.wvsprintfW).
using TFnOrdinal_150 = std::int32_t(CBNT_WINAPI*)(wchar_t* wideBuffer, const wchar_t* wideText, char* arglist);
[[nodiscard]] inline std::expected<TFnOrdinal_150, LoadError> ResolveOrdinal_150() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_150>(s_cache, ModuleName, 150U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_150(wchar_t* wideBuffer, const wchar_t* wideText, char* arglist) noexcept
{
    const auto fn = ResolveOrdinal_150();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideBuffer, wideText, arglist);
}
/// @brief Dynamic wrapper for `Ordinal #159` (ord=159 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=KERNEL32.CompareStringW).
using TFnOrdinal_159 = std::int32_t(CBNT_WINAPI*)(std::uint32_t locale, std::uint32_t dwCmpFlags, const wchar_t* string1, std::int32_t cchCount1, const wchar_t* string2, std::int32_t cchCount2);
[[nodiscard]] inline std::expected<TFnOrdinal_159, LoadError> ResolveOrdinal_159() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_159>(s_cache, ModuleName, 159U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_159(std::uint32_t locale, std::uint32_t dwCmpFlags, const wchar_t* string1, std::int32_t cchCount1, const wchar_t* string2, std::int32_t cchCount2) noexcept
{
    const auto fn = ResolveOrdinal_159();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(locale, dwCmpFlags, string1, cchCount1, string2, cchCount2);
}
/// @brief Dynamic wrapper for `Ordinal #160` (ord=160 | minBuild=26100 | abi=pdb_cpp_oracle_verified | syswow64Ret=8B).
using TFnOrdinal_160 = std::int32_t(CBNT_WINAPI*)(char* buffer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_160, LoadError> ResolveOrdinal_160() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_160>(s_cache, ModuleName, 160U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_160(char* buffer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_160();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, flags);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#472); intentionally absent from live runtime. (ord=161 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#472)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_161Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 161U);
}
/// @brief Cross-DLL semantic thunk matching SHTruncateString (exact x86_bytes=8). (ord=162 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_162 = std::uintptr_t(CBNT_WINAPI*)(char* dst, std::uint32_t nSize);
[[nodiscard]] inline std::expected<TFnOrdinal_162, LoadError> ResolveOrdinal_162() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_162>(s_cache, ModuleName, 162U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_162(char* dst, std::uint32_t nSize) noexcept
{
    const auto fn = ResolveOrdinal_162();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dst, nSize);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=165 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_165 = std::intptr_t(CBNT_WINAPI*)(HWND window, std::int32_t value, std::int32_t value2, std::int32_t value3);
[[nodiscard]] inline std::expected<TFnOrdinal_165, LoadError> ResolveOrdinal_165() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_165>(s_cache, ModuleName, 165U);
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeOrdinal_165(HWND window, std::int32_t value, std::int32_t value2, std::int32_t value3) noexcept
{
    const auto fn = ResolveOrdinal_165();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, value, value2, value3);
}
/// @brief Forwarded to shcore!SHIsEmptyStream (#102), exact x86_bytes=4 (Rule-0). (ord=166 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=SHCORE.#102)
using TFnOrdinal_166 = std::int32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_166, LoadError> ResolveOrdinal_166() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_166>(s_cache, ModuleName, 166U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_166(void* context) noexcept
{
    const auto fn = ResolveOrdinal_166();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=167 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_167 = std::intptr_t(CBNT_WINAPI*)(HWND window, HWND window2);
[[nodiscard]] inline std::expected<TFnOrdinal_167, LoadError> ResolveOrdinal_167() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_167>(s_cache, ModuleName, 167U);
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeOrdinal_167(HWND window, HWND window2) noexcept
{
    const auto fn = ResolveOrdinal_167();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, window2);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=170 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_170 = std::uint8_t*(CBNT_WINAPI*)(std::uint8_t* outputData);
[[nodiscard]] inline std::expected<TFnOrdinal_170, LoadError> ResolveOrdinal_170() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_170>(s_cache, ModuleName, 170U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_170(std::uint8_t* outputData) noexcept
{
    const auto fn = ResolveOrdinal_170();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputData);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#246); intentionally absent from live runtime. (ord=171 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#246)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_171Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 171U);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=173 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_173 = std::int32_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_173, LoadError> ResolveOrdinal_173() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_173>(s_cache, ModuleName, 173U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_173(void* context, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_173();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue);
}
/// @brief Forwarded to shcore!IUnknown_GetClassID (#142), exact x86_bytes=8 (Rule-0). (ord=175 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=SHCORE.#142)
using TFnOrdinal_175 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_175, LoadError> ResolveOrdinal_175() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_175>(s_cache, ModuleName, 175U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_175(void* context, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_175();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=177 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_177 = HMENU(CBNT_WINAPI*)(HINSTANCE instance, std::uint16_t wordValue);
[[nodiscard]] inline std::expected<TFnOrdinal_177, LoadError> ResolveOrdinal_177() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_177>(s_cache, ModuleName, 177U);
}
[[nodiscard]] inline std::expected<HMENU, LoadError> InvokeOrdinal_177(HINSTANCE instance, std::uint16_t wordValue) noexcept
{
    const auto fn = ResolveOrdinal_177();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instance, wordValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=178 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_178 = void(CBNT_WINAPI*)(HWND window, std::int32_t value, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnOrdinal_178, LoadError> ResolveOrdinal_178() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_178>(s_cache, ModuleName, 178U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_178(HWND window, std::int32_t value, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value2) noexcept
{
    const auto fn = ResolveOrdinal_178();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(window, value, contextValue, contextValue2, value2);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=179 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_179 = std::uint32_t(CBNT_WINAPI*)(HMENU menu, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_179, LoadError> ResolveOrdinal_179() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_179>(s_cache, ModuleName, 179U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_179(HMENU menu, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_179();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menu, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=180 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_180 = std::int32_t(CBNT_WINAPI*)(HMENU menu);
[[nodiscard]] inline std::expected<TFnOrdinal_180, LoadError> ResolveOrdinal_180() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_180>(s_cache, ModuleName, 180U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_180(HMENU menu) noexcept
{
    const auto fn = ResolveOrdinal_180();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menu);
}
/// @brief Cross-DLL semantic thunk matching EnableMenuItem (exact x86_bytes=12). (ord=181 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_181 = std::int32_t(CBNT_WINAPI*)(HMENU hMenu, std::uint32_t uIDEnableItem, std::uint32_t uEnable);
[[nodiscard]] inline std::expected<TFnOrdinal_181, LoadError> ResolveOrdinal_181() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_181>(s_cache, ModuleName, 181U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_181(HMENU hMenu, std::uint32_t uIDEnableItem, std::uint32_t uEnable) noexcept
{
    const auto fn = ResolveOrdinal_181();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMenu, uIDEnableItem, uEnable);
}
/// @brief Cross-DLL semantic thunk matching CheckMenuItem (exact x86_bytes=12). (ord=182 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_182 = std::uint32_t(CBNT_WINAPI*)(HMENU hMenu, std::uint32_t uIDCheckItem, std::uint32_t uCheck);
[[nodiscard]] inline std::expected<TFnOrdinal_182, LoadError> ResolveOrdinal_182() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_182>(s_cache, ModuleName, 182U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_182(HMENU hMenu, std::uint32_t uIDCheckItem, std::uint32_t uCheck) noexcept
{
    const auto fn = ResolveOrdinal_182();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMenu, uIDCheckItem, uCheck);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=183 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_183 = std::uintptr_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_183, LoadError> ResolveOrdinal_183() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_183>(s_cache, ModuleName, 183U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_183(void* context) noexcept
{
    const auto fn = ResolveOrdinal_183();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=186 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_186 = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::int64_t* outInt64, std::int32_t* outStatus);
[[nodiscard]] inline std::expected<TFnOrdinal_186, LoadError> ResolveOrdinal_186() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_186>(s_cache, ModuleName, 186U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_186(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::int64_t* outInt64, std::int32_t* outStatus) noexcept
{
    const auto fn = ResolveOrdinal_186();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue22, outInt64, outStatus);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=187 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_187 = std::uintptr_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_187, LoadError> ResolveOrdinal_187() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_187>(s_cache, ModuleName, 187U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_187(void* context, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_187();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#451); intentionally absent from live runtime. (ord=188 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#451)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_188Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 188U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#452); intentionally absent from live runtime. (ord=189 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#452)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_189Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 189U);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=190 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_190 = std::int32_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_190, LoadError> ResolveOrdinal_190() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_190>(s_cache, ModuleName, 190U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_190(void* context, std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_190();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue, flags, contextValue2, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=192 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_192 = HMENU(CBNT_WINAPI*)(HMENU menu, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_192, LoadError> ResolveOrdinal_192() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_192>(s_cache, ModuleName, 192U);
}
[[nodiscard]] inline std::expected<HMENU, LoadError> InvokeOrdinal_192(HMENU menu, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_192();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menu, flags);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=193 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_193 = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_193, LoadError> ResolveOrdinal_193() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_193>(s_cache, ModuleName, 193U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_193() noexcept
{
    const auto fn = ResolveOrdinal_193();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Forwarded to shcore!SHWaitForSendMessageThread (#160), exact x86_bytes=8 (Rule-0). (ord=194 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=SHCORE.#160)
using TFnOrdinal_194 = std::uint32_t(CBNT_WINAPI*)(HANDLE handle, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_194, LoadError> ResolveOrdinal_194() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_194>(s_cache, ModuleName, 194U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_194(HANDLE handle, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_194();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=195 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_195 = std::int32_t(CBNT_WINAPI*)(std::int64_t* outInt64, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_195, LoadError> ResolveOrdinal_195() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_195>(s_cache, ModuleName, 195U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_195(std::int64_t* outInt64, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_195();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outInt64, contextValue);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#243); intentionally absent from live runtime. (ord=196 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#243)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_196Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 196U);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=197 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_197 = std::uint32_t(CBNT_WINAPI*)(HDC deviceContext, void* context, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_197, LoadError> ResolveOrdinal_197() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_197>(s_cache, ModuleName, 197U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_197(HDC deviceContext, void* context, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_197();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(deviceContext, context, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=198 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_198 = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint32_t* outValue2, std::int32_t value, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_198, LoadError> ResolveOrdinal_198() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_198>(s_cache, ModuleName, 198U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_198(std::uint32_t* outValue, std::uint32_t* outValue2, std::int32_t value, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_198();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outValue2, value, contextValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=200 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_200 = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value, std::uint64_t* outQword, std::uint32_t flags, std::uint32_t* outValue, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_200, LoadError> ResolveOrdinal_200() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_200>(s_cache, ModuleName, 200U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_200(void* context, std::int32_t value, std::uint64_t* outQword, std::uint32_t flags, std::uint32_t* outValue, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_200();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value, outQword, flags, outValue, contextValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=201 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_201 = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value, void* context2, std::uint32_t flags, std::uint32_t flags2, void* context3, void* context4);
[[nodiscard]] inline std::expected<TFnOrdinal_201, LoadError> ResolveOrdinal_201() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_201>(s_cache, ModuleName, 201U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_201(void* context, std::int32_t value, void* context2, std::uint32_t flags, std::uint32_t flags2, void* context3, void* context4) noexcept
{
    const auto fn = ResolveOrdinal_201();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value, context2, flags, flags2, context3, context4);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=202 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_202 = std::int32_t(CBNT_WINAPI*)(std::uint64_t* outQword, std::int32_t value, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_202, LoadError> ResolveOrdinal_202() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_202>(s_cache, ModuleName, 202U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_202(std::uint64_t* outQword, std::int32_t value, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_202();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outQword, value, outValue);
}
/// @brief Forwarded to shcore!SHGetValueGoodBootA (#124), exact x86_bytes=24 (Rule-0). (ord=205 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B | fwd=SHCORE.#124)
using TFnOrdinal_205 = std::int32_t(CBNT_WINAPI*)(HKEY key, const char* ansiText, const char* ansiText2, std::uint32_t* outValue, void* context, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_205, LoadError> ResolveOrdinal_205() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_205>(s_cache, ModuleName, 205U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_205(HKEY key, const char* ansiText, const char* ansiText2, std::uint32_t* outValue, void* context, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveOrdinal_205();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, ansiText, ansiText2, outValue, context, outValue2);
}
/// @brief Forwarded to shcore!SHGetValueGoodBootW (#125), exact x86_bytes=24 (Rule-0). (ord=206 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B | fwd=SHCORE.#125)
using TFnOrdinal_206 = std::int32_t(CBNT_WINAPI*)(HKEY key, const wchar_t* text, const wchar_t* text2, std::uint32_t* outValue, void* context, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_206, LoadError> ResolveOrdinal_206() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_206>(s_cache, ModuleName, 206U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_206(HKEY key, const wchar_t* text, const wchar_t* text2, std::uint32_t* outValue, void* context, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveOrdinal_206();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, text, text2, outValue, context, outValue2);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#453); intentionally absent from live runtime. (ord=207 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#453)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_207Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 207U);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=208 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_208 = std::int32_t(CBNT_WINAPI*)(std::int32_t value, std::int32_t value2, std::uintptr_t contextValue, void* context, std::int32_t value3);
[[nodiscard]] inline std::expected<TFnOrdinal_208, LoadError> ResolveOrdinal_208() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_208>(s_cache, ModuleName, 208U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_208(std::int32_t value, std::int32_t value2, std::uintptr_t contextValue, void* context, std::int32_t value3) noexcept
{
    const auto fn = ResolveOrdinal_208();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, value2, contextValue, context, value3);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=209 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_209 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_209, LoadError> ResolveOrdinal_209() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_209>(s_cache, ModuleName, 209U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_209(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_209();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=210 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_210 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int32_t value, wchar_t* buffer);
[[nodiscard]] inline std::expected<TFnOrdinal_210, LoadError> ResolveOrdinal_210() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_210>(s_cache, ModuleName, 210U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_210(std::uintptr_t contextValue, std::int32_t value, wchar_t* buffer) noexcept
{
    const auto fn = ResolveOrdinal_210();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, value, buffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=211 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_211 = std::int32_t(CBNT_WINAPI*)(std::int32_t* outStatus, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_211, LoadError> ResolveOrdinal_211() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_211>(s_cache, ModuleName, 211U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_211(std::int32_t* outStatus, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_211();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outStatus, value);
}
/// @brief Forwarded to shcore!SHAnsiToUnicodeCP (#150), exact x86_bytes=16 (Rule-0). (ord=216 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B | fwd=SHCORE.#150)
using TFnOrdinal_216 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, const char* ansiText, wchar_t* buffer, std::size_t size);
[[nodiscard]] inline std::expected<TFnOrdinal_216, LoadError> ResolveOrdinal_216() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_216>(s_cache, ModuleName, 216U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_216(std::uint32_t flags, const char* ansiText, wchar_t* buffer, std::size_t size) noexcept
{
    const auto fn = ResolveOrdinal_216();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, ansiText, buffer, size);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=220 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_220 = char(CBNT_WINAPI*)(HWND window, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_220, LoadError> ResolveOrdinal_220() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_220>(s_cache, ModuleName, 220U);
}
[[nodiscard]] inline std::expected<char, LoadError> InvokeOrdinal_220(HWND window, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_220();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=221 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_221 = HANDLE(CBNT_WINAPI*)(HWND window);
[[nodiscard]] inline std::expected<TFnOrdinal_221, LoadError> ResolveOrdinal_221() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_221>(s_cache, ModuleName, 221U);
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOrdinal_221(HWND window) noexcept
{
    const auto fn = ResolveOrdinal_221();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#139); intentionally absent from live runtime. (ord=222 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#139)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_222Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 222U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#140); intentionally absent from live runtime. (ord=223 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#140)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_223Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 223U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#141); intentionally absent from live runtime. (ord=224 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#141)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_224Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 224U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#244); intentionally absent from live runtime. (ord=226 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#244)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_226Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 226U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#245); intentionally absent from live runtime. (ord=227 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#245)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_227Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 227U);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=228 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_228 = std::int32_t(CBNT_WINAPI*)(const char* ansiText, std::uint32_t flags, std::int32_t value, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_228, LoadError> ResolveOrdinal_228() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_228>(s_cache, ModuleName, 228U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_228(const char* ansiText, std::uint32_t flags, std::int32_t value, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_228();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiText, flags, value, contextValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=229 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_229 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, std::int32_t value, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_229, LoadError> ResolveOrdinal_229() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_229>(s_cache, ModuleName, 229U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_229(std::uintptr_t contextValue, std::uint32_t flags, std::int32_t value, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveOrdinal_229();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, value, contextValue2);
}
/// @brief Exact-width types verified against SysWOW64 ret 32 & Build 26340 decomp (Rule-0). (ord=230 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=32B)
using TFnOrdinal_230 = std::int32_t(CBNT_WINAPI*)(const char* ansiText, std::int32_t* outStatus, std::int32_t value, std::int32_t* outStatus2, std::int32_t value2, std::uint32_t flags, std::int32_t value3, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_230, LoadError> ResolveOrdinal_230() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_230>(s_cache, ModuleName, 230U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_230(const char* ansiText, std::int32_t* outStatus, std::int32_t value, std::int32_t* outStatus2, std::int32_t value2, std::uint32_t flags, std::int32_t value3, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_230();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiText, outStatus, value, outStatus2, value2, flags, value3, contextValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 32 & Build 26340 decomp (Rule-0). (ord=231 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=32B)
using TFnOrdinal_231 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int32_t* outStatus, std::int32_t value, void* context, std::int32_t value2, std::uint32_t flags, std::int32_t value3, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_231, LoadError> ResolveOrdinal_231() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_231>(s_cache, ModuleName, 231U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_231(std::uintptr_t contextValue, std::int32_t* outStatus, std::int32_t value, void* context, std::int32_t value2, std::uint32_t flags, std::int32_t value3, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveOrdinal_231();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outStatus, value, context, value2, flags, value3, contextValue2);
}
/// @brief Exact-width types verified against SysWOW64 ret 36 & Build 26340 decomp (Rule-0). (ord=232 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=36B)
using TFnOrdinal_232 = std::int32_t(CBNT_WINAPI*)(const char* ansiText, std::int32_t* outStatus, std::int32_t value, std::int32_t* outStatus2, std::int32_t value2, std::uint32_t flags, std::int32_t value3, std::uintptr_t contextValue, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnOrdinal_232, LoadError> ResolveOrdinal_232() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_232>(s_cache, ModuleName, 232U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_232(const char* ansiText, std::int32_t* outStatus, std::int32_t value, std::int32_t* outStatus2, std::int32_t value2, std::uint32_t flags, std::int32_t value3, std::uintptr_t contextValue, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveOrdinal_232();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiText, outStatus, value, outStatus2, value2, flags, value3, contextValue, outQword);
}
/// @brief Exact-width types verified against SysWOW64 ret 36 & Build 26340 decomp (Rule-0). (ord=233 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=36B)
using TFnOrdinal_233 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int32_t* outStatus, std::int32_t value, std::int32_t* outStatus2, std::int32_t value2, std::uint32_t flags, std::int32_t value3, std::uintptr_t contextValue2, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnOrdinal_233, LoadError> ResolveOrdinal_233() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_233>(s_cache, ModuleName, 233U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_233(std::uintptr_t contextValue, std::int32_t* outStatus, std::int32_t value, std::int32_t* outStatus2, std::int32_t value2, std::uint32_t flags, std::int32_t value3, std::uintptr_t contextValue2, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveOrdinal_233();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outStatus, value, outStatus2, value2, flags, value3, contextValue2, outQword);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=234 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_234 = std::int32_t(CBNT_WINAPI*)(std::int64_t* outInt64, std::uint32_t flags, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_234, LoadError> ResolveOrdinal_234() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_234>(s_cache, ModuleName, 234U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_234(std::int64_t* outInt64, std::uint32_t flags, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_234();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outInt64, flags, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=235 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_235 = std::int32_t(CBNT_WINAPI*)(std::int64_t* outInt64, std::int32_t* outStatus, std::uint32_t flags, std::int32_t* outStatus2, std::int32_t value, std::uint32_t flags2, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnOrdinal_235, LoadError> ResolveOrdinal_235() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_235>(s_cache, ModuleName, 235U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_235(std::int64_t* outInt64, std::int32_t* outStatus, std::uint32_t flags, std::int32_t* outStatus2, std::int32_t value, std::uint32_t flags2, std::int32_t value2) noexcept
{
    const auto fn = ResolveOrdinal_235();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outInt64, outStatus, flags, outStatus2, value, flags2, value2);
}
/// @brief RSDS shlwapi.pdb SHRegisterClassW (4B stdcall). (ord=237 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_237 = std::int32_t(CBNT_WINAPI*)(const void* wndClass);
[[nodiscard]] inline std::expected<TFnOrdinal_237, LoadError> ResolveOrdinal_237() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_237>(s_cache, ModuleName, 237U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_237(const void* wndClass) noexcept
{
    const auto fn = ResolveOrdinal_237();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wndClass);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=238 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_238 = std::uint8_t(CBNT_WINAPI*)(HINSTANCE instance, void* context, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_238, LoadError> ResolveOrdinal_238() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_238>(s_cache, ModuleName, 238U);
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeOrdinal_238(HINSTANCE instance, void* context, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_238();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instance, context, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=239 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_239 = std::uint8_t(CBNT_WINAPI*)(HINSTANCE instance, void* context, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_239, LoadError> ResolveOrdinal_239() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_239>(s_cache, ModuleName, 239U);
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeOrdinal_239(HINSTANCE instance, void* context, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_239();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instance, context, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=240 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_240 = std::intptr_t(CBNT_WINAPI*)(HWND window, std::uint32_t flags, std::uintptr_t contextValue, std::intptr_t signedParam);
[[nodiscard]] inline std::expected<TFnOrdinal_240, LoadError> ResolveOrdinal_240() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_240>(s_cache, ModuleName, 240U);
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeOrdinal_240(HWND window, std::uint32_t flags, std::uintptr_t contextValue, std::intptr_t signedParam) noexcept
{
    const auto fn = ResolveOrdinal_240();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, flags, contextValue, signedParam);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#142); intentionally absent from live runtime. (ord=241 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#142)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_241Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 241U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#143); intentionally absent from live runtime. (ord=242 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#143)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_242Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 242U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#144); intentionally absent from live runtime. (ord=243 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#144)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_243Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 243U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#145); intentionally absent from live runtime. (ord=244 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#145)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_244Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 244U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#146); intentionally absent from live runtime. (ord=245 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#146)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_245Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 245U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#147); intentionally absent from live runtime. (ord=246 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#147)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_246Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 246U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#148); intentionally absent from live runtime. (ord=247 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#148)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_247Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 247U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#149); intentionally absent from live runtime. (ord=248 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#149)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_248Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 248U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#150); intentionally absent from live runtime. (ord=249 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#150)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_249Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 249U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#152); intentionally absent from live runtime. (ord=250 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#152)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_250Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 250U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#153); intentionally absent from live runtime. (ord=251 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#153)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_251Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 251U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#154); intentionally absent from live runtime. (ord=252 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#154)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_252Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 252U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#155); intentionally absent from live runtime. (ord=253 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#155)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_253Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 253U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#156); intentionally absent from live runtime. (ord=254 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#156)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_254Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 254U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#157); intentionally absent from live runtime. (ord=255 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#157)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_255Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 255U);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=257 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_257 = HWND(CBNT_WINAPI*)(std::intptr_t signedParam, HWND window, std::int32_t value, std::uint32_t flags, HMENU menu, std::intptr_t signedParam2);
[[nodiscard]] inline std::expected<TFnOrdinal_257, LoadError> ResolveOrdinal_257() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_257>(s_cache, ModuleName, 257U);
}
[[nodiscard]] inline std::expected<HWND, LoadError> InvokeOrdinal_257(std::intptr_t signedParam, HWND window, std::int32_t value, std::uint32_t flags, HMENU menu, std::intptr_t signedParam2) noexcept
{
    const auto fn = ResolveOrdinal_257();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(signedParam, window, value, flags, menu, signedParam2);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#158); intentionally absent from live runtime. (ord=258 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#158)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_258Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 258U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#159); intentionally absent from live runtime. (ord=259 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#159)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_259Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 259U);
}
/// @brief Forwarded to shcore!SHQueueUserWorkItem (#162), exact x86_bytes=28 (Rule-0). (ord=260 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B | fwd=SHCORE.#162)
using TFnOrdinal_260 = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, HMODULE module, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, const char* ansiText, char ch);
[[nodiscard]] inline std::expected<TFnOrdinal_260, LoadError> ResolveOrdinal_260() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_260>(s_cache, ModuleName, 260U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_260(wchar_t* buffer, HMODULE module, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, const char* ansiText, char ch) noexcept
{
    const auto fn = ResolveOrdinal_260();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, module, contextValue, contextValue2, value, ansiText, ch);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#160); intentionally absent from live runtime. (ord=261 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#160)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_261Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 261U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#161); intentionally absent from live runtime. (ord=262 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#161)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_262Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 262U);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=263 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_263 = std::uintptr_t(CBNT_WINAPI*)(HANDLE handle, void* context, void* context2, std::uint32_t flags, std::uint32_t flags2, std::int32_t value, char ch);
[[nodiscard]] inline std::expected<TFnOrdinal_263, LoadError> ResolveOrdinal_263() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_263>(s_cache, ModuleName, 263U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_263(HANDLE handle, void* context, void* context2, std::uint32_t flags, std::uint32_t flags2, std::int32_t value, char ch) noexcept
{
    const auto fn = ResolveOrdinal_263();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, context, context2, flags, flags2, value, ch);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#162); intentionally absent from live runtime. (ord=264 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#162)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_264Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 264U);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=265 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_265 = std::int32_t(CBNT_WINAPI*)(HANDLE handle, HANDLE handle2);
[[nodiscard]] inline std::expected<TFnOrdinal_265, LoadError> ResolveOrdinal_265() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_265>(s_cache, ModuleName, 265U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_265(HANDLE handle, HANDLE handle2) noexcept
{
    const auto fn = ResolveOrdinal_265();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, handle2);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=266 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_266 = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t flags, const wchar_t* text, std::uintptr_t contextValue, std::uint32_t* outValue, std::uint32_t flags2, std::int32_t* outStatus);
[[nodiscard]] inline std::expected<TFnOrdinal_266, LoadError> ResolveOrdinal_266() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_266>(s_cache, ModuleName, 266U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_266(std::uint32_t flags, const wchar_t* text, std::uintptr_t contextValue, std::uint32_t* outValue, std::uint32_t flags2, std::int32_t* outStatus) noexcept
{
    const auto fn = ResolveOrdinal_266();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, text, contextValue, outValue, flags2, outStatus);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=267 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_267 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, void* context, std::uintptr_t contextValue2, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnOrdinal_267, LoadError> ResolveOrdinal_267() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_267>(s_cache, ModuleName, 267U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_267(std::uintptr_t contextValue, void* context, std::uintptr_t contextValue2, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveOrdinal_267();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, context, contextValue2, outQword);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=268 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_268 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int64_t* outInt64);
[[nodiscard]] inline std::expected<TFnOrdinal_268, LoadError> ResolveOrdinal_268() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_268>(s_cache, ModuleName, 268U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_268(std::uintptr_t contextValue, std::int64_t* outInt64) noexcept
{
    const auto fn = ResolveOrdinal_268();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outInt64);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=269 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_269 = std::uintptr_t(CBNT_WINAPI*)(const char* ansiText, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_269, LoadError> ResolveOrdinal_269() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_269>(s_cache, ModuleName, 269U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_269(const char* ansiText, void* context) noexcept
{
    const auto fn = ResolveOrdinal_269();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiText, context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=271 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_271 = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* text, const wchar_t* text2, const wchar_t* text3);
[[nodiscard]] inline std::expected<TFnOrdinal_271, LoadError> ResolveOrdinal_271() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_271>(s_cache, ModuleName, 271U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_271(const wchar_t* text, const wchar_t* text2, const wchar_t* text3) noexcept
{
    const auto fn = ResolveOrdinal_271();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, text2, text3);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#163); intentionally absent from live runtime. (ord=272 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#163)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_272Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 272U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#164); intentionally absent from live runtime. (ord=273 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#164)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_273Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 273U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#316); intentionally absent from live runtime. (ord=274 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#316)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_274Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 274U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#317); intentionally absent from live runtime. (ord=275 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#317)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_275Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 275U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#240); intentionally absent from live runtime. (ord=277 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#240)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_277Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 277U);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=279 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_279 = std::int32_t(CBNT_WINAPI*)(HWND window, std::int64_t* outInt64, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_279, LoadError> ResolveOrdinal_279() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_279>(s_cache, ModuleName, 279U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_279(HWND window, std::int64_t* outInt64, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_279();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, outInt64, contextValue);
}
/// @brief PDB-named `shlwapi!SHPackDispParams` (`_SHPackDispParams` __cdecl variadic, calls SHPackDispParamsV). (ord=282 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_282 = std::int32_t(__cdecl*)(void* dispParams, void* variantArgs, std::uint32_t argCount, ...);
[[nodiscard]] inline std::expected<TFnOrdinal_282, LoadError> ResolveOrdinal_282() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_282>(s_cache, ModuleName, 282U);
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_282(void* dispParams, void* variantArgs, std::uint32_t argCount, TArgs... extraArgs) noexcept
{
    const auto fn = ResolveOrdinal_282();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dispParams, variantArgs, argCount, extraArgs...);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=283 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_283 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int32_t value, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnOrdinal_283, LoadError> ResolveOrdinal_283() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_283>(s_cache, ModuleName, 283U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_283(std::uintptr_t contextValue, std::int32_t value, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveOrdinal_283();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, value, contextValue2, contextValue22, contextValue3);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=284 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_284 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int32_t value, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_284, LoadError> ResolveOrdinal_284() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_284>(s_cache, ModuleName, 284U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_284(std::uintptr_t contextValue, std::int32_t value, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveOrdinal_284();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, value, contextValue2);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=285 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_285 = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_285, LoadError> ResolveOrdinal_285() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_285>(s_cache, ModuleName, 285U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_285(void* context, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_285();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value);
}
/// @brief PDB-named `shlwapi!IUnknown_CPContainerInvokeParam` (`_IUnknown_CPContainerInvokeParam` __cdecl variadic). (ord=286 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_286 = std::int32_t(__cdecl*)(void* objectContext, const void* riidCp, std::int32_t dispIdMember, void* variantArgs, std::uint32_t argCount, ...);
[[nodiscard]] inline std::expected<TFnOrdinal_286, LoadError> ResolveOrdinal_286() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_286>(s_cache, ModuleName, 286U);
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_286(void* objectContext, const void* riidCp, std::int32_t dispIdMember, void* variantArgs, std::uint32_t argCount, TArgs... extraArgs) noexcept
{
    const auto fn = ResolveOrdinal_286();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, riidCp, dispIdMember, variantArgs, argCount, extraArgs...);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=287 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_287 = std::int32_t(CBNT_WINAPI*)(void* context, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_287, LoadError> ResolveOrdinal_287() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_287>(s_cache, ModuleName, 287U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_287(void* context, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_287();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=288 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_288 = std::int32_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_288, LoadError> ResolveOrdinal_288() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_288>(s_cache, ModuleName, 288U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_288(void* context, std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveOrdinal_288();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue, contextValue2);
}
/// @brief Forwards to `WINMM.PlaySoundW` (official Win11 SDK um/playsoundapi.h). (ord=289 | minBuild=26100 | abi=manual_oracle_verified | fwd=WINMM.PlaySoundW)
using TFnOrdinal_289 = std::int32_t(CBNT_WINAPI*)(const wchar_t* sound, HMODULE module, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_289, LoadError> ResolveOrdinal_289() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_289>(s_cache, ModuleName, 289U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_289(const wchar_t* sound, HMODULE module, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_289();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sound, module, flags);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#247); intentionally absent from live runtime. (ord=290 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#247)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_290Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 290U);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=291 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_291 = std::uintptr_t(CBNT_WINAPI*)(HWND window, HINSTANCE instance, const char* ansiText, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, const char* ansiText2);
[[nodiscard]] inline std::expected<TFnOrdinal_291, LoadError> ResolveOrdinal_291() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_291>(s_cache, ModuleName, 291U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_291(HWND window, HINSTANCE instance, const char* ansiText, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, const char* ansiText2) noexcept
{
    const auto fn = ResolveOrdinal_291();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, instance, ansiText, contextValue, contextValue2, value, ansiText2);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=292 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_292 = std::uintptr_t(CBNT_WINAPI*)(HWND window, HINSTANCE instance, const wchar_t* text, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, const wchar_t* text2);
[[nodiscard]] inline std::expected<TFnOrdinal_292, LoadError> ResolveOrdinal_292() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_292>(s_cache, ModuleName, 292U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_292(HWND window, HINSTANCE instance, const wchar_t* text, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, const wchar_t* text2) noexcept
{
    const auto fn = ResolveOrdinal_292();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, instance, text, contextValue, contextValue2, value, text2);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#165); intentionally absent from live runtime. (ord=293 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#165)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_293Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 293U);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=294 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_294 = std::uintptr_t(CBNT_WINAPI*)(wchar_t* buffer, const wchar_t* text, wchar_t* buffer2, std::uint32_t flags, const wchar_t* text2);
[[nodiscard]] inline std::expected<TFnOrdinal_294, LoadError> ResolveOrdinal_294() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_294>(s_cache, ModuleName, 294U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_294(wchar_t* buffer, const wchar_t* text, wchar_t* buffer2, std::uint32_t flags, const wchar_t* text2) noexcept
{
    const auto fn = ResolveOrdinal_294();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, text, buffer2, flags, text2);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=295 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_295 = std::uintptr_t(CBNT_WINAPI*)(wchar_t* buffer, const std::uint16_t* inputWords, const wchar_t* text, const std::uint16_t* inputWords2);
[[nodiscard]] inline std::expected<TFnOrdinal_295, LoadError> ResolveOrdinal_295() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_295>(s_cache, ModuleName, 295U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_295(wchar_t* buffer, const std::uint16_t* inputWords, const wchar_t* text, const std::uint16_t* inputWords2) noexcept
{
    const auto fn = ResolveOrdinal_295();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, inputWords, text, inputWords2);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#314); intentionally absent from live runtime. (ord=296 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#314)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_296Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 296U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#315); intentionally absent from live runtime. (ord=297 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#315)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_297Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 297U);
}
/// @brief Dynamic wrapper for `Ordinal #298` (ord=298 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=KERNEL32.WritePrivateProfileStringW).
using TFnOrdinal_298 = std::int32_t(CBNT_WINAPI*)(const wchar_t* appName, const wchar_t* keyName, const wchar_t* string, const wchar_t* fileName);
[[nodiscard]] inline std::expected<TFnOrdinal_298, LoadError> ResolveOrdinal_298() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_298>(s_cache, ModuleName, 298U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_298(const wchar_t* appName, const wchar_t* keyName, const wchar_t* string, const wchar_t* fileName) noexcept
{
    const auto fn = ResolveOrdinal_298();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(appName, keyName, string, fileName);
}
/// @brief Dynamic wrapper for `Ordinal #299` (ord=299 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B | fwd=GDI32.ExtTextOutW).
using TFnOrdinal_299 = std::int32_t(CBNT_WINAPI*)(HDC hdc, std::int32_t x, std::int32_t y, std::uint32_t options, const void* rect, const wchar_t* string, std::uint32_t c, const std::int32_t* dx);
[[nodiscard]] inline std::expected<TFnOrdinal_299, LoadError> ResolveOrdinal_299() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_299>(s_cache, ModuleName, 299U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_299(HDC hdc, std::int32_t x, std::int32_t y, std::uint32_t options, const void* rect, const wchar_t* string, std::uint32_t c, const std::int32_t* dx) noexcept
{
    const auto fn = ResolveOrdinal_299();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, x, y, options, rect, string, c, dx);
}
/// @brief Dynamic wrapper for `Ordinal #300` (ord=300 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=56B | fwd=GDI32.CreateFontW).
using TFnOrdinal_300 = HFONT(CBNT_WINAPI*)(std::int32_t cHeight, std::int32_t cWidth, std::int32_t cEscapement, std::int32_t cOrientation, std::int32_t cWeight, std::uint32_t bItalic, std::uint32_t bUnderline, std::uint32_t bStrikeOut, std::uint32_t iCharSet, std::uint32_t iOutPrecision, std::uint32_t iClipPrecision, std::uint32_t iQuality, std::uint32_t iPitchAndFamily, const wchar_t* pszFaceName);
[[nodiscard]] inline std::expected<TFnOrdinal_300, LoadError> ResolveOrdinal_300() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_300>(s_cache, ModuleName, 300U);
}
[[nodiscard]] inline std::expected<HFONT, LoadError> InvokeOrdinal_300(std::int32_t cHeight, std::int32_t cWidth, std::int32_t cEscapement, std::int32_t cOrientation, std::int32_t cWeight, std::uint32_t bItalic, std::uint32_t bUnderline, std::uint32_t bStrikeOut, std::uint32_t iCharSet, std::uint32_t iOutPrecision, std::uint32_t iClipPrecision, std::uint32_t iQuality, std::uint32_t iPitchAndFamily, const wchar_t* pszFaceName) noexcept
{
    const auto fn = ResolveOrdinal_300();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cHeight, cWidth, cEscapement, cOrientation, cWeight, bItalic, bUnderline, bStrikeOut, iCharSet, iOutPrecision, iClipPrecision, iQuality, iPitchAndFamily, pszFaceName);
}
/// @brief Dynamic wrapper for `Ordinal #301` (ord=301 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B | fwd=USER32.DrawTextExW).
using TFnOrdinal_301 = std::int32_t(CBNT_WINAPI*)(HDC hdc, wchar_t* text, std::int32_t cchText, void* rect, std::uint32_t format, void* dtp);
[[nodiscard]] inline std::expected<TFnOrdinal_301, LoadError> ResolveOrdinal_301() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_301>(s_cache, ModuleName, 301U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_301(HDC hdc, wchar_t* text, std::int32_t cchText, void* rect, std::uint32_t format, void* dtp) noexcept
{
    const auto fn = ResolveOrdinal_301();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, text, cchText, rect, format, dtp);
}
/// @brief Dynamic wrapper for `Ordinal #302` (ord=302 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.GetMenuItemInfoW).
using TFnOrdinal_302 = std::int32_t(CBNT_WINAPI*)(HMENU hmenu, std::uint32_t item, std::int32_t fByPosition, void* mii);
[[nodiscard]] inline std::expected<TFnOrdinal_302, LoadError> ResolveOrdinal_302() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_302>(s_cache, ModuleName, 302U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_302(HMENU hmenu, std::uint32_t item, std::int32_t fByPosition, void* mii) noexcept
{
    const auto fn = ResolveOrdinal_302();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hmenu, item, fByPosition, mii);
}
/// @brief Dynamic wrapper for `Ordinal #303` (ord=303 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.InsertMenuItemW).
using TFnOrdinal_303 = std::int32_t(CBNT_WINAPI*)(HMENU hmenu, std::uint32_t item, std::int32_t fByPosition, const void* mi);
[[nodiscard]] inline std::expected<TFnOrdinal_303, LoadError> ResolveOrdinal_303() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_303>(s_cache, ModuleName, 303U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_303(HMENU hmenu, std::uint32_t item, std::int32_t fByPosition, const void* mi) noexcept
{
    const auto fn = ResolveOrdinal_303();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hmenu, item, fByPosition, mi);
}
/// @brief Dynamic wrapper for `Ordinal #304` (ord=304 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=GDI32.CreateMetaFileW).
using TFnOrdinal_304 = HDC(CBNT_WINAPI*)(const wchar_t* pszFile);
[[nodiscard]] inline std::expected<TFnOrdinal_304, LoadError> ResolveOrdinal_304() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_304>(s_cache, ModuleName, 304U);
}
[[nodiscard]] inline std::expected<HDC, LoadError> InvokeOrdinal_304(const wchar_t* pszFile) noexcept
{
    const auto fn = ResolveOrdinal_304();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFile);
}
/// @brief Dynamic wrapper for `Ordinal #305` (ord=305 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=KERNEL32.CreateMutexW).
using TFnOrdinal_305 = HANDLE(CBNT_WINAPI*)(void* mutexAttributes, std::int32_t bInitialOwner, const wchar_t* name);
[[nodiscard]] inline std::expected<TFnOrdinal_305, LoadError> ResolveOrdinal_305() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_305>(s_cache, ModuleName, 305U);
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOrdinal_305(void* mutexAttributes, std::int32_t bInitialOwner, const wchar_t* name) noexcept
{
    const auto fn = ResolveOrdinal_305();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mutexAttributes, bInitialOwner, name);
}
/// @brief Dynamic wrapper for `Ordinal #306` (ord=306 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=KERNEL32.ExpandEnvironmentStringsW).
using TFnOrdinal_306 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* src, wchar_t* dst, std::uint32_t nSize);
[[nodiscard]] inline std::expected<TFnOrdinal_306, LoadError> ResolveOrdinal_306() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_306>(s_cache, ModuleName, 306U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_306(const wchar_t* src, wchar_t* dst, std::uint32_t nSize) noexcept
{
    const auto fn = ResolveOrdinal_306();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(src, dst, nSize);
}
/// @brief Dynamic wrapper for `Ordinal #307` (ord=307 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=KERNEL32.CreateSemaphoreW).
using TFnOrdinal_307 = HANDLE(CBNT_WINAPI*)(void* semaphoreAttributes, std::int32_t lInitialCount, std::int32_t lMaximumCount, const wchar_t* name);
[[nodiscard]] inline std::expected<TFnOrdinal_307, LoadError> ResolveOrdinal_307() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_307>(s_cache, ModuleName, 307U);
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOrdinal_307(void* semaphoreAttributes, std::int32_t lInitialCount, std::int32_t lMaximumCount, const wchar_t* name) noexcept
{
    const auto fn = ResolveOrdinal_307();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(semaphoreAttributes, lInitialCount, lMaximumCount, name);
}
/// @brief Dynamic wrapper for `Ordinal #308` (ord=308 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=KERNEL32.IsBadStringPtrW).
using TFnOrdinal_308 = std::int32_t(CBNT_WINAPI*)(const wchar_t* str, std::uintptr_t ucchMax);
[[nodiscard]] inline std::expected<TFnOrdinal_308, LoadError> ResolveOrdinal_308() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_308>(s_cache, ModuleName, 308U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_308(const wchar_t* str, std::uintptr_t ucchMax) noexcept
{
    const auto fn = ResolveOrdinal_308();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, ucchMax);
}
/// @brief Dynamic wrapper for `Ordinal #309` (ord=309 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=KERNEL32.LoadLibraryW).
using TFnOrdinal_309 = HMODULE(CBNT_WINAPI*)(const wchar_t* libFileName);
[[nodiscard]] inline std::expected<TFnOrdinal_309, LoadError> ResolveOrdinal_309() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_309>(s_cache, ModuleName, 309U);
}
[[nodiscard]] inline std::expected<HMODULE, LoadError> InvokeOrdinal_309(const wchar_t* libFileName) noexcept
{
    const auto fn = ResolveOrdinal_309();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(libFileName);
}
/// @brief Dynamic wrapper for `Ordinal #310` (ord=310 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=KERNEL32.GetTimeFormatW).
using TFnOrdinal_310 = std::int32_t(CBNT_WINAPI*)(std::uint32_t locale, std::uint32_t dwFlags, const void* time, const wchar_t* format, wchar_t* timeStr, std::int32_t cchTime);
[[nodiscard]] inline std::expected<TFnOrdinal_310, LoadError> ResolveOrdinal_310() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_310>(s_cache, ModuleName, 310U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_310(std::uint32_t locale, std::uint32_t dwFlags, const void* time, const wchar_t* format, wchar_t* timeStr, std::int32_t cchTime) noexcept
{
    const auto fn = ResolveOrdinal_310();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(locale, dwFlags, time, format, timeStr, cchTime);
}
/// @brief Dynamic wrapper for `Ordinal #311` (ord=311 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=KERNEL32.GetDateFormatW).
using TFnOrdinal_311 = std::int32_t(CBNT_WINAPI*)(std::uint32_t locale, std::uint32_t dwFlags, const void* date, const wchar_t* format, wchar_t* dateStr, std::int32_t cchDate);
[[nodiscard]] inline std::expected<TFnOrdinal_311, LoadError> ResolveOrdinal_311() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_311>(s_cache, ModuleName, 311U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_311(std::uint32_t locale, std::uint32_t dwFlags, const void* date, const wchar_t* format, wchar_t* dateStr, std::int32_t cchDate) noexcept
{
    const auto fn = ResolveOrdinal_311();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(locale, dwFlags, date, format, dateStr, cchDate);
}
/// @brief Dynamic wrapper for `Ordinal #312` (ord=312 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=KERNEL32.GetPrivateProfileStringW).
using TFnOrdinal_312 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* appName, const wchar_t* keyName, const wchar_t* wideText, wchar_t* returnedString, std::uint32_t nSize, const wchar_t* fileName);
[[nodiscard]] inline std::expected<TFnOrdinal_312, LoadError> ResolveOrdinal_312() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_312>(s_cache, ModuleName, 312U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_312(const wchar_t* appName, const wchar_t* keyName, const wchar_t* wideText, wchar_t* returnedString, std::uint32_t nSize, const wchar_t* fileName) noexcept
{
    const auto fn = ResolveOrdinal_312();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(appName, keyName, wideText, returnedString, nSize, fileName);
}
/// @brief Dynamic wrapper for `Ordinal #313` (ord=313 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=SHELL32.SHGetFileInfoW).
using TFnOrdinal_313 = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* pszPath, std::uint32_t dwFileAttributes, void* psfi, std::uint32_t cbFileInfo, std::uint32_t uFlags);
[[nodiscard]] inline std::expected<TFnOrdinal_313, LoadError> ResolveOrdinal_313() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_313>(s_cache, ModuleName, 313U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_313(const wchar_t* pszPath, std::uint32_t dwFileAttributes, void* psfi, std::uint32_t cbFileInfo, std::uint32_t uFlags) noexcept
{
    const auto fn = ResolveOrdinal_313();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, dwFileAttributes, psfi, cbFileInfo, uFlags);
}
/// @brief Dynamic wrapper for `Ordinal #314` (ord=314 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=USER32.RegisterClassExW).
using TFnOrdinal_314 = std::uint16_t(CBNT_WINAPI*)(const void* inputBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_314, LoadError> ResolveOrdinal_314() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_314>(s_cache, ModuleName, 314U);
}
[[nodiscard]] inline std::expected<std::uint16_t, LoadError> InvokeOrdinal_314(const void* inputBuffer) noexcept
{
    const auto fn = ResolveOrdinal_314();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}
/// @brief Dynamic wrapper for `Ordinal #315` (ord=315 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=USER32.GetClassInfoExW).
using TFnOrdinal_315 = std::int32_t(CBNT_WINAPI*)(HINSTANCE hInstance, const wchar_t* wideText, void* wndClassEx);
[[nodiscard]] inline std::expected<TFnOrdinal_315, LoadError> ResolveOrdinal_315() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_315>(s_cache, ModuleName, 315U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_315(HINSTANCE hInstance, const wchar_t* wideText, void* wndClassEx) noexcept
{
    const auto fn = ResolveOrdinal_315();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInstance, wideText, wndClassEx);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=316 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_316 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t flags, std::uintptr_t contextValue22, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_316, LoadError> ResolveOrdinal_316() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_316>(s_cache, ModuleName, 316U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_316(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t flags, std::uintptr_t contextValue22, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_316();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, flags, contextValue22, value);
}
/// @brief RSDS shlwapi.pdb IShellFolder_ParseDisplayName (28B stdcall). (ord=317 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_317 = std::int32_t(CBNT_WINAPI*)(void* shellFolder, HWND ownerWindow, void* bindCtx, wchar_t* displayName, std::uint32_t* eatenChars, void** outItemIdList, std::uint32_t* attributes);
[[nodiscard]] inline std::expected<TFnOrdinal_317, LoadError> ResolveOrdinal_317() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_317>(s_cache, ModuleName, 317U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_317(void* shellFolder, HWND ownerWindow, void* bindCtx, wchar_t* displayName, std::uint32_t* eatenChars, void** outItemIdList, std::uint32_t* attributes) noexcept
{
    const auto fn = ResolveOrdinal_317();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(shellFolder, ownerWindow, bindCtx, displayName, eatenChars, outItemIdList, attributes);
}
/// @brief Dynamic wrapper for `Ordinal #318` (ord=318 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=SHELL32.DragQueryFileW).
using TFnOrdinal_318 = std::uint32_t(CBNT_WINAPI*)(void* hDrop, std::uint32_t iFile, wchar_t* file, std::uint32_t cch);
[[nodiscard]] inline std::expected<TFnOrdinal_318, LoadError> ResolveOrdinal_318() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_318>(s_cache, ModuleName, 318U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_318(void* hDrop, std::uint32_t iFile, wchar_t* file, std::uint32_t cch) noexcept
{
    const auto fn = ResolveOrdinal_318();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDrop, iFile, file, cch);
}
/// @brief Dynamic wrapper for `Ordinal #319` (ord=319 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.FindWindowExW).
using TFnOrdinal_319 = HWND(CBNT_WINAPI*)(HWND hWndParent, HWND hWndChildAfter, const wchar_t* wideText, const wchar_t* window);
[[nodiscard]] inline std::expected<TFnOrdinal_319, LoadError> ResolveOrdinal_319() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_319>(s_cache, ModuleName, 319U);
}
[[nodiscard]] inline std::expected<HWND, LoadError> InvokeOrdinal_319(HWND hWndParent, HWND hWndChildAfter, const wchar_t* wideText, const wchar_t* window) noexcept
{
    const auto fn = ResolveOrdinal_319();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWndParent, hWndChildAfter, wideText, window);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#454); intentionally absent from live runtime. (ord=320 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#454)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_320Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 320U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#455); intentionally absent from live runtime. (ord=321 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#455)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_321Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 321U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#456); intentionally absent from live runtime. (ord=322 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#456)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_322Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 322U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#457); intentionally absent from live runtime. (ord=323 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#457)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_323Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 323U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#458); intentionally absent from live runtime. (ord=324 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#458)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_324Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 324U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#459); intentionally absent from live runtime. (ord=325 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#459)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_325Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 325U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#460); intentionally absent from live runtime. (ord=326 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#460)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_326Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 326U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#461); intentionally absent from live runtime. (ord=327 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#461)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_327Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 327U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#462); intentionally absent from live runtime. (ord=328 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#462)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_328Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 328U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#463); intentionally absent from live runtime. (ord=329 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#463)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_329Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 329U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#464); intentionally absent from live runtime. (ord=330 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#464)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_330Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 330U);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=331 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_331 = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* text, wchar_t* buffer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_331, LoadError> ResolveOrdinal_331() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_331>(s_cache, ModuleName, 331U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_331(const wchar_t* text, wchar_t* buffer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_331();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, buffer, flags);
}
/// @brief Dynamic wrapper for `Ordinal #332` (ord=332 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.CallMsgFilterW).
using TFnOrdinal_332 = std::int32_t(CBNT_WINAPI*)(void* msg, std::int32_t nCode);
[[nodiscard]] inline std::expected<TFnOrdinal_332, LoadError> ResolveOrdinal_332() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_332>(s_cache, ModuleName, 332U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_332(void* msg, std::int32_t nCode) noexcept
{
    const auto fn = ResolveOrdinal_332();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(msg, nCode);
}
/// @brief Dynamic wrapper for `Ordinal #333` (ord=333 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=SHELL32.SHBrowseForFolderW).
using TFnOrdinal_333 = void*(CBNT_WINAPI*)(void* bitmapInfo);
[[nodiscard]] inline std::expected<TFnOrdinal_333, LoadError> ResolveOrdinal_333() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_333>(s_cache, ModuleName, 333U);
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeOrdinal_333(void* bitmapInfo) noexcept
{
    const auto fn = ResolveOrdinal_333();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bitmapInfo);
}
/// @brief Dynamic wrapper for `Ordinal #334` (ord=334 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=SHELL32.SHGetPathFromIDListW).
using TFnOrdinal_334 = std::int32_t(CBNT_WINAPI*)(const void* pidl, wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnOrdinal_334, LoadError> ResolveOrdinal_334() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_334>(s_cache, ModuleName, 334U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_334(const void* pidl, wchar_t* pszPath) noexcept
{
    const auto fn = ResolveOrdinal_334();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl, pszPath);
}
/// @brief Dynamic wrapper for `Ordinal #335` (ord=335 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=SHELL32.ShellExecuteExW).
using TFnOrdinal_335 = std::int32_t(CBNT_WINAPI*)(void* pExecInfo);
[[nodiscard]] inline std::expected<TFnOrdinal_335, LoadError> ResolveOrdinal_335() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_335>(s_cache, ModuleName, 335U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_335(void* pExecInfo) noexcept
{
    const auto fn = ResolveOrdinal_335();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pExecInfo);
}
/// @brief Dynamic wrapper for `Ordinal #336` (ord=336 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=SHELL32.SHFileOperationW).
using TFnOrdinal_336 = std::int32_t(CBNT_WINAPI*)(void* fileOp);
[[nodiscard]] inline std::expected<TFnOrdinal_336, LoadError> ResolveOrdinal_336() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_336>(s_cache, ModuleName, 336U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_336(void* fileOp) noexcept
{
    const auto fn = ResolveOrdinal_336();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileOp);
}
/// @brief Dynamic wrapper for `Ordinal #337` (ord=337 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=SHELL32.ExtractIconExW).
using TFnOrdinal_337 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* file, std::int32_t nIconIndex, void* phiconLarge, void* phiconSmall, std::uint32_t nIcons);
[[nodiscard]] inline std::expected<TFnOrdinal_337, LoadError> ResolveOrdinal_337() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_337>(s_cache, ModuleName, 337U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_337(const wchar_t* file, std::int32_t nIconIndex, void* phiconLarge, void* phiconSmall, std::uint32_t nIcons) noexcept
{
    const auto fn = ResolveOrdinal_337();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, nIconIndex, phiconLarge, phiconSmall, nIcons);
}
/// @brief Dynamic wrapper for `Ordinal #338` (ord=338 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=KERNEL32.SetFileAttributesW).
using TFnOrdinal_338 = std::int32_t(CBNT_WINAPI*)(const wchar_t* fileName, std::uint32_t dwFileAttributes);
[[nodiscard]] inline std::expected<TFnOrdinal_338, LoadError> ResolveOrdinal_338() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_338>(s_cache, ModuleName, 338U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_338(const wchar_t* fileName, std::uint32_t dwFileAttributes) noexcept
{
    const auto fn = ResolveOrdinal_338();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, dwFileAttributes);
}
/// @brief Dynamic wrapper for `Ordinal #339` (ord=339 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=KERNEL32.GetNumberFormatW).
using TFnOrdinal_339 = std::int32_t(CBNT_WINAPI*)(std::uint32_t locale, std::uint32_t dwFlags, const wchar_t* value, const void* format, wchar_t* numberStr, std::int32_t cchNumber);
[[nodiscard]] inline std::expected<TFnOrdinal_339, LoadError> ResolveOrdinal_339() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_339>(s_cache, ModuleName, 339U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_339(std::uint32_t locale, std::uint32_t dwFlags, const wchar_t* value, const void* format, wchar_t* numberStr, std::int32_t cchNumber) noexcept
{
    const auto fn = ResolveOrdinal_339();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(locale, dwFlags, value, format, numberStr, cchNumber);
}
/// @brief Dynamic wrapper for `Ordinal #340` (ord=340 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.MessageBoxW).
using TFnOrdinal_340 = std::int32_t(CBNT_WINAPI*)(HWND hWnd, const wchar_t* text, const wchar_t* caption, std::uint32_t uType);
[[nodiscard]] inline std::expected<TFnOrdinal_340, LoadError> ResolveOrdinal_340() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_340>(s_cache, ModuleName, 340U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_340(HWND hWnd, const wchar_t* text, const wchar_t* caption, std::uint32_t uType) noexcept
{
    const auto fn = ResolveOrdinal_340();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, text, caption, uType);
}
/// @brief Dynamic wrapper for `Ordinal #341` (ord=341 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=KERNEL32.FindNextFileW).
using TFnOrdinal_341 = std::int32_t(CBNT_WINAPI*)(HANDLE hFindFile, void* findFileData);
[[nodiscard]] inline std::expected<TFnOrdinal_341, LoadError> ResolveOrdinal_341() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_341>(s_cache, ModuleName, 341U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_341(HANDLE hFindFile, void* findFileData) noexcept
{
    const auto fn = ResolveOrdinal_341();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hFindFile, findFileData);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=342 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_342 = std::uintptr_t(CBNT_WINAPI*)(std::int64_t* outInt64, std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_342, LoadError> ResolveOrdinal_342() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_342>(s_cache, ModuleName, 342U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_342(std::int64_t* outInt64, std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveOrdinal_342();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outInt64, contextValue, contextValue2);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#166); intentionally absent from live runtime. (ord=343 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#166)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_343Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 343U);
}
/// @brief RSDS shlwapi.pdb SHRegGetCLSIDKey (24B stdcall). (ord=344 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_344 = std::int32_t(CBNT_WINAPI*)(const GUID* clsid, const wchar_t* subKey, std::int32_t create, std::int32_t perUser, std::uint32_t samDesired, HKEY* outKey);
[[nodiscard]] inline std::expected<TFnOrdinal_344, LoadError> ResolveOrdinal_344() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_344>(s_cache, ModuleName, 344U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_344(const GUID* clsid, const wchar_t* subKey, std::int32_t create, std::int32_t perUser, std::uint32_t samDesired, HKEY* outKey) noexcept
{
    const auto fn = ResolveOrdinal_344();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, subKey, create, perUser, samDesired, outKey);
}
/// @brief Cross-DLL semantic thunk matching RegDeleteValueW (exact x86_bytes=8). (ord=347 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_347 = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* valueName);
[[nodiscard]] inline std::expected<TFnOrdinal_347, LoadError> ResolveOrdinal_347() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_347>(s_cache, ModuleName, 347U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_347(HKEY hKey, const wchar_t* valueName) noexcept
{
    const auto fn = ResolveOrdinal_347();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, valueName);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=348 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_348 = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, char* ansiBuffer, const std::uint16_t* inputWords, char* ansiBuffer2, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_348, LoadError> ResolveOrdinal_348() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_348>(s_cache, ModuleName, 348U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_348(wchar_t* buffer, char* ansiBuffer, const std::uint16_t* inputWords, char* ansiBuffer2, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_348();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, ansiBuffer, inputWords, ansiBuffer2, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=349 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_349 = std::uintptr_t(CBNT_WINAPI*)(char* ansiBuffer, const char* ansiText, const char* ansiText2, char* ansiBuffer2, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_349, LoadError> ResolveOrdinal_349() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_349>(s_cache, ModuleName, 349U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_349(char* ansiBuffer, const char* ansiText, const char* ansiText2, char* ansiBuffer2, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_349();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiBuffer, ansiText, ansiText2, ansiBuffer2, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=350 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_350 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* text, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_350, LoadError> ResolveOrdinal_350() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_350>(s_cache, ModuleName, 350U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_350(const wchar_t* text, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_350();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=351 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_351 = std::int32_t(CBNT_WINAPI*)(const wchar_t* text, std::uint32_t flags, std::uint32_t flags2, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_351, LoadError> ResolveOrdinal_351() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_351>(s_cache, ModuleName, 351U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_351(const wchar_t* text, std::uint32_t flags, std::uint32_t flags2, void* context) noexcept
{
    const auto fn = ResolveOrdinal_351();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, flags, flags2, context);
}
/// @brief Cross-DLL semantic thunk matching VerQueryValueW (exact x86_bytes=16). (ord=352 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_352 = std::int32_t(CBNT_WINAPI*)(const void* pBlock, const wchar_t* subBlock, void* buffer, std::uint32_t* puLen);
[[nodiscard]] inline std::expected<TFnOrdinal_352, LoadError> ResolveOrdinal_352() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_352>(s_cache, ModuleName, 352U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_352(const void* pBlock, const wchar_t* subBlock, void* buffer, std::uint32_t* puLen) noexcept
{
    const auto fn = ResolveOrdinal_352();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pBlock, subBlock, buffer, puLen);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=355 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_355 = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_355, LoadError> ResolveOrdinal_355() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_355>(s_cache, ModuleName, 355U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_355(void* context, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_355();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, flags);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#167); intentionally absent from live runtime. (ord=356 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#167)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_356Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 356U);
}
/// @brief Dynamic wrapper for `Ordinal #357` (ord=357 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=SHELL32.SHGetNewLinkInfoW).
using TFnOrdinal_357 = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszLinkTo, const wchar_t* pszDir, wchar_t* pszName, std::int32_t* pfMustCopy, std::uint32_t uFlags);
[[nodiscard]] inline std::expected<TFnOrdinal_357, LoadError> ResolveOrdinal_357() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_357>(s_cache, ModuleName, 357U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_357(const wchar_t* pszLinkTo, const wchar_t* pszDir, wchar_t* pszName, std::int32_t* pfMustCopy, std::uint32_t uFlags) noexcept
{
    const auto fn = ResolveOrdinal_357();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszLinkTo, pszDir, pszName, pfMustCopy, uFlags);
}
/// @brief Dynamic wrapper for `Ordinal #358` (ord=358 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=SHELL32.SHDefExtractIconW).
using TFnOrdinal_358 = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszIconFile, std::int32_t iIndex, std::uint32_t uFlags, void* phiconLarge, void* phiconSmall, std::uint32_t nIconSize);
[[nodiscard]] inline std::expected<TFnOrdinal_358, LoadError> ResolveOrdinal_358() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_358>(s_cache, ModuleName, 358U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_358(const wchar_t* pszIconFile, std::int32_t iIndex, std::uint32_t uFlags, void* phiconLarge, void* phiconSmall, std::uint32_t nIconSize) noexcept
{
    const auto fn = ResolveOrdinal_358();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIconFile, iIndex, uFlags, phiconLarge, phiconSmall, nIconSize);
}
/// @brief Dynamic wrapper for `Ordinal #359` (ord=359 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=KERNEL32.OpenEventW).
using TFnOrdinal_359 = HANDLE(CBNT_WINAPI*)(std::uint32_t dwDesiredAccess, std::int32_t bInheritHandle, const wchar_t* name);
[[nodiscard]] inline std::expected<TFnOrdinal_359, LoadError> ResolveOrdinal_359() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_359>(s_cache, ModuleName, 359U);
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeOrdinal_359(std::uint32_t dwDesiredAccess, std::int32_t bInheritHandle, const wchar_t* name) noexcept
{
    const auto fn = ResolveOrdinal_359();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwDesiredAccess, bInheritHandle, name);
}
/// @brief Dynamic wrapper for `Ordinal #360` (ord=360 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=KERNEL32.RemoveDirectoryW).
using TFnOrdinal_360 = std::int32_t(CBNT_WINAPI*)(const wchar_t* pathName);
[[nodiscard]] inline std::expected<TFnOrdinal_360, LoadError> ResolveOrdinal_360() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_360>(s_cache, ModuleName, 360U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_360(const wchar_t* pathName) noexcept
{
    const auto fn = ResolveOrdinal_360();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pathName);
}
/// @brief Dynamic wrapper for `Ordinal #361` (ord=361 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=KERNEL32.GetShortPathNameW).
using TFnOrdinal_361 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* longPath, wchar_t* shortPath, std::uint32_t cchBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_361, LoadError> ResolveOrdinal_361() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_361>(s_cache, ModuleName, 361U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_361(const wchar_t* longPath, wchar_t* shortPath, std::uint32_t cchBuffer) noexcept
{
    const auto fn = ResolveOrdinal_361();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(longPath, shortPath, cchBuffer);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#465); intentionally absent from live runtime. (ord=362 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#465)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_362Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 362U);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=363 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_363 = std::int32_t(CBNT_WINAPI*)(HWND window, std::int64_t* outInt64, std::uintptr_t contextValue, const char* ansiText);
[[nodiscard]] inline std::expected<TFnOrdinal_363, LoadError> ResolveOrdinal_363() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_363>(s_cache, ModuleName, 363U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_363(HWND window, std::int64_t* outInt64, std::uintptr_t contextValue, const char* ansiText) noexcept
{
    const auto fn = ResolveOrdinal_363();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, outInt64, contextValue, ansiText);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=364 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_364 = std::uintptr_t(CBNT_WINAPI*)(const char* ansiText, char* ansiBuffer, std::size_t size);
[[nodiscard]] inline std::expected<TFnOrdinal_364, LoadError> ResolveOrdinal_364() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_364>(s_cache, ModuleName, 364U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_364(const char* ansiText, char* ansiBuffer, std::size_t size) noexcept
{
    const auto fn = ResolveOrdinal_364();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiText, ansiBuffer, size);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=365 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_365 = std::int32_t(CBNT_WINAPI*)(const wchar_t* text, char* ansiBuffer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_365, LoadError> ResolveOrdinal_365() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_365>(s_cache, ModuleName, 365U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_365(const wchar_t* text, char* ansiBuffer, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_365();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, ansiBuffer, value);
}
/// @brief Cross-DLL semantic thunk matching RegEnumValueW (exact x86_bytes=32). (ord=366 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B)
using TFnOrdinal_366 = std::int32_t(CBNT_WINAPI*)(HKEY hKey, std::uint32_t dwIndex, wchar_t* valueName, std::uint32_t* valueName2, std::uint32_t* reserved, std::uint32_t* type, std::uint8_t* data, std::uint32_t* data2);
[[nodiscard]] inline std::expected<TFnOrdinal_366, LoadError> ResolveOrdinal_366() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_366>(s_cache, ModuleName, 366U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_366(HKEY hKey, std::uint32_t dwIndex, wchar_t* valueName, std::uint32_t* valueName2, std::uint32_t* reserved, std::uint32_t* type, std::uint8_t* data, std::uint32_t* data2) noexcept
{
    const auto fn = ResolveOrdinal_366();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, dwIndex, valueName, valueName2, reserved, type, data, data2);
}
/// @brief Dynamic wrapper for `Ordinal #367` (ord=367 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=KERNEL32.WritePrivateProfileStructW).
using TFnOrdinal_367 = std::int32_t(CBNT_WINAPI*)(const wchar_t* section, const wchar_t* key, void* context, std::uint32_t uSizeStruct, const wchar_t* szFile);
[[nodiscard]] inline std::expected<TFnOrdinal_367, LoadError> ResolveOrdinal_367() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_367>(s_cache, ModuleName, 367U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_367(const wchar_t* section, const wchar_t* key, void* context, std::uint32_t uSizeStruct, const wchar_t* szFile) noexcept
{
    const auto fn = ResolveOrdinal_367();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(section, key, context, uSizeStruct, szFile);
}
/// @brief Dynamic wrapper for `Ordinal #368` (ord=368 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=KERNEL32.GetPrivateProfileStructW).
using TFnOrdinal_368 = std::int32_t(CBNT_WINAPI*)(const wchar_t* section, const wchar_t* key, void* context, std::uint32_t uSizeStruct, const wchar_t* szFile);
[[nodiscard]] inline std::expected<TFnOrdinal_368, LoadError> ResolveOrdinal_368() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_368>(s_cache, ModuleName, 368U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_368(const wchar_t* section, const wchar_t* key, void* context, std::uint32_t uSizeStruct, const wchar_t* szFile) noexcept
{
    const auto fn = ResolveOrdinal_368();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(section, key, context, uSizeStruct, szFile);
}
/// @brief Dynamic wrapper for `Ordinal #369` (ord=369 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B | fwd=KERNEL32.CreateProcessW).
using TFnOrdinal_369 = std::int32_t(CBNT_WINAPI*)(const wchar_t* applicationName, wchar_t* commandLine, void* processAttributes, void* threadAttributes, std::int32_t bInheritHandles, std::uint32_t dwCreationFlags, void* environment, const wchar_t* currentDirectory, void* startupInfo, void* processInformation);
[[nodiscard]] inline std::expected<TFnOrdinal_369, LoadError> ResolveOrdinal_369() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_369>(s_cache, ModuleName, 369U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_369(const wchar_t* applicationName, wchar_t* commandLine, void* processAttributes, void* threadAttributes, std::int32_t bInheritHandles, std::uint32_t dwCreationFlags, void* environment, const wchar_t* currentDirectory, void* startupInfo, void* processInformation) noexcept
{
    const auto fn = ResolveOrdinal_369();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(applicationName, commandLine, processAttributes, threadAttributes, bInheritHandles, dwCreationFlags, environment, currentDirectory, startupInfo, processInformation);
}
/// @brief Dynamic wrapper for `Ordinal #370` (ord=370 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=SHELL32.ExtractIconW).
using TFnOrdinal_370 = HICON(CBNT_WINAPI*)(HINSTANCE hInst, const wchar_t* pszExeFileName, std::uint32_t nIconIndex);
[[nodiscard]] inline std::expected<TFnOrdinal_370, LoadError> ResolveOrdinal_370() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_370>(s_cache, ModuleName, 370U);
}
[[nodiscard]] inline std::expected<HICON, LoadError> InvokeOrdinal_370(HINSTANCE hInst, const wchar_t* pszExeFileName, std::uint32_t nIconIndex) noexcept
{
    const auto fn = ResolveOrdinal_370();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInst, pszExeFileName, nIconIndex);
}
/// @brief Dynamic wrapper for `Ordinal #371` (ord=371 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.DdeInitializeW).
using TFnOrdinal_371 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pidInst, void* pfnCallback, std::uint32_t afCmd, std::uint32_t ulRes);
[[nodiscard]] inline std::expected<TFnOrdinal_371, LoadError> ResolveOrdinal_371() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_371>(s_cache, ModuleName, 371U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_371(std::uint32_t* pidInst, void* pfnCallback, std::uint32_t afCmd, std::uint32_t ulRes) noexcept
{
    const auto fn = ResolveOrdinal_371();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidInst, pfnCallback, afCmd, ulRes);
}
/// @brief Dynamic wrapper for `Ordinal #372` (ord=372 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=USER32.DdeCreateStringHandleW).
using TFnOrdinal_372 = HSZ(CBNT_WINAPI*)(std::uint32_t idInst, const wchar_t* psz, std::int32_t iCodePage);
[[nodiscard]] inline std::expected<TFnOrdinal_372, LoadError> ResolveOrdinal_372() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_372>(s_cache, ModuleName, 372U);
}
[[nodiscard]] inline std::expected<HSZ, LoadError> InvokeOrdinal_372(std::uint32_t idInst, const wchar_t* psz, std::int32_t iCodePage) noexcept
{
    const auto fn = ResolveOrdinal_372();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(idInst, psz, iCodePage);
}
/// @brief Dynamic wrapper for `Ordinal #373` (ord=373 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=USER32.DdeQueryStringW).
using TFnOrdinal_373 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t idInst, HSZ hsz, wchar_t* psz, std::uint32_t cchMax, std::int32_t iCodePage);
[[nodiscard]] inline std::expected<TFnOrdinal_373, LoadError> ResolveOrdinal_373() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_373>(s_cache, ModuleName, 373U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_373(std::uint32_t idInst, HSZ hsz, wchar_t* psz, std::uint32_t cchMax, std::int32_t iCodePage) noexcept
{
    const auto fn = ResolveOrdinal_373();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(idInst, hsz, psz, cchMax, iCodePage);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#344); intentionally absent from live runtime. (ord=374 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#344)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_374Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 374U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#345); intentionally absent from live runtime. (ord=375 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#345)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_375Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 375U);
}
/// @brief Dynamic wrapper for `Ordinal #376` (ord=376 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B | fwd=KERNEL32.GetThreadUILanguage).
using TFnOrdinal_376 = std::uint16_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_376, LoadError> ResolveOrdinal_376() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_376>(s_cache, ModuleName, 376U);
}
[[nodiscard]] inline std::expected<std::uint16_t, LoadError> InvokeOrdinal_376() noexcept
{
    const auto fn = ResolveOrdinal_376();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `Ordinal #379` (ord=379 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=SHELL32.Shell_GetCachedImageIndexW).
using TFnOrdinal_379 = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszIconPath, std::int32_t iIconIndex, std::uint32_t uIconFlags);
[[nodiscard]] inline std::expected<TFnOrdinal_379, LoadError> ResolveOrdinal_379() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_379>(s_cache, ModuleName, 379U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_379(const wchar_t* pszIconPath, std::int32_t iIconIndex, std::uint32_t uIconFlags) noexcept
{
    const auto fn = ResolveOrdinal_379();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIconPath, iIconIndex, uIconFlags);
}
/// @brief Dynamic wrapper for `Ordinal #380` (ord=380 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=SHELL32.Shell_GetCachedImageIndexA).
using TFnOrdinal_380 = std::int32_t(CBNT_WINAPI*)(const char* pszIconPath, std::int32_t iIconIndex, std::uint32_t uIconFlags);
[[nodiscard]] inline std::expected<TFnOrdinal_380, LoadError> ResolveOrdinal_380() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_380>(s_cache, ModuleName, 380U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_380(const char* pszIconPath, std::int32_t iIconIndex, std::uint32_t uIconFlags) noexcept
{
    const auto fn = ResolveOrdinal_380();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIconPath, iIconIndex, uIconFlags);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=381 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_381 = std::int32_t(CBNT_WINAPI*)(HKEY key, HKEY key2);
[[nodiscard]] inline std::expected<TFnOrdinal_381, LoadError> ResolveOrdinal_381() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_381>(s_cache, ModuleName, 381U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_381(HKEY key, HKEY key2) noexcept
{
    const auto fn = ResolveOrdinal_381();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, key2);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=382 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_382 = std::uintptr_t(CBNT_WINAPI*)(HWND window);
[[nodiscard]] inline std::expected<TFnOrdinal_382, LoadError> ResolveOrdinal_382() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_382>(s_cache, ModuleName, 382U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_382(HWND window) noexcept
{
    const auto fn = ResolveOrdinal_382();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=383 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_383 = std::int32_t(CBNT_WINAPI*)(HWND window, char* ansiBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_383, LoadError> ResolveOrdinal_383() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_383>(s_cache, ModuleName, 383U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_383(HWND window, char* ansiBuffer) noexcept
{
    const auto fn = ResolveOrdinal_383();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, ansiBuffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=384 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_384 = std::uintptr_t(CBNT_WINAPI*)(HWND window);
[[nodiscard]] inline std::expected<TFnOrdinal_384, LoadError> ResolveOrdinal_384() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_384>(s_cache, ModuleName, 384U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_384(HWND window) noexcept
{
    const auto fn = ResolveOrdinal_384();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#338); intentionally absent from live runtime. (ord=385 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#338)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_385Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 385U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#339); intentionally absent from live runtime. (ord=386 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#339)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_386Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 386U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#340); intentionally absent from live runtime. (ord=387 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#340)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_387Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 387U);
}
/// @brief Forwards to `COMDLG32.GetSaveFileNameW` (official Win11 SDK um/commdlg.h). (ord=389 | minBuild=26100 | abi=manual_oracle_verified | fwd=COMDLG32.GetSaveFileNameW)
using TFnOrdinal_389 = std::int32_t(CBNT_WINAPI*)(void* openFileName);
[[nodiscard]] inline std::expected<TFnOrdinal_389, LoadError> ResolveOrdinal_389() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_389>(s_cache, ModuleName, 389U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_389(void* openFileName) noexcept
{
    const auto fn = ResolveOrdinal_389();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openFileName);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#209); intentionally absent from live runtime. (ord=390 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#209)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_390Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 390U);
}
/// @brief Dynamic wrapper for `Ordinal #391` (ord=391 | minBuild=26100 | abi=sdk_header_no_wow | fwd=MPR.WNetGetLastErrorW).
using TFnOrdinal_391 = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* error, wchar_t* errorBuf, std::uint32_t nErrorBufSize, wchar_t* nameBuf, std::uint32_t nNameBufSize);
[[nodiscard]] inline std::expected<TFnOrdinal_391, LoadError> ResolveOrdinal_391() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_391>(s_cache, ModuleName, 391U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_391(std::uint32_t* error, wchar_t* errorBuf, std::uint32_t nErrorBufSize, wchar_t* nameBuf, std::uint32_t nNameBufSize) noexcept
{
    const auto fn = ResolveOrdinal_391();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(error, errorBuf, nErrorBufSize, nameBuf, nNameBufSize);
}
/// @brief Dynamic wrapper for `Ordinal #392` (ord=392 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=USER32.EndDialog).
using TFnOrdinal_392 = std::int32_t(CBNT_WINAPI*)(HWND hDlg, std::intptr_t nResult);
[[nodiscard]] inline std::expected<TFnOrdinal_392, LoadError> ResolveOrdinal_392() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_392>(s_cache, ModuleName, 392U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_392(HWND hDlg, std::intptr_t nResult) noexcept
{
    const auto fn = ResolveOrdinal_392();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDlg, nResult);
}
/// @brief Dynamic wrapper for `Ordinal #393` (ord=393 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B | fwd=USER32.CreateDialogIndirectParamW).
using TFnOrdinal_393 = HWND(CBNT_WINAPI*)(HINSTANCE hInstance, const void* inputBuffer, HWND hWndParent, void* dialogFunc, std::intptr_t dwInitParam);
[[nodiscard]] inline std::expected<TFnOrdinal_393, LoadError> ResolveOrdinal_393() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_393>(s_cache, ModuleName, 393U);
}
[[nodiscard]] inline std::expected<HWND, LoadError> InvokeOrdinal_393(HINSTANCE hInstance, const void* inputBuffer, HWND hWndParent, void* dialogFunc, std::intptr_t dwInitParam) noexcept
{
    const auto fn = ResolveOrdinal_393();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hInstance, inputBuffer, hWndParent, dialogFunc, dwInitParam);
}
/// @brief Dynamic wrapper for `Ordinal #394` (ord=394 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=SHELL32.SHChangeNotify).
using TFnOrdinal_394 = void(CBNT_WINAPI*)(std::int32_t wEventId, std::uint32_t uFlags, const void* dwItem1, const void* dwItem2);
[[nodiscard]] inline std::expected<TFnOrdinal_394, LoadError> ResolveOrdinal_394() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_394>(s_cache, ModuleName, 394U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_394(std::int32_t wEventId, std::uint32_t uFlags, const void* dwItem1, const void* dwItem2) noexcept
{
    const auto fn = ResolveOrdinal_394();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(wEventId, uFlags, dwItem1, dwItem2);
    return {};
}
/// @brief Dynamic wrapper for `Ordinal #395` (ord=395 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.WinHelpA).
using TFnOrdinal_395 = std::int32_t(CBNT_WINAPI*)(HWND hWndMain, const char* help, std::uint32_t uCommand, std::uintptr_t dwData);
[[nodiscard]] inline std::expected<TFnOrdinal_395, LoadError> ResolveOrdinal_395() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_395>(s_cache, ModuleName, 395U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_395(HWND hWndMain, const char* help, std::uint32_t uCommand, std::uintptr_t dwData) noexcept
{
    const auto fn = ResolveOrdinal_395();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWndMain, help, uCommand, dwData);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#320); intentionally absent from live runtime. (ord=396 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#320)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_396Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 396U);
}
/// @brief Dynamic wrapper for `Ordinal #397` (ord=397 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B | fwd=USER32.WinHelpW).
using TFnOrdinal_397 = std::int32_t(CBNT_WINAPI*)(HWND hWndMain, const wchar_t* help, std::uint32_t uCommand, std::uintptr_t dwData);
[[nodiscard]] inline std::expected<TFnOrdinal_397, LoadError> ResolveOrdinal_397() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_397>(s_cache, ModuleName, 397U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_397(HWND hWndMain, const wchar_t* help, std::uint32_t uCommand, std::uintptr_t dwData) noexcept
{
    const auto fn = ResolveOrdinal_397();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWndMain, help, uCommand, dwData);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#321); intentionally absent from live runtime. (ord=398 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#321)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_398Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 398U);
}
/// @brief Cross-DLL semantic thunk matching StrCpyNXA (exact x86_bytes=12). (ord=399 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_399 = std::uint8_t*(CBNT_WINAPI*)(std::uint8_t* outputBytes, std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_399, LoadError> ResolveOrdinal_399() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_399>(s_cache, ModuleName, 399U);
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeOrdinal_399(std::uint8_t* outputBytes, std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_399();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBytes, contextValue, value);
}
/// @brief Cross-DLL semantic thunk matching StrCpyNXW (exact x86_bytes=12). (ord=400 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_400 = std::uint16_t*(CBNT_WINAPI*)(wchar_t* pszDst, const wchar_t* pszSrc, std::int32_t cchMax);
[[nodiscard]] inline std::expected<TFnOrdinal_400, LoadError> ResolveOrdinal_400() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_400>(s_cache, ModuleName, 400U);
}
[[nodiscard]] inline std::expected<std::uint16_t*, LoadError> InvokeOrdinal_400(wchar_t* pszDst, const wchar_t* pszSrc, std::int32_t cchMax) noexcept
{
    const auto fn = ResolveOrdinal_400();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDst, pszSrc, cchMax);
}
/// @brief Forwards to `COMDLG32.PageSetupDlgW` (official Win11 SDK um/commdlg.h). (ord=401 | minBuild=26100 | abi=manual_oracle_verified | fwd=COMDLG32.PageSetupDlgW)
using TFnOrdinal_401 = std::int32_t(CBNT_WINAPI*)(void* pageSetupDlg);
[[nodiscard]] inline std::expected<TFnOrdinal_401, LoadError> ResolveOrdinal_401() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_401>(s_cache, ModuleName, 401U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_401(void* pageSetupDlg) noexcept
{
    const auto fn = ResolveOrdinal_401();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pageSetupDlg);
}
/// @brief Forwards to `COMDLG32.PrintDlgW` (official Win11 SDK um/commdlg.h). (ord=402 | minBuild=26100 | abi=manual_oracle_verified | fwd=COMDLG32.PrintDlgW)
using TFnOrdinal_402 = std::int32_t(CBNT_WINAPI*)(void* printDlg);
[[nodiscard]] inline std::expected<TFnOrdinal_402, LoadError> ResolveOrdinal_402() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_402>(s_cache, ModuleName, 402U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_402(void* printDlg) noexcept
{
    const auto fn = ResolveOrdinal_402();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(printDlg);
}
/// @brief Forwards to `COMDLG32.GetOpenFileNameW` (official Win11 SDK um/commdlg.h). (ord=403 | minBuild=26100 | abi=manual_oracle_verified | fwd=COMDLG32.GetOpenFileNameW)
using TFnOrdinal_403 = std::int32_t(CBNT_WINAPI*)(void* openFileName);
[[nodiscard]] inline std::expected<TFnOrdinal_403, LoadError> ResolveOrdinal_403() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_403>(s_cache, ModuleName, 403U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_403(void* openFileName) noexcept
{
    const auto fn = ResolveOrdinal_403();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openFileName);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#313); intentionally absent from live runtime. (ord=404 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#313)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_404Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 404U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#466); intentionally absent from live runtime. (ord=405 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#466)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_405Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 405U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#467); intentionally absent from live runtime. (ord=406 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#467)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_406Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 406U);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=407 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_407 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, wchar_t* buffer, std::uintptr_t contextValue, HKEY* outKey);
[[nodiscard]] inline std::expected<TFnOrdinal_407, LoadError> ResolveOrdinal_407() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_407>(s_cache, ModuleName, 407U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_407(std::uint32_t flags, wchar_t* buffer, std::uintptr_t contextValue, HKEY* outKey) noexcept
{
    const auto fn = ResolveOrdinal_407();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, buffer, contextValue, outKey);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=408 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_408 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, HKEY key, wchar_t* buffer, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_408, LoadError> ResolveOrdinal_408() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_408>(s_cache, ModuleName, 408U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_408(std::uint32_t flags, HKEY key, wchar_t* buffer, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_408();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, key, buffer, contextValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=409 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_409 = std::int32_t(CBNT_WINAPI*)(char ch, HKEY key, const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnOrdinal_409, LoadError> ResolveOrdinal_409() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_409>(s_cache, ModuleName, 409U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_409(char ch, HKEY key, const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveOrdinal_409();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ch, key, inputWords);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=410 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_410 = std::int32_t(CBNT_WINAPI*)(char ch, HKEY key, const char* ansiText);
[[nodiscard]] inline std::expected<TFnOrdinal_410, LoadError> ResolveOrdinal_410() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_410>(s_cache, ModuleName, 410U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_410(char ch, HKEY key, const char* ansiText) noexcept
{
    const auto fn = ResolveOrdinal_410();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ch, key, ansiText);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#238); intentionally absent from live runtime. (ord=411 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#238)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_411Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 411U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#239); intentionally absent from live runtime. (ord=412 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#239)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_412Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 412U);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=413 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_413 = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_413, LoadError> ResolveOrdinal_413() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_413>(s_cache, ModuleName, 413U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_413(std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_413();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#323); intentionally absent from live runtime. (ord=414 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#323)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_414Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 414U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#322); intentionally absent from live runtime. (ord=415 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#322)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_415Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 415U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#325); intentionally absent from live runtime. (ord=416 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#325)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_416Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 416U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#324); intentionally absent from live runtime. (ord=417 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#324)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_417Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 417U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#468); intentionally absent from live runtime. (ord=418 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#468)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_418Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 418U);
}
/// @brief Dynamic wrapper for `Ordinal #419` (ord=419 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B | fwd=SHELL32.SHFlushSFCache).
using TFnOrdinal_419 = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_419, LoadError> ResolveOrdinal_419() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_419>(s_cache, ModuleName, 419U);
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeOrdinal_419() noexcept
{
    const auto fn = ResolveOrdinal_419();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#241); intentionally absent from live runtime. (ord=420 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#241)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_420Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 420U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#242); intentionally absent from live runtime. (ord=421 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#242)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_421Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 421U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#168); intentionally absent from live runtime. (ord=422 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#168)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_422Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 422U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#169); intentionally absent from live runtime. (ord=423 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#169)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_423Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 423U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#170); intentionally absent from live runtime. (ord=424 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#170)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_424Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 424U);
}
/// @brief Dynamic wrapper for `Ordinal #425` (ord=425 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=USER32.DeleteMenu).
using TFnOrdinal_425 = std::int32_t(CBNT_WINAPI*)(HMENU hMenu, std::uint32_t uPosition, std::uint32_t uFlags);
[[nodiscard]] inline std::expected<TFnOrdinal_425, LoadError> ResolveOrdinal_425() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_425>(s_cache, ModuleName, 425U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_425(HMENU hMenu, std::uint32_t uPosition, std::uint32_t uFlags) noexcept
{
    const auto fn = ResolveOrdinal_425();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMenu, uPosition, uFlags);
}
/// @brief Dynamic wrapper for `Ordinal #426` (ord=426 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=USER32.DestroyMenu).
using TFnOrdinal_426 = std::int32_t(CBNT_WINAPI*)(HMENU hMenu);
[[nodiscard]] inline std::expected<TFnOrdinal_426, LoadError> ResolveOrdinal_426() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_426>(s_cache, ModuleName, 426U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_426(HMENU hMenu) noexcept
{
    const auto fn = ResolveOrdinal_426();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMenu);
}
/// @brief Dynamic wrapper for `Ordinal #427` (ord=427 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B | fwd=USER32.TrackPopupMenu).
using TFnOrdinal_427 = std::int32_t(CBNT_WINAPI*)(HMENU hMenu, std::uint32_t uFlags, std::int32_t x, std::int32_t y, std::int32_t nReserved, HWND hWnd, const void* prcRect);
[[nodiscard]] inline std::expected<TFnOrdinal_427, LoadError> ResolveOrdinal_427() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_427>(s_cache, ModuleName, 427U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_427(HMENU hMenu, std::uint32_t uFlags, std::int32_t x, std::int32_t y, std::int32_t nReserved, HWND hWnd, const void* prcRect) noexcept
{
    const auto fn = ResolveOrdinal_427();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMenu, uFlags, x, y, nReserved, hWnd, prcRect);
}
/// @brief Dynamic wrapper for `Ordinal #428` (ord=428 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B | fwd=USER32.TrackPopupMenuEx).
using TFnOrdinal_428 = std::int32_t(CBNT_WINAPI*)(HMENU hMenu, std::uint32_t uFlags, std::int32_t x, std::int32_t y, HWND hwnd, void* trackPopupParams);
[[nodiscard]] inline std::expected<TFnOrdinal_428, LoadError> ResolveOrdinal_428() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_428>(s_cache, ModuleName, 428U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_428(HMENU hMenu, std::uint32_t uFlags, std::int32_t x, std::int32_t y, HWND hwnd, void* trackPopupParams) noexcept
{
    const auto fn = ResolveOrdinal_428();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMenu, uFlags, x, y, hwnd, trackPopupParams);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#331); intentionally absent from live runtime. (ord=429 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#331)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_429Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 429U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#332); intentionally absent from live runtime. (ord=430 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#332)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_430Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 430U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#333); intentionally absent from live runtime. (ord=431 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#333)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_431Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 431U);
}
/// @brief Dynamic wrapper for `Ordinal #434` (ord=434 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B | fwd=USER32.SendMessageTimeoutW).
using TFnOrdinal_434 = std::intptr_t(CBNT_WINAPI*)(HWND hWnd, std::uint32_t msg, std::uintptr_t wParam, std::intptr_t lParam, std::uint32_t fuFlags, std::uint32_t uTimeout, std::uintptr_t* result);
[[nodiscard]] inline std::expected<TFnOrdinal_434, LoadError> ResolveOrdinal_434() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_434>(s_cache, ModuleName, 434U);
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeOrdinal_434(HWND hWnd, std::uint32_t msg, std::uintptr_t wParam, std::intptr_t lParam, std::uint32_t fuFlags, std::uint32_t uTimeout, std::uintptr_t* result) noexcept
{
    const auto fn = ResolveOrdinal_434();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWnd, msg, wParam, lParam, fuFlags, uTimeout, result);
}
/// @brief Cross-DLL semantic thunk matching CLSIDFromProgID (exact x86_bytes=8). (ord=435 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_435 = std::int32_t(CBNT_WINAPI*)(const wchar_t* progID, const void* clsid);
[[nodiscard]] inline std::expected<TFnOrdinal_435, LoadError> ResolveOrdinal_435() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_435>(s_cache, ModuleName, 435U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_435(const wchar_t* progID, const void* clsid) noexcept
{
    const auto fn = ResolveOrdinal_435();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(progID, clsid);
}
/// @brief Cross-DLL semantic thunk matching CLSIDFromString (exact x86_bytes=8). (ord=436 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_436 = std::int32_t(CBNT_WINAPI*)(const wchar_t* str, const void* pclsid);
[[nodiscard]] inline std::expected<TFnOrdinal_436, LoadError> ResolveOrdinal_436() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_436>(s_cache, ModuleName, 436U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_436(const wchar_t* str, const void* pclsid) noexcept
{
    const auto fn = ResolveOrdinal_436();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, pclsid);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=438 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_438 = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const char* ansiText, char* ansiBuffer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_438, LoadError> ResolveOrdinal_438() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_438>(s_cache, ModuleName, 438U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_438(std::uintptr_t contextValue, const char* ansiText, char* ansiBuffer, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_438();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, ansiText, ansiBuffer, value);
}
/// @brief Forwarded to shcore!SHLoadRegUIStringW (#126), exact x86_bytes=16 (Rule-0). (ord=439 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B | fwd=SHCORE.#126)
using TFnOrdinal_439 = std::int32_t(CBNT_WINAPI*)(HKEY key, const wchar_t* text, wchar_t* buffer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_439, LoadError> ResolveOrdinal_439() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_439>(s_cache, ModuleName, 439U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_439(HKEY key, const wchar_t* text, wchar_t* buffer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_439();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, text, buffer, flags);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#469); intentionally absent from live runtime. (ord=440 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#469)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_440Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 440U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#470); intentionally absent from live runtime. (ord=441 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#470)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_441Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 441U);
}
/// @brief Dynamic wrapper for `Ordinal #442` (ord=442 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=KERNEL32.GetEnvironmentVariableW).
using TFnOrdinal_442 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* name, wchar_t* buffer, std::uint32_t nSize);
[[nodiscard]] inline std::expected<TFnOrdinal_442, LoadError> ResolveOrdinal_442() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_442>(s_cache, ModuleName, 442U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_442(const wchar_t* name, wchar_t* buffer, std::uint32_t nSize) noexcept
{
    const auto fn = ResolveOrdinal_442();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(name, buffer, nSize);
}
/// @brief Dynamic wrapper for `Ordinal #443` (ord=443 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=KERNEL32.GetSystemWindowsDirectoryA).
using TFnOrdinal_443 = std::uint32_t(CBNT_WINAPI*)(char* buffer, std::uint32_t uSize);
[[nodiscard]] inline std::expected<TFnOrdinal_443, LoadError> ResolveOrdinal_443() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_443>(s_cache, ModuleName, 443U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_443(char* buffer, std::uint32_t uSize) noexcept
{
    const auto fn = ResolveOrdinal_443();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, uSize);
}
/// @brief Dynamic wrapper for `Ordinal #444` (ord=444 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B | fwd=KERNEL32.GetSystemWindowsDirectoryW).
using TFnOrdinal_444 = std::uint32_t(CBNT_WINAPI*)(wchar_t* buffer, std::uint32_t uSize);
[[nodiscard]] inline std::expected<TFnOrdinal_444, LoadError> ResolveOrdinal_444() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_444>(s_cache, ModuleName, 444U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_444(wchar_t* buffer, std::uint32_t uSize) noexcept
{
    const auto fn = ResolveOrdinal_444();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, uSize);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=445 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_445 = std::int32_t(CBNT_WINAPI*)(char* ansiBuffer, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_445, LoadError> ResolveOrdinal_445() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_445>(s_cache, ModuleName, 445U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_445(char* ansiBuffer, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_445();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiBuffer, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=447 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_447 = char*(CBNT_WINAPI*)(char* ansiBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_447, LoadError> ResolveOrdinal_447() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_447>(s_cache, ModuleName, 447U);
}
[[nodiscard]] inline std::expected<char*, LoadError> InvokeOrdinal_447(char* ansiBuffer) noexcept
{
    const auto fn = ResolveOrdinal_447();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiBuffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=448 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_448 = std::uintptr_t(CBNT_WINAPI*)(std::uint16_t* outputWords);
[[nodiscard]] inline std::expected<TFnOrdinal_448, LoadError> ResolveOrdinal_448() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_448>(s_cache, ModuleName, 448U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_448(std::uint16_t* outputWords) noexcept
{
    const auto fn = ResolveOrdinal_448();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputWords);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=449 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_449 = const char*(CBNT_WINAPI*)(const char* ansiText, char* ansiBuffer, int cchDest);
[[nodiscard]] inline std::expected<TFnOrdinal_449, LoadError> ResolveOrdinal_449() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_449>(s_cache, ModuleName, 449U);
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeOrdinal_449(const char* ansiText, char* ansiBuffer, int cchDest) noexcept
{
    const auto fn = ResolveOrdinal_449();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiText, ansiBuffer, cchDest);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=450 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_450 = std::size_t*(CBNT_WINAPI*)(std::size_t* outSize, wchar_t* buffer, std::size_t size);
[[nodiscard]] inline std::expected<TFnOrdinal_450, LoadError> ResolveOrdinal_450() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_450>(s_cache, ModuleName, 450U);
}
[[nodiscard]] inline std::expected<std::size_t*, LoadError> InvokeOrdinal_450(std::size_t* outSize, wchar_t* buffer, std::size_t size) noexcept
{
    const auto fn = ResolveOrdinal_450();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outSize, buffer, size);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=451 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_451 = std::uintptr_t(CBNT_WINAPI*)(char* ansiBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_451, LoadError> ResolveOrdinal_451() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_451>(s_cache, ModuleName, 451U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_451(char* ansiBuffer) noexcept
{
    const auto fn = ResolveOrdinal_451();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiBuffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=452 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_452 = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* text);
[[nodiscard]] inline std::expected<TFnOrdinal_452, LoadError> ResolveOrdinal_452() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_452>(s_cache, ModuleName, 452U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_452(const wchar_t* text) noexcept
{
    const auto fn = ResolveOrdinal_452();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=453 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_453 = std::uintptr_t(CBNT_WINAPI*)(char* ansiBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_453, LoadError> ResolveOrdinal_453() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_453>(s_cache, ModuleName, 453U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_453(char* ansiBuffer) noexcept
{
    const auto fn = ResolveOrdinal_453();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiBuffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=454 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_454 = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* text);
[[nodiscard]] inline std::expected<TFnOrdinal_454, LoadError> ResolveOrdinal_454() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_454>(s_cache, ModuleName, 454U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_454(const wchar_t* text) noexcept
{
    const auto fn = ResolveOrdinal_454();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text);
}
/// @brief Cross-DLL semantic thunk matching PathIsValidCharA (exact x86_bytes=8). (ord=455 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_455 = std::int32_t(CBNT_WINAPI*)(std::uint8_t byteValue, std::int16_t shortValue);
[[nodiscard]] inline std::expected<TFnOrdinal_455, LoadError> ResolveOrdinal_455() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_455>(s_cache, ModuleName, 455U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_455(std::uint8_t byteValue, std::int16_t shortValue) noexcept
{
    const auto fn = ResolveOrdinal_455();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(byteValue, shortValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=456 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_456 = std::int32_t(CBNT_WINAPI*)(std::uint16_t wordValue, std::int16_t shortValue);
[[nodiscard]] inline std::expected<TFnOrdinal_456, LoadError> ResolveOrdinal_456() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_456>(s_cache, ModuleName, 456U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_456(std::uint16_t wordValue, std::int16_t shortValue) noexcept
{
    const auto fn = ResolveOrdinal_456();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wordValue, shortValue);
}
/// @brief Dynamic wrapper for `Ordinal #457` (ord=457 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=KERNEL32.GetLongPathNameW).
using TFnOrdinal_457 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* shortPath, wchar_t* longPath, std::uint32_t cchBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_457, LoadError> ResolveOrdinal_457() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_457>(s_cache, ModuleName, 457U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_457(const wchar_t* shortPath, wchar_t* longPath, std::uint32_t cchBuffer) noexcept
{
    const auto fn = ResolveOrdinal_457();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(shortPath, longPath, cchBuffer);
}
/// @brief Dynamic wrapper for `Ordinal #458` (ord=458 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B | fwd=KERNEL32.GetLongPathNameA).
using TFnOrdinal_458 = std::uint32_t(CBNT_WINAPI*)(const char* shortPath, char* longPath, std::uint32_t cchBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_458, LoadError> ResolveOrdinal_458() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_458>(s_cache, ModuleName, 458U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_458(const char* shortPath, char* longPath, std::uint32_t cchBuffer) noexcept
{
    const auto fn = ResolveOrdinal_458();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(shortPath, longPath, cchBuffer);
}
/// @brief Cross-DLL semantic thunk matching SHExpandEnvironmentStringsA (exact x86_bytes=12). (ord=459 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_459 = std::uint32_t(CBNT_WINAPI*)(const char* src, char* dst, std::uint32_t nSize);
[[nodiscard]] inline std::expected<TFnOrdinal_459, LoadError> ResolveOrdinal_459() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_459>(s_cache, ModuleName, 459U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_459(const char* src, char* dst, std::uint32_t nSize) noexcept
{
    const auto fn = ResolveOrdinal_459();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(src, dst, nSize);
}
/// @brief Cross-DLL semantic thunk matching SHExpandEnvironmentStringsW (exact x86_bytes=12). (ord=460 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_460 = std::int32_t(CBNT_WINAPI*)(const wchar_t* str, wchar_t* destination, std::size_t destinationLength);
[[nodiscard]] inline std::expected<TFnOrdinal_460, LoadError> ResolveOrdinal_460() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_460>(s_cache, ModuleName, 460U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_460(const wchar_t* str, wchar_t* destination, std::size_t destinationLength) noexcept
{
    const auto fn = ResolveOrdinal_460();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, destination, destinationLength);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#428); intentionally absent from live runtime. (ord=461 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#428)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_461Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 461U);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=463 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_463 = std::uint32_t(CBNT_WINAPI*)(HANDLE handle, const char* ansiText, char* ansiBuffer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_463, LoadError> ResolveOrdinal_463() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_463>(s_cache, ModuleName, 463U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_463(HANDLE handle, const char* ansiText, char* ansiBuffer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_463();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, ansiText, ansiBuffer, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=464 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_464 = std::int32_t(CBNT_WINAPI*)(HANDLE handle, wchar_t* buffer, wchar_t* buffer2, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_464, LoadError> ResolveOrdinal_464() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_464>(s_cache, ModuleName, 464U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_464(HANDLE handle, wchar_t* buffer, wchar_t* buffer2, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_464();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, buffer, buffer2, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=465 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_465 = std::uintptr_t(CBNT_WINAPI*)(void* context, const char* ansiText, char* ansiBuffer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_465, LoadError> ResolveOrdinal_465() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_465>(s_cache, ModuleName, 465U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_465(void* context, const char* ansiText, char* ansiBuffer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_465();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, ansiText, ansiBuffer, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=466 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_466 = std::uintptr_t(CBNT_WINAPI*)(HANDLE handle, const wchar_t* text, char* ansiBuffer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_466, LoadError> ResolveOrdinal_466() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_466>(s_cache, ModuleName, 466U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_466(HANDLE handle, const wchar_t* text, char* ansiBuffer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_466();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, text, ansiBuffer, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=468 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_468 = std::int32_t(CBNT_WINAPI*)(HWND window, HKEY key, std::uintptr_t contextValue, const wchar_t* text);
[[nodiscard]] inline std::expected<TFnOrdinal_468, LoadError> ResolveOrdinal_468() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_468>(s_cache, ModuleName, 468U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_468(HWND window, HKEY key, std::uintptr_t contextValue, const wchar_t* text) noexcept
{
    const auto fn = ResolveOrdinal_468();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, key, contextValue, text);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=469 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_469 = std::int32_t(CBNT_WINAPI*)(HWND window, HKEY key, char* ansiBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_469, LoadError> ResolveOrdinal_469() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_469>(s_cache, ModuleName, 469U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_469(HWND window, HKEY key, char* ansiBuffer) noexcept
{
    const auto fn = ResolveOrdinal_469();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, key, ansiBuffer);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#346); intentionally absent from live runtime. (ord=470 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#346)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_470Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 470U);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=471 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_471 = std::int32_t(CBNT_WINAPI*)(HKEY key, const wchar_t* text, std::int32_t value, void* context, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_471, LoadError> ResolveOrdinal_471() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_471>(s_cache, ModuleName, 471U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_471(HKEY key, const wchar_t* text, std::int32_t value, void* context, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_471();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, text, value, context, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=472 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_472 = std::int32_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, const wchar_t* text, std::int32_t value, std::uintptr_t contextValue, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnOrdinal_472, LoadError> ResolveOrdinal_472() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_472>(s_cache, ModuleName, 472U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_472(const std::uint16_t* inputWords, const wchar_t* text, std::int32_t value, std::uintptr_t contextValue, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveOrdinal_472();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, text, value, contextValue, outQword);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#171); intentionally absent from live runtime. (ord=473 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#171)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_473Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 473U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#172); intentionally absent from live runtime. (ord=474 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#172)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_474Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 474U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#211); intentionally absent from live runtime. (ord=475 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#211)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_475Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 475U);
}
/// @brief Forwarded to shcore!SHGetObjectCompatFlags (#193), exact x86_bytes=8 (Rule-0). (ord=476 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=SHCORE.#193)
using TFnOrdinal_476 = std::uintptr_t(CBNT_WINAPI*)(void* context, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_476, LoadError> ResolveOrdinal_476() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_476>(s_cache, ModuleName, 476U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_476(void* context, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_476();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=477 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_477 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_477, LoadError> ResolveOrdinal_477() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_477>(s_cache, ModuleName, 477U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_477(std::uintptr_t contextValue, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_477();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, inputBuffer, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=478 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_478 = std::int32_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_478, LoadError> ResolveOrdinal_478() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_478>(s_cache, ModuleName, 478U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_478(void* context, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_478();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=479 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_479 = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t flags, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_479, LoadError> ResolveOrdinal_479() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_479>(s_cache, ModuleName, 479U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_479(void* context, std::uint32_t flags, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_479();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, flags, contextValue);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#341); intentionally absent from live runtime. (ord=480 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#341)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_480Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 480U);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=481 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_481 = std::int32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_481, LoadError> ResolveOrdinal_481() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_481>(s_cache, ModuleName, 481U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_481(void* context) noexcept
{
    const auto fn = ResolveOrdinal_481();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#369); intentionally absent from live runtime. (ord=482 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#369)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_482Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 482U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#370); intentionally absent from live runtime. (ord=483 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#370)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_483Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 483U);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=484 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_484 = std::int32_t(CBNT_WINAPI*)(void* context, const void* inputBuffer, std::uintptr_t contextValue, std::uint32_t flags, std::uint32_t flags2, std::uintptr_t contextValue2, std::uintptr_t contextValue22);
[[nodiscard]] inline std::expected<TFnOrdinal_484, LoadError> ResolveOrdinal_484() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_484>(s_cache, ModuleName, 484U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_484(void* context, const void* inputBuffer, std::uintptr_t contextValue, std::uint32_t flags, std::uint32_t flags2, std::uintptr_t contextValue2, std::uintptr_t contextValue22) noexcept
{
    const auto fn = ResolveOrdinal_484();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputBuffer, contextValue, flags, flags2, contextValue2, contextValue22);
}
/// @brief Forwarded to shcore!MapWin32ErrorToSTG (#103), exact x86_bytes=4 (Rule-0). (ord=485 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=SHCORE.#103)
using TFnOrdinal_485 = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_485, LoadError> ResolveOrdinal_485() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_485>(s_cache, ModuleName, 485U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_485(std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_485();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Forwarded to shcore!ModeToCreateFileFlags (#104), exact x86_bytes=20 (Rule-0). (ord=486 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B | fwd=SHCORE.#104)
using TFnOrdinal_486 = std::int32_t(CBNT_WINAPI*)(std::int32_t value, std::int32_t value2, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3);
[[nodiscard]] inline std::expected<TFnOrdinal_486, LoadError> ResolveOrdinal_486() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_486>(s_cache, ModuleName, 486U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_486(std::int32_t value, std::int32_t value2, std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3) noexcept
{
    const auto fn = ResolveOrdinal_486();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, value2, outValue, outValue2, outValue3);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#347); intentionally absent from live runtime. (ord=488 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#347)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_488Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 488U);
}
/// @brief Dynamic wrapper for `Ordinal #489` (ord=489 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=KERNEL32.GlobalAddAtomW).
using TFnOrdinal_489 = std::uint16_t(CBNT_WINAPI*)(const wchar_t* string);
[[nodiscard]] inline std::expected<TFnOrdinal_489, LoadError> ResolveOrdinal_489() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_489>(s_cache, ModuleName, 489U);
}
[[nodiscard]] inline std::expected<std::uint16_t, LoadError> InvokeOrdinal_489(const wchar_t* string) noexcept
{
    const auto fn = ResolveOrdinal_489();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}
/// @brief Dynamic wrapper for `Ordinal #490` (ord=490 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=KERNEL32.GlobalFindAtomW).
using TFnOrdinal_490 = std::uint16_t(CBNT_WINAPI*)(const wchar_t* string);
[[nodiscard]] inline std::expected<TFnOrdinal_490, LoadError> ResolveOrdinal_490() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_490>(s_cache, ModuleName, 490U);
}
[[nodiscard]] inline std::expected<std::uint16_t, LoadError> InvokeOrdinal_490(const wchar_t* string) noexcept
{
    const auto fn = ResolveOrdinal_490();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=491 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_491 = HKEY(CBNT_WINAPI*)(std::int32_t value, const wchar_t* text, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnOrdinal_491, LoadError> ResolveOrdinal_491() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_491>(s_cache, ModuleName, 491U);
}
[[nodiscard]] inline std::expected<HKEY, LoadError> InvokeOrdinal_491(std::int32_t value, const wchar_t* text, std::int32_t value2) noexcept
{
    const auto fn = ResolveOrdinal_491();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, text, value2);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#357); intentionally absent from live runtime. (ord=492 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#357)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_492Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 492U);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=493 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_493 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, void* context2, std::uint16_t wordValue);
[[nodiscard]] inline std::expected<TFnOrdinal_493, LoadError> ResolveOrdinal_493() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_493>(s_cache, ModuleName, 493U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_493(void* context, const wchar_t* text, void* context2, std::uint16_t wordValue) noexcept
{
    const auto fn = ResolveOrdinal_493();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, context2, wordValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=494 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_494 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, wchar_t* buffer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_494, LoadError> ResolveOrdinal_494() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_494>(s_cache, ModuleName, 494U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_494(void* context, const wchar_t* text, wchar_t* buffer, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_494();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, buffer, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=495 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_495 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, const wchar_t* text2);
[[nodiscard]] inline std::expected<TFnOrdinal_495, LoadError> ResolveOrdinal_495() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_495>(s_cache, ModuleName, 495U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_495(void* context, const wchar_t* text, const wchar_t* text2) noexcept
{
    const auto fn = ResolveOrdinal_495();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, text2);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=496 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_496 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, std::int32_t* outStatus);
[[nodiscard]] inline std::expected<TFnOrdinal_496, LoadError> ResolveOrdinal_496() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_496>(s_cache, ModuleName, 496U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_496(void* context, const wchar_t* text, std::int32_t* outStatus) noexcept
{
    const auto fn = ResolveOrdinal_496();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, outStatus);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=497 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_497 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_497, LoadError> ResolveOrdinal_497() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_497>(s_cache, ModuleName, 497U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_497(void* context, const wchar_t* text, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_497();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, value);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#348); intentionally absent from live runtime. (ord=498 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#348)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_498Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 498U);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=499 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_499 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_499, LoadError> ResolveOrdinal_499() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_499>(s_cache, ModuleName, 499U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_499(void* context, const wchar_t* text, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_499();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, value);
}
/// @brief Forwards to `shcore!#210` (`ualstrcpynW`, official shared/stralign.h). (ord=500 | minBuild=26100 | abi=manual_oracle_verified | fwd=SHCORE.#210)
using TFnOrdinal_500 = wchar_t*(CBNT_WINAPI*)(wchar_t* dest, const wchar_t* src, std::int32_t maxChars);
[[nodiscard]] inline std::expected<TFnOrdinal_500, LoadError> ResolveOrdinal_500() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_500>(s_cache, ModuleName, 500U);
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeOrdinal_500(wchar_t* dest, const wchar_t* src, std::int32_t maxChars) noexcept
{
    const auto fn = ResolveOrdinal_500();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dest, src, maxChars);
}
/// @brief Forwards to `shcore!#211` (`ualstrcmpiW`, official shared/stralign.h). (ord=501 | minBuild=26100 | abi=manual_oracle_verified | fwd=SHCORE.#211)
using TFnOrdinal_501 = std::int32_t(CBNT_WINAPI*)(const wchar_t* string1, const wchar_t* string2);
[[nodiscard]] inline std::expected<TFnOrdinal_501, LoadError> ResolveOrdinal_501() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_501>(s_cache, ModuleName, 501U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_501(const wchar_t* string1, const wchar_t* string2) noexcept
{
    const auto fn = ResolveOrdinal_501();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2);
}
/// @brief Forwards to `shcore!#212` (`ualstrcmpW`, official shared/stralign.h). (ord=502 | minBuild=26100 | abi=manual_oracle_verified | fwd=SHCORE.#212)
using TFnOrdinal_502 = std::int32_t(CBNT_WINAPI*)(const wchar_t* string1, const wchar_t* string2);
[[nodiscard]] inline std::expected<TFnOrdinal_502, LoadError> ResolveOrdinal_502() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_502>(s_cache, ModuleName, 502U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_502(const wchar_t* string1, const wchar_t* string2) noexcept
{
    const auto fn = ResolveOrdinal_502();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2);
}
/// @brief Forwards to `shcore!#213` (`ualstrlenW`, official shared/stralign.h). (ord=503 | minBuild=26100 | abi=manual_oracle_verified | fwd=SHCORE.#213)
using TFnOrdinal_503 = std::size_t(CBNT_WINAPI*)(const wchar_t* string);
[[nodiscard]] inline std::expected<TFnOrdinal_503, LoadError> ResolveOrdinal_503() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_503>(s_cache, ModuleName, 503U);
}
[[nodiscard]] inline std::expected<std::size_t, LoadError> InvokeOrdinal_503(const wchar_t* string) noexcept
{
    const auto fn = ResolveOrdinal_503();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}
/// @brief PDB-named `shlwapi!ualstrcpyW` (official shared/stralign.h). (ord=504 | minBuild=26100 | abi=manual_oracle_verified)
using TFnOrdinal_504 = wchar_t*(CBNT_WINAPI*)(wchar_t* dest, const wchar_t* src);
[[nodiscard]] inline std::expected<TFnOrdinal_504, LoadError> ResolveOrdinal_504() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_504>(s_cache, ModuleName, 504U);
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeOrdinal_504(wchar_t* dest, const wchar_t* src) noexcept
{
    const auto fn = ResolveOrdinal_504();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dest, src);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=505 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_505 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_505, LoadError> ResolveOrdinal_505() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_505>(s_cache, ModuleName, 505U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_505(void* context, const wchar_t* text, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_505();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=506 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_506 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, const void* inputBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_506, LoadError> ResolveOrdinal_506() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_506>(s_cache, ModuleName, 506U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_506(void* context, const wchar_t* text, const void* inputBuffer) noexcept
{
    const auto fn = ResolveOrdinal_506();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, inputBuffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=507 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_507 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_507, LoadError> ResolveOrdinal_507() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_507>(s_cache, ModuleName, 507U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_507(void* context, const wchar_t* text, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_507();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=508 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_508 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_508, LoadError> ResolveOrdinal_508() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_508>(s_cache, ModuleName, 508U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_508(void* context, const wchar_t* text, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_508();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=509 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_509 = std::int32_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_509, LoadError> ResolveOrdinal_509() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_509>(s_cache, ModuleName, 509U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_509(void* context, std::uintptr_t contextValue, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_509();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue, flags);
}
/// @brief RSDS shlwapi.pdb SHLockSharedEx (12B stdcall). (ord=510 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_510 = void*(CBNT_WINAPI*)(HANDLE sharedData, std::uint32_t processId, std::int32_t writable);
[[nodiscard]] inline std::expected<TFnOrdinal_510, LoadError> ResolveOrdinal_510() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_510>(s_cache, ModuleName, 510U);
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeOrdinal_510(HANDLE sharedData, std::uint32_t processId, std::int32_t writable) noexcept
{
    const auto fn = ResolveOrdinal_510();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sharedData, processId, writable);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=511 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_511 = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, std::uint32_t flags, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_511, LoadError> ResolveOrdinal_511() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_511>(s_cache, ModuleName, 511U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_511(wchar_t* buffer, std::uint32_t flags, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_511();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, flags, outValue);
}
/// @brief Forwarded to shcore!IUnknown_ProfferService (#140), exact x86_bytes=16 (Rule-0). (ord=514 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B | fwd=SHCORE.#140)
using TFnOrdinal_514 = std::int32_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_514, LoadError> ResolveOrdinal_514() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_514>(s_cache, ModuleName, 514U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_514(void* context, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_514();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue, contextValue2, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=516 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_516 = std::int32_t(CBNT_WINAPI*)(std::int32_t value, const wchar_t* text, const wchar_t* text2, std::uint32_t* outValue, void* context, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_516, LoadError> ResolveOrdinal_516() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_516>(s_cache, ModuleName, 516U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_516(std::int32_t value, const wchar_t* text, const wchar_t* text2, std::uint32_t* outValue, void* context, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveOrdinal_516();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, text, text2, outValue, context, outValue2);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=517 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_517 = std::int32_t(CBNT_WINAPI*)(std::int32_t value, const wchar_t* text, const wchar_t* text2, std::uint32_t flags, std::uint8_t* outputData, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnOrdinal_517, LoadError> ResolveOrdinal_517() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_517>(s_cache, ModuleName, 517U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_517(std::int32_t value, const wchar_t* text, const wchar_t* text2, std::uint32_t flags, std::uint8_t* outputData, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveOrdinal_517();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, text, text2, flags, outputData, flags2);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=518 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_518 = std::int32_t(CBNT_WINAPI*)(std::int32_t value, const wchar_t* text, const wchar_t* text2);
[[nodiscard]] inline std::expected<TFnOrdinal_518, LoadError> ResolveOrdinal_518() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_518>(s_cache, ModuleName, 518U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_518(std::int32_t value, const wchar_t* text, const wchar_t* text2) noexcept
{
    const auto fn = ResolveOrdinal_518();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, text, text2);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=519 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_519 = std::int32_t(CBNT_WINAPI*)(std::int32_t value, const wchar_t* text, const wchar_t* text2, std::uint32_t* outValue, void* context, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_519, LoadError> ResolveOrdinal_519() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_519>(s_cache, ModuleName, 519U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_519(std::int32_t value, const wchar_t* text, const wchar_t* text2, std::uint32_t* outValue, void* context, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveOrdinal_519();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, text, text2, outValue, context, outValue2);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=520 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_520 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_520, LoadError> ResolveOrdinal_520() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_520>(s_cache, ModuleName, 520U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_520(void* context, const wchar_t* text, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_520();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=521 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_521 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_521, LoadError> ResolveOrdinal_521() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_521>(s_cache, ModuleName, 521U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_521(void* context, const wchar_t* text, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_521();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=522 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_522 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, const void* inputBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_522, LoadError> ResolveOrdinal_522() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_522>(s_cache, ModuleName, 522U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_522(void* context, const wchar_t* text, const void* inputBuffer) noexcept
{
    const auto fn = ResolveOrdinal_522();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, inputBuffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=523 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_523 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_523, LoadError> ResolveOrdinal_523() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_523>(s_cache, ModuleName, 523U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_523(void* context, const wchar_t* text, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_523();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=524 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_524 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, const void* inputBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_524, LoadError> ResolveOrdinal_524() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_524>(s_cache, ModuleName, 524U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_524(void* context, const wchar_t* text, const void* inputBuffer) noexcept
{
    const auto fn = ResolveOrdinal_524();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, inputBuffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=525 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_525 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_525, LoadError> ResolveOrdinal_525() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_525>(s_cache, ModuleName, 525U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_525(void* context, const wchar_t* text, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_525();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=526 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_526 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, const void* inputBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_526, LoadError> ResolveOrdinal_526() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_526>(s_cache, ModuleName, 526U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_526(void* context, const wchar_t* text, const void* inputBuffer) noexcept
{
    const auto fn = ResolveOrdinal_526();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, inputBuffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=527 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_527 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, std::int16_t* outItem);
[[nodiscard]] inline std::expected<TFnOrdinal_527, LoadError> ResolveOrdinal_527() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_527>(s_cache, ModuleName, 527U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_527(void* context, const wchar_t* text, std::int16_t* outItem) noexcept
{
    const auto fn = ResolveOrdinal_527();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, outItem);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=528 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_528 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, std::int16_t shortValue);
[[nodiscard]] inline std::expected<TFnOrdinal_528, LoadError> ResolveOrdinal_528() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_528>(s_cache, ModuleName, 528U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_528(void* context, const wchar_t* text, std::int16_t shortValue) noexcept
{
    const auto fn = ResolveOrdinal_528();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, shortValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=529 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_529 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, std::int32_t* outStatus);
[[nodiscard]] inline std::expected<TFnOrdinal_529, LoadError> ResolveOrdinal_529() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_529>(s_cache, ModuleName, 529U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_529(void* context, const wchar_t* text, std::int32_t* outStatus) noexcept
{
    const auto fn = ResolveOrdinal_529();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, outStatus);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=530 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_530 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_530, LoadError> ResolveOrdinal_530() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_530>(s_cache, ModuleName, 530U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_530(void* context, const wchar_t* text, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_530();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=531 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_531 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_531, LoadError> ResolveOrdinal_531() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_531>(s_cache, ModuleName, 531U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_531(void* context, const wchar_t* text, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_531();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=532 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_532 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_532, LoadError> ResolveOrdinal_532() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_532>(s_cache, ModuleName, 532U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_532(void* context, const wchar_t* text, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_532();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=533 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_533 = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* text, std::uint32_t flags, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_533, LoadError> ResolveOrdinal_533() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_533>(s_cache, ModuleName, 533U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_533(const wchar_t* text, std::uint32_t flags, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_533();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, flags, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=534 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_534 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, std::int32_t* outStatus);
[[nodiscard]] inline std::expected<TFnOrdinal_534, LoadError> ResolveOrdinal_534() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_534>(s_cache, ModuleName, 534U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_534(void* context, const wchar_t* text, std::int32_t* outStatus) noexcept
{
    const auto fn = ResolveOrdinal_534();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, outStatus);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=535 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_535 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text);
[[nodiscard]] inline std::expected<TFnOrdinal_535, LoadError> ResolveOrdinal_535() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_535>(s_cache, ModuleName, 535U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_535(void* context, const wchar_t* text) noexcept
{
    const auto fn = ResolveOrdinal_535();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=536 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_536 = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t flags, std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_536, LoadError> ResolveOrdinal_536() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_536>(s_cache, ModuleName, 536U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_536(void* context, std::uint32_t flags, std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveOrdinal_536();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, flags, contextValue, contextValue2);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=537 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_537 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnOrdinal_537, LoadError> ResolveOrdinal_537() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_537>(s_cache, ModuleName, 537U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_537(std::uint32_t flags, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveOrdinal_537();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=538 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_538 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnOrdinal_538, LoadError> ResolveOrdinal_538() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_538>(s_cache, ModuleName, 538U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_538(void* context, void* context2, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveOrdinal_538();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, outQword);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=539 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_539 = std::int32_t(CBNT_WINAPI*)(void* context, const void* inputBuffer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_539, LoadError> ResolveOrdinal_539() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_539>(s_cache, ModuleName, 539U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_539(void* context, const void* inputBuffer, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_539();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, inputBuffer, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=540 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_540 = std::int32_t(CBNT_WINAPI*)(HWND window, void* context, void* context2, std::int32_t value, const char* ansiText);
[[nodiscard]] inline std::expected<TFnOrdinal_540, LoadError> ResolveOrdinal_540() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_540>(s_cache, ModuleName, 540U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_540(HWND window, void* context, void* context2, std::int32_t value, const char* ansiText) noexcept
{
    const auto fn = ResolveOrdinal_540();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, context, context2, value, ansiText);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=541 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_541 = std::int32_t(CBNT_WINAPI*)(HWND window, void* context, void* context2, std::int32_t value, const char** outText, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnOrdinal_541, LoadError> ResolveOrdinal_541() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_541>(s_cache, ModuleName, 541U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_541(HWND window, void* context, void* context2, std::int32_t value, const char** outText, std::int32_t value2) noexcept
{
    const auto fn = ResolveOrdinal_541();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, context, context2, value, outText, value2);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=542 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_542 = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_542, LoadError> ResolveOrdinal_542() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_542>(s_cache, ModuleName, 542U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_542() noexcept
{
    const auto fn = ResolveOrdinal_542();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `Ordinal #543` (ord=543 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B | fwd=GDI32.CreateColorSpaceW).
using TFnOrdinal_543 = HCOLORSPACE(CBNT_WINAPI*)(void* lcs);
[[nodiscard]] inline std::expected<TFnOrdinal_543, LoadError> ResolveOrdinal_543() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_543>(s_cache, ModuleName, 543U);
}
[[nodiscard]] inline std::expected<HCOLORSPACE, LoadError> InvokeOrdinal_543(void* lcs) noexcept
{
    const auto fn = ResolveOrdinal_543();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lcs);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=544 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_544 = const char*(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3, std::uintptr_t contextValue4);
[[nodiscard]] inline std::expected<TFnOrdinal_544, LoadError> ResolveOrdinal_544() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_544>(s_cache, ModuleName, 544U);
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeOrdinal_544(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3, std::uintptr_t contextValue4) noexcept
{
    const auto fn = ResolveOrdinal_544();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue22, contextValue3, contextValue4);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=545 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_545 = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t flags, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint64_t* outQword, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_545, LoadError> ResolveOrdinal_545() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_545>(s_cache, ModuleName, 545U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_545(void* context, std::uint32_t flags, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint64_t* outQword, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_545();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, flags, contextValue, contextValue2, outQword, value);
}
/// @brief RSDS shlwapi.pdb IUnknown_DoContextMenuPopup with by-value POINT (20B stdcall). (ord=546 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_546 = std::int32_t(CBNT_WINAPI*)(void* site, void* contextMenu, std::uint32_t flags, POINT point);
[[nodiscard]] inline std::expected<TFnOrdinal_546, LoadError> ResolveOrdinal_546() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_546>(s_cache, ModuleName, 546U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_546(void* site, void* contextMenu, std::uint32_t flags, POINT point) noexcept
{
    const auto fn = ResolveOrdinal_546();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(site, contextMenu, flags, point);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#173); intentionally absent from live runtime. (ord=547 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#173)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_547Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 547U);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=548 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_548 = std::uintptr_t(CBNT_WINAPI*)(HICON icon, HICON icon2);
[[nodiscard]] inline std::expected<TFnOrdinal_548, LoadError> ResolveOrdinal_548() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_548>(s_cache, ModuleName, 548U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_548(HICON icon, HICON icon2) noexcept
{
    const auto fn = ResolveOrdinal_548();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(icon, icon2);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=549 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_549 = std::int32_t(CBNT_WINAPI*)(void* context, void* context2, std::uint32_t flags, void* context3, void* context4);
[[nodiscard]] inline std::expected<TFnOrdinal_549, LoadError> ResolveOrdinal_549() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_549>(s_cache, ModuleName, 549U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_549(void* context, void* context2, std::uint32_t flags, void* context3, void* context4) noexcept
{
    const auto fn = ResolveOrdinal_549();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, flags, context3, context4);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#174); intentionally absent from live runtime. (ord=550 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#174)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_550Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 550U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#175); intentionally absent from live runtime. (ord=551 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#175)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_551Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 551U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#176); intentionally absent from live runtime. (ord=552 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#176)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_552Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 552U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#177); intentionally absent from live runtime. (ord=554 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#177)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_554Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 554U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#178); intentionally absent from live runtime. (ord=555 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#178)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_555Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 555U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#179); intentionally absent from live runtime. (ord=556 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#179)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_556Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 556U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#180); intentionally absent from live runtime. (ord=557 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#180)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_557Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 557U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#181); intentionally absent from live runtime. (ord=558 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#181)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_558Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 558U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#443); intentionally absent from live runtime. (ord=559 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#443)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_559Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 559U);
}
/// @brief Forwarded to shcore!SHWindowsPolicyGetValue (#191), exact x86_bytes=12 (Rule-0). (ord=560 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=SHCORE.#191)
using TFnOrdinal_560 = std::int32_t(CBNT_WINAPI*)(void* context, std::uint32_t* outValue, std::uint32_t* outValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_560, LoadError> ResolveOrdinal_560() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_560>(s_cache, ModuleName, 560U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_560(void* context, std::uint32_t* outValue, std::uint32_t* outValue2) noexcept
{
    const auto fn = ResolveOrdinal_560();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outValue, outValue2);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=561 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_561 = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* text);
[[nodiscard]] inline std::expected<TFnOrdinal_561, LoadError> ResolveOrdinal_561() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_561>(s_cache, ModuleName, 561U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_561(const wchar_t* text) noexcept
{
    const auto fn = ResolveOrdinal_561();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=562 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnOrdinal_562 = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnOrdinal_562, LoadError> ResolveOrdinal_562() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_562>(s_cache, ModuleName, 562U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_562() noexcept
{
    const auto fn = ResolveOrdinal_562();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#167); intentionally absent from live runtime. (ord=563 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#167)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_563Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 563U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#182); intentionally absent from live runtime. (ord=564 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#182)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_564Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 564U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#183); intentionally absent from live runtime. (ord=565 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#183)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_565Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 565U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#180); intentionally absent from live runtime. (ord=566 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#180)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_566Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 566U);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=571 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_571 = std::int32_t(CBNT_WINAPI*)(HWND window, void* context, std::int64_t* outInt64, std::uintptr_t contextValue, std::int32_t value, const char* ansiText, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_571, LoadError> ResolveOrdinal_571() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_571>(s_cache, ModuleName, 571U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_571(HWND window, void* context, std::int64_t* outInt64, std::uintptr_t contextValue, std::int32_t value, const char* ansiText, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_571();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, context, outInt64, contextValue, value, ansiText, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=572 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_572 = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_572, LoadError> ResolveOrdinal_572() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_572>(s_cache, ModuleName, 572U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_572(wchar_t* buffer, void* context) noexcept
{
    const auto fn = ResolveOrdinal_572();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, context);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#349); intentionally absent from live runtime. (ord=573 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#349)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_573Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 573U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#350); intentionally absent from live runtime. (ord=574 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#350)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_574Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 574U);
}
/// @brief Exact-width types verified against SysWOW64 ret 24 & Build 26340 decomp (Rule-0). (ord=575 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=24B)
using TFnOrdinal_575 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnOrdinal_575, LoadError> ResolveOrdinal_575() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_575>(s_cache, ModuleName, 575U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_575(void* context, const wchar_t* text, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveOrdinal_575();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, contextValue, contextValue2, contextValue22, contextValue3);
}
/// @brief Forwarded to shcore!QuerySourceCreateFromKeyEx (#127), exact x86_bytes=24 (Rule-0). (ord=576 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B | fwd=SHCORE.#127)
using TFnOrdinal_576 = std::int32_t(CBNT_WINAPI*)(HKEY key, const wchar_t* text, std::int32_t value, std::int32_t value2, void* context, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_576, LoadError> ResolveOrdinal_576() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_576>(s_cache, ModuleName, 576U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_576(HKEY key, const wchar_t* text, std::int32_t value, std::int32_t value2, void* context, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_576();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, text, value, value2, context, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=577 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_577 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnOrdinal_577, LoadError> ResolveOrdinal_577() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_577>(s_cache, ModuleName, 577U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_577(void* context, const wchar_t* text, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveOrdinal_577();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, outQword);
}
/// @brief RSDS shlwapi.pdb SHPropertyBag_WriteULONGLONG with 8B uint64_t value (16B stdcall). (ord=578 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_578 = std::int32_t(CBNT_WINAPI*)(void* propertyBag, const wchar_t* propertyName, std::uint64_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_578, LoadError> ResolveOrdinal_578() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_578>(s_cache, ModuleName, 578U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_578(void* propertyBag, const wchar_t* propertyName, std::uint64_t value) noexcept
{
    const auto fn = ResolveOrdinal_578();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(propertyBag, propertyName, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 32 & Build 26340 decomp (Rule-0). (ord=580 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=32B)
using TFnOrdinal_580 = std::uintptr_t(CBNT_WINAPI*)(void* context, void* context2, void* context3, std::int32_t* outStatus, std::uint32_t flags, HPALETTE item, std::uint32_t flags2, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_580, LoadError> ResolveOrdinal_580() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_580>(s_cache, ModuleName, 580U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_580(void* context, void* context2, void* context3, std::int32_t* outStatus, std::uint32_t flags, HPALETTE item, std::uint32_t flags2, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_580();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, context2, context3, outStatus, flags, item, flags2, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=581 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_581 = std::uintptr_t(CBNT_WINAPI*)(std::int32_t* outStatus, std::int32_t value, std::int32_t* outStatus2);
[[nodiscard]] inline std::expected<TFnOrdinal_581, LoadError> ResolveOrdinal_581() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_581>(s_cache, ModuleName, 581U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_581(std::int32_t* outStatus, std::int32_t value, std::int32_t* outStatus2) noexcept
{
    const auto fn = ResolveOrdinal_581();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outStatus, value, outStatus2);
}
/// @brief RSDS shlwapi.pdb FactorAspectRatio + SysWOW64 ret 0x30 (48B stdcall). (ord=582 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=48B)
using TFnOrdinal_582 = std::int32_t(CBNT_WINAPI*)(void* bitmapInfo, std::uint8_t* bits, std::int32_t* outWidth, std::int32_t* outHeight, std::uint32_t bitCount, void* palette, std::int32_t flags, std::uint32_t backgroundColor, HBITMAP bitmap, std::int32_t sourceWidth, std::int32_t sourceHeight, std::uint32_t reserved);
[[nodiscard]] inline std::expected<TFnOrdinal_582, LoadError> ResolveOrdinal_582() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_582>(s_cache, ModuleName, 582U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_582(void* bitmapInfo, std::uint8_t* bits, std::int32_t* outWidth, std::int32_t* outHeight, std::uint32_t bitCount, void* palette, std::int32_t flags, std::uint32_t backgroundColor, HBITMAP bitmap, std::int32_t sourceWidth, std::int32_t sourceHeight, std::uint32_t reserved) noexcept
{
    const auto fn = ResolveOrdinal_582();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bitmapInfo, bits, outWidth, outHeight, bitCount, palette, flags, backgroundColor, bitmap, sourceWidth, sourceHeight, reserved);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=583 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_583 = std::uintptr_t(CBNT_WINAPI*)(std::int32_t* outStatus, std::uint32_t flags, HPALETTE item, void* context, void* context2, void* context3, void* context4);
[[nodiscard]] inline std::expected<TFnOrdinal_583, LoadError> ResolveOrdinal_583() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_583>(s_cache, ModuleName, 583U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_583(std::int32_t* outStatus, std::uint32_t flags, HPALETTE item, void* context, void* context2, void* context3, void* context4) noexcept
{
    const auto fn = ResolveOrdinal_583();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outStatus, flags, item, context, context2, context3, context4);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#210); intentionally absent from live runtime. (ord=598 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#210)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_598Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 598U);
}
/// @brief Forwarded to shcore!SHUnicodeToAnsiCPAlloc (#152), exact x86_bytes=12 (Rule-0). (ord=599 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=SHCORE.#152)
using TFnOrdinal_599 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, const wchar_t* text, char** outBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_599, LoadError> ResolveOrdinal_599() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_599>(s_cache, ModuleName, 599U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_599(std::uint32_t flags, const wchar_t* text, char** outBuffer) noexcept
{
    const auto fn = ResolveOrdinal_599();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, text, outBuffer);
}
/// @brief Forwarded to shcore!SHAnsiToUnicodeCPAlloc (#153), exact x86_bytes=12 (Rule-0). (ord=600 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=SHCORE.#153)
using TFnOrdinal_600 = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, const char* ansiText, wchar_t** outWideBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_600, LoadError> ResolveOrdinal_600() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_600>(s_cache, ModuleName, 600U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_600(std::uint32_t flags, const char* ansiText, wchar_t** outWideBuffer) noexcept
{
    const auto fn = ResolveOrdinal_600();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, ansiText, outWideBuffer);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#352); intentionally absent from live runtime. (ord=601 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#352)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_601Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 601U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#351); intentionally absent from live runtime. (ord=602 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#351)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_602Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 602U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#353); intentionally absent from live runtime. (ord=603 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#353)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_603Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 603U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#354); intentionally absent from live runtime. (ord=604 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#354)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_604Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 604U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#355); intentionally absent from live runtime. (ord=605 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#355)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_605Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 605U);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#356); intentionally absent from live runtime. (ord=606 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#356)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_606Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 606U);
}
/// @brief Forwarded to shcore!IUnknown_RemoveBackReferences (#141), exact x86_bytes=4 (Rule-0). (ord=611 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=SHCORE.#141)
using TFnOrdinal_611 = std::int32_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_611, LoadError> ResolveOrdinal_611() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_611>(s_cache, ModuleName, 611U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_611(void* context) noexcept
{
    const auto fn = ResolveOrdinal_611();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=613 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_613 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, const void* inputBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_613, LoadError> ResolveOrdinal_613() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_613>(s_cache, ModuleName, 613U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_613(void* context, const wchar_t* text, const void* inputBuffer) noexcept
{
    const auto fn = ResolveOrdinal_613();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, inputBuffer);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=614 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_614 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_614, LoadError> ResolveOrdinal_614() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_614>(s_cache, ModuleName, 614U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_614(void* context, const wchar_t* text, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_614();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=616 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_616 = std::uintptr_t(CBNT_WINAPI*)(const void* inputBuffer, const std::uint16_t* inputWords, std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_616, LoadError> ResolveOrdinal_616() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_616>(s_cache, ModuleName, 616U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_616(const void* inputBuffer, const std::uint16_t* inputWords, std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_616();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputWords, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=617 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_617 = std::int32_t(CBNT_WINAPI*)(const wchar_t* text, char** outBuffer);
[[nodiscard]] inline std::expected<TFnOrdinal_617, LoadError> ResolveOrdinal_617() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_617>(s_cache, ModuleName, 617U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_617(const wchar_t* text, char** outBuffer) noexcept
{
    const auto fn = ResolveOrdinal_617();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, outBuffer);
}
/// @brief Forwarded to shcore!SHWindowsPolicy (#190), exact x86_bytes=4 (Rule-0). (ord=618 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=SHCORE.#190)
using TFnOrdinal_618 = std::uintptr_t(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_618, LoadError> ResolveOrdinal_618() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_618>(s_cache, ModuleName, 618U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_618(void* context) noexcept
{
    const auto fn = ResolveOrdinal_618();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Forwarded to shcore!IsAppCompatModeEnabled (#192), exact x86_bytes=4 (Rule-0). (ord=619 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=SHCORE.#192)
using TFnOrdinal_619 = std::uintptr_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_619, LoadError> ResolveOrdinal_619() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_619>(s_cache, ModuleName, 619U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_619(std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_619();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=621 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_621 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnOrdinal_621, LoadError> ResolveOrdinal_621() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_621>(s_cache, ModuleName, 621U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_621(std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2, std::uintptr_t contextValue22, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveOrdinal_621();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, flags, contextValue2, contextValue22, outQword);
}
/// @brief Exact-width types verified against SysWOW64 ret 20 & Build 26340 decomp (Rule-0). (ord=626 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=20B)
using TFnOrdinal_626 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const wchar_t* text, std::int32_t value, std::uintptr_t contextValue2, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnOrdinal_626, LoadError> ResolveOrdinal_626() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_626>(s_cache, ModuleName, 626U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_626(std::uintptr_t contextValue, const wchar_t* text, std::int32_t value, std::uintptr_t contextValue2, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveOrdinal_626();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, text, value, contextValue2, outQword);
}
/// @brief Forwarded to shcore!SHCreateStreamOnDllResourceW (#110), exact x86_bytes=16 (Rule-0). (ord=627 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B | fwd=SHCORE.#110)
using TFnOrdinal_627 = std::uint32_t(CBNT_WINAPI*)(const wchar_t* text, const wchar_t* text2, const wchar_t* text3, std::int64_t* outInt64);
[[nodiscard]] inline std::expected<TFnOrdinal_627, LoadError> ResolveOrdinal_627() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_627>(s_cache, ModuleName, 627U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_627(const wchar_t* text, const wchar_t* text2, const wchar_t* text3, std::int64_t* outInt64) noexcept
{
    const auto fn = ResolveOrdinal_627();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text, text2, text3, outInt64);
}
/// @brief Forwarded to shcore!SHCreateStreamOnModuleResourceW (#109), exact x86_bytes=16 (Rule-0). (ord=628 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B | fwd=SHCORE.#109)
using TFnOrdinal_628 = std::int32_t(CBNT_WINAPI*)(HMODULE module, const wchar_t* text, const wchar_t* text2, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_628, LoadError> ResolveOrdinal_628() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_628>(s_cache, ModuleName, 628U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_628(HMODULE module, const wchar_t* text, const wchar_t* text2, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_628();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(module, text, text2, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=631 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_631 = std::int32_t(CBNT_WINAPI*)(HKEY key, const wchar_t* text, const wchar_t* text2, std::uint32_t flags, std::uint32_t flags2, const void* inputBuffer, std::uint32_t flags3);
[[nodiscard]] inline std::expected<TFnOrdinal_631, LoadError> ResolveOrdinal_631() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_631>(s_cache, ModuleName, 631U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_631(HKEY key, const wchar_t* text, const wchar_t* text2, std::uint32_t flags, std::uint32_t flags2, const void* inputBuffer, std::uint32_t flags3) noexcept
{
    const auto fn = ResolveOrdinal_631();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, text, text2, flags, flags2, inputBuffer, flags3);
}
/// @brief Forwarded to shcore!SHGlobalCounterGetValue (#130), exact x86_bytes=4 (Rule-0). (ord=632 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=SHCORE.#130)
using TFnOrdinal_632 = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_632, LoadError> ResolveOrdinal_632() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_632>(s_cache, ModuleName, 632U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_632(std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_632();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Forwarded to shcore!SHGlobalCounterIncrement (#131), exact x86_bytes=4 (Rule-0). (ord=633 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=SHCORE.#131)
using TFnOrdinal_633 = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_633, LoadError> ResolveOrdinal_633() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_633>(s_cache, ModuleName, 633U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_633(std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_633();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Forwarded to shcore!SHGlobalCounterDecrement (#132), exact x86_bytes=4 (Rule-0). (ord=634 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B | fwd=SHCORE.#132)
using TFnOrdinal_634 = std::int32_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnOrdinal_634, LoadError> ResolveOrdinal_634() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_634>(s_cache, ModuleName, 634U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_634(std::int32_t value) noexcept
{
    const auto fn = ResolveOrdinal_634();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=635 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_635 = HKEY(CBNT_WINAPI*)(std::int32_t value, const wchar_t* text, std::int32_t value2, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_635, LoadError> ResolveOrdinal_635() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_635>(s_cache, ModuleName, 635U);
}
[[nodiscard]] inline std::expected<HKEY, LoadError> InvokeOrdinal_635(std::int32_t value, const wchar_t* text, std::int32_t value2, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_635();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, text, value2, flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 16 & Build 26340 decomp (Rule-0). (ord=636 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnOrdinal_636 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, const void* inputBuffer, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_636, LoadError> ResolveOrdinal_636() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_636>(s_cache, ModuleName, 636U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_636(void* context, const wchar_t* text, const void* inputBuffer, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_636();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, inputBuffer, outPointer);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=637 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_637 = std::int32_t(CBNT_WINAPI*)(void* context, const wchar_t* text, void* context2);
[[nodiscard]] inline std::expected<TFnOrdinal_637, LoadError> ResolveOrdinal_637() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_637>(s_cache, ModuleName, 637U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_637(void* context, const wchar_t* text, void* context2) noexcept
{
    const auto fn = ResolveOrdinal_637();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, text, context2);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=638 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnOrdinal_638 = std::int32_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnOrdinal_638, LoadError> ResolveOrdinal_638() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_638>(s_cache, ModuleName, 638U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_638(void* context, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveOrdinal_638();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 28 & Build 26340 decomp (Rule-0). (ord=639 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=28B)
using TFnOrdinal_639 = std::int32_t(CBNT_WINAPI*)(HWND window, void* context, void* context2, std::int32_t value, std::uint32_t flags, const char* ansiText, const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnOrdinal_639, LoadError> ResolveOrdinal_639() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_639>(s_cache, ModuleName, 639U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_639(HWND window, void* context, void* context2, std::int32_t value, std::uint32_t flags, const char* ansiText, const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveOrdinal_639();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, context, context2, value, flags, ansiText, inputWords);
}
/// @brief Exact-width types verified against SysWOW64 ret 32 & Build 26340 decomp (Rule-0). (ord=640 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=32B)
using TFnOrdinal_640 = std::int32_t(CBNT_WINAPI*)(HWND window, void* context, void* context2, std::int32_t value, std::uint32_t flags, const char** outText, std::int32_t value2, const std::uint16_t* inputWords);
[[nodiscard]] inline std::expected<TFnOrdinal_640, LoadError> ResolveOrdinal_640() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_640>(s_cache, ModuleName, 640U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_640(HWND window, void* context, void* context2, std::int32_t value, std::uint32_t flags, const char** outText, std::int32_t value2, const std::uint16_t* inputWords) noexcept
{
    const auto fn = ResolveOrdinal_640();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, context, context2, value, flags, outText, value2, inputWords);
}
/// @brief RSDS shlwapi.pdb SHGetSizeShared (4B stdcall). (ord=641 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=4B)
using TFnOrdinal_641 = std::size_t(CBNT_WINAPI*)(HANDLE sharedData);
[[nodiscard]] inline std::expected<TFnOrdinal_641, LoadError> ResolveOrdinal_641() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_641>(s_cache, ModuleName, 641U);
}
[[nodiscard]] inline std::expected<std::size_t, LoadError> InvokeOrdinal_641(HANDLE sharedData) noexcept
{
    const auto fn = ResolveOrdinal_641();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sharedData);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#442); intentionally absent from live runtime. (ord=642 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#442)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveOrdinal_642Address() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached(s_cache, ModuleName, 642U);
}
/// @brief Exact-width types verified against SysWOW64 ret 12 & Build 26340 decomp (Rule-0). (ord=643 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnOrdinal_643 = std::uintptr_t(CBNT_WINAPI*)(const std::uint16_t* inputWords, char* ansiBuffer, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnOrdinal_643, LoadError> ResolveOrdinal_643() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_643>(s_cache, ModuleName, 643U);
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeOrdinal_643(const std::uint16_t* inputWords, char* ansiBuffer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveOrdinal_643();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputWords, ansiBuffer, flags);
}
/// @brief Forwarded to shcore!IStream_ReadStrLong (#107), exact x86_bytes=8 (Rule-0). (ord=644 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=SHCORE.#107)
using TFnOrdinal_644 = std::int32_t(CBNT_WINAPI*)(const std::uint64_t* inputQwords, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_644, LoadError> ResolveOrdinal_644() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_644>(s_cache, ModuleName, 644U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_644(const std::uint64_t* inputQwords, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_644();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputQwords, outPointer);
}
/// @brief Forwarded to shcore!IStream_WriteStrLong (#108), exact x86_bytes=8 (Rule-0). (ord=645 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=SHCORE.#108)
using TFnOrdinal_645 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnOrdinal_645, LoadError> ResolveOrdinal_645() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_645>(s_cache, ModuleName, 645U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_645(std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveOrdinal_645();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2);
}
/// @brief Forwarded to shcore!SHManagedCreateFile (#101), exact x86_bytes=28 (Rule-0). (ord=646 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B | fwd=SHCORE.#101)
using TFnOrdinal_646 = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, std::uint32_t flags, std::uint32_t flags2, std::uint32_t flags3, std::uint32_t flags4, std::uint32_t flags5, void* context);
[[nodiscard]] inline std::expected<TFnOrdinal_646, LoadError> ResolveOrdinal_646() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_646>(s_cache, ModuleName, 646U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_646(wchar_t* buffer, std::uint32_t flags, std::uint32_t flags2, std::uint32_t flags3, std::uint32_t flags4, std::uint32_t flags5, void* context) noexcept
{
    const auto fn = ResolveOrdinal_646();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, flags, flags2, flags3, flags4, flags5, context);
}
/// @brief Forwarded to shcore!SHManagedCreateStreamOnFile (#100), exact x86_bytes=28 (Rule-0). (ord=647 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B | fwd=SHCORE.#100)
using TFnOrdinal_647 = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, std::uint32_t flags, std::uint32_t flags2, std::int32_t value, std::int32_t value2, std::uint32_t flags3, void** outPointer);
[[nodiscard]] inline std::expected<TFnOrdinal_647, LoadError> ResolveOrdinal_647() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_647>(s_cache, ModuleName, 647U);
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeOrdinal_647(wchar_t* buffer, std::uint32_t flags, std::uint32_t flags2, std::int32_t value, std::int32_t value2, std::uint32_t flags3, void** outPointer) noexcept
{
    const auto fn = ResolveOrdinal_647();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, flags, flags2, value, value2, flags3, outPointer);
}
/// @brief Forwarded to shcore!SHWaitForThreadWithWakeMask (#161), exact x86_bytes=12 (Rule-0). (ord=648 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B | fwd=SHCORE.#161)
using TFnOrdinal_648 = std::uint32_t(CBNT_WINAPI*)(HANDLE handle, std::uint32_t flags, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnOrdinal_648, LoadError> ResolveOrdinal_648() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerOrdinalCached<TFnOrdinal_648>(s_cache, ModuleName, 648U);
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeOrdinal_648(HANDLE handle, std::uint32_t flags, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveOrdinal_648();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, flags, flags2);
}
/// @brief Dynamic wrapper for `AssocCreate` (ord=579 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnAssocCreate = std::int32_t(CBNT_WINAPI*)(GUID clsid, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnAssocCreate, LoadError> ResolveAssocCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAssocCreate>(s_cache, ModuleName, "AssocCreate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAssocCreate(GUID clsid, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveAssocCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clsid, riid, ppv);
}
/// @brief Dynamic wrapper for `AssocGetPerceivedType` (ord=584 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnAssocGetPerceivedType = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszExt, void* ptype, void* pflag, wchar_t** ppszType);
[[nodiscard]] inline std::expected<TFnAssocGetPerceivedType, LoadError> ResolveAssocGetPerceivedType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAssocGetPerceivedType>(s_cache, ModuleName, "AssocGetPerceivedType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAssocGetPerceivedType(const wchar_t* pszExt, void* ptype, void* pflag, wchar_t** ppszType) noexcept
{
    const auto fn = ResolveAssocGetPerceivedType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszExt, ptype, pflag, ppszType);
}
/// @brief Dynamic wrapper for `AssocIsDangerous` (ord=585 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnAssocIsDangerous = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszAssoc);
[[nodiscard]] inline std::expected<TFnAssocIsDangerous, LoadError> ResolveAssocIsDangerous() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAssocIsDangerous>(s_cache, ModuleName, "AssocIsDangerous");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAssocIsDangerous(const wchar_t* pszAssoc) noexcept
{
    const auto fn = ResolveAssocIsDangerous();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszAssoc);
}
/// @brief Dynamic wrapper for `AssocQueryKeyA` (ord=586 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnAssocQueryKeyA = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint32_t key, const char* pszAssoc, const char* pszExtra, HKEY* phkeyOut);
[[nodiscard]] inline std::expected<TFnAssocQueryKeyA, LoadError> ResolveAssocQueryKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAssocQueryKeyA>(s_cache, ModuleName, "AssocQueryKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAssocQueryKeyA(std::uint32_t flags, std::uint32_t key, const char* pszAssoc, const char* pszExtra, HKEY* phkeyOut) noexcept
{
    const auto fn = ResolveAssocQueryKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, key, pszAssoc, pszExtra, phkeyOut);
}
/// @brief Dynamic wrapper for `AssocQueryKeyW` (ord=587 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnAssocQueryKeyW = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint32_t key, const wchar_t* pszAssoc, const wchar_t* pszExtra, HKEY* phkeyOut);
[[nodiscard]] inline std::expected<TFnAssocQueryKeyW, LoadError> ResolveAssocQueryKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAssocQueryKeyW>(s_cache, ModuleName, "AssocQueryKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAssocQueryKeyW(std::uint32_t flags, std::uint32_t key, const wchar_t* pszAssoc, const wchar_t* pszExtra, HKEY* phkeyOut) noexcept
{
    const auto fn = ResolveAssocQueryKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, key, pszAssoc, pszExtra, phkeyOut);
}
/// @brief Dynamic wrapper for `AssocQueryStringA` (ord=588 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnAssocQueryStringA = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint32_t str, const char* pszAssoc, const char* pszExtra, char* pszOut, std::uint32_t* pcchOut);
[[nodiscard]] inline std::expected<TFnAssocQueryStringA, LoadError> ResolveAssocQueryStringA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAssocQueryStringA>(s_cache, ModuleName, "AssocQueryStringA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAssocQueryStringA(std::uint32_t flags, std::uint32_t str, const char* pszAssoc, const char* pszExtra, char* pszOut, std::uint32_t* pcchOut) noexcept
{
    const auto fn = ResolveAssocQueryStringA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, str, pszAssoc, pszExtra, pszOut, pcchOut);
}
/// @brief Dynamic wrapper for `AssocQueryStringByKeyA` (ord=589 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnAssocQueryStringByKeyA = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint32_t str, HKEY hkAssoc, const char* pszExtra, char* pszOut, std::uint32_t* pcchOut);
[[nodiscard]] inline std::expected<TFnAssocQueryStringByKeyA, LoadError> ResolveAssocQueryStringByKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAssocQueryStringByKeyA>(s_cache, ModuleName, "AssocQueryStringByKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAssocQueryStringByKeyA(std::uint32_t flags, std::uint32_t str, HKEY hkAssoc, const char* pszExtra, char* pszOut, std::uint32_t* pcchOut) noexcept
{
    const auto fn = ResolveAssocQueryStringByKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, str, hkAssoc, pszExtra, pszOut, pcchOut);
}
/// @brief Dynamic wrapper for `AssocQueryStringByKeyW` (ord=590 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnAssocQueryStringByKeyW = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint32_t str, HKEY hkAssoc, const wchar_t* pszExtra, wchar_t* pszOut, std::uint32_t* pcchOut);
[[nodiscard]] inline std::expected<TFnAssocQueryStringByKeyW, LoadError> ResolveAssocQueryStringByKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAssocQueryStringByKeyW>(s_cache, ModuleName, "AssocQueryStringByKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAssocQueryStringByKeyW(std::uint32_t flags, std::uint32_t str, HKEY hkAssoc, const wchar_t* pszExtra, wchar_t* pszOut, std::uint32_t* pcchOut) noexcept
{
    const auto fn = ResolveAssocQueryStringByKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, str, hkAssoc, pszExtra, pszOut, pcchOut);
}
/// @brief Dynamic wrapper for `AssocQueryStringW` (ord=591 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnAssocQueryStringW = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint32_t str, const wchar_t* pszAssoc, const wchar_t* pszExtra, wchar_t* pszOut, std::uint32_t* pcchOut);
[[nodiscard]] inline std::expected<TFnAssocQueryStringW, LoadError> ResolveAssocQueryStringW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAssocQueryStringW>(s_cache, ModuleName, "AssocQueryStringW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeAssocQueryStringW(std::uint32_t flags, std::uint32_t str, const wchar_t* pszAssoc, const wchar_t* pszExtra, wchar_t* pszOut, std::uint32_t* pcchOut) noexcept
{
    const auto fn = ResolveAssocQueryStringW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, str, pszAssoc, pszExtra, pszOut, pcchOut);
}
/// @brief Dynamic wrapper for `ChrCmpIA` (ord=592 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnChrCmpIA = std::int32_t(CBNT_WINAPI*)(std::uint16_t w1, std::uint16_t w2);
[[nodiscard]] inline std::expected<TFnChrCmpIA, LoadError> ResolveChrCmpIA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnChrCmpIA>(s_cache, ModuleName, "ChrCmpIA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeChrCmpIA(std::uint16_t w1, std::uint16_t w2) noexcept
{
    const auto fn = ResolveChrCmpIA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(w1, w2);
}
/// @brief Dynamic wrapper for `ChrCmpIW` (ord=593 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnChrCmpIW = std::int32_t(CBNT_WINAPI*)(wchar_t w1, wchar_t w2);
[[nodiscard]] inline std::expected<TFnChrCmpIW, LoadError> ResolveChrCmpIW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnChrCmpIW>(s_cache, ModuleName, "ChrCmpIW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeChrCmpIW(wchar_t w1, wchar_t w2) noexcept
{
    const auto fn = ResolveChrCmpIW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(w1, w2);
}
/// @brief Dynamic wrapper for `ColorAdjustLuma` (ord=594 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnColorAdjustLuma = std::uint32_t(CBNT_WINAPI*)(std::uint32_t clrRGB, std::int32_t n, std::int32_t fScale);
[[nodiscard]] inline std::expected<TFnColorAdjustLuma, LoadError> ResolveColorAdjustLuma() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnColorAdjustLuma>(s_cache, ModuleName, "ColorAdjustLuma");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeColorAdjustLuma(std::uint32_t clrRGB, std::int32_t n, std::int32_t fScale) noexcept
{
    const auto fn = ResolveColorAdjustLuma();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clrRGB, n, fScale);
}
/// @brief Dynamic wrapper for `ColorHLSToRGB` (ord=595 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnColorHLSToRGB = std::uint32_t(CBNT_WINAPI*)(std::uint16_t wHue, std::uint16_t wLuminance, std::uint16_t wSaturation);
[[nodiscard]] inline std::expected<TFnColorHLSToRGB, LoadError> ResolveColorHLSToRGB() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnColorHLSToRGB>(s_cache, ModuleName, "ColorHLSToRGB");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeColorHLSToRGB(std::uint16_t wHue, std::uint16_t wLuminance, std::uint16_t wSaturation) noexcept
{
    const auto fn = ResolveColorHLSToRGB();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wHue, wLuminance, wSaturation);
}
/// @brief Dynamic wrapper for `ColorRGBToHLS` (ord=607 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnColorRGBToHLS = void(CBNT_WINAPI*)(std::uint32_t clrRGB, std::uint16_t* pwHue, std::uint16_t* pwLuminance, std::uint16_t* pwSaturation);
[[nodiscard]] inline std::expected<TFnColorRGBToHLS, LoadError> ResolveColorRGBToHLS() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnColorRGBToHLS>(s_cache, ModuleName, "ColorRGBToHLS");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeColorRGBToHLS(std::uint32_t clrRGB, std::uint16_t* pwHue, std::uint16_t* pwLuminance, std::uint16_t* pwSaturation) noexcept
{
    const auto fn = ResolveColorRGBToHLS();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(clrRGB, pwHue, pwLuminance, pwSaturation);
    return {};
}
/// @brief Dynamic wrapper for `ConnectToConnectionPoint` (ord=168 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnConnectToConnectionPoint = std::int32_t(CBNT_WINAPI*)(void* punk, const GUID* riidEvent, std::int32_t fConnect, void* punkTarget, std::uint32_t* pdwCookie, void** ppcpOut);
[[nodiscard]] inline std::expected<TFnConnectToConnectionPoint, LoadError> ResolveConnectToConnectionPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnConnectToConnectionPoint>(s_cache, ModuleName, "ConnectToConnectionPoint");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeConnectToConnectionPoint(void* punk, const GUID* riidEvent, std::int32_t fConnect, void* punkTarget, std::uint32_t* pdwCookie, void** ppcpOut) noexcept
{
    const auto fn = ResolveConnectToConnectionPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(punk, riidEvent, fConnect, punkTarget, pdwCookie, ppcpOut);
}
/// @brief Official Microsoft Build 26340 PDB LF_FUNC_ID (msxml6.pdb). (ord=569 | minBuild=26100 | abi=pdb_ipi_verified | syswow64Ret=8B)
using TFnDelayLoadFailureHook = void*(CBNT_WINAPI*)(std::uint32_t flags, void* delayLoadInfo);
[[nodiscard]] inline std::expected<TFnDelayLoadFailureHook, LoadError> ResolveDelayLoadFailureHook() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDelayLoadFailureHook>(s_cache, ModuleName, "DelayLoadFailureHook");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeDelayLoadFailureHook(std::uint32_t flags, void* delayLoadInfo) noexcept
{
    const auto fn = ResolveDelayLoadFailureHook();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, delayLoadInfo);
}
/// @brief Dynamic wrapper for `DllGetClassObject` (ord=608 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `DllGetVersion` (ord=609 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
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
/// @brief Forwarded to shcore!GUIDFromStringW (#200), exact x86_bytes=8 (Rule-0). (ord=270 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B | fwd=SHCORE.#200)
using TFnGUIDFromStringW = std::int32_t(CBNT_WINAPI*)(wchar_t* buffer, void* context);
[[nodiscard]] inline std::expected<TFnGUIDFromStringW, LoadError> ResolveGUIDFromStringW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGUIDFromStringW>(s_cache, ModuleName, "GUIDFromStringW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGUIDFromStringW(wchar_t* buffer, void* context) noexcept
{
    const auto fn = ResolveGUIDFromStringW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, context);
}
/// @brief Dynamic wrapper for `GetAcceptLanguagesA` (ord=14 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnGetAcceptLanguagesA = std::int32_t(CBNT_WINAPI*)(char* psz, std::uint32_t* pcch);
[[nodiscard]] inline std::expected<TFnGetAcceptLanguagesA, LoadError> ResolveGetAcceptLanguagesA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetAcceptLanguagesA>(s_cache, ModuleName, "GetAcceptLanguagesA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetAcceptLanguagesA(char* psz, std::uint32_t* pcch) noexcept
{
    const auto fn = ResolveGetAcceptLanguagesA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz, pcch);
}
/// @brief Dynamic wrapper for `GetAcceptLanguagesW` (ord=15 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnGetAcceptLanguagesW = std::int32_t(CBNT_WINAPI*)(wchar_t* psz, std::uint32_t* pcch);
[[nodiscard]] inline std::expected<TFnGetAcceptLanguagesW, LoadError> ResolveGetAcceptLanguagesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetAcceptLanguagesW>(s_cache, ModuleName, "GetAcceptLanguagesW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetAcceptLanguagesW(wchar_t* psz, std::uint32_t* pcch) noexcept
{
    const auto fn = ResolveGetAcceptLanguagesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz, pcch);
}
/// @brief Dynamic wrapper for `GetMenuPosFromID` (ord=610 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnGetMenuPosFromID = std::int32_t(CBNT_WINAPI*)(HMENU hmenu, std::uint32_t id);
[[nodiscard]] inline std::expected<TFnGetMenuPosFromID, LoadError> ResolveGetMenuPosFromID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetMenuPosFromID>(s_cache, ModuleName, "GetMenuPosFromID");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeGetMenuPosFromID(HMENU hmenu, std::uint32_t id) noexcept
{
    const auto fn = ResolveGetMenuPosFromID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hmenu, id);
}
/// @brief Dynamic wrapper for `HashData` (ord=612 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnHashData = std::int32_t(CBNT_WINAPI*)(std::uint8_t* pbData, std::uint32_t cbData, std::uint8_t* pbHash, std::uint32_t cbHash);
[[nodiscard]] inline std::expected<TFnHashData, LoadError> ResolveHashData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHashData>(s_cache, ModuleName, "HashData");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeHashData(std::uint8_t* pbData, std::uint32_t cbData, std::uint8_t* pbHash, std::uint32_t cbHash) noexcept
{
    const auto fn = ResolveHashData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pbData, cbData, pbHash, cbHash);
}
/// @brief Dynamic wrapper for `IStream_Copy` (ord=568 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnIStream_Copy = std::int32_t(CBNT_WINAPI*)(void* pstmFrom, void* pstmTo, std::uint32_t cb);
[[nodiscard]] inline std::expected<TFnIStream_Copy, LoadError> ResolveIStream_Copy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIStream_Copy>(s_cache, ModuleName, "IStream_Copy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIStream_Copy(void* pstmFrom, void* pstmTo, std::uint32_t cb) noexcept
{
    const auto fn = ResolveIStream_Copy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstmFrom, pstmTo, cb);
}
/// @brief Dynamic wrapper for `IStream_Read` (ord=184 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnIStream_Read = std::int32_t(CBNT_WINAPI*)(void* pstm, void* pv, std::uint32_t cb);
[[nodiscard]] inline std::expected<TFnIStream_Read, LoadError> ResolveIStream_Read() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIStream_Read>(s_cache, ModuleName, "IStream_Read");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIStream_Read(void* pstm, void* pv, std::uint32_t cb) noexcept
{
    const auto fn = ResolveIStream_Read();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstm, pv, cb);
}
/// @brief Dynamic wrapper for `IStream_ReadPidl` (ord=512 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnIStream_ReadPidl = std::int32_t(CBNT_WINAPI*)(void* pstm, void* ppidlOut);
[[nodiscard]] inline std::expected<TFnIStream_ReadPidl, LoadError> ResolveIStream_ReadPidl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIStream_ReadPidl>(s_cache, ModuleName, "IStream_ReadPidl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIStream_ReadPidl(void* pstm, void* ppidlOut) noexcept
{
    const auto fn = ResolveIStream_ReadPidl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstm, ppidlOut);
}
/// @brief Dynamic wrapper for `IStream_ReadStr` (ord=596 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnIStream_ReadStr = std::int32_t(CBNT_WINAPI*)(void* pstm, wchar_t** ppsz);
[[nodiscard]] inline std::expected<TFnIStream_ReadStr, LoadError> ResolveIStream_ReadStr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIStream_ReadStr>(s_cache, ModuleName, "IStream_ReadStr");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIStream_ReadStr(void* pstm, wchar_t** ppsz) noexcept
{
    const auto fn = ResolveIStream_ReadStr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstm, ppsz);
}
/// @brief Dynamic wrapper for `IStream_Reset` (ord=213 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnIStream_Reset = std::int32_t(CBNT_WINAPI*)(void* pstm);
[[nodiscard]] inline std::expected<TFnIStream_Reset, LoadError> ResolveIStream_Reset() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIStream_Reset>(s_cache, ModuleName, "IStream_Reset");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIStream_Reset(void* pstm) noexcept
{
    const auto fn = ResolveIStream_Reset();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstm);
}
/// @brief Dynamic wrapper for `IStream_Size` (ord=214 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnIStream_Size = std::int32_t(CBNT_WINAPI*)(void* pstm, ULARGE_INTEGER* pui);
[[nodiscard]] inline std::expected<TFnIStream_Size, LoadError> ResolveIStream_Size() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIStream_Size>(s_cache, ModuleName, "IStream_Size");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIStream_Size(void* pstm, ULARGE_INTEGER* pui) noexcept
{
    const auto fn = ResolveIStream_Size();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstm, pui);
}
/// @brief Dynamic wrapper for `IStream_Write` (ord=212 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnIStream_Write = std::int32_t(CBNT_WINAPI*)(void* pstm, const void* pv, std::uint32_t cb);
[[nodiscard]] inline std::expected<TFnIStream_Write, LoadError> ResolveIStream_Write() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIStream_Write>(s_cache, ModuleName, "IStream_Write");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIStream_Write(void* pstm, const void* pv, std::uint32_t cb) noexcept
{
    const auto fn = ResolveIStream_Write();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstm, pv, cb);
}
/// @brief Dynamic wrapper for `IStream_WritePidl` (ord=513 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnIStream_WritePidl = std::int32_t(CBNT_WINAPI*)(void* pstm, const void* pidlWrite);
[[nodiscard]] inline std::expected<TFnIStream_WritePidl, LoadError> ResolveIStream_WritePidl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIStream_WritePidl>(s_cache, ModuleName, "IStream_WritePidl");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIStream_WritePidl(void* pstm, const void* pidlWrite) noexcept
{
    const auto fn = ResolveIStream_WritePidl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstm, pidlWrite);
}
/// @brief Dynamic wrapper for `IStream_WriteStr` (ord=597 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnIStream_WriteStr = std::int32_t(CBNT_WINAPI*)(void* pstm, const wchar_t* psz);
[[nodiscard]] inline std::expected<TFnIStream_WriteStr, LoadError> ResolveIStream_WriteStr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIStream_WriteStr>(s_cache, ModuleName, "IStream_WriteStr");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIStream_WriteStr(void* pstm, const wchar_t* psz) noexcept
{
    const auto fn = ResolveIStream_WriteStr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstm, psz);
}
/// @brief Dynamic wrapper for `IUnknown_AtomicRelease` (ord=169 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnIUnknown_AtomicRelease = void(CBNT_WINAPI*)(void** ppunk);
[[nodiscard]] inline std::expected<TFnIUnknown_AtomicRelease, LoadError> ResolveIUnknown_AtomicRelease() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIUnknown_AtomicRelease>(s_cache, ModuleName, "IUnknown_AtomicRelease");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeIUnknown_AtomicRelease(void** ppunk) noexcept
{
    const auto fn = ResolveIUnknown_AtomicRelease();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(ppunk);
    return {};
}
/// @brief Dynamic wrapper for `IUnknown_Exec` (ord=164 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnIUnknown_Exec = std::int32_t(CBNT_WINAPI*)(void* context, std::uintptr_t contextValue, std::uint32_t flags, std::uint32_t flags2, std::uintptr_t contextValue2, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnIUnknown_Exec, LoadError> ResolveIUnknown_Exec() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIUnknown_Exec>(s_cache, ModuleName, "IUnknown_Exec");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIUnknown_Exec(void* context, std::uintptr_t contextValue, std::uint32_t flags, std::uint32_t flags2, std::uintptr_t contextValue2, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveIUnknown_Exec();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextValue, flags, flags2, contextValue2, contextValue3);
}
/// @brief Dynamic wrapper for `IUnknown_GetSite` (ord=256 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnIUnknown_GetSite = std::int32_t(CBNT_WINAPI*)(void* punk, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnIUnknown_GetSite, LoadError> ResolveIUnknown_GetSite() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIUnknown_GetSite>(s_cache, ModuleName, "IUnknown_GetSite");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIUnknown_GetSite(void* punk, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveIUnknown_GetSite();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(punk, riid, ppv);
}
/// @brief Dynamic wrapper for `IUnknown_GetWindow` (ord=172 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnIUnknown_GetWindow = std::int32_t(CBNT_WINAPI*)(void* punk, HWND* phwnd);
[[nodiscard]] inline std::expected<TFnIUnknown_GetWindow, LoadError> ResolveIUnknown_GetWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIUnknown_GetWindow>(s_cache, ModuleName, "IUnknown_GetWindow");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIUnknown_GetWindow(void* punk, HWND* phwnd) noexcept
{
    const auto fn = ResolveIUnknown_GetWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(punk, phwnd);
}
/// @brief Dynamic wrapper for `IUnknown_QueryService` (ord=176 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnIUnknown_QueryService = std::int32_t(CBNT_WINAPI*)(void* punk, const GUID* guidService, const GUID* riid, void** ppvOut);
[[nodiscard]] inline std::expected<TFnIUnknown_QueryService, LoadError> ResolveIUnknown_QueryService() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIUnknown_QueryService>(s_cache, ModuleName, "IUnknown_QueryService");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIUnknown_QueryService(void* punk, const GUID* guidService, const GUID* riid, void** ppvOut) noexcept
{
    const auto fn = ResolveIUnknown_QueryService();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(punk, guidService, riid, ppvOut);
}
/// @brief Dynamic wrapper for `IUnknown_QueryStatus` (ord=163 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnIUnknown_QueryStatus = std::int32_t(CBNT_WINAPI*)(void* objectContext, std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnIUnknown_QueryStatus, LoadError> ResolveIUnknown_QueryStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIUnknown_QueryStatus>(s_cache, ModuleName, "IUnknown_QueryStatus");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIUnknown_QueryStatus(void* objectContext, std::uintptr_t contextValue, std::uint32_t flags, std::uintptr_t contextValue2, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveIUnknown_QueryStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, contextValue, flags, contextValue2, contextValue3);
}
/// @brief Dynamic wrapper for `IUnknown_Set` (ord=199 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnIUnknown_Set = void(CBNT_WINAPI*)(void** ppunk, void* punk);
[[nodiscard]] inline std::expected<TFnIUnknown_Set, LoadError> ResolveIUnknown_Set() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIUnknown_Set>(s_cache, ModuleName, "IUnknown_Set");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeIUnknown_Set(void** ppunk, void* punk) noexcept
{
    const auto fn = ResolveIUnknown_Set();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(ppunk, punk);
    return {};
}
/// @brief Dynamic wrapper for `IUnknown_SetSite` (ord=174 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnIUnknown_SetSite = std::int32_t(CBNT_WINAPI*)(void* punk, void* punkSite);
[[nodiscard]] inline std::expected<TFnIUnknown_SetSite, LoadError> ResolveIUnknown_SetSite() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIUnknown_SetSite>(s_cache, ModuleName, "IUnknown_SetSite");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIUnknown_SetSite(void* punk, void* punkSite) noexcept
{
    const auto fn = ResolveIUnknown_SetSite();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(punk, punkSite);
}
/// @brief Dynamic wrapper for `IntlStrEqWorkerA` (ord=620 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnIntlStrEqWorkerA = std::int32_t(CBNT_WINAPI*)(std::int32_t fCaseSens, const char* string1, const char* string2, std::int32_t nChar);
[[nodiscard]] inline std::expected<TFnIntlStrEqWorkerA, LoadError> ResolveIntlStrEqWorkerA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIntlStrEqWorkerA>(s_cache, ModuleName, "IntlStrEqWorkerA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIntlStrEqWorkerA(std::int32_t fCaseSens, const char* string1, const char* string2, std::int32_t nChar) noexcept
{
    const auto fn = ResolveIntlStrEqWorkerA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fCaseSens, string1, string2, nChar);
}
/// @brief Dynamic wrapper for `IntlStrEqWorkerW` (ord=622 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnIntlStrEqWorkerW = std::int32_t(CBNT_WINAPI*)(std::int32_t fCaseSens, const wchar_t* string1, const wchar_t* string2, std::int32_t nChar);
[[nodiscard]] inline std::expected<TFnIntlStrEqWorkerW, LoadError> ResolveIntlStrEqWorkerW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIntlStrEqWorkerW>(s_cache, ModuleName, "IntlStrEqWorkerW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIntlStrEqWorkerW(std::int32_t fCaseSens, const wchar_t* string1, const wchar_t* string2, std::int32_t nChar) noexcept
{
    const auto fn = ResolveIntlStrEqWorkerW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fCaseSens, string1, string2, nChar);
}
/// @brief Dynamic wrapper for `IsCharSpaceA` (ord=623 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnIsCharSpaceA = std::int32_t(CBNT_WINAPI*)(char wch);
[[nodiscard]] inline std::expected<TFnIsCharSpaceA, LoadError> ResolveIsCharSpaceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsCharSpaceA>(s_cache, ModuleName, "IsCharSpaceA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsCharSpaceA(char wch) noexcept
{
    const auto fn = ResolveIsCharSpaceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wch);
}
/// @brief Dynamic wrapper for `IsCharSpaceW` (ord=29 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnIsCharSpaceW = std::int32_t(CBNT_WINAPI*)(wchar_t wch);
[[nodiscard]] inline std::expected<TFnIsCharSpaceW, LoadError> ResolveIsCharSpaceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsCharSpaceW>(s_cache, ModuleName, "IsCharSpaceW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsCharSpaceW(wchar_t wch) noexcept
{
    const auto fn = ResolveIsCharSpaceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wch);
}
/// @brief Dynamic wrapper for `IsInternetESCEnabled` (ord=553 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnIsInternetESCEnabled = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnIsInternetESCEnabled, LoadError> ResolveIsInternetESCEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsInternetESCEnabled>(s_cache, ModuleName, "IsInternetESCEnabled");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsInternetESCEnabled() noexcept
{
    const auto fn = ResolveIsInternetESCEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `IsOS` (ord=437 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnIsOS = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwOS);
[[nodiscard]] inline std::expected<TFnIsOS, LoadError> ResolveIsOS() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIsOS>(s_cache, ModuleName, "IsOS");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIsOS(std::uint32_t dwOS) noexcept
{
    const auto fn = ResolveIsOS();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwOS);
}
/// @brief Exact x86 ABI verified via ShLwApi.Lib:_MLLoadLibraryA@12. Cross-DLL semantic thunk matching LoadLibraryExA (exact x86_bytes=12). (ord=377 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B)
using TFnMLLoadLibraryA = HMODULE(CBNT_WINAPI*)(const char* libFileName, HANDLE hFile, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnMLLoadLibraryA, LoadError> ResolveMLLoadLibraryA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMLLoadLibraryA>(s_cache, ModuleName, "MLLoadLibraryA");
}
[[nodiscard]] inline std::expected<HMODULE, LoadError> InvokeMLLoadLibraryA(const char* libFileName, HANDLE hFile, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveMLLoadLibraryA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(libFileName, hFile, dwFlags);
}
/// @brief Exact x86 ABI verified via ShLwApi.Lib:_MLLoadLibraryW@12. Cross-DLL semantic thunk matching LoadLibraryExW (exact x86_bytes=12). (ord=378 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B)
using TFnMLLoadLibraryW = HMODULE(CBNT_WINAPI*)(const wchar_t* libFileName, HANDLE hFile, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnMLLoadLibraryW, LoadError> ResolveMLLoadLibraryW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnMLLoadLibraryW>(s_cache, ModuleName, "MLLoadLibraryW");
}
[[nodiscard]] inline std::expected<HMODULE, LoadError> InvokeMLLoadLibraryW(const wchar_t* libFileName, HANDLE hFile, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveMLLoadLibraryW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(libFileName, hFile, dwFlags);
}
/// @brief Dynamic wrapper for `ParseURLA` (ord=1 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnParseURLA = std::int32_t(CBNT_WINAPI*)(const char* pcszURL, void* ppu);
[[nodiscard]] inline std::expected<TFnParseURLA, LoadError> ResolveParseURLA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnParseURLA>(s_cache, ModuleName, "ParseURLA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeParseURLA(const char* pcszURL, void* ppu) noexcept
{
    const auto fn = ResolveParseURLA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pcszURL, ppu);
}
/// @brief Dynamic wrapper for `ParseURLW` (ord=2 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnParseURLW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pcszURL, void* ppu);
[[nodiscard]] inline std::expected<TFnParseURLW, LoadError> ResolveParseURLW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnParseURLW>(s_cache, ModuleName, "ParseURLW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeParseURLW(const wchar_t* pcszURL, void* ppu) noexcept
{
    const auto fn = ResolveParseURLW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pcszURL, ppu);
}
/// @brief Dynamic wrapper for `PathAddBackslashA` (ord=624 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathAddBackslashA = char*(CBNT_WINAPI*)(char* pszPath);
[[nodiscard]] inline std::expected<TFnPathAddBackslashA, LoadError> ResolvePathAddBackslashA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathAddBackslashA>(s_cache, ModuleName, "PathAddBackslashA");
}
[[nodiscard]] inline std::expected<char*, LoadError> InvokePathAddBackslashA(char* pszPath) noexcept
{
    const auto fn = ResolvePathAddBackslashA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathAddBackslashW` (ord=625 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathAddBackslashW = wchar_t*(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathAddBackslashW, LoadError> ResolvePathAddBackslashW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathAddBackslashW>(s_cache, ModuleName, "PathAddBackslashW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokePathAddBackslashW(wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathAddBackslashW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathAddExtensionA` (ord=649 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathAddExtensionA = std::int32_t(CBNT_WINAPI*)(char* pszPath, const char* pszExt);
[[nodiscard]] inline std::expected<TFnPathAddExtensionA, LoadError> ResolvePathAddExtensionA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathAddExtensionA>(s_cache, ModuleName, "PathAddExtensionA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathAddExtensionA(char* pszPath, const char* pszExt) noexcept
{
    const auto fn = ResolvePathAddExtensionA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszExt);
}
/// @brief Dynamic wrapper for `PathAddExtensionW` (ord=650 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathAddExtensionW = std::int32_t(CBNT_WINAPI*)(wchar_t* pszPath, const wchar_t* pszExt);
[[nodiscard]] inline std::expected<TFnPathAddExtensionW, LoadError> ResolvePathAddExtensionW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathAddExtensionW>(s_cache, ModuleName, "PathAddExtensionW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathAddExtensionW(wchar_t* pszPath, const wchar_t* pszExt) noexcept
{
    const auto fn = ResolvePathAddExtensionW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszExt);
}
/// @brief Dynamic wrapper for `PathAppendA` (ord=651 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathAppendA = std::int32_t(CBNT_WINAPI*)(char* pszPath, const char* pszMore);
[[nodiscard]] inline std::expected<TFnPathAppendA, LoadError> ResolvePathAppendA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathAppendA>(s_cache, ModuleName, "PathAppendA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathAppendA(char* pszPath, const char* pszMore) noexcept
{
    const auto fn = ResolvePathAppendA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszMore);
}
/// @brief Dynamic wrapper for `PathAppendW` (ord=652 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathAppendW = std::int32_t(CBNT_WINAPI*)(wchar_t* pszPath, const wchar_t* pszMore);
[[nodiscard]] inline std::expected<TFnPathAppendW, LoadError> ResolvePathAppendW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathAppendW>(s_cache, ModuleName, "PathAppendW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathAppendW(wchar_t* pszPath, const wchar_t* pszMore) noexcept
{
    const auto fn = ResolvePathAppendW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszMore);
}
/// @brief Dynamic wrapper for `PathBuildRootA` (ord=653 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathBuildRootA = char*(CBNT_WINAPI*)(char* pszRoot, std::int32_t iDrive);
[[nodiscard]] inline std::expected<TFnPathBuildRootA, LoadError> ResolvePathBuildRootA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathBuildRootA>(s_cache, ModuleName, "PathBuildRootA");
}
[[nodiscard]] inline std::expected<char*, LoadError> InvokePathBuildRootA(char* pszRoot, std::int32_t iDrive) noexcept
{
    const auto fn = ResolvePathBuildRootA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszRoot, iDrive);
}
/// @brief Dynamic wrapper for `PathBuildRootW` (ord=654 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathBuildRootW = wchar_t*(CBNT_WINAPI*)(wchar_t* pszRoot, std::int32_t iDrive);
[[nodiscard]] inline std::expected<TFnPathBuildRootW, LoadError> ResolvePathBuildRootW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathBuildRootW>(s_cache, ModuleName, "PathBuildRootW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokePathBuildRootW(wchar_t* pszRoot, std::int32_t iDrive) noexcept
{
    const auto fn = ResolvePathBuildRootW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszRoot, iDrive);
}
/// @brief Dynamic wrapper for `PathCanonicalizeA` (ord=655 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathCanonicalizeA = std::int32_t(CBNT_WINAPI*)(char* pszBuf, const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathCanonicalizeA, LoadError> ResolvePathCanonicalizeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathCanonicalizeA>(s_cache, ModuleName, "PathCanonicalizeA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathCanonicalizeA(char* pszBuf, const char* pszPath) noexcept
{
    const auto fn = ResolvePathCanonicalizeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszBuf, pszPath);
}
/// @brief Dynamic wrapper for `PathCanonicalizeW` (ord=656 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathCanonicalizeW = std::int32_t(CBNT_WINAPI*)(wchar_t* pszBuf, const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathCanonicalizeW, LoadError> ResolvePathCanonicalizeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathCanonicalizeW>(s_cache, ModuleName, "PathCanonicalizeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathCanonicalizeW(wchar_t* pszBuf, const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathCanonicalizeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszBuf, pszPath);
}
/// @brief Dynamic wrapper for `PathCombineA` (ord=657 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathCombineA = char*(CBNT_WINAPI*)(char* pszDest, const char* pszDir, const char* pszFile);
[[nodiscard]] inline std::expected<TFnPathCombineA, LoadError> ResolvePathCombineA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathCombineA>(s_cache, ModuleName, "PathCombineA");
}
[[nodiscard]] inline std::expected<char*, LoadError> InvokePathCombineA(char* pszDest, const char* pszDir, const char* pszFile) noexcept
{
    const auto fn = ResolvePathCombineA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDest, pszDir, pszFile);
}
/// @brief Dynamic wrapper for `PathCombineW` (ord=658 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathCombineW = wchar_t*(CBNT_WINAPI*)(wchar_t* pszDest, const wchar_t* pszDir, const wchar_t* pszFile);
[[nodiscard]] inline std::expected<TFnPathCombineW, LoadError> ResolvePathCombineW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathCombineW>(s_cache, ModuleName, "PathCombineW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokePathCombineW(wchar_t* pszDest, const wchar_t* pszDir, const wchar_t* pszFile) noexcept
{
    const auto fn = ResolvePathCombineW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDest, pszDir, pszFile);
}
/// @brief Dynamic wrapper for `PathCommonPrefixA` (ord=659 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathCommonPrefixA = std::int32_t(CBNT_WINAPI*)(const char* pszFile1, const char* pszFile2, char* achPath);
[[nodiscard]] inline std::expected<TFnPathCommonPrefixA, LoadError> ResolvePathCommonPrefixA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathCommonPrefixA>(s_cache, ModuleName, "PathCommonPrefixA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathCommonPrefixA(const char* pszFile1, const char* pszFile2, char* achPath) noexcept
{
    const auto fn = ResolvePathCommonPrefixA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFile1, pszFile2, achPath);
}
/// @brief Dynamic wrapper for `PathCommonPrefixW` (ord=660 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathCommonPrefixW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszFile1, const wchar_t* pszFile2, wchar_t* achPath);
[[nodiscard]] inline std::expected<TFnPathCommonPrefixW, LoadError> ResolvePathCommonPrefixW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathCommonPrefixW>(s_cache, ModuleName, "PathCommonPrefixW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathCommonPrefixW(const wchar_t* pszFile1, const wchar_t* pszFile2, wchar_t* achPath) noexcept
{
    const auto fn = ResolvePathCommonPrefixW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFile1, pszFile2, achPath);
}
/// @brief Dynamic wrapper for `PathCompactPathA` (ord=661 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathCompactPathA = std::int32_t(CBNT_WINAPI*)(HDC hDC, char* pszPath, std::uint32_t dx);
[[nodiscard]] inline std::expected<TFnPathCompactPathA, LoadError> ResolvePathCompactPathA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathCompactPathA>(s_cache, ModuleName, "PathCompactPathA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathCompactPathA(HDC hDC, char* pszPath, std::uint32_t dx) noexcept
{
    const auto fn = ResolvePathCompactPathA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDC, pszPath, dx);
}
/// @brief Dynamic wrapper for `PathCompactPathExA` (ord=662 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnPathCompactPathExA = std::int32_t(CBNT_WINAPI*)(char* pszOut, const char* pszSrc, std::uint32_t cchMax, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnPathCompactPathExA, LoadError> ResolvePathCompactPathExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathCompactPathExA>(s_cache, ModuleName, "PathCompactPathExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathCompactPathExA(char* pszOut, const char* pszSrc, std::uint32_t cchMax, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolvePathCompactPathExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszOut, pszSrc, cchMax, dwFlags);
}
/// @brief Dynamic wrapper for `PathCompactPathExW` (ord=663 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnPathCompactPathExW = std::int32_t(CBNT_WINAPI*)(wchar_t* pszOut, const wchar_t* pszSrc, std::uint32_t cchMax, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnPathCompactPathExW, LoadError> ResolvePathCompactPathExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathCompactPathExW>(s_cache, ModuleName, "PathCompactPathExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathCompactPathExW(wchar_t* pszOut, const wchar_t* pszSrc, std::uint32_t cchMax, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolvePathCompactPathExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszOut, pszSrc, cchMax, dwFlags);
}
/// @brief Dynamic wrapper for `PathCompactPathW` (ord=664 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathCompactPathW = std::int32_t(CBNT_WINAPI*)(HDC hDC, wchar_t* pszPath, std::uint32_t dx);
[[nodiscard]] inline std::expected<TFnPathCompactPathW, LoadError> ResolvePathCompactPathW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathCompactPathW>(s_cache, ModuleName, "PathCompactPathW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathCompactPathW(HDC hDC, wchar_t* pszPath, std::uint32_t dx) noexcept
{
    const auto fn = ResolvePathCompactPathW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hDC, pszPath, dx);
}
/// @brief Dynamic wrapper for `PathCreateFromUrlA` (ord=665 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnPathCreateFromUrlA = std::int32_t(CBNT_WINAPI*)(const char* pszUrl, char* pszPath, std::uint32_t* pcchPath, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnPathCreateFromUrlA, LoadError> ResolvePathCreateFromUrlA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathCreateFromUrlA>(s_cache, ModuleName, "PathCreateFromUrlA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathCreateFromUrlA(const char* pszUrl, char* pszPath, std::uint32_t* pcchPath, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolvePathCreateFromUrlA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszUrl, pszPath, pcchPath, dwFlags);
}
/// @brief Dynamic wrapper for `PathCreateFromUrlAlloc` (ord=666 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathCreateFromUrlAlloc = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszIn, wchar_t** ppszOut, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnPathCreateFromUrlAlloc, LoadError> ResolvePathCreateFromUrlAlloc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathCreateFromUrlAlloc>(s_cache, ModuleName, "PathCreateFromUrlAlloc");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathCreateFromUrlAlloc(const wchar_t* pszIn, wchar_t** ppszOut, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolvePathCreateFromUrlAlloc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIn, ppszOut, dwFlags);
}
/// @brief Dynamic wrapper for `PathCreateFromUrlW` (ord=667 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnPathCreateFromUrlW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszUrl, wchar_t* pszPath, std::uint32_t* pcchPath, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnPathCreateFromUrlW, LoadError> ResolvePathCreateFromUrlW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathCreateFromUrlW>(s_cache, ModuleName, "PathCreateFromUrlW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathCreateFromUrlW(const wchar_t* pszUrl, wchar_t* pszPath, std::uint32_t* pcchPath, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolvePathCreateFromUrlW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszUrl, pszPath, pcchPath, dwFlags);
}
/// @brief Dynamic wrapper for `PathFileExistsA` (ord=668 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathFileExistsA = std::int32_t(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathFileExistsA, LoadError> ResolvePathFileExistsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathFileExistsA>(s_cache, ModuleName, "PathFileExistsA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathFileExistsA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathFileExistsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathFileExistsAndAttributesW` (ord=446 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnPathFileExistsAndAttributesW = std::uintptr_t(CBNT_WINAPI*)(wchar_t* pszPath, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnPathFileExistsAndAttributesW, LoadError> ResolvePathFileExistsAndAttributesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathFileExistsAndAttributesW>(s_cache, ModuleName, "PathFileExistsAndAttributesW");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokePathFileExistsAndAttributesW(wchar_t* pszPath, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolvePathFileExistsAndAttributesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, outValue);
}
/// @brief Dynamic wrapper for `PathFileExistsW` (ord=669 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathFileExistsW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathFileExistsW, LoadError> ResolvePathFileExistsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathFileExistsW>(s_cache, ModuleName, "PathFileExistsW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathFileExistsW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathFileExistsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathFindExtensionA` (ord=670 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathFindExtensionA = const char*(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathFindExtensionA, LoadError> ResolvePathFindExtensionA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathFindExtensionA>(s_cache, ModuleName, "PathFindExtensionA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokePathFindExtensionA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathFindExtensionA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathFindExtensionW` (ord=671 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathFindExtensionW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathFindExtensionW, LoadError> ResolvePathFindExtensionW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathFindExtensionW>(s_cache, ModuleName, "PathFindExtensionW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokePathFindExtensionW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathFindExtensionW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathFindFileNameA` (ord=672 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathFindFileNameA = const char*(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathFindFileNameA, LoadError> ResolvePathFindFileNameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathFindFileNameA>(s_cache, ModuleName, "PathFindFileNameA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokePathFindFileNameA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathFindFileNameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathFindFileNameW` (ord=673 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathFindFileNameW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathFindFileNameW, LoadError> ResolvePathFindFileNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathFindFileNameW>(s_cache, ModuleName, "PathFindFileNameW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokePathFindFileNameW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathFindFileNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathFindNextComponentA` (ord=674 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathFindNextComponentA = const char*(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathFindNextComponentA, LoadError> ResolvePathFindNextComponentA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathFindNextComponentA>(s_cache, ModuleName, "PathFindNextComponentA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokePathFindNextComponentA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathFindNextComponentA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathFindNextComponentW` (ord=675 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathFindNextComponentW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathFindNextComponentW, LoadError> ResolvePathFindNextComponentW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathFindNextComponentW>(s_cache, ModuleName, "PathFindNextComponentW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokePathFindNextComponentW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathFindNextComponentW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathFindOnPathA` (ord=676 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathFindOnPathA = std::int32_t(CBNT_WINAPI*)(char* pszPath, void* ppszOtherDirs);
[[nodiscard]] inline std::expected<TFnPathFindOnPathA, LoadError> ResolvePathFindOnPathA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathFindOnPathA>(s_cache, ModuleName, "PathFindOnPathA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathFindOnPathA(char* pszPath, void* ppszOtherDirs) noexcept
{
    const auto fn = ResolvePathFindOnPathA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, ppszOtherDirs);
}
/// @brief Dynamic wrapper for `PathFindOnPathW` (ord=677 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathFindOnPathW = std::int32_t(CBNT_WINAPI*)(wchar_t* pszPath, void* ppszOtherDirs);
[[nodiscard]] inline std::expected<TFnPathFindOnPathW, LoadError> ResolvePathFindOnPathW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathFindOnPathW>(s_cache, ModuleName, "PathFindOnPathW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathFindOnPathW(wchar_t* pszPath, void* ppszOtherDirs) noexcept
{
    const auto fn = ResolvePathFindOnPathW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, ppszOtherDirs);
}
/// @brief Dynamic wrapper for `PathFindSuffixArrayA` (ord=678 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathFindSuffixArrayA = const char*(CBNT_WINAPI*)(const char* pszPath, const void* apszSuffix, std::int32_t iArraySize);
[[nodiscard]] inline std::expected<TFnPathFindSuffixArrayA, LoadError> ResolvePathFindSuffixArrayA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathFindSuffixArrayA>(s_cache, ModuleName, "PathFindSuffixArrayA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokePathFindSuffixArrayA(const char* pszPath, const void* apszSuffix, std::int32_t iArraySize) noexcept
{
    const auto fn = ResolvePathFindSuffixArrayA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, apszSuffix, iArraySize);
}
/// @brief Dynamic wrapper for `PathFindSuffixArrayW` (ord=679 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathFindSuffixArrayW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszPath, const void* apszSuffix, std::int32_t iArraySize);
[[nodiscard]] inline std::expected<TFnPathFindSuffixArrayW, LoadError> ResolvePathFindSuffixArrayW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathFindSuffixArrayW>(s_cache, ModuleName, "PathFindSuffixArrayW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokePathFindSuffixArrayW(const wchar_t* pszPath, const void* apszSuffix, std::int32_t iArraySize) noexcept
{
    const auto fn = ResolvePathFindSuffixArrayW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, apszSuffix, iArraySize);
}
/// @brief Dynamic wrapper for `PathGetArgsA` (ord=680 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathGetArgsA = const char*(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathGetArgsA, LoadError> ResolvePathGetArgsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathGetArgsA>(s_cache, ModuleName, "PathGetArgsA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokePathGetArgsA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathGetArgsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathGetArgsW` (ord=681 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathGetArgsW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathGetArgsW, LoadError> ResolvePathGetArgsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathGetArgsW>(s_cache, ModuleName, "PathGetArgsW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokePathGetArgsW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathGetArgsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathGetCharTypeA` (ord=682 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathGetCharTypeA = std::uint32_t(CBNT_WINAPI*)(std::uint8_t ch);
[[nodiscard]] inline std::expected<TFnPathGetCharTypeA, LoadError> ResolvePathGetCharTypeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathGetCharTypeA>(s_cache, ModuleName, "PathGetCharTypeA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePathGetCharTypeA(std::uint8_t ch) noexcept
{
    const auto fn = ResolvePathGetCharTypeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ch);
}
/// @brief Dynamic wrapper for `PathGetCharTypeW` (ord=683 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathGetCharTypeW = std::uint32_t(CBNT_WINAPI*)(wchar_t ch);
[[nodiscard]] inline std::expected<TFnPathGetCharTypeW, LoadError> ResolvePathGetCharTypeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathGetCharTypeW>(s_cache, ModuleName, "PathGetCharTypeW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokePathGetCharTypeW(wchar_t ch) noexcept
{
    const auto fn = ResolvePathGetCharTypeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ch);
}
/// @brief Dynamic wrapper for `PathGetDriveNumberA` (ord=684 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathGetDriveNumberA = std::int32_t(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathGetDriveNumberA, LoadError> ResolvePathGetDriveNumberA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathGetDriveNumberA>(s_cache, ModuleName, "PathGetDriveNumberA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathGetDriveNumberA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathGetDriveNumberA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathGetDriveNumberW` (ord=685 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathGetDriveNumberW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathGetDriveNumberW, LoadError> ResolvePathGetDriveNumberW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathGetDriveNumberW>(s_cache, ModuleName, "PathGetDriveNumberW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathGetDriveNumberW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathGetDriveNumberW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsContentTypeA` (ord=686 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathIsContentTypeA = std::int32_t(CBNT_WINAPI*)(const char* pszPath, const char* pszContentType);
[[nodiscard]] inline std::expected<TFnPathIsContentTypeA, LoadError> ResolvePathIsContentTypeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsContentTypeA>(s_cache, ModuleName, "PathIsContentTypeA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsContentTypeA(const char* pszPath, const char* pszContentType) noexcept
{
    const auto fn = ResolvePathIsContentTypeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszContentType);
}
/// @brief Dynamic wrapper for `PathIsContentTypeW` (ord=687 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathIsContentTypeW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath, const wchar_t* pszContentType);
[[nodiscard]] inline std::expected<TFnPathIsContentTypeW, LoadError> ResolvePathIsContentTypeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsContentTypeW>(s_cache, ModuleName, "PathIsContentTypeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsContentTypeW(const wchar_t* pszPath, const wchar_t* pszContentType) noexcept
{
    const auto fn = ResolvePathIsContentTypeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszContentType);
}
/// @brief Dynamic wrapper for `PathIsDirectoryA` (ord=688 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsDirectoryA = std::int32_t(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsDirectoryA, LoadError> ResolvePathIsDirectoryA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsDirectoryA>(s_cache, ModuleName, "PathIsDirectoryA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsDirectoryA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathIsDirectoryA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsDirectoryEmptyA` (ord=689 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsDirectoryEmptyA = std::int32_t(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsDirectoryEmptyA, LoadError> ResolvePathIsDirectoryEmptyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsDirectoryEmptyA>(s_cache, ModuleName, "PathIsDirectoryEmptyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsDirectoryEmptyA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathIsDirectoryEmptyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsDirectoryEmptyW` (ord=690 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsDirectoryEmptyW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsDirectoryEmptyW, LoadError> ResolvePathIsDirectoryEmptyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsDirectoryEmptyW>(s_cache, ModuleName, "PathIsDirectoryEmptyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsDirectoryEmptyW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathIsDirectoryEmptyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsDirectoryW` (ord=691 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsDirectoryW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsDirectoryW, LoadError> ResolvePathIsDirectoryW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsDirectoryW>(s_cache, ModuleName, "PathIsDirectoryW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsDirectoryW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathIsDirectoryW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsFileSpecA` (ord=692 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsFileSpecA = std::int32_t(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsFileSpecA, LoadError> ResolvePathIsFileSpecA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsFileSpecA>(s_cache, ModuleName, "PathIsFileSpecA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsFileSpecA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathIsFileSpecA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsFileSpecW` (ord=693 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsFileSpecW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsFileSpecW, LoadError> ResolvePathIsFileSpecW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsFileSpecW>(s_cache, ModuleName, "PathIsFileSpecW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsFileSpecW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathIsFileSpecW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsLFNFileSpecA` (ord=694 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsLFNFileSpecA = std::int32_t(CBNT_WINAPI*)(const char* pszName);
[[nodiscard]] inline std::expected<TFnPathIsLFNFileSpecA, LoadError> ResolvePathIsLFNFileSpecA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsLFNFileSpecA>(s_cache, ModuleName, "PathIsLFNFileSpecA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsLFNFileSpecA(const char* pszName) noexcept
{
    const auto fn = ResolvePathIsLFNFileSpecA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszName);
}
/// @brief Dynamic wrapper for `PathIsLFNFileSpecW` (ord=695 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsLFNFileSpecW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszName);
[[nodiscard]] inline std::expected<TFnPathIsLFNFileSpecW, LoadError> ResolvePathIsLFNFileSpecW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsLFNFileSpecW>(s_cache, ModuleName, "PathIsLFNFileSpecW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsLFNFileSpecW(const wchar_t* pszName) noexcept
{
    const auto fn = ResolvePathIsLFNFileSpecW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszName);
}
/// @brief Dynamic wrapper for `PathIsNetworkPathA` (ord=696 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsNetworkPathA = std::int32_t(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsNetworkPathA, LoadError> ResolvePathIsNetworkPathA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsNetworkPathA>(s_cache, ModuleName, "PathIsNetworkPathA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsNetworkPathA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathIsNetworkPathA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsNetworkPathW` (ord=697 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsNetworkPathW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsNetworkPathW, LoadError> ResolvePathIsNetworkPathW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsNetworkPathW>(s_cache, ModuleName, "PathIsNetworkPathW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsNetworkPathW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathIsNetworkPathW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsPrefixA` (ord=698 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathIsPrefixA = std::int32_t(CBNT_WINAPI*)(const char* pszPrefix, const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsPrefixA, LoadError> ResolvePathIsPrefixA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsPrefixA>(s_cache, ModuleName, "PathIsPrefixA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsPrefixA(const char* pszPrefix, const char* pszPath) noexcept
{
    const auto fn = ResolvePathIsPrefixA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPrefix, pszPath);
}
/// @brief Dynamic wrapper for `PathIsPrefixW` (ord=699 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathIsPrefixW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPrefix, const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsPrefixW, LoadError> ResolvePathIsPrefixW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsPrefixW>(s_cache, ModuleName, "PathIsPrefixW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsPrefixW(const wchar_t* pszPrefix, const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathIsPrefixW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPrefix, pszPath);
}
/// @brief Dynamic wrapper for `PathIsRelativeA` (ord=700 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsRelativeA = std::int32_t(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsRelativeA, LoadError> ResolvePathIsRelativeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsRelativeA>(s_cache, ModuleName, "PathIsRelativeA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsRelativeA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathIsRelativeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsRelativeW` (ord=701 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsRelativeW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsRelativeW, LoadError> ResolvePathIsRelativeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsRelativeW>(s_cache, ModuleName, "PathIsRelativeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsRelativeW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathIsRelativeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsRootA` (ord=702 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsRootA = std::int32_t(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsRootA, LoadError> ResolvePathIsRootA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsRootA>(s_cache, ModuleName, "PathIsRootA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsRootA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathIsRootA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsRootW` (ord=703 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsRootW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsRootW, LoadError> ResolvePathIsRootW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsRootW>(s_cache, ModuleName, "PathIsRootW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsRootW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathIsRootW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsSameRootA` (ord=704 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathIsSameRootA = std::int32_t(CBNT_WINAPI*)(const char* pszPath1, const char* pszPath2);
[[nodiscard]] inline std::expected<TFnPathIsSameRootA, LoadError> ResolvePathIsSameRootA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsSameRootA>(s_cache, ModuleName, "PathIsSameRootA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsSameRootA(const char* pszPath1, const char* pszPath2) noexcept
{
    const auto fn = ResolvePathIsSameRootA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath1, pszPath2);
}
/// @brief Dynamic wrapper for `PathIsSameRootW` (ord=705 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathIsSameRootW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath1, const wchar_t* pszPath2);
[[nodiscard]] inline std::expected<TFnPathIsSameRootW, LoadError> ResolvePathIsSameRootW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsSameRootW>(s_cache, ModuleName, "PathIsSameRootW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsSameRootW(const wchar_t* pszPath1, const wchar_t* pszPath2) noexcept
{
    const auto fn = ResolvePathIsSameRootW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath1, pszPath2);
}
/// @brief Dynamic wrapper for `PathIsSystemFolderA` (ord=706 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathIsSystemFolderA = std::int32_t(CBNT_WINAPI*)(const char* pszPath, std::uint32_t dwAttrb);
[[nodiscard]] inline std::expected<TFnPathIsSystemFolderA, LoadError> ResolvePathIsSystemFolderA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsSystemFolderA>(s_cache, ModuleName, "PathIsSystemFolderA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsSystemFolderA(const char* pszPath, std::uint32_t dwAttrb) noexcept
{
    const auto fn = ResolvePathIsSystemFolderA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, dwAttrb);
}
/// @brief Dynamic wrapper for `PathIsSystemFolderW` (ord=707 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathIsSystemFolderW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath, std::uint32_t dwAttrb);
[[nodiscard]] inline std::expected<TFnPathIsSystemFolderW, LoadError> ResolvePathIsSystemFolderW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsSystemFolderW>(s_cache, ModuleName, "PathIsSystemFolderW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsSystemFolderW(const wchar_t* pszPath, std::uint32_t dwAttrb) noexcept
{
    const auto fn = ResolvePathIsSystemFolderW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, dwAttrb);
}
/// @brief Dynamic wrapper for `PathIsUNCA` (ord=708 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsUNCA = std::int32_t(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsUNCA, LoadError> ResolvePathIsUNCA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsUNCA>(s_cache, ModuleName, "PathIsUNCA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsUNCA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathIsUNCA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsUNCServerA` (ord=709 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsUNCServerA = std::int32_t(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsUNCServerA, LoadError> ResolvePathIsUNCServerA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsUNCServerA>(s_cache, ModuleName, "PathIsUNCServerA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsUNCServerA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathIsUNCServerA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsUNCServerShareA` (ord=710 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsUNCServerShareA = std::int32_t(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsUNCServerShareA, LoadError> ResolvePathIsUNCServerShareA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsUNCServerShareA>(s_cache, ModuleName, "PathIsUNCServerShareA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsUNCServerShareA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathIsUNCServerShareA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsUNCServerShareW` (ord=711 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsUNCServerShareW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsUNCServerShareW, LoadError> ResolvePathIsUNCServerShareW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsUNCServerShareW>(s_cache, ModuleName, "PathIsUNCServerShareW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsUNCServerShareW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathIsUNCServerShareW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsUNCServerW` (ord=712 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsUNCServerW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsUNCServerW, LoadError> ResolvePathIsUNCServerW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsUNCServerW>(s_cache, ModuleName, "PathIsUNCServerW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsUNCServerW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathIsUNCServerW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsUNCW` (ord=713 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsUNCW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsUNCW, LoadError> ResolvePathIsUNCW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsUNCW>(s_cache, ModuleName, "PathIsUNCW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsUNCW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathIsUNCW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsURLA` (ord=714 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsURLA = std::int32_t(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsURLA, LoadError> ResolvePathIsURLA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsURLA>(s_cache, ModuleName, "PathIsURLA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsURLA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathIsURLA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathIsURLW` (ord=715 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathIsURLW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathIsURLW, LoadError> ResolvePathIsURLW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathIsURLW>(s_cache, ModuleName, "PathIsURLW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathIsURLW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathIsURLW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathMakePrettyA` (ord=716 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathMakePrettyA = std::int32_t(CBNT_WINAPI*)(char* pszPath);
[[nodiscard]] inline std::expected<TFnPathMakePrettyA, LoadError> ResolvePathMakePrettyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathMakePrettyA>(s_cache, ModuleName, "PathMakePrettyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathMakePrettyA(char* pszPath) noexcept
{
    const auto fn = ResolvePathMakePrettyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathMakePrettyW` (ord=717 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathMakePrettyW = std::int32_t(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathMakePrettyW, LoadError> ResolvePathMakePrettyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathMakePrettyW>(s_cache, ModuleName, "PathMakePrettyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathMakePrettyW(wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathMakePrettyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathMakeSystemFolderA` (ord=718 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathMakeSystemFolderA = std::int32_t(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathMakeSystemFolderA, LoadError> ResolvePathMakeSystemFolderA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathMakeSystemFolderA>(s_cache, ModuleName, "PathMakeSystemFolderA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathMakeSystemFolderA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathMakeSystemFolderA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathMakeSystemFolderW` (ord=719 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathMakeSystemFolderW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathMakeSystemFolderW, LoadError> ResolvePathMakeSystemFolderW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathMakeSystemFolderW>(s_cache, ModuleName, "PathMakeSystemFolderW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathMakeSystemFolderW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathMakeSystemFolderW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathMatchSpecA` (ord=720 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathMatchSpecA = std::int32_t(CBNT_WINAPI*)(const char* pszFile, const char* pszSpec);
[[nodiscard]] inline std::expected<TFnPathMatchSpecA, LoadError> ResolvePathMatchSpecA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathMatchSpecA>(s_cache, ModuleName, "PathMatchSpecA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathMatchSpecA(const char* pszFile, const char* pszSpec) noexcept
{
    const auto fn = ResolvePathMatchSpecA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFile, pszSpec);
}
/// @brief Dynamic wrapper for `PathMatchSpecExA` (ord=721 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathMatchSpecExA = std::int32_t(CBNT_WINAPI*)(const char* pszFile, const char* pszSpec, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnPathMatchSpecExA, LoadError> ResolvePathMatchSpecExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathMatchSpecExA>(s_cache, ModuleName, "PathMatchSpecExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathMatchSpecExA(const char* pszFile, const char* pszSpec, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolvePathMatchSpecExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFile, pszSpec, dwFlags);
}
/// @brief Dynamic wrapper for `PathMatchSpecExW` (ord=722 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathMatchSpecExW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszFile, const wchar_t* pszSpec, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnPathMatchSpecExW, LoadError> ResolvePathMatchSpecExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathMatchSpecExW>(s_cache, ModuleName, "PathMatchSpecExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathMatchSpecExW(const wchar_t* pszFile, const wchar_t* pszSpec, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolvePathMatchSpecExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFile, pszSpec, dwFlags);
}
/// @brief Dynamic wrapper for `PathMatchSpecW` (ord=723 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathMatchSpecW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszFile, const wchar_t* pszSpec);
[[nodiscard]] inline std::expected<TFnPathMatchSpecW, LoadError> ResolvePathMatchSpecW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathMatchSpecW>(s_cache, ModuleName, "PathMatchSpecW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathMatchSpecW(const wchar_t* pszFile, const wchar_t* pszSpec) noexcept
{
    const auto fn = ResolvePathMatchSpecW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFile, pszSpec);
}
/// @brief Dynamic wrapper for `PathParseIconLocationA` (ord=724 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathParseIconLocationA = std::int32_t(CBNT_WINAPI*)(char* pszIconFile);
[[nodiscard]] inline std::expected<TFnPathParseIconLocationA, LoadError> ResolvePathParseIconLocationA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathParseIconLocationA>(s_cache, ModuleName, "PathParseIconLocationA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathParseIconLocationA(char* pszIconFile) noexcept
{
    const auto fn = ResolvePathParseIconLocationA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIconFile);
}
/// @brief Dynamic wrapper for `PathParseIconLocationW` (ord=725 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathParseIconLocationW = std::int32_t(CBNT_WINAPI*)(wchar_t* pszIconFile);
[[nodiscard]] inline std::expected<TFnPathParseIconLocationW, LoadError> ResolvePathParseIconLocationW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathParseIconLocationW>(s_cache, ModuleName, "PathParseIconLocationW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathParseIconLocationW(wchar_t* pszIconFile) noexcept
{
    const auto fn = ResolvePathParseIconLocationW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIconFile);
}
/// @brief Dynamic wrapper for `PathQuoteSpacesA` (ord=726 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathQuoteSpacesA = std::int32_t(CBNT_WINAPI*)(char* str);
[[nodiscard]] inline std::expected<TFnPathQuoteSpacesA, LoadError> ResolvePathQuoteSpacesA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathQuoteSpacesA>(s_cache, ModuleName, "PathQuoteSpacesA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathQuoteSpacesA(char* str) noexcept
{
    const auto fn = ResolvePathQuoteSpacesA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str);
}
/// @brief Dynamic wrapper for `PathQuoteSpacesW` (ord=727 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathQuoteSpacesW = std::int32_t(CBNT_WINAPI*)(wchar_t* str);
[[nodiscard]] inline std::expected<TFnPathQuoteSpacesW, LoadError> ResolvePathQuoteSpacesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathQuoteSpacesW>(s_cache, ModuleName, "PathQuoteSpacesW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathQuoteSpacesW(wchar_t* str) noexcept
{
    const auto fn = ResolvePathQuoteSpacesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str);
}
/// @brief Dynamic wrapper for `PathRelativePathToA` (ord=728 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnPathRelativePathToA = std::int32_t(CBNT_WINAPI*)(char* pszPath, const char* pszFrom, std::uint32_t dwAttrFrom, const char* pszTo, std::uint32_t dwAttrTo);
[[nodiscard]] inline std::expected<TFnPathRelativePathToA, LoadError> ResolvePathRelativePathToA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathRelativePathToA>(s_cache, ModuleName, "PathRelativePathToA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathRelativePathToA(char* pszPath, const char* pszFrom, std::uint32_t dwAttrFrom, const char* pszTo, std::uint32_t dwAttrTo) noexcept
{
    const auto fn = ResolvePathRelativePathToA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszFrom, dwAttrFrom, pszTo, dwAttrTo);
}
/// @brief Dynamic wrapper for `PathRelativePathToW` (ord=729 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnPathRelativePathToW = std::int32_t(CBNT_WINAPI*)(wchar_t* pszPath, const wchar_t* pszFrom, std::uint32_t dwAttrFrom, const wchar_t* pszTo, std::uint32_t dwAttrTo);
[[nodiscard]] inline std::expected<TFnPathRelativePathToW, LoadError> ResolvePathRelativePathToW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathRelativePathToW>(s_cache, ModuleName, "PathRelativePathToW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathRelativePathToW(wchar_t* pszPath, const wchar_t* pszFrom, std::uint32_t dwAttrFrom, const wchar_t* pszTo, std::uint32_t dwAttrTo) noexcept
{
    const auto fn = ResolvePathRelativePathToW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszFrom, dwAttrFrom, pszTo, dwAttrTo);
}
/// @brief Dynamic wrapper for `PathRemoveArgsA` (ord=730 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathRemoveArgsA = void(CBNT_WINAPI*)(char* pszPath);
[[nodiscard]] inline std::expected<TFnPathRemoveArgsA, LoadError> ResolvePathRemoveArgsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathRemoveArgsA>(s_cache, ModuleName, "PathRemoveArgsA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePathRemoveArgsA(char* pszPath) noexcept
{
    const auto fn = ResolvePathRemoveArgsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszPath);
    return {};
}
/// @brief Dynamic wrapper for `PathRemoveArgsW` (ord=731 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathRemoveArgsW = void(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathRemoveArgsW, LoadError> ResolvePathRemoveArgsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathRemoveArgsW>(s_cache, ModuleName, "PathRemoveArgsW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePathRemoveArgsW(wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathRemoveArgsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszPath);
    return {};
}
/// @brief Dynamic wrapper for `PathRemoveBackslashA` (ord=732 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathRemoveBackslashA = char*(CBNT_WINAPI*)(char* pszPath);
[[nodiscard]] inline std::expected<TFnPathRemoveBackslashA, LoadError> ResolvePathRemoveBackslashA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathRemoveBackslashA>(s_cache, ModuleName, "PathRemoveBackslashA");
}
[[nodiscard]] inline std::expected<char*, LoadError> InvokePathRemoveBackslashA(char* pszPath) noexcept
{
    const auto fn = ResolvePathRemoveBackslashA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathRemoveBackslashW` (ord=733 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathRemoveBackslashW = wchar_t*(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathRemoveBackslashW, LoadError> ResolvePathRemoveBackslashW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathRemoveBackslashW>(s_cache, ModuleName, "PathRemoveBackslashW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokePathRemoveBackslashW(wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathRemoveBackslashW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathRemoveBlanksA` (ord=734 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathRemoveBlanksA = void(CBNT_WINAPI*)(char* pszPath);
[[nodiscard]] inline std::expected<TFnPathRemoveBlanksA, LoadError> ResolvePathRemoveBlanksA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathRemoveBlanksA>(s_cache, ModuleName, "PathRemoveBlanksA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePathRemoveBlanksA(char* pszPath) noexcept
{
    const auto fn = ResolvePathRemoveBlanksA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszPath);
    return {};
}
/// @brief Dynamic wrapper for `PathRemoveBlanksW` (ord=735 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathRemoveBlanksW = void(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathRemoveBlanksW, LoadError> ResolvePathRemoveBlanksW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathRemoveBlanksW>(s_cache, ModuleName, "PathRemoveBlanksW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePathRemoveBlanksW(wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathRemoveBlanksW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszPath);
    return {};
}
/// @brief Dynamic wrapper for `PathRemoveExtensionA` (ord=736 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathRemoveExtensionA = void(CBNT_WINAPI*)(char* pszPath);
[[nodiscard]] inline std::expected<TFnPathRemoveExtensionA, LoadError> ResolvePathRemoveExtensionA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathRemoveExtensionA>(s_cache, ModuleName, "PathRemoveExtensionA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePathRemoveExtensionA(char* pszPath) noexcept
{
    const auto fn = ResolvePathRemoveExtensionA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszPath);
    return {};
}
/// @brief Dynamic wrapper for `PathRemoveExtensionW` (ord=737 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathRemoveExtensionW = void(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathRemoveExtensionW, LoadError> ResolvePathRemoveExtensionW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathRemoveExtensionW>(s_cache, ModuleName, "PathRemoveExtensionW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePathRemoveExtensionW(wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathRemoveExtensionW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszPath);
    return {};
}
/// @brief Dynamic wrapper for `PathRemoveFileSpecA` (ord=738 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathRemoveFileSpecA = std::int32_t(CBNT_WINAPI*)(char* pszPath);
[[nodiscard]] inline std::expected<TFnPathRemoveFileSpecA, LoadError> ResolvePathRemoveFileSpecA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathRemoveFileSpecA>(s_cache, ModuleName, "PathRemoveFileSpecA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathRemoveFileSpecA(char* pszPath) noexcept
{
    const auto fn = ResolvePathRemoveFileSpecA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathRemoveFileSpecW` (ord=739 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathRemoveFileSpecW = std::int32_t(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathRemoveFileSpecW, LoadError> ResolvePathRemoveFileSpecW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathRemoveFileSpecW>(s_cache, ModuleName, "PathRemoveFileSpecW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathRemoveFileSpecW(wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathRemoveFileSpecW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathRenameExtensionA` (ord=740 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathRenameExtensionA = std::int32_t(CBNT_WINAPI*)(char* pszPath, const char* pszExt);
[[nodiscard]] inline std::expected<TFnPathRenameExtensionA, LoadError> ResolvePathRenameExtensionA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathRenameExtensionA>(s_cache, ModuleName, "PathRenameExtensionA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathRenameExtensionA(char* pszPath, const char* pszExt) noexcept
{
    const auto fn = ResolvePathRenameExtensionA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszExt);
}
/// @brief Dynamic wrapper for `PathRenameExtensionW` (ord=741 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnPathRenameExtensionW = std::int32_t(CBNT_WINAPI*)(wchar_t* pszPath, const wchar_t* pszExt);
[[nodiscard]] inline std::expected<TFnPathRenameExtensionW, LoadError> ResolvePathRenameExtensionW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathRenameExtensionW>(s_cache, ModuleName, "PathRenameExtensionW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathRenameExtensionW(wchar_t* pszPath, const wchar_t* pszExt) noexcept
{
    const auto fn = ResolvePathRenameExtensionW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszExt);
}
/// @brief Dynamic wrapper for `PathSearchAndQualifyA` (ord=742 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathSearchAndQualifyA = std::int32_t(CBNT_WINAPI*)(const char* pszPath, char* pszBuf, std::uint32_t cchBuf);
[[nodiscard]] inline std::expected<TFnPathSearchAndQualifyA, LoadError> ResolvePathSearchAndQualifyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathSearchAndQualifyA>(s_cache, ModuleName, "PathSearchAndQualifyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathSearchAndQualifyA(const char* pszPath, char* pszBuf, std::uint32_t cchBuf) noexcept
{
    const auto fn = ResolvePathSearchAndQualifyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszBuf, cchBuf);
}
/// @brief Dynamic wrapper for `PathSearchAndQualifyW` (ord=743 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathSearchAndQualifyW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath, wchar_t* pszBuf, std::uint32_t cchBuf);
[[nodiscard]] inline std::expected<TFnPathSearchAndQualifyW, LoadError> ResolvePathSearchAndQualifyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathSearchAndQualifyW>(s_cache, ModuleName, "PathSearchAndQualifyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathSearchAndQualifyW(const wchar_t* pszPath, wchar_t* pszBuf, std::uint32_t cchBuf) noexcept
{
    const auto fn = ResolvePathSearchAndQualifyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszBuf, cchBuf);
}
/// @brief Dynamic wrapper for `PathSetDlgItemPathA` (ord=744 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathSetDlgItemPathA = void(CBNT_WINAPI*)(HWND hDlg, std::int32_t id, const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathSetDlgItemPathA, LoadError> ResolvePathSetDlgItemPathA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathSetDlgItemPathA>(s_cache, ModuleName, "PathSetDlgItemPathA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePathSetDlgItemPathA(HWND hDlg, std::int32_t id, const char* pszPath) noexcept
{
    const auto fn = ResolvePathSetDlgItemPathA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hDlg, id, pszPath);
    return {};
}
/// @brief Dynamic wrapper for `PathSetDlgItemPathW` (ord=745 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathSetDlgItemPathW = void(CBNT_WINAPI*)(HWND hDlg, std::int32_t id, const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathSetDlgItemPathW, LoadError> ResolvePathSetDlgItemPathW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathSetDlgItemPathW>(s_cache, ModuleName, "PathSetDlgItemPathW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePathSetDlgItemPathW(HWND hDlg, std::int32_t id, const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathSetDlgItemPathW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hDlg, id, pszPath);
    return {};
}
/// @brief Dynamic wrapper for `PathSkipRootA` (ord=746 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathSkipRootA = const char*(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathSkipRootA, LoadError> ResolvePathSkipRootA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathSkipRootA>(s_cache, ModuleName, "PathSkipRootA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokePathSkipRootA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathSkipRootA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathSkipRootW` (ord=747 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathSkipRootW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathSkipRootW, LoadError> ResolvePathSkipRootW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathSkipRootW>(s_cache, ModuleName, "PathSkipRootW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokePathSkipRootW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathSkipRootW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathStripPathA` (ord=748 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathStripPathA = void(CBNT_WINAPI*)(char* pszPath);
[[nodiscard]] inline std::expected<TFnPathStripPathA, LoadError> ResolvePathStripPathA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathStripPathA>(s_cache, ModuleName, "PathStripPathA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePathStripPathA(char* pszPath) noexcept
{
    const auto fn = ResolvePathStripPathA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszPath);
    return {};
}
/// @brief Dynamic wrapper for `PathStripPathW` (ord=749 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathStripPathW = void(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathStripPathW, LoadError> ResolvePathStripPathW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathStripPathW>(s_cache, ModuleName, "PathStripPathW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePathStripPathW(wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathStripPathW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszPath);
    return {};
}
/// @brief Dynamic wrapper for `PathStripToRootA` (ord=750 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathStripToRootA = std::int32_t(CBNT_WINAPI*)(char* pszPath);
[[nodiscard]] inline std::expected<TFnPathStripToRootA, LoadError> ResolvePathStripToRootA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathStripToRootA>(s_cache, ModuleName, "PathStripToRootA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathStripToRootA(char* pszPath) noexcept
{
    const auto fn = ResolvePathStripToRootA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathStripToRootW` (ord=751 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathStripToRootW = std::int32_t(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathStripToRootW, LoadError> ResolvePathStripToRootW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathStripToRootW>(s_cache, ModuleName, "PathStripToRootW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathStripToRootW(wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathStripToRootW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathUnExpandEnvStringsA` (ord=752 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathUnExpandEnvStringsA = std::int32_t(CBNT_WINAPI*)(const char* pszPath, char* pszBuf, std::uint32_t cchBuf);
[[nodiscard]] inline std::expected<TFnPathUnExpandEnvStringsA, LoadError> ResolvePathUnExpandEnvStringsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathUnExpandEnvStringsA>(s_cache, ModuleName, "PathUnExpandEnvStringsA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathUnExpandEnvStringsA(const char* pszPath, char* pszBuf, std::uint32_t cchBuf) noexcept
{
    const auto fn = ResolvePathUnExpandEnvStringsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszBuf, cchBuf);
}
/// @brief Dynamic wrapper for `PathUnExpandEnvStringsW` (ord=753 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnPathUnExpandEnvStringsW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath, wchar_t* pszBuf, std::uint32_t cchBuf);
[[nodiscard]] inline std::expected<TFnPathUnExpandEnvStringsW, LoadError> ResolvePathUnExpandEnvStringsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathUnExpandEnvStringsW>(s_cache, ModuleName, "PathUnExpandEnvStringsW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathUnExpandEnvStringsW(const wchar_t* pszPath, wchar_t* pszBuf, std::uint32_t cchBuf) noexcept
{
    const auto fn = ResolvePathUnExpandEnvStringsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszBuf, cchBuf);
}
/// @brief Dynamic wrapper for `PathUndecorateA` (ord=754 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathUndecorateA = void(CBNT_WINAPI*)(char* pszPath);
[[nodiscard]] inline std::expected<TFnPathUndecorateA, LoadError> ResolvePathUndecorateA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathUndecorateA>(s_cache, ModuleName, "PathUndecorateA");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePathUndecorateA(char* pszPath) noexcept
{
    const auto fn = ResolvePathUndecorateA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszPath);
    return {};
}
/// @brief Dynamic wrapper for `PathUndecorateW` (ord=755 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathUndecorateW = void(CBNT_WINAPI*)(wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathUndecorateW, LoadError> ResolvePathUndecorateW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathUndecorateW>(s_cache, ModuleName, "PathUndecorateW");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokePathUndecorateW(wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathUndecorateW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pszPath);
    return {};
}
/// @brief Dynamic wrapper for `PathUnmakeSystemFolderA` (ord=756 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathUnmakeSystemFolderA = std::int32_t(CBNT_WINAPI*)(const char* pszPath);
[[nodiscard]] inline std::expected<TFnPathUnmakeSystemFolderA, LoadError> ResolvePathUnmakeSystemFolderA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathUnmakeSystemFolderA>(s_cache, ModuleName, "PathUnmakeSystemFolderA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathUnmakeSystemFolderA(const char* pszPath) noexcept
{
    const auto fn = ResolvePathUnmakeSystemFolderA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathUnmakeSystemFolderW` (ord=757 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathUnmakeSystemFolderW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath);
[[nodiscard]] inline std::expected<TFnPathUnmakeSystemFolderW, LoadError> ResolvePathUnmakeSystemFolderW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathUnmakeSystemFolderW>(s_cache, ModuleName, "PathUnmakeSystemFolderW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathUnmakeSystemFolderW(const wchar_t* pszPath) noexcept
{
    const auto fn = ResolvePathUnmakeSystemFolderW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath);
}
/// @brief Dynamic wrapper for `PathUnquoteSpacesA` (ord=758 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathUnquoteSpacesA = std::int32_t(CBNT_WINAPI*)(char* str);
[[nodiscard]] inline std::expected<TFnPathUnquoteSpacesA, LoadError> ResolvePathUnquoteSpacesA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathUnquoteSpacesA>(s_cache, ModuleName, "PathUnquoteSpacesA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathUnquoteSpacesA(char* str) noexcept
{
    const auto fn = ResolvePathUnquoteSpacesA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str);
}
/// @brief Dynamic wrapper for `PathUnquoteSpacesW` (ord=759 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnPathUnquoteSpacesW = std::int32_t(CBNT_WINAPI*)(wchar_t* str);
[[nodiscard]] inline std::expected<TFnPathUnquoteSpacesW, LoadError> ResolvePathUnquoteSpacesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnPathUnquoteSpacesW>(s_cache, ModuleName, "PathUnquoteSpacesW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokePathUnquoteSpacesW(wchar_t* str) noexcept
{
    const auto fn = ResolvePathUnquoteSpacesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str);
}
/// @brief Dynamic wrapper for `QISearch` (ord=219 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnQISearch = std::int32_t(CBNT_WINAPI*)(void* that, const void* pqit, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnQISearch, LoadError> ResolveQISearch() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQISearch>(s_cache, ModuleName, "QISearch");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeQISearch(void* that, const void* pqit, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveQISearch();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(that, pqit, riid, ppv);
}
/// @brief Dynamic wrapper for `SHAllocShared` (ord=7 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHAllocShared = HANDLE(CBNT_WINAPI*)(const void* pvData, std::uint32_t dwSize, std::uint32_t dwProcessId);
[[nodiscard]] inline std::expected<TFnSHAllocShared, LoadError> ResolveSHAllocShared() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHAllocShared>(s_cache, ModuleName, "SHAllocShared");
}
[[nodiscard]] inline std::expected<HANDLE, LoadError> InvokeSHAllocShared(const void* pvData, std::uint32_t dwSize, std::uint32_t dwProcessId) noexcept
{
    const auto fn = ResolveSHAllocShared();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvData, dwSize, dwProcessId);
}
/// @brief Dynamic wrapper for `SHAnsiToAnsi` (ord=345 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHAnsiToAnsi = std::int32_t(CBNT_WINAPI*)(const char* pszSrc, char* pszDst, std::int32_t cchBuf);
[[nodiscard]] inline std::expected<TFnSHAnsiToAnsi, LoadError> ResolveSHAnsiToAnsi() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHAnsiToAnsi>(s_cache, ModuleName, "SHAnsiToAnsi");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHAnsiToAnsi(const char* pszSrc, char* pszDst, std::int32_t cchBuf) noexcept
{
    const auto fn = ResolveSHAnsiToAnsi();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSrc, pszDst, cchBuf);
}
/// @brief Dynamic wrapper for `SHAnsiToUnicode` (ord=215 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHAnsiToUnicode = std::int32_t(CBNT_WINAPI*)(const char* pszSrc, wchar_t* pwszDst, std::int32_t cwchBuf);
[[nodiscard]] inline std::expected<TFnSHAnsiToUnicode, LoadError> ResolveSHAnsiToUnicode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHAnsiToUnicode>(s_cache, ModuleName, "SHAnsiToUnicode");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHAnsiToUnicode(const char* pszSrc, wchar_t* pwszDst, std::int32_t cwchBuf) noexcept
{
    const auto fn = ResolveSHAnsiToUnicode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSrc, pwszDst, cwchBuf);
}
/// @brief Dynamic wrapper for `SHAutoComplete` (ord=760 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHAutoComplete = std::int32_t(CBNT_WINAPI*)(HWND hwndEdit, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHAutoComplete, LoadError> ResolveSHAutoComplete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHAutoComplete>(s_cache, ModuleName, "SHAutoComplete");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHAutoComplete(HWND hwndEdit, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHAutoComplete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwndEdit, dwFlags);
}
/// @brief Dynamic wrapper for `SHCopyKeyA` (ord=761 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHCopyKeyA = std::int32_t(CBNT_WINAPI*)(HKEY hkeySrc, const char* pszSrcSubKey, HKEY hkeyDest, std::uint32_t fReserved);
[[nodiscard]] inline std::expected<TFnSHCopyKeyA, LoadError> ResolveSHCopyKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCopyKeyA>(s_cache, ModuleName, "SHCopyKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCopyKeyA(HKEY hkeySrc, const char* pszSrcSubKey, HKEY hkeyDest, std::uint32_t fReserved) noexcept
{
    const auto fn = ResolveSHCopyKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkeySrc, pszSrcSubKey, hkeyDest, fReserved);
}
/// @brief Dynamic wrapper for `SHCopyKeyW` (ord=762 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHCopyKeyW = std::int32_t(CBNT_WINAPI*)(HKEY hkeySrc, const wchar_t* pszSrcSubKey, HKEY hkeyDest, std::uint32_t fReserved);
[[nodiscard]] inline std::expected<TFnSHCopyKeyW, LoadError> ResolveSHCopyKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCopyKeyW>(s_cache, ModuleName, "SHCopyKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCopyKeyW(HKEY hkeySrc, const wchar_t* pszSrcSubKey, HKEY hkeyDest, std::uint32_t fReserved) noexcept
{
    const auto fn = ResolveSHCopyKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkeySrc, pszSrcSubKey, hkeyDest, fReserved);
}
/// @brief Dynamic wrapper for `SHCreateMemStream` (ord=12 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHCreateMemStream = void*(CBNT_WINAPI*)(const std::uint8_t* pInit, std::uint32_t cbInit);
[[nodiscard]] inline std::expected<TFnSHCreateMemStream, LoadError> ResolveSHCreateMemStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateMemStream>(s_cache, ModuleName, "SHCreateMemStream");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHCreateMemStream(const std::uint8_t* pInit, std::uint32_t cbInit) noexcept
{
    const auto fn = ResolveSHCreateMemStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pInit, cbInit);
}
/// @brief Dynamic wrapper for `SHCreateShellPalette` (ord=763 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHCreateShellPalette = HPALETTE(CBNT_WINAPI*)(HDC hdc);
[[nodiscard]] inline std::expected<TFnSHCreateShellPalette, LoadError> ResolveSHCreateShellPalette() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateShellPalette>(s_cache, ModuleName, "SHCreateShellPalette");
}
[[nodiscard]] inline std::expected<HPALETTE, LoadError> InvokeSHCreateShellPalette(HDC hdc) noexcept
{
    const auto fn = ResolveSHCreateShellPalette();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}
/// @brief Dynamic wrapper for `SHCreateStreamOnFileA` (ord=764 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHCreateStreamOnFileA = std::int32_t(CBNT_WINAPI*)(const char* pszFile, std::uint32_t grfMode, void** ppstm);
[[nodiscard]] inline std::expected<TFnSHCreateStreamOnFileA, LoadError> ResolveSHCreateStreamOnFileA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateStreamOnFileA>(s_cache, ModuleName, "SHCreateStreamOnFileA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateStreamOnFileA(const char* pszFile, std::uint32_t grfMode, void** ppstm) noexcept
{
    const auto fn = ResolveSHCreateStreamOnFileA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFile, grfMode, ppstm);
}
/// @brief Dynamic wrapper for `SHCreateStreamOnFileEx` (ord=765 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHCreateStreamOnFileEx = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszFile, std::uint32_t grfMode, std::uint32_t dwAttributes, std::int32_t fCreate, void* pstmTemplate, void** ppstm);
[[nodiscard]] inline std::expected<TFnSHCreateStreamOnFileEx, LoadError> ResolveSHCreateStreamOnFileEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateStreamOnFileEx>(s_cache, ModuleName, "SHCreateStreamOnFileEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateStreamOnFileEx(const wchar_t* pszFile, std::uint32_t grfMode, std::uint32_t dwAttributes, std::int32_t fCreate, void* pstmTemplate, void** ppstm) noexcept
{
    const auto fn = ResolveSHCreateStreamOnFileEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFile, grfMode, dwAttributes, fCreate, pstmTemplate, ppstm);
}
/// @brief Dynamic wrapper for `SHCreateStreamOnFileW` (ord=766 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHCreateStreamOnFileW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszFile, std::uint32_t grfMode, void** ppstm);
[[nodiscard]] inline std::expected<TFnSHCreateStreamOnFileW, LoadError> ResolveSHCreateStreamOnFileW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateStreamOnFileW>(s_cache, ModuleName, "SHCreateStreamOnFileW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateStreamOnFileW(const wchar_t* pszFile, std::uint32_t grfMode, void** ppstm) noexcept
{
    const auto fn = ResolveSHCreateStreamOnFileW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFile, grfMode, ppstm);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#471); intentionally absent from live runtime. (ord=767 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#471)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveSHCreateStreamWrapperAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<void*>(s_cache, ModuleName, "SHCreateStreamWrapper");
}
/// @brief Dynamic wrapper for `SHCreateThread` (ord=16 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHCreateThread = std::int32_t(CBNT_WINAPI*)(LPTHREAD_START_ROUTINE pfnThreadProc, void* pData, std::uint32_t flags, LPTHREAD_START_ROUTINE pfnCallback);
[[nodiscard]] inline std::expected<TFnSHCreateThread, LoadError> ResolveSHCreateThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateThread>(s_cache, ModuleName, "SHCreateThread");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateThread(LPTHREAD_START_ROUTINE pfnThreadProc, void* pData, std::uint32_t flags, LPTHREAD_START_ROUTINE pfnCallback) noexcept
{
    const auto fn = ResolveSHCreateThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfnThreadProc, pData, flags, pfnCallback);
}
/// @brief Dynamic wrapper for `SHCreateThreadRef` (ord=768 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHCreateThreadRef = std::int32_t(CBNT_WINAPI*)(std::int32_t* pcRef, void** ppunk);
[[nodiscard]] inline std::expected<TFnSHCreateThreadRef, LoadError> ResolveSHCreateThreadRef() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateThreadRef>(s_cache, ModuleName, "SHCreateThreadRef");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateThreadRef(std::int32_t* pcRef, void** ppunk) noexcept
{
    const auto fn = ResolveSHCreateThreadRef();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pcRef, ppunk);
}
/// @brief Dynamic wrapper for `SHCreateThreadWithHandle` (ord=615 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHCreateThreadWithHandle = std::int32_t(CBNT_WINAPI*)(LPTHREAD_START_ROUTINE pfnThreadProc, void* pData, std::uint32_t flags, LPTHREAD_START_ROUTINE pfnCallback, HANDLE* pHandle);
[[nodiscard]] inline std::expected<TFnSHCreateThreadWithHandle, LoadError> ResolveSHCreateThreadWithHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateThreadWithHandle>(s_cache, ModuleName, "SHCreateThreadWithHandle");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHCreateThreadWithHandle(LPTHREAD_START_ROUTINE pfnThreadProc, void* pData, std::uint32_t flags, LPTHREAD_START_ROUTINE pfnCallback, HANDLE* pHandle) noexcept
{
    const auto fn = ResolveSHCreateThreadWithHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfnThreadProc, pData, flags, pfnCallback, pHandle);
}
/// @brief RSDS shlwapi.pdb SHCreateWorkerWindowW (24B stdcall). (ord=278 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnSHCreateWorkerWindowW = HWND(CBNT_WINAPI*)(void* wndProc, HWND parentWindow, std::uint32_t exStyle, std::uint32_t style, HMENU menu, std::uintptr_t userData);
[[nodiscard]] inline std::expected<TFnSHCreateWorkerWindowW, LoadError> ResolveSHCreateWorkerWindowW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHCreateWorkerWindowW>(s_cache, ModuleName, "SHCreateWorkerWindowW");
}
[[nodiscard]] inline std::expected<HWND, LoadError> InvokeSHCreateWorkerWindowW(void* wndProc, HWND parentWindow, std::uint32_t exStyle, std::uint32_t style, HMENU menu, std::uintptr_t userData) noexcept
{
    const auto fn = ResolveSHCreateWorkerWindowW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wndProc, parentWindow, exStyle, style, menu, userData);
}
/// @brief Dynamic wrapper for `SHDeleteEmptyKeyA` (ord=769 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHDeleteEmptyKeyA = std::int32_t(CBNT_WINAPI*)(HKEY hkey, const char* pszSubKey);
[[nodiscard]] inline std::expected<TFnSHDeleteEmptyKeyA, LoadError> ResolveSHDeleteEmptyKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHDeleteEmptyKeyA>(s_cache, ModuleName, "SHDeleteEmptyKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHDeleteEmptyKeyA(HKEY hkey, const char* pszSubKey) noexcept
{
    const auto fn = ResolveSHDeleteEmptyKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszSubKey);
}
/// @brief Dynamic wrapper for `SHDeleteEmptyKeyW` (ord=770 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHDeleteEmptyKeyW = std::int32_t(CBNT_WINAPI*)(HKEY hkey, const wchar_t* pszSubKey);
[[nodiscard]] inline std::expected<TFnSHDeleteEmptyKeyW, LoadError> ResolveSHDeleteEmptyKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHDeleteEmptyKeyW>(s_cache, ModuleName, "SHDeleteEmptyKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHDeleteEmptyKeyW(HKEY hkey, const wchar_t* pszSubKey) noexcept
{
    const auto fn = ResolveSHDeleteEmptyKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszSubKey);
}
/// @brief Dynamic wrapper for `SHDeleteKeyA` (ord=771 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHDeleteKeyA = std::int32_t(CBNT_WINAPI*)(HKEY hkey, const char* pszSubKey);
[[nodiscard]] inline std::expected<TFnSHDeleteKeyA, LoadError> ResolveSHDeleteKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHDeleteKeyA>(s_cache, ModuleName, "SHDeleteKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHDeleteKeyA(HKEY hkey, const char* pszSubKey) noexcept
{
    const auto fn = ResolveSHDeleteKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszSubKey);
}
/// @brief Dynamic wrapper for `SHDeleteKeyW` (ord=772 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHDeleteKeyW = std::int32_t(CBNT_WINAPI*)(HKEY hkey, const wchar_t* pszSubKey);
[[nodiscard]] inline std::expected<TFnSHDeleteKeyW, LoadError> ResolveSHDeleteKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHDeleteKeyW>(s_cache, ModuleName, "SHDeleteKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHDeleteKeyW(HKEY hkey, const wchar_t* pszSubKey) noexcept
{
    const auto fn = ResolveSHDeleteKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszSubKey);
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#446); intentionally absent from live runtime. (ord=773 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#446)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveSHDeleteOrphanKeyAAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<void*>(s_cache, ModuleName, "SHDeleteOrphanKeyA");
}
/// @brief Retired Windows shell sentinel forwarder (SHUNIMPL.#447); intentionally absent from live runtime. (ord=774 | minBuild=26100 | abi=retired_forwarder | fwd=SHUNIMPL.#447)
[[nodiscard]] inline std::expected<void*, LoadError> ResolveSHDeleteOrphanKeyWAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<void*>(s_cache, ModuleName, "SHDeleteOrphanKeyW");
}
/// @brief Dynamic wrapper for `SHDeleteValueA` (ord=775 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHDeleteValueA = std::int32_t(CBNT_WINAPI*)(HKEY hkey, const char* pszSubKey, const char* pszValue);
[[nodiscard]] inline std::expected<TFnSHDeleteValueA, LoadError> ResolveSHDeleteValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHDeleteValueA>(s_cache, ModuleName, "SHDeleteValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHDeleteValueA(HKEY hkey, const char* pszSubKey, const char* pszValue) noexcept
{
    const auto fn = ResolveSHDeleteValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszSubKey, pszValue);
}
/// @brief Dynamic wrapper for `SHDeleteValueW` (ord=776 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHDeleteValueW = std::int32_t(CBNT_WINAPI*)(HKEY hkey, const wchar_t* pszSubKey, const wchar_t* pszValue);
[[nodiscard]] inline std::expected<TFnSHDeleteValueW, LoadError> ResolveSHDeleteValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHDeleteValueW>(s_cache, ModuleName, "SHDeleteValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHDeleteValueW(HKEY hkey, const wchar_t* pszSubKey, const wchar_t* pszValue) noexcept
{
    const auto fn = ResolveSHDeleteValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszSubKey, pszValue);
}
/// @brief Dynamic wrapper for `SHEnumKeyExA` (ord=777 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHEnumKeyExA = std::int32_t(CBNT_WINAPI*)(HKEY hkey, std::uint32_t dwIndex, char* pszName, std::uint32_t* pcchName);
[[nodiscard]] inline std::expected<TFnSHEnumKeyExA, LoadError> ResolveSHEnumKeyExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHEnumKeyExA>(s_cache, ModuleName, "SHEnumKeyExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHEnumKeyExA(HKEY hkey, std::uint32_t dwIndex, char* pszName, std::uint32_t* pcchName) noexcept
{
    const auto fn = ResolveSHEnumKeyExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, dwIndex, pszName, pcchName);
}
/// @brief Dynamic wrapper for `SHEnumKeyExW` (ord=778 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHEnumKeyExW = std::int32_t(CBNT_WINAPI*)(HKEY hkey, std::uint32_t dwIndex, wchar_t* pszName, std::uint32_t* pcchName);
[[nodiscard]] inline std::expected<TFnSHEnumKeyExW, LoadError> ResolveSHEnumKeyExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHEnumKeyExW>(s_cache, ModuleName, "SHEnumKeyExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHEnumKeyExW(HKEY hkey, std::uint32_t dwIndex, wchar_t* pszName, std::uint32_t* pcchName) noexcept
{
    const auto fn = ResolveSHEnumKeyExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, dwIndex, pszName, pcchName);
}
/// @brief Dynamic wrapper for `SHEnumValueA` (ord=779 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnSHEnumValueA = std::int32_t(CBNT_WINAPI*)(HKEY hkey, std::uint32_t dwIndex, char* pszValueName, std::uint32_t* pcchValueName, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData);
[[nodiscard]] inline std::expected<TFnSHEnumValueA, LoadError> ResolveSHEnumValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHEnumValueA>(s_cache, ModuleName, "SHEnumValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHEnumValueA(HKEY hkey, std::uint32_t dwIndex, char* pszValueName, std::uint32_t* pcchValueName, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData) noexcept
{
    const auto fn = ResolveSHEnumValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, dwIndex, pszValueName, pcchValueName, pdwType, pvData, pcbData);
}
/// @brief Dynamic wrapper for `SHEnumValueW` (ord=780 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnSHEnumValueW = std::int32_t(CBNT_WINAPI*)(HKEY hkey, std::uint32_t dwIndex, wchar_t* pszValueName, std::uint32_t* pcchValueName, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData);
[[nodiscard]] inline std::expected<TFnSHEnumValueW, LoadError> ResolveSHEnumValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHEnumValueW>(s_cache, ModuleName, "SHEnumValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHEnumValueW(HKEY hkey, std::uint32_t dwIndex, wchar_t* pszValueName, std::uint32_t* pcchValueName, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData) noexcept
{
    const auto fn = ResolveSHEnumValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, dwIndex, pszValueName, pcchValueName, pdwType, pvData, pcbData);
}
/// @brief Dynamic wrapper for `SHFormatDateTimeA` (ord=353 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHFormatDateTimeA = std::int32_t(CBNT_WINAPI*)(const FILETIME* pft, std::uint32_t* pdwFlags, char* pszBuf, std::uint32_t cchBuf);
[[nodiscard]] inline std::expected<TFnSHFormatDateTimeA, LoadError> ResolveSHFormatDateTimeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHFormatDateTimeA>(s_cache, ModuleName, "SHFormatDateTimeA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHFormatDateTimeA(const FILETIME* pft, std::uint32_t* pdwFlags, char* pszBuf, std::uint32_t cchBuf) noexcept
{
    const auto fn = ResolveSHFormatDateTimeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pft, pdwFlags, pszBuf, cchBuf);
}
/// @brief Dynamic wrapper for `SHFormatDateTimeW` (ord=354 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHFormatDateTimeW = std::int32_t(CBNT_WINAPI*)(const FILETIME* pft, std::uint32_t* pdwFlags, wchar_t* pszBuf, std::uint32_t cchBuf);
[[nodiscard]] inline std::expected<TFnSHFormatDateTimeW, LoadError> ResolveSHFormatDateTimeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHFormatDateTimeW>(s_cache, ModuleName, "SHFormatDateTimeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHFormatDateTimeW(const FILETIME* pft, std::uint32_t* pdwFlags, wchar_t* pszBuf, std::uint32_t cchBuf) noexcept
{
    const auto fn = ResolveSHFormatDateTimeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pft, pdwFlags, pszBuf, cchBuf);
}
/// @brief Dynamic wrapper for `SHFreeShared` (ord=10 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHFreeShared = std::int32_t(CBNT_WINAPI*)(HANDLE hData, std::uint32_t dwProcessId);
[[nodiscard]] inline std::expected<TFnSHFreeShared, LoadError> ResolveSHFreeShared() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHFreeShared>(s_cache, ModuleName, "SHFreeShared");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHFreeShared(HANDLE hData, std::uint32_t dwProcessId) noexcept
{
    const auto fn = ResolveSHFreeShared();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hData, dwProcessId);
}
/// @brief Dynamic wrapper for `SHGetInverseCMAP` (ord=781 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHGetInverseCMAP = std::int32_t(CBNT_WINAPI*)(std::uint8_t* pbMap, std::uint32_t cbMap);
[[nodiscard]] inline std::expected<TFnSHGetInverseCMAP, LoadError> ResolveSHGetInverseCMAP() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetInverseCMAP>(s_cache, ModuleName, "SHGetInverseCMAP");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetInverseCMAP(std::uint8_t* pbMap, std::uint32_t cbMap) noexcept
{
    const auto fn = ResolveSHGetInverseCMAP();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pbMap, cbMap);
}
/// @brief Dynamic wrapper for `SHGetThreadRef` (ord=782 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHGetThreadRef = std::int32_t(CBNT_WINAPI*)(void** ppunk);
[[nodiscard]] inline std::expected<TFnSHGetThreadRef, LoadError> ResolveSHGetThreadRef() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetThreadRef>(s_cache, ModuleName, "SHGetThreadRef");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetThreadRef(void** ppunk) noexcept
{
    const auto fn = ResolveSHGetThreadRef();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppunk);
}
/// @brief Dynamic wrapper for `SHGetValueA` (ord=783 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnSHGetValueA = std::int32_t(CBNT_WINAPI*)(HKEY hkey, const char* pszSubKey, const char* pszValue, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData);
[[nodiscard]] inline std::expected<TFnSHGetValueA, LoadError> ResolveSHGetValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetValueA>(s_cache, ModuleName, "SHGetValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetValueA(HKEY hkey, const char* pszSubKey, const char* pszValue, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData) noexcept
{
    const auto fn = ResolveSHGetValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszSubKey, pszValue, pdwType, pvData, pcbData);
}
/// @brief Dynamic wrapper for `SHGetValueW` (ord=784 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnSHGetValueW = std::int32_t(CBNT_WINAPI*)(HKEY hkey, const wchar_t* pszSubKey, const wchar_t* pszValue, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData);
[[nodiscard]] inline std::expected<TFnSHGetValueW, LoadError> ResolveSHGetValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetValueW>(s_cache, ModuleName, "SHGetValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetValueW(HKEY hkey, const wchar_t* pszSubKey, const wchar_t* pszValue, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData) noexcept
{
    const auto fn = ResolveSHGetValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszSubKey, pszValue, pdwType, pvData, pcbData);
}
/// @brief Dynamic wrapper for `SHGetViewStatePropertyBag` (ord=515 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHGetViewStatePropertyBag = std::int32_t(CBNT_WINAPI*)(const void* pidl, const wchar_t* pszBagName, std::uint32_t dwFlags, const GUID* riid, void** ppv);
[[nodiscard]] inline std::expected<TFnSHGetViewStatePropertyBag, LoadError> ResolveSHGetViewStatePropertyBag() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHGetViewStatePropertyBag>(s_cache, ModuleName, "SHGetViewStatePropertyBag");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHGetViewStatePropertyBag(const void* pidl, const wchar_t* pszBagName, std::uint32_t dwFlags, const GUID* riid, void** ppv) noexcept
{
    const auto fn = ResolveSHGetViewStatePropertyBag();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pidl, pszBagName, dwFlags, riid, ppv);
}
/// @brief Dynamic wrapper for `SHIsChildOrSelf` (ord=204 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHIsChildOrSelf = std::int32_t(CBNT_WINAPI*)(HWND hWndParent, HWND hWnd);
[[nodiscard]] inline std::expected<TFnSHIsChildOrSelf, LoadError> ResolveSHIsChildOrSelf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHIsChildOrSelf>(s_cache, ModuleName, "SHIsChildOrSelf");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHIsChildOrSelf(HWND hWndParent, HWND hWnd) noexcept
{
    const auto fn = ResolveSHIsChildOrSelf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hWndParent, hWnd);
}
/// @brief Dynamic wrapper for `SHIsLowMemoryMachine` (ord=785 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHIsLowMemoryMachine = std::int32_t(CBNT_WINAPI*)(std::uint32_t dwType);
[[nodiscard]] inline std::expected<TFnSHIsLowMemoryMachine, LoadError> ResolveSHIsLowMemoryMachine() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHIsLowMemoryMachine>(s_cache, ModuleName, "SHIsLowMemoryMachine");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHIsLowMemoryMachine(std::uint32_t dwType) noexcept
{
    const auto fn = ResolveSHIsLowMemoryMachine();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwType);
}
/// @brief Dynamic wrapper for `SHLoadIndirectString` (ord=487 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHLoadIndirectString = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszSource, wchar_t* pszOutBuf, std::uint32_t cchOutBuf, void** ppvReserved);
[[nodiscard]] inline std::expected<TFnSHLoadIndirectString, LoadError> ResolveSHLoadIndirectString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHLoadIndirectString>(s_cache, ModuleName, "SHLoadIndirectString");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHLoadIndirectString(const wchar_t* pszSource, wchar_t* pszOutBuf, std::uint32_t cchOutBuf, void** ppvReserved) noexcept
{
    const auto fn = ResolveSHLoadIndirectString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSource, pszOutBuf, cchOutBuf, ppvReserved);
}
/// @brief Dynamic wrapper for `SHLockShared` (ord=8 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHLockShared = void*(CBNT_WINAPI*)(HANDLE hData, std::uint32_t dwProcessId);
[[nodiscard]] inline std::expected<TFnSHLockShared, LoadError> ResolveSHLockShared() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHLockShared>(s_cache, ModuleName, "SHLockShared");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHLockShared(HANDLE hData, std::uint32_t dwProcessId) noexcept
{
    const auto fn = ResolveSHLockShared();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hData, dwProcessId);
}
/// @brief Dynamic wrapper for `SHMessageBoxCheckA` (ord=185 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHMessageBoxCheckA = std::int32_t(CBNT_WINAPI*)(HWND hwnd, const char* pszText, const char* pszCaption, std::uint32_t uType, std::int32_t iDefault, const char* pszRegVal);
[[nodiscard]] inline std::expected<TFnSHMessageBoxCheckA, LoadError> ResolveSHMessageBoxCheckA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHMessageBoxCheckA>(s_cache, ModuleName, "SHMessageBoxCheckA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHMessageBoxCheckA(HWND hwnd, const char* pszText, const char* pszCaption, std::uint32_t uType, std::int32_t iDefault, const char* pszRegVal) noexcept
{
    const auto fn = ResolveSHMessageBoxCheckA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszText, pszCaption, uType, iDefault, pszRegVal);
}
/// @brief Dynamic wrapper for `SHMessageBoxCheckW` (ord=191 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHMessageBoxCheckW = std::int32_t(CBNT_WINAPI*)(HWND hwnd, const wchar_t* pszText, const wchar_t* pszCaption, std::uint32_t uType, std::int32_t iDefault, const wchar_t* pszRegVal);
[[nodiscard]] inline std::expected<TFnSHMessageBoxCheckW, LoadError> ResolveSHMessageBoxCheckW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHMessageBoxCheckW>(s_cache, ModuleName, "SHMessageBoxCheckW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHMessageBoxCheckW(HWND hwnd, const wchar_t* pszText, const wchar_t* pszCaption, std::uint32_t uType, std::int32_t iDefault, const wchar_t* pszRegVal) noexcept
{
    const auto fn = ResolveSHMessageBoxCheckW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pszText, pszCaption, uType, iDefault, pszRegVal);
}
/// @brief Dynamic wrapper for `SHOpenRegStream2A` (ord=786 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHOpenRegStream2A = void*(CBNT_WINAPI*)(HKEY hkey, const char* pszSubkey, const char* pszValue, std::uint32_t grfMode);
[[nodiscard]] inline std::expected<TFnSHOpenRegStream2A, LoadError> ResolveSHOpenRegStream2A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHOpenRegStream2A>(s_cache, ModuleName, "SHOpenRegStream2A");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHOpenRegStream2A(HKEY hkey, const char* pszSubkey, const char* pszValue, std::uint32_t grfMode) noexcept
{
    const auto fn = ResolveSHOpenRegStream2A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszSubkey, pszValue, grfMode);
}
/// @brief Dynamic wrapper for `SHOpenRegStream2W` (ord=787 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHOpenRegStream2W = void*(CBNT_WINAPI*)(HKEY hkey, const wchar_t* pszSubkey, const wchar_t* pszValue, std::uint32_t grfMode);
[[nodiscard]] inline std::expected<TFnSHOpenRegStream2W, LoadError> ResolveSHOpenRegStream2W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHOpenRegStream2W>(s_cache, ModuleName, "SHOpenRegStream2W");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHOpenRegStream2W(HKEY hkey, const wchar_t* pszSubkey, const wchar_t* pszValue, std::uint32_t grfMode) noexcept
{
    const auto fn = ResolveSHOpenRegStream2W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszSubkey, pszValue, grfMode);
}
/// @brief Dynamic wrapper for `SHOpenRegStreamA` (ord=788 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHOpenRegStreamA = void*(CBNT_WINAPI*)(HKEY hkey, const char* pszSubkey, const char* pszValue, std::uint32_t grfMode);
[[nodiscard]] inline std::expected<TFnSHOpenRegStreamA, LoadError> ResolveSHOpenRegStreamA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHOpenRegStreamA>(s_cache, ModuleName, "SHOpenRegStreamA");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHOpenRegStreamA(HKEY hkey, const char* pszSubkey, const char* pszValue, std::uint32_t grfMode) noexcept
{
    const auto fn = ResolveSHOpenRegStreamA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszSubkey, pszValue, grfMode);
}
/// @brief Dynamic wrapper for `SHOpenRegStreamW` (ord=789 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHOpenRegStreamW = void*(CBNT_WINAPI*)(HKEY hkey, const wchar_t* pszSubkey, const wchar_t* pszValue, std::uint32_t grfMode);
[[nodiscard]] inline std::expected<TFnSHOpenRegStreamW, LoadError> ResolveSHOpenRegStreamW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHOpenRegStreamW>(s_cache, ModuleName, "SHOpenRegStreamW");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeSHOpenRegStreamW(HKEY hkey, const wchar_t* pszSubkey, const wchar_t* pszValue, std::uint32_t grfMode) noexcept
{
    const auto fn = ResolveSHOpenRegStreamW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszSubkey, pszValue, grfMode);
}
/// @brief Dynamic wrapper for `SHPackDispParamsV` (ord=281 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSHPackDispParamsV = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, void* dst, std::uint32_t flags, std::uint16_t* va);
[[nodiscard]] inline std::expected<TFnSHPackDispParamsV, LoadError> ResolveSHPackDispParamsV() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHPackDispParamsV>(s_cache, ModuleName, "SHPackDispParamsV");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHPackDispParamsV(std::uintptr_t contextValue, void* dst, std::uint32_t flags, std::uint16_t* va) noexcept
{
    const auto fn = ResolveSHPackDispParamsV();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, dst, flags, va);
}
/// @brief Dynamic wrapper for `SHPinDllOfCLSID` (ord=236 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSHPinDllOfCLSID = HMODULE(CBNT_WINAPI*)(void* context);
[[nodiscard]] inline std::expected<TFnSHPinDllOfCLSID, LoadError> ResolveSHPinDllOfCLSID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHPinDllOfCLSID>(s_cache, ModuleName, "SHPinDllOfCLSID");
}
[[nodiscard]] inline std::expected<HMODULE, LoadError> InvokeSHPinDllOfCLSID(void* context) noexcept
{
    const auto fn = ResolveSHPinDllOfCLSID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context);
}
/// @brief Dynamic wrapper for `SHPropertyBag_ReadStrAlloc` (ord=567 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHPropertyBag_ReadStrAlloc = std::int32_t(CBNT_WINAPI*)(void* propBag, const wchar_t* propName, void* value);
[[nodiscard]] inline std::expected<TFnSHPropertyBag_ReadStrAlloc, LoadError> ResolveSHPropertyBag_ReadStrAlloc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHPropertyBag_ReadStrAlloc>(s_cache, ModuleName, "SHPropertyBag_ReadStrAlloc");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHPropertyBag_ReadStrAlloc(void* propBag, const wchar_t* propName, void* value) noexcept
{
    const auto fn = ResolveSHPropertyBag_ReadStrAlloc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(propBag, propName, value);
}
/// @brief Dynamic wrapper for `SHPropertyBag_WriteBSTR` (ord=570 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSHPropertyBag_WriteBSTR = std::int32_t(CBNT_WINAPI*)(void* propBag, const wchar_t* propName, wchar_t* value);
[[nodiscard]] inline std::expected<TFnSHPropertyBag_WriteBSTR, LoadError> ResolveSHPropertyBag_WriteBSTR() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHPropertyBag_WriteBSTR>(s_cache, ModuleName, "SHPropertyBag_WriteBSTR");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHPropertyBag_WriteBSTR(void* propBag, const wchar_t* propName, wchar_t* value) noexcept
{
    const auto fn = ResolveSHPropertyBag_WriteBSTR();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(propBag, propName, value);
}
/// @brief Dynamic wrapper for `SHQueryInfoKeyA` (ord=790 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHQueryInfoKeyA = std::int32_t(CBNT_WINAPI*)(HKEY hkey, std::uint32_t* pcSubKeys, std::uint32_t* pcchMaxSubKeyLen, std::uint32_t* pcValues, std::uint32_t* pcchMaxValueNameLen);
[[nodiscard]] inline std::expected<TFnSHQueryInfoKeyA, LoadError> ResolveSHQueryInfoKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHQueryInfoKeyA>(s_cache, ModuleName, "SHQueryInfoKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHQueryInfoKeyA(HKEY hkey, std::uint32_t* pcSubKeys, std::uint32_t* pcchMaxSubKeyLen, std::uint32_t* pcValues, std::uint32_t* pcchMaxValueNameLen) noexcept
{
    const auto fn = ResolveSHQueryInfoKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pcSubKeys, pcchMaxSubKeyLen, pcValues, pcchMaxValueNameLen);
}
/// @brief Dynamic wrapper for `SHQueryInfoKeyW` (ord=791 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHQueryInfoKeyW = std::int32_t(CBNT_WINAPI*)(HKEY hkey, std::uint32_t* pcSubKeys, std::uint32_t* pcchMaxSubKeyLen, std::uint32_t* pcValues, std::uint32_t* pcchMaxValueNameLen);
[[nodiscard]] inline std::expected<TFnSHQueryInfoKeyW, LoadError> ResolveSHQueryInfoKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHQueryInfoKeyW>(s_cache, ModuleName, "SHQueryInfoKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHQueryInfoKeyW(HKEY hkey, std::uint32_t* pcSubKeys, std::uint32_t* pcchMaxSubKeyLen, std::uint32_t* pcValues, std::uint32_t* pcchMaxValueNameLen) noexcept
{
    const auto fn = ResolveSHQueryInfoKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pcSubKeys, pcchMaxSubKeyLen, pcValues, pcchMaxValueNameLen);
}
/// @brief Dynamic wrapper for `SHQueryValueExA` (ord=792 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnSHQueryValueExA = std::int32_t(CBNT_WINAPI*)(HKEY hkey, const char* pszValue, std::uint32_t* pdwReserved, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData);
[[nodiscard]] inline std::expected<TFnSHQueryValueExA, LoadError> ResolveSHQueryValueExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHQueryValueExA>(s_cache, ModuleName, "SHQueryValueExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHQueryValueExA(HKEY hkey, const char* pszValue, std::uint32_t* pdwReserved, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData) noexcept
{
    const auto fn = ResolveSHQueryValueExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszValue, pdwReserved, pdwType, pvData, pcbData);
}
/// @brief Dynamic wrapper for `SHQueryValueExW` (ord=793 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnSHQueryValueExW = std::int32_t(CBNT_WINAPI*)(HKEY hkey, const wchar_t* pszValue, std::uint32_t* pdwReserved, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData);
[[nodiscard]] inline std::expected<TFnSHQueryValueExW, LoadError> ResolveSHQueryValueExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHQueryValueExW>(s_cache, ModuleName, "SHQueryValueExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHQueryValueExW(HKEY hkey, const wchar_t* pszValue, std::uint32_t* pdwReserved, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData) noexcept
{
    const auto fn = ResolveSHQueryValueExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszValue, pdwReserved, pdwType, pvData, pcbData);
}
/// @brief Dynamic wrapper for `SHRegCloseUSKey` (ord=794 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHRegCloseUSKey = std::int32_t(CBNT_WINAPI*)(void* hUSKey);
[[nodiscard]] inline std::expected<TFnSHRegCloseUSKey, LoadError> ResolveSHRegCloseUSKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegCloseUSKey>(s_cache, ModuleName, "SHRegCloseUSKey");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegCloseUSKey(void* hUSKey) noexcept
{
    const auto fn = ResolveSHRegCloseUSKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUSKey);
}
/// @brief Dynamic wrapper for `SHRegCreateUSKeyA` (ord=795 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHRegCreateUSKeyA = std::int32_t(CBNT_WINAPI*)(const char* pszPath, std::uint32_t samDesired, void* hRelativeUSKey, void* phNewUSKey, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHRegCreateUSKeyA, LoadError> ResolveSHRegCreateUSKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegCreateUSKeyA>(s_cache, ModuleName, "SHRegCreateUSKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegCreateUSKeyA(const char* pszPath, std::uint32_t samDesired, void* hRelativeUSKey, void* phNewUSKey, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHRegCreateUSKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, samDesired, hRelativeUSKey, phNewUSKey, dwFlags);
}
/// @brief Dynamic wrapper for `SHRegCreateUSKeyW` (ord=796 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHRegCreateUSKeyW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwzPath, std::uint32_t samDesired, void* hRelativeUSKey, void* phNewUSKey, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHRegCreateUSKeyW, LoadError> ResolveSHRegCreateUSKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegCreateUSKeyW>(s_cache, ModuleName, "SHRegCreateUSKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegCreateUSKeyW(const wchar_t* pwzPath, std::uint32_t samDesired, void* hRelativeUSKey, void* phNewUSKey, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHRegCreateUSKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwzPath, samDesired, hRelativeUSKey, phNewUSKey, dwFlags);
}
/// @brief Dynamic wrapper for `SHRegDeleteEmptyUSKeyA` (ord=797 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHRegDeleteEmptyUSKeyA = std::int32_t(CBNT_WINAPI*)(void* hUSKey, const char* pszSubKey, std::uint32_t delRegFlags);
[[nodiscard]] inline std::expected<TFnSHRegDeleteEmptyUSKeyA, LoadError> ResolveSHRegDeleteEmptyUSKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegDeleteEmptyUSKeyA>(s_cache, ModuleName, "SHRegDeleteEmptyUSKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegDeleteEmptyUSKeyA(void* hUSKey, const char* pszSubKey, std::uint32_t delRegFlags) noexcept
{
    const auto fn = ResolveSHRegDeleteEmptyUSKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUSKey, pszSubKey, delRegFlags);
}
/// @brief Dynamic wrapper for `SHRegDeleteEmptyUSKeyW` (ord=798 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHRegDeleteEmptyUSKeyW = std::int32_t(CBNT_WINAPI*)(void* hUSKey, const wchar_t* pwzSubKey, std::uint32_t delRegFlags);
[[nodiscard]] inline std::expected<TFnSHRegDeleteEmptyUSKeyW, LoadError> ResolveSHRegDeleteEmptyUSKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegDeleteEmptyUSKeyW>(s_cache, ModuleName, "SHRegDeleteEmptyUSKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegDeleteEmptyUSKeyW(void* hUSKey, const wchar_t* pwzSubKey, std::uint32_t delRegFlags) noexcept
{
    const auto fn = ResolveSHRegDeleteEmptyUSKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUSKey, pwzSubKey, delRegFlags);
}
/// @brief Dynamic wrapper for `SHRegDeleteUSValueA` (ord=799 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHRegDeleteUSValueA = std::int32_t(CBNT_WINAPI*)(void* hUSKey, const char* pszValue, std::uint32_t delRegFlags);
[[nodiscard]] inline std::expected<TFnSHRegDeleteUSValueA, LoadError> ResolveSHRegDeleteUSValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegDeleteUSValueA>(s_cache, ModuleName, "SHRegDeleteUSValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegDeleteUSValueA(void* hUSKey, const char* pszValue, std::uint32_t delRegFlags) noexcept
{
    const auto fn = ResolveSHRegDeleteUSValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUSKey, pszValue, delRegFlags);
}
/// @brief Dynamic wrapper for `SHRegDeleteUSValueW` (ord=800 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHRegDeleteUSValueW = std::int32_t(CBNT_WINAPI*)(void* hUSKey, const wchar_t* pwzValue, std::uint32_t delRegFlags);
[[nodiscard]] inline std::expected<TFnSHRegDeleteUSValueW, LoadError> ResolveSHRegDeleteUSValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegDeleteUSValueW>(s_cache, ModuleName, "SHRegDeleteUSValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegDeleteUSValueW(void* hUSKey, const wchar_t* pwzValue, std::uint32_t delRegFlags) noexcept
{
    const auto fn = ResolveSHRegDeleteUSValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUSKey, pwzValue, delRegFlags);
}
/// @brief Dynamic wrapper for `SHRegDuplicateHKey` (ord=801 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHRegDuplicateHKey = HKEY(CBNT_WINAPI*)(HKEY hkey);
[[nodiscard]] inline std::expected<TFnSHRegDuplicateHKey, LoadError> ResolveSHRegDuplicateHKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegDuplicateHKey>(s_cache, ModuleName, "SHRegDuplicateHKey");
}
[[nodiscard]] inline std::expected<HKEY, LoadError> InvokeSHRegDuplicateHKey(HKEY hkey) noexcept
{
    const auto fn = ResolveSHRegDuplicateHKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey);
}
/// @brief Dynamic wrapper for `SHRegEnumUSKeyA` (ord=802 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSHRegEnumUSKeyA = std::int32_t(CBNT_WINAPI*)(void* hUSKey, std::uint32_t dwIndex, char* pszName, std::uint32_t* pcchName, std::uint32_t enumRegFlags);
[[nodiscard]] inline std::expected<TFnSHRegEnumUSKeyA, LoadError> ResolveSHRegEnumUSKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegEnumUSKeyA>(s_cache, ModuleName, "SHRegEnumUSKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegEnumUSKeyA(void* hUSKey, std::uint32_t dwIndex, char* pszName, std::uint32_t* pcchName, std::uint32_t enumRegFlags) noexcept
{
    const auto fn = ResolveSHRegEnumUSKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUSKey, dwIndex, pszName, pcchName, enumRegFlags);
}
/// @brief Dynamic wrapper for `SHRegEnumUSKeyW` (ord=803 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSHRegEnumUSKeyW = std::int32_t(CBNT_WINAPI*)(void* hUSKey, std::uint32_t dwIndex, wchar_t* pwzName, std::uint32_t* pcchName, std::uint32_t enumRegFlags);
[[nodiscard]] inline std::expected<TFnSHRegEnumUSKeyW, LoadError> ResolveSHRegEnumUSKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegEnumUSKeyW>(s_cache, ModuleName, "SHRegEnumUSKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegEnumUSKeyW(void* hUSKey, std::uint32_t dwIndex, wchar_t* pwzName, std::uint32_t* pcchName, std::uint32_t enumRegFlags) noexcept
{
    const auto fn = ResolveSHRegEnumUSKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUSKey, dwIndex, pwzName, pcchName, enumRegFlags);
}
/// @brief Dynamic wrapper for `SHRegEnumUSValueA` (ord=804 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnSHRegEnumUSValueA = std::int32_t(CBNT_WINAPI*)(void* hUSkey, std::uint32_t dwIndex, char* pszValueName, std::uint32_t* pcchValueName, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData, std::uint32_t enumRegFlags);
[[nodiscard]] inline std::expected<TFnSHRegEnumUSValueA, LoadError> ResolveSHRegEnumUSValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegEnumUSValueA>(s_cache, ModuleName, "SHRegEnumUSValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegEnumUSValueA(void* hUSkey, std::uint32_t dwIndex, char* pszValueName, std::uint32_t* pcchValueName, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData, std::uint32_t enumRegFlags) noexcept
{
    const auto fn = ResolveSHRegEnumUSValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUSkey, dwIndex, pszValueName, pcchValueName, pdwType, pvData, pcbData, enumRegFlags);
}
/// @brief Dynamic wrapper for `SHRegEnumUSValueW` (ord=805 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnSHRegEnumUSValueW = std::int32_t(CBNT_WINAPI*)(void* hUSkey, std::uint32_t dwIndex, wchar_t* pszValueName, std::uint32_t* pcchValueName, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData, std::uint32_t enumRegFlags);
[[nodiscard]] inline std::expected<TFnSHRegEnumUSValueW, LoadError> ResolveSHRegEnumUSValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegEnumUSValueW>(s_cache, ModuleName, "SHRegEnumUSValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegEnumUSValueW(void* hUSkey, std::uint32_t dwIndex, wchar_t* pszValueName, std::uint32_t* pcchValueName, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData, std::uint32_t enumRegFlags) noexcept
{
    const auto fn = ResolveSHRegEnumUSValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUSkey, dwIndex, pszValueName, pcchValueName, pdwType, pvData, pcbData, enumRegFlags);
}
/// @brief Dynamic wrapper for `SHRegGetBoolUSValueA` (ord=806 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHRegGetBoolUSValueA = std::int32_t(CBNT_WINAPI*)(const char* pszSubKey, const char* pszValue, std::int32_t fIgnoreHKCU, std::int32_t fDefault);
[[nodiscard]] inline std::expected<TFnSHRegGetBoolUSValueA, LoadError> ResolveSHRegGetBoolUSValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegGetBoolUSValueA>(s_cache, ModuleName, "SHRegGetBoolUSValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegGetBoolUSValueA(const char* pszSubKey, const char* pszValue, std::int32_t fIgnoreHKCU, std::int32_t fDefault) noexcept
{
    const auto fn = ResolveSHRegGetBoolUSValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSubKey, pszValue, fIgnoreHKCU, fDefault);
}
/// @brief Dynamic wrapper for `SHRegGetBoolUSValueW` (ord=807 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSHRegGetBoolUSValueW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszSubKey, const wchar_t* pszValue, std::int32_t fIgnoreHKCU, std::int32_t fDefault);
[[nodiscard]] inline std::expected<TFnSHRegGetBoolUSValueW, LoadError> ResolveSHRegGetBoolUSValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegGetBoolUSValueW>(s_cache, ModuleName, "SHRegGetBoolUSValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegGetBoolUSValueW(const wchar_t* pszSubKey, const wchar_t* pszValue, std::int32_t fIgnoreHKCU, std::int32_t fDefault) noexcept
{
    const auto fn = ResolveSHRegGetBoolUSValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSubKey, pszValue, fIgnoreHKCU, fDefault);
}
/// @brief Dynamic wrapper for `SHRegGetBoolValueFromHKCUHKLM` (ord=630 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHRegGetBoolValueFromHKCUHKLM = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszKey, const wchar_t* pszValue, std::int32_t fDefault);
[[nodiscard]] inline std::expected<TFnSHRegGetBoolValueFromHKCUHKLM, LoadError> ResolveSHRegGetBoolValueFromHKCUHKLM() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegGetBoolValueFromHKCUHKLM>(s_cache, ModuleName, "SHRegGetBoolValueFromHKCUHKLM");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegGetBoolValueFromHKCUHKLM(const wchar_t* pszKey, const wchar_t* pszValue, std::int32_t fDefault) noexcept
{
    const auto fn = ResolveSHRegGetBoolValueFromHKCUHKLM();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszKey, pszValue, fDefault);
}
/// @brief Dynamic wrapper for `SHRegGetIntW` (ord=280 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHRegGetIntW = std::int32_t(CBNT_WINAPI*)(HKEY hk, const wchar_t* pwzKey, std::int32_t iDefault);
[[nodiscard]] inline std::expected<TFnSHRegGetIntW, LoadError> ResolveSHRegGetIntW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegGetIntW>(s_cache, ModuleName, "SHRegGetIntW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegGetIntW(HKEY hk, const wchar_t* pwzKey, std::int32_t iDefault) noexcept
{
    const auto fn = ResolveSHRegGetIntW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hk, pwzKey, iDefault);
}
/// @brief Dynamic wrapper for `SHRegGetPathA` (ord=808 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHRegGetPathA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* pcszSubKey, const char* pcszValue, char* pszPath, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHRegGetPathA, LoadError> ResolveSHRegGetPathA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegGetPathA>(s_cache, ModuleName, "SHRegGetPathA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegGetPathA(HKEY hKey, const char* pcszSubKey, const char* pcszValue, char* pszPath, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHRegGetPathA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pcszSubKey, pcszValue, pszPath, dwFlags);
}
/// @brief Dynamic wrapper for `SHRegGetPathW` (ord=809 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHRegGetPathW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* pcszSubKey, const wchar_t* pcszValue, wchar_t* pszPath, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHRegGetPathW, LoadError> ResolveSHRegGetPathW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegGetPathW>(s_cache, ModuleName, "SHRegGetPathW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegGetPathW(HKEY hKey, const wchar_t* pcszSubKey, const wchar_t* pcszValue, wchar_t* pszPath, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHRegGetPathW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pcszSubKey, pcszValue, pszPath, dwFlags);
}
/// @brief Dynamic wrapper for `SHRegGetUSValueA` (ord=810 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnSHRegGetUSValueA = std::int32_t(CBNT_WINAPI*)(const char* pszSubKey, const char* pszValue, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData, std::int32_t fIgnoreHKCU, void* pvDefaultData, std::uint32_t dwDefaultDataSize);
[[nodiscard]] inline std::expected<TFnSHRegGetUSValueA, LoadError> ResolveSHRegGetUSValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegGetUSValueA>(s_cache, ModuleName, "SHRegGetUSValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegGetUSValueA(const char* pszSubKey, const char* pszValue, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData, std::int32_t fIgnoreHKCU, void* pvDefaultData, std::uint32_t dwDefaultDataSize) noexcept
{
    const auto fn = ResolveSHRegGetUSValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSubKey, pszValue, pdwType, pvData, pcbData, fIgnoreHKCU, pvDefaultData, dwDefaultDataSize);
}
/// @brief Dynamic wrapper for `SHRegGetUSValueW` (ord=811 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnSHRegGetUSValueW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszSubKey, const wchar_t* pszValue, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData, std::int32_t fIgnoreHKCU, void* pvDefaultData, std::uint32_t dwDefaultDataSize);
[[nodiscard]] inline std::expected<TFnSHRegGetUSValueW, LoadError> ResolveSHRegGetUSValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegGetUSValueW>(s_cache, ModuleName, "SHRegGetUSValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegGetUSValueW(const wchar_t* pszSubKey, const wchar_t* pszValue, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData, std::int32_t fIgnoreHKCU, void* pvDefaultData, std::uint32_t dwDefaultDataSize) noexcept
{
    const auto fn = ResolveSHRegGetUSValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSubKey, pszValue, pdwType, pvData, pcbData, fIgnoreHKCU, pvDefaultData, dwDefaultDataSize);
}
/// @brief Official Win11 SDK um/Shlwapi.h SHRegGetValueA (28B stdcall). (ord=812 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnSHRegGetValueA = std::int32_t(CBNT_WINAPI*)(HKEY key, const char* subKey, const char* valueName, std::uint32_t flags, std::uint32_t* type, void* data, std::uint32_t* dataBytes);
[[nodiscard]] inline std::expected<TFnSHRegGetValueA, LoadError> ResolveSHRegGetValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegGetValueA>(s_cache, ModuleName, "SHRegGetValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegGetValueA(HKEY key, const char* subKey, const char* valueName, std::uint32_t flags, std::uint32_t* type, void* data, std::uint32_t* dataBytes) noexcept
{
    const auto fn = ResolveSHRegGetValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, subKey, valueName, flags, type, data, dataBytes);
}
/// @brief Official Win11 SDK um/Shlwapi.h SHRegGetValueFromHKCUHKLM (24B stdcall). (ord=629 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnSHRegGetValueFromHKCUHKLM = std::int32_t(CBNT_WINAPI*)(const wchar_t* keyPath, const wchar_t* valueName, std::uint32_t flags, std::uint32_t* type, void* data, std::uint32_t* dataBytes);
[[nodiscard]] inline std::expected<TFnSHRegGetValueFromHKCUHKLM, LoadError> ResolveSHRegGetValueFromHKCUHKLM() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegGetValueFromHKCUHKLM>(s_cache, ModuleName, "SHRegGetValueFromHKCUHKLM");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegGetValueFromHKCUHKLM(const wchar_t* keyPath, const wchar_t* valueName, std::uint32_t flags, std::uint32_t* type, void* data, std::uint32_t* dataBytes) noexcept
{
    const auto fn = ResolveSHRegGetValueFromHKCUHKLM();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyPath, valueName, flags, type, data, dataBytes);
}
/// @brief Official Win11 SDK um/Shlwapi.h SHRegGetValueW (28B stdcall). (ord=813 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnSHRegGetValueW = std::int32_t(CBNT_WINAPI*)(HKEY key, const wchar_t* subKey, const wchar_t* valueName, std::uint32_t flags, std::uint32_t* type, void* data, std::uint32_t* dataBytes);
[[nodiscard]] inline std::expected<TFnSHRegGetValueW, LoadError> ResolveSHRegGetValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegGetValueW>(s_cache, ModuleName, "SHRegGetValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegGetValueW(HKEY key, const wchar_t* subKey, const wchar_t* valueName, std::uint32_t flags, std::uint32_t* type, void* data, std::uint32_t* dataBytes) noexcept
{
    const auto fn = ResolveSHRegGetValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, subKey, valueName, flags, type, data, dataBytes);
}
/// @brief Dynamic wrapper for `SHRegOpenUSKeyA` (ord=814 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHRegOpenUSKeyA = std::int32_t(CBNT_WINAPI*)(const char* pszPath, std::uint32_t samDesired, void* hRelativeUSKey, void* phNewUSKey, std::int32_t fIgnoreHKCU);
[[nodiscard]] inline std::expected<TFnSHRegOpenUSKeyA, LoadError> ResolveSHRegOpenUSKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegOpenUSKeyA>(s_cache, ModuleName, "SHRegOpenUSKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegOpenUSKeyA(const char* pszPath, std::uint32_t samDesired, void* hRelativeUSKey, void* phNewUSKey, std::int32_t fIgnoreHKCU) noexcept
{
    const auto fn = ResolveSHRegOpenUSKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, samDesired, hRelativeUSKey, phNewUSKey, fIgnoreHKCU);
}
/// @brief Dynamic wrapper for `SHRegOpenUSKeyW` (ord=815 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHRegOpenUSKeyW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwzPath, std::uint32_t samDesired, void* hRelativeUSKey, void* phNewUSKey, std::int32_t fIgnoreHKCU);
[[nodiscard]] inline std::expected<TFnSHRegOpenUSKeyW, LoadError> ResolveSHRegOpenUSKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegOpenUSKeyW>(s_cache, ModuleName, "SHRegOpenUSKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegOpenUSKeyW(const wchar_t* pwzPath, std::uint32_t samDesired, void* hRelativeUSKey, void* phNewUSKey, std::int32_t fIgnoreHKCU) noexcept
{
    const auto fn = ResolveSHRegOpenUSKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwzPath, samDesired, hRelativeUSKey, phNewUSKey, fIgnoreHKCU);
}
/// @brief Dynamic wrapper for `SHRegQueryInfoUSKeyA` (ord=816 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHRegQueryInfoUSKeyA = std::int32_t(CBNT_WINAPI*)(void* hUSKey, std::uint32_t* pcSubKeys, std::uint32_t* pcchMaxSubKeyLen, std::uint32_t* pcValues, std::uint32_t* pcchMaxValueNameLen, std::uint32_t enumRegFlags);
[[nodiscard]] inline std::expected<TFnSHRegQueryInfoUSKeyA, LoadError> ResolveSHRegQueryInfoUSKeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegQueryInfoUSKeyA>(s_cache, ModuleName, "SHRegQueryInfoUSKeyA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegQueryInfoUSKeyA(void* hUSKey, std::uint32_t* pcSubKeys, std::uint32_t* pcchMaxSubKeyLen, std::uint32_t* pcValues, std::uint32_t* pcchMaxValueNameLen, std::uint32_t enumRegFlags) noexcept
{
    const auto fn = ResolveSHRegQueryInfoUSKeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUSKey, pcSubKeys, pcchMaxSubKeyLen, pcValues, pcchMaxValueNameLen, enumRegFlags);
}
/// @brief Dynamic wrapper for `SHRegQueryInfoUSKeyW` (ord=817 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHRegQueryInfoUSKeyW = std::int32_t(CBNT_WINAPI*)(void* hUSKey, std::uint32_t* pcSubKeys, std::uint32_t* pcchMaxSubKeyLen, std::uint32_t* pcValues, std::uint32_t* pcchMaxValueNameLen, std::uint32_t enumRegFlags);
[[nodiscard]] inline std::expected<TFnSHRegQueryInfoUSKeyW, LoadError> ResolveSHRegQueryInfoUSKeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegQueryInfoUSKeyW>(s_cache, ModuleName, "SHRegQueryInfoUSKeyW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegQueryInfoUSKeyW(void* hUSKey, std::uint32_t* pcSubKeys, std::uint32_t* pcchMaxSubKeyLen, std::uint32_t* pcValues, std::uint32_t* pcchMaxValueNameLen, std::uint32_t enumRegFlags) noexcept
{
    const auto fn = ResolveSHRegQueryInfoUSKeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUSKey, pcSubKeys, pcchMaxSubKeyLen, pcValues, pcchMaxValueNameLen, enumRegFlags);
}
/// @brief Dynamic wrapper for `SHRegQueryUSValueA` (ord=818 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnSHRegQueryUSValueA = std::int32_t(CBNT_WINAPI*)(void* hUSKey, const char* pszValue, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData, std::int32_t fIgnoreHKCU, void* pvDefaultData, std::uint32_t dwDefaultDataSize);
[[nodiscard]] inline std::expected<TFnSHRegQueryUSValueA, LoadError> ResolveSHRegQueryUSValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegQueryUSValueA>(s_cache, ModuleName, "SHRegQueryUSValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegQueryUSValueA(void* hUSKey, const char* pszValue, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData, std::int32_t fIgnoreHKCU, void* pvDefaultData, std::uint32_t dwDefaultDataSize) noexcept
{
    const auto fn = ResolveSHRegQueryUSValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUSKey, pszValue, pdwType, pvData, pcbData, fIgnoreHKCU, pvDefaultData, dwDefaultDataSize);
}
/// @brief Dynamic wrapper for `SHRegQueryUSValueW` (ord=819 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnSHRegQueryUSValueW = std::int32_t(CBNT_WINAPI*)(void* hUSKey, const wchar_t* pszValue, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData, std::int32_t fIgnoreHKCU, void* pvDefaultData, std::uint32_t dwDefaultDataSize);
[[nodiscard]] inline std::expected<TFnSHRegQueryUSValueW, LoadError> ResolveSHRegQueryUSValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegQueryUSValueW>(s_cache, ModuleName, "SHRegQueryUSValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegQueryUSValueW(void* hUSKey, const wchar_t* pszValue, std::uint32_t* pdwType, void* pvData, std::uint32_t* pcbData, std::int32_t fIgnoreHKCU, void* pvDefaultData, std::uint32_t dwDefaultDataSize) noexcept
{
    const auto fn = ResolveSHRegQueryUSValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUSKey, pszValue, pdwType, pvData, pcbData, fIgnoreHKCU, pvDefaultData, dwDefaultDataSize);
}
/// @brief Dynamic wrapper for `SHRegSetPathA` (ord=820 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHRegSetPathA = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const char* pcszSubKey, const char* pcszValue, const char* pcszPath, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHRegSetPathA, LoadError> ResolveSHRegSetPathA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegSetPathA>(s_cache, ModuleName, "SHRegSetPathA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegSetPathA(HKEY hKey, const char* pcszSubKey, const char* pcszValue, const char* pcszPath, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHRegSetPathA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pcszSubKey, pcszValue, pcszPath, dwFlags);
}
/// @brief Dynamic wrapper for `SHRegSetPathW` (ord=821 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnSHRegSetPathW = std::int32_t(CBNT_WINAPI*)(HKEY hKey, const wchar_t* pcszSubKey, const wchar_t* pcszValue, const wchar_t* pcszPath, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHRegSetPathW, LoadError> ResolveSHRegSetPathW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegSetPathW>(s_cache, ModuleName, "SHRegSetPathW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegSetPathW(HKEY hKey, const wchar_t* pcszSubKey, const wchar_t* pcszValue, const wchar_t* pcszPath, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHRegSetPathW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hKey, pcszSubKey, pcszValue, pcszPath, dwFlags);
}
/// @brief Dynamic wrapper for `SHRegSetUSValueA` (ord=822 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHRegSetUSValueA = std::int32_t(CBNT_WINAPI*)(const char* pszSubKey, const char* pszValue, std::uint32_t dwType, const void* pvData, std::uint32_t cbData, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHRegSetUSValueA, LoadError> ResolveSHRegSetUSValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegSetUSValueA>(s_cache, ModuleName, "SHRegSetUSValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegSetUSValueA(const char* pszSubKey, const char* pszValue, std::uint32_t dwType, const void* pvData, std::uint32_t cbData, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHRegSetUSValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSubKey, pszValue, dwType, pvData, cbData, dwFlags);
}
/// @brief Dynamic wrapper for `SHRegSetUSValueW` (ord=823 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHRegSetUSValueW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwzSubKey, const wchar_t* pwzValue, std::uint32_t dwType, const void* pvData, std::uint32_t cbData, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHRegSetUSValueW, LoadError> ResolveSHRegSetUSValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegSetUSValueW>(s_cache, ModuleName, "SHRegSetUSValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegSetUSValueW(const wchar_t* pwzSubKey, const wchar_t* pwzValue, std::uint32_t dwType, const void* pvData, std::uint32_t cbData, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHRegSetUSValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwzSubKey, pwzValue, dwType, pvData, cbData, dwFlags);
}
/// @brief Dynamic wrapper for `SHRegWriteUSValueA` (ord=824 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHRegWriteUSValueA = std::int32_t(CBNT_WINAPI*)(void* hUSKey, const char* pszValue, std::uint32_t dwType, const void* pvData, std::uint32_t cbData, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHRegWriteUSValueA, LoadError> ResolveSHRegWriteUSValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegWriteUSValueA>(s_cache, ModuleName, "SHRegWriteUSValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegWriteUSValueA(void* hUSKey, const char* pszValue, std::uint32_t dwType, const void* pvData, std::uint32_t cbData, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHRegWriteUSValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUSKey, pszValue, dwType, pvData, cbData, dwFlags);
}
/// @brief Dynamic wrapper for `SHRegWriteUSValueW` (ord=825 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHRegWriteUSValueW = std::int32_t(CBNT_WINAPI*)(void* hUSKey, const wchar_t* pwzValue, std::uint32_t dwType, const void* pvData, std::uint32_t cbData, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSHRegWriteUSValueW, LoadError> ResolveSHRegWriteUSValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegWriteUSValueW>(s_cache, ModuleName, "SHRegWriteUSValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegWriteUSValueW(void* hUSKey, const wchar_t* pwzValue, std::uint32_t dwType, const void* pvData, std::uint32_t cbData, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSHRegWriteUSValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUSKey, pwzValue, dwType, pvData, cbData, dwFlags);
}
/// @brief Retired shlwapi template validator stub returning S_FALSE (8B stdcall). (ord=826 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnSHRegisterValidateTemplate = std::int32_t(CBNT_WINAPI*)(const wchar_t* filename, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnSHRegisterValidateTemplate, LoadError> ResolveSHRegisterValidateTemplate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRegisterValidateTemplate>(s_cache, ModuleName, "SHRegisterValidateTemplate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRegisterValidateTemplate(const wchar_t* filename, std::uint32_t flags) noexcept
{
    const auto fn = ResolveSHRegisterValidateTemplate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(filename, flags);
}
/// @brief Dynamic wrapper for `SHReleaseThreadRef` (ord=827 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnSHReleaseThreadRef = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSHReleaseThreadRef, LoadError> ResolveSHReleaseThreadRef() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHReleaseThreadRef>(s_cache, ModuleName, "SHReleaseThreadRef");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHReleaseThreadRef() noexcept
{
    const auto fn = ResolveSHReleaseThreadRef();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `SHRunIndirectRegClientCommand` (ord=467 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSHRunIndirectRegClientCommand = std::int32_t(CBNT_WINAPI*)(HWND window, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnSHRunIndirectRegClientCommand, LoadError> ResolveSHRunIndirectRegClientCommand() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHRunIndirectRegClientCommand>(s_cache, ModuleName, "SHRunIndirectRegClientCommand");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHRunIndirectRegClientCommand(HWND window, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveSHRunIndirectRegClientCommand();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, contextValue);
}
/// @brief Dynamic wrapper for `SHSendMessageBroadcastA` (ord=432 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHSendMessageBroadcastA = std::intptr_t(CBNT_WINAPI*)(std::uint32_t uMsg, std::uintptr_t wParam, std::intptr_t lParam);
[[nodiscard]] inline std::expected<TFnSHSendMessageBroadcastA, LoadError> ResolveSHSendMessageBroadcastA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHSendMessageBroadcastA>(s_cache, ModuleName, "SHSendMessageBroadcastA");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeSHSendMessageBroadcastA(std::uint32_t uMsg, std::uintptr_t wParam, std::intptr_t lParam) noexcept
{
    const auto fn = ResolveSHSendMessageBroadcastA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uMsg, wParam, lParam);
}
/// @brief Dynamic wrapper for `SHSendMessageBroadcastW` (ord=433 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHSendMessageBroadcastW = std::intptr_t(CBNT_WINAPI*)(std::uint32_t uMsg, std::uintptr_t wParam, std::intptr_t lParam);
[[nodiscard]] inline std::expected<TFnSHSendMessageBroadcastW, LoadError> ResolveSHSendMessageBroadcastW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHSendMessageBroadcastW>(s_cache, ModuleName, "SHSendMessageBroadcastW");
}
[[nodiscard]] inline std::expected<std::intptr_t, LoadError> InvokeSHSendMessageBroadcastW(std::uint32_t uMsg, std::uintptr_t wParam, std::intptr_t lParam) noexcept
{
    const auto fn = ResolveSHSendMessageBroadcastW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uMsg, wParam, lParam);
}
/// @brief Dynamic wrapper for `SHSetThreadRef` (ord=828 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHSetThreadRef = std::int32_t(CBNT_WINAPI*)(void* punk);
[[nodiscard]] inline std::expected<TFnSHSetThreadRef, LoadError> ResolveSHSetThreadRef() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHSetThreadRef>(s_cache, ModuleName, "SHSetThreadRef");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHSetThreadRef(void* punk) noexcept
{
    const auto fn = ResolveSHSetThreadRef();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(punk);
}
/// @brief Dynamic wrapper for `SHSetValueA` (ord=829 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHSetValueA = std::int32_t(CBNT_WINAPI*)(HKEY hkey, const char* pszSubKey, const char* pszValue, std::uint32_t dwType, const void* pvData, std::uint32_t cbData);
[[nodiscard]] inline std::expected<TFnSHSetValueA, LoadError> ResolveSHSetValueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHSetValueA>(s_cache, ModuleName, "SHSetValueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHSetValueA(HKEY hkey, const char* pszSubKey, const char* pszValue, std::uint32_t dwType, const void* pvData, std::uint32_t cbData) noexcept
{
    const auto fn = ResolveSHSetValueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszSubKey, pszValue, dwType, pvData, cbData);
}
/// @brief Dynamic wrapper for `SHSetValueW` (ord=830 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnSHSetValueW = std::int32_t(CBNT_WINAPI*)(HKEY hkey, const wchar_t* pszSubKey, const wchar_t* pszValue, std::uint32_t dwType, const void* pvData, std::uint32_t cbData);
[[nodiscard]] inline std::expected<TFnSHSetValueW, LoadError> ResolveSHSetValueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHSetValueW>(s_cache, ModuleName, "SHSetValueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHSetValueW(HKEY hkey, const wchar_t* pszSubKey, const wchar_t* pszValue, std::uint32_t dwType, const void* pvData, std::uint32_t cbData) noexcept
{
    const auto fn = ResolveSHSetValueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkey, pszSubKey, pszValue, dwType, pvData, cbData);
}
/// @brief Dynamic wrapper for `SHSkipJunction` (ord=831 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHSkipJunction = std::int32_t(CBNT_WINAPI*)(void* pbc, const GUID* pclsid);
[[nodiscard]] inline std::expected<TFnSHSkipJunction, LoadError> ResolveSHSkipJunction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHSkipJunction>(s_cache, ModuleName, "SHSkipJunction");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHSkipJunction(void* pbc, const GUID* pclsid) noexcept
{
    const auto fn = ResolveSHSkipJunction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pbc, pclsid);
}
/// @brief Dynamic wrapper for `SHStrDupA` (ord=832 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHStrDupA = std::int32_t(CBNT_WINAPI*)(const char* psz, wchar_t** ppwsz);
[[nodiscard]] inline std::expected<TFnSHStrDupA, LoadError> ResolveSHStrDupA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHStrDupA>(s_cache, ModuleName, "SHStrDupA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHStrDupA(const char* psz, wchar_t** ppwsz) noexcept
{
    const auto fn = ResolveSHStrDupA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz, ppwsz);
}
/// @brief Dynamic wrapper for `SHStrDupW` (ord=833 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSHStrDupW = std::int32_t(CBNT_WINAPI*)(const wchar_t* psz, wchar_t** ppwsz);
[[nodiscard]] inline std::expected<TFnSHStrDupW, LoadError> ResolveSHStrDupW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHStrDupW>(s_cache, ModuleName, "SHStrDupW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHStrDupW(const wchar_t* psz, wchar_t** ppwsz) noexcept
{
    const auto fn = ResolveSHStrDupW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz, ppwsz);
}
/// @brief Dynamic wrapper for `SHStripMneumonicA` (ord=203 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHStripMneumonicA = char(CBNT_WINAPI*)(char* pszMenu);
[[nodiscard]] inline std::expected<TFnSHStripMneumonicA, LoadError> ResolveSHStripMneumonicA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHStripMneumonicA>(s_cache, ModuleName, "SHStripMneumonicA");
}
[[nodiscard]] inline std::expected<char, LoadError> InvokeSHStripMneumonicA(char* pszMenu) noexcept
{
    const auto fn = ResolveSHStripMneumonicA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszMenu);
}
/// @brief Dynamic wrapper for `SHStripMneumonicW` (ord=225 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHStripMneumonicW = wchar_t(CBNT_WINAPI*)(wchar_t* pszMenu);
[[nodiscard]] inline std::expected<TFnSHStripMneumonicW, LoadError> ResolveSHStripMneumonicW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHStripMneumonicW>(s_cache, ModuleName, "SHStripMneumonicW");
}
[[nodiscard]] inline std::expected<wchar_t, LoadError> InvokeSHStripMneumonicW(wchar_t* pszMenu) noexcept
{
    const auto fn = ResolveSHStripMneumonicW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszMenu);
}
/// @brief Dynamic wrapper for `SHUnicodeToAnsi` (ord=217 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHUnicodeToAnsi = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwszSrc, char* pszDst, std::int32_t cchBuf);
[[nodiscard]] inline std::expected<TFnSHUnicodeToAnsi, LoadError> ResolveSHUnicodeToAnsi() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHUnicodeToAnsi>(s_cache, ModuleName, "SHUnicodeToAnsi");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHUnicodeToAnsi(const wchar_t* pwszSrc, char* pszDst, std::int32_t cchBuf) noexcept
{
    const auto fn = ResolveSHUnicodeToAnsi();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszSrc, pszDst, cchBuf);
}
/// @brief Forwarded to shcore!SHUnicodeToAnsiCP (#151), exact x86_bytes=16 (Rule-0). (ord=218 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B | fwd=SHCORE.#151)
using TFnSHUnicodeToAnsiCP = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, const wchar_t* text, char* ansiBuffer, std::size_t size);
[[nodiscard]] inline std::expected<TFnSHUnicodeToAnsiCP, LoadError> ResolveSHUnicodeToAnsiCP() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHUnicodeToAnsiCP>(s_cache, ModuleName, "SHUnicodeToAnsiCP");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHUnicodeToAnsiCP(std::uint32_t flags, const wchar_t* text, char* ansiBuffer, std::size_t size) noexcept
{
    const auto fn = ResolveSHUnicodeToAnsiCP();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, text, ansiBuffer, size);
}
/// @brief Dynamic wrapper for `SHUnicodeToUnicode` (ord=346 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSHUnicodeToUnicode = std::int32_t(CBNT_WINAPI*)(const wchar_t* pwzSrc, wchar_t* pwzDst, std::int32_t cwchBuf);
[[nodiscard]] inline std::expected<TFnSHUnicodeToUnicode, LoadError> ResolveSHUnicodeToUnicode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHUnicodeToUnicode>(s_cache, ModuleName, "SHUnicodeToUnicode");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHUnicodeToUnicode(const wchar_t* pwzSrc, wchar_t* pwzDst, std::int32_t cwchBuf) noexcept
{
    const auto fn = ResolveSHUnicodeToUnicode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwzSrc, pwzDst, cwchBuf);
}
/// @brief Dynamic wrapper for `SHUnlockShared` (ord=9 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSHUnlockShared = std::int32_t(CBNT_WINAPI*)(void* pvData);
[[nodiscard]] inline std::expected<TFnSHUnlockShared, LoadError> ResolveSHUnlockShared() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSHUnlockShared>(s_cache, ModuleName, "SHUnlockShared");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSHUnlockShared(void* pvData) noexcept
{
    const auto fn = ResolveSHUnlockShared();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pvData);
}
/// @brief Official Win11 SDK um/shellapi.h variadic `LWSTDAPIV_(int) ShellMessageBoxA`. (ord=834 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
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
/// @brief Binary-audited `_ShellMessageBoxInternal` (__cdecl variadic, 6 fixed args + va_list -> _ShellMessageBoxImpl). (ord=835 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnShellMessageBoxInternal = std::int32_t(__cdecl*)(std::int32_t isAnsi, HINSTANCE appInst, HWND hwnd, const void* text, const void* title, std::uint32_t style, ...);
[[nodiscard]] inline std::expected<TFnShellMessageBoxInternal, LoadError> ResolveShellMessageBoxInternal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnShellMessageBoxInternal>(s_cache, ModuleName, "ShellMessageBoxInternal");
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeShellMessageBoxInternal(std::int32_t isAnsi, HINSTANCE appInst, HWND hwnd, const void* text, const void* title, std::uint32_t style, TArgs... extraArgs) noexcept
{
    const auto fn = ResolveShellMessageBoxInternal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(isAnsi, appInst, hwnd, text, title, style, extraArgs...);
}
/// @brief Official Win11 SDK um/shellapi.h variadic `LWSTDAPIV_(int) ShellMessageBoxW`. (ord=388 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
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
/// @brief Dynamic wrapper for `StrCSpnA` (ord=836 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrCSpnA = std::int32_t(CBNT_WINAPI*)(const char* pszStr, const char* pszSet);
[[nodiscard]] inline std::expected<TFnStrCSpnA, LoadError> ResolveStrCSpnA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCSpnA>(s_cache, ModuleName, "StrCSpnA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCSpnA(const char* pszStr, const char* pszSet) noexcept
{
    const auto fn = ResolveStrCSpnA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStr, pszSet);
}
/// @brief Dynamic wrapper for `StrCSpnIA` (ord=837 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrCSpnIA = std::int32_t(CBNT_WINAPI*)(const char* pszStr, const char* pszSet);
[[nodiscard]] inline std::expected<TFnStrCSpnIA, LoadError> ResolveStrCSpnIA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCSpnIA>(s_cache, ModuleName, "StrCSpnIA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCSpnIA(const char* pszStr, const char* pszSet) noexcept
{
    const auto fn = ResolveStrCSpnIA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStr, pszSet);
}
/// @brief Dynamic wrapper for `StrCSpnIW` (ord=838 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrCSpnIW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszStr, const wchar_t* pszSet);
[[nodiscard]] inline std::expected<TFnStrCSpnIW, LoadError> ResolveStrCSpnIW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCSpnIW>(s_cache, ModuleName, "StrCSpnIW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCSpnIW(const wchar_t* pszStr, const wchar_t* pszSet) noexcept
{
    const auto fn = ResolveStrCSpnIW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStr, pszSet);
}
/// @brief Dynamic wrapper for `StrCSpnW` (ord=839 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrCSpnW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszStr, const wchar_t* pszSet);
[[nodiscard]] inline std::expected<TFnStrCSpnW, LoadError> ResolveStrCSpnW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCSpnW>(s_cache, ModuleName, "StrCSpnW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCSpnW(const wchar_t* pszStr, const wchar_t* pszSet) noexcept
{
    const auto fn = ResolveStrCSpnW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStr, pszSet);
}
/// @brief Dynamic wrapper for `StrCatBuffA` (ord=840 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrCatBuffA = char*(CBNT_WINAPI*)(char* pszDest, const char* pszSrc, std::int32_t cchDestBuffSize);
[[nodiscard]] inline std::expected<TFnStrCatBuffA, LoadError> ResolveStrCatBuffA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCatBuffA>(s_cache, ModuleName, "StrCatBuffA");
}
[[nodiscard]] inline std::expected<char*, LoadError> InvokeStrCatBuffA(char* pszDest, const char* pszSrc, std::int32_t cchDestBuffSize) noexcept
{
    const auto fn = ResolveStrCatBuffA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDest, pszSrc, cchDestBuffSize);
}
/// @brief Dynamic wrapper for `StrCatBuffW` (ord=841 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrCatBuffW = wchar_t*(CBNT_WINAPI*)(wchar_t* pszDest, const wchar_t* pszSrc, std::int32_t cchDestBuffSize);
[[nodiscard]] inline std::expected<TFnStrCatBuffW, LoadError> ResolveStrCatBuffW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCatBuffW>(s_cache, ModuleName, "StrCatBuffW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeStrCatBuffW(wchar_t* pszDest, const wchar_t* pszSrc, std::int32_t cchDestBuffSize) noexcept
{
    const auto fn = ResolveStrCatBuffW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDest, pszSrc, cchDestBuffSize);
}
/// @brief Dynamic wrapper for `StrCatChainW` (ord=842 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStrCatChainW = std::uint32_t(CBNT_WINAPI*)(wchar_t* pszDst, std::uint32_t cchDst, std::uint32_t ichAt, const wchar_t* pszSrc);
[[nodiscard]] inline std::expected<TFnStrCatChainW, LoadError> ResolveStrCatChainW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCatChainW>(s_cache, ModuleName, "StrCatChainW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeStrCatChainW(wchar_t* pszDst, std::uint32_t cchDst, std::uint32_t ichAt, const wchar_t* pszSrc) noexcept
{
    const auto fn = ResolveStrCatChainW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDst, cchDst, ichAt, pszSrc);
}
/// @brief Dynamic wrapper for `StrCatW` (ord=843 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrCatW = wchar_t*(CBNT_WINAPI*)(wchar_t* psz1, const wchar_t* psz2);
[[nodiscard]] inline std::expected<TFnStrCatW, LoadError> ResolveStrCatW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCatW>(s_cache, ModuleName, "StrCatW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeStrCatW(wchar_t* psz1, const wchar_t* psz2) noexcept
{
    const auto fn = ResolveStrCatW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz1, psz2);
}
/// @brief Dynamic wrapper for `StrChrA` (ord=844 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `StrChrIA` (ord=845 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `StrChrIW` (ord=846 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `StrChrNIW` (ord=847 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrChrNIW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszStart, wchar_t wMatch, std::uint32_t cchMax);
[[nodiscard]] inline std::expected<TFnStrChrNIW, LoadError> ResolveStrChrNIW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrChrNIW>(s_cache, ModuleName, "StrChrNIW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeStrChrNIW(const wchar_t* pszStart, wchar_t wMatch, std::uint32_t cchMax) noexcept
{
    const auto fn = ResolveStrChrNIW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStart, wMatch, cchMax);
}
/// @brief Dynamic wrapper for `StrChrNW` (ord=848 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrChrNW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszStart, wchar_t wMatch, std::uint32_t cchMax);
[[nodiscard]] inline std::expected<TFnStrChrNW, LoadError> ResolveStrChrNW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrChrNW>(s_cache, ModuleName, "StrChrNW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeStrChrNW(const wchar_t* pszStart, wchar_t wMatch, std::uint32_t cchMax) noexcept
{
    const auto fn = ResolveStrChrNW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStart, wMatch, cchMax);
}
/// @brief Dynamic wrapper for `StrChrW` (ord=849 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `StrCmpCA` (ord=155 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrCmpCA = std::int32_t(CBNT_WINAPI*)(const char* pszStr1, const char* pszStr2);
[[nodiscard]] inline std::expected<TFnStrCmpCA, LoadError> ResolveStrCmpCA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCmpCA>(s_cache, ModuleName, "StrCmpCA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCmpCA(const char* pszStr1, const char* pszStr2) noexcept
{
    const auto fn = ResolveStrCmpCA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStr1, pszStr2);
}
/// @brief Dynamic wrapper for `StrCmpCW` (ord=156 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrCmpCW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszStr1, const wchar_t* pszStr2);
[[nodiscard]] inline std::expected<TFnStrCmpCW, LoadError> ResolveStrCmpCW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCmpCW>(s_cache, ModuleName, "StrCmpCW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCmpCW(const wchar_t* pszStr1, const wchar_t* pszStr2) noexcept
{
    const auto fn = ResolveStrCmpCW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStr1, pszStr2);
}
/// @brief Dynamic wrapper for `StrCmpICA` (ord=157 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrCmpICA = std::int32_t(CBNT_WINAPI*)(const char* pszStr1, const char* pszStr2);
[[nodiscard]] inline std::expected<TFnStrCmpICA, LoadError> ResolveStrCmpICA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCmpICA>(s_cache, ModuleName, "StrCmpICA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCmpICA(const char* pszStr1, const char* pszStr2) noexcept
{
    const auto fn = ResolveStrCmpICA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStr1, pszStr2);
}
/// @brief Dynamic wrapper for `StrCmpICW` (ord=158 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrCmpICW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszStr1, const wchar_t* pszStr2);
[[nodiscard]] inline std::expected<TFnStrCmpICW, LoadError> ResolveStrCmpICW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCmpICW>(s_cache, ModuleName, "StrCmpICW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCmpICW(const wchar_t* pszStr1, const wchar_t* pszStr2) noexcept
{
    const auto fn = ResolveStrCmpICW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStr1, pszStr2);
}
/// @brief Dynamic wrapper for `StrCmpIW` (ord=850 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrCmpIW = std::int32_t(CBNT_WINAPI*)(const wchar_t* psz1, const wchar_t* psz2);
[[nodiscard]] inline std::expected<TFnStrCmpIW, LoadError> ResolveStrCmpIW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCmpIW>(s_cache, ModuleName, "StrCmpIW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCmpIW(const wchar_t* psz1, const wchar_t* psz2) noexcept
{
    const auto fn = ResolveStrCmpIW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz1, psz2);
}
/// @brief Dynamic wrapper for `StrCmpLogicalW` (ord=851 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrCmpLogicalW = std::int32_t(CBNT_WINAPI*)(const wchar_t* psz1, const wchar_t* psz2);
[[nodiscard]] inline std::expected<TFnStrCmpLogicalW, LoadError> ResolveStrCmpLogicalW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCmpLogicalW>(s_cache, ModuleName, "StrCmpLogicalW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCmpLogicalW(const wchar_t* psz1, const wchar_t* psz2) noexcept
{
    const auto fn = ResolveStrCmpLogicalW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz1, psz2);
}
/// @brief Dynamic wrapper for `StrCmpNA` (ord=852 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `StrCmpNCA` (ord=151 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrCmpNCA = std::int32_t(CBNT_WINAPI*)(const char* pszStr1, const char* pszStr2, std::int32_t nChar);
[[nodiscard]] inline std::expected<TFnStrCmpNCA, LoadError> ResolveStrCmpNCA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCmpNCA>(s_cache, ModuleName, "StrCmpNCA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCmpNCA(const char* pszStr1, const char* pszStr2, std::int32_t nChar) noexcept
{
    const auto fn = ResolveStrCmpNCA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStr1, pszStr2, nChar);
}
/// @brief Dynamic wrapper for `StrCmpNCW` (ord=152 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrCmpNCW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszStr1, const wchar_t* pszStr2, std::int32_t nChar);
[[nodiscard]] inline std::expected<TFnStrCmpNCW, LoadError> ResolveStrCmpNCW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCmpNCW>(s_cache, ModuleName, "StrCmpNCW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCmpNCW(const wchar_t* pszStr1, const wchar_t* pszStr2, std::int32_t nChar) noexcept
{
    const auto fn = ResolveStrCmpNCW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStr1, pszStr2, nChar);
}
/// @brief Dynamic wrapper for `StrCmpNIA` (ord=853 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `StrCmpNICA` (ord=153 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrCmpNICA = std::int32_t(CBNT_WINAPI*)(const char* pszStr1, const char* pszStr2, std::int32_t nChar);
[[nodiscard]] inline std::expected<TFnStrCmpNICA, LoadError> ResolveStrCmpNICA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCmpNICA>(s_cache, ModuleName, "StrCmpNICA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCmpNICA(const char* pszStr1, const char* pszStr2, std::int32_t nChar) noexcept
{
    const auto fn = ResolveStrCmpNICA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStr1, pszStr2, nChar);
}
/// @brief Dynamic wrapper for `StrCmpNICW` (ord=154 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrCmpNICW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszStr1, const wchar_t* pszStr2, std::int32_t nChar);
[[nodiscard]] inline std::expected<TFnStrCmpNICW, LoadError> ResolveStrCmpNICW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCmpNICW>(s_cache, ModuleName, "StrCmpNICW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCmpNICW(const wchar_t* pszStr1, const wchar_t* pszStr2, std::int32_t nChar) noexcept
{
    const auto fn = ResolveStrCmpNICW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszStr1, pszStr2, nChar);
}
/// @brief Dynamic wrapper for `StrCmpNIW` (ord=854 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `StrCmpNW` (ord=855 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `StrCmpW` (ord=856 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrCmpW = std::int32_t(CBNT_WINAPI*)(const wchar_t* psz1, const wchar_t* psz2);
[[nodiscard]] inline std::expected<TFnStrCmpW, LoadError> ResolveStrCmpW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCmpW>(s_cache, ModuleName, "StrCmpW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrCmpW(const wchar_t* psz1, const wchar_t* psz2) noexcept
{
    const auto fn = ResolveStrCmpW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz1, psz2);
}
/// @brief Dynamic wrapper for `StrCpyNW` (ord=857 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrCpyNW = wchar_t*(CBNT_WINAPI*)(wchar_t* pszDst, const wchar_t* pszSrc, std::int32_t cchMax);
[[nodiscard]] inline std::expected<TFnStrCpyNW, LoadError> ResolveStrCpyNW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCpyNW>(s_cache, ModuleName, "StrCpyNW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeStrCpyNW(wchar_t* pszDst, const wchar_t* pszSrc, std::int32_t cchMax) noexcept
{
    const auto fn = ResolveStrCpyNW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDst, pszSrc, cchMax);
}
/// @brief Dynamic wrapper for `StrCpyW` (ord=858 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrCpyW = wchar_t*(CBNT_WINAPI*)(wchar_t* psz1, const wchar_t* psz2);
[[nodiscard]] inline std::expected<TFnStrCpyW, LoadError> ResolveStrCpyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrCpyW>(s_cache, ModuleName, "StrCpyW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeStrCpyW(wchar_t* psz1, const wchar_t* psz2) noexcept
{
    const auto fn = ResolveStrCpyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz1, psz2);
}
/// @brief Dynamic wrapper for `StrDupA` (ord=859 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnStrDupA = char*(CBNT_WINAPI*)(const char* pszSrch);
[[nodiscard]] inline std::expected<TFnStrDupA, LoadError> ResolveStrDupA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrDupA>(s_cache, ModuleName, "StrDupA");
}
[[nodiscard]] inline std::expected<char*, LoadError> InvokeStrDupA(const char* pszSrch) noexcept
{
    const auto fn = ResolveStrDupA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSrch);
}
/// @brief Dynamic wrapper for `StrDupW` (ord=860 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnStrDupW = wchar_t*(CBNT_WINAPI*)(const wchar_t* pszSrch);
[[nodiscard]] inline std::expected<TFnStrDupW, LoadError> ResolveStrDupW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrDupW>(s_cache, ModuleName, "StrDupW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeStrDupW(const wchar_t* pszSrch) noexcept
{
    const auto fn = ResolveStrDupW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSrch);
}
/// @brief Dynamic wrapper for `StrFormatByteSize64A` (ord=861 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStrFormatByteSize64A = char*(CBNT_WINAPI*)(std::int64_t qdw, char* pszBuf, std::uint32_t cchBuf);
[[nodiscard]] inline std::expected<TFnStrFormatByteSize64A, LoadError> ResolveStrFormatByteSize64A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrFormatByteSize64A>(s_cache, ModuleName, "StrFormatByteSize64A");
}
[[nodiscard]] inline std::expected<char*, LoadError> InvokeStrFormatByteSize64A(std::int64_t qdw, char* pszBuf, std::uint32_t cchBuf) noexcept
{
    const auto fn = ResolveStrFormatByteSize64A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(qdw, pszBuf, cchBuf);
}
/// @brief Dynamic wrapper for `StrFormatByteSizeA` (ord=862 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrFormatByteSizeA = char*(CBNT_WINAPI*)(std::uint32_t dw, char* pszBuf, std::uint32_t cchBuf);
[[nodiscard]] inline std::expected<TFnStrFormatByteSizeA, LoadError> ResolveStrFormatByteSizeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrFormatByteSizeA>(s_cache, ModuleName, "StrFormatByteSizeA");
}
[[nodiscard]] inline std::expected<char*, LoadError> InvokeStrFormatByteSizeA(std::uint32_t dw, char* pszBuf, std::uint32_t cchBuf) noexcept
{
    const auto fn = ResolveStrFormatByteSizeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dw, pszBuf, cchBuf);
}
/// @brief Dynamic wrapper for `StrFormatByteSizeEx` (ord=863 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnStrFormatByteSizeEx = std::int32_t(CBNT_WINAPI*)(std::uint64_t ull, std::uint32_t flags, wchar_t* pszBuf, std::uint32_t cchBuf);
[[nodiscard]] inline std::expected<TFnStrFormatByteSizeEx, LoadError> ResolveStrFormatByteSizeEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrFormatByteSizeEx>(s_cache, ModuleName, "StrFormatByteSizeEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrFormatByteSizeEx(std::uint64_t ull, std::uint32_t flags, wchar_t* pszBuf, std::uint32_t cchBuf) noexcept
{
    const auto fn = ResolveStrFormatByteSizeEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ull, flags, pszBuf, cchBuf);
}
/// @brief Dynamic wrapper for `StrFormatByteSizeW` (ord=864 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStrFormatByteSizeW = wchar_t*(CBNT_WINAPI*)(std::int64_t qdw, wchar_t* pszBuf, std::uint32_t cchBuf);
[[nodiscard]] inline std::expected<TFnStrFormatByteSizeW, LoadError> ResolveStrFormatByteSizeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrFormatByteSizeW>(s_cache, ModuleName, "StrFormatByteSizeW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeStrFormatByteSizeW(std::int64_t qdw, wchar_t* pszBuf, std::uint32_t cchBuf) noexcept
{
    const auto fn = ResolveStrFormatByteSizeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(qdw, pszBuf, cchBuf);
}
/// @brief Dynamic wrapper for `StrFormatKBSizeA` (ord=865 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStrFormatKBSizeA = char*(CBNT_WINAPI*)(std::int64_t qdw, char* pszBuf, std::uint32_t cchBuf);
[[nodiscard]] inline std::expected<TFnStrFormatKBSizeA, LoadError> ResolveStrFormatKBSizeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrFormatKBSizeA>(s_cache, ModuleName, "StrFormatKBSizeA");
}
[[nodiscard]] inline std::expected<char*, LoadError> InvokeStrFormatKBSizeA(std::int64_t qdw, char* pszBuf, std::uint32_t cchBuf) noexcept
{
    const auto fn = ResolveStrFormatKBSizeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(qdw, pszBuf, cchBuf);
}
/// @brief Dynamic wrapper for `StrFormatKBSizeW` (ord=866 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStrFormatKBSizeW = wchar_t*(CBNT_WINAPI*)(std::int64_t qdw, wchar_t* pszBuf, std::uint32_t cchBuf);
[[nodiscard]] inline std::expected<TFnStrFormatKBSizeW, LoadError> ResolveStrFormatKBSizeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrFormatKBSizeW>(s_cache, ModuleName, "StrFormatKBSizeW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeStrFormatKBSizeW(std::int64_t qdw, wchar_t* pszBuf, std::uint32_t cchBuf) noexcept
{
    const auto fn = ResolveStrFormatKBSizeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(qdw, pszBuf, cchBuf);
}
/// @brief Dynamic wrapper for `StrFromTimeIntervalA` (ord=867 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStrFromTimeIntervalA = std::int32_t(CBNT_WINAPI*)(char* pszOut, std::uint32_t cchMax, std::uint32_t dwTimeMS, std::int32_t digits);
[[nodiscard]] inline std::expected<TFnStrFromTimeIntervalA, LoadError> ResolveStrFromTimeIntervalA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrFromTimeIntervalA>(s_cache, ModuleName, "StrFromTimeIntervalA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrFromTimeIntervalA(char* pszOut, std::uint32_t cchMax, std::uint32_t dwTimeMS, std::int32_t digits) noexcept
{
    const auto fn = ResolveStrFromTimeIntervalA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszOut, cchMax, dwTimeMS, digits);
}
/// @brief Dynamic wrapper for `StrFromTimeIntervalW` (ord=868 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStrFromTimeIntervalW = std::int32_t(CBNT_WINAPI*)(wchar_t* pszOut, std::uint32_t cchMax, std::uint32_t dwTimeMS, std::int32_t digits);
[[nodiscard]] inline std::expected<TFnStrFromTimeIntervalW, LoadError> ResolveStrFromTimeIntervalW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrFromTimeIntervalW>(s_cache, ModuleName, "StrFromTimeIntervalW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrFromTimeIntervalW(wchar_t* pszOut, std::uint32_t cchMax, std::uint32_t dwTimeMS, std::int32_t digits) noexcept
{
    const auto fn = ResolveStrFromTimeIntervalW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszOut, cchMax, dwTimeMS, digits);
}
/// @brief Dynamic wrapper for `StrIsIntlEqualA` (ord=869 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStrIsIntlEqualA = std::int32_t(CBNT_WINAPI*)(std::int32_t fCaseSens, const char* pszString1, const char* pszString2, std::int32_t nChar);
[[nodiscard]] inline std::expected<TFnStrIsIntlEqualA, LoadError> ResolveStrIsIntlEqualA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrIsIntlEqualA>(s_cache, ModuleName, "StrIsIntlEqualA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrIsIntlEqualA(std::int32_t fCaseSens, const char* pszString1, const char* pszString2, std::int32_t nChar) noexcept
{
    const auto fn = ResolveStrIsIntlEqualA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fCaseSens, pszString1, pszString2, nChar);
}
/// @brief Dynamic wrapper for `StrIsIntlEqualW` (ord=870 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStrIsIntlEqualW = std::int32_t(CBNT_WINAPI*)(std::int32_t fCaseSens, const wchar_t* pszString1, const wchar_t* pszString2, std::int32_t nChar);
[[nodiscard]] inline std::expected<TFnStrIsIntlEqualW, LoadError> ResolveStrIsIntlEqualW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrIsIntlEqualW>(s_cache, ModuleName, "StrIsIntlEqualW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrIsIntlEqualW(std::int32_t fCaseSens, const wchar_t* pszString1, const wchar_t* pszString2, std::int32_t nChar) noexcept
{
    const auto fn = ResolveStrIsIntlEqualW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fCaseSens, pszString1, pszString2, nChar);
}
/// @brief Dynamic wrapper for `StrNCatA` (ord=871 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrNCatA = char*(CBNT_WINAPI*)(char* psz1, const char* psz2, std::int32_t cchMax);
[[nodiscard]] inline std::expected<TFnStrNCatA, LoadError> ResolveStrNCatA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrNCatA>(s_cache, ModuleName, "StrNCatA");
}
[[nodiscard]] inline std::expected<char*, LoadError> InvokeStrNCatA(char* psz1, const char* psz2, std::int32_t cchMax) noexcept
{
    const auto fn = ResolveStrNCatA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz1, psz2, cchMax);
}
/// @brief Dynamic wrapper for `StrNCatW` (ord=872 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrNCatW = wchar_t*(CBNT_WINAPI*)(wchar_t* psz1, const wchar_t* psz2, std::int32_t cchMax);
[[nodiscard]] inline std::expected<TFnStrNCatW, LoadError> ResolveStrNCatW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrNCatW>(s_cache, ModuleName, "StrNCatW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeStrNCatW(wchar_t* psz1, const wchar_t* psz2, std::int32_t cchMax) noexcept
{
    const auto fn = ResolveStrNCatW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz1, psz2, cchMax);
}
/// @brief Dynamic wrapper for `StrPBrkA` (ord=873 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrPBrkA = const char*(CBNT_WINAPI*)(const char* psz, const char* pszSet);
[[nodiscard]] inline std::expected<TFnStrPBrkA, LoadError> ResolveStrPBrkA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrPBrkA>(s_cache, ModuleName, "StrPBrkA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeStrPBrkA(const char* psz, const char* pszSet) noexcept
{
    const auto fn = ResolveStrPBrkA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz, pszSet);
}
/// @brief Dynamic wrapper for `StrPBrkW` (ord=874 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrPBrkW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* psz, const wchar_t* pszSet);
[[nodiscard]] inline std::expected<TFnStrPBrkW, LoadError> ResolveStrPBrkW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrPBrkW>(s_cache, ModuleName, "StrPBrkW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeStrPBrkW(const wchar_t* psz, const wchar_t* pszSet) noexcept
{
    const auto fn = ResolveStrPBrkW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz, pszSet);
}
/// @brief Dynamic wrapper for `StrRChrA` (ord=875 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `StrRChrIA` (ord=876 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `StrRChrIW` (ord=877 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `StrRChrW` (ord=878 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `StrRStrIA` (ord=879 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `StrRStrIW` (ord=880 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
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
/// @brief Dynamic wrapper for `StrRetToBSTR` (ord=881 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrRetToBSTR = std::int32_t(CBNT_WINAPI*)(void* pstr, const void* pidl, void* pbstr);
[[nodiscard]] inline std::expected<TFnStrRetToBSTR, LoadError> ResolveStrRetToBSTR() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrRetToBSTR>(s_cache, ModuleName, "StrRetToBSTR");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrRetToBSTR(void* pstr, const void* pidl, void* pbstr) noexcept
{
    const auto fn = ResolveStrRetToBSTR();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstr, pidl, pbstr);
}
/// @brief Dynamic wrapper for `StrRetToBufA` (ord=882 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStrRetToBufA = std::int32_t(CBNT_WINAPI*)(void* pstr, const void* pidl, char* pszBuf, std::uint32_t cchBuf);
[[nodiscard]] inline std::expected<TFnStrRetToBufA, LoadError> ResolveStrRetToBufA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrRetToBufA>(s_cache, ModuleName, "StrRetToBufA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrRetToBufA(void* pstr, const void* pidl, char* pszBuf, std::uint32_t cchBuf) noexcept
{
    const auto fn = ResolveStrRetToBufA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstr, pidl, pszBuf, cchBuf);
}
/// @brief Dynamic wrapper for `StrRetToBufW` (ord=883 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnStrRetToBufW = std::int32_t(CBNT_WINAPI*)(void* pstr, const void* pidl, wchar_t* pszBuf, std::uint32_t cchBuf);
[[nodiscard]] inline std::expected<TFnStrRetToBufW, LoadError> ResolveStrRetToBufW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrRetToBufW>(s_cache, ModuleName, "StrRetToBufW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrRetToBufW(void* pstr, const void* pidl, wchar_t* pszBuf, std::uint32_t cchBuf) noexcept
{
    const auto fn = ResolveStrRetToBufW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstr, pidl, pszBuf, cchBuf);
}
/// @brief Dynamic wrapper for `StrRetToStrA` (ord=884 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrRetToStrA = std::int32_t(CBNT_WINAPI*)(void* pstr, const void* pidl, void* ppsz);
[[nodiscard]] inline std::expected<TFnStrRetToStrA, LoadError> ResolveStrRetToStrA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrRetToStrA>(s_cache, ModuleName, "StrRetToStrA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrRetToStrA(void* pstr, const void* pidl, void* ppsz) noexcept
{
    const auto fn = ResolveStrRetToStrA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstr, pidl, ppsz);
}
/// @brief Dynamic wrapper for `StrRetToStrW` (ord=885 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrRetToStrW = std::int32_t(CBNT_WINAPI*)(void* pstr, const void* pidl, wchar_t** ppsz);
[[nodiscard]] inline std::expected<TFnStrRetToStrW, LoadError> ResolveStrRetToStrW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrRetToStrW>(s_cache, ModuleName, "StrRetToStrW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrRetToStrW(void* pstr, const void* pidl, wchar_t** ppsz) noexcept
{
    const auto fn = ResolveStrRetToStrW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstr, pidl, ppsz);
}
/// @brief Dynamic wrapper for `StrSpnA` (ord=886 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrSpnA = std::int32_t(CBNT_WINAPI*)(const char* psz, const char* pszSet);
[[nodiscard]] inline std::expected<TFnStrSpnA, LoadError> ResolveStrSpnA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrSpnA>(s_cache, ModuleName, "StrSpnA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrSpnA(const char* psz, const char* pszSet) noexcept
{
    const auto fn = ResolveStrSpnA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz, pszSet);
}
/// @brief Dynamic wrapper for `StrSpnW` (ord=887 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrSpnW = std::int32_t(CBNT_WINAPI*)(const wchar_t* psz, const wchar_t* pszSet);
[[nodiscard]] inline std::expected<TFnStrSpnW, LoadError> ResolveStrSpnW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrSpnW>(s_cache, ModuleName, "StrSpnW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrSpnW(const wchar_t* psz, const wchar_t* pszSet) noexcept
{
    const auto fn = ResolveStrSpnW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz, pszSet);
}
/// @brief Dynamic wrapper for `StrStrA` (ord=888 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `StrStrIA` (ord=889 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `StrStrIW` (ord=890 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `StrStrNIW` (ord=891 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrStrNIW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszFirst, const wchar_t* pszSrch, std::uint32_t cchMax);
[[nodiscard]] inline std::expected<TFnStrStrNIW, LoadError> ResolveStrStrNIW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrStrNIW>(s_cache, ModuleName, "StrStrNIW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeStrStrNIW(const wchar_t* pszFirst, const wchar_t* pszSrch, std::uint32_t cchMax) noexcept
{
    const auto fn = ResolveStrStrNIW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFirst, pszSrch, cchMax);
}
/// @brief Dynamic wrapper for `StrStrNW` (ord=892 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrStrNW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszFirst, const wchar_t* pszSrch, std::uint32_t cchMax);
[[nodiscard]] inline std::expected<TFnStrStrNW, LoadError> ResolveStrStrNW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrStrNW>(s_cache, ModuleName, "StrStrNW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeStrStrNW(const wchar_t* pszFirst, const wchar_t* pszSrch, std::uint32_t cchMax) noexcept
{
    const auto fn = ResolveStrStrNW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFirst, pszSrch, cchMax);
}
/// @brief Dynamic wrapper for `StrStrW` (ord=893 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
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
/// @brief Dynamic wrapper for `StrToInt64ExA` (ord=894 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrToInt64ExA = std::int32_t(CBNT_WINAPI*)(const char* pszString, std::uint32_t dwFlags, std::int64_t* pllRet);
[[nodiscard]] inline std::expected<TFnStrToInt64ExA, LoadError> ResolveStrToInt64ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrToInt64ExA>(s_cache, ModuleName, "StrToInt64ExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrToInt64ExA(const char* pszString, std::uint32_t dwFlags, std::int64_t* pllRet) noexcept
{
    const auto fn = ResolveStrToInt64ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszString, dwFlags, pllRet);
}
/// @brief Dynamic wrapper for `StrToInt64ExW` (ord=895 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrToInt64ExW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszString, std::uint32_t dwFlags, std::int64_t* pllRet);
[[nodiscard]] inline std::expected<TFnStrToInt64ExW, LoadError> ResolveStrToInt64ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrToInt64ExW>(s_cache, ModuleName, "StrToInt64ExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrToInt64ExW(const wchar_t* pszString, std::uint32_t dwFlags, std::int64_t* pllRet) noexcept
{
    const auto fn = ResolveStrToInt64ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszString, dwFlags, pllRet);
}
/// @brief Dynamic wrapper for `StrToIntA` (ord=896 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnStrToIntA = std::int32_t(CBNT_WINAPI*)(const char* pszSrc);
[[nodiscard]] inline std::expected<TFnStrToIntA, LoadError> ResolveStrToIntA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrToIntA>(s_cache, ModuleName, "StrToIntA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrToIntA(const char* pszSrc) noexcept
{
    const auto fn = ResolveStrToIntA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSrc);
}
/// @brief Dynamic wrapper for `StrToIntExA` (ord=897 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrToIntExA = std::int32_t(CBNT_WINAPI*)(const char* pszString, std::uint32_t dwFlags, std::int32_t* piRet);
[[nodiscard]] inline std::expected<TFnStrToIntExA, LoadError> ResolveStrToIntExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrToIntExA>(s_cache, ModuleName, "StrToIntExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrToIntExA(const char* pszString, std::uint32_t dwFlags, std::int32_t* piRet) noexcept
{
    const auto fn = ResolveStrToIntExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszString, dwFlags, piRet);
}
/// @brief Dynamic wrapper for `StrToIntExW` (ord=898 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnStrToIntExW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszString, std::uint32_t dwFlags, std::int32_t* piRet);
[[nodiscard]] inline std::expected<TFnStrToIntExW, LoadError> ResolveStrToIntExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrToIntExW>(s_cache, ModuleName, "StrToIntExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrToIntExW(const wchar_t* pszString, std::uint32_t dwFlags, std::int32_t* piRet) noexcept
{
    const auto fn = ResolveStrToIntExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszString, dwFlags, piRet);
}
/// @brief Dynamic wrapper for `StrToIntW` (ord=899 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnStrToIntW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszSrc);
[[nodiscard]] inline std::expected<TFnStrToIntW, LoadError> ResolveStrToIntW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrToIntW>(s_cache, ModuleName, "StrToIntW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrToIntW(const wchar_t* pszSrc) noexcept
{
    const auto fn = ResolveStrToIntW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszSrc);
}
/// @brief Dynamic wrapper for `StrTrimA` (ord=900 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrTrimA = std::int32_t(CBNT_WINAPI*)(char* psz, const char* pszTrimChars);
[[nodiscard]] inline std::expected<TFnStrTrimA, LoadError> ResolveStrTrimA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrTrimA>(s_cache, ModuleName, "StrTrimA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrTrimA(char* psz, const char* pszTrimChars) noexcept
{
    const auto fn = ResolveStrTrimA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz, pszTrimChars);
}
/// @brief Dynamic wrapper for `StrTrimW` (ord=901 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnStrTrimW = std::int32_t(CBNT_WINAPI*)(wchar_t* psz, const wchar_t* pszTrimChars);
[[nodiscard]] inline std::expected<TFnStrTrimW, LoadError> ResolveStrTrimW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnStrTrimW>(s_cache, ModuleName, "StrTrimW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeStrTrimW(wchar_t* psz, const wchar_t* pszTrimChars) noexcept
{
    const auto fn = ResolveStrTrimW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz, pszTrimChars);
}
/// @brief Dynamic wrapper for `UrlApplySchemeA` (ord=902 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnUrlApplySchemeA = std::int32_t(CBNT_WINAPI*)(const char* pszIn, char* pszOut, std::uint32_t* pcchOut, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnUrlApplySchemeA, LoadError> ResolveUrlApplySchemeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlApplySchemeA>(s_cache, ModuleName, "UrlApplySchemeA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlApplySchemeA(const char* pszIn, char* pszOut, std::uint32_t* pcchOut, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveUrlApplySchemeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIn, pszOut, pcchOut, dwFlags);
}
/// @brief Dynamic wrapper for `UrlApplySchemeW` (ord=903 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnUrlApplySchemeW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszIn, wchar_t* pszOut, std::uint32_t* pcchOut, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnUrlApplySchemeW, LoadError> ResolveUrlApplySchemeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlApplySchemeW>(s_cache, ModuleName, "UrlApplySchemeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlApplySchemeW(const wchar_t* pszIn, wchar_t* pszOut, std::uint32_t* pcchOut, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveUrlApplySchemeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIn, pszOut, pcchOut, dwFlags);
}
/// @brief Dynamic wrapper for `UrlCanonicalizeA` (ord=904 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnUrlCanonicalizeA = std::int32_t(CBNT_WINAPI*)(const char* pszUrl, char* pszCanonicalized, std::uint32_t* pcchCanonicalized, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnUrlCanonicalizeA, LoadError> ResolveUrlCanonicalizeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlCanonicalizeA>(s_cache, ModuleName, "UrlCanonicalizeA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlCanonicalizeA(const char* pszUrl, char* pszCanonicalized, std::uint32_t* pcchCanonicalized, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveUrlCanonicalizeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszUrl, pszCanonicalized, pcchCanonicalized, dwFlags);
}
/// @brief Dynamic wrapper for `UrlCanonicalizeW` (ord=905 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnUrlCanonicalizeW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszUrl, wchar_t* pszCanonicalized, std::uint32_t* pcchCanonicalized, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnUrlCanonicalizeW, LoadError> ResolveUrlCanonicalizeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlCanonicalizeW>(s_cache, ModuleName, "UrlCanonicalizeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlCanonicalizeW(const wchar_t* pszUrl, wchar_t* pszCanonicalized, std::uint32_t* pcchCanonicalized, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveUrlCanonicalizeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszUrl, pszCanonicalized, pcchCanonicalized, dwFlags);
}
/// @brief Dynamic wrapper for `UrlCombineA` (ord=906 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnUrlCombineA = std::int32_t(CBNT_WINAPI*)(const char* pszBase, const char* pszRelative, char* pszCombined, std::uint32_t* pcchCombined, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnUrlCombineA, LoadError> ResolveUrlCombineA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlCombineA>(s_cache, ModuleName, "UrlCombineA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlCombineA(const char* pszBase, const char* pszRelative, char* pszCombined, std::uint32_t* pcchCombined, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveUrlCombineA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszBase, pszRelative, pszCombined, pcchCombined, dwFlags);
}
/// @brief Dynamic wrapper for `UrlCombineW` (ord=907 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnUrlCombineW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszBase, const wchar_t* pszRelative, wchar_t* pszCombined, std::uint32_t* pcchCombined, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnUrlCombineW, LoadError> ResolveUrlCombineW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlCombineW>(s_cache, ModuleName, "UrlCombineW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlCombineW(const wchar_t* pszBase, const wchar_t* pszRelative, wchar_t* pszCombined, std::uint32_t* pcchCombined, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveUrlCombineW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszBase, pszRelative, pszCombined, pcchCombined, dwFlags);
}
/// @brief Dynamic wrapper for `UrlCompareA` (ord=908 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnUrlCompareA = std::int32_t(CBNT_WINAPI*)(const char* psz1, const char* psz2, std::int32_t fIgnoreSlash);
[[nodiscard]] inline std::expected<TFnUrlCompareA, LoadError> ResolveUrlCompareA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlCompareA>(s_cache, ModuleName, "UrlCompareA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlCompareA(const char* psz1, const char* psz2, std::int32_t fIgnoreSlash) noexcept
{
    const auto fn = ResolveUrlCompareA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz1, psz2, fIgnoreSlash);
}
/// @brief Dynamic wrapper for `UrlCompareW` (ord=909 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnUrlCompareW = std::int32_t(CBNT_WINAPI*)(const wchar_t* psz1, const wchar_t* psz2, std::int32_t fIgnoreSlash);
[[nodiscard]] inline std::expected<TFnUrlCompareW, LoadError> ResolveUrlCompareW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlCompareW>(s_cache, ModuleName, "UrlCompareW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlCompareW(const wchar_t* psz1, const wchar_t* psz2, std::int32_t fIgnoreSlash) noexcept
{
    const auto fn = ResolveUrlCompareW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psz1, psz2, fIgnoreSlash);
}
/// @brief Dynamic wrapper for `UrlCreateFromPathA` (ord=910 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnUrlCreateFromPathA = std::int32_t(CBNT_WINAPI*)(const char* pszPath, char* pszUrl, std::uint32_t* pcchUrl, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnUrlCreateFromPathA, LoadError> ResolveUrlCreateFromPathA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlCreateFromPathA>(s_cache, ModuleName, "UrlCreateFromPathA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlCreateFromPathA(const char* pszPath, char* pszUrl, std::uint32_t* pcchUrl, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveUrlCreateFromPathA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszUrl, pcchUrl, dwFlags);
}
/// @brief Dynamic wrapper for `UrlCreateFromPathW` (ord=911 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnUrlCreateFromPathW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszPath, wchar_t* pszUrl, std::uint32_t* pcchUrl, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnUrlCreateFromPathW, LoadError> ResolveUrlCreateFromPathW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlCreateFromPathW>(s_cache, ModuleName, "UrlCreateFromPathW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlCreateFromPathW(const wchar_t* pszPath, wchar_t* pszUrl, std::uint32_t* pcchUrl, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveUrlCreateFromPathW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszPath, pszUrl, pcchUrl, dwFlags);
}
/// @brief Dynamic wrapper for `UrlEscapeA` (ord=912 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnUrlEscapeA = std::int32_t(CBNT_WINAPI*)(const char* pszUrl, char* pszEscaped, std::uint32_t* pcchEscaped, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnUrlEscapeA, LoadError> ResolveUrlEscapeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlEscapeA>(s_cache, ModuleName, "UrlEscapeA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlEscapeA(const char* pszUrl, char* pszEscaped, std::uint32_t* pcchEscaped, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveUrlEscapeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszUrl, pszEscaped, pcchEscaped, dwFlags);
}
/// @brief Dynamic wrapper for `UrlEscapeW` (ord=913 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnUrlEscapeW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszUrl, wchar_t* pszEscaped, std::uint32_t* pcchEscaped, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnUrlEscapeW, LoadError> ResolveUrlEscapeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlEscapeW>(s_cache, ModuleName, "UrlEscapeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlEscapeW(const wchar_t* pszUrl, wchar_t* pszEscaped, std::uint32_t* pcchEscaped, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveUrlEscapeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszUrl, pszEscaped, pcchEscaped, dwFlags);
}
/// @brief Dynamic wrapper for `UrlFixupW` (ord=462 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnUrlFixupW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pcszUrl, wchar_t* pszTranslatedUrl, std::uint32_t cchMax);
[[nodiscard]] inline std::expected<TFnUrlFixupW, LoadError> ResolveUrlFixupW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlFixupW>(s_cache, ModuleName, "UrlFixupW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlFixupW(const wchar_t* pcszUrl, wchar_t* pszTranslatedUrl, std::uint32_t cchMax) noexcept
{
    const auto fn = ResolveUrlFixupW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pcszUrl, pszTranslatedUrl, cchMax);
}
/// @brief Dynamic wrapper for `UrlGetLocationA` (ord=914 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnUrlGetLocationA = const char*(CBNT_WINAPI*)(const char* pszURL);
[[nodiscard]] inline std::expected<TFnUrlGetLocationA, LoadError> ResolveUrlGetLocationA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlGetLocationA>(s_cache, ModuleName, "UrlGetLocationA");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeUrlGetLocationA(const char* pszURL) noexcept
{
    const auto fn = ResolveUrlGetLocationA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszURL);
}
/// @brief Dynamic wrapper for `UrlGetLocationW` (ord=915 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnUrlGetLocationW = const wchar_t*(CBNT_WINAPI*)(const wchar_t* pszURL);
[[nodiscard]] inline std::expected<TFnUrlGetLocationW, LoadError> ResolveUrlGetLocationW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlGetLocationW>(s_cache, ModuleName, "UrlGetLocationW");
}
[[nodiscard]] inline std::expected<const wchar_t*, LoadError> InvokeUrlGetLocationW(const wchar_t* pszURL) noexcept
{
    const auto fn = ResolveUrlGetLocationW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszURL);
}
/// @brief Dynamic wrapper for `UrlGetPartA` (ord=916 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnUrlGetPartA = std::int32_t(CBNT_WINAPI*)(const char* pszIn, char* pszOut, std::uint32_t* pcchOut, std::uint32_t dwPart, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnUrlGetPartA, LoadError> ResolveUrlGetPartA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlGetPartA>(s_cache, ModuleName, "UrlGetPartA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlGetPartA(const char* pszIn, char* pszOut, std::uint32_t* pcchOut, std::uint32_t dwPart, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveUrlGetPartA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIn, pszOut, pcchOut, dwPart, dwFlags);
}
/// @brief Dynamic wrapper for `UrlGetPartW` (ord=917 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnUrlGetPartW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszIn, wchar_t* pszOut, std::uint32_t* pcchOut, std::uint32_t dwPart, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnUrlGetPartW, LoadError> ResolveUrlGetPartW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlGetPartW>(s_cache, ModuleName, "UrlGetPartW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlGetPartW(const wchar_t* pszIn, wchar_t* pszOut, std::uint32_t* pcchOut, std::uint32_t dwPart, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveUrlGetPartW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszIn, pszOut, pcchOut, dwPart, dwFlags);
}
/// @brief Dynamic wrapper for `UrlHashA` (ord=918 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnUrlHashA = std::int32_t(CBNT_WINAPI*)(const char* pszUrl, std::uint8_t* pbHash, std::uint32_t cbHash);
[[nodiscard]] inline std::expected<TFnUrlHashA, LoadError> ResolveUrlHashA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlHashA>(s_cache, ModuleName, "UrlHashA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlHashA(const char* pszUrl, std::uint8_t* pbHash, std::uint32_t cbHash) noexcept
{
    const auto fn = ResolveUrlHashA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszUrl, pbHash, cbHash);
}
/// @brief Dynamic wrapper for `UrlHashW` (ord=919 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnUrlHashW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszUrl, std::uint8_t* pbHash, std::uint32_t cbHash);
[[nodiscard]] inline std::expected<TFnUrlHashW, LoadError> ResolveUrlHashW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlHashW>(s_cache, ModuleName, "UrlHashW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlHashW(const wchar_t* pszUrl, std::uint8_t* pbHash, std::uint32_t cbHash) noexcept
{
    const auto fn = ResolveUrlHashW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszUrl, pbHash, cbHash);
}
/// @brief Dynamic wrapper for `UrlIsA` (ord=920 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnUrlIsA = std::int32_t(CBNT_WINAPI*)(const char* pszUrl, std::uint32_t urlIs);
[[nodiscard]] inline std::expected<TFnUrlIsA, LoadError> ResolveUrlIsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlIsA>(s_cache, ModuleName, "UrlIsA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlIsA(const char* pszUrl, std::uint32_t urlIs) noexcept
{
    const auto fn = ResolveUrlIsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszUrl, urlIs);
}
/// @brief Dynamic wrapper for `UrlIsNoHistoryA` (ord=921 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnUrlIsNoHistoryA = std::int32_t(CBNT_WINAPI*)(const char* pszURL);
[[nodiscard]] inline std::expected<TFnUrlIsNoHistoryA, LoadError> ResolveUrlIsNoHistoryA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlIsNoHistoryA>(s_cache, ModuleName, "UrlIsNoHistoryA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlIsNoHistoryA(const char* pszURL) noexcept
{
    const auto fn = ResolveUrlIsNoHistoryA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszURL);
}
/// @brief Dynamic wrapper for `UrlIsNoHistoryW` (ord=922 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnUrlIsNoHistoryW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszURL);
[[nodiscard]] inline std::expected<TFnUrlIsNoHistoryW, LoadError> ResolveUrlIsNoHistoryW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlIsNoHistoryW>(s_cache, ModuleName, "UrlIsNoHistoryW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlIsNoHistoryW(const wchar_t* pszURL) noexcept
{
    const auto fn = ResolveUrlIsNoHistoryW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszURL);
}
/// @brief Dynamic wrapper for `UrlIsOpaqueA` (ord=923 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnUrlIsOpaqueA = std::int32_t(CBNT_WINAPI*)(const char* pszURL);
[[nodiscard]] inline std::expected<TFnUrlIsOpaqueA, LoadError> ResolveUrlIsOpaqueA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlIsOpaqueA>(s_cache, ModuleName, "UrlIsOpaqueA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlIsOpaqueA(const char* pszURL) noexcept
{
    const auto fn = ResolveUrlIsOpaqueA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszURL);
}
/// @brief Dynamic wrapper for `UrlIsOpaqueW` (ord=924 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnUrlIsOpaqueW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszURL);
[[nodiscard]] inline std::expected<TFnUrlIsOpaqueW, LoadError> ResolveUrlIsOpaqueW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlIsOpaqueW>(s_cache, ModuleName, "UrlIsOpaqueW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlIsOpaqueW(const wchar_t* pszURL) noexcept
{
    const auto fn = ResolveUrlIsOpaqueW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszURL);
}
/// @brief Dynamic wrapper for `UrlIsW` (ord=925 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnUrlIsW = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszUrl, std::uint32_t urlIs);
[[nodiscard]] inline std::expected<TFnUrlIsW, LoadError> ResolveUrlIsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlIsW>(s_cache, ModuleName, "UrlIsW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlIsW(const wchar_t* pszUrl, std::uint32_t urlIs) noexcept
{
    const auto fn = ResolveUrlIsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszUrl, urlIs);
}
/// @brief Dynamic wrapper for `UrlUnescapeA` (ord=926 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnUrlUnescapeA = std::int32_t(CBNT_WINAPI*)(char* pszUrl, char* pszUnescaped, std::uint32_t* pcchUnescaped, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnUrlUnescapeA, LoadError> ResolveUrlUnescapeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlUnescapeA>(s_cache, ModuleName, "UrlUnescapeA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlUnescapeA(char* pszUrl, char* pszUnescaped, std::uint32_t* pcchUnescaped, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveUrlUnescapeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszUrl, pszUnescaped, pcchUnescaped, dwFlags);
}
/// @brief Dynamic wrapper for `UrlUnescapeW` (ord=927 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnUrlUnescapeW = std::int32_t(CBNT_WINAPI*)(wchar_t* pszUrl, wchar_t* pszUnescaped, std::uint32_t* pcchUnescaped, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnUrlUnescapeW, LoadError> ResolveUrlUnescapeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUrlUnescapeW>(s_cache, ModuleName, "UrlUnescapeW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeUrlUnescapeW(wchar_t* pszUrl, wchar_t* pszUnescaped, std::uint32_t* pcchUnescaped, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveUrlUnescapeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszUrl, pszUnescaped, pcchUnescaped, dwFlags);
}
/// @brief Dynamic wrapper for `WhichPlatform` (ord=276 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnWhichPlatform = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnWhichPlatform, LoadError> ResolveWhichPlatform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWhichPlatform>(s_cache, ModuleName, "WhichPlatform");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeWhichPlatform() noexcept
{
    const auto fn = ResolveWhichPlatform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Official Win11 SDK um/Shlwapi.h variadic `LWSTDAPIV_(int) wnsprintfA`. (ord=928 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnwnsprintfA = std::int32_t(__cdecl*)(char* dest, std::int32_t destChars, const char* format, ...);
[[nodiscard]] inline std::expected<TFnwnsprintfA, LoadError> ResolvewnsprintfA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnwnsprintfA>(s_cache, ModuleName, "wnsprintfA");
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokewnsprintfA(char* dest, std::int32_t destChars, const char* format, TArgs... extraArgs) noexcept
{
    const auto fn = ResolvewnsprintfA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dest, destChars, format, extraArgs...);
}
/// @brief Official Win11 SDK um/Shlwapi.h variadic `LWSTDAPIV_(int) wnsprintfW`. (ord=929 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=0B)
using TFnwnsprintfW = std::int32_t(__cdecl*)(wchar_t* dest, std::int32_t destChars, const wchar_t* format, ...);
[[nodiscard]] inline std::expected<TFnwnsprintfW, LoadError> ResolvewnsprintfW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnwnsprintfW>(s_cache, ModuleName, "wnsprintfW");
}
template <typename... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokewnsprintfW(wchar_t* dest, std::int32_t destChars, const wchar_t* format, TArgs... extraArgs) noexcept
{
    const auto fn = ResolvewnsprintfW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dest, destChars, format, extraArgs...);
}
/// @brief Dynamic wrapper for `wvnsprintfA` (ord=930 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnwvnsprintfA = std::int32_t(CBNT_WINAPI*)(char* pszDest, std::int32_t cchDest, const char* pszFmt, char* arglist);
[[nodiscard]] inline std::expected<TFnwvnsprintfA, LoadError> ResolvewvnsprintfA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnwvnsprintfA>(s_cache, ModuleName, "wvnsprintfA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokewvnsprintfA(char* pszDest, std::int32_t cchDest, const char* pszFmt, char* arglist) noexcept
{
    const auto fn = ResolvewvnsprintfA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDest, cchDest, pszFmt, arglist);
}
/// @brief Dynamic wrapper for `wvnsprintfW` (ord=931 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnwvnsprintfW = std::int32_t(CBNT_WINAPI*)(wchar_t* pszDest, std::int32_t cchDest, const wchar_t* pszFmt, char* arglist);
[[nodiscard]] inline std::expected<TFnwvnsprintfW, LoadError> ResolvewvnsprintfW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnwvnsprintfW>(s_cache, ModuleName, "wvnsprintfW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokewvnsprintfW(wchar_t* pszDest, std::int32_t cchDest, const wchar_t* pszFmt, char* arglist) noexcept
{
    const auto fn = ResolvewvnsprintfW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDest, cchDest, pszFmt, arglist);
}
} // namespace CbNt::Layers::ShlwApi
// clang-format on
