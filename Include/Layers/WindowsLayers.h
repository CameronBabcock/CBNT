#pragma once
// clang-format off

/// @file WindowsLayers.h
/// @brief Umbrella C++23 header covering all 20 intermediate Windows DLL layers above ntdll/win32u (14,764 exports; 14,483/14,483 callable = 100.00% typed: 14,483 semantic + 0 guarded oracle slot-count).

#include "LayerCommon.h"
#include "KernelBaseExports.h"
#include "Kernel32Exports.h"
#include "User32Exports.h"
#include "AdvApi32Exports.h"
#include "SecHostExports.h"
#include "BCryptExports.h"
#include "Crypt32Exports.h"
#include "Ole32Exports.h"
#include "UcrtBaseExports.h"
#include "Ws2_32Exports.h"
#include "RpcRt4Exports.h"
#include "ComBaseExports.h"
#include "NCryptExports.h"
#include "DbgHelpExports.h"
#include "Gdi32FullExports.h"
#include "CfgMgr32Exports.h"
#include "DnsApiExports.h"
#include "WinHttpExports.h"
#include "ShlwApiExports.h"
#include "Shell32Exports.h"

#include <array>
#include <cstddef>

namespace CbNt::Layers
{
inline constexpr std::size_t kTotalLayerExports = 14764U;
inline constexpr std::size_t kTotalCallableExports = 14483U;
inline constexpr std::size_t kTotalTypedWrappers = 14483U;
inline constexpr std::size_t kTotalSemanticTypedWrappers = 14483U;
inline constexpr std::size_t kTotalOracleSlotWrappers = 0U;
inline constexpr std::size_t kTotalOracleVerifiedWrappers = 12069U;
inline constexpr std::size_t kTotalDataExports = 17U;
inline constexpr std::size_t kTotalRetiredForwarders = 264U;
inline constexpr std::size_t kTotalUntypedExports = 0U;
inline constexpr std::size_t kTotalForwardedExports = 791U;
inline constexpr std::size_t kTotalUndocumentedExports = 14059U;
inline constexpr std::size_t kTotalAddedIn26340 = 44U;

inline constexpr std::array<LayerModuleDescriptor, 20U> kAllLayerModules{{
    LayerModuleDescriptor{ KernelBase::ModuleId, KernelBase::ModuleName, "Win32 core implementation layer (directly above ntdll.dll)", KernelBase::kExports, KernelBase::kTypedWrapperCount, KernelBase::kForwardedCount, KernelBase::kUndocumentedCount, KernelBase::kOracleVerifiedCount, KernelBase::kDataExportCount, KernelBase::kSemanticTypedCount, KernelBase::kOracleSlotCount },
    LayerModuleDescriptor{ Kernel32::ModuleId, Kernel32::ModuleName, "Win32 base subsystem wrapper (forwards/routes through kernelbase.dll -> ntdll.dll)", Kernel32::kExports, Kernel32::kTypedWrapperCount, Kernel32::kForwardedCount, Kernel32::kUndocumentedCount, Kernel32::kOracleVerifiedCount, Kernel32::kDataExportCount, Kernel32::kSemanticTypedCount, Kernel32::kOracleSlotCount },
    LayerModuleDescriptor{ User32::ModuleId, User32::ModuleName, "Win32 USER subsystem (above win32u.dll + ntdll.dll)", User32::kExports, User32::kTypedWrapperCount, User32::kForwardedCount, User32::kUndocumentedCount, User32::kOracleVerifiedCount, User32::kDataExportCount, User32::kSemanticTypedCount, User32::kOracleSlotCount },
    LayerModuleDescriptor{ AdvApi32::ModuleId, AdvApi32::ModuleName, "Win32 advanced security/registry/SCM wrapper (above sechost.dll + kernelbase.dll + ntdll.dll)", AdvApi32::kExports, AdvApi32::kTypedWrapperCount, AdvApi32::kForwardedCount, AdvApi32::kUndocumentedCount, AdvApi32::kOracleVerifiedCount, AdvApi32::kDataExportCount, AdvApi32::kSemanticTypedCount, AdvApi32::kOracleSlotCount },
    LayerModuleDescriptor{ SecHost::ModuleId, SecHost::ModuleName, "SCM / LSA / ETW / SDDL host layer (directly above ntdll.dll / RPC)", SecHost::kExports, SecHost::kTypedWrapperCount, SecHost::kForwardedCount, SecHost::kUndocumentedCount, SecHost::kOracleVerifiedCount, SecHost::kDataExportCount, SecHost::kSemanticTypedCount, SecHost::kOracleSlotCount },
    LayerModuleDescriptor{ BCrypt::ModuleId, BCrypt::ModuleName, "CNG cryptographic API router (above bcryptprimitives.dll + ntdll.dll)", BCrypt::kExports, BCrypt::kTypedWrapperCount, BCrypt::kForwardedCount, BCrypt::kUndocumentedCount, BCrypt::kOracleVerifiedCount, BCrypt::kDataExportCount, BCrypt::kSemanticTypedCount, BCrypt::kOracleSlotCount },
    LayerModuleDescriptor{ Crypt32::ModuleId, Crypt32::ModuleName, "CryptoAPI / X.509 certificate & ASN.1 layer", Crypt32::kExports, Crypt32::kTypedWrapperCount, Crypt32::kForwardedCount, Crypt32::kUndocumentedCount, Crypt32::kOracleVerifiedCount, Crypt32::kDataExportCount, Crypt32::kSemanticTypedCount, Crypt32::kOracleSlotCount },
    LayerModuleDescriptor{ Ole32::ModuleId, Ole32::ModuleName, "COM / OLE runtime layer (above combase.dll + kernelbase.dll)", Ole32::kExports, Ole32::kTypedWrapperCount, Ole32::kForwardedCount, Ole32::kUndocumentedCount, Ole32::kOracleVerifiedCount, Ole32::kDataExportCount, Ole32::kSemanticTypedCount, Ole32::kOracleSlotCount },
    LayerModuleDescriptor{ UcrtBase::ModuleId, UcrtBase::ModuleName, "Universal C Runtime (above kernelbase.dll + ntdll.dll)", UcrtBase::kExports, UcrtBase::kTypedWrapperCount, UcrtBase::kForwardedCount, UcrtBase::kUndocumentedCount, UcrtBase::kOracleVerifiedCount, UcrtBase::kDataExportCount, UcrtBase::kSemanticTypedCount, UcrtBase::kOracleSlotCount },
    LayerModuleDescriptor{ Ws2_32::ModuleId, Ws2_32::ModuleName, "Winsock 2 networking API (above mswsock.dll + ntdll.dll)", Ws2_32::kExports, Ws2_32::kTypedWrapperCount, Ws2_32::kForwardedCount, Ws2_32::kUndocumentedCount, Ws2_32::kOracleVerifiedCount, Ws2_32::kDataExportCount, Ws2_32::kSemanticTypedCount, Ws2_32::kOracleSlotCount },
    LayerModuleDescriptor{ RpcRt4::ModuleId, RpcRt4::ModuleName, "Microsoft RPC runtime (NDR marshaling, ALPC/TCP bindings, UUIDs)", RpcRt4::kExports, RpcRt4::kTypedWrapperCount, RpcRt4::kForwardedCount, RpcRt4::kUndocumentedCount, RpcRt4::kOracleVerifiedCount, RpcRt4::kDataExportCount, RpcRt4::kSemanticTypedCount, RpcRt4::kOracleSlotCount },
    LayerModuleDescriptor{ ComBase::ModuleId, ComBase::ModuleName, "Modern COM / WinRT activation & apartment runtime (below ole32.dll)", ComBase::kExports, ComBase::kTypedWrapperCount, ComBase::kForwardedCount, ComBase::kUndocumentedCount, ComBase::kOracleVerifiedCount, ComBase::kDataExportCount, ComBase::kSemanticTypedCount, ComBase::kOracleSlotCount },
    LayerModuleDescriptor{ NCrypt::ModuleId, NCrypt::ModuleName, "CNG key storage & cryptographic provider router", NCrypt::kExports, NCrypt::kTypedWrapperCount, NCrypt::kForwardedCount, NCrypt::kUndocumentedCount, NCrypt::kOracleVerifiedCount, NCrypt::kDataExportCount, NCrypt::kSemanticTypedCount, NCrypt::kOracleSlotCount },
    LayerModuleDescriptor{ DbgHelp::ModuleId, DbgHelp::ModuleName, "Windows Image / Symbol / Minidump debugging helper API", DbgHelp::kExports, DbgHelp::kTypedWrapperCount, DbgHelp::kForwardedCount, DbgHelp::kUndocumentedCount, DbgHelp::kOracleVerifiedCount, DbgHelp::kDataExportCount, DbgHelp::kSemanticTypedCount, DbgHelp::kOracleSlotCount },
    LayerModuleDescriptor{ Gdi32Full::ModuleId, Gdi32Full::ModuleName, "Win32 full GDI client implementation (directly above win32u.dll)", Gdi32Full::kExports, Gdi32Full::kTypedWrapperCount, Gdi32Full::kForwardedCount, Gdi32Full::kUndocumentedCount, Gdi32Full::kOracleVerifiedCount, Gdi32Full::kDataExportCount, Gdi32Full::kSemanticTypedCount, Gdi32Full::kOracleSlotCount },
    LayerModuleDescriptor{ CfgMgr32::ModuleId, CfgMgr32::ModuleName, "PnP Configuration Manager device-tree API", CfgMgr32::kExports, CfgMgr32::kTypedWrapperCount, CfgMgr32::kForwardedCount, CfgMgr32::kUndocumentedCount, CfgMgr32::kOracleVerifiedCount, CfgMgr32::kDataExportCount, CfgMgr32::kSemanticTypedCount, CfgMgr32::kOracleSlotCount },
    LayerModuleDescriptor{ DnsApi::ModuleId, DnsApi::ModuleName, "DNS client resolver & packet API", DnsApi::kExports, DnsApi::kTypedWrapperCount, DnsApi::kForwardedCount, DnsApi::kUndocumentedCount, DnsApi::kOracleVerifiedCount, DnsApi::kDataExportCount, DnsApi::kSemanticTypedCount, DnsApi::kOracleSlotCount },
    LayerModuleDescriptor{ WinHttp::ModuleId, WinHttp::ModuleName, "Windows HTTP Services (WinHTTP) client API", WinHttp::kExports, WinHttp::kTypedWrapperCount, WinHttp::kForwardedCount, WinHttp::kUndocumentedCount, WinHttp::kOracleVerifiedCount, WinHttp::kDataExportCount, WinHttp::kSemanticTypedCount, WinHttp::kOracleSlotCount },
    LayerModuleDescriptor{ ShlwApi::ModuleId, ShlwApi::ModuleName, "Shell lightweight utility & path/URL/registry helper API", ShlwApi::kExports, ShlwApi::kTypedWrapperCount, ShlwApi::kForwardedCount, ShlwApi::kUndocumentedCount, ShlwApi::kOracleVerifiedCount, ShlwApi::kDataExportCount, ShlwApi::kSemanticTypedCount, ShlwApi::kOracleSlotCount },
    LayerModuleDescriptor{ Shell32::ModuleId, Shell32::ModuleName, "Windows Shell namespace, known folders & execution API", Shell32::kExports, Shell32::kTypedWrapperCount, Shell32::kForwardedCount, Shell32::kUndocumentedCount, Shell32::kOracleVerifiedCount, Shell32::kDataExportCount, Shell32::kSemanticTypedCount, Shell32::kOracleSlotCount },
}};
} // namespace CbNt::Layers
// clang-format on
